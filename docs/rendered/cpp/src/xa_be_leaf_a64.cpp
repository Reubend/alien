// [Alien pure view (cpp) | 88 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_be_a64_leaf_gw_ok_p(auto r, auto amask);
[[nodiscard]] AlVal xa_be_a64_leaf_fp_xfer(auto ins, auto s, auto amask, auto mo);
[[nodiscard]] AlVal xa_be_a64_leaf_u_mem(auto ins, auto s, auto amask);
[[nodiscard]] AlVal xa_be_a64_leaf_scaled_ok_p(auto off, auto sz);
[[nodiscard]] AlVal xa_be_a64_leaf_simm9_p(auto off);
[[nodiscard]] AlVal xa_be_a64_leaf_imm7_p(auto k);
[[nodiscard]] AlVal xa_be_a64_leaf_or_regs(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_a64_leaf_unframe_exits(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_a64_leaf_min_neg_fp(auto xs, auto mn);
[[nodiscard]] AlVal xa_be_a64_leaf_bail_refs(auto xs, auto bail, auto n);
[[nodiscard]] AlVal xa_be_a64_leaf_hw_ok_p(auto ins);
[[nodiscard]] AlVal xa_be_a64_leaf_movk_apply(auto ks, auto v);
[[nodiscard]] AlVal xa_be_a64_leaf_bm_word(auto n, auto immr, auto imms);
[[nodiscard]] AlVal xa_be_a64_leaf_hibit(auto v, auto k);
[[nodiscard]] AlVal xa_be_a64_leaf_bm_rep(auto e, auto es, auto sh, auto acc);
[[nodiscard]] AlVal xa_be_a64_leaf_rna_loop(auto code, auto q);
[[nodiscard]] AlVal xa_be_a64_leaf_nz_bcond_p(auto test_ins, auto cc, auto taken_p, auto cur);
[[nodiscard]] AlVal xa_be_a64_leaf_wpreds(auto code, auto preds, auto js, auto fp, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_a64_leaf_zwalk(auto code, auto preds, auto p, auto r, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_a64_leaf_zpreds(auto code, auto preds, auto js, auto fp, auto r, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_a64_leaf_zdef(auto code, auto preds, auto p, auto ins, auto op, auto r, auto zin, auto seen, auto f1, auto h);
[[nodiscard]] AlVal xa_be_a64_leaf_bwalk(auto code, auto preds, auto p, auto cur, auto loc, auto dirty, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_a64_leaf_bpreds(auto code, auto preds, auto js, auto fp, auto cur, auto loc, auto dirty, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_a64_leaf_div_scan(auto code, auto preds, auto i, auto wits, auto zin, auto done);
[[nodiscard]] AlVal xa_be_a64_leaf_final_scan(auto code, auto i, auto lbls, auto d, auto epi_n, auto slow);
[[nodiscard]] AlVal xa_be_a64_leaf_param_homes_loop(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto fr, auto acc);
[[nodiscard]] AlVal xa_be_a64_leaf_u_try_td_opt(auto d, auto flbl, auto idx, auto td, auto untag_p);
[[nodiscard]] AlVal xa_be_a64_leaf_u_assemble(auto c_sym, auto ps, auto r, auto tags, auto stk_cls);

/// Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp.
[[nodiscard]] AlVal xa_be_a64_leaf_gmask(auto cs_p) {
  return (int64_t{262143} | (al_truthy(cs_p) ? int64_t{267911168} : int64_t{0}));
}

/// Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden).
[[nodiscard]] AlVal xa_be_a64_leaf_fmask() {
  return int64_t{4294902015LL};
}

/// NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code.
[[nodiscard]] AlVal xa_be_a64_leaf_cc4(auto cc) {
  const auto m = xa_be_a64_leaf_cc_mask(cc);
  if (m < int64_t{0}) {
    return int64_t{-1};
  } else {
    return al_shr(m, int64_t{20});
  }
}

/// True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP).
[[nodiscard]] AlVal xa_be_a64_leaf_gread_p(auto r, auto g, auto zr_p) {
  return al_or(
    al_and(zr_p, [&]() -> AlVal { return al_equal(r, int64_t{31}); }),
    [&]() -> AlVal {
      return (al_is_int(r) &&
        (r >= int64_t{0}) &&
        (r <= int64_t{30}) &&
        (!((g & al_shl(int64_t{1}, r)) == int64_t{0})));
    }
  );
}

/// True when every GPR read of ins at positions ps is defined.
[[nodiscard]] AlVal xa_be_a64_leaf_greads_p(auto ins, auto ps, auto g, auto zr_p) {
  return al_or(
    al_is_null(ps),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_leaf_gread_p(al_nth(al_head(ps), ins), g, zr_p),
        [&]() -> AlVal {
          return xa_be_a64_leaf_greads_p(ins, al_tail(ps), g, zr_p);
        }
      );
    }
  );
}

/// True when every FPR read of ins at positions ps is an allowed, defined register.
[[nodiscard]] AlVal xa_be_a64_leaf_freads_ok_p(auto ins, auto ps, auto f) {
  return al_or(
    al_is_null(ps),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto r = al_nth(al_head(ps), ins);
        return al_and(
          al_is_int(r),
          [&]() -> AlVal {
            return al_and(
              (r >= int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (r <= int64_t{31}),
                  [&]() -> AlVal {
                    return al_and(
                      (!((f & al_shl(int64_t{1}, r)) == int64_t{0})),
                      [&]() -> AlVal {
                        return al_and(
                          (!((xa_be_a64_leaf_fmask() & al_shl(int64_t{1}, r)) == int64_t{0})),
                          [&]() -> AlVal {
                            return xa_be_a64_leaf_freads_ok_p(ins, al_tail(ps), f);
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
      }();
    }
  );
}

/// One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
/// reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
/// 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
[[nodiscard]] AlVal xa_be_a64_leaf_xfer(auto ins, auto s, auto arity, auto gr, auto fr, auto zr_p, auto wk, auto cc_pos, auto flags_def, auto amask) {
  const auto g = al_at_c<0>(s);
  const auto f = al_at_c<1>(s);
  const auto n = al_at_c<2>(s);
  const auto cc = al_if(al_truthy(cc_pos), [&]() { return xa_be_a64_leaf_cc4(al_nth(cc_pos, ins)); }, [&]() { return int64_t{0}; });
  const auto d1 = al_nth(int64_t{1}, ins);
  const auto d2 = al_nth(int64_t{2}, ins);
  const auto gok = xa_be_a64_leaf_gw_ok_p(d1, amask);
  if ((xa_list_len(ins) == arity) &&
    (cc >= int64_t{0}) &&
    ((cc & n) == cc) &&
    al_truthy(xa_be_a64_leaf_greads_p(ins, gr, g, zr_p)) &&
    al_truthy(xa_be_a64_leaf_freads_ok_p(ins, fr, f)) &&
    al_truthy([&]() -> AlVal {
      if (al_is_null(wk)) {
        return true;
      } else if (al_eq(wk, al_sym("g"))) {
        return gok;
      } else if (al_eq(wk, al_sym("f"))) {
        return (al_is_int(d1) &&
          (d1 >= int64_t{0}) &&
          (d1 <= int64_t{31}) &&
          (!((xa_be_a64_leaf_fmask() & al_shl(int64_t{1}, d1)) == int64_t{0})));
      } else {
        return al_and(
          gok,
          [&]() -> AlVal {
            return al_and(xa_be_a64_leaf_gw_ok_p(d2, amask), [&]() -> AlVal { return (!(al_equal(d1, d2))); });
          }
        );
      }
    }())) {
    return std::vector<AlVal>{
      [&]() -> AlVal {
        if (al_eq(wk, al_sym("g"))) {
          return (g | al_shl(int64_t{1}, d1));
        } else if (al_eq(wk, al_sym("gg"))) {
          return ((g | al_shl(int64_t{1}, d1)) | al_shl(int64_t{1}, d2));
        } else {
          return g;
        }
      }(),
      al_if(al_eq(wk, al_sym("f")), [&]() { return (f | al_shl(int64_t{1}, d1)); }, [&]() { return f; }),
      (n | flags_def),
    };
  } else {
    return al_sym("fail");
  }
}

/// True when r is an allowed GPR destination under amask.
[[nodiscard]] AlVal xa_be_a64_leaf_gw_ok_p(auto r, auto amask) {
  return (al_is_int(r) &&
    (r >= int64_t{0}) &&
    (r <= int64_t{30}) &&
    (!((amask & al_shl(int64_t{1}, r)) == int64_t{0})));
}

/// True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr).
[[nodiscard]] AlVal xa_be_a64_leaf_base_ok_p(auto r, auto s, auto amask) {
  return al_and(
    xa_be_a64_leaf_gw_ok_p(r, amask),
    [&]() -> AlVal {
      return xa_be_a64_leaf_gread_p(r, al_at_c<0>(s), nullptr);
    }
  );
}

/// Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
/// sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
/// loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
[[nodiscard]] AlVal xa_be_a64_leaf_u_mins(auto ins, auto s, auto amask, auto mo) {
  const auto mem_p = al_if(al_is_vec(mo), [&]() { return al_at_c<0>(mo); }, [&]() { return mo; });
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    return s;
  } else if (al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("ret"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{1},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{2},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{1},
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      nullptr,
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      sexp(int64_t{2}),
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{2}),
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{2}),
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{2}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      (al_truthy(xa_be_leaf_div_tag_p(al_nth(int64_t{4}, ins))) ? int64_t{5} : int64_t{4}),
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}, int64_t{4}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      true,
      al_sym("g"),
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{2}),
      nullptr,
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{1}),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      sexp(int64_t{1}, int64_t{2}),
      nullptr,
      true,
      nullptr,
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      sexp(int64_t{1}, int64_t{2}),
      nullptr,
      true,
      nullptr,
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{1}),
      nullptr,
      true,
      nullptr,
      int64_t{4},
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      true,
      al_sym("g"),
      int64_t{4},
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      nullptr,
      nullptr,
      nullptr,
      al_sym("g"),
      int64_t{2},
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), "rt_val_t")) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{3},
        nullptr,
        nullptr,
        nullptr,
        al_sym("g"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{4},
      nullptr,
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      al_sym("f"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      nullptr,
      sexp(int64_t{2}),
      nullptr,
      al_sym("f"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      nullptr,
      sexp(int64_t{2}, int64_t{3}, int64_t{4}),
      nullptr,
      al_sym("f"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      sexp(int64_t{2}),
      nullptr,
      true,
      al_sym("f"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      nullptr,
      sexp(int64_t{2}),
      nullptr,
      al_sym("g"),
      nullptr,
      int64_t{0},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fcmp-d"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{3},
      nullptr,
      sexp(int64_t{1}, int64_t{2}),
      nullptr,
      nullptr,
      nullptr,
      int64_t{15},
      amask
    );
  } else if (al_equal(xar_case_k, al_sym("fcsel-d"))) {
    return xa_be_a64_leaf_xfer(
      ins,
      s,
      int64_t{5},
      nullptr,
      sexp(int64_t{2}, int64_t{3}),
      nullptr,
      al_sym("f"),
      int64_t{4},
      int64_t{0},
      amask
    );
  } else {
    const auto fpx = xa_be_a64_leaf_fp_xfer(ins, s, amask, mo);
    if (!(al_eq(fpx, al_sym("none")))) {
      return fpx;
    } else if (al_truthy(mem_p)) {
      return xa_be_a64_leaf_u_mem(ins, s, amask);
    } else {
      return al_sym("fail");
    }
  }
}

/// Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
/// `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
[[nodiscard]] AlVal xa_be_a64_leaf_fp_xfer(auto ins, auto s, auto amask, auto mo) {
  const auto op = al_head(ins);
  if (!(al_is_vec(mo) &&
    (xa_list_len(ins) == int64_t{4}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
    al_is_int(al_nth(int64_t{3}, ins)))) {
    return al_sym("none");
  } else {
    const auto off = al_nth(int64_t{3}, ins);
    if (off < int64_t{0}) {
      if (((off & int64_t{7}) == int64_t{0}) &&
        (off >= al_at_c<1>(mo)) &&
        (al_fx_add(off, int64_t{8}) <= al_at_c<2>(mo))) {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("ldur-x"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("g"),
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_equal(xar_case_k, al_sym("stur-x"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            sexp(int64_t{1}),
            nullptr,
            true,
            nullptr,
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_equal(xar_case_k, al_sym("ldur-d"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("f"),
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_equal(xar_case_k, al_sym("stur-d"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            sexp(int64_t{1}),
            nullptr,
            nullptr,
            nullptr,
            int64_t{0},
            amask
          );
        } else {
          return al_sym("fail");
        }
      } else {
        return al_sym("fail");
      }
    } else if ((off >= int64_t{16}) && (al_len(mo) > int64_t{3}) && al_is_pair(al_at_c<3>(mo))) {
      const auto e = xa_be_leaf_stk_entry(al_at_c<3>(mo), off);
      if (al_is_null(e) ||
        al_eq(al_nth(int64_t{3}, e), al_sym("dead")) ||
        (!(al_truthy(xa_be_a64_leaf_scaled_ok_p(off, al_nth(int64_t{2}, e)))))) {
        return al_sym("fail");
      } else {
        const auto tg = al_nth(int64_t{1}, e);
        const auto h = al_nth(int64_t{3}, e);
        if (al_equal(tg, "raw-f64")) {
          if (al_is_pair(h) && al_eq(al_head(h), al_sym("mem"))) {
            if (al_eq(op, al_sym("ldr-x")) && al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
              return xa_be_a64_leaf_xfer(
                ins,
                s,
                int64_t{4},
                nullptr,
                nullptr,
                nullptr,
                al_sym("g"),
                nullptr,
                int64_t{0},
                amask
              );
            } else {
              return al_sym("fail");
            }
          } else if (al_eq(op, al_sym("ldr-d"))) {
            return xa_be_a64_leaf_xfer(
              ins,
              s,
              int64_t{4},
              nullptr,
              nullptr,
              nullptr,
              al_sym("f"),
              nullptr,
              int64_t{0},
              amask
            );
          } else {
            return al_sym("fail");
          }
        } else if (al_equal(tg, "raw-i32") && al_eq(op, al_sym("ldrsw-x"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("g"),
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_equal(tg, "raw-u32") && al_eq(op, al_sym("ldr-w"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("g"),
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_equal(tg, "raw-bool") && al_eq(op, al_sym("ldr-b"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("g"),
            nullptr,
            int64_t{0},
            amask
          );
        } else if (al_truthy(al_member(tg, sexp(
            "raw-u64-mod",
            "tagged-61-signed",
            "tagged-60-unsigned",
            "tagged-56-ptr",
            "raw-ptr56"
          ))) &&
          al_eq(op, al_sym("ldr-x"))) {
          return xa_be_a64_leaf_xfer(
            ins,
            s,
            int64_t{4},
            nullptr,
            nullptr,
            nullptr,
            al_sym("g"),
            nullptr,
            int64_t{0},
            amask
          );
        } else {
          return al_sym("fail");
        }
      }
    } else {
      return al_sym("fail");
    }
  }
}

/// Byte width of a scaled / unscaled load or store opcode, or 0.
[[nodiscard]] AlVal xa_be_a64_leaf_ldst_size(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rd"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("str-rs"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
/// and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
[[nodiscard]] AlVal xa_be_a64_leaf_u_mem(auto ins, auto s, auto amask) {
  const auto op = al_head(ins);
  const auto sz = xa_be_a64_leaf_ldst_size(op);
  const auto off = al_nth(int64_t{3}, ins);
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("ldr-x"),
      al_sym("ldr-w"),
      al_sym("ldrsw-x"),
      al_sym("ldr-h"),
      al_sym("ldrsh-x"),
      al_sym("ldr-b"),
      al_sym("ldrsb-x")
    )
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_scaled_ok_p(off, sz))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        nullptr,
        nullptr,
        nullptr,
        al_sym("g"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("ldur-x"),
      al_sym("ldur-w"),
      al_sym("ldursw-x"),
      al_sym("ldur-h"),
      al_sym("ldursh-x"),
      al_sym("ldur-b"),
      al_sym("ldursb-x")
    )
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_simm9_p(off))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        nullptr,
        nullptr,
        nullptr,
        al_sym("g"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("str-x"), al_sym("str-w"), al_sym("str-h"), al_sym("str-b"))
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_scaled_ok_p(off, sz))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        sexp(int64_t{1}),
        nullptr,
        true,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("stur-x"), al_sym("stur-w"), al_sym("stur-h"), al_sym("stur-b"))
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_simm9_p(off))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        sexp(int64_t{1}),
        nullptr,
        true,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("ldr-d"), al_sym("ldr-s"), al_sym("ldur-d"), al_sym("ldur-s"))
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(al_if(al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("ldr-d"), al_sym("ldr-s")))), [&]() { return xa_be_a64_leaf_scaled_ok_p(off, sz); }, [&]() { return xa_be_a64_leaf_simm9_p(off); }))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        nullptr,
        nullptr,
        nullptr,
        al_sym("f"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("str-d"), al_sym("str-s"), al_sym("stur-d"), al_sym("stur-s"))
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(al_if(al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("str-d"), al_sym("str-s")))), [&]() { return xa_be_a64_leaf_scaled_ok_p(off, sz); }, [&]() { return xa_be_a64_leaf_simm9_p(off); }))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{4},
        nullptr,
        sexp(int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("ldr-rx"),
      al_sym("ldr-rw"),
      al_sym("ldr-rh"),
      al_sym("ldr-rb"),
      al_sym("ldrsw-rx"),
      al_sym("ldrsh-rx"),
      al_sym("ldrsb-rx")
    )
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{4}, ins), sexp(int64_t{0}, int64_t{1})))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        nullptr,
        nullptr,
        nullptr,
        al_sym("g"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("str-rx"), al_sym("str-rw"), al_sym("str-rh"), al_sym("str-rb"))
  ))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{4}, ins), sexp(int64_t{0}, int64_t{1})))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        sexp(int64_t{1}),
        nullptr,
        true,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("ldr-rd"), al_sym("ldr-rs"))))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{4}, ins), sexp(int64_t{0}, int64_t{1})))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        nullptr,
        nullptr,
        nullptr,
        al_sym("f"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("str-rd"), al_sym("str-rs"))))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{2}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{4}, ins), sexp(int64_t{0}, int64_t{1})))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        nullptr,
        sexp(int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_eq(op, al_sym("ldp-off"))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_imm7_p(al_nth(int64_t{4}, ins)))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        nullptr,
        nullptr,
        nullptr,
        al_sym("gg"),
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_eq(op, al_sym("stp-off"))) {
    if (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(int64_t{3}, ins), s, amask)) &&
      al_truthy(xa_be_a64_leaf_imm7_p(al_nth(int64_t{4}, ins)))) {
      return xa_be_a64_leaf_xfer(
        ins,
        s,
        int64_t{5},
        sexp(int64_t{1}, int64_t{2}),
        nullptr,
        true,
        nullptr,
        nullptr,
        int64_t{0},
        amask
      );
    } else {
      return al_sym("fail");
    }
  } else {
    return al_sym("fail");
  }
}

