// [Alien pure view (cpp) | 165 fns, 0 structs | 9 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_be_a64_trampoline_ir_opts(auto cli_main_p);
[[nodiscard]] AlVal xa_be_a64_q_init_vec_heap_loop(auto elems, auto i, auto voff, auto sub_slot, auto max_slot, auto cmod, auto acc);
[[nodiscard]] AlVal xa_be_a64_init_qval(auto qv, auto next_slot, auto max_slot, auto cmod, auto acc);
[[nodiscard]] AlVal xa_be_a64_extra_roots_opts(auto cmod0c, auto bclo_flbls, auto uses_jit_p, auto cli_main_p);
[[nodiscard]] AlVal xa_be_a64_standalone_jit_stubs_live(auto alts, auto fns, auto ref_m, auto seen, auto acc);
[[nodiscard]] AlVal xa_be_a64_build_elf_from_cmod(auto cmod, auto prof);
[[nodiscard]] AlVal xa_be_a64_cmod_with_tgt(auto cmod);
[[nodiscard]] AlVal xa_be_a64_build_elf_from_cmod_tgt(auto cmod0, auto prof);
[[nodiscard]] AlVal xa_be_a64_leaf_entry_tags(auto c_sym, auto params0, auto clone, auto general, auto tags);

/// Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines.
[[nodiscard]] AlVal xa_be_a64_trampoline_ir() {
  return xa_be_a64_trampoline_ir_opts(nullptr);
}

/// Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`).
// local
[[nodiscard]] AlVal xa_be_a64_slice_core_loop(auto ir, auto gc_p, auto tguard_p, auto cvec_p, auto clone_p, auto strip_clone_p, auto keep, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    if (al_is_pair(ins) && al_eq(al_head(ins), al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, ins);
      if (al_equal(nm, "rt_gc_entry")) {
        return xa_be_a64_slice_core_loop(
          al_tail(ir),
          gc_p,
          tguard_p,
          cvec_p,
          clone_p,
          strip_clone_p,
          gc_p,
          al_if(al_truthy(gc_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      } else if (al_equal(nm, "rt_call_clo")) {
        return xa_be_a64_slice_core_loop(
          al_tail(ir),
          gc_p,
          tguard_p,
          cvec_p,
          clone_p,
          strip_clone_p,
          true,
          al_cons(ins, acc)
        );
      } else if (al_equal(nm, "rt_tail_guard")) {
        return xa_be_a64_slice_core_loop(
          al_tail(ir),
          gc_p,
          tguard_p,
          cvec_p,
          clone_p,
          strip_clone_p,
          tguard_p,
          al_if(al_truthy(tguard_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      } else if (al_equal(nm, "rt_call_clo_vec")) {
        return xa_be_a64_slice_core_loop(
          al_tail(ir),
          gc_p,
          tguard_p,
          cvec_p,
          clone_p,
          strip_clone_p,
          cvec_p,
          al_if(al_truthy(cvec_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      } else if (al_equal(nm, "rt_clone_thread")) {
        if (!al_truthy(clone_p)) {
          return al_reverse(acc);
        } else if (al_truthy(strip_clone_p)) {
          return al_reverse(al_cons(al_list(al_sym("ret")), al_cons(al_list(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}), al_cons(ins, acc))));
        } else {
          return xa_be_a64_slice_core_loop(
            al_tail(ir),
            gc_p,
            tguard_p,
            cvec_p,
            clone_p,
            strip_clone_p,
            true,
            al_cons(ins, acc)
          );
        }
      } else {
        return xa_be_a64_slice_core_loop(
          al_tail(ir),
          gc_p,
          tguard_p,
          cvec_p,
          clone_p,
          strip_clone_p,
          keep,
          al_if(al_truthy(keep), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      }
    } else {
      return xa_be_a64_slice_core_loop(
        al_tail(ir),
        gc_p,
        tguard_p,
        cvec_p,
        clone_p,
        strip_clone_p,
        keep,
        al_if(al_truthy(keep), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached.
// local
[[nodiscard]] AlVal xa_be_a64_drop_until_lbl(auto ir, auto start_lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_eq(al_head(al_head(ir)), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_head(ir)), start_lbl)) {
    return ir;
  } else {
    return xa_be_a64_drop_until_lbl(al_tail(ir), start_lbl);
  }
}

/// Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects.
[[nodiscard]] AlVal xa_be_a64_tramp_catch_only_ir() {
  return xa_be_a64_drop_until_lbl(xa_be_a64_tramp_try_ir_c(), "rt_bad_ret");
}

/// Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`).
[[nodiscard]] AlVal xa_be_a64_tramp_core_ir_shaken(auto gc_p, auto tguard_p, auto cvec_p, auto clone_p, auto strip_clone_p) {
  return xa_be_a64_slice_core_loop(
    xa_be_a64_tramp_core_ir(),
    gc_p,
    tguard_p,
    cvec_p,
    clone_p,
    strip_clone_p,
    true,
    nullptr
  );
}

/// Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths.
[[nodiscard]] AlVal xa_be_a64_trampoline_ir_shaken_ext(auto cli_main_p, auto dd_p, auto gc_p, auto try_p, auto catch_p, auto clone_p, auto sblj_p, auto full_sb_p, auto tguard_p, auto cvec_p, auto shani_p, auto crc32c_p) {
  return xa_append_fast(
    xa_be_a64_tramp_start_ir_opts_dd(cli_main_p, dd_p),
    xa_append_fast(
      xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, nullptr),
      xa_append_fast(
        [&]() -> AlVal {
          if (al_truthy(try_p)) {
            return xa_be_a64_tramp_try_ir();
          } else if (al_truthy(catch_p)) {
            return xa_be_a64_tramp_catch_only_ir();
          } else {
            return nullptr;
          }
        }(),
        al_if(al_truthy(full_sb_p), [&]() { return xa_be_a64_tramp_sb_ir_opts(shani_p, crc32c_p); }, [&]() { return xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, true); })
      )
    )
  );
}

/// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves.
[[nodiscard]] AlVal xa_be_a64_trampoline_ir_shaken(auto cli_main_p, auto shani_p, auto crc32c_p) {
  return xa_be_a64_trampoline_ir_shaken_ext(
    cli_main_p,
    true,
    true,
    true,
    nullptr,
    true,
    true,
    true,
    true,
    true,
    shani_p,
    crc32c_p
  );
}

/// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher.
[[nodiscard]] AlVal xa_be_a64_trampoline_ir_opts(auto cli_main_p) {
  return xa_be_a64_trampoline_ir_shaken(cli_main_p, true, true);
}

/// Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
/// Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
[[nodiscard]] AlVal xa_be_a64_init_syms_loop(auto symord, auto cmod, auto acc) {
  if (al_is_null(symord)) {
    return acc;
  } else {
    const auto ent = al_head(symord);
    const auto sid = al_head(ent);
    const auto nm = al_tail(ent);
    const auto slbl = xa_obj_sym("xsym_", sid, cmod);
    const auto nlbl = xa_obj_sym("xsymn_", sid, cmod);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("adr-lbl"), int64_t{0}, nlbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64_onto(int64_t{1}, al_len(nm), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bl"), "rt_intern_buf"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("adr-str-x"), int64_t{0}, int64_t{16}, slbl), _x_th_4);
    return xa_be_a64_init_syms_loop(al_tail(symord), cmod, _x_th_5);
  }
}

/// Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global.
[[nodiscard]] AlVal xa_be_a64_init_bigs_loop(auto bigord, auto cmod, auto acc) {
  if (al_is_null(bigord)) {
    return acc;
  } else {
    const auto ent = al_head(bigord);
    const auto bid = al_head(ent);
    const auto dec = al_tail(ent);
    const auto blbl = xa_obj_sym("xbig_", bid, cmod);
    const auto nlbl = xa_obj_sym("xbign_", bid, cmod);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("adr-lbl"), int64_t{0}, nlbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64_onto(int64_t{1}, al_len(dec), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bl"), "rt_cstr_to_num"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("adr-str-x"), int64_t{0}, int64_t{16}, blbl), _x_th_4);
    return xa_be_a64_init_bigs_loop(al_tail(bigord), cmod, _x_th_5);
  }
}

/// Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers).
[[nodiscard]] AlVal xa_be_a64_q_list_split(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_cons(acc, xs);
  } else if (al_is_sym(al_head(xs)) &&
    (al_equal(al_str(al_head(xs)), "__xa_vec_lit") ||
      al_equal(al_str(al_head(xs)), "__xa_map_lit"))) {
    return al_cons(acc, xs);
  } else {
    return xa_be_a64_q_list_split(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling.
[[nodiscard]] AlVal xa_be_a64_f64_two64() {
  return (al_f64(int64_t{4294967296LL}) * al_f64(int64_t{4294967296LL}));
}

/// Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`.
[[nodiscard]] AlVal xa_be_a64_f64_ldexp(auto x, auto k) {
  if (k == int64_t{0}) {
    return x;
  } else if (k >= int64_t{64}) {
    return xa_be_a64_f64_ldexp((x * xa_be_a64_f64_two64()), al_fx_sub(k, int64_t{64}));
  } else if (k >= int64_t{1}) {
    return xa_be_a64_f64_ldexp((x * al_f64(int64_t{2})), al_fx_sub(k, int64_t{1}));
  } else if (k <= int64_t{-64}) {
    return xa_be_a64_f64_ldexp((x / xa_be_a64_f64_two64()), al_fx_add(k, int64_t{64}));
  } else {
    return xa_be_a64_f64_ldexp((x / al_f64(int64_t{2})), al_fx_add(k, int64_t{1}));
  }
}

/// Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent.
[[nodiscard]] AlVal xa_be_a64_f64_scale_step(auto ax, auto e, auto lo, auto hi) {
  if (ax < lo) {
    return xa_be_a64_f64_scale_step((ax * al_f64(int64_t{2})), al_fx_sub(e, int64_t{1}), lo, hi);
  } else if (!(ax < hi)) {
    return xa_be_a64_f64_scale_step((ax / al_f64(int64_t{2})), al_fx_add(e, int64_t{1}), lo, hi);
  } else {
    return al_cons(ax, e);
  }
}

/// Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits.
[[nodiscard]] AlVal xa_be_a64_f64_to_bits(auto x) {
  if (!(x == x)) {
    return int64_t{9221120237041090560LL};
  } else if (x == al_f64("inf")) {
    return int64_t{9218868437227405312LL};
  } else if (x == al_f64("-inf")) {
    return int64_t{-4503599627370496LL};
  } else if (x == al_f64(int64_t{0})) {
    if ((al_f64(int64_t{1}) / x) < al_f64(int64_t{0})) {
      return xa_be_a64_u64_to_i64(al_big_int("9223372036854775808"));
    } else {
      return int64_t{0};
    }
  } else {
    const auto sign = ((x < al_f64(int64_t{0})) ? int64_t{1} : int64_t{0});
    const auto ax = al_if((sign == int64_t{1}), [&]() { return (x * al_f64(int64_t{-1})); }, [&]() { return x; });
    const auto p52 = int64_t{4503599627370496LL};
    const auto min_norm = xa_be_a64_f64_ldexp(al_f64(int64_t{1}), int64_t{-1022});
    const auto sign_bit = al_if((sign == int64_t{1}), [&]() { return al_big_int("9223372036854775808"); }, [&]() { return int64_t{0}; });
    if (ax < min_norm) {
      return xa_be_a64_u64_to_i64((sign_bit + al_int(xa_be_a64_f64_ldexp(ax, int64_t{1074}))));
    } else {
      const auto lo = al_f64(p52);
      const auto hi = al_f64((p52 * int64_t{2}));
      const auto sc = xa_be_a64_f64_scale_step(ax, int64_t{1075}, lo, hi);
      const auto mant = al_int(al_head(sc));
      const auto exp_ = al_tail(sc);
      const auto frac = (mant - p52);
      return xa_be_a64_u64_to_i64((sign_bit + ((exp_ * p52) + frac)));
    }
  }
}

/// Emit startup code evaluating each element of a quoted vector into reverse-ordered GC slots.
[[nodiscard]] AlVal xa_be_a64_q_init_vec_loop(auto elems, auto slot, auto sub_slot, auto max_slot, auto cmod, auto acc) {
  if (al_is_null(elems)) {
    return al_list(max_slot, cmod, acc);
  } else {
    const auto r0 = xa_be_a64_init_qval(al_head(elems), sub_slot, max_slot, cmod, acc);
    const auto m1 = al_nth(int64_t{0}, r0);
    const auto cm1 = al_nth(int64_t{1}, r0);
    const auto a1 = al_nth(int64_t{2}, r0);
    const auto off = xa_be_a64_gc_slot_off(slot);
    const auto a2 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{29},
      off,
      int64_t{17},
      a1
    );
    return xa_be_a64_q_init_vec_loop(
      al_tail(elems),
      al_fx_sub(slot, int64_t{1}),
      sub_slot,
      m1,
      cm1,
      a2
    );
  }
}

/// Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
/// place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into GC slot `next-slot`, then each element, built above
/// that slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in x0.
[[nodiscard]] AlVal xa_be_a64_init_qvec_heap(auto elems, auto n, auto next_slot, auto max_slot, auto cmod, auto acc) {
  const auto voff = xa_be_a64_gc_slot_off(next_slot);
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64_onto(int64_t{0}, n, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bl"), "rt_w2p_alloc_vec_nil"), _x_th_2);
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{29},
      voff,
      int64_t{17},
      _x_th_3
    );
  }();
  const auto rv = xa_be_a64_q_init_vec_heap_loop(
    elems,
    int64_t{0},
    voff,
    al_fx_add(next_slot, int64_t{1}),
    xa_be_a64_max2(max_slot, al_fx_add(next_slot, int64_t{1})),
    cmod,
    a1
  );
  return al_list(
    al_nth(int64_t{0}, rv),
    al_nth(int64_t{1}, rv),
    xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{29},
      voff,
      int64_t{17},
      al_nth(int64_t{2}, rv)
    )
  );
}

/// Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[x29+voff]`: build the element
/// into x0 (nested data uses slots from `sub-slot`), move it to x1, point x0 at element `i` of the reloaded vector
/// (tagged address + 16 - 5 + 8i) and call `rt_rem_slot`, which stores it and records an old-to-young slot.
[[nodiscard]] AlVal xa_be_a64_q_init_vec_heap_loop(auto elems, auto i, auto voff, auto sub_slot, auto max_slot, auto cmod, auto acc) {
  if (al_is_null(elems)) {
    return al_list(max_slot, cmod, acc);
  } else {
    const auto r0 = xa_be_a64_init_qval(al_head(elems), sub_slot, max_slot, cmod, acc);
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, r0);
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("mov-rr"), int64_t{1}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        voff,
        int64_t{17},
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_add_off_onto(
        int64_t{0},
        int64_t{0},
        al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, i)),
        int64_t{17},
        _x_th_3
      );
      return al_cons(al_list(al_sym("bl"), "rt_rem_slot"), _x_th_4);
    }();
    return xa_be_a64_q_init_vec_heap_loop(
      al_tail(elems),
      al_fx_add(i, int64_t{1}),
      voff,
      sub_slot,
      al_nth(int64_t{0}, r0),
      al_nth(int64_t{1}, r0),
      a1
    );
  }
}

/// Emit startup code building a quoted cons list right-to-left via `rt_b_cons` with GC-rooted tail.
[[nodiscard]] AlVal xa_be_a64_q_init_list_loop(auto revs, auto stail, auto slot, auto max_slot, auto cmod, auto acc) {
  if (al_is_null(revs)) {
    return al_list(max_slot, cmod, acc);
  } else {
    const auto r0 = xa_be_a64_init_qval(al_head(revs), slot, max_slot, cmod, acc);
    const auto m1 = al_nth(int64_t{0}, r0);
    const auto cm1 = al_nth(int64_t{1}, r0);
    const auto a1 = al_nth(int64_t{2}, r0);
    const auto toff = xa_be_a64_gc_slot_off(stail);
    const auto a2 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{1},
      int64_t{29},
      toff,
      int64_t{17},
      a1
    );
    const auto a3 = al_cons(al_list(al_sym("bl"), "rt_b_cons"), a2);
    if (al_is_null(al_tail(revs))) {
      return al_list(m1, cm1, a3);
    } else {
      const auto a4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        toff,
        int64_t{17},
        a3
      );
      return xa_be_a64_q_init_list_loop(al_tail(revs), stail, slot, m1, cm1, a4);
    }
  }
}

/// Emit startup code constructing a quoted map literal from its pair alist via `rt_b_map_from_pairs`.
[[nodiscard]] AlVal xa_be_a64_init_qmap(auto qv, auto next_slot, auto max_slot, auto cmod, auto acc) {
  const auto r0 = xa_be_a64_init_qval(al_tail(qv), next_slot, max_slot, cmod, acc);
  return al_list(
    al_nth(int64_t{0}, r0),
    al_nth(int64_t{1}, r0),
    al_cons(al_list(al_sym("bl"), "rt_b_map_from_pairs"), al_nth(int64_t{2}, r0))
  );
}

/// Emit startup code constructing a quoted proper or dotted list in GC-rooted initializer slots.
[[nodiscard]] AlVal xa_be_a64_init_qlist(auto qv, auto next_slot, auto max_slot, auto cmod, auto acc) {
  const auto sp = xa_be_a64_q_list_split(qv, nullptr);
  const auto revs = al_head(sp);
  const auto tail = al_tail(sp);
  if (al_is_null(tail) && al_is_pair(revs) && (!al_is_pair(al_head(revs)))) {
    const auto r0 = xa_be_a64_init_qval(al_head(revs), next_slot, max_slot, cmod, acc);
    const auto m1 = al_nth(int64_t{0}, r0);
    const auto cm1 = al_nth(int64_t{1}, r0);
    const auto a1 = al_cons(al_list(al_sym("bl"), "rt_b_cons"), al_cons(al_list(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}), al_nth(int64_t{2}, r0)));
    if (al_is_null(al_tail(revs))) {
      return al_list(m1, cm1, a1);
    } else {
      const auto m2 = xa_be_a64_max2(m1, al_fx_add(next_slot, int64_t{1}));
      const auto toff = xa_be_a64_gc_slot_off(next_slot);
      const auto a2 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        toff,
        int64_t{17},
        a1
      );
      return xa_be_a64_q_init_list_loop(
        al_tail(revs),
        next_slot,
        al_fx_add(next_slot, int64_t{1}),
        m2,
        cm1,
        a2
      );
    }
  } else {
    const auto m0 = xa_be_a64_max2(max_slot, al_fx_add(next_slot, int64_t{1}));
    const auto rt = xa_be_a64_init_qval(tail, al_fx_add(next_slot, int64_t{1}), m0, cmod, acc);
    const auto toff = xa_be_a64_gc_slot_off(next_slot);
    const auto a1 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{29},
      toff,
      int64_t{17},
      al_nth(int64_t{2}, rt)
    );
    return xa_be_a64_q_init_list_loop(
      revs,
      next_slot,
      al_fx_add(next_slot, int64_t{1}),
      al_nth(int64_t{0}, rt),
      al_nth(int64_t{1}, rt),
      a1
    );
  }
}

/// Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair).
[[nodiscard]] AlVal xa_be_a64_init_qval(auto qv, auto next_slot, auto max_slot, auto cmod, auto acc) {
  if (al_is_null(qv)) {
    return al_list(
      max_slot,
      cmod,
      al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}), acc)
    );
  } else if (al_is_f64(qv)) {
    const auto bits = xa_be_a64_f64_to_bits(qv);
    const auto lp = xa_cmod_next_id(cmod);
    const auto cm0 = al_tail(lp);
    const auto lbl = xa_obj_sym("xba_df64_", al_head(lp), cm0);
    const auto cm1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = cm0;
      [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, int64_t{4312}), _x_th_3);
      return xa_cmod_emit_data(al_list(int64_t{46}, bits), _x_th_4);
    }();
    return al_list(
      max_slot,
      cm1,
      al_cons(al_list(al_sym("adr-lbl-add"), int64_t{0}, lbl, int64_t{5}), acc)
    );
  } else if (al_is_int(qv)) {
    if (al_truthy(xa_be_a64_fixnum_fits(qv))) {
      return al_list(max_slot, cmod, xa_be_a64_emit_imm64_onto(int64_t{0}, (qv * int64_t{8}), acc));
    } else {
      const auto pr = xa_cmod_intern_big(al_str(qv), cmod);
      const auto cm1 = al_tail(pr);
      const auto lbl = xa_obj_sym("xbig_", al_head(pr), cm1);
      return al_list(max_slot, cm1, al_cons(al_list(al_sym("adr-ldr-x"), int64_t{0}, lbl), acc));
    }
  } else if (al_is_str(qv)) {
    if (al_len(qv) == int64_t{0}) {
      return al_list(
        max_slot,
        cmod,
        al_cons(al_list(al_sym("adr-ldr-x"), int64_t{0}, "rt_val_empty_str"), acc)
      );
    } else {
      const auto pr = xa_cmod_intern_str(qv, cmod);
      const auto cm1 = al_tail(pr);
      const auto lbl = xa_obj_sym("xstr_", al_head(pr), cm1);
      return al_list(
        max_slot,
        cm1,
        al_cons(al_list(al_sym("adr-lbl-add"), int64_t{0}, lbl, int64_t{2}), acc)
      );
    }
  } else if (al_is_sym(qv)) {
    const auto low = al_string_downcase(al_str(qv));
    if (al_equal(low, "t")) {
      return al_list(
        max_slot,
        cmod,
        al_cons(al_list(al_sym("adr-ldr-x"), int64_t{0}, "rt_val_t"), acc)
      );
    } else {
      const auto pr = xa_cmod_intern_sym(low, cmod);
      const auto cm1 = al_tail(pr);
      const auto lbl = xa_obj_sym("xsym_", al_head(pr), cm1);
      return al_list(max_slot, cm1, al_cons(al_list(al_sym("adr-ldr-x"), int64_t{0}, lbl), acc));
    }
  } else if (!al_is_pair(qv)) {
    throw std::runtime_error(al_str(al_cat("Unsupported A64 quoted literal: ", al_format_sexp(qv))));
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
    const auto elems = al_tail(qv);
    const auto n = xa_list_len(elems);
    if (n == int64_t{0}) {
      return al_list(
        max_slot,
        cmod,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_2);
          return al_cons(al_list(al_sym("bl"), "rt_b_vec"), _x_th_3);
        }()
      );
    } else if (!(al_truthy(xa_init_qvec_staged_p(next_slot, n)))) {
      return xa_be_a64_init_qvec_heap(elems, n, next_slot, max_slot, cmod, acc);
    } else {
      const auto sub_slot = al_fx_add(next_slot, n);
      const auto topsl = al_fx_sub(sub_slot, int64_t{1});
      const auto m1 = xa_be_a64_max2(max_slot, sub_slot);
      const auto rv = xa_be_a64_q_init_vec_loop(elems, topsl, sub_slot, m1, cmod, acc);
      const auto toff = xa_be_a64_gc_slot_off(topsl);
      [[maybe_unused]] const auto _x_th_1 = rv;
      [[maybe_unused]] const auto _x_th_2 = al_nth(int64_t{2}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64_onto(int64_t{0}, n, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_add_off_onto(int64_t{1}, int64_t{29}, toff, int64_t{17}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bl"), "rt_b_vec"), _x_th_4);
      return al_list(al_nth(int64_t{0}, rv), al_nth(int64_t{1}, rv), _x_th_5);
    }
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_map_lit")) {
    return xa_be_a64_init_qmap(qv, next_slot, max_slot, cmod, acc);
  } else {
    return xa_be_a64_init_qlist(qv, next_slot, max_slot, cmod, acc);
  }
}

/// Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth.
[[nodiscard]] AlVal xa_be_a64_init_quotes_loop(auto quos, auto max_slot, auto cmod, auto acc) {
  if (al_is_null(quos)) {
    return al_list(max_slot, cmod, acc);
  } else {
    const auto ent = al_head(quos);
    const auto qid = al_head(ent);
    const auto qv = al_tail(ent);
    const auto r0 = xa_be_a64_init_qval(qv, int64_t{0}, max_slot, cmod, acc);
    const auto m1 = al_nth(int64_t{0}, r0);
    const auto cm1 = al_nth(int64_t{1}, r0);
    const auto qlbl = xa_obj_sym("xq_", qid, cm1);
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_list(al_sym("adr-str-x"), int64_t{0}, int64_t{16}, qlbl), al_nth(int64_t{2}, r0));
    return xa_be_a64_init_quotes_loop(al_tail(quos), m1, cm1, _x_th_1);
  }
}

/// Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
/// symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
/// all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
[[nodiscard]] AlVal xa_be_a64_init_program_core(auto initlbl, auto allowskip, auto cmod, auto rquos, auto top_fn, auto fn_lbl_map) {
  const auto qr = xa_be_a64_init_quotes_loop(rquos, int64_t{0}, cmod, nullptr);
  const auto nq0 = al_nth(int64_t{0}, qr);
  const auto cmod1 = al_nth(int64_t{1}, qr);
  const auto quocode_rev = al_nth(int64_t{2}, qr);
  const auto nslots = xa_frame_slots_check(al_if((al_mod(al_fx_add(int64_t{1}, nq0), int64_t{2}) == int64_t{1}), [&]() { return al_fx_add(nq0, int64_t{1}); }, [&]() { return nq0; }));
  const auto tot_below = al_fx_mul(int64_t{8}, al_fx_add(int64_t{1}, nslots));
  const auto sb_p = xa_cmod_sandbox_p(cmod1);
  [[maybe_unused]] const auto _sb_fchk = [&]() -> AlVal {
    if (al_truthy(sb_p) && (tot_below > int64_t{32768})) {
      throw std::runtime_error(al_str("Sandbox frame size limit exceeded"));
    } else {
      return true;
    }
  }();
  const auto symbig_rev = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_init_syms_loop(al_reverse(xa_cmod_xcmsymord(cmod1)), cmod1, _x_th_1);
    return xa_be_a64_init_bigs_loop(al_reverse(xa_cmod_xcmbigord(cmod1)), cmod1, _x_th_2);
  }();
  const auto st0 = al_list(nullptr, nullptr, cmod1);
  const auto st0a = xa_be_a64_emit(al_list(al_sym("lbl"), initlbl), st0);
  const auto st0b = [&]() -> AlVal {
    if (al_truthy(sb_p) || al_is_null(allowskip)) {
      const auto st_g = xa_be_a64_emit_stack_guard(al_fx_add(tot_below, int64_t{16}), st0a);
      if (al_truthy(sb_p)) {
        return xa_be_a64_emit_sb_fuel(st_g);
      } else {
        return st_g;
      }
    } else {
      return st0a;
    }
  }();
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st0b;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_sub_sp(tot_below, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_imm64(int64_t{16}, nslots, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_6);
    return xa_be_a64_init_nil_slots_loop(int64_t{0}, nslots, _x_th_7);
  }();
  const auto st2 = al_list(
    xa_rev_prepend(
      al_reverse(quocode_rev),
      xa_rev_prepend(al_reverse(symbig_rev), al_nth(int64_t{0}, st1))
    ),
    nullptr,
    al_nth(int64_t{2}, st1)
  );
  const auto split_xao = al_and(
    allowskip,
    [&]() -> AlVal {
      return (al_is_null(sb_p) && (!(al_equal(initlbl, "xa_init_program"))));
    }
  );
  const auto has_top = ((!al_is_null(xa_cmod_xcmtops(cmod1))) ||
    ((!al_is_null(fn_lbl_map)) && al_has(fn_lbl_map, top_fn)));
  const auto skip_lbl = al_if(al_equal(al_len(xa_cmod_xcmobjpfx(cmod1)), int64_t{0}), [&]() { return ".La_skip_top"; }, [&]() { return al_cat(".La_skip_top_", xa_cmod_xcmobjpfx(cmod1)); });
  const auto st4 = [&]() -> AlVal {
    if (al_truthy(split_xao)) {
      const auto st_end = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
          al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          _x_th_2
        );
        return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_3);
      }();
      if (al_truthy(has_top)) {
        [[maybe_unused]] const auto _x_th_1 = st_end;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
          al_list(al_sym("lbl"), al_cat("xa_top_", xa_cmod_xcmobjpfx(cmod1))),
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
          al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          _x_th_2
        );
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
          al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
          _x_th_6
        );
        [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, "rt_opt_sbworker"), _x_th_7);
        [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}), _x_th_8);
        [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_9);
        [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", skip_lbl), _x_th_10);
        [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)), _x_th_11);
        [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("lbl"), skip_lbl), _x_th_12);
        [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}), _x_th_13);
        [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(
          al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          _x_th_14
        );
        return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_15);
      } else {
        return st_end;
      }
    } else {
      const auto st2b = [&]() -> AlVal {
        if (al_truthy(allowskip) && al_is_null(sb_p) && al_equal(initlbl, "xa_init_program")) {
          return xa_be_a64_emit(al_list(al_sym("bl"), "rt_freeze_const_globals"), st2);
        } else if (al_is_null(allowskip) && al_is_null(sb_p)) {
          return xa_be_a64_emit(al_list(al_sym("bl"), "rt_w2s_jit_init_freeze"), st2);
        } else {
          return st2;
        }
      }();
      const auto st3 = [&]() -> AlVal {
        if (al_truthy(has_top)) {
          if (al_truthy(allowskip) && al_is_null(sb_p)) {
            [[maybe_unused]] const auto _x_th_1 = st2b;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, "rt_opt_sbworker"), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", skip_lbl), _x_th_4);
            [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)), _x_th_5);
            return xa_be_a64_emit(al_list(al_sym("lbl"), skip_lbl), _x_th_6);
          } else {
            return xa_be_a64_emit(al_list(al_sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)), st2b);
          }
        } else {
          return st2b;
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        _x_th_2
      );
      return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_3);
    }
  }();
  return al_cons(al_nth(int64_t{2}, st4), al_reverse(al_nth(int64_t{0}, st4)));
}

/// Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG).
[[nodiscard]] AlVal xa_be_a64_init_program_ir(auto cmod, auto top_fn, auto fn_lbl_map) {
  return xa_be_a64_init_program_qs_dispatch(cmod, top_fn, fn_lbl_map);
}

/// Demand-driven runtime call-graph shaker: keeps only rt-mod functions reachable from
/// user-lmod + extra-roots + core GC/error/string/symbol runtime routines.
/// Resolve a `h.clo.new` target (including `__xa_b_*` builtins) into its runtime function and closure labels for shaking.
[[nodiscard]] AlVal xa_be_a64_shake_add_clo_ref(auto cname, auto acc) {
  const auto subnm = [&]() -> AlVal {
    if ((al_len(cname) >= int64_t{7}) &&
      al_equal(al_sub(cname, int64_t{0}, int64_t{7}), "__xa_b_")) {
      return al_sub(cname, int64_t{7}, al_len(cname));
    } else {
      return cname;
    }
  }();
  const auto bi = xa_builtin_info(subnm);
  if (al_is_null(bi)) {
    return al_cons(cname, acc);
  } else {
    return al_cons(al_nth(int64_t{1}, bi), al_cons(al_nth(int64_t{2}, bi), acc));
  }
}

/// Extract all runtime symbol references implied by one AIR instruction (calls, closures, allocs, traps, ryu).
[[nodiscard]] AlVal xa_be_a64_shake_fn_refs_inst(auto ins, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
    const auto cn = xa_air_v_callee_name(args);
    if (al_equal(cn, "rt_f64_to_str_raw")) {
      return al_cons("rt_ryu_format", al_cons(cn, acc));
    } else {
      return al_cons(cn, acc);
    }
  } else if (al_equal(op, "l.sym.addr")) {
    return al_cons(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), acc);
  } else if (al_equal(op, "h.clo.new")) {
    const auto acc1 = al_if((xa_list_len(args) > int64_t{1}), [&]() { return al_cons("rt_alloc_clo", al_cons("rt_rem_slot", acc)); }, [&]() { return acc; });
    return xa_be_a64_shake_add_clo_ref(xa_air_v_callee_name(args), acc1);
  } else if (al_equal(op, "h.const")) {
    if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      return al_cons(al_str(xa_air_v_op_arg1(al_head(args))), acc);
    } else {
      return acc;
    }
  } else if (al_equal(op, "h.arena.enter")) {
    return al_cons("rt_arena_enter", acc);
  } else if (al_equal(op, "h.arena.exit")) {
    return al_cons("rt_arena_exit", al_cons("rt_arena_exit_mv", acc));
  } else if (al_equal(op, "h.catch.enter")) {
    return al_cons("rt_err_catch_depth", acc);
  } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return al_cons("rt_call_clo", acc);
  } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
    return al_cons("rt_alloc", al_cons("rt_alloc_slow", al_cons("rt_rem_slot", acc)));
  } else if (al_equal(op, "l.store.wb")) {
    return al_cons("rt_rem_slot", acc);
  } else if (al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem")) {
    return al_cons("rt_div_zero", acc);
  } else {
    return acc;
  }
}

/// Extract all runtime symbol references implied by one AIR terminator (tailcalls, catch-ret, traps, unreachable).
[[nodiscard]] AlVal xa_be_a64_shake_fn_refs_term(auto tm, auto acc) {
  if (al_is_null(tm)) {
    return acc;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto cn = xa_air_v_callee_name(args);
      if (al_equal(cn, "rt_f64_to_str_raw")) {
        return al_cons("rt_ryu_format", al_cons(cn, acc));
      } else {
        return al_cons(cn, acc);
      }
    } else if (al_equal(op, "tailcall.clo")) {
      return al_cons("rt_call_clo", acc);
    } else if (al_equal(op, "h.catch-ret")) {
      return al_cons("rt_arena_unwind_to", al_cons("rt_unwind_return", acc));
    } else if (al_equal(op, "trap")) {
      if (al_is_pair(args)) {
        const auto kind = al_str(xa_air_v_op_arg1(al_head(args)));
        return al_cons(al_if(al_equal(kind, "user"), [&]() { return "rt_b_error"; }, [&]() { return xa_be_a64_trap_label(kind); }), acc);
      } else {
        return acc;
      }
    } else if (al_equal(op, "unreachable")) {
      return al_cons("rt_err_type", acc);
    } else {
      return acc;
    }
  }
}

/// Scan all instructions in a block and accumulate referenced runtime symbols.
[[nodiscard]] AlVal xa_be_a64_shake_scan_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_a64_shake_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_a64_shake_fn_refs_inst(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Scan all blocks and terminators of a function to gather outgoing runtime symbol references.
[[nodiscard]] AlVal xa_be_a64_shake_scan_blks(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_shake_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_shake_fn_refs_term(xa_air_blk_term(blk), _x_th_2);
    return xa_be_a64_shake_scan_blks(blks, al_fx_add(i, int64_t{1}), n, _x_th_3);
  }
}

/// Collect all runtime symbol references across every function in a module.
[[nodiscard]] AlVal xa_be_a64_shake_scan_mod_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_be_a64_shake_scan_mod_fns(
      al_tail(fns),
      xa_be_a64_shake_scan_blks(
        xa_air_fn_blocks(al_head(fns)),
        int64_t{0},
        xa_air_v_nblks(xa_air_fn_blocks(al_head(fns))),
        acc
      )
    );
  }
}

/// Map each `(entry ...)` alias of a runtime function back to its canonical function name.
[[nodiscard]] AlVal xa_be_a64_shake_reg_aliases(auto aliases, auto canon, auto alias_m) {
  if (al_is_null(aliases)) {
    return alias_m;
  } else {
    return xa_be_a64_shake_reg_aliases(
      al_tail(aliases),
      canon,
      al_put(alias_m, al_head(aliases), canon)
    );
  }
}

/// Index runtime functions by name and entry alias, and collect all `rt_err_*` handlers as permanent roots.
[[nodiscard]] AlVal xa_be_a64_shake_build_rt_maps(auto fns, auto fn_m, auto alias_m, auto always_acc) {
  if (al_is_null(fns)) {
    return al_list(fn_m, alias_m, always_acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto aliases = xa_be_a64_fn_entry_aliases(xa_air_fn_attrs(fn), nullptr);
    const auto fn_m1 = al_put(fn_m, nm, fn);
    const auto alias_m1 = xa_be_a64_shake_reg_aliases(aliases, nm, al_put(alias_m, nm, nm));
    const auto alw1 = al_if(((al_len(nm) >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "rt_err_")), [&]() { return al_cons(nm, always_acc); }, [&]() { return always_acc; });
    return xa_be_a64_shake_build_rt_maps(al_tail(fns), fn_m1, alias_m1, alw1);
  }
}

/// BFS/worklist reachability closure over runtime functions starting from user/core/extra roots.
[[nodiscard]] AlVal xa_be_a64_shake_worklist(auto wl, auto visited, auto alias_m, auto fn_m) {
  if (al_is_null(wl)) {
    return visited;
  } else {
    const auto sym = al_head(wl);
    const auto rest = al_tail(wl);
    const auto cname = al_if(al_is_str(sym), [&]() { return al_get(alias_m, sym); }, [&]() { return nullptr; });
    if (al_is_null(cname)) {
      return xa_be_a64_shake_worklist(rest, visited, alias_m, fn_m);
    } else if (al_has(visited, cname)) {
      return xa_be_a64_shake_worklist(rest, visited, alias_m, fn_m);
    } else {
      const auto visited1 = al_put(visited, cname, true);
      const auto fn = al_get(fn_m, cname);
      const auto blks = al_if(al_is_null(fn), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(fn); });
      const auto refs = al_if(al_is_null(blks), [&]() { return nullptr; }, [&]() { return xa_be_a64_shake_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr); });
      return xa_be_a64_shake_worklist(xa_rev_prepend(refs, rest), visited1, alias_m, fn_m);
    }
  }
}

/// Filter a runtime module's function list down to those marked reachable in `visited`.
[[nodiscard]] AlVal xa_be_a64_shake_filter_fns(auto fns, auto visited, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_be_a64_shake_filter_fns(
      al_tail(fns),
      visited,
      al_if(al_has(visited, xa_air_fn_name(fn)), [&]() { return al_cons(fn, acc); }, [&]() { return acc; })
    );
  }
}

/// Tree-shake the AArch64 AIR runtime module, retaining only functions reachable from user code and core roots.
[[nodiscard]] AlVal xa_be_a64_shake_rt_fns(auto user_lmod, auto rt_mod, auto extra_roots) {
  const auto rt_fns = xa_air_mod_funcs(rt_mod);
  const auto maps = xa_be_a64_shake_build_rt_maps(rt_fns, AlMap{}, AlMap{}, nullptr);
  const auto fn_m = al_nth(int64_t{0}, maps);
  const auto alias_m = al_nth(int64_t{1}, maps);
  const auto err_roots = al_nth(int64_t{2}, maps);
  const auto core_roots = al_list(
    "rt_alloc_slow",
    "rt_gc_run",
    "rt_gc_copy",
    "rt_gc_scan_obj",
    "rt_gc_scan_range",
    "rt_gc_sweep_syms",
    "rt_gc_grow_for",
    "rt_intern_buf",
    "rt_b_string_to_symbol",
    "rt_str_alloc",
    "rt_sb_stack_err",
    "rt_div_zero",
    "rt_prim_oob",
    "rt_b_error",
    "rt_fatal_str",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth"
  );
  const auto u_refs = xa_be_a64_shake_scan_mod_fns(xa_air_mod_funcs(user_lmod), nullptr);
  const auto wl0 = xa_rev_prepend(
    err_roots,
    xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs))
  );
  const auto visited = xa_be_a64_shake_worklist(wl0, AlMap{}, alias_m, fn_m);
  const auto kept_fns = xa_be_a64_shake_filter_fns(rt_fns, visited, nullptr);
  return xa_air_mk_mod(
    xa_air_mod_name(rt_mod),
    xa_air_mod_data(rt_mod),
    kept_fns,
    xa_air_mod_attrs(rt_mod)
  );
}

/// Map referenced builtin closure labels to their underlying runtime implementation function labels.
[[nodiscard]] AlVal xa_be_a64_collect_bclo_flbls(auto refs, auto bclo_tbl, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto ent = al_get(bclo_tbl, al_head(refs));
    if (al_is_null(ent)) {
      return xa_be_a64_collect_bclo_flbls(al_tail(refs), bclo_tbl, acc);
    } else {
      return xa_be_a64_collect_bclo_flbls(
        al_tail(refs),
        bclo_tbl,
        al_cons(al_nth(int64_t{0}, ent), acc)
      );
    }
  }
}

/// Deduplicate a list of builtin closure labels while preserving first-seen order.
[[nodiscard]] AlVal xa_be_a64_merge_bclos_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (!(al_has(seen, x))) {
      return xa_be_a64_merge_bclos_loop(al_tail(xs), al_put(seen, x, true), al_cons(x, acc));
    } else {
      return xa_be_a64_merge_bclos_loop(al_tail(xs), seen, acc);
    }
  }
}

/// Union and deduplicate two lists of referenced builtin closure labels.
[[nodiscard]] AlVal xa_be_a64_merge_bclos(auto a, auto b) {
  return xa_be_a64_merge_bclos_loop(xa_append_fast(a, b), AlMap{}, nullptr);
}

/// Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set.
[[nodiscard]] AlVal xa_be_a64_collect_lbls_into(auto forms, auto tbl) {
  if (al_is_null(forms)) {
    return tbl;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("lbl")) &&
      (!(al_is_null(al_nth(int64_t{1}, f))))) {
      return xa_be_a64_collect_lbls_into(al_tail(forms), al_put(tbl, al_nth(int64_t{1}, f), true));
    } else {
      return xa_be_a64_collect_lbls_into(al_tail(forms), tbl);
    }
  }
}

/// Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
/// (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
[[nodiscard]] AlVal xa_be_a64_extra_roots(auto cmod0c, auto bclo_flbls, auto uses_jit_p) {
  return xa_be_a64_extra_roots_opts(cmod0c, bclo_flbls, uses_jit_p, nullptr);
}

/// Remove only generic CLI roots, keeping the original order and preserving independent closure roots.
// local
[[nodiscard]] AlVal xa_be_a64_custom_cli_roots(auto roots, auto generic, auto acc) {
  if (al_is_null(roots)) {
    return al_reverse(acc);
  } else {
    const auto root = al_head(roots);
    return xa_be_a64_custom_cli_roots(
      al_tail(roots),
      generic,
      al_if(al_truthy(xa_be_a64_in_list_p(root, generic)), [&]() { return acc; }, [&]() { return al_cons(root, acc); })
    );
  }
}

/// Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs.
// local
[[nodiscard]] AlVal xa_be_a64_extra_roots_opts(auto cmod0c, auto bclo_flbls, auto uses_jit_p, auto cli_main_p) {
  const auto startup = al_list(
    "rt_gc_run",
    "rt_intern_buf",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth",
    "rt_err_not_vec",
    "rt_fatal_str",
    "rt_b_vec",
    "rt_rem_slot",
    "rt_arena_unwind_to",
    "rt_arena_unwind_to_depth",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_freeze_const_globals",
    "rt_find_export",
    "rt_b_format_sexp",
    "rt_write_cstr",
    "rt_b_string_to_number",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_b_parse_lisp",
    "rt_cli_args_list",
    "rt_b_car",
    "rt_b_cdr",
    "rt_apply_list",
    "rt_sb_stack_err",
    "rt_cli_file_arg",
    "rt_cli_aln_file_arg",
    "rt_cli_aln_manifest",
    "rt_cli_env_telemetry",
    "rt_cli_validate_flags",
    "rt_cli_run_repl",
    "rt_cli_run_comp_daemon",
    "rt_cli_emit_result",
    "rt_print_profile"
  );
  const auto base_roots = [&]() -> AlVal {
    if (al_truthy(cli_main_p)) {
      return xa_be_a64_custom_cli_roots(
        startup,
        al_cons("rt_b_cdr", xa_air_m4b_generic_cli_roots()),
        nullptr
      );
    } else {
      return startup;
    }
  }();
  const auto jit_roots = al_if(al_truthy(uses_jit_p), [&]() { return al_cons("rt_sandbox_worker_main", al_cons("rt_w2s_jit_cli_exec", al_cons("rt_w2s_jit_cli_cleanup", base_roots))); }, [&]() { return base_roots; });
  const auto r0 = xa_rev_prepend(bclo_flbls, jit_roots);
  const auto r1 = al_if(al_is_null(xa_cmod_xcmbigord(cmod0c)), [&]() { return r0; }, [&]() { return al_cons("rt_cstr_to_num", r0); });
  const auto r2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod0c), nullptr, r1);
  return r2;
}

/// Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`.
// local
[[nodiscard]] AlVal xa_be_a64_extra_roots_compact(auto cmod0c, auto u_refs, auto bclo_refs0, auto bclo_flbls, auto uses_jit_p, auto cli_main_p) {
  const auto dd_p = al_or(
    xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
    [&]() -> AlVal {
      return xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0);
    }
  );
  const auto init_q = xa_air_rt_scan_quos_roots(
    xa_cmod_xcmquos(cmod0c),
    nullptr,
    al_if(al_is_null(xa_cmod_xcmbigord(cmod0c)), [&]() { return nullptr; }, [&]() { return al_list("rt_cstr_to_num"); })
  );
  const auto u_all = xa_append_fast(bclo_flbls, init_q);
  const auto sb = xa_air_m4b_static_rt_roots_compact(dd_p);
  const auto gen = al_cons("rt_b_string_to_number", al_cons("rt_b_car", al_cons("rt_b_cdr", xa_air_m4b_generic_cli_roots())));
  const auto r0 = al_if(al_truthy(cli_main_p), [&]() { return sb; }, [&]() { return xa_rev_prepend(gen, sb); });
  const auto r1 = al_if(al_truthy(uses_jit_p), [&]() { return al_cons("rt_sandbox_worker_main", al_cons("rt_w2s_jit_cli_exec", al_cons("rt_w2s_jit_cli_cleanup", r0))); }, [&]() { return r0; });
  return al_cons(xa_rev_prepend(u_all, r1), u_all);
}

/// Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all).
// local
[[nodiscard]] AlVal xa_be_a64_unused_jit_cli_stubs_live(auto rt_mod, auto ref_m) {
  const auto fns = xa_air_mod_funcs(rt_mod);
  const auto s0 = [&]() -> AlVal {
    if (al_is_null(xa_air_rt_find_fn(fns, "rt_sandbox_worker_main")) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_sandbox_worker_main", ref_m)))) {
      return al_list(
        al_list(al_sym("lbl"), "rt_sandbox_worker_main"),
        al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
        al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
        al_list(al_sym("svc"), int64_t{0})
      );
    } else {
      return nullptr;
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_exec")) &&
      al_is_null(xa_air_rt_find_fn(fns, "rt_aot_jit_cli_exec")) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m)))) {
      return al_cons(al_list(al_sym("lbl"), "rt_w2s_jit_cli_exec"), al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), al_cons(al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}), al_cons(al_list(al_sym("svc"), int64_t{0}), s0))));
    } else {
      return s0;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_is_null(xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_cleanup")) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m)))) {
      return al_cons(al_list(al_sym("lbl"), "rt_w2s_jit_cli_cleanup"), al_cons(al_list(al_sym("ret")), s1));
    } else {
      return s1;
    }
  }();
  const auto alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts());
  return xa_be_a64_standalone_jit_stubs_live(alts, fns, ref_m, AlMap{}, s2);
}

/// Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out.
[[nodiscard]] AlVal xa_be_a64_unused_jit_cli_stubs(auto rt_mod) {
  return xa_be_a64_unused_jit_cli_stubs_live(rt_mod, nullptr);
}

/// Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`.
// local
[[nodiscard]] AlVal xa_be_a64_collect_rels_lbls(auto rels, auto m) {
  if (al_is_null(rels)) {
    return m;
  } else {
    const auto lbl = al_nth(int64_t{2}, al_head(rels));
    return xa_be_a64_collect_rels_lbls(
      al_tail(rels),
      al_if(al_is_str(lbl), [&]() { return xa_sb_put(lbl, true, m); }, [&]() { return m; })
    );
  }
}

/// Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`.
// local
[[nodiscard]] AlVal xa_be_a64_collect_chunks_rel_lbls(auto chunks, auto m) {
  if (al_is_null(chunks)) {
    return m;
  } else {
    return xa_be_a64_collect_chunks_rel_lbls(
      al_tail(chunks),
      xa_be_a64_collect_rels_lbls(al_nth(int64_t{2}, al_head(chunks)), m)
    );
  }
}

/// Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`.
// local
[[nodiscard]] AlVal xa_be_a64_collect_udata_lbls(auto udata, auto m) {
  if (al_is_null(udata)) {
    return m;
  } else {
    const auto it = al_head(udata);
    if (al_is_pair(it) && al_eq(al_head(it), al_sym("addr")) && al_is_str(al_nth(int64_t{1}, it))) {
      return xa_be_a64_collect_udata_lbls(al_tail(udata), xa_sb_put(al_nth(int64_t{1}, it), true, m));
    } else {
      return xa_be_a64_collect_udata_lbls(al_tail(udata), m);
    }
  }
}

