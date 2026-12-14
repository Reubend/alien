// [Alien pure view (cpp) | 195 fns, 0 structs | 8 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] AlVal xa_fs_layout_to_gdefs(auto lay, auto acc);
[[nodiscard]] AlVal xa_fs_layout_to_szmap(auto lay, auto m);
[[nodiscard]] AlVal xa_fs_find_entry_loop(auto nm, auto lay);
[[nodiscard]] AlVal xa_fs_fst_list(auto ps, auto acc);
[[nodiscard]] AlVal xa_fs_build_leaf_set(auto leaves, auto m);
[[nodiscard]] AlVal xa_fs_cdr_list(auto ps, auto acc);
[[nodiscard]] AlVal xa_fs_hl_upd_blks(auto ck, auto b, auto idom, auto rn, auto lca_m, auto cnt_m, auto ks);

/// Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias).
[[nodiscard]] AlVal xa_fs_argv_freestanding_p(auto av) {
  if (al_is_null(av)) {
    return nullptr;
  } else if (al_equal(al_head(av), "--target") && al_is_pair(al_tail(av))) {
    const auto td = xa_tgt_lookup(al_head(al_tail(av)));
    if (al_is_pair(td) && al_truthy(xa_tgt_freestanding_p(td))) {
      return true;
    } else {
      return xa_fs_argv_freestanding_p(al_tail(al_tail(av)));
    }
  } else {
    return xa_fs_argv_freestanding_p(al_tail(av));
  }
}

/// True when string `s` starts with prefix `pfx`.
// local
[[nodiscard]] AlVal xa_fs_pfx_p(auto s, auto pfx) {
  const auto n = al_len(pfx);
  return ((al_len(s) >= n) && al_equal(al_sub(s, int64_t{0}, n), pfx));
}

/// True when string `s` ends with suffix `sfx`.
// local
[[nodiscard]] AlVal xa_fs_sfx_p(auto s, auto sfx) {
  const auto n = al_len(s);
  const auto m = al_len(sfx);
  return ((n >= m) && al_equal(al_sub(s, al_fx_sub(n, m), n), sfx));
}

/// Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true.
// local
[[nodiscard]] AlVal xa_fs_split_byte_loop(auto s, auto i, auto start, auto n, auto sep, auto allow_empty, auto acc) {
  if (i >= n) {
    const auto part = al_sub(s, start, n);
    if ((!al_truthy(allow_empty)) && (al_len(part) == int64_t{0})) {
      return nullptr;
    } else {
      return al_reverse(al_cons(part, acc));
    }
  } else if (al_at(s, i) == sep) {
    const auto part = al_sub(s, start, i);
    if ((!al_truthy(allow_empty)) && (al_len(part) == int64_t{0})) {
      return nullptr;
    } else {
      return xa_fs_split_byte_loop(
        s,
        al_fx_add(i, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        n,
        sep,
        allow_empty,
        al_cons(part, acc)
      );
    }
  } else {
    return xa_fs_split_byte_loop(s, al_fx_add(i, int64_t{1}), start, n, sep, allow_empty, acc);
  }
}

/// Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment.
// local
[[nodiscard]] AlVal xa_fs_split_byte(auto s, auto sep, auto allow_empty) {
  if (al_len(s) == int64_t{0}) {
    if (al_truthy(allow_empty)) {
      return nullptr;
    } else {
      return nullptr;
    }
  } else {
    return xa_fs_split_byte_loop(s, int64_t{0}, int64_t{0}, al_len(s), sep, allow_empty, nullptr);
  }
}

/// Join list of strings `xs` with separator `sep` using tail-recursive accumulation.
// local
[[nodiscard]] AlVal xa_fs_join(auto xs, auto sep, auto acc) {
  if (al_is_null(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_fs_join(
      al_tail(xs),
      sep,
      al_if(al_is_null(acc), [&]() { return al_cons(al_head(xs), acc); }, [&]() { return al_cons(al_head(xs), al_cons(sep, acc)); })
    );
  }
}

/// Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte.
// local
[[nodiscard]] AlVal xa_fs_parse_dec(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_fs_parse_dec(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ((acc * int64_t{10}) + al_fx_sub(c, int64_t{48}))
      );
    } else {
      return nullptr;
    }
  }
}

/// Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte.
// local
[[nodiscard]] AlVal xa_fs_parse_hex(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    const auto d = [&]() -> AlVal {
      if ((c >= int64_t{48}) && (c <= int64_t{57})) {
        return al_fx_sub(c, int64_t{48});
      } else if ((c >= int64_t{65}) && (c <= int64_t{70})) {
        return al_fx_sub(c, int64_t{55});
      } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
        return al_fx_sub(c, int64_t{87});
      } else {
        return int64_t{-1};
      }
    }();
    if (d < int64_t{0}) {
      return nullptr;
    } else {
      return xa_fs_parse_hex(s, al_fx_add(i, int64_t{1}), n, ((acc * int64_t{16}) + d));
    }
  }
}

/// Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context.
// local
[[nodiscard]] AlVal xa_fs_parse_u64(auto raw, auto flag) {
  const auto n = (al_is_str(raw) ? al_len(raw) : int64_t{0});
  const auto v = [&]() -> AlVal {
    if (n == int64_t{0}) {
      return nullptr;
    } else if ((n > int64_t{2}) &&
      (al_at_c<0>(raw) == int64_t{48}) &&
      ((al_at_c<1>(raw) == int64_t{120}) || (al_at_c<1>(raw) == int64_t{88}))) {
      return xa_fs_parse_hex(raw, int64_t{2}, n, int64_t{0});
    } else {
      return xa_fs_parse_dec(raw, int64_t{0}, n, int64_t{0});
    }
  }();
  if (al_is_null(v) || (v < int64_t{0}) || (v > al_big_int("18446744073709551615"))) {
    throw std::runtime_error(al_str(al_cat("freestanding: invalid u64 value for ", al_cat(flag, al_cat(": ", al_str(raw))))));
  } else {
    return v;
  }
}

/// True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`.
// local
[[nodiscard]] AlVal xa_fs_chars_ok_loop(auto s, auto i, auto n, auto kind) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    const auto alnum = (((c >= int64_t{48}) && (c <= int64_t{57})) ||
      ((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})));
    const auto ok = [&]() -> AlVal {
      if (al_eq(kind, al_sym("cident"))) {
        return al_or(alnum, [&]() -> AlVal { return (c == int64_t{95}); });
      } else if (al_eq(kind, al_sym("sym"))) {
        return al_or(
          alnum,
          [&]() -> AlVal {
            return ((c == int64_t{95}) || (c == int64_t{46}) || (c == int64_t{45}));
          }
        );
      } else {
        return al_or(
          alnum,
          [&]() -> AlVal {
            return ((c == int64_t{95}) || (c == int64_t{46}) || (c == int64_t{45}));
          }
        );
      }
    }();
    if (al_truthy(ok)) {
      return xa_fs_chars_ok_loop(s, al_fx_add(i, int64_t{1}), n, kind);
    } else {
      return nullptr;
    }
  }
}

/// True when byte `c` is an ASCII letter `[A-Za-z]`.
// local
[[nodiscard]] AlVal xa_fs_alpha_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) || ((c >= int64_t{97}) && (c <= int64_t{122})));
}

/// Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications.
// local
[[nodiscard]] AlVal xa_fs_put_once(auto opts, auto key, auto rest, auto flag) {
  if (al_is_null(rest)) {
    throw std::runtime_error(al_str(al_cat("freestanding: missing value for ", flag)));
  } else if (al_has(opts, key)) {
    throw std::runtime_error(al_str(al_cat("freestanding: duplicate option ", flag)));
  } else {
    return al_put(opts, key, al_head(rest));
  }
}

/// Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist.
// local
[[nodiscard]] AlVal xa_fs_parse_cli(auto av, auto opts) {
  if (al_is_null(av)) {
    return opts;
  } else {
    const auto a = al_head(av);
    const auto rest = al_tail(av);
    if (al_equal(a, "--target")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "target", rest, a));
    } else if (al_equal(a, "--alien-s")) {
      return xa_fs_parse_cli(rest, al_put(opts, "alien-s", true));
    } else if (al_equal(a, "--file")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "file", rest, a));
    } else if (al_equal(a, "--quoted-def")) {
      if (al_is_null(rest)) {
        throw std::runtime_error(al_str("freestanding: missing value for --quoted-def"));
      } else {
        const auto parts = xa_fs_split_byte(al_head(rest), int64_t{44}, nullptr);
        if (al_is_null(parts)) {
          throw std::runtime_error(al_str(al_cat("freestanding: invalid --quoted-def value: ", al_head(rest))));
        } else {
          return xa_fs_parse_cli(
            al_tail(rest),
            al_put(opts, "quoted-defs", xa_append_fast(
              al_if(al_has(opts, "quoted-defs"), [&]() { return al_get(opts, "quoted-defs"); }, [&]() { return nullptr; }),
              parts
            ))
          );
        }
      }
    } else if (al_equal(a, "-O1")) {
      return xa_fs_parse_cli(rest, al_put(opts, "o2", nullptr));
    } else if (al_equal(a, "-O2")) {
      return xa_fs_parse_cli(rest, al_put(opts, "o2", true));
    } else if (al_equal(a, "--caps")) {
      if (al_is_null(rest) || (!(al_equal(al_head(rest), "none")))) {
        throw std::runtime_error(al_str(al_cat("freestanding: only --caps none is permitted, got: ", al_if(al_is_null(rest), [&]() { return "<missing>"; }, [&]() { return al_head(rest); }))));
      } else {
        return xa_fs_parse_cli(al_tail(rest), al_put(opts, "caps", "none"));
      }
    } else if (al_equal(a, "--out-obj")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "out-obj", rest, a));
    } else if (al_equal(a, "--out-elf")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "out-elf", rest, a));
    } else if (al_equal(a, "--out-bin")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "out-bin", rest, a));
    } else if (al_equal(a, "--emit-header")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "emit-header", rest, a));
    } else if (al_equal(a, "--emit-symmap")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "emit-symmap", rest, a));
    } else if (al_equal(a, "--emit-mir")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "emit-mir", rest, a));
    } else if (al_equal(a, "--base-addr")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "base-addr", rest, a));
    } else if (al_equal(a, "--phys-addr")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "phys-addr", rest, a));
    } else if (al_equal(a, "--entry")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "entry", rest, a));
    } else if (al_equal(a, "--section")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "section", rest, a));
    } else if (al_equal(a, "--sym-prefix")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "sym-prefix", rest, a));
    } else if (al_equal(a, "--leaf-align")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "leaf-align", rest, a));
    } else if (al_equal(a, "--trap-mode")) {
      return xa_fs_parse_cli(al_tail(rest), xa_fs_put_once(opts, "trap-mode", rest, a));
    } else if (al_equal(a, "--allow-priv-isa")) {
      return xa_fs_parse_cli(rest, al_put(opts, "allow-priv-isa", true));
    } else if (al_equal(a, "--allow-fp-simd")) {
      return xa_fs_parse_cli(rest, al_put(opts, "allow-fp-simd", true));
    } else if (al_equal(a, "--verify-ir")) {
      return xa_fs_parse_cli(rest, al_put(opts, "verify-ir", true));
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding: unsupported option or argument: ", a)));
    }
  }
}

/// Validate `--section <name>` against ELF section naming and reserved-section rules.
// local
[[nodiscard]] AlVal xa_fs_validate_section(auto sec) {
  if ((!al_is_str(sec)) ||
    (al_len(sec) < int64_t{2}) ||
    (al_len(sec) > int64_t{64}) ||
    (!(al_at_c<0>(sec) == int64_t{46})) ||
    (!(al_truthy(xa_fs_chars_ok_loop(sec, int64_t{0}, al_len(sec), al_sym("sec")))))) {
    throw std::runtime_error(al_str(al_cat("freestanding: invalid --section name: ", al_str(sec))));
  } else if (al_equal(sec, ".data") ||
    al_equal(sec, ".bss") ||
    al_equal(sec, ".symtab") ||
    al_equal(sec, ".strtab") ||
    al_equal(sec, ".shstrtab") ||
    al_equal(sec, ".note.GNU-stack") ||
    al_truthy(xa_fs_pfx_p(sec, ".rela"))) {
    throw std::runtime_error(al_str(al_cat("freestanding: --section collides with reserved ELF section: ", sec)));
  } else {
    return sec;
  }
}

/// Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes.
// local
[[nodiscard]] AlVal xa_fs_validate_sym_pfx(auto pfx) {
  if (al_is_null(pfx) || (al_len(pfx) == int64_t{0})) {
    return "";
  } else if ((!al_truthy(xa_fs_alpha_p(al_at_c<0>(pfx)))) ||
    (!(al_truthy(xa_fs_chars_ok_loop(pfx, int64_t{0}, al_len(pfx), al_sym("cident")))))) {
    throw std::runtime_error(al_str(al_cat("freestanding: invalid --sym-prefix: ", pfx)));
  } else if (al_truthy(xa_fs_pfx_p(pfx, "_")) ||
    al_truthy(xa_fs_pfx_p(pfx, "rt_")) ||
    al_truthy(xa_fs_pfx_p(pfx, "xa_")) ||
    al_truthy(xa_fs_pfx_p(pfx, "m4b_")) ||
    al_truthy(xa_fs_pfx_p(pfx, "acr_")) ||
    al_truthy(xa_fs_pfx_p(pfx, "alien_"))) {
    throw std::runtime_error(al_str(al_cat("freestanding: --sym-prefix uses reserved prefix: ", pfx)));
  } else {
    return pfx;
  }
}

/// Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`.
// local
[[nodiscard]] AlVal xa_fs_validate_trap_mode(auto raw, auto has_obj, auto has_elf, auto has_bin) {
  const auto tm = al_if(al_is_null(raw), [&]() { return "inline"; }, [&]() { return raw; });
  if (al_equal(tm, "inline")) {
    return al_cons(al_sym("inline"), "rt_prim_oob");
  } else if (al_equal(tm, "extern")) {
    if ((!al_truthy(has_obj)) || al_truthy(has_elf) || al_truthy(has_bin)) {
      throw std::runtime_error(al_str("freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)"));
    } else {
      return al_cons(al_sym("extern"), "rt_prim_oob");
    }
  } else if (al_truthy(xa_fs_pfx_p(tm, "sym:"))) {
    const auto nm = al_sub(tm, int64_t{4}, al_len(tm));
    if ((!al_truthy(has_obj)) || al_truthy(has_elf) || al_truthy(has_bin)) {
      throw std::runtime_error(al_str("freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)"));
    } else if ((al_len(nm) == int64_t{0}) ||
      (!(al_truthy(xa_fs_alpha_p(al_at_c<0>(nm))) || (al_at_c<0>(nm) == int64_t{95}))) ||
      (!(al_truthy(xa_fs_chars_ok_loop(nm, int64_t{0}, al_len(nm), al_sym("cident")))))) {
      throw std::runtime_error(al_str(al_cat("freestanding: invalid --trap-mode symbol name: ", nm)));
    } else if (al_truthy(xa_fs_pfx_p(nm, "_")) ||
      (al_truthy(xa_fs_pfx_p(nm, "rt_")) && (!(al_equal(nm, "rt_prim_oob")))) ||
      al_truthy(xa_fs_pfx_p(nm, "xa_")) ||
      al_truthy(xa_fs_pfx_p(nm, "xfn_")) ||
      al_truthy(xa_fs_pfx_p(nm, "xfn:")) ||
      al_truthy(xa_fs_pfx_p(nm, "m4b_")) ||
      al_truthy(xa_fs_pfx_p(nm, "acr_")) ||
      al_truthy(xa_fs_pfx_p(nm, "alien_"))) {
      throw std::runtime_error(al_str(al_cat("freestanding: --trap-mode symbol uses reserved prefix: ", nm)));
    } else {
      return al_cons(al_sym("sym"), nm);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): ", tm)));
  }
}

/// Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment.
// local
[[nodiscard]] AlVal xa_fs_validate_leaf_align(auto raw, auto is_a64) {
  const auto n = al_if(al_is_null(raw), [&]() { return int64_t{32}; }, [&]() { return xa_fs_parse_u64(raw, "--leaf-align"); });
  if (!((n == int64_t{1}) ||
    (n == int64_t{4}) ||
    (n == int64_t{16}) ||
    (n == int64_t{32}) ||
    (n == int64_t{64}))) {
    throw std::runtime_error(al_str(al_cat("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: ", al_str(raw))));
  } else if (al_truthy(is_a64) && (n == int64_t{1})) {
    throw std::runtime_error(al_str("freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)"));
  } else {
    return n;
  }
}

/// Collapse `.`, `..`, and empty segments in a slash-split absolute path list.
// local
[[nodiscard]] AlVal xa_fs_norm_segs(auto segs, auto acc) {
  if (al_is_null(segs)) {
    if (al_is_null(acc)) {
      return "/";
    } else {
      return al_cat("/", xa_fs_join(al_reverse(acc), "/", nullptr));
    }
  } else {
    const auto s = al_head(segs);
    if ((al_len(s) == int64_t{0}) || al_equal(s, ".")) {
      return xa_fs_norm_segs(al_tail(segs), acc);
    } else if (al_equal(s, "..")) {
      return xa_fs_norm_segs(
        al_tail(segs),
        al_if(al_is_null(acc), [&]() { return nullptr; }, [&]() { return al_tail(acc); })
      );
    } else {
      return xa_fs_norm_segs(al_tail(segs), al_cons(s, acc));
    }
  }
}

/// Find the last `/` index in `s`, or `-1` if absent.
// local
[[nodiscard]] AlVal xa_fs_last_slash(auto s, auto i, auto last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xa_fs_last_slash(
      s,
      al_fx_add(i, int64_t{1}),
      al_if((al_at(s, i) == int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_fs_resolve_link(auto p, auto fuel) {
  if (fuel <= int64_t{0}) {
    return p;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return sys_readlink(p);
    });
    if ((!al_is_vec(r)) ||
      (!(al_eq(al_at_c<0>(r), al_sym("ok")))) ||
      (!al_is_str(al_at_c<1>(r))) ||
      (al_len(al_at_c<1>(r)) == int64_t{0})) {
      return p;
    } else {
      const auto tgt = al_at_c<1>(r);
      const auto abs = [&]() -> AlVal {
        if (al_at_c<0>(tgt) == int64_t{47}) {
          return tgt;
        } else {
          const auto sl = xa_fs_last_slash(p, int64_t{0}, int64_t{-1});
          return al_cat(al_if((sl <= int64_t{0}), [&]() { return "/"; }, [&]() { return al_sub(p, int64_t{0}, sl); }), al_cat("/", tgt));
        }
      }();
      const auto norm = xa_fs_norm_segs(xa_fs_split_byte(abs, int64_t{47}, true), nullptr);
      return xa_fs_resolve_link(norm, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_fs_canon_path(auto p, auto cwd) {
  const auto abs = al_if(((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})), [&]() { return p; }, [&]() { return al_cat(cwd, al_cat("/", p)); });
  const auto norm = xa_fs_norm_segs(xa_fs_split_byte(abs, int64_t{47}, true), nullptr);
  const auto sl = xa_fs_last_slash(norm, int64_t{0}, int64_t{-1});
  const auto dir = al_if((sl <= int64_t{0}), [&]() { return "/"; }, [&]() { return al_sub(norm, int64_t{0}, sl); });
  const auto base = al_if((sl < int64_t{0}), [&]() { return norm; }, [&]() { return al_sub(norm, al_fx_add(sl, int64_t{1}), al_len(norm)); });
  const auto rdir = xa_fs_resolve_link(dir, int64_t{8});
  const auto joined = al_if(al_equal(rdir, "/"), [&]() { return al_cat("/", base); }, [&]() { return al_cat(rdir, al_cat("/", base)); });
  return xa_fs_resolve_link(joined, int64_t{8});
}

/// Reject any pairwise raw or canonical path collision across input and all output paths.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_fs_check_path_aliases(auto pairs, auto raw_m, auto can_m, auto cwd) {
  if (al_is_null(pairs)) {
    return true;
  } else {
    const auto ent = al_head(pairs);
    const auto flag = al_head(ent);
    const auto p = al_tail(ent);
    if (al_is_null(p) || (al_len(p) == int64_t{0})) {
      return xa_fs_check_path_aliases(al_tail(pairs), raw_m, can_m, cwd);
    } else {
      const auto cp = xa_fs_canon_path(p, cwd);
      if (al_has(raw_m, p)) {
        throw std::runtime_error(al_str(al_cat("freestanding: path alias collision between ", al_cat(al_get(raw_m, p), al_cat(" and ", flag)))));
      } else if (al_has(can_m, cp)) {
        throw std::runtime_error(al_str(al_cat("freestanding: canonical path collision between ", al_cat(al_get(can_m, cp), al_cat(" and ", flag)))));
      } else {
        return xa_fs_check_path_aliases(
          al_tail(pairs),
          al_put(raw_m, p, flag),
          al_put(can_m, cp, flag),
          cwd
        );
      }
    }
  }
}

/// Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`.
// local
[[nodiscard]] AlVal xa_fs_index_defs(auto forms, auto dm, auto dups) {
  if (al_is_null(forms)) {
    return al_cons(dm, dups);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      (al_eq(al_head(f), al_sym("def")) ||
        al_eq(al_head(f), al_sym("def-")) ||
        al_eq(al_head(f), al_sym("defun")) ||
        al_eq(al_head(f), al_sym("defun-local"))) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      const auto nm = al_str(al_nth(int64_t{1}, f));
      if (al_has(dm, nm)) {
        return xa_fs_index_defs(al_tail(forms), dm, al_put(dups, nm, true));
      } else {
        return xa_fs_index_defs(al_tail(forms), al_put(dm, nm, f), dups);
      }
    } else {
      return xa_fs_index_defs(al_tail(forms), dm, dups);
    }
  }
}

/// Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape.
// local
[[nodiscard]] AlVal xa_fs_qdef_append_args(auto args, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) && al_is_sym(al_head(a)) && al_is_null(al_tail(a))) {
      return xa_fs_qdef_append_args(al_tail(args), al_cons(al_str(al_head(a)), acc));
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def append arg must be (<def-name>), got: ", al_str(a))));
    }
  }
}

/// Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order.
// local
[[nodiscard]] AlVal xa_fs_qdef_push_work(auto names, auto depth, auto vis, auto stk) {
  if (al_is_null(names)) {
    return stk;
  } else {
    return xa_fs_qdef_push_work(
      al_tail(names),
      depth,
      vis,
      al_cons(al_list(al_head(names), depth, vis), stk)
    );
  }
}

/// Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096).
// local
[[nodiscard]] AlVal xa_fs_extract_qdefs_loop(auto stk, auto dm, auto dups, auto cnt, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(stk);
    const auto nm = al_nth(int64_t{0}, it);
    const auto depth = al_nth(int64_t{1}, it);
    const auto vis = al_nth(int64_t{2}, it);
    const auto rest = al_tail(stk);
    if (depth > int64_t{16}) {
      throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def nesting exceeds depth 16 at ", nm)));
    } else if (cnt > int64_t{4096}) {
      throw std::runtime_error(al_str("freestanding: --quoted-def expanded form count exceeds limit (4096)"));
    } else if (al_has(vis, nm)) {
      throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def cycle detected at ", nm)));
    } else if (al_has(dups, nm)) {
      throw std::runtime_error(al_str(al_cat("freestanding: duplicate top-level def for --quoted-def ", nm)));
    } else if (!(al_has(dm, nm))) {
      throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def not found: ", nm)));
    } else {
      const auto f = al_get(dm, nm);
      const auto ok_hdr = al_and(
        xa_air_proper_list_p(f),
        [&]() -> AlVal {
          return ((xa_list_len(f) == int64_t{4}) && al_is_null(al_nth(int64_t{2}, f)));
        }
      );
      const auto body = al_if(al_truthy(ok_hdr), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
      if (!al_truthy(ok_hdr)) {
        throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def ", al_cat(nm, " must have shape (def name () body)"))));
      } else if (al_is_pair(body) &&
        al_eq(al_head(body), al_sym("quote")) &&
        al_is_pair(al_tail(body)) &&
        al_is_null(al_tail(al_tail(body))) &&
        al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, body)))) {
        const auto qs = al_nth(int64_t{1}, body);
        const auto ncnt = al_fx_add(cnt, xa_list_len(qs));
        if (ncnt > int64_t{4096}) {
          throw std::runtime_error(al_str("freestanding: --quoted-def expanded form count exceeds limit (4096)"));
        } else {
          return xa_fs_extract_qdefs_loop(rest, dm, dups, ncnt, xa_rev_prepend(qs, acc));
        }
      } else if (al_is_pair(body) &&
        al_eq(al_head(body), al_sym("append")) &&
        al_truthy(xa_air_proper_list_p(body)) &&
        al_is_pair(al_tail(body))) {
        const auto subs = xa_fs_qdef_append_args(al_tail(body), nullptr);
        const auto ncnt = al_fx_add(cnt, xa_list_len(subs));
        if (ncnt > int64_t{4096}) {
          throw std::runtime_error(al_str("freestanding: --quoted-def expansion budget exceeded (4096)"));
        } else {
          return xa_fs_extract_qdefs_loop(
            xa_fs_qdef_push_work(
              al_reverse(subs),
              al_fx_add(depth, int64_t{1}),
              al_put(vis, nm, true),
              rest
            ),
            dm,
            dups,
            ncnt,
            acc
          );
        }
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding: --quoted-def ", al_cat(nm, " uses disallowed non-syntactic body"))));
      }
    }
  }
}

/// Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order.
// local
[[nodiscard]] AlVal xa_fs_extract_qdefs(auto all_forms, auto qnames) {
  const auto ix = xa_fs_index_defs(all_forms, AlMap{}, AlMap{});
  const auto stk = xa_fs_qdef_push_work(al_reverse(qnames), int64_t{0}, AlMap{}, nullptr);
  return xa_fs_extract_qdefs_loop(stk, al_head(ix), al_tail(ix), int64_t{0}, nullptr);
}

/// Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR.
// local
[[nodiscard]] AlVal xa_fs_check_popcnt_stk(auto stk, auto leaf_nm, auto isr_p, auto allow_fp_simd) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_fs_check_popcnt_stk(rest, leaf_nm, isr_p, allow_fp_simd);
    } else if (al_eq(al_head(x), al_sym("popcnt"))) {
      if (al_truthy(isr_p)) {
        throw std::runtime_error(al_str(al_cat("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf ", leaf_nm)));
      } else if (!al_truthy(allow_fp_simd)) {
        throw std::runtime_error(al_str(al_cat("freestanding: (popcnt ...) requires --allow-fp-simd in leaf ", leaf_nm)));
      } else {
        return xa_fs_check_popcnt_stk(al_cons(al_tail(x), rest), leaf_nm, isr_p, allow_fp_simd);
      }
    } else {
      return xa_fs_check_popcnt_stk(
        al_cons(al_head(x), al_cons(al_tail(x), rest)),
        leaf_nm,
        isr_p,
        allow_fp_simd
      );
    }
  }
}

/// Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`.
// local
[[nodiscard]] AlVal xa_fs_parse_struct_meta_fields(auto fs, auto packed_p, auto off, auto maxa, auto acc) {
  if (al_is_null(fs)) {
    const auto tot = al_if(al_truthy(packed_p), [&]() { return off; }, [&]() { return xa_air_rt_s_align_up(off, maxa); });
    return al_cons(tot, al_reverse(acc));
  } else {
    const auto f = al_head(fs);
    const auto fnm = xa_air_rt_s_name(al_head(f));
    const auto w = xa_air_rt_s_field_width(al_nth(int64_t{1}, f));
    const auto fa = al_if(al_truthy(packed_p), [&]() { return int64_t{1}; }, [&]() { return w; });
    const auto aoff = xa_air_rt_s_align_up(off, fa);
    const auto nmaxa = al_if((fa > maxa), [&]() { return fa; }, [&]() { return maxa; });
    return xa_fs_parse_struct_meta_fields(
      al_tail(fs),
      packed_p,
      (aoff + w),
      nmaxa,
      al_cons(al_list(fnm, aoff, w), acc)
    );
  }
}

/// Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`.
// local
[[nodiscard]] AlVal xa_fs_parse_params_meta(auto ps, auto acc, auto words) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), words);
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_rt_s_name(al_head(p));
    const auto ty = al_nth(int64_t{1}, p);
    if (al_eq(ty, al_sym("i64"))) {
      return xa_fs_parse_params_meta(
        al_tail(ps),
        al_cons(al_list(pnm, al_sym("i64")), acc),
        al_fx_add(words, int64_t{1})
      );
    } else if (al_is_pair(ty) &&
      al_eq(al_head(ty), al_sym("slice")) &&
      al_is_pair(al_tail(ty)) &&
      al_eq(al_nth(int64_t{1}, ty), al_sym("u8"))) {
      const auto mut_p = (al_is_pair(al_tail(al_tail(ty))) && al_eq(al_nth(int64_t{2}, ty), al_sym("mut")));
      return xa_fs_parse_params_meta(
        al_tail(ps),
        al_cons(al_list(pnm, (al_truthy(mut_p) ? al_sym("slice-mut") : al_sym("slice-ro"))), acc),
        al_fx_add(words, int64_t{2})
      );
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding: unsupported parameter type in ", pnm)));
    }
  }
}

/// Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`).
// local
[[nodiscard]] AlVal xa_fs_scan_src_meta(auto forms, auto sym_pfx, auto allow_fp_simd, auto structs_acc, auto leaves_acc) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(structs_acc), al_reverse(leaves_acc));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("struct-layout"))) {
      const auto rest = al_tail(f);
      const auto packed_p = (al_is_pair(rest) && al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), ":packed"));
      const auto after = al_if(al_truthy(packed_p), [&]() { return al_tail(rest); }, [&]() { return rest; });
      const auto snm = xa_air_rt_s_name(al_head(after));
      const auto fm = xa_fs_parse_struct_meta_fields(
        al_tail(after),
        packed_p,
        int64_t{0},
        int64_t{1},
        nullptr
      );
      return xa_fs_scan_src_meta(
        al_tail(forms),
        sym_pfx,
        allow_fp_simd,
        al_cons(al_list(snm, al_head(fm), al_tail(fm)), structs_acc),
        leaves_acc
      );
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("def")) && (xa_list_len(f) >= int64_t{6})) {
      const auto raw_nm = xa_air_rt_s_name(al_nth(int64_t{1}, f));
      const auto emit_nm = al_cat(sym_pfx, raw_nm);
      const auto pm = xa_fs_parse_params_meta(al_nth(int64_t{2}, f), nullptr, int64_t{0});
      const auto ap = xa_air_rt_s_parse_def_attrs(al_tail(al_tail(al_tail(al_tail(al_tail(f))))));
      const auto isr_p = al_head(ap);
      [[maybe_unused]] const auto _pc = xa_fs_check_popcnt_stk(al_tail(ap), raw_nm, isr_p, allow_fp_simd);
      return xa_fs_scan_src_meta(
        al_tail(forms),
        sym_pfx,
        allow_fp_simd,
        structs_acc,
        al_cons(al_list(raw_nm, emit_nm, al_head(pm), al_tail(pm), isr_p), leaves_acc)
      );
    } else {
      return xa_fs_scan_src_meta(al_tail(forms), sym_pfx, allow_fp_simd, structs_acc, leaves_acc);
    }
  }
}

/// True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`.
// local
[[nodiscard]] AlVal xa_fs_elf_sym_ok_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return xa_fs_chars_ok_loop(s, int64_t{0}, al_len(s), al_sym("sym"));
        }
      );
    }
  );
}

/// Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment.
// local
[[nodiscard]] AlVal xa_fs_validate_leaf_syms(auto leaves, auto trap_mode, auto trap_sym, auto seen) {
  if (al_is_null(leaves)) {
    return true;
  } else {
    const auto lf = al_head(leaves);
    const auto raw = al_nth(int64_t{0}, lf);
    const auto emit = al_nth(int64_t{1}, lf);
    if (!al_truthy(xa_fs_elf_sym_ok_p(raw))) {
      throw std::runtime_error(al_str(al_cat("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): ", raw)));
    } else if (!al_truthy(xa_fs_elf_sym_ok_p(emit))) {
      throw std::runtime_error(al_str(al_cat("freestanding: emitted leaf name is not a valid ELF symbol: ", emit)));
    } else if (al_equal(emit, "rt_prim_oob")) {
      throw std::runtime_error(al_str("freestanding: emitted leaf name collides with reserved rt_prim_oob"));
    } else if ((!(al_eq(trap_mode, al_sym("inline")))) && al_equal(emit, trap_sym)) {
      throw std::runtime_error(al_str(al_cat("freestanding: emitted leaf name collides with --trap-mode target: ", trap_sym)));
    } else if (al_has(seen, emit)) {
      throw std::runtime_error(al_str(al_cat("freestanding: duplicate emitted ELF symbol: ", emit)));
    } else {
      return xa_fs_validate_leaf_syms(al_tail(leaves), trap_mode, trap_sym, al_put(seen, emit, true));
    }
  }
}

/// True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`).
// local
[[nodiscard]] AlVal xa_fs_air_ty_ok_p(auto ty) {
  const auto s = al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_str(ty); });
  return (al_equal(s, "i64") ||
    al_equal(s, "i32") ||
    al_equal(s, "i16") ||
    al_equal(s, "i8") ||
    al_equal(s, "ptr") ||
    al_equal(s, "b1"));
}

/// Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type.
// local
[[nodiscard]] AlVal xa_fs_check_air_tys(auto ps, auto fn_nm, auto ctx) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    const auto ty = al_if(al_is_pair(p), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return p; });
    if (al_truthy(xa_fs_air_ty_ok_p(ty))) {
      return xa_fs_check_air_tys(al_tail(ps), fn_nm, ctx);
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: disallowed type ", al_cat(al_str(ty), al_cat(" in ", al_cat(fn_nm, al_cat(" (", al_cat(ctx, ")"))))))));
    }
  }
}

/// True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist.
// local
[[nodiscard]] AlVal xa_fs_air_op_base_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.mulh") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.ctz") ||
    al_equal(op, "l.clz") ||
    al_equal(op, "l.bswap") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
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
    al_equal(op, "l.select") ||
    al_equal(op, "l.i64.to.ptr") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.ptr.add") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.xadd") ||
    al_equal(op, "l.fence"));
}

/// Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction.
// local
[[nodiscard]] AlVal xa_fs_audit_lisa(auto ins, auto fn_nm, auto isa, auto allow_priv_p) {
  if (!al_truthy(allow_priv_p)) {
    throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in ", fn_nm)));
  } else {
    const auto attrs = xa_air_inst_attrs(ins);
    const auto ka = xa_air_v_get_attr(attrs, "isa");
    const auto kind = al_if((al_is_pair(ka) && al_is_str(al_tail(ka))), [&]() { return al_tail(ka); }, [&]() { return ""; });
    const auto info = xa_air_isa_info(kind);
    const auto want_arch = (al_equal(isa, "x86-64") ? "x64" : "a64");
    if (al_is_null(info) || (!(al_equal(al_nth(int64_t{0}, info), want_arch)))) {
      throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: wrong-target or unknown l.isa ", al_cat(kind, al_cat(" in ", fn_nm)))));
    } else if (!(al_is_null(al_nth(int64_t{3}, info)))) {
      const auto sa = xa_air_v_get_attr(attrs, "sysreg");
      const auto sn = al_if((al_is_pair(sa) && al_is_str(al_tail(sa))), [&]() { return al_tail(sa); }, [&]() { return ""; });
      const auto si = xa_air_a64_sysreg_info(sn);
      const auto need = al_nth(int64_t{3}, info);
      if (al_is_null(si)) {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: disallowed sysreg ", al_cat(sn, al_cat(" in ", fn_nm)))));
      } else if (al_equal(need, "r") && al_equal(al_nth(int64_t{1}, si), "wo")) {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: read of write-only sysreg ", al_cat(sn, al_cat(" in ", fn_nm)))));
      } else if (al_equal(need, "w") && al_equal(al_nth(int64_t{1}, si), "ro")) {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: write to read-only sysreg ", al_cat(sn, al_cat(" in ", fn_nm)))));
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/// Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`).
// local
[[nodiscard]] AlVal xa_fs_audit_blk_insts(auto insts, auto i, auto n, auto fn_nm, auto isa, auto isr_p, auto leaf_set, auto allow_priv_p, auto allow_fp_simd, auto has_priv) {
  if (i >= n) {
    return has_priv;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto attrs = xa_air_inst_attrs(ins);
    [[maybe_unused]] const auto _ty = xa_fs_check_air_tys(xa_air_inst_dsts(ins), fn_nm, op);
    [[maybe_unused]] const auto _sp = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))) {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: safepoint instruction forbidden in ", fn_nm)));
      } else {
        return true;
      }
    }();
    if (al_truthy(xa_fs_air_op_base_p(op))) {
      return xa_fs_audit_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fn_nm,
        isa,
        isr_p,
        leaf_set,
        allow_priv_p,
        allow_fp_simd,
        has_priv
      );
    } else if (al_equal(op, "l.popcnt")) {
      if (al_truthy(allow_fp_simd) && (!al_truthy(isr_p))) {
        return xa_fs_audit_blk_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fn_nm,
          isa,
          isr_p,
          leaf_set,
          allow_priv_p,
          allow_fp_simd,
          has_priv
        );
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in ", fn_nm)));
      }
    } else if (al_equal(op, "call.rt")) {
      const auto callee = xa_air_v_callee_name(xa_air_inst_args(ins));
      if (al_is_str(callee) && al_has(leaf_set, callee)) {
        return xa_fs_audit_blk_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fn_nm,
          isa,
          isr_p,
          leaf_set,
          allow_priv_p,
          allow_fp_simd,
          has_priv
        );
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: external or runtime call.rt forbidden: ", al_cat(al_str(callee), al_cat(" in ", fn_nm)))));
      }
    } else if (al_equal(op, "l.isa")) {
      [[maybe_unused]] const auto _ok = xa_fs_audit_lisa(ins, fn_nm, isa, allow_priv_p);
      return xa_fs_audit_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fn_nm,
        isa,
        isr_p,
        leaf_set,
        allow_priv_p,
        allow_fp_simd,
        true
      );
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: disallowed AIR-L op ", al_cat(op, al_cat(" in ", fn_nm)))));
    }
  }
}

/// Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`.
// local
[[nodiscard]] AlVal xa_fs_audit_fn_blks(auto blks, auto i, auto n, auto fn_nm, auto isa, auto isr_p, auto leaf_set, auto allow_priv_p, auto allow_fp_simd, auto has_priv) {
  if (i >= n) {
    return has_priv;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    [[maybe_unused]] const auto _bp = xa_fs_check_air_tys(xa_air_blk_params(blk), fn_nm, "block-param");
    const auto insts = xa_air_blk_insts(blk);
    const auto hp1 = xa_fs_audit_blk_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      fn_nm,
      isa,
      isr_p,
      leaf_set,
      allow_priv_p,
      allow_fp_simd,
      has_priv
    );
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    [[maybe_unused]] const auto _tok = [&]() -> AlVal {
      if (al_equal(top, "ret") || al_equal(top, "jump") || al_equal(top, "br")) {
        return true;
      } else if (al_equal(top, "trap") &&
        al_is_pair(targs) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), "bounds")) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: disallowed terminator ", al_cat(top, al_cat(" in ", fn_nm)))));
      }
    }();
    return xa_fs_audit_fn_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      fn_nm,
      isa,
      isr_p,
      leaf_set,
      allow_priv_p,
      allow_fp_simd,
      hp1
    );
  }
}

/// Audit every function in `funcs` and return map `fn-name -> priv-p`.
// local
[[nodiscard]] AlVal xa_fs_audit_lmod_fns(auto funcs, auto isa, auto leaf_set, auto allow_priv_p, auto allow_fp_simd, auto priv_m) {
  if (al_is_null(funcs)) {
    return priv_m;
  } else {
    const auto fn = al_head(funcs);
    const auto fn_nm = xa_air_fn_name(fn);
    const auto fattrs = xa_air_fn_attrs(fn);
    const auto isr_p = xa_air_v_has_attr_p(fattrs, "isr");
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) &&
        al_truthy(xa_air_v_has_attr_p(fattrs, "no-tc")) &&
        (xa_air_fn_caps(fn) == int64_t{0})) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: ", fn_nm)));
      }
    }();
    [[maybe_unused]] const auto _pt = xa_fs_check_air_tys(xa_air_fn_params(fn), fn_nm, "param");
    [[maybe_unused]] const auto _rt = xa_fs_check_air_tys(xa_air_fn_rets(fn), fn_nm, "ret");
    const auto blks = xa_air_fn_blocks(fn);
    const auto hp = xa_fs_audit_fn_blks(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      fn_nm,
      isa,
      isr_p,
      leaf_set,
      allow_priv_p,
      allow_fp_simd,
      nullptr
    );
    return xa_fs_audit_lmod_fns(
      al_tail(funcs),
      isa,
      leaf_set,
      allow_priv_p,
      allow_fp_simd,
      al_put(priv_m, fn_nm, hp)
    );
  }
}

/// Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`.
[[nodiscard]] AlVal xa_fs_audit_lmod(auto lmod, auto isa, auto leaf_set, auto allow_priv_p, auto allow_fp_simd) {
  if (!al_is_null(xa_air_mod_data(lmod))) {
    throw std::runtime_error(al_str("freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets"));
  } else {
    return xa_fs_audit_lmod_fns(
      xa_air_mod_funcs(lmod),
      isa,
      leaf_set,
      allow_priv_p,
      allow_fp_simd,
      AlMap{}
    );
  }
}

/// True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
[[nodiscard]] AlVal xa_fs_x64_op_base_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{3}:
      case int64_t{4}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{14}:
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{39}:
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{44}:
      case int64_t{45}:
      case int64_t{51}:
      case int64_t{52}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{67}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{75}:
      case int64_t{76}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{136}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{139}:
      case int64_t{140}:
      case int64_t{141}:
      case int64_t{142}:
      case int64_t{143}:
      case int64_t{144}:
      case int64_t{145}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{186}:
      case int64_t{187}:
      case int64_t{188}:
      case int64_t{189}:
      case int64_t{190}:
      case int64_t{191}:
      case int64_t{207}:
      case int64_t{238}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      case int64_t{261}:
      case int64_t{263}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`).
// local
[[nodiscard]] AlVal xa_fs_x64_op_priv_p(auto op) {
  return ((op == int64_t{68}) ||
    (op == int64_t{103}) ||
    ((op >= int64_t{227}) && (op <= int64_t{237})));
}

/// Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list.
// local
[[nodiscard]] AlVal xa_fs_x64_local_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_fs_x64_local_lbls(
      al_tail(xs),
      al_if((al_is_pair(ins) && (al_head(ins) == int64_t{0})), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
    );
  }
}

/// Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction.
// local
[[nodiscard]] AlVal xa_fs_x64_def_mask(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{19}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{207}:
      case int64_t{235}:
      case int64_t{236}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{3}, ins));
      }
      case int64_t{74}:
      {
        return int64_t{1};
      }
      case int64_t{52}:
      {
        return int64_t{4};
      }
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{68}:
      case int64_t{233}:
      case int64_t{238}:
      {
        return int64_t{5};
      }
      case int64_t{103}:
      {
        return int64_t{15};
      }
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      {
        return int64_t{1};
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`.
// local
[[nodiscard]] AlVal xa_fs_x64_mem_bd(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return al_cons(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      {
        return al_cons(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        const auto b = al_nth(int64_t{2}, ins);
        const auto d = xa_idx_disp(ins);
        if (b == int64_t{4}) {
          return al_cons(int64_t{4}, int64_t{-1});
        } else {
          return al_cons(b, d);
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{248}:
      {
        const auto b = al_nth(int64_t{1}, ins);
        const auto d = xa_idx_disp(ins);
        if (b == int64_t{4}) {
          return al_cons(int64_t{4}, int64_t{-1});
        } else {
          return al_cons(b, d);
        }
      }
      case int64_t{190}:
      {
        const auto b = al_nth(int64_t{1}, ins);
        const auto d = al_nth(int64_t{4}, ins);
        if (b == int64_t{4}) {
          return al_cons(int64_t{4}, int64_t{-1});
        } else {
          return al_cons(b, d);
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`.
// local
[[nodiscard]] AlVal xa_fs_x64_isr_pro(auto xs, auto depth, auto saved_m, auto phase) {
  if (al_is_null(xs)) {
    return al_list(depth, saved_m, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((phase == int64_t{0}) && (op == int64_t{0})) {
      return xa_fs_x64_isr_pro(al_tail(xs), depth, saved_m, int64_t{0});
    } else if ((phase == int64_t{0}) && al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
      return xa_fs_x64_isr_pro(al_tail(xs), depth, saved_m, int64_t{1});
    } else if ((phase == int64_t{1}) && al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
      return xa_fs_x64_isr_pro(al_tail(xs), int64_t{0}, saved_m, int64_t{2});
    } else if ((phase == int64_t{2}) && (op == int64_t{20})) {
      return xa_fs_x64_isr_pro(al_tail(xs), al_fx_add(depth, int64_t{8}), saved_m, int64_t{2});
    } else if ((phase == int64_t{2}) && (op == int64_t{18})) {
      return xa_fs_x64_isr_pro(al_tail(xs), al_fx_add(depth, int64_t{8}), saved_m, int64_t{2});
    } else if ((phase == int64_t{2}) && (op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4})) {
      return xa_fs_x64_isr_pro(
        al_tail(xs),
        al_fx_add(depth, al_nth(int64_t{2}, ins)),
        saved_m,
        int64_t{2}
      );
    } else if ((phase == int64_t{2}) &&
      (op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0})) {
      return xa_fs_x64_isr_pro(
        al_tail(xs),
        depth,
        al_put(saved_m, al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)),
        int64_t{2}
      );
    } else {
      return al_list(depth, saved_m, xs);
    }
  }
}

/// Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot.
// local
[[nodiscard]] AlVal xa_fs_x64_isr_mask_ok(auto mask, auto r, auto saved_m, auto restored_m) {
  if (r >= int64_t{16}) {
    return true;
  } else if ((!(r == int64_t{0})) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (!((mask & al_shl(int64_t{1}, r)) == int64_t{0}))) {
    if (al_has(saved_m, r) &&
      al_has(restored_m, r) &&
      al_equal(al_get(saved_m, r), al_get(restored_m, r))) {
      return xa_fs_x64_isr_mask_ok(mask, al_fx_add(r, int64_t{1}), saved_m, restored_m);
    } else {
      return nullptr;
    }
  } else {
    return xa_fs_x64_isr_mask_ok(mask, al_fx_add(r, int64_t{1}), saved_m, restored_m);
  }
}

/// Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`.
// local
[[nodiscard]] AlVal xa_fs_x64_isr_epi_restores(auto rev_prev, auto seen_pop, auto seen_mov, auto rm) {
  if (al_is_null(rev_prev)) {
    if (al_truthy(seen_pop) && al_truthy(seen_mov)) {
      return rm;
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(rev_prev);
    if ((!al_truthy(seen_pop)) && al_equal(ins, sexp(int64_t{19}, int64_t{5}))) {
      return xa_fs_x64_isr_epi_restores(al_tail(rev_prev), true, nullptr, rm);
    } else if (al_truthy(seen_pop) &&
      (!al_truthy(seen_mov)) &&
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
      return xa_fs_x64_isr_epi_restores(al_tail(rev_prev), true, true, rm);
    } else if (al_truthy(seen_pop) &&
      al_truthy(seen_mov) &&
      (al_head(ins) == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      return xa_fs_x64_isr_epi_restores(
        al_tail(rev_prev),
        true,
        true,
        al_put(rm, al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins))
      );
    } else {
      if (al_truthy(seen_pop) && al_truthy(seen_mov)) {
        return rm;
      } else {
        return nullptr;
      }
    }
  }
}

/// Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection.
// local
[[nodiscard]] AlVal xa_fs_saved_off_set(auto ks, auto saved_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_fs_saved_off_set(
      al_tail(ks),
      saved_m,
      al_put(acc, al_get(saved_m, al_head(ks)), true)
    );
  }
}

/// True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`).
// local
[[nodiscard]] AlVal xa_fs_x64_clobbers_slot_p(auto ins, auto soff_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      {
        return ((al_nth(int64_t{1}, ins) == int64_t{5}) && al_has(soff_m, al_nth(int64_t{2}, ins)));
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return (al_nth(int64_t{1}, ins) == int64_t{5});
      }
      default: break;
    }
  }
  return nullptr;
}

/// Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline.
// local
[[nodiscard]] AlVal xa_fs_audit_x64_fn_loop(auto xs, auto fn_nm, auto loc_m, auto call_m, auto isr_p, auto allow_priv, auto allow_fp, auto ext_trap_p, auto framed, auto depth, auto max_depth, auto sp_off, auto fp_off, auto pro_sp, auto prev_term, auto clob, auto rev_prev, auto soff_m, auto body_xs) {
  if (al_is_null(xs)) {
    return al_cons(clob, rev_prev);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    const auto in_body = ((!al_truthy(isr_p)) || al_is_null(body_xs) || al_eq(xs, body_xs));
    const auto next_body = al_if((al_truthy(isr_p) && al_is_pair(body_xs) && al_eq(xs, body_xs)), [&]() { return nullptr; }, [&]() { return body_xs; });
    const auto cur_sp = al_if(((op == int64_t{0}) && al_truthy(prev_term)), [&]() { return pro_sp; }, [&]() { return sp_off; });
    [[maybe_unused]] const auto _op_ok = [&]() -> AlVal {
      if (al_truthy(xa_fs_x64_op_base_p(op))) {
        if ((op == int64_t{186}) &&
          (!(al_is_int(al_nth(int64_t{1}, ins)) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{2})))) {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: invalid x86-64 fence kind in ", fn_nm)));
        } else {
          return true;
        }
      } else if (op == int64_t{69}) {
        if (al_truthy(allow_fp) && (!al_truthy(isr_p))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: popcnt forbidden in ", fn_nm)));
        }
      } else if (al_truthy(xa_fs_x64_op_priv_p(op))) {
        if (al_truthy(allow_priv)) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: privileged x86-64 op ", al_cat(al_str(op), al_cat(" requires --allow-priv-isa in ", fn_nm)))));
        }
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed x86-64 opcode ", al_cat(al_str(op), al_cat(" in ", fn_nm)))));
      }
    }();
    [[maybe_unused]] const auto _tgt_ok = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto t0 = al_nth(int64_t{2}, ins);
        if (al_has(loc_m, t0) || ((!al_truthy(ext_trap_p)) && al_equal(t0, "rt_prim_oob"))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed x86-64 jcc target ", al_cat(al_str(t0), al_cat(" in ", fn_nm)))));
        }
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto t0 = al_nth(int64_t{1}, ins);
        if (al_has(loc_m, t0) ||
          ((!al_truthy(ext_trap_p)) && al_equal(t0, "rt_prim_oob")) ||
          ((op == int64_t{7}) &&
            (!al_truthy(isr_p)) &&
            al_has(call_m, t0) &&
            (!(al_equal(t0, "rt_prim_oob"))) &&
            (!(al_equal(t0, fn_nm))) &&
            (cur_sp == int64_t{0}))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed x86-64 jmp target ", al_cat(al_str(t0), al_cat(" in ", fn_nm)))));
        }
      } else if (op == int64_t{9}) {
        const auto t0 = al_nth(int64_t{1}, ins);
        if (!(al_has(call_m, t0))) {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed x86-64 call target ", al_cat(al_str(t0), al_cat(" in ", fn_nm)))));
        } else if (al_truthy(ext_trap_p) && al_equal(t0, "rt_prim_oob")) {
          if (al_is_pair(r1) && al_equal(al_head(r1), sexp(int64_t{75}))) {
            return true;
          } else {
            throw std::runtime_error(al_str(al_cat("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in ", fn_nm)));
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    }();
    const auto is_fp_set = (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
      al_is_pair(rev_prev) &&
      al_equal(al_head(rev_prev), sexp(int64_t{18}, int64_t{5})));
    const auto framed1 = al_or(framed, [&]() -> AlVal { return is_fp_set; });
    const auto fp_off1 = al_if(al_truthy(is_fp_set), [&]() { return cur_sp; }, [&]() { return fp_off; });
    const auto sp_off1 = [&]() -> AlVal {
      if ((op == int64_t{18}) || (op == int64_t{20})) {
        return al_fx_add(cur_sp, int64_t{8});
      } else if (op == int64_t{19}) {
        return al_fx_sub(cur_sp, int64_t{8});
      } else if ((op == int64_t{12}) &&
        (al_nth(int64_t{1}, ins) == int64_t{4}) &&
        al_is_int(al_nth(int64_t{2}, ins))) {
        return al_fx_add(cur_sp, al_nth(int64_t{2}, ins));
      } else if ((op == int64_t{11}) &&
        (al_nth(int64_t{1}, ins) == int64_t{4}) &&
        al_is_int(al_nth(int64_t{2}, ins))) {
        return al_fx_sub(cur_sp, al_nth(int64_t{2}, ins));
      } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) && (fp_off1 >= int64_t{0})) {
        return fp_off1;
      } else {
        return cur_sp;
      }
    }();
    const auto pro_sp1 = [&]() -> AlVal {
      if ((pro_sp == int64_t{-1}) &&
        (!((op == int64_t{0}) ||
          (op == int64_t{18}) ||
          (op == int64_t{20}) ||
          al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
          ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4}))))) {
        return cur_sp;
      } else {
        return pro_sp;
      }
    }();
    const auto term1 = ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{75}));
    const auto depth1 = [&]() -> AlVal {
      if (al_truthy(is_fp_set)) {
        return int64_t{0};
      } else if ((op == int64_t{18}) || (op == int64_t{20})) {
        return al_fx_add(depth, int64_t{8});
      } else if (op == int64_t{19}) {
        if (depth >= int64_t{8}) {
          return al_fx_sub(depth, int64_t{8});
        } else {
          return int64_t{0};
        }
      } else if ((op == int64_t{12}) &&
        (al_nth(int64_t{1}, ins) == int64_t{4}) &&
        al_is_int(al_nth(int64_t{2}, ins))) {
        return al_fx_add(depth, al_nth(int64_t{2}, ins));
      } else if ((op == int64_t{11}) &&
        (al_nth(int64_t{1}, ins) == int64_t{4}) &&
        al_is_int(al_nth(int64_t{2}, ins))) {
        if (depth >= al_nth(int64_t{2}, ins)) {
          return al_fx_sub(depth, al_nth(int64_t{2}, ins));
        } else {
          return int64_t{0};
        }
      } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
        return int64_t{0};
      } else {
        return depth;
      }
    }();
    const auto md1 = al_if((depth1 > max_depth), [&]() { return depth1; }, [&]() { return max_depth; });
    const auto mbd = xa_fs_x64_mem_bd(ins);
    [[maybe_unused]] const auto _rz = [&]() -> AlVal {
      if (al_is_null(mbd)) {
        return true;
      } else {
        const auto b = al_head(mbd);
        const auto d = al_tail(mbd);
        if ((b == int64_t{4}) && (d < int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x86-64 red-zone [rsp", al_cat(al_str(d), al_cat("] forbidden in ", fn_nm)))));
        } else if ((b == int64_t{5}) &&
          (d < int64_t{0}) &&
          ((!al_truthy(framed1)) || (d < al_fx_sub(int64_t{0}, md1)))) {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x86-64 out-of-frame [rbp", al_cat(al_str(d), al_cat("] in ", fn_nm)))));
        } else {
          return true;
        }
      }
    }();
    [[maybe_unused]] const auto _isrw = [&]() -> AlVal {
      if (al_truthy(isr_p) &&
        al_truthy(in_body) &&
        al_truthy(xa_fs_x64_clobbers_slot_p(ins, soff_m))) {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in ", fn_nm)));
      } else {
        return true;
      }
    }();
    const auto clob1 = (clob | xa_fs_x64_def_mask(ins));
    return xa_fs_audit_x64_fn_loop(
      r1,
      fn_nm,
      loc_m,
      call_m,
      isr_p,
      allow_priv,
      allow_fp,
      ext_trap_p,
      framed1,
      depth1,
      md1,
      sp_off1,
      fp_off1,
      pro_sp1,
      term1,
      clob1,
      al_cons(ins, rev_prev),
      soff_m,
      next_body
    );
  }
}

/// Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR.
// local
[[nodiscard]] AlVal xa_fs_audit_x64_isr_rets(auto xs, auto fn_nm, auto clob, auto saved_m, auto rev_prev) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    if (al_head(ins) == int64_t{21}) {
      const auto rm = xa_fs_x64_isr_epi_restores(rev_prev, nullptr, nullptr, AlMap{});
      if ((!al_is_null(rm)) && al_truthy(xa_fs_x64_isr_mask_ok(clob, int64_t{0}, saved_m, rm))) {
        return xa_fs_audit_x64_isr_rets(al_tail(xs), fn_nm, clob, saved_m, al_cons(ins, rev_prev));
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in ", fn_nm)));
      }
    } else {
      return xa_fs_audit_x64_isr_rets(al_tail(xs), fn_nm, clob, saved_m, al_cons(ins, rev_prev));
    }
  }
}

/// Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
[[nodiscard]] AlVal xa_fs_audit_x64_mir(auto irs, auto leaves, auto call_m, auto allow_priv, auto allow_fp, auto ext_trap_p) {
  if (al_is_null(irs) && al_is_null(leaves)) {
    return true;
  } else if (al_is_null(irs) || al_is_null(leaves)) {
    throw std::runtime_error(al_str("freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata"));
  } else {
    const auto ir = al_head(irs);
    const auto lf = al_head(leaves);
    const auto fn_nm = al_nth(int64_t{0}, lf);
    const auto isr_p = al_nth(int64_t{4}, lf);
    [[maybe_unused]] const auto _pair = [&]() -> AlVal {
      if (al_is_pair(ir) &&
        (al_head(al_head(ir)) == int64_t{0}) &&
        al_equal(al_nth(int64_t{1}, al_head(ir)), fn_nm)) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x86-64 leaf entry label mismatch for ", fn_nm)));
      }
    }();
    const auto loc_m = xa_fs_x64_local_lbls(ir, AlMap{});
    const auto pro = al_if(al_truthy(isr_p), [&]() { return xa_fs_x64_isr_pro(ir, int64_t{0}, AlMap{}, int64_t{0}); }, [&]() { return nullptr; });
    const auto saved_m = al_if(al_truthy(isr_p), [&]() { return al_nth(int64_t{1}, pro); }, [&]() { return AlMap{}; });
    const auto soff_m = al_if(al_truthy(isr_p), [&]() { return xa_fs_saved_off_set(al_map_keys(saved_m), saved_m, AlMap{}); }, [&]() { return AlMap{}; });
    const auto body_xs = al_if(al_truthy(isr_p), [&]() { return al_nth(int64_t{2}, pro); }, [&]() { return nullptr; });
    const auto ar = xa_fs_audit_x64_fn_loop(
      ir,
      fn_nm,
      loc_m,
      call_m,
      isr_p,
      allow_priv,
      allow_fp,
      ext_trap_p,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{-1},
      int64_t{-1},
      nullptr,
      int64_t{0},
      nullptr,
      soff_m,
      body_xs
    );
    [[maybe_unused]] const auto _isr = al_if((!al_truthy(isr_p)), [&]() { return true; }, [&]() { return xa_fs_audit_x64_isr_rets(ir, fn_nm, al_head(ar), saved_m, nullptr); });
    return xa_fs_audit_x64_mir(
      al_tail(irs),
      al_tail(leaves),
      call_m,
      allow_priv,
      allow_fp,
      ext_trap_p
    );
  }
}

/// True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
[[nodiscard]] AlVal xa_fs_a64_op_base_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("adcs")) || al_equal(xar_case_k, al_sym("adc")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("ret"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
[[nodiscard]] AlVal xa_fs_a64_sysreg_read_ok_p(auto enc) {
  return al_and(
    al_is_int(enc),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = enc;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{24322}:
            case int64_t{24320}:
            case int64_t{24345}:
            case int64_t{24346}:
            case int64_t{24344}:
            case int64_t{16389}:
            case int64_t{16432}:
            case int64_t{22816}:
            case int64_t{22817}:
            case int64_t{16944}:
            case int64_t{17984}:
            case int64_t{17986}:
            case int64_t{17987}:
            case int64_t{18011}:
            case int64_t{18016}:
            case int64_t{18018}:
            case int64_t{18019}:
            case int64_t{18020}:
            case int64_t{18021}:
            case int64_t{18022}:
            case int64_t{18023}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }();
    }
  );
}

/// True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
[[nodiscard]] AlVal xa_fs_a64_sysreg_write_ok_p(auto enc) {
  return al_and(
    al_is_int(enc),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = enc;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{24345}:
            case int64_t{24346}:
            case int64_t{24344}:
            case int64_t{16944}:
            case int64_t{17985}:
            case int64_t{17987}:
            case int64_t{18009}:
            case int64_t{18013}:
            case int64_t{18014}:
            case int64_t{18015}:
            case int64_t{18017}:
            case int64_t{18019}:
            case int64_t{18020}:
            case int64_t{18021}:
            case int64_t{18022}:
            case int64_t{18023}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }();
    }
  );
}

/// True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence.
// local
[[nodiscard]] AlVal xa_fs_a64_op_fp_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction).
// local
[[nodiscard]] AlVal xa_fs_a64_priv_ok_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mrs-sysreg"))) {
    return al_and(
      (xa_list_len(ins) == int64_t{3}),
      [&]() -> AlVal {
        return xa_fs_a64_sysreg_read_ok_p(al_nth(int64_t{2}, ins));
      }
    );
  } else if (al_equal(xar_case_k, al_sym("msr-sysreg"))) {
    return al_and(
      (xa_list_len(ins) == int64_t{3}),
      [&]() -> AlVal {
        return xa_fs_a64_sysreg_write_ok_p(al_nth(int64_t{2}, ins));
      }
    );
  } else if (al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    return ((xa_list_len(ins) == int64_t{2}) && al_equal(al_nth(int64_t{1}, ins), int64_t{0}));
  } else if (al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("isb"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list.
// local
[[nodiscard]] AlVal xa_fs_a64_local_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_fs_a64_local_lbls(
      al_tail(xs),
      al_if((al_is_pair(ins) && al_eq(al_head(ins), al_sym("lbl"))), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
    );
  }
}

/// Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs).
// local
[[nodiscard]] AlVal xa_fs_a64_gpr_ops(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b"))) {
    return nullptr;
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return al_list(al_nth(int64_t{1}, ins));
  } else if (al_equal(xar_case_k, al_sym("fmov-dx"))) {
    return al_list(al_nth(int64_t{2}, ins));
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("adcs")) || al_equal(xar_case_k, al_sym("adc")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return al_list(
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      al_nth(int64_t{4}, ins)
    );
  } else {
    return nullptr;
  }
}

/// Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches).
// local
[[nodiscard]] AlVal xa_fs_a64_def_gprs(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b"))) {
    return nullptr;
  } else if (al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    return sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-off"))) {
    return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if (al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    return al_list(al_nth(int64_t{1}, ins));
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return al_list(al_nth(int64_t{2}, ins));
  } else {
    return al_list(al_nth(int64_t{1}, ins));
  }
}

/// True when any integer in `rs` equals `target-r`.
// local
[[nodiscard]] AlVal xa_fs_int_in_p(auto rs, auto target_r) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_equal(al_head(rs), target_r)) {
    return true;
  } else {
    return xa_fs_int_in_p(al_tail(rs), target_r);
  }
}

/// Add register numbers `rs` (0..30) into 31-bit bitmask `acc`.
// local
[[nodiscard]] AlVal xa_fs_add_reg_bits(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    return xa_fs_add_reg_bits(
      al_tail(rs),
      al_if((al_is_int(r) && (r >= int64_t{0}) && (r < int64_t{31})), [&]() { return (acc | al_shl(int64_t{1}, r)); }, [&]() { return acc; })
    );
  }
}

/// Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`.
// local
[[nodiscard]] AlVal xa_fs_a64_isr_pro(auto xs, auto saved_m, auto phase) {
  if (al_is_null(xs)) {
    return al_cons(saved_m, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((phase == int64_t{0}) && al_eq(op, al_sym("lbl"))) {
      return xa_fs_a64_isr_pro(al_tail(xs), saved_m, int64_t{0});
    } else if ((phase == int64_t{0}) &&
      al_eq(op, al_sym("stp-pre")) &&
      (al_nth(int64_t{1}, ins) == int64_t{29}) &&
      (al_nth(int64_t{2}, ins) == int64_t{30}) &&
      (al_nth(int64_t{3}, ins) == int64_t{31})) {
      return xa_fs_a64_isr_pro(al_tail(xs), saved_m, int64_t{1});
    } else if ((phase == int64_t{1}) && al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      return xa_fs_a64_isr_pro(al_tail(xs), saved_m, int64_t{2});
    } else if ((phase == int64_t{2}) &&
      al_eq(op, al_sym("sub-i")) &&
      (al_nth(int64_t{1}, ins) == int64_t{31}) &&
      (al_nth(int64_t{2}, ins) == int64_t{31})) {
      return xa_fs_a64_isr_pro(al_tail(xs), saved_m, int64_t{2});
    } else if ((phase == int64_t{2}) &&
      al_eq(op, al_sym("stp-off")) &&
      (al_nth(int64_t{3}, ins) == int64_t{29})) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto r2 = al_nth(int64_t{2}, ins);
      const auto boff = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto m1 = al_if((r1 < int64_t{31}), [&]() { return al_put(saved_m, r1, boff); }, [&]() { return saved_m; });
      const auto m2 = al_if((r2 < int64_t{31}), [&]() { return al_put(m1, r2, al_fx_add(boff, int64_t{8})); }, [&]() { return m1; });
      return xa_fs_a64_isr_pro(al_tail(xs), m2, int64_t{2});
    } else if ((phase == int64_t{2}) &&
      al_eq(op, al_sym("stur-x")) &&
      (al_nth(int64_t{2}, ins) == int64_t{29})) {
      return xa_fs_a64_isr_pro(
        al_tail(xs),
        al_put(saved_m, al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins)),
        int64_t{2}
      );
    } else {
      return al_cons(saved_m, xs);
    }
  }
}

/// Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`).
// local
[[nodiscard]] AlVal xa_fs_a64_isr_epi_restores(auto rev_prev, auto seen_ldp, auto seen_mov, auto rm) {
  if (al_is_null(rev_prev)) {
    if (al_truthy(seen_ldp) && al_truthy(seen_mov)) {
      return rm;
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(rev_prev);
    const auto op = al_head(ins);
    if ((!al_truthy(seen_ldp)) &&
      al_eq(op, al_sym("ldp-post")) &&
      (al_nth(int64_t{1}, ins) == int64_t{29}) &&
      (al_nth(int64_t{2}, ins) == int64_t{30}) &&
      (al_nth(int64_t{3}, ins) == int64_t{31})) {
      return xa_fs_a64_isr_epi_restores(al_tail(rev_prev), true, nullptr, rm);
    } else if (al_truthy(seen_ldp) &&
      (!al_truthy(seen_mov)) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}))) {
      return xa_fs_a64_isr_epi_restores(al_tail(rev_prev), true, true, rm);
    } else if (al_truthy(seen_ldp) &&
      al_truthy(seen_mov) &&
      al_eq(op, al_sym("ldp-off")) &&
      (al_nth(int64_t{3}, ins) == int64_t{29})) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto r2 = al_nth(int64_t{2}, ins);
      const auto boff = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto m1 = al_if((r1 < int64_t{31}), [&]() { return al_put(rm, r1, boff); }, [&]() { return rm; });
      const auto m2 = al_if((r2 < int64_t{31}), [&]() { return al_put(m1, r2, al_fx_add(boff, int64_t{8})); }, [&]() { return m1; });
      return xa_fs_a64_isr_epi_restores(al_tail(rev_prev), true, true, m2);
    } else if (al_truthy(seen_ldp) &&
      al_truthy(seen_mov) &&
      al_eq(op, al_sym("ldur-x")) &&
      (al_nth(int64_t{2}, ins) == int64_t{29})) {
      return xa_fs_a64_isr_epi_restores(
        al_tail(rev_prev),
        true,
        true,
        al_put(rm, al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins))
      );
    } else {
      if (al_truthy(seen_ldp) && al_truthy(seen_mov)) {
        return rm;
      } else {
        return nullptr;
      }
    }
  }
}

/// Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset.
// local
[[nodiscard]] AlVal xa_fs_a64_isr_mask_ok(auto mask, auto r, auto saved_m, auto restored_m) {
  if (r >= int64_t{29}) {
    return true;
  } else if ((!(r == int64_t{0})) && (!((mask & al_shl(int64_t{1}, r)) == int64_t{0}))) {
    if (al_has(saved_m, r) &&
      al_has(restored_m, r) &&
      al_equal(al_get(saved_m, r), al_get(restored_m, r))) {
      return xa_fs_a64_isr_mask_ok(mask, al_fx_add(r, int64_t{1}), saved_m, restored_m);
    } else {
      return nullptr;
    }
  } else {
    return xa_fs_a64_isr_mask_ok(mask, al_fx_add(r, int64_t{1}), saved_m, restored_m);
  }
}

/// Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask.
// local
[[nodiscard]] AlVal xa_fs_audit_a64_isr_rets(auto xs, auto fn_nm, auto clob, auto saved_m, auto rev_prev) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("ret"))) {
      const auto rm = xa_fs_a64_isr_epi_restores(rev_prev, nullptr, nullptr, AlMap{});
      if ((!al_is_null(rm)) && al_truthy(xa_fs_a64_isr_mask_ok(clob, int64_t{0}, saved_m, rm))) {
        return xa_fs_audit_a64_isr_rets(al_tail(xs), fn_nm, clob, saved_m, al_cons(ins, rev_prev));
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in ", fn_nm)));
      }
    } else {
      return xa_fs_audit_a64_isr_rets(al_tail(xs), fn_nm, clob, saved_m, al_cons(ins, rev_prev));
    }
  }
}

/// True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`).
// local
[[nodiscard]] AlVal xa_fs_a64_clobbers_slot_p(auto ins, auto soff_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b"))) {
    return ((al_nth(int64_t{2}, ins) == int64_t{29}) && al_has(soff_m, al_nth(int64_t{3}, ins)));
  } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b"))) {
    return ((al_nth(int64_t{2}, ins) == int64_t{29}) &&
      al_has(soff_m, al_fx_mul(al_nth(int64_t{3}, ins), int64_t{8})));
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return al_and(
      (al_nth(int64_t{3}, ins) == int64_t{29}),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto boff = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
          return (al_has(soff_m, boff) || al_has(soff_m, al_fx_add(boff, int64_t{8})));
        }();
      }
    );
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return (al_nth(int64_t{2}, ins) == int64_t{29});
  } else {
    return nullptr;
  }
}

/// Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`.
// local
[[nodiscard]] AlVal xa_fs_a64_check_rz(auto ins, auto framed, auto depth, auto fn_nm) {
  const auto op = al_head(ins);
  if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    const auto b = al_nth(int64_t{2}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if ((b == int64_t{31}) && (off < int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 red-zone access below sp in ", fn_nm)));
    } else if ((b == int64_t{29}) && ((!al_truthy(framed)) || (off < al_fx_sub(int64_t{0}, depth)))) {
      throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 out-of-frame x29 access in ", fn_nm)));
    } else {
      return true;
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    const auto b = al_nth(int64_t{3}, ins);
    const auto boff = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
    if ((b == int64_t{31}) && (boff < int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in ", fn_nm)));
    } else if ((b == int64_t{29}) && ((!al_truthy(framed)) || (boff < al_fx_sub(int64_t{0}, depth)))) {
      throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in ", fn_nm)));
    } else {
      return true;
    }
  } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
        return true;
      } else {
        return nullptr;
      }
    }()) &&
    ((al_nth(int64_t{2}, ins) == int64_t{31}) || (al_nth(int64_t{2}, ins) == int64_t{29}))) {
    throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in ", fn_nm)));
  } else {
    return true;
  }
}

/// Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets.
// local
[[nodiscard]] AlVal xa_fs_audit_a64_fn_loop(auto xs, auto fn_nm, auto loc_m, auto call_m, auto isr_p, auto allow_priv, auto allow_fp, auto ext_trap_p, auto framed, auto depth, auto max_depth, auto clob, auto soff_m, auto body_xs) {
  if (al_is_null(xs)) {
    return clob;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    const auto in_body = ((!al_truthy(isr_p)) || al_is_null(body_xs) || al_eq(xs, body_xs));
    const auto next_body = al_if((al_truthy(isr_p) && al_is_pair(body_xs) && al_eq(xs, body_xs)), [&]() { return nullptr; }, [&]() { return body_xs; });
    [[maybe_unused]] const auto _op_ok = [&]() -> AlVal {
      if (al_truthy(xa_fs_a64_op_base_p(op))) {
        return true;
      } else if (al_truthy(xa_fs_a64_op_fp_p(op))) {
        if (al_truthy(allow_fp) && (!al_truthy(isr_p))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 FP/SIMD op forbidden in ", fn_nm)));
        }
      } else if (al_truthy(xa_fs_a64_priv_ok_p(ins))) {
        if (al_truthy(allow_priv)) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: privileged AArch64 op ", al_cat(al_str(op), al_cat(" requires --allow-priv-isa in ", fn_nm)))));
        }
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed AArch64 opcode ", al_cat(al_str(op), al_cat(" in ", fn_nm)))));
      }
    }();
    const auto gops = xa_fs_a64_gpr_ops(ins);
    [[maybe_unused]] const auto _x28 = [&]() -> AlVal {
      if (al_truthy(xa_fs_int_in_p(gops, int64_t{28}))) {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: TC register x28 forbidden in ", fn_nm)));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _x18 = [&]() -> AlVal {
      if (al_truthy(isr_p) && al_truthy(xa_fs_int_in_p(gops, int64_t{18}))) {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: x18 forbidden in (attrs isr) leaf ", fn_nm)));
      } else {
        return true;
      }
    }();
    const auto framed1 = al_or(
      framed,
      [&]() -> AlVal {
        return al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}));
      }
    );
    const auto depth1 = [&]() -> AlVal {
      if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
        return int64_t{0};
      } else if ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))) &&
        (al_nth(int64_t{1}, ins) == int64_t{31}) &&
        (al_nth(int64_t{2}, ins) == int64_t{31})) {
        return al_fx_add(depth, al_if(al_eq(op, al_sym("sub-i12")), [&]() { return al_shl(al_nth(int64_t{3}, ins), int64_t{12}); }, [&]() { return al_nth(int64_t{3}, ins); }));
      } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
        (al_nth(int64_t{1}, ins) == int64_t{31}) &&
        (al_nth(int64_t{2}, ins) == int64_t{31})) {
        const auto d = al_if(al_eq(op, al_sym("add-i12")), [&]() { return al_shl(al_nth(int64_t{3}, ins), int64_t{12}); }, [&]() { return al_nth(int64_t{3}, ins); });
        if (depth >= d) {
          return al_fx_sub(depth, d);
        } else {
          return int64_t{0};
        }
      } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}))) {
        return int64_t{0};
      } else {
        return depth;
      }
    }();
    const auto md1 = al_if((depth1 > max_depth), [&]() { return depth1; }, [&]() { return max_depth; });
    [[maybe_unused]] const auto _rz = xa_fs_a64_check_rz(ins, framed1, md1, fn_nm);
    [[maybe_unused]] const auto _isrw = [&]() -> AlVal {
      if (al_truthy(isr_p) &&
        al_truthy(in_body) &&
        al_truthy(xa_fs_a64_clobbers_slot_p(ins, soff_m))) {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in ", fn_nm)));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _tgt = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
        if (al_has(loc_m, al_nth(int64_t{1}, ins)) ||
          ((!al_truthy(ext_trap_p)) && al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob"))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed AArch64 branch target ", al_cat(al_str(al_nth(int64_t{1}, ins)), al_cat(" in ", fn_nm)))));
        }
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
        if (al_has(loc_m, al_nth(int64_t{2}, ins)) ||
          ((!al_truthy(ext_trap_p)) && al_equal(al_nth(int64_t{2}, ins), "rt_prim_oob"))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed AArch64 cond-branch target ", al_cat(al_str(al_nth(int64_t{2}, ins)), al_cat(" in ", fn_nm)))));
        }
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
        if (al_has(loc_m, al_nth(int64_t{3}, ins)) ||
          ((!al_truthy(ext_trap_p)) && al_equal(al_nth(int64_t{3}, ins), "rt_prim_oob"))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed AArch64 tbz/tbnz target ", al_cat(al_str(al_nth(int64_t{3}, ins)), al_cat(" in ", fn_nm)))));
        }
      } else if (al_equal(xar_case_k, al_sym("bl"))) {
        const auto t0 = al_nth(int64_t{1}, ins);
        if (!(al_has(call_m, t0))) {
          throw std::runtime_error(al_str(al_cat("freestanding MIR audit: disallowed AArch64 bl target ", al_cat(al_str(t0), al_cat(" in ", fn_nm)))));
        } else if (al_truthy(ext_trap_p) && al_equal(t0, "rt_prim_oob")) {
          if (al_is_pair(r1) && al_equal(al_head(r1), sexp(al_sym("brk"), int64_t{0}))) {
            return true;
          } else {
            throw std::runtime_error(al_str(al_cat("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in ", fn_nm)));
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    }();
    const auto clob1 = xa_fs_add_reg_bits(xa_fs_a64_def_gprs(ins), clob);
    return xa_fs_audit_a64_fn_loop(
      r1,
      fn_nm,
      loc_m,
      call_m,
      isr_p,
      allow_priv,
      allow_fp,
      ext_trap_p,
      framed1,
      depth1,
      md1,
      clob1,
      soff_m,
      next_body
    );
  }
}

/// Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
[[nodiscard]] AlVal xa_fs_audit_a64_mir(auto irs, auto leaves, auto call_m, auto allow_priv, auto allow_fp, auto ext_trap_p) {
  if (al_is_null(irs) && al_is_null(leaves)) {
    return true;
  } else if (al_is_null(irs) || al_is_null(leaves)) {
    throw std::runtime_error(al_str("freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata"));
  } else {
    const auto ir = al_head(irs);
    const auto lf = al_head(leaves);
    const auto fn_nm = al_nth(int64_t{0}, lf);
    const auto isr_p = al_nth(int64_t{4}, lf);
    [[maybe_unused]] const auto _pair = [&]() -> AlVal {
      if (al_is_pair(ir) &&
        al_eq(al_head(al_head(ir)), al_sym("lbl")) &&
        al_equal(al_nth(int64_t{1}, al_head(ir)), fn_nm)) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("freestanding MIR audit: AArch64 leaf entry label mismatch for ", fn_nm)));
      }
    }();
    const auto loc_m = xa_fs_a64_local_lbls(ir, AlMap{});
    const auto pro = al_if(al_truthy(isr_p), [&]() { return xa_fs_a64_isr_pro(ir, AlMap{}, int64_t{0}); }, [&]() { return nullptr; });
    const auto saved_m = al_if(al_truthy(isr_p), [&]() { return al_head(pro); }, [&]() { return AlMap{}; });
    const auto soff_m = al_if(al_truthy(isr_p), [&]() { return xa_fs_saved_off_set(al_map_keys(saved_m), saved_m, AlMap{}); }, [&]() { return AlMap{}; });
    const auto body_xs = al_if(al_truthy(isr_p), [&]() { return al_tail(pro); }, [&]() { return nullptr; });
    const auto clob = xa_fs_audit_a64_fn_loop(
      ir,
      fn_nm,
      loc_m,
      call_m,
      isr_p,
      allow_priv,
      allow_fp,
      ext_trap_p,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      soff_m,
      body_xs
    );
    [[maybe_unused]] const auto _isr = al_if((!al_truthy(isr_p)), [&]() { return true; }, [&]() { return xa_fs_audit_a64_isr_rets(ir, fn_nm, clob, saved_m, nullptr); });
    return xa_fs_audit_a64_mir(
      al_tail(irs),
      al_tail(leaves),
      call_m,
      allow_priv,
      allow_fp,
      ext_trap_p
    );
  }
}

/// Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets.
[[nodiscard]] AlVal xa_fs_audit_mir(auto irs, auto leaves, auto isa, auto call_m, auto allow_priv, auto allow_fp, auto ext_trap_p) {
  if (al_equal(isa, "x86-64")) {
    return xa_fs_audit_x64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p);
  } else {
    return xa_fs_audit_a64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p);
  }
}

/// Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
/// downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
// local
[[nodiscard]] AlVal xa_fs_x64_strip_align(auto xs, auto keep_a16, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{50}) {
      return xa_fs_x64_strip_align(al_tail(xs), keep_a16, acc);
    } else if ((op == int64_t{51}) || (op == int64_t{191})) {
      if (al_truthy(keep_a16) && al_is_pair(acc)) {
        return xa_fs_x64_strip_align(al_tail(xs), nullptr, al_cons(sexp(int64_t{51}), acc));
      } else {
        return xa_fs_x64_strip_align(al_tail(xs), keep_a16, acc);
      }
    } else {
      return xa_fs_x64_strip_align(al_tail(xs), keep_a16, al_cons(ins, acc));
    }
  }
}

/// Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`.
// local
[[nodiscard]] AlVal xa_fs_x64_next_real(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto op = al_head(al_head(xs));
    if ((op == int64_t{0}) ||
      (op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{4}) ||
      (op == int64_t{14}) ||
      (op == int64_t{19}) ||
      (op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36}) ||
      (op == int64_t{57}) ||
      (op == int64_t{58}) ||
      (op == int64_t{67}) ||
      (op == int64_t{141}) ||
      (op == int64_t{148})) {
      return xa_fs_x64_next_real(al_tail(xs));
    } else {
      return al_head(xs);
    }
  }
}

/// True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
/// Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
// local
[[nodiscard]] AlVal xa_fs_x64_flags_dead_p(auto ins) {
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    return ((op == int64_t{10}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{13}) ||
      (op == int64_t{21}) ||
      (op == int64_t{22}) ||
      (op == int64_t{23}) ||
      (op == int64_t{24}) ||
      (op == int64_t{26}) ||
      (op == int64_t{27}) ||
      (op == int64_t{28}) ||
      (op == int64_t{31}) ||
      (op == int64_t{77}));
  }
}

/// Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
/// direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
/// `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
// local
[[nodiscard]] AlVal xa_fs_x64_peep_mul10(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_head(xs);
      const auto i1 = al_nth(int64_t{1}, xs);
      const auto i2 = al_nth(int64_t{2}, xs);
      return al_and(
        (al_head(i0) == int64_t{14}),
        [&]() -> AlVal {
          return al_and(
            (al_head(i1) == int64_t{187}),
            [&]() -> AlVal {
              return al_and(
                (al_head(i2) == int64_t{187}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{3}, i1) == al_nth(int64_t{1}, i0)),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{3}, i2) == al_nth(int64_t{1}, i0)),
                        [&]() -> AlVal {
                          return al_and(
                            (al_nth(int64_t{1}, i2) == al_nth(int64_t{1}, i0)),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_nth(int64_t{2}, i1) == al_nth(int64_t{1}, i0))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_nth(int64_t{2}, i2) == al_nth(int64_t{1}, i0))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_nth(int64_t{1}, i1) == al_nth(int64_t{1}, i0))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_nth(int64_t{1}, i1) == al_nth(int64_t{2}, i0))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_nth(int64_t{2}, i0) == al_nth(int64_t{1}, i0))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(al_nth(int64_t{2}, i0) == int64_t{4})),
                                                    [&]() -> AlVal {
                                                      return [&]() -> AlVal {
                                                        const auto dp = al_nth(int64_t{3}, i0);
                                                        return al_and(
                                                          xa_air_opt_kb_imm32_p((xa_idx_disp(i1) + dp)),
                                                          [&]() -> AlVal {
                                                            return xa_air_opt_kb_imm32_p((xa_idx_disp(i2) + dp));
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
            }
          );
        }
      );
    }())) {
    const auto i0 = al_head(xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto treg = al_nth(int64_t{1}, i0);
    const auto r = al_nth(int64_t{2}, i0);
    const auto dp = al_nth(int64_t{3}, i0);
    const auto d1 = (xa_idx_disp(i1) + dp);
    const auto d2 = (xa_idx_disp(i2) + dp);
    return xa_fs_x64_peep_mul10(
      al_tail(al_tail(al_tail(xs))),
      al_cons(al_list(int64_t{187}, treg, al_nth(int64_t{2}, i2), r, d2), al_cons(al_list(int64_t{187}, al_nth(int64_t{1}, i1), al_nth(int64_t{2}, i1), r, d1), acc))
    );
  } else if (al_is_pair(al_tail(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_head(xs);
      const auto i1 = al_nth(int64_t{1}, xs);
      return al_and(
        (al_head(i0) == int64_t{77}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{3}, i0) == int64_t{10}),
            [&]() -> AlVal {
              return al_and(
                (al_head(i1) == int64_t{23}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{1}, i1) == al_nth(int64_t{1}, i0)),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_nth(int64_t{1}, i0) == int64_t{4})),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_nth(int64_t{2}, i0) == int64_t{4})),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_nth(int64_t{2}, i1) == al_nth(int64_t{1}, i0))),
                                [&]() -> AlVal {
                                  return xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(al_tail(xs))));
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
    const auto i0 = al_head(xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto d = al_nth(int64_t{1}, i0);
    const auto s = al_nth(int64_t{2}, i0);
    const auto r = al_nth(int64_t{2}, i1);
    return xa_fs_x64_peep_mul10(
      al_tail(al_tail(xs)),
      al_cons(al_list(int64_t{148}, d, r, d, int64_t{1}, int64_t{0}), al_cons(al_list(int64_t{148}, d, s, s, int64_t{2}, int64_t{0}), acc))
    );
  } else if (al_is_pair(al_tail(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_head(xs);
      const auto i1 = al_nth(int64_t{1}, xs);
      return al_and(
        (al_head(i0) == int64_t{35}),
        [&]() -> AlVal {
          return al_and(
            (al_head(i1) == int64_t{34}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{1}, i0) == al_nth(int64_t{1}, i1)),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{2}, i0) == int64_t{3}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, i1) == int64_t{3}),
                        [&]() -> AlVal {
                          return xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(al_tail(xs))));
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
    return xa_fs_x64_peep_mul10(
      al_tail(al_tail(xs)),
      al_cons(al_list(int64_t{31}, al_nth(int64_t{1}, al_head(xs)), int64_t{-8}), acc)
    );
  } else if (al_is_pair(al_tail(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_head(xs);
      const auto i1 = al_nth(int64_t{1}, xs);
      return al_and(
        (al_head(i0) == int64_t{34}),
        [&]() -> AlVal {
          return al_and(
            (al_head(i1) == int64_t{12}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{1}, i0) == al_nth(int64_t{1}, i1)),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{2}, i0) == int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, i1) == int64_t{1}),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_nth(int64_t{1}, i0) == int64_t{4})),
                            [&]() -> AlVal {
                              return xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(al_tail(xs))));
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
    const auto r = al_nth(int64_t{1}, al_head(xs));
    return xa_fs_x64_peep_mul10(
      al_tail(al_tail(xs)),
      al_cons(al_list(int64_t{148}, r, r, r, int64_t{0}, int64_t{-1}), acc)
    );
  } else if ((((al_head(al_head(xs)) == int64_t{28}) &&
        (al_nth(int64_t{1}, al_head(xs)) == al_nth(int64_t{2}, al_head(xs)))) ||
      ((al_head(al_head(xs)) == int64_t{10}) && (al_nth(int64_t{2}, al_head(xs)) == int64_t{0}))) &&
    (xa_list_len(xs) >= int64_t{8}) &&
    al_truthy([&]() -> AlVal {
      const auto r = al_nth(int64_t{1}, al_head(xs));
      const auto i1 = al_nth(int64_t{1}, xs);
      const auto i2 = al_nth(int64_t{2}, xs);
      const auto i3 = al_nth(int64_t{3}, xs);
      const auto i4 = al_nth(int64_t{4}, xs);
      const auto i5 = al_nth(int64_t{5}, xs);
      const auto i6 = al_nth(int64_t{6}, xs);
      const auto tail7 = al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(xs)))))));
      const auto i7 = al_head(tail7);
      return al_and(
        (al_head(i1) == int64_t{140}),
        [&]() -> AlVal {
          return al_and(
            (al_equal(al_nth(int64_t{1}, i1), "ne") || al_equal(al_nth(int64_t{1}, i1), "nz")),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{2}, i1) == r),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(i2) == int64_t{141}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{1}, i2) == r),
                        [&]() -> AlVal {
                          return al_and(
                            (al_head(i3) == int64_t{1}),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_nth(int64_t{1}, i3) == r)),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_nth(int64_t{2}, i3) == r)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_head(i4) == int64_t{61}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (al_nth(int64_t{1}, i4) == al_nth(int64_t{1}, i3)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (((al_head(i5) == int64_t{28}) &&
                                                    (al_nth(int64_t{1}, i5) == r) &&
                                                    (al_nth(int64_t{2}, i5) == r)) ||
                                                  ((al_head(i5) == int64_t{10}) &&
                                                    (al_nth(int64_t{1}, i5) == r) &&
                                                    (al_nth(int64_t{2}, i5) == int64_t{0}))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (al_head(i6) == int64_t{1}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (al_nth(int64_t{1}, i6) == r),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_nth(int64_t{2}, i6) == r)),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_is_pair(i7),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (al_head(i7) == int64_t{76}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        (al_equal(al_nth(int64_t{1}, i7), "e") ||
                                                                          al_equal(al_nth(int64_t{1}, i7), "ne") ||
                                                                          al_equal(al_nth(int64_t{1}, i7), "z") ||
                                                                          al_equal(al_nth(int64_t{1}, i7), "nz")),
                                                                        [&]() -> AlVal {
                                                                          return xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(tail7)));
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
    return xa_fs_x64_peep_mul10(al_tail(al_tail(al_tail(xs))), acc);
  } else if ((al_head(al_head(xs)) == int64_t{31}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{255}) &&
    al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(xs))))) {
    return xa_fs_x64_peep_mul10(
      al_tail(xs),
      al_cons(al_list(int64_t{141}, al_nth(int64_t{1}, al_head(xs))), acc)
    );
  } else if ((al_head(al_head(xs)) == int64_t{33}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{-1}) &&
    al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_tail(xs))))) {
    return xa_fs_x64_peep_mul10(
      al_tail(xs),
      al_cons(al_list(int64_t{62}, al_nth(int64_t{1}, al_head(xs))), acc)
    );
  } else {
    return xa_fs_x64_peep_mul10(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
/// Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
// local
[[nodiscard]] AlVal xa_fs_x64_oob_stub_tail(auto xs) {
  if (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(xs), sexp(int64_t{9}, "rt_prim_oob")) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{75}))) {
    return al_tail(al_tail(xs));
  } else if (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(xs), sexp(int64_t{12}, int64_t{4}, int64_t{8})) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{9}, "rt_prim_oob")) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{75}))) {
    return al_tail(al_tail(al_tail(xs)));
  } else if (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_tail(al_tail(al_tail(xs)))) &&
    al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5})) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{9}, "rt_prim_oob")) &&
    al_equal(al_nth(int64_t{3}, xs), sexp(int64_t{75}))) {
    return al_tail(al_tail(al_tail(al_tail(xs))));
  } else {
    return al_sym("no");
  }
}

/// Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active).
// local
[[nodiscard]] AlVal xa_fs_x64_find_oob_lbls(auto xs, auto prev_term, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_truthy(prev_term) &&
      (op == int64_t{0}) &&
      al_is_int(al_nth(int64_t{1}, ins)) &&
      (!(al_eq(xa_fs_x64_oob_stub_tail(r1), al_sym("no"))))) {
      return xa_fs_x64_find_oob_lbls(
        xa_fs_x64_oob_stub_tail(r1),
        true,
        al_put(m, al_nth(int64_t{1}, ins), true)
      );
    } else {
      return xa_fs_x64_find_oob_lbls(
        r1,
        ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{75})),
        m
      );
    }
  }
}

/// Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs.
// local
[[nodiscard]] AlVal xa_fs_x64_fold_inline_oob(auto xs, auto oob_m, auto prev_term, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_truthy(prev_term) &&
      (op == int64_t{0}) &&
      al_is_int(al_nth(int64_t{1}, ins)) &&
      al_has(oob_m, al_nth(int64_t{1}, ins))) {
      return xa_fs_x64_fold_inline_oob(xa_fs_x64_oob_stub_tail(r1), oob_m, true, acc);
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(oob_m, al_nth(int64_t{2}, ins))) {
      return xa_fs_x64_fold_inline_oob(
        r1,
        oob_m,
        nullptr,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), "rt_prim_oob"), acc)
      );
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(oob_m, al_nth(int64_t{1}, ins))) {
      return xa_fs_x64_fold_inline_oob(
        r1,
        oob_m,
        true,
        al_cons(al_list(int64_t{7}, "rt_prim_oob"), acc)
      );
    } else {
      return xa_fs_x64_fold_inline_oob(
        r1,
        oob_m,
        ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{75})),
        al_cons(ins, acc)
      );
    }
  }
}

/// Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub.
// local
[[nodiscard]] AlVal xa_fs_x64_ret_stub(auto xs, auto k, auto acc) {
  if (al_is_null(xs) || (k > int64_t{10})) {
    return nullptr;
  } else if (al_equal(al_head(xs), sexp(int64_t{21}))) {
    return al_cons(al_reverse(al_cons(sexp(int64_t{21}), acc)), al_tail(xs));
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{75}));
  }())) {
    return nullptr;
  } else {
    return xa_fs_x64_ret_stub(al_tail(xs), al_fx_add(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
/// Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
// local
[[nodiscard]] AlVal xa_fs_x64_find_dup_rets(auto xs, auto prev_term, auto seen_m, auto dup_m) {
  if (al_is_null(xs)) {
    return dup_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) && al_is_int(al_nth(int64_t{1}, ins))) {
      const auto st = xa_fs_x64_ret_stub(r1, int64_t{0}, nullptr);
      if (al_is_null(st)) {
        return xa_fs_x64_find_dup_rets(r1, nullptr, seen_m, dup_m);
      } else {
        const auto key = al_format_sexp(al_head(st));
        const auto lbl = al_nth(int64_t{1}, ins);
        if (al_truthy(prev_term) && al_has(seen_m, key)) {
          return xa_fs_x64_find_dup_rets(
            al_tail(st),
            true,
            seen_m,
            al_put(dup_m, lbl, al_get(seen_m, key))
          );
        } else if (!(al_has(seen_m, key))) {
          return xa_fs_x64_find_dup_rets(al_tail(st), true, al_put(seen_m, key, lbl), dup_m);
        } else {
          return xa_fs_x64_find_dup_rets(al_tail(st), true, seen_m, dup_m);
        }
      }
    } else {
      return xa_fs_x64_find_dup_rets(
        r1,
        ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{75})),
        seen_m,
        dup_m
      );
    }
  }
}

/// Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs.
// local
[[nodiscard]] AlVal xa_fs_x64_merge_dup_rets(auto xs, auto dup_m, auto prev_term, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_truthy(prev_term) &&
      (op == int64_t{0}) &&
      al_is_int(al_nth(int64_t{1}, ins)) &&
      al_has(dup_m, al_nth(int64_t{1}, ins))) {
      const auto st = xa_fs_x64_ret_stub(r1, int64_t{0}, nullptr);
      return xa_fs_x64_merge_dup_rets(
        al_if(al_is_null(st), [&]() { return r1; }, [&]() { return al_tail(st); }),
        dup_m,
        true,
        acc
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(dup_m, al_nth(int64_t{2}, ins))) {
      return xa_fs_x64_merge_dup_rets(
        r1,
        dup_m,
        nullptr,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_get(dup_m, al_nth(int64_t{2}, ins))), acc)
      );
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(dup_m, al_nth(int64_t{1}, ins))) {
      const auto tgt = al_get(dup_m, al_nth(int64_t{1}, ins));
      if (al_is_pair(r1) &&
        (al_head(al_head(r1)) == int64_t{0}) &&
        al_equal(al_nth(int64_t{1}, al_head(r1)), tgt)) {
        return xa_fs_x64_merge_dup_rets(r1, dup_m, nullptr, acc);
      } else {
        return xa_fs_x64_merge_dup_rets(r1, dup_m, true, al_cons(al_list(int64_t{7}, tgt), acc));
      }
    } else {
      return xa_fs_x64_merge_dup_rets(
        r1,
        dup_m,
        ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{75})),
        al_cons(ins, acc)
      );
    }
  }
}

/// Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide).
// local
[[nodiscard]] AlVal xa_fs_x64_max_lbl(auto xs, auto mx) {
  if (al_is_null(xs)) {
    return mx;
  } else {
    const auto ins = al_head(xs);
    return xa_fs_x64_max_lbl(
      al_tail(xs),
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{0}) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{1}, ins) > mx)) {
          return al_nth(int64_t{1}, ins);
        } else {
          return mx;
        }
      }()
    );
  }
}

/// Find the maximum integer local label across all x86-64 leaf IR lists in `irs`.
// local
[[nodiscard]] AlVal xa_fs_x64_max_lbl_all(auto irs, auto mx) {
  if (al_is_null(irs)) {
    return mx;
  } else {
    return xa_fs_x64_max_lbl_all(al_tail(irs), xa_fs_x64_max_lbl(al_head(irs), mx));
  }
}

/// Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
/// so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
// local
[[nodiscard]] AlVal xa_fs_x64_label_fallthrough_rets(auto xs, auto next_lbl, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), next_lbl);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_is_pair(r1) &&
      (!(al_head(al_head(r1)) == int64_t{0})) &&
      (!(al_is_null(xa_fs_x64_ret_stub(r1, int64_t{0}, nullptr))))) {
      return xa_fs_x64_label_fallthrough_rets(
        r1,
        al_fx_add(next_lbl, int64_t{1}),
        al_cons(al_list(int64_t{0}, next_lbl), al_cons(ins, acc))
      );
    } else {
      return xa_fs_x64_label_fallthrough_rets(r1, next_lbl, al_cons(ins, acc));
    }
  }
}

/// True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline.
// local
[[nodiscard]] AlVal xa_fs_x64_tramp_op_p(auto op) {
  return ((op == int64_t{1}) ||
    (op == int64_t{4}) ||
    (op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{14}) ||
    (op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{163}));
}

/// True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string).
// local
[[nodiscard]] AlVal xa_fs_x64_loc_lbl_p(auto l, auto entry) {
  return (al_is_int(l) ||
    (al_is_str(l) && (!(al_equal(l, entry))) && (!(al_equal(l, "rt_prim_oob")))));
}

/// Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`.
// local
[[nodiscard]] AlVal xa_fs_x64_tramp_body(auto xs, auto lbl, auto entry, auto n, auto acc) {
  if (al_is_null(xs) || (n > int64_t{2})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((n > int64_t{0}) &&
      ((op == int64_t{7}) || (op == int64_t{8})) &&
      al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{1}, ins), entry)) &&
      (!(al_equal(al_nth(int64_t{1}, ins), lbl)))) {
      return al_cons(al_reverse(acc), al_nth(int64_t{1}, ins));
    } else if (al_truthy(xa_fs_x64_tramp_op_p(op))) {
      return xa_fs_x64_tramp_body(
        al_tail(xs),
        lbl,
        entry,
        al_fx_add(n, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines.
// local
[[nodiscard]] AlVal xa_fs_x64_find_tramps(auto xs, auto entry, auto tm) {
  if (al_is_null(xs)) {
    return tm;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if ((al_head(ins) == int64_t{0}) &&
      al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{1}, ins), entry))) {
      const auto tb = xa_fs_x64_tramp_body(r1, al_nth(int64_t{1}, ins), entry, int64_t{0}, nullptr);
      return xa_fs_x64_find_tramps(
        r1,
        entry,
        al_if(al_is_null(tb), [&]() { return tm; }, [&]() { return al_put(tm, al_nth(int64_t{1}, ins), tb); })
      );
    } else {
      return xa_fs_x64_find_tramps(r1, entry, tm);
    }
  }
}

/// Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump.
// local
[[nodiscard]] AlVal xa_fs_x64_thread_jmps(auto xs, auto tm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(tm, al_nth(int64_t{1}, ins))) {
      const auto tb = al_get(tm, al_nth(int64_t{1}, ins));
      const auto ops = al_head(tb);
      const auto tgt = al_tail(tb);
      return xa_fs_x64_thread_jmps(
        r1,
        tm,
        al_cons(al_list(int64_t{7}, tgt), xa_rev_prepend(ops, acc))
      );
    } else {
      return xa_fs_x64_thread_jmps(r1, tm, al_cons(ins, acc));
    }
  }
}

/// Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`.
// local
[[nodiscard]] AlVal xa_fs_x64_find_latches(auto xs, auto entry, auto lm) {
  if (al_is_null(xs)) {
    return lm;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if ((al_head(ins) == int64_t{0}) &&
      al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{1}, ins), entry)) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_is_pair(al_tail(al_tail(r1)))) {
      const auto cins = al_head(r1);
      const auto cop = al_head(cins);
      const auto jins = al_head(al_tail(r1));
      const auto jop = al_head(jins);
      const auto eins = al_head(al_tail(al_tail(r1)));
      if (((cop == int64_t{10}) || (cop == int64_t{22}) || (cop == int64_t{28})) &&
        ((jop == int64_t{5}) || (jop == int64_t{6})) &&
        al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, jins))) &&
        al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{2}, jins), entry)) &&
        (al_head(eins) == int64_t{0}) &&
        al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{1}, eins), entry))) {
        return xa_fs_x64_find_latches(
          r1,
          entry,
          al_put(lm, al_nth(int64_t{1}, ins), al_list(
            cins,
            al_nth(int64_t{1}, jins),
            al_nth(int64_t{2}, jins),
            al_nth(int64_t{1}, eins)
          ))
        );
      } else {
        return xa_fs_x64_find_latches(r1, entry, lm);
      }
    } else {
      return xa_fs_x64_find_latches(r1, entry, lm);
    }
  }
}

/// Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`.
// local
[[nodiscard]] AlVal xa_fs_x64_next_lbl(auto xs, auto entry) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto op = al_head(al_head(xs));
    if ((op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_fs_x64_next_lbl(al_tail(xs), entry);
    } else if ((op == int64_t{0}) &&
      al_truthy(xa_fs_x64_loc_lbl_p(al_nth(int64_t{1}, al_head(xs)), entry))) {
      return al_nth(int64_t{1}, al_head(xs));
    } else {
      return nullptr;
    }
  }
}

/// Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough.
// local
[[nodiscard]] AlVal xa_fs_x64_invert_prehead(auto xs, auto entry, auto lm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(lm, al_nth(int64_t{1}, ins))) {
      const auto lat = al_get(lm, al_nth(int64_t{1}, ins));
      const auto nl = xa_fs_x64_next_lbl(r1, entry);
      if ((!al_is_null(nl)) && al_equal(nl, al_nth(int64_t{2}, lat))) {
        return xa_fs_x64_invert_prehead(
          r1,
          entry,
          lm,
          al_cons(al_list(
            int64_t{5},
            xa_be_x64_invert_cc(al_nth(int64_t{1}, lat)),
            al_nth(int64_t{3}, lat)
          ), al_cons(al_nth(int64_t{0}, lat), acc))
        );
      } else {
        return xa_fs_x64_invert_prehead(r1, entry, lm, al_cons(ins, acc));
      }
    } else {
      return xa_fs_x64_invert_prehead(r1, entry, lm, al_cons(ins, acc));
    }
  }
}

/// Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`.
// local
[[nodiscard]] AlVal xa_fs_x64_o2_clean(auto ir, auto ext_trap_p, auto next_lbl) {
  const auto a = xa_fs_x64_peep_mul10(ir, nullptr);
  const auto b = [&]() -> AlVal {
    if (al_truthy(ext_trap_p)) {
      return a;
    } else {
      const auto om = xa_fs_x64_find_oob_lbls(a, nullptr, AlMap{});
      if (al_len(om) == int64_t{0}) {
        return a;
      } else {
        return xa_fs_x64_fold_inline_oob(a, om, nullptr, nullptr);
      }
    }
  }();
  const auto lr = xa_fs_x64_label_fallthrough_rets(b, next_lbl, nullptr);
  const auto b1 = al_head(lr);
  const auto nl1 = al_tail(lr);
  const auto dm = xa_fs_x64_find_dup_rets(b1, nullptr, AlMap{}, AlMap{});
  if (al_len(dm) == int64_t{0}) {
    return al_cons(b, next_lbl);
  } else {
    return al_cons(xa_fs_x64_merge_dup_rets(b1, dm, nullptr, nullptr), nl1);
  }
}

/// Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR.
// local
[[nodiscard]] AlVal xa_fs_x64_o2_post_norm(auto ir) {
  const auto entry = al_if((al_is_pair(ir) && (al_head(al_head(ir)) == int64_t{0})), [&]() { return al_nth(int64_t{1}, al_head(ir)); }, [&]() { return ""; });
  const auto tm = xa_fs_x64_find_tramps(ir, entry, AlMap{});
  const auto a = al_if((al_len(tm) == int64_t{0}), [&]() { return ir; }, [&]() { return xa_fs_x64_thread_jmps(ir, tm, nullptr); });
  const auto lm = xa_fs_x64_find_latches(a, entry, AlMap{});
  if (al_len(lm) == int64_t{0}) {
    return a;
  } else {
    return xa_fs_x64_invert_prehead(a, entry, lm, nullptr);
  }
}

/// Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
/// independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
// local
[[nodiscard]] AlVal xa_fs_x64_prep_leaves(auto irs, auto cmod, auto o2_p, auto ext_trap_p, auto leaf_align, auto next_lbl, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else {
    const auto ir0 = al_head(irs);
    const auto cr = al_if(al_truthy(o2_p), [&]() { return xa_fs_x64_o2_clean(xa_peephole_o2(ir0), ext_trap_p, next_lbl); }, [&]() { return al_cons(xa_peephole_for_mod(ir0, cmod), next_lbl); });
    const auto ir1 = al_head(cr);
    const auto nl1 = al_tail(cr);
    const auto keep_a16 = al_and(o2_p, [&]() -> AlVal { return (leaf_align >= int64_t{16}); });
    const auto ir2a = xa_be_x64_peep_keep_call_trap(
      xa_fs_x64_strip_align(xa_norm_insts(ir1), keep_a16, nullptr),
      ext_trap_p
    );
    const auto ir2 = al_if(al_truthy(o2_p), [&]() { return xa_fs_x64_o2_post_norm(ir2a); }, [&]() { return ir2a; });
    const auto rel = xa_relax_code_chunk(ir2, int64_t{0}, int64_t{0}, nullptr);
    return xa_fs_x64_prep_leaves(
      al_tail(irs),
      cmod,
      o2_p,
      ext_trap_p,
      leaf_align,
      nl1,
      al_cons(al_cons(al_nth(int64_t{0}, rel), al_nth(int64_t{2}, rel)), acc)
    );
  }
}

/// Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list.
// local
[[nodiscard]] AlVal xa_fs_a64_strip_align(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(al_head(xs));
    if (al_eq(op, al_sym("align8")) ||
      al_eq(op, al_sym("align16")) ||
      al_eq(op, al_sym("align32"))) {
      return xa_fs_a64_strip_align(al_tail(xs), acc);
    } else {
      return xa_fs_a64_strip_align(al_tail(xs), al_cons(al_head(xs), acc));
    }
  }
}

/// Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise).
// local
[[nodiscard]] AlVal xa_fs_a64_inst_size(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return int64_t{8};
  } else {
    return int64_t{4};
  }
}

/// Sum exact byte lengths of all instructions in an AArch64 leaf IR list.
// local
[[nodiscard]] AlVal xa_fs_a64_inst_bytes(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_fs_a64_inst_bytes(al_tail(xs), al_fx_add(acc, xa_fs_a64_inst_size(al_head(xs))));
  }
}

/// Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes.
// local
[[nodiscard]] AlVal xa_fs_a64_prep_leaves(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else {
    const auto ir1 = xa_fs_a64_strip_align(al_head(irs), nullptr);
    return xa_fs_a64_prep_leaves(
      al_tail(irs),
      al_cons(al_cons(xa_fs_a64_inst_bytes(ir1, int64_t{0}), ir1), acc)
    );
  }
}

/// True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`.
// local
[[nodiscard]] AlVal xa_fs_ir_uses_oob_p(auto xs, auto is_x64) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto hit = [&]() -> AlVal {
      if (al_truthy(is_x64)) {
        return ((((op == int64_t{5}) || (op == int64_t{6})) &&
            al_equal(al_nth(int64_t{2}, ins), "rt_prim_oob")) ||
          (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) &&
            al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")));
      } else {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl"))) {
          return al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob");
        } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
          return al_equal(al_nth(int64_t{2}, ins), "rt_prim_oob");
        } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
          return al_equal(al_nth(int64_t{3}, ins), "rt_prim_oob");
        } else {
          return nullptr;
        }
      }
    }();
    if (al_truthy(hit)) {
      return true;
    } else {
      return xa_fs_ir_uses_oob_p(al_tail(xs), is_x64);
    }
  }
}

