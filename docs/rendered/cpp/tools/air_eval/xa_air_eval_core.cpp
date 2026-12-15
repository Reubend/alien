// [Alien pure view (cpp) | 188 fns, 0 structs | 2 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_future(const T&) { return false; }
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

/// Homogeneous list of strings (formatted tokens, function order, CLI args).
using XaaeStrList = std::vector<std::string>;

/// Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts).
using XaaeIntList = std::vector<int64_t>;

/// Set of exited/dead arena generation ids (`gen -> bool`).
using XaaeGenSet = std::unordered_map<int64_t, bool>;

/// Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes).
using XaaeIntMap = std::unordered_map<int64_t, int64_t>;

/// Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`).
using XaaeMemMap = std::unordered_map<int64_t, AlVal>;

/// String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config).
using XaaeStrMap = std::unordered_map<std::string, AlVal>;

/// Heterogeneous host map used for user-level AIR map values.
using XaaeAnyMap = std::unordered_map<AlVal, AlVal>;

/// Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
/// or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
using XaaeEnvMap = AlVal;

/// Stack of active arena frames pairing `(gen-id . owner-frame-id)`.
using XaaeArenaStack = std::vector<std::pair<int64_t, int64_t>>;

/// Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries.
using XaaeFmtStk = std::vector<std::pair<int64_t, AlVal>>;

/// Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure.
using XaaeParseRes = std::pair<bool, AlVal>;

/// Homogeneous list of key-value or element pairs.
template <typename A = AlVal, typename B = AlVal>
using XaaePairList = std::vector<std::pair<A, B>>;

/// Unary predicate function type.
template <typename A = AlVal>
using XaaePred = std::function<bool(A)>;

/// Homogeneous list of arbitrary runtime or AST values.
using XaaeAnyList = std::vector<AlVal>;

/// Homogeneous flat vector of arbitrary runtime or AST values.
using XaaeAnyVec = std::vector<AlVal>;

/// Self-test case outcome #(name passed-p got-str expected-str).
using XaaeStResult = std::tuple<std::string, bool, std::string, std::string>;

/// List of recorded self-test case outcomes.
using XaaeStList = std::vector<XaaeStResult>;

[[nodiscard]] AlVal xaire_reify_mem_loop(AlSym mode, AlVal v, XaaeAnyList stk, XaaeMemMap mem, XaaeGenSet vis, int64_t budget);
[[nodiscard]] XaaeAnyMap xaire_map_from_reified(XaaePairList<AlVal, AlVal> ps, XaaeAnyMap m);
[[nodiscard]] AlVal xaire_mkv_tag(auto x);
[[nodiscard]] bool xaire_mkv_p(auto v);
[[nodiscard]] AlVal xaire_nanreg_key();
[[nodiscard]] bool xaire_nanreg_key_p(auto k);
[[nodiscard]] XaaeAnyList xaire_map_nanreg(XaaeAnyMap m);
[[nodiscard]] XaaeAnyList xaire_entries_orig_keys(XaaePairList<AlVal, AlVal> es, XaaeAnyList acc);
[[nodiscard]] XaaeAnyMap xaire_plain_from_entries(XaaePairList<AlVal, AlVal> es, XaaeAnyMap acc);
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_map_plain_pairs(XaaeAnyMap m);
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_entries_plain_pairs(XaaePairList<AlVal, AlVal> es, XaaePairList<AlVal, AlVal> acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_evac_finish(AlVal val, XaaeAnyList stk, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_evac_push(AlVal v, XaaeAnyList stk, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst);
[[nodiscard]] bool xaire_quote_form_rev_p(XaaeAnyList ritems);
[[nodiscard]] std::pair<XaaeAnyList, AlVal> xaire_collect_pair(AlVal p, XaaeAnyList acc);
[[nodiscard]] XaaeFmtStk xaire_push_sep_items(XaaeAnyList items, XaaeFmtStk stk);
[[nodiscard]] AlVal xaire_href_hdr_kind(AlVal addr, XaaeMemMap mem);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_len_lin(AlVal v, AlVal fact, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_shape(AlVal dv, std::string nm, std::string ctx);

/// Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards.
// local
[[nodiscard]] AlVal xaire_expand_ok_star_(auto bnds, auto body, auto ogs, auto idx) {
  if (al_is_null(bnds)) {
    if (al_is_null(al_tail(body))) {
      return al_head(body);
    } else {
      return al_cons(al_sym("progn"), body);
    }
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_head(b);
    const auto expr = al_head(al_tail(b));
    const auto ok_sym = al_sym(al_cat(al_str(ogs), "_", al_str(idx)));
    const auto rest = xaire_expand_ok_star_(al_tail(bnds), body, ogs, (idx + int64_t{1}));
    if (al_is_pair(lhs)) {
      return al_quasiquote(sexp(
        al_sym("bind"),
        al_unquote(al_cons(ok_sym, lhs)),
        al_unquote(expr),
        sexp(
          al_sym("if"),
          sexp(al_sym("null"), al_unquote(ok_sym)),
          sexp(al_sym("values"), nullptr, al_unquote(al_head(lhs))),
          al_unquote(rest)
        )
      ));
    } else {
      return al_quasiquote(sexp(
        al_sym("bind"),
        sexp(al_unquote(ok_sym), al_unquote(lhs)),
        al_unquote(expr),
        sexp(
          al_sym("if"),
          sexp(al_sym("null"), al_unquote(ok_sym)),
          sexp(al_sym("values"), nullptr, al_unquote(lhs)),
          al_unquote(rest)
        )
      ));
    }
  }
}

/// Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`.
// macro
[[nodiscard]] AlVal xaire_ok_star_(auto bindings, const std::vector<AlVal>& body) {
  return xaire_expand_ok_star_(bindings, body, al_quasiquote(al_sym("ok#")), int64_t{0});
}

/// Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`.
// macro
[[nodiscard]] AlVal xaire_trap(auto kind, auto msg) {
  return al_quasiquote(sexp(
    al_sym("values"),
    nullptr,
    sexp(
      al_sym("list"),
      sexp(al_sym("quote"), al_sym("trap")),
      al_unquote(kind),
      al_unquote(msg)
    )
  ));
}

/// Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch.
// macro
[[nodiscard]] AlVal xaire_req_arity(auto n, auto rname, auto vals, const std::vector<AlVal>& body) {
  const auto suffix = al_if((n == int64_t{1}), [&]() { return " expects 1 arg"; }, [&]() { return al_cat(" expects ", al_cat(al_str(n), " args")); });
  const auto msg = al_if(al_is_str(rname), [&]() { return al_cat(rname, suffix); }, [&]() { return al_quasiquote(sexp(al_sym("cat"), al_unquote(rname), al_unquote(suffix))); });
  const auto then_expr = al_if(al_list_empty(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); });
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(al_sym("="), sexp(al_sym("xaire-list-len"), al_unquote(vals)), al_unquote(n)),
    al_unquote(then_expr),
    sexp(
      al_sym("values"),
      nullptr,
      sexp(al_sym("list"), sexp(al_sym("quote"), al_sym("trap")), "arity", al_unquote(msg))
    )
  ));
}

/// Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage.
// macro
[[nodiscard]] AlVal xaire_req_min_arity(auto n, auto op, auto args, const std::vector<AlVal>& body) {
  const auto suffix = al_if((n == int64_t{1}), [&]() { return " expects 1 arg"; }, [&]() { return al_cat(" expects ", al_cat(al_str(n), " args")); });
  const auto msg = al_if(al_is_str(op), [&]() { return al_cat(op, suffix); }, [&]() { return al_quasiquote(sexp(al_sym("cat"), al_unquote(op), al_unquote(suffix))); });
  const auto then_expr = al_if(al_list_empty(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); });
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(al_sym("<"), sexp(al_sym("xaire-list-len"), al_unquote(args)), al_unquote(n)),
    sexp(
      al_sym("values"),
      nullptr,
      sexp(al_sym("list"), sexp(al_sym("quote"), al_sym("trap")), "arity", al_unquote(msg))
    ),
    al_unquote(then_expr)
  ));
}

/// Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums.
[[nodiscard]] AlVal xaire_fx_half() {
  return int64_t{1152921504606846976LL};
}

/// Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic.
[[nodiscard]] AlVal xaire_fx_mod() {
  return int64_t{2305843009213693952LL};
}

/// Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel.
[[nodiscard]] AlVal xaire_i64_min() {
  return int64_t{-9223372036854775807LL-1};
}

/// Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks.
[[nodiscard]] AlVal xaire_i64_max() {
  return int64_t{9223372036854775807LL};
}

/// Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits.
[[nodiscard]] AlVal xaire_i64_half() {
  return al_big_int("9223372036854775808");
}

/// Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling.
[[nodiscard]] AlVal xaire_u64_mod() {
  return al_big_int("18446744073709551616");
}

/// Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves.
[[nodiscard]] AlVal xaire_u32_mod() {
  return int64_t{4294967296LL};
}

/// Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range.
[[nodiscard]] bool xaire_fixnum_p(AlVal v) {
  return (al_is_int(v) &&
    (v >= int64_t{-1152921504606846976LL}) &&
    (v <= int64_t{1152921504606846975LL}));
}

/// Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops.
[[nodiscard]] AlVal xaire_fx_wrap(auto n) {
  const auto r = al_mod(n, xaire_fx_mod());
  if (r >= xaire_fx_half()) {
    return (r - xaire_fx_mod());
  } else {
    return r;
  }
}

/// Host fixnums fit in signed i64. Keep the original modulo path for boxed integers.
[[nodiscard]] AlVal xaire_i64_wrap(auto n) {
  if (xaire_fixnum_p(n)) {
    return n;
  } else {
    const auto r = al_mod(n, xaire_u64_mod());
    if (r >= xaire_i64_half()) {
      return (r - xaire_u64_mod());
    } else {
      return r;
    }
  }
}

/// Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps.
[[nodiscard]] AlVal xaire_pow2_loop(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else if (k >= int64_t{16}) {
    return xaire_pow2_loop((k - int64_t{16}), (acc * int64_t{65536}));
  } else if (k >= int64_t{4}) {
    return xaire_pow2_loop((k - int64_t{4}), (acc * int64_t{16}));
  } else {
    return xaire_pow2_loop((k - int64_t{1}), (acc * int64_t{2}));
  }
}

/// Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts.
[[nodiscard]] AlVal xaire_pow2(auto k) {
  if (k <= int64_t{0}) {
    return int64_t{1};
  } else {
    return xaire_pow2_loop(k, int64_t{1});
  }
}

/// Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension.
[[nodiscard]] int64_t xaire_type_bits(AlVal ty) {
  if (al_equal(ty, "i8")) {
    return int64_t{8};
  } else if (al_equal(ty, "i16")) {
    return int64_t{16};
  } else if (al_equal(ty, "i32")) {
    return int64_t{32};
  } else if (al_equal(ty, "i64")) {
    return int64_t{64};
  } else if (al_equal(ty, "f32")) {
    return int64_t{32};
  } else if (al_equal(ty, "f64")) {
    return int64_t{64};
  } else if (al_equal(ty, "ptr")) {
    return int64_t{64};
  } else if (al_equal(ty, "val")) {
    return int64_t{64};
  } else if (al_equal(ty, "b1")) {
    return int64_t{1};
  } else {
    return int64_t{64};
  }
}

/// Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations.
[[nodiscard]] int64_t xaire_type_bytes(AlVal ty) {
  if (al_is_str(ty)) {
    if (al_equal(ty, "i8")) {
      return int64_t{1};
    } else if (al_equal(ty, "i16")) {
      return int64_t{2};
    } else if (al_equal(ty, "i32")) {
      return int64_t{4};
    } else if (al_equal(ty, "f32")) {
      return int64_t{4};
    } else if (al_equal(ty, "b1")) {
      return int64_t{1};
    } else if (al_equal(ty, "i64") || al_equal(ty, "f64") || al_equal(ty, "ptr") || al_equal(ty, "val")) {
      return int64_t{8};
    } else {
      return int64_t{8};
    }
  } else if (al_is_pair(ty) && al_equal(al_head(ty), al_sym("vec"))) {
    return (xaire_type_bytes(al_nth(int64_t{1}, ty)) * al_nth(int64_t{2}, ty));
  } else {
    return int64_t{8};
  }
}

/// Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width.
[[nodiscard]] AlVal xaire_int_wrap(auto n, auto w) {
  if (w == int64_t{64}) {
    return xaire_i64_wrap(n);
  } else {
    const auto m = xaire_pow2(w);
    const auto h = xaire_pow2((w - int64_t{1}));
    const auto r = al_mod(n, m);
    if (r >= h) {
      return (r - m);
    } else {
      return r;
    }
  }
}

/// Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations.
[[nodiscard]] AlVal xaire_uwrap(auto n, auto w) {
  if (w == int64_t{64}) {
    return al_mod(n, xaire_u64_mod());
  } else {
    return al_mod(n, xaire_pow2(w));
  }
}

/// Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums.
[[nodiscard]] AlVal xaire_u64_binop(auto a, auto b, auto kind) {
  const auto ua = xaire_uwrap(a, int64_t{64});
  const auto ub = xaire_uwrap(b, int64_t{64});
  const auto m = xaire_u32_mod();
  const auto alo = al_mod(ua, m);
  const auto ahi = al_div(ua, m);
  const auto blo = al_mod(ub, m);
  const auto bhi = al_div(ub, m);
  const auto rlo = [&]() -> AlVal {
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return (alo & blo);
        }
        case int64_t{1}:
        {
          return (alo | blo);
        }
        default: break;
      }
    }
    return (alo ^ blo);
  }();
  const auto rhi = [&]() -> AlVal {
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return (ahi & bhi);
        }
        case int64_t{1}:
        {
          return (ahi | bhi);
        }
        default: break;
      }
    }
    return (ahi ^ bhi);
  }();
  return ((rhi * m) + rlo);
}

/// Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words.
[[nodiscard]] AlVal xaire_u64_and(auto a, auto b) {
  return xaire_u64_binop(a, b, int64_t{0});
}

/// Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words.
[[nodiscard]] AlVal xaire_u64_or(auto a, auto b) {
  return xaire_u64_binop(a, b, int64_t{1});
}

/// Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words.
[[nodiscard]] AlVal xaire_u64_xor(auto a, auto b) {
  return xaire_u64_binop(a, b, int64_t{2});
}

/// Computes width-masked bitwise complement by subtracting from 2^w - 1.
[[nodiscard]] AlVal xaire_u64_not(auto a, auto w) {
  const auto u = xaire_uwrap(a, w);
  const auto m = al_if((w == int64_t{64}), [&]() { return xaire_u64_mod(); }, [&]() { return xaire_pow2(w); });
  return ((m - int64_t{1}) - u);
}

/// Tail-recursive bit-counting loop over an unsigned integer for l.popcnt.
[[nodiscard]] AlVal xaire_popcnt_loop(auto u, auto acc) {
  if (u <= int64_t{0}) {
    return acc;
  } else {
    return xaire_popcnt_loop(al_div(u, int64_t{2}), (acc + al_mod(u, int64_t{2})));
  }
}

/// Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction.
[[nodiscard]] AlVal xaire_popcnt(auto a, auto w) {
  return xaire_popcnt_loop(xaire_uwrap(a, w), int64_t{0});
}

/// Tail-recursive bit-length counter used by l.clz and dyadic float normalization.
[[nodiscard]] AlVal xaire_bitlen_loop(auto u, auto acc) {
  if (u <= int64_t{0}) {
    return acc;
  } else {
    return xaire_bitlen_loop(al_div(u, int64_t{2}), (acc + int64_t{1}));
  }
}

/// Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz.
[[nodiscard]] AlVal xaire_clz64(auto a) {
  const auto u = xaire_uwrap(a, int64_t{64});
  if (u == int64_t{0}) {
    return int64_t{64};
  } else {
    return (int64_t{64} - xaire_bitlen_loop(u, int64_t{0}));
  }
}

/// Tail-recursive trailing-zero counter that halts at the lowest set bit.
[[nodiscard]] AlVal xaire_ctz_loop(auto u, auto acc) {
  if ((u <= int64_t{0}) || (al_mod(u, int64_t{2}) == int64_t{1})) {
    return acc;
  } else {
    return xaire_ctz_loop(al_div(u, int64_t{2}), (acc + int64_t{1}));
  }
}

/// Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz.
[[nodiscard]] AlVal xaire_ctz64(auto a) {
  const auto u = xaire_uwrap(a, int64_t{64});
  if (u == int64_t{0}) {
    return int64_t{64};
  } else {
    return xaire_ctz_loop(u, int64_t{0});
  }
}

/// Tail-recursive byte-reversal loop shifting one octet per step for l.bswap.
[[nodiscard]] AlVal xaire_bswap_loop(auto u, auto nbytes, auto acc) {
  if (nbytes <= int64_t{0}) {
    return acc;
  } else {
    return xaire_bswap_loop(
      al_div(u, int64_t{256}),
      (nbytes - int64_t{1}),
      ((acc * int64_t{256}) + al_mod(u, int64_t{256}))
    );
  }
}

/// Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap.
[[nodiscard]] AlVal xaire_bswap(auto a, auto w) {
  const auto nb = al_div(w, int64_t{8});
  return xaire_int_wrap(xaire_bswap_loop(xaire_uwrap(a, w), nb, int64_t{0}), w);
}

/// Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32.
[[nodiscard]] AlVal xaire_rotr32(auto a, auto k, auto w) {
  const auto u = xaire_uwrap(a, int64_t{32});
  const auto r = al_mod(k, int64_t{32});
  const auto res = [&]() -> AlVal {
    if (r == int64_t{0}) {
      return u;
    } else {
      const auto p = xaire_pow2(r);
      const auto p2 = xaire_pow2((int64_t{32} - r));
      const auto lo = al_mod(u, p);
      const auto hi = al_div(u, p);
      return ((lo * p2) + hi);
    }
  }();
  if (w == int64_t{32}) {
    return xaire_int_wrap(res, int64_t{32});
  } else {
    return res;
  }
}

/// Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics.
[[nodiscard]] AlVal xaire_trunc_div(auto a, auto b) {
  const auto neg = (!(al_equal((a < int64_t{0}), (b < int64_t{0}))));
  const auto aa = al_if((a < int64_t{0}), [&]() { return (int64_t{0} - a); }, [&]() { return a; });
  const auto bb = al_if((b < int64_t{0}), [&]() { return (int64_t{0} - b); }, [&]() { return b; });
  const auto q = al_div(aa, bb);
  if (al_truthy(neg)) {
    return (int64_t{0} - q);
  } else {
    return q;
  }
}

/// Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem.
[[nodiscard]] AlVal xaire_trunc_rem(auto a, auto b) {
  return (a - (xaire_trunc_div(a, b) * b));
}

/// Tail-recursive counter for computing proper-list length without host stack growth.
template <typename A = AlVal>
[[nodiscard]] int64_t xaire_list_len_loop(std::vector<A> xs, int64_t n) {
  if (al_list_empty(xs)) {
    return n;
  } else {
    return xaire_list_len_loop(al_tail(xs), al_fx_add(n, int64_t{1}));
  }
}

/// Computes the length of a proper list in O(n) tail-recursively.
template <typename A = AlVal>
[[nodiscard]] int64_t xaire_list_len(std::vector<A> xs) {
  return xaire_list_len_loop(xs, int64_t{0});
}

/// Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs).
[[nodiscard]] bool xaire_proper_list_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xaire_proper_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Tail-recursively reverses a prefix list onto a tail list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xaire_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Tail-recursive list concatenation built on reverse and xaire-rev-append.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_append(std::vector<A> xs, std::vector<A> ys) {
  return xaire_rev_append(al_reverse(xs), ys);
}

