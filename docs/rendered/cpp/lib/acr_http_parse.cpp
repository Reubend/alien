// [Alien pure view (cpp) | 149 fns, 4 structs | 39 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_http_parse {

// export: httpheaders, httpcfg, httpparsereq, tcpreq, rdres, statusline, hdrstate, tlshdrres, tlshdrok, tlshdrerr, tlsbufres, tlsbufok, tlsbuftoolarge, tlsbuferr, format-status-line, int-to-hex, starts-with-p, wire-atom-p, sanitize-hdr-str, format-headers-tracked, parse-status-line, read-header-block, read-until-eof-loop, tls-read-header-block, tls-read-exact-body, tls-read-chunked-loop, tls-read-until-eof-loop, read-http-request, read-http-request-from, repeat-http-request, deltamemo, http-intern-method, http-no-ctl-p, http-trim-left, http-trim-right, http-common-prefix-len, try-delta-step, make-prev-req, no-prev-req, tls-read-http-request, http-ascii-lower, http-trim-ows, http-parse-nonneg-int, http-eq-ci-slice-p, http-token-range-p, http-header-has-token-ci-p, http-should-keep-alive-p, http-head-framing-ok-p, http-parse-headers, http-read-exact-body, http-read-chunked, dlsrc, dlfd, dltls, dlres, make-dlres, dlres-tag, dlres-data, dlres-rest, dlres-src, dl-left-ms, read-header-range-dl, read-exact-loop-dl, read-line-crlf-dl, read-chunked-loop-dl, read-chunked-trailers-dl, read-until-eof-dl, httprespheaders, status-no-body-p, status-interim-p, valid-http-status, headers-closes-conn-p, hdrs-closes-conn-p, canonical-content-type-line, format-simple-response, format-http-response-parts, stream-head-wire, strip-framing-loop, copy-str-headers

// namespace net = acr_net  (import acr_net)
// namespace tls = acr_tls  (import acr_tls)
// using namespace acr_http_tls_buf  (import acr_http_tls_buf)

/// Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list.
using HttpHeaders = std::unordered_map<std::string, AlVal /* std::string | std::vector<std::string> */>;

/// Per-server HTTP/1.1 connection and framing configuration.
using HttpCfg = AlMap /* record {:max-body-bytes: int64_t, :max-header-bytes: int64_t, :max-keep-alive-requests: int64_t, :read-timeout-ms: int64_t, :write-timeout-ms: int64_t} */;

/// Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers.
using HttpParseReq = AlMap /* record {:body: std::string, :fd: int64_t, :headers: HttpHeaders, :keep-alive: bool, :method: std::string, :path: std::string, :query: std::string, :tls-conn?: tls::Tlsconnection, :version: std::string, :write-timeout-ms: int64_t} */;

/// Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
/// detail), and rest the bytes already buffered past them.
using RdRes = std::tuple<AlSym, std::string, std::string>;

/// Parsed request line #(tag method path query version); an 'err result carries its detail as method.
using ReqLine = std::tuple<AlSym, std::string, std::string, std::string, std::string>;

/// Parsed status line #(tag version status reason); an 'err result carries its detail as version.
using StatusLine = std::tuple<AlSym, std::string, int64_t, std::string>;

/// Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host).
using HdrState = std::tuple<std::vector<std::string>, bool, bool, bool, bool>;

/// Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection).
struct TlsHdrOk {
  tls::Tlsconnection conn;
  std::string block;
  std::string rest;
};

struct TlsHdrErr {
  tls::Tlsconnection conn;
  AlSym tag;
  std::string detail;
};

using TlsHdrRes = std::variant<TlsHdrOk, TlsHdrErr>;

/// Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection).
struct TlsBufOk {
  tls::Tlsconnection conn;
  std::string data;
  std::string rest;
};

struct TlsBufTooLarge {
  tls::Tlsconnection conn;
  std::string detail;
};

struct TlsBufErr {
  tls::Tlsconnection conn;
  std::string detail;
};

using TlsBufRes = std::variant<TlsBufOk, TlsBufTooLarge, TlsBufErr>;

/// A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read.
struct DlFd {
  int64_t fd;
};

struct DlTls {
  tls::Tlsconnection conn;
};

using DlSrc = std::variant<DlFd, DlTls>;

/// -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
/// 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
struct DlRes {
  AlSym tag;
  std::string data;
  std::string rest;
  DlSrc src;
};

[[nodiscard]] inline DlRes make_dlres(AlSym tag, std::string data, std::string rest, DlSrc src) {
  return DlRes{std::move(tag), std::move(data), std::move(rest), std::move(src)};
}

/// Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
/// complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
/// keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
/// CR ending its line (nil otherwise).
using TcpReq = std::tuple<AlSym, std::string, std::optional<HttpParseReq>, std::string, int64_t, bool, std::optional<std::pair<std::string, std::string>>>;

/// Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection.
using DeltaMemo = std::tuple<std::string, std::string, int64_t, int64_t, std::string>;

/// Response header map accepted by acr-http-response (nil value represents an empty repeated header list).
using HttpRespHeaders = std::unordered_map<std::string, std::optional<AlVal /* std::string | std::vector<std::string> */>>;

struct DlRes;
[[nodiscard]] std::string dl_join(std::vector<std::string> parts);
[[nodiscard]] DlRes delim_dl_loop(DlSrc s, std::vector<std::string> parts, int64_t total, std::string tail, std::string delim, int64_t cap, int64_t dl);
[[nodiscard]] DlRes exact_dl_loop(DlSrc s, std::vector<std::string> parts, int64_t got, int64_t want, int64_t dl);
[[nodiscard]] int64_t common_prefix_len(std::string a, std::string b, int64_t i, int64_t n);

/// Lowercase field bytes without building and concatenating intermediate lists of chunks.
// local
[[nodiscard]] std::string ascii_lower(std::string s) {
  return bytes_ascii_downcase(s);
}

/// Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once).
// local
[[nodiscard]] int64_t trim_left_idx(std::string s, int64_t i, int64_t n) {
  if ((i >= n) ||
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, i);
      return ((b > int64_t{32}) ||
        (!((b == int64_t{32}) || (b == int64_t{9}) || (b == int64_t{13}) || (b == int64_t{10}))));
    }())) {
    return i;
  } else {
    return trim_left_idx(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips.
// local
[[nodiscard]] int64_t trim_right_idx(std::string s, int64_t lo, int64_t hi) {
  if ((hi <= lo) ||
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, al_fx_sub(hi, int64_t{1}));
      return ((b > int64_t{32}) ||
        (!((b == int64_t{32}) || (b == int64_t{9}) || (b == int64_t{13}) || (b == int64_t{10}))));
    }())) {
    return hi;
  } else {
    return trim_right_idx(s, lo, al_fx_sub(hi, int64_t{1}));
  }
}

/// Trims leading and trailing HTTP optional whitespace from s.
// local
[[nodiscard]] std::string trim_ows(std::string s) {
  const auto n = al_len(s);
  const auto lo = trim_left_idx(s, int64_t{0}, n);
  const auto hi = trim_right_idx(s, lo, n);
  if ((lo == int64_t{0}) && (hi == n)) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
/// Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
// local
[[nodiscard]] int64_t parse_uint_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = al_at(s, i);
    if ((b < int64_t{48}) || (b > int64_t{57})) {
      return int64_t{-1};
    } else {
      const auto d = al_fx_sub(b, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return int64_t{-1};
      } else {
        return parse_uint_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    }
  }
}

/// Parses a trimmed non-negative decimal integer string, returning -1 on invalid input.
// local
[[nodiscard]] int64_t parse_nonneg_int(std::string raw) {
  const auto s = trim_ows(raw);
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return int64_t{-1};
  } else {
    return parse_uint_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit.
// local
[[nodiscard]] int64_t hex_digit_val(int64_t b) {
  if ((b >= int64_t{48}) && (b <= int64_t{57})) {
    return al_fx_sub(b, int64_t{48});
  } else if ((b >= int64_t{97}) && (b <= int64_t{102})) {
    return al_fx_sub(b, int64_t{87});
  } else if ((b >= int64_t{65}) && (b <= int64_t{70})) {
    return al_fx_sub(b, int64_t{55});
  } else {
    return int64_t{-1};
  }
}

/// Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions).
// local
[[nodiscard]] bool ctl_byte_p(int64_t b) {
  return (((b < int64_t{32}) && (!(b == int64_t{9}))) || (b == int64_t{127}));
}

/// Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
/// check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
/// carry between byte lanes. The two tests require each lane to be in [32, 126].
// local
[[nodiscard]] bool visible_ascii_word_p(int64_t w) {
  const auto high = int64_t{36170086419038336LL};
  return (((w & high) == int64_t{0}) &&
    ((al_fx_sub((w | high), int64_t{9042521604759584LL}) & high) == high) &&
    ((al_fx_add(w, int64_t{282578800148737LL}) & high) == int64_t{0}));
}

/// Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
/// left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
/// every byte left is visible, and when it fails the exact byte test decides.
// local
[[nodiscard]] bool no_ctl_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_fx_add(i, int64_t{7}) <= n) {
    const auto w = bytes_u56_at(s, i);
    const auto high = int64_t{36170086419038336LL};
    if (((w & high) == int64_t{0}) &&
      ((al_fx_sub((w | high), int64_t{9042521604759584LL}) & high) == high) &&
      ((al_fx_add(w, int64_t{282578800148737LL}) & high) == int64_t{0})) {
      return no_ctl_loop(s, al_fx_add(i, int64_t{7}), n);
    } else {
      return ((!(ctl_byte_p(al_at(s, i)))) && no_ctl_loop(s, al_fx_add(i, int64_t{1}), n));
    }
  } else if ((n >= int64_t{7}) && visible_ascii_word_p(bytes_u56_at(s, al_fx_sub(n, int64_t{7})))) {
    return true;
  } else if (ctl_byte_p(al_at(s, i))) {
    return false;
  } else {
    return no_ctl_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop.
// local
[[nodiscard]] int64_t fast_trim_left(std::string s, int64_t lo, int64_t hi) {
  const auto lo1 = al_if(((lo < hi) && (al_at(s, lo) == int64_t{32})), [&]() { return al_fx_add(lo, int64_t{1}); }, [&]() { return lo; });
  if ((lo1 < hi) && (al_at(s, lo1) <= int64_t{32})) {
    return trim_left_idx(s, lo1, hi);
  } else {
    return lo1;
  }
}

/// Fast OWS right trim: checks the last byte before entering the loop.
// local
[[nodiscard]] int64_t fast_trim_right(std::string s, int64_t lo, int64_t hi) {
  if ((hi > lo) && (al_at(s, al_fx_sub(hi, int64_t{1})) <= int64_t{32})) {
    return trim_right_idx(s, lo, hi);
  } else {
    return hi;
  }
}

/// Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
/// lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
// local
[[nodiscard]] bool fast_no_ctl_p(std::string s, int64_t lo, int64_t hi) {
  const auto vlen = al_fx_sub(hi, lo);
  if (vlen <= int64_t{0}) {
    return true;
  } else if (vlen <= int64_t{7}) {
    if ((hi >= int64_t{7}) && visible_ascii_word_p(bytes_u56_at(s, al_fx_sub(hi, int64_t{7})))) {
      return true;
    } else {
      return no_ctl_loop(s, lo, hi);
    }
  } else if (vlen <= int64_t{14}) {
    if (visible_ascii_word_p(bytes_u56_at(s, lo)) &&
      visible_ascii_word_p(bytes_u56_at(s, al_fx_sub(hi, int64_t{7})))) {
      return true;
    } else {
      return no_ctl_loop(s, lo, hi);
    }
  } else {
    return no_ctl_loop(s, lo, hi);
  }
}

/// Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
/// Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
// local
[[nodiscard]] bool chunk_ext_ok_p(std::string s, int64_t i, int64_t n, bool saw_ws) {
  if (i >= n) {
    return (!saw_ws);
  } else {
    const auto b = al_at(s, i);
    if ((b == int64_t{32}) || (b == int64_t{9})) {
      return chunk_ext_ok_p(s, al_fx_add(i, int64_t{1}), n, true);
    } else if (b == int64_t{59}) {
      return no_ctl_loop(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
/// Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> parse_hex_loop(std::string s, int64_t i, int64_t n, int64_t acc, int64_t digits) {
  if (i >= n) {
    if (digits > int64_t{0}) {
      return std::make_tuple(acc, int64_t{0});
    } else {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    }
  } else {
    const auto v = hex_digit_val(al_at(s, i));
    if (v >= int64_t{0}) {
      if (acc > int64_t{72057594037927935LL}) {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      } else {
        return parse_hex_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{16}), v),
          al_fx_add(digits, int64_t{1})
        );
      }
    } else if ((digits > int64_t{0}) && chunk_ext_ok_p(s, i, n, false)) {
      return std::make_tuple(acc, al_fx_sub(n, i));
    } else {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    }
  }
}

/// Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> parse_hex_int_ext_range(std::string s, int64_t lo, int64_t hi) {
  if (lo >= hi) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    return parse_hex_loop(s, lo, hi, int64_t{0}, int64_t{0});
  }
}

/// Encodes a single 0..15 nibble into its lowercase ASCII hex byte string.
// local
[[nodiscard]] std::string nibble_to_hex(int64_t d) {
  return al_bytes_byte(al_if((d < int64_t{10}), [&]() { return al_fx_add(int64_t{48}, d); }, [&]() { return al_fx_add(int64_t{87}, d); }));
}

/// Builds reversed lowercase hex digit chunks for positive integer n.
// local
[[nodiscard]] std::string int_to_hex_loop(int64_t n, std::vector<std::string> acc) {
  if (n == int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return int_to_hex_loop(
      al_div(n, int64_t{16}),
      al_cons(nibble_to_hex(al_mod(n, int64_t{16})), acc)
    );
  }
}

/// Formats a non-negative integer as a lowercase hexadecimal string.
[[nodiscard]] std::string int_to_hex(int64_t n) {
  if (n <= int64_t{0}) {
    return "0";
  } else {
    return int_to_hex_loop(n, {});
  }
}

/// Returns t if string s begins with prefix.
[[nodiscard]] bool starts_with_p(std::string s, std::string prefix) {
  const auto ns = al_len(s);
  const auto np = al_len(prefix);
  return ((np <= ns) && al_string_eq_at(s, int64_t{0}, prefix));
}

/// Returns the standard HTTP/1.1 reason phrase for status code.
// local
[[nodiscard]] std::string status_reason(int64_t code) {
  const auto xar_case_k = code;
  switch (al_int(xar_case_k)) {
    case int64_t{200}:
    {
      return "OK";
    }
    case int64_t{201}:
    {
      return "Created";
    }
    case int64_t{202}:
    {
      return "Accepted";
    }
    case int64_t{204}:
    {
      return "No Content";
    }
    case int64_t{301}:
    {
      return "Moved Permanently";
    }
    case int64_t{302}:
    {
      return "Found";
    }
    case int64_t{304}:
    {
      return "Not Modified";
    }
    case int64_t{307}:
    {
      return "Temporary Redirect";
    }
    case int64_t{308}:
    {
      return "Permanent Redirect";
    }
    case int64_t{400}:
    {
      return "Bad Request";
    }
    case int64_t{401}:
    {
      return "Unauthorized";
    }
    case int64_t{403}:
    {
      return "Forbidden";
    }
    case int64_t{404}:
    {
      return "Not Found";
    }
    case int64_t{405}:
    {
      return "Method Not Allowed";
    }
    case int64_t{408}:
    {
      return "Request Timeout";
    }
    case int64_t{409}:
    {
      return "Conflict";
    }
    case int64_t{413}:
    {
      return "Content Too Large";
    }
    case int64_t{422}:
    {
      return "Unprocessable Content";
    }
    case int64_t{429}:
    {
      return "Too Many Requests";
    }
    case int64_t{431}:
    {
      return "Request Header Fields Too Large";
    }
    case int64_t{500}:
    {
      return "Internal Server Error";
    }
    case int64_t{501}:
    {
      return "Not Implemented";
    }
    case int64_t{502}:
    {
      return "Bad Gateway";
    }
    case int64_t{503}:
    {
      return "Service Unavailable";
    }
    case int64_t{504}:
    {
      return "Gateway Timeout";
    }
    default: {
      return "OK";
    }
  }
}

/// Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand.
[[nodiscard]] std::string format_status_line(int64_t code) {
  const auto xar_case_k = code;
  switch (al_int(xar_case_k)) {
    case int64_t{200}:
    {
      return "HTTP/1.1 200 OK\r\n";
    }
    case int64_t{201}:
    {
      return "HTTP/1.1 201 Created\r\n";
    }
    case int64_t{202}:
    {
      return "HTTP/1.1 202 Accepted\r\n";
    }
    case int64_t{204}:
    {
      return "HTTP/1.1 204 No Content\r\n";
    }
    case int64_t{301}:
    {
      return "HTTP/1.1 301 Moved Permanently\r\n";
    }
    case int64_t{302}:
    {
      return "HTTP/1.1 302 Found\r\n";
    }
    case int64_t{304}:
    {
      return "HTTP/1.1 304 Not Modified\r\n";
    }
    case int64_t{400}:
    {
      return "HTTP/1.1 400 Bad Request\r\n";
    }
    case int64_t{401}:
    {
      return "HTTP/1.1 401 Unauthorized\r\n";
    }
    case int64_t{403}:
    {
      return "HTTP/1.1 403 Forbidden\r\n";
    }
    case int64_t{404}:
    {
      return "HTTP/1.1 404 Not Found\r\n";
    }
    case int64_t{405}:
    {
      return "HTTP/1.1 405 Method Not Allowed\r\n";
    }
    case int64_t{413}:
    {
      return "HTTP/1.1 413 Content Too Large\r\n";
    }
    case int64_t{431}:
    {
      return "HTTP/1.1 431 Request Header Fields Too Large\r\n";
    }
    case int64_t{500}:
    {
      return "HTTP/1.1 500 Internal Server Error\r\n";
    }
    case int64_t{503}:
    {
      return "HTTP/1.1 503 Service Unavailable\r\n";
    }
    default: {
      const auto c = (((code >= int64_t{100}) && (code <= int64_t{999})) ? code : int64_t{200});
      return al_cat("HTTP/1.1 ", al_str(c), " ", status_reason(c), "\r\n");
    }
  }
}

/// Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
/// lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
/// carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
// local
[[nodiscard]] int64_t ascii_lower_word(int64_t w) {
  return (w | al_shr(((al_fx_add(w, int64_t{17802464409370431LL}) ^ al_fx_add(w, int64_t{10455415605503269LL})) & int64_t{36170086419038336LL}), int64_t{2}));
}

/// Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
/// the raw bytes are ASCII (only A-Z fold, as in the byte step).
// local
[[nodiscard]] bool eq_ci_slice_loop(std::string raw, int64_t lo, std::string target, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if ((al_fx_add(i, int64_t{7}) <= n) &&
    ((bytes_u56_at(raw, al_fx_add(lo, i)) & int64_t{36170086419038336LL}) == int64_t{0})) {
    return ((ascii_lower_word(bytes_u56_at(raw, al_fx_add(lo, i))) == bytes_u56_at(target, i)) &&
      eq_ci_slice_loop(raw, lo, target, al_fx_add(i, int64_t{7}), n));
  } else {
    const auto b0 = al_at(raw, al_fx_add(lo, i));
    const auto b = al_if(((b0 >= int64_t{65}) && (b0 <= int64_t{90})), [&]() { return al_fx_add(b0, int64_t{32}); }, [&]() { return b0; });
    return ((b == al_at(target, i)) && eq_ci_slice_loop(raw, lo, target, al_fx_add(i, int64_t{1}), n));
  }
}

/// Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively.
// local
[[nodiscard]] bool eq_ci_slice_p(std::string raw, int64_t lo, int64_t hi, std::string target) {
  const auto n = al_len(target);
  return ((al_fx_sub(hi, lo) == n) &&
    (al_string_eq_at(raw, lo, target) || eq_ci_slice_loop(raw, lo, target, int64_t{0}, n)));
}

/// Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
/// length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
/// folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
// local
[[nodiscard]] bool ci_name_eq_loop(std::string raw, int64_t lo, std::string target, int64_t i, int64_t n) {
  if (al_fx_add(i, int64_t{4}) <= n) {
    return (((al_bytes_u32_at(raw, al_fx_add(lo, i)) | int64_t{538976288}) == al_bytes_u32_at(target, i)) &&
      ci_name_eq_loop(raw, lo, target, al_fx_add(i, int64_t{4}), n));
  } else if (i < n) {
    return (((al_at(raw, al_fx_add(lo, i)) | int64_t{32}) == al_at(target, i)) &&
      ci_name_eq_loop(raw, lo, target, al_fx_add(i, int64_t{1}), n));
  } else {
    return true;
  }
}

/// Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop).
// local
[[nodiscard]] std::optional<std::string> ci_name_match(std::string raw, int64_t lo, std::string target) {
  if (ci_name_eq_loop(raw, lo, target, int64_t{0}, al_len(target))) {
    return target;
  } else {
    return std::nullopt;
  }
}

/// Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
/// name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
// local
[[nodiscard]] std::optional<std::string> common_header_name(std::string raw, int64_t lo, int64_t hi) {
  const auto xar_case_k = al_fx_sub(hi, lo);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      {
        return ci_name_match(raw, lo, "host");
      }
      case int64_t{6}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{97}) {
          return ci_name_match(raw, lo, "accept");
        } else if (b == int64_t{99}) {
          return ci_name_match(raw, lo, "cookie");
        } else if (b == int64_t{111}) {
          return ci_name_match(raw, lo, "origin");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{7}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{114}) {
          return ci_name_match(raw, lo, "referer");
        } else if (b == int64_t{117}) {
          return ci_name_match(raw, lo, "upgrade");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{10}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{99}) {
          return ci_name_match(raw, lo, "connection");
        } else if (b == int64_t{117}) {
          return ci_name_match(raw, lo, "user-agent");
        } else if (b == int64_t{115}) {
          return ci_name_match(raw, lo, "set-cookie");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{12}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{99}) {
          return ci_name_match(raw, lo, "content-type");
        } else if (b == int64_t{120}) {
          return ci_name_match(raw, lo, "x-request-id");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{13}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{97}) {
          return ci_name_match(raw, lo, "authorization");
        } else if (b == int64_t{99}) {
          return ci_name_match(raw, lo, "cache-control");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{14}:
      {
        return ci_name_match(raw, lo, "content-length");
      }
      case int64_t{15}:
      {
        const auto b = (al_at(raw, lo) | int64_t{32});
        if (b == int64_t{97}) {
          return ci_name_match(raw, lo, "accept-encoding");
        } else if (b == int64_t{120}) {
          return ci_name_match(raw, lo, "x-forwarded-for");
        } else {
          return std::nullopt;
        }
      }
      case int64_t{17}:
      {
        return ci_name_match(raw, lo, "transfer-encoding");
      }
      default: break;
    }
  }
  return std::nullopt;
}

/// Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
/// !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
// local
[[nodiscard]] bool tchar_p(int64_t b) {
  if (b >= int64_t{97}) {
    return ((b <= int64_t{122}) || (b == int64_t{124}) || (b == int64_t{126}));
  } else if (b >= int64_t{65}) {
    return ((b <= int64_t{90}) || (b == int64_t{94}) || (b == int64_t{95}) || (b == int64_t{96}));
  } else if (b >= int64_t{48}) {
    return (b <= int64_t{57});
  } else {
    return ((b == int64_t{45}) ||
      (b == int64_t{46}) ||
      (b == int64_t{33}) ||
      (b == int64_t{35}) ||
      (b == int64_t{36}) ||
      (b == int64_t{37}) ||
      (b == int64_t{38}) ||
      (b == int64_t{39}) ||
      (b == int64_t{42}) ||
      (b == int64_t{43}));
  }
}

/// Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
/// nearly every field-name byte, are tested inline before the full tchar-p class test.
// local
[[nodiscard]] bool token_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto b = al_at(s, i);
    const auto f = (b | int64_t{32});
    return ((((f >= int64_t{97}) && (f <= int64_t{122})) || (b == int64_t{45}) || tchar_p(b)) &&
      token_loop(s, al_fx_add(i, int64_t{1}), n));
  }
}

/// Returns t if s[lo..hi) is a non-empty RFC 9110 token.
// local
[[nodiscard]] bool token_range_p(std::string s, int64_t lo, int64_t hi) {
  return ((lo < hi) && token_loop(s, lo, hi));
}

/// Validate unknown field names before normalizing; a known name already proves token syntax.
// local
[[nodiscard]] std::optional<std::string> parse_header_name(std::string raw, int64_t lo, int64_t hi) {
  const auto known = common_header_name(raw, lo, hi);
  if (al_truthy(known)) {
    return al_narrow<std::optional<std::string>>(known);
  } else if (token_range_p(raw, lo, hi)) {
    return ascii_lower(al_sub(raw, lo, hi));
  } else {
    return std::nullopt;
  }
}

/// Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL).
// local
[[nodiscard]] bool atom_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto b = al_at(s, i);
    return ((b <= int64_t{32}) || (b == int64_t{127}));
  }())) {
    return false;
  } else {
    return atom_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host.
[[nodiscard]] bool wire_atom_p(std::string s) {
  return (al_is_str(s) && (al_len(s) > int64_t{0}) && atom_loop(s, int64_t{0}, al_len(s)));
}

/// Returns t if every LF found in s at or after pos is directly preceded by CR.
// local
[[nodiscard]] bool lf_paired_loop(std::string s, int64_t pos) {
  const auto i = al_bytes_find_byte(s, pos, int64_t{10});
  if (i < int64_t{0}) {
    return true;
  } else if ((i == int64_t{0}) || (!(al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{13}))) {
    return false;
  } else {
    return lf_paired_loop(s, al_fx_add(i, int64_t{1}));
  }
}

/// Returns t if every CR found in s[pos..n) is directly followed by LF.
// local
[[nodiscard]] bool cr_paired_loop(std::string s, int64_t pos, int64_t n) {
  const auto i = al_bytes_find_byte(s, pos, int64_t{13});
  if (i < int64_t{0}) {
    return true;
  } else if ((al_fx_add(i, int64_t{1}) >= n) || (!(al_at(s, al_fx_add(i, int64_t{1})) == int64_t{10}))) {
    return false;
  } else {
    return cr_paired_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
/// honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
// local
[[nodiscard]] bool head_framing_ok_p(std::string blk) {
  return ((al_bytes_find_byte(blk, int64_t{0}, int64_t{0}) < int64_t{0}) &&
    cr_paired_loop(blk, int64_t{0}, al_len(blk)) &&
    lf_paired_loop(blk, int64_t{0}));
}

/// Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order.
// local
[[nodiscard]] std::vector<std::string> dup_chunks_loop(std::vector<std::string> rev_extras, std::vector<std::string> acc) {
  if (al_list_empty(rev_extras)) {
    return acc;
  } else {
    return dup_chunks_loop(al_tail(rev_extras), al_cons(", ", al_cons(al_head(rev_extras), acc)));
  }
}

/// Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
/// a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
// local
[[nodiscard]] HttpHeaders merge_dups_loop(HttpHeaders acc, std::unordered_map<std::string, std::vector<std::string>> dups, std::vector<std::string> keys) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto cur = al_get(acc, k);
    const auto first = al_if(al_is_str(cur), [&]() { return cur; }, [&]() { return ""; });
    const auto nv = al_if(al_equal(k, "set-cookie"), [&]() { return al_cons(first, al_reverse(al_get(dups, k))); }, [&]() { return al_bytes_concat(al_cons(first, dup_chunks_loop(al_narrow<std::vector<std::string>>(al_get(dups, k)), {}))); });
    return merge_dups_loop(al_put(acc, k, nv), dups, al_tail(keys));
  }
}

/// Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
/// fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
/// The first CR must be followed by LF within the range; token and value checks reject bare LF and
/// obs-fold. The final field line ends at n because the caller has already found the head delimiter.
// local
[[nodiscard]] std::optional<HttpHeaders> parse_headers_loop(std::string raw, int64_t pos, int64_t n, HttpHeaders acc, std::optional<std::unordered_map<std::string, std::vector<std::string>>> dups, bool reject_dup_host) {
  if (pos >= n) {
    if (al_is_null(dups)) {
      return acc;
    } else {
      return merge_dups_loop(acc, (*dups), al_map_keys(dups));
    }
  } else {
    const auto cr = al_bytes_find_byte(raw, pos, int64_t{13});
    const auto eol = al_if(((cr >= int64_t{0}) && (cr < n)), [&]() { return cr; }, [&]() { return n; });
    const auto next_pos = al_fx_add(eol, int64_t{2});
    if ((eol < n) &&
      ((al_fx_add(eol, int64_t{1}) >= n) ||
        (!(al_at(raw, al_fx_add(eol, int64_t{1})) == int64_t{10})))) {
      return std::nullopt;
    } else if (eol == pos) {
      return parse_headers_loop(raw, next_pos, n, acc, dups, reject_dup_host);
    } else {
      const auto colon = al_bytes_find_byte(raw, pos, int64_t{58});
      const auto k = al_if(((colon > pos) && (colon < eol)), [&]() { return parse_header_name(raw, pos, colon); }, [&]() { return nullptr; });
      if (al_is_null(k) || (!(fast_no_ctl_p(raw, al_fx_add(colon, int64_t{1}), eol)))) {
        return std::nullopt;
      } else {
        const auto vlo = fast_trim_left(raw, al_fx_add(colon, int64_t{1}), eol);
        const auto vhi = fast_trim_right(raw, vlo, eol);
        const auto v = [&]() -> AlVal {
          if (vlo >= vhi) {
            return "";
          } else if (al_equal(k, "connection") &&
            (al_fx_sub(vhi, vlo) == int64_t{10}) &&
            al_string_eq_at(raw, vlo, "keep-alive")) {
            return "keep-alive";
          } else if (al_equal(k, "connection") &&
            (al_fx_sub(vhi, vlo) == int64_t{5}) &&
            al_string_eq_at(raw, vlo, "close")) {
            return "close";
          } else {
            return al_sub(raw, vlo, vhi);
          }
        }();
        if (al_is_null(al_get(acc, k))) {
          return parse_headers_loop(raw, next_pos, n, al_put(acc, k, v), dups, reject_dup_host);
        } else if (reject_dup_host && al_equal(k, "host")) {
          return std::nullopt;
        } else {
          const auto extras = al_if(al_is_null(dups), [&]() { return AlMap{}; }, [&]() { return dups; });
          return parse_headers_loop(
            raw,
            next_pos,
            n,
            acc,
            al_put(extras, k, al_cons(v, al_get(extras, k))),
            reject_dup_host
          );
        }
      }
    }
  }
}

/// Returns a canonical static method string when raw[lo..hi) matches a common HTTP method.
// local
[[nodiscard]] std::string intern_method(std::string raw, int64_t lo, int64_t hi) {
  const auto n = al_fx_sub(hi, lo);
  if ((n == int64_t{3}) && al_string_eq_at(raw, lo, "GET")) {
    return "GET";
  } else if ((n == int64_t{4}) && al_string_eq_at(raw, lo, "POST")) {
    return "POST";
  } else if ((n == int64_t{4}) && al_string_eq_at(raw, lo, "HEAD")) {
    return "HEAD";
  } else if ((n == int64_t{3}) && al_string_eq_at(raw, lo, "PUT")) {
    return "PUT";
  } else if ((n == int64_t{6}) && al_string_eq_at(raw, lo, "DELETE")) {
    return "DELETE";
  } else {
    return al_sub(raw, lo, hi);
  }
}

/// Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity.
[[nodiscard]] std::string http_intern_method(std::string m) {
  if (al_equal(m, "GET")) {
    return "GET";
  } else if (al_equal(m, "POST")) {
    return "POST";
  } else if (al_equal(m, "HEAD")) {
    return "HEAD";
  } else if (al_equal(m, "PUT")) {
    return "PUT";
  } else if (al_equal(m, "DELETE")) {
    return "DELETE";
  } else {
    return m;
  }
}

/// Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes).
[[nodiscard]] bool http_no_ctl_p(std::string s, int64_t lo, int64_t hi) {
  return no_ctl_loop(s, lo, hi);
}

/// Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values).
[[nodiscard]] int64_t http_trim_left(std::string s, int64_t lo, int64_t hi) {
  return trim_left_idx(s, lo, hi);
}

/// Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values).
[[nodiscard]] int64_t http_trim_right(std::string s, int64_t lo, int64_t hi) {
  return trim_right_idx(s, lo, hi);
}

/// Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches).
[[nodiscard]] int64_t http_common_prefix_len(std::string a, std::string b, int64_t i, int64_t n) {
  return common_prefix_len(a, b, i, n);
}

/// Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0.
// local
[[nodiscard]] std::string intern_version(std::string raw, int64_t lo, int64_t hi) {
  const auto n = al_fx_sub(hi, lo);
  if ((n == int64_t{8}) && al_string_eq_at(raw, lo, "HTTP/1.1")) {
    return "HTTP/1.1";
  } else if ((n == int64_t{8}) && al_string_eq_at(raw, lo, "HTTP/1.0")) {
    return "HTTP/1.0";
  } else {
    return al_sub(raw, lo, hi);
  }
}

/// Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit.
// local
[[nodiscard]] bool http1_version_range_p(std::string raw, int64_t lo, int64_t hi) {
  return ((al_fx_sub(hi, lo) == int64_t{8}) &&
    al_string_eq_at(raw, lo, "HTTP/1.") &&
    al_truthy([&]() -> AlVal {
      const auto d = al_at(raw, al_fx_add(lo, int64_t{7}));
      return ((d >= int64_t{48}) && (d <= int64_t{57}));
    }()));
}

/// Validate the bounded request target while finding its first '?'. Return end when there is no query.
// local
[[nodiscard]] int64_t request_query_offset(std::string raw, int64_t pos, int64_t end) {
  if (pos >= end) {
    return end;
  } else {
    const auto b = al_at(raw, pos);
    if ((b <= int64_t{32}) || (b == int64_t{127})) {
      return int64_t{-1};
    } else if (b == int64_t{63}) {
      if (atom_loop(raw, al_fx_add(pos, int64_t{1}), end)) {
        return pos;
      } else {
        return int64_t{-1};
      }
    } else {
      return request_query_offset(raw, al_fx_add(pos, int64_t{1}), end);
    }
  }
}

/// Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
/// repeats the previous one on the connection shares its string and needs no record update.
// local
[[nodiscard]] std::string reuse_range(std::string raw, int64_t lo, int64_t hi, std::string old) {
  if ((al_len(old) == al_fx_sub(hi, lo)) && al_string_eq_at(raw, lo, old)) {
    return old;
  } else {
    return al_sub(raw, lo, hi);
  }
}

/// The fixed-width HTTP version places the second space without scanning the target twice.
/// Common methods prove their token by matching the literal; other methods still need validation.
/// old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
// local
[[nodiscard]] ReqLine parse_request_line_range(std::string raw, int64_t start, int64_t n, std::string old_path, std::string old_query) {
  const auto known = [&]() -> AlVal {
    if (al_string_eq_at(raw, start, "GET ")) {
      return "GET";
    } else if (al_string_eq_at(raw, start, "POST ")) {
      return "POST";
    } else if (al_string_eq_at(raw, start, "HEAD ")) {
      return "HEAD";
    } else if (al_string_eq_at(raw, start, "PUT ")) {
      return "PUT";
    } else {
      return nullptr;
    }
  }();
  const auto sp1 = al_if(al_is_null(known), [&]() { return al_bytes_find_byte(raw, start, int64_t{32}); }, [&]() { return al_fx_add(start, al_len(known)); });
  const auto tlo = al_fx_add(sp1, int64_t{1});
  const auto sp2 = al_fx_sub(n, int64_t{9});
  if (!((sp1 > start) &&
    (tlo < sp2) &&
    (al_at(raw, sp2) == int64_t{32}) &&
    (al_truthy(known) || token_range_p(raw, start, sp1)) &&
    http1_version_range_p(raw, al_fx_add(sp2, int64_t{1}), n))) {
    return std::make_tuple(al_sym("err"), "bad request line", "", "", "");
  } else {
    const auto qidx = request_query_offset(raw, tlo, sp2);
    if (qidx < int64_t{0}) {
      return std::make_tuple(al_sym("err"), "bad request line", "", "", "");
    } else {
      return std::make_tuple(
        al_sym("ok"),
        (al_is_null(known) ? al_str(intern_method(raw, start, sp1)) : al_str(known)),
        reuse_range(raw, tlo, qidx, old_path),
        ((qidx == sp2) ? al_str("") : al_str(reuse_range(raw, al_fx_add(qidx, int64_t{1}), sp2, old_query))),
        [&]() -> AlVal {
          const auto xar_case_k = al_at(raw, al_fx_sub(n, int64_t{1}));
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{49}:
              {
                return "HTTP/1.1";
              }
              case int64_t{48}:
              {
                return "HTTP/1.0";
              }
              default: break;
            }
          }
          return al_sub(raw, al_fx_add(sp2, int64_t{1}), n);
        }()
      );
    }
  }
}

/// Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999.
// local
[[nodiscard]] bool status_code_digits_p(std::string s, int64_t lo, int64_t hi) {
  return ((al_fx_sub(hi, lo) == int64_t{3}) &&
    al_truthy([&]() -> AlVal {
      const auto d0 = al_at(s, lo);
      const auto d1 = al_at(s, al_fx_add(lo, int64_t{1}));
      const auto d2 = al_at(s, al_fx_add(lo, int64_t{2}));
      return ((d0 >= int64_t{49}) &&
        (d0 <= int64_t{57}) &&
        (d1 >= int64_t{48}) &&
        (d1 <= int64_t{57}) &&
        (d2 >= int64_t{48}) &&
        (d2 <= int64_t{57}));
    }()));
}

/// Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 "").
[[nodiscard]] StatusLine parse_status_line(std::string line) {
  const auto n = al_len(line);
  const auto sp1 = al_bytes_find_byte(line, int64_t{0}, int64_t{32});
  if ((sp1 <= int64_t{0}) || (!(http1_version_range_p(line, int64_t{0}, sp1)))) {
    return std::make_tuple(al_sym("err"), "bad status line", int64_t{0}, "");
  } else {
    const auto sp2 = al_bytes_find_byte(line, al_fx_add(sp1, int64_t{1}), int64_t{32});
    const auto code_lo = al_fx_add(sp1, int64_t{1});
    const auto code_hi = al_if((sp2 >= int64_t{0}), [&]() { return sp2; }, [&]() { return n; });
    const auto rlo = al_if((sp2 >= int64_t{0}), [&]() { return al_fx_add(sp2, int64_t{1}); }, [&]() { return n; });
    if ((!(status_code_digits_p(line, code_lo, code_hi))) || (!(no_ctl_loop(line, rlo, n)))) {
      return std::make_tuple(al_sym("err"), "invalid status code", int64_t{0}, "");
    } else {
      const auto code = al_fx_add(al_fx_mul(al_fx_sub(al_at(line, code_lo), int64_t{48}), int64_t{100}), al_fx_add(al_fx_mul(al_fx_sub(al_at(line, al_fx_add(code_lo, int64_t{1})), int64_t{48}), int64_t{10}), al_fx_sub(al_at(line, al_fx_add(code_lo, int64_t{2})), int64_t{48})));
      return std::make_tuple(
        al_sym("ok"),
        intern_version(line, int64_t{0}, sp1),
        code,
        ((rlo < n) ? al_str(al_sub(line, rlo, n)) : al_str(""))
      );
    }
  }
}

/// Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower.
// local
[[nodiscard]] bool header_has_token_ci_loop(std::string val, int64_t pos, int64_t n, std::string target_lower) {
  if (pos >= n) {
    return false;
  } else {
    const auto comma = al_bytes_find_byte(val, pos, int64_t{44});
    const auto seg_end = al_if((comma >= int64_t{0}), [&]() { return comma; }, [&]() { return n; });
    const auto lo = trim_left_idx(val, pos, seg_end);
    const auto hi = trim_right_idx(val, lo, seg_end);
    if (eq_ci_slice_p(val, lo, hi, target_lower)) {
      return true;
    } else if (comma < int64_t{0}) {
      return false;
    } else {
      return header_has_token_ci_loop(val, al_fx_add(comma, int64_t{1}), n, target_lower);
    }
  }
}

/// Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive).
// local
[[nodiscard]] bool header_has_token_ci_p(std::string val, std::string target_lower) {
  return header_has_token_ci_loop(val, int64_t{0}, al_len(val), target_lower);
}

/// Determines whether an HTTP connection should be kept alive given version and lowercased headers.
// local
[[nodiscard]] bool should_keep_alive_p(std::string version, HttpHeaders headers) {
  const auto conn0 = al_get(headers, "connection");
  const auto conn = al_if(al_is_str(conn0), [&]() { return conn0; }, [&]() { return ""; });
  if (al_is_null(conn) || (al_len(conn) == int64_t{0})) {
    return (!(al_equal(version, "HTTP/1.0")));
  } else if (al_equal(conn, "keep-alive") || al_equal(conn, "Keep-Alive")) {
    return true;
  } else if (al_equal(conn, "close") || al_equal(conn, "Close")) {
    return false;
  } else if (header_has_token_ci_p(conn, "close")) {
    return false;
  } else if (al_equal(version, "HTTP/1.0")) {
    return header_has_token_ci_p(conn, "keep-alive");
  } else {
    return true;
  }
}

/// Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
/// duplicate Host lines are rejected separately.
// local
[[nodiscard]] bool host_name_byte_p(int64_t b) {
  if (b >= int64_t{97}) {
    return ((b <= int64_t{122}) || (b == int64_t{126}));
  } else if (b >= int64_t{65}) {
    return ((b <= int64_t{90}) || (b == int64_t{95}));
  } else if (b >= int64_t{48}) {
    return ((b <= int64_t{57}) || (b == int64_t{59}) || (b == int64_t{61}));
  } else {
    return ((b == int64_t{45}) ||
      (b == int64_t{46}) ||
      (b == int64_t{33}) ||
      (b == int64_t{36}) ||
      ((b >= int64_t{38}) && (b <= int64_t{44})));
  }
}

/// Validates a URI registered name in place, including well-formed percent escapes.
// local
[[nodiscard]] bool host_name_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto b = al_at(s, i);
    if (host_name_byte_p(b)) {
      return host_name_loop(s, al_fx_add(i, int64_t{1}), n);
    } else if (b == int64_t{37}) {
      return ((al_fx_add(i, int64_t{2}) < n) &&
        (hex_digit_val(al_at(s, al_fx_add(i, int64_t{1}))) >= int64_t{0}) &&
        (hex_digit_val(al_at(s, al_fx_add(i, int64_t{2}))) >= int64_t{0}) &&
        host_name_loop(s, al_fx_add(i, int64_t{3}), n));
    } else {
      return false;
    }
  }
}

/// Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar.
// local
[[nodiscard]] bool host_port_loop(std::string s, int64_t i, int64_t n) {
  return ((i >= n) ||
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, i);
      return ((b >= int64_t{48}) && (b <= int64_t{57}) && host_port_loop(s, al_fx_add(i, int64_t{1}), n));
    }()));
}

/// Checks the nonempty address suffix of an IPvFuture literal.
// local
[[nodiscard]] bool host_future_address_loop(std::string s, int64_t i, int64_t end) {
  return ((i >= end) ||
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, i);
      return al_and(
        (host_name_byte_p(b) || (b == int64_t{58})),
        [&]() -> AlVal {
          return host_future_address_loop(s, al_fx_add(i, int64_t{1}), end);
        }
      );
    }()));
}

/// Checks the hex version before the separating dot in a bracketed IPvFuture literal.
// local
[[nodiscard]] bool host_future_version_loop(std::string s, int64_t i, int64_t end) {
  return ((i < end) &&
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, i);
      if (hex_digit_val(b) >= int64_t{0}) {
        return host_future_version_loop(s, al_fx_add(i, int64_t{1}), end);
      } else if (b == int64_t{46}) {
        return ((i > int64_t{2}) &&
          (al_fx_add(i, int64_t{1}) < end) &&
          host_future_address_loop(s, al_fx_add(i, int64_t{1}), end));
      } else {
        return nullptr;
      }
    }()));
}

/// Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals.
// local
[[nodiscard]] bool host_ip_literal_p(std::string s, int64_t end) {
  const auto first = al_at_c<1>(s);
  if ((first == int64_t{86}) || (first == int64_t{118})) {
    return host_future_version_loop(s, int64_t{2}, end);
  } else {
    const auto literal = al_sub(s, int64_t{0}, al_fx_add(end, int64_t{1}));
    return ((al_bytes_find_byte(literal, int64_t{1}, int64_t{58}) >= int64_t{0}) &&
      al_truthy(tls::acr_tls_hostname_match(literal, al_list(literal), "", true)));
  }
}

/// Detects an explicit target authority, for which an empty Host field is not valid.
// local
[[nodiscard]] bool target_authority_p(std::string method, std::string path) {
  return (al_equal(method, "CONNECT") ||
    ((!(starts_with_p(path, "/"))) &&
      al_truthy([&]() -> AlVal {
        const auto colon = al_bytes_find_byte(path, int64_t{0}, int64_t{58});
        const auto first = al_fx_add(colon, int64_t{3});
        return ((colon > int64_t{0}) &&
          al_string_eq_at(path, colon, "://") &&
          (first < al_len(path)) &&
          (!(al_at(path, first) == int64_t{47})));
      }())));
}

/// t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
/// connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
/// them alone, so a client repeating its Host is not validated again on every request.
// local
[[nodiscard]] bool host_repeats_p(std::optional<HttpParseReq> pr, HttpHeaders headers) {
  if (al_is_null(pr)) {
    return false;
  } else {
    const auto h = al_get(headers, "host");
    const auto ph = al_get(al_get(pr, al_sym(":headers")), "host");
    return (al_is_str(h) && al_is_str(ph) && (al_len(h) > int64_t{0}) && al_equal(h, ph));
  }
}

/// Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
/// may carry an explicitly empty value. The header parser has already removed outer OWS.
// local
[[nodiscard]] bool request_host_ok_p(std::string version, std::string method, std::string path, HttpHeaders headers) {
  const auto host = al_get(headers, "host");
  if (!al_is_str(host)) {
    if (al_is_null(host)) {
      return al_equal(version, "HTTP/1.0");
    } else {
      return false;
    }
  } else {
    const auto n = al_len(host);
    if (n == int64_t{0}) {
      return (!(target_authority_p(method, path)));
    } else if (al_at_c<0>(host) == int64_t{91}) {
      const auto end = al_bytes_find_byte(host, int64_t{1}, int64_t{93});
      const auto after = al_fx_add(end, int64_t{1});
      return ((end > int64_t{1}) &&
        host_ip_literal_p(host, end) &&
        ((after == n) ||
          ((al_at(host, after) == int64_t{58}) &&
            host_port_loop(host, al_fx_add(after, int64_t{1}), n))));
    } else {
      const auto colon = al_bytes_find_byte(host, int64_t{0}, int64_t{58});
      const auto end = al_if((colon < int64_t{0}), [&]() { return n; }, [&]() { return colon; });
      return ((end > int64_t{0}) &&
        host_name_loop(host, int64_t{0}, end) &&
        ((end == n) || host_port_loop(host, al_fx_add(end, int64_t{1}), n)));
    }
  }
}

/// Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n".
// local
// effects: !io
[[nodiscard]] std::tuple<AlSym, std::string, int64_t, int64_t> read_header_range_gather(int64_t fd, std::vector<std::string> parts, int64_t pending, std::string tail, int64_t max_bytes, int64_t timeout_ms) {
  if (pending >= al_fx_add(max_bytes, int64_t{4})) {
    return std::make_tuple(al_sym("too-large"), "header too large", int64_t{0}, int64_t{0});
  } else {
    const auto rem = al_fx_sub(al_fx_add(max_bytes, int64_t{4}), pending);
    const auto want = al_if((rem < int64_t{4096}), [&]() { return rem; }, [&]() { return int64_t{4096}; });
    const auto chunk = net::acr_tcp_read_opt(fd, want, timeout_ms);
    if (al_is_null(chunk)) {
      return std::make_tuple(al_sym("timeout"), "header read timeout", int64_t{0}, int64_t{0});
    } else if (al_len(chunk) == int64_t{0}) {
      if (pending == int64_t{0}) {
        return std::make_tuple(al_sym("eof"), "clean eof", int64_t{0}, int64_t{0});
      } else {
        return std::make_tuple(
          al_sym("eof-partial"),
          "unexpected eof in headers",
          int64_t{0},
          int64_t{0}
        );
      }
    } else {
      const auto probe = al_if((al_len(tail) == int64_t{0}), [&]() { return chunk; }, [&]() { return al_cat(tail, chunk); });
      const auto k = al_string_find(probe, "\r\n\r\n", int64_t{0});
      const auto next_parts = al_cons(chunk, parts);
      const auto next_pending = al_fx_add(pending, al_len(chunk));
      if (k >= int64_t{0}) {
        const auto idx = al_fx_add(al_fx_sub(pending, al_len(tail)), k);
        if (idx > max_bytes) {
          return std::make_tuple(al_sym("too-large"), "header too large", int64_t{0}, int64_t{0});
        } else {
          return std::make_tuple(al_sym("ok"), dl_join(next_parts), idx, int64_t{0});
        }
      } else {
        return read_header_range_gather(
          fd,
          next_parts,
          next_pending,
          tls_tail(probe, int64_t{3}),
          max_bytes,
          timeout_ms
        );
      }
    }
  }
}

/// Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
/// linearly via chunk lists and join once when "\r\n\r\n" arrives.
// local
// effects: !io
[[nodiscard]] std::tuple<AlSym, std::string, int64_t, int64_t> read_header_range(int64_t fd, std::string buf, int64_t start, int64_t max_bytes, int64_t timeout_ms, int64_t scan_from) {
  const auto blen = al_len(buf);
  const auto pending = al_fx_sub(blen, start);
  const auto idx = ((pending == int64_t{0}) ? int64_t{-1} : al_string_find(buf, "\r\n\r\n", scan_from));
  if (idx >= int64_t{0}) {
    if (al_fx_sub(idx, start) > max_bytes) {
      return std::make_tuple(al_sym("too-large"), "header too large", int64_t{0}, int64_t{0});
    } else {
      return std::make_tuple(al_sym("ok"), buf, idx, start);
    }
  } else if (pending >= al_fx_add(max_bytes, int64_t{4})) {
    return std::make_tuple(al_sym("too-large"), "header too large", int64_t{0}, int64_t{0});
  } else if (pending == int64_t{0}) {
    return read_header_range_gather(fd, {}, int64_t{0}, "", max_bytes, timeout_ms);
  } else {
    const auto head = al_if((start == int64_t{0}), [&]() { return buf; }, [&]() { return al_sub(buf, start, blen); });
    return read_header_range_gather(
      fd,
      std::vector<std::string>{head},
      pending,
      tls_tail(head, int64_t{3}),
      max_bytes,
      timeout_ms
    );
  }
}

/// Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible.
// local
[[nodiscard]] std::string after_header(std::string buf, int64_t idx) {
  const auto start = al_fx_add(idx, int64_t{4});
  const auto n = al_len(buf);
  if (start == n) {
    return "";
  } else {
    return al_sub(buf, start, n);
  }
}

/// Materializes both parts for consumers that need an independent header string.
// effects: !io
[[nodiscard]] RdRes read_header_block(int64_t fd, std::string buf, int64_t max_bytes, int64_t timeout_ms, int64_t scan_from) {
  const auto hr = read_header_range(fd, buf, int64_t{0}, max_bytes, timeout_ms, scan_from);
  if (al_eq(al_at_c<0>(hr), al_sym("ok"))) {
    return std::make_tuple(
      al_sym("ok"),
      al_sub(al_at_c<1>(hr), int64_t{0}, al_at_c<2>(hr)),
      after_header(al_at_c<1>(hr), al_at_c<2>(hr))
    );
  } else {
    return std::make_tuple(al_at_c<0>(hr), al_at_c<1>(hr), "");
  }
}

/// Reads remaining bytes into reversed chunk list until exactly want bytes are collected.
// local
// effects: !io
[[nodiscard]] RdRes read_exact_loop(int64_t fd, int64_t want, int64_t got, int64_t timeout_ms, std::vector<std::string> chunks) {
  if (got >= want) {
    return std::make_tuple(al_sym("ok"), al_bytes_concat(al_reverse(chunks)), "");
  } else {
    const auto rem = al_fx_sub(want, got);
    const auto ask = al_if((rem < int64_t{16384}), [&]() { return rem; }, [&]() { return int64_t{16384}; });
    const auto chunk = net::acr_tcp_read_opt(fd, ask, timeout_ms);
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return std::make_tuple(al_sym("err"), "unexpected eof or timeout reading body", "");
    } else {
      return read_exact_loop(
        fd,
        want,
        al_fx_add(got, al_len(chunk)),
        timeout_ms,
        al_cons(chunk, chunks)
      );
    }
  }
}

/// Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail "").
// local
// effects: !io
[[nodiscard]] RdRes read_exact_body(int64_t fd, std::string buf, int64_t want, int64_t timeout_ms) {
  const auto blen = al_len(buf);
  if (want <= int64_t{0}) {
    return std::make_tuple(al_sym("ok"), "", buf);
  } else if (blen >= want) {
    return std::make_tuple(al_sym("ok"), al_sub(buf, int64_t{0}, want), al_sub(buf, want, blen));
  } else if (blen == int64_t{0}) {
    return read_exact_loop(fd, want, int64_t{0}, timeout_ms, {});
  } else {
    return read_exact_loop(fd, want, blen, timeout_ms, std::vector<std::string>{buf});
  }
}

/// Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n".
// local
// effects: !io
[[nodiscard]] RdRes read_line_crlf_gather(int64_t fd, std::vector<std::string> parts, int64_t total, std::string tail, int64_t max_line, int64_t timeout_ms) {
  if (total >= al_fx_add(max_line, int64_t{2})) {
    return std::make_tuple(al_sym("err"), "line too long", "");
  } else {
    const auto rem = al_fx_sub(al_fx_add(max_line, int64_t{2}), total);
    const auto want = al_if((rem < int64_t{1024}), [&]() { return rem; }, [&]() { return int64_t{1024}; });
    const auto chunk = net::acr_tcp_read_opt(fd, want, timeout_ms);
    if (al_is_null(chunk) || (al_len(chunk) == int64_t{0})) {
      return std::make_tuple(al_sym("err"), "unexpected eof or timeout reading line", "");
    } else {
      const auto probe = al_if((al_len(tail) == int64_t{0}), [&]() { return chunk; }, [&]() { return al_cat(tail, chunk); });
      const auto k = al_string_find(probe, "\r\n", int64_t{0});
      const auto next_parts = al_cons(chunk, parts);
      const auto next_total = al_fx_add(total, al_len(chunk));
      if (k >= int64_t{0}) {
        const auto idx = al_fx_add(al_fx_sub(total, al_len(tail)), k);
        if (idx > max_line) {
          return std::make_tuple(al_sym("err"), "line too long", "");
        } else {
          const auto joined = dl_join(next_parts);
          return std::make_tuple(
            al_sym("ok"),
            al_sub(joined, int64_t{0}, idx),
            al_sub(joined, al_fx_add(idx, int64_t{2}), al_len(joined))
          );
        }
      } else {
        return read_line_crlf_gather(
          fd,
          next_parts,
          next_total,
          tls_tail(probe, int64_t{1}),
          max_line,
          timeout_ms
        );
      }
    }
  }
}

/// Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail "").
// local
// effects: !io
[[nodiscard]] RdRes read_line_crlf(int64_t fd, std::string buf, int64_t max_line, int64_t timeout_ms, int64_t scan_from) {
  const auto idx = al_string_find(buf, "\r\n", scan_from);
  if (idx >= int64_t{0}) {
    if (idx > max_line) {
      return std::make_tuple(al_sym("err"), "line too long", "");
    } else {
      return std::make_tuple(
        al_sym("ok"),
        al_sub(buf, int64_t{0}, idx),
        al_sub(buf, al_fx_add(idx, int64_t{2}), al_len(buf))
      );
    }
  } else {
    const auto blen = al_len(buf);
    if (blen >= al_fx_add(max_line, int64_t{2})) {
      return std::make_tuple(al_sym("err"), "line too long", "");
    } else if (blen == int64_t{0}) {
      return read_line_crlf_gather(fd, {}, int64_t{0}, "", max_line, timeout_ms);
    } else {
      return read_line_crlf_gather(
        fd,
        std::vector<std::string>{buf},
        blen,
        tls_tail(buf, int64_t{1}),
        max_line,
        timeout_ms
      );
    }
  }
}

/// Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
/// no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
// local
[[nodiscard]] bool trailer_line_ok_p(std::string line) {
  const auto n = al_len(line);
  const auto colon = al_bytes_find_byte(line, int64_t{0}, int64_t{58});
  return ((colon > int64_t{0}) &&
    token_range_p(line, int64_t{0}, colon) &&
    no_ctl_loop(line, al_fx_add(colon, int64_t{1}), n) &&
    (!(eq_ci_slice_p(line, int64_t{0}, colon, "content-length"))) &&
    (!(eq_ci_slice_p(line, int64_t{0}, colon, "transfer-encoding"))) &&
    (!(eq_ci_slice_p(line, int64_t{0}, colon, "host"))));
}

/// Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
/// Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
// local
// effects: !io
[[nodiscard]] RdRes consume_trailers(int64_t fd, std::string buf, int64_t timeout_ms, int64_t max_lines) {
  if (max_lines <= int64_t{0}) {
    return std::make_tuple(al_sym("err"), "too many trailer lines", "");
  } else {
    const auto lr = read_line_crlf(fd, buf, int64_t{8192}, timeout_ms, int64_t{0});
    if (!(al_eq(al_at_c<0>(lr), al_sym("ok")))) {
      return lr;
    } else {
      const auto line = al_at_c<1>(lr);
      const auto rest = al_at_c<2>(lr);
      if (al_len(line) == int64_t{0}) {
        return std::make_tuple(al_sym("ok"), "", rest);
      } else if (!trailer_line_ok_p(line)) {
        return std::make_tuple(al_sym("err"), "invalid trailer line", "");
      } else {
        return consume_trailers(fd, rest, timeout_ms, al_fx_sub(max_lines, int64_t{1}));
      }
    }
  }
}

/// Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes.
// local
[[nodiscard]] int64_t chunk_budget_init() {
  return int64_t{68719542272LL};
}

/// Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
/// cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
// local
// effects: !io
[[nodiscard]] RdRes read_chunked_bounded(int64_t fd, std::string buf, int64_t pos, int64_t max_body, int64_t timeout_ms, int64_t total, int64_t budget, std::vector<std::string> parts) {
  const auto blen = al_len(buf);
  const auto eol = al_string_find(buf, "\r\n", pos);
  if (eol < int64_t{0}) {
    const auto lr = read_line_crlf(
      fd,
      ((pos == int64_t{0}) ? al_str(buf) : al_str(al_sub(buf, pos, blen))),
      int64_t{1024},
      timeout_ms,
      int64_t{0}
    );
    if (!(al_eq(al_at_c<0>(lr), al_sym("ok")))) {
      return lr;
    } else {
      return read_chunked_bounded(
        fd,
        al_cat(al_at_c<1>(lr), "\r\n", al_at_c<2>(lr)),
        int64_t{0},
        max_body,
        timeout_ms,
        total,
        budget,
        parts
      );
    }
  } else if (al_fx_sub(eol, pos) > int64_t{1024}) {
    return std::make_tuple(al_sym("err"), "line too long", "");
  } else {
    const auto pos1 = al_fx_add(eol, int64_t{2});
    const auto chunks_left = al_shr(budget, int64_t{20});
    const auto ext_left = (budget & int64_t{1048575});
    const auto [sz, elen] = parse_hex_int_ext_range(buf, pos, eol);
    if (sz < int64_t{0}) {
      return std::make_tuple(al_sym("err"), "invalid chunk size", "");
    } else if (elen > ext_left) {
      return std::make_tuple(al_sym("err"), "chunk extensions too large", "");
    } else if (sz == int64_t{0}) {
      const auto tr = consume_trailers(
        fd,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        timeout_ms,
        int64_t{64}
      );
      if (!(al_eq(al_at_c<0>(tr), al_sym("ok")))) {
        return tr;
      } else {
        return std::make_tuple(al_sym("ok"), al_bytes_concat(al_reverse(parts)), al_at_c<2>(tr));
      }
    } else if (chunks_left <= int64_t{0}) {
      return std::make_tuple(al_sym("err"), "too many chunks", "");
    } else if (sz > al_fx_sub(int64_t{1152921504606846973LL}, total)) {
      return std::make_tuple(al_sym("err"), "chunk size overflow", "");
    } else if (sz > al_fx_sub(max_body, total)) {
      return std::make_tuple(al_sym("body-too-large"), "chunked body too large", "");
    } else if ((al_fx_sub(blen, pos1) >= int64_t{2}) &&
      (sz <= al_fx_sub(al_fx_sub(blen, pos1), int64_t{2}))) {
      const auto dend = al_fx_add(pos1, sz);
      if ((al_at(buf, dend) == int64_t{13}) &&
        (al_at(buf, al_fx_add(dend, int64_t{1})) == int64_t{10})) {
        return read_chunked_bounded(
          fd,
          buf,
          al_fx_add(dend, int64_t{2}),
          max_body,
          timeout_ms,
          al_fx_add(total, sz),
          al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
          al_cons(al_sub(buf, pos1, dend), parts)
        );
      } else {
        return std::make_tuple(al_sym("err"), "missing chunk CRLF", "");
      }
    } else {
      const auto br = read_exact_body(
        fd,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        al_fx_add(sz, int64_t{2}),
        timeout_ms
      );
      if (!(al_eq(al_at_c<0>(br), al_sym("ok")))) {
        return br;
      } else {
        const auto chunk_wire = al_at_c<1>(br);
        if (!(al_string_eq_at(chunk_wire, sz, "\r\n"))) {
          return std::make_tuple(al_sym("err"), "missing chunk CRLF", "");
        } else {
          return read_chunked_bounded(
            fd,
            al_at_c<2>(br),
            int64_t{0},
            max_body,
            timeout_ms,
            al_fx_add(total, sz),
            al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
            al_cons(al_sub(chunk_wire, int64_t{0}, sz), parts)
          );
        }
      }
    }
  }
}

/// Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
/// #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
// local
// effects: !io
[[nodiscard]] RdRes read_chunked_loop(int64_t fd, std::string buf, int64_t max_body, int64_t timeout_ms, int64_t total, std::vector<std::string> parts) {
  return read_chunked_bounded(
    fd,
    buf,
    int64_t{0},
    max_body,
    timeout_ms,
    total,
    chunk_budget_init(),
    parts
  );
}

/// Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively.
// effects: !io
[[nodiscard]] RdRes read_until_eof_loop(int64_t fd, int64_t max_body, int64_t timeout_ms, int64_t total, std::vector<std::string> chunks) {
  if (total > max_body) {
    return std::make_tuple(al_sym("err"), "body too large", "");
  } else {
    const auto rem = al_fx_sub(max_body, total);
    const auto ask = al_if((rem < int64_t{16383}), [&]() { return al_fx_add(rem, int64_t{1}); }, [&]() { return int64_t{16384}; });
    const auto chunk = net::acr_tcp_read_opt(fd, ask, timeout_ms);
    if (al_is_null(chunk)) {
      return std::make_tuple(al_sym("err"), "timeout reading body", "");
    } else if (al_len(chunk) == int64_t{0}) {
      return std::make_tuple(al_sym("ok"), al_bytes_concat(al_reverse(chunks)), "");
    } else if (al_len(chunk) > rem) {
      return std::make_tuple(al_sym("err"), "body too large", "");
    } else {
      return read_until_eof_loop(
        fd,
        max_body,
        timeout_ms,
        al_fx_add(total, al_len(chunk)),
        al_cons(chunk, chunks)
      );
    }
  }
}

/// Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes.
// local
[[nodiscard]] TlsHdrRes tls_header_split(tls::Tlsconnection conn, std::string buf, int64_t idx, int64_t max_bytes) {
  if (idx > max_bytes) {
    return TlsHdrErr{conn, al_sym("too-large"), "header too large"};
  } else {
    const auto after = al_fx_add(idx, int64_t{4});
    const auto blen = al_len(buf);
    return TlsHdrOk{conn, al_sub(buf, int64_t{0}, idx), ((after == blen) ? al_str("") : al_str(al_sub(buf, after, blen)))};
  }
}

/// Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes.
// effects: !io
[[nodiscard]] TlsHdrRes tls_read_header_block(tls::Tlsconnection conn, std::string buf, int64_t max_bytes, int64_t timeout_ms, int64_t scan_from) {
  const auto blen = al_len(buf);
  const auto idx = ((blen == int64_t{0}) ? int64_t{-1} : al_string_find(buf, "\r\n\r\n", scan_from));
  if (idx >= int64_t{0}) {
    return tls_header_split(conn, buf, idx, max_bytes);
  } else if (blen >= al_fx_add(max_bytes, int64_t{4})) {
    return TlsHdrErr{conn, al_sym("too-large"), "header too large"};
  } else {
    const auto g = tls_gather_delim(
      conn,
      al_if((blen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(buf); }),
      blen,
      tls_tail(buf, int64_t{3}),
      "\r\n\r\n",
      al_fx_add(max_bytes, int64_t{4}),
      timeout_ms
    );
    const auto tag = al_at_c<0>(g);
    const auto c1 = al_at_c<1>(g);
    if (al_eq(tag, al_sym("ok"))) {
      return tls_header_split(c1, al_at_c<2>(g), al_at_c<3>(g), max_bytes);
    } else if (al_eq(tag, al_sym("cap"))) {
      return TlsHdrErr{c1, al_sym("too-large"), "header too large"};
    } else if (al_eq(tag, al_sym("timeout"))) {
      return TlsHdrErr{c1, al_sym("timeout"), "header read timeout"};
    } else if (al_at_c<3>(g) == int64_t{0}) {
      return TlsHdrErr{c1, al_sym("eof"), "clean eof"};
    } else {
      return TlsHdrErr{c1, al_sym("eof-partial"), "unexpected eof in headers"};
    }
  }
}

/// Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected.
// local
// effects: !io
[[nodiscard]] TlsBufRes tls_read_exact_loop(tls::Tlsconnection conn, int64_t want, int64_t got, int64_t timeout_ms, std::vector<std::string> chunks) {
  if (got >= want) {
    const auto joined = al_bytes_concat(al_reverse(chunks));
    const auto jlen = al_len(joined);
    return TlsBufOk{conn, al_sub(joined, int64_t{0}, want), ((jlen == want) ? al_str("") : al_str(al_sub(joined, want, jlen)))};
  } else {
    const auto rd = tls_read_chunk(conn, timeout_ms);
    if (al_is_null(rd)) {
      return TlsBufErr{conn, "unexpected eof or timeout reading body"};
    } else if (al_len(al_tail(rd)) == int64_t{0}) {
      return TlsBufErr{al_head(rd), "unexpected eof reading body"};
    } else {
      return tls_read_exact_loop(
        al_head(rd),
        want,
        al_fx_add(got, al_len(al_tail(rd))),
        timeout_ms,
        al_cons(al_tail(rd), chunks)
      );
    }
  }
}

/// Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes.
// effects: !io
[[nodiscard]] TlsBufRes tls_read_exact_body(tls::Tlsconnection conn, std::string buf, int64_t want, int64_t timeout_ms) {
  const auto blen = al_len(buf);
  if (want <= int64_t{0}) {
    return TlsBufOk{conn, "", buf};
  } else if (blen >= want) {
    return TlsBufOk{conn, al_sub(buf, int64_t{0}, want), al_sub(buf, want, blen)};
  } else if (blen == int64_t{0}) {
    return tls_read_exact_loop(conn, want, int64_t{0}, timeout_ms, {});
  } else {
    return tls_read_exact_loop(conn, want, blen, timeout_ms, std::vector<std::string>{buf});
  }
}

/// Splits buf at the CRLF offset idx, refusing a line longer than max-line.
// local
[[nodiscard]] TlsBufRes tls_line_split(tls::Tlsconnection conn, std::string buf, int64_t idx, int64_t max_line) {
  if (idx > max_line) {
    return TlsBufErr{conn, "line too long"};
  } else {
    return TlsBufOk{conn, al_sub(buf, int64_t{0}, idx), al_sub(buf, al_fx_add(idx, int64_t{2}), al_len(buf))};
  }
}

/// Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes.
// local
// effects: !io
[[nodiscard]] TlsBufRes tls_read_line_crlf(tls::Tlsconnection conn, std::string buf, int64_t max_line, int64_t timeout_ms, int64_t scan_from) {
  const auto idx = al_string_find(buf, "\r\n", scan_from);
  const auto blen = al_len(buf);
  if (idx >= int64_t{0}) {
    return tls_line_split(conn, buf, idx, max_line);
  } else if (blen >= al_fx_add(max_line, int64_t{2})) {
    return TlsBufErr{conn, "line too long"};
  } else {
    const auto g = tls_gather_delim(
      conn,
      al_if((blen == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(buf); }),
      blen,
      tls_tail(buf, int64_t{1}),
      "\r\n",
      al_fx_add(max_line, int64_t{2}),
      timeout_ms
    );
    const auto tag = al_at_c<0>(g);
    const auto c1 = al_at_c<1>(g);
    if (al_eq(tag, al_sym("ok"))) {
      return tls_line_split(c1, al_at_c<2>(g), al_at_c<3>(g), max_line);
    } else if (al_eq(tag, al_sym("cap"))) {
      return TlsBufErr{c1, "line too long"};
    } else if (al_eq(tag, al_sym("timeout"))) {
      return TlsBufErr{c1, "unexpected eof or timeout reading line"};
    } else {
      return TlsBufErr{c1, "unexpected eof reading line"};
    }
  }
}

/// Consumes trailing chunked headers over TLS until an empty CRLF line.
// local
// effects: !io
[[nodiscard]] TlsBufRes tls_consume_trailers(tls::Tlsconnection conn, std::string buf, int64_t timeout_ms, int64_t max_lines) {
  if (max_lines <= int64_t{0}) {
    return TlsBufErr{conn, "too many trailer lines"};
  } else {
    const auto xar_m = tls_read_line_crlf(conn, buf, int64_t{8192}, timeout_ms, int64_t{0});
    if (const auto* xar_v = al_get_if<TlsBufErr>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto msg = xar_v->detail;
      return TlsBufErr{c1, msg};
    }
    if (const auto* xar_v = al_get_if<TlsBufTooLarge>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto msg = xar_v->detail;
      return TlsBufTooLarge{c1, msg};
    }
    if (const auto* xar_v = al_get_if<TlsBufOk>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto line = xar_v->data;
      const auto rest = xar_v->rest;
      if (al_len(line) == int64_t{0}) {
        return TlsBufOk{c1, "", rest};
      } else if (!trailer_line_ok_p(line)) {
        return TlsBufErr{c1, "invalid trailer line"};
      } else {
        return tls_consume_trailers(c1, rest, timeout_ms, al_fx_sub(max_lines, int64_t{1}));
      }
    }
    return {};
  }
}

/// Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
/// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
// local
// effects: !io
[[nodiscard]] TlsBufRes tls_read_chunked_bounded(tls::Tlsconnection conn, std::string buf, int64_t pos, int64_t max_body, int64_t timeout_ms, int64_t total, int64_t budget, std::vector<std::string> parts) {
  const auto blen = al_len(buf);
  const auto eol = al_string_find(buf, "\r\n", pos);
  if (eol < int64_t{0}) {
    const auto xar_m = tls_read_line_crlf(
      conn,
      ((pos == int64_t{0}) ? al_str(buf) : al_str(al_sub(buf, pos, blen))),
      int64_t{1024},
      timeout_ms,
      int64_t{0}
    );
    if (const auto* xar_v = al_get_if<TlsBufErr>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto msg = xar_v->detail;
      return TlsBufErr{c1, msg};
    }
    if (const auto* xar_v = al_get_if<TlsBufTooLarge>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto msg = xar_v->detail;
      return TlsBufTooLarge{c1, msg};
    }
    if (const auto* xar_v = al_get_if<TlsBufOk>(xar_m)) {
      const auto c1 = xar_v->conn;
      const auto sz_line = xar_v->data;
      const auto buf1 = xar_v->rest;
      return tls_read_chunked_bounded(
        c1,
        al_cat(sz_line, "\r\n", buf1),
        int64_t{0},
        max_body,
        timeout_ms,
        total,
        budget,
        parts
      );
    }
    return {};
  } else if (al_fx_sub(eol, pos) > int64_t{1024}) {
    return TlsBufErr{conn, "line too long"};
  } else {
    const auto pos1 = al_fx_add(eol, int64_t{2});
    const auto chunks_left = al_shr(budget, int64_t{20});
    const auto ext_left = (budget & int64_t{1048575});
    const auto [sz, elen] = parse_hex_int_ext_range(buf, pos, eol);
    if (sz < int64_t{0}) {
      return TlsBufErr{conn, "invalid chunk size"};
    } else if (elen > ext_left) {
      return TlsBufErr{conn, "chunk extensions too large"};
    } else if (sz == int64_t{0}) {
      const auto xar_m = tls_consume_trailers(
        conn,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        timeout_ms,
        int64_t{64}
      );
      if (const auto* xar_v = al_get_if<TlsBufErr>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto msg = xar_v->detail;
        return TlsBufErr{c2, msg};
      }
      if (const auto* xar_v = al_get_if<TlsBufTooLarge>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto msg = xar_v->detail;
        return TlsBufTooLarge{c2, msg};
      }
      if (const auto* xar_v = al_get_if<TlsBufOk>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto rest = xar_v->rest;
        return TlsBufOk{c2, al_bytes_concat(al_reverse(parts)), rest};
      }
      return {};
    } else if (chunks_left <= int64_t{0}) {
      return TlsBufErr{conn, "too many chunks"};
    } else if (sz > al_fx_sub(int64_t{1152921504606846973LL}, total)) {
      return TlsBufErr{conn, "chunk size overflow"};
    } else if (sz > al_fx_sub(max_body, total)) {
      return TlsBufTooLarge{conn, "chunked body too large"};
    } else if ((al_fx_sub(blen, pos1) >= int64_t{2}) &&
      (sz <= al_fx_sub(al_fx_sub(blen, pos1), int64_t{2}))) {
      const auto dend = al_fx_add(pos1, sz);
      if ((al_at(buf, dend) == int64_t{13}) &&
        (al_at(buf, al_fx_add(dend, int64_t{1})) == int64_t{10})) {
        return tls_read_chunked_bounded(
          conn,
          buf,
          al_fx_add(dend, int64_t{2}),
          max_body,
          timeout_ms,
          al_fx_add(total, sz),
          al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
          al_cons(al_sub(buf, pos1, dend), parts)
        );
      } else {
        return TlsBufErr{conn, "missing chunk CRLF"};
      }
    } else {
      const auto xar_m = tls_read_exact_body(
        conn,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        al_fx_add(sz, int64_t{2}),
        timeout_ms
      );
      if (const auto* xar_v = al_get_if<TlsBufErr>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto msg = xar_v->detail;
        return TlsBufErr{c2, msg};
      }
      if (const auto* xar_v = al_get_if<TlsBufTooLarge>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto msg = xar_v->detail;
        return TlsBufTooLarge{c2, msg};
      }
      if (const auto* xar_v = al_get_if<TlsBufOk>(xar_m)) {
        const auto c2 = xar_v->conn;
        const auto chunk_wire = xar_v->data;
        const auto buf2 = xar_v->rest;
        if (!(al_string_eq_at(chunk_wire, sz, "\r\n"))) {
          return TlsBufErr{c2, "missing chunk CRLF"};
        } else {
          return tls_read_chunked_bounded(
            c2,
            buf2,
            int64_t{0},
            max_body,
            timeout_ms,
            al_fx_add(total, sz),
            al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
            al_cons(al_sub(chunk_wire, int64_t{0}, sz), parts)
          );
        }
      }
      return {};
    }
  }
}

/// Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
/// Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
// effects: !io
[[nodiscard]] TlsBufRes tls_read_chunked_loop(tls::Tlsconnection conn, std::string buf, int64_t max_body, int64_t timeout_ms, int64_t total, std::vector<std::string> parts) {
  return tls_read_chunked_bounded(
    conn,
    buf,
    int64_t{0},
    max_body,
    timeout_ms,
    total,
    chunk_budget_init(),
    parts
  );
}

/// Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively.
// effects: !io
[[nodiscard]] TlsBufRes tls_read_until_eof_loop(tls::Tlsconnection conn, int64_t max_body, int64_t timeout_ms, int64_t total, std::vector<std::string> chunks) {
  if (total > max_body) {
    return TlsBufTooLarge{conn, "body too large"};
  } else {
    const auto rd = tls_read_chunk(conn, timeout_ms);
    if (al_is_null(rd)) {
      return TlsBufErr{conn, "timeout reading body"};
    } else if (al_len(al_tail(rd)) == int64_t{0}) {
      return TlsBufOk{al_head(rd), al_bytes_concat(al_reverse(chunks)), ""};
    } else {
      const auto c1 = al_head(rd);
      const auto d1 = al_tail(rd);
      if (al_len(d1) > al_fx_sub(max_body, total)) {
        return TlsBufTooLarge{c1, "body too large"};
      } else {
        return tls_read_until_eof_loop(
          c1,
          max_body,
          timeout_ms,
          al_fx_add(total, al_len(d1)),
          al_cons(d1, chunks)
        );
      }
    }
  }
}

/// Milliseconds left before the monotonic deadline dl-ns (0 once it passed).
// effects: !io
[[nodiscard]] int64_t dl_left_ms(int64_t dl_ns) {
  const auto rem = al_fx_sub(dl_ns, net::acr_monotonic_ns());
  if (rem <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_div(al_fx_add(rem, int64_t{999999}), int64_t{1000000});
  }
}

/// Plain socket reads may resume after a one-second slice, but early failures are terminal.
// local
// effects: !io
[[nodiscard]] std::tuple<AlSym, DlSrc, std::string> dl_read_fd(DlSrc s, int64_t fd, int64_t want, int64_t dl) {
  const auto left = dl_left_ms(dl);
  const auto w = al_if((left > int64_t{1000}), [&]() { return int64_t{1000}; }, [&]() { return left; });
  const auto slack = al_if((w < int64_t{40}), [&]() { return al_fx_div(al_fx_add(w, int64_t{1}), int64_t{2}); }, [&]() { return int64_t{20}; });
  const auto t0 = net::acr_monotonic_ns();
  const auto r = al_if((left <= int64_t{0}), [&]() { return nullptr; }, [&]() { return net::acr_tcp_read_opt(fd, want, w); });
  if (!al_is_null(r)) {
    return std::make_tuple(al_sym("ok"), s, r);
  } else if (left <= int64_t{0}) {
    return std::make_tuple(al_sym("timeout"), s, "");
  } else if (al_fx_sub(net::acr_monotonic_ns(), t0) < al_fx_mul(al_fx_sub(w, slack), int64_t{1000000})) {
    return std::make_tuple(al_sym("err"), s, "");
  } else if (dl_left_ms(dl) <= int64_t{0}) {
    return std::make_tuple(al_sym("timeout"), s, "");
  } else {
    return dl_read_fd(s, fd, want, dl);
  }
}

/// A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once.
// local
// effects: !io
[[nodiscard]] std::tuple<AlSym, DlSrc, std::string> dl_read(DlSrc s, int64_t want, int64_t dl) {
  const auto xar_m = s;
  if (const auto* xar_v = std::get_if<DlFd>(&xar_m)) {
    const auto fd = xar_v->fd;
    return dl_read_fd(s, fd, want, dl);
  }
  if (const auto* xar_v = std::get_if<DlTls>(&xar_m)) {
    const auto c = xar_v->conn;
    const auto r = tls_read_chunk_dl(c, dl);
    return std::make_tuple(al_at_c<0>(r), DlTls{al_at_c<1>(r)}, al_at_c<2>(r));
  }
  return {};
}

/// DlRes for a failed dl-read: 'timeout, or err-tag for any other failure.
// local
[[nodiscard]] DlRes dl_fail(std::tuple<AlSym, DlSrc, std::string> rd, AlSym err_tag) {
  return make_dlres(
    (al_eq(al_at_c<0>(rd), al_sym("timeout")) ? al_sym("timeout") : err_tag),
    "read failed",
    "",
    al_at_c<1>(rd)
  );
}

/// Joined reversed pieces.
// local
[[nodiscard]] std::string dl_join(std::vector<std::string> parts) {
  if (al_list_empty(al_tail(parts))) {
    if (al_list_empty(parts)) {
      return "";
    } else {
      return al_head(parts);
    }
  } else {
    return al_bytes_concat(al_reverse(parts));
  }
}

/// Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
/// 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
// effects: !io
[[nodiscard]] DlRes read_header_range_dl(DlSrc s, std::string buf, std::string delim, int64_t cap, int64_t dl) {
  const auto k = al_string_find(buf, delim, int64_t{0});
  if (k > cap) {
    return make_dlres(al_sym("too-large"), "head too large", "", s);
  } else if (k >= int64_t{0}) {
    return make_dlres(
      al_sym("ok"),
      al_sub(buf, int64_t{0}, k),
      al_sub(buf, al_fx_add(k, al_len(delim)), al_len(buf)),
      s
    );
  } else if (al_len(buf) >= al_fx_add(cap, al_len(delim))) {
    return make_dlres(al_sym("too-large"), "head too large", "", s);
  } else {
    return delim_dl_loop(
      s,
      al_if(al_equal(buf, ""), [&]() { return nullptr; }, [&]() { return al_list(buf); }),
      al_len(buf),
      tls_tail(buf, al_fx_sub(al_len(delim), int64_t{1})),
      delim,
      cap,
      dl
    );
  }
}