/// True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes.
[[nodiscard]] AlVal xa_be_a64_leaf_scaled_ok_p(auto off, auto sz) {
  return (al_is_int(off) &&
    (sz > int64_t{0}) &&
    (off >= int64_t{0}) &&
    (al_mod(off, sz) == int64_t{0}) &&
    (off <= al_fx_mul(int64_t{4095}, sz)));
}

/// True when off fits the unscaled simm9 range [-256, 255].
[[nodiscard]] AlVal xa_be_a64_leaf_simm9_p(auto off) {
  return (al_is_int(off) && (off >= int64_t{-256}) && (off <= int64_t{255}));
}

/// True when k fits a pair simm7 (scaled by 8): [-64, 63].
[[nodiscard]] AlVal xa_be_a64_leaf_imm7_p(auto k) {
  return (al_is_int(k) && (k >= int64_t{-64}) && (k <= int64_t{63}));
}

/// True when two split states are equal component by component.
[[nodiscard]] AlVal xa_be_a64_leaf_st_eq_p(auto a, auto b) {
  return ((al_at_c<0>(a) == al_at_c<0>(b)) &&
    (al_at_c<1>(a) == al_at_c<1>(b)) &&
    (al_at_c<2>(a) == al_at_c<2>(b)));
}

/// Join two states by intersection (a value or flag is defined only when defined on every incoming path).
[[nodiscard]] AlVal xa_be_a64_leaf_meet(auto a, auto b) {
  return std::vector<AlVal>{
    (al_at_c<0>(a) & al_at_c<0>(b)),
    (al_at_c<1>(a) & al_at_c<1>(b)),
    (al_at_c<2>(a) & al_at_c<2>(b)),
  };
}

/// Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
/// exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
/// clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
[[nodiscard]] AlVal xa_be_a64_leaf_u_walk(auto code, auto labels, auto wl, auto seen, auto ret_ty, auto bail, auto amask, auto mem_p) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto pc = al_head(al_head(wl));
    const auto incoming = al_tail(al_head(wl));
    const auto old = al_get(seen, pc);
    const auto s = al_if(al_is_null(old), [&]() { return incoming; }, [&]() { return xa_be_a64_leaf_meet(old, incoming); });
    if (al_is_null(pc) || (pc >= al_len(code))) {
      return al_sym("fail");
    } else if ((!al_is_null(old)) && al_truthy(xa_be_a64_leaf_st_eq_p(s, old))) {
      return xa_be_a64_leaf_u_walk(code, labels, al_tail(wl), seen, ret_ty, bail, amask, mem_p);
    } else {
      const auto ins = al_at(code, pc);
      const auto op = al_head(ins);
      const auto bp = xa_be_a64_leaf_branch_pos(op);
      const auto lbl = al_if(al_truthy(bp), [&]() { return al_nth(bp, ins); }, [&]() { return nullptr; });
      const auto bail_p = al_and(bp, [&]() -> AlVal { return al_equal(lbl, bail); });
      const auto next = xa_be_a64_leaf_u_mins(ins, s, amask, mem_p);
      const auto target = al_if((al_truthy(bp) && (!al_truthy(bail_p))), [&]() { return al_get(labels, lbl); }, [&]() { return nullptr; });
      const auto seen1 = al_put(seen, pc, s);
      if (al_eq(next, al_sym("fail")) ||
        (al_truthy(bp) && (!al_truthy(bail_p)) && al_is_null(target))) {
        return al_sym("fail");
      } else if (al_eq(op, al_sym("ret"))) {
        if (al_truthy([&]() -> AlVal {
          if (al_equal(ret_ty, "f64")) {
            return xa_be_a64_leaf_freads_ok_p(
              sexp(al_sym("ret"), int64_t{0}),
              sexp(int64_t{1}),
              al_at_c<1>(s)
            );
          } else {
            return xa_be_a64_leaf_gread_p(int64_t{0}, al_at_c<0>(s), nullptr);
          }
        }())) {
          return xa_be_a64_leaf_u_walk(code, labels, al_tail(wl), seen1, ret_ty, bail, amask, mem_p);
        } else {
          return al_sym("fail");
        }
      } else {
        return xa_be_a64_leaf_u_walk(
          code,
          labels,
          [&]() -> AlVal {
            const auto fall = al_if(al_eq(op, al_sym("b")), [&]() { return al_tail(wl); }, [&]() { return al_cons(al_cons(al_fx_add(pc, int64_t{1}), next), al_tail(wl)); });
            if (al_truthy(bp) && (!al_truthy(bail_p))) {
              return al_cons(al_cons(target, next), fall);
            } else {
              return fall;
            }
          }(),
          seen1,
          ret_ty,
          bail,
          amask,
          mem_p
        );
      }
    }
  }
}

/// Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
/// capped at 2048 instructions), a branch to the bailout label keeps it.
[[nodiscard]] AlVal xa_be_a64_leaf_u_emit(auto code, auto i, auto labels, auto seen, auto pfx, auto bail, auto acc) {
  if (i >= al_len(code)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_at(code, i);
    const auto op = al_head(ins);
    const auto pos = xa_be_a64_leaf_branch_pos(op);
    const auto raw = al_if(al_truthy(pos), [&]() { return al_nth(pos, ins); }, [&]() { return nullptr; });
    const auto l = [&]() -> AlVal {
      if (al_is_null(pos)) {
        return nullptr;
      } else if (al_equal(raw, bail)) {
        return bail;
      } else {
        return xa_be_a64_leaf_label(pfx, al_get(labels, raw));
      }
    }();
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
      } else {
        return al_cons(ins, acc);
      }
    }();
    return xa_be_a64_leaf_u_emit(code, al_fx_add(i, int64_t{1}), labels, seen, pfx, bail, a);
  }
}

/// GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off).
[[nodiscard]] AlVal xa_be_a64_leaf_gw(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("ldp-off"))) {
    return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("movz"),
      al_sym("movn"),
      al_sym("movk"),
      al_sym("mov-rr"),
      al_sym("neg-r"),
      al_sym("mvn-r"),
      al_sym("clz"),
      al_sym("rbit"),
      al_sym("rev"),
      al_sym("rev32"),
      al_sym("add-i"),
      al_sym("sub-i"),
      al_sym("add-i12"),
      al_sym("sub-i12"),
      al_sym("ror-i32"),
      al_sym("ror-i64"),
      al_sym("ubfm"),
      al_sym("sbfm"),
      al_sym("and-bm"),
      al_sym("orr-bm"),
      al_sym("eor-bm"),
      al_sym("and-bm0"),
      al_sym("orr-bm0"),
      al_sym("eor-bm0"),
      al_sym("add-r"),
      al_sym("sub-r"),
      al_sym("and-r"),
      al_sym("bic-r"),
      al_sym("orr-r"),
      al_sym("orn-r"),
      al_sym("eor-r"),
      al_sym("mul"),
      al_sym("smulh"),
      al_sym("umulh"),
      al_sym("lslv"),
      al_sym("lsrv"),
      al_sym("asrv"),
      al_sym("rorv"),
      al_sym("rorv32"),
      al_sym("sdiv"),
      al_sym("udiv"),
      al_sym("madd"),
      al_sym("msub"),
      al_sym("add-r-lsl"),
      al_sym("add-r-lsr"),
      al_sym("add-r-asr"),
      al_sym("sub-r-lsl"),
      al_sym("sub-r-lsr"),
      al_sym("sub-r-asr"),
      al_sym("and-r-lsl"),
      al_sym("and-r-lsr"),
      al_sym("and-r-asr"),
      al_sym("orr-r-lsl"),
      al_sym("orr-r-lsr"),
      al_sym("orr-r-asr"),
      al_sym("eor-r-lsl"),
      al_sym("eor-r-lsr"),
      al_sym("eor-r-asr"),
      al_sym("adds-r"),
      al_sym("subs-r"),
      al_sym("adds-i"),
      al_sym("subs-i"),
      al_sym("adds-i12"),
      al_sym("subs-i12"),
      al_sym("csel"),
      al_sym("csinc"),
      al_sym("csinv"),
      al_sym("csneg"),
      al_sym("cset"),
      al_sym("adr-ldr-x"),
      al_sym("fmov-xd"),
      al_sym("ldr-x"),
      al_sym("ldr-w"),
      al_sym("ldrsw-x"),
      al_sym("ldr-h"),
      al_sym("ldrsh-x"),
      al_sym("ldr-b"),
      al_sym("ldrsb-x"),
      al_sym("ldur-x"),
      al_sym("ldur-w"),
      al_sym("ldursw-x"),
      al_sym("ldur-h"),
      al_sym("ldursh-x"),
      al_sym("ldur-b"),
      al_sym("ldursb-x"),
      al_sym("ldr-rx"),
      al_sym("ldr-rw"),
      al_sym("ldr-rh"),
      al_sym("ldr-rb"),
      al_sym("ldrsw-rx"),
      al_sym("ldrsh-rx"),
      al_sym("ldrsb-rx")
    )
  ))) {
    return al_list(al_nth(int64_t{1}, ins));
  } else {
    return nullptr;
  }
}

