// [Alien pure view (cpp) | 133 fns, 0 structs | 0 effectful]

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

/// List of AArch64 register names, labels, or symbol strings.
using XaBeA64StrList = std::vector<std::string>;

/// List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen.
using XaBeA64I64List = std::vector<int64_t>;

/// Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs.
using XaBeA64I64Pair = std::pair<int64_t, int64_t>;

/// Map from integer vreg or slot indices to 64-bit stack frame offsets.
using XaBeA64SlotMap = std::unordered_map<int64_t, int64_t>;

/// Association list pairing physical register names with saved stack offsets.
using XaBeA64RegOffList = std::vector<std::pair<std::string, int64_t>>;

/// List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping.
using XaBeA64RegPairList = std::vector<std::pair<int64_t, int64_t>>;

/// Generic association list mapping keys of type `k` to values of type `v`.
template <typename K = AlVal, typename V = AlVal>
using XaBeA64Alist = std::vector<std::pair<K, V>>;

[[nodiscard]] AlVal xa_be_a64_norm_qval_take(auto k, auto rem, auto valstk, auto acc);
[[nodiscard]] AlVal xa_be_a64_inst_word_g2(auto pc_vaddr, auto lbls, auto op, auto a1, auto a2, auto a3, auto a4);
[[nodiscard]] AlVal xa_be_a64_inst_word_g3(auto op, auto a1, auto a2, auto a3, auto a4);
[[nodiscard]] AlVal xa_be_a64_inst_word_pq(auto op, auto a1, auto a2, auto a3, auto a4);
[[nodiscard]] AlVal xa_be_a64_encode_bitmask(auto val);
[[nodiscard]] AlVal xa_be_a64_init_program_qs(auto cmod, auto sq, auto top_fn, auto fn_lbl_map);

/// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
/// ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
[[nodiscard]] AlVal xa_be_a64_fixnum_fits(auto n) {
  return ((n >= int64_t{-1152921504606846976LL}) && (n <= int64_t{1152921504606846975LL}));
}

/// Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]).
[[nodiscard]] AlVal xa_be_a64_i32_fits(auto n) {
  return ((n >= int64_t{-2147483648}) && (n <= int64_t{2147483647}));
}

/// Round a non-negative integer up to the next multiple of `align` (used for
/// 16B stack frames, 64KiB ELF segments, and static data object alignment).
[[nodiscard]] int64_t xa_be_a64_align_up(int64_t n, int64_t align) {
  if ((align <= int64_t{1}) || (n <= int64_t{0})) {
    if (n < int64_t{0}) {
      return int64_t{0};
    } else {
      return n;
    }
  } else {
    const auto rem = al_mod(n, align);
    if (al_equal(rem, int64_t{0})) {
      return n;
    } else {
      return (n + (align - rem));
    }
  }
}

/// Return the larger of two fixnums; used to compute peak frame staging slots.
[[nodiscard]] int64_t xa_be_a64_max2(int64_t a, int64_t b) {
  if (a >= b) {
    return a;
  } else {
    return b;
  }
}

/// Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol.
[[nodiscard]] AlVal xa_be_a64_op_sym(auto op) {
  if (al_is_sym(op)) {
    return op;
  } else if (al_is_str(op)) {
    return al_sym(op);
  } else {
    return al_sym(al_str(op));
  }
}

/// Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol.
[[nodiscard]] AlVal xa_be_a64_op_str(auto op) {
  if (al_is_str(op)) {
    return op;
  } else if (al_is_sym(op)) {
    return al_str(op);
  } else {
    return al_str(op);
  }
}

/// Structural list membership predicate used for forbidden-register filtering and selftests.
template <typename A = AlVal>
[[nodiscard]] bool xa_be_a64_in_list_p(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_be_a64_in_list_p(x, al_tail(xs));
  }
}

/// Tail-recursive helper concatenating diagnostic entries with "; " separators.
[[nodiscard]] AlVal xa_be_a64_join_errs_loop(auto errs, auto acc) {
  if (al_is_null(errs)) {
    return acc;
  } else if (al_is_pair(errs)) {
    const auto s = al_if(al_is_str(al_head(errs)), [&]() { return al_head(errs); }, [&]() { return al_format_sexp(al_head(errs)); });
    return xa_be_a64_join_errs_loop(
      al_tail(errs),
      al_if(al_equal(acc, ""), [&]() { return s; }, [&]() { return xa_cat3(acc, "; ", s); })
    );
  } else {
    if (al_is_str(errs)) {
      return errs;
    } else {
      return al_format_sexp(errs);
    }
  }
}

/// Format a list of verifier or IR-checker error values into a single message string.
[[nodiscard]] AlVal xa_be_a64_join_errs(auto errs) {
  return xa_be_a64_join_errs_loop(errs, "");
}

/// Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1.
[[nodiscard]] int64_t xa_be_a64_hex_digit(int64_t cc) {
  if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
    return al_fx_sub(cc, int64_t{48});
  } else if ((cc >= int64_t{97}) && (cc <= int64_t{102})) {
    return al_fx_add(int64_t{10}, al_fx_sub(cc, int64_t{97}));
  } else if ((cc >= int64_t{65}) && (cc <= int64_t{70})) {
    return al_fx_add(int64_t{10}, al_fx_sub(cc, int64_t{65}));
  } else {
    return int64_t{-1};
  }
}

/// Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
[[nodiscard]] AlVal xa_be_a64_parse_hex_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto d = xa_be_a64_hex_digit(al_at(s, i));
    if (d < int64_t{0}) {
      return acc;
    } else {
      return xa_be_a64_parse_hex_loop(s, al_fx_add(i, int64_t{1}), n, ((acc * int64_t{16}) + d));
    }
  }
}

/// Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64.
[[nodiscard]] AlVal xa_be_a64_u64_to_i64(auto u) {
  if (u > int64_t{9223372036854775807LL}) {
    return (u - al_big_int("18446744073709551616"));
  } else {
    return u;
  }
}

/// Parse a "0x..." float bit-pattern literal into a signed 64-bit integer.
[[nodiscard]] AlVal xa_be_a64_parse_hex_i64(auto s) {
  return xa_be_a64_u64_to_i64(xa_be_a64_parse_hex_loop(s, int64_t{2}, al_len(s), int64_t{0}));
}

/// Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings.
[[nodiscard]] AlVal xa_be_a64_float_special_bits(auto s) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "inf") || al_equal(low, "+inf")) {
    return int64_t{9218868437227405312LL};
  } else if (al_equal(low, "-inf")) {
    return int64_t{-4503599627370496LL};
  } else if (al_equal(low, "nan")) {
    return int64_t{9221120237041090560LL};
  } else {
    return nullptr;
  }
}

/// Push vector elements in reverse index order onto the quote-normalizer work stack.
[[nodiscard]] AlVal xa_be_a64_norm_qval_push_vec(auto v, auto i, auto n, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xa_be_a64_norm_qval_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      n,
      al_cons(al_list(al_sym("eval"), al_vec_ref(v, i)), stk)
    );
  }
}

/// Convert a compile-time map literal into an association list for quote initialization.
template <typename Tk = AlVal, typename Tv = AlVal>
[[nodiscard]] XaBeA64Alist<Tk, Tv> xa_be_a64_norm_qval_map_alist(std::vector<Tk> ks, std::unordered_map<Tk, Tv> m, XaBeA64Alist<Tk, Tv> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_be_a64_norm_qval_map_alist(al_tail(ks), m, al_cons(al_cons(k, al_get(m, k)), acc));
  }
}

/// Iterative stack machine rewriting nested vectors and maps in quoted AIR data
/// into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
[[nodiscard]] AlVal xa_be_a64_norm_qval_loop(auto stk, auto valstk) {
  if (al_is_null(stk)) {
    if (al_is_pair(valstk)) {
      return al_head(valstk);
    } else {
      return nullptr;
    }
  } else {
    const auto cmd = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(cmd);
    if (al_eq(tag, al_sym("eval"))) {
      const auto x = al_nth(int64_t{1}, cmd);
      if (al_is_map(x)) {
        const auto alist = xa_be_a64_norm_qval_map_alist(al_map_keys(x), x, nullptr);
        return xa_be_a64_norm_qval_loop(
          al_cons(al_list(al_sym("eval"), alist), al_cons(al_list(al_sym("mkmap")), rem)),
          valstk
        );
      } else if (al_is_vec(x)) {
        const auto n = al_len(x);
        return xa_be_a64_norm_qval_loop(
          xa_be_a64_norm_qval_push_vec(
            x,
            al_fx_sub(n, int64_t{1}),
            n,
            al_cons(al_list(al_sym("mkvec"), n), rem)
          ),
          valstk
        );
      } else if (al_is_pair(x)) {
        return xa_be_a64_norm_qval_loop(
          al_cons(al_list(al_sym("eval"), al_head(x)), al_cons(al_list(al_sym("eval"), al_tail(x)), al_cons(al_list(al_sym("mkcons")), rem))),
          valstk
        );
      } else {
        return xa_be_a64_norm_qval_loop(rem, al_cons(x, valstk));
      }
    } else if (al_eq(tag, al_sym("mkcons"))) {
      const auto d = al_head(valstk);
      const auto a = al_head(al_tail(valstk));
      return xa_be_a64_norm_qval_loop(rem, al_cons(al_cons(a, d), al_tail(al_tail(valstk))));
    } else if (al_eq(tag, al_sym("mkmap"))) {
      return xa_be_a64_norm_qval_loop(
        rem,
        al_cons(al_cons(al_sym("__xa_map_lit"), al_head(valstk)), al_tail(valstk))
      );
    } else if (al_eq(tag, al_sym("mkvec"))) {
      return xa_be_a64_norm_qval_take(al_nth(int64_t{1}, cmd), rem, valstk, nullptr);
    } else {
      return xa_be_a64_norm_qval_loop(rem, valstk);
    }
  }
}

/// Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list.
[[nodiscard]] AlVal xa_be_a64_norm_qval_take(auto k, auto rem, auto valstk, auto acc) {
  if (k <= int64_t{0}) {
    return xa_be_a64_norm_qval_loop(rem, al_cons(al_cons(al_sym("__xa_vec_lit"), acc), valstk));
  } else {
    return xa_be_a64_norm_qval_take(
      al_fx_sub(k, int64_t{1}),
      rem,
      al_tail(valstk),
      al_cons(al_head(valstk), acc)
    );
  }
}

/// Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it.
[[nodiscard]] AlVal xa_be_a64_norm_qval(auto x) {
  return xa_be_a64_norm_qval_loop(al_list(al_list(al_sym("eval"), x)), nullptr);
}

/// Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>".
[[nodiscard]] AlVal xa_be_a64_fn_lbl(auto fname, auto fn_lbl_map) {
  const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
  if (al_is_null(h)) {
    return al_cat("xfn_", fname);
  } else {
    return al_nth(int64_t{0}, h);
  }
}

/// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
/// builtin closures protected from user function-map overrides.
[[nodiscard]] AlVal xa_be_a64_clo_lbl(auto fname, auto fn_lbl_map) {
  if ((al_len(fname) >= int64_t{7}) &&
    al_equal(al_sub(fname, int64_t{0}, int64_t{7}), "__xa_b_")) {
    const auto bi = xa_builtin_info(al_sub(fname, int64_t{7}, al_len(fname)));
    if (!al_is_null(bi)) {
      return al_nth(int64_t{2}, bi);
    } else {
      return nullptr;
    }
  } else {
    const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
    if (!al_is_null(h)) {
      return al_nth(int64_t{1}, h);
    } else {
      const auto bi = xa_builtin_info(fname);
      if (!al_is_null(bi)) {
        return al_nth(int64_t{2}, bi);
      } else {
        return al_cat("xclo_", fname);
      }
    }
  }
}

/// Look up a compiled function's declared fixed arity in the label map, or -1.
[[nodiscard]] AlVal xa_be_a64_fn_arity(auto fname, auto fn_lbl_map) {
  const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
  if (al_is_null(h)) {
    return int64_t{-1};
  } else {
    return al_nth(int64_t{2}, h);
  }
}

/// Tail-recursively copy elements of a vector into a list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xa_be_a64_vec_to_list_loop(std::vector<A> v, int64_t i, int64_t n, std::vector<A> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_vec_to_list_loop(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(v, i), acc)
    );
  }
}

/// Convert a vector datum into a list (passing lists through unchanged) for data emission.
[[nodiscard]] AlVal xa_be_a64_vec_to_list(auto v) {
  if (al_is_vec(v)) {
    return xa_be_a64_vec_to_list_loop(v, int64_t{0}, al_len(v), {});
  } else {
    return v;
  }
}

/// Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15.
[[nodiscard]] AlVal xa_be_a64_cc_code(auto cc) {
  if (al_equal(cc, "eq") || al_equal(cc, "e")) {
    return int64_t{0};
  } else if (al_equal(cc, "ne")) {
    return int64_t{1};
  } else if (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) {
    return int64_t{2};
  } else if (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) {
    return int64_t{3};
  } else if (al_equal(cc, "mi") || al_equal(cc, "s")) {
    return int64_t{4};
  } else if (al_equal(cc, "pl") || al_equal(cc, "ns")) {
    return int64_t{5};
  } else if (al_equal(cc, "vs") || al_equal(cc, "o")) {
    return int64_t{6};
  } else if (al_equal(cc, "vc") || al_equal(cc, "no")) {
    return int64_t{7};
  } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
    return int64_t{8};
  } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
    return int64_t{9};
  } else if (al_equal(cc, "ge")) {
    return int64_t{10};
  } else if (al_equal(cc, "lt") || al_equal(cc, "l")) {
    return int64_t{11};
  } else if (al_equal(cc, "gt") || al_equal(cc, "g")) {
    return int64_t{12};
  } else if (al_equal(cc, "le")) {
    return int64_t{13};
  } else if (al_equal(cc, "al")) {
    return int64_t{14};
  } else if (al_equal(cc, "nv")) {
    return int64_t{15};
  } else if (al_is_int(cc)) {
    return (cc & int64_t{15});
  } else {
    throw std::runtime_error(al_str(al_cat("Unknown AArch64 cond: ", al_str(cc))));
  }
}

/// Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening).
[[nodiscard]] AlVal xa_be_a64_invert_cc(auto cc) {
  const auto xar_case_k = xa_be_a64_cc_code(cc);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "ne";
      }
      case int64_t{1}:
      {
        return "eq";
      }
      case int64_t{2}:
      {
        return "cc";
      }
      case int64_t{3}:
      {
        return "cs";
      }
      case int64_t{4}:
      {
        return "pl";
      }
      case int64_t{5}:
      {
        return "mi";
      }
      case int64_t{6}:
      {
        return "vc";
      }
      case int64_t{7}:
      {
        return "vs";
      }
      case int64_t{8}:
      {
        return "ls";
      }
      case int64_t{9}:
      {
        return "hi";
      }
      case int64_t{10}:
      {
        return "lt";
      }
      case int64_t{11}:
      {
        return "ge";
      }
      case int64_t{12}:
      {
        return "le";
      }
      case int64_t{13}:
      {
        return "gt";
      }
      case int64_t{14}:
      {
        return "nv";
      }
      case int64_t{15}:
      {
        return "al";
      }
      default: break;
    }
  }
  return "ne";
}

/// Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline.
// local
[[nodiscard]] AlVal xa_be_a64_chk_err(auto pfx, auto what, auto v) {
  throw std::runtime_error(al_str(al_cat(pfx, al_cat(what, al_cat(": ", al_str(v))))));
}

/// Validate that a hardware register index is an integer in 0..31 before bit-packing.
[[nodiscard]] AlVal xa_be_a64_chk_reg31(auto r, auto what) {
  if (al_is_int(r) && (!al_is_f64(r)) && (r >= int64_t{0}) && (r <= int64_t{31})) {
    return r;
  } else {
    return xa_be_a64_chk_err("Invalid AArch64 register for ", what, r);
  }
}

/// Bounds-check an unsigned immediate field against [0, max] during instruction encoding.
[[nodiscard]] AlVal xa_be_a64_chk_u(auto v, auto max, auto what) {
  if (al_is_int(v) && (v >= int64_t{0}) && (v <= max)) {
    return v;
  } else {
    return xa_be_a64_chk_err("Invalid AArch64 ", what, v);
  }
}

/// Bounds-check a signed immediate field against [lo, hi] during instruction encoding.
[[nodiscard]] AlVal xa_be_a64_chk_s(auto v, auto lo, auto hi, auto what) {
  if (al_is_int(v) && (v >= lo) && (v <= hi)) {
    return v;
  } else {
    return xa_be_a64_chk_err("Invalid AArch64 ", what, v);
  }
}

/// Mask an encoded AArch64 instruction word to 32 unsigned bits.
[[nodiscard]] AlVal xa_be_a64_u32(auto w) {
  return (w & int64_t{4294967295LL});
}

/// Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3).
[[nodiscard]] AlVal xa_be_a64_movw_word(auto base, auto rd, auto imm16, auto hw) {
  return xa_be_a64_u32((base | (al_shl(xa_be_a64_chk_u(hw, int64_t{3}, "movw hw"), int64_t{21}) | (al_shl(xa_be_a64_chk_u(imm16, int64_t{65535}, "movw imm16"), int64_t{5}) | xa_be_a64_chk_reg31(rd, "movw rd")))));
}

/// Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm).
[[nodiscard]] AlVal xa_be_a64_dproc2_word(auto base, auto rd, auto rn, auto rm) {
  return xa_be_a64_u32((base | (al_shl(xa_be_a64_chk_reg31(rm, "rm"), int64_t{16}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rd, "rd")))));
}

/// Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63).
[[nodiscard]] AlVal xa_be_a64_dproc2_sh_word(auto base, auto rd, auto rn, auto rm, auto sh) {
  return xa_be_a64_u32((xa_be_a64_dproc2_word(base, rd, rn, rm) | al_shl(xa_be_a64_chk_u(sh, int64_t{63}, "shift"), int64_t{10})));
}

/// Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra).
[[nodiscard]] AlVal xa_be_a64_dproc3_word(auto base, auto rd, auto rn, auto rm, auto ra) {
  return xa_be_a64_u32((base | (al_shl(xa_be_a64_chk_reg31(rm, "rm"), int64_t{16}) | (al_shl(xa_be_a64_chk_reg31(ra, "ra"), int64_t{10}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rd, "rd"))))));
}

/// Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12).
[[nodiscard]] AlVal xa_be_a64_imm12_word(auto base, auto rd, auto rn, auto imm12) {
  return xa_be_a64_u32((base | (al_shl(xa_be_a64_chk_u(imm12, int64_t{4095}, "imm12"), int64_t{10}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rd, "rd")))));
}

/// Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd).
[[nodiscard]] AlVal xa_be_a64_bitm_word(auto base, auto rd, auto rn, auto n, auto immr, auto imms) {
  return xa_be_a64_u32((base | (al_shl((n & int64_t{1}), int64_t{22}) | (al_shl(xa_be_a64_chk_u(immr, int64_t{63}, "immr"), int64_t{16}) | (al_shl(xa_be_a64_chk_u(imms, int64_t{63}, "imms"), int64_t{10}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rd, "rd")))))));
}

/// Encode an ARMv8 unscaled load/store (LDUR*/STUR*) with 9-bit signed byte offset [-256, 255].
[[nodiscard]] AlVal xa_be_a64_ldst_unscaled_word(auto base, auto rt, auto rn, auto simm9) {
  const auto s = xa_be_a64_chk_s(simm9, int64_t{-256}, int64_t{255}, "simm9");
  return xa_be_a64_u32((base | (al_shl((s & int64_t{511}), int64_t{12}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rt, "rt")))));
}

/// Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises).
[[nodiscard]] AlVal xa_be_a64_ldst_reg_word(auto base, auto rt, auto rn, auto rm, auto sbit) {
  return xa_be_a64_u32((base | (al_shl(xa_be_a64_chk_reg31(rm, "rm"), int64_t{16}) | (al_shl(xa_be_a64_chk_u(sbit, int64_t{1}, "ldst-reg S bit"), int64_t{12}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rt, "rt"))))));
}

/// Encode an ARMv8 unsigned scaled-offset load/store (LDR*/STR*), verifying alignment and imm12 range via bit-shifts.
[[nodiscard]] AlVal xa_be_a64_ldst_scaled_word(auto base, auto rt, auto rn, auto off, auto scale) {
  const auto lg = [&]() -> AlVal {
    const auto xar_case_k = scale;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          return int64_t{0};
        }
        case int64_t{2}:
        {
          return int64_t{1};
        }
        case int64_t{4}:
        {
          return int64_t{2};
        }
        case int64_t{8}:
        {
          return int64_t{3};
        }
        case int64_t{16}:
        {
          return int64_t{4};
        }
        default: break;
      }
    }
    return int64_t{-1};
  }();
  const auto u = xa_be_a64_chk_u(
    off,
    al_if((lg >= int64_t{0}), [&]() { return al_shl(int64_t{4095}, lg); }, [&]() { return (int64_t{4095} * scale); }),
    "scaled offset"
  );
  if (lg >= int64_t{0}) {
    if (!((u & al_fx_sub(scale, int64_t{1})) == int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Unaligned scaled offset: ", al_str(off))));
    } else {
      return xa_be_a64_imm12_word(base, rt, rn, al_shr(u, lg));
    }
  } else if (!(al_mod(u, scale) == int64_t{0})) {
    throw std::runtime_error(al_str(al_cat("Unaligned scaled offset: ", al_str(off))));
  } else {
    return xa_be_a64_imm12_word(base, rt, rn, al_div(u, scale));
  }
}

/// Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7.
[[nodiscard]] AlVal xa_be_a64_pair_word(auto base, auto rt1, auto rt2, auto rn, auto simm7) {
  const auto s = xa_be_a64_chk_s(simm7, int64_t{-64}, int64_t{63}, "pair simm7");
  return xa_be_a64_u32((base | (al_shl((s & int64_t{127}), int64_t{15}) | (al_shl(xa_be_a64_chk_reg31(rt2, "rt2"), int64_t{10}) | (al_shl(xa_be_a64_chk_reg31(rn, "rn"), int64_t{5}) | xa_be_a64_chk_reg31(rt1, "rt1"))))));
}

/// NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
/// ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
[[nodiscard]] AlVal xa_be_a64_v_arr_bits(auto arr, auto d2_ok) {
  const auto xar_case_k = arr;
  if (al_equal(xar_case_k, al_sym("b8"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("b16"))) {
    return int64_t{1073741824};
  } else if (al_equal(xar_case_k, al_sym("h4"))) {
    return int64_t{4194304};
  } else if (al_equal(xar_case_k, al_sym("h8"))) {
    return int64_t{1077936128};
  } else if (al_equal(xar_case_k, al_sym("s2"))) {
    return int64_t{8388608};
  } else if (al_equal(xar_case_k, al_sym("s4"))) {
    return int64_t{1082130432};
  } else if (al_equal(xar_case_k, al_sym("d2"))) {
    if (al_truthy(d2_ok)) {
      return int64_t{1086324736};
    } else {
      throw std::runtime_error(al_str("Invalid AArch64 NEON arrangement d2 for this op"));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid AArch64 NEON arrangement: ", al_str(arr))));
  }
}

/// NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode).
[[nodiscard]] AlVal xa_be_a64_v_fp_arr_bits(auto arr) {
  const auto xar_case_k = arr;
  if (al_equal(xar_case_k, al_sym("s2"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("s4"))) {
    return int64_t{1073741824};
  } else if (al_equal(xar_case_k, al_sym("d2"))) {
    return int64_t{1077936128};
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid AArch64 NEON FP arrangement: ", al_str(arr))));
  }
}

/// Element width in bits of a NEON arrangement symbol.
[[nodiscard]] AlVal xa_be_a64_v_arr_ebits(auto arr) {
  const auto xar_case_k = arr;
  if (al_equal(xar_case_k, al_sym("b8")) || al_equal(xar_case_k, al_sym("b16"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("h4")) || al_equal(xar_case_k, al_sym("h8"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("s2")) || al_equal(xar_case_k, al_sym("s4"))) {
    return int64_t{32};
  } else if (al_equal(xar_case_k, al_sym("d2"))) {
    return int64_t{64};
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid AArch64 NEON arrangement: ", al_str(arr))));
  }
}

/// NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2.
[[nodiscard]] AlVal xa_be_a64_v_across_bits(auto arr) {
  if (al_eq(arr, al_sym("s2"))) {
    throw std::runtime_error(al_str("Invalid AArch64 NEON across-lanes arrangement s2"));
  } else {
    return xa_be_a64_v_arr_bits(arr, nullptr);
  }
}

/// Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
/// the Q bit of the arrangement is used (immh carries the element size).
[[nodiscard]] AlVal xa_be_a64_v_shr_word(auto base, auto arr, auto rd, auto rn, auto sh) {
  const auto eb = xa_be_a64_v_arr_ebits(arr);
  const auto s = xa_be_a64_chk_s(sh, int64_t{1}, eb, "NEON shift");
  const auto qbit = (xa_be_a64_v_arr_bits(arr, true) & int64_t{1073741824});
  return xa_be_a64_dproc2_word(
    ((base | qbit) | al_shl(al_fx_sub(al_fx_mul(int64_t{2}, eb), s), int64_t{16})),
    rd,
    rn,
    int64_t{0}
  );
}

/// imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
/// ranging over one 128-bit register.
[[nodiscard]] AlVal xa_be_a64_v_imm5(auto ebits, auto idx) {
  const auto lg = [&]() -> AlVal {
    const auto xar_case_k = ebits;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{8}:
        {
          return int64_t{0};
        }
        case int64_t{16}:
        {
          return int64_t{1};
        }
        case int64_t{32}:
        {
          return int64_t{2};
        }
        case int64_t{64}:
        {
          return int64_t{3};
        }
        default: break;
      }
    }
    throw std::runtime_error(al_str("Invalid AArch64 NEON element width"));
  }();
  return (al_shl(xa_be_a64_chk_u(idx, al_fx_sub(al_shr(int64_t{16}, lg), int64_t{1}), "NEON lane index"), al_fx_add(lg, int64_t{1})) | al_shl(int64_t{1}, lg));
}

/// Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field).
[[nodiscard]] AlVal xa_be_a64_v_copy_word(auto base, auto ebits, auto rd, auto rn, auto idx) {
  return xa_be_a64_dproc2_word(base, rd, rn, xa_be_a64_v_imm5(ebits, idx));
}

/// Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks.
[[nodiscard]] AlVal xa_be_a64_lookup_lbl(auto name, auto lbls, auto code_p) {
  const auto info = al_if(al_is_null(lbls), [&]() { return nullptr; }, [&]() { return al_get(lbls, name); });
  if (al_is_null(info)) {
    throw std::runtime_error(al_str(al_cat("Unknown AArch64 label: ", al_str(name))));
  } else if (al_is_pair(info)) {
    if (al_truthy(code_p) && al_is_null(al_tail(info))) {
      throw std::runtime_error(al_str(al_cat("AArch64 code label required: ", al_str(name))));
    } else {
      return al_head(info);
    }
  } else {
    return info;
  }
}

/// Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB).
[[nodiscard]] AlVal xa_be_a64_adrp_words_addr(auto rd, auto tgt_vaddr, auto pc_vaddr) {
  const auto pc_page = al_shr(pc_vaddr, int64_t{12});
  const auto tgt_page = al_shr(tgt_vaddr, int64_t{12});
  const auto imm21 = (tgt_page - pc_page);
  [[maybe_unused]] const auto _chk = xa_be_a64_chk_s(imm21, int64_t{-1048576}, int64_t{1048575}, "adrp imm21");
  const auto immlo = (imm21 & int64_t{3});
  const auto immhi = (al_shr(imm21, int64_t{2}) & int64_t{524287});
  const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | (al_shl(immlo, int64_t{29}) | (al_shl(immhi, int64_t{5}) | xa_be_a64_chk_reg31(rd, "adrp rd")))));
  [[maybe_unused]] const auto _x_th_1 = (tgt_vaddr & int64_t{4095});
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_imm12_word(int64_t{2432696320LL}, rd, rd, _x_th_1);
  return al_cons(w0, _x_th_2);
}

/// Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr.
[[nodiscard]] AlVal xa_be_a64_adrp_words(auto rd, auto lbl, auto pc_vaddr, auto lbls) {
  return xa_be_a64_adrp_words_addr(rd, xa_be_a64_lookup_lbl(lbl, lbls, nullptr), pc_vaddr);
}

/// Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7.
[[nodiscard]] AlVal xa_be_a64_adrp_add_words_addr(auto rd, auto tgt_vaddr, auto addend, auto pc_vaddr) {
  [[maybe_unused]] const auto _a = xa_be_a64_chk_u(addend, int64_t{7}, "adrp addend");
  [[maybe_unused]] const auto _al = [&]() -> AlVal {
    if ((tgt_vaddr & int64_t{7}) == int64_t{0}) {
      return true;
    } else {
      throw std::runtime_error(al_str("Unaligned AArch64 adr-lbl-add target"));
    }
  }();
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_is_int(rd) && (!al_is_f64(rd)) && (rd >= int64_t{0}) && (rd <= int64_t{30})) {
      return rd;
    } else {
      throw std::runtime_error(al_str(al_cat("Invalid AArch64 adr-lbl-add rd: ", al_str(rd))));
    }
  }();
  const auto pc_page = al_shr(pc_vaddr, int64_t{12});
  const auto tgt_page = al_shr(tgt_vaddr, int64_t{12});
  const auto imm21 = (tgt_page - pc_page);
  [[maybe_unused]] const auto _chk = xa_be_a64_chk_s(imm21, int64_t{-1048576}, int64_t{1048575}, "adrp imm21");
  const auto immlo = (imm21 & int64_t{3});
  const auto immhi = (al_shr(imm21, int64_t{2}) & int64_t{524287});
  const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | (al_shl(immlo, int64_t{29}) | (al_shl(immhi, int64_t{5}) | rd))));
  const auto w1 = xa_be_a64_imm12_word(
    int64_t{2432696320LL},
    rd,
    rd,
    al_fx_add((tgt_vaddr & int64_t{4095}), addend)
  );
  return al_cons(w0, w1);
}

/// Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence.
[[nodiscard]] AlVal xa_be_a64_adrp_add_words(auto rd, auto lbl, auto addend, auto pc_vaddr, auto lbls) {
  return xa_be_a64_adrp_add_words_addr(
    rd,
    xa_be_a64_lookup_lbl(lbl, lbls, nullptr),
    addend,
    pc_vaddr
  );
}

/// Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label.
[[nodiscard]] AlVal xa_be_a64_adrp_ldr_words_addr(auto rt, auto tgt_vaddr, auto pc_vaddr) {
  [[maybe_unused]] const auto _al = [&]() -> AlVal {
    if ((tgt_vaddr & int64_t{7}) == int64_t{0}) {
      return true;
    } else {
      throw std::runtime_error(al_str("Unaligned AArch64 adr-ldr-x target"));
    }
  }();
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_is_int(rt) && (!al_is_f64(rt)) && (rt >= int64_t{0}) && (rt <= int64_t{30})) {
      return rt;
    } else {
      throw std::runtime_error(al_str(al_cat("Invalid AArch64 adr-ldr-x rt: ", al_str(rt))));
    }
  }();
  const auto pc_page = al_shr(pc_vaddr, int64_t{12});
  const auto tgt_page = al_shr(tgt_vaddr, int64_t{12});
  const auto imm21 = (tgt_page - pc_page);
  [[maybe_unused]] const auto _chk = xa_be_a64_chk_s(imm21, int64_t{-1048576}, int64_t{1048575}, "adrp imm21");
  const auto immlo = (imm21 & int64_t{3});
  const auto immhi = (al_shr(imm21, int64_t{2}) & int64_t{524287});
  const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | (al_shl(immlo, int64_t{29}) | (al_shl(immhi, int64_t{5}) | rt))));
  const auto w1 = xa_be_a64_ldst_scaled_word(
    int64_t{4181721088LL},
    rt,
    rt,
    (tgt_vaddr & int64_t{4095}),
    int64_t{8}
  );
  return al_cons(w0, w1);
}

/// Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence.
[[nodiscard]] AlVal xa_be_a64_adrp_ldr_words(auto rt, auto lbl, auto pc_vaddr, auto lbls) {
  return xa_be_a64_adrp_ldr_words_addr(rt, xa_be_a64_lookup_lbl(lbl, lbls, nullptr), pc_vaddr);
}

/// Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`).
[[nodiscard]] AlVal xa_be_a64_adrp_str_words_addr(auto rt, auto rd, auto tgt_vaddr, auto pc_vaddr) {
  [[maybe_unused]] const auto _al = [&]() -> AlVal {
    if ((tgt_vaddr & int64_t{7}) == int64_t{0}) {
      return true;
    } else {
      throw std::runtime_error(al_str("Unaligned AArch64 adr-str-x target"));
    }
  }();
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_is_int(rd) &&
      (!al_is_f64(rd)) &&
      (rd >= int64_t{0}) &&
      (rd <= int64_t{30}) &&
      (!(al_equal(rt, rd)))) {
      return rd;
    } else {
      throw std::runtime_error(al_str(al_cat("Invalid AArch64 adr-str-x rd: ", al_str(rd))));
    }
  }();
  const auto pc_page = al_shr(pc_vaddr, int64_t{12});
  const auto tgt_page = al_shr(tgt_vaddr, int64_t{12});
  const auto imm21 = (tgt_page - pc_page);
  [[maybe_unused]] const auto _chk = xa_be_a64_chk_s(imm21, int64_t{-1048576}, int64_t{1048575}, "adrp imm21");
  const auto immlo = (imm21 & int64_t{3});
  const auto immhi = (al_shr(imm21, int64_t{2}) & int64_t{524287});
  const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | (al_shl(immlo, int64_t{29}) | (al_shl(immhi, int64_t{5}) | rd))));
  const auto w1 = xa_be_a64_ldst_scaled_word(
    int64_t{4177526784LL},
    rt,
    rd,
    (tgt_vaddr & int64_t{4095}),
    int64_t{8}
  );
  return al_cons(w0, w1);
}

/// Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence.
[[nodiscard]] AlVal xa_be_a64_adrp_str_words(auto rt, auto rd, auto lbl, auto pc_vaddr, auto lbls) {
  return xa_be_a64_adrp_str_words_addr(
    rt,
    rd,
    xa_be_a64_lookup_lbl(lbl, lbls, nullptr),
    pc_vaddr
  );
}

/// Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta.
[[nodiscard]] AlVal xa_be_a64_branch_delta_word(auto base, auto delta, auto lbl) {
  if ((delta >= int64_t{-134217728}) &&
    (delta < int64_t{134217728}) &&
    ((delta & int64_t{3}) == int64_t{0})) {
    return xa_be_a64_u32((base | (al_shr(delta, int64_t{2}) & int64_t{67108863})));
  } else {
    throw std::runtime_error(al_str(al_cat("AArch64 branch target out of ±128MiB range: ", al_str(lbl))));
  }
}

/// Resolve a code label and encode a PC-relative `B` or `BL` instruction word.
[[nodiscard]] AlVal xa_be_a64_branch_word(auto base, auto lbl, auto pc_vaddr, auto lbls) {
  const auto tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
  return xa_be_a64_branch_delta_word(base, (tgt - pc_vaddr), lbl);
}

/// Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range.
[[nodiscard]] AlVal xa_be_a64_bcond_word(auto cc, auto lbl, auto pc_vaddr, auto lbls) {
  const auto tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
  const auto delta = (tgt - pc_vaddr);
  const auto code = xa_be_a64_cc_code(cc);
  if ((delta >= int64_t{-1048576}) &&
    (delta < int64_t{1048576}) &&
    ((delta & int64_t{3}) == int64_t{0})) {
    return xa_be_a64_u32((int64_t{1409286144} | (al_shl((al_shr(delta, int64_t{2}) & int64_t{524287}), int64_t{5}) | code)));
  } else {
    throw std::runtime_error(al_str(al_cat("AArch64 b.cond target out of ±1MiB range: ", al_str(lbl))));
  }
}

/// Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
/// to reach targets beyond ±1 MiB up to ±128 MiB.
[[nodiscard]] AlVal xa_be_a64_bcond_far_words(auto cc, auto lbl, auto pc_vaddr, auto lbls) {
  const auto c = xa_be_a64_cc_code(cc);
  if (c >= int64_t{14}) {
    return al_cons(xa_be_a64_branch_word(int64_t{335544320}, lbl, pc_vaddr, lbls), int64_t{3573751839LL});
  } else {
    const auto inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
    const auto w0 = xa_be_a64_u32((int64_t{1409286144} | (al_shl(int64_t{2}, int64_t{5}) | inv)));
    const auto w1 = xa_be_a64_branch_word(int64_t{335544320}, lbl, (pc_vaddr + int64_t{4}), lbls);
    return al_cons(w0, w1);
  }
}

/// Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range.
[[nodiscard]] AlVal xa_be_a64_cbz_word(auto is_nz, auto rt, auto lbl, auto pc_vaddr, auto lbls) {
  const auto tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
  const auto delta = (tgt - pc_vaddr);
  const auto base = (al_truthy(is_nz) ? int64_t{3036676096LL} : int64_t{3019898880LL});
  const auto r = xa_be_a64_chk_reg31(rt, "cbz rt");
  if ((delta >= int64_t{-1048576}) &&
    (delta < int64_t{1048576}) &&
    ((delta & int64_t{3}) == int64_t{0})) {
    return xa_be_a64_u32((base | (al_shl((al_shr(delta, int64_t{2}) & int64_t{524287}), int64_t{5}) | r)));
  } else {
    throw std::runtime_error(al_str(al_cat("AArch64 cbz/cbnz target out of ±1MiB range: ", al_str(lbl))));
  }
}

/// Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB.
[[nodiscard]] AlVal xa_be_a64_cbz_far_words(auto is_nz, auto rt, auto lbl, auto pc_vaddr, auto lbls) {
  const auto inv_base = (al_truthy(is_nz) ? int64_t{3019898880LL} : int64_t{3036676096LL});
  const auto r = xa_be_a64_chk_reg31(rt, "cbz rt");
  const auto w0 = xa_be_a64_u32((inv_base | (al_shl(int64_t{2}, int64_t{5}) | r)));
  const auto w1 = xa_be_a64_branch_word(int64_t{335544320}, lbl, (pc_vaddr + int64_t{4}), lbls);
  return al_cons(w0, w1);
}

/// Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range.
[[nodiscard]] AlVal xa_be_a64_tbz_word(auto is_nz, auto rt, auto bit, auto lbl, auto pc_vaddr, auto lbls) {
  const auto tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
  const auto delta = (tgt - pc_vaddr);
  const auto base = (al_truthy(is_nz) ? int64_t{922746880} : int64_t{905969664});
  const auto b = xa_be_a64_chk_u(bit, int64_t{63}, "tbz bit");
  const auto b5 = al_shr(b, int64_t{5});
  const auto b40 = (b & int64_t{31});
  const auto r = xa_be_a64_chk_reg31(rt, "tbz rt");
  if ((delta >= int64_t{-32768}) &&
    (delta < int64_t{32768}) &&
    ((delta & int64_t{3}) == int64_t{0})) {
    return xa_be_a64_u32((base | (al_shl(b5, int64_t{31}) | (al_shl(b40, int64_t{19}) | (al_shl((al_shr(delta, int64_t{2}) & int64_t{16383}), int64_t{5}) | r)))));
  } else {
    throw std::runtime_error(al_str(al_cat("AArch64 tbz/tbnz target out of ±32KiB range: ", al_str(lbl))));
  }
}

/// Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB.
[[nodiscard]] AlVal xa_be_a64_tbz_far_words(auto is_nz, auto rt, auto bit, auto lbl, auto pc_vaddr, auto lbls) {
  const auto inv_base = (al_truthy(is_nz) ? int64_t{905969664} : int64_t{922746880});
  const auto b = xa_be_a64_chk_u(bit, int64_t{63}, "tbz bit");
  const auto b5 = al_shr(b, int64_t{5});
  const auto b40 = (b & int64_t{31});
  const auto r = xa_be_a64_chk_reg31(rt, "tbz rt");
  const auto w0 = xa_be_a64_u32((inv_base | (al_shl(b5, int64_t{31}) | (al_shl(b40, int64_t{19}) | (al_shl(int64_t{2}, int64_t{5}) | r)))));
  const auto w1 = xa_be_a64_branch_word(int64_t{335544320}, lbl, (pc_vaddr + int64_t{4}), lbls);
  return al_cons(w0, w1);
}

/// Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word.
[[nodiscard]] AlVal xa_be_a64_inst_word(auto ins, auto pc_vaddr, auto lbls) {
  const auto op = al_head(ins);
  const auto args = al_tail(ins);
  const auto a1 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto r1 = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
  const auto a2 = al_if(al_is_pair(r1), [&]() { return al_head(r1); }, [&]() { return nullptr; });
  const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
  const auto a3 = al_if(al_is_pair(r2), [&]() { return al_head(r2); }, [&]() { return nullptr; });
  const auto r3 = al_if(al_is_pair(r2), [&]() { return al_tail(r2); }, [&]() { return nullptr; });
  const auto a4 = al_if(al_is_pair(r3), [&]() { return al_head(r3); }, [&]() { return nullptr; });
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz"))) {
    return xa_be_a64_movw_word(int64_t{3531603968LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xa_be_a64_movw_word(int64_t{4068474880LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("movn"))) {
    return xa_be_a64_movw_word(int64_t{2457862144LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    if ((a1 == int64_t{31}) || (a2 == int64_t{31})) {
      return xa_be_a64_imm12_word(int64_t{2432696320LL}, a1, a2, int64_t{0});
    } else {
      return xa_be_a64_dproc2_word(int64_t{2852126720LL}, a1, int64_t{31}, a2);
    }
  } else if (al_equal(xar_case_k, al_sym("add-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2332033024LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("adds-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2868903936LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("sub-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3405774848LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("subs-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3942645760LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2332033024LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("add-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2336227328LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("add-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2340421632LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("sub-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3405774848LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("sub-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3409969152LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("sub-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3414163456LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("and-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2315255808LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("and-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2319450112LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("and-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2323644416LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("orr-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2852126720LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("orr-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2856321024LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("orr-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{2860515328LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("eor-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3388997632LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("eor-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3393191936LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("eor-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3397386240LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("add-ext"))) {
    return xa_be_a64_dproc2_word(int64_t{2334154752LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("sub-ext"))) {
    return xa_be_a64_dproc2_word(int64_t{3407896576LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("cmp-sp"))) {
    return xa_be_a64_dproc2_word(int64_t{3944767488LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("add-i"))) {
    return xa_be_a64_imm12_word(int64_t{2432696320LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("add-i12"))) {
    return xa_be_a64_imm12_word(int64_t{2436890624LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("sub-i"))) {
    return xa_be_a64_imm12_word(int64_t{3506438144LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("sub-i12"))) {
    return xa_be_a64_imm12_word(int64_t{3510632448LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("adds-i"))) {
    return xa_be_a64_imm12_word(int64_t{2969567232LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("adds-i12"))) {
    return xa_be_a64_imm12_word(int64_t{2973761536LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("subs-i"))) {
    return xa_be_a64_imm12_word(int64_t{4043309056LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("subs-i12"))) {
    return xa_be_a64_imm12_word(int64_t{4047503360LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("cmp-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3942645760LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3942645760LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("cmp-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3946840064LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("cmp-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3951034368LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("cmp-i"))) {
    return xa_be_a64_imm12_word(int64_t{4043309056LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
    const auto rn = xa_be_a64_chk_reg31(a1, "ccmp rn");
    const auto imm5 = xa_be_a64_chk_u(a2, int64_t{31}, "ccmp imm5");
    const auto nzcv = xa_be_a64_chk_u(a3, int64_t{15}, "ccmp nzcv");
    const auto cc = xa_be_a64_cc_code(a4);
    return xa_be_a64_u32((int64_t{4198500352LL} | (al_shl(imm5, int64_t{16}) | (al_shl(cc, int64_t{12}) | (al_shl(rn, int64_t{5}) | nzcv)))));
  } else if (al_equal(xar_case_k, al_sym("cmp-i12"))) {
    return xa_be_a64_imm12_word(int64_t{4047503360LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("cmn-i"))) {
    return xa_be_a64_imm12_word(int64_t{2969567232LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("cmn-i12"))) {
    return xa_be_a64_imm12_word(int64_t{2973761536LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("cmp-r-asr63"))) {
    return xa_be_a64_dproc2_word(int64_t{3951098880LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("and-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2315255808LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("bic-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2317352960LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("orr-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2852126720LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("eor-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3388997632LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("orn-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2854223872LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("mvn-r"))) {
    return xa_be_a64_dproc2_word(int64_t{2854223872LL}, a1, int64_t{31}, a2);
  } else if (al_equal(xar_case_k, al_sym("tst-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3925868544LL}, int64_t{31}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("tst-r-lsl"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3925868544LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("tst-r-lsr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3930062848LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3934257152LL}, int64_t{31}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("neg-r"))) {
    return xa_be_a64_dproc2_word(int64_t{3405774848LL}, a1, int64_t{31}, a2);
  } else if (al_equal(xar_case_k, al_sym("and-bm"))) {
    return xa_be_a64_bitm_word(int64_t{2449473536LL}, a1, a2, int64_t{1}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("orr-bm"))) {
    return xa_be_a64_bitm_word(int64_t{2986344448LL}, a1, a2, int64_t{1}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("eor-bm"))) {
    return xa_be_a64_bitm_word(int64_t{3523215360LL}, a1, a2, int64_t{1}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("tst-bm"))) {
    return xa_be_a64_bitm_word(int64_t{4060086272LL}, int64_t{31}, a1, int64_t{1}, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("and-bm0"))) {
    return xa_be_a64_bitm_word(int64_t{2449473536LL}, a1, a2, int64_t{0}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("orr-bm0"))) {
    return xa_be_a64_bitm_word(int64_t{2986344448LL}, a1, a2, int64_t{0}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("eor-bm0"))) {
    return xa_be_a64_bitm_word(int64_t{3523215360LL}, a1, a2, int64_t{0}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("tst-bm0"))) {
    return xa_be_a64_bitm_word(int64_t{4060086272LL}, int64_t{31}, a1, int64_t{0}, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("mul"))) {
    return xa_be_a64_dproc2_word(int64_t{2600500224LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("madd"))) {
    return xa_be_a64_dproc3_word(int64_t{2600468480LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("msub"))) {
    return xa_be_a64_dproc3_word(int64_t{2600501248LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("smulh"))) {
    return xa_be_a64_dproc2_word(int64_t{2604694528LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("umulh"))) {
    return xa_be_a64_dproc2_word(int64_t{2613083136LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("sdiv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596277248LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("udiv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596276224LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("udiv32"))) {
    return xa_be_a64_dproc2_word(int64_t{448792576}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("lslv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596282368LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("lsrv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596283392LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("asrv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596284416LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("rorv"))) {
    return xa_be_a64_dproc2_word(int64_t{2596285440LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("rorv32"))) {
    return xa_be_a64_dproc2_word(int64_t{448801792}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ror-i32"))) {
    const auto sh = xa_be_a64_chk_u(a3, int64_t{31}, "ror-i32");
    return xa_be_a64_u32((int64_t{327155712} | (al_shl(xa_be_a64_chk_reg31(a2, "rn"), int64_t{16}) | (al_shl(sh, int64_t{10}) | (al_shl(a2, int64_t{5}) | xa_be_a64_chk_reg31(a1, "rd"))))));
  } else if (al_equal(xar_case_k, al_sym("ror-i64"))) {
    const auto sh = xa_be_a64_chk_u(a3, int64_t{63}, "ror-i64");
    return xa_be_a64_u32((int64_t{2478833664LL} | (al_shl(xa_be_a64_chk_reg31(a2, "rn"), int64_t{16}) | (al_shl(sh, int64_t{10}) | (al_shl(a2, int64_t{5}) | xa_be_a64_chk_reg31(a1, "rd"))))));
  } else if (al_equal(xar_case_k, al_sym("ubfm"))) {
    return xa_be_a64_bitm_word(int64_t{3544186880LL}, a1, a2, int64_t{1}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("sbfm"))) {
    return xa_be_a64_bitm_word(int64_t{2470445056LL}, a1, a2, int64_t{1}, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("clz"))) {
    return xa_be_a64_dproc2_word(int64_t{3670020096LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("rbit"))) {
    return xa_be_a64_dproc2_word(int64_t{3670016000LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("rev"))) {
    return xa_be_a64_dproc2_word(int64_t{3670019072LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("rev32"))) {
    return xa_be_a64_dproc2_word(int64_t{1522534400}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("csel"))) {
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{2592079872LL}, a1, a2, a3) | al_shl(xa_be_a64_cc_code(a4), int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("csinc"))) {
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{2592080896LL}, a1, a2, a3) | al_shl(xa_be_a64_cc_code(a4), int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("csinv"))) {
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{3665821696LL}, a1, a2, a3) | al_shl(xa_be_a64_cc_code(a4), int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("csneg"))) {
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{3665822720LL}, a1, a2, a3) | al_shl(xa_be_a64_cc_code(a4), int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    const auto inv = (xa_be_a64_cc_code(a2) ^ int64_t{1});
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{2592080896LL}, a1, int64_t{31}, int64_t{31}) | al_shl(inv, int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("ldur-x"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{4164943872LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-x"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{4160749568LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldur-w"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{3091202048LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-w"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{3087007744LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldursw-x"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{3095396352LL}, a1, a2, a3);
  } else {
    return xa_be_a64_inst_word_g2(pc_vaddr, lbls, op, a1, a2, a3, a4);
  }
}

/// Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words.
// local
[[nodiscard]] AlVal xa_be_a64_sys_word(auto op, auto a1, auto a2) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("svc"))) {
    return xa_be_a64_u32((int64_t{3556769793LL} | al_shl(xa_be_a64_chk_u(a1, int64_t{65535}, "svc"), int64_t{5})));
  } else if (al_equal(xar_case_k, al_sym("hvc"))) {
    return xa_be_a64_u32((int64_t{3556769794LL} | al_shl(xa_be_a64_chk_u(a1, int64_t{65535}, "hvc"), int64_t{5})));
  } else if (al_equal(xar_case_k, al_sym("smc"))) {
    return xa_be_a64_u32((int64_t{3556769795LL} | al_shl(xa_be_a64_chk_u(a1, int64_t{65535}, "smc"), int64_t{5})));
  } else if (al_equal(xar_case_k, al_sym("brk"))) {
    return xa_be_a64_u32((int64_t{3558866944LL} | al_shl(xa_be_a64_chk_u(a1, int64_t{65535}, "brk"), int64_t{5})));
  } else if (al_equal(xar_case_k, al_sym("dc-cvau"))) {
    return xa_be_a64_u32((int64_t{3574299424LL} | xa_be_a64_chk_reg31(a1, "dc-cvau")));
  } else if (al_equal(xar_case_k, al_sym("dc-cvac"))) {
    return xa_be_a64_u32((int64_t{3574299168LL} | xa_be_a64_chk_reg31(a1, "dc-cvac")));
  } else if (al_equal(xar_case_k, al_sym("dc-civac"))) {
    return xa_be_a64_u32((int64_t{3574300192LL} | xa_be_a64_chk_reg31(a1, "dc-civac")));
  } else if (al_equal(xar_case_k, al_sym("dc-ivac"))) {
    return xa_be_a64_u32((int64_t{3574101536LL} | xa_be_a64_chk_reg31(a1, "dc-ivac")));
  } else if (al_equal(xar_case_k, al_sym("ic-ivau"))) {
    return xa_be_a64_u32((int64_t{3574297888LL} | xa_be_a64_chk_reg31(a1, "ic-ivau")));
  } else if (al_equal(xar_case_k, al_sym("mrs-ctr-el0"))) {
    return xa_be_a64_u32((int64_t{3577413664LL} | xa_be_a64_chk_reg31(a1, "mrs-ctr-el0")));
  } else if (al_equal(xar_case_k, al_sym("msr-tpidr"))) {
    return xa_be_a64_u32((int64_t{3575369792LL} | xa_be_a64_chk_reg31(a1, "msr")));
  } else if (al_equal(xar_case_k, al_sym("mrs-tpidr"))) {
    return xa_be_a64_u32((int64_t{3577466944LL} | xa_be_a64_chk_reg31(a1, "mrs")));
  } else if (al_equal(xar_case_k, al_sym("mrs-cntvct"))) {
    return xa_be_a64_u32((int64_t{3577471040LL} | xa_be_a64_chk_reg31(a1, "cntvct")));
  } else if (al_equal(xar_case_k, al_sym("mrs-sysreg"))) {
    return xa_be_a64_u32((int64_t{3576692736LL} | (al_shl(xa_be_a64_chk_u(a2, int64_t{32767}, "mrs-sysreg"), int64_t{5}) | xa_be_a64_chk_reg31(a1, "mrs-sysreg"))));
  } else {
    return xa_be_a64_u32((int64_t{3574595584LL} | (al_shl(xa_be_a64_chk_u(a2, int64_t{32767}, "msr-sysreg"), int64_t{5}) | xa_be_a64_chk_reg31(a1, "msr-sysreg"))));
  }
}

/// Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
// local
[[nodiscard]] AlVal xa_be_a64_inst_word_g2(auto pc_vaddr, auto lbls, auto op, auto a1, auto a2, auto a3, auto a4) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldur-h"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{2017460224}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-h"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{2013265920}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldursh-x"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{2021654528}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldur-b"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{943718400}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-b"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{939524096}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldursb-x"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{947912704}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldur-d"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{4232052736LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-d"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{4227858432LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldur-s"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{3158310912LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-s"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{3154116608LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldur-q"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{1019215872}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("stur-q"))) {
    return xa_be_a64_ldst_unscaled_word(int64_t{1015021568}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("ldr-x"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{4181721088LL}, a1, a2, a3, int64_t{8});
  } else if (al_equal(xar_case_k, al_sym("str-x"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{4177526784LL}, a1, a2, a3, int64_t{8});
  } else if (al_equal(xar_case_k, al_sym("ldr-w"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{3107979264LL}, a1, a2, a3, int64_t{4});
  } else if (al_equal(xar_case_k, al_sym("str-w"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{3103784960LL}, a1, a2, a3, int64_t{4});
  } else if (al_equal(xar_case_k, al_sym("ldrsw-x"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{3112173568LL}, a1, a2, a3, int64_t{4});
  } else if (al_equal(xar_case_k, al_sym("ldr-h"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{2034237440}, a1, a2, a3, int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("str-h"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{2030043136}, a1, a2, a3, int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("ldrsh-x"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{2038431744}, a1, a2, a3, int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("ldr-b"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{960495616}, a1, a2, a3, int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("str-b"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{956301312}, a1, a2, a3, int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("ldrsb-x"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{964689920}, a1, a2, a3, int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("ldr-d"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{4248829952LL}, a1, a2, a3, int64_t{8});
  } else if (al_equal(xar_case_k, al_sym("str-d"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{4244635648LL}, a1, a2, a3, int64_t{8});
  } else if (al_equal(xar_case_k, al_sym("ldr-s"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{3175088128LL}, a1, a2, a3, int64_t{4});
  } else if (al_equal(xar_case_k, al_sym("str-s"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{3170893824LL}, a1, a2, a3, int64_t{4});
  } else if (al_equal(xar_case_k, al_sym("ldr-q"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{1035993088}, a1, a2, a3, int64_t{16});
  } else if (al_equal(xar_case_k, al_sym("str-q"))) {
    return xa_be_a64_ldst_scaled_word(int64_t{1031798784}, a1, a2, a3, int64_t{16});
  } else if (al_equal(xar_case_k, al_sym("ldr-rx"))) {
    return xa_be_a64_ldst_reg_word(int64_t{4167067648LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rx"))) {
    return xa_be_a64_ldst_reg_word(int64_t{4162873344LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldr-rw"))) {
    return xa_be_a64_ldst_reg_word(int64_t{3093325824LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rw"))) {
    return xa_be_a64_ldst_reg_word(int64_t{3089131520LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldrsw-rx"))) {
    return xa_be_a64_ldst_reg_word(int64_t{3097520128LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldr-rh"))) {
    return xa_be_a64_ldst_reg_word(int64_t{2019584000}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rh"))) {
    return xa_be_a64_ldst_reg_word(int64_t{2015389696}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldrsh-rx"))) {
    return xa_be_a64_ldst_reg_word(int64_t{2023778304}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldr-rb"))) {
    return xa_be_a64_ldst_reg_word(int64_t{945842176}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rb"))) {
    return xa_be_a64_ldst_reg_word(int64_t{941647872}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return xa_be_a64_ldst_reg_word(int64_t{950036480}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldr-rd"))) {
    return xa_be_a64_ldst_reg_word(int64_t{4234176512LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rd"))) {
    return xa_be_a64_ldst_reg_word(int64_t{4229982208LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldr-rs"))) {
    return xa_be_a64_ldst_reg_word(int64_t{3160434688LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rs"))) {
    return xa_be_a64_ldst_reg_word(int64_t{3156240384LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    return xa_be_a64_pair_word(int64_t{2843738112LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    return xa_be_a64_pair_word(int64_t{2831155200LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return xa_be_a64_pair_word(int64_t{2835349504LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    return xa_be_a64_pair_word(int64_t{2839543808LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("stp-d-off"))) {
    return xa_be_a64_pair_word(int64_t{1828716544}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off"))) {
    return xa_be_a64_pair_word(int64_t{1832910848}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return xa_be_a64_pair_word(int64_t{2902458368LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return xa_be_a64_pair_word(int64_t{2906652672LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("ldar-x"))) {
    return xa_be_a64_dproc2_word(int64_t{3370122240LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlr-x"))) {
    return xa_be_a64_dproc2_word(int64_t{3365927936LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldaxr-x"))) {
    return xa_be_a64_dproc2_word(int64_t{3361733632LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlxr-x"))) {
    return xa_be_a64_dproc2_word(int64_t{3355507712LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldar-w"))) {
    return xa_be_a64_dproc2_word(int64_t{2296380416LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlr-w"))) {
    return xa_be_a64_dproc2_word(int64_t{2292186112LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldaxr-w"))) {
    return xa_be_a64_dproc2_word(int64_t{2287991808LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlxr-w"))) {
    return xa_be_a64_dproc2_word(int64_t{2281765888LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldar-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1222638592}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlr-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1218444288}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldaxr-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1214249984}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlxr-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1208024064}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldar-b"))) {
    return xa_be_a64_dproc2_word(int64_t{148896768}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlr-b"))) {
    return xa_be_a64_dproc2_word(int64_t{144702464}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return xa_be_a64_dproc2_word(int64_t{140508160}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return xa_be_a64_dproc2_word(int64_t{134282240}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("dmb-oshld"))) {
    return int64_t{3573756351LL};
  } else if (al_equal(xar_case_k, al_sym("dmb-osh"))) {
    return int64_t{3573756863LL};
  } else if (al_equal(xar_case_k, al_sym("dmb-ishld"))) {
    return int64_t{3573758399LL};
  } else if (al_equal(xar_case_k, al_sym("dmb-ish"))) {
    return int64_t{3573758911LL};
  } else if (al_equal(xar_case_k, al_sym("dsb-ish"))) {
    return int64_t{3573758879LL};
  } else if (al_equal(xar_case_k, al_sym("dsb-ishst"))) {
    return int64_t{3573758623LL};
  } else if (al_equal(xar_case_k, al_sym("dsb-sy"))) {
    return int64_t{3573759903LL};
  } else if (al_equal(xar_case_k, al_sym("isb"))) {
    return int64_t{3573759967LL};
  } else if (al_equal(xar_case_k, al_sym("wfi"))) {
    return int64_t{3573751935LL};
  } else if (al_equal(xar_case_k, al_sym("yield"))) {
    return int64_t{3573751871LL};
  } else if (al_equal(xar_case_k, al_sym("clrex"))) {
    return int64_t{3573759839LL};
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return xa_be_a64_branch_word(int64_t{335544320}, a1, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("bl"))) {
    return xa_be_a64_branch_word(int64_t{2483027968LL}, a1, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("bcond"))) {
    return xa_be_a64_bcond_word(a1, a2, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("cbz"))) {
    return xa_be_a64_cbz_word(nullptr, a1, a2, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("cbnz"))) {
    return xa_be_a64_cbz_word(true, a1, a2, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("tbz"))) {
    return xa_be_a64_tbz_word(nullptr, a1, a2, a3, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("tbnz"))) {
    return xa_be_a64_tbz_word(true, a1, a2, a3, pc_vaddr, lbls);
  } else if (al_equal(xar_case_k, al_sym("br"))) {
    return xa_be_a64_dproc2_word(int64_t{3592355840LL}, int64_t{0}, a1, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("blr"))) {
    return xa_be_a64_dproc2_word(int64_t{3594452992LL}, int64_t{0}, a1, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ret"))) {
    return int64_t{3596551104LL};
  } else if (al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("msr-sysreg"))) {
    return xa_be_a64_sys_word(op, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("nop"))) {
    return int64_t{3573751839LL};
  } else if (al_equal(xar_case_k, al_sym("fadd-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509618176}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fsub-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509622272}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fmul-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509609984}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fdiv-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509614080}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fsqrt-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509722624}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("frintm-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509952000}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("frintp-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509919232}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("frintz-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509984768}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmadd-d"))) {
    return xa_be_a64_dproc3_word(int64_t{524288000}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("fcmp-d"))) {
    return xa_be_a64_dproc2_word(int64_t{509616128}, int64_t{0}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("fcsel-d"))) {
    return xa_be_a64_u32((xa_be_a64_dproc2_word(int64_t{509611008}, a1, a2, a3) | al_shl(xa_be_a64_cc_code(a4), int64_t{12})));
  } else if (al_equal(xar_case_k, al_sym("fmov-dd"))) {
    return xa_be_a64_dproc2_word(int64_t{509624320}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmov-dx"))) {
    return xa_be_a64_dproc2_word(int64_t{2657550336LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return xa_be_a64_dproc2_word(int64_t{2657484800LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return xa_be_a64_dproc2_word(int64_t{2657222656LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fcvtzs-xd"))) {
    return xa_be_a64_dproc2_word(int64_t{2658664448LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fadd-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505423872}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fsub-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505427968}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fmul-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505415680}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fdiv-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505419776}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("fsqrt-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505528320}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmadd-s"))) {
    return xa_be_a64_dproc3_word(int64_t{520093696}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("fcmp-s"))) {
    return xa_be_a64_dproc2_word(int64_t{505421824}, int64_t{0}, a1, a2);
  } else if (al_equal(xar_case_k, al_sym("fmov-ss"))) {
    return xa_be_a64_dproc2_word(int64_t{505430016}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmov-sx"))) {
    return xa_be_a64_dproc2_word(int64_t{505872384}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fmov-xs"))) {
    return xa_be_a64_dproc2_word(int64_t{505806848}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fcvt-ds"))) {
    return xa_be_a64_dproc2_word(int64_t{505593856}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fcvt-sd"))) {
    return xa_be_a64_dproc2_word(int64_t{509755392}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("cnt-8b"))) {
    return xa_be_a64_dproc2_word(int64_t{237000704}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("addv-8b"))) {
    return xa_be_a64_dproc2_word(int64_t{238139392}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-add"))) {
    return xa_be_a64_dproc2_word((int64_t{237011968} | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-sub"))) {
    return xa_be_a64_dproc2_word((int64_t{773882880} | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-mul"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{237018112} | xa_be_a64_v_arr_bits(a1, nullptr)),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-mla"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{237016064} | xa_be_a64_v_arr_bits(a1, nullptr)),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-smin"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{237005824} | xa_be_a64_v_arr_bits(a1, nullptr)),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-smax"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{237003776} | xa_be_a64_v_arr_bits(a1, nullptr)),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-cmeq"))) {
    return xa_be_a64_dproc2_word((int64_t{773884928} | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fadd"))) {
    return xa_be_a64_dproc2_word((int64_t{237032448} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fsub"))) {
    return xa_be_a64_dproc2_word((int64_t{245421056} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fmul"))) {
    return xa_be_a64_dproc2_word((int64_t{773905408} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else {
    return xa_be_a64_inst_word_g3(op, a1, a2, a3, a4);
  }
}

/// Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_inst_word_g3(auto op, auto a1, auto a2, auto a3, auto a4) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-fmla"))) {
    return xa_be_a64_dproc2_word((int64_t{237030400} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fmls"))) {
    return xa_be_a64_dproc2_word((int64_t{245419008} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fcmeq"))) {
    return xa_be_a64_dproc2_word((int64_t{237036544} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-cmgt"))) {
    return xa_be_a64_dproc2_word((int64_t{236991488} | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fcmgt"))) {
    return xa_be_a64_dproc2_word((int64_t{782296064} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fdiv"))) {
    return xa_be_a64_dproc2_word((int64_t{773913600} | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{782366720} | xa_be_a64_v_fp_arr_bits(a1)),
      a2,
      a3,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-orr"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{245373952} | [&]() -> AlVal {
        const auto xar_case_k_2 = a1;
        if (al_equal(xar_case_k_2, al_sym("b8"))) {
          return int64_t{0};
        } else if (al_equal(xar_case_k_2, al_sym("b16"))) {
          return int64_t{1073741824};
        } else {
          throw std::runtime_error(al_str("Invalid AArch64 NEON orr arrangement"));
        }
      }()),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-and"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{236985344} | [&]() -> AlVal {
        const auto xar_case_k_2 = a1;
        if (al_equal(xar_case_k_2, al_sym("b8"))) {
          return int64_t{0};
        } else if (al_equal(xar_case_k_2, al_sym("b16"))) {
          return int64_t{1073741824};
        } else {
          throw std::runtime_error(al_str("Invalid AArch64 NEON and arrangement"));
        }
      }()),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-bsl"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{778050560} | [&]() -> AlVal {
        const auto xar_case_k_2 = a1;
        if (al_equal(xar_case_k_2, al_sym("b8"))) {
          return int64_t{0};
        } else if (al_equal(xar_case_k_2, al_sym("b16"))) {
          return int64_t{1073741824};
        } else {
          throw std::runtime_error(al_str("Invalid AArch64 NEON bsl arrangement"));
        }
      }()),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-eor"))) {
    if (al_is_int(a1)) {
      return xa_be_a64_dproc2_word(int64_t{1847598080}, a1, a2, a3);
    } else {
      return xa_be_a64_dproc2_word(
        (int64_t{773856256} | [&]() -> AlVal {
          const auto xar_case_k_2 = a1;
          if (al_equal(xar_case_k_2, al_sym("b8"))) {
            return int64_t{0};
          } else if (al_equal(xar_case_k_2, al_sym("b16"))) {
            return int64_t{1073741824};
          } else {
            throw std::runtime_error(al_str("Invalid AArch64 NEON eor arrangement"));
          }
        }()),
        a2,
        a3,
        a4
      );
    }
  } else if (al_equal(xar_case_k, al_sym("v-mov"))) {
    return xa_be_a64_dproc2_word(int64_t{1319115776}, a1, a2, a2);
  } else if (al_equal(xar_case_k, al_sym("v-fcvtl"))) {
    return xa_be_a64_dproc2_word(int64_t{241268736}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-fcvtl2"))) {
    return xa_be_a64_dproc2_word(int64_t{1315010560}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sxtl"))) {
    return xa_be_a64_dproc2_word(int64_t{253797376}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-ushr"))) {
    return xa_be_a64_v_shr_word(int64_t{788530176}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-usra"))) {
    return xa_be_a64_v_shr_word(int64_t{788534272}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-addv"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{238139392} | xa_be_a64_v_across_bits(a1)),
      a2,
      a3,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-sminv"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{238135296} | xa_be_a64_v_across_bits(a1)),
      a2,
      a3,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-smaxv"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{238069760} | xa_be_a64_v_across_bits(a1)),
      a2,
      a3,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-addp-d"))) {
    return xa_be_a64_dproc2_word(int64_t{1592899584}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-faddp-d"))) {
    return xa_be_a64_dproc2_word(int64_t{2121324544}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    const auto ab = xa_be_a64_v_arr_bits(a1, true);
    return xa_be_a64_v_copy_word(
      (int64_t{234884096} | (ab & int64_t{1073741824})),
      xa_be_a64_v_arr_ebits(a1),
      a2,
      a3,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    const auto ab = xa_be_a64_v_arr_bits(a1, true);
    return xa_be_a64_v_copy_word(
      (int64_t{234882048} | (ab & int64_t{1073741824})),
      xa_be_a64_v_arr_ebits(a1),
      a2,
      a3,
      a4
    );
  } else if (al_equal(xar_case_k, al_sym("v-dup-s"))) {
    return xa_be_a64_v_copy_word(int64_t{1577059328}, int64_t{32}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-dup-d"))) {
    return xa_be_a64_v_copy_word(int64_t{1577059328}, int64_t{64}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-umov-b"))) {
    return xa_be_a64_v_copy_word(int64_t{234896384}, int64_t{8}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-umov-h"))) {
    return xa_be_a64_v_copy_word(int64_t{234896384}, int64_t{16}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-umov-s"))) {
    return xa_be_a64_v_copy_word(int64_t{234896384}, int64_t{32}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-umov-d"))) {
    return xa_be_a64_v_copy_word(int64_t{1308638208}, int64_t{64}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smov-b"))) {
    return xa_be_a64_v_copy_word(int64_t{1308634112}, int64_t{8}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smov-h"))) {
    return xa_be_a64_v_copy_word(int64_t{1308634112}, int64_t{16}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return xa_be_a64_v_copy_word(int64_t{1308634112}, int64_t{32}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-movi0"))) {
    return xa_be_a64_u32((int64_t{1862329344} | xa_be_a64_chk_reg31(a1, "rd")));
  } else if (al_equal(xar_case_k, al_sym("fmov-di"))) {
    return xa_be_a64_u32((int64_t{509612032} | (al_shl(xa_be_a64_chk_u(a2, int64_t{255}, "fmov imm8"), int64_t{13}) | xa_be_a64_chk_reg31(a1, "rd"))));
  } else if (al_equal(xar_case_k, al_sym("ldr-rq"))) {
    return xa_be_a64_ldst_reg_word(int64_t{1021339648}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("str-rq"))) {
    return xa_be_a64_ldst_reg_word(int64_t{1017145344}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("casal-x"))) {
    return xa_be_a64_dproc2_word(int64_t{3370187776LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("casal-w"))) {
    return xa_be_a64_dproc2_word(int64_t{2296445952LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("casal-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1222704128}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("casal-b"))) {
    return xa_be_a64_dproc2_word(int64_t{148962304}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x"))) {
    return xa_be_a64_dproc2_word(int64_t{4175429632LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-w"))) {
    return xa_be_a64_dproc2_word(int64_t{3101687808LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-h"))) {
    return xa_be_a64_dproc2_word(int64_t{2027945984}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-b"))) {
    return xa_be_a64_dproc2_word(int64_t{954204160}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("swpal-x"))) {
    return xa_be_a64_dproc2_word(int64_t{4175462400LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("swpal-w"))) {
    return xa_be_a64_dproc2_word(int64_t{3101720576LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("swpal-h"))) {
    return xa_be_a64_dproc2_word(int64_t{2027978752}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("swpal-b"))) {
    return xa_be_a64_dproc2_word(int64_t{954236928}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldsetal-x"))) {
    return xa_be_a64_dproc2_word(int64_t{4175441920LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldsetal-w"))) {
    return xa_be_a64_dproc2_word(int64_t{3101700096LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldclral-x"))) {
    return xa_be_a64_dproc2_word(int64_t{4175433728LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xa_be_a64_dproc2_word(int64_t{3101691904LL}, a2, a3, a1);
  } else if (al_equal(xar_case_k, al_sym("fmsub-d"))) {
    return xa_be_a64_dproc3_word(int64_t{524320768}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("fmsub-s"))) {
    return xa_be_a64_dproc3_word(int64_t{520126464}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("crc32cb"))) {
    return xa_be_a64_dproc2_word(int64_t{448811008}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("crc32ch"))) {
    return xa_be_a64_dproc2_word(int64_t{448812032}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("crc32cw"))) {
    return xa_be_a64_dproc2_word(int64_t{448813056}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("crc32cx"))) {
    return xa_be_a64_dproc2_word(int64_t{2596297728LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-rev32"))) {
    return xa_be_a64_dproc2_word(int64_t{1847592960}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sha1c"))) {
    return xa_be_a64_dproc2_word(int64_t{1577058304}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha1p"))) {
    return xa_be_a64_dproc2_word(int64_t{1577062400}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha1m"))) {
    return xa_be_a64_dproc2_word(int64_t{1577066496}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha1su0"))) {
    return xa_be_a64_dproc2_word(int64_t{1577070592}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha1h"))) {
    return xa_be_a64_dproc2_word(int64_t{1579681792}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sha1su1"))) {
    return xa_be_a64_dproc2_word(int64_t{1579685888}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sha256h"))) {
    return xa_be_a64_dproc2_word(int64_t{1577074688}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha256h2"))) {
    return xa_be_a64_dproc2_word(int64_t{1577078784}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha256su0"))) {
    return xa_be_a64_dproc2_word(int64_t{1579689984}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sha256su1"))) {
    return xa_be_a64_dproc2_word(int64_t{1577082880}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-aese"))) {
    return xa_be_a64_dproc2_word(int64_t{1311262720}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-aesd"))) {
    return xa_be_a64_dproc2_word(int64_t{1311266816}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-aesmc"))) {
    return xa_be_a64_dproc2_word(int64_t{1311270912}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-aesimc"))) {
    return xa_be_a64_dproc2_word(int64_t{1311275008}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-pmull"))) {
    return xa_be_a64_dproc2_word(int64_t{249618432}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-pmull2"))) {
    return xa_be_a64_dproc2_word(int64_t{1323360256}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-ext"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{1845493760} | al_shl(xa_be_a64_chk_u(a4, int64_t{15}, "ext imm4"), int64_t{11})),
      a1,
      a2,
      a3
    );
  } else if (al_equal(xar_case_k, al_sym("v-rbit"))) {
    return xa_be_a64_dproc2_word(int64_t{1851807744}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-zip1-d"))) {
    return xa_be_a64_dproc2_word(int64_t{1321220096}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-ins-s"))) {
    return xa_be_a64_v_copy_word(int64_t{1308630016}, int64_t{32}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha512h"))) {
    return xa_be_a64_dproc2_word(int64_t{3462430720LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha512h2"))) {
    return xa_be_a64_dproc2_word(int64_t{3462431744LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha512su1"))) {
    return xa_be_a64_dproc2_word(int64_t{3462432768LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sha512su0"))) {
    return xa_be_a64_dproc2_word(int64_t{3468722176LL}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-rev64"))) {
    return xa_be_a64_dproc2_word(int64_t{1310722048}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-eor3"))) {
    return xa_be_a64_dproc3_word(int64_t{3456106496LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-bcax"))) {
    return xa_be_a64_dproc3_word(int64_t{3458203648LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-rax1"))) {
    return xa_be_a64_dproc2_word(int64_t{3462433792LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-xar"))) {
    return xa_be_a64_dproc2_sh_word(int64_t{3464495104LL}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-rev32-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1851787264}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-shl-s4"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{1325421568} | al_shl((int64_t{32} + xa_be_a64_chk_u(a3, int64_t{31}, "shl imm")), int64_t{16})),
      a1,
      a2,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-sri-s4"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{1862288384} | al_shl((int64_t{64} - xa_be_a64_chk_u(a3, int64_t{32}, "sri imm")), int64_t{16})),
      a1,
      a2,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-zip1-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1317025792}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-zip2-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1317042176}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-zip2-d"))) {
    return xa_be_a64_dproc2_word(int64_t{1321236480}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("adcs"))) {
    return xa_be_a64_dproc2_word(int64_t{3120562176LL}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("adc"))) {
    return xa_be_a64_dproc2_word(int64_t{2583691264LL}, a1, a2, a3);
  } else {
    return xa_be_a64_inst_word_pq(op, a1, a2, a3, a4);
  }
}

/// Extended integer NEON and binary16 conversion encodings.
// local
[[nodiscard]] AlVal xa_be_a64_inst_word_pq(auto op, auto a1, auto a2, auto a3, auto a4) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-uzp1-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1317017600}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-rev64-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1319110656}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-addp-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1319156736}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-sdot-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1317049344}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-umull-s2"))) {
    return xa_be_a64_dproc2_word(int64_t{782286848}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smull-s2"))) {
    return xa_be_a64_dproc2_word(int64_t{245415936}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smull-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{241221632}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smull2-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1314963456}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smull-h8"))) {
    return xa_be_a64_dproc2_word(int64_t{237027328}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-smull2-h8"))) {
    return xa_be_a64_dproc2_word(int64_t{1310769152}, a1, a2, a3);
  } else if (al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
    return xa_be_a64_dproc2_word(int64_t{1314924544}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fcvt-sh"))) {
    return xa_be_a64_dproc2_word(int64_t{518144000}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("fcvt-hs"))) {
    return xa_be_a64_dproc2_word(int64_t{505659392}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-fcvtl-h"))) {
    return xa_be_a64_dproc2_word(int64_t{237074432}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-fcvtl2-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1310816256}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-fcvtn-h"))) {
    return xa_be_a64_dproc2_word(int64_t{237070336}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-fcvtn2-h"))) {
    return xa_be_a64_dproc2_word(int64_t{1310812160}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-shll-s2"))) {
    return xa_be_a64_dproc2_word(int64_t{782317568}, a1, a2, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("v-sshr"))) {
    return xa_be_a64_v_shr_word(int64_t{251659264}, a1, a2, a3, a4);
  } else if (al_equal(xar_case_k, al_sym("v-shl-d2"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{1329615872} | al_shl(xa_be_a64_chk_u(a3, int64_t{63}, "shl imm"), int64_t{16})),
      a1,
      a2,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("v-shl-s2"))) {
    return xa_be_a64_dproc2_word(
      (int64_t{253776896} | al_shl(xa_be_a64_chk_u(a3, int64_t{31}, "shl imm"), int64_t{16})),
      a1,
      a2,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("raw-u32"))) {
    return a1;
  } else {
    throw std::runtime_error(al_str(al_cat("Unknown AArch64 opcode: ", al_str(op))));
  }
}

/// Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis.
[[nodiscard]] AlVal xa_be_a64_u64_chunks(auto n) {
  const auto w0 = al_mod(n, int64_t{65536});
  const auto q0 = al_div((n - w0), int64_t{65536});
  const auto w1 = al_mod(q0, int64_t{65536});
  const auto q1 = al_div((q0 - w1), int64_t{65536});
  const auto w2 = al_mod(q1, int64_t{65536});
  const auto q2 = al_div((q1 - w2), int64_t{65536});
  const auto w3 = al_mod(q2, int64_t{65536});
  return al_list(w0, w1, w2, w3);
}

/// Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence.
[[nodiscard]] int64_t xa_be_a64_count_eq(XaBeA64I64List xs, int64_t v, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xa_be_a64_count_eq(
      al_tail(xs),
      v,
      al_if((al_head(xs) == v), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords.
[[nodiscard]] AlVal xa_be_a64_emit_imm64_movk_loop(auto rd, auto chunks, auto hw, auto started, auto inv_p, auto acc) {
  if (al_is_null(chunks)) {
    return acc;
  } else {
    const auto w = al_head(chunks);
    const auto skip = (al_truthy(inv_p) ? (w == int64_t{65535}) : (w == int64_t{0}));
    if (al_truthy(skip)) {
      return xa_be_a64_emit_imm64_movk_loop(
        rd,
        al_tail(chunks),
        al_fx_add(hw, int64_t{1}),
        started,
        inv_p,
        acc
      );
    } else {
      const auto ins = [&]() -> AlVal {
        if (al_truthy(started)) {
          return al_list(al_sym("movk"), rd, w, hw);
        } else if (al_truthy(inv_p)) {
          return al_list(al_sym("movn"), rd, (w ^ int64_t{65535}), hw);
        } else {
          return al_list(al_sym("movz"), rd, w, hw);
        }
      }();
      return xa_be_a64_emit_imm64_movk_loop(
        rd,
        al_tail(chunks),
        al_fx_add(hw, int64_t{1}),
        true,
        inv_p,
        al_cons(ins, acc)
      );
    }
  }
}

/// Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
/// else the shortest MOVZ/MOVN + MOVK sequence.
[[nodiscard]] AlVal xa_be_a64_emit_imm64_onto(auto rd, auto val, auto acc) {
  if ((val >= int64_t{0}) && (val <= int64_t{65535})) {
    return al_cons(al_list(al_sym("movz"), rd, val, int64_t{0}), acc);
  } else if ((val < int64_t{0}) && (val >= int64_t{-65536})) {
    return al_cons(al_list(al_sym("movn"), rd, al_fx_sub(int64_t{-1}, val), int64_t{0}), acc);
  } else {
    const auto cs = xa_be_a64_u64_chunks(val);
    const auto n0 = xa_be_a64_count_eq(cs, int64_t{0}, int64_t{0});
    const auto nf = xa_be_a64_count_eq(cs, int64_t{65535}, int64_t{0});
    if (n0 == int64_t{4}) {
      return al_cons(al_list(al_sym("movz"), rd, int64_t{0}, int64_t{0}), acc);
    } else if (nf == int64_t{4}) {
      return al_cons(al_list(al_sym("movn"), rd, int64_t{0}, int64_t{0}), acc);
    } else if ((rd < int64_t{31}) && (n0 < int64_t{3}) && (nf < int64_t{3})) {
      const auto bm = xa_be_a64_encode_bitmask(val);
      if (!al_is_null(bm)) {
        return al_cons(al_list(
          ((al_nth(int64_t{0}, bm) == int64_t{1}) ? al_sym("orr-bm") : al_sym("orr-bm0")),
          rd,
          int64_t{31},
          al_nth(int64_t{1}, bm),
          al_nth(int64_t{2}, bm)
        ), acc);
      } else if (nf > n0) {
        return xa_be_a64_emit_imm64_movk_loop(rd, cs, int64_t{0}, nullptr, true, acc);
      } else {
        return xa_be_a64_emit_imm64_movk_loop(rd, cs, int64_t{0}, nullptr, nullptr, acc);
      }
    } else if (nf > n0) {
      return xa_be_a64_emit_imm64_movk_loop(rd, cs, int64_t{0}, nullptr, true, acc);
    } else {
      return xa_be_a64_emit_imm64_movk_loop(rd, cs, int64_t{0}, nullptr, nullptr, acc);
    }
  }
}

/// Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations).
[[nodiscard]] AlVal xa_be_a64_fx_ctz_shift(auto w, auto r) {
  if ((w & int64_t{1}) == int64_t{1}) {
    return al_cons(r, w);
  } else {
    return xa_be_a64_fx_ctz_shift(al_shr(w, int64_t{1}), al_fx_add(r, int64_t{1}));
  }
}

/// Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`.
[[nodiscard]] AlVal xa_be_a64_fx_ones_len(auto w, auto acc) {
  if (w == int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_fx_ones_len(al_shr(w, int64_t{1}), al_fx_add(acc, int64_t{1}));
  }
}

/// Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops.
[[nodiscard]] AlVal xa_be_a64_encode_bm_u32(auto u) {
  const auto p = xa_be_a64_fx_ctz_shift(u, int64_t{0});
  const auto r = al_head(p);
  const auto s = al_tail(p);
  if ((s & al_fx_add(s, int64_t{1})) == int64_t{0}) {
    return al_list(
      int64_t{1},
      (al_fx_sub(int64_t{64}, r) & int64_t{63}),
      al_fx_sub(xa_be_a64_fx_ones_len(s, int64_t{0}), int64_t{1})
    );
  } else {
    return nullptr;
  }
}

/// Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`.
[[nodiscard]] AlVal xa_be_a64_encode_bm_neg32(auto val) {
  const auto inv = al_fx_sub(int64_t{-1}, val);
  const auto p = xa_be_a64_fx_ctz_shift(inv, int64_t{0});
  const auto r0 = al_head(p);
  const auto s0 = al_tail(p);
  if ((s0 & al_fx_add(s0, int64_t{1})) == int64_t{0}) {
    const auto k0 = xa_be_a64_fx_ones_len(s0, int64_t{0});
    const auto k = al_fx_sub(int64_t{64}, k0);
    const auto r = (al_fx_add(r0, k0) & int64_t{63});
    return al_list(int64_t{1}, (al_fx_sub(int64_t{64}, r) & int64_t{63}), al_fx_sub(k, int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
/// Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
[[nodiscard]] AlVal xa_be_a64_bitmask_match_loop(auto w, auto r) {
  if (r >= int64_t{64}) {
    return nullptr;
  } else {
    const auto lsb = al_mod(w, int64_t{2});
    const auto next = al_div((w - lsb), int64_t{2});
    if (lsb == int64_t{1}) {
      return al_cons(r, w);
    } else {
      return xa_be_a64_bitmask_match_loop(next, al_fx_add(r, int64_t{1}));
    }
  }
}

/// Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil.
[[nodiscard]] AlVal xa_be_a64_count_ones_u64(auto w, auto acc) {
  if (al_equal(w, int64_t{0})) {
    return acc;
  } else {
    const auto b = al_mod(w, int64_t{2});
    if (b == int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_a64_count_ones_u64(
        al_div((w - int64_t{1}), int64_t{2}),
        al_fx_add(acc, int64_t{1})
      );
    }
  }
}

/// Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits).
[[nodiscard]] AlVal xa_be_a64_encode_bitmask_sub_one(auto u, auto esize, auto mode, auto mult) {
  const auto pat = al_mod(u, mode);
  if ((pat == int64_t{0}) ||
    (pat == al_fx_sub(mode, int64_t{1})) ||
    (!(al_equal(u, (pat * mult))))) {
    return nullptr;
  } else {
    const auto emask = al_fx_sub(mode, int64_t{1});
    if ((pat & int64_t{1}) == int64_t{0}) {
      const auto m = xa_be_a64_bitmask_match_loop(pat, int64_t{0});
      const auto r = al_head(m);
      const auto k = xa_be_a64_count_ones_u64(al_tail(m), int64_t{0});
      if ((!al_is_null(k)) && (k >= int64_t{1}) && (k < esize)) {
        return al_list(
          int64_t{0},
          (al_fx_sub(esize, r) & al_fx_sub(esize, int64_t{1})),
          al_fx_add(al_fx_sub(int64_t{64}, al_fx_mul(int64_t{2}, esize)), al_fx_sub(k, int64_t{1}))
        );
      } else {
        return nullptr;
      }
    } else {
      const auto inv_p = al_fx_sub(emask, pat);
      const auto m = xa_be_a64_bitmask_match_loop(inv_p, int64_t{0});
      const auto r0 = al_head(m);
      const auto k0 = xa_be_a64_count_ones_u64(al_tail(m), int64_t{0});
      if ((!al_is_null(k0)) && (k0 >= int64_t{1}) && (k0 < esize)) {
        const auto k = al_fx_sub(esize, k0);
        const auto r = (al_fx_add(r0, k0) & al_fx_sub(esize, int64_t{1}));
        return al_list(
          int64_t{0},
          (al_fx_sub(esize, r) & al_fx_sub(esize, int64_t{1})),
          al_fx_add(al_fx_sub(int64_t{64}, al_fx_mul(int64_t{2}, esize)), al_fx_sub(k, int64_t{1}))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding.
[[nodiscard]] AlVal xa_be_a64_encode_bitmask_sub(auto u, auto esizes) {
  if (al_is_null(esizes)) {
    return nullptr;
  } else {
    const auto e = al_head(esizes);
    const auto mode = [&]() -> AlVal {
      const auto xar_case_k = e;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{32}:
          {
            return int64_t{4294967296LL};
          }
          case int64_t{16}:
          {
            return int64_t{65536};
          }
          case int64_t{8}:
          {
            return int64_t{256};
          }
          case int64_t{4}:
          {
            return int64_t{16};
          }
          default: break;
        }
      }
      return int64_t{4};
    }();
    const auto mult = [&]() -> AlVal {
      const auto xar_case_k = e;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{32}:
          {
            return int64_t{4294967297LL};
          }
          case int64_t{16}:
          {
            return int64_t{281479271743489LL};
          }
          case int64_t{8}:
          {
            return int64_t{72340172838076673LL};
          }
          case int64_t{4}:
          {
            return int64_t{1229782938247303441LL};
          }
          default: break;
        }
      }
      return int64_t{6148914691236517205LL};
    }();
    const auto hit = xa_be_a64_encode_bitmask_sub_one(u, e, mode, mult);
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_be_a64_encode_bitmask_sub(u, al_tail(esizes));
    }
  }
}

/// Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil.
[[nodiscard]] AlVal xa_be_a64_encode_bitmask(auto val) {
  if (al_equal(val, int64_t{7})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{2});
  } else if (al_equal(val, int64_t{-8})) {
    return sexp(int64_t{1}, int64_t{61}, int64_t{60});
  } else if (al_equal(val, int64_t{248})) {
    return sexp(int64_t{1}, int64_t{61}, int64_t{4});
  } else if (al_equal(val, int64_t{255})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{7});
  } else if (al_equal(val, int64_t{1})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(val, int64_t{3})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{1});
  } else if (al_equal(val, int64_t{15})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{3});
  } else if (al_equal(val, int64_t{31})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{4});
  } else if (al_equal(val, int64_t{63})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{5});
  } else if (al_equal(val, int64_t{127})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{6});
  } else if (al_equal(val, int64_t{65535})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{15});
  } else if (al_equal(val, int64_t{4294967295LL})) {
    return sexp(int64_t{1}, int64_t{0}, int64_t{31});
  } else if (al_equal(val, int64_t{-16})) {
    return sexp(int64_t{1}, int64_t{60}, int64_t{59});
  } else if (al_equal(val, int64_t{-4096})) {
    return sexp(int64_t{1}, int64_t{52}, int64_t{51});
  } else if (al_equal(val, int64_t{0}) || al_equal(val, int64_t{-1})) {
    return nullptr;
  } else if ((val > int64_t{0}) && (val < int64_t{4294967296LL})) {
    return xa_be_a64_encode_bm_u32(val);
  } else if ((val < int64_t{-1}) && (val >= int64_t{-4294967296LL})) {
    return xa_be_a64_encode_bm_neg32(val);
  } else {
    const auto u = al_mod(val, al_big_int("18446744073709551616"));
    if (al_equal(u, int64_t{0}) || al_equal(u, al_big_int("18446744073709551615"))) {
      return nullptr;
    } else {
      const auto inv_u = (al_big_int("18446744073709551615") - u);
      const auto lo1 = al_mod(u, int64_t{2});
      const auto n1 = [&]() -> AlVal {
        if (lo1 == int64_t{0}) {
          const auto m = xa_be_a64_bitmask_match_loop(u, int64_t{0});
          const auto r = al_head(m);
          const auto k = xa_be_a64_count_ones_u64(al_tail(m), int64_t{0});
          if ((!al_is_null(k)) && (k >= int64_t{1}) && (k <= int64_t{63})) {
            return al_list(int64_t{1}, (al_fx_sub(int64_t{64}, r) & int64_t{63}), al_fx_sub(k, int64_t{1}));
          } else {
            return nullptr;
          }
        } else {
          const auto m = xa_be_a64_bitmask_match_loop(inv_u, int64_t{0});
          const auto r0 = al_head(m);
          const auto k0 = xa_be_a64_count_ones_u64(al_tail(m), int64_t{0});
          if ((!al_is_null(k0)) && (k0 >= int64_t{1}) && (k0 <= int64_t{63})) {
            const auto k = al_fx_sub(int64_t{64}, k0);
            const auto r = al_mod(al_fx_add(r0, k0), int64_t{64});
            return al_list(int64_t{1}, (al_fx_sub(int64_t{64}, r) & int64_t{63}), al_fx_sub(k, int64_t{1}));
          } else {
            return nullptr;
          }
        }
      }();
      if (!al_is_null(n1)) {
        return n1;
      } else {
        return xa_be_a64_encode_bitmask_sub(
          u,
          sexp(int64_t{32}, int64_t{16}, int64_t{8}, int64_t{4}, int64_t{2})
        );
      }
    }
  }
}

/// Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant.
[[nodiscard]] AlVal xa_be_a64_bm0_op(auto bm_op) {
  const auto xar_case_k = bm_op;
  if (al_equal(xar_case_k, al_sym("and-bm"))) {
    return al_sym("and-bm0");
  } else if (al_equal(xar_case_k, al_sym("orr-bm"))) {
    return al_sym("orr-bm0");
  } else if (al_equal(xar_case_k, al_sym("eor-bm"))) {
    return al_sym("eor-bm0");
  } else if (al_equal(xar_case_k, al_sym("tst-bm"))) {
    return al_sym("tst-bm0");
  } else {
    return bm_op;
  }
}

/// Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`.
[[nodiscard]] AlVal xa_be_a64_emit_bitm_op_onto(auto bm_op, auto rr_op, auto rd, auto rn, auto val, auto tmp, auto acc) {
  const auto bm = xa_be_a64_encode_bitmask(val);
  if (!al_is_null(bm)) {
    const auto op = al_if((al_nth(int64_t{0}, bm) == int64_t{1}), [&]() { return bm_op; }, [&]() { return xa_be_a64_bm0_op(bm_op); });
    return al_cons(al_list(op, rd, rn, al_nth(int64_t{1}, bm), al_nth(int64_t{2}, bm)), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64_onto(tmp, val, _x_th_1);
    return al_cons(al_list(rr_op, rd, rn, tmp), _x_th_2);
  }
}

/// Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT.
[[nodiscard]] AlVal xa_be_a64_emit_add_off_onto(auto rd, auto rn, auto off, auto tmp, auto acc) {
  if (al_equal(off, int64_t{0})) {
    if (rd == rn) {
      return acc;
    } else {
      return al_cons(al_list(al_sym("mov-rr"), rd, rn), acc);
    }
  } else if ((off > int64_t{0}) && (off <= int64_t{4095})) {
    return al_cons(al_list(al_sym("add-i"), rd, rn, off), acc);
  } else if ((off < int64_t{0}) && (off >= int64_t{-4095})) {
    return al_cons(al_list(al_sym("sub-i"), rd, rn, (int64_t{0} - off)), acc);
  } else if ((off > int64_t{0}) &&
    (off <= int64_t{16773120}) &&
    (al_mod(off, int64_t{4096}) == int64_t{0})) {
    return al_cons(al_list(al_sym("add-i12"), rd, rn, al_div(off, int64_t{4096})), acc);
  } else if ((off < int64_t{0}) &&
    (off >= int64_t{-16773120}) &&
    (al_mod((int64_t{0} - off), int64_t{4096}) == int64_t{0})) {
    return al_cons(al_list(al_sym("sub-i12"), rd, rn, al_div((int64_t{0} - off), int64_t{4096})), acc);
  } else if ((off > int64_t{0}) && (off <= int64_t{16777215})) {
    const auto hi = al_div(off, int64_t{4096});
    const auto lo = (off & int64_t{4095});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i12"), rd, rn, hi), _x_th_1);
    return al_cons(al_list(al_sym("add-i"), rd, rd, lo), _x_th_2);
  } else if ((off < int64_t{0}) && (off >= int64_t{-16777215})) {
    const auto a = (int64_t{0} - off);
    const auto hi = al_div(a, int64_t{4096});
    const auto lo = (a & int64_t{4095});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i12"), rd, rn, hi), _x_th_1);
    return al_cons(al_list(al_sym("sub-i"), rd, rd, lo), _x_th_2);
  } else {
    const auto treg = al_if(((rd == rn) || (rd == int64_t{31})), [&]() { return tmp; }, [&]() { return rd; });
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64_onto(treg, off, _x_th_1);
    return al_cons(al_list(
      (((rd == int64_t{31}) || (rn == int64_t{31})) ? al_sym("add-ext") : al_sym("add-r")),
      rd,
      rn,
      treg
    ), _x_th_2);
  }
}

/// Smart load/store with arbitrary offset:
/// `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
/// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
[[nodiscard]] AlVal xa_be_a64_ld_unscaled_op(auto wk) {
  const auto xar_case_k = wk;
  if (al_equal(xar_case_k, al_sym("x"))) {
    return al_sym("ldur-x");
  } else if (al_equal(xar_case_k, al_sym("w"))) {
    return al_sym("ldur-w");
  } else if (al_equal(xar_case_k, al_sym("sw"))) {
    return al_sym("ldursw-x");
  } else if (al_equal(xar_case_k, al_sym("h"))) {
    return al_sym("ldur-h");
  } else if (al_equal(xar_case_k, al_sym("sh"))) {
    return al_sym("ldursh-x");
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return al_sym("ldur-b");
  } else if (al_equal(xar_case_k, al_sym("sb"))) {
    return al_sym("ldursb-x");
  } else if (al_equal(xar_case_k, al_sym("d"))) {
    return al_sym("ldur-d");
  } else if (al_equal(xar_case_k, al_sym("s"))) {
    return al_sym("ldur-s");
  } else if (al_equal(xar_case_k, al_sym("q"))) {
    return al_sym("ldur-q");
  } else {
    return al_sym("ldur-x");
  }
}

/// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic.
[[nodiscard]] AlVal xa_be_a64_st_unscaled_op(auto wk) {
  const auto xar_case_k = wk;
  if (al_equal(xar_case_k, al_sym("x"))) {
    return al_sym("stur-x");
  } else if (al_equal(xar_case_k, al_sym("w"))) {
    return al_sym("stur-w");
  } else if (al_equal(xar_case_k, al_sym("h"))) {
    return al_sym("stur-h");
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return al_sym("stur-b");
  } else if (al_equal(xar_case_k, al_sym("d"))) {
    return al_sym("stur-d");
  } else if (al_equal(xar_case_k, al_sym("s"))) {
    return al_sym("stur-s");
  } else if (al_equal(xar_case_k, al_sym("q"))) {
    return al_sym("stur-q");
  } else {
    return al_sym("stur-x");
  }
}

/// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic.
[[nodiscard]] AlVal xa_be_a64_ld_scaled_op(auto wk) {
  const auto xar_case_k = wk;
  if (al_equal(xar_case_k, al_sym("x"))) {
    return al_sym("ldr-x");
  } else if (al_equal(xar_case_k, al_sym("w"))) {
    return al_sym("ldr-w");
  } else if (al_equal(xar_case_k, al_sym("sw"))) {
    return al_sym("ldrsw-x");
  } else if (al_equal(xar_case_k, al_sym("h"))) {
    return al_sym("ldr-h");
  } else if (al_equal(xar_case_k, al_sym("sh"))) {
    return al_sym("ldrsh-x");
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return al_sym("ldr-b");
  } else if (al_equal(xar_case_k, al_sym("sb"))) {
    return al_sym("ldrsb-x");
  } else if (al_equal(xar_case_k, al_sym("d"))) {
    return al_sym("ldr-d");
  } else if (al_equal(xar_case_k, al_sym("s"))) {
    return al_sym("ldr-s");
  } else if (al_equal(xar_case_k, al_sym("q"))) {
    return al_sym("ldr-q");
  } else {
    return al_sym("ldr-x");
  }
}

/// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic.
[[nodiscard]] AlVal xa_be_a64_st_scaled_op(auto wk) {
  const auto xar_case_k = wk;
  if (al_equal(xar_case_k, al_sym("x"))) {
    return al_sym("str-x");
  } else if (al_equal(xar_case_k, al_sym("w"))) {
    return al_sym("str-w");
  } else if (al_equal(xar_case_k, al_sym("h"))) {
    return al_sym("str-h");
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return al_sym("str-b");
  } else if (al_equal(xar_case_k, al_sym("d"))) {
    return al_sym("str-d");
  } else if (al_equal(xar_case_k, al_sym("s"))) {
    return al_sym("str-s");
  } else if (al_equal(xar_case_k, al_sym("q"))) {
    return al_sym("str-q");
  } else {
    return al_sym("str-x");
  }
}

/// Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind.
[[nodiscard]] AlVal xa_be_a64_wk_scale(auto wk) {
  const auto xar_case_k = wk;
  if (al_equal(xar_case_k, al_sym("x")) || al_equal(xar_case_k, al_sym("d"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("w")) || al_equal(xar_case_k, al_sym("sw")) || al_equal(xar_case_k, al_sym("s"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("h")) || al_equal(xar_case_k, al_sym("sh"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("sb"))) {
    return int64_t{1};
  } else if (al_equal(xar_case_k, al_sym("q"))) {
    return int64_t{16};
  } else {
    return int64_t{8};
  }
}

/// Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12.
[[nodiscard]] AlVal xa_be_a64_off_direct_p(auto off, auto scale) {
  return (((off >= int64_t{-256}) && (off <= int64_t{255})) ||
    ((off >= int64_t{0}) &&
      (off <= (int64_t{4095} * scale)) &&
      al_equal(al_mod(off, scale), int64_t{0})));
}

/// Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR.
[[nodiscard]] AlVal xa_be_a64_emit_load_off_onto(auto wk, auto rt, auto rn, auto off, auto tmp_hint, auto acc) {
  const auto scale = xa_be_a64_wk_scale(wk);
  if ((off >= int64_t{-256}) && (off <= int64_t{255})) {
    return al_cons(al_list(xa_be_a64_ld_unscaled_op(wk), rt, rn, off), acc);
  } else if ((off >= int64_t{0}) &&
    (off <= (int64_t{4095} * scale)) &&
    al_equal(al_mod(off, scale), int64_t{0})) {
    return al_cons(al_list(xa_be_a64_ld_scaled_op(wk), rt, rn, off), acc);
  } else {
    const auto is_fp = (al_eq(wk, al_sym("d")) || al_eq(wk, al_sym("s")) || al_eq(wk, al_sym("q")));
    const auto areg = [&]() -> AlVal {
      if (!al_truthy(is_fp)) {
        if ((rt >= int64_t{0}) && (rt <= int64_t{30}) && (!(rt == rn))) {
          return rt;
        } else {
          return tmp_hint;
        }
      } else {
        return tmp_hint;
      }
    }();
    if ((off > int64_t{0}) && (off <= int64_t{16777215})) {
      const auto hi = al_div(off, int64_t{4096});
      const auto lo = (off & int64_t{4095});
      if (al_mod(lo, scale) == int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i12"), areg, rn, hi), _x_th_1);
        return al_cons(al_list(xa_be_a64_ld_scaled_op(wk), rt, areg, lo), _x_th_2);
      } else if (lo <= int64_t{255}) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i12"), areg, rn, hi), _x_th_1);
        return al_cons(al_list(xa_be_a64_ld_unscaled_op(wk), rt, areg, lo), _x_th_2);
      } else {
        const auto acc1 = xa_be_a64_emit_add_off_onto(
          areg,
          rn,
          off,
          ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
          acc
        );
        return al_cons(al_list(xa_be_a64_ld_scaled_op(wk), rt, areg, int64_t{0}), acc1);
      }
    } else if ((off < int64_t{-256}) &&
      (off >= int64_t{-16777215}) &&
      (al_div((int64_t{0} - off), int64_t{4096}) > int64_t{0}) &&
      (((int64_t{0} - off) & int64_t{4095}) <= int64_t{256})) {
      const auto a = (int64_t{0} - off);
      const auto hi = al_div(a, int64_t{4096});
      const auto lo = (a & int64_t{4095});
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i12"), areg, rn, hi), _x_th_1);
      return al_cons(al_list(xa_be_a64_ld_unscaled_op(wk), rt, areg, al_fx_sub(int64_t{0}, lo)), _x_th_2);
    } else {
      const auto acc1 = xa_be_a64_emit_add_off_onto(
        areg,
        rn,
        off,
        ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        acc
      );
      return al_cons(al_list(xa_be_a64_ld_scaled_op(wk), rt, areg, int64_t{0}), acc1);
    }
  }
}

/// Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
/// (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
[[nodiscard]] AlVal xa_be_a64_emit_store_off_onto(auto wk, auto rt, auto rn, auto off, auto tmp_hint, auto acc) {
  const auto scale = xa_be_a64_wk_scale(wk);
  if ((off >= int64_t{-256}) && (off <= int64_t{255})) {
    return al_cons(al_list(xa_be_a64_st_unscaled_op(wk), rt, rn, off), acc);
  } else if ((off >= int64_t{0}) &&
    (off <= (int64_t{4095} * scale)) &&
    al_equal(al_mod(off, scale), int64_t{0})) {
    return al_cons(al_list(xa_be_a64_st_scaled_op(wk), rt, rn, off), acc);
  } else {
    const auto is_fp = (al_eq(wk, al_sym("d")) || al_eq(wk, al_sym("s")) || al_eq(wk, al_sym("q")));
    const auto cand = [&]() -> AlVal {
      if ((!al_truthy(is_fp)) && (tmp_hint == rt)) {
        if (tmp_hint == int64_t{17}) {
          return int64_t{16};
        } else {
          return int64_t{17};
        }
      } else {
        return tmp_hint;
      }
    }();
    const auto areg = [&]() -> AlVal {
      if (cand == rn) {
        if (cand == int64_t{17}) {
          return int64_t{16};
        } else {
          return int64_t{17};
        }
      } else {
        return cand;
      }
    }();
    if (((!al_truthy(is_fp)) && (areg == rt)) || (areg == rn)) {
      const auto sreg = [&]() -> AlVal {
        if ((!(rt == int64_t{15})) && (!(rn == int64_t{15}))) {
          return int64_t{15};
        } else if ((!(rt == int64_t{14})) && (!(rn == int64_t{14}))) {
          return int64_t{14};
        } else {
          return int64_t{13};
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), sreg, int64_t{31}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_add_off_onto(
        sreg,
        rn,
        al_if((rn == int64_t{31}), [&]() { return al_fx_add(off, int64_t{16}); }, [&]() { return off; }),
        sreg,
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(xa_be_a64_st_scaled_op(wk), rt, sreg, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), sreg, int64_t{31}, int64_t{0}), _x_th_5);
      return al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_6);
    } else if ((off > int64_t{0}) && (off <= int64_t{16777215})) {
      const auto hi = al_div(off, int64_t{4096});
      const auto lo = (off & int64_t{4095});
      if (al_mod(lo, scale) == int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i12"), areg, rn, hi), _x_th_1);
        return al_cons(al_list(xa_be_a64_st_scaled_op(wk), rt, areg, lo), _x_th_2);
      } else if (lo <= int64_t{255}) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i12"), areg, rn, hi), _x_th_1);
        return al_cons(al_list(xa_be_a64_st_unscaled_op(wk), rt, areg, lo), _x_th_2);
      } else {
        const auto acc1 = xa_be_a64_emit_add_off_onto(
          areg,
          rn,
          off,
          ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
          acc
        );
        return al_cons(al_list(xa_be_a64_st_scaled_op(wk), rt, areg, int64_t{0}), acc1);
      }
    } else if ((off < int64_t{-256}) &&
      (off >= int64_t{-16777215}) &&
      (al_div((int64_t{0} - off), int64_t{4096}) > int64_t{0}) &&
      (((int64_t{0} - off) & int64_t{4095}) <= int64_t{256})) {
      const auto a = (int64_t{0} - off);
      const auto hi = al_div(a, int64_t{4096});
      const auto lo = (a & int64_t{4095});
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i12"), areg, rn, hi), _x_th_1);
      return al_cons(al_list(xa_be_a64_st_unscaled_op(wk), rt, areg, al_fx_sub(int64_t{0}, lo)), _x_th_2);
    } else {
      const auto acc1 = xa_be_a64_emit_add_off_onto(
        areg,
        rn,
        off,
        ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        acc
      );
      return al_cons(al_list(xa_be_a64_st_scaled_op(wk), rt, areg, int64_t{0}), acc1);
    }
  }
}

/// Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`).
[[nodiscard]] AlVal xa_be_a64_align_pad(auto pos, auto align) {
  const auto rem = al_if(((align & al_fx_sub(align, int64_t{1})) == int64_t{0}), [&]() { return (pos & al_fx_sub(align, int64_t{1})); }, [&]() { return al_mod(pos, align); });
  if (rem == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_sub(align, rem);
  }
}

/// Test whether an assembler form is a data/directive item rather than an executable instruction.
[[nodiscard]] AlVal xa_be_a64_data_form_p(auto op) {
  return (al_eq(op, al_sym("lbl")) ||
    al_eq(op, al_sym("align8")) ||
    al_eq(op, al_sym("align16")) ||
    al_eq(op, al_sym("align32")) ||
    al_eq(op, al_sym("u64")) ||
    al_eq(op, al_sym("u64-lbl")) ||
    al_eq(op, al_sym("addr")) ||
    al_eq(op, al_sym("bytes")) ||
    al_eq(op, al_sym("zeros")));
}

/// Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order).
// local
[[nodiscard]] AlVal xa_be_a64_push_nops_enc(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_push_nops_enc(
      al_fx_sub(n, int64_t{1}),
      al_cons(xa_pk_u32(int64_t{3573751839LL}), acc)
    );
  }
}

/// Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions.
[[nodiscard]] AlVal xa_be_a64_bind_pending(auto pending, auto vaddr, auto code_p, auto lbls) {
  if (al_is_null(pending)) {
    return lbls;
  } else {
    const auto nm = al_head(pending);
    if (al_has(lbls, nm)) {
      throw std::runtime_error(al_str(al_cat("Duplicate AArch64 label: ", al_str(nm))));
    } else {
      return xa_be_a64_bind_pending(
        al_tail(pending),
        vaddr,
        code_p,
        al_put(lbls, nm, al_cons(vaddr, code_p))
      );
    }
  }
}

/// Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive.
[[nodiscard]] AlVal xa_be_a64_form_size(auto form, auto pos) {
  const auto op = al_head(form);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("align8"))) {
    return xa_be_a64_align_pad(pos, int64_t{8});
  } else if (al_equal(xar_case_k, al_sym("align16"))) {
    return xa_be_a64_align_pad(pos, int64_t{16});
  } else if (al_equal(xar_case_k, al_sym("align32"))) {
    return xa_be_a64_align_pad(pos, int64_t{32});
  } else if (al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("bytes"))) {
    return al_len(al_nth(int64_t{1}, form));
  } else if (al_equal(xar_case_k, al_sym("zeros"))) {
    const auto cnt = al_nth(int64_t{1}, form);
    if (cnt > int64_t{0}) {
      return cnt;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("adrp-lbl")) || al_equal(xar_case_k, al_sym("adrp-add-lbl")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl")) || al_equal(xar_case_k, al_sym("adrp-str-lbl")) || al_equal(xar_case_k, al_sym("adr-ldr-w")) || al_equal(xar_case_k, al_sym("adr-ldr-h")) || al_equal(xar_case_k, al_sym("adr-ldr-b")) || al_equal(xar_case_k, al_sym("adr-str-w")) || al_equal(xar_case_k, al_sym("adr-str-h")) || al_equal(xar_case_k, al_sym("adr-str-b")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("qs-chk"))) {
    return int64_t{12};
  } else {
    return int64_t{4};
  }
}

/// Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment.
[[nodiscard]] AlVal xa_be_a64_layout_loop(auto forms, auto pos, auto vbase, auto pending, auto lbls) {
  if (al_is_null(forms)) {
    return al_cons(pos, al_if(al_is_null(pending), [&]() { return lbls; }, [&]() { return xa_be_a64_bind_pending(pending, (vbase + pos), nullptr, lbls); }));
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_layout_loop(
        al_tail(forms),
        pos,
        vbase,
        al_cons(al_head(al_tail(form)), pending),
        lbls
      );
    } else if (al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32"))) {
      const auto pad = xa_be_a64_align_pad(
        pos,
        [&]() -> AlVal {
          if (al_eq(op, al_sym("align32"))) {
            return int64_t{32};
          } else if (al_eq(op, al_sym("align16"))) {
            return int64_t{16};
          } else {
            return int64_t{8};
          }
        }()
      );
      return xa_be_a64_layout_loop(al_tail(forms), al_fx_add(pos, pad), vbase, pending, lbls);
    } else if (al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr")) || al_equal(xar_case_k, al_sym("bytes")) || al_equal(xar_case_k, al_sym("zeros"))) {
      const auto sz = xa_be_a64_form_size(form, pos);
      return xa_be_a64_layout_loop(
        al_tail(forms),
        al_fx_add(pos, sz),
        vbase,
        nullptr,
        al_if(al_is_null(pending), [&]() { return lbls; }, [&]() { return xa_be_a64_bind_pending(pending, (vbase + pos), nullptr, lbls); })
      );
    } else {
      if (!((pos & int64_t{3}) == int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Unaligned AArch64 instruction at ", al_str(pos))));
      } else {
        const auto sz = [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_equal(xar_case_k_2, al_sym("adr-lbl")) || al_equal(xar_case_k_2, al_sym("adr-lbl-add")) || al_equal(xar_case_k_2, al_sym("adr-ldr-x")) || al_equal(xar_case_k_2, al_sym("adr-str-x")) || al_equal(xar_case_k_2, al_sym("adrp-lbl")) || al_equal(xar_case_k_2, al_sym("adrp-add-lbl")) || al_equal(xar_case_k_2, al_sym("adrp-ldr-lbl")) || al_equal(xar_case_k_2, al_sym("adrp-str-lbl")) || al_equal(xar_case_k_2, al_sym("adr-ldr-w")) || al_equal(xar_case_k_2, al_sym("adr-ldr-h")) || al_equal(xar_case_k_2, al_sym("adr-ldr-b")) || al_equal(xar_case_k_2, al_sym("adr-str-w")) || al_equal(xar_case_k_2, al_sym("adr-str-h")) || al_equal(xar_case_k_2, al_sym("adr-str-b")) || al_equal(xar_case_k_2, al_sym("bcond-far")) || al_equal(xar_case_k_2, al_sym("cbz-far")) || al_equal(xar_case_k_2, al_sym("cbnz-far")) || al_equal(xar_case_k_2, al_sym("tbz-far")) || al_equal(xar_case_k_2, al_sym("tbnz-far"))) {
            return int64_t{8};
          } else {
            return int64_t{4};
          }
        }();
        return xa_be_a64_layout_loop(
          al_tail(forms),
          al_fx_add(pos, sz),
          vbase,
          nullptr,
          al_if(al_is_null(pending), [&]() { return lbls; }, [&]() { return xa_be_a64_bind_pending(pending, (vbase + pos), true, lbls); })
        );
      }
    }
  }
}

/// Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`.
[[nodiscard]] AlVal xa_be_a64_widen_bcond_loop(auto forms, auto pos, auto vbase, auto lbls, auto changed, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(changed, al_reverse(acc));
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto sz = xa_be_a64_form_size(form, pos);
    if (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
      const auto tgt = xa_be_a64_lookup_lbl(al_nth(int64_t{2}, form), lbls, true);
      const auto delta = (tgt - (vbase + pos));
      if ((delta < int64_t{-1048576}) || (delta >= int64_t{1048576})) {
        const auto far_op = [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("bcond"))) {
            return al_sym("bcond-far");
          } else if (al_equal(xar_case_k, al_sym("cbz"))) {
            return al_sym("cbz-far");
          } else {
            return al_sym("cbnz-far");
          }
        }();
        return xa_be_a64_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          lbls,
          true,
          al_cons(al_list(far_op, al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)), acc)
        );
      } else {
        return xa_be_a64_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          lbls,
          changed,
          al_cons(form, acc)
        );
      }
    } else if (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) {
      const auto tgt = xa_be_a64_lookup_lbl(al_nth(int64_t{3}, form), lbls, true);
      const auto delta = (tgt - (vbase + pos));
      if ((delta < int64_t{-32768}) || (delta >= int64_t{32768})) {
        const auto far_op = (al_eq(op, al_sym("tbz")) ? al_sym("tbz-far") : al_sym("tbnz-far"));
        return xa_be_a64_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          lbls,
          true,
          al_cons(al_list(
            far_op,
            al_nth(int64_t{1}, form),
            al_nth(int64_t{2}, form),
            al_nth(int64_t{3}, form)
          ), acc)
        );
      } else {
        return xa_be_a64_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          lbls,
          changed,
          al_cons(form, acc)
        );
      }
    } else {
      return xa_be_a64_widen_bcond_loop(
        al_tail(forms),
        (pos + sz),
        vbase,
        lbls,
        changed,
        al_cons(form, acc)
      );
    }
  }
}

/// Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB.
[[nodiscard]] AlVal xa_be_a64_has_oob_tbz_p(auto forms, auto pos, auto vbase, auto lbls) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto sz = xa_be_a64_form_size(form, pos);
    if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
      al_truthy([&]() -> AlVal {
        const auto delta = (xa_be_a64_lookup_lbl(al_nth(int64_t{3}, form), lbls, true) - (vbase + pos));
        return ((delta < int64_t{-32768}) || (delta >= int64_t{32768}));
      }())) {
      return true;
    } else {
      return xa_be_a64_has_oob_tbz_p(al_tail(forms), (pos + sz), vbase, lbls);
    }
  }
}

/// Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges.
[[nodiscard]] AlVal xa_be_a64_layout_code_fixpoint(auto forms, auto start_pos, auto vbase) {
  const auto lay = xa_be_a64_layout_loop(forms, start_pos, vbase, nullptr, AlMap{});
  const auto span = (al_head(lay) - start_pos);
  if (span < int64_t{32768}) {
    return al_list(al_head(lay), al_tail(lay), forms);
  } else if ((span < int64_t{1048576}) &&
    (!(al_truthy(xa_be_a64_has_oob_tbz_p(forms, start_pos, vbase, al_tail(lay)))))) {
    return al_list(al_head(lay), al_tail(lay), forms);
  } else {
    const auto wr = xa_be_a64_widen_bcond_loop(forms, start_pos, vbase, al_tail(lay), nullptr, nullptr);
    if (al_truthy(al_head(wr))) {
      return xa_be_a64_layout_code_fixpoint(al_tail(wr), start_pos, vbase);
    } else {
      return al_list(al_head(lay), al_tail(lay), forms);
    }
  }
}

/// Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
/// Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
[[nodiscard]] AlVal xa_be_a64_encode_loop_ex(auto forms, auto pos, auto vbase, auto lbls, auto code_p, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_encode_loop_ex(al_tail(forms), pos, vbase, lbls, code_p, acc);
    } else if (al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32"))) {
      const auto pad = xa_be_a64_align_pad(
        pos,
        [&]() -> AlVal {
          if (al_eq(op, al_sym("align32"))) {
            return int64_t{32};
          } else if (al_eq(op, al_sym("align16"))) {
            return int64_t{16};
          } else {
            return int64_t{8};
          }
        }()
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + pad),
        vbase,
        lbls,
        code_p,
        al_if((al_truthy(code_p) && al_eq(op, al_sym("align32")) && ((pad & int64_t{3}) == int64_t{0})), [&]() { return xa_be_a64_push_nops_enc(al_shr(pad, int64_t{2}), acc); }, [&]() { return xa_push_zeros_raw(pad, acc); })
      );
    } else if (al_equal(xar_case_k, al_sym("zeros"))) {
      const auto cnt = al_nth(int64_t{1}, form);
      if (cnt > int64_t{0}) {
        return xa_be_a64_encode_loop_ex(
          al_tail(forms),
          (pos + cnt),
          vbase,
          lbls,
          code_p,
          xa_push_zeros_raw(cnt, acc)
        );
      } else {
        return xa_be_a64_encode_loop_ex(al_tail(forms), pos, vbase, lbls, code_p, acc);
      }
    } else if (al_equal(xar_case_k, al_sym("bytes"))) {
      const auto s = al_nth(int64_t{1}, form);
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + al_len(s)),
        vbase,
        lbls,
        code_p,
        xa_push_ascii_raw(s, acc)
      );
    } else if (al_equal(xar_case_k, al_sym("u64"))) {
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        xa_push_u64_raw(al_nth(int64_t{1}, form), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      const auto tgt = xa_be_a64_lookup_lbl(al_nth(int64_t{1}, form), lbls, nullptr);
      const auto addend = al_if((xa_list_len(form) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return int64_t{0}; });
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        xa_push_u64_raw((tgt + addend), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
      const auto ws = xa_be_a64_adrp_words(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      const auto ws = xa_be_a64_adrp_add_words(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        al_nth(int64_t{3}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      const auto ws = xa_be_a64_adrp_ldr_words(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      const auto ws = xa_be_a64_adrp_str_words(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        al_nth(int64_t{3}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("bcond-far"))) {
      const auto ws = xa_be_a64_bcond_far_words(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
      const auto ws = xa_be_a64_cbz_far_words(
        al_eq(op, al_sym("cbnz-far")),
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else if (al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto ws = xa_be_a64_tbz_far_words(
        al_eq(op, al_sym("tbnz-far")),
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        al_nth(int64_t{3}, form),
        (vbase + pos),
        lbls
      );
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{8}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), acc))
      );
    } else {
      const auto w = xa_be_a64_inst_word(form, (vbase + pos), lbls);
      return xa_be_a64_encode_loop_ex(
        al_tail(forms),
        (pos + int64_t{4}),
        vbase,
        lbls,
        code_p,
        al_cons(xa_pk_u32(w), acc)
      );
    }
  }
}

/// Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks.
[[nodiscard]] AlVal xa_be_a64_encode_loop(auto forms, auto pos, auto vbase, auto lbls, auto acc) {
  return xa_be_a64_encode_loop_ex(forms, pos, vbase, lbls, true, acc);
}

/// Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`).
[[nodiscard]] AlVal xa_be_a64_push_ehdr(auto entry, auto phnum, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk4(int64_t{127}, int64_t{69}, int64_t{76}, int64_t{70}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk4(int64_t{2}, int64_t{1}, int64_t{1}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(int64_t{-8}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_pk4(int64_t{2}, int64_t{0}, int64_t{183}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(xa_pk4(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_push_u64_raw(entry, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_push_u64_raw(int64_t{64}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(int64_t{-12}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_pk4(int64_t{64}, int64_t{0}, int64_t{56}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(xa_pk_u32(phnum), _x_th_10);
  return al_cons(int64_t{-4}, _x_th_11);
}

/// Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment.
[[nodiscard]] AlVal xa_be_a64_push_phdr(auto flags, auto off, auto vaddr, auto filesz, auto memsz, auto align, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk_u32(int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk_u32(flags), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_push_u64_raw(off, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_push_u64_raw(vaddr, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_push_u64_raw(vaddr, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_push_u64_raw(filesz, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_push_u64_raw(memsz, _x_th_7);
  return xa_push_u64_raw(align, _x_th_8);
}

/// File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
/// offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
/// it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
/// 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
[[nodiscard]] AlVal xa_be_a64_data_seg_layout(int64_t code_end, int64_t vbase) {
  const auto off = xa_be_a64_align_up(code_end, int64_t{16});
  return al_cons(off, ((vbase + xa_be_a64_align_up(code_end, int64_t{65536})) + (off & int64_t{65535})));
}

/// Two-segment static Linux AArch64 ELF64 writer:
/// Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
/// Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
[[nodiscard]] AlVal xa_be_a64_emit_elf(auto code_forms, auto data_forms, auto bss_size) {
  const auto vbase = int64_t{4194304};
  const auto code_off = xa_elf_code_off();
  const auto cinfo = xa_be_a64_layout_code_fixpoint(code_forms, code_off, vbase);
  const auto code_end = al_nth(int64_t{0}, cinfo);
  const auto tbl1 = al_nth(int64_t{1}, cinfo);
  const auto wcode = al_nth(int64_t{2}, cinfo);
  const auto dseg = xa_be_a64_data_seg_layout(code_end, vbase);
  const auto data_off = al_head(dseg);
  const auto data_vaddr = al_tail(dseg);
  const auto dlay = xa_be_a64_layout_loop(data_forms, int64_t{0}, data_vaddr, nullptr, tbl1);
  const auto data_sz = al_head(dlay);
  const auto tbl2 = al_tail(dlay);
  const auto bss_pad = xa_be_a64_align_pad(data_sz, int64_t{8});
  const auto bss_vaddr = ((data_vaddr + data_sz) + bss_pad);
  const auto tbl3 = al_put(tbl2, "xa_bss_base", al_cons(bss_vaddr, nullptr));
  const auto entry = xa_be_a64_lookup_lbl("_start", tbl3, true);
  const auto dmemsz = ((data_sz + bss_pad) + bss_size);
  const auto r0 = xa_be_a64_push_ehdr(entry, int64_t{2}, nullptr);
  const auto r1 = xa_be_a64_push_phdr(
    int64_t{5},
    int64_t{0},
    vbase,
    code_end,
    code_end,
    int64_t{65536},
    r0
  );
  const auto r2 = xa_be_a64_push_phdr(
    int64_t{6},
    data_off,
    data_vaddr,
    data_sz,
    dmemsz,
    int64_t{65536},
    r1
  );
  const auto r2p = xa_push_zeros_raw(xa_elf_hdr_pad(code_off, int64_t{176}), r2);
  const auto r3 = xa_be_a64_encode_loop(wcode, code_off, vbase, tbl3, r2p);
  const auto gap = (data_off - code_end);
  const auto r4 = xa_push_zeros_raw(gap, r3);
  const auto r5 = xa_be_a64_encode_loop_ex(data_forms, int64_t{0}, data_vaddr, tbl3, nullptr, r4);
  const auto tot_bytes = (data_off + data_sz);
  return al_cons(tot_bytes, al_reverse(r5));
}

/// Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder.
// local
[[nodiscard]] AlVal xa_be_a64_obj_push_u32(auto w, auto acc) {
  return al_cons(xa_pk_u32(w), acc);
}

/// Keep the existing modulo-2^64 encoding of arbitrary integer data words.
// local
[[nodiscard]] AlVal xa_be_a64_obj_push_u64(auto v, auto acc) {
  const auto u = al_if((v < int64_t{0}), [&]() { return (v + al_big_int("18446744073709551616")); }, [&]() { return v; });
  const auto lo = al_mod(u, int64_t{4294967296LL});
  const auto hi = al_mod(al_div(u, int64_t{4294967296LL}), int64_t{4294967296LL});
  return xa_be_a64_obj_push_u32(hi, xa_be_a64_obj_push_u32(lo, acc));
}

/// Query an option from an opts map or alist, returning `default` when absent.
[[nodiscard]] AlVal xa_be_a64_obj_opt(auto opts, auto key, auto default_) {
  if (al_is_null(opts)) {
    return default_;
  } else if (al_is_pair(opts)) {
    const auto h = al_head(opts);
    if (al_is_pair(h) && (al_equal(al_head(h), key) || al_equal(al_str(al_head(h)), al_str(key)))) {
      return al_tail(h);
    } else {
      return xa_be_a64_obj_opt(al_tail(opts), key, default_);
    }
  } else {
    const auto v = al_get(opts, key);
    if (al_is_null(v)) {
      return default_;
    } else {
      return v;
    }
  }
}

/// Build a name -> t membership map from a list of external symbol name strings.
[[nodiscard]] AlVal xa_be_a64_obj_ext_set(auto exts, auto m) {
  if (al_is_null(exts)) {
    return m;
  } else {
    return xa_be_a64_obj_ext_set(al_tail(exts), al_put(m, al_head(exts), true));
  }
}

/// Build a name -> offset map for extra .bss labels supplied via opts.
[[nodiscard]] AlVal xa_be_a64_obj_bss_map(auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_obj_bss_map(al_tail(pairs), al_put(m, al_head(p), al_tail(p)));
  }
}

/// Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext).
[[nodiscard]] AlVal xa_be_a64_obj_sym_kind(auto name, auto text_lbls, auto data_lbls, auto bss_lbls, auto ext_set) {
  if ((!al_is_null(text_lbls)) && al_has(text_lbls, name)) {
    return al_sym("text");
  } else if ((!al_is_null(data_lbls)) && al_has(data_lbls, name)) {
    return al_sym("data");
  } else if ((!al_is_null(bss_lbls)) && al_has(bss_lbls, name)) {
    return al_sym("bss");
  } else if ((!al_is_null(ext_set)) && al_has(ext_set, name)) {
    return al_sym("ext");
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-obj-bundle: unresolved symbol: ", al_str(name))));
  }
}

/// Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64).
[[nodiscard]] AlVal xa_be_a64_obj_ldst_info(auto is_store, auto width) {
  const auto xar_case_k = width;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{64}:
      {
        return al_cons((al_truthy(is_store) ? int64_t{4177526784LL} : int64_t{4181721088LL}), al_sym("a64-ldst64-lo12"));
      }
      case int64_t{32}:
      {
        return al_cons((al_truthy(is_store) ? int64_t{3103784960LL} : int64_t{3107979264LL}), al_sym("a64-ldst32-lo12"));
      }
      case int64_t{16}:
      {
        return al_cons((al_truthy(is_store) ? int64_t{2030043136} : int64_t{2034237440}), al_sym("a64-ldst16-lo12"));
      }
      case int64_t{8}:
      {
        return al_cons((al_truthy(is_store) ? int64_t{956301312} : int64_t{960495616}), al_sym("a64-ldst8-lo12"));
      }
      default: break;
    }
  }
  throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-obj-bundle: unsupported ldst width: ", al_str(width))));
}

/// Collect ordered label definitions from a code or data form list into ObjBundle local-def records.
[[nodiscard]] AlVal xa_be_a64_obj_collect_defs(auto forms, auto sec, auto lbls, auto kind, auto seen, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto form = al_head(forms);
    if (al_is_pair(form) && al_eq(al_head(form), al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, form);
      if ((!al_is_str(nm)) || al_has(seen, nm)) {
        return xa_be_a64_obj_collect_defs(al_tail(forms), sec, lbls, kind, seen, acc);
      } else {
        const auto info = al_get(lbls, nm);
        const auto off = al_if(al_is_pair(info), [&]() { return al_head(info); }, [&]() { return info; });
        return xa_be_a64_obj_collect_defs(
          al_tail(forms),
          sec,
          lbls,
          kind,
          al_put(seen, nm, true),
          al_cons(xa_obj_mk_sym(nm, sec, off, int64_t{0}, kind), acc)
        );
      }
    } else {
      return xa_be_a64_obj_collect_defs(al_tail(forms), sec, lbls, kind, seen, acc);
    }
  }
}

/// Collect .bss local-def records from (name . off) pairs plus xa_bss_base.
[[nodiscard]] AlVal xa_be_a64_obj_collect_bss_defs(auto pairs, auto seen, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    const auto nm = al_head(p);
    const auto off = al_tail(p);
    if (al_has(seen, nm)) {
      return xa_be_a64_obj_collect_bss_defs(al_tail(pairs), seen, acc);
    } else {
      return xa_be_a64_obj_collect_bss_defs(
        al_tail(pairs),
        al_put(seen, nm, true),
        al_cons(xa_obj_mk_sym(nm, al_sym("bss"), off, int64_t{0}, al_sym("obj")), acc)
      );
    }
  }
}

/// Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records.
[[nodiscard]] AlVal xa_be_a64_obj_resolve_globals(auto gdefs, auto text_lbls, auto data_lbls, auto bss_lbls, auto acc) {
  if (al_is_null(gdefs)) {
    return al_reverse(acc);
  } else {
    const auto g = al_head(gdefs);
    if (al_is_pair(g) && (xa_list_len(g) >= int64_t{5}) && al_is_int(xa_obj_sym_off(g))) {
      return xa_be_a64_obj_resolve_globals(
        al_tail(gdefs),
        text_lbls,
        data_lbls,
        bss_lbls,
        al_cons(g, acc)
      );
    } else {
      const auto cname = [&]() -> AlVal {
        if (al_is_str(g)) {
          return g;
        } else if (al_is_pair(g) && (xa_list_len(g) >= int64_t{5})) {
          return xa_obj_sym_name(g);
        } else if (al_is_pair(g)) {
          return al_head(g);
        } else {
          throw std::runtime_error(al_str("xa-be-a64-emit-obj-bundle: invalid global-def"));
        }
      }();
      const auto lname = [&]() -> AlVal {
        if (al_is_str(g)) {
          return g;
        } else if (al_is_pair(g) && (xa_list_len(g) >= int64_t{5})) {
          if (al_is_str(xa_obj_sym_off(g))) {
            return xa_obj_sym_off(g);
          } else {
            return cname;
          }
        } else if (al_is_pair(g)) {
          return al_tail(g);
        } else {
          return cname;
        }
      }();
      const auto sym = [&]() -> AlVal {
        if (al_has(text_lbls, lname)) {
          return xa_obj_mk_sym(
            cname,
            al_sym("text"),
            al_head(al_get(text_lbls, lname)),
            int64_t{0},
            al_sym("func")
          );
        } else if (al_has(data_lbls, lname)) {
          return xa_obj_mk_sym(
            cname,
            al_sym("data"),
            al_head(al_get(data_lbls, lname)),
            int64_t{0},
            al_sym("obj")
          );
        } else if (al_has(bss_lbls, lname)) {
          return xa_obj_mk_sym(cname, al_sym("bss"), al_get(bss_lbls, lname), int64_t{0}, al_sym("obj"));
        } else {
          throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-obj-bundle: global symbol not defined: ", al_str(lname))));
        }
      }();
      return xa_be_a64_obj_resolve_globals(
        al_tail(gdefs),
        text_lbls,
        data_lbls,
        bss_lbls,
        al_cons(sym, acc)
      );
    }
  }
}

/// Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
/// Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
/// and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
// local
[[nodiscard]] AlVal xa_be_a64_obj_encode_code_loop(auto forms, auto pos, auto oenv, auto bytes_acc, auto trels_acc, auto ext_st) {
  if (al_is_null(forms)) {
    return al_list(
      xa_obj_chunks_str(bytes_acc),
      al_reverse(trels_acc),
      al_reverse(al_tail(ext_st))
    );
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto text_lbls = al_at_c<0>(oenv);
    if (al_truthy(al_at_c<3>(oenv)) && al_eq(op, al_sym("svc"))) {
      throw std::runtime_error(al_str("Apple targets forbid raw Linux svc instruction"));
    } else {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl"))) {
        return xa_be_a64_obj_encode_code_loop(al_tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st);
      } else if (al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32"))) {
        const auto pad = xa_be_a64_align_pad(
          pos,
          [&]() -> AlVal {
            if (al_eq(op, al_sym("align32"))) {
              return int64_t{32};
            } else if (al_eq(op, al_sym("align16"))) {
              return int64_t{16};
            } else {
              return int64_t{8};
            }
          }()
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, pad),
          oenv,
          al_if((al_eq(op, al_sym("align32")) && ((pad & int64_t{3}) == int64_t{0})), [&]() { return xa_be_a64_push_nops_enc(al_shr(pad, int64_t{2}), bytes_acc); }, [&]() { return xa_push_zeros_raw(pad, bytes_acc); }),
          trels_acc,
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("zeros"))) {
        const auto cnt = al_head(al_tail(form));
        if (cnt > int64_t{0}) {
          return xa_be_a64_obj_encode_code_loop(
            al_tail(forms),
            al_fx_add(pos, cnt),
            oenv,
            xa_push_zeros_raw(cnt, bytes_acc),
            trels_acc,
            ext_st
          );
        } else {
          return xa_be_a64_obj_encode_code_loop(al_tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st);
        }
      } else if (al_equal(xar_case_k, al_sym("bytes"))) {
        const auto s = al_head(al_tail(form));
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, al_len(s)),
          oenv,
          xa_push_ascii_raw(s, bytes_acc),
          trels_acc,
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("u64"))) {
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u64(al_head(al_tail(form)), bytes_acc),
          trels_acc,
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("b"))) {
        const auto lbl = al_head(al_tail(form));
        if (al_has(text_lbls, lbl)) {
          const auto w = xa_be_a64_inst_word(form, pos, text_lbls);
          return xa_be_a64_obj_encode_code_loop(
            al_tail(forms),
            al_fx_add(pos, int64_t{4}),
            oenv,
            xa_be_a64_obj_push_u32(w, bytes_acc),
            trels_acc,
            ext_st
          );
        } else {
          const auto w = (al_eq(op, al_sym("bl")) ? int64_t{2483027968LL} : int64_t{335544320});
          const auto rk = (al_eq(op, al_sym("bl")) ? al_sym("a64-call26") : al_sym("a64-jump26"));
          const auto tr = xa_obj_mk_treloc(pos, rk, al_sym("ext"), lbl, int64_t{0}, al_fx_add(pos, int64_t{4}));
          const auto ext_set = al_head(ext_st);
          const auto exts_acc = al_tail(ext_st);
          const auto ext_st1 = al_if(al_has(ext_set, lbl), [&]() { return ext_st; }, [&]() { return al_cons(al_put(ext_set, lbl, true), al_cons(lbl, exts_acc)); });
          return xa_be_a64_obj_encode_code_loop(
            al_tail(forms),
            al_fx_add(pos, int64_t{4}),
            oenv,
            xa_be_a64_obj_push_u32(w, bytes_acc),
            al_cons(tr, trels_acc),
            ext_st1
          );
        }
      } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adrp-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adrp-add-lbl"))) {
        const auto rd = xa_be_a64_chk_reg31(al_head(al_tail(form)), "adrp rd");
        const auto lbl = al_nth(int64_t{2}, form);
        const auto addend = al_if(al_is_pair(al_tail(al_tail(al_tail(form)))), [&]() { return al_nth(int64_t{3}, form); }, [&]() { return int64_t{0}; });
        const auto sk = xa_be_a64_obj_sym_kind(
          lbl,
          text_lbls,
          al_at_c<1>(oenv),
          al_at_c<2>(oenv),
          al_head(ext_st)
        );
        const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | rd));
        const auto w1 = xa_be_a64_imm12_word(int64_t{2432696320LL}, rd, rd, int64_t{0});
        const auto tr0 = xa_obj_mk_treloc(pos, al_sym("a64-adrp"), sk, lbl, addend, al_fx_add(pos, int64_t{4}));
        const auto tr1 = xa_obj_mk_treloc(
          al_fx_add(pos, int64_t{4}),
          al_sym("a64-add-lo12"),
          sk,
          lbl,
          addend,
          al_fx_add(pos, int64_t{8})
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)),
          al_cons(tr1, al_cons(tr0, trels_acc)),
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-ldr-w")) || al_equal(xar_case_k, al_sym("adr-ldr-h")) || al_equal(xar_case_k, al_sym("adr-ldr-b")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl"))) {
        const auto rt = xa_be_a64_chk_reg31(al_head(al_tail(form)), "adrp-ldr rt");
        const auto lbl = al_nth(int64_t{2}, form);
        const auto width = [&]() -> AlVal {
          if (al_eq(op, al_sym("adr-ldr-x"))) {
            return int64_t{64};
          } else if (al_eq(op, al_sym("adr-ldr-w"))) {
            return int64_t{32};
          } else if (al_eq(op, al_sym("adr-ldr-h"))) {
            return int64_t{16};
          } else if (al_eq(op, al_sym("adr-ldr-b"))) {
            return int64_t{8};
          } else if (al_is_pair(al_tail(al_tail(al_tail(form))))) {
            return al_nth(int64_t{3}, form);
          } else {
            return int64_t{64};
          }
        }();
        const auto addend = al_if((al_eq(op, al_sym("adrp-ldr-lbl")) && (xa_list_len(form) >= int64_t{5})), [&]() { return al_nth(int64_t{4}, form); }, [&]() { return int64_t{0}; });
        const auto li = xa_be_a64_obj_ldst_info(nullptr, width);
        const auto sk = xa_be_a64_obj_sym_kind(
          lbl,
          text_lbls,
          al_at_c<1>(oenv),
          al_at_c<2>(oenv),
          al_head(ext_st)
        );
        const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | rt));
        const auto w1 = xa_be_a64_ldst_scaled_word(al_head(li), rt, rt, int64_t{0}, al_shr(width, int64_t{3}));
        const auto tr0 = xa_obj_mk_treloc(pos, al_sym("a64-adrp"), sk, lbl, addend, al_fx_add(pos, int64_t{4}));
        const auto tr1 = xa_obj_mk_treloc(
          al_fx_add(pos, int64_t{4}),
          al_tail(li),
          sk,
          lbl,
          addend,
          al_fx_add(pos, int64_t{8})
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)),
          al_cons(tr1, al_cons(tr0, trels_acc)),
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("adr-str-w")) || al_equal(xar_case_k, al_sym("adr-str-h")) || al_equal(xar_case_k, al_sym("adr-str-b")) || al_equal(xar_case_k, al_sym("adrp-str-lbl"))) {
        const auto rt = xa_be_a64_chk_reg31(al_head(al_tail(form)), "adrp-str rt");
        const auto rd = xa_be_a64_chk_reg31(al_nth(int64_t{2}, form), "adrp-str rd");
        const auto lbl = al_nth(int64_t{3}, form);
        const auto width = [&]() -> AlVal {
          if (al_eq(op, al_sym("adr-str-x"))) {
            return int64_t{64};
          } else if (al_eq(op, al_sym("adr-str-w"))) {
            return int64_t{32};
          } else if (al_eq(op, al_sym("adr-str-h"))) {
            return int64_t{16};
          } else if (al_eq(op, al_sym("adr-str-b"))) {
            return int64_t{8};
          } else if (xa_list_len(form) >= int64_t{5}) {
            return al_nth(int64_t{4}, form);
          } else {
            return int64_t{64};
          }
        }();
        const auto addend = al_if((al_eq(op, al_sym("adrp-str-lbl")) && (xa_list_len(form) >= int64_t{6})), [&]() { return al_nth(int64_t{5}, form); }, [&]() { return int64_t{0}; });
        const auto li = xa_be_a64_obj_ldst_info(true, width);
        const auto sk = xa_be_a64_obj_sym_kind(
          lbl,
          text_lbls,
          al_at_c<1>(oenv),
          al_at_c<2>(oenv),
          al_head(ext_st)
        );
        const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | rd));
        const auto w1 = xa_be_a64_ldst_scaled_word(al_head(li), rt, rd, int64_t{0}, al_shr(width, int64_t{3}));
        const auto tr0 = xa_obj_mk_treloc(pos, al_sym("a64-adrp"), sk, lbl, addend, al_fx_add(pos, int64_t{4}));
        const auto tr1 = xa_obj_mk_treloc(
          al_fx_add(pos, int64_t{4}),
          al_tail(li),
          sk,
          lbl,
          addend,
          al_fx_add(pos, int64_t{8})
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)),
          al_cons(tr1, al_cons(tr0, trels_acc)),
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("bcond-far"))) {
        const auto ws = xa_be_a64_bcond_far_words(
          al_head(al_tail(form)),
          al_nth(int64_t{2}, form),
          pos,
          text_lbls
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(al_tail(ws), xa_be_a64_obj_push_u32(al_head(ws), bytes_acc)),
          trels_acc,
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
        const auto ws = xa_be_a64_cbz_far_words(
          al_eq(op, al_sym("cbnz-far")),
          al_head(al_tail(form)),
          al_nth(int64_t{2}, form),
          pos,
          text_lbls
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(al_tail(ws), xa_be_a64_obj_push_u32(al_head(ws), bytes_acc)),
          trels_acc,
          ext_st
        );
      } else if (al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
        const auto ws = xa_be_a64_tbz_far_words(
          al_eq(op, al_sym("tbnz-far")),
          al_head(al_tail(form)),
          al_nth(int64_t{2}, form),
          al_nth(int64_t{3}, form),
          pos,
          text_lbls
        );
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          oenv,
          xa_be_a64_obj_push_u32(al_tail(ws), xa_be_a64_obj_push_u32(al_head(ws), bytes_acc)),
          trels_acc,
          ext_st
        );
      } else {
        const auto w = xa_be_a64_inst_word(form, pos, text_lbls);
        return xa_be_a64_obj_encode_code_loop(
          al_tail(forms),
          al_fx_add(pos, int64_t{4}),
          oenv,
          xa_be_a64_obj_push_u32(w, bytes_acc),
          trels_acc,
          ext_st
        );
      }
    }
  }
}

/// Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc).
[[nodiscard]] AlVal xa_be_a64_obj_encode_code(auto forms, auto pos, auto text_lbls, auto data_lbls, auto bss_lbls, auto ext_set, auto apple_p, auto bytes_acc, auto trels_acc, auto exts_acc) {
  return xa_be_a64_obj_encode_code_loop(
    forms,
    pos,
    std::vector<AlVal>{text_lbls, data_lbls, bss_lbls, apple_p},
    bytes_acc,
    trels_acc,
    al_cons(ext_set, exts_acc)
  );
}

/// Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr.
[[nodiscard]] AlVal xa_be_a64_obj_encode_data(auto forms, auto pos, auto text_lbls, auto data_lbls, auto bss_lbls, auto ext_set, auto bytes_acc, auto drels_acc) {
  if (al_is_null(forms)) {
    return al_cons(xa_obj_chunks_str(bytes_acc), al_reverse(drels_acc));
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_obj_encode_data(
        al_tail(forms),
        pos,
        text_lbls,
        data_lbls,
        bss_lbls,
        ext_set,
        bytes_acc,
        drels_acc
      );
    } else if (al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32"))) {
      const auto pad = xa_be_a64_align_pad(
        pos,
        [&]() -> AlVal {
          if (al_eq(op, al_sym("align32"))) {
            return int64_t{32};
          } else if (al_eq(op, al_sym("align16"))) {
            return int64_t{16};
          } else {
            return int64_t{8};
          }
        }()
      );
      return xa_be_a64_obj_encode_data(
        al_tail(forms),
        al_fx_add(pos, pad),
        text_lbls,
        data_lbls,
        bss_lbls,
        ext_set,
        xa_push_zeros_raw(pad, bytes_acc),
        drels_acc
      );
    } else if (al_equal(xar_case_k, al_sym("zeros"))) {
      const auto cnt = al_nth(int64_t{1}, form);
      if (cnt > int64_t{0}) {
        return xa_be_a64_obj_encode_data(
          al_tail(forms),
          al_fx_add(pos, cnt),
          text_lbls,
          data_lbls,
          bss_lbls,
          ext_set,
          xa_push_zeros_raw(cnt, bytes_acc),
          drels_acc
        );
      } else {
        return xa_be_a64_obj_encode_data(
          al_tail(forms),
          pos,
          text_lbls,
          data_lbls,
          bss_lbls,
          ext_set,
          bytes_acc,
          drels_acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("bytes"))) {
      const auto s = al_nth(int64_t{1}, form);
      return xa_be_a64_obj_encode_data(
        al_tail(forms),
        al_fx_add(pos, al_len(s)),
        text_lbls,
        data_lbls,
        bss_lbls,
        ext_set,
        xa_push_ascii_raw(s, bytes_acc),
        drels_acc
      );
    } else if (al_equal(xar_case_k, al_sym("u64"))) {
      const auto v = al_nth(int64_t{1}, form);
      if (al_is_str(v)) {
        const auto sk = xa_be_a64_obj_sym_kind(v, text_lbls, data_lbls, bss_lbls, ext_set);
        const auto dr = xa_obj_mk_dreloc(pos, sk, v, int64_t{0});
        return xa_be_a64_obj_encode_data(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          text_lbls,
          data_lbls,
          bss_lbls,
          ext_set,
          xa_push_zeros_raw(int64_t{8}, bytes_acc),
          al_cons(dr, drels_acc)
        );
      } else {
        return xa_be_a64_obj_encode_data(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          text_lbls,
          data_lbls,
          bss_lbls,
          ext_set,
          xa_be_a64_obj_push_u64(v, bytes_acc),
          drels_acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      const auto lbl = al_nth(int64_t{1}, form);
      const auto addend = al_if((xa_list_len(form) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return int64_t{0}; });
      const auto sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, data_lbls, bss_lbls, ext_set);
      const auto dr = xa_obj_mk_dreloc(pos, sk, lbl, addend);
      return xa_be_a64_obj_encode_data(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        text_lbls,
        data_lbls,
        bss_lbls,
        ext_set,
        xa_push_zeros_raw(int64_t{8}, bytes_acc),
        al_cons(dr, drels_acc)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-obj-bundle: unsupported .data form: ", al_str(op))));
    }
  }
}

/// Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering.
// local
[[nodiscard]] AlVal xa_be_a64_qs_qid_set(auto sq, auto m) {
  if (al_is_null(sq)) {
    return m;
  } else {
    return xa_be_a64_qs_qid_set(al_tail(sq), al_put(m, al_head(al_head(sq)), true));
  }
}

/// Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
/// decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
/// and store the 64-bit value at `[x2+dst-off]`.
// local
[[nodiscard]] AlVal xa_be_a64_qs_fix_field_ir(auto src_off, auto dst_off, auto sfx, auto acc) {
  const auto la = al_cat(".Lxa_qs_fa", sfx);
  const auto lb = al_cat(".Lxa_qs_fb", sfx);
  const auto lc = al_cat(".Lxa_qs_fc", sfx);
  const auto le = al_cat(".Lxa_qs_fe", sfx);
  return xa_rev_prepend(
    al_list(
      al_list(al_sym("ldr-w"), int64_t{0}, int64_t{7}, src_off),
      al_list(al_sym("and-bm"), int64_t{9}, int64_t{0}, int64_t{0}, int64_t{2}),
      al_list(al_sym("cmp-i"), int64_t{9}, int64_t{1}),
      al_list(al_sym("bcond"), "ne", la),
      al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
      al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1}),
      al_list(al_sym("add-r-lsl"), int64_t{0}, int64_t{6}, int64_t{0}, int64_t{3}),
      al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
      al_list(al_sym("b"), le),
      al_list(al_sym("lbl"), la),
      al_list(al_sym("cmp-i"), int64_t{9}, int64_t{2}),
      al_list(al_sym("bcond"), "ne", lb),
      al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
      al_list(al_sym("ldr-rx"), int64_t{0}, int64_t{8}, int64_t{0}, int64_t{1}),
      al_list(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(al_sym("b"), le),
      al_list(al_sym("lbl"), lb),
      al_list(al_sym("cmp-i"), int64_t{9}, int64_t{4}),
      al_list(al_sym("bcond"), "ne", lc),
      al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
      al_list(al_sym("ldr-rx"), int64_t{0}, int64_t{8}, int64_t{0}, int64_t{1}),
      al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}),
      al_list(al_sym("b"), le),
      al_list(al_sym("lbl"), lc),
      al_list(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}),
      al_list(al_sym("lbl"), le),
      al_list(al_sym("str-x"), int64_t{0}, int64_t{2}, dst_off)
    ),
    acc
  );
}

/// Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
/// `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
/// ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
/// root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
[[nodiscard]] AlVal xa_be_a64_qs_routines_ir() {
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_rev_prepend(
    al_list(
      al_list(al_sym("lbl"), "xa_qs_chk"),
      al_list(al_sym("stp-pre"), int64_t{16}, int64_t{17}, int64_t{31}, int64_t{-2}),
      al_list(al_sym("adr-lbl"), int64_t{16}, "xa_qs_state"),
      al_list(al_sym("ldar-x"), int64_t{17}, int64_t{16}),
      al_list(al_sym("cbz"), int64_t{17}, ".Lxa_qs_slow"),
      al_list(al_sym("ldp-post"), int64_t{16}, int64_t{17}, int64_t{31}, int64_t{2}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), ".Lxa_qs_slow"),
      al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{112}),
      al_list(al_sym("stp-off"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{0}),
      al_list(al_sym("stp-off"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
      al_list(al_sym("stp-off"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{4}),
      al_list(al_sym("stp-off"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{6}),
      al_list(al_sym("stp-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{8}),
      al_list(al_sym("mrs-sysreg"), int64_t{17}, int64_t{23056}),
      al_list(al_sym("stp-off"), int64_t{10}, int64_t{17}, int64_t{31}, int64_t{10}),
      al_list(al_sym("stp-off"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{12}),
      al_list(al_sym("mov-rr"), int64_t{3}, int64_t{16}),
      al_list(al_sym("add-i"), int64_t{4}, int64_t{3}, int64_t{8}),
      al_list(al_sym("movz"), int64_t{5}, int64_t{1}, int64_t{0}),
      al_list(al_sym("lbl"), ".Lxa_qs_retry"),
      al_list(al_sym("ldar-x"), int64_t{0}, int64_t{3}),
      al_list(al_sym("cbnz"), int64_t{0}, ".Lxa_qs_out"),
      al_list(al_sym("ldaxr-x"), int64_t{0}, int64_t{4}),
      al_list(al_sym("cbnz"), int64_t{0}, ".Lxa_qs_spin"),
      al_list(al_sym("stlxr-x"), int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(al_sym("cbnz"), int64_t{1}, ".Lxa_qs_spin"),
      al_list(al_sym("ldar-x"), int64_t{0}, int64_t{3}),
      al_list(al_sym("cbnz"), int64_t{0}, ".Lxa_qs_unlock"),
      al_list(al_sym("bl"), "xa_qs_fix"),
      al_list(al_sym("stlr-x"), int64_t{5}, int64_t{3}),
      al_list(al_sym("lbl"), ".Lxa_qs_unlock"),
      al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(al_sym("stlr-x"), int64_t{0}, int64_t{4}),
      al_list(al_sym("b"), ".Lxa_qs_out"),
      al_list(al_sym("lbl"), ".Lxa_qs_spin"),
      al_list(al_sym("clrex")),
      al_list(al_sym("yield")),
      al_list(al_sym("b"), ".Lxa_qs_retry"),
      al_list(al_sym("lbl"), ".Lxa_qs_out"),
      al_list(al_sym("ldp-off"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{12}),
      al_list(al_sym("ldp-off"), int64_t{10}, int64_t{17}, int64_t{31}, int64_t{10}),
      al_list(al_sym("msr-sysreg"), int64_t{17}, int64_t{23056}),
      al_list(al_sym("ldp-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{8}),
      al_list(al_sym("ldp-off"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{6}),
      al_list(al_sym("ldp-off"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{4}),
      al_list(al_sym("ldp-off"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
      al_list(al_sym("ldp-off"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{0}),
      al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{112}),
      al_list(al_sym("ldp-post"), int64_t{16}, int64_t{17}, int64_t{31}, int64_t{2}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), "xa_qs_fix"),
      al_list(al_sym("adr-lbl"), int64_t{6}, "xa_qs_cells"),
      al_list(al_sym("mov-rr"), int64_t{2}, int64_t{6}),
      al_list(al_sym("adr-lbl"), int64_t{7}, "xqp_all"),
      al_list(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{24}),
      al_list(al_sym("adr-lbl"), int64_t{8}, "xa_qs_src"),
      al_list(al_sym("movz"), int64_t{10}, int64_t{6152}, int64_t{0}),
      al_list(al_sym("lbl"), ".Lxa_qs_cell"),
      al_list(al_sym("cbz"), int64_t{1}, ".Lxa_qs_roots"),
      al_list(al_sym("str-x"), int64_t{10}, int64_t{2}, int64_t{0})
    ),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_qs_fix_field_ir(int64_t{0}, int64_t{8}, "a", _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_qs_fix_field_ir(int64_t{4}, int64_t{16}, "d", _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_rev_prepend(
    al_list(
      al_list(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{8}),
      al_list(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{24}),
      al_list(al_sym("sub-i"), int64_t{1}, int64_t{1}, int64_t{1}),
      al_list(al_sym("b"), ".Lxa_qs_cell"),
      al_list(al_sym("lbl"), ".Lxa_qs_roots"),
      al_list(al_sym("adr-lbl"), int64_t{7}, "xa_qs_roots"),
      al_list(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{32}),
      al_list(al_sym("lbl"), ".Lxa_qs_rloop"),
      al_list(al_sym("cbz"), int64_t{1}, ".Lxa_qs_done"),
      al_list(al_sym("ldr-x"), int64_t{0}, int64_t{7}, int64_t{0}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{6}),
      al_list(al_sym("ldr-x"), int64_t{9}, int64_t{7}, int64_t{8}),
      al_list(al_sym("str-x"), int64_t{0}, int64_t{9}, int64_t{0}),
      al_list(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{16}),
      al_list(al_sym("sub-i"), int64_t{1}, int64_t{1}, int64_t{1}),
      al_list(al_sym("b"), ".Lxa_qs_rloop"),
      al_list(al_sym("lbl"), ".Lxa_qs_done"),
      al_list(al_sym("ret"))
    ),
    _x_th_4
  );
  return al_reverse(_x_th_5);
}

/// Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`.
[[nodiscard]] AlVal xa_be_a64_qs_roots_set(auto data_forms, auto in_roots, auto m) {
  if (al_is_null(data_forms)) {
    return m;
  } else {
    const auto f = al_head(data_forms);
    const auto op = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, f);
      if (al_equal(nm, "xa_qs_roots")) {
        return xa_be_a64_qs_roots_set(al_tail(data_forms), true, m);
      } else if (al_truthy(in_roots)) {
        return m;
      } else {
        return xa_be_a64_qs_roots_set(al_tail(data_forms), nullptr, m);
      }
    } else if (al_truthy(in_roots) &&
      (al_eq(op, al_sym("addr")) || al_eq(op, al_sym("u64-lbl"))) &&
      al_is_str(al_nth(int64_t{1}, f))) {
      return xa_be_a64_qs_roots_set(
        al_tail(data_forms),
        true,
        al_put(m, al_nth(int64_t{1}, f), true)
      );
    } else {
      return xa_be_a64_qs_roots_set(al_tail(data_forms), in_roots, m);
    }
  }
}

/// Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`.
[[nodiscard]] AlVal xa_be_a64_qs_shift_bss_pairs(auto pairs, auto base, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_qs_shift_bss_pairs(
      al_tail(pairs),
      base,
      al_cons(al_cons(al_head(p), al_fx_add(base, al_tail(p))), acc)
    );
  }
}

/// True when any string operand in `ops` is a static quote slot in `qs-set`.
// local
[[nodiscard]] AlVal xa_be_a64_qs_ops_in_set_p(auto ops, auto qs_set) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else if (al_is_str(al_head(ops)) && al_has(qs_set, al_head(ops))) {
    return true;
  } else {
    return xa_be_a64_qs_ops_in_set_p(al_tail(ops), qs_set);
  }
}

/// Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
/// `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
// local
[[nodiscard]] AlVal xa_be_a64_qs_rewrite_obj_code(auto forms, auto qs_set, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("adr-ldr-x")) &&
      al_has(qs_set, al_nth(int64_t{2}, f))) {
      return xa_be_a64_qs_rewrite_obj_code(
        al_tail(forms),
        qs_set,
        al_cons(f, al_cons(al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}), al_cons(al_list(al_sym("bl"), "xa_qs_chk"), al_cons(al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}), acc))))
      );
    } else if (al_is_pair(f) &&
      (!(al_eq(al_head(f), al_sym("lbl")))) &&
      al_truthy(xa_be_a64_qs_ops_in_set_p(al_tail(f), qs_set))) {
      throw std::runtime_error(al_str(al_cat("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: ", al_str(al_head(f)))));
    } else {
      return xa_be_a64_qs_rewrite_obj_code(al_tail(forms), qs_set, al_cons(f, acc));
    }
  }
}

/// Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds).
[[nodiscard]] AlVal xa_be_a64_init_program_ir_as(auto initlbl, auto allowskip, auto cmod, auto top_fn, auto fn_lbl_map) {
  return xa_be_a64_init_program_core(
    initlbl,
    allowskip,
    cmod,
    al_reverse(xa_cmod_xcmquos(cmod)),
    top_fn,
    fn_lbl_map
  );
}

/// Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist.
[[nodiscard]] AlVal xa_be_a64_init_program_qs_dispatch(auto cmod, auto top_fn, auto fn_lbl_map) {
  const auto sq = al_if(al_truthy(xa_cmod_sandbox_p(cmod)), [&]() { return nullptr; }, [&]() { return xa_qs_static_quos(al_reverse(xa_cmod_xcmquos(cmod)), nullptr); });
  if (al_is_null(sq)) {
    return xa_be_a64_init_program_ir_as("xa_init_program", true, cmod, top_fn, fn_lbl_map);
  } else {
    return xa_be_a64_init_program_qs(cmod, sq, top_fn, fn_lbl_map);
  }
}

/// Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
/// unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
[[nodiscard]] AlVal xa_be_a64_init_program_qs(auto cmod, auto sq, auto top_fn, auto fn_lbl_map) {
  const auto st0 = std::vector<AlVal>{
    cmod,
    AlMap{},
    nullptr,
    int64_t{0},
    AlMap{},
    nullptr,
    int64_t{0},
    AlMap{},
    AlMap{},
    nullptr,
    int64_t{0},
  };
  const auto ir = xa_qs_images_loop(sq, nullptr, st0);
  const auto st1 = al_at_c<1>(ir);
  const auto qmod1 = al_at_c<0>(st1);
  const auto ncells = al_at_c<10>(st1);
  const auto packed = al_bytes_concat(al_reverse(al_at_c<9>(st1)));
  const auto eager = xa_qs_eager_quos(
    al_reverse(xa_cmod_xcmquos(qmod1)),
    xa_be_a64_qs_qid_set(sq, AlMap{}),
    nullptr
  );
  const auto ipr = xa_be_a64_init_program_core("xa_init_program", true, qmod1, eager, top_fn, fn_lbl_map);
  const auto mod1 = al_head(ipr);
  const auto qs_data = xa_qs_data(
    al_at_c<0>(ir),
    al_at_c<5>(st1),
    al_reverse(al_at_c<2>(st1)),
    packed,
    ncells,
    mod1
  );
  const auto mod2 = xa_be_a64_cmod_set_data(mod1, xa_rev_prepend(qs_data, xa_cmod_xcmdata(mod1)));
  return al_cons(mod2, xa_append_fast(al_tail(ipr), xa_be_a64_qs_routines_ir()));
}

/// Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters.
[[nodiscard]] AlVal xa_be_a64_emit_obj_bundle(auto code_forms0, auto data_forms0, auto bss_size0, auto global_defs, auto ext_syms, auto tgt_desc, auto opts) {
  const auto dsplit = xa_rt_bss_split(data_forms0, al_sym("lbl"), al_sym("zeros"));
  const auto data_forms = al_head(dsplit);
  const auto ubss_sz = al_head(al_tail(dsplit));
  const auto ubss_base = al_if((ubss_sz > int64_t{0}), [&]() { return xa_be_a64_align_up(al_narrow<int64_t>(bss_size0), int64_t{16}); }, [&]() { return bss_size0; });
  const auto bss_size = al_fx_add(ubss_base, ubss_sz);
  const auto qs_set = xa_be_a64_qs_roots_set(data_forms, nullptr, AlMap{});
  const auto code_forms = al_if((al_len(qs_set) > int64_t{0}), [&]() { return xa_be_a64_qs_rewrite_obj_code(code_forms0, qs_set, nullptr); }, [&]() { return code_forms0; });
  const auto cinfo = xa_be_a64_layout_code_fixpoint(code_forms, int64_t{0}, int64_t{0});
  const auto text_lbls = al_nth(int64_t{1}, cinfo);
  const auto wcode = al_nth(int64_t{2}, cinfo);
  const auto dlay = xa_be_a64_layout_loop(data_forms, int64_t{0}, int64_t{0}, nullptr, AlMap{});
  const auto data_lbls = al_tail(dlay);
  const auto extra_bss0 = xa_be_a64_obj_opt(opts, al_sym("bss-lbls"), nullptr);
  const auto extra_bss = al_if((ubss_sz > int64_t{0}), [&]() { return xa_be_a64_qs_shift_bss_pairs(al_tail(al_tail(dsplit)), ubss_base, extra_bss0); }, [&]() { return extra_bss0; });
  const auto bss_pairs = al_cons(al_cons("xa_bss_base", int64_t{0}), extra_bss);
  const auto bss_lbls = xa_be_a64_obj_bss_map(bss_pairs, AlMap{});
  const auto ext_set0 = xa_be_a64_obj_ext_set(ext_syms, AlMap{});
  const auto apple_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_apple_p(tgt_desc); });
  const auto cres = xa_be_a64_obj_encode_code(
    wcode,
    int64_t{0},
    text_lbls,
    data_lbls,
    bss_lbls,
    ext_set0,
    apple_p,
    nullptr,
    nullptr,
    ext_syms
  );
  const auto text_bytes = al_nth(int64_t{0}, cres);
  const auto all_exts = al_nth(int64_t{2}, cres);
  const auto dres = xa_be_a64_obj_encode_data(
    data_forms,
    int64_t{0},
    text_lbls,
    data_lbls,
    bss_lbls,
    ext_set0,
    nullptr,
    nullptr
  );
  const auto data_bytes = al_head(dres);
  const auto tmap = xa_obj_map_num_trelocs(
    al_nth(int64_t{1}, cres),
    text_lbls,
    data_lbls,
    AlMap{},
    nullptr,
    nullptr
  );
  const auto dmap = xa_obj_map_num_drelocs(
    al_tail(dres),
    text_lbls,
    data_lbls,
    al_nth(int64_t{2}, tmap),
    al_nth(int64_t{1}, tmap),
    nullptr
  );
  const auto text_relocs = al_nth(int64_t{0}, tmap);
  const auto data_relocs = al_nth(int64_t{0}, dmap);
  const auto t_defs = xa_be_a64_obj_collect_defs(
    wcode,
    al_sym("text"),
    text_lbls,
    al_sym("func"),
    AlMap{},
    nullptr
  );
  const auto d_defs = xa_be_a64_obj_collect_defs(
    data_forms,
    al_sym("data"),
    data_lbls,
    al_sym("obj"),
    AlMap{},
    nullptr
  );
  const auto b_defs = xa_be_a64_obj_collect_bss_defs(bss_pairs, AlMap{}, nullptr);
  const auto local_defs = xa_append_fast(
    t_defs,
    xa_append_fast(d_defs, xa_append_fast(b_defs, al_reverse(al_nth(int64_t{1}, dmap))))
  );
  const auto resolved_globals = xa_be_a64_obj_resolve_globals(global_defs, text_lbls, data_lbls, bss_lbls, nullptr);
  const auto os = xa_tgt_os(tgt_desc);
  const auto obj_fmt = xa_tgt_obj_fmt(tgt_desc);
  const auto lib_p = xa_be_a64_obj_opt(opts, al_sym("lib-p"), nullptr);
  const auto lib_pfx = xa_be_a64_obj_opt(opts, al_sym("lib-pfx"), "");
  const auto minos = xa_be_a64_obj_opt(opts, al_sym("minos"), int64_t{0});
  const auto sdk = xa_be_a64_obj_opt(opts, al_sym("sdk"), int64_t{0});
  return xa_obj_mk_bundle(
    "aarch64",
    os,
    obj_fmt,
    lib_p,
    lib_pfx,
    minos,
    sdk,
    text_bytes,
    data_bytes,
    bss_size,
    text_relocs,
    data_relocs,
    local_defs,
    resolved_globals,
    all_exts
  );
}