/// True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`.
// local
[[nodiscard]] AlVal xa_be_a64_rt_data_keep_lbl_p(auto nm, auto live_lbls) {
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

/// Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`.
// local
[[nodiscard]] AlVal xa_be_a64_merge_align(auto pend_align, auto it) {
  if ((!al_is_null(pend_align)) && al_eq(al_head(pend_align), al_sym("align16"))) {
    return pend_align;
  } else {
    return it;
  }
}

/// Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
/// the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
/// anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
[[nodiscard]] AlVal xa_be_a64_shake_rt_data_loop(auto xs, auto live_lbls, auto pin, auto keep, auto pend_align, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto op = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("align8")) || al_eq(op, al_sym("align16"))) {
      if (!al_is_null(pin)) {
        return xa_be_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          pin,
          keep,
          nullptr,
          al_cons(it, acc)
        );
      } else {
        return xa_be_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          nullptr,
          keep,
          xa_be_a64_merge_align(pend_align, it),
          acc
        );
      }
    } else if (al_eq(op, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, it);
      const auto acc_a = al_if(al_is_null(pend_align), [&]() { return acc; }, [&]() { return al_cons(pend_align, acc); });
      if (al_eq(pin, al_sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xa_be_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            nullptr,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_be_a64_shake_rt_data_loop(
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
          return xa_be_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_be_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            al_sym("semi"),
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        }
      } else if (al_equal(nm, "a64_static_roots_start") || al_equal(nm, "rt_static_roots_start")) {
        return xa_be_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("roots"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xa_be_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("semi"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_truthy(xa_be_a64_rt_data_keep_lbl_p(nm, live_lbls))) {
        return xa_be_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          nullptr,
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else {
        return xa_be_a64_shake_rt_data_loop(al_tail(xs), live_lbls, nullptr, nullptr, nullptr, acc);
      }
    } else if (al_truthy(keep)) {
      return xa_be_a64_shake_rt_data_loop(
        al_tail(xs),
        live_lbls,
        pin,
        true,
        pend_align,
        al_cons(it, acc)
      );
    } else {
      return xa_be_a64_shake_rt_data_loop(al_tail(xs), live_lbls, pin, nullptr, pend_align, acc);
    }
  }
}

/// Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts).
// local
[[nodiscard]] AlVal xa_be_a64_rt_data_shaken(auto bclo_refs, auto jit_syms, auto live_lbls) {
  const auto base = xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms);
  if ((!al_is_null(jit_syms)) || al_is_null(live_lbls)) {
    return base;
  } else {
    return xa_be_a64_shake_rt_data_loop(base, live_lbls, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`.
// local
[[nodiscard]] AlVal xa_be_a64_standalone_jit_stubs_live(auto alts, auto fns, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          al_or(al_is_null(ref_m), [&]() -> AlVal { return xa_sb_has_p(orig, ref_m); }),
          [&]() -> AlVal {
            return al_and(
              xa_air_rt_find_fn(fns, alt),
              [&]() -> AlVal {
                return (!(al_truthy(xa_air_rt_find_fn(fns, orig))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return al_cons(al_list(al_sym("lbl"), orig), al_cons(al_list(al_sym("b"), alt), acc)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_be_a64_standalone_jit_stubs_live(al_tail(alts), fns, ref_m, seen1, next);
  }
}

/// Route the original ABI entries to retained standalone alternatives when the original entry is absent from `fns`.
// local
[[nodiscard]] AlVal xa_be_a64_standalone_jit_stubs(auto alts, auto fns, auto acc) {
  return xa_be_a64_standalone_jit_stubs_live(alts, fns, nullptr, AlMap{}, acc);
}

/// Insert a chunk's string symbol definitions into a defined-label lookup set.
[[nodiscard]] AlVal xa_be_a64_collect_sdefs_into(auto sdefs, auto tbl) {
  if (al_is_null(sdefs)) {
    return tbl;
  } else {
    return xa_be_a64_collect_sdefs_into(al_tail(sdefs), al_put(tbl, al_head(al_head(sdefs)), true));
  }
}

/// Gather all string symbol definitions across a list of packed code chunks.
[[nodiscard]] AlVal xa_be_a64_collect_chunks_lbls(auto chunks, auto tbl) {
  if (al_is_null(chunks)) {
    return tbl;
  } else {
    return xa_be_a64_collect_chunks_lbls(
      al_tail(chunks),
      xa_be_a64_collect_sdefs_into(al_nth(int64_t{3}, al_head(chunks)), tbl)
    );
  }
}

/// Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`.
// local
[[nodiscard]] AlVal xa_be_a64_standalone_jit_stubs_live_m(auto alts, auto names_m, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          al_or(al_is_null(ref_m), [&]() -> AlVal { return xa_sb_has_p(orig, ref_m); }),
          [&]() -> AlVal {
            return al_and(
              xa_sb_has_p(alt, names_m),
              [&]() -> AlVal {
                return (!(al_truthy(xa_sb_has_p(orig, names_m))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return al_cons(al_list(al_sym("lbl"), orig), al_cons(al_list(al_sym("b"), alt), acc)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_be_a64_standalone_jit_stubs_live_m(al_tail(alts), names_m, ref_m, seen1, next);
  }
}

/// Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`.
// local
[[nodiscard]] AlVal xa_be_a64_unused_jit_cli_stubs_live_m(auto names_m, auto ref_m) {
  const auto s0 = [&]() -> AlVal {
    if ((!(al_truthy(xa_sb_has_p("rt_sandbox_worker_main", names_m)))) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_sandbox_worker_main", ref_m)))) {
      return al_list(
        al_list(al_sym("lbl"), "rt_sandbox_worker_main"),
        al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
        al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
        al_list(al_sym("svc"), int64_t{0})
      );
    } else {
      return nullptr;
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if ((!(al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", names_m)))) &&
      (!(al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", names_m)))) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m)))) {
      return al_cons(al_list(al_sym("lbl"), "rt_w2s_jit_cli_exec"), al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), al_cons(al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}), al_cons(al_list(al_sym("svc"), int64_t{0}), s0))));
    } else {
      return s0;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if ((!(al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", names_m)))) &&
      (al_is_null(ref_m) || al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m)))) {
      return al_cons(al_list(al_sym("lbl"), "rt_w2s_jit_cli_cleanup"), al_cons(al_list(al_sym("ret")), s1));
    } else {
      return s1;
    }
  }();
  const auto alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts());
  return xa_be_a64_standalone_jit_stubs_live_m(alts, names_m, ref_m, AlMap{}, s2);
}

/// Filter label list `ks` to those registered in builtin closure table `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_be_a64_bclo_filter(auto ks, auto bclo_tbl, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_a64_bclo_filter(
      al_tail(ks),
      bclo_tbl,
      al_if(al_truthy(xa_sb_has_p(al_head(ks), bclo_tbl)), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
[[nodiscard]] AlVal xa_be_a64_add_bclo_flbls(auto bclo_refs, auto bclo_tbl, auto m) {
  if (al_is_null(bclo_refs)) {
    return m;
  } else {
    const auto ent = xa_sb_get_val(al_head(bclo_refs), bclo_tbl);
    return xa_be_a64_add_bclo_flbls(
      al_tail(bclo_refs),
      bclo_tbl,
      al_if(al_is_pair(ent), [&]() { return xa_sb_put(al_head(ent), true, m); }, [&]() { return m; })
    );
  }
}

/// Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64.
[[nodiscard]] AlVal xa_be_a64_finish_elf_from_user_opts(auto u_chunks, auto top_chunks, auto cmod0c, auto uses_jit_p, auto bclo_refs0, auto rt_pr, auto top_fn, auto fn_lbl_map0) {
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto raw_p = (al_is_pair(rt_pr) && al_is_pair(al_tail(rt_pr)) && al_is_pair(al_tail(al_tail(rt_pr))));
  const auto rt_mod = al_if(al_truthy(raw_p), [&]() { return nullptr; }, [&]() { return al_head(rt_pr); });
  const auto rt_fn_lbl_map = al_if(al_truthy(raw_p), [&]() { return al_nth(int64_t{3}, rt_pr); }, [&]() { return al_tail(rt_pr); });
  const auto rt_mod_data = al_if(al_truthy(raw_p), [&]() { return al_head(rt_pr); }, [&]() { return xa_air_mod_data(rt_mod); });
  const auto rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, AlMap{});
  const auto cmod0p = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
  const auto rt_res = [&]() -> AlVal {
    if (al_truthy(raw_p)) {
      return xa_be_a64_compile_full_rt_packed(
        al_nth(int64_t{1}, rt_pr),
        al_nth(int64_t{2}, rt_pr),
        rt_fn_lbl_map,
        rt_dm,
        cmod0p
      );
    } else {
      return xa_be_a64_compile_mod_packed_par(
        xa_air_mod_funcs(rt_mod),
        rt_fn_lbl_map,
        rt_dm,
        cmod0p,
        nullptr,
        nullptr
      );
    }
  }();
  const auto rt_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(rt_res))) {
      throw std::runtime_error(al_str(al_tail(rt_res)));
    } else {
      return al_tail(rt_res);
    }
  }();
  const auto rt_chunks = al_nth(int64_t{0}, rt_pl);
  const auto cmod1 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, rt_pl));
  const auto ipr = xa_be_a64_init_program_ir(cmod1, top_fn, fn_lbl_map0);
  const auto modf = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data_pooled(modf), nullptr);
  const auto rt_names_m = al_if(((!al_truthy(uses_jit_p)) && al_truthy(raw_p)), [&]() { return xa_air_rt_rform_names_map(al_nth(int64_t{1}, rt_pr), AlMap{}); }, [&]() { return nullptr; });
  const auto cli_main_p = al_and(
    (!al_truthy(uses_jit_p)),
    [&]() -> AlVal {
      return xa_air_m4b_main_export_p(cmod0c);
    }
  );
  const auto rt_refs0 = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return nullptr;
    } else {
      [[maybe_unused]] const auto _x_th_1 = xa_be_a64_collect_chunks_rel_lbls(u_chunks, AlMap{});
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_collect_chunks_rel_lbls(top_chunks, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_collect_chunks_rel_lbls(rt_chunks, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_a64_collect_ref_lbls(init_ir, _x_th_3);
      return xa_be_a64_collect_udata_lbls(udata, _x_th_4);
    }
  }();
  const auto bclo_refs_f = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return al_map_keys(bclo_tbl);
    } else if (al_truthy(raw_p)) {
      return xa_be_a64_merge_bclos(
        bclo_refs0,
        xa_be_a64_merge_bclos(
          xa_be_a64_bclo_filter(al_map_keys(rt_refs0), bclo_tbl, nullptr),
          xa_air_rt_bclo_refs_from_fn_lists(nullptr, rt_mod_data, modf, bclo_tbl)
        )
      );
    } else {
      return xa_be_a64_merge_bclos(
        xa_be_a64_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c)),
        xa_air_rt_collect_bclo_refs(nullptr, modf)
      );
    }
  }();
  const auto rt_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_add_bclo_flbls(bclo_refs_f, bclo_tbl, rt_refs0); });
  const auto shani_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_sha256_blocks_shani", rt_refs); });
  const auto crc32c_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_crc32c_hw", rt_refs); });
  const auto gc_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_gc_entry", rt_refs),
        [&]() -> AlVal {
          return al_if(al_truthy(raw_p), [&]() { return xa_sb_has_p("rt_gc_run", rt_names_m); }, [&]() { return (!(al_is_null(xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_gc_run")))); });
        }
      );
    }
  );
  const auto try_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_b_xa_try", rt_refs),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_try_catch", rt_refs);
        }
      );
    }
  );
  const auto catch_p = al_and(
    (!al_truthy(try_p)),
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_catch_barrier", rt_refs),
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_unwind_return", rt_refs),
            [&]() -> AlVal {
              return xa_sb_has_p("rt_bad_ret", rt_refs);
            }
          );
        }
      );
    }
  );
  const auto clone_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_clone_thread", rt_refs); });
  const auto sblj_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        try_p,
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_sb_longjmp", rt_refs),
            [&]() -> AlVal {
              return xa_sb_has_p("rt_jit_invoke_tramp", rt_refs);
            }
          );
        }
      );
    }
  );
  const auto tguard_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_tail_guard", rt_refs),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_tail_guard_chk", rt_refs);
        }
      );
    }
  );
  const auto cvec_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_call_clo_vec", rt_refs); });
  const auto dd_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        al_if(al_truthy(raw_p), [&]() { return xa_sb_has_p("rt_b_cli_args", rt_names_m); }, [&]() { return (!(al_is_null(xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_b_cli_args")))); }),
        [&]() -> AlVal {
          return xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs_f);
        }
      );
    }
  );
  const auto tramp_only = xa_be_a64_trampoline_ir_shaken_ext(
    cli_main_p,
    dd_p,
    gc_p,
    try_p,
    catch_p,
    clone_p,
    sblj_p,
    uses_jit_p,
    tguard_p,
    cvec_p,
    shani_p,
    crc32c_p
  );
  const auto stub_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_a64_collect_ref_lbls(tramp_only, rt_refs); });
  const auto jit_stubs = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return nullptr;
    } else if (al_truthy(raw_p)) {
      return xa_be_a64_unused_jit_cli_stubs_live_m(rt_names_m, stub_refs);
    } else {
      return xa_be_a64_unused_jit_cli_stubs_live(rt_mod, stub_refs);
    }
  }();
  const auto pfx_ir = xa_append_fast(tramp_only, jit_stubs);
  const auto pfx_chunk = xa_be_a64_stream_finish_chunk(
    xa_be_a64_stream_add_fn_ir(
      pfx_ir,
      int64_t{0},
      xa_be_a64_stream_new(int64_t{0}, nullptr)
    )
  );
  const auto init_chunk = xa_be_a64_stream_finish_chunk(
    xa_be_a64_stream_add_fn_ir(
      init_ir,
      int64_t{0},
      xa_be_a64_stream_new(int64_t{0}, nullptr)
    )
  );
  const auto jit_syms = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      const auto rt_data0 = xa_be_a64_rt_data_for_opts(bclo_refs_f, nullptr);
      const auto def_lbls = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_put(AlMap{}, "xa_bss_base", true);
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_collect_sdefs_into(al_nth(int64_t{3}, pfx_chunk), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_collect_chunks_lbls(rt_chunks, _x_th_2);
        return xa_be_a64_collect_lbls_into(rt_data0, _x_th_3);
      }();
      return xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, nullptr);
    } else {
      return nullptr;
    }
  }();
  const auto code_chunks = al_cons(pfx_chunk, xa_append_fast(rt_chunks, xa_append_fast(u_chunks, al_cons(init_chunk, top_chunks))));
  const auto live_lbls = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_collect_chunks_rel_lbls(al_list(pfx_chunk, init_chunk), rt_refs); });
  const auto rt_data = xa_be_a64_rt_data_shaken(bclo_refs_f, jit_syms, live_lbls);
  const auto jit_note_p = al_and(
    uses_jit_p,
    [&]() -> AlVal {
      return xa_str_in_list_p("xa-jit-compile", xa_export_names_for(modf));
    }
  );
  return xa_dwarf_a64_link(modf, code_chunks, rt_data, udata, jit_note_p);
}

/// Link compiled user chunks into an AArch64 ELF64 binary with no separate post-init top chunks.
[[nodiscard]] AlVal xa_be_a64_finish_elf_from_user(auto u_chunks, auto cmod0c, auto uses_jit_p, auto bclo_refs0, auto rt_pr, auto top_fn, auto fn_lbl_map0) {
  return xa_be_a64_finish_elf_from_user_opts(
    u_chunks,
    nullptr,
    cmod0c,
    uses_jit_p,
    bclo_refs0,
    rt_pr,
    top_fn,
    fn_lbl_map0
  );
}

/// Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate.
[[nodiscard]] AlVal xa_be_a64_merge_top_fused(auto top_res, auto mpl, auto new_id) {
  if (al_is_null(top_res)) {
    return al_list(
      nullptr,
      al_nth(int64_t{1}, mpl),
      al_nth(int64_t{2}, mpl),
      al_nth(int64_t{3}, mpl),
      al_nth(int64_t{4}, mpl)
    );
  } else if (al_truthy(xa_air_err_p(top_res))) {
    throw std::runtime_error(al_str(al_tail(top_res)));
  } else {
    const auto cmod = al_nth(int64_t{1}, mpl);
    const auto m2 = xa_be_a64_par_merge_fused_res(
      std::vector<AlVal>{top_res},
      int64_t{0},
      int64_t{1},
      cmod,
      new_id,
      nullptr,
      al_reverse(al_nth(int64_t{2}, mpl)),
      al_nth(int64_t{3}, mpl),
      al_nth(int64_t{4}, mpl),
      xa_cmod_xcmsyms(cmod),
      xa_cmod_xcmsymord(cmod),
      xa_cmod_xcmstrs(cmod),
      xa_cmod_xcmstrord(cmod),
      xa_cmod_xcmbigs(cmod),
      xa_cmod_xcmbigord(cmod),
      xa_cmod_xcmquos(cmod),
      xa_cmod_xcmdata(cmod)
    );
    if (al_truthy(xa_air_err_p(m2))) {
      throw std::runtime_error(al_str(al_tail(m2)));
    } else {
      return al_tail(m2);
    }
  }
}

/// Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
/// returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
// local
[[nodiscard]] AlVal xa_be_a64_elf_rt_plan_ext(auto uses_jit_p, auto refs, auto u_all, auto roots, auto bclo_refs, auto cmod, auto cli_main_p, auto daemon_p) {
  if (al_truthy(uses_jit_p)) {
    return xa_air_rt_full_raw_and_lbl_map_for("aarch64");
  } else {
    const auto extra_roots = al_if(al_truthy(cli_main_p), [&]() { return roots; }, [&]() { return xa_air_m4b_unbacked_jit_roots(refs, bclo_refs, roots, true); });
    const auto all_zero_p = al_and(
      (!al_truthy(cli_main_p)),
      [&]() -> AlVal {
        return xa_air_m4b_exports_all_zero_p(cmod);
      }
    );
    const auto has_repl_p = al_and(
      (!al_truthy(cli_main_p)),
      [&]() -> AlVal {
        return xa_air_m4b_exports_has_repl_step_p(cmod);
      }
    );
    const auto alts = xa_air_rt_compact_elf_alts_ext(
      refs,
      u_all,
      extra_roots,
      daemon_p,
      cmod,
      cli_main_p,
      all_zero_p,
      has_repl_p
    );
    const auto link_mode = al_cons(al_sym("compact"), alts);
    const auto raw = xa_air_rt_shaken_raw_from_refs_opts("aarch64", refs, extra_roots, link_mode, nullptr);
    const auto names = xa_air_rt_rform_names_map(al_nth(int64_t{1}, raw), AlMap{});
    if (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", names)) &&
      (!(al_truthy(xa_sb_has_p("rt_sandbox_worker_main", names))))) {
      return xa_air_rt_shaken_raw_from_refs_opts(
        "aarch64",
        refs,
        al_cons("rt_sandbox_worker_main", extra_roots),
        link_mode,
        nullptr
      );
    } else {
      return raw;
    }
  }
}

/// Select the full raw runtime for JIT. Otherwise trim routines and data, preserving the diagnostics
/// of unbacked JIT calls and adding a worker entry only if its launching routine is reachable.
// local
[[nodiscard]] AlVal xa_be_a64_elf_rt_plan(auto uses_jit_p, auto refs, auto roots, auto bclo_refs, auto daemon_p) {
  return xa_be_a64_elf_rt_plan_ext(
    uses_jit_p,
    refs,
    nullptr,
    roots,
    bclo_refs,
    nullptr,
    nullptr,
    daemon_p
  );
}

/// End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
/// honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_build_elf_from_air_opts(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn) {
  return xa_be_a64_build_elf_from_cmod(
    xa_be_a64_cmod_with_dotprod(
      xa_be_a64_cmod_with_lse(
        xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, true),
        xa_be_a64_cli_lse_p()
      ),
      xa_be_a64_cli_dotprod_p()
    ),
    prof
  );
}

/// Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
/// fused parallel pipeline for >=64 definitions.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_build_elf_from_cmod(auto cmod, auto prof) {
  return xa_be_a64_build_elf_from_cmod_tgt(xa_be_a64_cmod_with_tgt(cmod), prof);
}

/// `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
/// the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
[[nodiscard]] AlVal xa_be_a64_cmod_with_tgt(auto cmod) {
  const auto mo = xa_cmod_mt_opts(cmod);
  if (al_is_pair(mo) && (!(al_is_null(al_nth(int64_t{0}, mo))))) {
    return cmod;
  } else {
    return xa_cmod_set_cflags(
      cmod,
      xa_cflags_with_mt(
        xa_cmod_cflags(cmod),
        al_cons(xa_tgt_lookup("aarch64-linux"), al_if(al_is_pair(mo), [&]() { return al_tail(mo); }, [&]() { return al_list(nullptr, nullptr, "", int64_t{0}, int64_t{0}); }))
      )
    );
  }
}

/// Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_build_elf_from_cmod_tgt(auto cmod0, auto prof) {
  const auto verify_ir = xa_cli_verify_ir_p();
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod0)), xa_list_len(xa_cmod_xcmtops(cmod0)));
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto sb = xa_cmod_sandbox_p(cmod0);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  if ((!(al_eq(prof, al_sym("o0")))) &&
    al_is_null(verify_ir) &&
    al_is_null(sb) &&
    (n_f0 >= int64_t{64}) &&
    al_is_null(xa_air_wproof_module_proposals_p(cmod0))) {
    const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      const auto fn_lbl_mapp = xa_air_add_scan_def_lbls(sr, fn_lbl_map0);
      const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
      const auto d_sp = xa_air_split_top_defs(al_nth(int64_t{1}, al_tail(sr)), top_fn, nullptr, nullptr);
      const auto defs = al_head(d_sp);
      const auto top_defs = al_tail(d_sp);
      const auto n_defs = xa_list_len(defs);
      const auto nworkers = ((n_f0 >= int64_t{160}) ? int64_t{8} : int64_t{4});
      const auto qd = al_div(n_defs, nworkers);
      const auto rd = al_mod(n_defs, nworkers);
      const auto cmodp = xa_par_preintern_loop(
        xa_cmod_xcmtops(cmod0),
        xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
      );
      const auto cmodw = xa_be_a64_cmod_chunk_init(cmodp, int64_t{0});
      const auto id0 = xa_cmod_xcmid(cmodp);
      const auto sv_m = xa_be_a64_compute_ast_sv_lbls(defs, fn_sigs, fn_lbl_mapp);
      const auto tasks = xa_be_a64_split_fused_chunks_loop(
        defs,
        int64_t{0},
        nworkers,
        qd,
        rd,
        id0,
        cmodw,
        fn_sigs,
        fn_lbl_mapp,
        top_fn,
        prof,
        sv_m,
        nullptr
      );
      const auto res_vec = al_pmap(xa_be_a64_par_fused_chunk, tasks);
      const auto top_res = [&]() -> AlVal {
        if (al_is_null(top_defs)) {
          return nullptr;
        } else {
          return xa_be_a64_par_fused_chunk(
            al_list(
              nworkers,
              (id0 + ((nworkers + int64_t{1}) * int64_t{10000000})),
              ((nworkers + int64_t{1}) * int64_t{1000000}),
              top_defs,
              cmodw,
              fn_sigs,
              fn_lbl_mapp,
              top_fn,
              prof,
              sv_m
            )
          );
        }
      }();
      const auto new_id = (id0 + ((nworkers + int64_t{2}) * int64_t{10000000}));
      const auto mres = xa_be_a64_par_merge_fused_res(
        res_vec,
        int64_t{0},
        nworkers,
        cmodp,
        new_id,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        xa_cmod_xcmsyms(cmodp),
        xa_cmod_xcmsymord(cmodp),
        xa_cmod_xcmstrs(cmodp),
        xa_cmod_xcmstrord(cmodp),
        xa_cmod_xcmbigs(cmodp),
        xa_cmod_xcmbigord(cmodp),
        xa_cmod_xcmquos(cmodp),
        xa_cmod_xcmdata(cmodp)
      );
      const auto mpl0 = [&]() -> AlVal {
        if (al_truthy(xa_air_err_p(mres))) {
          throw std::runtime_error(al_str(al_tail(mres)));
        } else {
          return al_tail(mres);
        }
      }();
      const auto mpl = xa_be_a64_merge_top_fused(top_res, mpl0, new_id);
      const auto u_chunks = al_nth(int64_t{0}, mpl0);
      const auto top_chunks = al_nth(int64_t{0}, mpl);
      const auto cmod0c = al_nth(int64_t{1}, mpl);
      const auto u_refs = al_nth(int64_t{2}, mpl);
      const auto bclo_refs0 = al_nth(int64_t{3}, mpl);
      const auto uses_jit_p = al_nth(int64_t{4}, mpl);
      const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, nullptr);
      const auto cli_main_p = xa_air_m4b_main_export_p(cmod0c);
      const auto er_pr = xa_be_a64_extra_roots_compact(
        cmod0c,
        u_refs,
        bclo_refs0,
        bclo_flbls,
        uses_jit_p,
        cli_main_p
      );
      const auto rt_pr = xa_be_a64_elf_rt_plan_ext(
        uses_jit_p,
        u_refs,
        al_tail(er_pr),
        al_head(er_pr),
        bclo_refs0,
        cmod0c,
        cli_main_p,
        xa_air_m4b_daemon_export_p(cmod0c)
      );
      return xa_be_a64_finish_elf_from_user_opts(
        u_chunks,
        top_chunks,
        cmod0c,
        uses_jit_p,
        bclo_refs0,
        rt_pr,
        top_fn,
        fn_lbl_mapp
      );
    }
  } else {
    const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
    const auto hmod0 = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(lr))) {
        throw std::runtime_error(al_str(al_tail(lr)));
      } else {
        return al_tail(lr);
      }
    }();
    const auto hmod = xa_obj_add_fn_attr_mod(hmod0, "tgt-a64");
    const auto mod_data = xa_air_mod_data(hmod);
    const auto data_map = xa_be_a64_build_data_map_loop(mod_data, AlMap{});
    const auto o0_p = al_eq(prof, al_sym("o0"));
    const auto prof_real = al_if(al_truthy(o0_p), [&]() { return nullptr; }, [&]() { return prof; });
    const auto no_inl = al_or(
      o0_p,
      [&]() -> AlVal {
        return ((!al_is_null(prof_real)) || (!al_is_null(xa_cmod_trace_fn(cmod0))));
      }
    );
    const auto lmod = xa_air_opt_compile_hmod_opts(o0_p, hmod, no_inl);
    [[maybe_unused]] const auto _verify = al_if(al_truthy(verify_ir), [&]() { return xa_air_m4b_verify_user(lmod); }, [&]() { return true; });
    const auto lfuncs0 = xa_air_mod_funcs(lmod);
    const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, int64_t{0});
    const auto lam_dacc = xa_air_emit_lam_clos_loop(
      lfuncs0,
      fn_lbl_map,
      top_fn,
      xa_cmod_xcmfuns(cmod0),
      xa_cmod_xcmdata(cmod0)
    );
    const auto cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc);
    const auto cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b);
    const auto lfuncs = al_if(al_is_null(prof_real), [&]() { return lfuncs0; }, [&]() { return xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0p), top_fn, nullptr); });
    const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), nullptr, nullptr);
    const auto u_nhr = xa_be_a64_user_nhr_fns(al_head(f_sp), cmod0p);
    const auto u_res = xa_be_a64_compile_mod_packed_par_nhr(
      al_head(f_sp),
      fn_lbl_map,
      data_map,
      cmod0p,
      nullptr,
      verify_ir,
      u_nhr
    );
    const auto u_pl = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(u_res))) {
        throw std::runtime_error(al_str(al_tail(u_res)));
      } else {
        return al_tail(u_res);
      }
    }();
    const auto u_chunks = al_nth(int64_t{0}, u_pl);
    const auto cmod0c1 = al_nth(int64_t{1}, u_pl);
    const auto t_res = [&]() -> AlVal {
      if (al_is_null(al_tail(f_sp))) {
        return xa_air_ok(al_list(nullptr, cmod0c1));
      } else {
        return xa_be_a64_compile_mod_packed_par_nhr(
          al_tail(f_sp),
          fn_lbl_map,
          data_map,
          cmod0c1,
          nullptr,
          verify_ir,
          u_nhr
        );
      }
    }();
    const auto t_pl = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(t_res))) {
        throw std::runtime_error(al_str(al_tail(t_res)));
      } else {
        return al_tail(t_res);
      }
    }();
    const auto top_chunks = al_nth(int64_t{0}, t_pl);
    const auto cmod0c = al_nth(int64_t{1}, t_pl);
    const auto bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0c);
    const auto refs = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), nullptr);
    const auto uses_jit_p = al_or(
      xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
      [&]() -> AlVal {
        return al_or(
          xa_air_m4b_any_full_runtime_ref_p(refs),
          [&]() -> AlVal {
            return xa_air_m4b_any_full_runtime_ref_p(bclo_refs0);
          }
        );
      }
    );
    const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, nullptr);
    const auto cli_main_p = xa_air_m4b_main_export_p(cmod0c);
    const auto er_pr = xa_be_a64_extra_roots_compact(
      cmod0c,
      refs,
      bclo_refs0,
      bclo_flbls,
      uses_jit_p,
      cli_main_p
    );
    const auto rt_pr = xa_be_a64_elf_rt_plan_ext(
      uses_jit_p,
      refs,
      al_tail(er_pr),
      al_head(er_pr),
      bclo_refs0,
      cmod0c,
      cli_main_p,
      xa_air_m4b_daemon_export_p(cmod0c)
    );
    return xa_be_a64_finish_elf_from_user_opts(
      u_chunks,
      top_chunks,
      cmod0c,
      uses_jit_p,
      bclo_refs0,
      rt_pr,
      top_fn,
      fn_lbl_map
    );
  }
}

/// Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_build_elf_from_air(auto forms, auto caps_str, auto shk, auto pure, auto o2) {
  return xa_be_a64_build_elf_from_air_opts(
    forms,
    caps_str,
    shk,
    nullptr,
    pure,
    o2,
    nullptr,
    nullptr
  );
}

/// Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_compile_elf_packed(auto forms) {
  return xa_be_a64_build_elf_from_air(forms, "all", true, true, nullptr);
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
/// stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_compile_elf_eval(auto forms) {
  const auto tc_mode = [&]() -> AlVal {
    if (al_truthy(xa_cli_no_typecheck_p())) {
      return true;
    } else if (al_truthy(xa_cli_strict_types_p())) {
      return al_sym("strict");
    } else {
      return nullptr;
    }
  }();
  return xa_be_a64_build_elf_from_cmod(
    xa_be_a64_cmod_with_dotprod(
      xa_be_a64_cmod_with_lse(
        xa_air_prep_cmod_core(
          forms,
          "all",
          true,
          nullptr,
          true,
          nullptr,
          nullptr,
          nullptr,
          true,
          tc_mode,
          nullptr,
          true,
          nullptr
        ),
        xa_be_a64_cli_lse_p()
      ),
      xa_be_a64_cli_dotprod_p()
    ),
    nullptr
  );
}

/// Read an `.aln` source file, compile it to a standalone Linux AArch64 ELF64 binary, and write it to disk.
// effects: (!jit !fs !io !try)
[[nodiscard]] AlVal xa_be_a64_compile_to_elf_file(auto aln_path, auto out_elf_path) {
  const auto src = al_read_file(aln_path);
  const auto forms = xa_std_parse_lisp(src);
  const auto packed = xa_be_a64_build_elf_from_air(forms, "all", true, true, nullptr);
  return xa_write_elf_raw(out_elf_path, packed);
}

/// Build a fast lookup map from host runtime symbol names to absolute 64-bit addresses for JIT linking.
[[nodiscard]] AlVal xa_be_a64_jit_ext_tbl(auto symalist, auto tbl) {
  if (al_is_null(symalist)) {
    return tbl;
  } else {
    const auto ent = al_head(symalist);
    return xa_be_a64_jit_ext_tbl(al_tail(symalist), al_put(tbl, al_head(ent), al_tail(ent)));
  }
}

/// Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved.
[[nodiscard]] AlVal xa_be_a64_jit_lookup_ext(auto sym, auto ext_tbl) {
  const auto hit = al_get(ext_tbl, sym);
  if (al_is_null(hit)) {
    throw std::runtime_error(al_str(al_cat("Unknown AArch64 JIT symbol: ", al_str(sym))));
  } else {
    return hit;
  }
}

/// Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`.
[[nodiscard]] AlVal xa_be_a64_jit_emit_mov64_onto(auto rd, auto addr, auto acc) {
  const auto w0 = (addr & int64_t{65535});
  const auto w1 = (al_shr(addr, int64_t{16}) & int64_t{65535});
  const auto w2 = (al_shr(addr, int64_t{32}) & int64_t{65535});
  const auto w3 = (al_shr(addr, int64_t{48}) & int64_t{65535});
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), rd, w0, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movk"), rd, w1, int64_t{1}), _x_th_2);
    return al_cons(al_list(al_sym("movk"), rd, w2, int64_t{2}), _x_th_3);
  }();
  if (w3 == int64_t{0}) {
    return a1;
  } else {
    return al_cons(al_list(al_sym("movk"), rd, w3, int64_t{3}), a1);
  }
}

/// Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches.
[[nodiscard]] AlVal xa_be_a64_jit_add_veneer(auto sym, auto ext_tbl, auto next_id, auto ven_map, auto ven_rev) {
  const auto hit = al_get(ven_map, sym);
  if (!al_is_null(hit)) {
    return al_list(hit, next_id, ven_map, ven_rev);
  } else {
    const auto addr = xa_be_a64_jit_lookup_ext(sym, ext_tbl);
    const auto vlbl = al_cat(".Ljit_ven_", al_str(next_id));
    const auto vforms = xa_be_a64_jit_emit_mov64_onto(int64_t{16}, addr, al_list(al_list(al_sym("lbl"), vlbl)));
    const auto vforms2 = al_cons(al_list(al_sym("br"), int64_t{16}), vforms);
    return al_list(
      vlbl,
      al_fx_add(next_id, int64_t{1}),
      al_put(ven_map, sym, vlbl),
      xa_append_fast(vforms2, ven_rev)
    );
  }
}

/// Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads.
[[nodiscard]] AlVal xa_be_a64_jit_rewrite_code(auto forms, auto local_lbls, auto ext_tbl, auto next_id, auto ven_map, auto ven_rev, auto acc) {
  if (al_is_null(forms)) {
    return xa_append_fast(al_reverse(acc), al_reverse(ven_rev));
  } else {
    const auto ins = al_head(forms);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("bl")) || al_eq(op, al_sym("b"))) &&
      (!(al_has(local_lbls, al_nth(int64_t{1}, ins))))) {
      const auto vr = xa_be_a64_jit_add_veneer(al_nth(int64_t{1}, ins), ext_tbl, next_id, ven_map, ven_rev);
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        al_nth(int64_t{1}, vr),
        al_nth(int64_t{2}, vr),
        al_nth(int64_t{3}, vr),
        al_cons(al_list(op, al_nth(int64_t{0}, vr)), acc)
      );
    } else if ((al_eq(op, al_sym("bcond")) ||
        al_eq(op, al_sym("bcond-far")) ||
        al_eq(op, al_sym("cbz")) ||
        al_eq(op, al_sym("cbnz")) ||
        al_eq(op, al_sym("cbz-far")) ||
        al_eq(op, al_sym("cbnz-far"))) &&
      (!(al_has(local_lbls, al_nth(int64_t{2}, ins))))) {
      const auto vr = xa_be_a64_jit_add_veneer(al_nth(int64_t{2}, ins), ext_tbl, next_id, ven_map, ven_rev);
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        al_nth(int64_t{1}, vr),
        al_nth(int64_t{2}, vr),
        al_nth(int64_t{3}, vr),
        al_cons(al_list(op, al_nth(int64_t{1}, ins), al_nth(int64_t{0}, vr)), acc)
      );
    } else if ((al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbnz")) ||
        al_eq(op, al_sym("tbz-far")) ||
        al_eq(op, al_sym("tbnz-far"))) &&
      (!(al_has(local_lbls, al_nth(int64_t{3}, ins))))) {
      const auto vr = xa_be_a64_jit_add_veneer(al_nth(int64_t{3}, ins), ext_tbl, next_id, ven_map, ven_rev);
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        al_nth(int64_t{1}, vr),
        al_nth(int64_t{2}, vr),
        al_nth(int64_t{3}, vr),
        al_cons(al_list(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), al_nth(int64_t{0}, vr)), acc)
      );
    } else if (al_eq(op, al_sym("adr-lbl")) && (!(al_has(local_lbls, al_nth(int64_t{2}, ins))))) {
      const auto addr = xa_be_a64_jit_lookup_ext(al_nth(int64_t{2}, ins), ext_tbl);
      const auto acc1 = xa_be_a64_jit_emit_mov64_onto(al_nth(int64_t{1}, ins), addr, acc);
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        next_id,
        ven_map,
        ven_rev,
        acc1
      );
    } else if (al_eq(op, al_sym("adr-lbl-add")) && (!(al_has(local_lbls, al_nth(int64_t{2}, ins))))) {
      const auto addr = (xa_be_a64_jit_lookup_ext(al_nth(int64_t{2}, ins), ext_tbl) + al_nth(int64_t{3}, ins));
      const auto acc1 = xa_be_a64_jit_emit_mov64_onto(al_nth(int64_t{1}, ins), addr, acc);
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        next_id,
        ven_map,
        ven_rev,
        acc1
      );
    } else if (al_eq(op, al_sym("adr-ldr-x")) && (!(al_has(local_lbls, al_nth(int64_t{2}, ins))))) {
      const auto rt = al_nth(int64_t{1}, ins);
      const auto addr = xa_be_a64_jit_lookup_ext(al_nth(int64_t{2}, ins), ext_tbl);
      const auto acc1 = al_cons(al_list(al_sym("ldr-x"), rt, rt, int64_t{0}), xa_be_a64_jit_emit_mov64_onto(rt, addr, acc));
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        next_id,
        ven_map,
        ven_rev,
        acc1
      );
    } else if (al_eq(op, al_sym("adr-str-x")) && (!(al_has(local_lbls, al_nth(int64_t{3}, ins))))) {
      const auto rt = al_nth(int64_t{1}, ins);
      const auto rd = al_nth(int64_t{2}, ins);
      const auto addr = xa_be_a64_jit_lookup_ext(al_nth(int64_t{3}, ins), ext_tbl);
      const auto acc1 = al_cons(al_list(al_sym("str-x"), rt, rd, int64_t{0}), xa_be_a64_jit_emit_mov64_onto(rd, addr, acc));
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        next_id,
        ven_map,
        ven_rev,
        acc1
      );
    } else {
      return xa_be_a64_jit_rewrite_code(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        next_id,
        ven_map,
        ven_rev,
        al_cons(ins, acc)
      );
    }
  }
}

/// Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses.
[[nodiscard]] AlVal xa_be_a64_jit_rewrite_data(auto forms, auto local_lbls, auto ext_tbl, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    if ((al_eq(op, al_sym("addr")) || al_eq(op, al_sym("u64-lbl"))) &&
      (!(al_has(local_lbls, al_nth(int64_t{1}, form))))) {
      const auto addr = xa_be_a64_jit_lookup_ext(al_nth(int64_t{1}, form), ext_tbl);
      const auto addend = al_if((xa_list_len(form) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return int64_t{0}; });
      return xa_be_a64_jit_rewrite_data(
        al_tail(forms),
        local_lbls,
        ext_tbl,
        al_cons(al_list(al_sym("u64"), (addr + addend)), acc)
      );
    } else {
      return xa_be_a64_jit_rewrite_data(al_tail(forms), local_lbls, ext_tbl, al_cons(form, acc));
    }
  }
}

/// Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
/// (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
[[nodiscard]] AlVal xa_be_a64_emit_jit(auto code_forms, auto data_forms, auto ext_tbl, auto jitvbase) {
  const auto local_lbls = xa_be_a64_collect_lbls_into(
    data_forms,
    xa_be_a64_collect_lbls_into(code_forms, AlMap{})
  );
  const auto code_forms2 = xa_be_a64_jit_rewrite_code(
    code_forms,
    local_lbls,
    ext_tbl,
    int64_t{0},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto data_forms2 = xa_be_a64_jit_rewrite_data(data_forms, local_lbls, ext_tbl, nullptr);
  const auto cinfo = xa_be_a64_layout_code_fixpoint(code_forms2, int64_t{0}, jitvbase);
  const auto codeend = al_nth(int64_t{0}, cinfo);
  const auto tbl1 = al_nth(int64_t{1}, cinfo);
  const auto wcode = al_nth(int64_t{2}, cinfo);
  const auto dataoff = xa_be_a64_align_up(codeend, int64_t{65536});
  const auto datavaddr = (jitvbase + dataoff);
  const auto dlay = xa_be_a64_layout_loop(data_forms2, int64_t{0}, datavaddr, nullptr, tbl1);
  const auto datasz = al_head(dlay);
  const auto tbl2 = al_tail(dlay);
  const auto initaddr = xa_be_a64_lookup_lbl("xa_init_program", tbl2, true);
  const auto expaddr = xa_be_a64_lookup_lbl("xa_exports_table", tbl2, nullptr);
  const auto gsaddr = xa_be_a64_lookup_lbl("xa_user_globals_start", tbl2, nullptr);
  const auto geaddr = xa_be_a64_lookup_lbl("xa_user_globals_end", tbl2, nullptr);
  const auto r1 = xa_be_a64_encode_loop(wcode, int64_t{0}, jitvbase, tbl2, nullptr);
  const auto padlen = (dataoff - codeend);
  const auto r2 = xa_push_zeros_raw(padlen, r1);
  const auto r3 = xa_be_a64_encode_loop_ex(data_forms2, int64_t{0}, datavaddr, tbl2, nullptr, r2);
  const auto chunks = al_reverse(r3);
  const auto totbytes = (dataoff + datasz);
  return al_list(totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks);
}

/// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
/// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
[[nodiscard]] AlVal xa_be_a64_data_quote(auto kind, auto lbl, auto payload, auto cm) {
  if (al_equal(kind, "vec") ||
    (al_equal(kind, "f64") &&
      al_is_f64(payload) &&
      al_is_null(xa_be_a64_float_special_bits(al_str(payload))))) {
    const auto hit = xa_cmod_quote_lbl_get(lbl, payload, cm);
    if (al_is_null(hit)) {
      return xa_cmod_add_quote_lbl(lbl, payload, xa_be_a64_norm_qval(payload), cm);
    } else {
      return al_cons(hit, cm);
    }
  } else {
    return xa_cmod_add_quote(xa_be_a64_norm_qval(payload), cm);
  }
}

/// Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image.
[[nodiscard]] AlVal xa_be_a64_compile_jit_from_cmod(auto cmod0, auto symalist, auto jitvbase) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("jit", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_be_a64_build_data_map_loop(mod_data, AlMap{});
  const auto sb = xa_cmod_sandbox_p(cmod0);
  const auto lmod = al_if(al_truthy(sb), [&]() { return xa_air_opt_verify_hmod(true, hmod); }, [&]() { return xa_air_opt_compile_hmod(nullptr, hmod); });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto lam_dacc = xa_air_emit_lam_clos_loop(
    lfuncs,
    fn_lbl_map,
    top_fn,
    xa_cmod_xcmfuns(cmod0),
    xa_cmod_xcmdata(cmod0)
  );
  const auto cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc);
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), nullptr, nullptr);
  const auto u_res = [&]() -> AlVal {
    if (al_truthy(sb)) {
      return xa_be_a64_compile_mod_loop_opts(
        al_head(f_sp),
        fn_lbl_map,
        data_map,
        cmod0b,
        nullptr,
        true,
        nullptr
      );
    } else {
      return xa_be_a64_compile_mod_par(al_head(f_sp), fn_lbl_map, data_map, cmod0b, nullptr, nullptr);
    }
  }();
  const auto u_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(u_res))) {
      throw std::runtime_error(al_str(al_tail(u_res)));
    } else {
      return al_tail(u_res);
    }
  }();
  const auto u_irs = al_nth(int64_t{0}, u_pl);
  const auto cmod0c1 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, u_pl));
  const auto t_res = [&]() -> AlVal {
    if (al_is_null(al_tail(f_sp))) {
      return xa_air_ok(al_list(nullptr, cmod0c1));
    } else if (al_truthy(sb)) {
      return xa_be_a64_compile_mod_loop_opts(
        al_tail(f_sp),
        fn_lbl_map,
        data_map,
        cmod0c1,
        nullptr,
        true,
        nullptr
      );
    } else {
      return xa_be_a64_compile_mod_par(
        al_tail(f_sp),
        fn_lbl_map,
        data_map,
        cmod0c1,
        nullptr,
        nullptr
      );
    }
  }();
  const auto t_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(t_res))) {
      throw std::runtime_error(al_str(al_tail(t_res)));
    } else {
      return al_tail(t_res);
    }
  }();
  const auto top_irs = al_nth(int64_t{0}, t_pl);
  const auto cmod0c = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, t_pl));
  const auto ipr = xa_be_a64_init_program_ir_as("xa_init_program", nullptr, cmod0c, top_fn, fn_lbl_map);
  const auto modf = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto code_forms = al_reverse(xa_be_a64_flatten_irs(
    top_irs,
    xa_rev_prepend(init_ir, xa_be_a64_flatten_irs(u_irs, nullptr))
  ));
  const auto udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), nullptr);
  const auto ext_tbl = xa_be_a64_jit_ext_tbl(symalist, AlMap{});
  return xa_be_a64_emit_jit(code_forms, udata, ext_tbl, jitvbase);
}

/// Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
/// The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_a64_compile_jit(auto forms, auto symalist, auto jitvbase) {
  const auto upm = xa_expand_user_macros_pm(forms, nullptr, nullptr);
  const auto uforms = al_head(upm);
  const auto mforms = xa_mod_localize_gen_privs(
    xa_prep_forms_with(
      uforms,
      al_or(
        xa_forms_use_std_p(al_list(uforms)),
        [&]() -> AlVal {
          return xa_air_rest_apply_plp_p(uforms);
        }
      )
    ),
    al_tail(upm)
  );
  const auto no_tc = xa_cli_no_typecheck_p();
  const auto strict_tc = xa_cli_strict_types_p();
  const auto mod0a = xa_cmod_new();
  const auto mod0 = [&]() -> AlVal {
    if (al_truthy(no_tc) || al_truthy(strict_tc)) {
      return xa_cmod_set_o2(
        mod0a,
        al_list(nullptr, nullptr, nullptr, xa_cflags_with_tc(nullptr, no_tc, strict_tc))
      );
    } else {
      return mod0a;
    }
  }();
  const auto mod1r = xa_scan_top_loop_pre(mforms, mod0);
  [[maybe_unused]] const auto _ffi = xa_ffi_validate_mod(mod1r);
  const auto mod1 = xa_rstl_lower_cmod(mod1r);
  const auto mod1s = xa_shake_mod(
    xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), nullptr)),
    nullptr
  );
  const auto mod1f = xa_infer_fixparams(mod1s);
  const auto mod1ty = xa_infer_types_mod(mod1f);
  return xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase);
}

/// Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
/// Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
/// expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
/// calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
// effects: !io
[[nodiscard]] AlVal xa_be_a64_compile_jit_sandbox(auto forms0, auto symalist, auto jitvbase, auto caps) {
  const auto forms = xa_norm_vec_lits(forms0);
  const auto mscratch = xa_macro_scratch_caps_p(caps);
  [[maybe_unused]] const auto _dchk = al_if(al_truthy(mscratch), [&]() { return true; }, [&]() { return xa_sbx_check_depth(forms); });
  [[maybe_unused]] const auto _chk = xa_check_no_internal_ops(forms);
  [[maybe_unused]] const auto _pchk = xa_check_pure_syntax(forms);
  [[maybe_unused]] const auto _sbok = al_if(al_truthy(mscratch), [&]() { return true; }, [&]() { return xa_sb_validate_ast(forms); });
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
  const auto mforms = al_if(al_truthy(xa_mod_has_forms_p(forms)), [&]() { return xa_expand_modules(forms); }, [&]() { return forms; });
  [[maybe_unused]] const auto _nomac = [&]() -> AlVal {
    if (al_truthy(xa_umac_has_defmacro_p(mforms))) {
      throw std::runtime_error(al_str("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first"));
    } else {
      return true;
    }
  }();
  const auto expanded = xa_expand_macros_lim(mforms, (al_truthy(mscratch) ? int64_t{0} : int64_t{20000}));
  [[maybe_unused]] const auto _dchk2 = al_if(al_truthy(mscratch), [&]() { return true; }, [&]() { return xa_sbx_check_depth(expanded); });
  [[maybe_unused]] const auto _nstd = xa_sb_check_no_std_redef(expanded);
  const auto snames = xa_prep_shadow_names(expanded, nullptr);
  const auto uforms = al_if((al_truthy(mscratch) && (!al_is_null(snames))), [&]() { return xa_umac_shield_forms(expanded, snames); }, [&]() { return expanded; });
  const auto stdforms = xa_prep_std_forms_sn(snames);
  const auto pforms = xa_append_fast(stdforms, uforms);
  const auto cspec = xa_sandbox_caps_spec(caps);
  const auto cf = xa_cflags_with_tc(
    al_list(nullptr, cspec, true),
    xa_cli_no_typecheck_direct_p(),
    xa_cli_strict_types_direct_p()
  );
  const auto mod0a = xa_cmod_new();
  const auto mod0 = xa_cmod_with_v(
    mod0a,
    al_put(al_put(al_tail(al_tail(al_tail(mod0a))), int64_t{20}, true), int64_t{21}, al_list(nullptr, nullptr, nullptr, cf))
  );
  const auto mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), true));
  const auto mod1s = al_if(al_truthy(mscratch), [&]() { return xa_umac_scratch_shake(mod1u, uforms, stdforms); }, [&]() { return xa_shake_mod(mod1u, nullptr); });
  const auto mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, true));
  const auto mod1f = xa_infer_fixparams(mod1c);
  const auto mod1ty = xa_infer_types_mod(mod1f);
  return xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase);
}

/// Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
/// so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
[[nodiscard]] AlVal xa_be_a64_xao_widen_ext_bcond(auto forms, auto local_lbls, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(forms);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("adr-lbl-add"))) {
      return xa_be_a64_xao_widen_ext_bcond(
        al_tail(forms),
        local_lbls,
        al_cons(al_list(
          al_sym("add-i"),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{3}, ins)
        ), al_cons(al_list(al_sym("adr-lbl"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc))
      );
    } else if (al_eq(op, al_sym("adr-ldr-x"))) {
      return xa_be_a64_xao_widen_ext_bcond(
        al_tail(forms),
        local_lbls,
        al_cons(al_list(al_sym("ldr-x"), al_nth(int64_t{1}, ins), al_nth(int64_t{1}, ins), int64_t{0}), al_cons(al_list(al_sym("adr-lbl"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc))
      );
    } else if (al_eq(op, al_sym("adr-str-x"))) {
      return xa_be_a64_xao_widen_ext_bcond(
        al_tail(forms),
        local_lbls,
        al_cons(al_list(al_sym("str-x"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{0}), al_cons(al_list(al_sym("adr-lbl"), al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), acc))
      );
    } else {
      const auto nins = [&]() -> AlVal {
        if ((al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
          (!(al_has(local_lbls, al_nth(int64_t{2}, ins))))) {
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
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins)
          );
        } else if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
          (!(al_has(local_lbls, al_nth(int64_t{3}, ins))))) {
          return al_list(
            (al_eq(op, al_sym("tbz")) ? al_sym("tbz-far") : al_sym("tbnz-far")),
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins)
          );
        } else {
          return ins;
        }
      }();
      return xa_be_a64_xao_widen_ext_bcond(al_tail(forms), local_lbls, al_cons(nins, acc));
    }
  }
}

/// Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_bcond_far(auto cc, auto sym, auto pos, auto tbl, auto chs, auto rels) {
  if (al_has(tbl, sym)) {
    const auto ws = xa_be_a64_bcond_far_words(cc, sym, pos, tbl);
    return al_list(al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), chs)), rels);
  } else {
    const auto c = xa_be_a64_cc_code(cc);
    if (c >= int64_t{14}) {
      return al_list(
        al_cons(xa_pk_u32(int64_t{3573751839LL}), al_cons(xa_pk_u32(int64_t{335544320}), chs)),
        al_cons(al_list("TEXT_REL_A64_JUMP26", pos, sym), rels)
      );
    } else {
      const auto inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
      const auto w0 = xa_be_a64_u32((int64_t{1409286144} | (al_shl(int64_t{2}, int64_t{5}) | inv)));
      return al_list(
        al_cons(xa_pk_u32(int64_t{335544320}), al_cons(xa_pk_u32(w0), chs)),
        al_cons(al_list("TEXT_REL_A64_JUMP26", (pos + int64_t{4}), sym), rels)
      );
    }
  }
}

/// Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_cbz_far(auto is_nz, auto rt, auto sym, auto pos, auto tbl, auto chs, auto rels) {
  if (al_has(tbl, sym)) {
    const auto ws = xa_be_a64_cbz_far_words(is_nz, rt, sym, pos, tbl);
    return al_list(al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), chs)), rels);
  } else {
    const auto inv_base = (al_truthy(is_nz) ? int64_t{3019898880LL} : int64_t{3036676096LL});
    const auto r = xa_be_a64_chk_reg31(rt, "cbz rt");
    const auto w0 = xa_be_a64_u32((inv_base | (al_shl(int64_t{2}, int64_t{5}) | r)));
    return al_list(
      al_cons(xa_pk_u32(int64_t{335544320}), al_cons(xa_pk_u32(w0), chs)),
      al_cons(al_list("TEXT_REL_A64_JUMP26", (pos + int64_t{4}), sym), rels)
    );
  }
}

/// Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_tbz_far(auto is_nz, auto rt, auto bit, auto sym, auto pos, auto tbl, auto chs, auto rels) {
  if (al_has(tbl, sym)) {
    const auto ws = xa_be_a64_tbz_far_words(is_nz, rt, bit, sym, pos, tbl);
    return al_list(al_cons(xa_pk_u32(al_tail(ws)), al_cons(xa_pk_u32(al_head(ws)), chs)), rels);
  } else {
    const auto inv_base = (al_truthy(is_nz) ? int64_t{905969664} : int64_t{922746880});
    const auto b = xa_be_a64_chk_u(bit, int64_t{63}, "tbz bit");
    const auto b5 = al_shr(b, int64_t{5});
    const auto b40 = (b & int64_t{31});
    const auto r = xa_be_a64_chk_reg31(rt, "tbz rt");
    const auto w0 = xa_be_a64_u32((inv_base | (al_shl(b5, int64_t{31}) | (al_shl(b40, int64_t{19}) | (al_shl(int64_t{2}, int64_t{5}) | r)))));
    return al_list(
      al_cons(xa_pk_u32(int64_t{335544320}), al_cons(xa_pk_u32(w0), chs)),
      al_cons(al_list("TEXT_REL_A64_JUMP26", (pos + int64_t{4}), sym), rels)
    );
  }
}

/// Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_loop(auto forms, auto pos, auto tbl, auto chs, auto defs, auto rels) {
  if (al_is_null(forms)) {
    return al_list(pos, al_reverse(chs), al_reverse(defs), al_reverse(rels));
  } else {
    const auto ins = al_head(forms);
    const auto op = al_head(ins);
    const auto rem = al_tail(forms);
    if (al_eq(op, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, ins);
      return xa_be_a64_enc_text_xao_loop(
        rem,
        pos,
        tbl,
        chs,
        al_if(al_is_str(nm), [&]() { return al_cons(al_cons(nm, pos), defs); }, [&]() { return defs; }),
        rels
      );
    } else if (al_eq(op, al_sym("bl")) && (!(al_has(tbl, al_nth(int64_t{1}, ins))))) {
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{4}),
        tbl,
        al_cons(xa_pk_u32(int64_t{2483027968LL}), chs),
        defs,
        al_cons(al_list("TEXT_REL_A64_CALL26", pos, al_nth(int64_t{1}, ins)), rels)
      );
    } else if (al_eq(op, al_sym("b")) && (!(al_has(tbl, al_nth(int64_t{1}, ins))))) {
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{4}),
        tbl,
        al_cons(xa_pk_u32(int64_t{335544320}), chs),
        defs,
        al_cons(al_list("TEXT_REL_A64_JUMP26", pos, al_nth(int64_t{1}, ins)), rels)
      );
    } else if (al_eq(op, al_sym("adr-lbl"))) {
      const auto rd = al_nth(int64_t{1}, ins);
      const auto w0 = xa_be_a64_u32((int64_t{2415919104LL} | xa_be_a64_chk_reg31(rd, "adrp rd")));
      const auto w1 = xa_be_a64_imm12_word(int64_t{2432696320LL}, rd, rd, int64_t{0});
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{8}),
        tbl,
        al_cons(xa_pk_u32(w1), al_cons(xa_pk_u32(w0), chs)),
        defs,
        al_cons(al_list("TEXT_REL_A64_ADR21", pos, al_nth(int64_t{2}, ins)), rels)
      );
    } else if (al_eq(op, al_sym("bcond-far"))) {
      const auto r = xa_be_a64_enc_text_xao_bcond_far(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        tbl,
        chs,
        rels
      );
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{8}),
        tbl,
        al_nth(int64_t{0}, r),
        defs,
        al_nth(int64_t{1}, r)
      );
    } else if (al_eq(op, al_sym("cbz-far")) || al_eq(op, al_sym("cbnz-far"))) {
      const auto r = xa_be_a64_enc_text_xao_cbz_far(
        al_eq(op, al_sym("cbnz-far")),
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        tbl,
        chs,
        rels
      );
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{8}),
        tbl,
        al_nth(int64_t{0}, r),
        defs,
        al_nth(int64_t{1}, r)
      );
    } else if (al_eq(op, al_sym("tbz-far")) || al_eq(op, al_sym("tbnz-far"))) {
      const auto r = xa_be_a64_enc_text_xao_tbz_far(
        al_eq(op, al_sym("tbnz-far")),
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        pos,
        tbl,
        chs,
        rels
      );
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{8}),
        tbl,
        al_nth(int64_t{0}, r),
        defs,
        al_nth(int64_t{1}, r)
      );
    } else if ((al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
      (!(al_has(tbl, al_nth(int64_t{2}, ins))))) {
      throw std::runtime_error(al_str(al_cat("AArch64 XAO1 conditional branch to external symbol: ", al_str(al_nth(int64_t{2}, ins)))));
    } else if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
      (!(al_has(tbl, al_nth(int64_t{3}, ins))))) {
      throw std::runtime_error(al_str(al_cat("AArch64 XAO1 tbz/tbnz branch to external symbol: ", al_str(al_nth(int64_t{3}, ins)))));
    } else {
      const auto w = xa_be_a64_inst_word(ins, pos, tbl);
      return xa_be_a64_enc_text_xao_loop(
        rem,
        (pos + int64_t{4}),
        tbl,
        al_cons(xa_pk_u32(w), chs),
        defs,
        rels
      );
    }
  }
}

/// Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_chs(auto code_forms) {
  const auto local_lbls = xa_be_a64_collect_lbls_into(code_forms, AlMap{});
  const auto forms0 = xa_be_a64_xao_widen_ext_bcond(code_forms, local_lbls, nullptr);
  const auto cinfo = xa_be_a64_layout_code_fixpoint(forms0, int64_t{0}, int64_t{0});
  const auto tbl = al_nth(int64_t{1}, cinfo);
  const auto wcode = al_nth(int64_t{2}, cinfo);
  return xa_be_a64_enc_text_xao_loop(wcode, int64_t{0}, tbl, nullptr, nullptr, nullptr);
}

/// Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao(auto code_forms) {
  const auto r = xa_be_a64_enc_text_xao_chs(code_forms);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_hex_loop(al_nth(int64_t{1}, r), nullptr),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload.
[[nodiscard]] AlVal xa_be_a64_enc_text_xao_bin(auto code_forms) {
  const auto r = xa_be_a64_enc_text_xao_chs(code_forms);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_bytes(al_nth(int64_t{1}, r)),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses.
[[nodiscard]] AlVal xa_be_a64_enc_data_xao_loop(auto forms, auto pos, auto chs, auto defs, auto rel64s) {
  if (al_is_null(forms)) {
    return al_list(pos, al_reverse(chs), al_reverse(defs), al_reverse(rel64s));
  } else {
    const auto form = al_head(forms);
    const auto op = al_head(form);
    const auto rem = al_tail(forms);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, form);
      return xa_be_a64_enc_data_xao_loop(
        rem,
        pos,
        chs,
        al_if(al_is_str(nm), [&]() { return al_cons(al_cons(nm, pos), defs); }, [&]() { return defs; }),
        rel64s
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
      return xa_be_a64_enc_data_xao_loop(rem, (pos + pad), xa_push_zeros_raw(pad, chs), defs, rel64s);
    } else if (al_equal(xar_case_k, al_sym("zeros"))) {
      const auto cnt = al_nth(int64_t{1}, form);
      if (cnt > int64_t{0}) {
        return xa_be_a64_enc_data_xao_loop(rem, (pos + cnt), xa_push_zeros_raw(cnt, chs), defs, rel64s);
      } else {
        return xa_be_a64_enc_data_xao_loop(rem, pos, chs, defs, rel64s);
      }
    } else if (al_equal(xar_case_k, al_sym("bytes"))) {
      const auto s = al_nth(int64_t{1}, form);
      return xa_be_a64_enc_data_xao_loop(
        rem,
        (pos + al_len(s)),
        xa_push_ascii_raw(s, chs),
        defs,
        rel64s
      );
    } else if (al_equal(xar_case_k, al_sym("u64"))) {
      return xa_be_a64_enc_data_xao_loop(
        rem,
        (pos + int64_t{8}),
        xa_push_u64_raw(al_nth(int64_t{1}, form), chs),
        defs,
        rel64s
      );
    } else if (al_equal(xar_case_k, al_sym("addr")) || al_equal(xar_case_k, al_sym("u64-lbl"))) {
      if ((xa_list_len(form) >= int64_t{3}) && (!(al_equal(al_nth(int64_t{2}, form), int64_t{0})))) {
        throw std::runtime_error(al_str(al_cat("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: ", al_nth(int64_t{1}, form))));
      } else {
        return xa_be_a64_enc_data_xao_loop(
          rem,
          (pos + int64_t{8}),
          xa_push_zeros_raw(int64_t{8}, chs),
          defs,
          al_cons(al_cons(pos, al_nth(int64_t{1}, form)), rel64s)
        );
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported AArch64 XAO1 data form: ", al_str(op))));
    }
  }
}

/// Encode AArch64 data forms into a hex-string XAO1 `.data` payload.
[[nodiscard]] AlVal xa_be_a64_enc_data_xao(auto data_forms) {
  const auto r = xa_be_a64_enc_data_xao_loop(data_forms, int64_t{0}, nullptr, nullptr, nullptr);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_hex_loop(al_nth(int64_t{1}, r), nullptr),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload.
[[nodiscard]] AlVal xa_be_a64_enc_data_xao_bin(auto data_forms) {
  const auto r = xa_be_a64_enc_data_xao_loop(data_forms, int64_t{0}, nullptr, nullptr, nullptr);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_bytes(al_nth(int64_t{1}, r)),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`.
[[nodiscard]] AlVal xa_be_a64_tramp_save_regs(auto wk, auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else if (al_is_pair(al_tail(pairs)) &&
    (al_eq(wk, al_sym("x")) || al_eq(wk, al_sym("d"))) &&
    al_truthy([&]() -> AlVal {
      const auto p0 = al_head(pairs);
      const auto p1 = al_head(al_tail(pairs));
      const auto o0 = al_tail(p0);
      const auto o1 = al_tail(p1);
      return ((o1 == al_fx_add(o0, int64_t{8})) &&
        ((o0 & int64_t{7}) == int64_t{0}) &&
        (o0 >= int64_t{-512}) &&
        (o0 <= int64_t{504}));
    }())) {
    const auto p0 = al_head(pairs);
    const auto p1 = al_head(al_tail(pairs));
    const auto op = (al_eq(wk, al_sym("x")) ? al_sym("stp-off") : al_sym("stp-d-off"));
    return xa_be_a64_tramp_save_regs(
      wk,
      al_tail(al_tail(pairs)),
      al_cons(al_list(op, al_head(p0), al_head(p1), int64_t{31}, al_shr(al_tail(p0), int64_t{3})), acc)
    );
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_tramp_save_regs(
      wk,
      al_tail(pairs),
      xa_be_a64_emit_store_off_onto(wk, al_head(p), int64_t{31}, al_tail(p), int64_t{17}, acc)
    );
  }
}

/// Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`.
[[nodiscard]] AlVal xa_be_a64_tramp_load_regs(auto wk, auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else if (al_is_pair(al_tail(pairs)) &&
    (al_eq(wk, al_sym("x")) || al_eq(wk, al_sym("d"))) &&
    al_truthy([&]() -> AlVal {
      const auto p0 = al_head(pairs);
      const auto p1 = al_head(al_tail(pairs));
      const auto o0 = al_tail(p0);
      const auto o1 = al_tail(p1);
      return ((o1 == al_fx_add(o0, int64_t{8})) &&
        ((o0 & int64_t{7}) == int64_t{0}) &&
        (o0 >= int64_t{-512}) &&
        (o0 <= int64_t{504}) &&
        (!(al_head(p0) == al_head(p1))));
    }())) {
    const auto p0 = al_head(pairs);
    const auto p1 = al_head(al_tail(pairs));
    const auto op = (al_eq(wk, al_sym("x")) ? al_sym("ldp-off") : al_sym("ldp-d-off"));
    return xa_be_a64_tramp_load_regs(
      wk,
      al_tail(al_tail(pairs)),
      al_cons(al_list(op, al_head(p0), al_head(p1), int64_t{31}, al_shr(al_tail(p0), int64_t{3})), acc)
    );
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_tramp_load_regs(
      wk,
      al_tail(pairs),
      xa_be_a64_emit_load_off_onto(wk, al_head(p), int64_t{31}, al_tail(p), int64_t{17}, acc)
    );
  }
}

/// Build (reg . off) pairs for a contiguous range of registers starting at `base-off`.
[[nodiscard]] AlVal xa_be_a64_tramp_reg_pairs(auto r_start, auto r_end, auto base_off, auto acc) {
  if (r_start > r_end) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_tramp_reg_pairs(
      al_fx_add(r_start, int64_t{1}),
      r_end,
      al_fx_add(base_off, int64_t{8}),
      al_cons(al_cons(r_start, base_off), acc)
    );
  }
}

/// Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched.
[[nodiscard]] AlVal xa_be_a64_tramp_save_tc_loop(auto specs, auto base, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    const auto sp = al_head(specs);
    const auto tc_off = al_nth(int64_t{0}, sp);
    const auto st_off = al_fx_add(base, al_nth(int64_t{1}, sp));
    const auto reset_val = al_nth(int64_t{2}, sp);
    const auto a1 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      tc_off,
      int64_t{17},
      acc
    );
    const auto a2 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      st_off,
      int64_t{17},
      a1
    );
    const auto a3 = [&]() -> AlVal {
      if (al_is_null(reset_val)) {
        return a2;
      } else {
        const auto a2b = xa_be_a64_emit_imm64_onto(int64_t{16}, reset_val, a2);
        return xa_be_a64_emit_store_off_onto(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          tc_off,
          int64_t{17},
          a2b
        );
      }
    }();
    return xa_be_a64_tramp_save_tc_loop(al_tail(specs), base, a3);
  }
}

/// Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`.
[[nodiscard]] AlVal xa_be_a64_tramp_restore_tc_loop(auto specs, auto base, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    const auto sp = al_head(specs);
    const auto tc_off = al_nth(int64_t{0}, sp);
    const auto st_off = al_fx_add(base, al_nth(int64_t{1}, sp));
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      st_off,
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      tc_off,
      int64_t{17},
      _x_th_2
    );
    return xa_be_a64_tramp_restore_tc_loop(al_tail(specs), base, _x_th_3);
  }
}

/// Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
/// catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
[[nodiscard]] AlVal xa_be_a64_tramp_tc_specs() {
  return sexp(
    sexp(int64_t{208}, int64_t{288}, nullptr),
    sexp(int64_t{63392}, int64_t{296}, int64_t{0}),
    sexp(int64_t{320}, int64_t{304}, int64_t{3}),
    sexp(int64_t{504}, int64_t{312}, nullptr),
    sexp(int64_t{344}, int64_t{320}, nullptr),
    sexp(int64_t{352}, int64_t{328}, nullptr),
    sexp(int64_t{360}, int64_t{336}, nullptr),
    sexp(int64_t{376}, int64_t{344}, nullptr),
    sexp(int64_t{384}, int64_t{352}, nullptr),
    sexp(int64_t{392}, int64_t{360}, nullptr),
    sexp(int64_t{65496}, int64_t{368}, nullptr),
    sexp(int64_t{200}, int64_t{376}, int64_t{0}),
    sexp(int64_t{216}, int64_t{384}, nullptr),
    sexp(int64_t{224}, int64_t{392}, nullptr),
    sexp(int64_t{70064}, int64_t{400}, nullptr)
  );
}

/// Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint.
[[nodiscard]] AlVal xa_be_a64_tramp_init_gc_slots(auto i, auto m, auto acc) {
  if (i >= m) {
    return acc;
  } else {
    const auto off = al_fx_sub(int64_t{-16}, al_fx_mul(i, int64_t{8}));
    return xa_be_a64_tramp_init_gc_slots(
      al_fx_add(i, int64_t{1}),
      m,
      xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        off,
        int64_t{17},
        acc
      )
    );
  }
}

/// Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_sub_src_off(auto pair, auto base, auto frame_sz) {
  if (al_equal(al_head(pair), "gpr")) {
    return al_fx_add(base, al_fx_add(int64_t{160}, al_fx_mul(al_tail(pair), int64_t{8})));
  } else {
    return al_fx_add(frame_sz, al_tail(pair));
  }
}

/// Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots.
[[nodiscard]] AlVal xa_be_a64_tramp_marshal_args_cls(auto params, auto cls_list, auto base, auto frame_sz, auto acc) {
  if (al_is_null(params) || al_is_null(cls_list)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto fty = xa_be_a64_ffi_param_ty(p);
    const auto e = al_head(cls_list);
    const auto idx = al_nth(int64_t{0}, e);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    const auto slot_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    const auto src_off = [&]() -> AlVal {
      if (al_equal(cls, "cbytes")) {
        return int64_t{0};
      } else if (al_equal(cls, "gpr")) {
        return al_fx_add(base, al_fx_add(int64_t{160}, al_fx_mul(slot, int64_t{8})));
      } else if (al_equal(cls, "fpr")) {
        return al_fx_add(base, al_fx_add(int64_t{224}, al_fx_mul(slot, int64_t{8})));
      } else {
        return al_fx_add(frame_sz, slot);
      }
    }();
    if (al_equal(fty, "i64")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bl"), "rt_ffi_i64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_truthy(xa_ffi_c_fn_ty_p(fty))) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bl"), "rt_ffi_u64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("sw"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("w"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("b"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("adr-ldr-x"), int64_t{16}, "rt_val_t"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("csel"), int64_t{0}, int64_t{16}, int64_t{17}, "ne"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_6
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_7
      );
    } else if (al_equal(fty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("d"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bl"), "rt_ffi_box_f64"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("s"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("fcvt-ds"), int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bl"), "rt_ffi_box_f64"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_4
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_5
      );
    } else if (al_equal(fty, "c-str")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{31},
        src_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bl"), "rt_ffi_cstr_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_4
      );
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      const auto p_off = xa_be_a64_tramp_sub_src_off(al_nth(int64_t{2}, e), base, frame_sz);
      const auto l_off = xa_be_a64_tramp_sub_src_off(al_nth(int64_t{3}, e), base, frame_sz);
      const auto rt_fn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{31},
        p_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{1},
        int64_t{31},
        l_off,
        int64_t{17},
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bl"), rt_fn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_4
      );
      return xa_be_a64_tramp_marshal_args_cls(
        al_tail(params),
        al_tail(cls_list),
        base,
        frame_sz,
        _x_th_5
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: ", al_str(fty))));
    }
  }
}

/// Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args).
[[nodiscard]] AlVal xa_be_a64_tramp_load_alien_args(auto i, auto m, auto acc) {
  if (i >= m) {
    if (m > int64_t{8}) {
      const auto a1 = xa_be_a64_emit_imm64_onto(int64_t{16}, al_fx_sub(m, int64_t{8}), acc);
      return xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{200},
        int64_t{17},
        a1
      );
    } else {
      return acc;
    }
  } else {
    const auto slot_off = al_fx_sub(int64_t{-16}, al_fx_mul(i, int64_t{8}));
    if (i < int64_t{8}) {
      return xa_be_a64_tramp_load_alien_args(
        al_fx_add(i, int64_t{1}),
        m,
        xa_be_a64_emit_load_off_onto(al_sym("x"), i, int64_t{29}, slot_off, int64_t{17}, acc)
      );
    } else {
      const auto ex_off = al_fx_add(int64_t{512}, al_fx_mul(al_fx_sub(i, int64_t{8}), int64_t{8}));
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        slot_off,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        ex_off,
        int64_t{17},
        _x_th_2
      );
      return xa_be_a64_tramp_load_alien_args(al_fx_add(i, int64_t{1}), m, _x_th_3);
    }
  }
}

/// Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup.
[[nodiscard]] AlVal xa_be_a64_tramp_marshal_ret(auto ret_ty, auto ret_off, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "i64")) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_i64"), acc)
    );
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_u64"), acc)
    );
  } else if (al_equal(ret_ty, "i32")) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_i32"), acc)
    );
  } else if (al_equal(ret_ty, "u32")) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_u32"), acc)
    );
  } else if (al_equal(ret_ty, "bool")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{7}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cset"), int64_t{0}, "ne"), _x_th_2);
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      _x_th_3
    );
  } else if (al_equal(ret_ty, "f64")) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("d"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_f64"), acc)
    );
  } else if (al_equal(ret_ty, "f32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("bl"), "rt_ffi_val_to_f64"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("fcvt-sd"), int64_t{0}, int64_t{0}), _x_th_2);
    return xa_be_a64_emit_store_off_onto(
      al_sym("s"),
      int64_t{0},
      int64_t{31},
      ret_off,
      int64_t{17},
      _x_th_3
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: ", al_str(ret_ty))));
  }
}

/// Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical.
[[nodiscard]] AlVal xa_be_a64_tramp_err_ret(auto ret_ty, auto on_err, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "f64") || al_equal(ret_ty, "f32")) {
    return al_cons(al_list(al_sym("fmov-dx"), int64_t{0}, int64_t{31}), acc);
  } else if (al_is_null(on_err) || al_equal(on_err, int64_t{0})) {
    return al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), acc);
  } else {
    return xa_be_a64_emit_imm64_onto(int64_t{0}, on_err, acc);
  }
}

/// Emit zero/0.0 error sentinel in C ABI return register (`x0` or `d0`).
[[nodiscard]] AlVal xa_be_a64_tramp_zero_ret(auto ret_ty, auto acc) {
  return xa_be_a64_tramp_err_ret(ret_ty, int64_t{0}, acc);
}

/// Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
/// [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
[[nodiscard]] AlVal xa_be_a64_tramp_sa_tc_onto(auto c_sym, auto fail_lbl, auto acc) {
  const auto ok_lbl = al_cat(".Ltramp_saok_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("adr-ldr-x"), int64_t{0}, "rt_sa_main_tc"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbz"), int64_t{0}, fail_lbl), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("adr-ldr-x"), int64_t{17}, "rt_sa_main_sp_hi"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("bcond"), "hs", fail_lbl), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-x"), int64_t{17}, int64_t{0}, int64_t{504}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("movz"), int64_t{9}, int64_t{1}, int64_t{1}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("cmp-r"), int64_t{17}, int64_t{9}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("bcond"), "lo", ok_lbl), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("sub-r"), int64_t{17}, int64_t{17}, int64_t{9}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("bcond"), "lo", fail_lbl), _x_th_13);
  return al_cons(al_list(al_sym("lbl"), ok_lbl), _x_th_14);
}

/// Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
/// Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
[[nodiscard]] AlVal xa_be_a64_tramp_clear_err_onto(auto lib_p, auto lse_p, auto done, auto retry, auto acc) {
  if (!al_truthy(lib_p)) {
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{31},
      int64_t{28},
      int64_t{70048},
      int64_t{17},
      acc
    );
  } else {
    const auto a0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{70048},
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbz"), int64_t{16}, done), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{31},
        int64_t{28},
        int64_t{70048},
        int64_t{17},
        _x_th_3
      );
      return al_cons(sexp(al_sym("adr-lbl"), int64_t{17}, "rt_lib_err_active"), _x_th_4);
    }();
    if (al_truthy(lse_p)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movn"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldaddal-x"), int64_t{16}, int64_t{31}, int64_t{17}), _x_th_2);
      return al_cons(al_list(al_sym("lbl"), done), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), retry), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldaxr-x"), int64_t{16}, int64_t{17}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("sub-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("stlxr-x"), int64_t{9}, int64_t{16}, int64_t{17}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, retry), _x_th_5);
      return al_cons(al_list(al_sym("lbl"), done), _x_th_6);
    }
  }
}

/// Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_lane_masks(auto cls_list, auto gm, auto fm) {
  if (al_is_null(cls_list)) {
    return al_cons(gm, fm);
  } else {
    const auto e = al_head(cls_list);
    const auto cls = al_nth(int64_t{1}, e);
    if (al_equal(cls, "gpr")) {
      return xa_be_a64_tramp_lane_masks(
        al_tail(cls_list),
        (gm | al_shl(int64_t{1}, al_nth(int64_t{2}, e))),
        fm
      );
    } else if (al_equal(cls, "fpr")) {
      return xa_be_a64_tramp_lane_masks(
        al_tail(cls_list),
        gm,
        (fm | al_shl(int64_t{1}, al_nth(int64_t{2}, e)))
      );
    } else if (al_equal(cls, "cbytes")) {
      const auto p0 = al_nth(int64_t{2}, e);
      const auto p1 = al_nth(int64_t{3}, e);
      const auto gm1 = al_if(al_equal(al_head(p0), "gpr"), [&]() { return (gm | al_shl(int64_t{1}, al_tail(p0))); }, [&]() { return gm; });
      const auto gm2 = al_if(al_equal(al_head(p1), "gpr"), [&]() { return (gm1 | al_shl(int64_t{1}, al_tail(p1))); }, [&]() { return gm1; });
      return xa_be_a64_tramp_lane_masks(al_tail(cls_list), gm2, fm);
    } else {
      return xa_be_a64_tramp_lane_masks(al_tail(cls_list), gm, fm);
    }
  }
}

/// Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_mask_pairs(auto mask, auto r, auto base_off, auto acc) {
  if (r > int64_t{7}) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_tramp_mask_pairs(
      mask,
      al_fx_add(r, int64_t{1}),
      base_off,
      al_if((!((mask & al_shl(int64_t{1}, r)) == int64_t{0})), [&]() { return al_cons(al_cons(r, al_fx_add(base_off, al_fx_mul(r, int64_t{8}))), acc); }, [&]() { return acc; })
    );
  }
}

/// Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_entry_onto(auto c_sym, auto tc_specs, auto base, auto reent_off, auto lib_p, auto tgt_desc, auto lse_p, auto out_p, auto acc) {
  const auto reent_in = al_cat(".Ltramp_rin_", c_sym);
  const auto body_lbl = al_cat(".Ltramp_body_", c_sym);
  const auto catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto cb_zero = al_cat(".Ltramp_cbz_", c_sym);
  const auto cb_nj = al_cat(".Ltramp_cbn_", c_sym);
  const auto cb_push = al_cat(".Ltramp_cbp_", c_sym);
  const auto a_f = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{9},
      int64_t{28},
      int64_t{70040},
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{10},
      int64_t{28},
      int64_t{70072},
      int64_t{17},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("orr-r"), int64_t{9}, int64_t{9}, int64_t{10}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{10},
      int64_t{28},
      int64_t{70064},
      int64_t{17},
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("orr-r"), int64_t{9}, int64_t{9}, int64_t{10}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, reent_in), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{31},
      int64_t{31},
      reent_off,
      int64_t{17},
      _x_th_7
    );
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{70040},
      int64_t{17},
      _x_th_9
    );
    [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{320},
      int64_t{17},
      _x_th_10
    );
    [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      al_fx_add(base, int64_t{304}),
      int64_t{17},
      _x_th_11
    );
    [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{504},
      int64_t{17},
      _x_th_12
    );
    [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      al_fx_add(base, int64_t{312}),
      int64_t{17},
      _x_th_13
    );
    [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{65496},
      int64_t{17},
      _x_th_14
    );
    [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      al_fx_add(base, int64_t{368}),
      int64_t{17},
      _x_th_15
    );
    [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{216},
      int64_t{17},
      _x_th_16
    );
    [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      al_fx_add(base, int64_t{384}),
      int64_t{17},
      _x_th_17
    );
    [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{29},
      int64_t{28},
      int64_t{344},
      int64_t{17},
      _x_th_18
    );
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{352},
      int64_t{17},
      _x_th_20
    );
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("adr-lbl"), int64_t{16}, catch_f), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{360},
      int64_t{17},
      _x_th_22
    );
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{2}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{512}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{10}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("str-x"), int64_t{29}, int64_t{10}, int64_t{8}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{16}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("adr-lbl"), int64_t{16}, "rt_bad_ret"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{24}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("b"), body_lbl), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("lbl"), reent_in), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{31},
      reent_off,
      int64_t{17},
      _x_th_35
    );
    [[maybe_unused]] const auto _x_th_37 = xa_be_a64_tramp_save_tc_opt(tc_specs, base, out_p, _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{70040},
      int64_t{17},
      _x_th_37
    );
    [[maybe_unused]] const auto _x_th_39 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_38);
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{70040},
      int64_t{17},
      _x_th_39
    );
  }();
  [[maybe_unused]] const auto _x_th_1 = a_f;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{29},
    int64_t{28},
    int64_t{344},
    int64_t{17},
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{352},
    int64_t{17},
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("adr-lbl"), int64_t{16}, catch_r), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{360},
    int64_t{17},
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cmp-i"), int64_t{9}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("bcond"), "eq", cb_zero), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{9}, int64_t{32}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{15}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1952}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("bcond"), "ne", cb_nj), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{16}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1088}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("b"), cb_push), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("lbl"), cb_nj), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("add-i12"), int64_t{11}, int64_t{28}, int64_t{17}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("cmp-r"), int64_t{10}, int64_t{11}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(
    ((al_truthy(lib_p) && (!al_truthy(xa_obj_leaf_short_catch_p(tgt_desc)))) ? al_sym("bcond-far") : al_sym("bcond")),
    "cs",
    "rt_err_catch_depth"
  ), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("b"), cb_push), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("lbl"), cb_zero), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("add-i12"), int64_t{10}, int64_t{28}, int64_t{2}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{512}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("lbl"), cb_push), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("str-x"), int64_t{9}, int64_t{10}, int64_t{0}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("str-x"), int64_t{29}, int64_t{10}, int64_t{8}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{16}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("adr-lbl"), int64_t{16}, "rt_bad_ret"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{10}, int64_t{24}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("str-x"), int64_t{10}, int64_t{28}, int64_t{208}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("lbl"), body_lbl), _x_th_33);
  return xa_be_a64_tramp_clear_err_onto(
    lib_p,
    lse_p,
    al_cat(".Ltramp_clre_", c_sym),
    al_cat(".Ltramp_retre_", c_sym),
    _x_th_34
  );
}

/// Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_exit_onto(auto c_sym, auto tc_specs, auto base, auto reent_off, auto lib_p, auto lse_p, auto out_p, auto acc) {
  const auto reent_ex = al_cat(".Ltramp_rex_", c_sym);
  const auto cln_f = al_cat(".Ltramp_clnf_", c_sym);
  const auto cln_r = al_cat(".Ltramp_clnr_", c_sym);
  const auto epi_ok = al_cat(".Ltramp_epok_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    reent_off,
    int64_t{17},
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbnz"), int64_t{16}, reent_ex), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70064},
    int64_t{17},
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cbz"), int64_t{16}, cln_f), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("lbl"), cln_f), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{208},
    int64_t{17},
    _x_th_8
  );
  [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{200},
    int64_t{17},
    _x_th_9
  );
  [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{224},
    int64_t{17},
    _x_th_10
  );
  [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{304}),
    int64_t{17},
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{320},
    int64_t{17},
    _x_th_12
  );
  [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{312}),
    int64_t{17},
    _x_th_13
  );
  [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{504},
    int64_t{17},
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{368}),
    int64_t{17},
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{65496},
    int64_t{17},
    _x_th_16
  );
  [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{384}),
    int64_t{17},
    _x_th_17
  );
  [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{216},
    int64_t{17},
    _x_th_18
  );
  [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_19
  );
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("b"), epi_ok), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("lbl"), reent_ex), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{0},
    int64_t{31},
    al_fx_add(base, int64_t{400}),
    int64_t{17},
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70064},
    int64_t{17},
    _x_th_23
  );
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("bcond"), "eq", cln_r), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("lbl"), cln_r), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_29
  );
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("sub-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_31
  );
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("lbl"), epi_ok), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_be_a64_tramp_clear_err_onto(
    lib_p,
    lse_p,
    al_cat(".Ltramp_clrx_", c_sym),
    al_cat(".Ltramp_retrx_", c_sym),
    _x_th_33
  );
  [[maybe_unused]] const auto _x_th_35 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{27},
    int64_t{28},
    int64_t{70016},
    int64_t{17},
    _x_th_34
  );
  return xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{26},
    int64_t{28},
    int64_t{70024},
    int64_t{17},
    _x_th_35
  );
}

/// Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes).
// local
[[nodiscard]] AlVal xa_be_a64_tramp_catch_onto(auto c_sym, auto tc_specs, auto base, auto ret_ty, auto on_err, auto out_p, auto epi_lbl, auto acc) {
  const auto catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto catch_r = al_cat(".Ltramp_catr_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), catch_f), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{29},
    int64_t{28},
    int64_t{344},
    int64_t{17},
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{352},
    int64_t{17},
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{16}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("bl"), "rt_ffi_set_last_err_val"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{0},
    int64_t{31},
    al_fx_add(base, int64_t{368}),
    int64_t{17},
    _x_th_10
  );
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("bl"), "rt_arena_unwind_to_depth"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{208},
    int64_t{17},
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{63392},
    int64_t{17},
    _x_th_16
  );
  [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{200},
    int64_t{17},
    _x_th_17
  );
  [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{224},
    int64_t{17},
    _x_th_18
  );
  [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{304}),
    int64_t{17},
    _x_th_19
  );
  [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{320},
    int64_t{17},
    _x_th_20
  );
  [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{312}),
    int64_t{17},
    _x_th_21
  );
  [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{504},
    int64_t{17},
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{368}),
    int64_t{17},
    _x_th_23
  );
  [[maybe_unused]] const auto _x_th_25 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{65496},
    int64_t{17},
    _x_th_24
  );
  [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{31},
    al_fx_add(base, int64_t{384}),
    int64_t{17},
    _x_th_25
  );
  [[maybe_unused]] const auto _x_th_27 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{216},
    int64_t{17},
    _x_th_26
  );
  [[maybe_unused]] const auto _x_th_28 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{27},
    int64_t{28},
    int64_t{70016},
    int64_t{17},
    _x_th_27
  );
  [[maybe_unused]] const auto _x_th_29 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{26},
    int64_t{28},
    int64_t{70024},
    int64_t{17},
    _x_th_28
  );
  [[maybe_unused]] const auto _x_th_30 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{31},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_29
  );
  [[maybe_unused]] const auto _x_th_31 = xa_be_a64_tramp_err_ret(ret_ty, on_err, _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("b"), epi_lbl), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("lbl"), catch_r), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{29},
    int64_t{28},
    int64_t{344},
    int64_t{17},
    _x_th_37
  );
  [[maybe_unused]] const auto _x_th_39 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{352},
    int64_t{17},
    _x_th_38
  );
  [[maybe_unused]] const auto _x_th_40 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{16}, int64_t{0}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(al_list(al_sym("bl"), "rt_ffi_set_last_err_val"), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{0},
    int64_t{31},
    al_fx_add(base, int64_t{368}),
    int64_t{17},
    _x_th_41
  );
  [[maybe_unused]] const auto _x_th_43 = al_cons(al_list(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(al_list(al_sym("bl"), "rt_arena_unwind_to_depth"), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{0},
    int64_t{31},
    al_fx_add(base, int64_t{400}),
    int64_t{17},
    _x_th_44
  );
  [[maybe_unused]] const auto _x_th_46 = al_cons(al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70048},
    int64_t{17},
    _x_th_48
  );
  [[maybe_unused]] const auto _x_th_50 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{27},
    int64_t{28},
    int64_t{70016},
    int64_t{17},
    _x_th_49
  );
  [[maybe_unused]] const auto _x_th_51 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{26},
    int64_t{28},
    int64_t{70024},
    int64_t{17},
    _x_th_50
  );
  [[maybe_unused]] const auto _x_th_52 = xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_51
  );
  [[maybe_unused]] const auto _x_th_53 = al_cons(al_list(al_sym("sub-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_be_a64_emit_store_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{70040},
    int64_t{17},
    _x_th_53
  );
  [[maybe_unused]] const auto _x_th_55 = xa_be_a64_tramp_err_ret(ret_ty, on_err, _x_th_54);
  return al_cons(al_list(al_sym("b"), epi_lbl), _x_th_55);
}

/// Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
/// with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
/// incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
[[nodiscard]] AlVal xa_be_a64_emit_c_tramp_core_lse_err_opt(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto lib_p, auto tgt_desc, auto lse_p, auto on_err, auto out_p) {
  const auto m = xa_list_len(params);
  const auto cls_list = xa_be_a64_classify_args(params, tgt_desc, int64_t{0});
  const auto gc_bytes = xa_be_a64_align_up(al_fx_mul(al_fx_add(m, int64_t{3}), int64_t{8}), int64_t{16});
  const auto tramp_fp_off = al_fx_sub(gc_bytes, int64_t{16});
  const auto base = gc_bytes;
  const auto frame_sz = al_fx_add(base, int64_t{432});
  const auto ret_off = al_fx_add(base, int64_t{408});
  const auto reent_off = al_fx_add(base, int64_t{416});
  const auto fail_lbl = al_cat(".Ltramp_fail_", c_sym);
  const auto epi_lbl = al_cat(".Ltramp_epi_", c_sym);
  const auto c_gprs = xa_append_fast(
    al_list(al_cons(int64_t{29}, base), al_cons(int64_t{30}, al_fx_add(base, int64_t{8}))),
    xa_be_a64_tramp_reg_pairs(
      int64_t{19},
      int64_t{28},
      al_fx_add(base, int64_t{16}),
      nullptr
    )
  );
  const auto c_fprs = xa_be_a64_tramp_reg_pairs(
    int64_t{8},
    int64_t{15},
    al_fx_add(base, int64_t{96}),
    nullptr
  );
  const auto lmasks = xa_be_a64_tramp_lane_masks(cls_list, int64_t{0}, int64_t{0});
  const auto in_gprs = xa_be_a64_tramp_mask_pairs(
    al_head(lmasks),
    int64_t{0},
    al_fx_add(base, int64_t{160}),
    nullptr
  );
  const auto in_fprs = xa_be_a64_tramp_mask_pairs(
    al_tail(lmasks),
    int64_t{0},
    al_fx_add(base, int64_t{224}),
    nullptr
  );
  const auto tc_specs = xa_be_a64_tramp_tc_specs();
  const auto a0 = al_list(al_list(al_sym("lbl"), c_sym));
  const auto a1 = xa_be_a64_emit_add_off_onto(
    int64_t{31},
    int64_t{31},
    al_fx_sub(int64_t{0}, frame_sz),
    int64_t{17},
    a0
  );
  const auto a2 = xa_be_a64_tramp_save_regs(al_sym("x"), c_gprs, a1);
  const auto a3 = xa_be_a64_tramp_save_regs(al_sym("d"), c_fprs, a2);
  const auto a4 = xa_be_a64_tramp_save_regs(al_sym("x"), in_gprs, a3);
  const auto a5 = xa_be_a64_tramp_save_regs(al_sym("d"), in_fprs, a4);
  const auto a5b = al_if(al_truthy(lib_p), [&]() { return al_cons(al_list(al_sym("bl"), "rt_lib_attach_tc"), a5); }, [&]() { return xa_be_a64_tramp_sa_tc_onto(c_sym, fail_lbl, a5); });
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a5b;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cbz"), int64_t{0}, fail_lbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{28}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_3
    );
    return xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_4
    );
  }();
  const auto a8 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off_onto(
      int64_t{29},
      int64_t{31},
      tramp_fp_off,
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{29}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_imm64_onto(int64_t{16}, m, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_tramp_init_gc_slots(int64_t{0}, m, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_9);
    return al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_10);
  }();
  const auto a9 = xa_be_a64_tramp_entry_onto(
    c_sym,
    tc_specs,
    base,
    reent_off,
    lib_p,
    tgt_desc,
    lse_p,
    out_p,
    a8
  );
  const auto a10 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a9;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_tramp_marshal_args_cls(params, cls_list, base, frame_sz, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_load_alien_args(int64_t{0}, m, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bl"), alien_fn), _x_th_3);
    return xa_be_a64_tramp_marshal_ret(ret_ty, ret_off, _x_th_4);
  }();
  const auto a11 = xa_be_a64_tramp_exit_onto(c_sym, tc_specs, base, reent_off, lib_p, lse_p, out_p, a10);
  const auto a12 = [&]() -> AlVal {
    if (al_equal(ret_ty, "void")) {
      return a11;
    } else if (al_equal(ret_ty, "f64")) {
      return xa_be_a64_emit_load_off_onto(
        al_sym("d"),
        int64_t{0},
        int64_t{31},
        ret_off,
        int64_t{17},
        a11
      );
    } else if (al_equal(ret_ty, "f32")) {
      return xa_be_a64_emit_load_off_onto(
        al_sym("s"),
        int64_t{0},
        int64_t{31},
        ret_off,
        int64_t{17},
        a11
      );
    } else {
      return xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{31},
        ret_off,
        int64_t{17},
        a11
      );
    }
  }();
  const auto a13 = al_cons(al_list(al_sym("b"), epi_lbl), a12);
  const auto a14 = xa_be_a64_tramp_catch_onto(c_sym, tc_specs, base, ret_ty, on_err, out_p, epi_lbl, a13);
  const auto a15 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a14;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), fail_lbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_err_ret(ret_ty, on_err, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("lbl"), epi_lbl), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_tramp_load_regs(al_sym("d"), c_fprs, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_tramp_load_regs(al_sym("x"), c_gprs, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_add_off_onto(int64_t{31}, int64_t{31}, frame_sz, int64_t{17}, _x_th_6);
    return al_cons(al_list(al_sym("ret")), _x_th_7);
  }();
  return al_reverse(a15);
}

/// Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`.
[[nodiscard]] AlVal xa_be_a64_emit_c_tramp_core_lse_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto lib_p, auto tgt_desc, auto lse_p, auto on_err) {
  return xa_be_a64_emit_c_tramp_core_lse_err_opt(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    lib_p,
    tgt_desc,
    lse_p,
    on_err,
    nullptr
  );
}

/// Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel.
[[nodiscard]] AlVal xa_be_a64_emit_c_tramp_core_lse(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto lib_p, auto tgt_desc, auto lse_p) {
  return xa_be_a64_emit_c_tramp_core_lse_err(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    lib_p,
    tgt_desc,
    lse_p,
    int64_t{0}
  );
}

/// Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
/// returning `i64`/`int`/`bool`/`void`/`f64`.
[[nodiscard]] AlVal xa_be_a64_leaf_sig_ok_2(auto params, auto ret_ty, auto ng, auto nf) {
  if (al_is_null(params)) {
    return xa_be_a64_in_list_p(ret_ty, sexp("i64", "int", "bool", "void", "f64"));
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return al_and(
        (nf < int64_t{8}),
        [&]() -> AlVal {
          return xa_be_a64_leaf_sig_ok_2(al_tail(params), ret_ty, ng, al_fx_add(nf, int64_t{1}));
        }
      );
    } else if (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) || al_equal(fty, "bool")) {
      return al_and(
        (ng < int64_t{8}),
        [&]() -> AlVal {
          return xa_be_a64_leaf_sig_ok_2(al_tail(params), ret_ty, al_fx_add(ng, int64_t{1}), nf);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs.
[[nodiscard]] AlVal xa_be_a64_leaf_sig_ok_p(auto params, auto ret_ty, auto n) {
  return xa_be_a64_leaf_sig_ok_2(params, ret_ty, n, int64_t{0});
}

/// Share the architecture-independent AIR-L proof with x64: strict val/SSA
/// shape, scalar allowlist, unique blocks and a greatest fixpoint for fixnum returns.
[[nodiscard]] AlVal xa_be_a64_leaf_air_ok_p(auto fn, auto params, auto ret_ty) {
  return al_and(
    xa_be_a64_leaf_sig_ok_p(params, ret_ty, int64_t{0}),
    [&]() -> AlVal {
      return xa_be_x64_leaf_air_ok_p(fn, params, ret_ty);
    }
  );
}

/// Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params).
[[nodiscard]] AlVal xa_be_a64_leaf_fix_regs(auto params, auto i, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_a64_leaf_fix_regs(al_tail(params), i, acc);
    } else if (al_truthy(xa_be_leaf_tagged_fty_p(fty))) {
      return xa_be_a64_leaf_fix_regs(al_tail(params), al_fx_add(i, int64_t{1}), al_cons(i, acc));
    } else {
      return xa_be_a64_leaf_fix_regs(al_tail(params), al_fx_add(i, int64_t{1}), acc);
    }
  }
}

/// Identify the only removable stack check: the canonical frameless check, at
/// entry. A sized guard, or this sequence anywhere else, remains a proof failure.
[[nodiscard]] AlVal xa_be_a64_leaf_stack_tail(auto xs) {
  if (al_equal(al_head(xs), sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504})) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"))) {
    return al_tail(al_tail(al_tail(xs)));
  } else {
    return xs;
  }
}

/// Remove only entry tag-check branches on proven fixnum arguments/copies.
/// Do not carry facts beyond the straight-line prefix. The MIR walk below
/// starts with *no* valid NZCV or scratch values, including any from a removed guard.
[[nodiscard]] AlVal xa_be_a64_leaf_strip_head(auto xs, auto fixr, auto acc) {
  const auto ins = al_head(xs);
  const auto op = al_head(ins);
  const auto r = al_nth(int64_t{1}, ins);
  const auto next = al_nth(int64_t{1}, xs);
  if (al_eq(op, al_sym("tst-bm")) &&
    al_equal(ins, al_list(al_sym("tst-bm"), r, int64_t{0}, int64_t{2})) &&
    al_truthy(xa_be_a64_in_list_p(r, fixr)) &&
    al_eq(al_head(next), al_sym("bcond")) &&
    al_equal(al_nth(int64_t{1}, next), "ne")) {
    return xa_be_a64_leaf_strip_head(al_tail(al_tail(xs)), fixr, acc);
  } else if (al_eq(op, al_sym("mov-rr"))) {
    const auto new_ = xa_be_x64_leaf_drop_reg(r, fixr, nullptr);
    return xa_be_a64_leaf_strip_head(
      al_tail(xs),
      al_if(al_truthy(xa_be_a64_in_list_p(al_nth(int64_t{2}, ins), fixr)), [&]() { return al_cons(r, new_); }, [&]() { return new_; }),
      al_cons(ins, acc)
    );
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Index actual branch targets and reject duplicate label spellings even when
/// their underlying IR atoms differ. The removed function entry is never a target.
[[nodiscard]] AlVal xa_be_a64_leaf_labels(auto xs, auto i, auto lm, auto spellings) {
  if (al_is_null(xs)) {
    return lm;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl"))) {
    const auto l = al_nth(int64_t{1}, al_head(xs));
    const auto s = al_str(l);
    if (al_is_null(l) ||
      al_has(spellings, s) ||
      (!(al_equal(al_head(xs), al_list(al_sym("lbl"), l))))) {
      return al_sym("fail");
    } else {
      return xa_be_a64_leaf_labels(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        al_put(lm, l, i),
        al_put(spellings, s, true)
      );
    }
  } else {
    return xa_be_a64_leaf_labels(al_tail(xs), al_fx_add(i, int64_t{1}), lm, spellings);
  }
}

/// Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
/// Treat unsupported conditions as proof failures, not as flag-preserving ops.
[[nodiscard]] AlVal xa_be_a64_leaf_cc_mask(auto cc) {
  if (al_equal(cc, "eq") || al_equal(cc, "ne")) {
    return int64_t{4194304};
  } else if (al_truthy(xa_be_a64_in_list_p(cc, sexp("cs", "hs", "cc", "lo")))) {
    return int64_t{2097152};
  } else if (al_equal(cc, "mi") || al_equal(cc, "pl")) {
    return int64_t{8388608};
  } else if (al_equal(cc, "vs") || al_equal(cc, "vc")) {
    return int64_t{1048576};
  } else if (al_equal(cc, "hi") || al_equal(cc, "ls")) {
    return int64_t{6291456};
  } else if (al_equal(cc, "ge") || al_equal(cc, "lt")) {
    return int64_t{9437184};
  } else if (al_equal(cc, "gt") || al_equal(cc, "le")) {
    return int64_t{13631488};
  } else {
    return int64_t{-1};
  }
}

/// Prove a read uses an initialized x0..x17, or the zero register only in an
/// encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
[[nodiscard]] AlVal xa_be_a64_leaf_read_p(auto r, auto defs, auto zr_p) {
  return al_or(
    al_and(zr_p, [&]() -> AlVal { return al_equal(r, int64_t{31}); }),
    [&]() -> AlVal {
      return (al_is_int(r) &&
        (r >= int64_t{0}) &&
        (r <= int64_t{17}) &&
        (!((defs & al_shl(int64_t{1}, r)) == int64_t{0})));
    }
  );
}

/// Check the read operands of a whitelist entry, each identified by MIR position.
[[nodiscard]] AlVal xa_be_a64_leaf_reads_p(auto ins, auto positions, auto defs, auto zr_p) {
  return al_or(
    al_is_null(positions),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_leaf_read_p(al_nth(al_head(positions), ins), defs, zr_p),
        [&]() -> AlVal {
          return xa_be_a64_leaf_reads_p(ins, al_tail(positions), defs, zr_p);
        }
      );
    }
  );
}