/// Gather loop of read-header-range-dl: searches only each new read and the tail before it.
// local
// effects: !io
[[nodiscard]] DlRes delim_dl_loop(DlSrc s, std::vector<std::string> parts, int64_t total, std::string tail, std::string delim, int64_t cap, int64_t dl) {
  const auto rd = dl_read(s, int64_t{4096}, dl);
  if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
    return dl_fail(rd, ((total == int64_t{0}) ? al_sym("err") : al_sym("err-partial")));
  } else if (al_len(al_at_c<2>(rd)) == int64_t{0}) {
    return make_dlres(
      ((total == int64_t{0}) ? al_sym("eof") : al_sym("eof-partial")),
      "eof",
      "",
      al_at_c<1>(rd)
    );
  } else {
    const auto d = al_at_c<2>(rd);
    const auto probe = al_cat(tail, d);
    const auto k = al_string_find(probe, delim, int64_t{0});
    const auto n = al_fx_add(total, al_len(d));
    if (k >= int64_t{0}) {
      return read_header_range_dl(al_at_c<1>(rd), dl_join(al_cons(d, parts)), delim, cap, dl);
    } else if (n >= al_fx_add(cap, al_len(delim))) {
      return make_dlres(al_sym("too-large"), "head too large", "", al_at_c<1>(rd));
    } else {
      return delim_dl_loop(
        al_at_c<1>(rd),
        al_cons(d, parts),
        n,
        tls_tail(probe, al_fx_sub(al_len(delim), int64_t{1})),
        delim,
        cap,
        dl
      );
    }
  }
}

/// Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial.
// effects: !io
[[nodiscard]] DlRes read_exact_loop_dl(DlSrc s, std::string buf, int64_t want, int64_t dl) {
  if (al_len(buf) >= want) {
    return make_dlres(
      al_sym("ok"),
      al_sub(buf, int64_t{0}, want),
      al_sub(buf, want, al_len(buf)),
      s
    );
  } else {
    return exact_dl_loop(s, std::vector<std::string>{buf}, al_len(buf), want, dl);
  }
}

/// Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying).
// local
// effects: !io
[[nodiscard]] DlRes exact_dl_loop(DlSrc s, std::vector<std::string> parts, int64_t got, int64_t want, int64_t dl) {
  if (got >= want) {
    return read_exact_loop_dl(s, dl_join(parts), want, dl);
  } else {
    const auto rd = dl_read(
      s,
      al_if((al_fx_sub(want, got) < int64_t{16384}), [&]() { return al_fx_sub(want, got); }, [&]() { return int64_t{16384}; }),
      dl
    );
    if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
      return dl_fail(rd, al_sym("err-partial"));
    } else if (al_len(al_at_c<2>(rd)) == int64_t{0}) {
      return make_dlres(al_sym("eof-partial"), "eof in body", "", al_at_c<1>(rd));
    } else {
      return exact_dl_loop(
        al_at_c<1>(rd),
        al_cons(al_at_c<2>(rd), parts),
        al_fx_add(got, al_len(al_at_c<2>(rd))),
        want,
        dl
      );
    }
  }
}

/// One CRLF-terminated line of at most max-line bytes before dl.
// effects: !io
[[nodiscard]] DlRes read_line_crlf_dl(DlSrc s, std::string buf, int64_t max_line, int64_t dl) {
  const auto r = read_header_range_dl(s, buf, "\r\n", max_line, dl);
  if (al_eq(r.tag, al_sym("too-large"))) {
    return make_dlres(al_sym("bad"), "line too long", "", r.src);
  } else {
    return r;
  }
}

/// Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines).
// local
// effects: !io
[[nodiscard]] DlRes trailers_dl(DlSrc s, std::string buf, int64_t dl, int64_t n) {
  const auto lr = read_line_crlf_dl(s, buf, int64_t{8192}, dl);
  if (!(al_eq(lr.tag, al_sym("ok")))) {
    return lr;
  } else if (al_len(lr.data) == int64_t{0}) {
    return make_dlres(al_sym("ok"), "", lr.rest, lr.src);
  } else if ((n <= int64_t{0}) || (!trailer_line_ok_p(lr.data))) {
    return make_dlres(al_sym("bad"), "invalid trailer line", "", lr.src);
  } else {
    return trailers_dl(lr.src, lr.rest, dl, al_fx_sub(n, int64_t{1}));
  }
}

/// Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success.
// effects: !io
[[nodiscard]] DlRes read_chunked_trailers_dl(DlSrc s, std::string buf, int64_t dl) {
  return trailers_dl(s, buf, dl, int64_t{64});
}

/// Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
/// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
// local
// effects: !io
[[nodiscard]] DlRes read_chunked_dl_bounded(DlSrc s, std::string buf, int64_t pos, int64_t max_body, int64_t dl, int64_t total, int64_t budget, std::vector<std::string> parts) {
  const auto blen = al_len(buf);
  const auto eol = al_string_find(buf, "\r\n", pos);
  if (eol < int64_t{0}) {
    const auto lr = read_line_crlf_dl(
      s,
      ((pos == int64_t{0}) ? al_str(buf) : al_str(al_sub(buf, pos, blen))),
      int64_t{1024},
      dl
    );
    if (!(al_eq(lr.tag, al_sym("ok")))) {
      return lr;
    } else {
      return read_chunked_dl_bounded(
        lr.src,
        al_cat(lr.data, "\r\n", lr.rest),
        int64_t{0},
        max_body,
        dl,
        total,
        budget,
        parts
      );
    }
  } else if (al_fx_sub(eol, pos) > int64_t{1024}) {
    return make_dlres(al_sym("bad"), "line too long", "", s);
  } else {
    const auto pos1 = al_fx_add(eol, int64_t{2});
    const auto chunks_left = al_shr(budget, int64_t{20});
    const auto ext_left = (budget & int64_t{1048575});
    const auto [sz, elen] = parse_hex_int_ext_range(buf, pos, eol);
    if (sz < int64_t{0}) {
      return make_dlres(al_sym("bad"), "invalid chunk size", "", s);
    } else if (elen > ext_left) {
      return make_dlres(al_sym("bad"), "chunk extensions too large", "", s);
    } else if (sz == int64_t{0}) {
      const auto tr = read_chunked_trailers_dl(
        s,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        dl
      );
      if (al_eq(tr.tag, al_sym("ok"))) {
        return make_dlres(al_sym("ok"), dl_join(parts), tr.rest, tr.src);
      } else {
        return tr;
      }
    } else if (chunks_left <= int64_t{0}) {
      return make_dlres(al_sym("bad"), "too many chunks", "", s);
    } else if (sz > al_fx_sub(int64_t{1152921504606846973LL}, total)) {
      return make_dlres(al_sym("bad"), "chunk size overflow", "", s);
    } else if (sz > al_fx_sub(max_body, total)) {
      return make_dlres(al_sym("too-large"), "chunked body too large", "", s);
    } else if ((al_fx_sub(blen, pos1) >= int64_t{2}) &&
      (sz <= al_fx_sub(al_fx_sub(blen, pos1), int64_t{2}))) {
      const auto dend = al_fx_add(pos1, sz);
      if ((al_at(buf, dend) == int64_t{13}) &&
        (al_at(buf, al_fx_add(dend, int64_t{1})) == int64_t{10})) {
        return read_chunked_dl_bounded(
          s,
          buf,
          al_fx_add(dend, int64_t{2}),
          max_body,
          dl,
          al_fx_add(total, sz),
          al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
          al_cons(al_sub(buf, pos1, dend), parts)
        );
      } else {
        return make_dlres(al_sym("bad"), "missing chunk CRLF", "", s);
      }
    } else {
      const auto br = read_exact_loop_dl(
        s,
        ((pos1 == blen) ? al_str("") : al_str(al_sub(buf, pos1, blen))),
        al_fx_add(sz, int64_t{2}),
        dl
      );
      if (!(al_eq(br.tag, al_sym("ok")))) {
        return br;
      } else if (!(al_string_eq_at(br.data, sz, "\r\n"))) {
        return make_dlres(al_sym("bad"), "missing chunk CRLF", "", br.src);
      } else {
        return read_chunked_dl_bounded(
          br.src,
          br.rest,
          int64_t{0},
          max_body,
          dl,
          al_fx_add(total, sz),
          al_fx_sub(al_fx_sub(budget, int64_t{1048576}), elen),
          al_cons(al_sub(br.data, int64_t{0}, sz), parts)
        );
      }
    }
  }
}

/// Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing).
// effects: !io
[[nodiscard]] DlRes read_chunked_loop_dl(DlSrc s, std::string buf, int64_t max_body, int64_t dl, int64_t total, std::vector<std::string> parts) {
  return read_chunked_dl_bounded(
    s,
    buf,
    int64_t{0},
    max_body,
    dl,
    total,
    chunk_budget_init(),
    parts
  );
}

/// Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl.
// effects: !io
[[nodiscard]] DlRes read_until_eof_dl(DlSrc s, std::vector<std::string> parts, int64_t total, int64_t max_body, int64_t dl) {
  if (total > max_body) {
    return make_dlres(al_sym("too-large"), "body too large", "", s);
  } else {
    const auto rem = al_fx_sub(max_body, total);
    const auto ask = al_if((rem < int64_t{16383}), [&]() { return al_fx_add(rem, int64_t{1}); }, [&]() { return int64_t{16384}; });
    const auto rd = dl_read(s, ask, dl);
    if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
      return dl_fail(rd, al_sym("err-partial"));
    } else if (al_len(al_at_c<2>(rd)) == int64_t{0}) {
      return make_dlres(al_sym("ok"), dl_join(parts), "", al_at_c<1>(rd));
    } else if (al_len(al_at_c<2>(rd)) > rem) {
      return make_dlres(al_sym("too-large"), "body too large", "", al_at_c<1>(rd));
    } else {
      return read_until_eof_dl(
        al_at_c<1>(rd),
        al_cons(al_at_c<2>(rd), parts),
        al_fx_add(total, al_len(al_at_c<2>(rd))),
        max_body,
        dl
      );
    }
  }
}

/// Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F).
// local
// !unique: sb: !strbuf
[[nodiscard]] std::string strip_ctl_loop(std::string s, int64_t i, int64_t n, Strbuf sb) {
  if (i >= n) {
    return strbuf_to_str(sb);
  } else {
    const auto c = al_at(s, i);
    if (ctl_byte_p(c)) {
      return strip_ctl_loop(s, al_fx_add(i, int64_t{1}), n, sb);
    } else {
      return strip_ctl_loop(s, al_fx_add(i, int64_t{1}), n, strbuf_push_byte_bang(sb, c));
    }
  }
}

/// Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
/// 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
[[nodiscard]] std::string sanitize_hdr_str(std::string s) {
  const auto n = al_len(s);
  if (fast_no_ctl_p(s, int64_t{0}, n)) {
    return s;
  } else {
    return strip_ctl_loop(s, int64_t{0}, n, strbuf_new(n));
  }
}

/// Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
/// cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
// local
template <typename C = AlVal>
[[nodiscard]] std::vector<std::string> format_cookies_loop(std::string ks, C cookies0, std::vector<std::string> acc) {
  const auto cookies = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("cs"); }, [&]() { return cookies0; });
  if (al_is_pair(cookies)) {
    return format_cookies_loop(
      ks,
      al_tail(cookies),
      al_cons(al_cat(ks, ": ", sanitize_hdr_str(al_str(al_head(cookies))), "\r\n"), acc)
    );
  } else {
    return acc;
  }
}

/// Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
/// Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] HdrState format_headers_tracked(std::unordered_map<K, U> hdrs, std::vector<K> keys, std::vector<std::string> acc, bool has_cl, bool has_conn, bool has_te, bool has_host, bool drop_cl, bool drop_te) {
  if (al_list_empty(keys)) {
    return std::make_tuple(acc, has_cl, has_conn, has_te, has_host);
  } else {
    const auto k0 = al_head(keys);
    const auto name = trim_ows(al_str(k0));
    const auto n = al_len(name);
    const auto cl = ((n == int64_t{14}) && eq_ci_slice_p(name, int64_t{0}, int64_t{14}, "content-length"));
    const auto te = ((n == int64_t{17}) && eq_ci_slice_p(name, int64_t{0}, int64_t{17}, "transfer-encoding"));
    if ((al_truthy(cl) && (drop_cl || has_cl)) ||
      (al_truthy(te) && drop_te) ||
      (!(token_range_p(name, int64_t{0}, n)))) {
      return format_headers_tracked(
        hdrs,
        al_tail(keys),
        acc,
        has_cl,
        has_conn,
        has_te,
        has_host,
        drop_cl,
        drop_te
      );
    } else {
      const auto v = al_if((int64_t{0} == int64_t{1}), [&]() { return al_sym("v"); }, [&]() { return al_get(hdrs, k0); });
      const auto lines = [&]() -> AlVal {
        if ((n == int64_t{10}) &&
          eq_ci_slice_p(name, int64_t{0}, int64_t{10}, "set-cookie") &&
          (al_is_null(v) || al_is_pair(v))) {
          return format_cookies_loop(name, v, acc);
        } else {
          return al_cons(al_cat(name, ": ", sanitize_hdr_str(al_str(v)), "\r\n"), acc);
        }
      }();
      return format_headers_tracked(
        hdrs,
        al_tail(keys),
        lines,
        (has_cl || al_truthy(cl)),
        (has_conn ||
          ((n == int64_t{10}) && eq_ci_slice_p(name, int64_t{0}, int64_t{10}, "connection"))),
        (has_te || al_truthy(te)),
        (has_host || ((n == int64_t{4}) && eq_ci_slice_p(name, int64_t{0}, int64_t{4}, "host"))),
        drop_cl,
        drop_te
      );
    }
  }
}

/// Lowercases ASCII letters of s (exported ascii-lower).
[[nodiscard]] std::string http_ascii_lower(std::string s) {
  return ascii_lower(s);
}

/// Trims HTTP optional whitespace from both ends of s (exported trim-ows).
[[nodiscard]] std::string http_trim_ows(std::string s) {
  return trim_ows(s);
}

/// Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int).
[[nodiscard]] int64_t http_parse_nonneg_int(std::string raw) {
  return parse_nonneg_int(raw);
}

/// Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p).
[[nodiscard]] bool http_eq_ci_slice_p(std::string raw, int64_t lo, int64_t hi, std::string target) {
  return eq_ci_slice_p(raw, lo, hi, target);
}

/// True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p).
[[nodiscard]] bool http_token_range_p(std::string s, int64_t lo, int64_t hi) {
  return token_range_p(s, lo, hi);
}

/// True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p).
[[nodiscard]] bool http_header_has_token_ci_p(std::string val, std::string target_lower) {
  return header_has_token_ci_p(val, target_lower);
}

/// Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p).
[[nodiscard]] bool http_should_keep_alive_p(std::string version, HttpHeaders headers) {
  return should_keep_alive_p(version, headers);
}

/// True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p).
[[nodiscard]] bool http_head_framing_ok_p(std::string blk) {
  return head_framing_ok_p(blk);
}

/// Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers.
[[nodiscard]] std::optional<HttpHeaders> http_parse_headers(std::string raw, int64_t pos, int64_t n) {
  return parse_headers_loop(raw, pos, n, {}, std::nullopt, false);
}

/// Reads exactly want body bytes starting from buf then fd (exported read-exact-body).
// effects: !io
[[nodiscard]] RdRes http_read_exact_body(int64_t fd, std::string buf, int64_t want, int64_t timeout_ms) {
  return read_exact_body(fd, buf, want, timeout_ms);
}

/// Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total).
// effects: !io
[[nodiscard]] RdRes http_read_chunked(int64_t fd, std::string buf, int64_t max_body, int64_t timeout_ms) {
  return read_chunked_loop(fd, buf, max_body, timeout_ms, int64_t{0}, {});
}

/// Reports a framing failure without retaining the rejected input.
// local
[[nodiscard]] TcpReq tcp_req_error(AlSym tag, std::string detail) {
  return std::make_tuple(tag, detail, std::nullopt, "", int64_t{0}, false, std::nullopt);
}

/// Resolves framing before reading a request body. An empty field still counts as present.
// local
// effects: !io
[[nodiscard]] RdRes read_tcp_request_body(int64_t fd, std::string rest, std::optional<std::string> te, std::optional<std::string> cl, int64_t max_body, int64_t timeout_ms) {
  if ((!al_is_null(te)) && (!al_is_null(cl))) {
    return std::make_tuple(
      al_sym("bad-request"),
      "conflicting transfer-encoding and content-length",
      ""
    );
  } else if (!al_is_null(te)) {
    if (al_equal(ascii_lower(trim_ows((*te))), "chunked")) {
      return read_chunked_loop(fd, rest, max_body, timeout_ms, int64_t{0}, {});
    } else {
      return std::make_tuple(al_sym("bad-request"), "unsupported transfer-encoding", "");
    }
  } else if (!al_is_null(cl)) {
    const auto size = parse_nonneg_int((*cl));
    if (size < int64_t{0}) {
      return std::make_tuple(al_sym("bad-request"), "invalid content-length", "");
    } else if (size > max_body) {
      return std::make_tuple(al_sym("body-too-large"), "body too large", "");
    } else {
      return read_exact_body(fd, rest, size, timeout_ms);
    }
  } else {
    return std::make_tuple(al_sym("ok"), "", rest);
  }
}

