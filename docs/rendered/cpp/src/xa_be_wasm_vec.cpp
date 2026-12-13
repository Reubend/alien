// [Alien pure view (cpp) | 190 fns, 0 structs | 2 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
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
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_wasm_init_heap_pages(auto mc);
[[nodiscard]] AlVal xa_be_wasm_env_import_p(auto imps, auto field);
[[nodiscard]] AlVal xa_be_wasm_quote_refs_list(auto xs, auto mod, auto ref);
[[nodiscard]] AlVal xa_be_wasm_mcu_int_params_ok_p(auto ps);
[[nodiscard]] AlVal xa_be_wasm_mcu_scalar_ty_p(auto ty);
[[nodiscard]] AlVal xa_be_wasm_peel_bits_insts(auto aliases, auto acc);
[[nodiscard]] AlVal xa_be_wasm_peel_rebuild(auto ord, auto idx, auto blks, auto body_bid, auto fps, auto al_i, auto acc);
[[nodiscard]] AlVal xa_be_wasm_g_leaf_err();
[[nodiscard]] AlVal xa_be_wasm_gen_export_leaf(auto csym, auto pvts, auto rvt, auto ps, auto wle, auto ret, auto mc);
[[nodiscard]] AlVal xa_be_wasm_shake_own_data(auto xs, auto ref_final, auto has_thunks, auto acc);

/// Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard.
[[nodiscard]] AlVal xa_be_wasm_vec_ready_p() {
  return nullptr;
}

/// Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation.
// local
[[nodiscard]] AlVal xa_be_wasm_fma_helper(auto f32p, auto sub_p) {
  if (al_truthy(sub_p)) {
    if (al_truthy(f32p)) {
      return "rt_fmsub_soft_f32";
    } else {
      return "rt_fmsub_soft_f64";
    }
  } else if (al_truthy(f32p)) {
    return "rt_fma_soft_f32";
  } else {
    return "rt_fma_soft_f64";
  }
}

/// Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change.
[[nodiscard]] AlVal xa_be_wasm_emit_fma(auto ins, auto sub_p, auto fx, auto mc, auto acc) {
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto f32p = al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "f32");
  const auto vt = (al_truthy(f32p) ? int64_t{125} : int64_t{124});
  const auto r = xa_be_wasm_ops(xa_air_inst_args(ins), al_list(vt, vt, vt), fx, mc, acc);
  const auto a = xa_obj_wasm_call(
    xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, sub_p), al_tail(r)),
    al_head(r)
  );
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), vt, fx, a), al_tail(r));
}

/// Map both FP16 shapes to the same exact bit-conversion ABI.
// local
[[nodiscard]] AlVal xa_be_wasm_f16_helper(auto widen_p) {
  if (al_truthy(widen_p)) {
    return "rt_f16_to_f32";
  } else {
    return "rt_f32_to_f16";
  }
}

/// Convert a raw half word or a binary32 value without routing through binary64.
[[nodiscard]] AlVal xa_be_wasm_emit_f16(auto ins, auto widen_p, auto fx, auto mc, auto acc) {
  const auto d = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto r = xa_be_wasm_op(
    al_head(xa_air_inst_args(ins)),
    (al_truthy(widen_p) ? int64_t{126} : int64_t{125}),
    nullptr,
    fx,
    mc,
    acc
  );
  const auto a = xa_obj_wasm_call(
    xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), al_tail(r)),
    al_head(r)
  );
  return al_cons(xa_be_wasm_set(d, (al_truthy(widen_p) ? int64_t{125} : int64_t{126}), fx, a), al_tail(r));
}

/// Push one native-width lane without promoting f32 or altering its bit pattern.
// local
[[nodiscard]] AlVal xa_be_wasm_lane(auto op, auto code, auto k, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_op(op, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(xa_obj_wasm_simd_lane(code, k, al_head(r)), al_tail(r));
}

/// Rebuild a fused float vector by applying the exact scalar helper independently to each lane.
// local
[[nodiscard]] AlVal xa_be_wasm_vfma_lanes(auto args, auto f32p, auto k, auto n, auto call_idx, auto fx, auto mc, auto acc) {
  if (k >= n) {
    return al_cons(acc, mc);
  } else {
    const auto code = (al_truthy(f32p) ? int64_t{31} : int64_t{33});
    const auto ra = xa_be_wasm_lane(al_nth(int64_t{0}, args), code, k, fx, mc, acc);
    const auto rb = xa_be_wasm_lane(al_nth(int64_t{1}, args), code, k, fx, al_tail(ra), al_head(ra));
    const auto rc = xa_be_wasm_lane(al_nth(int64_t{2}, args), code, k, fx, al_tail(rb), al_head(rb));
    const auto a = xa_obj_wasm_simd_lane(
      (al_truthy(f32p) ? int64_t{32} : int64_t{34}),
      k,
      xa_obj_wasm_call(call_idx, al_head(rc))
    );
    return xa_be_wasm_vfma_lanes(
      args,
      f32p,
      al_fx_add(k, int64_t{1}),
      n,
      call_idx,
      fx,
      al_tail(rc),
      a
    );
  }
}

/// Lower integer v.fma lanes as a wrapping product and wrapping sum.
// local
[[nodiscard]] AlVal xa_be_wasm_vfma_int(auto args, auto ety, auto fx, auto mc, auto acc) {
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto r0 = al_if(al_equal(ety, "i8"), [&]() { return xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc); }, [&]() { return xa_be_wasm_vpush2(a, b, xa_be_wasm_vbin_code("v.mul", ety), fx, mc, acc); });
  const auto r1 = xa_be_wasm_op(
    al_nth(int64_t{2}, args),
    int64_t{123},
    nullptr,
    fx,
    al_tail(r0),
    al_head(r0)
  );
  return al_cons(xa_obj_wasm_simd(xa_be_wasm_vbin_code("v.add", ety), al_head(r1)), al_tail(r1));
}

/// Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma.
[[nodiscard]] AlVal xa_be_wasm_emit_vfma(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(al_head(args), fx));
  const auto ety = al_head(vi);
  const auto r = [&]() -> AlVal {
    if (al_truthy(xa_be_wasm_vfl_p(ety))) {
      const auto f32p = al_equal(ety, "f32");
      const auto idx = xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, nullptr), mc);
      const auto r0 = xa_be_wasm_op(al_head(args), int64_t{123}, nullptr, fx, mc, acc);
      return xa_be_wasm_vfma_lanes(
        args,
        f32p,
        int64_t{0},
        al_nth(int64_t{1}, vi),
        idx,
        fx,
        al_tail(r0),
        al_head(r0)
      );
    } else {
      return xa_be_wasm_vfma_int(args, ety, fx, mc, acc);
    }
  }();
  return al_cons(xa_be_wasm_set(d, int64_t{123}, fx, al_head(r)), al_tail(r));
}

/// Widen four unsigned half-word patterns from the selected half of the source vector.
// local
[[nodiscard]] AlVal xa_be_wasm_vf16_widen(auto src, auto base, auto k, auto idx, auto fx, auto mc, auto acc) {
  if (k >= int64_t{4}) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_lane(src, int64_t{25}, al_fx_add(base, k), fx, mc, acc);
    const auto a = xa_obj_wasm_simd_lane(
      int64_t{32},
      k,
      xa_obj_wasm_call(idx, al_cons(int64_t{173}, al_head(r)))
    );
    return xa_be_wasm_vf16_widen(src, base, al_fx_add(k, int64_t{1}), idx, fx, al_tail(r), a);
  }
}

/// Round four binary32 lanes and insert the returned half words at the given result offset.
// local
[[nodiscard]] AlVal xa_be_wasm_vf16_narrow(auto src, auto base, auto k, auto idx, auto fx, auto mc, auto acc) {
  if (k >= int64_t{4}) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_lane(src, int64_t{31}, k, fx, mc, acc);
    const auto a = xa_obj_wasm_simd_lane(
      int64_t{26},
      al_fx_add(base, k),
      al_cons(int64_t{167}, xa_obj_wasm_call(idx, al_head(r)))
    );
    return xa_be_wasm_vf16_narrow(src, base, al_fx_add(k, int64_t{1}), idx, fx, al_tail(r), a);
  }
}

/// Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch.
[[nodiscard]] AlVal xa_be_wasm_emit_vf16(auto ins, auto widen_p, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto idx = xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), mc);
  const auto a0 = xa_obj_wasm_simd_bytes(
    int64_t{12},
    xa_be_wasm_vconst_rep(int64_t{0}, int64_t{8}, int64_t{2}, nullptr),
    acc
  );
  const auto r = [&]() -> AlVal {
    if (al_truthy(widen_p)) {
      return xa_be_wasm_vf16_widen(
        al_head(args),
        al_fx_mul(int64_t{4}, xa_air_v_op_arg1(al_nth(int64_t{1}, args))),
        int64_t{0},
        idx,
        fx,
        mc,
        a0
      );
    } else {
      const auto lo = xa_be_wasm_vf16_narrow(al_head(args), int64_t{0}, int64_t{0}, idx, fx, mc, a0);
      return xa_be_wasm_vf16_narrow(
        al_nth(int64_t{1}, args),
        int64_t{4},
        int64_t{0},
        idx,
        fx,
        al_tail(lo),
        al_head(lo)
      );
    }
  }();
  return al_cons(xa_be_wasm_set(d, int64_t{123}, fx, al_head(r)), al_tail(r));
}

/// True when reversed local-type list `lts` contains at least one `v128` (123) local.
[[nodiscard]] AlVal xa_be_wasm_has_v128_local_p(auto lts) {
  if (al_is_null(lts)) {
    return nullptr;
  } else if (al_head(lts) == int64_t{123}) {
    return true;
  } else {
    return xa_be_wasm_has_v128_local_p(al_tail(lts));
  }
}

/// Push a signed byte dot's four pair sums from the selected half of both inputs.
// local
[[nodiscard]] AlVal xa_be_wasm_sdot_byte_half(auto a, auto b, auto extend, auto fx, auto mc, auto acc) {
  const auto ra = xa_be_wasm_op(a, int64_t{123}, nullptr, fx, mc, acc);
  const auto rb = xa_be_wasm_op(
    b,
    int64_t{123},
    nullptr,
    fx,
    al_tail(ra),
    xa_obj_wasm_simd(extend, al_head(ra))
  );
  return al_cons(xa_obj_wasm_simd(int64_t{186}, xa_obj_wasm_simd(extend, al_head(rb))), al_tail(rb));
}

/// True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals).
// local
[[nodiscard]] AlVal xa_be_wasm_insts_has_sdot_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "v.sdot")) {
    return true;
  } else {
    return xa_be_wasm_insts_has_sdot_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any block in `blks` contains a `v.sdot` instruction.
[[nodiscard]] AlVal xa_be_wasm_fn_has_sdot_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    if (al_truthy(xa_be_wasm_insts_has_sdot_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_wasm_fn_has_sdot_p(blks, al_fx_add(bi, int64_t{1}), nb);
    }
  }
}

/// Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask.
// local
[[nodiscard]] AlVal xa_be_wasm_sdot_shuf_locals(auto tv0, auto tv1, auto mask, auto acc) {
  return xa_obj_wasm_simd_bytes(
    int64_t{13},
    mask,
    xa_obj_wasm_local_get(tv1, xa_obj_wasm_local_get(tv0, acc))
  );
}

/// Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1.
[[nodiscard]] AlVal xa_be_wasm_emit_vsdot(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{1}, args);
  const auto b = al_nth(int64_t{2}, args);
  const auto d0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto ety = al_head(xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)));
  if (al_equal(ety, "i16")) {
    const auto r0 = xa_be_wasm_op(al_head(args), int64_t{123}, nullptr, fx, mc, acc);
    const auto r = xa_be_wasm_vpush2(a, b, int64_t{186}, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_set(d0, int64_t{123}, fx, xa_obj_wasm_simd(int64_t{174}, al_head(r))), al_tail(r));
  } else {
    const auto tv0 = al_get(fx, "tv0");
    const auto tv1 = al_get(fx, "tv1");
    const auto lo = xa_be_wasm_sdot_byte_half(a, b, int64_t{135}, fx, mc, acc);
    const auto hi = xa_be_wasm_sdot_byte_half(
      a,
      b,
      int64_t{136},
      fx,
      al_tail(lo),
      xa_obj_wasm_local_set(tv0, al_head(lo))
    );
    const auto r0 = xa_be_wasm_op(
      al_head(args),
      int64_t{123},
      nullptr,
      fx,
      al_tail(hi),
      xa_obj_wasm_local_set(tv1, al_head(hi))
    );
    const auto ev = xa_be_wasm_sdot_shuf_locals(
      tv0,
      tv1,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{11},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{24},
        int64_t{25},
        int64_t{26},
        int64_t{27}
      ),
      al_head(r0)
    );
    const auto od = xa_be_wasm_sdot_shuf_locals(
      tv0,
      tv1,
      sexp(
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{12},
        int64_t{13},
        int64_t{14},
        int64_t{15},
        int64_t{20},
        int64_t{21},
        int64_t{22},
        int64_t{23},
        int64_t{28},
        int64_t{29},
        int64_t{30},
        int64_t{31}
      ),
      ev
    );
    return al_cons(xa_be_wasm_set(
      d0,
      int64_t{123},
      fx,
      xa_obj_wasm_simd(int64_t{174}, xa_obj_wasm_simd(int64_t{174}, od))
    ), al_tail(r0));
  }
}

/// Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub.
[[nodiscard]] AlVal xa_be_wasm_sdot_fixture_bytes(auto src) {
  const auto parsed = xa_air_parse_str(src);
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto ok = xa_air_verify_mod_opts(m, true);
  const auto fns = [&]() -> AlVal {
    if (al_truthy(al_head(ok))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, ok), "")));
    }
  }();
  const auto infos = al_put(al_put(al_put(AlMap{}, "rt_wasm_oob_trap", sexp(int64_t{0})), "rt_wasm_stack_trap", sexp(int64_t{0})), "__wasm_chk16_off", sexp(int64_t{2}));
  const auto mc = al_put(al_put(AlMap{}, "nogc", AlMap{}), "fns", infos);
  const auto chk = al_nth(int64_t{1}, xa_be_wasm_stub_body("__wasm_chk16_off", mc));
  return xa_obj_wasm_emit(
    al_list(
      al_cons(al_sym("types"), sexp(
        sexp(nullptr, sexp(int64_t{126})),
        sexp(nullptr, nullptr),
        sexp(sexp(int64_t{126}, int64_t{126}), sexp(int64_t{127}))
      )),
      al_cons(al_sym("imports"), sexp(sexp("host", "trap", int64_t{1}), sexp("host", "unused", int64_t{1}))),
      al_cons(al_sym("funcs"), al_list(
        al_list(int64_t{2}, nullptr, al_reverse(chk)),
        xa_be_wasm_simd_fn(al_head(fns), int64_t{0}, int64_t{0}, mc)
      )),
      al_cons(al_sym("memory"), sexp(int64_t{19}, int64_t{19})),
      al_cons(al_sym("globals"), xa_be_wasm_globals(int64_t{1245184}, int64_t{0}, int64_t{0}, mc)),
      al_cons(al_sym("exports"), sexp(sexp("check", int64_t{0}, int64_t{3}), sexp("memory", int64_t{2}, int64_t{0})))
    )
  );
}

/// Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks.
// local
// effects: (!io !fs-ro !exec !try !jit)
[[nodiscard]] AlVal xa_be_wasm_fpx_fixture_bytes(auto src) {
  const auto parsed = xa_air_parse_str(src);
  const auto raw = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto verified = xa_air_m4b_require_verified(xa_air_verify_mod_opts(raw, true));
  const auto td = xa_tgt_lookup("wasm32-unknown-unknown");
  const auto p = xa_obj_prep_lmod(
    sexp(
      sexp(al_sym("extern-c"), al_sym("dummy"), "dummy", nullptr, al_sym("->"), al_sym("i64")),
      sexp(al_sym("def"), al_sym("noop"), nullptr, al_sym("!ffi"), sexp(al_sym("dummy")))
    ),
    td,
    nullptr,
    "",
    nullptr,
    nullptr,
    "all",
    true,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto prepared = al_nth(int64_t{1}, p);
  const auto m = xa_air_mk_mod(
    "fixture",
    xa_air_mod_data(prepared),
    xa_append_fast(xa_air_mod_funcs(raw), xa_air_mod_funcs(prepared)),
    al_cons("privileged", xa_air_mod_attrs(prepared))
  );
  return xa_be_wasm_compile_mod(
    al_nth(int64_t{0}, p),
    m,
    al_nth(int64_t{2}, p),
    al_nth(int64_t{3}, p),
    al_nth(int64_t{4}, p),
    nullptr,
    "",
    nullptr,
    al_nth(int64_t{6}, p),
    td,
    int64_t{65536}
  );
}

/// Write the signed-dot encoding fixture or a full-runtime FP regression fixture.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_be_wasm_sdot_fixture_cli() {
  const auto args = xa_obj_cli_after_dd(al_sys_argv());
  const auto src = al_read_file(al_head(args));
  (void)(xa_obj_write_file(
    al_nth(int64_t{1}, args),
    al_if(al_truthy(al_nth(int64_t{2}, args)), [&]() { return xa_be_wasm_fpx_fixture_bytes(src); }, [&]() { return xa_be_wasm_sdot_fixture_bytes(src); })
  ));
  return int64_t{0};
}

/// Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
/// The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
/// owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
/// Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
[[nodiscard]] AlVal xa_be_wasm_mem_plan(auto image_pages, auto wasi, auto imports, auto mc) {
  const auto raw_max = xa_be_wasm_o(mc, "max-pages");
  const auto max_pages = al_if(al_is_int(raw_max), [&]() { return raw_max; }, [&]() { return xa_be_wasm_max_pages(); });
  [[maybe_unused]] const auto _mchk = [&]() -> AlVal {
    if ((max_pages < int64_t{1}) || (max_pages > int64_t{65536})) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: invalid max-pages ", al_str(max_pages), " (expected 1..65536)")));
    } else {
      return true;
    }
  }();
  const auto imp_mem = (!(al_is_null(xa_be_wasm_o(mc, "import-memory"))));
  [[maybe_unused]] const auto _ichk = [&]() -> AlVal {
    if (al_truthy(imp_mem) && al_truthy(wasi)) {
      throw std::runtime_error(al_str("xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _cchk = [&]() -> AlVal {
    if (al_truthy(imp_mem) && al_truthy(xa_be_wasm_env_import_p(imports, "memory"))) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol ", "\"memory\" also imports env.memory (rename the extern-c symbol)")));
    } else {
      return true;
    }
  }();
  const auto raw_min = xa_be_wasm_o(mc, "min-pages");
  const auto min_pages = [&]() -> AlVal {
    if (al_is_int(raw_min)) {
      return raw_min;
    } else if (max_pages < int64_t{128}) {
      return max_pages;
    } else {
      return int64_t{128};
    }
  }();
  [[maybe_unused]] const auto _nchk = [&]() -> AlVal {
    if ((min_pages < int64_t{1}) || (min_pages > max_pages)) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: min-pages (", al_str(min_pages), ") exceeds max-pages (", al_str(max_pages), ")")));
    } else {
      return true;
    }
  }();
  const auto init_pages = al_if((image_pages > min_pages), [&]() { return image_pages; }, [&]() { return min_pages; });
  const auto heap_pages = xa_be_wasm_init_heap_pages(mc);
  const auto need_pages = al_fx_add(image_pages, heap_pages);
  if (al_truthy(((heap_pages == int64_t{0}) ? (image_pages > max_pages) : (image_pages >= max_pages)))) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: static image (", al_str(image_pages), " pages) meets or exceeds wasm32 memory maximum (", al_str(max_pages), " pages)")));
  } else if (need_pages > max_pages) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: wasm32 memory maximum (", al_str(max_pages), " pages) cannot hold the static image (", al_str(image_pages), " pages) plus the runtime startup heap; it needs at least ", al_str(need_pages), " pages")));
  } else {
    return al_list(init_pages, max_pages, imp_mem);
  }
}

/// Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
/// nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
[[nodiscard]] AlVal xa_be_wasm_init_heap_pages(auto mc) {
  const auto caps = al_get(mc, "caps");
  if ((!al_is_null(caps)) &&
    al_is_null(al_get(caps, "uses-heap")) &&
    al_is_null(al_get(caps, "uses-syms"))) {
    return int64_t{0};
  } else {
    const auto nb = xa_be_wasm_mg(mc, "nursery");
    return al_div(al_fx_add(al_fx_add(al_if(al_is_int(nb), [&]() { return nb; }, [&]() { return int64_t{4194304}; }), int64_t{135168}), int64_t{65535}), int64_t{65536});
  }
}

/// True when an import entry of `imps` (`(module field ...)`) is `env.<field>`.
[[nodiscard]] AlVal xa_be_wasm_env_import_p(auto imps, auto field) {
  if (al_is_null(imps)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(imps)), "env") &&
    al_equal(al_nth(int64_t{1}, al_head(imps)), field)) {
    return true;
  } else {
    return xa_be_wasm_env_import_p(al_tail(imps), field);
  }
}

/// Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
/// data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
[[nodiscard]] AlVal xa_be_wasm_scan_rec_body(auto xs, auto oob_fidx, auto tgs, auto refs, auto tns) {
  if (al_is_null(xs)) {
    return al_list(tgs, refs, tns);
  } else if (al_is_pair(al_head(xs))) {
    const auto h = al_head(al_head(xs));
    if (al_eq(h, al_sym("a32")) || al_eq(h, al_sym("a64"))) {
      return xa_be_wasm_scan_rec_body(
        al_tail(xs),
        oob_fidx,
        tgs,
        al_cons(al_nth(int64_t{1}, al_head(xs)), refs),
        tns
      );
    } else if (al_eq(h, al_sym("tslot"))) {
      return xa_be_wasm_scan_rec_body(
        al_tail(xs),
        oob_fidx,
        tgs,
        refs,
        al_cons(al_nth(int64_t{1}, al_head(xs)), tns)
      );
    } else if (al_eq(h, al_sym("tbr"))) {
      return xa_be_wasm_scan_rec_body(al_tail(xs), oob_fidx, al_cons(oob_fidx, tgs), refs, tns);
    } else {
      return xa_be_wasm_scan_rec_body(al_tail(xs), oob_fidx, tgs, refs, tns);
    }
  } else if ((al_head(xs) == int64_t{16}) ||
    (al_head(xs) == int64_t{18}) ||
    (al_head(xs) == int64_t{210})) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    return xa_be_wasm_scan_rec_body(al_tail(r), oob_fidx, al_cons(al_head(r), tgs), refs, tns);
  } else {
    return xa_be_wasm_scan_rec_body(
      al_head(xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr)),
      oob_fidx,
      tgs,
      refs,
      tns
    );
  }
}

/// Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`.
[[nodiscard]] AlVal xa_be_wasm_scan_recs(auto recs, auto idx, auto oob_fidx, auto cmap, auto rmap, auto tmap) {
  if (al_is_null(recs)) {
    return al_list(cmap, rmap, tmap);
  } else {
    const auto sr = xa_be_wasm_scan_rec_body(
      al_reverse(al_nth(int64_t{4}, al_head(recs))),
      oob_fidx,
      nullptr,
      nullptr,
      nullptr
    );
    return xa_be_wasm_scan_recs(
      al_tail(recs),
      al_fx_add(idx, int64_t{1}),
      oob_fidx,
      al_put(cmap, idx, al_nth(int64_t{0}, sr)),
      al_put(rmap, idx, al_nth(int64_t{1}, sr)),
      al_put(tmap, idx, al_nth(int64_t{2}, sr))
    );
  }
}

