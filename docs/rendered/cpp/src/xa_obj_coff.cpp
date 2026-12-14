// [Alien pure view (cpp) | 149 fns, 0 structs | 2 effectful]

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

[[nodiscard]] AlVal xa_obj_coff_push_dw_syms(auto dsecs, auto secn, auto str_rev, auto str_off, auto acc, auto names_rev);
[[nodiscard]] AlVal xa_obj_coff_layout_dw(auto dsecs, auto pos, auto acc);
[[nodiscard]] AlVal xa_obj_coff_push_dw_shdrs(auto names, auto lays, auto acc);
[[nodiscard]] AlVal xa_obj_coff_push_dw_bodies(auto dsecs, auto lays, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_emit_tramp_tags(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err, auto clone, auto td, auto tags);
[[nodiscard]] AlVal xa_be_x64_leaf_compile_clone_tags(auto lfn, auto flbl, auto c_sym, auto params, auto tags, auto win64_p, auto td);
[[nodiscard]] AlVal xa_be_x64_leaf_fix_regs_tags(auto eps, auto regs, auto gi, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_compile_clone(auto lfn, auto flbl, auto c_sym, auto params, auto ret_ty, auto win64_p, auto td);
[[nodiscard]] AlVal xa_be_leaf_ut_ops_succs(auto ops, auto blkidx, auto wl);
[[nodiscard]] AlVal xa_be_leaf_ut_try_clamp_ev(auto b2, auto c1, auto wt1, auto ev_op, auto insts, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok);
[[nodiscard]] AlVal xa_be_leaf_ut_scan_conj_roots(auto insts, auto i, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok);
[[nodiscard]] AlVal xa_be_leaf_untag_min_clamp_air(auto fn);

/// Return byte length of a raw section payload (list of byte ints or binary string).
[[nodiscard]] AlVal xa_obj_coff_payload_len(auto payload) {
  if (al_is_str(payload)) {
    return al_len(payload);
  } else {
    return xa_list_len(payload);
  }
}

/// Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off.
[[nodiscard]] AlVal xa_obj_coff_patch_u32(auto m, auto off, auto val) {
  const auto u = al_if((val < int64_t{0}), [&]() { return (val + int64_t{4294967296LL}); }, [&]() { return val; });
  const auto m0 = al_put(m, off, (u & int64_t{255}));
  const auto m1 = al_put(m0, al_fx_add(off, int64_t{1}), (al_shr(u, int64_t{8}) & int64_t{255}));
  const auto m2 = al_put(m1, al_fx_add(off, int64_t{2}), (al_shr(u, int64_t{16}) & int64_t{255}));
  return al_put(m2, al_fx_add(off, int64_t{3}), (al_shr(u, int64_t{24}) & int64_t{255}));
}

/// Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off.
[[nodiscard]] AlVal xa_obj_coff_patch_u64(auto m, auto off, auto val) {
  const auto u = al_if((val < int64_t{0}), [&]() { return (val + al_big_int("18446744073709551616")); }, [&]() { return val; });
  const auto lo = al_mod(u, int64_t{4294967296LL});
  const auto hi = al_mod(al_div((u - lo), int64_t{4294967296LL}), int64_t{4294967296LL});
  const auto m1 = xa_obj_coff_patch_u32(m, off, lo);
  return xa_obj_coff_patch_u32(m1, al_fx_add(off, int64_t{4}), hi);
}

/// Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m.
[[nodiscard]] AlVal xa_obj_coff_push_list_patched(auto xs, auto i, auto patch_m, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto b = al_if(al_has(patch_m, i), [&]() { return al_get(patch_m, i); }, [&]() { return (al_head(xs) & int64_t{255}); });
    return xa_obj_coff_push_list_patched(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      patch_m,
      al_cons(b, acc)
    );
  }
}

/// Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m.
[[nodiscard]] AlVal xa_obj_coff_push_str_patched(auto s, auto i, auto n, auto patch_m, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = al_if(al_has(patch_m, i), [&]() { return al_get(patch_m, i); }, [&]() { return al_at(s, i); });
    return xa_obj_coff_push_str_patched(s, al_fx_add(i, int64_t{1}), n, patch_m, al_cons(b, acc));
  }
}

/// Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied.
[[nodiscard]] AlVal xa_obj_coff_push_payload_patched(auto payload, auto patch_m, auto acc) {
  if (al_is_str(payload)) {
    return xa_obj_coff_push_str_patched(payload, int64_t{0}, al_len(payload), patch_m, acc);
  } else {
    return xa_obj_coff_push_list_patched(payload, int64_t{0}, patch_m, acc);
  }
}

/// Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_coff_push_name8(auto s, auto acc) {
  const auto n = al_len(s);
  const auto k = al_if((n > int64_t{8}), [&]() { return int64_t{8}; }, [&]() { return n; });
  const auto a1 = xa_obj_elf_push_str_loop(s, int64_t{0}, k, acc);
  return xa_obj_elf_push_zeros(al_fx_sub(int64_t{8}, k), a1);
}

/// Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off).
[[nodiscard]] AlVal xa_obj_coff_intern_str(auto name, auto str_rev, auto str_off) {
  if (al_len(name) <= int64_t{8}) {
    return al_list(true, int64_t{0}, str_rev, str_off);
  } else {
    const auto n = al_len(name);
    const auto s1 = al_cons(int64_t{0}, xa_obj_elf_push_str_loop(name, int64_t{0}, n, str_rev));
    return al_list(nullptr, str_off, s1, al_fx_add(str_off, al_fx_add(n, int64_t{1})));
  }
}

/// Push one 18-byte COFF symbol table entry onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_coff_push_sym(auto name, auto val, auto sec_num, auto sym_type, auto sclass, auto naux, auto str_rev, auto str_off, auto acc) {
  [[maybe_unused]] const auto _nchk = [&]() -> AlVal {
    if (al_truthy(xa_obj_sym_name_valid_p(name))) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes"));
    }
  }();
  const auto ir = xa_obj_coff_intern_str(name, str_rev, str_off);
  const auto inline_p = al_nth(int64_t{0}, ir);
  const auto soff = al_nth(int64_t{1}, ir);
  const auto nstr_rev = al_nth(int64_t{2}, ir);
  const auto nstr_off = al_nth(int64_t{3}, ir);
  const auto a1 = al_if(al_truthy(inline_p), [&]() { return xa_obj_coff_push_name8(name, acc); }, [&]() { return xa_obj_elf_push_u32(soff, xa_obj_elf_push_u32(int64_t{0}, acc)); });
  const auto a2 = xa_obj_elf_push_u32(val, a1);
  const auto a3 = xa_obj_elf_push_u16((sec_num & int64_t{65535}), a2);
  const auto a4 = xa_obj_elf_push_u16(sym_type, a3);
  const auto a5 = al_cons((naux & int64_t{255}), al_cons((sclass & int64_t{255}), a4));
  return al_list(a5, nstr_rev, nstr_off);
}

/// Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION).
[[nodiscard]] AlVal xa_obj_coff_push_aux_sec(auto sec_len, auto nrelocs, auto sec_num, auto acc) {
  const auto nr16 = al_if((nrelocs >= int64_t{65535}), [&]() { return int64_t{65535}; }, [&]() { return nrelocs; });
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u32(sec_len, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u16(nr16, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_u16(int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_u32(int64_t{0}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_u16(sec_num, _x_th_5);
  return xa_obj_elf_push_zeros(int64_t{4}, _x_th_6);
}

/// Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16).
[[nodiscard]] AlVal xa_obj_coff_push_reloc(auto vaddr, auto sym_idx, auto rtype, auto acc) {
  return xa_obj_elf_push_u16(
    rtype,
    xa_obj_elf_push_u32(sym_idx, xa_obj_elf_push_u32(vaddr, acc))
  );
}

/// Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0).
[[nodiscard]] AlVal xa_obj_coff_push_fhdr(auto nsec, auto sym_off, auto nsyms, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u16(int64_t{34404}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u16(nsec, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_u32(int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_u32(sym_off, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_u32(nsyms, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_elf_push_u16(int64_t{0}, _x_th_6);
  return xa_obj_elf_push_u16(int64_t{0}, _x_th_7);
}

/// Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535.
[[nodiscard]] AlVal xa_obj_coff_push_shdr(auto name, auto raw_sz, auto raw_ptr, auto rel_ptr, auto nrelocs, auto chars, auto acc) {
  const auto ovfl_p = (nrelocs >= int64_t{65535});
  const auto nr16 = al_if(al_truthy(ovfl_p), [&]() { return int64_t{65535}; }, [&]() { return nrelocs; });
  const auto ch = al_if(al_truthy(ovfl_p), [&]() { return (chars + int64_t{16777216}); }, [&]() { return chars; });
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_coff_push_name8(name, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u32(int64_t{0}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_u32(int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_u32(raw_sz, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_u32(raw_ptr, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_elf_push_u32(rel_ptr, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_elf_push_u32(int64_t{0}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_obj_elf_push_u16(nr16, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_obj_elf_push_u16(int64_t{0}, _x_th_9);
  return xa_obj_elf_push_u32(ch, _x_th_10);
}

/// Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe).
[[nodiscard]] AlVal xa_obj_coff_has_post_fp_rsp_p(auto ops, auto seen_fp) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto kind = al_nth(int64_t{0}, al_head(ops));
    if (al_eq(kind, al_sym("set-fpreg"))) {
      return xa_obj_coff_has_post_fp_rsp_p(al_tail(ops), true);
    } else if (al_truthy(seen_fp) && (al_eq(kind, al_sym("push-nonvol")) || al_eq(kind, al_sym("alloc")))) {
      return true;
    } else {
      return xa_obj_coff_has_post_fp_rsp_p(al_tail(ops), seen_fp);
    }
  }
}

/// Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0).
[[nodiscard]] AlVal xa_obj_coff_pick_fpreg_loop(auto ops) {
  if (al_is_null(ops)) {
    return al_cons(int64_t{0}, int64_t{0});
  } else {
    const auto op = al_head(ops);
    if (al_eq(al_nth(int64_t{0}, op), al_sym("set-fpreg"))) {
      return al_cons(al_nth(int64_t{2}, op), al_nth(int64_t{3}, op));
    } else {
      return xa_obj_coff_pick_fpreg_loop(al_tail(ops));
    }
  }
}

/// Determine (frame-reg . frame-off) for a function's UNWIND_INFO header.
[[nodiscard]] AlVal xa_obj_coff_pick_fpreg(auto ops_asc) {
  if (al_truthy(xa_obj_coff_has_post_fp_rsp_p(ops_asc, nullptr))) {
    return al_cons(int64_t{0}, int64_t{0});
  } else {
    return xa_obj_coff_pick_fpreg_loop(ops_asc);
  }
}

/// Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed).
[[nodiscard]] AlVal xa_obj_coff_encode_uop(auto op, auto use_fp_p, auto slots_rev) {
  const auto kind = al_nth(int64_t{0}, op);
  const auto off = (al_nth(int64_t{1}, op) & int64_t{255});
  if (al_eq(kind, al_sym("push-nonvol"))) {
    const auto reg = (al_nth(int64_t{2}, op) & int64_t{15});
    return al_cons((off | al_shl((int64_t{0} | al_shl(reg, int64_t{4})), int64_t{8})), slots_rev);
  } else if (al_eq(kind, al_sym("set-fpreg"))) {
    if (al_truthy(use_fp_p)) {
      return al_cons((off | al_shl(int64_t{3}, int64_t{8})), slots_rev);
    } else {
      return slots_rev;
    }
  } else if (al_eq(kind, al_sym("alloc"))) {
    const auto sz = al_nth(int64_t{2}, op);
    if (!(al_is_int(sz) &&
      (!al_is_f64(sz)) &&
      (sz > int64_t{0}) &&
      (sz <= int64_t{4294967288LL}) &&
      ((sz & int64_t{7}) == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: invalid Win64 unwind alloc size: ", al_str(sz))));
    } else if ((sz >= int64_t{8}) && (sz <= int64_t{128})) {
      const auto info = al_fx_sub(al_shr(sz, int64_t{3}), int64_t{1});
      return al_cons((off | al_shl((int64_t{2} | al_shl(info, int64_t{4})), int64_t{8})), slots_rev);
    } else if (sz <= int64_t{524280}) {
      const auto s0 = (off | al_shl(int64_t{1}, int64_t{8}));
      const auto s1 = al_shr(sz, int64_t{3});
      return al_cons(s1, al_cons(s0, slots_rev));
    } else {
      const auto s0 = (off | al_shl((int64_t{1} | al_shl(int64_t{1}, int64_t{4})), int64_t{8}));
      const auto s1 = (sz & int64_t{65535});
      const auto s2 = (al_shr(sz, int64_t{16}) & int64_t{65535});
      return al_cons(s2, al_cons(s1, al_cons(s0, slots_rev)));
    }
  } else if (al_eq(kind, al_sym("save-xmm128"))) {
    const auto xmm = (al_nth(int64_t{2}, op) & int64_t{15});
    const auto disp = al_nth(int64_t{3}, op);
    if (!(al_is_int(disp) &&
      (!al_is_f64(disp)) &&
      (disp >= int64_t{0}) &&
      (disp <= int64_t{4294967280LL}) &&
      ((disp & int64_t{15}) == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: ", al_str(disp))));
    } else {
      const auto scaled = al_shr(disp, int64_t{4});
      if (scaled <= int64_t{65535}) {
        const auto s0 = (off | al_shl((int64_t{8} | al_shl(xmm, int64_t{4})), int64_t{8}));
        return al_cons(scaled, al_cons(s0, slots_rev));
      } else {
        const auto s0 = (off | al_shl((int64_t{9} | al_shl(xmm, int64_t{4})), int64_t{8}));
        const auto s1 = (disp & int64_t{65535});
        const auto s2 = (al_shr(disp, int64_t{16}) & int64_t{65535});
        return al_cons(s2, al_cons(s1, al_cons(s0, slots_rev)));
      }
    }
  } else {
    return slots_rev;
  }
}

/// Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots.
[[nodiscard]] AlVal xa_obj_coff_encode_uops_loop(auto ops_desc, auto use_fp_p, auto slots_rev) {
  if (al_is_null(ops_desc)) {
    return al_reverse(slots_rev);
  } else {
    return xa_obj_coff_encode_uops_loop(
      al_tail(ops_desc),
      use_fp_p,
      xa_obj_coff_encode_uop(al_head(ops_desc), use_fp_p, slots_rev)
    );
  }
}

/// Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_coff_push_u16_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_coff_push_u16_list(al_tail(xs), xa_obj_elf_push_u16(al_head(xs), acc));
  }
}

/// True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte).
[[nodiscard]] AlVal xa_obj_coff_uop_offs_ok_p(auto ops, auto pro_sz) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_nth(int64_t{1}, al_head(ops));
    return (al_is_int(o) && (o >= int64_t{0}) && (o <= pro_sz));
  }())) {
    return xa_obj_coff_uop_offs_ok_p(al_tail(ops), pro_sz);
  } else {
    return nullptr;
  }
}

/// Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
/// (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
/// otherwise make the OS unwinder misread every frame of that function.
[[nodiscard]] AlVal xa_obj_coff_check_unwind(auto entries, auto prev_end, auto text_sz) {
  if (al_is_null(entries)) {
    return true;
  } else {
    const auto e = al_head(entries);
    const auto st = al_nth(int64_t{1}, e);
    const auto en = al_nth(int64_t{2}, e);
    const auto pro = al_nth(int64_t{3}, e);
    const auto ops = al_nth(int64_t{4}, e);
    const auto nm = al_str(al_nth(int64_t{0}, e));
    if (!(al_is_int(st) && al_is_int(en) && (st >= prev_end) && (st < en) && (en <= text_sz))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: ", nm)));
    } else if (!(al_is_int(pro) &&
      (pro >= int64_t{0}) &&
      (pro <= int64_t{255}) &&
      (pro <= al_fx_sub(en, st)) &&
      al_truthy(xa_obj_coff_uop_offs_ok_p(ops, pro)))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: ", nm)));
    } else if (xa_list_len(xa_obj_coff_encode_uops_loop(al_reverse(ops), true, nullptr)) > int64_t{255}) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: Win64 unwind code count exceeds 255: ", nm)));
    } else {
      return xa_obj_coff_check_unwind(al_tail(entries), en, text_sz);
    }
  }
}

/// Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
/// Section symbol indices: .text = 0, .xdata = 8.
[[nodiscard]] AlVal xa_obj_coff_build_unwind_loop(auto entries, auto xrev, auto xoff, auto prev, auto poff, auto prel_rev) {
  if (al_is_null(entries)) {
    return al_list(al_reverse(xrev), xoff, al_reverse(prev), poff, al_reverse(prel_rev));
  } else {
    const auto ent = al_head(entries);
    const auto fn_start = al_nth(int64_t{1}, ent);
    const auto fn_end = al_nth(int64_t{2}, ent);
    const auto pro_sz = al_nth(int64_t{3}, ent);
    const auto ops_asc = al_nth(int64_t{4}, ent);
    const auto fp_pr = xa_obj_coff_pick_fpreg(ops_asc);
    const auto freg = al_head(fp_pr);
    const auto foff = al_tail(fp_pr);
    const auto use_fp_p = (!(freg == int64_t{0}));
    const auto slots = xa_obj_coff_encode_uops_loop(al_reverse(ops_asc), use_fp_p, nullptr);
    const auto ncodes = xa_list_len(slots);
    const auto odd_p = ((ncodes & int64_t{1}) == int64_t{1});
    const auto uinfo_sz = al_fx_add(int64_t{4}, al_fx_mul(al_if(al_truthy(odd_p), [&]() { return al_fx_add(ncodes, int64_t{1}); }, [&]() { return ncodes; }), int64_t{2}));
    const auto x1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = xrev;
      [[maybe_unused]] const auto _x_th_2 = al_cons(int64_t{1}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons((pro_sz & int64_t{255}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons((ncodes & int64_t{255}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(((freg & int64_t{15}) | al_shl((foff & int64_t{15}), int64_t{4})), _x_th_4);
      return xa_obj_coff_push_u16_list(slots, _x_th_5);
    }();
    const auto x2 = al_if(al_truthy(odd_p), [&]() { return xa_obj_elf_push_u16(int64_t{0}, x1); }, [&]() { return x1; });
    const auto p1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = prev;
      [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u32(fn_start, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u32(fn_end, _x_th_2);
      return xa_obj_elf_push_u32(xoff, _x_th_3);
    }();
    [[maybe_unused]] const auto _x_th_1 = prel_rev;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(poff, int64_t{0}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_fx_add(poff, int64_t{4}), int64_t{0}, int64_t{3}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_fx_add(poff, int64_t{8}), int64_t{8}, int64_t{3}), _x_th_3);
    return xa_obj_coff_build_unwind_loop(
      al_tail(entries),
      x2,
      al_fx_add(xoff, uinfo_sz),
      p1,
      al_fx_add(poff, int64_t{12}),
      _x_th_4
    );
  }
}

/// Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss).
[[nodiscard]] AlVal xa_obj_coff_sec_num(auto sec) {
  if (al_eq(sec, al_sym("text")) || al_equal(sec, "text")) {
    return int64_t{1};
  } else if (al_eq(sec, al_sym("data")) || al_equal(sec, "data")) {
    return int64_t{3};
  } else if (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss")) {
    return int64_t{4};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: unknown section kind: ", al_str(sec))));
  }
}

/// Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6).
[[nodiscard]] AlVal xa_obj_coff_sec_sym_idx(auto sec) {
  if (al_eq(sec, al_sym("text")) || al_equal(sec, "text")) {
    return int64_t{0};
  } else if (al_eq(sec, al_sym("data")) || al_equal(sec, "data")) {
    return int64_t{4};
  } else if (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss")) {
    return int64_t{6};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: unknown section kind: ", al_str(sec))));
  }
}

/// Return the byte length of logical section `sec` (text/data/bss), failing closed on unknown section kinds.
// local
[[nodiscard]] AlVal xa_obj_coff_sec_sz(auto sec, auto text_sz, auto data_sz, auto bss_sz) {
  if (al_eq(sec, al_sym("text")) || al_equal(sec, "text")) {
    return text_sz;
  } else if (al_eq(sec, al_sym("data")) || al_equal(sec, "data")) {
    return data_sz;
  } else if (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss")) {
    return bss_sz;
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: unknown section kind: ", al_str(sec))));
  }
}

/// Validate defined symbol names, section kinds, offset/size bounds, and (when `dup-p`) duplicate global names.
// local
[[nodiscard]] AlVal xa_obj_coff_check_syms(auto syms, auto text_sz, auto data_sz, auto bss_sz, auto dup_p, auto seen) {
  if (al_is_null(syms)) {
    return seen;
  } else {
    const auto s = al_head(syms);
    const auto nm = xa_obj_sym_name(s);
    const auto lim = xa_obj_coff_sec_sz(xa_obj_sym_sec(s), text_sz, data_sz, bss_sz);
    const auto off = xa_obj_sym_off(s);
    const auto sz = xa_obj_sym_size(s);
    if (al_is_null(xa_obj_sym_name_valid_p(nm))) {
      throw std::runtime_error(al_str("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes"));
    } else if (al_truthy(dup_p) && al_has(seen, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: duplicate global symbol: ", nm)));
    } else if ((!al_is_int(off)) ||
      al_is_f64(off) ||
      (off < int64_t{0}) ||
      (off > lim) ||
      (!al_is_int(sz)) ||
      al_is_f64(sz) ||
      (sz < int64_t{0}) ||
      ((off + sz) > lim)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: symbol out of section bounds: ", nm)));
    } else {
      return xa_obj_coff_check_syms(
        al_tail(syms),
        text_sz,
        data_sz,
        bss_sz,
        dup_p,
        al_if(al_truthy(dup_p), [&]() { return al_put(seen, nm, true); }, [&]() { return seen; })
      );
    }
  }
}

/// Build a map of symbol-name -> t from global symbol definition records.
[[nodiscard]] AlVal xa_obj_coff_global_set(auto gdefs, auto m) {
  if (al_is_null(gdefs)) {
    return m;
  } else {
    return xa_obj_coff_global_set(al_tail(gdefs), al_put(m, xa_obj_sym_name(al_head(gdefs)), true));
  }
}

/// Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations.
[[nodiscard]] AlVal xa_obj_coff_index_locals(auto locals, auto m) {
  if (al_is_null(locals)) {
    return m;
  } else {
    const auto s = al_head(locals);
    const auto nm = xa_obj_sym_name(s);
    const auto sidx = xa_obj_coff_sec_sym_idx(xa_obj_sym_sec(s));
    const auto off = xa_obj_sym_off(s);
    return xa_obj_coff_index_locals(al_tail(locals), al_put(m, nm, al_cons(sidx, off)));
  }
}

/// Filter local non-dot symbols that are not already in gset.
[[nodiscard]] AlVal xa_obj_coff_filter_locals(auto locals, auto gset, auto acc) {
  if (al_is_null(locals)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(locals);
    const auto nm = xa_obj_sym_name(s);
    if (al_truthy(xa_obj_dot_lbl_p(nm)) || al_has(gset, nm)) {
      return xa_obj_coff_filter_locals(al_tail(locals), gset, acc);
    } else {
      return xa_obj_coff_filter_locals(al_tail(locals), gset, al_cons(s, acc));
    }
  }
}

/// Emit symbol table entries for a list of defined symbols (locals or globals).
[[nodiscard]] AlVal xa_obj_coff_emit_def_syms(auto syms, auto sclass, auto idx, auto str_rev, auto str_off, auto acc) {
  if (al_is_null(syms)) {
    return al_list(idx, str_rev, str_off, acc);
  } else {
    const auto s = al_head(syms);
    const auto nm = xa_obj_sym_name(s);
    const auto secn = xa_obj_coff_sec_num(xa_obj_sym_sec(s));
    const auto off = xa_obj_sym_off(s);
    const auto kind = xa_obj_sym_kind(s);
    const auto sty = ((al_eq(kind, al_sym("func")) || al_equal(kind, "func")) ? int64_t{32} : int64_t{0});
    const auto r = xa_obj_coff_push_sym(nm, off, secn, sty, sclass, int64_t{0}, str_rev, str_off, acc);
    return xa_obj_coff_emit_def_syms(
      al_tail(syms),
      sclass,
      al_fx_add(idx, int64_t{1}),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{0}, r)
    );
  }
}

/// Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx).
[[nodiscard]] AlVal xa_obj_coff_emit_ext_syms(auto exts, auto idx, auto ext_m, auto str_rev, auto str_off, auto acc) {
  if (al_is_null(exts)) {
    return al_list(idx, ext_m, str_rev, str_off, acc);
  } else {
    const auto nm = al_head(exts);
    if (al_has(ext_m, nm)) {
      return xa_obj_coff_emit_ext_syms(al_tail(exts), idx, ext_m, str_rev, str_off, acc);
    } else {
      const auto r = xa_obj_coff_push_sym(
        nm,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{0},
        str_rev,
        str_off,
        acc
      );
      return xa_obj_coff_emit_ext_syms(
        al_tail(exts),
        al_fx_add(idx, int64_t{1}),
        al_put(ext_m, nm, idx),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{0}, r)
      );
    }
  }
}

/// Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow.
// local
[[nodiscard]] AlVal xa_obj_coff_chk_rel32(auto val, auto sname) {
  if (al_is_int(val) &&
    (!al_is_f64(val)) &&
    (val >= int64_t{-2147483648}) &&
    (val <= int64_t{2147483647})) {
    return val;
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: 32-bit relocation addend out of range for ", al_cat(al_str(sname), al_cat(": ", al_str(val))))));
  }
}

/// Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching.
[[nodiscard]] AlVal xa_obj_coff_proc_trelocs(auto trelocs, auto text_sz, auto local_m, auto ext_m, auto patch_m, auto acc) {
  if (al_is_null(trelocs)) {
    return al_cons(al_reverse(acc), patch_m);
  } else {
    const auto r = al_head(trelocs);
    const auto off = xa_obj_tr_off(r);
    const auto skind = xa_obj_tr_skind(r);
    const auto sname = xa_obj_tr_sname(r);
    const auto addend = xa_obj_tr_addend(r);
    const auto nextoff = xa_obj_tr_nextoff(r);
    const auto delta = al_if((nextoff > off), [&]() { return al_fx_sub(nextoff, off); }, [&]() { return int64_t{4}; });
    const auto trailing = al_fx_sub(delta, int64_t{4});
    if ((off < int64_t{0}) || ((off + int64_t{4}) > text_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: .text reloc offset out of bounds: ", al_str(off))));
    } else if ((trailing < int64_t{0}) || (trailing > int64_t{5})) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: ", al_str(trailing))));
    } else {
      const auto rtype = al_fx_add(int64_t{4}, trailing);
      if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
        const auto sidx = al_get(ext_m, sname);
        if (al_is_null(sidx)) {
          throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: undefined external symbol: ", sname)));
        } else {
          const auto a32 = xa_obj_coff_chk_rel32(addend, sname);
          const auto pm1 = al_if((!(a32 == int64_t{0})), [&]() { return xa_obj_coff_patch_u32(patch_m, off, a32); }, [&]() { return patch_m; });
          return xa_obj_coff_proc_trelocs(
            al_tail(trelocs),
            text_sz,
            local_m,
            ext_m,
            pm1,
            al_cons(al_list(off, sidx, rtype), acc)
          );
        }
      } else {
        const auto hit = al_get(local_m, sname);
        if (al_is_null(hit)) {
          throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: undefined local symbol: ", sname)));
        } else {
          const auto sidx = al_head(hit);
          const auto want = xa_obj_coff_sec_sym_idx(skind);
          if (!(sidx == want)) {
            throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: section mismatch for local symbol: ", sname)));
          } else {
            const auto inl = xa_obj_coff_chk_rel32((al_tail(hit) + addend), sname);
            const auto pm1 = xa_obj_coff_patch_u32(patch_m, off, inl);
            return xa_obj_coff_proc_trelocs(
              al_tail(trelocs),
              text_sz,
              local_m,
              ext_m,
              pm1,
              al_cons(al_list(off, sidx, rtype), acc)
            );
          }
        }
      }
    }
  }
}

/// Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching.
[[nodiscard]] AlVal xa_obj_coff_proc_drelocs(auto drelocs, auto data_sz, auto local_m, auto ext_m, auto patch_m, auto acc) {
  if (al_is_null(drelocs)) {
    return al_cons(al_reverse(acc), patch_m);
  } else {
    const auto r = al_head(drelocs);
    const auto off = xa_obj_dr_off(r);
    const auto skind = xa_obj_dr_skind(r);
    const auto sname = xa_obj_dr_sname(r);
    const auto addend = xa_obj_dr_addend(r);
    if ((off < int64_t{0}) || ((off + int64_t{8}) > data_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: .data reloc offset out of bounds: ", al_str(off))));
    } else if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
      const auto sidx = al_get(ext_m, sname);
      if (al_is_null(sidx)) {
        throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: undefined external .data symbol: ", sname)));
      } else {
        const auto pm1 = xa_obj_coff_patch_u64(patch_m, off, addend);
        return xa_obj_coff_proc_drelocs(
          al_tail(drelocs),
          data_sz,
          local_m,
          ext_m,
          pm1,
          al_cons(al_list(off, sidx, int64_t{1}), acc)
        );
      }
    } else {
      const auto hit = al_get(local_m, sname);
      if (al_is_null(hit)) {
        throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: undefined local .data symbol: ", sname)));
      } else {
        const auto sidx = al_head(hit);
        const auto want = xa_obj_coff_sec_sym_idx(skind);
        if (!(sidx == want)) {
          throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit: section mismatch for local .data symbol: ", sname)));
        } else {
          const auto inl = (al_tail(hit) + addend);
          const auto pm1 = xa_obj_coff_patch_u64(patch_m, off, inl);
          return xa_obj_coff_proc_drelocs(
            al_tail(drelocs),
            data_sz,
            local_m,
            ext_m,
            pm1,
            al_cons(al_list(off, sidx, int64_t{1}), acc)
          );
        }
      }
    }
  }
}

/// Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535).
[[nodiscard]] AlVal xa_obj_coff_push_relocs_loop(auto rels, auto acc) {
  if (al_is_null(rels)) {
    return acc;
  } else {
    const auto r = al_head(rels);
    return xa_obj_coff_push_relocs_loop(
      al_tail(rels),
      xa_obj_coff_push_reloc(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        acc
      )
    );
  }
}

/// Emit a full COFF section relocation table with NRELOC_OVFL support.
[[nodiscard]] AlVal xa_obj_coff_push_reloc_tbl(auto rels, auto nrels, auto acc) {
  const auto a1 = al_if((nrels >= int64_t{65535}), [&]() { return xa_obj_coff_push_reloc(al_fx_add(nrels, int64_t{1}), int64_t{0}, int64_t{0}, acc); }, [&]() { return acc; });
  return xa_obj_coff_push_relocs_loop(rels, a1);
}

/// Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel).
[[nodiscard]] AlVal xa_obj_coff_reloc_tbl_sz(auto nrels) {
  if (nrels == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_mul(al_if((nrels >= int64_t{65535}), [&]() { return al_fx_add(nrels, int64_t{1}); }, [&]() { return nrels; }), int64_t{10});
  }
}

/// Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
/// list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
/// `dsecs` is nil or not.
// local
[[nodiscard]] AlVal xa_obj_coff_emit_with_dsecs(auto bundle, auto dsecs) {
  const auto text_payload = xa_obj_b_text(bundle);
  const auto text_sz = xa_obj_coff_payload_len(text_payload);
  const auto data_payload = xa_obj_b_data(bundle);
  const auto data_sz = xa_obj_coff_payload_len(data_payload);
  const auto bss_sz = xa_obj_b_bss(bundle);
  [[maybe_unused]] const auto _schk = [&]() -> AlVal {
    if ((!al_is_int(bss_sz)) ||
      (bss_sz < int64_t{0}) ||
      (text_sz > int64_t{2147483647}) ||
      (data_sz > int64_t{2147483647}) ||
      (bss_sz > int64_t{2147483647})) {
      throw std::runtime_error(al_str("xa-obj-coff-emit: section size out of 32-bit COFF range"));
    } else {
      return true;
    }
  }();
  const auto trelocs_in = xa_obj_b_trelocs(bundle);
  const auto drelocs_in = xa_obj_b_drelocs(bundle);
  const auto locals_in = xa_obj_b_locals(bundle);
  const auto globals_in = xa_obj_b_globals(bundle);
  const auto exts_in = xa_obj_b_exts(bundle);
  const auto unw_in = al_if((xa_list_len(bundle) > int64_t{15}), [&]() { return al_nth(int64_t{15}, bundle); }, [&]() { return nullptr; });
  (void)(xa_obj_coff_check_unwind(unw_in, int64_t{0}, text_sz));
  const auto unw_res = xa_obj_coff_build_unwind_loop(unw_in, nullptr, int64_t{0}, nullptr, int64_t{0}, nullptr);
  const auto xdata_bytes = al_nth(int64_t{0}, unw_res);
  const auto xdata_sz = al_nth(int64_t{1}, unw_res);
  const auto pdata_bytes = al_nth(int64_t{2}, unw_res);
  const auto pdata_sz = al_nth(int64_t{3}, unw_res);
  const auto prelocs = al_nth(int64_t{4}, unw_res);
  const auto np_rels = xa_list_len(prelocs);
  const auto ndw = xa_list_len(dsecs);
  const auto nsec = al_fx_add(int64_t{6}, ndw);
  [[maybe_unused]] const auto _lchk = xa_obj_coff_check_syms(locals_in, text_sz, data_sz, bss_sz, nullptr, AlMap{});
  const auto gset = xa_obj_coff_check_syms(globals_in, text_sz, data_sz, bss_sz, true, AlMap{});
  const auto local_m = xa_obj_coff_index_locals(locals_in, AlMap{});
  const auto flocals = xa_obj_coff_filter_locals(locals_in, gset, nullptr);
  const auto nt_rels = xa_list_len(trelocs_in);
  const auto nd_rels = xa_list_len(drelocs_in);
  const auto sr0 = xa_obj_coff_push_sym(
    ".text",
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    nullptr,
    int64_t{4},
    nullptr
  );
  const auto sa0 = xa_obj_coff_push_aux_sec(text_sz, nt_rels, int64_t{1}, al_nth(int64_t{0}, sr0));
  const auto sr1 = xa_obj_coff_push_sym(
    ".rdata",
    int64_t{0},
    int64_t{2},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    al_nth(int64_t{1}, sr0),
    al_nth(int64_t{2}, sr0),
    sa0
  );
  const auto sa1 = xa_obj_coff_push_aux_sec(int64_t{0}, int64_t{0}, int64_t{2}, al_nth(int64_t{0}, sr1));
  const auto sr2 = xa_obj_coff_push_sym(
    ".data",
    int64_t{0},
    int64_t{3},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    al_nth(int64_t{1}, sr1),
    al_nth(int64_t{2}, sr1),
    sa1
  );
  const auto sa2 = xa_obj_coff_push_aux_sec(data_sz, nd_rels, int64_t{3}, al_nth(int64_t{0}, sr2));
  const auto sr3 = xa_obj_coff_push_sym(
    ".bss",
    int64_t{0},
    int64_t{4},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    al_nth(int64_t{1}, sr2),
    al_nth(int64_t{2}, sr2),
    sa2
  );
  const auto sa3 = xa_obj_coff_push_aux_sec(bss_sz, int64_t{0}, int64_t{4}, al_nth(int64_t{0}, sr3));
  const auto sr4 = xa_obj_coff_push_sym(
    ".xdata",
    int64_t{0},
    int64_t{5},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    al_nth(int64_t{1}, sr3),
    al_nth(int64_t{2}, sr3),
    sa3
  );
  const auto sa4 = xa_obj_coff_push_aux_sec(xdata_sz, int64_t{0}, int64_t{5}, al_nth(int64_t{0}, sr4));
  const auto sr5 = xa_obj_coff_push_sym(
    ".pdata",
    int64_t{0},
    int64_t{6},
    int64_t{0},
    int64_t{3},
    int64_t{1},
    al_nth(int64_t{1}, sr4),
    al_nth(int64_t{2}, sr4),
    sa4
  );
  const auto sa5 = xa_obj_coff_push_aux_sec(pdata_sz, np_rels, int64_t{6}, al_nth(int64_t{0}, sr5));
  const auto sdw = xa_obj_coff_push_dw_syms(
    dsecs,
    int64_t{7},
    al_nth(int64_t{1}, sr5),
    al_nth(int64_t{2}, sr5),
    sa5,
    nullptr
  );
  const auto dw_shnames = al_nth(int64_t{3}, sdw);
  const auto srf = xa_obj_coff_push_sym(
    "@feat.00",
    int64_t{0},
    int64_t{-1},
    int64_t{0},
    int64_t{3},
    int64_t{0},
    al_nth(int64_t{0}, sdw),
    al_nth(int64_t{1}, sdw),
    al_nth(int64_t{2}, sdw)
  );
  const auto sl = xa_obj_coff_emit_def_syms(
    flocals,
    int64_t{3},
    al_fx_add(int64_t{13}, al_fx_mul(int64_t{2}, ndw)),
    al_nth(int64_t{1}, srf),
    al_nth(int64_t{2}, srf),
    al_nth(int64_t{0}, srf)
  );
  const auto sg = xa_obj_coff_emit_def_syms(
    globals_in,
    int64_t{2},
    al_nth(int64_t{0}, sl),
    al_nth(int64_t{1}, sl),
    al_nth(int64_t{2}, sl),
    al_nth(int64_t{3}, sl)
  );
  const auto se = xa_obj_coff_emit_ext_syms(
    exts_in,
    al_nth(int64_t{0}, sg),
    AlMap{},
    al_nth(int64_t{1}, sg),
    al_nth(int64_t{2}, sg),
    al_nth(int64_t{3}, sg)
  );
  const auto nsyms = al_nth(int64_t{0}, se);
  const auto ext_m = al_nth(int64_t{1}, se);
  const auto str_rev = al_nth(int64_t{2}, se);
  const auto str_sz = al_nth(int64_t{3}, se);
  const auto sym_bytes = al_reverse(al_nth(int64_t{4}, se));
  const auto tr_pair = xa_obj_coff_proc_trelocs(trelocs_in, text_sz, local_m, ext_m, AlMap{}, nullptr);
  const auto trelocs = al_head(tr_pair);
  const auto tpatch_m = al_tail(tr_pair);
  const auto dr_pair = xa_obj_coff_proc_drelocs(drelocs_in, data_sz, local_m, ext_m, AlMap{}, nullptr);
  const auto drelocs = al_head(dr_pair);
  const auto dpatch_m = al_tail(dr_pair);
  const auto hdr_end = al_fx_add(int64_t{20}, al_fx_mul(nsec, int64_t{40}));
  const auto text_ptr = al_if((text_sz > int64_t{0}), [&]() { return hdr_end; }, [&]() { return int64_t{0}; });
  const auto after_text = al_fx_add(hdr_end, text_sz);
  const auto trel_ptr = al_if((nt_rels > int64_t{0}), [&]() { return after_text; }, [&]() { return int64_t{0}; });
  const auto after_trel = al_fx_add(after_text, xa_obj_coff_reloc_tbl_sz(nt_rels));
  const auto data_off = xa_obj_elf_align(after_trel, int64_t{4});
  const auto pad_data = al_fx_sub(data_off, after_trel);
  const auto data_ptr = al_if((data_sz > int64_t{0}), [&]() { return data_off; }, [&]() { return int64_t{0}; });
  const auto after_data = al_fx_add(data_off, data_sz);
  const auto drel_ptr = al_if((nd_rels > int64_t{0}), [&]() { return after_data; }, [&]() { return int64_t{0}; });
  const auto after_drel = al_fx_add(after_data, xa_obj_coff_reloc_tbl_sz(nd_rels));
  const auto xdata_off = xa_obj_elf_align(after_drel, int64_t{4});
  const auto pad_xdata = al_fx_sub(xdata_off, after_drel);
  const auto xdata_ptr = al_if((xdata_sz > int64_t{0}), [&]() { return xdata_off; }, [&]() { return int64_t{0}; });
  const auto after_xdata = al_fx_add(xdata_off, xdata_sz);
  const auto pdata_off = xa_obj_elf_align(after_xdata, int64_t{4});
  const auto pad_pdata = al_fx_sub(pdata_off, after_xdata);
  const auto pdata_ptr = al_if((pdata_sz > int64_t{0}), [&]() { return pdata_off; }, [&]() { return int64_t{0}; });
  const auto after_pdata = al_fx_add(pdata_off, pdata_sz);
  const auto prel_ptr = al_if((np_rels > int64_t{0}), [&]() { return after_pdata; }, [&]() { return int64_t{0}; });
  const auto after_prel = al_fx_add(after_pdata, xa_obj_coff_reloc_tbl_sz(np_rels));
  const auto dw_lay_res = xa_obj_coff_layout_dw(dsecs, after_prel, nullptr);
  const auto sym_ptr = al_head(dw_lay_res);
  [[maybe_unused]] const auto _ochk = [&]() -> AlVal {
    if ((sym_ptr > int64_t{4294967295LL}) ||
      (str_sz > int64_t{4294967295LL}) ||
      (nsyms > int64_t{4294967295LL})) {
      throw std::runtime_error(al_str("xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit"));
    } else {
      return true;
    }
  }();
  const auto dw_lays = al_tail(dw_lay_res);
  const auto out_rev = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_coff_push_fhdr(nsec, sym_ptr, nsyms, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_coff_push_shdr(
      ".text",
      text_sz,
      text_ptr,
      trel_ptr,
      nt_rels,
      int64_t{1615855648},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_obj_coff_push_shdr(
      ".rdata",
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1077936192},
      _x_th_3
    );
    [[maybe_unused]] const auto _x_th_5 = xa_obj_coff_push_shdr(
      ".data",
      data_sz,
      data_ptr,
      drel_ptr,
      nd_rels,
      int64_t{3226468416LL},
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = xa_obj_coff_push_shdr(
      ".bss",
      bss_sz,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{3226468480LL},
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_obj_coff_push_shdr(
      ".xdata",
      xdata_sz,
      xdata_ptr,
      int64_t{0},
      int64_t{0},
      int64_t{1076887616},
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = xa_obj_coff_push_shdr(
      ".pdata",
      pdata_sz,
      pdata_ptr,
      prel_ptr,
      np_rels,
      int64_t{1076887616},
      _x_th_7
    );
    [[maybe_unused]] const auto _x_th_9 = xa_obj_coff_push_dw_shdrs(dw_shnames, dw_lays, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_obj_coff_push_payload_patched(text_payload, tpatch_m, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_obj_coff_push_reloc_tbl(trelocs, nt_rels, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_obj_elf_push_zeros(pad_data, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_obj_coff_push_payload_patched(data_payload, dpatch_m, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_obj_coff_push_reloc_tbl(drelocs, nd_rels, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_obj_elf_push_zeros(pad_xdata, _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_obj_elf_push_bytes_list(xdata_bytes, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_obj_elf_push_zeros(pad_pdata, _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_obj_elf_push_bytes_list(pdata_bytes, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_obj_coff_push_reloc_tbl(prelocs, np_rels, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_obj_coff_push_dw_bodies(dsecs, dw_lays, _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_obj_elf_push_bytes_list(sym_bytes, _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_obj_elf_push_u32(str_sz, _x_th_21);
    return xa_obj_elf_push_bytes_list(al_reverse(str_rev), _x_th_22);
  }();
  return al_reverse(out_rev);
}

/// Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field).
[[nodiscard]] AlVal xa_obj_coff_emit(auto bundle0) {
  const auto b = xa_obj_prune_bss_bundle(bundle0);
  return xa_obj_coff_emit_with_dsecs(b, xa_obj_leaf_coff_dsecs(b, nullptr));
}

/// Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
/// `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
/// register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
/// so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
[[nodiscard]] AlVal xa_obj_coff_qs_routines_ir() {
  const auto pushfq = al_bytes_byte(int64_t{156});
  const auto popfq = al_bytes_byte(int64_t{157});
  const auto a0 = xa_asm(
    nullptr,
    label("xa_qs_chk"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    ascii(pushfq),
    push(int64_t{0}),
    mov_rrip(int64_t{0}, "xa_qs_state"),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("e", ".Lxa_qs_call_slow"),
    label(".Lxa_qs_ret"),
    pop(int64_t{0}),
    ascii(popfq),
    pop(int64_t{5}),
    ret(),
    label(".Lxa_qs_call_slow"),
    call("xa_qs_slow"),
    jmp(".Lxa_qs_ret"),
    label("xa_qs_slow"),
    push(int64_t{5}),
    mov_rr(int64_t{5}, int64_t{4}),
    push(int64_t{3}),
    push(int64_t{6}),
    push(int64_t{7}),
    push(int64_t{1}),
    push(int64_t{2}),
    push(int64_t{8}),
    push(int64_t{9}),
    push(int64_t{10}),
    push(int64_t{11}),
    lea_rip(int64_t{3}, "xa_qs_state"),
    label(".Lxa_qs_retry"),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{0}),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lxa_qs_out"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{1}),
    lock_cmpxchg_mr(int64_t{3}, int64_t{8}, int64_t{1}),
    jcc("ne", ".Lxa_qs_spin"),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{0}),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lxa_qs_unlock"),
    call("xa_qs_fix"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{3}, int64_t{0}, int64_t{0}),
    label(".Lxa_qs_unlock"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{3}, int64_t{8}, int64_t{0}),
    jmp(".Lxa_qs_out"),
    label(".Lxa_qs_spin"),
    pause(),
    jmp(".Lxa_qs_retry"),
    label(".Lxa_qs_out"),
    pop(int64_t{11}),
    pop(int64_t{10}),
    pop(int64_t{9}),
    pop(int64_t{8}),
    pop(int64_t{2}),
    pop(int64_t{1}),
    pop(int64_t{7}),
    pop(int64_t{6}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    ret()
  );
  return xa_qs_fix_ir(a0);
}

/// Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
/// and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
[[nodiscard]] AlVal xa_obj_coff_init_program_ir_qs(auto cmod, auto top_fn, auto tc_r15_p) {
  const auto qmod0 = al_cons(nullptr, al_cons(nullptr, al_tail(al_tail(cmod))));
  const auto sq = al_if(al_truthy(xa_cmod_sandbox_p(qmod0)), [&]() { return nullptr; }, [&]() { return xa_qs_static_quos(al_reverse(xa_cmod_xcmquos(qmod0)), nullptr); });
  if (al_is_null(sq)) {
    const auto ipr = xa_obj_x64_init_program_ir_opts(cmod, top_fn, tc_r15_p);
    return al_list(al_head(ipr), al_tail(ipr), nullptr);
  } else {
    const auto st0 = std::vector<AlVal>{
      qmod0,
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
    const auto eager = xa_qs_eager_quos(
      al_reverse(xa_cmod_xcmquos(qmod1)),
      xa_qs_qid_set(sq, AlMap{}),
      nullptr
    );
    const auto ipr = xa_obj_x64_init_program_ir_for(qmod1, eager, top_fn, tc_r15_p);
    const auto packed = al_bytes_concat(al_reverse(al_at_c<9>(st1)));
    const auto qsd = xa_qs_data(
      al_at_c<0>(ir),
      al_at_c<5>(st1),
      al_reverse(al_at_c<2>(st1)),
      packed,
      ncells,
      qmod1
    );
    return al_list(al_head(ipr), xa_append_fast(al_tail(ipr), xa_obj_coff_qs_routines_ir()), qsd);
  }
}

/// Convert a section payload (binary string or list of byte ints) to a binary string.
// local
[[nodiscard]] AlVal xa_obj_coff_as_str(auto payload) {
  if (al_is_str(payload)) {
    return payload;
  } else {
    return xa_dwc_bytes(al_reverse(payload));
  }
}

/// Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26).
// local
[[nodiscard]] AlVal xa_obj_coff_dw_target_sym(auto k) {
  if (al_eq(k, al_sym("text"))) {
    return int64_t{0};
  } else if (al_eq(k, al_sym("abbrev"))) {
    return int64_t{12};
  } else if (al_eq(k, al_sym("info"))) {
    return int64_t{14};
  } else if (al_eq(k, al_sym("line"))) {
    return int64_t{16};
  } else if (al_eq(k, al_sym("ranges"))) {
    return int64_t{18};
  } else if (al_eq(k, al_sym("frame"))) {
    return int64_t{22};
  } else if (al_eq(k, al_sym("loc"))) {
    return int64_t{24};
  } else if (al_eq(k, al_sym("str"))) {
    return int64_t{26};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit-dbg: unknown DWARF reloc target: ", al_str(k))));
  }
}

/// Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
/// failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
// local
[[nodiscard]] AlVal xa_obj_coff_proc_dw_rels(auto rels, auto sec_sz, auto patch_m, auto acc) {
  if (al_is_null(rels)) {
    return al_cons(al_reverse(acc), patch_m);
  } else {
    const auto r = al_head(rels);
    const auto off = al_nth(int64_t{0}, r);
    const auto ty = al_nth(int64_t{1}, r);
    const auto sidx = xa_obj_coff_dw_target_sym(al_nth(int64_t{2}, r));
    const auto add = al_nth(int64_t{3}, r);
    const auto w = [&]() -> AlVal {
      if (ty == int64_t{1}) {
        return int64_t{8};
      } else if (ty == int64_t{10}) {
        return int64_t{4};
      } else {
        throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: ", al_str(ty))));
      }
    }();
    [[maybe_unused]] const auto _bchk = [&]() -> AlVal {
      if (al_is_int(off) && (off >= int64_t{0}) && (off <= al_fx_sub(sec_sz, w))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: ", al_str(off))));
      }
    }();
    const auto rtype = ((ty == int64_t{1}) ? int64_t{1} : int64_t{11});
    const auto pm1 = al_if((ty == int64_t{1}), [&]() { return xa_obj_coff_patch_u64(patch_m, off, add); }, [&]() { return xa_obj_coff_patch_u32(patch_m, off, add); });
    return xa_obj_coff_proc_dw_rels(
      al_tail(rels),
      sec_sz,
      pm1,
      al_cons(al_list(off, sidx, rtype), acc)
    );
  }
}

/// Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`.
[[nodiscard]] AlVal xa_obj_coff_dw_rels_check(auto rels, auto sec_sz) {
  return xa_obj_coff_proc_dw_rels(rels, sec_sz, AlMap{}, nullptr);
}

/// Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
/// and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
/// Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_coff_build_dwarf(auto text_s, auto data_s, auto locals, auto globals, auto dbg, auto extra) {
  const auto bs = xa_dwo_m_bundle_syms(al_append(locals, globals), data_s, AlMap{}, AlMap{}, nullptr);
  const auto lmap = al_at_c<0>(bs);
  const auto usrcs = al_nth(int64_t{1}, dbg);
  const auto rsrcs = al_nth(int64_t{2}, dbg);
  const auto sc = xa_dw_scan_sources(usrcs);
  const auto ctx = std::vector<AlVal>{
    lmap,
    al_at_c<1>(bs),
    xa_dw_lam_owners(al_at_c<2>(bs), AlMap{}),
    al_at_c<0>(sc),
    al_at_c<1>(sc),
    xa_dw_scan_rt_sources(rsrcs, int64_t{1}, AlMap{}, nullptr),
    al_fx_add(al_len(rsrcs), int64_t{1}),
  };
  const auto fs = xa_dw_fill_lines(
    xa_dw_fn_records(xa_dwc_isort(al_map_keys(lmap)), al_len(text_s), ctx, nullptr),
    al_at_c<2>(sc)
  );
  const auto ufs = xa_dw_filter_user(fs, true, nullptr);
  const auto rfs = xa_dw_filter_user(fs, nullptr, nullptr);
  const auto disp = xa_dw_display(dbg);
  const auto ex = xa_dwo_build_extra(ufs, text_s, sc, extra, nullptr, nullptr, xa_dw_scan_structs(usrcs));
  const auto uss = al_head(ex);
  const auto uext = al_tail(ex);
  const auto loc_s = al_if(al_is_vec(uext), [&]() { return al_at_c<4>(uext); }, [&]() { return ""; });
  const auto l1 = xa_dwo_line(ufs, al_at_c<1>(disp), uss, int64_t{0});
  const auto l1b = xa_dwo_bytes(l1);
  const auto l2 = xa_dwo_line(
    rfs,
    al_append(al_at_c<3>(disp), al_list("<alien-runtime>")),
    nullptr,
    al_len(l1b)
  );
  const auto line_s = al_cat(l1b, xa_dwo_bytes(l2));
  const auto rg1 = xa_dw_ranges(xa_dwo_rel_runs(ufs), nullptr);
  const auto rg_s = al_cat(rg1, xa_dw_ranges(xa_dwo_rel_runs(rfs), nullptr));
  const auto i1 = xa_dwo_cu_info(
    ufs,
    al_if(al_is_null(al_at_c<1>(disp)), [&]() { return "<unknown>"; }, [&]() { return al_head(al_at_c<1>(disp)); }),
    al_at_c<0>(disp),
    int64_t{0},
    int64_t{0},
    int64_t{0},
    uext,
    xa_dw_strtab_new()
  );
  const auto i1b = al_at_c<0>(i1);
  const auto i2 = xa_dwo_cu_info(
    rfs,
    "<alien-runtime>",
    al_at_c<2>(disp),
    al_len(rg1),
    al_len(l1b),
    al_len(i1b),
    nullptr,
    al_at_c<1>(i1)
  );
  const auto info_s = al_cat(i1b, al_at_c<0>(i2));
  const auto str_s = xa_dw_strtab_bytes(al_at_c<1>(i2));
  const auto a1 = xa_dwo_aranges(xa_dw_runs(ufs, int64_t{0}, nullptr, nullptr), int64_t{0}, int64_t{0});
  const auto a1b = xa_dwo_bytes(a1);
  const auto a2 = xa_dwo_aranges(xa_dw_runs(rfs, int64_t{0}, nullptr, nullptr), al_len(i1b), al_len(a1b));
  const auto ar_s = al_cat(a1b, xa_dwo_bytes(a2));
  const auto fr = xa_dwc_debug_frame(
    text_s,
    int64_t{0},
    xa_dw_cfi_funcs(fs, int64_t{0}, nullptr),
    nullptr
  );
  const auto fr_s = al_at_c<0>(fr);
  const auto ir = xa_obj_coff_proc_dw_rels(
    al_append(al_at_c<2>(i1), al_at_c<2>(i2)),
    al_len(info_s),
    AlMap{},
    nullptr
  );
  const auto lr = xa_obj_coff_proc_dw_rels(
    al_append(al_tail(l1), al_tail(l2)),
    al_len(line_s),
    AlMap{},
    nullptr
  );
  const auto ar = xa_obj_coff_proc_dw_rels(
    al_append(al_tail(a1), al_tail(a2)),
    al_len(ar_s),
    AlMap{},
    nullptr
  );
  const auto frr = xa_obj_coff_proc_dw_rels(
    xa_dwo_frame_rel(al_at_c<3>(fr), nullptr),
    al_len(fr_s),
    AlMap{},
    nullptr
  );
  const auto c1 = int64_t{1108344896};
  const auto c8 = int64_t{1111490624};
  return al_list(
    al_list(".debug_abbrev", xa_dw_abbrev(), AlMap{}, nullptr, c1),
    al_list(".debug_info", info_s, al_tail(ir), al_head(ir), c1),
    al_list(".debug_line", line_s, al_tail(lr), al_head(lr), c1),
    al_list(".debug_ranges", rg_s, AlMap{}, nullptr, c1),
    al_list(".debug_aranges", ar_s, al_tail(ar), al_head(ar), c1),
    al_list(".debug_frame", fr_s, al_tail(frr), al_head(frr), c8),
    al_list(".debug_loc", loc_s, AlMap{}, nullptr, c1),
    al_list(".debug_str", str_s, AlMap{}, nullptr, c1)
  );
}

/// Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
/// `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
// local
[[nodiscard]] AlVal xa_obj_coff_push_dw_syms(auto dsecs, auto secn, auto str_rev, auto str_off, auto acc, auto names_rev) {
  if (al_is_null(dsecs)) {
    return al_list(str_rev, str_off, acc, al_reverse(names_rev));
  } else {
    const auto ds = al_head(dsecs);
    const auto nm = al_nth(int64_t{0}, ds);
    const auto sz = al_len(al_nth(int64_t{1}, ds));
    const auto nr = xa_list_len(al_nth(int64_t{3}, ds));
    const auto shname = al_if((al_len(nm) <= int64_t{8}), [&]() { return nm; }, [&]() { return al_cat("/", al_str(str_off)); });
    [[maybe_unused]] const auto _nchk = [&]() -> AlVal {
      if (al_len(shname) <= int64_t{8}) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: ", shname)));
      }
    }();
    const auto sr = xa_obj_coff_push_sym(
      nm,
      int64_t{0},
      secn,
      int64_t{0},
      int64_t{3},
      int64_t{1},
      str_rev,
      str_off,
      acc
    );
    const auto sa = xa_obj_coff_push_aux_sec(sz, nr, secn, al_nth(int64_t{0}, sr));
    return xa_obj_coff_push_dw_syms(
      al_tail(dsecs),
      al_fx_add(secn, int64_t{1}),
      al_nth(int64_t{1}, sr),
      al_nth(int64_t{2}, sr),
      sa,
      al_cons(shname, names_rev)
    );
  }
}

/// Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`.
// local
[[nodiscard]] AlVal xa_obj_coff_layout_dw(auto dsecs, auto pos, auto acc) {
  if (al_is_null(dsecs)) {
    return al_cons(pos, al_reverse(acc));
  } else {
    const auto ds = al_head(dsecs);
    const auto sz = al_len(al_nth(int64_t{1}, ds));
    const auto nr = xa_list_len(al_nth(int64_t{3}, ds));
    const auto al = ((al_nth(int64_t{4}, ds) == int64_t{1111490624}) ? int64_t{8} : int64_t{4});
    const auto off = xa_obj_elf_align(pos, al);
    const auto pad = al_fx_sub(off, pos);
    const auto rptr = al_if((sz > int64_t{0}), [&]() { return off; }, [&]() { return int64_t{0}; });
    const auto after_d = al_fx_add(off, sz);
    const auto rel_ptr = al_if((nr > int64_t{0}), [&]() { return after_d; }, [&]() { return int64_t{0}; });
    const auto rel_sz = xa_obj_coff_reloc_tbl_sz(nr);
    return xa_obj_coff_layout_dw(
      al_tail(dsecs),
      al_fx_add(after_d, rel_sz),
      al_cons(al_list(sz, rptr, rel_ptr, nr, pad, al_nth(int64_t{4}, ds)), acc)
    );
  }
}

/// Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names.
// local
[[nodiscard]] AlVal xa_obj_coff_push_dw_shdrs(auto names, auto lays, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto l = al_head(lays);
    return xa_obj_coff_push_dw_shdrs(
      al_tail(names),
      al_tail(lays),
      xa_obj_coff_push_shdr(
        al_head(names),
        al_nth(int64_t{0}, l),
        al_nth(int64_t{1}, l),
        al_nth(int64_t{2}, l),
        al_nth(int64_t{3}, l),
        al_nth(int64_t{5}, l),
        acc
      )
    );
  }
}

/// Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`.
// local
[[nodiscard]] AlVal xa_obj_coff_push_dw_bodies(auto dsecs, auto lays, auto acc) {
  if (al_is_null(dsecs)) {
    return acc;
  } else {
    const auto ds = al_head(dsecs);
    const auto l = al_head(lays);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_zeros(al_nth(int64_t{4}, l), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_coff_push_payload_patched(
      al_nth(int64_t{1}, ds),
      al_nth(int64_t{2}, ds),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_obj_coff_push_reloc_tbl(al_nth(int64_t{3}, ds), al_nth(int64_t{3}, l), _x_th_3);
    return xa_obj_coff_push_dw_bodies(al_tail(dsecs), al_tail(lays), _x_th_4);
  }
}

/// Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
/// `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_coff_emit_dbg(auto bundle0, auto dbg, auto extra) {
  const auto bundle = xa_obj_prune_bss_bundle(bundle0);
  const auto dsecs = xa_obj_coff_build_dwarf(
    xa_obj_coff_as_str(xa_obj_b_text(bundle)),
    xa_obj_coff_as_str(xa_obj_b_data(bundle)),
    xa_obj_b_locals(bundle),
    xa_obj_b_globals(bundle),
    dbg,
    extra
  );
  return xa_obj_coff_emit_with_dsecs(bundle, xa_obj_leaf_coff_dsecs(bundle, dsecs));
}

/// True when any FFI parameter descriptor in `params` has C type `"f64"`.
[[nodiscard]] AlVal xa_be_leaf_has_f64_p(auto params) {
  if (al_is_null(params)) {
    return nullptr;
  } else if (al_equal(xa_be_x64_param_fty(al_head(params)), "f64")) {
    return true;
  } else {
    return xa_be_leaf_has_f64_p(al_tail(params));
  }
}

/// Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`.
[[nodiscard]] AlVal xa_be_leaf_count_regs(auto params, auto ng, auto nf) {
  if (al_is_null(params)) {
    return al_cons(ng, nf);
  } else if (al_equal(xa_be_x64_param_fty(al_head(params)), "f64")) {
    return xa_be_leaf_count_regs(al_tail(params), ng, al_fx_add(nf, int64_t{1}));
  } else {
    return xa_be_leaf_count_regs(al_tail(params), al_fx_add(ng, int64_t{1}), nf);
  }
}

/// True when AIR operand `o` is `(var name)`.
[[nodiscard]] AlVal xa_be_leaf_op_var_p(auto o) {
  return (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("var")) &&
    al_is_pair(al_tail(o)) &&
    al_is_str(al_nth(int64_t{1}, o)));
}

/// True when AIR operand `o` is `(imm-i v)`.
[[nodiscard]] AlVal xa_be_leaf_op_immi_p(auto o, auto v) {
  return (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_equal(al_nth(int64_t{1}, o), v));
}

/// True when AIR operand `o` is `(imm-type ty)`.
[[nodiscard]] AlVal xa_be_leaf_op_ty_p(auto o, auto ty) {
  return (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, o)), ty));
}

/// SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers).
[[nodiscard]] AlVal xa_be_x64_leaf_ra_tgt_sysv() {
  return xa_air_ra_mk_target(
    "x86-64",
    nullptr,
    nullptr,
    al_list("rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"),
    al_list(
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ),
    nullptr,
    al_list("rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"),
    al_list("r11", "xmm15"),
    int64_t{8},
    al_list("rdi", "rsi", "rdx", "rcx", "r8", "r9"),
    al_list("rax", "rdx", "rcx", "r8")
  );
}

/// Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15).
[[nodiscard]] AlVal xa_be_x64_leaf_ra_tgt_win64() {
  return xa_air_ra_mk_target(
    "x86-64",
    nullptr,
    nullptr,
    al_list("rax", "rcx", "rdx", "r8", "r9", "r10"),
    al_list("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"),
    nullptr,
    al_list("rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"),
    al_list("r11"),
    int64_t{8},
    al_list("rcx", "rdx", "r8", "r9"),
    al_list("rax", "rdx", "rcx", "r8")
  );
}

/// Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM.
[[nodiscard]] AlVal xa_be_x64_leaf_sig_ok_td_p(auto params, auto ret_ty, auto win64_p, auto gi, auto fi) {
  if (al_is_null(params)) {
    return xa_be_x64_leaf_in_p(ret_ty, sexp("i64", "int", "bool", "void", "f64"));
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      if (al_truthy((al_truthy(win64_p) ? (al_fx_add(gi, fi) < int64_t{4}) : (fi < int64_t{8})))) {
        return xa_be_x64_leaf_sig_ok_td_p(
          al_tail(params),
          ret_ty,
          win64_p,
          gi,
          al_fx_add(fi, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) || al_equal(fty, "bool")) {
      if (al_truthy((al_truthy(win64_p) ? (al_fx_add(gi, fi) < int64_t{4}) : (gi < int64_t{6})))) {
        return xa_be_x64_leaf_sig_ok_td_p(
          al_tail(params),
          ret_ty,
          win64_p,
          al_fx_add(gi, int64_t{1}),
          fi
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params).
[[nodiscard]] AlVal xa_be_x64_leaf_fix_regs_td(auto params, auto regs, auto gi, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_fix_regs_td(al_tail(params), regs, gi, acc);
    } else if (al_truthy(xa_be_x64_leaf_int_fty_p(fty))) {
      return xa_be_x64_leaf_fix_regs_td(
        al_tail(params),
        regs,
        al_fx_add(gi, int64_t{1}),
        al_cons(al_nth(gi, regs), acc)
      );
    } else {
      return xa_be_x64_leaf_fix_regs_td(al_tail(params), regs, al_fx_add(gi, int64_t{1}), acc);
    }
  }
}

/// Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization.
[[nodiscard]] AlVal xa_be_x64_leaf_cnt_i64(auto params, auto n) {
  if (al_is_null(params)) {
    return n;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    return xa_be_x64_leaf_cnt_i64(
      al_tail(params),
      al_if((al_equal(fty, "i64") || al_equal(fty, "int")), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
/// On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
[[nodiscard]] AlVal xa_be_x64_leaf_chk_loop_td(auto params, auto pos, auto gi, auto win64_p, auto use_bias, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_chk_loop_td(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        gi,
        win64_p,
        use_bias,
        acc
      );
    } else {
      const auto reg = al_if(al_truthy(win64_p), [&]() { return al_nth(pos, sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9})); }, [&]() { return al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})); });
      if (al_truthy(use_bias) && (al_equal(fty, "i64") || al_equal(fty, "int"))) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{148}, int64_t{0}, reg, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{61}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
        return xa_be_x64_leaf_chk_loop_td(
          al_tail(params),
          al_fx_add(pos, int64_t{1}),
          al_fx_add(gi, int64_t{1}),
          win64_p,
          use_bias,
          _x_th_4
        );
      } else if (al_equal(fty, "i64") || al_equal(fty, "int")) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{27}, int64_t{0}, reg), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_5);
        return xa_be_x64_leaf_chk_loop_td(
          al_tail(params),
          al_fx_add(pos, int64_t{1}),
          al_fx_add(gi, int64_t{1}),
          win64_p,
          use_bias,
          _x_th_6
        );
      } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56")) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
          int64_t{35},
          int64_t{0},
          (al_equal(fty, "leaf-ptr56") ? int64_t{56} : int64_t{60})
        ), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
        return xa_be_x64_leaf_chk_loop_td(
          al_tail(params),
          al_fx_add(pos, int64_t{1}),
          al_fx_add(gi, int64_t{1}),
          win64_p,
          use_bias,
          _x_th_4
        );
      } else {
        return xa_be_x64_leaf_chk_loop_td(
          al_tail(params),
          al_fx_add(pos, int64_t{1}),
          al_fx_add(gi, int64_t{1}),
          win64_p,
          use_bias,
          acc
        );
      }
    }
  }
}

/// Count total non-f64 (GPR) parameters in `params`.
// local
[[nodiscard]] AlVal xa_be_x64_leaf_cnt_gpr(auto params, auto n) {
  if (al_is_null(params)) {
    return n;
  } else {
    return xa_be_x64_leaf_cnt_gpr(
      al_tail(params),
      al_if(al_equal(xa_be_x64_param_fty(al_head(params)), "f64"), [&]() { return n; }, [&]() { return al_fx_add(n, int64_t{1}); })
    );
  }
}

/// Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
/// (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
// local
[[nodiscard]] AlVal xa_be_x64_leaf_chk_i64_or_loop(auto params, auto gi, auto seen_i64, auto acc) {
  if (al_is_null(params)) {
    if (al_truthy(seen_i64)) {
      return al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{61}), acc));
    } else {
      return acc;
    }
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_chk_i64_or_loop(al_tail(params), gi, seen_i64, acc);
    } else {
      const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      if (al_equal(fty, "i64") || al_equal(fty, "int")) {
        const auto a1 = al_if(al_truthy(seen_i64), [&]() { return al_cons(al_list(int64_t{25}, int64_t{0}, int64_t{9}), al_cons(al_list(int64_t{148}, int64_t{9}, reg, int64_t{10}, int64_t{0}, int64_t{0}), acc)); }, [&]() { return al_cons(al_list(int64_t{148}, int64_t{0}, reg, int64_t{10}, int64_t{0}, int64_t{0}), acc); });
        return xa_be_x64_leaf_chk_i64_or_loop(al_tail(params), al_fx_add(gi, int64_t{1}), true, a1);
      } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56")) {
        const auto a1 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{9}), al_cons(al_list(
          int64_t{35},
          int64_t{9},
          (al_equal(fty, "leaf-ptr56") ? int64_t{56} : int64_t{60})
        ), al_cons(al_list(int64_t{1}, int64_t{9}, reg), acc)));
        return xa_be_x64_leaf_chk_i64_or_loop(al_tail(params), al_fx_add(gi, int64_t{1}), seen_i64, a1);
      } else {
        return xa_be_x64_leaf_chk_i64_or_loop(
          al_tail(params),
          al_fx_add(gi, int64_t{1}),
          seen_i64,
          acc
        );
      }
    }
  }
}

/// Emit non-negative fast-filter `((a0 | a1 | ...) >>> 60)` OR'd into `r11` (leaves `rax` = top nibble, `r11` = guard | top nibble).
// local
[[nodiscard]] AlVal xa_be_x64_leaf_chk_nn_loop(auto params, auto gi, auto seen, auto acc) {
  if (al_is_null(params)) {
    if (al_truthy(seen)) {
      return al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{60}), acc));
    } else {
      return acc;
    }
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_chk_nn_loop(al_tail(params), gi, seen, acc);
    } else {
      const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      const auto a1 = al_if(al_truthy(seen), [&]() { return al_cons(al_list(int64_t{25}, int64_t{0}, reg), acc); }, [&]() { return al_cons(al_list(int64_t{1}, int64_t{0}, reg), acc); });
      return xa_be_x64_leaf_chk_nn_loop(al_tail(params), al_fx_add(gi, int64_t{1}), true, a1);
    }
  }
}

/// Emit fast non-negative 60-bit filter `(a0 | a1 | ...) >>> 60` into `rax` and OR into `r11` onto `acc`.
[[nodiscard]] AlVal xa_be_x64_leaf_chk_nn_args(auto params, auto acc) {
  return xa_be_x64_leaf_chk_nn_loop(params, int64_t{0}, nullptr, acc);
}

/// Emit `(a0 | a1 | ...) >>> 60` into `rax` (sets ZF iff all integer params are in `[0, 2^60-1]`).
[[nodiscard]] AlVal xa_be_x64_leaf_nn_test_rax(auto params, auto gi, auto seen, auto acc) {
  if (al_is_null(params)) {
    if (al_truthy(seen)) {
      return al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{60}), acc);
    } else {
      return acc;
    }
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_nn_test_rax(al_tail(params), gi, seen, acc);
    } else {
      const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      const auto a1 = al_if(al_truthy(seen), [&]() { return al_cons(al_list(int64_t{25}, int64_t{0}, reg), acc); }, [&]() { return al_cons(al_list(int64_t{1}, int64_t{0}, reg), acc); });
      return xa_be_x64_leaf_nn_test_rax(al_tail(params), al_fx_add(gi, int64_t{1}), true, a1);
    }
  }
}

/// Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`.
[[nodiscard]] AlVal xa_be_x64_leaf_chk_args_td(auto params, auto win64_p, auto acc) {
  const auto ni64 = xa_be_x64_leaf_cnt_i64(params, int64_t{0});
  const auto use_bias = (ni64 >= int64_t{2});
  const auto a0 = al_if(al_truthy(use_bias), [&]() { return al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{1152921504606846976LL}), acc); }, [&]() { return acc; });
  if (al_truthy(use_bias) &&
    (!al_truthy(win64_p)) &&
    (xa_be_x64_leaf_cnt_gpr(params, int64_t{0}) <= int64_t{5})) {
    return xa_be_x64_leaf_chk_i64_or_loop(params, int64_t{0}, nullptr, a0);
  } else {
    return xa_be_x64_leaf_chk_loop_td(params, int64_t{0}, int64_t{0}, win64_p, use_bias, a0);
  }
}

/// Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
/// ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
[[nodiscard]] AlVal xa_be_x64_leaf_tag_args_td(auto params, auto pos, auto gi, auto fi, auto win64_p, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64")) {
      const auto a1 = al_if((al_truthy(win64_p) && (!(fi == pos))), [&]() { return al_cons(al_list(int64_t{94}, fi, pos), acc); }, [&]() { return acc; });
      return xa_be_x64_leaf_tag_args_td(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        win64_p,
        a1
      );
    } else {
      const auto src = al_if(al_truthy(win64_p), [&]() { return al_nth(pos, sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9})); }, [&]() { return al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})); });
      const auto reg = al_if(al_truthy(win64_p), [&]() { return al_nth(gi, sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9})); }, [&]() { return src; });
      const auto a0 = al_if((!(reg == src)), [&]() { return al_cons(al_list(int64_t{1}, reg, src), acc); }, [&]() { return acc; });
      const auto a1 = [&]() -> AlVal {
        if (al_equal(fty, "i64") ||
          al_equal(fty, "int") ||
          al_equal(fty, "u64") ||
          al_equal(fty, "c-ptr") ||
          al_equal(fty, "leaf-ptr56")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), a0);
        } else if (al_equal(fty, "leaf-raw64")) {
          return a0;
        } else if (al_equal(fty, "leaf-rawbool")) {
          [[maybe_unused]] const auto _x_th_1 = a0;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{141}, reg), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, reg, reg), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", reg), _x_th_3);
          return al_cons(al_list(int64_t{141}, reg), _x_th_4);
        } else if (al_equal(fty, "i32")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{145}, int64_t{32}, reg, reg), a0));
        } else if (al_equal(fty, "u32")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{56}, reg, reg), a0));
        } else if (al_equal(fty, "bool")) {
          [[maybe_unused]] const auto _x_th_1 = a0;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{141}, reg), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, reg, reg), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_5);
          return al_cons(al_list(int64_t{1}, reg, int64_t{11}), _x_th_6);
        } else {
          throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-tag-args-td: unsupported type: ", fty)));
        }
      }();
      return xa_be_x64_leaf_tag_args_td(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        al_fx_add(gi, int64_t{1}),
        fi,
        win64_p,
        a1
      );
    }
  }
}

/// Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF) in the
/// three-symbol layout: frameless `c-sym`, then `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` (local non-dot labels;
/// on Win64 `xa-obj-x64-collect-unwind` gives the framed slow path exact `.pdata`/`.xdata`).
/// The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
/// Representation tags (nil for the int-only paths) pick each argument's entry check and packing.
[[nodiscard]] AlVal xa_be_x64_leaf_emit_tramp_td(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err, auto clone, auto td) {
  return xa_be_x64_leaf_emit_tramp_tags(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    on_err,
    clone,
    td,
    nullptr
  );
}

/// Tag-aware x86-64 `--lib` leaf-entry trampoline (see `xa-be-x64-leaf-emit-tramp-td`).
[[nodiscard]] AlVal xa_be_x64_leaf_emit_tramp_tags(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err, auto clone, auto td, auto tags) {
  const auto eps = xa_be_leaf_entry_params(params, tags);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  const auto l_slow = xa_be_leaf_slow_lbl(c_sym);
  const auto slow0 = [&]() -> AlVal {
    if (al_truthy(win64_p)) {
      return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err);
    } else {
      return xa_be_x64_emit_export_c_tramp_sysv_v2_err(
        c_sym,
        alien_fn,
        params,
        ret_ty,
        tc_r15_p,
        on_err
      );
    }
  }();
  const auto g0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{0}, c_sym));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{16}, int64_t{11}, "rt_lib_init_state"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{33}, int64_t{11}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_lib_err_active"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{10}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_lib_init_errbuf"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{31}, int64_t{10}, int64_t{255}), _x_th_6);
    return al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{10}), _x_th_7);
  }();
  const auto g1 = al_cons(al_list(int64_t{5}, "ne", l_slow), xa_be_x64_leaf_chk_args_td(eps, win64_p, g0));
  const auto g2 = xa_be_x64_leaf_tag_args_td(eps, int64_t{0}, int64_t{0}, int64_t{0}, win64_p, g1);
  if (al_equal(al_head(slow0), al_list(int64_t{0}, c_sym))) {
    return xa_rev_prepend(
      g2,
      al_cons(al_list(int64_t{0}, xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(clone, al_cons(al_list(int64_t{0}, l_slow), al_tail(slow0))))
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: ", c_sym)));
  }
}

/// Build the verified register-only leaf body clone of export d (target label flbl) from idx for td as
/// `(clone . tags)` (tags nil for the int-only paths, the representation tags of a unified AIR-L clone otherwise), or
/// nil. Unified clones holding a `(trap "leaf_bail")` decline here: lowering it needs the explicit internal clone
/// context of the framed Tier-2 codegen (Section 3.5), never the `no-tc` attribute alone.
[[nodiscard]] AlVal xa_be_x64_leaf_clone_try_tags(auto d, auto flbl, auto idx, auto td) {
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto hit = al_get(idx, flbl);
  const auto has_f64 = al_or(al_equal(ret_ty, "f64"), [&]() -> AlVal { return xa_be_leaf_has_f64_p(params); });
  const auto name_ok = al_and(
    al_is_pair(hit),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, win64_p, int64_t{0}, int64_t{0}),
        [&]() -> AlVal {
          return al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))));
        }
      );
    }
  );
  if (!al_truthy(name_ok)) {
    return nullptr;
  } else if (al_truthy(has_f64)) {
    const auto u = xa_be_leaf_unbox_air_tags(al_head(hit), params, ret_ty);
    const auto cl = [&]() -> AlVal {
      if (al_is_null(u) || al_truthy(xa_be_leaf_fn_has_bail_p(al_head(u)))) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_compile_clone_tags(
          al_head(u),
          flbl,
          c_sym,
          params,
          al_tail(u),
          win64_p,
          td
        );
      }
    }();
    if (al_is_null(cl)) {
      return nullptr;
    } else {
      return al_cons(cl, al_tail(u));
    }
  } else if (al_truthy(win64_p) && al_truthy(xa_be_x64_leaf_air_ok_p(al_head(hit), params, ret_ty))) {
    const auto cl = xa_be_x64_leaf_compile_clone(al_head(hit), flbl, c_sym, params, ret_ty, win64_p, td);
    if (al_is_null(cl)) {
      return nullptr;
    } else {
      return al_cons(cl, nullptr);
    }
  } else if ((!al_truthy(win64_p)) && al_truthy(xa_be_x64_leaf_air_ok_p(al_head(hit), params, ret_ty))) {
    const auto cl = xa_be_x64_leaf_clone_ir_opts(
      al_tail(hit),
      flbl,
      al_cat(".Lleaf_", c_sym),
      al_cat(".Llf_", al_cat(c_sym, "_")),
      xa_be_x64_leaf_fix_regs(params, int64_t{0}, nullptr),
      ret_ty,
      nullptr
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

/// Legacy clone entry (shared freestanding trampolines pack arguments without representation tags): a unified clone
/// is returned only when every tag packs identically there.
[[nodiscard]] AlVal xa_be_x64_leaf_clone_try(auto d, auto flbl, auto idx, auto td) {
  const auto r = xa_be_x64_leaf_clone_try_tags(d, flbl, idx, td);
  if (al_is_pair(r) && al_truthy(xa_be_leaf_legacy_tags_p(al_tail(r)))) {
    return al_head(r);
  } else {
    return nullptr;
  }
}

/// Build the leaf-entry trampoline of export d (target label flbl) from idx for target td, or nil when proofs decline.
/// Every eligible `--lib` export (int-only, f64, mixed, c-ptr, u64, bool) goes through the unified AIR-L pipeline and
/// the three-symbol layout; there is no separate int-only path.
[[nodiscard]] AlVal xa_be_x64_leaf_tramp_try(auto d, auto flbl, auto idx, auto td) {
  const auto u = xa_be_x64_leaf_u_try(d, flbl, idx, td);
  if (al_is_null(u)) {
    return nullptr;
  } else {
    return xa_be_x64_leaf_emit_tramp3(
      xa_ffi_exp_c_sym(d),
      flbl,
      xa_ffi_exp_params(d),
      al_str(xa_ffi_exp_ret(d)),
      xa_ffi_exp_on_error(d),
      u,
      td,
      al_at_c<4>(u)
    );
  }
}

/// Compile a unified AIR-L clone with MIR `ret-conv = nil` (the converted value is already in rax/xmm0) and the
/// tagged-argument registers taken from the representation tags.
[[nodiscard]] AlVal xa_be_x64_leaf_compile_clone_tags(auto lfn, auto flbl, auto c_sym, auto params, auto tags, auto win64_p, auto td) {
  const auto ra_tgt = al_if(al_truthy(win64_p), [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }, [&]() { return xa_be_x64_leaf_ra_tgt_sysv(); });
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
    lfn,
    fm,
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    ra_tgt,
    AlMap{},
    td,
    nullptr,
    nullptr
  );
  if (al_truthy(xa_air_err_p(cr)) ||
    (!(al_is_null(xa_cmod_xcmdata(al_nth(int64_t{1}, al_tail(cr))))))) {
    return nullptr;
  } else {
    return xa_be_x64_leaf_clone_ir_opts(
      al_nth(int64_t{0}, al_tail(cr)),
      flbl,
      al_cat(".Lleaf_", c_sym),
      al_cat(".Llf_", al_cat(c_sym, "_")),
      xa_be_x64_leaf_fix_regs_tags(
        xa_be_leaf_entry_params(params, tags),
        al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); }),
        int64_t{0},
        nullptr
      ),
      xa_be_leaf_clone_ret_ty(lfn),
      win64_p
    );
  }
}

