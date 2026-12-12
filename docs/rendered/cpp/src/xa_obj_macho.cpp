// [Alien pure view (cpp) | 82 fns, 0 structs | 0 effectful]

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
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }

[[nodiscard]] AlVal xa_macho_sec_size(auto ord, auto sec_szs);
[[nodiscard]] AlVal xa_macho_reloc_word1(auto symnum, auto pcrel, auto rlen, auto ext, auto rtype);

/// Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format.
[[nodiscard]] AlVal xa_macho_pack_ver(auto major_, auto minor_, auto patch) {
  return (al_shl((major_ & int64_t{65535}), int64_t{16}) | (al_shl((minor_ & int64_t{255}), int64_t{8}) | (patch & int64_t{255})));
}

/// Align a non-negative byte offset up to a power-of-two boundary.
[[nodiscard]] AlVal xa_macho_align_up(auto n, auto align) {
  const auto rem = (n & al_fx_sub(align, int64_t{1}));
  if (rem == int64_t{0}) {
    return n;
  } else {
    return al_fx_add(n, al_fx_sub(align, rem));
  }
}

/// Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id.
[[nodiscard]] AlVal xa_macho_platform_id(auto os) {
  if (al_equal(os, "darwin")) {
    return int64_t{1};
  } else if (al_equal(os, "ios")) {
    return int64_t{2};
  } else if (al_equal(os, "ios-sim")) {
    return int64_t{7};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unsupported Apple OS: ", al_str(os))));
  }
}

/// Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim).
[[nodiscard]] AlVal xa_macho_default_minos(auto os) {
  if (al_equal(os, "darwin")) {
    return xa_macho_pack_ver(int64_t{14}, int64_t{0}, int64_t{0});
  } else {
    return xa_macho_pack_ver(int64_t{17}, int64_t{0}, int64_t{0});
  }
}

/// Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal.
[[nodiscard]] AlVal xa_macho_sec_ord(auto sec) {
  if (al_eq(sec, al_sym("text"))) {
    return int64_t{1};
  } else if (al_eq(sec, al_sym("data"))) {
    return int64_t{2};
  } else if (al_eq(sec, al_sym("bss"))) {
    return int64_t{3};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: invalid section: ", al_str(sec))));
  }
}

/// Return the segment-relative virtual address base of a 1-based Mach-O section ordinal.
[[nodiscard]] AlVal xa_macho_sec_base(auto ord, auto data_addr, auto bss_addr) {
  if (ord == int64_t{1}) {
    return int64_t{0};
  } else if (ord == int64_t{2}) {
    return data_addr;
  } else if (ord == int64_t{3}) {
    return bss_addr;
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: invalid section ordinal: ", al_str(ord))));
  }
}

/// Push a single unsigned byte onto a reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_u8(auto v, auto acc) {
  return al_cons((v & int64_t{255}), acc);
}

/// Push a 16-bit little-endian integer onto a reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_u16(auto v, auto acc) {
  return al_cons((al_shr(v, int64_t{8}) & int64_t{255}), al_cons((v & int64_t{255}), acc));
}

/// Push a 32-bit little-endian integer onto a reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_u32(auto v, auto acc) {
  return al_cons((al_shr(v, int64_t{24}) & int64_t{255}), al_cons((al_shr(v, int64_t{16}) & int64_t{255}), al_cons((al_shr(v, int64_t{8}) & int64_t{255}), al_cons((v & int64_t{255}), acc))));
}

/// Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement).
[[nodiscard]] AlVal xa_macho_push_u64(auto v, auto acc) {
  const auto lo = (v & int64_t{4294967295LL});
  const auto hi = (al_shr(v, int64_t{32}) & int64_t{4294967295LL});
  return xa_macho_push_u32(hi, xa_macho_push_u32(lo, acc));
}

/// Push `cnt` zero bytes onto a reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_zeros(auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    return xa_macho_push_zeros(al_fx_sub(cnt, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`.
[[nodiscard]] AlVal xa_macho_push_str_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_macho_push_str_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons((al_at(s, i) & int64_t{255}), acc)
    );
  }
}

/// Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_fixed_str(auto s, auto width, auto acc) {
  const auto n = al_len(s);
  const auto take = al_if((n > width), [&]() { return width; }, [&]() { return n; });
  const auto a1 = xa_macho_push_str_loop(s, int64_t{0}, take, acc);
  return xa_macho_push_zeros(al_fx_sub(width, take), a1);
}

/// Convert a vector of byte integers into a plain list of byte integers.
[[nodiscard]] AlVal xa_macho_vec_to_list_loop(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_macho_vec_to_list_loop(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons((al_vec_ref(v, i) & int64_t{255}), acc)
    );
  }
}

/// Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
[[nodiscard]] AlVal xa_macho_close_blk(auto blk, auto done) {
  if (al_is_null(blk)) {
    return done;
  } else {
    return al_cons(al_bytes_concat(al_reverse(blk)), done);
  }
}

/// Join a reversed list of finished chunk strings into one flat string ("" when empty).
[[nodiscard]] AlVal xa_macho_join_done(auto done) {
  if (al_is_null(done)) {
    return "";
  } else {
    return al_bytes_concat(al_reverse(done));
  }
}

/// Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
/// so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
[[nodiscard]] AlVal xa_macho_blist_str_loop(auto bs, auto blk, auto nblk, auto done) {
  if (al_is_null(bs)) {
    return xa_macho_join_done(xa_macho_close_blk(blk, done));
  } else if (nblk >= int64_t{1024}) {
    return xa_macho_blist_str_loop(bs, nullptr, int64_t{0}, xa_macho_close_blk(blk, done));
  } else if ((!al_is_null(al_tail(bs))) &&
    (!al_is_null(al_tail(al_tail(bs)))) &&
    (!al_is_null(al_tail(al_tail(al_tail(bs)))))) {
    const auto w = ((al_head(bs) & int64_t{255}) | (al_shl((al_head(al_tail(bs)) & int64_t{255}), int64_t{8}) | (al_shl((al_head(al_tail(al_tail(bs))) & int64_t{255}), int64_t{16}) | al_shl((al_head(al_tail(al_tail(al_tail(bs)))) & int64_t{255}), int64_t{24}))));
    return xa_macho_blist_str_loop(
      al_tail(al_tail(al_tail(al_tail(bs)))),
      al_cons(al_bytes_u32(w), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  } else {
    return xa_macho_blist_str_loop(
      al_tail(bs),
      al_cons(al_bytes_byte((al_head(bs) & int64_t{255})), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Convert raw section bytes (list of ints, vector of ints, or string) into a flat string.
[[nodiscard]] AlVal xa_macho_bytes_str(auto bs) {
  if (al_is_null(bs)) {
    return "";
  } else if (al_is_str(bs)) {
    return bs;
  } else if (al_is_vec(bs)) {
    return xa_macho_blist_str_loop(
      xa_macho_vec_to_list_loop(bs, int64_t{0}, al_len(bs), nullptr),
      nullptr,
      int64_t{0},
      nullptr
    );
  } else if (al_is_pair(bs)) {
    return xa_macho_blist_str_loop(bs, nullptr, int64_t{0}, nullptr);
  } else {
    throw std::runtime_error(al_str("xa-obj-macho-emit: section bytes must be list, vec, or string"));
  }
}

/// Return a string of n zero bytes (n is a small alignment pad).
[[nodiscard]] AlVal xa_macho_zeros_str(auto n) {
  return xa_macho_blist_str_loop(xa_macho_push_zeros(n, nullptr), nullptr, int64_t{0}, nullptr);
}

/// Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends).
[[nodiscard]] AlVal xa_macho_u64_str(auto v) {
  if ((v >= int64_t{-1152921504606846976LL}) && (v <= int64_t{1152921504606846975LL})) {
    return al_bytes_u64(v);
  } else {
    const auto u = al_if((v < int64_t{0}), [&]() { return (v + al_big_int("18446744073709551616")); }, [&]() { return v; });
    const auto lo = al_mod(u, int64_t{4294967296LL});
    const auto hi = al_mod(al_div((u - lo), int64_t{4294967296LL}), int64_t{4294967296LL});
    return al_bytes_concat(al_list(al_bytes_u32(lo), al_bytes_u32(hi)));
  }
}

/// Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends.
// local
[[nodiscard]] AlVal xa_macho_patch_data_str(auto s, auto pos, auto pats, auto acc) {
  if (al_is_null(pats)) {
    if (al_is_null(acc)) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_cons(al_sub(s, pos, al_len(s)), acc)));
    }
  } else {
    const auto p = al_head(pats);
    const auto off = al_head(p);
    if (off < pos) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: overlapping .data relocations at offset ", al_str(off))));
    } else {
      return xa_macho_patch_data_str(
        s,
        al_fx_add(off, int64_t{8}),
        al_tail(pats),
        al_cons(xa_macho_u64_str(al_tail(p)), al_cons(al_sub(s, pos, off), acc))
      );
    }
  }
}

/// Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper).
[[nodiscard]] AlVal xa_macho_dedup_strs_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(xs);
    if (al_has(seen, s)) {
      return xa_macho_dedup_strs_loop(al_tail(xs), seen, acc);
    } else {
      return xa_macho_dedup_strs_loop(al_tail(xs), al_put(seen, s, true), al_cons(s, acc));
    }
  }
}

