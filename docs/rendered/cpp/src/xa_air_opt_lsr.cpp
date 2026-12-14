// [Alien pure view (cpp) | 173 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] int64_t xa_air_r19nn_ops_lim(auto ops, int64_t p, int64_t tb, std::string tbnm, int64_t j, std::string pnm, std::vector<AlVal> blks, auto bi, auto def_m, auto m, auto idom, int64_t nb, int64_t best);
[[nodiscard]] AlVal xa_air_r19sb_pidx_l(auto ps, std::string tgt, auto vb_p, int64_t j);
[[nodiscard]] bool xa_air_r19sb_pure_pre_p(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] bool xa_air_r19sb_bfs_nobp(auto wl, int64_t bid, std::vector<AlVal> blks, auto bi, auto bp_m, auto seen);
[[nodiscard]] AlVal xa_air_vec_to_list(std::vector<AlVal> v, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_r19ve_iv_defset(std::vector<AlVal> iv, int64_t i, int64_t n, auto m);
[[nodiscard]] bool xa_air_r19ve_post_acyc_l(auto rem, std::vector<AlVal> blks, auto bi, int64_t h_out, int64_t post_b, auto st);
[[nodiscard]] AlVal xa_air_r19ve_dfs(int64_t b, std::vector<AlVal> blks, auto bi, int64_t h_out, auto st);
[[nodiscard]] AlVal xa_air_r19ve_dfs_list(auto ts, std::vector<AlVal> blks, auto bi, int64_t h_out, auto st);
[[nodiscard]] bool xa_air_r19ve_br_no_hout_p(auto tas, std::string hnm);
[[nodiscard]] bool xa_air_r19ve_ops_no_forb_p(auto ops, auto forb_vars);
[[nodiscard]] bool xa_air_r19ve_iv_no_forb_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto forb_vars);
[[nodiscard]] bool xa_air_r19ve_ops_in_p(auto ops, auto inv_m, auto loc_m, std::string xnm);
[[nodiscard]] bool xa_air_r19ve_ops_tnt_p(auto ops, std::string xnm, auto tnt_m);
[[nodiscard]] bool xa_air_r19ve_mem_str_p(std::string s, auto xs);
[[nodiscard]] AlVal xa_air_r19ve_ops_varset(auto ops, auto m);
[[nodiscard]] AlVal xa_air_r19ve_clone_p_iv_m(std::vector<AlVal> iv, int64_t i, int64_t n, std::string sfx, auto vren);
[[nodiscard]] AlVal xa_air_r19ve_match_inner(auto fn, std::vector<AlVal> blks, int64_t nb, auto vt, auto bi, auto preds_m, auto def_m, auto inv_m, int64_t h_out, auto seed_b, std::string xnm, auto x_val_p, std::string lim_v);
[[nodiscard]] bool xa_air_r19ve_unt_ops_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto inv_m, auto loc_m);
[[nodiscard]] AlVal xa_air_r19ve_match_body(auto fn, std::vector<AlVal> blks, int64_t nb, auto vt, auto bi, auto preds_m, auto def_m, auto inv_m, int64_t h_out, int64_t seed_b, int64_t in_pre, int64_t h_in, int64_t lim_ex_b, int64_t in_body, std::string xnm, auto x_val_p, std::string lim_v, int64_t iv_i, std::string iv_nm, int64_t iv0, int64_t iv_lim, auto h_inits, auto tnt_m);
[[nodiscard]] AlVal xa_air_r19ve_drop_nth(auto xs, int64_t j, int64_t skip, auto acc);
[[nodiscard]] AlVal xa_air_r19ve_forb_vars(std::vector<AlVal> blks, auto bs, auto m);
[[nodiscard]] AlVal xa_air_opt_kd_umagic_pts(auto d, auto m, auto p, auto xs);

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_cold_dom_p(int64_t b, int64_t h, auto blocks, auto idom, int64_t fuel) {
  const auto at = xa_air_blk_attrs(al_vec_ref(blocks, b));
  const auto p = al_get(idom, b);
  if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) ||
    al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))) {
    return true;
  } else if ((b == h) || (fuel <= int64_t{0}) || al_is_null(p) || (p == b)) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
[[nodiscard]] AlVal xa_air_opt_loop_lsr_csp_scan(auto blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni) {
  if (i < ni) {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_and(
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit"))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_fx_add(i, int64_t{1}), insts, ni);
      }
    );
  } else if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return al_and(
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          int64_t{0},
          is,
          al_len(is)
        );
      }
    );
  }
}

/// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_reg_bit(auto r) {
  if (al_equal(r, "rax")) {
    return int64_t{1};
  } else if (al_equal(r, "rcx")) {
    return int64_t{2};
  } else if (al_equal(r, "rdx")) {
    return int64_t{4};
  } else if (al_equal(r, "rsi")) {
    return int64_t{8};
  } else if (al_equal(r, "rdi")) {
    return int64_t{16};
  } else if (al_equal(r, "r8")) {
    return int64_t{32};
  } else if (al_equal(r, "r9")) {
    return int64_t{64};
  } else if (al_equal(r, "r10")) {
    return int64_t{128};
  } else {
    return int64_t{0};
  }
}

/// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_regs_mask(auto rs, int64_t m) {
  if (al_eq(rs, al_sym("all"))) {
    return int64_t{255};
  } else if (al_is_null(rs) || (m == int64_t{255})) {
    return m;
  } else {
    return xa_air_opt_loop_lsr_regs_mask(
      al_tail(rs),
      (m | xa_air_opt_loop_lsr_reg_bit(al_head(rs)))
    );
  }
}

/// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_pop8(int64_t m, int64_t acc) {
  if (m == int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_loop_lsr_pop8((m & al_fx_sub(m, int64_t{1})), al_fx_add(acc, int64_t{1}));
  }
}

/// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
/// only in `cold` blocks of CSP-eligible functions.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inst_clob_mask(auto ins, auto csp_here) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ln = al_len(op);
  const auto c0 = al_if((ln > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((ln > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{105}) &&
      al_equal(op, "l.isa") &&
      al_truthy([&]() -> AlVal {
        const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
        return (al_is_pair(ka) && (al_equal(al_tail(ka), "a64-hvc0") || al_equal(al_tail(ka), "a64-smc0")));
      }())) {
      return int64_t{255};
    } else {
      return xa_air_opt_loop_lsr_regs_mask(
        xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), al_sym("all")),
        int64_t{0}
      );
    }
  } else if (c0 == int64_t{118}) {
    return int64_t{0};
  } else if (c0 == int64_t{104}) {
    const auto info = xa_air_op_info(op);
    if (al_is_null(info) || (!((al_nth(int64_t{5}, info) & int64_t{497}) == int64_t{0}))) {
      return int64_t{255};
    } else {
      return int64_t{0};
    }
  } else if (c0 == int64_t{99}) {
    if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo")) {
      return int64_t{255};
    } else if (al_equal(op, "call.rt")) {
      const auto as = xa_air_inst_args(ins);
      const auto nm = xa_air_v_callee_name(as);
      const auto na = xa_list_len(as);
      const auto nd = xa_list_len(xa_air_inst_dsts(ins));
      if (al_equal(nm, "rt_w1d_hash_seed") && (na == int64_t{1}) && (nd == int64_t{1})) {
        return int64_t{0};
      } else if ((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na == int64_t{2}) &&
        (nd == int64_t{1})) {
        return int64_t{128};
      } else if (al_truthy(csp_here) &&
        (!(al_is_str(nm) && al_truthy(xa_be_x64_rt_nogc_p(nm)))) &&
        (!(al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)))))) {
        return int64_t{0};
      } else {
        return int64_t{255};
      }
    } else if (al_truthy(csp_here) && (al_equal(op, "call") || al_equal(op, "call.u"))) {
      return int64_t{0};
    } else {
      return int64_t{255};
    }
  } else {
    return int64_t{255};
  }
}

/// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_clob(auto bids, auto fn, auto blocks, auto csp, int64_t mask, int64_t i, auto insts, int64_t ni, auto csp_here) {
  if (mask == int64_t{255}) {
    return int64_t{8};
  } else if (i < ni) {
    return xa_air_opt_loop_lsr_clob(
      bids,
      fn,
      blocks,
      csp,
      (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)),
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      csp_here
    );
  } else if (al_is_null(bids)) {
    return xa_air_opt_loop_lsr_pop8(mask, int64_t{0});
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
    const auto fa = xa_air_fn_attrs(fn);
    const auto is = xa_air_blk_insts(blk);
    const auto csp1 = [&]() -> AlVal {
      if (al_truthy(dc) && al_eq(csp, al_sym("unk"))) {
        return al_and(
          (!(al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))),
              [&]() -> AlVal {
                return xa_air_opt_loop_lsr_csp_scan(
                  blocks,
                  int64_t{0},
                  al_len(blocks),
                  int64_t{0},
                  nullptr,
                  int64_t{0}
                );
              }
            );
          }
        );
      } else {
        return csp;
      }
    }();
    return xa_air_opt_loop_lsr_clob(
      al_tail(bids),
      fn,
      blocks,
      csp1,
      mask,
      int64_t{0},
      is,
      al_len(is),
      al_and(dc, [&]() -> AlVal { return csp1; })
    );
  }
}

/// True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_gp_ty_p(auto ty) {
  return (al_eq(xa_air_opt_licm_rclass(ty), al_sym("gp")) || al_equal(ty, "b1"));
}

/// Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
[[nodiscard]] int64_t xa_air_opt_loop_lsr_hdr_gp(auto ps, int64_t n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    return xa_air_opt_loop_lsr_hdr_gp(
      al_tail(ps),
      al_if(al_truthy(xa_air_opt_loop_lsr_gp_ty_p(al_nth(int64_t{1}, al_head(ps)))), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_canon_var(auto vn, auto fx, int64_t d) {
  const auto ins = al_if((d >= int64_t{8}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def(vn, fx); });
  if (al_is_null(ins)) {
    return vn;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(as) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine"))) {
      return xa_air_opt_loop_lsr_canon_var(
        al_nth(int64_t{1}, al_head(as)),
        fx,
        al_fx_add(d, int64_t{1})
      );
    } else {
      return vn;
    }
  }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_remat_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        return al_or(
          al_and(
            al_equal(op, "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(as),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(as)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto tg = al_head(al_head(as));
                        return (al_eq(tg, al_sym("imm-nil")) ||
                          al_eq(tg, al_sym("imm-t")) ||
                          (al_eq(tg, al_sym("imm-i")) &&
                            al_is_int(al_nth(int64_t{1}, al_head(as))) &&
                            (al_nth(int64_t{1}, al_head(as)) >= int64_t{-268435456}) &&
                            (al_nth(int64_t{1}, al_head(as)) < int64_t{268435456})));
                      }();
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(al_equal(op, "l.add"), [&]() -> AlVal { return xa_air_opt_licm_no_vars_p(as); });
          }
        );
      }();
    }
  );
}

/// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_ops(auto ops, auto blkidx, auto seen, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(seen, acc);
  } else {
    const auto a = al_head(ops);
    const auto bn = [&]() -> AlVal {
      if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, a);
      } else if (al_is_pair(a) &&
        al_eq(al_head(a), al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, a)) &&
        al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_nth(int64_t{2}, a));
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if(al_is_null(bn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, bn); });
    if (al_is_int(tid) && (!(al_has(seen, tid)))) {
      return xa_air_opt_loop_lsr_succs_ops(
        al_tail(ops),
        blkidx,
        al_put(seen, tid, true),
        al_cons(tid, acc)
      );
    } else {
      return xa_air_opt_loop_lsr_succs_ops(al_tail(ops), blkidx, seen, acc);
    }
  }
}

/// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_succs(auto blk, auto blkidx, int64_t i, std::vector<AlVal> insts, int64_t ni, auto seen, auto acc) {
  if (i < ni) {
    const auto r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc);
    return xa_air_opt_loop_lsr_blk_succs(
      blk,
      blkidx,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      al_head(r),
      al_tail(r)
    );
  } else {
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return acc;
    } else {
      return al_tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc));
    }
  }
}

/// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_add_unseen(auto ss, auto wl, auto reach) {
  if (al_is_null(ss)) {
    return al_cons(wl, reach);
  } else if (al_has(reach, al_head(ss))) {
    return xa_air_opt_loop_lsr_add_unseen(al_tail(ss), wl, reach);
  } else {
    return xa_air_opt_loop_lsr_add_unseen(
      al_tail(ss),
      al_cons(al_head(ss), wl),
      al_put(reach, al_head(ss), true)
    );
  }
}

/// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_reach(auto wl, auto blocks, auto blkidx, auto reach, auto succ_m, int64_t cap) {
  if (al_len(reach) > cap) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return al_cons(reach, succ_m);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, int64_t{0}, is, al_len(is), AlMap{}, nullptr);
    const auto pr = xa_air_opt_loop_lsr_add_unseen(ss, al_tail(wl), reach);
    return xa_air_opt_loop_lsr_reach(
      al_head(pr),
      blocks,
      blkidx,
      al_tail(pr),
      al_put(succ_m, b, ss),
      cap
    );
  }
}

/// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_rev_reach(auto rpo, auto reach, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else if (al_has(reach, al_head(rpo))) {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, acc);
  }
}

/// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ops_uses(auto ops, auto defs, auto uses) {
  if (al_is_null(ops)) {
    return uses;
  } else {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_licm_var_p(a))) {
      const auto vn = al_nth(int64_t{1}, a);
      return xa_air_opt_loop_lsr_ops_uses(
        al_tail(ops),
        defs,
        al_if((al_has(defs, vn) || al_has(uses, vn)), [&]() { return uses; }, [&]() { return al_put(uses, vn, true); })
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)),
        defs,
        uses
      );
    } else if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, a)) &&
      al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, al_nth(int64_t{2}, a)), al_tail(ops)),
        defs,
        uses
      );
    } else {
      return xa_air_opt_loop_lsr_ops_uses(al_tail(ops), defs, uses);
    }
  }
}

/// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_ud(std::vector<AlVal> insts, int64_t i, int64_t ni, auto uses, auto defs) {
  if (i >= ni) {
    return al_cons(uses, defs);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses);
    const auto d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), nullptr), defs);
    return xa_air_opt_loop_lsr_blk_ud(insts, al_fx_add(i, int64_t{1}), ni, u1, d1);
  }
}

/// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ud_map(auto rbids, auto blocks, auto acc) {
  if (al_is_null(rbids)) {
    return acc;
  } else {
    const auto b = al_head(rbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto pd = xa_air_opt_licm_name_set(
      xa_air_opt_licm_dst_list(xa_air_blk_params(blk), nullptr),
      AlMap{}
    );
    const auto ud = xa_air_opt_loop_lsr_blk_ud(is, int64_t{0}, al_len(is), AlMap{}, pd);
    const auto u2 = al_if(al_is_null(tm), [&]() { return al_head(ud); }, [&]() { return xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), al_tail(ud), al_head(ud)); });
    return xa_air_opt_loop_lsr_ud_map(
      al_tail(rbids),
      blocks,
      al_put(acc, b, al_cons(u2, al_tail(ud)))
    );
  }
}

/// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_in(auto ss, auto lin, auto defs, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto li = al_get(lin, al_head(ss));
    return xa_air_opt_loop_lsr_succs_in(
      al_tail(ss),
      lin,
      defs,
      al_if(al_is_null(li), [&]() { return acc; }, [&]() { return xa_air_opt_licm_lv_union(al_map_keys(li), li, defs, acc); })
    );
  }
}

/// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_pass(auto rbids, auto ud_m, auto succ_m, auto lin, auto chg) {
  if (al_is_null(rbids)) {
    return al_cons(lin, chg);
  } else {
    const auto b = al_head(rbids);
    const auto ud = al_get(ud_m, b);
    const auto old = al_get(lin, b);
    const auto in1 = xa_air_opt_loop_lsr_succs_in(al_get(succ_m, b), lin, al_tail(ud), al_head(ud));
    const auto grew = (al_is_null(old) || (!(al_len(in1) == al_len(old))));
    return xa_air_opt_loop_lsr_live_pass(
      al_tail(rbids),
      ud_m,
      succ_m,
      al_put(lin, b, in1),
      al_or(chg, [&]() -> AlVal { return grew; })
    );
  }
}

/// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_fix(auto rbids, auto ud_m, auto succ_m, auto lin, int64_t k, int64_t lim) {
  const auto r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (k >= lim) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_live_fix(
      rbids,
      ud_m,
      succ_m,
      al_head(r),
      al_fx_add(k, int64_t{1}),
      lim
    );
  }
}

/// Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
/// Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
/// RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_count_gp(auto ks, auto lp, auto fx, auto inv) {
  if (al_is_null(ks)) {
    return al_len(inv);
  } else {
    const auto u = xa_air_opt_loop_lsr_canon_var(al_head(ks), fx, int64_t{0});
    const auto vt = al_at_c<2>(fx);
    const auto st = [&]() -> AlVal {
      if ((!(al_has(inv, u))) &&
        al_truthy(xa_air_opt_loop_lsr_gp_ty_p(xa_air_opt_licm_type_of(u, vt)))) {
        return xa_air_opt_licm_site(u, vt, al_at_c<0>(fx));
      } else {
        return nullptr;
      }
    }();
    const auto add = (al_is_pair(st) &&
      (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, st)))) &&
      (!(al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(int64_t{1}, st))))));
    return xa_air_opt_loop_lsr_count_gp(
      al_tail(ks),
      lp,
      fx,
      al_if(al_truthy(add), [&]() { return al_put(inv, u, true); }, [&]() { return inv; })
    );
  }
}

/// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
/// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inv_gp(auto lp, auto fx) {
  const auto h = al_at_c<0>(lp);
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto rr = xa_air_opt_loop_lsr_reach(
    al_list(h),
    blocks,
    blkidx,
    al_put(AlMap{}, h, true),
    AlMap{},
    int64_t{512}
  );
  if (al_is_null(rr)) {
    return int64_t{8};
  } else {
    const auto rb0 = xa_air_opt_loop_lsr_rev_reach(al_at_c<4>(fx), al_head(rr), nullptr);
    const auto rbids = al_if((xa_list_len(rb0) == al_len(al_head(rr))), [&]() { return rb0; }, [&]() { return al_map_keys(al_head(rr)); });
    const auto ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, AlMap{});
    const auto lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, al_tail(rr), AlMap{}, int64_t{0}, int64_t{32});
    if (al_is_null(lin)) {
      return int64_t{8};
    } else {
      const auto lh = al_get(lin, h);
      if (al_is_null(lh)) {
        return int64_t{0};
      } else {
        return xa_air_opt_loop_lsr_count_gp(al_map_keys(lh), lp, fx, AlMap{});
      }
    }
  }
}

/// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_pre_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_pre_loop(
      al_tail(fns),
      al_cons(xa_air_m4b_opt_l_fn_pre(al_head(fns)), acc)
    );
  }
}

/// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_post_loop(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_post_loop(
      al_tail(fns),
      ro_fns,
      al_cons(xa_air_m4b_opt_l_fn_post_ro(al_head(fns), ro_fns), acc)
    );
  }
}

/// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
/// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
[[nodiscard]] AlVal xa_air_opt_ptw_order_dump(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_tail(pr);
  } else {
    const auto m = al_tail(pr);
    const auto nm = xa_air_mod_name(m);
    const auto md = xa_air_mod_data(m);
    const auto at = xa_air_mod_attrs(m);
    const auto fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md);
    const auto sp = xa_air_opt_l_fns_pre_loop(fns0, nullptr);
    const auto mp = xa_air_opt_r4_m4b_pre_loop(fns0, nullptr);
    const auto so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md);
    const auto m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)));
    const auto mo = xa_air_opt_r2_post_mod_data(
      xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, AlMap{}), nullptr)),
      md
    );
    return al_list(
      xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
    );
  }
}

/// Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
// local
[[nodiscard]] AlVal xa_air_nosb2_scan_insts(auto insts, int64_t i, int64_t n, auto sb_m, auto cmp_m) {
  if (i >= n) {
    return al_cons(sb_m, cmp_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_truthy(xa_air_opt_licm_sandbox_tc_p(op, as))) {
      return xa_air_nosb2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(sb_m, xa_air_v_dst_name(al_head(ds)), true),
        cmp_m
      );
    } else if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_truthy([&]() -> AlVal {
        const auto a0 = al_nth(int64_t{0}, as);
        const auto a1 = al_nth(int64_t{1}, as);
        return ((al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_has(sb_m, xa_air_v_op_arg1(a0)) &&
            al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(a1), int64_t{2})) ||
          (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_has(sb_m, xa_air_v_op_arg1(a1)) &&
            al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(a0), int64_t{2})));
      }())) {
      return xa_air_nosb2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb_m,
        al_put(cmp_m, xa_air_v_dst_name(al_head(ds)), (al_equal(op, "l.eq") ? al_sym("f") : true))
      );
    } else {
      return xa_air_nosb2_scan_insts(insts, al_fx_add(i, int64_t{1}), n, sb_m, cmp_m);
    }
  }
}

/// Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
// local
[[nodiscard]] AlVal xa_air_nosb2_scan_blks(auto blks, int64_t b, int64_t nb, auto sb_m, auto cmp_m) {
  if (b >= nb) {
    return al_cons(sb_m, cmp_m);
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_nosb2_scan_insts(is, int64_t{0}, al_len(is), sb_m, cmp_m);
    return xa_air_nosb2_scan_blks(blks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_insts(auto insts, int64_t i, int64_t n, auto cmp_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto k = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_get(cmp_m, xa_air_v_dst_name(al_head(ds))); }, [&]() { return nullptr; });
    if (al_is_null(k)) {
      return xa_air_nosb2_rw_insts(insts, al_fx_add(i, int64_t{1}), n, cmp_m, al_cons(ins, acc), chg);
    } else {
      const auto nins = xa_air_mk_inst(
        ds,
        "l.eq",
        al_list(
          al_list(al_sym("imm-i"), int64_t{0}),
          al_list(al_sym("imm-i"), (al_eq(k, true) ? int64_t{0} : int64_t{1}))
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_nosb2_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cmp_m,
        al_cons(nins, acc),
        true
      );
    }
  }
}

/// Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_term(auto tm, auto cmp_m) {
  if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return al_cons(tm, nullptr);
  } else {
    const auto as = xa_air_term_args(tm);
    const auto ok3 = (al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_pair(al_tail(al_tail(as))) &&
      al_is_null(al_tail(al_tail(al_tail(as)))));
    const auto c = al_if(al_truthy(ok3), [&]() { return al_head(as); }, [&]() { return nullptr; });
    const auto k = al_if(((!al_is_null(c)) && al_eq(xa_air_v_op_tag(c), al_sym("var"))), [&]() { return al_get(cmp_m, xa_air_v_op_arg1(c)); }, [&]() { return nullptr; });
    if (al_is_null(k)) {
      return al_cons(tm, nullptr);
    } else {
      return al_cons(xa_air_mk_term(
        "jump",
        al_list(al_if(al_eq(k, true), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return al_nth(int64_t{2}, as); })),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      ), true);
    }
  }
}

