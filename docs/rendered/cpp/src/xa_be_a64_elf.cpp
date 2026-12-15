// [Alien pure view (cpp) | 135 fns, 0 structs | 0 effectful]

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
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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

[[nodiscard]] AlVal xa_be_a64_peep_pref_no_touch_p(auto rev_pref, auto rbit, auto bl_use, auto trap_live, auto call_use_m);
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse2_g2(auto ins, auto ins1, auto d_dead1, auto rest, auto flag_m, auto ft_fdead, auto op, auto op1, auto d);
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse2_g3(auto ins, auto ins1, auto d_dead1, auto op, auto op1, auto d);
[[nodiscard]] AlVal xa_be_a64_par_merge_packed_parts(auto code_chunks, auto data_forms, auto bss_size, auto jit_note_p, auto rt_bss_size, auto rt_bss_labels);

/// Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob).
// local
[[nodiscard]] AlVal xa_be_a64_peep_lin_ref(auto lin_tbl, auto bid) {
  if (al_is_map(lin_tbl)) {
    const auto v = al_get(lin_tbl, bid);
    if (al_is_null(v)) {
      return int64_t{0};
    } else {
      return v;
    }
  } else if ((bid >= int64_t{0}) && (bid < al_len(lin_tbl))) {
    const auto v = al_vec_ref(lin_tbl, bid);
    if (v < int64_t{0}) {
      return int64_t{0};
    } else {
      return v;
    }
  } else {
    return int64_t{0};
  }
}

/// Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table.
[[nodiscard]] AlVal xa_be_a64_peep_blk_live_out(auto succ_lbls, auto exit_live, auto ft_p, auto next_bid, auto lbl_m, auto lin_m, auto trap_live, auto call_use_m) {
  const auto m0 = al_if(al_truthy(ft_p), [&]() { return (exit_live | xa_be_a64_peep_lin_ref(lin_m, next_bid)); }, [&]() { return exit_live; });
  if (al_is_null(succ_lbls)) {
    return m0;
  } else {
    const auto l = al_head(succ_lbls);
    const auto tbid = al_get(lbl_m, l);
    if (!al_is_null(tbid)) {
      return (m0 | xa_be_a64_peep_lin_ref(lin_m, tbid));
    } else if (al_truthy(xa_be_a64_peep_noreturn_trap_p(l))) {
      return (m0 | trap_live);
    } else if ((!al_is_null(call_use_m)) && al_has(call_use_m, l)) {
      const auto v = al_get(call_use_m, l);
      return (m0 | (int64_t{536346624} | al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })));
    } else {
      return int64_t{536870911};
    }
  }
}

/// Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap.
[[nodiscard]] AlVal xa_be_a64_peep_live_all29(auto rev_blks, auto lin_m) {
  if (al_is_null(rev_blks)) {
    return lin_m;
  } else {
    return xa_be_a64_peep_live_all29(
      al_tail(rev_blks),
      al_put(lin_m, al_nth(int64_t{0}, al_head(rev_blks)), int64_t{536870911})
    );
  }
}

/// Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps.
// local
[[nodiscard]] AlVal xa_be_a64_peep_live_prep(auto rev_blks, auto lbl_m, auto trap_live, auto call_use_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto bu = al_nth(int64_t{2}, blk);
    const auto nkill = (int64_t{536870911} ^ al_nth(int64_t{3}, blk));
    const auto succ_lbls = al_nth(int64_t{4}, blk);
    const auto exit_live = al_nth(int64_t{5}, blk);
    const auto ft_bid = al_if(al_truthy(al_nth(int64_t{6}, blk)), [&]() { return al_fx_add(bid, int64_t{1}); }, [&]() { return int64_t{-1}; });
    const auto sl = al_if(al_is_null(succ_lbls), [&]() { return nullptr; }, [&]() { return al_head(succ_lbls); });
    const auto tbid0 = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_get(lbl_m, sl); });
    const auto tgt_bid = al_if(al_is_null(tbid0), [&]() { return int64_t{-1}; }, [&]() { return tbid0; });
    const auto const_out = [&]() -> AlVal {
      if (al_is_null(sl) || (!al_is_null(tbid0))) {
        return exit_live;
      } else if (al_truthy(xa_be_a64_peep_noreturn_trap_p(sl))) {
        return (exit_live | trap_live);
      } else if ((!al_is_null(call_use_m)) && al_has(call_use_m, sl)) {
        const auto v = al_get(call_use_m, sl);
        return (exit_live | (int64_t{536346624} | al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })));
      } else {
        return int64_t{536870911};
      }
    }();
    return xa_be_a64_peep_live_prep(
      al_tail(rev_blks),
      lbl_m,
      trap_live,
      call_use_m,
      al_cons(al_list(bid, bu, nkill, ft_bid, tgt_bid, const_out), acc)
    );
  }
}

/// Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_live_sweep_fast(auto lsums, auto lin_m, auto changed) {
  if (al_is_null(lsums)) {
    return al_cons(changed, lin_m);
  } else {
    const auto s = al_head(lsums);
    const auto bid = al_nth(int64_t{0}, s);
    const auto fb = al_nth(int64_t{3}, s);
    const auto tb = al_nth(int64_t{4}, s);
    const auto m0 = al_nth(int64_t{5}, s);
    const auto m1 = [&]() -> AlVal {
      if (fb >= int64_t{0}) {
        const auto v = al_get(lin_m, fb);
        if (al_is_null(v)) {
          return m0;
        } else {
          return (m0 | v);
        }
      } else {
        return m0;
      }
    }();
    const auto lout = [&]() -> AlVal {
      if (tb >= int64_t{0}) {
        const auto v = al_get(lin_m, tb);
        if (al_is_null(v)) {
          return m1;
        } else {
          return (m1 | v);
        }
      } else {
        return m1;
      }
    }();
    const auto nlin = ((lout & al_nth(int64_t{2}, s)) | al_nth(int64_t{1}, s));
    const auto old = al_get(lin_m, bid);
    if ((!al_is_null(old)) && (old == nlin)) {
      return xa_be_a64_peep_live_sweep_fast(al_tail(lsums), lin_m, changed);
    } else {
      return xa_be_a64_peep_live_sweep_fast(al_tail(lsums), al_put(lin_m, bid, nlin), true);
    }
  }
}

/// Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_live_solve_fast(auto lsums, auto rev_blks, auto lin_m, auto iters) {
  if (iters <= int64_t{0}) {
    return xa_be_a64_peep_live_all29(rev_blks, lin_m);
  } else {
    const auto r = xa_be_a64_peep_live_sweep_fast(lsums, lin_m, nullptr);
    if (!al_truthy(al_head(r))) {
      return al_tail(r);
    } else {
      return xa_be_a64_peep_live_solve_fast(
        lsums,
        rev_blks,
        al_tail(r),
        al_fx_sub(iters, int64_t{1})
      );
    }
  }
}

/// Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation.
// local
// !unique: lv: !i64-vec
[[nodiscard]] AlVal xa_be_a64_peep_live_dense(auto cur, auto lsums, std::vector<int64_t> lv, auto nb, auto iters, auto chg) {
  if (al_is_null(cur)) {
    if (!al_truthy(chg)) {
      return lv;
    } else if (iters <= int64_t{1}) {
      return al_i64_vec_make(nb, int64_t{536870911});
    } else {
      return xa_be_a64_peep_live_dense(lsums, lsums, lv, nb, al_fx_sub(iters, int64_t{1}), nullptr);
    }
  } else {
    const auto s = al_head(cur);
    const auto bid = al_nth(int64_t{0}, s);
    const auto fb = al_nth(int64_t{3}, s);
    const auto tb = al_nth(int64_t{4}, s);
    const auto m0 = al_nth(int64_t{5}, s);
    const auto m1 = [&]() -> AlVal {
      if ((fb >= int64_t{0}) && (fb < nb)) {
        const auto v = al_vec_ref(lv, fb);
        if (v < int64_t{0}) {
          return m0;
        } else {
          return (m0 | v);
        }
      } else {
        return m0;
      }
    }();
    const auto lout = [&]() -> AlVal {
      if ((tb >= int64_t{0}) && (tb < nb)) {
        const auto v = al_vec_ref(lv, tb);
        if (v < int64_t{0}) {
          return m1;
        } else {
          return (m1 | v);
        }
      } else {
        return m1;
      }
    }();
    const auto nlin = ((lout & al_nth(int64_t{2}, s)) | al_nth(int64_t{1}, s));
    const auto old = al_vec_ref(lv, bid);
    if (old == nlin) {
      return xa_be_a64_peep_live_dense(al_tail(cur), lsums, lv, nb, iters, chg);
    } else {
      return xa_be_a64_peep_live_dense(
        al_tail(cur),
        lsums,
        al_vec_set(lv, bid, nlin),
        nb,
        iters,
        true
      );
    }
  }
}

/// Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise).
[[nodiscard]] AlVal xa_be_a64_peep_live_solve(auto rev_blks, auto lbl_m, auto lin_m, auto trap_live, auto call_use_m, auto iters) {
  const auto lsums = xa_be_a64_peep_live_prep(rev_blks, lbl_m, trap_live, call_use_m, nullptr);
  const auto nb = al_if(al_is_null(rev_blks), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_head(al_head(rev_blks)), int64_t{1}); });
  if ((nb > int64_t{0}) && (nb <= int64_t{256}) && (al_len(lin_m) == int64_t{0})) {
    if (iters <= int64_t{0}) {
      return al_i64_vec_make(nb, int64_t{536870911});
    } else {
      return xa_be_a64_peep_live_dense(
        lsums,
        lsums,
        al_i64_vec_make(nb, int64_t{-1}),
        nb,
        iters,
        nullptr
      );
    }
  } else {
    return xa_be_a64_peep_live_solve_fast(lsums, rev_blks, lin_m, iters);
  }
}

/// Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross.
[[nodiscard]] AlVal xa_be_a64_peep_retgt_barrier_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`.
[[nodiscard]] AlVal xa_be_a64_peep_fix_lout(auto pref_lout, auto dbit, auto rd2bit, auto acc) {
  if (al_is_null(pref_lout)) {
    return acc;
  } else {
    const auto m = al_head(pref_lout);
    return xa_be_a64_peep_fix_lout(
      al_tail(pref_lout),
      dbit,
      rd2bit,
      al_cons(((m & (int64_t{536870911} ^ dbit)) | rd2bit), acc)
    );
  }
}

/// Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier.
[[nodiscard]] AlVal xa_be_a64_peep_has_retgt_mov_p(auto d, auto out, auto fuel) {
  if (al_is_null(out) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto cand = al_head(out);
    const auto op = al_head(cand);
    if (al_eq(op, al_sym("mov-rr")) && al_equal(al_nth(int64_t{2}, cand), d)) {
      return true;
    } else if (al_truthy(xa_be_a64_peep_retgt_barrier_p(op))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_has_retgt_mov_p(d, al_tail(out), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
/// Returns `(rd2 new-out new-lout)` or nil.
[[nodiscard]] AlVal xa_be_a64_peep_find_retgt_mov(auto d, auto dbit, auto out, auto lout, auto bl_use, auto trap_live, auto call_use_m, auto fuel, auto pref_out, auto pref_lout) {
  if (al_is_null(out) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto cand = al_head(out);
    const auto op = al_head(cand);
    const auto clive = al_head(lout);
    if (al_eq(op, al_sym("mov-rr")) && al_equal(al_nth(int64_t{2}, cand), d)) {
      const auto rd2 = al_nth(int64_t{1}, cand);
      if ((rd2 >= int64_t{0}) &&
        (rd2 <= int64_t{28}) &&
        (!(rd2 == d)) &&
        ((clive & dbit) == int64_t{0}) &&
        al_truthy(xa_be_a64_peep_pref_no_touch_p(
          pref_out,
          xa_be_a64_peep_gbit(rd2),
          bl_use,
          trap_live,
          call_use_m
        ))) {
        const auto rd2bit = xa_be_a64_peep_gbit(rd2);
        const auto nout = xa_obj_wasm_bs(pref_out, al_tail(out));
        const auto nlout = xa_be_a64_peep_fix_lout(pref_lout, dbit, rd2bit, al_tail(lout));
        return al_list(rd2, nout, nlout);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_peep_retgt_barrier_p(op))) {
      return nullptr;
    } else {
      const auto ud = xa_be_a64_peep_live_ud(cand, bl_use, trap_live, call_use_m);
      const auto touch = ((ud & int64_t{536870911}) | al_shr(ud, int64_t{29}));
      if (!((touch & dbit) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_a64_peep_find_retgt_mov(
          d,
          dbit,
          al_tail(out),
          al_tail(lout),
          bl_use,
          trap_live,
          call_use_m,
          al_fx_sub(fuel, int64_t{1}),
          al_cons(cand, pref_out),
          al_cons(clive, pref_lout)
        );
      }
    }
  }
}

/// Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`.
[[nodiscard]] AlVal xa_be_a64_peep_pref_no_touch_p(auto rev_pref, auto rbit, auto bl_use, auto trap_live, auto call_use_m) {
  if (al_is_null(rev_pref)) {
    return true;
  } else {
    const auto ud = xa_be_a64_peep_live_ud(al_head(rev_pref), bl_use, trap_live, call_use_m);
    const auto touch = ((ud & int64_t{536870911}) | al_shr(ud, int64_t{29}));
    if (!((touch & rbit) == int64_t{0})) {
      return nullptr;
    } else {
      return xa_be_a64_peep_pref_no_touch_p(al_tail(rev_pref), rbit, bl_use, trap_live, call_use_m);
    }
  }
}

/// Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_shift_kind(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("ubfm")) && (al_nth(int64_t{4}, ins) == int64_t{63})) {
    return al_cons(al_sym("lsr"), al_nth(int64_t{3}, ins));
  } else if (al_eq(op, al_sym("sbfm")) && (al_nth(int64_t{4}, ins) == int64_t{63})) {
    return al_cons(al_sym("asr"), al_nth(int64_t{3}, ins));
  } else if (al_eq(op, al_sym("ubfm")) &&
    (al_nth(int64_t{3}, ins) >= int64_t{1}) &&
    (al_nth(int64_t{4}, ins) == al_fx_sub(al_nth(int64_t{3}, ins), int64_t{1}))) {
    return al_cons(al_sym("lsl"), al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins)));
  } else {
    return nullptr;
  }
}

/// Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fold_add_mem(auto ins, auto ins1, auto d_dead1) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  const auto imm = al_nth(int64_t{3}, ins);
  const auto op1 = al_head(ins1);
  const auto delta = al_if(al_eq(op, al_sym("sub-i")), [&]() { return al_fx_sub(int64_t{0}, imm); }, [&]() { return imm; });
  if (!((d < int64_t{29}) && (base < int64_t{31}) && al_equal(al_nth(int64_t{2}, ins1), d))) {
    return nullptr;
  } else {
    const auto lwk = xa_be_a64_peep_load_wk(op1);
    if ((!al_is_null(lwk)) && (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
      const auto sum = al_fx_add(delta, al_nth(int64_t{3}, ins1));
      const auto sc = xa_be_a64_wk_scale(lwk);
      if ((sum >= int64_t{0}) &&
        (sum <= al_fx_mul(int64_t{4095}, sc)) &&
        (al_mod(sum, sc) == int64_t{0})) {
        return al_list(xa_be_a64_ld_scaled_op(lwk), al_nth(int64_t{1}, ins1), base, sum);
      } else if ((sum >= int64_t{-256}) && (sum <= int64_t{255})) {
        return al_list(xa_be_a64_ld_unscaled_op(lwk), al_nth(int64_t{1}, ins1), base, sum);
      } else {
        return nullptr;
      }
    } else {
      const auto swk = [&]() -> AlVal {
        const auto xar_case_k = op1;
        if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x"))) {
          return al_sym("x");
        } else if (al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w"))) {
          return al_sym("w");
        } else if (al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h"))) {
          return al_sym("h");
        } else if (al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
          return al_sym("b");
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(swk)) && al_truthy(d_dead1) && (!(al_equal(al_nth(int64_t{1}, ins1), d)))) {
        const auto sum = al_fx_add(delta, al_nth(int64_t{3}, ins1));
        const auto sc = xa_be_a64_wk_scale(swk);
        if ((sum >= int64_t{0}) &&
          (sum <= al_fx_mul(int64_t{4095}, sc)) &&
          (al_mod(sum, sc) == int64_t{0})) {
          return al_list(xa_be_a64_st_scaled_op(swk), al_nth(int64_t{1}, ins1), base, sum);
        } else if ((sum >= int64_t{-256}) && (sum <= int64_t{255})) {
          return al_list(xa_be_a64_st_unscaled_op(swk), al_nth(int64_t{1}, ins1), base, sum);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
/// `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
[[nodiscard]] AlVal xa_be_a64_peep_c_free_cc_p(auto cc) {
  const auto code = xa_be_a64_cc_code(cc);
  return (!((code == int64_t{2}) ||
    (code == int64_t{3}) ||
    (code == int64_t{8}) ||
    (code == int64_t{9})));
}

/// Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
/// next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
/// (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
[[nodiscard]] AlVal xa_be_a64_peep_c_free_readers_p(auto rest, auto flag_m, auto ft_fdead, auto fuel) {
  if (al_is_null(rest)) {
    return ft_fdead;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op))) {
      return true;
    } else if (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("bcond-far"))) {
      if (al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(int64_t{1}, ins))) &&
        ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))))) ||
          ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{2}, ins))))) {
        return xa_be_a64_peep_c_free_readers_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("cset"))) {
      if (al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(int64_t{2}, ins)))) {
        return xa_be_a64_peep_c_free_readers_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("csel")) ||
      al_eq(op, al_sym("csinc")) ||
      al_eq(op, al_sym("csinv")) ||
      al_eq(op, al_sym("csneg"))) {
      if (al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(int64_t{4}, ins)))) {
        return xa_be_a64_peep_c_free_readers_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("ccmp-i"))) {
      return xa_be_a64_peep_c_free_cc_p(al_nth(int64_t{4}, ins));
    } else if (al_truthy(xa_be_a64_peep_flag_reader_p(op))) {
      return nullptr;
    } else if (al_eq(op, al_sym("b"))) {
      return ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{1}, ins)));
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      if ((!al_is_null(flag_m)) &&
        ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))))) ||
          al_has(flag_m, al_nth(int64_t{2}, ins)))) {
        return xa_be_a64_peep_c_free_readers_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      if ((!al_is_null(flag_m)) &&
        ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{3}, ins))))) ||
          al_has(flag_m, al_nth(int64_t{3}, ins)))) {
        return xa_be_a64_peep_c_free_readers_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("b-far")) || al_eq(op, al_sym("br")) || al_eq(op, al_sym("lbl"))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_c_free_readers_p(
        al_tail(rest),
        flag_m,
        ft_fdead,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
/// (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse2(auto ins, auto ins1, auto d_dead1, auto rest, auto flag_m, auto ft_fdead) {
  const auto op = al_head(ins);
  const auto op1 = al_head(ins1);
  const auto d = al_nth(int64_t{1}, ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz"))) {
    const auto imm = al_nth(int64_t{2}, ins);
    const auto hw = al_nth(int64_t{3}, ins);
    if ((hw == int64_t{0}) && al_truthy(d_dead1) && (imm == int64_t{0})) {
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("str-x")) || al_equal(xar_case_k_2, al_sym("stur-x")) || al_equal(xar_case_k_2, al_sym("str-w")) || al_equal(xar_case_k_2, al_sym("stur-w")) || al_equal(xar_case_k_2, al_sym("str-h")) || al_equal(xar_case_k_2, al_sym("stur-h")) || al_equal(xar_case_k_2, al_sym("str-b")) || al_equal(xar_case_k_2, al_sym("stur-b"))) {
        if ((al_nth(int64_t{1}, ins1) == d) && (!(al_nth(int64_t{2}, ins1) == d))) {
          return al_list(op1, int64_t{31}, al_nth(int64_t{2}, ins1), al_nth(int64_t{3}, ins1));
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("str-rx")) || al_equal(xar_case_k_2, al_sym("str-rw")) || al_equal(xar_case_k_2, al_sym("str-rh")) || al_equal(xar_case_k_2, al_sym("str-rb"))) {
        if ((al_nth(int64_t{1}, ins1) == d) &&
          (!(al_nth(int64_t{2}, ins1) == d)) &&
          (!(al_nth(int64_t{3}, ins1) == d))) {
          return al_list(
            op1,
            int64_t{31},
            al_nth(int64_t{2}, ins1),
            al_nth(int64_t{3}, ins1),
            al_nth(int64_t{4}, ins1)
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("stp-off"))) {
        if ((!(al_nth(int64_t{3}, ins1) == d)) &&
          ((al_nth(int64_t{1}, ins1) == d) || (al_nth(int64_t{2}, ins1) == d))) {
          return al_list(
            al_sym("stp-off"),
            al_if((al_nth(int64_t{1}, ins1) == d), [&]() { return int64_t{31}; }, [&]() { return al_nth(int64_t{1}, ins1); }),
            al_if((al_nth(int64_t{2}, ins1) == d), [&]() { return int64_t{31}; }, [&]() { return al_nth(int64_t{2}, ins1); }),
            al_nth(int64_t{3}, ins1),
            al_nth(int64_t{4}, ins1)
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("cmp-r"))) {
        if ((al_nth(int64_t{2}, ins1) == d) &&
          (!(al_nth(int64_t{1}, ins1) == d)) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31})) {
          return al_list(al_sym("cmp-i"), al_nth(int64_t{1}, ins1), int64_t{0});
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if (!(dst < int64_t{31})) {
          return nullptr;
        } else if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
          return al_list(al_sym("mov-rr"), dst, b);
        } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
          return al_list(al_sym("mov-rr"), dst, a);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("sub-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if ((dst < int64_t{31}) && (b == d) && (!(a == d)) && (a < int64_t{31})) {
          return al_list(al_sym("mov-rr"), dst, a);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if ((hw == int64_t{0}) && (imm <= int64_t{4095})) {
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("cmp-r"))) {
        if (al_truthy(d_dead1) &&
          (al_nth(int64_t{2}, ins1) == d) &&
          (!(al_nth(int64_t{1}, ins1) == d)) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31})) {
          return al_list(al_sym("cmp-i"), al_nth(int64_t{1}, ins1), imm);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if ((!(dst < int64_t{31})) || (!(al_truthy(d_dead1) || al_equal(dst, d)))) {
          return nullptr;
        } else if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
          if (imm == int64_t{0}) {
            return al_list(al_sym("mov-rr"), dst, b);
          } else {
            return al_list(al_sym("add-i"), dst, b, imm);
          }
        } else if ((b == d) && (!(a == d)) && (a < int64_t{31})) {
          if (imm == int64_t{0}) {
            return al_list(al_sym("mov-rr"), dst, a);
          } else {
            return al_list(al_sym("add-i"), dst, a, imm);
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("sub-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if ((dst < int64_t{31}) &&
          (al_truthy(d_dead1) || al_equal(dst, d)) &&
          al_equal(b, d) &&
          (!(al_equal(a, d))) &&
          (a < int64_t{31})) {
          if (imm == int64_t{0}) {
            return al_list(al_sym("mov-rr"), dst, a);
          } else {
            return al_list(al_sym("sub-i"), dst, a, imm);
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (((hw == int64_t{0}) && (imm > int64_t{4095}) && ((imm & int64_t{4095}) == int64_t{0})) ||
      ((hw == int64_t{1}) && (imm >= int64_t{1}) && (imm <= int64_t{255}))) {
      const auto sh12 = al_if((hw == int64_t{0}), [&]() { return al_shr(imm, int64_t{12}); }, [&]() { return al_shl(imm, int64_t{4}); });
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("cmp-r"))) {
        if (al_truthy(d_dead1) &&
          (al_nth(int64_t{2}, ins1) == d) &&
          (!(al_nth(int64_t{1}, ins1) == d)) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31})) {
          return al_list(al_sym("cmp-i12"), al_nth(int64_t{1}, ins1), sh12);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if (!((dst < int64_t{31}) && (al_truthy(d_dead1) || (dst == d)))) {
          return nullptr;
        } else if ((a == d) && (!(b == d)) && (b < int64_t{31})) {
          return al_list(al_sym("add-i12"), dst, b, sh12);
        } else if ((b == d) && (!(a == d)) && (a < int64_t{31})) {
          return al_list(al_sym("add-i12"), dst, a, sh12);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("sub-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if ((dst < int64_t{31}) &&
          (al_truthy(d_dead1) || (dst == d)) &&
          (b == d) &&
          (!(a == d)) &&
          (a < int64_t{31})) {
          return al_list(al_sym("sub-i12"), dst, a, sh12);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("movn"))) {
    const auto imm = al_nth(int64_t{2}, ins);
    const auto hw = al_nth(int64_t{3}, ins);
    if (!(hw == int64_t{0})) {
      return nullptr;
    } else if ((imm == int64_t{0}) &&
      al_eq(op1, al_sym("eor-r")) &&
      (al_truthy(d_dead1) || (al_nth(int64_t{1}, ins1) == d))) {
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      if ((a == d) && (!(b == d)) && (b < int64_t{31})) {
        return al_list(al_sym("mvn-r"), dst, b);
      } else if ((b == d) && (!(a == d)) && (a < int64_t{31})) {
        return al_list(al_sym("mvn-r"), dst, a);
      } else {
        return nullptr;
      }
    } else if ((imm >= int64_t{0}) && (imm <= int64_t{4094})) {
      const auto k = al_fx_add(imm, int64_t{1});
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("cmp-r"))) {
        if (al_truthy(d_dead1) &&
          (al_nth(int64_t{2}, ins1) == d) &&
          (!(al_nth(int64_t{1}, ins1) == d)) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31})) {
          return al_list(al_sym("cmn-i"), al_nth(int64_t{1}, ins1), k);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if (!((dst < int64_t{31}) && (al_truthy(d_dead1) || (dst == d)))) {
          return nullptr;
        } else if ((a == d) && (!(b == d)) && (b < int64_t{31})) {
          return al_list(al_sym("sub-i"), dst, b, k);
        } else if ((b == d) && (!(a == d)) && (a < int64_t{31})) {
          return al_list(al_sym("sub-i"), dst, a, k);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("sub-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if ((dst < int64_t{31}) &&
          (al_truthy(d_dead1) || (dst == d)) &&
          (b == d) &&
          (!(a == d)) &&
          (a < int64_t{31})) {
          return al_list(al_sym("add-i"), dst, a, k);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    const auto cc = al_nth(int64_t{2}, ins);
    if (xa_be_a64_cc_code(cc) >= int64_t{14}) {
      return nullptr;
    } else {
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("cbz")) || al_equal(xar_case_k_2, al_sym("cbnz"))) {
        if (al_truthy(d_dead1) && al_equal(al_nth(int64_t{1}, ins1), d)) {
          return al_list(
            al_sym("bcond"),
            al_if(al_eq(op1, al_sym("cbz")), [&]() { return xa_be_a64_invert_cc(cc); }, [&]() { return cc; }),
            al_nth(int64_t{2}, ins1)
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-r"))) {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if (!(al_truthy(d_dead1) || al_equal(dst, d))) {
          return nullptr;
        } else if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
          return al_list(al_sym("csinc"), dst, b, b, xa_be_a64_invert_cc(cc));
        } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
          return al_list(al_sym("csinc"), dst, a, a, xa_be_a64_invert_cc(cc));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return xa_be_a64_peep_bwd_fuse2_g2(ins, ins1, d_dead1, rest, flag_m, ft_fdead, op, op1, d);
  }
}

/// Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse2_g2(auto ins, auto ins1, auto d_dead1, auto rest, auto flag_m, auto ft_fdead, auto op, auto op1, auto d) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("neg-r"))) {
    if (al_eq(op1, al_sym("csel")) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
      return xa_be_a64_peep_fold_csel_op(ins, ins1);
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("mvn-r"))) {
    const auto s = al_nth(int64_t{2}, ins);
    if (al_eq(op1, al_sym("and-r")) &&
      (s < int64_t{31}) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
        return al_list(al_sym("bic-r"), dst, b, s);
      } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(al_sym("bic-r"), dst, a, s);
      } else {
        return nullptr;
      }
    } else if (al_eq(op1, al_sym("csel")) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
      return xa_be_a64_peep_fold_csel_op(ins, ins1);
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i"))) {
    const auto cf = [&]() -> AlVal {
      if (al_eq(op, al_sym("add-i")) &&
        al_eq(op1, al_sym("csel")) &&
        (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
        return xa_be_a64_peep_fold_csel_op(ins, ins1);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(cf)) {
      return cf;
    } else {
      return xa_be_a64_peep_bwd_fold_add_mem(ins, ins1, d_dead1);
    }
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("add-r-lsl"))) {
    const auto rn = al_nth(int64_t{2}, ins);
    const auto rm = al_nth(int64_t{3}, ins);
    const auto sh = al_if(al_eq(op, al_sym("add-r-lsl")), [&]() { return al_nth(int64_t{4}, ins); }, [&]() { return int64_t{0}; });
    if (!((rn < int64_t{31}) &&
      (rm < int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins1), d) &&
      al_equal(al_nth(int64_t{3}, ins1), int64_t{0}))) {
      return nullptr;
    } else {
      const auto li = xa_be_a64_peep_load_rx_info(op1);
      if ((!al_is_null(li)) &&
        al_truthy(al_if(al_truthy(xa_be_a64_peep_fp_rx_op_p(al_head(li))), [&]() { return d_dead1; }, [&]() { return al_or(d_dead1, [&]() -> AlVal { return al_equal(al_nth(int64_t{1}, ins1), d); }); }))) {
        if (sh == int64_t{0}) {
          return al_list(al_head(li), al_nth(int64_t{1}, ins1), rn, rm, int64_t{0});
        } else if ((al_tail(li) > int64_t{0}) && (sh == al_tail(li))) {
          return al_list(al_head(li), al_nth(int64_t{1}, ins1), rn, rm, int64_t{1});
        } else {
          return nullptr;
        }
      } else {
        const auto si = xa_be_a64_peep_store_rx_info(op1);
        if ((!al_is_null(si)) &&
          al_truthy(d_dead1) &&
          (al_truthy(xa_be_a64_peep_fp_rx_op_p(al_head(si))) ||
            (!(al_equal(al_nth(int64_t{1}, ins1), d))))) {
          if (sh == int64_t{0}) {
            return al_list(al_head(si), al_nth(int64_t{1}, ins1), rn, rm, int64_t{0});
          } else if ((al_tail(si) > int64_t{0}) && (sh == al_tail(si))) {
            return al_list(al_head(si), al_nth(int64_t{1}, ins1), rn, rm, int64_t{1});
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0"))) {
    const auto rn = al_nth(int64_t{2}, ins);
    const auto immr = al_nth(int64_t{3}, ins);
    const auto imms = al_nth(int64_t{4}, ins);
    if (!(rn < int64_t{31})) {
      return nullptr;
    } else {
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("cbz")) || al_equal(xar_case_k_2, al_sym("cbnz"))) {
        if (al_eq(op, al_sym("and-bm")) &&
          (imms == int64_t{0}) &&
          al_truthy(d_dead1) &&
          al_equal(al_nth(int64_t{1}, ins1), d)) {
          return al_list(
            (al_eq(op1, al_sym("cbz")) ? al_sym("tbz") : al_sym("tbnz")),
            rn,
            (al_fx_sub(int64_t{64}, immr) & int64_t{63}),
            al_nth(int64_t{2}, ins1)
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("cmp-i"))) {
        if (al_truthy(d_dead1) &&
          al_equal(al_nth(int64_t{1}, ins1), d) &&
          al_equal(al_nth(int64_t{2}, ins1), int64_t{0}) &&
          al_truthy(xa_be_a64_peep_c_free_readers_p(rest, flag_m, ft_fdead, int64_t{16}))) {
          return al_list(
            (al_eq(op, al_sym("and-bm")) ? al_sym("tst-bm") : al_sym("tst-bm0")),
            rn,
            immr,
            imms
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("ubfm"))) {
        if (al_eq(op, al_sym("and-bm")) &&
          al_equal(al_nth(int64_t{2}, ins1), d) &&
          al_equal(al_nth(int64_t{4}, ins1), int64_t{63}) &&
          (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
          const auto r = (al_fx_sub(int64_t{64}, immr) & int64_t{63});
          const auto w = al_fx_add(imms, int64_t{1});
          const auto sh = al_nth(int64_t{3}, ins1);
          if ((al_fx_add(r, w) <= int64_t{64}) && (r <= sh) && (sh < al_fx_add(r, w))) {
            return al_list(
              al_sym("ubfm"),
              al_nth(int64_t{1}, ins1),
              rn,
              sh,
              al_fx_sub(al_fx_add(r, w), int64_t{1})
            );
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
  } else if (al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    const auto sk = xa_be_a64_peep_shift_kind(ins);
    const auto rn = al_nth(int64_t{2}, ins);
    if (al_is_null(sk) || (!(rn < int64_t{31}))) {
      return nullptr;
    } else if ((al_eq(al_head(sk), al_sym("lsr")) || al_eq(al_head(sk), al_sym("asr"))) &&
      al_eq(op1, al_sym("and-bm")) &&
      al_equal(al_nth(int64_t{2}, ins1), d) &&
      al_equal(al_nth(int64_t{3}, ins1), int64_t{0}) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d)) &&
      (al_fx_add(al_tail(sk), al_nth(int64_t{4}, ins1)) <= int64_t{63})) {
      return al_list(
        al_sym("ubfm"),
        al_nth(int64_t{1}, ins1),
        rn,
        al_tail(sk),
        al_fx_add(al_tail(sk), al_nth(int64_t{4}, ins1))
      );
    } else if (al_eq(al_head(sk), al_sym("lsl")) &&
      (al_eq(op1, al_sym("sbfm")) || al_eq(op1, al_sym("ubfm"))) &&
      al_equal(al_nth(int64_t{2}, ins1), d) &&
      al_equal(al_nth(int64_t{4}, ins1), int64_t{63}) &&
      (al_nth(int64_t{3}, ins1) >= al_tail(sk)) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
      return al_list(
        op1,
        al_nth(int64_t{1}, ins1),
        rn,
        al_fx_sub(al_nth(int64_t{3}, ins1), al_tail(sk)),
        al_fx_sub(int64_t{63}, al_tail(sk))
      );
    } else if (al_eq(al_head(sk), al_sym("asr")) &&
      al_eq(op1, al_sym("sbfm")) &&
      al_equal(al_nth(int64_t{2}, ins1), d) &&
      al_equal(al_nth(int64_t{3}, ins1), int64_t{0}) &&
      (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d)) &&
      (al_fx_add(al_tail(sk), al_nth(int64_t{4}, ins1)) <= int64_t{63})) {
      return al_list(
        al_sym("sbfm"),
        al_nth(int64_t{1}, ins1),
        rn,
        al_tail(sk),
        al_fx_add(al_tail(sk), al_nth(int64_t{4}, ins1))
      );
    } else if (al_eq(op1, al_sym("cmp-r")) &&
      al_truthy(d_dead1) &&
      al_equal(al_nth(int64_t{2}, ins1), d) &&
      (!(al_equal(al_nth(int64_t{1}, ins1), d))) &&
      (al_nth(int64_t{1}, ins1) < int64_t{31})) {
      return al_list(
        [&]() -> AlVal {
          const auto xar_case_k_2 = al_head(sk);
          if (al_equal(xar_case_k_2, al_sym("lsl"))) {
            return al_sym("cmp-r-lsl");
          } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
            return al_sym("cmp-r-lsr");
          } else {
            return al_sym("cmp-r-asr");
          }
        }(),
        al_nth(int64_t{1}, ins1),
        rn,
        al_tail(sk)
      );
    } else if (al_eq(op1, al_sym("tst-r")) && al_truthy(d_dead1)) {
      const auto a = al_nth(int64_t{1}, ins1);
      const auto b = al_nth(int64_t{2}, ins1);
      const auto top = [&]() -> AlVal {
        const auto xar_case_k_2 = al_head(sk);
        if (al_equal(xar_case_k_2, al_sym("lsl"))) {
          return al_sym("tst-r-lsl");
        } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
          return al_sym("tst-r-lsr");
        } else {
          return al_sym("tst-r-asr");
        }
      }();
      if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(top, a, rn, al_tail(sk));
      } else if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
        return al_list(top, b, rn, al_tail(sk));
      } else {
        return nullptr;
      }
    } else {
      const auto mop = xa_be_a64_peep_sh_op(op1, al_head(sk));
      if (al_is_null(mop) || (!(al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d)))) {
        return nullptr;
      } else {
        const auto dst = al_nth(int64_t{1}, ins1);
        const auto a = al_nth(int64_t{2}, ins1);
        const auto b = al_nth(int64_t{3}, ins1);
        if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
          return al_list(mop, dst, a, rn, al_tail(sk));
        } else if ((!(al_eq(op1, al_sym("sub-r")))) &&
          al_equal(a, d) &&
          (!(al_equal(b, d))) &&
          (b < int64_t{31})) {
          return al_list(mop, dst, b, rn, al_tail(sk));
        } else {
          return nullptr;
        }
      }
    }
  } else {
    return xa_be_a64_peep_bwd_fuse2_g3(ins, ins1, d_dead1, op, op1, d);
  }
}

/// Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse2_g3(auto ins, auto ins1, auto d_dead1, auto op, auto op1, auto d) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mul"))) {
    if (!(al_truthy(d_dead1) ||
      ((al_eq(op1, al_sym("add-r")) || al_eq(op1, al_sym("sub-r"))) &&
        al_equal(al_nth(int64_t{1}, ins1), d)))) {
      return nullptr;
    } else if (al_eq(op1, al_sym("add-r"))) {
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
        return al_list(al_sym("madd"), dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), b);
      } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(al_sym("madd"), dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), a);
      } else {
        return nullptr;
      }
    } else if (al_eq(op1, al_sym("sub-r"))) {
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(al_sym("msub"), dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), a);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
    const auto lbl = al_nth(int64_t{2}, ins);
    if (!al_truthy(xa_be_a64_peep_aligned8_lbl_p(lbl))) {
      return nullptr;
    } else {
      const auto xar_case_k_2 = op1;
      if (al_equal(xar_case_k_2, al_sym("ldr-x")) || al_equal(xar_case_k_2, al_sym("ldur-x"))) {
        if (al_equal(al_nth(int64_t{2}, ins1), d) &&
          al_equal(al_nth(int64_t{3}, ins1), int64_t{0}) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31}) &&
          (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
          return al_list(al_sym("adr-ldr-x"), al_nth(int64_t{1}, ins1), lbl);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("str-x")) || al_equal(xar_case_k_2, al_sym("stur-x"))) {
        if (al_truthy(d_dead1) &&
          al_equal(al_nth(int64_t{2}, ins1), d) &&
          al_equal(al_nth(int64_t{3}, ins1), int64_t{0}) &&
          (!(al_equal(al_nth(int64_t{1}, ins1), d)))) {
          return al_list(al_sym("adr-str-x"), al_nth(int64_t{1}, ins1), d, lbl);
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k_2, al_sym("add-i"))) {
        if (al_equal(al_nth(int64_t{2}, ins1), d) &&
          (al_nth(int64_t{1}, ins1) < int64_t{31}) &&
          (al_nth(int64_t{3}, ins1) >= int64_t{0}) &&
          (al_nth(int64_t{3}, ins1) <= int64_t{7}) &&
          (al_truthy(d_dead1) || al_equal(al_nth(int64_t{1}, ins1), d))) {
          return al_list(al_sym("adr-lbl-add"), al_nth(int64_t{1}, ins1), lbl, al_nth(int64_t{3}, ins1));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
/// `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
// local
[[nodiscard]] AlVal xa_be_a64_peep_flags_dead_blk_ft_p(auto rest, auto flag_m, auto ft_fdead, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(rest)) {
    return ft_fdead;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op))) {
      return true;
    } else if (al_truthy(xa_be_a64_peep_flag_reader_p(op))) {
      return nullptr;
    } else if (al_eq(op, al_sym("b"))) {
      return ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{1}, ins))));
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, tgt))) {
        return xa_be_a64_peep_flags_dead_blk_ft_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto tgt = al_nth(int64_t{3}, ins);
      if ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, tgt))) {
        return xa_be_a64_peep_flags_dead_blk_ft_p(
          al_tail(rest),
          flag_m,
          ft_fdead,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("lbl")) || al_eq(op, al_sym("b-far")) || al_eq(op, al_sym("br"))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_flags_dead_blk_ft_p(
        al_tail(rest),
        flag_m,
        ft_fdead,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
/// Returns `(fused-ins tail-out tail-lout)` or nil.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse_cset_cmp(auto ins, auto out, auto lout, auto flag_m, auto ft_fdead) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto cc = al_nth(int64_t{2}, ins);
  if ((r < int64_t{0}) ||
    (r > int64_t{25}) ||
    (xa_be_a64_cc_code(cc) >= int64_t{14}) ||
    (!(al_is_pair(out) && al_is_pair(al_tail(out))))) {
    return nullptr;
  } else {
    const auto o0 = al_head(out);
    const auto o1 = al_head(al_tail(out));
    const auto rbit = xa_be_a64_peep_gbit(r);
    if (al_eq(al_head(o0), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, o0), r) &&
      al_equal(al_nth(int64_t{2}, o0), int64_t{0}) &&
      (al_eq(al_head(o1), al_sym("csel")) ||
        al_eq(al_head(o1), al_sym("csinc")) ||
        al_eq(al_head(o1), al_sym("csinv")) ||
        al_eq(al_head(o1), al_sym("csneg"))) &&
      (al_equal(al_nth(int64_t{4}, o1), "ne") || al_equal(al_nth(int64_t{4}, o1), "eq")) &&
      (!(al_equal(al_nth(int64_t{2}, o1), r))) &&
      (!(al_equal(al_nth(int64_t{3}, o1), r)))) {
      const auto live_aft = al_head(al_tail(lout));
      const auto tail_out = al_tail(al_tail(out));
      const auto tail_lout = al_tail(al_tail(lout));
      if ((al_equal(al_nth(int64_t{1}, o1), r) || ((live_aft & rbit) == int64_t{0})) &&
        al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, int64_t{16}))) {
        const auto eff_cc = al_if(al_equal(al_nth(int64_t{4}, o1), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
        return al_list(
          al_list(
            al_head(o1),
            al_nth(int64_t{1}, o1),
            al_nth(int64_t{2}, o1),
            al_nth(int64_t{3}, o1),
            eff_cc
          ),
          tail_out,
          tail_lout
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(al_head(o0), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, o0), r) &&
      al_equal(al_nth(int64_t{2}, o0), int64_t{0}) &&
      al_eq(al_head(o1), al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, o1), "ne") || al_equal(al_nth(int64_t{1}, o1), "eq"))) {
      const auto live_aft = al_head(al_tail(lout));
      const auto tail_out = al_tail(al_tail(out));
      const auto tail_lout = al_tail(al_tail(lout));
      const auto tgt = al_nth(int64_t{2}, o1);
      if (((live_aft & rbit) == int64_t{0}) &&
        al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, int64_t{16})) &&
        ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt))) {
        const auto eff_cc = al_if(al_equal(al_nth(int64_t{1}, o1), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
        return al_list(al_list(al_sym("bcond"), eff_cc, tgt), tail_out, tail_lout);
      } else {
        return nullptr;
      }
    } else if (al_eq(al_head(o0), al_sym("neg-r")) &&
      al_is_pair(al_tail(al_tail(out))) &&
      al_truthy([&]() -> AlVal {
        const auto o2 = al_head(al_tail(al_tail(out)));
        return (al_eq(al_head(o1), al_sym("cmp-i")) &&
          al_equal(al_nth(int64_t{1}, o1), r) &&
          al_equal(al_nth(int64_t{2}, o1), int64_t{0}) &&
          al_eq(al_head(o2), al_sym("csel")) &&
          (al_equal(al_nth(int64_t{4}, o2), "ne") || al_equal(al_nth(int64_t{4}, o2), "eq")));
      }())) {
      const auto treg = al_nth(int64_t{1}, o0);
      const auto sreg = al_nth(int64_t{2}, o0);
      const auto o2 = al_head(al_tail(al_tail(out)));
      const auto dst = al_nth(int64_t{1}, o2);
      const auto a = al_nth(int64_t{2}, o2);
      const auto b = al_nth(int64_t{3}, o2);
      const auto c2 = al_nth(int64_t{4}, o2);
      const auto live_aft = al_head(al_tail(al_tail(lout)));
      const auto tail_out = al_tail(al_tail(al_tail(out)));
      const auto tail_lout = al_tail(al_tail(al_tail(lout)));
      if ((treg >= int64_t{0}) &&
        (treg <= int64_t{25}) &&
        (!(al_equal(treg, r))) &&
        (!(al_equal(sreg, r))) &&
        (!(al_equal(treg, sreg))) &&
        (sreg < int64_t{31}) &&
        (al_equal(dst, r) || ((live_aft & rbit) == int64_t{0})) &&
        (al_equal(dst, treg) || ((live_aft & xa_be_a64_peep_gbit(treg)) == int64_t{0})) &&
        al_truthy(xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, int64_t{16}))) {
        const auto eff_cc = al_if(al_equal(c2, "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
        if (al_equal(a, treg) && al_equal(b, sreg)) {
          return al_list(
            al_list(al_sym("csneg"), dst, sreg, sreg, xa_be_a64_invert_cc(eff_cc)),
            tail_out,
            tail_lout
          );
        } else if (al_equal(a, sreg) && al_equal(b, treg)) {
          return al_list(al_list(al_sym("csneg"), dst, sreg, sreg, eff_cc), tail_out, tail_lout);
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
}

/// Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink.
[[nodiscard]] AlVal xa_be_a64_peep_pure_cmp_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1.
[[nodiscard]] AlVal xa_be_a64_peep_zload_top(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb"))) {
    return int64_t{7};
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh"))) {
    return int64_t{15};
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-rw"))) {
    return int64_t{31};
  } else {
    return int64_t{-1};
  }
}

/// Fold an address add across one independent ordinary load without changing memory order.
/// The load must neither consume the address temporary nor overwrite either component of the address.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fold_addr_middle(auto ins, auto mid, auto mem, auto laft) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto rm = al_nth(int64_t{3}, ins);
  const auto op = al_head(mid);
  if ((d >= int64_t{0}) &&
    (d <= int64_t{25}) &&
    ((!al_is_null(xa_be_a64_peep_load_wk(op))) ||
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
          return true;
        } else {
          return nullptr;
        }
      }())) &&
    (!(al_equal(al_nth(int64_t{1}, mid), rn))) &&
    (!(al_equal(al_nth(int64_t{1}, mid), rm))) &&
    (!(al_equal(al_nth(int64_t{1}, mid), d))) &&
    (!(al_equal(al_nth(int64_t{2}, mid), d))) &&
    ((!al_is_null(xa_be_a64_peep_load_wk(op))) || (!(al_equal(al_nth(int64_t{3}, mid), d)))) &&
    al_is_pair(al_tail(al_tail(mem))) &&
    al_equal(al_nth(int64_t{2}, mem), d)) {
    return xa_be_a64_peep_bwd_fuse2(
      ins,
      mem,
      ((laft & xa_be_a64_peep_gbit(d)) == int64_t{0}),
      nullptr,
      nullptr,
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
/// Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_fuse3(auto ins, auto out, auto lout, auto flag_m, auto ft_fdead) {
  if (!(al_is_pair(out) && al_is_pair(al_tail(out)))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto o0 = al_head(out);
    const auto o1 = al_head(al_tail(out));
    const auto tail_out = al_tail(al_tail(out));
    const auto tail_lout = al_tail(al_tail(lout));
    if (al_eq(op, al_sym("add-r")) || al_eq(op, al_sym("add-r-lsl"))) {
      const auto laft = al_head(al_tail(lout));
      const auto fused = xa_be_a64_peep_bwd_fold_addr_middle(ins, o0, o1, laft);
      if (al_is_null(fused)) {
        return nullptr;
      } else {
        return al_list(al_sym("addr"), o0, fused, tail_out, tail_lout, laft);
      }
    } else if ((al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) &&
      al_eq(al_head(o0), al_sym("cmp-r")) &&
      al_eq(al_head(o1), al_sym("bcond"))) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto rn = al_nth(int64_t{2}, ins);
      const auto sk = xa_be_a64_peep_shift_kind(ins);
      const auto b = al_nth(int64_t{2}, o0);
      const auto cc = al_nth(int64_t{1}, o1);
      const auto tgt = al_nth(int64_t{2}, o1);
      const auto sw = xa_be_a64_swap_cc(cc);
      if ((!al_is_null(sk)) &&
        (!al_is_null(sw)) &&
        (d >= int64_t{0}) &&
        (d <= int64_t{25}) &&
        (rn < int64_t{31}) &&
        al_equal(al_nth(int64_t{1}, o0), d) &&
        (!(al_equal(b, d))) &&
        (b < int64_t{31}) &&
        ((al_head(lout) & xa_be_a64_peep_gbit(d)) == int64_t{0}) &&
        al_truthy(al_if(al_is_null(tail_out), [&]() { return ft_fdead; }, [&]() { return xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, int64_t{16}); })) &&
        ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt))) {
        const auto cop = [&]() -> AlVal {
          const auto xar_case_k = al_head(sk);
          if (al_equal(xar_case_k, al_sym("lsl"))) {
            return al_sym("cmp-r-lsl");
          } else if (al_equal(xar_case_k, al_sym("lsr"))) {
            return al_sym("cmp-r-lsr");
          } else {
            return al_sym("cmp-r-asr");
          }
        }();
        return al_list(
          al_sym("shcmp"),
          al_list(cop, b, rn, al_tail(sk)),
          al_list(al_sym("bcond"), sw, tgt),
          tail_out,
          tail_lout,
          al_head(al_tail(lout))
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("mul"))) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto rn = al_nth(int64_t{2}, ins);
      const auto rm = al_nth(int64_t{3}, ins);
      const auto op1 = al_head(o1);
      const auto laft = al_head(al_tail(lout));
      if ((d >= int64_t{0}) &&
        (d <= int64_t{25}) &&
        (rn < int64_t{31}) &&
        (rm < int64_t{31}) &&
        (al_eq(op1, al_sym("add-r")) || al_eq(op1, al_sym("sub-r"))) &&
        al_truthy(xa_be_a64_peep_pure_reg_mid_p(o0)) &&
        al_truthy([&]() -> AlVal {
          const auto md = al_nth(int64_t{1}, o0);
          return ((!(al_equal(md, d))) &&
            (!(al_equal(md, rn))) &&
            (!(al_equal(md, rm))) &&
            (!(al_truthy(xa_be_a64_peep_mid_reads_p(o0, d)))));
        }()) &&
        (al_equal(al_nth(int64_t{1}, o1), d) || ((laft & xa_be_a64_peep_gbit(d)) == int64_t{0}))) {
        const auto fused = xa_be_a64_peep_bwd_fuse2(
          ins,
          o1,
          ((laft & xa_be_a64_peep_gbit(d)) == int64_t{0}),
          nullptr,
          nullptr,
          nullptr
        );
        if (al_is_null(fused)) {
          return nullptr;
        } else {
          return al_list(al_sym("madd"), o0, fused, tail_out, tail_lout, laft);
        }
      } else {
        return nullptr;
      }
    } else if ((xa_be_a64_peep_zload_top(op) >= int64_t{0}) &&
      al_eq(al_head(o0), al_sym("ubfm")) &&
      (al_eq(al_head(o1), al_sym("cmp-i")) || al_eq(al_head(o1), al_sym("sub-i")))) {
      const auto ztop = xa_be_a64_peep_zload_top(op);
      const auto d = al_nth(int64_t{1}, ins);
      const auto d2 = al_nth(int64_t{1}, o0);
      const auto immr = al_nth(int64_t{3}, o0);
      const auto imms = al_nth(int64_t{4}, o0);
      const auto is_lsl = ((immr >= int64_t{1}) && (imms == al_fx_sub(immr, int64_t{1})));
      const auto k = al_if(al_truthy(is_lsl), [&]() { return al_fx_sub(int64_t{64}, immr); }, [&]() { return int64_t{0}; });
      const auto laft = al_head(al_tail(lout));
      if (al_eq(al_head(o1), al_sym("cmp-i")) &&
        al_truthy(is_lsl) &&
        (d >= int64_t{0}) &&
        (d <= int64_t{25}) &&
        (d2 >= int64_t{0}) &&
        (d2 <= int64_t{25}) &&
        al_equal(al_nth(int64_t{2}, o0), d) &&
        al_equal(al_nth(int64_t{1}, o1), d2) &&
        (al_fx_add(ztop, k) <= int64_t{62}) &&
        ((laft & xa_be_a64_peep_gbit(d2)) == int64_t{0}) &&
        al_truthy([&]() -> AlVal {
          const auto imm = al_nth(int64_t{2}, o1);
          if (k >= int64_t{12}) {
            return (imm == int64_t{0});
          } else {
            return ((imm & al_fx_sub(al_shl(int64_t{1}, k), int64_t{1})) == int64_t{0});
          }
        }())) {
        const auto imm = al_nth(int64_t{2}, o1);
        return al_list(
          al_sym("zcmp"),
          ins,
          al_list(
            al_sym("cmp-i"),
            d,
            al_if((k >= int64_t{12}), [&]() { return int64_t{0}; }, [&]() { return al_shr(imm, k); })
          ),
          tail_out,
          tail_lout,
          laft
        );
      } else if (al_eq(al_head(o1), al_sym("sub-i")) &&
        al_truthy(is_lsl) &&
        (k < int64_t{12}) &&
        (d >= int64_t{0}) &&
        (d <= int64_t{25}) &&
        (d2 >= int64_t{0}) &&
        (d2 <= int64_t{25}) &&
        al_equal(al_nth(int64_t{2}, o0), d) &&
        al_equal(al_nth(int64_t{2}, o1), d2) &&
        (al_fx_add(ztop, k) <= int64_t{62}) &&
        ((laft & xa_be_a64_peep_gbit(d2)) == int64_t{0}) &&
        al_is_pair(tail_out) &&
        al_is_pair(al_tail(tail_out)) &&
        al_truthy([&]() -> AlVal {
          const auto dst = al_nth(int64_t{1}, o1);
          const auto o2 = al_head(tail_out);
          const auto o3 = al_head(al_tail(tail_out));
          const auto lo = al_nth(int64_t{3}, o1);
          const auto mask = al_fx_sub(al_shl(int64_t{1}, k), int64_t{1});
          return al_and(
            (dst >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (dst <= int64_t{25}),
                [&]() -> AlVal {
                  return al_and(
                    (!(dst == d)),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(o2), al_sym("cmp-i")),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_nth(int64_t{1}, o2), dst),
                            [&]() -> AlVal {
                              return al_and(
                                ((lo & mask) == int64_t{0}),
                                [&]() -> AlVal {
                                  return al_and(
                                    ((al_nth(int64_t{2}, o2) & mask) == int64_t{0}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        ((al_head(tail_lout) & xa_be_a64_peep_gbit(dst)) == int64_t{0}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_eq(al_head(o3), al_sym("bcond")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                [&]() -> AlVal {
                                                  const auto cc = al_nth(int64_t{1}, o3);
                                                  return (al_equal(cc, "ls") ||
                                                    al_equal(cc, "hi") ||
                                                    al_equal(cc, "cc") ||
                                                    al_equal(cc, "lo") ||
                                                    al_equal(cc, "cs") ||
                                                    al_equal(cc, "hs") ||
                                                    al_equal(cc, "eq") ||
                                                    al_equal(cc, "ne"));
                                                }(),
                                                [&]() -> AlVal {
                                                  return [&]() -> AlVal {
                                                    const auto after_o3 = al_tail(al_tail(tail_out));
                                                    const auto tgt = al_nth(int64_t{2}, o3);
                                                    return al_and(
                                                      al_if(al_is_null(after_o3), [&]() { return ft_fdead; }, [&]() { return xa_be_a64_peep_flags_dead_blk_p(after_o3, flag_m, int64_t{16}); }),
                                                      [&]() -> AlVal {
                                                        return ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt));
                                                      }
                                                    );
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
        }())) {
        const auto dst = al_nth(int64_t{1}, o1);
        const auto o2 = al_head(tail_out);
        const auto lo2 = al_shr(al_nth(int64_t{3}, o1), k);
        const auto span2 = al_shr(al_nth(int64_t{2}, o2), k);
        const auto l_after_o2 = al_head(tail_lout);
        const auto l_before_o2 = (l_after_o2 | xa_be_a64_peep_gbit(dst));
        return al_list(
          al_sym("zrng"),
          ins,
          al_list(al_sym("sub-i"), dst, d, lo2),
          al_cons(al_list(al_sym("cmp-i"), dst, span2), al_tail(tail_out)),
          tail_lout,
          l_before_o2
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("cset"))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto cc = al_nth(int64_t{2}, ins);
      if ((r < int64_t{0}) ||
        (r > int64_t{25}) ||
        (xa_be_a64_cc_code(cc) >= int64_t{14}) ||
        (!(al_eq(al_head(o0), al_sym("cmp-i")) &&
          al_equal(al_nth(int64_t{1}, o0), r) &&
          al_equal(al_nth(int64_t{2}, o0), int64_t{0})))) {
        return nullptr;
      } else {
        const auto op1 = al_head(o1);
        const auto laft = al_head(al_tail(lout));
        if ((al_eq(op1, al_sym("csel")) ||
            al_eq(op1, al_sym("csinc")) ||
            al_eq(op1, al_sym("csinv")) ||
            al_eq(op1, al_sym("csneg"))) &&
          (al_equal(al_nth(int64_t{4}, o1), "ne") || al_equal(al_nth(int64_t{4}, o1), "eq")) &&
          al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, int64_t{16}))) {
          const auto eff_cc = al_if(al_equal(al_nth(int64_t{4}, o1), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
          return al_list(
            al_sym("cset2"),
            ins,
            al_list(
              op1,
              al_nth(int64_t{1}, o1),
              al_nth(int64_t{2}, o1),
              al_nth(int64_t{3}, o1),
              eff_cc
            ),
            tail_out,
            tail_lout,
            laft
          );
        } else if (al_eq(op1, al_sym("bcond")) &&
          (al_equal(al_nth(int64_t{1}, o1), "ne") || al_equal(al_nth(int64_t{1}, o1), "eq")) &&
          al_truthy([&]() -> AlVal {
            const auto tgt = al_nth(int64_t{2}, o1);
            return al_and(
              xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, int64_t{16}),
              [&]() -> AlVal {
                return ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt));
              }
            );
          }())) {
          const auto eff_cc = al_if(al_equal(al_nth(int64_t{1}, o1), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
          return al_list(
            al_sym("cset2"),
            ins,
            al_list(al_sym("bcond"), eff_cc, al_nth(int64_t{2}, o1)),
            tail_out,
            tail_lout,
            laft
          );
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(op, al_sym("neg-r")) ||
      al_eq(op, al_sym("mvn-r")) ||
      al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("movz")) ||
      al_eq(op, al_sym("movn"))) {
      return xa_be_a64_peep_fold_csel_fuse3(ins, out, lout);
    } else {
      return nullptr;
    }
  }
}

/// Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
/// (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_drop_dup_cmp_loop(auto ins, auto r1, auto r2, auto out, auto lout, auto steps, auto acc_o, auto acc_l) {
  if (al_is_null(out) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto cur = al_head(out);
    const auto cop = al_head(cur);
    if (al_equal(cur, ins)) {
      return al_cons(xa_rev_prepend(acc_o, al_tail(out)), xa_rev_prepend(acc_l, al_tail(lout)));
    } else if ((al_eq(cop, al_sym("cset")) ||
        al_eq(cop, al_sym("csel")) ||
        al_eq(cop, al_sym("csinc")) ||
        al_eq(cop, al_sym("csinv")) ||
        al_eq(cop, al_sym("csneg"))) &&
      (!(al_equal(al_nth(int64_t{1}, cur), r1))) &&
      (!(al_equal(al_nth(int64_t{1}, cur), r2)))) {
      return xa_be_a64_peep_drop_dup_cmp_loop(
        ins,
        r1,
        r2,
        al_tail(out),
        al_tail(lout),
        al_fx_sub(steps, int64_t{1}),
        al_cons(cur, acc_o),
        al_cons(al_head(lout), acc_l)
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_peep_drop_dup_cmp(auto ins, auto out, auto lout) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("tst-r"))) {
    return xa_be_a64_peep_drop_dup_cmp_loop(
      ins,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      out,
      lout,
      int64_t{4},
      nullptr,
      nullptr
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
    return xa_be_a64_peep_drop_dup_cmp_loop(
      ins,
      al_nth(int64_t{1}, ins),
      int64_t{-1},
      out,
      lout,
      int64_t{4},
      nullptr,
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists.
// local
[[nodiscard]] AlVal xa_be_a64_peep_mov_dist(auto out, auto idx) {
  if (al_is_null(out) || (idx >= int64_t{5})) {
    return int64_t{5};
  } else {
    const auto op = al_head(al_head(out));
    if (al_eq(op, al_sym("mov-rr"))) {
      return idx;
    } else if (al_truthy(xa_be_a64_peep_retgt_barrier_p(op))) {
      return int64_t{5};
    } else {
      return xa_be_a64_peep_mov_dist(al_tail(out), al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Advance `dmov` when prepending instruction with opcode `op` onto `out`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_next_dmov(auto op, auto dmov) {
  if (al_eq(op, al_sym("mov-rr"))) {
    return int64_t{0};
  } else if (al_truthy(xa_be_a64_peep_retgt_barrier_p(op))) {
    return int64_t{5};
  } else if (dmov < int64_t{5}) {
    return al_fx_add(dmov, int64_t{1});
  } else {
    return int64_t{5};
  }
}

/// Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_bwd_blk_fast(auto rev_insns, auto live, auto out, auto lout, auto dmov, auto bcfg) {
  if (al_is_null(rev_insns)) {
    return out;
  } else {
    const auto ins = al_head(rev_insns);
    const auto rem = al_tail(rev_insns);
    const auto op = al_head(ins);
    const auto bl_use = al_at_c<0>(bcfg);
    const auto trap_live = al_at_c<1>(bcfg);
    const auto call_use_m = al_at_c<2>(bcfg);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("nop"))) {
      const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
      const auto nlive = ((live & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
      return xa_be_a64_peep_bwd_blk_fast(
        rem,
        nlive,
        al_cons(ins, out),
        al_cons(live, lout),
        xa_be_a64_peep_next_dmov(op, dmov),
        bcfg
      );
    } else {
      if (al_truthy(xa_be_a64_peep_pure_dce_p(ins)) &&
        ((live & xa_be_a64_peep_gbit(al_head(al_tail(ins)))) == int64_t{0})) {
        return xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg);
      } else if (al_is_pair(out) &&
        al_truthy(xa_be_a64_peep_pure_cmp_p(op)) &&
        al_truthy(xa_be_a64_peep_flag_sink_p(al_head(al_head(out))))) {
        return xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg);
      } else if (al_is_pair(out) &&
        al_truthy(xa_be_a64_peep_pure_cmp_p(op)) &&
        (!(al_is_null(xa_be_a64_peep_drop_dup_cmp(ins, out, lout))))) {
        const auto dc = xa_be_a64_peep_drop_dup_cmp(ins, out, lout);
        const auto out1 = al_head(dc);
        const auto lout1 = al_tail(dc);
        const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
        const auto nlive = ((live & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
        const auto nout = al_cons(ins, out1);
        return xa_be_a64_peep_bwd_blk_fast(
          rem,
          nlive,
          nout,
          al_cons(live, lout1),
          xa_be_a64_peep_mov_dist(nout, int64_t{0}),
          bcfg
        );
      } else if (al_is_null(out)) {
        const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
        const auto nlive = ((live & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
        return xa_be_a64_peep_bwd_blk_fast(
          rem,
          nlive,
          al_cons(ins, out),
          al_cons(live, lout),
          xa_be_a64_peep_next_dmov(op, int64_t{5}),
          bcfg
        );
      } else {
        const auto flag_m = al_at_c<3>(bcfg);
        const auto ft_fdead = al_at_c<4>(bcfg);
        const auto fr = al_if(al_eq(op, al_sym("cset")), [&]() { return xa_be_a64_peep_bwd_fuse_cset_cmp(ins, out, lout, flag_m, ft_fdead); }, [&]() { return nullptr; });
        if (!al_is_null(fr)) {
          const auto fins = al_nth(int64_t{0}, fr);
          const auto tout = al_nth(int64_t{1}, fr);
          const auto tlout = al_nth(int64_t{2}, fr);
          const auto laft = al_if(al_eq(al_head(al_head(out)), al_sym("neg-r")), [&]() { return al_nth(int64_t{2}, lout); }, [&]() { return al_nth(int64_t{1}, lout); });
          const auto ud = xa_be_a64_peep_live_ud(fins, bl_use, trap_live, call_use_m);
          const auto nlive = ((laft & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
          const auto nout = al_cons(fins, tout);
          return xa_be_a64_peep_bwd_blk_fast(
            rem,
            nlive,
            nout,
            al_cons(laft, tlout),
            xa_be_a64_peep_mov_dist(nout, int64_t{0}),
            bcfg
          );
        } else {
          const auto f3 = [&]() -> AlVal {
            if (al_truthy([&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_equal(xar_case_k_2, al_sym("add-r")) || al_equal(xar_case_k_2, al_sym("add-r-lsl")) || al_equal(xar_case_k_2, al_sym("mul")) || al_equal(xar_case_k_2, al_sym("ubfm")) || al_equal(xar_case_k_2, al_sym("sbfm")) || al_equal(xar_case_k_2, al_sym("ldr-b")) || al_equal(xar_case_k_2, al_sym("ldur-b")) || al_equal(xar_case_k_2, al_sym("ldr-rb")) || al_equal(xar_case_k_2, al_sym("ldr-h")) || al_equal(xar_case_k_2, al_sym("ldur-h")) || al_equal(xar_case_k_2, al_sym("ldr-rh")) || al_equal(xar_case_k_2, al_sym("ldr-w")) || al_equal(xar_case_k_2, al_sym("ldur-w")) || al_equal(xar_case_k_2, al_sym("ldr-rw")) || al_equal(xar_case_k_2, al_sym("cset")) || al_equal(xar_case_k_2, al_sym("neg-r")) || al_equal(xar_case_k_2, al_sym("mvn-r")) || al_equal(xar_case_k_2, al_sym("add-i")) || al_equal(xar_case_k_2, al_sym("movz")) || al_equal(xar_case_k_2, al_sym("movn"))) {
                return true;
              } else {
                return nullptr;
              }
            }())) {
              return xa_be_a64_peep_bwd_fuse3(ins, out, lout, flag_m, ft_fdead);
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(f3)) {
            const auto ia = al_nth(int64_t{1}, f3);
            const auto ib = al_nth(int64_t{2}, f3);
            const auto tout = al_nth(int64_t{3}, f3);
            const auto tlout = al_nth(int64_t{4}, f3);
            const auto laft = al_nth(int64_t{5}, f3);
            const auto udb = xa_be_a64_peep_live_ud(ib, bl_use, trap_live, call_use_m);
            const auto lmid = ((laft & (int64_t{536870911} ^ al_shr(udb, int64_t{29}))) | (udb & int64_t{536870911}));
            const auto uda = xa_be_a64_peep_live_ud(ia, bl_use, trap_live, call_use_m);
            const auto nlive = ((lmid & (int64_t{536870911} ^ al_shr(uda, int64_t{29}))) | (uda & int64_t{536870911}));
            const auto nout = al_cons(ia, al_cons(ib, tout));
            return xa_be_a64_peep_bwd_blk_fast(
              rem,
              nlive,
              nout,
              al_cons(lmid, al_cons(laft, tlout)),
              xa_be_a64_peep_mov_dist(nout, int64_t{0}),
              bcfg
            );
          } else {
            const auto f2 = [&]() -> AlVal {
              if (al_truthy([&]() -> AlVal {
                  const auto xar_case_k_2 = op;
                  if (al_equal(xar_case_k_2, al_sym("movz")) || al_equal(xar_case_k_2, al_sym("movn")) || al_equal(xar_case_k_2, al_sym("cset")) || al_equal(xar_case_k_2, al_sym("neg-r")) || al_equal(xar_case_k_2, al_sym("mvn-r")) || al_equal(xar_case_k_2, al_sym("add-i")) || al_equal(xar_case_k_2, al_sym("sub-i")) || al_equal(xar_case_k_2, al_sym("add-r")) || al_equal(xar_case_k_2, al_sym("add-r-lsl")) || al_equal(xar_case_k_2, al_sym("and-bm")) || al_equal(xar_case_k_2, al_sym("and-bm0")) || al_equal(xar_case_k_2, al_sym("ubfm")) || al_equal(xar_case_k_2, al_sym("sbfm")) || al_equal(xar_case_k_2, al_sym("mul")) || al_equal(xar_case_k_2, al_sym("adr-lbl"))) {
                    return true;
                  } else {
                    return nullptr;
                  }
                }()) &&
                (al_head(al_tail(ins)) >= int64_t{0}) &&
                (al_head(al_tail(ins)) <= int64_t{25})) {
                return xa_be_a64_peep_bwd_fuse2(
                  ins,
                  al_head(out),
                  ((al_head(lout) & xa_be_a64_peep_gbit(al_head(al_tail(ins)))) == int64_t{0}),
                  al_tail(out),
                  flag_m,
                  ft_fdead
                );
              } else {
                return nullptr;
              }
            }();
            if (!al_is_null(f2)) {
              const auto laft = al_head(lout);
              if (al_eq(al_head(f2), al_sym("mov-rr")) &&
                al_equal(al_head(al_tail(f2)), al_nth(int64_t{2}, f2))) {
                const auto nout = al_tail(out);
                return xa_be_a64_peep_bwd_blk_fast(
                  rem,
                  laft,
                  nout,
                  al_tail(lout),
                  xa_be_a64_peep_mov_dist(nout, int64_t{0}),
                  bcfg
                );
              } else {
                const auto ud = xa_be_a64_peep_live_ud(f2, bl_use, trap_live, call_use_m);
                const auto nlive = ((laft & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
                const auto nout = al_cons(f2, al_tail(out));
                return xa_be_a64_peep_bwd_blk_fast(
                  rem,
                  nlive,
                  nout,
                  al_cons(laft, al_tail(lout)),
                  xa_be_a64_peep_mov_dist(nout, int64_t{0}),
                  bcfg
                );
              }
            } else {
              const auto rm = [&]() -> AlVal {
                if ((dmov < int64_t{5}) &&
                  al_truthy(xa_be_a64_peep_retargetable_p(ins)) &&
                  al_truthy(xa_be_a64_peep_has_retgt_mov_p(al_head(al_tail(ins)), out, int64_t{5}))) {
                  return xa_be_a64_peep_find_retgt_mov(
                    al_head(al_tail(ins)),
                    xa_be_a64_peep_gbit(al_head(al_tail(ins))),
                    out,
                    lout,
                    bl_use,
                    trap_live,
                    call_use_m,
                    int64_t{5},
                    nullptr,
                    nullptr
                  );
                } else {
                  return nullptr;
                }
              }();
              if (!al_is_null(rm)) {
                const auto d = al_head(al_tail(ins));
                const auto dbit = xa_be_a64_peep_gbit(d);
                const auto rd2 = al_nth(int64_t{0}, rm);
                const auto rd2bit = xa_be_a64_peep_gbit(rd2);
                const auto nout = al_nth(int64_t{1}, rm);
                const auto nlout = al_nth(int64_t{2}, rm);
                const auto rins = al_cons(op, al_cons(rd2, al_tail(al_tail(ins))));
                const auto laft = ((live & (int64_t{536870911} ^ dbit)) | rd2bit);
                if (al_eq(op, al_sym("mov-rr")) && al_equal(rd2, al_nth(int64_t{2}, ins))) {
                  return xa_be_a64_peep_bwd_blk_fast(
                    rem,
                    laft,
                    nout,
                    nlout,
                    xa_be_a64_peep_mov_dist(nout, int64_t{0}),
                    bcfg
                  );
                } else {
                  const auto ud = xa_be_a64_peep_live_ud(rins, bl_use, trap_live, call_use_m);
                  const auto nlive = ((laft & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
                  const auto nout1 = al_cons(rins, nout);
                  return xa_be_a64_peep_bwd_blk_fast(
                    rem,
                    nlive,
                    nout1,
                    al_cons(laft, nlout),
                    xa_be_a64_peep_mov_dist(nout1, int64_t{0}),
                    bcfg
                  );
                }
              } else {
                const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
                const auto nlive = ((live & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
                return xa_be_a64_peep_bwd_blk_fast(
                  rem,
                  nlive,
                  al_cons(ins, out),
                  al_cons(live, lout),
                  xa_be_a64_peep_next_dmov(op, dmov),
                  bcfg
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_blk(auto rev_insns, auto live, auto out, auto lout, auto bl_use, auto trap_live, auto call_use_m, auto flag_m, auto ft_fdead) {
  return xa_be_a64_peep_bwd_blk_fast(
    rev_insns,
    live,
    out,
    lout,
    al_if(al_is_null(out), [&]() { return int64_t{5}; }, [&]() { return xa_be_a64_peep_mov_dist(out, int64_t{0}); }),
    std::vector<AlVal>{bl_use, trap_live, call_use_m, flag_m, ft_fdead}
  );
}

/// Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order.
[[nodiscard]] AlVal xa_be_a64_peep_bwd_all(auto rev_blks, auto lbl_m, auto lin_m, auto bl_use, auto trap_live, auto call_use_m, auto flag_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return acc;
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto rins = al_nth(int64_t{1}, blk);
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(bid, int64_t{1}),
      lbl_m,
      lin_m,
      trap_live,
      call_use_m
    );
    const auto ft_fdead = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{6}, blk)) &&
        al_is_pair(rins) &&
        al_eq(al_head(al_head(rins)), al_sym("bcond"))) {
        return xa_be_a64_peep_flags_dead_next_p(acc, flag_m, int64_t{16});
      } else {
        return (!(al_truthy(al_nth(int64_t{6}, blk))));
      }
    }();
    const auto bout = xa_be_a64_peep_bwd_blk(
      rins,
      lout,
      nullptr,
      nullptr,
      bl_use,
      trap_live,
      call_use_m,
      flag_m,
      ft_fdead
    );
    return xa_be_a64_peep_bwd_all(
      al_tail(rev_blks),
      lbl_m,
      lin_m,
      bl_use,
      trap_live,
      call_use_m,
      flag_m,
      xa_append_fast(bout, acc)
    );
  }
}

/// Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets.
// local
[[nodiscard]] AlVal xa_be_a64_peep_sink_bad_lbls(auto ks, auto lbl_m, auto seen, auto bad) {
  if (al_is_null(ks)) {
    return bad;
  } else {
    const auto l = al_head(ks);
    const auto b = al_get(lbl_m, l);
    const auto bad1 = al_if((al_has(seen, b) || (!al_truthy(xa_be_x64_peep_local_lbl_p(l)))), [&]() { return al_put(bad, b, true); }, [&]() { return bad; });
    return xa_be_a64_peep_sink_bad_lbls(al_tail(ks), lbl_m, al_put(seen, b, true), bad1);
  }
}

/// Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`.
[[nodiscard]] AlVal xa_be_a64_peep_sink_scan(auto rev_blks, auto ref_cnt, auto fall_m, auto has_br) {
  if (al_is_null(rev_blks)) {
    return al_list(ref_cnt, fall_m, has_br);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto rins = al_nth(int64_t{1}, blk);
    const auto succs = al_nth(int64_t{4}, blk);
    const auto ft_p = al_nth(int64_t{6}, blk);
    const auto br_p = al_or(
      has_br,
      [&]() -> AlVal {
        return (al_is_pair(rins) && al_eq(al_head(al_head(rins)), al_sym("br")));
      }
    );
    const auto fm1 = al_if(al_truthy(ft_p), [&]() { return al_put(fall_m, al_fx_add(bid, int64_t{1}), true); }, [&]() { return fall_m; });
    const auto rc1 = [&]() -> AlVal {
      if (al_is_pair(succs)) {
        const auto l = al_head(succs);
        const auto c = al_get(ref_cnt, l);
        return al_put(ref_cnt, l, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
      } else {
        return ref_cnt;
      }
    }();
    return xa_be_a64_peep_sink_scan(al_tail(rev_blks), rc1, fm1, br_p);
  }
}

/// Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
/// `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
[[nodiscard]] AlVal xa_be_a64_peep_sink_find(auto rem, auto br_read, auto ft_live, auto tgt_live, auto bl_use, auto trap_live, auto call_use_m, auto fuel, auto mids_touch, auto skipped_rev) {
  if (al_is_null(rem) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rem);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movn"))) {
      const auto d = al_head(al_tail(ins));
      const auto dbit = xa_be_a64_peep_gbit(d);
      if ((d >= int64_t{0}) &&
        (d <= int64_t{25}) &&
        ((br_read & dbit) == int64_t{0}) &&
        ((mids_touch & dbit) == int64_t{0}) &&
        ((ft_live & dbit) == int64_t{0}) &&
        (!((tgt_live & dbit) == int64_t{0}))) {
        return al_cons(ins, xa_rev_prepend(skipped_rev, al_tail(rem)));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_peep_pure_cmp_p(op)) || al_truthy(xa_be_a64_peep_pure_reg_mid_p(ins))) {
      const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
      const auto mt = (mids_touch | ((ud & int64_t{536870911}) | al_shr(ud, int64_t{29})));
      return xa_be_a64_peep_sink_find(
        al_tail(rem),
        br_read,
        ft_live,
        tgt_live,
        bl_use,
        trap_live,
        call_use_m,
        al_fx_sub(fuel, int64_t{1}),
        mt,
        al_cons(ins, skipped_rev)
      );
    } else {
      return nullptr;
    }
  }
}

/// Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions.
[[nodiscard]] AlVal xa_be_a64_peep_splice_fwd(auto fwd, auto mov_ins, auto acc) {
  if (al_is_pair(fwd) && al_eq(al_head(al_head(fwd)), al_sym("lbl"))) {
    return xa_rev_prepend(al_tail(fwd), al_cons(mov_ins, al_cons(al_head(fwd), acc)));
  } else {
    return xa_rev_prepend(fwd, al_cons(mov_ins, acc));
  }
}

/// First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
/// Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
[[nodiscard]] AlVal xa_be_a64_peep_sink_collect(auto rev_blks, auto max_bid, auto lbl_m, auto lin_m, auto ref_cnt, auto fall_m, auto bl_use, auto trap_live, auto call_use_m, auto splice_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return al_cons(al_reverse(acc), splice_m);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto rins = al_nth(int64_t{1}, blk);
    const auto succs = al_nth(int64_t{4}, blk);
    const auto ft_p = al_nth(int64_t{6}, blk);
    const auto tgt = al_if((al_truthy(ft_p) && (bid < max_bid) && al_is_pair(succs) && al_is_null(al_tail(succs))), [&]() { return al_head(succs); }, [&]() { return nullptr; });
    const auto tbid = al_if((al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) && al_equal(al_get(ref_cnt, tgt), int64_t{1})), [&]() { return al_get(lbl_m, tgt); }, [&]() { return nullptr; });
    if ((!al_is_null(tbid)) &&
      (!(tbid == bid)) &&
      (!(al_has(fall_m, tbid))) &&
      (!(al_has(splice_m, tbid))) &&
      al_is_pair(rins) &&
      al_is_pair(al_tail(rins))) {
      const auto br = al_head(rins);
      const auto br_read = (xa_be_a64_peep_live_ud(br, bl_use, trap_live, call_use_m) & int64_t{536870911});
      const auto fl0 = xa_be_a64_peep_lin_ref(lin_m, al_fx_add(bid, int64_t{1}));
      const auto tl0 = xa_be_a64_peep_lin_ref(lin_m, tbid);
      const auto hit = xa_be_a64_peep_sink_find(
        al_tail(rins),
        br_read,
        fl0,
        tl0,
        bl_use,
        trap_live,
        call_use_m,
        int64_t{3},
        int64_t{0},
        nullptr
      );
      if (al_is_null(hit)) {
        return xa_be_a64_peep_sink_collect(
          al_tail(rev_blks),
          max_bid,
          lbl_m,
          lin_m,
          ref_cnt,
          fall_m,
          bl_use,
          trap_live,
          call_use_m,
          splice_m,
          al_cons(blk, acc)
        );
      } else {
        const auto nblk = al_list(
          bid,
          al_cons(br, al_tail(hit)),
          al_nth(int64_t{2}, blk),
          al_nth(int64_t{3}, blk),
          succs,
          al_nth(int64_t{5}, blk),
          ft_p
        );
        return xa_be_a64_peep_sink_collect(
          al_tail(rev_blks),
          max_bid,
          lbl_m,
          lin_m,
          ref_cnt,
          fall_m,
          bl_use,
          trap_live,
          call_use_m,
          al_put(splice_m, tbid, al_head(hit)),
          al_cons(nblk, acc)
        );
      }
    } else {
      return xa_be_a64_peep_sink_collect(
        al_tail(rev_blks),
        max_bid,
        lbl_m,
        lin_m,
        ref_cnt,
        fall_m,
        bl_use,
        trap_live,
        call_use_m,
        splice_m,
        al_cons(blk, acc)
      );
    }
  }
}

/// Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block.
[[nodiscard]] AlVal xa_be_a64_peep_sink_apply(auto rev_blks, auto splice_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    if (al_has(splice_m, bid)) {
      const auto nrins = xa_be_a64_peep_splice_fwd(
        al_reverse(al_nth(int64_t{1}, blk)),
        al_get(splice_m, bid),
        nullptr
      );
      const auto nblk = al_list(
        bid,
        nrins,
        al_nth(int64_t{2}, blk),
        al_nth(int64_t{3}, blk),
        al_nth(int64_t{4}, blk),
        al_nth(int64_t{5}, blk),
        al_nth(int64_t{6}, blk)
      );
      return xa_be_a64_peep_sink_apply(al_tail(rev_blks), splice_m, al_cons(nblk, acc));
    } else {
      return xa_be_a64_peep_sink_apply(al_tail(rev_blks), splice_m, al_cons(blk, acc));
    }
  }
}

/// Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets.
[[nodiscard]] AlVal xa_be_a64_peep_sink_movz(auto rev_blks, auto lbl_m, auto lin_m, auto bl_use, auto trap_live, auto call_use_m) {
  if (al_is_null(rev_blks)) {
    return rev_blks;
  } else {
    const auto max_bid = al_nth(int64_t{0}, al_head(rev_blks));
    const auto bad0 = xa_be_a64_peep_sink_bad_lbls(
      al_map_keys(lbl_m),
      lbl_m,
      AlMap{},
      al_put(AlMap{}, int64_t{0}, true)
    );
    const auto sc = xa_be_a64_peep_sink_scan(rev_blks, AlMap{}, bad0, nullptr);
    if (al_truthy(al_nth(int64_t{2}, sc))) {
      return rev_blks;
    } else {
      const auto col = xa_be_a64_peep_sink_collect(
        rev_blks,
        max_bid,
        lbl_m,
        lin_m,
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        bl_use,
        trap_live,
        call_use_m,
        AlMap{},
        nullptr
      );
      if (al_len(al_tail(col)) == int64_t{0}) {
        return rev_blks;
      } else {
        return xa_be_a64_peep_sink_apply(al_head(col), al_tail(col), nullptr);
      }
    }
  }
}

/// Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
/// Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
/// `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
[[nodiscard]] AlVal xa_be_a64_peep_dce_retarget_ex(auto ir, auto flag_m, auto call_use_m, auto raw_mv_p) {
  const auto sp0 = xa_be_a64_peep_split_blks_ex(
    ir,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{477630463},
    int64_t{477626369},
    call_use_m,
    raw_mv_p,
    nullptr,
    AlMap{},
    nullptr
  );
  const auto ladr_p = al_nth(int64_t{2}, sp0);
  const auto bl_use = (al_truthy(ladr_p) ? int64_t{536350719} : int64_t{477630463});
  const auto trap_live = (al_truthy(ladr_p) ? int64_t{536346625} : int64_t{477626369});
  const auto sp = [&]() -> AlVal {
    if (al_truthy(ladr_p)) {
      return xa_be_a64_peep_split_blks_ex(
        ir,
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        int64_t{536350719},
        int64_t{536346625},
        call_use_m,
        raw_mv_p,
        nullptr,
        AlMap{},
        nullptr
      );
    } else {
      return sp0;
    }
  }();
  const auto rev_blks = al_nth(int64_t{0}, sp);
  const auto lbl_m = al_nth(int64_t{1}, sp);
  if (al_is_null(rev_blks)) {
    return ir;
  } else if (al_is_null(al_tail(rev_blks)) && al_is_null(al_nth(int64_t{4}, al_head(rev_blks)))) {
    return xa_be_a64_peep_bwd_blk(
      al_nth(int64_t{1}, al_head(rev_blks)),
      al_nth(int64_t{5}, al_head(rev_blks)),
      nullptr,
      nullptr,
      bl_use,
      trap_live,
      call_use_m,
      flag_m,
      true
    );
  } else {
    const auto lin_m = xa_be_a64_peep_live_solve(rev_blks, lbl_m, AlMap{}, trap_live, call_use_m, int64_t{8});
    const auto rblks1 = al_if(al_truthy(ladr_p), [&]() { return rev_blks; }, [&]() { return xa_be_a64_peep_sink_movz(rev_blks, lbl_m, lin_m, bl_use, trap_live, call_use_m); });
    return xa_be_a64_peep_bwd_all(
      rblks1,
      lbl_m,
      lin_m,
      bl_use,
      trap_live,
      call_use_m,
      flag_m,
      nullptr
    );
  }
}

/// Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`.
[[nodiscard]] AlVal xa_be_a64_mv_prescan(auto xs, auto has_clr) {
  if (al_is_null(xs)) {
    return al_cons(has_clr, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_prescan(al_tail(xs), true);
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
        return al_equal(al_nth(int64_t{2}, ins), int64_t{28});
      } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr"))) {
        return (al_equal(al_nth(int64_t{2}, ins), int64_t{28}) ||
          al_equal(al_nth(int64_t{3}, ins), int64_t{28}));
      } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x"))) {
        return (al_equal(al_nth(int64_t{1}, ins), int64_t{28}) &&
          (!(al_equal(al_nth(int64_t{2}, ins), int64_t{29}))));
      } else {
        return nullptr;
      }
    }())) {
      return al_cons(nullptr, true);
    } else {
      return xa_be_a64_mv_prescan(al_tail(xs), has_clr);
    }
  }
}

/// Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
/// `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
[[nodiscard]] AlVal xa_be_a64_mv_split(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto lbl_m, auto bad_m, auto acc) {
  if (al_is_null(xs)) {
    const auto acc1 = al_if(al_is_null(cur_rev), [&]() { return acc; }, [&]() { return al_cons(al_list(bid, al_reverse(cur_rev), nullptr, nullptr, al_sym("ext-jmp")), acc); });
    return al_list(al_reverse(acc1), lbl_m, bad_m);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto bm1 = al_if((!al_truthy(xa_be_x64_peep_local_lbl_p(l))), [&]() { return al_put(bad_m, l, true); }, [&]() { return bad_m; });
      if (al_truthy(cur_nonlbl)) {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_a64_mv_split(
          r1,
          nbid,
          al_list(ins),
          nullptr,
          al_put(lbl_m, l, nbid),
          bm1,
          al_cons(al_list(bid, al_reverse(cur_rev), nullptr, true, al_sym("normal")), acc)
        );
      } else {
        return xa_be_a64_mv_split(
          r1,
          bid,
          al_cons(ins, cur_rev),
          nullptr,
          al_put(lbl_m, l, bid),
          bm1,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_mv_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(
          bid,
          al_reverse(al_cons(ins, cur_rev)),
          al_list(al_nth(int64_t{1}, ins)),
          nullptr,
          al_sym("normal")
        ), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      return xa_be_a64_mv_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_reverse(al_cons(ins, cur_rev)), al_list(tgt), true, al_sym("normal")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("ret"))) {
      return xa_be_a64_mv_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_reverse(al_cons(ins, cur_rev)), nullptr, nullptr, al_sym("ret")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return xa_be_a64_mv_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_reverse(al_cons(ins, cur_rev)), nullptr, nullptr, al_sym("brk")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      return xa_be_a64_mv_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_reverse(al_cons(ins, cur_rev)), nullptr, nullptr, al_sym("br")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      return xa_be_a64_mv_split(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_nth(int64_t{2}, ins), true),
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      return xa_be_a64_mv_split(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_nth(int64_t{3}, ins), true),
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      return xa_be_a64_mv_split(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_nth(int64_t{1}, ins), true),
        acc
      );
    } else {
      return xa_be_a64_mv_split(r1, bid, al_cons(ins, cur_rev), true, lbl_m, bad_m, acc);
    }
  }
}

/// Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`.
[[nodiscard]] AlVal xa_be_a64_mv_nonfp_store_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return (!(al_equal(al_nth(int64_t{2}, ins), int64_t{29})));
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return (!(al_equal(al_nth(int64_t{3}, ins), int64_t{29})));
  } else {
    return nullptr;
  }
}

/// Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`.
[[nodiscard]] AlVal xa_be_a64_mv_leading_bad_p(auto fwd, auto bad_m) {
  if (al_is_null(fwd) || (!(al_eq(al_head(al_head(fwd)), al_sym("lbl"))))) {
    return nullptr;
  } else if (al_has(bad_m, al_nth(int64_t{1}, al_head(fwd)))) {
    return true;
  } else {
    return xa_be_a64_mv_leading_bad_p(al_tail(fwd), bad_m);
  }
}

/// Check whether all predecessors of `bid` currently have `out[pred] == t`.
[[nodiscard]] AlVal xa_be_a64_mv_all_preds_t_p(auto ps, auto out_m) {
  if (al_is_null(ps)) {
    return true;
  } else if (!(al_truthy(al_get(out_m, al_head(ps))))) {
    return nullptr;
  } else {
    return xa_be_a64_mv_all_preds_t_p(al_tail(ps), out_m);
  }
}

/// Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`).
[[nodiscard]] AlVal xa_be_a64_mv_fwd_init(auto sums, auto preds_m, auto bad_bids, auto in_m, auto out_m) {
  if (al_is_null(sums)) {
    return al_cons(in_m, out_m);
  } else {
    const auto s = al_head(sums);
    const auto bid = al_nth(int64_t{0}, s);
    const auto v_in = ((!(al_has(bad_bids, bid))) && al_is_pair(al_get(preds_m, bid)));
    const auto v_out = al_if(al_truthy(v_in), [&]() { return al_nth(int64_t{2}, s); }, [&]() { return al_nth(int64_t{1}, s); });
    return xa_be_a64_mv_fwd_init(
      al_tail(sums),
      preds_m,
      bad_bids,
      al_put(in_m, bid, v_in),
      al_put(out_m, bid, v_out)
    );
  }
}

/// One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`.
[[nodiscard]] AlVal xa_be_a64_mv_fwd_sweep(auto sums, auto preds_m, auto bad_bids, auto in_m, auto out_m, auto chg) {
  if (al_is_null(sums)) {
    return al_list(chg, in_m, out_m);
  } else {
    const auto s = al_head(sums);
    const auto bid = al_nth(int64_t{0}, s);
    const auto old_in = al_get(in_m, bid);
    const auto new_in = al_and(
      (!(al_has(bad_bids, bid))),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_get(preds_m, bid)),
          [&]() -> AlVal {
            return xa_be_a64_mv_all_preds_t_p(al_get(preds_m, bid), out_m);
          }
        );
      }
    );
    const auto new_out = al_if(al_truthy(new_in), [&]() { return al_nth(int64_t{2}, s); }, [&]() { return al_nth(int64_t{1}, s); });
    const auto old_out = al_get(out_m, bid);
    if (al_eq(old_in, new_in) && al_eq(old_out, new_out)) {
      return xa_be_a64_mv_fwd_sweep(al_tail(sums), preds_m, bad_bids, in_m, out_m, chg);
    } else {
      return xa_be_a64_mv_fwd_sweep(
        al_tail(sums),
        preds_m,
        bad_bids,
        al_put(in_m, bid, new_in),
        al_put(out_m, bid, new_out),
        true
      );
    }
  }
}

/// Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence.
[[nodiscard]] AlVal xa_be_a64_mv_fwd_solve(auto sums, auto preds_m, auto bad_bids, auto in_m, auto out_m, auto iters) {
  if (iters <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto r = xa_be_a64_mv_fwd_sweep(sums, preds_m, bad_bids, in_m, out_m, nullptr);
    if (!(al_truthy(al_nth(int64_t{0}, r)))) {
      return al_nth(int64_t{1}, r);
    } else {
      return xa_be_a64_mv_fwd_solve(
        sums,
        preds_m,
        bad_bids,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_fx_sub(iters, int64_t{1})
      );
    }
  }
}

/// Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`.
[[nodiscard]] AlVal xa_be_a64_mv_bwd_blk(auto rev_insns, auto live, auto sv_m, auto rewrite_p, auto out) {
  if (al_is_null(rev_insns)) {
    return al_cons(live, out);
  } else {
    const auto ins = al_head(rev_insns);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      const auto is_clr = al_equal(al_nth(int64_t{1}, ins), int64_t{31});
      if (al_truthy(rewrite_p) && al_truthy(is_clr) && (!al_truthy(live))) {
        return xa_be_a64_mv_bwd_blk(al_tail(rev_insns), nullptr, sv_m, rewrite_p, out);
      } else {
        return xa_be_a64_mv_bwd_blk(
          al_tail(rev_insns),
          nullptr,
          sv_m,
          rewrite_p,
          al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
        );
      }
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        nullptr,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    } else if ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        true,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    } else if (al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{28}) &&
      (al_equal(al_nth(int64_t{4}, ins), int64_t{28}) ||
        al_equal(al_nth(int64_t{4}, ins), int64_t{27}))) {
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        true,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto nlive = [&]() -> AlVal {
        if (al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt))) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) ||
          ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt))) {
          return nullptr;
        } else if (al_is_str(tgt) && al_truthy(xa_be_a64_str_pfx_p(tgt, "xfn_"))) {
          return live;
        } else {
          return true;
        }
      }();
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        nlive,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    } else if (al_eq(op, al_sym("blr")) || al_eq(op, al_sym("svc"))) {
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        true,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    } else {
      return xa_be_a64_mv_bwd_blk(
        al_tail(rev_insns),
        live,
        sv_m,
        rewrite_p,
        al_if(al_truthy(rewrite_p), [&]() { return al_cons(ins, out); }, [&]() { return out; })
      );
    }
  }
}

/// Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map.
// local
[[nodiscard]] AlVal xa_be_a64_mv_lin_p(auto lin_tbl, auto bid) {
  if (al_is_map(lin_tbl)) {
    return (!(al_is_null(al_get(lin_tbl, bid))));
  } else {
    return ((bid >= int64_t{0}) &&
      (bid < al_len(lin_tbl)) &&
      (!(al_vec_ref(lin_tbl, bid) == int64_t{0})));
  }
}

/// Compute backward `[x28+224]` `live-out` for one block.
[[nodiscard]] AlVal xa_be_a64_mv_bwd_lout(auto blk, auto lbl_m, auto lin_m) {
  const auto tk = al_nth(int64_t{4}, blk);
  if (al_eq(tk, al_sym("brk"))) {
    return nullptr;
  } else if (al_eq(tk, al_sym("ret")) || al_eq(tk, al_sym("ext-jmp")) || al_eq(tk, al_sym("br"))) {
    return true;
  } else {
    const auto ft_live = al_if(al_truthy(al_nth(int64_t{3}, blk)), [&]() { return xa_be_a64_mv_lin_p(lin_m, al_fx_add(al_nth(int64_t{0}, blk), int64_t{1})); }, [&]() { return nullptr; });
    const auto succs = al_nth(int64_t{2}, blk);
    if (al_is_null(succs)) {
      return ft_live;
    } else {
      const auto tbid = al_get(lbl_m, al_head(succs));
      if (!al_is_null(tbid)) {
        return al_or(ft_live, [&]() -> AlVal { return xa_be_a64_mv_lin_p(lin_m, tbid); });
      } else if (al_truthy(xa_be_a64_peep_noreturn_trap_p(al_head(succs)))) {
        return ft_live;
      } else {
        return true;
      }
    }
  }
}

/// Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
/// Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_split_rev(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto lbl_m, auto bad_m, auto acc) {
  if (al_is_null(xs)) {
    const auto acc1 = al_if(al_is_null(cur_rev), [&]() { return acc; }, [&]() { return al_cons(al_list(bid, cur_rev, nullptr, nullptr, al_sym("ext-jmp")), acc); });
    return al_list(acc1, lbl_m, bad_m);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto bm1 = al_if((!al_truthy(xa_be_x64_peep_local_lbl_p(l))), [&]() { return al_put(bad_m, l, true); }, [&]() { return bad_m; });
      if (al_truthy(cur_nonlbl)) {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_a64_mv_split_rev(
          r1,
          nbid,
          al_list(ins),
          nullptr,
          al_put(lbl_m, l, nbid),
          bm1,
          al_cons(al_list(bid, cur_rev, nullptr, true, al_sym("normal")), acc)
        );
      } else {
        return xa_be_a64_mv_split_rev(
          r1,
          bid,
          al_cons(ins, cur_rev),
          nullptr,
          al_put(lbl_m, l, bid),
          bm1,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(
          bid,
          al_cons(ins, cur_rev),
          al_list(al_head(al_tail(ins))),
          nullptr,
          al_sym("normal")
        ), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      return xa_be_a64_mv_split_rev(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), al_list(tgt), true, al_sym("normal")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("ret"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), nullptr, nullptr, al_sym("ret")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), nullptr, nullptr, al_sym("brk")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        lbl_m,
        bad_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), nullptr, nullptr, al_sym("br")), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_nth(int64_t{2}, ins), true),
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_nth(int64_t{3}, ins), true),
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      return xa_be_a64_mv_split_rev(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        lbl_m,
        al_put(bad_m, al_head(al_tail(ins)), true),
        acc
      );
    } else {
      return xa_be_a64_mv_split_rev(r1, bid, al_cons(ins, cur_rev), true, lbl_m, bad_m, acc);
    }
  }
}

/// Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
/// Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
/// returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_rev_summary(auto rins, auto bad_m, auto sv_m, auto eff, auto has_clr) {
  if (al_is_null(rins)) {
    return al_list(nullptr, eff, has_clr);
  } else {
    const auto ins = al_head(rins);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      if (al_has(bad_m, al_head(al_tail(ins)))) {
        return al_list(true, eff, has_clr);
      } else {
        return xa_be_a64_mv_rev_summary(al_tail(rins), bad_m, sv_m, eff, has_clr);
      }
    } else if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_head(al_tail(ins)), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_rev_summary(
        al_tail(rins),
        bad_m,
        sv_m,
        al_if(al_eq(eff, al_sym("id")), [&]() { return true; }, [&]() { return eff; }),
        true
      );
    } else if (!(al_eq(eff, al_sym("id")))) {
      return xa_be_a64_mv_rev_summary(al_tail(rins), bad_m, sv_m, eff, has_clr);
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_head(al_tail(ins));
      const auto ne = [&]() -> AlVal {
        if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) ||
          ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt))) {
          return true;
        } else {
          return nullptr;
        }
      }();
      return xa_be_a64_mv_rev_summary(al_tail(rins), bad_m, sv_m, ne, has_clr);
    } else if (al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("svc")) ||
      al_truthy(xa_be_a64_mv_nonfp_store_p(ins))) {
      return xa_be_a64_mv_rev_summary(al_tail(rins), bad_m, sv_m, nullptr, has_clr);
    } else {
      return xa_be_a64_mv_rev_summary(al_tail(rins), bad_m, sv_m, eff, has_clr);
    }
  }
}

/// Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`).
// local
[[nodiscard]] AlVal xa_be_a64_mv_fwd_blk_rev(auto insns, auto mv, auto sv_m, auto acc) {
  if (al_is_null(insns)) {
    return acc;
  } else {
    const auto ins = al_head(insns);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_head(al_tail(ins)), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      if (al_truthy(mv)) {
        return xa_be_a64_mv_fwd_blk_rev(al_tail(insns), true, sv_m, acc);
      } else {
        return xa_be_a64_mv_fwd_blk_rev(al_tail(insns), true, sv_m, al_cons(ins, acc));
      }
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_head(al_tail(ins));
      const auto mv1 = al_or(
        xa_be_a64_peep_rt_sv_p(tgt),
        [&]() -> AlVal {
          return ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt));
        }
      );
      return xa_be_a64_mv_fwd_blk_rev(al_tail(insns), mv1, sv_m, al_cons(ins, acc));
    } else if (al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("svc")) ||
      al_truthy(xa_be_a64_mv_nonfp_store_p(ins))) {
      return xa_be_a64_mv_fwd_blk_rev(al_tail(insns), nullptr, sv_m, al_cons(ins, acc));
    } else {
      return xa_be_a64_mv_fwd_blk_rev(al_tail(insns), mv, sv_m, al_cons(ins, acc));
    }
  }
}

/// Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_fwd_prep(auto rev_blks, auto lbl_m, auto bad_m, auto sv_m, auto preds_m, auto bad_bids, auto clr_m, auto sums) {
  if (al_is_null(rev_blks)) {
    return al_list(preds_m, bad_bids, sums, clr_m);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto rins = al_nth(int64_t{1}, blk);
    const auto succs = al_nth(int64_t{2}, blk);
    const auto ft_p = al_nth(int64_t{3}, blk);
    const auto sum = xa_be_a64_mv_rev_summary(rins, bad_m, sv_m, al_sym("id"), nullptr);
    const auto bad_lbl_p = al_nth(int64_t{0}, sum);
    const auto eff = al_nth(int64_t{1}, sum);
    const auto has_clr = al_nth(int64_t{2}, sum);
    const auto r0 = al_eq(eff, true);
    const auto r1 = (!(al_eq(eff, nullptr)));
    const auto bb1 = al_if(((bid == int64_t{0}) || al_truthy(bad_lbl_p)), [&]() { return al_put(bad_bids, bid, true); }, [&]() { return bad_bids; });
    const auto cm1 = al_if(al_truthy(has_clr), [&]() { return al_put(clr_m, bid, true); }, [&]() { return clr_m; });
    const auto pm1 = [&]() -> AlVal {
      if (al_truthy(ft_p)) {
        const auto nb = al_fx_add(bid, int64_t{1});
        return al_put(preds_m, nb, al_cons(bid, al_get(preds_m, nb)));
      } else {
        return preds_m;
      }
    }();
    const auto pm2 = [&]() -> AlVal {
      if (al_is_pair(succs)) {
        const auto tbid = al_get(lbl_m, al_head(succs));
        if (al_is_null(tbid)) {
          return pm1;
        } else {
          return al_put(pm1, tbid, al_cons(bid, al_get(pm1, tbid)));
        }
      } else {
        return pm1;
      }
    }();
    return xa_be_a64_mv_fwd_prep(
      al_tail(rev_blks),
      lbl_m,
      bad_m,
      sv_m,
      pm2,
      bb1,
      cm1,
      al_cons(al_list(bid, r0, r1), sums)
    );
  }
}

/// Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns.
// local
[[nodiscard]] AlVal xa_be_a64_mv_fwd_rewrite_rev(auto rev_blks, auto in_m, auto clr_m, auto sv_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    if (!(al_has(clr_m, bid))) {
      return xa_be_a64_mv_fwd_rewrite_rev(al_tail(rev_blks), in_m, clr_m, sv_m, al_cons(blk, acc));
    } else {
      const auto nrins = xa_be_a64_mv_fwd_blk_rev(
        al_reverse(al_nth(int64_t{1}, blk)),
        (!(al_is_null(al_get(in_m, bid)))),
        sv_m,
        nullptr
      );
      const auto nblk = al_list(
        bid,
        nrins,
        al_nth(int64_t{2}, blk),
        al_nth(int64_t{3}, blk),
        al_nth(int64_t{4}, blk)
      );
      return xa_be_a64_mv_fwd_rewrite_rev(al_tail(rev_blks), in_m, clr_m, sv_m, al_cons(nblk, acc));
    }
  }
}

/// Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_bwd_blk_eff(auto rev_insns, auto st, auto sv_m) {
  if (al_is_null(rev_insns)) {
    return st;
  } else {
    const auto ins = al_head(rev_insns);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), al_sym("dead"), sv_m);
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), al_sym("dead"), sv_m);
    } else if ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), al_sym("live"), sv_m);
    } else if (al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{28}) &&
      (al_equal(al_nth(int64_t{4}, ins), int64_t{28}) ||
        al_equal(al_nth(int64_t{4}, ins), int64_t{27}))) {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), al_sym("live"), sv_m);
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_head(al_tail(ins));
      const auto nst = [&]() -> AlVal {
        if (al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt))) {
          return al_sym("dead");
        } else if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) ||
          ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt))) {
          return al_sym("dead");
        } else if (al_is_str(tgt) && al_truthy(xa_be_a64_str_pfx_p(tgt, "xfn_"))) {
          return st;
        } else {
          return al_sym("live");
        }
      }();
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), nst, sv_m);
    } else if (al_eq(op, al_sym("blr")) || al_eq(op, al_sym("svc"))) {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), al_sym("live"), sv_m);
    } else {
      return xa_be_a64_mv_bwd_blk_eff(al_tail(rev_insns), st, sv_m);
    }
  }
}

/// Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps.
// local
[[nodiscard]] AlVal xa_be_a64_mv_bwd_prep(auto rev_blks, auto lbl_m, auto sv_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto eff = xa_be_a64_mv_bwd_blk_eff(al_nth(int64_t{1}, blk), al_sym("pass"), sv_m);
    const auto tk = al_nth(int64_t{4}, blk);
    const auto ft_bid = al_if((al_eq(tk, al_sym("normal")) && al_truthy(al_nth(int64_t{3}, blk))), [&]() { return al_fx_add(bid, int64_t{1}); }, [&]() { return int64_t{-1}; });
    const auto succs = al_nth(int64_t{2}, blk);
    const auto tbid0 = al_if((al_eq(tk, al_sym("normal")) && al_is_pair(succs)), [&]() { return al_get(lbl_m, al_head(succs)); }, [&]() { return nullptr; });
    const auto tgt_bid = al_if(al_is_null(tbid0), [&]() { return int64_t{-1}; }, [&]() { return tbid0; });
    const auto const_lout = [&]() -> AlVal {
      if (al_eq(tk, al_sym("brk"))) {
        return nullptr;
      } else if (al_eq(tk, al_sym("ret")) || al_eq(tk, al_sym("ext-jmp")) || al_eq(tk, al_sym("br"))) {
        return true;
      } else if (al_is_pair(succs) &&
        al_is_null(tbid0) &&
        (!al_truthy(xa_be_a64_peep_noreturn_trap_p(al_head(succs))))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_mv_bwd_prep(
      al_tail(rev_blks),
      lbl_m,
      sv_m,
      al_cons(al_list(bid, eff, ft_bid, tgt_bid, const_lout), acc)
    );
  }
}

/// One backward sweep over precomputed block summaries without rescanning or reversing block instructions.
// local
[[nodiscard]] AlVal xa_be_a64_mv_bwd_sweep_sum(auto bsums, auto lin_m, auto chg) {
  if (al_is_null(bsums)) {
    return al_cons(chg, lin_m);
  } else {
    const auto bs = al_head(bsums);
    const auto bid = al_nth(int64_t{0}, bs);
    const auto eff = al_nth(int64_t{1}, bs);
    const auto nlin = [&]() -> AlVal {
      if (al_eq(eff, al_sym("live"))) {
        return true;
      } else if (al_eq(eff, al_sym("dead"))) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{4}, bs))) {
        return true;
      } else {
        const auto fb = al_nth(int64_t{2}, bs);
        const auto tb = al_nth(int64_t{3}, bs);
        return (((fb >= int64_t{0}) && (!(al_is_null(al_get(lin_m, fb))))) ||
          ((tb >= int64_t{0}) && (!(al_is_null(al_get(lin_m, tb))))));
      }
    }();
    const auto old = (!(al_is_null(al_get(lin_m, bid))));
    if (al_eq(old, nlin)) {
      return xa_be_a64_mv_bwd_sweep_sum(al_tail(bsums), lin_m, chg);
    } else {
      return xa_be_a64_mv_bwd_sweep_sum(al_tail(bsums), al_put(lin_m, bid, nlin), true);
    }
  }
}

/// Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place.
// local
// !unique: lv: !i64-vec
[[nodiscard]] AlVal xa_be_a64_mv_bwd_dense(auto cur, auto bsums, std::vector<int64_t> lv, auto nb, auto iters, auto chg) {
  if (al_is_null(cur)) {
    if (!al_truthy(chg)) {
      return lv;
    } else if (iters <= int64_t{1}) {
      return nullptr;
    } else {
      return xa_be_a64_mv_bwd_dense(bsums, bsums, lv, nb, al_fx_sub(iters, int64_t{1}), nullptr);
    }
  } else {
    const auto bs = al_head(cur);
    const auto bid = al_nth(int64_t{0}, bs);
    const auto eff = al_nth(int64_t{1}, bs);
    const auto nval = [&]() -> AlVal {
      if (al_eq(eff, al_sym("live"))) {
        return int64_t{1};
      } else if (al_eq(eff, al_sym("dead"))) {
        return int64_t{0};
      } else if (al_truthy(al_nth(int64_t{4}, bs))) {
        return int64_t{1};
      } else {
        const auto fb = al_nth(int64_t{2}, bs);
        const auto tb = al_nth(int64_t{3}, bs);
        if (((fb >= int64_t{0}) && (fb < nb) && (!(al_vec_ref(lv, fb) == int64_t{0}))) ||
          ((tb >= int64_t{0}) && (tb < nb) && (!(al_vec_ref(lv, tb) == int64_t{0})))) {
          return int64_t{1};
        } else {
          return int64_t{0};
        }
      }
    }();
    const auto old = al_vec_ref(lv, bid);
    if (old == nval) {
      return xa_be_a64_mv_bwd_dense(al_tail(cur), bsums, lv, nb, iters, chg);
    } else {
      return xa_be_a64_mv_bwd_dense(al_tail(cur), bsums, al_vec_set(lv, bid, nval), nb, iters, true);
    }
  }
}

/// Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks).
// local
[[nodiscard]] AlVal xa_be_a64_mv_bwd_solve_sum(auto bsums, auto lin_m, auto iters) {
  const auto nb = al_if(al_is_null(bsums), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_head(al_head(bsums)), int64_t{1}); });
  if (iters <= int64_t{0}) {
    return nullptr;
  } else if ((nb > int64_t{0}) && (nb <= int64_t{256}) && (al_len(lin_m) == int64_t{0})) {
    return xa_be_a64_mv_bwd_dense(
      bsums,
      bsums,
      al_i64_vec_make(nb, int64_t{0}),
      nb,
      iters,
      nullptr
    );
  } else {
    const auto r = xa_be_a64_mv_bwd_sweep_sum(bsums, lin_m, nullptr);
    if (!al_truthy(al_head(r))) {
      return al_tail(r);
    } else {
      return xa_be_a64_mv_bwd_solve_sum(bsums, al_tail(r), al_fx_sub(iters, int64_t{1}));
    }
  }
}

/// Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_bwd_emit_rev(auto rev_blks, auto lbl_m, auto lin_m, auto sv_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return acc;
  } else {
    const auto blk = al_head(rev_blks);
    const auto lout = xa_be_a64_mv_bwd_lout(blk, lbl_m, lin_m);
    const auto res = xa_be_a64_mv_bwd_blk(al_nth(int64_t{1}, blk), lout, sv_m, true, acc);
    return xa_be_a64_mv_bwd_emit_rev(al_tail(rev_blks), lbl_m, lin_m, sv_m, al_tail(res));
  }
}

/// Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_a64_mv_flatten_rev(auto rev_blks, auto acc) {
  if (al_is_null(rev_blks)) {
    return acc;
  } else {
    return xa_be_a64_mv_flatten_rev(
      al_tail(rev_blks),
      xa_rev_prepend(al_nth(int64_t{1}, al_head(rev_blks)), acc)
    );
  }
}

/// Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`).
[[nodiscard]] AlVal xa_be_a64_peep_mvclr_opt(auto ir, auto sv_m) {
  const auto ps = xa_be_a64_mv_prescan(ir, nullptr);
  if ((!al_truthy(al_head(ps))) || al_truthy(al_tail(ps))) {
    return ir;
  } else {
    const auto sp = xa_be_a64_mv_split_rev(ir, int64_t{0}, nullptr, nullptr, AlMap{}, AlMap{}, nullptr);
    const auto rev_blks = al_nth(int64_t{0}, sp);
    const auto lbl_m = al_nth(int64_t{1}, sp);
    const auto bad_m = al_nth(int64_t{2}, sp);
    if (al_is_null(rev_blks)) {
      return ir;
    } else {
      const auto fp = xa_be_a64_mv_fwd_prep(rev_blks, lbl_m, bad_m, sv_m, AlMap{}, AlMap{}, AlMap{}, nullptr);
      const auto preds_m = al_nth(int64_t{0}, fp);
      const auto bad_bids = al_nth(int64_t{1}, fp);
      const auto sums = al_nth(int64_t{2}, fp);
      const auto clr_m = al_nth(int64_t{3}, fp);
      const auto fi = xa_be_a64_mv_fwd_init(sums, preds_m, bad_bids, AlMap{}, AlMap{});
      const auto fin_m = xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, al_head(fi), al_tail(fi), int64_t{10});
      const auto rev_blks1 = xa_be_a64_mv_fwd_rewrite_rev(rev_blks, fin_m, clr_m, sv_m, nullptr);
      const auto bsums = xa_be_a64_mv_bwd_prep(rev_blks1, lbl_m, sv_m, nullptr);
      const auto lin_m = xa_be_a64_mv_bwd_solve_sum(bsums, AlMap{}, int64_t{10});
      if (al_is_null(lin_m)) {
        return xa_be_a64_mv_flatten_rev(rev_blks1, nullptr);
      } else {
        return xa_be_a64_mv_bwd_emit_rev(rev_blks1, lbl_m, lin_m, sv_m, nullptr);
      }
    }
  }
}

/// Recognize a short, side-effect-free loop test followed by the fallthrough body label.
[[nodiscard]] AlVal xa_be_a64_peep_loop_test(auto xs, auto fuel, auto rev_test) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto exit_lbl = xa_be_a64_peep_br_tgt(ins);
    if (al_truthy(xa_be_x64_peep_local_lbl_p(exit_lbl)) &&
      al_is_pair(rest) &&
      al_eq(al_head(al_head(rest)), al_sym("lbl")) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(rest)))) &&
      (!(al_truthy(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl))))) {
      const auto back = xa_be_a64_peep_invert_br(ins, al_nth(int64_t{1}, al_head(rest)));
      if (al_is_null(back)) {
        return nullptr;
      } else {
        return al_list(rev_test, back, exit_lbl, rest);
      }
    } else if ((fuel > int64_t{0}) && al_truthy(xa_be_a64_peep_pure_cmp_p(al_head(ins)))) {
      return xa_be_a64_peep_loop_test(rest, al_fx_sub(fuel, int64_t{1}), al_cons(ins, rev_test));
    } else {
      return nullptr;
    }
  }
}

/// Find a nearby backedge to the test whose new fallthrough is the original exit.
[[nodiscard]] AlVal xa_be_a64_peep_loop_latch(auto xs, auto hdr, auto exit_lbl, auto fuel, auto rev_body) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if (al_eq(op, al_sym("b")) &&
      al_equal(al_nth(int64_t{1}, ins), hdr) &&
      al_truthy(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl))) {
      return al_cons(rev_body, rest);
    } else if (al_eq(op, al_sym("align8")) ||
      al_eq(op, al_sym("align16")) ||
      al_eq(op, al_sym("align32")) ||
      al_eq(op, al_sym("zeros")) ||
      al_eq(op, al_sym("u64-lbl")) ||
      al_eq(op, al_sym("addr")) ||
      al_eq(op, al_sym("u32")) ||
      al_eq(op, al_sym("u64")) ||
      (al_eq(op, al_sym("lbl")) &&
        (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_loop_latch(
        rest,
        hdr,
        exit_lbl,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, rev_body)
      );
    }
  }
}

/// Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying.
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_rot_loop_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy([&]() -> AlVal {
        const auto hdr = al_head(al_tail(ins));
        return al_and(
          xa_be_x64_peep_local_lbl_p(hdr),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto test = xa_be_a64_peep_loop_test(rest, int64_t{2}, nullptr);
              return ((!al_is_null(test)) &&
                (!(al_equal(hdr, al_nth(int64_t{2}, test)))) &&
                (!(al_is_null(xa_be_a64_peep_loop_latch(
                  al_nth(int64_t{3}, test),
                  hdr,
                  al_nth(int64_t{2}, test),
                  int64_t{96},
                  nullptr
                )))));
            }();
          }
        );
      }())) {
      return true;
    } else {
      return xa_be_a64_peep_has_rot_loop_p(rest);
    }
  }
}

/// Rewrite loop headers to their latches after confirming at least one loop qualifies.
// local
[[nodiscard]] AlVal xa_be_a64_peep_rotate_loops_go(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto hdr = al_if(al_eq(al_head(ins), al_sym("lbl")), [&]() { return al_head(al_tail(ins)); }, [&]() { return nullptr; });
    const auto test = al_if(al_truthy(xa_be_x64_peep_local_lbl_p(hdr)), [&]() { return xa_be_a64_peep_loop_test(rest, int64_t{2}, nullptr); }, [&]() { return nullptr; });
    const auto exit_lbl = al_if(al_is_null(test), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, test); });
    const auto latch = al_if((al_is_null(test) || al_equal(hdr, exit_lbl)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_loop_latch(al_nth(int64_t{3}, test), hdr, exit_lbl, int64_t{96}, nullptr); });
    if (al_is_null(latch)) {
      return xa_be_a64_peep_rotate_loops_go(rest, al_cons(ins, acc));
    } else {
      const auto prev = al_if(al_is_null(acc), [&]() { return nullptr; }, [&]() { return al_head(al_head(acc)); });
      const auto entry = [&]() -> AlVal {
        if (al_truthy([&]() -> AlVal {
          const auto xar_case_k = prev;
          if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
            return true;
          } else {
            return nullptr;
          }
        }())) {
          return acc;
        } else {
          return al_cons(al_list(al_sym("b"), hdr), acc);
        }
      }();
      const auto body = xa_append_fast(al_head(latch), entry);
      const auto end = al_cons(al_nth(int64_t{1}, test), xa_append_fast(al_nth(int64_t{0}, test), al_cons(ins, body)));
      return xa_be_a64_peep_rotate_loops_go(al_tail(latch), end);
    }
  }
}

/// Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
/// The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
[[nodiscard]] AlVal xa_be_a64_peep_rotate_loops(auto xs, auto acc) {
  if (al_is_null(acc) && (!al_truthy(xa_be_a64_peep_has_rot_loop_p(xs)))) {
    return xs;
  } else {
    return xa_be_a64_peep_rotate_loops_go(xs, acc);
  }
}

/// Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller.
// local
// !unique: bits: !i64-vec
[[nodiscard]] AlVal xa_be_a64_peep_reach_bits(auto wl, auto blk_v, auto nb, auto lbl_m, std::vector<int64_t> bits, auto nseen) {
  if (al_is_null(wl)) {
    return al_cons(nseen, bits);
  } else {
    const auto bid = al_head(wl);
    const auto rem = al_tail(wl);
    const auto word = al_shr(bid, int64_t{5});
    const auto mask = al_shl(int64_t{1}, (bid & int64_t{31}));
    if ((bid >= nb) || (!((al_vec_ref(bits, word) & mask) == int64_t{0}))) {
      return xa_be_a64_peep_reach_bits(rem, blk_v, nb, lbl_m, bits, nseen);
    } else {
      const auto blk = al_vec_ref(blk_v, bid);
      const auto succs = al_nth(int64_t{2}, blk);
      const auto w1 = al_if(al_truthy(al_nth(int64_t{3}, blk)), [&]() { return al_cons(al_fx_add(bid, int64_t{1}), rem); }, [&]() { return rem; });
      const auto tbid = al_if(al_is_null(succs), [&]() { return nullptr; }, [&]() { return al_get(lbl_m, al_head(succs)); });
      const auto w2 = al_if(al_is_null(tbid), [&]() { return w1; }, [&]() { return al_cons(tbid, w1); });
      return xa_be_a64_peep_reach_bits(
        w2,
        blk_v,
        nb,
        lbl_m,
        al_vec_set(bits, word, (al_vec_ref(bits, word) | mask)),
        al_fx_add(nseen, int64_t{1})
      );
    }
  }
}

/// Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch.
// local
[[nodiscard]] AlVal xa_be_a64_peep_dead_roots(auto blks, auto bad_m, auto roots) {
  if (al_is_null(blks)) {
    return roots;
  } else if (al_eq(al_nth(int64_t{4}, al_head(blks)), al_sym("br"))) {
    return nullptr;
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto root_p = al_or(
      (bid == int64_t{0}),
      [&]() -> AlVal {
        return xa_be_a64_mv_leading_bad_p(al_nth(int64_t{1}, blk), bad_m);
      }
    );
    return xa_be_a64_peep_dead_roots(
      al_tail(blks),
      bad_m,
      al_if(al_truthy(root_p), [&]() { return al_cons(bid, roots); }, [&]() { return roots; })
    );
  }
}

/// Reassemble only marked blocks, preserving their original instruction order.
// local
[[nodiscard]] AlVal xa_be_a64_peep_emit_reach(auto blks, auto bits, auto acc) {
  if (al_is_null(blks)) {
    return acc;
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_head(blk);
    const auto live = (al_vec_ref(bits, al_shr(bid, int64_t{5})) & al_shl(int64_t{1}, (bid & int64_t{31})));
    return xa_be_a64_peep_emit_reach(
      al_tail(blks),
      bits,
      al_if((live == int64_t{0}), [&]() { return acc; }, [&]() { return xa_append_fast(al_nth(int64_t{1}, blk), acc); })
    );
  }
}

/// Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
/// non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
/// `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
// local
[[nodiscard]] AlVal xa_be_a64_ddb_all_reach_p(auto xs, auto after_st, auto fwd_refs) {
  if (al_is_null(xs)) {
    return (!(al_eq(after_st, al_sym("lbl-bad"))));
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto nst = [&]() -> AlVal {
        if (al_is_null(after_st)) {
          return nullptr;
        } else if (al_eq(after_st, al_sym("lbl-ok"))) {
          return al_sym("lbl-ok");
        } else if ((!al_truthy(xa_be_x64_peep_local_lbl_p(l))) || al_has(fwd_refs, l)) {
          return al_sym("lbl-ok");
        } else {
          return al_sym("lbl-bad");
        }
      }();
      return xa_be_a64_ddb_all_reach_p(rest, nst, fwd_refs);
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      return true;
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        const auto l = al_head(al_tail(ins));
        return xa_be_a64_ddb_all_reach_p(
          rest,
          al_sym("term"),
          al_if(al_has(fwd_refs, l), [&]() { return fwd_refs; }, [&]() { return al_put(fwd_refs, l, true); })
        );
      }
    } else if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        return xa_be_a64_ddb_all_reach_p(rest, al_sym("term"), fwd_refs);
      }
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        const auto l = al_nth(int64_t{2}, ins);
        return xa_be_a64_ddb_all_reach_p(
          rest,
          nullptr,
          al_if(al_has(fwd_refs, l), [&]() { return fwd_refs; }, [&]() { return al_put(fwd_refs, l, true); })
        );
      }
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        const auto l = al_nth(int64_t{3}, ins);
        return xa_be_a64_ddb_all_reach_p(
          rest,
          nullptr,
          al_if(al_has(fwd_refs, l), [&]() { return fwd_refs; }, [&]() { return al_put(fwd_refs, l, true); })
        );
      }
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        const auto l = al_head(al_tail(ins));
        return xa_be_a64_ddb_all_reach_p(
          rest,
          nullptr,
          al_if(al_has(fwd_refs, l), [&]() { return fwd_refs; }, [&]() { return al_put(fwd_refs, l, true); })
        );
      }
    } else {
      if (al_eq(after_st, al_sym("term")) || al_eq(after_st, al_sym("lbl-bad"))) {
        return nullptr;
      } else {
        return xa_be_a64_ddb_all_reach_p(rest, nullptr, fwd_refs);
      }
    }
  }
}

/// Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions).
[[nodiscard]] AlVal xa_be_a64_peep_strip_dead_blks(auto ir) {
  if (al_is_null(ir) || al_truthy(xa_be_a64_ddb_all_reach_p(ir, nullptr, AlMap{}))) {
    return ir;
  } else {
    const auto sp = xa_be_a64_mv_split(ir, int64_t{0}, nullptr, nullptr, AlMap{}, AlMap{}, nullptr);
    const auto blks = al_nth(int64_t{0}, sp);
    const auto lbl_m = al_nth(int64_t{1}, sp);
    const auto bad_m = al_nth(int64_t{2}, sp);
    if (al_is_null(blks) || al_is_null(al_tail(blks))) {
      return ir;
    } else {
      const auto roots = xa_be_a64_peep_dead_roots(blks, bad_m, nullptr);
      if (al_is_null(roots)) {
        return ir;
      } else {
        const auto blk_v = xa_air_list_to_vec(blks);
        const auto nb = al_len(blk_v);
        const auto live = xa_be_a64_peep_reach_bits(
          roots,
          blk_v,
          nb,
          lbl_m,
          al_i64_vec_make(al_shr(al_fx_add(nb, int64_t{31}), int64_t{5}), int64_t{0}),
          int64_t{0}
        );
        if (al_head(live) == nb) {
          return ir;
        } else {
          return xa_be_a64_peep_emit_reach(al_reverse(blks), al_tail(live), nullptr);
        }
      }
    }
  }
}

/// Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames).
[[nodiscard]] AlVal xa_be_a64_bp_lbl_map(auto blks, auto i, auto n, auto blk_lbl_map, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    return xa_be_a64_bp_lbl_map(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      blk_lbl_map,
      al_if(al_is_pair(xa_air_blk_params(blk)), [&]() { return al_put(acc, xa_be_x64_block_label(blk_lbl_map, i), true); }, [&]() { return acc; })
    );
  }
}

/// True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`.
// local
[[nodiscard]] AlVal xa_be_a64_bp_next_hits_p(auto r1, auto bp_lbls) {
  if (al_is_null(r1)) {
    return nullptr;
  } else {
    const auto nxt = al_head(r1);
    const auto nop = al_head(nxt);
    const auto aft = al_tail(r1);
    const auto fl = al_if((al_is_pair(aft) && al_eq(al_head(al_head(aft)), al_sym("lbl"))), [&]() { return al_nth(int64_t{1}, al_head(aft)); }, [&]() { return nullptr; });
    const auto xar_case_k = nop;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b"))) {
      return al_has(bp_lbls, al_nth(int64_t{1}, nxt));
    } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      return (al_has(bp_lbls, al_nth(int64_t{2}, nxt)) || ((!al_is_null(fl)) && al_has(bp_lbls, fl)));
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      return (al_has(bp_lbls, al_nth(int64_t{3}, nxt)) || ((!al_is_null(fl)) && al_has(bp_lbls, fl)));
    } else {
      return nullptr;
    }
  }
}

/// True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge.
// local
[[nodiscard]] AlVal xa_be_a64_bp_lbl_guard_p(auto ins, auto r1, auto bp_lbls) {
  return al_and(
    al_eq(al_head(ins), al_sym("lbl")),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(r1),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto nop = al_head(al_head(r1));
            return al_and(
              (al_eq(nop, al_sym("lbl")) ||
                al_eq(nop, al_sym("b")) ||
                al_eq(nop, al_sym("cbz")) ||
                al_eq(nop, al_sym("cbnz")) ||
                al_eq(nop, al_sym("tbz")) ||
                al_eq(nop, al_sym("tbnz"))),
              [&]() -> AlVal {
                return al_or(
                  al_has(bp_lbls, al_nth(int64_t{1}, ins)),
                  [&]() -> AlVal {
                    return xa_be_a64_bp_next_hits_p(r1, bp_lbls);
                  }
                );
              }
            );
          }();
        }
      );
    }
  );
}

/// True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge.
// local
[[nodiscard]] AlVal xa_be_a64_bp_guard_needed_p(auto xs, auto bp_lbls) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_bp_lbl_guard_p(al_head(xs), al_tail(xs), bp_lbls))) {
    return true;
  } else {
    return xa_be_a64_bp_guard_needed_p(al_tail(xs), bp_lbls);
  }
}

/// Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge.
// local
[[nodiscard]] AlVal xa_be_a64_bp_guard_insert(auto xs, auto bp_lbls, auto tok, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_truthy(xa_be_a64_bp_lbl_guard_p(ins, r1, bp_lbls))) {
      return xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, al_cons(tok, al_cons(ins, acc)));
    } else {
      return xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, al_cons(ins, acc));
    }
  }
}

/// Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction.
// local
[[nodiscard]] AlVal xa_be_a64_bp_guard_strip(auto xs, auto tok, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_be_a64_bp_guard_strip(
      al_tail(xs),
      tok,
      al_if(al_eq(ins, tok), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge.
[[nodiscard]] AlVal xa_be_a64_peep_pair_ldst_bp(auto xs, auto fp_only, auto bp_lbls) {
  if (al_truthy(fp_only) || al_is_null(bp_lbls) || (al_len(bp_lbls) == int64_t{0})) {
    return xa_be_a64_peep_pair_ldst_ex_bp(xs, nullptr, fp_only, bp_lbls);
  } else if (!(al_truthy(xa_be_a64_bp_guard_needed_p(xs, bp_lbls)))) {
    return xa_be_a64_peep_pair_ldst_ex_bp(xs, nullptr, fp_only, bp_lbls);
  } else {
    const auto tok = al_list(al_sym("nop"));
    return xa_be_a64_bp_guard_strip(
      xa_be_a64_peep_pair_ldst_ex_bp(
        xa_be_a64_bp_guard_insert(xs, bp_lbls, tok, nullptr),
        nullptr,
        fp_only,
        bp_lbls
      ),
      tok,
      nullptr
    );
  }
}

/// Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_drop_keys_loop(auto ks, auto m, auto drop_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(m, k);
    const auto hit = al_or(
      al_has(drop_m, k),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_is_pair(v)) {
            return (al_has(drop_m, al_nth(int64_t{3}, v)) ||
              ((!(al_is_null(al_nth(int64_t{4}, v)))) && al_has(drop_m, al_nth(int64_t{4}, v))));
          } else {
            return al_has(drop_m, v);
          }
        }();
      }
    );
    return xa_be_a64_peep_drop_keys_loop(
      al_tail(ks),
      m,
      drop_m,
      al_if(al_truthy(hit), [&]() { return acc; }, [&]() { return al_put(acc, k, v); })
    );
  }
}

/// Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed.
[[nodiscard]] AlVal xa_be_a64_peep_drop_keys(auto m, auto drop_m) {
  if (al_is_null(m) ||
    al_is_null(drop_m) ||
    (al_len(m) == int64_t{0}) ||
    (al_len(drop_m) == int64_t{0})) {
    return m;
  } else {
    return xa_be_a64_peep_drop_keys_loop(al_map_keys(m), m, drop_m, AlMap{});
  }
}

/// Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`.
[[nodiscard]] AlVal xa_be_a64_peep_thread_jmps_bp(auto ir_list, auto bp_lbls) {
  const auto r = xa_be_a64_peep_build_jmp_map_ex(ir_list, AlMap{}, AlMap{}, nullptr);
  const auto jm = xa_be_a64_peep_drop_keys(al_nth(int64_t{0}, r), bp_lbls);
  const auto cm = xa_be_a64_peep_drop_keys(al_nth(int64_t{1}, r), bp_lbls);
  const auto has_jm = (al_len(jm) > int64_t{0});
  const auto has_cm = (al_len(cm) > int64_t{0});
  if (al_truthy(has_jm) || al_truthy(has_cm) || al_truthy(al_nth(int64_t{2}, r))) {
    return xa_be_a64_peep_rewrite_jmps_ex(
      ir_list,
      al_if(al_truthy(has_jm), [&]() { return jm; }, [&]() { return nullptr; }),
      al_if(al_truthy(has_cm), [&]() { return cm; }, [&]() { return nullptr; }),
      nullptr
    );
  } else {
    return ir_list;
  }
}

/// Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
/// unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
/// When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
[[nodiscard]] AlVal xa_be_a64_peephole_core_sv_bp(auto ir_list, auto safe_slot_min, auto has_jtbl_p, auto call_use_m, auto sv_m, auto raw_mv_p, auto bp_lbls) {
  if (al_is_null(ir_list)) {
    return ir_list;
  } else {
    const auto ir0 = al_if(al_truthy(has_jtbl_p), [&]() { return ir_list; }, [&]() { return xa_be_a64_peep_rotate_loops(ir_list, nullptr); });
    const auto ir1 = xa_be_a64_peep_thread_jmps_bp(ir0, bp_lbls);
    const auto info = xa_be_a64_peep_label_info_ex(ir1, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{});
    const auto ir1s = xa_be_a64_peep_strip_unref_lbls(ir1, al_nth(int64_t{0}, info));
    const auto x16_ok = (!(al_truthy(xa_be_a64_peep_x16_ue_p(ir1s, nullptr))));
    const auto cfg = std::vector<AlVal>{
      al_nth(int64_t{0}, info),
      al_nth(int64_t{1}, info),
      al_if(al_truthy(raw_mv_p), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{2}, info); }),
      al_nth(int64_t{3}, info),
      sv_m,
      x16_ok,
    };
    const auto ir2 = xa_be_a64_peep_run_r6(
      ir1s,
      cfg,
      safe_slot_min,
      xa_be_a64_peep_fpd_env(ir1s, safe_slot_min),
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_cons(nullptr, nullptr),
      nullptr,
      nullptr,
      AlMap{},
      nullptr
    );
    const auto ir2d = xa_be_a64_peep_strip_dead_blks(ir2);
    const auto flag_m2 = al_nth(int64_t{1}, xa_be_a64_peep_label_info_ex(ir2d, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto ir3 = xa_be_a64_peep_dce_retarget_ex(ir2d, flag_m2, call_use_m, raw_mv_p);
    return xa_be_a64_peep_mvclr_opt(ir3, sv_m);
  }
}

/// Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
/// Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
[[nodiscard]] AlVal xa_be_a64_stream_new(auto start_pos, auto seed_gtbl) {
  return al_list(
    start_pos,
    al_if(al_is_null(seed_gtbl), [&]() { return AlMap{}; }, [&]() { return seed_gtbl; }),
    nullptr,
    nullptr,
    int64_t{0},
    nullptr
  );
}

/// Collect string labels defined inside a single function so inter-function branches can be identified.
[[nodiscard]] AlVal xa_be_a64_fn_collect_str_lbls(auto forms, auto tbl) {
  if (al_is_null(forms)) {
    return tbl;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("lbl")) && al_is_str(al_nth(int64_t{1}, f))) {
      return xa_be_a64_fn_collect_str_lbls(al_tail(forms), al_put(tbl, al_nth(int64_t{1}, f), true));
    } else {
      return xa_be_a64_fn_collect_str_lbls(al_tail(forms), tbl);
    }
  }
}

/// Check whether any conditional branch targets an external string label outside `fn-str-lbls`.
[[nodiscard]] AlVal xa_be_a64_fn_has_ext_br_p(auto forms, auto fn_str_lbls) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    const auto op = al_head(f);
    if ((al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
      al_is_str(al_nth(int64_t{2}, f)) &&
      (!(al_has(fn_str_lbls, al_nth(int64_t{2}, f))))) {
      return true;
    } else if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
      al_is_str(al_nth(int64_t{3}, f)) &&
      (!(al_has(fn_str_lbls, al_nth(int64_t{3}, f))))) {
      return true;
    } else {
      return xa_be_a64_fn_has_ext_br_p(al_tail(forms), fn_str_lbls);
    }
  }
}

/// Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs.
[[nodiscard]] AlVal xa_be_a64_fn_widen_ext_br_loop(auto forms, auto fn_str_lbls, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto op = al_head(f);
    const auto nf = [&]() -> AlVal {
      if ((al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
        al_is_str(al_nth(int64_t{2}, f)) &&
        (!(al_has(fn_str_lbls, al_nth(int64_t{2}, f))))) {
        return al_list(
          [&]() -> AlVal {
            const auto xar_case_k = op;
            if (al_equal(xar_case_k, al_sym("bcond"))) {
              return al_sym("bcond-far");
            } else if (al_equal(xar_case_k, al_sym("cbz"))) {
              return al_sym("cbz-far");
            } else {
              return al_sym("cbnz-far");
            }
          }(),
          al_nth(int64_t{1}, f),
          al_nth(int64_t{2}, f)
        );
      } else if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
        al_is_str(al_nth(int64_t{3}, f)) &&
        (!(al_has(fn_str_lbls, al_nth(int64_t{3}, f))))) {
        return al_list(
          (al_eq(op, al_sym("tbz")) ? al_sym("tbz-far") : al_sym("tbnz-far")),
          al_nth(int64_t{1}, f),
          al_nth(int64_t{2}, f),
          al_nth(int64_t{3}, f)
        );
      } else {
        return f;
      }
    }();
    return xa_be_a64_fn_widen_ext_br_loop(al_tail(forms), fn_str_lbls, al_cons(nf, acc));
  }
}

/// Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions.
[[nodiscard]] AlVal xa_be_a64_fn_widen_ext_br(auto forms, auto fn_str_lbls, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_a64_fn_has_ext_br_p(forms, fn_str_lbls))))) {
    return forms;
  } else {
    return xa_be_a64_fn_widen_ext_br_loop(forms, fn_str_lbls, acc);
  }
}

/// Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`.
[[nodiscard]] AlVal xa_be_a64_fn_bind_pending(auto pending, auto pos, auto vbase, auto ltbl, auto fn_gtbl, auto sdefs) {
  if (al_is_null(pending)) {
    return al_list(ltbl, fn_gtbl, sdefs);
  } else {
    const auto nm = al_head(pending);
    const auto vaddr = (vbase + pos);
    if (al_is_int(nm)) {
      if (al_has(ltbl, nm)) {
        throw std::runtime_error(al_str(al_cat("Duplicate AArch64 local label: ", al_str(nm))));
      } else {
        return xa_be_a64_fn_bind_pending(
          al_tail(pending),
          pos,
          vbase,
          al_put(ltbl, nm, al_cons(vaddr, true)),
          fn_gtbl,
          sdefs
        );
      }
    } else if (al_has(fn_gtbl, nm)) {
      throw std::runtime_error(al_str(al_cat("Duplicate AArch64 label: ", al_str(nm))));
    } else {
      return xa_be_a64_fn_bind_pending(
        al_tail(pending),
        pos,
        vbase,
        ltbl,
        al_put(fn_gtbl, nm, al_cons(vaddr, true)),
        al_cons(al_cons(nm, pos), sdefs)
      );
    }
  }
}

/// Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
/// within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
// local
[[nodiscard]] AlVal xa_be_a64_ext_br_short_tgt(auto lbl, auto fn_vaddr, auto gtbl) {
  if (al_is_null(gtbl)) {
    return nullptr;
  } else {
    const auto e0 = al_if(al_has(gtbl, lbl), [&]() { return al_get(gtbl, lbl); }, [&]() { return nullptr; });
    if ((!al_is_null(e0)) &&
      al_truthy(al_tail(e0)) &&
      (fn_vaddr >= al_head(e0)) &&
      ((fn_vaddr - al_head(e0)) <= int64_t{900000})) {
      return lbl;
    } else {
      const auto vk = al_cat(".L_a64ven_", lbl);
      const auto e1 = al_if(al_has(gtbl, vk), [&]() { return al_get(gtbl, vk); }, [&]() { return nullptr; });
      if ((!al_is_null(e1)) &&
        al_truthy(al_tail(e1)) &&
        (fn_vaddr >= al_head(e1)) &&
        ((fn_vaddr - al_head(e1)) <= int64_t{900000})) {
        return vk;
      } else {
        return nullptr;
      }
    }
  }
}

/// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
/// sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
// local
[[nodiscard]] AlVal xa_be_a64_fn_layout_loop_ext(auto forms, auto pos, auto vbase, auto pending, auto ltbl, auto fn_gtbl, auto sdefs, auto fn_str_lbls, auto fn_vaddr, auto gtbl_in) {
  if (al_is_null(forms)) {
    if (al_is_null(pending)) {
      return al_list(pos, ltbl, fn_gtbl, sdefs);
    } else {
      const auto bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
      return al_list(pos, al_nth(int64_t{0}, bs), al_nth(int64_t{1}, bs), al_nth(int64_t{2}, bs));
    }
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_fn_layout_loop_ext(
        al_tail(forms),
        pos,
        vbase,
        al_cons(al_head(al_tail(form)), pending),
        ltbl,
        fn_gtbl,
        sdefs,
        fn_str_lbls,
        fn_vaddr,
        gtbl_in
      );
    } else if (al_eq(op, al_sym("align8")) ||
      al_eq(op, al_sym("align16")) ||
      al_eq(op, al_sym("align32"))) {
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
      return xa_be_a64_fn_layout_loop_ext(
        al_tail(forms),
        al_fx_add(pos, pad),
        vbase,
        pending,
        ltbl,
        fn_gtbl,
        sdefs,
        fn_str_lbls,
        fn_vaddr,
        gtbl_in
      );
    } else if (al_eq(op, al_sym("zeros"))) {
      const auto cnt = al_head(al_tail(form));
      const auto sz = al_if((cnt > int64_t{0}), [&]() { return xa_be_a64_align_up(cnt, int64_t{4}); }, [&]() { return int64_t{0}; });
      return xa_be_a64_fn_layout_loop_ext(
        al_tail(forms),
        al_fx_add(pos, sz),
        vbase,
        pending,
        ltbl,
        fn_gtbl,
        sdefs,
        fn_str_lbls,
        fn_vaddr,
        gtbl_in
      );
    } else {
      if (!((pos & int64_t{3}) == int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Unaligned AArch64 instruction at ", al_str(pos))));
      } else {
        const auto sz = [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
            return int64_t{8};
          } else if (al_equal(xar_case_k, al_sym("qs-chk"))) {
            return int64_t{12};
          } else if (al_equal(xar_case_k, al_sym("bcond"))) {
            const auto lbl = al_nth(int64_t{2}, form);
            if (al_is_str(lbl) && (!(al_has(fn_str_lbls, lbl)))) {
              if ((xa_be_a64_cc_code(al_nth(int64_t{1}, form)) < int64_t{14}) &&
                (!(al_is_null(xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in))))) {
                return int64_t{4};
              } else {
                return int64_t{8};
              }
            } else {
              return int64_t{4};
            }
          } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
            const auto lbl = al_nth(int64_t{2}, form);
            if (al_is_str(lbl) && (!(al_has(fn_str_lbls, lbl)))) {
              if (!(al_is_null(xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in)))) {
                return int64_t{4};
              } else {
                return int64_t{8};
              }
            } else {
              return int64_t{4};
            }
          } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
            const auto lbl = al_nth(int64_t{3}, form);
            if (al_is_str(lbl) && (!(al_has(fn_str_lbls, lbl)))) {
              return int64_t{8};
            } else {
              return int64_t{4};
            }
          } else {
            return int64_t{4};
          }
        }();
        if (al_is_null(pending)) {
          return xa_be_a64_fn_layout_loop_ext(
            al_tail(forms),
            al_fx_add(pos, sz),
            vbase,
            nullptr,
            ltbl,
            fn_gtbl,
            sdefs,
            fn_str_lbls,
            fn_vaddr,
            gtbl_in
          );
        } else {
          const auto bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
          return xa_be_a64_fn_layout_loop_ext(
            al_tail(forms),
            al_fx_add(pos, sz),
            vbase,
            nullptr,
            al_nth(int64_t{0}, bs),
            al_nth(int64_t{1}, bs),
            al_nth(int64_t{2}, bs),
            fn_str_lbls,
            fn_vaddr,
            gtbl_in
          );
        }
      }
    }
  }
}

/// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly.
[[nodiscard]] AlVal xa_be_a64_fn_layout_loop(auto forms, auto pos, auto vbase, auto pending, auto ltbl, auto fn_gtbl, auto sdefs) {
  if (al_is_null(forms)) {
    if (al_is_null(pending)) {
      return al_list(pos, ltbl, fn_gtbl, sdefs);
    } else {
      const auto bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
      return al_list(pos, al_nth(int64_t{0}, bs), al_nth(int64_t{1}, bs), al_nth(int64_t{2}, bs));
    }
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_fn_layout_loop(
        al_tail(forms),
        pos,
        vbase,
        al_cons(al_nth(int64_t{1}, form), pending),
        ltbl,
        fn_gtbl,
        sdefs
      );
    } else if (al_eq(op, al_sym("align8")) ||
      al_eq(op, al_sym("align16")) ||
      al_eq(op, al_sym("align32"))) {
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
      return xa_be_a64_fn_layout_loop(
        al_tail(forms),
        al_fx_add(pos, pad),
        vbase,
        pending,
        ltbl,
        fn_gtbl,
        sdefs
      );
    } else if (al_eq(op, al_sym("zeros"))) {
      const auto cnt = al_nth(int64_t{1}, form);
      const auto sz = al_if((cnt > int64_t{0}), [&]() { return xa_be_a64_align_up(cnt, int64_t{4}); }, [&]() { return int64_t{0}; });
      return xa_be_a64_fn_layout_loop(
        al_tail(forms),
        al_fx_add(pos, sz),
        vbase,
        pending,
        ltbl,
        fn_gtbl,
        sdefs
      );
    } else {
      if (!((pos & int64_t{3}) == int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Unaligned AArch64 instruction at ", al_str(pos))));
      } else {
        const auto sz = [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
            return int64_t{8};
          } else if (al_equal(xar_case_k, al_sym("qs-chk"))) {
            return int64_t{12};
          } else {
            return int64_t{4};
          }
        }();
        if (al_is_null(pending)) {
          return xa_be_a64_fn_layout_loop(
            al_tail(forms),
            al_fx_add(pos, sz),
            vbase,
            nullptr,
            ltbl,
            fn_gtbl,
            sdefs
          );
        } else {
          const auto bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
          return xa_be_a64_fn_layout_loop(
            al_tail(forms),
            al_fx_add(pos, sz),
            vbase,
            nullptr,
            al_nth(int64_t{0}, bs),
            al_nth(int64_t{1}, bs),
            al_nth(int64_t{2}, bs)
          );
        }
      }
    }
  }
}

/// Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout.
[[nodiscard]] AlVal xa_be_a64_fn_has_oob_tbz_p(auto forms, auto pos, auto vbase, auto ltbl, auto fn_gtbl) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto sz = [&]() -> AlVal {
      if (al_eq(op, al_sym("zeros"))) {
        if (al_nth(int64_t{1}, form) > int64_t{0}) {
          return xa_be_a64_align_up(al_nth(int64_t{1}, form), int64_t{4});
        } else {
          return int64_t{0};
        }
      } else {
        return xa_be_a64_form_size(form, pos);
      }
    }();
    if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
      al_truthy([&]() -> AlVal {
        const auto lbl = al_nth(int64_t{3}, form);
        const auto tbl = al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return fn_gtbl; });
        const auto delta = (xa_be_a64_lookup_lbl(lbl, tbl, true) - (vbase + pos));
        return ((delta < int64_t{-32768}) || (delta >= int64_t{32768}));
      }())) {
      return true;
    } else {
      return xa_be_a64_fn_has_oob_tbz_p(al_tail(forms), (pos + sz), vbase, ltbl, fn_gtbl);
    }
  }
}

/// Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly.
[[nodiscard]] AlVal xa_be_a64_fn_widen_bcond_loop(auto forms, auto pos, auto vbase, auto ltbl, auto fn_gtbl, auto changed, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(changed, al_reverse(acc));
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto sz = [&]() -> AlVal {
      if (al_eq(op, al_sym("zeros"))) {
        if (al_nth(int64_t{1}, form) > int64_t{0}) {
          return xa_be_a64_align_up(al_nth(int64_t{1}, form), int64_t{4});
        } else {
          return int64_t{0};
        }
      } else {
        return xa_be_a64_form_size(form, pos);
      }
    }();
    if (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
      const auto lbl = al_nth(int64_t{2}, form);
      const auto tbl = al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return fn_gtbl; });
      const auto tgt = xa_be_a64_lookup_lbl(lbl, tbl, true);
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
        return xa_be_a64_fn_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          ltbl,
          fn_gtbl,
          true,
          al_cons(al_list(far_op, al_nth(int64_t{1}, form), lbl), acc)
        );
      } else {
        return xa_be_a64_fn_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          ltbl,
          fn_gtbl,
          changed,
          al_cons(form, acc)
        );
      }
    } else if (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) {
      const auto lbl = al_nth(int64_t{3}, form);
      const auto tbl = al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return fn_gtbl; });
      const auto tgt = xa_be_a64_lookup_lbl(lbl, tbl, true);
      const auto delta = (tgt - (vbase + pos));
      if ((delta < int64_t{-32768}) || (delta >= int64_t{32768})) {
        const auto far_op = (al_eq(op, al_sym("tbz")) ? al_sym("tbz-far") : al_sym("tbnz-far"));
        return xa_be_a64_fn_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          ltbl,
          fn_gtbl,
          true,
          al_cons(al_list(far_op, al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), lbl), acc)
        );
      } else {
        return xa_be_a64_fn_widen_bcond_loop(
          al_tail(forms),
          (pos + sz),
          vbase,
          ltbl,
          fn_gtbl,
          changed,
          al_cons(form, acc)
        );
      }
    } else {
      return xa_be_a64_fn_widen_bcond_loop(
        al_tail(forms),
        (pos + sz),
        vbase,
        ltbl,
        fn_gtbl,
        changed,
        al_cons(form, acc)
      );
    }
  }
}

/// Run per-function layout + branch-widening fixpoint using split local/global label tables.
[[nodiscard]] AlVal xa_be_a64_fn_layout_fixpoint(auto forms, auto start_pos, auto vbase, auto gtbl, auto sdefs) {
  const auto lay = xa_be_a64_fn_layout_loop(forms, start_pos, vbase, nullptr, AlMap{}, gtbl, sdefs);
  const auto end_pos = al_nth(int64_t{0}, lay);
  const auto ltbl = al_nth(int64_t{1}, lay);
  const auto fn_gtbl = al_nth(int64_t{2}, lay);
  const auto sdefs1 = al_nth(int64_t{3}, lay);
  const auto span = (end_pos - start_pos);
  if (span < int64_t{32768}) {
    return al_list(end_pos, ltbl, fn_gtbl, sdefs1, forms);
  } else if ((span < int64_t{1048576}) &&
    (!(al_truthy(xa_be_a64_fn_has_oob_tbz_p(forms, start_pos, vbase, ltbl, fn_gtbl))))) {
    return al_list(end_pos, ltbl, fn_gtbl, sdefs1, forms);
  } else {
    const auto wr = xa_be_a64_fn_widen_bcond_loop(forms, start_pos, vbase, ltbl, fn_gtbl, nullptr, nullptr);
    if (al_truthy(al_head(wr))) {
      return xa_be_a64_fn_layout_fixpoint(al_tail(wr), start_pos, vbase, gtbl, sdefs);
    } else {
      return al_list(end_pos, ltbl, fn_gtbl, sdefs1, forms);
    }
  }
}

/// Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation.
[[nodiscard]] AlVal xa_be_a64_fn_enc_rel_br(auto base, auto lbl, auto pc_vaddr, auto ltbl, auto gtbl, auto widx, auto acc, auto rels) {
  const auto is_num = al_is_int(lbl);
  const auto tbl = al_if(al_truthy(is_num), [&]() { return ltbl; }, [&]() { return gtbl; });
  if (al_truthy(is_num) || al_has(tbl, lbl)) {
    const auto w = xa_be_a64_branch_word(base, lbl, pc_vaddr, tbl);
    return al_cons(al_cons(xa_pk_u32(w), acc), rels);
  } else {
    return al_cons(al_cons(xa_pk_u32(int64_t{0}), acc), al_cons(al_list(al_sym("b26"), widx, lbl, base), rels));
  }
}

/// Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`.
// local
[[nodiscard]] AlVal xa_be_a64_fn_enc_bcond_far(auto cc, auto lbl, auto pos, auto fenv, auto widx, auto acc, auto rels) {
  if (xa_be_a64_cc_code(cc) >= int64_t{14}) {
    const auto pr = xa_be_a64_fn_enc_rel_br(
      int64_t{335544320},
      lbl,
      al_fx_add(al_at_c<0>(fenv), pos),
      al_at_c<1>(fenv),
      al_at_c<2>(fenv),
      widx,
      acc,
      rels
    );
    return al_cons(al_cons(xa_pk_u32(int64_t{3573751839LL}), al_head(pr)), al_tail(pr));
  } else {
    const auto inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
    const auto w0 = xa_be_a64_u32((int64_t{1409286144} | (al_shl(int64_t{2}, int64_t{5}) | inv)));
    return xa_be_a64_fn_enc_rel_br(
      int64_t{335544320},
      lbl,
      al_fx_add(al_fx_add(al_at_c<0>(fenv), pos), int64_t{4}),
      al_at_c<1>(fenv),
      al_at_c<2>(fenv),
      al_fx_add(widx, int64_t{1}),
      al_cons(xa_pk_u32(w0), acc),
      rels
    );
  }
}

/// Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
/// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
[[nodiscard]] AlVal xa_be_a64_fn_enc_bcond_ext(auto form, auto pos, auto fenv, auto acc, auto rels, auto widx, auto ven_gtbl) {
  const auto cc = al_head(al_tail(form));
  const auto lbl = al_nth(int64_t{2}, form);
  const auto vbase = al_at_c<0>(fenv);
  const auto fn_str = al_at_c<3>(fenv);
  if ((!al_is_null(fn_str)) && al_is_str(lbl) && (!(al_has(fn_str, lbl)))) {
    const auto gtbl_in = al_at_c<5>(fenv);
    const auto stgt = al_if((xa_be_a64_cc_code(cc) < int64_t{14}), [&]() { return xa_be_a64_ext_br_short_tgt(lbl, al_at_c<4>(fenv), gtbl_in); }, [&]() { return nullptr; });
    if (!al_is_null(stgt)) {
      const auto w = xa_be_a64_inst_word(al_list(al_sym("bcond"), cc, stgt), al_fx_add(vbase, pos), gtbl_in);
      return al_list(
        al_fx_add(pos, int64_t{4}),
        al_cons(xa_pk_u32(w), acc),
        rels,
        al_fx_add(widx, int64_t{1}),
        ven_gtbl
      );
    } else {
      const auto pr = xa_be_a64_fn_enc_bcond_far(cc, lbl, pos, fenv, widx, acc, rels);
      const auto vg1 = al_if((xa_be_a64_cc_code(cc) < int64_t{14}), [&]() { return al_put(ven_gtbl, al_cat(".L_a64ven_", lbl), al_cons(al_fx_add(vbase, al_fx_add(pos, int64_t{4})), true)); }, [&]() { return ven_gtbl; });
      return al_list(
        al_fx_add(pos, int64_t{8}),
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{2}),
        vg1
      );
    }
  } else {
    const auto tbl = al_if(al_is_int(lbl), [&]() { return al_at_c<1>(fenv); }, [&]() { return al_at_c<2>(fenv); });
    const auto w = xa_be_a64_inst_word(form, al_fx_add(vbase, pos), tbl);
    return al_list(
      al_fx_add(pos, int64_t{4}),
      al_cons(xa_pk_u32(w), acc),
      rels,
      al_fx_add(widx, int64_t{1}),
      ven_gtbl
    );
  }
}

/// Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
/// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
[[nodiscard]] AlVal xa_be_a64_fn_enc_cbz_ext(auto form, auto pos, auto fenv, auto acc, auto rels, auto widx, auto ven_gtbl) {
  const auto op = al_head(form);
  const auto lbl = al_nth(int64_t{2}, form);
  const auto vbase = al_at_c<0>(fenv);
  const auto fn_str = al_at_c<3>(fenv);
  if ((!al_is_null(fn_str)) && al_is_str(lbl) && (!(al_has(fn_str, lbl)))) {
    const auto gtbl_in = al_at_c<5>(fenv);
    const auto stgt = xa_be_a64_ext_br_short_tgt(lbl, al_at_c<4>(fenv), gtbl_in);
    if (!al_is_null(stgt)) {
      const auto w = xa_be_a64_inst_word(
        al_list(op, al_head(al_tail(form)), stgt),
        al_fx_add(vbase, pos),
        gtbl_in
      );
      return al_list(
        al_fx_add(pos, int64_t{4}),
        al_cons(xa_pk_u32(w), acc),
        rels,
        al_fx_add(widx, int64_t{1}),
        ven_gtbl
      );
    } else {
      const auto inv_base = (al_eq(op, al_sym("cbnz")) ? int64_t{3019898880LL} : int64_t{3036676096LL});
      const auto r = xa_be_a64_chk_reg31(al_head(al_tail(form)), "cbz rt");
      const auto w0 = xa_be_a64_u32((inv_base | (al_shl(int64_t{2}, int64_t{5}) | r)));
      const auto pr = xa_be_a64_fn_enc_rel_br(
        int64_t{335544320},
        lbl,
        al_fx_add(al_fx_add(vbase, pos), int64_t{4}),
        al_at_c<1>(fenv),
        al_at_c<2>(fenv),
        al_fx_add(widx, int64_t{1}),
        al_cons(xa_pk_u32(w0), acc),
        rels
      );
      const auto vg1 = al_put(ven_gtbl, al_cat(".L_a64ven_", lbl), al_cons(al_fx_add(vbase, al_fx_add(pos, int64_t{4})), true));
      return al_list(
        al_fx_add(pos, int64_t{8}),
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{2}),
        vg1
      );
    }
  } else {
    const auto tbl = al_if(al_is_int(lbl), [&]() { return al_at_c<1>(fenv); }, [&]() { return al_at_c<2>(fenv); });
    const auto w = xa_be_a64_inst_word(form, al_fx_add(vbase, pos), tbl);
    return al_list(
      al_fx_add(pos, int64_t{4}),
      al_cons(xa_pk_u32(w), acc),
      rels,
      al_fx_add(widx, int64_t{1}),
      ven_gtbl
    );
  }
}

/// Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers.
// local
[[nodiscard]] AlVal xa_be_a64_fn_encode_loop_env(auto forms, auto pos, auto fenv, auto acc, auto rels, auto widx, auto ven_gtbl) {
  if (al_is_null(forms)) {
    return al_list(acc, rels, widx, ven_gtbl);
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_fn_encode_loop_env(al_tail(forms), pos, fenv, acc, rels, widx, ven_gtbl);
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
      const auto nw = al_shr(pad, int64_t{2});
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, pad),
        fenv,
        xa_be_a64_push_nops_enc(nw, acc),
        rels,
        al_fx_add(widx, nw),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("zeros"))) {
      const auto cnt = al_head(al_tail(form));
      const auto nw = al_if((cnt > int64_t{0}), [&]() { return al_shr(xa_be_a64_align_up(cnt, int64_t{4}), int64_t{2}); }, [&]() { return int64_t{0}; });
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, al_shl(nw, int64_t{2})),
        fenv,
        xa_be_a64_push_nops_enc(nw, acc),
        rels,
        al_fx_add(widx, nw),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
      const auto albl = al_nth(int64_t{2}, form);
      const auto arel = [&]() -> AlVal {
        if (al_is_int(albl)) {
          return al_list(
            al_sym("adrp2-off"),
            widx,
            (xa_be_a64_lookup_lbl(albl, al_at_c<1>(fenv), nullptr) - al_at_c<0>(fenv)),
            al_head(al_tail(form))
          );
        } else {
          return al_list(al_sym("adrp2"), widx, albl, al_head(al_tail(form)));
        }
      }();
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_cons(xa_pk_u32(int64_t{0}), al_cons(xa_pk_u32(int64_t{0}), acc)),
        al_cons(arel, rels),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      const auto albl = al_nth(int64_t{2}, form);
      const auto extra = al_cons(al_head(al_tail(form)), al_nth(int64_t{3}, form));
      const auto arel = [&]() -> AlVal {
        if (al_is_int(albl)) {
          return al_list(
            al_sym("adrp2-add-off"),
            widx,
            (xa_be_a64_lookup_lbl(albl, al_at_c<1>(fenv), nullptr) - al_at_c<0>(fenv)),
            extra
          );
        } else {
          return al_list(al_sym("adrp2-add"), widx, albl, extra);
        }
      }();
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_cons(xa_pk_u32(int64_t{0}), al_cons(xa_pk_u32(int64_t{0}), acc)),
        al_cons(arel, rels),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      const auto albl = al_nth(int64_t{2}, form);
      const auto arel = [&]() -> AlVal {
        if (al_is_int(albl)) {
          return al_list(
            al_sym("adrp2-ldr-off"),
            widx,
            (xa_be_a64_lookup_lbl(albl, al_at_c<1>(fenv), nullptr) - al_at_c<0>(fenv)),
            al_head(al_tail(form))
          );
        } else {
          return al_list(al_sym("adrp2-ldr"), widx, albl, al_head(al_tail(form)));
        }
      }();
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_cons(xa_pk_u32(int64_t{0}), al_cons(xa_pk_u32(int64_t{0}), acc)),
        al_cons(arel, rels),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      const auto albl = al_nth(int64_t{3}, form);
      const auto extra = al_cons(al_head(al_tail(form)), al_nth(int64_t{2}, form));
      const auto arel = [&]() -> AlVal {
        if (al_is_int(albl)) {
          return al_list(
            al_sym("adrp2-str-off"),
            widx,
            (xa_be_a64_lookup_lbl(albl, al_at_c<1>(fenv), nullptr) - al_at_c<0>(fenv)),
            extra
          );
        } else {
          return al_list(al_sym("adrp2-str"), widx, albl, extra);
        }
      }();
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_cons(xa_pk_u32(int64_t{0}), al_cons(xa_pk_u32(int64_t{0}), acc)),
        al_cons(arel, rels),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("qs-chk"))) {
      const auto w_stp = xa_pk_u32(
        xa_be_a64_inst_word(
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          int64_t{0},
          nullptr
        )
      );
      const auto w_ldp = xa_pk_u32(
        xa_be_a64_inst_word(
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          int64_t{0},
          nullptr
        )
      );
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{12}),
        fenv,
        al_cons(w_ldp, al_cons(xa_pk_u32(int64_t{0}), al_cons(w_stp, acc))),
        al_cons(al_list(al_sym("qs-chk"), widx, al_head(al_tail(form)), nullptr), rels),
        al_fx_add(widx, int64_t{3}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("bcond-far"))) {
      const auto pr = xa_be_a64_fn_enc_bcond_far(
        al_head(al_tail(form)),
        al_nth(int64_t{2}, form),
        pos,
        fenv,
        widx,
        acc,
        rels
      );
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
      const auto inv_base = (al_eq(op, al_sym("cbnz-far")) ? int64_t{3019898880LL} : int64_t{3036676096LL});
      const auto r = xa_be_a64_chk_reg31(al_head(al_tail(form)), "cbz rt");
      const auto w0 = xa_be_a64_u32((inv_base | (al_shl(int64_t{2}, int64_t{5}) | r)));
      const auto pr = xa_be_a64_fn_enc_rel_br(
        int64_t{335544320},
        al_nth(int64_t{2}, form),
        al_fx_add(al_fx_add(al_at_c<0>(fenv), pos), int64_t{4}),
        al_at_c<1>(fenv),
        al_at_c<2>(fenv),
        al_fx_add(widx, int64_t{1}),
        al_cons(xa_pk_u32(w0), acc),
        rels
      );
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto inv_base = (al_eq(op, al_sym("tbnz-far")) ? int64_t{905969664} : int64_t{922746880});
      const auto b = xa_be_a64_chk_u(al_nth(int64_t{2}, form), int64_t{63}, "tbz bit");
      const auto b5 = al_shr(b, int64_t{5});
      const auto b40 = (b & int64_t{31});
      const auto r = xa_be_a64_chk_reg31(al_head(al_tail(form)), "tbz rt");
      const auto w0 = xa_be_a64_u32((inv_base | (al_shl(b5, int64_t{31}) | (al_shl(b40, int64_t{19}) | (al_shl(int64_t{2}, int64_t{5}) | r)))));
      const auto pr = xa_be_a64_fn_enc_rel_br(
        int64_t{335544320},
        al_nth(int64_t{3}, form),
        al_fx_add(al_fx_add(al_at_c<0>(fenv), pos), int64_t{4}),
        al_at_c<1>(fenv),
        al_at_c<2>(fenv),
        al_fx_add(widx, int64_t{1}),
        al_cons(xa_pk_u32(w0), acc),
        rels
      );
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{8}),
        fenv,
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{2}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
      const auto base = (al_eq(op, al_sym("b")) ? int64_t{335544320} : int64_t{2483027968LL});
      const auto pr = xa_be_a64_fn_enc_rel_br(
        base,
        al_head(al_tail(form)),
        al_fx_add(al_at_c<0>(fenv), pos),
        al_at_c<1>(fenv),
        al_at_c<2>(fenv),
        widx,
        acc,
        rels
      );
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{4}),
        fenv,
        al_head(pr),
        al_tail(pr),
        al_fx_add(widx, int64_t{1}),
        ven_gtbl
      );
    } else if (al_equal(xar_case_k, al_sym("bcond"))) {
      const auto er = xa_be_a64_fn_enc_bcond_ext(form, pos, fenv, acc, rels, widx, ven_gtbl);
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_nth(int64_t{0}, er),
        fenv,
        al_nth(int64_t{1}, er),
        al_nth(int64_t{2}, er),
        al_nth(int64_t{3}, er),
        al_nth(int64_t{4}, er)
      );
    } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      const auto er = xa_be_a64_fn_enc_cbz_ext(form, pos, fenv, acc, rels, widx, ven_gtbl);
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_nth(int64_t{0}, er),
        fenv,
        al_nth(int64_t{1}, er),
        al_nth(int64_t{2}, er),
        al_nth(int64_t{3}, er),
        al_nth(int64_t{4}, er)
      );
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      const auto lbl = al_nth(int64_t{3}, form);
      if ((!al_is_null(al_at_c<3>(fenv))) && al_is_str(lbl) && (!(al_has(al_at_c<3>(fenv), lbl)))) {
        const auto inv_base = (al_eq(op, al_sym("tbnz")) ? int64_t{905969664} : int64_t{922746880});
        const auto b = xa_be_a64_chk_u(al_nth(int64_t{2}, form), int64_t{63}, "tbz bit");
        const auto b5 = al_shr(b, int64_t{5});
        const auto b40 = (b & int64_t{31});
        const auto r = xa_be_a64_chk_reg31(al_head(al_tail(form)), "tbz rt");
        const auto w0 = xa_be_a64_u32((inv_base | (al_shl(b5, int64_t{31}) | (al_shl(b40, int64_t{19}) | (al_shl(int64_t{2}, int64_t{5}) | r)))));
        const auto pr = xa_be_a64_fn_enc_rel_br(
          int64_t{335544320},
          lbl,
          al_fx_add(al_fx_add(al_at_c<0>(fenv), pos), int64_t{4}),
          al_at_c<1>(fenv),
          al_at_c<2>(fenv),
          al_fx_add(widx, int64_t{1}),
          al_cons(xa_pk_u32(w0), acc),
          rels
        );
        return xa_be_a64_fn_encode_loop_env(
          al_tail(forms),
          al_fx_add(pos, int64_t{8}),
          fenv,
          al_head(pr),
          al_tail(pr),
          al_fx_add(widx, int64_t{2}),
          ven_gtbl
        );
      } else {
        const auto tbl = al_if(al_is_int(lbl), [&]() { return al_at_c<1>(fenv); }, [&]() { return al_at_c<2>(fenv); });
        const auto w = xa_be_a64_inst_word(form, al_fx_add(al_at_c<0>(fenv), pos), tbl);
        return xa_be_a64_fn_encode_loop_env(
          al_tail(forms),
          al_fx_add(pos, int64_t{4}),
          fenv,
          al_cons(xa_pk_u32(w), acc),
          rels,
          al_fx_add(widx, int64_t{1}),
          ven_gtbl
        );
      }
    } else {
      const auto w = xa_be_a64_inst_word(form, al_fx_add(al_at_c<0>(fenv), pos), nullptr);
      return xa_be_a64_fn_encode_loop_env(
        al_tail(forms),
        al_fx_add(pos, int64_t{4}),
        fenv,
        al_cons(xa_pk_u32(w), acc),
        rels,
        al_fx_add(widx, int64_t{1}),
        ven_gtbl
      );
    }
  }
}

/// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
/// reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
// local
[[nodiscard]] AlVal xa_be_a64_fn_encode_loop_ext(auto forms, auto pos, auto vbase, auto ltbl, auto gtbl, auto fn_str_lbls, auto fn_vaddr, auto gtbl_in, auto acc, auto rels, auto widx) {
  return xa_be_a64_fn_encode_loop_env(
    forms,
    pos,
    std::vector<AlVal>{vbase, ltbl, gtbl, fn_str_lbls, fn_vaddr, gtbl_in},
    acc,
    rels,
    widx,
    gtbl
  );
}

/// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations.
[[nodiscard]] AlVal xa_be_a64_fn_encode_loop(auto forms, auto pos, auto vbase, auto ltbl, auto gtbl, auto acc, auto rels, auto widx) {
  const auto r = xa_be_a64_fn_encode_loop_ext(
    forms,
    pos,
    vbase,
    ltbl,
    gtbl,
    nullptr,
    int64_t{0},
    nullptr,
    acc,
    rels,
    widx
  );
  return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
}

/// Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
/// fail closed if any other non-label instruction references a label in `qsl`.
// local
[[nodiscard]] AlVal xa_be_a64_qs_guard_lbls_loop(auto forms, auto qsl, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("adr-ldr-x")) &&
      al_truthy(xa_air_dual_str_mem_p(al_nth(int64_t{2}, f), qsl))) {
      return xa_be_a64_qs_guard_lbls_loop(
        al_tail(forms),
        qsl,
        al_cons(f, al_cons(al_list(al_sym("qs-chk"), al_nth(int64_t{2}, f)), acc))
      );
    } else if (al_is_pair(f) &&
      (!(al_eq(al_head(f), al_sym("lbl")))) &&
      al_truthy(xa_qs_ins_has_p(al_tail(f), qsl))) {
      throw std::runtime_error(al_str(al_cat("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: ", al_str(al_head(f)))));
    } else {
      return xa_be_a64_qs_guard_lbls_loop(al_tail(forms), qsl, al_cons(f, acc));
    }
  }
}

/// Guard static quote loads in one compiled function's IR using the exact static quote labels added between
/// `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
[[nodiscard]] AlVal xa_be_a64_qs_guard_fn_ir(auto forms, auto new_mod, auto old_mod) {
  if (al_truthy(xa_cmod_sandbox_p(new_mod))) {
    return forms;
  } else {
    const auto qsl = xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(old_mod), new_mod, nullptr);
    if (al_is_null(qsl)) {
      return forms;
    } else {
      return xa_be_a64_qs_guard_lbls_loop(forms, qsl, nullptr);
    }
  }
}

/// Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above).
[[nodiscard]] AlVal xa_be_a64_stream_add_fn_ir(auto forms, auto vbase, auto sst) {
  const auto pos = al_nth(int64_t{0}, sst);
  const auto gtbl = al_nth(int64_t{1}, sst);
  const auto acc = al_nth(int64_t{2}, sst);
  const auto rels = al_nth(int64_t{3}, sst);
  const auto widx = al_nth(int64_t{4}, sst);
  const auto sdefs = al_nth(int64_t{5}, sst);
  const auto fn_vaddr = (vbase + pos);
  const auto fn_str_lbls = xa_be_a64_fn_collect_str_lbls(forms, AlMap{});
  const auto lay0 = xa_be_a64_fn_layout_loop_ext(
    forms,
    pos,
    vbase,
    nullptr,
    AlMap{},
    gtbl,
    sdefs,
    fn_str_lbls,
    fn_vaddr,
    gtbl
  );
  const auto end_pos0 = al_nth(int64_t{0}, lay0);
  if ((end_pos0 - pos) < int64_t{32768}) {
    const auto enc = xa_be_a64_fn_encode_loop_ext(
      forms,
      pos,
      vbase,
      al_nth(int64_t{1}, lay0),
      al_nth(int64_t{2}, lay0),
      fn_str_lbls,
      fn_vaddr,
      gtbl,
      acc,
      rels,
      widx
    );
    return al_list(
      end_pos0,
      al_nth(int64_t{3}, enc),
      al_nth(int64_t{0}, enc),
      al_nth(int64_t{1}, enc),
      al_nth(int64_t{2}, enc),
      al_nth(int64_t{3}, lay0)
    );
  } else {
    const auto pforms = xa_be_a64_fn_widen_ext_br(forms, fn_str_lbls, nullptr);
    const auto lay = xa_be_a64_fn_layout_fixpoint(pforms, pos, vbase, gtbl, sdefs);
    const auto end_pos = al_nth(int64_t{0}, lay);
    const auto ltbl = al_nth(int64_t{1}, lay);
    const auto gtbl1 = al_nth(int64_t{2}, lay);
    const auto sdefs1 = al_nth(int64_t{3}, lay);
    const auto wforms = al_nth(int64_t{4}, lay);
    const auto enc = xa_be_a64_fn_encode_loop(wforms, pos, vbase, ltbl, gtbl1, acc, rels, widx);
    return al_list(
      end_pos,
      gtbl1,
      al_nth(int64_t{0}, enc),
      al_nth(int64_t{1}, enc),
      al_nth(int64_t{2}, enc),
      sdefs1
    );
  }
}

/// Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`.
[[nodiscard]] AlVal xa_be_a64_stream_finish_chunk(auto sst) {
  const auto cpos0 = al_nth(int64_t{0}, sst);
  const auto acc0 = al_nth(int64_t{2}, sst);
  const auto cpad = xa_be_a64_align_pad(cpos0, int64_t{32});
  const auto nw = al_div(cpad, int64_t{4});
  const auto cpos = (cpos0 + cpad);
  const auto acc1 = xa_be_a64_push_nops_enc(nw, acc0);
  const auto pvec = al_i64_vec_from_list(al_reverse(acc1));
  const auto rels = al_reverse(al_nth(int64_t{3}, sst));
  const auto sdefs = al_reverse(al_nth(int64_t{5}, sst));
  return al_list(cpos, pvec, rels, sdefs);
}

/// Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table.
[[nodiscard]] AlVal xa_be_a64_shift_sdefs(auto sdefs, auto cvbase, auto gtbl) {
  if (al_is_null(sdefs)) {
    return gtbl;
  } else {
    const auto ent = al_head(sdefs);
    const auto nm = al_head(ent);
    const auto vaddr = (cvbase + al_tail(ent));
    if (al_has(gtbl, nm)) {
      throw std::runtime_error(al_str(al_cat("Duplicate AArch64 label: ", al_str(nm))));
    } else {
      return xa_be_a64_shift_sdefs(al_tail(sdefs), cvbase, al_put(gtbl, nm, al_cons(vaddr, true)));
    }
  }
}

/// Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table.
[[nodiscard]] AlVal xa_be_a64_shift_chunks_loop(auto chunks, auto pos, auto vbase, auto gtbl, auto rev_placed) {
  if (al_is_null(chunks)) {
    return al_list(pos, gtbl, al_reverse(rev_placed));
  } else {
    const auto ch = al_head(chunks);
    const auto cpos = al_nth(int64_t{0}, ch);
    const auto pvec = al_nth(int64_t{1}, ch);
    const auto rels = al_nth(int64_t{2}, ch);
    const auto sdefs = al_nth(int64_t{3}, ch);
    const auto cvbase = (vbase + pos);
    const auto gtbl1 = xa_be_a64_shift_sdefs(sdefs, cvbase, gtbl);
    return xa_be_a64_shift_chunks_loop(
      al_tail(chunks),
      (pos + cpos),
      vbase,
      gtbl1,
      al_cons(al_list(pvec, rels, cvbase), rev_placed)
    );
  }
}

/// Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load.
// local
[[nodiscard]] AlVal xa_be_a64_qs_chk_unpaired(auto prev_qs) {
  if (!al_is_null(prev_qs)) {
    throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unpaired qs-chk guard for: ", al_str(al_tail(prev_qs)))));
  } else {
    return nullptr;
  }
}

/// Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
/// Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
[[nodiscard]] AlVal xa_be_a64_resolve_rels_loop(auto rels, auto cvbase, auto tbl3, auto qs_set, auto prev_qs, auto racc) {
  if (al_is_null(rels)) {
    [[maybe_unused]] const auto _u = xa_be_a64_qs_chk_unpaired(prev_qs);
    return al_i64_vec_from_list(al_reverse(racc));
  } else {
    const auto rel = al_head(rels);
    const auto kind = al_nth(int64_t{0}, rel);
    const auto widx = al_nth(int64_t{1}, rel);
    const auto lbl = al_nth(int64_t{2}, rel);
    const auto extra = al_nth(int64_t{3}, rel);
    const auto pc = (cvbase + al_fx_mul(widx, int64_t{4}));
    if (al_eq(kind, al_sym("qs-chk"))) {
      [[maybe_unused]] const auto _u = xa_be_a64_qs_chk_unpaired(prev_qs);
      [[maybe_unused]] const auto _q = [&]() -> AlVal {
        if (al_has(qs_set, lbl)) {
          return nullptr;
        } else {
          throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: ", al_str(lbl))));
        }
      }();
      const auto tgt = xa_be_a64_lookup_lbl("xa_qs_chk", tbl3, true);
      const auto w = xa_be_a64_branch_delta_word(
        int64_t{2483027968LL},
        (tgt - (pc + int64_t{4})),
        "xa_qs_chk"
      );
      return xa_be_a64_resolve_rels_loop(
        al_tail(rels),
        cvbase,
        tbl3,
        qs_set,
        al_cons(widx, lbl),
        al_cons(xa_pk_u32(w), al_cons(al_fx_add(widx, int64_t{1}), racc))
      );
    } else if (al_eq(kind, al_sym("adrp2-ldr"))) {
      [[maybe_unused]] const auto _g = [&]() -> AlVal {
        if (al_has(qs_set, lbl)) {
          if ((!al_is_null(prev_qs)) &&
            (al_fx_add(al_head(prev_qs), int64_t{3}) == widx) &&
            al_equal(al_tail(prev_qs), lbl)) {
            return nullptr;
          } else {
            throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unguarded static quote load: ", al_str(lbl))));
          }
        } else {
          return xa_be_a64_qs_chk_unpaired(prev_qs);
        }
      }();
      const auto ws = xa_be_a64_adrp_ldr_words(extra, lbl, pc, tbl3);
      return xa_be_a64_resolve_rels_loop(
        al_tail(rels),
        cvbase,
        tbl3,
        qs_set,
        nullptr,
        al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
      );
    } else {
      [[maybe_unused]] const auto _u = xa_be_a64_qs_chk_unpaired(prev_qs);
      if (al_eq(kind, al_sym("b26"))) {
        const auto tgt = xa_be_a64_lookup_lbl(lbl, tbl3, true);
        const auto w = xa_be_a64_branch_delta_word(extra, (tgt - pc), lbl);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(w), al_cons(widx, racc))
        );
      } else if (al_eq(kind, al_sym("adrp2-off"))) {
        const auto ws = xa_be_a64_adrp_words_addr(extra, (cvbase + lbl), pc);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else if (al_eq(kind, al_sym("adrp2-add"))) {
        [[maybe_unused]] const auto _q = [&]() -> AlVal {
          if (al_has(qs_set, lbl)) {
            throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unguarded static quote ref: ", al_str(lbl))));
          } else {
            return nullptr;
          }
        }();
        const auto ws = xa_be_a64_adrp_add_words(al_head(extra), lbl, al_tail(extra), pc, tbl3);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else if (al_eq(kind, al_sym("adrp2-add-off"))) {
        const auto ws = xa_be_a64_adrp_add_words_addr(al_head(extra), (cvbase + lbl), al_tail(extra), pc);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else if (al_eq(kind, al_sym("adrp2-ldr-off"))) {
        const auto ws = xa_be_a64_adrp_ldr_words_addr(extra, (cvbase + lbl), pc);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else if (al_eq(kind, al_sym("adrp2-str"))) {
        [[maybe_unused]] const auto _q = [&]() -> AlVal {
          if (al_has(qs_set, lbl)) {
            throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unguarded static quote ref: ", al_str(lbl))));
          } else {
            return nullptr;
          }
        }();
        const auto ws = xa_be_a64_adrp_str_words(al_head(extra), al_tail(extra), lbl, pc, tbl3);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else if (al_eq(kind, al_sym("adrp2-str-off"))) {
        const auto ws = xa_be_a64_adrp_str_words_addr(al_head(extra), al_tail(extra), (cvbase + lbl), pc);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      } else {
        [[maybe_unused]] const auto _q = [&]() -> AlVal {
          if (al_has(qs_set, lbl)) {
            throw std::runtime_error(al_str(al_cat("xa-be-a64-resolve-rels: unguarded static quote ref: ", al_str(lbl))));
          } else {
            return nullptr;
          }
        }();
        const auto ws = xa_be_a64_adrp_words(extra, lbl, pc, tbl3);
        return xa_be_a64_resolve_rels_loop(
          al_tail(rels),
          cvbase,
          tbl3,
          qs_set,
          nullptr,
          al_cons(xa_pk_u32(al_tail(ws)), al_cons(al_fx_add(widx, int64_t{1}), al_cons(xa_pk_u32(al_head(ws)), al_cons(widx, racc))))
        );
      }
    }
  }
}

/// Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`).
[[nodiscard]] AlVal xa_be_a64_push_resolved_chunks(auto placed, auto tbl3, auto qs_set, auto acc) {
  if (al_is_null(placed)) {
    return acc;
  } else {
    const auto pl = al_head(placed);
    const auto pvec = al_nth(int64_t{0}, pl);
    const auto rels = al_nth(int64_t{1}, pl);
    const auto cvbase = al_nth(int64_t{2}, pl);
    const auto acc1 = [&]() -> AlVal {
      if (al_len(pvec) == int64_t{0}) {
        return acc;
      } else {
        return al_cons(std::vector<AlVal>{
          pvec,
          xa_be_a64_resolve_rels_loop(rels, cvbase, tbl3, qs_set, nullptr, nullptr),
        }, acc);
      }
    }();
    return xa_be_a64_push_resolved_chunks(al_tail(placed), tbl3, qs_set, acc1);
  }
}

/// Bind zero-fill runtime buffer labels before resolving packed code and data relocations.
// local
[[nodiscard]] AlVal xa_be_a64_bind_bss_labels(auto labels, auto base, auto tbl) {
  if (al_is_null(labels)) {
    return tbl;
  } else {
    const auto ent = al_head(labels);
    return xa_be_a64_bind_bss_labels(
      al_tail(labels),
      base,
      al_put(tbl, al_head(ent), al_cons((base + al_tail(ent)), nullptr))
    );
  }
}

/// Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
/// Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
// local
[[nodiscard]] AlVal xa_be_a64_par_merge_packed_bss(auto code_chunks, auto data_forms, auto bss_size, auto jit_note_p, auto rt_bss_size, auto rt_bss_labels) {
  return al_at_c<0>(xa_be_a64_par_merge_packed_parts(
    code_chunks,
    data_forms,
    bss_size,
    jit_note_p,
    rt_bss_size,
    rt_bss_labels
  ));
}

/// Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
/// jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
[[nodiscard]] AlVal xa_be_a64_par_merge_packed_parts(auto code_chunks, auto data_forms, auto bss_size, auto jit_note_p, auto rt_bss_size, auto rt_bss_labels) {
  const auto vbase = int64_t{4194304};
  const auto code_off = al_if(al_truthy(jit_note_p), [&]() { return xa_elf_air_jit_code_off(); }, [&]() { return xa_elf_code_off(); });
  const auto sh = xa_be_a64_shift_chunks_loop(code_chunks, code_off, vbase, AlMap{}, nullptr);
  const auto code_end = al_nth(int64_t{0}, sh);
  const auto tbl1 = al_nth(int64_t{1}, sh);
  const auto placed = al_nth(int64_t{2}, sh);
  const auto dseg = xa_be_a64_data_seg_layout(code_end, vbase);
  const auto data_off = al_head(dseg);
  const auto data_vaddr = al_tail(dseg);
  const auto dlay = xa_be_a64_layout_loop(data_forms, int64_t{0}, data_vaddr, nullptr, tbl1);
  const auto data_sz = al_head(dlay);
  const auto tbl2 = al_tail(dlay);
  const auto bss_pad = xa_be_a64_align_pad(data_sz, int64_t{8});
  const auto bss_vaddr = ((data_vaddr + data_sz) + bss_pad);
  const auto bss_end = ((data_sz + bss_pad) + bss_size);
  const auto rt_bss_off = al_if((rt_bss_size == int64_t{0}), [&]() { return bss_end; }, [&]() { return xa_be_a64_align_up(bss_end, int64_t{16}); });
  const auto tbl3 = xa_be_a64_bind_bss_labels(
    rt_bss_labels,
    (data_vaddr + rt_bss_off),
    al_put(tbl2, "xa_bss_base", al_cons(bss_vaddr, nullptr))
  );
  const auto entry = xa_be_a64_lookup_lbl("_start", tbl3, true);
  const auto dmemsz = (rt_bss_off + rt_bss_size);
  const auto r0 = xa_be_a64_push_ehdr(entry, (al_truthy(jit_note_p) ? int64_t{3} : int64_t{2}), nullptr);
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
  const auto r2b = xa_push_zeros_raw(
    xa_elf_hdr_pad(code_off, (al_truthy(jit_note_p) ? int64_t{272} : int64_t{176})),
    al_if(al_truthy(jit_note_p), [&]() { return xa_push_air_jit_note_raw(vbase, al_cat("A64_AIR_", "JIT_V01"), r2); }, [&]() { return r2; })
  );
  const auto qs_set = xa_be_a64_qs_roots_set(data_forms, nullptr, AlMap{});
  const auto r3 = xa_be_a64_push_resolved_chunks(placed, tbl3, qs_set, r2b);
  const auto gap = (data_off - code_end);
  const auto r4 = xa_push_zeros_raw(gap, r3);
  const auto r5 = xa_be_a64_encode_loop_ex(data_forms, int64_t{0}, data_vaddr, tbl3, nullptr, r4);
  const auto tot_bytes = (data_off + data_sz);
  return std::vector<AlVal>{
    al_cons(tot_bytes, al_reverse(r5)),
    tbl3,
    code_end,
    data_off,
    data_sz,
    dmemsz,
    jit_note_p,
    data_vaddr,
  };
}

/// Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data.
// local
[[nodiscard]] AlVal xa_be_a64_link_split_data(auto rt_data, auto user_data) {
  const auto rs = xa_rt_bss_split(rt_data, al_sym("lbl"), al_sym("zeros"));
  const auto us = xa_rt_bss_split(user_data, al_sym("lbl"), al_sym("zeros"));
  const auto r_sz = al_head(al_tail(rs));
  const auto u_sz = al_head(al_tail(us));
  const auto u_base = al_if((u_sz > int64_t{0}), [&]() { return xa_be_a64_align_up(r_sz, int64_t{16}); }, [&]() { return r_sz; });
  const auto bss_lbls = al_if((u_sz > int64_t{0}), [&]() { return xa_be_a64_qs_shift_bss_pairs(al_tail(al_tail(us)), u_base, al_tail(al_tail(rs))); }, [&]() { return al_tail(al_tail(rs)); });
  return al_list(xa_append_fast(al_head(rs), al_head(us)), al_fx_add(u_base, u_sz), bss_lbls);
}

/// Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail.
[[nodiscard]] AlVal xa_be_a64_link_runtime_packed(auto code_chunks, auto rt_data, auto user_data, auto jit_note_p) {
  const auto sp = xa_be_a64_link_split_data(rt_data, user_data);
  return xa_be_a64_par_merge_packed_bss(
    code_chunks,
    al_nth(int64_t{0}, sp),
    int64_t{0},
    jit_note_p,
    al_nth(int64_t{1}, sp),
    al_nth(int64_t{2}, sp)
  );
}

/// `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds).
[[nodiscard]] AlVal xa_be_a64_link_runtime_parts(auto code_chunks, auto rt_data, auto user_data, auto jit_note_p) {
  const auto sp = xa_be_a64_link_split_data(rt_data, user_data);
  return xa_be_a64_par_merge_packed_parts(
    code_chunks,
    al_nth(int64_t{0}, sp),
    int64_t{0},
    jit_note_p,
    al_nth(int64_t{1}, sp),
    al_nth(int64_t{2}, sp)
  );
}

/// Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs).
// local
[[nodiscard]] AlVal xa_be_a64_rot_count_refs(auto xs, auto all_m, auto b_m) {
  if (al_is_null(xs)) {
    return al_cons(all_m, b_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto tgt = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
        return al_head(al_tail(ins));
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
        return al_nth(int64_t{2}, ins);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
        return al_nth(int64_t{3}, ins);
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_rot_count_refs(
      al_tail(xs),
      al_if(al_is_null(tgt), [&]() { return all_m; }, [&]() { return al_put(all_m, tgt, al_fx_add(al_if(al_has(all_m, tgt), [&]() { return al_get(all_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})); }),
      al_if((al_eq(op, al_sym("b")) && (!al_is_null(tgt))), [&]() { return al_put(b_m, tgt, al_fx_add(al_if(al_has(b_m, tgt), [&]() { return al_get(b_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})); }, [&]() { return b_m; })
    );
  }
}

/// True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge.
// local
[[nodiscard]] AlVal xa_be_a64_rot_cmp_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge.
// local
[[nodiscard]] AlVal xa_be_a64_rot_br1_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough.
// local
[[nodiscard]] AlVal xa_be_a64_rot_uncond_term_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge).
// local
[[nodiscard]] AlVal xa_be_a64_rot_has_b_after_p(auto xs, auto tgt) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("b")) && al_equal(al_head(al_tail(al_head(xs))), tgt)) {
    return true;
  } else {
    return xa_be_a64_rot_has_b_after_p(al_tail(xs), tgt);
  }
}

/// True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge.
// local
[[nodiscard]] AlVal xa_be_a64_rot_hdr_ok_p(auto lh, auto all_refs, auto b_refs) {
  return al_and(
    xa_be_x64_peep_local_lbl_p(lh),
    [&]() -> AlVal {
      return (al_has(all_refs, lh) &&
        (al_get(all_refs, lh) == int64_t{1}) &&
        al_has(b_refs, lh) &&
        (al_get(b_refs, lh) == int64_t{1}));
    }
  );
}

/// Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
/// `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
// local
[[nodiscard]] AlVal xa_be_a64_rot_collect(auto xs, auto all_refs, auto b_refs, auto rot_m, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), rot_m);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_eq(al_head(ins), al_sym("b")) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("lbl")) &&
      al_truthy(xa_be_a64_rot_hdr_ok_p(al_head(al_tail(al_head(r1))), all_refs, b_refs)) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy(xa_be_a64_rot_cmp_p(al_head(al_tail(r1)))) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_eq(al_head(al_nth(int64_t{2}, r1)), al_sym("bcond")) &&
      al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
      al_eq(al_head(al_nth(int64_t{3}, r1)), al_sym("lbl")) &&
      al_equal(al_head(al_tail(ins)), al_head(al_tail(al_nth(int64_t{3}, r1)))) &&
      (!(al_equal(al_head(al_tail(al_head(r1))), al_head(al_tail(ins))))) &&
      (!(al_equal(al_head(al_tail(al_head(r1))), al_nth(int64_t{2}, al_nth(int64_t{2}, r1))))) &&
      al_truthy([&]() -> AlVal {
        const auto cc = al_nth(int64_t{1}, al_nth(int64_t{2}, r1));
        return ((!(al_equal(cc, "al"))) && (!(al_equal(cc, "nv"))));
      }())) {
      const auto lh = al_head(al_tail(al_head(r1)));
      const auto cmp_ins = al_head(al_tail(r1));
      const auto br_ins = al_nth(int64_t{2}, r1);
      const auto lb = al_head(al_tail(ins));
      const auto inv_cc = xa_be_a64_invert_cc(al_nth(int64_t{1}, br_ins));
      const auto lx = al_nth(int64_t{2}, br_ins);
      return xa_be_a64_rot_collect(
        al_tail(al_tail(al_tail(r1))),
        all_refs,
        b_refs,
        al_put(rot_m, lh, al_list(cmp_ins, al_list(al_sym("bcond"), inv_cc, lb), al_list(al_sym("b"), lx))),
        acc
      );
    } else if (al_eq(al_head(ins), al_sym("b")) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("lbl")) &&
      al_truthy(xa_be_a64_rot_hdr_ok_p(al_head(al_tail(al_head(r1))), all_refs, b_refs)) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy(xa_be_a64_rot_br1_p(al_head(al_tail(r1)))) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_eq(al_head(al_nth(int64_t{2}, r1)), al_sym("lbl")) &&
      al_equal(al_head(al_tail(ins)), al_head(al_tail(al_nth(int64_t{2}, r1)))) &&
      (!(al_equal(al_head(al_tail(al_head(r1))), al_head(al_tail(ins))))) &&
      (!(al_equal(al_head(al_tail(al_head(r1))), xa_be_a64_peep_br_tgt(al_head(al_tail(r1)))))) &&
      (!(al_is_null(xa_be_a64_peep_invert_br(al_head(al_tail(r1)), al_head(al_tail(ins))))))) {
      const auto lh = al_head(al_tail(al_head(r1)));
      const auto br_ins = al_head(al_tail(r1));
      const auto lb = al_head(al_tail(ins));
      const auto inv = xa_be_a64_peep_invert_br(br_ins, lb);
      const auto lx = xa_be_a64_peep_br_tgt(br_ins);
      return xa_be_a64_rot_collect(
        al_tail(al_tail(r1)),
        all_refs,
        b_refs,
        al_put(rot_m, lh, al_list(inv, al_list(al_sym("b"), lx))),
        acc
      );
    } else if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_is_pair(acc) &&
      (!al_truthy(xa_be_a64_rot_uncond_term_p(al_head(al_head(acc))))) &&
      al_truthy(xa_be_a64_rot_hdr_ok_p(al_head(al_tail(ins)), all_refs, b_refs)) &&
      al_is_pair(r1) &&
      al_truthy(xa_be_a64_rot_cmp_p(al_head(r1))) &&
      al_is_pair(al_tail(r1)) &&
      al_eq(al_head(al_head(al_tail(r1))), al_sym("bcond")) &&
      al_truthy([&]() -> AlVal {
        const auto cc = al_nth(int64_t{1}, al_head(al_tail(r1)));
        const auto lh = al_head(al_tail(ins));
        return al_and(
          (!(al_equal(cc, "al"))),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(cc, "nv"))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(lh, al_nth(int64_t{2}, al_head(al_tail(r1)))))),
                  [&]() -> AlVal {
                    return xa_be_a64_rot_has_b_after_p(al_tail(al_tail(r1)), lh);
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto lh = al_head(al_tail(ins));
      const auto cmp_ins = al_head(r1);
      const auto br_ins = al_head(al_tail(r1));
      const auto inv_cc = xa_be_a64_invert_cc(al_nth(int64_t{1}, br_ins));
      const auto lx = al_nth(int64_t{2}, br_ins);
      return xa_be_a64_rot_collect(
        al_tail(al_tail(r1)),
        all_refs,
        b_refs,
        al_put(rot_m, lh, al_list(cmp_ins, al_list(al_sym("bcond"), inv_cc, lh), al_list(al_sym("b"), lx))),
        al_cons(ins, al_cons(br_ins, al_cons(cmp_ins, acc)))
      );
    } else if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_is_pair(acc) &&
      (!al_truthy(xa_be_a64_rot_uncond_term_p(al_head(al_head(acc))))) &&
      al_truthy(xa_be_a64_rot_hdr_ok_p(al_head(al_tail(ins)), all_refs, b_refs)) &&
      al_is_pair(r1) &&
      al_truthy(xa_be_a64_rot_br1_p(al_head(r1))) &&
      al_truthy([&]() -> AlVal {
        const auto lh = al_head(al_tail(ins));
        const auto br_ins = al_head(r1);
        return al_and(
          (!(al_equal(lh, xa_be_a64_peep_br_tgt(br_ins)))),
          [&]() -> AlVal {
            return al_and(
              (!(al_is_null(xa_be_a64_peep_invert_br(br_ins, lh)))),
              [&]() -> AlVal {
                return xa_be_a64_rot_has_b_after_p(al_tail(r1), lh);
              }
            );
          }
        );
      }())) {
      const auto lh = al_head(al_tail(ins));
      const auto br_ins = al_head(r1);
      const auto inv = xa_be_a64_peep_invert_br(br_ins, lh);
      const auto lx = xa_be_a64_peep_br_tgt(br_ins);
      return xa_be_a64_rot_collect(
        al_tail(r1),
        all_refs,
        b_refs,
        al_put(rot_m, lh, al_list(inv, al_list(al_sym("b"), lx))),
        al_cons(ins, al_cons(br_ins, acc))
      );
    } else {
      return xa_be_a64_rot_collect(r1, all_refs, b_refs, rot_m, al_cons(ins, acc));
    }
  }
}

/// Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`.
// local
[[nodiscard]] AlVal xa_be_a64_rot_apply(auto xs, auto rot_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("b")) && al_has(rot_m, al_head(al_tail(ins)))) {
      return xa_be_a64_rot_apply(
        al_tail(xs),
        rot_m,
        xa_rev_prepend(al_get(rot_m, al_head(al_tail(ins))), acc)
      );
    } else {
      return xa_be_a64_rot_apply(al_tail(xs), rot_m, al_cons(ins, acc));
    }
  }
}

/// Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form.
[[nodiscard]] AlVal xa_be_a64_rot_run(auto ir) {
  const auto refs = xa_be_a64_rot_count_refs(ir, AlMap{}, AlMap{});
  const auto rc = xa_be_a64_rot_collect(ir, al_head(refs), al_tail(refs), AlMap{}, nullptr);
  if (al_len(al_tail(rc)) == int64_t{0}) {
    return ir;
  } else {
    return xa_be_a64_rot_apply(al_head(rc), al_tail(rc), nullptr);
  }
}

/// True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`).
[[nodiscard]] AlVal xa_be_a64_pp_zn_cc_p(auto cc) {
  return (al_equal(cc, "eq") ||
    al_equal(cc, "e") ||
    al_equal(cc, "ne") ||
    al_equal(cc, "mi") ||
    al_equal(cc, "pl"));
}

/// Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`.
[[nodiscard]] AlVal xa_be_a64_pp_fold_and_cmp0(auto ins, auto r1, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(flag_m) ||
    (!al_is_pair(r1)) ||
    (!al_is_pair(al_tail(r1))) ||
    (!(al_eq(al_head(al_head(r1)), al_sym("cmp-i")))) ||
    (!(al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{0})))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto d = al_nth(int64_t{1}, ins);
    const auto c0 = al_head(r1);
    const auto ins2 = al_head(al_tail(r1));
    const auto op2 = al_head(ins2);
    const auto tail = al_tail(al_tail(r1));
    if ((!al_is_int(d)) ||
      (d >= int64_t{31}) ||
      (!(al_equal(al_nth(int64_t{1}, c0), d))) ||
      (!(al_truthy(xa_be_a64_pp_dead_after_p(
        d,
        al_tail(r1),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))))) {
      return nullptr;
    } else {
      const auto tst_ins = [&]() -> AlVal {
        if (al_eq(op, al_sym("and-bm")) && (al_nth(int64_t{2}, ins) < int64_t{31})) {
          return al_list(
            al_sym("tst-bm"),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{4}, ins)
          );
        } else if (al_eq(op, al_sym("and-bm0")) && (al_nth(int64_t{2}, ins) < int64_t{31})) {
          return al_list(
            al_sym("tst-bm0"),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{4}, ins)
          );
        } else if (al_eq(op, al_sym("and-r")) &&
          (al_nth(int64_t{2}, ins) < int64_t{31}) &&
          (al_nth(int64_t{3}, ins) < int64_t{31})) {
          return al_list(al_sym("tst-r"), al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(tst_ins)) {
        return nullptr;
      } else if (al_eq(op2, al_sym("bcond")) &&
        al_truthy(xa_be_a64_pp_zn_cc_p(al_nth(int64_t{1}, ins2))) &&
        al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, al_nth(int64_t{2}, ins2), flag_m))) {
        if (al_eq(op, al_sym("and-bm")) &&
          al_equal(al_nth(int64_t{4}, ins), int64_t{0}) &&
          (al_equal(al_nth(int64_t{1}, ins2), "eq") ||
            al_equal(al_nth(int64_t{1}, ins2), "e") ||
            al_equal(al_nth(int64_t{1}, ins2), "ne"))) {
          return al_cons(al_list(
            (al_equal(al_nth(int64_t{1}, ins2), "ne") ? al_sym("tbnz") : al_sym("tbz")),
            al_nth(int64_t{2}, ins),
            (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins)) & int64_t{63}),
            al_nth(int64_t{2}, ins2)
          ), tail);
        } else {
          return al_cons(tst_ins, al_tail(r1));
        }
      } else if ((al_eq(op2, al_sym("cset")) ||
          al_eq(op2, al_sym("csel")) ||
          al_eq(op2, al_sym("csinc")) ||
          al_eq(op2, al_sym("csinv")) ||
          al_eq(op2, al_sym("csneg"))) &&
        al_truthy(xa_be_a64_pp_zn_cc_p(al_if(al_eq(op2, al_sym("cset")), [&]() { return al_nth(int64_t{2}, ins2); }, [&]() { return al_nth(int64_t{4}, ins2); }))) &&
        al_truthy(xa_be_a64_peep_flags_dead_next_p(tail, flag_m, int64_t{32}))) {
        return al_cons(tst_ins, al_tail(r1));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers).
// local
[[nodiscard]] AlVal xa_be_a64_pp_chain_skip_p(auto ins, auto r) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i"))) {
    return ((!(al_equal(al_nth(int64_t{1}, ins), r))) && (!(al_equal(al_nth(int64_t{2}, ins), r))));
  } else if (al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d"))) {
    return (!(al_equal(al_nth(int64_t{2}, ins), r)));
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk"))) {
    return (!(al_equal(al_nth(int64_t{1}, ins), r)));
  } else {
    return nullptr;
  }
}

/// Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
/// Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
// local
[[nodiscard]] AlVal xa_be_a64_pp_cset_chain_loop(auto xs, auto r, auto cc, auto r_killed, auto matched, auto out, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if ((al_eq(op, al_sym("csel")) ||
        al_eq(op, al_sym("csinc")) ||
        al_eq(op, al_sym("csinv")) ||
        al_eq(op, al_sym("csneg"))) &&
      (!(al_equal(al_nth(int64_t{2}, ins), r))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), r))) &&
      (al_equal(al_nth(int64_t{4}, ins), "ne") ||
        al_equal(al_nth(int64_t{4}, ins), "eq") ||
        al_equal(al_nth(int64_t{4}, ins), "e"))) {
      const auto ncc = al_if(al_equal(al_nth(int64_t{4}, ins), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
      const auto nins = al_list(
        op,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        ncc
      );
      const auto rk1 = al_or(r_killed, [&]() -> AlVal { return al_equal(al_nth(int64_t{1}, ins), r); });
      const auto out1 = al_cons(nins, out);
      if ((al_truthy(rk1) ||
          al_truthy(xa_be_a64_pp_dead_after_p(
            r,
            rest,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            int64_t{32}
          ))) &&
        al_truthy(xa_be_a64_peep_flags_dead_next_p(rest, flag_m, int64_t{32}))) {
        return al_cons(al_reverse(out1), rest);
      } else {
        return xa_be_a64_pp_cset_chain_loop(
          rest,
          r,
          cc,
          rk1,
          true,
          out1,
          lbl_m,
          lin_m,
          flag_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (al_truthy(matched) && al_truthy(xa_be_a64_pp_chain_skip_p(ins, r))) {
      return xa_be_a64_pp_cset_chain_loop(
        rest,
        r,
        cc,
        r_killed,
        true,
        al_cons(ins, out),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end.
[[nodiscard]] AlVal xa_be_a64_pp_fold_cset_csel(auto ins, auto r1, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(flag_m) || (!al_is_pair(r1)) || (!al_is_pair(al_tail(r1)))) {
    return nullptr;
  } else {
    const auto r = al_nth(int64_t{1}, ins);
    const auto cc = al_nth(int64_t{2}, ins);
    const auto c0 = al_head(r1);
    if ((r < int64_t{31}) &&
      (xa_be_a64_cc_code(cc) < int64_t{14}) &&
      al_eq(al_head(c0), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, c0), r) &&
      al_equal(al_nth(int64_t{2}, c0), int64_t{0})) {
      return xa_be_a64_pp_cset_chain_loop(
        al_tail(r1),
        r,
        cc,
        nullptr,
        nullptr,
        nullptr,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        int64_t{6}
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil.
[[nodiscard]] AlVal xa_be_a64_pp_cmp0_br(auto cmp_ins, auto eff_cc, auto tgt) {
  if (al_eq(al_head(cmp_ins), al_sym("cmp-i")) &&
    al_equal(al_nth(int64_t{2}, cmp_ins), int64_t{0}) &&
    (al_nth(int64_t{1}, cmp_ins) < int64_t{31})) {
    const auto x = al_nth(int64_t{1}, cmp_ins);
    if (al_equal(eff_cc, "eq") || al_equal(eff_cc, "e")) {
      return al_list(al_sym("cbz"), x, tgt);
    } else if (al_equal(eff_cc, "ne")) {
      return al_list(al_sym("cbnz"), x, tgt);
    } else if (al_equal(eff_cc, "lt")) {
      return al_list(al_sym("tbnz"), x, int64_t{63}, tgt);
    } else if (al_equal(eff_cc, "ge")) {
      return al_list(al_sym("tbz"), x, int64_t{63}, tgt);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

