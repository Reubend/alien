// [Alien pure view (cpp) | 105 fns, 0 structs | 2 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_a64_op_gpr_reg(auto op, auto loc_map, auto vmap, auto fr);
[[nodiscard]] AlVal xa_be_a64_v_wide_ty_p(auto ty);
[[nodiscard]] AlVal xa_be_a64_v_wide_ops_p(auto ops, auto valtbl);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0);
[[nodiscard]] AlVal xa_be_a64_lower_inst_portable(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_low(auto ins, auto ipos, auto ctx, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g2(auto ins, auto ipos, auto ctx, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g3(auto ins, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g4(auto ins, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g5(auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g6(auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto d0_ty, auto d0_xloc);

/// Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form).
[[nodiscard]] AlVal xa_be_a64_emit_sp_addr(auto rd, auto off, auto st) {
  if (off == int64_t{0}) {
    return xa_be_a64_emit(al_list(al_sym("add-i"), rd, int64_t{31}, int64_t{0}), st);
  } else {
    return xa_be_a64_emit_add_off(rd, int64_t{31}, off, int64_t{17}, st);
  }
}

/// Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself.
[[nodiscard]] AlVal xa_be_a64_ffi_norm_ty(auto ty) {
  if (al_is_sym(ty)) {
    return al_string_downcase(al_str(ty));
  } else if (al_is_str(ty)) {
    return al_string_downcase(ty);
  } else {
    return ty;
  }
}

/// Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry.
[[nodiscard]] AlVal xa_be_a64_ffi_param_ty(auto p) {
  if (!al_is_pair(p)) {
    return xa_be_a64_ffi_norm_ty(p);
  } else if (al_truthy(xa_ffi_c_fn_ty_p(p))) {
    return p;
  } else if (al_truthy(xa_ffi_c_fn_ty_p(al_tail(p)))) {
    return al_tail(p);
  } else if (al_is_pair(al_tail(p))) {
    return xa_be_a64_ffi_norm_ty(al_head(al_tail(p)));
  } else {
    return xa_be_a64_ffi_norm_ty(al_tail(p));
  }
}

/// Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`.
[[nodiscard]] AlVal xa_be_a64_ffi_canon_params_loop(auto ps, auto idx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return al_str(al_head(p)); }, [&]() { return al_cat("a", al_str(idx)); });
    return xa_be_a64_ffi_canon_params_loop(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(nm, xa_be_a64_ffi_param_ty(p)), acc)
    );
  }
}

/// Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil.
[[nodiscard]] AlVal xa_be_a64_find_extern_params(auto c_name, auto exts) {
  if (al_is_null(exts)) {
    return nullptr;
  } else if (al_equal(xa_ffi_ext_c_sym(al_head(exts)), c_name)) {
    return xa_ffi_ext_params(al_head(exts));
  } else {
    return xa_be_a64_find_extern_params(c_name, al_tail(exts));
  }
}

/// Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types.
[[nodiscard]] AlVal xa_be_a64_ext_arg_tys_loop(auto cargs, auto ext_ps, auto valtbl, auto acc) {
  if (al_is_null(cargs)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(cargs);
    const auto ty = [&]() -> AlVal {
      if (al_is_pair(ext_ps)) {
        return xa_be_a64_ffi_param_ty(al_head(ext_ps));
      } else {
        const auto oty = xa_air_v_op_type(op, valtbl);
        if (al_is_null(oty)) {
          return "i64";
        } else {
          return oty;
        }
      }
    }();
    const auto next_ps = al_if(al_is_pair(ext_ps), [&]() { return al_tail(ext_ps); }, [&]() { return nullptr; });
    return xa_be_a64_ext_arg_tys_loop(al_tail(cargs), next_ps, valtbl, al_cons(ty, acc));
  }
}

/// Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes.
[[nodiscard]] AlVal xa_be_a64_classify_args(auto params, auto tgt_desc, auto nfixed) {
  if (al_is_null(params)) {
    return nullptr;
  } else {
    const auto td = al_if(al_is_null(tgt_desc), [&]() { return xa_tgt_lookup("aarch64-linux"); }, [&]() { return tgt_desc; });
    const auto res = xa_ffi_classify_args(
      xa_be_a64_ffi_canon_params_loop(params, int64_t{0}, nullptr),
      td,
      nfixed
    );
    if (al_is_pair(res) && (xa_list_len(res) == xa_list_len(params))) {
      return res;
    } else {
      throw std::runtime_error(al_str("xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification"));
    }
  }
}

/// Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments.
[[nodiscard]] AlVal xa_be_a64_stack_arg_bytes_loop(auto cls_list, auto apple_p, auto mx) {
  if (al_is_null(cls_list)) {
    return mx;
  } else {
    const auto e = al_head(cls_list);
    if (al_equal(al_nth(int64_t{1}, e), "stack")) {
      const auto end = al_fx_add(al_nth(int64_t{2}, e), al_if(al_truthy(apple_p), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return int64_t{8}; }));
      return xa_be_a64_stack_arg_bytes_loop(
        al_tail(cls_list),
        apple_p,
        al_if((end > mx), [&]() { return end; }, [&]() { return mx; })
      );
    } else {
      return xa_be_a64_stack_arg_bytes_loop(al_tail(cls_list), apple_p, mx);
    }
  }
}

/// Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30.
[[nodiscard]] AlVal xa_be_a64_emit_ext_stack_args_loop(auto cls_list, auto cargs, auto arg_tys, auto apple_p, auto nfixed, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(cls_list)) {
    return st;
  } else {
    const auto e = al_head(cls_list);
    const auto idx = al_nth(int64_t{0}, e);
    const auto cls = al_nth(int64_t{1}, e);
    const auto off = al_nth(int64_t{2}, e);
    const auto sz = al_nth(int64_t{3}, e);
    if (!(al_equal(cls, "stack"))) {
      return xa_be_a64_emit_ext_stack_args_loop(
        al_tail(cls_list),
        cargs,
        arg_tys,
        apple_p,
        nfixed,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      const auto op = al_nth(idx, cargs);
      const auto fty = al_nth(idx, arg_tys);
      const auto var_p = al_and(apple_p, [&]() -> AlVal { return ((nfixed > int64_t{0}) && (idx >= nfixed)); });
      const auto st1 = [&]() -> AlVal {
        if (al_equal(fty, "f64")) {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
          return xa_be_a64_emit_store_off(
            al_sym("d"),
            int64_t{30},
            int64_t{31},
            off,
            int64_t{17},
            _x_th_2
          );
        } else if (al_equal(fty, "f32")) {
          if (al_truthy(var_p)) {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
              op,
              "f32",
              int64_t{30},
              loc_map,
              vmap,
              fr,
              data_map,
              _x_th_1
            );
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("fcvt-ds"), int64_t{30}, int64_t{30}), _x_th_2);
            return xa_be_a64_emit_store_off(
              al_sym("d"),
              int64_t{30},
              int64_t{31},
              off,
              int64_t{17},
              _x_th_3
            );
          } else {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
              op,
              "f32",
              int64_t{30},
              loc_map,
              vmap,
              fr,
              data_map,
              _x_th_1
            );
            return xa_be_a64_emit_store_off(
              al_sym("s"),
              int64_t{30},
              int64_t{31},
              off,
              int64_t{17},
              _x_th_2
            );
          }
        } else {
          const auto wk = [&]() -> AlVal {
            if (!al_truthy(apple_p)) {
              return al_sym("x");
            } else if (sz == int64_t{1}) {
              return al_sym("b");
            } else if (sz == int64_t{4}) {
              return al_sym("w");
            } else {
              return al_sym("x");
            }
          }();
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          return xa_be_a64_emit_store_off(wk, int64_t{16}, int64_t{31}, off, int64_t{17}, _x_th_2);
        }
      }();
      return xa_be_a64_emit_ext_stack_args_loop(
        al_tail(cls_list),
        cargs,
        arg_tys,
        apple_p,
        nfixed,
        loc_map,
        vmap,
        fr,
        data_map,
        st1
      );
    }
  }
}

/// Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads.
[[nodiscard]] AlVal xa_be_a64_ext_reg_pairs_loop(auto cls_list, auto cargs, auto vmap, auto loc_map, auto reg_pairs, auto imm_regs) {
  if (al_is_null(cls_list)) {
    return al_cons(al_reverse(reg_pairs), al_reverse(imm_regs));
  } else {
    const auto e = al_head(cls_list);
    const auto idx = al_nth(int64_t{0}, e);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    if (al_equal(cls, "gpr") || al_equal(cls, "fpr")) {
      const auto op = al_nth(idx, cargs);
      const auto tag = xa_air_v_op_tag(op);
      const auto dst_reg = al_if(al_equal(cls, "fpr"), [&]() { return al_nth(slot, sexp("d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7")); }, [&]() { return al_nth(slot, sexp("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7")); });
      if (al_eq(tag, al_sym("var"))) {
        const auto loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_a64_ext_reg_pairs_loop(
          al_tail(cls_list),
          cargs,
          vmap,
          loc_map,
          al_cons(al_cons(dst_reg, loc0), reg_pairs),
          imm_regs
        );
      } else {
        return xa_be_a64_ext_reg_pairs_loop(
          al_tail(cls_list),
          cargs,
          vmap,
          loc_map,
          reg_pairs,
          al_cons(al_cons(dst_reg, op), imm_regs)
        );
      }
    } else {
      return xa_be_a64_ext_reg_pairs_loop(
        al_tail(cls_list),
        cargs,
        vmap,
        loc_map,
        reg_pairs,
        imm_regs
      );
    }
  }
}

/// Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy.
[[nodiscard]] AlVal xa_be_a64_emit_ext_reg_args(auto cls_list, auto cargs, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto pr = xa_be_a64_ext_reg_pairs_loop(cls_list, cargs, vmap, loc_map, nullptr, nullptr);
  const auto reg_pairs = al_head(pr);
  const auto imm_regs = al_tail(pr);
  const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("A64 call.ext parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
  }
}

/// Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
/// Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
[[nodiscard]] AlVal xa_be_a64_emit_call_ext(auto raw_p, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto cmod_c, auto tgt_desc, auto st) {
  const auto c_name = xa_air_v_callee_name(args);
  const auto nfixed = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  const auto cargs = al_tail(al_tail(args));
  const auto argc = xa_list_len(cargs);
  const auto apple_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_apple_p(tgt_desc); });
  const auto ffi = al_if(al_is_null(cmod_c), [&]() { return nullptr; }, [&]() { return xa_cmod_ffi(cmod_c); });
  const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
  const auto ext_ps0 = al_if(al_truthy(raw_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_find_extern_params(c_name, exts); });
  const auto ext_ps = al_if(((!al_is_null(ext_ps0)) && (xa_list_len(ext_ps0) == argc)), [&]() { return ext_ps0; }, [&]() { return nullptr; });
  const auto arg_tys = xa_be_a64_ext_arg_tys_loop(cargs, ext_ps, valtbl, nullptr);
  const auto cls_list = xa_be_a64_classify_args(arg_tys, tgt_desc, nfixed);
  const auto raw_spill = xa_be_a64_stack_arg_bytes_loop(cls_list, apple_p, int64_t{0});
  const auto spill_bytes = al_if((raw_spill > int64_t{0}), [&]() { return xa_be_a64_align_up(raw_spill, int64_t{16}); }, [&]() { return int64_t{0}; });
  const auto fp_seg_bytes = (al_truthy(raw_p) ? int64_t{0} : int64_t{16});
  const auto total_frame = al_fx_add(spill_bytes, fp_seg_bytes);
  const auto st1 = [&]() -> AlVal {
    if (total_frame > int64_t{0}) {
      return xa_be_a64_emit_add_off(
        int64_t{31},
        int64_t{31},
        al_fx_sub(int64_t{0}, total_frame),
        int64_t{17},
        st
      );
    } else {
      return st;
    }
  }();
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(raw_p)) {
      return st1;
    } else if (spill_bytes <= int64_t{504}) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("ldr-x"), int64_t{16}, int64_t{17}, int64_t{424}),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
        al_list(
          al_sym("stp-off"),
          int64_t{16},
          int64_t{29},
          int64_t{31},
          al_div(spill_bytes, int64_t{8})
        ),
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_sp_addr(int64_t{16}, spill_bytes, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{424}),
        _x_th_5
      );
      return xa_be_a64_emit(
        al_list(al_sym("stp-off"), int64_t{27}, int64_t{26}, int64_t{17}, int64_t{48}),
        _x_th_6
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{70056},
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{31},
        spill_bytes,
        int64_t{17},
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{29},
        int64_t{31},
        al_fx_add(spill_bytes, int64_t{8}),
        int64_t{17},
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_sp_addr(int64_t{16}, spill_bytes, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
        al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
        _x_th_5
      );
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{424}),
        _x_th_6
      );
      return xa_be_a64_emit(
        al_list(al_sym("stp-off"), int64_t{27}, int64_t{26}, int64_t{17}, int64_t{48}),
        _x_th_7
      );
    }
  }();
  const auto st3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_ext_stack_args_loop(
      cls_list,
      cargs,
      arg_tys,
      apple_p,
      nfixed,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_ext_reg_args(cls_list, cargs, loc_map, vmap, fr, data_map, _x_th_2);
    return xa_be_a64_emit(al_list(al_sym("bl"), c_name), _x_th_3);
  }();
  const auto st4 = [&]() -> AlVal {
    if (al_truthy(raw_p)) {
      return st3;
    } else if (spill_bytes <= int64_t{32760}) {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("ldp-off"), int64_t{27}, int64_t{26}, int64_t{17}, int64_t{48}),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, spill_bytes), _x_th_3);
      return xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{424}),
        _x_th_4
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("add-i12"), int64_t{17}, int64_t{28}, int64_t{17}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("ldp-off"), int64_t{27}, int64_t{26}, int64_t{17}, int64_t{48}),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{31},
        spill_bytes,
        int64_t{17},
        _x_th_3
      );
      return xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{70056},
        int64_t{17},
        _x_th_4
      );
    }
  }();
  const auto st5 = al_if((total_frame > int64_t{0}), [&]() { return xa_be_a64_emit_add_off(int64_t{31}, int64_t{31}, total_frame, int64_t{17}, st4); }, [&]() { return st4; });
  if (al_is_null(dsts)) {
    return st5;
  } else {
    const auto d0 = al_head(dsts);
    const auto dty = xa_air_v_dst_type(d0);
    const auto xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
    if (al_equal(dty, "f64") || al_equal(dty, "f32")) {
      return xa_be_a64_store_fpr(xloc, int64_t{0}, fr, st5);
    } else {
      return xa_be_a64_store_gpr(xloc, int64_t{0}, st5);
    }
  }
}

/// Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects.
[[nodiscard]] AlVal xa_be_a64_emit_scrub_list(auto locs, auto fr, auto st) {
  if (al_is_null(locs)) {
    return st;
  } else {
    const auto xloc = xa_be_a64_resolve_loc(al_head(locs), fr);
    return xa_be_a64_emit_scrub_list(
      al_tail(locs),
      fr,
      xa_be_a64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, st)
    );
  }
}

/// Look up the GC locations scheduled for scrubbing at an arena-exit instruction position.
[[nodiscard]] AlVal xa_be_a64_find_scrub_locs(auto ae_pos, auto plan) {
  if (al_is_null(plan)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(plan)) == ae_pos) {
    return al_nth(int64_t{1}, al_head(plan));
  } else {
    return xa_be_a64_find_scrub_locs(ae_pos, al_tail(plan));
  }
}

/// Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations.
[[nodiscard]] AlVal xa_be_a64_move_stage_to_dsts(auto dsts, auto idx, auto argc, auto fr, auto loc_map, auto vmap, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto d = al_head(dsts);
    const auto xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr);
    const auto st1 = [&]() -> AlVal {
      if (idx < argc) {
        return xa_be_a64_mov_xloc(
          xloc,
          al_cons(al_sym("mem"), xa_be_a64_stage_slot_off(fr, idx)),
          fr,
          st
        );
      } else {
        return xa_be_a64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, st);
      }
    }();
    return xa_be_a64_move_stage_to_dsts(
      al_tail(dsts),
      al_fx_add(idx, int64_t{1}),
      argc,
      fr,
      loc_map,
      vmap,
      st1
    );
  }
}

/// Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi).
[[nodiscard]] AlVal xa_be_a64_emit_arena_exit(auto dsts, auto args, auto ipos, auto ra_res, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto nd = xa_list_len(dsts);
  const auto slocs = xa_be_a64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res));
  if (nd <= int64_t{1}) {
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(args)) {
        return xa_be_a64_load_op_gpr(
          al_head(args),
          int64_t{0},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          st
        );
      } else {
        return xa_be_a64_emit(al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}), st);
      }
    }();
    const auto st2 = xa_be_a64_emit_scrub_list(slocs, fr, st1);
    const auto st3 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_arena_exit"), st2);
    if (nd == int64_t{1}) {
      return xa_be_a64_store_gpr(
        xa_be_a64_vreg_loc(xa_air_v_dst_name(al_head(dsts)), loc_map, vmap, fr),
        int64_t{0},
        st3
      );
    } else {
      return st3;
    }
  } else {
    const auto argc = xa_list_len(args);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_stage_args_loop(
      args,
      int64_t{0},
      xa_be_a64_fr_stage_start(fr),
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_scrub_list(slocs, fr, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_arena_exit_mv"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_move_stage_to_dsts(dsts, int64_t{0}, argc, fr, loc_map, vmap, _x_th_4);
    return xa_be_a64_scrub_stage_slots(argc, fr, _x_th_5);
  }
}

/// Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
/// thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
[[nodiscard]] AlVal xa_be_a64_emit_catch_enter(auto args, auto blk_lbl_map, auto bmap, auto st) {
  const auto bref = al_head(args);
  const auto hbid = al_get(bmap, xa_air_v_op_arg1(bref));
  const auto hlbl = xa_be_a64_block_label(blk_lbl_map, hbid);
  const auto lz_r = xa_be_a64_new_lbl(".Lctz_", st);
  const auto lzer = al_head(lz_r);
  const auto lp_r = xa_be_a64_new_lbl(".Lctp_", al_tail(lz_r));
  const auto lpush = al_head(lp_r);
  const auto le_r = xa_be_a64_new_lbl(".Lcte_", al_tail(lp_r));
  const auto lerr = al_head(le_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(le_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{1}, int64_t{28}, int64_t{208}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{1}, lzer), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{32}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_add_off(int64_t{0}, int64_t{28}, int64_t{63392}, int64_t{17}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{2}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", lerr), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_cold(al_list(al_sym("lbl"), lerr), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit_cold(al_list(al_sym("bl"), "rt_err_catch_depth"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_cold(al_list(al_sym("brk"), int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("b"), lpush), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("lbl"), lzer), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit_add_off(int64_t{2}, int64_t{28}, int64_t{8704}, int64_t{17}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("lbl"), lpush), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(
    al_list(al_sym("stp-off"), int64_t{1}, int64_t{29}, int64_t{2}, int64_t{0}),
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{31}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, hlbl), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit(
    al_list(al_sym("stp-off"), int64_t{0}, int64_t{16}, int64_t{2}, int64_t{2}),
    _x_th_17
  );
  return xa_be_a64_emit(
    al_list(al_sym("str-x"), int64_t{2}, int64_t{28}, int64_t{208}),
    _x_th_18
  );
}

/// Scalar FP & Conversions
/// Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
[[nodiscard]] AlVal xa_be_a64_emit_fpr_binop(auto ff_op, auto dst_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st, auto ety, auto f32_p) {
  const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
  const auto a_xloc = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto b_xloc = al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto ax = al_if(al_is_null(a_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_op_fpr_id(a_xloc); });
  const auto bx = al_if(al_is_null(b_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_op_fpr_id(b_xloc); });
  const auto r_d = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
  const auto same_ab = ((ax >= int64_t{0}) &&
    (bx >= int64_t{0}) &&
    (ax == bx) &&
    al_eq(xa_air_v_op_tag(op_a), al_sym("var")));
  const auto ra = [&]() -> AlVal {
    if ((ax >= int64_t{0}) && (!al_truthy(f32_p))) {
      return ax;
    } else if (r_d == int64_t{30}) {
      return int64_t{31};
    } else {
      return int64_t{30};
    }
  }();
  const auto s0 = al_if(((ax >= int64_t{0}) && (!al_truthy(f32_p))), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, st); });
  const auto rb = [&]() -> AlVal {
    if (al_truthy(same_ab)) {
      return ra;
    } else if ((bx >= int64_t{0}) && (!al_truthy(f32_p))) {
      return bx;
    } else {
      if (ra == int64_t{31}) {
        return int64_t{30};
      } else {
        return int64_t{31};
      }
    }
  }();
  const auto s1 = al_if((al_truthy(same_ab) || ((bx >= int64_t{0}) && (!al_truthy(f32_p)))), [&]() { return s0; }, [&]() { return xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s0); });
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(f32_p)) {
      const auto s1a = xa_be_a64_emit(al_list(al_sym("fcvt-ds"), ra, ra), s1);
      const auto s1b = al_if(al_truthy(same_ab), [&]() { return s1a; }, [&]() { return xa_be_a64_emit(al_list(al_sym("fcvt-ds"), rb, rb), s1a); });
      [[maybe_unused]] const auto _x_th_1 = s1b;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(ff_op, r_d, ra, rb), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("fcvt-sd"), r_d, r_d), _x_th_2);
    } else {
      return xa_be_a64_emit(al_list(ff_op, r_d, ra, rb), s1);
    }
  }();
  return xa_be_a64_store_fpr(dst_xloc, r_d, fr, s2);
}

/// Find the allocated FPR of an AIR operand, or report that it needs materialization.
[[nodiscard]] AlVal xa_be_a64_op_fpr_reg(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
  } else {
    return int64_t{-1};
  }
}

/// Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
/// missing inputs and borrow a third register only when all inputs and the result lack registers.
[[nodiscard]] AlVal xa_be_a64_emit_fma_op(auto sub_p, auto dst_xloc, auto d0_ty, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto f32_p = al_equal(al_str(d0_ty), "f32");
  const auto ety = (al_truthy(f32_p) ? "f32" : "f64");
  const auto opc = [&]() -> AlVal {
    if (al_truthy(sub_p) && al_truthy(f32_p)) {
      return al_sym("fmsub-s");
    } else if (al_truthy(sub_p)) {
      return al_sym("fmsub-d");
    } else if (al_truthy(f32_p)) {
      return al_sym("fmadd-s");
    } else {
      return al_sym("fmadd-d");
    }
  }();
  const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
  const auto ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
  const auto bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
  const auto cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr);
  const auto r_d = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
  const auto ra = al_if((ax >= int64_t{0}), [&]() { return ax; }, [&]() { return int64_t{30}; });
  const auto rb = [&]() -> AlVal {
    if (bx >= int64_t{0}) {
      return bx;
    } else if (ax < int64_t{0}) {
      return int64_t{31};
    } else {
      return int64_t{30};
    }
  }();
  const auto borrow_p = ((cx < int64_t{0}) && (ax < int64_t{0}) && (bx < int64_t{0}) && (dx < int64_t{0}));
  const auto rc = [&]() -> AlVal {
    if (cx >= int64_t{0}) {
      return cx;
    } else if ((ax >= int64_t{0}) && (bx >= int64_t{0})) {
      return int64_t{30};
    } else if ((ax >= int64_t{0}) || (bx >= int64_t{0})) {
      return int64_t{31};
    } else if (al_truthy(borrow_p)) {
      return xa_be_a64_pick_fpr_temp(sexp(int64_t{30}, int64_t{31}));
    } else {
      return dx;
    }
  }();
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  const auto s0 = al_if(al_truthy(borrow_p), [&]() { return xa_be_a64_fpr_save_st(fr, int64_t{29}, tmp1, rc, st); }, [&]() { return st; });
  const auto s1 = al_if((ax < int64_t{0}), [&]() { return xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0); }, [&]() { return s0; });
  const auto s2 = al_if((bx < int64_t{0}), [&]() { return xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1); }, [&]() { return s1; });
  const auto s3 = al_if((cx < int64_t{0}), [&]() { return xa_be_a64_load_op_fpr_typed(op_c, ety, rc, loc_map, vmap, fr, data_map, s2); }, [&]() { return s2; });
  const auto s4 = xa_be_a64_emit(al_list(opc, r_d, ra, rb, rc), s3);
  const auto s5 = al_if(al_truthy(borrow_p), [&]() { return xa_be_a64_fpr_rest_st(fr, rc, int64_t{29}, tmp1, s4); }, [&]() { return s4; });
  return xa_be_a64_store_fpr(dst_xloc, r_d, fr, s5);
}

