// [Alien pure view (cpp) | 170 fns, 0 structs | 0 effectful]
// effects: pmap=2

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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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

[[nodiscard]] AlVal xan_k_poly_fold_add(auto args, auto env, auto acc);
[[nodiscard]] AlVal xan_k_poly_fold_mul(auto args, auto env, auto acc);
[[nodiscard]] AlVal xan_k_poly_fold_sub(auto args, auto env, auto acc);
[[nodiscard]] AlVal xan_k_poly_eval_par_binds(auto bs, auto eval_env, auto out_env, auto seen);
[[nodiscard]] AlVal xan_k_poly_eval_seq_binds(auto bs, auto env);
[[nodiscard]] AlVal xan_k_poly_progn(auto xs, auto env);
[[nodiscard]] AlVal xan_k_poly_lin_loop(auto v, auto cs, auto pmap, auto acc);
[[nodiscard]] AlVal xan_k_check_teq(auto hyps_le, auto hyps_teq, auto terms, auto pf, auto t1, auto t2, auto depth);
[[nodiscard]] AlVal xan_k_check_refutation(auto hyps_le, auto hyps_teq, auto hyps_tne, auto terms, auto cert, auto depth);
[[nodiscard]] AlVal xan_s_coeffs_gcd(std::vector<AlVal> cs, auto g);
[[nodiscard]] std::vector<AlVal> xan_s_dedup_collect(std::vector<AlVal> keys, std::vector<int64_t> tbl, std::vector<AlVal> rows, XanAnyumap slow, std::vector<AlVal> acc);
[[nodiscard]] AlVal xan_s_find_fmod_and_mul_loop(auto tids, auto terms, auto va, auto vd, auto qv, auto rv, auto pv);
[[nodiscard]] AlVal xan_s_find_undef_unit_loop(auto cs, auto pmap, auto best);
[[nodiscard]] AlVal xan_s_poly_def_pass_eqs(auto eqs, auto pmap, auto dsteps_rev, auto changed);
[[nodiscard]] AlVal xan_s_poly_def_pass_muls(auto tids, auto terms, auto pmap, auto dsteps_rev, auto changed);
[[nodiscard]] AlVal xan_s_scan_poly_strict(auto act, auto pmap, auto dsteps, auto st);
[[nodiscard]] AlVal xan_s_pick_unit_var(auto cs, auto nl_vars, auto best);
[[nodiscard]] AlVal xan_s_pick_best_var(XanIntlist vlist, std::vector<int64_t> cnt, std::unordered_map<int64_t, int64_t> big, auto best_v, auto best_score);
[[nodiscard]] AlVal xan_s_lin_comb2(auto l1, auto w1, auto l2, auto w2);

/// Construct a constant linear inequality k <= 0 with empty variable terms.
[[nodiscard]] AlVal xan_lin_const(auto k) {
  return al_cons(k, nullptr);
}

/// Construct the unit linear expression 1 * x_v <= 0.
[[nodiscard]] AlVal xan_lin_var(auto v) {
  return al_cons(int64_t{0}, al_list(al_cons(v, int64_t{1})));
}

/// Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0).
[[nodiscard]] AlVal xan_lin_var_c(auto v, auto c) {
  if (c == int64_t{0}) {
    return al_cons(int64_t{0}, nullptr);
  } else {
    return al_cons(int64_t{0}, al_list(al_cons(v, c)));
  }
}

/// Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms.
[[nodiscard]] AlVal xan_lin_scale_coeffs(auto cs, auto w, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(cs);
    const auto nc = (al_tail(p) * w);
    if (nc == int64_t{0}) {
      return xan_lin_scale_coeffs(al_tail(cs), w, acc);
    } else {
      return xan_lin_scale_coeffs(al_tail(cs), w, al_cons(al_cons(al_head(p), nc), acc));
    }
  }
}

/// Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight.
[[nodiscard]] AlVal xan_lin_scale(auto lin, auto w) {
  if (w == int64_t{0}) {
    return al_cons(int64_t{0}, nullptr);
  } else if (al_eq(w, int64_t{1})) {
    return lin;
  } else {
    return al_cons((al_head(lin) * w), xan_lin_scale_coeffs(al_tail(lin), w, nullptr));
  }
}

/// Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes.
[[nodiscard]] AlVal xan_lin_merge_coeffs(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xan_rev_append(acc, b);
  } else if (al_is_null(b)) {
    return xan_rev_append(acc, a);
  } else {
    const auto pa = al_head(a);
    const auto pb = al_head(b);
    const auto va = al_head(pa);
    const auto vb = al_head(pb);
    if (va < vb) {
      return xan_lin_merge_coeffs(al_tail(a), b, al_cons(pa, acc));
    } else if (va > vb) {
      return xan_lin_merge_coeffs(a, al_tail(b), al_cons(pb, acc));
    } else {
      const auto sc = (al_tail(pa) + al_tail(pb));
      if (sc == int64_t{0}) {
        return xan_lin_merge_coeffs(al_tail(a), al_tail(b), acc);
      } else {
        return xan_lin_merge_coeffs(al_tail(a), al_tail(b), al_cons(al_cons(va, sc), acc));
      }
    }
  }
}

/// Add two canonical linear inequalities using exact BigInt arithmetic.
[[nodiscard]] AlVal xan_lin_add(auto l1, auto l2) {
  return al_cons((al_head(l1) + al_head(l2)), xan_lin_merge_coeffs(al_tail(l1), al_tail(l2), nullptr));
}

/// Negate ordered exact nonzero coefficients, sharing the last result cell with the final list.
[[nodiscard]] AlVal xan_lin_neg_coeffs(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(cs);
    const auto neg = al_cons(al_head(p), (int64_t{0} - al_tail(p)));
    const auto rem = al_tail(cs);
    if (al_is_null(rem)) {
      return xan_rev_append(acc, al_list(neg));
    } else {
      return xan_lin_neg_coeffs(rem, al_cons(neg, acc));
    }
  }
}

/// Negate a canonical linear form directly: exact negation cannot introduce zero coefficients.
[[nodiscard]] AlVal xan_lin_neg(auto l) {
  return al_cons((int64_t{0} - al_head(l)), xan_lin_neg_coeffs(al_tail(l), nullptr));
}

/// Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic.
[[nodiscard]] AlVal xan_lin_sub(auto l1, auto l2) {
  return xan_lin_add(l1, xan_lin_neg(l2));
}

/// Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0).
[[nodiscard]] AlVal xan_lin_diff(auto v1, auto v2) {
  return xan_lin_sub(xan_lin_var(v1), xan_lin_var(v2));
}

/// Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0).
[[nodiscard]] AlVal xan_lin_lt(auto v1, auto v2) {
  return xan_lin_add(xan_lin_diff(v1, v2), xan_lin_const(int64_t{1}));
}

/// Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0).
[[nodiscard]] AlVal xan_lin_is_contra_p(auto l) {
  return (al_is_null(al_tail(l)) && (al_head(l) > int64_t{0}));
}

/// Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0).
[[nodiscard]] AlVal xan_lin_is_taut_p(auto l) {
  return (al_is_null(al_tail(l)) && (al_head(l) <= int64_t{0}));
}

/// Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list.
[[nodiscard]] AlVal xan_lin_coeff(auto cs, auto v) {
  if (al_is_null(cs)) {
    return int64_t{0};
  } else {
    const auto p = al_head(cs);
    if (al_head(p) == v) {
      return al_tail(p);
    } else if (al_head(p) > v) {
      return int64_t{0};
    } else {
      return xan_lin_coeff(al_tail(cs), v);
    }
  }
}

/// Return the gcd across sparse coefficients, stopping at a unit coefficient.
[[nodiscard]] AlVal xan_lin_coeffs_gcd(auto cs, auto g) {
  if (al_is_null(cs)) {
    return g;
  } else {
    const auto c = al_tail(al_head(cs));
    if (al_eq(c, int64_t{1}) || al_eq(c, int64_t{-1})) {
      return int64_t{1};
    } else {
      const auto ng = xan_gcd(g, c);
      if (ng == int64_t{1}) {
        return int64_t{1};
      } else {
        return xan_lin_coeffs_gcd(al_tail(cs), ng);
      }
    }
  }
}

/// Verify that a positive divisor d evenly divides every variable coefficient of a linear form.
[[nodiscard]] AlVal xan_lin_all_div_p(auto cs, auto d) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_mod(al_tail(al_head(cs)), d) == int64_t{0}) {
    return xan_lin_all_div_p(al_tail(cs), d);
  } else {
    return nullptr;
  }
}

/// Divide every variable coefficient by an exact common divisor d.
[[nodiscard]] AlVal xan_lin_div_coeffs(auto cs, auto d, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(cs);
    return xan_lin_div_coeffs(
      al_tail(cs),
      d,
      al_cons(al_cons(al_head(p), al_div(al_tail(p), d)), acc)
    );
  }
}

/// Exact CG integer division cut: requires d > 0 and d | c_i for all i
[[nodiscard]] AlVal xan_lin_cg_div(auto l, auto d) {
  if ((d <= int64_t{0}) || (!(al_truthy(xan_lin_all_div_p(al_tail(l), d))))) {
    return nullptr;
  } else {
    return al_cons(xan_ceil_div(al_head(l), d), xan_lin_div_coeffs(al_tail(l), d, nullptr));
  }
}

/// Check structural validity of linear form against terms table (all vars must be int terms)
/// Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
[[nodiscard]] AlVal xan_term_kind(auto v, auto terms) {
  if ((!al_is_int(v)) || (!(al_has(terms, v)))) {
    return nullptr;
  } else {
    const auto d = al_get(terms, v);
    const auto tag = al_at_c<0>(d);
    if (al_eq(tag, al_sym("mul")) ||
      al_eq(tag, al_sym("fdiv-c")) ||
      al_eq(tag, al_sym("fmod-c")) ||
      al_eq(tag, al_sym("fdiv")) ||
      al_eq(tag, al_sym("fmod"))) {
      return al_sym("int");
    } else if (al_eq(tag, al_sym("var"))) {
      return al_at_c<2>(d);
    } else if (al_eq(tag, al_sym("app"))) {
      return al_at_c<3>(d);
    } else {
      return nullptr;
    }
  }
}

/// Return true if a term ID denotes an integer-typed symbolic term.
[[nodiscard]] AlVal xan_term_is_int_p(auto v, auto terms) {
  return xan_int_k_p(xan_term_kind(v, terms));
}

/// Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms.
[[nodiscard]] AlVal xan_lin_valid_coeffs_p(auto cs, auto prev, auto terms) {
  if (al_is_null(cs)) {
    return true;
  } else if (!al_is_pair(cs)) {
    return nullptr;
  } else {
    const auto p = al_head(cs);
    if (!(al_is_pair(p) &&
      al_is_int(al_head(p)) &&
      al_is_int(al_tail(p)) &&
      (!(al_tail(p) == int64_t{0})) &&
      (al_is_null(prev) || (prev < al_head(p))) &&
      al_truthy(xan_term_is_int_p(al_head(p), terms)))) {
      return nullptr;
    } else {
      return xan_lin_valid_coeffs_p(al_tail(cs), al_head(p), terms);
    }
  }
}

/// Kernel check verifying a linear inequality is canonically well-formed over integer terms.
[[nodiscard]] AlVal xan_lin_valid_p(auto l, auto terms) {
  return al_and(
    al_is_pair(l),
    [&]() -> AlVal {
      return al_and(
        al_is_int(al_head(l)),
        [&]() -> AlVal {
          return xan_lin_valid_coeffs_p(al_tail(l), nullptr, terms);
        }
      );
    }
  );
}

/// Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]).
[[nodiscard]] AlVal xan_mono_cmp(auto m1, auto m2) {
  if (al_is_null(m1) && al_is_null(m2)) {
    return int64_t{0};
  } else if (al_is_null(m1)) {
    return int64_t{-1};
  } else if (al_is_null(m2)) {
    return int64_t{1};
  } else {
    const auto p1 = al_head(m1);
    const auto p2 = al_head(m2);
    const auto v1 = al_head(p1);
    const auto v2 = al_head(p2);
    const auto e1 = al_tail(p1);
    const auto e2 = al_tail(p2);
    if (v1 < v2) {
      return int64_t{1};
    } else if (v1 > v2) {
      return int64_t{-1};
    } else if (e1 < e2) {
      return int64_t{-1};
    } else if (e1 > e2) {
      return int64_t{1};
    } else {
      return xan_mono_cmp(al_tail(m1), al_tail(m2));
    }
  }
}

/// Multiply two canonical sparse monomials by adding exponents of shared variables.
[[nodiscard]] AlVal xan_mono_mul(auto m1, auto m2, auto acc) {
  if (al_is_null(m1)) {
    return xan_rev_append(acc, m2);
  } else if (al_is_null(m2)) {
    return xan_rev_append(acc, m1);
  } else {
    const auto p1 = al_head(m1);
    const auto p2 = al_head(m2);
    const auto v1 = al_head(p1);
    const auto v2 = al_head(p2);
    if (v1 < v2) {
      return xan_mono_mul(al_tail(m1), m2, al_cons(p1, acc));
    } else if (v1 > v2) {
      return xan_mono_mul(m1, al_tail(m2), al_cons(p2, acc));
    } else {
      return xan_mono_mul(
        al_tail(m1),
        al_tail(m2),
        al_cons(al_cons(v1, (al_tail(p1) + al_tail(p2))), acc)
      );
    }
  }
}

/// Construct a constant multivariate integer polynomial (nil for 0).
[[nodiscard]] AlVal xan_poly_const(auto k) {
  if (k == int64_t{0}) {
    return nullptr;
  } else {
    return al_list(al_cons(nullptr, k));
  }
}

/// Construct a single-variable linear polynomial x_v over Z.
[[nodiscard]] AlVal xan_poly_var(auto v) {
  return al_list(al_cons(al_list(al_cons(v, int64_t{1})), int64_t{1}));
}

/// Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms.
[[nodiscard]] AlVal xan_poly_add(auto p1, auto p2, auto acc) {
  if (al_is_null(p1)) {
    return xan_rev_append(acc, p2);
  } else if (al_is_null(p2)) {
    return xan_rev_append(acc, p1);
  } else {
    const auto t1 = al_head(p1);
    const auto t2 = al_head(p2);
    const auto c = xan_mono_cmp(al_head(t1), al_head(t2));
    if (c < int64_t{0}) {
      return xan_poly_add(al_tail(p1), p2, al_cons(t1, acc));
    } else if (c > int64_t{0}) {
      return xan_poly_add(p1, al_tail(p2), al_cons(t2, acc));
    } else {
      const auto sc = (al_tail(t1) + al_tail(t2));
      if (sc == int64_t{0}) {
        return xan_poly_add(al_tail(p1), al_tail(p2), acc);
      } else {
        return xan_poly_add(al_tail(p1), al_tail(p2), al_cons(al_cons(al_head(t1), sc), acc));
      }
    }
  }
}

/// Multiply every term of a multivariate polynomial by an exact BigInt scalar.
[[nodiscard]] AlVal xan_poly_scale(auto p, auto k, auto acc) {
  if ((k == int64_t{0}) || al_is_null(p)) {
    return al_reverse(acc);
  } else {
    const auto t0 = al_head(p);
    return xan_poly_scale(al_tail(p), k, al_cons(al_cons(al_head(t0), (al_tail(t0) * k)), acc));
  }
}

/// Negate a multivariate integer polynomial.
[[nodiscard]] AlVal xan_poly_neg(auto p) {
  return xan_poly_scale(p, int64_t{-1}, nullptr);
}

/// Subtract two multivariate integer polynomials (p1 - p2).
[[nodiscard]] AlVal xan_poly_sub(auto p1, auto p2) {
  return xan_poly_add(p1, xan_poly_neg(p2), nullptr);
}

/// Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order.
[[nodiscard]] AlVal xan_poly_mul_term(auto m, auto k, auto p, auto acc) {
  if (al_is_null(p)) {
    return al_reverse(acc);
  } else {
    const auto t0 = al_head(p);
    return xan_poly_mul_term(
      m,
      k,
      al_tail(p),
      al_cons(al_cons(xan_mono_mul(m, al_head(t0), nullptr), (k * al_tail(t0))), acc)
    );
  }
}

/// Accumulate partial term products for multivariate polynomial multiplication.
[[nodiscard]] AlVal xan_poly_mul_loop(auto p1, auto p2, auto acc) {
  if (al_is_null(p1)) {
    return acc;
  } else {
    const auto t0 = al_head(p1);
    const auto prod = xan_poly_mul_term(al_head(t0), al_tail(t0), p2, nullptr);
    return xan_poly_mul_loop(al_tail(p1), p2, xan_poly_add(acc, prod, nullptr));
  }
}

/// Multiply two canonical multivariate integer polynomials over Z.
[[nodiscard]] AlVal xan_poly_mul(auto p1, auto p2) {
  if (al_is_null(p1) || al_is_null(p2)) {
    return nullptr;
  } else {
    return xan_poly_mul_loop(p1, p2, nullptr);
  }
}

/// Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
/// Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
[[nodiscard]] AlVal xan_k_poly_valid_binder_p(auto s) {
  return al_and(xan_name_sym_p(s), [&]() -> AlVal { return (!al_truthy(xan_reserved_op_p(s))); });
}

/// Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z.
[[nodiscard]] AlVal xan_k_poly_of_ast(auto expr, auto env) {
  if (al_is_int(expr)) {
    return al_cons(true, xan_poly_const(expr));
  } else if (al_is_sym(expr)) {
    if ((!al_is_null(expr)) && (!(al_eq(expr, true))) && al_has(env, expr)) {
      return al_cons(true, al_get(env, expr));
    } else {
      return al_cons(nullptr, "unbound variable in polynomial law");
    }
  } else if (al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto n = xan_proper_list_len(args);
    if (al_has(env, hd)) {
      return xan_err_cat("local variable cannot be called in polynomial law: ", al_str(hd));
    } else if (al_eq(hd, al_sym("+"))) {
      if (n < int64_t{2}) {
        return al_cons(nullptr, "bad + arity");
      } else {
        return xan_k_poly_fold_add(args, env, nullptr);
      }
    } else if (al_eq(hd, al_sym("*"))) {
      if (n < int64_t{2}) {
        return al_cons(nullptr, "bad * arity");
      } else {
        return xan_k_poly_fold_mul(args, env, xan_poly_const(int64_t{1}));
      }
    } else if (al_eq(hd, al_sym("-"))) {
      if (n == int64_t{1}) {
        return xan_let_ok((r(xan_k_poly_of_ast(al_head(args), env)))(), al_cons(true, xan_poly_neg(r)));
      } else if (n >= int64_t{2}) {
        return xan_let_ok(
          (r0(xan_k_poly_of_ast(al_head(args), env)))(),
          xan_k_poly_fold_sub(al_tail(args), env, r0)
        );
      } else {
        return al_cons(nullptr, "bad - arity");
      }
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) {
      if ((n < int64_t{2}) || (!al_truthy(xan_proper_list_p(al_head(args))))) {
        return al_cons(nullptr, "malformed let in law");
      } else {
        return xan_let_ok(
          (br(xan_k_poly_eval_par_binds(al_head(args), env, env, AlMap{})))(),
          xan_k_poly_progn(al_tail(args), br)
        );
      }
    } else if (al_eq(hd, al_sym("let*"))) {
      if ((n < int64_t{2}) || (!al_truthy(xan_proper_list_p(al_head(args))))) {
        return al_cons(nullptr, "malformed let* in law");
      } else {
        return xan_let_ok(
          (br(xan_k_poly_eval_seq_binds(al_head(args), env)))(),
          xan_k_poly_progn(al_tail(args), br)
        );
      }
    } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
      if (al_is_null(args)) {
        return al_cons(nullptr, "empty progn");
      } else {
        return xan_k_poly_progn(args, env);
      }
    } else {
      return xan_err_cat("non-polynomial op in law: ", al_str(hd));
    }
  } else {
    return al_cons(nullptr, "non-polynomial expr in law");
  }
}

/// Fold n-ary addition into a canonical polynomial in the kernel ring checker.
[[nodiscard]] AlVal xan_k_poly_fold_add(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, acc);
  } else {
    return xan_let_ok(
      (r(xan_k_poly_of_ast(al_head(args), env)))(),
      xan_k_poly_fold_add(al_tail(args), env, xan_poly_add(acc, r, nullptr))
    );
  }
}

/// Fold n-ary multiplication into a canonical polynomial in the kernel ring checker.
[[nodiscard]] AlVal xan_k_poly_fold_mul(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, acc);
  } else {
    return xan_let_ok(
      (r(xan_k_poly_of_ast(al_head(args), env)))(),
      xan_k_poly_fold_mul(al_tail(args), env, xan_poly_mul(acc, r))
    );
  }
}

/// Fold left-associative subtraction into a canonical polynomial in the kernel ring checker.
[[nodiscard]] AlVal xan_k_poly_fold_sub(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, acc);
  } else {
    return xan_let_ok(
      (r(xan_k_poly_of_ast(al_head(args), env)))(),
      xan_k_poly_fold_sub(al_tail(args), env, xan_poly_sub(acc, r))
    );
  }
}

/// Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders.
[[nodiscard]] AlVal xan_k_poly_eval_par_binds(auto bs, auto eval_env, auto out_env, auto seen) {
  if (al_is_null(bs)) {
    return al_cons(true, out_env);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) &&
      (xan_proper_list_len(b) == int64_t{2}) &&
      al_truthy(xan_k_poly_valid_binder_p(al_head(b))))) {
      return al_cons(nullptr, "bad let binding");
    } else if (al_has(seen, al_head(b))) {
      return al_cons(nullptr, "duplicate let binder");
    } else {
      return xan_let_ok(
        (vr(xan_k_poly_of_ast(al_head(al_tail(b)), eval_env)))(),
        xan_k_poly_eval_par_binds(
          al_tail(bs),
          eval_env,
          al_put(out_env, al_head(b), vr),
          al_put(seen, al_head(b), true)
        )
      );
    }
  }
}

/// Evaluate sequential let* bindings in the kernel ring evaluator.
[[nodiscard]] AlVal xan_k_poly_eval_seq_binds(auto bs, auto env) {
  if (al_is_null(bs)) {
    return al_cons(true, env);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) &&
      (xan_proper_list_len(b) == int64_t{2}) &&
      al_truthy(xan_k_poly_valid_binder_p(al_head(b))))) {
      return al_cons(nullptr, "bad let* binding");
    } else {
      return xan_let_ok(
        (vr(xan_k_poly_of_ast(al_head(al_tail(b)), env)))(),
        xan_k_poly_eval_seq_binds(al_tail(bs), al_put(env, al_head(b), vr))
      );
    }
  }
}

/// Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression.
[[nodiscard]] AlVal xan_k_poly_progn(auto xs, auto env) {
  if (al_is_null(al_tail(xs))) {
    return xan_k_poly_of_ast(al_head(xs), env);
  } else {
    return xan_let_ok(
      (r(xan_k_poly_of_ast(al_head(xs), env)))(),
      xan_k_poly_progn(al_tail(xs), env)
    );
  }
}

/// Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking.
[[nodiscard]] AlVal xan_k_make_poly_env(auto vars, auto idx, auto env) {
  if (al_is_null(vars)) {
    return al_cons(true, env);
  } else if (!al_is_pair(vars)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto v = al_head(vars);
    if ((!al_truthy(xan_k_poly_valid_binder_p(v))) || al_has(env, v)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_k_make_poly_env(
        al_tail(vars),
        al_fx_add(idx, int64_t{1}),
        al_put(env, v, xan_poly_var(idx))
      );
    }
  }
}

/// Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality.
[[nodiscard]] AlVal xan_k_check_poly_law(auto vars, auto lhs, auto rhs) {
  const auto er = xan_k_make_poly_env(vars, int64_t{0}, AlMap{});
  if (al_is_null(al_head(er))) {
    return nullptr;
  } else {
    const auto env = al_tail(er);
    const auto pl = xan_k_poly_of_ast(lhs, env);
    const auto pr = xan_k_poly_of_ast(rhs, env);
    return al_and(
      al_head(pl),
      [&]() -> AlVal {
        return al_and(al_head(pr), [&]() -> AlVal { return al_equal(al_tail(pl), al_tail(pr)); });
      }
    );
  }
}

/// Kernel check for polynomial identity over bank + terms definitions
[[nodiscard]] AlVal xan_k_poly_of_lin_rhs(auto v, auto c0, auto cs, auto pmap) {
  return xan_k_poly_lin_loop(v, cs, pmap, xan_poly_const((int64_t{0} - c0)));
}

/// Substitute existing polynomial definitions into the remaining terms of a linear equality RHS.
[[nodiscard]] AlVal xan_k_poly_lin_loop(auto v, auto cs, auto pmap, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto p = al_head(cs);
    const auto u = al_head(p);
    const auto c = al_tail(p);
    if (u == v) {
      return xan_k_poly_lin_loop(v, al_tail(cs), pmap, acc);
    } else {
      const auto pu = al_map_get_or(pmap, u, xan_poly_var(u));
      const auto term = xan_poly_scale(pu, (int64_t{0} - c), nullptr);
      return xan_k_poly_lin_loop(v, al_tail(cs), pmap, xan_poly_add(acc, term, nullptr));
    }
  }
}

/// Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank.
[[nodiscard]] AlVal xan_k_poly_replay_defs(auto steps, auto bank, auto bank_n, auto terms, auto pmap) {
  if (al_is_null(steps)) {
    return al_cons(true, pmap);
  } else {
    const auto st = al_head(steps);
    const auto tag = al_if(al_is_pair(st), [&]() { return al_head(st); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("lin-def")) && (xan_proper_list_len(st) == int64_t{4})) {
      const auto v = al_nth(int64_t{1}, st);
      const auto i1 = al_nth(int64_t{2}, st);
      const auto i2 = al_nth(int64_t{3}, st);
      if ((!al_is_int(v)) ||
        al_has(pmap, v) ||
        (!(al_truthy(xan_term_is_int_p(v, terms)))) ||
        (!al_is_int(i1)) ||
        (!al_is_int(i2)) ||
        (i1 < int64_t{0}) ||
        (i1 >= bank_n) ||
        (i2 < int64_t{0}) ||
        (i2 >= bank_n)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto l1 = al_get(bank, i1);
        const auto l2 = al_get(bank, i2);
        const auto s = xan_lin_add(l1, l2);
        if ((al_head(s) == int64_t{0}) &&
          al_is_null(al_tail(s)) &&
          (xan_lin_coeff(al_tail(l1), v) == int64_t{1})) {
          const auto pv = xan_k_poly_of_lin_rhs(v, al_head(l1), al_tail(l1), pmap);
          return xan_k_poly_replay_defs(al_tail(steps), bank, bank_n, terms, al_put(pmap, v, pv));
        } else {
          return al_cons(nullptr, nullptr);
        }
      }
    } else if (al_eq(tag, al_sym("mul-def")) && (xan_proper_list_len(st) == int64_t{2})) {
      const auto v = al_nth(int64_t{1}, st);
      if ((!al_is_int(v)) || al_has(pmap, v) || (!(al_has(terms, v)))) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto td = al_get(terms, v);
        if (!(al_eq(al_at_c<0>(td), al_sym("mul")))) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto va = al_at_c<1>(td);
          const auto vb = al_at_c<2>(td);
          if ((va == v) ||
            (vb == v) ||
            (!(al_truthy(xan_term_is_int_p(va, terms)))) ||
            (!(al_truthy(xan_term_is_int_p(vb, terms))))) {
            return al_cons(nullptr, nullptr);
          } else {
            const auto pa = al_map_get_or(pmap, va, xan_poly_var(va));
            const auto pb = al_map_get_or(pmap, vb, xan_poly_var(vb));
            const auto pv = xan_poly_mul(pa, pb);
            return xan_k_poly_replay_defs(al_tail(steps), bank, bank_n, terms, al_put(pmap, v, pv));
          }
        }
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions.
[[nodiscard]] AlVal xan_k_check_poly_def_eq(auto bank, auto bank_n, auto terms, auto v1, auto v2, auto def_steps) {
  if ((!(al_truthy(xan_term_is_int_p(v1, terms)))) ||
    (!(al_truthy(xan_term_is_int_p(v2, terms)))) ||
    (!al_truthy(xan_proper_list_p(def_steps)))) {
    return nullptr;
  } else {
    const auto r = xan_k_poly_replay_defs(def_steps, bank, bank_n, terms, AlMap{});
    if (al_is_null(al_head(r))) {
      return nullptr;
    } else {
      const auto pmap = al_tail(r);
      const auto p1 = al_map_get_or(pmap, v1, xan_poly_var(v1));
      const auto p2 = al_map_get_or(pmap, v2, xan_poly_var(v2));
      return al_equal(p1, p2);
    }
  }
}

/// Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =)
[[nodiscard]] AlVal xan_pair_mem_sym_p(auto xs, auto a, auto b) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto p = al_head(xs);
    if (((al_head(p) == a) && (al_tail(p) == b)) || ((al_head(p) == b) && (al_tail(p) == a))) {
      return true;
    } else {
      return xan_pair_mem_sym_p(al_tail(xs), a, b);
    }
  }
}

/// Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec.
[[nodiscard]] AlVal xan_exact_int_vec_kind_p(auto vt) {
  return (al_eq(vt, al_sym("i64vec")) || al_eq(vt, al_sym("i32vec")) || al_eq(vt, al_sym("u8vec")));
}

/// Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits).
[[nodiscard]] AlVal xan_terms_disjoint_p(auto t1, auto t2, auto terms) {
  if ((!al_is_int(t1)) || (!al_is_int(t2)) || (!(al_has(terms, t1))) || (!(al_has(terms, t2)))) {
    return nullptr;
  } else {
    const auto d1 = al_get(terms, t1);
    const auto d2 = al_get(terms, t2);
    if (al_eq(al_at_c<0>(d1), al_sym("app")) && al_eq(al_at_c<0>(d2), al_sym("app"))) {
      const auto op1 = al_at_c<1>(d1);
      const auto op2 = al_at_c<1>(d2);
      if (al_is_pair(op1) &&
        al_eq(al_head(op1), al_sym("ctor")) &&
        al_is_pair(op2) &&
        al_eq(al_head(op2), al_sym("ctor"))) {
        return (!(al_eq(al_tail(op1), al_tail(op2))));
      } else if (al_is_pair(op1) &&
        al_eq(al_head(op1), al_sym("bool-lit")) &&
        al_is_pair(op2) &&
        al_eq(al_head(op2), al_sym("bool-lit"))) {
        return (!(al_eq(al_tail(op1), al_tail(op2))));
      } else if (al_is_pair(op1) &&
        al_eq(al_head(op1), al_sym("lit")) &&
        al_is_pair(op2) &&
        al_eq(al_head(op2), al_sym("lit"))) {
        const auto k1 = al_at_c<3>(d1);
        const auto k2 = al_at_c<3>(d2);
        return ((al_eq(k1, al_sym("str")) || al_eq(k1, al_sym("sym"))) &&
          al_eq(k1, k2) &&
          (!(al_equal(al_tail(op1), al_tail(op2)))));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
/// Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
[[nodiscard]] AlVal xan_k_check_teq_list(auto hyps_le, auto hyps_teq, auto terms, auto pfs, auto a1, auto a2, auto depth) {
  if (al_is_null(pfs) && al_is_null(a1) && al_is_null(a2)) {
    return true;
  } else if ((!al_is_pair(pfs)) || (!al_is_pair(a1)) || (!al_is_pair(a2))) {
    return nullptr;
  } else {
    return al_and(
      xan_k_check_teq(
        hyps_le,
        hyps_teq,
        terms,
        al_head(pfs),
        al_head(a1),
        al_head(a2),
        al_fx_add(depth, int64_t{1})
      ),
      [&]() -> AlVal {
        return xan_k_check_teq_list(
          hyps_le,
          hyps_teq,
          terms,
          al_tail(pfs),
          al_tail(a1),
          al_tail(a2),
          depth
        );
      }
    );
  }
}

/// Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj).
[[nodiscard]] AlVal xan_k_check_teq(auto hyps_le, auto hyps_teq, auto terms, auto pf, auto t1, auto t2, auto depth) {
  if ((depth > int64_t{64}) ||
    (!al_is_pair(pf)) ||
    (!al_truthy(xan_proper_list_p(pf))) ||
    (!al_is_int(t1)) ||
    (!al_is_int(t2)) ||
    (!(al_has(terms, t1))) ||
    (!(al_has(terms, t2))) ||
    al_truthy([&]() -> AlVal {
      const auto k1 = xan_term_kind(t1, terms);
      const auto k2 = xan_term_kind(t2, terms);
      return (!(al_equal(k1, k2) || (al_truthy(xan_int_k_p(k1)) && al_truthy(xan_int_k_p(k2)))));
    }())) {
    return nullptr;
  } else {
    const auto tag = al_head(pf);
    if (al_eq(tag, al_sym("refl"))) {
      return (t1 == t2);
    } else if (al_eq(tag, al_sym("hyp"))) {
      return xan_pair_mem_sym_p(hyps_teq, t1, t2);
    } else if (al_eq(tag, al_sym("sym")) && (xan_proper_list_len(pf) == int64_t{2})) {
      return xan_k_check_teq(
        hyps_le,
        hyps_teq,
        terms,
        al_head(al_tail(pf)),
        t2,
        t1,
        al_fx_add(depth, int64_t{1})
      );
    } else if (al_eq(tag, al_sym("trans")) && (xan_proper_list_len(pf) == int64_t{4})) {
      const auto mid = al_nth(int64_t{1}, pf);
      return al_and(
        al_is_int(mid),
        [&]() -> AlVal {
          return al_and(
            al_has(terms, mid),
            [&]() -> AlVal {
              return al_and(
                xan_k_check_teq(
                  hyps_le,
                  hyps_teq,
                  terms,
                  al_nth(int64_t{2}, pf),
                  t1,
                  mid,
                  al_fx_add(depth, int64_t{1})
                ),
                [&]() -> AlVal {
                  return xan_k_check_teq(
                    hyps_le,
                    hyps_teq,
                    terms,
                    al_nth(int64_t{3}, pf),
                    mid,
                    t2,
                    al_fx_add(depth, int64_t{1})
                  );
                }
              );
            }
          );
        }
      );
    } else if (al_eq(tag, al_sym("congr")) && (xan_proper_list_len(pf) == int64_t{2})) {
      const auto d1 = al_get(terms, t1);
      const auto d2 = al_get(terms, t2);
      return al_and(
        al_eq(al_at_c<0>(d1), al_sym("app")),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_at_c<0>(d2), al_sym("app")),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_at_c<1>(d1), al_at_c<1>(d2)),
                [&]() -> AlVal {
                  return al_and(
                    xan_proper_list_p(al_head(al_tail(pf))),
                    [&]() -> AlVal {
                      return xan_k_check_teq_list(
                        hyps_le,
                        hyps_teq,
                        terms,
                        al_head(al_tail(pf)),
                        al_at_c<2>(d1),
                        al_at_c<2>(d2),
                        depth
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    } else if (al_eq(tag, al_sym("lia-eq")) && (xan_proper_list_len(pf) == int64_t{3})) {
      if (!(al_truthy(xan_term_is_int_p(t1, terms)) && al_truthy(xan_term_is_int_p(t2, terms)))) {
        return nullptr;
      } else {
        const auto lt_ineq = xan_lin_lt(t1, t2);
        const auto gt_ineq = xan_lin_lt(t2, t1);
        return al_and(
          xan_k_check_refutation(
            al_cons(lt_ineq, hyps_le),
            hyps_teq,
            nullptr,
            terms,
            al_nth(int64_t{1}, pf),
            al_fx_add(depth, int64_t{1})
          ),
          [&]() -> AlVal {
            return xan_k_check_refutation(
              al_cons(gt_ineq, hyps_le),
              hyps_teq,
              nullptr,
              terms,
              al_nth(int64_t{2}, pf),
              al_fx_add(depth, int64_t{1})
            );
          }
        );
      }
    } else if (al_eq(tag, al_sym("struct-proj")) && (xan_proper_list_len(pf) == int64_t{2})) {
      const auto idx = al_head(al_tail(pf));
      const auto d1 = al_get(terms, t1);
      if (!(al_is_int(idx) &&
        (idx >= int64_t{0}) &&
        al_eq(al_at_c<0>(d1), al_sym("app")) &&
        al_is_pair(al_at_c<1>(d1)) &&
        al_eq(al_head(al_at_c<1>(d1)), al_sym("sget")) &&
        (xan_proper_list_len(al_at_c<2>(d1)) == int64_t{1}))) {
        return nullptr;
      } else {
        const auto op1 = al_tail(al_at_c<1>(d1));
        const auto sn1 = al_head(op1);
        const auto fi1 = al_tail(op1);
        const auto arg = al_head(al_at_c<2>(d1));
        if (!((fi1 == idx) && al_has(terms, arg))) {
          return nullptr;
        } else {
          const auto da = al_get(terms, arg);
          return (al_eq(al_at_c<0>(da), al_sym("app")) &&
            al_is_pair(al_at_c<1>(da)) &&
            al_eq(al_head(al_at_c<1>(da)), al_sym("smake")) &&
            al_eq(al_tail(al_at_c<1>(da)), sn1) &&
            (idx < xan_proper_list_len(al_at_c<2>(da))) &&
            (al_nth(idx, al_at_c<2>(da)) == t2));
        }
      }
    } else if (al_eq(tag, al_sym("vec-ref-set-same")) && (xan_proper_list_len(pf) == int64_t{5})) {
      const auto eq_ij = al_nth(int64_t{1}, pf);
      const auto vlen_id = al_nth(int64_t{2}, pf);
      const auto cert_ge0 = al_nth(int64_t{3}, pf);
      const auto cert_lt = al_nth(int64_t{4}, pf);
      const auto d1 = al_get(terms, t1);
      if (!(al_eq(al_at_c<0>(d1), al_sym("app")) &&
        al_is_pair(al_at_c<1>(d1)) &&
        al_eq(al_head(al_at_c<1>(d1)), al_sym("vref")) &&
        al_truthy(xan_exact_int_vec_kind_p(al_tail(al_at_c<1>(d1)))) &&
        (xan_proper_list_len(al_at_c<2>(d1)) == int64_t{2}))) {
        return nullptr;
      } else {
        const auto vt = al_tail(al_at_c<1>(d1));
        const auto vs = al_nth(int64_t{0}, al_at_c<2>(d1));
        const auto j = al_nth(int64_t{1}, al_at_c<2>(d1));
        if (!(al_has(terms, vs) &&
          al_has(terms, vlen_id) &&
          al_truthy(xan_term_is_int_p(j, terms)) &&
          al_truthy(xan_term_is_int_p(vlen_id, terms)))) {
          return nullptr;
        } else {
          const auto ds = al_get(terms, vs);
          const auto dl = al_get(terms, vlen_id);
          if (!(al_eq(al_at_c<0>(ds), al_sym("app")) &&
            al_is_pair(al_at_c<1>(ds)) &&
            al_eq(al_head(al_at_c<1>(ds)), al_sym("vset")) &&
            al_eq(al_tail(al_at_c<1>(ds)), vt) &&
            (xan_proper_list_len(al_at_c<2>(ds)) == int64_t{3}) &&
            al_eq(al_at_c<0>(dl), al_sym("app")) &&
            al_eq(al_at_c<1>(dl), al_sym("vlen")) &&
            (xan_proper_list_len(al_at_c<2>(dl)) == int64_t{1}) &&
            (al_head(al_at_c<2>(dl)) == al_nth(int64_t{0}, al_at_c<2>(ds))))) {
            return nullptr;
          } else {
            const auto i = al_nth(int64_t{1}, al_at_c<2>(ds));
            const auto x = al_nth(int64_t{2}, al_at_c<2>(ds));
            return al_and(
              (x == t2),
              [&]() -> AlVal {
                return al_and(
                  xan_term_is_int_p(i, terms),
                  [&]() -> AlVal {
                    return al_and(
                      xan_term_is_int_p(x, terms),
                      [&]() -> AlVal {
                        return al_and(
                          xan_k_check_teq(hyps_le, hyps_teq, terms, eq_ij, i, j, al_fx_add(depth, int64_t{1})),
                          [&]() -> AlVal {
                            return al_and(
                              xan_k_check_refutation(
                                al_cons(xan_lin_add(xan_lin_var(i), xan_lin_const(int64_t{1})), hyps_le),
                                hyps_teq,
                                nullptr,
                                terms,
                                cert_ge0,
                                al_fx_add(depth, int64_t{1})
                              ),
                              [&]() -> AlVal {
                                return xan_k_check_refutation(
                                  al_cons(xan_lin_diff(vlen_id, i), hyps_le),
                                  hyps_teq,
                                  nullptr,
                                  terms,
                                  cert_lt,
                                  al_fx_add(depth, int64_t{1})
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
      }
    } else if (al_eq(tag, al_sym("vec-ref-make")) && (xan_proper_list_len(pf) == int64_t{3})) {
      const auto cert_ge0 = al_nth(int64_t{1}, pf);
      const auto cert_lt = al_nth(int64_t{2}, pf);
      const auto d1 = al_get(terms, t1);
      if (!(al_eq(al_at_c<0>(d1), al_sym("app")) &&
        al_is_pair(al_at_c<1>(d1)) &&
        al_eq(al_head(al_at_c<1>(d1)), al_sym("vref")) &&
        al_truthy(xan_exact_int_vec_kind_p(al_tail(al_at_c<1>(d1)))) &&
        (xan_proper_list_len(al_at_c<2>(d1)) == int64_t{2}))) {
        return nullptr;
      } else {
        const auto vt = al_tail(al_at_c<1>(d1));
        const auto vm = al_nth(int64_t{0}, al_at_c<2>(d1));
        const auto j = al_nth(int64_t{1}, al_at_c<2>(d1));
        if (!(al_has(terms, vm) && al_truthy(xan_term_is_int_p(j, terms)))) {
          return nullptr;
        } else {
          const auto dm = al_get(terms, vm);
          if (!(al_eq(al_at_c<0>(dm), al_sym("app")) &&
            al_is_pair(al_at_c<1>(dm)) &&
            al_eq(al_head(al_at_c<1>(dm)), al_sym("vmake")) &&
            al_eq(al_tail(al_at_c<1>(dm)), vt) &&
            (xan_proper_list_len(al_at_c<2>(dm)) == int64_t{2}))) {
            return nullptr;
          } else {
            const auto n = al_nth(int64_t{0}, al_at_c<2>(dm));
            const auto x = al_nth(int64_t{1}, al_at_c<2>(dm));
            return al_and(
              (x == t2),
              [&]() -> AlVal {
                return al_and(
                  xan_term_is_int_p(n, terms),
                  [&]() -> AlVal {
                    return al_and(
                      xan_term_is_int_p(x, terms),
                      [&]() -> AlVal {
                        return al_and(
                          xan_k_check_refutation(
                            al_cons(xan_lin_add(xan_lin_var(j), xan_lin_const(int64_t{1})), hyps_le),
                            hyps_teq,
                            nullptr,
                            terms,
                            cert_ge0,
                            al_fx_add(depth, int64_t{1})
                          ),
                          [&]() -> AlVal {
                            return xan_k_check_refutation(
                              al_cons(xan_lin_diff(n, j), hyps_le),
                              hyps_teq,
                              nullptr,
                              terms,
                              cert_lt,
                              al_fx_add(depth, int64_t{1})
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
      }
    } else if (al_eq(tag, al_sym("ctor-inj")) && (xan_proper_list_len(pf) == int64_t{5})) {
      const auto c1 = al_nth(int64_t{1}, pf);
      const auto c2 = al_nth(int64_t{2}, pf);
      const auto idx = al_nth(int64_t{3}, pf);
      const auto eq_c = al_nth(int64_t{4}, pf);
      if (!(al_is_int(c1) &&
        al_is_int(c2) &&
        al_has(terms, c1) &&
        al_has(terms, c2) &&
        al_is_int(idx) &&
        (idx >= int64_t{0}))) {
        return nullptr;
      } else {
        const auto d1 = al_get(terms, c1);
        const auto d2 = al_get(terms, c2);
        return al_and(
          al_eq(al_at_c<0>(d1), al_sym("app")),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_at_c<0>(d2), al_sym("app")),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_at_c<1>(d1)),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(al_head(al_at_c<1>(d1)), al_sym("ctor")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_at_c<1>(d1), al_at_c<1>(d2)),
                          [&]() -> AlVal {
                            return al_and(
                              (idx < xan_proper_list_len(al_at_c<2>(d1))),
                              [&]() -> AlVal {
                                return al_and(
                                  (idx < xan_proper_list_len(al_at_c<2>(d2))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_nth(idx, al_at_c<2>(d1)) == t1),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_nth(idx, al_at_c<2>(d2)) == t2),
                                          [&]() -> AlVal {
                                            return xan_k_check_teq(hyps_le, hyps_teq, terms, eq_c, c1, c2, al_fx_add(depth, int64_t{1}));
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
    } else {
      return nullptr;
    }
  }
}

/// Kernel CG Bank Loader & Step Replayer
/// Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
[[nodiscard]] AlVal xan_k_load_bank(auto hyps, auto idx, auto bank) {
  if (al_is_null(hyps)) {
    return al_cons(idx, bank);
  } else {
    return xan_k_load_bank(
      al_tail(hyps),
      al_fx_add(idx, int64_t{1}),
      al_put(bank, idx, al_head(hyps))
    );
  }
}

/// Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities.
[[nodiscard]] AlVal xan_k_eval_comb(auto wlist, auto bank, auto bank_n, auto acc) {
  if (al_is_null(wlist)) {
    return al_cons(true, acc);
  } else if (!al_is_pair(wlist)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto p = al_head(wlist);
    if (!(al_is_pair(p) &&
      al_is_int(al_head(p)) &&
      al_is_int(al_tail(p)) &&
      (al_head(p) >= int64_t{0}) &&
      (al_head(p) < bank_n) &&
      (al_tail(p) > int64_t{0}))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto scaled = xan_lin_scale(al_get(bank, al_head(p)), al_tail(p));
      return xan_k_eval_comb(al_tail(wlist), bank, bank_n, xan_lin_add(acc, scaled));
    }
  }
}

/// Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1}
[[nodiscard]] AlVal xan_k_extract_unit_bound(auto lin, auto expected_v) {
  const auto cs = al_tail(lin);
  if (al_is_pair(cs) && al_is_null(al_tail(cs)) && (al_head(al_head(cs)) == expected_v)) {
    const auto s = al_tail(al_head(cs));
    if ((s == int64_t{1}) || (s == int64_t{-1})) {
      return al_cons(s, al_head(lin));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects).
[[nodiscard]] AlVal xan_k_cg_mccormick(auto st, auto bank, auto bank_n, auto terms) {
  const auto mv = al_nth(int64_t{1}, st);
  const auto i1 = al_nth(int64_t{2}, st);
  const auto i2 = al_nth(int64_t{3}, st);
  if (!(al_is_int(mv) &&
    al_has(terms, mv) &&
    al_is_int(i1) &&
    al_is_int(i2) &&
    (i1 >= int64_t{0}) &&
    (i1 < bank_n) &&
    (i2 >= int64_t{0}) &&
    (i2 < bank_n))) {
    return nullptr;
  } else {
    const auto td = al_get(terms, mv);
    if (!(al_eq(al_at_c<0>(td), al_sym("mul")))) {
      return nullptr;
    } else {
      const auto va = al_at_c<1>(td);
      const auto vb = al_at_c<2>(td);
      if (!(al_truthy(xan_term_is_int_p(va, terms)) && al_truthy(xan_term_is_int_p(vb, terms)))) {
        return nullptr;
      } else {
        const auto b1 = xan_k_extract_unit_bound(al_get(bank, i1), va);
        const auto b2 = xan_k_extract_unit_bound(al_get(bank, i2), vb);
        if (al_is_null(b1) || al_is_null(b2)) {
          return nullptr;
        } else {
          const auto s1 = al_head(b1);
          const auto k1 = al_tail(b1);
          const auto s2 = al_head(b2);
          const auto k2 = al_tail(b2);
          const auto l0 = xan_lin_const((int64_t{0} - (k1 * k2)));
          const auto l1 = xan_lin_add(l0, xan_lin_var_c(mv, (int64_t{0} - (s1 * s2))));
          const auto l2 = xan_lin_add(l1, xan_lin_var_c(va, (int64_t{0} - (s1 * k2))));
          return xan_lin_add(l2, xan_lin_var_c(vb, (int64_t{0} - (s2 * k1))));
        }
      }
    }
  }
}

/// Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds.
[[nodiscard]] AlVal xan_k_cg_mul_const(auto st, auto bank, auto bank_n, auto terms) {
  const auto mv = al_nth(int64_t{1}, st);
  const auto wa = al_nth(int64_t{2}, st);
  const auto i1 = al_nth(int64_t{3}, st);
  const auto i2 = al_nth(int64_t{4}, st);
  const auto side = al_nth(int64_t{5}, st);
  if (!(al_is_int(mv) &&
    al_has(terms, mv) &&
    al_is_int(wa) &&
    ((wa == int64_t{0}) || (wa == int64_t{1})) &&
    al_is_int(side) &&
    ((side == int64_t{1}) || (side == int64_t{-1})) &&
    al_is_int(i1) &&
    al_is_int(i2) &&
    (i1 >= int64_t{0}) &&
    (i1 < bank_n) &&
    (i2 >= int64_t{0}) &&
    (i2 < bank_n))) {
    return nullptr;
  } else {
    const auto td = al_get(terms, mv);
    if (!(al_eq(al_at_c<0>(td), al_sym("mul")))) {
      return nullptr;
    } else {
      const auto va = al_at_c<1>(td);
      const auto vb = al_at_c<2>(td);
      if (!(al_truthy(xan_term_is_int_p(va, terms)) && al_truthy(xan_term_is_int_p(vb, terms)))) {
        return nullptr;
      } else {
        const auto vc = al_if((wa == int64_t{0}), [&]() { return va; }, [&]() { return vb; });
        const auto vo = al_if((wa == int64_t{0}), [&]() { return vb; }, [&]() { return va; });
        const auto b1 = xan_k_extract_unit_bound(al_get(bank, i1), vc);
        const auto b2 = xan_k_extract_unit_bound(al_get(bank, i2), vc);
        if ((!al_is_null(b1)) &&
          (!al_is_null(b2)) &&
          (al_head(b1) == int64_t{1}) &&
          (al_head(b2) == int64_t{-1}) &&
          ((al_tail(b1) + al_tail(b2)) == int64_t{0})) {
          const auto c = al_tail(b2);
          const auto eq_lin = xan_lin_sub(xan_lin_var(mv), xan_lin_var_c(vo, c));
          if (side == int64_t{1}) {
            return eq_lin;
          } else {
            return xan_lin_neg(eq_lin);
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects).
[[nodiscard]] AlVal xan_k_cg_mul_sq(auto st, auto terms) {
  const auto mv = al_nth(int64_t{1}, st);
  if (!(al_is_int(mv) && al_has(terms, mv))) {
    return nullptr;
  } else {
    const auto td = al_get(terms, mv);
    if (al_eq(al_at_c<0>(td), al_sym("mul")) &&
      (al_at_c<1>(td) == al_at_c<2>(td)) &&
      al_truthy(xan_term_is_int_p(al_at_c<1>(td), terms))) {
      return xan_lin_var_c(mv, int64_t{-1});
    } else {
      return nullptr;
    }
  }
}

/// Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d).
[[nodiscard]] AlVal xan_k_cg_fdiv_c(auto st, auto terms) {
  const auto qv = al_nth(int64_t{1}, st);
  const auto w = al_nth(int64_t{2}, st);
  if (!(al_is_int(qv) &&
    al_has(terms, qv) &&
    al_is_int(w) &&
    ((w == int64_t{1}) || (w == int64_t{2})))) {
    return nullptr;
  } else {
    const auto td = al_get(terms, qv);
    if (!(al_eq(al_at_c<0>(td), al_sym("fdiv-c")))) {
      return nullptr;
    } else {
      const auto va = al_at_c<1>(td);
      const auto d = al_at_c<2>(td);
      if ((!(al_truthy(xan_term_is_int_p(va, terms)))) || (!al_is_int(d)) || (d == int64_t{0})) {
        return nullptr;
      } else if (d > int64_t{0}) {
        if (w == int64_t{1}) {
          return xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va));
        } else {
          return xan_lin_add(
            xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d)),
            xan_lin_const((int64_t{1} - d))
          );
        }
      } else if (w == int64_t{1}) {
        return xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d));
      } else {
        return xan_lin_add(
          xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va)),
          xan_lin_const((d + int64_t{1}))
        );
      }
    }
  }
}

/// Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va.
[[nodiscard]] AlVal xan_k_cg_fmod_c(auto st, auto terms) {
  const auto rv = al_nth(int64_t{1}, st);
  const auto qv = al_nth(int64_t{2}, st);
  const auto w = al_nth(int64_t{3}, st);
  if (!(al_is_int(rv) &&
    al_is_int(qv) &&
    al_has(terms, rv) &&
    al_has(terms, qv) &&
    al_is_int(w) &&
    (w >= int64_t{1}) &&
    (w <= int64_t{4}))) {
    return nullptr;
  } else {
    const auto tr = al_get(terms, rv);
    const auto tq = al_get(terms, qv);
    if (!(al_eq(al_at_c<0>(tr), al_sym("fmod-c")) &&
      al_eq(al_at_c<0>(tq), al_sym("fdiv-c")) &&
      (al_at_c<1>(tr) == al_at_c<1>(tq)) &&
      al_truthy(xan_term_is_int_p(al_at_c<1>(tr), terms)) &&
      al_is_int(al_at_c<2>(tr)) &&
      al_is_int(al_at_c<2>(tq)) &&
      (al_at_c<2>(tr) == al_at_c<2>(tq)) &&
      (!(al_at_c<2>(tr) == int64_t{0})))) {
      return nullptr;
    } else {
      const auto va = al_at_c<1>(tr);
      const auto d = al_at_c<2>(tr);
      if (w == int64_t{1}) {
        return xan_lin_add(xan_lin_diff(rv, va), xan_lin_var_c(qv, d));
      } else if (w == int64_t{2}) {
        return xan_lin_sub(xan_lin_diff(va, rv), xan_lin_var_c(qv, d));
      } else if (w == int64_t{3}) {
        if (d > int64_t{0}) {
          return xan_lin_var_c(rv, int64_t{-1});
        } else {
          return xan_lin_var(rv);
        }
      } else {
        if (d > int64_t{0}) {
          return xan_lin_add(xan_lin_var(rv), xan_lin_const((int64_t{1} - d)));
        } else {
          return xan_lin_add(xan_lin_var_c(rv, int64_t{-1}), xan_lin_const((d + int64_t{1})));
        }
      }
    }
  }
}

/// Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor.
[[nodiscard]] AlVal xan_k_cg_fdiv_var(auto st, auto bank, auto bank_n, auto terms) {
  const auto qv = al_nth(int64_t{1}, st);
  const auto rv = al_nth(int64_t{2}, st);
  const auto pv = al_nth(int64_t{3}, st);
  const auto isign = al_nth(int64_t{4}, st);
  const auto w = al_nth(int64_t{5}, st);
  if (!(al_is_int(qv) &&
    al_is_int(rv) &&
    al_is_int(pv) &&
    al_has(terms, qv) &&
    al_has(terms, rv) &&
    al_has(terms, pv) &&
    al_is_int(isign) &&
    (isign >= int64_t{0}) &&
    (isign < bank_n) &&
    al_is_int(w) &&
    (w >= int64_t{1}) &&
    (w <= int64_t{4}))) {
    return nullptr;
  } else {
    const auto tq = al_get(terms, qv);
    const auto tr = al_get(terms, rv);
    const auto tp = al_get(terms, pv);
    if (!(al_eq(al_at_c<0>(tq), al_sym("fdiv")) &&
      al_eq(al_at_c<0>(tr), al_sym("fmod")) &&
      al_eq(al_at_c<0>(tp), al_sym("mul")) &&
      (al_at_c<1>(tq) == al_at_c<1>(tr)) &&
      (al_at_c<2>(tq) == al_at_c<2>(tr)) &&
      (al_at_c<1>(tp) == qv) &&
      (al_at_c<2>(tp) == al_at_c<2>(tq)) &&
      al_truthy(xan_term_is_int_p(al_at_c<1>(tq), terms)) &&
      al_truthy(xan_term_is_int_p(al_at_c<2>(tq), terms)))) {
      return nullptr;
    } else {
      const auto va = al_at_c<1>(tq);
      const auto vd = al_at_c<2>(tq);
      const auto sb = xan_k_extract_unit_bound(al_get(bank, isign), vd);
      const auto is_pos = ((!al_is_null(sb)) && (al_head(sb) == int64_t{-1}) && (al_tail(sb) >= int64_t{1}));
      const auto is_neg = ((!al_is_null(sb)) && (al_head(sb) == int64_t{1}) && (al_tail(sb) >= int64_t{1}));
      if (!(al_truthy(is_pos) || al_truthy(is_neg))) {
        return nullptr;
      } else if (w == int64_t{1}) {
        return xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va));
      } else if (w == int64_t{2}) {
        return xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)));
      } else if (w == int64_t{3}) {
        if (al_truthy(is_pos)) {
          return xan_lin_var_c(rv, int64_t{-1});
        } else {
          return xan_lin_var(rv);
        }
      } else {
        if (al_truthy(is_pos)) {
          return xan_lin_lt(rv, vd);
        } else {
          return xan_lin_lt(vd, rv);
        }
      }
    }
  }
}

/// Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof.
[[nodiscard]] AlVal xan_k_cg_eq_step(auto st, auto tag, auto bank, auto bank_n, auto hyps_le, auto hyps_teq, auto terms, auto depth) {
  const auto v1 = al_nth(int64_t{1}, st);
  const auto v2 = al_nth(int64_t{2}, st);
  const auto pf = al_nth(int64_t{3}, st);
  const auto side = al_nth(int64_t{4}, st);
  if (al_is_int(side) &&
    ((side == int64_t{1}) || (side == int64_t{-1})) &&
    al_truthy([&]() -> AlVal {
      if (al_eq(tag, al_sym("poly-eq"))) {
        return al_and(
          xan_proper_list_p(pf),
          [&]() -> AlVal {
            return xan_k_check_poly_def_eq(bank, bank_n, terms, v1, v2, pf);
          }
        );
      } else {
        return al_and(
          xan_term_is_int_p(v1, terms),
          [&]() -> AlVal {
            return al_and(
              xan_term_is_int_p(v2, terms),
              [&]() -> AlVal {
                return xan_k_check_teq(hyps_le, hyps_teq, terms, pf, v1, v2, al_fx_add(depth, int64_t{1}));
              }
            );
          }
        );
      }
    }())) {
    if (side == int64_t{1}) {
      return xan_lin_diff(v1, v2);
    } else {
      return xan_lin_diff(v2, v1);
    }
  } else {
    return nullptr;
  }
}

/// Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it.
[[nodiscard]] AlVal xan_k_cg_step(auto st, auto bank, auto bank_n, auto hyps_le, auto hyps_teq, auto terms, auto depth) {
  const auto tag = al_if((al_is_pair(st) && al_truthy(xan_proper_list_p(st))), [&]() { return al_head(st); }, [&]() { return nullptr; });
  const auto n = al_if((al_is_pair(st) && al_truthy(xan_proper_list_p(st))), [&]() { return xan_proper_list_len(st); }, [&]() { return int64_t{0}; });
  if (al_eq(tag, al_sym("comb")) &&
    (n == int64_t{2}) &&
    al_is_pair(al_head(al_tail(st))) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(st))))) {
    const auto cr = xan_k_eval_comb(al_head(al_tail(st)), bank, bank_n, xan_lin_const(int64_t{0}));
    if (al_is_null(al_head(cr))) {
      return nullptr;
    } else {
      return al_tail(cr);
    }
  } else if (al_eq(tag, al_sym("div")) && (n == int64_t{3})) {
    const auto idx = al_nth(int64_t{1}, st);
    const auto d = al_nth(int64_t{2}, st);
    if (!(al_is_int(idx) &&
      al_is_int(d) &&
      (idx >= int64_t{0}) &&
      (idx < bank_n) &&
      (d > int64_t{0}))) {
      return nullptr;
    } else {
      return xan_lin_cg_div(al_get(bank, idx), d);
    }
  } else if (al_eq(tag, al_sym("mccormick")) && (n == int64_t{4})) {
    return xan_k_cg_mccormick(st, bank, bank_n, terms);
  } else if (al_eq(tag, al_sym("mul-const")) && (n == int64_t{6})) {
    return xan_k_cg_mul_const(st, bank, bank_n, terms);
  } else if (al_eq(tag, al_sym("mul-sq")) && (n == int64_t{2})) {
    return xan_k_cg_mul_sq(st, terms);
  } else if (al_eq(tag, al_sym("fdiv-c")) && (n == int64_t{3})) {
    return xan_k_cg_fdiv_c(st, terms);
  } else if (al_eq(tag, al_sym("fmod-c")) && (n == int64_t{4})) {
    return xan_k_cg_fmod_c(st, terms);
  } else if (al_eq(tag, al_sym("fdiv-var")) && (n == int64_t{6})) {
    return xan_k_cg_fdiv_var(st, bank, bank_n, terms);
  } else if ((al_eq(tag, al_sym("poly-eq")) || al_eq(tag, al_sym("teq-le"))) && (n == int64_t{5})) {
    return xan_k_cg_eq_step(st, tag, bank, bank_n, hyps_le, hyps_teq, terms, depth);
  } else {
    return nullptr;
  }
}

/// Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions.
[[nodiscard]] AlVal xan_k_replay_cg(auto steps, auto bank, auto bank_n, auto hyps_le, auto hyps_teq, auto terms, auto depth) {
  if (al_is_null(steps)) {
    return al_cons(true, al_cons(bank_n, bank));
  } else if (!al_is_pair(steps)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto res = xan_k_cg_step(al_head(steps), bank, bank_n, hyps_le, hyps_teq, terms, depth);
    if (al_is_null(res)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_k_replay_cg(
        al_tail(steps),
        al_put(bank, bank_n, res),
        al_fx_add(bank_n, int64_t{1}),
        hyps_le,
        hyps_teq,
        terms,
        depth
      );
    }
  }
}

/// Index the immutable hypothesis list directly for the sparse, no-derivation proof path.
// local
[[nodiscard]] AlVal xan_k_hyp_at(std::vector<AlVal> hyps, int64_t idx) {
  if (al_list_empty(hyps)) {
    return nullptr;
  } else if (idx == int64_t{0}) {
    return al_head(hyps);
  } else {
    return xan_k_hyp_at(al_tail(hyps), al_fx_sub(idx, int64_t{1}));
  }
}

/// Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank.
// local
[[nodiscard]] std::pair<bool, AlVal> xan_k_comb_hyps(std::vector<AlVal> weights, std::vector<AlVal> hyps, int64_t n, auto acc) {
  if (al_list_empty(weights)) {
    return std::pair<bool, AlVal>{true, acc};
  } else {
    const auto p = al_head(weights);
    if (!(al_is_pair(p) &&
      al_is_int(al_head(p)) &&
      al_is_int(al_tail(p)) &&
      (al_head(p) >= int64_t{0}) &&
      (al_head(p) < n) &&
      (al_tail(p) > int64_t{0}))) {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    } else {
      const auto scaled = xan_lin_scale(xan_k_hyp_at(hyps, al_head(p)), al_tail(p));
      return xan_k_comb_hyps(al_tail(weights), hyps, n, xan_lin_add(acc, scaled));
    }
  }
}

/// Main Zero-Trust Proof Kernel Entrypoint
[[nodiscard]] AlVal xan_k_check_refutation(auto hyps_le, auto hyps_teq, auto hyps_tne, auto terms, auto cert, auto depth) {
  if ((depth > int64_t{64}) || (!al_is_pair(cert)) || (!al_truthy(xan_proper_list_p(cert)))) {
    return nullptr;
  } else {
    const auto tag = al_head(cert);
    if (al_eq(tag, al_sym("cg")) && (xan_proper_list_len(cert) == int64_t{3})) {
      const auto steps = al_nth(int64_t{1}, cert);
      const auto cidx = al_nth(int64_t{2}, cert);
      if (!(al_is_int(cidx) && (cidx >= int64_t{0}) && al_truthy(xan_proper_list_p(steps)))) {
        return nullptr;
      } else if (al_is_null(steps)) {
        return al_and(
          (cidx < xan_proper_list_len(hyps_le)),
          [&]() -> AlVal {
            return xan_lin_is_contra_p(xan_k_hyp_at(al_narrow<std::vector<AlVal>>(hyps_le), cidx));
          }
        );
      } else if (al_is_null(al_tail(steps)) &&
        al_is_pair(al_head(steps)) &&
        al_eq(al_head(al_head(steps)), al_sym("comb")) &&
        (xan_proper_list_len(al_head(steps)) == int64_t{2}) &&
        (cidx == xan_proper_list_len(hyps_le))) {
        const auto weights = al_head(al_tail(al_head(steps)));
        return al_and(
          al_is_pair(weights),
          [&]() -> AlVal {
            return al_and(
              xan_proper_list_p(weights),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto r = xan_k_comb_hyps(
                    weights,
                    al_narrow<std::vector<AlVal>>(hyps_le),
                    cidx,
                    xan_lin_const(int64_t{0})
                  );
                  return al_and(al_head(r), [&]() -> AlVal { return xan_lin_is_contra_p(al_tail(r)); });
                }();
              }
            );
          }
        );
      } else {
        const auto loaded = xan_k_load_bank(hyps_le, int64_t{0}, AlMap{});
        const auto rr = xan_k_replay_cg(
          steps,
          al_tail(loaded),
          al_head(loaded),
          hyps_le,
          hyps_teq,
          terms,
          depth
        );
        return al_and(
          al_head(rr),
          [&]() -> AlVal {
            return al_and(
              (cidx < al_head(al_tail(rr))),
              [&]() -> AlVal {
                return xan_lin_is_contra_p(al_get(al_tail(al_tail(rr)), cidx));
              }
            );
          }
        );
      }
    } else if (al_eq(tag, al_sym("split")) && (xan_proper_list_len(cert) == int64_t{5})) {
      const auto lexpr = al_nth(int64_t{1}, cert);
      const auto k = al_nth(int64_t{2}, cert);
      const auto lcert = al_nth(int64_t{3}, cert);
      const auto rcert = al_nth(int64_t{4}, cert);
      if (!(al_truthy(xan_lin_valid_p(lexpr, terms)) && al_is_int(k))) {
        return nullptr;
      } else {
        const auto left_le = xan_lin_add(lexpr, xan_lin_const((int64_t{0} - k)));
        const auto right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((k + int64_t{1})));
        return al_and(
          xan_k_check_refutation(
            al_cons(left_le, hyps_le),
            hyps_teq,
            hyps_tne,
            terms,
            lcert,
            al_fx_add(depth, int64_t{1})
          ),
          [&]() -> AlVal {
            return xan_k_check_refutation(
              al_cons(right_le, hyps_le),
              hyps_teq,
              hyps_tne,
              terms,
              rcert,
              al_fx_add(depth, int64_t{1})
            );
          }
        );
      }
    } else if (al_eq(tag, al_sym("teq-contra")) && (xan_proper_list_len(cert) == int64_t{4})) {
      const auto t1 = al_nth(int64_t{1}, cert);
      const auto t2 = al_nth(int64_t{2}, cert);
      const auto epf = al_nth(int64_t{3}, cert);
      return al_and(
        al_is_int(t1),
        [&]() -> AlVal {
          return al_and(
            al_is_int(t2),
            [&]() -> AlVal {
              return al_and(
                xan_pair_mem_sym_p(hyps_tne, t1, t2),
                [&]() -> AlVal {
                  return xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_fx_add(depth, int64_t{1}));
                }
              );
            }
          );
        }
      );
    } else if (al_eq(tag, al_sym("ctor-disjoint")) && (xan_proper_list_len(cert) == int64_t{4})) {
      const auto t1 = al_nth(int64_t{1}, cert);
      const auto t2 = al_nth(int64_t{2}, cert);
      const auto epf = al_nth(int64_t{3}, cert);
      return al_and(
        al_is_int(t1),
        [&]() -> AlVal {
          return al_and(
            al_is_int(t2),
            [&]() -> AlVal {
              return al_and(
                xan_terms_disjoint_p(t1, t2, terms),
                [&]() -> AlVal {
                  return xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_fx_add(depth, int64_t{1}));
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

/// Append a directed equality-proof edge to one node's adjacency list in the CC proof graph.
[[nodiscard]] AlVal xan_s_adj_add_one(auto adj, auto a, auto b, auto pf) {
  return al_put(adj, a, al_cons(al_cons(b, pf), al_get(adj, a)));
}

/// Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph.
[[nodiscard]] AlVal xan_s_adj_add(auto adj, auto a, auto b, auto pf) {
  if (a == b) {
    return adj;
  } else {
    return xan_s_adj_add_one(xan_s_adj_add_one(adj, a, b, pf), b, a, al_list(al_sym("sym"), pf));
  }
}

/// Seed the congruence-closure proof graph with all path term-equality hypotheses.
[[nodiscard]] AlVal xan_s_cc_init_hyps(auto hyps_teq, auto adj) {
  if (al_is_null(hyps_teq)) {
    return adj;
  } else {
    const auto p = al_head(hyps_teq);
    return xan_s_cc_init_hyps(
      al_tail(hyps_teq),
      xan_s_adj_add(adj, al_head(p), al_tail(p), al_list(al_sym("hyp")))
    );
  }
}

/// O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil
[[nodiscard]] AlVal xan_s_cc_bfs_step(auto edges, int64_t cur, auto pf, auto qfront, auto qback, int64_t dst, auto adj, XanIntuset visited) {
  if (!al_is_null(edges)) {
    const auto e = al_head(edges);
    const auto nxt = al_head(e);
    const auto epf = al_tail(e);
    if (al_has(visited, nxt)) {
      return xan_s_cc_bfs_step(al_tail(edges), cur, pf, qfront, qback, dst, adj, visited);
    } else {
      const auto npf = al_if(al_eq(al_head(pf), al_sym("refl")), [&]() { return epf; }, [&]() { return al_list(al_sym("trans"), cur, pf, epf); });
      if (nxt == dst) {
        return npf;
      } else {
        return xan_s_cc_bfs_step(
          al_tail(edges),
          cur,
          pf,
          qfront,
          al_cons(al_cons(nxt, npf), qback),
          dst,
          adj,
          al_put(visited, nxt, true)
        );
      }
    }
  } else if (!al_is_null(qfront)) {
    const auto item = al_head(qfront);
    const auto ncur = al_head(item);
    const auto npf = al_tail(item);
    if (ncur == dst) {
      return npf;
    } else {
      return xan_s_cc_bfs_step(
        al_get(adj, ncur),
        ncur,
        npf,
        al_tail(qfront),
        qback,
        dst,
        adj,
        visited
      );
    }
  } else if (!al_is_null(qback)) {
    const auto nf = al_reverse(qback);
    const auto item = al_head(nf);
    const auto ncur = al_head(item);
    const auto npf = al_tail(item);
    if (ncur == dst) {
      return npf;
    } else {
      return xan_s_cc_bfs_step(al_get(adj, ncur), ncur, npf, al_tail(nf), nullptr, dst, adj, visited);
    }
  } else {
    return nullptr;
  }
}

/// Query the CC proof graph for a shortest certified term-equality proof between two term IDs.
[[nodiscard]] AlVal xan_s_cc_find_proof(auto adj, auto src, auto dst) {
  if (src == dst) {
    return al_list(al_sym("refl"), src);
  } else if ((al_len(adj) == int64_t{0}) ||
    al_is_null(al_get(adj, src)) ||
    al_is_null(al_get(adj, dst))) {
    return nullptr;
  } else {
    const XanIntuset v0 = al_put(AlMap{}, src, true);
    return xan_s_cc_bfs_step(
      al_get(adj, src),
      al_narrow<int64_t>(src),
      al_list(al_sym("refl"), src),
      nullptr,
      nullptr,
      al_narrow<int64_t>(dst),
      adj,
      v0
    );
  }
}

/// Add struct-proj edges directly from terms table
[[nodiscard]] AlVal xan_s_cc_add_struct_projs(auto tids, auto terms, auto adj) {
  if (al_is_null(tids)) {
    return adj;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    if (al_eq(al_at_c<0>(td), al_sym("app")) &&
      al_is_pair(al_at_c<1>(td)) &&
      al_eq(al_head(al_at_c<1>(td)), al_sym("sget")) &&
      (xan_proper_list_len(al_at_c<2>(td)) == int64_t{1})) {
      const auto op = al_tail(al_at_c<1>(td));
      const auto sn = al_head(op);
      const auto fi = al_tail(op);
      const auto arg = al_head(al_at_c<2>(td));
      if (al_has(terms, arg)) {
        const auto da = al_get(terms, arg);
        if (al_eq(al_at_c<0>(da), al_sym("app")) &&
          al_is_pair(al_at_c<1>(da)) &&
          al_eq(al_head(al_at_c<1>(da)), al_sym("smake")) &&
          al_eq(al_tail(al_at_c<1>(da)), sn) &&
          (fi < xan_proper_list_len(al_at_c<2>(da)))) {
          return xan_s_cc_add_struct_projs(
            al_tail(tids),
            terms,
            xan_s_adj_add(adj, tid, al_nth(fi, al_at_c<2>(da)), al_list(al_sym("struct-proj"), fi))
          );
        } else {
          return xan_s_cc_add_struct_projs(al_tail(tids), terms, adj);
        }
      } else {
        return xan_s_cc_add_struct_projs(al_tail(tids), terms, adj);
      }
    } else {
      return xan_s_cc_add_struct_projs(al_tail(tids), terms, adj);
    }
  }
}

/// Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds).
[[nodiscard]] AlVal xan_s_cc_group_apps_loop(auto tids, auto terms, auto acc, auto op_order) {
  if (al_is_null(tids)) {
    return al_cons(acc, op_order);
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    if (al_eq(al_at_c<0>(td), al_sym("app"))) {
      const auto key = al_cons(al_at_c<1>(td), al_at_c<3>(td));
      const auto old = al_get(acc, key);
      const auto ord1 = al_if(al_is_null(old), [&]() { return al_cons(key, op_order); }, [&]() { return op_order; });
      return xan_s_cc_group_apps_loop(
        al_tail(tids),
        terms,
        al_put(acc, key, al_cons(tid, old)),
        ord1
      );
    } else {
      return xan_s_cc_group_apps_loop(al_tail(tids), terms, acc, op_order);
    }
  }
}

/// Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair.
[[nodiscard]] AlVal xan_s_cc_multi_buckets(auto ks, auto opmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto b = al_get(opmap, al_head(ks));
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      return xan_s_cc_multi_buckets(al_tail(ks), opmap, al_cons(al_reverse(b), acc));
    } else {
      return xan_s_cc_multi_buckets(al_tail(ks), opmap, acc);
    }
  }
}

/// Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning.
[[nodiscard]] AlVal xan_s_cc_build_buckets(auto tids, auto terms) {
  const auto gr = xan_s_cc_group_apps_loop(tids, terms, AlMap{}, nullptr);
  return xan_s_cc_multi_buckets(al_tail(gr), al_head(gr), nullptr);
}

/// Congruence closure step over app terms
/// Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
[[nodiscard]] AlVal xan_s_cc_args_proofs(auto a1, auto a2, auto adj, auto acc) {
  if (al_is_null(a1) && al_is_null(a2)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(a1) || al_is_null(a2)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto p = xan_s_cc_find_proof(adj, al_head(a1), al_head(a2));
    if (al_is_null(p)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_s_cc_args_proofs(al_tail(a1), al_tail(a2), adj, al_cons(p, acc));
    }
  }
}

/// Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms.
[[nodiscard]] AlVal xan_s_cc_inj_fields(auto c1, auto c2, auto a1, auto a2, auto idx, auto eq_c, auto adj, auto changed) {
  if (al_is_null(a1) || al_is_null(a2)) {
    return al_cons(adj, changed);
  } else {
    const auto u1 = al_head(a1);
    const auto u2 = al_head(a2);
    if (al_is_null(xan_s_cc_find_proof(adj, u1, u2))) {
      return xan_s_cc_inj_fields(
        c1,
        c2,
        al_tail(a1),
        al_tail(a2),
        al_fx_add(idx, int64_t{1}),
        eq_c,
        xan_s_adj_add(adj, u1, u2, al_list(al_sym("ctor-inj"), c1, c2, idx, eq_c)),
        true
      );
    } else {
      return xan_s_cc_inj_fields(
        c1,
        c2,
        al_tail(a1),
        al_tail(a2),
        al_fx_add(idx, int64_t{1}),
        eq_c,
        adj,
        changed
      );
    }
  }
}

/// Check one pair of matching-operator app terms for constructor injectivity or congruence closure.
[[nodiscard]] AlVal xan_s_cc_pair_step(auto id1, auto d1, auto rest, auto terms, auto adj, auto changed) {
  if (al_is_null(rest)) {
    return al_cons(adj, changed);
  } else {
    const auto id2 = al_head(rest);
    const auto d2 = al_get(terms, id2);
    const auto existing = xan_s_cc_find_proof(adj, id1, id2);
    if (!al_is_null(existing)) {
      if (al_is_pair(al_at_c<1>(d1)) && al_eq(al_head(al_at_c<1>(d1)), al_sym("ctor"))) {
        const auto ir = xan_s_cc_inj_fields(
          id1,
          id2,
          al_at_c<2>(d1),
          al_at_c<2>(d2),
          int64_t{0},
          existing,
          adj,
          changed
        );
        return xan_s_cc_pair_step(id1, d1, al_tail(rest), terms, al_head(ir), al_tail(ir));
      } else {
        return xan_s_cc_pair_step(id1, d1, al_tail(rest), terms, adj, changed);
      }
    } else {
      const auto ar = xan_s_cc_args_proofs(al_at_c<2>(d1), al_at_c<2>(d2), adj, nullptr);
      if (al_truthy(al_head(ar))) {
        return xan_s_cc_pair_step(
          id1,
          d1,
          al_tail(rest),
          terms,
          xan_s_adj_add(adj, id1, id2, al_list(al_sym("congr"), al_tail(ar))),
          true
        );
      } else {
        return xan_s_cc_pair_step(id1, d1, al_tail(rest), terms, adj, changed);
      }
    }
  }
}

/// Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`.
[[nodiscard]] AlVal xan_s_cc_round_bucket(auto tids, auto terms, auto adj, auto changed) {
  if (al_is_null(tids) || al_is_null(al_tail(tids))) {
    return al_cons(adj, changed);
  } else {
    const auto id1 = al_head(tids);
    const auto d1 = al_get(terms, id1);
    const auto pr = xan_s_cc_pair_step(id1, d1, al_tail(tids), terms, adj, changed);
    return xan_s_cc_round_bucket(al_tail(tids), terms, al_head(pr), al_tail(pr));
  }
}

/// Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added.
[[nodiscard]] AlVal xan_s_cc_round_buckets(auto buckets, auto terms, auto adj, auto changed) {
  if (al_is_null(buckets)) {
    return al_cons(adj, changed);
  } else {
    const auto br = xan_s_cc_round_bucket(al_head(buckets), terms, adj, changed);
    return xan_s_cc_round_buckets(al_tail(buckets), terms, al_head(br), al_tail(br));
  }
}

/// Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached.
[[nodiscard]] AlVal xan_s_cc_saturate_buckets(auto buckets, auto terms, auto adj, auto rounds) {
  if (al_is_null(buckets) || (rounds <= int64_t{0})) {
    return adj;
  } else {
    const auto r = xan_s_cc_round_buckets(buckets, terms, adj, nullptr);
    if (al_is_null(al_tail(r))) {
      return al_head(r);
    } else {
      return xan_s_cc_saturate_buckets(buckets, terms, al_head(r), al_fx_sub(rounds, int64_t{1}));
    }
  }
}

/// Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate.
[[nodiscard]] AlVal xan_s_cc_check_tne(auto hyps_tne, auto adj) {
  if (al_is_null(hyps_tne)) {
    return nullptr;
  } else {
    const auto p = al_head(hyps_tne);
    const auto pf = xan_s_cc_find_proof(adj, al_head(p), al_tail(p));
    if (!al_is_null(pf)) {
      return al_list(al_sym("teq-contra"), al_head(p), al_tail(p), pf);
    } else {
      return xan_s_cc_check_tne(al_tail(hyps_tne), adj);
    }
  }
}

/// Search for a CC equality proof between one term and any later semantically disjoint term.
[[nodiscard]] AlVal xan_s_cc_check_disjoint_inner(auto id1, auto rest, auto terms, auto adj) {
  if (al_is_null(rest)) {
    return nullptr;
  } else {
    const auto id2 = al_head(rest);
    if (al_truthy(xan_terms_disjoint_p(id1, id2, terms))) {
      const auto pf = xan_s_cc_find_proof(adj, id1, id2);
      if (!al_is_null(pf)) {
        return al_list(al_sym("ctor-disjoint"), id1, id2, pf);
      } else {
        return xan_s_cc_check_disjoint_inner(id1, al_tail(rest), terms, adj);
      }
    } else {
      return xan_s_cc_check_disjoint_inner(id1, al_tail(rest), terms, adj);
    }
  }
}

/// Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph.
[[nodiscard]] AlVal xan_s_cc_check_disjoint_list(auto tids, auto terms, auto adj) {
  if (al_is_null(tids) || al_is_null(al_tail(tids))) {
    return nullptr;
  } else {
    const auto r = xan_s_cc_check_disjoint_inner(al_head(tids), al_tail(tids), terms, adj);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xan_s_cc_check_disjoint_list(al_tail(tids), terms, adj);
    }
  }
}

/// Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint.
[[nodiscard]] AlVal xan_s_cc_check_disjoint([[maybe_unused]] auto tids, auto terms, auto adj) {
  if (al_len(adj) == int64_t{0}) {
    return nullptr;
  } else {
    return xan_s_cc_check_disjoint_list(al_map_keys(adj), terms, adj);
  }
}

/// Collect connected int pairs from CC to bridge into LIA
[[nodiscard]] AlVal xan_s_cc_collect_int_eqs_inner(auto id1, auto rest, auto terms, auto adj, auto acc) {
  if (al_is_null(rest)) {
    return acc;
  } else {
    const auto id2 = al_head(rest);
    if (al_truthy(xan_term_is_int_p(id2, terms))) {
      const auto pf = xan_s_cc_find_proof(adj, id1, id2);
      if (!al_is_null(pf)) {
        return xan_s_cc_collect_int_eqs_inner(
          id1,
          al_tail(rest),
          terms,
          adj,
          al_cons(std::vector<AlVal>{id1, id2, pf}, acc)
        );
      } else {
        return xan_s_cc_collect_int_eqs_inner(id1, al_tail(rest), terms, adj, acc);
      }
    } else {
      return xan_s_cc_collect_int_eqs_inner(id1, al_tail(rest), terms, adj, acc);
    }
  }
}

/// Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver.
[[nodiscard]] AlVal xan_s_cc_collect_int_eqs_list(auto tids, auto terms, auto adj, auto acc) {
  if (al_is_null(tids) || al_is_null(al_tail(tids))) {
    return acc;
  } else {
    const auto id1 = al_head(tids);
    if (al_truthy(xan_term_is_int_p(id1, terms))) {
      return xan_s_cc_collect_int_eqs_list(
        al_tail(tids),
        terms,
        adj,
        xan_s_cc_collect_int_eqs_inner(id1, al_tail(tids), terms, adj, acc)
      );
    } else {
      return xan_s_cc_collect_int_eqs_list(al_tail(tids), terms, adj, acc);
    }
  }
}

/// Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver.
[[nodiscard]] AlVal xan_s_cc_collect_int_eqs([[maybe_unused]] auto tids, auto terms, auto adj, auto acc) {
  if (al_len(adj) == int64_t{0}) {
    return acc;
  } else {
    return xan_s_cc_collect_int_eqs_list(al_map_keys(adj), terms, adj, acc);
  }
}

/// Solver state: (vec mixes bank-n steps-rev active step-limit)
/// The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
/// own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
/// holds the read-only per-refutation term weight table of xan-s-make-mixes.
/// Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
[[nodiscard]] AlVal xan_s_emit_step(auto st, auto step, auto lin) {
  const auto mixes = al_at_c<0>(st);
  const auto bn = al_at_c<1>(st);
  const auto srev = al_at_c<2>(st);
  const auto act = al_at_c<3>(st);
  const auto lim = al_at_c<4>(st);
  return std::vector<AlVal>{
    mixes,
    al_fx_add(bn, int64_t{1}),
    al_cons(step, srev),
    al_cons(al_cons(bn, lin), act),
    lim,
  };
}

/// Load inequalities in bank order, or return the first constant contradiction without building its suffix.
// local
[[nodiscard]] AlVal xan_s_load_hyps(std::vector<AlVal> hyps, int64_t idx, std::vector<int64_t> mixes, std::vector<AlVal> act_rev) {
  if (al_list_empty(hyps)) {
    return al_cons(nullptr, std::vector<AlVal>{mixes, idx, nullptr, al_reverse(act_rev), int64_t{6000}});
  } else {
    const auto h = al_head(hyps);
    if (al_truthy(xan_lin_is_contra_p(h))) {
      return al_cons(idx, nullptr);
    } else {
      return xan_s_load_hyps(
        al_tail(hyps),
        al_fx_add(idx, int64_t{1}),
        mixes,
        al_cons(al_cons(idx, h), act_rev)
      );
    }
  }
}

/// Inject CC int equalities into CG bank
[[nodiscard]] AlVal xan_s_inject_cc_eqs(auto eqs, auto st) {
  if (al_is_null(eqs)) {
    return st;
  } else {
    const auto e = al_head(eqs);
    const auto v1 = al_at_c<0>(e);
    const auto v2 = al_at_c<1>(e);
    const auto pf = al_at_c<2>(e);
    const auto st1 = xan_s_emit_step(
      st,
      al_list(al_sym("teq-le"), v1, v2, pf, int64_t{1}),
      xan_lin_diff(v1, v2)
    );
    const auto st2 = xan_s_emit_step(
      st1,
      al_list(al_sym("teq-le"), v1, v2, pf, int64_t{-1}),
      xan_lin_diff(v2, v1)
    );
    return xan_s_inject_cc_eqs(al_tail(eqs), st2);
  }
}

/// Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
/// Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
[[nodiscard]] AlVal xan_s_find_fdiv_c_pair(auto tids, auto terms, auto va, auto d) {
  if (al_is_null(tids)) {
    return nullptr;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    if (al_eq(al_at_c<0>(td), al_sym("fdiv-c")) && (al_at_c<1>(td) == va) && (al_at_c<2>(td) == d)) {
      return tid;
    } else {
      return xan_s_find_fdiv_c_pair(al_tail(tids), terms, va, d);
    }
  }
}

/// Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms.
[[nodiscard]] AlVal xan_s_inject_static_nl(auto tids, auto all_tids, auto terms, auto st) {
  if (al_is_null(tids)) {
    return st;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    const auto tag = al_at_c<0>(td);
    if (al_eq(tag, al_sym("mul")) && (al_at_c<1>(td) == al_at_c<2>(td))) {
      return xan_s_inject_static_nl(
        al_tail(tids),
        all_tids,
        terms,
        xan_s_emit_step(st, al_list(al_sym("mul-sq"), tid), xan_lin_var_c(tid, int64_t{-1}))
      );
    } else if (al_eq(tag, al_sym("fdiv-c"))) {
      const auto va = al_at_c<1>(td);
      const auto d = al_at_c<2>(td);
      if (d == int64_t{0}) {
        return xan_s_inject_static_nl(al_tail(tids), all_tids, terms, st);
      } else {
        const auto l1 = al_if((d > int64_t{0}), [&]() { return xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va)); }, [&]() { return xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d)); });
        const auto l2 = [&]() -> AlVal {
          if (d > int64_t{0}) {
            return xan_lin_add(
              xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d)),
              xan_lin_const((int64_t{1} - d))
            );
          } else {
            return xan_lin_add(
              xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va)),
              xan_lin_const((d + int64_t{1}))
            );
          }
        }();
        const auto st1 = xan_s_emit_step(st, al_list(al_sym("fdiv-c"), tid, int64_t{1}), l1);
        const auto st2 = xan_s_emit_step(st1, al_list(al_sym("fdiv-c"), tid, int64_t{2}), l2);
        return xan_s_inject_static_nl(al_tail(tids), all_tids, terms, st2);
      }
    } else if (al_eq(tag, al_sym("fmod-c"))) {
      const auto va = al_at_c<1>(td);
      const auto d = al_at_c<2>(td);
      const auto qv = al_if((d == int64_t{0}), [&]() { return nullptr; }, [&]() { return xan_s_find_fdiv_c_pair(all_tids, terms, va, d); });
      if (al_is_null(qv)) {
        return xan_s_inject_static_nl(al_tail(tids), all_tids, terms, st);
      } else {
        const auto l1 = xan_lin_add(xan_lin_diff(tid, va), xan_lin_var_c(qv, d));
        const auto l2 = xan_lin_sub(xan_lin_diff(va, tid), xan_lin_var_c(qv, d));
        const auto l3 = al_if((d > int64_t{0}), [&]() { return xan_lin_var_c(tid, int64_t{-1}); }, [&]() { return xan_lin_var(tid); });
        const auto l4 = al_if((d > int64_t{0}), [&]() { return xan_lin_add(xan_lin_var(tid), xan_lin_const((int64_t{1} - d))); }, [&]() { return xan_lin_add(xan_lin_var_c(tid, int64_t{-1}), xan_lin_const((d + int64_t{1}))); });
        const auto st1 = xan_s_emit_step(st, al_list(al_sym("fmod-c"), tid, qv, int64_t{1}), l1);
        const auto st2 = xan_s_emit_step(st1, al_list(al_sym("fmod-c"), tid, qv, int64_t{2}), l2);
        const auto st3 = xan_s_emit_step(st2, al_list(al_sym("fmod-c"), tid, qv, int64_t{3}), l3);
        const auto st4 = xan_s_emit_step(st3, al_list(al_sym("fmod-c"), tid, qv, int64_t{4}), l4);
        return xan_s_inject_static_nl(al_tail(tids), all_tids, terms, st4);
      }
    } else {
      return xan_s_inject_static_nl(al_tail(tids), all_tids, terms, st);
    }
  }
}

/// GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
/// Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
/// immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
[[nodiscard]] AlVal xan_s_gcd_norm_loop(auto act, auto mixes, auto bn, auto srev, auto out_act, int64_t wm) {
  if (al_is_null(act)) {
    return std::vector<AlVal>{nullptr, mixes, bn, srev, al_reverse(out_act)};
  } else {
    const auto item = al_head(act);
    const auto idx = al_head(item);
    const auto lin = al_tail(item);
    if (idx < wm) {
      return xan_s_gcd_norm_loop(al_tail(act), mixes, bn, srev, al_cons(item, out_act), wm);
    } else if (al_is_null(al_tail(lin))) {
      if (al_head(lin) > int64_t{0}) {
        return std::vector<AlVal>{idx, mixes, bn, srev, out_act};
      } else {
        return xan_s_gcd_norm_loop(al_tail(act), mixes, bn, srev, out_act, wm);
      }
    } else {
      const auto g = xan_s_coeffs_gcd(al_tail(lin), int64_t{0});
      if (g > int64_t{1}) {
        const auto nlin = al_cons(xan_ceil_div(al_head(lin), g), xan_lin_div_coeffs(al_tail(lin), g, nullptr));
        if (!al_is_null(al_tail(nlin))) {
          return xan_s_gcd_norm_loop(
            al_tail(act),
            mixes,
            al_fx_add(bn, int64_t{1}),
            al_cons(al_list(al_sym("div"), idx, g), srev),
            al_cons(al_cons(bn, nlin), out_act),
            wm
          );
        } else if (al_head(nlin) > int64_t{0}) {
          return std::vector<AlVal>{
            bn,
            mixes,
            al_fx_add(bn, int64_t{1}),
            al_cons(al_list(al_sym("div"), idx, g), srev),
            out_act,
          };
        } else {
          return xan_s_gcd_norm_loop(al_tail(act), mixes, bn, srev, out_act, wm);
        }
      } else {
        return xan_s_gcd_norm_loop(al_tail(act), mixes, bn, srev, al_cons(item, out_act), wm);
      }
    }
  }
}

/// The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
/// unit partial gcd; g is the gcd so far (0 to start).
// local
[[nodiscard]] AlVal xan_s_coeffs_gcd(std::vector<AlVal> cs, auto g) {
  if (al_list_empty(cs)) {
    return g;
  } else {
    const auto c = al_tail(al_head(cs));
    if (al_eq(c, int64_t{1}) || al_eq(c, int64_t{-1})) {
      return int64_t{1};
    } else {
      const auto ac = al_if((c < int64_t{0}), [&]() { return (int64_t{0} - c); }, [&]() { return c; });
      const auto ng = [&]() -> AlVal {
        if (g == int64_t{0}) {
          return ac;
        } else if (ac == int64_t{0}) {
          return g;
        } else {
          return xan_gcd_loop(g, ac);
        }
      }();
      if (ng == int64_t{1}) {
        return int64_t{1};
      } else {
        return xan_s_coeffs_gcd(al_tail(cs), ng);
      }
    }
  }
}

/// Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix).
// local
[[nodiscard]] int64_t xan_s_var_mix(int64_t v) {
  const auto x1 = al_fx_mul(al_fx_add(v, int64_t{40503}), int64_t{1024819115206086677LL});
  const auto x2 = (x1 ^ al_shr(x1, int64_t{29}));
  const auto x3 = al_fx_mul(x2, int64_t{945431628472861957LL});
  return (x3 ^ al_shr(x3, int64_t{31}));
}

/// Fill slots v..n-1 of a weight table with xan-s-var-mix.
// local
// !unique: tb: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xan_s_fill_mixes(std::vector<int64_t> tb, int64_t v, int64_t n) {
  if (v >= n) {
    return tb;
  } else {
    return xan_s_fill_mixes(al_put(tb, v, xan_s_var_mix(v)), al_fx_add(v, int64_t{1}), n);
  }
}

/// Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
/// state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
// local
[[nodiscard]] std::vector<int64_t> xan_s_make_mixes(int64_t n) {
  const auto m = ((n > int64_t{0}) ? n : int64_t{1});
  return xan_s_fill_mixes(al_i64_vec_make(m, int64_t{0}), int64_t{0}, m);
}

/// Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
/// table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
/// coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
// local
[[nodiscard]] AlVal xan_s_cs_hash(std::vector<AlVal> cs, std::vector<int64_t> mixes, int64_t h) {
  if (al_list_empty(cs)) {
    return h;
  } else {
    const auto p = al_head(cs);
    const auto v = al_head(p);
    const auto c = al_tail(p);
    if (al_is_int(v) &&
      al_is_int(c) &&
      (v > int64_t{-1099511627776LL}) &&
      (v < int64_t{1099511627776LL}) &&
      (c > int64_t{-1099511627776LL}) &&
      (c < int64_t{1099511627776LL})) {
      return xan_s_cs_hash(
        al_tail(cs),
        mixes,
        al_fx_add(h, al_fx_mul(c, al_if(((v >= int64_t{0}) && (v < al_len(mixes))), [&]() { return al_at(mixes, v); }, [&]() { return xan_s_var_mix(v); })))
      );
    } else {
      return nullptr;
    }
  }
}

/// True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors).
// local
[[nodiscard]] bool xan_s_cs_eq_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  if (al_list_empty(a)) {
    return al_list_empty(b);
  } else if (al_list_empty(b)) {
    return false;
  } else {
    const auto pa = al_head(a);
    const auto pb = al_head(b);
    if ((al_head(pa) == al_head(pb)) && (al_tail(pa) == al_tail(pb))) {
      return xan_s_cs_eq_p(al_tail(a), al_tail(b));
    } else {
      return false;
    }
  }
}

/// True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients).
// local
[[nodiscard]] bool xan_s_cs_neg_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  if (al_list_empty(a)) {
    return al_list_empty(b);
  } else if (al_list_empty(b)) {
    return false;
  } else {
    const auto pa = al_head(a);
    const auto pb = al_head(b);
    if ((al_head(pa) == al_head(pb)) && (al_fx_add(al_tail(pa), al_tail(pb)) == int64_t{0})) {
      return xan_s_cs_neg_p(al_tail(a), al_tail(b));
    } else {
      return false;
    }
  }
}

/// Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
/// hash keeps the low-bit patterns of its coefficients) masked to the table size.
// local
[[nodiscard]] int64_t xan_s_slot(int64_t h, int64_t mask) {
  const auto x = al_fx_mul((h ^ al_shr(h, int64_t{31})), int64_t{945431628472861957LL});
  return ((x ^ al_shr(x, int64_t{29})) & mask);
}

/// Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full.
// local
[[nodiscard]] int64_t xan_s_table_size(int64_t n, int64_t m) {
  if (m >= al_fx_mul(int64_t{2}, n)) {
    return m;
  } else {
    return xan_s_table_size(n, al_fx_mul(m, int64_t{2}));
  }
}

/// One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
/// holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
/// other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
/// 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
/// the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
/// first.
// local
// !unique: tbl: !i64-vec
[[nodiscard]] AlVal xan_s_dedup_tbl_loop(std::vector<AlVal> act, std::vector<int64_t> mixes, int64_t p, std::vector<int64_t> tbl, std::vector<AlVal> rows, int64_t mask, XanAnyumap slow, std::vector<AlVal> key_order, int64_t mode, int64_t s, int64_t s2) {
  if (al_list_empty(act)) {
    return al_cons(nullptr, xan_s_dedup_collect(key_order, tbl, rows, slow, {}));
  } else if (mode == int64_t{0}) {
    const auto item = al_head(act);
    const auto lin = al_tail(item);
    const auto cs = al_tail(lin);
    const auto hh = xan_s_cs_hash(cs, mixes, int64_t{0});
    if (al_is_null(hh)) {
      const auto opp = al_get(slow, xan_lin_neg_coeffs(cs, nullptr));
      if ((!al_is_null(opp)) && ((al_head(lin) + al_head(al_tail(opp))) > int64_t{0})) {
        return al_cons(al_cons(item, opp), nullptr);
      } else {
        const auto prev = al_get(slow, cs);
        if (al_is_null(prev)) {
          return xan_s_dedup_tbl_loop(
            al_tail(act),
            mixes,
            al_fx_add(p, int64_t{1}),
            tbl,
            rows,
            mask,
            al_put(slow, cs, item),
            al_cons(cs, key_order),
            int64_t{0},
            int64_t{0},
            int64_t{0}
          );
        } else if (al_head(lin) > al_head(al_tail(prev))) {
          return xan_s_dedup_tbl_loop(
            al_tail(act),
            mixes,
            al_fx_add(p, int64_t{1}),
            tbl,
            rows,
            mask,
            al_put(slow, cs, item),
            key_order,
            int64_t{0},
            int64_t{0},
            int64_t{0}
          );
        } else {
          return xan_s_dedup_tbl_loop(
            al_tail(act),
            mixes,
            al_fx_add(p, int64_t{1}),
            tbl,
            rows,
            mask,
            slow,
            key_order,
            int64_t{0},
            int64_t{0},
            int64_t{0}
          );
        }
      }
    } else {
      return xan_s_dedup_tbl_loop(
        act,
        mixes,
        p,
        tbl,
        rows,
        mask,
        slow,
        key_order,
        int64_t{1},
        xan_s_slot(al_fx_sub(int64_t{0}, hh), mask),
        xan_s_slot(hh, mask)
      );
    }
  } else if (mode == int64_t{1}) {
    const auto v = al_at(tbl, s);
    if (v == int64_t{0}) {
      return xan_s_dedup_tbl_loop(
        act,
        mixes,
        p,
        tbl,
        rows,
        mask,
        slow,
        key_order,
        int64_t{2},
        s2,
        s2
      );
    } else {
      const auto r = al_at(rows, al_fx_sub(v, int64_t{1}));
      const auto item = al_head(act);
      if (!(xan_s_cs_neg_p(al_tail(al_tail(r)), al_tail(al_tail(item))))) {
        return xan_s_dedup_tbl_loop(
          act,
          mixes,
          p,
          tbl,
          rows,
          mask,
          slow,
          key_order,
          int64_t{1},
          (al_fx_add(s, int64_t{1}) & mask),
          s2
        );
      } else if ((al_head(al_tail(item)) + al_head(al_tail(r))) > int64_t{0}) {
        return al_cons(al_cons(item, r), nullptr);
      } else {
        return xan_s_dedup_tbl_loop(
          act,
          mixes,
          p,
          tbl,
          rows,
          mask,
          slow,
          key_order,
          int64_t{2},
          s2,
          s2
        );
      }
    }
  } else {
    const auto v = al_at(tbl, s);
    if (v == int64_t{0}) {
      return xan_s_dedup_tbl_loop(
        al_tail(act),
        mixes,
        al_fx_add(p, int64_t{1}),
        al_put(tbl, s, al_fx_add(p, int64_t{1})),
        rows,
        mask,
        slow,
        al_cons(s, key_order),
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
    } else {
      const auto r = al_at(rows, al_fx_sub(v, int64_t{1}));
      const auto item = al_head(act);
      if (!(xan_s_cs_eq_p(al_tail(al_tail(r)), al_tail(al_tail(item))))) {
        return xan_s_dedup_tbl_loop(
          act,
          mixes,
          p,
          tbl,
          rows,
          mask,
          slow,
          key_order,
          int64_t{2},
          (al_fx_add(s, int64_t{1}) & mask),
          s2
        );
      } else if (al_head(al_tail(item)) > al_head(al_tail(r))) {
        return xan_s_dedup_tbl_loop(
          al_tail(act),
          mixes,
          al_fx_add(p, int64_t{1}),
          al_put(tbl, s, al_fx_add(p, int64_t{1})),
          rows,
          mask,
          slow,
          key_order,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return xan_s_dedup_tbl_loop(
          al_tail(act),
          mixes,
          al_fx_add(p, int64_t{1}),
          tbl,
          rows,
          mask,
          slow,
          key_order,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      }
    }
  }
}

/// Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order.
// local
// !unique: tbl: !i64-vec
[[nodiscard]] std::vector<AlVal> xan_s_dedup_collect(std::vector<AlVal> keys, std::vector<int64_t> tbl, std::vector<AlVal> rows, XanAnyumap slow, std::vector<AlVal> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto row = al_if(al_is_int(k), [&]() { return al_at(rows, al_fx_sub(al_at(tbl, k), int64_t{1})); }, [&]() { return al_get(slow, k); });
    return xan_s_dedup_collect(al_tail(keys), tbl, rows, slow, al_cons(row, acc));
  }
}

/// Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
/// first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
/// first row whose opposite vector's current best makes the constant sum positive.
[[nodiscard]] AlVal xan_s_dedup_active(std::vector<AlVal> act, std::vector<int64_t> mixes) {
  const auto n = xan_proper_list_len(act);
  if (n == int64_t{0}) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto m = xan_s_table_size(n, int64_t{8});
    return xan_s_dedup_tbl_loop(
      act,
      mixes,
      int64_t{0},
      al_i64_vec_make(m, int64_t{0}),
      al_vec_from_list(act),
      al_fx_sub(m, int64_t{1}),
      AlMap{},
      {},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  }
}

/// Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized.
[[nodiscard]] AlVal xan_s_norm_and_dedup(auto st, int64_t wm) {
  const auto nr = xan_s_gcd_norm_loop(
    al_at_c<3>(st),
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    nullptr,
    wm
  );
  if (!al_is_null(al_at_c<0>(nr))) {
    return al_cons(al_at_c<0>(nr), std::vector<AlVal>{
      al_at_c<1>(nr),
      al_at_c<2>(nr),
      al_at_c<3>(nr),
      nullptr,
      al_at_c<4>(st),
    });
  } else {
    const auto dr = xan_s_dedup_active(al_at_c<4>(nr), al_at_c<0>(st));
    if (!al_is_null(al_head(dr))) {
      const auto pair = al_head(dr);
      const auto it1 = al_head(pair);
      const auto it2 = al_tail(pair);
      const auto bn = al_at_c<2>(nr);
      const auto step = al_list(
        al_sym("comb"),
        al_list(al_cons(al_head(it1), int64_t{1}), al_cons(al_head(it2), int64_t{1}))
      );
      return al_cons(bn, std::vector<AlVal>{
        al_at_c<1>(nr),
        al_fx_add(bn, int64_t{1}),
        al_cons(step, al_at_c<3>(nr)),
        nullptr,
        al_at_c<4>(st),
      });
    } else {
      return al_cons(nullptr, std::vector<AlVal>{
        al_at_c<1>(nr),
        al_at_c<2>(nr),
        al_at_c<3>(nr),
        al_tail(dr),
        al_at_c<4>(st),
      });
    }
  }
}

/// Collect tightest unit single-var bounds from active:
/// lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
/// hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
[[nodiscard]] AlVal xan_s_collect_bounds(std::vector<AlVal> act, XanIntanyumap lom, XanIntanyumap him) {
  if (al_list_empty(act)) {
    return al_cons(lom, him);
  } else {
    const auto item = al_head(act);
    const auto idx = al_head(item);
    const auto lin = al_tail(item);
    const auto cs = al_tail(lin);
    if (al_is_pair(cs) && al_is_null(al_tail(cs))) {
      const auto v = al_head(al_head(cs));
      const auto s = al_tail(al_head(cs));
      const auto k = al_head(lin);
      if (s == int64_t{-1}) {
        const auto old = al_get(lom, v);
        if (al_is_null(old) || (k > al_head(old))) {
          return xan_s_collect_bounds(al_tail(act), al_put(lom, v, al_cons(k, idx)), him);
        } else {
          return xan_s_collect_bounds(al_tail(act), lom, him);
        }
      } else if (s == int64_t{1}) {
        const auto old = al_get(him, v);
        if (al_is_null(old) || (k > al_head(old))) {
          return xan_s_collect_bounds(al_tail(act), lom, al_put(him, v, al_cons(k, idx)));
        } else {
          return xan_s_collect_bounds(al_tail(act), lom, him);
        }
      } else {
        return xan_s_collect_bounds(al_tail(act), lom, him);
      }
    } else {
      return xan_s_collect_bounds(al_tail(act), lom, him);
    }
  }
}

/// Emit McCormick + mul-const + fdiv-var steps using discovered bounds
/// Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
[[nodiscard]] AlVal xan_s_emit_one_mccormick(auto mv, auto va, auto vb, auto b1, auto s1, auto b2, auto s2, auto st, auto done) {
  if (al_is_null(b1) || al_is_null(b2)) {
    return al_cons(st, done);
  } else {
    const auto i1 = al_tail(b1);
    const auto k1 = al_head(b1);
    const auto i2 = al_tail(b2);
    const auto k2 = al_head(b2);
    const auto dk = al_cat("mc:", al_str(mv), ":", al_str(i1), ":", al_str(i2));
    if (al_has(done, dk)) {
      return al_cons(st, done);
    } else {
      const auto l0 = xan_lin_const((int64_t{0} - (k1 * k2)));
      const auto l1 = xan_lin_add(l0, xan_lin_var_c(mv, (int64_t{0} - (s1 * s2))));
      const auto l2 = xan_lin_add(l1, xan_lin_var_c(va, (int64_t{0} - (s1 * k2))));
      const auto l3 = xan_lin_add(l2, xan_lin_var_c(vb, (int64_t{0} - (s2 * k1))));
      const auto st1 = xan_s_emit_step(st, al_list(al_sym("mccormick"), mv, i1, i2), l3);
      return al_cons(st1, al_put(done, dk, true));
    }
  }
}

/// Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term.
[[nodiscard]] AlVal xan_s_find_fmod_and_mul(auto tids, auto terms, auto va, auto vd, auto qv) {
  return xan_s_find_fmod_and_mul_loop(tids, terms, va, vd, qv, nullptr, nullptr);
}

/// Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term.
[[nodiscard]] AlVal xan_s_find_fmod_and_mul_loop(auto tids, auto terms, auto va, auto vd, auto qv, auto rv, auto pv) {
  if (al_is_null(tids)) {
    return al_cons(rv, pv);
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    const auto tag = al_at_c<0>(td);
    const auto nrv = [&]() -> AlVal {
      if (al_is_null(rv) &&
        al_eq(tag, al_sym("fmod")) &&
        (al_at_c<1>(td) == va) &&
        (al_at_c<2>(td) == vd)) {
        return tid;
      } else {
        return rv;
      }
    }();
    const auto npv = [&]() -> AlVal {
      if (al_is_null(pv) &&
        al_eq(tag, al_sym("mul")) &&
        (al_at_c<1>(td) == qv) &&
        (al_at_c<2>(td) == vd)) {
        return tid;
      } else {
        return pv;
      }
    }();
    return xan_s_find_fmod_and_mul_loop(al_tail(tids), terms, va, vd, qv, nrv, npv);
  }
}

/// Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds.
[[nodiscard]] AlVal xan_s_enrich_nl(auto tids, auto all_tids, auto terms, auto lom, auto him, auto st, auto done) {
  if (al_is_null(tids)) {
    return al_cons(st, done);
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    const auto tag = al_at_c<0>(td);
    if (al_eq(tag, al_sym("mul"))) {
      const auto va = al_at_c<1>(td);
      const auto vb = al_at_c<2>(td);
      const auto loa = al_get(lom, va);
      const auto hia = al_get(him, va);
      const auto lob = al_get(lom, vb);
      const auto hib = al_get(him, vb);
      const auto r0 = [&]() -> AlVal {
        if ((!al_is_null(loa)) &&
          (!al_is_null(hia)) &&
          ((al_head(loa) + al_head(hia)) == int64_t{0}) &&
          (!(al_has(done, al_cat("mc0:", al_str(tid)))))) {
          const auto c = al_head(loa);
          const auto eq_lin = xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(vb, c));
          const auto s1 = xan_s_emit_step(
            st,
            al_list(al_sym("mul-const"), tid, int64_t{0}, al_tail(hia), al_tail(loa), int64_t{1}),
            eq_lin
          );
          const auto s2 = xan_s_emit_step(
            s1,
            al_list(al_sym("mul-const"), tid, int64_t{0}, al_tail(hia), al_tail(loa), int64_t{-1}),
            xan_lin_neg(eq_lin)
          );
          return al_cons(s2, al_put(done, al_cat("mc0:", al_str(tid)), true));
        } else {
          return al_cons(st, done);
        }
      }();
      const auto r1 = [&]() -> AlVal {
        if ((!al_is_null(lob)) &&
          (!al_is_null(hib)) &&
          ((al_head(lob) + al_head(hib)) == int64_t{0}) &&
          (!(al_has(al_tail(r0), al_cat("mc1:", al_str(tid)))))) {
          const auto c = al_head(lob);
          const auto eq_lin = xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(va, c));
          const auto s1 = xan_s_emit_step(
            al_head(r0),
            al_list(al_sym("mul-const"), tid, int64_t{1}, al_tail(hib), al_tail(lob), int64_t{1}),
            eq_lin
          );
          const auto s2 = xan_s_emit_step(
            s1,
            al_list(al_sym("mul-const"), tid, int64_t{1}, al_tail(hib), al_tail(lob), int64_t{-1}),
            xan_lin_neg(eq_lin)
          );
          return al_cons(s2, al_put(al_tail(r0), al_cat("mc1:", al_str(tid)), true));
        } else {
          return r0;
        }
      }();
      const auto r2 = xan_s_emit_one_mccormick(
        tid,
        va,
        vb,
        loa,
        int64_t{-1},
        lob,
        int64_t{-1},
        al_head(r1),
        al_tail(r1)
      );
      const auto r3 = xan_s_emit_one_mccormick(
        tid,
        va,
        vb,
        hia,
        int64_t{1},
        hib,
        int64_t{1},
        al_head(r2),
        al_tail(r2)
      );
      const auto r4 = xan_s_emit_one_mccormick(
        tid,
        va,
        vb,
        loa,
        int64_t{-1},
        hib,
        int64_t{1},
        al_head(r3),
        al_tail(r3)
      );
      const auto r5 = xan_s_emit_one_mccormick(
        tid,
        va,
        vb,
        hia,
        int64_t{1},
        lob,
        int64_t{-1},
        al_head(r4),
        al_tail(r4)
      );
      return xan_s_enrich_nl(al_tail(tids), all_tids, terms, lom, him, al_head(r5), al_tail(r5));
    } else if (al_eq(tag, al_sym("fdiv"))) {
      const auto va = al_at_c<1>(td);
      const auto vd = al_at_c<2>(td);
      const auto lod = al_get(lom, vd);
      const auto hid = al_get(him, vd);
      const auto is_pos = ((!al_is_null(lod)) && (al_head(lod) >= int64_t{1}));
      const auto is_neg = ((!al_is_null(hid)) && (al_head(hid) >= int64_t{1}));
      const auto dk = al_cat("fdv:", al_str(tid));
      if ((al_truthy(is_pos) || al_truthy(is_neg)) && (!(al_has(done, dk)))) {
        const auto rp = xan_s_find_fmod_and_mul(all_tids, terms, va, vd, tid);
        const auto rv = al_head(rp);
        const auto pv = al_tail(rp);
        if (al_is_null(rv) || al_is_null(pv)) {
          return xan_s_enrich_nl(al_tail(tids), all_tids, terms, lom, him, st, done);
        } else {
          const auto isign = al_if(al_truthy(is_pos), [&]() { return al_tail(lod); }, [&]() { return al_tail(hid); });
          const auto l1 = xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va));
          const auto l2 = xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)));
          const auto l3 = al_if(al_truthy(is_pos), [&]() { return xan_lin_var_c(rv, int64_t{-1}); }, [&]() { return xan_lin_var(rv); });
          const auto l4 = al_if(al_truthy(is_pos), [&]() { return xan_lin_lt(rv, vd); }, [&]() { return xan_lin_lt(vd, rv); });
          const auto s1 = xan_s_emit_step(st, al_list(al_sym("fdiv-var"), tid, rv, pv, isign, int64_t{1}), l1);
          const auto s2 = xan_s_emit_step(s1, al_list(al_sym("fdiv-var"), tid, rv, pv, isign, int64_t{2}), l2);
          const auto s3 = xan_s_emit_step(s2, al_list(al_sym("fdiv-var"), tid, rv, pv, isign, int64_t{3}), l3);
          const auto s4 = xan_s_emit_step(s3, al_list(al_sym("fdiv-var"), tid, rv, pv, isign, int64_t{4}), l4);
          return xan_s_enrich_nl(al_tail(tids), all_tids, terms, lom, him, s4, al_put(done, dk, true));
        }
      } else {
        return xan_s_enrich_nl(al_tail(tids), all_tids, terms, lom, him, st, done);
      }
    } else {
      return xan_s_enrich_nl(al_tail(tids), all_tids, terms, lom, him, st, done);
    }
  }
}

/// One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
/// whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
/// under its vector, replacing an earlier row with the same vector.
// local
// !unique: tbl: !i64-vec
[[nodiscard]] std::vector<AlVal> xan_s_eq_tbl_loop(std::vector<AlVal> act, std::vector<int64_t> mixes, int64_t p, std::vector<int64_t> tbl, std::vector<AlVal> rows, int64_t mask, XanAnyumap slow, std::vector<AlVal> eqs, int64_t mode, int64_t s, int64_t s2) {
  if (al_list_empty(act)) {
    return eqs;
  } else if (mode == int64_t{0}) {
    const auto it = al_head(act);
    const auto lin = al_tail(it);
    const auto cs = al_tail(lin);
    const auto hh = xan_s_cs_hash(cs, mixes, int64_t{0});
    if (al_is_null(hh)) {
      const auto hit = al_get(slow, xan_lin_neg_coeffs(cs, nullptr));
      if ((!al_is_null(hit)) && ((al_head(lin) + al_head(al_tail(hit))) == int64_t{0})) {
        return xan_s_eq_tbl_loop(
          al_tail(act),
          mixes,
          al_fx_add(p, int64_t{1}),
          tbl,
          rows,
          mask,
          slow,
          al_cons(al_cons(it, hit), eqs),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return xan_s_eq_tbl_loop(
          al_tail(act),
          mixes,
          al_fx_add(p, int64_t{1}),
          tbl,
          rows,
          mask,
          al_put(slow, cs, it),
          eqs,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      }
    } else {
      return xan_s_eq_tbl_loop(
        act,
        mixes,
        p,
        tbl,
        rows,
        mask,
        slow,
        eqs,
        int64_t{1},
        xan_s_slot(al_fx_sub(int64_t{0}, hh), mask),
        xan_s_slot(hh, mask)
      );
    }
  } else if (mode == int64_t{1}) {
    const auto v = al_at(tbl, s);
    if (v == int64_t{0}) {
      return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, int64_t{2}, s2, s2);
    } else {
      const auto r = al_at(rows, al_fx_sub(v, int64_t{1}));
      const auto it = al_head(act);
      if (!(xan_s_cs_neg_p(al_tail(al_tail(r)), al_tail(al_tail(it))))) {
        return xan_s_eq_tbl_loop(
          act,
          mixes,
          p,
          tbl,
          rows,
          mask,
          slow,
          eqs,
          int64_t{1},
          (al_fx_add(s, int64_t{1}) & mask),
          s2
        );
      } else if ((al_head(al_tail(it)) + al_head(al_tail(r))) == int64_t{0}) {
        return xan_s_eq_tbl_loop(
          al_tail(act),
          mixes,
          al_fx_add(p, int64_t{1}),
          tbl,
          rows,
          mask,
          slow,
          al_cons(al_cons(it, r), eqs),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, int64_t{2}, s2, s2);
      }
    }
  } else {
    const auto v = al_at(tbl, s);
    if ((v == int64_t{0}) ||
      xan_s_cs_eq_p(
        al_tail(al_tail(al_at(rows, al_fx_sub(v, int64_t{1})))),
        al_tail(al_tail(al_head(act)))
      )) {
      return xan_s_eq_tbl_loop(
        al_tail(act),
        mixes,
        al_fx_add(p, int64_t{1}),
        al_put(tbl, s, al_fx_add(p, int64_t{1})),
        rows,
        mask,
        slow,
        eqs,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
    } else {
      return xan_s_eq_tbl_loop(
        act,
        mixes,
        p,
        tbl,
        rows,
        mask,
        slow,
        eqs,
        int64_t{2},
        (al_fx_add(s, int64_t{1}) & mask),
        s2
      );
    }
  }
}

/// Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
/// so the constant need not be part of the key, but must be compared exactly before returning a pair.
// local
[[nodiscard]] std::vector<AlVal> xan_s_find_eq_pairs(std::vector<AlVal> act, std::vector<int64_t> mixes) {
  const auto n = xan_proper_list_len(act);
  if (n == int64_t{0}) {
    return {};
  } else {
    const auto m = xan_s_table_size(n, int64_t{8});
    return xan_s_eq_tbl_loop(
      act,
      mixes,
      int64_t{0},
      al_i64_vec_make(m, int64_t{0}),
      al_vec_from_list(act),
      al_fx_sub(m, int64_t{1}),
      AlMap{},
      {},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  }
}

/// Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut.
[[nodiscard]] AlVal xan_s_build_poly_defs(auto eq_pairs, auto mul_tids, auto terms, auto pmap, auto dsteps_rev, auto rounds) {
  if (rounds <= int64_t{0}) {
    return al_cons(pmap, al_reverse(dsteps_rev));
  } else {
    const auto r1 = xan_s_poly_def_pass_eqs(eq_pairs, pmap, dsteps_rev, nullptr);
    const auto r2 = xan_s_poly_def_pass_muls(
      mul_tids,
      terms,
      al_at_c<0>(r1),
      al_at_c<1>(r1),
      al_at_c<2>(r1)
    );
    if (al_is_null(al_at_c<2>(r2))) {
      return al_cons(al_at_c<0>(r2), al_reverse(al_at_c<1>(r2)));
    } else {
      return xan_s_build_poly_defs(
        eq_pairs,
        mul_tids,
        terms,
        al_at_c<0>(r2),
        al_at_c<1>(r2),
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

/// Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def.
[[nodiscard]] AlVal xan_s_find_undef_unit_var(auto cs, auto pmap) {
  return xan_s_find_undef_unit_loop(cs, pmap, nullptr);
}

/// Pick the largest-ID undefined unit-coefficient variable in a linear equality.
[[nodiscard]] AlVal xan_s_find_undef_unit_loop(auto cs, auto pmap, auto best) {
  if (al_is_null(cs)) {
    return best;
  } else {
    const auto p = al_head(cs);
    const auto v = al_head(p);
    const auto c = al_tail(p);
    if (((c == int64_t{1}) || (c == int64_t{-1})) && (!(al_has(pmap, v)))) {
      if (al_is_null(best) || (v > al_head(best))) {
        return xan_s_find_undef_unit_loop(al_tail(cs), pmap, p);
      } else {
        return xan_s_find_undef_unit_loop(al_tail(cs), pmap, best);
      }
    } else {
      return xan_s_find_undef_unit_loop(al_tail(cs), pmap, best);
    }
  }
}

/// Run one pass recording 'lin-def polynomial definitions from discovered linear equalities.
[[nodiscard]] AlVal xan_s_poly_def_pass_eqs(auto eqs, auto pmap, auto dsteps_rev, auto changed) {
  if (al_is_null(eqs)) {
    return std::vector<AlVal>{pmap, dsteps_rev, changed};
  } else {
    const auto ep = al_head(eqs);
    const auto it1 = al_head(ep);
    const auto it2 = al_tail(ep);
    const auto l1 = al_tail(it1);
    const auto uv = xan_s_find_undef_unit_var(al_tail(l1), pmap);
    if (al_is_null(uv)) {
      return xan_s_poly_def_pass_eqs(al_tail(eqs), pmap, dsteps_rev, changed);
    } else {
      const auto v = al_head(uv);
      const auto c = al_tail(uv);
      const auto pos_it = al_if((c == int64_t{1}), [&]() { return it1; }, [&]() { return it2; });
      const auto neg_it = al_if((c == int64_t{1}), [&]() { return it2; }, [&]() { return it1; });
      const auto pl = al_tail(pos_it);
      const auto pv = xan_k_poly_of_lin_rhs(v, al_head(pl), al_tail(pl), pmap);
      return xan_s_poly_def_pass_eqs(
        al_tail(eqs),
        al_put(pmap, v, pv),
        al_cons(al_list(al_sym("lin-def"), v, al_head(pos_it), al_head(neg_it)), dsteps_rev),
        true
      );
    }
  }
}

/// Run one pass recording 'mul-def polynomial definitions for 'mul terms.
[[nodiscard]] AlVal xan_s_poly_def_pass_muls(auto tids, auto terms, auto pmap, auto dsteps_rev, auto changed) {
  if (al_is_null(tids)) {
    return std::vector<AlVal>{pmap, dsteps_rev, changed};
  } else {
    const auto v = al_head(tids);
    const auto td = al_get(terms, v);
    if (al_eq(al_at_c<0>(td), al_sym("mul")) && (!(al_has(pmap, v)))) {
      const auto va = al_at_c<1>(td);
      const auto vb = al_at_c<2>(td);
      const auto pa = al_map_get_or(pmap, va, xan_poly_var(va));
      const auto pb = al_map_get_or(pmap, vb, xan_poly_var(vb));
      const auto pv = xan_poly_mul(pa, pb);
      return xan_s_poly_def_pass_muls(
        al_tail(tids),
        terms,
        al_put(pmap, v, pv),
        al_cons(al_list(al_sym("mul-def"), v), dsteps_rev),
        true
      );
    } else {
      return xan_s_poly_def_pass_muls(al_tail(tids), terms, pmap, dsteps_rev, changed);
    }
  }
}

/// Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal.
[[nodiscard]] AlVal xan_s_try_poly_contra(auto act, auto all_tids, auto terms, auto st) {
  const auto eqs = xan_s_find_eq_pairs(al_narrow<std::vector<AlVal>>(act), al_at_c<0>(st));
  const auto pr = xan_s_build_poly_defs(eqs, all_tids, terms, AlMap{}, nullptr, int64_t{12});
  const auto pmap = al_head(pr);
  const auto dsteps = al_tail(pr);
  return xan_s_scan_poly_strict(act, pmap, dsteps, st);
}

/// Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq.
[[nodiscard]] AlVal xan_s_scan_poly_strict(auto act, auto pmap, auto dsteps, auto st) {
  if (al_is_null(act)) {
    return nullptr;
  } else {
    const auto it = al_head(act);
    const auto idx = al_head(it);
    const auto lin = al_tail(it);
    const auto cs = al_tail(lin);
    if ((al_head(lin) > int64_t{0}) &&
      al_is_pair(cs) &&
      al_is_pair(al_tail(cs)) &&
      al_is_null(al_tail(al_tail(cs)))) {
      const auto p1 = al_head(cs);
      const auto p2 = al_head(al_tail(cs));
      const auto v1 = al_head(p1);
      const auto c1 = al_tail(p1);
      const auto v2 = al_head(p2);
      const auto c2 = al_tail(p2);
      if (((c1 + c2) == int64_t{0}) && ((c1 == int64_t{1}) || (c1 == int64_t{-1}))) {
        const auto pv1 = al_map_get_or(pmap, v1, xan_poly_var(v1));
        const auto pv2 = al_map_get_or(pmap, v2, xan_poly_var(v2));
        if (al_equal(pv1, pv2)) {
          const auto side = ((c1 == int64_t{1}) ? int64_t{-1} : int64_t{1});
          const auto peq_lin = al_if((c1 == int64_t{1}), [&]() { return xan_lin_diff(v2, v1); }, [&]() { return xan_lin_diff(v1, v2); });
          const auto st1 = xan_s_emit_step(st, al_list(al_sym("poly-eq"), v1, v2, dsteps, side), peq_lin);
          const auto peq_idx = al_fx_sub(al_at_c<1>(st1), int64_t{1});
          const auto c_lin = xan_lin_add(lin, peq_lin);
          const auto st2 = xan_s_emit_step(
            st1,
            al_list(al_sym("comb"), al_list(al_cons(idx, int64_t{1}), al_cons(peq_idx, int64_t{1}))),
            c_lin
          );
          const auto c_idx = al_fx_sub(al_at_c<1>(st2), int64_t{1});
          return al_list(al_sym("cg"), al_reverse(al_at_c<2>(st2)), c_idx);
        } else {
          return xan_s_scan_poly_strict(al_tail(act), pmap, dsteps, st);
        }
      } else {
        return xan_s_scan_poly_strict(al_tail(act), pmap, dsteps, st);
      }
    } else {
      return xan_s_scan_poly_strict(al_tail(act), pmap, dsteps, st);
    }
  }
}

/// Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure
[[nodiscard]] AlVal xan_s_collect_nl_vars(auto tids, auto terms, auto m) {
  if (al_is_null(tids)) {
    return m;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    const auto tag = al_at_c<0>(td);
    if (al_eq(tag, al_sym("mul")) || al_eq(tag, al_sym("fdiv")) || al_eq(tag, al_sym("fmod"))) {
      return xan_s_collect_nl_vars(
        al_tail(tids),
        terms,
        al_put(al_put(al_put(m, tid, true), al_at_c<1>(td), true), al_at_c<2>(td), true)
      );
    } else {
      return xan_s_collect_nl_vars(al_tail(tids), terms, m);
    }
  }
}

/// Unit-coefficient equality substitution pass (prefers largest non-NL unit var)
[[nodiscard]] AlVal xan_s_find_unit_eq(auto eqs, auto nl_vars) {
  if (al_is_null(eqs)) {
    return nullptr;
  } else {
    const auto ep = al_head(eqs);
    const auto it1 = al_head(ep);
    const auto it2 = al_tail(ep);
    const auto l1 = al_tail(it1);
    const auto uv = xan_s_pick_unit_var(al_tail(l1), nl_vars, nullptr);
    if (!al_is_null(uv)) {
      return std::vector<AlVal>{al_head(uv), al_tail(uv), it1, it2};
    } else {
      return xan_s_find_unit_eq(al_tail(eqs), nl_vars);
    }
  }
}

/// Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination.
[[nodiscard]] AlVal xan_s_pick_unit_var(auto cs, auto nl_vars, auto best) {
  if (al_is_null(cs)) {
    return best;
  } else {
    const auto p = al_head(cs);
    if (((al_tail(p) == int64_t{1}) || (al_tail(p) == int64_t{-1})) &&
      (!(al_has(nl_vars, al_head(p))))) {
      if (al_is_null(best) || (al_head(p) > al_head(best))) {
        return xan_s_pick_unit_var(al_tail(cs), nl_vars, p);
      } else {
        return xan_s_pick_unit_var(al_tail(cs), nl_vars, best);
      }
    } else {
      return xan_s_pick_unit_var(al_tail(cs), nl_vars, best);
    }
  }
}

/// Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps.
[[nodiscard]] AlVal xan_s_subst_var_loop(auto act, auto v, auto pos_idx, auto pos_lin, auto neg_idx, auto neg_lin, auto mixes, auto bn, auto srev, auto out_act) {
  if (al_is_null(act)) {
    return std::vector<AlVal>{nullptr, mixes, bn, srev, al_reverse(out_act)};
  } else {
    const auto it = al_head(act);
    const auto idx = al_head(it);
    const auto lin = al_tail(it);
    if ((idx == pos_idx) || (idx == neg_idx)) {
      return xan_s_subst_var_loop(
        al_tail(act),
        v,
        pos_idx,
        pos_lin,
        neg_idx,
        neg_lin,
        mixes,
        bn,
        srev,
        out_act
      );
    } else {
      const auto c = xan_lin_coeff(al_tail(lin), v);
      if (c == int64_t{0}) {
        return xan_s_subst_var_loop(
          al_tail(act),
          v,
          pos_idx,
          pos_lin,
          neg_idx,
          neg_lin,
          mixes,
          bn,
          srev,
          al_cons(it, out_act)
        );
      } else {
        const auto use_idx = al_if((c > int64_t{0}), [&]() { return neg_idx; }, [&]() { return pos_idx; });
        const auto use_lin = al_if((c > int64_t{0}), [&]() { return neg_lin; }, [&]() { return pos_lin; });
        const auto w = xan_abs(c);
        const auto nlin = xan_s_lin_comb2(lin, int64_t{1}, use_lin, w);
        const auto step = al_list(al_sym("comb"), al_list(al_cons(idx, int64_t{1}), al_cons(use_idx, w)));
        if (al_truthy(xan_lin_is_contra_p(nlin))) {
          return std::vector<AlVal>{bn, mixes, al_fx_add(bn, int64_t{1}), al_cons(step, srev), out_act};
        } else if (al_truthy(xan_lin_is_taut_p(nlin))) {
          return xan_s_subst_var_loop(
            al_tail(act),
            v,
            pos_idx,
            pos_lin,
            neg_idx,
            neg_lin,
            mixes,
            bn,
            srev,
            out_act
          );
        } else {
          return xan_s_subst_var_loop(
            al_tail(act),
            v,
            pos_idx,
            pos_lin,
            neg_idx,
            neg_lin,
            mixes,
            al_fx_add(bn, int64_t{1}),
            al_cons(step, srev),
            al_cons(al_cons(bn, nlin), out_act)
          );
        }
      }
    }
  }
}

/// Returns (vec contra-idx-or-nil st eq-trace)
[[nodiscard]] AlVal xan_s_elim_unit_eqs(auto st, auto nl_vars, auto eq_trace, auto max_iters) {
  if (max_iters <= int64_t{0}) {
    return std::vector<AlVal>{nullptr, st, eq_trace};
  } else {
    const auto eqs = xan_s_find_eq_pairs(al_at_c<3>(st), al_at_c<0>(st));
    const auto u = xan_s_find_unit_eq(eqs, nl_vars);
    if (al_is_null(u)) {
      return std::vector<AlVal>{nullptr, st, eq_trace};
    } else {
      const auto v = al_at_c<0>(u);
      const auto c = al_at_c<1>(u);
      const auto it1 = al_at_c<2>(u);
      const auto it2 = al_at_c<3>(u);
      const auto pos_it = al_if((c == int64_t{1}), [&]() { return it1; }, [&]() { return it2; });
      const auto neg_it = al_if((c == int64_t{1}), [&]() { return it2; }, [&]() { return it1; });
      const auto sr = xan_s_subst_var_loop(
        al_at_c<3>(st),
        v,
        al_head(pos_it),
        al_tail(pos_it),
        al_head(neg_it),
        al_tail(neg_it),
        al_at_c<0>(st),
        al_at_c<1>(st),
        al_at_c<2>(st),
        nullptr
      );
      if (!al_is_null(al_at_c<0>(sr))) {
        return std::vector<AlVal>{
          al_at_c<0>(sr),
          std::vector<AlVal>{
            al_at_c<1>(sr),
            al_at_c<2>(sr),
            al_at_c<3>(sr),
            nullptr,
            al_at_c<4>(st),
          },
          eq_trace,
        };
      } else {
        const auto st1 = std::vector<AlVal>{
          al_at_c<1>(sr),
          al_at_c<2>(sr),
          al_at_c<3>(sr),
          al_at_c<4>(sr),
          al_at_c<4>(st),
        };
        const auto nr = xan_s_norm_and_dedup(st1, al_at_c<1>(st));
        if (!al_is_null(al_head(nr))) {
          return std::vector<AlVal>{al_head(nr), al_tail(nr), eq_trace};
        } else {
          return xan_s_elim_unit_eqs(
            al_tail(nr),
            nl_vars,
            al_cons(std::vector<AlVal>{v, al_list(pos_it), al_list(neg_it)}, eq_trace),
            al_fx_sub(max_iters, int64_t{1})
          );
        }
      }
    }
  }
}

/// Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
/// below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
// local
[[nodiscard]] int64_t xan_s_bump_signs(int64_t e, auto c) {
  return ([&]() -> AlVal {
    if (c > int64_t{0}) {
      return al_fx_add(e, int64_t{8589934592LL});
    } else if (c < int64_t{0}) {
      return al_fx_add(e, int64_t{2});
    } else {
      return e;
    }
  }() | int64_t{1});
}

/// Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
/// !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
/// conses it onto vlist.
// !unique: cnt: !i64-vec
[[nodiscard]] AlVal xan_s_count_signs_fused(std::vector<AlVal> act, std::vector<AlVal> cs, std::vector<int64_t> cnt, XanIntcntumap big, XanIntlist vlist) {
  if (!al_list_empty(cs)) {
    const auto p = al_head(cs);
    const auto v = al_head(p);
    const auto c = al_tail(p);
    if ((v >= int64_t{0}) && (v < al_len(cnt))) {
      const auto e = al_at(cnt, v);
      return xan_s_count_signs_fused(
        act,
        al_tail(cs),
        al_put(cnt, v, xan_s_bump_signs(e, c)),
        big,
        al_if((e == int64_t{0}), [&]() { return al_cons(v, vlist); }, [&]() { return vlist; })
      );
    } else {
      const auto e = al_map_get_or(big, v, int64_t{0});
      return xan_s_count_signs_fused(
        act,
        al_tail(cs),
        cnt,
        al_put(big, v, xan_s_bump_signs(e, c)),
        al_if((e == int64_t{0}), [&]() { return al_cons(v, vlist); }, [&]() { return vlist; })
      );
    }
  } else if (!al_list_empty(act)) {
    return xan_s_count_signs_fused(al_tail(act), al_tail(al_tail(al_head(act))), cnt, big, vlist);
  } else {
    return xan_s_pick_best_var(vlist, cnt, big, nullptr, int64_t{0});
  }
}

/// Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist).
[[nodiscard]] AlVal xan_s_pick_best_var(XanIntlist vlist, std::vector<int64_t> cnt, std::unordered_map<int64_t, int64_t> big, auto best_v, auto best_score) {
  if (al_is_null(vlist)) {
    return best_v;
  } else {
    const auto v = al_head(vlist);
    const auto e = al_if(((v >= int64_t{0}) && (v < al_len(cnt))), [&]() { return al_at(cnt, v); }, [&]() { return al_map_get_or(big, v, int64_t{0}); });
    const auto sc = (al_shr(e, int64_t{33}) * (al_shr(e, int64_t{1}) & int64_t{4294967295LL}));
    if (al_is_null(best_v) || (sc < best_score)) {
      return xan_s_pick_best_var(al_tail(vlist), cnt, big, v, sc);
    } else {
      return xan_s_pick_best_var(al_tail(vlist), cnt, big, best_v, best_score);
    }
  }
}

/// Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable.
[[nodiscard]] AlVal xan_s_part_by_var(auto act, auto v, auto pos, auto neg, auto zero) {
  if (al_is_null(act)) {
    return std::vector<AlVal>{al_reverse(pos), al_reverse(neg), al_reverse(zero)};
  } else {
    const auto it = al_head(act);
    const auto c = xan_lin_coeff(al_tail(al_tail(it)), v);
    if (c > int64_t{0}) {
      return xan_s_part_by_var(al_tail(act), v, al_cons(it, pos), neg, zero);
    } else if (c < int64_t{0}) {
      return xan_s_part_by_var(al_tail(act), v, pos, al_cons(it, neg), zero);
    } else {
      return xan_s_part_by_var(al_tail(act), v, pos, neg, al_cons(it, zero));
    }
  }
}

/// Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight.
// local
[[nodiscard]] AlVal xan_s_mulw(auto c, auto w) {
  if (al_eq(w, int64_t{1})) {
    return c;
  } else {
    return (c * w);
  }
}

/// Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
/// tail, any other weight copies it with scaled coefficients, dropping zero products.
// local
[[nodiscard]] std::vector<AlVal> xan_s_scale_tail(std::vector<AlVal> cs, auto w) {
  if (al_eq(w, int64_t{1})) {
    return cs;
  } else {
    return xan_lin_scale_coeffs(cs, w, nullptr);
  }
}

/// Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
/// the list xan-lin-add returns for the two scaled forms, without building either scaled list.
// local
[[nodiscard]] std::vector<AlVal> xan_s_merge_scaled(std::vector<AlVal> a, auto wa, std::vector<AlVal> b, auto wb, std::vector<AlVal> acc) {
  if (al_list_empty(a)) {
    return xan_rev_append(acc, xan_s_scale_tail(b, wb));
  } else if (al_list_empty(b)) {
    return xan_rev_append(acc, xan_s_scale_tail(a, wa));
  } else {
    const auto pa = al_head(a);
    const auto pb = al_head(b);
    const auto va = al_head(pa);
    const auto vb = al_head(pb);
    if (va < vb) {
      if (al_eq(wa, int64_t{1})) {
        return xan_s_merge_scaled(al_tail(a), wa, b, wb, al_cons(pa, acc));
      } else {
        const auto x = (al_tail(pa) * wa);
        return xan_s_merge_scaled(
          al_tail(a),
          wa,
          b,
          wb,
          al_if((x == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(va, x), acc); })
        );
      }
    } else if (va > vb) {
      if (al_eq(wb, int64_t{1})) {
        return xan_s_merge_scaled(a, wa, al_tail(b), wb, al_cons(pb, acc));
      } else {
        const auto x = (al_tail(pb) * wb);
        return xan_s_merge_scaled(
          a,
          wa,
          al_tail(b),
          wb,
          al_if((x == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(vb, x), acc); })
        );
      }
    } else {
      const auto sc = (al_if(al_eq(wa, int64_t{1}), [&]() { return al_tail(pa); }, [&]() { return (al_tail(pa) * wa); }) + al_if(al_eq(wb, int64_t{1}), [&]() { return al_tail(pb); }, [&]() { return (al_tail(pb) * wb); }));
      return xan_s_merge_scaled(
        al_tail(a),
        wa,
        al_tail(b),
        wb,
        al_if((sc == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(va, sc), acc); })
      );
    }
  }
}

/// Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
/// (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
// local
[[nodiscard]] AlVal xan_s_lin_comb2(auto l1, auto w1, auto l2, auto w2) {
  return al_cons((xan_s_mulw(al_head(l1), w1) + xan_s_mulw(al_head(l2), w2)), xan_s_merge_scaled(al_tail(l1), w1, al_tail(l2), w2, {}));
}

/// Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step.
// local
[[nodiscard]] std::vector<AlVal> xan_s_neg_weights(std::vector<AlVal> negs, auto v, std::vector<AlVal> acc) {
  if (al_list_empty(negs)) {
    return al_reverse(acc);
  } else {
    return xan_s_neg_weights(
      al_tail(negs),
      v,
      al_cons(al_cons((int64_t{0} - xan_lin_coeff(al_tail(al_tail(al_head(negs))), v)), al_head(negs)), acc)
    );
  }
}

/// Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
/// (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
[[nodiscard]] AlVal xan_s_fm_cross_inner(auto ip, auto lp, auto a, auto bnegs, auto mixes, auto bn, auto srev, auto out_act, auto lim) {
  if (al_is_null(bnegs)) {
    return std::vector<AlVal>{nullptr, mixes, bn, srev, out_act};
  } else if (bn >= lim) {
    return std::vector<AlVal>{al_sym("budget"), mixes, bn, srev, out_act};
  } else {
    const auto bnit = al_head(bnegs);
    const auto b = al_head(bnit);
    const auto nit = al_tail(bnit);
    const auto in = al_head(nit);
    const auto ln = al_tail(nit);
    const auto g = xan_gcd_loop(a, b);
    const auto wp = al_div(b, g);
    const auto wq = al_div(a, g);
    const auto nlin = xan_s_lin_comb2(lp, wp, ln, wq);
    const auto step = al_list(al_sym("comb"), al_list(al_cons(ip, wp), al_cons(in, wq)));
    if (!al_is_null(al_tail(nlin))) {
      return xan_s_fm_cross_inner(
        ip,
        lp,
        a,
        al_tail(bnegs),
        mixes,
        al_fx_add(bn, int64_t{1}),
        al_cons(step, srev),
        al_cons(al_cons(bn, nlin), out_act),
        lim
      );
    } else if (al_head(nlin) > int64_t{0}) {
      return std::vector<AlVal>{bn, mixes, al_fx_add(bn, int64_t{1}), al_cons(step, srev), out_act};
    } else {
      return xan_s_fm_cross_inner(ip, lp, a, al_tail(bnegs), mixes, bn, srev, out_act, lim);
    }
  }
}

/// Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget.
[[nodiscard]] AlVal xan_s_fm_cross(auto pos, auto bnegs, auto v, auto mixes, auto bn, auto srev, auto out_act, auto lim) {
  if (al_is_null(pos)) {
    return std::vector<AlVal>{nullptr, mixes, bn, srev, out_act};
  } else {
    const auto pit = al_head(pos);
    const auto ip = al_head(pit);
    const auto lp = al_tail(pit);
    const auto a = xan_lin_coeff(al_tail(lp), v);
    const auto ir = xan_s_fm_cross_inner(ip, lp, a, bnegs, mixes, bn, srev, out_act, lim);
    if (!al_is_null(al_at_c<0>(ir))) {
      return ir;
    } else {
      return xan_s_fm_cross(
        al_tail(pos),
        bnegs,
        v,
        al_at_c<1>(ir),
        al_at_c<2>(ir),
        al_at_c<3>(ir),
        al_at_c<4>(ir),
        lim
      );
    }
  }
}

/// FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget
[[nodiscard]] AlVal xan_s_fm_loop(auto st, auto trace) {
  const auto act = al_at_c<3>(st);
  if (al_is_null(act)) {
    return std::vector<AlVal>{al_sym("sat"), nullptr, st, trace};
  } else if (al_at_c<1>(st) >= al_at_c<4>(st)) {
    return std::vector<AlVal>{al_sym("budget"), nullptr, st, trace};
  } else {
    const auto v = xan_s_count_signs_fused(
      act,
      {},
      al_i64_vec_make(al_len(al_at_c<0>(st)), int64_t{0}),
      AlMap{},
      nullptr
    );
    if (al_is_null(v)) {
      return std::vector<AlVal>{al_sym("sat"), nullptr, st, trace};
    } else {
      const auto pv = xan_s_part_by_var(act, v, nullptr, nullptr, nullptr);
      const auto pos = al_at_c<0>(pv);
      const auto neg = al_at_c<1>(pv);
      const auto zero = al_at_c<2>(pv);
      const auto ntrace = al_cons(std::vector<AlVal>{v, pos, neg}, trace);
      if (al_is_null(pos) || al_is_null(neg)) {
        return xan_s_fm_loop(
          std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st), zero, al_at_c<4>(st)},
          ntrace
        );
      } else if (xan_proper_list_len(zero) > int64_t{350}) {
        return std::vector<AlVal>{al_sym("budget"), nullptr, st, trace};
      } else {
        const auto cr = xan_s_fm_cross(
          pos,
          xan_s_neg_weights(neg, v, {}),
          v,
          al_at_c<0>(st),
          al_at_c<1>(st),
          al_at_c<2>(st),
          zero,
          al_at_c<4>(st)
        );
        if (al_eq(al_at_c<0>(cr), al_sym("budget"))) {
          return std::vector<AlVal>{al_sym("budget"), nullptr, st, trace};
        } else if (!al_is_null(al_at_c<0>(cr))) {
          return std::vector<AlVal>{
            al_sym("contra"),
            al_at_c<0>(cr),
            std::vector<AlVal>{
              al_at_c<1>(cr),
              al_at_c<2>(cr),
              al_at_c<3>(cr),
              nullptr,
              al_at_c<4>(st),
            },
            ntrace,
          };
        } else {
          const auto st1 = std::vector<AlVal>{
            al_at_c<1>(cr),
            al_at_c<2>(cr),
            al_at_c<3>(cr),
            al_at_c<4>(cr),
            al_at_c<4>(st),
          };
          const auto nr = xan_s_norm_and_dedup(st1, al_at_c<1>(st));
          if (!al_is_null(al_head(nr))) {
            return std::vector<AlVal>{al_sym("contra"), al_head(nr), al_tail(nr), ntrace};
          } else {
            return xan_s_fm_loop(al_tail(nr), ntrace);
          }
        }
      }
    }
  }
}

/// Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
/// Rational: (cons num den) with den > 0
[[nodiscard]] AlVal xan_rat_le_p(auto r1, auto r2) {
  return ((al_head(r1) * al_tail(r2)) <= (al_head(r2) * al_tail(r1)));
}

/// Return the larger of two exact rational numbers (treating nil as -infinity).
[[nodiscard]] AlVal xan_rat_max(auto r1, auto r2) {
  if (al_is_null(r1)) {
    return r2;
  } else if (al_is_null(r2)) {
    return r1;
  } else if (al_truthy(xan_rat_le_p(r1, r2))) {
    return r2;
  } else {
    return r1;
  }
}

/// Return the smaller of two exact rational numbers (treating nil as +infinity).
[[nodiscard]] AlVal xan_rat_min(auto r1, auto r2) {
  if (al_is_null(r1)) {
    return r2;
  } else if (al_is_null(r2)) {
    return r1;
  } else if (al_truthy(xan_rat_le_p(r1, r2))) {
    return r1;
  } else {
    return r2;
  }
}

/// Evaluate all already-assigned variables in a linear form during exact rational back-substitution.
[[nodiscard]] AlVal xan_eval_other_vars(auto cs, auto skip_v, auto asgn, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto p = al_head(cs);
    const auto u = al_head(p);
    const auto c = al_tail(p);
    if (u == skip_v) {
      return xan_eval_other_vars(al_tail(cs), skip_v, asgn, acc);
    } else {
      const auto val = al_map_get_or(asgn, u, int64_t{0});
      return xan_eval_other_vars(al_tail(cs), skip_v, asgn, (acc + (c * val)));
    }
  }
}

/// For c*v + rest <= 0 with c > 0 => v <= (-rest)/c
[[nodiscard]] AlVal xan_trace_upper(auto pos, auto v, auto asgn, auto best) {
  if (al_is_null(pos)) {
    return best;
  } else {
    const auto lin = al_tail(al_head(pos));
    const auto c = xan_lin_coeff(al_tail(lin), v);
    const auto rest = (al_head(lin) + xan_eval_other_vars(al_tail(lin), v, asgn, int64_t{0}));
    const auto cand = al_cons((int64_t{0} - rest), c);
    return xan_trace_upper(al_tail(pos), v, asgn, xan_rat_min(best, cand));
  }
}

/// For (-b)*v + rest <= 0 with b > 0 => v >= rest/b
[[nodiscard]] AlVal xan_trace_lower(auto neg, auto v, auto asgn, auto best) {
  if (al_is_null(neg)) {
    return best;
  } else {
    const auto lin = al_tail(al_head(neg));
    const auto b = (int64_t{0} - xan_lin_coeff(al_tail(lin), v));
    const auto rest = (al_head(lin) + xan_eval_other_vars(al_tail(lin), v, asgn, int64_t{0}));
    const auto cand = al_cons(rest, b);
    return xan_trace_lower(al_tail(neg), v, asgn, xan_rat_max(best, cand));
  }
}

/// Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k
[[nodiscard]] AlVal xan_s_backsub_int(auto trace, auto asgn) {
  if (al_is_null(trace)) {
    return al_cons(al_sym("int-sat"), asgn);
  } else {
    const auto fr = al_head(trace);
    const auto v = al_at_c<0>(fr);
    const auto lo = xan_trace_lower(al_at_c<2>(fr), v, asgn, nullptr);
    const auto hi = xan_trace_upper(al_at_c<1>(fr), v, asgn, nullptr);
    if (al_is_null(lo) && al_is_null(hi)) {
      return xan_s_backsub_int(al_tail(trace), al_put(asgn, v, int64_t{0}));
    } else if (al_is_null(lo)) {
      const auto k = al_div(al_head(hi), al_tail(hi));
      return xan_s_backsub_int(al_tail(trace), al_put(asgn, v, k));
    } else if (al_is_null(hi)) {
      const auto k = xan_ceil_div(al_head(lo), al_tail(lo));
      return xan_s_backsub_int(al_tail(trace), al_put(asgn, v, k));
    } else {
      const auto ilo = xan_ceil_div(al_head(lo), al_tail(lo));
      const auto ihi = al_div(al_head(hi), al_tail(hi));
      if (ilo <= ihi) {
        return xan_s_backsub_int(al_tail(trace), al_put(asgn, v, ilo));
      } else {
        return al_cons(al_sym("gap"), al_cons(v, ihi));
      }
    }
  }
}

/// Single-pass classification of nonlinear terms:
/// (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
[[nodiscard]] std::vector<AlVal> xan_s_classify_nl_loop(XanIntlist tids, std::unordered_map<int64_t, AlVal> terms, XanIntlist snl, XanIntlist dnl, bool has_mul, XanIntuset nlv) {
  if (al_is_null(tids)) {
    return std::vector<AlVal>{al_reverse(snl), al_reverse(dnl), has_mul, nlv};
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    const auto tag = al_at_c<0>(td);
    if (al_eq(tag, al_sym("mul"))) {
      const auto a = al_at_c<1>(td);
      const auto b = al_at_c<2>(td);
      const auto snl1 = al_if((a == b), [&]() { return al_cons(tid, snl); }, [&]() { return snl; });
      const XanIntuset m1 = al_put(nlv, tid, true);
      const XanIntuset m2 = al_put(m1, a, true);
      const XanIntuset m3 = al_put(m2, b, true);
      return xan_s_classify_nl_loop(al_tail(tids), terms, snl1, al_cons(tid, dnl), true, m3);
    } else if (al_eq(tag, al_sym("fdiv"))) {
      const XanIntuset m1 = al_put(nlv, tid, true);
      const XanIntuset m2 = al_put(m1, al_at_c<1>(td), true);
      const XanIntuset m3 = al_put(m2, al_at_c<2>(td), true);
      return xan_s_classify_nl_loop(al_tail(tids), terms, snl, al_cons(tid, dnl), has_mul, m3);
    } else if (al_eq(tag, al_sym("fmod"))) {
      const XanIntuset m1 = al_put(nlv, tid, true);
      const XanIntuset m2 = al_put(m1, al_at_c<1>(td), true);
      const XanIntuset m3 = al_put(m2, al_at_c<2>(td), true);
      return xan_s_classify_nl_loop(al_tail(tids), terms, snl, dnl, has_mul, m3);
    } else if (al_eq(tag, al_sym("fdiv-c")) || al_eq(tag, al_sym("fmod-c"))) {
      return xan_s_classify_nl_loop(al_tail(tids), terms, al_cons(tid, snl), dnl, has_mul, nlv);
    } else {
      return xan_s_classify_nl_loop(al_tail(tids), terms, snl, dnl, has_mul, nlv);
    }
  }
}

/// Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas.
[[nodiscard]] AlVal xan_s_classify_nl(auto all_tids, auto terms) {
  return xan_s_classify_nl_loop(
    al_narrow<XanIntlist>(all_tids),
    al_narrow<std::unordered_map<int64_t, AlVal>>(terms),
    nullptr,
    nullptr,
    false,
    AlMap{}
  );
}

/// Certifying single-pass interval bound propagation for nonlinear terms:
/// Given active inequalities and current single-var bounds (lom/him), derive tighter
/// single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
/// Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
/// all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
/// directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
[[nodiscard]] AlVal xan_s_try_bound_comb(auto cs, auto target_v, auto lom, auto him, auto acc_w, auto c0, auto tp) {
  if (al_is_null(cs)) {
    return al_cons(acc_w, al_cons(c0, al_list(tp)));
  } else {
    const auto p = al_head(cs);
    const auto u = al_head(p);
    const auto cu = al_tail(p);
    if (u == target_v) {
      return xan_s_try_bound_comb(al_tail(cs), target_v, lom, him, acc_w, c0, p);
    } else {
      const auto b = al_if((cu > int64_t{0}), [&]() { return al_get(lom, u); }, [&]() { return al_get(him, u); });
      if (al_is_null(b)) {
        return nullptr;
      } else {
        const auto w = xan_abs(cu);
        return xan_s_try_bound_comb(
          al_tail(cs),
          target_v,
          lom,
          him,
          al_cons(al_cons(al_tail(b), w), acc_w),
          (c0 + xan_s_mulw(al_head(b), w)),
          tp
        );
      }
    }
  }
}

/// Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps.
[[nodiscard]] AlVal xan_s_prop_one_ineq_vars(auto cs_rem, auto idx, auto lin, auto lom, auto him, auto st, auto chg) {
  if (al_is_null(cs_rem) || (al_at_c<1>(st) >= al_at_c<4>(st))) {
    return std::vector<AlVal>{lom, him, st, chg};
  } else {
    const auto p = al_head(cs_rem);
    const auto v = al_head(p);
    const auto cv = al_tail(p);
    const auto res = xan_s_try_bound_comb(
      al_tail(lin),
      v,
      lom,
      him,
      al_list(al_cons(idx, int64_t{1})),
      al_head(lin),
      nullptr
    );
    if (al_is_null(res)) {
      return xan_s_prop_one_ineq_vars(al_tail(cs_rem), idx, lin, lom, him, st, chg);
    } else {
      const auto wlist = al_head(res);
      const auto raw_lin = al_tail(res);
      const auto abs_cv = xan_abs(cv);
      const auto k_final = al_if((abs_cv > int64_t{1}), [&]() { return xan_ceil_div(al_head(raw_lin), abs_cv); }, [&]() { return al_head(raw_lin); });
      const auto is_lo = (cv < int64_t{0});
      const auto old_b = al_if(al_truthy(is_lo), [&]() { return al_get(lom, v); }, [&]() { return al_get(him, v); });
      if ((!al_is_null(old_b)) && (k_final <= al_head(old_b))) {
        return xan_s_prop_one_ineq_vars(al_tail(cs_rem), idx, lin, lom, him, st, chg);
      } else {
        const auto st1 = xan_s_emit_step(st, al_list(al_sym("comb"), wlist), raw_lin);
        const auto idx1 = al_fx_sub(al_at_c<1>(st1), int64_t{1});
        const auto st2 = [&]() -> AlVal {
          if (abs_cv > int64_t{1}) {
            return xan_s_emit_step(
              st1,
              al_list(al_sym("div"), idx1, abs_cv),
              al_cons(k_final, al_list(al_cons(v, (al_truthy(is_lo) ? int64_t{-1} : int64_t{1}))))
            );
          } else {
            return st1;
          }
        }();
        const auto b_idx = al_fx_sub(al_at_c<1>(st2), int64_t{1});
        const auto lom1 = al_if(al_truthy(is_lo), [&]() { return al_put(lom, v, al_cons(k_final, b_idx)); }, [&]() { return lom; });
        const auto him1 = al_if(al_truthy(is_lo), [&]() { return him; }, [&]() { return al_put(him, v, al_cons(k_final, b_idx)); });
        return xan_s_prop_one_ineq_vars(al_tail(cs_rem), idx, lin, lom1, him1, st2, true);
      }
    }
  }
}

/// Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget.
[[nodiscard]] AlVal xan_s_prop_bounds_pass(auto act, auto lom, auto him, auto st, auto chg) {
  if (al_is_null(act) || (al_at_c<1>(st) >= al_at_c<4>(st))) {
    return std::vector<AlVal>{lom, him, st, chg};
  } else {
    const auto it = al_head(act);
    const auto idx = al_head(it);
    const auto lin = al_tail(it);
    const auto cs = al_tail(lin);
    if (al_is_null(cs) || al_is_null(al_tail(cs)) || (xan_proper_list_len(cs) > int64_t{32})) {
      return xan_s_prop_bounds_pass(al_tail(act), lom, him, st, chg);
    } else {
      const auto r = xan_s_prop_one_ineq_vars(cs, idx, lin, lom, him, st, chg);
      return xan_s_prop_bounds_pass(
        al_tail(act),
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_at_c<3>(r)
      );
    }
  }
}

/// Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens.
[[nodiscard]] AlVal xan_s_prop_bounds_rounds(auto act, auto lom, auto him, auto st, auto rounds) {
  if (rounds <= int64_t{0}) {
    return std::vector<AlVal>{lom, him, st};
  } else {
    const auto r = xan_s_prop_bounds_pass(act, lom, him, st, nullptr);
    if (al_is_null(al_at_c<3>(r))) {
      return std::vector<AlVal>{al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r)};
    } else {
      return xan_s_prop_bounds_rounds(
        al_reverse(act),
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

/// Top-level certifying refutation search (with B&B split depth limit & preclassified NL info)
[[nodiscard]] AlVal xan_s_refute_lia_ex(auto hyps_le, auto hyps_teq, auto all_tids, auto terms, auto cc_eqs, auto nl_info, auto bb_depth) {
  const auto initial = xan_s_load_hyps(
    al_narrow<std::vector<AlVal>>(hyps_le),
    int64_t{0},
    xan_s_make_mixes(xan_proper_list_len(all_tids)),
    {}
  );
  const auto c0 = al_head(initial);
  if (!al_is_null(c0)) {
    return al_list(al_sym("cg"), nullptr, c0);
  } else {
    const auto st0 = al_tail(initial);
    const auto static_nl = al_at_c<0>(nl_info);
    const auto dyn_nl = al_at_c<1>(nl_info);
    const auto has_mul = al_at_c<2>(nl_info);
    const auto nl_vars = al_at_c<3>(nl_info);
    const auto st1 = al_if(al_is_null(cc_eqs), [&]() { return st0; }, [&]() { return xan_s_inject_cc_eqs(cc_eqs, st0); });
    const auto st2 = al_if(al_is_null(static_nl), [&]() { return st1; }, [&]() { return xan_s_inject_static_nl(static_nl, all_tids, terms, st1); });
    const auto nr0 = xan_s_norm_and_dedup(st2, int64_t{0});
    if (!al_is_null(al_head(nr0))) {
      return al_list(al_sym("cg"), al_reverse(al_at_c<2>(al_tail(nr0))), al_head(nr0));
    } else {
      const auto st3 = al_tail(nr0);
      const auto er0 = [&]() -> AlVal {
        if (al_is_null(dyn_nl)) {
          return al_cons(st3, AlMap{});
        } else {
          const auto bs0 = xan_s_collect_bounds(al_at_c<3>(st3), AlMap{}, AlMap{});
          const auto pb0 = xan_s_prop_bounds_rounds(al_at_c<3>(st3), al_head(bs0), al_tail(bs0), st3, int64_t{6});
          return xan_s_enrich_nl(
            dyn_nl,
            all_tids,
            terms,
            al_at_c<0>(pb0),
            al_at_c<1>(pb0),
            al_at_c<2>(pb0),
            AlMap{}
          );
        }
      }();
      const auto nr1 = al_if((al_at_c<1>(al_head(er0)) == al_at_c<1>(st3)), [&]() { return al_cons(nullptr, al_head(er0)); }, [&]() { return xan_s_norm_and_dedup(al_head(er0), al_at_c<1>(st3)); });
      if (!al_is_null(al_head(nr1))) {
        return al_list(al_sym("cg"), al_reverse(al_at_c<2>(al_tail(nr1))), al_head(nr1));
      } else {
        const auto poly_hit = al_if(al_is_null(has_mul), [&]() { return nullptr; }, [&]() { return xan_s_try_poly_contra(al_at_c<3>(al_tail(nr1)), dyn_nl, terms, al_tail(nr1)); });
        if (!al_is_null(poly_hit)) {
          return poly_hit;
        } else {
          const auto ue = xan_s_elim_unit_eqs(al_tail(nr1), nl_vars, nullptr, int64_t{40});
          if (!al_is_null(al_at_c<0>(ue))) {
            return al_list(al_sym("cg"), al_reverse(al_at_c<2>(al_at_c<1>(ue))), al_at_c<0>(ue));
          } else {
            const auto st4 = al_at_c<1>(ue);
            const auto eq_trace = al_at_c<2>(ue);
            const auto nr2 = [&]() -> AlVal {
              if (al_is_null(dyn_nl)) {
                return al_cons(nullptr, st4);
              } else {
                const auto bs1 = xan_s_collect_bounds(al_at_c<3>(st4), AlMap{}, AlMap{});
                const auto pb1 = xan_s_prop_bounds_rounds(al_at_c<3>(st4), al_head(bs1), al_tail(bs1), st4, int64_t{6});
                const auto er1 = xan_s_enrich_nl(
                  dyn_nl,
                  all_tids,
                  terms,
                  al_at_c<0>(pb1),
                  al_at_c<1>(pb1),
                  al_at_c<2>(pb1),
                  al_tail(er0)
                );
                if (al_at_c<1>(al_head(er1)) == al_at_c<1>(st4)) {
                  return al_cons(nullptr, al_head(er1));
                } else {
                  return xan_s_norm_and_dedup(al_head(er1), al_at_c<1>(st4));
                }
              }
            }();
            if (!al_is_null(al_head(nr2))) {
              return al_list(al_sym("cg"), al_reverse(al_at_c<2>(al_tail(nr2))), al_head(nr2));
            } else {
              const auto fmr = xan_s_fm_loop(al_tail(nr2), eq_trace);
              if (al_eq(al_at_c<0>(fmr), al_sym("contra"))) {
                return al_list(al_sym("cg"), al_reverse(al_at_c<2>(al_at_c<2>(fmr))), al_at_c<1>(fmr));
              } else if (al_eq(al_at_c<0>(fmr), al_sym("sat")) && (bb_depth < int64_t{8})) {
                const auto bsr = xan_s_backsub_int(al_at_c<3>(fmr), AlMap{});
                if (al_eq(al_head(bsr), al_sym("gap"))) {
                  const auto gv = al_head(al_tail(bsr));
                  const auto gk = al_tail(al_tail(bsr));
                  const auto lexpr = xan_lin_var(gv);
                  const auto left_le = xan_lin_add(lexpr, xan_lin_const((int64_t{0} - gk)));
                  const auto right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((gk + int64_t{1})));
                  const auto lcert = xan_s_refute_lia_ex(
                    al_cons(left_le, hyps_le),
                    hyps_teq,
                    all_tids,
                    terms,
                    cc_eqs,
                    nl_info,
                    al_fx_add(bb_depth, int64_t{1})
                  );
                  if (al_is_null(lcert)) {
                    return nullptr;
                  } else {
                    const auto rcert = xan_s_refute_lia_ex(
                      al_cons(right_le, hyps_le),
                      hyps_teq,
                      all_tids,
                      terms,
                      cc_eqs,
                      nl_info,
                      al_fx_add(bb_depth, int64_t{1})
                    );
                    if (al_is_null(rcert)) {
                      return nullptr;
                    } else {
                      return al_list(al_sym("split"), lexpr, gk, lcert, rcert);
                    }
                  }
                } else {
                  return nullptr;
                }
              } else {
                return nullptr;
              }
            }
          }
        }
      }
    }
  }
}

/// Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
/// Build the ordered term ID list without allocating a second copy to reverse it.
// local
[[nodiscard]] XanIntlist xan_s_collect_tids_loop(int64_t n, XanIntlist acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto i = al_fx_sub(n, int64_t{1});
    return xan_s_collect_tids_loop(i, al_cons(i, acc));
  }
}

/// Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search.
// local
[[nodiscard]] std::optional<int64_t> xan_s_quick_opposite(std::vector<AlVal> hyps, int64_t idx, std::vector<AlVal> cs, AlVal threshold) {
  if (al_list_empty(hyps) || (idx > int64_t{32})) {
    return std::nullopt;
  } else if ((al_head(al_head(hyps)) > threshold) && al_equal(al_tail(al_head(hyps)), cs)) {
    return idx;
  } else {
    return xan_s_quick_opposite(al_tail(hyps), al_fx_add(idx, int64_t{1}), cs, threshold);
  }
}

/// Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
/// Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
// local
[[nodiscard]] AlVal xan_s_quick_cg(std::vector<AlVal> hyps) {
  if (al_list_empty(hyps)) {
    return nullptr;
  } else {
    const auto h = al_head(hyps);
    if (al_is_null(al_tail(h))) {
      if (al_head(h) > int64_t{0}) {
        return al_list(al_sym("cg"), nullptr, int64_t{0});
      } else {
        return nullptr;
      }
    } else if (al_list_empty(al_tail(hyps))) {
      return nullptr;
    } else {
      const auto idx = xan_s_quick_opposite(
        al_tail(hyps),
        int64_t{1},
        xan_lin_neg_coeffs(al_tail(h), nullptr),
        (int64_t{0} - al_head(h))
      );
      if (al_is_null(idx)) {
        return nullptr;
      } else {
        return al_list(
          al_sym("cg"),
          al_list(
            al_list(
              al_sym("comb"),
              al_list(al_cons(int64_t{0}, int64_t{1}), al_cons(idx, int64_t{1}))
            )
          ),
          xan_proper_list_len(hyps)
        );
      }
    }
  }
}

/// Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it.
[[nodiscard]] AlVal xan_s_prove_lia_only_ex(auto hyps_le, auto hyps_teq, auto all_tids, auto terms, auto nl_info) {
  const auto cert = al_or(
    xan_s_quick_cg(al_narrow<std::vector<AlVal>>(hyps_le)),
    [&]() -> AlVal {
      return xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, nullptr, nl_info, int64_t{0});
    }
  );
  if ((!al_is_null(cert)) &&
    al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, nullptr, terms, cert, int64_t{0}))) {
    return cert;
  } else {
    return nullptr;
  }
}

/// Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation.
[[nodiscard]] AlVal xan_s_find_vlen_id(auto tids, auto terms, auto v) {
  if (al_is_null(tids)) {
    return nullptr;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    if (al_eq(al_at_c<0>(td), al_sym("app")) &&
      al_eq(al_at_c<1>(td), al_sym("vlen")) &&
      (xan_proper_list_len(al_at_c<2>(td)) == int64_t{1}) &&
      (al_head(al_at_c<2>(td)) == v)) {
      return tid;
    } else {
      return xan_s_find_vlen_id(al_tail(tids), terms, v);
    }
  }
}

/// Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC.
[[nodiscard]] AlVal xan_s_cc_add_vec_axioms(auto tids, auto all_tids, auto hyps_le, auto hyps_teq, auto terms, auto nl_info, auto adj) {
  if (al_is_null(tids)) {
    return adj;
  } else {
    const auto tid = al_head(tids);
    const auto td = al_get(terms, tid);
    if (al_eq(al_at_c<0>(td), al_sym("app")) &&
      al_is_pair(al_at_c<1>(td)) &&
      al_eq(al_head(al_at_c<1>(td)), al_sym("vref")) &&
      al_truthy(xan_exact_int_vec_kind_p(al_tail(al_at_c<1>(td)))) &&
      (xan_proper_list_len(al_at_c<2>(td)) == int64_t{2})) {
      const auto vt = al_tail(al_at_c<1>(td));
      const auto vs = al_nth(int64_t{0}, al_at_c<2>(td));
      const auto j = al_nth(int64_t{1}, al_at_c<2>(td));
      const auto ds = al_get(terms, vs);
      if (al_eq(al_at_c<0>(ds), al_sym("app")) &&
        al_is_pair(al_at_c<1>(ds)) &&
        al_eq(al_head(al_at_c<1>(ds)), al_sym("vset")) &&
        al_eq(al_tail(al_at_c<1>(ds)), vt) &&
        (xan_proper_list_len(al_at_c<2>(ds)) == int64_t{3})) {
        const auto v0 = al_nth(int64_t{0}, al_at_c<2>(ds));
        const auto i = al_nth(int64_t{1}, al_at_c<2>(ds));
        const auto x = al_nth(int64_t{2}, al_at_c<2>(ds));
        const auto vlen_id = xan_s_find_vlen_id(all_tids, terms, v0);
        const auto eq_ij = [&]() -> AlVal {
          if (i == j) {
            return al_list(al_sym("refl"), i);
          } else {
            const auto clt = xan_s_prove_lia_only_ex(
              al_cons(xan_lin_lt(i, j), hyps_le),
              hyps_teq,
              all_tids,
              terms,
              nl_info
            );
            const auto cgt = xan_s_prove_lia_only_ex(
              al_cons(xan_lin_lt(j, i), hyps_le),
              hyps_teq,
              all_tids,
              terms,
              nl_info
            );
            if ((!al_is_null(clt)) && (!al_is_null(cgt))) {
              return al_list(al_sym("lia-eq"), clt, cgt);
            } else {
              return nullptr;
            }
          }
        }();
        if ((!al_is_null(vlen_id)) && (!al_is_null(eq_ij))) {
          const auto c_ge0 = xan_s_prove_lia_only_ex(
            al_cons(xan_lin_add(xan_lin_var(i), xan_lin_const(int64_t{1})), hyps_le),
            hyps_teq,
            all_tids,
            terms,
            nl_info
          );
          const auto c_lt = xan_s_prove_lia_only_ex(
            al_cons(xan_lin_diff(vlen_id, i), hyps_le),
            hyps_teq,
            all_tids,
            terms,
            nl_info
          );
          if ((!al_is_null(c_ge0)) && (!al_is_null(c_lt))) {
            return xan_s_cc_add_vec_axioms(
              al_tail(tids),
              all_tids,
              hyps_le,
              hyps_teq,
              terms,
              nl_info,
              xan_s_adj_add(
                adj,
                tid,
                x,
                al_list(al_sym("vec-ref-set-same"), eq_ij, vlen_id, c_ge0, c_lt)
              )
            );
          } else {
            return xan_s_cc_add_vec_axioms(al_tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj);
          }
        } else {
          return xan_s_cc_add_vec_axioms(al_tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj);
        }
      } else if (al_eq(al_at_c<0>(ds), al_sym("app")) &&
        al_is_pair(al_at_c<1>(ds)) &&
        al_eq(al_head(al_at_c<1>(ds)), al_sym("vmake")) &&
        al_eq(al_tail(al_at_c<1>(ds)), vt) &&
        (xan_proper_list_len(al_at_c<2>(ds)) == int64_t{2})) {
        const auto n = al_nth(int64_t{0}, al_at_c<2>(ds));
        const auto x = al_nth(int64_t{1}, al_at_c<2>(ds));
        const auto c_ge0 = xan_s_prove_lia_only_ex(
          al_cons(xan_lin_add(xan_lin_var(j), xan_lin_const(int64_t{1})), hyps_le),
          hyps_teq,
          all_tids,
          terms,
          nl_info
        );
        const auto c_lt = xan_s_prove_lia_only_ex(
          al_cons(xan_lin_diff(n, j), hyps_le),
          hyps_teq,
          all_tids,
          terms,
          nl_info
        );
        if ((!al_is_null(c_ge0)) && (!al_is_null(c_lt))) {
          return xan_s_cc_add_vec_axioms(
            al_tail(tids),
            all_tids,
            hyps_le,
            hyps_teq,
            terms,
            nl_info,
            xan_s_adj_add(adj, tid, x, al_list(al_sym("vec-ref-make"), c_ge0, c_lt))
          );
        } else {
          return xan_s_cc_add_vec_axioms(al_tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj);
        }
      } else {
        return xan_s_cc_add_vec_axioms(al_tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj);
      }
    } else {
      return xan_s_cc_add_vec_axioms(al_tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj);
    }
  }
}

/// Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
/// Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
/// propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
[[nodiscard]] XanIntuset xan_s_add_int_args(XanIntlist args, std::unordered_map<int64_t, AlVal> terms, XanIntuset m) {
  if (al_is_null(args)) {
    return m;
  } else {
    const auto a = al_head(args);
    if (al_truthy(xan_term_is_int_p(a, terms))) {
      return xan_s_add_int_args(al_tail(args), terms, al_put(m, a, true));
    } else {
      return xan_s_add_int_args(al_tail(args), terms, m);
    }
  }
}

/// Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing.
[[nodiscard]] XanIntuset xan_s_add_bucket_int_args(XanIntlist tids, std::unordered_map<int64_t, AlVal> terms, XanIntuset m) {
  if (al_is_null(tids)) {
    return m;
  } else {
    const auto td = al_get(terms, al_head(tids));
    return xan_s_add_bucket_int_args(
      al_tail(tids),
      terms,
      xan_s_add_int_args(al_at_c<2>(td), terms, m)
    );
  }
}

/// Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`.
[[nodiscard]] XanIntuset xan_s_add_buckets_int_args(std::vector<XanIntlist> buckets, std::unordered_map<int64_t, AlVal> terms, XanIntuset m) {
  if (al_list_empty(buckets)) {
    return m;
  } else {
    return xan_s_add_buckets_int_args(
      al_tail(buckets),
      terms,
      xan_s_add_bucket_int_args(al_head(buckets), terms, m)
    );
  }
}

/// Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms.
[[nodiscard]] XanIntuset xan_s_add_tne_ints(std::vector<std::pair<int64_t, int64_t>> hyps_tne, std::unordered_map<int64_t, AlVal> terms, XanIntuset m) {
  if (al_list_empty(hyps_tne)) {
    return m;
  } else {
    const auto p = al_head(hyps_tne);
    const auto a = al_head(p);
    const auto b = al_tail(p);
    const XanIntuset m1 = al_if(al_truthy(xan_term_is_int_p(a, terms)), [&]() { return al_put(m, a, true); }, [&]() { return m; });
    const XanIntuset m2 = al_if(al_truthy(xan_term_is_int_p(b, terms)), [&]() { return al_put(m1, b, true); }, [&]() { return m1; });
    return xan_s_add_tne_ints(al_tail(hyps_tne), terms, m2);
  }
}

/// Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms.
[[nodiscard]] XanIntuset xan_s_add_adj_ints(XanIntlist ks, std::unordered_map<int64_t, AlVal> terms, XanIntuset m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    if (al_truthy(xan_term_is_int_p(k, terms))) {
      return xan_s_add_adj_ints(al_tail(ks), terms, al_put(m, k, true));
    } else {
      return xan_s_add_adj_ints(al_tail(ks), terms, m);
    }
  }
}

/// Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing.
[[nodiscard]] XanIntlist xan_s_cc_relevant_ints(std::vector<XanIntlist> buckets, std::vector<std::pair<int64_t, int64_t>> hyps_tne, std::unordered_map<int64_t, AlVal> adj, std::unordered_map<int64_t, AlVal> terms) {
  const XanIntuset m0 = xan_s_add_buckets_int_args(buckets, terms, AlMap{});
  const XanIntuset m1 = xan_s_add_tne_ints(hyps_tne, terms, m0);
  const XanIntuset m2 = al_if((al_len(adj) == int64_t{0}), [&]() { return m1; }, [&]() { return xan_s_add_adj_ints(al_map_keys(adj), terms, m1); });
  return al_map_keys(m2);
}

/// Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
/// Returns (cons changed-p adj)
[[nodiscard]] AlVal xan_s_cc_add_lia_eqs_inner(auto id1, auto rest, auto hyps_le, auto hyps_teq, auto all_tids, auto terms, auto nl_info, auto adj, auto chg) {
  if (al_is_null(rest)) {
    return al_cons(chg, adj);
  } else {
    const auto id2 = al_head(rest);
    if (al_is_null(xan_s_cc_find_proof(adj, id1, id2))) {
      const auto clt = xan_s_prove_lia_only_ex(
        al_cons(xan_lin_lt(id1, id2), hyps_le),
        hyps_teq,
        all_tids,
        terms,
        nl_info
      );
      if (al_is_null(clt)) {
        return xan_s_cc_add_lia_eqs_inner(
          id1,
          al_tail(rest),
          hyps_le,
          hyps_teq,
          all_tids,
          terms,
          nl_info,
          adj,
          chg
        );
      } else {
        const auto cgt = xan_s_prove_lia_only_ex(
          al_cons(xan_lin_lt(id2, id1), hyps_le),
          hyps_teq,
          all_tids,
          terms,
          nl_info
        );
        if (al_is_null(cgt)) {
          return xan_s_cc_add_lia_eqs_inner(
            id1,
            al_tail(rest),
            hyps_le,
            hyps_teq,
            all_tids,
            terms,
            nl_info,
            adj,
            chg
          );
        } else {
          return xan_s_cc_add_lia_eqs_inner(
            id1,
            al_tail(rest),
            hyps_le,
            hyps_teq,
            all_tids,
            terms,
            nl_info,
            xan_s_adj_add(adj, id1, id2, al_list(al_sym("lia-eq"), clt, cgt)),
            true
          );
        }
      }
    } else {
      return xan_s_cc_add_lia_eqs_inner(
        id1,
        al_tail(rest),
        hyps_le,
        hyps_teq,
        all_tids,
        terms,
        nl_info,
        adj,
        chg
      );
    }
  }
}

/// Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph.
[[nodiscard]] AlVal xan_s_cc_add_lia_eqs_loop(auto tids, auto all_tids, auto hyps_le, auto hyps_teq, auto terms, auto nl_info, auto adj, auto chg) {
  if (al_is_null(tids) || al_is_null(al_tail(tids))) {
    return al_cons(chg, adj);
  } else {
    const auto r = xan_s_cc_add_lia_eqs_inner(
      al_head(tids),
      al_tail(tids),
      hyps_le,
      hyps_teq,
      all_tids,
      terms,
      nl_info,
      adj,
      chg
    );
    return xan_s_cc_add_lia_eqs_loop(
      al_tail(tids),
      all_tids,
      hyps_le,
      hyps_teq,
      terms,
      nl_info,
      al_tail(r),
      al_head(r)
    );
  }
}

/// MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
/// Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
[[nodiscard]] AlVal xan_prove_refutation_core(auto hyps_le, auto hyps_teq, auto hyps_tne, auto next_id, auto terms) {
  const auto all_tids = xan_s_collect_tids_loop(al_narrow<int64_t>(next_id), nullptr);
  const auto nl_info = xan_s_classify_nl(all_tids, terms);
  const auto buckets = xan_s_cc_build_buckets(all_tids, terms);
  const auto adj0 = xan_s_cc_init_hyps(hyps_teq, AlMap{});
  const auto adj1 = xan_s_cc_add_struct_projs(all_tids, terms, adj0);
  const auto adj2 = xan_s_cc_add_vec_axioms(all_tids, all_tids, hyps_le, hyps_teq, terms, nl_info, adj1);
  const auto adj3 = xan_s_cc_saturate_buckets(buckets, terms, adj2, int64_t{5});
  const auto cc_hit = al_or(
    xan_s_cc_check_tne(hyps_tne, adj3),
    [&]() -> AlVal {
      return xan_s_cc_check_disjoint(all_tids, terms, adj3);
    }
  );
  if (!al_is_null(cc_hit)) {
    if (al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit, int64_t{0}))) {
      return al_cons(al_sym("ok"), cc_hit);
    } else {
      return al_cons(al_sym("kernel-err"), "Internal kernel rejection on CC certificate");
    }
  } else {
    const auto cc_eqs = xan_s_cc_collect_int_eqs(all_tids, terms, adj3, nullptr);
    const auto lia_cert = xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs, nl_info, int64_t{0});
    if (!al_is_null(lia_cert)) {
      if (al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert, int64_t{0}))) {
        return al_cons(al_sym("ok"), lia_cert);
      } else {
        return al_cons(al_sym("kernel-err"), "Internal kernel rejection on LIA certificate");
      }
    } else {
      const auto cc_ints = [&]() -> AlVal {
        if (next_id > int64_t{48}) {
          return nullptr;
        } else {
          return xan_s_cc_relevant_ints(
            buckets,
            al_narrow<std::vector<std::pair<int64_t, int64_t>>>(hyps_tne),
            adj3,
            al_narrow<std::unordered_map<int64_t, AlVal>>(terms)
          );
        }
      }();
      if (al_is_null(cc_ints) || al_is_null(al_tail(cc_ints))) {
        return al_cons(al_sym("unproved"), nullptr);
      } else {
        const auto no_r = xan_s_cc_add_lia_eqs_loop(
          cc_ints,
          all_tids,
          hyps_le,
          hyps_teq,
          terms,
          nl_info,
          adj3,
          nullptr
        );
        if (al_is_null(al_head(no_r))) {
          return al_cons(al_sym("unproved"), nullptr);
        } else {
          const auto adj4 = al_tail(no_r);
          const auto adj5 = xan_s_cc_saturate_buckets(buckets, terms, adj4, int64_t{4});
          const auto cc_hit2 = al_or(
            xan_s_cc_check_tne(hyps_tne, adj5),
            [&]() -> AlVal {
              return xan_s_cc_check_disjoint(all_tids, terms, adj5);
            }
          );
          if (!al_is_null(cc_hit2)) {
            if (al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit2, int64_t{0}))) {
              return al_cons(al_sym("ok"), cc_hit2);
            } else {
              return al_cons(al_sym("kernel-err"), "Internal kernel rejection on NO-CC certificate");
            }
          } else {
            const auto cc_eqs2 = xan_s_cc_collect_int_eqs(all_tids, terms, adj5, nullptr);
            const auto lia_cert2 = al_if(al_is_null(cc_eqs2), [&]() { return nullptr; }, [&]() { return xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs2, nl_info, int64_t{0}); });
            if (al_is_null(lia_cert2)) {
              return al_cons(al_sym("unproved"), nullptr);
            } else if (al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert2, int64_t{0}))) {
              return al_cons(al_sym("ok"), lia_cert2);
            } else {
              return al_cons(al_sym("kernel-err"), "Internal kernel rejection on NO-LIA certificate");
            }
          }
        }
      }
    }
  }
}

/// Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction.
[[nodiscard]] AlVal xan_prove_refutation(auto hyps_le, auto hyps_teq, auto hyps_tne, auto next_id, auto terms) {
  // with-arena
  const auto cert = xan_s_quick_cg(al_narrow<std::vector<AlVal>>(hyps_le));
  if (al_is_null(cert)) {
    return xan_prove_refutation_core(hyps_le, hyps_teq, hyps_tne, next_id, terms);
  } else if (al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cert, int64_t{0}))) {
    return al_cons(al_sym("ok"), cert);
  } else {
    return al_cons(al_sym("kernel-err"), "Internal kernel rejection on direct CG certificate");
  }
}