/// Check one opcode's exact shape and operand positions, and generate its
/// definite writes. Reading flags is checked before, never after, defining them.
[[nodiscard]] AlVal xa_be_a64_leaf_transfer(auto ins, auto defs, auto arity, auto reads, auto zr_p, auto write_p, auto cc_pos, auto flags_def) {
  const auto dst = al_nth(int64_t{1}, ins);
  const auto cc = al_if(al_truthy(cc_pos), [&]() { return xa_be_a64_leaf_cc_mask(al_nth(cc_pos, ins)); }, [&]() { return int64_t{0}; });
  if ((xa_list_len(ins) == arity) &&
    ((!al_truthy(write_p)) || (al_is_int(dst) && (dst >= int64_t{0}) && (dst <= int64_t{17}))) &&
    (cc >= int64_t{0}) &&
    ((cc & defs) == cc) &&
    al_truthy(xa_be_a64_leaf_reads_p(ins, reads, defs, zr_p))) {
    return (defs | al_fx_add(flags_def, al_if(al_truthy(write_p), [&]() { return al_shl(int64_t{1}, dst); }, [&]() { return int64_t{0}; })));
  } else {
    return al_sym("fail");
  }
}

/// True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved).
[[nodiscard]] AlVal xa_be_a64_leaf_fpr_ok_p(auto r) {
  return (al_is_int(r) &&
    (((r >= int64_t{0}) && (r <= int64_t{7})) || ((r >= int64_t{16}) && (r <= int64_t{31}))));
}

/// Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`).
[[nodiscard]] AlVal xa_be_a64_leaf_fread_p(auto r, auto defs) {
  return al_and(
    xa_be_a64_leaf_fpr_ok_p(r),
    [&]() -> AlVal {
      return (!((defs & al_shl(int64_t{1}, al_fx_add(int64_t{24}, r))) == int64_t{0}));
    }
  );
}

/// Tail-recursively check FPR read operands at MIR positions `positions`.
[[nodiscard]] AlVal xa_be_a64_leaf_freads_p(auto ins, auto positions, auto defs) {
  if (al_is_null(positions)) {
    return true;
  } else if (al_truthy(xa_be_a64_leaf_fread_p(al_nth(al_head(positions), ins), defs))) {
    return xa_be_a64_leaf_freads_p(ins, al_tail(positions), defs);
  } else {
    return nullptr;
  }
}

/// Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes.
[[nodiscard]] AlVal xa_be_a64_leaf_ftransfer(auto ins, auto defs, auto arity, auto greads, auto freads, auto zr_p, auto wkind, auto cc_pos, auto flags_def) {
  const auto dst = al_nth(int64_t{1}, ins);
  const auto cc = al_if(al_truthy(cc_pos), [&]() { return xa_be_a64_leaf_cc_mask(al_nth(cc_pos, ins)); }, [&]() { return int64_t{0}; });
  const auto w_ok = [&]() -> AlVal {
    if (al_is_null(wkind)) {
      return true;
    } else if (al_eq(wkind, al_sym("fpr"))) {
      return xa_be_a64_leaf_fpr_ok_p(dst);
    } else {
      return (al_is_int(dst) && (dst >= int64_t{0}) && (dst <= int64_t{17}));
    }
  }();
  const auto w_bit = [&]() -> AlVal {
    if (al_is_null(wkind)) {
      return int64_t{0};
    } else if (al_eq(wkind, al_sym("fpr"))) {
      return al_shl(int64_t{1}, al_fx_add(int64_t{24}, dst));
    } else {
      return al_shl(int64_t{1}, dst);
    }
  }();
  if ((xa_list_len(ins) == arity) &&
    al_truthy(w_ok) &&
    (cc >= int64_t{0}) &&
    ((cc & defs) == cc) &&
    al_truthy(xa_be_a64_leaf_reads_p(ins, greads, defs, zr_p)) &&
    al_truthy(xa_be_a64_leaf_freads_p(ins, freads, defs))) {
    return (defs | al_fx_add(flags_def, w_bit));
  } else {
    return al_sym("fail");
  }
}

/// MIR allowlist, with explicit architectural read/write fields. No framing,
/// SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
/// memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
[[nodiscard]] AlVal xa_be_a64_leaf_mins(auto ins, auto defs) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    return defs;
  } else if (al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("ret"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{1},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{2},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{3},
      nullptr,
      nullptr,
      nullptr,
      int64_t{1},
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{3},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      nullptr,
      nullptr,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{1}),
      nullptr,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{3},
      sexp(int64_t{2}),
      nullptr,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("ror-i32"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{2}),
      nullptr,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{5},
      sexp(int64_t{2}),
      nullptr,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{2}, int64_t{3}),
      true,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}, int64_t{4}),
      true,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}),
      true,
      true,
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{2}, int64_t{3}),
      true,
      true,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{2}),
      nullptr,
      true,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      (al_truthy(xa_be_a64_in_list_p(al_head(ins), sexp(al_sym("tst-bm"), al_sym("tst-bm0")))) ? int64_t{4} : int64_t{3}),
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{3},
      sexp(int64_t{1}, int64_t{2}),
      true,
      nullptr,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{4},
      sexp(int64_t{1}, int64_t{2}),
      true,
      nullptr,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{5},
      sexp(int64_t{1}),
      true,
      nullptr,
      int64_t{4},
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}),
      true,
      true,
      int64_t{4},
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    return xa_be_a64_leaf_transfer(
      ins,
      defs,
      int64_t{3},
      nullptr,
      nullptr,
      true,
      int64_t{2},
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), "rt_val_t")) {
      return xa_be_a64_leaf_transfer(
        ins,
        defs,
        int64_t{3},
        nullptr,
        nullptr,
        true,
        nullptr,
        int64_t{0}
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{4},
      nullptr,
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      al_sym("fpr"),
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{3},
      nullptr,
      sexp(int64_t{2}),
      nullptr,
      al_sym("fpr"),
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{5},
      nullptr,
      sexp(int64_t{2}, int64_t{3}, int64_t{4}),
      nullptr,
      al_sym("fpr"),
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{3},
      sexp(int64_t{2}),
      nullptr,
      true,
      al_sym("fpr"),
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{3},
      nullptr,
      sexp(int64_t{2}),
      nullptr,
      al_sym("gpr"),
      nullptr,
      int64_t{0}
    );
  } else if (al_equal(xar_case_k, al_sym("fcmp-d"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{3},
      nullptr,
      sexp(int64_t{1}, int64_t{2}),
      nullptr,
      nullptr,
      nullptr,
      int64_t{15728640}
    );
  } else if (al_equal(xar_case_k, al_sym("fcsel-d"))) {
    return xa_be_a64_leaf_ftransfer(
      ins,
      defs,
      int64_t{5},
      nullptr,
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      al_sym("fpr"),
      int64_t{4},
      int64_t{0}
    );
  } else {
    return al_sym("fail");
  }
}

/// Locate the direct branch label; all other instructions fall through or return.
[[nodiscard]] AlVal xa_be_a64_leaf_branch_pos(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("b"))) {
    return int64_t{1};
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return int64_t{3};
  } else {
    return nullptr;
  }
}

/// Prove reachable instructions and join their definitely initialized GPRs and
/// individual NZCV bits by intersection. Flags and scratch cannot come from C,
/// a removed check, or only one predecessor. Back edges must satisfy the same
/// proof; a branch outside the clone or a reachable falloff fails closed.
[[nodiscard]] AlVal xa_be_a64_leaf_mir_ok_p(auto code, auto labels, auto wl, auto seen, auto ret_ty) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto pc = al_head(al_head(wl));
    const auto incoming = al_tail(al_head(wl));
    const auto old = al_get(seen, pc);
    const auto defs = al_if(al_is_null(old), [&]() { return incoming; }, [&]() { return (old & incoming); });
    if (al_is_null(pc) || (pc >= al_len(code))) {
      return al_sym("fail");
    } else if (al_equal(defs, old)) {
      return xa_be_a64_leaf_mir_ok_p(code, labels, al_tail(wl), seen, ret_ty);
    } else {
      const auto ins = al_at(code, pc);
      const auto op = al_head(ins);
      const auto dst = xa_be_a64_leaf_branch_pos(op);
      const auto next = xa_be_a64_leaf_mins(ins, defs);
      const auto target = al_if(al_truthy(dst), [&]() { return al_get(labels, al_nth(dst, ins)); }, [&]() { return nullptr; });
      const auto seen1 = al_put(seen, pc, defs);
      if (al_eq(next, al_sym("fail")) || (al_truthy(dst) && al_is_null(target))) {
        return al_sym("fail");
      } else if (al_eq(op, al_sym("ret"))) {
        if (al_truthy([&]() -> AlVal {
          if (al_equal(ret_ty, "void")) {
            return true;
          } else if (al_equal(ret_ty, "f64")) {
            return xa_be_a64_leaf_fread_p(int64_t{0}, defs);
          } else {
            return xa_be_a64_leaf_read_p(int64_t{0}, defs, nullptr);
          }
        }())) {
          return xa_be_a64_leaf_mir_ok_p(code, labels, al_tail(wl), seen1, ret_ty);
        } else {
          return al_sym("fail");
        }
      } else {
        return xa_be_a64_leaf_mir_ok_p(
          code,
          labels,
          [&]() -> AlVal {
            const auto fall = al_if(al_eq(op, al_sym("b")), [&]() { return al_tail(wl); }, [&]() { return al_cons(al_cons(al_fx_add(pc, int64_t{1}), next), al_tail(wl)); });
            if (al_truthy(dst)) {
              return al_cons(al_cons(target, next), fall);
            } else {
              return fall;
            }
          }(),
          seen1,
          ret_ty
        );
      }
    }
  }
}

/// Allocate private labels by instruction index, independent of source spelling.
[[nodiscard]] AlVal xa_be_a64_leaf_label(auto pfx, auto pc) {
  return al_cat(pfx, al_str(pc));
}

/// Copy only verified instructions. Short local branches are in range by the
/// clone size cap; no linker veneers or encoder scratch operands are needed.
[[nodiscard]] AlVal xa_be_a64_leaf_emit(auto code, auto i, auto labels, auto seen, auto pfx, auto ret_ty, auto acc) {
  if (i >= al_len(code)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_at(code, i);
    const auto op = al_head(ins);
    const auto pos = xa_be_a64_leaf_branch_pos(op);
    const auto l = al_if(al_truthy(pos), [&]() { return xa_be_a64_leaf_label(pfx, al_get(labels, al_nth(pos, ins))); }, [&]() { return nullptr; });
    const auto a = [&]() -> AlVal {
      if (!(al_has(seen, i))) {
        return acc;
      } else if (al_eq(op, al_sym("lbl"))) {
        return al_cons(al_list(al_sym("lbl"), xa_be_a64_leaf_label(pfx, i)), acc);
      } else if (al_eq(op, al_sym("b"))) {
        return al_cons(al_list(al_sym("b"), l), acc);
      } else if (al_truthy(xa_be_a64_in_list_p(
        op,
        sexp(
          al_sym("bcond"),
          al_sym("bcond-far"),
          al_sym("cbz"),
          al_sym("cbnz"),
          al_sym("cbz-far"),
          al_sym("cbnz-far")
        )
      ))) {
        return al_cons(al_list(
          [&]() -> AlVal {
            const auto xar_case_k = op;
            if (al_equal(xar_case_k, al_sym("bcond-far"))) {
              return al_sym("bcond");
            } else if (al_equal(xar_case_k, al_sym("cbz-far"))) {
              return al_sym("cbz");
            } else if (al_equal(xar_case_k, al_sym("cbnz-far"))) {
              return al_sym("cbnz");
            } else {
              return op;
            }
          }(),
          al_nth(int64_t{1}, ins),
          l
        ), acc);
      } else if (!al_is_null(pos)) {
        return al_cons(al_list(
          (al_truthy(xa_be_a64_in_list_p(op, sexp(al_sym("tbz"), al_sym("tbz-far")))) ? al_sym("tbz") : al_sym("tbnz")),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          l
        ), acc);
      } else if (al_eq(op, al_sym("ret"))) {
        return al_cons(ins, [&]() -> AlVal {
          if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
            return al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}), acc);
          } else if (al_equal(ret_ty, "bool")) {
            return al_cons(sexp(al_sym("cset"), int64_t{0}, "ne"), al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}), acc));
          } else {
            return acc;
          }
        }());
      } else {
        return al_cons(ins, acc);
      }
    }();
    return xa_be_a64_leaf_emit(code, al_fx_add(i, int64_t{1}), labels, seen, pfx, ret_ty, a);
  }
}

/// Omit only the exact single-value return bookkeeping, which the C ABI cannot
/// observe. Its reads and all other TC stores remain forbidden.
[[nodiscard]] AlVal xa_be_a64_leaf_strip_mv(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
    return xa_be_a64_leaf_strip_mv(al_tail(xs), acc);
  } else {
    return xa_be_a64_leaf_strip_mv(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
/// `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
/// stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
[[nodiscard]] AlVal xa_be_a64_leaf_strip_dbg(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_is_str(al_nth(int64_t{1}, al_head(xs))) &&
    al_truthy(xa_dw_prefix_p(al_nth(int64_t{1}, al_head(xs)), "xdbg_"))) {
    return xa_be_a64_leaf_strip_dbg(al_tail(xs), acc);
  } else {
    return xa_be_a64_leaf_strip_dbg(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly.
[[nodiscard]] AlVal xa_be_a64_leaf_clone_fp(auto ir, auto flbl, auto c_sym, auto fixr, auto ngpr, auto nfpr, auto ret_ty) {
  const auto rest = al_if((al_is_pair(ir) && al_equal(al_head(ir), al_list(al_sym("lbl"), flbl))), [&]() { return xa_be_a64_leaf_strip_dbg(al_tail(ir), nullptr); }, [&]() { return al_sym("fail"); });
  if ((!(al_eq(rest, al_sym("fail")))) && (xa_list_len(rest) <= int64_t{2048})) {
    const auto body = xa_be_a64_leaf_strip_head(
      xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest), nullptr),
      fixr,
      nullptr
    );
    const auto labels = xa_be_a64_leaf_labels(body, int64_t{0}, AlMap{}, al_put(AlMap{}, al_str(flbl), true));
    const auto code = xa_air_list_to_vec(body);
    const auto init_defs = (al_fx_sub(al_shl(int64_t{1}, ngpr), int64_t{1}) | al_shl(al_fx_sub(al_shl(int64_t{1}, nfpr), int64_t{1}), int64_t{24}));
    const auto seen = [&]() -> AlVal {
      if (al_eq(labels, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_a64_leaf_mir_ok_p(
          code,
          labels,
          al_list(al_cons(int64_t{0}, init_defs)),
          AlMap{},
          ret_ty
        );
      }
    }();
    if (al_eq(seen, al_sym("fail"))) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_emit(
        code,
        int64_t{0},
        labels,
        seen,
        al_cat(".Llf_a64_", al_str(al_len(c_sym)), "_", c_sym, "_"),
        ret_ty,
        al_list(al_list(al_sym("lbl"), al_cat(".Lleaf_a64_", c_sym)))
      );
    }
  } else {
    return nullptr;
  }
}

/// Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export.
[[nodiscard]] AlVal xa_be_a64_leaf_clone(auto ir, auto flbl, auto c_sym, auto fixr, auto nargs, auto ret_ty) {
  return xa_be_a64_leaf_clone_fp(ir, flbl, c_sym, fixr, nargs, int64_t{0}, ret_ty);
}

/// Reject out-of-range integer/pointer args before touching any incoming C
/// register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
[[nodiscard]] AlVal xa_be_a64_leaf_check_args(auto ps, auto i, auto slow, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(ps));
    if (al_equal(fty, "f64")) {
      return xa_be_a64_leaf_check_args(al_tail(ps), i, slow, acc);
    } else {
      const auto a = [&]() -> AlVal {
        if (al_equal(fty, "i64") || al_equal(fty, "int")) {
          return al_cons(al_list(al_sym("bcond"), "ne", slow), al_cons(al_list(al_sym("cmp-r"), i, int64_t{9}), al_cons(al_list(al_sym("sbfm"), int64_t{9}, i, int64_t{0}, int64_t{60}), acc)));
        } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56")) {
          return al_cons(al_list(al_sym("cbnz"), int64_t{9}, slow), al_cons(al_list(
            al_sym("ubfm"),
            int64_t{9},
            i,
            (al_equal(fty, "leaf-ptr56") ? int64_t{56} : int64_t{60}),
            int64_t{63}
          ), acc));
        } else {
          return acc;
        }
      }();
      return xa_be_a64_leaf_check_args(al_tail(ps), al_fx_add(i, int64_t{1}), slow, a);
    }
  }
}

/// Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`).
[[nodiscard]] AlVal xa_be_a64_leaf_tag_args(auto ps, auto i, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(ps));
    if (al_equal(fty, "f64")) {
      return xa_be_a64_leaf_tag_args(al_tail(ps), i, acc);
    } else {
      const auto a = [&]() -> AlVal {
        if (al_equal(fty, "bool")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("adr-ldr-x"), int64_t{9}, "rt_val_t"), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("tst-bm"), i, int64_t{0}, int64_t{7}), _x_th_3);
          return al_cons(al_list(al_sym("csel"), i, int64_t{9}, int64_t{10}, "ne"), _x_th_4);
        } else if (al_equal(fty, "i32")) {
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{60}), al_cons(al_list(al_sym("sbfm"), i, i, int64_t{0}, int64_t{31}), acc));
        } else if (al_equal(fty, "u32")) {
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{31}), acc);
        } else if (al_equal(fty, "leaf-raw64")) {
          return acc;
        } else if (al_equal(fty, "leaf-rawbool")) {
          return al_cons(al_list(al_sym("cset"), i, "ne"), al_cons(al_list(al_sym("tst-bm"), i, int64_t{0}, int64_t{7}), acc));
        } else {
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{60}), acc);
        }
      }();
      return xa_be_a64_leaf_tag_args(al_tail(ps), al_fx_add(i, int64_t{1}), a);
    }
  }
}

/// Acquire publication of the lifecycle state before observing library globals.
/// All fallback branches precede argument changes; the original C ABI frame and
/// argument registers are untouched. Use direct page relocations to local data.
[[nodiscard]] AlVal xa_be_a64_leaf_entry(auto c_sym, auto params, auto clone, auto general) {
  return xa_be_a64_leaf_entry_tags(c_sym, params, clone, general, nullptr);
}

/// Tag-aware AArch64 leaf entry: representation tags (nil for the int-only paths) pick each argument's check/packing.
[[nodiscard]] AlVal xa_be_a64_leaf_entry_tags(auto c_sym, auto params0, auto clone, auto general, auto tags) {
  const auto params = xa_be_leaf_entry_params(params0, tags);
  const auto slow = xa_be_leaf_slow_lbl(c_sym);
  const auto guards = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), c_sym));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_init_state"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldar-x"), int64_t{9}, int64_t{9}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{1}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "ne", slow), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_err_active"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldar-x"), int64_t{9}, int64_t{9}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, slow), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("adr-lbl"), int64_t{9}, "rt_lib_init_errbuf"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldar-b"), int64_t{9}, int64_t{9}), _x_th_9);
    return al_cons(al_list(al_sym("cbnz"), int64_t{9}, slow), _x_th_10);
  }();
  const auto entry = xa_be_a64_leaf_tag_args(
    params,
    int64_t{0},
    xa_be_a64_leaf_check_args(params, int64_t{0}, slow, guards)
  );
  return xa_rev_prepend(
    entry,
    al_cons(al_list(al_sym("lbl"), xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(clone, al_cons(al_list(al_sym("lbl"), slow), al_tail(general))))
  );
}

/// Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`).
[[nodiscard]] AlVal xa_be_a64_leaf_first_lbl(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_eq(al_head(al_head(ir)), al_sym("lbl")) &&
    al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return al_nth(int64_t{1}, al_head(ir));
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy(xa_be_x64_leaf_in_p(
      al_head(al_head(ir)),
      sexp(
        al_sym("align"),
        al_sym("align8"),
        al_sym("align16"),
        al_sym("align32"),
        al_sym("p2align")
      )
    ))) {
    return xa_be_a64_leaf_first_lbl(al_tail(ir));
  } else {
    return nullptr;
  }
}

/// Pair each AIR function with its emitted AArch64 body, keyed by the backend
/// entry label so the C declaration cannot pick a different implementation.
[[nodiscard]] AlVal xa_be_a64_leaf_index(auto funcs, auto irs, auto idx) {
  if (al_is_null(funcs) || al_is_null(irs)) {
    return idx;
  } else {
    const auto ir = al_head(irs);
    const auto l = xa_be_a64_leaf_first_lbl(ir);
    return xa_be_a64_leaf_index(
      al_tail(funcs),
      al_tail(irs),
      al_if(al_is_str(l), [&]() { return al_put(idx, l, al_if(al_has(idx, l), [&]() { return nullptr; }, [&]() { return al_cons(al_head(funcs), ir); })); }, [&]() { return idx; })
    );
  }
}

/// Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
/// `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
/// lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
[[nodiscard]] AlVal xa_be_a64_leaf_clone_try_tags(auto d, auto flbl, auto idx) {
  const auto hit = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(idx, flbl); });
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto ps = xa_ffi_exp_params(d);
  const auto rt = al_str(xa_ffi_exp_ret(d));
  const auto has_f64 = al_or(al_equal(rt, "f64"), [&]() -> AlVal { return xa_be_leaf_has_f64_p(ps); });
  const auto ok_hdr = al_and(
    al_is_pair(hit),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_leaf_sig_ok_p(ps, rt, int64_t{0}),
        [&]() -> AlVal {
          return al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))));
        }
      );
    }
  );
  if (!al_truthy(ok_hdr)) {
    return nullptr;
  } else if (al_truthy(has_f64)) {
    const auto u = xa_be_leaf_unbox_air_tags(al_head(hit), ps, rt);
    const auto cl = al_if((al_is_null(u) || al_truthy(xa_be_leaf_fn_has_bail_p(al_head(u)))), [&]() { return nullptr; }, [&]() { return xa_be_a64_leaf_compile_clone_tags(al_head(u), flbl, c_sym, ps, al_tail(u)); });
    if (al_is_null(cl)) {
      return nullptr;
    } else {
      return al_cons(cl, al_tail(u));
    }
  } else if (al_truthy(xa_be_x64_leaf_air_ok_p(al_head(hit), ps, rt))) {
    const auto cl = xa_be_a64_leaf_clone(
      al_tail(hit),
      flbl,
      c_sym,
      xa_be_a64_leaf_fix_regs(ps, int64_t{0}, nullptr),
      xa_list_len(ps),
      rt
    );
    if (al_is_null(cl)) {
      return nullptr;
    } else {
      return al_cons(cl, nullptr);
    }
  } else {
    return nullptr;
  }
}

/// Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags).
[[nodiscard]] AlVal xa_be_a64_leaf_clone_try(auto d, auto flbl, auto idx) {
  const auto r = xa_be_a64_leaf_clone_try_tags(d, flbl, idx);
  if (al_is_pair(r) && al_truthy(xa_be_leaf_legacy_tags_p(al_tail(r)))) {
    return al_head(r);
  } else {
    return nullptr;
  }
}

/// Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3).
[[nodiscard]] AlVal xa_be_a64_leaf_tramp_td(auto d, auto flbl, auto idx, auto general, auto td) {
  return xa_be_a64_leaf_tramp3_try_td(d, flbl, idx, general, td);
}