/// The request record of one parse. prev is the previous result on the same connection: when its request holds
/// exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
/// much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
// local
[[nodiscard]] HttpParseReq build_tcp_req(TcpReq prev, std::string method, std::string path, std::string query, std::string version, HttpHeaders headers, std::string body, int64_t fd, bool ka, int64_t wr_tmo) {
  const auto pr = al_at_c<2>(prev);
  if (al_is_null(pr) || (!(al_len(pr) == int64_t{9}))) {
    return AlMap{
      {al_sym(":method"), method},
      {al_sym(":path"), path},
      {al_sym(":query"), query},
      {al_sym(":version"), version},
      {al_sym(":headers"), headers},
      {al_sym(":body"), body},
      {al_sym(":fd"), fd},
      {al_sym(":keep-alive"), ka},
      {al_sym(":write-timeout-ms"), wr_tmo},
    };
  } else {
    const auto r0 = al_if(al_eq(al_get(pr, al_sym(":method")), method), [&]() { return pr; }, [&]() { return al_put(pr, al_sym(":method"), method); });
    const auto r1 = al_if(al_eq(al_get(r0, al_sym(":path")), path), [&]() { return r0; }, [&]() { return al_put(r0, al_sym(":path"), path); });
    const auto r2 = al_if(al_eq(al_get(r1, al_sym(":query")), query), [&]() { return r1; }, [&]() { return al_put(r1, al_sym(":query"), query); });
    const auto r3 = al_if(al_eq(al_get(r2, al_sym(":version")), version), [&]() { return r2; }, [&]() { return al_put(r2, al_sym(":version"), version); });
    const auto r4 = al_if(al_eq(al_get(r3, al_sym(":headers")), headers), [&]() { return r3; }, [&]() { return al_put(r3, al_sym(":headers"), headers); });
    const auto r5 = al_if(al_eq(al_get(r4, al_sym(":body")), body), [&]() { return r4; }, [&]() { return al_put(r4, al_sym(":body"), body); });
    const auto r6 = al_if((al_get(r5, al_sym(":fd")) == fd), [&]() { return r5; }, [&]() { return al_put(r5, al_sym(":fd"), fd); });
    const auto r7 = al_if(al_eq(al_get(r6, al_sym(":keep-alive")), ka), [&]() { return r6; }, [&]() { return al_put(r6, al_sym(":keep-alive"), ka); });
    if (al_get(r7, al_sym(":write-timeout-ms")) == wr_tmo) {
      return r7;
    } else {
      return al_put(r7, al_sym(":write-timeout-ms"), wr_tmo);
    }
  }
}

/// Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
/// the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
// local
// effects: !io
[[nodiscard]] TcpReq parse_tcp_request(int64_t fd, std::string raw, int64_t base, int64_t end, int64_t rd_tmo, int64_t max_body, int64_t wr_tmo, TcpReq prev) {
  const auto pr = al_at_c<2>(prev);
  const auto rline_end = al_string_find(raw, "\r\n", base);
  const auto rl = parse_request_line_range(
    raw,
    base,
    rline_end,
    (al_is_null(pr) ? al_str("") : al_str(al_get(pr, al_sym(":path")))),
    (al_is_null(pr) ? al_str("") : al_str(al_get(pr, al_sym(":query"))))
  );
  const auto headers = al_if(al_eq(al_at_c<0>(rl), al_sym("ok")), [&]() { return parse_headers_loop(raw, al_fx_add(rline_end, int64_t{2}), end, {}, std::nullopt, true); }, [&]() { return nullptr; });
  if (!(al_eq(al_at_c<0>(rl), al_sym("ok")))) {
    return tcp_req_error(al_sym("bad-request"), al_at_c<1>(rl));
  } else if (al_is_null(headers)) {
    return tcp_req_error(al_sym("bad-request"), "invalid header field");
  } else if (!(host_repeats_p(pr, headers) ||
    request_host_ok_p(al_at_c<4>(rl), al_at_c<1>(rl), al_at_c<2>(rl), headers))) {
    return tcp_req_error(al_sym("bad-request"), "missing or invalid Host");
  } else {
    const auto method = al_at_c<1>(rl);
    const auto version = al_at_c<4>(rl);
    const auto te0 = al_get(headers, "transfer-encoding");
    const auto te = al_if(al_is_str(te0), [&]() { return te0; }, [&]() { return nullptr; });
    const auto has_te = (!al_is_null(te));
    const auto ka = al_if((al_truthy(has_te) && al_equal(version, "HTTP/1.0")), [&]() { return nullptr; }, [&]() { return should_keep_alive_p(version, headers); });
    const auto cl0 = al_get(headers, "content-length");
    const auto cl = al_if(al_is_str(cl0), [&]() { return cl0; }, [&]() { return nullptr; });
    const auto framed = al_or(has_te, [&]() -> AlVal { return (!al_is_null(cl)); });
    const auto next = al_fx_add(end, int64_t{4});
    const auto br = al_if(al_truthy(framed), [&]() { return read_tcp_request_body(fd, after_header(raw, end), te, cl, max_body, rd_tmo); }, [&]() { return nullptr; });
    if ((!al_is_null(br)) && (!(al_eq(al_at_c<0>(br), al_sym("ok"))))) {
      return tcp_req_error(
        (al_eq(al_at_c<0>(br), al_sym("body-too-large")) ? al_sym("body-too-large") : al_sym("bad-request")),
        al_at_c<1>(br)
      );
    } else {
      return std::make_tuple(
        al_sym("ok"),
        "",
        build_tcp_req(
          prev,
          method,
          al_at_c<2>(rl),
          al_at_c<3>(rl),
          version,
          headers,
          (al_is_null(br) ? al_str("") : al_str(al_at_c<1>(br))),
          fd,
          al_truthy(ka),
          wr_tmo
        ),
        (al_is_null(br) ? al_str(raw) : al_str(al_at_c<2>(br))),
        al_if(al_is_null(br), [&]() { return next; }, [&]() { return int64_t{0}; }),
        ((!al_truthy(framed)) &&
          al_truthy(ka) &&
          (base == int64_t{0}) &&
          (next <= int64_t{256}) &&
          (next == al_len(raw)) &&
          al_equal(version, "HTTP/1.1") &&
          (al_equal(method, "GET") || al_equal(method, "HEAD"))),
        std::nullopt
      );
    }
  }
}

/// Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time.
// local
[[nodiscard]] int64_t common_prefix_len(std::string a, std::string b, int64_t i, int64_t n) {
  if ((al_fx_add(i, int64_t{7}) <= n) && (bytes_u56_at(a, i) == bytes_u56_at(b, i))) {
    return common_prefix_len(a, b, al_fx_add(i, int64_t{7}), n);
  } else if ((i < n) && (al_at(a, i) == al_at(b, i))) {
    return common_prefix_len(a, b, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time.
// local
[[nodiscard]] int64_t common_suffix_len(std::string a, int64_t ae, std::string b, int64_t be, int64_t j, int64_t m) {
  if ((al_fx_add(j, int64_t{7}) <= m) &&
    (bytes_u56_at(a, al_fx_sub(ae, al_fx_add(j, int64_t{7}))) == bytes_u56_at(b, al_fx_sub(be, al_fx_add(j, int64_t{7}))))) {
    return common_suffix_len(a, ae, b, be, al_fx_add(j, int64_t{7}), m);
  } else if ((j < m) &&
    (al_at(a, al_fx_sub(ae, al_fx_add(j, int64_t{1}))) == al_at(b, al_fx_sub(be, al_fx_add(j, int64_t{1}))))) {
    return common_suffix_len(a, ae, b, be, al_fx_add(j, int64_t{1}), m);
  } else {
    return j;
  }
}

/// Start of the CRLF-terminated line of w that holds offset p, walking lines from pos.
// local
[[nodiscard]] int64_t field_line_start(std::string w, int64_t pos, int64_t p) {
  const auto cr = al_bytes_find_byte(w, pos, int64_t{13});
  if ((cr < int64_t{0}) || (cr >= p)) {
    return pos;
  } else {
    return field_line_start(w, al_fx_add(cr, int64_t{2}), p);
  }
}

/// Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
/// of them always takes the full parse.
// local
[[nodiscard]] bool framing_field_p(std::string k) {
  const auto xar_case_k = al_len(k);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      {
        return al_equal(k, "host");
      }
      case int64_t{10}:
      {
        return al_equal(k, "connection");
      }
      case int64_t{14}:
      {
        return al_equal(k, "content-length");
      }
      case int64_t{17}:
      {
        return al_equal(k, "transfer-encoding");
      }
      default: break;
    }
  }
  return false;
}

/// The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
/// folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
// local
[[nodiscard]] std::optional<std::string> delta_field_name(std::string raw, int64_t lo, int64_t hi, std::string memo) {
  if ((al_len(memo) > int64_t{0}) && eq_ci_slice_p(raw, lo, hi, memo)) {
    return memo;
  } else {
    return parse_header_name(raw, lo, hi);
  }
}

/// The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
/// repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
// local
[[nodiscard]] std::optional<std::string> single_field_value(HttpHeaders hdrs, std::string k, std::string w, int64_t lo, int64_t hi) {
  const auto pv = al_get(hdrs, k);
  if (al_is_str(pv) && (al_len(pv) == al_fx_sub(hi, lo)) && al_string_eq_at(w, lo, pv)) {
    return pv;
  } else {
    return std::nullopt;
  }
}

/// Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
/// status 2 = delta matched and memoized, 0 = fall back to full strict parse.
template <typename V = AlVal>
[[nodiscard]] std::tuple<int64_t, std::unordered_map<AlSym, V>, HttpHeaders, std::optional<DeltaMemo>> try_delta_step(std::string chunk, std::string w, std::unordered_map<AlSym, V> req, HttpHeaders hdrs, std::string last_key) {
  const auto cn = al_len(chunk);
  const auto wn = al_len(w);
  const auto p = common_prefix_len(
    chunk,
    w,
    int64_t{0},
    al_if((cn < wn), [&]() { return cn; }, [&]() { return wn; })
  );
  const auto s = common_suffix_len(
    w,
    wn,
    chunk,
    cn,
    int64_t{0},
    al_fx_sub(al_if((cn < wn), [&]() { return cn; }, [&]() { return wn; }), p)
  );
  const auto rl_end = al_string_find(w, "\r\n", int64_t{0});
  const auto pos = field_line_start(w, al_fx_add(rl_end, int64_t{2}), p);
  const auto eol = al_bytes_find_byte(w, pos, int64_t{13});
  const auto colon = al_if((eol > pos), [&]() { return bytes_find_byte_in(w, pos, eol, int64_t{58}); }, [&]() { return int64_t{-1}; });
  const auto nel = al_fx_add(eol, al_fx_sub(cn, wn));
  if (!((cn <= int64_t{256}) &&
    (rl_end >= int64_t{0}) &&
    (colon > pos) &&
    (colon < p) &&
    (al_fx_sub(wn, s) <= eol) &&
    fast_no_ctl_p(chunk, al_fx_add(colon, int64_t{1}), nel))) {
    return std::make_tuple(int64_t{0}, req, hdrs, std::nullopt);
  } else {
    const auto k = delta_field_name(chunk, pos, colon, last_key);
    if (al_is_null(k) || framing_field_p((*k))) {
      return std::make_tuple(int64_t{0}, req, hdrs, std::nullopt);
    } else {
      const auto ovlo = fast_trim_left(w, al_fx_add(colon, int64_t{1}), eol);
      if (al_is_null(single_field_value(hdrs, (*k), w, ovlo, fast_trim_right(w, ovlo, eol)))) {
        return std::make_tuple(int64_t{0}, req, hdrs, std::nullopt);
      } else {
        const auto vlo0 = al_fx_add(colon, int64_t{1});
        const auto has_sp = ((vlo0 < nel) && (al_at(chunk, vlo0) == int64_t{32}));
        const auto pre_end = al_if(al_truthy(has_sp), [&]() { return al_fx_add(vlo0, int64_t{1}); }, [&]() { return vlo0; });
        const auto vlo = fast_trim_left(chunk, pre_end, nel);
        const auto vhi = fast_trim_right(chunk, vlo, nel);
        const auto val = al_if((vlo < vhi), [&]() { return al_sub(chunk, vlo, vhi); }, [&]() { return ""; });
        const auto nhdrs = al_put(hdrs, k, val);
        const auto nreq = al_put(req, al_sym(":headers"), al_if((int64_t{0} == int64_t{1}), [&]() { return al_get(req, al_sym(":headers")); }, [&]() { return nhdrs; }));
        const auto pre = al_sub(chunk, int64_t{0}, pre_end);
        const auto suf = al_sub(chunk, nel, cn);
        const auto nmemo = std::vector<AlVal>{pre, suf, pre_end, al_fx_sub(cn, nel), k};
        return std::make_tuple(int64_t{2}, nreq, nhdrs, nmemo);
      }
    }
  }
}

/// Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
/// for a single non-framing field-value delta, returning nil for any other head.
[[nodiscard]] std::optional<TcpReq> repeat_http_request(std::string chunk, std::string w, TcpReq rr) {
  const auto req = al_at_c<2>(rr);
  if ((!al_truthy(al_at_c<5>(rr))) || al_is_null(req)) {
    return std::nullopt;
  } else if ((al_len(chunk) == al_len(w)) && al_string_eq_at(chunk, int64_t{0}, w)) {
    return rr;
  } else {
    const auto hdrs = al_get(req, al_sym(":headers"));
    const auto [st, _r, nhdrs, nmemo] = try_delta_step(chunk, w, AlMap{{al_sym(":headers"), hdrs}}, hdrs, al_at_c<1>(rr));
    if (st == int64_t{2}) {
      const auto m = al_if(al_is_null(nmemo), [&]() { return nullptr; }, [&]() { return al_cons(al_at_c<0>(nmemo), al_at_c<1>(nmemo)); });
      const auto k = al_if(al_is_null(nmemo), [&]() { return ""; }, [&]() { return al_at_c<4>(nmemo); });
      return std::vector<AlVal>{
        al_sym("ok"),
        k,
        al_put(req, al_sym(":headers"), nhdrs),
        chunk,
        al_len(chunk),
        true,
        m,
      };
    } else {
      return std::nullopt;
    }
  }
}

/// Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from.
[[nodiscard]] TcpReq make_prev_req(HttpParseReq req, std::string wire) {
  return std::make_tuple(al_sym("ok"), "", req, wire, al_len(wire), true, std::nullopt);
}

/// A placeholder previous result for a connection's first request: no template request.
[[nodiscard]] TcpReq no_prev_req() {
  return std::make_tuple(al_sym("none"), "", std::nullopt, "", int64_t{0}, false, std::nullopt);
}

/// read-http-request with the connection limits passed directly (no record to check per request) and prev, the
/// previous result this function returned on the same connection (no-prev-req for the first): the new record
/// is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
// effects: !io
[[nodiscard]] TcpReq read_http_request_from(int64_t fd, std::string buf, int64_t start, int64_t rd_tmo, int64_t max_hdr, int64_t max_body, int64_t wr_tmo, TcpReq prev) {
  const auto hr = read_header_range(fd, buf, start, max_hdr, rd_tmo, start);
  if (al_eq(al_at_c<0>(hr), al_sym("ok"))) {
    return parse_tcp_request(
      fd,
      al_at_c<1>(hr),
      al_at_c<3>(hr),
      al_at_c<2>(hr),
      rd_tmo,
      max_body,
      wr_tmo,
      prev
    );
  } else {
    return tcp_req_error(al_at_c<0>(hr), al_at_c<1>(hr));
  }
}

/// Delimits the current request and dispatches it to the strict parser without copying the head.
// effects: !io
[[nodiscard]] TcpReq read_http_request(int64_t fd, std::string buf, int64_t start, HttpCfg cfg) {
  return read_http_request_from(
    fd,
    buf,
    start,
    al_narrow<int64_t>(al_get(cfg, al_sym(":read-timeout-ms"))),
    al_narrow<int64_t>(al_get(cfg, al_sym(":max-header-bytes"))),
    al_narrow<int64_t>(al_get(cfg, al_sym(":max-body-bytes"))),
    al_narrow<int64_t>(al_get(cfg, al_sym(":write-timeout-ms"))),
    no_prev_req()
  );
}

/// Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
/// or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
// effects: !io
[[nodiscard]] std::tuple<AlSym, std::string, std::optional<HttpParseReq>, std::string, tls::Tlsconnection> tls_read_http_request(tls::Tlsconnection conn, std::string buf, HttpCfg cfg) {
  const auto max_hdr = al_get(cfg, al_sym(":max-header-bytes"));
  const auto max_body = al_get(cfg, al_sym(":max-body-bytes"));
  const auto rd_tmo = al_get(cfg, al_sym(":read-timeout-ms"));
  const auto wr_tmo = al_get(cfg, al_sym(":write-timeout-ms"));
  const auto xar_m = tls_read_header_block(conn, buf, max_hdr, rd_tmo, int64_t{0});
  if (const auto* xar_v = al_get_if<TlsHdrErr>(xar_m)) {
    const auto c1 = xar_v->conn;
    const auto tag = xar_v->tag;
    const auto detail = xar_v->detail;
    return std::make_tuple(tag, detail, std::nullopt, "", c1);
  }
  if (const auto* xar_v = al_get_if<TlsHdrOk>(xar_m)) {
    const auto c1 = xar_v->conn;
    const auto hdr_block = xar_v->block;
    const auto rest0 = xar_v->rest;
    const auto hblen = al_len(hdr_block);
    const auto first_crlf = al_string_find(hdr_block, "\r\n", int64_t{0});
    const auto rline_end = al_if((first_crlf >= int64_t{0}), [&]() { return first_crlf; }, [&]() { return hblen; });
    const auto hdr_start = al_if((first_crlf >= int64_t{0}), [&]() { return al_fx_add(first_crlf, int64_t{2}); }, [&]() { return hblen; });
    const auto rl = al_if(head_framing_ok_p(hdr_block), [&]() { return parse_request_line_range(hdr_block, int64_t{0}, rline_end, "", ""); }, [&]() { return std::vector<AlVal>{al_sym("err"), "invalid header framing", "", "", ""}; });
    const auto headers = al_if(al_eq(al_at_c<0>(rl), al_sym("ok")), [&]() { return parse_headers_loop(hdr_block, hdr_start, hblen, {}, std::nullopt, true); }, [&]() { return nullptr; });
    if (!(al_eq(al_at_c<0>(rl), al_sym("ok")))) {
      return std::make_tuple(al_sym("bad-request"), al_at_c<1>(rl), std::nullopt, "", c1);
    } else if (al_is_null(headers)) {
      return std::make_tuple(al_sym("bad-request"), "invalid header field", std::nullopt, "", c1);
    } else if (!(request_host_ok_p(al_at_c<4>(rl), al_at_c<1>(rl), al_at_c<2>(rl), headers))) {
      return std::make_tuple(al_sym("bad-request"), "missing or invalid Host", std::nullopt, "", c1);
    } else {
      const auto method = al_at_c<1>(rl);
      const auto path = al_at_c<2>(rl);
      const auto query = al_at_c<3>(rl);
      const auto version = al_at_c<4>(rl);
      const auto has_te = al_has(headers, "transfer-encoding");
      const auto ka = al_if((al_truthy(has_te) && al_equal(version, "HTTP/1.0")), [&]() { return nullptr; }, [&]() { return should_keep_alive_p(version, headers); });
      const auto te0 = al_if(al_truthy(has_te), [&]() { return al_get(headers, "transfer-encoding"); }, [&]() { return ""; });
      const auto te = al_if(al_is_str(te0), [&]() { return te0; }, [&]() { return ""; });
      const auto has_cl = al_has(headers, "content-length");
      if (al_truthy(has_te) && al_truthy(has_cl)) {
        return std::make_tuple(
          al_sym("bad-request"),
          "conflicting transfer-encoding and content-length",
          std::nullopt,
          "",
          c1
        );
      } else if (al_truthy(has_te)) {
        if (!(al_equal(ascii_lower(trim_ows(te)), "chunked"))) {
          return std::make_tuple(
            al_sym("bad-request"),
            "unsupported transfer-encoding",
            std::nullopt,
            "",
            c1
          );
        } else {
          const auto xar_m_2 = tls_read_chunked_loop(c1, rest0, max_body, rd_tmo, int64_t{0}, {});
          if (const auto* xar_v_2 = al_get_if<TlsBufTooLarge>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto msg = xar_v_2->detail;
            return std::make_tuple(al_sym("body-too-large"), msg, std::nullopt, "", c2);
          }
          if (const auto* xar_v_2 = al_get_if<TlsBufErr>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto msg = xar_v_2->detail;
            return std::make_tuple(al_sym("bad-request"), msg, std::nullopt, "", c2);
          }
          if (const auto* xar_v_2 = al_get_if<TlsBufOk>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto body = xar_v_2->data;
            const auto rest1 = xar_v_2->rest;
            return std::make_tuple(
              al_sym("ok"),
              "",
              AlMap{
                {al_sym(":method"), method},
                {al_sym(":path"), path},
                {al_sym(":query"), query},
                {al_sym(":version"), version},
                {al_sym(":headers"), headers},
                {al_sym(":body"), body},
                {al_sym(":fd"), int64_t{-1}},
                {al_sym(":tls-conn"), c2},
                {al_sym(":keep-alive"), ka},
                {al_sym(":write-timeout-ms"), wr_tmo},
              },
              rest1,
              c2
            );
          }
          return {};
        }
      } else if (al_truthy(has_cl)) {
        const auto cl0 = al_get(headers, "content-length");
        const auto cl = al_if(al_is_str(cl0), [&]() { return parse_nonneg_int(cl0); }, [&]() { return int64_t{-1}; });
        if (cl < int64_t{0}) {
          return std::make_tuple(al_sym("bad-request"), "invalid content-length", std::nullopt, "", c1);
        } else if (cl > max_body) {
          return std::make_tuple(al_sym("body-too-large"), "body too large", std::nullopt, "", c1);
        } else {
          const auto xar_m_2 = tls_read_exact_body(c1, rest0, cl, rd_tmo);
          if (const auto* xar_v_2 = al_get_if<TlsBufTooLarge>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto msg = xar_v_2->detail;
            return std::make_tuple(al_sym("body-too-large"), msg, std::nullopt, "", c2);
          }
          if (const auto* xar_v_2 = al_get_if<TlsBufErr>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto msg = xar_v_2->detail;
            return std::make_tuple(al_sym("bad-request"), msg, std::nullopt, "", c2);
          }
          if (const auto* xar_v_2 = al_get_if<TlsBufOk>(xar_m_2)) {
            const auto c2 = xar_v_2->conn;
            const auto body = xar_v_2->data;
            const auto rest1 = xar_v_2->rest;
            return std::make_tuple(
              al_sym("ok"),
              "",
              AlMap{
                {al_sym(":method"), method},
                {al_sym(":path"), path},
                {al_sym(":query"), query},
                {al_sym(":version"), version},
                {al_sym(":headers"), headers},
                {al_sym(":body"), body},
                {al_sym(":fd"), int64_t{-1}},
                {al_sym(":tls-conn"), c2},
                {al_sym(":keep-alive"), ka},
                {al_sym(":write-timeout-ms"), wr_tmo},
              },
              rest1,
              c2
            );
          }
          return {};
        }
      } else {
        return std::make_tuple(
          al_sym("ok"),
          "",
          AlMap{
            {al_sym(":method"), method},
            {al_sym(":path"), path},
            {al_sym(":query"), query},
            {al_sym(":version"), version},
            {al_sym(":headers"), headers},
            {al_sym(":body"), ""},
            {al_sym(":fd"), int64_t{-1}},
            {al_sym(":tls-conn"), c1},
            {al_sym(":keep-alive"), ka},
            {al_sym(":write-timeout-ms"), wr_tmo},
          },
          rest0,
          c1
        );
      }
    }
  }
  return {};
}

/// Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304).
[[nodiscard]] bool status_no_body_p(int64_t status) {
  return (((status >= int64_t{100}) && (status < int64_t{200})) ||
    (status == int64_t{204}) ||
    (status == int64_t{304}));
}

/// Returns t if status is informational (1xx), which a client never takes as the final response to a request.
[[nodiscard]] bool status_interim_p(int64_t status) {
  return ((status >= int64_t{100}) && (status < int64_t{200}));
}

/// Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200.
[[nodiscard]] int64_t valid_http_status(int64_t status) {
  if ((status >= int64_t{100}) && (status <= int64_t{999})) {
    return status;
  } else {
    return int64_t{200};
  }
}

/// Returns t if any header entry in hdrs specifies Connection containing exact token "close".
// local
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] bool headers_close_loop(std::unordered_map<K, U> hdrs, std::vector<K> keys) {
  if (al_list_empty(keys)) {
    return false;
  } else {
    const auto k0 = al_head(keys);
    const auto name = trim_ows(al_str(k0));
    if ((al_len(name) == int64_t{10}) &&
      eq_ci_slice_p(name, int64_t{0}, int64_t{10}, "connection") &&
      header_has_token_ci_p(sanitize_hdr_str(al_str(al_get(hdrs, k0))), "close")) {
      return true;
    } else {
      return headers_close_loop(hdrs, al_tail(keys));
    }
  }
}