/// Union mask of the GPRs written by xs.
[[nodiscard]] AlVal xa_be_a64_leaf_gw_mask(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_a64_leaf_gw_mask(
      al_tail(xs),
      xa_be_a64_leaf_or_regs(xa_be_a64_leaf_gw(al_head(xs)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_or_regs(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_a64_leaf_or_regs(
      al_tail(rs),
      al_if(al_is_int(al_head(rs)), [&]() { return (acc | al_shl(int64_t{1}, al_head(rs))); }, [&]() { return acc; })
    );
  }
}

/// Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
/// [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
/// negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
/// when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
[[nodiscard]] AlVal xa_be_a64_leaf_ra_unframe(auto xs) {
  if (!(al_is_pair(xs) &&
    al_equal(al_head(xs), al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})))) {
    return std::vector<AlVal>{xs, int64_t{0}, int64_t{0}};
  } else if (!(al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31})))) {
    return al_sym("fail");
  } else {
    const auto r1 = al_tail(al_tail(xs));
    const auto s = [&]() -> AlVal {
      if (al_is_pair(r1) &&
        al_is_pair(al_head(r1)) &&
        al_eq(al_head(al_head(r1)), al_sym("sub-i")) &&
        al_equal(al_nth(int64_t{1}, al_head(r1)), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{31}) &&
        al_is_int(al_nth(int64_t{3}, al_head(r1)))) {
        return al_nth(int64_t{3}, al_head(r1));
      } else {
        return int64_t{0};
      }
    }();
    const auto r2 = al_if((s > int64_t{0}), [&]() { return al_tail(r1); }, [&]() { return r1; });
    const auto r3 = [&]() -> AlVal {
      if (al_is_pair(r2) &&
        al_equal(al_head(r2), al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
        return al_tail(r2);
      } else {
        return r2;
      }
    }();
    const auto body = xa_be_a64_leaf_unframe_exits(r3, nullptr);
    const auto mneg = xa_be_a64_leaf_min_neg_fp(body, int64_t{0});
    if ((!((s & int64_t{15}) == int64_t{0})) || (s > int64_t{2048}) || al_eq(mneg, al_sym("bad"))) {
      return al_sym("fail");
    } else if (mneg < int64_t{0}) {
      return std::vector<AlVal>{body, int64_t{8}, al_fx_sub(int64_t{-8}, mneg)};
    } else {
      return std::vector<AlVal>{body, int64_t{0}, int64_t{0}};
    }
  }
}

/// Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`.
[[nodiscard]] AlVal xa_be_a64_leaf_unframe_exits(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), al_list(al_sym("ret")))) {
    return xa_be_a64_leaf_unframe_exits(
      al_tail(al_tail(al_tail(xs))),
      al_cons(al_list(al_sym("ret")), acc)
    );
  } else {
    return xa_be_a64_leaf_unframe_exits(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`).
[[nodiscard]] AlVal xa_be_a64_leaf_min_neg_fp(auto xs, auto mn) {
  if (al_is_null(xs)) {
    return mn;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_truthy(xa_be_x64_leaf_in_p(
        op,
        sexp(al_sym("ldur-x"), al_sym("stur-x"), al_sym("ldur-d"), al_sym("stur-d"))
      )) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((!((off & int64_t{7}) == int64_t{0})) || (off > int64_t{-16}) || (off < int64_t{-256})) {
        return al_sym("bad");
      } else {
        return xa_be_a64_leaf_min_neg_fp(
          al_tail(xs),
          al_if((off < mn), [&]() { return off; }, [&]() { return mn; })
        );
      }
    } else {
      return xa_be_a64_leaf_min_neg_fp(al_tail(xs), mn);
    }
  }
}

/// Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact.
[[nodiscard]] AlVal xa_be_a64_leaf_remap_spills(auto xs, auto delta, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    return xa_be_a64_leaf_remap_spills(
      al_tail(xs),
      delta,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_be_x64_leaf_in_p(
            op,
            sexp(al_sym("ldur-x"), al_sym("stur-x"), al_sym("ldur-d"), al_sym("stur-d"))
          )) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) < int64_t{0})) {
          return al_list(
            op,
            al_nth(int64_t{1}, ins),
            int64_t{29},
            al_fx_add(al_nth(int64_t{3}, ins), delta)
          );
        } else {
          return ins;
        }
      }(), acc)
    );
  }
}

/// True when AArch64 MIR list xs references private slot `[x29, #off]`.
[[nodiscard]] AlVal xa_be_a64_leaf_uses_fp_off_p(auto xs, auto off) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    return al_and(
      xa_be_x64_leaf_in_p(
        op,
        sexp(al_sym("ldur-x"), al_sym("stur-x"), al_sym("ldur-d"), al_sym("stur-d"))
      ),
      [&]() -> AlVal {
        return (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) && al_equal(al_nth(int64_t{3}, ins), off));
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_a64_leaf_uses_fp_off_p(al_tail(xs), off);
  }
}

/// AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
/// returns `#(body tier used-cs spill h)` or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_clone_u_ex(auto ir, auto flbl, auto c_sym, auto fixr, auto ngpr, auto nfpr, auto ret_ty, auto cs_p, auto mem_p, auto spill_p, auto stk_desc) {
  const auto bail = xa_be_leaf_bail_lbl(c_sym);
  const auto stk_p = al_is_pair(stk_desc);
  const auto rest0 = al_if((al_is_pair(ir) && al_equal(al_head(ir), al_list(al_sym("lbl"), flbl))), [&]() { return xa_be_a64_leaf_strip_dbg(al_tail(ir), nullptr); }, [&]() { return al_sym("fail"); });
  const auto body_raw = al_if((al_eq(rest0, al_sym("fail")) || (xa_list_len(rest0) > int64_t{2048})), [&]() { return al_sym("fail"); }, [&]() { return xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest0), nullptr); });
  const auto uf = [&]() -> AlVal {
    if (al_eq(body_raw, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_truthy(spill_p) || al_truthy(stk_p)) {
      return xa_be_a64_leaf_ra_unframe(body_raw);
    } else {
      return std::vector<AlVal>{body_raw, int64_t{0}, int64_t{0}};
    }
  }();
  const auto rest = al_if(al_eq(uf, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return al_at_c<0>(uf); });
  if (al_eq(rest, al_sym("fail"))) {
    return nullptr;
  } else {
    const auto body = xa_be_a64_leaf_strip_head(rest, fixr, nullptr);
    const auto labels = xa_be_a64_leaf_labels(
      body,
      int64_t{0},
      AlMap{},
      al_put(al_put(AlMap{}, al_str(flbl), true), bail, true)
    );
    const auto code = xa_air_list_to_vec(body);
    const auto amask = xa_be_a64_leaf_gmask(cs_p);
    const auto mo = [&]() -> AlVal {
      if ((al_at_c<2>(uf) > int64_t{0}) || al_truthy(stk_p)) {
        return std::vector<AlVal>{
          mem_p,
          al_fx_sub(int64_t{0}, al_fx_add(al_at_c<1>(uf), al_at_c<2>(uf))),
          al_fx_sub(int64_t{0}, al_at_c<1>(uf)),
          stk_desc,
        };
      } else {
        return mem_p;
      }
    }();
    const auto init = std::vector<AlVal>{
      al_fx_sub(al_shl(int64_t{1}, ngpr), int64_t{1}),
      al_fx_sub(al_shl(int64_t{1}, nfpr), int64_t{1}),
      int64_t{0},
    };
    const auto seen = [&]() -> AlVal {
      if (al_eq(labels, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_a64_leaf_u_walk(
          code,
          labels,
          al_list(al_cons(int64_t{0}, init)),
          AlMap{},
          ret_ty,
          bail,
          amask,
          mo
        );
      }
    }();
    if (al_eq(seen, al_sym("fail"))) {
      return nullptr;
    } else {
      const auto out = xa_be_a64_leaf_u_emit(
        code,
        int64_t{0},
        labels,
        seen,
        al_cat(".Llf_a64_", al_str(al_len(c_sym)), "_", c_sym, "_"),
        bail,
        al_list(al_list(al_sym("lbl"), al_cat(".Lleaf_a64_", c_sym)))
      );
      const auto mneg = al_if(al_truthy(stk_p), [&]() { return xa_be_a64_leaf_min_neg_fp(out, int64_t{0}); }, [&]() { return int64_t{0}; });
      const auto spill1 = [&]() -> AlVal {
        if (!al_truthy(stk_p)) {
          return al_at_c<2>(uf);
        } else if (al_is_int(mneg) && (mneg < int64_t{0})) {
          return al_fx_sub(int64_t{-8}, mneg);
        } else {
          return int64_t{0};
        }
      }();
      const auto h1 = [&]() -> AlVal {
        if (!al_truthy(stk_p)) {
          return al_at_c<1>(uf);
        } else if (al_is_int(mneg) && (mneg < int64_t{0})) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }();
      if (al_eq(mneg, al_sym("bad")) || ((!al_truthy(spill_p)) && (spill1 > int64_t{0}))) {
        return nullptr;
      } else {
        return std::vector<AlVal>{
          out,
          ((xa_be_a64_leaf_bail_refs(out, bail, int64_t{0}) > int64_t{0}) ? int64_t{2} : int64_t{1}),
          xa_be_leaf_used_cs(
            sexp(
              int64_t{19},
              int64_t{20},
              int64_t{21},
              int64_t{22},
              int64_t{23},
              int64_t{24},
              int64_t{25},
              int64_t{26},
              int64_t{27}
            ),
            xa_be_a64_leaf_gw_mask(out, int64_t{0}),
            nullptr
          ),
          spill1,
          h1,
        };
      }
    }
  }
}

/// Number of branches to the bailout label left in an AArch64 swept stream.
[[nodiscard]] AlVal xa_be_a64_leaf_bail_refs(auto xs, auto bail, auto n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_equal(xa_be_leaf_mir_br_lbl(al_head(xs), "aarch64"), bail)) {
    return xa_be_a64_leaf_bail_refs(al_tail(xs), bail, al_fx_add(n, int64_t{1}));
  } else {
    return xa_be_a64_leaf_bail_refs(al_tail(xs), bail, n);
  }
}

/// True when AArch64 MIR ins may write GPR r (unknown opcodes write everything).
[[nodiscard]] AlVal xa_be_a64_leaf_writes_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("lbl"),
      al_sym("nop"),
      al_sym("ret"),
      al_sym("b"),
      al_sym("bcond"),
      al_sym("cbz"),
      al_sym("cbnz"),
      al_sym("tbz"),
      al_sym("tbnz"),
      al_sym("cmp-i"),
      al_sym("cmn-i"),
      al_sym("cmp-i12"),
      al_sym("cmn-i12"),
      al_sym("tst-bm"),
      al_sym("tst-bm0"),
      al_sym("cmp-r"),
      al_sym("cmp-r-asr63"),
      al_sym("tst-r"),
      al_sym("cmp-r-lsl"),
      al_sym("cmp-r-lsr"),
      al_sym("cmp-r-asr"),
      al_sym("tst-r-lsl"),
      al_sym("tst-r-lsr"),
      al_sym("tst-r-asr"),
      al_sym("ccmp-i"),
      al_sym("fcmp-d"),
      al_sym("str-x"),
      al_sym("str-w"),
      al_sym("str-h"),
      al_sym("str-b"),
      al_sym("stur-x"),
      al_sym("stur-w"),
      al_sym("stur-h"),
      al_sym("stur-b"),
      al_sym("str-d"),
      al_sym("str-s"),
      al_sym("stur-d"),
      al_sym("stur-s"),
      al_sym("str-rx"),
      al_sym("str-rw"),
      al_sym("str-rh"),
      al_sym("str-rb"),
      al_sym("str-rd"),
      al_sym("str-rs"),
      al_sym("stp-off"),
      al_sym("fadd-d"),
      al_sym("fsub-d"),
      al_sym("fmul-d"),
      al_sym("fdiv-d"),
      al_sym("fsqrt-d"),
      al_sym("frintm-d"),
      al_sym("frintp-d"),
      al_sym("frintz-d"),
      al_sym("fmov-dd"),
      al_sym("fcvt-ds"),
      al_sym("fcvt-sd"),
      al_sym("fmadd-d"),
      al_sym("fmsub-d"),
      al_sym("fmov-dx"),
      al_sym("scvtf-dx"),
      al_sym("fcsel-d"),
      al_sym("ldr-d"),
      al_sym("ldr-s"),
      al_sym("ldur-d"),
      al_sym("ldur-s"),
      al_sym("ldr-rd"),
      al_sym("ldr-rs")
    )
  ))) {
    return nullptr;
  } else if (al_is_pair(xa_be_a64_leaf_gw(ins))) {
    return xa_be_x64_leaf_in_p(r, xa_be_a64_leaf_gw(ins));
  } else {
    return true;
  }
}