/// Rewrite all blocks of `fn` using `cmp-m`.
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_blks(auto blks, int64_t b, int64_t nb, auto cmp_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto ri = xa_air_nosb2_rw_insts(is, int64_t{0}, al_len(is), cmp_m, nullptr, nullptr);
    const auto rt = xa_air_nosb2_rw_term(xa_air_blk_term(blk), cmp_m);
    const auto c1 = al_or(al_tail(ri), [&]() -> AlVal { return al_tail(rt); });
    const auto nb1 = [&]() -> AlVal {
      if (al_truthy(c1)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(ri),
          al_head(rt),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_nosb2_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      cmp_m,
      al_cons(nb1, acc),
      al_or(chg, [&]() -> AlVal { return c1; })
    );
  }
}

/// Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
[[nodiscard]] AlVal xa_air_opt_no_sb2_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto s0 = xa_air_nosb2_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto s1 = al_if((al_len(al_head(s0)) == int64_t{0}), [&]() { return s0; }, [&]() { return xa_air_nosb2_scan_blks(blks, int64_t{0}, nb, al_head(s0), al_tail(s0)); });
  const auto cmp_m = al_tail(s1);
  if (al_len(cmp_m) == int64_t{0}) {
    return fn;
  } else {
    const auto rw = xa_air_nosb2_rw_blks(blks, int64_t{0}, nb, cmp_m, nullptr, nullptr);
    if (!al_truthy(al_tail(rw))) {
      return fn;
    } else {
      return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(rw)));
    }
  }
}

/// Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
[[nodiscard]] AlVal xa_air_opt_no_sb2_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_no_sb2_fns(al_tail(fns), al_cons(xa_air_opt_no_sb2_fn(al_head(fns)), acc));
  }
}

/// Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
[[nodiscard]] AlVal xa_air_opt_no_sb2_mod(auto lmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_air_opt_no_sb2_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
[[nodiscard]] bool xa_air_r5_has_lh_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "loop-header"))) {
    return true;
  } else {
    return xa_air_r5_has_lh_p(blks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
[[nodiscard]] bool xa_air_r5ub_ops_has_var(auto ops, auto pnm) {
  if (al_is_null(ops)) {
    return false;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r5ub_ops_has_var(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), pnm);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r5ub_ops_has_var(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), pnm);
    } else {
      return xa_air_r5ub_ops_has_var(al_tail(ops), pnm);
    }
  }
}