/// Argument GPRs holding tagged fixnums after tag-aware entry packing (skipping `f64` params).
[[nodiscard]] AlVal xa_be_x64_leaf_fix_regs_tags(auto eps, auto regs, auto gi, auto acc) {
  if (al_is_null(eps)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(eps));
    if (al_equal(fty, "f64")) {
      return xa_be_x64_leaf_fix_regs_tags(al_tail(eps), regs, gi, acc);
    } else if (al_truthy(xa_be_leaf_tagged_fty_p(fty))) {
      return xa_be_x64_leaf_fix_regs_tags(
        al_tail(eps),
        regs,
        al_fx_add(gi, int64_t{1}),
        al_cons(al_nth(gi, regs), acc)
      );
    } else {
      return xa_be_x64_leaf_fix_regs_tags(al_tail(eps), regs, al_fx_add(gi, int64_t{1}), acc);
    }
  }
}

/// True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
[[nodiscard]] AlVal xa_be_x64_leaf_pure_def_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if (al_equal(op, int64_t{145})) {
    return (al_equal(al_nth(int64_t{2}, ins), r) && (!(al_equal(al_nth(int64_t{3}, ins), r))));
  } else if (!(al_equal(al_nth(int64_t{1}, ins), r))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{4}, int64_t{16}, int64_t{80})))) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{14},
      int64_t{38},
      int64_t{56},
      int64_t{77},
      int64_t{135},
      int64_t{143},
      int64_t{245}
    )
  ))) {
    return (!(al_equal(al_nth(int64_t{2}, ins), r)));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{40},
      int64_t{42},
      int64_t{44},
      int64_t{120},
      int64_t{148},
      int64_t{187},
      int64_t{246},
      int64_t{247}
    )
  ))) {
    return ((!(al_equal(al_nth(int64_t{2}, ins), r))) && (!(al_equal(al_nth(int64_t{3}, ins), r))));
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{27}, int64_t{163})))) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else {
    return nullptr;
  }
}

/// Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`.
[[nodiscard]] AlVal xa_be_x64_leaf_r11_dead_wl(auto wl, auto r, auto tails, auto seen) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto xs = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_is_null(xs)) {
      return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen);
    } else if (!al_is_pair(al_head(xs))) {
      return nullptr;
    } else if (al_equal(al_head(al_head(xs)), int64_t{21})) {
      if (al_truthy(xa_be_x64_leaf_in_p(r, sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{8})))) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen);
      }
    } else if (al_equal(al_head(al_head(xs)), int64_t{0})) {
      const auto l = al_nth(int64_t{1}, al_head(xs));
      if (al_has(seen, l)) {
        return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen);
      } else {
        return xa_be_x64_leaf_r11_dead_wl(al_cons(al_tail(xs), rest), r, tails, al_put(seen, l, true));
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{7}, int64_t{8})))) {
      const auto tgt = al_nth(int64_t{1}, al_head(xs));
      if (al_has(seen, tgt)) {
        return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen);
      } else if (al_has(tails, tgt)) {
        return xa_be_x64_leaf_r11_dead_wl(
          al_cons(al_get(tails, tgt), rest),
          r,
          tails,
          al_put(seen, tgt, true)
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{5}, int64_t{6})))) {
      const auto tgt = al_nth(int64_t{2}, al_head(xs));
      if (al_has(seen, tgt)) {
        return xa_be_x64_leaf_r11_dead_wl(al_cons(al_tail(xs), rest), r, tails, seen);
      } else if (al_has(tails, tgt)) {
        return xa_be_x64_leaf_r11_dead_wl(
          al_cons(al_tail(xs), al_cons(al_get(tails, tgt), rest)),
          r,
          tails,
          al_put(seen, tgt, true)
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_leaf_pure_def_p(al_head(xs), r))) {
      return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen);
    } else if (al_truthy(xa_be_x64_leaf_reads_reg_p(al_head(xs), r))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_r11_dead_wl(al_cons(al_tail(xs), rest), r, tails, seen);
    }
  }
}

/// Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path.
[[nodiscard]] AlVal xa_be_x64_leaf_r11_dead_p(auto xs, auto r, auto tails, auto seen) {
  return xa_be_x64_leaf_r11_dead_wl(al_list(xs), r, tails, seen);
}

/// Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
/// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
[[nodiscard]] AlVal xa_be_x64_leaf_compile_clone_opts(auto lfn, auto flbl, auto c_sym, auto params, auto ret_ty, auto win64_p, auto td, auto untag_p) {
  const auto ra_tgt = al_if(al_truthy(win64_p), [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }, [&]() { return xa_be_x64_leaf_ra_tgt_sysv(); });
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
    lfn,
    fm,
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    ra_tgt,
    AlMap{},
    td,
    nullptr,
    nullptr
  );
  if (al_truthy(xa_air_err_p(cr))) {
    return nullptr;
  } else {
    const auto pl = al_tail(cr);
    const auto ir = al_nth(int64_t{0}, pl);
    const auto cm_out = al_nth(int64_t{1}, pl);
    if (!al_is_null(xa_cmod_xcmdata(cm_out))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_clone_ir_opts(
        ir,
        flbl,
        al_cat(".Lleaf_", c_sym),
        al_cat(".Llf_", al_cat(c_sym, "_")),
        [&]() -> AlVal {
          if (al_truthy(untag_p)) {
            return nullptr;
          } else {
            return xa_be_x64_leaf_fix_regs_td(
              params,
              al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); }),
              int64_t{0},
              nullptr
            );
          }
        }(),
        ret_ty,
        win64_p
      );
    }
  }
}

/// Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
[[nodiscard]] AlVal xa_be_x64_leaf_compile_clone(auto lfn, auto flbl, auto c_sym, auto params, auto ret_ty, auto win64_p, auto td) {
  return xa_be_x64_leaf_compile_clone_opts(
    lfn,
    flbl,
    c_sym,
    params,
    ret_ty,
    win64_p,
    td,
    nullptr
  );
}

/// AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15).
[[nodiscard]] AlVal xa_be_a64_leaf_ra_tgt() {
  return xa_air_ra_mk_target(
    "aarch64",
    nullptr,
    nullptr,
    al_list(
      "x0",
      "x1",
      "x2",
      "x3",
      "x4",
      "x5",
      "x6",
      "x7",
      "x8",
      "x9",
      "x10",
      "x11",
      "x12",
      "x13",
      "x14",
      "x15"
    ),
    al_list(
      "d0",
      "d1",
      "d2",
      "d3",
      "d4",
      "d5",
      "d6",
      "d7",
      "d16",
      "d17",
      "d18",
      "d19",
      "d20",
      "d21",
      "d22",
      "d23",
      "d24",
      "d25",
      "d26",
      "d27",
      "d28",
      "d29"
    ),
    nullptr,
    al_list(
      "x18",
      "x19",
      "x20",
      "x21",
      "x22",
      "x23",
      "x24",
      "x25",
      "x26",
      "x27",
      "x28",
      "x29",
      "x30",
      "sp",
      "d8",
      "d9",
      "d10",
      "d11",
      "d12",
      "d13",
      "d14",
      "d15"
    ),
    al_list("x16", "x17"),
    int64_t{16},
    al_list("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"),
    al_list("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7")
  );
}

/// Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
/// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
[[nodiscard]] AlVal xa_be_a64_leaf_compile_clone_opts(auto lfn, auto flbl, auto c_sym, auto ps, auto rt, auto untag_p) {
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
    lfn,
    fm,
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_a64_leaf_ra_tgt(),
    AlMap{},
    nullptr
  );
  if (al_truthy(xa_air_err_p(cr))) {
    return nullptr;
  } else {
    const auto pl = al_tail(cr);
    const auto ir = al_nth(int64_t{0}, pl);
    const auto cm_out = al_nth(int64_t{1}, pl);
    const auto rc = xa_be_leaf_count_regs(ps, int64_t{0}, int64_t{0});
    if (!al_is_null(xa_cmod_xcmdata(cm_out))) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_clone_fp(
        ir,
        flbl,
        c_sym,
        al_if(al_truthy(untag_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_leaf_fix_regs(ps, int64_t{0}, nullptr); }),
        al_head(rc),
        al_tail(rc),
        rt
      );
    }
  }
}

/// Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
[[nodiscard]] AlVal xa_be_a64_leaf_compile_clone(auto lfn, auto flbl, auto c_sym, auto ps, auto rt) {
  return xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, ps, rt, nullptr);
}

/// Compile a unified AArch64 AIR-L clone with `ret-conv = nil` and tag-derived tagged-argument registers.
[[nodiscard]] AlVal xa_be_a64_leaf_compile_clone_tags(auto lfn, auto flbl, auto c_sym, auto ps, auto tags) {
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
    lfn,
    fm,
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_a64_leaf_ra_tgt(),
    AlMap{},
    nullptr
  );
  const auto rc = xa_be_leaf_count_regs(ps, int64_t{0}, int64_t{0});
  if (al_truthy(xa_air_err_p(cr)) ||
    (!(al_is_null(xa_cmod_xcmdata(al_nth(int64_t{1}, al_tail(cr))))))) {
    return nullptr;
  } else {
    return xa_be_a64_leaf_clone_fp(
      al_nth(int64_t{0}, al_tail(cr)),
      flbl,
      c_sym,
      xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(ps, tags), int64_t{0}, nullptr),
      al_head(rc),
      al_tail(rc),
      xa_be_leaf_clone_ret_ty(lfn)
    );
  }
}

/// True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_params_i64_p(auto params) {
  if (al_is_null(params)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    return (al_equal(fty, "i64") || al_equal(fty, "int"));
  }())) {
    return xa_be_leaf_ut_params_i64_p(al_tail(params));
  } else {
    return nullptr;
  }
}

/// Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_div8(auto k) {
  if (al_is_int(k) && (!al_is_f64(k)) && (al_mod(k, int64_t{8}) == int64_t{0})) {
    const auto q = al_div(k, int64_t{8});
    if ((q >= int64_t{-1152921504606846976LL}) && (q <= int64_t{1152921504606846975LL})) {
      return q;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`.
[[nodiscard]] AlVal xa_be_leaf_ut_peel(auto bid, auto blks, auto blkidx, auto ic, auto seen, auto left, auto aliases) {
  if ((left <= int64_t{0}) || al_has(seen, bid)) {
    return al_list(bid, aliases);
  } else {
    const auto g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx);
    if (al_is_null(g)) {
      return al_list(bid, aliases);
    } else {
      const auto nid = al_nth(int64_t{1}, g);
      const auto bi = al_nth(int64_t{2}, g);
      if ((nid == int64_t{0}) || (!(al_get(ic, nid) == int64_t{1}))) {
        return al_list(bid, aliases);
      } else {
        const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(bi)));
        return xa_be_leaf_ut_peel(
          nid,
          blks,
          blkidx,
          ic,
          al_put(seen, bid, true),
          al_fx_sub(left, int64_t{1}),
          al_cons(al_cons(dn, al_nth(int64_t{0}, g)), aliases)
        );
      }
    }
  }
}

/// Collect target block IDs from terminator `tm` onto `wl`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_term_succs(auto tm, auto blkidx, auto wl) {
  if (al_is_null(tm)) {
    return wl;
  } else {
    return xa_be_leaf_ut_ops_succs(xa_air_term_args(tm), blkidx, wl);
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_ops_succs(auto ops, auto blkidx, auto wl) {
  if (al_is_null(ops)) {
    return wl;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto id = al_get(blkidx, al_nth(int64_t{1}, o));
      return xa_be_leaf_ut_ops_succs(
        al_tail(ops),
        blkidx,
        al_if(al_is_null(id), [&]() { return wl; }, [&]() { return al_cons(id, wl); })
      );
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      const auto id = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, o)));
      return xa_be_leaf_ut_ops_succs(
        al_tail(ops),
        blkidx,
        al_if(al_is_null(id), [&]() { return wl; }, [&]() { return al_cons(id, wl); })
      );
    } else {
      return xa_be_leaf_ut_ops_succs(al_tail(ops), blkidx, wl);
    }
  }
}

/// BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`.
[[nodiscard]] AlVal xa_be_leaf_ut_reach(auto wl, auto blks, auto blkidx, auto seen, auto ord) {
  if (al_is_null(wl)) {
    return al_cons(seen, al_reverse(ord));
  } else {
    const auto b = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_has(seen, b)) {
      return xa_be_leaf_ut_reach(rest, blks, blkidx, seen, ord);
    } else {
      const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
      return xa_be_leaf_ut_reach(
        xa_be_leaf_ut_term_succs(tm, blkidx, rest),
        blks,
        blkidx,
        al_put(seen, b, true),
        al_cons(b, ord)
      );
    }
  }
}

/// True when no terminator operand in `ops` targets block name `bnm`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_ops_no_tgt_p(auto ops, auto bnm) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_nth(int64_t{1}, o), bnm)) {
      return nullptr;
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref")) &&
      al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, o)), bnm)) {
      return nullptr;
    } else {
      return xa_be_leaf_ut_ops_no_tgt_p(al_tail(ops), bnm);
    }
  }
}

/// Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`.
[[nodiscard]] AlVal xa_be_leaf_ut_cfg_ok_p(auto ord, auto body_bid, auto blks) {
  if (al_is_null(ord)) {
    return true;
  } else {
    const auto b = al_head(ord);
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto body_nm = xa_air_blk_name(al_vec_ref(blks, body_bid));
    if (((!(b == int64_t{0})) && (!al_is_null(xa_air_blk_params(blk)))) ||
      al_equal(top, "trap") ||
      al_equal(top, "switch") ||
      ((!al_is_null(tm)) &&
        (!(al_truthy(xa_be_leaf_ut_ops_no_tgt_p(xa_air_term_args(tm), body_nm)))))) {
      return nullptr;
    } else {
      return xa_be_leaf_ut_cfg_ok_p(al_tail(ord), body_bid, blks);
    }
  }
}

/// Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_add_uc(auto ops, auto uc) {
  if (al_is_null(ops)) {
    return uc;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(o);
      const auto c = al_get(uc, vn);
      return xa_be_leaf_ut_add_uc(
        al_tail(ops),
        al_put(uc, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_be_leaf_ut_add_uc(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), uc);
    } else {
      return xa_be_leaf_ut_add_uc(al_tail(ops), uc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_scan_insts(auto insts, auto i, auto n, auto fdef, auto uc) {
  if (i >= n) {
    return al_cons(fdef, uc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto f1 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_put(fdef, xa_air_v_dst_name(al_head(ds)), ins); }, [&]() { return fdef; });
    return xa_be_leaf_ut_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      f1,
      xa_be_leaf_ut_add_uc(xa_air_inst_args(ins), uc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_scan_ord(auto ord, auto blks, auto fdef, auto uc) {
  if (al_is_null(ord)) {
    return al_cons(fdef, uc);
  } else {
    const auto blk = al_vec_ref(blks, al_head(ord));
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_be_leaf_ut_scan_insts(insts, int64_t{0}, al_len(insts), fdef, uc);
    const auto tm = xa_air_blk_term(blk);
    const auto uc1 = al_if(al_is_null(tm), [&]() { return al_tail(r); }, [&]() { return xa_be_leaf_ut_add_uc(xa_air_term_args(tm), al_tail(r)); });
    return xa_be_leaf_ut_scan_ord(al_tail(ord), blks, al_head(r), uc1);
  }
}

/// Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_root(auto vn, auto fdef, auto p_al, auto left) {
  if (left <= int64_t{0}) {
    return vn;
  } else {
    const auto pa = al_get(p_al, vn);
    if (!al_is_null(pa)) {
      return pa;
    } else {
      const auto di = al_get(fdef, vn);
      if (al_is_null(di)) {
        return vn;
      } else {
        const auto op = al_str(xa_air_inst_op(di));
        const auto as = xa_air_inst_args(di);
        if ((al_equal(op, "l.val.bits") ||
            al_equal(op, "l.fix.word") ||
            al_equal(op, "h.refine") ||
            al_equal(op, "l.copy")) &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
          return xa_be_leaf_ut_root(
            xa_air_v_op_arg1(al_head(as)),
            fdef,
            p_al,
            al_fx_sub(left, int64_t{1})
          );
        } else {
          return vn;
        }
      }
    }
  }
}

/// Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
/// returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_cmp_bound(auto cn, auto want_t, auto fdef, auto p_al) {
  const auto ci = al_get(fdef, cn);
  if (al_is_null(ci)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(ci));
    const auto as = xa_air_inst_args(ci);
    if (!((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")))) {
      return nullptr;
    } else {
      const auto q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      const auto rx = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, p_al, int64_t{12});
      if (al_is_null(q) || (q < int64_t{-1000000000}) || (q > int64_t{1000000000})) {
        return nullptr;
      } else if ((al_truthy(want_t) && al_equal(op, "l.lt")) ||
        ((!al_truthy(want_t)) && al_equal(op, "l.ge"))) {
        return al_list(rx, al_sym("hi"), (q - int64_t{1}));
      } else if ((al_truthy(want_t) && al_equal(op, "l.le")) ||
        ((!al_truthy(want_t)) && al_equal(op, "l.gt"))) {
        return al_list(rx, al_sym("hi"), q);
      } else if ((al_truthy(want_t) && al_equal(op, "l.gt")) ||
        ((!al_truthy(want_t)) && al_equal(op, "l.le"))) {
        return al_list(rx, al_sym("lo"), (q + int64_t{1}));
      } else if ((al_truthy(want_t) && al_equal(op, "l.ge")) ||
        ((!al_truthy(want_t)) && al_equal(op, "l.lt"))) {
        return al_list(rx, al_sym("lo"), q);
      } else {
        return nullptr;
      }
    }
  }
}

/// Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
/// Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_dag_collect(auto wl, auto rx, auto bdef, auto fdef, auto p_al, auto seen, auto ord) {
  if (al_is_null(wl)) {
    return al_cons(seen, ord);
  } else {
    const auto v = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_equal(xa_be_leaf_ut_root(v, fdef, p_al, int64_t{12}), rx) || al_has(seen, v)) {
      return xa_be_leaf_ut_dag_collect(rest, rx, bdef, fdef, p_al, seen, ord);
    } else {
      const auto di = al_get(bdef, v);
      if (al_is_null(di)) {
        return nullptr;
      } else {
        const auto op = al_str(xa_air_inst_op(di));
        const auto as = xa_air_inst_args(di);
        if ((al_equal(op, "l.val.bits") ||
            al_equal(op, "l.fix.word") ||
            al_equal(op, "h.refine") ||
            al_equal(op, "l.copy")) &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
          return xa_be_leaf_ut_dag_collect(
            al_cons(xa_air_v_op_arg1(al_head(as)), rest),
            rx,
            bdef,
            fdef,
            p_al,
            al_put(seen, v, true),
            al_cons(v, ord)
          );
        } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub") || al_equal(op, "l.mul")) &&
          (xa_list_len(as) == int64_t{2})) {
          const auto w1 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")), [&]() { return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), rest); }, [&]() { return rest; });
          const auto w2 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")), [&]() { return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), w1); }, [&]() { return w1; });
          return xa_be_leaf_ut_dag_collect(
            w2,
            rx,
            bdef,
            fdef,
            p_al,
            al_put(seen, v, true),
            al_cons(v, ord)
          );
        } else if ((al_equal(op, "l.shl") || al_equal(op, "l.sar") || al_equal(op, "l.and")) &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
          return xa_be_leaf_ut_dag_collect(
            al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), rest),
            rx,
            bdef,
            fdef,
            p_al,
            al_put(seen, v, true),
            al_cons(v, ord)
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_dag_iuc(auto ord, auto bdef, auto seen, auto iuc) {
  if (al_is_null(ord)) {
    return iuc;
  } else {
    const auto di = al_get(bdef, al_head(ord));
    return xa_be_leaf_ut_dag_iuc(
      al_tail(ord),
      bdef,
      seen,
      xa_be_leaf_ut_add_uc(xa_air_inst_args(di), iuc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_dag_closed_p(auto ord, auto uc, auto iuc) {
  if (al_is_null(ord)) {
    return true;
  } else {
    const auto v = al_head(ord);
    if (al_equal(al_get(uc, v), al_get(iuc, v))) {
      return xa_be_leaf_ut_dag_closed_p(al_tail(ord), uc, iuc);
    } else {
      return nullptr;
    }
  }
}

/// Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!).
// local
[[nodiscard]] AlVal xa_be_leaf_ut_iv_op(auto o, auto rx, auto xlo, auto xhi, auto ivm, auto fdef, auto p_al) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
    if (al_is_null(q)) {
      return nullptr;
    } else {
      return al_cons(q, q);
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(o);
    if (al_equal(xa_be_leaf_ut_root(vn, fdef, p_al, int64_t{12}), rx)) {
      return al_cons(xlo, xhi);
    } else {
      return al_get(ivm, vn);
    }
  } else {
    return nullptr;
  }
}

/// Absolute value of integer `x` for Stage-0 interval product bounds.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_abs(auto x) {
  if (x < int64_t{0}) {
    return (int64_t{0} - x);
  } else {
    return x;
  }
}

/// True when operand `o` is a raw `l.sar` result (not a scaled multiple-of-8 tagged word).
// local
[[nodiscard]] AlVal xa_be_leaf_ut_is_sar_op_p(auto o, auto fdef) {
  return al_and(
    al_eq(xa_air_v_op_tag(o), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto di = al_get(fdef, xa_air_v_op_arg1(o));
        return ((!al_is_null(di)) && al_equal(al_str(xa_air_inst_op(di)), "l.sar"));
      }();
    }
  );
}

/// Return the unscaled source operand of `(l.sar src (i 3))` when `o` is that `var`, else nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_sar3_src(auto o, auto fdef) {
  if (!(al_eq(xa_air_v_op_tag(o), al_sym("var")))) {
    return nullptr;
  } else {
    const auto di = al_get(fdef, xa_air_v_op_arg1(o));
    if ((!al_is_null(di)) &&
      al_equal(al_str(xa_air_inst_op(di)), "l.sar") &&
      (xa_list_len(xa_air_inst_args(di)) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(di)), al_list(al_sym("imm-i"), int64_t{3}))) {
      return al_nth(int64_t{0}, xa_air_inst_args(di));
    } else {
      return nullptr;
    }
  }
}

/// Evaluate exact unscaled product interval `[lo, hi]` for tagged `(l.mul (l.sar s0 3) s1)` or commuted form, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_mul_iv(auto a0, auto a1, auto rx, auto xlo, auto xhi, auto ivm, auto fdef, auto p_al) {
  const auto u0 = xa_be_leaf_ut_sar3_src(a0, fdef);
  const auto u1 = al_if(al_is_null(u0), [&]() { return xa_be_leaf_ut_sar3_src(a1, fdef); }, [&]() { return nullptr; });
  const auto p0 = [&]() -> AlVal {
    if ((!al_is_null(u0)) && (!(al_truthy(xa_be_leaf_ut_is_sar_op_p(a1, fdef))))) {
      return al_cons(u0, a1);
    } else if ((!al_is_null(u1)) && (!(al_truthy(xa_be_leaf_ut_is_sar_op_p(a0, fdef))))) {
      return al_cons(u1, a0);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(p0)) {
    return nullptr;
  } else {
    const auto iv1 = xa_be_leaf_ut_iv_op(al_head(p0), rx, xlo, xhi, ivm, fdef, p_al);
    const auto iv2 = xa_be_leaf_ut_iv_op(al_tail(p0), rx, xlo, xhi, ivm, fdef, p_al);
    if (al_is_null(iv1) || al_is_null(iv2)) {
      return nullptr;
    } else {
      const auto a = al_head(iv1);
      const auto b = al_tail(iv1);
      const auto c = al_head(iv2);
      const auto d = al_tail(iv2);
      const auto m1 = [&]() -> AlVal {
        const auto aa = xa_be_leaf_ut_abs(a);
        const auto ab = xa_be_leaf_ut_abs(b);
        if (aa > ab) {
          return aa;
        } else {
          return ab;
        }
      }();
      const auto m2 = [&]() -> AlVal {
        const auto ac = xa_be_leaf_ut_abs(c);
        const auto ad = xa_be_leaf_ut_abs(d);
        if (ac > ad) {
          return ac;
        } else {
          return ad;
        }
      }();
      if (!((m1 <= int64_t{1000000000}) &&
        (m2 <= int64_t{1000000000}) &&
        ((m1 == int64_t{0}) || (m2 <= al_div(int64_t{1000000000000000LL}, m1))))) {
        return nullptr;
      } else {
        const auto p1 = (a * c);
        const auto p2 = (a * d);
        const auto p3 = (b * c);
        const auto p4 = (b * d);
        const auto mn1 = al_if((p1 < p2), [&]() { return p1; }, [&]() { return p2; });
        const auto mn2 = al_if((p3 < p4), [&]() { return p3; }, [&]() { return p4; });
        const auto mx1 = al_if((p1 > p2), [&]() { return p1; }, [&]() { return p2; });
        const auto mx2 = al_if((p3 > p4), [&]() { return p3; }, [&]() { return p4; });
        return al_cons(al_if((mn1 < mn2), [&]() { return mn1; }, [&]() { return mn2; }), al_if((mx1 > mx2), [&]() { return mx1; }, [&]() { return mx2; }));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_iv_ok(auto lo, auto hi) {
  return ((lo >= int64_t{-1000000000000000LL}) && (hi <= int64_t{1000000000000000LL}));
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_dag_eval(auto insts, auto i, auto n, auto seen, auto rx, auto xlo, auto xhi, auto fdef, auto p_al, auto ivm) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_is_null(dn) || (!(al_has(seen, dn)))) {
      return xa_be_leaf_ut_dag_eval(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        seen,
        rx,
        xlo,
        xhi,
        fdef,
        p_al,
        ivm
      );
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto iv = [&]() -> AlVal {
        if (al_equal(op, "l.val.bits") ||
          al_equal(op, "l.fix.word") ||
          al_equal(op, "h.refine") ||
          al_equal(op, "l.copy")) {
          return xa_be_leaf_ut_iv_op(al_nth(int64_t{0}, as), rx, xlo, xhi, ivm, fdef, p_al);
        } else if (al_equal(op, "l.add")) {
          const auto a = xa_be_leaf_ut_iv_op(al_nth(int64_t{0}, as), rx, xlo, xhi, ivm, fdef, p_al);
          const auto b = xa_be_leaf_ut_iv_op(al_nth(int64_t{1}, as), rx, xlo, xhi, ivm, fdef, p_al);
          if (al_is_null(a) || al_is_null(b)) {
            return nullptr;
          } else {
            return al_cons((al_head(a) + al_head(b)), (al_tail(a) + al_tail(b)));
          }
        } else if (al_equal(op, "l.sub")) {
          const auto a = xa_be_leaf_ut_iv_op(al_nth(int64_t{0}, as), rx, xlo, xhi, ivm, fdef, p_al);
          const auto b = xa_be_leaf_ut_iv_op(al_nth(int64_t{1}, as), rx, xlo, xhi, ivm, fdef, p_al);
          if (al_is_null(a) || al_is_null(b)) {
            return nullptr;
          } else {
            return al_cons((al_head(a) - al_tail(b)), (al_tail(a) - al_head(b)));
          }
        } else if (al_equal(op, "l.mul")) {
          return xa_be_leaf_ut_mul_iv(
            al_nth(int64_t{0}, as),
            al_nth(int64_t{1}, as),
            rx,
            xlo,
            xhi,
            ivm,
            fdef,
            p_al
          );
        } else if (al_equal(op, "l.shl")) {
          const auto a = xa_be_leaf_ut_iv_op(al_nth(int64_t{0}, as), rx, xlo, xhi, ivm, fdef, p_al);
          const auto sh = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          if (al_is_null(a) || (sh < int64_t{1}) || (sh > int64_t{16})) {
            return nullptr;
          } else {
            const auto lim = al_shr(int64_t{1000000000000000LL}, sh);
            if ((al_head(a) >= (int64_t{0} - lim)) && (al_tail(a) <= lim)) {
              return al_cons(al_shl(al_head(a), sh), al_shl(al_tail(a), sh));
            } else {
              return nullptr;
            }
          }
        } else if (al_equal(op, "l.sar")) {
          const auto a = xa_be_leaf_ut_iv_op(al_nth(int64_t{0}, as), rx, xlo, xhi, ivm, fdef, p_al);
          const auto sh = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          if (al_is_null(a) || (sh < int64_t{1}) || (sh > int64_t{16})) {
            return nullptr;
          } else {
            const auto d = al_shl(int64_t{1}, sh);
            return al_cons((al_div(al_head(a), d) - int64_t{1}), (al_div(al_tail(a), d) + int64_t{1}));
          }
        } else if (al_equal(op, "l.and") &&
          al_equal(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), int64_t{-8}))) {
          const auto sv = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
          const auto si = al_get(fdef, sv);
          if ((!al_is_null(si)) && al_equal(al_str(xa_air_inst_op(si)), "l.sar")) {
            return al_get(ivm, sv);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(iv)) && al_truthy(xa_be_leaf_ut_iv_ok(al_head(iv), al_tail(iv)))) {
        return xa_be_leaf_ut_dag_eval(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          seen,
          rx,
          xlo,
          xhi,
          fdef,
          p_al,
          al_put(ivm, dn, iv)
        );
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_mark_set(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_leaf_ut_mark_set(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_try_clamp_arm(auto c2, auto wt2, auto s1_var, auto insts, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok) {
  const auto s1 = al_get(bdef, s1_var);
  const auto s1_op = al_if(al_is_null(s1), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(s1)); });
  const auto s1_as = al_if(al_is_null(s1), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(s1); });
  if (!(al_equal(s1_op, "l.select") &&
    (xa_list_len(s1_as) == int64_t{3}) &&
    al_equal(al_get(uc, s1_var), int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, s1_as)), al_sym("var")))) {
    return aok;
  } else {
    const auto b2 = xa_be_leaf_ut_cmp_bound(c2, wt2, fdef, p_al);
    if (al_is_null(b2)) {
      return aok;
    } else {
      const auto c1 = xa_air_v_op_arg1(al_nth(int64_t{0}, s1_as));
      const auto aok1 = xa_be_leaf_ut_try_clamp_ev(
        b2,
        c1,
        nullptr,
        al_nth(int64_t{2}, s1_as),
        insts,
        n,
        bdef,
        fdef,
        p_al,
        uc,
        aok
      );
      return xa_be_leaf_ut_try_clamp_ev(
        b2,
        c1,
        true,
        al_nth(int64_t{1}, s1_as),
        insts,
        n,
        bdef,
        fdef,
        p_al,
        uc,
        aok1
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_try_clamp_ev(auto b2, auto c1, auto wt1, auto ev_op, auto insts, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok) {
  if (!(al_eq(xa_air_v_op_tag(ev_op), al_sym("var")))) {
    return aok;
  } else {
    const auto b1 = xa_be_leaf_ut_cmp_bound(c1, wt1, fdef, p_al);
    if (al_is_null(b1) ||
      (!(al_equal(al_nth(int64_t{0}, b1), al_nth(int64_t{0}, b2)))) ||
      al_eq(al_nth(int64_t{1}, b1), al_nth(int64_t{1}, b2))) {
      return aok;
    } else {
      const auto rx = al_nth(int64_t{0}, b1);
      const auto lo = al_if(al_eq(al_nth(int64_t{1}, b1), al_sym("lo")), [&]() { return al_nth(int64_t{2}, b1); }, [&]() { return al_nth(int64_t{2}, b2); });
      const auto hi = al_if(al_eq(al_nth(int64_t{1}, b1), al_sym("hi")), [&]() { return al_nth(int64_t{2}, b1); }, [&]() { return al_nth(int64_t{2}, b2); });
      const auto ev = xa_air_v_op_arg1(ev_op);
      if (lo > hi) {
        return aok;
      } else {
        const auto dc = xa_be_leaf_ut_dag_collect(al_list(ev), rx, bdef, fdef, p_al, AlMap{}, nullptr);
        if (al_is_null(dc) || (al_len(al_head(dc)) == int64_t{0})) {
          return aok;
        } else {
          const auto seen = al_head(dc);
          const auto ord = al_tail(dc);
          const auto iuc = xa_be_leaf_ut_dag_iuc(ord, bdef, seen, al_put(AlMap{}, ev, int64_t{1}));
          if (al_truthy(xa_be_leaf_ut_dag_closed_p(ord, uc, iuc)) &&
            al_truthy(xa_be_leaf_ut_dag_eval(insts, int64_t{0}, n, seen, rx, lo, hi, fdef, p_al, AlMap{}))) {
            return xa_be_leaf_ut_mark_set(ord, aok);
          } else {
            return aok;
          }
        }
      }
    }
  }
}

/// Try pairing a single `l.select` arm (`c1`, `wt1`, `ev-op`) with every dominating `br` bound in `dbs`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_try_dom_clamps(auto dbs, auto c1, auto wt1, auto ev_op, auto insts, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok) {
  if (al_is_null(dbs)) {
    return aok;
  } else {
    return xa_be_leaf_ut_try_dom_clamps(
      al_tail(dbs),
      c1,
      wt1,
      ev_op,
      insts,
      n,
      bdef,
      fdef,
      p_al,
      uc,
      xa_be_leaf_ut_try_clamp_ev(
        al_head(dbs),
        c1,
        wt1,
        ev_op,
        insts,
        n,
        bdef,
        fdef,
        p_al,
        uc,
        aok
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_scan_clamps(auto insts, auto i, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto dbs, auto aok) {
  if (i >= n) {
    return aok;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
      const auto c2 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto a1 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var"))) {
          return xa_be_leaf_ut_try_clamp_arm(
            c2,
            nullptr,
            xa_air_v_op_arg1(al_nth(int64_t{2}, as)),
            insts,
            n,
            bdef,
            fdef,
            p_al,
            uc,
            aok
          );
        } else {
          return aok;
        }
      }();
      const auto a2 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
          return xa_be_leaf_ut_try_clamp_arm(
            c2,
            true,
            xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
            insts,
            n,
            bdef,
            fdef,
            p_al,
            uc,
            a1
          );
        } else {
          return a1;
        }
      }();
      const auto a3 = [&]() -> AlVal {
        if (al_is_null(dbs)) {
          return a2;
        } else {
          return xa_be_leaf_ut_try_dom_clamps(
            dbs,
            c2,
            nullptr,
            al_nth(int64_t{2}, as),
            insts,
            n,
            bdef,
            fdef,
            p_al,
            uc,
            a2
          );
        }
      }();
      const auto a4 = [&]() -> AlVal {
        if (al_is_null(dbs)) {
          return a3;
        } else {
          return xa_be_leaf_ut_try_dom_clamps(
            dbs,
            c2,
            true,
            al_nth(int64_t{1}, as),
            insts,
            n,
            bdef,
            fdef,
            p_al,
            uc,
            a3
          );
        }
      }();
      return xa_be_leaf_ut_scan_clamps(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        p_al,
        uc,
        dbs,
        a4
      );
    } else {
      return xa_be_leaf_ut_scan_clamps(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        p_al,
        uc,
        dbs,
        aok
      );
    }
  }
}

/// Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
/// interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
// local
[[nodiscard]] AlVal xa_be_leaf_ut_and_cs(auto wl, auto root_v, auto bdef, auto uc, auto cs) {
  if (al_is_null(wl)) {
    return cs;
  } else {
    const auto v = al_head(wl);
    const auto rest = al_tail(wl);
    const auto di = al_get(bdef, v);
    const auto ok_u = (al_equal(v, root_v) || al_equal(al_get(uc, v), int64_t{1}));
    if (al_is_null(di) || (!al_truthy(ok_u))) {
      return xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs);
    } else {
      const auto op = al_str(xa_air_inst_op(di));
      const auto as = xa_air_inst_args(di);
      if (al_equal(op, "l.and") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        return xa_be_leaf_ut_and_cs(
          al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), rest)),
          root_v,
          bdef,
          uc,
          cs
        );
      } else if (al_equal(op, "l.zext") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        const auto cn = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        return xa_be_leaf_ut_and_cs(
          rest,
          root_v,
          bdef,
          uc,
          al_if(al_equal(al_get(uc, cn), int64_t{1}), [&]() { return al_put(cs, cn, true); }, [&]() { return cs; })
        );
      } else {
        return xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs);
      }
    }
  }
}

/// Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds).
// local
[[nodiscard]] AlVal xa_be_leaf_ut_or_roots(auto wl, auto bdef, auto fdef, auto p_al, auto acc) {
  if (al_is_null(wl)) {
    return acc;
  } else {
    const auto v = al_head(wl);
    const auto rest = al_tail(wl);
    const auto di = al_get(bdef, v);
    if ((!al_is_null(di)) &&
      al_equal(al_str(xa_air_inst_op(di)), "l.or") &&
      (xa_list_len(xa_air_inst_args(di)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(di))), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(di))), al_sym("var"))) {
      return xa_be_leaf_ut_or_roots(
        al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(di))), al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(di))), rest)),
        bdef,
        fdef,
        p_al,
        acc
      );
    } else {
      return xa_be_leaf_ut_or_roots(
        rest,
        bdef,
        fdef,
        p_al,
        al_put(acc, xa_be_leaf_ut_root(v, fdef, p_al, int64_t{12}), true)
      );
    }
  }
}

/// Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_cs_facts(auto ks, auto bdef, auto fdef, auto p_al, auto nn, auto le_m) {
  if (al_is_null(ks)) {
    return al_cons(nn, le_m);
  } else {
    const auto ci = al_get(bdef, al_head(ks));
    if (al_is_null(ci)) {
      return xa_be_leaf_ut_cs_facts(al_tail(ks), bdef, fdef, p_al, nn, le_m);
    } else {
      const auto op = al_str(xa_air_inst_op(ci));
      const auto as = xa_air_inst_args(ci);
      if (al_equal(op, "l.ge") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), int64_t{0}))) {
        return xa_be_leaf_ut_cs_facts(
          al_tail(ks),
          bdef,
          fdef,
          p_al,
          xa_be_leaf_ut_or_roots(
            al_list(xa_air_v_op_arg1(al_nth(int64_t{0}, as))),
            bdef,
            fdef,
            p_al,
            nn
          ),
          le_m
        );
      } else if (al_equal(op, "l.le") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        const auto rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, p_al, int64_t{12});
        const auto ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, p_al, int64_t{12});
        return xa_be_leaf_ut_cs_facts(
          al_tail(ks),
          bdef,
          fdef,
          p_al,
          nn,
          al_put(le_m, al_cat(rb, al_cat("|", ra)), true)
        );
      } else if (al_equal(op, "l.ge") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        const auto ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, p_al, int64_t{12});
        const auto rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, p_al, int64_t{12});
        return xa_be_leaf_ut_cs_facts(
          al_tail(ks),
          bdef,
          fdef,
          p_al,
          nn,
          al_put(le_m, al_cat(rb, al_cat("|", ra)), true)
        );
      } else {
        return xa_be_leaf_ut_cs_facts(al_tail(ks), bdef, fdef, p_al, nn, le_m);
      }
    }
  }
}

/// Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_sub_only_in_cs_p(auto sub_v, auto insts, auto i, auto n, auto uc, auto cs) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) &&
      al_equal(al_get(uc, sub_v), int64_t{1}) &&
      (al_equal(op, "l.fix.word") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "l.copy")) &&
      al_is_pair(as) &&
      al_equal(al_head(as), al_list(al_sym("var"), sub_v))) {
      return xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_fx_add(i, int64_t{1}), n, uc, cs);
    } else if ((!al_is_null(dn)) &&
      al_equal(al_get(uc, sub_v), int64_t{1}) &&
      al_has(cs, dn) &&
      (al_equal(op, "l.le") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      (al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), sub_v)) ||
        al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), sub_v)))) {
      return true;
    } else {
      return xa_be_leaf_ut_sub_only_in_cs_p(sub_v, insts, al_fx_add(i, int64_t{1}), n, uc, cs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_scan_conj_subs(auto insts, auto i, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto cs, auto nn, auto le_m, auto aok) {
  if (i >= n) {
    return aok;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) &&
      al_equal(op, "l.sub") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, p_al, int64_t{12});
      const auto rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, p_al, int64_t{12});
      if (al_has(nn, ra) &&
        al_has(nn, rb) &&
        al_has(le_m, al_cat(rb, al_cat("|", ra))) &&
        al_truthy(xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_fx_add(i, int64_t{1}), n, uc, cs))) {
        return xa_be_leaf_ut_scan_conj_subs(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bdef,
          fdef,
          p_al,
          uc,
          cs,
          nn,
          le_m,
          al_put(aok, dn, true)
        );
      } else {
        return xa_be_leaf_ut_scan_conj_subs(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bdef,
          fdef,
          p_al,
          uc,
          cs,
          nn,
          le_m,
          aok
        );
      }
    } else {
      return xa_be_leaf_ut_scan_conj_subs(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        p_al,
        uc,
        cs,
        nn,
        le_m,
        aok
      );
    }
  }
}