/// First non-label opcode in a forward data block, or -1 if none.
// local
[[nodiscard]] AlVal xa_be_wasm_blk_first_op(auto ins) {
  if (al_is_null(ins)) {
    return int64_t{-1};
  } else if (al_head(al_head(ins)) == int64_t{0}) {
    return xa_be_wasm_blk_first_op(al_tail(ins));
  } else {
    return al_head(al_head(ins));
  }
}

/// Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads.
// local
[[nodiscard]] AlVal xa_be_wasm_finalize_blk(auto al_rev, auto body_rev) {
  const auto body = al_reverse(body_rev);
  const auto fop = xa_be_wasm_blk_first_op(body);
  if (al_is_pair(al_rev)) {
    return xa_append_fast(al_reverse(al_rev), body);
  } else if ((fop == int64_t{46}) || (fop == int64_t{47}) || (fop == int64_t{49})) {
    return al_cons(al_list(int64_t{50}), body);
  } else {
    return body;
  }
}

/// True when reversed block body `body` contains any data payload op (anything other than label/align8/align16).
// local
[[nodiscard]] AlVal xa_be_wasm_body_has_payload_p(auto body) {
  if (al_is_null(body)) {
    return nullptr;
  } else {
    const auto op = al_head(al_head(body));
    if ((op == int64_t{0}) || (op == int64_t{50}) || (op == int64_t{51})) {
      return xa_be_wasm_body_has_payload_p(al_tail(body));
    } else {
      return true;
    }
  }
}

/// Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
/// Fails closed if any data payload appears without a preceding label.
[[nodiscard]] AlVal xa_be_wasm_split_data_blocks(auto ins, auto al, auto lbls, auto body, auto in_roots, auto acc) {
  if (al_is_null(ins)) {
    if (al_is_pair(body) && al_is_null(lbls)) {
      throw std::runtime_error(al_str("xa-be-wasm-split-data-blocks: unlabeled data item"));
    } else {
      return al_reverse(al_if(al_is_pair(lbls), [&]() { return al_cons(al_list(lbls, xa_be_wasm_finalize_blk(al, body)), acc); }, [&]() { return acc; }));
    }
  } else {
    const auto x = al_head(ins);
    const auto op = al_head(x);
    if (al_truthy(in_roots)) {
      const auto lbls1 = al_if((op == int64_t{0}), [&]() { return al_cons(al_nth(int64_t{1}, x), lbls); }, [&]() { return lbls; });
      const auto body1 = al_cons(x, body);
      if ((op == int64_t{0}) && al_equal(al_nth(int64_t{1}, x), "rt_static_roots_end")) {
        return xa_be_wasm_split_data_blocks(
          al_tail(ins),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          al_cons(al_list(lbls1, xa_be_wasm_finalize_blk(al, body1)), acc)
        );
      } else {
        return xa_be_wasm_split_data_blocks(al_tail(ins), al, lbls1, body1, true, acc);
      }
    } else if ((op == int64_t{50}) || (op == int64_t{51})) {
      if (al_truthy(xa_be_wasm_body_has_payload_p(body))) {
        if (al_is_null(lbls)) {
          throw std::runtime_error(al_str("xa-be-wasm-split-data-blocks: unlabeled data item"));
        } else {
          return xa_be_wasm_split_data_blocks(
            al_tail(ins),
            al_list(x),
            nullptr,
            nullptr,
            nullptr,
            al_cons(al_list(lbls, xa_be_wasm_finalize_blk(al, body)), acc)
          );
        }
      } else if (al_is_pair(body)) {
        return xa_be_wasm_split_data_blocks(al_tail(ins), al, lbls, al_cons(x, body), nullptr, acc);
      } else {
        return xa_be_wasm_split_data_blocks(al_tail(ins), al_cons(x, al), lbls, body, nullptr, acc);
      }
    } else if (op == int64_t{0}) {
      const auto nm = al_nth(int64_t{1}, x);
      if (al_equal(nm, "rt_static_roots_start")) {
        if (al_is_pair(body) && al_is_null(lbls)) {
          throw std::runtime_error(al_str("xa-be-wasm-split-data-blocks: unlabeled data item"));
        } else {
          const auto acc1 = al_if(al_is_pair(lbls), [&]() { return al_cons(al_list(lbls, xa_be_wasm_finalize_blk(al, body)), acc); }, [&]() { return acc; });
          return xa_be_wasm_split_data_blocks(
            al_tail(ins),
            al_if(al_is_pair(body), [&]() { return nullptr; }, [&]() { return al; }),
            al_list(nm),
            al_list(x),
            true,
            acc1
          );
        }
      } else if (al_truthy(xa_be_wasm_body_has_payload_p(body))) {
        if (al_is_null(lbls)) {
          throw std::runtime_error(al_str("xa-be-wasm-split-data-blocks: unlabeled data item"));
        } else {
          return xa_be_wasm_split_data_blocks(
            al_tail(ins),
            nullptr,
            al_list(nm),
            al_list(x),
            nullptr,
            al_cons(al_list(lbls, xa_be_wasm_finalize_blk(al, body)), acc)
          );
        }
      } else {
        return xa_be_wasm_split_data_blocks(
          al_tail(ins),
          al,
          al_cons(nm, lbls),
          al_cons(x, body),
          nullptr,
          acc
        );
      }
    } else if (al_is_null(lbls)) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm-split-data-blocks: unlabeled data item op ", al_str(op))));
    } else {
      return xa_be_wasm_split_data_blocks(al_tail(ins), al, lbls, al_cons(x, body), nullptr, acc);
    }
  }
}

/// True when any label in `lbls` is present in `ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_blk_live_p(auto lbls, auto ref) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (!(al_is_null(al_get(ref, al_head(lbls))))) {
    return true;
  } else {
    return xa_be_wasm_blk_live_p(al_tail(lbls), ref);
  }
}

/// Collect quad-label references from every block in `blks` that is currently live in `ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_filter_blks_refs(auto blks, auto ref) {
  if (al_is_null(blks)) {
    return ref;
  } else {
    const auto b = al_head(blks);
    return xa_be_wasm_filter_blks_refs(
      al_tail(blks),
      al_if(al_truthy(xa_be_wasm_blk_live_p(al_head(b), ref)), [&]() { return xa_be_wasm_collect_data_refs(al_nth(int64_t{1}, b), ref); }, [&]() { return ref; })
    );
  }
}

/// Flatten instructions of all live blocks in `blks` in original emission order.
[[nodiscard]] AlVal xa_be_wasm_flatten_live_blks(auto blks, auto ref, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    return xa_be_wasm_flatten_live_blks(
      al_tail(blks),
      ref,
      al_if(al_truthy(xa_be_wasm_blk_live_p(al_head(b), ref)), [&]() { return xa_rev_prepend(al_nth(int64_t{1}, b), acc); }, [&]() { return acc; })
    );
  }
}

/// Insert every string in `xs` into label-set map `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_put_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_be_wasm_put_lbls(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Add all data-label references of reachable function indices `ks` from `rmap` into `ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_add_fidx_refs(auto ks, auto rmap, auto ref) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    return xa_be_wasm_add_fidx_refs(
      al_tail(ks),
      rmap,
      xa_be_wasm_put_lbls(al_get(rmap, al_head(ks)), ref)
    );
  }
}

/// Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`.
// local
[[nodiscard]] AlVal xa_be_wasm_data_fix(auto mod, auto funord, auto strord, auto rt_blks, auto raw_blks, auto ref) {
  const auto ref1 = xa_be_wasm_filter_blks_refs(rt_blks, ref);
  const auto ref2 = xa_be_wasm_filter_blks_refs(raw_blks, ref1);
  const auto used_clos = xa_be_wasm_used_fnclos(funord, mod, ref2, nullptr);
  const auto used_strs = xa_be_wasm_used_strs(strord, mod, ref2, nullptr);
  const auto ref3 = xa_be_wasm_collect_data_refs(
    xa_norm_insts(al_reverse(xa_emit_data_fnclos(used_clos, mod, nullptr))),
    ref2
  );
  const auto ref4 = xa_be_wasm_collect_data_refs(
    xa_norm_insts(al_reverse(xa_emit_data_strs(used_strs, mod, nullptr))),
    ref3
  );
  if (al_len(ref4) > al_len(ref)) {
    return xa_be_wasm_data_fix(mod, funord, strord, rt_blks, raw_blks, ref4);
  } else {
    return al_list(ref4, used_strs, used_clos);
  }
}

/// Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`.
// local
[[nodiscard]] AlVal xa_be_wasm_add_fidx_thunks(auto ks, auto tmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_wasm_add_fidx_thunks(
      al_tail(ks),
      tmap,
      xa_rev_prepend(al_get(tmap, al_head(ks)), acc)
    );
  }
}

/// Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scan_thunks_list(auto fnms, auto mc3, auto oob_fidx, auto seen_th, auto ord_rev, auto tgs, auto refs) {
  if (al_is_null(fnms)) {
    return al_list(seen_th, ord_rev, tgs, refs);
  } else {
    const auto fnm = al_head(fnms);
    if (al_is_null(fnm) || (!(al_is_null(al_get(seen_th, fnm))))) {
      return xa_be_wasm_scan_thunks_list(al_tail(fnms), mc3, oob_fidx, seen_th, ord_rev, tgs, refs);
    } else {
      const auto sr = xa_be_wasm_scan_rec_body(
        al_reverse(xa_be_wasm_thunk_body(fnm, mc3)),
        oob_fidx,
        tgs,
        refs,
        nullptr
      );
      return xa_be_wasm_scan_thunks_list(
        xa_append_fast(al_nth(int64_t{2}, sr), al_tail(fnms)),
        mc3,
        oob_fidx,
        al_put(seen_th, fnm, true),
        al_cons(fnm, ord_rev),
        al_nth(int64_t{0}, sr),
        al_nth(int64_t{1}, sr)
      );
    }
  }
}

/// Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_code_lbls_to_fnms(auto ks, auto mc3, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto fnm = xa_be_wasm_code_lbl_name(al_head(ks), mc3);
    return xa_be_wasm_code_lbls_to_fnms(
      al_tail(ks),
      mc3,
      al_if(al_is_null(fnm), [&]() { return acc; }, [&]() { return al_cons(fnm, acc); })
    );
  }
}

/// Filter `tgs` to function indices not yet present in `seen`.
// local
[[nodiscard]] AlVal xa_be_wasm_unseen_tgs(auto tgs, auto seen, auto acc) {
  if (al_is_null(tgs)) {
    return acc;
  } else if (!(al_is_null(al_get(seen, al_head(tgs))))) {
    return xa_be_wasm_unseen_tgs(al_tail(tgs), seen, acc);
  } else {
    return xa_be_wasm_unseen_tgs(al_tail(tgs), seen, al_cons(al_head(tgs), acc));
  }
}

/// Iterate joint function + data + lazy closure-thunk reachability to a fixed point.
// local
[[nodiscard]] AlVal xa_be_wasm_joint_loop(auto roots, auto seen, auto seen_th, auto ord_rev, auto ref, auto cmap, auto rmap, auto tmap, auto mod, auto funord, auto strord, auto rt_blks, auto raw_blks, auto mc3, auto oob_fidx) {
  const auto seen1 = xa_obj_wasm_pp_reach(roots, cmap, seen);
  const auto ks = al_map_keys(seen1);
  const auto ref1 = xa_be_wasm_add_fidx_refs(ks, rmap, ref);
  const auto df = xa_be_wasm_data_fix(mod, funord, strord, rt_blks, raw_blks, ref1);
  const auto ref2 = al_nth(int64_t{0}, df);
  const auto th_cands = xa_be_wasm_code_lbls_to_fnms(
    al_map_keys(ref2),
    mc3,
    xa_be_wasm_add_fidx_thunks(ks, tmap, nullptr)
  );
  const auto tr = xa_be_wasm_scan_thunks_list(th_cands, mc3, oob_fidx, seen_th, ord_rev, nullptr, nullptr);
  const auto seen_th2 = al_nth(int64_t{0}, tr);
  const auto ord_rev2 = al_nth(int64_t{1}, tr);
  const auto new_tgs = xa_be_wasm_unseen_tgs(al_nth(int64_t{2}, tr), seen1, nullptr);
  const auto ref3 = xa_be_wasm_put_lbls(al_nth(int64_t{3}, tr), ref2);
  if (al_is_pair(new_tgs) ||
    (al_len(ref3) > al_len(ref2)) ||
    (al_len(seen_th2) > al_len(seen_th))) {
    return xa_be_wasm_joint_loop(
      new_tgs,
      seen1,
      seen_th2,
      ord_rev2,
      ref3,
      cmap,
      rmap,
      tmap,
      mod,
      funord,
      strord,
      rt_blks,
      raw_blks,
      mc3,
      oob_fidx
    );
  } else {
    return al_list(
      seen1,
      ref3,
      al_nth(int64_t{1}, df),
      al_nth(int64_t{2}, df),
      al_reverse(ord_rev2)
    );
  }
}

/// Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks.
// local
[[nodiscard]] AlVal xa_be_wasm_alloc_thunks(auto fnms, auto mc) {
  if (al_is_null(fnms)) {
    return mc;
  } else {
    return xa_be_wasm_alloc_thunks(
      al_tail(fnms),
      al_tail(xa_be_wasm_thunk_slot(al_head(fnms), mc))
    );
  }
}

/// Filter public export names to functions whose static closure label is already live in `ref-final`.
// local
[[nodiscard]] AlVal xa_be_wasm_filter_live_exports(auto names, auto mod, auto ref_final, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto clbl = xa_clo_lbl_of(al_head(frec), fname, mod);
    return xa_be_wasm_filter_live_exports(
      al_tail(names),
      mod,
      ref_final,
      al_if((!(al_is_null(al_get(ref_final, clbl)))), [&]() { return al_cons(fname, acc); }, [&]() { return acc; })
    );
  }
}

/// Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run.
// local
[[nodiscard]] AlVal xa_be_wasm_emit_zero_slots(auto ents, auto pfx, auto mod, auto acc) {
  if (al_is_null(ents)) {
    return acc;
  } else {
    return xa_be_wasm_emit_zero_slots(
      al_tail(ents),
      pfx,
      mod,
      xa_asm(acc, label(xa_obj_sym(pfx, al_head(al_head(ents)), mod)), quad_data(int64_t{0}))
    );
  }
}

/// Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops.
// local
[[nodiscard]] AlVal xa_be_wasm_emit_packed_blob(auto ents, auto acc) {
  if (al_is_null(ents)) {
    return acc;
  } else {
    const auto s = al_tail(al_head(ents));
    const auto n = al_len(s);
    const auto b0 = (n & int64_t{255});
    const auto b1 = (al_shr(n, int64_t{8}) & int64_t{255});
    const auto b2 = (al_shr(n, int64_t{16}) & int64_t{255});
    const auto b3 = (al_shr(n, int64_t{24}) & int64_t{255});
    const auto hdr = al_bytes_concat(al_list(al_bytes_byte(b0), al_bytes_byte(b1), al_bytes_byte(b2), al_bytes_byte(b3)));
    return xa_be_wasm_emit_packed_blob(
      al_tail(ents),
      al_cons(al_list(int64_t{48}, s), al_cons(al_list(int64_t{48}, hdr), acc))
    );
  }
}

/// Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals.
// local
[[nodiscard]] AlVal xa_be_wasm_build_d7(auto mod, auto lbigs, auto lquos, auto lsyms, auto qbss, auto qdata) {
  const auto d0a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_asm(nullptr, label("xa_user_globals_start"), label("xa_const_globals_start"));
    [[maybe_unused]] const auto _x_th_2 = xa_asm_lbl("xa_wasm_big_slots_start", _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_emit_zero_slots(lbigs, "xbig_", mod, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_emit_zero_slots(lquos, "xq_", mod, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_asm_lbl("xa_wasm_sym_slots_start", _x_th_4);
    return xa_be_wasm_emit_zero_slots(lsyms, "xsym_", mod, _x_th_5);
  }();
  const auto d0b = al_if(al_is_null(qbss), [&]() { return d0a; }, [&]() { return xa_append_fast(qbss, d0a); });
  const auto d0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = d0b;
    [[maybe_unused]] const auto _x_th_2 = xa_asm_lbl("xa_const_globals_end", _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_asm_lbl("xa_mut_globals_start", _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod)), mod, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_asm_lbl("xa_mut_globals_end", _x_th_4);
    return xa_asm_lbl("xa_user_globals_end", _x_th_5);
  }();
  const auto d1 = al_if(al_is_null(lsyms), [&]() { return d0; }, [&]() { return al_cons(al_list(int64_t{50}), xa_be_wasm_emit_packed_blob(lsyms, xa_asm(d0, label("xa_wasm_sym_blob")))); });
  const auto d2 = al_if(al_is_null(lbigs), [&]() { return d1; }, [&]() { return al_cons(al_list(int64_t{50}), xa_be_wasm_emit_packed_blob(lbigs, xa_asm(d1, label("xa_wasm_big_blob")))); });
  if (al_is_null(qdata)) {
    return d2;
  } else {
    return xa_append_fast(qdata, d2);
  }
}

/// Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`.
// local
[[nodiscard]] AlVal xa_be_wasm_build_tail_rev(auto mod, auto ref_final) {
  const auto t0 = [&]() -> AlVal {
    if (al_is_null(al_get(ref_final, "xa_exports_table"))) {
      return nullptr;
    } else {
      [[maybe_unused]] const auto _x_th_1 = xa_asm(nullptr, label("xa_exports_table"));
      [[maybe_unused]] const auto _x_th_2 = xa_emit_data_exports_body(
        xa_be_wasm_filter_live_exports(xa_export_names_for(mod), mod, ref_final, nullptr),
        mod,
        _x_th_1
      );
      return xa_emit_exports_term_onto(_x_th_2);
    }
  }();
  if (al_is_null(al_get(ref_final, "xa_prof_table"))) {
    return t0;
  } else {
    return xa_emit_data_prof_table(mod, t0);
  }
}

/// True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate.
// local
[[nodiscard]] AlVal xa_be_wasm_imm_lbl_p(auto nm) {
  return al_and(
    al_is_str(nm),
    [&]() -> AlVal {
      return (al_string_eq_at(nm, int64_t{0}, "xstr_") ||
        al_string_eq_at(nm, int64_t{0}, "xsymn_") ||
        al_string_eq_at(nm, int64_t{0}, "xbign_") ||
        al_string_eq_at(nm, int64_t{0}, "xen_") ||
        al_string_eq_at(nm, int64_t{0}, "xbw_df64_") ||
        al_string_eq_at(nm, int64_t{0}, "xbw_qsf64_") ||
        al_string_eq_at(nm, int64_t{0}, "xbw_dtv_"));
    }
  );
}

/// Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`.
// local
[[nodiscard]] AlVal xa_be_wasm_dedup_take(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_list((!al_is_null(acc)), al_reverse(acc), nullptr);
  } else {
    const auto op = al_head(al_head(xs));
    if ((op == int64_t{0}) || (op == int64_t{50}) || (op == int64_t{51})) {
      return al_list((!al_is_null(acc)), al_reverse(acc), xs);
    } else if ((op == int64_t{46}) || (op == int64_t{48}) || (op == int64_t{49})) {
      return xa_be_wasm_dedup_take(al_tail(xs), al_cons(al_head(xs), acc));
    } else {
      return al_list(nullptr, nullptr, xs);
    }
  }
}

/// Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`.
[[nodiscard]] AlVal xa_be_wasm_dedup_loop(auto xs, auto pend_al, auto seen, auto aliases, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), aliases);
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if ((op == int64_t{50}) || (op == int64_t{51})) {
      return xa_be_wasm_dedup_loop(al_tail(xs), op, seen, aliases, al_cons(x, acc));
    } else if ((op == int64_t{0}) && al_truthy(xa_be_wasm_imm_lbl_p(al_nth(int64_t{1}, x)))) {
      const auto lbl = al_nth(int64_t{1}, x);
      const auto tk = xa_be_wasm_dedup_take(al_tail(xs), nullptr);
      if (!(al_truthy(al_nth(int64_t{0}, tk)))) {
        return xa_be_wasm_dedup_loop(al_tail(xs), int64_t{0}, seen, aliases, al_cons(x, acc));
      } else {
        const auto al = [&]() -> AlVal {
          if (pend_al > int64_t{0}) {
            return pend_al;
          } else if (al_string_eq_at(lbl, int64_t{0}, "xstr_")) {
            return int64_t{50};
          } else {
            return int64_t{0};
          }
        }();
        const auto key = al_format_sexp(al_cons(al, al_nth(int64_t{1}, tk)));
        const auto canon = al_get(seen, key);
        if (al_is_null(canon)) {
          return xa_be_wasm_dedup_loop(
            al_nth(int64_t{2}, tk),
            int64_t{0},
            al_put(seen, key, lbl),
            aliases,
            xa_rev_prepend(al_nth(int64_t{1}, tk), al_cons(x, acc))
          );
        } else {
          return xa_be_wasm_dedup_loop(
            al_nth(int64_t{2}, tk),
            int64_t{0},
            seen,
            al_put(aliases, lbl, canon),
            acc
          );
        }
      }
    } else {
      return xa_be_wasm_dedup_loop(al_tail(xs), int64_t{0}, seen, aliases, al_cons(x, acc));
    }
  }
}

/// Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`.
// local
[[nodiscard]] AlVal xa_be_wasm_apply_aliases(auto ks, auto aliases, auto amap) {
  if (al_is_null(ks)) {
    return amap;
  } else {
    const auto lbl = al_head(ks);
    const auto a = al_get(amap, al_get(aliases, lbl));
    return xa_be_wasm_apply_aliases(
      al_tail(ks),
      aliases,
      al_if(al_is_null(a), [&]() { return amap; }, [&]() { return al_put(amap, lbl, a); })
    );
  }
}

/// Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
/// Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
[[nodiscard]] AlVal xa_be_wasm_layout_data_shaken(auto pre_recs, auto nimp, auto export_fidxs, auto bclo_refs, auto mc3) {
  const auto mod = al_get(mc3, "cmod");
  const auto oob_fidx = xa_be_wasm_fidx("rt_wasm_oob_trap", mc3);
  const auto sr = xa_be_wasm_scan_recs(pre_recs, nimp, oob_fidx, AlMap{}, AlMap{}, AlMap{});
  const auto rt_blks = xa_be_wasm_split_data_blocks(
    xa_norm_insts(xa_be_wasm_rt_data(bclo_refs)),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto owndata = xa_be_wasm_own_data();
  const auto d7 = xa_be_wasm_build_d7(
    mod,
    al_get(mc3, "live-bigs"),
    al_get(mc3, "live-quos"),
    al_get(mc3, "live-syms"),
    al_get(mc3, "qs-bss"),
    al_get(mc3, "qs-data")
  );
  const auto raw_blks = xa_be_wasm_split_data_blocks(
    xa_norm_insts(xa_air_pool_raw_data(xa_cmod_xcmdata(mod))),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto base_ref = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_put(al_put(al_put(AlMap{}, "rt_static_roots_start", true), "rt_str_empty", true), "rt_semi_size", true);
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_collect_data_refs(owndata, _x_th_1);
    return xa_be_wasm_collect_data_refs(xa_norm_insts(al_reverse(d7)), _x_th_2);
  }();
  const auto jf = xa_be_wasm_joint_loop(
    export_fidxs,
    AlMap{},
    AlMap{},
    nullptr,
    base_ref,
    al_nth(int64_t{0}, sr),
    al_nth(int64_t{1}, sr),
    al_nth(int64_t{2}, sr),
    mod,
    xa_cmod_xcmfunord(mod),
    al_reverse(xa_cmod_xcmstrord(mod)),
    rt_blks,
    raw_blks,
    mc3,
    oob_fidx
  );
  const auto live_seen = al_nth(int64_t{0}, jf);
  const auto ref_final = al_nth(int64_t{1}, jf);
  const auto mc3b = xa_be_wasm_alloc_thunks(al_nth(int64_t{4}, jf), mc3);
  const auto tail_rev = xa_be_wasm_build_tail_rev(mod, ref_final);
  const auto rtdata = xa_be_wasm_flatten_live_blks(rt_blks, ref_final, nullptr);
  const auto raw_kept = xa_be_wasm_flatten_live_blks(raw_blks, ref_final, nullptr);
  const auto own_kept = [&]() -> AlVal {
    if (al_truthy(al_get(mc3b, "mcu-nogc"))) {
      return xa_be_wasm_shake_own_data(
        owndata,
        ref_final,
        al_is_pair(al_get(mc3b, "thunk-ord")),
        nullptr
      );
    } else {
      return owndata;
    }
  }();
  const auto udata = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = d7;
    [[maybe_unused]] const auto _x_th_2 = xa_emit_data_strs(al_nth(int64_t{2}, jf), mod, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rev_prepend(raw_kept, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_emit_data_fnclos(al_nth(int64_t{3}, jf), mod, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rev_prepend(al_reverse(tail_rev), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_reverse(_x_th_5);
    return xa_norm_insts(_x_th_6);
  }();
  const auto data_raw = xa_append_fast(rtdata, xa_append_fast(udata, own_kept));
  const auto dd = xa_be_wasm_dedup_loop(data_raw, int64_t{0}, AlMap{}, AlMap{}, nullptr);
  const auto data_all = al_head(dd);
  const auto daliases = al_tail(dd);
  const auto base = xa_be_wasm_data_base(mc3b);
  const auto p1 = xa_be_wasm_data_pass1(data_all, base, AlMap{});
  const auto ffi_base = xa_be_wasm_align(
    al_if(al_truthy(al_get(mc3b, "mcu-nogc")), [&]() { return al_fx_add(al_head(p1), int64_t{4096}); }, [&]() { return al_head(p1); }),
    int64_t{65536}
  );
  const auto ffi_limit = (ffi_base + xa_be_wasm_ffi_size(mc3b));
  const auto mmap_base = ffi_limit;
  const auto amap0 = xa_be_wasm_apply_aliases(al_map_keys(daliases), daliases, al_tail(p1));
  const auto amap = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = amap0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("rt_wasm_scratch_cells", xa_be_wasm_scratch(mc3b), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("rt_wasm_mmap_base", mmap_base, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("rt_wasm_ffi_base", ffi_base, _x_th_3);
    return xa_be_wasm_mput("rt_wasm_ffi_limit", ffi_limit, _x_th_4);
  }();
  const auto p2 = xa_be_wasm_data_pass2(data_all, base, amap, mc3b, nullptr);
  const auto segs = xa_be_wasm_segments(al_reverse(al_head(p2)), base);
  return al_list(segs, amap, ffi_base, ffi_limit, mmap_base, al_tail(p2), live_seen);
}

/// Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name.
// local
[[nodiscard]] AlVal xa_be_wasm_ufn_lbl_rev(auto flm, auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto nm = al_head(ks);
    const auto h = al_get(flm, nm);
    if (al_is_null(h)) {
      return xa_be_wasm_ufn_lbl_rev(flm, al_tail(ks), m);
    } else {
      const auto m1 = al_if(al_is_str(al_nth(int64_t{0}, h)), [&]() { return al_put(m, al_nth(int64_t{0}, h), nm); }, [&]() { return m; });
      const auto m2 = al_if(al_is_str(al_nth(int64_t{1}, h)), [&]() { return al_put(m1, al_nth(int64_t{1}, h), nm); }, [&]() { return m1; });
      return xa_be_wasm_ufn_lbl_rev(flm, al_tail(ks), m2);
    }
  }
}

/// Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_ufn_resolve(auto s, auto ufn_set, auto lbl_rev) {
  if (!al_is_str(s)) {
    return nullptr;
  } else if (!(al_is_null(al_get(ufn_set, s)))) {
    return s;
  } else {
    const auto hit = al_get(lbl_rev, s);
    if (al_is_str(hit) && (!(al_is_null(al_get(ufn_set, hit))))) {
      return hit;
    } else {
      return nullptr;
    }
  }
}

/// Collect user function names referenced by instructions `i..n-1` of a block.
// local
[[nodiscard]] AlVal xa_be_wasm_ufn_scan_insts(auto insts, auto i, auto n, auto ufn_set, auto lbl_rev, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto cand = [&]() -> AlVal {
      if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "h.clo.new")) {
        return xa_air_v_callee_name(args);
      } else if (al_equal(op, "l.sym.addr")) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_if(al_is_null(cand), [&]() { return nullptr; }, [&]() { return xa_be_wasm_ufn_resolve(cand, ufn_set, lbl_rev); });
    return xa_be_wasm_ufn_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ufn_set,
      lbl_rev,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(hit, acc); })
    );
  }
}

/// Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators).
// local
[[nodiscard]] AlVal xa_be_wasm_ufn_scan_blks(auto blks, auto bi, auto nb, auto ufn_set, auto lbl_rev, auto acc) {
  if (bi >= nb) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto a1 = xa_be_wasm_ufn_scan_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      ufn_set,
      lbl_rev,
      acc
    );
    const auto tm = xa_air_blk_term(b);
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto hit = al_if((al_equal(op, "tailcall") || al_equal(op, "tailcall.u")), [&]() { return xa_be_wasm_ufn_resolve(xa_air_v_callee_name(xa_air_term_args(tm)), ufn_set, lbl_rev); }, [&]() { return nullptr; });
    return xa_be_wasm_ufn_scan_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      ufn_set,
      lbl_rev,
      al_if(al_is_null(hit), [&]() { return a1; }, [&]() { return al_cons(hit, a1); })
    );
  }
}

/// Worklist DFS marking every user function transitively reachable from `wl`.
// local
[[nodiscard]] AlVal xa_be_wasm_ufn_reach(auto wl, auto seen, auto fn_map, auto ufn_set, auto lbl_rev) {
  if (al_is_null(wl)) {
    return seen;
  } else if (!(al_is_null(al_get(seen, al_head(wl))))) {
    return xa_be_wasm_ufn_reach(al_tail(wl), seen, fn_map, ufn_set, lbl_rev);
  } else {
    const auto nm = al_head(wl);
    const auto f = al_get(fn_map, nm);
    const auto blks = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(f); });
    const auto refs = [&]() -> AlVal {
      if (al_is_null(blks)) {
        return nullptr;
      } else {
        return xa_be_wasm_ufn_scan_blks(
          blks,
          int64_t{0},
          xa_air_v_nblks(blks),
          ufn_set,
          lbl_rev,
          nullptr
        );
      }
    }();
    return xa_be_wasm_ufn_reach(
      xa_rev_prepend(refs, al_tail(wl)),
      al_put(seen, nm, true),
      fn_map,
      ufn_set,
      lbl_rev
    );
  }
}

/// Index AIR functions by name into `(cons name->fn name->t)`.
// local
[[nodiscard]] AlVal xa_be_wasm_index_fns(auto fns, auto fn_m, auto set_m) {
  if (al_is_null(fns)) {
    return al_cons(fn_m, set_m);
  } else {
    const auto f = al_head(fns);
    const auto nm = xa_air_fn_name(f);
    return xa_be_wasm_index_fns(al_tail(fns), al_put(fn_m, nm, f), al_put(set_m, nm, true));
  }
}

/// Collect export-c Alien target names into root list `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_exp_targets(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    return xa_be_wasm_exp_targets(al_tail(exps), al_cons(xa_ffi_exp_alien_fn(al_head(exps)), acc));
  }
}

/// Filter AIR functions to those marked in `seen`, preserving module order.
// local
[[nodiscard]] AlVal xa_be_wasm_filter_air_fns(auto fns, auto seen, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    return xa_be_wasm_filter_air_fns(
      al_tail(fns),
      seen,
      al_if(al_is_null(al_get(seen, xa_air_fn_name(f))), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Collect callback Alien target names from `cbs` into root list `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_cb_targets(auto cbs, auto acc) {
  if (al_is_null(cbs)) {
    return acc;
  } else {
    return xa_be_wasm_cb_targets(al_tail(cbs), al_cons(al_nth(int64_t{1}, al_head(cbs)), acc));
  }
}

/// Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`.
// local
[[nodiscard]] AlVal xa_obj_kept_flbls(auto kept, auto flm, auto m) {
  if (al_is_null(kept)) {
    return m;
  } else {
    const auto nm = xa_air_fn_name(al_head(kept));
    const auto h = al_get(flm, nm);
    return xa_obj_kept_flbls(
      al_tail(kept),
      flm,
      al_if((al_is_pair(h) && al_is_str(al_nth(int64_t{0}, h))), [&]() { return al_put(m, al_nth(int64_t{0}, h), true); }, [&]() { return m; })
    );
  }
}

/// Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
/// targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
[[nodiscard]] AlVal xa_obj_shake_user_lmod_pair(auto lmod, [[maybe_unused]] auto cmod, auto top_fn, auto fn_lbl_map, auto lib_p, auto exps, auto cbs) {
  const auto ufns = xa_air_mod_funcs(lmod);
  const auto idx = xa_be_wasm_index_fns(ufns, AlMap{}, AlMap{});
  const auto fn_m = al_head(idx);
  const auto ufn_set = al_tail(idx);
  const auto lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, al_map_keys(fn_lbl_map), AlMap{});
  const auto r0 = xa_be_wasm_cb_targets(cbs, xa_be_wasm_exp_targets(exps, nullptr));
  const auto r1 = al_if((al_is_str(top_fn) && (!(al_is_null(al_get(ufn_set, top_fn))))), [&]() { return al_cons(top_fn, r0); }, [&]() { return r0; });
  const auto r2 = [&]() -> AlVal {
    if (al_truthy(lib_p)) {
      return r1;
    } else {
      const auto ra = al_if((!(al_is_null(al_get(ufn_set, "xa-cli-main")))), [&]() { return al_cons("xa-cli-main", r1); }, [&]() { return r1; });
      if (!(al_is_null(al_get(ufn_set, "main")))) {
        return al_cons("main", ra);
      } else {
        return ra;
      }
    }
  }();
  const auto seen = xa_be_wasm_ufn_reach(r2, AlMap{}, fn_m, ufn_set, lbl_rev);
  const auto kept = xa_be_wasm_filter_air_fns(ufns, seen, nullptr);
  const auto kflbls = xa_obj_kept_flbls(kept, fn_lbl_map, AlMap{});
  return al_list(
    xa_air_mk_mod(
      xa_air_mod_name(lmod),
      xa_air_mod_data(lmod),
      kept,
      xa_air_mod_attrs(lmod)
    ),
    seen,
    kflbls
  );
}

/// Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
/// runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
[[nodiscard]] AlVal xa_be_wasm_shake_user_lmod(auto lmod, auto cmod, auto top_fn, auto fn_lbl_map, auto lib_p, auto exps) {
  const auto ufns = xa_air_mod_funcs(lmod);
  const auto idx = xa_be_wasm_index_fns(ufns, AlMap{}, AlMap{});
  const auto fn_m = al_head(idx);
  const auto ufn_set = al_tail(idx);
  const auto lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, al_map_keys(fn_lbl_map), AlMap{});
  const auto r0 = xa_be_wasm_exp_targets(exps, nullptr);
  const auto r1 = [&]() -> AlVal {
    if ((!al_is_null(xa_cmod_xcmtops(cmod))) &&
      al_is_str(top_fn) &&
      (!(al_is_null(al_get(ufn_set, top_fn))))) {
      return al_cons(top_fn, r0);
    } else {
      return r0;
    }
  }();
  const auto r2 = [&]() -> AlVal {
    if (al_truthy(lib_p)) {
      return r1;
    } else if (!(al_is_null(al_get(ufn_set, "xa-cli-main")))) {
      return al_cons("xa-cli-main", r1);
    } else if (!(al_is_null(al_get(ufn_set, "main")))) {
      return al_cons("main", r1);
    } else {
      return r1;
    }
  }();
  const auto seen = xa_be_wasm_ufn_reach(r2, AlMap{}, fn_m, ufn_set, lbl_rev);
  const auto kept = xa_be_wasm_filter_air_fns(ufns, seen, nullptr);
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    kept,
    xa_air_mod_attrs(lmod)
  );
}

/// True when string `s` contains substring `needle`.
// local
[[nodiscard]] AlVal xa_be_wasm_str_has_p(auto s, auto needle) {
  return (al_is_str(s) && (al_string_find(s, needle, int64_t{0}) >= int64_t{0}));
}

/// Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen).
// local
[[nodiscard]] AlVal xa_be_wasm_caps_all_subtypes(auto m) {
  [[maybe_unused]] const auto _x_th_1 = m;
  [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("uses-heap", true, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("has-f64", true, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("has-f32v", true, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput("has-f64v", true, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput("has-i32v", true, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_mput("has-i64v", true, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_mput("has-u8v", true, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_mput("has-f64s", true, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_mput("has-i64s", true, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_wasm_mput("has-slice", true, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_wasm_mput("has-map", true, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_wasm_mput("has-vec", true, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_wasm_mput("has-big", true, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_wasm_mput("has-pid", true, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_wasm_mput("has-ext-bytes", true, _x_th_15);
  return xa_be_wasm_mput("has-mut-bytes", true, _x_th_16);
}

/// Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_alloc_hdr(auto op_h, auto m) {
  if (!(al_eq(xa_air_v_op_tag(op_h), al_sym("imm-i")))) {
    return xa_be_wasm_caps_all_subtypes(m);
  } else {
    const auto sub = (xa_air_v_op_arg1(op_h) & int64_t{248});
    if (sub == int64_t{24}) {
      return al_put(al_put(m, "uses-heap", true), "uses-syms", true);
    } else if (sub == int64_t{48}) {
      return al_put(al_put(m, "uses-heap", true), "has-big", true);
    } else if (sub == int64_t{56}) {
      return al_put(al_put(m, "uses-heap", true), "has-f64v", true);
    } else if (sub == int64_t{72}) {
      return al_put(al_put(m, "uses-heap", true), "has-pid", true);
    } else if (sub == int64_t{88}) {
      return al_put(al_put(m, "uses-heap", true), "has-f32v", true);
    } else if (sub == int64_t{104}) {
      return al_put(al_put(m, "uses-heap", true), "has-vec", true);
    } else if (sub == int64_t{120}) {
      return al_put(al_put(al_put(m, "uses-heap", true), "has-f64s", true), "has-f64", true);
    } else if (sub == int64_t{136}) {
      return al_put(al_put(m, "uses-heap", true), "has-i64v", true);
    } else if (sub == int64_t{64}) {
      return al_put(al_put(m, "uses-heap", true), "has-ext-bytes", true);
    } else if (sub == int64_t{96}) {
      return al_put(al_put(m, "uses-heap", true), "has-mut-bytes", true);
    } else if (sub == int64_t{152}) {
      return al_put(al_put(m, "uses-heap", true), "has-i64s", true);
    } else if (sub == int64_t{168}) {
      return al_put(al_put(m, "uses-heap", true), "has-map", true);
    } else if (sub == int64_t{184}) {
      return al_put(al_put(m, "uses-heap", true), "has-i32v", true);
    } else if (sub == int64_t{200}) {
      return al_put(al_put(m, "uses-heap", true), "has-slice", true);
    } else if (sub == int64_t{216}) {
      return al_put(al_put(m, "uses-heap", true), "has-f64", true);
    } else if (sub == int64_t{248}) {
      return al_put(al_put(m, "uses-heap", true), "has-u8v", true);
    } else {
      return al_put(m, "uses-heap", true);
    }
  }
}

/// Update capability flags from a runtime callee or builtin-closure target name `nm`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_rt_name(auto nm, auto m) {
  if ((!al_is_str(nm)) || (!(al_string_eq_at(nm, int64_t{0}, "rt_")))) {
    return m;
  } else {
    const auto m0 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_rt_nogc_p(nm)) ||
        al_string_eq_at(nm, int64_t{0}, "rt_err_") ||
        al_equal(nm, "rt_fatal_str") ||
        al_equal(nm, "rt_div_zero") ||
        al_equal(nm, "rt_prim_oob") ||
        al_equal(nm, "rt_sb_stack_err")) {
        return m;
      } else {
        return al_put(m, "uses-heap", true);
      }
    }();
    const auto m1 = [&]() -> AlVal {
      if (al_equal(nm, "rt_intern_buf") ||
        al_equal(nm, "rt_intern_buf_ptr") ||
        al_equal(nm, "rt_b_string_to_symbol") ||
        al_equal(nm, "rt_b_sym") ||
        al_equal(nm, "rt_str_range_to_sym") ||
        al_equal(nm, "rt_b_slice_to_symbol") ||
        al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) ||
        al_equal(nm, "rt_b_format_program") ||
        al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec"))) {
        return al_put(m0, "uses-syms", true);
      } else {
        return m0;
      }
    }();
    const auto m2 = [&]() -> AlVal {
      if (al_string_eq_at(nm, int64_t{0}, "rt_arena_") ||
        al_equal(nm, "rt_b_pmap_vec") ||
        al_equal(nm, "rt_b_pfold") ||
        al_equal(nm, "rt_b_par_run") ||
        al_equal(nm, "rt_b_future") ||
        al_equal(nm, "rt_b_force")) {
        return al_put(m1, "uses-arena", true);
      } else {
        return m1;
      }
    }();
    const auto m3 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "ffi_cleanup")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "val_to_cstr"))) {
        return al_put(m2, "uses-ffi-cleanup", true);
      } else {
        return m2;
      }
    }();
    const auto m4 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "f64")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "f32")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "f16")) ||
        al_equal(nm, "rt_b_sys_wall_seconds") ||
        al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec"))) {
        return al_put(m3, "has-f64", true);
      } else {
        return m3;
      }
    }();
    const auto m5 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "f32_vec")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32"))) {
        return al_put(m4, "has-f32v", true);
      } else {
        return m4;
      }
    }();
    const auto m6 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "f64_vec")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search")) ||
        al_equal(nm, "rt_b_f32_vec_dot_batch") ||
        al_equal(nm, "rt_b_f32_vec_dot_rows")) {
        return al_put(m5, "has-f64v", true);
      } else {
        return m5;
      }
    }();
    const auto m7 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "i32_vec")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch"))) {
        return al_put(m6, "has-i32v", true);
      } else {
        return m6;
      }
    }();
    const auto m8 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "i64_vec")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search"))) {
        return al_put(m7, "has-i64v", true);
      } else {
        return m7;
      }
    }();
    const auto m9 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "u8_vec")) ||
        al_equal(nm, "rt_b_bytes_from_tvec") ||
        al_equal(nm, "rt_b_fd_pread_u8")) {
        return al_put(m8, "has-u8v", true);
      } else {
        return m8;
      }
    }();
    const auto m10 = al_if(al_truthy(xa_be_wasm_str_has_p(nm, "slice")), [&]() { return al_put(m9, "has-slice", true); }, [&]() { return m9; });
    const auto m10b = al_if(al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes")), [&]() { return al_put(m10, "has-ext-bytes", true); }, [&]() { return m10; });
    const auto m10c = al_if(al_truthy(xa_be_wasm_str_has_p(nm, "mut_bytes")), [&]() { return al_put(m10b, "has-mut-bytes", true); }, [&]() { return m10b; });
    const auto m11 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "_map")) ||
        al_equal(nm, "rt_b_make_map") ||
        al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec"))) {
        return al_put(m10c, "has-map", true);
      } else {
        return m10c;
      }
    }();
    const auto m12 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_str_has_p(nm, "_vec")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "vecx")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) ||
        al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec"))) {
        return al_put(m11, "has-vec", true);
      } else {
        return m11;
      }
    }();
    const auto m12b = al_if((al_equal(nm, "rt_b_spawn") || al_equal(nm, "rt_b_self") || al_equal(nm, "rt_b_make_pid")), [&]() { return al_put(m12, "has-pid", true); }, [&]() { return m12; });
    const auto m13 = al_if(al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")), [&]() { return xa_be_wasm_caps_all_subtypes(m12b); }, [&]() { return m12b; });
    if (al_truthy(xa_be_wasm_str_has_p(nm, "big")) ||
      al_equal(nm, "rt_cstr_to_num") ||
      al_equal(nm, "rt_i64_to_val") ||
      al_equal(nm, "rt_u64_to_val") ||
      al_equal(nm, "rt_w1d_u64_to_val") ||
      al_equal(nm, "rt_w1d_i64_to_val") ||
      al_equal(nm, "rt_w1d_i128_to_val") ||
      al_truthy(xa_be_wasm_str_has_p(nm, "rt_b_u64")) ||
      al_equal(nm, "rt_w1d_raws_at") ||
      al_equal(nm, "rt_add2") ||
      al_equal(nm, "rt_sub2") ||
      al_equal(nm, "rt_mul2") ||
      al_equal(nm, "rt_div2") ||
      al_equal(nm, "rt_mod2") ||
      al_equal(nm, "rt_add2_fold") ||
      al_equal(nm, "rt_sub2_fold") ||
      al_equal(nm, "rt_mul2_fold") ||
      al_equal(nm, "rt_neg") ||
      al_equal(nm, "rt_b_add") ||
      al_equal(nm, "rt_b_sub") ||
      al_equal(nm, "rt_b_mul") ||
      al_equal(nm, "rt_b_int") ||
      al_equal(nm, "rt_b_string_to_number") ||
      al_equal(nm, "rt_b_f64_to_int") ||
      al_equal(nm, "rt_b_f64_to_bits") ||
      al_equal(nm, "rt_b_sys_time_ns") ||
      al_equal(nm, "rt_b_bytes_u64_at") ||
      al_equal(nm, "rt_b_bytes_i64_at") ||
      al_equal(nm, "rt_b_bytes_xxh64") ||
      al_equal(nm, "rt_b_i32_vec_sum") ||
      al_equal(nm, "rt_b_i32_vec_dot") ||
      al_equal(nm, "rt_vref_i64s") ||
      al_equal(nm, "rt_ext_bytes_u64_at") ||
      al_equal(nm, "rt_ext_bytes_i64_at") ||
      al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) ||
      al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")) ||
      al_equal(nm, "rt_ffi_i64_to_val") ||
      al_equal(nm, "rt_ffi_u64_to_val") ||
      al_equal(nm, "rt_ffi_read_i64") ||
      al_equal(nm, "rt_ffi_read_u64_be") ||
      al_truthy(xa_be_wasm_str_has_p(nm, "i64_vec"))) {
      return al_put(m13, "has-big", true);
    } else {
      return m13;
    }
  }
}

/// Push vector elements `0..i` of `v` onto worklist `wl`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_push_vec(auto v, auto i, auto wl) {
  if (i < int64_t{0}) {
    return wl;
  } else {
    return xa_be_wasm_caps_push_vec(v, al_fx_sub(i, int64_t{1}), al_cons(al_vec_ref(v, i), wl));
  }
}

/// Push map keys and values of `mp` onto worklist `wl`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_push_map(auto ks, auto mp, auto wl) {
  if (al_is_null(ks)) {
    return wl;
  } else {
    const auto k = al_head(ks);
    return xa_be_wasm_caps_push_map(al_tail(ks), mp, al_cons(k, al_cons(al_get(mp, k), wl)));
  }
}

/// Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_scan_qval(auto wl, auto m) {
  if (al_is_null(wl)) {
    return m;
  } else {
    const auto x = al_head(wl);
    const auto rem = al_tail(wl);
    if (al_is_null(x)) {
      return xa_be_wasm_caps_scan_qval(rem, m);
    } else if (al_is_f64(x)) {
      return xa_be_wasm_caps_scan_qval(rem, al_put(m, "has-f64", true));
    } else if (al_is_int(x)) {
      return xa_be_wasm_caps_scan_qval(
        rem,
        al_if(al_truthy(xa_be_a64_fixnum_fits(x)), [&]() { return m; }, [&]() { return al_put(al_put(m, "has-big", true), "uses-heap", true); })
      );
    } else if (al_is_sym(x)) {
      return xa_be_wasm_caps_scan_qval(
        rem,
        al_if(al_equal(al_string_downcase(al_str(x)), "t"), [&]() { return m; }, [&]() { return al_put(al_put(m, "uses-syms", true), "uses-heap", true); })
      );
    } else if (al_is_pair(x) && al_eq(al_head(x), al_sym("__xa_vec_lit"))) {
      return xa_be_wasm_caps_scan_qval(
        al_cons(al_tail(x), rem),
        al_put(al_put(m, "has-vec", true), "uses-heap", true)
      );
    } else if (al_is_pair(x) && al_eq(al_head(x), al_sym("__xa_map_lit"))) {
      return xa_be_wasm_caps_scan_qval(
        al_cons(al_tail(x), rem),
        al_put(al_put(m, "has-map", true), "uses-heap", true)
      );
    } else if (al_is_pair(x)) {
      return xa_be_wasm_caps_scan_qval(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_put(m, "uses-heap", true)
      );
    } else if (al_is_vec(x)) {
      return xa_be_wasm_caps_scan_qval(
        xa_be_wasm_caps_push_vec(x, al_fx_sub(al_len(x), int64_t{1}), rem),
        al_put(al_put(al_put(m, "has-vec", true), "uses-syms", true), "uses-heap", true)
      );
    } else if (al_is_map(x)) {
      return xa_be_wasm_caps_scan_qval(
        xa_be_wasm_caps_push_map(al_map_keys(x), x, rem),
        al_put(al_put(al_put(m, "has-map", true), "uses-syms", true), "uses-heap", true)
      );
    } else {
      return xa_be_wasm_caps_scan_qval(rem, m);
    }
  }
}

/// Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively).
// local
[[nodiscard]] AlVal xa_be_wasm_caps_data_lbl(auto lbl, auto dm, auto m) {
  const auto e = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, lbl); });
  if (al_is_null(e)) {
    return m;
  } else {
    const auto kd = al_nth(int64_t{0}, e);
    const auto pl = al_nth(int64_t{1}, e);
    if (al_equal(kd, "symbol")) {
      return al_put(al_put(m, "uses-syms", true), "uses-heap", true);
    } else if (al_equal(kd, "bigint")) {
      return al_put(al_put(m, "has-big", true), "uses-heap", true);
    } else if (al_equal(kd, "f64")) {
      return al_put(m, "has-f64", true);
    } else if (al_equal(kd, "u8-vec")) {
      return al_put(m, "has-u8v", true);
    } else if (al_equal(kd, "i32-vec")) {
      return al_put(m, "has-i32v", true);
    } else if (al_equal(kd, "i64-vec")) {
      return al_put(m, "has-i64v", true);
    } else if (al_equal(kd, "map")) {
      return xa_be_wasm_caps_scan_qval(
        al_list(pl),
        al_put(al_put(al_put(m, "has-map", true), "uses-syms", true), "uses-heap", true)
      );
    } else if (al_equal(kd, "vec")) {
      return xa_be_wasm_caps_scan_qval(
        al_list(pl),
        al_put(al_put(al_put(m, "has-vec", true), "uses-syms", true), "uses-heap", true)
      );
    } else if (al_equal(kd, "pair")) {
      return xa_be_wasm_caps_scan_qval(al_list(pl), al_put(m, "uses-heap", true));
    } else {
      return m;
    }
  }
}

/// Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values).
// local
[[nodiscard]] AlVal xa_be_wasm_caps_ops(auto ops, auto dm, auto const_p, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    const auto a1 = xa_air_v_op_arg1(op);
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(const_p) && al_eq(tg, al_sym("imm-sym"))) {
        if (al_equal(al_string_downcase(al_str(a1)), "t")) {
          return m;
        } else {
          return al_put(al_put(m, "uses-syms", true), "uses-heap", true);
        }
      } else if (al_eq(tg, al_sym("imm-f"))) {
        return al_put(m, "has-f64", true);
      } else if (al_truthy(const_p) &&
        al_eq(tg, al_sym("imm-i")) &&
        al_is_int(a1) &&
        (!al_is_f64(a1)) &&
        (!al_truthy(xa_be_a64_fixnum_fits(a1)))) {
        return al_put(al_put(m, "has-big", true), "uses-heap", true);
      } else if (al_eq(tg, al_sym("imm-data"))) {
        return xa_be_wasm_caps_data_lbl(a1, dm, m);
      } else {
        return m;
      }
    }();
    return xa_be_wasm_caps_ops(al_tail(ops), dm, const_p, m1);
  }
}

/// Scan instructions `i..n-1` of a user AIR block updating capability flags `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_insts(auto insts, auto i, auto n, auto dm, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto m1 = xa_be_wasm_caps_ops(args, dm, al_equal(op, "h.const"), m);
    const auto m2 = [&]() -> AlVal {
      if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        return xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m1);
      } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
        return xa_be_wasm_caps_alloc_hdr(al_nth(int64_t{1}, args), m1);
      } else if (al_equal(op, "h.clo.new")) {
        const auto m1b = al_if((xa_list_len(args) > int64_t{1}), [&]() { return al_put(m1, "uses-heap", true); }, [&]() { return m1; });
        const auto bi = xa_builtin_info(xa_air_v_callee_name(args));
        if (al_is_null(bi)) {
          return m1b;
        } else {
          return xa_be_wasm_caps_rt_name(al_nth(int64_t{1}, bi), m1b);
        }
      } else if (al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) {
        return al_put(al_put(m1, "uses-arena", true), "uses-heap", true);
      } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
        return al_put(m1, "uses-heap", true);
      } else {
        return m1;
      }
    }();
    return xa_be_wasm_caps_insts(insts, al_fx_add(i, int64_t{1}), n, dm, m2);
  }
}

/// Scan all blocks and terminators of one user AIR function updating capability flags `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_blks(auto blks, auto bi, auto nb, auto dm, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto m1 = xa_be_wasm_caps_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), dm, m);
    const auto tm = xa_air_blk_term(b);
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto args = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto m2 = xa_be_wasm_caps_ops(args, dm, nullptr, m1);
    const auto m3 = al_if((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")), [&]() { return xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m2); }, [&]() { return m2; });
    return xa_be_wasm_caps_blks(blks, al_fx_add(bi, int64_t{1}), nb, dm, m3);
  }
}

/// Scan all user functions `fns` for capability flags.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_fns(auto fns, auto dm, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_be_wasm_caps_fns(
      al_tail(fns),
      dm,
      xa_be_wasm_caps_blks(blks, int64_t{0}, xa_air_v_nblks(blks), dm, m)
    );
  }
}

/// Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry).
// local
[[nodiscard]] AlVal xa_be_wasm_caps_exp_params(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto ty = al_str(al_tail(al_head(ps)));
    const auto m1 = [&]() -> AlVal {
      if (al_equal(ty, "f64") || al_equal(ty, "f32")) {
        return al_put(al_put(m, "has-f64", true), "uses-heap", true);
      } else if (al_equal(ty, "i64") || al_equal(ty, "u64") || al_equal(ty, "int")) {
        return al_put(al_put(m, "has-big", true), "uses-heap", true);
      } else if (al_equal(ty, "c-str") || al_equal(ty, "c-bytes")) {
        return al_put(m, "uses-heap", true);
      } else if (al_equal(ty, "c-mut-bytes")) {
        return al_put(al_put(al_put(m, "uses-heap", true), "uses-ffi-cleanup", true), "has-mut-bytes", true);
      } else {
        return m;
      }
    }();
    return xa_be_wasm_caps_exp_params(al_tail(ps), m1);
  }
}

/// Update capability flags across all export-c descriptors `exps`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_exps(auto exps, auto m) {
  if (al_is_null(exps)) {
    return m;
  } else {
    return xa_be_wasm_caps_exps(
      al_tail(exps),
      xa_be_wasm_caps_exp_params(xa_ffi_exp_params(al_head(exps)), m)
    );
  }
}

/// Update capability flags from all referenced builtin-closure target names `flbls`.
// local
[[nodiscard]] AlVal xa_be_wasm_caps_flbls(auto flbls, auto m) {
  if (al_is_null(flbls)) {
    return m;
  } else {
    return xa_be_wasm_caps_flbls(al_tail(flbls), xa_be_wasm_caps_rt_name(al_head(flbls), m));
  }
}

/// Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts).
// local
[[nodiscard]] AlVal xa_be_wasm_caps_exts(auto exts, auto m) {
  if (al_is_null(exts)) {
    return m;
  } else {
    const auto rt = al_str(xa_ffi_ext_ret(al_head(exts)));
    const auto m1 = [&]() -> AlVal {
      if (al_equal(rt, "f64") || al_equal(rt, "f32")) {
        return al_put(al_put(m, "has-f64", true), "uses-heap", true);
      } else if (al_equal(rt, "i64") || al_equal(rt, "u64") || al_equal(rt, "int")) {
        return al_put(al_put(m, "has-big", true), "uses-heap", true);
      } else {
        return m;
      }
    }();
    return xa_be_wasm_caps_exts(al_tail(exts), m1);
  }
}

/// Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module.
[[nodiscard]] AlVal xa_be_wasm_analyze_caps(auto lmod, auto dm, auto exps, auto exts, auto bclo_flbls) {
  const auto m0 = al_if(al_is_pair(exts), [&]() { return xa_be_wasm_caps_exts(exts, al_put(AlMap{}, "uses-ffi-cleanup", true)); }, [&]() { return AlMap{}; });
  const auto m1 = xa_be_wasm_caps_exps(exps, m0);
  const auto m2 = xa_be_wasm_caps_flbls(bclo_flbls, m1);
  const auto m3 = xa_be_wasm_caps_fns(xa_air_mod_funcs(lmod), dm, m2);
  if (al_truthy(al_get(m3, "uses-syms"))) {
    return al_put(m3, "uses-heap", true);
  } else {
    return m3;
  }
}

/// Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_rec_data_lbls(auto rev, auto m) {
  if (al_is_null(rev)) {
    return m;
  } else {
    const auto x = al_head(rev);
    return xa_be_wasm_rec_data_lbls(
      al_tail(rev),
      al_if((al_is_pair(x) && (al_eq(al_head(x), al_sym("a32")) || al_eq(al_head(x), al_sym("a64")))), [&]() { return al_put(m, al_nth(int64_t{1}, x), true); }, [&]() { return m; })
    );
  }
}

/// Collect referenced data labels across a list of compiled function records.
// local
[[nodiscard]] AlVal xa_be_wasm_recs_data_lbls(auto recs, auto m) {
  if (al_is_null(recs)) {
    return m;
  } else {
    return xa_be_wasm_recs_data_lbls(
      al_tail(recs),
      xa_be_wasm_rec_data_lbls(al_nth(int64_t{4}, al_head(recs)), m)
    );
  }
}

/// Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_filter_id_ents(auto ents, auto pfx, auto mod, auto ref, auto acc) {
  if (al_is_null(ents)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(ents);
    const auto lbl = xa_obj_sym(pfx, al_head(ent), mod);
    return xa_be_wasm_filter_id_ents(
      al_tail(ents),
      pfx,
      mod,
      ref,
      al_if(al_is_null(al_get(ref, lbl)), [&]() { return acc; }, [&]() { return al_cons(ent, acc); })
    );
  }
}

/// Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_quote_refs(auto qv, auto mod, auto ref) {
  if (al_is_null(qv)) {
    return ref;
  } else if (al_is_sym(qv)) {
    const auto low = al_string_downcase(al_str(qv));
    if (al_equal(low, "t")) {
      return ref;
    } else {
      const auto hit = xa_sb_get(low, xa_cmod_xcmsyms(mod));
      if (al_is_null(hit)) {
        return ref;
      } else {
        return al_put(ref, xa_obj_sym("xsym_", al_tail(hit), mod), true);
      }
    }
  } else if (al_is_int(qv) && (!al_is_f64(qv)) && (!al_truthy(xa_be_a64_fixnum_fits(qv)))) {
    const auto hit = xa_sb_get(al_str(qv), xa_cmod_xcmbigs(mod));
    if (al_is_null(hit)) {
      return ref;
    } else {
      return al_put(ref, xa_obj_sym("xbig_", al_tail(hit), mod), true);
    }
  } else if (al_is_pair(qv)) {
    return xa_be_wasm_quote_refs_list(qv, mod, ref);
  } else {
    return ref;
  }
}

/// Collect symbol and BigInt labels across a quoted list spine (including dotted tails).
// local
[[nodiscard]] AlVal xa_be_wasm_quote_refs_list(auto xs, auto mod, auto ref) {
  if (al_is_null(xs)) {
    return ref;
  } else if (al_is_pair(xs)) {
    return xa_be_wasm_quote_refs_list(
      al_tail(xs),
      mod,
      xa_be_wasm_quote_refs(al_head(xs), mod, ref)
    );
  } else {
    return xa_be_wasm_quote_refs(xs, mod, ref);
  }
}

/// Collect symbol and BigInt labels across all live quotes `quos`.
// local
[[nodiscard]] AlVal xa_be_wasm_quotes_refs(auto quos, auto mod, auto ref) {
  if (al_is_null(quos)) {
    return ref;
  } else {
    return xa_be_wasm_quotes_refs(
      al_tail(quos),
      mod,
      xa_be_wasm_quote_refs(al_tail(al_head(quos)), mod, ref)
    );
  }
}

/// Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
/// Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
[[nodiscard]] AlVal xa_be_wasm_gen_init_program_diet(auto top_fn, auto recs, auto mc0) {
  const auto ref0 = xa_be_wasm_recs_data_lbls(recs, AlMap{});
  const auto cm0 = al_get(mc0, "cmod");
  const auto lquos = xa_be_wasm_filter_id_ents(al_reverse(xa_cmod_xcmquos(cm0)), "xq_", cm0, ref0, nullptr);
  const auto mc = xa_be_wasm_q_intern_all(lquos, mc0);
  const auto cm = al_get(mc, "cmod");
  const auto ref1 = xa_be_wasm_quotes_refs(lquos, cm, ref0);
  const auto lsyms = xa_be_wasm_filter_id_ents(al_reverse(xa_cmod_xcmsymord(cm)), "xsym_", cm, ref1, nullptr);
  const auto lbigs = xa_be_wasm_filter_id_ents(al_reverse(xa_cmod_xcmbigord(cm)), "xbig_", cm, ref1, nullptr);
  const auto has_top = ((!al_is_null(xa_cmod_xcmtops(cm))) && (!(al_is_null(xa_be_wasm_fn_info(top_fn, mc)))));
  const auto nsyms = xa_list_len(lsyms);
  const auto nbigs = xa_list_len(lbigs);
  const auto empty_p = ((nsyms == int64_t{0}) &&
    (nbigs == int64_t{0}) &&
    al_is_null(lquos) &&
    (!al_truthy(has_top)));
  if (al_truthy(empty_p)) {
    return al_cons(al_list("xa_init_program", nullptr, nullptr, nullptr, nullptr), [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = mc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("live-syms", nullptr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("live-bigs", nullptr, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("live-quos", nullptr, _x_th_3);
      return xa_be_wasm_mput("has-init", nullptr, _x_th_4);
    }());
  } else {
    const auto qsr = xa_be_wasm_qs_build(lquos, mc);
    const auto equos = al_nth(int64_t{0}, qsr);
    const auto qbss = al_nth(int64_t{1}, qsr);
    const auto qdata = al_nth(int64_t{2}, qsr);
    const auto qnc = al_nth(int64_t{3}, qsr);
    const auto qnr = al_nth(int64_t{4}, qsr);
    const auto mc1 = al_nth(int64_t{5}, qsr);
    const auto need_q = al_is_pair(equos);
    const auto nslots = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_q_need_slots(equos); }, [&]() { return int64_t{0}; });
    [[maybe_unused]] const auto _chk = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_q_check_cap(nslots, mc1); }, [&]() { return true; });
    const auto fx = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_gen_fx(int64_t{0}, nslots); }, [&]() { return nullptr; });
    const auto a0 = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_pro(fx, mc1, nullptr); }, [&]() { return nullptr; });
    const auto a1 = [&]() -> AlVal {
      if (nsyms == int64_t{0}) {
        return a0;
      } else {
        [[maybe_unused]] const auto _x_th_1 = a0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_addr64("xa_wasm_sym_slots_start", int64_t{0}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(nsyms, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_addr64("xa_wasm_sym_blob", int64_t{0}, _x_th_3);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_syms_wasm", mc1), _x_th_4);
      }
    }();
    const auto a2 = [&]() -> AlVal {
      if (nbigs == int64_t{0}) {
        return a1;
      } else {
        [[maybe_unused]] const auto _x_th_1 = a1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_addr64("xa_wasm_big_slots_start", int64_t{0}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(nbigs, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_addr64("xa_wasm_big_blob", int64_t{0}, _x_th_3);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_bigs_wasm", mc1), _x_th_4);
      }
    }();
    const auto a2q = [&]() -> AlVal {
      if (qnc == int64_t{0}) {
        return a2;
      } else {
        [[maybe_unused]] const auto _x_th_1 = a2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_addr32("xa_qs_cells", int64_t{0}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_addr32("xqp_all", int64_t{0}, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i32_const(qnc, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_addr32("xa_qs_src", int64_t{0}, _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_addr32("xa_qs_roots", int64_t{0}, _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_i32_const(qnr, _x_th_6);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_qs_unpack", mc1), _x_th_7);
      }
    }();
    const auto r3 = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_init_quotes(equos, fx, mc1, a2q); }, [&]() { return al_cons(a2q, mc1); });
    const auto mc3 = al_tail(r3);
    const auto a4 = [&]() -> AlVal {
      if (al_truthy(has_top)) {
        const auto a = xa_obj_wasm_call(xa_be_wasm_fidx(top_fn, mc3), al_head(r3));
        const auto info = xa_be_wasm_fn_info(top_fn, mc3);
        if (al_is_null(xa_be_wasm_info_rvt(info))) {
          return a;
        } else {
          return xa_obj_wasm_drop(xa_be_wasm_call_legacy(info, a));
        }
      } else {
        return al_head(r3);
      }
    }();
    const auto a5 = al_if(al_truthy(need_q), [&]() { return xa_be_wasm_epi(fx, mc3, a4); }, [&]() { return a4; });
    return al_cons(al_list(
      "xa_init_program",
      nullptr,
      nullptr,
      al_if(al_truthy(need_q), [&]() { return xa_be_wasm_gen_locals(); }, [&]() { return nullptr; }),
      a5
    ), [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = mc3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("live-syms", lsyms, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("live-bigs", lbigs, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("live-quos", lquos, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput("qs-bss", qbss, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput("qs-data", qdata, _x_th_5);
      return xa_be_wasm_mput("has-init", true, _x_th_6);
    }());
  }
}

/// Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_wrap(auto v, auto ty) {
  if (al_equal(ty, "b1")) {
    if (al_mod(v, int64_t{2}) == int64_t{0}) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(ty, "i8")) {
    const auto u = al_mod(v, int64_t{256});
    if (u >= int64_t{128}) {
      return (u - int64_t{256});
    } else {
      return u;
    }
  } else if (al_equal(ty, "i16")) {
    const auto u = al_mod(v, int64_t{65536});
    if (u >= int64_t{32768}) {
      return (u - int64_t{65536});
    } else {
      return u;
    }
  } else if (al_equal(ty, "i32")) {
    const auto u = al_mod(v, int64_t{4294967296LL});
    if (u >= int64_t{2147483648LL}) {
      return (u - int64_t{4294967296LL});
    } else {
      return u;
    }
  } else if (al_equal(ty, "i64") || al_equal(ty, "ptr") || al_equal(ty, "val")) {
    return xa_obj_wasm_norm_i64(v);
  } else {
    return nullptr;
  }
}

/// AIR type name of operand `op` using function value table `valtbl`.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_opty(auto op, auto valtbl) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_wasm_vty(xa_air_v_op_arg1(op), valtbl);
  } else {
    return xa_be_wasm_tyname(xa_air_v_op_type(op, nullptr));
  }
}

/// Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_of(auto op, auto cm) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(op);
    if (al_is_int(v)) {
      return xa_obj_wasm_norm_i64(v);
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    return al_get(cm, xa_air_v_op_arg1(op));
  } else {
    return nullptr;
  }
}

/// Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_bin(auto op, auto ins, auto args, auto cm) {
  const auto a = xa_be_wasm_pconst_of(al_nth(int64_t{0}, args), cm);
  const auto b = xa_be_wasm_pconst_of(al_nth(int64_t{1}, args), cm);
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins))));
  const auto cmp_p = (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge"));
  if (al_equal(op, "l.and") &&
    ((al_is_int(a) && (a == int64_t{0})) || (al_is_int(b) && (b == int64_t{0})))) {
    return int64_t{0};
  } else if (al_equal(op, "l.or") &&
    al_equal(dt, "b1") &&
    ((al_is_int(a) && (!(xa_obj_wasm_norm_i32(a) == int64_t{0}))) ||
      (al_is_int(b) && (!(xa_obj_wasm_norm_i32(b) == int64_t{0}))))) {
    return int64_t{1};
  } else if ((!al_is_int(a)) || (!al_is_int(b))) {
    return nullptr;
  } else if (al_truthy(cmp_p)) {
    const auto wa = xa_obj_wasm_norm_i64(a);
    const auto wb = xa_obj_wasm_norm_i64(b);
    if (al_equal(op, "l.eq")) {
      if (wa == wb) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "l.ne")) {
      if (!(wa == wb)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "l.lt")) {
      if (wa < wb) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "l.le")) {
      if (wa <= wb) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "l.gt")) {
      if (wa > wb) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else {
      if (wa >= wb) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }
  } else if (al_equal(dt, "b1")) {
    const auto ba = xa_obj_wasm_norm_i32(a);
    const auto bb = xa_obj_wasm_norm_i32(b);
    if (al_equal(op, "l.and")) {
      return xa_obj_wasm_norm_i32((ba & bb));
    } else if (al_equal(op, "l.or")) {
      return xa_obj_wasm_norm_i32((ba | bb));
    } else if (al_equal(op, "l.xor")) {
      return xa_obj_wasm_norm_i32((ba ^ bb));
    } else {
      return nullptr;
    }
  } else {
    const auto wa = xa_be_wasm_pconst_wrap(a, dt);
    const auto wb = xa_be_wasm_pconst_wrap(b, dt);
    if (al_is_null(wa) || al_is_null(wb)) {
      return nullptr;
    } else if (al_equal(op, "l.add")) {
      return xa_be_wasm_pconst_wrap((wa + wb), dt);
    } else if (al_equal(op, "l.sub")) {
      return xa_be_wasm_pconst_wrap((wa - wb), dt);
    } else if (al_equal(op, "l.and") &&
      al_truthy(xa_be_a64_fixnum_fits(wa)) &&
      al_truthy(xa_be_a64_fixnum_fits(wb))) {
      return xa_be_wasm_pconst_wrap((wa & wb), dt);
    } else if (al_equal(op, "l.or") &&
      al_truthy(xa_be_a64_fixnum_fits(wa)) &&
      al_truthy(xa_be_a64_fixnum_fits(wb))) {
      return xa_be_wasm_pconst_wrap((wa | wb), dt);
    } else if (al_equal(op, "l.xor") &&
      al_truthy(xa_be_a64_fixnum_fits(wa)) &&
      al_truthy(xa_be_a64_fixnum_fits(wb))) {
      return xa_be_wasm_pconst_wrap((wa ^ wb), dt);
    } else {
      return nullptr;
    }
  }
}

/// Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_inst(auto ins, auto cm, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "l.tc.load")) {
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rem = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto sn = xa_air_v_tc_slot_name(al_head(rem));
    if (al_is_pair(al_tail(rem))) {
      return nullptr;
    } else if (al_equal(sn, "base")) {
      return int64_t{4096};
    } else if (al_equal(sn, "sandbox")) {
      return int64_t{0};
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.cpu.has")) {
    return int64_t{0};
  } else if (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc")) {
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rem = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto ba = xa_be_wasm_pconst_of(al_nth(int64_t{0}, rem), cm);
    const auto oa = al_if(al_is_pair(al_tail(rem)), [&]() { return xa_be_wasm_pconst_of(al_nth(int64_t{1}, rem), cm); }, [&]() { return int64_t{0}; });
    if (al_is_int(ba) && al_is_int(oa) && (xa_obj_wasm_norm_i64((ba + oa)) == int64_t{4416})) {
      return int64_t{0};
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.ptr.to.i64") || al_equal(op, "h.refine")) {
    return xa_be_wasm_pconst_of(al_head(args), cm);
  } else if (al_equal(op, "l.zext") || al_equal(op, "l.sext") || al_equal(op, "l.trunc")) {
    const auto ty = xa_be_wasm_imm_type(args);
    const auto src = al_if(al_is_null(ty), [&]() { return al_head(args); }, [&]() { return al_nth(int64_t{1}, args); });
    const auto v = xa_be_wasm_pconst_of(src, cm);
    const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins))));
    const auto sty = xa_be_wasm_pconst_opty(src, valtbl);
    if (!al_is_int(v)) {
      return nullptr;
    } else if (v == int64_t{0}) {
      return int64_t{0};
    } else if (al_equal(op, "l.sext") && al_equal(sty, "b1")) {
      if (v == int64_t{1}) {
        return int64_t{-1};
      } else {
        return nullptr;
      }
    } else if (v == int64_t{1}) {
      return xa_be_wasm_pconst_wrap(int64_t{1}, dt);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.not")) {
    const auto d = al_head(xa_air_inst_dsts(ins));
    const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    const auto v = xa_be_wasm_pconst_of(al_head(args), cm);
    if (al_equal(dt, "b1") && al_is_int(v)) {
      if (v == int64_t{0}) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.select")) {
    const auto c = xa_be_wasm_pconst_of(al_nth(int64_t{0}, args), cm);
    if (al_is_int(c)) {
      const auto v = xa_be_wasm_pconst_of(
        al_if((c == int64_t{0}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return al_nth(int64_t{1}, args); }),
        cm
      );
      if (al_is_int(v)) {
        return xa_be_wasm_pconst_wrap(
          v,
          xa_be_wasm_tyname(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins))))
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge")) {
    return xa_be_wasm_pconst_bin(op, ins, args, cm);
  } else {
    return nullptr;
  }
}

/// Scan instructions `i..n-1` of a block, recording constant results into `cm`.
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_insts(auto insts, auto i, auto n, auto cm, auto valtbl) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto v = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_be_wasm_pconst_inst(ins, cm, valtbl); }, [&]() { return nullptr; });
    return xa_be_wasm_pconst_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(v), [&]() { return cm; }, [&]() { return al_put(cm, xa_air_v_dst_name(al_head(ds)), v); }),
      valtbl
    );
  }
}

/// Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params).
// local
[[nodiscard]] AlVal xa_be_wasm_pconst_blks(auto blks, auto bi, auto nb, auto cm, auto valtbl) {
  if (bi >= nb) {
    return cm;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_pconst_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      xa_be_wasm_pconst_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), cm, valtbl),
      valtbl
    );
  }
}

/// Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_fold_blks(auto blks, auto bi, auto nb, auto cm, auto acc, auto folded) {
  if (bi >= nb) {
    return al_cons(acc, folded);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    if ((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")) {
      const auto args = xa_air_term_args(tm);
      const auto cv = xa_be_wasm_pconst_of(al_nth(int64_t{0}, args), cm);
      if (al_is_int(cv)) {
        const auto tgt = al_if((cv == int64_t{0}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return al_nth(int64_t{1}, args); });
        const auto ntm = xa_air_mk_term("jump", al_list(tgt), nullptr, xa_air_term_attrs(tm));
        const auto nb1 = xa_air_mk_blk(
          xa_air_blk_id(b),
          xa_air_blk_name(b),
          xa_air_blk_params(b),
          xa_air_blk_insts(b),
          ntm,
          xa_air_blk_attrs(b)
        );
        return xa_be_wasm_prune_fold_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          cm,
          al_cons(nb1, acc),
          true
        );
      } else {
        return xa_be_wasm_prune_fold_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          cm,
          al_cons(b, acc),
          folded
        );
      }
    } else {
      return xa_be_wasm_prune_fold_blks(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        cm,
        al_cons(b, acc),
        folded
      );
    }
  }
}

/// Index block list by block name.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_blk_map(auto blks, auto m) {
  if (al_is_null(blks)) {
    return m;
  } else {
    return xa_be_wasm_prune_blk_map(
      al_tail(blks),
      al_put(m, xa_air_blk_name(al_head(blks)), al_head(blks))
    );
  }
}

/// BFS marking every block name reachable from `wl`.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_reach(auto wl, auto seen, auto bmap) {
  if (al_is_null(wl)) {
    return seen;
  } else if (!(al_is_null(al_get(seen, al_head(wl))))) {
    return xa_be_wasm_prune_reach(al_tail(wl), seen, bmap);
  } else {
    const auto b = al_get(bmap, al_head(wl));
    const auto succs = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return xa_be_wasm_term_succs(xa_air_blk_term(b)); });
    return xa_be_wasm_prune_reach(
      xa_rev_prepend(succs, al_tail(wl)),
      al_put(seen, al_head(wl), true),
      bmap
    );
  }
}

/// Filter block list to those present in `seen`, preserving original order.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_keep_blks(auto blks, auto seen, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    return xa_be_wasm_prune_keep_blks(
      al_tail(blks),
      seen,
      al_if(al_is_null(al_get(seen, xa_air_blk_name(b))), [&]() { return acc; }, [&]() { return al_cons(b, acc); })
    );
  }
}

/// True when an instruction is pure and safe to delete if its single result has zero uses.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_dce_op_p(auto ins, auto cm, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  if (al_equal(op, "l.tc.load") ||
    al_equal(op, "l.cpu.has") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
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
    al_equal(op, "l.not") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.i64.to.ptr") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.val.from.i64") ||
    al_equal(op, "h.refine") ||
    al_equal(op, "h.const")) {
    return true;
  } else if (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc")) {
    return (!(al_is_null(xa_be_wasm_pconst_inst(ins, cm, valtbl))));
  } else {
    return nullptr;
  }
}

/// Drop dead pure instructions in one block whose single destination has zero uses in `uses`.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_dce_insts(auto insts, auto i, auto n, auto uses, auto cm, auto valtbl, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto drop_p = al_and(
      al_is_pair(ds),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(ds)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_get(uses, xa_air_v_dst_name(al_head(ds)))),
              [&]() -> AlVal {
                return xa_be_wasm_prune_dce_op_p(ins, cm, valtbl);
              }
            );
          }
        );
      }
    );
    return xa_be_wasm_prune_dce_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      cm,
      valtbl,
      al_if(al_truthy(drop_p), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Run one DCE sweep across block list `blks`.
// local
[[nodiscard]] AlVal xa_be_wasm_prune_dce_pass(auto blks, auto uses, auto cm, auto valtbl, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_be_wasm_prune_dce_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      uses,
      cm,
      valtbl,
      nullptr
    );
    const auto nb1 = xa_air_mk_blk(
      xa_air_blk_id(b),
      xa_air_blk_name(b),
      xa_air_blk_params(b),
      xa_air_list_to_vec(ni),
      xa_air_blk_term(b),
      xa_air_blk_attrs(b)
    );
    return xa_be_wasm_prune_dce_pass(al_tail(blks), uses, cm, valtbl, al_cons(nb1, acc));
  }
}

/// Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks.
[[nodiscard]] AlVal xa_be_wasm_prune_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  if (nb <= int64_t{0}) {
    return fn;
  } else {
    const auto cm = xa_be_wasm_pconst_blks(blks, int64_t{0}, nb, AlMap{}, valtbl);
    const auto fr = al_if((al_len(cm) == int64_t{0}), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_wasm_prune_fold_blks(blks, int64_t{0}, nb, cm, nullptr, nullptr); });
    if (!al_truthy(al_tail(fr))) {
      return fn;
    } else {
      const auto blks1 = al_reverse(al_head(fr));
      const auto bmap = xa_be_wasm_prune_blk_map(blks1, AlMap{});
      const auto seen = xa_be_wasm_prune_reach(al_list(xa_air_blk_name(al_head(blks1))), AlMap{}, bmap);
      const auto kept = xa_be_wasm_prune_keep_blks(blks1, seen, nullptr);
      const auto v1 = xa_air_list_to_vec(kept);
      const auto u1 = xa_be_wasm_kconst_uses(v1, int64_t{0}, xa_air_v_nblks(v1), AlMap{});
      const auto k2 = xa_be_wasm_prune_dce_pass(kept, u1, cm, valtbl, nullptr);
      const auto v2 = xa_air_list_to_vec(k2);
      const auto u2 = xa_be_wasm_kconst_uses(v2, int64_t{0}, xa_air_v_nblks(v2), AlMap{});
      const auto k3 = xa_be_wasm_prune_dce_pass(k2, u2, cm, valtbl, nullptr);
      return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_list_to_vec(k3),
        valtbl,
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
      );
    }
  }
}

/// True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use.
// local
[[nodiscard]] AlVal xa_be_wasm_treeable_op_p(auto op) {
  return xa_be_wasm_str_case(
    op,
    ("l.add"("l.sub", "l.mul", "l.and", "l.or", "l.xor", "l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge", "l.shl", "l.shr", "l.sar", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.zext", "l.sext", "l.trunc", "l.bitcast", "l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32", "l.tag", "l.addr", "l.fix.word", "l.val.bits", "l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine", "l.select", "l.rotr32", "l.alloca", "l.sym.addr", "v.add", "v.sub", "v.mul", "v.div", "v.sqrt", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(true),
    else_(nullptr)
  );
}

/// Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing.
// local
[[nodiscard]] AlVal xa_be_wasm_treeable_inst_p(auto op, auto dty) {
  return al_and(
    xa_be_wasm_treeable_op_p(op),
    [&]() -> AlVal {
      return ((!(al_equal(op, "v.mul") &&
          al_is_pair(dty) &&
          al_equal(al_str(al_nth(int64_t{1}, dty)), "i8"))) &&
        (!((al_equal(op, "v.min") || al_equal(op, "v.max")) &&
          al_is_pair(dty) &&
          al_equal(al_str(al_nth(int64_t{1}, dty)), "i64"))));
    }
  );
}

/// True when an instruction is a safepoint barrier for expression treeing.
// local
[[nodiscard]] AlVal xa_be_wasm_tree_barrier_p(auto op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "call.ext.raw") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "h.arena.enter") ||
    al_equal(op, "h.arena.exit"));
}

/// True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses).
// local
[[nodiscard]] AlVal xa_be_wasm_tree_pre_barrier_p(auto op) {
  return (al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "h.arena.exit"));
}

/// Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`.
// local
[[nodiscard]] AlVal xa_be_wasm_tree_rec_uses(auto vs, auto bi, auto ep, auto st) {
  if (al_is_null(vs)) {
    return st;
  } else {
    const auto v = al_head(vs);
    const auto uc = al_nth(int64_t{0}, st);
    const auto c = al_get(uc, v);
    return xa_be_wasm_tree_rec_uses(
      al_tail(vs),
      bi,
      ep,
      al_list(
        al_put(uc, v, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
        al_put(al_nth(int64_t{1}, st), v, bi),
        al_put(al_nth(int64_t{2}, st), v, ep)
      )
    );
  }
}

/// True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing).
// local
[[nodiscard]] AlVal xa_be_wasm_tree_multieval_p(auto op) {
  return (al_equal(op, "v.fma") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow") ||
    al_equal(op, "v.sdot") ||
    al_equal(op, "v.reduce") ||
    al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax"));
}

/// Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses.
// local
[[nodiscard]] AlVal xa_be_wasm_tree_scan_insts(auto insts, auto i, auto n, auto bi, auto ep, auto ust, auto dst) {
  if (i >= n) {
    return al_list(ep, ust, dst);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ep0 = al_if(al_truthy(xa_be_wasm_tree_pre_barrier_p(op)), [&]() { return al_fx_add(ep, int64_t{1}); }, [&]() { return ep; });
    const auto avs = xa_be_wasm_ops_vars(xa_air_inst_args(ins), nullptr);
    const auto ust0 = xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust);
    const auto ust1 = al_if(al_truthy(xa_be_wasm_tree_multieval_p(op)), [&]() { return xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust0); }, [&]() { return ust0; });
    const auto ep1 = al_if(al_truthy(xa_be_wasm_tree_barrier_p(op)), [&]() { return al_fx_add(ep0, int64_t{1}); }, [&]() { return ep0; });
    const auto ds = xa_air_inst_dsts(ins);
    const auto dst1 = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_truthy(xa_be_wasm_treeable_inst_p(op, xa_air_v_dst_type(al_head(ds)))) &&
        (!(al_equal(op, "l.fix.word") &&
          (!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0")))) &&
          (!(al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))))))) {
        const auto nm = xa_air_v_dst_name(al_head(ds));
        return al_list(
          al_put(al_nth(int64_t{0}, dst), nm, bi),
          al_put(al_nth(int64_t{1}, dst), nm, ep1),
          al_put(al_nth(int64_t{2}, dst), nm, ins)
        );
      } else {
        return dst;
      }
    }();
    return xa_be_wasm_tree_scan_insts(insts, al_fx_add(i, int64_t{1}), n, bi, ep1, ust1, dst1);
  }
}

/// Scan all blocks for single-use same-block same-epoch treeable expressions.
// local
[[nodiscard]] AlVal xa_be_wasm_tree_scan_blks(auto blks, auto bi, auto nb, auto ust, auto dst) {
  if (bi >= nb) {
    return al_cons(ust, dst);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto r = xa_be_wasm_tree_scan_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bi,
      int64_t{0},
      ust,
      dst
    );
    const auto tm = xa_air_blk_term(b);
    const auto ep = al_nth(int64_t{0}, r);
    const auto ust1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return al_nth(int64_t{1}, r);
      } else {
        const auto op = al_str(xa_air_term_op(tm));
        const auto args = xa_air_term_args(tm);
        const auto u0 = xa_be_wasm_tree_rec_uses(
          xa_be_wasm_ops_vars(args, nullptr),
          bi,
          ep,
          al_nth(int64_t{1}, r)
        );
        if (al_equal(op, "switch") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
          return xa_be_wasm_tree_rec_uses(al_list(xa_air_v_op_arg1(al_head(args))), bi, ep, u0);
        } else {
          return u0;
        }
      }
    }();
    return xa_be_wasm_tree_scan_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      ust1,
      al_nth(int64_t{2}, r)
    );
  }
}

/// Filter candidate defs `ks` to valid treed instructions `(name -> ins)`.
// local
[[nodiscard]] AlVal xa_be_wasm_tree_select(auto ks, auto ucnt, auto ublk, auto uep, auto dblk, auto dep, auto dins, auto kc, auto srm, auto slots, auto out) {
  if (al_is_null(ks)) {
    return out;
  } else {
    const auto k = al_head(ks);
    const auto ok = (al_equal(al_get(ucnt, k), int64_t{1}) &&
      al_equal(al_get(dblk, k), al_get(ublk, k)) &&
      al_equal(al_get(dep, k), al_get(uep, k)) &&
      al_is_null(al_get(kc, k)) &&
      al_is_null(al_get(srm, k)) &&
      al_is_null(al_get(slots, k)));
    return xa_be_wasm_tree_select(
      al_tail(ks),
      ucnt,
      ublk,
      uep,
      dblk,
      dep,
      dins,
      kc,
      srm,
      slots,
      al_if(al_truthy(ok), [&]() { return al_put(out, k, al_get(dins, k)); }, [&]() { return out; })
    );
  }
}

/// Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`.
[[nodiscard]] AlVal xa_be_wasm_build_trees(auto blks, auto nb, auto kc, auto srm, auto slots) {
  const auto sc = xa_be_wasm_tree_scan_blks(
    blks,
    int64_t{0},
    nb,
    al_list(AlMap{}, AlMap{}, AlMap{}),
    al_list(AlMap{}, AlMap{}, AlMap{})
  );
  const auto ust = al_head(sc);
  const auto dst = al_tail(sc);
  return xa_be_wasm_tree_select(
    al_map_keys(al_nth(int64_t{2}, dst)),
    al_nth(int64_t{0}, ust),
    al_nth(int64_t{1}, ust),
    al_nth(int64_t{2}, ust),
    al_nth(int64_t{0}, dst),
    al_nth(int64_t{1}, dst),
    al_nth(int64_t{2}, dst),
    kc,
    srm,
    slots,
    AlMap{}
  );
}

/// Return the treed defining instruction of SSA name `nm`, or nil.
[[nodiscard]] AlVal xa_be_wasm_tree_of(auto nm, auto fx) {
  const auto tm = al_get(fx, "tree");
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    return al_get(tm, nm);
  }
}

/// Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_rot_half(auto opnd, auto fx) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
    if (al_is_null(tr)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(tr));
      const auto args = xa_air_inst_args(tr);
      const auto ds = xa_air_inst_dsts(tr);
      if ((al_equal(op, "l.shl") || al_equal(op, "l.shr")) &&
        al_is_pair(ds) &&
        al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(al_head(ds))), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) >= int64_t{1}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) <= int64_t{63})) {
        return al_list(
          (al_equal(op, "l.shl") ? al_sym("shl") : al_sym("shr")),
          al_head(args),
          xa_air_v_op_arg1(al_nth(int64_t{1}, args))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_rotl_pair(auto op64, auto a0, auto a1, auto fx) {
  if (!((op64 == int64_t{132}) || (op64 == int64_t{133}) || (op64 == int64_t{124}))) {
    return nullptr;
  } else {
    const auto h0 = xa_be_wasm_rot_half(a0, fx);
    const auto h1 = al_if(al_is_null(h0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_rot_half(a1, fx); });
    if ((!al_is_null(h1)) &&
      (!(al_eq(al_head(h0), al_head(h1)))) &&
      al_equal(al_nth(int64_t{1}, h0), al_nth(int64_t{1}, h1)) &&
      (al_fx_add(al_nth(int64_t{2}, h0), al_nth(int64_t{2}, h1)) == int64_t{64})) {
      return al_cons(al_nth(int64_t{1}, h0), al_nth(int64_t{2}, al_if(al_eq(al_head(h0), al_sym("shl")), [&]() { return h0; }, [&]() { return h1; })));
    } else {
      return nullptr;
    }
  }
}

/// Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`.
// local
[[nodiscard]] AlVal xa_be_wasm_zext_b1_wl_p(auto wl, auto fx, auto rem) {
  if (al_is_null(wl)) {
    return true;
  } else if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto opnd = al_head(wl);
    const auto rest = al_tail(wl);
    if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
      return nullptr;
    } else {
      const auto tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
      if (al_is_null(tr)) {
        return nullptr;
      } else {
        const auto op = al_str(xa_air_inst_op(tr));
        const auto as = xa_air_inst_args(tr);
        if (al_equal(op, "l.zext") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_equal(xa_be_wasm_opty(al_nth(int64_t{1}, as), fx), "b1")) {
          return xa_be_wasm_zext_b1_wl_p(rest, fx, al_fx_sub(rem, int64_t{1}));
        } else if (al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
          return xa_be_wasm_zext_b1_wl_p(
            al_cons(al_nth(int64_t{0}, as), al_cons(al_nth(int64_t{1}, as), rest)),
            fx,
            al_fx_sub(rem, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right).
// local
[[nodiscard]] AlVal xa_be_wasm_zext_b1_leaves(auto wl, auto fx, auto acc) {
  if (al_is_null(wl)) {
    return al_reverse(acc);
  } else {
    const auto opnd = al_head(wl);
    const auto rest = al_tail(wl);
    const auto tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
    const auto op = al_str(xa_air_inst_op(tr));
    const auto as = xa_air_inst_args(tr);
    if (al_equal(op, "l.zext")) {
      return xa_be_wasm_zext_b1_leaves(rest, fx, al_cons(al_nth(int64_t{1}, as), acc));
    } else {
      return xa_be_wasm_zext_b1_leaves(
        al_cons(al_nth(int64_t{0}, as), al_cons(al_nth(int64_t{1}, as), rest)),
        fx,
        acc
      );
    }
  }
}

/// Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack.
// local
[[nodiscard]] AlVal xa_be_wasm_emit_b1_and_i32(auto bs, auto first_p, auto fx, auto mc, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_op(al_head(bs), int64_t{127}, nullptr, fx, mc, acc);
    const auto a1 = al_if(al_truthy(first_p), [&]() { return al_head(r); }, [&]() { return al_cons(int64_t{113}, al_head(r)); });
    return xa_be_wasm_emit_b1_and_i32(al_tail(bs), nullptr, fx, al_tail(r), a1);
  }
}

/// Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`).
[[nodiscard]] AlVal xa_be_wasm_push_alu(auto ins, auto op64, auto op32, auto fx, auto mc, auto acc) {
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto b1p = al_equal(dt, "b1");
  const auto args = xa_air_inst_args(ins);
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto rot = al_if(al_equal(dt, "i64"), [&]() { return xa_be_wasm_rotl_pair(op64, a0, a1, fx); }, [&]() { return nullptr; });
  if (al_truthy(b1p)) {
    const auto r = xa_be_wasm_op2(args, int64_t{127}, fx, mc, acc);
    return al_list(al_cons(op32, al_head(r)), al_tail(r), int64_t{127});
  } else if (!al_is_null(rot)) {
    const auto r = xa_be_wasm_op(al_head(rot), int64_t{126}, nullptr, fx, mc, acc);
    return al_list(
      al_cons(int64_t{137}, xa_obj_wasm_i64_const(al_tail(rot), al_head(r))),
      al_tail(r),
      int64_t{126}
    );
  } else if (al_equal(dt, "i64") &&
    (op64 == int64_t{131}) &&
    al_truthy(xa_be_wasm_zext_b1_wl_p(al_list(a0, a1), fx, int64_t{16}))) {
    const auto bs = xa_be_wasm_zext_b1_leaves(al_list(a0, a1), fx, nullptr);
    const auto r = xa_be_wasm_emit_b1_and_i32(bs, true, fx, mc, acc);
    return al_list(al_cons(int64_t{173}, al_head(r)), al_tail(r), int64_t{126});
  } else if ((op64 == int64_t{131}) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a1) == int64_t{4294967295LL})) {
    const auto r = xa_be_wasm_op(a0, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(
      xa_be_wasm_wrap(dt, al_cons(int64_t{173}, al_cons(int64_t{167}, al_head(r)))),
      al_tail(r),
      int64_t{126}
    );
  } else if ((op64 == int64_t{131}) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a0) == int64_t{4294967295LL})) {
    const auto r = xa_be_wasm_op(a1, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(
      xa_be_wasm_wrap(dt, al_cons(int64_t{173}, al_cons(int64_t{167}, al_head(r)))),
      al_tail(r),
      int64_t{126}
    );
  } else if (al_equal(dt, "i64") &&
    ((op64 == int64_t{124}) || (op64 == int64_t{125})) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a1) == int64_t{0})) {
    const auto r = xa_be_wasm_op(a0, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(al_head(r), al_tail(r), int64_t{126});
  } else if (al_equal(dt, "i64") &&
    (op64 == int64_t{124}) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a0) == int64_t{0})) {
    const auto r = xa_be_wasm_op(a1, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(al_head(r), al_tail(r), int64_t{126});
  } else {
    const auto r = xa_be_wasm_op2(args, int64_t{126}, fx, mc, acc);
    return al_list(xa_be_wasm_wrap(dt, al_cons(op64, al_head(r))), al_tail(r), int64_t{126});
  }
}

/// Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
/// instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
[[nodiscard]] AlVal xa_be_wasm_lh_match_v128(auto ins, auto ii, auto bi, auto is_body, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto cands) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto v128_ok = [&]() -> AlVal {
    if (al_equal(op, "v.load")) {
      return al_and(
        al_is_pair(xa_air_inst_dsts(ins)),
        [&]() -> AlVal {
          return xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins))));
        }
      );
    } else {
      return al_and(
        (xa_list_len(args) >= int64_t{4}),
        [&]() -> AlVal {
          return xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl));
        }
      );
    }
  }();
  if ((!al_truthy(v128_ok)) || (xa_list_len(args) < int64_t{3})) {
    return nullptr;
  } else {
    const auto bop = al_nth(int64_t{1}, args);
    const auto oop = al_nth(int64_t{2}, args);
    if (!(al_eq(xa_air_v_op_tag(bop), al_sym("var")) && al_eq(xa_air_v_op_tag(oop), al_sym("var")))) {
      return nullptr;
    } else {
      const auto bsym = xa_air_v_op_arg1(bop);
      const auto bnm = al_str(bsym);
      const auto onm = al_str(xa_air_v_op_arg1(oop));
      const auto m0 = xa_be_wasm_lh_match_idx(onm, int64_t{1}, int64_t{0}, iv_nm, aff, sar3);
      if ((!al_is_null(m0)) && al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))) {
        const auto sh = al_head(m0);
        const auto k = al_tail(m0);
        const auto e = (k + int64_t{16});
        const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
        const auto ck = al_cat(bnm, al_cat(al_bytes_byte(int64_t{0}), al_cat("1:", al_str(sh))));
        const auto prev = al_get(cands, ck);
        const auto ent = [&]() -> AlVal {
          if (al_is_null(prev)) {
            return al_list(bsym, int64_t{1}, sh, k, e, al_list(key), is_body, nullptr);
          } else {
            return al_list(
              bsym,
              int64_t{1},
              sh,
              al_if((k < al_nth(int64_t{3}, prev)), [&]() { return k; }, [&]() { return al_nth(int64_t{3}, prev); }),
              al_if((e > al_nth(int64_t{4}, prev)), [&]() { return e; }, [&]() { return al_nth(int64_t{4}, prev); }),
              al_cons(key, al_nth(int64_t{5}, prev)),
              al_or(al_nth(int64_t{6}, prev), [&]() -> AlVal { return is_body; }),
              al_nth(int64_t{7}, prev)
            );
          }
        }();
        return al_put(cands, ck, ent);
      } else {
        return nullptr;
      }
    }
  }
}