/// Legacy 4-arg entry defaulting target descriptor to aarch64-linux.
[[nodiscard]] AlVal xa_be_a64_leaf_tramp(auto d, auto flbl, auto idx, auto general) {
  return xa_be_a64_leaf_tramp_td(d, flbl, idx, general, nullptr);
}

/// Common entry shape for MIR mutation cases, with a genuinely dead failure block.
[[nodiscard]] AlVal xa_be_a64_leaf_st_ir(auto mid) {
  return xa_append_fast(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
      sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
      sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
      sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
      sexp(al_sym("bcond"), "ne", int64_t{91})
    ),
    xa_append_fast(
      mid,
      sexp(
        sexp(al_sym("lbl"), int64_t{91}),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("bl"), "rt_err_i64_val"),
        sexp(al_sym("brk"), int64_t{0})
      )
    )
  );
}

/// Assert a table of expected clone decisions without ever assembling illicit IR.
[[nodiscard]] AlVal xa_be_a64_leaf_st_mir(auto cases, auto n) {
  if (al_is_null(cases)) {
    return n;
  } else {
    const auto row = al_head(cases);
    const auto body = al_nth(int64_t{2}, row);
    const auto ir = al_if(al_eq(al_head(al_head(body)), al_sym("lbl")), [&]() { return body; }, [&]() { return xa_be_a64_leaf_st_ir(body); });
    const auto out = xa_be_a64_leaf_clone(ir, "f", "test", sexp(int64_t{0}), int64_t{2}, "i64");
    const auto ok = (!al_is_null(out));
    if (al_equal(ok, al_nth(int64_t{1}, row))) {
      return xa_be_a64_leaf_st_mir(al_tail(cases), al_fx_add(n, int64_t{1}));
    } else {
      throw std::runtime_error(al_str(al_cat("A64 leaf MIR selftest: ", al_str(al_head(row)), " got ", al_str(out))));
    }
  }
}

/// Parse an AIR-L mutation with the native reader and apply the A64 proof.
[[nodiscard]] AlVal xa_be_a64_leaf_st_air(auto source, auto params, auto rt) {
  const auto pr = xa_air_parse_str(source);
  if (al_truthy(xa_air_err_p(pr))) {
    throw std::runtime_error(al_str(al_cat("A64 leaf AIR selftest parse failed: ", al_str(al_tail(pr)))));
  } else {
    return xa_be_a64_leaf_air_ok_p(al_head(xa_air_mod_funcs(al_tail(pr))), params, rt);
  }
}

/// Exercise invalid ABI reads, frame and memory effects, label collisions, and
/// stale NZCV/scratch across branches, as well as the shared AIR fixnum proof.
[[nodiscard]] AlVal xa_be_a64_leaf_selftest() {
  const auto nm = xa_be_a64_leaf_st_mir(
    sexp(
      sexp(
        al_sym("add"),
        true,
        sexp(
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(al_sym("ret"), true, sexp(sexp(al_sym("ret")))),
      sexp(
        al_sym("safe-t-load"),
        true,
        sexp(sexp(al_sym("adr-ldr-x"), int64_t{0}, "rt_val_t"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("wrong-pc-load"),
        nullptr,
        sexp(sexp(al_sym("adr-ldr-x"), int64_t{0}, "some_data"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("other-t-load"),
        nullptr,
        sexp(
          sexp(al_sym("adrp-ldr-lbl"), int64_t{0}, "rt_val_t", int64_t{64}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(al_sym("call"), nullptr, sexp(sexp(al_sym("bl"), "rt_f"), sexp(al_sym("ret")))),
      sexp(al_sym("blr"), nullptr, sexp(sexp(al_sym("blr"), int64_t{0}), sexp(al_sym("ret")))),
      sexp(al_sym("indirect"), nullptr, sexp(sexp(al_sym("br"), int64_t{0}))),
      sexp(
        al_sym("syscall"),
        nullptr,
        sexp(sexp(al_sym("svc"), int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(al_sym("break"), nullptr, sexp(sexp(al_sym("brk"), int64_t{0}))),
      sexp(
        al_sym("divide"),
        nullptr,
        sexp(sexp(al_sym("udiv"), int64_t{0}, int64_t{0}, int64_t{1}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("fp-ok"),
        true,
        sexp(
          sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{1}),
          sexp(al_sym("fadd-d"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("fmov-xd"), int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("fp-callee-save"),
        nullptr,
        sexp(sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{1}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("fp-uninit"),
        nullptr,
        sexp(sexp(al_sym("fadd-d"), int64_t{0}, int64_t{0}, int64_t{1}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("fp-mem"),
        nullptr,
        sexp(sexp(al_sym("ldr-d"), int64_t{0}, int64_t{1}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("tls"),
        nullptr,
        sexp(sexp(al_sym("mrs-tpidr"), int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("store"),
        nullptr,
        sexp(sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("load"),
        nullptr,
        sexp(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("atomic"),
        nullptr,
        sexp(sexp(al_sym("ldar-x"), int64_t{0}, int64_t{1}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("mv-load"),
        nullptr,
        sexp(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{28}, int64_t{224}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("mv-write"),
        nullptr,
        sexp(sexp(al_sym("str-x"), int64_t{0}, int64_t{28}, int64_t{224}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("callee-save"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("callee-read"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{27}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("tc"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{28}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("x18"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{18}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("x18-write"),
        nullptr,
        sexp(sexp(al_sym("movz"), int64_t{18}, int64_t{0}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("x29"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{29}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("x30"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{30}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("sp-src"),
        nullptr,
        sexp(sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("sp-dst"),
        nullptr,
        sexp(sexp(al_sym("sub-i"), int64_t{31}, int64_t{0}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("sp-cmp"),
        nullptr,
        sexp(sexp(al_sym("cmp-i"), int64_t{31}, int64_t{0}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("zr-select"),
        true,
        sexp(
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{31}, "ne"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("stack-scratch-read"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("ip1-read"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{17}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("ip0-defined"),
        true,
        sexp(
          sexp(al_sym("adr-ldr-x"), int64_t{16}, "rt_val_t"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("ip1-defined"),
        true,
        sexp(
          sexp(al_sym("movz"), int64_t{17}, int64_t{8}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{17}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("caller-scratch-read"),
        nullptr,
        sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("partial-write"),
        nullptr,
        sexp(
          sexp(al_sym("movk"), int64_t{2}, int64_t{12}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("scratch-defined"),
        true,
        sexp(
          sexp(al_sym("movz"), int64_t{9}, int64_t{12}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{9}, int64_t{4}, int64_t{16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("scratch-join"),
        nullptr,
        sexp(
          sexp(al_sym("cbz"), int64_t{0}, int64_t{10}),
          sexp(al_sym("movz"), int64_t{9}, int64_t{12}, int64_t{0}),
          sexp(al_sym("lbl"), int64_t{10}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-label"),
        nullptr,
        sexp(
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("cset"), int64_t{0}, "eq"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-shift"),
        nullptr,
        sexp(
          sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("cset"), int64_t{0}, "cs"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-carry"),
        nullptr,
        sexp(
          sexp(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{8}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{0}, int64_t{1}, "cs"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-nv"),
        nullptr,
        sexp(sexp(al_sym("cset"), int64_t{0}, "ge"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("flags-v"),
        nullptr,
        sexp(sexp(al_sym("cset"), int64_t{0}, "vs"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("flags-jump"),
        nullptr,
        sexp(
          sexp(al_sym("b"), int64_t{2}),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("csinc"), int64_t{0}, int64_t{0}, int64_t{1}, "le"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-cbz-taken"),
        nullptr,
        sexp(
          sexp(al_sym("cbz"), int64_t{0}, int64_t{2}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("cset"), int64_t{0}, "hi"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-tbz-fallthrough"),
        nullptr,
        sexp(
          sexp(al_sym("tbz"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cset"), int64_t{0}, "ls"),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-join"),
        nullptr,
        sexp(
          sexp(al_sym("cbnz"), int64_t{0}, int64_t{2}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("cset"), int64_t{0}, "ne"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-loop"),
        nullptr,
        sexp(
          sexp(al_sym("nop")),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("cset"), int64_t{0}, "mi"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("b"), int64_t{2})
        )
      ),
      sexp(
        al_sym("flags-branch"),
        nullptr,
        sexp(
          sexp(al_sym("bcond"), "ne", int64_t{2}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-ccmp"),
        nullptr,
        sexp(
          sexp(al_sym("ccmp-i"), int64_t{0}, int64_t{0}, int64_t{4}, "eq"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("flags-new"),
        true,
        sexp(
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("b"), int64_t{2}),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{4}, "eq"),
          sexp(al_sym("cset"), int64_t{0}, "vs"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("tst-defines-cv"),
        true,
        sexp(
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("cset"), int64_t{0}, "hs"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("reach-trap"),
        nullptr,
        sexp(sexp(al_sym("cbz"), int64_t{0}, int64_t{91}), sexp(al_sym("ret")))
      ),
      sexp(al_sym("branch-ext"), nullptr, sexp(sexp(al_sym("b"), "elsewhere"))),
      sexp(al_sym("branch-entry"), nullptr, sexp(sexp(al_sym("b"), "f"))),
      sexp(al_sym("branch-entry-alias"), nullptr, sexp(sexp(al_sym("b"), al_sym("f")))),
      sexp(
        al_sym("branch-missing"),
        nullptr,
        sexp(sexp(al_sym("tbz"), int64_t{0}, int64_t{0}, int64_t{77}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("branch-local"),
        true,
        sexp(
          sexp(al_sym("tbnz-far"), int64_t{0}, int64_t{63}, int64_t{2}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("neg-r"), int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("loop"),
        true,
        sexp(
          sexp(al_sym("nop")),
          sexp(al_sym("lbl"), "loop"),
          sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("cbnz"), int64_t{0}, "loop"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("dup-label"),
        nullptr,
        sexp(sexp(al_sym("ret")), sexp(al_sym("lbl"), int64_t{91}), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("dup-spelling"),
        nullptr,
        sexp(sexp(al_sym("ret")), sexp(al_sym("lbl"), "91"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("dup-entry"),
        nullptr,
        sexp(sexp(al_sym("ret")), sexp(al_sym("lbl"), al_sym("f")), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("wrong-entry"),
        nullptr,
        sexp(sexp(al_sym("lbl"), "g"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("no-return"),
        nullptr,
        sexp(sexp(al_sym("lbl"), "f"), sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}))
      ),
      sexp(
        al_sym("flag-after-stack"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
          sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
          sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
          sexp(al_sym("cset"), int64_t{0}, "eq"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("stack-late"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
          sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
          sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("tag-copy"),
        true,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", int64_t{91}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{91}),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      sexp(
        al_sym("tag-killed"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", int64_t{91}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{91}),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      sexp(
        al_sym("tag-late"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("lbl"), int64_t{2}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", int64_t{91}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{91}),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      sexp(
        al_sym("tag-other-mask"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{3}),
          sexp(al_sym("bcond"), "ne", int64_t{91}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{91}),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      sexp(
        al_sym("dbg-labels-transparent"),
        true,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("lbl"), "xdbg_f_0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
          sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
          sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
          sexp(al_sym("lbl"), "xdbg_f_1"),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", int64_t{91}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), int64_t{91}),
          sexp(al_sym("brk"), int64_t{0})
        )
      ),
      sexp(
        al_sym("dbg-branch-fails"),
        nullptr,
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("lbl"), "xdbg_f_0"),
          sexp(al_sym("b"), "xdbg_f_0")
        )
      )
    ),
    int64_t{0}
  );
  const auto ip = sexp(al_cons("x", "i64"));
  const auto bp = sexp(al_cons("x", "bool"));
  const auto ii = sexp(al_cons("n", "i64"), al_cons("a", "i64"));
  const auto ib = sexp(al_cons("n", "i64"), al_cons("a", "bool"));
  const auto id = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
  const auto retnil = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (h.const nil)) (ret v))))";
  const auto loop = xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a");
  const auto na = xa_be_x64_leaf_st_loop(
    al_list(
      al_list("A-id", xa_be_a64_leaf_st_air(id, ip, "i64"), true),
      al_list("A-bool", xa_be_a64_leaf_st_air(id, bp, "bool"), true),
      al_list("A-bool-not-fix", xa_be_a64_leaf_st_air(id, bp, "i64"), nullptr),
      al_list("A-nil-not-fix", xa_be_a64_leaf_st_air(retnil, ip, "i64"), nullptr),
      al_list("A-nil-void", xa_be_a64_leaf_st_air(retnil, ip, "void"), true),
      al_list("A-loop-fix", xa_be_a64_leaf_st_air(loop, ii, "i64"), true),
      al_list("A-loop-unproven", xa_be_a64_leaf_st_air(loop, ib, "i64"), nullptr),
      al_list(
        "A-unboxed",
        xa_be_a64_leaf_st_air(
          "(air-module m (func f ((x i64)) -> (i64) (block entry ((x i64)) (ret x))))",
          ip,
          "i64"
        ),
        nullptr
      ),
      al_list(
        "A-duplicate-block",
        xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), ip, "i64"),
        nullptr
      ),
      al_list(
        "A-duplicate-ssa",
        xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), ip, "i64"),
        nullptr
      ),
      al_list(
        "A-eight-parameters",
        xa_be_a64_leaf_sig_ok_p(
          al_list(
            al_head(ip),
            al_head(ip),
            al_head(ip),
            al_head(ip),
            al_head(ip),
            al_head(ip),
            al_head(ip),
            al_head(ip)
          ),
          "i64",
          int64_t{0}
        ),
        true
      ),
      al_list("A-stack-parameter", xa_be_a64_leaf_sig_ok_p(ip, "i64", int64_t{8}), nullptr),
      al_list(
        "A-range-checked-return",
        xa_be_a64_leaf_sig_ok_p(ip, "u32", int64_t{0}),
        nullptr
      ),
      al_list(
        "A-f64-parameter",
        xa_be_a64_leaf_sig_ok_p(sexp(al_cons("x", "f64")), "f64", int64_t{0}),
        true
      ),
      al_list(
        "A-f32-parameter",
        xa_be_a64_leaf_sig_ok_p(sexp(al_cons("x", "f32")), "void", int64_t{0}),
        nullptr
      )
    ),
    int64_t{0}
  );
  return al_cat("OK ", al_str(al_fx_add(nm, na)));
}

/// Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`.
// local
[[nodiscard]] AlVal xa_a64md_load_q(auto acc, auto vd, auto lo, auto hi) {
  [[maybe_unused]] const auto _x_th_1 = xa_be_a64_emit_imm64_onto(int64_t{9}, lo, acc);
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64_onto(int64_t{10}, hi, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("fmov-dx"), vd, int64_t{9}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("fmov-dx"), int64_t{23}, int64_t{10}), _x_th_3);
  return al_cons(al_list(al_sym("v-zip1-d"), vd, vd, int64_t{23}), _x_th_4);
}

/// Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`.
// local
[[nodiscard]] AlVal xa_a64md_stack_u32s(auto acc, auto ws, auto off) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_a64md_stack_u32s(
      al_cons(al_list(al_sym("str-w"), int64_t{12}, int64_t{31}, off), xa_be_a64_emit_imm64_onto(int64_t{12}, al_head(ws), acc)),
      al_tail(ws),
      (off + int64_t{4})
    );
  }
}

/// Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
/// and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
// local
[[nodiscard]] AlVal xa_a64md_probe_ir(auto lbl) {
  const auto a0 = xa_a64md_stack_u32s(
    al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), al_list(al_list(al_sym("lbl"), lbl))),
    sexp(
      int64_t{1162431553},
      int64_t{1330536270},
      int64_t{1599555679},
      int64_t{1229210957},
      int64_t{3226945}
    ),
    int64_t{0}
  );
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".La_md_ret"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".La_md_env"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".La_md_aux"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".La_md_cmp"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-b"), int64_t{12}, int64_t{10}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-rb"), int64_t{13}, int64_t{31}, int64_t{11}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{13}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "ne", ".La_md_env"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cbz"), int64_t{13}, ".La_md_ret"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{20}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "lo", ".La_md_cmp"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("b"), ".La_md_ret"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("lbl"), ".La_md_aux"), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{9}, int64_t{8}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{16}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".La_md_ret"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{16}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "ne", ".La_md_aux"), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("tbz"), int64_t{11}, int64_t{1}, ".La_md_ret"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{5}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("tbz"), int64_t{11}, int64_t{4}, ".La_md_ret"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".La_md_ret"), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_33);
    return al_cons(sexp(al_sym("ret")), _x_th_34);
  }());
}

/// Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`.
// local
[[nodiscard]] AlVal xa_a64md_crc_fold_mem(auto acc, auto v, auto kv, auto off) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-pmull"), int64_t{4}, v, kv), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-pmull2"), int64_t{6}, v, kv), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-q"), int64_t{7}, int64_t{1}, off), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-eor"), v, int64_t{4}, int64_t{6}), _x_th_4);
  return al_cons(al_list(al_sym("v-eor"), v, v, int64_t{7}), _x_th_5);
}

/// Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`).
// local
[[nodiscard]] AlVal xa_a64md_crc_fold_reg(auto acc, auto src, auto dst, auto kv) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-pmull"), int64_t{4}, src, kv), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-pmull2"), int64_t{7}, src, kv), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-eor"), dst, dst, int64_t{4}), _x_th_3);
  return al_cons(al_list(al_sym("v-eor"), dst, dst, int64_t{7}), _x_th_4);
}

/// Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
/// 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
// local
[[nodiscard]] AlVal xa_a64md_crc32_ieee_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{2}, int64_t{64}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "lo", ".La_crc_short"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{1}, int64_t{32}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{1}, int64_t{48}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("mvn-r"), int64_t{0}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("fmov-dx"), int64_t{4}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{64}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{64}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("cmp-i"), int64_t{2}, int64_t{64}), _x_th_13);
    return al_cons(sexp(al_sym("bcond"), "lo", ".La_crc_f4"), _x_th_14);
  }();
  const auto a1 = al_cons(sexp(al_sym("lbl"), ".La_crc_lp64"), xa_a64md_load_q(a0, int64_t{5}, int64_t{5708721108LL}, int64_t{7631803798LL}));
  const auto a2 = xa_a64md_crc_fold_mem(
    xa_a64md_crc_fold_mem(
      xa_a64md_crc_fold_mem(
        xa_a64md_crc_fold_mem(a1, int64_t{0}, int64_t{5}, int64_t{0}),
        int64_t{1},
        int64_t{5},
        int64_t{16}
      ),
      int64_t{2},
      int64_t{5},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{5},
    int64_t{48}
  );
  const auto a3 = xa_a64md_load_q(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a2;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{64}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{64}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{2}, int64_t{64}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("bcond"), "hs", ".La_crc_lp64"), _x_th_4);
      return al_cons(sexp(al_sym("lbl"), ".La_crc_f4"), _x_th_5);
    }(),
    int64_t{6},
    int64_t{6259578832LL},
    int64_t{3433693342LL}
  );
  const auto a4 = xa_a64md_crc_fold_reg(
    xa_a64md_crc_fold_reg(
      xa_a64md_crc_fold_reg(a3, int64_t{0}, int64_t{1}, int64_t{6}),
      int64_t{1},
      int64_t{2},
      int64_t{6}
    ),
    int64_t{2},
    int64_t{3},
    int64_t{6}
  );
  const auto a4s = xa_a64md_load_q(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a4;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("b"), ".La_crc_lp16"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".La_crc_short"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{1}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("mvn-r"), int64_t{0}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("fmov-dx"), int64_t{4}, int64_t{0}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{4}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_8);
      return al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_9);
    }(),
    int64_t{6},
    int64_t{6259578832LL},
    int64_t{3433693342LL}
  );
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_cons(sexp(al_sym("lbl"), ".La_crc_lp16"), a4s);
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{2}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "lo", ".La_crc_red"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-pmull"), int64_t{4}, int64_t{3}, int64_t{6}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-pmull2"), int64_t{7}, int64_t{3}, int64_t{6}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-q"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{4}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{16}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("b"), ".La_crc_lp16"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".La_crc_red"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("v-movi0"), int64_t{17}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-ext"), int64_t{4}, int64_t{3}, int64_t{17}, int64_t{8}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("v-ext"), int64_t{18}, int64_t{6}, int64_t{17}, int64_t{8}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-pmull"), int64_t{3}, int64_t{3}, int64_t{18}), _x_th_15);
    return al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{4}), _x_th_16);
  }();
  const auto a6 = xa_a64md_load_q(
    xa_a64md_load_q(a5, int64_t{5}, int64_t{5969371428LL}, int64_t{0}),
    int64_t{19},
    int64_t{4294967295LL},
    int64_t{0}
  );
  const auto a7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-ext"), int64_t{4}, int64_t{3}, int64_t{17}, int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{3}, int64_t{3}, int64_t{19}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-pmull"), int64_t{3}, int64_t{3}, int64_t{5}), _x_th_3);
    return al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{4}), _x_th_4);
  }();
  const auto a8 = xa_a64md_load_q(
    xa_a64md_load_q(a7, int64_t{5}, int64_t{8439010881LL}, int64_t{0}),
    int64_t{6},
    int64_t{7976584769LL},
    int64_t{0}
  );
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a8;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-mov"), int64_t{4}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{3}, int64_t{3}, int64_t{19}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-pmull"), int64_t{3}, int64_t{3}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{3}, int64_t{3}, int64_t{19}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("v-pmull"), int64_t{3}, int64_t{3}, int64_t{6}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{4}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-umov-d"), int64_t{0}, int64_t{3}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{32}, int64_t{63}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("mvn-r"), int64_t{0}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_11);
    return al_cons(sexp(al_sym("ret")), _x_th_12);
  }());
}

/// Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
/// Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
// local
[[nodiscard]] AlVal xa_a64md_adler32_ir(auto lbl) {
  const auto a0 = xa_a64md_load_q(
    al_list(al_list(al_sym("lbl"), lbl)),
    int64_t{4},
    int64_t{71777214294589695LL},
    int64_t{71777214294589695LL}
  );
  const auto a1 = xa_a64md_load_q(a0, int64_t{5}, int64_t{2814801307631632LL}, int64_t{562967133683720LL});
  const auto a2 = xa_a64md_load_q(a1, int64_t{6}, int64_t{2533322035888143LL}, int64_t{281487861940231LL});
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{0}, int64_t{0}, int64_t{15}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{16}, int64_t{31}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{65521}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".La_adl_out"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{2}, int64_t{4}, int64_t{63}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{128}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "ls", ".La_adl_k"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{128}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".La_adl_k"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{16}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{6}, int64_t{7}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sub-r"), int64_t{2}, int64_t{2}, int64_t{7}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{4}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("fmov-dx"), int64_t{1}, int64_t{5}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-movi0"), int64_t{2}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("lbl"), ".La_adl_in"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{1}, int64_t{0}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{2}, int64_t{2}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{7}, int64_t{3}, int64_t{4}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("v-ushr"), al_sym("h8"), int64_t{16}, int64_t{3}, int64_t{8}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{17}, int64_t{7}, int64_t{16}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("v-saddlp-s4"), int64_t{17}, int64_t{17}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{0}, int64_t{17}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-mul"), al_sym("h8"), int64_t{18}, int64_t{7}, int64_t{5}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("v-mla"), al_sym("h8"), int64_t{18}, int64_t{16}, int64_t{6}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("v-saddlp-s4"), int64_t{18}, int64_t{18}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{1}, int64_t{1}, int64_t{18}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".La_adl_in"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("v-shl-s4"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("v-addv"), al_sym("s4"), int64_t{0}, int64_t{0}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("v-umov-s"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("v-addv"), al_sym("s4"), int64_t{1}, int64_t{1}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("v-umov-s"), int64_t{5}, int64_t{1}, int64_t{0}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("udiv"), int64_t{9}, int64_t{4}, int64_t{8}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("msub"), int64_t{4}, int64_t{9}, int64_t{8}, int64_t{4}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("udiv"), int64_t{9}, int64_t{5}, int64_t{8}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("msub"), int64_t{5}, int64_t{9}, int64_t{8}, int64_t{5}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("cbnz"), int64_t{2}, ".La_adl_out"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{1}, int64_t{1}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("madd"), int64_t{0}, int64_t{5}, int64_t{9}, int64_t{4}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_44);
    return al_cons(sexp(al_sym("ret")), _x_th_45);
  }());
}

/// Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name.
[[nodiscard]] AlVal xa_a64_media_leaf_ir(auto fname, auto lbl) {
  const auto r4 = xa_a64_r4_media_leaf_ir(fname, lbl);
  if (!al_is_null(r4)) {
    return r4;
  } else if (al_equal(fname, "rt_media_hw_probe")) {
    return xa_a64md_probe_ir(lbl);
  } else if (al_equal(fname, "rt_crc32_ieee_hw")) {
    return xa_a64md_crc32_ieee_ir(lbl);
  } else if (al_equal(fname, "rt_adler32_hw")) {
    return xa_a64md_adler32_ir(lbl);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-a64-media-leaf-ir: unknown a64-media-hw leaf ", fname)));
  }
}