/// Returns t if headers map hdrs explicitly sets a Connection header with exact token "close".
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] bool headers_closes_conn_p(std::unordered_map<K, U> hdrs) {
  return headers_close_loop(hdrs, al_map_keys(hdrs));
}

/// Returns t if header map hdrs explicitly sets a Connection header with exact token "close".
[[nodiscard]] bool hdrs_closes_conn_p(HttpRespHeaders hdrs) {
  return ((al_len(hdrs) > int64_t{0}) &&
    (!((al_len(hdrs) == int64_t{1}) && al_has(hdrs, "content-type"))) &&
    headers_closes_conn_p(hdrs));
}

/// Returns a complete wire line for either built-in media type without converting or sanitizing it.
template <typename U = AlVal>
[[nodiscard]] std::optional<std::string> canonical_content_type_line(U ct) {
  if (al_equal(ct, "application/json; charset=utf-8")) {
    return "content-type: application/json; charset=utf-8\r\n";
  } else if (al_equal(ct, "text/plain; charset=utf-8")) {
    return "content-type: text/plain; charset=utf-8\r\n";
  } else {
    return std::nullopt;
  }
}

/// Small responses can reuse decimal length strings instead of allocating a conversion per write.
// local
[[nodiscard]] std::string body_length_text(int64_t size) {
  if (size < int64_t{100}) {
    return al_at(std::vector<AlVal>{
      "0",
      "1",
      "2",
      "3",
      "4",
      "5",
      "6",
      "7",
      "8",
      "9",
      "10",
      "11",
      "12",
      "13",
      "14",
      "15",
      "16",
      "17",
      "18",
      "19",
      "20",
      "21",
      "22",
      "23",
      "24",
      "25",
      "26",
      "27",
      "28",
      "29",
      "30",
      "31",
      "32",
      "33",
      "34",
      "35",
      "36",
      "37",
      "38",
      "39",
      "40",
      "41",
      "42",
      "43",
      "44",
      "45",
      "46",
      "47",
      "48",
      "49",
      "50",
      "51",
      "52",
      "53",
      "54",
      "55",
      "56",
      "57",
      "58",
      "59",
      "60",
      "61",
      "62",
      "63",
      "64",
      "65",
      "66",
      "67",
      "68",
      "69",
      "70",
      "71",
      "72",
      "73",
      "74",
      "75",
      "76",
      "77",
      "78",
      "79",
      "80",
      "81",
      "82",
      "83",
      "84",
      "85",
      "86",
      "87",
      "88",
      "89",
      "90",
      "91",
      "92",
      "93",
      "94",
      "95",
      "96",
      "97",
      "98",
      "99",
    }, size);
  } else {
    return al_str(size);
  }
}

/// Emits default framing and a canonical Content-Type (or no type) directly into one buffer.
[[nodiscard]] std::string format_simple_response(std::string status_line, std::string type_line, std::string conn_line, std::string body, int64_t body_size, bool no_body) {
  if (no_body) {
    return al_cat(status_line, type_line, conn_line);
  } else {
    return al_cat(status_line, type_line, "content-length: ", body_length_text(body_size), "\r\n", conn_line, body);
  }
}

/// Serializes a complete non-chunked HTTP/1.1 response into a single wire string.
[[nodiscard]] std::string format_http_response_parts(int64_t status0, HttpRespHeaders hdrs, std::string body0, bool keep_alive, bool head_p) {
  const auto status = valid_http_status(status0);
  const auto no_body = status_no_body_p(status);
  const auto body = al_if((head_p || al_truthy(no_body)), [&]() { return ""; }, [&]() { return body0; });
  const auto status_line = format_status_line(status);
  const auto hlen = al_len(hdrs);
  const auto conn_hdr = (keep_alive ? "connection: keep-alive\r\n\r\n" : "connection: close\r\n\r\n");
  if (hlen == int64_t{0}) {
    return format_simple_response(
      status_line,
      "",
      conn_hdr,
      body,
      al_len(body0),
      al_truthy(no_body)
    );
  } else if ((hlen == int64_t{1}) && al_has(hdrs, "content-type")) {
    const auto ct = al_get(hdrs, "content-type");
    return format_simple_response(
      status_line,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_xar_t18_tmp535 = canonical_content_type_line(ct);
        if (al_is_null(_x_xar_t18_tmp535)) {
          return al_cat("content-type: ", sanitize_hdr_str(al_str(ct)), "\r\n");
        } else {
          const auto line = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp535);
          return line;
        }
      }(),
      conn_hdr,
      body,
      al_len(body0),
      al_truthy(no_body)
    );
  } else {
    const auto keep_cl = al_or(
      al_and(head_p, [&]() -> AlVal { return (!al_truthy(no_body)); }),
      [&]() -> AlVal {
        return (status == int64_t{304});
      }
    );
    const auto ft = format_headers_tracked(
      hdrs,
      al_map_keys(hdrs),
      std::vector<std::string>{status_line},
      false,
      false,
      false,
      false,
      (!al_truthy(keep_cl)),
      true
    );
    const auto h1 = al_at_c<0>(ft);
    const auto has_cl = al_at_c<1>(ft);
    const auto has_conn = al_at_c<2>(ft);
    const auto has_te = al_at_c<3>(ft);
    const auto h2 = al_if((al_truthy(no_body) || al_truthy(has_cl) || al_truthy(has_te)), [&]() { return h1; }, [&]() { return al_cons(al_cat("content-length: ", al_str(al_len(body0)), "\r\n"), h1); });
    const auto h3 = al_if(al_truthy(has_conn), [&]() { return h2; }, [&]() { return al_cons((keep_alive ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2); });
    const auto parts = al_if((al_len(body) > int64_t{0}), [&]() { return al_cons(body, al_cons("\r\n", h3)); }, [&]() { return al_cons("\r\n", h3); });
    return al_bytes_concat(al_reverse(parts));
  }
}

/// Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::unordered_map<K, U> strip_framing_loop(std::unordered_map<K, U> hdrs, std::vector<K> keys) {
  if (al_list_empty(keys)) {
    return hdrs;
  } else {
    const auto k0 = al_head(keys);
    const auto name = trim_ows(al_str(k0));
    const auto n = al_len(name);
    const auto drop = al_or(
      ((n == int64_t{14}) && eq_ci_slice_p(name, int64_t{0}, int64_t{14}, "content-length")),
      [&]() -> AlVal {
        return al_or(
          ((n == int64_t{17}) && eq_ci_slice_p(name, int64_t{0}, int64_t{17}, "transfer-encoding")),
          [&]() -> AlVal {
            return ((n == int64_t{10}) && eq_ci_slice_p(name, int64_t{0}, int64_t{10}, "connection"));
          }
        );
      }
    );
    return strip_framing_loop(
      al_if(al_truthy(drop), [&]() { return al_del(hdrs, k0); }, [&]() { return hdrs; }),
      al_tail(keys)
    );
  }
}

/// Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::unordered_map<std::string, std::string> copy_str_headers(std::unordered_map<K, U> hdrs, std::vector<K> keys, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto k0 = al_head(keys);
    return copy_str_headers(hdrs, al_tail(keys), al_put(acc, al_str(k0), al_str(al_get(hdrs, k0))));
  }
}

/// Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::string stream_head_wire(int64_t status, std::unordered_map<K, U> hdrs, bool no_body, bool raw, bool ka_eff) {
  const auto status_line = format_status_line(status);
  const auto hdrs_out = al_if(raw, [&]() { return strip_framing_loop(hdrs, al_map_keys(hdrs)); }, [&]() { return hdrs; });
  const auto ft = format_headers_tracked(
    hdrs_out,
    al_map_keys(hdrs_out),
    std::vector<std::string>{status_line},
    false,
    false,
    false,
    false,
    true,
    true
  );
  const auto h1 = al_at_c<0>(ft);
  const auto has_conn = al_at_c<2>(ft);
  const auto h2 = al_if((no_body || raw), [&]() { return h1; }, [&]() { return al_cons("transfer-encoding: chunked\r\n", h1); });
  const auto h3 = al_if(al_truthy(has_conn), [&]() { return h2; }, [&]() { return al_cons((ka_eff ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2); });
  return al_bytes_concat(al_reverse(al_cons("\r\n", h3)));
}

}  // namespace acr_http_parse