/// True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
// local
[[nodiscard]] bool xa_air_r5_iv_has_lenload_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
      return true;
    } else {
      return xa_air_r5_iv_has_lenload_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
[[nodiscard]] bool xa_air_r5_has_lenload_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    if (xa_air_r5_iv_has_lenload_p(iv, int64_t{0}, al_len(iv))) {
      return true;
    } else {
      return xa_air_r5_has_lenload_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
/// Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
// local
[[nodiscard]] int64_t xa_air_r5_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t fl) {
  if ((i >= n) || ((fl & int64_t{126}) == int64_t{126})) {
    return fl;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto f1 = [&]() -> AlVal {
      if (al_equal(op, "l.sar")) {
        return (fl | int64_t{4});
      } else if (al_equal(op, "l.shl")) {
        return (fl | int64_t{8});
      } else if (al_equal(op, "l.ult")) {
        return (fl | int64_t{16});
      } else if (al_equal(op, "l.trunc") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.storex")) {
        return (fl | int64_t{64});
      } else if (al_equal(op, "l.load") &&
        (xa_list_len(as) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
        return (fl | int64_t{2});
      } else if (al_equal(op, "l.ge") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{-2147483648})) {
        return (fl | int64_t{32});
      } else {
        return fl;
      }
    }();
    return xa_air_r5_scan_iv(iv, al_fx_add(i, int64_t{1}), n, f1);
  }
}

/// Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
[[nodiscard]] int64_t xa_air_r5_scan_flags(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t fl) {
  if ((b >= nb) || (fl == int64_t{255})) {
    return fl;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto f1 = al_if(al_truthy(xa_air_v_has_attr_p(at, "loop-header")), [&]() { return (fl | int64_t{1}); }, [&]() { return fl; });
    const auto f2 = al_if(al_truthy(xa_air_v_has_attr_p(at, "cold")), [&]() { return (f1 | int64_t{128}); }, [&]() { return f1; });
    return xa_air_r5_scan_flags(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5_scan_iv(iv, int64_t{0}, al_len(iv), f2)
    );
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

/// Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
/// parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
/// in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
/// Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
/// Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
// local
[[nodiscard]] int64_t xa_air_r19nn_edge_lim(int64_t p, int64_t tb, std::string tbnm, int64_t j, std::string pnm, std::vector<AlVal> blks, auto bi, auto def_m, auto m, auto idom, int64_t nb) {
  const auto tm = xa_air_blk_term(al_vec_ref(blks, p));
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  return xa_air_r19nn_ops_lim(
    tas,
    p,
    tb,
    tbnm,
    j,
    pnm,
    blks,
    bi,
    def_m,
    m,
    idom,
    nb,
    int64_t{-3}
  );
}

// local
[[nodiscard]] int64_t xa_air_r19nn_ops_lim(auto ops, int64_t p, int64_t tb, std::string tbnm, int64_t j, std::string pnm, std::vector<AlVal> blks, auto bi, auto def_m, auto m, auto idom, int64_t nb, int64_t best) {
  if (al_is_null(ops)) {
    if (best == int64_t{-3}) {
      return int64_t{-1};
    } else {
      return best;
    }
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), tbnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if (!(j < xa_list_len(as))) {
        return int64_t{-1};
      } else {
        const auto op = al_nth(j, as);
        const auto ot = xa_air_v_op_tag(op);
        const auto el = [&]() -> AlVal {
          if (al_eq(ot, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), pnm)) {
            return int64_t{-2};
          } else if (al_eq(ot, al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) &&
            (xa_air_v_op_arg1(op) >= int64_t{0}) &&
            (xa_air_v_op_arg1(op) < int64_t{67108864})) {
            return al_fx_add(xa_air_v_op_arg1(op), int64_t{1});
          } else if (al_eq(ot, al_sym("var"))) {
            return xa_air_r17sf_edge_ult_lim(p, tb, xa_air_v_op_arg1(op), blks, bi, def_m, m, idom, nb);
          } else {
            return int64_t{-1};
          }
        }();
        if (el == int64_t{-1}) {
          return int64_t{-1};
        } else if (el == int64_t{-2}) {
          return xa_air_r19nn_ops_lim(
            al_tail(ops),
            p,
            tb,
            tbnm,
            j,
            pnm,
            blks,
            bi,
            def_m,
            m,
            idom,
            nb,
            ((best == int64_t{-3}) ? int64_t{-2} : best)
          );
        } else {
          return xa_air_r19nn_ops_lim(
            al_tail(ops),
            p,
            tb,
            tbnm,
            j,
            pnm,
            blks,
            bi,
            def_m,
            m,
            idom,
            nb,
            al_if((el > best), [&]() { return el; }, [&]() { return best; })
          );
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r19nn_ops_lim(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        p,
        tb,
        tbnm,
        j,
        pnm,
        blks,
        bi,
        def_m,
        m,
        idom,
        nb,
        best
      );
    } else {
      return xa_air_r19nn_ops_lim(
        al_tail(ops),
        p,
        tb,
        tbnm,
        j,
        pnm,
        blks,
        bi,
        def_m,
        m,
        idom,
        nb,
        best
      );
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r19nn_preds_lim(auto ps, int64_t tb, std::string tbnm, int64_t j, std::string pnm, std::vector<AlVal> blks, auto bi, auto def_m, auto m, auto idom, int64_t nb, int64_t hi) {
  if (al_is_null(ps)) {
    return hi;
  } else {
    const auto el = xa_air_r19nn_edge_lim(al_head(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb);
    if (el == int64_t{-1}) {
      return int64_t{-1};
    } else if (el == int64_t{-2}) {
      return xa_air_r19nn_preds_lim(al_tail(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, hi);
    } else {
      return xa_air_r19nn_preds_lim(
        al_tail(ps),
        tb,
        tbnm,
        j,
        pnm,
        blks,
        bi,
        def_m,
        m,
        idom,
        nb,
        al_if((el > hi), [&]() { return el; }, [&]() { return hi; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19nn_ps(auto ps, int64_t j, int64_t b, std::string bnm, auto preds, std::vector<AlVal> blks, auto bi, auto def_m, auto idom, int64_t nb, auto m, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(m, chg);
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    if ((!(al_equal(pty, "i64"))) || al_has(m, pnm)) {
      return xa_air_r19nn_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        b,
        bnm,
        preds,
        blks,
        bi,
        def_m,
        idom,
        nb,
        m,
        chg
      );
    } else {
      const auto hl = xa_air_r19nn_preds_lim(preds, b, bnm, j, pnm, blks, bi, def_m, m, idom, nb, int64_t{-2});
      if (hl > int64_t{0}) {
        return xa_air_r19nn_ps(
          al_tail(ps),
          al_fx_add(j, int64_t{1}),
          b,
          bnm,
          preds,
          blks,
          bi,
          def_m,
          idom,
          nb,
          al_put(m, pnm, al_cons(al_cons(b, hl), al_get(m, pnm))),
          true
        );
      } else {
        return xa_air_r19nn_ps(
          al_tail(ps),
          al_fx_add(j, int64_t{1}),
          b,
          bnm,
          preds,
          blks,
          bi,
          def_m,
          idom,
          nb,
          m,
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19nn_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto preds_m, auto def_m, auto idom, auto it, auto m, auto chg) {
  if (b >= nb) {
    return al_cons(m, chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto ps = xa_air_blk_params(blk);
    const auto pr = al_get(preds_m, b);
    if ((b == int64_t{0}) ||
      al_is_null(ps) ||
      al_is_null(pr) ||
      al_has(it, bnm) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
      return xa_air_r19nn_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        preds_m,
        def_m,
        idom,
        it,
        m,
        chg
      );
    } else {
      const auto r = xa_air_r19nn_ps(ps, int64_t{0}, b, bnm, pr, blks, bi, def_m, idom, nb, m, chg);
      return xa_air_r19nn_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        preds_m,
        def_m,
        idom,
        it,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r19_nn_bparams(std::vector<AlVal> blks, int64_t nb, auto bi, auto preds_m, auto def_m, auto idom, auto m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return m;
  } else {
    const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    const auto r = xa_air_r19nn_blks(blks, int64_t{1}, nb, bi, preds_m, def_m, idom, it, m, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_r19_nn_bparams(
        blks,
        nb,
        bi,
        preds_m,
        def_m,
        idom,
        al_head(r),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return al_head(r);
    }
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

// local
[[nodiscard]] bool xa_air_r19sb_u64_ge_p(int64_t s, int64_t n) {
  return ((n > int64_t{0}) && ((s < int64_t{0}) || (s >= n)));
}

/// Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil.
// local
[[nodiscard]] AlVal xa_air_r19sb_match_cmp(auto ins) {
  if (al_is_null(ins) || (!al_is_null(xa_air_inst_facts(ins)))) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) && (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto ne = al_equal(op, "l.ne");
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) {
        return al_list(ne, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
      } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) {
        return al_list(ne, xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`).
// local
[[nodiscard]] bool xa_air_r19sb_ops_sdom_p(auto ops, int64_t hbid, auto vt, auto idom, int64_t nb) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (!(al_eq(tg, al_sym("var")))) {
      return xa_air_r19sb_ops_sdom_p(al_tail(ops), hbid, vt, idom, nb);
    } else {
      const auto ve = al_get(vt, xa_air_v_op_arg1(op));
      const auto db = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
      if (al_is_int(db) &&
        (db >= int64_t{0}) &&
        (!(db == hbid)) &&
        al_truthy(xa_air_r1_dom_p(db, hbid, idom, nb))) {
        return xa_air_r19sb_ops_sdom_p(al_tail(ops), hbid, vt, idom, nb);
      } else {
        return false;
      }
    }
  }
}

/// Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil.
// local
[[nodiscard]] AlVal xa_air_r19sb_find_xp(auto ps, std::string xnm, auto def_m, int64_t j) {
  const auto ins = al_get(def_m, xnm);
  const auto vb_p = ((!al_is_null(ins)) &&
    al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
    al_is_pair(xa_air_inst_args(ins)) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("var")));
  const auto tgt = al_if(al_truthy(vb_p), [&]() { return xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))); }, [&]() { return xnm; });
  return xa_air_r19sb_pidx_l(ps, tgt, vb_p, j);
}

// local
[[nodiscard]] AlVal xa_air_r19sb_pidx_l(auto ps, std::string tgt, auto vb_p, int64_t j) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_equal(xa_air_v_param_name(p), tgt) &&
      al_equal(al_str(xa_air_v_param_type(p)), (al_truthy(vb_p) ? "val" : "i64"))) {
      return al_cons(j, vb_p);
    } else {
      return xa_air_r19sb_pidx_l(al_tail(ps), tgt, vb_p, al_fx_add(j, int64_t{1}));
    }
  }
}

/// Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
/// or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
// local
[[nodiscard]] AlVal xa_air_r19sb_edge_vnm(auto a_op, auto vb_p, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(a_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(a_op);
    if (!al_truthy(vb_p)) {
      return vn;
    } else {
      const auto ins = al_get(def_m, vn);
      if ((!al_is_null(ins)) &&
        al_truthy(xa_air_opt_r16_fixword_tag0_p(ins)) &&
        al_is_pair(xa_air_inst_args(ins)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("var"))) {
        return xa_air_v_op_arg1(al_head(xa_air_inst_args(ins)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
/// return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
// local
[[nodiscard]] AlVal xa_air_r19sb_chk_pred(int64_t pb, std::vector<AlVal> blks, std::string hnm, int64_t pidx, auto vb_p, int64_t n, auto def_m) {
  const auto blk = al_vec_ref(blks, pb);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_equal(top, "br") &&
    (xa_list_len(tas) == int64_t{3}) &&
    al_is_null(xa_air_term_attrs(tm)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
    const auto r1 = al_nth(int64_t{1}, tas);
    const auto r2 = al_nth(int64_t{2}, tas);
    const auto t1 = al_if(al_eq(xa_air_v_op_tag(r1), al_sym("blk-ref")), [&]() { return al_str(xa_air_v_op_arg1(r1)); }, [&]() { return ""; });
    const auto t2 = al_if(al_eq(xa_air_v_op_tag(r2), al_sym("blk-ref")), [&]() { return al_str(xa_air_v_op_arg1(r2)); }, [&]() { return ""; });
    const auto in1 = al_equal(t1, hnm);
    const auto in2 = al_equal(t2, hnm);
    if ((al_truthy(in1) && al_truthy(in2)) || ((!al_truthy(in1)) && (!al_truthy(in2)))) {
      return nullptr;
    } else {
      const auto href = al_if(al_truthy(in1), [&]() { return r1; }, [&]() { return r2; });
      const auto eref = al_if(al_truthy(in1), [&]() { return r2; }, [&]() { return r1; });
      const auto has = xa_air_v_op_arg2(href);
      const auto a0 = al_if((pidx < xa_list_len(has)), [&]() { return al_nth(pidx, has); }, [&]() { return nullptr; });
      const auto vnm = al_if(al_is_null(a0), [&]() { return nullptr; }, [&]() { return xa_air_r19sb_edge_vnm(a0, vb_p, def_m); });
      const auto cm = xa_air_r19sb_match_cmp(al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))));
      if ((!al_is_null(vnm)) &&
        (!al_is_null(cm)) &&
        al_equal(al_nth(int64_t{1}, cm), vnm) &&
        al_eq(al_nth(int64_t{0}, cm), in1) &&
        xa_air_r19sb_u64_ge_p(al_nth(int64_t{2}, cm), n)) {
        return al_list(al_sym("guard"), pb, al_nth(int64_t{2}, cm), eref, href);
      } else if (!al_is_null(a0)) {
        return al_list(al_sym("maybe"), pb, a0, vnm);
      } else {
        return nullptr;
      }
    }
  } else if (al_equal(top, "jump") &&
    (xa_list_len(tas) == int64_t{1}) &&
    al_is_null(xa_air_term_attrs(tm)) &&
    al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), hnm)) {
    const auto has = xa_air_v_op_arg2(al_head(tas));
    if (pidx < xa_list_len(has)) {
      const auto a0 = al_nth(pidx, has);
      return al_list(al_sym("maybe"), pb, a0, xa_air_r19sb_edge_vnm(a0, vb_p, def_m));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r19sb_all_preds(auto ps, std::vector<AlVal> blks, std::string hnm, int64_t pidx, auto vb_p, int64_t n, auto def_m, auto s_cur, auto e_cur, auto gs, auto ms) {
  if (al_is_null(ps)) {
    if (al_is_null(gs) || al_is_null(e_cur)) {
      return nullptr;
    } else {
      return al_list(s_cur, e_cur, gs, ms);
    }
  } else {
    const auto r = xa_air_r19sb_chk_pred(al_head(ps), blks, hnm, pidx, vb_p, n, def_m);
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_eq(al_head(r), al_sym("guard"))) {
      const auto sv = al_nth(int64_t{2}, r);
      const auto er = al_nth(int64_t{3}, r);
      if (al_is_null(e_cur) || ((sv == s_cur) && al_equal(er, e_cur))) {
        return xa_air_r19sb_all_preds(
          al_tail(ps),
          blks,
          hnm,
          pidx,
          vb_p,
          n,
          def_m,
          sv,
          er,
          al_cons(r, gs),
          ms
        );
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r19sb_all_preds(
        al_tail(ps),
        blks,
        hnm,
        pidx,
        vb_p,
        n,
        def_m,
        s_cur,
        e_cur,
        gs,
        al_cons(r, ms)
      );
    }
  }
}

/// Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`.
// local
[[nodiscard]] bool xa_air_r19sb_maybes_ok_p(auto ms, int64_t s, auto nn_m, auto idom, int64_t nb) {
  if (al_is_null(ms)) {
    return true;
  } else {
    const auto m = al_head(ms);
    const auto pb = al_nth(int64_t{1}, m);
    const auto a0 = al_nth(int64_t{2}, m);
    const auto vnm = al_nth(int64_t{3}, m);
    const auto tg = xa_air_v_op_tag(a0);
    if (al_eq(tg, al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
      (!(xa_air_v_op_arg1(a0) == s))) {
      return xa_air_r19sb_maybes_ok_p(al_tail(ms), s, nn_m, idom, nb);
    } else if (!al_is_null(vnm)) {
      const auto du = xa_air_r17sf_dom_ub(al_get(nn_m, vnm), pb, idom, nb, int64_t{-1});
      if ((du >= int64_t{0}) && ((s < int64_t{0}) || (s > du))) {
        return xa_air_r19sb_maybes_ok_p(al_tail(ms), s, nn_m, idom, nb);
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19sb_apply_guards(auto gs, std::vector<AlVal> blks, auto edits) {
  if (al_is_null(gs)) {
    return edits;
  } else {
    const auto g = al_head(gs);
    const auto pb = al_nth(int64_t{1}, g);
    const auto href = al_nth(int64_t{4}, g);
    const auto blk = al_vec_ref(blks, pb);
    const auto tm = xa_air_blk_term(blk);
    return xa_air_r19sb_apply_guards(
      al_tail(gs),
      blks,
      al_put(edits, pb, xa_air_mk_blk(
        pb,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        xa_air_mk_term("jump", al_list(href), xa_air_term_src(tm), nullptr),
        xa_air_blk_attrs(blk)
      ))
    );
  }
}

/// True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
/// move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
// local
[[nodiscard]] bool xa_air_r19sb_no_gdom_p(auto gs, int64_t b, int64_t ebid, auto idom, int64_t nb) {
  if (al_is_null(gs)) {
    return true;
  } else {
    const auto pb = al_nth(int64_t{1}, al_head(gs));
    if (al_truthy(xa_air_r1_dom_p(pb, ebid, idom, nb)) &&
      (!(al_truthy(xa_air_r1_dom_p(pb, b, idom, nb))))) {
      return false;
    } else {
      return xa_air_r19sb_no_gdom_p(al_tail(gs), b, ebid, idom, nb);
    }
  }
}

/// True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
/// other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
// local
[[nodiscard]] bool xa_air_r19sb_ps_safe_p(auto ps, int64_t j, int64_t pidx, auto vb_p) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto fs = xa_air_v_param_facts(al_head(ps));
    if (al_truthy([&]() -> AlVal {
      if (j == pidx) {
        return al_or(
          al_is_null(fs),
          [&]() -> AlVal {
            return al_and(
              vb_p,
              [&]() -> AlVal {
                return (al_is_null(al_tail(fs)) && al_equal(al_str(al_head(fs)), "fix"));
              }
            );
          }
        );
      } else {
        return (!(al_truthy(xa_air_v_has_fact_p(fs, "range"))));
      }
    }())) {
      return xa_air_r19sb_ps_safe_p(al_tail(ps), al_fx_add(j, int64_t{1}), pidx, vb_p);
    } else {
      return false;
    }
  }
}

/// Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!).
// local
[[nodiscard]] AlVal xa_air_r19sb_try_hdr(int64_t b, std::vector<AlVal> blks, int64_t nb, auto preds_m, auto vt, auto bi, auto def_m, auto nn_m, auto idom, auto it, int64_t seq) {
  const auto blk = al_vec_ref(blks, b);
  const auto at = xa_air_blk_attrs(blk);
  const auto ps = xa_air_blk_params(blk);
  const auto iv = xa_air_blk_insts(blk);
  const auto k = al_len(iv);
  const auto tm = xa_air_blk_term(blk);
  const auto hnm = al_str(xa_air_blk_name(blk));
  const auto pr = al_get(preds_m, b);
  if (!((b > int64_t{0}) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
    (!(al_has(it, hnm))) &&
    al_is_pair(ps) &&
    al_is_pair(pr) &&
    al_is_pair(al_tail(pr)) &&
    (k >= int64_t{1}) &&
    (k <= int64_t{8}) &&
    xa_air_r19sb_pure_pre_p(iv, int64_t{0}, al_fx_sub(k, int64_t{1})) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    al_is_null(xa_air_term_attrs(tm)) &&
    (xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, al_fx_sub(k, int64_t{1}));
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto tas = xa_air_term_args(tm);
    const auto c_op = al_nth(int64_t{0}, tas);
    const auto t_ref = al_nth(int64_t{1}, tas);
    const auto f_ref = al_nth(int64_t{2}, tas);
    if (!(al_equal(op, "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) > int64_t{0}) &&
      al_eq(xa_air_v_op_tag(c_op), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(c_op), xa_air_v_dst_name(al_head(ds))) &&
      al_eq(xa_air_v_op_tag(f_ref), al_sym("blk-ref")))) {
      return nullptr;
    } else {
      const auto xnm = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto xp = xa_air_r19sb_find_xp(ps, xnm, def_m, int64_t{0});
      if (al_is_null(xp)) {
        return nullptr;
      } else {
        const auto pidx = al_head(xp);
        const auto vb_p = al_tail(xp);
        const auto n = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        const auto ar = xa_air_r19sb_all_preds(
          pr,
          blks,
          hnm,
          pidx,
          vb_p,
          n,
          def_m,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr
        );
        const auto ebid = al_if(((!al_is_null(ar)) && al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ar)), al_sym("blk-ref"))), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, ar)))); }, [&]() { return nullptr; });
        if (al_is_null(ar) ||
          al_is_null(ebid) ||
          (!(xa_air_r19sb_ps_safe_p(ps, int64_t{0}, pidx, vb_p))) ||
          (!(xa_air_r19sb_no_gdom_p(al_nth(int64_t{2}, ar), b, ebid, idom, nb))) ||
          (!(xa_air_r19sb_maybes_ok_p(al_nth(int64_t{3}, ar), al_nth(int64_t{0}, ar), nn_m, idom, nb))) ||
          (!(xa_air_r19sb_ops_sdom_p(xa_air_v_op_arg2(al_nth(int64_t{1}, ar)), b, vt, idom, nb)))) {
          return nullptr;
        } else {
          const auto sv = al_nth(int64_t{0}, ar);
          const auto eref = al_nth(int64_t{1}, ar);
          const auto gs = al_nth(int64_t{2}, ar);
          const auto cs_bnm = al_cat("_r19sb_chk_", al_str(seq));
          const auto cs_vnm = al_cat("_r19sb_eq_", al_str(seq));
          if (al_has(vt, cs_vnm) || al_has(bi, cs_bnm)) {
            return nullptr;
          } else {
            const auto cs_blk = xa_air_mk_blk(
              int64_t{-1},
              cs_bnm,
              nullptr,
              std::vector<AlVal>{
                xa_air_mk_inst(
                  al_list(al_list(cs_vnm, "b1")),
                  "l.eq",
                  al_list(al_list(al_sym("var"), xnm), al_list(al_sym("imm-i"), sv)),
                  nullptr,
                  xa_air_inst_src(ins),
                  nullptr
                ),
              },
              xa_air_mk_term(
                "br",
                al_list(al_list(al_sym("var"), cs_vnm), eref, f_ref),
                xa_air_term_src(tm),
                nullptr
              ),
              al_list("cold")
            );
            const auto nh_blk = xa_air_mk_blk(
              b,
              hnm,
              ps,
              iv,
              xa_air_mk_term(
                "br",
                al_list(c_op, t_ref, al_list(al_sym("blk-ref"), cs_bnm, nullptr)),
                xa_air_term_src(tm),
                nullptr
              ),
              at
            );
            const auto ed0 = xa_air_r19sb_apply_guards(gs, blks, al_put(AlMap{}, b, nh_blk));
            return al_cons(ed0, cs_blk);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19sb_pure_pre_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.const"))) {
      return xa_air_r19sb_pure_pre_p(iv, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
/// and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
// local
[[nodiscard]] AlVal xa_air_r19ll_lk_facts(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    return xa_air_r19ll_lk_facts(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          (al_equal(al_str(al_head(f)), "kind") || al_equal(al_str(al_head(f)), "len-is"))) {
          return al_cons(f, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

// local
[[nodiscard]] bool xa_air_r19ll_rets_loop(std::vector<AlVal> cblks, int64_t b, int64_t nb, auto cvaltbl, std::string p0nm, auto a0_lk, auto need_facts) {
  if (b >= nb) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(cblks, b));
    if ((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")) {
      const auto rv = al_head(xa_air_term_args(tm));
      const auto hf0 = xa_air_opt_ll_arg_facts(rv, cvaltbl, cblks);
      const auto hf = [&]() -> AlVal {
        if (al_is_pair(a0_lk) &&
          al_eq(xa_air_v_op_tag(rv), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(rv), p0nm)) {
          return xa_append_fast(a0_lk, hf0);
        } else {
          return hf0;
        }
      }();
      if (al_truthy(xa_air_opt_ll_facts_cover_p(need_facts, hf))) {
        return xa_air_r19ll_rets_loop(
          cblks,
          al_fx_add(b, int64_t{1}),
          nb,
          cvaltbl,
          p0nm,
          a0_lk,
          need_facts
        );
      } else {
        return false;
      }
    } else {
      return xa_air_r19ll_rets_loop(
        cblks,
        al_fx_add(b, int64_t{1}),
        nb,
        cvaltbl,
        p0nm,
        a0_lk,
        need_facts
      );
    }
  }
}

/// True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged.
// local
[[nodiscard]] bool xa_air_r19ll_p0_edges_self_p(auto eds, std::string p0nm) {
  if (al_is_null(eds)) {
    return true;
  } else {
    const auto op = al_tail(al_head(eds));
    if (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), p0nm)) {
      return xa_air_r19ll_p0_edges_self_p(al_tail(eds), p0nm);
    } else {
      return false;
    }
  }
}

[[nodiscard]] bool xa_air_r19ll_rets_cover_p(auto cfn, std::vector<AlVal> cblks, auto cargs, auto caller_vt, auto caller_blks, auto need_facts) {
  if (al_is_null(need_facts)) {
    return true;
  } else {
    const auto cnb = al_len(cblks);
    const auto cps = xa_air_fn_params(cfn);
    const auto p0nm = al_if(al_is_pair(cps), [&]() { return xa_air_v_param_name(al_head(cps)); }, [&]() { return ""; });
    const auto a0_lk = [&]() -> AlVal {
      if (al_is_pair(cargs) &&
        (al_len(p0nm) > int64_t{0}) &&
        xa_air_r19ll_p0_edges_self_p(
          xa_air_uiv_in_edges(
            cblks,
            int64_t{0},
            cnb,
            al_str(xa_air_blk_name(al_at_c<0>(cblks))),
            int64_t{0},
            nullptr
          ),
          p0nm
        ) &&
        al_truthy(xa_air_r18lp_hdr_safe_p_ex(cfn, cblks, cnb, AlMap{}, true))) {
        return xa_air_r19ll_lk_facts(
          xa_air_opt_ll_arg_facts(al_head(cargs), caller_vt, caller_blks),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_r19ll_rets_loop(
      cblks,
      int64_t{0},
      cnb,
      xa_air_fn_valtbl(cfn),
      p0nm,
      a0_lk,
      need_facts
    );
  }
}

/// True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`.
// local
[[nodiscard]] bool xa_air_r19sb_tbid_no_bps_p(int64_t tbid, int64_t bid, std::vector<AlVal> blks, auto bi, auto bp_m) {
  return xa_air_r19sb_bfs_nobp(al_list(tbid), bid, blks, bi, bp_m, AlMap{});
}

// local
[[nodiscard]] bool xa_air_r19sb_bfs_nobp(auto wl, int64_t bid, std::vector<AlVal> blks, auto bi, auto bp_m, auto seen) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto cur = al_head(wl);
    if ((cur == bid) || al_has(seen, cur)) {
      return xa_air_r19sb_bfs_nobp(al_tail(wl), bid, blks, bi, bp_m, seen);
    } else {
      const auto blk = al_vec_ref(blks, cur);
      const auto iv = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      if (xa_air_r19ve_iv_no_forb_p(iv, int64_t{0}, al_len(iv), bp_m) &&
        (al_is_null(tm) || xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), bp_m))) {
        return xa_air_r19sb_bfs_nobp(
          al_if(al_is_null(tm), [&]() { return al_tail(wl); }, [&]() { return xa_air_r3db_targs(xa_air_term_args(tm), bi, al_tail(wl)); }),
          bid,
          blks,
          bi,
          bp_m,
          al_put(seen, cur, true)
        );
      } else {
        return false;
      }
    }
  }
}

/// Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil.
// local
[[nodiscard]] AlVal xa_air_r19sb_bp_sm(auto bps, auto bargs, auto sm) {
  if (al_is_null(bps) && al_is_null(bargs)) {
    return sm;
  } else if (al_is_null(bps) || al_is_null(bargs)) {
    return nullptr;
  } else {
    return xa_air_r19sb_bp_sm(
      al_tail(bps),
      al_tail(bargs),
      al_put(sm, xa_air_v_param_name(al_head(bps)), al_head(bargs))
    );
  }
}

/// Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
/// and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
/// with `N > 0 && (S < 0 || S >= N)`.
/// - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
/// - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
///   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
///   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
// local
[[nodiscard]] AlVal xa_air_r19sb_try_hfirst(int64_t b, std::vector<AlVal> blks, int64_t nb, auto preds_m, auto vt, auto bi, auto uc_m, auto idom, auto it, int64_t seq) {
  const auto blk = al_vec_ref(blks, b);
  const auto at = xa_air_blk_attrs(blk);
  const auto iv = xa_air_blk_insts(blk);
  const auto k = al_len(iv);
  const auto tm = xa_air_blk_term(blk);
  const auto hnm = al_str(xa_air_blk_name(blk));
  if (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
    (!(al_has(it, hnm))) &&
    (k >= int64_t{1}) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    al_is_null(xa_air_term_attrs(tm)) &&
    (xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto ci = al_vec_ref(iv, al_fx_sub(k, int64_t{1}));
    const auto cds = xa_air_inst_dsts(ci);
    const auto cm = xa_air_r19sb_match_cmp(ci);
    const auto tas = xa_air_term_args(tm);
    const auto cdnm = al_if((al_is_pair(cds) && al_is_null(al_tail(cds))), [&]() { return xa_air_v_dst_name(al_head(cds)); }, [&]() { return ""; });
    if (!((!al_is_null(cm)) &&
      (al_len(cdnm) > int64_t{0}) &&
      al_equal(al_get(uc_m, cdnm), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cdnm))) {
      return nullptr;
    } else {
      const auto is_ne = al_nth(int64_t{0}, cm);
      const auto xnm = al_nth(int64_t{1}, cm);
      const auto sv = al_nth(int64_t{2}, cm);
      const auto eref = al_if(al_truthy(is_ne), [&]() { return al_nth(int64_t{2}, tas); }, [&]() { return al_nth(int64_t{1}, tas); });
      const auto bref = al_if(al_truthy(is_ne), [&]() { return al_nth(int64_t{1}, tas); }, [&]() { return al_nth(int64_t{2}, tas); });
      const auto bnm = al_if(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")), [&]() { return al_str(xa_air_v_op_arg1(bref)); }, [&]() { return ""; });
      const auto bargs = al_if(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")), [&]() { return xa_air_v_op_arg2(bref); }, [&]() { return nullptr; });
      const auto bid = al_if((al_len(bnm) > int64_t{0}), [&]() { return al_get(bi, bnm); }, [&]() { return nullptr; });
      if (al_is_null(bid) ||
        (bid == b) ||
        al_has(it, bnm) ||
        (al_eq(xa_air_v_op_tag(eref), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(eref)), bnm))) {
        return nullptr;
      } else {
        const auto bblk = al_vec_ref(blks, bid);
        const auto bat = xa_air_blk_attrs(bblk);
        const auto bps = xa_air_blk_params(bblk);
        const auto biv = xa_air_blk_insts(bblk);
        const auto bk = al_len(biv);
        const auto btm = xa_air_blk_term(bblk);
        const auto one_pred = (al_is_null(bps) &&
          (xa_list_len(al_get(preds_m, bid)) == int64_t{1}) &&
          (!(al_truthy(xa_air_v_has_attr_p(bat, "loop-header")))));
        const auto bp_sm = al_if(al_is_null(bps), [&]() { return AlMap{}; }, [&]() { return xa_air_r19sb_bp_sm(bps, bargs, AlMap{}); });
        if (!((!al_is_null(bp_sm)) &&
          (!(al_truthy(xa_air_v_has_attr_p(bat, "handler")))) &&
          (bk >= int64_t{1}) &&
          (bk <= int64_t{8}) &&
          (al_truthy(one_pred) || (bk == int64_t{1})) &&
          xa_air_r19sb_pure_pre_p(biv, int64_t{0}, al_fx_sub(bk, int64_t{1})) &&
          (!al_is_null(btm)) &&
          al_equal(al_str(xa_air_term_op(btm)), "br") &&
          al_is_null(xa_air_term_attrs(btm)) &&
          (xa_list_len(xa_air_term_args(btm)) == int64_t{3}))) {
          return nullptr;
        } else {
          const auto ui = al_vec_ref(biv, al_fx_sub(bk, int64_t{1}));
          const auto uas = xa_air_inst_args(ui);
          const auto uds = xa_air_inst_dsts(ui);
          const auto btas = xa_air_term_args(btm);
          const auto tref0 = al_nth(int64_t{1}, btas);
          const auto tbid = al_if(al_eq(xa_air_v_op_tag(tref0), al_sym("blk-ref")), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(tref0))); }, [&]() { return nullptr; });
          const auto udnm = al_if((al_is_pair(uds) && al_is_null(al_tail(uds))), [&]() { return xa_air_v_dst_name(al_head(uds)); }, [&]() { return ""; });
          if (!(al_equal(al_str(xa_air_inst_op(ui)), "l.ult") &&
            (xa_list_len(uas) == int64_t{2}) &&
            (al_len(udnm) > int64_t{0}) &&
            al_equal(al_get(uc_m, udnm), int64_t{1}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, uas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, uas)), xnm) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, uas)), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, uas)))) &&
            xa_air_r19sb_u64_ge_p(sv, xa_air_v_op_arg1(al_nth(int64_t{1}, uas))) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, btas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, btas)), udnm) &&
            (!al_is_null(tbid)) &&
            (!(tbid == bid)) &&
            (al_is_null(bps) ||
              ((!(al_has(xa_air_r18al_pnames(bps, AlMap{}), xnm))) &&
                ((!(al_truthy(xa_air_r1_dom_p(bid, tbid, idom, nb)))) ||
                  xa_air_r19sb_tbid_no_bps_p(tbid, bid, blks, bi, xa_air_r18al_pnames(bps, AlMap{}))))))) {
            return nullptr;
          } else if (al_truthy(one_pred)) {
            const auto hiv_pre = xa_air_opt_ll_vec_slice(iv, int64_t{0}, al_fx_sub(k, int64_t{1}), nullptr);
            const auto nh_iv = xa_air_opt_licm_vec_append(
              hiv_pre,
              int64_t{0},
              al_len(hiv_pre),
              xa_air_vec_to_list(biv, int64_t{0}, bk, nullptr),
              nullptr
            );
            const auto nh_blk = xa_air_mk_blk(
              b,
              hnm,
              xa_air_blk_params(blk),
              nh_iv,
              xa_air_mk_term(
                "br",
                al_list(al_nth(int64_t{0}, btas), tref0, al_list(al_sym("blk-ref"), bnm, nullptr)),
                xa_air_term_src(tm),
                nullptr
              ),
              at
            );
            const auto nb_at = al_if(al_truthy(xa_air_v_has_attr_p(bat, "cold")), [&]() { return bat; }, [&]() { return al_cons("cold", bat); });
            const auto nb_blk = xa_air_mk_blk(
              bid,
              bnm,
              nullptr,
              std::vector<AlVal>{ci},
              xa_air_mk_term(
                "br",
                al_list(
                  al_nth(int64_t{0}, tas),
                  al_if(al_truthy(is_ne), [&]() { return al_nth(int64_t{2}, btas); }, [&]() { return eref; }),
                  al_if(al_truthy(is_ne), [&]() { return eref; }, [&]() { return al_nth(int64_t{2}, btas); })
                ),
                xa_air_term_src(btm),
                nullptr
              ),
              nb_at
            );
            return al_cons(al_put(al_put(AlMap{}, b, nh_blk), bid, nb_blk), nullptr);
          } else {
            const auto cs_bnm = al_cat("_r19sb_hf_", al_str(seq));
            const auto cu_vnm = al_cat("_r19sb_hu_", al_str(seq));
            const auto tref1 = [&]() -> AlVal {
              if (al_is_null(bps)) {
                return tref0;
              } else {
                return al_list(
                  al_sym("blk-ref"),
                  xa_air_v_op_arg1(tref0),
                  xa_air_opt_subst_ops(xa_air_v_op_arg2(tref0), bp_sm, nullptr)
                );
              }
            }();
            const auto f_tgt = al_if(al_is_null(bps), [&]() { return al_nth(int64_t{2}, btas); }, [&]() { return bref; });
            if (al_has(vt, cu_vnm) || al_has(bi, cs_bnm)) {
              return nullptr;
            } else {
              const auto nui = xa_air_mk_inst(
                al_list(al_list(cu_vnm, "b1")),
                "l.ult",
                uas,
                nullptr,
                xa_air_inst_src(ui),
                nullptr
              );
              const auto hiv_pre = xa_air_opt_ll_vec_slice(iv, int64_t{0}, al_fx_sub(k, int64_t{1}), nullptr);
              const auto nh_iv = xa_air_opt_licm_vec_append(hiv_pre, int64_t{0}, al_len(hiv_pre), al_list(nui), nullptr);
              const auto nh_blk = xa_air_mk_blk(
                b,
                hnm,
                xa_air_blk_params(blk),
                nh_iv,
                xa_air_mk_term(
                  "br",
                  al_list(
                    al_list(al_sym("var"), cu_vnm),
                    tref1,
                    al_list(al_sym("blk-ref"), cs_bnm, nullptr)
                  ),
                  xa_air_term_src(tm),
                  nullptr
                ),
                at
              );
              const auto cs_blk = xa_air_mk_blk(
                int64_t{-1},
                cs_bnm,
                nullptr,
                std::vector<AlVal>{ci},
                xa_air_mk_term(
                  "br",
                  al_list(
                    al_nth(int64_t{0}, tas),
                    al_if(al_truthy(is_ne), [&]() { return f_tgt; }, [&]() { return eref; }),
                    al_if(al_truthy(is_ne), [&]() { return eref; }, [&]() { return f_tgt; })
                  ),
                  xa_air_term_src(btm),
                  nullptr
                ),
                al_list("cold")
              );
              return al_cons(al_put(AlMap{}, b, nh_blk), cs_blk);
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_vec_to_list(std::vector<AlVal> v, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_vec_to_list(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r19sb_scan(std::vector<AlVal> blks, int64_t b, int64_t nb, auto preds_m, auto vt, auto bi, auto uc_m, auto def_m, auto nn_m, auto idom, auto it, int64_t seq) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto h0 = xa_air_r19sb_try_hfirst(b, blks, nb, preds_m, vt, bi, uc_m, idom, it, seq);
    const auto hit = al_if((!al_is_null(h0)), [&]() { return h0; }, [&]() { return xa_air_r19sb_try_hdr(b, blks, nb, preds_m, vt, bi, def_m, nn_m, idom, it, seq); });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_r19sb_scan(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        preds_m,
        vt,
        bi,
        uc_m,
        def_m,
        nn_m,
        idom,
        it,
        al_fx_add(seq, int64_t{1})
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19sb_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto uc_m = xa_air_opt_count_uses_blks(blks, int64_t{0}, nb, AlMap{});
      const auto nn0 = xa_air_r17sf_scan_nn(
        blks,
        int64_t{0},
        nb,
        bi,
        preds_m,
        def_m,
        xa_air_r17sf_param_nn(xa_air_fn_params(fn), AlMap{})
      );
      const auto nn_m = xa_air_r17sf_scan_nn_joins(blks, int64_t{0}, nb, bi, preds_m, def_m, idom, nn0);
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto hit = xa_air_r19sb_scan(
        blks,
        int64_t{0},
        nb,
        preds_m,
        vt,
        bi,
        uc_m,
        def_m,
        nn_m,
        idom,
        it,
        int64_t{0}
      );
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto bv1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_head(hit), nullptr);
        const auto bv2 = al_if(al_is_null(al_tail(hit)), [&]() { return bv1; }, [&]() { return xa_air_opt_licm_vec_append(bv1, int64_t{0}, al_len(bv1), al_list(al_tail(hit)), nullptr); });
        const auto nf = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, bv2));
        if (al_truthy(xa_air_opt_loop_fn_ok_p(nf))) {
          return xa_air_r19sb_rounds(nf, al_fx_sub(rem, int64_t{1}));
        } else {
          return fn;
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r19_sentinel_bce_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))) {
    return fn;
  } else {
    return xa_air_r19sb_rounds(fn, int64_t{4});
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_seed_op_p(std::string op) {
  return (al_equal(op, "l.sar") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.cvt.f64.i64") ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "h.const") ||
    al_equal(op, "l.val.bits"));
}

// local
[[nodiscard]] bool xa_air_r19ve_in_op_p(std::string op) {
  return (al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.bitcast"));
}

// local
[[nodiscard]] bool xa_air_r19ve_post_op_p(std::string op) {
  return (al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.select") ||
    al_equal(op, "h.const"));
}

// local
[[nodiscard]] bool xa_air_r19ve_iv_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto kind) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_truthy([&]() -> AlVal {
        if (al_eq(kind, al_sym("seed"))) {
          return xa_air_r19ve_seed_op_p(op);
        } else if (al_eq(kind, al_sym("in"))) {
          return (xa_air_r19ve_in_op_p(op) && al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "f64"));
        } else {
          return xa_air_r19ve_post_op_p(op);
        }
      }())) {
      return xa_air_r19ve_iv_ok_p(iv, al_fx_add(i, int64_t{1}), n, kind);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_blk_defset(auto blk, auto m) {
  const auto m1 = xa_air_r18al_pnames(xa_air_blk_params(blk), m);
  const auto iv = xa_air_blk_insts(blk);
  return xa_air_r19ve_iv_defset(iv, int64_t{0}, al_len(iv), m1);
}

// local
[[nodiscard]] AlVal xa_air_r19ve_iv_defset(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ds = xa_air_inst_dsts(al_vec_ref(iv, i));
    return xa_air_r19ve_iv_defset(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_pair(ds), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), true); }, [&]() { return m; })
    );
  }
}

/// Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil.
// local
[[nodiscard]] AlVal xa_air_r19ve_const_exit(auto blk, std::string post_nm) {
  const auto iv = xa_air_blk_insts(blk);
  const auto k = al_len(iv);
  const auto tm = xa_air_blk_term(blk);
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_is_null(xa_air_blk_params(blk)) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_null(xa_air_term_attrs(tm)) &&
    (xa_list_len(tas) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), post_nm) &&
    (xa_list_len(xa_air_v_op_arg2(al_head(tas))) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto rv = al_head(xa_air_v_op_arg2(al_head(tas)));
    if ((k == int64_t{0}) && al_eq(xa_air_v_op_tag(rv), al_sym("imm-i"))) {
      return al_cons(nullptr, rv);
    } else if ((k == int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(al_at_c<0>(iv))), "h.const") &&
      al_eq(xa_air_v_op_tag(rv), al_sym("var")) &&
      al_equal(xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_at_c<0>(iv)))), xa_air_v_op_arg1(rv))) {
      return al_cons(al_at_c<0>(iv), rv);
    } else {
      return nullptr;
    }
  }
}

/// Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`.
// local
[[nodiscard]] int64_t xa_air_r19ve_hin_iv_idx(auto ps, int64_t j, int64_t iv_i) {
  if (al_is_null(ps)) {
    return iv_i;
  } else {
    const auto ty = al_str(xa_air_v_param_type(al_head(ps)));
    if (al_equal(ty, "f64")) {
      return xa_air_r19ve_hin_iv_idx(al_tail(ps), al_fx_add(j, int64_t{1}), iv_i);
    } else if (al_equal(ty, "i64") && (iv_i < int64_t{0})) {
      return xa_air_r19ve_hin_iv_idx(al_tail(ps), al_fx_add(j, int64_t{1}), j);
    } else {
      return int64_t{-1};
    }
  }
}

/// Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity.
// local
[[nodiscard]] AlVal xa_air_r19ve_post_dag(auto wl, std::vector<AlVal> blks, auto bi, int64_t h_out, auto forb_m, auto seen, auto ord) {
  if (al_is_null(wl)) {
    return al_reverse(ord);
  } else {
    const auto b = al_head(wl);
    if (b == h_out) {
      return xa_air_r19ve_post_dag(al_tail(wl), blks, bi, h_out, forb_m, seen, ord);
    } else if (al_has(forb_m, b)) {
      return nullptr;
    } else if (al_has(seen, b)) {
      return xa_air_r19ve_post_dag(al_tail(wl), blks, bi, h_out, forb_m, seen, ord);
    } else if (xa_list_len(ord) >= int64_t{16}) {
      return nullptr;
    } else {
      const auto blk = al_vec_ref(blks, b);
      const auto at = xa_air_blk_attrs(blk);
      const auto iv = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
        al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
        (!(xa_air_r19ve_iv_ok_p(iv, int64_t{0}, al_len(iv), al_sym("post")))) ||
        (!(al_equal(top, "jump") || al_equal(top, "br"))) ||
        (!al_is_null(xa_air_term_attrs(tm)))) {
        return nullptr;
      } else {
        const auto nxt = xa_air_r3db_targs(xa_air_term_args(tm), bi, al_tail(wl));
        return xa_air_r19ve_post_dag(
          nxt,
          blks,
          bi,
          h_out,
          forb_m,
          al_put(seen, b, true),
          al_cons(b, ord)
        );
      }
    }
  }
}

/// Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params.
// local
[[nodiscard]] bool xa_air_r19ve_post_acyc_p(auto p_blks, std::vector<AlVal> blks, auto bi, int64_t h_out, int64_t post_b) {
  return xa_air_r19ve_post_acyc_l(p_blks, blks, bi, h_out, post_b, AlMap{});
}

// local
[[nodiscard]] bool xa_air_r19ve_post_acyc_l(auto rem, std::vector<AlVal> blks, auto bi, int64_t h_out, int64_t post_b, auto st) {
  if (al_is_null(rem)) {
    return true;
  } else {
    const auto b = al_head(rem);
    if ((!(b == post_b)) && al_is_pair(xa_air_blk_params(al_vec_ref(blks, b)))) {
      return false;
    } else {
      const auto s1 = xa_air_r19ve_dfs(b, blks, bi, h_out, st);
      if (al_is_null(s1)) {
        return false;
      } else {
        return xa_air_r19ve_post_acyc_l(al_tail(rem), blks, bi, h_out, post_b, s1);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_dfs(int64_t b, std::vector<AlVal> blks, auto bi, int64_t h_out, auto st) {
  if (b == h_out) {
    return st;
  } else if (al_eq(al_get(st, b), al_sym("done"))) {
    return st;
  } else if (al_eq(al_get(st, b), al_sym("gray"))) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto ts = xa_air_r3db_targs(xa_air_term_args(tm), bi, nullptr);
    const auto s1 = xa_air_r19ve_dfs_list(ts, blks, bi, h_out, al_put(st, b, al_sym("gray")));
    if (al_is_null(s1)) {
      return nullptr;
    } else {
      return al_put(s1, b, al_sym("done"));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_dfs_list(auto ts, std::vector<AlVal> blks, auto bi, int64_t h_out, auto st) {
  if (al_is_null(ts)) {
    return st;
  } else {
    const auto s1 = xa_air_r19ve_dfs(al_head(ts), blks, bi, h_out, st);
    if (al_is_null(s1)) {
      return nullptr;
    } else {
      return xa_air_r19ve_dfs_list(al_tail(ts), blks, bi, h_out, s1);
    }
  }
}

/// Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
/// Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
// local
[[nodiscard]] int64_t xa_air_r19ve_next_x_step(auto op, std::string xnm, auto x_val_p, auto def_m, auto inv_m) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return int64_t{-1};
  } else {
    const auto vn = xa_air_v_op_arg1(op);
    if (al_has(inv_m, vn)) {
      return int64_t{0};
    } else {
      const auto ins0 = al_get(def_m, vn);
      const auto ins = [&]() -> AlVal {
        if (al_truthy(x_val_p) &&
          (!al_is_null(ins0)) &&
          al_equal(al_str(xa_air_inst_op(ins0)), "l.fix.word") &&
          al_is_pair(xa_air_inst_args(ins0)) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins0))), al_sym("var"))) {
          return al_get(def_m, xa_air_v_op_arg1(al_head(xa_air_inst_args(ins0))));
        } else {
          return ins0;
        }
      }();
      if ((!al_is_null(ins)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
        (xa_list_len(xa_air_inst_args(ins)) == int64_t{2})) {
        const auto a0 = al_nth(int64_t{0}, xa_air_inst_args(ins));
        const auto a1 = al_nth(int64_t{1}, xa_air_inst_args(ins));
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(a0), xnm) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
          (xa_air_v_op_arg1(a1) > int64_t{0})) {
          return xa_air_v_op_arg1(a1);
        } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(a1), xnm) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
          (xa_air_v_op_arg1(a0) > int64_t{0})) {
          return xa_air_v_op_arg1(a0);
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`.
// local
[[nodiscard]] int64_t xa_air_r19ve_post_step(auto p_blks, std::vector<AlVal> blks, std::string hnm, std::string xnm, auto x_val_p, auto def_m, auto inv_m, int64_t st) {
  if (al_is_null(p_blks)) {
    return st;
  } else {
    const auto blk = al_vec_ref(blks, al_head(p_blks));
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    const auto tas = xa_air_term_args(tm);
    if (!(al_equal(top, "jump"))) {
      if (xa_air_r19ve_br_no_hout_p(tas, hnm)) {
        return xa_air_r19ve_post_step(al_tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st);
      } else {
        return int64_t{-1};
      }
    } else {
      const auto ref = al_head(tas);
      if (!(al_equal(al_str(xa_air_v_op_arg1(ref)), hnm))) {
        return xa_air_r19ve_post_step(al_tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st);
      } else {
        const auto as = xa_air_v_op_arg2(ref);
        const auto k = al_if(al_is_pair(as), [&]() { return xa_air_r19ve_next_x_step(al_head(as), xnm, x_val_p, def_m, inv_m); }, [&]() { return int64_t{-1}; });
        if (k < int64_t{0}) {
          return int64_t{-1};
        } else if (k == int64_t{0}) {
          return xa_air_r19ve_post_step(al_tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st);
        } else if ((st <= int64_t{0}) || (st == k)) {
          return xa_air_r19ve_post_step(al_tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, k);
        } else {
          return int64_t{-1};
        }
      }
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_br_no_hout_p(auto tas, std::string hnm) {
  return ((!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), hnm))) &&
    (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), hnm))));
}

/// Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs).
// local
[[nodiscard]] bool xa_air_r19ve_ops_no_forb_p(auto ops, auto forb_vars) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      if (al_has(forb_vars, xa_air_v_op_arg1(a))) {
        return false;
      } else {
        return xa_air_r19ve_ops_no_forb_p(al_tail(ops), forb_vars);
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r19ve_ops_no_forb_p(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), forb_vars);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r19ve_ops_no_forb_p(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), forb_vars);
    } else {
      return xa_air_r19ve_ops_no_forb_p(al_tail(ops), forb_vars);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_post_vars_ok_p(auto p_blks, std::vector<AlVal> blks, auto forb_vars) {
  if (al_is_null(p_blks)) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, al_head(p_blks));
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (xa_air_r19ve_iv_no_forb_p(iv, int64_t{0}, al_len(iv), forb_vars) &&
      xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), forb_vars)) {
      return xa_air_r19ve_post_vars_ok_p(al_tail(p_blks), blks, forb_vars);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_iv_no_forb_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto forb_vars) {
  if (i >= n) {
    return true;
  } else if (xa_air_r19ve_ops_no_forb_p(xa_air_inst_args(al_vec_ref(iv, i)), forb_vars)) {
    return xa_air_r19ve_iv_no_forb_p(iv, al_fx_add(i, int64_t{1}), n, forb_vars);
  } else {
    return false;
  }
}

/// Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set.
// local
[[nodiscard]] AlVal xa_air_r19ve_seed_taint(std::vector<AlVal> iv, int64_t i, int64_t n, std::string xnm, auto inv_m, auto loc_m, auto tnt_m) {
  if (i >= n) {
    return tnt_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    if (!(xa_air_r19ve_ops_in_p(as, inv_m, loc_m, xnm))) {
      return nullptr;
    } else {
      const auto tnt = xa_air_r19ve_ops_tnt_p(as, xnm, tnt_m);
      return xa_air_r19ve_seed_taint(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        xnm,
        inv_m,
        al_put(loc_m, dnm, true),
        al_if(al_truthy(tnt), [&]() { return al_put(tnt_m, dnm, true); }, [&]() { return tnt_m; })
      );
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_ops_in_p(auto ops, auto inv_m, auto loc_m, std::string xnm) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    if ((!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) ||
      al_truthy([&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(a);
        return (al_equal(vn, xnm) || al_has(inv_m, vn) || al_has(loc_m, vn));
      }())) {
      return xa_air_r19ve_ops_in_p(al_tail(ops), inv_m, loc_m, xnm);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_ops_tnt_p(auto ops, std::string xnm, auto tnt_m) {
  if (al_is_null(ops)) {
    return false;
  } else {
    const auto a = al_head(ops);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(a);
        return (al_equal(vn, xnm) || al_has(tnt_m, vn));
      }())) {
      return true;
    } else {
      return xa_air_r19ve_ops_tnt_p(al_tail(ops), xnm, tnt_m);
    }
  }
}

/// Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil.
// local
[[nodiscard]] AlVal xa_air_r19ve_in_ext_ops(auto ops, auto loc_m, auto tnt_m, auto vt, auto sd_v, auto inv_acc) {
  if (al_is_null(ops)) {
    return al_cons(sd_v, inv_acc);
  } else {
    const auto a = al_head(ops);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_air_r19ve_in_ext_ops(al_tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc);
    } else {
      const auto vn = xa_air_v_op_arg1(a);
      if (al_has(loc_m, vn)) {
        return xa_air_r19ve_in_ext_ops(al_tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc);
      } else if (!(al_equal(al_str(xa_air_v_op_type(a, vt)), "f64"))) {
        return nullptr;
      } else if (al_has(tnt_m, vn)) {
        if (al_is_null(sd_v) || al_equal(sd_v, vn)) {
          return xa_air_r19ve_in_ext_ops(al_tail(ops), loc_m, tnt_m, vt, vn, inv_acc);
        } else {
          return nullptr;
        }
      } else {
        return xa_air_r19ve_in_ext_ops(
          al_tail(ops),
          loc_m,
          tnt_m,
          vt,
          sd_v,
          al_if(xa_air_r19ve_mem_str_p(vn, inv_acc), [&]() { return inv_acc; }, [&]() { return al_cons(vn, inv_acc); })
        );
      }
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_mem_str_p(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xa_air_r19ve_mem_str_p(s, al_tail(xs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_in_ext_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto loc_m, auto tnt_m, auto vt, auto sd_v, auto inv_acc) {
  if (i >= n) {
    return al_cons(sd_v, inv_acc);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    const auto r = xa_air_r19ve_in_ext_ops(xa_air_inst_args(ins), loc_m, tnt_m, vt, sd_v, inv_acc);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_r19ve_in_ext_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(loc_m, dnm, true),
        tnt_m,
        vt,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Rename & clone `seed-b` x-tainted insts for lane `j`.
// local
[[nodiscard]] AlVal xa_air_r19ve_clone_seed(std::vector<AlVal> iv, int64_t i, int64_t n, std::string sfx, auto tnt_m, auto sm, auto acc) {
  if (i >= n) {
    return al_cons(al_reverse(acc), sm);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto dnm = xa_air_v_dst_name(d0);
    if (!(al_has(tnt_m, dnm))) {
      return xa_air_r19ve_clone_seed(iv, al_fx_add(i, int64_t{1}), n, sfx, tnt_m, sm, acc);
    } else {
      const auto nnm = al_cat("_r19s", sfx, "_", dnm);
      const auto nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr);
      const auto ni = xa_air_mk_inst(
        al_list(al_list(nnm, xa_air_v_dst_type(d0))),
        xa_air_inst_op(ins),
        nas,
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r19ve_clone_seed(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        sfx,
        tnt_m,
        al_put(sm, dnm, al_list(al_sym("var"), nnm)),
        al_cons(ni, acc)
      );
    }
  }
}

/// Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`.
// local
[[nodiscard]] AlVal xa_air_r19ve_collect_consts(std::vector<AlVal> iv, int64_t i, int64_t n, auto tnt_m, auto need_m, auto sm, auto acc) {
  if (i >= n) {
    return al_cons(acc, sm);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto dnm = xa_air_v_dst_name(d0);
    if (al_has(tnt_m, dnm) || (!(al_has(need_m, dnm)))) {
      return xa_air_r19ve_collect_consts(iv, al_fx_add(i, int64_t{1}), n, tnt_m, need_m, sm, acc);
    } else {
      const auto nnm = al_cat("_r19c_", dnm);
      const auto ni = xa_air_mk_inst(
        al_list(al_list(nnm, xa_air_v_dst_type(d0))),
        xa_air_inst_op(ins),
        xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r19ve_collect_consts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        tnt_m,
        need_m,
        al_put(sm, dnm, al_list(al_sym("var"), nnm)),
        al_cons(ni, acc)
      );
    }
  }
}

/// Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
/// any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
// local
[[nodiscard]] AlVal xa_air_r19ve_need_closure(std::vector<AlVal> iv, int64_t k, auto tnt_m, auto m) {
  if (k < int64_t{0}) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, k);
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    return xa_air_r19ve_need_closure(
      iv,
      al_fx_sub(k, int64_t{1}),
      tnt_m,
      al_if((al_has(tnt_m, dnm) || al_has(m, dnm)), [&]() { return xa_air_r19ve_ops_varset(xa_air_inst_args(ins), m); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_ops_varset(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto a = al_head(ops);
    return xa_air_r19ve_ops_varset(
      al_tail(ops),
      al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return al_put(m, xa_air_v_op_arg1(a), true); }, [&]() { return m; })
    );
  }
}

/// Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`.
// local
[[nodiscard]] AlVal xa_air_r19ve_bcast_invs(auto invs, auto csm, auto vmap, auto acc) {
  if (al_is_null(invs)) {
    return al_cons(acc, vmap);
  } else {
    const auto vn = al_head(invs);
    const auto src_op = [&]() -> AlVal {
      const auto m = al_get(csm, vn);
      if (al_is_null(m)) {
        return al_list(al_sym("var"), vn);
      } else {
        return m;
      }
    }();
    const auto bnm = al_cat("_r19b_", vn);
    const auto v4 = al_list(al_sym("vec"), "f64", int64_t{4});
    const auto bi = xa_air_mk_inst(
      al_list(al_list(bnm, v4)),
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), v4), src_op),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_r19ve_bcast_invs(
      al_tail(invs),
      csm,
      al_put(vmap, vn, al_list(al_sym("var"), bnm)),
      al_cons(bi, acc)
    );
  }
}

/// Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`).
// local
[[nodiscard]] AlVal xa_air_r19ve_vec_body(std::vector<AlVal> iv, int64_t i, int64_t n, auto vmap, auto acc) {
  if (i >= n) {
    return al_cons(al_reverse(acc), vmap);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    const auto v4 = al_list(al_sym("vec"), "f64", int64_t{4});
    const auto vnm = al_cat("_r19v_", dnm);
    if (al_equal(op, "l.bitcast")) {
      const auto snm = al_cat("_r19vs_", dnm);
      const auto i0 = xa_air_mk_inst(
        al_list(al_list(snm, "f64")),
        "l.bitcast",
        xa_air_inst_args(ins),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(vnm, v4)),
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), v4), al_list(al_sym("var"), snm)),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r19ve_vec_body(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(vmap, dnm, al_list(al_sym("var"), vnm)),
        al_cons(i1, al_cons(i0, acc))
      );
    } else {
      const auto vop = [&]() -> AlVal {
        if (al_equal(op, "l.fadd")) {
          return "v.add";
        } else if (al_equal(op, "l.fsub")) {
          return "v.sub";
        } else {
          return "v.mul";
        }
      }();
      const auto nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), vmap, nullptr);
      const auto vi = xa_air_mk_inst(
        al_list(al_list(vnm, v4)),
        vop,
        nas,
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r19ve_vec_body(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(vmap, dnm, al_list(al_sym("var"), vnm)),
        al_cons(vi, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_hin_vparams(auto ps, auto in_args, int64_t j, int64_t iv_i, auto vmap, auto p_acc, auto a_acc) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(p_acc), vmap, al_reverse(a_acc));
  } else if (j == iv_i) {
    return xa_air_r19ve_hin_vparams(
      al_tail(ps),
      al_tail(in_args),
      al_fx_add(j, int64_t{1}),
      iv_i,
      vmap,
      p_acc,
      a_acc
    );
  } else {
    const auto pnm = xa_air_v_param_name(al_head(ps));
    const auto vnm = al_cat("_r19vp_", pnm);
    const auto ia = al_head(in_args);
    const auto iva = al_get(vmap, xa_air_v_op_arg1(ia));
    return xa_air_r19ve_hin_vparams(
      al_tail(ps),
      al_tail(in_args),
      al_fx_add(j, int64_t{1}),
      iv_i,
      al_put(vmap, pnm, al_list(al_sym("var"), vnm)),
      al_cons(al_list(vnm, al_list(al_sym("vec"), "f64", int64_t{4})), p_acc),
      al_cons(iva, a_acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_latch_vargs(auto orig_args, int64_t j, int64_t iv_i, auto vmap, auto acc) {
  if (al_is_null(orig_args)) {
    return al_reverse(acc);
  } else if (j == iv_i) {
    return xa_air_r19ve_latch_vargs(al_tail(orig_args), al_fx_add(j, int64_t{1}), iv_i, vmap, acc);
  } else {
    return xa_air_r19ve_latch_vargs(
      al_tail(orig_args),
      al_fx_add(j, int64_t{1}),
      iv_i,
      vmap,
      al_cons(al_head(xa_air_opt_subst_ops(al_list(al_head(orig_args)), vmap, nullptr)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_clone_p_ps(auto ps, std::string sfx, auto sm, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), sm);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto nnm = al_cat(sfx, nm);
    const auto ty = xa_air_v_param_type(p);
    const auto fs = xa_air_v_param_facts(p);
    const auto np = al_if(al_is_null(fs), [&]() { return al_list(nnm, ty); }, [&]() { return al_list(nnm, ty, fs); });
    return xa_air_r19ve_clone_p_ps(
      al_tail(ps),
      sfx,
      al_put(sm, nm, al_list(al_sym("var"), nnm)),
      al_cons(np, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_clone_p_maps(auto p_blks, std::vector<AlVal> blks, std::string sfx, auto vren, auto bren) {
  if (al_is_null(p_blks)) {
    return al_cons(vren, bren);
  } else {
    const auto blk = al_vec_ref(blks, al_head(p_blks));
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto iv = xa_air_blk_insts(blk);
    const auto v1 = xa_air_r19ve_clone_p_iv_m(iv, int64_t{0}, al_len(iv), sfx, vren);
    return xa_air_r19ve_clone_p_maps(
      al_tail(p_blks),
      blks,
      sfx,
      v1,
      al_put(bren, bnm, al_cat(sfx, bnm))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_clone_p_iv_m(std::vector<AlVal> iv, int64_t i, int64_t n, std::string sfx, auto vren) {
  if (i >= n) {
    return vren;
  } else {
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, i))));
    return xa_air_r19ve_clone_p_iv_m(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      sfx,
      al_put(vren, dnm, al_list(al_sym("var"), al_cat(sfx, dnm)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_clone_p_blk(int64_t pb, int64_t post_b, std::vector<AlVal> blks, std::string hnm, std::string xnm, auto x_val_p, auto def_m, auto inv_m, int64_t j, auto p_entry_ps, auto vren, auto bren, std::string next_tgt, std::string vtos_nm) {
  const auto blk = al_vec_ref(blks, pb);
  const auto bnm = al_str(xa_air_blk_name(blk));
  const auto iv = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_str(xa_air_term_op(tm));
  const auto tas = xa_air_term_args(tm);
  const auto niv = xa_air_opt_bw_ren_insts(iv, int64_t{0}, vren, bren, nullptr);
  const auto ntm = [&]() -> AlVal {
    if (al_equal(top, "jump") && al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), hnm)) {
      const auto oas = xa_air_v_op_arg2(al_head(tas));
      const auto is_step = (xa_air_r19ve_next_x_step(al_head(oas), xnm, x_val_p, def_m, inv_m) > int64_t{0});
      const auto ras = xa_air_opt_subst_ops(oas, vren, nullptr);
      if (al_truthy(is_step)) {
        return xa_air_mk_term(
          "jump",
          al_list(
            al_list(
              al_sym("blk-ref"),
              next_tgt,
              al_if((j < int64_t{3}), [&]() { return al_tail(ras); }, [&]() { return ras; })
            )
          ),
          xa_air_term_src(tm),
          nullptr
        );
      } else {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), vtos_nm, ras)),
          xa_air_term_src(tm),
          nullptr
        );
      }
    } else {
      return xa_air_opt_bw_ren_term(tm, vren, bren, "", nullptr);
    }
  }();
  return xa_air_mk_blk(
    int64_t{-1},
    al_get(bren, bnm),
    al_if((pb == post_b), [&]() { return p_entry_ps; }, [&]() { return nullptr; }),
    niv,
    ntm,
    nullptr
  );
}

// local
[[nodiscard]] AlVal xa_air_r19ve_clone_p_lane(auto p_blks, int64_t post_b, std::vector<AlVal> blks, std::string hnm, std::string xnm, auto x_val_p, auto def_m, auto inv_m, int64_t j, auto p_entry_ps, auto vren, auto bren, std::string next_tgt, std::string vtos_nm, auto acc) {
  if (al_is_null(p_blks)) {
    return al_reverse(acc);
  } else {
    return xa_air_r19ve_clone_p_lane(
      al_tail(p_blks),
      post_b,
      blks,
      hnm,
      xnm,
      x_val_p,
      def_m,
      inv_m,
      j,
      p_entry_ps,
      vren,
      bren,
      next_tgt,
      vtos_nm,
      al_cons(xa_air_r19ve_clone_p_blk(
        al_head(p_blks),
        post_b,
        blks,
        hnm,
        xnm,
        x_val_p,
        def_m,
        inv_m,
        j,
        p_entry_ps,
        vren,
        bren,
        next_tgt,
        vtos_nm
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_emit_lane_res(int64_t j, std::string mfin, std::string r_ty, auto c_esc, auto c_lim, auto acc) {
  const auto sn = al_cat("_r19m_s", al_str(j));
  const auto an = al_cat("_r19m_a", al_str(j));
  const auto cn = al_cat("_r19m_c", al_str(j));
  const auto rn = al_cat("_r19m_r", al_str(j));
  const auto i0 = [&]() -> AlVal {
    if (j == int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_mk_inst(
        al_list(al_list(sn, "i64")),
        "l.shr",
        al_list(al_list(al_sym("var"), mfin), al_list(al_sym("imm-i"), j)),
        nullptr,
        nullptr,
        nullptr
      );
    }
  }();
  const auto a0 = al_if((j == int64_t{0}), [&]() { return al_list(al_sym("var"), mfin); }, [&]() { return al_list(al_sym("var"), sn); });
  const auto i1 = xa_air_mk_inst(
    al_list(al_list(an, "i64")),
    "l.and",
    al_list(a0, sexp(al_sym("imm-i"), int64_t{1})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i2 = xa_air_mk_inst(
    al_list(al_list(cn, "b1")),
    "l.ne",
    al_list(al_list(al_sym("var"), an), sexp(al_sym("imm-i"), int64_t{0})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i3 = xa_air_mk_inst(
    al_list(al_list(rn, r_ty)),
    "l.select",
    al_list(al_list(al_sym("var"), cn), c_esc, c_lim),
    nullptr,
    nullptr,
    nullptr
  );
  const auto a1 = al_if(al_is_null(i0), [&]() { return acc; }, [&]() { return al_cons(i0, acc); });
  return al_cons(rn, al_cons(i3, al_cons(i2, al_cons(i1, a1))));
}

// local
[[nodiscard]] AlVal xa_air_r19ve_strset(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_air_r19ve_strset(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_build_pl(int64_t j, auto p_blks, int64_t post_b, std::vector<AlVal> blks, std::string hnm, std::string xnm, std::string p0_nm, std::string p_rnm, auto st_ps, auto x_val_p, auto def_m, auto inv_m, std::string xj_nm, std::string xj_vnm, std::string rj_nm, std::string next_tgt, std::string vtos_nm) {
  const auto sfx = al_cat("_r19p", al_str(j), "_");
  const auto pr = xa_air_r19ve_clone_p_ps(st_ps, sfx, AlMap{}, nullptr);
  const auto v0 = al_put(al_put(al_put(al_tail(pr), xnm, al_list(al_sym("var"), xj_nm)), p0_nm, al_list(al_sym("var"), xj_vnm)), p_rnm, al_list(al_sym("var"), rj_nm));
  const auto ms = xa_air_r19ve_clone_p_maps(p_blks, blks, sfx, v0, AlMap{});
  return xa_air_r19ve_clone_p_lane(
    p_blks,
    post_b,
    blks,
    hnm,
    xnm,
    x_val_p,
    def_m,
    inv_m,
    j,
    al_head(pr),
    al_head(ms),
    al_tail(ms),
    next_tgt,
    vtos_nm,
    nullptr
  );
}

// local
[[nodiscard]] AlVal xa_air_r19ve_emit_pre(std::vector<AlVal> blks, auto m) {
  const auto pre_b = al_nth(int64_t{0}, m);
  const auto h_out = al_nth(int64_t{1}, m);
  const auto seed_b = al_nth(int64_t{2}, m);
  const auto in_pre = al_nth(int64_t{3}, m);
  const auto lim_v = al_nth(int64_t{13}, m);
  const auto step = al_nth(int64_t{14}, m);
  const auto inv_f64s = al_nth(int64_t{23}, m);
  const auto tnt_m = al_nth(int64_t{24}, m);
  const auto b_pre = al_vec_ref(blks, pre_b);
  const auto b_hout = al_vec_ref(blks, h_out);
  const auto b_seed = al_vec_ref(blks, seed_b);
  const auto siv = xa_air_blk_insts(b_seed);
  const auto sn = al_len(siv);
  const auto pre_ref = al_head(xa_air_term_args(xa_air_blk_term(b_pre)));
  const auto init_args = xa_air_v_op_arg2(pre_ref);
  const auto ip_iv = al_if((in_pre >= int64_t{0}), [&]() { return xa_air_blk_insts(al_vec_ref(blks, in_pre)); }, [&]() { return nullptr; });
  const auto need1 = [&]() -> AlVal {
    if (al_is_null(ip_iv)) {
      return xa_air_r19ve_strset(inv_f64s, AlMap{});
    } else {
      return xa_air_r19ve_need_closure(
        ip_iv,
        al_fx_sub(al_len(ip_iv), int64_t{1}),
        AlMap{},
        xa_air_r19ve_strset(inv_f64s, AlMap{})
      );
    }
  }();
  const auto need0 = xa_air_r19ve_need_closure(siv, al_fx_sub(sn, int64_t{1}), tnt_m, need1);
  const auto c0 = xa_air_r19ve_collect_consts(siv, int64_t{0}, sn, tnt_m, need0, AlMap{}, nullptr);
  const auto c1 = [&]() -> AlVal {
    if (al_is_null(ip_iv)) {
      return c0;
    } else {
      return xa_air_r19ve_collect_consts(
        ip_iv,
        int64_t{0},
        al_len(ip_iv),
        AlMap{},
        need0,
        al_tail(c0),
        al_head(c0)
      );
    }
  }();
  const auto bc = xa_air_r19ve_bcast_invs(inv_f64s, al_tail(c1), AlMap{}, al_head(c1));
  const auto step4 = al_fx_mul(int64_t{4}, step);
  const auto vpre_iv = xa_air_list_to_vec(
    al_reverse(al_cons(xa_air_mk_inst(
      al_list(al_list("_r19v_lim", "i64")),
      "l.sub",
      al_list(al_list(al_sym("var"), lim_v), al_list(al_sym("imm-i"), step4)),
      nullptr,
      nullptr,
      nullptr
    ), al_head(bc)))
  );
  const auto b_vpre = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_pre",
    nullptr,
    vpre_iv,
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), "_r19v_hdr", init_args)),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto b_sel = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_sel",
    nullptr,
    std::vector<AlVal>{
      xa_air_mk_inst(
        al_list(al_list("_r19v_hx", "b1")),
        "l.cpu.has",
        al_list(sexp(al_sym("imm-sym"), "avx2-fma")),
        nullptr,
        nullptr,
        nullptr
      ),
    },
    xa_air_mk_term(
      "br",
      al_list(
        sexp(al_sym("var"), "_r19v_hx"),
        al_list(al_sym("blk-ref"), "_r19v_grd", nullptr),
        pre_ref
      ),
      nullptr,
      nullptr
    ),
    al_list("lv-avx2")
  );
  const auto b_vgrd = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_grd",
    nullptr,
    std::vector<AlVal>{
      xa_air_mk_inst(
        al_list(al_list("_r19v_gv", "b1")),
        "l.ge",
        al_list(al_list(al_sym("var"), lim_v), al_list(al_sym("imm-i"), step4)),
        nullptr,
        nullptr,
        nullptr
      ),
    },
    xa_air_mk_term(
      "br",
      al_list(
        sexp(al_sym("var"), "_r19v_gv"),
        al_list(al_sym("blk-ref"), "_r19v_pre", nullptr),
        pre_ref
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto b_pre1 = xa_air_mk_blk(
    pre_b,
    xa_air_blk_name(b_pre),
    xa_air_blk_params(b_pre),
    xa_air_blk_insts(b_pre),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), "_r19v_sel", nullptr)),
      xa_air_term_src(xa_air_blk_term(b_pre)),
      nullptr
    ),
    xa_air_blk_attrs(b_pre)
  );
  return al_list(b_pre1, b_sel, b_vgrd, b_vpre, al_tail(c1), al_tail(bc), b_hout);
}

/// Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`.
// local
[[nodiscard]] AlVal xa_air_r19ve_emit(auto fn, std::vector<AlVal> blks, int64_t nb, auto m) {
  const auto ep = xa_air_r19ve_emit_pre(blks, m);
  const auto b_pre1 = al_nth(int64_t{0}, ep);
  const auto b_sel = al_nth(int64_t{1}, ep);
  const auto b_vgrd = al_nth(int64_t{2}, ep);
  const auto b_vpre = al_nth(int64_t{3}, ep);
  const auto csm = al_nth(int64_t{4}, ep);
  const auto bmap = al_nth(int64_t{5}, ep);
  const auto b_hout = al_nth(int64_t{6}, ep);
  const auto pre_b = al_nth(int64_t{0}, m);
  const auto seed_b = al_nth(int64_t{2}, m);
  const auto in_pre = al_nth(int64_t{3}, m);
  const auto h_in = al_nth(int64_t{4}, m);
  const auto in_body = al_nth(int64_t{5}, m);
  const auto in_latch = al_nth(int64_t{6}, m);
  const auto lim_ex = al_nth(int64_t{7}, m);
  const auto esc_ex = al_nth(int64_t{8}, m);
  const auto post_b = al_nth(int64_t{9}, m);
  const auto p_blks = al_nth(int64_t{10}, m);
  const auto xnm = al_nth(int64_t{11}, m);
  const auto x_val_p = al_nth(int64_t{12}, m);
  const auto step = al_nth(int64_t{14}, m);
  const auto iv_i = al_nth(int64_t{15}, m);
  const auto iv0 = al_nth(int64_t{16}, m);
  const auto iv_lim = al_nth(int64_t{17}, m);
  const auto iv_step = al_nth(int64_t{18}, m);
  const auto cmp_op = al_nth(int64_t{19}, m);
  const auto cmp_l = al_nth(int64_t{20}, m);
  const auto cmp_r = al_nth(int64_t{21}, m);
  const auto sd_v = al_nth(int64_t{22}, m);
  const auto tnt_m = al_nth(int64_t{24}, m);
  const auto def_m = al_nth(int64_t{25}, m);
  const auto inv_m = al_nth(int64_t{26}, m);
  const auto b_seed = al_vec_ref(blks, seed_b);
  const auto b_hin = al_vec_ref(blks, h_in);
  const auto b_ib = al_vec_ref(blks, in_body);
  const auto b_il = al_vec_ref(blks, in_latch);
  const auto b_post = al_vec_ref(blks, post_b);
  const auto hnm = al_str(xa_air_blk_name(b_hout));
  const auto ps_out = xa_air_blk_params(b_hout);
  const auto p0_nm = xa_air_v_param_name(al_head(ps_out));
  const auto vh_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vh_", AlMap{}, nullptr);
  const auto vh_ps = al_head(vh_pr);
  const auto vh_p0 = xa_air_v_param_name(al_head(vh_ps));
  const auto vh_pvars = xa_air_r16a4_pvars(vh_ps, nullptr);
  const auto vl0_nm = al_if(al_truthy(x_val_p), [&]() { return "_r19vh_l0"; }, [&]() { return vh_p0; });
  const auto vh_iv = [&]() -> AlVal {
    if (al_truthy(x_val_p)) {
      return std::vector<AlVal>{
        xa_air_mk_inst(
          al_list(al_list(vl0_nm, "i64")),
          "l.val.bits",
          al_list(al_list(al_sym("var"), vh_p0)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list("_r19vh_ok", "b1")),
          "l.le",
          al_list(al_list(al_sym("var"), vl0_nm), sexp(al_sym("var"), "_r19v_lim")),
          nullptr,
          nullptr,
          nullptr
        ),
      };
    } else {
      return std::vector<AlVal>{
        xa_air_mk_inst(
          al_list(al_list("_r19vh_ok", "b1")),
          "l.le",
          al_list(al_list(al_sym("var"), vl0_nm), sexp(al_sym("var"), "_r19v_lim")),
          nullptr,
          nullptr,
          nullptr
        ),
      };
    }
  }();
  const auto b_vh = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_hdr",
    vh_ps,
    vh_iv,
    xa_air_mk_term(
      "br",
      al_list(
        sexp(al_sym("var"), "_r19vh_ok"),
        al_list(al_sym("blk-ref"), "_r19v_bdy", nullptr),
        al_list(al_sym("blk-ref"), "_r19v_tos", vh_pvars)
      ),
      nullptr,
      nullptr
    ),
    al_list("loop-header")
  );
  const auto vt_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vt_", AlMap{}, nullptr);
  const auto b_vtos = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_tos",
    al_head(vt_pr),
    std::vector<AlVal>{xa_air_mk_inst(nullptr, "v.zeroupper", nullptr, nullptr, nullptr, nullptr)},
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), hnm, xa_air_r16a4_pvars(al_head(vt_pr), nullptr))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto xi1 = xa_air_mk_inst(
    al_list(al_list("_r19v_x1", "i64")),
    "l.add",
    al_list(al_list(al_sym("var"), vl0_nm), al_list(al_sym("imm-i"), step)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto xi2 = xa_air_mk_inst(
    al_list(al_list("_r19v_x2", "i64")),
    "l.add",
    al_list(
      al_list(al_sym("var"), vl0_nm),
      al_list(al_sym("imm-i"), al_fx_mul(int64_t{2}, step))
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto xi3 = xa_air_mk_inst(
    al_list(al_list("_r19v_x3", "i64")),
    "l.add",
    al_list(
      al_list(al_sym("var"), vl0_nm),
      al_list(al_sym("imm-i"), al_fx_mul(int64_t{3}, step))
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto siv = xa_air_blk_insts(b_seed);
  const auto sn = al_len(siv);
  const auto sd0 = xa_air_r19ve_clone_seed(
    siv,
    int64_t{0},
    sn,
    "0",
    tnt_m,
    al_put(csm, xnm, al_list(al_sym("var"), vl0_nm)),
    nullptr
  );
  const auto sd1 = xa_air_r19ve_clone_seed(
    siv,
    int64_t{0},
    sn,
    "1",
    tnt_m,
    al_put(csm, xnm, sexp(al_sym("var"), "_r19v_x1")),
    nullptr
  );
  const auto sd2 = xa_air_r19ve_clone_seed(
    siv,
    int64_t{0},
    sn,
    "2",
    tnt_m,
    al_put(csm, xnm, sexp(al_sym("var"), "_r19v_x2")),
    nullptr
  );
  const auto sd3 = xa_air_r19ve_clone_seed(
    siv,
    int64_t{0},
    sn,
    "3",
    tnt_m,
    al_put(csm, xnm, sexp(al_sym("var"), "_r19v_x3")),
    nullptr
  );
  const auto v2 = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto v4 = al_list(al_sym("vec"), "f64", int64_t{4});
  const auto pk_is = al_list(
    xa_air_mk_inst(
      al_list(al_list("_r19v_plo", v2)),
      "v.pack",
      al_list(
        al_list(al_sym("imm-type"), v2),
        al_get(al_tail(sd0), sd_v),
        al_get(al_tail(sd1), sd_v)
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("_r19v_phi", v2)),
      "v.pack",
      al_list(
        al_list(al_sym("imm-type"), v2),
        al_get(al_tail(sd2), sd_v),
        al_get(al_tail(sd3), sd_v)
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("_r19v_sd", v4)),
      "v.pack",
      al_list(
        al_list(al_sym("imm-type"), v4),
        sexp(al_sym("var"), "_r19v_plo"),
        sexp(al_sym("var"), "_r19v_phi")
      ),
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto in_pre_blk = al_if((in_pre >= int64_t{0}), [&]() { return al_vec_ref(blks, in_pre); }, [&]() { return b_seed; });
  const auto hin_init_args = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(in_pre_blk))));
  const auto vp_r = xa_air_r19ve_hin_vparams(
    xa_air_blk_params(b_hin),
    hin_init_args,
    int64_t{0},
    iv_i,
    al_put(bmap, sd_v, sexp(al_sym("var"), "_r19v_sd")),
    nullptr,
    nullptr
  );
  const auto vb_is = xa_append_fast(
    al_list(xi1, xi2, xi3),
    xa_append_fast(
      al_head(sd0),
      xa_append_fast(
        al_head(sd1),
        xa_append_fast(al_head(sd2), xa_append_fast(al_head(sd3), pk_is))
      )
    )
  );
  const auto b_vb = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_bdy",
    nullptr,
    xa_air_list_to_vec(vb_is),
    xa_air_mk_term(
      "jump",
      al_list(
        al_list(
          al_sym("blk-ref"),
          "_r19v_inh",
          xa_append_fast(
            al_nth(int64_t{2}, vp_r),
            al_list(al_list(al_sym("imm-i"), iv0), sexp(al_sym("imm-i"), int64_t{0}))
          )
        )
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto vinh_ps = xa_append_fast(
    al_nth(int64_t{0}, vp_r),
    al_list(al_list("_r19v_iv", "i64"), al_list("_r19v_mk", "i64"))
  );
  const auto b_vinh = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_inh",
    vinh_ps,
    std::vector<AlVal>{
      xa_air_mk_inst(
        al_list(al_list("_r19v_ic", "b1")),
        "l.ge",
        al_list(sexp(al_sym("var"), "_r19v_iv"), al_list(al_sym("imm-i"), iv_lim)),
        nullptr,
        nullptr,
        nullptr
      ),
    },
    xa_air_mk_term(
      "br",
      al_list(
        sexp(al_sym("var"), "_r19v_ic"),
        al_list(al_sym("blk-ref"), "_r19v_ind", al_list(sexp(al_sym("var"), "_r19v_mk"))),
        al_list(al_sym("blk-ref"), "_r19v_inb", nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("loop-header")
  );
  const auto ib_iv = xa_air_blk_insts(b_ib);
  const auto ib_n = al_fx_sub(al_len(ib_iv), int64_t{1});
  const auto vbr = xa_air_r19ve_vec_body(ib_iv, int64_t{0}, ib_n, al_nth(int64_t{1}, vp_r), nullptr);
  const auto vm2 = al_tail(vbr);
  const auto vl_op = al_head(xa_air_opt_subst_ops(al_list(cmp_l), vm2, nullptr));
  const auto vr_op = al_head(xa_air_opt_subst_ops(al_list(cmp_r), vm2, nullptr));
  const auto cmp_as = al_if(al_equal(cmp_op, "ogt"), [&]() { return al_list(vl_op, vr_op); }, [&]() { return al_list(vr_op, vl_op); });
  const auto tail_is = al_list(
    xa_air_mk_inst(
      al_list(al_list("_r19v_gt", v4)),
      "v.cmpgt",
      cmp_as,
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("_r19v_cm", "i64")),
      "v.movemask",
      al_list(al_list(al_sym("imm-type"), v4), sexp(al_sym("var"), "_r19v_gt")),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("_r19v_am", "i64")),
      "l.or",
      al_list(sexp(al_sym("var"), "_r19v_mk"), sexp(al_sym("var"), "_r19v_cm")),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("_r19v_a15", "b1")),
      "l.eq",
      al_list(sexp(al_sym("var"), "_r19v_am"), sexp(al_sym("imm-i"), int64_t{15})),
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto b_vinb = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_inb",
    nullptr,
    xa_air_list_to_vec(xa_append_fast(al_head(vbr), tail_is)),
    xa_air_mk_term(
      "br",
      al_list(
        sexp(al_sym("var"), "_r19v_a15"),
        al_list(al_sym("blk-ref"), "_r19v_ind", al_list(sexp(al_sym("var"), "_r19v_am"))),
        al_list(al_sym("blk-ref"), "_r19v_inl", nullptr)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto il_args = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(b_il))));
  const auto b_vinl = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_inl",
    nullptr,
    std::vector<AlVal>{
      xa_air_mk_inst(
        al_list(al_list("_r19v_iv1", "i64")),
        "l.add",
        al_list(sexp(al_sym("var"), "_r19v_iv"), al_list(al_sym("imm-i"), iv_step)),
        nullptr,
        nullptr,
        nullptr
      ),
    },
    xa_air_mk_term(
      "jump",
      al_list(
        al_list(
          al_sym("blk-ref"),
          "_r19v_inh",
          xa_append_fast(
            xa_air_r19ve_latch_vargs(il_args, int64_t{0}, iv_i, vm2, nullptr),
            al_list(sexp(al_sym("var"), "_r19v_iv1"), sexp(al_sym("var"), "_r19v_am"))
          )
        )
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto p_param = al_head(xa_air_blk_params(b_post));
  const auto p_rnm = xa_air_v_param_name(p_param);
  const auto p_rty = al_str(xa_air_v_param_type(p_param));
  const auto ce_i = al_head(esc_ex);
  const auto cl_i = al_head(lim_ex);
  const auto ce_op = al_if(al_is_null(ce_i), [&]() { return al_tail(esc_ex); }, [&]() { return sexp(al_sym("var"), "_r19v_ce"); });
  const auto cl_op = al_if(al_is_null(cl_i), [&]() { return al_tail(lim_ex); }, [&]() { return sexp(al_sym("var"), "_r19v_cl"); });
  const auto di0 = [&]() -> AlVal {
    const auto a0 = [&]() -> AlVal {
      if (al_is_null(ce_i)) {
        return nullptr;
      } else {
        return al_list(
          xa_air_mk_inst(
            al_list(al_list("_r19v_ce", p_rty)),
            "h.const",
            xa_air_inst_args(ce_i),
            xa_air_inst_facts(ce_i),
            nullptr,
            nullptr
          )
        );
      }
    }();
    const auto a1 = [&]() -> AlVal {
      if (al_is_null(cl_i)) {
        return a0;
      } else {
        return al_cons(xa_air_mk_inst(
          al_list(al_list("_r19v_cl", p_rty)),
          "h.const",
          xa_air_inst_args(cl_i),
          xa_air_inst_facts(cl_i),
          nullptr,
          nullptr
        ), a0);
      }
    }();
    if (al_truthy(x_val_p)) {
      return al_cons(xa_air_mk_inst(
        al_list(al_list("_r19v_x3v", "val")),
        "l.fix.word",
        al_list(sexp(al_sym("var"), "_r19v_x3")),
        nullptr,
        nullptr,
        al_list(al_list("tag0", true))
      ), al_cons(xa_air_mk_inst(
        al_list(al_list("_r19v_x2v", "val")),
        "l.fix.word",
        al_list(sexp(al_sym("var"), "_r19v_x2")),
        nullptr,
        nullptr,
        al_list(al_list("tag0", true))
      ), al_cons(xa_air_mk_inst(
        al_list(al_list("_r19v_x1v", "val")),
        "l.fix.word",
        al_list(sexp(al_sym("var"), "_r19v_x1")),
        nullptr,
        nullptr,
        al_list(al_list("tag0", true))
      ), a1)));
    } else {
      return a1;
    }
  }();
  const auto lr0 = xa_air_r19ve_emit_lane_res(int64_t{0}, "_r19v_mf", p_rty, ce_op, cl_op, di0);
  const auto lr1 = xa_air_r19ve_emit_lane_res(int64_t{1}, "_r19v_mf", p_rty, ce_op, cl_op, al_tail(lr0));
  const auto lr2 = xa_air_r19ve_emit_lane_res(int64_t{2}, "_r19v_mf", p_rty, ce_op, cl_op, al_tail(lr1));
  const auto lr3 = xa_air_r19ve_emit_lane_res(int64_t{3}, "_r19v_mf", p_rty, ce_op, cl_op, al_tail(lr2));
  const auto post_nm = al_str(xa_air_blk_name(b_post));
  const auto b_vind = xa_air_mk_blk(
    int64_t{-1},
    "_r19v_ind",
    al_list(al_list("_r19v_mf", "i64")),
    xa_air_list_to_vec(al_reverse(al_tail(lr3))),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_cat("_r19p0_", post_nm), al_tail(vh_pvars))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto p0_blks = xa_air_r19ve_build_pl(
    int64_t{0},
    p_blks,
    post_b,
    blks,
    hnm,
    xnm,
    p0_nm,
    p_rnm,
    al_tail(ps_out),
    x_val_p,
    def_m,
    inv_m,
    vl0_nm,
    vh_p0,
    al_head(lr0),
    al_cat("_r19p1_", post_nm),
    "_r19v_tos"
  );
  const auto p1_blks = xa_air_r19ve_build_pl(
    int64_t{1},
    p_blks,
    post_b,
    blks,
    hnm,
    xnm,
    p0_nm,
    p_rnm,
    al_tail(ps_out),
    x_val_p,
    def_m,
    inv_m,
    "_r19v_x1",
    (al_truthy(x_val_p) ? al_str("_r19v_x1v") : al_str("_r19v_x1")),
    al_head(lr1),
    al_cat("_r19p2_", post_nm),
    "_r19v_tos"
  );
  const auto p2_blks = xa_air_r19ve_build_pl(
    int64_t{2},
    p_blks,
    post_b,
    blks,
    hnm,
    xnm,
    p0_nm,
    p_rnm,
    al_tail(ps_out),
    x_val_p,
    def_m,
    inv_m,
    "_r19v_x2",
    (al_truthy(x_val_p) ? al_str("_r19v_x2v") : al_str("_r19v_x2")),
    al_head(lr2),
    al_cat("_r19p3_", post_nm),
    "_r19v_tos"
  );
  const auto p3_blks = xa_air_r19ve_build_pl(
    int64_t{3},
    p_blks,
    post_b,
    blks,
    hnm,
    xnm,
    p0_nm,
    p_rnm,
    al_tail(ps_out),
    x_val_p,
    def_m,
    inv_m,
    "_r19v_x3",
    (al_truthy(x_val_p) ? al_str("_r19v_x3v") : al_str("_r19v_x3")),
    al_head(lr3),
    "_r19v_hdr",
    "_r19v_tos"
  );
  const auto bv0 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_put(AlMap{}, pre_b, b_pre1), nullptr);
  const auto extra = xa_append_fast(
    al_list(b_sel, b_vgrd, b_vpre, b_vh, b_vtos, b_vb, b_vinh, b_vinb, b_vinl, b_vind),
    xa_append_fast(p0_blks, xa_append_fast(p1_blks, xa_append_fast(p2_blks, p3_blks)))
  );
  const auto bv1 = xa_air_opt_licm_vec_append(bv0, int64_t{0}, al_len(bv0), extra, nullptr);
  return xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(fn, bv1));
}

/// Structural matcher for R19-1 -> match list (27 elems) or nil.
// local
[[nodiscard]] AlVal xa_air_r19ve_match(auto fn, std::vector<AlVal> blks, int64_t nb) {
  const auto vt = xa_air_fn_valtbl(fn);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto pri = xa_air_opt_blks_pri(blks, bi);
  const auto preds_m = al_nth(int64_t{0}, pri);
  const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
  const auto b0 = al_at_c<0>(blks);
  const auto t0 = xa_air_blk_term(b0);
  if (!((nb >= int64_t{8}) &&
    (xa_list_len(al_nth(int64_t{1}, pri)) == nb) &&
    (!al_is_null(t0)) &&
    al_equal(al_str(xa_air_term_op(t0)), "jump") &&
    al_is_null(xa_air_term_attrs(t0)) &&
    (xa_list_len(xa_air_term_args(t0)) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(t0))), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto h_out = al_get(bi, al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(t0)))));
    if (al_is_null(h_out) || (h_out == int64_t{0})) {
      return nullptr;
    } else {
      const auto b_hout = al_vec_ref(blks, h_out);
      const auto ps_out = xa_air_blk_params(b_hout);
      const auto iv_h = xa_air_blk_insts(b_hout);
      const auto th = xa_air_blk_term(b_hout);
      const auto kh = al_len(iv_h);
      const auto inv_m = xa_air_r19ve_blk_defset(b0, xa_air_r18al_pnames(xa_air_fn_params(fn), AlMap{}));
      if (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hout), "loop-header")) &&
        al_is_pair(ps_out) &&
        al_is_pair(al_tail(ps_out)) &&
        (!al_is_null(th)) &&
        al_equal(al_str(xa_air_term_op(th)), "br") &&
        al_is_null(xa_air_term_attrs(th)) &&
        (xa_list_len(xa_air_term_args(th)) == int64_t{3}) &&
        ((kh == int64_t{1}) || (kh == int64_t{2})))) {
        return nullptr;
      } else {
        const auto p0_nm = xa_air_v_param_name(al_head(ps_out));
        const auto p0_ty = al_str(xa_air_v_param_type(al_head(ps_out)));
        const auto x_val_p = ((kh == int64_t{2}) &&
          al_equal(p0_ty, "val") &&
          al_equal(al_str(xa_air_inst_op(al_at_c<0>(iv_h))), "l.val.bits") &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(al_at_c<0>(iv_h)))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(al_at_c<0>(iv_h)))), p0_nm));
        const auto xnm = [&]() -> AlVal {
          if (al_truthy(x_val_p)) {
            return xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_at_c<0>(iv_h))));
          } else if ((kh == int64_t{1}) && al_equal(p0_ty, "i64")) {
            return p0_nm;
          } else {
            return "";
          }
        }();
        const auto ci = al_vec_ref(iv_h, al_fx_sub(kh, int64_t{1}));
        const auto cas = xa_air_inst_args(ci);
        const auto thas = xa_air_term_args(th);
        const auto seed_ref = al_nth(int64_t{2}, thas);
        const auto exit_ref = al_nth(int64_t{1}, thas);
        if (!((al_len(xnm) > int64_t{0}) &&
          al_equal(al_str(xa_air_inst_op(ci)), "l.ge") &&
          (xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), xnm) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("var")) &&
          al_has(inv_m, xa_air_v_op_arg1(al_nth(int64_t{1}, cas))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, thas)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, thas)), xa_air_v_dst_name(al_head(xa_air_inst_dsts(ci)))) &&
          al_is_null(xa_air_v_op_arg2(exit_ref)) &&
          al_is_null(xa_air_v_op_arg2(seed_ref)))) {
          return nullptr;
        } else {
          return xa_air_r19ve_match_inner(
            fn,
            blks,
            nb,
            vt,
            bi,
            preds_m,
            def_m,
            inv_m,
            h_out,
            al_get(bi, al_str(xa_air_v_op_arg1(seed_ref))),
            xnm,
            x_val_p,
            xa_air_v_op_arg1(al_nth(int64_t{1}, cas))
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_match_inner(auto fn, std::vector<AlVal> blks, int64_t nb, auto vt, auto bi, auto preds_m, auto def_m, auto inv_m, int64_t h_out, auto seed_b, std::string xnm, auto x_val_p, std::string lim_v) {
  if (al_is_null(seed_b) || (!(xa_list_len(al_get(preds_m, seed_b)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto b_seed = al_vec_ref(blks, seed_b);
    const auto siv = xa_air_blk_insts(b_seed);
    const auto ts = xa_air_blk_term(b_seed);
    if (!(al_is_null(xa_air_blk_params(b_seed)) &&
      xa_air_r19ve_iv_ok_p(siv, int64_t{0}, al_len(siv), al_sym("seed")) &&
      (!al_is_null(ts)) &&
      al_equal(al_str(xa_air_term_op(ts)), "jump") &&
      al_is_null(xa_air_term_attrs(ts)))) {
      return nullptr;
    } else {
      const auto tnt_m = xa_air_r19ve_seed_taint(siv, int64_t{0}, al_len(siv), xnm, inv_m, AlMap{}, AlMap{});
      const auto nxt0 = al_get(bi, al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(ts)))));
      const auto is_hin0 = al_and(
        (!al_is_null(nxt0)),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, nxt0)), "loop-header");
        }
      );
      const auto in_pre = [&]() -> AlVal {
        if (al_truthy(is_hin0)) {
          return int64_t{-1};
        } else if ((!al_is_null(nxt0)) && (xa_list_len(al_get(preds_m, nxt0)) == int64_t{1})) {
          return nxt0;
        } else {
          return int64_t{-1};
        }
      }();
      const auto h_in = [&]() -> AlVal {
        if (al_truthy(is_hin0)) {
          return nxt0;
        } else if (in_pre >= int64_t{0}) {
          const auto tp = xa_air_blk_term(al_vec_ref(blks, in_pre));
          if ((!al_is_null(tp)) &&
            al_equal(al_str(xa_air_term_op(tp)), "jump") &&
            al_is_null(xa_air_term_attrs(tp)) &&
            xa_air_r19ve_iv_ok_p(
              xa_air_blk_insts(al_vec_ref(blks, in_pre)),
              int64_t{0},
              al_len(xa_air_blk_insts(al_vec_ref(blks, in_pre))),
              al_sym("seed")
            )) {
            return al_get(bi, al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tp)))));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(tnt_m) ||
        al_is_null(h_in) ||
        (!(xa_list_len(al_get(preds_m, h_in)) == int64_t{2}))) {
        return nullptr;
      } else {
        const auto b_hin = al_vec_ref(blks, h_in);
        const auto hps = xa_air_blk_params(b_hin);
        const auto hiv = xa_air_blk_insts(b_hin);
        const auto th = xa_air_blk_term(b_hin);
        const auto iv_i = xa_air_r19ve_hin_iv_idx(hps, int64_t{0}, int64_t{-1});
        const auto in_pre_blk = al_if((in_pre >= int64_t{0}), [&]() { return al_vec_ref(blks, in_pre); }, [&]() { return b_seed; });
        const auto h_inits = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(in_pre_blk))));
        const auto iv0_op = al_if(((iv_i >= int64_t{0}) && (xa_list_len(h_inits) == xa_list_len(hps))), [&]() { return al_nth(iv_i, h_inits); }, [&]() { return nullptr; });
        if (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hin), "loop-header")) &&
          (iv_i >= int64_t{0}) &&
          (xa_list_len(hps) >= int64_t{2}) &&
          (xa_list_len(hps) <= int64_t{7}) &&
          (!al_is_null(iv0_op)) &&
          al_eq(xa_air_v_op_tag(iv0_op), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(iv0_op))) &&
          (al_len(hiv) == int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(al_at_c<0>(hiv))), "l.ge") &&
          (!al_is_null(th)) &&
          al_equal(al_str(xa_air_term_op(th)), "br") &&
          al_is_null(xa_air_term_attrs(th)))) {
          return nullptr;
        } else {
          const auto iv_nm = xa_air_v_param_name(al_nth(iv_i, hps));
          const auto iv0 = xa_air_v_op_arg1(iv0_op);
          const auto hcas = xa_air_inst_args(al_at_c<0>(hiv));
          const auto htas = xa_air_term_args(th);
          const auto lim_ex_b = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, htas))));
          const auto in_body = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, htas))));
          if (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, hcas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, hcas)), iv_nm) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, hcas)), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, hcas)))) &&
            (xa_air_v_op_arg1(al_nth(int64_t{1}, hcas)) > iv0) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, htas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, htas)), xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_at_c<0>(hiv))))) &&
            (!al_is_null(lim_ex_b)) &&
            (!al_is_null(in_body)) &&
            (xa_list_len(al_get(preds_m, lim_ex_b)) == int64_t{1}) &&
            (xa_list_len(al_get(preds_m, in_body)) == int64_t{1}))) {
            return nullptr;
          } else {
            return xa_air_r19ve_match_body(
              fn,
              blks,
              nb,
              vt,
              bi,
              preds_m,
              def_m,
              inv_m,
              h_out,
              al_narrow<int64_t>(seed_b),
              in_pre,
              h_in,
              lim_ex_b,
              in_body,
              xnm,
              x_val_p,
              lim_v,
              iv_i,
              iv_nm,
              iv0,
              xa_air_v_op_arg1(al_nth(int64_t{1}, hcas)),
              h_inits,
              tnt_m
            );
          }
        }
      }
    }
  }
}

/// Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params.
// local
[[nodiscard]] bool xa_air_r19ve_all_vars_p(auto ops) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var"))) {
    return xa_air_r19ve_all_vars_p(al_tail(ops));
  } else {
    return false;
  }
}

/// Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
/// with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
// local
[[nodiscard]] bool xa_air_r19ve_bitcast_imm_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.bitcast") &&
      (!((xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))))) {
      return false;
    } else {
      return xa_air_r19ve_bitcast_imm_ok_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r19ve_inpre_clean_p(std::vector<AlVal> blks, int64_t in_pre, auto h_inits, auto inv_m, auto seed_unt_m) {
  const auto ip_blk = al_if((in_pre >= int64_t{0}), [&]() { return al_vec_ref(blks, in_pre); }, [&]() { return nullptr; });
  const auto ip_ps = al_if(al_is_null(ip_blk), [&]() { return AlMap{}; }, [&]() { return xa_air_r18al_pnames(xa_air_blk_params(ip_blk), AlMap{}); });
  const auto iv = al_if(al_is_null(ip_blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(ip_blk); });
  return ((al_is_null(ip_blk) || xa_air_r19ve_iv_no_forb_p(iv, int64_t{0}, al_len(iv), ip_ps)) &&
    xa_air_r19ve_ops_no_forb_p(h_inits, ip_ps) &&
    (al_is_null(ip_blk) ||
      xa_air_r19ve_unt_ops_ok_p(iv, int64_t{0}, al_len(iv), inv_m, seed_unt_m)));
}

// local
[[nodiscard]] bool xa_air_r19ve_unt_ops_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto inv_m, auto loc_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    if (xa_air_r19ve_ops_in_p(xa_air_inst_args(ins), inv_m, loc_m, "")) {
      return xa_air_r19ve_unt_ops_ok_p(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_m,
        al_put(loc_m, dnm, true)
      );
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_unt_set(std::vector<AlVal> iv, int64_t i, int64_t n, auto tnt_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, i))));
    return xa_air_r19ve_unt_set(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      tnt_m,
      al_if(al_has(tnt_m, dnm), [&]() { return m; }, [&]() { return al_put(m, dnm, true); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_match_body([[maybe_unused]] auto fn, std::vector<AlVal> blks, [[maybe_unused]] int64_t nb, auto vt, auto bi, auto preds_m, auto def_m, auto inv_m, int64_t h_out, int64_t seed_b, int64_t in_pre, int64_t h_in, int64_t lim_ex_b, int64_t in_body, std::string xnm, auto x_val_p, std::string lim_v, int64_t iv_i, std::string iv_nm, int64_t iv0, int64_t iv_lim, auto h_inits, auto tnt_m) {
  const auto b_ib = al_vec_ref(blks, in_body);
  const auto ibv = xa_air_blk_insts(b_ib);
  const auto ibk = al_len(ibv);
  const auto tib = xa_air_blk_term(b_ib);
  if (!(al_is_null(xa_air_blk_params(b_ib)) &&
    (ibk >= int64_t{2}) &&
    (ibk <= int64_t{24}) &&
    xa_air_r19ve_iv_ok_p(ibv, int64_t{0}, al_fx_sub(ibk, int64_t{1}), al_sym("in")) &&
    xa_air_r19ve_bitcast_imm_ok_p(ibv, int64_t{0}, al_fx_sub(ibk, int64_t{1})) &&
    (!al_is_null(tib)) &&
    al_equal(al_str(xa_air_term_op(tib)), "br") &&
    al_is_null(xa_air_term_attrs(tib)))) {
    return nullptr;
  } else {
    const auto fci = al_vec_ref(ibv, al_fx_sub(ibk, int64_t{1}));
    const auto fcas = xa_air_inst_args(fci);
    const auto fc_ok = (al_equal(al_str(xa_air_inst_op(fci)), "l.fcmp") &&
      (xa_list_len(fcas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, fcas)), al_sym("imm-sym")) &&
      (al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, fcas))), "ogt") ||
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, fcas))), "olt")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, fcas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, fcas)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, fcas), vt)), "f64") &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{2}, fcas), vt)), "f64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(tib))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(tib))), xa_air_v_dst_name(al_head(xa_air_inst_dsts(fci)))));
    const auto esc_ex_b = al_if(al_truthy(fc_ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(tib))))); }, [&]() { return nullptr; });
    const auto in_latch = al_if(al_truthy(fc_ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(tib))))); }, [&]() { return nullptr; });
    if (al_is_null(esc_ex_b) ||
      al_is_null(in_latch) ||
      (!(xa_list_len(al_get(preds_m, esc_ex_b)) == int64_t{1})) ||
      (!(xa_list_len(al_get(preds_m, in_latch)) == int64_t{1}))) {
      return nullptr;
    } else {
      const auto b_il = al_vec_ref(blks, in_latch);
      const auto ilv = xa_air_blk_insts(b_il);
      const auto til = xa_air_blk_term(b_il);
      const auto il_as = [&]() -> AlVal {
        if (al_is_null(xa_air_blk_params(b_il)) &&
          (al_len(ilv) == int64_t{1}) &&
          (!al_is_null(til)) &&
          al_equal(al_str(xa_air_term_op(til)), "jump") &&
          al_is_null(xa_air_term_attrs(til)) &&
          al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(til)))), al_str(xa_air_blk_name(al_vec_ref(blks, h_in))))) {
          return xa_air_v_op_arg2(al_head(xa_air_term_args(til)));
        } else {
          return nullptr;
        }
      }();
      const auto iv_step = al_if(al_is_pair(il_as), [&]() { return xa_air_r19ve_next_x_step(al_nth(iv_i, il_as), iv_nm, nullptr, def_m, AlMap{}); }, [&]() { return int64_t{-1}; });
      const auto t_lex = xa_air_blk_term(al_vec_ref(blks, lim_ex_b));
      const auto post_b = al_if(((!al_is_null(t_lex)) && al_equal(al_str(xa_air_term_op(t_lex)), "jump")), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(t_lex))))); }, [&]() { return nullptr; });
      const auto post_nm = al_if(al_is_null(post_b), [&]() { return ""; }, [&]() { return al_str(xa_air_blk_name(al_vec_ref(blks, post_b))); });
      const auto lim_ex = al_if(al_is_null(post_b), [&]() { return nullptr; }, [&]() { return xa_air_r19ve_const_exit(al_vec_ref(blks, lim_ex_b), post_nm); });
      const auto esc_ex = al_if(al_is_null(post_b), [&]() { return nullptr; }, [&]() { return xa_air_r19ve_const_exit(al_vec_ref(blks, esc_ex_b), post_nm); });
      if ((iv_step <= int64_t{0}) ||
        (iv_step > int64_t{65536}) ||
        (iv0 < int64_t{-1048576}) ||
        (iv_lim > int64_t{1048576}) ||
        al_is_null(lim_ex) ||
        al_is_null(esc_ex) ||
        (!(xa_list_len(xa_air_blk_params(al_vec_ref(blks, post_b))) == int64_t{1})) ||
        (!(xa_list_len(al_get(preds_m, post_b)) == int64_t{2}))) {
        return nullptr;
      } else {
        const auto hin_loc = xa_air_r18al_pnames(xa_air_blk_params(al_vec_ref(blks, h_in)), AlMap{});
        const auto ib_loc = xa_air_r19ve_iv_defset(ibv, int64_t{0}, al_fx_sub(ibk, int64_t{1}), hin_loc);
        const auto s_inits = xa_air_r19ve_drop_nth(h_inits, int64_t{0}, iv_i, nullptr);
        const auto s_latch = xa_air_r19ve_drop_nth(il_as, int64_t{0}, iv_i, nullptr);
        const auto seed_unt = xa_air_r19ve_unt_set(
          xa_air_blk_insts(al_vec_ref(blks, seed_b)),
          int64_t{0},
          al_len(xa_air_blk_insts(al_vec_ref(blks, seed_b))),
          tnt_m,
          AlMap{}
        );
        const auto e0 = [&]() -> AlVal {
          if (xa_air_r19ve_all_vars_p(s_inits) &&
            xa_air_r19ve_all_vars_p(s_latch) &&
            xa_air_r19ve_inpre_clean_p(blks, in_pre, s_inits, inv_m, seed_unt)) {
            return xa_air_r19ve_in_ext_iv(
              ibv,
              int64_t{0},
              al_fx_sub(ibk, int64_t{1}),
              hin_loc,
              tnt_m,
              vt,
              nullptr,
              nullptr
            );
          } else {
            return nullptr;
          }
        }();
        const auto e1 = [&]() -> AlVal {
          if (al_is_null(e0)) {
            return nullptr;
          } else {
            return xa_air_r19ve_in_ext_ops(
              al_list(al_nth(int64_t{1}, fcas), al_nth(int64_t{2}, fcas)),
              ib_loc,
              tnt_m,
              vt,
              al_head(e0),
              al_tail(e0)
            );
          }
        }();
        const auto e1b = al_if(al_is_null(e1), [&]() { return nullptr; }, [&]() { return xa_air_r19ve_in_ext_ops(s_latch, ib_loc, tnt_m, vt, al_head(e1), al_tail(e1)); });
        const auto e2 = al_if(al_is_null(e1b), [&]() { return nullptr; }, [&]() { return xa_air_r19ve_in_ext_ops(s_inits, AlMap{}, tnt_m, vt, al_head(e1b), al_tail(e1b)); });
        const auto forb_b = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, int64_t{0}, true), seed_b, true), in_pre, true), h_in, true), in_body, true), in_latch, true), lim_ex_b, true), esc_ex_b, true);
        const auto p_blks = al_if((al_is_null(e2) || al_is_null(al_head(e2))), [&]() { return nullptr; }, [&]() { return xa_air_r19ve_post_dag(al_list(post_b), blks, bi, h_out, forb_b, AlMap{}, nullptr); });
        const auto forb_v = xa_air_r19ve_forb_vars(
          blks,
          al_list(seed_b, h_in, in_body, in_latch, lim_ex_b, esc_ex_b),
          al_if((in_pre >= int64_t{0}), [&]() { return xa_air_r19ve_blk_defset(al_vec_ref(blks, in_pre), AlMap{}); }, [&]() { return AlMap{}; })
        );
        const auto p0_fix = al_or(
          (!al_truthy(x_val_p)),
          [&]() -> AlVal {
            return xa_air_v_has_fact_p(
              xa_air_v_param_facts(al_head(xa_air_blk_params(al_vec_ref(blks, h_out)))),
              "fix"
            );
          }
        );
        const auto step = [&]() -> AlVal {
          if (al_truthy(p0_fix) &&
            al_is_pair(p_blks) &&
            xa_air_r19ve_post_acyc_p(p_blks, blks, bi, h_out, post_b) &&
            xa_air_r19ve_post_vars_ok_p(p_blks, blks, forb_v)) {
            return xa_air_r19ve_post_step(
              p_blks,
              blks,
              al_str(xa_air_blk_name(al_vec_ref(blks, h_out))),
              xnm,
              x_val_p,
              def_m,
              inv_m,
              int64_t{0}
            );
          } else {
            return int64_t{-1};
          }
        }();
        if ((step <= int64_t{0}) ||
          (step > int64_t{65536}) ||
          (al_truthy(x_val_p) && (!((step & int64_t{7}) == int64_t{0})))) {
          return nullptr;
        } else {
          return al_list(
            int64_t{0},
            h_out,
            seed_b,
            in_pre,
            h_in,
            in_body,
            in_latch,
            lim_ex,
            esc_ex,
            post_b,
            p_blks,
            xnm,
            x_val_p,
            lim_v,
            step,
            iv_i,
            iv0,
            iv_lim,
            iv_step,
            al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, fcas))),
            al_nth(int64_t{1}, fcas),
            al_nth(int64_t{2}, fcas),
            al_head(e2),
            al_tail(e2),
            tnt_m,
            def_m,
            inv_m
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_drop_nth(auto xs, int64_t j, int64_t skip, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_r19ve_drop_nth(
      al_tail(xs),
      al_fx_add(j, int64_t{1}),
      skip,
      al_if((j == skip), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r19ve_forb_vars(std::vector<AlVal> blks, auto bs, auto m) {
  if (al_is_null(bs)) {
    return m;
  } else {
    return xa_air_r19ve_forb_vars(
      blks,
      al_tail(bs),
      xa_air_r19ve_blk_defset(al_vec_ref(blks, al_head(bs)), m)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r19_simd_early_exit_fn(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{8}) ||
    (nb > int64_t{48}) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    al_truthy(xa_air_opt_lv_avx2_p(fn)) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb)) ||
    (!(al_truthy(xa_air_opt_bw_pfx_free_p(al_map_keys(bi), "_r19")))) ||
    (!(al_truthy(xa_air_opt_bw_pfx_free_p(al_map_keys(vt), "_r19"))))) {
    return fn;
  } else {
    const auto m = xa_air_r19ve_match(fn, blks, nb);
    if (al_is_null(m)) {
      return fn;
    } else {
      const auto out = xa_air_opt_l_cfg_dce(xa_air_r19ve_emit(fn, blks, nb, m));
      if (al_truthy(xa_air_opt_loop_fn_ok_p(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20_add_nn_build(auto ks, auto def_m, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto r = al_head(ks);
    const auto ins = al_get(def_m, r);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if (al_equal(op, "l.add") && (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto pr = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
          (xa_air_v_op_arg1(a1) > int64_t{0}) &&
          (xa_air_v_op_arg1(a1) <= int64_t{65536})) {
          return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
        } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
          (xa_air_v_op_arg1(a0) > int64_t{0}) &&
          (xa_air_v_op_arg1(a0) <= int64_t{65536})) {
          return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(pr)) {
        return xa_air_r20_add_nn_build(al_tail(ks), def_m, m);
      } else {
        const auto k = al_cat(al_head(pr), al_cat(":", al_str(al_tail(pr))));
        const auto prev = al_get(m, k);
        return xa_air_r20_add_nn_build(al_tail(ks), def_m, al_put(m, k, al_cons(r, prev)));
      }
    } else {
      return xa_air_r20_add_nn_build(al_tail(ks), def_m, m);
    }
  }
}

[[nodiscard]] AlVal xa_air_r20_add_nn_map(auto nn_m, auto def_m) {
  return xa_air_r20_add_nn_build(al_map_keys(nn_m), def_m, AlMap{});
}

// local
[[nodiscard]] bool xa_air_r20_add_nn_check(auto rs, int64_t b, auto nn_m, auto idom, int64_t nb, int64_t end_b) {
  if (al_is_null(rs)) {
    return false;
  } else {
    const auto r = al_head(rs);
    const auto ub = xa_air_r17sf_dom_ub(al_get(nn_m, r), b, idom, nb, int64_t{-1});
    if ((ub >= int64_t{0}) &&
      (ub <= int64_t{268435456}) &&
      (al_fx_add(int64_t{11}, al_fx_add(al_fx_mul(int64_t{4}, ub), int64_t{4})) <= end_b)) {
      return true;
    } else {
      return xa_air_r20_add_nn_check(al_tail(rs), b, nn_m, idom, nb, end_b);
    }
  }
}

[[nodiscard]] bool xa_air_r20_add_nn_inbounds_p(std::string idx, int64_t xo, int64_t b, int64_t end_b, auto nn_m, auto add_nn_m, auto idom, int64_t nb) {
  if ((xo <= int64_t{11}) || (!((al_fx_sub(xo, int64_t{11}) & int64_t{3}) == int64_t{0}))) {
    return false;
  } else {
    const auto c = al_shr(al_fx_sub(xo, int64_t{11}), int64_t{2});
    const auto rs = al_get(add_nn_m, al_cat(idx, al_cat(":", al_str(c))));
    if (al_is_null(rs)) {
      return false;
    } else {
      return xa_air_r20_add_nn_check(rs, b, nn_m, idom, nb, end_b);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r20dd_pure_ld_p(std::string op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.lshr") ||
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
    al_equal(op, "l.select"));
}

// local
[[nodiscard]] AlVal xa_air_r20dd_iv_info(std::vector<AlVal> iv, int64_t i, int64_t n, auto has_ld, auto has_st) {
  if (i >= n) {
    return al_cons(has_ld, has_st);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (!xa_air_r20dd_pure_ld_p(op)) {
      return nullptr;
    } else {
      return xa_air_r20dd_iv_info(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_or(
          has_ld,
          [&]() -> AlVal {
            return (al_equal(op, "l.load") || al_equal(op, "l.loadx"));
          }
        ),
        al_or(has_st, [&]() -> AlVal { return nullptr; })
      );
    }
  }
}

// local
[[nodiscard]] bool xa_air_r20dd_has_st_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "l.store") || al_equal(op, "l.storex")) {
      return true;
    } else {
      return xa_air_r20dd_has_st_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_collect_defs(auto ps, std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (al_is_pair(ps)) {
    return xa_air_r20dd_collect_defs(
      al_tail(ps),
      iv,
      i,
      n,
      al_put(m, xa_air_v_param_name(al_head(ps)), true)
    );
  } else if (i >= n) {
    return m;
  } else {
    const auto ds = xa_air_inst_dsts(al_vec_ref(iv, i));
    return xa_air_r20dd_collect_defs(
      nullptr,
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_pair(ds), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] bool xa_air_r20dd_ops_no_def_p(auto ops, auto dm) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_has(dm, xa_air_v_op_arg1(a))) {
      return false;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r20dd_ops_no_def_p(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), dm);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r20dd_ops_no_def_p(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), dm);
    } else {
      return xa_air_r20dd_ops_no_def_p(al_tail(ops), dm);
    }
  }
}

/// True when no `("len-of" v)` fact in `fs` references a variable in `dm`.
// local
[[nodiscard]] bool xa_air_r20dd_facts_no_def_p(auto fs, auto dm) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_head(al_head(fs)), "len-of") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_has(dm, al_nth(int64_t{1}, al_head(fs)))) {
    return false;
  } else {
    return xa_air_r20dd_facts_no_def_p(al_tail(fs), dm);
  }
}

/// True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`.
// local
[[nodiscard]] bool xa_air_r20dd_params_no_def_p(auto ps, auto dm) {
  if (al_is_null(ps)) {
    return true;
  } else if (xa_air_r20dd_facts_no_def_p(xa_air_v_param_facts(al_head(ps)), dm)) {
    return xa_air_r20dd_params_no_def_p(al_tail(ps), dm);
  } else {
    return false;
  }
}

// local
[[nodiscard]] bool xa_air_r20dd_iv_no_def_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto dm) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    if (xa_air_r20dd_ops_no_def_p(xa_air_inst_args(ins), dm) &&
      xa_air_r20dd_facts_no_def_p(xa_air_inst_facts(ins), dm)) {
      return xa_air_r20dd_iv_no_def_p(iv, al_fx_add(i, int64_t{1}), n, dm);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] bool xa_air_r20dd_defs_local_p(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t d1, int64_t d2, auto dm) {
  if (b >= nb) {
    return true;
  } else if ((b == d1) || (b == d2)) {
    return xa_air_r20dd_defs_local_p(blks, al_fx_add(b, int64_t{1}), nb, d1, d2, dm);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (xa_air_r20dd_params_no_def_p(xa_air_blk_params(blk), dm) &&
      xa_air_r20dd_iv_no_def_p(iv, int64_t{0}, al_len(iv), dm) &&
      (al_is_null(tm) || xa_air_r20dd_ops_no_def_p(xa_air_term_args(tm), dm))) {
      return xa_air_r20dd_defs_local_p(blks, al_fx_add(b, int64_t{1}), nb, d1, d2, dm);
    } else {
      return false;
    }
  }
}

/// Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
/// sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
// local
[[nodiscard]] AlVal xa_air_r20dd_ops_ext_def(auto ops, auto dm, auto found) {
  if (al_is_null(ops)) {
    return found;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_has(dm, xa_air_v_op_arg1(a))) {
      const auto v = xa_air_v_op_arg1(a);
      if (al_eq(found, al_sym("none"))) {
        return xa_air_r20dd_ops_ext_def(al_tail(ops), dm, v);
      } else if (al_is_str(found) && al_equal(found, v)) {
        return xa_air_r20dd_ops_ext_def(al_tail(ops), dm, found);
      } else {
        return al_sym("many");
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r20dd_ops_ext_def(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), dm, found);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r20dd_ops_ext_def(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), dm, found);
    } else {
      return xa_air_r20dd_ops_ext_def(al_tail(ops), dm, found);
    }
  }
}

/// Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`).
// local
[[nodiscard]] AlVal xa_air_r20dd_facts_ext_def(auto fs, auto dm, auto found) {
  if (al_is_null(fs)) {
    return found;
  } else {
    const auto f = al_head(fs);
    if (al_is_pair(f) &&
      al_equal(al_head(f), "len-of") &&
      al_is_pair(al_tail(f)) &&
      al_has(dm, al_nth(int64_t{1}, f))) {
      const auto v = al_nth(int64_t{1}, f);
      if (al_eq(found, al_sym("none"))) {
        return xa_air_r20dd_facts_ext_def(al_tail(fs), dm, v);
      } else if (al_is_str(found) && al_equal(found, v)) {
        return xa_air_r20dd_facts_ext_def(al_tail(fs), dm, found);
      } else {
        return al_sym("many");
      }
    } else {
      return xa_air_r20dd_facts_ext_def(al_tail(fs), dm, found);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_iv_ext_def(std::vector<AlVal> iv, int64_t i, int64_t n, auto dm, auto found) {
  if (i >= n) {
    return found;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto f1 = xa_air_r20dd_ops_ext_def(xa_air_inst_args(ins), dm, found);
    const auto f2 = al_if(al_eq(f1, al_sym("many")), [&]() { return al_sym("many"); }, [&]() { return xa_air_r20dd_facts_ext_def(xa_air_inst_facts(ins), dm, f1); });
    if (al_eq(f2, al_sym("many"))) {
      return al_sym("many");
    } else {
      return xa_air_r20dd_iv_ext_def(iv, al_fx_add(i, int64_t{1}), n, dm, f2);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_blk_ext_def(auto blk, auto dm, auto found) {
  const auto iv = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto f1 = xa_air_r20dd_iv_ext_def(iv, int64_t{0}, al_len(iv), dm, found);
  if (al_eq(f1, al_sym("many")) || al_is_null(tm)) {
    return f1;
  } else {
    return xa_air_r20dd_ops_ext_def(xa_air_term_args(tm), dm, f1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_try_d2_param(int64_t cand, int64_t d1, std::vector<AlVal> blks, int64_t nb, auto preds_m, auto it, auto dm1, auto other_ref) {
  if (al_is_null(cand) || (cand <= int64_t{0}) || (cand == d1)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, cand);
    const auto at = xa_air_blk_attrs(blk);
    const auto ps = al_get(preds_m, cand);
    if (al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      (al_head(ps) == d1) &&
      al_is_null(xa_air_blk_params(blk)) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
      (!(al_has(it, al_str(xa_air_blk_name(blk))))) &&
      xa_air_r20dd_defs_local_p(blks, int64_t{0}, nb, d1, cand, dm1) &&
      xa_air_r20dd_ops_no_def_p(xa_air_v_op_arg2(other_ref), dm1)) {
      const auto v = xa_air_r20dd_blk_ext_def(blk, dm1, al_sym("none"));
      if (al_is_str(v)) {
        return al_cons(cand, v);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_find_st_preds(auto ps, int64_t d1, int64_t d2, std::string d1nm, std::vector<AlVal> blks, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto blk = al_vec_ref(blks, p);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto ok = ((!(p == d1)) &&
      (!(p == d2)) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "jump") &&
      al_is_null(xa_air_term_attrs(tm)) &&
      (xa_list_len(tas) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), d1nm) &&
      xa_air_r20dd_has_st_p(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk))));
    return xa_air_r20dd_find_st_preds(
      al_tail(ps),
      d1,
      d2,
      d1nm,
      blks,
      al_if(al_truthy(ok), [&]() { return al_cons(p, acc); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_find_cand(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto preds_m, auto it) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto ps = al_get(preds_m, b);
    if (!((b > int64_t{0}) &&
      al_is_pair(ps) &&
      al_is_pair(al_tail(ps)) &&
      (xa_list_len(ps) <= int64_t{64}) &&
      (al_len(iv) >= int64_t{1}) &&
      (al_len(iv) <= int64_t{8}) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
      (!(al_has(it, bnm))) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_is_null(xa_air_term_attrs(tm)) &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) {
      return xa_air_r20dd_find_cand(blks, al_fx_add(b, int64_t{1}), nb, bi, preds_m, it);
    } else {
      const auto ii = xa_air_r20dd_iv_info(iv, int64_t{0}, al_len(iv), nullptr, nullptr);
      if (al_is_null(ii) || (!al_truthy(al_head(ii)))) {
        return xa_air_r20dd_find_cand(blks, al_fx_add(b, int64_t{1}), nb, bi, preds_m, it);
      } else {
        const auto dm1 = xa_air_r20dd_collect_defs(xa_air_blk_params(blk), iv, int64_t{0}, al_len(iv), AlMap{});
        const auto loc0 = xa_air_r20dd_defs_local_p(blks, int64_t{0}, nb, b, int64_t{-1}, dm1);
        const auto d2p = [&]() -> AlVal {
          if (al_truthy(loc0)) {
            return nullptr;
          } else {
            const auto t1 = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
            const auto t2 = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
            const auto diff_p = ((!al_is_null(t1)) && (!al_is_null(t2)) && (!(t1 == t2)));
            const auto r1 = al_if(al_truthy(diff_p), [&]() { return xa_air_r20dd_try_d2_param(t1, b, blks, nb, preds_m, it, dm1, al_nth(int64_t{2}, tas)); }, [&]() { return nullptr; });
            if (!al_is_null(r1)) {
              return r1;
            } else if (al_truthy(diff_p)) {
              return xa_air_r20dd_try_d2_param(t2, b, blks, nb, preds_m, it, dm1, al_nth(int64_t{1}, tas));
            } else {
              return nullptr;
            }
          }
        }();
        const auto d2 = al_if(al_is_null(d2p), [&]() { return int64_t{-1}; }, [&]() { return al_head(d2p); });
        const auto vout = al_if(al_is_null(d2p), [&]() { return ""; }, [&]() { return al_tail(d2p); });
        const auto loc_ok = al_or(loc0, [&]() -> AlVal { return (!al_is_null(d2p)); });
        const auto sps = al_if(al_truthy(loc_ok), [&]() { return xa_air_r20dd_find_st_preds(ps, b, d2, bnm, blks, nullptr); }, [&]() { return nullptr; });
        if (al_truthy(loc_ok) && al_is_pair(sps) && (xa_list_len(sps) <= int64_t{48})) {
          return al_list(b, d2, vout, sps);
        } else {
          return xa_air_r20dd_find_cand(blks, al_fx_add(b, int64_t{1}), nb, bi, preds_m, it);
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_bind_ps(auto ps, auto args, auto sm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return sm;
  } else {
    return xa_air_r20dd_bind_ps(
      al_tail(ps),
      al_tail(args),
      al_put(sm, xa_air_v_param_name(al_head(ps)), al_head(args))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_clone_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sm, std::string pfx, auto acc) {
  if (i >= n) {
    return al_cons(al_reverse(acc), sm);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr);
    const auto fs = xa_air_inst_facts(ins);
    const auto nfacts = al_if((al_is_pair(fs) && al_truthy(xa_air_opt_subst_facts_need_p(fs, sm))), [&]() { return xa_air_opt_subst_facts(fs, sm, nullptr); }, [&]() { return fs; });
    const auto dr = [&]() -> AlVal {
      if (al_is_pair(ds)) {
        const auto onm = xa_air_v_dst_name(al_head(ds));
        const auto nnm = al_cat(pfx, onm);
        return al_cons(al_list(al_list(nnm, xa_air_v_dst_type(al_head(ds)))), al_put(sm, onm, al_list(al_sym("var"), nnm)));
      } else {
        return al_cons(ds, sm);
      }
    }();
    const auto nins = xa_air_mk_inst(
      al_head(dr),
      xa_air_inst_op(ins),
      nargs,
      nfacts,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_r20dd_clone_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_tail(dr),
      pfx,
      al_cons(nins, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_rw_br_ref(auto ref, std::string d2nm, std::string vout, auto sm) {
  const auto tnm = al_str(xa_air_v_op_arg1(ref));
  const auto nargs0 = xa_air_opt_subst_ops(xa_air_v_op_arg2(ref), sm, nullptr);
  const auto nargs = [&]() -> AlVal {
    if ((!(al_equal(d2nm, ""))) && al_equal(tnm, d2nm) && (!(al_equal(vout, "")))) {
      const auto vop = al_head(xa_air_opt_subst_ops(al_list(al_list(al_sym("var"), vout)), sm, nullptr));
      return xa_append_fast(nargs0, al_list(vop));
    } else {
      return nargs0;
    }
  }();
  return al_list(al_sym("blk-ref"), tnm, nargs);
}

// local
[[nodiscard]] AlVal xa_air_r20dd_apply_preds(auto sps, int64_t d1, std::string d2nm, std::string vout, std::vector<AlVal> blks, int64_t rd, int64_t k, auto edits) {
  if (al_is_null(sps)) {
    return edits;
  } else {
    const auto p = al_head(sps);
    const auto pblk = al_vec_ref(blks, p);
    const auto piv = xa_air_blk_insts(pblk);
    const auto d1blk = al_vec_ref(blks, d1);
    const auto d1iv = xa_air_blk_insts(d1blk);
    const auto d1tm = xa_air_blk_term(d1blk);
    const auto jargs = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(pblk))));
    const auto sm0 = xa_air_r20dd_bind_ps(xa_air_blk_params(d1blk), jargs, AlMap{});
    const auto pfx = al_cat("_r20d", al_cat(al_str(rd), al_cat("x", al_cat(al_str(k), "_"))));
    const auto c1 = xa_air_r20dd_clone_iv(d1iv, int64_t{0}, al_len(d1iv), sm0, pfx, nullptr);
    const auto sm1 = al_tail(c1);
    const auto d1tas = xa_air_term_args(d1tm);
    const auto nc1 = al_head(xa_air_opt_subst_ops(al_list(al_nth(int64_t{0}, d1tas)), sm1, nullptr));
    const auto ntm1 = xa_air_mk_term(
      "br",
      al_list(
        nc1,
        xa_air_r20dd_rw_br_ref(al_nth(int64_t{1}, d1tas), d2nm, vout, sm1),
        xa_air_r20dd_rw_br_ref(al_nth(int64_t{2}, d1tas), d2nm, vout, sm1)
      ),
      xa_air_term_src(d1tm),
      nullptr
    );
    const auto niv1 = xa_air_list_to_vec(
      xa_append_fast(
        al_reverse(xa_air_opt_gvn_prefix(piv, int64_t{0}, al_len(piv), nullptr)),
        al_head(c1)
      )
    );
    const auto npblk = xa_air_mk_blk(
      p,
      xa_air_blk_name(pblk),
      xa_air_blk_params(pblk),
      niv1,
      ntm1,
      xa_air_blk_attrs(pblk)
    );
    return xa_air_r20dd_apply_preds(
      al_tail(sps),
      d1,
      d2nm,
      vout,
      blks,
      rd,
      al_fx_add(k, int64_t{1}),
      al_put(edits, p, npblk)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_one(auto fn, int64_t rd) {
  const auto at = xa_air_fn_attrs(fn);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto p0 = al_cat("_r20d", al_cat(al_str(rd), "x"));
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{6}) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    (!(al_truthy(xa_air_opt_bw_pfx_free_p(al_map_keys(bi), p0)))) ||
    (!(al_truthy(xa_air_opt_bw_pfx_free_p(al_map_keys(vt), p0))))) {
    return fn;
  } else {
    const auto preds_m = al_nth(int64_t{0}, xa_air_opt_blks_pri(blks, bi));
    const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_air_r20dd_find_cand(blks, int64_t{1}, nb, bi, preds_m, it);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto d1 = al_nth(int64_t{0}, hit);
      const auto d2 = al_nth(int64_t{1}, hit);
      const auto vout = al_nth(int64_t{2}, hit);
      const auto sps = al_nth(int64_t{3}, hit);
      const auto d2nm = al_if((d2 >= int64_t{0}), [&]() { return al_str(xa_air_blk_name(al_vec_ref(blks, d2))); }, [&]() { return ""; });
      const auto ed0 = xa_air_r20dd_apply_preds(sps, d1, d2nm, vout, blks, rd, int64_t{0}, AlMap{});
      const auto ed1 = [&]() -> AlVal {
        if (d2 < int64_t{0}) {
          return ed0;
        } else {
          const auto d1blk = al_vec_ref(blks, d1);
          const auto d1tm = xa_air_blk_term(d1blk);
          const auto d1tas = xa_air_term_args(d1tm);
          const auto ntm1 = xa_air_mk_term(
            "br",
            al_list(
              al_nth(int64_t{0}, d1tas),
              xa_air_r20dd_rw_br_ref(al_nth(int64_t{1}, d1tas), d2nm, vout, AlMap{}),
              xa_air_r20dd_rw_br_ref(al_nth(int64_t{2}, d1tas), d2nm, vout, AlMap{})
            ),
            xa_air_term_src(d1tm),
            xa_air_term_attrs(d1tm)
          );
          const auto nd1 = xa_air_mk_blk(
            d1,
            xa_air_blk_name(d1blk),
            xa_air_blk_params(d1blk),
            xa_air_blk_insts(d1blk),
            ntm1,
            xa_air_blk_attrs(d1blk)
          );
          const auto d2blk = al_vec_ref(blks, d2);
          const auto vpnm = al_cat(p0, "_p");
          const auto vty = xa_air_v_op_type(al_list(al_sym("var"), vout), vt);
          const auto d2ps = xa_append_fast(xa_air_blk_params(d2blk), al_list(al_list(vpnm, vty)));
          const auto d2sm = al_put(AlMap{}, vout, al_list(al_sym("var"), vpnm));
          const auto nd2 = al_at_c<0>(xa_air_opt_apply_subst_blks(
            xa_air_list_to_vec(
              al_list(
                xa_air_mk_blk(
                  d2,
                  d2nm,
                  d2ps,
                  xa_air_blk_insts(d2blk),
                  xa_air_blk_term(d2blk),
                  xa_air_blk_attrs(d2blk)
                )
              )
            ),
            int64_t{0},
            int64_t{1},
            d2sm,
            nullptr
          ));
          return al_put(al_put(ed0, d1, nd1), d2, nd2);
        }
      }();
      const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, ed1, nullptr);
      const auto out = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1));
      if (al_truthy(xa_air_opt_loop_fn_ok_p(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r20dd_rounds(auto fn, int64_t rd, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto nfn = xa_air_r20dd_one(fn, rd);
    if (al_eq(nfn, fn)) {
      return fn;
    } else {
      return xa_air_r20dd_rounds(nfn, al_fx_add(rd, int64_t{1}), al_fx_sub(rem, int64_t{1}));
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r20_dup_disp_fn(auto fn) {
  return xa_air_r20dd_rounds(fn, int64_t{0}, int64_t{3});
}

// local
[[nodiscard]] AlVal xa_air_r20rf_isect(auto old, int64_t lo, int64_t hi) {
  const auto l1 = [&]() -> AlVal {
    if (al_is_pair(old)) {
      if (al_head(old) > lo) {
        return al_head(old);
      } else {
        return lo;
      }
    } else {
      return lo;
    }
  }();
  const auto h1 = [&]() -> AlVal {
    if (al_is_pair(old)) {
      if (al_tail(old) < hi) {
        return al_tail(old);
      } else {
        return hi;
      }
    } else {
      return hi;
    }
  }();
  if (l1 <= h1) {
    return al_cons(l1, h1);
  } else {
    return old;
  }
}

/// True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`).
// local
[[nodiscard]] bool xa_air_r20rf_ops_has_blk_p(auto ops, std::string bnm) {
  if (al_is_null(ops)) {
    return false;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(ops))), bnm)) {
    return true;
  } else {
    return xa_air_r20rf_ops_has_blk_p(al_tail(ops), bnm);
  }
}

/// True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`.
// local
[[nodiscard]] bool xa_air_r20rf_inst_has_blk_p(std::vector<AlVal> iv, int64_t i, int64_t n, std::string bnm) {
  if (i >= n) {
    return false;
  } else if (xa_air_r20rf_ops_has_blk_p(xa_air_inst_args(al_vec_ref(iv, i)), bnm)) {
    return true;
  } else {
    return xa_air_r20rf_inst_has_blk_p(iv, al_fx_add(i, int64_t{1}), n, bnm);
  }
}

[[nodiscard]] AlVal xa_air_r20_rf_edge_rm(int64_t b, std::vector<AlVal> blks, auto bi, auto preds_m, auto def_m, auto vt, auto out_rm_m, auto idom) {
  const auto idb = al_get(idom, b);
  const auto rm0 = al_if(((b > int64_t{0}) && (!al_is_null(idb)) && al_has(out_rm_m, idb)), [&]() { return al_get(out_rm_m, idb); }, [&]() { return AlMap{}; });
  const auto ps = al_get(preds_m, b);
  const auto bblk = al_if((b > int64_t{0}), [&]() { return al_vec_ref(blks, b); }, [&]() { return nullptr; });
  if (!((b > int64_t{0}) &&
    al_is_pair(ps) &&
    al_is_null(al_tail(ps)) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler")))))) {
    return rm0;
  } else {
    const auto p = al_head(ps);
    const auto pblk = al_vec_ref(blks, p);
    const auto tm = xa_air_blk_term(pblk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (!((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) {
      return rm0;
    } else {
      const auto tb = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto fb = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      const auto piv = xa_air_blk_insts(pblk);
      if (al_is_null(tb) ||
        al_is_null(fb) ||
        (tb == fb) ||
        ((!(b == tb)) && (!(b == fb))) ||
        xa_air_r20rf_inst_has_blk_p(piv, int64_t{0}, al_len(piv), al_str(xa_air_blk_name(bblk)))) {
        return rm0;
      } else {
        const auto is_t = (b == tb);
        const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
        const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
        if (!((xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, cas), vt)), "i64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))))) {
          return rm0;
        } else {
          const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
          const auto old = al_get(rm0, x);
          const auto nr = [&]() -> AlVal {
            if (al_equal(cop, "l.ult") && al_truthy(is_t) && (k > int64_t{0})) {
              return al_cons(int64_t{0}, al_fx_sub(k, int64_t{1}));
            } else if (al_equal(cop, "l.ule") && al_truthy(is_t) && (k >= int64_t{0})) {
              return al_cons(int64_t{0}, k);
            } else if (al_equal(cop, "l.eq") && al_truthy(is_t)) {
              return al_cons(k, k);
            } else if (!al_is_pair(old)) {
              return nullptr;
            } else if (al_equal(cop, "l.lt") && al_truthy(is_t) && (k > al_head(old))) {
              return al_cons(al_head(old), al_fx_sub(k, int64_t{1}));
            } else if (al_equal(cop, "l.lt") && (!al_truthy(is_t))) {
              return al_cons(k, al_tail(old));
            } else if (al_equal(cop, "l.le") && al_truthy(is_t)) {
              return al_cons(al_head(old), k);
            } else if (al_equal(cop, "l.le") && (!al_truthy(is_t)) && (k < al_tail(old))) {
              return al_cons(al_fx_add(k, int64_t{1}), al_tail(old));
            } else if (al_equal(cop, "l.ge") && al_truthy(is_t)) {
              return al_cons(k, al_tail(old));
            } else if (al_equal(cop, "l.ge") && (!al_truthy(is_t)) && (k > al_head(old))) {
              return al_cons(al_head(old), al_fx_sub(k, int64_t{1}));
            } else if (al_equal(cop, "l.gt") && al_truthy(is_t) && (k < al_tail(old))) {
              return al_cons(al_fx_add(k, int64_t{1}), al_tail(old));
            } else if (al_equal(cop, "l.gt") && (!al_truthy(is_t))) {
              return al_cons(al_head(old), k);
            } else {
              return nullptr;
            }
          }();
          if (al_is_null(nr)) {
            return rm0;
          } else {
            return al_put(rm0, x, xa_air_r20rf_isect(old, al_head(nr), al_tail(nr)));
          }
        }
      }
    }
  }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier).
[[nodiscard]] std::string xa_air_r19_inl_pwf_text(std::string txt) {
  const auto pr = xa_air_parse_str(txt);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), nullptr);
    const auto out = xa_air_opt_r16_inl_leaf_pwf_fns(fns, xa_air_r3_ptw_twins_map(fns));
    const auto nm = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), out, xa_air_mod_attrs(m));
    const auto vr = xa_air_verify_mod(nm);
    if (al_truthy(al_head(vr))) {
      return xa_air_print_mod(nm);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr), "")));
    }
  }
}

/// Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`.
[[nodiscard]] std::string xa_air_r19_verify_text(std::string txt) {
  const auto pr = xa_air_parse_str(txt);
  if (al_is_null(al_head(pr))) {
    return al_cat("PARSE-ERR:", al_str(al_tail(pr)));
  } else {
    const auto vr = xa_air_verify_mod(al_tail(pr));
    if (al_truthy(al_head(vr))) {
      return "OK";
    } else {
      return al_cat("VERIFY-ERR:", xa_air_drv_join_errs(al_nth(int64_t{1}, vr), ""));
    }
  }
}

/// Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
/// divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
/// `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
/// destination `dn` keep the temporaries of different rewrites apart).
[[nodiscard]] AlVal xa_air_opt_kd_drw(auto opstr, auto u32_p, auto ra, auto rb, auto dn, auto valtbl) {
  const auto sdn = al_str(dn);
  return al_list(
    opstr,
    true,
    u32_p,
    al_tail(ra),
    al_if((al_head(rb) == al_tail(rb)), [&]() { return al_head(rb); }, [&]() { return nullptr; }),
    ((!al_is_null(valtbl)) &&
      (!(al_has(valtbl, al_cat("_kdu_q_", sdn)) ||
        al_has(valtbl, al_cat("_kdu_h_", sdn)) ||
        al_has(valtbl, al_cat("_kdu_p_", sdn)))))
  );
}

/// Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
/// truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
/// remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
/// instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
[[nodiscard]] AlVal xa_air_opt_kd_rem_st(auto st, auto dn, auto opstr, auto ra, auto rb, auto valtbl) {
  if (al_is_pair(ra) &&
    al_is_pair(rb) &&
    (al_head(ra) >= int64_t{0}) &&
    (al_head(rb) >= int64_t{1})) {
    const auto bm1 = (al_tail(rb) - int64_t{1});
    const auto rr = al_cons(int64_t{0}, al_if((al_tail(ra) < bm1), [&]() { return al_tail(ra); }, [&]() { return bm1; }));
    return std::vector<AlVal>{
      al_put(al_at_c<0>(st), dn, rr),
      al_put(al_at_c<1>(st), dn, rr),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_put(al_at_c<7>(st), dn, xa_air_opt_kd_drw(opstr, nullptr, ra, rb, dn, valtbl)),
    };
  } else {
    return st;
  }
}

/// Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
/// 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
/// = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
/// and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
[[nodiscard]] AlVal xa_air_opt_kd_umagic(auto d, auto xmax, int64_t s, auto p) {
  if (s > int64_t{63}) {
    return nullptr;
  } else {
    const auto m = (al_div(p, d) + ((al_mod(p, d) == int64_t{0}) ? int64_t{0} : int64_t{1}));
    const auto e = ((m * d) - p);
    const auto xr = (((al_div(xmax, d) + int64_t{1}) * d) - int64_t{1});
    if (m >= al_big_int("18446744073709551616")) {
      return nullptr;
    } else if ((xr * e) < p) {
      return al_cons(s, m);
    } else {
      return xa_air_opt_kd_umagic(d, xmax, al_fx_add(s, int64_t{1}), (p * int64_t{2}));
    }
  }
}

/// Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
/// non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
/// (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
/// in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
[[nodiscard]] AlVal xa_air_opt_kd_div_rw(auto ins, auto opstr, auto drw) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  const auto src = xa_air_inst_src(ins);
  const auto attrs0 = xa_air_inst_attrs(ins);
  const auto rem_p = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
  const auto xmax = al_nth(int64_t{3}, drw);
  const auto d = al_nth(int64_t{4}, drw);
  const auto mg = [&]() -> AlVal {
    if (al_truthy(al_nth(int64_t{5}, drw)) &&
      al_is_int(d) &&
      (!al_is_f64(d)) &&
      (d >= int64_t{3}) &&
      (xa_air_opt_u64_pow2_exp(d) < int64_t{1}) &&
      al_is_int(xmax) &&
      (!al_is_f64(xmax)) &&
      (xmax >= d)) {
      return xa_air_opt_kd_umagic(d, xmax, int64_t{0}, al_big_int("18446744073709551616"));
    } else {
      return nullptr;
    }
  }();
  if (al_is_int(d) &&
    (!al_is_f64(d)) &&
    (d >= int64_t{1}) &&
    al_is_int(xmax) &&
    (!al_is_f64(xmax)) &&
    (xmax >= int64_t{0}) &&
    (xmax < d)) {
    return xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(
        al_if(al_truthy(rem_p), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); }),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      xa_air_inst_facts(ins),
      src,
      nullptr
    );
  } else if (!al_is_null(mg)) {
    const auto dn = al_str(xa_air_v_dst_name(al_head(dsts)));
    const auto a0 = al_nth(int64_t{0}, args);
    const auto s = al_head(mg);
    const auto fa = xa_air_opt_attrs_del(xa_air_opt_attrs_del(attrs0, "nz"), "u32");
    const auto qn = al_if(al_truthy(rem_p), [&]() { return al_cat("_kdu_q_", dn); }, [&]() { return nullptr; });
    const auto q_dsts = al_if(al_truthy(rem_p), [&]() { return al_list(al_list(qn, "i64")); }, [&]() { return dsts; });
    const auto hn = al_cat("_kdu_h_", dn);
    const auto qi = [&]() -> AlVal {
      if (s == int64_t{0}) {
        return al_list(
          xa_air_mk_inst(
            q_dsts,
            "l.umulh",
            al_list(a0, al_list(al_sym("imm-i"), xa_air_opt_i64_wrap(al_tail(mg)))),
            al_if(al_truthy(rem_p), [&]() { return nullptr; }, [&]() { return xa_air_inst_facts(ins); }),
            src,
            al_if(al_truthy(rem_p), [&]() { return nullptr; }, [&]() { return fa; })
          )
        );
      } else {
        return al_list(
          xa_air_mk_inst(
            q_dsts,
            "l.shr",
            al_list(al_list(al_sym("var"), hn), al_list(al_sym("imm-i"), s)),
            al_if(al_truthy(rem_p), [&]() { return nullptr; }, [&]() { return xa_air_inst_facts(ins); }),
            src,
            al_if(al_truthy(rem_p), [&]() { return nullptr; }, [&]() { return fa; })
          ),
          xa_air_mk_inst(
            al_list(al_list(hn, "i64")),
            "l.umulh",
            al_list(a0, al_list(al_sym("imm-i"), xa_air_opt_i64_wrap(al_tail(mg)))),
            nullptr,
            src,
            nullptr
          )
        );
      }
    }();
    if (!al_truthy(rem_p)) {
      return qi;
    } else {
      const auto pn = al_cat("_kdu_p_", dn);
      return al_cons(xa_air_mk_inst(
        dsts,
        "l.sub",
        al_list(a0, al_list(al_sym("var"), pn)),
        xa_air_inst_facts(ins),
        src,
        fa
      ), al_cons(xa_air_mk_inst(
        al_list(al_list(pn, "i64")),
        "l.mul",
        al_list(al_list(al_sym("var"), qn), al_list(al_sym("imm-i"), d)),
        nullptr,
        src,
        nullptr
      ), qi));
    }
  } else {
    const auto u32_p = al_nth(int64_t{2}, drw);
    const auto has_nz = xa_air_opt_tags_has_p(attrs0, "nz");
    const auto has_u32 = xa_air_opt_tags_has_p(attrs0, "u32");
    if (al_equal(opstr, "l.sdiv") ||
      al_equal(opstr, "l.srem") ||
      (!al_truthy(has_nz)) ||
      (al_truthy(u32_p) && (!al_truthy(has_u32)))) {
      const auto a1 = al_if(al_truthy(has_nz), [&]() { return attrs0; }, [&]() { return xa_air_opt_attrs_set(attrs0, "nz", true); });
      const auto a2 = al_if((al_truthy(u32_p) && (!al_truthy(has_u32))), [&]() { return xa_air_opt_attrs_set(a1, "u32", true); }, [&]() { return a1; });
      return xa_air_mk_inst(
        dsts,
        (al_truthy(rem_p) ? "l.urem" : "l.udiv"),
        args,
        xa_air_inst_facts(ins),
        src,
        a2
      );
    } else {
      return nullptr;
    }
  }
}

/// Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed.
// local
[[nodiscard]] AlVal xa_air_opt_kd_rem_st_n(auto m, auto f, auto op) {
  if (al_is_null(m)) {
    return int64_t{-1};
  } else {
    return xa_air_opt_loop_st_n(m, f, op);
  }
}

/// True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs.
// local
[[nodiscard]] AlVal xa_air_opt_kd_umagic_ok(auto d, auto xmax, auto xs) {
  const auto mg = xa_air_opt_kd_umagic(d, xmax, int64_t{0}, al_big_int("18446744073709551616"));
  return al_and(
    (!al_is_null(mg)),
    [&]() -> AlVal {
      return xa_air_opt_kd_umagic_pts(
        d,
        al_tail(mg),
        xa_air_opt_kb_pow2(al_fx_add(int64_t{64}, al_head(mg))),
        xs
      );
    }
  );
}

/// True when floor(x*m / p) = floor(x/d) for every x in xs.
// local
[[nodiscard]] AlVal xa_air_opt_kd_umagic_pts(auto d, auto m, auto p, auto xs) {
  return al_or(
    al_is_null(xs),
    [&]() -> AlVal {
      return al_and(
        (al_div((al_head(xs) * m), p) == al_div(al_head(xs), d)),
        [&]() -> AlVal {
          return xa_air_opt_kd_umagic_pts(d, m, p, al_tail(xs));
        }
      );
    }
  );
}

/// AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
/// `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
/// fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
[[nodiscard]] AlVal xa_air_opt_kd_rem_selftest() {
  const auto src = al_cat("(air-module kr_st\n", "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n", "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n", "      (= (o i64) (l.add r a)) (ret o)))\n", "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n", "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n", "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n", "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n", "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n", "      (= (o i64) (l.add r q)) (ret o)))\n", "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n");
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("kr-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto lo = xa_air_opt_l_mod(m0);
    const auto m = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return nullptr; }, [&]() { return al_tail(lo); });
    const auto v1 = al_if(al_is_null(m), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod_opts(m, true); });
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "kr-out-verify"),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.urem") == int64_t{1}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.srem") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.sar") == int64_t{0})),
          "kr-rem-var-urem-floor-fix-folded"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.umulh") == int64_t{1}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.srem") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.urem") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.mulh") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.sar") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.shr") == int64_t{0})),
          "kr-rem-const-bounded-magic"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.umulh") == int64_t{1}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sdiv") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.udiv") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sub") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.add") == int64_t{0})),
          "kr-div-wide-fixup-free-magic"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.umulh") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.urem") == int64_t{0})),
          "kr-rem-unbounded-stays-signed"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.srem") == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.shr") >= int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_is_null(xa_air_opt_kd_drw(
                      "l.srem",
                      nullptr,
                      al_cons(int64_t{0}, int64_t{9}),
                      al_cons(int64_t{100}, int64_t{100}),
                      "r",
                      al_put(AlMap{}, "_kdu_q_r", true)
                    )))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(al_nth(int64_t{5}, xa_air_opt_kd_drw(
                          "l.srem",
                          nullptr,
                          al_cons(int64_t{0}, int64_t{9}),
                          al_cons(int64_t{100}, int64_t{100}),
                          "r",
                          al_put(AlMap{}, "_kdu_q_r", true)
                        ))),
                        [&]() -> AlVal {
                          return al_nth(int64_t{5}, xa_air_opt_kd_drw(
                            "l.srem",
                            nullptr,
                            al_cons(int64_t{0}, int64_t{9}),
                            al_cons(int64_t{100}, int64_t{100}),
                            "r",
                            al_put(AlMap{}, "x", true)
                          ));
                        }
                      );
                    }
                  );
                }
              );
            }
          ),
          "kr-temp-name-clash-falls-back"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_small", "l.umulh") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.mulh") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.srem") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.sdiv") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.urem") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.udiv") == int64_t{0})),
          "kr-dividend-below-divisor-folds"
        ),
        xa_air_opt_licm_st_check(
          [&]() -> AlVal {
            const auto w63 = int64_t{9223372036854775807LL};
            return al_and(
              al_equal(al_head(xa_air_opt_kd_umagic(
                int64_t{100},
                int64_t{1023},
                int64_t{0},
                al_big_int("18446744073709551616")
              )), int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_kd_umagic_ok(
                    int64_t{100},
                    int64_t{1023},
                    sexp(int64_t{0}, int64_t{99}, int64_t{100}, int64_t{101}, int64_t{1023})
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_opt_kd_umagic_ok(
                        int64_t{7},
                        int64_t{1152921504606846975LL},
                        sexp(int64_t{0}, int64_t{6}, int64_t{7}, int64_t{8}, int64_t{1152921504606846975LL})
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_opt_kd_umagic_ok(
                            int64_t{100},
                            w63,
                            al_list(int64_t{0}, int64_t{99}, int64_t{100}, (w63 - int64_t{1}), w63)
                          ),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xa_air_opt_kd_umagic(
                                (w63 - int64_t{1}),
                                w63,
                                int64_t{0},
                                al_big_int("18446744073709551616")
                              )),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_opt_kd_umagic_ok(
                                    int64_t{3},
                                    w63,
                                    al_list(int64_t{0}, int64_t{2}, int64_t{3}, (w63 - int64_t{1}), w63)
                                  ),
                                  [&]() -> AlVal {
                                    return (al_tail(xa_air_opt_kd_umagic(int64_t{100}, w63, int64_t{0}, al_big_int("18446744073709551616"))) >= al_big_int("9223372036854775808"));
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
          }(),
          "kr-umagic-exact-at-bounds"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.umulh") == int64_t{0}) &&
            (xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.urem") == int64_t{0})),
          "kr-rem-neg-divisor-stays-signed"
        )
      ),
      nullptr
    );
  }
}