/// Propagate dominating single-pred `br` comparison bounds along `ord` into `db` (`bid -> list of (rx kind bound)`).
// local
[[nodiscard]] AlVal xa_be_leaf_ut_prop_edge(auto tid, auto bnd, auto cur, auto ic, auto db) {
  if (al_is_null(tid) || (!(al_get(ic, tid) == int64_t{1})) || al_has(db, tid)) {
    return db;
  } else {
    return al_put(db, tid, al_if(al_is_null(bnd), [&]() { return cur; }, [&]() { return al_cons(bnd, cur); }));
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_dom_bnds(auto ord, auto blks, auto bi, auto ic, auto fdef, auto p_al, auto db) {
  if (al_is_null(ord)) {
    return db;
  } else {
    const auto b = al_head(ord);
    const auto blk = al_vec_ref(blks, b);
    const auto cur = al_get(db, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (al_equal(top, "br") &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref"))) {
      const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
      const auto bt = xa_be_leaf_ut_cmp_bound(cn, true, fdef, p_al);
      const auto bf = xa_be_leaf_ut_cmp_bound(cn, nullptr, fdef, p_al);
      [[maybe_unused]] const auto _x_th_1 = db;
      [[maybe_unused]] const auto _x_th_2 = xa_be_leaf_ut_prop_edge(
        al_get(bi, al_nth(int64_t{1}, al_nth(int64_t{1}, ta))),
        bt,
        cur,
        ic,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_leaf_ut_prop_edge(
        al_get(bi, al_nth(int64_t{1}, al_nth(int64_t{2}, ta))),
        bf,
        cur,
        ic,
        _x_th_2
      );
      return xa_be_leaf_ut_dom_bnds(al_tail(ord), blks, bi, ic, fdef, p_al, _x_th_3);
    } else if (al_equal(top, "jump") &&
      (xa_list_len(ta) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("blk-ref"))) {
      return xa_be_leaf_ut_dom_bnds(
        al_tail(ord),
        blks,
        bi,
        ic,
        fdef,
        p_al,
        xa_be_leaf_ut_prop_edge(
          al_get(bi, al_nth(int64_t{1}, al_nth(int64_t{0}, ta))),
          nullptr,
          cur,
          ic,
          db
        )
      );
    } else {
      return xa_be_leaf_ut_dom_bnds(al_tail(ord), blks, bi, ic, fdef, p_al, db);
    }
  }
}

/// Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_blk_aok(auto insts, auto n, auto fdef, auto p_al, auto uc, auto dbs, auto aok) {
  const auto bdef = al_head(xa_be_leaf_ut_scan_insts(insts, int64_t{0}, n, AlMap{}, AlMap{}));
  const auto aok1 = xa_be_leaf_ut_scan_clamps(insts, int64_t{0}, n, bdef, fdef, p_al, uc, dbs, aok);
  return xa_be_leaf_ut_scan_conj_roots(insts, int64_t{0}, n, bdef, fdef, p_al, uc, aok1);
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_scan_conj_roots(auto insts, auto i, auto n, auto bdef, auto fdef, auto p_al, auto uc, auto aok) {
  if (i >= n) {
    return aok;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) && al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
      const auto cs = xa_be_leaf_ut_and_cs(al_list(dn), dn, bdef, uc, AlMap{});
      const auto facts = al_if((al_len(cs) >= int64_t{3}), [&]() { return xa_be_leaf_ut_cs_facts(al_map_keys(cs), bdef, fdef, p_al, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
      const auto aok1 = [&]() -> AlVal {
        if (al_is_null(facts)) {
          return aok;
        } else {
          return xa_be_leaf_ut_scan_conj_subs(
            insts,
            int64_t{0},
            n,
            bdef,
            fdef,
            p_al,
            uc,
            cs,
            al_head(facts),
            al_tail(facts),
            aok
          );
        }
      }();
      return xa_be_leaf_ut_scan_conj_roots(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        p_al,
        uc,
        aok1
      );
    } else {
      return xa_be_leaf_ut_scan_conj_roots(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        p_al,
        uc,
        aok
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_ord_aok(auto ord, auto blks, auto fdef, auto p_al, auto uc, auto db, auto aok) {
  if (al_is_null(ord)) {
    return aok;
  } else {
    const auto b = al_head(ord);
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_be_leaf_ut_ord_aok(
      al_tail(ord),
      blks,
      fdef,
      p_al,
      uc,
      db,
      xa_be_leaf_ut_blk_aok(insts, al_len(insts), fdef, p_al, uc, al_get(db, b), aok)
    );
  }
}

/// Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_sc_op(auto o, auto sc_m) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var")) && al_eq(al_get(sc_m, xa_air_v_op_arg1(o)), al_sym("scaled"))) {
    return o;
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
    if (al_is_null(q)) {
      return nullptr;
    } else {
      return al_list(al_sym("imm-i"), q);
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_raw_op_p(auto o, auto sc_m) {
  const auto tg = xa_air_v_op_tag(o);
  return (al_eq(tg, al_sym("imm-i")) ||
    (al_eq(tg, al_sym("var")) && al_eq(al_get(sc_m, xa_air_v_op_arg1(o)), al_sym("raw"))));
}

/// Safe non-negative upper bound of a scaled operand from `ub-m`, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_op_ub(auto o, auto ub_m) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
    if ((!al_is_null(q)) && (q >= int64_t{0}) && (q <= int64_t{1000000000000000LL})) {
      return q;
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    return al_get(ub_m, xa_air_v_op_arg1(o));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_ub_cap(auto v) {
  if ((!al_is_null(v)) && (v >= int64_t{0}) && (v <= int64_t{1000000000000000LL})) {
    return v;
  } else {
    return nullptr;
  }
}

/// Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_rw_inst(auto ins, auto sc_m, auto b01_m, auto sar_m, auto ub_m, auto aok) {
  const auto ds = xa_air_inst_dsts(ins);
  if (!(al_is_pair(ds) && al_is_null(al_tail(ds)))) {
    return nullptr;
  } else {
    const auto d0 = al_head(ds);
    const auto dn = xa_air_v_dst_name(d0);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto src = xa_air_inst_src(ins);
    const auto d_i64 = al_list(al_list(dn, "i64"));
    if (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.copy")) {
      if (al_is_pair(as) && al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        const auto sv = xa_air_v_op_arg1(al_head(as));
        const auto sk = al_get(sc_m, sv);
        const auto su = al_get(ub_m, sv);
        if (al_eq(sk, al_sym("scaled")) || al_eq(sk, al_sym("raw"))) {
          return al_list(
            xa_air_mk_inst(
              d_i64,
              "l.or",
              al_list(al_head(as), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              src,
              nullptr
            ),
            al_put(sc_m, dn, sk),
            b01_m,
            sar_m,
            al_if(al_is_null(su), [&]() { return ub_m; }, [&]() { return al_put(ub_m, dn, su); })
          );
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "h.const")) {
      if (al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_head(as))))) {
        const auto cv = xa_air_v_op_arg1(al_head(as));
        const auto ub1 = al_if(((cv >= int64_t{0}) && (cv <= int64_t{1000000000000000LL})), [&]() { return al_put(ub_m, dn, cv); }, [&]() { return ub_m; });
        return al_list(
          xa_air_mk_inst(
            d_i64,
            "l.or",
            al_list(al_head(as), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          ),
          al_put(sc_m, dn, al_sym("scaled")),
          b01_m,
          sar_m,
          ub1
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.zext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(al_get(sc_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))), al_sym("b1"))) {
      return al_list(ins, al_put(sc_m, dn, al_sym("raw")), al_put(b01_m, dn, true), sar_m, ub_m);
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), int64_t{3})) &&
      al_has(b01_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
      return al_list(
        xa_air_mk_inst(
          d_i64,
          "l.or",
          al_list(al_nth(int64_t{0}, as), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          src,
          nullptr
        ),
        al_put(sc_m, dn, al_sym("scaled")),
        b01_m,
        sar_m,
        al_put(ub_m, dn, int64_t{1})
      );
    } else if (al_equal(op, "l.and") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      (!(al_is_null(al_get(sar_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))))) &&
      (!(al_is_null(xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))))) {
      const auto sv = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto sr = al_get(sar_m, sv);
      const auto q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      const auto u0 = xa_be_leaf_ut_op_ub(al_head(sr), ub_m);
      const auto nu = [&]() -> AlVal {
        if ((q >= int64_t{0}) && (q <= int64_t{1000000000000000LL})) {
          if ((!al_is_null(u0)) && (u0 < q)) {
            return u0;
          } else {
            return q;
          }
        } else {
          return u0;
        }
      }();
      const auto ub1 = al_if(al_is_null(nu), [&]() { return ub_m; }, [&]() { return al_put(ub_m, dn, nu); });
      const auto ni = [&]() -> AlVal {
        if (q == int64_t{-1}) {
          return xa_air_mk_inst(
            d_i64,
            "l.or",
            al_list(al_list(al_sym("var"), sv), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          );
        } else {
          return xa_air_mk_inst(
            d_i64,
            "l.and",
            al_list(al_list(al_sym("var"), sv), al_list(al_sym("imm-i"), q)),
            nullptr,
            src,
            nullptr
          );
        }
      }();
      return al_list(ni, al_put(sc_m, dn, al_sym("scaled")), b01_m, sar_m, ub1);
    } else if ((al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto s0 = xa_be_leaf_ut_sc_op(al_nth(int64_t{0}, as), sc_m);
      const auto s1 = xa_be_leaf_ut_sc_op(al_nth(int64_t{1}, as), sc_m);
      if ((!al_is_null(s0)) && (!al_is_null(s1))) {
        const auto u0 = xa_be_leaf_ut_op_ub(al_nth(int64_t{0}, as), ub_m);
        const auto u1 = xa_be_leaf_ut_op_ub(al_nth(int64_t{1}, as), ub_m);
        const auto nu = [&]() -> AlVal {
          if (al_equal(op, "l.and")) {
            if ((!al_is_null(u0)) && (!al_is_null(u1))) {
              if (u0 < u1) {
                return u0;
              } else {
                return u1;
              }
            } else if (!al_is_null(u0)) {
              return u0;
            } else if (!al_is_null(u1)) {
              return u1;
            } else {
              return nullptr;
            }
          } else if ((!al_is_null(u0)) && (!al_is_null(u1))) {
            return xa_be_leaf_ut_ub_cap((u0 + u1));
          } else {
            return nullptr;
          }
        }();
        const auto ub1 = al_if(al_is_null(nu), [&]() { return ub_m; }, [&]() { return al_put(ub_m, dn, nu); });
        return al_list(
          xa_air_mk_inst(d_i64, op, al_list(s0, s1), nullptr, src, nullptr),
          al_put(sc_m, dn, al_sym("scaled")),
          b01_m,
          sar_m,
          ub1
        );
      } else if (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{0}, as), sc_m)) &&
        al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{1}, as), sc_m))) {
        const auto b01 = (al_equal(op, "l.and") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(b01_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_has(b01_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))));
        return al_list(
          ins,
          al_put(sc_m, dn, al_sym("raw")),
          al_if(al_truthy(b01), [&]() { return al_put(b01_m, dn, true); }, [&]() { return b01_m; }),
          sar_m,
          ub_m
        );
      } else {
        return nullptr;
      }
    } else if ((al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge")) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto s0 = xa_be_leaf_ut_sc_op(al_nth(int64_t{0}, as), sc_m);
      const auto s1 = xa_be_leaf_ut_sc_op(al_nth(int64_t{1}, as), sc_m);
      if ((!al_is_null(s0)) && (!al_is_null(s1))) {
        return al_list(
          xa_air_mk_inst(ds, op, al_list(s0, s1), nullptr, src, nullptr),
          al_put(sc_m, dn, al_sym("b1")),
          b01_m,
          sar_m,
          ub_m
        );
      } else if (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{0}, as), sc_m)) &&
        al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{1}, as), sc_m))) {
        return al_list(ins, al_put(sc_m, dn, al_sym("b1")), b01_m, sar_m, ub_m);
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(al_get(sc_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), al_sym("b1"))) {
      const auto s1 = xa_be_leaf_ut_sc_op(al_nth(int64_t{1}, as), sc_m);
      const auto s2 = xa_be_leaf_ut_sc_op(al_nth(int64_t{2}, as), sc_m);
      if ((!al_is_null(s1)) && (!al_is_null(s2))) {
        const auto u1 = xa_be_leaf_ut_op_ub(al_nth(int64_t{1}, as), ub_m);
        const auto u2 = xa_be_leaf_ut_op_ub(al_nth(int64_t{2}, as), ub_m);
        const auto ub1 = al_if(((!al_is_null(u1)) && (!al_is_null(u2))), [&]() { return al_put(ub_m, dn, al_if((u1 > u2), [&]() { return u1; }, [&]() { return u2; })); }, [&]() { return ub_m; });
        return al_list(
          xa_air_mk_inst(
            d_i64,
            "l.select",
            al_list(al_nth(int64_t{0}, as), s1, s2),
            nullptr,
            src,
            nullptr
          ),
          al_put(sc_m, dn, al_sym("scaled")),
          b01_m,
          sar_m,
          ub1
        );
      } else if (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{1}, as), sc_m)) &&
        al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(int64_t{2}, as), sc_m))) {
        return al_list(ins, al_put(sc_m, dn, al_sym("raw")), b01_m, sar_m, ub_m);
      } else {
        return nullptr;
      }
    } else if (al_has(aok, dn) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto s0 = xa_be_leaf_ut_sc_op(al_nth(int64_t{0}, as), sc_m);
      const auto s1 = xa_be_leaf_ut_sc_op(al_nth(int64_t{1}, as), sc_m);
      if ((!al_is_null(s0)) && (!al_is_null(s1))) {
        return al_list(
          xa_air_mk_inst(d_i64, op, al_list(s0, s1), nullptr, src, nullptr),
          al_put(sc_m, dn, al_sym("scaled")),
          b01_m,
          sar_m,
          ub_m
        );
      } else {
        return nullptr;
      }
    } else if (al_has(aok, dn) && al_equal(op, "l.mul") && (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto sr0 = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return al_get(sar_m, xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
      const auto sr1 = al_if(al_eq(xa_air_v_op_tag(a1), al_sym("var")), [&]() { return al_get(sar_m, xa_air_v_op_arg1(a1)); }, [&]() { return nullptr; });
      if ((!al_is_null(sr0)) && (al_tail(sr0) == int64_t{3})) {
        const auto s1 = xa_be_leaf_ut_sc_op(a1, sc_m);
        if (al_is_null(s1)) {
          return nullptr;
        } else {
          return al_list(
            xa_air_mk_inst(d_i64, "l.mul", al_list(al_head(sr0), s1), nullptr, src, nullptr),
            al_put(sc_m, dn, al_sym("scaled")),
            b01_m,
            sar_m,
            ub_m
          );
        }
      } else if ((!al_is_null(sr1)) && (al_tail(sr1) == int64_t{3})) {
        const auto s0 = xa_be_leaf_ut_sc_op(a0, sc_m);
        if (al_is_null(s0)) {
          return nullptr;
        } else {
          return al_list(
            xa_air_mk_inst(d_i64, "l.mul", al_list(s0, al_head(sr1)), nullptr, src, nullptr),
            al_put(sc_m, dn, al_sym("scaled")),
            b01_m,
            sar_m,
            ub_m
          );
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto s0 = xa_be_leaf_ut_sc_op(al_nth(int64_t{0}, as), sc_m);
      const auto sh = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto u0 = xa_be_leaf_ut_op_ub(al_nth(int64_t{0}, as), ub_m);
      const auto ub_ok = ((!al_is_null(u0)) &&
        (sh >= int64_t{1}) &&
        (sh <= int64_t{30}) &&
        (u0 <= al_shr(int64_t{1000000000000000LL}, sh)));
      if ((!al_is_null(s0)) && (al_has(aok, dn) || al_truthy(ub_ok))) {
        return al_list(
          xa_air_mk_inst(
            d_i64,
            "l.shl",
            al_list(s0, al_nth(int64_t{1}, as)),
            nullptr,
            src,
            nullptr
          ),
          al_put(sc_m, dn, al_sym("scaled")),
          b01_m,
          sar_m,
          al_if(al_truthy(ub_ok), [&]() { return al_put(ub_m, dn, al_shl(u0, sh)); }, [&]() { return ub_m; })
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto s0 = xa_be_leaf_ut_sc_op(al_nth(int64_t{0}, as), sc_m);
      const auto sh = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if ((!al_is_null(s0)) && (sh >= int64_t{1}) && (sh <= int64_t{60})) {
        return al_list(
          xa_air_mk_inst(
            d_i64,
            "l.sar",
            al_list(s0, al_nth(int64_t{1}, as)),
            nullptr,
            src,
            nullptr
          ),
          al_put(sc_m, dn, al_sym("sar-tmp")),
          b01_m,
          al_put(sar_m, dn, al_cons(s0, sh)),
          ub_m
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_rw_insts(auto insts, auto i, auto n, auto sc_m, auto b01_m, auto sar_m, auto ub_m, auto aok, auto acc) {
  if (i >= n) {
    return al_list(al_reverse(acc), sc_m, b01_m, sar_m, ub_m);
  } else {
    const auto r = xa_be_leaf_ut_rw_inst(al_vec_ref(insts, i), sc_m, b01_m, sar_m, ub_m, aok);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_leaf_ut_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        aok,
        al_cons(al_nth(int64_t{0}, r), acc)
      );
    }
  }
}

/// Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_alias_insts(auto aliases, auto sc_m, auto acc) {
  if (al_is_null(aliases)) {
    return al_cons(al_reverse(acc), sc_m);
  } else {
    const auto a = al_head(aliases);
    const auto dn = al_head(a);
    const auto pn = al_tail(a);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(dn, "i64")),
      "l.or",
      al_list(al_list(al_sym("var"), pn), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_be_leaf_ut_alias_insts(
      al_tail(aliases),
      al_put(sc_m, dn, al_sym("scaled")),
      al_cons(ins, acc)
    );
  }
}

/// Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`.
// local
[[nodiscard]] AlVal xa_be_leaf_ut_retype_params(auto fps, auto sc_m, auto acc) {
  if (al_is_null(fps)) {
    return al_cons(al_reverse(acc), sc_m);
  } else {
    const auto pn = xa_air_v_param_name(al_head(fps));
    return xa_be_leaf_ut_retype_params(
      al_tail(fps),
      al_put(sc_m, pn, al_sym("scaled")),
      al_cons(al_list(pn, "i64", nullptr), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_rw_blks(auto ord, auto idx, auto blks, auto body_bid, auto nfps, auto al_insts, auto sc_m, auto b01_m, auto sar_m, auto ub_m, auto aok, auto acc) {
  if (al_is_null(ord)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = al_head(ord);
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_be_leaf_ut_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      sc_m,
      b01_m,
      sar_m,
      ub_m,
      aok,
      nullptr
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_str(xa_air_term_op(tm));
      const auto ta = xa_air_term_args(tm);
      const auto ret_ok = [&]() -> AlVal {
        if (al_equal(top, "ret")) {
          return ((xa_list_len(ta) == int64_t{1}) &&
            al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")) &&
            al_eq(al_get(al_nth(int64_t{1}, r), xa_air_v_op_arg1(al_head(ta))), al_sym("scaled")));
        } else {
          return true;
        }
      }();
      if (!al_truthy(ret_ok)) {
        return nullptr;
      } else {
        const auto is_e = (b == body_bid);
        const auto ni = al_if(al_truthy(is_e), [&]() { return xa_air_list_to_vec(xa_append_fast(al_insts, al_nth(int64_t{0}, r))); }, [&]() { return xa_air_list_to_vec(al_nth(int64_t{0}, r)); });
        const auto nb = xa_air_mk_blk(
          idx,
          xa_air_blk_name(blk),
          al_if(al_truthy(is_e), [&]() { return nfps; }, [&]() { return nullptr; }),
          ni,
          tm,
          xa_air_blk_attrs(blk)
        );
        return xa_be_leaf_ut_rw_blks(
          al_tail(ord),
          al_fx_add(idx, int64_t{1}),
          blks,
          body_bid,
          nfps,
          nullptr,
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_nth(int64_t{3}, r),
          al_nth(int64_t{4}, r),
          aok,
          al_cons(nb, acc)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_ut_al_map(auto aliases, auto m) {
  if (al_is_null(aliases)) {
    return m;
  } else {
    return xa_be_leaf_ut_al_map(
      al_tail(aliases),
      al_put(m, al_head(al_head(aliases)), al_tail(al_head(aliases)))
    );
  }
}

/// Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
/// Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
[[nodiscard]] AlVal xa_be_leaf_untag_air(auto fn, auto params, auto ret_ty) {
  if (!((al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) &&
    al_truthy(xa_be_leaf_ut_params_i64_p(params)) &&
    al_truthy(xa_be_x64_leaf_air_ok_p(fn, params, ret_ty)))) {
    return nullptr;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto ic = xa_air_opt_l_ic_incnts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto pl = xa_be_leaf_ut_peel(int64_t{0}, blks, bi, ic, AlMap{}, int64_t{8}, nullptr);
    const auto body_bid = al_nth(int64_t{0}, pl);
    const auto aliases = al_reverse(al_nth(int64_t{1}, pl));
    const auto rc = xa_be_leaf_ut_reach(al_list(body_bid), blks, bi, AlMap{}, nullptr);
    const auto ord = al_tail(rc);
    if (!(al_truthy(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks)))) {
      return nullptr;
    } else {
      const auto p_al = xa_be_leaf_ut_al_map(aliases, AlMap{});
      const auto sc = xa_be_leaf_ut_scan_ord(ord, blks, AlMap{}, AlMap{});
      const auto db = xa_be_leaf_ut_dom_bnds(ord, blks, bi, ic, al_head(sc), p_al, AlMap{});
      const auto aok = xa_be_leaf_ut_ord_aok(ord, blks, al_head(sc), p_al, al_tail(sc), db, AlMap{});
      const auto pr = xa_be_leaf_ut_retype_params(xa_air_fn_params(fn), AlMap{}, nullptr);
      const auto ar = xa_be_leaf_ut_alias_insts(aliases, al_tail(pr), nullptr);
      const auto nblks = xa_be_leaf_ut_rw_blks(
        ord,
        int64_t{0},
        blks,
        body_bid,
        al_head(pr),
        al_head(ar),
        al_tail(ar),
        AlMap{},
        AlMap{},
        AlMap{},
        aok,
        nullptr
      );
      if (al_is_null(nblks)) {
        return nullptr;
      } else {
        const auto fn0 = xa_air_mk_fn(
          xa_air_fn_name(fn),
          al_head(pr),
          sexp("i64"),
          int64_t{0},
          int64_t{0},
          nblks,
          nullptr,
          nullptr,
          nullptr,
          al_list("noguard", "loop-opt")
        );
        const auto fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
        const auto fn2 = xa_be_leaf_untag_min_clamp_air(fn1);
        const auto chk = xa_air_verify_mod_opts(
          xa_air_mk_mod("untag_chk", nullptr, al_list(fn2), al_list("privileged")),
          true
        );
        if (al_truthy(al_head(chk))) {
          return fn2;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Build parameter-name set `pm` (`name -> t`) for an untagged `i64` leaf.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_pmap(auto fps, auto m) {
  if (al_is_null(fps)) {
    return m;
  } else {
    return xa_be_leaf_nnz_pmap(al_tail(fps), al_put(m, xa_air_v_param_name(al_head(fps)), true));
  }
}

/// True when every parameter name in `fps` appears in non-negative root set `nn`.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_all_ps_p(auto fps, auto nn) {
  if (al_is_null(fps)) {
    return true;
  } else if (al_has(nn, xa_air_v_param_name(al_head(fps)))) {
    return xa_be_leaf_nnz_all_ps_p(al_tail(fps), nn);
  } else {
    return nullptr;
  }
}

/// True when every root name in `rks` belongs to entry parameter map `pm` (rejects non-param `select`/`fxxor`/imm leaves).
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_roots_in_pm_p(auto rks, auto pm) {
  if (al_is_null(rks)) {
    return true;
  } else if (al_has(pm, al_head(rks))) {
    return xa_be_leaf_nnz_roots_in_pm_p(al_tail(rks), pm);
  } else {
    return nullptr;
  }
}

/// Find a conjunction `b1` var `cn` in `ks` of shape `(l.ge or_tree (i 0))` whose `l.or` leaves are EXACTLY the entry params `fps`.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_find_ge0(auto ks, auto fps, auto pm, auto bdef) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto cn = al_head(ks);
    const auto ci = al_get(bdef, cn);
    if ((!al_is_null(ci)) &&
      al_equal(al_str(xa_air_inst_op(ci)), "l.ge") &&
      (xa_list_len(xa_air_inst_args(ci)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ci))), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(ci)), al_list(al_sym("imm-i"), int64_t{0})) &&
      al_truthy([&]() -> AlVal {
        const auto nn = xa_be_leaf_ut_or_roots(
          al_list(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ci)))),
          bdef,
          bdef,
          AlMap{},
          AlMap{}
        );
        return al_and(
          xa_be_leaf_nnz_all_ps_p(fps, nn),
          [&]() -> AlVal {
            return xa_be_leaf_nnz_roots_in_pm_p(al_map_keys(nn), pm);
          }
        );
      }())) {
      return cn;
    } else {
      return xa_be_leaf_nnz_find_ge0(al_tail(ks), fps, pm, bdef);
    }
  }
}

/// Index param-vs-param `b <= a` comparisons in `ks` as `"b|a" -> cn`.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_le_map(auto ks, auto pm, auto bdef, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto cn = al_head(ks);
    const auto ci = al_get(bdef, cn);
    if (al_is_null(ci)) {
      return xa_be_leaf_nnz_le_map(al_tail(ks), pm, bdef, m);
    } else {
      const auto op = al_str(xa_air_inst_op(ci));
      const auto as = xa_air_inst_args(ci);
      if (al_equal(op, "l.le") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
        al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
        return xa_be_leaf_nnz_le_map(
          al_tail(ks),
          pm,
          bdef,
          al_put(m, al_cat(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_cat("|", xa_air_v_op_arg1(al_nth(int64_t{1}, as)))), cn)
        );
      } else if (al_equal(op, "l.ge") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
        al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
        return xa_be_leaf_nnz_le_map(
          al_tail(ks),
          pm,
          bdef,
          al_put(m, al_cat(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_cat("|", xa_air_v_op_arg1(al_nth(int64_t{0}, as)))), cn)
        );
      } else {
        return xa_be_leaf_nnz_le_map(al_tail(ks), pm, bdef, m);
      }
    }
  }
}

/// Match `(b <= a) && (c <= a - b)` where `a, b, c` are entry params in `[0, 2^60-1]` and `a - b` is single-use.
/// Returns `(list le-cn sub-vn sub-cn a b c)` or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_find_sub_le(auto ks, auto pm, auto lem, auto bdef, auto uc) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto cn = al_head(ks);
    const auto ci = al_get(bdef, cn);
    if (al_is_null(ci)) {
      return xa_be_leaf_nnz_find_sub_le(al_tail(ks), pm, lem, bdef, uc);
    } else {
      const auto op = al_str(xa_air_inst_op(ci));
      const auto as = xa_air_inst_args(ci);
      const auto pr = [&]() -> AlVal {
        if (al_equal(op, "l.le") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
        } else if (al_equal(op, "l.ge") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(pm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        } else {
          return nullptr;
        }
      }();
      const auto si = al_if(((!al_is_null(pr)) && al_equal(al_get(uc, al_tail(pr)), int64_t{1})), [&]() { return al_get(bdef, al_tail(pr)); }, [&]() { return nullptr; });
      if ((!al_is_null(si)) &&
        al_equal(al_str(xa_air_inst_op(si)), "l.sub") &&
        (xa_list_len(xa_air_inst_args(si)) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(si))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(si))), al_sym("var"))) {
        const auto a = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(si)));
        const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si)));
        const auto le_cn = al_if((al_has(pm, a) && al_has(pm, b)), [&]() { return al_get(lem, al_cat(b, al_cat("|", a))); }, [&]() { return nullptr; });
        if (!al_is_null(le_cn)) {
          return al_list(le_cn, al_tail(pr), cn, a, b, al_head(pr));
        } else {
          return xa_be_leaf_nnz_find_sub_le(al_tail(ks), pm, lem, bdef, uc);
        }
      } else {
        return xa_be_leaf_nnz_find_sub_le(al_tail(ks), pm, lem, bdef, uc);
      }
    }
  }
}