/// True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator).
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_int_ty_p(auto ty) {
  const auto s = al_str(ty);
  return (al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "u64") ||
    al_equal(s, "i32") ||
    al_equal(s, "u32") ||
    al_equal(s, "bool"));
}

/// True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation).
[[nodiscard]] AlVal xa_be_wasm_mcu_marshals_nogc_p(auto nogc, auto mc) {
  return ((al_is_null(xa_be_wasm_fn_info("rt_ffi_i64_to_val", mc)) ||
      (!(al_is_null(al_get(nogc, "rt_ffi_i64_to_val"))))) &&
    (al_is_null(xa_be_wasm_fn_info("rt_ffi_u64_to_val", mc)) ||
      (!(al_is_null(al_get(nogc, "rt_ffi_u64_to_val"))))) &&
    (al_is_null(xa_be_wasm_fn_info("rt_ffi_bool_to_val", mc)) ||
      (!(al_is_null(al_get(nogc, "rt_ffi_bool_to_val"))))) &&
    (al_is_null(xa_be_wasm_fn_info("rt_ffi_val_to_i64", mc)) ||
      (!(al_is_null(al_get(nogc, "rt_ffi_val_to_i64"))))));
}

/// True when export `d` has only non-allocating integer/bool params and scalar/void return.
[[nodiscard]] AlVal xa_be_wasm_exp_nogc_int_p(auto d) {
  const auto rt = al_str(xa_ffi_exp_ret(d));
  return al_and(
    xa_be_wasm_mcu_int_params_ok_p(xa_ffi_exp_params(d)),
    [&]() -> AlVal {
      return al_or(al_equal(rt, "void"), [&]() -> AlVal { return xa_be_wasm_mcu_scalar_ty_p(rt); });
    }
  );
}

// local
[[nodiscard]] AlVal xa_be_wasm_mcu_int_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_wasm_mcu_int_ty_p(al_tail(al_head(ps))))) {
    return xa_be_wasm_mcu_int_params_ok_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`).
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_scalar_ty_p(auto ty) {
  const auto s = al_str(ty);
  return al_or(
    xa_be_wasm_mcu_int_ty_p(s),
    [&]() -> AlVal {
      return (al_equal(s, "f64") || al_equal(s, "f32"));
    }
  );
}

/// True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`).
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_wasm_mcu_scalar_ty_p(al_tail(al_head(ps))))) {
    return xa_be_wasm_mcu_params_ok_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when every export in `exps` uses only scalar params and scalar/void return.
[[nodiscard]] AlVal xa_be_wasm_exps_scalar_only_p(auto exps) {
  if (al_is_null(exps)) {
    return true;
  } else {
    const auto d = al_head(exps);
    const auto rt = al_str(xa_ffi_exp_ret(d));
    if (al_truthy(xa_be_wasm_mcu_params_ok_p(xa_ffi_exp_params(d))) &&
      (al_equal(rt, "void") || al_truthy(xa_be_wasm_mcu_scalar_ty_p(rt)))) {
      return xa_be_wasm_exps_scalar_only_p(al_tail(exps));
    } else {
      return nullptr;
    }
  }
}

/// Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`.
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_insts_ok_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "l.tc.addr")) {
      return nullptr;
    } else if (al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store")) {
      const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto sinfo = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))), [&]() { return xa_air_tc_slot_info(al_str(xa_air_v_op_arg1(a0))); }, [&]() { return nullptr; });
      if (al_is_pair(sinfo) &&
        al_is_int(al_nth(int64_t{0}, sinfo)) &&
        (al_nth(int64_t{0}, sinfo) >= int64_t{0}) &&
        (al_fx_add(al_nth(int64_t{0}, sinfo), int64_t{8}) <= int64_t{4096})) {
        return xa_be_wasm_mcu_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
      } else {
        return nullptr;
      }
    } else if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
      al_truthy([&]() -> AlVal {
        const auto cn = xa_air_v_callee_name(args);
        return (al_is_str(cn) &&
          (al_equal(cn, "rt_wasm_ffi_alloc") ||
            al_equal(cn, "rt_wasm_ffi_free") ||
            al_equal(cn, "rt_wasm_ffi_grow") ||
            al_equal(cn, "rt_wasm_ffi_take")));
      }())) {
      return nullptr;
    } else {
      return xa_be_wasm_mcu_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant.
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_blks_ok_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    if (al_truthy(xa_be_wasm_mcu_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return xa_be_wasm_mcu_blks_ok_p(blks, al_fx_add(bi, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

/// Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`.
[[nodiscard]] AlVal xa_be_wasm_fns_no_high_tc_p(auto fns) {
  if (al_is_null(fns)) {
    return true;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    if (al_truthy(xa_be_wasm_mcu_blks_ok_p(blks, int64_t{0}, xa_air_v_nblks(blks)))) {
      return xa_be_wasm_fns_no_high_tc_p(al_tail(fns));
    } else {
      return nullptr;
    }
  }
}

/// Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
/// with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
[[nodiscard]] AlVal xa_be_wasm_mcu_cand_p(auto td, auto lib_p, auto caps, auto exps, auto exts, auto bclo_flbls, auto ufns) {
  const auto wo = al_nth(int64_t{8}, td);
  return al_and(
    lib_p,
    [&]() -> AlVal {
      return al_and(
        al_is_pair(exps),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(wo)),
            [&]() -> AlVal {
              return al_and(
                (!(al_is_null(al_get(wo, "compact")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_is_null(al_get(wo, "no-eh")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_is_null(al_get(wo, "no-simd")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_is_null(al_get(wo, "no-tail-call")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_is_null(al_get(wo, "strip")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_get(wo, "min-pages"), int64_t{1}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(al_get(wo, "stack-kib")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_null(al_get(caps, "uses-heap")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_null(al_get(caps, "uses-syms")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_is_null(al_get(caps, "uses-arena")),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_is_null(al_get(caps, "uses-ffi-cleanup")),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(exts),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_is_null(bclo_flbls),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_wasm_exps_scalar_only_p(exps),
                                                                    [&]() -> AlVal {
                                                                      return xa_be_wasm_fns_no_high_tc_p(ufns);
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
}

/// Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise).
[[nodiscard]] AlVal xa_be_wasm_shadow_lo_mc(auto mc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return int64_t{8192};
  } else {
    return xa_be_wasm_shadow_lo();
  }
}

/// Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise).
[[nodiscard]] AlVal xa_be_wasm_shadow_soft_mc(auto mc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return int64_t{12288};
  } else {
    return xa_be_wasm_shadow_soft();
  }
}

/// Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow).
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_ffi_in_fast(auto i, auto ty, auto mc, auto acc) {
  const auto s = al_str(ty);
  if (al_equal(s, "i64") || al_equal(s, "int")) {
    return xa_be_wasm_asm(
      acc,
      lget(i),
      i64(int64_t{1152921504606846976LL}),
      op(int64_t{124}),
      i64(int64_t{61}),
      op(int64_t{136}),
      op(int64_t{80}),
      if_(int64_t{126}),
      lget(i),
      i64(int64_t{3}),
      op(int64_t{134}),
      else_(),
      lget(i),
      call_fn("rt_ffi_i64_to_val", mc),
      end()
    );
  } else if (al_equal(s, "u64")) {
    return xa_be_wasm_asm(
      acc,
      lget(i),
      i64(int64_t{60}),
      op(int64_t{136}),
      op(int64_t{80}),
      if_(int64_t{126}),
      lget(i),
      i64(int64_t{3}),
      op(int64_t{134}),
      else_(),
      lget(i),
      call_fn("rt_ffi_u64_to_val", mc),
      end()
    );
  } else if (al_equal(s, "i32")) {
    return xa_be_wasm_asm(acc, lget(i), op(int64_t{172}), i64(int64_t{3}), op(int64_t{134}));
  } else if (al_equal(s, "u32")) {
    return xa_be_wasm_asm(acc, lget(i), op(int64_t{173}), i64(int64_t{3}), op(int64_t{134}));
  } else {
    return xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(i, acc));
  }
}

/// Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports).
[[nodiscard]] AlVal xa_be_wasm_mcu_exp_params(auto ps, auto i, auto mc, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_be_wasm_mcu_exp_params(
      al_tail(ps),
      al_fx_add(i, int64_t{1}),
      mc,
      xa_be_wasm_mcu_ffi_in_fast(i, al_tail(al_head(ps)), mc, acc)
    );
  }
}

/// Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`).
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_ffi_out_fast(auto ret, auto rloc, auto mc, auto acc) {
  const auto s = al_str(ret);
  if (al_equal(s, "i64") || al_equal(s, "int")) {
    return xa_be_wasm_asm(
      acc,
      ltee(rloc),
      i64(int64_t{7}),
      op(int64_t{131}),
      op(int64_t{80}),
      if_(int64_t{126}),
      lget(rloc),
      i64(int64_t{3}),
      op(int64_t{135}),
      else_(),
      lget(rloc),
      call_fn("rt_ffi_val_to_i64", mc),
      end()
    );
  } else {
    return xa_be_wasm_ffi_out(ret, mc, acc);
  }
}

/// Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`.
[[nodiscard]] AlVal xa_be_wasm_init_sync_memlim(auto mc, auto acc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return xa_be_wasm_asm(acc, call_fn("rt_wasm_sync_memlim", mc));
  } else {
    return acc;
  }
}

/// Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
/// Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
[[nodiscard]] AlVal xa_be_wasm_gen_export_mcu(auto csym, auto pvts, auto rvt, auto ps, auto info, auto ret, auto mc) {
  const auto wlm = al_get(mc, "wleaf-map");
  const auto wle = al_if(((!al_is_null(wlm)) && al_is_null(al_get(al_get(mc, "caps"), "has-big"))), [&]() { return al_get(wlm, csym); }, [&]() { return nullptr; });
  if (!al_is_null(wle)) {
    return xa_be_wasm_gen_export_leaf(csym, pvts, rvt, ps, wle, ret, mc);
  } else {
    const auto rloc = xa_list_len(pvts);
    const auto need_rloc = [&]() -> AlVal {
      const auto s = al_str(ret);
      return (al_equal(s, "i64") || al_equal(s, "int"));
    }();
    const auto call0 = xa_obj_wasm_call(
      al_nth(int64_t{0}, info),
      xa_be_wasm_mcu_exp_params(ps, int64_t{0}, mc, nullptr)
    );
    const auto call = [&]() -> AlVal {
      if (al_is_null(xa_be_wasm_info_rvt(info))) {
        return xa_obj_wasm_i64_const(int64_t{7}, call0);
      } else {
        return xa_be_wasm_conv(
          xa_be_wasm_info_rvt(info),
          int64_t{126},
          xa_be_wasm_call_legacy(info, call0)
        );
      }
    }();
    const auto wo = al_get(mc, "wo");
    const auto fixed1_p = ((!al_is_null(wo)) && al_equal(al_get(wo, "max-pages"), int64_t{1}));
    const auto le = xa_be_wasm_lasterr(mc);
    const auto scr24 = (xa_be_wasm_scratch(mc) + int64_t{24});
    const auto a0 = xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_inited()),
      i32(int64_t{2}),
      op(int64_t{115}),
      gget(xa_be_wasm_g_act()),
      op(int64_t{114}),
      gget(xa_be_wasm_g_leaf_err()),
      i64(int64_t{0}),
      op(int64_t{82}),
      op(int64_t{114}),
      i32(le),
      mem(int64_t{45}, int64_t{0}, int64_t{0}),
      op(int64_t{114}),
      i32(scr24),
      mem(int64_t{40}, int64_t{2}, int64_t{0}),
      op(int64_t{114}),
      if_(int64_t{64}),
      gget(xa_be_wasm_g_act()),
      if_(int64_t{64}),
      call_fn("rt_wasm_reset_state", mc),
      end(),
      i32(int64_t{1}),
      gset(xa_be_wasm_g_act()),
      gget(xa_be_wasm_g_inited()),
      i32(int64_t{2}),
      op(int64_t{72}),
      if_(int64_t{64}),
      call_fn("__wasm_rt_init", mc),
      end(),
      i32(le),
      i32(int64_t{0}),
      mem(int64_t{58}, int64_t{0}, int64_t{0}),
      i32(scr24),
      i32(int64_t{0}),
      mem(int64_t{54}, int64_t{2}, int64_t{0}),
      i32(int64_t{2}),
      gset(xa_be_wasm_g_inited()),
      i64(int64_t{0}),
      gset(xa_be_wasm_g_leaf_err()),
      end(),
      i32(int64_t{1}),
      gset(xa_be_wasm_g_act())
    );
    const auto a1 = al_if(al_truthy(fixed1_p), [&]() { return a0; }, [&]() { return xa_be_wasm_asm(a0, call_fn("rt_wasm_sync_memlim", mc)); });
    const auto a2 = xa_be_wasm_asm(
      a1,
      xa_be_wasm_acc_append(call),
      xa_be_wasm_mcu_ffi_out_fast(ret, rloc, mc),
      xa_be_wasm_leave()
    );
    return al_list(
      csym,
      pvts,
      al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); }),
      al_if(al_truthy(need_rloc), [&]() { return al_list(int64_t{126}); }, [&]() { return nullptr; }),
      a2
    );
  }
}

/// Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
/// Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_dt_match_blk(auto blk, [[maybe_unused]] auto b, auto scrut, auto fdef, auto valtbl, auto single_p) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
    al_truthy((al_truthy(single_p) ? (ni == int64_t{1}) : (ni >= int64_t{1}))))) {
    return nullptr;
  } else {
    const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto ci = al_if(al_truthy(single_p), [&]() { return al_at_c<0>(insts); }, [&]() { return al_get(fdef, cn); });
    const auto ds = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ci); });
    const auto dst_ok = ((!al_truthy(single_p)) ||
      (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), cn)));
    const auto cop = al_if((al_is_null(ci) || (!al_truthy(dst_ok))), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
    const auto as = al_if((al_is_null(ci) || (!al_truthy(dst_ok))), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
    if (al_equal(cop, "l.lt") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      (al_is_null(scrut) || al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), scrut)) &&
      al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), valtbl)), "i64") &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
      return al_list(
        al_sym("lt"),
        xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
        xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
        al_nth(int64_t{1}, ta),
        al_nth(int64_t{2}, ta)
      );
    } else if ((al_equal(cop, "l.eq") || al_equal(cop, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
      const auto vi = xa_air_opt_l_af_var_imm(as);
      if ((!al_is_null(vi)) &&
        (al_is_null(scrut) || al_equal(al_head(vi), scrut)) &&
        al_truthy(xa_air_opt_l_af_s60_p(al_tail(vi))) &&
        al_equal(al_str(xa_air_v_op_type(al_list(al_sym("var"), al_head(vi)), valtbl)), "i64")) {
        if (al_equal(cop, "l.eq")) {
          return al_list(
            al_sym("eq"),
            al_head(vi),
            al_tail(vi),
            al_nth(int64_t{1}, ta),
            al_nth(int64_t{2}, ta)
          );
        } else {
          return al_list(
            al_sym("eq"),
            al_head(vi),
            al_tail(vi),
            al_nth(int64_t{2}, ta),
            al_nth(int64_t{1}, ta)
          );
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
/// enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
// local
[[nodiscard]] AlVal xa_be_wasm_dt_walk(auto wl, auto scrut, auto blks, auto blkidx, auto ic, auto fdef, auto vt, auto ublk, auto dref, auto arms, auto keys, auto seen) {
  if (al_is_null(wl)) {
    if (al_is_null(dref)) {
      return nullptr;
    } else {
      return al_list(arms, dref, seen);
    }
  } else {
    const auto it = al_head(wl);
    const auto rest = al_tail(wl);
    const auto nid = al_nth(int64_t{0}, it);
    const auto lo = al_nth(int64_t{1}, it);
    const auto hi = al_nth(int64_t{2}, it);
    if ((nid == int64_t{0}) ||
      al_has(seen, nid) ||
      (!(al_get(ic, nid) == int64_t{1})) ||
      ((!al_is_null(lo)) && (!al_is_null(hi)) && (lo > hi))) {
      return nullptr;
    } else {
      const auto blk = al_vec_ref(blks, nid);
      if (!al_is_null(xa_air_blk_params(blk))) {
        return nullptr;
      } else {
        const auto m = xa_be_wasm_dt_match_blk(blk, nid, scrut, fdef, vt, true);
        if (al_is_null(m)) {
          return nullptr;
        } else {
          const auto ds = xa_air_inst_dsts(al_at_c<0>(xa_air_blk_insts(blk)));
          const auto cn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
          const auto u = al_if(al_is_null(cn), [&]() { return int64_t{-1}; }, [&]() { return al_get(ublk, cn); });
          if (!(al_is_null(u) || (u == nid))) {
            return nullptr;
          } else {
            const auto seen1 = al_put(seen, nid, true);
            if (al_eq(al_nth(int64_t{0}, m), al_sym("lt"))) {
              const auto piv = al_nth(int64_t{2}, m);
              const auto lid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{3}, m)));
              const auto rid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{4}, m)));
              const auto l_hi = al_if((al_is_null(hi) || ((piv - int64_t{1}) < hi)), [&]() { return (piv - int64_t{1}); }, [&]() { return hi; });
              const auto r_lo = al_if((al_is_null(lo) || (piv > lo)), [&]() { return piv; }, [&]() { return lo; });
              if (al_is_null(lid) || al_is_null(rid)) {
                return nullptr;
              } else {
                return xa_be_wasm_dt_walk(
                  al_cons(al_list(lid, lo, l_hi), al_cons(al_list(rid, r_lo, hi), rest)),
                  scrut,
                  blks,
                  blkidx,
                  ic,
                  fdef,
                  vt,
                  ublk,
                  dref,
                  arms,
                  keys,
                  seen1
                );
              }
            } else {
              const auto kv = al_nth(int64_t{2}, m);
              const auto aref = al_nth(int64_t{3}, m);
              const auto eref = al_nth(int64_t{4}, m);
              if (al_has(keys, kv) || ((!al_is_null(lo)) && (kv < lo)) || ((!al_is_null(hi)) && (kv > hi))) {
                return nullptr;
              } else {
                const auto arms1 = al_cons(al_cons(kv, aref), arms);
                const auto keys1 = al_put(keys, kv, true);
                if (al_is_null(al_nth(int64_t{2}, eref)) &&
                  al_truthy([&]() -> AlVal {
                    const auto eid = al_get(blkidx, al_nth(int64_t{1}, eref));
                    return ((!al_is_null(eid)) &&
                      (al_get(ic, eid) == int64_t{1}) &&
                      (!(al_has(seen1, eid))) &&
                      (!(al_is_null(xa_be_wasm_dt_match_blk(al_vec_ref(blks, eid), eid, scrut, fdef, vt, true)))));
                  }())) {
                  return xa_be_wasm_dt_walk(
                    al_cons(al_list(al_get(blkidx, al_nth(int64_t{1}, eref)), lo, hi), rest),
                    scrut,
                    blks,
                    blkidx,
                    ic,
                    fdef,
                    vt,
                    ublk,
                    dref,
                    arms1,
                    keys1,
                    seen1
                  );
                } else if (al_is_null(dref) || al_equal(dref, eref)) {
                  return xa_be_wasm_dt_walk(
                    rest,
                    scrut,
                    blks,
                    blkidx,
                    ic,
                    fdef,
                    vt,
                    ublk,
                    eref,
                    arms1,
                    keys1,
                    seen1
                  );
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
}

/// Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds).
// local
[[nodiscard]] AlVal xa_be_wasm_dt_keys_info(auto arms, auto all8, auto lo, auto hi) {
  if (al_is_null(arms)) {
    return al_list(all8, lo, hi);
  } else {
    const auto k = al_head(al_head(arms));
    const auto d8 = al_and(all8, [&]() -> AlVal { return (al_mod(k, int64_t{8}) == int64_t{0}); });
    return xa_be_wasm_dt_keys_info(
      al_tail(arms),
      d8,
      al_if((al_is_null(lo) || (k < lo)), [&]() { return k; }, [&]() { return lo; }),
      al_if((al_is_null(hi) || (k > hi)), [&]() { return k; }, [&]() { return hi; })
    );
  }
}

/// Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch.
// local
[[nodiscard]] AlVal xa_be_wasm_dt_mk_arms(auto arms, auto div8, auto acc) {
  if (al_is_null(arms)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(arms);
    const auto k = al_if(al_truthy(div8), [&]() { return al_div(al_head(p), int64_t{8}); }, [&]() { return al_head(p); });
    return xa_be_wasm_dt_mk_arms(
      al_tail(arms),
      div8,
      al_cons(al_list(al_sym("sw-arm"), k, al_tail(p)), acc)
    );
  }
}

/// Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`).
// local
[[nodiscard]] AlVal xa_be_wasm_dt_scan(auto blks, auto b, auto nb, auto blkidx, auto ic, auto fdef, auto vt, auto ublk) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto m = xa_be_wasm_dt_match_blk(blk, b, nullptr, fdef, vt, nullptr);
    if (al_is_null(m)) {
      return xa_be_wasm_dt_scan(blks, al_fx_add(b, int64_t{1}), nb, blkidx, ic, fdef, vt, ublk);
    } else {
      const auto scrut = al_nth(int64_t{1}, m);
      const auto wk = [&]() -> AlVal {
        if (al_eq(al_nth(int64_t{0}, m), al_sym("lt"))) {
          const auto piv = al_nth(int64_t{2}, m);
          const auto lid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{3}, m)));
          const auto rid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{4}, m)));
          if (al_is_null(lid) || al_is_null(rid)) {
            return nullptr;
          } else {
            return xa_be_wasm_dt_walk(
              al_list(al_list(lid, nullptr, (piv - int64_t{1})), al_list(rid, piv, nullptr)),
              scrut,
              blks,
              blkidx,
              ic,
              fdef,
              vt,
              ublk,
              nullptr,
              nullptr,
              AlMap{},
              al_put(AlMap{}, b, true)
            );
          }
        } else {
          const auto eref = al_nth(int64_t{4}, m);
          if (!(al_is_null(al_nth(int64_t{2}, eref)))) {
            return nullptr;
          } else {
            const auto eid = al_get(blkidx, al_nth(int64_t{1}, eref));
            if (al_is_null(eid)) {
              return nullptr;
            } else {
              return xa_be_wasm_dt_walk(
                al_list(al_list(eid, nullptr, nullptr)),
                scrut,
                blks,
                blkidx,
                ic,
                fdef,
                vt,
                ublk,
                nullptr,
                al_list(al_cons(al_nth(int64_t{2}, m), al_nth(int64_t{3}, m))),
                al_put(AlMap{}, al_nth(int64_t{2}, m), true),
                al_put(AlMap{}, b, true)
              );
            }
          }
        }
      }();
      if (al_is_null(wk)) {
        return xa_be_wasm_dt_scan(blks, al_fx_add(b, int64_t{1}), nb, blkidx, ic, fdef, vt, ublk);
      } else {
        const auto arms = al_nth(int64_t{0}, wk);
        const auto dref = al_nth(int64_t{1}, wk);
        const auto seen = al_nth(int64_t{2}, wk);
        const auto narms = xa_list_len(arms);
        if ((narms < int64_t{4}) ||
          (!(al_truthy(xa_air_opt_l_af_targets_safe_p(arms, dref, seen, blkidx))))) {
          return xa_be_wasm_dt_scan(blks, al_fx_add(b, int64_t{1}), nb, blkidx, ic, fdef, vt, ublk);
        } else {
          const auto ki = xa_be_wasm_dt_keys_info(arms, true, nullptr, nullptr);
          const auto si = al_get(fdef, scrut);
          const auto v_scrut = [&]() -> AlVal {
            if (al_truthy(al_nth(int64_t{0}, ki)) &&
              (!al_is_null(si)) &&
              al_equal(al_str(xa_air_inst_op(si)), "l.val.bits") &&
              al_is_pair(xa_air_inst_args(si)) &&
              al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(si))), al_sym("var"))) {
              return al_head(xa_air_inst_args(si));
            } else {
              return nullptr;
            }
          }();
          const auto div8 = (!al_is_null(v_scrut));
          const auto lo = al_if(al_truthy(div8), [&]() { return al_div(al_nth(int64_t{1}, ki), int64_t{8}); }, [&]() { return al_nth(int64_t{1}, ki); });
          const auto hi = al_if(al_truthy(div8), [&]() { return al_div(al_nth(int64_t{2}, ki), int64_t{8}); }, [&]() { return al_nth(int64_t{2}, ki); });
          const auto span = (hi - lo);
          if ((span <= int64_t{255}) && (span <= al_fx_mul(int64_t{3}, narms))) {
            return al_list(
              b,
              al_if(al_truthy(div8), [&]() { return v_scrut; }, [&]() { return al_list(al_sym("var"), scrut); }),
              xa_be_wasm_dt_mk_arms(xa_air_opt_l_af_sort_arms(arms, nullptr), div8, nullptr),
              dref
            );
          } else {
            return xa_be_wasm_dt_scan(blks, al_fx_add(b, int64_t{1}), nb, blkidx, ic, fdef, vt, ublk);
          }
        }
      }
    }
  }
}

/// Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32.
[[nodiscard]] AlVal xa_be_wasm_dtree_to_switch_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((nb < int64_t{5}) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_l_ic_has_hcase_p(blks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto ic = xa_air_opt_l_ic_incnts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto fdef = xa_air_opt_l_af_fdef_blks(blks, int64_t{0}, nb, AlMap{});
    const auto ub = xa_air_opt_l_af_var_ublk(blks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_be_wasm_dt_scan(blks, int64_t{0}, nb, bi, ic, fdef, vt, ub);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto b0 = al_nth(int64_t{0}, hit);
      const auto blk = al_vec_ref(blks, b0);
      const auto nterm = xa_air_mk_term(
        "switch",
        al_cons(al_nth(int64_t{1}, hit), xa_append_fast(al_nth(int64_t{2}, hit), al_list(al_nth(int64_t{3}, hit)))),
        xa_air_term_src(xa_air_blk_term(blk)),
        nullptr
      );
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        nterm,
        xa_air_blk_attrs(blk)
      );
      const auto nb2 = xa_air_opt_l_fd_rebuild(blks, int64_t{0}, nb, al_put(AlMap{}, b0, nblk), nullptr);
      return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nb2, bi)));
    }
  }
}

/// Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_peel_tagged_leaf(auto fn, auto cnm, auto params, auto ret_ty) {
  if (!((al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) &&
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
    if ((body_bid == int64_t{0}) || (!(al_truthy(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks))))) {
      return nullptr;
    } else {
      const auto al_i = xa_be_wasm_peel_bits_insts(aliases, nullptr);
      const auto nblks = xa_be_wasm_peel_rebuild(
        ord,
        int64_t{0},
        blks,
        body_bid,
        xa_air_fn_params(fn),
        al_i,
        nullptr
      );
      const auto fn0 = xa_air_mk_fn(
        cnm,
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        int64_t{0},
        int64_t{0},
        nblks,
        nullptr,
        nullptr,
        nullptr,
        al_list("loop-opt")
      );
      const auto fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn0, nblks)));
      const auto chk = xa_air_verify_mod_opts(
        xa_air_mk_mod("wlt_chk", nullptr, al_list(fn1), nullptr),
        nullptr
      );
      if (al_truthy(al_head(chk))) {
        return fn1;
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_wasm_peel_bits_insts(auto aliases, auto acc) {
  if (al_is_null(aliases)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(aliases);
    return xa_be_wasm_peel_bits_insts(
      al_tail(aliases),
      al_cons(xa_air_mk_inst(
        al_list(al_list(al_head(a), "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), al_tail(a))),
        nullptr,
        nullptr,
        nullptr
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_wasm_peel_rebuild(auto ord, auto idx, auto blks, auto body_bid, auto fps, auto al_i, auto acc) {
  if (al_is_null(ord)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = al_head(ord);
    const auto blk = al_vec_ref(blks, b);
    const auto is_e = (b == body_bid);
    const auto bi = xa_air_blk_insts(blk);
    const auto ni = [&]() -> AlVal {
      if (al_truthy(is_e)) {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_i,
            al_reverse(xa_air_opt_l_ic_push_vec(bi, int64_t{0}, al_len(bi), nullptr))
          )
        );
      } else {
        return bi;
      }
    }();
    const auto nb = xa_air_mk_blk(
      idx,
      xa_air_blk_name(blk),
      al_if(al_truthy(is_e), [&]() { return fps; }, [&]() { return nullptr; }),
      ni,
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    );
    return xa_be_wasm_peel_rebuild(
      al_tail(ord),
      al_fx_add(idx, int64_t{1}),
      blks,
      body_bid,
      fps,
      nullptr,
      al_cons(nb, acc)
    );
  }
}

/// Map all user functions through `xa-be-wasm-dtree-to-switch-fn`.
// local
[[nodiscard]] AlVal xa_be_wasm_dtree_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_dtree_fns(
      al_tail(fns),
      al_cons(xa_be_wasm_dtree_to_switch_fn(al_head(fns)), acc)
    );
  }
}

/// True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`.
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_ps_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_str(al_tail(al_head(ps)));
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "u64") ||
      al_equal(s, "i32") ||
      al_equal(s, "u32"));
  }())) {
    return xa_be_wasm_leaf_ps_ok_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
/// 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
[[nodiscard]] AlVal xa_be_wasm_g_leaf_err() {
  return int64_t{27};
}

/// Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned).
// local
[[nodiscard]] AlVal xa_be_wasm_msg_i64ovf_raw() {
  return "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n";
}

/// Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out.
[[nodiscard]] AlVal xa_be_wasm_msg_i64ovf() {
  return al_cat("LispError: ", xa_be_wasm_msg_i64ovf_raw());
}

/// Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`.
[[nodiscard]] AlVal xa_be_wasm_lasterr_append_vec(auto lsrc, auto ln, auto lt, auto mc, auto acc) {
  const auto scr24 = (xa_be_wasm_scratch(mc) + int64_t{24});
  return xa_be_wasm_asm(
    xa_be_wasm_buf_append(
      xa_be_wasm_lasterr(mc),
      int64_t{4095},
      scr24,
      lsrc,
      ln,
      lt,
      true,
      xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_leaf_err()),
        i64(int64_t{1152921504606846979LL}),
        op(int64_t{82}),
        if_(int64_t{64}),
        i32(scr24),
        i32(int64_t{0}),
        mem(int64_t{54}, int64_t{2}, int64_t{0}),
        end()
      )
    ),
    gget(xa_be_wasm_g_inited()),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{3}),
    gset(xa_be_wasm_g_inited()),
    end(),
    i64(int64_t{1152921504606846979LL}),
    gset(xa_be_wasm_g_leaf_err())
  );
}

/// Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
/// when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
/// (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
[[nodiscard]] AlVal xa_be_wasm_last_error_body(auto mc) {
  const auto has_wl = al_is_pair(al_map_keys(al_get(mc, "wleaf-map")));
  const auto le = xa_be_wasm_lasterr(mc);
  const auto cm = al_get(mc, "cmod");
  const auto ovf_sid = al_if((al_truthy(has_wl) && (!al_is_null(cm))), [&]() { return xa_sb_get_val(xa_be_wasm_msg_i64ovf_raw(), xa_cmod_xcmstrs(cm)); }, [&]() { return nullptr; });
  const auto pfx_sid = al_if((!al_is_null(ovf_sid)), [&]() { return xa_sb_get_val("LispError: ", xa_cmod_xcmstrs(cm)); }, [&]() { return nullptr; });
  const auto reuse_p = ((!al_is_null(ovf_sid)) && (!al_is_null(pfx_sid)));
  const auto ovf_arm = [&]() -> AlVal {
    if (al_truthy(reuse_p)) {
      return xa_be_wasm_asm(
        nullptr,
        i32(le),
        xa_be_wasm_addr32(xa_obj_sym("xstr_", pfx_sid, cm), int64_t{16}),
        i32(int64_t{11}),
        mcopy(),
        i32((le + int64_t{11})),
        xa_be_wasm_addr32(xa_obj_sym("xstr_", ovf_sid, cm), int64_t{16}),
        i32((al_len(xa_be_wasm_msg_i64ovf_raw()) + int64_t{1})),
        mcopy(),
        i32(le)
      );
    } else {
      return xa_be_wasm_addr32("rt_wasm_msg_i64ovf", int64_t{0}, nullptr);
    }
  }();
  if (al_truthy(has_wl)) {
    return xa_be_wasm_asm(
      xa_append_fast(
        ovf_arm,
        xa_be_wasm_asm(
          nullptr,
          gget(xa_be_wasm_g_leaf_err()),
          i64(int64_t{1152921504606846977LL}),
          op(int64_t{81}),
          if_(int64_t{127})
        )
      ),
      else_(),
      gget(xa_be_wasm_g_leaf_err()),
      i64(int64_t{1152921504606846979LL}),
      op(int64_t{81}),
      if_(int64_t{127}),
      i32(le),
      mem(int64_t{45}, int64_t{0}, int64_t{0}),
      if_(int64_t{127}),
      i32(le),
      else_(),
      i32(int64_t{0}),
      end(),
      else_(),
      i32(int64_t{0}),
      end(),
      end()
    );
  } else {
    return xa_be_wasm_asm(
      nullptr,
      i32(le),
      mem(int64_t{45}, int64_t{0}, int64_t{0}),
      if_(int64_t{127}),
      i32(le),
      else_(),
      i32(int64_t{0}),
      end()
    );
  }
}

/// Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
/// Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
[[nodiscard]] AlVal xa_be_wasm_leaf_cold_body(auto mc) {
  const auto le = xa_be_wasm_lasterr(mc);
  const auto scr24 = (xa_be_wasm_scratch(mc) + int64_t{24});
  return xa_be_wasm_asm(
    nullptr,
    gget(xa_be_wasm_g_act()),
    if_(int64_t{64}),
    call_fn("rt_wasm_reset_state", mc),
    end(),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_act()),
    gget(xa_be_wasm_g_inited()),
    i32(int64_t{2}),
    op(int64_t{72}),
    if_(int64_t{64}),
    call_fn("__wasm_rt_init", mc),
    end(),
    i32(le),
    i32(int64_t{0}),
    mem(int64_t{58}, int64_t{0}, int64_t{0}),
    i32(scr24),
    i32(int64_t{0}),
    mem(int64_t{54}, int64_t{2}, int64_t{0}),
    i32(int64_t{2}),
    gset(xa_be_wasm_g_inited()),
    i64(int64_t{0}),
    gset(xa_be_wasm_g_leaf_err()),
    lget(int64_t{0}),
    if_(int64_t{64}),
    i64(int64_t{1152921504606846977LL}),
    gset(xa_be_wasm_g_leaf_err()),
    unreach(),
    end(),
    i32(int64_t{0}),
    gset(xa_be_wasm_g_act())
  );
}

/// Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves.
// local
[[nodiscard]] AlVal xa_be_wasm_fold_mul2k1_insts(auto insts, auto i, auto n, auto sh_m, auto uc, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) &&
      al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{4}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{16}) &&
      al_equal(al_get(uc, dn), int64_t{1})) {
      return xa_be_wasm_fold_mul2k1_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(sh_m, dn, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        uc,
        al_cons(ins, acc)
      );
    } else if ((!al_is_null(dn)) &&
      al_equal(op, "l.add") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto h0 = al_get(sh_m, v0);
      const auto h1 = al_get(sh_m, v1);
      const auto hit = [&]() -> AlVal {
        if ((!al_is_null(h0)) && al_equal(al_head(h0), v1)) {
          return h0;
        } else if ((!al_is_null(h1)) && al_equal(al_head(h1), v0)) {
          return h1;
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(hit)) {
        return xa_be_wasm_fold_mul2k1_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          sh_m,
          uc,
          al_cons(ins, acc)
        );
      } else {
        const auto ni = xa_air_mk_inst(
          ds,
          "l.mul",
          al_list(
            al_list(al_sym("var"), al_head(hit)),
            al_list(al_sym("imm-i"), al_fx_add(al_shl(int64_t{1}, al_tail(hit)), int64_t{1}))
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_be_wasm_fold_mul2k1_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          sh_m,
          uc,
          al_cons(ni, acc)
        );
      }
    } else {
      return xa_be_wasm_fold_mul2k1_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sh_m,
        uc,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_wasm_fold_mul2k1_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  if (!(al_len(blks) == int64_t{1})) {
    return fn;
  } else {
    const auto blk = al_at_c<0>(blks);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = al_len(insts);
    const auto uc = al_tail(xa_be_leaf_ut_scan_insts(insts, int64_t{0}, n, AlMap{}, AlMap{}));
    const auto ni = xa_air_list_to_vec(xa_be_wasm_fold_mul2k1_insts(insts, int64_t{0}, n, AlMap{}, uc, nullptr));
    const auto nblk = xa_air_mk_blk(
      int64_t{0},
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      ni,
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    );
    const auto nblks = xa_air_list_to_vec(al_list(nblk));
    return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn, nblks));
  }
}

/// True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs.
// local
[[nodiscard]] AlVal xa_be_wasm_pure_args_p(auto as) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto tg = xa_air_v_op_tag(al_head(as));
    return (al_eq(tg, al_sym("var")) ||
      al_eq(tg, al_sym("imm-i")) ||
      al_eq(tg, al_sym("type")) ||
      al_eq(tg, al_sym("blk-ref")));
  }())) {
    return xa_be_wasm_pure_args_p(al_tail(as));
  } else {
    return nullptr;
  }
}

/// True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state.
// local
[[nodiscard]] AlVal xa_be_wasm_pure_op_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.not") ||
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
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.copy") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "h.refine"));
}

// local
[[nodiscard]] AlVal xa_be_wasm_blk_rt_free_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_truthy(xa_be_wasm_pure_op_p(al_str(xa_air_inst_op(ins)))) &&
      al_truthy(xa_be_wasm_pure_args_p(xa_air_inst_args(ins)))) {
      return xa_be_wasm_blk_rt_free_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init).
// local
[[nodiscard]] AlVal xa_be_wasm_fn_rt_free_p(auto blks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_truthy(xa_be_wasm_blk_rt_free_p(insts, int64_t{0}, al_len(insts))) &&
      (al_equal(top, "ret") ||
        al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch")) &&
      al_truthy(xa_be_wasm_pure_args_p(xa_air_term_args(tm)))) {
      return xa_be_wasm_fn_rt_free_p(blks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

/// Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`.
// local
[[nodiscard]] AlVal xa_be_wasm_collect_leaf_clones(auto exps, auto ufns, auto extra, auto wlm) {
  if (al_is_null(exps)) {
    return al_cons(al_reverse(extra), wlm);
  } else {
    const auto d = al_head(exps);
    const auto csym = xa_ffi_exp_c_sym(d);
    const auto afn_nm = al_str(xa_ffi_exp_alien_fn(d));
    const auto ps = xa_ffi_exp_params(d);
    const auto ret_ty = al_str(xa_ffi_exp_ret(d));
    const auto fn = [&]() -> AlVal {
      if ((al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) &&
        al_truthy(xa_be_wasm_leaf_ps_ok_p(ps))) {
        return xa_be_wasm_find_fn(afn_nm, ufns);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(fn)) {
      return xa_be_wasm_collect_leaf_clones(al_tail(exps), ufns, extra, wlm);
    } else {
      const auto ut = xa_be_leaf_untag_air(fn, ps, ret_ty);
      if (!al_is_null(ut)) {
        const auto nnz = xa_be_leaf_untag_nnz_air(ut);
        const auto ut0 = al_if(al_is_null(nnz), [&]() { return ut; }, [&]() { return nnz; });
        const auto ut1 = xa_be_wasm_fold_mul2k1_fn(ut0);
        const auto cnm = al_cat("xa__wlu_", csym);
        const auto cfn = xa_be_wasm_dtree_to_switch_fn(
          xa_air_mk_fn(
            cnm,
            xa_air_fn_params(ut1),
            xa_air_fn_rets(ut1),
            xa_air_fn_effects(ut1),
            xa_air_fn_caps(ut1),
            xa_air_fn_blocks(ut1),
            xa_air_fn_valtbl(ut1),
            xa_air_fn_valord(ut1),
            xa_air_fn_blkidx(ut1),
            al_list("loop-opt")
          )
        );
        const auto cblks = xa_air_fn_blocks(cfn);
        const auto one_blk_p = (al_len(cblks) == int64_t{1});
        return xa_be_wasm_collect_leaf_clones(
          al_tail(exps),
          ufns,
          al_cons(cfn, extra),
          al_put(wlm, csym, al_list(al_sym("untagged"), cnm, (!al_is_null(nnz)), one_blk_p, true))
        );
      } else {
        const auto tl = xa_be_wasm_peel_tagged_leaf(fn, al_cat("xa__wlt_", csym), ps, ret_ty);
        if (!al_is_null(tl)) {
          const auto cfn = xa_be_wasm_dtree_to_switch_fn(tl);
          const auto cblks = xa_air_fn_blocks(cfn);
          const auto rtf_p = xa_be_wasm_fn_rt_free_p(cblks, int64_t{0}, al_len(cblks));
          return xa_be_wasm_collect_leaf_clones(
            al_tail(exps),
            ufns,
            al_cons(cfn, extra),
            al_put(wlm, csym, al_list(al_sym("tagged"), al_cat("xa__wlt_", csym), nullptr, nullptr, rtf_p))
          );
        } else {
          return xa_be_wasm_collect_leaf_clones(al_tail(exps), ufns, extra, wlm);
        }
      }
    }
  }
}

/// Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
/// Returns `(cons lmod-out wleaf-map)`.
[[nodiscard]] AlVal xa_be_wasm_prep_leaf_mod(auto lmod, auto exps, auto td) {
  const auto ufns = xa_air_mod_funcs(lmod);
  const auto wo = al_if(al_is_null(td), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{8}, td); });
  const auto cl = al_if((al_is_pair(exps) && (!al_is_null(wo)) && (!(al_is_null(al_get(wo, "no-eh"))))), [&]() { return xa_be_wasm_collect_leaf_clones(exps, ufns, nullptr, AlMap{}); }, [&]() { return al_cons(nullptr, AlMap{}); });
  const auto ufns2 = xa_append_fast(xa_be_wasm_dtree_fns(ufns, nullptr), al_head(cl));
  return al_cons(xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    ufns2,
    xa_air_mod_attrs(lmod)
  ), al_tail(cl));
}

/// Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local).
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_cnt_i64(auto ps, auto n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    const auto s = al_str(al_tail(al_head(ps)));
    return xa_be_wasm_leaf_cnt_i64(
      al_tail(ps),
      al_if((al_equal(s, "i64") || al_equal(s, "int")), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params.
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_nn_or(auto ps, auto i, auto seen, auto acc) {
  if (al_is_null(ps)) {
    if (al_truthy(seen)) {
      return al_cons(true, xa_be_wasm_asm(acc, i64(int64_t{60}), op(int64_t{136}), op(int64_t{167})));
    } else {
      return al_cons(nullptr, acc);
    }
  } else {
    const auto s = al_str(al_tail(al_head(ps)));
    if (al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "u64")) {
      const auto a1 = xa_obj_wasm_local_get(i, acc);
      return xa_be_wasm_leaf_nn_or(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        true,
        al_if(al_truthy(seen), [&]() { return al_cons(int64_t{132}, a1); }, [&]() { return a1; })
      );
    } else {
      return xa_be_wasm_leaf_nn_or(al_tail(ps), al_fx_add(i, int64_t{1}), seen, acc);
    }
  }
}

/// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
/// uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_i64_or_k(auto ps, auto i, auto seen, auto kloc, auto acc) {
  if (al_is_null(ps)) {
    if (al_truthy(seen)) {
      return al_cons(true, xa_be_wasm_asm(acc, i64(int64_t{61}), op(int64_t{136}), op(int64_t{167})));
    } else {
      return al_cons(nullptr, acc);
    }
  } else {
    const auto s = al_str(al_tail(al_head(ps)));
    if (al_equal(s, "i64") || al_equal(s, "int")) {
      const auto a1 = al_if((kloc >= int64_t{0}), [&]() { return xa_be_wasm_asm(acc, lget(i), lget(kloc), op(int64_t{124})); }, [&]() { return xa_be_wasm_asm(acc, lget(i), i64(int64_t{1152921504606846976LL}), op(int64_t{124})); });
      return xa_be_wasm_leaf_i64_or_k(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        true,
        kloc,
        al_if(al_truthy(seen), [&]() { return al_cons(int64_t{132}, a1); }, [&]() { return a1; })
      );
    } else {
      return xa_be_wasm_leaf_i64_or_k(al_tail(ps), al_fx_add(i, int64_t{1}), seen, kloc, acc);
    }
  }
}

/// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`.
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_i64_or(auto ps, auto i, auto seen, auto acc) {
  return xa_be_wasm_leaf_i64_or_k(ps, i, seen, int64_t{-1}, acc);
}

// local
[[nodiscard]] AlVal xa_be_wasm_leaf_u64_or(auto ps, auto i, auto has_i32, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(has_i32, acc);
  } else if (al_equal(al_str(al_tail(al_head(ps))), "u64")) {
    const auto a1 = xa_be_wasm_asm(acc, lget(i), i64(int64_t{60}), op(int64_t{136}), op(int64_t{167}));
    return xa_be_wasm_leaf_u64_or(
      al_tail(ps),
      al_fx_add(i, int64_t{1}),
      true,
      al_if(al_truthy(has_i32), [&]() { return al_cons(int64_t{114}, a1); }, [&]() { return a1; })
    );
  } else {
    return xa_be_wasm_leaf_u64_or(al_tail(ps), al_fx_add(i, int64_t{1}), has_i32, acc);
  }
}

// local
[[nodiscard]] AlVal xa_be_wasm_leaf_ovf_i32_k(auto ps, auto kloc, auto acc) {
  const auto a0 = al_if((kloc >= int64_t{0}), [&]() { return xa_be_wasm_asm(acc, i64(int64_t{1152921504606846976LL}), lset(kloc)); }, [&]() { return acc; });
  const auto r1 = xa_be_wasm_leaf_i64_or_k(ps, int64_t{0}, nullptr, kloc, a0);
  return xa_be_wasm_leaf_u64_or(ps, int64_t{0}, al_head(r1), al_tail(r1));
}

// local
[[nodiscard]] AlVal xa_be_wasm_leaf_ovf_i32(auto ps, auto acc) {
  return xa_be_wasm_leaf_ovf_i32_k(ps, int64_t{-1}, acc);
}

/// Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check).
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_push_args(auto ps, auto i, auto untag_p, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto s = al_str(al_tail(al_head(ps)));
    if (al_truthy(untag_p)) {
      return xa_be_wasm_leaf_push_args(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        true,
        xa_obj_wasm_local_get(i, acc)
      );
    } else if (al_equal(s, "i32")) {
      return xa_be_wasm_leaf_push_args(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        nullptr,
        xa_be_wasm_asm(acc, lget(i), op(int64_t{172}), i64(int64_t{3}), op(int64_t{134}))
      );
    } else if (al_equal(s, "u32")) {
      return xa_be_wasm_leaf_push_args(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        nullptr,
        xa_be_wasm_asm(acc, lget(i), op(int64_t{173}), i64(int64_t{3}), op(int64_t{134}))
      );
    } else {
      return xa_be_wasm_leaf_push_args(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        nullptr,
        xa_be_wasm_asm(acc, lget(i), i64(int64_t{3}), op(int64_t{134}))
      );
    }
  }
}

/// Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining.
[[nodiscard]] AlVal xa_be_wasm_index_wleaf_recs(auto recs, auto m) {
  if (al_is_null(recs)) {
    return m;
  } else {
    const auto r = al_head(recs);
    const auto nm = al_head(r);
    return xa_be_wasm_index_wleaf_recs(
      al_tail(recs),
      al_if((al_is_str(nm) && (al_len(nm) >= int64_t{8}) && al_string_eq_at(nm, int64_t{0}, "xa__wlu_")), [&]() { return al_put(m, nm, r); }, [&]() { return m; })
    );
  }
}

/// Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate.
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_nn_g64(auto ps, auto i, auto acc) {
  if (al_is_null(ps)) {
    return xa_be_wasm_asm(
      acc,
      i64(int64_t{60}),
      op(int64_t{136}),
      i64(int64_t{0}),
      op(int64_t{82})
    );
  } else {
    const auto s = al_str(al_tail(al_head(ps)));
    if (al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "u64")) {
      return xa_be_wasm_leaf_nn_g64(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        al_cons(int64_t{132}, xa_obj_wasm_local_get(i, acc))
      );
    } else {
      return xa_be_wasm_leaf_nn_g64(al_tail(ps), al_fx_add(i, int64_t{1}), acc);
    }
  }
}

/// Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
/// Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
// local
[[nodiscard]] AlVal xa_be_wasm_leaf_zero_cold(auto ps, auto has_64, auto kloc, auto nnz_p, auto acc) {
  const auto c1 = [&]() -> AlVal {
    if (al_truthy(has_64)) {
      const auto ov = xa_be_wasm_leaf_ovf_i32_k(ps, kloc, acc);
      return xa_be_wasm_asm(
        al_tail(ov),
        if_(int64_t{64}),
        i64(int64_t{1152921504606846977LL}),
        gset(xa_be_wasm_g_leaf_err()),
        unreach(),
        end()
      );
    } else {
      return acc;
    }
  }();
  const auto c2 = xa_be_wasm_asm(c1, i64(int64_t{0}), gset(xa_be_wasm_g_leaf_err()));
  if (al_truthy(nnz_p) && al_truthy(has_64)) {
    const auto nn2 = xa_be_wasm_leaf_nn_or(ps, int64_t{0}, nullptr, c2);
    return xa_be_wasm_asm(al_tail(nn2), if_(int64_t{64}), i64(int64_t{0}), ret(), end());
  } else {
    return c2;
  }
}

/// Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
/// Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
// local
[[nodiscard]] AlVal xa_be_wasm_gen_export_leaf_zero(auto csym, auto pvts, auto rvt, auto ps, auto c_locs, auto body_rev, auto nnz_p, auto inl_p, auto untag_p, auto cinfo) {
  const auto ni64 = xa_be_wasm_leaf_cnt_i64(ps, int64_t{0});
  const auto use_kloc = (ni64 >= int64_t{2});
  const auto kloc = al_if(al_truthy(use_kloc), [&]() { return al_fx_add(xa_list_len(pvts), xa_list_len(c_locs)); }, [&]() { return int64_t{-1}; });
  const auto st0 = xa_obj_wasm_global_get(xa_be_wasm_g_leaf_err(), nullptr);
  const auto has_64 = al_or(
    (ni64 > int64_t{0}),
    [&]() -> AlVal {
      return al_head(xa_be_wasm_leaf_u64_or(ps, int64_t{0}, nullptr, nullptr));
    }
  );
  const auto a0 = al_if(al_truthy(has_64), [&]() { return xa_be_wasm_leaf_nn_g64(ps, int64_t{0}, st0); }, [&]() { return xa_be_wasm_asm(st0, i64(int64_t{0}), op(int64_t{82})); });
  const auto cold_end = xa_obj_wasm_end(xa_be_wasm_leaf_zero_cold(ps, has_64, kloc, nnz_p, xa_obj_wasm_if(int64_t{64}, a0)));
  const auto code_rev = [&]() -> AlVal {
    if (al_truthy(inl_p)) {
      return xa_append_fast(body_rev, cold_end);
    } else {
      const auto call0 = xa_obj_wasm_call(
        al_nth(int64_t{0}, cinfo),
        xa_be_wasm_leaf_push_args(ps, int64_t{0}, untag_p, cold_end)
      );
      if (al_truthy(untag_p)) {
        return call0;
      } else {
        return xa_be_wasm_asm(call0, i64(int64_t{3}), op(int64_t{135}));
      }
    }
  }();
  const auto locs_out = al_if(al_truthy(use_kloc), [&]() { return xa_append_fast(c_locs, al_list(int64_t{126})); }, [&]() { return c_locs; });
  return al_list(
    csym,
    pvts,
    al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); }),
    locs_out,
    code_rev
  );
}

/// Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
/// Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
// local
[[nodiscard]] AlVal xa_be_wasm_gen_export_leaf(auto csym, auto pvts, auto rvt, auto ps, auto wle, auto ret, auto mc) {
  const auto untag_p = al_eq(al_head(wle), al_sym("untagged"));
  const auto cnm = al_nth(int64_t{1}, wle);
  const auto nnz_p = al_nth(int64_t{2}, wle);
  const auto rtf_p = al_nth(int64_t{4}, wle);
  const auto cinfo = xa_be_wasm_fn_info(cnm, mc);
  const auto wlr = al_get(mc, "wleaf-recs");
  const auto crec = al_if((al_truthy(untag_p) && (!al_is_null(wlr))), [&]() { return al_get(wlr, cnm); }, [&]() { return nullptr; });
  const auto inl_p = ((!al_is_null(crec)) &&
    al_equal(al_nth(int64_t{1}, crec), pvts) &&
    al_equal(al_nth(int64_t{2}, crec), al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); })));
  const auto c_locs = al_if(al_truthy(inl_p), [&]() { return al_nth(int64_t{3}, crec); }, [&]() { return nullptr; });
  if (al_truthy(rtf_p) && (!(al_truthy(al_get(mc, "has-init"))))) {
    return xa_be_wasm_gen_export_leaf_zero(
      csym,
      pvts,
      rvt,
      ps,
      c_locs,
      al_if(al_truthy(inl_p), [&]() { return al_nth(int64_t{4}, crec); }, [&]() { return nullptr; }),
      nnz_p,
      inl_p,
      untag_p,
      cinfo
    );
  } else {
    const auto ovloc = al_fx_add(xa_list_len(pvts), xa_list_len(c_locs));
    const auto st0 = xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_inited()),
      i32(int64_t{2}),
      op(int64_t{115}),
      gget(xa_be_wasm_g_act()),
      op(int64_t{114}),
      gget(xa_be_wasm_g_leaf_err()),
      i64(int64_t{0}),
      op(int64_t{82}),
      op(int64_t{114})
    );
    const auto ov = xa_be_wasm_leaf_ovf_i32(ps, st0);
    const auto has_ov = al_head(ov);
    const auto a0a = al_if(al_truthy(has_ov), [&]() { return xa_be_wasm_asm(al_tail(ov), ltee(ovloc), op(int64_t{114})); }, [&]() { return al_tail(ov); });
    const auto a0 = al_if((al_truthy(nnz_p) && al_truthy(has_ov)), [&]() { return al_cons(int64_t{114}, al_tail(xa_be_wasm_leaf_nn_or(ps, int64_t{0}, nullptr, a0a))); }, [&]() { return a0a; });
    const auto cold0a = [&]() -> AlVal {
      const auto c_if = xa_obj_wasm_if(int64_t{64}, a0);
      if (al_truthy(has_ov)) {
        return xa_obj_wasm_local_get(ovloc, c_if);
      } else {
        return xa_obj_wasm_i32_const(int64_t{0}, c_if);
      }
    }();
    const auto cold0 = xa_be_wasm_asm(cold0a, call_fn("rt_wasm_leaf_cold", mc));
    const auto cold1 = [&]() -> AlVal {
      if (al_truthy(nnz_p) && al_truthy(has_ov)) {
        return xa_be_wasm_asm(
          al_tail(xa_be_wasm_leaf_nn_or(ps, int64_t{0}, nullptr, cold0)),
          if_(int64_t{64}),
          i64(int64_t{0}),
          ret(),
          end()
        );
      } else {
        return cold0;
      }
    }();
    const auto cold2 = xa_obj_wasm_end(cold1);
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(inl_p)) {
        return xa_append_fast(al_nth(int64_t{4}, crec), cold2);
      } else {
        const auto call0 = xa_obj_wasm_call(
          al_nth(int64_t{0}, cinfo),
          xa_be_wasm_leaf_push_args(ps, int64_t{0}, untag_p, cold2)
        );
        if (al_truthy(untag_p)) {
          return call0;
        } else {
          return xa_be_wasm_asm(call0, i64(int64_t{3}), op(int64_t{135}));
        }
      }
    }();
    const auto locs_out = al_if(al_truthy(has_ov), [&]() { return xa_append_fast(c_locs, al_list(int64_t{127})); }, [&]() { return c_locs; });
    return al_list(
      csym,
      pvts,
      al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); }),
      locs_out,
      a2
    );
  }
}

/// Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`.
// local
[[nodiscard]] AlVal xa_be_wasm_shake_own_data(auto xs, auto ref_final, auto has_thunks, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x) &&
      (al_head(x) == int64_t{0}) &&
      al_equal(al_nth(int64_t{1}, x), "rt_wasm_crc32c_tab") &&
      (!(al_has(ref_final, "rt_wasm_crc32c_tab"))) &&
      al_is_pair(al_tail(xs))) {
      return xa_be_wasm_shake_own_data(al_tail(al_tail(xs)), ref_final, has_thunks, acc);
    } else if (al_is_pair(x) &&
      (al_head(x) == int64_t{0}) &&
      al_equal(al_nth(int64_t{1}, x), "rt_wasm_tail_argv") &&
      (!al_truthy(has_thunks)) &&
      (!(al_has(ref_final, "rt_wasm_tail_argv"))) &&
      al_is_pair(al_tail(xs))) {
      return xa_be_wasm_shake_own_data(al_tail(al_tail(xs)), ref_final, has_thunks, acc);
    } else if (al_is_pair(x) &&
      (al_head(x) == int64_t{0}) &&
      al_equal(al_nth(int64_t{1}, x), "rt_wasm_msg_i64ovf") &&
      (!(al_has(ref_final, "rt_wasm_msg_i64ovf"))) &&
      al_is_pair(al_tail(xs)) &&
      al_is_pair(al_tail(al_tail(xs)))) {
      return xa_be_wasm_shake_own_data(al_tail(al_tail(al_tail(xs))), ref_final, has_thunks, acc);
    } else {
      return xa_be_wasm_shake_own_data(al_tail(xs), ref_final, has_thunks, al_cons(x, acc));
    }
  }
}

/// Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode).
[[nodiscard]] AlVal xa_be_wasm_init_ffi_arena(auto mc, auto acc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return acc;
  } else {
    return xa_be_wasm_asm(
      acc,
      xa_be_wasm_addr32("rt_wasm_ffi_extent", int64_t{0}),
      xa_be_wasm_addr64("rt_wasm_ffi_base", int64_t{0}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      xa_be_wasm_addr32("rt_wasm_ffi_base", int64_t{0}),
      xa_be_wasm_addr64("rt_wasm_ffi_limit", int64_t{0}),
      mem(int64_t{55}, int64_t{3}, int64_t{8}),
      xa_be_wasm_addr32("rt_wasm_ffi_free_head", int64_t{0}),
      xa_be_wasm_addr64("rt_wasm_ffi_base", int64_t{16}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      xa_be_wasm_addr32("rt_wasm_ffi_base", int64_t{16}),
      i64((xa_be_wasm_ffi_size(mc) - int64_t{16})),
      mem(int64_t{55}, int64_t{3}, int64_t{8})
    );
  }
}

/// Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode).
[[nodiscard]] AlVal xa_be_wasm_save_state(auto sv, auto mc, auto acc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return xa_be_wasm_asm(
      acc,
      gget(xa_be_wasm_g_ssp()),
      lset(sv),
      gget(xa_be_wasm_g_fp()),
      lset(al_fx_add(sv, int64_t{1})),
      i64(int64_t{0}),
      lset(al_fx_add(sv, int64_t{2})),
      i64(int64_t{0}),
      lset(al_fx_add(sv, int64_t{3})),
      i64(int64_t{0}),
      lset(al_fx_add(sv, int64_t{4})),
      gget(xa_be_wasm_g_imp_rec()),
      lset(al_fx_add(sv, int64_t{5}))
    );
  } else {
    return xa_be_wasm_asm(
      acc,
      gget(xa_be_wasm_g_ssp()),
      lset(sv),
      gget(xa_be_wasm_g_fp()),
      lset(al_fx_add(sv, int64_t{1})),
      i32(xa_be_wasm_tc_arena_depth()),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      lset(al_fx_add(sv, int64_t{2})),
      i32(xa_be_wasm_tc_ffi_top()),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      lset(al_fx_add(sv, int64_t{3})),
      i32(xa_be_wasm_tc_cstr_top()),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      lset(al_fx_add(sv, int64_t{4})),
      gget(xa_be_wasm_g_imp_rec()),
      lset(al_fx_add(sv, int64_t{5}))
    );
  }
}

/// True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints.
// local
[[nodiscard]] AlVal xa_be_wasm_mcu_ok_p(auto rt_built, auto caps, auto rfns, auto own_fns) {
  return al_and(
    al_nth(int64_t{7}, rt_built),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_get(caps, "uses-heap")),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_get(caps, "uses-syms")),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_get(caps, "uses-arena")),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_get(caps, "uses-ffi-cleanup")),
                    [&]() -> AlVal {
                      return xa_be_wasm_fns_no_high_tc_p(xa_append_fast(rfns, own_fns));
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

/// Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects.
[[nodiscard]] AlVal xa_be_wasm_build_rt_checked(auto td, auto lmod2, auto cmod, auto data_map, auto bclo_flbls, auto bclo_refs0, auto exps, auto exts, auto caps0, auto lib_p) {
  const auto r0 = xa_be_wasm_build_rt_mode(
    td,
    lmod2,
    cmod,
    data_map,
    bclo_flbls,
    bclo_refs0,
    exps,
    exts,
    caps0,
    lib_p,
    true
  );
  const auto ok0 = xa_be_wasm_mcu_ok_p(
    r0,
    al_nth(int64_t{5}, r0),
    al_nth(int64_t{0}, r0),
    al_nth(int64_t{1}, r0)
  );
  if (al_truthy(al_nth(int64_t{7}, r0)) && (!al_truthy(ok0))) {
    return al_cons(xa_be_wasm_build_rt_mode(
      td,
      lmod2,
      cmod,
      data_map,
      bclo_flbls,
      bclo_refs0,
      exps,
      exts,
      caps0,
      lib_p,
      nullptr
    ), nullptr);
  } else {
    return al_cons(r0, ok0);
  }
}

/// Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures.
[[nodiscard]] AlVal xa_be_wasm_mc_nogrow(auto mc) {
  const auto g = al_get(mc, "nogrow");
  if (al_is_null(g)) {
    return AlMap{};
  } else {
    return g;
  }
}

/// True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`.
// local
[[nodiscard]] AlVal xa_be_wasm_rt_nogrow_p(auto nm) {
  return (al_equal(nm, "rt_wasm_host_write") ||
    al_equal(nm, "rt_wasm_host_read") ||
    al_equal(nm, "rt_wasm_host_exit") ||
    al_equal(nm, "rt_wasm_clock_ns") ||
    al_equal(nm, "rt_wasm_wall_ns") ||
    al_equal(nm, "rt_wasm_oob_trap") ||
    al_equal(nm, "rt_wasm_stack_trap") ||
    al_equal(nm, "rt_w1d_vec_writable") ||
    al_equal(nm, "rt_w1d_in_nursery") ||
    al_equal(nm, "rt_w1d_hash_seed"));
}

/// Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`.
// local
[[nodiscard]] AlVal xa_be_wasm_grow_call(auto nm, auto rt_p, auto known, auto gr, auto cs) {
  if (!al_is_str(nm)) {
    return al_cons(true, cs);
  } else if (!(al_is_null(al_get(known, nm)))) {
    return al_cons(gr, al_cons(nm, cs));
  } else if (al_truthy(rt_p) && al_truthy(xa_be_wasm_rt_nogrow_p(nm))) {
    return al_cons(gr, cs);
  } else {
    return al_cons(true, cs);
  }
}

/// Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC).
// local
[[nodiscard]] AlVal xa_be_wasm_grow_scan_insts(auto insts, auto i, auto n, auto known, auto gr, auto cs) {
  if (i >= n) {
    return al_cons(gr, cs);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto r = [&]() -> AlVal {
      if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        return xa_be_wasm_grow_call(
          xa_air_v_callee_name(xa_air_inst_args(ins)),
          al_equal(op, "call.rt"),
          known,
          gr,
          cs
        );
      } else if (al_equal(op, "l.sys") ||
        al_equal(op, "l.store.wb") ||
        al_equal(op, "call.ext.raw") ||
        al_truthy(xa_be_wasm_safepoint_p(ins, AlMap{}))) {
        return al_cons(true, cs);
      } else {
        return al_cons(gr, cs);
      }
    }();
    return xa_be_wasm_grow_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      known,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Classify a terminator for `xa-be-wasm-nogrow-set`.
// local
[[nodiscard]] AlVal xa_be_wasm_grow_scan_term(auto tm, auto known, auto gr, auto cs) {
  const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
    const auto r = xa_be_wasm_grow_call(
      xa_air_v_callee_name(xa_air_term_args(tm)),
      al_equal(op, "tailcall.rt"),
      known,
      gr,
      cs
    );
    return al_cons(al_or(
      al_head(r),
      [&]() -> AlVal {
        return (!al_is_null(xa_be_wasm_retguard(xa_air_term_attrs(tm))));
      }
    ), al_tail(r));
  } else if (al_equal(op, "jump") ||
    al_equal(op, "br") ||
    al_equal(op, "br.cond") ||
    al_equal(op, "switch") ||
    al_equal(op, "trap") ||
    al_equal(op, "unreachable")) {
    return al_cons(gr, cs);
  } else if (al_equal(op, "ret") || al_equal(op, "ret.u")) {
    return al_cons(al_or(
      gr,
      [&]() -> AlVal {
        return (!al_is_null(xa_be_wasm_retguard(xa_air_term_attrs(tm))));
      }
    ), cs);
  } else {
    return al_cons(true, cs);
  }
}

/// Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`.
// local
[[nodiscard]] AlVal xa_be_wasm_grow_scan_blks(auto blks, auto i, auto n, auto known, auto gr, auto cs) {
  if (i >= n) {
    return al_cons(gr, cs);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto r = xa_be_wasm_grow_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), known, gr, cs);
    const auto tr = xa_be_wasm_grow_scan_term(xa_air_blk_term(b), known, al_head(r), al_tail(r));
    return xa_be_wasm_grow_scan_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      known,
      al_head(tr),
      al_tail(tr)
    );
  }
}

/// Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`.
// local
[[nodiscard]] AlVal xa_be_wasm_grow_summaries(auto fns, auto known, auto seeds, auto rev) {
  if (al_is_null(fns)) {
    return al_cons(seeds, rev);
  } else {
    const auto f = al_head(fns);
    const auto nm = xa_air_fn_name(f);
    const auto blks = xa_air_fn_blocks(f);
    const auto r = xa_be_wasm_grow_scan_blks(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      known,
      nullptr,
      nullptr
    );
    return xa_be_wasm_grow_summaries(
      al_tail(fns),
      known,
      al_if(al_truthy(al_head(r)), [&]() { return al_cons(nm, seeds); }, [&]() { return seeds; }),
      xa_be_wasm_gc_add_callers(al_tail(r), nm, rev)
    );
  }
}

/// Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
/// (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
[[nodiscard]] AlVal xa_be_wasm_nogrow_set(auto fns) {
  const auto known = xa_be_wasm_fn_name_set(fns, AlMap{});
  const auto sm = xa_be_wasm_grow_summaries(fns, known, nullptr, AlMap{});
  return xa_be_wasm_gc_complement(
    fns,
    xa_be_wasm_gc_close(al_head(sm), al_tail(sm), AlMap{}),
    AlMap{}
  );
}