/// The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
/// writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
/// is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
/// other write to cur, a label, or the clone entry.
[[nodiscard]] AlVal xa_be_a64_leaf_imm_word(auto code, auto p, auto cur, auto ks) {
  if (p < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return nullptr;
    } else if (!(al_truthy(xa_be_a64_leaf_writes_p(ins, cur)))) {
      return xa_be_a64_leaf_imm_word(code, al_fx_sub(p, int64_t{1}), cur, ks);
    } else if (al_eq(op, al_sym("movk")) &&
      al_equal(al_nth(int64_t{1}, ins), cur) &&
      al_truthy(xa_be_a64_leaf_hw_ok_p(ins))) {
      return xa_be_a64_leaf_imm_word(code, al_fx_sub(p, int64_t{1}), cur, al_cons(ins, ks));
    } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("movz"), al_sym("movn")))) &&
      al_equal(al_nth(int64_t{1}, ins), cur) &&
      al_truthy(xa_be_a64_leaf_hw_ok_p(ins))) {
      return xa_be_a64_leaf_movk_apply(
        ks,
        [&]() -> AlVal {
          const auto v = (al_nth(int64_t{2}, ins) * xa_be_leaf_iv_pow2(al_fx_mul(int64_t{16}, al_nth(int64_t{3}, ins))));
          if (al_eq(op, al_sym("movz"))) {
            return v;
          } else {
            return (xa_be_leaf_iv_umax() - v);
          }
        }()
      );
    } else if (al_is_null(ks) &&
      al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("orr-bm"), al_sym("orr-bm0")))) &&
      al_equal(al_nth(int64_t{1}, ins), cur) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
      return xa_be_a64_leaf_bm_word(
        (al_eq(op, al_sym("orr-bm")) ? int64_t{1} : int64_t{0}),
        al_nth(int64_t{3}, ins),
        al_nth(int64_t{4}, ins)
      );
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_hw_ok_p(auto ins) {
  return ((xa_list_len(ins) == int64_t{4}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{2}, ins) <= int64_t{65535}) &&
    al_is_int(al_nth(int64_t{3}, ins)) &&
    (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{3}, ins) <= int64_t{3}));
}

[[nodiscard]] AlVal xa_be_a64_leaf_movk_apply(auto ks, auto v) {
  if (al_is_null(ks)) {
    return v;
  } else {
    const auto sc = xa_be_leaf_iv_pow2(al_fx_mul(int64_t{16}, al_nth(int64_t{3}, al_head(ks))));
    const auto old = al_mod(xa_be_leaf_iv_fdiv(v, sc), int64_t{65536});
    return xa_be_a64_leaf_movk_apply(
      al_tail(ks),
      ((v - (old * sc)) + (al_nth(int64_t{2}, al_head(ks)) * sc))
    );
  }
}

/// Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved.
[[nodiscard]] AlVal xa_be_a64_leaf_bm_word(auto n, auto immr, auto imms) {
  if (!(al_is_int(immr) &&
    al_is_int(imms) &&
    (immr >= int64_t{0}) &&
    (immr <= int64_t{63}) &&
    (imms >= int64_t{0}) &&
    (imms <= int64_t{63}))) {
    return nullptr;
  } else {
    const auto len = xa_be_a64_leaf_hibit((al_shl(n, int64_t{6}) | (imms ^ int64_t{63})), int64_t{6});
    if (len < int64_t{1}) {
      return nullptr;
    } else {
      const auto es = al_shl(int64_t{1}, len);
      const auto lv = al_fx_sub(es, int64_t{1});
      const auto sv = (imms & lv);
      const auto r = (immr & lv);
      if (sv == lv) {
        return nullptr;
      } else {
        const auto w = (xa_be_leaf_iv_pow2(al_fx_add(sv, int64_t{1})) - int64_t{1});
        const auto m = (xa_be_leaf_iv_pow2(es) - int64_t{1});
        const auto e = al_mod((xa_be_leaf_iv_fdiv(w, xa_be_leaf_iv_pow2(r)) + (w * xa_be_leaf_iv_pow2(al_fx_sub(es, r)))), (m + int64_t{1}));
        return xa_be_a64_leaf_bm_rep(e, es, int64_t{0}, int64_t{0});
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_hibit(auto v, auto k) {
  if (k < int64_t{0}) {
    return int64_t{-1};
  } else if (!((v & al_shl(int64_t{1}, k)) == int64_t{0})) {
    return k;
  } else {
    return xa_be_a64_leaf_hibit(v, al_fx_sub(k, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_bm_rep(auto e, auto es, auto sh, auto acc) {
  if (sh >= int64_t{64}) {
    return acc;
  } else {
    return xa_be_a64_leaf_bm_rep(e, es, al_fx_add(sh, es), (acc + (e * xa_be_leaf_iv_pow2(sh))));
  }
}

/// True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link).
[[nodiscard]] AlVal xa_be_a64_leaf_gpr_p(auto x) {
  return (al_is_int(x) && (x >= int64_t{0}) && (x <= int64_t{30}));
}

/// Inverse AArch64 condition code ("" for unknown).
[[nodiscard]] AlVal xa_be_a64_leaf_inv_cc(auto cc) {
  if (al_equal(cc, "eq")) {
    return "ne";
  } else if (al_equal(cc, "ne")) {
    return "eq";
  } else if (al_equal(cc, "gt")) {
    return "le";
  } else if (al_equal(cc, "le")) {
    return "gt";
  } else if (al_equal(cc, "ge")) {
    return "lt";
  } else if (al_equal(cc, "lt")) {
    return "ge";
  } else if (al_equal(cc, "hi")) {
    return "ls";
  } else if (al_equal(cc, "ls")) {
    return "hi";
  } else if (al_equal(cc, "hs")) {
    return "lo";
  } else if (al_equal(cc, "lo")) {
    return "hs";
  } else if (al_equal(cc, "cs")) {
    return "cc";
  } else if (al_equal(cc, "cc")) {
    return "cs";
  } else {
    return "";
  }
}

/// True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
/// equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
[[nodiscard]] AlVal xa_be_a64_leaf_same_val_p(auto code, auto p, auto a, auto b) {
  if (!(al_truthy(xa_be_a64_leaf_gpr_p(a)) && al_truthy(xa_be_a64_leaf_gpr_p(b)))) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return true;
  } else if (p < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    if (al_eq(al_head(ins), al_sym("lbl"))) {
      return nullptr;
    } else if (al_equal(ins, al_list(al_sym("mov-rr"), a, b)) ||
      al_equal(ins, al_list(al_sym("mov-rr"), b, a))) {
      return true;
    } else if (al_truthy(xa_be_a64_leaf_writes_p(ins, a)) || al_truthy(xa_be_a64_leaf_writes_p(ins, b))) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), a, b);
    }
  }
}

/// True when no instruction in index range [lo, hi) writes AArch64 GPR r.
[[nodiscard]] AlVal xa_be_a64_leaf_no_write_in(auto code, auto lo, auto hi, auto r) {
  if (lo >= hi) {
    return true;
  } else if (al_truthy(xa_be_a64_leaf_writes_p(al_vec_ref(code, lo), r))) {
    return nullptr;
  } else {
    return xa_be_a64_leaf_no_write_in(code, al_fx_add(lo, int64_t{1}), hi, r);
  }
}

/// Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
/// branches, or NZCV writers, or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_reach_nzcv_any(auto code, auto p) {
  return xa_be_a64_leaf_rna_loop(code, al_fx_sub(p, int64_t{1}));
}

[[nodiscard]] AlVal xa_be_a64_leaf_rna_loop(auto code, auto q) {
  if (q < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, q);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("ret")) ||
      (!(al_is_null(xa_be_leaf_mir_br_lbl(ins, "aarch64"))))) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_leaf_nzcv_may_write_p(ins))) {
      return al_cons(q, ins);
    } else {
      return xa_be_a64_leaf_rna_loop(code, al_fx_sub(q, int64_t{1}));
    }
  }
}

/// True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`.
[[nodiscard]] AlVal xa_be_a64_leaf_nzcv_sat_p(auto nzcv, auto cc) {
  const auto n = (!((nzcv & int64_t{8}) == int64_t{0}));
  const auto z = (!((nzcv & int64_t{4}) == int64_t{0}));
  const auto c = (!((nzcv & int64_t{2}) == int64_t{0}));
  const auto v = (!((nzcv & int64_t{1}) == int64_t{0}));
  if (al_equal(cc, "eq")) {
    return z;
  } else if (al_equal(cc, "ne")) {
    return (!al_truthy(z));
  } else if (al_equal(cc, "le")) {
    return al_or(z, [&]() -> AlVal { return (!(al_eq(n, v))); });
  } else if (al_equal(cc, "gt")) {
    return ((!al_truthy(z)) && al_eq(n, v));
  } else if (al_equal(cc, "lt")) {
    return (!(al_eq(n, v)));
  } else if (al_equal(cc, "ge")) {
    return al_eq(n, v);
  } else if (al_equal(cc, "ls")) {
    return al_or((!al_truthy(c)), [&]() -> AlVal { return z; });
  } else if (al_equal(cc, "hi")) {
    return al_and(c, [&]() -> AlVal { return (!al_truthy(z)); });
  } else if (al_equal(cc, "lo") || al_equal(cc, "cc")) {
    return (!al_truthy(c));
  } else if (al_equal(cc, "hs") || al_equal(cc, "cs")) {
    return c;
  } else {
    return nullptr;
  }
}

/// Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil).
[[nodiscard]] AlVal xa_be_a64_leaf_cmp_reg(auto ti) {
  const auto op = al_if(al_is_pair(ti), [&]() { return al_head(ti); }, [&]() { return nullptr; });
  const auto r = [&]() -> AlVal {
    if (al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("cmp-i"),
        al_sym("cmp-i12"),
        al_sym("cmn-i"),
        al_sym("cmn-i12"),
        al_sym("ccmp-i")
      )
    ))) {
      return al_nth(int64_t{1}, ti);
    } else if (al_eq(op, al_sym("cmp-r")) && al_equal(al_nth(int64_t{2}, ti), int64_t{31})) {
      return al_nth(int64_t{1}, ti);
    } else if (al_eq(op, al_sym("cmp-r")) && al_equal(al_nth(int64_t{1}, ti), int64_t{31})) {
      return al_nth(int64_t{2}, ti);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(xa_be_a64_leaf_gpr_p(r))) {
    return r;
  } else {
    return nullptr;
  }
}

/// True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
/// proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
/// `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
/// `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
[[nodiscard]] AlVal xa_be_a64_leaf_nz_at_p(auto code, auto p, auto cc, auto taken_p, auto cur, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto rf = xa_be_a64_leaf_reach_nzcv_any(code, p);
    const auto q = al_if(al_truthy(rf), [&]() { return al_head(rf); }, [&]() { return int64_t{-1}; });
    const auto ti = al_if(al_truthy(rf), [&]() { return al_tail(rf); }, [&]() { return nullptr; });
    const auto op = al_if(al_truthy(ti), [&]() { return al_head(ti); }, [&]() { return nullptr; });
    if (al_is_null(ti)) {
      return nullptr;
    } else if (al_eq(op, al_sym("ccmp-i")) &&
      (xa_list_len(ti) == int64_t{5}) &&
      al_truthy(xa_be_a64_leaf_gpr_p(al_nth(int64_t{1}, ti))) &&
      al_is_int(al_nth(int64_t{2}, ti)) &&
      (al_nth(int64_t{2}, ti) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ti) <= int64_t{31}) &&
      al_is_int(al_nth(int64_t{3}, ti)) &&
      (al_nth(int64_t{3}, ti) >= int64_t{0}) &&
      (al_nth(int64_t{3}, ti) <= int64_t{15}) &&
      al_is_str(al_nth(int64_t{4}, ti))) {
      const auto r2 = al_nth(int64_t{1}, ti);
      const auto imm2 = al_nth(int64_t{2}, ti);
      const auto nzcv = al_nth(int64_t{3}, ti);
      const auto cc1 = al_nth(int64_t{4}, ti);
      const auto sat = xa_be_a64_leaf_nzcv_sat_p(nzcv, cc);
      if (al_truthy(xa_be_x64_leaf_in_p(
          cc,
          sexp("eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs")
        )) &&
        al_eq(sat, (!al_truthy(taken_p)))) {
        return al_or(
          al_and(
            xa_be_a64_leaf_no_write_in(code, al_fx_add(q, int64_t{1}), p, r2),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_leaf_nz_bcond_p(al_list(al_sym("cmp-i"), r2, imm2), cc, taken_p, r2),
                [&]() -> AlVal {
                  return xa_be_a64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), r2, cur);
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              xa_be_a64_leaf_no_write_in(code, al_fx_add(q, int64_t{1}), p, cur),
              [&]() -> AlVal {
                return xa_be_a64_leaf_nz_at_p(code, q, cc1, true, cur, al_fx_sub(fuel, int64_t{1}));
              }
            );
          }
        );
      } else {
        return nullptr;
      }
    } else {
      const auto tr = xa_be_a64_leaf_cmp_reg(ti);
      return al_and(
        tr,
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_leaf_no_write_in(code, al_fx_add(q, int64_t{1}), p, tr),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_leaf_nz_bcond_p(ti, cc, taken_p, tr),
                [&]() -> AlVal {
                  return xa_be_a64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), tr, cur);
                }
              );
            }
          );
        }
      );
    }
  }
}

/// True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
/// `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
[[nodiscard]] AlVal xa_be_a64_leaf_nz_bcond_p(auto test_ins, auto cc, auto taken_p, auto cur) {
  if (al_is_null(test_ins)) {
    return nullptr;
  } else {
    const auto ecc = al_if(al_truthy(taken_p), [&]() { return cc; }, [&]() { return xa_be_a64_leaf_inv_cc(cc); });
    const auto op = al_head(test_ins);
    if ((al_eq(op, al_sym("cmp-i")) &&
        al_equal(al_nth(int64_t{1}, test_ins), cur) &&
        al_is_int(al_nth(int64_t{2}, test_ins)) &&
        (al_nth(int64_t{2}, test_ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, test_ins) <= int64_t{4095})) ||
      (al_eq(op, al_sym("cmp-i12")) &&
        al_equal(al_nth(int64_t{1}, test_ins), cur) &&
        al_is_int(al_nth(int64_t{2}, test_ins)) &&
        (al_nth(int64_t{2}, test_ins) >= int64_t{1}) &&
        (al_nth(int64_t{2}, test_ins) <= int64_t{4095})) ||
      (al_eq(op, al_sym("cmp-r")) &&
        al_equal(al_nth(int64_t{1}, test_ins), cur) &&
        al_equal(al_nth(int64_t{2}, test_ins), int64_t{31}))) {
      const auto c = [&]() -> AlVal {
        if (al_eq(op, al_sym("cmp-r"))) {
          return int64_t{0};
        } else if (al_eq(op, al_sym("cmp-i12"))) {
          return al_fx_mul(al_nth(int64_t{2}, test_ins), int64_t{4096});
        } else {
          return al_nth(int64_t{2}, test_ins);
        }
      }();
      if (al_equal(ecc, "ne")) {
        return (c == int64_t{0});
      } else if (al_equal(ecc, "gt") || al_equal(ecc, "hi")) {
        return (c >= int64_t{0});
      } else if (al_equal(ecc, "ge") || al_equal(ecc, "hs") || al_equal(ecc, "cs")) {
        return (c >= int64_t{1});
      } else if (al_equal(ecc, "lt")) {
        return (c == int64_t{0});
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("cmn-i"), al_sym("cmn-i12")))) &&
      al_equal(al_nth(int64_t{1}, test_ins), cur) &&
      al_is_int(al_nth(int64_t{2}, test_ins)) &&
      (al_nth(int64_t{2}, test_ins) >= int64_t{1}) &&
      (al_nth(int64_t{2}, test_ins) <= int64_t{4095})) {
      return (al_equal(ecc, "le") || al_equal(ecc, "lt"));
    } else if (al_eq(op, al_sym("cmp-r")) &&
      al_equal(al_nth(int64_t{1}, test_ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, test_ins), cur)) {
      return xa_be_x64_leaf_in_p(ecc, sexp("ne", "gt", "lt", "lo", "cc"));
    } else {
      return nullptr;
    }
  }
}

