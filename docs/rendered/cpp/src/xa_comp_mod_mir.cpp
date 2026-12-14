// [Alien pure view (cpp) | 180 fns, 0 structs | 10 effectful]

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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_lean_str_ops(auto ops, auto refs);
[[nodiscard]] AlVal xa_air_par_rt_lower_compile_loop_fpre(auto rforms, auto target_s, auto sigs, auto bclo_tbl, auto fn_lbl_map, auto data_map, auto mod, auto sst, auto sdefs, auto target, auto bacc, auto tmpl, auto fpre);
[[nodiscard]] AlVal xa_air_m4b_rt_data_fpx_flags(auto acc);
[[nodiscard]] AlVal xa_rt_detect_sse41_onto(auto acc);
[[nodiscard]] AlVal xa_asm_lbl(auto nm, auto acc);

/// Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
/// the reversed list of per-function instruction chunks.
[[nodiscard]] AlVal xa_air_lean_code_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto afn = al_head(funcs);
    const auto res = xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, nullptr, true);
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto opt = xa_peephole_for_mod(al_nth(int64_t{0}, payload), new_cmod);
      return xa_air_lean_code_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        new_cmod,
        al_cons(xa_norm_insts(opt), acc)
      );
    }
  }
}

/// Concatenate reversed per-function chunks into one forward instruction stream.
[[nodiscard]] AlVal xa_air_lean_concat_rev(auto chunks, auto acc) {
  if (al_is_null(chunks)) {
    return acc;
  } else {
    return xa_air_lean_concat_rev(al_tail(chunks), xa_append_fast(al_head(chunks), acc));
  }
}

/// Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
/// `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
[[nodiscard]] AlVal xa_air_lean_label_sets(auto insts, auto refs, auto defs) {
  if (al_is_null(insts)) {
    return al_cons(refs, defs);
  } else {
    const auto ins = al_head(insts);
    if ((al_head(ins) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, ins))) {
      return xa_air_lean_label_sets(
        al_tail(insts),
        refs,
        xa_sb_put(al_nth(int64_t{1}, ins), true, defs)
      );
    } else {
      return xa_air_lean_label_sets(al_tail(insts), xa_air_lean_str_ops(al_tail(ins), refs), defs);
    }
  }
}

/// Add the string operands of one instruction to the reference set.
[[nodiscard]] AlVal xa_air_lean_str_ops(auto ops, auto refs) {
  if (al_is_null(ops)) {
    return refs;
  } else if (al_is_str(al_head(ops))) {
    return xa_air_lean_str_ops(al_tail(ops), xa_sb_put(al_head(ops), true, refs));
  } else {
    return xa_air_lean_str_ops(al_tail(ops), refs);
  }
}

/// Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
/// stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
[[nodiscard]] AlVal xa_air_lean_seed_ext(auto names, auto defs, auto va, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else if (al_truthy(xa_sb_has_p(al_head(names), defs))) {
    return xa_air_lean_seed_ext(al_tail(names), defs, va, tbl);
  } else {
    return xa_air_lean_seed_ext(
      al_tail(names),
      defs,
      al_fx_add(va, int64_t{16}),
      xa_lbl_put(al_head(names), va, tbl)
    );
  }
}

/// Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
/// ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
/// any opcode the model does not cover).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_dump_air_lean_core(auto forms, auto o2) {
  const auto cmod0 = xa_air_prep_cmod_opts(forms, "all", true, nullptr, true, o2, nullptr, nullptr, true);
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), AlMap{});
  const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
  const auto code = xa_air_lean_concat_rev(
    xa_air_lean_code_loop(lfuncs, fn_lbl_map, data_map, cmod0b, nullptr),
    nullptr
  );
  const auto sets = xa_air_lean_label_sets(code, AlMap{}, AlMap{});
  const auto seed = xa_air_lean_seed_ext(
    al_map_keys(al_head(sets)),
    al_tail(sets),
    int64_t{71303168},
    nullptr
  );
  const auto rel = xa_relax_code_chunk(code, xa_elf_code_off(), int64_t{4194304}, seed);
  const auto tbl = al_nth(int64_t{1}, rel);
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_lean_collect_ir_raw(
    al_nth(int64_t{2}, rel),
    xa_elf_code_off(),
    int64_t{4194304},
    tbl,
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = al_reverse(_x_th_2);
  return xa_lean_format_live_ir(_x_th_3);
}

/// Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_lean_to(auto forms, auto out_path) {
  const auto src = xa_dump_air_lean_core(forms, nullptr);
  (void)(al_write_file(out_path, src));
  return "OK";
}

/// Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_lean_o2_to(auto forms, auto out_path) {
  const auto src = xa_dump_air_lean_core(forms, true);
  (void)(al_write_file(out_path, src));
  return "OK";
}

/// Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`.
// local
[[nodiscard]] AlVal xa_air_compile_fns_tgt_facts_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto sst, auto target, auto nogc_fns, auto nhr_ctx) {
  if (al_is_null(funcs)) {
    return al_cons(cmod, sst);
  } else {
    const auto afn = al_head(funcs);
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      afn,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      (!al_is_null(xa_cmod_sandbox_p(cmod))),
      target,
      nullptr,
      nogc_fns,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto opt = xa_peephole_for_mod(ir_list, new_cmod);
      const auto nsst = xa_stream_add_fn_ir(opt, int64_t{4194304}, sst);
      return xa_air_compile_fns_tgt_facts_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        new_cmod,
        fast_ra_p,
        nsst,
        target,
        nogc_fns,
        nhr_ctx
      );
    }
  }
}

/// Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`.
[[nodiscard]] AlVal xa_air_compile_fns_tgt_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto sst, auto target) {
  return xa_air_compile_fns_tgt_facts_loop(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    sst,
    target,
    xa_be_x64_compute_nogc_fns(funcs),
    xa_be_x64_mk_nhr_ctx(funcs, target)
  );
}

/// Sequentially compile AIR-L functions using the default x86-64 RA target.
[[nodiscard]] AlVal xa_air_compile_fns_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto sst) {
  return xa_air_compile_fns_tgt_loop(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    sst,
    xa_air_ra_target_x64()
  );
}

/// Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list.
[[nodiscard]] AlVal xa_air_par_compile_chunk_loop(auto funcs, auto fn_lbl_map, auto data_map, auto mod, auto fast_ra_p, auto sst, auto sdefs, auto target, auto nogc_fns, auto nhr_ctx) {
  if (al_is_null(funcs)) {
    return al_list(mod, sst, sdefs);
  } else {
    const auto afn = al_head(funcs);
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      afn,
      fn_lbl_map,
      data_map,
      mod,
      fast_ra_p,
      (!al_is_null(xa_cmod_sandbox_p(mod))),
      target,
      nullptr,
      nogc_fns,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_mod = al_nth(int64_t{1}, payload);
      const auto opt = al_if(al_truthy(xa_cmod_sandbox_p(new_mod)), [&]() { return xa_peephole_for_mod(ir_list, new_mod); }, [&]() { return xa_peephole_o2(ir_list); });
      const auto streamed = xa_par_stream_fn(opt, sst, sdefs);
      const auto nsst = al_head(streamed);
      const auto nsdefs = al_tail(streamed);
      return xa_air_par_compile_chunk_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        xa_par_reset_code(new_mod),
        fast_ra_p,
        nsst,
        nsdefs,
        target,
        nogc_fns,
        nhr_ctx
      );
    }
  }
}

/// Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals.
[[nodiscard]] AlVal xa_air_par_compile_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto mod1b = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto fast_ra_p = al_nth(int64_t{5}, task);
  const auto facts = al_nth(int64_t{6}, task);
  const auto nogc_fns = al_if(al_is_pair(facts), [&]() { return al_head(facts); }, [&]() { return nullptr; });
  const auto nhr_ctx = al_if(al_is_pair(facts), [&]() { return al_tail(facts); }, [&]() { return al_sym("local"); });
  const auto m0 = xa_cmod_upd(
    mod1b,
    al_sym(":code"),
    nullptr,
    al_sym(":cold"),
    nullptr,
    al_sym(":id"),
    base_id,
    al_sym(":lams"),
    nullptr,
    al_sym(":symord"),
    nullptr,
    al_sym(":strord"),
    nullptr,
    al_sym(":bigord"),
    nullptr,
    al_sym(":quos"),
    nullptr,
    al_sym(":data"),
    nullptr,
    al_sym(":dbg"),
    xa_dws_dbg_worker(xa_cmod_xcmdbg(mod1b), base_id)
  );
  const auto target = xa_air_ra_target_x64();
  const auto res = xa_air_par_compile_chunk_loop(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    fast_ra_p,
    xa_stream_new(int64_t{0}, nullptr),
    nullptr,
    target,
    nogc_fns,
    nhr_ctx
  );
  const auto mf = al_head(res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto sdefs = al_nth(int64_t{2}, res);
  const auto cpos0 = al_head(csst);
  const auto cpad = al_if(al_truthy(xa_cmod_o2_p(mf)), [&]() { return xa_align32_pad(cpos0); }, [&]() { return int64_t{0}; });
  const auto cpos = al_fx_add(cpos0, cpad);
  const auto cacc = xa_push_nops(cpad, al_nth(int64_t{2}, csst));
  const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed),
    sdefs,
    xa_cmod_xcmcold(mf),
    xa_cmod_xcmsymord(mf),
    xa_cmod_xcmstrord(mf),
    xa_cmod_xcmbigord(mf),
    xa_cmod_xcmquos(mf),
    xa_cmod_xcmdata(mf),
    xa_cmod_xcmdbg(mf)
  );
}

/// Deterministic round-robin bucket distributor for balanced parallel compilation chunks
[[nodiscard]] AlVal xa_air_rr_deal_loop(auto items, auto k, auto nworkers, auto bmap) {
  if (al_is_null(items)) {
    return bmap;
  } else {
    const auto cur = xa_sb_get_val(k, bmap);
    const auto nbmap = xa_sb_put(k, al_cons(al_head(items), cur), bmap);
    const auto nk = al_fx_add(k, int64_t{1});
    const auto nk2 = al_if((nk >= nworkers), [&]() { return int64_t{0}; }, [&]() { return nk; });
    return xa_air_rr_deal_loop(al_tail(items), nk2, nworkers, nbmap);
  }
}

/// Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges.
[[nodiscard]] AlVal xa_air_rr_build_chunks_loop(auto bmap, auto k, auto nworkers, auto id0, auto id_step, auto a1, auto a2, auto a3, auto a4, auto a5, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto task = al_list(
      (id0 + ((k + int64_t{1}) * id_step)),
      al_reverse(xa_sb_get_val(k, bmap)),
      a1,
      a2,
      a3,
      a4,
      a5
    );
    return xa_air_rr_build_chunks_loop(
      bmap,
      al_fx_add(k, int64_t{1}),
      nworkers,
      id0,
      id_step,
      a1,
      a2,
      a3,
      a4,
      a5,
      al_cons(task, acc)
    );
  }
}

/// Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks.
[[nodiscard]] AlVal xa_air_split_chunks_rr(auto items, auto nworkers, auto id0, auto id_step, auto a1, auto a2, auto a3, auto a4, auto a5) {
  const auto bmap = xa_air_rr_deal_loop(items, int64_t{0}, nworkers, AlMap{});
  return xa_air_rr_build_chunks_loop(
    bmap,
    int64_t{0},
    nworkers,
    id0,
    id_step,
    a1,
    a2,
    a3,
    a4,
    a5,
    nullptr
  );
}

/// Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off).
[[nodiscard]] AlVal xa_air_strip_cmod_worker(auto cmodp, auto prof) {
  if (al_is_null(prof)) {
    const auto m1 = xa_cmod_upd(cmodp, al_sym(":funs"), nullptr, al_sym(":tops"), nullptr);
    if (al_is_null(xa_cmod_typtbl(m1))) {
      return m1;
    } else {
      return xa_cmod_set_typtbl(m1, nullptr);
    }
  } else {
    return cmodp;
  }
}

/// Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially.
[[nodiscard]] AlVal xa_air_par_compile_fns(auto funcs, auto mod_data, auto labels, auto data_map, auto cmod, auto fast_ra_p, auto sst0) {
  const auto n_air_fns = xa_list_len(funcs);
  const auto fn_lbl_map = xa_be_x64_fpx_label_map(labels);
  if ((n_air_fns >= int64_t{48}) && al_is_null(xa_cmod_sandbox_p(cmod))) {
    const auto cmodp = xa_cmod_prereg_quote_dm(data_map, xa_air_preintern_data_loop(mod_data, cmod));
    const auto cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
    const auto nworkers = int64_t{8};
    const auto id0 = xa_cmod_xcmid(cmodp);
    const auto tgt0 = xa_air_ra_target_x64();
    const auto facts = al_cons(xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, tgt0));
    const auto tasks = xa_air_split_chunks_rr(
      funcs,
      nworkers,
      id0,
      int64_t{10000000},
      cmodw,
      fn_lbl_map,
      data_map,
      fast_ra_p,
      facts
    );
    const auto res_vec = al_pmap(xa_air_par_compile_chunk, tasks);
    const auto pos0 = al_head(sst0);
    const auto pad0 = xa_align32_pad(pos0);
    const auto pos0a = al_fx_add(pos0, pad0);
    const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst0));
    return xa_par_merge_chunks_opts(
      res_vec,
      int64_t{0},
      cmodp,
      int64_t{4194304},
      pos0a,
      al_nth(int64_t{1}, sst0),
      acc0a,
      xa_cmod_xcmcold(cmodp),
      xa_cmod_xcmsyms(cmodp),
      xa_cmod_xcmsymord(cmodp),
      xa_cmod_xcmstrs(cmodp),
      xa_cmod_xcmstrord(cmodp),
      xa_cmod_xcmbigs(cmodp),
      xa_cmod_xcmbigord(cmodp),
      xa_cmod_xcmquos(cmodp),
      xa_cmod_xcmdata(cmodp),
      true
    );
  } else {
    return xa_air_compile_fns_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst0);
  }
}

/// Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
/// data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
[[nodiscard]] AlVal xa_air_par_rt_compile_one(auto form, auto target_s, auto sigs, auto fn_lbl_map, auto data_map, auto mod, auto target, auto fpre) {
  const auto afn = xa_be_x64_legalize_fpx(xa_air_rt_lower_routine_sigs(form, target_s, sigs), fpre, true);
  const auto old_data = xa_cmod_xcmdata(mod);
  const auto wide = xa_be_x64_wide_abi_site(afn);
  const auto res = [&]() -> AlVal {
    if (al_truthy(wide)) {
      return xa_air_err(al_cat("x64 runtime 256-bit vector crosses a function boundary: ", wide));
    } else {
      return xa_be_x64_compile_fn_legalized(
        afn,
        fn_lbl_map,
        data_map,
        xa_cmod_upd(mod, al_sym(":data"), nullptr),
        nullptr,
        (!al_is_null(xa_cmod_sandbox_p(mod))),
        target,
        nullptr,
        nullptr,
        nullptr,
        al_sym("local"),
        nullptr
      );
    }
  }();
  if (al_truthy(xa_air_err_p(res))) {
    throw std::runtime_error(al_str(al_tail(res)));
  } else {
    const auto payload = al_tail(res);
    const auto fn_mod = al_nth(int64_t{1}, payload);
    const auto new_mod = xa_cmod_upd(fn_mod, al_sym(":data"), xa_append_fast(xa_cmod_xcmdata(fn_mod), old_data));
    const auto ir = al_head(payload);
    const auto opt = al_if(al_truthy(xa_cmod_sandbox_p(new_mod)), [&]() { return xa_peephole_for_mod(ir, new_mod); }, [&]() { return xa_peephole_o2(ir); });
    return al_list(opt, xa_par_reset_code(new_mod), afn);
  }
}

/// Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
/// has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
/// boundary, so a single template layout reproduces the live bytes at any chunk position.
[[nodiscard]] AlVal xa_air_par_rt_lower_compile_loop(auto rforms, auto target_s, auto sigs, auto bclo_tbl, auto fn_lbl_map, auto data_map, auto mod, auto sst, auto sdefs, auto target, auto bacc, auto tmpl) {
  return xa_air_par_rt_lower_compile_loop_fpre(
    rforms,
    target_s,
    sigs,
    bclo_tbl,
    fn_lbl_map,
    data_map,
    mod,
    sst,
    sdefs,
    target,
    bacc,
    tmpl,
    xa_air_rt_fpre_table()
  );
}

/// Share one precondition table across all routines in the worker rather than deriving it from a shard.
// local
[[nodiscard]] AlVal xa_air_par_rt_lower_compile_loop_fpre(auto rforms, auto target_s, auto sigs, auto bclo_tbl, auto fn_lbl_map, auto data_map, auto mod, auto sst, auto sdefs, auto target, auto bacc, auto tmpl, auto fpre) {
  if (al_is_null(rforms)) {
    return al_list(mod, sst, sdefs, al_reverse(bacc));
  } else {
    const auto form = al_head(rforms);
    const auto start = al_if(al_truthy(tmpl), [&]() { return xa_air_m4b_tmpl_find(tmpl, xa_air_rt_routine_name(form), mod); }, [&]() { return nullptr; });
    if (al_is_null(start)) {
      const auto res = xa_air_par_rt_compile_one(form, target_s, sigs, fn_lbl_map, data_map, mod, target, fpre);
      const auto opt = al_head(res);
      const auto sst1 = xa_air_m4b_tmpl_align_ak(sst, xa_air_m4b_tmpl_align_kind(opt), mod);
      const auto nsst = xa_stream_add_fn_ir(opt, int64_t{0}, sst1);
      const auto nsdefs = xa_par_collect_str_defs(opt, al_nth(int64_t{1}, nsst), sdefs);
      const auto nbacc = al_if(al_is_null(bclo_tbl), [&]() { return bacc; }, [&]() { return al_cons(xa_air_rt_fn_bclo_list(al_nth(int64_t{2}, res), bclo_tbl), bacc); });
      return xa_air_par_rt_lower_compile_loop_fpre(
        al_tail(rforms),
        target_s,
        sigs,
        bclo_tbl,
        fn_lbl_map,
        data_map,
        al_nth(int64_t{1}, res),
        nsst,
        nsdefs,
        target,
        nbacc,
        tmpl,
        fpre
      );
    } else {
      const auto res = xa_air_m4b_tmpl_link(tmpl, start, mod, sst, sdefs);
      return xa_air_par_rt_lower_compile_loop_fpre(
        al_tail(rforms),
        target_s,
        sigs,
        bclo_tbl,
        fn_lbl_map,
        data_map,
        al_head(res),
        al_nth(int64_t{1}, res),
        al_nth(int64_t{2}, res),
        target,
        al_if(al_is_null(bclo_tbl), [&]() { return bacc; }, [&]() { return al_cons(al_nth(int64_t{3}, res), bacc); }),
        tmpl,
        fpre
      );
    }
  }
}

/// Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
/// record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
[[nodiscard]] AlVal xa_air_par_rt_lower_compile_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_rforms = al_nth(int64_t{1}, task);
  const auto mod1b = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto sigs = al_nth(int64_t{5}, task);
  const auto opts = al_nth(int64_t{6}, task);
  const auto m0 = xa_cmod_upd(
    mod1b,
    al_sym(":code"),
    nullptr,
    al_sym(":cold"),
    nullptr,
    al_sym(":id"),
    base_id,
    al_sym(":lams"),
    nullptr,
    al_sym(":symord"),
    nullptr,
    al_sym(":strord"),
    nullptr,
    al_sym(":bigord"),
    nullptr,
    al_sym(":quos"),
    nullptr,
    al_sym(":data"),
    nullptr
  );
  const auto target = xa_air_ra_target_x64();
  const auto res = xa_air_par_rt_lower_compile_loop_fpre(
    chunk_rforms,
    al_nth(int64_t{0}, opts),
    sigs,
    al_nth(int64_t{1}, opts),
    fn_lbl_map,
    data_map,
    m0,
    xa_stream_new(int64_t{0}, nullptr),
    nullptr,
    target,
    nullptr,
    al_nth(int64_t{2}, opts),
    al_nth(int64_t{3}, opts)
  );
  const auto mf = al_nth(int64_t{0}, res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto cpos0 = al_head(csst);
  const auto cpad = xa_align32_pad(cpos0);
  const auto cpos = al_fx_add(cpos0, cpad);
  const auto cacc = xa_push_nops(cpad, al_nth(int64_t{2}, csst));
  const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed),
    al_nth(int64_t{2}, res),
    xa_cmod_xcmcold(mf),
    xa_cmod_xcmsymord(mf),
    xa_cmod_xcmstrord(mf),
    xa_cmod_xcmbigord(mf),
    xa_cmod_xcmquos(mf),
    xa_cmod_xcmdata(mf),
    al_nth(int64_t{3}, res)
  );
}

/// Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order.
[[nodiscard]] AlVal xa_air_rr_unchunk_loop(auto cvecs, auto j, auto n, auto nworkers, auto acc) {
  if (j >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_rr_unchunk_loop(
      cvecs,
      al_fx_add(j, int64_t{1}),
      n,
      nworkers,
      al_cons(al_at(al_at(cvecs, al_mod(j, nworkers)), al_div(j, nworkers)), acc)
    );
  }
}

/// Collects element 11 of every worker result as a vector per chunk (index = round-robin position).
[[nodiscard]] AlVal xa_air_rr_chunk_vecs_loop(auto res_vec, auto idx, auto acc) {
  if (idx >= al_len(res_vec)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_rr_chunk_vecs_loop(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      al_cons(xa_air_list_to_vec(al_nth(int64_t{11}, al_at(res_vec, idx))), acc)
    );
  }
}

/// Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`.
[[nodiscard]] AlVal xa_comp_tmpl_skip_to_sp(auto s, auto i, auto end) {
  if ((i >= end) || (al_at(s, i) == int64_t{32})) {
    return i;
  } else {
    return xa_comp_tmpl_skip_to_sp(s, al_fx_add(i, int64_t{1}), end);
  }
}

/// Split line 0 of the template table into a label dictionary vector using inline byte scanning.
[[nodiscard]] AlVal xa_comp_tmpl_words(auto s, auto i, auto end, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto j = xa_comp_tmpl_skip_to_sp(s, i, end);
    return xa_comp_tmpl_words(s, al_fx_add(j, int64_t{1}), end, al_cons(al_sub(s, i, j), acc));
  }
}

/// Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks.
[[nodiscard]] AlVal xa_comp_tmpl_run_tail(auto lut, auto s, auto i, auto j, auto acc) {
  const auto nc = al_fx_sub(j, i);
  if (nc == int64_t{0}) {
    return al_cons(int64_t{0}, acc);
  } else {
    const auto nb = al_shr(al_fx_mul(nc, int64_t{3}), int64_t{2});
    const auto w = xa_air_m4b_tmpl_wpart(lut, s, i, j, int64_t{0}, int64_t{0});
    if ((nb == al_shr(al_fx_mul(al_fx_sub(nc, int64_t{1}), int64_t{3}), int64_t{2})) ||
      (w >= al_shl(int64_t{1}, al_fx_mul(nb, int64_t{8})))) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      return al_cons(nb, al_cons((al_shl(nb, int64_t{56}) | w), acc));
    }
  }
}

/// Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space.
[[nodiscard]] AlVal xa_comp_tmpl_run_direct(auto lut, auto s, auto i, auto end, auto pos, auto acc) {
  if (al_fx_add(i, int64_t{8}) <= end) {
    const auto v0 = al_at(lut, al_at(s, i));
    const auto v1 = al_at(lut, al_at(s, al_fx_add(i, int64_t{1})));
    const auto v2 = al_at(lut, al_at(s, al_fx_add(i, int64_t{2})));
    const auto v3 = al_at(lut, al_at(s, al_fx_add(i, int64_t{3})));
    const auto v4 = al_at(lut, al_at(s, al_fx_add(i, int64_t{4})));
    const auto v5 = al_at(lut, al_at(s, al_fx_add(i, int64_t{5})));
    const auto v6 = al_at(lut, al_at(s, al_fx_add(i, int64_t{6})));
    const auto v7 = al_at(lut, al_at(s, al_fx_add(i, int64_t{7})));
    if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) <= int64_t{63}) {
      const auto w = (int64_t{432345564227567616LL} | (v0 | (al_shl(v1, int64_t{6}) | (al_shl(v2, int64_t{12}) | (al_shl(v3, int64_t{18}) | (al_shl(v4, int64_t{24}) | (al_shl(v5, int64_t{30}) | (al_shl(v6, int64_t{36}) | al_shl(v7, int64_t{42})))))))));
      return xa_comp_tmpl_run_direct(
        lut,
        s,
        al_fx_add(i, int64_t{8}),
        end,
        al_fx_add(pos, int64_t{6}),
        al_cons(w, acc)
      );
    } else {
      const auto j = xa_comp_tmpl_skip_to_sp(s, i, al_fx_add(i, int64_t{8}));
      const auto rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc);
      return al_list(al_fx_add(j, int64_t{1}), al_fx_add(pos, al_head(rt)), al_tail(rt));
    }
  } else {
    const auto j = xa_comp_tmpl_skip_to_sp(s, i, end);
    const auto rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc);
    return al_list(al_fx_add(j, int64_t{1}), al_fx_add(pos, al_head(rt)), al_tail(rt));
  }
}

/// Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries.
[[nodiscard]] AlVal xa_comp_tmpl_pieces(auto lut, auto s, auto i, auto end, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto r = xa_comp_tmpl_run_direct(lut, s, i, end, int64_t{0}, nullptr);
    return xa_comp_tmpl_pieces(
      lut,
      s,
      al_nth(int64_t{0}, r),
      end,
      al_cons(al_cons(al_nth(int64_t{1}, r), al_reverse(al_nth(int64_t{2}, r))), acc)
    );
  }
}

/// Fast two-character base64 dictionary/pool index decoder with inline LUT checks.
// local
[[nodiscard]] AlVal xa_comp_tmpl_idx2(auto lut, auto s, auto i) {
  const auto a = al_at(lut, al_at(s, i));
  const auto b = al_at(lut, al_at(s, al_fx_add(i, int64_t{1})));
  if ((a | b) > int64_t{63}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return (a | al_shl(b, int64_t{6}));
  }
}

/// Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil.
// local
[[nodiscard]] AlVal xa_comp_tmpl_records(auto lut, auto s, auto i, auto n, auto dict, auto shard, auto o2_p, auto acc, auto acc2) {
  if (i >= n) {
    return al_cons(acc, acc2);
  } else {
    const auto eol = al_string_find(s, "\n", i);
    const auto o2 = (al_at(s, i) == int64_t{42});
    if (al_truthy(o2) && (!al_truthy(o2_p))) {
      if (eol < al_fx_add(i, int64_t{4})) {
        return xa_air_m4b_tmpl_corrupt();
      } else {
        return xa_comp_tmpl_records(
          lut,
          s,
          al_fx_add(eol, int64_t{1}),
          n,
          dict,
          shard,
          o2_p,
          acc,
          acc2
        );
      }
    } else {
      const auto st = al_if(al_truthy(o2), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return i; });
      if (eol < al_fx_add(st, int64_t{3})) {
        return xa_air_m4b_tmpl_corrupt();
      } else {
        const auto name = al_at(dict, xa_comp_tmpl_idx2(lut, s, st));
        const auto start = al_fx_add(al_shl(st, int64_t{4}), shard);
        if (al_truthy(o2)) {
          return xa_comp_tmpl_records(
            lut,
            s,
            al_fx_add(eol, int64_t{1}),
            n,
            dict,
            shard,
            o2_p,
            acc,
            al_put(acc2, name, start)
          );
        } else {
          return xa_comp_tmpl_records(
            lut,
            s,
            al_fx_add(eol, int64_t{1}),
            n,
            dict,
            shard,
            o2_p,
            al_put(acc, name, start),
            acc2
          );
        }
      }
    }
  }
}

/// Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`).
// local
[[nodiscard]] AlVal xa_comp_tmpl_shard_opts(auto lut, auto text, auto shard, auto o1, auto o2, auto fpre, auto o2_p, auto lazy_p) {
  const auto n = al_len(text);
  if (n == int64_t{0}) {
    return al_list(
      std::vector<AlVal>{text, std::vector<AlVal>{}, std::vector<AlVal>{}, int64_t{-1}},
      o1,
      o2,
      fpre
    );
  } else {
    const auto e1 = al_string_find(text, "\n", int64_t{0});
    const auto e2 = ((e1 < int64_t{0}) ? int64_t{-1} : al_string_find(text, "\n", al_fx_add(e1, int64_t{1})));
    if ((e2 < int64_t{0}) || (!(al_at(text, al_fx_sub(n, int64_t{1})) == int64_t{10}))) {
      return xa_air_m4b_tmpl_corrupt();
    } else {
      const auto lk = xa_air_m4b_tmpl_link_at(text, al_fx_add(e2, int64_t{1}), n);
      const auto r0 = al_if((lk < int64_t{0}), [&]() { return al_fx_add(e2, int64_t{1}); }, [&]() { return al_fx_add(al_string_find(text, "\n", lk), int64_t{1}); });
      const auto dict = xa_comp_tmpl_words(text, int64_t{0}, e1, nullptr);
      const auto features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre);
      const auto recs = xa_comp_tmpl_records(lut, text, al_head(features), n, dict, shard, o2_p, o1, o2);
      const auto pcs = al_if(al_truthy(lazy_p), [&]() { return al_cons(al_fx_add(e1, int64_t{1}), e2); }, [&]() { return xa_comp_tmpl_pieces(lut, text, al_fx_add(e1, int64_t{1}), e2, nullptr); });
      return al_list(
        std::vector<AlVal>{text, dict, pcs, lk},
        al_head(recs),
        al_tail(recs),
        al_tail(features)
      );
    }
  }
}

/// Fast template shard decoder with the same record and feature metadata as the reference decoder.
[[nodiscard]] AlVal xa_comp_tmpl_shard(auto lut, auto text, auto shard, auto o1, auto o2, auto fpre) {
  return xa_comp_tmpl_shard_opts(lut, text, shard, o1, o2, fpre, true, nullptr);
}

/// Parse shard tables in order using `o2-p` and `lazy-p` flags.
// local
[[nodiscard]] AlVal xa_comp_tmpl_index_opts(auto lut, auto texts, auto shard, auto subs, auto o1, auto o2, auto fpre, auto o2_p, auto lazy_p) {
  if (al_is_null(texts)) {
    return std::vector<AlVal>{
      xa_air_list_to_vec(al_reverse(subs)),
      nullptr,
      nullptr,
      o1,
      lut,
      o2,
      fpre,
    };
  } else if (shard >= xa_air_m4b_tmpl_max_shards()) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    const auto r = xa_comp_tmpl_shard_opts(lut, al_head(texts), shard, o1, o2, fpre, o2_p, lazy_p);
    return xa_comp_tmpl_index_opts(
      lut,
      al_tail(texts),
      al_fx_add(shard, int64_t{1}),
      al_cons(al_head(r), subs),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      o2_p,
      lazy_p
    );
  }
}

/// Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them.
[[nodiscard]] AlVal xa_comp_tmpl_index_loop(auto lut, auto texts, auto shard, auto subs, auto o1, auto o2, auto fpre) {
  return xa_comp_tmpl_index_opts(lut, texts, shard, subs, o1, o2, fpre, true, nullptr);
}

/// Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set.
[[nodiscard]] AlVal xa_comp_tmpl_index(auto texts) {
  return xa_comp_tmpl_index_opts(
    xa_air_m4b_tmpl_lut(int64_t{255}, nullptr),
    texts,
    int64_t{0},
    nullptr,
    AlMap{},
    AlMap{},
    AlMap{},
    true,
    nullptr
  );
}

/// Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time.
[[nodiscard]] AlVal xa_comp_tmpl_index_fast(auto texts, auto o2_p) {
  return xa_comp_tmpl_index_opts(
    xa_air_m4b_tmpl_lut(int64_t{255}, nullptr),
    texts,
    int64_t{0},
    nullptr,
    AlMap{},
    AlMap{},
    AlMap{},
    o2_p,
    true
  );
}

/// Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token).
// local
[[nodiscard]] AlVal xa_comp_tmpl_scan_rec_pieces(auto lut, auto s, auto i, auto end, auto need) {
  if (al_eq(need, al_sym("all")) || (i >= end)) {
    return need;
  } else {
    const auto p = al_string_find(s, " #", i);
    if ((p < int64_t{0}) || (p >= end)) {
      return need;
    } else {
      const auto j = al_fx_add(p, int64_t{4});
      if ((j <= end) && ((j == end) || (al_at(s, j) == int64_t{32}))) {
        const auto a = al_at(lut, al_at(s, al_fx_add(p, int64_t{2})));
        const auto b = al_at(lut, al_at(s, al_fx_add(p, int64_t{3})));
        if ((a | b) > int64_t{63}) {
          return al_sym("all");
        } else {
          return xa_comp_tmpl_scan_rec_pieces(
            lut,
            s,
            j,
            end,
            al_put(need, (a | al_shl(b, int64_t{6})), true)
          );
        }
      } else {
        return al_sym("all");
      }
    }
  }
}

/// Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link.
// local
[[nodiscard]] AlVal xa_comp_tmpl_scan_starts_pieces(auto starts, auto subs, auto lut, auto need_m) {
  if (al_is_null(starts)) {
    return need_m;
  } else {
    const auto st = al_head(starts);
    const auto sh = (st & int64_t{15});
    const auto sub = al_at(subs, sh);
    const auto pcs = al_at_c<2>(sub);
    if (al_is_vec(pcs)) {
      return xa_comp_tmpl_scan_starts_pieces(al_tail(starts), subs, lut, need_m);
    } else {
      const auto s = al_at_c<0>(sub);
      const auto off = al_shr(st, int64_t{4});
      const auto end = al_string_find(s, "\n", off);
      const auto cur0 = al_get(need_m, sh);
      const auto cur = al_if(al_is_null(cur0), [&]() { return AlMap{}; }, [&]() { return cur0; });
      const auto nxt = xa_comp_tmpl_scan_rec_pieces(lut, s, off, end, cur);
      return xa_comp_tmpl_scan_starts_pieces(al_tail(starts), subs, lut, al_put(need_m, sh, nxt));
    }
  }
}

/// Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place.
// local
[[nodiscard]] AlVal xa_comp_tmpl_pieces_sel(auto lut, auto s, auto i, auto end, auto need, auto idx, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (al_eq(need, al_sym("all")) || al_has(need, idx)) {
    const auto r = xa_comp_tmpl_run_direct(lut, s, i, end, int64_t{0}, nullptr);
    return xa_comp_tmpl_pieces_sel(
      lut,
      s,
      al_nth(int64_t{0}, r),
      end,
      need,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_nth(int64_t{1}, r), al_reverse(al_nth(int64_t{2}, r))), acc)
    );
  } else {
    const auto j = xa_comp_tmpl_skip_to_sp(s, i, end);
    return xa_comp_tmpl_pieces_sel(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      need,
      al_fx_add(idx, int64_t{1}),
      al_cons(nullptr, acc)
    );
  }
}

/// Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`).
// local
[[nodiscard]] AlVal xa_comp_tmpl_mat_subs(auto subs, auto k, auto n, auto lut, auto need_m, auto acc) {
  if (k >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto sub = al_at(subs, k);
    const auto pcs = al_at_c<2>(sub);
    if (al_is_vec(pcs)) {
      return xa_comp_tmpl_mat_subs(subs, al_fx_add(k, int64_t{1}), n, lut, need_m, al_cons(sub, acc));
    } else {
      const auto need = al_if(al_eq(need_m, al_sym("all")), [&]() { return al_sym("all"); }, [&]() { return al_get(need_m, k); });
      const auto pv = [&]() -> AlVal {
        if (al_is_null(need) || ((!(al_eq(need, al_sym("all")))) && (al_len(need) == int64_t{0}))) {
          return std::vector<AlVal>{};
        } else {
          return xa_comp_tmpl_pieces_sel(
            lut,
            al_at_c<0>(sub),
            al_head(pcs),
            al_tail(pcs),
            need,
            int64_t{0},
            nullptr
          );
        }
      }();
      return xa_comp_tmpl_mat_subs(
        subs,
        al_fx_add(k, int64_t{1}),
        n,
        lut,
        need_m,
        al_cons(std::vector<AlVal>{al_at_c<0>(sub), al_at_c<1>(sub), pv, al_at_c<3>(sub)}, acc)
      );
    }
  }
}

/// Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors.
// local
[[nodiscard]] AlVal xa_comp_tmpl_materialize_all(auto index) {
  const auto subs = al_at_c<0>(index);
  const auto n = al_len(subs);
  const auto lut = al_at_c<4>(index);
  if ((n > int64_t{0}) && al_is_vec(al_at_c<2>(al_at_c<0>(subs)))) {
    return index;
  } else {
    return std::vector<AlVal>{
      xa_comp_tmpl_mat_subs(subs, int64_t{0}, n, lut, al_sym("all"), nullptr),
      al_at_c<1>(index),
      al_at_c<2>(index),
      al_at_c<3>(index),
      lut,
      al_at_c<5>(index),
      al_at_c<6>(index),
    };
  }
}

/// Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager.
[[nodiscard]] AlVal xa_comp_tmpl_materialize_pieces(auto index, auto starts) {
  const auto subs = al_at_c<0>(index);
  const auto n = al_len(subs);
  const auto lut = al_at_c<4>(index);
  const auto need_m = xa_comp_tmpl_scan_starts_pieces(starts, subs, lut, AlMap{});
  if (al_len(need_m) == int64_t{0}) {
    if ((n > int64_t{0}) && al_is_vec(al_at_c<2>(al_at_c<0>(subs)))) {
      return index;
    } else {
      return std::vector<AlVal>{
        xa_comp_tmpl_mat_subs(subs, int64_t{0}, n, lut, need_m, nullptr),
        al_at_c<1>(index),
        al_at_c<2>(index),
        al_at_c<3>(index),
        lut,
        al_at_c<5>(index),
        al_at_c<6>(index),
      };
    }
  } else {
    return std::vector<AlVal>{
      xa_comp_tmpl_mat_subs(subs, int64_t{0}, n, lut, need_m, nullptr),
      al_at_c<1>(index),
      al_at_c<2>(index),
      al_at_c<3>(index),
      lut,
      al_at_c<5>(index),
      al_at_c<6>(index),
    };
  }
}

/// Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
/// (preserving first-definition precedence identically to `xa-par-shift-defs`).
// local
[[nodiscard]] AlVal xa_comp_tmpl_defs_direct(auto lut, auto s, auto i, auto end, auto dict, auto labels, auto vbase, auto pos, auto gtbl) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{33}))) {
    return al_cons(i, gtbl);
  } else if (al_fx_add(i, int64_t{3}) > end) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    const auto j = xa_comp_tmpl_skip_to_sp(s, al_fx_add(i, int64_t{3}), end);
    const auto g = al_at(dict, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
    const auto label = [&]() -> AlVal {
      if (al_is_null(labels)) {
        return g;
      } else {
        const auto h = xa_sb_get_val(g, labels);
        if (al_is_null(h)) {
          return g;
        } else {
          return h;
        }
      }
    }();
    const auto addr = al_fx_add(vbase, al_fx_add(pos, xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{3}), j)));
    const auto gtbl1 = al_if(al_is_null(xa_lbl_get_val(label, gtbl)), [&]() { return xa_lbl_put(label, addr, gtbl); }, [&]() { return gtbl; });
    return xa_comp_tmpl_defs_direct(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      labels,
      vbase,
      pos,
      gtbl1
    );
  }
}

/// Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`.
// local
[[nodiscard]] AlVal xa_comp_tmpl_code_direct(auto lut, auto s, auto i, auto end, auto sdict, auto pieces, auto vbase, auto pos, auto labels, auto acc) {
  if (i >= end) {
    return al_cons(pos, acc);
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{64}) {
      const auto j = al_fx_add(i, int64_t{3});
      if ((j <= end) && ((j == end) || (al_at(s, j) == int64_t{32}))) {
        const auto g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
        const auto label = [&]() -> AlVal {
          if (al_is_null(labels)) {
            return g;
          } else {
            const auto h = xa_sb_get_val(g, labels);
            if (al_is_null(h)) {
              return g;
            } else {
              return h;
            }
          }
        }();
        const auto next = al_fx_add(pos, int64_t{4});
        return xa_comp_tmpl_code_direct(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sdict,
          pieces,
          vbase,
          next,
          labels,
          al_cons(al_cons(label, al_fx_add(vbase, next)), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else if (c == int64_t{35}) {
      const auto j = al_fx_add(i, int64_t{3});
      if ((j <= end) && ((j == end) || (al_at(s, j) == int64_t{32}))) {
        const auto piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
        return xa_comp_tmpl_code_direct(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sdict,
          pieces,
          vbase,
          al_fx_add(pos, al_head(piece)),
          labels,
          xa_rev_prepend(al_tail(piece), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else {
      const auto r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc);
      return xa_comp_tmpl_code_direct(
        lut,
        s,
        al_nth(int64_t{0}, r),
        end,
        sdict,
        pieces,
        vbase,
        al_nth(int64_t{1}, r),
        labels,
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`).
// local
[[nodiscard]] AlVal xa_comp_tmpl_link_direct(auto index, auto start, auto cur_id, auto mod, auto vbase, auto pos, auto acc, auto gtbl) {
  const auto sub = al_at(al_at_c<0>(index), (start & int64_t{15}));
  const auto s = al_at_c<0>(sub);
  const auto dict = al_at_c<1>(sub);
  const auto pieces = al_at_c<2>(sub);
  const auto lut = al_at_c<4>(index);
  const auto off = al_shr(start, int64_t{4});
  const auto end = al_string_find(s, "\n", off);
  const auto h = al_fx_add(off, int64_t{3});
  const auto hend = xa_comp_tmpl_skip_to_sp(s, h, end);
  const auto kind = al_at(s, h);
  const auto i0 = xa_air_m4b_tmpl_skip_deps(s, al_fx_add(hend, int64_t{1}), end);
  const auto c0 = al_if((i0 < end), [&]() { return al_at(s, i0); }, [&]() { return int64_t{0}; });
  const auto has_ev = ((c0 == int64_t{36}) || (c0 == int64_t{39}) || (c0 == int64_t{38}));
  const auto ev = [&]() -> AlVal {
    if (al_truthy(has_ev)) {
      return xa_air_m4b_tmpl_events(
        lut,
        s,
        i0,
        end,
        dict,
        int64_t{1},
        xa_air_m4b_cmod_set_id(mod, cur_id),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto i1 = al_if(al_truthy(has_ev), [&]() { return al_head(ev); }, [&]() { return i0; });
  const auto m0 = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{1}, ev); }, [&]() { return mod; });
  const auto id1 = al_if(al_truthy(has_ev), [&]() { return xa_cmod_xcmid(m0); }, [&]() { return cur_id; });
  const auto labels = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{2}, ev); }, [&]() { return nullptr; });
  const auto next_id = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{3}, ev); }, [&]() { return int64_t{1}; });
  const auto has_bc = ((i1 < end) && (al_at(s, i1) == int64_t{37}));
  const auto bc = al_if(al_truthy(has_bc), [&]() { return xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict, nullptr); }, [&]() { return nullptr; });
  const auto i2 = al_if(al_truthy(has_bc), [&]() { return al_head(bc); }, [&]() { return i1; });
  const auto bclos = al_if(al_truthy(has_bc), [&]() { return al_tail(bc); }, [&]() { return nullptr; });
  const auto pad = xa_air_m4b_rt_align_pad(kind, mod, pos);
  const auto pos1 = al_fx_add(pos, pad);
  const auto acc1 = al_if((pad == int64_t{0}), [&]() { return acc; }, [&]() { return xa_push_nops_raw(pad, acc); });
  const auto df = xa_comp_tmpl_defs_direct(lut, s, i2, end, dict, labels, vbase, pos1, gtbl);
  const auto i3 = al_head(df);
  const auto has_dt = ((i3 < end) && (al_at(s, i3) == int64_t{46}));
  const auto dt = al_if(al_truthy(has_dt), [&]() { return xa_air_m4b_tmpl_data(lut, s, i3, end, dict, labels, m0); }, [&]() { return nullptr; });
  const auto i4 = al_if(al_truthy(has_dt), [&]() { return al_head(dt); }, [&]() { return i3; });
  const auto m1 = al_if(al_truthy(has_dt), [&]() { return al_tail(dt); }, [&]() { return m0; });
  const auto code = xa_comp_tmpl_code_direct(lut, s, i4, end, dict, pieces, vbase, pos1, labels, acc1);
  const auto gap = al_fx_sub(xa_air_m4b_tmpl_num(s, al_fx_add(h, int64_t{1}), hend), next_id);
  if (gap < int64_t{0}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return al_list(al_fx_add(id1, gap), m1, al_head(code), al_tail(code), al_tail(df), bclos);
  }
}

/// Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing.
// local
[[nodiscard]] AlVal xa_comp_rt_stream_chunk_loop(auto starts, auto cur_id, auto mod, auto vbase, auto pos, auto acc, auto gtbl, auto collect_bc_p, auto bacc, auto tmpl) {
  if (al_is_null(starts)) {
    return al_list(
      mod,
      pos,
      acc,
      gtbl,
      al_if(al_truthy(collect_bc_p), [&]() { return xa_air_list_to_vec(al_reverse(bacc)); }, [&]() { return nullptr; })
    );
  } else {
    const auto res = xa_comp_tmpl_link_direct(tmpl, al_head(starts), cur_id, mod, vbase, pos, acc, gtbl);
    return xa_comp_rt_stream_chunk_loop(
      al_tail(starts),
      al_nth(int64_t{0}, res),
      al_nth(int64_t{1}, res),
      vbase,
      al_nth(int64_t{2}, res),
      al_nth(int64_t{3}, res),
      al_nth(int64_t{4}, res),
      collect_bc_p,
      al_if(al_truthy(collect_bc_p), [&]() { return al_cons(al_nth(int64_t{5}, res), bacc); }, [&]() { return bacc; }),
      tmpl
    );
  }
}

/// Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
/// preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
// local
[[nodiscard]] AlVal xa_comp_rt_stream_buckets(auto bmap, auto k, auto nworkers, auto id0, auto cmodp, auto cmod_empty, auto tmpl, auto vbase, auto pos, auto gtbl, auto acc, auto cold, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data, auto collect_bc_p, auto bvecs) {
  if (k >= nworkers) {
    const auto mod2 = xa_cmod_upd(
      cmodp,
      al_sym(":code"),
      nullptr,
      al_sym(":cold"),
      cold,
      al_sym(":id"),
      (id0 + ((nworkers + int64_t{1}) * int64_t{10000000})),
      al_sym(":lams"),
      nullptr,
      al_sym(":syms"),
      syms,
      al_sym(":symord"),
      symord,
      al_sym(":strs"),
      strs,
      al_sym(":strord"),
      strord,
      al_sym(":bigs"),
      bigs,
      al_sym(":bigord"),
      bigord,
      al_sym(":quos"),
      quos,
      al_sym(":data"),
      data
    );
    return al_list(
      mod2,
      al_list(pos, gtbl, acc),
      al_if(al_truthy(collect_bc_p), [&]() { return xa_air_list_to_vec(al_reverse(bvecs)); }, [&]() { return nullptr; })
    );
  } else {
    const auto base_id = (id0 + ((k + int64_t{1}) * int64_t{10000000}));
    const auto st = al_reverse(xa_sb_get_val(k, bmap));
    const auto r = xa_comp_rt_stream_chunk_loop(
      st,
      base_id,
      xa_air_m4b_cmod_set_id(cmod_empty, base_id),
      vbase,
      pos,
      acc,
      gtbl,
      collect_bc_p,
      nullptr,
      tmpl
    );
    const auto mf = al_nth(int64_t{0}, r);
    const auto pos1 = al_nth(int64_t{1}, r);
    const auto cpad = xa_align32_pad(pos1);
    const auto pos2 = al_fx_add(pos1, cpad);
    const auto acc2 = xa_push_nops(cpad, al_nth(int64_t{2}, r));
    const auto csyms = xa_cmod_xcmsymord(mf);
    const auto cstrs = xa_cmod_xcmstrord(mf);
    const auto cbigs = xa_cmod_xcmbigord(mf);
    return xa_comp_rt_stream_buckets(
      bmap,
      al_fx_add(k, int64_t{1}),
      nworkers,
      id0,
      cmodp,
      cmod_empty,
      tmpl,
      vbase,
      pos2,
      al_nth(int64_t{3}, r),
      acc2,
      xa_append_fast(xa_cmod_xcmcold(mf), cold),
      al_if(al_is_null(csyms), [&]() { return syms; }, [&]() { return xa_par_merge_intern_map(csyms, syms); }),
      xa_append_fast(csyms, symord),
      al_if(al_is_null(cstrs), [&]() { return strs; }, [&]() { return xa_par_merge_intern_map(cstrs, strs); }),
      xa_append_fast(cstrs, strord),
      al_if(al_is_null(cbigs), [&]() { return bigs; }, [&]() { return xa_par_merge_intern_map(cbigs, bigs); }),
      xa_append_fast(cbigs, bigord),
      xa_append_fast(xa_cmod_xcmquos(mf), quos),
      xa_append_fast(xa_cmod_xcmdata(mf), data),
      collect_bc_p,
      al_if(al_truthy(collect_bc_p), [&]() { return al_cons(al_nth(int64_t{4}, r), bvecs); }, [&]() { return bvecs; })
    );
  }
}

/// Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`).
[[nodiscard]] AlVal xa_comp_tmpl_defs(auto lut, auto s, auto i, auto end, auto dict, auto labels, auto pos, auto sdefs) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{33}))) {
    return al_cons(i, sdefs);
  } else if (al_fx_add(i, int64_t{3}) > end) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    const auto j = xa_comp_tmpl_skip_to_sp(s, al_fx_add(i, int64_t{3}), end);
    const auto g = al_at(dict, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
    const auto label = [&]() -> AlVal {
      if (al_is_null(labels)) {
        return g;
      } else {
        const auto h = xa_sb_get_val(g, labels);
        if (al_is_null(h)) {
          return g;
        } else {
          return h;
        }
      }
    }();
    const auto addr = al_fx_add(pos, xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{3}), j));
    return xa_comp_tmpl_defs(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      labels,
      pos,
      al_cons(al_cons(label, addr), sdefs)
    );
  }
}

/// Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls.
[[nodiscard]] AlVal xa_comp_tmpl_code(auto lut, auto s, auto i, auto end, auto sdict, auto pieces, auto pos, auto labels, auto acc) {
  if (i >= end) {
    return al_cons(pos, acc);
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{64}) {
      const auto j = al_fx_add(i, int64_t{3});
      if ((j <= end) && ((j == end) || (al_at(s, j) == int64_t{32}))) {
        const auto g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
        const auto label = [&]() -> AlVal {
          if (al_is_null(labels)) {
            return g;
          } else {
            const auto h = xa_sb_get_val(g, labels);
            if (al_is_null(h)) {
              return g;
            } else {
              return h;
            }
          }
        }();
        const auto next = al_fx_add(pos, int64_t{4});
        return xa_comp_tmpl_code(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sdict,
          pieces,
          next,
          labels,
          al_cons(al_cons(label, next), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else if (c == int64_t{35}) {
      const auto j = al_fx_add(i, int64_t{3});
      if ((j <= end) && ((j == end) || (al_at(s, j) == int64_t{32}))) {
        const auto piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_fx_add(i, int64_t{1})));
        return xa_comp_tmpl_code(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sdict,
          pieces,
          al_fx_add(pos, al_head(piece)),
          labels,
          xa_rev_prepend(al_tail(piece), acc)
        );
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    } else {
      const auto r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc);
      return xa_comp_tmpl_code(
        lut,
        s,
        al_nth(int64_t{0}, r),
        end,
        sdict,
        pieces,
        al_nth(int64_t{1}, r),
        labels,
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates.
[[nodiscard]] AlVal xa_comp_tmpl_link_fast(auto index, auto start, auto cur_id, auto mod, auto pos, auto acc, auto sdefs) {
  const auto sub = al_at(al_at_c<0>(index), (start & int64_t{15}));
  const auto s = al_at_c<0>(sub);
  const auto dict = al_at_c<1>(sub);
  const auto pieces = al_at_c<2>(sub);
  const auto lut = al_at_c<4>(index);
  const auto off = al_shr(start, int64_t{4});
  const auto end = al_string_find(s, "\n", off);
  const auto h = al_fx_add(off, int64_t{3});
  const auto hend = xa_comp_tmpl_skip_to_sp(s, h, end);
  const auto kind = al_at(s, h);
  const auto i0 = xa_air_m4b_tmpl_skip_deps(s, al_fx_add(hend, int64_t{1}), end);
  const auto c0 = al_if((i0 < end), [&]() { return al_at(s, i0); }, [&]() { return int64_t{0}; });
  const auto has_ev = ((c0 == int64_t{36}) || (c0 == int64_t{39}) || (c0 == int64_t{38}));
  const auto ev = [&]() -> AlVal {
    if (al_truthy(has_ev)) {
      return xa_air_m4b_tmpl_events(
        lut,
        s,
        i0,
        end,
        dict,
        int64_t{1},
        xa_air_m4b_cmod_set_id(mod, cur_id),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto i1 = al_if(al_truthy(has_ev), [&]() { return al_head(ev); }, [&]() { return i0; });
  const auto m0 = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{1}, ev); }, [&]() { return mod; });
  const auto id1 = al_if(al_truthy(has_ev), [&]() { return xa_cmod_xcmid(m0); }, [&]() { return cur_id; });
  const auto labels = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{2}, ev); }, [&]() { return nullptr; });
  const auto next_id = al_if(al_truthy(has_ev), [&]() { return al_nth(int64_t{3}, ev); }, [&]() { return int64_t{1}; });
  const auto has_bc = ((i1 < end) && (al_at(s, i1) == int64_t{37}));
  const auto bc = al_if(al_truthy(has_bc), [&]() { return xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict, nullptr); }, [&]() { return nullptr; });
  const auto i2 = al_if(al_truthy(has_bc), [&]() { return al_head(bc); }, [&]() { return i1; });
  const auto bclos = al_if(al_truthy(has_bc), [&]() { return al_tail(bc); }, [&]() { return nullptr; });
  const auto pad = xa_air_m4b_rt_align_pad(kind, mod, pos);
  const auto pos1 = al_fx_add(pos, pad);
  const auto acc1 = al_if((pad == int64_t{0}), [&]() { return acc; }, [&]() { return xa_push_nops_raw(pad, acc); });
  const auto df = xa_comp_tmpl_defs(lut, s, i2, end, dict, labels, pos1, sdefs);
  const auto i3 = al_head(df);
  const auto has_dt = ((i3 < end) && (al_at(s, i3) == int64_t{46}));
  const auto dt = al_if(al_truthy(has_dt), [&]() { return xa_air_m4b_tmpl_data(lut, s, i3, end, dict, labels, m0); }, [&]() { return nullptr; });
  const auto i4 = al_if(al_truthy(has_dt), [&]() { return al_head(dt); }, [&]() { return i3; });
  const auto m1 = al_if(al_truthy(has_dt), [&]() { return al_tail(dt); }, [&]() { return m0; });
  const auto code = xa_comp_tmpl_code(lut, s, i4, end, dict, pieces, pos1, labels, acc1);
  const auto gap = al_fx_sub(xa_air_m4b_tmpl_num(s, al_fx_add(h, int64_t{1}), hend), next_id);
  if (gap < int64_t{0}) {
    return xa_air_m4b_tmpl_corrupt();
  } else {
    return al_list(al_fx_add(id1, gap), m1, al_head(code), al_tail(code), al_tail(df), bclos);
  }
}

/// Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`.
[[nodiscard]] AlVal xa_comp_rt_reg_entry_key_names(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_comp_rt_reg_entry_key_names(
      al_tail(names),
      xa_sb_put(al_str(al_head(names)), true, acc)
    );
  }
}

/// Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples.
[[nodiscard]] AlVal xa_comp_rt_reg_alias_keys(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return acc;
  } else {
    const auto it = al_head(attrs);
    if (al_is_pair(it) && al_equal(al_str(al_head(it)), "entry")) {
      return xa_comp_rt_reg_alias_keys(
        al_tail(attrs),
        xa_comp_rt_reg_entry_key_names(al_tail(it), acc)
      );
    } else {
      return xa_comp_rt_reg_alias_keys(al_tail(attrs), acc);
    }
  }
}

/// Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities.
[[nodiscard]] AlVal xa_comp_rt_full_fast_loop(auto forms, auto data_rev, auto rforms_rev, auto key_m) {
  if (al_is_null(forms)) {
    return al_list(al_reverse(data_rev), al_reverse(rforms_rev), xa_air_rt_add_tramp_lbls(key_m));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "data")) {
      const auto dr = xa_air_parse_data(f);
      if (al_truthy(xa_air_err_p(dr))) {
        throw std::runtime_error(al_str(al_tail(dr)));
      } else {
        return xa_comp_rt_full_fast_loop(
          al_tail(forms),
          al_cons(al_tail(dr), data_rev),
          rforms_rev,
          key_m
        );
      }
    } else if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto hdr = xa_air_rt_parse_routine_hdr(f);
      const auto nm = al_nth(int64_t{0}, hdr);
      const auto km1 = xa_comp_rt_reg_alias_keys(al_nth(int64_t{3}, hdr), xa_sb_put(nm, true, key_m));
      return xa_comp_rt_full_fast_loop(al_tail(forms), data_rev, al_cons(f, rforms_rev), km1);
    } else {
      throw std::runtime_error(al_str("xa-air-rt: unknown module form"));
    }
  }
}

/// Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy).
[[nodiscard]] AlVal xa_comp_rt_full_fast() {
  const auto r = xa_comp_rt_full_fast_loop(xa_air_rt_full_merged_forms(), nullptr, nullptr, AlMap{});
  return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), nullptr, al_nth(int64_t{2}, r));
}

/// Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
/// returns nil if any routine lacks a template.
[[nodiscard]] AlVal xa_comp_rt_tmpl_starts(auto rforms, auto tmpl, auto mod, auto acc) {
  if (al_is_null(rforms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(rforms);
    const auto st = xa_air_m4b_tmpl_find(
      tmpl,
      al_if(al_is_str(f), [&]() { return f; }, [&]() { return xa_air_rt_routine_name(f); }),
      mod
    );
    if (al_is_null(st)) {
      return nullptr;
    } else {
      return xa_comp_rt_tmpl_starts(al_tail(rforms), tmpl, mod, al_cons(st, acc));
    }
  }
}

/// Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work.
[[nodiscard]] AlVal xa_comp_rt_tmpl_chunk_loop(auto starts, auto cur_id, auto mod, auto pos, auto acc, auto sdefs, auto collect_bc_p, auto bacc, auto tmpl) {
  if (al_is_null(starts)) {
    return al_list(
      xa_air_m4b_cmod_set_id(mod, cur_id),
      al_list(pos, nullptr, acc),
      sdefs,
      al_if(al_truthy(collect_bc_p), [&]() { return al_reverse(bacc); }, [&]() { return nullptr; })
    );
  } else {
    const auto res = xa_comp_tmpl_link_fast(tmpl, al_head(starts), cur_id, mod, pos, acc, sdefs);
    return xa_comp_rt_tmpl_chunk_loop(
      al_tail(starts),
      al_nth(int64_t{0}, res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      al_nth(int64_t{3}, res),
      al_nth(int64_t{4}, res),
      collect_bc_p,
      al_if(al_truthy(collect_bc_p), [&]() { return al_cons(al_nth(int64_t{5}, res), bacc); }, [&]() { return bacc; }),
      tmpl
    );
  }
}

/// Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record.
[[nodiscard]] AlVal xa_comp_rt_par_tmpl_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_starts = al_nth(int64_t{1}, task);
  const auto mod1b = al_nth(int64_t{2}, task);
  const auto tmpl = al_nth(int64_t{3}, task);
  const auto collect_bc_p = al_nth(int64_t{4}, task);
  const auto m0 = xa_cmod_upd(
    mod1b,
    al_sym(":code"),
    nullptr,
    al_sym(":cold"),
    nullptr,
    al_sym(":id"),
    base_id,
    al_sym(":lams"),
    nullptr,
    al_sym(":symord"),
    nullptr,
    al_sym(":strord"),
    nullptr,
    al_sym(":bigord"),
    nullptr,
    al_sym(":quos"),
    nullptr,
    al_sym(":data"),
    nullptr
  );
  const auto res = xa_comp_rt_tmpl_chunk_loop(
    chunk_starts,
    base_id,
    m0,
    int64_t{0},
    nullptr,
    nullptr,
    collect_bc_p,
    nullptr,
    tmpl
  );
  const auto mf = al_nth(int64_t{0}, res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto cpos0 = al_head(csst);
  const auto cpad = xa_align32_pad(cpos0);
  const auto cpos = al_fx_add(cpos0, cpad);
  const auto cacc = xa_push_nops(cpad, al_nth(int64_t{2}, csst));
  const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed),
    al_nth(int64_t{2}, res),
    xa_cmod_xcmcold(mf),
    xa_cmod_xcmsymord(mf),
    xa_cmod_xcmstrord(mf),
    xa_cmod_xcmbigord(mf),
    xa_cmod_xcmquos(mf),
    xa_cmod_xcmdata(mf),
    al_nth(int64_t{3}, res)
  );
}

/// Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records.
// local
[[nodiscard]] AlVal xa_comp_rt_live_from_forms(auto forms, auto pal_m, auto visited, auto check_ffi_p, auto acc, auto em) {
  if (al_is_null(forms)) {
    return al_cons(acc, em);
  } else {
    const auto f = al_head(forms);
    const auto lbl = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    if (al_is_str(lbl) &&
      al_has(visited, lbl) &&
      (al_is_null(pal_m) || (!(al_has(pal_m, lbl)))) &&
      ((!al_truthy(check_ffi_p)) ||
        (!al_truthy(xa_air_rt_pal_ffi_str_p(lbl))) ||
        al_has(visited, "rt_ffi_trap_msg"))) {
      const auto dr = xa_air_parse_data(f);
      if (al_truthy(xa_air_err_p(dr))) {
        throw std::runtime_error(al_str(al_tail(dr)));
      } else {
        return xa_comp_rt_live_from_forms(
          al_tail(forms),
          pal_m,
          visited,
          check_ffi_p,
          al_cons(al_tail(dr), acc),
          al_put(em, lbl, true)
        );
      }
    } else {
      return xa_comp_rt_live_from_forms(al_tail(forms), pal_m, visited, check_ffi_p, acc, em);
    }
  }
}

/// Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`.
// local
[[nodiscard]] AlVal xa_comp_rt_add_raw(auto lbl, auto payload, auto visited, auto acc, auto em) {
  if (al_has(visited, lbl)) {
    const auto dr = xa_air_parse_data(al_list(al_sym("data"), lbl, "raw", payload));
    if (al_truthy(xa_air_err_p(dr))) {
      throw std::runtime_error(al_str(al_tail(dr)));
    } else {
      return al_cons(al_cons(al_tail(dr), acc), al_put(em, lbl, true));
    }
  } else {
    return al_cons(acc, em);
  }
}

/// Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups.
// local
[[nodiscard]] AlVal xa_comp_rt_scan_visited(auto ks, auto gmask, auto rtds) {
  if (al_is_null(ks)) {
    return al_cons(gmask, rtds);
  } else {
    const auto k = al_head(ks);
    if (!al_is_str(k)) {
      return xa_comp_rt_scan_visited(al_tail(ks), gmask, rtds);
    } else if (al_equal(k, "rt_ffi_trap_msg")) {
      return xa_comp_rt_scan_visited(al_tail(ks), (gmask | int64_t{32}), rtds);
    } else if (al_string_eq_at(k, int64_t{0}, "rt_d_")) {
      const auto m1 = [&]() -> AlVal {
        if (al_string_eq_at(k, int64_t{5}, "w1n_") ||
          al_string_eq_at(k, int64_t{5}, "ryu_") ||
          al_equal(k, "rt_d_digits100") ||
          al_equal(k, "rt_d_f64_pow10") ||
          al_equal(k, "rt_d_zero_str") ||
          al_equal(k, "rt_d_nan") ||
          al_equal(k, "rt_d_inf") ||
          al_equal(k, "rt_d_neg_inf") ||
          al_equal(k, "rt_d_pos_zero") ||
          al_equal(k, "rt_d_neg_zero") ||
          al_equal(k, "rt_d_msg_f64_int") ||
          al_equal(k, "rt_d_msg_bits_f64")) {
          return (gmask | int64_t{1});
        } else if (al_string_eq_at(k, int64_t{5}, "w1s_")) {
          return (gmask | int64_t{2});
        } else if (al_string_eq_at(k, int64_t{5}, "w1f_")) {
          return (gmask | int64_t{4});
        } else if (al_string_eq_at(k, int64_t{5}, "w1u_")) {
          return (gmask | int64_t{8});
        } else if (al_string_eq_at(k, int64_t{5}, "w2p_")) {
          return (gmask | int64_t{16});
        } else {
          return gmask;
        }
      }();
      return xa_comp_rt_scan_visited(al_tail(ks), m1, al_cons(k, rtds));
    } else {
      return xa_comp_rt_scan_visited(al_tail(ks), gmask, rtds);
    }
  }
}

/// Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order.
// local
[[nodiscard]] AlVal xa_comp_rt_live_w1n(auto visited, auto acc, auto em) {
  const auto s0 = xa_comp_rt_live_from_forms(
    sexp(
      sexp(
        al_sym("data"),
        "rt_d_msg_f64_int",
        "string",
        "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_msg_bits_f64",
        "string",
        "bits->f64 expects an integer from 0 to 18446744073709551615\n"
      ),
      sexp(al_sym("data"), "rt_d_nan", "string", "nan"),
      sexp(al_sym("data"), "rt_d_inf", "string", "inf"),
      sexp(al_sym("data"), "rt_d_neg_inf", "string", "-inf"),
      sexp(al_sym("data"), "rt_d_pos_zero", "string", "0.0"),
      sexp(al_sym("data"), "rt_d_neg_zero", "string", "-0.0"),
      sexp(al_sym("data"), "rt_d_zero_str", "string", "0"),
      sexp(al_sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"),
      sexp(
        al_sym("data"),
        "rt_d_digits100",
        "string",
        "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
      )
    ),
    nullptr,
    visited,
    nullptr,
    acc,
    em
  );
  const auto s1 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_w1n_i100_strs")) {
      return xa_comp_rt_add_raw(
        "rt_d_w1n_i100_strs",
        xa_air_rt_w1n_i100_strs_rev(int64_t{99}, nullptr),
        visited,
        al_head(s0),
        al_tail(s0)
      );
    } else {
      return s0;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_f64_pow10")) {
      return xa_comp_rt_add_raw(
        "rt_d_f64_pow10",
        xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), nullptr),
        visited,
        al_head(s1),
        al_tail(s1)
      );
    } else {
      return s1;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_w1n_ryu_hot_pos")) {
      return xa_comp_rt_add_raw(
        "rt_d_w1n_ryu_hot_pos",
        xa_air_rt_w1n_u64s_bytes(
          xa_air_rt_w1n_ryu_hot(int64_t{0}, int64_t{1}, int64_t{1}, nullptr, nullptr),
          nullptr
        ),
        visited,
        al_head(s2),
        al_tail(s2)
      );
    } else {
      return s2;
    }
  }();
  const auto s4 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_w1n_ryu_hot_inv")) {
      return xa_comp_rt_add_raw(
        "rt_d_w1n_ryu_hot_inv",
        xa_air_rt_w1n_u64s_bytes(
          xa_air_rt_w1n_ryu_hot(int64_t{0}, int64_t{1}, int64_t{1}, true, nullptr),
          nullptr
        ),
        visited,
        al_head(s3),
        al_tail(s3)
      );
    } else {
      return s3;
    }
  }();
  const auto s5 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ryu_pow10_u64")) {
      return xa_comp_rt_add_raw(
        "rt_d_ryu_pow10_u64",
        xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), nullptr),
        visited,
        al_head(s4),
        al_tail(s4)
      );
    } else {
      return s4;
    }
  }();
  const auto s6 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_w1n_p5div")) {
      return xa_comp_rt_add_raw(
        "rt_d_w1n_p5div",
        xa_air_rt_w1n_u64s_bytes(
          xa_air_rt_w1n_p5div_list(int64_t{0}, int64_t{1}, int64_t{1}, nullptr),
          nullptr
        ),
        visited,
        al_head(s5),
        al_tail(s5)
      );
    } else {
      return s5;
    }
  }();
  const auto s7 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ryu_p5")) {
      return xa_comp_rt_add_raw(
        "rt_d_ryu_p5",
        xa_air_rt_w1n_u64s_bytes(
          xa_air_rt_w1n_p5_list_loop(int64_t{26}, int64_t{1}, nullptr),
          nullptr
        ),
        visited,
        al_head(s6),
        al_tail(s6)
      );
    } else {
      return s6;
    }
  }();
  const auto s8 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ryu_bsp")) {
      return xa_comp_rt_add_raw(
        "rt_d_ryu_bsp",
        xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), nullptr),
        visited,
        al_head(s7),
        al_tail(s7)
      );
    } else {
      return s7;
    }
  }();
  const auto s9 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ryu_binv")) {
      return xa_comp_rt_add_raw(
        "rt_d_ryu_binv",
        xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), nullptr),
        visited,
        al_head(s8),
        al_tail(s8)
      );
    } else {
      return s8;
    }
  }();
  const auto s10 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ryu_csp")) {
      return xa_comp_rt_add_raw(
        "rt_d_ryu_csp",
        xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), nullptr),
        visited,
        al_head(s9),
        al_tail(s9)
      );
    } else {
      return s9;
    }
  }();
  if (al_has(visited, "rt_d_ryu_cinv")) {
    return xa_comp_rt_add_raw(
      "rt_d_ryu_cinv",
      xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), nullptr),
      visited,
      al_head(s10),
      al_tail(s10)
    );
  } else {
    return s10;
  }
}

/// Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order.
// local
[[nodiscard]] AlVal xa_comp_rt_live_w1d_raws(auto visited, auto acc, auto em) {
  const auto s0 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_empty_map_raw")) {
      return xa_comp_rt_add_raw(
        "rt_d_empty_map_raw",
        sexp(
          int64_t{168},
          int64_t{24},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{7},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        visited,
        acc,
        em
      );
    } else {
      return al_cons(acc, em);
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_byte_strs")) {
      return xa_comp_rt_add_raw(
        "rt_d_byte_strs",
        xa_air_rt_w1d_byte_strs_rev(int64_t{255}, nullptr),
        visited,
        al_head(s0),
        al_tail(s0)
      );
    } else {
      return s0;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_sha_h0")) {
      return xa_comp_rt_add_raw(
        "rt_d_sha_h0",
        xa_air_rt_w1d_u32s_to_le(
          sexp(
            int64_t{1779033703},
            int64_t{3144134277LL},
            int64_t{1013904242},
            int64_t{2773480762LL},
            int64_t{1359893119},
            int64_t{2600822924LL},
            int64_t{528734635},
            int64_t{1541459225}
          )
        ),
        visited,
        al_head(s1),
        al_tail(s1)
      );
    } else {
      return s1;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_sha_k")) {
      return xa_comp_rt_add_raw(
        "rt_d_sha_k",
        xa_air_rt_w1d_u32s_to_le(xa_rt_act_sha_k_list()),
        visited,
        al_head(s2),
        al_tail(s2)
      );
    } else {
      return s2;
    }
  }();
  const auto s4 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_sha_k64")) {
      return xa_comp_rt_add_raw(
        "rt_d_sha_k64",
        xa_air_rt_w1d_u32s_to_u64_le(xa_rt_act_sha_k_list()),
        visited,
        al_head(s3),
        al_tail(s3)
      );
    } else {
      return s3;
    }
  }();
  const auto s5 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_lut_ws")) {
      return xa_comp_rt_add_raw(
        "rt_d_lut_ws",
        xa_air_rt_w1d_lut256_rev(
          int64_t{255},
          sexp(int64_t{9}, int64_t{10}, int64_t{13}, int64_t{32}),
          nullptr
        ),
        visited,
        al_head(s4),
        al_tail(s4)
      );
    } else {
      return s4;
    }
  }();
  const auto s6 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_lut_delim")) {
      return xa_comp_rt_add_raw(
        "rt_d_lut_delim",
        xa_air_rt_w1d_lut256_rev(
          int64_t{255},
          sexp(
            int64_t{9},
            int64_t{10},
            int64_t{13},
            int64_t{32},
            int64_t{34},
            int64_t{39},
            int64_t{40},
            int64_t{41},
            int64_t{44},
            int64_t{59},
            int64_t{96}
          ),
          nullptr
        ),
        visited,
        al_head(s5),
        al_tail(s5)
      );
    } else {
      return s5;
    }
  }();
  const auto s7 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_simd_ws")) {
      return xa_comp_rt_add_raw(
        "rt_d_simd_ws",
        xa_air_rt_w1d_splats32_rev(
          sexp(int64_t{32}, int64_t{13}, int64_t{10}, int64_t{9}),
          nullptr
        ),
        visited,
        al_head(s6),
        al_tail(s6)
      );
    } else {
      return s6;
    }
  }();
  const auto s8 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_simd_hmask")) {
      return xa_comp_rt_add_raw(
        "rt_d_simd_hmask",
        xa_air_rt_w1d_hmask_rev(int64_t{32}, nullptr),
        visited,
        al_head(s7),
        al_tail(s7)
      );
    } else {
      return s7;
    }
  }();
  const auto s9 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_simd_delim")) {
      return xa_comp_rt_add_raw(
        "rt_d_simd_delim",
        xa_air_rt_w1d_splats32_rev(
          sexp(
            int64_t{96},
            int64_t{59},
            int64_t{44},
            int64_t{41},
            int64_t{40},
            int64_t{39},
            int64_t{34},
            int64_t{32},
            int64_t{13},
            int64_t{10},
            int64_t{9}
          ),
          nullptr
        ),
        visited,
        al_head(s8),
        al_tail(s8)
      );
    } else {
      return s8;
    }
  }();
  const auto s10 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_simd_atom_k")) {
      return xa_comp_rt_add_raw(
        "rt_d_simd_atom_k",
        xa_air_rt_w1d_splats32_rev(sexp(int64_t{96}, int64_t{59}, int64_t{211}), nullptr),
        visited,
        al_head(s9),
        al_tail(s9)
      );
    } else {
      return s9;
    }
  }();
  const auto s11 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_bit32")) {
      return xa_comp_rt_add_raw(
        "rt_d_bit32",
        xa_air_rt_w1d_u32s_to_le(
          sexp(
            int64_t{1},
            int64_t{2},
            int64_t{4},
            int64_t{8},
            int64_t{16},
            int64_t{32},
            int64_t{64},
            int64_t{128},
            int64_t{256},
            int64_t{512},
            int64_t{1024},
            int64_t{2048},
            int64_t{4096},
            int64_t{8192},
            int64_t{16384},
            int64_t{32768},
            int64_t{65536},
            int64_t{131072},
            int64_t{262144},
            int64_t{524288},
            int64_t{1048576},
            int64_t{2097152},
            int64_t{4194304},
            int64_t{8388608},
            int64_t{16777216},
            int64_t{33554432},
            int64_t{67108864},
            int64_t{134217728},
            int64_t{268435456},
            int64_t{536870912},
            int64_t{1073741824},
            int64_t{2147483648LL}
          )
        ),
        visited,
        al_head(s10),
        al_tail(s10)
      );
    } else {
      return s10;
    }
  }();
  const auto s12 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_hmac_consts")) {
      return xa_comp_rt_add_raw(
        "rt_d_hmac_consts",
        sexp(
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{54},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{92},
          int64_t{128},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{3},
          int64_t{0}
        ),
        visited,
        al_head(s11),
        al_tail(s11)
      );
    } else {
      return s11;
    }
  }();
  const auto s13 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_crc32c_s8")) {
      return xa_comp_rt_add_raw(
        "rt_d_crc32c_s8",
        xa_air_rt_w1d_crc32c_s8_bytes(),
        visited,
        al_head(s12),
        al_tail(s12)
      );
    } else {
      return s12;
    }
  }();
  if (al_has(visited, "rt_d_mask8_idx")) {
    return xa_comp_rt_add_raw(
      "rt_d_mask8_idx",
      xa_air_rt_w1d_mask8_bytes(),
      visited,
      al_head(s13),
      al_tail(s13)
    );
  } else {
    return s13;
  }
}

/// Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order.
// local
[[nodiscard]] AlVal xa_comp_rt_live_w1d_subs(auto visited, auto acc, auto em) {
  const auto s0 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_simd_html")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_html_data(),
        nullptr,
        visited,
        nullptr,
        acc,
        em
      );
    } else {
      return al_cons(acc, em);
    }
  }();
  const auto s1 = xa_comp_rt_live_from_forms(
    sexp(
      sexp(
        al_sym("data"),
        "rt_d_aead_hw_flags",
        "raw",
        sexp(
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(al_sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"),
      sexp(al_sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"),
      sexp(
        al_sym("data"),
        "rt_d_aead_bad_blk",
        "string",
        "AES-128-ECB: block must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes256_ecb_bad_key",
        "string",
        "AES-256-ECB: key must be 32 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes256_ecb_bad_blk",
        "string",
        "AES-256-ECB: block must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_dec_bad_key",
        "string",
        "AES-128-ECB-decrypt: key must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_dec_bad_blk",
        "string",
        "AES-128-ECB-decrypt: block must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes256_dec_bad_key",
        "string",
        "AES-256-ECB-decrypt: key must be 32 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes256_dec_bad_blk",
        "string",
        "AES-256-ECB-decrypt: block must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_cbc_bad_key",
        "string",
        "AES-128-CBC-MAC: key must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_cbc_bad_iv",
        "string",
        "AES-128-CBC-MAC: iv must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_cbc_bad_blks",
        "string",
        "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_ctr_bad_key",
        "string",
        "AES-128-CTR32BE: key must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes128_ctr_bad_iv",
        "string",
        "AES-128-CTR32BE: iv must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aead_too_long",
        "string",
        "AEAD: plaintext exceeds the per-nonce length limit\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes_rcon",
        "raw",
        sexp(
          int64_t{1},
          int64_t{2},
          int64_t{4},
          int64_t{8},
          int64_t{16},
          int64_t{32},
          int64_t{64},
          int64_t{128},
          int64_t{27},
          int64_t{54},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    nullptr,
    visited,
    nullptr,
    al_head(s0),
    al_tail(s0)
  );
  const auto s2 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_keccak_rc") ||
      al_has(visited, "rt_d_keccak_bad") ||
      al_has(visited, "rt_d_pqc_hw_flags")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_keccak_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s1),
        al_tail(s1)
      );
    } else {
      return s1;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_mldsa_zeta") ||
      al_has(visited, "rt_d_mlkem_zeta") ||
      al_has(visited, "rt_d_pq_ntt_aux") ||
      al_has(visited, "rt_d_pq_mul_zeta") ||
      al_has(visited, "rt_d_pq_ntt_bad") ||
      al_has(visited, "rt_d_pq_mul_bad")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_pq_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s2),
        al_tail(s2)
      );
    } else {
      return s2;
    }
  }();
  const auto s4 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_sha512_k") ||
      al_has(visited, "rt_d_sha512_iv") ||
      al_has(visited, "rt_d_sha384_iv") ||
      al_has(visited, "rt_d_sha512_hw_flags")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_sha512_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s3),
        al_tail(s3)
      );
    } else {
      return s3;
    }
  }();
  const auto s5 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_ecc_hw_flags") || al_has(visited, "rt_d_ecc_bad")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_ecc_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s4),
        al_tail(s4)
      );
    } else {
      return s4;
    }
  }();
  const auto s6 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_blake2b_iv") || al_has(visited, "rt_d_blake2b_bad")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_blake2b_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s5),
        al_tail(s5)
      );
    } else {
      return s5;
    }
  }();
  const auto s7 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_sha1_iv")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_sha1_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s6),
        al_tail(s6)
      );
    } else {
      return s6;
    }
  }();
  const auto s8 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_hmac_sha256_bad_st")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_hmac_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s7),
        al_tail(s7)
      );
    } else {
      return s7;
    }
  }();
  const auto s9 = [&]() -> AlVal {
    if (al_has(visited, "rt_d_modexp_hw_flags") || al_has(visited, "rt_d_modexp_bad")) {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1d_modexp_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s8),
        al_tail(s8)
      );
    } else {
      return s8;
    }
  }();
  if (al_has(visited, "rt_d_sslot_hdr") || al_has(visited, "rt_d_sslot_bad")) {
    return xa_comp_rt_live_from_forms(
      xa_air_rt_w1d_siv_data(),
      nullptr,
      visited,
      nullptr,
      al_head(s9),
      al_tail(s9)
    );
  } else {
    return s9;
  }
}

/// Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order.
// local
[[nodiscard]] AlVal xa_comp_rt_live_w1d(auto visited, auto acc, auto em) {
  const auto s0 = xa_comp_rt_live_w1d_raws(visited, acc, em);
  const auto s1 = xa_comp_rt_live_from_forms(
    sexp(
      sexp(al_sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"),
      sexp(al_sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"),
      sexp(al_sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"),
      sexp(
        al_sym("data"),
        "rt_d_msg_i32_rng",
        "string",
        "i32 element out of range (expected -2147483648..2147483647)\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_msg_u8_rng",
        "string",
        "u8 element out of range (expected 0..255)\n"
      ),
      sexp(al_sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"),
      sexp(al_sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"),
      sexp(al_sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"),
      sexp(
        al_sym("data"),
        "rt_d_msg_map_odd",
        "string",
        "map expects even number of key/value arguments\n"
      ),
      sexp(al_sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"),
      sexp(al_sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"),
      sexp(al_sym("data"), "rt_d_fmt_fut", "string", "#<future>"),
      sexp(al_sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"),
      sexp(al_sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"),
      sexp(al_sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"),
      sexp(al_sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"),
      sexp(al_sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"),
      sexp(al_sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "),
      sexp(al_sym("data"), "rt_d_fmt_gt", "string", ">"),
      sexp(al_sym("data"), "rt_d_fmt_squote", "string", "'"),
      sexp(al_sym("data"), "rt_d_fmt_dotch", "string", "."),
      sexp(al_sym("data"), "rt_d_fmt_bar", "string", "|"),
      sexp(al_sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"),
      sexp(al_sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"),
      sexp(al_sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"),
      sexp(al_sym("data"), "rt_d_w1d_io", "string", "File I/O error\n")
    ),
    nullptr,
    visited,
    nullptr,
    al_head(s0),
    al_tail(s0)
  );
  return xa_comp_rt_live_w1d_subs(visited, al_head(s1), al_tail(s1));
}

/// Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector.
// local
[[nodiscard]] AlVal xa_comp_rt_rtds_complete_p(auto rtds, auto em, auto has_ffi_p) {
  if (al_is_null(rtds)) {
    return true;
  } else {
    const auto lbl = al_head(rtds);
    if (al_has(em, lbl) ||
      al_equal(lbl, "rt_d_sym_t") ||
      al_string_eq_at(lbl, int64_t{0}, "rt_d_lib_") ||
      ((!al_truthy(has_ffi_p)) && al_truthy(xa_air_rt_pal_ffi_str_p(lbl)))) {
      return xa_comp_rt_rtds_complete_p(al_tail(rtds), em, has_ffi_p);
    } else {
      return nullptr;
    }
  }
}

/// Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
/// table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
[[nodiscard]] AlVal xa_comp_rt_live_data_select(auto visited) {
  const auto sc = xa_comp_rt_scan_visited(al_map_keys(visited), int64_t{0}, nullptr);
  const auto gm = al_head(sc);
  const auto rtds = al_tail(sc);
  const auto s0 = xa_comp_rt_live_from_forms(
    xa_air_rt_core_data(),
    nullptr,
    visited,
    nullptr,
    nullptr,
    AlMap{}
  );
  const auto s1 = al_if(((gm & int64_t{1}) == int64_t{0}), [&]() { return s0; }, [&]() { return xa_comp_rt_live_w1n(visited, al_head(s0), al_tail(s0)); });
  const auto s2 = xa_comp_rt_live_w1d(visited, al_head(s1), al_tail(s1));
  const auto s3 = [&]() -> AlVal {
    if ((gm & int64_t{2}) == int64_t{0}) {
      return s2;
    } else {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1s_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s2),
        al_tail(s2)
      );
    }
  }();
  const auto s4 = [&]() -> AlVal {
    if ((gm & int64_t{4}) == int64_t{0}) {
      return s3;
    } else {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1f_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s3),
        al_tail(s3)
      );
    }
  }();
  const auto s5 = [&]() -> AlVal {
    if ((gm & int64_t{8}) == int64_t{0}) {
      return s4;
    } else {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w1u_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s4),
        al_tail(s4)
      );
    }
  }();
  const auto s6 = xa_comp_rt_live_from_forms(
    xa_air_rt_w2s_data(),
    nullptr,
    visited,
    nullptr,
    al_head(s5),
    al_tail(s5)
  );
  const auto s7 = [&]() -> AlVal {
    if ((gm & int64_t{16}) == int64_t{0}) {
      return s6;
    } else {
      return xa_comp_rt_live_from_forms(
        xa_air_rt_w2p_data(),
        nullptr,
        visited,
        nullptr,
        al_head(s6),
        al_tail(s6)
      );
    }
  }();
  const auto has_ffi_p = (!((gm & int64_t{32}) == int64_t{0}));
  const auto s8 = [&]() -> AlVal {
    if (al_truthy(has_ffi_p)) {
      const auto pal = xa_air_rt_pal_data();
      const auto pal_m = xa_air_m4b_static_pal_labels(pal);
      return xa_comp_rt_live_from_forms(pal, pal_m, visited, true, al_head(s7), al_tail(s7));
    } else {
      return s7;
    }
  }();
  if (al_truthy(xa_comp_rt_rtds_complete_p(rtds, al_tail(s8), has_ffi_p))) {
    return al_reverse(al_head(s8));
  } else {
    const auto pal = xa_air_rt_pal_data();
    return xa_air_rt_live_data_forms(
      xa_air_rt_full_data_forms_pal(pal),
      xa_air_m4b_static_pal_labels(pal),
      visited,
      nullptr
    );
  }
}

/// Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets.
[[nodiscard]] AlVal xa_comp_rt_build_tmpl_tasks(auto bmap, auto k, auto nworkers, auto id0, auto id_step, auto cmodw, auto tmpl, auto collect_bc_p, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto task = al_list(
      (id0 + ((k + int64_t{1}) * id_step)),
      al_reverse(xa_sb_get_val(k, bmap)),
      cmodw,
      tmpl,
      collect_bc_p
    );
    return xa_comp_rt_build_tmpl_tasks(
      bmap,
      al_fx_add(k, int64_t{1}),
      nworkers,
      id0,
      id_step,
      cmodw,
      tmpl,
      collect_bc_p,
      al_cons(task, acc)
    );
  }
}

/// Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
/// preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
/// `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
/// Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
[[nodiscard]] AlVal xa_air_par_lower_compile_rt(auto rforms, auto target_s, auto sigs, auto bclo_tbl, auto mod_data, auto fn_lbl_map, auto data_map, auto cmod, auto sst0, auto tmpl) {
  const auto n = xa_list_len(rforms);
  if ((n >= int64_t{1}) && al_is_null(xa_cmod_sandbox_p(cmod))) {
    const auto cmodp = xa_air_preintern_data_loop(mod_data, cmod);
    const auto nworkers = ((n >= int64_t{48}) ? int64_t{8} : int64_t{1});
    const auto id0 = xa_cmod_xcmid(cmodp);
    const auto starts = xa_comp_rt_tmpl_starts(rforms, tmpl, cmodp, nullptr);
    if (!al_is_null(starts)) {
      const auto tmpl1 = xa_comp_tmpl_materialize_pieces(tmpl, starts);
      const auto bmap = xa_air_rr_deal_loop(starts, int64_t{0}, nworkers, AlMap{});
      const auto pos0 = al_head(sst0);
      const auto pad0 = xa_align32_pad(pos0);
      const auto pos0a = al_fx_add(pos0, pad0);
      const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst0));
      const auto cmod_empty = xa_cmod_upd(
        cmodp,
        al_sym(":code"),
        nullptr,
        al_sym(":cold"),
        nullptr,
        al_sym(":lams"),
        nullptr,
        al_sym(":symord"),
        nullptr,
        al_sym(":strord"),
        nullptr,
        al_sym(":bigord"),
        nullptr,
        al_sym(":quos"),
        nullptr,
        al_sym(":data"),
        nullptr
      );
      const auto collect_bc_p = (!al_is_null(bclo_tbl));
      const auto sr = xa_comp_rt_stream_buckets(
        bmap,
        int64_t{0},
        nworkers,
        id0,
        cmodp,
        cmod_empty,
        tmpl1,
        int64_t{4194304},
        pos0a,
        al_nth(int64_t{1}, sst0),
        acc0a,
        xa_cmod_xcmcold(cmodp),
        xa_cmod_xcmsyms(cmodp),
        xa_cmod_xcmsymord(cmodp),
        xa_cmod_xcmstrs(cmodp),
        xa_cmod_xcmstrord(cmodp),
        xa_cmod_xcmbigs(cmodp),
        xa_cmod_xcmbigord(cmodp),
        xa_cmod_xcmquos(cmodp),
        xa_cmod_xcmdata(cmodp),
        collect_bc_p,
        nullptr
      );
      return al_list(
        al_nth(int64_t{0}, sr),
        al_nth(int64_t{1}, sr),
        al_if(al_truthy(collect_bc_p), [&]() { return xa_air_rr_unchunk_loop(al_nth(int64_t{2}, sr), int64_t{0}, n, nworkers, nullptr); }, [&]() { return nullptr; })
      );
    } else {
      const auto cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
      const auto tmpl_full = al_if(al_is_null(tmpl), [&]() { return nullptr; }, [&]() { return xa_comp_tmpl_materialize_all(tmpl); });
      const auto full_forms = xa_air_rt_full_merged_forms();
      const auto sigs1 = al_if(al_is_null(sigs), [&]() { return xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs()); }, [&]() { return sigs; });
      const auto flm1 = al_if(al_is_null(sigs), [&]() { return xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, AlMap{})); }, [&]() { return fn_lbl_map; });
      const auto dm1 = al_if(al_is_null(data_map), [&]() { return xa_be_x64_build_data_map_loop(mod_data, AlMap{}); }, [&]() { return data_map; });
      const auto tasks = xa_air_split_chunks_rr(
        xa_air_rt_named_forms(rforms),
        nworkers,
        id0,
        int64_t{10000000},
        cmodw,
        flm1,
        dm1,
        sigs1,
        al_list(target_s, bclo_tbl, tmpl_full, xa_air_rt_fpre_table())
      );
      const auto res_vec = al_if((nworkers == int64_t{1}), [&]() { return std::vector<AlVal>{xa_air_par_rt_lower_compile_chunk(al_at_c<0>(tasks))}; }, [&]() { return al_pmap(xa_air_par_rt_lower_compile_chunk, tasks); });
      const auto pos0 = al_head(sst0);
      const auto pad0 = xa_align32_pad(pos0);
      const auto pos0a = al_fx_add(pos0, pad0);
      const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst0));
      const auto mpr = xa_par_merge_chunks_opts(
        res_vec,
        int64_t{0},
        cmodp,
        int64_t{4194304},
        pos0a,
        al_nth(int64_t{1}, sst0),
        acc0a,
        xa_cmod_xcmcold(cmodp),
        xa_cmod_xcmsyms(cmodp),
        xa_cmod_xcmsymord(cmodp),
        xa_cmod_xcmstrs(cmodp),
        xa_cmod_xcmstrord(cmodp),
        xa_cmod_xcmbigs(cmodp),
        xa_cmod_xcmbigord(cmodp),
        xa_cmod_xcmquos(cmodp),
        xa_cmod_xcmdata(cmodp),
        true
      );
      return al_list(
        al_head(mpr),
        al_tail(mpr),
        [&]() -> AlVal {
          if (al_is_null(bclo_tbl)) {
            return nullptr;
          } else {
            return xa_air_rr_unchunk_loop(
              xa_air_rr_chunk_vecs_loop(res_vec, int64_t{0}, nullptr),
              int64_t{0},
              n,
              nworkers,
              nullptr
            );
          }
        }()
      );
    }
  } else {
    const auto full_forms = al_if(al_is_null(sigs), [&]() { return xa_air_rt_full_merged_forms(); }, [&]() { return nullptr; });
    const auto sigs1 = al_if(al_is_null(sigs), [&]() { return xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs()); }, [&]() { return sigs; });
    const auto flm1 = al_if(al_is_null(sigs), [&]() { return xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, AlMap{})); }, [&]() { return fn_lbl_map; });
    const auto dm1 = al_if(al_is_null(data_map), [&]() { return xa_be_x64_build_data_map_loop(mod_data, AlMap{}); }, [&]() { return data_map; });
    const auto res = xa_air_par_rt_lower_compile_loop(
      xa_air_rt_named_forms(rforms),
      target_s,
      sigs1,
      bclo_tbl,
      flm1,
      dm1,
      cmod,
      sst0,
      nullptr,
      xa_air_ra_target_x64(),
      nullptr,
      nullptr
    );
    return al_list(al_head(res), al_nth(int64_t{1}, res), al_nth(int64_t{3}, res));
  }
}

/// Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions.
[[nodiscard]] AlVal xa_air_par_vhl_list(auto fns, auto data_kinds, auto vctx, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto afn1 = xa_air_opt_h_fn_dk(al_head(fns), data_kinds);
    [[maybe_unused]] const auto _vr1 = [&]() -> AlVal {
      if (al_is_null(vctx)) {
        return nullptr;
      } else {
        const auto vr = xa_air_v_verify_fn_opts(
          afn1,
          al_nth(int64_t{0}, vctx),
          al_nth(int64_t{1}, vctx),
          al_nth(int64_t{2}, vctx),
          nullptr
        );
        if (al_is_null(al_head(vr))) {
          throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr), "")));
        } else {
          return nullptr;
        }
      }
    }();
    const auto afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds);
    const auto afn3 = xa_air_opt_l_fn(afn2);
    return xa_air_par_vhl_list(al_tail(fns), data_kinds, vctx, al_cons(afn3, acc));
  }
}

/// Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution.
[[nodiscard]] AlVal xa_air_split_chunks_loop(auto items, auto k, auto nworkers, auto q, auto r, auto id0, auto id_step, auto a1, auto a2, auto a3, auto a4, auto a5, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ck = (q + ((k < r) ? int64_t{1} : int64_t{0}));
    const auto pr = xa_take_drop(items, ck, nullptr);
    const auto task = al_list((id0 + ((k + int64_t{1}) * id_step)), al_head(pr), a1, a2, a3, a4, a5);
    return xa_air_split_chunks_loop(
      al_tail(pr),
      (k + int64_t{1}),
      nworkers,
      q,
      r,
      id0,
      id_step,
      a1,
      a2,
      a3,
      a4,
      a5,
      al_cons(task, acc)
    );
  }
}

/// Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data.
[[nodiscard]] AlVal xa_air_par_lower_chunk(auto task) {
  const auto base_did = al_nth(int64_t{0}, task);
  const auto chunk_defs = al_nth(int64_t{1}, task);
  const auto fn_sigs = al_nth(int64_t{2}, task);
  const auto top_fn = al_nth(int64_t{3}, task);
  const auto pure_clo_p = al_nth(int64_t{4}, task);
  const auto st0 = xa_air_l_mk_st(fn_sigs, AlMap{}, nullptr, base_did);
  const auto st0a = xa_air_l_st_set_opts(st0, pure_clo_p, nullptr, nullptr, top_fn);
  return xa_air_l_lower_defs_loop(chunk_defs, st0a, nullptr);
}

/// Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error.
[[nodiscard]] AlVal xa_air_merge_lower_chunks(auto res_vec, auto idx, auto facc_rev, auto dacc_rev) {
  if (idx >= al_len(res_vec)) {
    return al_cons(al_reverse(facc_rev), al_reverse(dacc_rev));
  } else {
    const auto cr = al_at(res_vec, idx);
    if (al_truthy(xa_air_err_p(cr))) {
      throw std::runtime_error(al_str(al_tail(cr)));
    } else {
      const auto payload = al_tail(cr);
      return xa_air_merge_lower_chunks(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        xa_rev_prepend(al_head(payload), facc_rev),
        xa_rev_prepend(al_tail(payload), dacc_rev)
      );
    }
  }
}

/// Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`.
[[nodiscard]] AlVal xa_air_top_fn_p(auto fname, auto top_fn, auto funs) {
  return al_or(
    al_equal(fname, top_fn),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_sb_get(fname, funs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto pfx = al_cat("__air_lam_", al_cat(top_fn, "_"));
            const auto pl = al_len(pfx);
            return ((al_len(fname) >= pl) && al_equal(al_sub(fname, int64_t{0}, pl), pfx));
          }();
        }
      );
    }
  );
}

/// Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`.
[[nodiscard]] AlVal xa_air_split_top_fn(auto funcs, auto top_fn, auto funs, auto non_acc, auto top_acc) {
  if (al_is_null(funcs)) {
    return al_cons(al_reverse(non_acc), al_reverse(top_acc));
  } else {
    const auto afn = al_head(funcs);
    if (al_truthy(xa_air_top_fn_p(xa_air_fn_name(afn), top_fn, funs)) ||
      al_equal(xa_air_fn_bt_owner(afn, funs), top_fn)) {
      return xa_air_split_top_fn(al_tail(funcs), top_fn, funs, non_acc, al_cons(afn, top_acc));
    } else {
      return xa_air_split_top_fn(al_tail(funcs), top_fn, funs, al_cons(afn, non_acc), top_acc);
    }
  }
}

/// Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation.
[[nodiscard]] AlVal xa_air_split_top_defs(auto defs, auto top_fn, auto non_acc, auto top_acc) {
  if (al_is_null(defs)) {
    return al_cons(al_reverse(non_acc), al_reverse(top_acc));
  } else {
    const auto d = al_head(defs);
    if (al_equal(al_nth(int64_t{0}, d), top_fn)) {
      return xa_air_split_top_defs(al_tail(defs), top_fn, non_acc, al_cons(d, top_acc));
    } else {
      return xa_air_split_top_defs(al_tail(defs), top_fn, al_cons(d, non_acc), top_acc);
    }
  }
}

/// Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`.
[[nodiscard]] AlVal xa_air_compile_top_irs(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto acc) {
  if (al_is_null(funcs)) {
    return al_cons(cmod, al_reverse(acc));
  } else {
    const auto res = xa_be_x64_compile_fn_opts(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      (!al_is_null(xa_cmod_sandbox_p(cmod)))
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      return xa_air_compile_top_irs(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        xa_cmod_upd(new_cmod, al_sym(":code"), nullptr),
        fast_ra_p,
        al_cons(xa_peephole_for_mod(ir_list, new_cmod), acc)
      );
    }
  }
}

/// Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`.
[[nodiscard]] AlVal xa_air_stream_irs(auto irs, auto sst) {
  if (al_is_null(irs)) {
    return sst;
  } else {
    return xa_air_stream_irs(
      al_tail(irs),
      xa_stream_add_fn_ir(al_head(irs), int64_t{4194304}, sst)
    );
  }
}

/// Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`.
[[nodiscard]] AlVal xa_air_merge_chunk_cmod(auto cres, auto mod) {
  const auto csyms = al_nth(int64_t{6}, cres);
  const auto cstrs = al_nth(int64_t{7}, cres);
  const auto cbigs = al_nth(int64_t{8}, cres);
  return xa_cmod_upd(
    mod,
    al_sym(":code"),
    nullptr,
    al_sym(":cold"),
    xa_append_fast(al_nth(int64_t{5}, cres), xa_cmod_xcmcold(mod)),
    al_sym(":id"),
    (xa_cmod_xcmid(mod) + int64_t{10000000}),
    al_sym(":syms"),
    xa_par_merge_intern_map(csyms, xa_cmod_xcmsyms(mod)),
    al_sym(":symord"),
    xa_append_fast(csyms, xa_cmod_xcmsymord(mod)),
    al_sym(":strs"),
    xa_par_merge_intern_map(cstrs, xa_cmod_xcmstrs(mod)),
    al_sym(":strord"),
    xa_append_fast(cstrs, xa_cmod_xcmstrord(mod)),
    al_sym(":bigs"),
    xa_par_merge_intern_map(cbigs, xa_cmod_xcmbigs(mod)),
    al_sym(":bigord"),
    xa_append_fast(cbigs, xa_cmod_xcmbigord(mod)),
    al_sym(":quos"),
    xa_append_fast(al_nth(int64_t{9}, cres), xa_cmod_xcmquos(mod)),
    al_sym(":data"),
    xa_append_fast(al_nth(int64_t{10}, cres), xa_cmod_xcmdata(mod)),
    al_sym(":dbg"),
    xa_dws_merge_dbg(
      xa_cmod_xcmdbg(mod),
      al_if((xa_list_len(cres) > int64_t{11}), [&]() { return al_nth(int64_t{11}, cres); }, [&]() { return nullptr; })
    )
  );
}

/// Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`.
[[nodiscard]] AlVal xa_air_append_chunk_code(auto cres, auto vbase, auto sst) {
  const auto pos0 = al_head(sst);
  const auto pad0 = xa_align32_pad(pos0);
  const auto pos0a = al_fx_add(pos0, pad0);
  const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst));
  const auto cpos = al_nth(int64_t{0}, cres);
  const auto plen = al_nth(int64_t{1}, cres);
  const auto pvec = al_nth(int64_t{2}, cres);
  const auto rels = al_nth(int64_t{3}, cres);
  const auto sdefs = al_nth(int64_t{4}, cres);
  const auto cvbase = al_fx_add(vbase, pos0a);
  const auto gtbl1 = xa_par_shift_defs(sdefs, cvbase, al_nth(int64_t{1}, sst));
  const auto acc1 = al_if((plen == int64_t{0}), [&]() { return acc0a; }, [&]() { return al_cons(std::vector<AlVal>{pvec, plen, rels, cvbase}, acc0a); });
  return al_list(al_fx_add(pos0a, cpos), gtbl1, acc1);
}

/// Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_full_prof(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn) {
  return xa_be_a64_build_elf_from_air_opts(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn
  );
}

/// Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_full(auto forms, auto caps_str, auto shk, auto pure, auto o2) {
  return xa_be_a64_build_elf_from_air(forms, caps_str, shk, pure, o2);
}

/// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_o0(auto forms) {
  return xa_be_a64_build_elf_from_cmod(
    xa_air_prep_cmod_opts(
      forms,
      "all",
      true,
      nullptr,
      true,
      nullptr,
      nullptr,
      nullptr,
      true
    ),
    al_sym("o0")
  );
}

/// Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_packed(auto forms) {
  return xa_be_a64_compile_elf_packed(forms);
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_eval(auto forms) {
  return xa_be_a64_compile_elf_eval(forms);
}

/// Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf_o2(auto forms) {
  return xa_compile_air_a64_to_elf_full(forms, "all", true, true, true);
}

/// Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_elf(auto forms) {
  const auto packed = xa_compile_air_a64_to_elf_packed(forms);
  return xa_chunks_to_hex_safe(al_tail(packed));
}

/// Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages.
[[nodiscard]] AlVal xa_air_m4b_data_tstr(auto lbl, auto sval, auto acc) {
  const auto slen = al_len(sval);
  const auto rawlen = (int64_t{17} + slen);
  const auto pad8 = xa_align8_pad(rawlen);
  const auto aligned = (rawlen + pad8);
  const auto hdr = ((aligned * int64_t{256}) + int64_t{16});
  const auto zpad = (int64_t{1} + pad8);
  return xa_asm(
    acc,
    align8(),
    label(lbl),
    quad_data(hdr),
    quad_data(slen),
    ascii(sval),
    zero_bytes(zpad)
  );
}

/// Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`.
[[nodiscard]] AlVal xa_air_m4b_data_bclos(auto refs, auto tbl, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto clbl = al_head(refs);
    const auto hit = xa_sb_get(clbl, tbl);
    if (al_is_null(hit)) {
      return xa_air_m4b_data_bclos(al_tail(refs), tbl, acc);
    } else {
      const auto spec = al_tail(hit);
      const auto flbl = al_nth(int64_t{0}, spec);
      const auto arity = al_nth(int64_t{1}, spec);
      return xa_air_m4b_data_bclos(al_tail(refs), tbl, xa_rt_data_bclo(clbl, flbl, arity, acc));
    }
  }
}

/// Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB).
// local
[[nodiscard]] AlVal xa_air_m4b_data_eb_reg(auto acc) {
  return xa_asm(
    acc,
    align8(),
    label("rt_ext_bytes_default_reg"),
    ascii("TYBTXE2R"),
    quad_data(int64_t{549755813889LL}),
    quad_data(int64_t{0}),
    quad_data(int64_t{1}),
    quad_data(int64_t{1}),
    quad_data(int64_t{536870912}),
    quad_data(int64_t{0}),
    zero_bytes(int64_t{24}),
    quad_data(int64_t{1}),
    zero_bytes(int64_t{40})
  );
}

/// Emit a labeled zero-initialized byte block of size `n` in M4b `.data`.
[[nodiscard]] AlVal xa_air_m4b_data_z(auto lbl, auto n, auto acc) {
  return xa_asm(acc, label(lbl), zero_bytes(n));
}

/// True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
[[nodiscard]] AlVal xa_air_m4b_rt_shani_needed_p(auto rt_names) {
  return ((!(al_is_null(xa_sb_has_p("rt_w1d_sha256_block", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_w1d_sha_update", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_sha256_raw", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_hmac_sha256_raw", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_w1d_hmac_sha256_init_raw", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_w1d_hmac_sha256_mac_raw", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_w1d_sha256_midstate_raw", rt_names)))) ||
    (!(al_is_null(xa_sb_has_p("rt_w1d_sha256_from_mid_raw", rt_names)))));
}

/// Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b.
[[nodiscard]] AlVal xa_air_m4b_rt_data_scalars(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_rt_data_q("rt_cli_argc", int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_rt_data_q("rt_cli_argv", int64_t{0}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_rt_data_q("rt_cli_envp", int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_rt_data_q("rt_main_stk_limit", int64_t{0}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_rt_data_q("rt_const_frozen", int64_t{0}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_rt_data_q("rt_perm_lock", int64_t{0}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_rt_data_q("rt_perm_ptr", int64_t{0}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_rt_data_q("rt_perm_end", int64_t{0}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_rt_data_q("rt_sym_lock", int64_t{0}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_rt_data_q("rt_hash_seed", int64_t{0}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_rt_data_q("rt_semi_size", int64_t{33554432}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_rt_data_q("rt_multicore_active", int64_t{0}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_rt_data_q("rt_weak_swept", int64_t{0}, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_rt_data_q("rt_node_id", int64_t{0}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_rt_data_q("rt_next_local_id", int64_t{2}, _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_rt_data_q("rt_ffi_handle_next_gen", int64_t{0}, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_rt_data_q("rt_actor_lock", int64_t{0}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_rt_data_q("rt_mon_fl_lock", int64_t{0}, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_rt_data_q("rt_mon_freelist", int64_t{0}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_rt_data_q("rt_msg_slab_lock", int64_t{0}, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_rt_data_q("rt_msg_slab_head", int64_t{0}, _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_rt_data_q("rt_msg_slab_cnt", int64_t{0}, _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_rt_data_q("rt_xf_blk_lock", int64_t{0}, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_air_m4b_data_z("rt_xf_blk_head", int64_t{40}, _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xa_air_m4b_data_z("rt_xf_blk_cnt", int64_t{40}, _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_rt_data_q("rt_dead_thr_lock", int64_t{0}, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_rt_data_q("rt_dead_thr_head", int64_t{0}, _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_rt_data_q("rt_pool_lock", int64_t{0}, _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_rt_data_q("rt_pool_inited", int64_t{0}, _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xa_rt_data_q("rt_pool_nworkers", int64_t{0}, _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_rt_data_q("rt_pool_wake_seq", int64_t{0}, _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_rt_data_q("rt_pool_l0_lock", int64_t{0}, _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_rt_data_q("rt_pool_l0_job", int64_t{0}, _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = xa_rt_data_q("rt_pool_l0_gen", int64_t{0}, _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xa_rt_data_q("rt_pool_l0_done", int64_t{0}, _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = xa_rt_data_q("rt_pool_l0_scratch", int64_t{0}, _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = xa_rt_data_q("rt_pool_l1_lock", int64_t{0}, _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = xa_rt_data_q("rt_pool_l1_job", int64_t{0}, _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_rt_data_q("rt_pool_l1_done", int64_t{0}, _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_rt_data_q("rt_pool_l1_helpers", int64_t{0}, _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_rt_data_q("rt_pool_fut_lock", int64_t{0}, _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_rt_data_q("rt_pool_fut_ring", int64_t{0}, _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_rt_data_q("rt_pool_fut_head", int64_t{0}, _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_rt_data_q("rt_pool_fut_tail", int64_t{0}, _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_rt_data_q("rt_peer_lock", int64_t{0}, _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_rt_data_q("rt_listen_fd", int64_t{-1}, _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_air_m4b_data_eb_reg(_x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_rt_data_q("rt_ext_bytes_reg_ptr", int64_t{0}, _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_rt_data_q("rt_ext_bytes_state", int64_t{0}, _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_rt_data_q("rt_mut_bytes_gen", int64_t{0}, _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = xa_rt_data_q("rt_listen_port", int64_t{0}, _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_rt_data_q("rt_tcp_conn_cnt", int64_t{0}, _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_rt_data_q("rt_remote_pend", int64_t{0}, _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = xa_rt_data_q("rt_cpend_next", int64_t{0}, _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = xa_rt_data_q("rt_hs_next", int64_t{0}, _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = xa_rt_data_q("rt_ux_fd_lock", int64_t{0}, _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_rt_data_q("rt_ux_fd_generation", int64_t{0}, _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = xa_rt_data_q("rt_shm_generation", int64_t{0}, _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = xa_rt_data_q("rt_proc_lock", int64_t{0}, _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = xa_rt_data_q("rt_proc_generation", int64_t{0}, _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_rt_data_q("rt_rl_stdin_poison", int64_t{0}, _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = xa_rt_data_q("rt_media_hw_flags", int64_t{0}, _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = xa_rt_data_q("rt_opt_sbworker", int64_t{0}, _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = xa_rt_data_q("m4b_opt_call_cstr", int64_t{0}, _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = xa_rt_data_q("m4b_opt_out_cstr", int64_t{0}, _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = xa_rt_data_q("m4b_opt_outelf_cstr", int64_t{0}, _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = xa_rt_data_q("m4b_opt_outelfhex_cstr", int64_t{0}, _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = xa_rt_data_q("m4b_opt_jit_cstr", int64_t{0}, _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = xa_rt_data_q("m4b_opt_bench", int64_t{0}, _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = xa_rt_data_q("m4b_opt_gcstats", int64_t{0}, _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = xa_rt_data_q("m4b_opt_raw", int64_t{0}, _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = xa_rt_data_q("m4b_opt_fmtprog", int64_t{0}, _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = xa_rt_data_q("m4b_opt_profile", int64_t{0}, _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = xa_rt_data_q("m4b_opt_profjson", int64_t{0}, _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = xa_rt_data_q("m4b_opt_compd", int64_t{0}, _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = xa_rt_data_q("m4b_opt_rinit", int64_t{0}, _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = xa_rt_data_q("m4b_opt_rstep", int64_t{0}, _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = xa_rt_data_q("m4b_opt_rreply", int64_t{0}, _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = xa_rt_data_q("m4b_opt_tsep", int64_t{0}, _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = xa_rt_data_q("m4b_opt_sfile", int64_t{0}, _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = xa_air_m4b_rt_data_fpx_flags(_x_th_81);
  [[maybe_unused]] const auto _x_th_83 = xa_rt_data_q("rt_has_sha_ni", int64_t{0}, _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = xa_rt_data_q("rt_has_sse42", int64_t{0}, _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = xa_rt_data_q("rt_nur_rsv_base", int64_t{0}, _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = xa_rt_data_q("rt_nur_rsv_end", int64_t{0}, _x_th_85);
  return xa_rt_data_q("rt_arena_epoch_gen", int64_t{0}, _x_th_86);
}

/// Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align.
[[nodiscard]] AlVal xa_air_m4b_rt_data_cstrs(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_rt_data_packed_cstr("m4b_str_t_raw", "t", _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_rt_data_packed_cstr("m4b_str_ok_raw", "ok", _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_rt_data_packed_cstr("m4b_str_err_raw", "err", _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_rt_data_packed_cstr("m4b_cstr_xa_cli_main", "xa-cli-main", _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_rt_data_packed_cstr(
    "m4b_msg_init_oom",
    "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_rt_data_packed_cstr("m4b_fl_dashdash", "--", _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_rt_data_packed_cstr("m4b_fl_gcsize", "--gc-size", _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_rt_data_packed_cstr("m4b_fl_gcthresh", "--gc-thresh", _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_rt_data_packed_cstr("m4b_fl_gcs", "-s", _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_rt_data_packed_cstr("m4b_fl_sbworker", "--sandbox-worker", _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_rt_data_packed_cstr("m4b_fl_call", "--call", _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_rt_data_packed_cstr("m4b_fl_arg", "--arg", _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_rt_data_packed_cstr("m4b_fl_intarg", "--int-arg", _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_rt_data_packed_cstr("m4b_fl_args", "--args", _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_rt_data_packed_cstr("m4b_fl_filearg", "--file-arg", _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_rt_data_packed_cstr("m4b_fl_filearg2", "--file-arg2", _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_rt_data_packed_cstr("m4b_fl_alnfilearg", "--aln-file-arg", _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_rt_data_packed_cstr("m4b_fl_alnmanifest", "--aln-manifest", _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_rt_data_packed_cstr("m4b_fl_out", "--out", _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_rt_data_packed_cstr("m4b_fl_outelf", "--out-elf", _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_rt_data_packed_cstr("m4b_fl_outelfhex", "--out-elf-hex", _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_rt_data_packed_cstr("m4b_fl_jitaln", "--jit-aln", _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_rt_data_packed_cstr("m4b_fl_bench", "--bench", _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_rt_data_packed_cstr("m4b_fl_gcstats", "--gc-stats", _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xa_rt_data_packed_cstr("m4b_fl_raw", "--raw", _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_rt_data_packed_cstr("m4b_fl_fmtprog", "--format-program", _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_rt_data_packed_cstr("m4b_fl_profile", "--profile", _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_rt_data_packed_cstr("m4b_fl_profjson", "--profile-json", _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_rt_data_packed_cstr("m4b_fl_compd", "--compile-daemon", _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xa_rt_data_packed_cstr("m4b_fl_rinit", "--repl-init", _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_rt_data_packed_cstr("m4b_fl_rstep", "--repl-step", _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_rt_data_packed_cstr("m4b_fl_rreply", "--repl-reply", _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_rt_data_packed_cstr("m4b_fl_tsep", "--turn-sep", _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = xa_rt_data_packed_cstr("m4b_fl_sfile", "--script-file", _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xa_rt_data_packed_cstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = xa_rt_data_packed_cstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = xa_rt_data_packed_cstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = xa_rt_data_packed_cstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_rt_data_packed_cstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_rt_data_packed_cstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_air_m4b_data_tstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_air_m4b_data_tstr(
    "m4b_msg_sb_try",
    "xa-try is not available inside a sandbox",
    _x_th_42
  );
  [[maybe_unused]] const auto _x_th_44 = xa_air_m4b_data_tstr("m4b_msg_bad_ret", "return-val outside catch-return\n", _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_air_m4b_data_tstr("m4b_msg_bad_call", "Unknown exported function\n", _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_air_m4b_data_tstr("m4b_msg_bad_cli", "Invalid CLI option\n", _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_air_m4b_data_tstr("m4b_msg_nl", "\n", _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_air_m4b_data_tstr("m4b_msg_dot", ".", _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_air_m4b_data_tstr("m4b_msg_bench_pfx", "BENCH_MS=", _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_air_m4b_data_tstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_air_m4b_data_tstr("m4b_msg_gc_peak", " PEAK_LIVE=", _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = xa_air_m4b_data_tstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_air_m4b_data_tstr("m4b_msg_gc_minor", " MINOR=", _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_air_m4b_data_tstr("m4b_msg_gc_major", " MAJOR=", _x_th_53);
  return xa_air_m4b_data_tstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", _x_th_54);
}

/// Reserve adjacent, independently addressable, file-backed feature flag words.
// local
[[nodiscard]] AlVal xa_air_m4b_rt_data_fpx_flags(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_rt_data_q("rt_has_avx2_fma", int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_rt_data_q("rt_has_f16c", int64_t{0}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_rt_data_q("rt_has_sse41", int64_t{0}, _x_th_3);
  return xa_rt_data_q("rt_has_avx512vl_dq", int64_t{0}, _x_th_4);
}

/// Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
/// enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
[[nodiscard]] AlVal xa_rt_detect_avx512_onto(auto acc) {
  return xa_asm(
    acc,
    label("m4b_detect_avx512vl_dq"),
    mov_rrip(int64_t{0}, "rt_has_avx2_fma"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc_s("e", ".Lm4b_a512_dn"),
    push(int64_t{3}),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{230}),
    cmp_ri(int64_t{0}, int64_t{230}),
    jcc_s("ne", ".Lm4b_a512_pop"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    shr_ri(int64_t{3}, int64_t{16}),
    and_ri(int64_t{3}, int64_t{32771}),
    cmp_ri(int64_t{3}, int64_t{32771}),
    jcc_s("ne", ".Lm4b_a512_pop"),
    pop(int64_t{3}),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc_s("e", ".Lm4b_a512_ok"),
    label(".Lm4b_a512_lp"),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc_s("e", ".Lm4b_a512_ok"),
    add_ri(int64_t{8}, int64_t{8}),
    lea_rip(int64_t{6}, "m4b_env_no_avx512"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc_s("e", ".Lm4b_a512_lp"),
    ret(),
    label(".Lm4b_a512_pop"),
    pop(int64_t{3}),
    ret(),
    label(".Lm4b_a512_ok"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_avx512vl_dq", int64_t{0}),
    label(".Lm4b_a512_dn"),
    ret()
  );
}

/// Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
[[nodiscard]] AlVal xa_rt_detect_calls_onto(auto det_m, auto acc) {
  const auto m = [&]() -> AlVal {
    if (al_eq(det_m, true)) {
      return int64_t{3};
    } else if (al_is_int(det_m)) {
      return det_m;
    } else {
      return int64_t{0};
    }
  }();
  const auto a1 = al_if((!((m & int64_t{1}) == int64_t{0})), [&]() { return xa_asm(acc, call("m4b_detect_sse41")); }, [&]() { return acc; });
  if (!((m & int64_t{2}) == int64_t{0})) {
    return xa_asm(a1, call("m4b_detect_avx512vl_dq"));
  } else {
    return a1;
  }
}

/// Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
[[nodiscard]] AlVal xa_rt_detect_defs_onto(auto det_m, auto acc) {
  const auto m = [&]() -> AlVal {
    if (al_eq(det_m, true)) {
      return int64_t{3};
    } else if (al_is_int(det_m)) {
      return det_m;
    } else {
      return int64_t{0};
    }
  }();
  const auto a1 = al_if((!((m & int64_t{1}) == int64_t{0})), [&]() { return xa_rt_detect_sse41_onto(acc); }, [&]() { return acc; });
  if (!((m & int64_t{2}) == int64_t{0})) {
    return xa_rt_detect_avx512_onto(a1);
  } else {
    return a1;
  }
}

/// Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
/// `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
[[nodiscard]] AlVal xa_rt_detect_sse41_onto(auto acc) {
  return xa_asm(
    acc,
    label("m4b_detect_sse41"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    cpuid(),
    pop(int64_t{3}),
    test_ri(int64_t{1}, int64_t{524288}),
    jcc_s("e", ".Lm4b_s41_dn"),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc_s("e", ".Lm4b_s41_ok"),
    label(".Lm4b_s41_lp"),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc_s("e", ".Lm4b_s41_ok"),
    add_ri(int64_t{8}, int64_t{8}),
    lea_rip(int64_t{6}, "m4b_env_no_sse41"),
    call("m4b_cstr_eq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc_s("e", ".Lm4b_s41_lp"),
    ret(),
    label(".Lm4b_s41_ok"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_sse41", int64_t{0}),
    label(".Lm4b_s41_dn"),
    ret()
  );
}

/// Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
/// `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
/// (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
[[nodiscard]] AlVal xa_rt_x64_detect_sse41_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_x64_detect_sse41"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{0}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("b", ".Lrt_det_sse41_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{1}, int64_t{524288}),
    jcc("e", ".Lrt_det_sse41_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_sse41", int64_t{0}),
    label(".Lrt_det_sse41_done"),
    pop(int64_t{3}),
    ret(),
    label("rt_x64_detect_sha_ni"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{0}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", ".Lrt_det_shani_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    cpuid(),
    and_ri(int64_t{1}, int64_t{524800}),
    cmp_ri(int64_t{1}, int64_t{524800}),
    jcc("ne", ".Lrt_det_shani_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{536870912}),
    jcc("e", ".Lrt_det_shani_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_sha_ni", int64_t{0}),
    label(".Lrt_det_shani_done"),
    pop(int64_t{3}),
    ret()
  );
}

/// Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table.
[[nodiscard]] AlVal xa_air_m4b_rt_jsym_strs(auto syms, auto idx, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_air_m4b_rt_jsym_strs(
      al_tail(syms),
      (idx + int64_t{1}),
      xa_rt_data_cstr(al_cat("rt_js_", al_str(idx)), al_head(syms), acc)
    );
  }
}

/// Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`.
[[nodiscard]] AlVal xa_air_m4b_rt_jsym_ents(auto syms, auto idx, auto acc) {
  if (al_is_null(syms)) {
    return xa_asm(acc, quad_data(int64_t{0}), quad_data(int64_t{0}));
  } else {
    const auto lbl = al_cat("rt_js_", al_str(idx));
    return xa_asm(
      acc,
      quad_label(lbl),
      quad_label(al_head(syms)),
      xa_air_m4b_rt_jsym_ents(al_tail(syms), (idx + int64_t{1}))
    );
  }
}

/// Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
/// AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
[[nodiscard]] AlVal xa_air_m4b_rt_symtab_onto(auto jit_syms, auto acc) {
  if (al_is_null(jit_syms)) {
    return xa_asm(
      acc,
      align8(),
      label("rt_jit_symtab"),
      quad_data(int64_t{0}),
      quad_data(int64_t{0})
    );
  } else {
    const auto acc1 = xa_asm(
      acc,
      label("rt_js_arch"),
      ascii("__xa_arch_x64_air"),
      zero_bytes(int64_t{1}),
      align8()
    );
    [[maybe_unused]] const auto _x_th_1 = acc1;
    [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_rt_jsym_strs(jit_syms, int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_asm_lbl("rt_jit_symtab", _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_op1("quad-label", "rt_js_arch", _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_op1("quad-data", int64_t{1}, _x_th_4);
    return xa_air_m4b_rt_jsym_ents(jit_syms, int64_t{0}, _x_th_5);
  }
}

/// Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper).
[[nodiscard]] AlVal xa_asm_lbl(auto nm, auto acc) {
  return al_cons(al_list(int64_t{0}, nm), acc);
}

/// Record all string-named label definitions from an IR data list into an assembler label table.
[[nodiscard]] AlVal xa_air_m4b_collect_data_lbls(auto xs, auto tbl) {
  if (al_is_null(xs)) {
    return tbl;
  } else {
    const auto f = al_head(xs);
    if (al_is_pair(f) && al_equal(al_head(f), int64_t{0}) && al_is_str(al_nth(int64_t{1}, f))) {
      return xa_air_m4b_collect_data_lbls(al_tail(xs), xa_lbl_put(al_nth(int64_t{1}, f), true, tbl));
    } else {
      return xa_air_m4b_collect_data_lbls(al_tail(xs), tbl);
    }
  }
}

/// Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`.
// local
[[nodiscard]] AlVal xa_air_m4b_collect_rels_lbls(auto rels, auto m) {
  if (al_is_null(rels)) {
    return m;
  } else {
    const auto lbl = al_head(al_tail(al_head(rels)));
    return xa_air_m4b_collect_rels_lbls(
      al_tail(rels),
      al_if(al_is_str(lbl), [&]() { return xa_sb_put(lbl, true, m); }, [&]() { return m; })
    );
  }
}

/// Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`.
[[nodiscard]] AlVal xa_air_m4b_collect_codeacc_lbls(auto codeacc, auto m) {
  if (al_is_null(codeacc)) {
    return m;
  } else {
    const auto el = al_head(codeacc);
    if (al_is_pair(el)) {
      const auto lbl = al_head(el);
      return xa_air_m4b_collect_codeacc_lbls(
        al_tail(codeacc),
        al_if(al_is_str(lbl), [&]() { return xa_sb_put(lbl, true, m); }, [&]() { return m; })
      );
    } else if (al_is_vec(el)) {
      return xa_air_m4b_collect_codeacc_lbls(
        al_tail(codeacc),
        xa_air_m4b_collect_rels_lbls(al_at_c<2>(el), m)
      );
    } else {
      return xa_air_m4b_collect_codeacc_lbls(al_tail(codeacc), m);
    }
  }
}

/// Collect all label names referenced by user data quad-label entries in `udata` into map `m`.
[[nodiscard]] AlVal xa_air_m4b_collect_udata_lbls(auto udata, auto m) {
  if (al_is_null(udata)) {
    return m;
  } else {
    const auto it = al_head(udata);
    if (al_is_pair(it) &&
      (al_equal(al_head(it), int64_t{47}) || al_equal(al_head(it), "quad-label")) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      return xa_air_m4b_collect_udata_lbls(
        al_tail(udata),
        xa_sb_put(al_nth(int64_t{1}, it), true, m)
      );
    } else {
      return xa_air_m4b_collect_udata_lbls(al_tail(udata), m);
    }
  }
}

/// True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
/// `rt_clo_*`, or `rt_jit_symtab`).
// local
[[nodiscard]] AlVal xa_air_m4b_rt_data_keep_lbl_p(auto nm, auto live_lbls) {
  return al_or(
    xa_sb_has_p(nm, live_lbls),
    [&]() -> AlVal {
      return al_or(
        xa_rt_bss_buffer_p(nm),
        [&]() -> AlVal {
          return (al_equal(nm, "rt_jit_symtab") ||
            ((al_len(nm) >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "rt_clo_")));
        }
      );
    }
  );
}

/// Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`).
// local
[[nodiscard]] AlVal xa_air_m4b_merge_align(auto pend_align, auto it) {
  if ((!al_is_null(pend_align)) && al_equal(al_head(pend_align), int64_t{51})) {
    return pend_align;
  } else {
    return it;
  }
}

/// Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
/// the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
/// (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
[[nodiscard]] AlVal xa_air_m4b_shake_rt_data_loop(auto xs, auto live_lbls, auto pin, auto keep, auto pend_align, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto op = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{50}) || al_equal(op, int64_t{51})) {
      if (!al_is_null(pin)) {
        return xa_air_m4b_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          pin,
          keep,
          nullptr,
          al_cons(it, acc)
        );
      } else {
        return xa_air_m4b_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          nullptr,
          keep,
          xa_air_m4b_merge_align(pend_align, it),
          acc
        );
      }
    } else if (al_equal(op, int64_t{0})) {
      const auto nm = al_nth(int64_t{1}, it);
      const auto acc_a = al_if(al_is_null(pend_align), [&]() { return acc; }, [&]() { return al_cons(pend_align, acc); });
      if (al_eq(pin, al_sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xa_air_m4b_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            nullptr,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_air_m4b_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            al_sym("roots"),
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        }
      } else if (al_eq(pin, al_sym("semi"))) {
        if (al_equal(nm, "rt_peer_lock")) {
          return xa_air_m4b_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_air_m4b_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            al_sym("semi"),
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        }
      } else if (al_equal(nm, "rt_static_roots_start")) {
        return xa_air_m4b_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("roots"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xa_air_m4b_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("semi"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_truthy(xa_air_m4b_rt_data_keep_lbl_p(nm, live_lbls))) {
        return xa_air_m4b_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          nullptr,
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else {
        return xa_air_m4b_shake_rt_data_loop(al_tail(xs), live_lbls, nullptr, nullptr, nullptr, acc);
      }
    } else if (al_truthy(keep)) {
      return xa_air_m4b_shake_rt_data_loop(
        al_tail(xs),
        live_lbls,
        pin,
        true,
        pend_align,
        al_cons(it, acc)
      );
    } else {
      return xa_air_m4b_shake_rt_data_loop(al_tail(xs), live_lbls, pin, nullptr, pend_align, acc);
    }
  }
}

/// Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table).
[[nodiscard]] AlVal xa_air_m4b_rt_data_opts_tbl(auto bclo_refs, auto jit_syms, auto bclo_tbl) {
  [[maybe_unused]] const auto _x_th_1 = xa_asm(
    nullptr,
    align8(),
    label("rt_static_roots_start"),
    label("rt_val_t"),
    quad_data(int64_t{7}),
    label("rt_val_empty_str"),
    quad_data(int64_t{7}),
    label("rt_user_cli_list"),
    quad_data(int64_t{7}),
    label("rt_cli_call_args"),
    quad_data(int64_t{7}),
    label("rt_ffi_state_root"),
    quad_data(int64_t{7}),
    label("rt_static_roots_end"),
    label("rt_str_empty"),
    quad_data(int64_t{6160}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("m4b_bench_ts0"),
    zero_bytes(int64_t{16}),
    label("m4b_bench_ts1"),
    zero_bytes(int64_t{16}),
    label("rt_sym_buckets"),
    zero_bytes(int64_t{8}),
    label("rt_actor_buckets"),
    zero_bytes(int64_t{8192}),
    label("rt_pool_l0_inline_job"),
    zero_bytes(int64_t{2112}),
    label("rt_pool_l1_inline_job"),
    zero_bytes(int64_t{320}),
    label("rt_peer_buckets"),
    zero_bytes(int64_t{2048}),
    label("rt_conn_pend"),
    zero_bytes(int64_t{2048}),
    label("rt_hs_slots"),
    zero_bytes(int64_t{256}),
    label("rt_unix_fd_tab"),
    zero_bytes(int64_t{32768}),
    label("rt_shm_tab"),
    zero_bytes(int64_t{2048}),
    label("rt_proc_tab"),
    zero_bytes(int64_t{2048}),
    label("rt_mmap_tab"),
    zero_bytes(int64_t{8208}),
    label("rt_uring_tab"),
    zero_bytes(int64_t{8208}),
    label("rt_slab_pool"),
    zero_bytes(int64_t{536}),
    align16(),
    label("m4b_shani_shuf"),
    xa_rt_act_emit_u32s_onto(sexp(int64_t{66051}, int64_t{67438087}, int64_t{134810123}, int64_t{202182159})),
    align16(),
    label("m4b_shani_k32"),
    xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
    align8()
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_m4b_rt_data_scalars(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_m4b_rt_data_cstrs(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_m4b_data_bclos(
    bclo_refs,
    al_if(al_is_null(bclo_tbl), [&]() { return xa_air_rt_bclo_table(); }, [&]() { return bclo_tbl; }),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_air_m4b_rt_symtab_onto(jit_syms, _x_th_4);
  return al_reverse(_x_th_5);
}

/// Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab.
[[nodiscard]] AlVal xa_air_m4b_rt_data_opts(auto bclo_refs, auto jit_syms) {
  return xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, nullptr);
}

/// Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`.
[[nodiscard]] AlVal xa_air_m4b_rt_data_shaken_tbl(auto bclo_refs, auto jit_syms, auto live_lbls, auto bclo_tbl) {
  const auto base = xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, bclo_tbl);
  if ((!al_is_null(jit_syms)) || al_is_null(live_lbls)) {
    return base;
  } else {
    return xa_air_m4b_shake_rt_data_loop(base, live_lbls, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
/// hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
[[nodiscard]] AlVal xa_air_m4b_rt_data_shaken(auto bclo_refs, auto jit_syms, auto live_lbls) {
  return xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live_lbls, nullptr);
}

/// Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
/// handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
/// never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
[[nodiscard]] AlVal xa_air_m4b_rt_data_pal() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_asm(nullptr, align8());
    [[maybe_unused]] const auto _x_th_2 = xa_rt_data_q("rt_perm_chunk_head", int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rt_data_q("rt_lib_lifecycle_lock", int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_rt_data_q("rt_lib_init_state", int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rt_data_q("rt_lib_err_active", int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_rt_data_q("rt_lib_init_owner", int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_rt_data_q("rt_lib_tc_count", int64_t{0}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_rt_data_q("rt_lib_tc_key", int64_t{0}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_rt_data_q("rt_lib_thr_live", int64_t{0}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_rt_data_q("rt_lib_stopping", int64_t{0}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_rt_data_q("rt_pool_stop", int64_t{0}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_rt_data_q("rt_lib_orphan_msgs", int64_t{0}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_rt_data_q("rt_has_fsgsbase", int64_t{0}, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_air_m4b_data_z("rt_lib_pool_thr", int64_t{128}, _x_th_13);
    return xa_air_m4b_data_z("rt_lib_init_errbuf", int64_t{256}, _x_th_14);
  }());
}

/// PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
/// Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
[[nodiscard]] AlVal xa_air_m4b_rt_data_pal_for(auto td) {
  if ((!al_is_null(td)) && al_truthy(xa_air_rt_target_windows_p(td))) {
    return xa_append_fast(
      xa_air_m4b_rt_data_pal(),
      al_reverse(xa_air_m4b_data_z("rt_pal_futex_table", int64_t{8192}, xa_asm(nullptr, align8())))
    );
  } else {
    return xa_air_m4b_rt_data_pal();
  }
}

/// Advance offset over one normalized data directive, returning the new byte offset.
// local
[[nodiscard]] AlVal xa_m4b_data_dir_next(auto ins, auto pos) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return pos;
      }
      case int64_t{46}:
      case int64_t{47}:
      {
        return al_fx_add(pos, int64_t{8});
      }
      case int64_t{48}:
      {
        return al_fx_add(pos, al_len(al_head(al_tail(ins))));
      }
      case int64_t{49}:
      {
        return al_fx_add(pos, al_head(al_tail(ins)));
      }
      case int64_t{50}:
      {
        return al_fx_add(pos, xa_align8_pad(pos));
      }
      default: break;
    }
  }
  if (al_is_int(op)) {
    return al_fx_add(pos, xa_inst_size(ins, pos));
  } else {
    return pos;
  }
}

/// Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order.
// local
[[nodiscard]] AlVal xa_m4b_data_objs_walk(auto insts, auto pos, auto vaddr, auto cur_sym, auto cur_start, auto acc) {
  if (al_is_null(insts)) {
    if (al_is_null(cur_sym)) {
      return acc;
    } else {
      return al_cons(al_list(cur_sym, al_fx_add(vaddr, cur_start), al_fx_sub(pos, cur_start)), acc);
    }
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (al_eq(op, int64_t{0})) {
      const auto acc1 = al_if(al_is_null(cur_sym), [&]() { return acc; }, [&]() { return al_cons(al_list(cur_sym, al_fx_add(vaddr, cur_start), al_fx_sub(pos, cur_start)), acc); });
      return xa_m4b_data_objs_walk(al_tail(insts), pos, vaddr, al_nth(int64_t{1}, ins), pos, acc1);
    } else {
      return xa_m4b_data_objs_walk(
        al_tail(insts),
        xa_m4b_data_dir_next(ins, pos),
        vaddr,
        cur_sym,
        cur_start,
        acc
      );
    }
  }
}

/// Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list.
// local
[[nodiscard]] AlVal xa_m4b_rt_bss_objs(auto lbls, auto base, auto tot, auto acc) {
  if (al_is_null(lbls)) {
    return acc;
  } else {
    const auto e = al_head(lbls);
    const auto nxt = al_tail(lbls);
    const auto off = al_tail(e);
    const auto end = al_if(al_is_null(nxt), [&]() { return tot; }, [&]() { return al_tail(al_head(nxt)); });
    return xa_m4b_rt_bss_objs(
      nxt,
      base,
      tot,
      al_cons(al_list(al_head(e), al_fx_add(base, off), al_fx_sub(end, off)), acc)
    );
  }
}

/// Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
/// (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
[[nodiscard]] AlVal xa_m4b_data_objs_from_parts(auto rtdata, auto udata, auto bsssize, auto datavaddr) {
  const auto rt_split = xa_rt_bss_split(rtdata, int64_t{0}, int64_t{49});
  const auto u_split = xa_rt_bss_split(udata, int64_t{0}, int64_t{49});
  const auto prd = xa_pass1_data(al_head(rt_split), int64_t{0}, datavaddr, AlMap{});
  const auto rtdsz = al_head(al_tail(prd));
  const auto pud = xa_pass1_data(al_head(u_split), rtdsz, datavaddr, al_tail(al_tail(prd)));
  const auto datasz = al_head(al_tail(pud));
  const auto bssbase = al_fx_add(datasz, xa_align8_pad(datasz));
  const auto bssend = al_fx_add(bssbase, bsssize);
  const auto rt_bss_size = al_head(al_tail(rt_split));
  const auto rt_bss_base = al_if((rt_bss_size == int64_t{0}), [&]() { return bssend; }, [&]() { return al_fx_add(bssend, xa_align16_pad(bssend)); });
  const auto u_bss_size = al_head(al_tail(u_split));
  const auto u_bss_base = [&]() -> AlVal {
    const auto e = al_fx_add(rt_bss_base, rt_bss_size);
    if (u_bss_size == int64_t{0}) {
      return e;
    } else {
      return al_fx_add(e, xa_align16_pad(e));
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_m4b_data_objs_walk(al_head(prd), int64_t{0}, datavaddr, nullptr, int64_t{0}, nullptr);
  [[maybe_unused]] const auto _x_th_2 = xa_m4b_data_objs_walk(al_head(pud), rtdsz, datavaddr, nullptr, rtdsz, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list("xa_bss_base", al_fx_add(datavaddr, bssbase), bsssize), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_m4b_rt_bss_objs(
    al_tail(al_tail(rt_split)),
    al_fx_add(datavaddr, rt_bss_base),
    rt_bss_size,
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_m4b_rt_bss_objs(
    al_tail(al_tail(u_split)),
    al_fx_add(datavaddr, u_bss_base),
    u_bss_size,
    _x_th_4
  );
  return al_reverse(_x_th_5);
}

/// Read a little-endian 64-bit unsigned word from byte string `s` at `off`.
// local
[[nodiscard]] AlVal xa_m4b_u64_at(auto s, auto off, auto i, auto acc) {
  if (i == int64_t{8}) {
    return acc;
  } else {
    return xa_m4b_u64_at(
      s,
      off,
      al_fx_add(i, int64_t{1}),
      (acc + (al_at(s, al_fx_add(off, i)) * al_shl(int64_t{1}, al_fx_mul(int64_t{8}, i))))
    );
  }
}

/// Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil.
// local
[[nodiscard]] AlVal xa_m4b_find_item_va(auto items_v, auto lo, auto hi, auto va) {
  if (lo >= hi) {
    return nullptr;
  } else {
    const auto mid = al_shr(al_fx_add(lo, hi), int64_t{1});
    const auto it = al_vec_ref(items_v, mid);
    const auto st = al_nth(int64_t{2}, it);
    const auto en = al_nth(int64_t{3}, it);
    if (va < st) {
      return xa_m4b_find_item_va(items_v, lo, mid, va);
    } else if (va >= en) {
      return xa_m4b_find_item_va(items_v, al_fx_add(mid, int64_t{1}), hi, va);
    } else {
      return it;
    }
  }
}

/// Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`.
// local
[[nodiscard]] AlVal xa_m4b_scan_drefs_loop(auto elf, auto data_off, auto data_vaddr, auto j, auto end, auto items_v, auto nitems, auto vbase, auto code_end, auto acc) {
  if (j >= end) {
    return al_reverse(acc);
  } else {
    const auto w = xa_m4b_u64_at(elf, al_fx_add(data_off, j), int64_t{0}, int64_t{0});
    if ((w >= al_fx_add(vbase, int64_t{192})) && (w < al_fx_add(vbase, code_end))) {
      const auto it = xa_m4b_find_item_va(items_v, int64_t{0}, nitems, w);
      return xa_m4b_scan_drefs_loop(
        elf,
        data_off,
        data_vaddr,
        al_fx_add(j, int64_t{8}),
        end,
        items_v,
        nitems,
        vbase,
        code_end,
        al_if(al_is_null(it), [&]() { return acc; }, [&]() { return al_cons(al_list(al_fx_add(data_vaddr, j), al_nth(int64_t{0}, it), w), acc); })
      );
    } else {
      return xa_m4b_scan_drefs_loop(
        elf,
        data_off,
        data_vaddr,
        al_fx_add(j, int64_t{8}),
        end,
        items_v,
        nitems,
        vbase,
        code_end,
        acc
      );
    }
  }
}

/// Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs.
[[nodiscard]] AlVal xa_m4b_ir_top_labels(auto ir, auto kind, auto seen, auto acc) {
  if (al_is_null(ir)) {
    return al_cons(seen, acc);
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    if ((al_eq(op, int64_t{0}) || al_eq(op, al_sym("label"))) &&
      al_is_pair(al_tail(ins)) &&
      al_is_str(al_nth(int64_t{1}, ins)) &&
      (al_len(al_nth(int64_t{1}, ins)) > int64_t{0}) &&
      (!(al_at_c<0>(al_nth(int64_t{1}, ins)) == int64_t{46})) &&
      (!(al_has(seen, al_nth(int64_t{1}, ins))))) {
      return xa_m4b_ir_top_labels(
        al_tail(ir),
        kind,
        al_put(seen, al_nth(int64_t{1}, ins), true),
        al_cons(al_cons(al_nth(int64_t{1}, ins), kind), acc)
      );
    } else {
      return xa_m4b_ir_top_labels(al_tail(ir), kind, seen, acc);
    }
  }
}

/// Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`.
// local
[[nodiscard]] AlVal xa_m4b_ins_item(auto x, auto sorted, auto pre) {
  if (al_is_null(sorted)) {
    return xa_rev_prepend(pre, al_list(x));
  } else if (al_nth(int64_t{2}, x) <= al_nth(int64_t{2}, al_head(sorted))) {
    return xa_rev_prepend(pre, al_cons(x, sorted));
  } else {
    return xa_m4b_ins_item(x, al_tail(sorted), al_cons(al_head(sorted), pre));
  }
}

/// Sort a list of `(name kind start-va extra)` entries by ascending `start-va`.
// local
[[nodiscard]] AlVal xa_m4b_sort_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_m4b_sort_items(al_tail(xs), xa_m4b_ins_item(al_head(xs), acc, nullptr));
  }
}

/// 32-bit unsigned right-rotate of `x` by `n` bits.
// local
[[nodiscard]] AlVal xa_m4b_rotr32(auto x, auto n) {
  return ((al_shr(x, n) | al_shl(x, al_fx_sub(int64_t{32}, n))) & int64_t{4294967295LL});
}

/// Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`.
// local
[[nodiscard]] AlVal xa_m4b_sha_pad_byte(auto s, auto n, auto tot, auto i) {
  if (i < n) {
    return al_at(s, i);
  } else if (i == n) {
    return int64_t{128};
  } else if (i < al_fx_sub(tot, int64_t{8})) {
    return int64_t{0};
  } else {
    return (al_shr(al_fx_mul(n, int64_t{8}), al_fx_mul(al_fx_sub(al_fx_sub(tot, int64_t{1}), i), int64_t{8})) & int64_t{255});
  }
}

/// Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`.
// local
[[nodiscard]] AlVal xa_m4b_sha_blk_w(auto s, auto n, auto tot, auto blk, auto j) {
  const auto p = al_fx_add(blk, al_fx_mul(j, int64_t{4}));
  return (al_shl(xa_m4b_sha_pad_byte(s, n, tot, p), int64_t{24}) | (al_shl(xa_m4b_sha_pad_byte(s, n, tot, al_fx_add(p, int64_t{1})), int64_t{16}) | (al_shl(xa_m4b_sha_pad_byte(s, n, tot, al_fx_add(p, int64_t{2})), int64_t{8}) | xa_m4b_sha_pad_byte(s, n, tot, al_fx_add(p, int64_t{3})))));
}

/// Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`.
// local
[[nodiscard]] AlVal xa_m4b_sha_sched(auto s, auto n, auto tot, auto blk, auto w, auto i) {
  if (i >= int64_t{64}) {
    return w;
  } else if (i < int64_t{16}) {
    return xa_m4b_sha_sched(
      s,
      n,
      tot,
      blk,
      al_vec_set(w, i, xa_m4b_sha_blk_w(s, n, tot, blk, i)),
      al_fx_add(i, int64_t{1})
    );
  } else {
    const auto w15 = al_vec_ref(w, al_fx_sub(i, int64_t{15}));
    const auto w2 = al_vec_ref(w, al_fx_sub(i, int64_t{2}));
    const auto s0 = (xa_m4b_rotr32(w15, int64_t{7}) ^ (xa_m4b_rotr32(w15, int64_t{18}) ^ al_shr(w15, int64_t{3})));
    const auto s1 = (xa_m4b_rotr32(w2, int64_t{17}) ^ (xa_m4b_rotr32(w2, int64_t{19}) ^ al_shr(w2, int64_t{10})));
    const auto nv = (al_fx_add(al_fx_add(al_vec_ref(w, al_fx_sub(i, int64_t{16})), s0), al_fx_add(al_vec_ref(w, al_fx_sub(i, int64_t{7})), s1)) & int64_t{4294967295LL});
    return xa_m4b_sha_sched(s, n, tot, blk, al_vec_set(w, i, nv), al_fx_add(i, int64_t{1}));
  }
}

/// Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`.
// local
[[nodiscard]] AlVal xa_m4b_sha_rounds(auto i, auto w, auto kv, auto a, auto b, auto c, auto d, auto e, auto f, auto g, auto h) {
  if (i >= int64_t{64}) {
    return std::vector<AlVal>{a, b, c, d, e, f, g, h};
  } else {
    const auto s1 = (xa_m4b_rotr32(e, int64_t{6}) ^ (xa_m4b_rotr32(e, int64_t{11}) ^ xa_m4b_rotr32(e, int64_t{25})));
    const auto ch = ((e & f) ^ (((e ^ int64_t{4294967295LL}) & int64_t{4294967295LL}) & g));
    const auto t1 = (al_fx_add(al_fx_add(al_fx_add(h, s1), ch), al_fx_add(al_vec_ref(kv, i), al_vec_ref(w, i))) & int64_t{4294967295LL});
    const auto s0 = (xa_m4b_rotr32(a, int64_t{2}) ^ (xa_m4b_rotr32(a, int64_t{13}) ^ xa_m4b_rotr32(a, int64_t{22})));
    const auto maj = ((a & b) ^ ((a & c) ^ (b & c)));
    const auto t2 = (al_fx_add(s0, maj) & int64_t{4294967295LL});
    return xa_m4b_sha_rounds(
      al_fx_add(i, int64_t{1}),
      w,
      kv,
      (al_fx_add(t1, t2) & int64_t{4294967295LL}),
      a,
      b,
      c,
      (al_fx_add(d, t1) & int64_t{4294967295LL}),
      e,
      f,
      g
    );
  }
}

/// Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`.
// local
[[nodiscard]] AlVal xa_m4b_sha_blocks(auto s, auto n, auto tot, auto blk, auto kv, auto w, auto st) {
  if (blk >= tot) {
    return st;
  } else {
    const auto w1 = xa_m4b_sha_sched(s, n, tot, blk, w, int64_t{0});
    const auto r = xa_m4b_sha_rounds(
      int64_t{0},
      w1,
      kv,
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st)
    );
    const auto st1 = std::vector<AlVal>{
      (al_fx_add(al_at_c<0>(st), al_at_c<0>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<1>(st), al_at_c<1>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<2>(st), al_at_c<2>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<3>(st), al_at_c<3>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<4>(st), al_at_c<4>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<5>(st), al_at_c<5>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<6>(st), al_at_c<6>(r)) & int64_t{4294967295LL}),
      (al_fx_add(al_at_c<7>(st), al_at_c<7>(r)) & int64_t{4294967295LL}),
    };
    return xa_m4b_sha_blocks(s, n, tot, al_fx_add(blk, int64_t{64}), kv, w1, st1);
  }
}

/// Format one 32-bit unsigned integer `u` as 8 lowercase hex digits.
// local
[[nodiscard]] AlVal xa_m4b_u32_hex(auto u, auto sh, auto acc) {
  if (sh < int64_t{0}) {
    return xa_join_rev(acc);
  } else {
    const auto nib = (al_shr(u, sh) & int64_t{15});
    const auto dig = "0123456789abcdef";
    return xa_m4b_u32_hex(
      u,
      al_fx_sub(sh, int64_t{4}),
      al_cons(al_sub(dig, nib, al_fx_add(nib, int64_t{1})), acc)
    );
  }
}

/// Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest.
// local
[[nodiscard]] AlVal xa_m4b_sha_st_hex(auto st, auto i, auto acc) {
  if (i >= int64_t{8}) {
    return xa_join_rev(acc);
  } else {
    return xa_m4b_sha_st_hex(
      st,
      al_fx_add(i, int64_t{1}),
      al_cons(xa_m4b_u32_hex(al_vec_ref(st, i), int64_t{28}, nullptr), acc)
    );
  }
}

/// Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding.
[[nodiscard]] AlVal xa_m4b_sha256_hex(auto s) {
  const auto n = al_len(s);
  const auto rem = (al_fx_add(n, int64_t{9}) & int64_t{63});
  const auto tot = al_if((rem == int64_t{0}), [&]() { return al_fx_add(n, int64_t{9}); }, [&]() { return al_fx_add(al_fx_add(n, int64_t{9}), al_fx_sub(int64_t{64}, rem)); });
  const auto kv = xa_air_list_to_vec(xa_rt_act_sha_k_list());
  const auto st0 = std::vector<AlVal>{
    int64_t{1779033703},
    int64_t{3144134277LL},
    int64_t{1013904242},
    int64_t{2773480762LL},
    int64_t{1359893119},
    int64_t{2600822924LL},
    int64_t{528734635},
    int64_t{1541459225},
  };
  const auto st1 = xa_m4b_sha_blocks(
    s,
    n,
    tot,
    int64_t{0},
    kv,
    xa_air_list_to_vec(xa_rt_act_sha_k_list()),
    st0
  );
  return xa_m4b_sha_st_hex(st1, int64_t{0}, nullptr);
}

/// Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`.
// local
[[nodiscard]] AlVal xa_m4b_finalize_items(auto xs, auto elf, auto vbase, auto code_end_va, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto nxt = al_tail(xs);
    const auto st = al_nth(int64_t{2}, it);
    const auto en = al_if(al_is_null(nxt), [&]() { return code_end_va; }, [&]() { return al_nth(int64_t{2}, al_head(nxt)); });
    const auto bs = al_if((en > st), [&]() { return al_sub(elf, al_fx_sub(st, vbase), al_fx_sub(en, vbase)); }, [&]() { return ""; });
    const auto sh = xa_m4b_sha256_hex(bs);
    return xa_m4b_finalize_items(
      nxt,
      elf,
      vbase,
      code_end_va,
      al_cons(al_list(
        al_nth(int64_t{0}, it),
        al_nth(int64_t{1}, it),
        st,
        en,
        al_nth(int64_t{3}, it),
        sh
      ), acc)
    );
  }
}

/// Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name.
// local
[[nodiscard]] AlVal xa_m4b_add_rel_edge(auto lbl, auto next_va, auto elf, auto vbase, auto items_v, auto nitems, auto tbl, auto em) {
  const auto rel_va = al_fx_sub(next_va, int64_t{4});
  const auto src_it = xa_m4b_find_item_va(items_v, int64_t{0}, nitems, rel_va);
  const auto tgt_va = al_if(al_is_null(src_it), [&]() { return nullptr; }, [&]() { return xa_lbl_get_val(lbl, tbl); });
  const auto tgt_it = al_if(al_is_int(tgt_va), [&]() { return xa_m4b_find_item_va(items_v, int64_t{0}, nitems, tgt_va); }, [&]() { return nullptr; });
  if (al_is_null(src_it) || al_is_null(tgt_it)) {
    return em;
  } else {
    const auto fo = al_fx_sub(rel_va, vbase);
    const auto b1 = al_if((fo >= int64_t{1}), [&]() { return al_at(elf, al_fx_sub(fo, int64_t{1})); }, [&]() { return int64_t{0}; });
    const auto b2 = al_if((fo >= int64_t{2}), [&]() { return al_at(elf, al_fx_sub(fo, int64_t{2})); }, [&]() { return int64_t{0}; });
    const auto snm = al_nth(int64_t{0}, src_it);
    const auto tnm = al_nth(int64_t{0}, tgt_it);
    const auto same_p = al_equal(snm, tnm);
    const auto kd = [&]() -> AlVal {
      if (b1 == int64_t{232}) {
        return al_sym("call");
      } else if (b1 == int64_t{233}) {
        if (al_truthy(same_p)) {
          return nullptr;
        } else {
          return al_sym("tail");
        }
      } else if ((b2 == int64_t{15}) && (b1 >= int64_t{128}) && (b1 <= int64_t{143})) {
        if (al_truthy(same_p)) {
          return nullptr;
        } else {
          return al_sym("cjmp");
        }
      } else {
        return al_sym("addr");
      }
    }();
    if (al_is_null(kd)) {
      return em;
    } else {
      const auto cur = al_get(em, snm);
      const auto ek = al_cons(kd, tnm);
      if (al_truthy(al_member(ek, cur))) {
        return em;
      } else {
        return al_put(em, snm, al_cons(ek, cur));
      }
    }
  }
}

/// Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`.
// local
[[nodiscard]] AlVal xa_m4b_chunk_edges_loop(auto rels, auto cvbase, auto elf, auto vbase, auto items_v, auto nitems, auto tbl, auto em) {
  if (al_is_null(rels)) {
    return em;
  } else {
    const auto r = al_head(rels);
    const auto el = al_tail(r);
    const auto lbl = al_head(el);
    const auto nxt = al_fx_add(cvbase, al_tail(el));
    return xa_m4b_chunk_edges_loop(
      al_tail(rels),
      cvbase,
      elf,
      vbase,
      items_v,
      nitems,
      tbl,
      xa_m4b_add_rel_edge(lbl, nxt, elf, vbase, items_v, nitems, tbl, em)
    );
  }
}

/// Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`.
// local
[[nodiscard]] AlVal xa_m4b_collect_code_edges(auto codeacc, auto elf, auto vbase, auto items_v, auto nitems, auto tbl, auto em) {
  if (al_is_null(codeacc)) {
    return em;
  } else {
    const auto el = al_head(codeacc);
    if (al_is_pair(el)) {
      return xa_m4b_collect_code_edges(
        al_tail(codeacc),
        elf,
        vbase,
        items_v,
        nitems,
        tbl,
        xa_m4b_add_rel_edge(al_head(el), al_tail(el), elf, vbase, items_v, nitems, tbl, em)
      );
    } else if (al_is_vec(el)) {
      return xa_m4b_collect_code_edges(
        al_tail(codeacc),
        elf,
        vbase,
        items_v,
        nitems,
        tbl,
        xa_m4b_chunk_edges_loop(
          al_at_c<2>(el),
          al_at_c<3>(el),
          elf,
          vbase,
          items_v,
          nitems,
          tbl,
          em
        )
      );
    } else {
      return xa_m4b_collect_code_edges(al_tail(codeacc), elf, vbase, items_v, nitems, tbl, em);
    }
  }
}

/// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
[[nodiscard]] AlVal xa_m4b_ir_max_gc_slots(auto insts, auto mx) {
  if (al_is_null(insts)) {
    return mx;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      (al_head(ins) == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{-8}) &&
      al_is_int(al_nth(int64_t{3}, ins))) {
      return xa_m4b_ir_max_gc_slots(
        al_tail(insts),
        al_if((al_nth(int64_t{3}, ins) > mx), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return mx; })
      );
    } else {
      return xa_m4b_ir_max_gc_slots(al_tail(insts), mx);
    }
  }
}

/// Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`.
[[nodiscard]] AlVal xa_m4b_jtbls_to_map(auto jtbls, auto m) {
  if (al_is_null(jtbls)) {
    return m;
  } else {
    const auto jt = al_head(jtbls);
    return xa_m4b_jtbls_to_map(al_tail(jtbls), al_put(m, al_head(jt), jt));
  }
}

/// Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order).
// local
[[nodiscard]] AlVal xa_m4b_fn_jtbls(auto insts, auto jtbl_m, auto seen, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      (al_head(ins) == int64_t{15}) &&
      al_is_str(al_nth(int64_t{2}, ins)) &&
      al_has(jtbl_m, al_nth(int64_t{2}, ins)) &&
      (!(al_has(seen, al_nth(int64_t{2}, ins))))) {
      const auto lbl = al_nth(int64_t{2}, ins);
      return xa_m4b_fn_jtbls(
        al_tail(insts),
        jtbl_m,
        al_put(seen, lbl, true),
        al_cons(al_get(jtbl_m, lbl), acc)
      );
    } else {
      return xa_m4b_fn_jtbls(al_tail(insts), jtbl_m, seen, acc);
    }
  }
}

/// Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps.
// local
[[nodiscard]] AlVal xa_m4b_irs_by_lbl(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    const auto ninsts = xa_norm_insts(al_head(irs));
    const auto flbl = [&]() -> AlVal {
      if (al_is_pair(ninsts) &&
        al_is_pair(al_head(ninsts)) &&
        (al_head(al_head(ninsts)) == int64_t{0}) &&
        al_is_str(al_nth(int64_t{1}, al_head(ninsts)))) {
        return al_nth(int64_t{1}, al_head(ninsts));
      } else {
        return "";
      }
    }();
    return xa_m4b_irs_by_lbl(
      al_tail(irs),
      al_if(al_equal(flbl, ""), [&]() { return acc; }, [&]() { return al_put(acc, flbl, ninsts); })
    );
  }
}

/// Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence.
// local
[[nodiscard]] AlVal xa_m4b_fmt_lfuncs_mir(auto lfuncs, auto fn_lbl_map, auto ir_m, auto jtbl_m, auto mdata, auto acc) {
  if (al_is_null(lfuncs)) {
    return xa_join_rev(al_cons(")\n", acc));
  } else {
    const auto afn = al_head(lfuncs);
    const auto flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
    const auto ninsts = al_if(al_has(ir_m, flbl), [&]() { return al_get(ir_m, flbl); }, [&]() { return nullptr; });
    return xa_m4b_fmt_lfuncs_mir(
      al_tail(lfuncs),
      fn_lbl_map,
      ir_m,
      jtbl_m,
      mdata,
      [&]() -> AlVal {
        if (al_is_null(ninsts)) {
          return acc;
        } else {
          const auto ngc = xa_m4b_ir_max_gc_slots(ninsts, int64_t{0});
          const auto jts = xa_m4b_fn_jtbls(ninsts, jtbl_m, AlMap{}, nullptr);
          const auto ev_s = xa_be_x64_tier2_dump_ev_data(afn, ninsts, mdata);
          return al_cons(xa_cat5(
            "(",
            xa_ir_sexp_esc(flbl),
            xa_cat3(" ", al_str(ngc), " 0 nil\n"),
            xa_ir_sexp_list(ninsts),
            xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jts), ev_s, ")\n")
          ), acc);
        }
      }()
    );
  }
}

/// Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`.
[[nodiscard]] AlVal xa_m4b_fmt_user_mir_irs(auto irs, auto lfuncs, auto fn_lbl_map, auto jtbl_m, auto mdata, auto acc) {
  return xa_m4b_fmt_lfuncs_mir(
    lfuncs,
    fn_lbl_map,
    xa_m4b_irs_by_lbl(irs, AlMap{}),
    jtbl_m,
    mdata,
    acc
  );
}

/// Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`.
// local
[[nodiscard]] AlVal xa_m4b_add_ir_edge(auto snm, auto kd, auto lbl, auto items_v, auto nitems, auto tbl, auto em) {
  const auto va = al_if(al_is_str(lbl), [&]() { return xa_lbl_get_val(lbl, tbl); }, [&]() { return nullptr; });
  const auto tit = al_if(al_is_int(va), [&]() { return xa_m4b_find_item_va(items_v, int64_t{0}, nitems, va); }, [&]() { return nullptr; });
  if (al_is_null(tit)) {
    return em;
  } else {
    const auto tnm = al_nth(int64_t{0}, tit);
    const auto same_p = al_equal(snm, tnm);
    const auto k1 = [&]() -> AlVal {
      if (al_eq(kd, al_sym("call"))) {
        return al_sym("call");
      } else if (al_eq(kd, al_sym("tail"))) {
        if (al_truthy(same_p)) {
          return nullptr;
        } else {
          return al_sym("tail");
        }
      } else if (al_eq(kd, al_sym("cjmp"))) {
        if (al_truthy(same_p)) {
          return nullptr;
        } else {
          return al_sym("cjmp");
        }
      } else {
        return al_sym("addr");
      }
    }();
    if (al_is_null(k1)) {
      return em;
    } else {
      const auto cur = al_get(em, snm);
      const auto ek = al_cons(k1, tnm);
      if (al_truthy(al_member(ek, cur))) {
        return em;
      } else {
        return al_put(em, snm, al_cons(ek, cur));
      }
    }
  }
}

/// Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`.
// local
[[nodiscard]] AlVal xa_m4b_user_ir_edges(auto snm, auto insts, auto items_v, auto nitems, auto tbl, auto em) {
  if (al_is_null(insts)) {
    return em;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto em1 = [&]() -> AlVal {
      if (op == int64_t{9}) {
        return xa_m4b_add_ir_edge(
          snm,
          al_sym("call"),
          al_nth(int64_t{1}, ins),
          items_v,
          nitems,
          tbl,
          em
        );
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        return xa_m4b_add_ir_edge(
          snm,
          al_sym("tail"),
          al_nth(int64_t{1}, ins),
          items_v,
          nitems,
          tbl,
          em
        );
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        return xa_m4b_add_ir_edge(
          snm,
          al_sym("cjmp"),
          al_nth(int64_t{2}, ins),
          items_v,
          nitems,
          tbl,
          em
        );
      } else if (op == int64_t{15}) {
        return xa_m4b_add_ir_edge(
          snm,
          al_sym("addr"),
          al_nth(int64_t{2}, ins),
          items_v,
          nitems,
          tbl,
          em
        );
      } else {
        return em;
      }
    }();
    return xa_m4b_user_ir_edges(snm, al_tail(insts), items_v, nitems, tbl, em1);
  }
}

/// Walk all streamed user IR lists and record every user item's code edges in `em`.
// local
[[nodiscard]] AlVal xa_m4b_collect_user_edges(auto irs, auto items_v, auto nitems, auto tbl, auto em) {
  if (al_is_null(irs)) {
    return em;
  } else {
    const auto ninsts = xa_norm_insts(al_head(irs));
    const auto flbl = [&]() -> AlVal {
      if (al_is_pair(ninsts) &&
        al_is_pair(al_head(ninsts)) &&
        (al_head(al_head(ninsts)) == int64_t{0}) &&
        al_is_str(al_nth(int64_t{1}, al_head(ninsts)))) {
        return al_nth(int64_t{1}, al_head(ninsts));
      } else {
        return "";
      }
    }();
    return xa_m4b_collect_user_edges(
      al_tail(irs),
      items_v,
      nitems,
      tbl,
      al_if(al_equal(flbl, ""), [&]() { return em; }, [&]() { return xa_m4b_user_ir_edges(flbl, ninsts, items_v, nitems, tbl, em); })
    );
  }
}

/// Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`.
// local
[[nodiscard]] AlVal xa_m4b_rt_has_self_call_p(auto elf, auto fo, auto p, auto fe) {
  if (al_fx_add(p, int64_t{5}) > fe) {
    return nullptr;
  } else if ((al_at(elf, p) == int64_t{232}) &&
    al_truthy([&]() -> AlVal {
      const auto u = (al_at(elf, al_fx_add(p, int64_t{1})) | (al_shl(al_at(elf, al_fx_add(p, int64_t{2})), int64_t{8}) | (al_shl(al_at(elf, al_fx_add(p, int64_t{3})), int64_t{16}) | al_shl(al_at(elf, al_fx_add(p, int64_t{4})), int64_t{24}))));
      const auto rel = al_if((u >= int64_t{2147483648LL}), [&]() { return al_fx_sub(u, int64_t{4294967296LL}); }, [&]() { return u; });
      return (al_fx_add(al_fx_add(p, int64_t{5}), rel) == fo);
    }())) {
    return true;
  } else {
    return xa_m4b_rt_has_self_call_p(elf, fo, al_fx_add(p, int64_t{1}), fe);
  }
}

/// Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`.
// local
[[nodiscard]] AlVal xa_m4b_collect_rt_self_calls(auto items, auto elf, auto vbase, auto em) {
  if (al_is_null(items)) {
    return em;
  } else {
    const auto it = al_head(items);
    const auto nm = al_nth(int64_t{0}, it);
    const auto kd = al_nth(int64_t{1}, it);
    const auto fo = al_fx_sub(al_nth(int64_t{2}, it), vbase);
    const auto fe = al_fx_sub(al_nth(int64_t{3}, it), vbase);
    return xa_m4b_collect_rt_self_calls(
      al_tail(items),
      elf,
      vbase,
      [&]() -> AlVal {
        if (al_eq(kd, al_sym("rt")) && al_truthy(xa_m4b_rt_has_self_call_p(elf, fo, fo, fe))) {
          const auto cur = al_get(em, nm);
          const auto ek = al_cons(al_sym("call"), nm);
          if (al_truthy(al_member(ek, cur))) {
            return em;
          } else {
            return al_put(em, nm, al_cons(ek, cur));
          }
        } else {
          return em;
        }
      }()
    );
  }
}

/// Format `(edges (kind "callee") ...)` for one item.
// local
[[nodiscard]] AlVal xa_m4b_fmt_edges(auto es, auto acc) {
  if (al_is_null(es)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    const auto e = al_head(es);
    return xa_m4b_fmt_edges(
      al_tail(es),
      al_cons(xa_cat5(" (", al_str(al_head(e)), " \"", xa_json_esc_str(al_tail(e)), "\")"), acc)
    );
  }
}

/// Format a list of strings as quoted S-expression atoms separated by spaces.
// local
[[nodiscard]] AlVal xa_m4b_fmt_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_join_rev(acc);
  } else {
    return xa_m4b_fmt_strs(
      al_tail(xs),
      al_cons(xa_cat3(" \"", xa_json_esc_str(al_head(xs)), "\""), acc)
    );
  }
}

/// Format `(data-objs ("sym" base size) ...)` as S-expression text.
// local
[[nodiscard]] AlVal xa_m4b_fmt_data_objs(auto objs, auto acc) {
  if (al_is_null(objs)) {
    return xa_join_rev(al_cons(")\n", acc));
  } else {
    const auto o = al_head(objs);
    return xa_m4b_fmt_data_objs(
      al_tail(objs),
      al_cons(xa_cat5(
        " (\"",
        xa_json_esc_str(al_nth(int64_t{0}, o)),
        "\" ",
        al_str(al_nth(int64_t{1}, o)),
        xa_cat3(" ", al_str(al_nth(int64_t{2}, o)), ")")
      ), acc)
    );
  }
}

/// Format `(drefs (data-va "item" target-va) ...)` as S-expression text.
// local
[[nodiscard]] AlVal xa_m4b_fmt_drefs(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return xa_join_rev(al_cons(")\n", acc));
  } else {
    const auto d = al_head(ds);
    return xa_m4b_fmt_drefs(
      al_tail(ds),
      al_cons(xa_cat5(
        " (",
        al_str(al_nth(int64_t{0}, d)),
        " \"",
        xa_json_esc_str(al_nth(int64_t{1}, d)),
        xa_cat3("\" ", al_str(al_nth(int64_t{2}, d)), ")")
      ), acc)
    );
  }
}

/// Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3).
// local
[[nodiscard]] AlVal xa_m4b_fmt_items(auto items, auto edges_m, auto acc) {
  if (al_is_null(items)) {
    return xa_join_rev(al_cons("  )\n", acc));
  } else {
    const auto it = al_head(items);
    const auto nm = al_nth(int64_t{0}, it);
    const auto kd = al_nth(int64_t{1}, it);
    const auto st = al_nth(int64_t{2}, it);
    const auto en = al_nth(int64_t{3}, it);
    const auto ex = al_nth(int64_t{4}, it);
    const auto sh = al_nth(int64_t{5}, it);
    const auto es = xa_m4b_fmt_edges(al_reverse(al_get(edges_m, nm)), al_list(" (edges"));
    const auto line = [&]() -> AlVal {
      if (al_eq(kd, al_sym("stub"))) {
        return xa_cat5(
          "    (stub \"",
          xa_json_esc_str(nm),
          "\" tramp ",
          al_str(st),
          xa_cat5(" ", al_str(en), " \"", sh, "\")\n")
        );
      } else if (al_eq(kd, al_sym("rt"))) {
        return xa_cat5(
          "    (rt \"",
          xa_json_esc_str(nm),
          "\" tmpl ",
          al_str(st),
          xa_cat5(
            " ",
            al_str(en),
            (al_truthy(ex) ? " t \"" : " nil \""),
            sh,
            xa_cat3("\"", es, ")\n")
          )
        );
      } else {
        return xa_cat5(
          "    (user \"",
          xa_json_esc_str(nm),
          "\" \"",
          xa_json_esc_str(al_if(al_is_str(ex), [&]() { return ex; }, [&]() { return nm; })),
          xa_cat5("\" ", al_str(st), " ", al_str(en), xa_cat5(" \"", sh, "\"", es, ")\n"))
        );
      }
    }();
    return xa_m4b_fmt_items(al_tail(items), edges_m, al_cons(line, acc));
  }
}

/// Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
/// `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
[[nodiscard]] AlVal xa_m4b_build_rt_air_v1(auto ctx) {
  const auto vbase = int64_t{4194304};
  const auto elf = al_at_c<1>(ctx);
  const auto tbl = al_at_c<2>(ctx);
  const auto codeend = al_at_c<3>(ctx);
  const auto dataoff = al_at_c<4>(ctx);
  const auto datasz = al_at_c<5>(ctx);
  const auto dmemsz = al_at_c<6>(ctx);
  const auto bclo_refs = al_at_c<7>(ctx);
  const auto jit_syms = al_at_c<8>(ctx);
  const auto rtdata = al_at_c<9>(ctx);
  const auto udata = al_at_c<10>(ctx);
  const auto bsssize = al_at_c<11>(ctx);
  const auto raw_items = al_at_c<12>(ctx);
  const auto core_roots = al_at_c<13>(ctx);
  const auto err_roots = al_at_c<14>(ctx);
  const auto static_roots = al_at_c<15>(ctx);
  const auto codeacc = al_if((al_len(ctx) > int64_t{16}), [&]() { return al_at_c<16>(ctx); }, [&]() { return nullptr; });
  const auto user_irs = al_if((al_len(ctx) > int64_t{17}), [&]() { return al_at_c<17>(ctx); }, [&]() { return nullptr; });
  const auto init_args = al_if((al_len(ctx) > int64_t{18}), [&]() { return al_at_c<18>(ctx); }, [&]() { return nullptr; });
  const auto datavaddr = al_fx_add(vbase, dataoff);
  const auto entry = xa_lookup_label("_start", tbl);
  const auto sorted = xa_m4b_sort_items(raw_items, nullptr);
  const auto items = xa_m4b_finalize_items(sorted, elf, vbase, al_fx_add(vbase, codeend), nullptr);
  const auto items_v = xa_air_list_to_vec(items);
  const auto edges_m0 = xa_m4b_collect_code_edges(codeacc, elf, vbase, items_v, al_len(items_v), tbl, AlMap{});
  const auto edges_m1 = xa_m4b_collect_user_edges(user_irs, items_v, al_len(items_v), tbl, edges_m0);
  const auto edges_m = xa_m4b_collect_rt_self_calls(items, elf, vbase, edges_m1);
  const auto dobjs = xa_m4b_data_objs_from_parts(rtdata, udata, bsssize, datavaddr);
  const auto drefs = xa_m4b_scan_drefs_loop(
    elf,
    dataoff,
    datavaddr,
    int64_t{0},
    (datasz & int64_t{-8}),
    items_v,
    al_len(items_v),
    vbase,
    codeend,
    nullptr
  );
  return xa_cat5(
    xa_cat5(
      "\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
      al_str(codeend),
      ")\n  (data-off ",
      al_str(dataoff),
      xa_cat5(
        ")\n  (data-filesz ",
        al_str(datasz),
        ")\n  (data-memsz ",
        al_str(dmemsz),
        xa_cat3(")\n  (entry ", al_str(entry), ")\n")
      )
    ),
    xa_cat5(
      "  (data-args (",
      xa_m4b_fmt_strs(bclo_refs, nullptr),
      ") (",
      xa_m4b_fmt_strs(jit_syms, nullptr),
      xa_cat3("))\n  ", al_format_sexp(al_cons(al_sym("init-args"), init_args)), "\n")
    ),
    xa_cat3(
      "  (data-objs",
      xa_m4b_fmt_data_objs(dobjs, nullptr),
      xa_cat5(
        "  (roots (core",
        xa_m4b_fmt_strs(core_roots, nullptr),
        ") (err",
        xa_m4b_fmt_strs(err_roots, nullptr),
        xa_cat3(") (static", xa_m4b_fmt_strs(static_roots, nullptr), "))\n")
      )
    ),
    xa_cat3("  (drefs", xa_m4b_fmt_drefs(drefs, nullptr), "  (items\n"),
    xa_cat3(xa_m4b_fmt_items(items, edges_m, nullptr), ")\n", "")
  );
}

/// Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`.
[[nodiscard]] AlVal xa_m4b_apply_zero_stub_lbls(auto alts, auto tbl) {
  if (al_is_null(alts)) {
    return tbl;
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto va = al_if(al_is_int(xa_lbl_get_val(orig, tbl)), [&]() { return nullptr; }, [&]() { return xa_lbl_get_val(alt, tbl); });
    return xa_m4b_apply_zero_stub_lbls(
      al_tail(alts),
      al_if(al_is_int(va), [&]() { return xa_lbl_put(orig, va, tbl); }, [&]() { return tbl; })
    );
  }
}

/// Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names.
// local
[[nodiscard]] AlVal xa_m4b_lbl_pairs_to_tbl(auto ps, auto tbl) {
  if (al_is_null(ps)) {
    return xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), tbl);
  } else {
    const auto p = al_head(ps);
    const auto nm = al_nth(int64_t{0}, p);
    if (al_is_int(xa_lbl_get_val(nm, tbl))) {
      throw std::runtime_error(al_str(al_cat("duplicate label in grounding table: ", nm)));
    } else {
      return xa_m4b_lbl_pairs_to_tbl(al_tail(ps), xa_lbl_put(nm, al_nth(int64_t{1}, p), tbl));
    }
  }
}

/// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
/// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
[[nodiscard]] AlVal xa_m4b_user_ir_safe_p(auto insts) {
  if (al_is_null(insts)) {
    return true;
  } else if (!al_is_pair(insts)) {
    return nullptr;
  } else {
    const auto ins = al_head(insts);
    if (!(al_is_pair(ins) && al_is_int(al_head(ins)))) {
      return nullptr;
    } else {
      const auto op = al_head(ins);
      if ((op >= int64_t{46}) && (op <= int64_t{50})) {
        return nullptr;
      } else if (op == int64_t{51}) {
        if (al_is_null(al_tail(ins))) {
          return xa_m4b_user_ir_safe_p(al_tail(insts));
        } else {
          return nullptr;
        }
      } else if (op == int64_t{191}) {
        if (al_is_null(al_tail(ins)) ||
          (al_is_pair(al_tail(ins)) &&
            al_is_null(al_tail(al_tail(ins))) &&
            al_is_int(al_nth(int64_t{1}, ins)) &&
            (!(al_is_f64(al_nth(int64_t{1}, ins)))) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{31}))) {
          return xa_m4b_user_ir_safe_p(al_tail(insts));
        } else {
          return nullptr;
        }
      } else {
        return xa_m4b_user_ir_safe_p(al_tail(insts));
      }
    }
  }
}

/// Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`.
// local
[[nodiscard]] AlVal xa_m4b_merge_tbl_loop(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    return xa_m4b_merge_tbl_loop(al_tail(ks), src, xa_lbl_put(k, al_get(src, k), dst));
  }
}

/// Merge all label bindings in `src` onto `dst`.
// local
[[nodiscard]] AlVal xa_m4b_merge_tbl(auto src, auto dst) {
  return xa_m4b_merge_tbl_loop(al_map_keys(src), src, dst);
}

/// Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
/// rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
// local
[[nodiscard]] AlVal xa_m4b_reencode_user_loop(auto ufns, auto vbase, auto tbl, auto ref_m, auto acc) {
  if (al_is_null(ufns)) {
    return al_cons(al_reverse(acc), ref_m);
  } else {
    const auto u = al_head(ufns);
    const auto flbl = al_nth(int64_t{0}, u);
    const auto insts = al_nth(int64_t{1}, u);
    const auto st = xa_lbl_get_val(flbl, tbl);
    if (!al_is_int(st)) {
      throw std::runtime_error(al_str(al_cat("unknown user function label in re-encode: ", flbl)));
    } else if (!al_truthy(xa_m4b_user_ir_safe_p(insts))) {
      throw std::runtime_error(al_str(al_cat("forbidden raw-byte/align op in USER-MIR: ", flbl)));
    } else {
      const auto pos0 = al_fx_sub(st, vbase);
      const auto st1 = xa_stream_add_fn_ir(insts, vbase, al_list(pos0, AlMap{}, nullptr));
      const auto end_off = al_nth(int64_t{0}, st1);
      const auto tbl1 = xa_m4b_merge_tbl(al_nth(int64_t{1}, st1), tbl);
      const auto ref_m1 = xa_air_m4b_collect_codeacc_lbls(al_nth(int64_t{2}, st1), ref_m);
      const auto chunks = xa_stream_resolve_loop(al_nth(int64_t{2}, st1), tbl1, nullptr);
      const auto bs = xa_chunks_to_bytes(chunks);
      const auto sh = xa_m4b_sha256_hex(bs);
      return xa_m4b_reencode_user_loop(
        al_tail(ufns),
        vbase,
        tbl,
        ref_m1,
        al_cons(al_list(flbl, st, al_fx_sub(end_off, pos0), sh), acc)
      );
    }
  }
}

/// Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`.
// local
[[nodiscard]] AlVal xa_m4b_tmpl_scan_events(auto lut, auto s, auto i, auto end, auto dict, auto ev) {
  const auto c = al_if((i < end), [&]() { return al_at(s, i); }, [&]() { return int64_t{0}; });
  if (!((c == int64_t{36}) || (c == int64_t{39}) || (c == int64_t{38}))) {
    return al_cons(i, ev);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto colon = al_string_find(s, ":", i);
    const auto id_s = al_if(((colon > i) && (colon < j)), [&]() { return al_sub(s, al_fx_add(i, int64_t{1}), colon); }, [&]() { return ""; });
    const auto pfx = [&]() -> AlVal {
      if (c == int64_t{36}) {
        return "xstr_";
      } else if (c == int64_t{39}) {
        return "xq_";
      } else if (al_fx_sub(j, colon) == int64_t{3}) {
        return al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(colon, int64_t{1})));
      } else {
        return xa_air_m4b_tmpl_corrupt();
      }
    }();
    return xa_m4b_tmpl_scan_events(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      al_put(ev, al_cat(pfx, id_s), true)
    );
  }
}

/// Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data).
// local
[[nodiscard]] AlVal xa_m4b_tmpl_skip_kind(auto s, auto i, auto end, auto ch) {
  if ((i >= end) || (!(al_at(s, i) == ch))) {
    return i;
  } else {
    return xa_m4b_tmpl_skip_kind(
      s,
      al_fx_add(xa_air_m4b_tmpl_tok_end(s, i, end), int64_t{1}),
      end,
      ch
    );
  }
}

/// Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`).
// local
[[nodiscard]] AlVal xa_m4b_tmpl_scan_defs(auto lut, auto s, auto i, auto end, auto dict, auto st, auto ltbl) {
  if ((i >= end) || (!(al_at(s, i) == int64_t{33}))) {
    return al_cons(i, ltbl);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto lbl = al_at(dict, xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})));
    const auto off = xa_air_m4b_tmpl_num(s, al_fx_add(i, int64_t{3}), j);
    return xa_m4b_tmpl_scan_defs(
      lut,
      s,
      al_fx_add(j, int64_t{1}),
      end,
      dict,
      st,
      al_put(ltbl, lbl, al_fx_add(st, off))
    );
  }
}

/// Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
/// recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
// local
[[nodiscard]] AlVal xa_m4b_tmpl_reenc_code(auto lut, auto s, auto i, auto end, auto sub, auto st, auto pos, auto ltbl, auto ev, auto tbl, auto ref_m, auto acc, auto opens) {
  if (i >= end) {
    return al_list(pos, acc, opens, ref_m);
  } else {
    const auto j = xa_air_m4b_tmpl_tok_end(s, i, end);
    const auto c = al_at(s, i);
    if (c == int64_t{64}) {
      if (!(al_fx_sub(j, i) == int64_t{3})) {
        return xa_air_m4b_tmpl_corrupt();
      } else {
        const auto lbl = al_at(al_at_c<1>(sub), xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})));
        const auto next = al_fx_add(pos, int64_t{4});
        const auto lva = al_get(ltbl, lbl);
        if (al_is_int(lva)) {
          const auto rel = al_fx_sub(lva, al_fx_add(st, next));
          return xa_m4b_tmpl_reenc_code(
            lut,
            s,
            al_fx_add(j, int64_t{1}),
            end,
            sub,
            st,
            next,
            ltbl,
            ev,
            tbl,
            ref_m,
            al_cons((int64_t{288230376151711744LL} | (rel & int64_t{4294967295LL})), acc),
            opens
          );
        } else if (!(al_has(ev, lbl))) {
          const auto gva = xa_lbl_get_val(lbl, tbl);
          if (!al_is_int(gva)) {
            throw std::runtime_error(al_str(al_cat("unknown label in rt template re-encode: ", lbl)));
          } else {
            const auto rel = al_fx_sub(gva, al_fx_add(st, next));
            return xa_m4b_tmpl_reenc_code(
              lut,
              s,
              al_fx_add(j, int64_t{1}),
              end,
              sub,
              st,
              next,
              ltbl,
              ev,
              tbl,
              xa_sb_put(lbl, true, ref_m),
              al_cons((int64_t{288230376151711744LL} | (rel & int64_t{4294967295LL})), acc),
              opens
            );
          }
        } else {
          return xa_m4b_tmpl_reenc_code(
            lut,
            s,
            al_fx_add(j, int64_t{1}),
            end,
            sub,
            st,
            next,
            ltbl,
            ev,
            tbl,
            ref_m,
            al_cons(int64_t{288230376151711744LL}, acc),
            al_cons(pos, opens)
          );
        }
      }
    } else if (c == int64_t{35}) {
      if (!(al_fx_sub(j, i) == int64_t{3})) {
        return xa_air_m4b_tmpl_corrupt();
      } else {
        const auto piece = al_at(al_at_c<2>(sub), xa_air_m4b_tmpl_idx(lut, s, al_fx_add(i, int64_t{1})));
        return xa_m4b_tmpl_reenc_code(
          lut,
          s,
          al_fx_add(j, int64_t{1}),
          end,
          sub,
          st,
          al_fx_add(pos, al_head(piece)),
          ltbl,
          ev,
          tbl,
          ref_m,
          xa_rev_prepend(al_tail(piece), acc),
          opens
        );
      }
    } else {
      return xa_m4b_tmpl_reenc_code(
        lut,
        s,
        al_fx_add(j, int64_t{1}),
        end,
        sub,
        st,
        al_fx_add(pos, xa_air_m4b_tmpl_run_len(i, j)),
        ltbl,
        ev,
        tbl,
        ref_m,
        xa_air_m4b_tmpl_run(lut, s, i, j, acc),
        opens
      );
    }
  }
}

/// Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`.
// local
[[nodiscard]] AlVal xa_m4b_reencode_rt_one(auto index, auto o2_p, auto nm, auto st, auto tbl, auto ref_m) {
  const auto o1 = xa_sb_get_val(nm, al_at_c<3>(index));
  const auto o2 = al_if(al_truthy(o2_p), [&]() { return xa_sb_get_val(nm, al_at_c<5>(index)); }, [&]() { return nullptr; });
  const auto start = al_if(al_is_null(o2), [&]() { return o1; }, [&]() { return o2; });
  if (al_is_null(start)) {
    throw std::runtime_error(al_str(al_cat("rt item missing from trusted x86-64 template shards: ", nm)));
  } else {
    const auto sub = al_at(al_at_c<0>(index), (start & int64_t{15}));
    const auto s = al_at_c<0>(sub);
    const auto dict = al_at_c<1>(sub);
    const auto lut = al_at_c<4>(index);
    const auto off = al_shr(start, int64_t{4});
    const auto end = al_string_find(s, "\n", off);
    const auto hend = xa_air_m4b_tmpl_tok_end(s, al_fx_add(off, int64_t{3}), end);
    const auto i1 = xa_air_m4b_tmpl_skip_deps(s, al_fx_add(hend, int64_t{1}), end);
    const auto evr = xa_m4b_tmpl_scan_events(lut, s, i1, end, dict, AlMap{});
    const auto i3 = xa_m4b_tmpl_skip_kind(s, al_head(evr), end, int64_t{37});
    const auto dfr = xa_m4b_tmpl_scan_defs(lut, s, i3, end, dict, st, AlMap{});
    const auto i5 = xa_m4b_tmpl_skip_kind(s, al_head(dfr), end, int64_t{46});
    const auto cr = xa_m4b_tmpl_reenc_code(
      lut,
      s,
      i5,
      end,
      sub,
      st,
      int64_t{0},
      al_tail(dfr),
      al_tail(evr),
      tbl,
      ref_m,
      nullptr,
      nullptr
    );
    const auto bs = xa_chunks_to_bytes(al_reverse(al_nth(int64_t{1}, cr)));
    return al_cons(al_list(
      nm,
      al_nth(int64_t{0}, cr),
      xa_m4b_sha256_hex(bs),
      al_reverse(al_nth(int64_t{2}, cr))
    ), al_nth(int64_t{3}, cr));
  }
}

/// Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`.
// local
[[nodiscard]] AlVal xa_m4b_reencode_rt_loop(auto rt_items, auto index, auto o2_p, auto tbl, auto ref_m, auto acc) {
  if (al_is_null(rt_items)) {
    return al_cons(al_reverse(acc), ref_m);
  } else {
    const auto it = al_head(rt_items);
    const auto pr = xa_m4b_reencode_rt_one(
      index,
      o2_p,
      al_nth(int64_t{0}, it),
      al_nth(int64_t{1}, it),
      tbl,
      ref_m
    );
    return xa_m4b_reencode_rt_loop(
      al_tail(rt_items),
      index,
      o2_p,
      tbl,
      al_tail(pr),
      al_cons(al_head(pr), acc)
    );
  }
}

/// Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`).
// local
[[nodiscard]] AlVal xa_m4b_rt_kept_map(auto rt_items, auto m) {
  if (al_is_null(rt_items)) {
    return m;
  } else {
    return xa_m4b_rt_kept_map(
      al_tail(rt_items),
      al_put(m, al_nth(int64_t{0}, al_head(rt_items)), true)
    );
  }
}

/// Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`.
// local
[[nodiscard]] AlVal xa_m4b_collect_stub_vas(auto ir, auto tbl1, auto seen, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    if (al_is_pair(ins) && (al_head(ins) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, ins))) {
      const auto nm = al_nth(int64_t{1}, ins);
      if (al_has(seen, nm) || al_string_eq_at(nm, int64_t{0}, ".")) {
        return xa_m4b_collect_stub_vas(al_tail(ir), tbl1, seen, acc);
      } else {
        const auto va = xa_lbl_get_val(nm, tbl1);
        return xa_m4b_collect_stub_vas(
          al_tail(ir),
          tbl1,
          al_put(seen, nm, true),
          al_if(al_is_int(va), [&]() { return al_cons(al_list(nm, va), acc); }, [&]() { return acc; })
        );
      }
    } else {
      return xa_m4b_collect_stub_vas(al_tail(ir), tbl1, seen, acc);
    }
  }
}

/// Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`.
// local
[[nodiscard]] AlVal xa_m4b_pin_tramp_mask(auto cli_main_p, auto tbl) {
  const auto m0 = (al_truthy(cli_main_p) ? int64_t{1} : int64_t{0});
  const auto m1 = al_if(al_is_int(xa_lbl_get_val("rt_gc_entry", tbl)), [&]() { return (m0 | int64_t{2}); }, [&]() { return m0; });
  const auto has_try = al_is_int(xa_lbl_get_val("rt_b_xa_try", tbl));
  const auto m2 = [&]() -> AlVal {
    if (al_truthy(has_try)) {
      return (m1 | int64_t{4});
    } else if (al_is_int(xa_lbl_get_val("rt_catch_barrier", tbl))) {
      return (m1 | int64_t{1024});
    } else {
      return m1;
    }
  }();
  const auto m3 = al_if(al_is_int(xa_lbl_get_val("rt_clone_thread", tbl)), [&]() { return (m2 | int64_t{8}); }, [&]() { return m2; });
  const auto m4 = al_if(al_is_int(xa_lbl_get_val("rt_sb_catch", tbl)), [&]() { return (m3 | int64_t{16}); }, [&]() { return m3; });
  const auto m5 = al_if(al_is_int(xa_lbl_get_val("rt_tail_guard", tbl)), [&]() { return (m4 | int64_t{32}); }, [&]() { return m4; });
  const auto m6 = al_if(al_is_int(xa_lbl_get_val("rt_call_clo_vec", tbl)), [&]() { return (m5 | int64_t{64}); }, [&]() { return m5; });
  const auto m7 = al_if(al_is_int(xa_lbl_get_val("m4b_parse_cli_dashdash", tbl)), [&]() { return (m6 | int64_t{128}); }, [&]() { return m6; });
  const auto m8 = al_if(al_is_int(xa_lbl_get_val("rt_sb_longjmp", tbl)), [&]() { return (m7 | int64_t{256}); }, [&]() { return m7; });
  const auto m9 = al_if(al_is_int(xa_lbl_get_val("rt_crc32c_hw", tbl)), [&]() { return (m8 | int64_t{512}); }, [&]() { return m8; });
  const auto m10 = al_if(al_is_int(xa_lbl_get_val("rt_x64_wr_slow", tbl)), [&]() { return (m9 | int64_t{2048}); }, [&]() { return m9; });
  const auto m11 = al_if(al_is_int(xa_lbl_get_val("m4b_detect_sse41", tbl)), [&]() { return (m10 | int64_t{4096}); }, [&]() { return m10; });
  if (al_is_int(xa_lbl_get_val("m4b_detect_avx512vl_dq", tbl))) {
    return (m11 | int64_t{8192});
  } else {
    return m11;
  }
}

/// Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
/// and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
// local
[[nodiscard]] AlVal xa_m4b_pin_stubs(auto cli_main_p, auto rt_items, auto tbl, auto vbase, auto ref_m) {
  const auto rt_kept = xa_m4b_rt_kept_map(rt_items, AlMap{});
  const auto tramp_ir = xa_air_m4b_trampoline_ir_mask(xa_m4b_pin_tramp_mask(cli_main_p, tbl));
  const auto stub_ir = xa_air_m4b_nonjit_stubs_ir(rt_kept);
  const auto code0 = xa_elf_code_off();
  const auto sst0 = al_list(code0, AlMap{}, nullptr);
  const auto sst1a = xa_stream_add_ir(tramp_ir, vbase, sst0);
  const auto sst1 = al_if(al_is_null(stub_ir), [&]() { return sst1a; }, [&]() { return xa_stream_add_ir(stub_ir, vbase, sst1a); });
  const auto tbl1 = xa_m4b_merge_tbl(al_nth(int64_t{1}, sst1), tbl);
  const auto ref_m1 = xa_air_m4b_collect_codeacc_lbls(al_nth(int64_t{2}, sst1), ref_m);
  const auto chunks = xa_stream_resolve_loop(al_nth(int64_t{2}, sst1), tbl1, nullptr);
  const auto bs = xa_chunks_to_bytes(chunks);
  const auto s0 = xa_m4b_collect_stub_vas(tramp_ir, tbl1, AlMap{}, nullptr);
  const auto s1 = xa_m4b_collect_stub_vas(stub_ir, tbl1, AlMap{}, nullptr);
  return al_cons(al_list(
    al_fx_sub(al_nth(int64_t{0}, sst1), code0),
    xa_m4b_sha256_hex(bs),
    xa_append_fast(s0, s1)
  ), ref_m1);
}

/// Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization.
// local
[[nodiscard]] AlVal xa_m4b_bss_pairs_to_lists(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_m4b_bss_pairs_to_lists(
      al_tail(ps),
      al_cons(al_list(al_head(al_head(ps)), al_tail(al_head(ps))), acc)
    );
  }
}

/// Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values.
// local
[[nodiscard]] AlVal xa_m4b_init_pairs_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_int(al_head(al_head(ps))) &&
    (al_head(al_head(ps)) >= int64_t{0}) &&
    al_is_str(al_tail(al_head(ps)))) {
    return xa_m4b_init_pairs_ok_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids.
// local
[[nodiscard]] AlVal xa_m4b_init_quos_ok_p(auto qs) {
  if (al_is_null(qs)) {
    return true;
  } else if (!al_is_pair(qs)) {
    return nullptr;
  } else if (al_is_pair(al_head(qs)) &&
    al_is_int(al_head(al_head(qs))) &&
    (al_head(al_head(qs)) >= int64_t{0})) {
    return xa_m4b_init_quos_ok_p(al_tail(qs));
  } else {
    return nullptr;
  }
}

/// Build a `str -> id` lookup map from validated `(id . str)` pairs.
// local
[[nodiscard]] AlVal xa_m4b_init_pairs_to_map(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_m4b_init_pairs_to_map(
      al_tail(ps),
      al_put(m, al_tail(al_head(ps)), al_head(al_head(ps)))
    );
  }
}

/// True when `ufns` contains a verified user function with label `flbl`.
// local
[[nodiscard]] AlVal xa_m4b_ufn_has_p(auto ufns, auto flbl) {
  if (al_is_null(ufns)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(ufns)), flbl)) {
    return true;
  } else {
    return xa_m4b_ufn_has_p(al_tail(ufns), flbl);
  }
}

/// Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
/// Returns `((init-va init-len init-sha256) . ref-m)`.
// local
[[nodiscard]] AlVal xa_m4b_pin_init(auto init_args, auto ufns, auto o2_p, auto tbl, auto vbase, auto ref_m) {
  if (!(al_is_pair(init_args) && (xa_list_len(init_args) == int64_t{7}))) {
    throw std::runtime_error(al_str("malformed init-args for xa_init_program regeneration"));
  } else {
    const auto xcmid = al_nth(int64_t{0}, init_args);
    const auto top_fn = al_nth(int64_t{1}, init_args);
    const auto has_top = al_nth(int64_t{2}, init_args);
    const auto symord = al_nth(int64_t{3}, init_args);
    const auto bigord = al_nth(int64_t{4}, init_args);
    const auto strord = al_nth(int64_t{5}, init_args);
    const auto quos = al_nth(int64_t{6}, init_args);
    const auto init_va = xa_lbl_get_val("xa_init_program", tbl);
    if (!al_is_int(init_va)) {
      throw std::runtime_error(al_str("missing xa_init_program label in grounding table"));
    } else if (!(al_is_int(xcmid) &&
      (xcmid >= int64_t{0}) &&
      al_is_str(top_fn) &&
      (al_is_null(has_top) || al_eq(has_top, true)))) {
      throw std::runtime_error(al_str("invalid init-args header fields"));
    } else if (al_truthy(has_top) && (!(al_truthy(xa_m4b_ufn_has_p(ufns, al_cat("xfn_", top_fn)))))) {
      throw std::runtime_error(al_str(al_cat("init-args top-fn is not a verified user function: ", top_fn)));
    } else if (!(al_truthy(xa_m4b_init_pairs_ok_p(symord)) &&
      al_truthy(xa_m4b_init_pairs_ok_p(bigord)) &&
      al_truthy(xa_m4b_init_pairs_ok_p(strord)) &&
      al_truthy(xa_m4b_init_quos_ok_p(quos)))) {
      throw std::runtime_error(al_str("malformed init-args literal/quote tables"));
    } else {
      const auto cmod_init = make_xa_cmod(
        nullptr,
        nullptr,
        xcmid,
        AlMap{},
        nullptr,
        AlMap{},
        nullptr,
        al_if(al_truthy(has_top), [&]() { return sexp(true); }, [&]() { return nullptr; }),
        AlMap{},
        xa_m4b_init_pairs_to_map(symord, AlMap{}),
        al_reverse(symord),
        xa_m4b_init_pairs_to_map(strord, AlMap{}),
        al_reverse(strord),
        xa_m4b_init_pairs_to_map(bigord, AlMap{}),
        al_reverse(bigord),
        al_reverse(quos),
        nullptr,
        AlMap{},
        AlMap{},
        nullptr,
        AlMap{},
        nullptr,
        "",
        nullptr,
        o2_p,
        nullptr,
        nullptr
      );
      const auto pos0 = al_fx_sub(init_va, vbase);
      const auto res = xa_air_m4b_compile_init_program(cmod_init, top_fn, al_list(pos0, AlMap{}, nullptr));
      const auto sst1 = al_tail(res);
      const auto tbl1 = xa_m4b_merge_tbl(al_nth(int64_t{1}, sst1), tbl);
      const auto ref_m1 = xa_air_m4b_collect_codeacc_lbls(al_nth(int64_t{2}, sst1), ref_m);
      const auto chunks = xa_stream_resolve_loop(al_nth(int64_t{2}, sst1), tbl1, nullptr);
      const auto bs = xa_chunks_to_bytes(chunks);
      return al_cons(al_list(init_va, al_fx_sub(al_nth(int64_t{0}, sst1), pos0), xa_m4b_sha256_hex(bs)), ref_m1);
    }
  }
}

/// Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
/// relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
[[nodiscard]] AlVal xa_m4b_verify_grounding(auto req) {
  const auto bclo_refs = al_nth(int64_t{0}, req);
  const auto jit_syms = al_nth(int64_t{1}, req);
  const auto datavaddr = al_nth(int64_t{2}, req);
  const auto vbase = al_nth(int64_t{3}, req);
  const auto lbl_pairs = al_nth(int64_t{4}, req);
  const auto ufns = al_nth(int64_t{5}, req);
  const auto rt_items = al_nth(int64_t{6}, req);
  const auto opts = al_nth(int64_t{7}, req);
  const auto init_args = al_nth(int64_t{8}, req);
  const auto o2_p = al_nth(int64_t{0}, opts);
  const auto cli_main_p = al_nth(int64_t{1}, opts);
  const auto core_roots = xa_air_rt_compact_core_roots();
  const auto err_roots = xa_air_m4b_tmpl_err_roots(core_roots, nullptr);
  const auto fpre_names = al_map_keys(xa_be_x64_fpx_user_table());
  const auto tbl = xa_m4b_lbl_pairs_to_tbl(lbl_pairs, AlMap{});
  const auto stub_pr = xa_m4b_pin_stubs(cli_main_p, rt_items, tbl, vbase, AlMap{});
  const auto stub_pin = al_head(stub_pr);
  const auto index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
  const auto rt_pr = xa_m4b_reencode_rt_loop(rt_items, index, o2_p, tbl, al_tail(stub_pr), nullptr);
  const auto rt_reenc = al_head(rt_pr);
  const auto u_pr = xa_m4b_reencode_user_loop(ufns, vbase, tbl, al_tail(rt_pr), nullptr);
  const auto reenc = al_head(u_pr);
  const auto init_pr = xa_m4b_pin_init(init_args, ufns, o2_p, tbl, vbase, al_tail(u_pr));
  const auto init_pin = al_head(init_pr);
  const auto live_lbls = al_tail(init_pr);
  const auto rtdata = xa_air_m4b_rt_data_shaken(bclo_refs, jit_syms, live_lbls);
  const auto rt_split = xa_rt_bss_split(rtdata, int64_t{0}, int64_t{49});
  const auto prd = xa_pass1_data(al_head(rt_split), int64_t{0}, datavaddr, AlMap{});
  const auto rtdsz = al_head(al_tail(prd));
  const auto rt_fb_objs = al_reverse(xa_m4b_data_objs_walk(al_head(prd), int64_t{0}, datavaddr, nullptr, int64_t{0}, nullptr));
  const auto rt_bss_size = al_head(al_tail(rt_split));
  const auto rt_bss_lbls = xa_m4b_bss_pairs_to_lists(al_tail(al_tail(rt_split)), nullptr);
  const auto rt_fb_bytes = xa_chunks_to_bytes(al_reverse(xa_pass2_raw_loop(al_head(rt_split), int64_t{0}, datavaddr, tbl, nullptr)));
  const auto rt_fb_sha = xa_m4b_sha256_hex(rt_fb_bytes);
  return al_list(
    rt_fb_objs,
    rtdsz,
    rt_bss_size,
    rt_bss_lbls,
    core_roots,
    err_roots,
    fpre_names,
    reenc,
    rt_fb_sha,
    stub_pin,
    rt_reenc,
    init_pin
  );
}