/// Merge two sorted string lists in ascending order.
[[nodiscard]] AlVal xa_macho_merge_strs(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_append_fast(al_reverse(acc), b);
  } else if (al_is_null(b)) {
    return xa_append_fast(al_reverse(acc), a);
  } else if (xa_str_cmp(al_head(a), al_head(b)) <= int64_t{0}) {
    return xa_macho_merge_strs(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_macho_merge_strs(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Pairwise bottom-up merge pass over a list of sorted string runs.
[[nodiscard]] AlVal xa_macho_merge_str_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_macho_merge_str_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_macho_merge_strs(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Wrap each element in a singleton run for bottom-up merge sort.
[[nodiscard]] AlVal xa_macho_wrap_runs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_macho_wrap_runs(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Bottom-up merge-sort driver for string runs.
[[nodiscard]] AlVal xa_macho_sort_str_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_macho_sort_str_runs(xa_macho_merge_str_runs(runs, nullptr));
  }
}

/// Sort and deduplicate a list of symbol name strings deterministically.
[[nodiscard]] AlVal xa_macho_sort_dedup_strs(auto xs) {
  return xa_macho_sort_str_runs(xa_macho_wrap_runs(xa_macho_dedup_strs_loop(xs, AlMap{}, nullptr), nullptr));
}

/// Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
/// When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
[[nodiscard]] AlVal xa_macho_merge_relocs(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_append_fast(al_reverse(acc), b);
  } else if (al_is_null(b)) {
    return xa_append_fast(al_reverse(acc), a);
  } else if (al_head(al_head(a)) >= al_head(al_head(b))) {
    return xa_macho_merge_relocs(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_macho_merge_relocs(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Pairwise bottom-up merge pass over sorted relocation runs.
[[nodiscard]] AlVal xa_macho_merge_reloc_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_macho_merge_reloc_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_macho_merge_relocs(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Bottom-up merge-sort driver for relocation runs.
[[nodiscard]] AlVal xa_macho_sort_reloc_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_macho_sort_reloc_runs(xa_macho_merge_reloc_runs(runs, nullptr));
  }
}

/// Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order.
[[nodiscard]] AlVal xa_macho_relocs_desc_p(auto xs, auto prev_k) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_head(al_head(xs)) > prev_k) {
    return nullptr;
  } else {
    return xa_macho_relocs_desc_p(al_tail(xs), al_head(al_head(xs)));
  }
}

/// Take all leading relocation entries whose r_address equals k, preserving their original relative order.
[[nodiscard]] AlVal xa_macho_take_eq_relocs(auto xs, auto k, auto acc) {
  if ((!al_is_null(xs)) && (al_head(al_head(xs)) == k)) {
    return xa_macho_take_eq_relocs(al_tail(xs), k, al_cons(al_head(xs), acc));
  } else {
    return al_cons(al_reverse(acc), xs);
  }
}

/// Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output).
[[nodiscard]] AlVal xa_macho_reloc_runs_loop(auto xs, auto prev_k, auto cur_run, auto runs) {
  if (al_is_null(xs)) {
    return al_reverse(al_if(al_is_null(cur_run), [&]() { return runs; }, [&]() { return al_cons(cur_run, runs); }));
  } else {
    const auto k = al_head(al_head(xs));
    const auto gr = xa_macho_take_eq_relocs(xs, k, nullptr);
    const auto grp = al_head(gr);
    const auto rest = al_tail(gr);
    if (al_is_null(cur_run)) {
      return xa_macho_reloc_runs_loop(rest, k, grp, runs);
    } else if (k > prev_k) {
      return xa_macho_reloc_runs_loop(rest, k, xa_append_fast(grp, cur_run), runs);
    } else {
      return xa_macho_reloc_runs_loop(rest, k, grp, al_cons(cur_run, runs));
    }
  }
}

/// Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
/// preserving ADDEND-before-target ordering at identical r_address.
[[nodiscard]] AlVal xa_macho_sort_relocs_desc(auto rels) {
  if (al_is_null(rels) || al_is_null(al_tail(rels))) {
    return rels;
  } else if (al_truthy(xa_macho_relocs_desc_p(al_tail(rels), al_head(al_head(rels))))) {
    return rels;
  } else {
    return xa_macho_sort_reloc_runs(xa_macho_reloc_runs_loop(rels, int64_t{0}, nullptr, nullptr));
  }
}

/// Merge two ascending integer lists, dropping duplicates.
[[nodiscard]] AlVal xa_macho_merge_ints_asc(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_append_fast(al_reverse(acc), b);
  } else if (al_is_null(b)) {
    return xa_append_fast(al_reverse(acc), a);
  } else if (al_head(a) < al_head(b)) {
    return xa_macho_merge_ints_asc(al_tail(a), b, al_cons(al_head(a), acc));
  } else if (al_head(a) > al_head(b)) {
    return xa_macho_merge_ints_asc(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_macho_merge_ints_asc(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
  }
}

/// Pairwise bottom-up merge pass over ascending integer runs.
[[nodiscard]] AlVal xa_macho_merge_int_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_macho_merge_int_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_macho_merge_ints_asc(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Bottom-up merge-sort driver for ascending deduplicated integer lists.
[[nodiscard]] AlVal xa_macho_sort_int_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_macho_sort_int_runs(xa_macho_merge_int_runs(runs, nullptr));
  }
}

/// Sort and deduplicate a list of non-negative integers in strictly ascending order.
[[nodiscard]] AlVal xa_macho_sort_ints_asc(auto xs) {
  return xa_macho_sort_int_runs(xa_macho_wrap_runs(xs, nullptr));
}

/// Merge two lists of (lo . hi) span pairs sorted ascending by lo.
[[nodiscard]] AlVal xa_macho_merge_spans_asc(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_append_fast(al_reverse(acc), b);
  } else if (al_is_null(b)) {
    return xa_append_fast(al_reverse(acc), a);
  } else if (al_head(al_head(a)) <= al_head(al_head(b))) {
    return xa_macho_merge_spans_asc(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_macho_merge_spans_asc(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Pairwise bottom-up merge pass over sorted span runs.
[[nodiscard]] AlVal xa_macho_merge_span_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_macho_merge_span_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_macho_merge_spans_asc(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Bottom-up merge-sort driver for span runs.
[[nodiscard]] AlVal xa_macho_sort_span_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_macho_sort_span_runs(xa_macho_merge_span_runs(runs, nullptr));
  }
}

/// Sort (lo . hi) span pairs in ascending order of lo.
[[nodiscard]] AlVal xa_macho_sort_spans_asc(auto xs) {
  return xa_macho_sort_span_runs(xa_macho_wrap_runs(xs, nullptr));
}

/// Read a little-endian unsigned 32-bit word from flat byte string s at offset off.
[[nodiscard]] AlVal xa_macho_u32_at(auto s, auto off) {
  return ((al_at(s, off) & int64_t{255}) | (al_shl((al_at(s, al_fx_add(off, int64_t{1})) & int64_t{255}), int64_t{8}) | (al_shl((al_at(s, al_fx_add(off, int64_t{2})) & int64_t{255}), int64_t{16}) | al_shl((al_at(s, al_fx_add(off, int64_t{3})) & int64_t{255}), int64_t{24}))));
}

/// Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits.
[[nodiscard]] AlVal xa_macho_sext(auto v, auto sign_bit, auto mod_val) {
  if (v >= sign_bit) {
    return al_fx_sub(v, mod_val);
  } else {
    return v;
  }
}

/// Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK).
[[nodiscard]] AlVal xa_macho_a64_term_p(auto w) {
  return ((w == int64_t{0}) ||
    ((w & int64_t{4294966303LL}) == int64_t{3596550144LL}) ||
    ((w & int64_t{4227858432LL}) == int64_t{335544320}) ||
    ((w & int64_t{4294966303LL}) == int64_t{3592355840LL}) ||
    ((w & int64_t{4292870175LL}) == int64_t{3558866944LL}));
}

/// Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi].
[[nodiscard]] AlVal xa_macho_i64v_has_loop(auto v, auto x, auto lo, auto hi) {
  if (lo > hi) {
    return nullptr;
  } else {
    const auto mid = al_shr(al_fx_add(lo, hi), int64_t{1});
    const auto mv = al_vec_ref(v, mid);
    if (mv == x) {
      return true;
    } else if (mv < x) {
      return xa_macho_i64v_has_loop(v, x, al_fx_add(mid, int64_t{1}), hi);
    } else {
      return xa_macho_i64v_has_loop(v, x, lo, al_fx_sub(mid, int64_t{1}));
    }
  }
}

/// Return true if strictly ascending i64-vec v contains integer x.
[[nodiscard]] AlVal xa_macho_i64v_has_p(auto v, auto x) {
  const auto n = al_len(v);
  if (n <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_macho_i64v_has_loop(v, x, int64_t{0}, al_fx_sub(n, int64_t{1}));
  }
}

/// Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none.
[[nodiscard]] AlVal xa_macho_i64v_floor_loop(auto v, auto x, auto lo, auto hi, auto best) {
  if (lo > hi) {
    return best;
  } else {
    const auto mid = al_shr(al_fx_add(lo, hi), int64_t{1});
    const auto mv = al_vec_ref(v, mid);
    if (mv <= x) {
      return xa_macho_i64v_floor_loop(v, x, al_fx_add(mid, int64_t{1}), hi, mv);
    } else {
      return xa_macho_i64v_floor_loop(v, x, lo, al_fx_sub(mid, int64_t{1}), best);
    }
  }
}

/// Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x.
[[nodiscard]] AlVal xa_macho_i64v_floor(auto v, auto x) {
  const auto n = al_len(v);
  if (n <= int64_t{0}) {
    return int64_t{-1};
  } else {
    return xa_macho_i64v_floor_loop(v, x, int64_t{0}, al_fx_sub(n, int64_t{1}), int64_t{-1});
  }
}

/// Collect all explicit .text relocation byte offsets into a list.
[[nodiscard]] AlVal xa_macho_collect_trel_offs(auto trelocs, auto acc) {
  if (al_is_null(trelocs)) {
    return acc;
  } else {
    return xa_macho_collect_trel_offs(
      al_tail(trelocs),
      al_cons(xa_obj_tr_off(al_head(trelocs)), acc)
    );
  }
}

/// Advance sorted ascending integer list xs past any elements strictly less than pos.
[[nodiscard]] AlVal xa_macho_adv_ints(auto xs, auto pos) {
  if (al_is_pair(xs) && (al_head(xs) < pos)) {
    return xa_macho_adv_ints(al_tail(xs), pos);
  } else {
    return xs;
  }
}

/// Collect offsets in [0, text-sz) for all text-section symbols in defs.
[[nodiscard]] AlVal xa_macho_collect_text_cands(auto defs, auto text_sz, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    if (al_eq(sec, al_sym("text")) && (off >= int64_t{0}) && (off < text_sz)) {
      return xa_macho_collect_text_cands(al_tail(defs), text_sz, al_cons(off, acc));
    } else {
      return xa_macho_collect_text_cands(al_tail(defs), text_sz, acc);
    }
  }
}

/// Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next).
[[nodiscard]] AlVal xa_macho_add_span(auto pos, auto tgt, auto cur_start, auto cur_next, auto spans) {
  const auto lo = al_if((pos < tgt), [&]() { return pos; }, [&]() { return tgt; });
  const auto hi = al_if((pos > tgt), [&]() { return pos; }, [&]() { return tgt; });
  if ((lo < hi) && ((lo < cur_start) || (hi >= cur_next))) {
    if (al_is_pair(spans) && (al_head(al_head(spans)) <= lo) && (hi <= al_tail(al_head(spans)))) {
      return spans;
    } else {
      return al_cons(al_cons(lo, hi), spans);
    }
  } else {
    return spans;
  }
}

/// Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span.
[[nodiscard]] AlVal xa_macho_scan_word_span(auto w, auto pos, auto end, auto cur_start, auto cur_next, auto cands_vec, auto spans) {
  const auto op6 = (w & int64_t{4227858432LL});
  if ((op6 == int64_t{335544320}) || (op6 == int64_t{2483027968LL})) {
    const auto tgt = al_fx_add(pos, al_fx_mul(xa_macho_sext((w & int64_t{67108863}), int64_t{33554432}, int64_t{67108864}), int64_t{4}));
    if ((tgt >= int64_t{0}) && (tgt < end) && (!(al_truthy(xa_macho_i64v_has_p(cands_vec, tgt))))) {
      return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans);
    } else {
      return spans;
    }
  } else if (((w & int64_t{4278190080LL}) == int64_t{1409286144}) ||
    ((w & int64_t{2113929216}) == int64_t{872415232}) ||
    ((w & int64_t{989855744}) == int64_t{402653184})) {
    const auto tgt = al_fx_add(pos, al_fx_mul(xa_macho_sext(
      (al_shr(w, int64_t{5}) & int64_t{524287}),
      int64_t{262144},
      int64_t{524288}
    ), int64_t{4}));
    if ((tgt >= int64_t{0}) && (tgt < end)) {
      return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans);
    } else {
      return spans;
    }
  } else if ((w & int64_t{2113929216}) == int64_t{905969664}) {
    const auto tgt = al_fx_add(pos, al_fx_mul(xa_macho_sext((al_shr(w, int64_t{5}) & int64_t{16383}), int64_t{8192}, int64_t{16384}), int64_t{4}));
    if ((tgt >= int64_t{0}) && (tgt < end)) {
      return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans);
    } else {
      return spans;
    }
  } else if ((w & int64_t{2667577344LL}) == int64_t{268435456}) {
    const auto imm21 = (al_shl((al_shr(w, int64_t{5}) & int64_t{524287}), int64_t{2}) | (al_shr(w, int64_t{29}) & int64_t{3}));
    const auto tgt = al_fx_add(pos, xa_macho_sext(imm21, int64_t{1048576}, int64_t{2097152}));
    if ((tgt >= int64_t{0}) && (tgt < end)) {
      return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans);
    } else {
      return spans;
    }
  } else {
    return spans;
  }
}

/// Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans.
[[nodiscard]] AlVal xa_macho_scan_spans(auto s, auto pos, auto end, auto rem_cands, auto cur_start, auto cur_next, auto rem_trels, auto cands_vec, auto prev_w, auto spans) {
  if (al_fx_add(pos, int64_t{4}) > end) {
    return spans;
  } else {
    const auto hit_cand = (al_is_pair(rem_cands) && (pos == al_head(rem_cands)));
    const auto spans0 = al_if((al_truthy(hit_cand) && (pos > int64_t{0}) && (!al_truthy(xa_macho_a64_term_p(prev_w)))), [&]() { return al_cons(al_cons(al_fx_sub(pos, int64_t{4}), pos), spans); }, [&]() { return spans; });
    const auto cur_start1 = al_if(al_truthy(hit_cand), [&]() { return al_head(rem_cands); }, [&]() { return cur_start; });
    const auto rem1 = al_if(al_truthy(hit_cand), [&]() { return al_tail(rem_cands); }, [&]() { return rem_cands; });
    const auto cur_next1 = [&]() -> AlVal {
      if (al_truthy(hit_cand)) {
        if (al_is_pair(rem1)) {
          return al_head(rem1);
        } else {
          return end;
        }
      } else {
        return cur_next;
      }
    }();
    const auto rem_tr1 = xa_macho_adv_ints(rem_trels, pos);
    const auto has_trel = (al_is_pair(rem_tr1) && (al_head(rem_tr1) == pos));
    const auto rem_tr2 = al_if(al_truthy(has_trel), [&]() { return al_tail(rem_tr1); }, [&]() { return rem_tr1; });
    const auto w = xa_macho_u32_at(s, pos);
    const auto spans1 = al_if(al_truthy(has_trel), [&]() { return spans0; }, [&]() { return xa_macho_scan_word_span(w, pos, end, cur_start1, cur_next1, cands_vec, spans0); });
    return xa_macho_scan_spans(
      s,
      al_fx_add(pos, int64_t{4}),
      end,
      rem1,
      cur_start1,
      cur_next1,
      rem_tr2,
      cands_vec,
      w,
      spans1
    );
  }
}

/// Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi).
[[nodiscard]] AlVal xa_macho_adv_spans(auto spans, auto c, auto max_hi) {
  if (al_is_pair(spans) && (al_head(al_head(spans)) < c)) {
    const auto hi = al_tail(al_head(spans));
    return xa_macho_adv_spans(
      al_tail(spans),
      c,
      al_if((hi > max_hi), [&]() { return hi; }, [&]() { return max_hi; })
    );
  } else {
    return al_cons(spans, max_hi);
  }
}

/// Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets.
[[nodiscard]] AlVal xa_macho_sweep_roots(auto cands, auto spans, auto max_hi, auto roots_acc) {
  if (al_is_null(cands)) {
    return al_reverse(roots_acc);
  } else {
    const auto c = al_head(cands);
    const auto adv = xa_macho_adv_spans(spans, c, max_hi);
    const auto sp1 = al_head(adv);
    const auto mh1 = al_tail(adv);
    if ((c == int64_t{0}) || (c > mh1)) {
      return xa_macho_sweep_roots(al_tail(cands), sp1, mh1, al_cons(c, roots_acc));
    } else {
      return xa_macho_sweep_roots(al_tail(cands), sp1, mh1, roots_acc);
    }
  }
}

/// Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos.
[[nodiscard]] AlVal xa_macho_dec_root_idx(auto roots_vec, auto idx, auto pos) {
  if ((idx > int64_t{0}) && (al_vec_ref(roots_vec, idx) > pos)) {
    return xa_macho_dec_root_idx(roots_vec, al_fx_sub(idx, int64_t{1}), pos);
  } else {
    return idx;
  }
}

/// Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks.
[[nodiscard]] AlVal xa_macho_drain_trels_ge(auto rem_tr, auto pos, auto has_eq, auto n_trel, auto rblk, auto rnblk, auto rdone) {
  if (al_is_null(rem_tr) || (al_head(al_head(rem_tr)) < pos)) {
    return al_list(rem_tr, has_eq, n_trel, rblk, rnblk, rdone);
  } else if (rnblk >= int64_t{512}) {
    return xa_macho_drain_trels_ge(
      rem_tr,
      pos,
      has_eq,
      n_trel,
      nullptr,
      int64_t{0},
      xa_macho_close_blk(rblk, rdone)
    );
  } else {
    const auto r = al_head(rem_tr);
    const auto ra = al_head(r);
    const auto rblk1 = al_cons(al_bytes_u32((al_tail(r) & int64_t{4294967295LL})), al_cons(al_bytes_u32((ra & int64_t{4294967295LL})), rblk));
    return xa_macho_drain_trels_ge(
      al_tail(rem_tr),
      pos,
      al_or(has_eq, [&]() -> AlVal { return (ra == pos); }),
      al_fx_add(n_trel, int64_t{1}),
      rblk1,
      al_fx_add(rnblk, int64_t{1}),
      rdone
    );
  }
}

/// Flush an ascending-order text patch block onto the ascending-order done list when non-empty.
// local
[[nodiscard]] AlVal xa_macho_close_tblk(auto tblk, auto tdone) {
  if (al_is_null(tblk)) {
    return tdone;
  } else {
    return al_cons(al_bytes_concat(tblk), tdone);
  }
}

/// Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
/// BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
[[nodiscard]] AlVal xa_macho_stream_b26_back(auto s, auto pos, auto end, auto rem_tr, auto roots_vec, auto ridx, auto cands_vec, auto off_sym, auto next_end, auto tblk, auto tnblk, auto tdone, auto n_trel, auto rblk, auto rnblk, auto rdone) {
  if (pos < int64_t{0}) {
    const auto dr = xa_macho_drain_trels_ge(rem_tr, int64_t{-1}, nullptr, n_trel, rblk, rnblk, rdone);
    const auto nt1 = al_nth(int64_t{2}, dr);
    const auto trel_str = xa_macho_join_done(xa_macho_close_blk(al_nth(int64_t{3}, dr), al_nth(int64_t{5}, dr)));
    const auto text_str2 = al_if((next_end == end), [&]() { return s; }, [&]() { return al_bytes_concat(xa_macho_close_tblk(al_cons(al_sub(s, int64_t{0}, next_end), tblk), tdone)); });
    return al_list(text_str2, nt1, trel_str);
  } else {
    const auto dr = xa_macho_drain_trels_ge(rem_tr, pos, nullptr, n_trel, rblk, rnblk, rdone);
    const auto rem_tr1 = al_nth(int64_t{0}, dr);
    const auto has_trel = al_nth(int64_t{1}, dr);
    const auto nt1 = al_nth(int64_t{2}, dr);
    const auto rblk1 = al_nth(int64_t{3}, dr);
    const auto rnblk1 = al_nth(int64_t{4}, dr);
    const auto rdone1 = al_nth(int64_t{5}, dr);
    const auto ridx1 = xa_macho_dec_root_idx(roots_vec, ridx, pos);
    if (al_truthy(has_trel)) {
      return xa_macho_stream_b26_back(
        s,
        al_fx_sub(pos, int64_t{4}),
        end,
        rem_tr1,
        roots_vec,
        ridx1,
        cands_vec,
        off_sym,
        next_end,
        tblk,
        tnblk,
        tdone,
        nt1,
        rblk1,
        rnblk1,
        rdone1
      );
    } else {
      const auto w = xa_macho_u32_at(s, pos);
      const auto op6 = (w & int64_t{4227858432LL});
      if ((op6 == int64_t{335544320}) || (op6 == int64_t{2483027968LL})) {
        const auto tgt = al_fx_add(pos, al_fx_mul(xa_macho_sext((w & int64_t{67108863}), int64_t{33554432}, int64_t{67108864}), int64_t{4}));
        if ((tgt >= int64_t{0}) && (tgt < end) && al_truthy(xa_macho_i64v_has_p(cands_vec, tgt))) {
          const auto src_root = al_vec_ref(roots_vec, ridx1);
          const auto dst_root = xa_macho_i64v_floor(roots_vec, tgt);
          if ((dst_root < int64_t{0}) || (src_root == dst_root)) {
            return xa_macho_stream_b26_back(
              s,
              al_fx_sub(pos, int64_t{4}),
              end,
              rem_tr1,
              roots_vec,
              ridx1,
              cands_vec,
              off_sym,
              next_end,
              tblk,
              tnblk,
              tdone,
              nt1,
              rblk1,
              rnblk1,
              rdone1
            );
          } else {
            const auto sidx = al_get(off_sym, tgt);
            const auto w0 = ((op6 == int64_t{2483027968LL}) ? int64_t{2483027968LL} : int64_t{335544320});
            const auto w1 = xa_macho_reloc_word1(sidx, int64_t{1}, int64_t{2}, int64_t{1}, int64_t{2});
            const auto tdone1 = al_if((tnblk >= int64_t{1024}), [&]() { return xa_macho_close_tblk(tblk, tdone); }, [&]() { return tdone; });
            const auto tblk0 = al_if((tnblk >= int64_t{1024}), [&]() { return nullptr; }, [&]() { return tblk; });
            const auto tnblk0 = al_if((tnblk >= int64_t{1024}), [&]() { return int64_t{0}; }, [&]() { return tnblk; });
            const auto tblk1 = al_cons(al_bytes_u32(w0), al_cons(al_sub(s, al_fx_add(pos, int64_t{4}), next_end), tblk0));
            const auto rdone2 = al_if((rnblk1 >= int64_t{512}), [&]() { return xa_macho_close_blk(rblk1, rdone1); }, [&]() { return rdone1; });
            const auto rblk0 = al_if((rnblk1 >= int64_t{512}), [&]() { return nullptr; }, [&]() { return rblk1; });
            const auto rnblk0 = al_if((rnblk1 >= int64_t{512}), [&]() { return int64_t{0}; }, [&]() { return rnblk1; });
            const auto rblk2 = al_cons(al_bytes_u32((w1 & int64_t{4294967295LL})), al_cons(al_bytes_u32((pos & int64_t{4294967295LL})), rblk0));
            return xa_macho_stream_b26_back(
              s,
              al_fx_sub(pos, int64_t{4}),
              end,
              rem_tr1,
              roots_vec,
              ridx1,
              cands_vec,
              off_sym,
              pos,
              tblk1,
              al_fx_add(tnblk0, int64_t{1}),
              tdone1,
              al_fx_add(nt1, int64_t{1}),
              rblk2,
              al_fx_add(rnblk0, int64_t{1}),
              rdone2
            );
          }
        } else {
          return xa_macho_stream_b26_back(
            s,
            al_fx_sub(pos, int64_t{4}),
            end,
            rem_tr1,
            roots_vec,
            ridx1,
            cands_vec,
            off_sym,
            next_end,
            tblk,
            tnblk,
            tdone,
            nt1,
            rblk1,
            rnblk1,
            rdone1
          );
        }
      } else {
        return xa_macho_stream_b26_back(
          s,
          al_fx_sub(pos, int64_t{4}),
          end,
          rem_tr1,
          roots_vec,
          ridx1,
          cands_vec,
          off_sym,
          next_end,
          tblk,
          tnblk,
          tdone,
          nt1,
          rblk1,
          rnblk1,
          rdone1
        );
      }
    }
  }
}

/// Return true if any text-section symbol definition has a non-4-byte-aligned offset.
[[nodiscard]] AlVal xa_macho_has_unaligned_text_p(auto defs) {
  if (al_is_null(defs)) {
    return nullptr;
  } else if (al_eq(xa_obj_sym_sec(al_head(defs)), al_sym("text")) &&
    (!((xa_obj_sym_off(al_head(defs)) & int64_t{3}) == int64_t{0}))) {
    return true;
  } else {
    return xa_macho_has_unaligned_text_p(al_tail(defs));
  }
}

/// Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
/// Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
[[nodiscard]] AlVal xa_macho_analyze_text(auto text_str, auto text_sz, auto locals, auto globals, auto trelocs) {
  if (text_sz <= int64_t{0}) {
    return al_cons(al_i64_vec_from_list(nullptr), al_i64_vec_from_list(nullptr));
  } else if ((!((text_sz & int64_t{3}) == int64_t{0})) ||
    al_truthy(xa_macho_has_unaligned_text_p(locals)) ||
    al_truthy(xa_macho_has_unaligned_text_p(globals))) {
    return al_cons(al_i64_vec_from_list(al_list(int64_t{0})), al_i64_vec_from_list(nullptr));
  } else {
    const auto c0 = xa_macho_collect_text_cands(
      locals,
      text_sz,
      xa_macho_collect_text_cands(globals, text_sz, al_list(int64_t{0}))
    );
    const auto cands = xa_macho_sort_ints_asc(c0);
    const auto cands_vec = al_i64_vec_from_list(cands);
    const auto trel_offs = xa_macho_sort_ints_asc(xa_macho_collect_trel_offs(trelocs, nullptr));
    const auto c_next = al_if(al_is_pair(al_tail(cands)), [&]() { return al_head(al_tail(cands)); }, [&]() { return text_sz; });
    const auto spans0 = xa_macho_scan_spans(
      text_str,
      int64_t{0},
      text_sz,
      al_tail(cands),
      int64_t{0},
      c_next,
      trel_offs,
      cands_vec,
      int64_t{0},
      nullptr
    );
    const auto spans = xa_macho_sort_spans_asc(spans0);
    const auto roots = xa_macho_sweep_roots(cands, spans, int64_t{-1}, nullptr);
    return al_cons(al_i64_vec_from_list(roots), cands_vec);
  }
}

/// Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key.
[[nodiscard]] AlVal xa_macho_pos_key(auto ord, auto off) {
  return al_fx_add(al_shl(off, int64_t{2}), ord);
}

/// Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions.
[[nodiscard]] AlVal xa_macho_scan_sym_defs(auto defs, auto is_glob, auto gpos, auto has_sym, auto has_zero) {
  if (al_is_null(defs)) {
    return al_list(gpos, has_sym, has_zero);
  } else {
    const auto d = al_head(defs);
    const auto ord = xa_macho_sec_ord(xa_obj_sym_sec(d));
    const auto off = xa_obj_sym_off(d);
    const auto gpos1 = al_if(al_truthy(is_glob), [&]() { return al_put(gpos, xa_macho_pos_key(ord, off), true); }, [&]() { return gpos; });
    const auto hs1 = al_put(has_sym, ord, true);
    const auto hz1 = al_if((off == int64_t{0}), [&]() { return al_put(has_zero, ord, true); }, [&]() { return has_zero; });
    return xa_macho_scan_sym_defs(al_tail(defs), is_glob, gpos1, hs1, hz1);
  }
}

/// Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS.
[[nodiscard]] AlVal xa_macho_atom_root_p(auto ord, auto off, auto roots_vec, auto text_sz) {
  if (ord == int64_t{1}) {
    if (text_sz == int64_t{0}) {
      return (off == int64_t{0});
    } else {
      return xa_macho_i64v_has_p(roots_vec, off);
    }
  } else {
    return (off == int64_t{0});
  }
}

/// Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0.
[[nodiscard]] AlVal xa_macho_add_anchors(auto ord, auto idx, auto data_addr, auto bss_addr, auto sec_szs, auto has_sym, auto has_zero, auto need_b26, auto prim_used, auto off_sym, auto syms_acc) {
  if (ord > int64_t{3}) {
    return al_list(idx, prim_used, off_sym, syms_acc);
  } else {
    const auto sz = xa_macho_sec_size(ord, sec_szs);
    if ((sz > int64_t{0}) && al_has(has_sym, ord) && (!(al_has(has_zero, ord)))) {
      const auto val = xa_macho_sec_base(ord, data_addr, bss_addr);
      const auto mname = al_cat("l_xa_", al_str(idx));
      const auto pk = xa_macho_pos_key(ord, int64_t{0});
      const auto os1 = al_if((al_truthy(need_b26) && (ord == int64_t{1})), [&]() { return al_put(off_sym, int64_t{0}, idx); }, [&]() { return off_sym; });
      return xa_macho_add_anchors(
        al_fx_add(ord, int64_t{1}),
        al_fx_add(idx, int64_t{1}),
        data_addr,
        bss_addr,
        sec_szs,
        has_sym,
        has_zero,
        need_b26,
        al_put(prim_used, pk, true),
        os1,
        al_cons(al_list(mname, int64_t{14}, ord, int64_t{0}, val), syms_acc)
      );
    } else {
      return xa_macho_add_anchors(
        al_fx_add(ord, int64_t{1}),
        idx,
        data_addr,
        bss_addr,
        sec_szs,
        has_sym,
        has_zero,
        need_b26,
        prim_used,
        off_sym,
        syms_acc
      );
    }
  }
}

/// Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss).
[[nodiscard]] AlVal xa_macho_sec_size(auto ord, auto sec_szs) {
  if (ord == int64_t{1}) {
    return al_nth(int64_t{0}, sec_szs);
  } else if (ord == int64_t{2}) {
    return al_nth(int64_t{1}, sec_szs);
  } else {
    return al_nth(int64_t{2}, sec_szs);
  }
}

/// Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
/// marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
[[nodiscard]] AlVal xa_macho_build_locals(auto locals, auto idx, auto data_addr, auto bss_addr, auto sec_szs, auto roots_vec, auto need_b26, auto gpos, auto prim_used, auto off_sym, auto loc_map, auto syms_acc) {
  if (al_is_null(locals)) {
    return al_list(idx, loc_map, prim_used, off_sym, al_reverse(syms_acc));
  } else {
    const auto d = al_head(locals);
    const auto nm = xa_obj_sym_name(d);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    const auto ord = xa_macho_sec_ord(sec);
    const auto sec_sz = xa_macho_sec_size(ord, sec_szs);
    const auto val = al_fx_add(xa_macho_sec_base(ord, data_addr, bss_addr), off);
    const auto mname = al_cat("l_xa_", al_str(idx));
    const auto pk = xa_macho_pos_key(ord, off);
    const auto is_prim = al_and(
      xa_macho_atom_root_p(ord, off, roots_vec, al_nth(int64_t{0}, sec_szs)),
      [&]() -> AlVal {
        return ((!(al_has(gpos, pk))) && (!(al_has(prim_used, pk))));
      }
    );
    const auto ndesc = (al_truthy(is_prim) ? int64_t{0} : int64_t{512});
    const auto pu1 = al_if(al_truthy(is_prim), [&]() { return al_put(prim_used, pk, true); }, [&]() { return prim_used; });
    const auto os1 = al_if((al_truthy(need_b26) && (ord == int64_t{1}) && (!(al_has(off_sym, off)))), [&]() { return al_put(off_sym, off, idx); }, [&]() { return off_sym; });
    if ((off < int64_t{0}) || (off > sec_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: local symbol offset out of bounds: ", al_str(nm))));
    } else if (al_has(loc_map, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: duplicate local symbol: ", al_str(nm))));
    } else {
      return xa_macho_build_locals(
        al_tail(locals),
        al_fx_add(idx, int64_t{1}),
        data_addr,
        bss_addr,
        sec_szs,
        roots_vec,
        need_b26,
        gpos,
        pu1,
        os1,
        al_put(loc_map, nm, al_list(idx, ord, off)),
        al_cons(al_list(mname, int64_t{14}, ord, ndesc, val), syms_acc)
      );
    }
  }
}

/// Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
/// marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
[[nodiscard]] AlVal xa_macho_build_globals(auto globals, auto idx, auto data_addr, auto bss_addr, auto sec_szs, auto roots_vec, auto need_b26, auto prim_used, auto off_sym, auto glob_seen, auto syms_acc) {
  if (al_is_null(globals)) {
    return al_list(idx, glob_seen, off_sym, al_reverse(syms_acc));
  } else {
    const auto d = al_head(globals);
    const auto nm = xa_obj_sym_name(d);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    const auto ord = xa_macho_sec_ord(sec);
    const auto sec_sz = xa_macho_sec_size(ord, sec_szs);
    const auto val = al_fx_add(xa_macho_sec_base(ord, data_addr, bss_addr), off);
    const auto mname = al_cat("_", nm);
    const auto pk = xa_macho_pos_key(ord, off);
    const auto is_prim = al_and(
      xa_macho_atom_root_p(ord, off, roots_vec, al_nth(int64_t{0}, sec_szs)),
      [&]() -> AlVal {
        return (!(al_has(prim_used, pk)));
      }
    );
    const auto ndesc = (al_truthy(is_prim) ? int64_t{0} : int64_t{512});
    const auto pu1 = al_if(al_truthy(is_prim), [&]() { return al_put(prim_used, pk, true); }, [&]() { return prim_used; });
    const auto os1 = [&]() -> AlVal {
      if (al_truthy(need_b26) &&
        (ord == int64_t{1}) &&
        (al_truthy(is_prim) || (!(al_has(off_sym, off))))) {
        return al_put(off_sym, off, idx);
      } else {
        return off_sym;
      }
    }();
    if ((off < int64_t{0}) || (off > sec_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: global symbol offset out of bounds: ", al_str(nm))));
    } else if (al_has(glob_seen, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: duplicate global symbol: ", al_str(nm))));
    } else {
      return xa_macho_build_globals(
        al_tail(globals),
        al_fx_add(idx, int64_t{1}),
        data_addr,
        bss_addr,
        sec_szs,
        roots_vec,
        need_b26,
        pu1,
        os1,
        al_put(glob_seen, nm, idx),
        al_cons(al_list(mname, int64_t{15}, ord, ndesc, val), syms_acc)
      );
    }
  }
}

/// Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map.
[[nodiscard]] AlVal xa_macho_build_exts(auto exts, auto idx, auto glob_seen, auto ext_map, auto syms_acc) {
  if (al_is_null(exts)) {
    return al_list(idx, ext_map, al_reverse(syms_acc));
  } else {
    const auto nm = al_head(exts);
    const auto mname = al_cat("_", nm);
    if (al_has(glob_seen, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: external symbol collides with defined global: ", al_str(nm))));
    } else {
      return xa_macho_build_exts(
        al_tail(exts),
        al_fx_add(idx, int64_t{1}),
        glob_seen,
        al_put(ext_map, nm, idx),
        al_cons(al_list(mname, int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}), syms_acc)
      );
    }
  }
}

/// Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow.
[[nodiscard]] AlVal xa_macho_reloc_word1(auto symnum, auto pcrel, auto rlen, auto ext, auto rtype) {
  if ((symnum < int64_t{0}) || (symnum > int64_t{16777215})) {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: ", al_str(symnum))));
  } else {
    return ((symnum & int64_t{16777215}) | (al_shl((pcrel & int64_t{1}), int64_t{24}) | (al_shl((rlen & int64_t{3}), int64_t{25}) | (al_shl((ext & int64_t{1}), int64_t{27}) | al_shl((rtype & int64_t{15}), int64_t{28})))));
  }
}

/// Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607].
[[nodiscard]] AlVal xa_macho_chk_addend24(auto addend, auto sym_name) {
  if ((addend >= int64_t{-8388608}) && (addend <= int64_t{8388607})) {
    return (addend & int64_t{16777215});
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (", al_str(addend), ") for symbol ", al_str(sym_name))));
  }
}

/// Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing.
[[nodiscard]] AlVal xa_macho_resolve_target(auto skind, auto sname, auto loc_map, auto ext_map) {
  if (al_eq(skind, al_sym("ext"))) {
    const auto eidx = al_get(ext_map, sname);
    if (al_is_null(eidx)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: missing external symbol in ext-syms: ", al_str(sname))));
    } else {
      return al_cons(eidx, int64_t{0});
    }
  } else if (al_eq(skind, al_sym("text")) ||
    al_eq(skind, al_sym("data")) ||
    al_eq(skind, al_sym("bss"))) {
    const auto linfo = al_get(loc_map, sname);
    if (al_is_null(linfo)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: internal reloc target missing from local-defs: ", al_str(sname))));
    } else {
      const auto want_ord = xa_macho_sec_ord(skind);
      if (!(al_nth(int64_t{1}, linfo) == want_ord)) {
        throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: local symbol section mismatch for ", al_str(sname))));
      } else {
        return al_cons(al_nth(int64_t{0}, linfo), al_nth(int64_t{2}, linfo));
      }
    }
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: invalid relocation sym-kind: ", al_str(skind))));
  }
}

/// Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments.
[[nodiscard]] AlVal xa_macho_encode_trelocs(auto trelocs, auto text_sz, auto loc_map, auto ext_map, auto acc) {
  if (al_is_null(trelocs)) {
    return xa_macho_sort_relocs_desc(al_reverse(acc));
  } else {
    const auto r = al_head(trelocs);
    const auto off = xa_obj_tr_off(r);
    const auto kind = xa_obj_tr_kind(r);
    const auto skind = xa_obj_tr_skind(r);
    const auto sname = xa_obj_tr_sname(r);
    const auto addend = xa_obj_tr_addend(r);
    if ((off < int64_t{0}) ||
      ((off + int64_t{4}) > text_sz) ||
      (!((off & int64_t{3}) == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: invalid .text reloc offset ", al_str(off), " for ", al_str(sname))));
    } else {
      const auto tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map);
      const auto sidx = al_head(tgt);
      const auto base_off = al_tail(tgt);
      if (al_eq(kind, al_sym("a64-call26")) || al_eq(kind, al_sym("a64-jump26"))) {
        if (!(addend == int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: non-zero addend on branch26 for ", al_str(sname))));
        } else {
          const auto w1 = xa_macho_reloc_word1(sidx, int64_t{1}, int64_t{2}, int64_t{1}, int64_t{2});
          return xa_macho_encode_trelocs(
            al_tail(trelocs),
            text_sz,
            loc_map,
            ext_map,
            al_cons(al_cons(off, w1), acc)
          );
        }
      } else if (al_eq(kind, al_sym("a64-adrp"))) {
        const auto w_pg = xa_macho_reloc_word1(sidx, int64_t{1}, int64_t{2}, int64_t{1}, int64_t{3});
        const auto acc1 = [&]() -> AlVal {
          if (addend == int64_t{0}) {
            return acc;
          } else {
            const auto a24 = xa_macho_chk_addend24(addend, sname);
            return al_cons(al_cons(off, xa_macho_reloc_word1(a24, int64_t{0}, int64_t{2}, int64_t{0}, int64_t{10})), acc);
          }
        }();
        return xa_macho_encode_trelocs(
          al_tail(trelocs),
          text_sz,
          loc_map,
          ext_map,
          al_cons(al_cons(off, w_pg), acc1)
        );
      } else if (al_eq(kind, al_sym("a64-add-lo12")) ||
        al_eq(kind, al_sym("a64-ldst64-lo12")) ||
        al_eq(kind, al_sym("a64-ldst32-lo12")) ||
        al_eq(kind, al_sym("a64-ldst16-lo12")) ||
        al_eq(kind, al_sym("a64-ldst8-lo12"))) {
        const auto eff_off = (base_off + addend);
        [[maybe_unused]] const auto _al = [&]() -> AlVal {
          if (al_eq(kind, al_sym("a64-ldst64-lo12"))) {
            if ((eff_off & int64_t{7}) == int64_t{0}) {
              return true;
            } else {
              throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unaligned ldst64-lo12 for ", al_str(sname))));
            }
          } else if (al_eq(kind, al_sym("a64-ldst32-lo12"))) {
            if ((eff_off & int64_t{3}) == int64_t{0}) {
              return true;
            } else {
              throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unaligned ldst32-lo12 for ", al_str(sname))));
            }
          } else if (al_eq(kind, al_sym("a64-ldst16-lo12"))) {
            if ((eff_off & int64_t{1}) == int64_t{0}) {
              return true;
            } else {
              throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unaligned ldst16-lo12 for ", al_str(sname))));
            }
          } else {
            return true;
          }
        }();
        const auto w_lo = xa_macho_reloc_word1(sidx, int64_t{0}, int64_t{2}, int64_t{1}, int64_t{4});
        const auto acc1 = [&]() -> AlVal {
          if (addend == int64_t{0}) {
            return acc;
          } else {
            const auto a24 = xa_macho_chk_addend24(addend, sname);
            return al_cons(al_cons(off, xa_macho_reloc_word1(a24, int64_t{0}, int64_t{2}, int64_t{0}, int64_t{10})), acc);
          }
        }();
        return xa_macho_encode_trelocs(
          al_tail(trelocs),
          text_sz,
          loc_map,
          ext_map,
          al_cons(al_cons(off, w_lo), acc1)
        );
      } else {
        throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unsupported AArch64 text reloc kind: ", al_str(kind))));
      }
    }
  }
}

/// Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
/// returns (ascending-patches . descending-relocs).
[[nodiscard]] AlVal xa_macho_encode_drelocs(auto drelocs, auto data_sz, auto loc_map, auto ext_map, auto pm, auto acc) {
  if (al_is_null(drelocs)) {
    return al_cons(al_reverse(xa_macho_sort_relocs_desc(al_reverse(pm))), xa_macho_sort_relocs_desc(al_reverse(acc)));
  } else {
    const auto r = al_head(drelocs);
    const auto off = xa_obj_dr_off(r);
    const auto skind = xa_obj_dr_skind(r);
    const auto sname = xa_obj_dr_sname(r);
    const auto addend = xa_obj_dr_addend(r);
    if ((off < int64_t{0}) || ((off + int64_t{8}) > data_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: invalid .data reloc offset ", al_str(off), " for ", al_str(sname))));
    } else {
      const auto tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map);
      const auto sidx = al_head(tgt);
      const auto pm1 = al_cons(al_cons(off, addend), pm);
      const auto w1 = xa_macho_reloc_word1(sidx, int64_t{0}, int64_t{3}, int64_t{1}, int64_t{0});
      return xa_macho_encode_drelocs(
        al_tail(drelocs),
        data_sz,
        loc_map,
        ext_map,
        pm1,
        al_cons(al_cons(off, w1), acc)
      );
    }
  }
}

/// Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
/// str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
[[nodiscard]] AlVal xa_macho_build_strtab(auto syms, auto cur_off, auto str_acc, auto nlist_acc) {
  if (al_is_null(syms)) {
    const auto pad = al_fx_sub(xa_macho_align_up(cur_off, int64_t{8}), cur_off);
    const auto str_acc2 = al_cons(xa_macho_zeros_str(pad), str_acc);
    return al_list(
      al_fx_add(cur_off, pad),
      al_bytes_concat(al_reverse(str_acc2)),
      al_reverse(nlist_acc)
    );
  } else {
    const auto s = al_head(syms);
    const auto nm = al_nth(int64_t{0}, s);
    [[maybe_unused]] const auto _nchk = [&]() -> AlVal {
      if (al_truthy(xa_obj_sym_name_valid_p(nm))) {
        return true;
      } else {
        throw std::runtime_error(al_str("xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes"));
      }
    }();
    const auto nty = al_nth(int64_t{1}, s);
    const auto nsec = al_nth(int64_t{2}, s);
    const auto ndesc = al_nth(int64_t{3}, s);
    const auto nval = al_nth(int64_t{4}, s);
    const auto slen = al_fx_add(al_len(nm), int64_t{1});
    const auto str_acc1 = al_cons(al_bytes_byte(int64_t{0}), al_cons(nm, str_acc));
    return xa_macho_build_strtab(
      al_tail(syms),
      al_fx_add(cur_off, slen),
      str_acc1,
      al_cons(al_list(cur_off, nty, nsec, ndesc, nval), nlist_acc)
    );
  }
}

/// Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator.
[[nodiscard]] AlVal xa_macho_push_sect64(auto sectname, auto segname, auto addr, auto sz, auto off, auto align, auto reloff, auto nreloc, auto flags, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_macho_push_fixed_str(sectname, int64_t{16}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_macho_push_fixed_str(segname, int64_t{16}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u64(addr, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u64(sz, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(off, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u32(align, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u32(reloff, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_macho_push_u32(nreloc, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_macho_push_u32(flags, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_macho_push_u32(int64_t{0}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_macho_push_u32(int64_t{0}, _x_th_11);
  return xa_macho_push_u32(int64_t{0}, _x_th_12);
}

/// Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks.
[[nodiscard]] AlVal xa_macho_relocs_str_loop(auto rels, auto blk, auto nblk, auto done) {
  if (al_is_null(rels)) {
    return xa_macho_join_done(xa_macho_close_blk(blk, done));
  } else if (nblk >= int64_t{512}) {
    return xa_macho_relocs_str_loop(rels, nullptr, int64_t{0}, xa_macho_close_blk(blk, done));
  } else {
    const auto r = al_head(rels);
    return xa_macho_relocs_str_loop(
      al_tail(rels),
      al_cons(al_bytes_u32((al_tail(r) & int64_t{4294967295LL})), al_cons(al_bytes_u32((al_head(r) & int64_t{4294967295LL})), blk)),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks.
[[nodiscard]] AlVal xa_macho_nlists_str_loop(auto nlists, auto blk, auto nblk, auto done) {
  if (al_is_null(nlists)) {
    return xa_macho_join_done(xa_macho_close_blk(blk, done));
  } else if (nblk >= int64_t{512}) {
    return xa_macho_nlists_str_loop(nlists, nullptr, int64_t{0}, xa_macho_close_blk(blk, done));
  } else {
    const auto nl = al_head(nlists);
    const auto ndesc = al_nth(int64_t{3}, nl);
    return xa_macho_nlists_str_loop(
      al_tail(nlists),
      al_cons(xa_macho_u64_str(al_nth(int64_t{4}, nl)), al_cons(al_bytes_byte((al_shr(ndesc, int64_t{8}) & int64_t{255})), al_cons(al_bytes_byte((ndesc & int64_t{255})), al_cons(al_bytes_byte((al_nth(int64_t{2}, nl) & int64_t{255})), al_cons(al_bytes_byte((al_nth(int64_t{1}, nl) & int64_t{255})), al_cons(al_bytes_u32((al_nth(int64_t{0}, nl) & int64_t{4294967295LL})), blk)))))),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
/// when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
/// `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
[[nodiscard]] AlVal xa_macho_build_header(auto plat, auto minos, auto sdk, auto text_sz, auto data_addr, auto data_sz, auto data_off, auto bss_addr, auto bss_sz, auto vmsize, auto filesize, auto trel_off, auto n_trel, auto drel_off, auto n_drel, auto sym_off, auto nsyms, auto str_off, auto str_sz, auto n_loc, auto n_extdef, auto after_glob, auto n_undef, auto leaf) {
  const auto fo = (al_is_null(leaf) ? int64_t{480} : int64_t{560});
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{4277009103LL}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{16777228}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(int64_t{1}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(int64_t{4}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u32(al_fx_sub(fo, int64_t{40}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u32(int64_t{8192}, _x_th_7);
    return xa_macho_push_u32(int64_t{0}, _x_th_8);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{25}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(al_fx_sub(fo, int64_t{168}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_fixed_str("", int64_t{16}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u64(int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u64(vmsize, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u64(fo, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u64(filesize, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_macho_push_u32(int64_t{7}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_macho_push_u32(int64_t{7}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_macho_push_u32((al_is_null(leaf) ? int64_t{3} : int64_t{4}), _x_th_10);
    return xa_macho_push_u32(int64_t{0}, _x_th_11);
  }();
  const auto a2b = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_sect64(
      "__text",
      "__TEXT",
      int64_t{0},
      text_sz,
      fo,
      int64_t{4},
      trel_off,
      n_trel,
      int64_t{2147484672LL},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_sect64(
      "__data",
      "__DATA",
      data_addr,
      data_sz,
      data_off,
      int64_t{4},
      drel_off,
      n_drel,
      int64_t{0},
      _x_th_2
    );
    return xa_macho_push_sect64(
      "__bss",
      "__DATA",
      bss_addr,
      bss_sz,
      int64_t{0},
      int64_t{4},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      _x_th_3
    );
  }();
  const auto a2 = [&]() -> AlVal {
    if (al_is_null(leaf)) {
      return a2b;
    } else {
      return xa_macho_push_sect64(
        "__leaf",
        "__ALIEN",
        al_at_c<0>(leaf),
        al_at_c<1>(leaf),
        al_at_c<2>(leaf),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{33554432},
        a2b
      );
    }
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{50}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{24}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(plat, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(minos, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(sdk, _x_th_5);
    return xa_macho_push_u32(int64_t{0}, _x_th_6);
  }();
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{2}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{24}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(sym_off, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(nsyms, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(str_off, _x_th_5);
    return xa_macho_push_u32(str_sz, _x_th_6);
  }();
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a4;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{11}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{80}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(n_loc, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(n_loc, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u32(n_extdef, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u32(after_glob, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_macho_push_u32(n_undef, _x_th_8);
    return xa_macho_push_zeros(int64_t{48}, _x_th_9);
  }();
  return xa_macho_blist_str_loop(
    al_reverse(xa_macho_push_zeros(int64_t{8}, a5)),
    nullptr,
    int64_t{0},
    nullptr
  );
}

/// Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
/// as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
[[nodiscard]] AlVal xa_obj_macho_emit(auto bundle0) {
  const auto bundle = xa_obj_prune_bss_bundle(bundle0);
  const auto arch = xa_obj_b_arch(bundle);
  const auto os = xa_obj_b_os(bundle);
  [[maybe_unused]] const auto _chk_arch = [&]() -> AlVal {
    if (al_equal(arch, "aarch64")) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-macho-emit: unsupported arch: ", al_str(arch))));
    }
  }();
  const auto plat = xa_macho_platform_id(os);
  const auto minos0 = xa_obj_b_minos(bundle);
  const auto minos = al_if((al_is_int(minos0) && (minos0 > int64_t{0})), [&]() { return minos0; }, [&]() { return xa_macho_default_minos(os); });
  const auto sdk0 = xa_obj_b_sdk(bundle);
  const auto sdk = al_if((al_is_int(sdk0) && (sdk0 > int64_t{0})), [&]() { return sdk0; }, [&]() { return int64_t{0}; });
  const auto text_str = xa_macho_bytes_str(xa_obj_b_text(bundle));
  const auto data_str = xa_macho_bytes_str(xa_obj_b_data(bundle));
  const auto text_sz = al_len(text_str);
  const auto data_sz = al_len(data_str);
  const auto bss_raw = xa_obj_b_bss(bundle);
  const auto leaf_str = xa_obj_b_leaf_meta(bundle);
  const auto leaf_sz = (al_is_null(leaf_str) ? int64_t{0} : al_len(leaf_str));
  [[maybe_unused]] const auto _schk = [&]() -> AlVal {
    if ((!al_is_int(bss_raw)) ||
      (bss_raw < int64_t{0}) ||
      (text_sz > int64_t{2147483647}) ||
      (data_sz > int64_t{2147483647}) ||
      (bss_raw > int64_t{2147483647}) ||
      (leaf_sz > int64_t{2147483647})) {
      throw std::runtime_error(al_str("xa-obj-macho-emit: section size out of 32-bit Mach-O range"));
    } else {
      return true;
    }
  }();
  const auto bss_sz = bss_raw;
  const auto fileoff = (al_is_null(leaf_str) ? int64_t{480} : int64_t{560});
  const auto data_addr = xa_macho_align_up(text_sz, int64_t{16});
  const auto text_pad = al_fx_sub(data_addr, text_sz);
  const auto data_off = al_fx_add(fileoff, data_addr);
  const auto leaf_addr = xa_macho_align_up(al_fx_add(data_addr, data_sz), int64_t{4});
  const auto leaf_pad = al_if(al_is_null(leaf_str), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(leaf_addr, al_fx_add(data_addr, data_sz)); });
  const auto bss_addr = xa_macho_align_up(
    al_fx_add(al_if(al_is_null(leaf_str), [&]() { return al_fx_add(data_addr, data_sz); }, [&]() { return leaf_addr; }), leaf_sz),
    int64_t{16}
  );
  const auto vmsize = al_fx_add(bss_addr, bss_sz);
  const auto filesize = al_fx_sub(al_fx_add(al_fx_add(data_off, data_sz), al_fx_add(leaf_pad, leaf_sz)), fileoff);
  const auto locals_in = xa_obj_b_locals(bundle);
  const auto globals_in = xa_obj_b_globals(bundle);
  const auto trelocs_in = xa_obj_b_trelocs(bundle);
  const auto sec_szs = al_list(text_sz, data_sz, bss_sz);
  const auto t_ana = xa_macho_analyze_text(text_str, text_sz, locals_in, globals_in, trelocs_in);
  const auto roots_vec = al_head(t_ana);
  const auto cands_vec = al_tail(t_ana);
  const auto rlen = al_len(roots_vec);
  const auto need_b26 = (rlen > int64_t{1});
  const auto si0 = xa_macho_scan_sym_defs(globals_in, true, AlMap{}, AlMap{}, AlMap{});
  const auto si1 = xa_macho_scan_sym_defs(
    locals_in,
    nullptr,
    al_nth(int64_t{0}, si0),
    al_nth(int64_t{1}, si0),
    al_nth(int64_t{2}, si0)
  );
  const auto gpos = al_nth(int64_t{0}, si1);
  const auto anc_res = xa_macho_add_anchors(
    int64_t{1},
    int64_t{0},
    data_addr,
    bss_addr,
    sec_szs,
    al_nth(int64_t{1}, si1),
    al_nth(int64_t{2}, si1),
    need_b26,
    AlMap{},
    AlMap{},
    nullptr
  );
  const auto loc_res = xa_macho_build_locals(
    locals_in,
    al_nth(int64_t{0}, anc_res),
    data_addr,
    bss_addr,
    sec_szs,
    roots_vec,
    need_b26,
    gpos,
    al_nth(int64_t{1}, anc_res),
    al_nth(int64_t{2}, anc_res),
    AlMap{},
    al_nth(int64_t{3}, anc_res)
  );
  const auto n_loc = al_nth(int64_t{0}, loc_res);
  const auto loc_map = al_nth(int64_t{1}, loc_res);
  const auto loc_syms = al_nth(int64_t{4}, loc_res);
  const auto glob_res = xa_macho_build_globals(
    globals_in,
    n_loc,
    data_addr,
    bss_addr,
    sec_szs,
    roots_vec,
    need_b26,
    al_nth(int64_t{2}, loc_res),
    al_nth(int64_t{3}, loc_res),
    AlMap{},
    nullptr
  );
  const auto after_glob = al_nth(int64_t{0}, glob_res);
  const auto glob_seen = al_nth(int64_t{1}, glob_res);
  const auto off_sym = al_nth(int64_t{2}, glob_res);
  const auto n_extdef = al_fx_sub(after_glob, n_loc);
  const auto glob_syms = al_nth(int64_t{3}, glob_res);
  const auto exts_sorted = xa_macho_sort_dedup_strs(xa_obj_b_exts(bundle));
  const auto ext_res = xa_macho_build_exts(exts_sorted, after_glob, glob_seen, AlMap{}, nullptr);
  const auto nsyms = al_nth(int64_t{0}, ext_res);
  const auto ext_map = al_nth(int64_t{1}, ext_res);
  const auto ext_syms = al_nth(int64_t{2}, ext_res);
  const auto n_undef = al_fx_sub(nsyms, after_glob);
  const auto all_syms = xa_append_fast(loc_syms, xa_append_fast(glob_syms, ext_syms));
  const auto trel_base = xa_macho_encode_trelocs(trelocs_in, text_sz, loc_map, ext_map, nullptr);
  const auto trel_res = [&]() -> AlVal {
    if (al_truthy(need_b26)) {
      return xa_macho_stream_b26_back(
        text_str,
        al_fx_sub(text_sz, int64_t{4}),
        text_sz,
        trel_base,
        roots_vec,
        al_fx_sub(rlen, int64_t{1}),
        cands_vec,
        off_sym,
        text_sz,
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr
      );
    } else {
      return al_list(
        text_str,
        xa_list_len(trel_base),
        xa_macho_relocs_str_loop(trel_base, nullptr, int64_t{0}, nullptr)
      );
    }
  }();
  const auto text_str2 = al_nth(int64_t{0}, trel_res);
  const auto n_trel = al_nth(int64_t{1}, trel_res);
  const auto trel_str = al_nth(int64_t{2}, trel_res);
  const auto drel_res = xa_macho_encode_drelocs(
    xa_obj_b_drelocs(bundle),
    data_sz,
    loc_map,
    ext_map,
    nullptr,
    nullptr
  );
  const auto data_pats = al_head(drel_res);
  const auto drel_enc = al_tail(drel_res);
  const auto n_drel = xa_list_len(drel_enc);
  const auto after_data = al_fx_add(al_fx_add(data_off, data_sz), al_fx_add(leaf_pad, leaf_sz));
  const auto rel_base = xa_macho_align_up(after_data, int64_t{8});
  const auto rel_pad = al_fx_sub(rel_base, after_data);
  const auto trel_off = al_if((n_trel > int64_t{0}), [&]() { return rel_base; }, [&]() { return int64_t{0}; });
  const auto drel_base = al_fx_add(rel_base, al_fx_mul(n_trel, int64_t{8}));
  const auto drel_off = al_if((n_drel > int64_t{0}), [&]() { return drel_base; }, [&]() { return int64_t{0}; });
  const auto sym_off = xa_macho_align_up(al_fx_add(drel_base, al_fx_mul(n_drel, int64_t{8})), int64_t{8});
  const auto str_off = al_fx_add(sym_off, al_fx_mul(nsyms, int64_t{16}));
  const auto st_res = xa_macho_build_strtab(all_syms, int64_t{1}, al_list(al_bytes_byte(int64_t{0})), nullptr);
  const auto str_sz = al_nth(int64_t{0}, st_res);
  [[maybe_unused]] const auto _ochk = [&]() -> AlVal {
    if ((nsyms > int64_t{16777215}) ||
      (sym_off > int64_t{4294967295LL}) ||
      (str_off > int64_t{4294967295LL}) ||
      (str_sz > int64_t{4294967295LL})) {
      throw std::runtime_error(al_str("xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits"));
    } else {
      return true;
    }
  }();
  const auto str_bytes = al_nth(int64_t{1}, st_res);
  const auto nlists = al_nth(int64_t{2}, st_res);
  const auto hdr_str = xa_macho_build_header(
    plat,
    minos,
    sdk,
    text_sz,
    data_addr,
    data_sz,
    data_off,
    bss_addr,
    bss_sz,
    vmsize,
    filesize,
    trel_off,
    n_trel,
    drel_off,
    n_drel,
    sym_off,
    nsyms,
    str_off,
    str_sz,
    n_loc,
    n_extdef,
    after_glob,
    n_undef,
    al_if(al_is_null(leaf_str), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{leaf_addr, leaf_sz, al_fx_add(fileoff, leaf_addr)}; })
  );
  return al_bytes_concat(al_list(
    hdr_str,
    text_str2,
    xa_macho_zeros_str(text_pad),
    xa_macho_patch_data_str(data_str, int64_t{0}, data_pats, nullptr),
    xa_macho_zeros_str(leaf_pad),
    al_if(al_is_null(leaf_str), [&]() { return ""; }, [&]() { return leaf_str; }),
    xa_macho_zeros_str(rel_pad),
    trel_str,
    xa_macho_relocs_str_loop(drel_enc, nullptr, int64_t{0}, nullptr),
    xa_macho_nlists_str_loop(nlists, nullptr, int64_t{0}, nullptr),
    str_bytes
  ));
}