/// Scan all leaf IR lists for any `"rt_prim_oob"` reference.
// local
[[nodiscard]] AlVal xa_fs_any_oob_p(auto prepped, auto is_x64) {
  if (al_is_null(prepped)) {
    return nullptr;
  } else if (al_truthy(xa_fs_ir_uses_oob_p(al_tail(al_head(prepped)), is_x64))) {
    return true;
  } else {
    return xa_fs_any_oob_p(al_tail(prepped), is_x64);
  }
}

/// Build `k` consecutive AArch64 `(nop)` instructions onto `acc`.
// local
[[nodiscard]] AlVal xa_fs_a64_nops(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_fs_a64_nops(al_fx_sub(k, int64_t{1}), al_cons(sexp(al_sym("nop")), acc));
  }
}

/// Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
[[nodiscard]] AlVal xa_fs_x64_shift_lbls(auto xs, auto base, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ins1 = [&]() -> AlVal {
      if (((op == int64_t{0}) || (op == int64_t{7}) || (op == int64_t{8})) &&
        al_is_int(al_nth(int64_t{1}, ins))) {
        return al_list(op, al_fx_add(al_nth(int64_t{1}, ins), base));
      } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_is_int(al_nth(int64_t{2}, ins))) {
        return al_list(op, al_nth(int64_t{1}, ins), al_fx_add(al_nth(int64_t{2}, ins), base));
      } else {
        return ins;
      }
    }();
    return xa_fs_x64_shift_lbls(al_tail(xs), base, al_cons(ins1, acc));
  }
}

/// Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
[[nodiscard]] AlVal xa_fs_a64_shift_lbls(auto xs, auto base, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ins1 = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
        if (al_is_int(al_nth(int64_t{1}, ins))) {
          return al_list(op, al_fx_add(al_nth(int64_t{1}, ins), base));
        } else {
          return ins;
        }
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
        if (al_is_int(al_nth(int64_t{2}, ins))) {
          return al_list(op, al_nth(int64_t{1}, ins), al_fx_add(al_nth(int64_t{2}, ins), base));
        } else {
          return ins;
        }
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
        if (al_is_int(al_nth(int64_t{3}, ins))) {
          return al_list(
            op,
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_fx_add(al_nth(int64_t{3}, ins), base)
          );
        } else {
          return ins;
        }
      } else {
        return ins;
      }
    }();
    return xa_fs_a64_shift_lbls(al_tail(xs), base, al_cons(ins1, acc));
  }
}

/// Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
/// Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
// local
[[nodiscard]] AlVal xa_fs_layout_leaves(auto prepped, auto leaves, auto isa, auto leaf_align, auto priv_m, auto idx, auto cur_off, auto flat_rev, auto lay_rev) {
  if (al_is_null(prepped) && al_is_null(leaves)) {
    return al_list(al_reverse(flat_rev), al_reverse(lay_rev), cur_off);
  } else if (al_is_null(prepped) || al_is_null(leaves)) {
    throw std::runtime_error(al_str("freestanding: leaf count mismatch between compiled IR and source metadata"));
  } else {
    const auto is_x64 = al_equal(isa, "x86-64");
    const auto p = al_head(prepped);
    const auto exact_sz = al_head(p);
    const auto lbase = al_fx_mul(idx, int64_t{100000});
    const auto ir = [&]() -> AlVal {
      if (lbase == int64_t{0}) {
        return al_tail(p);
      } else if (al_truthy(is_x64)) {
        return xa_fs_x64_shift_lbls(al_tail(p), lbase, nullptr);
      } else {
        return xa_fs_a64_shift_lbls(al_tail(p), lbase, nullptr);
      }
    }();
    const auto lf = al_head(leaves);
    const auto raw = al_nth(int64_t{0}, lf);
    const auto emit = al_nth(int64_t{1}, lf);
    const auto mir_nm = al_if(al_truthy(is_x64), [&]() { return al_cat("xfn:", raw); }, [&]() { return raw; });
    const auto rem = al_if((cur_off == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_mod(cur_off, leaf_align); });
    const auto pad = al_if((rem == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(leaf_align, rem); });
    const auto start_off = al_fx_add(cur_off, pad);
    const auto flat1 = [&]() -> AlVal {
      if (pad == int64_t{0}) {
        return flat_rev;
      } else if (al_truthy(is_x64)) {
        return al_cons(al_list(int64_t{48}, xa_obj_chunks_str(xa_push_nops_raw(pad, nullptr))), flat_rev);
      } else {
        return xa_fs_a64_nops(al_shr(pad, int64_t{2}), flat_rev);
      }
    }();
    const auto flat2 = xa_rev_prepend(ir, flat1);
    const auto ent = al_list(
      raw,
      mir_nm,
      emit,
      start_off,
      exact_sz,
      al_nth(int64_t{3}, lf),
      al_nth(int64_t{4}, lf),
      al_get(priv_m, raw)
    );
    return xa_fs_layout_leaves(
      al_tail(prepped),
      al_tail(leaves),
      isa,
      leaf_align,
      priv_m,
      al_fx_add(idx, int64_t{1}),
      al_fx_add(start_off, exact_sz),
      flat2,
      al_cons(ent, lay_rev)
    );
  }
}

/// Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
/// for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
// local
[[nodiscard]] AlVal xa_fs_x64_enc_ext_loop(auto xs, auto pos, auto lbls, auto trap_sym, auto chunks_acc, auto trels_acc, auto r4_acc) {
  if (al_is_null(xs)) {
    return al_list(xa_obj_chunks_str(chunks_acc), al_reverse(trels_acc), al_reverse(r4_acc));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{0}) {
      return xa_fs_x64_enc_ext_loop(r1, pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc);
    } else if (op == int64_t{48}) {
      const auto s = al_nth(int64_t{1}, ins);
      return xa_fs_x64_enc_ext_loop(
        r1,
        al_fx_add(pos, al_len(s)),
        lbls,
        trap_sym,
        al_cons(s, chunks_acc),
        trels_acc,
        r4_acc
      );
    } else if ((op == int64_t{9}) && al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")) {
      if (!(al_is_pair(r1) && al_equal(al_head(r1), sexp(int64_t{75})))) {
        throw std::runtime_error(al_str("freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode"));
      } else {
        const auto off = al_fx_add(pos, int64_t{1});
        const auto call_ud2 = al_bytes_concat(al_list(
          al_bytes_byte(int64_t{232}),
          al_bytes_u32(int64_t{0}),
          al_bytes_byte(int64_t{15}),
          al_bytes_byte(int64_t{11})
        ));
        const auto tr = xa_obj_mk_treloc(
          off,
          al_sym("x64-plt32"),
          al_sym("ext"),
          trap_sym,
          int64_t{0},
          al_fx_add(pos, int64_t{5})
        );
        const auto r4 = al_list(off, int64_t{4}, trap_sym, int64_t{-4});
        return xa_fs_x64_enc_ext_loop(
          al_tail(r1),
          al_fx_add(pos, int64_t{7}),
          lbls,
          trap_sym,
          al_cons(call_ud2, chunks_acc),
          al_cons(tr, trels_acc),
          al_cons(r4, r4_acc)
        );
      }
    } else {
      const auto sz = xa_inst_size(ins, pos);
      return xa_fs_x64_enc_ext_loop(
        r1,
        al_fx_add(pos, sz),
        lbls,
        trap_sym,
        xa_pass2_raw_loop(al_list(ins), pos, int64_t{0}, lbls, chunks_acc),
        trels_acc,
        r4_acc
      );
    }
  }
}

/// Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes.
// local
[[nodiscard]] AlVal xa_fs_x64_verify_ext_relocs(auto r4s, auto code, auto trap_sym) {
  if (al_is_null(r4s)) {
    return true;
  } else {
    const auto r = al_head(r4s);
    const auto off = al_nth(int64_t{0}, r);
    const auto rt = al_nth(int64_t{1}, r);
    const auto sym = al_nth(int64_t{2}, r);
    const auto add = al_nth(int64_t{3}, r);
    if ((rt == int64_t{4}) &&
      al_equal(sym, trap_sym) &&
      (add == int64_t{-4}) &&
      (off >= int64_t{1}) &&
      (al_fx_add(off, int64_t{6}) <= al_len(code)) &&
      (al_at(code, al_fx_sub(off, int64_t{1})) == int64_t{232}) &&
      (al_at(code, off) == int64_t{0}) &&
      (al_at(code, al_fx_add(off, int64_t{1})) == int64_t{0}) &&
      (al_at(code, al_fx_add(off, int64_t{2})) == int64_t{0}) &&
      (al_at(code, al_fx_add(off, int64_t{3})) == int64_t{0}) &&
      (al_at(code, al_fx_add(off, int64_t{4})) == int64_t{15}) &&
      (al_at(code, al_fx_add(off, int64_t{5})) == int64_t{11})) {
      return xa_fs_x64_verify_ext_relocs(al_tail(r4s), code, trap_sym);
    } else {
      throw std::runtime_error(al_str("freestanding: x86-64 external trap relocation site-opcode binding check failed"));
    }
  }
}

/// Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`.
// local
[[nodiscard]] AlVal xa_fs_a64_enc_ext_loop(auto xs, auto pos, auto lbls, auto trap_sym, auto chunks_acc, auto trels_acc, auto r4_acc) {
  if (al_is_null(xs)) {
    return al_list(xa_obj_chunks_str(chunks_acc), al_reverse(trels_acc), al_reverse(r4_acc));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_fs_a64_enc_ext_loop(al_tail(xs), pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc);
    } else if (al_eq(op, al_sym("bl")) && al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")) {
      const auto tr = xa_obj_mk_treloc(
        pos,
        al_sym("a64-call26"),
        al_sym("ext"),
        trap_sym,
        int64_t{0},
        al_fx_add(pos, int64_t{4})
      );
      const auto r4 = al_list(pos, int64_t{283}, trap_sym, int64_t{0});
      return xa_fs_a64_enc_ext_loop(
        al_tail(xs),
        al_fx_add(pos, int64_t{4}),
        lbls,
        trap_sym,
        al_cons(al_bytes_u32(int64_t{2483027968LL}), chunks_acc),
        al_cons(tr, trels_acc),
        al_cons(r4, r4_acc)
      );
    } else {
      const auto isz = xa_fs_a64_inst_size(ins);
      return xa_fs_a64_enc_ext_loop(
        al_tail(xs),
        al_fx_add(pos, isz),
        lbls,
        trap_sym,
        xa_be_a64_encode_loop(al_list(ins), pos, int64_t{0}, lbls, chunks_acc),
        trels_acc,
        r4_acc
      );
    }
  }
}

/// Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes.
// local
[[nodiscard]] AlVal xa_fs_a64_verify_ext_relocs(auto r4s, auto code, auto trap_sym) {
  if (al_is_null(r4s)) {
    return true;
  } else {
    const auto r = al_head(r4s);
    const auto off = al_nth(int64_t{0}, r);
    const auto rt = al_nth(int64_t{1}, r);
    const auto sym = al_nth(int64_t{2}, r);
    const auto add = al_nth(int64_t{3}, r);
    if ((rt == int64_t{283}) &&
      al_equal(sym, trap_sym) &&
      (add == int64_t{0}) &&
      (off >= int64_t{0}) &&
      (al_fx_add(off, int64_t{8}) <= al_len(code)) &&
      al_equal(al_sub(code, off, al_fx_add(off, int64_t{4})), al_bytes_u32(int64_t{2483027968LL})) &&
      al_equal(al_sub(code, al_fx_add(off, int64_t{4}), al_fx_add(off, int64_t{8})), al_bytes_u32(int64_t{3558866944LL}))) {
      return xa_fs_a64_verify_ext_relocs(al_tail(r4s), code, trap_sym);
    } else {
      throw std::runtime_error(al_str("freestanding: AArch64 external trap relocation site-opcode binding check failed"));
    }
  }
}

/// Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
/// on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
/// Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
// local
[[nodiscard]] AlVal xa_fs_encode_authoritative(auto flat_ir, auto total_sz, auto isa, auto leaf_align, auto has_oob, auto trap_mode, auto trap_sym) {
  const auto is_x64 = al_equal(isa, "x86-64");
  const auto ext_p = al_and(has_oob, [&]() -> AlVal { return (!(al_eq(trap_mode, al_sym("inline")))); });
  const auto oob_off = al_if((al_truthy(has_oob) && al_eq(trap_mode, al_sym("inline"))), [&]() { return total_sz; }, [&]() { return nullptr; });
  const auto full_ir = [&]() -> AlVal {
    if (al_truthy(has_oob) && al_eq(trap_mode, al_sym("inline"))) {
      return xa_append_fast(
        flat_ir,
        [&]() -> AlVal {
          if (al_truthy(is_x64)) {
            return al_list(
              al_list(int64_t{0}, "rt_prim_oob"),
              al_list(int64_t{48}, al_cat(al_bytes_byte(int64_t{15}), al_bytes_byte(int64_t{11})))
            );
          } else {
            return sexp(sexp(al_sym("lbl"), "rt_prim_oob"), sexp(al_sym("brk"), int64_t{1}));
          }
        }()
      );
    } else {
      return flat_ir;
    }
  }();
  const auto exp_sz = al_if(al_is_null(oob_off), [&]() { return total_sz; }, [&]() { return al_fx_add(total_sz, (al_truthy(is_x64) ? int64_t{2} : int64_t{4})); });
  const auto b1 = int64_t{33554432};
  const auto b2 = al_fx_add(int64_t{1107296256}, leaf_align);
  if (al_truthy(is_x64) && (!al_truthy(ext_p))) {
    const auto p1 = xa_pass1_loop(full_ir, int64_t{0}, b1, AlMap{});
    const auto p2 = xa_pass1_loop(full_ir, int64_t{0}, b2, AlMap{});
    const auto c1 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, int64_t{0}, b1, al_tail(p1), nullptr));
    const auto c2 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, int64_t{0}, b2, al_tail(p2), nullptr));
    if (!(al_equal(c1, c2))) {
      throw std::runtime_error(al_str("freestanding: x86-64 two-base position-independence parity mismatch"));
    } else if (!(al_len(c1) == exp_sz)) {
      throw std::runtime_error(al_str("freestanding: x86-64 encoded code length diverged from layout"));
    } else {
      return al_list(c1, nullptr, nullptr, oob_off);
    }
  } else if (al_truthy(is_x64) && al_truthy(ext_p)) {
    const auto p0 = xa_pass1_loop(full_ir, int64_t{0}, int64_t{0}, AlMap{});
    const auto er = xa_fs_x64_enc_ext_loop(
      full_ir,
      int64_t{0},
      al_tail(p0),
      trap_sym,
      nullptr,
      nullptr,
      nullptr
    );
    const auto c1 = al_nth(int64_t{0}, er);
    if (!(al_len(c1) == exp_sz)) {
      throw std::runtime_error(al_str("freestanding: x86-64 external-trap code length diverged from layout"));
    } else {
      [[maybe_unused]] const auto _v = xa_fs_x64_verify_ext_relocs(al_nth(int64_t{2}, er), c1, trap_sym);
      return al_list(c1, al_nth(int64_t{1}, er), al_nth(int64_t{2}, er), nullptr);
    }
  } else if ((!al_truthy(is_x64)) && (!al_truthy(ext_p))) {
    const auto l1 = xa_be_a64_layout_code_fixpoint(full_ir, int64_t{0}, b1);
    const auto l2 = xa_be_a64_layout_code_fixpoint(full_ir, int64_t{0}, b2);
    [[maybe_unused]] const auto _nd = [&]() -> AlVal {
      if (al_equal(full_ir, al_nth(int64_t{2}, l1)) && al_equal(full_ir, al_nth(int64_t{2}, l2))) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: AArch64 branch relaxation drifted from verified MIR"));
      }
    }();
    const auto c1 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, int64_t{0}, b1, al_nth(int64_t{1}, l1), nullptr));
    const auto c2 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, int64_t{0}, b2, al_nth(int64_t{1}, l2), nullptr));
    if (!(al_equal(c1, c2))) {
      throw std::runtime_error(al_str("freestanding: AArch64 two-base position-independence parity mismatch"));
    } else if (!(al_len(c1) == exp_sz)) {
      throw std::runtime_error(al_str("freestanding: AArch64 encoded code length diverged from layout"));
    } else {
      return al_list(c1, nullptr, nullptr, oob_off);
    }
  } else {
    const auto l0 = xa_be_a64_layout_code_fixpoint(full_ir, int64_t{0}, int64_t{0});
    [[maybe_unused]] const auto _nd = [&]() -> AlVal {
      if (al_equal(full_ir, al_nth(int64_t{2}, l0))) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: AArch64 external-trap branch relaxation drifted from verified MIR"));
      }
    }();
    const auto er = xa_fs_a64_enc_ext_loop(
      full_ir,
      int64_t{0},
      al_nth(int64_t{1}, l0),
      trap_sym,
      nullptr,
      nullptr,
      nullptr
    );
    const auto c1 = al_nth(int64_t{0}, er);
    if (!(al_len(c1) == exp_sz)) {
      throw std::runtime_error(al_str("freestanding: AArch64 external-trap code length diverged from layout"));
    } else {
      [[maybe_unused]] const auto _v = xa_fs_a64_verify_ext_relocs(al_nth(int64_t{2}, er), c1, trap_sym);
      return al_list(c1, al_nth(int64_t{1}, er), al_nth(int64_t{2}, er), nullptr);
    }
  }
}

/// Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes.
// local
[[nodiscard]] AlVal xa_fs_u64_le_loop(auto v, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_fs_u64_le_loop(
      al_div(v, int64_t{256}),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_bytes_byte(al_mod(v, int64_t{256})), acc)
    );
  }
}

/// Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`.
// local
[[nodiscard]] AlVal xa_fs_u64_le(auto v) {
  return xa_fs_u64_le_loop(v, int64_t{8}, nullptr);
}

/// Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`.
// local
[[nodiscard]] AlVal xa_fs_u16_le(auto v) {
  return al_cat(al_bytes_byte((v & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})));
}

/// Return a string of `n` zero bytes.
// local
[[nodiscard]] AlVal xa_fs_zeros(auto n) {
  return xa_obj_elf_zeros_str(n);
}

/// Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`.
// local
[[nodiscard]] AlVal xa_fs_rd_u16_le(auto s, auto off) {
  return (al_at(s, off) | al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{8}));
}

/// Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`.
// local
[[nodiscard]] AlVal xa_fs_rd_u32_le(auto s, auto off) {
  return (xa_fs_rd_u16_le(s, off) | al_shl(xa_fs_rd_u16_le(s, al_fx_add(off, int64_t{2})), int64_t{16}));
}

/// Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int.
// local
[[nodiscard]] AlVal xa_fs_rd_u64_le(auto s, auto off) {
  return (xa_fs_rd_u32_le(s, off) + (xa_fs_rd_u32_le(s, al_fx_add(off, int64_t{4})) * int64_t{4294967296LL}));
}

/// Read little-endian signed 64-bit integer from `s[off..off+8)`.
// local
[[nodiscard]] AlVal xa_fs_rd_i64_le(auto s, auto off) {
  const auto u = xa_fs_rd_u64_le(s, off);
  if (u >= al_big_int("9223372036854775808")) {
    return (u - al_big_int("18446744073709551616"));
  } else {
    return u;
  }
}

/// Read NUL-terminated ASCII C string from `s` starting at byte offset `off`.
// local
[[nodiscard]] AlVal xa_fs_rd_cstr_loop(auto s, auto i, auto n) {
  if ((i >= n) || (al_at(s, i) == int64_t{0})) {
    return i;
  } else {
    return xa_fs_rd_cstr_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return NUL-terminated string in `s` starting at `off`.
// local
[[nodiscard]] AlVal xa_fs_rd_cstr(auto s, auto off) {
  return al_sub(s, off, xa_fs_rd_cstr_loop(s, off, al_len(s)));
}

/// Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`.
// local
[[nodiscard]] AlVal xa_fs_elf_index_shdrs(auto bs, auto shoff, auto shent, auto i, auto n, auto shstr_off, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto p = al_fx_add(shoff, al_fx_mul(i, shent));
    const auto nm = xa_fs_rd_cstr(bs, al_fx_add(shstr_off, xa_fs_rd_u32_le(bs, p)));
    const auto off = xa_fs_rd_u64_le(bs, al_fx_add(p, int64_t{24}));
    const auto sz = xa_fs_rd_u64_le(bs, al_fx_add(p, int64_t{32}));
    return xa_fs_elf_index_shdrs(
      bs,
      shoff,
      shent,
      al_fx_add(i, int64_t{1}),
      n,
      shstr_off,
      al_put(m, nm, al_cons(off, sz))
    );
  }
}

/// Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`.
// local
[[nodiscard]] AlVal xa_fs_parse_obj_relas(auto bs, auto off, auto end, auto sym_off, auto str_off, auto acc) {
  if (off >= end) {
    return al_reverse(acc);
  } else {
    const auto roff = xa_fs_rd_u64_le(bs, off);
    const auto rtype = xa_fs_rd_u32_le(bs, al_fx_add(off, int64_t{8}));
    const auto rsym = xa_fs_rd_u32_le(bs, al_fx_add(off, int64_t{12}));
    const auto radd = xa_fs_rd_i64_le(bs, al_fx_add(off, int64_t{16}));
    const auto st_name = xa_fs_rd_u32_le(bs, al_fx_add(sym_off, al_fx_mul(rsym, int64_t{24})));
    const auto tnm = xa_fs_rd_cstr(bs, al_fx_add(str_off, st_name));
    return xa_fs_parse_obj_relas(
      bs,
      al_fx_add(off, int64_t{24}),
      end,
      sym_off,
      str_off,
      al_cons(al_list(roff, rtype, tnm, radd), acc)
    );
  }
}

/// Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1.
// local
[[nodiscard]] AlVal xa_fs_verify_emitted_obj_relas(auto obj_bytes, auto expected_r4s, auto sec_name, auto is_x64, auto trap_sym) {
  const auto shoff = xa_fs_rd_u64_le(obj_bytes, int64_t{40});
  const auto shent = xa_fs_rd_u16_le(obj_bytes, int64_t{58});
  const auto shnum = xa_fs_rd_u16_le(obj_bytes, int64_t{60});
  const auto shstrndx = xa_fs_rd_u16_le(obj_bytes, int64_t{62});
  const auto shstr_off = xa_fs_rd_u64_le(
    obj_bytes,
    al_fx_add(al_fx_add(shoff, al_fx_mul(shstrndx, shent)), int64_t{24})
  );
  const auto smap = xa_fs_elf_index_shdrs(obj_bytes, shoff, shent, int64_t{0}, shnum, shstr_off, AlMap{});
  const auto tsec = al_get(smap, sec_name);
  const auto rsec = al_get(smap, al_cat(".rela", sec_name));
  const auto symsec = al_get(smap, ".symtab");
  const auto strsec = al_get(smap, ".strtab");
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_is_pair(tsec) && al_is_pair(rsec) && al_is_pair(symsec) && al_is_pair(strsec)) {
      return true;
    } else {
      throw std::runtime_error(al_str("freestanding: emitted .o missing required section headers for relocation verification"));
    }
  }();
  const auto emitted_text = al_sub(obj_bytes, al_head(tsec), al_fx_add(al_head(tsec), al_tail(tsec)));
  const auto parsed_r4s = xa_fs_parse_obj_relas(
    obj_bytes,
    al_head(rsec),
    al_fx_add(al_head(rsec), al_tail(rsec)),
    al_head(symsec),
    al_head(strsec),
    nullptr
  );
  if (!(al_equal(parsed_r4s, expected_r4s))) {
    throw std::runtime_error(al_str("freestanding: emitted .rela section entries diverged from verified MIR trap relocations"));
  } else if (al_is_null(parsed_r4s)) {
    return obj_bytes;
  } else {
    if (al_truthy(is_x64)) {
      (void)(xa_fs_x64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym));
    } else {
      (void)(xa_fs_a64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym));
    }
    return obj_bytes;
  }
}

/// Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`.
// local
[[nodiscard]] AlVal xa_fs_build_obj(auto isa, auto code_bytes, auto trelocs, auto r4s, auto oob_off, auto has_oob, auto trap_mode, auto trap_sym, auto layout, auto sec_name, auto leaf_align) {
  const auto is_x64 = al_equal(isa, "x86-64");
  const auto gdefs = xa_fs_layout_to_gdefs(layout, nullptr);
  const auto ex_m = xa_fs_layout_to_szmap(layout, AlMap{});
  const auto oob_sz = (al_truthy(is_x64) ? int64_t{2} : int64_t{4});
  const auto ldefs = al_if(al_is_null(oob_off), [&]() { return nullptr; }, [&]() { return al_list(xa_obj_mk_sym("rt_prim_oob", al_sym("text"), oob_off, oob_sz, al_sym("func"))); });
  const auto ex_m1 = al_if(al_is_null(oob_off), [&]() { return ex_m; }, [&]() { return al_put(ex_m, "rt_prim_oob", oob_sz); });
  const auto exts = al_if((al_truthy(has_oob) && (!(al_eq(trap_mode, al_sym("inline"))))), [&]() { return al_list(trap_sym); }, [&]() { return nullptr; });
  const auto bundle = xa_append_fast(
    xa_obj_mk_bundle(
      isa,
      "none",
      "elf64",
      nullptr,
      "",
      int64_t{0},
      int64_t{0},
      code_bytes,
      "",
      int64_t{0},
      trelocs,
      nullptr,
      ldefs,
      gdefs,
      exts
    ),
    al_list(al_list(sec_name, leaf_align, ex_m1))
  );
  const auto obj_bytes = xa_obj_elf_emit(bundle);
  return xa_fs_verify_emitted_obj_relas(obj_bytes, r4s, sec_name, is_x64, trap_sym);
}

/// Convert freestanding layout list into `xa-obj-mk-sym` global definitions.
// local
[[nodiscard]] AlVal xa_fs_layout_to_gdefs(auto lay, auto acc) {
  if (al_is_null(lay)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(lay);
    return xa_fs_layout_to_gdefs(
      al_tail(lay),
      al_cons(xa_obj_mk_sym(
        al_nth(int64_t{2}, e),
        al_sym("text"),
        al_nth(int64_t{3}, e),
        al_nth(int64_t{4}, e),
        al_sym("func")
      ), acc)
    );
  }
}

/// Convert freestanding layout list into `emitted-sym -> exact-size` map.
// local
[[nodiscard]] AlVal xa_fs_layout_to_szmap(auto lay, auto m) {
  if (al_is_null(lay)) {
    return m;
  } else {
    const auto e = al_head(lay);
    return xa_fs_layout_to_szmap(
      al_tail(lay),
      al_put(m, al_nth(int64_t{2}, e), al_nth(int64_t{4}, e))
    );
  }
}

/// Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing.
// local
[[nodiscard]] AlVal xa_fs_find_entry_off(auto entry_opt, auto lay) {
  if (al_is_null(entry_opt)) {
    return al_nth(int64_t{3}, al_head(lay));
  } else {
    return xa_fs_find_entry_loop(entry_opt, lay);
  }
}

/// Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error.
// local
[[nodiscard]] AlVal xa_fs_find_entry_loop(auto nm, auto lay) {
  if (al_is_null(lay)) {
    throw std::runtime_error(al_str(al_cat("freestanding: --entry leaf not found: ", nm)));
  } else if (al_equal(al_nth(int64_t{0}, al_head(lay)), nm)) {
    return al_nth(int64_t{3}, al_head(lay));
  } else {
    return xa_fs_find_entry_loop(nm, al_tail(lay));
  }
}

/// Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`.
// local
[[nodiscard]] AlVal xa_fs_validate_elf_addrs(auto base_opt, auto phys_opt, auto code_len, auto is_x64) {
  if (code_len <= int64_t{0}) {
    throw std::runtime_error(al_str("freestanding: --out-elf requires non-empty code"));
  } else {
    const auto base = [&]() -> AlVal {
      if (al_is_null(base_opt)) {
        if (al_truthy(is_x64)) {
          return int64_t{33554432};
        } else {
          return int64_t{1107296256};
        }
      } else {
        return xa_fs_parse_u64(base_opt, "--base-addr");
      }
    }();
    const auto map_len = (al_div((code_len + int64_t{4095}), int64_t{4096}) * int64_t{4096});
    const auto u64_max = al_big_int("18446744073709551615");
    const auto low_max = (al_truthy(is_x64) ? int64_t{140737488355327LL} : int64_t{281474976710655LL});
    const auto hi_min = al_if(al_truthy(is_x64), [&]() { return al_big_int("18446603336221196288"); }, [&]() { return al_big_int("18446462598732840960"); });
    [[maybe_unused]] const auto _b0 = [&]() -> AlVal {
      if ((base >= int64_t{4096}) && (al_mod(base, int64_t{4096}) == int64_t{0})) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: --base-addr must be >= 4096 and page-aligned (4096)"));
      }
    }();
    const auto end_incl = (base + (map_len - int64_t{1}));
    [[maybe_unused]] const auto _ov = [&]() -> AlVal {
      if (end_incl <= u64_max) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: --base-addr + mapped span overflows u64"));
      }
    }();
    const auto in_low = ((base >= int64_t{4096}) && (end_incl <= low_max));
    const auto in_hi = ((base >= hi_min) && (end_incl <= u64_max));
    [[maybe_unused]] const auto _can = [&]() -> AlVal {
      if (al_truthy(in_low) || al_truthy(in_hi)) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole"));
      }
    }();
    [[maybe_unused]] const auto _preq = [&]() -> AlVal {
      if (al_truthy(in_hi) && al_is_null(phys_opt)) {
        throw std::runtime_error(al_str("freestanding: --phys-addr is required when --base-addr is in the high VA half"));
      } else {
        return true;
      }
    }();
    const auto phys = al_if(al_is_null(phys_opt), [&]() { return base; }, [&]() { return xa_fs_parse_u64(phys_opt, "--phys-addr"); });
    const auto pend = (phys + (map_len - int64_t{1}));
    [[maybe_unused]] const auto _pok = [&]() -> AlVal {
      if ((phys >= int64_t{4096}) &&
        (al_mod(phys, int64_t{4096}) == int64_t{0}) &&
        (pend <= low_max)) {
        return true;
      } else {
        throw std::runtime_error(al_str("freestanding: --phys-addr must be page-aligned within low canonical physical range"));
      }
    }();
    return al_cons(base, phys);
  }
}

/// Build one 24-byte Elf64_Sym entry as a binary string.
// local
[[nodiscard]] AlVal xa_fs_elf_sym24(auto name_off, auto info, auto shndx, auto val, auto sz) {
  return al_bytes_concat(al_list(
    al_bytes_u32(name_off),
    al_bytes_byte(info),
    al_bytes_byte(int64_t{0}),
    xa_fs_u16_le(shndx),
    xa_fs_u64_le(val),
    xa_fs_u64_le(sz)
  ));
}

/// Build one 64-byte Elf64_Shdr entry as a binary string.
// local
[[nodiscard]] AlVal xa_fs_elf_shdr64(auto sh_name, auto sh_type, auto sh_flags, auto sh_addr, auto sh_off, auto sh_sz, auto sh_link, auto sh_info, auto sh_align, auto sh_entsz) {
  return al_bytes_concat(al_list(
    al_bytes_u32(sh_name),
    al_bytes_u32(sh_type),
    xa_fs_u64_le(sh_flags),
    xa_fs_u64_le(sh_addr),
    xa_fs_u64_le(sh_off),
    xa_fs_u64_le(sh_sz),
    al_bytes_u32(sh_link),
    al_bytes_u32(sh_info),
    xa_fs_u64_le(sh_align),
    xa_fs_u64_le(sh_entsz)
  ));
}

/// Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`.
// local
[[nodiscard]] AlVal xa_fs_elf_exec_globs(auto lay, auto base, auto str_off, auto sym_acc, auto str_acc) {
  if (al_is_null(lay)) {
    return al_cons(al_bytes_concat(al_reverse(sym_acc)), al_bytes_concat(al_reverse(str_acc)));
  } else {
    const auto e = al_head(lay);
    const auto nm = al_nth(int64_t{2}, e);
    const auto va = (base + al_nth(int64_t{3}, e));
    const auto sz = al_nth(int64_t{4}, e);
    return xa_fs_elf_exec_globs(
      al_tail(lay),
      base,
      al_fx_add(str_off, al_fx_add(al_len(nm), int64_t{1})),
      al_cons(xa_fs_elf_sym24(str_off, int64_t{18}, int64_t{1}, va, sz), sym_acc),
      al_cons(al_cat(nm, al_bytes_byte(int64_t{0})), str_acc)
    );
  }
}

/// Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`).
// local
[[nodiscard]] AlVal xa_fs_build_elf(auto is_x64, auto code_bytes, auto layout, auto oob_off, auto leaf_align, auto base, auto phys, auto entry_off) {
  const auto code_len = al_len(code_bytes);
  const auto e_machine = (al_truthy(is_x64) ? int64_t{62} : int64_t{183});
  const auto entry_va = (base + entry_off);
  const auto oob_sz = (al_truthy(is_x64) ? int64_t{2} : int64_t{4});
  const auto s0 = al_list(
    xa_fs_elf_sym24(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}),
    xa_fs_elf_sym24(int64_t{0}, int64_t{3}, int64_t{1}, base, int64_t{0})
  );
  const auto has_lo = (!al_is_null(oob_off));
  const auto first_glob = (al_truthy(has_lo) ? int64_t{3} : int64_t{2});
  const auto str0 = al_if(al_truthy(has_lo), [&]() { return al_list(al_cat("rt_prim_oob", al_bytes_byte(int64_t{0})), al_bytes_byte(int64_t{0})); }, [&]() { return al_list(al_bytes_byte(int64_t{0})); });
  const auto s1 = al_if(al_truthy(has_lo), [&]() { return al_cons(xa_fs_elf_sym24(int64_t{1}, int64_t{2}, int64_t{1}, (base + oob_off), oob_sz), al_reverse(s0)); }, [&]() { return al_reverse(s0); });
  const auto str_off0 = (al_truthy(has_lo) ? int64_t{13} : int64_t{1});
  const auto gs = xa_fs_elf_exec_globs(layout, base, str_off0, s1, str0);
  const auto sym_str = al_head(gs);
  const auto str_str = al_tail(gs);
  const auto shstr = al_bytes_concat(al_list(
    al_bytes_byte(int64_t{0}),
    ".text",
    al_bytes_byte(int64_t{0}),
    ".symtab",
    al_bytes_byte(int64_t{0}),
    ".strtab",
    al_bytes_byte(int64_t{0}),
    ".shstrtab",
    al_bytes_byte(int64_t{0})
  ));
  const auto text_off = int64_t{4096};
  const auto sym_off = xa_obj_elf_align(al_fx_add(text_off, code_len), int64_t{8});
  const auto pad_sym = al_fx_sub(sym_off, al_fx_add(text_off, code_len));
  const auto str_off = al_fx_add(sym_off, al_len(sym_str));
  const auto shstr_off = al_fx_add(str_off, al_len(str_str));
  const auto shdr_off = xa_obj_elf_align(al_fx_add(shstr_off, al_len(shstr)), int64_t{8});
  const auto pad_shdr = al_fx_sub(shdr_off, al_fx_add(shstr_off, al_len(shstr)));
  const auto ehdr = al_bytes_concat(al_list(
    al_bytes_byte(int64_t{127}),
    "ELF",
    al_bytes_byte(int64_t{2}),
    al_bytes_byte(int64_t{1}),
    al_bytes_byte(int64_t{1}),
    al_bytes_byte(int64_t{0}),
    xa_fs_u64_le(int64_t{0}),
    xa_fs_u16_le(int64_t{2}),
    xa_fs_u16_le(e_machine),
    al_bytes_u32(int64_t{1}),
    xa_fs_u64_le(entry_va),
    xa_fs_u64_le(int64_t{64}),
    xa_fs_u64_le(shdr_off),
    al_bytes_u32(int64_t{0}),
    xa_fs_u16_le(int64_t{64}),
    xa_fs_u16_le(int64_t{56}),
    xa_fs_u16_le(int64_t{1}),
    xa_fs_u16_le(int64_t{64}),
    xa_fs_u16_le(int64_t{5}),
    xa_fs_u16_le(int64_t{4})
  ));
  const auto phdr = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{5}),
    xa_fs_u64_le(text_off),
    xa_fs_u64_le(base),
    xa_fs_u64_le(phys),
    xa_fs_u64_le(code_len),
    xa_fs_u64_le(code_len),
    xa_fs_u64_le(int64_t{4096})
  ));
  const auto shdrs = al_bytes_concat(al_list(
    xa_fs_elf_shdr64(
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ),
    xa_fs_elf_shdr64(
      int64_t{1},
      int64_t{1},
      int64_t{6},
      base,
      text_off,
      code_len,
      int64_t{0},
      int64_t{0},
      leaf_align,
      int64_t{0}
    ),
    xa_fs_elf_shdr64(
      int64_t{7},
      int64_t{2},
      int64_t{0},
      int64_t{0},
      sym_off,
      al_len(sym_str),
      int64_t{3},
      first_glob,
      int64_t{8},
      int64_t{24}
    ),
    xa_fs_elf_shdr64(
      int64_t{15},
      int64_t{3},
      int64_t{0},
      int64_t{0},
      str_off,
      al_len(str_str),
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0}
    ),
    xa_fs_elf_shdr64(
      int64_t{23},
      int64_t{3},
      int64_t{0},
      int64_t{0},
      shstr_off,
      al_len(shstr),
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0}
    )
  ));
  return al_bytes_concat(al_list(
    ehdr,
    phdr,
    xa_fs_zeros(al_fx_sub(text_off, int64_t{120})),
    code_bytes,
    xa_fs_zeros(pad_sym),
    sym_str,
    str_str,
    shstr,
    xa_fs_zeros(pad_shdr),
    shdrs
  ));
}

/// True when string `s` appears in string list `xs`.
// local
[[nodiscard]] AlVal xa_fs_str_in_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_fs_str_in_p(s, al_tail(xs));
  }
}

/// True when `s` is a C99 or C++20 reserved keyword.
// local
[[nodiscard]] AlVal xa_fs_c_keyword_p(auto s) {
  return xa_fs_str_in_p(
    s,
    sexp(
      "alignas",
      "alignof",
      "and",
      "and_eq",
      "asm",
      "auto",
      "bitand",
      "bitor",
      "bool",
      "break",
      "case",
      "catch",
      "char",
      "char8_t",
      "char16_t",
      "char32_t",
      "class",
      "compl",
      "concept",
      "const",
      "consteval",
      "constexpr",
      "constinit",
      "const_cast",
      "continue",
      "co_await",
      "co_return",
      "co_yield",
      "decltype",
      "default",
      "delete",
      "do",
      "double",
      "dynamic_cast",
      "else",
      "enum",
      "explicit",
      "export",
      "extern",
      "false",
      "float",
      "for",
      "friend",
      "goto",
      "if",
      "inline",
      "int",
      "long",
      "mutable",
      "namespace",
      "new",
      "noexcept",
      "not",
      "not_eq",
      "nullptr",
      "operator",
      "or",
      "or_eq",
      "private",
      "protected",
      "public",
      "register",
      "reinterpret_cast",
      "requires",
      "restrict",
      "return",
      "short",
      "signed",
      "sizeof",
      "static",
      "static_assert",
      "static_cast",
      "struct",
      "switch",
      "template",
      "this",
      "thread_local",
      "throw",
      "true",
      "try",
      "typedef",
      "typeid",
      "typename",
      "union",
      "unsigned",
      "using",
      "virtual",
      "void",
      "volatile",
      "wchar_t",
      "while",
      "xor",
      "xor_eq",
      "typeof",
      "typeof_unqual",
      "_Bool",
      "_Complex",
      "_Imaginary"
    )
  );
}

/// True when `s` collides with a standard `<stdint.h>` typedef or macro name.
// local
[[nodiscard]] AlVal xa_fs_stdint_ident_p(auto s) {
  return xa_fs_str_in_p(
    s,
    sexp(
      "int8_t",
      "int16_t",
      "int32_t",
      "int64_t",
      "uint8_t",
      "uint16_t",
      "uint32_t",
      "uint64_t",
      "intptr_t",
      "uintptr_t",
      "intmax_t",
      "uintmax_t",
      "int_least8_t",
      "int_least16_t",
      "int_least32_t",
      "int_least64_t",
      "uint_least8_t",
      "uint_least16_t",
      "uint_least32_t",
      "uint_least64_t",
      "int_fast8_t",
      "int_fast16_t",
      "int_fast32_t",
      "int_fast64_t",
      "uint_fast8_t",
      "uint_fast16_t",
      "uint_fast32_t",
      "uint_fast64_t",
      "INT8_MIN",
      "INT16_MIN",
      "INT32_MIN",
      "INT64_MIN",
      "INT8_MAX",
      "INT16_MAX",
      "INT32_MAX",
      "INT64_MAX",
      "UINT8_MAX",
      "UINT16_MAX",
      "UINT32_MAX",
      "UINT64_MAX",
      "INT_LEAST8_MIN",
      "INT_LEAST16_MIN",
      "INT_LEAST32_MIN",
      "INT_LEAST64_MIN",
      "INT_LEAST8_MAX",
      "INT_LEAST16_MAX",
      "INT_LEAST32_MAX",
      "INT_LEAST64_MAX",
      "UINT_LEAST8_MAX",
      "UINT_LEAST16_MAX",
      "UINT_LEAST32_MAX",
      "UINT_LEAST64_MAX",
      "INT_FAST8_MIN",
      "INT_FAST16_MIN",
      "INT_FAST32_MIN",
      "INT_FAST64_MIN",
      "INT_FAST8_MAX",
      "INT_FAST16_MAX",
      "INT_FAST32_MAX",
      "INT_FAST64_MAX",
      "UINT_FAST8_MAX",
      "UINT_FAST16_MAX",
      "UINT_FAST32_MAX",
      "UINT_FAST64_MAX",
      "INTPTR_MIN",
      "INTPTR_MAX",
      "UINTPTR_MAX",
      "INTMAX_MIN",
      "INTMAX_MAX",
      "UINTMAX_MAX",
      "PTRDIFF_MIN",
      "PTRDIFF_MAX",
      "SIZE_MAX",
      "WCHAR_MIN",
      "WCHAR_MAX",
      "WINT_MIN",
      "WINT_MAX",
      "SIG_ATOMIC_MIN",
      "SIG_ATOMIC_MAX",
      "INT8_C",
      "INT16_C",
      "INT32_C",
      "INT64_C",
      "UINT8_C",
      "UINT16_C",
      "UINT32_C",
      "UINT64_C",
      "INTMAX_C",
      "UINTMAX_C"
    )
  );
}

/// Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks.
// local
[[nodiscard]] AlVal xa_fs_upcase_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return xa_fs_upcase_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_bytes_byte(al_if(((c >= int64_t{97}) && (c <= int64_t{122})), [&]() { return al_fx_sub(c, int64_t{32}); }, [&]() { return c; })), acc)
    );
  }
}

/// Return ASCII-uppercased copy of string `s`.
// local
[[nodiscard]] AlVal xa_fs_upcase(auto s) {
  return xa_fs_upcase_loop(s, int64_t{0}, al_len(s), nullptr);
}

/// Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`.
// local
[[nodiscard]] AlVal xa_fs_check_c_ident(auto s, auto ctx) {
  if ((!al_is_str(s)) ||
    (al_len(s) == int64_t{0}) ||
    (!al_truthy(xa_fs_alpha_p(al_at_c<0>(s)))) ||
    (!(al_truthy(xa_fs_chars_ok_loop(s, int64_t{0}, al_len(s), al_sym("cident")))))) {
    throw std::runtime_error(al_str(al_cat("freestanding --emit-header: invalid C/C++ identifier for ", al_cat(ctx, al_cat(": ", al_str(s))))));
  } else if (al_string_find(s, "__", int64_t{0}) >= int64_t{0}) {
    throw std::runtime_error(al_str(al_cat("freestanding --emit-header: reserved '__' identifier forbidden for ", al_cat(ctx, al_cat(": ", s)))));
  } else if (al_truthy(xa_fs_c_keyword_p(s))) {
    throw std::runtime_error(al_str(al_cat("freestanding --emit-header: C99/C++20 keyword forbidden for ", al_cat(ctx, al_cat(": ", s)))));
  } else if (al_truthy(xa_fs_stdint_ident_p(s)) || al_truthy(xa_fs_stdint_ident_p(xa_fs_upcase(s)))) {
    throw std::runtime_error(al_str(al_cat("freestanding --emit-header: <stdint.h> identifier collision for ", al_cat(ctx, al_cat(": ", s)))));
  } else {
    return s;
  }
}

/// Sanitize header basename into an uppercase single-underscore guard token (never containing `__`).
// local
[[nodiscard]] AlVal xa_fs_guard_tok_loop(auto s, auto i, auto n, auto prev_us, auto acc) {
  if (i >= n) {
    const auto r = al_bytes_concat(al_reverse(acc));
    if (al_len(r) == int64_t{0}) {
      return "HEADER";
    } else {
      return r;
    }
  } else {
    const auto c = al_at(s, i);
    const auto u = [&]() -> AlVal {
      if ((c >= int64_t{97}) && (c <= int64_t{122})) {
        return al_fx_sub(c, int64_t{32});
      } else if (((c >= int64_t{65}) && (c <= int64_t{90})) || ((c >= int64_t{48}) && (c <= int64_t{57}))) {
        return c;
      } else {
        return int64_t{95};
      }
    }();
    if (u == int64_t{95}) {
      if (al_truthy(prev_us) || al_is_null(acc)) {
        return xa_fs_guard_tok_loop(s, al_fx_add(i, int64_t{1}), n, true, acc);
      } else {
        return xa_fs_guard_tok_loop(s, al_fx_add(i, int64_t{1}), n, true, al_cons("_", acc));
      }
    } else {
      return xa_fs_guard_tok_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        al_cons(al_bytes_byte(u), acc)
      );
    }
  }
}

/// Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`.
// local
[[nodiscard]] AlVal xa_fs_header_guard(auto hdr_path) {
  const auto sl = xa_fs_last_slash(hdr_path, int64_t{0}, int64_t{-1});
  const auto base = al_if((sl < int64_t{0}), [&]() { return hdr_path; }, [&]() { return al_sub(hdr_path, al_fx_add(sl, int64_t{1}), al_len(hdr_path)); });
  const auto raw = xa_fs_guard_tok_loop(base, int64_t{0}, al_len(base), nullptr, nullptr);
  const auto trim = [&]() -> AlVal {
    if ((al_len(raw) > int64_t{0}) &&
      (al_at(raw, al_fx_sub(al_len(raw), int64_t{1})) == int64_t{95})) {
      return al_sub(raw, int64_t{0}, al_fx_sub(al_len(raw), int64_t{1}));
    } else {
      return raw;
    }
  }();
  return al_cat("ALIEN_S_", al_cat(al_if((al_len(trim) == int64_t{0}), [&]() { return "MOD"; }, [&]() { return trim; }), "_H"));
}

/// Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`.
// local
[[nodiscard]] AlVal xa_fs_hdr_fields(auto snm, auto fields, auto macro_m, auto lines_acc) {
  if (al_is_null(fields)) {
    return al_cons(macro_m, lines_acc);
  } else {
    const auto fd = al_head(fields);
    const auto fnm = al_nth(int64_t{0}, fd);
    const auto off = al_nth(int64_t{1}, fd);
    const auto mnm = al_cat(snm, al_cat("_OFF_", fnm));
    const auto uk = xa_fs_upcase(mnm);
    [[maybe_unused]] const auto _ok = xa_fs_check_c_ident(mnm, "struct field macro");
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_has(macro_m, uk)) {
        throw std::runtime_error(al_str(al_cat("freestanding --emit-header: duplicate macro identifier ", mnm)));
      } else {
        return true;
      }
    }();
    return xa_fs_hdr_fields(
      snm,
      al_tail(fields),
      al_put(macro_m, uk, true),
      al_cons(al_bytes_concat(al_list("#define ", mnm, " ", al_str(off), "\n")), lines_acc)
    );
  }
}

/// Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`.
// local
[[nodiscard]] AlVal xa_fs_hdr_structs(auto structs, auto macro_m, auto lines_acc) {
  if (al_is_null(structs)) {
    return al_cons(macro_m, lines_acc);
  } else {
    const auto st = al_head(structs);
    const auto snm = al_nth(int64_t{0}, st);
    const auto sz = al_nth(int64_t{1}, st);
    const auto fields = al_nth(int64_t{2}, st);
    const auto szm = al_cat(snm, "_SIZEOF");
    const auto uk = xa_fs_upcase(szm);
    [[maybe_unused]] const auto _ok = xa_fs_check_c_ident(szm, "struct sizeof macro");
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_has(macro_m, uk)) {
        throw std::runtime_error(al_str(al_cat("freestanding --emit-header: duplicate macro identifier ", szm)));
      } else {
        return true;
      }
    }();
    const auto fr = xa_fs_hdr_fields(
      snm,
      fields,
      al_put(macro_m, uk, true),
      al_cons(al_bytes_concat(al_list("#define ", szm, " ", al_str(sz), "\n")), lines_acc)
    );
    return xa_fs_hdr_structs(al_tail(structs), al_head(fr), al_cons("\n", al_tail(fr)));
  }
}

/// Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names.
// local
[[nodiscard]] AlVal xa_fs_hdr_params(auto ps, auto fn_nm, auto macro_m, auto seen_p, auto acc) {
  if (al_is_null(ps)) {
    if (al_is_null(acc)) {
      return "void";
    } else {
      return xa_fs_join(al_reverse(acc), ", ", nullptr);
    }
  } else {
    const auto p = al_head(ps);
    const auto pnm = al_nth(int64_t{0}, p);
    const auto pk = al_nth(int64_t{1}, p);
    if (al_eq(pk, al_sym("i64"))) {
      [[maybe_unused]] const auto _ok = xa_fs_check_c_ident(pnm, al_cat("parameter of ", fn_nm));
      const auto uk = xa_fs_upcase(pnm);
      [[maybe_unused]] const auto _dup = [&]() -> AlVal {
        if (al_has(seen_p, uk) || al_has(macro_m, uk)) {
          throw std::runtime_error(al_str(al_cat("freestanding --emit-header: parameter name collision: ", pnm)));
        } else {
          return true;
        }
      }();
      return xa_fs_hdr_params(
        al_tail(ps),
        fn_nm,
        macro_m,
        al_put(seen_p, uk, true),
        al_cons(al_cat("int64_t ", pnm), acc)
      );
    } else {
      const auto bnm = al_cat(pnm, "_base");
      const auto lnm = al_cat(pnm, "_len");
      const auto ub = xa_fs_upcase(bnm);
      const auto ul = xa_fs_upcase(lnm);
      [[maybe_unused]] const auto _ok1 = xa_fs_check_c_ident(bnm, al_cat("slice base param of ", fn_nm));
      [[maybe_unused]] const auto _ok2 = xa_fs_check_c_ident(lnm, al_cat("slice len param of ", fn_nm));
      [[maybe_unused]] const auto _d1 = [&]() -> AlVal {
        if (al_has(seen_p, ub) ||
          al_has(macro_m, ub) ||
          al_has(seen_p, ul) ||
          al_has(macro_m, ul) ||
          al_equal(ub, ul)) {
          throw std::runtime_error(al_str(al_cat("freestanding --emit-header: slice parameter collision for ", pnm)));
        } else {
          return true;
        }
      }();
      const auto ptyp = (al_eq(pk, al_sym("slice-mut")) ? "uint8_t *" : "const uint8_t *");
      return xa_fs_hdr_params(
        al_tail(ps),
        fn_nm,
        macro_m,
        al_put(al_put(seen_p, ub, true), ul, true),
        al_cons(al_cat("int64_t ", lnm), al_cons(al_cat(ptyp, bnm), acc))
      );
    }
  }
}

/// Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks.
// local
[[nodiscard]] AlVal xa_fs_hdr_fn_set(auto leaves, auto m) {
  if (al_is_null(leaves)) {
    return m;
  } else {
    return xa_fs_hdr_fn_set(
      al_tail(leaves),
      al_put(m, xa_fs_upcase(al_nth(int64_t{1}, al_head(leaves))), true)
    );
  }
}

/// Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params.
// local
[[nodiscard]] AlVal xa_fs_hdr_protos(auto leaves, auto macro_m, auto all_fn_m, auto glob_m, auto lines_acc) {
  if (al_is_null(leaves)) {
    return al_reverse(lines_acc);
  } else {
    const auto lf = al_head(leaves);
    const auto emit = al_nth(int64_t{1}, lf);
    const auto ps = al_nth(int64_t{2}, lf);
    [[maybe_unused]] const auto _ok = xa_fs_check_c_ident(emit, "exported leaf function");
    const auto uk = xa_fs_upcase(emit);
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_has(macro_m, uk) || al_has(glob_m, uk)) {
        throw std::runtime_error(al_str(al_cat("freestanding --emit-header: identifier collision with ", emit)));
      } else {
        return true;
      }
    }();
    const auto pstr = xa_fs_hdr_params(ps, emit, all_fn_m, AlMap{}, nullptr);
    return xa_fs_hdr_protos(
      al_tail(leaves),
      macro_m,
      all_fn_m,
      al_put(glob_m, uk, true),
      al_cons(al_bytes_concat(al_list("int64_t ", emit, "(", pstr, ");\n")), lines_acc)
    );
  }
}

/// Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only).
// local
[[nodiscard]] AlVal xa_fs_build_header(auto hdr_path, auto structs, auto leaves) {
  const auto guard = xa_fs_check_c_ident(xa_fs_header_guard(hdr_path), "header guard");
  const auto sr = xa_fs_hdr_structs(structs, al_put(AlMap{}, xa_fs_upcase(guard), true), nullptr);
  const auto macro_m = al_head(sr);
  const auto struct_lines = al_reverse(al_tail(sr));
  const auto all_fn_m = xa_fs_hdr_fn_set(leaves, macro_m);
  const auto proto_lines = xa_fs_hdr_protos(leaves, macro_m, all_fn_m, macro_m, nullptr);
  return al_bytes_concat(xa_append_fast(
    al_list(
      "#ifndef ",
      guard,
      "\n#define ",
      guard,
      "\n\n#include <stdint.h>\n\n",
      "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
    ),
    xa_append_fast(
      struct_lines,
      xa_append_fast(
        proto_lines,
        al_list("\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", guard, " */\n")
      )
    )
  ));
}