/// Rewrite single-block untagged conjunction under proven `0 <= param < 2^60`, dropping constant-true terms.
// local
[[nodiscard]] AlVal xa_be_leaf_nnz_rw_insts(auto insts, auto i, auto n, auto trues, auto sub_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto src = xa_air_inst_src(ins);
    if ((!al_is_null(dn)) && al_has(trues, dn)) {
      return xa_be_leaf_nnz_rw_insts(insts, al_fx_add(i, int64_t{1}), n, trues, sub_m, acc);
    } else if ((!al_is_null(dn)) && (!al_is_null(sub_m)) && al_equal(dn, al_nth(int64_t{1}, sub_m))) {
      return xa_be_leaf_nnz_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        trues,
        sub_m,
        al_cons(xa_air_mk_inst(
          ds,
          "l.add",
          al_list(
            al_list(al_sym("var"), al_nth(int64_t{4}, sub_m)),
            al_list(al_sym("var"), al_nth(int64_t{5}, sub_m))
          ),
          nullptr,
          src,
          nullptr
        ), acc)
      );
    } else if ((!al_is_null(dn)) && (!al_is_null(sub_m)) && al_equal(dn, al_nth(int64_t{2}, sub_m))) {
      return xa_be_leaf_nnz_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        trues,
        sub_m,
        al_cons(xa_air_mk_inst(
          ds,
          "l.le",
          al_list(
            al_list(al_sym("var"), al_nth(int64_t{1}, sub_m)),
            al_list(al_sym("var"), al_nth(int64_t{3}, sub_m))
          ),
          nullptr,
          src,
          nullptr
        ), acc)
      );
    } else if ((!al_is_null(dn)) &&
      al_equal(op, "l.zext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(trues, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
      return xa_be_leaf_nnz_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(trues, dn, true),
        sub_m,
        acc
      );
    } else if ((!al_is_null(dn)) &&
      al_equal(op, "l.and") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto t0 = al_has(trues, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto t1 = al_has(trues, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      if (al_truthy(t0) && al_truthy(t1)) {
        return xa_be_leaf_nnz_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(trues, dn, true),
          sub_m,
          al_cons(xa_air_mk_inst(
            ds,
            "l.or",
            al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          ), acc)
        );
      } else if (al_truthy(t0)) {
        return xa_be_leaf_nnz_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          trues,
          sub_m,
          al_cons(xa_air_mk_inst(
            ds,
            "l.or",
            al_list(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          ), acc)
        );
      } else if (al_truthy(t1)) {
        return xa_be_leaf_nnz_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          trues,
          sub_m,
          al_cons(xa_air_mk_inst(
            ds,
            "l.or",
            al_list(al_nth(int64_t{0}, as), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          ), acc)
        );
      } else {
        return xa_be_leaf_nnz_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          trues,
          sub_m,
          al_cons(ins, acc)
        );
      }
    } else {
      return xa_be_leaf_nnz_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        trues,
        sub_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Match clamp `(l.select c_hi (i 0) (l.select c_lo (i C) expr))` (or 1-sided) and return `(list sel-lo-vn C expr-vn y-vn M)` or nil
/// when `y <= M => expr >= C` holds without 64-bit signed overflow for all 61-bit fixnums `y in [-2^60, 2^60-1]`.
// local
[[nodiscard]] AlVal xa_be_leaf_mc_match_clamp(auto vn, auto bdef) {
  const auto si = al_get(bdef, vn);
  if (!((!al_is_null(si)) &&
    al_equal(al_str(xa_air_inst_op(si)), "l.select") &&
    (xa_list_len(xa_air_inst_args(si)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(si);
    const auto a1 = al_nth(int64_t{1}, as);
    const auto a2 = al_nth(int64_t{2}, as);
    const auto lo_vn = [&]() -> AlVal {
      if (al_equal(a1, sexp(al_sym("imm-i"), int64_t{0})) &&
        al_eq(xa_air_v_op_tag(a2), al_sym("var"))) {
        return xa_air_v_op_arg1(a2);
      } else if (al_equal(a2, sexp(al_sym("imm-i"), int64_t{0})) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
        return xa_air_v_op_arg1(a1);
      } else {
        return nullptr;
      }
    }();
    const auto li = al_if(al_is_null(lo_vn), [&]() { return nullptr; }, [&]() { return al_get(bdef, lo_vn); });
    if (!((!al_is_null(li)) &&
      al_equal(al_str(xa_air_inst_op(li)), "l.select") &&
      (xa_list_len(xa_air_inst_args(li)) == int64_t{3}))) {
      return nullptr;
    } else {
      const auto la = xa_air_inst_args(li);
      const auto cv = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, la)), al_sym("var")), [&]() { return al_get(bdef, xa_air_v_op_arg1(al_nth(int64_t{0}, la))); }, [&]() { return nullptr; });
      const auto cop = al_if(al_is_null(cv), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cv)); });
      const auto cas = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cv); });
      const auto ym = [&]() -> AlVal {
        if (al_equal(cop, "l.le") &&
          (xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), xa_air_v_op_arg1(al_nth(int64_t{1}, cas)));
        } else if (al_equal(cop, "l.lt") &&
          (xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) - int64_t{1}));
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(ym)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, la)), al_sym("var"))) {
        return al_list(
          lo_vn,
          xa_air_v_op_arg1(al_nth(int64_t{1}, la)),
          xa_air_v_op_arg1(al_nth(int64_t{2}, la)),
          al_head(ym),
          al_tail(ym)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `ev` is `(l.sar (l.sub (i K) y) (i S))` with `S in 0..60`, `|K| <= 1e12`, and `(K - M) >> S >= C` (monotone decreasing in `y`).
// local
[[nodiscard]] AlVal xa_be_leaf_mc_sar_ge_p(auto ev, auto y, auto m, auto c, auto bdef) {
  const auto ei = al_get(bdef, ev);
  if (!((!al_is_null(ei)) &&
    al_equal(al_str(xa_air_inst_op(ei)), "l.sar") &&
    (xa_list_len(xa_air_inst_args(ei)) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ei))), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ei))), al_sym("imm-i")))) {
    return nullptr;
  } else {
    const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ei)));
    const auto di = al_get(bdef, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ei))));
    if ((s >= int64_t{0}) &&
      (s <= int64_t{30}) &&
      (!al_is_null(di)) &&
      al_equal(al_str(xa_air_inst_op(di)), "l.sub") &&
      (xa_list_len(xa_air_inst_args(di)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(di))), al_sym("imm-i")) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(di)), al_list(al_sym("var"), y))) {
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(di)));
      return ((k >= int64_t{-1000000000000LL}) &&
        (k <= int64_t{1000000000000LL}) &&
        (m >= int64_t{-1000000000000LL}) &&
        (m <= int64_t{1000000000000LL}) &&
        ((k - m) >= int64_t{0}) &&
        (al_shr((k - m), s) >= c));
    } else {
      return nullptr;
    }
  }
}

/// Proven upper bound `hi` for a clamped variable `vn` of shape `(select (x >= H) 0 (select (x <= L) C expr))`, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_mc_clamp_hi(auto vn, auto bdef) {
  const auto si = al_get(bdef, vn);
  const auto mc = xa_be_leaf_mc_match_clamp(vn, bdef);
  if (al_is_null(si) ||
    al_is_null(mc) ||
    (!(al_equal(al_nth(int64_t{1}, xa_air_inst_args(si)), sexp(al_sym("imm-i"), int64_t{0}))))) {
    return nullptr;
  } else {
    const auto sa = xa_air_inst_args(si);
    const auto cv = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sa)), al_sym("var")), [&]() { return al_get(bdef, xa_air_v_op_arg1(al_nth(int64_t{0}, sa))); }, [&]() { return nullptr; });
    const auto cop = al_if(al_is_null(cv), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cv)); });
    const auto cas = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cv); });
    const auto c = al_nth(int64_t{1}, mc);
    const auto ev = al_nth(int64_t{2}, mc);
    const auto x = al_nth(int64_t{3}, mc);
    const auto l = al_nth(int64_t{4}, mc);
    const auto h = [&]() -> AlVal {
      if (al_equal(cop, "l.ge") &&
        (xa_list_len(cas) == int64_t{2}) &&
        al_equal(al_nth(int64_t{0}, cas), al_list(al_sym("var"), x)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
      } else if (al_equal(cop, "l.gt") &&
        (xa_list_len(cas) == int64_t{2}) &&
        al_equal(al_nth(int64_t{0}, cas), al_list(al_sym("var"), x)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i"))) {
        return (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) + int64_t{1});
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(h) ||
      (c < int64_t{0}) ||
      (l >= h) ||
      ((h - l) < int64_t{1}) ||
      ((h - l) > int64_t{1000000})) {
      return nullptr;
    } else {
      const auto ei = al_get(bdef, ev);
      const auto eop = al_if(al_is_null(ei), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ei)); });
      const auto eas = al_if(al_is_null(ei), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ei); });
      const auto e_hi = [&]() -> AlVal {
        if (al_equal(eop, "l.add") &&
          (xa_list_len(eas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, eas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, eas)), al_sym("var"))) {
          const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, eas));
          const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, eas));
          const auto s0 = al_get(bdef, v0);
          const auto s1 = al_get(bdef, v1);
          const auto pr = [&]() -> AlVal {
            if ((!al_is_null(s0)) &&
              al_equal(al_str(xa_air_inst_op(s0)), "l.shl") &&
              al_equal(al_nth(int64_t{0}, xa_air_inst_args(s0)), al_list(al_sym("var"), v1)) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(s0))), al_sym("imm-i"))) {
              return al_cons(v1, xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(s0))));
            } else if ((!al_is_null(s1)) &&
              al_equal(al_str(xa_air_inst_op(s1)), "l.shl") &&
              al_equal(al_nth(int64_t{0}, xa_air_inst_args(s1)), al_list(al_sym("var"), v0)) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(s1))), al_sym("imm-i"))) {
              return al_cons(v0, xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(s1))));
            } else {
              return nullptr;
            }
          }();
          const auto di = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return al_get(bdef, al_head(pr)); });
          if ((!al_is_null(pr)) &&
            (al_tail(pr) >= int64_t{1}) &&
            (al_tail(pr) <= int64_t{20}) &&
            (!al_is_null(di)) &&
            al_equal(al_str(xa_air_inst_op(di)), "l.sub") &&
            al_equal(al_nth(int64_t{0}, xa_air_inst_args(di)), al_list(al_sym("imm-i"), h)) &&
            al_equal(al_nth(int64_t{1}, xa_air_inst_args(di)), al_list(al_sym("var"), x))) {
            return ((h - (l + int64_t{1})) * (al_shl(int64_t{1}, al_tail(pr)) + int64_t{1}));
          } else {
            return nullptr;
          }
        } else if (al_equal(eop, "l.mul") &&
          (xa_list_len(eas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, eas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, eas)), al_sym("imm-i"))) {
          const auto di = al_get(bdef, xa_air_v_op_arg1(al_nth(int64_t{0}, eas)));
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, eas));
          if ((k >= int64_t{0}) &&
            (k <= int64_t{1000000}) &&
            (!al_is_null(di)) &&
            al_equal(al_str(xa_air_inst_op(di)), "l.sub") &&
            al_equal(al_nth(int64_t{0}, xa_air_inst_args(di)), al_list(al_sym("imm-i"), h)) &&
            al_equal(al_nth(int64_t{1}, xa_air_inst_args(di)), al_list(al_sym("var"), x))) {
            return ((h - (l + int64_t{1})) * k);
          } else {
            return nullptr;
          }
        } else if (al_truthy(xa_be_leaf_mc_sar_ge_p(ev, x, l, int64_t{0}, bdef))) {
          const auto di = al_get(bdef, xa_air_v_op_arg1(al_nth(int64_t{0}, eas)));
          const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, eas));
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(di)));
          if (k == h) {
            return al_shr((h - (l + int64_t{1})), s);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(e_hi)) && (e_hi <= c)) {
        return c;
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite a single-block untagged leaf returning `min(A, B)` to drop a redundant upper clamp `B_lo = (select (y <= M) C expr)`
/// when `A <= C` is proven and `y <= M => expr >= C` without overflow across all 61-bit fixnums.
// local
[[nodiscard]] AlVal xa_be_leaf_mc_rw_insts(auto insts, auto i, auto n, auto drop_vn, auto repl_vn, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_equal(dn, drop_vn)) {
      return xa_be_leaf_mc_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        drop_vn,
        repl_vn,
        al_cons(xa_air_mk_inst(
          ds,
          "l.or",
          al_list(al_list(al_sym("var"), repl_vn), sexp(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), acc)
      );
    } else {
      return xa_be_leaf_mc_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        drop_vn,
        repl_vn,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_leaf_untag_min_clamp_air(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  if (!(al_len(blks) == int64_t{1})) {
    return fn;
  } else {
    const auto blk = al_at_c<0>(blks);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (!(al_equal(top, "ret") &&
      (xa_list_len(ta) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")))) {
      return fn;
    } else {
      const auto rv = xa_air_v_op_arg1(al_head(ta));
      const auto insts = xa_air_blk_insts(blk);
      const auto n = al_len(insts);
      const auto sc = xa_be_leaf_ut_scan_insts(insts, int64_t{0}, n, AlMap{}, AlMap{});
      const auto bdef = al_head(sc);
      const auto uc = xa_be_leaf_ut_add_uc(ta, al_tail(sc));
      const auto ri = al_get(bdef, rv);
      if (!((!al_is_null(ri)) &&
        al_equal(al_str(xa_air_inst_op(ri)), "l.select") &&
        (xa_list_len(xa_air_inst_args(ri)) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ri))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ri))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(ri))), al_sym("var")))) {
        return fn;
      } else {
        const auto ra = xa_air_inst_args(ri);
        const auto cvn = xa_air_v_op_arg1(al_nth(int64_t{0}, ra));
        const auto a = xa_air_v_op_arg1(al_nth(int64_t{1}, ra));
        const auto b = xa_air_v_op_arg1(al_nth(int64_t{2}, ra));
        const auto ci = al_get(bdef, cvn);
        const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
        const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
        const auto min_p = ((!(al_equal(a, b))) &&
          al_equal(al_get(uc, cvn), int64_t{1}) &&
          (((al_equal(cop, "l.lt") || al_equal(cop, "l.le")) &&
              al_equal(al_nth(int64_t{0}, cas), al_list(al_sym("var"), a)) &&
              al_equal(al_nth(int64_t{1}, cas), al_list(al_sym("var"), b))) ||
            ((al_equal(cop, "l.gt") || al_equal(cop, "l.ge")) &&
              al_equal(al_nth(int64_t{0}, cas), al_list(al_sym("var"), b)) &&
              al_equal(al_nth(int64_t{1}, cas), al_list(al_sym("var"), a)))));
        const auto ha = al_if((al_truthy(min_p) && al_equal(al_get(uc, b), int64_t{2})), [&]() { return xa_be_leaf_mc_clamp_hi(a, bdef); }, [&]() { return nullptr; });
        const auto mb = al_if((!al_is_null(ha)), [&]() { return xa_be_leaf_mc_match_clamp(b, bdef); }, [&]() { return nullptr; });
        const auto hit_b = [&]() -> AlVal {
          if ((!al_is_null(mb)) &&
            al_equal(al_get(uc, al_nth(int64_t{0}, mb)), int64_t{1}) &&
            (ha <= al_nth(int64_t{1}, mb)) &&
            al_truthy(xa_be_leaf_mc_sar_ge_p(
              al_nth(int64_t{2}, mb),
              al_nth(int64_t{3}, mb),
              al_nth(int64_t{4}, mb),
              al_nth(int64_t{1}, mb),
              bdef
            ))) {
            return al_cons(al_nth(int64_t{0}, mb), al_nth(int64_t{2}, mb));
          } else {
            return nullptr;
          }
        }();
        const auto hb = al_if((al_truthy(min_p) && al_is_null(hit_b) && al_equal(al_get(uc, a), int64_t{2})), [&]() { return xa_be_leaf_mc_clamp_hi(b, bdef); }, [&]() { return nullptr; });
        const auto ma = al_if((!al_is_null(hb)), [&]() { return xa_be_leaf_mc_match_clamp(a, bdef); }, [&]() { return nullptr; });
        const auto hit = [&]() -> AlVal {
          if (!al_is_null(hit_b)) {
            return hit_b;
          } else if ((!al_is_null(ma)) &&
            al_equal(al_get(uc, al_nth(int64_t{0}, ma)), int64_t{1}) &&
            (hb <= al_nth(int64_t{1}, ma)) &&
            al_truthy(xa_be_leaf_mc_sar_ge_p(
              al_nth(int64_t{2}, ma),
              al_nth(int64_t{3}, ma),
              al_nth(int64_t{4}, ma),
              al_nth(int64_t{1}, ma),
              bdef
            ))) {
            return al_cons(al_nth(int64_t{0}, ma), al_nth(int64_t{2}, ma));
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto ni = xa_air_list_to_vec(xa_be_leaf_mc_rw_insts(insts, int64_t{0}, n, al_head(hit), al_tail(hit), nullptr));
          const auto nblk = xa_air_mk_blk(
            int64_t{0},
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            tm,
            xa_air_blk_attrs(blk)
          );
          const auto nblks = xa_air_list_to_vec(al_list(nblk));
          const auto fn0 = xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            int64_t{0},
            int64_t{0},
            nblks,
            nullptr,
            nullptr,
            nullptr,
            xa_air_fn_attrs(fn)
          );
          const auto fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
          const auto chk = xa_air_verify_mod_opts(
            xa_air_mk_mod("untag_mc_chk", nullptr, al_list(fn1), al_list("privileged")),
            true
          );
          if (al_truthy(al_head(chk))) {
            return fn1;
          } else {
            return fn;
          }
        }
      }
    }
  }
}

/// Specialize a single-block untagged `i64 -> i64` leaf whose return is an AND-conjunction requiring every param `>= 0`
/// (so any negative arg returns `0` in the caller's entry guard, and inside the hot body every param lies in `[0, 2^60-1]`).
/// Also rewrites `(b <= a) && (c <= a - b)` -> `(b + c <= a)` (zero overflow since `b + c <= 2^61 - 2 < 2^63`). Returns new fn or nil.
[[nodiscard]] AlVal xa_be_leaf_untag_nnz_air(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto fps = xa_air_fn_params(fn);
  if ((!(al_len(blks) == int64_t{1})) || al_is_null(fps)) {
    return nullptr;
  } else {
    const auto blk = al_at_c<0>(blks);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (!(al_equal(top, "ret") &&
      (xa_list_len(ta) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto rv = xa_air_v_op_arg1(al_head(ta));
      const auto insts = xa_air_blk_insts(blk);
      const auto n = al_len(insts);
      const auto sc = xa_be_leaf_ut_scan_insts(insts, int64_t{0}, n, AlMap{}, AlMap{});
      const auto bdef = al_head(sc);
      const auto uc = xa_be_leaf_ut_add_uc(ta, al_tail(sc));
      const auto cs = xa_be_leaf_ut_and_cs(al_list(rv), rv, bdef, uc, AlMap{});
      const auto ks = al_map_keys(cs);
      const auto pm = xa_be_leaf_nnz_pmap(fps, AlMap{});
      const auto nn_c = al_if((al_len(cs) >= int64_t{2}), [&]() { return xa_be_leaf_nnz_find_ge0(ks, fps, pm, bdef); }, [&]() { return nullptr; });
      if (al_is_null(nn_c)) {
        return nullptr;
      } else {
        const auto lem = xa_be_leaf_nnz_le_map(ks, pm, bdef, AlMap{});
        const auto sub_m = xa_be_leaf_nnz_find_sub_le(ks, pm, lem, bdef, uc);
        const auto trues0 = al_put(AlMap{}, nn_c, true);
        const auto trues = al_if(al_is_null(sub_m), [&]() { return trues0; }, [&]() { return al_put(trues0, al_nth(int64_t{0}, sub_m), true); });
        const auto ni = xa_air_list_to_vec(xa_be_leaf_nnz_rw_insts(insts, int64_t{0}, n, trues, sub_m, nullptr));
        const auto nblk = xa_air_mk_blk(
          int64_t{0},
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          ni,
          tm,
          xa_air_blk_attrs(blk)
        );
        const auto nblks = xa_air_list_to_vec(al_list(nblk));
        const auto fn0 = xa_air_mk_fn(
          xa_air_fn_name(fn),
          fps,
          xa_air_fn_rets(fn),
          int64_t{0},
          int64_t{0},
          nblks,
          nullptr,
          nullptr,
          nullptr,
          xa_air_fn_attrs(fn)
        );
        const auto fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
        const auto chk = xa_air_verify_mod_opts(
          xa_air_mk_mod("untag_nnz_chk", nullptr, al_list(fn1), al_list("privileged")),
          true
        );
        if (al_truthy(al_head(chk))) {
          return fn1;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Try compiling an untagged x86-64 leaf clone; returns `(cons mir nn-zero-p)` (preferring `nn-zero` when proven
/// and `params <= 5`, matching the freestanding `nn-fast-p` entry filter) or nil.
[[nodiscard]] AlVal xa_be_x64_leaf_untag_clone_try_ex(auto d, auto flbl, auto idx, auto td) {
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto hit = al_get(idx, flbl);
  if (al_is_pair(hit) &&
    (!al_truthy(win64_p)) &&
    al_truthy(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, nullptr, int64_t{0}, int64_t{0})) &&
    al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))))) {
    const auto lfn = xa_be_leaf_untag_air(al_head(hit), params, ret_ty);
    if (al_is_null(lfn)) {
      return nullptr;
    } else {
      const auto nnz = al_if((xa_list_len(params) <= int64_t{5}), [&]() { return xa_be_leaf_untag_nnz_air(lfn); }, [&]() { return nullptr; });
      const auto cl_nnz = al_if(al_is_null(nnz), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_compile_clone_opts(nnz, flbl, c_sym, params, "void", nullptr, td, true); });
      if (!al_is_null(cl_nnz)) {
        return al_cons(cl_nnz, true);
      } else {
        const auto cl = xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", nullptr, td, true);
        if (al_is_null(cl)) {
          return nullptr;
        } else {
          return al_cons(cl, nullptr);
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_untag_clone_try(auto d, auto flbl, auto idx) {
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto hit = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(idx, flbl); });
  if (al_is_pair(hit) &&
    al_truthy(xa_be_a64_leaf_sig_ok_p(params, ret_ty, int64_t{0})) &&
    al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))))) {
    const auto lfn = xa_be_leaf_untag_air(al_head(hit), params, ret_ty);
    if (al_is_null(lfn)) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", true);
    }
  } else {
    return nullptr;
  }
}