/// Feed allocated operands directly to FMADD (`a * b + c`).
[[nodiscard]] AlVal xa_be_a64_emit_fma(auto dst_xloc, auto d0_ty, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_a64_emit_fma_op(
    nullptr,
    dst_xloc,
    d0_ty,
    op_a,
    op_b,
    op_c,
    loc_map,
    vmap,
    fr,
    data_map,
    st
  );
}

/// Convert directly from an allocated FP source, materializing only spilled or immediate operands.
[[nodiscard]] AlVal xa_be_a64_emit_fcvt(auto opc, auto ety, auto dst, auto op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_a64_op_fpr_id(dst);
  const auto rd = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
  const auto sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
  const auto rs = al_if((sx >= int64_t{0}), [&]() { return sx; }, [&]() { return rd; });
  const auto s0 = al_if((sx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr_typed(op, ety, rs, loc_map, vmap, fr, data_map, st); });
  return xa_be_a64_store_fpr(dst, rd, fr, xa_be_a64_emit(al_list(opc, rd, rs), s0));
}

/// Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload.
// local
[[nodiscard]] AlVal xa_be_a64_emit_f16_widen(auto dst, auto op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_a64_op_fpr_id(dst);
  const auto rd = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
  const auto sx = xa_be_a64_op_gpr_reg(op, loc_map, vmap, fr);
  const auto rs = al_if((sx >= int64_t{0}), [&]() { return sx; }, [&]() { return int64_t{16}; });
  const auto s0 = al_if((sx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(op, rs, loc_map, vmap, fr, nullptr, data_map, st); });
  [[maybe_unused]] const auto _x_th_1 = s0;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-sx"), rd, rs), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("fcvt-sh"), rd, rd), _x_th_2);
  return xa_be_a64_store_fpr(dst, rd, fr, _x_th_3);
}

/// Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN.
// local
[[nodiscard]] AlVal xa_be_a64_emit_f16_narrow(auto dst, auto op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_a64_op_gpr_id(dst);
  const auto rd = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{16}; });
  const auto rc = ((rd == int64_t{17}) ? int64_t{16} : int64_t{17});
  const auto sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
  const auto rs = al_if((sx >= int64_t{0}), [&]() { return sx; }, [&]() { return int64_t{30}; });
  const auto s0 = al_if((sx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr_typed(op, "f32", rs, loc_map, vmap, fr, data_map, st); });
  [[maybe_unused]] const auto _x_th_1 = s0;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcmp-s"), rs, rs), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("fcvt-hs"), int64_t{30}, rs), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("v-umov-h"), rd, int64_t{30}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("movz"), rc, int64_t{32256}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("csel"), rd, rc, rd, "vs"), _x_th_5);
  return xa_be_a64_store_gpr(dst, rd, _x_th_6);
}

/// Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate.
[[nodiscard]] AlVal xa_be_a64_emit_fcmp_flags(auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_pred = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
  const auto pred0 = al_if(al_truthy(has_pred), [&]() { return al_string_downcase(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "eq"; });
  const auto pred = [&]() -> AlVal {
    if (al_equal(pred0, "==")) {
      return "eq";
    } else if (al_equal(pred0, "!=")) {
      return "une";
    } else if (al_equal(pred0, "<")) {
      return "olt";
    } else if (al_equal(pred0, "<=")) {
      return "ole";
    } else if (al_equal(pred0, ">")) {
      return "ogt";
    } else if (al_equal(pred0, ">=")) {
      return "oge";
    } else {
      return pred0;
    }
  }();
  const auto rem = al_if(al_truthy(has_pred), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_a = al_nth(int64_t{0}, rem);
  const auto op_b = al_nth(int64_t{1}, rem);
  const auto f32_p = al_or(
    xa_air_v_type_is_p(xa_air_v_op_type(op_a, valtbl), "f32"),
    [&]() -> AlVal {
      return xa_air_v_type_is_p(xa_air_v_op_type(op_b, valtbl), "f32");
    }
  );
  const auto ax = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto bx = al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto la = al_if(((ax >= int64_t{0}) && (!al_truthy(f32_p))), [&]() { return ax; }, [&]() { return int64_t{30}; });
  const auto rb = al_if(((bx >= int64_t{0}) && (!al_truthy(f32_p))), [&]() { return bx; }, [&]() { return int64_t{31}; });
  const auto s0 = [&]() -> AlVal {
    if (la == int64_t{30}) {
      return xa_be_a64_load_op_fpr_typed(
        op_a,
        (al_truthy(f32_p) ? "f32" : "f64"),
        int64_t{30},
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      return st;
    }
  }();
  const auto s0b = al_if(al_truthy(f32_p), [&]() { return xa_be_a64_emit(al_list(al_sym("fcvt-ds"), int64_t{30}, int64_t{30}), s0); }, [&]() { return s0; });
  const auto s1 = [&]() -> AlVal {
    if (rb == int64_t{31}) {
      return xa_be_a64_load_op_fpr_typed(
        op_b,
        (al_truthy(f32_p) ? "f32" : "f64"),
        int64_t{31},
        loc_map,
        vmap,
        fr,
        data_map,
        s0b
      );
    } else {
      return s0b;
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(f32_p), [&]() { return xa_be_a64_emit(al_list(al_sym("fcvt-ds"), int64_t{31}, int64_t{31}), s1); }, [&]() { return s1; });
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), la, rb), _x_th_1);
  return al_cons(pred, _x_th_2);
}

/// Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`).
[[nodiscard]] AlVal xa_be_a64_fcmp_single_cc(auto pred) {
  if (al_equal(pred, "oeq") || al_equal(pred, "eq")) {
    return "eq";
  } else if (al_equal(pred, "une") || al_equal(pred, "ne")) {
    return "ne";
  } else if (al_equal(pred, "olt") || al_equal(pred, "lt")) {
    return "mi";
  } else if (al_equal(pred, "ole") || al_equal(pred, "le")) {
    return "ls";
  } else if (al_equal(pred, "ogt") || al_equal(pred, "gt")) {
    return "gt";
  } else if (al_equal(pred, "oge") || al_equal(pred, "ge")) {
    return "ge";
  } else if (al_equal(pred, "ult")) {
    return "lt";
  } else if (al_equal(pred, "ule")) {
    return "le";
  } else if (al_equal(pred, "ugt")) {
    return "hi";
  } else if (al_equal(pred, "uge")) {
    return "pl";
  } else if (al_equal(pred, "ord")) {
    return "vc";
  } else if (al_equal(pred, "uno")) {
    return "vs";
  } else {
    return nullptr;
  }
}

/// Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`).
[[nodiscard]] AlVal xa_be_a64_emit_fcmp(auto dst_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto res = xa_be_a64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st);
  const auto pred = al_head(res);
  const auto s0 = al_tail(res);
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto cc1 = xa_be_a64_fcmp_single_cc(pred);
  const auto s1 = [&]() -> AlVal {
    if (!al_is_null(cc1)) {
      return xa_be_a64_emit(al_list(al_sym("cset"), r_d, cc1), s0);
    } else if (al_equal(pred, "ueq")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cset"), int64_t{17}, "eq"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cset"), r_d, "vs"), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("orr-r"), r_d, r_d, int64_t{17}), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cset"), int64_t{17}, "mi"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cset"), r_d, "gt"), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("orr-r"), r_d, r_d, int64_t{17}), _x_th_3);
    }
  }();
  return xa_be_a64_store_gpr(dst_xloc, r_d, s1);
}

/// Parse leading decimal digits from `s` starting at `i` until `.` or end of string.
// local
[[nodiscard]] AlVal xa_be_a64_parse_major_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_be_a64_parse_major_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
      );
    } else {
      return acc;
    }
  }
}

/// Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17).
[[nodiscard]] AlVal xa_be_a64_minos_major(auto v) {
  if (al_is_null(v)) {
    return int64_t{17};
  } else if (al_is_int(v)) {
    if (v > int64_t{0}) {
      return al_shr(v, int64_t{16});
    } else {
      return int64_t{17};
    }
  } else if (al_is_str(v) && (al_len(v) > int64_t{0})) {
    return xa_be_a64_parse_major_loop(v, int64_t{0}, al_len(v), int64_t{0});
  } else {
    return int64_t{17};
  }
}

/// Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged.
[[nodiscard]] AlVal xa_be_a64_mt_opts_with_lse(auto mo, auto lse_mode) {
  if (al_is_null(lse_mode)) {
    return mo;
  } else {
    const auto strict_c = al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{7}, mo); }, [&]() { return nullptr; });
    const auto dp_mode = al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{8}, mo); }, [&]() { return nullptr; });
    const auto base = al_list(
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{0}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{1}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{2}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{3}, mo); }, [&]() { return ""; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{4}, mo); }, [&]() { return int64_t{0}; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{5}, mo); }, [&]() { return int64_t{0}; }),
      (al_eq(lse_mode, al_sym("off")) ? al_sym("off") : al_sym("on"))
    );
    if (!al_is_null(dp_mode)) {
      return xa_append_fast(base, al_list(strict_c, dp_mode));
    } else if (al_is_null(strict_c)) {
      return base;
    } else {
      return xa_append_fast(base, al_list(strict_c));
    }
  }
}

/// Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`.
[[nodiscard]] AlVal xa_be_a64_mt_opts_with_dotprod(auto mo, auto dp_mode) {
  if (al_is_null(dp_mode)) {
    return mo;
  } else {
    return al_list(
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{0}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{1}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{2}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{3}, mo); }, [&]() { return ""; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{4}, mo); }, [&]() { return int64_t{0}; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{5}, mo); }, [&]() { return int64_t{0}; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{6}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{7}, mo); }, [&]() { return nullptr; }),
      (al_eq(dp_mode, al_sym("off")) ? al_sym("off") : al_sym("on"))
    );
  }
}

/// Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil.
[[nodiscard]] AlVal xa_be_a64_cmod_with_dotprod(auto cmod, auto dp_mode) {
  if (al_is_null(dp_mode) || al_is_null(cmod)) {
    return cmod;
  } else {
    const auto cf = xa_cmod_cflags(cmod);
    const auto mo1 = xa_be_a64_mt_opts_with_dotprod(xa_cmod_mt_opts(cmod), dp_mode);
    return xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1));
  }
}

/// Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil.
[[nodiscard]] AlVal xa_be_a64_cmod_with_lse(auto cmod, auto lse_mode) {
  if (al_is_null(lse_mode) || al_is_null(cmod)) {
    return cmod;
  } else {
    const auto cf = xa_cmod_cflags(cmod);
    const auto mo1 = xa_be_a64_mt_opts_with_lse(xa_cmod_mt_opts(cmod), lse_mode);
    return xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1));
  }
}

/// Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
/// Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
[[nodiscard]] AlVal xa_be_a64_use_lse_p(auto cmod) {
  if (al_is_null(cmod)) {
    return nullptr;
  } else {
    const auto mo = xa_cmod_mt_opts(cmod);
    const auto mode = al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{6}, mo); }, [&]() { return nullptr; });
    if (al_eq(mode, al_sym("off"))) {
      return nullptr;
    } else if (!al_is_null(mode)) {
      return true;
    } else {
      const auto td = xa_cmod_target_desc(cmod);
      if (al_is_null(td)) {
        return nullptr;
      } else {
        const auto os = xa_tgt_os(td);
        if (al_equal(os, "darwin") || al_equal(os, "ios-sim")) {
          return true;
        } else if (al_equal(os, "ios")) {
          return (xa_be_a64_minos_major(al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{4}, mo); }, [&]() { return nullptr; })) >= int64_t{16});
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
/// last flag wins, else `nil`.
[[nodiscard]] AlVal xa_be_a64_cli_lse_after_dd_p(auto argv, auto seen_dd, auto mode) {
  if (!al_is_pair(argv)) {
    return mode;
  } else {
    const auto a = al_head(argv);
    const auto rest = al_tail(argv);
    if (!al_truthy(seen_dd)) {
      return xa_be_a64_cli_lse_after_dd_p(rest, al_equal(a, "--"), mode);
    } else if (al_equal(a, "--a64-lse")) {
      return xa_be_a64_cli_lse_after_dd_p(rest, true, al_sym("on"));
    } else if (al_equal(a, "--no-a64-lse")) {
      return xa_be_a64_cli_lse_after_dd_p(rest, true, al_sym("off"));
    } else if (al_truthy(xa_ffi_cli_obj_val_flag_p(a))) {
      if (al_is_pair(rest)) {
        return xa_be_a64_cli_lse_after_dd_p(al_tail(rest), true, mode);
      } else {
        return mode;
      }
    } else {
      return xa_be_a64_cli_lse_after_dd_p(rest, true, mode);
    }
  }
}

/// Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv.
// effects: (!io !try)
[[nodiscard]] AlVal xa_be_a64_cli_lse_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_be_a64_cli_lse_after_dd_p(al_tail(al_at_c<1>(r)), nullptr, nullptr);
  } else {
    return nullptr;
  }
}

/// Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags.
// local
[[nodiscard]] AlVal xa_be_a64_cli_dp_after_dd_p(auto argv, auto seen_dd, auto mode) {
  if (!al_is_pair(argv)) {
    return mode;
  } else {
    const auto a = al_head(argv);
    const auto rest = al_tail(argv);
    if (!al_truthy(seen_dd)) {
      return xa_be_a64_cli_dp_after_dd_p(rest, al_equal(a, "--"), mode);
    } else if (al_equal(a, "--a64-dotprod")) {
      return xa_be_a64_cli_dp_after_dd_p(rest, true, al_sym("on"));
    } else if (al_equal(a, "--no-a64-dotprod")) {
      return xa_be_a64_cli_dp_after_dd_p(rest, true, al_sym("off"));
    } else if (al_truthy(xa_ffi_cli_obj_val_flag_p(a))) {
      if (al_is_pair(rest)) {
        return xa_be_a64_cli_dp_after_dd_p(al_tail(rest), true, mode);
      } else {
        return mode;
      }
    } else {
      return xa_be_a64_cli_dp_after_dd_p(rest, true, mode);
    }
  }
}

/// Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv.
// effects: (!io !try)
[[nodiscard]] AlVal xa_be_a64_cli_dotprod_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_be_a64_cli_dp_after_dd_p(al_tail(al_at_c<1>(r)), nullptr, nullptr);
  } else {
    return nullptr;
  }
}

/// Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
/// target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
[[nodiscard]] AlVal xa_be_a64_use_dotprod_p(auto cmod) {
  if (al_is_null(cmod)) {
    return nullptr;
  } else {
    const auto mo = xa_cmod_mt_opts(cmod);
    const auto mode = al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{8}, mo); }, [&]() { return nullptr; });
    return ((!al_is_null(mode)) && (!(al_eq(mode, al_sym("off")))));
  }
}

/// Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`.
// local
[[nodiscard]] AlVal xa_be_a64_lse_op(auto kind, auto mty) {
  if (al_equal(kind, "cas")) {
    if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
      return al_sym("casal-b");
    } else if (al_equal(mty, "i16")) {
      return al_sym("casal-h");
    } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
      return al_sym("casal-w");
    } else {
      return al_sym("casal-x");
    }
  } else if (al_equal(kind, "xadd")) {
    if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
      return al_sym("ldaddal-b");
    } else if (al_equal(mty, "i16")) {
      return al_sym("ldaddal-h");
    } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
      return al_sym("ldaddal-w");
    } else {
      return al_sym("ldaddal-x");
    }
  } else {
    if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
      return al_sym("swpal-b");
    } else if (al_equal(mty, "i16")) {
      return al_sym("swpal-h");
    } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
      return al_sym("swpal-w");
    } else {
      return al_sym("swpal-x");
    }
  }
}

/// Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`).
// local
[[nodiscard]] AlVal xa_be_a64_emit_atomic_lse(auto kind, auto mty, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto op_base = al_nth(int64_t{0}, args);
  const auto op_off = al_nth(int64_t{1}, args);
  const auto is_cas = al_equal(kind, "cas");
  const auto op_old = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  const auto op_val = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return al_nth(int64_t{2}, args); });
  const auto d0_xloc = al_if(al_is_pair(dsts), [&]() { return xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{0}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto d1_xloc = al_if((al_truthy(is_cas) && (xa_list_len(dsts) >= int64_t{2})), [&]() { return xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto og = al_if(al_eq(xa_air_v_op_tag(op_off), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto oldg = al_if((al_truthy(is_cas) && al_eq(xa_air_v_op_tag(op_old), al_sym("var"))), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto vg = al_if(al_eq(xa_air_v_op_tag(op_val), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto f0 = al_if((bg >= int64_t{0}), [&]() { return al_list(bg); }, [&]() { return nullptr; });
  const auto f1 = al_if((og >= int64_t{0}), [&]() { return al_cons(og, f0); }, [&]() { return f0; });
  const auto f2 = al_if((oldg >= int64_t{0}), [&]() { return al_cons(oldg, f1); }, [&]() { return f1; });
  const auto forb_in = al_if((vg >= int64_t{0}), [&]() { return al_cons(vg, f2); }, [&]() { return f2; });
  const auto t0 = xa_be_a64_pick_gpr_temp(forb_in);
  const auto t1 = xa_be_a64_pick_gpr_temp(al_cons(t0, forb_in));
  const auto t2 = xa_be_a64_pick_gpr_temp(al_cons(t1, al_cons(t0, forb_in)));
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  const auto tmp2 = xa_be_a64_fr_tmp2(fr);
  const auto tmp3 = xa_be_a64_fr_tmp3(fr);
  const auto lse_op = xa_be_a64_lse_op(kind, mty);
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(al_sym("x"), t1, int64_t{29}, tmp1, int64_t{17}, _x_th_2);
    return xa_be_a64_emit_store_off(al_sym("x"), t2, int64_t{29}, tmp2, int64_t{17}, _x_th_3);
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_equal(mty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
        op_val,
        "f32",
        int64_t{30},
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("fmov-xs"), t0, int64_t{30}), _x_th_2);
    } else if (al_equal(mty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_val, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("fmov-xd"), t0, int64_t{30}), _x_th_2);
    } else {
      return xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, s0);
    }
  }();
  const auto s1b = [&]() -> AlVal {
    if (al_equal(mty, "b1")) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t0, int64_t{0}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("cset"), t0, "ne"), _x_th_2);
    } else {
      return s1;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      const auto st_o = [&]() -> AlVal {
        if (al_equal(mty, "f32")) {
          [[maybe_unused]] const auto _x_th_1 = s1b;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
            op_old,
            "f32",
            int64_t{30},
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_1
          );
          return xa_be_a64_emit(al_list(al_sym("fmov-xs"), t1, int64_t{30}), _x_th_2);
        } else if (al_equal(mty, "f64")) {
          [[maybe_unused]] const auto _x_th_1 = s1b;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_old, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("fmov-xd"), t1, int64_t{30}), _x_th_2);
        } else {
          return xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, nullptr, data_map, s1b);
        }
      }();
      if (al_equal(mty, "b1")) {
        [[maybe_unused]] const auto _x_th_1 = st_o;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t1, int64_t{0}), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("cset"), t1, "ne"), _x_th_2);
      } else if (al_equal(mty, "i8")) {
        return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{7}), st_o);
      } else if (al_equal(mty, "i16")) {
        return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{15}), st_o);
      } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
        return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{31}), st_o);
      } else {
        return st_o;
      }
    } else {
      return s1b;
    }
  }();
  const auto s3 = xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, s2);
  const auto s4 = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      [[maybe_unused]] const auto _x_th_1 = s3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{16}, t1), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(lse_op, int64_t{16}, t0, t2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, t1), _x_th_3);
      return xa_be_a64_emit(al_list(al_sym("cset"), int64_t{17}, "eq"), _x_th_4);
    } else {
      return xa_be_a64_emit(al_list(lse_op, t0, int64_t{16}, t2), s3);
    }
  }();
  const auto s5a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), t2, int64_t{16}), _x_th_1);
    return xa_be_a64_emit_store_off(al_sym("x"), t2, int64_t{29}, tmp3, int64_t{16}, _x_th_2);
  }();
  const auto s5b = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      [[maybe_unused]] const auto _x_th_1 = s5a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), t2, int64_t{17}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_2);
      return xa_be_a64_emit_store_off(al_sym("x"), t2, int64_t{29}, tmp0, int64_t{17}, _x_th_3);
    } else {
      return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, s5a);
    }
  }();
  const auto s5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s5b;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("x"), t1, int64_t{29}, tmp1, int64_t{17}, _x_th_1);
    return xa_be_a64_emit_load_off(al_sym("x"), t2, int64_t{29}, tmp2, int64_t{17}, _x_th_2);
  }();
  const auto s6 = [&]() -> AlVal {
    if (al_is_null(d0_xloc)) {
      return s5;
    } else {
      const auto sr = xa_be_a64_emit_load_off(al_sym("x"), int64_t{16}, int64_t{29}, tmp3, int64_t{17}, s5);
      if (al_equal(mty, "f32")) {
        [[maybe_unused]] const auto _x_th_1 = sr;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-sx"), int64_t{30}, int64_t{16}), _x_th_1);
        return xa_be_a64_store_fpr(d0_xloc, int64_t{30}, fr, _x_th_2);
      } else if (al_equal(mty, "f64")) {
        [[maybe_unused]] const auto _x_th_1 = sr;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-dx"), int64_t{30}, int64_t{16}), _x_th_1);
        return xa_be_a64_store_fpr(d0_xloc, int64_t{30}, fr, _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = sr;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(int64_t{16}, mty, (!(al_equal(mty, "b1"))), _x_th_1);
        return xa_be_a64_store_gpr(d0_xloc, int64_t{16}, _x_th_2);
      }
    }
  }();
  if (al_is_null(d1_xloc)) {
    return s6;
  } else {
    [[maybe_unused]] const auto _x_th_1 = s6;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{16},
      int64_t{29},
      tmp0,
      int64_t{17},
      _x_th_1
    );
    return xa_be_a64_store_gpr(d1_xloc, int64_t{16}, _x_th_2);
  }
}

/// Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr).
[[nodiscard]] AlVal xa_be_a64_emit_atomic(auto kind, auto mty, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_truthy(xa_be_a64_use_lse_p(al_nth(int64_t{2}, st)))) {
    return xa_be_a64_emit_atomic_lse(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st);
  } else {
    const auto op_base = al_nth(int64_t{0}, args);
    const auto op_off = al_nth(int64_t{1}, args);
    const auto is_cas = al_equal(kind, "cas");
    const auto is_xadd = al_equal(kind, "xadd");
    const auto op_old = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    const auto op_val = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return al_nth(int64_t{2}, args); });
    const auto d0_xloc = al_if(al_is_pair(dsts), [&]() { return xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{0}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
    const auto d1_xloc = al_if((al_truthy(is_cas) && (xa_list_len(dsts) >= int64_t{2})), [&]() { return xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
    const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto og = al_if(al_eq(xa_air_v_op_tag(op_off), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto oldg = al_if((al_truthy(is_cas) && al_eq(xa_air_v_op_tag(op_old), al_sym("var"))), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto vg = al_if(al_eq(xa_air_v_op_tag(op_val), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto f0 = al_if((bg >= int64_t{0}), [&]() { return al_list(bg); }, [&]() { return nullptr; });
    const auto f1 = al_if((og >= int64_t{0}), [&]() { return al_cons(og, f0); }, [&]() { return f0; });
    const auto f2 = al_if((oldg >= int64_t{0}), [&]() { return al_cons(oldg, f1); }, [&]() { return f1; });
    const auto forb_in = al_if((vg >= int64_t{0}), [&]() { return al_cons(vg, f2); }, [&]() { return f2; });
    const auto t0 = xa_be_a64_pick_gpr_temp(forb_in);
    const auto t1 = xa_be_a64_pick_gpr_temp(al_cons(t0, forb_in));
    const auto t2 = xa_be_a64_pick_gpr_temp(al_cons(t1, al_cons(t0, forb_in)));
    const auto t3 = xa_be_a64_pick_gpr_temp(al_cons(t2, al_cons(t1, al_cons(t0, forb_in))));
    const auto tmp0 = xa_be_a64_fr_tmp0(fr);
    const auto tmp1 = xa_be_a64_fr_tmp1(fr);
    const auto tmp2 = xa_be_a64_fr_tmp2(fr);
    const auto tmp3 = xa_be_a64_fr_tmp3(fr);
    const auto ldaxr_op = [&]() -> AlVal {
      if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
        return al_sym("ldaxr-b");
      } else if (al_equal(mty, "i16")) {
        return al_sym("ldaxr-h");
      } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
        return al_sym("ldaxr-w");
      } else {
        return al_sym("ldaxr-x");
      }
    }();
    const auto stlxr_op = [&]() -> AlVal {
      if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
        return al_sym("stlxr-b");
      } else if (al_equal(mty, "i16")) {
        return al_sym("stlxr-h");
      } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
        return al_sym("stlxr-w");
      } else {
        return al_sym("stlxr-x");
      }
    }();
    const auto lloop_r = xa_be_a64_new_lbl(".Latlp_", st);
    const auto lloop = al_head(lloop_r);
    const auto lfail_r = xa_be_a64_new_lbl(".Latfl_", al_tail(lloop_r));
    const auto lfail = al_head(lfail_r);
    const auto ldone_r = xa_be_a64_new_lbl(".Latdn_", al_tail(lfail_r));
    const auto ldone = al_head(ldone_r);
    const auto s0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("stp-pre"), t2, t3, int64_t{31}, int64_t{-2}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_2);
      return xa_be_a64_emit_store_off(al_sym("x"), t1, int64_t{29}, tmp1, int64_t{17}, _x_th_3);
    }();
    const auto s1 = [&]() -> AlVal {
      if (al_equal(mty, "f32")) {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
          op_val,
          "f32",
          int64_t{30},
          loc_map,
          vmap,
          fr,
          data_map,
          _x_th_1
        );
        return xa_be_a64_emit(al_list(al_sym("fmov-xs"), t0, int64_t{30}), _x_th_2);
      } else if (al_equal(mty, "f64")) {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_val, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("fmov-xd"), t0, int64_t{30}), _x_th_2);
      } else {
        return xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, s0);
      }
    }();
    const auto s1b = [&]() -> AlVal {
      if (al_equal(mty, "b1")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t0, int64_t{0}), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("cset"), t0, "ne"), _x_th_2);
      } else {
        return s1;
      }
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_truthy(is_cas)) {
        const auto st_o = [&]() -> AlVal {
          if (al_equal(mty, "f32")) {
            [[maybe_unused]] const auto _x_th_1 = s1b;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(
              op_old,
              "f32",
              int64_t{30},
              loc_map,
              vmap,
              fr,
              data_map,
              _x_th_1
            );
            return xa_be_a64_emit(al_list(al_sym("fmov-xs"), t1, int64_t{30}), _x_th_2);
          } else if (al_equal(mty, "f64")) {
            [[maybe_unused]] const auto _x_th_1 = s1b;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_old, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
            return xa_be_a64_emit(al_list(al_sym("fmov-xd"), t1, int64_t{30}), _x_th_2);
          } else {
            return xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, nullptr, data_map, s1b);
          }
        }();
        if (al_equal(mty, "b1")) {
          [[maybe_unused]] const auto _x_th_1 = st_o;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t1, int64_t{0}), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("cset"), t1, "ne"), _x_th_2);
        } else if (al_equal(mty, "i8")) {
          return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{7}), st_o);
        } else if (al_equal(mty, "i16")) {
          return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{15}), st_o);
        } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
          return xa_be_a64_emit(al_list(al_sym("and-bm"), t1, t1, int64_t{0}, int64_t{31}), st_o);
        } else {
          return st_o;
        }
      } else {
        return s1b;
      }
    }();
    const auto s3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("lbl"), lloop), _x_th_2);
      return xa_be_a64_emit(al_list(ldaxr_op, int64_t{16}, t2), _x_th_3);
    }();
    const auto s4 = [&]() -> AlVal {
      if (al_truthy(is_cas)) {
        [[maybe_unused]] const auto _x_th_1 = s3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, t1), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lfail), _x_th_2);
        return xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{17}, t0), _x_th_3);
      } else if (al_truthy(is_xadd)) {
        return xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{17}, int64_t{16}, t0), s3);
      } else {
        return xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{17}, t0), s3);
      }
    }();
    const auto s5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(stlxr_op, t3, int64_t{17}, t2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cbnz"), t3, lloop), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{17}, int64_t{1}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("b"), ldone), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("lbl"), lfail), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("clrex")), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("dmb-ish")), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("ldp-post"), t2, t3, int64_t{31}, int64_t{2}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("mov-rr"), t0, int64_t{16}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("mov-rr"), t1, int64_t{17}), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp3, int64_t{17}, _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_store_off(al_sym("x"), t1, int64_t{29}, tmp0, int64_t{17}, _x_th_15);
      return xa_be_a64_emit_load_off(al_sym("x"), t1, int64_t{29}, tmp1, int64_t{17}, _x_th_16);
    }();
    const auto s6 = [&]() -> AlVal {
      if (al_is_null(d0_xloc)) {
        return s5;
      } else {
        const auto sr = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = s5;
          return xa_be_a64_emit_load_off(
            al_sym("x"),
            int64_t{16},
            int64_t{29},
            tmp3,
            int64_t{17},
            _x_th_1
          );
        }();
        if (al_equal(mty, "f32")) {
          [[maybe_unused]] const auto _x_th_1 = sr;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-sx"), int64_t{30}, int64_t{16}), _x_th_1);
          return xa_be_a64_store_fpr(d0_xloc, int64_t{30}, fr, _x_th_2);
        } else if (al_equal(mty, "f64")) {
          [[maybe_unused]] const auto _x_th_1 = sr;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-dx"), int64_t{30}, int64_t{16}), _x_th_1);
          return xa_be_a64_store_fpr(d0_xloc, int64_t{30}, fr, _x_th_2);
        } else {
          [[maybe_unused]] const auto _x_th_1 = sr;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(int64_t{16}, mty, (!(al_equal(mty, "b1"))), _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, int64_t{16}, _x_th_2);
        }
      }
    }();
    if (al_is_null(d1_xloc)) {
      return s6;
    } else {
      [[maybe_unused]] const auto _x_th_1 = s6;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_1
      );
      return xa_be_a64_store_gpr(d1_xloc, int64_t{16}, _x_th_2);
    }
  }
}

/// SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
/// v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
/// most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
/// arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
/// instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
/// Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
[[nodiscard]] AlVal xa_be_a64_vec_info(auto vty) {
  if (al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec"))) {
    const auto ety = al_str(al_nth(int64_t{1}, vty));
    const auto lanes = al_nth(int64_t{2}, vty);
    const auto eb = xa_air_scalar_type_bytes(ety);
    return al_list(ety, lanes, eb, al_fx_mul(lanes, eb));
  } else {
    return al_list("f64", int64_t{2}, int64_t{8}, int64_t{16});
  }
}

/// NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
/// lanes are always 2D, whose second lane a narrower vector ignores).
[[nodiscard]] AlVal xa_be_a64_v_arr_of(auto vty) {
  const auto vi = xa_be_a64_vec_info(vty);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto q = (al_nth(int64_t{3}, vi) > int64_t{8});
  if (eb == int64_t{1}) {
    if (al_truthy(q)) {
      return al_sym("b16");
    } else {
      return al_sym("b8");
    }
  } else if (eb == int64_t{2}) {
    if (al_truthy(q)) {
      return al_sym("h8");
    } else {
      return al_sym("h4");
    }
  } else if (eb == int64_t{4}) {
    if (al_truthy(q)) {
      return al_sym("s4");
    } else {
      return al_sym("s2");
    }
  } else {
    return al_sym("d2");
  }
}

/// Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share).
[[nodiscard]] AlVal xa_be_a64_v_mem_wk(auto vty) {
  const auto tb = al_nth(int64_t{3}, xa_be_a64_vec_info(vty));
  if (tb <= int64_t{4}) {
    return al_sym("s");
  } else if (tb <= int64_t{8}) {
    return al_sym("d");
  } else {
    return al_sym("q");
  }
}

/// V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st).
[[nodiscard]] AlVal xa_be_a64_v_src(auto op, auto scratch, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto r = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
  if (r >= int64_t{0}) {
    return al_cons(r, st);
  } else {
    return al_cons(scratch, xa_be_a64_load_op_fpr(op, scratch, loc_map, vmap, fr, data_map, st));
  }
}

/// Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put).
[[nodiscard]] AlVal xa_be_a64_v_dst_reg(auto d0_xloc, auto scratch) {
  const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
  if (dx >= int64_t{0}) {
    return dx;
  } else {
    return scratch;
  }
}

/// Move a result computed in V register `reg` to its destination unless it already is that register.
[[nodiscard]] AlVal xa_be_a64_v_put(auto d0_xloc, auto reg, auto fr, auto st) {
  if (xa_be_a64_op_fpr_id(d0_xloc) == reg) {
    return st;
  } else {
    return xa_be_a64_store_fpr(d0_xloc, reg, fr, st);
  }
}

/// GPR id of an AIR operand when it is a GPR-resident variable, else -1.
[[nodiscard]] AlVal xa_be_a64_op_gpr_reg(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
  } else {
    return int64_t{-1};
  }
}

/// Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
/// for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
[[nodiscard]] AlVal xa_be_a64_v_addr(auto op_base, auto op_off, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto bg = xa_be_a64_op_gpr_reg(op_base, loc_map, vmap, fr);
  const auto og = xa_be_a64_op_gpr_reg(op_off, loc_map, vmap, fr);
  if ((bg >= int64_t{0}) && al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i"))) {
    return al_cons(al_list(bg, xa_air_v_op_arg1(op_off), nullptr), st);
  } else if ((bg >= int64_t{0}) && (og >= int64_t{0})) {
    return al_cons(al_list(bg, nullptr, og), st);
  } else {
    return al_cons(al_list(int64_t{16}, int64_t{0}, nullptr), xa_be_a64_emit_addr_add(int64_t{16}, op_base, op_off, loc_map, vmap, fr, data_map, st));
  }
}

/// Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
/// register (or v30 for a spilled result).
[[nodiscard]] AlVal xa_be_a64_emit_v_load(auto d0_xloc, auto d0_ty, auto rem, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto wk = xa_be_a64_v_mem_wk(d0_ty);
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  const auto pa = xa_be_a64_v_addr(
    al_nth(int64_t{0}, rem),
    al_nth(int64_t{1}, rem),
    loc_map,
    vmap,
    fr,
    data_map,
    st
  );
  const auto ad = al_head(pa);
  return xa_be_a64_v_put(
    d0_xloc,
    rd,
    fr,
    [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{2}, ad))) {
        return xa_be_a64_emit_load_off(
          wk,
          rd,
          al_nth(int64_t{0}, ad),
          al_nth(int64_t{1}, ad),
          int64_t{17},
          al_tail(pa)
        );
      } else {
        return xa_be_a64_emit(
          al_list(
            [&]() -> AlVal {
              const auto xar_case_k = wk;
              if (al_equal(xar_case_k, al_sym("s"))) {
                return al_sym("ldr-rs");
              } else if (al_equal(xar_case_k, al_sym("d"))) {
                return al_sym("ldr-rd");
              } else {
                return al_sym("ldr-rq");
              }
            }(),
            rd,
            al_nth(int64_t{0}, ad),
            al_nth(int64_t{2}, ad),
            int64_t{0}
          ),
          al_tail(pa)
        );
      }
    }()
  );
}

/// Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled).
[[nodiscard]] AlVal xa_be_a64_emit_v_store(auto vty, auto rem, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto wk = xa_be_a64_v_mem_wk(vty);
  const auto pv = xa_be_a64_v_src(al_nth(int64_t{2}, rem), int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto pa = xa_be_a64_v_addr(
    al_nth(int64_t{0}, rem),
    al_nth(int64_t{1}, rem),
    loc_map,
    vmap,
    fr,
    data_map,
    al_tail(pv)
  );
  const auto ad = al_head(pa);
  if (al_is_null(al_nth(int64_t{2}, ad))) {
    return xa_be_a64_emit_store_off(
      wk,
      al_head(pv),
      al_nth(int64_t{0}, ad),
      al_nth(int64_t{1}, ad),
      int64_t{17},
      al_tail(pa)
    );
  } else {
    return xa_be_a64_emit(
      al_list(
        [&]() -> AlVal {
          const auto xar_case_k = wk;
          if (al_equal(xar_case_k, al_sym("s"))) {
            return al_sym("str-rs");
          } else if (al_equal(xar_case_k, al_sym("d"))) {
            return al_sym("str-rd");
          } else {
            return al_sym("str-rq");
          }
        }(),
        al_head(pv),
        al_nth(int64_t{0}, ad),
        al_nth(int64_t{2}, ad),
        int64_t{0}
      ),
      al_tail(pa)
    );
  }
}

/// Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
/// lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
/// Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
/// Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
[[nodiscard]] AlVal xa_be_a64_emit_v_pack(auto d0_xloc, auto a_op, auto b_op, auto hi_p, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  const auto ax = xa_be_a64_op_fpr_reg(a_op, loc_map, vmap, fr);
  const auto bx = xa_be_a64_op_fpr_reg(b_op, loc_map, vmap, fr);
  const auto vec_p = al_or(hi_p, [&]() -> AlVal { return xa_air_v_vec_type_p(xa_air_v_op_type(a_op, valtbl)); });
  const auto ra = al_if((ax >= int64_t{0}), [&]() { return ax; }, [&]() { return int64_t{30}; });
  const auto rb = al_if((bx >= int64_t{0}), [&]() { return bx; }, [&]() { return int64_t{31}; });
  const auto s0 = [&]() -> AlVal {
    if (ax >= int64_t{0}) {
      return st;
    } else if (al_truthy(vec_p)) {
      return al_tail(xa_be_a64_v_src(a_op, int64_t{30}, loc_map, vmap, fr, data_map, st));
    } else {
      return xa_be_a64_load_op_fpr_typed(a_op, "f64", int64_t{30}, loc_map, vmap, fr, data_map, st);
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (bx >= int64_t{0}) {
      return s0;
    } else if (al_truthy(vec_p)) {
      return al_tail(xa_be_a64_v_src(b_op, int64_t{31}, loc_map, vmap, fr, data_map, s0));
    } else {
      return xa_be_a64_load_op_fpr_typed(b_op, "f64", int64_t{31}, loc_map, vmap, fr, data_map, s0);
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(hi_p)) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-dup-d"), int64_t{30}, ra, int64_t{1}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("v-dup-d"), int64_t{31}, rb, int64_t{1}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("v-zip1-d"), rd, int64_t{30}, int64_t{31}), _x_th_3);
    } else {
      return xa_be_a64_emit(al_list(al_sym("v-zip1-d"), rd, ra, rb), s1);
    }
  }();
  return xa_be_a64_v_put(d0_xloc, rd, fr, s2);
}

/// Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`.
[[nodiscard]] AlVal xa_be_a64_emit_v_broadcast(auto d0_xloc, auto d0_ty, auto src_op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto ety = al_nth(int64_t{0}, xa_be_a64_vec_info(d0_ty));
  const auto arr = xa_be_a64_v_arr_of(d0_ty);
  const auto tag = xa_air_v_op_tag(src_op);
  const auto zero_p = ((al_eq(tag, al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(src_op), int64_t{0})) ||
    (al_eq(tag, al_sym("imm-f")) && al_equal(xa_air_v_op_arg1(src_op), "0.0")));
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  return xa_be_a64_v_put(
    d0_xloc,
    rd,
    fr,
    [&]() -> AlVal {
      if (al_truthy(zero_p)) {
        return xa_be_a64_emit(al_list(al_sym("v-movi0"), rd), st);
      } else if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
        const auto sx = xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr);
        const auto rs = al_if((sx >= int64_t{0}), [&]() { return sx; }, [&]() { return int64_t{31}; });
        const auto s0 = al_if((sx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr_typed(src_op, ety, int64_t{31}, loc_map, vmap, fr, data_map, st); });
        return xa_be_a64_emit(al_list(al_sym("v-dup-elt"), arr, rd, rs, int64_t{0}), s0);
      } else {
        const auto sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
        const auto rs = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
        const auto s0 = al_if((sg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
        return xa_be_a64_emit(al_list(al_sym("v-dup-gpr"), arr, rd, rs), s0);
      }
    }()
  );
}

/// Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`.
[[nodiscard]] AlVal xa_be_a64_simd_lane_step(auto opstr, auto off, auto tmp0, auto tmp1, auto tmp2, auto t0, auto st) {
  const auto d_a = al_fx_add(tmp0, off);
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{16},
      int64_t{29},
      d_a,
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off(
      al_sym("x"),
      t0,
      int64_t{29},
      al_fx_add(tmp1, off),
      int64_t{17},
      _x_th_2
    );
    return xa_be_a64_emit(al_list(al_sym("mul"), int64_t{16}, int64_t{16}, t0), _x_th_3);
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_equal(opstr, "v.fma")) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
        al_sym("x"),
        t0,
        int64_t{29},
        al_fx_add(tmp2, off),
        int64_t{17},
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, t0), _x_th_2);
    } else {
      return s1;
    }
  }();
  return xa_be_a64_emit_store_off(al_sym("x"), int64_t{16}, int64_t{29}, d_a, int64_t{17}, s2);
}

/// Unroll the i64 lane emulation across lanes `0..lanes-1`.
[[nodiscard]] AlVal xa_be_a64_simd_lane_loop(auto opstr, auto idx, auto lanes, auto tmp0, auto tmp1, auto tmp2, auto t0, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    return xa_be_a64_simd_lane_loop(
      opstr,
      al_fx_add(idx, int64_t{1}),
      lanes,
      tmp0,
      tmp1,
      tmp2,
      t0,
      xa_be_a64_simd_lane_step(opstr, al_fx_mul(idx, int64_t{8}), tmp0, tmp1, tmp2, t0, st)
    );
  }
}

/// Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
/// keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
[[nodiscard]] AlVal xa_be_a64_emit_v_lane_op(auto opstr, auto d0_xloc, auto vty, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_a64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto chk = [&]() -> AlVal {
    if (al_equal(ety, "i64")) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa_be_a64: no lane emulation for ", opstr, " on ", ety)));
    }
  }();
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  const auto tmp2 = xa_be_a64_fr_tmp2(fr);
  const auto tmp3 = xa_be_a64_fr_tmp3(fr);
  const auto t0 = xa_be_a64_pick_gpr_temp(nullptr);
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_a, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
      al_sym("q"),
      int64_t{30},
      int64_t{29},
      tmp0,
      int64_t{17},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_fpr(op_b, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_3);
    return xa_be_a64_emit_store_off(
      al_sym("q"),
      int64_t{30},
      int64_t{29},
      tmp1,
      int64_t{17},
      _x_th_4
    );
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(op_c)) {
      return s0;
    } else {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op_c, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_a64_emit_store_off(
        al_sym("q"),
        int64_t{30},
        int64_t{29},
        tmp2,
        int64_t{17},
        _x_th_2
      );
    }
  }();
  const auto s2a = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp3, int64_t{17}, s1);
  const auto s2b = xa_be_a64_simd_lane_loop(
    opstr,
    int64_t{0},
    al_nth(int64_t{1}, vi),
    tmp0,
    tmp1,
    tmp2,
    t0,
    s2a
  );
  const auto s2 = xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp3, int64_t{17}, s2b);
  const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
  if (dx >= int64_t{0}) {
    return xa_be_a64_emit_load_off(al_sym("q"), dx, int64_t{29}, tmp0, int64_t{17}, s2);
  } else {
    return xa_be_a64_mov_xloc(d0_xloc, al_cons(al_sym("mem-simd"), tmp0), fr, s2);
  }
}

/// Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
/// than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
[[nodiscard]] AlVal xa_be_a64_v_chk_inst(auto opstr, auto args, auto d0_ty, auto valtbl) {
  if (al_truthy(xa_be_a64_v_wide_ty_p(d0_ty)) || al_truthy(xa_be_a64_v_wide_ops_p(args, valtbl))) {
    throw std::runtime_error(al_str(al_cat("xa_be_a64: ", al_cat(opstr, " of a vector wider than 128 bits is x86-64 AVX only"))));
  } else {
    return true;
  }
}

/// Whether an AIR type is a vector wider than 16 bytes.
[[nodiscard]] AlVal xa_be_a64_v_wide_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_eq(al_head(ty), al_sym("vec")) &&
    (al_nth(int64_t{3}, xa_be_a64_vec_info(ty)) > int64_t{16}));
}

/// Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type).
[[nodiscard]] AlVal xa_be_a64_v_wide_ops_p(auto ops, auto valtbl) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(ops);
    return al_and(
      al_is_pair(op),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_eq(xa_air_v_op_tag(op), al_sym("imm-type")),
            [&]() -> AlVal {
              return xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op));
            }
          ),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(op), al_sym("var")),
              [&]() -> AlVal {
                return xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl));
              }
            );
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_a64_v_wide_ops_p(al_tail(ops), valtbl);
  }
}

/// NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
/// where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
[[nodiscard]] AlVal xa_be_a64_v_neon_mn(auto opstr, auto ety) {
  const auto fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  if (al_equal(opstr, "v.add")) {
    if (al_truthy(fl)) {
      return al_sym("v-fadd");
    } else {
      return al_sym("v-add");
    }
  } else if (al_equal(opstr, "v.sub")) {
    if (al_truthy(fl)) {
      return al_sym("v-fsub");
    } else {
      return al_sym("v-sub");
    }
  } else if (al_equal(opstr, "v.mul")) {
    if (al_truthy(fl)) {
      return al_sym("v-fmul");
    } else if (al_equal(ety, "i64")) {
      return nullptr;
    } else {
      return al_sym("v-mul");
    }
  } else if (al_equal(opstr, "v.div")) {
    if (al_truthy(fl)) {
      return al_sym("v-fdiv");
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.min")) {
    if (al_truthy(fl) || al_equal(ety, "i64")) {
      return nullptr;
    } else {
      return al_sym("v-smin");
    }
  } else if (al_equal(opstr, "v.max")) {
    if (al_truthy(fl) || al_equal(ety, "i64")) {
      return nullptr;
    } else {
      return al_sym("v-smax");
    }
  } else if (al_equal(opstr, "v.cmpeq")) {
    if (al_truthy(fl)) {
      return al_sym("v-fcmeq");
    } else {
      return al_sym("v-cmeq");
    }
  } else if (al_equal(opstr, "v.cmpgt")) {
    if (al_truthy(fl)) {
      return al_sym("v-fcmgt");
    } else {
      return al_sym("v-cmgt");
    }
  } else if (al_equal(opstr, "v.fma")) {
    if (al_truthy(fl)) {
      return al_sym("v-fmla");
    } else if (al_equal(ety, "i64")) {
      return nullptr;
    } else {
      return al_sym("v-mla");
    }
  } else if (al_equal(opstr, "v.or")) {
    return al_sym("v-orr");
  } else if (al_equal(opstr, "v.and")) {
    return al_sym("v-and");
  } else if (al_equal(opstr, "v.xor")) {
    return al_sym("v-eor");
  } else {
    return nullptr;
  }
}

/// Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes.
[[nodiscard]] AlVal xa_be_a64_v_op_arr(auto opstr, auto vty) {
  if (al_equal(opstr, "v.or") || al_equal(opstr, "v.and") || al_equal(opstr, "v.xor")) {
    if (al_nth(int64_t{3}, xa_be_a64_vec_info(vty)) > int64_t{8}) {
      return al_sym("b16");
    } else {
      return al_sym("b8");
    }
  } else {
    return xa_be_a64_v_arr_of(vty);
  }
}

/// Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
/// scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
[[nodiscard]] AlVal xa_be_a64_emit_v_neon_minmax(auto min_p, auto vty, auto d0_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_a64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const auto cmp_mn = (al_truthy(fl) ? al_sym("v-fcmgt") : al_sym("v-cmgt"));
  const auto arr = xa_be_a64_v_arr_of(vty);
  const auto barr = ((al_nth(int64_t{3}, vi) > int64_t{8}) ? al_sym("b16") : al_sym("b8"));
  const auto pa = xa_be_a64_v_src(op_a, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto pb = xa_be_a64_v_src(op_b, int64_t{31}, loc_map, vmap, fr, data_map, al_tail(pa));
  const auto ra = al_head(pa);
  const auto rb = al_head(pb);
  const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
  const auto borrow = (((dx < int64_t{0}) || (dx == ra) || (dx == rb)) &&
    ((ra == int64_t{30}) || (rb == int64_t{30})) &&
    ((ra == int64_t{31}) || (rb == int64_t{31})));
  const auto rm = [&]() -> AlVal {
    if ((dx >= int64_t{0}) && (!(dx == ra)) && (!(dx == rb))) {
      return dx;
    } else if ((!(ra == int64_t{30})) && (!(rb == int64_t{30}))) {
      return int64_t{30};
    } else if ((!(ra == int64_t{31})) && (!(rb == int64_t{31}))) {
      return int64_t{31};
    } else {
      return xa_be_a64_pick_fpr_temp(al_list(dx, int64_t{30}, int64_t{31}));
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(borrow)) {
      [[maybe_unused]] const auto _x_th_1 = al_tail(pb);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("str-q"), rm, int64_t{31}, int64_t{0}), _x_th_2);
    } else {
      return al_tail(pb);
    }
  }();
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_if(al_truthy(min_p), [&]() { return al_list(cmp_mn, arr, rm, rb, ra); }, [&]() { return al_list(cmp_mn, arr, rm, ra, rb); }),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("v-bsl"), barr, rm, ra, rb), _x_th_2);
    return xa_be_a64_v_put(d0_xloc, rm, fr, _x_th_3);
  }();
  if (al_truthy(borrow)) {
    [[maybe_unused]] const auto _x_th_1 = s1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-q"), rm, int64_t{31}, int64_t{0}), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_2);
  } else {
    return s1;
  }
}

/// Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
/// so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
[[nodiscard]] AlVal xa_be_a64_emit_v_neon_bin(auto mn, auto arr, auto d0_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto pa = xa_be_a64_v_src(op_a, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto pb = xa_be_a64_v_src(op_b, int64_t{31}, loc_map, vmap, fr, data_map, al_tail(pa));
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  return xa_be_a64_v_put(
    d0_xloc,
    rd,
    fr,
    xa_be_a64_emit(al_list(mn, arr, rd, al_head(pa), al_head(pb)), al_tail(pb))
  );
}

/// Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
/// spilled operand stages in v30.
[[nodiscard]] AlVal xa_be_a64_emit_v_neon_un(auto mn, auto arr, auto d0_xloc, auto op_a, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto pa = xa_be_a64_v_src(op_a, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  return xa_be_a64_v_put(
    d0_xloc,
    rd,
    fr,
    xa_be_a64_emit(al_list(mn, arr, rd, al_head(pa)), al_tail(pa))
  );
}

/// Widen the products and reduce adjacent lanes without overflowing an i16 intermediate.
// local
[[nodiscard]] AlVal xa_be_a64_vsdot_partials(auto byte_p, auto r0, auto r1, auto ra, auto rb, auto st) {
  const auto s0 = xa_be_a64_emit(
    al_list((al_truthy(byte_p) ? al_sym("v-smull-h8") : al_sym("v-smull-s4")), r0, ra, rb),
    st
  );
  const auto s1 = xa_be_a64_emit(
    al_list((al_truthy(byte_p) ? al_sym("v-smull2-h8") : al_sym("v-smull2-s4")), r1, ra, rb),
    s0
  );
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(byte_p)) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-saddlp-s4"), r0, r0), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("v-saddlp-s4"), r1, r1), _x_th_2);
    } else {
      return s1;
    }
  }();
  return xa_be_a64_emit(al_list(al_sym("v-addp-s4"), r0, r0, r1), s2);
}

/// Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible.
// local
[[nodiscard]] AlVal xa_be_a64_emit_vsdot_dp(auto dst, auto acc, auto a, auto b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto pa = xa_be_a64_v_src(a, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto pb = xa_be_a64_v_src(b, int64_t{31}, loc_map, vmap, fr, data_map, al_tail(pa));
  const auto ra = al_head(pa);
  const auto rb = al_head(pb);
  const auto dx = xa_be_a64_op_fpr_id(dst);
  const auto cx = xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr);
  const auto in_dst = ((dx >= int64_t{0}) && ((dx == cx) || ((!(dx == ra)) && (!(dx == rb)))));
  const auto free_sc = [&]() -> AlVal {
    if ((!(ra == int64_t{30})) && (!(rb == int64_t{30}))) {
      return int64_t{30};
    } else if ((!(ra == int64_t{31})) && (!(rb == int64_t{31}))) {
      return int64_t{31};
    } else {
      return int64_t{-1};
    }
  }();
  const auto borrow = ((!al_truthy(in_dst)) && (free_sc < int64_t{0}));
  const auto rc = [&]() -> AlVal {
    if (al_truthy(in_dst)) {
      return dx;
    } else if (free_sc >= int64_t{0}) {
      return free_sc;
    } else {
      return xa_be_a64_pick_fpr_temp(al_list(dx, cx, ra, rb, int64_t{30}, int64_t{31}));
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(borrow)) {
      [[maybe_unused]] const auto _x_th_1 = al_tail(pb);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("str-q"), rc, int64_t{31}, int64_t{0}), _x_th_2);
    } else {
      return al_tail(pb);
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (cx == rc) {
      return s0;
    } else if (cx >= int64_t{0}) {
      return xa_be_a64_emit(al_list(al_sym("v-mov"), rc, cx), s0);
    } else {
      return xa_be_a64_load_op_fpr(acc, rc, loc_map, vmap, fr, data_map, s0);
    }
  }();
  const auto s2 = xa_be_a64_emit(al_list(al_sym("v-sdot-s4"), rc, ra, rb), s1);
  const auto s3 = al_if(al_truthy(in_dst), [&]() { return s2; }, [&]() { return xa_be_a64_v_put(dst, rc, fr, s2); });
  if (al_truthy(borrow)) {
    [[maybe_unused]] const auto _x_th_1 = s3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-q"), rc, int64_t{31}, int64_t{0}), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_2);
  } else {
    return s3;
  }
}

/// Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON.
// local
[[nodiscard]] AlVal xa_be_a64_emit_vsdot(auto dst, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto acc = al_head(args);
  const auto a = al_nth(int64_t{1}, args);
  const auto b = al_nth(int64_t{2}, args);
  const auto byte_p = al_equal(al_nth(int64_t{0}, xa_be_a64_vec_info(xa_air_v_op_type(a, valtbl))), "i8");
  if (al_truthy(byte_p) && al_truthy(xa_be_a64_use_dotprod_p(al_nth(int64_t{2}, st)))) {
    return xa_be_a64_emit_vsdot_dp(dst, acc, a, b, loc_map, vmap, fr, data_map, st);
  } else {
    const auto pa = xa_be_a64_v_src(a, int64_t{30}, loc_map, vmap, fr, data_map, st);
    const auto pb = xa_be_a64_v_src(b, int64_t{31}, loc_map, vmap, fr, data_map, al_tail(pa));
    const auto rd = xa_be_a64_v_dst_reg(dst, int64_t{30});
    const auto avoid = al_list(rd, al_head(pa), al_head(pb), xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr));
    const auto r0 = xa_be_a64_pick_fpr_temp(avoid);
    const auto r1 = xa_be_a64_pick_fpr_temp(al_cons(r0, avoid));
    const auto s0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(pb);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("stp-q-off"), r0, r1, int64_t{31}, int64_t{0}), _x_th_2);
    }();
    const auto s1 = xa_be_a64_vsdot_partials(byte_p, r0, r1, al_head(pa), al_head(pb), s0);
    const auto pc = xa_be_a64_v_src(acc, int64_t{31}, loc_map, vmap, fr, data_map, s1);
    [[maybe_unused]] const auto _x_th_1 = al_tail(pc);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-add"), al_sym("s4"), rd, r0, al_head(pc)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldp-q-off"), r0, r1, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_3);
    return xa_be_a64_v_put(dst, rd, fr, _x_th_4);
  }
}

/// Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
/// c's value: in place when the result shares c's register, else in the result register when it aliases neither
/// multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
/// caller-saved V register saved below sp.
[[nodiscard]] AlVal xa_be_a64_emit_v_neon_fma(auto mn, auto arr, auto d0_xloc, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
  const auto ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
  const auto bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
  const auto cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr);
  const auto acc = al_if(((dx >= int64_t{0}) && ((dx == cx) || ((!(dx == ax)) && (!(dx == bx))))), [&]() { return dx; }, [&]() { return int64_t{31}; });
  const auto s0 = [&]() -> AlVal {
    if (cx == acc) {
      return st;
    } else if (cx >= int64_t{0}) {
      return xa_be_a64_emit(al_list(al_sym("v-mov"), acc, cx), st);
    } else {
      return xa_be_a64_load_op_fpr(op_c, acc, loc_map, vmap, fr, data_map, st);
    }
  }();
  const auto ra = al_if((ax >= int64_t{0}), [&]() { return ax; }, [&]() { return int64_t{30}; });
  const auto s1 = al_if((ax >= int64_t{0}), [&]() { return s0; }, [&]() { return xa_be_a64_load_op_fpr(op_a, int64_t{30}, loc_map, vmap, fr, data_map, s0); });
  const auto same_ab = ((ax < int64_t{0}) && (bx < int64_t{0}) && al_equal(op_a, op_b));
  const auto borrow = ((ax < int64_t{0}) && (bx < int64_t{0}) && (!al_truthy(same_ab)));
  const auto tf = al_if(al_truthy(borrow), [&]() { return xa_be_a64_pick_fpr_temp(al_list(cx, dx, acc, int64_t{30}, int64_t{31})); }, [&]() { return int64_t{-1}; });
  const auto rb = [&]() -> AlVal {
    if (bx >= int64_t{0}) {
      return bx;
    } else if (ax < int64_t{0}) {
      if (al_truthy(same_ab)) {
        return int64_t{30};
      } else {
        return tf;
      }
    } else {
      return int64_t{30};
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if ((bx >= int64_t{0}) || al_truthy(same_ab)) {
      return s1;
    } else if (al_truthy(borrow)) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-q"), tf, int64_t{31}, int64_t{0}), _x_th_2);
      return xa_be_a64_load_op_fpr(op_b, tf, loc_map, vmap, fr, data_map, _x_th_3);
    } else {
      return xa_be_a64_load_op_fpr(op_b, int64_t{30}, loc_map, vmap, fr, data_map, s1);
    }
  }();
  const auto s3 = xa_be_a64_emit(al_list(mn, arr, acc, ra, rb), s2);
  const auto s4 = [&]() -> AlVal {
    if (al_truthy(borrow)) {
      [[maybe_unused]] const auto _x_th_1 = s3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-q"), tf, int64_t{31}, int64_t{0}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_2);
    } else {
      return s3;
    }
  }();
  return xa_be_a64_v_put(d0_xloc, acc, fr, s4);
}

/// Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads.
// local
[[nodiscard]] AlVal xa_be_a64_emit_vf16_widen(auto dst, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto hi_p = (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{1});
  const auto ps = xa_be_a64_v_src(al_head(args), int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto rd = xa_be_a64_v_dst_reg(dst, int64_t{30});
  return xa_be_a64_v_put(
    dst,
    rd,
    fr,
    xa_be_a64_emit(
      al_list((al_truthy(hi_p) ? al_sym("v-fcvtl2-h") : al_sym("v-fcvtl-h")), rd, al_head(ps)),
      al_tail(ps)
    )
  );
}

/// After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
/// Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
// local
[[nodiscard]] AlVal xa_be_a64_vf16_narrow_nan(auto rc, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
    al_list(al_sym("movz"), int64_t{16}, int64_t{32767}, int64_t{0}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
    al_list(al_sym("v-dup-gpr"), al_sym("h8"), int64_t{31}, int64_t{16}),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
    al_list(al_sym("v-and"), al_sym("b16"), int64_t{31}, int64_t{30}, int64_t{31}),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
    al_list(al_sym("movz"), int64_t{16}, int64_t{31744}, int64_t{0}),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("v-dup-gpr"), al_sym("h8"), rc, int64_t{16}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
    al_list(al_sym("v-cmgt"), al_sym("h8"), int64_t{31}, int64_t{31}, rc),
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(
    al_list(al_sym("movz"), int64_t{16}, int64_t{32256}, int64_t{0}),
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("v-dup-gpr"), al_sym("h8"), rc, int64_t{16}), _x_th_8);
  return xa_be_a64_emit(
    al_list(al_sym("v-bsl"), al_sym("b16"), int64_t{31}, rc, int64_t{30}),
    _x_th_9
  );
}

/// Pack into v30 before touching the allocated destination (which may alias either input).
/// For a spilled destination borrow and restore one full V register for the NaN mask constants.
// local
[[nodiscard]] AlVal xa_be_a64_emit_vf16_narrow(auto dst, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto lo = xa_be_a64_v_src(al_head(args), int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto hi = xa_be_a64_v_src(
    al_nth(int64_t{1}, args),
    int64_t{31},
    loc_map,
    vmap,
    fr,
    data_map,
    al_tail(lo)
  );
  const auto dx = xa_be_a64_op_fpr_id(dst);
  const auto spill_p = (dx < int64_t{0});
  const auto rc = al_if(al_truthy(spill_p), [&]() { return xa_be_a64_pick_fpr_temp(sexp(int64_t{30}, int64_t{31})); }, [&]() { return dx; });
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(hi);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-fcvtn-h"), int64_t{30}, al_head(lo)), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("v-fcvtn2-h"), int64_t{30}, al_head(hi)), _x_th_2);
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_truthy(spill_p)) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("str-q"), rc, int64_t{31}, int64_t{0}), _x_th_2);
    } else {
      return s0;
    }
  }();
  const auto s2 = xa_be_a64_vf16_narrow_nan(rc, s1);
  const auto s3 = [&]() -> AlVal {
    if (al_truthy(spill_p)) {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-q"), rc, int64_t{31}, int64_t{0}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_2);
    } else {
      return s2;
    }
  }();
  return xa_be_a64_v_put(dst, int64_t{31}, fr, s3);
}

/// Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL.
[[nodiscard]] AlVal xa_be_a64_emit_v_widen(auto d0_xloc, auto d0_ty, auto src_op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto fl = al_equal(al_nth(int64_t{0}, xa_be_a64_vec_info(d0_ty)), "f64");
  const auto ps = xa_be_a64_v_src(src_op, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
  return xa_be_a64_v_put(
    d0_xloc,
    rd,
    fr,
    xa_be_a64_emit(
      al_list((al_truthy(fl) ? al_sym("v-fcvtl") : al_sym("v-sxtl")), rd, al_head(ps)),
      al_tail(ps)
    )
  );
}

/// Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
/// (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
[[nodiscard]] AlVal xa_be_a64_emit_v_extract(auto d0_xloc, auto d0_ty, auto src_op, auto k, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto sty = xa_air_v_op_type(src_op, valtbl);
  const auto svi = xa_be_a64_vec_info(sty);
  const auto ety = al_nth(int64_t{0}, svi);
  const auto eb = al_nth(int64_t{2}, svi);
  const auto vec_p = (al_is_pair(d0_ty) && al_eq(al_head(d0_ty), al_sym("vec")));
  const auto db = al_if(al_truthy(vec_p), [&]() { return al_nth(int64_t{3}, xa_be_a64_vec_info(d0_ty)); }, [&]() { return eb; });
  const auto fp_p = al_or(vec_p, [&]() -> AlVal { return (al_equal(ety, "f64") || al_equal(ety, "f32")); });
  const auto chk = [&]() -> AlVal {
    if ((!al_truthy(fp_p)) || (db == int64_t{4}) || (db == int64_t{8}) || (db == int64_t{16})) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa_be_a64: v.extract of a ", al_cat(al_str(db), "-byte part is unsupported"))));
    }
  }();
  const auto sx = xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr);
  const auto sxl = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto moff = [&]() -> AlVal {
    if ((sx < int64_t{0}) &&
      al_is_pair(sxl) &&
      (al_eq(al_head(sxl), al_sym("mem-simd")) || al_eq(al_head(sxl), al_sym("mem-16tmp")))) {
      return al_tail(sxl);
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(moff)) && al_truthy(fp_p)) {
    const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{30});
    return xa_be_a64_v_put(
      d0_xloc,
      rd,
      fr,
      xa_be_a64_emit_load_off(
        [&]() -> AlVal {
          if (db == int64_t{16}) {
            return al_sym("q");
          } else if (db == int64_t{8}) {
            return al_sym("d");
          } else {
            return al_sym("s");
          }
        }(),
        rd,
        int64_t{29},
        al_fx_add(moff, al_fx_mul(k, db)),
        int64_t{17},
        st
      )
    );
  } else if (!al_is_null(moff)) {
    const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
      [&]() -> AlVal {
        if (eb == int64_t{1}) {
          return al_sym("sb");
        } else if (eb == int64_t{2}) {
          return al_sym("sh");
        } else if (eb == int64_t{4}) {
          return al_sym("sw");
        } else {
          return al_sym("x");
        }
      }(),
      rd,
      int64_t{29},
      al_fx_add(moff, al_fx_mul(k, eb)),
      int64_t{17},
      _x_th_1
    );
    return xa_be_a64_store_gpr(d0_xloc, rd, _x_th_2);
  } else if (al_truthy(fp_p)) {
    const auto ps = xa_be_a64_v_src(src_op, int64_t{30}, loc_map, vmap, fr, data_map, st);
    const auto rs = al_head(ps);
    const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{31});
    return xa_be_a64_v_put(
      d0_xloc,
      rd,
      fr,
      [&]() -> AlVal {
        if (db == int64_t{16}) {
          if (rd == rs) {
            return al_tail(ps);
          } else {
            return xa_be_a64_emit(al_list(al_sym("v-mov"), rd, rs), al_tail(ps));
          }
        } else if (db == int64_t{8}) {
          return xa_be_a64_emit(al_list(al_sym("v-dup-d"), rd, rs, k), al_tail(ps));
        } else {
          return xa_be_a64_emit(al_list(al_sym("v-dup-s"), rd, rs, k), al_tail(ps));
        }
      }()
    );
  } else {
    const auto ps = xa_be_a64_v_src(src_op, int64_t{30}, loc_map, vmap, fr, data_map, st);
    const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto mn = [&]() -> AlVal {
      if (eb == int64_t{1}) {
        return al_sym("v-smov-b");
      } else if (eb == int64_t{2}) {
        return al_sym("v-smov-h");
      } else if (eb == int64_t{4}) {
        return al_sym("v-smov-s");
      } else {
        return al_sym("v-umov-d");
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = al_tail(ps);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(mn, rd, al_head(ps), k), _x_th_1);
    return xa_be_a64_store_gpr(d0_xloc, rd, _x_th_2);
  }
}

/// Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
/// into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
[[nodiscard]] AlVal xa_be_a64_v_mask_fold_loop(auto s, auto eb, auto q, auto st) {
  if (s >= int64_t{8}) {
    return st;
  } else {
    const auto s2 = al_fx_mul(s, int64_t{2});
    const auto arr = [&]() -> AlVal {
      if (s2 == int64_t{8}) {
        return al_sym("d2");
      } else if (s2 == int64_t{4}) {
        if (al_truthy(q)) {
          return al_sym("s4");
        } else {
          return al_sym("s2");
        }
      } else {
        if (al_truthy(q)) {
          return al_sym("h8");
        } else {
          return al_sym("h4");
        }
      }
    }();
    return xa_be_a64_v_mask_fold_loop(
      s2,
      eb,
      q,
      xa_be_a64_emit(
        al_list(
          al_sym("v-usra"),
          arr,
          int64_t{31},
          int64_t{31},
          al_fx_sub(al_fx_mul(int64_t{8}, s), al_div(s, eb))
        ),
        st
      )
    );
  }
}

/// Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
/// lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
[[nodiscard]] AlVal xa_be_a64_emit_v_movemask(auto d0_xloc, auto src_op, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vty = xa_air_v_op_type(src_op, valtbl);
  const auto vi = xa_be_a64_vec_info(vty);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto q = (al_nth(int64_t{3}, vi) > int64_t{8});
  const auto half = al_div(int64_t{8}, eb);
  const auto all = al_if(al_truthy(q), [&]() { return al_fx_mul(int64_t{2}, half); }, [&]() { return half; });
  const auto ps = xa_be_a64_v_src(src_op, int64_t{30}, loc_map, vmap, fr, data_map, st);
  const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(ps);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(
        al_sym("v-ushr"),
        xa_be_a64_v_arr_of(vty),
        int64_t{31},
        al_head(ps),
        al_fx_sub(al_fx_mul(int64_t{8}, eb), int64_t{1})
      ),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_v_mask_fold_loop(eb, eb, q, _x_th_2);
    return xa_be_a64_emit(al_list(al_sym("v-umov-b"), rd, int64_t{31}, int64_t{0}), _x_th_3);
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_truthy(q)) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("v-umov-b"), int64_t{17}, int64_t{31}, int64_t{8}),
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("add-r-lsl"), rd, rd, int64_t{17}, half), _x_th_2);
    } else {
      return s0;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (lanes < all) {
      return xa_be_a64_emit_bitm(
        al_sym("and-bm"),
        al_sym("and-r"),
        rd,
        rd,
        al_fx_sub(al_shl(int64_t{1}, lanes), int64_t{1}),
        int64_t{17},
        s1
      );
    } else {
      return s1;
    }
  }();
  return xa_be_a64_store_gpr(d0_xloc, rd, s2);
}

/// Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
/// (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
/// f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
[[nodiscard]] AlVal xa_be_a64_emit_v_neon_reduce(auto d0_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto a0 = al_head(args);
  const auto has_rop = (al_is_pair(args) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym")));
  const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(xa_air_v_op_arg1(a0)); }, [&]() { return "add"; });
  const auto rem = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto has_ty = (al_is_pair(rem) && al_eq(xa_air_v_op_tag(al_head(rem)), al_sym("imm-type")));
  const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return al_head(rem); });
  const auto vty = xa_air_v_op_type(src_op, valtbl);
  const auto vi = xa_be_a64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto int_p = (!(al_equal(ety, "f64") || al_equal(ety, "f32")));
  const auto across = al_and(
    int_p,
    [&]() -> AlVal {
      return ((eb < int64_t{8}) && ((tb == int64_t{16}) || ((tb == int64_t{8}) && (eb < int64_t{4}))));
    }
  );
  const auto kind = [&]() -> AlVal {
    if (al_truthy(across) && al_equal(rop, "add")) {
      return al_sym("v-addv");
    } else if (al_truthy(across) && al_equal(rop, "min")) {
      return al_sym("v-sminv");
    } else if (al_truthy(across) && al_equal(rop, "max")) {
      return al_sym("v-smaxv");
    } else if (al_equal(ety, "i64") && (tb == int64_t{16}) && al_equal(rop, "add")) {
      return al_sym("i64-add");
    } else if (al_equal(ety, "i64") &&
      (tb == int64_t{16}) &&
      (al_equal(rop, "mul") ||
        al_equal(rop, "and") ||
        al_equal(rop, "or") ||
        al_equal(rop, "xor") ||
        al_equal(rop, "min") ||
        al_equal(rop, "max"))) {
      return al_sym("i64-lane2");
    } else if (al_equal(ety, "f64") && (tb == int64_t{16}) && al_equal(rop, "add")) {
      return al_sym("f64-add");
    } else if (al_equal(ety, "f64") && (tb == int64_t{16}) && al_equal(rop, "mul")) {
      return al_sym("f64-mul");
    } else if (al_equal(ety, "f32") && (tb == int64_t{16}) && al_equal(rop, "add")) {
      return al_sym("f32-add");
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(kind)) {
    return nullptr;
  } else {
    const auto ps = xa_be_a64_v_src(src_op, int64_t{30}, loc_map, vmap, fr, data_map, st);
    const auto rs = al_head(ps);
    const auto s0 = al_tail(ps);
    if (al_eq(kind, al_sym("v-addv")) ||
      al_eq(kind, al_sym("v-sminv")) ||
      al_eq(kind, al_sym("v-smaxv")) ||
      al_eq(kind, al_sym("i64-add"))) {
      const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto s1 = [&]() -> AlVal {
        if (al_eq(kind, al_sym("i64-add"))) {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-addp-d"), int64_t{31}, rs), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("v-umov-d"), rd, int64_t{31}, int64_t{0}), _x_th_2);
        } else {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(kind, xa_be_a64_v_arr_of(vty), int64_t{31}, rs), _x_th_1);
          return xa_be_a64_emit(
            al_list(
              [&]() -> AlVal {
                if (eb == int64_t{1}) {
                  return al_sym("v-smov-b");
                } else if (eb == int64_t{2}) {
                  return al_sym("v-smov-h");
                } else {
                  return al_sym("v-smov-s");
                }
              }(),
              rd,
              int64_t{31},
              int64_t{0}
            ),
            _x_th_2
          );
        }
      }();
      return xa_be_a64_store_gpr(d0_xloc, rd, s1);
    } else if (al_eq(kind, al_sym("i64-lane2"))) {
      const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto r1 = ((rd == int64_t{16}) ? int64_t{17} : int64_t{16});
      const auto s1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-umov-d"), rd, rs, int64_t{0}), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("v-umov-d"), r1, rs, int64_t{1}), _x_th_2);
      }();
      const auto s2 = [&]() -> AlVal {
        if (al_equal(rop, "mul")) {
          return xa_be_a64_emit(al_list(al_sym("mul"), rd, rd, r1), s1);
        } else if (al_equal(rop, "and")) {
          return xa_be_a64_emit(al_list(al_sym("and-r"), rd, rd, r1), s1);
        } else if (al_equal(rop, "or")) {
          return xa_be_a64_emit(al_list(al_sym("orr-r"), rd, rd, r1), s1);
        } else if (al_equal(rop, "xor")) {
          return xa_be_a64_emit(al_list(al_sym("eor-r"), rd, rd, r1), s1);
        } else if (al_equal(rop, "min")) {
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), r1, rd), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("csel"), rd, r1, rd, "lt"), _x_th_2);
        } else {
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), r1, rd), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("csel"), rd, r1, rd, "gt"), _x_th_2);
        }
      }();
      return xa_be_a64_store_gpr(d0_xloc, rd, s2);
    } else if (al_eq(kind, al_sym("f64-add"))) {
      const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{31});
      return xa_be_a64_v_put(
        d0_xloc,
        rd,
        fr,
        xa_be_a64_emit(al_list(al_sym("v-faddp-d"), rd, rs), s0)
      );
    } else if (al_eq(kind, al_sym("f64-mul"))) {
      const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{31});
      return xa_be_a64_v_put(
        d0_xloc,
        rd,
        fr,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-dup-d"), int64_t{31}, rs, int64_t{1}), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("fmul-d"), rd, rs, int64_t{31}), _x_th_2);
        }()
      );
    } else {
      const auto rd = xa_be_a64_v_dst_reg(d0_xloc, int64_t{31});
      return xa_be_a64_v_put(
        d0_xloc,
        rd,
        fr,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("v-fcvtl"), int64_t{31}, rs), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("v-faddp-d"), int64_t{31}, int64_t{31}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("v-fcvtl2"), int64_t{30}, rs), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
            al_list(al_sym("fadd-d"), int64_t{31}, int64_t{31}, int64_t{30}),
            _x_th_4
          );
          [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
            al_list(al_sym("v-dup-d"), int64_t{30}, int64_t{30}, int64_t{1}),
            _x_th_5
          );
          [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
            al_list(al_sym("fadd-d"), int64_t{31}, int64_t{31}, int64_t{30}),
            _x_th_6
          );
          return xa_be_a64_emit(al_list(al_sym("fcvt-sd"), rd, int64_t{31}), _x_th_7);
        }()
      );
    }
  }
}

/// Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators.
[[nodiscard]] AlVal xa_be_a64_simd_red_float_step(auto rop, auto ety, auto d_x, auto tf, auto st) {
  const auto f32_p = al_equal(ety, "f32");
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(f32_p)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
        al_sym("s"),
        int64_t{31},
        int64_t{29},
        d_x,
        int64_t{17},
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("fcvt-ds"), int64_t{31}, int64_t{31}), _x_th_2);
    } else {
      return xa_be_a64_emit_load_off(al_sym("d"), int64_t{31}, int64_t{29}, d_x, int64_t{17}, st);
    }
  }();
  if (al_equal(rop, "mul")) {
    return xa_be_a64_emit(al_list(al_sym("fmul-d"), tf, tf, int64_t{31}), s0);
  } else if (al_equal(rop, "min") || al_equal(rop, "max")) {
    const auto lsk_r = xa_be_a64_new_lbl(".Lvrfs_", s0);
    const auto lsk = al_head(lsk_r);
    const auto lcp_r = xa_be_a64_new_lbl(".Lvrfc_", al_tail(lsk_r));
    const auto lcp = al_head(lcp_r);
    const auto cc = (al_equal(rop, "min") ? "le" : "ge");
    [[maybe_unused]] const auto _x_th_1 = al_tail(lcp_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), tf, tf), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "vs", lsk), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), int64_t{31}, int64_t{31}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("bcond"), "vs", lcp), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), tf, int64_t{31}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("bcond"), cc, lsk), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("lbl"), lcp), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("fmov-dd"), tf, int64_t{31}), _x_th_8);
    return xa_be_a64_emit(al_list(al_sym("lbl"), lsk), _x_th_9);
  } else {
    return xa_be_a64_emit(al_list(al_sym("fadd-d"), tf, tf, int64_t{31}), s0);
  }
}

/// Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`.
[[nodiscard]] AlVal xa_be_a64_simd_red_float_loop(auto rop, auto ety, auto idx, auto lanes, auto eb, auto tmp0, auto tf, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    return xa_be_a64_simd_red_float_loop(
      rop,
      ety,
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      tmp0,
      tf,
      xa_be_a64_simd_red_float_step(rop, ety, al_fx_add(tmp0, al_fx_mul(idx, eb)), tf, st)
    );
  }
}

/// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`.
[[nodiscard]] AlVal xa_be_a64_simd_red_int_loop(auto rop, auto ety, auto idx, auto lanes, auto eb, auto tmp0, auto r_acc, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    const auto d_x = al_fx_add(tmp0, al_fx_mul(idx, eb));
    const auto signed_p = (al_equal(rop, "min") || al_equal(rop, "max"));
    const auto wk = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        if (al_truthy(signed_p)) {
          return al_sym("sb");
        } else {
          return al_sym("b");
        }
      } else if (al_equal(ety, "i16")) {
        if (al_truthy(signed_p)) {
          return al_sym("sh");
        } else {
          return al_sym("h");
        }
      } else if (al_equal(ety, "i32")) {
        if (al_truthy(signed_p)) {
          return al_sym("sw");
        } else {
          return al_sym("w");
        }
      } else {
        return al_sym("x");
      }
    }();
    const auto s1 = xa_be_a64_emit_load_off(wk, int64_t{16}, int64_t{29}, d_x, int64_t{17}, st);
    const auto s2 = [&]() -> AlVal {
      if (al_equal(rop, "mul")) {
        return xa_be_a64_emit(al_list(al_sym("mul"), r_acc, r_acc, int64_t{16}), s1);
      } else if (al_equal(rop, "and")) {
        return xa_be_a64_emit(al_list(al_sym("and-r"), r_acc, r_acc, int64_t{16}), s1);
      } else if (al_equal(rop, "or")) {
        return xa_be_a64_emit(al_list(al_sym("orr-r"), r_acc, r_acc, int64_t{16}), s1);
      } else if (al_equal(rop, "xor")) {
        return xa_be_a64_emit(al_list(al_sym("eor-r"), r_acc, r_acc, int64_t{16}), s1);
      } else if (al_equal(rop, "min")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, r_acc), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("csel"), r_acc, int64_t{16}, r_acc, "lt"), _x_th_2);
      } else if (al_equal(rop, "max")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, r_acc), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("csel"), r_acc, int64_t{16}, r_acc, "gt"), _x_th_2);
      } else {
        return xa_be_a64_emit(al_list(al_sym("add-r"), r_acc, r_acc, int64_t{16}), s1);
      }
    }();
    return xa_be_a64_simd_red_int_loop(
      rop,
      ety,
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      tmp0,
      r_acc,
      s2
    );
  }
}

/// Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR.
[[nodiscard]] AlVal xa_be_a64_emit_v_reduce(auto d0_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto a0 = al_head(args);
  const auto has_rop = (al_is_pair(args) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym")));
  const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(xa_air_v_op_arg1(a0)); }, [&]() { return "add"; });
  const auto rem = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto has_ty = (al_is_pair(rem) && al_eq(xa_air_v_op_tag(al_head(rem)), al_sym("imm-type")));
  const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return al_head(rem); });
  const auto vty = xa_air_v_op_type(src_op, valtbl);
  const auto vi = xa_be_a64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto is_fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  if (al_truthy(is_fl)) {
    const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
    const auto tf = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
    const auto s0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(src_op, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
        al_sym("q"),
        int64_t{30},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_2
      );
      return xa_be_a64_emit_load_off(
        (al_equal(ety, "f32") ? al_sym("s") : al_sym("d")),
        tf,
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_3
      );
    }();
    const auto s1 = al_if(al_equal(ety, "f32"), [&]() { return xa_be_a64_emit(al_list(al_sym("fcvt-ds"), tf, tf), s0); }, [&]() { return s0; });
    const auto s2 = xa_be_a64_simd_red_float_loop(rop, ety, int64_t{1}, lanes, eb, tmp0, tf, s1);
    const auto s3 = al_if(al_equal(ety, "f32"), [&]() { return xa_be_a64_emit(al_list(al_sym("fcvt-sd"), tf, tf), s2); }, [&]() { return s2; });
    return xa_be_a64_store_fpr(d0_xloc, tf, fr, s3);
  } else {
    const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
    const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return xa_be_a64_pick_gpr_temp(nullptr); });
    const auto signed_p = (al_equal(rop, "min") || al_equal(rop, "max"));
    const auto wk = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        if (al_truthy(signed_p)) {
          return al_sym("sb");
        } else {
          return al_sym("b");
        }
      } else if (al_equal(ety, "i16")) {
        if (al_truthy(signed_p)) {
          return al_sym("sh");
        } else {
          return al_sym("h");
        }
      } else if (al_equal(ety, "i32")) {
        if (al_truthy(signed_p)) {
          return al_sym("sw");
        } else {
          return al_sym("w");
        }
      } else {
        return al_sym("x");
      }
    }();
    const auto s0 = al_if((dg < int64_t{0}), [&]() { return xa_be_a64_emit_store_off(al_sym("x"), r_d, int64_t{29}, tmp1, int64_t{17}, st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(src_op, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
        al_sym("q"),
        int64_t{30},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_2
      );
      return xa_be_a64_emit_load_off(wk, r_d, int64_t{29}, tmp0, int64_t{17}, _x_th_3);
    }();
    const auto s2 = xa_be_a64_simd_red_int_loop(rop, ety, int64_t{1}, lanes, eb, tmp0, r_d, s1);
    const auto s3 = xa_be_a64_wrap_reg_width(r_d, ety, true, s2);
    const auto s4 = xa_be_a64_store_gpr(d0_xloc, r_d, s3);
    if (dg < int64_t{0}) {
      return xa_be_a64_emit_load_off(al_sym("x"), r_d, int64_t{29}, tmp1, int64_t{17}, s4);
    } else {
      return s4;
    }
  }
}

/// Linux AArch64 (asm-generic/unistd.h) syscall table
[[nodiscard]] AlVal xa_be_a64_sys_num(auto sname) {
  if (al_equal(sname, "getcwd")) {
    return int64_t{17};
  } else if (al_equal(sname, "dup")) {
    return int64_t{23};
  } else if (al_equal(sname, "dup3")) {
    return int64_t{24};
  } else if (al_equal(sname, "fcntl")) {
    return int64_t{25};
  } else if (al_equal(sname, "ioctl")) {
    return int64_t{29};
  } else if (al_equal(sname, "flock")) {
    return int64_t{32};
  } else if (al_equal(sname, "mkdirat")) {
    return int64_t{34};
  } else if (al_equal(sname, "unlinkat")) {
    return int64_t{35};
  } else if (al_equal(sname, "renameat")) {
    return int64_t{38};
  } else if (al_equal(sname, "ftruncate")) {
    return int64_t{46};
  } else if (al_equal(sname, "fallocate")) {
    return int64_t{47};
  } else if (al_equal(sname, "chdir")) {
    return int64_t{49};
  } else if (al_equal(sname, "fchmod")) {
    return int64_t{52};
  } else if (al_equal(sname, "fchmodat")) {
    return int64_t{53};
  } else if (al_equal(sname, "openat")) {
    return int64_t{56};
  } else if (al_equal(sname, "close")) {
    return int64_t{57};
  } else if (al_equal(sname, "pipe2")) {
    return int64_t{59};
  } else if (al_equal(sname, "getdents64")) {
    return int64_t{61};
  } else if (al_equal(sname, "lseek")) {
    return int64_t{62};
  } else if (al_equal(sname, "read")) {
    return int64_t{63};
  } else if (al_equal(sname, "write")) {
    return int64_t{64};
  } else if (al_equal(sname, "readv")) {
    return int64_t{65};
  } else if (al_equal(sname, "writev")) {
    return int64_t{66};
  } else if (al_equal(sname, "pread64")) {
    return int64_t{67};
  } else if (al_equal(sname, "pwrite64")) {
    return int64_t{68};
  } else if (al_equal(sname, "ppoll")) {
    return int64_t{73};
  } else if (al_equal(sname, "readlinkat")) {
    return int64_t{78};
  } else if (al_equal(sname, "newfstatat")) {
    return int64_t{79};
  } else if (al_equal(sname, "fstat")) {
    return int64_t{80};
  } else if (al_equal(sname, "fsync")) {
    return int64_t{82};
  } else if (al_equal(sname, "fdatasync")) {
    return int64_t{83};
  } else if (al_equal(sname, "io_uring_setup")) {
    return int64_t{425};
  } else if (al_equal(sname, "io_uring_enter")) {
    return int64_t{426};
  } else if (al_equal(sname, "exit")) {
    return int64_t{93};
  } else if (al_equal(sname, "exit_group")) {
    return int64_t{94};
  } else if (al_equal(sname, "futex")) {
    return int64_t{98};
  } else if (al_equal(sname, "nanosleep")) {
    return int64_t{101};
  } else if (al_equal(sname, "clock_gettime")) {
    return int64_t{113};
  } else if (al_equal(sname, "sched_yield")) {
    return int64_t{124};
  } else if (al_equal(sname, "kill")) {
    return int64_t{129};
  } else if (al_equal(sname, "rt_sigaction")) {
    return int64_t{134};
  } else if (al_equal(sname, "setpgid")) {
    return int64_t{154};
  } else if (al_equal(sname, "waitid")) {
    return int64_t{95};
  } else if (al_equal(sname, "getrlimit")) {
    return int64_t{163};
  } else if (al_equal(sname, "umask")) {
    return int64_t{166};
  } else if (al_equal(sname, "prctl")) {
    return int64_t{167};
  } else if (al_equal(sname, "getpid")) {
    return int64_t{172};
  } else if (al_equal(sname, "getppid")) {
    return int64_t{173};
  } else if (al_equal(sname, "getuid")) {
    return int64_t{174};
  } else if (al_equal(sname, "geteuid")) {
    return int64_t{175};
  } else if (al_equal(sname, "getgid")) {
    return int64_t{176};
  } else if (al_equal(sname, "getegid")) {
    return int64_t{177};
  } else if (al_equal(sname, "gettid")) {
    return int64_t{178};
  } else if (al_equal(sname, "socket")) {
    return int64_t{198};
  } else if (al_equal(sname, "bind")) {
    return int64_t{200};
  } else if (al_equal(sname, "listen")) {
    return int64_t{201};
  } else if (al_equal(sname, "accept")) {
    return int64_t{202};
  } else if (al_equal(sname, "connect")) {
    return int64_t{203};
  } else if (al_equal(sname, "sendto")) {
    return int64_t{206};
  } else if (al_equal(sname, "recvfrom")) {
    return int64_t{207};
  } else if (al_equal(sname, "setsockopt")) {
    return int64_t{208};
  } else if (al_equal(sname, "getsockopt")) {
    return int64_t{209};
  } else if (al_equal(sname, "shutdown")) {
    return int64_t{210};
  } else if (al_equal(sname, "brk")) {
    return int64_t{214};
  } else if (al_equal(sname, "munmap")) {
    return int64_t{215};
  } else if (al_equal(sname, "madvise")) {
    return int64_t{233};
  } else if (al_equal(sname, "mlock")) {
    return int64_t{228};
  } else if (al_equal(sname, "clone")) {
    return int64_t{220};
  } else if (al_equal(sname, "execve")) {
    return int64_t{221};
  } else if (al_equal(sname, "mmap")) {
    return int64_t{222};
  } else if (al_equal(sname, "mprotect")) {
    return int64_t{226};
  } else if (al_equal(sname, "accept4")) {
    return int64_t{242};
  } else if (al_equal(sname, "wait4")) {
    return int64_t{260};
  } else if (al_equal(sname, "prlimit64")) {
    return int64_t{261};
  } else if (al_equal(sname, "renameat2")) {
    return int64_t{276};
  } else if (al_equal(sname, "seccomp")) {
    return int64_t{277};
  } else if (al_equal(sname, "getrandom")) {
    return int64_t{278};
  } else if (al_equal(sname, "statx")) {
    return int64_t{291};
  } else if (al_equal(sname, "close_range")) {
    return int64_t{436};
  } else {
    return nullptr;
  }
}

/// Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`).
[[nodiscard]] AlVal xa_be_a64_cmp_op_p(auto opstr) {
  const auto n = al_len(opstr);
  if ((n < int64_t{4}) || (n > int64_t{5}) || (!(al_at_c<0>(opstr) == int64_t{108}))) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<2>(opstr);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{101}:
        {
          return al_equal(opstr, "l.eq");
        }
        case int64_t{110}:
        {
          return al_equal(opstr, "l.ne");
        }
        case int64_t{108}:
        {
          return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
        }
        case int64_t{103}:
        {
          return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
        }
        case int64_t{117}:
        {
          return (al_equal(opstr, "l.ult") ||
            al_equal(opstr, "l.ule") ||
            al_equal(opstr, "l.ugt") ||
            al_equal(opstr, "l.uge"));
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`).
[[nodiscard]] AlVal xa_be_a64_cmp_op_cc(auto opstr) {
  if (al_equal(opstr, "l.eq")) {
    return "eq";
  } else if (al_equal(opstr, "l.ne")) {
    return "ne";
  } else if (al_equal(opstr, "l.lt")) {
    return "lt";
  } else if (al_equal(opstr, "l.le")) {
    return "le";
  } else if (al_equal(opstr, "l.gt")) {
    return "gt";
  } else if (al_equal(opstr, "l.ge")) {
    return "ge";
  } else if (al_equal(opstr, "l.ult")) {
    return "cc";
  } else if (al_equal(opstr, "l.ule")) {
    return "ls";
  } else if (al_equal(opstr, "l.ugt")) {
    return "hi";
  } else {
    return "cs";
  }
}

/// Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil.
// local
[[nodiscard]] AlVal xa_be_a64_try_select_imm_pair(auto dg, auto cc, auto t_imm, auto f_imm, auto st) {
  if (al_is_null(t_imm) ||
    al_is_null(f_imm) ||
    (dg >= int64_t{29}) ||
    (xa_be_a64_cc_code(cc) >= int64_t{14})) {
    return nullptr;
  } else {
    const auto t_ok = ((t_imm >= int64_t{-65536}) && (t_imm <= int64_t{65535}));
    const auto f_ok = ((f_imm >= int64_t{-65536}) && (f_imm <= int64_t{65535}));
    if (al_truthy(t_ok) && al_equal(f_imm, (t_imm + int64_t{1}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(dg, t_imm, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("csinc"), dg, dg, dg, cc), _x_th_2);
    } else if (al_truthy(f_ok) && al_equal(t_imm, (f_imm + int64_t{1}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(dg, f_imm, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("csinc"), dg, dg, dg, xa_be_a64_invert_cc(cc)), _x_th_2);
    } else if (al_truthy(t_ok) && al_equal(f_imm, (int64_t{0} - t_imm))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(dg, t_imm, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("csneg"), dg, dg, dg, cc), _x_th_2);
    } else if (al_truthy(t_ok) && al_equal(f_imm, (int64_t{-1} - t_imm))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(dg, t_imm, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("csinv"), dg, dg, dg, cc), _x_th_2);
    } else {
      return nullptr;
    }
  }
}

/// Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set.
[[nodiscard]] AlVal xa_be_a64_emit_select_csel(auto dg, auto cc, auto kt, auto kf, auto op_t, auto op_f, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto t_imm = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(op_t), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(op_t)) &&
      (!al_is_f64(xa_air_v_op_arg1(op_t)))) {
      return xa_air_v_op_arg1(op_t);
    } else {
      return nullptr;
    }
  }();
  const auto f_imm = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(op_f), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(op_f)) &&
      (!al_is_f64(xa_air_v_op_arg1(op_f)))) {
      return xa_air_v_op_arg1(op_f);
    } else {
      return nullptr;
    }
  }();
  if (al_equal(op_t, op_f)) {
    return xa_be_a64_load_op_gpr(op_t, dg, loc_map, vmap, fr, nullptr, data_map, st);
  } else if (al_equal(t_imm, int64_t{1}) && al_equal(f_imm, int64_t{0})) {
    return xa_be_a64_emit(al_list(al_sym("cset"), dg, cc), st);
  } else if (al_equal(t_imm, int64_t{0}) && al_equal(f_imm, int64_t{1})) {
    return xa_be_a64_emit(al_list(al_sym("cset"), dg, xa_be_a64_invert_cc(cc)), st);
  } else if (al_equal(t_imm, int64_t{-1}) && al_equal(f_imm, int64_t{0})) {
    return xa_be_a64_emit(
      al_list(al_sym("csinv"), dg, int64_t{31}, int64_t{31}, xa_be_a64_invert_cc(cc)),
      st
    );
  } else if (al_equal(t_imm, int64_t{0}) && al_equal(f_imm, int64_t{-1})) {
    return xa_be_a64_emit(al_list(al_sym("csinv"), dg, int64_t{31}, int64_t{31}, cc), st);
  } else if (al_equal(t_imm, int64_t{1}) && al_eq(al_head(kf), al_sym("gpr"))) {
    return xa_be_a64_emit(
      al_list(al_sym("csinc"), dg, al_tail(kf), int64_t{31}, xa_be_a64_invert_cc(cc)),
      st
    );
  } else if (al_equal(f_imm, int64_t{1}) && al_eq(al_head(kt), al_sym("gpr"))) {
    return xa_be_a64_emit(al_list(al_sym("csinc"), dg, al_tail(kt), int64_t{31}, cc), st);
  } else if (al_equal(t_imm, int64_t{-1}) && al_eq(al_head(kf), al_sym("gpr"))) {
    return xa_be_a64_emit(
      al_list(al_sym("csinv"), dg, al_tail(kf), int64_t{31}, xa_be_a64_invert_cc(cc)),
      st
    );
  } else if (al_equal(f_imm, int64_t{-1}) && al_eq(al_head(kt), al_sym("gpr"))) {
    return xa_be_a64_emit(al_list(al_sym("csinv"), dg, al_tail(kt), int64_t{31}, cc), st);
  } else {
    const auto ip = xa_be_a64_try_select_imm_pair(dg, cc, t_imm, f_imm, st);
    if (!al_is_null(ip)) {
      return ip;
    } else {
      const auto rt = [&]() -> AlVal {
        if (al_eq(al_head(kt), al_sym("gpr"))) {
          return al_tail(kt);
        } else if (al_eq(al_head(kt), al_sym("zero"))) {
          return int64_t{31};
        } else {
          return int64_t{16};
        }
      }();
      const auto rf = [&]() -> AlVal {
        if (al_eq(al_head(kf), al_sym("gpr"))) {
          return al_tail(kf);
        } else if (al_eq(al_head(kf), al_sym("zero"))) {
          return int64_t{31};
        } else {
          return int64_t{17};
        }
      }();
      const auto st2 = [&]() -> AlVal {
        if (al_eq(al_head(kf), al_sym("mem"))) {
          const auto s_f = xa_be_a64_load_op_gpr(op_f, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st);
          if (rt == int64_t{16}) {
            return xa_be_a64_load_op_gpr(op_t, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, s_f);
          } else {
            return s_f;
          }
        } else {
          const auto s_t = al_if((rt == int64_t{16}), [&]() { return xa_be_a64_load_op_gpr(op_t, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); }, [&]() { return st; });
          if (rf == int64_t{17}) {
            return xa_be_a64_load_op_gpr(op_f, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, s_t);
          } else {
            return s_t;
          }
        }
      }();
      if (rt == rf) {
        if (rt == int64_t{31}) {
          return xa_be_a64_emit(al_list(al_sym("movz"), dg, int64_t{0}, int64_t{0}), st2);
        } else if (dg == rt) {
          return st2;
        } else {
          return xa_be_a64_emit(al_list(al_sym("mov-rr"), dg, rt), st2);
        }
      } else {
        return xa_be_a64_emit(al_list(al_sym("csel"), dg, rt, rf, cc), st2);
      }
    }
  }
}

/// Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads).
[[nodiscard]] AlVal xa_be_a64_emit_select_fcsel(auto dx, auto cc, auto op_t, auto op_f, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_equal(op_t, op_f)) {
    return xa_be_a64_load_op_fpr(op_t, dx, loc_map, vmap, fr, data_map, st);
  } else {
    const auto tx = al_if(al_eq(xa_air_v_op_tag(op_t), al_sym("var")), [&]() { return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_t), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto fx = al_if(al_eq(xa_air_v_op_tag(op_f), al_sym("var")), [&]() { return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_f), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto rt = al_if((tx >= int64_t{0}), [&]() { return tx; }, [&]() { return int64_t{30}; });
    const auto rf = al_if((fx >= int64_t{0}), [&]() { return fx; }, [&]() { return int64_t{31}; });
    const auto st1 = al_if((tx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr(op_t, int64_t{30}, loc_map, vmap, fr, data_map, st); });
    const auto st2 = al_if((fx >= int64_t{0}), [&]() { return st1; }, [&]() { return xa_be_a64_load_op_fpr(op_f, int64_t{31}, loc_map, vmap, fr, data_map, st1); });
    if (rt == rf) {
      if (dx == rt) {
        return st2;
      } else {
        return xa_be_a64_emit(al_list(al_sym("fmov-dd"), dx, rt), st2);
      }
    } else {
      return xa_be_a64_emit(al_list(al_sym("fcsel-d"), dx, rt, rf, cc), st2);
    }
  }
}

/// Main per-instruction lowering dispatcher
/// Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
[[nodiscard]] AlVal xa_be_a64_sel_arm_kind(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto xloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
    if (al_eq(al_head(xloc), al_sym("gpr"))) {
      return al_cons(al_sym("gpr"), al_tail(xloc));
    } else if (al_eq(al_head(xloc), al_sym("mem")) &&
      al_truthy(xa_be_a64_off_direct_p(al_tail(xloc), int64_t{8}))) {
      return al_cons(al_sym("dmem"), nullptr);
    } else {
      return al_cons(al_sym("mem"), nullptr);
    }
  } else if (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(op), int64_t{0})) {
    return al_cons(al_sym("zero"), int64_t{31});
  } else {
    return al_cons(al_sym("imm"), nullptr);
  }
}

/// Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
/// `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
[[nodiscard]] AlVal xa_be_a64_emit_memcpy_unroll(auto off, auto rem, auto st) {
  if (rem <= int64_t{0}) {
    return st;
  } else if (rem == int64_t{1}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-b"), int64_t{16}, int64_t{1}, off), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("str-b"), int64_t{16}, int64_t{0}, off), _x_th_2);
  } else if (rem == int64_t{2}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-h"), int64_t{16}, int64_t{1}, off), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("stur-h"), int64_t{16}, int64_t{0}, off), _x_th_2);
  } else if (rem == int64_t{3}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-h"), int64_t{16}, int64_t{1}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_list(al_sym("ldur-b"), int64_t{17}, int64_t{1}, al_fx_add(off, int64_t{2})),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("stur-h"), int64_t{16}, int64_t{0}, off), _x_th_3);
    return xa_be_a64_emit(
      al_list(al_sym("stur-b"), int64_t{17}, int64_t{0}, al_fx_add(off, int64_t{2})),
      _x_th_4
    );
  } else if (rem == int64_t{4}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-w"), int64_t{16}, int64_t{1}, off), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("stur-w"), int64_t{16}, int64_t{0}, off), _x_th_2);
  } else if (rem <= int64_t{7}) {
    const auto t4 = al_fx_add(off, al_fx_sub(rem, int64_t{4}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-w"), int64_t{16}, int64_t{1}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldur-w"), int64_t{17}, int64_t{1}, t4), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("stur-w"), int64_t{16}, int64_t{0}, off), _x_th_3);
    return xa_be_a64_emit(al_list(al_sym("stur-w"), int64_t{17}, int64_t{0}, t4), _x_th_4);
  } else if (rem == int64_t{8}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{1}, off), _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{0}, off), _x_th_2);
  } else if (rem <= int64_t{15}) {
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{16}, int64_t{1}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{17}, int64_t{1}, t8), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("stur-x"), int64_t{16}, int64_t{0}, off), _x_th_3);
    return xa_be_a64_emit(al_list(al_sym("stur-x"), int64_t{17}, int64_t{0}, t8), _x_th_4);
  } else if (rem == int64_t{16}) {
    const auto q = al_div(off, int64_t{8});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{16}, int64_t{17}, int64_t{1}, q),
      _x_th_1
    );
    return xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, q),
      _x_th_2
    );
  } else if (rem <= int64_t{24}) {
    const auto q = al_div(off, int64_t{8});
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{16}, int64_t{17}, int64_t{1}, q),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_if((rem == int64_t{24}), [&]() { return al_list(al_sym("ldr-x"), int64_t{2}, int64_t{1}, t8); }, [&]() { return al_list(al_sym("ldur-x"), int64_t{2}, int64_t{1}, t8); }),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, q),
      _x_th_3
    );
    return xa_be_a64_emit(
      al_if((rem == int64_t{24}), [&]() { return al_list(al_sym("str-x"), int64_t{2}, int64_t{0}, t8); }, [&]() { return al_list(al_sym("stur-x"), int64_t{2}, int64_t{0}, t8); }),
      _x_th_4
    );
  } else if (rem == int64_t{32}) {
    const auto q = al_div(off, int64_t{8});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{16}, int64_t{17}, int64_t{1}, q),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{2}, int64_t{3}, int64_t{1}, al_fx_add(q, int64_t{2})),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, q),
      _x_th_3
    );
    return xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{2}, int64_t{3}, int64_t{0}, al_fx_add(q, int64_t{2})),
      _x_th_4
    );
  } else if (rem <= int64_t{31}) {
    const auto q = al_div(off, int64_t{8});
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{16}, int64_t{17}, int64_t{1}, q),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_list(al_sym("ldr-x"), int64_t{2}, int64_t{1}, al_fx_add(off, int64_t{16})),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{3}, int64_t{1}, t8), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, q),
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
      al_list(al_sym("str-x"), int64_t{2}, int64_t{0}, al_fx_add(off, int64_t{16})),
      _x_th_5
    );
    return xa_be_a64_emit(al_list(al_sym("stur-x"), int64_t{3}, int64_t{0}, t8), _x_th_6);
  } else {
    const auto q = al_div(off, int64_t{8});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldp-off"), int64_t{16}, int64_t{17}, int64_t{1}, q),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_list(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, q),
      _x_th_2
    );
    return xa_be_a64_emit_memcpy_unroll(
      al_fx_add(off, int64_t{16}),
      al_fx_sub(rem, int64_t{16}),
      _x_th_3
    );
  }
}

/// Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation.
[[nodiscard]] AlVal xa_be_a64_fold_trunc_imm(auto v, auto wty) {
  if (al_equal(wty, "i8")) {
    const auto b = (v & int64_t{255});
    if (b >= int64_t{128}) {
      return al_fx_sub(b, int64_t{256});
    } else {
      return b;
    }
  } else if (al_equal(wty, "i16")) {
    const auto h = (v & int64_t{65535});
    if (h >= int64_t{32768}) {
      return al_fx_sub(h, int64_t{65536});
    } else {
      return h;
    }
  } else if (al_equal(wty, "i32")) {
    const auto w = (v & int64_t{4294967295LL});
    if (w >= int64_t{2147483648LL}) {
      return al_fx_sub(w, int64_t{4294967296LL});
    } else {
      return w;
    }
  } else if (al_equal(wty, "b1")) {
    return (v & int64_t{1});
  } else {
    return v;
  }
}

/// Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode.
[[nodiscard]] AlVal xa_be_a64_lower_inst(auto ins, auto ipos, auto air_fn, auto ctx, auto st) {
  const auto opstr = xa_be_a64_op_str(xa_air_inst_op(ins));
  const auto c0 = al_if((al_len(opstr) > int64_t{0}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
  return xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0);
}

/// Select the private pre-RA packed negative product, preserving the scalar operand and NaN order.
// local
[[nodiscard]] AlVal xa_be_a64_lower_fmls(auto ins, auto ctx, auto st) {
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto args = xa_air_inst_args(ins);
  const auto lm = al_at_c<2>(ctx);
  const auto vm = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto dst = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), lm, vm, fr);
  return xa_be_a64_emit_v_neon_fma(
    al_sym("v-fmls"),
    xa_be_a64_v_arr_of(xa_air_v_dst_type(d)),
    dst,
    al_head(args),
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    lm,
    vm,
    fr,
    al_at_c<1>(ctx),
    st
  );
}

/// Dispatch private packed subtraction separately from portable AIR-L operations.
[[nodiscard]] AlVal xa_be_a64_lower_inst_op(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0) {
  if (al_equal(opstr, "v.a64.fmls")) {
    return xa_be_a64_lower_fmls(ins, ctx, st);
  } else {
    return xa_be_a64_lower_inst_portable(ins, ipos, air_fn, ctx, st, opstr, c0);
  }
}

/// Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_portable(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto fn_lbl_map = al_at_c<0>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto ra_res = al_at_c<5>(ctx);
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto has_d0 = al_is_pair(dsts);
  const auto d0 = al_if(al_truthy(has_d0), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
  const auto d0_ty = al_if(al_truthy(has_d0), [&]() { return xa_air_v_dst_type(d0); }, [&]() { return "val"; });
  const auto d0_xloc = al_if(al_truthy(has_d0), [&]() { return xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr); }, [&]() { return nullptr; });
  if (c0 == int64_t{108}) {
    return xa_be_a64_lower_inst_op_low(
      ins,
      ipos,
      ctx,
      st,
      opstr,
      args,
      dsts,
      data_map,
      loc_map,
      vmap,
      fr,
      valtbl,
      d0,
      d0_ty,
      d0_xloc
    );
  } else if (c0 == int64_t{99}) {
    return xa_be_a64_lower_inst_op_c(ins, ctx, st, opstr, args, dsts, valtbl);
  } else if (c0 == int64_t{104}) {
    if (al_equal(opstr, "h.const")) {
      return xa_be_a64_store_const_xloc(d0_xloc, al_head(args), true, data_map, st);
    } else if (al_equal(opstr, "h.refine")) {
      return xa_be_a64_move_op_to_xloc(
        d0_xloc,
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      );
    } else if (al_equal(opstr, "h.mv.call")) {
      return xa_be_a64_emit_call_clo_ex(
        dsts,
        args,
        loc_map,
        vmap,
        fr,
        valtbl,
        data_map,
        al_at_c<8>(ctx),
        st
      );
    } else if (al_equal(opstr, "h.clo.new")) {
      return xa_be_a64_emit_clo_new(d0_xloc, args, fn_lbl_map, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "h.arena.enter")) {
      return xa_be_a64_emit(al_list(al_sym("bl"), "rt_arena_enter"), st);
    } else if (al_equal(opstr, "h.arena.exit")) {
      return xa_be_a64_emit_arena_exit(dsts, args, ipos, ra_res, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "h.catch.enter")) {
      return xa_be_a64_emit_catch_enter(args, blk_lbl_map, bmap, st);
    } else if (al_equal(opstr, "h.catch.exit")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{208}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}), _x_th_2);
      return xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
        _x_th_3
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
    }
  } else if (c0 == int64_t{118}) {
    if (!(al_truthy(xa_be_a64_v_chk_inst(opstr, args, d0_ty, valtbl)))) {
      return st;
    } else if (al_equal(opstr, "v.load")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
      return xa_be_a64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.store")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
      const auto vty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); });
      return xa_be_a64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.add") ||
      al_equal(opstr, "v.sub") ||
      al_equal(opstr, "v.mul") ||
      al_equal(opstr, "v.min") ||
      al_equal(opstr, "v.max") ||
      al_equal(opstr, "v.cmpeq") ||
      al_equal(opstr, "v.cmpgt") ||
      al_equal(opstr, "v.or") ||
      al_equal(opstr, "v.and") ||
      al_equal(opstr, "v.xor") ||
      al_equal(opstr, "v.div")) {
      const auto op_a = al_nth(int64_t{0}, args);
      const auto op_b = al_nth(int64_t{1}, args);
      const auto vty = xa_air_v_op_type(op_a, valtbl);
      const auto mn = xa_be_a64_v_neon_mn(opstr, al_nth(int64_t{0}, xa_be_a64_vec_info(vty)));
      if (!al_is_null(mn)) {
        return xa_be_a64_emit_v_neon_bin(
          mn,
          xa_be_a64_v_op_arr(opstr, vty),
          d0_xloc,
          op_a,
          op_b,
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
      } else if (al_equal(opstr, "v.min") || al_equal(opstr, "v.max")) {
        return xa_be_a64_emit_v_neon_minmax(
          al_equal(opstr, "v.min"),
          vty,
          d0_xloc,
          op_a,
          op_b,
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
      } else {
        return xa_be_a64_emit_v_lane_op(
          opstr,
          d0_xloc,
          vty,
          op_a,
          op_b,
          nullptr,
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
      }
    } else if (al_equal(opstr, "v.sqrt")) {
      return xa_be_a64_emit_v_neon_un(
        al_sym("v-fsqrt"),
        xa_be_a64_v_arr_of(d0_ty),
        d0_xloc,
        al_head(args),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else if (al_equal(opstr, "v.sdot")) {
      return xa_be_a64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.f16.widen")) {
      return xa_be_a64_emit_vf16_widen(d0_xloc, args, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.f16.narrow")) {
      return xa_be_a64_emit_vf16_narrow(d0_xloc, args, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.fma")) {
      const auto op_a = al_nth(int64_t{0}, args);
      const auto op_b = al_nth(int64_t{1}, args);
      const auto op_c = al_nth(int64_t{2}, args);
      const auto vty = xa_air_v_op_type(op_a, valtbl);
      const auto mn = xa_be_a64_v_neon_mn(opstr, al_nth(int64_t{0}, xa_be_a64_vec_info(vty)));
      if (al_is_null(mn)) {
        return xa_be_a64_emit_v_lane_op(
          opstr,
          d0_xloc,
          vty,
          op_a,
          op_b,
          op_c,
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
      } else {
        return xa_be_a64_emit_v_neon_fma(
          mn,
          xa_be_a64_v_arr_of(vty),
          d0_xloc,
          op_a,
          op_b,
          op_c,
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
      }
    } else if (al_equal(opstr, "v.movemask")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      return xa_be_a64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh")) {
      const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
      return xa_be_a64_emit_v_pack(
        d0_xloc,
        al_nth(int64_t{0}, rem),
        al_nth(int64_t{1}, rem),
        al_equal(opstr, "v.packh"),
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else if (al_equal(opstr, "v.broadcast")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      return xa_be_a64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.reduce")) {
      const auto r = xa_be_a64_emit_v_neon_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
      if (al_is_null(r)) {
        return xa_be_a64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
      } else {
        return r;
      }
    } else if (al_equal(opstr, "v.widen")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      return xa_be_a64_emit_v_widen(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "v.extract")) {
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
      return xa_be_a64_emit_v_extract(
        d0_xloc,
        d0_ty,
        al_nth(int64_t{0}, rem),
        xa_air_v_op_arg1(al_nth(int64_t{1}, rem)),
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else if (al_equal(opstr, "v.zeroupper")) {
      return st;
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
  }
}

/// Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`).
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_low(auto ins, auto ipos, auto ctx, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{108}:
      {
        if (al_equal(opstr, "l.load")) {
          return xa_be_a64_emit_load(d0_xloc, args, d0_ty, nullptr, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.load.imm") ||
          al_equal(opstr, "l.load.vol") ||
          al_equal(opstr, "l.load.acq") ||
          al_equal(opstr, "l.load.sc")) {
          return xa_be_a64_emit_load(
            d0_xloc,
            args,
            d0_ty,
            (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.loadx")) {
          return xa_be_a64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.lt")) {
          return xa_be_a64_emit_cmp_b1(
            "lt",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.le")) {
          return xa_be_a64_emit_cmp_b1(
            "le",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{115}:
      {
        if (al_equal(opstr, "l.store") || al_equal(opstr, "l.store.vol")) {
          return xa_be_a64_emit_store(args, nullptr, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.sub")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("sub-r"),
            al_sym("sub"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            d0_ty,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.store.rel") || al_equal(opstr, "l.store.sc")) {
          return xa_be_a64_emit_store(args, true, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.storex")) {
          return xa_be_a64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.store.wb")) {
          return xa_be_a64_emit_store_wb(args, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.shl")) {
          return xa_be_a64_emit_shift(
            "shl",
            al_str(d0_ty),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.shr")) {
          return xa_be_a64_emit_shift(
            "shr",
            al_str(d0_ty),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.sar")) {
          return xa_be_a64_emit_shift(
            "sar",
            al_str(d0_ty),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem")) {
          return xa_be_a64_leaf_tag_div(
            data_map,
            d0,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_a64_emit_divrem(
              opstr,
              d0_ty,
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              xa_air_inst_attrs(ins),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            )
          );
        } else if (al_equal(opstr, "l.sext")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
          const auto sty = al_str(xa_air_v_op_type(src_op, valtbl));
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, sty, true, _x_th_2);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
        } else if (al_equal(opstr, "l.sub.ovf") || al_equal(opstr, "l.sub.c")) {
          const auto d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
          return al_tail(xa_be_a64_emit_alu_ovf_core(
            (al_equal(opstr, "l.sub.ovf") ? al_sym("sub-ovf") : al_sym("sub-c")),
            d0_xloc,
            d1_xloc,
            true,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          ));
        } else if (al_equal(opstr, "l.select")) {
          const auto op_c = al_nth(int64_t{0}, args);
          const auto op_t = al_nth(int64_t{1}, args);
          const auto op_f = al_nth(int64_t{2}, args);
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
          const auto gpr_ok = (!al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(d0_ty))));
          const auto kt = al_if(al_truthy(gpr_ok), [&]() { return xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr); }, [&]() { return nullptr; });
          const auto kf = al_if(al_truthy(gpr_ok), [&]() { return xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr); }, [&]() { return nullptr; });
          if (al_equal(op_t, op_f)) {
            return xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, nullptr, data_map, st);
          } else if (al_truthy(gpr_ok) &&
            (!(al_eq(al_head(kt), al_sym("mem")) && al_eq(al_head(kf), al_sym("mem"))))) {
            const auto cg = al_if(al_eq(xa_air_v_op_tag(op_c), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto st1 = [&]() -> AlVal {
              if (cg >= int64_t{0}) {
                return xa_be_a64_emit(al_list(al_sym("cmp-i"), cg, int64_t{0}), st);
              } else {
                [[maybe_unused]] const auto _x_th_1 = st;
                [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_c, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
                return xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_2);
              }
            }();
            const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
            const auto st2 = xa_be_a64_emit_select_csel(
              r_d,
              "ne",
              kt,
              kf,
              op_t,
              op_f,
              loc_map,
              vmap,
              fr,
              data_map,
              st1
            );
            if (dg >= int64_t{0}) {
              return st2;
            } else {
              return xa_be_a64_store_gpr(d0_xloc, int64_t{16}, st2);
            }
          } else if ((dx >= int64_t{0}) && al_equal(al_str(d0_ty), "f64")) {
            const auto cg = al_if(al_eq(xa_air_v_op_tag(op_c), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto st1 = [&]() -> AlVal {
              if (cg >= int64_t{0}) {
                return xa_be_a64_emit(al_list(al_sym("cmp-i"), cg, int64_t{0}), st);
              } else {
                [[maybe_unused]] const auto _x_th_1 = st;
                [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_c, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
                return xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_2);
              }
            }();
            return xa_be_a64_emit_select_fcsel(dx, "ne", op_t, op_f, loc_map, vmap, fr, data_map, st1);
          } else {
            const auto lf_r = xa_be_a64_new_lbl(".Lself_", st);
            const auto lf = al_head(lf_r);
            const auto ldn_r = xa_be_a64_new_lbl(".Lseldn_", al_tail(lf_r));
            const auto ldn = al_head(ldn_r);
            [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_c, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{16}, lf), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("b"), ldn), _x_th_4);
            [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("lbl"), lf), _x_th_5);
            [[maybe_unused]] const auto _x_th_7 = xa_be_a64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, nullptr, data_map, _x_th_6);
            return xa_be_a64_emit(al_list(al_sym("lbl"), ldn), _x_th_7);
          }
        } else if (al_equal(opstr, "l.sym.addr")) {
          const auto lbl = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), r_d, lbl), _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
        } else if (al_equal(opstr, "l.sys")) {
          const auto cmod_c = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
          const auto td = al_if(al_is_null(cmod_c), [&]() { return nullptr; }, [&]() { return xa_cmod_target_desc(cmod_c); });
          if ((!al_is_null(td)) && al_truthy(xa_tgt_apple_p(td))) {
            throw std::runtime_error(al_str("Apple targets forbid raw Linux l.sys/svc instruction"));
          } else {
            const auto sys_regs = sexp("x8", "x0", "x1", "x2", "x3", "x4", "x5");
            const auto a0 = al_head(args);
            const auto sys_args = [&]() -> AlVal {
              if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))) {
                const auto sname = al_string_downcase(xa_air_v_op_arg1(a0));
                const auto snum = xa_be_a64_sys_num(sname);
                if (al_is_null(snum)) {
                  throw std::runtime_error(al_str(al_cat("Unknown Linux AArch64 syscall name in l.sys: ", sname)));
                } else {
                  return al_cons(al_list(al_sym("imm-i"), snum), al_tail(args));
                }
              } else {
                return args;
              }
            }();
            const auto sp = xa_be_a64_mv_reg_pairs_typed(
              sys_args,
              sys_regs,
              nullptr,
              loc_map,
              vmap,
              nullptr,
              nullptr
            );
            const auto movs = al_if(al_is_null(al_head(sp)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(sp), "x16"); });
            [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
              if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
                throw std::runtime_error(al_str(al_cat("A64 syscall parcopy error: ", al_nth(int64_t{1}, movs))));
              } else {
                return xa_be_a64_emit_parcopy_movs(movs, fr, st);
              }
            }();
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_imm_typed_args(al_tail(sp), loc_map, vmap, fr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("svc"), int64_t{0}), _x_th_2);
            return xa_be_a64_store_gpr(d0_xloc, int64_t{0}, _x_th_3);
          }
        } else if (al_equal(opstr, "l.spin-hint")) {
          return xa_be_a64_emit(al_list(al_sym("yield")), st);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  return xa_be_a64_lower_inst_op_g2(
    ins,
    ipos,
    ctx,
    st,
    opstr,
    args,
    dsts,
    data_map,
    loc_map,
    vmap,
    fr,
    valtbl,
    d0,
    d0_ty,
    d0_xloc
  );
}

/// Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g2(auto ins, auto ipos, auto ctx, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{97}:
      {
        if (al_equal(opstr, "l.add")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("add-r"),
            al_sym("add"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            d0_ty,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.and")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("and-r"),
            al_sym("and"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            d0_ty,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.alloc")) {
          return xa_be_a64_emit_alloc(
            d0_xloc,
            args,
            xa_air_inst_attrs(ins),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_a64_csp_saves(ctx, ipos),
            st
          );
        } else if (al_equal(opstr, "l.alloc.fill")) {
          return xa_be_a64_emit_alloc(
            d0_xloc,
            args,
            xa_air_inst_attrs(ins),
            true,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            nullptr,
            st
          );
        } else if (al_equal(opstr, "l.addr")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
            al_nth(int64_t{0}, args),
            r_d,
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_bitm(
            al_sym("and-bm"),
            al_sym("and-r"),
            r_d,
            r_d,
            int64_t{-8},
            int64_t{17},
            _x_th_2
          );
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
        } else if (al_equal(opstr, "l.alloca")) {
          const auto dname = al_str(xa_air_v_dst_name(d0));
          const auto aoff = al_get(xa_be_a64_fr_alloca_map(fr), dname);
          if (al_is_null(aoff)) {
            throw std::runtime_error(al_str(al_cat("Missing A64 alloca frame slot for: ", dname)));
          } else {
            const auto eff_off = (xa_be_a64_fr_alloca_base(fr) + aoff);
            const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
            const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
            const auto st1 = xa_be_a64_emit_add_off(r_d, int64_t{29}, eff_off, int64_t{17}, st);
            return xa_be_a64_store_gpr(d0_xloc, r_d, st1);
          }
        } else if (al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.add.c")) {
          const auto d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
          return al_tail(xa_be_a64_emit_alu_ovf_core(
            (al_equal(opstr, "l.add.ovf") ? al_sym("add-ovf") : al_sym("add-c")),
            d0_xloc,
            d1_xloc,
            true,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          ));
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{101}:
      {
        if (al_equal(opstr, "l.eq")) {
          return xa_be_a64_emit_cmp_b1(
            "eq",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{110}:
      {
        if (al_equal(opstr, "l.ne")) {
          return xa_be_a64_emit_cmp_b1(
            "ne",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.not")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("mvn-r"), r_d, r_d), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_3);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_4);
        } else if (al_equal(opstr, "l.neg")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("neg-r"), r_d, r_d), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_3);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_4);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{103}:
      {
        if (al_equal(opstr, "l.gt")) {
          return xa_be_a64_emit_cmp_b1(
            "gt",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.ge")) {
          return xa_be_a64_emit_cmp_b1(
            "ge",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{117}:
      {
        if (al_equal(opstr, "l.ult")) {
          return xa_be_a64_emit_cmp_b1(
            "cc",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.ule")) {
          return xa_be_a64_emit_cmp_b1(
            "ls",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.ugt")) {
          return xa_be_a64_emit_cmp_b1(
            "hi",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.uge")) {
          return xa_be_a64_emit_cmp_b1(
            "cs",
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem")) {
          return xa_be_a64_leaf_tag_div(
            data_map,
            d0,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_a64_emit_divrem(
              opstr,
              d0_ty,
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              xa_air_inst_attrs(ins),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            )
          );
        } else if (al_equal(opstr, "l.umulh")) {
          const auto op_a = al_nth(int64_t{0}, args);
          const auto op_b = al_nth(int64_t{1}, args);
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          const auto bg = al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
          const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
          const auto rb = al_if((bg >= int64_t{0}), [&]() { return bg; }, [&]() { return int64_t{17}; });
          const auto st1 = al_if((ag >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
          const auto st2 = al_if((bg >= int64_t{0}), [&]() { return st1; }, [&]() { return xa_be_a64_load_op_gpr(op_b, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st1); });
          [[maybe_unused]] const auto _x_th_1 = st2;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("umulh"), r_d, ra, rb), _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{118}:
      {
        if (al_equal(opstr, "l.val.bits") || al_equal(opstr, "l.val.from.i64")) {
          return xa_be_a64_move_op_to_xloc(
            d0_xloc,
            al_head(args),
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{112}:
      {
        if (al_equal(opstr, "l.ptr.add")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("add-r"),
            al_sym("add"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            "i64",
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.ptr.to.i64")) {
          return xa_be_a64_move_op_to_xloc(
            d0_xloc,
            al_head(args),
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.popcnt")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          const auto dty = al_str(d0_ty);
          const auto s0 = xa_be_a64_load_op_gpr(
            al_head(args),
            int64_t{16},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
          const auto s1 = [&]() -> AlVal {
            if (al_equal(dty, "i8")) {
              return xa_be_a64_emit(
                al_list(al_sym("and-bm"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{7}),
                s0
              );
            } else if (al_equal(dty, "i16")) {
              return xa_be_a64_emit(
                al_list(al_sym("and-bm"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{15}),
                s0
              );
            } else if (al_equal(dty, "i32")) {
              return xa_be_a64_emit(
                al_list(al_sym("and-bm"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{31}),
                s0
              );
            } else {
              return s0;
            }
          }();
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fmov-dx"), int64_t{31}, int64_t{16}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cnt-8b"), int64_t{31}, int64_t{31}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("addv-8b"), int64_t{31}, int64_t{31}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("fmov-xd"), r_d, int64_t{31}), _x_th_4);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_5);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  return xa_be_a64_lower_inst_op_g3(
    ins,
    st,
    opstr,
    args,
    dsts,
    data_map,
    loc_map,
    vmap,
    fr,
    valtbl,
    d0_ty,
    d0_xloc
  );
}

/// Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g3(auto ins, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{116}:
      {
        if (al_equal(opstr, "l.tag")) {
          const auto tg = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
            al_nth(int64_t{0}, args),
            r_d,
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_add_off(r_d, r_d, tg, int64_t{17}, _x_th_2);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
        } else if (al_equal(opstr, "l.trunc")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
          const auto wty = al_str(d0_ty);
          if (al_eq(xa_air_v_op_tag(src_op), al_sym("imm-i")) &&
            al_is_int(xa_air_v_op_arg1(src_op)) &&
            (!al_is_f64(xa_air_v_op_arg1(src_op))) &&
            al_truthy(xa_be_a64_fixnum_fits(xa_air_v_op_arg1(src_op)))) {
            return xa_be_a64_store_const_xloc(
              d0_xloc,
              al_list(al_sym("imm-i"), xa_be_a64_fold_trunc_imm(xa_air_v_op_arg1(src_op), wty)),
              nullptr,
              data_map,
              st
            );
          } else {
            const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, wty, true, _x_th_2);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
          }
        } else if (al_equal(opstr, "l.tc.load")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
          const auto sname = xa_air_v_tc_slot_name(al_head(rem));
          const auto sinfo = xa_air_tc_slot_info(sname);
          const auto off = al_nth(int64_t{0}, sinfo);
          const auto has_idx = (xa_list_len(rem) >= int64_t{2});
          const auto op_idx = al_if(al_truthy(has_idx), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
          const auto idx_imm = al_and(has_idx, [&]() -> AlVal { return al_eq(xa_air_v_op_tag(op_idx), al_sym("imm-i")); });
          const auto eff_off = al_if(al_truthy(idx_imm), [&]() { return (off + (int64_t{8} * xa_air_v_op_arg1(op_idx))); }, [&]() { return off; });
          const auto mty = (al_truthy(xa_air_v_float_type_p(d0_ty)) ? "f64" : "i64");
          if ((!al_truthy(has_idx)) || al_truthy(idx_imm)) {
            return xa_be_a64_load_from_mem(d0_xloc, mty, int64_t{28}, eff_off, fr, st);
          } else {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
              op_idx,
              int64_t{16},
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              _x_th_1
            );
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
              al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{28}, int64_t{16}, int64_t{3}),
              _x_th_2
            );
            return xa_be_a64_load_from_mem(d0_xloc, mty, int64_t{16}, off, fr, _x_th_3);
          }
        } else if (al_equal(opstr, "l.tc.store")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
          const auto sname = xa_air_v_tc_slot_name(al_head(rem));
          const auto sinfo = xa_air_tc_slot_info(sname);
          const auto off = al_nth(int64_t{0}, sinfo);
          const auto nrem = xa_list_len(rem);
          const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "i64"; });
          if (nrem == int64_t{2}) {
            return xa_be_a64_store_to_mem(
              mty,
              int64_t{28},
              off,
              al_nth(int64_t{1}, rem),
              nullptr,
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
          } else {
            const auto op_idx = al_nth(int64_t{1}, rem);
            const auto op_v = al_nth(int64_t{2}, rem);
            if (al_eq(xa_air_v_op_tag(op_idx), al_sym("imm-i"))) {
              return xa_be_a64_store_to_mem(
                mty,
                int64_t{28},
                (off + (int64_t{8} * xa_air_v_op_arg1(op_idx))),
                op_v,
                nullptr,
                loc_map,
                vmap,
                fr,
                data_map,
                st
              );
            } else {
              [[maybe_unused]] const auto _x_th_1 = st;
              [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
                op_idx,
                int64_t{16},
                loc_map,
                vmap,
                fr,
                nullptr,
                data_map,
                _x_th_1
              );
              [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
                al_list(al_sym("add-r-lsl"), int64_t{16}, int64_t{28}, int64_t{16}, int64_t{3}),
                _x_th_2
              );
              return xa_be_a64_store_to_mem(
                mty,
                int64_t{16},
                off,
                op_v,
                nullptr,
                loc_map,
                vmap,
                fr,
                data_map,
                _x_th_3
              );
            }
          }
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{105}:
      {
        if (al_equal(opstr, "l.i64.to.ptr")) {
          return xa_be_a64_move_op_to_xloc(
            d0_xloc,
            al_head(args),
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.isa")) {
          return xa_be_a64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.icache.flush")) {
          const auto ldc_r = xa_be_a64_new_lbl(".La_icdc_", st);
          const auto ldc = al_head(ldc_r);
          const auto ldcd_r = xa_be_a64_new_lbl(".La_icdcd_", al_tail(ldc_r));
          const auto ldcd = al_head(ldcd_r);
          const auto lic_r = xa_be_a64_new_lbl(".La_icic_", al_tail(ldcd_r));
          const auto lic = al_head(lic_r);
          const auto licd_r = xa_be_a64_new_lbl(".La_icicd_", al_tail(lic_r));
          const auto licd = al_head(licd_r);
          const auto ldn_r = xa_be_a64_new_lbl(".La_icdn_", al_tail(licd_r));
          const auto ldn = al_head(ldn_r);
          [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
            al_list(al_sym("stp-pre"), int64_t{9}, int64_t{10}, int64_t{31}, int64_t{-4}),
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
            al_list(al_sym("stp-off"), int64_t{11}, int64_t{12}, int64_t{31}, int64_t{2}),
            _x_th_2
          );
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(
            al_nth(int64_t{0}, args),
            int64_t{16},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            _x_th_3
          );
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_load_op_gpr(
            al_nth(int64_t{1}, args),
            int64_t{10},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            _x_th_4
          );
          [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{9}, int64_t{16}), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_6);
          [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("bcond"), "le", ldn), _x_th_7);
          [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{10}, int64_t{9}, int64_t{10}), _x_th_8);
          [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("mrs-ctr-el0"), int64_t{11}), _x_th_9);
          [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(
            al_list(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{16}, int64_t{19}),
            _x_th_10
          );
          [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}), _x_th_11);
          [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("lslv"), int64_t{12}, int64_t{16}, int64_t{12}), _x_th_12);
          [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{16}, int64_t{12}, int64_t{1}), _x_th_13);
          [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(al_list(al_sym("mvn-r"), int64_t{16}, int64_t{16}), _x_th_14);
          [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(al_list(al_sym("and-r"), int64_t{16}, int64_t{9}, int64_t{16}), _x_th_15);
          [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit(al_list(al_sym("lbl"), ldc), _x_th_16);
          [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{10}), _x_th_17);
          [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", ldcd), _x_th_18);
          [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit(al_list(al_sym("dc-cvau"), int64_t{16}), _x_th_19);
          [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit(
            al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{12}),
            _x_th_20
          );
          [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit(al_list(al_sym("b"), ldc), _x_th_21);
          [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit(al_list(al_sym("lbl"), ldcd), _x_th_22);
          [[maybe_unused]] const auto _x_th_24 = xa_be_a64_emit(al_list(al_sym("dsb-ish")), _x_th_23);
          [[maybe_unused]] const auto _x_th_25 = xa_be_a64_emit(
            al_list(al_sym("and-bm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}),
            _x_th_24
          );
          [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}), _x_th_25);
          [[maybe_unused]] const auto _x_th_27 = xa_be_a64_emit(al_list(al_sym("lslv"), int64_t{12}, int64_t{16}, int64_t{12}), _x_th_26);
          [[maybe_unused]] const auto _x_th_28 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{16}, int64_t{12}, int64_t{1}), _x_th_27);
          [[maybe_unused]] const auto _x_th_29 = xa_be_a64_emit(al_list(al_sym("mvn-r"), int64_t{16}, int64_t{16}), _x_th_28);
          [[maybe_unused]] const auto _x_th_30 = xa_be_a64_emit(al_list(al_sym("and-r"), int64_t{16}, int64_t{9}, int64_t{16}), _x_th_29);
          [[maybe_unused]] const auto _x_th_31 = xa_be_a64_emit(al_list(al_sym("lbl"), lic), _x_th_30);
          [[maybe_unused]] const auto _x_th_32 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{10}), _x_th_31);
          [[maybe_unused]] const auto _x_th_33 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", licd), _x_th_32);
          [[maybe_unused]] const auto _x_th_34 = xa_be_a64_emit(al_list(al_sym("ic-ivau"), int64_t{16}), _x_th_33);
          [[maybe_unused]] const auto _x_th_35 = xa_be_a64_emit(
            al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{12}),
            _x_th_34
          );
          [[maybe_unused]] const auto _x_th_36 = xa_be_a64_emit(al_list(al_sym("b"), lic), _x_th_35);
          [[maybe_unused]] const auto _x_th_37 = xa_be_a64_emit(al_list(al_sym("lbl"), licd), _x_th_36);
          [[maybe_unused]] const auto _x_th_38 = xa_be_a64_emit(al_list(al_sym("dsb-ish")), _x_th_37);
          [[maybe_unused]] const auto _x_th_39 = xa_be_a64_emit(al_list(al_sym("isb")), _x_th_38);
          [[maybe_unused]] const auto _x_th_40 = xa_be_a64_emit(al_list(al_sym("lbl"), ldn), _x_th_39);
          [[maybe_unused]] const auto _x_th_41 = xa_be_a64_emit(
            al_list(al_sym("ldp-off"), int64_t{11}, int64_t{12}, int64_t{31}, int64_t{2}),
            _x_th_40
          );
          return xa_be_a64_emit(
            al_list(al_sym("ldp-post"), int64_t{9}, int64_t{10}, int64_t{31}, int64_t{4}),
            _x_th_41
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{104}:
      {
        if (al_equal(opstr, "l.hp.get")) {
          return xa_be_a64_store_gpr(d0_xloc, int64_t{27}, st);
        } else if (al_equal(opstr, "l.hp.set")) {
          return xa_be_a64_load_op_gpr(
            al_head(args),
            int64_t{27},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.hl.get")) {
          return xa_be_a64_store_gpr(d0_xloc, int64_t{26}, st);
        } else if (al_equal(opstr, "l.hl.set")) {
          return xa_be_a64_load_op_gpr(
            al_head(args),
            int64_t{26},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  return xa_be_a64_lower_inst_op_g4(
    ins,
    st,
    opstr,
    args,
    dsts,
    data_map,
    loc_map,
    vmap,
    fr,
    valtbl,
    d0_ty,
    d0_xloc
  );
}

/// Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g4(auto ins, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{102}:
      {
        if (al_equal(opstr, "l.fix.word")) {
          if (al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))) {
            return xa_be_a64_move_op_to_xloc(
              d0_xloc,
              al_head(args),
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              st
            );
          } else {
            const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_bitm(
              al_sym("and-bm"),
              al_sym("and-r"),
              r_d,
              r_d,
              int64_t{-8},
              int64_t{17},
              _x_th_2
            );
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
          }
        } else if (al_equal(opstr, "l.fp.get")) {
          return xa_be_a64_store_gpr(d0_xloc, int64_t{29}, st);
        } else if (al_equal(opstr, "l.fadd") ||
          al_equal(opstr, "l.fsub") ||
          al_equal(opstr, "l.fmul") ||
          al_equal(opstr, "l.fdiv")) {
          const auto f32_p = al_equal(al_str(d0_ty), "f32");
          const auto fop = [&]() -> AlVal {
            if (al_equal(opstr, "l.fadd")) {
              return al_sym("fadd-d");
            } else if (al_equal(opstr, "l.fsub")) {
              return al_sym("fsub-d");
            } else if (al_equal(opstr, "l.fmul")) {
              return al_sym("fmul-d");
            } else {
              return al_sym("fdiv-d");
            }
          }();
          return xa_be_a64_emit_fpr_binop(
            fop,
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            (al_truthy(f32_p) ? "f32" : "f64"),
            f32_p
          );
        } else if (al_equal(opstr, "l.fsqrt")) {
          const auto f32_p = al_equal(al_str(d0_ty), "f32");
          const auto ety = (al_truthy(f32_p) ? "f32" : "f64");
          const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
          const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
          const auto s0 = xa_be_a64_load_op_fpr_typed(al_head(args), ety, tx, loc_map, vmap, fr, data_map, st);
          const auto s1 = [&]() -> AlVal {
            if (al_truthy(f32_p)) {
              [[maybe_unused]] const auto _x_th_1 = s0;
              [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcvt-ds"), tx, tx), _x_th_1);
              [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("fsqrt-d"), tx, tx), _x_th_2);
              return xa_be_a64_emit(al_list(al_sym("fcvt-sd"), tx, tx), _x_th_3);
            } else {
              return xa_be_a64_emit(al_list(al_sym("fsqrt-d"), tx, tx), s0);
            }
          }();
          return xa_be_a64_store_fpr(d0_xloc, tx, fr, s1);
        } else if (al_equal(opstr, "l.ffloor") || al_equal(opstr, "l.fceil") || al_equal(opstr, "l.ftrunc")) {
          const auto aop = [&]() -> AlVal {
            if (al_equal(opstr, "l.ffloor")) {
              return al_sym("frintm-d");
            } else if (al_equal(opstr, "l.fceil")) {
              return al_sym("frintp-d");
            } else {
              return al_sym("frintz-d");
            }
          }();
          const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
          const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
          const auto s0 = xa_be_a64_load_op_fpr_typed(al_head(args), "f64", tx, loc_map, vmap, fr, data_map, st);
          const auto s1 = xa_be_a64_emit(al_list(aop, tx, tx), s0);
          return xa_be_a64_store_fpr(d0_xloc, tx, fr, s1);
        } else if (al_equal(opstr, "l.fma")) {
          return xa_be_a64_emit_fma(
            d0_xloc,
            d0_ty,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_nth(int64_t{2}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.fmsub")) {
          return xa_be_a64_emit_fma_op(
            true,
            d0_xloc,
            d0_ty,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_nth(int64_t{2}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.f16.widen")) {
          return xa_be_a64_emit_f16_widen(d0_xloc, al_head(args), loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.f16.narrow")) {
          return xa_be_a64_emit_f16_narrow(d0_xloc, al_head(args), loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.fcmp")) {
          return xa_be_a64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
        } else if (al_equal(opstr, "l.fmin") || al_equal(opstr, "l.fmax")) {
          return xa_be_a64_emit_fminmax(
            opstr,
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.fence")) {
          const auto io_ord = xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins));
          if (al_equal(io_ord, "io-acq")) {
            return xa_be_a64_emit(al_list(al_sym("dmb-oshld")), st);
          } else if (al_equal(io_ord, "io-rel")) {
            return xa_be_a64_emit(al_list(al_sym("dmb-osh")), st);
          } else if (al_equal(io_ord, "io-seq")) {
            return xa_be_a64_emit(al_list(al_sym("dsb-sy")), st);
          } else {
            const auto ord = [&]() -> AlVal {
              const auto h = xa_air_v_get_attr(xa_air_inst_attrs(ins), "ord");
              if (al_is_null(h)) {
                return "sc";
              } else {
                return al_str(al_tail(h));
              }
            }();
            if (al_equal(ord, "sc") || al_equal(ord, "acqrel")) {
              return xa_be_a64_emit(al_list(al_sym("dmb-ish")), st);
            } else {
              return st;
            }
          }
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{122}:
      {
        if (al_equal(opstr, "l.zext")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
          const auto sty = al_str(xa_air_v_op_type(src_op, valtbl));
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          const auto st1 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, st);
          [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
            if (!(al_equal(sty, "b1"))) {
              return xa_be_a64_wrap_reg_width(r_d, sty, nullptr, st1);
            } else if (al_truthy(xa_air_opt_l_cmp_result_p(src_op, valtbl))) {
              return st1;
            } else {
              return xa_be_a64_emit(al_list(al_sym("and-bm"), r_d, r_d, int64_t{0}, int64_t{0}), st1);
            }
          }();
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  return xa_be_a64_lower_inst_op_g5(
    st,
    opstr,
    args,
    dsts,
    data_map,
    loc_map,
    vmap,
    fr,
    valtbl,
    d0_ty,
    d0_xloc
  );
}

/// Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g5(auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{109}:
      {
        if (al_equal(opstr, "l.mul")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("mul"),
            al_sym("mul"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_str(d0_ty),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.mul.ovf")) {
          const auto d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
          return al_tail(xa_be_a64_emit_alu_ovf_core(
            al_sym("mul-ovf"),
            d0_xloc,
            d1_xloc,
            true,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          ));
        } else if (al_equal(opstr, "l.mulh")) {
          const auto op_a = al_nth(int64_t{0}, args);
          const auto op_b = al_nth(int64_t{1}, args);
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          const auto bg = al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
          const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
          const auto rb = al_if((bg >= int64_t{0}), [&]() { return bg; }, [&]() { return int64_t{17}; });
          const auto st1 = al_if((ag >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
          const auto st2 = al_if((bg >= int64_t{0}), [&]() { return st1; }, [&]() { return xa_be_a64_load_op_gpr(op_b, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st1); });
          [[maybe_unused]] const auto _x_th_1 = st2;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("smulh"), r_d, ra, rb), _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
        } else if (al_equal(opstr, "l.memcpy")) {
          const auto op_len = al_nth(int64_t{2}, args);
          const auto imm_p = (al_eq(xa_air_v_op_tag(op_len), al_sym("imm-i")) &&
            al_is_int(xa_air_v_op_arg1(op_len)) &&
            (!al_is_f64(xa_air_v_op_arg1(op_len))));
          const auto imm_n = al_if(al_truthy(imm_p), [&]() { return xa_air_v_op_arg1(op_len); }, [&]() { return int64_t{-1}; });
          if (al_truthy(imm_p) && (imm_n <= int64_t{0})) {
            return st;
          } else if (al_truthy(imm_p) && (imm_n <= int64_t{64})) {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fixed_args_setup(
              al_list(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)),
              nullptr,
              valtbl,
              loc_map,
              vmap,
              fr,
              data_map,
              _x_th_1
            );
            return xa_be_a64_emit_memcpy_unroll(int64_t{0}, imm_n, _x_th_2);
          } else {
            const auto l8_r = xa_be_a64_new_lbl(".Lmcp8_", st);
            const auto l8 = al_head(l8_r);
            const auto lt_r = xa_be_a64_new_lbl(".Lmcpt_", al_tail(l8_r));
            const auto lt = al_head(lt_r);
            const auto ltl_r = xa_be_a64_new_lbl(".Lmcptl_", al_tail(lt_r));
            const auto ltl = al_head(ltl_r);
            const auto ldn_r = xa_be_a64_new_lbl(".Lmcdn_", al_tail(ltl_r));
            const auto ldn = al_head(ldn_r);
            [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fixed_args_setup(
              args,
              nullptr,
              valtbl,
              loc_map,
              vmap,
              fr,
              data_map,
              _x_th_1
            );
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "le", ldn), _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}), _x_th_4);
            [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bcond"), "lo", lt), _x_th_5);
            [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("lbl"), l8), _x_th_6);
            [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_7);
            [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_8);
            [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}), _x_th_9);
            [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_10);
            [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{8}), _x_th_11);
            [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}), _x_th_12);
            [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", l8), _x_th_13);
            [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(al_list(al_sym("lbl"), lt), _x_th_14);
            [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{2}, ldn), _x_th_15);
            [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit(al_list(al_sym("lbl"), ltl), _x_th_16);
            [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit(al_list(al_sym("ldr-b"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_17);
            [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit(al_list(al_sym("str-b"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_18);
            [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_19);
            [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_20);
            [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit(al_list(al_sym("subs-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_21);
            [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", ltl), _x_th_22);
            return xa_be_a64_emit(al_list(al_sym("lbl"), ldn), _x_th_23);
          }
        } else if (al_equal(opstr, "l.memset")) {
          const auto l8_r = xa_be_a64_new_lbl(".Lmset8_", st);
          const auto l8 = al_head(l8_r);
          const auto lt_r = xa_be_a64_new_lbl(".Lmsett_", al_tail(l8_r));
          const auto lt = al_head(lt_r);
          const auto ltl_r = xa_be_a64_new_lbl(".Lmsettl_", al_tail(lt_r));
          const auto ltl = al_head(ltl_r);
          const auto ldn_r = xa_be_a64_new_lbl(".Lmsdn_", al_tail(ltl_r));
          const auto ldn = al_head(ldn_r);
          [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fixed_args_setup(
            args,
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "le", ldn), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bcond"), "lo", lt), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
            al_list(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{7}),
            _x_th_6
          );
          [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_imm64(int64_t{16}, int64_t{72340172838076673LL}, _x_th_7);
          [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("mul"), int64_t{3}, int64_t{1}, int64_t{16}), _x_th_8);
          [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("lbl"), l8), _x_th_9);
          [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{3}, int64_t{0}, int64_t{0}), _x_th_10);
          [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_11);
          [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{8}), _x_th_12);
          [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{8}), _x_th_13);
          [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", l8), _x_th_14);
          [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(al_list(al_sym("lbl"), lt), _x_th_15);
          [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{2}, ldn), _x_th_16);
          [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit(al_list(al_sym("lbl"), ltl), _x_th_17);
          [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit(al_list(al_sym("str-b"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_18);
          [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_19);
          [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit(al_list(al_sym("subs-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_20);
          [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", ltl), _x_th_21);
          return xa_be_a64_emit(al_list(al_sym("lbl"), ldn), _x_th_22);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{111}:
      {
        if (al_equal(opstr, "l.or")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("orr-r"),
            al_sym("or"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_str(d0_ty),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{120}:
      {
        if (al_equal(opstr, "l.xor")) {
          return xa_be_a64_emit_alu_gpr(
            al_sym("eor-r"),
            al_sym("xor"),
            d0_xloc,
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_str(d0_ty),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return al_str(d0_ty); });
          const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
          return xa_be_a64_emit_atomic(
            (al_equal(opstr, "l.xadd") ? "xadd" : "xchg"),
            mty,
            dsts,
            rem,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  return xa_be_a64_lower_inst_op_g6(
    st,
    opstr,
    args,
    dsts,
    data_map,
    loc_map,
    vmap,
    fr,
    d0_ty,
    d0_xloc
  );
}

/// Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_g6(auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto d0_ty, auto d0_xloc) {
  const auto xar_case_k = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{99}:
      {
        if (al_equal(opstr, "l.clo.self")) {
          return st;
        } else if (al_equal(opstr, "l.cvt.i64.f64")) {
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{17}; });
          const auto sx = xa_be_a64_op_fpr_reg(al_head(args), loc_map, vmap, fr);
          const auto rs = al_if((sx >= int64_t{0}), [&]() { return sx; }, [&]() { return int64_t{30}; });
          [[maybe_unused]] const auto _x_th_1 = al_if((sx >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr(al_head(args), int64_t{30}, loc_map, vmap, fr, data_map, st); });
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcvtzs-xd"), r_d, rs), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
            al_list(al_sym("movz"), int64_t{16}, int64_t{32768}, int64_t{3}),
            _x_th_2
          );
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("adds-i"), int64_t{31}, r_d, int64_t{1}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("csel"), r_d, int64_t{16}, r_d, "vs"), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), rs, rs), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("csel"), r_d, int64_t{16}, r_d, "vs"), _x_th_6);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_7);
        } else if (al_equal(opstr, "l.cvt.f64.i64")) {
          const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
          const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
          const auto ag = xa_be_a64_op_gpr_reg(al_head(args), loc_map, vmap, fr);
          const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
            if (ag >= int64_t{0}) {
              return st;
            } else {
              return xa_be_a64_load_op_gpr(
                al_head(args),
                int64_t{16},
                loc_map,
                vmap,
                fr,
                nullptr,
                data_map,
                st
              );
            }
          }();
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("scvtf-dx"), tx, ra), _x_th_1);
          return xa_be_a64_store_fpr(d0_xloc, tx, fr, _x_th_2);
        } else if (al_equal(opstr, "l.cvt.f32.f64")) {
          return xa_be_a64_emit_fcvt(
            al_sym("fcvt-sd"),
            "f64",
            d0_xloc,
            al_head(args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.cvt.f64.f32")) {
          return xa_be_a64_emit_fcvt(
            al_sym("fcvt-ds"),
            "f32",
            d0_xloc,
            al_head(args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else if (al_equal(opstr, "l.ctz")) {
          const auto a0 = al_head(args);
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          const auto ag = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          if (ag >= int64_t{0}) {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("rbit"), r_d, ag), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("clz"), r_d, r_d), _x_th_2);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
          } else {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("rbit"), r_d, r_d), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("clz"), r_d, r_d), _x_th_3);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_4);
          }
        } else if (al_equal(opstr, "l.clz")) {
          const auto a0 = al_head(args);
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          const auto ag = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
          if (ag >= int64_t{0}) {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("clz"), r_d, ag), _x_th_1);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
          } else {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("clz"), r_d, r_d), _x_th_2);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
          }
        } else if (al_equal(opstr, "l.cycles")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mrs-cntvct"), r_d), _x_th_1);
          return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_2);
        } else if (al_equal(opstr, "l.cpu.has")) {
          const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
          const auto raw = al_if(((!al_is_null(a0)) && al_is_str(xa_air_v_op_arg1(a0))), [&]() { return al_string_downcase(xa_air_v_op_arg1(a0)); }, [&]() { return ""; });
          const auto v = ((al_equal(raw, "asimd") || al_equal(raw, "neon") || al_equal(raw, "fp")) ? int64_t{1} : int64_t{0});
          return xa_be_a64_store_const_xloc(d0_xloc, al_list(al_sym("imm-i"), v), nullptr, nullptr, st);
        } else if (al_equal(opstr, "l.cas")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return al_str(d0_ty); });
          const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
          return xa_be_a64_emit_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{98}:
      {
        if (al_equal(opstr, "l.bitcast")) {
          const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
          const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
          const auto dty = al_str(d0_ty);
          if (al_equal(dty, "f32") && al_eq(xa_air_v_op_tag(src_op), al_sym("imm-f"))) {
            const auto dx = xa_be_a64_op_fpr_id(d0_xloc);
            const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, _x_th_1);
            return xa_be_a64_store_fpr(d0_xloc, tx, fr, _x_th_2);
          } else if (al_equal(dty, "f64") && al_truthy(xa_be_a64_f64_imm_to_fpr_p(d0_xloc, src_op))) {
            return xa_be_a64_emit_f64_imm_to_fpr(d0_xloc, src_op, st);
          } else if (al_equal(dty, "i32")) {
            const auto s1 = xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, nullptr, data_map, st);
            const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
            if (dg >= int64_t{0}) {
              return xa_be_a64_wrap_reg_width(dg, "i32", true, s1);
            } else {
              [[maybe_unused]] const auto _x_th_1 = s1;
              [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_gpr(d0_xloc, int64_t{16}, _x_th_1);
              [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(int64_t{16}, "i32", true, _x_th_2);
              return xa_be_a64_store_gpr(d0_xloc, int64_t{16}, _x_th_3);
            }
          } else {
            return xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, nullptr, data_map, st);
          }
        } else if (al_equal(opstr, "l.bswap")) {
          const auto r_d = al_if((xa_be_a64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{16}; });
          const auto dty = al_str(d0_ty);
          const auto s0 = xa_be_a64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, st);
          const auto s1 = [&]() -> AlVal {
            if (al_equal(dty, "i8")) {
              return xa_be_a64_wrap_reg_width(r_d, "i8", true, s0);
            } else if (al_equal(dty, "i16")) {
              [[maybe_unused]] const auto _x_th_1 = s0;
              [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("rev"), r_d, r_d), _x_th_1);
              [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ubfm"), r_d, r_d, int64_t{48}, int64_t{63}), _x_th_2);
              return xa_be_a64_wrap_reg_width(r_d, "i16", true, _x_th_3);
            } else if (al_equal(dty, "i32")) {
              [[maybe_unused]] const auto _x_th_1 = s0;
              [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("rev32"), r_d, r_d), _x_th_1);
              return xa_be_a64_wrap_reg_width(r_d, "i32", true, _x_th_2);
            } else {
              return xa_be_a64_emit(al_list(al_sym("rev"), r_d, r_d), s0);
            }
          }();
          return xa_be_a64_store_gpr(d0_xloc, r_d, s1);
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      case int64_t{114}:
      {
        if (al_equal(opstr, "l.rotr32")) {
          const auto dg = xa_be_a64_op_gpr_id(d0_xloc);
          const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
          const auto wrap_ty = (al_equal(al_str(d0_ty), "i32") ? "i32" : "i64");
          if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
              al_nth(int64_t{0}, args),
              r_d,
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              _x_th_1
            );
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
              al_list(
                al_sym("ror-i32"),
                r_d,
                r_d,
                al_mod(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{32})
              ),
              _x_th_2
            );
            [[maybe_unused]] const auto _x_th_4 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, true, _x_th_3);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_4);
          } else {
            const auto ag = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto bg = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
            const auto rb = al_if((bg >= int64_t{0}), [&]() { return bg; }, [&]() { return int64_t{17}; });
            const auto s0 = [&]() -> AlVal {
              if (ag < int64_t{0}) {
                return xa_be_a64_load_op_gpr(
                  al_nth(int64_t{0}, args),
                  ra,
                  loc_map,
                  vmap,
                  fr,
                  nullptr,
                  data_map,
                  st
                );
              } else {
                return st;
              }
            }();
            const auto s1 = [&]() -> AlVal {
              if (bg < int64_t{0}) {
                return xa_be_a64_load_op_gpr(
                  al_nth(int64_t{1}, args),
                  rb,
                  loc_map,
                  vmap,
                  fr,
                  nullptr,
                  data_map,
                  s0
                );
              } else {
                return s0;
              }
            }();
            [[maybe_unused]] const auto _x_th_1 = s1;
            [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("rorv32"), r_d, ra, rb), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, true, _x_th_2);
            return xa_be_a64_store_gpr(d0_xloc, r_d, _x_th_3);
          }
        } else {
          throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
        }
      }
      default: break;
    }
  }
  throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
}

/// Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`.
[[nodiscard]] int64_t xa_be_a64_imm_pow2_k62(auto c) {
  if ((!al_is_int(c)) || al_is_f64(c) || (c < int64_t{2})) {
    return int64_t{-1};
  } else if (c <= int64_t{576460752303423488LL}) {
    return xa_be_a64_imm_pow2_k(c);
  } else if (al_equal(c, int64_t{1152921504606846976LL})) {
    return int64_t{60};
  } else if (al_equal(c, int64_t{2305843009213693952LL})) {
    return int64_t{61};
  } else if (al_equal(c, int64_t{4611686018427387904LL})) {
    return int64_t{62};
  } else {
    return int64_t{-1};
  }
}

/// Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`.
// local
[[nodiscard]] AlVal xa_be_a64_mul_ovf_finish(auto cc, auto d_flag, auto mat_flag_p, auto fg, auto st) {
  if (!al_truthy(mat_flag_p)) {
    return al_cons(cc, st);
  } else {
    const auto r_flg = al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{16}; });
    return al_cons(cc, [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cset"), r_flg, cc), _x_th_1);
      return xa_be_a64_store_gpr(d_flag, r_flg, _x_th_2);
    }());
  }
}

/// Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
/// Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
// local
[[nodiscard]] AlVal xa_be_a64_mul_ovf_noovf(auto d_flag, auto mat_flag_p, auto fg, auto st) {
  if (!al_truthy(mat_flag_p)) {
    return al_cons("never", st);
  } else {
    const auto r_flg = al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{16}; });
    return al_cons("ne", [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), r_flg, int64_t{0}, int64_t{0}), _x_th_1);
      return xa_be_a64_store_gpr(d_flag, r_flg, _x_th_2);
    }());
  }
}

/// Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil.
// local
[[nodiscard]] AlVal xa_be_a64_emit_mul_ovf_imm(auto d_res, auto d_flag, auto mat_flag_p, auto dg, auto fg, auto lhs, auto ag, auto c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_equal(c, int64_t{0})) {
    const auto r_res = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto s1 = xa_be_a64_emit(al_list(al_sym("movz"), r_res, int64_t{0}, int64_t{0}), st);
    const auto s2 = al_if((dg < int64_t{0}), [&]() { return xa_be_a64_store_gpr(d_res, r_res, s1); }, [&]() { return s1; });
    return xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s2);
  } else if (al_equal(c, int64_t{1})) {
    const auto s1 = al_if(al_is_null(al_head(d_res)), [&]() { return st; }, [&]() { return xa_be_a64_move_op_to_xloc(d_res, lhs, loc_map, vmap, fr, nullptr, data_map, st); });
    return xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s1);
  } else if (al_equal(c, int64_t{-1})) {
    const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
    const auto r_res = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto s0 = al_if((ag >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
    const auto s1 = xa_be_a64_emit(al_list(al_sym("subs-r"), r_res, int64_t{31}, ra), s0);
    const auto s2 = al_if((dg < int64_t{0}), [&]() { return xa_be_a64_store_gpr(d_res, r_res, s1); }, [&]() { return s1; });
    return xa_be_a64_mul_ovf_finish("vs", d_flag, mat_flag_p, fg, s2);
  } else {
    const auto k = xa_be_a64_imm_pow2_k62(c);
    if (k <= int64_t{0}) {
      return nullptr;
    } else if ((ag >= int64_t{0}) && (dg >= int64_t{0}) && (!(dg == ag))) {
      return xa_be_a64_mul_ovf_finish(
        "ne",
        d_flag,
        mat_flag_p,
        fg,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
            al_list(al_sym("ubfm"), dg, ag, al_fx_sub(int64_t{64}, k), al_fx_sub(int64_t{63}, k)),
            _x_th_1
          );
          return xa_be_a64_emit(al_list(al_sym("cmp-r-asr"), ag, dg, k), _x_th_2);
        }()
      );
    } else {
      const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{17}; });
      const auto s0 = al_if((ag >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st); });
      const auto s1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
          al_list(
            al_sym("ubfm"),
            int64_t{16},
            ra,
            al_fx_sub(int64_t{64}, k),
            al_fx_sub(int64_t{63}, k)
          ),
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r-asr"), ra, int64_t{16}, k), _x_th_2);
        return xa_be_a64_store_gpr(d_res, int64_t{16}, _x_th_3);
      }();
      return xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s1);
    }
  }
}

/// Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR.
[[nodiscard]] AlVal xa_be_a64_emit_mul_ovf_core(auto d_res, auto d_flag, auto mat_flag_p, auto dg, auto fg, auto lhs, auto rhs, auto ag, auto bg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto r_imm_p = al_eq(xa_air_v_op_tag(rhs), al_sym("imm-i"));
  const auto imm_res = [&]() -> AlVal {
    if (al_truthy(r_imm_p)) {
      return xa_be_a64_emit_mul_ovf_imm(
        d_res,
        d_flag,
        mat_flag_p,
        dg,
        fg,
        lhs,
        ag,
        xa_air_v_op_arg1(rhs),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(imm_res)) {
    return imm_res;
  } else {
    const auto r_res = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{17}; });
    const auto s_core = [&]() -> AlVal {
      if ((ag >= int64_t{0}) && (bg >= int64_t{0})) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("smulh"), int64_t{16}, ag, bg), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("mul"), r_res, ag, bg), _x_th_2);
        return xa_be_a64_emit(al_list(al_sym("cmp-r-asr63"), int64_t{16}, r_res), _x_th_3);
      } else if (ag >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(rhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("smulh"), int64_t{16}, ag, int64_t{17}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mul"), r_res, ag, int64_t{17}), _x_th_3);
        return xa_be_a64_emit(al_list(al_sym("cmp-r-asr63"), int64_t{16}, r_res), _x_th_4);
      } else if (bg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("smulh"), int64_t{16}, int64_t{17}, bg), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mul"), r_res, int64_t{17}, bg), _x_th_3);
        return xa_be_a64_emit(al_list(al_sym("cmp-r-asr63"), int64_t{16}, r_res), _x_th_4);
      } else if (dg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(rhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mul"), dg, int64_t{17}, int64_t{16}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("smulh"), int64_t{16}, int64_t{17}, int64_t{16}), _x_th_4);
        return xa_be_a64_emit(al_list(al_sym("cmp-r-asr63"), int64_t{16}, dg), _x_th_5);
      } else {
        const auto t0 = xa_be_a64_pick_gpr_temp(nullptr);
        const auto tmp0 = xa_be_a64_fr_tmp0(fr);
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(lhs, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(rhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("smulh"), int64_t{16}, t0, int64_t{17}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("mul"), int64_t{17}, t0, int64_t{17}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("cmp-r-asr63"), int64_t{16}, int64_t{17}), _x_th_6);
        return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp0, int64_t{17}, _x_th_7);
      }
    }();
    const auto s_st = [&]() -> AlVal {
      if (dg < int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = s_core;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{16}, int64_t{17}), _x_th_1);
        return xa_be_a64_store_gpr(d_res, int64_t{16}, _x_th_2);
      } else {
        return s_core;
      }
    }();
    return xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s_st);
  }
}