/// Tail-recursive loop rebuilding a list with one indexed element replaced.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_list_set_loop(std::vector<A> xs, int64_t idx, A v, int64_t i, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xaire_list_set_loop(
      al_tail(xs),
      idx,
      v,
      (i + int64_t{1}),
      al_cons(al_if((i == idx), [&]() { return v; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// Functional indexed update for struct field lists without mutating host state.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_list_set(std::vector<A> xs, int64_t idx, A v) {
  return xaire_list_set_loop(xs, idx, v, int64_t{0}, {});
}

/// Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate.
// effects: !e
template <typename A = AlVal>
[[nodiscard]] bool xaire_list_every(std::type_identity_t<std::function<bool(A)>> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xaire_list_every(pred, al_tail(xs));
  } else {
    return false;
  }
}

/// Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order.
// effects: !e
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xaire_list_map_loop(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xaire_list_map_loop(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Tail-recursive loop interspersing single spaces between string fragments.
[[nodiscard]] std::string xaire_join_sp_loop(XaaeStrList xs, XaaeStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto nxt = al_tail(xs);
    if (al_list_empty(nxt)) {
      return al_bytes_concat(al_reverse(al_cons(al_head(xs), acc)));
    } else {
      return xaire_join_sp_loop(nxt, al_cons(" ", al_cons(al_head(xs), acc)));
    }
  }
}

/// Joins a list of formatted strings with spaces for multi-value and trap output.
[[nodiscard]] std::string xaire_join_sp(XaaeStrList xs) {
  if (al_list_empty(xs)) {
    return "";
  } else {
    return xaire_join_sp_loop(xs, {});
  }
}

/// Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters.
[[nodiscard]] int64_t xaire_hex_val(int64_t cc) {
  if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
    return al_fx_sub(cc, int64_t{48});
  } else if ((cc >= int64_t{97}) && (cc <= int64_t{102})) {
    return al_fx_sub(cc, int64_t{87});
  } else if ((cc >= int64_t{65}) && (cc <= int64_t{70})) {
    return al_fx_sub(cc, int64_t{55});
  } else {
    return int64_t{-1};
  }
}

/// Tail-recursive hex accumulator returning nil if any character is non-hexadecimal.
[[nodiscard]] AlVal xaire_parse_hex_loop(std::string s, int64_t i, int64_t n, AlVal acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto d = xaire_hex_val(al_at(s, i));
    if (d < int64_t{0}) {
      return nullptr;
    } else {
      return xaire_parse_hex_loop(s, al_fx_add(i, int64_t{1}), n, ((acc * int64_t{16}) + d));
    }
  }
}

/// Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals.
[[nodiscard]] AlVal xaire_parse_hex(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else {
    return xaire_parse_hex_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Checks that every character in a string slice is an ASCII decimal digit.
[[nodiscard]] bool xaire_all_digits_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto cc = al_at(s, i);
    if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
      return xaire_all_digits_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text.
[[nodiscard]] AlVal xaire_parse_int_str(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if ((n > int64_t{1}) && (al_at_c<0>(s) == int64_t{45}) && xaire_all_digits_p(s, int64_t{1}, n)) {
    return al_int(s);
  } else if (xaire_all_digits_p(s, int64_t{0}, n)) {
    return al_int(s);
  } else {
    return nullptr;
  }
}

/// Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string.
[[nodiscard]] std::string xaire_hex_digit_ch(int64_t d) {
  if (d < int64_t{10}) {
    return al_bytes_byte(al_fx_add(int64_t{48}, d));
  } else {
    return al_bytes_byte(al_fx_add(int64_t{87}, d));
  }
}

/// Tail-recursive unsigned integer to lowercase hex digit accumulator.
[[nodiscard]] std::string xaire_to_hex_loop(AlVal u, XaaeStrList acc) {
  if (u == int64_t{0}) {
    if (al_list_empty(acc)) {
      return "0";
    } else {
      return al_bytes_concat(acc);
    }
  } else {
    return xaire_to_hex_loop(
      al_div(u, int64_t{16}),
      al_cons(xaire_hex_digit_ch(al_mod(u, int64_t{16})), acc)
    );
  }
}

/// Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing.
[[nodiscard]] std::string xaire_to_hex(AlVal u) {
  return xaire_to_hex_loop(xaire_uwrap(u, int64_t{64}), {});
}

/// Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings).
[[nodiscard]] std::optional<std::string> xaire_ident_str(AlVal x) {
  if (al_is_sym(x)) {
    const auto s = al_str(x);
    if (al_len(s) > int64_t{0}) {
      return s;
    } else {
      return std::nullopt;
    }
  } else if (al_is_str(x)) {
    if (al_len(x) > int64_t{0}) {
      return al_string_downcase(x);
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t.
[[nodiscard]] std::optional<std::string> xaire_val_ident_str(AlVal x) {
  const auto s = xaire_ident_str(x);
  if (al_is_null(s) || al_equal(s, "t")) {
    return std::nullopt;
  } else {
    return al_narrow<std::optional<std::string>>(s);
  }
}

/// Converts a host list to a host vector, handling the empty-list case cleanly.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_list_to_vec(std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return std::vector<A>{};
  } else {
    return al_vec_from_list(xs);
  }
}

/// Tail-recursive reverse-index traversal converting a host vector into a list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_vec_to_list_loop(std::vector<A> v, int64_t i, std::vector<A> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xaire_vec_to_list_loop(v, al_fx_sub(i, int64_t{1}), al_cons(al_vec_ref(v, i), acc));
  }
}

/// Materializes a host vector's elements as a list for uniform traversal and formatting.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_vec_to_list(std::vector<A> v) {
  return xaire_vec_to_list_loop(v, al_fx_sub(al_len(v), int64_t{1}), {});
}

/// Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling.
[[nodiscard]] double xaire_f64_two64() {
  return (al_f64(int64_t{4294967296LL}) * al_f64(int64_t{4294967296LL}));
}

/// Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules.
[[nodiscard]] double xaire_f64_neg_zero() {
  return (al_f64(int64_t{0}) * al_f64(int64_t{-1}));
}

/// Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0.
[[nodiscard]] double xaire_f64_nan() {
  return (al_f64(int64_t{0}) / al_f64(int64_t{0}));
}

/// Constructs IEEE-754 positive infinity (+inf).
[[nodiscard]] double xaire_f64_inf() {
  return al_f64("inf");
}

/// Constructs IEEE-754 negative infinity (-inf).
[[nodiscard]] double xaire_f64_ninf() {
  return al_f64("-inf");
}

/// Tests IEEE-754 NaN via reflexivity failure (x != x).
[[nodiscard]] bool xaire_f64_nan_p(double x) {
  return (!(x == x));
}

/// Distinguishes -0.0 from +0.0 using the sign of 1.0 / x.
[[nodiscard]] bool xaire_f64_neg_zero_p(double x) {
  return ((x == al_f64(int64_t{0})) && ((al_f64(int64_t{1}) / x) < al_f64(int64_t{0})));
}

/// Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm.
[[nodiscard]] double xaire_f64_ldexp(double x, int64_t k) {
  if (k == int64_t{0}) {
    return x;
  } else if (k >= int64_t{64}) {
    return xaire_f64_ldexp((x * xaire_f64_two64()), (k - int64_t{64}));
  } else if (k >= int64_t{1}) {
    return xaire_f64_ldexp((x * al_f64(int64_t{2})), (k - int64_t{1}));
  } else if (k <= int64_t{-64}) {
    return xaire_f64_ldexp((x / xaire_f64_two64()), (k + int64_t{64}));
  } else {
    return xaire_f64_ldexp((x / al_f64(int64_t{2})), (k + int64_t{1}));
  }
}

/// Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
/// payloads included, as AIR-L `l.bitcast` does on hardware.
[[nodiscard]] double xaire_bits_to_f64(AlVal u64) {
  return bits_to_f64(xaire_uwrap(u64, int64_t{64}));
}

/// Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
/// callers do on it (each extracts fixnum-sized fields from the 64-bit word).
// local
[[nodiscard]] AlVal xaire_untyped(auto v) {
  return v;
}

/// Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included).
[[nodiscard]] AlVal xaire_f64_to_bits(double x) {
  return xaire_untyped(f64_to_bits(x));
}

/// Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation.
[[nodiscard]] double xaire_bits32_to_f64(AlVal u32) {
  const auto u = xaire_uwrap(u32, int64_t{32});
  const auto p31 = int64_t{2147483648LL};
  const auto p23 = int64_t{8388608};
  const auto sign = al_div(u, p31);
  const auto rem1 = al_mod(u, p31);
  const auto exp_ = al_div(rem1, p23);
  const auto frac = al_mod(rem1, p23);
  const auto mag = [&]() -> AlVal {
    if (exp_ == int64_t{255}) {
      return xaire_f64_inf();
    } else if (exp_ == int64_t{0}) {
      if (frac == int64_t{0}) {
        return al_f64(int64_t{0});
      } else {
        return xaire_f64_ldexp(al_f64(frac), int64_t{-149});
      }
    } else {
      return xaire_f64_ldexp(al_f64((p23 + frac)), (exp_ - int64_t{150}));
    }
  }();
  if (exp_ == int64_t{255}) {
    return xaire_bits_to_f64(((sign * al_big_int("9223372036854775808")) + int64_t{9218868437227405312LL} + (frac * int64_t{536870912})));
  } else if (sign == int64_t{1}) {
    return (mag * al_f64(int64_t{-1}));
  } else {
    return mag;
  }
}

/// Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges.
[[nodiscard]] int64_t xaire_f64_to_bits32(double x) {
  if (xaire_f64_nan_p(x)) {
    const auto u = xaire_f64_to_bits(x);
    const auto sign = al_div(u, al_big_int("9223372036854775808"));
    const auto payload = al_div(al_mod(u, int64_t{4503599627370496LL}), int64_t{536870912});
    return ((sign * int64_t{2147483648LL}) + int64_t{2139095040} + al_if((payload == int64_t{0}), [&]() { return int64_t{4194304}; }, [&]() { return payload; }));
  } else if (x == xaire_f64_inf()) {
    return int64_t{2139095040};
  } else if (x == xaire_f64_ninf()) {
    return int64_t{4286578688LL};
  } else if (x == al_f64(int64_t{0})) {
    if (xaire_f64_neg_zero_p(x)) {
      return int64_t{2147483648LL};
    } else {
      return int64_t{0};
    }
  } else {
    const auto u64 = xaire_f64_to_bits(x);
    const auto p52 = int64_t{4503599627370496LL};
    const auto sign = al_div(u64, xaire_i64_half());
    const auto rem1 = al_mod(u64, xaire_i64_half());
    const auto exp64 = al_div(rem1, p52);
    const auto frac64 = al_mod(rem1, p52);
    const auto mant53 = (p52 + frac64);
    const auto e64 = (exp64 - int64_t{1075});
    const auto sb32 = (sign * int64_t{2147483648LL});
    if (e64 <= int64_t{-203}) {
      return sb32;
    } else {
      const auto shift = (int64_t{-126} - (e64 + int64_t{52}));
      const auto total_r = al_if((shift > int64_t{0}), [&]() { return (int64_t{29} + shift); }, [&]() { return int64_t{29}; });
      const auto den = xaire_pow2(total_r);
      const auto q = al_div(mant53, den);
      const auto rem = al_mod(mant53, den);
      const auto half = al_div(den, int64_t{2});
      const auto up = ((rem > half) || ((rem == half) && (al_mod(q, int64_t{2}) == int64_t{1})));
      const auto q1 = al_if(al_truthy(up), [&]() { return (q + int64_t{1}); }, [&]() { return q; });
      if (shift > int64_t{0}) {
        if (q1 >= int64_t{8388608}) {
          return (sb32 + int64_t{8388608});
        } else {
          return (sb32 + q1);
        }
      } else {
        const auto exp32 = ((exp64 - int64_t{896}) + ((q1 >= int64_t{16777216}) ? int64_t{1} : int64_t{0}));
        const auto q2 = al_if((q1 >= int64_t{16777216}), [&]() { return al_div(q1, int64_t{2}); }, [&]() { return q1; });
        if (exp32 >= int64_t{255}) {
          return (sb32 + int64_t{2139095040});
        } else {
          return (sb32 + ((exp32 * int64_t{8388608}) + (q2 - int64_t{8388608})));
        }
      }
    }
  }
}

/// Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32.
// local
[[nodiscard]] int64_t xaire_f16_subnormal(int64_t frac, int64_t exp_) {
  if (frac < int64_t{1024}) {
    return xaire_f16_subnormal(al_shl(frac, int64_t{1}), al_fx_sub(exp_, int64_t{1}));
  } else {
    return (al_shl(exp_, int64_t{23}) | al_shl((frac & int64_t{1023}), int64_t{13}));
  }
}

/// Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit.
[[nodiscard]] int64_t xaire_f16_widen_bits(int64_t bits) {
  const auto sign = al_shl((bits & int64_t{32768}), int64_t{16});
  const auto exp_ = (al_shr(bits, int64_t{10}) & int64_t{31});
  const auto frac = (bits & int64_t{1023});
  const auto mant = al_shl(frac, int64_t{13});
  return (sign | [&]() -> AlVal {
    if (exp_ == int64_t{0}) {
      if (frac == int64_t{0}) {
        return int64_t{0};
      } else {
        return xaire_f16_subnormal(frac, int64_t{113});
      }
    } else if (exp_ == int64_t{31}) {
      return (int64_t{2139095040} | al_if((frac == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (mant | int64_t{4194304}); }));
    } else {
      return (al_shl(al_fx_add(exp_, int64_t{112}), int64_t{23}) | mant);
    }
  }());
}

/// Drop low significand bits without using the host floating-point rounding mode.
// local
[[nodiscard]] int64_t xaire_f16_rne(int64_t mant, int64_t shift) {
  const auto q = al_shr(mant, shift);
  const auto den = al_shl(int64_t{1}, shift);
  const auto r = (mant & al_fx_sub(den, int64_t{1}));
  const auto half = al_shr(den, int64_t{1});
  if ((r > half) || ((r == half) && ((q & int64_t{1}) == int64_t{1}))) {
    return al_fx_add(q, int64_t{1});
  } else {
    return q;
  }
}

/// Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN.
[[nodiscard]] int64_t xaire_f16_narrow_bits(int64_t bits) {
  const auto sign = (al_shr(bits, int64_t{16}) & int64_t{32768});
  const auto exp_ = (al_shr(bits, int64_t{23}) & int64_t{255});
  const auto frac = (bits & int64_t{8388607});
  if ((exp_ == int64_t{255}) && (!(frac == int64_t{0}))) {
    return int64_t{32256};
  } else {
    return (sign | [&]() -> AlVal {
      if (exp_ >= int64_t{143}) {
        return int64_t{31744};
      } else if (exp_ >= int64_t{113}) {
        return al_fx_add(al_shl(al_fx_sub(exp_, int64_t{112}), int64_t{10}), xaire_f16_rne(frac, int64_t{13}));
      } else if (exp_ >= int64_t{102}) {
        return xaire_f16_rne((frac | int64_t{8388608}), al_fx_sub(int64_t{126}, exp_));
      } else {
        return int64_t{0};
      }
    }());
  }
}

/// Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip.
[[nodiscard]] double xaire_round_f32(double x) {
  return xaire_bits32_to_f64(xaire_f64_to_bits32(x));
}

/// Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63.
[[nodiscard]] AlVal xaire_cvt_f64_to_i64(double x) {
  const auto u = xaire_f64_to_bits(x);
  const auto p52 = int64_t{4503599627370496LL};
  const auto sign = al_div(u, xaire_i64_half());
  const auto rem1 = al_mod(u, xaire_i64_half());
  const auto exp_ = al_div(rem1, p52);
  const auto frac = al_mod(rem1, p52);
  if (exp_ == int64_t{2047}) {
    return xaire_i64_min();
  } else if (exp_ < int64_t{1023}) {
    return int64_t{0};
  } else {
    const auto ub = (exp_ - int64_t{1023});
    if (ub >= int64_t{63}) {
      return xaire_i64_min();
    } else {
      const auto m = (p52 + frac);
      const auto mag = al_if((ub >= int64_t{52}), [&]() { return (m * xaire_pow2((ub - int64_t{52}))); }, [&]() { return al_div(m, xaire_pow2((int64_t{52} - ub))); });
      if (sign == int64_t{1}) {
        return (int64_t{0} - mag);
      } else {
        return mag;
      }
    }
  }
}

/// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even.
[[nodiscard]] double xaire_round_dyadic_f64(AlVal mag, int64_t exp_, int64_t sign) {
  if (mag == int64_t{0}) {
    if (sign == int64_t{1}) {
      return xaire_f64_neg_zero();
    } else {
      return al_f64(int64_t{0});
    }
  } else {
    const auto bl = xaire_bitlen_loop(mag, int64_t{0});
    const auto sh = (bl - int64_t{53});
    const auto e_top = (exp_ + (bl - int64_t{1}));
    if (e_top > int64_t{1023}) {
      if (sign == int64_t{1}) {
        return xaire_f64_ninf();
      } else {
        return xaire_f64_inf();
      }
    } else if (e_top < int64_t{-1075}) {
      if (sign == int64_t{1}) {
        return xaire_f64_neg_zero();
      } else {
        return al_f64(int64_t{0});
      }
    } else {
      const auto sh1 = al_if((e_top < int64_t{-1022}), [&]() { return (int64_t{-1074} - exp_); }, [&]() { return sh; });
      const auto mant = [&]() -> AlVal {
        if (sh1 <= int64_t{0}) {
          return (mag * xaire_pow2((int64_t{0} - sh1)));
        } else {
          const auto d = xaire_pow2(sh1);
          const auto q = al_div(mag, d);
          const auto rem = al_mod(mag, d);
          const auto half = al_div(d, int64_t{2});
          const auto up = ((rem > half) || ((rem == half) && (al_mod(q, int64_t{2}) == int64_t{1})));
          if (al_truthy(up)) {
            return (q + int64_t{1});
          } else {
            return q;
          }
        }
      }();
      const auto exp1 = (exp_ + sh1);
      const auto p52 = int64_t{4503599627370496LL};
      const auto p53 = int64_t{9007199254740992LL};
      const auto norm_mant = al_if((mant >= p53), [&]() { return al_div(mant, int64_t{2}); }, [&]() { return mant; });
      const auto norm_exp = al_if((mant >= p53), [&]() { return (exp1 + int64_t{1}); }, [&]() { return exp1; });
      const auto top_e = (norm_exp + int64_t{52});
      if (top_e > int64_t{1023}) {
        if (sign == int64_t{1}) {
          return xaire_f64_ninf();
        } else {
          return xaire_f64_inf();
        }
      } else if (norm_mant < p52) {
        return xaire_bits_to_f64(((sign * xaire_i64_half()) + norm_mant));
      } else {
        const auto biased = (top_e + int64_t{1023});
        return xaire_bits_to_f64(((sign * xaire_i64_half()) + ((biased * p52) + (norm_mant - p52))));
      }
    }
  }
}

/// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding.
[[nodiscard]] double xaire_round_dyadic_f32(AlVal mag, int64_t exp_, int64_t sign) {
  if (mag == int64_t{0}) {
    if (sign == int64_t{1}) {
      return xaire_f64_neg_zero();
    } else {
      return al_f64(int64_t{0});
    }
  } else {
    const auto bl = xaire_bitlen_loop(mag, int64_t{0});
    const auto sh = (bl - int64_t{24});
    const auto e_top = (exp_ + (bl - int64_t{1}));
    if (e_top > int64_t{127}) {
      if (sign == int64_t{1}) {
        return xaire_f64_ninf();
      } else {
        return xaire_f64_inf();
      }
    } else if (e_top < int64_t{-150}) {
      if (sign == int64_t{1}) {
        return xaire_f64_neg_zero();
      } else {
        return al_f64(int64_t{0});
      }
    } else {
      const auto sh1 = al_if((e_top < int64_t{-126}), [&]() { return (int64_t{-149} - exp_); }, [&]() { return sh; });
      const auto mant = [&]() -> AlVal {
        if (sh1 <= int64_t{0}) {
          return (mag * xaire_pow2((int64_t{0} - sh1)));
        } else {
          const auto d = xaire_pow2(sh1);
          const auto q = al_div(mag, d);
          const auto rem = al_mod(mag, d);
          const auto half = al_div(d, int64_t{2});
          const auto up = ((rem > half) || ((rem == half) && (al_mod(q, int64_t{2}) == int64_t{1})));
          if (al_truthy(up)) {
            return (q + int64_t{1});
          } else {
            return q;
          }
        }
      }();
      const auto exp1 = (exp_ + sh1);
      const auto p23 = int64_t{8388608};
      const auto p24 = int64_t{16777216};
      const auto norm_mant = al_if((mant >= p24), [&]() { return al_div(mant, int64_t{2}); }, [&]() { return mant; });
      const auto norm_exp = al_if((mant >= p24), [&]() { return (exp1 + int64_t{1}); }, [&]() { return exp1; });
      const auto top_e = (norm_exp + int64_t{23});
      if (top_e > int64_t{127}) {
        if (sign == int64_t{1}) {
          return xaire_f64_ninf();
        } else {
          return xaire_f64_inf();
        }
      } else if (norm_mant < p23) {
        return xaire_bits32_to_f64(((sign * int64_t{2147483648LL}) + norm_mant));
      } else {
        const auto biased = (top_e + int64_t{127});
        return xaire_bits32_to_f64(((sign * int64_t{2147483648LL}) + ((biased * p23) + (norm_mant - p23))));
      }
    }
  }
}

/// Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA.
[[nodiscard]] XaaeIntList xaire_f64_unpack_fin(double x) {
  const auto u = xaire_f64_to_bits(x);
  const auto p52 = int64_t{4503599627370496LL};
  const auto sign = al_div(u, xaire_i64_half());
  const auto rem1 = al_mod(u, xaire_i64_half());
  const auto exp_ = al_div(rem1, p52);
  const auto frac = al_mod(rem1, p52);
  if ((exp_ == int64_t{0}) && (frac == int64_t{0})) {
    return XaaeIntList{sign, int64_t{0}, int64_t{0}};
  } else if (exp_ == int64_t{0}) {
    return XaaeIntList{sign, frac, int64_t{-1074}};
  } else {
    return XaaeIntList{sign, (p52 + frac), (exp_ - int64_t{1075})};
  }
}

/// Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload.
// local
[[nodiscard]] double xaire_fma_nan() {
  return xaire_bits_to_f64(int64_t{9221120237041090560LL});
}

/// Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits.
[[nodiscard]] double xaire_fma_core(double a, double b, double c, bool is_f32) {
  if (xaire_f64_nan_p(a) || xaire_f64_nan_p(b) || xaire_f64_nan_p(c)) {
    return xaire_fma_nan();
  } else if ((a == xaire_f64_inf()) ||
    (a == xaire_f64_ninf()) ||
    (b == xaire_f64_inf()) ||
    (b == xaire_f64_ninf())) {
    if ((a == al_f64(int64_t{0})) || (b == al_f64(int64_t{0}))) {
      return xaire_fma_nan();
    } else {
      const auto p = (a * b);
      const auto pneg = (p < al_f64(int64_t{0}));
      if ((c == xaire_f64_inf()) && al_truthy(pneg)) {
        return xaire_fma_nan();
      } else if ((c == xaire_f64_ninf()) && (!al_truthy(pneg))) {
        return xaire_fma_nan();
      } else {
        return p;
      }
    }
  } else if ((c == xaire_f64_inf()) || (c == xaire_f64_ninf())) {
    return c;
  } else {
    const auto ua = xaire_f64_unpack_fin(a);
    const auto ub = xaire_f64_unpack_fin(b);
    const auto uc = xaire_f64_unpack_fin(c);
    const auto sa = al_nth(int64_t{0}, ua);
    const auto ma = al_nth(int64_t{1}, ua);
    const auto ea = al_nth(int64_t{2}, ua);
    const auto sb = al_nth(int64_t{0}, ub);
    const auto mb = al_nth(int64_t{1}, ub);
    const auto eb = al_nth(int64_t{2}, ub);
    const auto sc = al_nth(int64_t{0}, uc);
    const auto mc = al_nth(int64_t{1}, uc);
    const auto ec = al_nth(int64_t{2}, uc);
    const auto psign = ((sa == sb) ? int64_t{0} : int64_t{1});
    const auto pmag = (ma * mb);
    const auto pexp = (ea + eb);
    if ((pmag == int64_t{0}) && (mc == int64_t{0})) {
      if ((psign == int64_t{1}) && (sc == int64_t{1})) {
        return xaire_f64_neg_zero();
      } else {
        return al_f64(int64_t{0});
      }
    } else if (pmag == int64_t{0}) {
      if (is_f32) {
        return xaire_round_f32(c);
      } else {
        return c;
      }
    } else if (mc == int64_t{0}) {
      if (is_f32) {
        return xaire_round_dyadic_f32(pmag, pexp, psign);
      } else {
        return xaire_round_dyadic_f64(pmag, pexp, psign);
      }
    } else {
      const auto p_signed = al_if((psign == int64_t{1}), [&]() { return (int64_t{0} - pmag); }, [&]() { return pmag; });
      const auto c_signed = al_if((sc == int64_t{1}), [&]() { return (int64_t{0} - mc); }, [&]() { return mc; });
      const auto diff = (pexp - ec);
      if (diff > int64_t{120}) {
        const auto sh = (diff - int64_t{120});
        const auto d = xaire_pow2(sh);
        const auto c_hi = xaire_trunc_div(c_signed, d);
        const auto c_stk = [&]() -> AlVal {
          if (al_mod(c_signed, d) == int64_t{0}) {
            return int64_t{0};
          } else if (c_signed < int64_t{0}) {
            return int64_t{-1};
          } else {
            return int64_t{1};
          }
        }();
        const auto p_sc = (p_signed * xaire_pow2(int64_t{120}));
        const auto tot = (p_sc + (c_hi + c_stk));
        const auto tsign = ((tot < int64_t{0}) ? int64_t{1} : int64_t{0});
        const auto tmag = al_if((tot < int64_t{0}), [&]() { return (int64_t{0} - tot); }, [&]() { return tot; });
        if (tot == int64_t{0}) {
          return al_f64(int64_t{0});
        } else if (is_f32) {
          return xaire_round_dyadic_f32(tmag, (pexp - int64_t{120}), tsign);
        } else {
          return xaire_round_dyadic_f64(tmag, (pexp - int64_t{120}), tsign);
        }
      } else if (diff < int64_t{-120}) {
        const auto sh = (int64_t{-120} - diff);
        const auto d = xaire_pow2(sh);
        const auto p_hi = xaire_trunc_div(p_signed, d);
        const auto p_stk = [&]() -> AlVal {
          if (al_mod(p_signed, d) == int64_t{0}) {
            return int64_t{0};
          } else if (p_signed < int64_t{0}) {
            return int64_t{-1};
          } else {
            return int64_t{1};
          }
        }();
        const auto c_sc = (c_signed * xaire_pow2(int64_t{120}));
        const auto tot = (c_sc + (p_hi + p_stk));
        const auto tsign = ((tot < int64_t{0}) ? int64_t{1} : int64_t{0});
        const auto tmag = al_if((tot < int64_t{0}), [&]() { return (int64_t{0} - tot); }, [&]() { return tot; });
        if (tot == int64_t{0}) {
          return al_f64(int64_t{0});
        } else if (is_f32) {
          return xaire_round_dyadic_f32(tmag, (ec - int64_t{120}), tsign);
        } else {
          return xaire_round_dyadic_f64(tmag, (ec - int64_t{120}), tsign);
        }
      } else {
        const auto base_e = al_if((pexp < ec), [&]() { return pexp; }, [&]() { return ec; });
        const auto p_sc = (p_signed * xaire_pow2((pexp - base_e)));
        const auto c_sc = (c_signed * xaire_pow2((ec - base_e)));
        const auto tot = (p_sc + c_sc);
        if (tot == int64_t{0}) {
          return al_f64(int64_t{0});
        } else {
          const auto tsign = ((tot < int64_t{0}) ? int64_t{1} : int64_t{0});
          const auto tmag = al_if((tot < int64_t{0}), [&]() { return (int64_t{0} - tot); }, [&]() { return tot; });
          if (is_f32) {
            return xaire_round_dyadic_f32(tmag, base_e, tsign);
          } else {
            return xaire_round_dyadic_f64(tmag, base_e, tsign);
          }
        }
      }
    }
  }
}

/// Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma.
[[nodiscard]] double xaire_f64_fma(double a, double b, double c) {
  return xaire_fma_core(a, b, c, false);
}

/// Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding.
[[nodiscard]] double xaire_f32_fma(double a, double b, double c) {
  return xaire_fma_core(a, b, c, true);
}

/// Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs).
[[nodiscard]] double xaire_f64_neg_bits(double x) {
  const auto u = xaire_f64_to_bits(x);
  const auto h = xaire_i64_half();
  return xaire_bits_to_f64(al_if((u >= h), [&]() { return (u - h); }, [&]() { return (u + h); }));
}

/// Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp.
[[nodiscard]] bool xaire_fcmp(std::string pred, double a, double b) {
  const auto ord = ((a == a) && (b == b));
  if (al_equal(pred, "eq") || al_equal(pred, "oeq") || al_equal(pred, "==")) {
    return (al_truthy(ord) && (a == b));
  } else if (al_equal(pred, "ne") || al_equal(pred, "une") || al_equal(pred, "!=")) {
    return ((!al_truthy(ord)) || (!(a == b)));
  } else if (al_equal(pred, "one")) {
    return (al_truthy(ord) && (!(a == b)));
  } else if (al_equal(pred, "ueq")) {
    return ((!al_truthy(ord)) || (a == b));
  } else if (al_equal(pred, "lt") || al_equal(pred, "olt") || al_equal(pred, "<")) {
    return (al_truthy(ord) && (a < b));
  } else if (al_equal(pred, "le") || al_equal(pred, "ole") || al_equal(pred, "<=")) {
    return (al_truthy(ord) && ((a < b) || (a == b)));
  } else if (al_equal(pred, "gt") || al_equal(pred, "ogt") || al_equal(pred, ">")) {
    return (al_truthy(ord) && (a > b));
  } else if (al_equal(pred, "ge") || al_equal(pred, "oge") || al_equal(pred, ">=")) {
    return (al_truthy(ord) && ((a > b) || (a == b)));
  } else if (al_equal(pred, "ult")) {
    return ((!al_truthy(ord)) || (a < b));
  } else if (al_equal(pred, "ule")) {
    return ((!al_truthy(ord)) || (a < b) || (a == b));
  } else if (al_equal(pred, "ugt")) {
    return ((!al_truthy(ord)) || (a > b));
  } else if (al_equal(pred, "uge")) {
    return ((!al_truthy(ord)) || (a > b) || (a == b));
  } else if (al_equal(pred, "ord")) {
    return al_truthy(ord);
  } else if (al_equal(pred, "uno")) {
    return (!al_truthy(ord));
  } else {
    return (al_truthy(ord) && (a == b));
  }
}

/// Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value.
[[nodiscard]] AlVal xaire_mk_i64(auto n) {
  return al_list(al_sym("xaire-i64"), xaire_i64_wrap(n));
}

/// Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value.
[[nodiscard]] AlVal xaire_mk_int_typed(auto n, auto ty) {
  return al_list(al_sym("xaire-i64"), xaire_int_wrap(n, xaire_type_bits(ty)));
}

/// Wraps an unboxed host f64 as a tagged AIR-L raw float value.
[[nodiscard]] AlVal xaire_mk_f64(auto x) {
  return al_list(al_sym("xaire-f64"), x);
}

/// Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value.
[[nodiscard]] AlVal xaire_mk_ptr(auto addr) {
  return al_list(al_sym("xaire-ptr"), xaire_uwrap(addr, int64_t{64}));
}

/// Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs.
[[nodiscard]] AlVal xaire_mk_b1(auto b) {
  if (al_is_null(b)) {
    return sexp(al_sym("xaire-b1"), nullptr);
  } else {
    return sexp(al_sym("xaire-b1"), true);
  }
}

/// Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values.
[[nodiscard]] AlVal xaire_mk_vec(auto ety, auto elems) {
  return al_list(al_sym("xaire-vec"), ety, elems);
}

/// Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag.
[[nodiscard]] AlVal xaire_mk_href(auto addr, auto tag) {
  return al_list(al_sym("xaire-href"), xaire_uwrap(addr, int64_t{64}), tag);
}

/// Constructs a tagged AIR-H closure value holding the target function name and captured environment list.
[[nodiscard]] AlVal xaire_mk_clo(auto fn_name, auto caps) {
  return al_list(al_sym("xaire-clo"), fn_name, caps);
}

/// Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list.
[[nodiscard]] AlVal xaire_mk_struct(auto kind, auto fields) {
  return al_list(al_sym("xaire-struct"), kind, fields);
}

/// Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit.
[[nodiscard]] AlVal xaire_mk_aobj(auto gen, auto payload) {
  return al_list(al_sym("xaire-aobj"), gen, payload);
}

/// Checks whether a runtime value is an internal tagged record with a specific symbol head.
[[nodiscard]] bool xaire_tag_head_p(AlVal v, AlSym tag) {
  return (al_is_pair(v) && al_eq(al_head(v), tag));
}

/// Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects.
[[nodiscard]] bool xaire_raw_p(AlVal v) {
  return (al_is_pair(v) &&
    (al_eq(al_head(v), al_sym("xaire-i64")) ||
      al_eq(al_head(v), al_sym("xaire-f64")) ||
      al_eq(al_head(v), al_sym("xaire-ptr")) ||
      al_eq(al_head(v), al_sym("xaire-b1")) ||
      al_eq(al_head(v), al_sym("xaire-vec"))));
}

/// Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`.
[[nodiscard]] AlVal xaire_mk_fut(auto clo) {
  return al_list(al_sym("xaire-fut"), clo);
}

/// Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs.
[[nodiscard]] bool xaire_special_val_p(AlVal v) {
  return (al_is_pair(v) &&
    (al_eq(al_head(v), al_sym("xaire-href")) ||
      al_eq(al_head(v), al_sym("xaire-clo")) ||
      al_eq(al_head(v), al_sym("xaire-fut")) ||
      al_eq(al_head(v), al_sym("xaire-struct")) ||
      al_eq(al_head(v), al_sym("xaire-aobj")) ||
      al_eq(al_head(v), al_sym("xaire-hamt-fallback"))));
}

/// Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers.
[[nodiscard]] AlVal xaire_unwrap_int(auto v) {
  if (xaire_tag_head_p(v, al_sym("xaire-i64"))) {
    return al_nth(int64_t{1}, v);
  } else if (xaire_tag_head_p(v, al_sym("xaire-ptr"))) {
    return al_nth(int64_t{1}, v);
  } else if (xaire_tag_head_p(v, al_sym("xaire-b1"))) {
    if (al_truthy(al_nth(int64_t{1}, v))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_is_int(v)) {
    return v;
  } else {
    return nullptr;
  }
}

/// Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans.
[[nodiscard]] AlVal xaire_unwrap_strict_int(auto v) {
  if (xaire_tag_head_p(v, al_sym("xaire-i64"))) {
    return al_nth(int64_t{1}, v);
  } else if (al_is_int(v)) {
    return v;
  } else {
    return nullptr;
  }
}

/// Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64.
[[nodiscard]] AlVal xaire_unwrap_f64(auto v) {
  if (xaire_tag_head_p(v, al_sym("xaire-f64"))) {
    return al_nth(int64_t{1}, v);
  } else if (al_is_f64(v)) {
    return v;
  } else {
    return nullptr;
  }
}

/// Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value.
[[nodiscard]] bool xaire_b1_true_p(AlVal v) {
  if (al_is_pair(v)) {
    const auto h = al_head(v);
    if (al_eq(h, al_sym("xaire-b1"))) {
      return (!al_is_null(al_head(al_tail(v))));
    } else if (al_eq(h, al_sym("xaire-i64"))) {
      return (!(al_head(al_tail(v)) == int64_t{0}));
    } else {
      return true;
    }
  } else {
    return (!al_is_null(v));
  }
}

/// Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap).
[[nodiscard]] std::tuple<bool, AlVal> xaire_deref(AlVal v, XaaeGenSet dead_gens) {
  if (al_is_pair(v) && al_eq(al_head(v), al_sym("xaire-aobj"))) {
    const auto gen = al_head(al_tail(v));
    const auto payload = al_head(al_tail(al_tail(v)));
    if (al_has(dead_gens, gen)) {
      return std::make_tuple(false, al_list(
        al_sym("trap"),
        "arena-use-after-free",
        al_cat("deref of dead arena generation ", al_str(gen))
      ));
    } else {
      return xaire_deref(payload, dead_gens);
    }
  } else {
    return std::make_tuple(true, v);
  }
}

/// Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas.
[[nodiscard]] AlVal xaire_wrap_arena(AlVal v, XaaeArenaStack arena_stack) {
  if (al_list_empty(arena_stack)) {
    return v;
  } else {
    return xaire_mk_aobj(al_head(al_head(arena_stack)), v);
  }
}

/// Tail-recursive deep check ensuring no nested dead arena objects exist
/// Prepends a list of values onto the dead-arena traversal worklist.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_push_all_wl(std::vector<A> xs, std::vector<A> wl) {
  if (al_list_empty(xs)) {
    return wl;
  } else {
    return xaire_push_all_wl(al_tail(xs), al_cons(al_head(xs), wl));
  }
}

/// Pushes all keys and values of a map onto the dead-arena traversal worklist.
template <typename Kt = AlVal, typename Vt = AlVal>
[[nodiscard]] XaaeAnyList xaire_push_map_wl(std::vector<Kt> ks, std::unordered_map<Kt, Vt> m, XaaeAnyList wl) {
  if (al_list_empty(ks)) {
    return wl;
  } else {
    const auto k = al_head(ks);
    return xaire_push_map_wl(al_tail(ks), m, al_cons(k, al_cons(al_get(m, k), wl)));
  }
}

/// Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation.
[[nodiscard]] std::tuple<bool, AlVal> xaire_check_no_dead_wl(XaaeAnyList wl, XaaeGenSet dead_gens, XaaeIntMap agen) {
  if (al_list_empty(wl)) {
    return std::make_tuple(true, nullptr);
  } else {
    const auto cur = al_head(wl);
    const auto rem = al_tail(wl);
    const auto [ok, dv] = xaire_deref(cur, dead_gens);
    if (al_is_null(ok)) {
      return std::make_tuple(false, dv);
    } else if (xaire_tag_head_p(dv, al_sym("xaire-href"))) {
      const auto addr = al_nth(int64_t{1}, dv);
      const auto g = al_get(agen, addr);
      if (al_is_int(g) && al_has(dead_gens, g)) {
        return std::make_tuple(false, al_list(
          al_sym("trap"),
          "arena-use-after-free",
          al_cat("dead arena href 0x", xaire_to_hex(addr))
        ));
      } else {
        return xaire_check_no_dead_wl(rem, dead_gens, agen);
      }
    } else if (xaire_raw_p(dv)) {
      return xaire_check_no_dead_wl(rem, dead_gens, agen);
    } else if (xaire_tag_head_p(dv, al_sym("xaire-clo"))) {
      return xaire_check_no_dead_wl(xaire_push_all_wl(al_nth(int64_t{2}, dv), rem), dead_gens, agen);
    } else if (xaire_tag_head_p(dv, al_sym("xaire-fut"))) {
      return xaire_check_no_dead_wl(al_cons(al_nth(int64_t{1}, dv), rem), dead_gens, agen);
    } else if (xaire_tag_head_p(dv, al_sym("xaire-struct"))) {
      return xaire_check_no_dead_wl(xaire_push_all_wl(al_nth(int64_t{2}, dv), rem), dead_gens, agen);
    } else if (al_is_pair(dv)) {
      return xaire_check_no_dead_wl(al_cons(al_head(dv), al_cons(al_tail(dv), rem)), dead_gens, agen);
    } else if (al_is_vec(dv)) {
      return xaire_check_no_dead_wl(xaire_push_all_wl(xaire_vec_to_list(dv), rem), dead_gens, agen);
    } else if (al_is_map(dv)) {
      return xaire_check_no_dead_wl(xaire_push_map_wl(al_map_keys(dv), dv, rem), dead_gens, agen);
    } else {
      return xaire_check_no_dead_wl(rem, dead_gens, agen);
    }
  }
}

/// Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
/// Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] XaaePairList<A, B> xaire_push_zip_wl(std::vector<A> xs, std::vector<B> ys, XaaePairList<A, B> wl) {
  if (al_list_empty(xs) || al_list_empty(ys)) {
    return wl;
  } else {
    return xaire_push_zip_wl(
      al_tail(xs),
      al_tail(ys),
      al_cons(al_cons(al_head(xs), al_head(ys)), wl)
    );
  }
}

/// Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist.
template <typename Kt = AlVal, typename Vt = AlVal>
[[nodiscard]] std::tuple<bool, XaaePairList<Vt, Vt>> xaire_push_map_cmp_wl(std::vector<Kt> ks, std::unordered_map<Kt, Vt> m1, std::unordered_map<Kt, Vt> m2, XaaePairList<Vt, Vt> wl) {
  if (al_list_empty(ks)) {
    return std::make_tuple(true, wl);
  } else {
    const auto k = al_head(ks);
    if (!(al_has(m2, k))) {
      return std::make_tuple(false, nullptr);
    } else {
      return xaire_push_map_cmp_wl(
        al_tail(ks),
        m1,
        m2,
        al_cons(al_cons(al_get(m1, k), al_get(m2, k)), wl)
      );
    }
  }
}

/// Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb.
[[nodiscard]] AlVal xaire_href_bigint_mag(XaaeMemMap mem, AlVal addr, int64_t i, AlVal acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto limb = xaire_read_bytes_le_loop(
      mem,
      (addr + int64_t{24} + (i * int64_t{4})),
      int64_t{0},
      int64_t{4},
      int64_t{0}
    );
    return xaire_href_bigint_mag(
      mem,
      addr,
      (i - int64_t{1}),
      ((acc * int64_t{4294967296LL}) + limb)
    );
  }
}

/// Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24).
[[nodiscard]] AlVal xaire_href_bigint_val(AlVal addr, XaaeMemMap mem) {
  const auto hk = xaire_href_hdr_kind(addr, mem);
  const auto sign = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
  const auto nl = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{16}), "i64"));
  if (al_is_int(hk) &&
    (hk == int64_t{48}) &&
    al_is_int(sign) &&
    al_is_int(nl) &&
    (nl >= int64_t{0}) &&
    (nl <= int64_t{16384})) {
    const auto mag = xaire_href_bigint_mag(mem, addr, (nl - int64_t{1}), int64_t{0});
    if (sign < int64_t{0}) {
      return (int64_t{0} - mag);
    } else {
      return mag;
    }
  } else {
    return nullptr;
  }
}

/// Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values.
[[nodiscard]] XaaeAnyList xaire_href_raw_struct_fields(XaaeMemMap mem, AlVal addr, int64_t off, int64_t totb, bool is_f64, XaaeAnyList acc) {
  if (off >= totb) {
    return al_reverse(acc);
  } else {
    const auto el = al_if(is_f64, [&]() { return xaire_unwrap_f64(xaire_mem_load(mem, (addr + off), "f64")); }, [&]() { return xaire_unwrap_int(xaire_mem_load(mem, (addr + off), "i64")); });
    return xaire_href_raw_struct_fields(
      mem,
      addr,
      (off + int64_t{8}),
      totb,
      is_f64,
      al_cons(el, acc)
    );
  }
}

/// Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present.
// local
[[nodiscard]] bool xaire_href_vec_len_ok_p(AlVal addr, AlVal vlen, XaaeMemMap mem) {
  return (al_is_int(vlen) &&
    (!al_is_f64(vlen)) &&
    (vlen >= int64_t{0}) &&
    (vlen <= int64_t{65536}) &&
    al_truthy([&]() -> AlVal {
      const auto tb = xaire_href_totb(addr, mem);
      return ((tb == int64_t{0}) || ((int64_t{16} + (vlen * int64_t{8})) <= tb));
    }()));
}

/// Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]).
// local
[[nodiscard]] bool xaire_href_raw_totb_ok_p(AlVal totb) {
  return (al_is_int(totb) &&
    (!al_is_f64(totb)) &&
    (totb >= int64_t{16}) &&
    (totb <= int64_t{524288}) &&
    (al_mod(totb, int64_t{8}) == int64_t{0}));
}

/// Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory.
[[nodiscard]] std::tuple<bool, AlVal> xaire_deref_mem(AlVal v, XaaeGenSet dead_gens, XaaeMemMap mem) {
  if (!al_is_pair(v)) {
    return std::make_tuple(true, v);
  } else {
    const auto [ok, dv] = xaire_deref(v, dead_gens);
    if (al_is_null(ok)) {
      return std::make_tuple(false, dv);
    } else if (al_is_pair(dv) && al_eq(al_head(dv), al_sym("xaire-href")) && (!al_is_null(mem))) {
      const auto addr = al_head(al_tail(dv));
      const auto htag = al_head(al_tail(al_tail(dv)));
      if (htag == int64_t{1}) {
        return std::make_tuple(true, al_cons(xaire_mem_load(mem, (addr + int64_t{8}), "val"), xaire_mem_load(mem, (addr + int64_t{16}), "val")));
      } else if (htag == int64_t{5}) {
        const auto hk = xaire_href_hdr_kind(addr, mem);
        if (al_is_int(hk) && (hk == int64_t{104})) {
          const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
          if (xaire_href_vec_len_ok_p(addr, vlen, mem)) {
            return std::make_tuple(true, xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, int64_t{0}, vlen, nullptr)));
          } else {
            return std::make_tuple(true, dv);
          }
        } else if (al_is_int(hk) && (hk == int64_t{216})) {
          return std::make_tuple(true, xaire_unwrap_f64(xaire_mem_load(mem, (addr + int64_t{8}), "f64")));
        } else {
          return std::make_tuple(true, dv);
        }
      } else if (htag == int64_t{6}) {
        const auto iv = xaire_href_bigint_val(addr, mem);
        if (al_is_int(iv)) {
          return std::make_tuple(true, iv);
        } else {
          return std::make_tuple(true, dv);
        }
      } else {
        return std::make_tuple(true, dv);
      }
    } else {
      return std::make_tuple(true, dv);
    }
  }
}

/// Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaire_reify_mem_collect_spine(AlVal cur, XaaeMemMap mem, XaaeAnyList rev_acc, XaaeGenSet vis, XaaeGenSet sp_vis, int64_t budget) {
  if (budget <= int64_t{0}) {
    return std::make_tuple(al_reverse(rev_acc), cur, int64_t{0});
  } else if (xaire_tag_head_p(cur, al_sym("xaire-aobj"))) {
    return xaire_reify_mem_collect_spine(
      al_nth(int64_t{2}, cur),
      mem,
      rev_acc,
      vis,
      sp_vis,
      al_fx_sub(budget, int64_t{1})
    );
  } else if (al_is_null(cur)) {
    return std::make_tuple(al_reverse(rev_acc), nullptr, budget);
  } else if (xaire_tag_head_p(cur, al_sym("xaire-href")) &&
    (al_nth(int64_t{2}, cur) == int64_t{1}) &&
    (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, cur);
    if (al_has(vis, addr) || al_has(sp_vis, addr)) {
      return std::make_tuple(al_reverse(rev_acc), cur, budget);
    } else {
      return xaire_reify_mem_collect_spine(
        xaire_mem_load(mem, (addr + int64_t{16}), "val"),
        mem,
        al_cons(xaire_mem_load(mem, (addr + int64_t{8}), "val"), rev_acc),
        vis,
        al_put(sp_vis, addr, true),
        al_fx_sub(budget, int64_t{1})
      );
    }
  } else if (al_is_pair(cur) && (!xaire_raw_p(cur)) && (!xaire_special_val_p(cur))) {
    return xaire_reify_mem_collect_spine(
      al_tail(cur),
      mem,
      al_cons(al_head(cur), rev_acc),
      vis,
      sp_vis,
      al_fx_sub(budget, int64_t{1})
    );
  } else {
    return std::make_tuple(al_reverse(rev_acc), cur, budget);
  }
}

/// Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes.
// local
[[nodiscard]] AlVal xaire_reify_enter_href(AlVal v, XaaeAnyList stk, XaaeMemMap mem, XaaeGenSet vis, int64_t budget) {
  const auto addr = al_nth(int64_t{1}, v);
  const auto htag = al_nth(int64_t{2}, v);
  if ((budget <= int64_t{0}) || al_has(vis, addr)) {
    return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, budget);
  } else {
    const auto vis1 = al_put(vis, addr, true);
    const auto stk1 = al_cons(al_list(al_sym("leave-href"), addr), stk);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if (htag == int64_t{1}) {
      const auto [elems, tail, b2] = xaire_reify_mem_collect_spine(v, mem, {}, vis, {}, b1);
      if (al_is_null(elems)) {
        return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b2);
      } else {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(elems),
          al_cons(al_list(al_sym("list-elems"), al_tail(elems), nullptr, (!al_is_null(tail)), tail), stk1),
          mem,
          vis1,
          b2
        );
      }
    } else if (htag == int64_t{5}) {
      const auto hk = xaire_href_hdr_kind(addr, mem);
      if (al_is_int(hk) && (hk == int64_t{104})) {
        const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
        if (xaire_href_vec_len_ok_p(addr, vlen, mem) && (vlen <= b1)) {
          const auto items = xaire_href_vec_to_list(mem, addr, int64_t{0}, vlen, nullptr);
          if (al_is_null(items)) {
            return xaire_reify_mem_loop(al_sym("ret"), std::vector<AlVal>{}, stk, mem, vis, b1);
          } else {
            return xaire_reify_mem_loop(
              al_sym("enter"),
              al_head(items),
              al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk1),
              mem,
              vis1,
              al_fx_sub(b1, vlen)
            );
          }
        } else {
          return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b1);
        }
      } else if (al_is_int(hk) && ((hk == int64_t{120}) || (hk == int64_t{152}))) {
        const auto totb = xaire_href_totb(addr, mem);
        if (xaire_href_raw_totb_ok_p(totb) && (al_div((totb - int64_t{16}), int64_t{8}) <= b1)) {
          const auto fs = xaire_href_raw_struct_fields(mem, addr, int64_t{16}, totb, (hk == int64_t{120}), {});
          return xaire_reify_mem_loop(
            al_sym("enter"),
            xaire_mem_load(mem, (addr + int64_t{8}), "val"),
            al_cons(al_list(al_sym("raw-struct"), fs), stk1),
            mem,
            vis1,
            al_fx_sub(b1, al_div((totb - int64_t{16}), int64_t{8}))
          );
        } else {
          return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b1);
        }
      } else if (al_is_int(hk) && (hk == int64_t{216})) {
        return xaire_reify_mem_loop(
          al_sym("ret"),
          xaire_unwrap_f64(xaire_mem_load(mem, (addr + int64_t{8}), "f64")),
          stk,
          mem,
          vis,
          b1
        );
      } else {
        return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b1);
      }
    } else if (htag == int64_t{6}) {
      const auto iv = xaire_href_bigint_val(addr, mem);
      return xaire_reify_mem_loop(
        al_sym("ret"),
        al_if(al_is_int(iv), [&]() { return iv; }, [&]() { return v; }),
        stk,
        mem,
        vis,
        b1
      );
    } else {
      return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b1);
    }
  }
}

/// Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds.
[[nodiscard]] AlVal xaire_reify_mem_loop(AlSym mode, AlVal v, XaaeAnyList stk, XaaeMemMap mem, XaaeGenSet vis, int64_t budget) {
  if (al_eq(mode, al_sym("enter"))) {
    if (budget <= int64_t{0}) {
      return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, int64_t{0});
    } else if (xaire_tag_head_p(v, al_sym("xaire-aobj"))) {
      return xaire_reify_mem_loop(
        al_sym("enter"),
        al_nth(int64_t{2}, v),
        stk,
        mem,
        vis,
        al_fx_sub(budget, int64_t{1})
      );
    } else if (xaire_tag_head_p(v, al_sym("xaire-href")) && (!al_is_null(mem))) {
      return xaire_reify_enter_href(v, stk, mem, vis, budget);
    } else if (al_is_pair(v) && (!xaire_raw_p(v)) && (!xaire_special_val_p(v))) {
      const auto [elems, tail, b2] = xaire_reify_mem_collect_spine(v, mem, {}, vis, {}, budget);
      if (al_is_null(elems)) {
        return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, b2);
      } else {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(elems),
          al_cons(al_list(al_sym("list-elems"), al_tail(elems), nullptr, (!al_is_null(tail)), tail), stk),
          mem,
          vis,
          b2
        );
      }
    } else if (al_is_vec(v)) {
      const auto items = xaire_vec_to_list(v);
      if (al_list_empty(items)) {
        return xaire_reify_mem_loop(
          al_sym("ret"),
          std::vector<AlVal>{},
          stk,
          mem,
          vis,
          al_fx_sub(budget, int64_t{1})
        );
      } else {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(items),
          al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk),
          mem,
          vis,
          al_fx_sub(budget, int64_t{1})
        );
      }
    } else if (al_is_map(v)) {
      const auto kvs = xaire_map_plain_pairs(v);
      if (al_is_null(kvs)) {
        return xaire_reify_mem_loop(
          al_sym("ret"),
          AlMap{},
          stk,
          mem,
          vis,
          al_fx_sub(budget, int64_t{1})
        );
      } else {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(al_head(kvs)),
          al_cons(al_list(
            al_sym("map-kvs"),
            al_tail(kvs),
            nullptr,
            al_sym("key"),
            al_tail(al_head(kvs)),
            nullptr
          ), stk),
          mem,
          vis,
          al_fx_sub(budget, int64_t{1})
        );
      }
    } else {
      return xaire_reify_mem_loop(al_sym("ret"), v, stk, mem, vis, al_fx_sub(budget, int64_t{1}));
    }
  } else if (al_list_empty(stk)) {
    return v;
  } else {
    const auto fr = al_head(stk);
    const auto rest = al_tail(stk);
    const auto ftag = al_head(fr);
    if (al_eq(ftag, al_sym("leave-href"))) {
      return xaire_reify_mem_loop(
        al_sym("ret"),
        v,
        rest,
        mem,
        al_del(vis, al_nth(int64_t{1}, fr)),
        budget
      );
    } else if (al_eq(ftag, al_sym("vec-items"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      if (al_is_null(rem)) {
        return xaire_reify_mem_loop(
          al_sym("ret"),
          xaire_list_to_vec(al_reverse(ndone)),
          rest,
          mem,
          vis,
          budget
        );
      } else {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("vec-items"), al_tail(rem), ndone), rest),
          mem,
          vis,
          budget
        );
      }
    } else if (al_eq(ftag, al_sym("raw-struct"))) {
      return xaire_reify_mem_loop(
        al_sym("ret"),
        xaire_list_to_vec(al_cons(v, al_nth(int64_t{1}, fr))),
        rest,
        mem,
        vis,
        budget
      );
    } else if (al_eq(ftag, al_sym("list-elems"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      const auto has_tail = al_nth(int64_t{3}, fr);
      const auto raw_tail = al_nth(int64_t{4}, fr);
      if (!al_is_null(rem)) {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("list-elems"), al_tail(rem), ndone, has_tail, raw_tail), rest),
          mem,
          vis,
          budget
        );
      } else if (al_truthy(has_tail)) {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          raw_tail,
          al_cons(al_list(al_sym("list-tail"), ndone), rest),
          mem,
          vis,
          budget
        );
      } else {
        return xaire_reify_mem_loop(al_sym("ret"), al_reverse(ndone), rest, mem, vis, budget);
      }
    } else if (al_eq(ftag, al_sym("list-tail"))) {
      return xaire_reify_mem_loop(
        al_sym("ret"),
        xaire_rt_append_prefix(al_nth(int64_t{1}, fr), v),
        rest,
        mem,
        vis,
        budget
      );
    } else {
      const auto rem_kvs = al_nth(int64_t{1}, fr);
      const auto phase = al_nth(int64_t{3}, fr);
      const auto slot = al_nth(int64_t{4}, fr);
      const auto rpairs = al_nth(int64_t{5}, fr);
      if (al_eq(phase, al_sym("key"))) {
        return xaire_reify_mem_loop(
          al_sym("enter"),
          slot,
          al_cons(al_list(al_sym("map-kvs"), rem_kvs, nullptr, al_sym("val"), v, rpairs), rest),
          mem,
          vis,
          budget
        );
      } else {
        const auto np = al_cons(al_cons(slot, v), rpairs);
        if (al_is_null(rem_kvs)) {
          return xaire_reify_mem_loop(
            al_sym("ret"),
            xaire_map_from_reified(np, {}),
            rest,
            mem,
            vis,
            budget
          );
        } else {
          return xaire_reify_mem_loop(
            al_sym("enter"),
            al_head(al_head(rem_kvs)),
            al_cons(al_list(
              al_sym("map-kvs"),
              al_tail(rem_kvs),
              nullptr,
              al_sym("key"),
              al_tail(al_head(rem_kvs)),
              np
            ), rest),
            mem,
            vis,
            budget
          );
        }
      }
    }
  }
}

/// Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
/// registry (as xaire-map-put-key does), so displaying the reified map still shows it.
[[nodiscard]] XaaeAnyMap xaire_map_from_reified(XaaePairList<AlVal, AlVal> ps, XaaeAnyMap m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto k = al_head(al_head(ps));
    const auto v = al_tail(al_head(ps));
    return xaire_map_from_reified(
      al_tail(ps),
      al_if(al_equal(k, k), [&]() { return al_put(m, k, v); }, [&]() { return al_put(al_put(m, k, xaire_mkv_tag), xaire_nanreg_key(), al_cons(std::vector<AlVal>{xaire_mkv_tag, k, v, k}, xaire_map_nanreg(m))); })
    );
  }
}

/// Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively.
[[nodiscard]] AlVal xaire_reify_mem_val(AlVal v, XaaeMemMap mem) {
  return xaire_reify_mem_loop(al_sym("enter"), v, {}, mem, {}, int64_t{65536});
}

/// Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
/// internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
/// because host `equal` would compare their addresses, generations, or internal wrapper boxes.
[[nodiscard]] bool xaire_key_canon_loop(XaaeAnyList wl, bool top) {
  if (al_list_empty(wl)) {
    return false;
  } else {
    const auto v = al_head(wl);
    const auto rem = al_tail(wl);
    if (xaire_tag_head_p(v, al_sym("xaire-href"))) {
      return true;
    } else if (xaire_tag_head_p(v, al_sym("xaire-aobj"))) {
      if (top) {
        return xaire_key_canon_loop(al_cons(al_nth(int64_t{2}, v), rem), false);
      } else {
        return true;
      }
    } else if (xaire_tag_head_p(v, al_sym("xaire-struct"))) {
      return xaire_key_canon_loop(al_append(al_nth(int64_t{2}, v), rem), false);
    } else if (xaire_mkv_p(v) || xaire_nanreg_key_p(v)) {
      return true;
    } else if (al_is_pair(v) && (!xaire_raw_p(v)) && (!xaire_special_val_p(v))) {
      return xaire_key_canon_loop(al_cons(al_head(v), al_cons(al_tail(v), rem)), false);
    } else if (al_is_vec(v)) {
      return xaire_key_canon_loop(al_append(xaire_vec_to_list(v), rem), false);
    } else if (al_is_map(v)) {
      return xaire_key_canon_loop(xaire_push_map_wl(al_map_keys(v), v, rem), false);
    } else {
      return xaire_key_canon_loop(rem, false);
    }
  }
}

/// Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
/// host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
/// instead of the virtual address of one particular copy; other keys are used as-is.
[[nodiscard]] AlVal xaire_map_key(auto dk, XaaeMemMap mem) {
  if ((!al_is_null(mem)) && xaire_key_canon_loop(XaaeAnyList{dk}, true)) {
    return xaire_reify_mem_val(dk, mem);
  } else {
    return dk;
  }
}

/// Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
/// #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
[[nodiscard]] AlVal xaire_mkv_tag(auto x) {
  return x;
}

/// True when a stored map value is a canonical-key entry box.
[[nodiscard]] bool xaire_mkv_p(auto v) {
  return (al_is_vec(v) &&
    (al_len(v) >= int64_t{3}) &&
    (al_len(v) <= int64_t{4}) &&
    al_eq(al_at_c<0>(v), xaire_mkv_tag));
}

/// Stored map value -> program value (unboxing a canonical-key entry).
[[nodiscard]] AlVal xaire_mkv_val(auto v) {
  if (xaire_mkv_p(v)) {
    return al_at_c<2>(v);
  } else {
    return v;
  }
}

/// Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors).
[[nodiscard]] AlVal xaire_mkv_key(auto k, auto v) {
  if (xaire_mkv_p(v)) {
    return al_at_c<1>(v);
  } else {
    return k;
  }
}

/// Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it.
[[nodiscard]] AlVal xaire_nanreg_key() {
  return std::vector<AlVal>{xaire_mkv_tag, al_sym("nanreg")};
}

/// True for the registry key in a host key list.
[[nodiscard]] bool xaire_nanreg_key_p(auto k) {
  return (al_is_vec(k) && (al_len(k) == int64_t{2}) && al_eq(al_at_c<0>(k), xaire_mkv_tag));
}

/// The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none).
[[nodiscard]] XaaeAnyList xaire_map_nanreg(XaaeAnyMap m) {
  return al_narrow<std::vector<AlVal>>(al_map_get_or(m, xaire_nanreg_key(), nullptr));
}

/// Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
/// the value boxed together with the original key object, so map-keys returns what the program put. A key containing
/// NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
/// entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
[[nodiscard]] XaaeAnyMap xaire_map_put_key(XaaeAnyMap m, auto k, auto v, XaaeMemMap mem) {
  const auto ck = xaire_map_key(k, mem);
  if (!(al_equal(ck, ck))) {
    return al_put(al_put(m, ck, xaire_mkv_tag), xaire_nanreg_key(), al_cons(std::vector<AlVal>{xaire_mkv_tag, k, v, ck}, xaire_map_nanreg(m)));
  } else if (al_eq(ck, k)) {
    return al_put(m, k, v);
  } else {
    return al_put(m, ck, std::vector<AlVal>{xaire_mkv_tag, k, v});
  }
}

/// Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent).
[[nodiscard]] AlVal xaire_map_get_key(XaaeAnyMap m, auto k, XaaeMemMap mem) {
  return xaire_mkv_val(al_get(m, xaire_map_key(k, mem)));
}

/// Number of program entries of a host map (the NaN-key registry is not one).
[[nodiscard]] int64_t xaire_map_count(XaaeAnyMap m) {
  if (al_has(m, xaire_nanreg_key())) {
    return (al_len(m) - int64_t{1});
  } else {
    return al_len(m);
  }
}

/// Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive.
[[nodiscard]] XaaeAnyMap xaire_map_merge(XaaeAnyMap a, XaaeAnyMap b) {
  const auto ra = xaire_map_nanreg(a);
  const auto rb = xaire_map_nanreg(b);
  const auto m = map_merge(a, b);
  if (al_list_empty(ra) || al_list_empty(rb)) {
    return m;
  } else {
    return al_put(m, xaire_nanreg_key(), al_append(rb, ra));
  }
}

/// Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal.
[[nodiscard]] bool xaire_fvec_nan_eq_p(auto a, auto b, int64_t i, int64_t n, bool is_f32) {
  if (i >= n) {
    return true;
  } else {
    const auto x = al_if(is_f32, [&]() { return al_vec_ref(a, i); }, [&]() { return al_vec_ref(a, i); });
    const auto y = al_if(is_f32, [&]() { return al_vec_ref(b, i); }, [&]() { return al_vec_ref(b, i); });
    if ((xaire_f64_nan_p(x) && xaire_f64_nan_p(y)) || al_equal(x, y)) {
      return xaire_fvec_nan_eq_p(a, b, (i + int64_t{1}), n, is_f32);
    } else {
      return false;
    }
  }
}

/// Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box.
[[nodiscard]] bool xaire_nan_equal_wl(XaaePairList<AlVal, AlVal> wl) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto a = al_head(al_head(wl));
    const auto b = al_tail(al_head(wl));
    const auto rem = al_tail(wl);
    if (al_is_f64(a) && al_is_f64(b)) {
      if ((xaire_f64_nan_p(a) && xaire_f64_nan_p(b)) || al_equal(a, b)) {
        return xaire_nan_equal_wl(rem);
      } else {
        return false;
      }
    } else if (al_is_pair(a) && al_is_pair(b)) {
      return xaire_nan_equal_wl(al_cons(al_cons(al_head(a), al_head(b)), al_cons(al_cons(al_tail(a), al_tail(b)), rem)));
    } else if (al_is_vec(a) && al_is_vec(b)) {
      if (al_len(a) == al_len(b)) {
        return xaire_nan_equal_wl(xaire_push_zip_wl(xaire_vec_to_list(a), xaire_vec_to_list(b), rem));
      } else {
        return false;
      }
    } else if (al_is_map(a) && al_is_map(b)) {
      if (xaire_map_count(a) == xaire_map_count(b)) {
        return xaire_nan_equal_wl(xaire_push_zip_wl(xaire_map_plain_pairs(a), xaire_map_plain_pairs(b), rem));
      } else {
        return false;
      }
    } else if (al_is_vec(a) && al_is_vec(b)) {
      if ((al_len(a) == al_len(b)) && xaire_fvec_nan_eq_p(a, b, int64_t{0}, al_len(a), false)) {
        return xaire_nan_equal_wl(rem);
      } else {
        return false;
      }
    } else if (al_is_vec(a) && al_is_vec(b)) {
      if ((al_len(a) == al_len(b)) && xaire_fvec_nan_eq_p(a, b, int64_t{0}, al_len(a), true)) {
        return xaire_nan_equal_wl(rem);
      } else {
        return false;
      }
    } else if (al_equal(a, b)) {
      return xaire_nan_equal_wl(rem);
    } else {
      return false;
    }
  }
}

/// Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_nanreg_take(XaaeAnyList reg, auto ck, XaaeAnyList acc) {
  if (al_list_empty(reg)) {
    return std::make_tuple(nullptr, al_reverse(acc));
  } else if (xaire_nan_equal_wl(al_list(al_cons(al_at_c<3>(al_head(reg)), ck)))) {
    return std::make_tuple(al_head(reg), al_append(al_reverse(acc), al_tail(reg)));
  } else {
    return xaire_nanreg_take(al_tail(reg), ck, al_cons(al_head(reg), acc));
  }
}

/// (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
/// each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_map_entries_loop(XaaeAnyList ks, XaaeAnyMap m, XaaeAnyList reg, XaaePairList<AlVal, AlVal> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else if (xaire_nanreg_key_p(al_head(ks))) {
    return xaire_map_entries_loop(al_tail(ks), m, reg, acc);
  } else if (al_equal(al_head(ks), al_head(ks))) {
    return xaire_map_entries_loop(
      al_tail(ks),
      m,
      reg,
      al_cons(al_cons(al_head(ks), al_get(m, al_head(ks))), acc)
    );
  } else {
    const auto [box, reg1] = xaire_nanreg_take(reg, al_head(ks), {});
    return xaire_map_entries_loop(al_tail(ks), m, reg1, al_cons(al_cons(al_head(ks), box), acc));
  }
}

/// All program entries of a host map as (host-key . stored-value), in key order.
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_map_entries(XaaeAnyMap m) {
  return xaire_map_entries_loop(al_map_keys(m), m, xaire_map_nanreg(m), nullptr);
}

/// Original key objects of a host map in its (canonical, native-matching) key order.
[[nodiscard]] XaaeAnyList xaire_map_orig_keys(XaaeAnyMap m) {
  return xaire_entries_orig_keys(xaire_map_entries(m), {});
}

/// Original key objects of host-map entries.
[[nodiscard]] XaaeAnyList xaire_entries_orig_keys(XaaePairList<AlVal, AlVal> es, XaaeAnyList acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xaire_entries_orig_keys(
      al_tail(es),
      al_cons(xaire_mkv_key(al_head(al_head(es)), al_tail(al_head(es))), acc)
    );
  }
}

/// True when any stored value of the map is a canonical-key entry box.
[[nodiscard]] bool xaire_map_has_mkv_p(XaaeAnyList ks, XaaeAnyMap m) {
  if (al_list_empty(ks)) {
    return false;
  } else if (xaire_mkv_p(al_get(m, al_head(ks)))) {
    return true;
  } else {
    return xaire_map_has_mkv_p(al_tail(ks), m);
  }
}

/// Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
/// and reification, where the canonical key prints and compares exactly like the original object).
[[nodiscard]] XaaeAnyMap xaire_map_plain(XaaeAnyMap m) {
  if ((!(al_has(m, xaire_nanreg_key()))) && (!(xaire_map_has_mkv_p(al_map_keys(m), m)))) {
    return m;
  } else {
    return xaire_plain_from_entries(xaire_map_entries(m), {});
  }
}

/// Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively).
[[nodiscard]] XaaeAnyMap xaire_plain_from_entries(XaaePairList<AlVal, AlVal> es, XaaeAnyMap acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    return xaire_plain_from_entries(
      al_tail(es),
      al_put(acc, al_head(al_head(es)), xaire_mkv_val(al_tail(al_head(es))))
    );
  }
}

/// (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries.
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_map_plain_pairs(XaaeAnyMap m) {
  return xaire_entries_plain_pairs(xaire_map_entries(m), nullptr);
}

/// (host-key . program-value) pairs of host-map entries.
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_entries_plain_pairs(XaaePairList<AlVal, AlVal> es, XaaePairList<AlVal, AlVal> acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xaire_entries_plain_pairs(
      al_tail(es),
      al_cons(al_cons(al_head(al_head(es)), xaire_mkv_val(al_tail(al_head(es)))), acc)
    );
  }
}

/// Reifies a list of return values from virtual memory before finalizing interpreter output.
[[nodiscard]] XaaeAnyList xaire_reify_mem_list(XaaeAnyList vals, XaaeMemMap mem, XaaeGenSet dgen, XaaeAnyList acc) {
  if (al_list_empty(vals)) {
    return al_reverse(acc);
  } else {
    return xaire_reify_mem_list(
      al_tail(vals),
      mem,
      dgen,
      al_cons(xaire_reify_mem_val(al_head(vals), mem), acc)
    );
  }
}

/// Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word.
[[nodiscard]] bool xaire_href_raw_payload_eq(AlVal a1, AlVal a2, int64_t off, int64_t totb, bool is_f64, XaaeMemMap mem) {
  if (off >= totb) {
    return true;
  } else if (is_f64) {
    const auto f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + off), "f64"));
    const auto f2 = xaire_unwrap_f64(xaire_mem_load(mem, (a2 + off), "f64"));
    if (al_is_f64(f1) && al_is_f64(f2) && (f1 == f2)) {
      return xaire_href_raw_payload_eq(a1, a2, (off + int64_t{8}), totb, is_f64, mem);
    } else {
      return false;
    }
  } else {
    const auto i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + off), "i64"));
    const auto i2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + off), "i64"));
    if (al_is_int(i1) && al_is_int(i2) && (i1 == i2)) {
      return xaire_href_raw_payload_eq(a1, a2, (off + int64_t{8}), totb, is_f64, mem);
    } else {
      return false;
    }
  }
}

/// Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist.
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_href_vec_push_wl(AlVal a1, AlVal a2, int64_t i, int64_t n, XaaePairList<AlVal, AlVal> wl, XaaeMemMap mem) {
  if (i >= n) {
    return wl;
  } else {
    const auto e1 = xaire_mem_load(mem, (a1 + int64_t{16} + (i * int64_t{8})), "val");
    const auto e2 = xaire_mem_load(mem, (a2 + int64_t{16} + (i * int64_t{8})), "val");
    return xaire_href_vec_push_wl(a1, a2, (i + int64_t{1}), n, al_cons(al_cons(e1, e2), wl), mem);
  }
}

/// Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_href_raw_vs_vec_eq(AlVal a1, XaaeAnyVec v2, int64_t i, int64_t k, bool is_f64, XaaeGenSet dead_gens, XaaeMemMap mem) {
  if (i > k) {
    return std::make_tuple(true, true);
  } else {
    const auto [ok2, el2] = xaire_deref_mem(al_vec_ref(v2, i), dead_gens, mem);
    if (al_is_null(ok2)) {
      return std::make_tuple(nullptr, el2);
    } else if (is_f64) {
      const auto f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + int64_t{8} + (i * int64_t{8})), "f64"));
      const auto f2 = xaire_unwrap_f64(el2);
      if (al_is_f64(f1) && al_is_f64(f2) && (f1 == f2)) {
        return xaire_href_raw_vs_vec_eq(a1, v2, (i + int64_t{1}), k, is_f64, dead_gens, mem);
      } else {
        return std::make_tuple(true, nullptr);
      }
    } else {
      const auto i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + int64_t{8} + (i * int64_t{8})), "i64"));
      const auto i2 = xaire_unwrap_strict_int(el2);
      if (al_is_int(i1) && al_is_int(i2) && (i1 == i2)) {
        return xaire_href_raw_vs_vec_eq(a1, v2, (i + int64_t{1}), k, is_f64, dead_gens, mem);
      } else {
        return std::make_tuple(true, nullptr);
      }
    }
  }
}

/// Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_deep_equal_wl_step(XaaePairList<AlVal, AlVal> wl, XaaeGenSet dead_gens, XaaeMemMap mem, int64_t budget) {
  if (al_is_null(wl)) {
    return std::make_tuple(true, true);
  } else if (budget <= int64_t{0}) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "fuel", "equal step or cycle limit exceeded"));
  } else {
    const auto pr = al_head(wl);
    const auto rem = al_tail(wl);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    const auto [ok1, dx] = xaire_deref_mem(al_head(pr), dead_gens, mem);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, dx);
    } else {
      const auto [ok2, dy] = xaire_deref_mem(al_tail(pr), dead_gens, mem);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, dy);
      } else if (xaire_tag_head_p(dx, al_sym("xaire-clo")) && xaire_tag_head_p(dy, al_sym("xaire-clo"))) {
        if (al_eq(dx, dy)) {
          return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1);
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (xaire_tag_head_p(dx, al_sym("xaire-clo")) || xaire_tag_head_p(dy, al_sym("xaire-clo"))) {
        return std::make_tuple(true, nullptr);
      } else if (xaire_tag_head_p(dx, al_sym("xaire-fut")) && xaire_tag_head_p(dy, al_sym("xaire-fut"))) {
        if (al_eq(dx, dy)) {
          return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1);
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (xaire_tag_head_p(dx, al_sym("xaire-fut")) || xaire_tag_head_p(dy, al_sym("xaire-fut"))) {
        return std::make_tuple(true, nullptr);
      } else if (xaire_tag_head_p(dx, al_sym("xaire-href")) && xaire_tag_head_p(dy, al_sym("xaire-href"))) {
        if ((al_nth(int64_t{1}, dx) == al_nth(int64_t{1}, dy)) &&
          (al_nth(int64_t{2}, dx) == al_nth(int64_t{2}, dy)) &&
          (!((al_nth(int64_t{2}, dx) == int64_t{5}) &&
            (!al_is_null(mem)) &&
            al_equal(xaire_href_hdr_kind(al_nth(int64_t{1}, dx), mem), int64_t{120})))) {
          return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1);
        } else if ((al_nth(int64_t{2}, dx) == int64_t{5}) &&
          (al_nth(int64_t{2}, dy) == int64_t{5}) &&
          (!al_is_null(mem))) {
          const auto a1 = al_nth(int64_t{1}, dx);
          const auto a2 = al_nth(int64_t{1}, dy);
          const auto hk1 = xaire_href_hdr_kind(a1, mem);
          const auto hk2 = xaire_href_hdr_kind(a2, mem);
          const auto tb1 = xaire_href_totb(a1, mem);
          const auto tb2 = xaire_href_totb(a2, mem);
          if (al_is_int(hk1) &&
            al_is_int(hk2) &&
            (hk1 == hk2) &&
            ((hk1 == int64_t{120}) || (hk1 == int64_t{152})) &&
            (tb1 == tb2) &&
            xaire_href_raw_totb_ok_p(tb1)) {
            if (xaire_href_raw_payload_eq(a1, a2, int64_t{16}, tb1, (hk1 == int64_t{120}), mem)) {
              const auto t1 = xaire_mem_load(mem, (a1 + int64_t{8}), "val");
              const auto t2 = xaire_mem_load(mem, (a2 + int64_t{8}), "val");
              return xaire_deep_equal_wl_step(al_cons(al_cons(t1, t2), rem), dead_gens, mem, b1);
            } else {
              return std::make_tuple(true, nullptr);
            }
          } else if (al_is_int(hk1) && al_is_int(hk2) && (hk1 == int64_t{104}) && (hk2 == int64_t{104})) {
            const auto n1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + int64_t{8}), "i64"));
            const auto n2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + int64_t{8}), "i64"));
            if (xaire_href_vec_len_ok_p(a1, n1, mem) && xaire_href_vec_len_ok_p(a2, n2, mem) && (n1 == n2)) {
              return xaire_deep_equal_wl_step(
                xaire_href_vec_push_wl(a1, a2, int64_t{0}, n1, rem, mem),
                dead_gens,
                mem,
                b1
              );
            } else {
              return std::make_tuple(true, nullptr);
            }
          } else {
            return std::make_tuple(true, nullptr);
          }
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (((xaire_tag_head_p(dx, al_sym("xaire-href")) &&
            (al_nth(int64_t{2}, dx) == int64_t{5}) &&
            al_is_vec(dy)) ||
          (xaire_tag_head_p(dy, al_sym("xaire-href")) &&
            (al_nth(int64_t{2}, dy) == int64_t{5}) &&
            al_is_vec(dx))) &&
        (!al_is_null(mem))) {
        const auto hv = al_if(xaire_tag_head_p(dx, al_sym("xaire-href")), [&]() { return dx; }, [&]() { return dy; });
        const auto vv = al_if(xaire_tag_head_p(dx, al_sym("xaire-href")), [&]() { return dy; }, [&]() { return dx; });
        const auto a1 = al_nth(int64_t{1}, hv);
        const auto hk = xaire_href_hdr_kind(a1, mem);
        const auto tb = xaire_href_totb(a1, mem);
        if (al_is_int(hk) &&
          ((hk == int64_t{120}) || (hk == int64_t{152})) &&
          xaire_href_raw_totb_ok_p(tb) &&
          (al_len(vv) == al_div((tb - int64_t{8}), int64_t{8}))) {
          const auto k = al_div((tb - int64_t{16}), int64_t{8});
          const auto [okc, eqp] = xaire_href_raw_vs_vec_eq(a1, vv, int64_t{1}, k, (hk == int64_t{120}), dead_gens, mem);
          if (al_is_null(okc)) {
            return std::make_tuple(nullptr, eqp);
          } else if (al_is_null(eqp)) {
            return std::make_tuple(true, nullptr);
          } else {
            const auto t1 = xaire_mem_load(mem, (a1 + int64_t{8}), "val");
            return xaire_deep_equal_wl_step(al_cons(al_cons(t1, al_at_c<0>(vv)), rem), dead_gens, mem, b1);
          }
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (xaire_tag_head_p(dx, al_sym("xaire-struct")) &&
        xaire_tag_head_p(dy, al_sym("xaire-struct"))) {
        const auto fx = al_nth(int64_t{2}, dx);
        const auto fy = al_nth(int64_t{2}, dy);
        if (al_equal(al_nth(int64_t{1}, dx), al_nth(int64_t{1}, dy)) &&
          (xaire_list_len(fx) == xaire_list_len(fy))) {
          return xaire_deep_equal_wl_step(xaire_push_zip_wl(fx, fy, rem), dead_gens, mem, b1);
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (al_is_pair(dx) &&
        (!xaire_raw_p(dx)) &&
        (!xaire_special_val_p(dx)) &&
        al_is_pair(dy) &&
        (!xaire_raw_p(dy)) &&
        (!xaire_special_val_p(dy))) {
        return xaire_deep_equal_wl_step(
          al_cons(al_cons(al_head(dx), al_head(dy)), al_cons(al_cons(al_tail(dx), al_tail(dy)), rem)),
          dead_gens,
          mem,
          b1
        );
      } else if (al_is_vec(dx) && al_is_vec(dy)) {
        if (al_len(dx) == al_len(dy)) {
          return xaire_deep_equal_wl_step(
            xaire_push_zip_wl(xaire_vec_to_list(dx), xaire_vec_to_list(dy), rem),
            dead_gens,
            mem,
            b1
          );
        } else {
          return std::make_tuple(true, nullptr);
        }
      } else if (al_is_map(dx) && al_is_map(dy)) {
        if (!(xaire_map_count(dx) == xaire_map_count(dy))) {
          return std::make_tuple(true, nullptr);
        } else {
          const auto [okm, nwl] = xaire_push_map_cmp_wl(
            al_map_keys(xaire_map_plain(dx)),
            xaire_map_plain(dx),
            xaire_map_plain(dy),
            rem
          );
          if (al_is_null(okm)) {
            return std::make_tuple(true, nullptr);
          } else {
            return xaire_deep_equal_wl_step(nwl, dead_gens, mem, b1);
          }
        }
      } else if (al_equal(dx, dy)) {
        return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1);
      } else {
        return std::make_tuple(true, nullptr);
      }
    }
  }
}

/// Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq.
[[nodiscard]] AlVal xaire_deep_equal_wl(XaaePairList<AlVal, AlVal> wl, XaaeGenSet dead_gens, XaaeMemMap mem) {
  return xaire_deep_equal_wl_step(wl, dead_gens, mem, int64_t{262144});
}

/// Computes proper-list length while dereferencing each cons link against dead-arena generations.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_list_len_deref(AlVal xs, XaaeGenSet dead_gens, int64_t n) {
  const auto [ok, dv] = xaire_deref(xs, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_null(dv)) {
    return std::make_tuple(true, n);
  } else if (al_is_pair(dv) && (!xaire_raw_p(dv)) && (!xaire_special_val_p(dv))) {
    return xaire_list_len_deref(al_tail(dv), dead_gens, al_fx_add(n, int64_t{1}));
  } else {
    return std::make_tuple(true, nullptr);
  }
}

/// Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_list_length_vis(AlVal xs, XaaeGenSet dead_gens, XaaeMemMap mem, int64_t n, XaaeGenSet vis) {
  const auto [ok, dv] = xaire_deref(xs, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (xaire_tag_head_p(dv, al_sym("xaire-href")) && (al_nth(int64_t{2}, dv) == int64_t{1})) {
    const auto addr = al_nth(int64_t{1}, dv);
    if (al_has(vis, addr)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "fuel", "cyclic heap list in length"));
    } else {
      return xaire_rt_list_length_vis(
        xaire_mem_load(mem, (addr + int64_t{16}), "val"),
        dead_gens,
        mem,
        al_fx_add(n, int64_t{1}),
        al_put(vis, addr, true)
      );
    }
  } else if (al_is_pair(dv) && (!xaire_raw_p(dv)) && (!xaire_special_val_p(dv))) {
    return xaire_rt_list_length_vis(al_tail(dv), dead_gens, mem, al_fx_add(n, int64_t{1}), vis);
  } else {
    return std::make_tuple(true, al_list(n));
  }
}

/// Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length.
[[nodiscard]] AlVal xaire_rt_list_length(AlVal xs, XaaeGenSet dead_gens, XaaeMemMap mem, int64_t n) {
  return xaire_rt_list_length_vis(xs, dead_gens, mem, n, {});
}

/// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rev_append_deref_vis(AlVal xs, XaaeAnyList tail, XaaeGenSet dead_gens, XaaeMemMap mem, XaaeGenSet vis) {
  const auto [ok0, dv0] = xaire_deref(xs, dead_gens);
  if (al_is_null(ok0)) {
    return std::make_tuple(nullptr, dv0);
  } else if (xaire_tag_head_p(dv0, al_sym("xaire-href")) &&
    (al_nth(int64_t{2}, dv0) == int64_t{1}) &&
    (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, dv0);
    if (al_has(vis, addr)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "fuel", "cyclic heap list in h.rev.reuse"));
    } else {
      return xaire_rev_append_deref_vis(
        xaire_mem_load(mem, (addr + int64_t{16}), "val"),
        al_cons(xaire_mem_load(mem, (addr + int64_t{8}), "val"), tail),
        dead_gens,
        mem,
        al_put(vis, addr, true)
      );
    }
  } else if (al_is_null(dv0)) {
    return std::make_tuple(true, tail);
  } else if (al_is_pair(dv0) && (!xaire_raw_p(dv0)) && (!xaire_special_val_p(dv0))) {
    return xaire_rev_append_deref_vis(
      al_tail(dv0),
      al_cons(al_head(dv0), tail),
      dead_gens,
      mem,
      vis
    );
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "h.rev.reuse expects proper list"));
  }
}

/// Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists.
[[nodiscard]] AlVal xaire_rev_append_deref(AlVal xs, XaaeAnyList tail, XaaeGenSet dead_gens, XaaeMemMap mem) {
  return xaire_rev_append_deref_vis(xs, tail, dead_gens, mem, {});
}

/// Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks.
[[nodiscard]] XaaeIntMap xaire_record_alloc_gen(XaaeIntMap agen, AlVal base, int64_t off, int64_t limit, int64_t gen) {
  if (off >= limit) {
    return agen;
  } else {
    return xaire_record_alloc_gen(
      al_put(agen, (base + off), gen),
      base,
      (off + int64_t{8}),
      limit,
      gen
    );
  }
}

/// Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
/// evst = (list mem hp agen asize)
[[nodiscard]] AlVal xaire_evac_href_step(AlVal src_addr, AlVal dst_base, int64_t off, int64_t limit, int64_t tag, XaaeAnyList stk, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst) {
  if (off >= limit) {
    return xaire_evac_finish(xaire_mk_href(dst_base, tag), stk, dead_gens, outer_gen, evst);
  } else {
    const auto mem = al_nth(int64_t{0}, evst);
    const auto sw = al_get(mem, (src_addr + off));
    if (xaire_tag_head_p(sw, al_sym("wval"))) {
      return xaire_evac_push(
        al_nth(int64_t{1}, sw),
        al_cons(al_list(al_sym("ev-href-slot"), src_addr, dst_base, off, limit, tag), stk),
        dead_gens,
        outer_gen,
        evst
      );
    } else if (al_is_null(sw)) {
      return xaire_evac_href_step(
        src_addr,
        dst_base,
        (off + int64_t{8}),
        limit,
        tag,
        stk,
        dead_gens,
        outer_gen,
        evst
      );
    } else {
      const auto nm = al_put(mem, (dst_base + off), sw);
      return xaire_evac_href_step(
        src_addr,
        dst_base,
        (off + int64_t{8}),
        limit,
        tag,
        stk,
        dead_gens,
        outer_gen,
        XaaeAnyList{
          nm,
          al_nth(int64_t{1}, evst),
          al_nth(int64_t{2}, evst),
          al_nth(int64_t{3}, evst),
        }
      );
    }
  }
}

/// Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_evac_finish(AlVal val, XaaeAnyList stk, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst) {
  if (al_list_empty(stk)) {
    return std::make_tuple(true, al_cons(val, evst));
  } else {
    const auto fr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_nth(int64_t{0}, fr);
    if (al_eq(tag, al_sym("ev-aobj"))) {
      const auto og = al_nth(int64_t{1}, fr);
      return xaire_evac_finish(
        al_if((og == int64_t{0}), [&]() { return val; }, [&]() { return xaire_mk_aobj(og, val); }),
        rem,
        dead_gens,
        outer_gen,
        evst
      );
    } else if (al_eq(tag, al_sym("ev-href-slot"))) {
      const auto src_addr = al_nth(int64_t{1}, fr);
      const auto dst_base = al_nth(int64_t{2}, fr);
      const auto off = al_nth(int64_t{3}, fr);
      const auto limit = al_nth(int64_t{4}, fr);
      const auto htag = al_nth(int64_t{5}, fr);
      const auto nm = al_put(al_nth(int64_t{0}, evst), (dst_base + off), al_list(al_sym("wval"), val));
      const auto nev = al_list(
        nm,
        al_nth(int64_t{1}, evst),
        al_nth(int64_t{2}, evst),
        al_nth(int64_t{3}, evst)
      );
      return xaire_evac_href_step(
        src_addr,
        dst_base,
        (off + int64_t{8}),
        limit,
        htag,
        rem,
        dead_gens,
        outer_gen,
        nev
      );
    } else if (al_eq(tag, al_sym("ev-cons-l"))) {
      return xaire_evac_push(
        al_nth(int64_t{2}, fr),
        al_cons(al_list(al_sym("ev-cons-r"), al_nth(int64_t{1}, fr), val), rem),
        dead_gens,
        outer_gen,
        evst
      );
    } else if (al_eq(tag, al_sym("ev-cons-r"))) {
      const auto p = al_cons(al_nth(int64_t{2}, fr), val);
      return xaire_evac_finish(p, rem, dead_gens, outer_gen, evst);
    } else if (al_eq(tag, al_sym("ev-vec"))) {
      const auto done = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xaire_evac_finish(xaire_list_to_vec(al_reverse(done)), rem, dead_gens, outer_gen, evst);
      } else {
        return xaire_evac_push(
          al_head(todo),
          al_cons(al_list(al_sym("ev-vec"), al_nth(int64_t{1}, fr), done, al_tail(todo)), rem),
          dead_gens,
          outer_gen,
          evst
        );
      }
    } else if (al_eq(tag, al_sym("ev-struct"))) {
      const auto done = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xaire_evac_finish(
          xaire_mk_struct(al_nth(int64_t{2}, fr), al_reverse(done)),
          rem,
          dead_gens,
          outer_gen,
          evst
        );
      } else {
        return xaire_evac_push(
          al_head(todo),
          al_cons(al_list(
            al_sym("ev-struct"),
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            done,
            al_tail(todo)
          ), rem),
          dead_gens,
          outer_gen,
          evst
        );
      }
    } else if (al_eq(tag, al_sym("ev-clo"))) {
      const auto done = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        const auto nclo = [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{1}, fr))) {
            return al_list(
              al_sym("xaire-clo"),
              al_nth(int64_t{2}, fr),
              al_reverse(done),
              al_sym("builtin")
            );
          } else {
            return xaire_mk_clo(al_nth(int64_t{2}, fr), al_reverse(done));
          }
        }();
        return xaire_evac_finish(nclo, rem, dead_gens, outer_gen, evst);
      } else {
        return xaire_evac_push(
          al_head(todo),
          al_cons(al_list(
            al_sym("ev-clo"),
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            done,
            al_tail(todo)
          ), rem),
          dead_gens,
          outer_gen,
          evst
        );
      }
    } else if (al_eq(tag, al_sym("ev-fut"))) {
      return xaire_evac_finish(xaire_mk_fut(val), rem, dead_gens, outer_gen, evst);
    } else if (al_eq(tag, al_sym("ev-map-k"))) {
      const auto cur_pair = al_nth(int64_t{1}, fr);
      return xaire_evac_push(
        al_tail(cur_pair),
        al_cons(al_list(al_sym("ev-map-v"), val, al_nth(int64_t{2}, fr), al_nth(int64_t{3}, fr)), rem),
        dead_gens,
        outer_gen,
        evst
      );
    } else if (al_eq(tag, al_sym("ev-map-v"))) {
      const auto done = al_cons(al_cons(al_nth(int64_t{1}, fr), val), al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xaire_evac_finish(map_from_pairs(al_reverse(done)), rem, dead_gens, outer_gen, evst);
      } else {
        return xaire_evac_push(
          al_head(al_head(todo)),
          al_cons(al_list(al_sym("ev-map-k"), al_head(todo), al_tail(todo), done), rem),
          dead_gens,
          outer_gen,
          evst
        );
      }
    } else {
      return xaire_evac_finish(val, rem, dead_gens, outer_gen, evst);
    }
  }
}

/// Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting.
template <typename Kt = AlVal, typename Vt = AlVal>
[[nodiscard]] XaaePairList<Kt, Vt> xaire_evac_map_pairs(std::vector<Kt> ks, std::unordered_map<Kt, Vt> m, XaaePairList<Kt, Vt> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xaire_evac_map_pairs(al_tail(ks), m, al_cons(al_cons(k, al_get(m, k)), acc));
  }
}

/// Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_evac_push(AlVal v, XaaeAnyList stk, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst) {
  if (xaire_tag_head_p(v, al_sym("xaire-aobj"))) {
    const auto gen = al_nth(int64_t{1}, v);
    const auto pl = al_nth(int64_t{2}, v);
    if (al_has(dead_gens, gen)) {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "arena-use-after-free",
        al_cat("evacuate dead arena generation ", al_str(gen))
      ));
    } else if (gen > outer_gen) {
      return xaire_evac_push(
        pl,
        al_cons(al_list(al_sym("ev-aobj"), outer_gen), stk),
        dead_gens,
        outer_gen,
        evst
      );
    } else {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    }
  } else if (xaire_raw_p(v)) {
    return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
  } else if (xaire_tag_head_p(v, al_sym("xaire-href"))) {
    const auto addr = al_nth(int64_t{1}, v);
    const auto htag = al_nth(int64_t{2}, v);
    const auto agen = al_nth(int64_t{2}, evst);
    const auto g = al_get(agen, addr);
    if (al_is_int(g) && al_has(dead_gens, g)) {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "arena-use-after-free",
        al_cat("evacuate dead arena href 0x", xaire_to_hex(addr))
      ));
    } else if (al_is_int(g) && (g > outer_gen)) {
      const auto asize = al_nth(int64_t{3}, evst);
      const auto asz = al_map_get_or(asize, addr, int64_t{8});
      const auto hp = al_nth(int64_t{1}, evst);
      const auto nhp = (hp + asz);
      const auto agen1 = al_if((outer_gen > int64_t{0}), [&]() { return xaire_record_alloc_gen(agen, hp, int64_t{0}, asz, outer_gen); }, [&]() { return agen; });
      [[maybe_unused]] const auto _x_th_1 = asz;
      [[maybe_unused]] const auto _x_th_2 = al_put(asize, hp, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_list(al_nth(int64_t{0}, evst), nhp, agen1, _x_th_2);
      return xaire_evac_href_step(
        addr,
        hp,
        int64_t{0},
        asz,
        htag,
        stk,
        dead_gens,
        outer_gen,
        _x_th_3
      );
    } else {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    }
  } else if (xaire_tag_head_p(v, al_sym("xaire-clo"))) {
    const auto caps = al_nth(int64_t{2}, v);
    const auto is_bclo = (al_is_pair(al_tail(al_tail(al_tail(v)))) &&
      al_eq(al_nth(int64_t{3}, v), al_sym("builtin")));
    if (al_is_null(caps)) {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    } else {
      return xaire_evac_push(
        al_head(caps),
        al_cons(al_list(al_sym("ev-clo"), is_bclo, al_nth(int64_t{1}, v), nullptr, al_tail(caps)), stk),
        dead_gens,
        outer_gen,
        evst
      );
    }
  } else if (xaire_tag_head_p(v, al_sym("xaire-fut"))) {
    return xaire_evac_push(
      al_nth(int64_t{1}, v),
      al_cons(al_list(al_sym("ev-fut")), stk),
      dead_gens,
      outer_gen,
      evst
    );
  } else if (xaire_tag_head_p(v, al_sym("xaire-struct"))) {
    const auto fs = al_nth(int64_t{2}, v);
    if (al_is_null(fs)) {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    } else {
      return xaire_evac_push(
        al_head(fs),
        al_cons(al_list(al_sym("ev-struct"), int64_t{0}, al_nth(int64_t{1}, v), nullptr, al_tail(fs)), stk),
        dead_gens,
        outer_gen,
        evst
      );
    }
  } else if (al_is_pair(v)) {
    return xaire_evac_push(
      al_head(v),
      al_cons(al_list(al_sym("ev-cons-l"), int64_t{0}, al_tail(v)), stk),
      dead_gens,
      outer_gen,
      evst
    );
  } else if (al_is_vec(v)) {
    const auto xs = xaire_vec_to_list(v);
    if (al_list_empty(xs)) {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    } else {
      return xaire_evac_push(
        al_head(xs),
        al_cons(al_list(al_sym("ev-vec"), int64_t{0}, nullptr, al_tail(xs)), stk),
        dead_gens,
        outer_gen,
        evst
      );
    }
  } else if (al_is_map(v)) {
    const auto ks = al_map_keys(v);
    if (al_list_empty(ks)) {
      return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
    } else {
      const auto kvs = xaire_evac_map_pairs(ks, v, nullptr);
      return xaire_evac_push(
        al_head(al_head(kvs)),
        al_cons(al_list(al_sym("ev-map-k"), al_head(kvs), al_tail(kvs), nullptr), stk),
        dead_gens,
        outer_gen,
        evst
      );
    }
  } else {
    return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst);
  }
}

/// Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_evacuate_list(XaaeAnyList vals, XaaeGenSet dead_gens, int64_t outer_gen, XaaeAnyList evst, XaaeAnyList acc) {
  if (al_list_empty(vals)) {
    return std::make_tuple(true, al_cons(al_reverse(acc), evst));
  } else {
    const auto [ok, res] = xaire_evac_push(al_head(vals), {}, dead_gens, outer_gen, evst);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, res);
    } else {
      return xaire_evacuate_list(
        al_tail(vals),
        dead_gens,
        outer_gen,
        al_tail(res),
        al_cons(al_head(res), acc)
      );
    }
  }
}

/// Canonical formatter (tail-recursive explicit stack)
/// Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
[[nodiscard]] std::string xaire_fmt_f64(double x) {
  if (xaire_f64_nan_p(x)) {
    return "nan";
  } else if (x == xaire_f64_inf()) {
    return "inf";
  } else if (x == xaire_f64_ninf()) {
    return "-inf";
  } else {
    return al_str(x);
  }
}

/// Joins a list of strings with a separator string using tail-recursive accumulation.
[[nodiscard]] std::string xaire_fmt_list_join(XaaeStrList xs, std::string sep, XaaeStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto nxt = al_tail(xs);
    if (al_list_empty(nxt)) {
      return al_bytes_concat(al_reverse(al_cons(al_head(xs), acc)));
    } else {
      return xaire_fmt_list_join(nxt, sep, al_cons(sep, al_cons(al_head(xs), acc)));
    }
  }
}

/// Schedules reversed map key:value entries onto the explicit formatter stack.
[[nodiscard]] XaaeFmtStk xaire_push_map_fmt_rev(XaaePairList<AlVal, AlVal> rkvs, XaaeFmtStk stk) {
  if (al_is_null(rkvs)) {
    return stk;
  } else {
    const auto kv = al_head(rkvs);
    const auto nxt = al_tail(rkvs);
    const auto s1 = al_cons(al_cons(int64_t{1}, al_head(kv)), al_cons(al_cons(int64_t{0}, ":"), al_cons(al_cons(int64_t{1}, al_tail(kv)), stk)));
    if (al_is_null(nxt)) {
      return s1;
    } else {
      return xaire_push_map_fmt_rev(nxt, al_cons(al_cons(int64_t{0}, " "), s1));
    }
  }
}

/// Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting.
[[nodiscard]] XaaeAnyList xaire_fmt_vec_elems(std::string ety, XaaeAnyList elems, XaaeAnyList acc) {
  if (al_list_empty(elems)) {
    return al_reverse(acc);
  } else {
    const auto el = al_head(elems);
    return xaire_fmt_vec_elems(
      ety,
      al_tail(elems),
      al_cons([&]() -> AlVal {
        if (al_equal(ety, "f64")) {
          return xaire_bits_to_f64(el);
        } else if (al_equal(ety, "f32")) {
          return xaire_bits32_to_f64(el);
        } else {
          return el;
        }
      }(), acc)
    );
  }
}

/// Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps.
[[nodiscard]] std::string xaire_fmt_loop(XaaeFmtStk stk, XaaeStrList out) {
  if (al_list_empty(stk)) {
    return al_bytes_concat(al_reverse(out));
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    const auto item = al_tail(top);
    if (tag == int64_t{0}) {
      return xaire_fmt_loop(rem, al_cons(item, out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-aobj"))) {
      return xaire_fmt_loop(al_cons(al_cons(int64_t{1}, al_nth(int64_t{2}, item)), rem), out);
    } else if (xaire_tag_head_p(item, al_sym("xaire-i64"))) {
      return xaire_fmt_loop(rem, al_cons(al_str(al_nth(int64_t{1}, item)), out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-f64"))) {
      return xaire_fmt_loop(rem, al_cons(xaire_fmt_f64(al_nth(int64_t{1}, item)), out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-b1"))) {
      return xaire_fmt_loop(rem, al_cons((al_truthy(al_nth(int64_t{1}, item)) ? "t" : "nil"), out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-ptr"))) {
      return xaire_fmt_loop(
        rem,
        al_cons(al_cat("#<ptr 0x", al_cat(xaire_to_hex(al_nth(int64_t{1}, item)), ">")), out)
      );
    } else if (xaire_tag_head_p(item, al_sym("xaire-href"))) {
      return xaire_fmt_loop(
        rem,
        al_cons(al_cat("#<href 0x", al_cat(xaire_to_hex((al_nth(int64_t{1}, item) + al_nth(int64_t{2}, item))), ">")), out)
      );
    } else if (xaire_tag_head_p(item, al_sym("xaire-clo"))) {
      return xaire_fmt_loop(
        rem,
        al_cons(al_cat("#<closure ", al_cat(al_nth(int64_t{1}, item), ">")), out)
      );
    } else if (xaire_tag_head_p(item, al_sym("xaire-fut"))) {
      return xaire_fmt_loop(rem, al_cons("#<future>", out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-hamt-fallback"))) {
      return xaire_fmt_loop(rem, al_cons("#<hamt-fallback>", out));
    } else if (xaire_tag_head_p(item, al_sym("xaire-struct"))) {
      const auto fs = al_nth(int64_t{2}, item);
      return xaire_fmt_loop(
        xaire_push_sep_items(fs, al_cons(al_cons(int64_t{0}, ">"), rem)),
        al_cons(al_cat("#<struct ", al_cat(al_nth(int64_t{1}, item), " ")), out)
      );
    } else if (xaire_tag_head_p(item, al_sym("xaire-vec"))) {
      const auto es = xaire_fmt_vec_elems(al_nth(int64_t{1}, item), al_nth(int64_t{2}, item), {});
      return xaire_fmt_loop(
        xaire_push_sep_items(es, al_cons(al_cons(int64_t{0}, ")"), rem)),
        al_cons("#(", out)
      );
    } else if (al_is_pair(item)) {
      const auto col = xaire_collect_pair(item, {});
      if (al_is_null(al_tail(col)) && xaire_quote_form_rev_p(al_head(col))) {
        return xaire_fmt_loop(
          al_cons(al_cons(int64_t{1}, al_head(al_head(col))), rem),
          al_cons("'", out)
        );
      } else {
        return xaire_fmt_loop(
          xaire_push_sep_items(
            al_reverse(al_head(col)),
            al_if(al_is_null(al_tail(col)), [&]() { return al_cons(al_cons(int64_t{0}, ")"), rem); }, [&]() { return al_cons(al_cons(int64_t{0}, " . "), al_cons(al_cons(int64_t{1}, al_tail(col)), al_cons(al_cons(int64_t{0}, ")"), rem))); })
          ),
          al_cons("(", out)
        );
      }
    } else if (al_is_vec(item)) {
      const auto es = xaire_vec_to_list(item);
      return xaire_fmt_loop(
        xaire_push_sep_items(es, al_cons(al_cons(int64_t{0}, ")"), rem)),
        al_cons("#(", out)
      );
    } else if (al_is_map(item)) {
      const auto ks = al_map_keys(item);
      if (al_list_empty(ks)) {
        return xaire_fmt_loop(rem, al_cons("#{}", out));
      } else {
        const auto kvs = xaire_map_plain_pairs(item);
        return xaire_fmt_loop(
          xaire_push_map_fmt_rev(al_reverse(kvs), al_cons(al_cons(int64_t{0}, "}"), rem)),
          al_cons("#{", out)
        );
      }
    } else if (al_is_f64(item)) {
      return xaire_fmt_loop(rem, al_cons(xaire_fmt_f64(item), out));
    } else {
      return xaire_fmt_loop(rem, al_cons(al_format_sexp(item), out));
    }
  }
}

/// True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`.
[[nodiscard]] bool xaire_quote_form_rev_p(XaaeAnyList ritems) {
  return (al_is_pair(ritems) &&
    al_is_pair(al_tail(ritems)) &&
    al_list_empty(al_tail(al_tail(ritems))) &&
    al_eq(al_head(al_tail(ritems)), al_sym("quote")));
}

/// Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail.
[[nodiscard]] std::pair<XaaeAnyList, AlVal> xaire_collect_pair(AlVal p, XaaeAnyList acc) {
  if (xaire_tag_head_p(p, al_sym("xaire-aobj"))) {
    return xaire_collect_pair(al_nth(int64_t{2}, p), acc);
  } else if (al_is_pair(p) && (!xaire_raw_p(p)) && (!xaire_special_val_p(p))) {
    return xaire_collect_pair(al_tail(p), al_cons(al_head(p), acc));
  } else {
    return std::pair<XaaeAnyList, AlVal>{acc, p};
  }
}

/// Pushes reversed items separated by space tokens onto the explicit formatter stack.
[[nodiscard]] XaaeFmtStk xaire_push_sep_items_rev(XaaeAnyList ritems, XaaeFmtStk stk) {
  if (al_list_empty(ritems)) {
    return stk;
  } else {
    const auto it = al_head(ritems);
    const auto nxt = al_tail(ritems);
    const auto s1 = al_cons(al_cons(int64_t{1}, it), stk);
    if (al_list_empty(nxt)) {
      return s1;
    } else {
      return xaire_push_sep_items_rev(nxt, al_cons(al_cons(int64_t{0}, " "), s1));
    }
  }
}

/// Schedules a sequence of values onto the formatter stack in forward order with space separators.
[[nodiscard]] XaaeFmtStk xaire_push_sep_items(XaaeAnyList items, XaaeFmtStk stk) {
  return xaire_push_sep_items_rev(al_reverse(items), stk);
}

/// Formats any interpreter runtime value into its canonical printable string representation.
[[nodiscard]] std::string xaire_format_val(AlVal v) {
  return xaire_fmt_loop(XaaeFmtStk{al_cons(int64_t{1}, v)}, {});
}

/// Kind info: (list kind-num tag)
[[nodiscard]] XaaeIntList xaire_kind_info(std::string name) {
  if (al_equal(name, "pair")) {
    return XaaeIntList{int64_t{8}, int64_t{1}};
  } else if (al_equal(name, "string")) {
    return XaaeIntList{int64_t{16}, int64_t{2}};
  } else if (al_equal(name, "symbol")) {
    return XaaeIntList{int64_t{24}, int64_t{3}};
  } else if (al_equal(name, "closure")) {
    return XaaeIntList{int64_t{32}, int64_t{4}};
  } else if (al_equal(name, "cell")) {
    return XaaeIntList{int64_t{40}, int64_t{5}};
  } else if (al_equal(name, "bigint")) {
    return XaaeIntList{int64_t{48}, int64_t{6}};
  } else if (al_equal(name, "f64-vec")) {
    return XaaeIntList{int64_t{56}, int64_t{5}};
  } else if (al_equal(name, "ext-bytes")) {
    return XaaeIntList{int64_t{64}, int64_t{5}};
  } else if (al_equal(name, "pid")) {
    return XaaeIntList{int64_t{72}, int64_t{5}};
  } else if (al_equal(name, "f32-vec")) {
    return XaaeIntList{int64_t{88}, int64_t{5}};
  } else if (al_equal(name, "vec")) {
    return XaaeIntList{int64_t{104}, int64_t{5}};
  } else if (al_equal(name, "raw-f64-struct")) {
    return XaaeIntList{int64_t{120}, int64_t{5}};
  } else if (al_equal(name, "i64-vec")) {
    return XaaeIntList{int64_t{136}, int64_t{5}};
  } else if (al_equal(name, "raw-i64-struct")) {
    return XaaeIntList{int64_t{152}, int64_t{5}};
  } else if (al_equal(name, "map")) {
    return XaaeIntList{int64_t{168}, int64_t{5}};
  } else if (al_equal(name, "future")) {
    return XaaeIntList{int64_t{176}, int64_t{5}};
  } else if (al_equal(name, "i32-vec")) {
    return XaaeIntList{int64_t{184}, int64_t{5}};
  } else if (al_equal(name, "slice")) {
    return XaaeIntList{int64_t{200}, int64_t{5}};
  } else if (al_equal(name, "strbuf")) {
    return XaaeIntList{int64_t{208}, int64_t{5}};
  } else if (al_equal(name, "f64")) {
    return XaaeIntList{int64_t{216}, int64_t{5}};
  } else if (al_equal(name, "hnode")) {
    return XaaeIntList{int64_t{232}, int64_t{5}};
  } else if (al_equal(name, "u8-vec")) {
    return XaaeIntList{int64_t{248}, int64_t{5}};
  } else {
    return {};
  }
}

/// Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI.
[[nodiscard]] XaaeAnyList xaire_tc_slot_info(std::string name) {
  if (al_equal(name, "base")) {
    return XaaeAnyList{int64_t{0}, nullptr};
  } else if (al_equal(name, "thread-kind")) {
    return XaaeAnyList{int64_t{8}, nullptr};
  } else if (al_equal(name, "nursery-start")) {
    return XaaeAnyList{int64_t{16}, nullptr};
  } else if (al_equal(name, "nursery-end")) {
    return XaaeAnyList{int64_t{24}, nullptr};
  } else if (al_equal(name, "nursery-size")) {
    return XaaeAnyList{int64_t{32}, nullptr};
  } else if (al_equal(name, "old-start")) {
    return XaaeAnyList{int64_t{40}, nullptr};
  } else if (al_equal(name, "old-end")) {
    return XaaeAnyList{int64_t{48}, nullptr};
  } else if (al_equal(name, "old-bump")) {
    return XaaeAnyList{int64_t{56}, nullptr};
  } else if (al_equal(name, "old-alt-start")) {
    return XaaeAnyList{int64_t{64}, nullptr};
  } else if (al_equal(name, "old-alt-end")) {
    return XaaeAnyList{int64_t{72}, nullptr};
  } else if (al_equal(name, "semi-size")) {
    return XaaeAnyList{int64_t{80}, nullptr};
  } else if (al_equal(name, "is-major")) {
    return XaaeAnyList{int64_t{96}, nullptr};
  } else if (al_equal(name, "weak-sym-head")) {
    return XaaeAnyList{int64_t{104}, nullptr};
  } else if (al_equal(name, "weak-sym-dirty")) {
    return XaaeAnyList{int64_t{112}, nullptr};
  } else if (al_equal(name, "remset-buf")) {
    return XaaeAnyList{int64_t{120}, nullptr};
  } else if (al_equal(name, "remset-count")) {
    return XaaeAnyList{int64_t{128}, nullptr};
  } else if (al_equal(name, "remset-cap")) {
    return XaaeAnyList{int64_t{136}, nullptr};
  } else if (al_equal(name, "gc-minor-cnt")) {
    return XaaeAnyList{int64_t{144}, nullptr};
  } else if (al_equal(name, "gc-major-cnt")) {
    return XaaeAnyList{int64_t{152}, nullptr};
  } else if (al_equal(name, "gc-bytes-alloc")) {
    return XaaeAnyList{int64_t{160}, nullptr};
  } else if (al_equal(name, "gc-bytes-live")) {
    return XaaeAnyList{int64_t{168}, nullptr};
  } else if (al_equal(name, "extra-argc")) {
    return XaaeAnyList{int64_t{200}, nullptr};
  } else if (al_equal(name, "catch-top")) {
    return XaaeAnyList{int64_t{208}, nullptr};
  } else if (al_equal(name, "mv-count")) {
    return XaaeAnyList{int64_t{216}, nullptr};
  } else if (al_equal(name, "mv-marker")) {
    return XaaeAnyList{int64_t{224}, nullptr};
  } else if (al_equal(name, "mv-roots")) {
    return XaaeAnyList{int64_t{232}, true};
  } else if (al_equal(name, "non-main")) {
    return XaaeAnyList{int64_t{272}, nullptr};
  } else if (al_equal(name, "jit-roots")) {
    return XaaeAnyList{int64_t{280}, true};
  } else if (al_equal(name, "sandbox")) {
    return XaaeAnyList{int64_t{320}, nullptr};
  } else if (al_equal(name, "jit-chain")) {
    return XaaeAnyList{int64_t{400}, true};
  } else if (al_equal(name, "equal-depth")) {
    return XaaeAnyList{int64_t{440}, nullptr};
  } else if (al_equal(name, "fmt-depth")) {
    return XaaeAnyList{int64_t{448}, nullptr};
  } else if (al_equal(name, "caps-mask")) {
    return XaaeAnyList{int64_t{496}, nullptr};
  } else if (al_equal(name, "stack-limit")) {
    return XaaeAnyList{int64_t{504}, nullptr};
  } else if (al_equal(name, "extra-args")) {
    return XaaeAnyList{int64_t{512}, true};
  } else if (al_equal(name, "catch-records")) {
    return XaaeAnyList{int64_t{8704}, nullptr};
  } else if (al_equal(name, "arena-stack")) {
    return XaaeAnyList{int64_t{63424}, nullptr};
  } else if (al_equal(name, "sb-stack-limit")) {
    return XaaeAnyList{int64_t{65472}, nullptr};
  } else if (al_equal(name, "root-stash")) {
    return XaaeAnyList{int64_t{65480}, true};
  } else if (al_equal(name, "arena-base")) {
    return XaaeAnyList{int64_t{65488}, nullptr};
  } else if (al_equal(name, "arena-depth")) {
    return XaaeAnyList{int64_t{65496}, nullptr};
  } else if (al_equal(name, "arena-epoch")) {
    return XaaeAnyList{int64_t{70112}, nullptr};
  } else if (al_equal(name, "arena-epoch-gen")) {
    return XaaeAnyList{int64_t{70120}, nullptr};
  } else if (al_equal(name, "arena-epochs")) {
    return XaaeAnyList{int64_t{72192}, nullptr};
  } else if (al_equal(name, "errbuf")) {
    return XaaeAnyList{int64_t{65536}, nullptr};
  } else if (al_equal(name, "efw")) {
    return XaaeAnyList{int64_t{66560}, nullptr};
  } else if (al_equal(name, "ffi-saved-hp")) {
    return XaaeAnyList{int64_t{70016}, nullptr};
  } else if (al_equal(name, "ffi-saved-hl")) {
    return XaaeAnyList{int64_t{70024}, nullptr};
  } else if (al_equal(name, "ffi-host-gs")) {
    return XaaeAnyList{int64_t{70032}, nullptr};
  } else if (al_equal(name, "ffi-depth")) {
    return XaaeAnyList{int64_t{70040}, nullptr};
  } else if (al_equal(name, "ffi-last-err")) {
    return XaaeAnyList{int64_t{70048}, nullptr};
  } else if (al_equal(name, "ffi-saved-fp")) {
    return XaaeAnyList{int64_t{70056}, nullptr};
  } else if (al_equal(name, "ffi-cleanup-top")) {
    return XaaeAnyList{int64_t{70064}, nullptr};
  } else if (al_equal(name, "ffi-tramp-prev")) {
    return XaaeAnyList{int64_t{70072}, nullptr};
  } else {
    return {};
  }
}

/// Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store.
[[nodiscard]] int64_t xaire_tc_slot_qwords(std::string name) {
  if (al_equal(name, "mv-roots")) {
    return int64_t{4};
  } else if (al_equal(name, "extra-args")) {
    return int64_t{1024};
  } else if (al_equal(name, "jit-roots")) {
    return int64_t{2};
  } else if (al_equal(name, "sandbox")) {
    return int64_t{10};
  } else if (al_equal(name, "catch-records")) {
    return int64_t{6836};
  } else if (al_equal(name, "arena-stack")) {
    return int64_t{256};
  } else if (al_equal(name, "arena-epochs")) {
    return int64_t{64};
  } else if (al_equal(name, "errbuf")) {
    return int64_t{128};
  } else if (al_equal(name, "efw")) {
    return int64_t{8};
  } else if (!al_list_empty(xaire_tc_slot_info(name))) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_val_tag(AlVal v, XaaeGenSet dead_gens, [[maybe_unused]] XaaeMemMap mem) {
  const auto [ok, dv] = xaire_deref(v, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else {
    return std::make_tuple(true, [&]() -> AlVal {
      if (xaire_raw_p(dv)) {
        return int64_t{-1};
      } else if (xaire_tag_head_p(dv, al_sym("xaire-href"))) {
        return al_nth(int64_t{2}, dv);
      } else if (xaire_fixnum_p(dv)) {
        return int64_t{0};
      } else if (al_is_int(dv)) {
        return int64_t{6};
      } else if (al_is_null(dv)) {
        return int64_t{7};
      } else if (al_is_str(dv)) {
        return int64_t{2};
      } else if (al_is_sym(dv)) {
        return int64_t{3};
      } else if (xaire_tag_head_p(dv, al_sym("xaire-clo"))) {
        return int64_t{4};
      } else if (xaire_tag_head_p(dv, al_sym("xaire-fut"))) {
        return int64_t{5};
      } else if (xaire_tag_head_p(dv, al_sym("xaire-struct"))) {
        return int64_t{5};
      } else if (xaire_tag_head_p(dv, al_sym("xaire-hamt-fallback"))) {
        return int64_t{5};
      } else if (al_is_pair(dv)) {
        return int64_t{1};
      } else if (al_is_vec(dv) ||
        al_is_map(dv) ||
        al_is_f64(dv) ||
        al_is_vec(dv) ||
        al_is_vec(dv) ||
        al_is_vec(dv) ||
        al_is_vec(dv) ||
        al_is_vec(dv) ||
        al_truthy(slicep(dv)) ||
        al_truthy(strbufp(dv)) ||
        al_is_pid(dv) ||
        al_is_future(dv)) {
        return int64_t{5};
      } else {
        return int64_t{-1};
      }
    }());
  }
}

/// Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address.
[[nodiscard]] AlVal xaire_href_hdr_kind(AlVal addr, XaaeMemMap mem) {
  const auto w = al_get(mem, addr);
  if (al_is_null(w)) {
    return nullptr;
  } else if (xaire_tag_head_p(w, al_sym("wraw"))) {
    return (al_mod(al_nth(int64_t{1}, w), int64_t{256}) & int64_t{248});
  } else if (al_is_int(w)) {
    return (al_mod(w, int64_t{256}) & int64_t{248});
  } else {
    return nullptr;
  }
}

/// Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds.
[[nodiscard]] bool xaire_guard_kind_p(AlVal k) {
  return (al_is_str(k) &&
    ((!al_list_empty(xaire_kind_info(k))) ||
      al_equal(k, "fix") ||
      al_equal(k, "nil") ||
      al_equal(k, "number") ||
      al_equal(k, "list")));
}

/// Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_val_is_kind_p(AlVal v, std::string kname, XaaeGenSet dead_gens, XaaeMemMap mem) {
  const auto [ok, dv] = xaire_deref(v, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_equal(kname, "fix")) {
    return std::make_tuple(true, xaire_fixnum_p(dv));
  } else if (al_equal(kname, "nil")) {
    return std::make_tuple(true, al_is_null(dv));
  } else if (al_equal(kname, "number")) {
    return std::make_tuple(true, [&]() -> AlVal {
      if (xaire_tag_head_p(dv, al_sym("xaire-href"))) {
        const auto tg = al_nth(int64_t{2}, dv);
        const auto hk = xaire_href_hdr_kind(al_nth(int64_t{1}, dv), mem);
        return ((tg == int64_t{6}) || ((tg == int64_t{5}) && al_is_int(hk) && (hk == int64_t{216})));
      } else {
        return (al_is_int(dv) || al_is_f64(dv));
      }
    }());
  } else if (al_equal(kname, "list")) {
    return std::make_tuple(true, [&]() -> AlVal {
      if (xaire_tag_head_p(dv, al_sym("xaire-href"))) {
        return (al_nth(int64_t{2}, dv) == int64_t{1});
      } else {
        return (al_is_null(dv) || (al_is_pair(dv) && (!xaire_raw_p(dv)) && (!xaire_special_val_p(dv))));
      }
    }());
  } else if (xaire_tag_head_p(dv, al_sym("xaire-href"))) {
    const auto ki = xaire_kind_info(kname);
    const auto addr = al_nth(int64_t{1}, dv);
    const auto tg = al_nth(int64_t{2}, dv);
    const auto hk = xaire_href_hdr_kind(addr, mem);
    return std::make_tuple(true, [&]() -> AlVal {
      if (al_equal(kname, "vec")) {
        return ((tg == int64_t{5}) &&
          al_is_int(hk) &&
          ((hk == int64_t{104}) || (hk == int64_t{120}) || (hk == int64_t{152})));
      } else {
        return ((!al_list_empty(ki)) &&
          (tg == al_nth(int64_t{1}, ki)) &&
          al_is_int(hk) &&
          (hk == al_nth(int64_t{0}, ki)));
      }
    }());
  } else {
    return std::make_tuple(true, [&]() -> AlVal {
      if (xaire_raw_p(dv)) {
        return nullptr;
      } else if (al_equal(kname, "pair")) {
        return (al_is_pair(dv) && (!xaire_special_val_p(dv)));
      } else if (al_equal(kname, "string")) {
        return al_is_str(dv);
      } else if (al_equal(kname, "symbol")) {
        return ((!al_is_null(dv)) && al_is_sym(dv));
      } else if (al_equal(kname, "closure")) {
        return xaire_tag_head_p(dv, al_sym("xaire-clo"));
      } else if (al_equal(kname, "bigint")) {
        return (al_is_int(dv) && (!xaire_fixnum_p(dv)));
      } else if (al_equal(kname, "f64-vec")) {
        return al_is_vec(dv);
      } else if (al_equal(kname, "pid")) {
        return al_is_pid(dv);
      } else if (al_equal(kname, "f32-vec")) {
        return al_is_vec(dv);
      } else if (al_equal(kname, "vec")) {
        return al_or(
          al_is_vec(dv),
          [&]() -> AlVal {
            return (xaire_tag_head_p(dv, al_sym("xaire-struct")) &&
              (al_equal(al_nth(int64_t{1}, dv), "vec") ||
                al_equal(al_nth(int64_t{1}, dv), "raw-f64-struct") ||
                al_equal(al_nth(int64_t{1}, dv), "raw-i64-struct")));
          }
        );
      } else if (al_equal(kname, "raw-f64-struct")) {
        return (xaire_tag_head_p(dv, al_sym("xaire-struct")) &&
          al_equal(al_nth(int64_t{1}, dv), "raw-f64-struct"));
      } else if (al_equal(kname, "i64-vec")) {
        return al_is_vec(dv);
      } else if (al_equal(kname, "raw-i64-struct")) {
        return (xaire_tag_head_p(dv, al_sym("xaire-struct")) &&
          al_equal(al_nth(int64_t{1}, dv), "raw-i64-struct"));
      } else if (al_equal(kname, "map")) {
        return al_is_map(dv);
      } else if (al_equal(kname, "future")) {
        return (al_is_future(dv) || xaire_tag_head_p(dv, al_sym("xaire-fut")));
      } else if (al_equal(kname, "i32-vec")) {
        return al_is_vec(dv);
      } else if (al_equal(kname, "slice")) {
        return slicep(dv);
      } else if (al_equal(kname, "strbuf")) {
        return strbufp(dv);
      } else if (al_equal(kname, "f64")) {
        return al_is_f64(dv);
      } else if (al_equal(kname, "u8-vec")) {
        return al_is_vec(dv);
      } else if (al_equal(kname, "cell")) {
        return (xaire_tag_head_p(dv, al_sym("xaire-struct")) && al_equal(al_nth(int64_t{1}, dv), "cell"));
      } else if (al_equal(kname, "hnode")) {
        return (xaire_tag_head_p(dv, al_sym("xaire-struct")) && al_equal(al_nth(int64_t{1}, dv), "hnode"));
      } else if (al_equal(kname, "ext-bytes")) {
        return (xaire_tag_head_p(dv, al_sym("xaire-struct")) &&
          al_equal(al_nth(int64_t{1}, dv), "ext-bytes"));
      } else {
        return nullptr;
      }
    }());
  }
}

/// Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_val_len(AlVal v, XaaeGenSet dead_gens, XaaeMemMap mem) {
  const auto [ok, dv] = xaire_deref(v, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_str(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_map(dv)) {
    return std::make_tuple(true, xaire_map_count(dv));
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_is_vec(dv)) {
    return std::make_tuple(true, al_len(dv));
  } else if (al_truthy(slicep(dv))) {
    return std::make_tuple(true, al_len(dv));
  } else if (xaire_tag_head_p(dv, al_sym("xaire-struct"))) {
    return std::make_tuple(true, xaire_list_len(al_nth(int64_t{2}, dv)));
  } else if (xaire_tag_head_p(dv, al_sym("xaire-href")) && (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, dv);
    const auto htag = al_nth(int64_t{2}, dv);
    if (htag == int64_t{1}) {
      const auto [okl, rlen] = xaire_rt_list_length(dv, dead_gens, mem, int64_t{0});
      if (al_is_null(okl)) {
        return std::make_tuple(nullptr, rlen);
      } else {
        return std::make_tuple(true, al_head(rlen));
      }
    } else if (htag == int64_t{5}) {
      const auto hk = xaire_href_hdr_kind(addr, mem);
      if (al_equal(hk, int64_t{104}) ||
        al_equal(hk, int64_t{168}) ||
        al_equal(hk, int64_t{56}) ||
        al_equal(hk, int64_t{88}) ||
        al_equal(hk, int64_t{136}) ||
        al_equal(hk, int64_t{184}) ||
        al_equal(hk, int64_t{248})) {
        return std::make_tuple(true, xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64")));
      } else if (al_equal(hk, int64_t{120}) || al_equal(hk, int64_t{152})) {
        return std::make_tuple(true, al_div((xaire_href_totb(addr, mem) - int64_t{8}), int64_t{8}));
      } else if (al_equal(hk, int64_t{200})) {
        return std::make_tuple(true, xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{24}), "i64")));
      } else {
        return std::make_tuple(true, nullptr);
      }
    } else {
      return std::make_tuple(true, nullptr);
    }
  } else if (al_is_pair(dv) && (!xaire_raw_p(dv)) && (!xaire_special_val_p(dv))) {
    return xaire_list_len_deref(dv, dead_gens, int64_t{0});
  } else if (al_is_null(dv)) {
    return std::make_tuple(true, int64_t{0});
  } else {
    return std::make_tuple(true, nullptr);
  }
}

/// Marks an unbound SSA slot without confusing it with a bound AIR nil value.
[[nodiscard]] AlVal xaire_missing_operand() {
  return nullptr;
}

/// Looks up an SSA variable by name in the register-file vector via its slot-map at index 1.
[[nodiscard]] AlVal xaire_env_get_by_name(XaaeEnvMap env, std::string nm) {
  if (al_is_vec(env)) {
    const auto sl = al_map_get_or(al_at_c<1>(env), nm, int64_t{-1});
    if (sl >= int64_t{2}) {
      return al_at(env, sl);
    } else {
      return xaire_missing_operand;
    }
  } else {
    return al_map_get_or(env, nm, xaire_missing_operand);
  }
}

/// Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_fact(AlVal v, AlVal fact, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  const auto [ok0, dv] = xaire_deref(v, dead_gens);
  if (al_is_null(ok0)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_str(fact)) {
    if (al_equal(fact, "fix")) {
      if (xaire_fixnum_p(dv)) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(nullptr, al_list(al_sym("fact-fail"), al_cat(ctx, ": expected fix, got ", xaire_format_val(v))));
      }
    } else if (al_equal(fact, "nonzero")) {
      const auto nv = xaire_unwrap_strict_int(dv);
      const auto fv = xaire_unwrap_f64(dv);
      if (al_is_int(nv)) {
        if (!(nv == int64_t{0})) {
          return std::make_tuple(true, nullptr);
        } else {
          return std::make_tuple(nullptr, al_list(al_sym("fact-fail"), al_cat(ctx, ": expected nonzero, got 0")));
        }
      } else if (al_is_f64(fv)) {
        if (!(fv == al_f64(int64_t{0}))) {
          return std::make_tuple(true, nullptr);
        } else {
          return std::make_tuple(nullptr, al_list(al_sym("fact-fail"), al_cat(ctx, ": expected nonzero f64, got 0.0")));
        }
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": nonzero on non-numeric ", xaire_format_val(v))
        ));
      }
    } else {
      return std::make_tuple(true, nullptr);
    }
  } else if (al_is_pair(fact)) {
    const auto hd = al_head(fact);
    if (al_equal(hd, "kind")) {
      const auto k = al_nth(int64_t{1}, fact);
      const auto [ok, res] = xaire_val_is_kind_p(dv, k, dead_gens, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, res);
      } else if (al_truthy(res)) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": expected (kind ", al_cat(k, al_cat("), got ", xaire_format_val(v))))
        ));
      }
    } else if (al_equal(hd, "tag")) {
      const auto tg = al_nth(int64_t{1}, fact);
      const auto [ok, actual] = xaire_val_tag(dv, dead_gens, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, actual);
      } else if (actual == tg) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": expected (tag ", al_cat(al_str(tg), al_cat("), got tag ", al_str(actual))))
        ));
      }
    } else if (al_equal(hd, "range")) {
      const auto lo = al_nth(int64_t{1}, fact);
      const auto hi = al_nth(int64_t{2}, fact);
      const auto nv = xaire_unwrap_strict_int(dv);
      if (al_is_int(nv) && (nv >= lo) && (nv <= hi)) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": expected (range ", al_cat(al_str(lo), al_cat(" ", al_cat(al_str(hi), al_cat("), got ", xaire_format_val(v))))))
        ));
      }
    } else if (al_equal(hd, "len-of")) {
      const auto tname = al_nth(int64_t{1}, fact);
      const auto nv = xaire_unwrap_strict_int(dv);
      const auto tv = xaire_env_get_by_name(env, tname);
      if (al_eq(tv, xaire_missing_operand)) {
        return std::make_tuple(nullptr, al_list(al_sym("fact-fail"), al_cat(ctx, ": len-of target not in scope: ", tname)));
      } else {
        const auto [ok, tlen] = xaire_val_len(tv, dead_gens, mem);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, tlen);
        } else if (al_is_int(nv) && al_is_int(tlen) && (nv == tlen)) {
          return std::make_tuple(true, nullptr);
        } else {
          return std::make_tuple(nullptr, al_list(
            al_sym("fact-fail"),
            al_cat(ctx, ": expected (len-of ", al_cat(tname, al_cat(")=", al_cat(al_str(tlen), al_cat(", got ", xaire_format_val(v))))))
          ));
        }
      }
    } else if (al_equal(hd, "len-is")) {
      const auto k = al_nth(int64_t{1}, fact);
      const auto [ok, l] = xaire_val_len(v, dead_gens, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, l);
      } else if (al_is_int(l) && (l == k)) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": expected (len-is ", al_cat(al_str(k), al_cat("), got ", al_str(l))))
        ));
      }
    } else if (al_equal(hd, "len-class")) {
      return std::make_tuple(true, nullptr);
    } else if (al_equal(hd, "len-lin")) {
      return xaire_check_len_lin(v, fact, env, dead_gens, mem, ctx);
    } else if (al_equal(hd, "shape")) {
      return xaire_check_shape(dv, al_str(al_nth(int64_t{1}, fact)), ctx);
    } else {
      return std::make_tuple(true, nullptr);
    }
  } else {
    return std::make_tuple(true, nullptr);
  }
}

/// Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_len_lin_rhs(AlVal ts, AlVal acc, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  if (al_is_null(ts)) {
    return std::make_tuple(true, acc);
  } else {
    const auto pn = al_str(al_nth(int64_t{1}, al_head(ts)));
    const auto pv = xaire_env_get_by_name(env, pn);
    if (al_eq(pv, xaire_missing_operand)) {
      return std::make_tuple(nullptr, al_list(al_sym("fact-fail"), al_cat(ctx, ": len-lin peer not in scope: ", pn)));
    } else {
      const auto [ok, l] = xaire_val_len(pv, dead_gens, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, l);
      } else if (!al_is_int(l)) {
        return std::make_tuple(nullptr, al_list(
          al_sym("fact-fail"),
          al_cat(ctx, ": len-lin peer ", al_cat(pn, " has no length"))
        ));
      } else {
        return xaire_len_lin_rhs(
          al_tail(ts),
          (acc + (al_nth(int64_t{0}, al_head(ts)) * l)),
          env,
          dead_gens,
          mem,
          ctx
        );
      }
    }
  }
}

/// Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_len_lin(AlVal v, AlVal fact, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  const auto [ok, l] = xaire_val_len(v, dead_gens, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, l);
  } else {
    const auto [okr, rhs] = xaire_len_lin_rhs(
      al_tail(al_tail(fact)),
      al_nth(int64_t{1}, fact),
      env,
      dead_gens,
      mem,
      ctx
    );
    if (al_is_null(okr)) {
      return std::make_tuple(nullptr, rhs);
    } else if (al_is_int(l) && (l == rhs)) {
      return std::make_tuple(true, nullptr);
    } else {
      return std::make_tuple(nullptr, al_list(
        al_sym("fact-fail"),
        al_cat(ctx, ": expected len-lin length ", al_cat(al_str(rhs), al_cat(", got ", al_str(l))))
      ));
    }
  }
}

/// Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_shape(AlVal dv, std::string nm, std::string ctx) {
  const auto ok = [&]() -> AlVal {
    if (xaire_tag_head_p(dv, al_sym("xaire-struct"))) {
      return al_equal(al_str(al_nth(int64_t{1}, dv)), nm);
    } else if (al_is_vec(dv) && (al_len(dv) > int64_t{0})) {
      const auto s0 = al_str(al_at_c<0>(dv));
      return (al_equal(s0, nm) || al_equal(s0, al_cat("__struct_", nm)));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(ok)) {
    return std::make_tuple(true, nullptr);
  } else {
    return std::make_tuple(nullptr, al_list(
      al_sym("fact-fail"),
      al_cat(ctx, ": expected (shape ", al_cat(nm, al_cat("), got ", xaire_format_val(dv))))
    ));
  }
}

/// Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_facts_list(AlVal v, XaaeAnyList facts, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  if (al_list_empty(facts)) {
    return std::make_tuple(true, nullptr);
  } else {
    const auto [ok, err] = xaire_check_fact(v, al_head(facts), env, dead_gens, mem, ctx);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, err);
    } else {
      return xaire_check_facts_list(v, al_tail(facts), env, dead_gens, mem, ctx);
    }
  }
}