/// W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
/// (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
/// `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
/// reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
/// or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
/// True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
[[nodiscard]] AlVal xa_be_a64_leaf_slot_written_p(auto ins, auto off) {
  const auto op = al_head(ins);
  return al_and(
    xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("stur-x"),
        al_sym("stur-w"),
        al_sym("stur-h"),
        al_sym("stur-b"),
        al_sym("stur-d"),
        al_sym("stur-s"),
        al_sym("str-x"),
        al_sym("str-w"),
        al_sym("str-h"),
        al_sym("str-b"),
        al_sym("str-d"),
        al_sym("str-s"),
        al_sym("stp-off")
      )
    ),
    [&]() -> AlVal {
      return ((al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) < al_fx_add(off, int64_t{8})) &&
          (off < al_fx_add(al_nth(int64_t{3}, ins), int64_t{8}))) ||
        (!(al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("stur-x"), al_sym("stur-d")))))));
    }
  );
}

[[nodiscard]] AlVal xa_be_a64_leaf_wwalk(auto code, auto preds, auto p, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel) {
  if ((p < int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto prev = al_if(al_has(seen, l), [&]() { return al_get(seen, l); }, [&]() { return nullptr; });
      const auto st = al_cons(cur, sar_p);
      if (al_truthy(al_member(st, prev))) {
        return true;
      } else if ((p == int64_t{0}) ||
        ((!(al_has(preds, l))) && (xa_be_leaf_mir_fall_pred(code, p, "aarch64") < int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_leaf_wpreds(
          code,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          xa_be_leaf_mir_fall_pred(code, p, "aarch64"),
          cur,
          sar_p,
          w,
          zin,
          al_put(seen, l, al_cons(st, prev)),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (cur < int64_t{0}) {
      if (al_eq(op, al_sym("stur-x")) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        al_equal(al_nth(int64_t{3}, ins), cur) &&
        al_truthy(xa_be_a64_leaf_gpr_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_a64_leaf_wwalk(
          code,
          preds,
          al_fx_sub(p, int64_t{1}),
          al_nth(int64_t{1}, ins),
          sar_p,
          w,
          zin,
          seen,
          al_fx_sub(fuel, int64_t{1})
        );
      } else if (al_truthy(xa_be_a64_leaf_slot_written_p(ins, cur))) {
        return nullptr;
      } else {
        return xa_be_a64_leaf_wwalk(
          code,
          preds,
          al_fx_sub(p, int64_t{1}),
          cur,
          sar_p,
          w,
          zin,
          seen,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (al_truthy(xa_be_leaf_w2_p(w)) &&
      al_eq(op, al_sym("cbz")) &&
      al_truthy(xa_be_a64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), al_nth(int64_t{1}, ins), cur))) {
      return true;
    } else if (al_truthy(xa_be_leaf_w2_p(w)) &&
      al_eq(op, al_sym("tbz")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{63}) &&
      al_truthy(xa_be_a64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), al_nth(int64_t{1}, ins), cur))) {
      return true;
    } else if (al_truthy(xa_be_leaf_w2_p(w)) &&
      al_eq(op, al_sym("bcond")) &&
      al_truthy(xa_be_a64_leaf_nz_at_p(code, p, al_nth(int64_t{1}, ins), nullptr, cur, int64_t{8}))) {
      return true;
    } else if (al_eq(op, al_sym("cbnz")) && al_equal(al_nth(int64_t{1}, ins), cur)) {
      return nullptr;
    } else if (!(al_truthy(xa_be_a64_leaf_writes_p(ins, cur)))) {
      return xa_be_a64_leaf_wwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        cur,
        sar_p,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_eq(op, al_sym("mov-rr")) && al_truthy(xa_be_a64_leaf_gpr_p(al_nth(int64_t{2}, ins)))) {
      return xa_be_a64_leaf_wwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{2}, ins),
        sar_p,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      return xa_be_a64_leaf_wwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{3}, ins),
        sar_p,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_eq(op, al_sym("sbfm")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{3}) &&
      al_equal(al_nth(int64_t{4}, ins), int64_t{63}) &&
      (!al_truthy(sar_p)) &&
      al_truthy(xa_be_leaf_sar_ok_p(w)) &&
      al_truthy(xa_be_a64_leaf_gpr_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_leaf_zwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{2}, ins),
        zin,
        AlMap{},
        int64_t{256}
      ))) {
      return xa_be_a64_leaf_wwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{2}, ins),
        true,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_truthy(sar_p)) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("movz"),
        al_sym("movn"),
        al_sym("movk"),
        al_sym("orr-bm"),
        al_sym("orr-bm0")
      )
    ))) {
      return xa_be_leaf_w1_word_ok_p(xa_be_a64_leaf_imm_word(code, p, cur, nullptr), w);
    } else {
      return nullptr;
    }
  }
}

/// Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
/// `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
/// branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
[[nodiscard]] AlVal xa_be_a64_leaf_wpreds(auto code, auto preds, auto js, auto fp, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel) {
  if (al_is_null(js)) {
    if (fp >= int64_t{0}) {
      return xa_be_a64_leaf_wwalk(code, preds, fp, cur, sar_p, w, zin, seen, fuel);
    } else {
      return true;
    }
  } else {
    const auto j = al_head(js);
    const auto b = al_vec_ref(code, j);
    const auto rf = al_if(((cur >= int64_t{0}) && al_eq(al_head(b), al_sym("bcond"))), [&]() { return xa_be_a64_leaf_reach_nzcv_any(code, j); }, [&]() { return nullptr; });
    const auto ti = al_if(al_truthy(rf), [&]() { return al_tail(rf); }, [&]() { return nullptr; });
    return al_and(
      [&]() -> AlVal {
        if ((cur >= int64_t{0}) &&
          al_truthy(xa_be_leaf_w2_p(w)) &&
          al_eq(al_head(b), al_sym("cbnz")) &&
          al_truthy(xa_be_a64_leaf_same_val_p(code, al_fx_sub(j, int64_t{1}), al_nth(int64_t{1}, b), cur))) {
          return true;
        } else if ((cur >= int64_t{0}) &&
          al_truthy(xa_be_leaf_w2_p(w)) &&
          al_eq(al_head(b), al_sym("tbnz")) &&
          al_equal(al_nth(int64_t{2}, b), int64_t{63}) &&
          al_truthy(xa_be_a64_leaf_same_val_p(code, al_fx_sub(j, int64_t{1}), al_nth(int64_t{1}, b), cur))) {
          return true;
        } else if ((cur >= int64_t{0}) &&
          al_truthy(xa_be_leaf_w2_p(w)) &&
          al_eq(al_head(b), al_sym("bcond")) &&
          al_truthy(xa_be_a64_leaf_nz_at_p(code, j, al_nth(int64_t{1}, b), true, cur, int64_t{8}))) {
          return true;
        } else if ((cur >= int64_t{0}) &&
          al_eq(al_head(b), al_sym("cbz")) &&
          al_equal(al_nth(int64_t{1}, b), cur)) {
          return nullptr;
        } else if ((cur >= int64_t{0}) &&
          al_eq(al_head(b), al_sym("bcond")) &&
          al_equal(al_nth(int64_t{1}, b), "eq") &&
          (al_is_null(ti) ||
            al_eq(al_head(ti), al_sym("ccmp-i")) ||
            al_equal(ti, al_list(al_sym("cmp-i"), cur, int64_t{0})) ||
            al_equal(ti, al_list(al_sym("cmp-r"), cur, int64_t{31})) ||
            al_equal(ti, al_list(al_sym("cmp-r"), int64_t{31}, cur)))) {
          return nullptr;
        } else {
          return xa_be_a64_leaf_wwalk(
            code,
            preds,
            al_fx_sub(j, int64_t{1}),
            cur,
            sar_p,
            w,
            zin,
            seen,
            fuel
          );
        }
      }(),
      [&]() -> AlVal {
        return xa_be_a64_leaf_wpreds(code, preds, al_tail(js), fp, cur, sar_p, w, zin, seen, fuel);
      }
    );
  }
}

/// MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
/// just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
/// the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
/// and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
/// bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
/// operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
[[nodiscard]] AlVal xa_be_a64_leaf_zwalk(auto code, auto preds, auto p, auto r, auto zin, auto seen, auto fuel) {
  if ((p < int64_t{0}) || (fuel <= int64_t{0}) || (!al_truthy(xa_be_a64_leaf_gpr_p(r)))) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto prev = al_if(al_has(seen, l), [&]() { return al_get(seen, l); }, [&]() { return nullptr; });
      const auto fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64");
      if (al_truthy(al_member(r, prev))) {
        return true;
      } else if (p == int64_t{0}) {
        return al_and((!(al_has(preds, l))), [&]() -> AlVal { return xa_be_x64_leaf_in_p(r, zin); });
      } else if ((!(al_has(preds, l))) && (fp < int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_a64_leaf_zpreds(
          code,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          fp,
          r,
          zin,
          al_put(seen, l, al_cons(r, prev)),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (!(al_truthy(xa_be_a64_leaf_writes_p(ins, r)))) {
      return xa_be_a64_leaf_zwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        r,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (!(al_equal(al_nth(int64_t{1}, ins), r))) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_zdef(
        code,
        preds,
        p,
        ins,
        op,
        r,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1}),
        al_shr(fuel, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_zpreds(auto code, auto preds, auto js, auto fp, auto r, auto zin, auto seen, auto fuel) {
  if (al_is_null(js)) {
    return al_or(
      (fp < int64_t{0}),
      [&]() -> AlVal {
        return xa_be_a64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel);
      }
    );
  } else {
    return al_and(
      xa_be_a64_leaf_zwalk(code, preds, al_head(js), r, zin, seen, fuel),
      [&]() -> AlVal {
        return xa_be_a64_leaf_zpreds(code, preds, al_tail(js), fp, r, zin, seen, fuel);
      }
    );
  }
}

/// Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
/// the fuel h between its two operand walks.
[[nodiscard]] AlVal xa_be_a64_leaf_zdef(auto code, auto preds, auto p, auto ins, auto op, auto r, auto zin, auto seen, auto f1, auto h) {
  const auto a = al_nth(int64_t{2}, ins);
  const auto b = al_nth(int64_t{3}, ins);
  const auto q = al_fx_sub(p, int64_t{1});
  if (al_eq(op, al_sym("mov-rr"))) {
    return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      al_sym("movz"),
      al_sym("movn"),
      al_sym("movk"),
      al_sym("orr-bm"),
      al_sym("orr-bm0")
    )
  ))) {
    const auto v = xa_be_a64_leaf_imm_word(code, p, r, nullptr);
    return (al_is_int(v) && (al_mod(v, int64_t{8}) == int64_t{0}));
  } else if (al_eq(op, al_sym("ubfm"))) {
    return al_and(
      al_is_int(b),
      [&]() -> AlVal {
        return al_and(
          al_is_int(al_nth(int64_t{4}, ins)),
          [&]() -> AlVal {
            return al_and(
              (b == (al_fx_add(al_nth(int64_t{4}, ins), int64_t{1}) & int64_t{63})),
              [&]() -> AlVal {
                return al_or(
                  (al_fx_sub(int64_t{63}, al_nth(int64_t{4}, ins)) >= int64_t{3}),
                  [&]() -> AlVal {
                    return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_eq(op, al_sym("neg-r"))) {
    return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("and-bm"), al_sym("and-bm0"))))) {
    const auto v = xa_be_a64_leaf_bm_word(
      (al_eq(op, al_sym("and-bm")) ? int64_t{1} : int64_t{0}),
      b,
      al_nth(int64_t{4}, ins)
    );
    return al_or(
      (al_is_int(v) && (al_mod(v, int64_t{8}) == int64_t{0})),
      [&]() -> AlVal {
        return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("add-i"), al_sym("sub-i"))))) {
    return al_and(
      al_is_int(b),
      [&]() -> AlVal {
        return al_and(
          (al_mod(b, int64_t{8}) == int64_t{0}),
          [&]() -> AlVal {
            return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("add-i12"), al_sym("sub-i12"))))) {
    return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(al_sym("and-r"), al_sym("mul"))))) {
    return al_or(
      xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h),
      [&]() -> AlVal {
        return xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("add-r"), al_sym("sub-r"), al_sym("orr-r"), al_sym("eor-r"))
  ))) {
    return al_and(
      xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h),
      [&]() -> AlVal {
        return xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h);
      }
    );
  } else if (al_eq(op, al_sym("csel"))) {
    return al_and(
      al_or(
        al_equal(a, int64_t{31}),
        [&]() -> AlVal {
          return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h);
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_equal(b, int64_t{31}),
          [&]() -> AlVal {
            return xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(al_sym("add-r-lsl"), al_sym("sub-r-lsl"), al_sym("orr-r-lsl"), al_sym("eor-r-lsl"))
  ))) {
    return al_and(
      al_is_int(al_nth(int64_t{4}, ins)),
      [&]() -> AlVal {
        return al_and(
          xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h),
          [&]() -> AlVal {
            return al_or(
              (al_nth(int64_t{4}, ins) >= int64_t{3}),
              [&]() -> AlVal {
                return xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h);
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

/// Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
/// of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
/// word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
/// point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
/// the entry fails.
[[nodiscard]] AlVal xa_be_a64_leaf_bind_p(auto code, auto preds, auto p, auto r, auto loc) {
  return al_and(
    al_is_pair(loc),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_in_p(al_head(loc), sexp(al_sym("imm"), al_sym("gpr"))),
        [&]() -> AlVal {
          return al_and(
            al_is_int(al_tail(loc)),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_leaf_gpr_p(r),
                [&]() -> AlVal {
                  return xa_be_a64_leaf_bwalk(code, preds, p, r, loc, nullptr, AlMap{}, int64_t{512});
                }
              );
            }
          );
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_a64_leaf_bwalk(auto code, auto preds, auto p, auto cur, auto loc, auto dirty, auto seen, auto fuel) {
  if (al_eq(al_head(loc), al_sym("gpr")) && al_equal(cur, al_tail(loc)) && (!al_truthy(dirty))) {
    return true;
  } else if ((p < int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64");
      if (al_has(seen, l) || (p == int64_t{0}) || ((!(al_has(preds, l))) && (fp < int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_leaf_bpreds(
          code,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          fp,
          cur,
          loc,
          dirty,
          al_put(seen, l, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((!al_truthy(dirty)) &&
      al_eq(al_head(loc), al_sym("gpr")) &&
      al_equal(ins, al_list(al_sym("mov-rr"), al_tail(loc), cur))) {
      return true;
    } else if (!(al_truthy(xa_be_a64_leaf_writes_p(ins, cur)))) {
      return xa_be_a64_leaf_bwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        cur,
        loc,
        al_or(
          dirty,
          [&]() -> AlVal {
            return al_and(
              al_eq(al_head(loc), al_sym("gpr")),
              [&]() -> AlVal {
                return xa_be_a64_leaf_writes_p(ins, al_tail(loc));
              }
            );
          }
        ),
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_eq(op, al_sym("mov-rr")) && al_truthy(xa_be_a64_leaf_gpr_p(al_nth(int64_t{2}, ins)))) {
      return xa_be_a64_leaf_bwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{2}, ins),
        loc,
        dirty,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_eq(al_head(loc), al_sym("imm")) &&
      al_truthy(xa_be_x64_leaf_in_p(
        op,
        sexp(
          al_sym("movz"),
          al_sym("movn"),
          al_sym("movk"),
          al_sym("orr-bm"),
          al_sym("orr-bm0")
        )
      ))) {
      const auto v = xa_be_a64_leaf_imm_word(code, p, cur, nullptr);
      return (al_is_int(v) && (v == al_tail(loc)));
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_a64_leaf_bpreds(auto code, auto preds, auto js, auto fp, auto cur, auto loc, auto dirty, auto seen, auto fuel) {
  if (al_is_null(js)) {
    return al_or(
      (fp < int64_t{0}),
      [&]() -> AlVal {
        return xa_be_a64_leaf_bwalk(code, preds, fp, cur, loc, dirty, seen, fuel);
      }
    );
  } else {
    return al_and(
      xa_be_a64_leaf_bwalk(code, preds, al_head(js), cur, loc, dirty, seen, fuel),
      [&]() -> AlVal {
        return xa_be_a64_leaf_bpreds(code, preds, al_tail(js), fp, cur, loc, dirty, seen, fuel);
      }
    );
  }
}

/// Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
/// (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
/// `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
/// and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
/// that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
[[nodiscard]] AlVal xa_be_a64_leaf_div_ok_p(auto body, auto wits, auto zin) {
  const auto code = xa_air_list_to_vec(body);
  return xa_be_a64_leaf_div_scan(
    code,
    xa_be_leaf_mir_preds(code, int64_t{0}, "aarch64", AlMap{}),
    int64_t{0},
    wits,
    zin,
    AlMap{}
  );
}

[[nodiscard]] AlVal xa_be_a64_leaf_div_scan(auto code, auto preds, auto i, auto wits, auto zin, auto done) {
  if (i >= al_len(code)) {
    return true;
  } else {
    const auto ins = al_vec_ref(code, i);
    if (al_eq(al_head(ins), al_sym("udiv32"))) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(ins), sexp(al_sym("sdiv"), al_sym("udiv"))))) {
      const auto tag = al_if((xa_list_len(ins) == int64_t{5}), [&]() { return al_nth(int64_t{4}, ins); }, [&]() { return nullptr; });
      const auto nm = al_if(al_truthy(xa_be_leaf_div_tag_p(tag)), [&]() { return al_nth(int64_t{1}, tag); }, [&]() { return nullptr; });
      const auto w = al_if((al_truthy(nm) && (!(al_has(done, nm)))), [&]() { return xa_be_leaf_wit_of(wits, nm); }, [&]() { return nullptr; });
      return al_and(
        w,
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_leaf_gpr_p(al_nth(int64_t{2}, ins)),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_leaf_gpr_p(al_nth(int64_t{3}, ins)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_leaf_bind_p(
                      code,
                      preds,
                      al_fx_sub(i, int64_t{1}),
                      al_nth(int64_t{2}, ins),
                      al_nth(int64_t{2}, tag)
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_leaf_bind_p(
                          code,
                          preds,
                          al_fx_sub(i, int64_t{1}),
                          al_nth(int64_t{3}, ins),
                          al_nth(int64_t{3}, tag)
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_leaf_wwalk(
                              code,
                              preds,
                              al_fx_sub(i, int64_t{1}),
                              al_nth(int64_t{3}, ins),
                              nullptr,
                              w,
                              zin,
                              AlMap{},
                              int64_t{512}
                            ),
                            [&]() -> AlVal {
                              return xa_be_a64_leaf_div_scan(
                                code,
                                preds,
                                al_fx_add(i, int64_t{1}),
                                wits,
                                zin,
                                al_put(done, nm, true)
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
    } else {
      return xa_be_a64_leaf_div_scan(code, preds, al_fx_add(i, int64_t{1}), wits, zin, done);
    }
  }
}

/// Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order.
[[nodiscard]] AlVal xa_be_a64_leaf_arg_regs(auto params, auto gi, auto fi, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else if (al_equal(xa_be_x64_param_fty(al_head(params)), "f64")) {
    return xa_be_a64_leaf_arg_regs(
      al_tail(params),
      gi,
      al_fx_add(fi, int64_t{1}),
      al_cons(al_cons(al_sym("f"), fi), acc)
    );
  } else {
    return xa_be_a64_leaf_arg_regs(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      fi,
      al_cons(al_cons(al_sym("g"), gi), acc)
    );
  }
}

/// Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
/// register paired with xzr (MIR register 31).
[[nodiscard]] AlVal xa_be_a64_leaf_cs_pairs(auto cs, auto store_p, auto off, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    const auto r2 = al_if(al_is_pair(al_tail(cs)), [&]() { return al_head(al_tail(cs)); }, [&]() { return int64_t{31}; });
    return xa_be_a64_leaf_cs_pairs(
      al_if(al_is_pair(al_tail(cs)), [&]() { return al_tail(al_tail(cs)); }, [&]() { return nullptr; }),
      store_p,
      al_fx_sub(off, int64_t{16}),
      al_cons(al_list(
        (al_truthy(store_p) ? al_sym("stp-off") : al_sym("ldp-off")),
        al_head(cs),
        r2,
        int64_t{29},
        al_div(al_fx_sub(off, int64_t{16}), int64_t{8})
      ), acc)
    );
  }
}

/// Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off].
[[nodiscard]] AlVal xa_be_a64_leaf_slot_moves(auto saves, auto store_p, auto acc) {
  if (al_is_null(saves)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(saves);
    const auto g_p = al_eq(al_nth(int64_t{0}, s), al_sym("g"));
    return xa_be_a64_leaf_slot_moves(
      al_tail(saves),
      store_p,
      al_cons(al_list(
        [&]() -> AlVal {
          if (al_truthy(store_p) && al_truthy(g_p)) {
            return al_sym("stur-x");
          } else if (al_truthy(store_p)) {
            return al_sym("stur-d");
          } else if (al_truthy(g_p)) {
            return al_sym("ldur-x");
          } else {
            return al_sym("ldur-d");
          }
        }(),
        al_nth(int64_t{1}, s),
        int64_t{29},
        al_nth(int64_t{2}, s)
      ), acc)
    );
  }
}

/// Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
/// and the Tier-2 raw arguments above the new sp.
[[nodiscard]] AlVal xa_be_a64_leaf_prologue(auto d) {
  const auto n = xa_be_leaf_desc_n(d);
  return xa_append_fast(
    [&]() -> AlVal {
      if (n > int64_t{0}) {
        return al_list(
          al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, n)
        );
      } else {
        return al_list(
          al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31})
        );
      }
    }(),
    xa_append_fast(
      xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), true, int64_t{0}, nullptr),
      al_if(al_truthy(xa_be_leaf_desc_raw_p(d)), [&]() { return xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), true, nullptr); }, [&]() { return nullptr; })
    )
  );
}

/// Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`.
[[nodiscard]] AlVal xa_be_a64_leaf_epilogue(auto d, auto tail) {
  return xa_append_fast(
    xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), nullptr, int64_t{0}, nullptr),
    al_list(
      al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      tail
    )
  );
}

/// Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`.
[[nodiscard]] AlVal xa_be_a64_leaf_bail_stub(auto d, auto c_sym) {
  return al_cons(al_list(al_sym("lbl"), xa_be_leaf_bail_lbl(c_sym)), xa_append_fast(
    xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), nullptr, nullptr),
    xa_be_a64_leaf_epilogue(d, al_list(al_sym("b"), xa_be_leaf_slow_lbl(c_sym)))
  ));
}

/// Replace every `ret` of a framed clone body with the epilogue.
[[nodiscard]] AlVal xa_be_a64_leaf_frame_rets(auto body, auto d, auto acc) {
  if (al_is_null(body)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_desc_framed_p(d)) && al_equal(al_head(body), al_list(al_sym("ret")))) {
    return xa_be_a64_leaf_frame_rets(
      al_tail(body),
      d,
      xa_rev_prepend(xa_be_a64_leaf_epilogue(d, al_list(al_sym("ret"))), acc)
    );
  } else {
    return xa_be_a64_leaf_frame_rets(al_tail(body), d, al_cons(al_head(body), acc));
  }
}

/// The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub).
[[nodiscard]] AlVal xa_be_a64_leaf_fast_body(auto c_sym, auto body, auto d, auto tier, auto pack) {
  return al_cons(al_list(al_sym("lbl"), xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(
    al_if(al_truthy(xa_be_leaf_desc_framed_p(d)), [&]() { return xa_be_a64_leaf_prologue(d); }, [&]() { return nullptr; }),
    xa_append_fast(
      pack,
      xa_append_fast(
        xa_be_a64_leaf_frame_rets(body, d, nullptr),
        al_if((tier == int64_t{2}), [&]() { return xa_be_a64_leaf_bail_stub(d, c_sym); }, [&]() { return nullptr; })
      )
    )
  ));
}

/// Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
/// epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
[[nodiscard]] AlVal xa_be_a64_leaf_final_ok_p(auto fast, auto d, auto tier, auto c_sym) {
  const auto code = xa_air_list_to_vec(fast);
  const auto lbls = xa_be_leaf_mir_labels(code, int64_t{0}, al_sym("lbl"), AlMap{});
  const auto slow = xa_be_leaf_slow_lbl(c_sym);
  const auto epi_n = al_fx_add(al_shr(al_fx_add(xa_list_len(xa_be_leaf_desc_cs(d)), int64_t{1}), int64_t{1}), int64_t{2});
  return al_and(
    al_equal(al_at_c<0>(code), al_list(al_sym("lbl"), xa_be_leaf_fast_lbl(c_sym))),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_mir_cap_ok_p(fast, int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_prefix_eq_p(
              code,
              int64_t{1},
              al_if(al_truthy(xa_be_leaf_desc_framed_p(d)), [&]() { return xa_be_a64_leaf_prologue(d); }, [&]() { return nullptr; })
            ),
            [&]() -> AlVal {
              return al_and(
                ((tier == int64_t{2}) ? al_has(lbls, xa_be_leaf_bail_lbl(c_sym)) : (!(al_has(lbls, xa_be_leaf_bail_lbl(c_sym))))),
                [&]() -> AlVal {
                  return xa_be_a64_leaf_final_scan(code, int64_t{0}, lbls, d, epi_n, slow);
                }
              );
            }
          );
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_a64_leaf_final_scan(auto code, auto i, auto lbls, auto d, auto epi_n, auto slow) {
  if (i >= al_len(code)) {
    return true;
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto l = xa_be_leaf_mir_br_lbl(ins, "aarch64");
    const auto tail_p = (al_eq(al_head(ins), al_sym("ret")) ||
      (al_eq(al_head(ins), al_sym("b")) && al_equal(l, slow)));
    return al_and(
      (al_is_null(l) ||
        al_has(lbls, l) ||
        (al_equal(l, slow) && al_eq(al_head(ins), al_sym("b")))),
      [&]() -> AlVal {
        return al_and(
          [&]() -> AlVal {
            if (al_truthy(xa_be_leaf_desc_framed_p(d)) && al_truthy(tail_p)) {
              return al_and(
                (i >= epi_n),
                [&]() -> AlVal {
                  return xa_be_leaf_prefix_eq_p(code, al_fx_sub(i, epi_n), xa_be_a64_leaf_epilogue(d, ins));
                }
              );
            } else {
              return (!(al_eq(al_head(ins), al_sym("b")) && al_equal(l, slow)));
            }
          }(),
          [&]() -> AlVal {
            return xa_be_a64_leaf_final_scan(code, al_fx_add(i, int64_t{1}), lbls, d, epi_n, slow);
          }
        );
      }
    );
  }
}

/// Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
/// returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
[[nodiscard]] AlVal xa_be_a64_leaf_cabi_split(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto reg_pairs, auto stk_loads) {
  if (al_is_null(params) || al_is_null(cls_list) || al_is_null(tags)) {
    return al_list(al_reverse(reg_pairs), al_reverse(stk_loads));
  } else {
    const auto p = al_head(params);
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    const auto sz = al_nth(int64_t{3}, e);
    const auto vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p));
    const auto vid = al_if(al_is_null(vh), [&]() { return int64_t{-1}; }, [&]() { return vh; });
    const auto loc = al_if(((vid >= int64_t{0}) && al_has(live_m, vid)), [&]() { return xa_be_a64_ra_loc(loc_map, vid); }, [&]() { return nullptr; });
    if (al_equal(cls, "gpr")) {
      return xa_be_a64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(slot, sexp("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"))), reg_pairs); }),
        stk_loads
      );
    } else if (al_equal(cls, "fpr")) {
      return xa_be_a64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(slot, sexp("d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"))), reg_pairs); }),
        stk_loads
      );
    } else if (al_equal(cls, "stack")) {
      return xa_be_a64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        reg_pairs,
        al_if(al_is_null(loc), [&]() { return stk_loads; }, [&]() { return al_cons(al_list(slot, sz, tg, loc), stk_loads); })
      );
    } else {
      throw std::runtime_error(al_str(al_cat("A64 leaf-c-abi: unexpected arg class: ", al_str(cls))));
    }
  }
}

/// Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8).
[[nodiscard]] AlVal xa_be_a64_leaf_cabi_load_stk(auto stk_loads, auto fr, auto st) {
  if (al_is_null(stk_loads)) {
    return st;
  } else {
    const auto it = al_head(stk_loads);
    const auto slot = al_nth(int64_t{0}, it);
    const auto tg = al_nth(int64_t{2}, it);
    const auto xloc = xa_be_a64_resolve_loc(al_nth(int64_t{3}, it), fr);
    const auto disp = al_fx_add(int64_t{16}, slot);
    const auto gpr_p = al_eq(al_head(xloc), al_sym("gpr"));
    const auto fpr_p = al_eq(al_head(xloc), al_sym("fpr"));
    const auto r = al_if(al_truthy(gpr_p), [&]() { return al_tail(xloc); }, [&]() { return int64_t{16}; });
    const auto st1 = [&]() -> AlVal {
      if (al_equal(tg, "raw-f64")) {
        if (al_truthy(fpr_p)) {
          return xa_be_a64_emit(al_list(al_sym("ldr-d"), al_tail(xloc), int64_t{29}, disp), st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{29}, disp), _x_th_1);
          return xa_be_a64_store_gpr(xloc, int64_t{16}, _x_th_2);
        }
      } else if (al_equal(tg, "raw-i32")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldrsw-x"), r, int64_t{29}, disp), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("ubfm"), r, r, int64_t{61}, int64_t{60}), _x_th_2);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_a64_store_gpr(xloc, int64_t{16}, s0);
        }
      } else if (al_equal(tg, "raw-u32")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-w"), r, int64_t{29}, disp), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("ubfm"), r, r, int64_t{61}, int64_t{60}), _x_th_2);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_a64_store_gpr(xloc, int64_t{16}, s0);
        }
      } else if (al_equal(tg, "raw-bool")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-b"), r, int64_t{29}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("tst-bm"), r, int64_t{0}, int64_t{7}), _x_th_2);
          return xa_be_a64_emit(al_list(al_sym("cset"), r, "ne"), _x_th_3);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_a64_store_gpr(xloc, int64_t{16}, s0);
        }
      } else if (al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) {
        const auto s0 = xa_be_a64_emit(al_list(al_sym("ldr-x"), r, int64_t{29}, disp), st);
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_a64_store_gpr(xloc, int64_t{16}, s0);
        }
      } else {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-x"), r, int64_t{29}, disp), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("ubfm"), r, r, int64_t{61}, int64_t{60}), _x_th_2);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_a64_store_gpr(xloc, int64_t{16}, s0);
        }
      }
    }();
    return xa_be_a64_leaf_cabi_load_stk(al_tail(stk_loads), fr, st1);
  }
}

/// Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads.
[[nodiscard]] AlVal xa_be_a64_emit_entry_params_leaf_c_abi(auto air_fn, [[maybe_unused]] auto ra_res, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto target, auto clo_self_vids, auto plan, auto st) {
  const auto params = xa_air_fn_params(air_fn);
  const auto live_m = xa_be_a64_fr_live_m(fr);
  const auto sp = xa_be_a64_leaf_cabi_split(
    params,
    al_at_c<1>(plan),
    al_at_c<2>(plan),
    loc_map,
    vmap,
    live_m,
    nullptr,
    nullptr
  );
  const auto reg_pairs = xa_append_fast(
    al_nth(int64_t{0}, sp),
    xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, nullptr)
  );
  const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("A64 leaf-c-abi parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_a64_leaf_cabi_load_stk(al_nth(int64_t{1}, sp), fr, _x_th_2);
  }
}

/// Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
/// (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
[[nodiscard]] AlVal xa_be_a64_leaf_param_homes(auto air_fn, auto plan, auto loc_map, auto vmap, auto fr) {
  return xa_be_a64_leaf_param_homes_loop(
    xa_air_fn_params(air_fn),
    al_at_c<1>(plan),
    al_at_c<2>(plan),
    loc_map,
    vmap,
    xa_be_a64_fr_live_m(fr),
    fr,
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_a64_leaf_param_homes_loop(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto fr, auto acc) {
  if (al_is_null(params) || al_is_null(cls_list) || al_is_null(tags)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    if (!(al_equal(al_nth(int64_t{1}, e), "stack"))) {
      return xa_be_a64_leaf_param_homes_loop(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        fr,
        acc
      );
    } else {
      const auto vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(al_head(params)));
      const auto vid = al_if(al_is_null(vh), [&]() { return int64_t{-1}; }, [&]() { return vh; });
      const auto loc = al_if(((vid >= int64_t{0}) && al_has(live_m, vid)), [&]() { return xa_be_a64_ra_loc(loc_map, vid); }, [&]() { return nullptr; });
      const auto xloc = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_be_a64_resolve_loc(loc, fr); });
      const auto home = [&]() -> AlVal {
        if (al_is_null(xloc)) {
          return al_sym("dead");
        } else if (al_eq(al_head(xloc), al_sym("mem"))) {
          return al_cons(al_sym("mem"), al_tail(xloc));
        } else if (al_eq(al_head(xloc), al_sym("gpr"))) {
          return al_cons(al_sym("gpr"), al_tail(xloc));
        } else if (al_eq(al_head(xloc), al_sym("fpr"))) {
          return al_cons(al_sym("fpr"), al_tail(xloc));
        } else {
          return al_sym("bad");
        }
      }();
      return xa_be_a64_leaf_param_homes_loop(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        fr,
        al_cons(al_list(al_fx_add(int64_t{16}, al_nth(int64_t{2}, e)), tg, al_nth(int64_t{3}, e), home), acc)
      );
    }
  }
}

/// Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`).
[[nodiscard]] AlVal xa_be_a64_leaf_arg_regs_cls(auto cls_list, auto acc) {
  if (al_is_null(cls_list)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(cls_list);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    return xa_be_a64_leaf_arg_regs_cls(
      al_tail(cls_list),
      [&]() -> AlVal {
        if (al_equal(cls, "gpr")) {
          return al_cons(al_cons(al_sym("g"), slot), acc);
        } else if (al_equal(cls, "fpr")) {
          return al_cons(al_cons(al_sym("f"), slot), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`).
[[nodiscard]] AlVal xa_be_a64_leaf_fix_regs_cls(auto cls_list, auto tags, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    return xa_be_a64_leaf_fix_regs_cls(
      al_tail(cls_list),
      al_tail(tags),
      [&]() -> AlVal {
        if (al_equal(al_nth(int64_t{1}, e), "gpr") &&
          al_truthy(al_member(tg, sexp("tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32")))) {
          return al_cons(al_nth(int64_t{2}, e), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
/// reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
[[nodiscard]] AlVal xa_be_a64_leaf_check_cls(auto cls_list, auto tags, auto slow, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    const auto tg = al_head(tags);
    const auto a1 = [&]() -> AlVal {
      if (al_equal(cls, "gpr")) {
        if (al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sbfm"), int64_t{9}, slot, int64_t{0}, int64_t{60}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cmp-r"), slot, int64_t{9}), _x_th_2);
          return al_cons(al_list(al_sym("bcond"), "ne", slow), _x_th_3);
        } else if (al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr") ||
          al_equal(tg, "raw-ptr56")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
            al_sym("ubfm"),
            int64_t{9},
            slot,
            (al_equal(tg, "tagged-60-unsigned") ? int64_t{60} : int64_t{56}),
            int64_t{63}
          ), _x_th_1);
          return al_cons(al_list(al_sym("cbnz"), int64_t{9}, slow), _x_th_2);
        } else {
          return acc;
        }
      } else if (al_equal(cls, "stack")) {
        if (al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{31}, slot), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("sbfm"), int64_t{10}, int64_t{9}, int64_t{0}, int64_t{60}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cmp-r"), int64_t{9}, int64_t{10}), _x_th_3);
          return al_cons(al_list(al_sym("bcond"), "ne", slow), _x_th_4);
        } else if (al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr") ||
          al_equal(tg, "raw-ptr56")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{31}, slot), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
            al_sym("ubfm"),
            int64_t{9},
            int64_t{9},
            (al_equal(tg, "tagged-60-unsigned") ? int64_t{60} : int64_t{56}),
            int64_t{63}
          ), _x_th_2);
          return al_cons(al_list(al_sym("cbnz"), int64_t{9}, slow), _x_th_3);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xa_be_a64_leaf_check_cls(al_tail(cls_list), al_tail(tags), slow, a1);
  }
}

/// Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched).
[[nodiscard]] AlVal xa_be_a64_leaf_tag_cls(auto cls_list, auto tags, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    const auto a1 = [&]() -> AlVal {
      if (!(al_equal(al_nth(int64_t{1}, e), "gpr"))) {
        return acc;
      } else {
        const auto i = al_nth(int64_t{2}, e);
        if (al_equal(tg, "tagged-61-signed") ||
          al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr")) {
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{60}), acc);
        } else if (al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) {
          return acc;
        } else if (al_equal(tg, "raw-i32")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sbfm"), i, i, int64_t{0}, int64_t{31}), _x_th_1);
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{60}), _x_th_2);
        } else if (al_equal(tg, "raw-u32")) {
          return al_cons(al_list(al_sym("ubfm"), i, i, int64_t{61}, int64_t{31}), acc);
        } else if (al_equal(tg, "raw-bool")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("tst-bm"), i, int64_t{0}, int64_t{7}), _x_th_1);
          return al_cons(al_list(al_sym("cset"), i, "ne"), _x_th_2);
        } else {
          return acc;
        }
      }
    }();
    return xa_be_a64_leaf_tag_cls(al_tail(cls_list), al_tail(tags), a1);
  }
}

/// Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used).
[[nodiscard]] AlVal xa_be_a64_leaf_ra_tgt_cs() {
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
      "x15",
      "x19",
      "x20",
      "x21",
      "x22",
      "x23",
      "x24",
      "x25",
      "x26",
      "x27"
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

/// Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_u_compile_plan(auto lfn, auto flbl, auto c_sym, auto ra_tgt, auto plan) {
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
    xa_be_leaf_nojt_fn(lfn, true),
    fm,
    xa_be_leaf_ctx_data_map(c_sym, plan),
    xa_cmod_new(),
    nullptr,
    true,
    ra_tgt,
    AlMap{},
    nullptr
  );
  if (al_truthy(xa_air_err_p(cr)) ||
    (!(al_is_null(xa_cmod_xcmdata(al_nth(int64_t{1}, al_tail(cr))))))) {
    return nullptr;
  } else {
    const auto meta = al_nth(int64_t{2}, al_tail(cr));
    const auto homes = al_if((al_is_pair(meta) && (xa_list_len(meta) > int64_t{4})), [&]() { return al_nth(int64_t{4}, meta); }, [&]() { return nullptr; });
    return al_cons(al_nth(int64_t{0}, al_tail(cr)), homes);
  }
}

/// Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
/// classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
/// Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_u_clone_checked_ex(auto ir_h, auto flbl, auto c_sym, auto fixr, auto ngpr, auto nfpr, auto ret_ty, auto cs_p, auto mem_p, auto spill_p, auto wits) {
  const auto ir = al_if(al_is_pair(ir_h), [&]() { return al_head(ir_h); }, [&]() { return nullptr; });
  const auto homes = al_if(al_is_pair(ir_h), [&]() { return al_tail(ir_h); }, [&]() { return nullptr; });
  const auto r = [&]() -> AlVal {
    if (al_is_null(ir)) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_clone_u_ex(
        ir,
        flbl,
        c_sym,
        fixr,
        ngpr,
        nfpr,
        ret_ty,
        cs_p,
        mem_p,
        spill_p,
        homes
      );
    }
  }();
  const auto div_ok = al_and(
    (!al_is_null(r)),
    [&]() -> AlVal {
      return xa_be_a64_leaf_div_ok_p(al_at_c<0>(r), wits, fixr);
    }
  );
  if (al_truthy(div_ok) &&
    (al_is_pair(homes) ||
      (al_at_c<1>(r) == int64_t{1}) ||
      al_truthy(xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(al_at_c<0>(r)),
        "aarch64",
        xa_be_leaf_bail_lbl(c_sym),
        nullptr,
        int64_t{-256},
        int64_t{0},
        nullptr,
        true
      )))) {
    return std::vector<AlVal>{
      xa_be_leaf_strip_div_tags(al_at_c<0>(r), nullptr),
      al_at_c<1>(r),
      al_at_c<2>(r),
      al_at_c<3>(r),
      al_at_c<4>(r),
      homes,
      true,
    };
  } else {
    return nullptr;
  }
}

/// Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
/// signatures up to 16 total parameters via `xa-be-a64-classify-args`.
[[nodiscard]] AlVal xa_be_a64_leaf_u_sig_p(auto ps, auto rt) {
  return al_and(
    xa_be_x64_leaf_in_p(rt, sexp("i64", "int", "u64", "i32", "u32", "bool", "void", "f64")),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_c_params_ok_p(ps),
        [&]() -> AlVal {
          return al_or(
            xa_be_a64_leaf_sig_ok_2(ps, "i64", int64_t{0}, int64_t{0}),
            [&]() -> AlVal {
              return (xa_list_len(ps) <= int64_t{16});
            }
          );
        }
      );
    }
  );
}

/// Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil.
[[nodiscard]] AlVal xa_be_a64_leaf_u_try_td(auto d, auto flbl, auto idx, auto td) {
  const auto r = xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, true);
  if (al_is_null(al_head(r)) && al_truthy(al_tail(r))) {
    return al_head(xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, nullptr));
  } else {
    return al_head(r);
  }
}

/// One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
/// when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
/// such a clone is retried without the untagging passes.
[[nodiscard]] AlVal xa_be_a64_leaf_u_try_td_opt(auto d, auto flbl, auto idx, auto td, auto untag_p) {
  const auto hit = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(idx, flbl); });
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto ps = xa_ffi_exp_params(d);
  const auto rt = al_str(xa_ffi_exp_ret(d));
  const auto ok = al_and(
    al_is_pair(hit),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_leaf_u_sig_p(ps, rt),
        [&]() -> AlVal {
          return al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))));
        }
      );
    }
  );
  const auto cls_list = al_if(al_truthy(ok), [&]() { return xa_be_a64_classify_args(ps, td, int64_t{0}); }, [&]() { return nullptr; });
  const auto has_stk_p = al_and(ok, [&]() -> AlVal { return xa_be_leaf_cls_has_stack_p(cls_list); });
  const auto u = [&]() -> AlVal {
    if (al_truthy(ok) && ((!al_truthy(has_stk_p)) || (xa_list_len(ps) <= int64_t{16}))) {
      return xa_be_leaf_unbox_air_wits_mod_data_opt(
        al_head(hit),
        al_if(al_truthy(xa_be_leaf_fn_has_calls_p(al_head(hit))), [&]() { return xa_be_leaf_idx_fn_map(idx); }, [&]() { return nullptr; }),
        ps,
        rt,
        xa_be_leaf_idx_mod_data(idx),
        untag_p
      );
    } else {
      return nullptr;
    }
  }();
  return al_cons([&]() -> AlVal {
    if (al_is_null(u)) {
      return nullptr;
    } else {
      const auto lfn = al_nth(int64_t{0}, u);
      const auto tags = al_nth(int64_t{1}, u);
      const auto wits = al_nth(int64_t{2}, u);
      const auto fplan = std::vector<AlVal>{
        al_sym("leaf-c-abi"),
        cls_list,
        tags,
        al_if(al_is_null(td), [&]() { return xa_tgt_lookup("aarch64-linux"); }, [&]() { return td; }),
      };
      const auto plan = al_if(al_truthy(has_stk_p), [&]() { return fplan; }, [&]() { return nullptr; });
      const auto eps = xa_be_leaf_entry_params(ps, tags);
      const auto fixr = al_if(al_truthy(has_stk_p), [&]() { return xa_be_a64_leaf_fix_regs_cls(cls_list, tags, nullptr); }, [&]() { return xa_be_a64_leaf_fix_regs(eps, int64_t{0}, nullptr); });
      const auto rc = al_if(al_truthy(has_stk_p), [&]() { return xa_be_leaf_cls_reg_counts(cls_list, int64_t{0}, int64_t{0}); }, [&]() { return xa_be_leaf_count_regs(ps, int64_t{0}, int64_t{0}); });
      const auto rty = xa_be_leaf_clone_ret_ty(lfn);
      const auto mem_p = xa_be_leaf_mem_ok_p(lfn, tags);
      const auto r0 = xa_be_a64_leaf_u_clone_checked_ex(
        xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), plan),
        flbl,
        c_sym,
        fixr,
        al_head(rc),
        al_tail(rc),
        rty,
        nullptr,
        mem_p,
        nullptr,
        wits
      );
      const auto r1 = [&]() -> AlVal {
        if (al_is_null(r0)) {
          return xa_be_a64_leaf_u_clone_checked_ex(
            xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt_cs(), fplan),
            flbl,
            c_sym,
            fixr,
            al_head(rc),
            al_tail(rc),
            rty,
            true,
            mem_p,
            true,
            wits
          );
        } else {
          return r0;
        }
      }();
      const auto r = [&]() -> AlVal {
        if (al_is_null(r1)) {
          return xa_be_a64_leaf_u_clone_checked_ex(
            xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), fplan),
            flbl,
            c_sym,
            fixr,
            al_head(rc),
            al_tail(rc),
            rty,
            nullptr,
            mem_p,
            true,
            wits
          );
        } else {
          return r1;
        }
      }();
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_be_a64_leaf_u_assemble(
          c_sym,
          ps,
          r,
          tags,
          al_if(al_truthy(has_stk_p), [&]() { return cls_list; }, [&]() { return nullptr; })
        );
      }
    }
  }(), al_and(al_is_pair(u), [&]() -> AlVal { return al_nth(int64_t{3}, u); }));
}

/// Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream.
[[nodiscard]] AlVal xa_be_a64_leaf_u_assemble(auto c_sym, auto ps, auto r, auto tags, auto stk_cls) {
  const auto tier = al_at_c<1>(r);
  const auto raw_p = (tier == int64_t{2});
  const auto has_stk_p = (!al_is_null(stk_cls));
  const auto eps = xa_be_leaf_entry_params(ps, tags);
  const auto args = al_if(al_truthy(has_stk_p), [&]() { return xa_be_a64_leaf_arg_regs_cls(stk_cls, nullptr); }, [&]() { return xa_be_a64_leaf_arg_regs(ps, int64_t{0}, int64_t{0}, nullptr); });
  const auto cs = al_at_c<2>(r);
  const auto spill = al_at_c<3>(r);
  const auto h = al_at_c<4>(r);
  const auto desc = xa_be_a64_leaf_mk_desc_ex(cs, raw_p, args, spill, has_stk_p);
  const auto cs_bytes = al_fx_mul(int64_t{16}, al_shr(al_fx_add(xa_list_len(cs), int64_t{1}), int64_t{1}));
  const auto ns = xa_list_len(xa_be_leaf_desc_saves(desc));
  const auto delta = al_fx_sub(h, al_fx_add(cs_bytes, al_fx_mul(int64_t{8}, ns)));
  const auto body0 = al_at_c<0>(r);
  const auto body1 = al_if((spill > int64_t{0}), [&]() { return xa_be_a64_leaf_remap_spills(body0, delta, nullptr); }, [&]() { return body0; });
  const auto stk_desc = [&]() -> AlVal {
    if (al_truthy(has_stk_p)) {
      return xa_be_leaf_remap_stk_desc_body_ex(
        al_at_c<5>(r),
        delta,
        body0,
        "aarch64",
        int64_t{16},
        al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_bail_lbl(c_sym); }, [&]() { return nullptr; })
      );
    } else {
      return nullptr;
    }
  }();
  const auto flo = al_fx_sub(int64_t{0}, xa_be_leaf_desc_n(desc));
  const auto fhi = al_fx_sub(int64_t{0}, al_fx_add(cs_bytes, al_fx_mul(int64_t{8}, ns)));
  const auto div_ok = al_and((al_len(r) > int64_t{6}), [&]() -> AlVal { return al_at_c<6>(r); });
  const auto stk_ok = al_or(
    (!al_truthy(has_stk_p)),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_desc_framed_p(desc),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_stk_desc_matches_cls_p(stk_desc, stk_cls, tags),
            [&]() -> AlVal {
              return xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(body1),
                "aarch64",
                al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_bail_lbl(c_sym); }, [&]() { return nullptr; }),
                stk_desc,
                flo,
                fhi,
                nullptr,
                div_ok
              );
            }
          );
        }
      );
    }
  );
  const auto pack = [&]() -> AlVal {
    if (!al_truthy(raw_p)) {
      return nullptr;
    } else if (al_truthy(has_stk_p)) {
      return al_reverse(xa_be_a64_leaf_tag_cls(stk_cls, tags, nullptr));
    } else {
      return al_reverse(xa_be_a64_leaf_tag_args(eps, int64_t{0}, nullptr));
    }
  }();
  const auto fast = xa_be_a64_leaf_fast_body(c_sym, body1, desc, tier, pack);
  if (al_truthy(stk_ok) &&
    al_truthy(xa_be_leaf_desc_ok_p(desc, tier)) &&
    al_truthy(xa_be_a64_leaf_final_ok_p(fast, desc, tier, c_sym)) &&
    (al_fx_sub(int64_t{0}, xa_be_leaf_desc_n(desc)) >= int64_t{-256})) {
    return std::vector<AlVal>{al_sym("leaf-clone"), fast, desc, tier, tags, stk_cls};
  } else {
    return nullptr;
  }
}

/// Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
/// checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
/// and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
[[nodiscard]] AlVal xa_be_a64_leaf_emit_tramp3(auto c_sym, auto params0, auto cl, auto general) {
  const auto tags = al_at_c<4>(cl);
  const auto stk_cls = al_if((al_len(cl) > int64_t{5}), [&]() { return al_at_c<5>(cl); }, [&]() { return nullptr; });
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
  const auto chk = al_if((!al_is_null(stk_cls)), [&]() { return xa_be_a64_leaf_check_cls(stk_cls, tags, slow, guards); }, [&]() { return xa_be_a64_leaf_check_args(params, int64_t{0}, slow, guards); });
  const auto entry = [&]() -> AlVal {
    if (al_truthy(xa_be_leaf_desc_raw_p(al_at_c<2>(cl)))) {
      return chk;
    } else if (!al_is_null(stk_cls)) {
      return xa_be_a64_leaf_tag_cls(stk_cls, tags, chk);
    } else {
      return xa_be_a64_leaf_tag_args(params, int64_t{0}, chk);
    }
  }();
  return xa_rev_prepend(
    entry,
    xa_append_fast(al_at_c<1>(cl), al_cons(al_list(al_sym("lbl"), slow), al_tail(general)))
  );
}

/// Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
/// frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
// local
[[nodiscard]] AlVal xa_be_a64_leaf_zc_fast_body(auto c_sym, auto rt_zc_sym, auto nparams) {
  if (nparams <= int64_t{6}) {
    return al_list(
      al_list(al_sym("lbl"), xa_be_leaf_fast_lbl(c_sym)),
      al_list(al_sym("b"), rt_zc_sym)
    );
  } else {
    const auto d = xa_be_leaf_mk_desc("aarch64", "aapcs64", true, nullptr, nullptr, int64_t{96}, nullptr);
    return al_cons(al_list(al_sym("lbl"), xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(
      xa_be_a64_leaf_prologue(d),
      xa_append_fast(
        al_list(
          al_list(al_sym("stp-off"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{0}),
          al_list(al_sym("stp-off"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
          al_list(al_sym("stp-off"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{4}),
          al_list(al_sym("stp-off"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{6}),
          al_list(al_sym("ldp-off"), int64_t{9}, int64_t{10}, int64_t{29}, int64_t{2}),
          al_list(al_sym("ldp-off"), int64_t{11}, int64_t{12}, int64_t{29}, int64_t{4}),
          al_list(al_sym("stp-off"), int64_t{9}, int64_t{10}, int64_t{31}, int64_t{8}),
          al_list(al_sym("stp-off"), int64_t{11}, int64_t{12}, int64_t{31}, int64_t{10}),
          al_list(al_sym("mov-rr"), int64_t{0}, int64_t{31}),
          al_list(al_sym("bl"), rt_zc_sym)
        ),
        xa_be_a64_leaf_epilogue(d, al_list(al_sym("ret")))
      )
    ));
  }
}

/// Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
/// or keep `general` unchanged when `d` does not match.
// local
[[nodiscard]] AlVal xa_be_a64_leaf_zc_tramp_try(auto d, auto flbl, auto idx, auto general) {
  const auto m = xa_be_leaf_zc_crypto_match(d, flbl, idx);
  if (al_is_null(m)) {
    return general;
  } else {
    const auto c_sym = xa_ffi_exp_c_sym(d);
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
    const auto fast = xa_be_a64_leaf_zc_fast_body(c_sym, al_head(m), al_tail(m));
    return xa_rev_prepend(
      guards,
      xa_append_fast(fast, al_cons(al_list(al_sym("lbl"), slow), al_tail(general)))
    );
  }
}

/// Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots).
[[nodiscard]] AlVal xa_be_a64_leaf_tramp3_try_td(auto d, auto flbl, auto idx, auto general, auto td) {
  const auto ok = (al_is_pair(general) &&
    al_equal(al_head(general), al_list(al_sym("lbl"), xa_ffi_exp_c_sym(d))));
  const auto u = [&]() -> AlVal {
    if (al_is_pair(general) &&
      al_equal(al_head(general), al_list(al_sym("lbl"), xa_ffi_exp_c_sym(d)))) {
      return xa_be_a64_leaf_u_try_td(d, flbl, idx, td);
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(u)) {
    return xa_be_a64_leaf_emit_tramp3(xa_ffi_exp_c_sym(d), xa_ffi_exp_params(d), u, general);
  } else if (al_truthy(ok)) {
    return xa_be_a64_leaf_zc_tramp_try(d, flbl, idx, general);
  } else {
    return general;
  }
}