/// Format leaf entries for S-expression `--emit-symmap`.
// local
[[nodiscard]] AlVal xa_fs_symmap_leaves_sexp(auto lay, auto code_bytes, auto acc) {
  if (al_is_null(lay)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto e = al_head(lay);
    const auto raw = al_nth(int64_t{0}, e);
    const auto mir = al_nth(int64_t{1}, e);
    const auto emit = al_nth(int64_t{2}, e);
    const auto off = al_nth(int64_t{3}, e);
    const auto sz = al_nth(int64_t{4}, e);
    const auto aw = al_nth(int64_t{5}, e);
    const auto isr = al_nth(int64_t{6}, e);
    const auto priv = al_nth(int64_t{7}, e);
    const auto h = xa_xif_sha256_hex(al_sub(code_bytes, off, al_fx_add(off, sz)));
    const auto line = al_cat("    (leaf (name ", al_cat(xa_ir_sexp_esc(raw), al_cat(") (mir ", al_cat(xa_ir_sexp_esc(mir), al_cat(") (symbol ", al_cat(xa_ir_sexp_esc(emit), al_cat(") (offset ", al_cat(al_str(off), al_cat(") (size ", al_cat(al_str(sz), al_cat(") (abi-words ", al_cat(al_str(aw), al_cat(") (isr ", al_cat((al_truthy(isr) ? "t" : "nil"), al_cat(") (priv ", al_cat((al_truthy(priv) ? "t" : "nil"), al_cat(") (sha256 ", al_cat(xa_ir_sexp_esc(h), "))\n"))))))))))))))))));
    return xa_fs_symmap_leaves_sexp(al_tail(lay), code_bytes, al_cons(line, acc));
  }
}

/// Format 4-tuple relocation entries for S-expression `--emit-symmap`.
// local
[[nodiscard]] AlVal xa_fs_symmap_relocs_sexp(auto r4s, auto acc) {
  if (al_is_null(r4s)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto r = al_head(r4s);
    return xa_fs_symmap_relocs_sexp(
      al_tail(r4s),
      al_cons(al_cat("    (", al_cat(al_str(al_nth(int64_t{0}, r)), al_cat(" ", al_cat(al_str(al_nth(int64_t{1}, r)), al_cat(" ", al_cat(xa_ir_sexp_esc(al_nth(int64_t{2}, r)), al_cat(" ", al_cat(al_str(al_nth(int64_t{3}, r)), ")\n")))))))), acc)
    );
  }
}

/// Format leaf entries for JSON `--emit-symmap`.
// local
[[nodiscard]] AlVal xa_fs_symmap_leaves_json(auto lay, auto code_bytes, auto acc) {
  if (al_is_null(lay)) {
    return xa_fs_join(al_reverse(acc), ",\n", nullptr);
  } else {
    const auto e = al_head(lay);
    const auto raw = al_nth(int64_t{0}, e);
    const auto mir = al_nth(int64_t{1}, e);
    const auto emit = al_nth(int64_t{2}, e);
    const auto off = al_nth(int64_t{3}, e);
    const auto sz = al_nth(int64_t{4}, e);
    const auto aw = al_nth(int64_t{5}, e);
    const auto isr = al_nth(int64_t{6}, e);
    const auto priv = al_nth(int64_t{7}, e);
    const auto h = xa_xif_sha256_hex(al_sub(code_bytes, off, al_fx_add(off, sz)));
    const auto obj = al_bytes_concat(al_list(
      "    {\"name\": ",
      xa_ir_sexp_esc(raw),
      ", \"mir\": ",
      xa_ir_sexp_esc(mir),
      ", \"symbol\": ",
      xa_ir_sexp_esc(emit),
      ", \"offset\": ",
      al_str(off),
      ", \"size\": ",
      al_str(sz),
      ", \"abi_words\": ",
      al_str(aw),
      ", \"isr\": ",
      (al_truthy(isr) ? "true" : "false"),
      ", \"priv\": ",
      (al_truthy(priv) ? "true" : "false"),
      ", \"sha256\": ",
      xa_ir_sexp_esc(h),
      "}"
    ));
    return xa_fs_symmap_leaves_json(al_tail(lay), code_bytes, al_cons(obj, acc));
  }
}

/// Format 4-tuple relocation entries for JSON `--emit-symmap`.
// local
[[nodiscard]] AlVal xa_fs_symmap_relocs_json(auto r4s, auto acc) {
  if (al_is_null(r4s)) {
    return xa_fs_join(al_reverse(acc), ",\n", nullptr);
  } else {
    const auto r = al_head(r4s);
    return xa_fs_symmap_relocs_json(
      al_tail(r4s),
      al_cons(al_cat("    {\"r_offset\": ", al_cat(al_str(al_nth(int64_t{0}, r)), al_cat(", \"r_type\": ", al_cat(al_str(al_nth(int64_t{1}, r)), al_cat(", \"target_sym\": ", al_cat(xa_ir_sexp_esc(al_nth(int64_t{2}, r)), al_cat(", \"r_addend\": ", al_cat(al_str(al_nth(int64_t{3}, r)), "}")))))))), acc)
    );
  }
}

/// Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`).
// local
[[nodiscard]] AlVal xa_fs_build_symmap(auto path, auto tgt_name, auto isa, auto sec_name, auto leaf_align, auto code_bytes, auto has_oob, auto trap_mode, auto trap_sym, auto oob_off, auto lay, auto r4s) {
  const auto code_sha = xa_xif_sha256_hex(code_bytes);
  const auto tm_str = [&]() -> AlVal {
    if (al_eq(trap_mode, al_sym("inline"))) {
      return "inline";
    } else if (al_eq(trap_mode, al_sym("extern"))) {
      return "extern";
    } else {
      return "sym";
    }
  }();
  const auto tsym = al_if(al_truthy(has_oob), [&]() { return trap_sym; }, [&]() { return nullptr; });
  if (al_truthy(xa_fs_sfx_p(path, ".json"))) {
    return al_bytes_concat(al_list(
      "{\n  \"target\": ",
      xa_ir_sexp_esc(tgt_name),
      ",\n",
      "  \"isa\": ",
      xa_ir_sexp_esc(isa),
      ",\n",
      "  \"section\": ",
      xa_ir_sexp_esc(sec_name),
      ",\n",
      "  \"leaf_align\": ",
      al_str(leaf_align),
      ",\n",
      "  \"code_size\": ",
      al_str(al_len(code_bytes)),
      ",\n",
      "  \"code_sha256\": ",
      xa_ir_sexp_esc(code_sha),
      ",\n",
      "  \"trap_mode\": ",
      xa_ir_sexp_esc(tm_str),
      ",\n",
      "  \"trap_symbol\": ",
      al_if(al_is_null(tsym), [&]() { return "null"; }, [&]() { return xa_ir_sexp_esc(tsym); }),
      ",\n",
      "  \"trap_offset\": ",
      al_if(al_is_null(oob_off), [&]() { return "null"; }, [&]() { return al_str(oob_off); }),
      ",\n",
      "  \"leaves\": [\n",
      xa_fs_symmap_leaves_json(lay, code_bytes, nullptr),
      "\n  ],\n",
      "  \"relocations\": [\n",
      xa_fs_symmap_relocs_json(r4s, nullptr),
      "\n  ]\n}\n"
    ));
  } else {
    return al_bytes_concat(al_list(
      "(alien-s-symmap\n",
      "  (target ",
      xa_ir_sexp_esc(tgt_name),
      ")\n",
      "  (isa ",
      xa_ir_sexp_esc(isa),
      ")\n",
      "  (section ",
      xa_ir_sexp_esc(sec_name),
      ")\n",
      "  (leaf-align ",
      al_str(leaf_align),
      ")\n",
      "  (code-size ",
      al_str(al_len(code_bytes)),
      ")\n",
      "  (code-sha256 ",
      xa_ir_sexp_esc(code_sha),
      ")\n",
      "  (trap-mode ",
      xa_ir_sexp_esc(tm_str),
      ")\n",
      "  (trap-symbol ",
      al_if(al_is_null(tsym), [&]() { return "nil"; }, [&]() { return xa_ir_sexp_esc(tsym); }),
      ")\n",
      "  (trap-offset ",
      al_if(al_is_null(oob_off), [&]() { return "nil"; }, [&]() { return al_str(oob_off); }),
      ")\n",
      "  (leaves\n",
      xa_fs_symmap_leaves_sexp(lay, code_bytes, nullptr),
      "  )\n",
      "  (relocations\n",
      xa_fs_symmap_relocs_sexp(r4s, nullptr),
      "  ))\n"
    ));
  }
}

/// Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`.
// local
[[nodiscard]] AlVal xa_fs_mir_x64_relabel(auto ir, auto leaf_set, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto ins1 = [&]() -> AlVal {
      if (((op == int64_t{0}) || (op == int64_t{7}) || (op == int64_t{9})) &&
        al_is_str(al_nth(int64_t{1}, ins)) &&
        al_has(leaf_set, al_nth(int64_t{1}, ins))) {
        return al_cons(op, al_cons(al_cat("xfn:", al_nth(int64_t{1}, ins)), al_tail(al_tail(ins))));
      } else {
        return ins;
      }
    }();
    return xa_fs_mir_x64_relabel(al_tail(ir), leaf_set, al_cons(ins1, acc));
  }
}

/// Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`.
// local
[[nodiscard]] AlVal xa_fs_a64_frame_bytes(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return acc;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) || al_eq(op, al_sym("mov-rr"))) {
      return xa_fs_a64_frame_bytes(al_tail(ir), acc);
    } else if (al_eq(op, al_sym("stp-pre")) &&
      (al_nth(int64_t{3}, ins) == int64_t{31}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0})) {
      return xa_fs_a64_frame_bytes(
        al_tail(ir),
        al_fx_add(acc, al_fx_mul(al_fx_sub(int64_t{0}, al_nth(int64_t{4}, ins)), int64_t{8}))
      );
    } else if (al_eq(op, al_sym("sub-i")) &&
      (al_nth(int64_t{1}, ins) == int64_t{31}) &&
      (al_nth(int64_t{2}, ins) == int64_t{31})) {
      return xa_fs_a64_frame_bytes(al_tail(ir), al_fx_add(acc, al_nth(int64_t{3}, ins)));
    } else {
      return acc;
    }
  }
}

/// Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`.
// local
[[nodiscard]] AlVal xa_fs_mir_x64_entries(auto prepped, auto leaves, auto leaf_set, auto acc) {
  if (al_is_null(prepped)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto ir = xa_fs_mir_x64_relabel(al_tail(al_head(prepped)), leaf_set, nullptr);
    const auto mir_nm = al_cat("xfn:", al_nth(int64_t{0}, al_head(leaves)));
    const auto ent = al_bytes_concat(al_list("(", xa_ir_sexp_esc(mir_nm), " 0 0 t\n", xa_ir_sexp_list(ir), " nil)\n"));
    return xa_fs_mir_x64_entries(al_tail(prepped), al_tail(leaves), leaf_set, al_cons(ent, acc));
  }
}

/// Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`.
// local
[[nodiscard]] AlVal xa_fs_mir_a64_entries(auto prepped, auto lfuncs, auto acc) {
  if (al_is_null(prepped)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto ir = al_tail(al_head(prepped));
    const auto afn = al_head(lfuncs);
    const auto nm = xa_air_fn_name(afn);
    const auto fb = xa_fs_a64_frame_bytes(ir, int64_t{0});
    const auto ent = al_bytes_concat(al_list(
      "(",
      xa_ir_sexp_esc(nm),
      " 0 ",
      al_str(fb),
      " t\n",
      xa_dump_air_a64_insts(ir),
      " nil",
      xa_be_a64_mir_dump_ev_data(afn, ir, nullptr),
      ")\n"
    ));
    return xa_fs_mir_a64_entries(al_tail(prepped), al_tail(lfuncs), al_cons(ent, acc));
  }
}

/// Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels.
// local
[[nodiscard]] AlVal xa_fs_build_mir(auto isa, auto prepped, auto leaves, auto lfuncs) {
  if (al_equal(isa, "x86-64")) {
    return al_bytes_concat(al_list(
      "(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
      xa_fs_mir_x64_entries(prepped, leaves, xa_fs_build_leaf_set(leaves, AlMap{}), nullptr),
      "))\n"
    ));
  } else {
    return al_bytes_concat(al_list(
      xa_be_a64_mir_dump_head("a64-alien-s", nullptr, nullptr),
      "(\n",
      xa_fs_mir_a64_entries(prepped, lfuncs, nullptr),
      "))\n"
    ));
  }
}

/// Best-effort unlink of all staged temp file paths in `tmps`.
// local
// effects: (!fs-rw !try)
[[nodiscard]] AlVal xa_fs_cleanup_tmps(auto tmps) {
  if (al_is_null(tmps)) {
    return nullptr;
  } else {
    [[maybe_unused]] const auto _u = al_try([=]() -> AlVal {
      return al_sys_unlink(al_head(tmps));
    });
    return xa_fs_cleanup_tmps(al_tail(tmps));
  }
}

/// Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order.
// local
// effects: (!fs-rw !try)
[[nodiscard]] AlVal xa_fs_stage_files(auto outputs, auto ts, auto idx, auto staged) {
  if (al_is_null(outputs)) {
    return al_reverse(staged);
  } else {
    const auto it = al_head(outputs);
    const auto dst = al_head(it);
    const auto content = al_tail(it);
    const auto tmp = al_cat(dst, al_cat(".xa-fs-tmp.", al_cat(ts, al_cat(".", al_str(idx)))));
    const auto r = al_try([=]() -> AlVal {
      return al_write_file(tmp, content);
    });
    if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xa_fs_stage_files(
        al_tail(outputs),
        ts,
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(tmp, dst), staged)
      );
    } else {
      (void)(xa_fs_cleanup_tmps(al_cons(tmp, xa_fs_fst_list(staged, nullptr))));
      throw std::runtime_error(al_str(al_cat("freestanding: failed staging output ", al_cat(dst, al_cat(": ", al_str(al_if(al_is_vec(r), [&]() { return al_at_c<1>(r); }, [&]() { return r; })))))));
    }
  }
}

/// Extract list of `car`s from a list of pairs.
// local
[[nodiscard]] AlVal xa_fs_fst_list(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_fs_fst_list(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  }
}

/// Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error.
// local
// effects: (!fs-rw !try)
[[nodiscard]] AlVal xa_fs_publish_staged(auto staged) {
  if (al_is_null(staged)) {
    return true;
  } else {
    const auto it = al_head(staged);
    const auto tmp = al_head(it);
    const auto dst = al_tail(it);
    const auto r = al_try([=]() -> AlVal {
      return sys_rename(tmp, dst);
    });
    if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xa_fs_publish_staged(al_tail(staged));
    } else {
      (void)(xa_fs_cleanup_tmps(xa_fs_fst_list(staged, nullptr)));
      throw std::runtime_error(al_str(al_cat("freestanding: failed publishing output ", al_cat(dst, al_cat(": ", al_str(al_if(al_is_vec(r), [&]() { return al_at_c<1>(r); }, [&]() { return r; })))))));
    }
  }
}

/// Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64.
// local
[[nodiscard]] AlVal xa_fs_build_lmap(auto leaves, auto is_x64, auto m) {
  if (al_is_null(leaves)) {
    return m;
  } else {
    const auto lf = al_head(leaves);
    const auto raw = al_nth(int64_t{0}, lf);
    const auto aw = al_nth(int64_t{3}, lf);
    return xa_fs_build_lmap(al_tail(leaves), is_x64, al_put(m, raw, al_list(raw, nullptr, aw)));
  }
}

/// Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`.
// local
[[nodiscard]] AlVal xa_fs_build_call_set(auto leaves, auto is_x64, auto m) {
  if (al_is_null(leaves)) {
    return al_put(m, "rt_prim_oob", true);
  } else {
    return xa_fs_build_call_set(
      al_tail(leaves),
      is_x64,
      al_put(m, al_nth(int64_t{0}, al_head(leaves)), true)
    );
  }
}

/// Build set of raw leaf names in the module.
// local
[[nodiscard]] AlVal xa_fs_build_leaf_set(auto leaves, auto m) {
  if (al_is_null(leaves)) {
    return m;
  } else {
    return xa_fs_build_leaf_set(
      al_tail(leaves),
      al_put(m, al_nth(int64_t{0}, al_head(leaves)), true)
    );
  }
}

/// Validate all parsed freestanding options and return normalized configuration vector.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_fs_validate_opts(auto opts) {
  const auto td = xa_tgt_lookup(al_get(opts, "target"));
  [[maybe_unused]] const auto _tchk = [&]() -> AlVal {
    if (al_is_pair(td) && al_truthy(xa_tgt_freestanding_p(td))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding: expected freestanding target, got: ", al_str(al_get(opts, "target")))));
    }
  }();
  const auto isa = xa_tgt_isa(td);
  const auto is_x64 = al_equal(isa, "x86-64");
  const auto fpath = al_get(opts, "file");
  [[maybe_unused]] const auto _fchk = [&]() -> AlVal {
    if (al_is_str(fpath) && (al_len(fpath) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("freestanding: missing required --file <path.aln>"));
    }
  }();
  const auto out_obj = al_get(opts, "out-obj");
  const auto out_elf = al_get(opts, "out-elf");
  const auto out_bin = al_get(opts, "out-bin");
  const auto has_obj = (al_is_str(out_obj) && (al_len(out_obj) > int64_t{0}));
  const auto has_elf = (al_is_str(out_elf) && (al_len(out_elf) > int64_t{0}));
  const auto has_bin = (al_is_str(out_bin) && (al_len(out_bin) > int64_t{0}));
  [[maybe_unused]] const auto _pchk = [&]() -> AlVal {
    if (al_truthy(has_obj) || al_truthy(has_elf) || al_truthy(has_bin)) {
      return true;
    } else {
      throw std::runtime_error(al_str("freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required"));
    }
  }();
  [[maybe_unused]] const auto _echk = [&]() -> AlVal {
    if ((!al_truthy(has_elf)) &&
      (al_has(opts, "base-addr") || al_has(opts, "phys-addr") || al_has(opts, "entry"))) {
      throw std::runtime_error(al_str("freestanding: --base-addr, --phys-addr, and --entry require --out-elf"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _schk = [&]() -> AlVal {
    if ((!al_truthy(has_obj)) && al_has(opts, "section")) {
      throw std::runtime_error(al_str("freestanding: --section requires --out-obj"));
    } else {
      return true;
    }
  }();
  const auto sec_name = al_if(al_has(opts, "section"), [&]() { return xa_fs_validate_section(al_get(opts, "section")); }, [&]() { return ".text"; });
  const auto sym_pfx = xa_fs_validate_sym_pfx(al_get(opts, "sym-prefix"));
  const auto leaf_align = xa_fs_validate_leaf_align(al_get(opts, "leaf-align"), (!al_truthy(is_x64)));
  const auto tm = xa_fs_validate_trap_mode(al_get(opts, "trap-mode"), has_obj, has_elf, has_bin);
  const auto cwd = sys_getcwd();
  [[maybe_unused]] const auto _alias = xa_fs_check_path_aliases(
    al_list(
      al_cons("--file", fpath),
      al_cons("--out-obj", out_obj),
      al_cons("--out-elf", out_elf),
      al_cons("--out-bin", out_bin),
      al_cons("--emit-header", al_get(opts, "emit-header")),
      al_cons("--emit-symmap", al_get(opts, "emit-symmap")),
      al_cons("--emit-mir", al_get(opts, "emit-mir"))
    ),
    AlMap{},
    AlMap{},
    cwd
  );
  return std::vector<AlVal>{
    td,
    isa,
    is_x64,
    fpath,
    out_obj,
    out_elf,
    out_bin,
    al_get(opts, "emit-header"),
    al_get(opts, "emit-symmap"),
    al_get(opts, "emit-mir"),
    sec_name,
    sym_pfx,
    leaf_align,
    al_head(tm),
    al_tail(tm),
    (!(al_is_null(al_get(opts, "o2")))),
    (!(al_is_null(al_get(opts, "allow-priv-isa")))),
    (!(al_is_null(al_get(opts, "allow-fp-simd")))),
    al_get(opts, "quoted-defs"),
    al_get(opts, "base-addr"),
    al_get(opts, "phys-addr"),
    al_get(opts, "entry"),
  };
}

/// Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers.
// local
[[nodiscard]] AlVal xa_fs_a64_compile_fns(auto funcs, auto lmap, auto cmod, auto target, auto acc) {
  if (al_is_null(funcs)) {
    return xa_air_ok(al_list(al_reverse(acc), cmod));
  } else {
    const auto r = xa_be_a64_compile_fn_with_tgt(
      al_head(funcs),
      lmap,
      AlMap{},
      cmod,
      nullptr,
      true,
      target
    );
    if (al_truthy(xa_air_err_p(r))) {
      return r;
    } else {
      const auto pl = al_tail(r);
      return xa_fs_a64_compile_fns(
        al_tail(funcs),
        lmap,
        al_nth(int64_t{1}, pl),
        target,
        al_cons(al_nth(int64_t{0}, pl), acc)
      );
    }
  }
}

/// Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode.
// local
[[nodiscard]] AlVal xa_fs_compile_backend(auto lmod, auto leaves, auto priv_m, auto cfg) {
  const auto isa = al_at_c<1>(cfg);
  const auto is_x64 = al_at_c<2>(cfg);
  const auto leaf_align = al_at_c<12>(cfg);
  const auto trap_mode = al_at_c<13>(cfg);
  const auto trap_sym = al_at_c<14>(cfg);
  const auto o2_p = al_at_c<15>(cfg);
  const auto allow_priv = al_at_c<16>(cfg);
  const auto allow_fp = al_at_c<17>(cfg);
  const auto ext_trap_p = (!(al_eq(trap_mode, al_sym("inline"))));
  const auto lmap = xa_fs_build_lmap(leaves, is_x64, AlMap{});
  const auto call_m = xa_fs_build_call_set(leaves, is_x64, AlMap{});
  const auto cmod0 = al_if((al_truthy(is_x64) && al_truthy(o2_p)), [&]() { return xa_cmod_set_o2(xa_cmod_new(), true); }, [&]() { return xa_cmod_new(); });
  const auto cres = [&]() -> AlVal {
    if (al_truthy(is_x64)) {
      return xa_be_x64_compile_mod_full_opts_ex(
        lmod,
        lmap,
        cmod0,
        nullptr,
        true,
        nullptr,
        true,
        ext_trap_p
      );
    } else {
      return xa_fs_a64_compile_fns(
        xa_air_mod_funcs(lmod),
        lmap,
        cmod0,
        xa_air_ra_target_a64(),
        nullptr
      );
    }
  }();
  [[maybe_unused]] const auto _cerr = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(cres))) {
      throw std::runtime_error(al_str(al_cat("freestanding backend failed: ", al_str(al_tail(cres)))));
    } else {
      return true;
    }
  }();
  const auto raw_irs = al_nth(int64_t{0}, al_tail(cres));
  const auto cmod1 = al_nth(int64_t{1}, al_tail(cres));
  [[maybe_unused]] const auto _nd = [&]() -> AlVal {
    if (al_is_null(xa_cmod_xcmdata(cmod1))) {
      return true;
    } else {
      throw std::runtime_error(al_str("freestanding: generated constant/data pool is forbidden on freestanding targets"));
    }
  }();
  const auto prepped = [&]() -> AlVal {
    if (al_truthy(is_x64)) {
      return xa_fs_x64_prep_leaves(
        raw_irs,
        cmod1,
        o2_p,
        ext_trap_p,
        leaf_align,
        al_fx_add(xa_fs_x64_max_lbl_all(raw_irs, int64_t{1000}), int64_t{1}),
        nullptr
      );
    } else {
      return xa_fs_a64_prep_leaves(raw_irs, nullptr);
    }
  }();
  const auto audit_irs = xa_fs_cdr_list(prepped, nullptr);
  [[maybe_unused]] const auto _ma = xa_fs_audit_mir(audit_irs, leaves, isa, call_m, allow_priv, allow_fp, ext_trap_p);
  const auto has_oob = xa_fs_any_oob_p(prepped, is_x64);
  const auto lay_res = xa_fs_layout_leaves(
    prepped,
    leaves,
    isa,
    leaf_align,
    priv_m,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr
  );
  const auto enc = xa_fs_encode_authoritative(
    al_nth(int64_t{0}, lay_res),
    al_nth(int64_t{2}, lay_res),
    isa,
    leaf_align,
    has_oob,
    trap_mode,
    trap_sym
  );
  return al_list(prepped, has_oob, al_nth(int64_t{1}, lay_res), enc);
}

/// Extract list of `cdr`s from a list of pairs in order.
// local
[[nodiscard]] AlVal xa_fs_cdr_list(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_fs_cdr_list(al_tail(ps), al_cons(al_tail(al_head(ps)), acc));
  }
}

/// Assemble all requested output `(path . bytes)` pairs before any file is written.
// local
[[nodiscard]] AlVal xa_fs_build_outputs(auto cfg, auto structs, auto leaves, auto lfuncs, auto prepped, auto has_oob, auto lay, auto enc) {
  const auto td = al_at_c<0>(cfg);
  const auto isa = al_at_c<1>(cfg);
  const auto is_x64 = al_at_c<2>(cfg);
  const auto out_obj = al_at_c<4>(cfg);
  const auto out_elf = al_at_c<5>(cfg);
  const auto out_bin = al_at_c<6>(cfg);
  const auto emit_hdr = al_at_c<7>(cfg);
  const auto emit_sym = al_at_c<8>(cfg);
  const auto emit_mir = al_at_c<9>(cfg);
  const auto sec_name = al_at_c<10>(cfg);
  const auto leaf_align = al_at_c<12>(cfg);
  const auto trap_mode = al_at_c<13>(cfg);
  const auto trap_sym = al_at_c<14>(cfg);
  const auto code_bytes = al_nth(int64_t{0}, enc);
  const auto trelocs = al_nth(int64_t{1}, enc);
  const auto r4s = al_nth(int64_t{2}, enc);
  const auto oob_off = al_nth(int64_t{3}, enc);
  const auto outs = nullptr;
  const auto outs_2 = al_if(al_is_str(emit_hdr), [&]() { return al_cons(al_cons(emit_hdr, xa_fs_build_header(emit_hdr, structs, leaves)), outs); }, [&]() { return outs; });
  const auto outs_3 = al_if(al_is_str(emit_mir), [&]() { return al_cons(al_cons(emit_mir, xa_fs_build_mir(isa, prepped, leaves, lfuncs)), outs_2); }, [&]() { return outs_2; });
  const auto outs_4 = [&]() -> AlVal {
    if (al_is_str(emit_sym)) {
      return al_cons(al_cons(emit_sym, xa_fs_build_symmap(
        emit_sym,
        xa_tgt_name(td),
        isa,
        sec_name,
        leaf_align,
        code_bytes,
        has_oob,
        trap_mode,
        trap_sym,
        oob_off,
        lay,
        r4s
      )), outs_3);
    } else {
      return outs_3;
    }
  }();
  const auto outs_5 = al_if(al_is_str(out_bin), [&]() { return al_cons(al_cons(out_bin, code_bytes), outs_4); }, [&]() { return outs_4; });
  const auto outs_6 = [&]() -> AlVal {
    if (al_is_str(out_obj)) {
      return al_cons(al_cons(out_obj, xa_fs_build_obj(
        isa,
        code_bytes,
        trelocs,
        r4s,
        oob_off,
        has_oob,
        trap_mode,
        trap_sym,
        lay,
        sec_name,
        leaf_align
      )), outs_5);
    } else {
      return outs_5;
    }
  }();
  const auto outs_7 = [&]() -> AlVal {
    if (al_is_str(out_elf)) {
      const auto eoff = xa_fs_find_entry_off(al_at_c<21>(cfg), lay);
      const auto ap = xa_fs_validate_elf_addrs(al_at_c<19>(cfg), al_at_c<20>(cfg), al_len(code_bytes), is_x64);
      return al_cons(al_cons(out_elf, xa_fs_build_elf(
        is_x64,
        code_bytes,
        lay,
        oob_off,
        leaf_align,
        al_head(ap),
        al_tail(ap),
        eoff
      )), outs_6);
    } else {
      return outs_6;
    }
  }();
  return al_reverse(outs_7);
}

/// Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`.
// local
[[nodiscard]] AlVal xa_fs_hl_op_p(auto op, auto is_x64) {
  return al_or(
    al_equal(op, "l.mul"),
    [&]() -> AlVal {
      return al_or(
        al_equal(op, "l.mulh"),
        [&]() -> AlVal {
          return al_or(
            al_equal(op, "l.umulh"),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "l.add"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(op, "l.sub"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(op, "l.eq"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(op, "l.ne"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(op, "l.lt"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(op, "l.le"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(op, "l.gt"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(op, "l.ge"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(op, "l.ult"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(op, "l.ule"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(op, "l.ugt"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(op, "l.uge"),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                is_x64,
                                                                [&]() -> AlVal {
                                                                  return (al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor"));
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

/// Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`.
// local
[[nodiscard]] AlVal xa_fs_hl_big_imm(auto op, auto arg) {
  if (al_eq(xa_air_v_op_tag(arg), al_sym("imm-i")) &&
    (!(al_equal(op, "l.add") && al_equal(arg, sexp(al_sym("imm-i"), int64_t{0}))))) {
    const auto c = xa_air_v_op_arg1(arg);
    if (al_is_int(c) && (!al_is_f64(c)) && (!al_truthy(xa_air_opt_kb_imm32_p(c)))) {
      return c;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`.
// local
[[nodiscard]] AlVal xa_fs_hl_count_insts(auto insts, auto i, auto n, auto is_x64, auto cnt_m, auto ks) {
  if (i >= n) {
    return al_cons(cnt_m, ks);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_fs_hl_op_p(op, is_x64)) && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto c0 = xa_fs_hl_big_imm(op, al_nth(int64_t{0}, args));
      const auto c1 = xa_fs_hl_big_imm(op, al_nth(int64_t{1}, args));
      const auto r0 = [&]() -> AlVal {
        if (al_is_null(c0)) {
          return al_cons(cnt_m, ks);
        } else {
          const auto p = al_if(al_has(cnt_m, c0), [&]() { return al_get(cnt_m, c0); }, [&]() { return int64_t{0}; });
          return al_cons(al_put(cnt_m, c0, al_fx_add(p, int64_t{1})), al_if((p == int64_t{0}), [&]() { return al_cons(c0, ks); }, [&]() { return ks; }));
        }
      }();
      const auto cm1 = al_head(r0);
      const auto ks1 = al_tail(r0);
      const auto r1 = [&]() -> AlVal {
        if (al_is_null(c1)) {
          return r0;
        } else {
          const auto p = al_if(al_has(cm1, c1), [&]() { return al_get(cm1, c1); }, [&]() { return int64_t{0}; });
          return al_cons(al_put(cm1, c1, al_fx_add(p, int64_t{1})), al_if((p == int64_t{0}), [&]() { return al_cons(c1, ks1); }, [&]() { return ks1; }));
        }
      }();
      return xa_fs_hl_count_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        is_x64,
        al_head(r1),
        al_tail(r1)
      );
    } else {
      return xa_fs_hl_count_insts(insts, al_fx_add(i, int64_t{1}), n, is_x64, cnt_m, ks);
    }
  }
}

/// Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`.
// local
[[nodiscard]] AlVal xa_fs_hl_count_blks(auto bids, auto bm, auto is_x64, auto cnt_m, auto ks) {
  if (al_is_null(bids)) {
    return al_cons(cnt_m, ks);
  } else {
    const auto iv = al_get(bm, al_head(bids));
    const auto r = xa_fs_hl_count_insts(iv, int64_t{0}, al_len(iv), is_x64, cnt_m, ks);
    return xa_fs_hl_count_blks(al_tail(bids), bm, is_x64, al_head(r), al_tail(r));
  }
}

/// Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`.
// local
[[nodiscard]] AlVal xa_fs_hl_pre_defs(auto iv, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto k = [&]() -> AlVal {
      if (al_equal(op, "l.add") &&
        al_is_pair(dsts) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      } else {
        return nullptr;
      }
    }();
    const auto m1 = [&]() -> AlVal {
      if ((!al_is_null(k)) &&
        al_is_int(k) &&
        (!al_is_f64(k)) &&
        (!al_truthy(xa_air_opt_kb_imm32_p(k)))) {
        return al_put(m, k, al_nth(int64_t{0}, al_head(dsts)));
      } else {
        return m;
      }
    }();
    return xa_fs_hl_pre_defs(iv, al_fx_add(i, int64_t{1}), n, m1);
  }
}

/// Pick the highest-frequency unchosen constant from `ks` in `cnt-m`.
// local
[[nodiscard]] AlVal xa_fs_hl_pick_best(auto ks, auto cnt_m, auto taken, auto best_k, auto best_w) {
  if (al_is_null(ks)) {
    return best_k;
  } else {
    const auto k = al_head(ks);
    const auto w = al_get(cnt_m, k);
    if ((!(al_has(taken, k))) && (w > best_w)) {
      return xa_fs_hl_pick_best(al_tail(ks), cnt_m, taken, k, w);
    } else {
      return xa_fs_hl_pick_best(al_tail(ks), cnt_m, taken, best_k, best_w);
    }
  }
}

/// Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
/// Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
// local
[[nodiscard]] AlVal xa_fs_hl_pick_n(auto ks, auto cnt_m, auto pre_m, auto valtbl, auto rem, auto id, auto km, auto pkm, auto ins_acc) {
  if (rem <= int64_t{0}) {
    return al_list(km, pkm, al_reverse(ins_acc), id);
  } else {
    const auto bk = xa_fs_hl_pick_best(ks, cnt_m, km, nullptr, int64_t{0});
    if (al_is_null(bk)) {
      return al_list(km, pkm, al_reverse(ins_acc), id);
    } else if (al_has(pre_m, bk)) {
      return xa_fs_hl_pick_n(
        ks,
        cnt_m,
        pre_m,
        valtbl,
        al_fx_sub(rem, int64_t{1}),
        id,
        al_put(km, bk, al_get(pre_m, bk)),
        pkm,
        ins_acc
      );
    } else {
      const auto fr = xa_air_opt_fresh_var("_fshk_", id, valtbl);
      const auto vn = al_head(fr);
      const auto mi = xa_air_mk_inst(
        al_list(al_list(vn, "i64")),
        "l.add",
        al_list(al_list(al_sym("imm-i"), bk), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_fs_hl_pick_n(
        ks,
        cnt_m,
        pre_m,
        valtbl,
        al_fx_sub(rem, int64_t{1}),
        al_tail(fr),
        al_put(km, bk, vn),
        al_put(pkm, bk, vn),
        al_cons(mi, ins_acc)
      );
    }
  }
}

/// Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`.
// local
[[nodiscard]] AlVal xa_fs_hl_rw_insts(auto insts, auto i, auto n, auto is_x64, auto km, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_fs_hl_op_p(op, is_x64)) && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto c0 = xa_fs_hl_big_imm(op, a0);
      const auto c1 = xa_fs_hl_big_imm(op, a1);
      const auto h0 = ((!al_is_null(c0)) && al_has(km, c0));
      const auto h1 = ((!al_is_null(c1)) && al_has(km, c1));
      if (al_truthy(h0) || al_truthy(h1)) {
        const auto na0 = al_if(al_truthy(h0), [&]() { return al_list(al_sym("var"), al_get(km, c0)); }, [&]() { return a0; });
        const auto na1 = al_if(al_truthy(h1), [&]() { return al_list(al_sym("var"), al_get(km, c1)); }, [&]() { return a1; });
        const auto nins = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          al_cons(na0, al_cons(na1, al_tail(al_tail(args)))),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_fs_hl_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          is_x64,
          km,
          al_cons(nins, acc),
          true
        );
      } else {
        return xa_fs_hl_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          is_x64,
          km,
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return xa_fs_hl_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        is_x64,
        km,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Rewrite hoisted immediate operands across every block in `bids`.
// local
[[nodiscard]] AlVal xa_fs_hl_rw_blks(auto bids, auto bm, auto is_x64, auto km) {
  if (al_is_null(bids)) {
    return bm;
  } else {
    const auto b = al_head(bids);
    const auto iv = al_get(bm, b);
    const auto nv = xa_fs_hl_rw_insts(iv, int64_t{0}, al_len(iv), is_x64, km, nullptr, nullptr);
    return xa_fs_hl_rw_blks(
      al_tail(bids),
      al_if(al_is_null(nv), [&]() { return bm; }, [&]() { return al_put(bm, b, nv); }),
      is_x64,
      km
    );
  }
}

/// Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact).
// local
[[nodiscard]] AlVal xa_fs_hl_vec_prepend(auto pins, auto pv, auto i, auto n, auto acc) {
  if (al_is_pair(pins)) {
    return xa_fs_hl_vec_prepend(al_tail(pins), pv, i, n, al_cons(al_head(pins), acc));
  } else if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_fs_hl_vec_prepend(
      nullptr,
      pv,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(pv, i), acc)
    );
  }
}

/// Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders.
// local
[[nodiscard]] AlVal xa_fs_hl_loops(auto hdrs, auto hm, auto preds_m, auto rn, auto rpo, auto blocks, auto blkidx, auto valtbl, auto bm, auto entry_ins, auto id, auto is_x64, auto chg) {
  if (al_is_null(hdrs)) {
    return al_list(bm, entry_ins, id, chg);
  } else {
    const auto h = al_head(hdrs);
    const auto li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
    const auto bids = al_nth(int64_t{1}, li);
    const auto pre = al_nth(int64_t{2}, li);
    if (al_is_null(pre) ||
      (al_is_int(pre) && al_has(hm, pre)) ||
      (!(al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm))))) {
      return xa_fs_hl_loops(
        al_tail(hdrs),
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm,
        entry_ins,
        id,
        is_x64,
        chg
      );
    } else {
      const auto cr = xa_fs_hl_count_blks(bids, bm, is_x64, AlMap{}, nullptr);
      const auto pre_m = [&]() -> AlVal {
        if (al_eq(pre, al_sym("entry"))) {
          return AlMap{};
        } else {
          const auto e0 = al_get(bm, int64_t{0});
          const auto pm0 = xa_fs_hl_pre_defs(e0, int64_t{0}, al_len(e0), AlMap{});
          if (al_is_int(pre) && (!(pre == int64_t{0}))) {
            const auto pv0 = al_get(bm, pre);
            return xa_fs_hl_pre_defs(pv0, int64_t{0}, al_len(pv0), pm0);
          } else {
            return pm0;
          }
        }
      }();
      const auto pr = xa_fs_hl_pick_n(
        al_tail(cr),
        al_head(cr),
        pre_m,
        valtbl,
        int64_t{4},
        id,
        AlMap{},
        AlMap{},
        nullptr
      );
      const auto km = al_nth(int64_t{0}, pr);
      const auto pkm = al_nth(int64_t{1}, pr);
      const auto pins = al_nth(int64_t{2}, pr);
      const auto nid = al_nth(int64_t{3}, pr);
      if (al_len(km) == int64_t{0}) {
        return xa_fs_hl_loops(
          al_tail(hdrs),
          hm,
          preds_m,
          rn,
          rpo,
          blocks,
          blkidx,
          valtbl,
          bm,
          entry_ins,
          nid,
          is_x64,
          chg
        );
      } else {
        const auto bm1 = xa_fs_hl_rw_blks(bids, bm, is_x64, km);
        if (al_is_null(pins)) {
          return xa_fs_hl_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            bm1,
            entry_ins,
            nid,
            is_x64,
            true
          );
        } else if (al_eq(pre, al_sym("entry"))) {
          return xa_fs_hl_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            bm1,
            xa_append_fast(entry_ins, pins),
            nid,
            is_x64,
            true
          );
        } else {
          const auto pv = al_get(bm1, pre);
          const auto pv_rw = xa_fs_hl_rw_insts(pv, int64_t{0}, al_len(pv), is_x64, pkm, nullptr, nullptr);
          const auto pv2 = al_if(al_is_null(pv_rw), [&]() { return pv; }, [&]() { return pv_rw; });
          const auto npv = xa_fs_hl_vec_prepend(pins, pv2, int64_t{0}, al_len(pv2), nullptr);
          return xa_fs_hl_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            al_put(bm1, pre, npv),
            entry_ins,
            nid,
            is_x64,
            true
          );
        }
      }
    }
  }
}

/// Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`.
// local
[[nodiscard]] AlVal xa_fs_hl_lca(auto a, auto b, auto idom, auto rn) {
  if (a == b) {
    return a;
  } else if (al_get(rn, a) > al_get(rn, b)) {
    const auto pa = al_get(idom, a);
    if (al_is_null(pa) || (pa == a)) {
      return int64_t{0};
    } else {
      return xa_fs_hl_lca(pa, b, idom, rn);
    }
  } else {
    const auto pb = al_get(idom, b);
    if (al_is_null(pb) || (pb == b)) {
      return int64_t{0};
    } else {
      return xa_fs_hl_lca(a, pb, idom, rn);
    }
  }
}

/// Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`.
// local
[[nodiscard]] AlVal xa_fs_hl_scan_const_blks(auto bm, auto b, auto nb, auto is_x64, auto idom, auto rn, auto lca_m, auto cnt_m, auto ks) {
  if (b >= nb) {
    return al_list(lca_m, cnt_m, ks);
  } else if (!(al_has(rn, b))) {
    return xa_fs_hl_scan_const_blks(
      bm,
      al_fx_add(b, int64_t{1}),
      nb,
      is_x64,
      idom,
      rn,
      lca_m,
      cnt_m,
      ks
    );
  } else {
    const auto iv = al_get(bm, b);
    const auto cm = al_head(xa_fs_hl_count_insts(iv, int64_t{0}, al_len(iv), is_x64, AlMap{}, nullptr));
    const auto pm = xa_fs_hl_pre_defs(iv, int64_t{0}, al_len(iv), AlMap{});
    const auto r = xa_fs_hl_upd_blks(
      xa_append_fast(al_map_keys(cm), al_map_keys(pm)),
      b,
      idom,
      rn,
      lca_m,
      cnt_m,
      ks
    );
    return xa_fs_hl_scan_const_blks(
      bm,
      al_fx_add(b, int64_t{1}),
      nb,
      is_x64,
      idom,
      rn,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`.
// local
[[nodiscard]] AlVal xa_fs_hl_upd_blks(auto ck, auto b, auto idom, auto rn, auto lca_m, auto cnt_m, auto ks) {
  if (al_is_null(ck)) {
    return al_list(lca_m, cnt_m, ks);
  } else {
    const auto k = al_head(ck);
    if (al_has(lca_m, k)) {
      return xa_fs_hl_upd_blks(
        al_tail(ck),
        b,
        idom,
        rn,
        al_put(lca_m, k, xa_fs_hl_lca(al_get(lca_m, k), b, idom, rn)),
        al_put(cnt_m, k, al_fx_add(al_get(cnt_m, k), int64_t{1})),
        ks
      );
    } else {
      return xa_fs_hl_upd_blks(
        al_tail(ck),
        b,
        idom,
        rn,
        al_put(lca_m, k, b),
        al_put(cnt_m, k, int64_t{1}),
        al_cons(k, ks)
      );
    }
  }
}

/// Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls).
// local
[[nodiscard]] AlVal xa_fs_hl_pick_multi(auto ks, auto lca_m, auto cnt_m, auto valtbl, auto id, auto target_m, auto km, auto pins_m) {
  if (al_is_null(ks)) {
    return al_list(km, pins_m);
  } else {
    const auto k = al_head(ks);
    if (al_get(cnt_m, k) < int64_t{2}) {
      return xa_fs_hl_pick_multi(al_tail(ks), lca_m, cnt_m, valtbl, id, target_m, km, pins_m);
    } else {
      const auto lca = al_get(lca_m, k);
      const auto fr = xa_air_opt_fresh_var("_fslca_", id, valtbl);
      const auto vn = al_head(fr);
      const auto mi = xa_air_mk_inst(
        al_list(al_list(vn, "i64")),
        "l.add",
        al_list(al_list(al_sym("imm-i"), k), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto prev = al_if(al_has(pins_m, lca), [&]() { return al_get(pins_m, lca); }, [&]() { return nullptr; });
      return xa_fs_hl_pick_multi(
        al_tail(ks),
        lca_m,
        cnt_m,
        valtbl,
        al_tail(fr),
        al_put(target_m, k, lca),
        al_put(km, k, vn),
        al_put(pins_m, lca, al_cons(mi, prev))
      );
    }
  }
}

/// Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def.
// local
[[nodiscard]] AlVal xa_fs_hl_drop_dups(auto iv, auto i, auto n, auto km, auto acc, auto subst) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), subst);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto k = [&]() -> AlVal {
      if (al_equal(op, "l.add") &&
        al_is_pair(dsts) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(k)) && al_has(km, k)) {
      return xa_fs_hl_drop_dups(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        km,
        acc,
        al_put(subst, al_nth(int64_t{0}, al_head(dsts)), al_list(al_sym("var"), al_get(km, k)))
      );
    } else {
      return xa_fs_hl_drop_dups(iv, al_fx_add(i, int64_t{1}), n, km, al_cons(ins, acc), subst);
    }
  }
}

/// Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions).
// local
[[nodiscard]] AlVal xa_fs_hl_dedup_lca_pass1(auto bm, auto b, auto nb, auto is_x64, auto km, auto pins_m, auto subst) {
  if (b >= nb) {
    return al_cons(bm, subst);
  } else {
    const auto iv0 = al_get(bm, b);
    const auto dr = xa_fs_hl_drop_dups(iv0, int64_t{0}, al_len(iv0), km, nullptr, subst);
    const auto iv1 = al_head(dr);
    const auto rw = xa_fs_hl_rw_insts(iv1, int64_t{0}, al_len(iv1), is_x64, km, nullptr, nullptr);
    const auto iv2 = al_if(al_is_null(rw), [&]() { return iv1; }, [&]() { return rw; });
    const auto iv3 = al_if(al_has(pins_m, b), [&]() { return xa_fs_hl_vec_prepend(al_get(pins_m, b), iv2, int64_t{0}, al_len(iv2), nullptr); }, [&]() { return iv2; });
    return xa_fs_hl_dedup_lca_pass1(
      al_put(bm, b, iv3),
      al_fx_add(b, int64_t{1}),
      nb,
      is_x64,
      km,
      pins_m,
      al_tail(dr)
    );
  }
}

/// Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`.
// local
[[nodiscard]] AlVal xa_fs_hl_subst_blks(auto blks, auto subst, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(blks);
    const auto iv = xa_air_blk_insts(blk);
    const auto niv = xa_air_opt_subst_insts_if_changed(iv, int64_t{0}, al_len(iv), subst);
    const auto ntm = al_if(al_is_null(xa_air_blk_term(blk)), [&]() { return nullptr; }, [&]() { return xa_air_opt_subst_term(xa_air_blk_term(blk), subst); });
    const auto nblk = xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      niv,
      ntm,
      xa_air_blk_attrs(blk)
    );
    return xa_fs_hl_subst_blks(al_tail(blks), subst, al_cons(nblk, acc));
  }
}

/// True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`).
// local
[[nodiscard]] AlVal xa_fs_hl_all_safe_p(auto bm, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else if (!(al_truthy(xa_air_opt_lh_loop_safe_p(al_list(b), bm)))) {
    return nullptr;
  } else {
    return xa_fs_hl_all_safe_p(bm, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA.
// local
[[nodiscard]] AlVal xa_fs_hoist_imm64_fn(auto fn, auto is_x64) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb <= int64_t{1}) ||
    al_is_null(blkidx) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
    if (al_len(hm) == int64_t{0}) {
      return fn;
    } else {
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto bm0 = xa_air_opt_licm_bm_init(blocks, int64_t{0}, nb, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto res = xa_fs_hl_loops(
        hdrs,
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm0,
        nullptr,
        int64_t{0},
        is_x64,
        nullptr
      );
      const auto bm1 = al_nth(int64_t{0}, res);
      const auto do_lca = al_and(
        al_is_null(al_nth(int64_t{1}, res)),
        [&]() -> AlVal {
          return xa_fs_hl_all_safe_p(bm1, int64_t{0}, nb);
        }
      );
      const auto sc = [&]() -> AlVal {
        if (al_truthy(do_lca)) {
          return xa_fs_hl_scan_const_blks(
            bm1,
            int64_t{0},
            nb,
            is_x64,
            idom,
            rn,
            AlMap{},
            AlMap{},
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      const auto pm = [&]() -> AlVal {
        if (al_is_null(sc)) {
          return nullptr;
        } else {
          return xa_fs_hl_pick_multi(
            al_nth(int64_t{2}, sc),
            al_nth(int64_t{0}, sc),
            al_nth(int64_t{1}, sc),
            valtbl,
            int64_t{0},
            AlMap{},
            AlMap{},
            AlMap{}
          );
        }
      }();
      const auto has_lca = ((!al_is_null(pm)) && (al_len(al_nth(int64_t{0}, pm)) > int64_t{0}));
      const auto lp = [&]() -> AlVal {
        if (al_truthy(has_lca)) {
          return xa_fs_hl_dedup_lca_pass1(
            bm1,
            int64_t{0},
            nb,
            is_x64,
            al_nth(int64_t{0}, pm),
            al_nth(int64_t{1}, pm),
            AlMap{}
          );
        } else {
          return nullptr;
        }
      }();
      const auto bm2 = al_if(al_truthy(has_lca), [&]() { return al_head(lp); }, [&]() { return bm1; });
      const auto subst = al_if(al_truthy(has_lca), [&]() { return al_tail(lp); }, [&]() { return nullptr; });
      const auto chg = al_or(al_nth(int64_t{3}, res), [&]() -> AlVal { return has_lca; });
      if (!al_truthy(chg)) {
        return fn;
      } else {
        const auto blks0 = xa_air_opt_licm_blks_from_bm(blocks, int64_t{0}, nb, bm2, nullptr);
        const auto blks1 = al_if((al_truthy(has_lca) && (al_len(subst) > int64_t{0})), [&]() { return xa_fs_hl_subst_blks(blks0, subst, nullptr); }, [&]() { return blks0; });
        const auto blks2 = al_if(al_is_null(al_nth(int64_t{1}, res)), [&]() { return blks1; }, [&]() { return xa_air_opt_licm_entry_pre(blks1, al_nth(int64_t{1}, res), blkidx, valtbl); });
        return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2));
      }
    }
  }
}

/// Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs.
// local
[[nodiscard]] AlVal xa_fs_tag_o2_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto as0 = xa_air_fn_attrs(fn);
    const auto as1 = al_if(al_truthy(xa_air_v_has_attr_p(as0, "loop-opt")), [&]() { return as0; }, [&]() { return al_cons("loop-opt", as0); });
    const auto as2 = al_if(al_truthy(xa_air_v_has_attr_p(as1, "no-loop-vec")), [&]() { return as1; }, [&]() { return al_cons("no-loop-vec", as1); });
    const auto nfn = xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      as2
    );
    return xa_fs_tag_o2_fns(al_tail(fns), al_cons(nfn, acc));
  }
}

/// Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module.
// local
[[nodiscard]] AlVal xa_fs_hoist_imm64_fns(auto fns, auto is_x64, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_fs_hoist_imm64_fns(
      al_tail(fns),
      is_x64,
      al_cons(xa_fs_hoist_imm64_fn(al_head(fns), is_x64), acc)
    );
  }
}

/// Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants).
// local
[[nodiscard]] AlVal xa_fs_opt_lmod(auto m0, auto o2_p, auto is_x64) {
  const auto m1 = [&]() -> AlVal {
    if (al_truthy(o2_p)) {
      return xa_air_mk_mod(
        xa_air_mod_name(m0),
        xa_air_mod_data(m0),
        xa_fs_tag_o2_fns(xa_air_mod_funcs(m0), nullptr),
        xa_air_mod_attrs(m0)
      );
    } else {
      return m0;
    }
  }();
  const auto opt = xa_air_opt_l_mod(m1);
  const auto lmod0 = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(opt))) {
      throw std::runtime_error(al_str(al_cat("freestanding AIR-L opt failed: ", al_str(al_tail(opt)))));
    } else {
      return al_tail(opt);
    }
  }();
  if (al_truthy(o2_p)) {
    return xa_air_mk_mod(
      xa_air_mod_name(lmod0),
      xa_air_mod_data(lmod0),
      xa_fs_hoist_imm64_fns(xa_air_mod_funcs(lmod0), is_x64, nullptr),
      xa_air_mod_attrs(lmod0)
    );
  } else {
    return lmod0;
  }
}

/// Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xa_fs_compile_cli(auto av) {
  const auto opts = xa_fs_parse_cli(av, AlMap{});
  const auto cfg = xa_fs_validate_opts(opts);
  const auto isa = al_at_c<1>(cfg);
  const auto is_x64 = al_at_c<2>(cfg);
  const auto fpath = al_at_c<3>(cfg);
  const auto sym_pfx = al_at_c<11>(cfg);
  const auto trap_mode = al_at_c<13>(cfg);
  const auto trap_sym = al_at_c<14>(cfg);
  const auto o2_p = al_at_c<15>(cfg);
  const auto allow_priv = al_at_c<16>(cfg);
  const auto allow_fp = al_at_c<17>(cfg);
  const auto qdefs = al_at_c<18>(cfg);
  const auto raw_forms = xa_std_parse_lisp(al_read_file(fpath));
  const auto forms = al_if(al_is_null(qdefs), [&]() { return raw_forms; }, [&]() { return xa_fs_extract_qdefs(raw_forms, qdefs); });
  const auto meta = xa_fs_scan_src_meta(forms, sym_pfx, allow_fp, nullptr, nullptr);
  const auto structs = al_head(meta);
  const auto leaves = al_tail(meta);
  [[maybe_unused]] const auto _nonempty = [&]() -> AlVal {
    if (al_is_pair(leaves)) {
      return true;
    } else {
      throw std::runtime_error(al_str("freestanding: module contains zero leaf definitions"));
    }
  }();
  [[maybe_unused]] const auto _sval = xa_fs_validate_leaf_syms(leaves, trap_mode, trap_sym, AlMap{});
  const auto routines = xa_air_rt_s_expand_mod(forms);
  const auto m0 = xa_air_rt_lower_mod("freestanding", routines, isa);
  const auto lmod = xa_fs_opt_lmod(m0, o2_p, is_x64);
  const auto vr = xa_air_verify_mod_opts(lmod, true);
  [[maybe_unused]] const auto _vchk = [&]() -> AlVal {
    if (al_truthy(al_head(vr))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("freestanding AIR verify failed: ", xa_air_drv_join_errs(al_nth(int64_t{1}, vr), ""))));
    }
  }();
  const auto priv_m = xa_fs_audit_lmod(lmod, isa, xa_fs_build_leaf_set(leaves, AlMap{}), allow_priv, allow_fp);
  const auto be = xa_fs_compile_backend(lmod, leaves, priv_m, cfg);
  const auto outs = xa_fs_build_outputs(
    cfg,
    structs,
    leaves,
    xa_air_mod_funcs(lmod),
    al_nth(int64_t{0}, be),
    al_nth(int64_t{1}, be),
    al_nth(int64_t{2}, be),
    al_nth(int64_t{3}, be)
  );
  const auto staged = xa_fs_stage_files(
    outs,
    al_sub(xa_xif_sha256_hex(sys_random_bytes(int64_t{16})), int64_t{0}, int64_t{16}),
    int64_t{0},
    nullptr
  );
  [[maybe_unused]] const auto _pub = xa_fs_publish_staged(staged);
  return int64_t{0};
}

