// [Alien pure view (cpp) | 248 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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

[[nodiscard]] AlVal xa_air_ipa_inc_insts(auto insts, int64_t i, auto inc);
[[nodiscard]] AlVal xa_air_ipa_mv_rets(auto cls, auto acc);
[[nodiscard]] AlVal xa_air_ipa_agg_rets(auto fcls, auto acc);
[[nodiscard]] AlVal xa_air_ipa_sites_fresh_p(auto sites, int64_t j, auto ctx);
[[nodiscard]] AlVal xa_air_ipa_all_val_p(auto tys);
[[nodiscard]] AlVal xa_air_ipa_fwd_spec(auto fwds, auto nm, auto specs, auto fm, auto lcs, auto acc);
[[nodiscard]] AlVal xa_air_ipa_called_blks(auto blocks, int64_t b, int64_t nb, auto acc);
[[nodiscard]] AlVal xa_air_ipa_called_insts(auto insts, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_ipa_fwd_names(auto fwds, auto work);
[[nodiscard]] AlVal xa_air_ipa_spec_settle(auto ks, auto specs);
[[nodiscard]] AlVal xa_air_ipa_spec_unbox_p(auto sp);
[[nodiscard]] AlVal xa_air_ipa_fcls_unbox_p(auto fcls);
[[nodiscard]] AlVal xa_air_ipa_memq_sym(auto x, auto xs);
[[nodiscard]] AlVal xa_air_ipa_drop_inst_idxs(auto insts, int64_t i, int64_t n, auto dels, auto acc);
[[nodiscard]] AlVal xa_air_ipa_take(auto xs, int64_t k, auto acc);
[[nodiscard]] AlVal xa_air_ipa_drop(auto xs, int64_t k);
[[nodiscard]] AlVal xa_air_ipa_region_insts_p(auto insts, int64_t i);
[[nodiscard]] AlVal xa_air_ipa_st_new_fns(auto st, auto fns);
[[nodiscard]] AlVal xa_air_ipa_ret_st_first_ref(auto ops);
[[nodiscard]] AlVal xa_air_ipa_ret_st_mod(auto m0, auto fs);
[[nodiscard]] AlVal xa_air_ipa_ret_st_clone(auto fns, auto owner);
[[nodiscard]] AlVal xa_air_opt_ll_sb_selftest(auto acc);
[[nodiscard]] AlVal xa_air_opt_ll_ren_ps(auto ps, auto pfx, auto vren);
[[nodiscard]] AlVal xa_air_opt_ll_ren_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto pfx, auto vren);
[[nodiscard]] AlVal xa_air_opt_ll_find_inst(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto caller_nm, int64_t ceff, std::vector<AlVal> blocks, auto valtbl, auto cands, int64_t budget, int64_t nb, int64_t max_nb);
[[nodiscard]] AlVal xa_air_opt_h_inline_leaf_loops_fns(auto fns, auto data_kinds);
[[nodiscard]] AlVal xa_air_opt_sb_reads_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_set);
[[nodiscard]] AlVal xa_air_opt_sb_reads_ops_p(auto ops, auto def_set);
[[nodiscard]] AlVal xa_air_opt_sb_add_ps(auto ps, auto acc);
[[nodiscard]] AlVal xa_air_opt_sb_add_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_opt_sb_pick_hot(int64_t j, auto p0, int64_t b_rng, int64_t b_chk, auto chkm, auto rng_info, std::vector<AlVal> blocks, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_sb_list_set(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_opt_sb_arm_ok(auto hot_ref, int64_t j, auto p0, auto bval, auto def_set, std::vector<AlVal> blocks, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_sb_hot_args_ok_p(auto eas, auto p0, auto bval, auto def_set);
[[nodiscard]] AlVal xa_air_opt_sb_edge_match(int64_t b, int64_t slot, auto ref, auto plan, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_sb_hot_args_uses_p(auto eas, auto vn);
[[nodiscard]] AlVal xa_air_opt_sb_pick_pfx(int64_t k, auto blkidx, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_sb_emit_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto redir_m, auto blks_m, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_str_bypass_fn(auto fn);
[[nodiscard]] AlVal xa_air_ipa_hrel_any_blks(auto blks, int64_t b, int64_t nb);
[[nodiscard]] AlVal xa_air_ipa_hrel_any_is(auto is, int64_t i, int64_t n);

/// Finds the instruction index defining SSA variable `nm` in `insts`, or -1.
[[nodiscard]] AlVal xa_air_ipa_find_def_idx(auto insts, int64_t i, int64_t n, auto nm) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(xa_air_sroa_dst1(al_vec_ref(insts, i)), nm)) {
    return i;
  } else {
    return xa_air_ipa_find_def_idx(insts, al_fx_add(i, int64_t{1}), n, nm);
  }
}

/// Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil.
[[nodiscard]] AlVal xa_air_ipa_const_sym_of(auto opnd, auto fn) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = al_get(xa_air_fn_valtbl(fn), xa_air_v_op_arg1(opnd));
    if (al_is_null(ve) || (!(al_equal(al_nth(int64_t{5}, ve), "h.const")))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn), al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
      const auto args = xa_air_inst_args(ins);
      if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
/// have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
[[nodiscard]] AlVal xa_air_ipa_scan_raw_stores(auto insts, int64_t i, int64_t end, auto pnm, int64_t nf, auto fty, auto fn, auto sym_nm, auto slots, auto dels, int64_t scnt) {
  if (i >= end) {
    if ((!al_is_null(sym_nm)) && (al_len(slots) == nf) && (scnt == al_fx_add(nf, int64_t{1}))) {
      return al_list(sym_nm, slots, dels, scnt);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto p_used = xa_air_ipa_ops_ref_p(args, al_put(AlMap{}, pnm, true));
    if (!al_truthy(p_used)) {
      return xa_air_ipa_scan_raw_stores(
        insts,
        al_fx_add(i, int64_t{1}),
        end,
        pnm,
        nf,
        fty,
        fn,
        sym_nm,
        slots,
        dels,
        scnt
      );
    } else if (!(al_equal(op, "l.store") &&
      (xa_list_len(args) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), pnm) &&
      (!(al_truthy(xa_air_ipa_ops_ref_p(al_list(al_nth(int64_t{3}, args)), al_put(AlMap{}, pnm, true))))))) {
      return nullptr;
    } else {
      const auto sty = xa_air_sroa_imm_type(al_nth(int64_t{0}, args));
      const auto off = xa_air_sroa_imm_int(al_nth(int64_t{2}, args));
      const auto val_op = al_nth(int64_t{3}, args);
      if (al_equal(sty, "val") && (!al_is_null(off)) && (off == int64_t{8}) && al_is_null(sym_nm)) {
        const auto sn = xa_air_ipa_const_sym_of(val_op, fn);
        if (al_is_null(sn)) {
          return nullptr;
        } else {
          return xa_air_ipa_scan_raw_stores(
            insts,
            al_fx_add(i, int64_t{1}),
            end,
            pnm,
            nf,
            fty,
            fn,
            sn,
            slots,
            al_put(dels, i, true),
            al_fx_add(scnt, int64_t{1})
          );
        }
      } else if (al_equal(sty, fty) &&
        (!al_is_null(off)) &&
        (off >= int64_t{16}) &&
        (al_mod(al_fx_sub(off, int64_t{16}), int64_t{8}) == int64_t{0})) {
        const auto slot = al_fx_div(al_fx_sub(off, int64_t{16}), int64_t{8});
        if ((slot < int64_t{0}) || (slot >= nf) || al_has(slots, slot)) {
          return nullptr;
        } else {
          return xa_air_ipa_scan_raw_stores(
            insts,
            al_fx_add(i, int64_t{1}),
            end,
            pnm,
            nf,
            fty,
            fn,
            sym_nm,
            al_put(slots, slot, val_op),
            al_put(dels, i, true),
            al_fx_add(scnt, int64_t{1})
          );
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Collects ordered slot operands `0..nf-1` from `slots-map`.
[[nodiscard]] AlVal xa_air_ipa_slots_list(auto slots, int64_t k, int64_t nf, auto acc) {
  if (k >= nf) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_slots_list(
      slots,
      al_fx_add(k, int64_t{1}),
      nf,
      al_cons(al_get(slots, k), acc)
    );
  }
}

/// Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
/// `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
[[nodiscard]] AlVal xa_air_ipa_match_raw_ret(auto insts, int64_t tag_idx, auto tag_ins, auto fn, auto use_cnt) {
  const auto targs = xa_air_inst_args(tag_ins);
  if (!((xa_list_len(targs) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
    al_equal(xa_air_sroa_imm_int(al_nth(int64_t{1}, targs)), int64_t{5}))) {
    return nullptr;
  } else {
    const auto pnm = xa_air_v_op_arg1(al_head(targs));
    const auto aidx = xa_air_ipa_find_def_idx(insts, int64_t{0}, tag_idx, pnm);
    if (aidx < int64_t{0}) {
      return nullptr;
    } else {
      const auto ains = al_vec_ref(insts, aidx);
      const auto aop = al_str(xa_air_inst_op(ains));
      const auto aargs = xa_air_inst_args(ains);
      const auto sz = al_if((al_equal(aop, "l.alloc") && (xa_list_len(aargs) == int64_t{2})), [&]() { return xa_air_sroa_imm_int(al_nth(int64_t{0}, aargs)); }, [&]() { return nullptr; });
      const auto hdr = al_if((!al_is_null(sz)), [&]() { return xa_air_sroa_imm_int(al_nth(int64_t{1}, aargs)); }, [&]() { return nullptr; });
      const auto sub = al_if(al_is_null(hdr), [&]() { return int64_t{-1}; }, [&]() { return (hdr & int64_t{255}); });
      const auto fty = [&]() -> AlVal {
        if (sub == int64_t{152}) {
          return "i64";
        } else if (sub == int64_t{120}) {
          return "f64";
        } else {
          return nullptr;
        }
      }();
      const auto nf = [&]() -> AlVal {
        if ((!al_is_null(sz)) &&
          (sz >= int64_t{24}) &&
          (al_mod(al_fx_sub(sz, int64_t{16}), int64_t{8}) == int64_t{0})) {
          return al_fx_div(al_fx_sub(sz, int64_t{16}), int64_t{8});
        } else {
          return int64_t{-1};
        }
      }();
      if ((nf < int64_t{1}) ||
        (nf > int64_t{4}) ||
        al_is_null(fty) ||
        (!(xa_air_ipa_get_cnt(use_cnt, pnm) == al_fx_add(nf, int64_t{2})))) {
        return nullptr;
      } else {
        const auto sr = xa_air_ipa_scan_raw_stores(
          insts,
          al_fx_add(aidx, int64_t{1}),
          tag_idx,
          pnm,
          nf,
          fty,
          fn,
          nullptr,
          AlMap{},
          al_put(al_put(AlMap{}, aidx, true), tag_idx, true),
          int64_t{0}
        );
        if (al_is_null(sr)) {
          return nullptr;
        } else {
          return al_list(
            al_sym("raw"),
            xa_air_ipa_slots_list(al_nth(int64_t{1}, sr), int64_t{0}, nf, nullptr),
            fty,
            al_list(sz, hdr, al_nth(int64_t{0}, sr)),
            nullptr,
            al_nth(int64_t{2}, sr)
          );
        }
      }
    }
  }
}

/// True when `ops` are exactly `(var p)` of the parameters `ps`, in order.
[[nodiscard]] AlVal xa_air_ipa_ops_are_params_p(auto ops, auto ps) {
  if (al_is_null(ops) && al_is_null(ps)) {
    return true;
  } else if (al_is_null(ops) || al_is_null(ps)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), xa_air_v_param_name(al_head(ps)))) {
    return xa_air_ipa_ops_are_params_p(al_tail(ops), al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
/// of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
/// exactly its parameters to another block), or nil.
[[nodiscard]] AlVal xa_air_ipa_rj_role(auto blk, int64_t b, int64_t n) {
  const auto term = xa_air_blk_term(blk);
  const auto op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  const auto ps = xa_air_blk_params(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if ((b == int64_t{0}) ||
    (al_len(xa_air_blk_insts(blk)) > int64_t{0}) ||
    (!(xa_list_len(ps) == n)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
    return nullptr;
  } else if (al_equal(op, "ret")) {
    if (al_truthy(xa_air_ipa_ops_are_params_p(targs, ps))) {
      return true;
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "jump") &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
    al_truthy(xa_air_ipa_ops_are_params_p(xa_air_v_op_arg2(al_head(targs)), ps))) {
    return xa_air_v_op_arg1(al_head(targs));
  } else {
    return nullptr;
  }
}

/// Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
/// `kind` 'j for a `jump` and 'o for any other terminator or instruction).
[[nodiscard]] AlVal xa_air_ipa_inc_ops(auto ops, int64_t b, auto kind, auto inc) {
  if (al_is_null(ops)) {
    return inc;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    const auto nm = xa_air_v_op_arg1(al_head(ops));
    return xa_air_ipa_inc_ops(
      al_tail(ops),
      b,
      kind,
      al_put(inc, nm, al_cons(al_list(b, kind, xa_air_v_op_arg2(al_head(ops))), al_get(inc, nm)))
    );
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_ipa_inc_ops(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      b,
      kind,
      inc
    );
  } else {
    return xa_air_ipa_inc_ops(al_tail(ops), b, kind, inc);
  }
}

/// Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
/// `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
[[nodiscard]] AlVal xa_air_ipa_inc_blks(auto blocks, int64_t b, int64_t nb, auto inc) {
  if (b >= nb) {
    return inc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto k = (((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "jump")) ? al_sym("j") : al_sym("o"));
    const auto inc1 = al_if(al_is_null(term), [&]() { return inc; }, [&]() { return xa_air_ipa_inc_ops(xa_air_term_args(term), b, k, inc); });
    return xa_air_ipa_inc_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_ipa_inc_insts(xa_air_blk_insts(blk), int64_t{0}, inc1)
    );
  }
}

/// Records the block-reference targets of instruction operands as `(-1 o nil)` edges.
[[nodiscard]] AlVal xa_air_ipa_inc_insts(auto insts, int64_t i, auto inc) {
  if (i >= al_len(insts)) {
    return inc;
  } else {
    return xa_air_ipa_inc_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      xa_air_ipa_inc_ops(
        xa_air_inst_args(al_vec_ref(insts, i)),
        int64_t{-1},
        al_sym("o"),
        inc
      )
    );
  }
}

/// True when every edge of `es` comes from a `jump` terminator.
[[nodiscard]] AlVal xa_air_ipa_all_jumps_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (!(al_eq(al_nth(int64_t{1}, al_head(es)), al_sym("j")))) {
    return nullptr;
  } else {
    return xa_air_ipa_all_jumps_p(al_tail(es));
  }
}

/// Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
/// all `jump`s.
[[nodiscard]] AlVal xa_air_ipa_rj_cands(auto blocks, int64_t b, int64_t nb, int64_t n, auto inc, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto role = xa_air_ipa_rj_role(blk, b, n);
    const auto es = al_if(al_is_null(role), [&]() { return nullptr; }, [&]() { return al_get(inc, xa_air_blk_name(blk)); });
    return xa_air_ipa_rj_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      n,
      inc,
      al_if(((!al_is_null(role)) && al_is_pair(es) && al_truthy(xa_air_ipa_all_jumps_p(es))), [&]() { return al_put(acc, xa_air_blk_name(blk), role); }, [&]() { return acc; })
    );
  }
}

/// True when following the parent roles from join `nm` reaches a root within `fuel` steps.
[[nodiscard]] AlVal xa_air_ipa_rj_rooted_p(auto nm, auto cands, int64_t fuel) {
  const auto role = al_get(cands, nm);
  if (al_eq(role, true)) {
    return true;
  } else if (al_is_null(role) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    return xa_air_ipa_rj_rooted_p(role, cands, al_fx_sub(fuel, int64_t{1}));
  }
}

/// The candidate joins of `ks` whose parent chain reaches a root.
[[nodiscard]] AlVal xa_air_ipa_rj_keep(auto ks, auto cands, int64_t fuel, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_ipa_rj_keep(
      al_tail(ks),
      cands,
      fuel,
      al_if(al_truthy(xa_air_ipa_rj_rooted_p(al_head(ks), cands, fuel)), [&]() { return al_put(acc, al_head(ks), al_get(cands, al_head(ks))); }, [&]() { return acc; })
    );
  }
}

/// Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
/// a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
/// direct callee), or nil when a path ends in any other terminator.
[[nodiscard]] AlVal xa_air_ipa_ret_sites(auto blocks, int64_t b, int64_t nb, auto joins, auto sites, auto fwds) {
  if (b >= nb) {
    return al_list(sites, fwds);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto j_p = al_has(joins, xa_air_blk_name(blk));
    if (al_equal(op, "trap") ||
      al_equal(op, "unreachable") ||
      al_equal(op, "br") ||
      al_equal(op, "switch")) {
      return xa_air_ipa_ret_sites(blocks, al_fx_add(b, int64_t{1}), nb, joins, sites, fwds);
    } else if (al_equal(op, "jump")) {
      const auto tgt = xa_air_v_op_arg1(al_head(targs));
      return xa_air_ipa_ret_sites(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        joins,
        al_if((al_has(joins, tgt) && (!al_truthy(j_p))), [&]() { return al_cons(al_list(b, xa_air_v_op_arg2(al_head(targs))), sites); }, [&]() { return sites; }),
        fwds
      );
    } else if (al_equal(op, "ret")) {
      return xa_air_ipa_ret_sites(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        joins,
        al_if(al_truthy(j_p), [&]() { return sites; }, [&]() { return al_cons(al_list(b, targs), sites); }),
        fwds
      );
    } else if (al_equal(op, "tailcall") &&
      al_is_null(xa_air_term_attrs(term)) &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
      return xa_air_ipa_ret_sites(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        joins,
        sites,
        al_cons(al_list(b, al_str(xa_air_v_op_arg1(al_head(targs))), al_tail(targs)), fwds)
      );
    } else {
      return nullptr;
    }
  }
}

/// Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
/// terminator edge.
[[nodiscard]] AlVal xa_air_ipa_inc1(auto ks, auto inc, auto entry, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto es = al_get(inc, al_head(ks));
    return xa_air_ipa_inc1(
      al_tail(ks),
      inc,
      entry,
      [&]() -> AlVal {
        if (al_is_pair(es) &&
          al_is_null(al_tail(es)) &&
          (al_nth(int64_t{0}, al_head(es)) >= int64_t{0}) &&
          (!(al_equal(al_head(ks), entry)))) {
          return al_put(acc, al_head(ks), al_nth(int64_t{2}, al_head(es)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Index of parameter `nm` in `ps`, or -1.
[[nodiscard]] AlVal xa_air_ipa_param_idx(auto ps, auto nm, int64_t j) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return j;
  } else {
    return xa_air_ipa_param_idx(al_tail(ps), nm, al_fx_add(j, int64_t{1}));
  }
}

/// Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name).
[[nodiscard]] AlVal xa_air_ipa_def_inst(auto nm, auto vt, auto blocks) {
  const auto ve = al_get(vt, nm);
  if (al_is_null(ve) ||
    (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
    (al_nth(int64_t{4}, ve) < int64_t{0}) ||
    (al_nth(int64_t{3}, ve) >= al_len(blocks))) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{3}, ve)));
    if (al_nth(int64_t{4}, ve) >= al_len(insts)) {
      return nullptr;
    } else {
      return al_vec_ref(insts, al_nth(int64_t{4}, ve));
    }
  }
}

/// Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
/// (`inc1`) for at most `fuel` steps.
[[nodiscard]] AlVal xa_air_ipa_resolve(auto op, auto vt, auto blocks, auto inc1, int64_t fuel) {
  if ((fuel <= int64_t{0}) || (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return op;
  } else {
    const auto nm = xa_air_v_op_arg1(op);
    const auto ve = al_get(vt, nm);
    const auto dop = al_if(al_is_null(ve), [&]() { return ""; }, [&]() { return al_nth(int64_t{5}, ve); });
    if (al_equal(dop, "param")) {
      const auto blk = al_vec_ref(blocks, al_nth(int64_t{3}, ve));
      const auto args = al_get(inc1, xa_air_blk_name(blk));
      const auto j = al_if(al_is_null(args), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, int64_t{0}); });
      if ((j < int64_t{0}) || (j >= xa_list_len(args))) {
        return op;
      } else {
        return xa_air_ipa_resolve(al_nth(j, args), vt, blocks, inc1, al_fx_sub(fuel, int64_t{1}));
      }
    } else if (al_equal(dop, "h.check") || al_equal(dop, "h.refine")) {
      const auto ins = xa_air_ipa_def_inst(nm, vt, blocks);
      const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      const auto src = al_if(al_equal(dop, "h.check"), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      if (al_is_null(src)) {
        return op;
      } else {
        return xa_air_ipa_resolve(src, vt, blocks, inc1, al_fx_sub(fuel, int64_t{1}));
      }
    } else {
      return op;
    }
  }
}

/// Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
/// or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
/// 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
[[nodiscard]] AlVal xa_air_ipa_f64_class(auto op, auto ctx) {
  const auto r = xa_air_ipa_resolve(
    op,
    al_nth(int64_t{0}, ctx),
    al_nth(int64_t{1}, ctx),
    al_nth(int64_t{2}, ctx),
    int64_t{16}
  );
  if (!(al_eq(xa_air_v_op_tag(r), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(r);
    const auto ve = al_get(al_nth(int64_t{0}, ctx), nm);
    const auto ins = xa_air_ipa_def_inst(nm, al_nth(int64_t{0}, ctx), al_nth(int64_t{1}, ctx));
    if (al_is_null(ve)) {
      return nullptr;
    } else if (al_is_null(ins)) {
      if (al_truthy(xa_air_opt_h_facts_satisfy_p(al_nth(int64_t{2}, ve), "f64"))) {
        return al_sym("f64");
      } else {
        return nullptr;
      }
    } else {
      const auto opstr = al_str(xa_air_inst_op(ins));
      const auto args = xa_air_inst_args(ins);
      if (!(al_truthy(xa_air_sroa_bx_def_f64_p(ins, opstr, args, al_nth(int64_t{3}, ctx))))) {
        return nullptr;
      } else if (al_equal(opstr, "h.f64.box") ||
        (al_equal(opstr, "call.rt") && al_truthy(xa_air_sroa_bx_raw_def_p(opstr, args, true)))) {
        return xa_air_ipa_fresh_cls(op, ctx);
      } else if (al_equal(opstr, "h.const")) {
        if (al_eq(xa_air_ipa_fresh_cls(op, ctx), al_sym("fresh"))) {
          return al_sym("const");
        } else {
          return al_sym("f64");
        }
      } else {
        return al_sym("f64");
      }
    }
  }
}

/// True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
/// box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
[[nodiscard]] AlVal xa_air_ipa_unboxable_p(auto c) {
  return al_eq(c, al_sym("fresh"));
}

/// Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil.
[[nodiscard]] AlVal xa_air_ipa_const_imm(auto op, auto ctx) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("imm-sym")) ||
    al_eq(tag, al_sym("imm-nil")) ||
    al_eq(tag, al_sym("imm-t"))) {
    return op;
  } else if (al_eq(tag, al_sym("imm-i"))) {
    if (al_is_null(xa_air_sroa_imm_int(op))) {
      return nullptr;
    } else {
      return op;
    }
  } else if (al_eq(tag, al_sym("var"))) {
    const auto ins = xa_air_ipa_def_inst(
      xa_air_v_op_arg1(op),
      al_nth(int64_t{0}, ctx),
      al_nth(int64_t{1}, ctx)
    );
    if ((!al_is_null(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
      al_is_pair(xa_air_inst_args(ins)) &&
      (!(al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("var"))))) {
      return xa_air_ipa_const_imm(al_head(xa_air_inst_args(ins)), ctx);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
/// `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
/// site; `dels` holds the indices of its construction. Nil otherwise.
[[nodiscard]] AlVal xa_air_ipa_site_rec(auto op, int64_t b, auto fn, auto use_cnt) {
  const auto nm = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return xa_air_v_op_arg1(op); }, [&]() { return nullptr; });
  const auto ve = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(xa_air_fn_valtbl(fn), nm); });
  if (al_is_null(ve) ||
    (!(al_equal(al_nth(int64_t{3}, ve), b))) ||
    (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
    (al_nth(int64_t{4}, ve) < int64_t{0}) ||
    (!(xa_air_ipa_get_cnt(use_cnt, nm) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn), b));
    const auto didx = al_nth(int64_t{4}, ve);
    const auto ins = al_vec_ref(insts, didx);
    const auto opstr = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto na = xa_list_len(args);
    if (al_equal(opstr, "h.cons") && (na == int64_t{2})) {
      return al_list(al_sym("pair"), args, nullptr, nullptr, nullptr, al_put(AlMap{}, didx, true));
    } else if (al_equal(opstr, "h.vec.new") && (na >= int64_t{1}) && (na <= int64_t{8})) {
      return al_list(al_sym("vec"), args, nullptr, nullptr, nullptr, al_put(AlMap{}, didx, true));
    } else if (al_equal(opstr, "l.tag")) {
      return xa_air_ipa_match_raw_ret(insts, didx, ins, fn, use_cnt);
    } else {
      return nullptr;
    }
  }
}

/// Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
/// kind, arity and raw layout.
[[nodiscard]] AlVal xa_air_ipa_site_recs(auto sites, auto fn, auto use_cnt, auto r0, auto acc) {
  if (al_is_null(sites)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(sites);
    const auto ops = al_nth(int64_t{1}, s);
    const auto r = al_if((al_is_pair(ops) && al_is_null(al_tail(ops))), [&]() { return xa_air_ipa_site_rec(al_head(ops), al_nth(int64_t{0}, s), fn, use_cnt); }, [&]() { return nullptr; });
    if (al_is_null(r) ||
      ((!al_is_null(r0)) &&
        (!(al_eq(al_nth(int64_t{0}, r), al_nth(int64_t{0}, r0)) &&
          (xa_list_len(al_nth(int64_t{1}, r)) == xa_list_len(al_nth(int64_t{1}, r0))) &&
          al_equal(al_nth(int64_t{2}, r), al_nth(int64_t{2}, r0)) &&
          al_equal(al_nth(int64_t{3}, r), al_nth(int64_t{3}, r0)))))) {
      return nullptr;
    } else {
      return xa_air_ipa_site_recs(
        al_tail(sites),
        fn,
        use_cnt,
        al_if(al_is_null(r0), [&]() { return r; }, [&]() { return r0; }),
        al_cons(r, acc)
      );
    }
  }
}

/// Field operands `k` of every site record of `recs`.
[[nodiscard]] AlVal xa_air_ipa_field_ops(auto recs, int64_t k, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_field_ops(
      al_tail(recs),
      k,
      al_cons(al_nth(k, al_nth(int64_t{1}, al_head(recs))), acc)
    );
  }
}

/// True when every element of `xs` is non-nil and `equal` to `x0`.
[[nodiscard]] AlVal xa_air_ipa_all_same_p(auto xs, auto x0) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_head(xs)) || (!(al_equal(al_head(xs), x0)))) {
    return nullptr;
  } else {
    return xa_air_ipa_all_same_p(al_tail(xs), x0);
  }
}

/// True when no element of `xs` is nil.
[[nodiscard]] AlVal xa_air_ipa_all_some_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_head(xs))) {
    return nullptr;
  } else {
    return xa_air_ipa_all_some_p(al_tail(xs));
  }
}

/// Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`).
[[nodiscard]] AlVal xa_air_ipa_map_const(auto ops, auto ctx, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_map_const(
      al_tail(ops),
      ctx,
      al_cons(xa_air_ipa_const_imm(al_head(ops), ctx), acc)
    );
  }
}

/// Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil.
[[nodiscard]] AlVal xa_air_ipa_map_f64(auto ops, auto ctx, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_map_f64(
      al_tail(ops),
      ctx,
      al_cons(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(al_head(ops), ctx)), acc)
    );
  }
}

/// Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
/// returns `(ftags . ok)`.
[[nodiscard]] AlVal xa_air_ipa_mix_tags(auto tags, auto fs, auto ftags, auto vtags) {
  if (al_is_null(tags)) {
    return al_cons(ftags, true);
  } else if (!al_is_null(al_head(fs))) {
    if (al_truthy(xa_air_v_in_list_p(al_head(tags), vtags))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_air_ipa_mix_tags(
        al_tail(tags),
        al_tail(fs),
        al_if(al_truthy(xa_air_v_in_list_p(al_head(tags), ftags)), [&]() { return ftags; }, [&]() { return al_cons(al_head(tags), ftags); }),
        vtags
      );
    }
  } else {
    if (al_truthy(xa_air_v_in_list_p(al_head(tags), ftags))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_air_ipa_mix_tags(
        al_tail(tags),
        al_tail(fs),
        ftags,
        al_if(al_truthy(xa_air_v_in_list_p(al_head(tags), vtags)), [&]() { return vtags; }, [&]() { return al_cons(al_head(tags), vtags); })
      );
    }
  }
}

/// Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
/// 0, or nil when one is not constant).
[[nodiscard]] AlVal xa_air_ipa_field_cls(auto kind, int64_t k, auto fty, auto ops, auto tags, auto ctx) {
  if (al_eq(kind, al_sym("raw"))) {
    if (al_equal(fty, "i64")) {
      return al_list(al_sym("i64"));
    } else {
      return al_list(al_sym("rf64"));
    }
  } else {
    const auto cs = xa_air_ipa_map_const(ops, ctx, nullptr);
    const auto fs = xa_air_ipa_map_f64(ops, ctx, nullptr);
    if (al_truthy(xa_air_ipa_all_same_p(cs, al_head(cs)))) {
      return al_list(al_sym("const"), al_head(cs));
    } else if (al_truthy(xa_air_ipa_all_some_p(fs))) {
      return al_list(al_sym("f64"));
    } else if (al_eq(kind, al_sym("vec")) &&
      (k > int64_t{0}) &&
      al_truthy(xa_air_ipa_all_some_p(tags)) &&
      (!(al_truthy(xa_air_ipa_all_same_p(tags, al_head(tags)))))) {
      const auto mt = xa_air_ipa_mix_tags(tags, fs, nullptr, nullptr);
      if (al_truthy(al_tail(mt)) && al_is_pair(al_head(mt))) {
        return al_list(al_sym("mix"), al_head(mt));
      } else {
        return al_list(al_sym("val"));
      }
    } else {
      return al_list(al_sym("val"));
    }
  }
}

/// Classes of fields `k..nf-1` of the site records `recs`.
[[nodiscard]] AlVal xa_air_ipa_fields_cls(auto recs, auto kind, int64_t k, int64_t nf, auto fty, auto tags, auto ctx, auto acc) {
  if (k >= nf) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_fields_cls(
      recs,
      kind,
      al_fx_add(k, int64_t{1}),
      nf,
      fty,
      tags,
      ctx,
      al_cons(xa_air_ipa_field_cls(kind, k, fty, xa_air_ipa_field_ops(recs, k, nullptr), tags, ctx), acc)
    );
  }
}

/// Distinct elements of `xs` in first-seen order.
[[nodiscard]] AlVal xa_air_ipa_distinct(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_v_in_list_p(al_head(xs), acc))) {
    return xa_air_ipa_distinct(al_tail(xs), acc);
  } else {
    return xa_air_ipa_distinct(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// True when some field class of `fcls` is `mix`.
[[nodiscard]] AlVal xa_air_ipa_has_mix_p(auto fcls) {
  if (al_is_null(fcls)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(fcls)), al_sym("mix"))) {
    return true;
  } else {
    return xa_air_ipa_has_mix_p(al_tail(fcls));
  }
}

/// Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`.
[[nodiscard]] AlVal xa_air_ipa_spec_rets(auto sp) {
  if (al_eq(al_head(sp), al_sym("mv"))) {
    return xa_air_ipa_mv_rets(al_nth(int64_t{1}, sp), nullptr);
  } else {
    return xa_air_ipa_agg_rets(al_nth(int64_t{3}, sp), nullptr);
  }
}

/// Lane types of `mv` slot classes.
[[nodiscard]] AlVal xa_air_ipa_mv_rets(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_mv_rets(
      al_tail(cls),
      al_cons((al_eq(al_head(cls), al_sym("f64")) ? "f64" : "val"), acc)
    );
  }
}

/// Lane types of aggregate field classes.
[[nodiscard]] AlVal xa_air_ipa_agg_rets(auto fcls, auto acc) {
  if (al_is_null(fcls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(al_head(fcls));
    return xa_air_ipa_agg_rets(
      al_tail(fcls),
      [&]() -> AlVal {
        if (al_eq(c, al_sym("const"))) {
          return acc;
        } else if (al_eq(c, al_sym("mix"))) {
          return al_cons("f64", al_cons("val", acc));
        } else if (al_eq(c, al_sym("f64")) || al_eq(c, al_sym("rf64"))) {
          return al_cons("f64", acc);
        } else if (al_eq(c, al_sym("i64"))) {
          return al_cons("i64", acc);
        } else {
          return al_cons("val", acc);
        }
      }()
    );
  }
}

/// Number of lanes of type `f64` (`fp` true) or of any other type among `rets`.
[[nodiscard]] AlVal xa_air_ipa_count_lanes(auto rets, auto fp, int64_t n) {
  if (al_is_null(rets)) {
    return n;
  } else {
    return xa_air_ipa_count_lanes(
      al_tail(rets),
      fp,
      al_if(al_eq(al_equal(al_head(rets), "f64"), fp), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
/// x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
[[nodiscard]] AlVal xa_air_ipa_lanes_ok_p(auto sp) {
  const auto rets = xa_air_ipa_spec_rets(sp);
  return (al_is_pair(rets) &&
    (xa_air_ipa_count_lanes(rets, nullptr, int64_t{0}) <= int64_t{4}) &&
    (xa_air_ipa_count_lanes(rets, true, int64_t{0}) <= int64_t{4}));
}

/// Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
/// `mix` field never has to tell two spellings of one symbol apart.
[[nodiscard]] AlVal xa_air_ipa_fix_tags(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (!(al_eq(xa_air_v_op_tag(al_head(cs)), al_sym("imm-i")))) {
    return nullptr;
  } else {
    return xa_air_ipa_fix_tags(al_tail(cs), al_cons(al_head(cs), acc));
  }
}

/// Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return).
[[nodiscard]] AlVal xa_air_ipa_agg_spec(auto recs, auto ctx) {
  const auto r0 = al_head(recs);
  const auto kind = al_nth(int64_t{0}, r0);
  const auto nf = xa_list_len(al_nth(int64_t{1}, r0));
  const auto tags = [&]() -> AlVal {
    if (al_eq(kind, al_sym("vec"))) {
      return xa_air_ipa_fix_tags(
        xa_air_ipa_map_const(xa_air_ipa_field_ops(recs, int64_t{0}, nullptr), ctx, nullptr),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto fcls = xa_air_ipa_fields_cls(
    recs,
    kind,
    int64_t{0},
    nf,
    al_nth(int64_t{2}, r0),
    tags,
    ctx,
    nullptr
  );
  const auto dtags = al_if(al_truthy(xa_air_ipa_has_mix_p(fcls)), [&]() { return xa_air_ipa_distinct(tags, nullptr); }, [&]() { return nullptr; });
  const auto sp = al_list(al_sym("agg"), kind, nf, fcls, al_nth(int64_t{3}, r0), dtags);
  if ((xa_list_len(dtags) > int64_t{4}) || (!al_truthy(xa_air_ipa_lanes_ok_p(sp)))) {
    return nullptr;
  } else {
    return sp;
  }
}

/// Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box.
[[nodiscard]] AlVal xa_air_ipa_mv_cls(auto sites, int64_t j, int64_t n, auto ctx, auto acc) {
  if (j >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_mv_cls(
      sites,
      al_fx_add(j, int64_t{1}),
      n,
      ctx,
      al_cons((al_truthy(xa_air_ipa_sites_fresh_p(sites, j, ctx)) ? al_sym("f64") : al_sym("val")), acc)
    );
  }
}

/// True when slot `j` of every site of `sites` is a fresh `f64` box.
[[nodiscard]] AlVal xa_air_ipa_sites_fresh_p(auto sites, int64_t j, auto ctx) {
  if (al_is_null(sites)) {
    return true;
  } else if (!(al_eq(xa_air_ipa_f64_class(al_nth(j, al_nth(int64_t{1}, al_head(sites))), ctx), al_sym("fresh")))) {
    return nullptr;
  } else {
    return xa_air_ipa_sites_fresh_p(al_tail(sites), j, ctx);
  }
}

/// True when every site of `sites` supplies exactly `n` operands.
[[nodiscard]] AlVal xa_air_ipa_sites_arity_p(auto sites, int64_t n) {
  if (al_is_null(sites)) {
    return true;
  } else if (!(xa_list_len(al_nth(int64_t{1}, al_head(sites))) == n)) {
    return nullptr;
  } else {
    return xa_air_ipa_sites_arity_p(al_tail(sites), n);
  }
}

/// Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
/// returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
[[nodiscard]] AlVal xa_air_ipa_sites_spec(auto sites, int64_t n, auto fn, auto use_cnt, auto ctx) {
  if (!(al_truthy(xa_air_ipa_sites_arity_p(sites, n)))) {
    return nullptr;
  } else {
    const auto recs = al_if((n == int64_t{1}), [&]() { return xa_air_ipa_site_recs(sites, fn, use_cnt, nullptr, nullptr); }, [&]() { return nullptr; });
    if (al_is_pair(recs)) {
      return xa_air_ipa_agg_spec(recs, ctx);
    } else {
      const auto cls = xa_air_ipa_mv_cls(sites, int64_t{0}, n, ctx, nullptr);
      const auto sp = al_list(al_sym("mv"), cls);
      if (al_truthy(xa_air_v_in_list_p(al_sym("f64"), cls)) && al_truthy(xa_air_ipa_lanes_ok_p(sp))) {
        return sp;
      } else {
        return nullptr;
      }
    }
  }
}

/// Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
/// do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
/// path in an unsupported terminator.
[[nodiscard]] AlVal xa_air_ipa_ret_local(auto fn, auto dk) {
  const auto rets = xa_air_fn_rets(fn);
  if (al_is_null(rets) ||
    (!al_truthy(xa_air_ipa_all_val_p(rets))) ||
    (xa_list_len(rets) > int64_t{4}) ||
    (!(al_truthy(xa_air_ipa_callee_ok_p(fn, int64_t{600}))))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto n = xa_list_len(rets);
    const auto inc = xa_air_ipa_inc_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto rc = xa_air_ipa_rj_cands(blocks, int64_t{0}, nb, n, inc, AlMap{});
    const auto joins = xa_air_ipa_rj_keep(al_map_keys(rc), rc, al_fx_add(al_len(rc), int64_t{1}), AlMap{});
    const auto sf = xa_air_ipa_ret_sites(blocks, int64_t{0}, nb, joins, nullptr, nullptr);
    if (al_is_null(sf) ||
      (al_is_null(al_nth(int64_t{0}, sf)) && al_is_null(al_nth(int64_t{1}, sf)))) {
      return nullptr;
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto use_cnt = xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto ctx = al_list(
        vt,
        blocks,
        xa_air_ipa_inc1(al_map_keys(inc), inc, xa_air_blk_name(al_at_c<0>(blocks)), AlMap{}),
        dk,
        use_cnt
      );
      const auto sp = al_if(al_is_null(al_nth(int64_t{0}, sf)), [&]() { return nullptr; }, [&]() { return xa_air_ipa_sites_spec(al_nth(int64_t{0}, sf), n, fn, use_cnt, ctx); });
      return al_list(al_nth(int64_t{0}, sf), al_nth(int64_t{1}, sf), joins, sp, ctx, use_cnt);
    }
  }
}

/// True when every type of `tys` is `val`.
[[nodiscard]] AlVal xa_air_ipa_all_val_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (!(al_equal(al_str(al_head(tys)), "val"))) {
    return nullptr;
  } else {
    return xa_air_ipa_all_val_p(al_tail(tys));
  }
}

/// Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
/// target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
[[nodiscard]] AlVal xa_air_ipa_fn_spec(auto nm, auto lc, auto specs, auto fm, auto lcs) {
  const auto fw = xa_air_ipa_fwd_spec(al_nth(int64_t{1}, lc), nm, specs, fm, lcs, nullptr);
  const auto own = al_nth(int64_t{3}, lc);
  if (al_eq(fw, al_sym("none"))) {
    return al_sym("none");
  } else if (al_eq(fw, al_sym("pending"))) {
    return al_sym("pending");
  } else if (al_is_null(fw)) {
    if (al_is_null(own)) {
      return al_sym("none");
    } else {
      return own;
    }
  } else if (al_is_null(al_nth(int64_t{0}, lc))) {
    return fw;
  } else if (al_equal(own, fw)) {
    return fw;
  } else {
    return al_sym("none");
  }
}

/// Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
/// 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
[[nodiscard]] AlVal xa_air_ipa_fwd_spec(auto fwds, auto nm, auto specs, auto fm, auto lcs, auto acc) {
  if (al_is_null(fwds)) {
    return acc;
  } else {
    const auto g = al_nth(int64_t{1}, al_head(fwds));
    const auto gs = al_get(specs, g);
    const auto gfn = al_get(fm, g);
    if (al_equal(g, nm)) {
      return xa_air_ipa_fwd_spec(al_tail(fwds), nm, specs, fm, lcs, acc);
    } else if (al_is_null(gfn) ||
      al_is_null(al_get(lcs, g)) ||
      al_eq(gs, al_sym("none")) ||
      (!(al_equal(xa_air_fn_rets(gfn), xa_air_fn_rets(al_get(fm, nm))))) ||
      (!(al_truthy(xa_air_opt_h_inline_args_match_p(
        al_nth(int64_t{2}, al_head(fwds)),
        xa_air_fn_params(gfn),
        xa_air_fn_valtbl(al_get(fm, nm))
      ))))) {
      return al_sym("none");
    } else if (al_is_null(gs) || al_eq(gs, al_sym("pending"))) {
      return al_sym("pending");
    } else if ((!al_is_null(acc)) && (!(al_equal(acc, gs)))) {
      return al_sym("none");
    } else {
      return xa_air_ipa_fwd_spec(al_tail(fwds), nm, specs, fm, lcs, gs);
    }
  }
}

/// Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites).
[[nodiscard]] AlVal xa_air_ipa_called_names(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto fn = al_head(fs);
    return xa_air_ipa_called_names(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_truthy(xa_air_ipa_loop_opt_p(fn))) {
          return xa_air_ipa_called_blks(
            xa_air_fn_blocks(fn),
            int64_t{0},
            al_len(xa_air_fn_blocks(fn)),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds the direct `call` callees of `blocks` from `b` to the set `acc`.
[[nodiscard]] AlVal xa_air_ipa_called_blks(auto blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_ipa_called_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_ipa_called_insts(insts, int64_t{0}, al_len(insts), acc)
    );
  }
}

/// Adds the direct `call` callees of `insts` from `i` to the set `acc`.
[[nodiscard]] AlVal xa_air_ipa_called_insts(auto insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    return xa_air_ipa_called_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_equal(al_str(xa_air_inst_op(ins)), "call") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
          return al_put(acc, al_str(xa_air_v_op_arg1(al_head(args))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
/// (absent when ineligible). `seen` bounds the walk.
[[nodiscard]] AlVal xa_air_ipa_ret_locals(auto work, auto fm, auto dk, auto seen, auto acc) {
  if (al_is_null(work)) {
    return acc;
  } else if (al_has(seen, al_head(work))) {
    return xa_air_ipa_ret_locals(al_tail(work), fm, dk, seen, acc);
  } else {
    const auto nm = al_head(work);
    const auto fn = al_get(fm, nm);
    const auto lc = al_if(al_is_null(fn), [&]() { return nullptr; }, [&]() { return xa_air_ipa_ret_local(fn, dk); });
    return xa_air_ipa_ret_locals(
      al_if(al_is_null(lc), [&]() { return al_tail(work); }, [&]() { return xa_air_ipa_fwd_names(al_nth(int64_t{1}, lc), al_tail(work)); }),
      fm,
      dk,
      al_put(seen, nm, true),
      al_if(al_is_null(lc), [&]() { return acc; }, [&]() { return al_put(acc, nm, lc); })
    );
  }
}

/// Pushes the forwarding target names of `fwds` onto `work`.
[[nodiscard]] AlVal xa_air_ipa_fwd_names(auto fwds, auto work) {
  if (al_is_null(fwds)) {
    return work;
  } else {
    return xa_air_ipa_fwd_names(al_tail(fwds), al_cons(al_nth(int64_t{1}, al_head(fwds)), work));
  }
}

/// One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`.
[[nodiscard]] AlVal xa_air_ipa_spec_round(auto ks, auto lcs, auto specs, auto fm, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(specs, chg);
  } else {
    const auto nm = al_head(ks);
    const auto cur = al_get(specs, nm);
    if ((!al_is_null(cur)) && (!(al_eq(cur, al_sym("pending"))))) {
      return xa_air_ipa_spec_round(al_tail(ks), lcs, specs, fm, chg);
    } else {
      const auto sp = xa_air_ipa_fn_spec(nm, al_get(lcs, nm), specs, fm, lcs);
      return xa_air_ipa_spec_round(
        al_tail(ks),
        lcs,
        al_put(specs, nm, sp),
        fm,
        al_or(chg, [&]() -> AlVal { return (!(al_equal(sp, cur))); })
      );
    }
  }
}

/// Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none.
[[nodiscard]] AlVal xa_air_ipa_spec_fix(auto ks, auto lcs, auto specs, auto fm, int64_t fuel) {
  const auto r = xa_air_ipa_spec_round(ks, lcs, specs, fm, nullptr);
  if (al_truthy(al_tail(r)) && (fuel > int64_t{0})) {
    return xa_air_ipa_spec_fix(ks, lcs, al_head(r), fm, al_fx_sub(fuel, int64_t{1}));
  } else {
    return xa_air_ipa_spec_settle(ks, al_head(r));
  }
}

/// Replaces every 'pending spec of `ks` by 'none.
[[nodiscard]] AlVal xa_air_ipa_spec_settle(auto ks, auto specs) {
  if (al_is_null(ks)) {
    return specs;
  } else if (al_eq(al_get(specs, al_head(ks)), al_sym("pending"))) {
    return xa_air_ipa_spec_settle(al_tail(ks), al_put(specs, al_head(ks), al_sym("none")));
  } else {
    return xa_air_ipa_spec_settle(al_tail(ks), specs);
  }
}

/// Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`.
[[nodiscard]] AlVal xa_air_ipa_fresh(auto base, auto vt, auto taken) {
  const auto nm = xa_air_opt_licm_fresh(base, "", int64_t{0}, vt, taken);
  return al_cons(nm, al_put(taken, nm, true));
}

/// Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`.
[[nodiscard]] AlVal xa_air_ipa_unbox_lane(auto op, auto src, auto vt, auto taken, auto acc) {
  const auto fr = xa_air_ipa_fresh("ipa_u", vt, taken);
  return al_list(
    al_list(al_sym("var"), al_head(fr)),
    al_cons(xa_air_mk_inst(
      al_list(al_list(al_head(fr), "f64")),
      "h.f64.unbox",
      al_list(op),
      nullptr,
      src,
      nullptr
    ), acc),
    al_tail(fr)
  );
}

/// Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
/// taken)`.
[[nodiscard]] AlVal xa_air_ipa_zero_lane(auto src, auto vt, auto taken, auto acc) {
  const auto fr = xa_air_ipa_fresh("ipa_z", vt, taken);
  return al_list(
    al_list(al_sym("var"), al_head(fr)),
    al_cons(xa_air_mk_inst(
      al_list(al_list(al_head(fr), "f64")),
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      src,
      nullptr
    ), acc),
    al_tail(fr)
  );
}

/// Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`.
[[nodiscard]] AlVal xa_air_ipa_mv_lanes(auto cls, auto ops, auto src, auto vt, auto taken, auto lanes, auto acc) {
  if (al_is_null(cls)) {
    return al_list(lanes, acc, taken);
  } else if (al_eq(al_head(cls), al_sym("f64"))) {
    const auto u = xa_air_ipa_unbox_lane(al_head(ops), src, vt, taken, acc);
    return xa_air_ipa_mv_lanes(
      al_tail(cls),
      al_tail(ops),
      src,
      vt,
      al_nth(int64_t{2}, u),
      al_cons(al_nth(int64_t{0}, u), lanes),
      al_nth(int64_t{1}, u)
    );
  } else {
    return xa_air_ipa_mv_lanes(
      al_tail(cls),
      al_tail(ops),
      src,
      vt,
      taken,
      al_cons(al_head(ops), lanes),
      acc
    );
  }
}

/// Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
/// operand's lane). Returns `(lanes-rev insts-rev taken)`.
[[nodiscard]] AlVal xa_air_ipa_agg_lanes(auto fcls, auto fops, auto ctx, auto src, auto vt, auto taken, auto lanes, auto acc) {
  if (al_is_null(fcls)) {
    return al_list(lanes, acc, taken);
  } else {
    const auto c = al_head(al_head(fcls));
    const auto o = al_head(fops);
    if (al_eq(c, al_sym("const"))) {
      return xa_air_ipa_agg_lanes(al_tail(fcls), al_tail(fops), ctx, src, vt, taken, lanes, acc);
    } else if (al_eq(c, al_sym("f64"))) {
      const auto u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc);
      return xa_air_ipa_agg_lanes(
        al_tail(fcls),
        al_tail(fops),
        ctx,
        src,
        vt,
        al_nth(int64_t{2}, u),
        al_cons(al_nth(int64_t{0}, u), lanes),
        al_nth(int64_t{1}, u)
      );
    } else if (al_eq(c, al_sym("mix"))) {
      if (!(al_truthy(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(o, ctx))))) {
        const auto z = xa_air_ipa_zero_lane(src, vt, taken, acc);
        return xa_air_ipa_agg_lanes(
          al_tail(fcls),
          al_tail(fops),
          ctx,
          src,
          vt,
          al_nth(int64_t{2}, z),
          al_cons(al_nth(int64_t{0}, z), al_cons(o, lanes)),
          al_nth(int64_t{1}, z)
        );
      } else {
        const auto u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc);
        return xa_air_ipa_agg_lanes(
          al_tail(fcls),
          al_tail(fops),
          ctx,
          src,
          vt,
          al_nth(int64_t{2}, u),
          al_cons(al_nth(int64_t{0}, u), al_cons(al_list(al_sym("imm-nil")), lanes)),
          al_nth(int64_t{1}, u)
        );
      }
    } else {
      return xa_air_ipa_agg_lanes(
        al_tail(fcls),
        al_tail(fops),
        ctx,
        src,
        vt,
        taken,
        al_cons(o, lanes),
        acc
      );
    }
  }
}

/// Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
/// terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
[[nodiscard]] AlVal xa_air_ipa_clone_site(auto blk, int64_t b, auto ops, auto sp, auto lc, auto fn, auto taken) {
  const auto vt = xa_air_fn_valtbl(fn);
  const auto term = xa_air_blk_term(blk);
  const auto src = xa_air_term_src(term);
  const auto agg_p = al_eq(al_head(sp), al_sym("agg"));
  const auto rec = al_if(al_truthy(agg_p), [&]() { return xa_air_ipa_site_rec(al_head(ops), b, fn, al_nth(int64_t{5}, lc)); }, [&]() { return nullptr; });
  const auto lr = [&]() -> AlVal {
    if (al_truthy(agg_p)) {
      return xa_air_ipa_agg_lanes(
        al_nth(int64_t{3}, sp),
        al_nth(int64_t{1}, rec),
        al_nth(int64_t{4}, lc),
        src,
        vt,
        taken,
        nullptr,
        nullptr
      );
    } else {
      return xa_air_ipa_mv_lanes(al_nth(int64_t{1}, sp), ops, src, vt, taken, nullptr, nullptr);
    }
  }();
  const auto insts = xa_air_blk_insts(blk);
  const auto kept = [&]() -> AlVal {
    if (al_truthy(agg_p)) {
      return xa_air_ipa_drop_inst_idxs(
        insts,
        int64_t{0},
        al_len(insts),
        al_nth(int64_t{5}, rec),
        nullptr
      );
    } else {
      return insts;
    }
  }();
  const auto ninsts = xa_air_list_to_vec(
    xa_append_fast(
      xa_air_opt_licm_vec_to_list(kept, al_fx_sub(al_len(kept), int64_t{1}), nullptr),
      al_reverse(al_nth(int64_t{1}, lr))
    )
  );
  const auto lanes = al_reverse(al_nth(int64_t{0}, lr));
  const auto targs = xa_air_term_args(term);
  const auto nterm = [&]() -> AlVal {
    if (al_equal(al_str(xa_air_term_op(term)), "ret")) {
      return xa_air_mk_term("ret", lanes, src, nullptr);
    } else {
      return xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), xa_air_v_op_arg1(al_head(targs)), lanes)),
        src,
        nullptr
      );
    }
  }();
  return al_cons(xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    ninsts,
    nterm,
    xa_air_blk_attrs(blk)
  ), al_nth(int64_t{2}, lr));
}

/// Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`.
[[nodiscard]] AlVal xa_air_ipa_join_params(auto tys, auto vt, auto taken, auto ps, auto vs) {
  if (al_is_null(tys)) {
    return al_list(al_reverse(ps), al_reverse(vs), taken);
  } else {
    const auto fr = xa_air_ipa_fresh("ipa_j", vt, taken);
    return xa_air_ipa_join_params(
      al_tail(tys),
      vt,
      al_tail(fr),
      al_cons(al_list(al_head(fr), al_head(tys)), ps),
      al_cons(al_list(al_sym("var"), al_head(fr)), vs)
    );
  }
}

/// Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`.
[[nodiscard]] AlVal xa_air_ipa_clone_join(auto blk, auto role, auto tys, auto vt, auto taken) {
  const auto jp = xa_air_ipa_join_params(tys, vt, taken, nullptr, nullptr);
  const auto src = xa_air_term_src(xa_air_blk_term(blk));
  const auto nterm = [&]() -> AlVal {
    if (al_eq(role, true)) {
      return xa_air_mk_term("ret", al_nth(int64_t{1}, jp), src, nullptr);
    } else {
      return xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), role, al_nth(int64_t{1}, jp))),
        src,
        nullptr
      );
    }
  }();
  return al_cons(xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    al_nth(int64_t{0}, jp),
    xa_air_blk_insts(blk),
    nterm,
    xa_air_blk_attrs(blk)
  ), al_nth(int64_t{2}, jp));
}

/// Map of the blocks of `xs` (`(b ...)` records) by block index.
[[nodiscard]] AlVal xa_air_ipa_by_blk(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_ipa_by_blk(
      al_tail(xs),
      al_put(acc, al_nth(int64_t{0}, al_head(xs)), al_head(xs))
    );
  }
}

/// Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
/// (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
[[nodiscard]] AlVal xa_air_ipa_clone_blks(auto blocks, int64_t b, int64_t nb, auto fn, auto sp, auto lc, auto sm, auto fwm, auto names, auto tys, auto taken, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto site = al_get(sm, b);
    const auto fwd = al_get(fwm, b);
    const auto role = al_get(al_nth(int64_t{2}, lc), xa_air_blk_name(blk));
    const auto r = [&]() -> AlVal {
      if (!al_is_null(site)) {
        return xa_air_ipa_clone_site(blk, b, al_nth(int64_t{1}, site), sp, lc, fn, taken);
      } else if (!al_is_null(role)) {
        return xa_air_ipa_clone_join(blk, role, tys, xa_air_fn_valtbl(fn), taken);
      } else if (!al_is_null(fwd)) {
        const auto t0 = xa_air_blk_term(blk);
        return al_cons(xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_mk_term(
            "tailcall",
            al_cons(al_list(al_sym("imm-sym"), al_get(names, al_nth(int64_t{1}, fwd))), al_nth(int64_t{2}, fwd)),
            xa_air_term_src(t0),
            nullptr
          ),
          xa_air_blk_attrs(blk)
        ), taken);
      } else {
        return al_cons(blk, taken);
      }
    }();
    return xa_air_ipa_clone_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fn,
      sp,
      lc,
      sm,
      fwm,
      names,
      tys,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
/// target the clones named in `names` (original name -> clone name).
[[nodiscard]] AlVal xa_air_ipa_ret_clone(auto fn, auto new_name, auto sp, auto lc, auto names, auto caller_attrs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto tys = xa_air_ipa_spec_rets(sp);
  const auto nblks = xa_air_ipa_clone_blks(
    blocks,
    int64_t{0},
    al_len(blocks),
    fn,
    sp,
    lc,
    xa_air_ipa_by_blk(al_nth(int64_t{0}, lc), AlMap{}),
    xa_air_ipa_by_blk(al_nth(int64_t{1}, lc), AlMap{}),
    names,
    tys,
    AlMap{},
    nullptr
  );
  const auto nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(fn), caller_attrs, xa_air_ipa_origin_name(fn));
  return xa_air_opt_rebuild_fn(
    xa_air_mk_fn(
      new_name,
      xa_air_fn_params(fn),
      tys,
      al_if(al_truthy(xa_air_ipa_spec_unbox_p(sp)), [&]() { return (xa_air_fn_effects(fn) | xa_air_eff_bit("trap")); }, [&]() { return xa_air_fn_effects(fn); }),
      xa_air_fn_caps(fn),
      nblks,
      AlMap{},
      nullptr,
      AlMap{},
      nattrs
    ),
    nblks
  );
}

/// True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
/// effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
[[nodiscard]] AlVal xa_air_ipa_spec_unbox_p(auto sp) {
  if (al_eq(al_head(sp), al_sym("mv"))) {
    return (!(al_is_null(xa_air_ipa_memq_sym(al_sym("f64"), al_nth(int64_t{1}, sp)))));
  } else {
    return xa_air_ipa_fcls_unbox_p(al_nth(int64_t{3}, sp));
  }
}

/// True when a field class of `fcls` is `f64` or `mix`.
[[nodiscard]] AlVal xa_air_ipa_fcls_unbox_p(auto fcls) {
  if (al_is_null(fcls)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(fcls)), al_sym("f64")) ||
    al_eq(al_head(al_head(fcls)), al_sym("mix"))) {
    return true;
  } else {
    return xa_air_ipa_fcls_unbox_p(al_tail(fcls));
  }
}

/// Tail of `xs` starting at the symbol `x`, or nil.
[[nodiscard]] AlVal xa_air_ipa_memq_sym(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(xs), x)) {
    return xs;
  } else {
    return xa_air_ipa_memq_sym(x, al_tail(xs));
  }
}

/// Drops instruction indices in `dels` from `insts`.
[[nodiscard]] AlVal xa_air_ipa_drop_inst_idxs(auto insts, int64_t i, int64_t n, auto dels, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ipa_drop_inst_idxs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dels,
      al_if(al_has(dels, i), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(insts, i), acc); })
    );
  }
}

/// Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order.
[[nodiscard]] AlVal xa_air_ipa_clone_closure(auto work, auto lcs, auto rc, auto seen, auto acc) {
  if (al_is_null(work)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(work)) || al_has(rc, al_head(work))) {
    return xa_air_ipa_clone_closure(al_tail(work), lcs, rc, seen, acc);
  } else {
    const auto lc = al_get(lcs, al_head(work));
    return xa_air_ipa_clone_closure(
      xa_air_ipa_fwd_names(al_nth(int64_t{1}, lc), al_tail(work)),
      lcs,
      rc,
      al_put(seen, al_head(work), true),
      al_cons(al_head(work), acc)
    );
  }
}

/// Total instruction count of the functions named by `ns`.
[[nodiscard]] AlVal xa_air_ipa_names_insts(auto ns, auto fm, int64_t acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto blks = xa_air_fn_blocks(al_get(fm, al_head(ns)));
    return xa_air_ipa_names_insts(
      al_tail(ns),
      fm,
      al_fx_add(acc, xa_air_opt_h_inline_count_insts_blks(blks, int64_t{0}, al_len(blks), int64_t{0}))
    );
  }
}

/// Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`.
[[nodiscard]] AlVal xa_air_ipa_alloc_names(auto ns, auto fm, auto names, int64_t id) {
  if (al_is_null(ns)) {
    return al_cons(names, id);
  } else {
    const auto fr = xa_air_ipa_fresh_name("ret", id, fm);
    return xa_air_ipa_alloc_names(
      al_tail(ns),
      al_put(fm, al_head(fr), true),
      al_put(names, al_head(ns), al_head(fr)),
      al_tail(fr)
    );
  }
}

/// Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`.
[[nodiscard]] AlVal xa_air_ipa_build_clones(auto ns, auto st, auto names, auto caller_attrs, auto fm, auto new_fns) {
  if (al_is_null(ns)) {
    return al_cons(fm, new_fns);
  } else {
    const auto nm = al_head(ns);
    const auto cf = xa_air_ipa_ret_clone(
      al_get(al_nth(int64_t{0}, st), nm),
      al_get(names, nm),
      al_get(al_nth(int64_t{1}, st), nm),
      al_get(al_nth(int64_t{7}, st), nm),
      names,
      caller_attrs
    );
    return xa_air_ipa_build_clones(
      al_tail(ns),
      st,
      names,
      caller_attrs,
      al_put(fm, xa_air_fn_name(cf), cf),
      al_cons(cf, new_fns)
    );
  }
}

/// Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
/// `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
/// Returns `(clone-name . st2)` or nil.
[[nodiscard]] AlVal xa_air_ipa_get_ret_spec(auto hname, auto caller_attrs, auto st) {
  const auto hit = al_get(al_nth(int64_t{2}, st), hname);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto ns = xa_air_ipa_clone_closure(
      al_list(hname),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{2}, st),
      AlMap{},
      nullptr
    );
    const auto ni = xa_air_ipa_names_insts(ns, al_nth(int64_t{0}, st), int64_t{0});
    if ((al_fx_add(al_nth(int64_t{3}, st), xa_list_len(ns)) > int64_t{64}) ||
      (al_fx_add(al_nth(int64_t{4}, st), ni) > int64_t{24000})) {
      return nullptr;
    } else {
      const auto an = xa_air_ipa_alloc_names(
        ns,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{2}, st),
        al_nth(int64_t{5}, st)
      );
      const auto bc = xa_air_ipa_build_clones(
        ns,
        st,
        al_head(an),
        caller_attrs,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{6}, st)
      );
      return al_cons(al_get(al_head(an), hname), al_list(
        al_head(bc),
        al_nth(int64_t{1}, st),
        al_head(an),
        al_fx_add(al_nth(int64_t{3}, st), xa_list_len(ns)),
        al_fx_add(al_nth(int64_t{4}, st), ni),
        al_tail(an),
        al_tail(bc),
        al_nth(int64_t{7}, st)
      ));
    }
  }
}

/// True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`).
[[nodiscard]] AlVal xa_air_ipa_var_escapes_insts_p(auto insts, int64_t i, int64_t n, auto vset) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if ((al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "call.rt") ||
        al_equal(op, "call.clo") ||
        al_equal(op, "h.mv.call") ||
        al_equal(op, "h.eq")) &&
      al_truthy(xa_air_ipa_ops_ref_p(xa_air_inst_args(ins), vset))) {
      return true;
    } else {
      return xa_air_ipa_var_escapes_insts_p(insts, al_fx_add(i, int64_t{1}), n, vset);
    }
  }
}

/// True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`).
[[nodiscard]] AlVal xa_air_ipa_var_escapes_p(auto blocks, int64_t b, int64_t nb, auto vset) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if ((!al_truthy(cold_p)) &&
      (al_truthy(xa_air_ipa_var_escapes_insts_p(insts, int64_t{0}, al_len(insts), vset)) ||
        ((al_equal(top, "ret") ||
            al_equal(top, "tailcall") ||
            al_equal(top, "tailcall.u") ||
            al_equal(top, "tailcall.clo")) &&
          al_truthy(xa_air_ipa_ops_ref_p(xa_air_term_args(term), vset))))) {
      return true;
    } else {
      return xa_air_ipa_var_escapes_p(blocks, al_fx_add(b, int64_t{1}), nb, vset);
    }
  }
}

/// Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`.
[[nodiscard]] AlVal xa_air_ipa_fresh_dsts(auto ftys, auto used, int64_t cnt, auto dsts, auto vars) {
  if (al_is_null(ftys)) {
    return al_list(al_reverse(dsts), al_reverse(vars), used, cnt);
  } else {
    const auto fr = xa_air_opt_fresh_var("ipa_f", cnt, used);
    const auto nm = al_head(fr);
    const auto ncnt = al_tail(fr);
    return xa_air_ipa_fresh_dsts(
      al_tail(ftys),
      al_put(used, nm, true),
      ncnt,
      al_cons(al_list(nm, al_head(ftys)), dsts),
      al_cons(al_list(al_sym("var"), nm), vars)
    );
  }
}

/// Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
/// Returns `(elem lanes-rest insts-rev used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_recon_elem(auto c, auto lanes, auto src, auto used, int64_t cnt, auto acc) {
  const auto k = al_head(c);
  if (al_eq(k, al_sym("const"))) {
    const auto fr = xa_air_opt_fresh_var("ipa_s", cnt, used);
    return al_list(
      al_list(al_sym("var"), al_head(fr)),
      lanes,
      al_cons(xa_air_mk_inst(
        al_list(al_list(al_head(fr), "val")),
        "h.const",
        al_list(al_nth(int64_t{1}, c)),
        nullptr,
        src,
        nullptr
      ), acc),
      al_put(used, al_head(fr), true),
      al_tail(fr)
    );
  } else if (al_eq(k, al_sym("f64"))) {
    const auto fr = xa_air_opt_fresh_var("ipa_b", cnt, used);
    return al_list(
      al_list(al_sym("var"), al_head(fr)),
      al_tail(lanes),
      al_cons(xa_air_mk_inst(
        al_list(al_list(al_head(fr), "val")),
        "h.f64.box",
        al_list(al_head(lanes)),
        al_list(al_list("kind", "f64")),
        src,
        nullptr
      ), acc),
      al_put(used, al_head(fr), true),
      al_tail(fr)
    );
  } else {
    return al_list(al_head(lanes), al_tail(lanes), acc, used, cnt);
  }
}

/// Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
/// nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_recon_elems(auto fcls, auto lanes, auto tag, auto src, auto used, int64_t cnt, auto elems, auto acc) {
  if (al_is_null(fcls)) {
    return al_list(al_reverse(elems), acc, used, cnt);
  } else {
    const auto c = al_head(fcls);
    const auto mix_p = al_eq(al_head(c), al_sym("mix"));
    const auto r = [&]() -> AlVal {
      if (!al_truthy(mix_p)) {
        return xa_air_ipa_recon_elem(c, lanes, src, used, cnt, acc);
      } else if (al_truthy(xa_air_v_in_list_p(tag, al_nth(int64_t{1}, c)))) {
        return xa_air_ipa_recon_elem(al_list(al_sym("f64")), al_tail(lanes), src, used, cnt, acc);
      } else {
        return al_list(al_head(lanes), al_tail(al_tail(lanes)), acc, used, cnt);
      }
    }();
    return xa_air_ipa_recon_elems(
      al_tail(fcls),
      al_nth(int64_t{1}, r),
      tag,
      src,
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_cons(al_nth(int64_t{0}, r), elems),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`.
[[nodiscard]] AlVal xa_air_ipa_emit_raw_stores(auto fvars, auto pvar, int64_t k, auto fty, auto src, auto acc) {
  if (al_is_null(fvars)) {
    return acc;
  } else {
    return xa_air_ipa_emit_raw_stores(
      al_tail(fvars),
      pvar,
      al_fx_add(k, int64_t{1}),
      fty,
      src,
      al_cons(xa_air_mk_inst(
        nullptr,
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), fty),
          pvar,
          al_list(al_sym("imm-i"), al_fx_add(int64_t{16}, al_fx_mul(k, int64_t{8}))),
          al_head(fvars)
        ),
        nullptr,
        src,
        nullptr
      ), acc)
    );
  }
}

/// Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
/// `(insts-rev used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_recon_rec(auto sp, auto r_dst, auto elems, auto src, auto used, int64_t cnt, auto acc) {
  const auto kind = al_nth(int64_t{1}, sp);
  if (al_eq(kind, al_sym("pair"))) {
    return al_list(
      al_cons(xa_air_mk_inst(al_list(r_dst), "h.cons", elems, nullptr, src, nullptr), acc),
      used,
      cnt
    );
  } else if (al_eq(kind, al_sym("vec"))) {
    return al_list(
      al_cons(xa_air_mk_inst(al_list(r_dst), "h.vec.new", elems, nullptr, src, nullptr), acc),
      used,
      cnt
    );
  } else {
    const auto ri = al_nth(int64_t{4}, sp);
    const auto f1 = xa_air_opt_fresh_var("ipa_s", cnt, used);
    const auto u1 = al_put(used, al_head(f1), true);
    const auto f2 = xa_air_opt_fresh_var("ipa_p", al_tail(f1), u1);
    const auto pvar = al_list(al_sym("var"), al_head(f2));
    const auto fty = (al_eq(al_head(al_head(al_nth(int64_t{3}, sp))), al_sym("i64")) ? "i64" : "f64");
    const auto cins = xa_air_mk_inst(
      al_list(al_list(al_head(f1), "val")),
      "h.const",
      al_list(al_list(al_sym("imm-sym"), al_nth(int64_t{2}, ri))),
      nullptr,
      src,
      nullptr
    );
    const auto ains = xa_air_mk_inst(
      al_list(al_list(al_head(f2), "ptr")),
      "l.alloc",
      al_list(
        al_list(al_sym("imm-i"), al_nth(int64_t{0}, ri)),
        al_list(al_sym("imm-i"), al_nth(int64_t{1}, ri))
      ),
      nullptr,
      src,
      nullptr
    );
    const auto s0 = xa_air_mk_inst(
      nullptr,
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        pvar,
        al_list(al_sym("imm-i"), int64_t{8}),
        al_list(al_sym("var"), al_head(f1))
      ),
      nullptr,
      src,
      nullptr
    );
    const auto acc1 = xa_air_ipa_emit_raw_stores(
      elems,
      pvar,
      int64_t{0},
      fty,
      src,
      al_cons(s0, al_cons(ains, al_cons(cins, acc)))
    );
    return al_list(
      al_cons(xa_air_mk_inst(
        al_list(r_dst),
        "l.tag",
        al_list(pvar, al_list(al_sym("imm-i"), int64_t{5})),
        nullptr,
        src,
        nullptr
      ), acc1),
      al_put(u1, al_head(f2), true),
      al_tail(f2)
    );
  }
}

/// Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
/// of those slots. Returns `(dsts insts-rev used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_mv_dsts(auto cls, auto dsts, auto src, auto used, int64_t cnt, auto nd, auto acc) {
  if (al_is_null(cls)) {
    return al_list(al_reverse(nd), acc, used, cnt);
  } else if (al_eq(al_head(cls), al_sym("f64"))) {
    const auto fr = xa_air_opt_fresh_var("ipa_f", cnt, used);
    return xa_air_ipa_mv_dsts(
      al_tail(cls),
      al_tail(dsts),
      src,
      al_put(used, al_head(fr), true),
      al_tail(fr),
      al_cons(al_list(al_head(fr), "f64"), nd),
      al_cons(xa_air_mk_inst(
        al_list(al_list(xa_air_v_dst_name(al_head(dsts)), "val")),
        "h.f64.box",
        al_list(al_list(al_sym("var"), al_head(fr))),
        al_list(al_list("kind", "f64")),
        src,
        nullptr
      ), acc)
    );
  } else {
    return xa_air_ipa_mv_dsts(
      al_tail(cls),
      al_tail(dsts),
      src,
      used,
      cnt,
      al_cons(al_head(dsts), nd),
      acc
    );
  }
}

/// Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
/// than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
[[nodiscard]] AlVal xa_air_ipa_site_spec(auto ins, auto caller, auto vt, auto ccaps, auto st) {
  const auto args = xa_air_inst_args(ins);
  const auto hname = [&]() -> AlVal {
    if (al_equal(al_str(xa_air_inst_op(ins)), "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      return al_str(xa_air_v_op_arg1(al_head(args)));
    } else {
      return nullptr;
    }
  }();
  const auto sp = al_if((al_is_null(hname) || al_equal(hname, xa_air_fn_name(caller))), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, st), hname); });
  const auto hfn = al_if(((!al_is_pair(sp)) || al_eq(sp, al_sym("none")) || al_eq(sp, al_sym("pending"))), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{0}, st), hname); });
  if ((!al_is_null(hfn)) &&
    al_truthy(xa_air_ipa_call_ok_p(ins, vt)) &&
    al_truthy(xa_air_cap_allowed_p(
      [&]() -> AlVal {
        const auto c = xa_air_fn_caps(hfn);
        if (al_is_int(c)) {
          return c;
        } else {
          return int64_t{0};
        }
      }(),
      ccaps
    )) &&
    al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), xa_air_fn_params(hfn), vt)) &&
    al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hfn)))) {
    return al_list(hname, sp);
  } else {
    return nullptr;
  }
}

/// Block under construction `(name params attrs insts-rev)` with `ins` appended.
[[nodiscard]] AlVal xa_air_ipa_rc_push(auto cur, auto ins) {
  return al_list(
    al_nth(int64_t{0}, cur),
    al_nth(int64_t{1}, cur),
    al_nth(int64_t{2}, cur),
    al_cons(ins, al_nth(int64_t{3}, cur))
  );
}

/// Block under construction with the reversed instructions `insts-rev` appended.
[[nodiscard]] AlVal xa_air_ipa_rc_push_all(auto cur, auto insts_rev) {
  return al_list(
    al_nth(int64_t{0}, cur),
    al_nth(int64_t{1}, cur),
    al_nth(int64_t{2}, cur),
    xa_append_fast(insts_rev, al_nth(int64_t{3}, cur))
  );
}

/// Finished block of `cur` ending in `term` (the rebuild renumbers ids).
[[nodiscard]] AlVal xa_air_ipa_rc_close(auto cur, auto term) {
  return xa_air_mk_blk(
    int64_t{0},
    al_nth(int64_t{0}, cur),
    al_nth(int64_t{1}, cur),
    xa_air_list_to_vec(al_reverse(al_nth(int64_t{3}, cur))),
    term,
    al_nth(int64_t{2}, cur)
  );
}

/// Fresh block names for `k` blocks. Returns `(names used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_fresh_blks(int64_t k, auto used, int64_t cnt, auto acc) {
  if (k <= int64_t{0}) {
    return al_list(al_reverse(acc), used, cnt);
  } else {
    const auto fr = xa_air_opt_fresh_var("ipa_rb", cnt, used);
    return xa_air_ipa_fresh_blks(
      al_fx_sub(k, int64_t{1}),
      al_put(used, al_head(fr), true),
      al_tail(fr),
      al_cons(al_head(fr), acc)
    );
  }
}

/// Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
/// to `kname` with it. Returns `(block used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_rc_arm(auto sp, auto tag, auto lanes, auto aname, auto kname, auto src, auto attrs, auto used, int64_t cnt) {
  const auto er = xa_air_ipa_recon_elems(
    al_cons(al_list(al_sym("const"), tag), al_tail(al_nth(int64_t{3}, sp))),
    al_tail(lanes),
    tag,
    src,
    used,
    cnt,
    nullptr,
    nullptr
  );
  const auto fr = xa_air_opt_fresh_var("ipa_r", al_nth(int64_t{3}, er), al_nth(int64_t{2}, er));
  const auto rr = xa_air_ipa_recon_rec(
    sp,
    al_list(al_head(fr), "val"),
    al_nth(int64_t{0}, er),
    src,
    al_put(al_nth(int64_t{2}, er), al_head(fr), true),
    al_tail(fr),
    al_nth(int64_t{1}, er)
  );
  const auto term = xa_air_mk_term(
    "jump",
    al_list(al_list(al_sym("blk-ref"), kname, al_list(al_list(al_sym("var"), al_head(fr))))),
    src,
    nullptr
  );
  return al_list(
    xa_air_ipa_rc_close(al_list(aname, nullptr, attrs, al_nth(int64_t{0}, rr)), term),
    al_nth(int64_t{1}, rr),
    al_nth(int64_t{2}, rr)
  );
}

/// Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
/// Returns `(insts-rev term used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_rc_test(auto tag, auto tag_lane, auto then, auto els, auto src, auto used, int64_t cnt, auto acc) {
  const auto f1 = xa_air_opt_fresh_var("ipa_k", cnt, used);
  const auto u1 = al_put(used, al_head(f1), true);
  const auto f2 = xa_air_opt_fresh_var("ipa_q", al_tail(f1), u1);
  return al_list(
    al_cons(xa_air_mk_inst(
      al_list(al_list(al_head(f2), "b1")),
      "h.eq",
      al_list(tag_lane, al_list(al_sym("var"), al_head(f1))),
      nullptr,
      src,
      nullptr
    ), al_cons(xa_air_mk_inst(
      al_list(al_list(al_head(f1), "val")),
      "h.const",
      al_list(tag),
      nullptr,
      src,
      nullptr
    ), acc)),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(f2)),
        al_list(al_sym("blk-ref"), then, nullptr),
        al_list(al_sym("blk-ref"), els, nullptr)
      ),
      src,
      nullptr
    ),
    al_put(u1, al_head(f2), true),
    al_tail(f2)
  );
}

/// Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
/// the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_rc_chain(auto sp, auto tags, auto anames, auto tnames, auto lanes, auto kname, auto cur, auto out, auto src, auto attrs, auto used, int64_t cnt) {
  const auto ar = xa_air_ipa_rc_arm(
    sp,
    al_head(tags),
    lanes,
    al_head(anames),
    kname,
    src,
    attrs,
    used,
    cnt
  );
  if (al_is_null(al_tail(tags))) {
    return al_list(
      al_cons(al_nth(int64_t{0}, ar), al_cons(xa_air_ipa_rc_close(
        cur,
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_head(anames), nullptr)),
          src,
          nullptr
        )
      ), out)),
      al_nth(int64_t{1}, ar),
      al_nth(int64_t{2}, ar)
    );
  } else {
    const auto els = al_if(al_is_null(al_tail(al_tail(tags))), [&]() { return al_head(al_tail(anames)); }, [&]() { return al_head(tnames); });
    const auto tr = xa_air_ipa_rc_test(
      al_head(tags),
      al_head(lanes),
      al_head(anames),
      els,
      src,
      al_nth(int64_t{1}, ar),
      al_nth(int64_t{2}, ar),
      al_nth(int64_t{3}, cur)
    );
    const auto closed = xa_air_ipa_rc_close(
      al_list(
        al_nth(int64_t{0}, cur),
        al_nth(int64_t{1}, cur),
        al_nth(int64_t{2}, cur),
        al_nth(int64_t{0}, tr)
      ),
      al_nth(int64_t{1}, tr)
    );
    const auto out1 = al_cons(al_nth(int64_t{0}, ar), al_cons(closed, out));
    if (al_is_null(al_tail(al_tail(tags)))) {
      const auto lr = xa_air_ipa_rc_arm(
        sp,
        al_head(al_tail(tags)),
        lanes,
        al_head(al_tail(anames)),
        kname,
        src,
        attrs,
        al_nth(int64_t{2}, tr),
        al_nth(int64_t{3}, tr)
      );
      return al_list(
        al_cons(al_nth(int64_t{0}, lr), out1),
        al_nth(int64_t{1}, lr),
        al_nth(int64_t{2}, lr)
      );
    } else {
      return xa_air_ipa_rc_chain(
        sp,
        al_tail(tags),
        al_tail(anames),
        al_tail(tnames),
        lanes,
        kname,
        al_list(al_head(tnames), nullptr, attrs, nullptr),
        out1,
        src,
        attrs,
        al_nth(int64_t{2}, tr),
        al_nth(int64_t{3}, tr)
      );
    }
  }
}

/// Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
/// site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
/// `(cur out used cnt)`.
[[nodiscard]] AlVal xa_air_ipa_rc_site(auto ins, auto snm, auto sp, auto cur, auto out, auto attrs, auto used, int64_t cnt) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto src = xa_air_inst_src(ins);
  const auto tys = xa_air_ipa_spec_rets(sp);
  const auto cattrs = al_if((xa_list_len(tys) >= int64_t{2}), [&]() { return al_list(al_list("mv-exact", true)); }, [&]() { return nullptr; });
  const auto cargs = al_cons(al_list(al_sym("imm-sym"), snm), al_tail(xa_air_inst_args(ins)));
  if (al_eq(al_head(sp), al_sym("mv"))) {
    const auto md = xa_air_ipa_mv_dsts(al_nth(int64_t{1}, sp), dsts, src, used, cnt, nullptr, nullptr);
    const auto cins = xa_air_mk_inst(al_nth(int64_t{0}, md), "call", cargs, nullptr, src, cattrs);
    return al_list(
      xa_air_ipa_rc_push_all(cur, xa_append_fast(al_nth(int64_t{1}, md), al_list(cins))),
      out,
      al_nth(int64_t{2}, md),
      al_nth(int64_t{3}, md)
    );
  } else {
    const auto fd = xa_air_ipa_fresh_dsts(tys, used, cnt, nullptr, nullptr);
    const auto cins = xa_air_mk_inst(al_nth(int64_t{0}, fd), "call", cargs, nullptr, src, cattrs);
    const auto cur1 = xa_air_ipa_rc_push(cur, cins);
    if (al_is_null(al_nth(int64_t{5}, sp))) {
      const auto er = xa_air_ipa_recon_elems(
        al_nth(int64_t{3}, sp),
        al_nth(int64_t{1}, fd),
        nullptr,
        src,
        al_nth(int64_t{2}, fd),
        al_nth(int64_t{3}, fd),
        nullptr,
        nullptr
      );
      const auto rr = xa_air_ipa_recon_rec(
        sp,
        al_head(dsts),
        al_nth(int64_t{0}, er),
        src,
        al_nth(int64_t{2}, er),
        al_nth(int64_t{3}, er),
        al_nth(int64_t{1}, er)
      );
      return al_list(
        xa_air_ipa_rc_push_all(cur1, al_nth(int64_t{0}, rr)),
        out,
        al_nth(int64_t{1}, rr),
        al_nth(int64_t{2}, rr)
      );
    } else {
      const auto m = xa_list_len(al_nth(int64_t{5}, sp));
      const auto bn = xa_air_ipa_fresh_blks(
        al_fx_add(al_fx_add(m, al_fx_sub(m, int64_t{2})), int64_t{1}),
        al_nth(int64_t{2}, fd),
        al_nth(int64_t{3}, fd),
        nullptr
      );
      const auto names = al_nth(int64_t{0}, bn);
      const auto kname = al_head(names);
      const auto anames = xa_air_ipa_take(al_tail(names), m, nullptr);
      const auto tnames = xa_air_ipa_drop(al_tail(names), m);
      const auto cr = xa_air_ipa_rc_chain(
        sp,
        al_nth(int64_t{5}, sp),
        anames,
        tnames,
        al_nth(int64_t{1}, fd),
        kname,
        cur1,
        out,
        src,
        attrs,
        al_nth(int64_t{1}, bn),
        al_nth(int64_t{2}, bn)
      );
      return al_list(
        al_list(
          kname,
          al_list(al_list(xa_air_v_dst_name(al_head(dsts)), "val")),
          attrs,
          nullptr
        ),
        al_nth(int64_t{0}, cr),
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr)
      );
    }
  }
}

/// First `k` elements of `xs`.
[[nodiscard]] AlVal xa_air_ipa_take(auto xs, int64_t k, auto acc) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_take(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// `xs` without its first `k` elements.
[[nodiscard]] AlVal xa_air_ipa_drop(auto xs, int64_t k) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_air_ipa_drop(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
/// the record must not escape, and a `mix` site needs a caller whose blocks may be split.
[[nodiscard]] AlVal xa_air_ipa_agg_site_ok_p(auto sp, auto r, auto cx) {
  return al_and(
    (!(al_truthy(xa_air_ipa_var_escapes_p(
      al_nth(int64_t{2}, cx),
      int64_t{0},
      al_nth(int64_t{3}, cx),
      al_put(AlMap{}, r, true)
    )))),
    [&]() -> AlVal {
      return al_or(al_is_null(al_nth(int64_t{5}, sp)), [&]() -> AlVal { return al_nth(int64_t{5}, cx); });
    }
  );
}

/// Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
/// split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
/// (reversed). Returns `(out st used cnt chg)`.
[[nodiscard]] AlVal xa_air_ipa_rc_insts(auto insts, int64_t i, int64_t n, auto blk, auto cx, auto cur, auto out, auto st, auto used, int64_t cnt, auto chg) {
  if (i >= n) {
    return al_list(
      al_cons(xa_air_ipa_rc_close(cur, xa_air_blk_term(blk)), out),
      st,
      used,
      cnt,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ss = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
        return nullptr;
      } else {
        return xa_air_ipa_site_spec(
          ins,
          al_nth(int64_t{0}, cx),
          al_nth(int64_t{4}, cx),
          al_nth(int64_t{1}, cx),
          st
        );
      }
    }();
    const auto sp = al_if(al_is_null(ss), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, ss); });
    const auto ok = al_and(
      (!al_is_null(sp)),
      [&]() -> AlVal {
        return al_or(
          al_eq(al_head(sp), al_sym("mv")),
          [&]() -> AlVal {
            return xa_air_ipa_agg_site_ok_p(sp, xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), cx);
          }
        );
      }
    );
    const auto sr = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return xa_air_ipa_get_ret_spec(
          al_nth(int64_t{0}, ss),
          xa_air_fn_attrs(al_nth(int64_t{0}, cx)),
          st
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(sr)) {
      return xa_air_ipa_rc_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blk,
        cx,
        xa_air_ipa_rc_push(cur, ins),
        out,
        st,
        used,
        cnt,
        chg
      );
    } else {
      const auto r = xa_air_ipa_rc_site(
        ins,
        al_head(sr),
        sp,
        cur,
        out,
        al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")), [&]() { return al_list("cold"); }, [&]() { return nullptr; }),
        used,
        cnt
      );
      return xa_air_ipa_rc_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blk,
        cx,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_tail(sr),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        true
      );
    }
  }
}

/// Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`.
[[nodiscard]] AlVal xa_air_ipa_rc_blks(auto blocks, int64_t b, int64_t nb, auto cx, auto st, auto used, int64_t cnt, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(acc, st, used, cnt, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_ipa_rc_insts(
      insts,
      int64_t{0},
      al_len(insts),
      blk,
      cx,
      al_list(xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), nullptr),
      nullptr,
      st,
      used,
      cnt,
      nullptr
    );
    return xa_air_ipa_rc_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cx,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_if(al_truthy(al_nth(int64_t{4}, r)), [&]() { return xa_append_fast(al_nth(int64_t{0}, r), acc); }, [&]() { return al_cons(blk, acc); }),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{4}, r); })
    );
  }
}

/// True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op.
[[nodiscard]] AlVal xa_air_ipa_split_ok_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
    return nullptr;
  } else if (al_truthy(xa_air_ipa_region_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0}))) {
    return nullptr;
  } else {
    return xa_air_ipa_split_ok_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`.
[[nodiscard]] AlVal xa_air_ipa_region_insts_p(auto insts, int64_t i) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_or(xa_air_sroa_bx_region_op_p(op), [&]() -> AlVal { return al_equal(op, "h.case"); });
  }())) {
    return true;
  } else {
    return xa_air_ipa_region_insts_p(insts, al_fx_add(i, int64_t{1}));
  }
}

/// Adds every block name of `blocks` from `b` to the name set `used`.
[[nodiscard]] AlVal xa_air_ipa_blk_names(auto blocks, int64_t b, int64_t nb, auto used) {
  if (b >= nb) {
    return used;
  } else {
    return xa_air_ipa_blk_names(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(used, xa_air_blk_name(al_vec_ref(blocks, b)), true)
    );
  }
}

/// Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller.
[[nodiscard]] AlVal xa_air_ipa_ret_caller(auto fn, auto st) {
  if (!al_truthy(xa_air_ipa_loop_opt_p(fn))) {
    return al_cons(fn, st);
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto ccaps = [&]() -> AlVal {
      const auto c = xa_air_fn_caps(fn);
      if (al_is_int(c)) {
        return c;
      } else {
        return int64_t{0};
      }
    }();
    const auto cx = al_list(fn, ccaps, blocks, nb, vt, xa_air_ipa_split_ok_p(blocks, int64_t{0}, nb));
    const auto used = xa_air_ipa_blk_names(
      blocks,
      int64_t{0},
      nb,
      al_if(al_is_map(vt), [&]() { return vt; }, [&]() { return AlMap{}; })
    );
    const auto r = xa_air_ipa_rc_blks(blocks, int64_t{0}, nb, cx, st, used, int64_t{0}, nullptr, nullptr);
    if (al_truthy(al_nth(int64_t{4}, r))) {
      return al_cons(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, r)))), al_nth(int64_t{1}, r));
    } else {
      return al_cons(fn, al_nth(int64_t{1}, r));
    }
  }
}

/// True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop).
[[nodiscard]] AlVal xa_air_ipa_loop_fn_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else {
    return xa_air_ipa_loop_fn_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
/// budget goes to the call sites that repeat). Returns `(funcs st changed)`.
[[nodiscard]] AlVal xa_air_ipa_ret_sroa_loop(auto fs, auto loops, auto st, auto acc, auto chg) {
  if (al_is_null(fs)) {
    return al_list(al_reverse(acc), st, chg);
  } else {
    const auto fn = al_head(fs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto r = al_if(al_eq(loops, xa_air_ipa_loop_fn_p(blks, int64_t{0}, al_len(blks))), [&]() { return xa_air_ipa_ret_caller(fn, st); }, [&]() { return al_cons(fn, st); });
    const auto nfn = al_head(r);
    return xa_air_ipa_ret_sroa_loop(
      al_tail(fs),
      loops,
      al_tail(r),
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// True when some name of `ks` has a spec in `specs`.
[[nodiscard]] AlVal xa_air_ipa_any_spec_p(auto ks, auto specs) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_is_pair(al_get(specs, al_head(ks)))) {
    return true;
  } else {
    return xa_air_ipa_any_spec_p(al_tail(ks), specs);
  }
}

/// Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
/// `data-kinds` name the `f64` literals).
[[nodiscard]] AlVal xa_air_ipa_ret_sroa(auto funcs, auto data_kinds) {
  if (al_is_pair(funcs) &&
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(funcs)), "wasm-compact"))) {
    return funcs;
  } else {
    const auto fm = xa_air_sroa_fn_map(funcs, AlMap{});
    const auto lcs = xa_air_ipa_ret_locals(
      al_map_keys(xa_air_ipa_called_names(funcs, AlMap{})),
      fm,
      data_kinds,
      AlMap{},
      AlMap{}
    );
    if (al_len(lcs) == int64_t{0}) {
      return funcs;
    } else {
      const auto specs = xa_air_ipa_spec_fix(
        al_map_keys(lcs),
        lcs,
        AlMap{},
        fm,
        al_fx_add(al_len(lcs), int64_t{1})
      );
      if (!(al_truthy(xa_air_ipa_any_spec_p(al_map_keys(specs), specs)))) {
        return funcs;
      } else {
        const auto p1 = xa_air_ipa_ret_sroa_loop(
          funcs,
          true,
          al_list(fm, specs, AlMap{}, int64_t{0}, int64_t{0}, int64_t{0}, nullptr, lcs),
          nullptr,
          nullptr
        );
        const auto p2 = xa_air_ipa_ret_sroa_loop(
          al_nth(int64_t{0}, p1),
          nullptr,
          al_nth(int64_t{1}, p1),
          nullptr,
          nullptr
        );
        const auto c1 = al_reverse(al_nth(int64_t{6}, al_nth(int64_t{1}, p2)));
        const auto st2 = xa_air_ipa_st_new_fns(al_nth(int64_t{1}, p2), nullptr);
        const auto p3 = xa_air_ipa_ret_sroa_loop(c1, true, st2, nullptr, nullptr);
        const auto p4 = xa_air_ipa_ret_sroa_loop(
          al_nth(int64_t{0}, p3),
          nullptr,
          al_nth(int64_t{1}, p3),
          nullptr,
          nullptr
        );
        if (al_truthy(al_nth(int64_t{2}, p1)) || al_truthy(al_nth(int64_t{2}, p2))) {
          return xa_append_fast(
            al_nth(int64_t{0}, p2),
            xa_append_fast(
              al_nth(int64_t{0}, p4),
              al_reverse(al_nth(int64_t{6}, al_nth(int64_t{1}, p4)))
            )
          );
        } else {
          return funcs;
        }
      }
    }
  }
}

/// Pass B state `st` with its list of new clones replaced by `fns`.
[[nodiscard]] AlVal xa_air_ipa_st_new_fns(auto st, auto fns) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    fns,
    al_nth(int64_t{7}, st)
  );
}

/// Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil.
[[nodiscard]] AlVal xa_air_sroa_tt_imm(auto op) {
  const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("imm-i"))) {
    if (al_is_null(xa_air_sroa_imm_int(op))) {
      return nullptr;
    } else {
      return op;
    }
  } else if (al_eq(tag, al_sym("imm-sym")) ||
    al_eq(tag, al_sym("imm-nil")) ||
    al_eq(tag, al_sym("imm-t"))) {
    return op;
  } else {
    return nullptr;
  }
}

/// Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
/// 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
[[nodiscard]] AlVal xa_air_sroa_tt_val(auto op, auto env, auto cvm) {
  const auto nm = xa_air_sroa_vname(op);
  const auto v0 = al_if(((!al_is_null(nm)) && al_has(env, nm)), [&]() { return al_get(env, nm); }, [&]() { return op; });
  const auto v = al_if((al_is_pair(v0) && al_eq(al_head(v0), al_sym("cst"))), [&]() { return al_nth(int64_t{1}, v0); }, [&]() { return v0; });
  const auto vn = al_if(al_is_sym(v), [&]() { return nullptr; }, [&]() { return xa_air_sroa_vname(v); });
  if ((!al_is_null(vn)) && al_has(cvm, vn)) {
    return al_get(cvm, vn);
  } else {
    return v;
  }
}

/// Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
/// symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
[[nodiscard]] AlVal xa_air_sroa_tt_eq(auto a, auto b) {
  const auto ia = al_if(al_is_sym(a), [&]() { return nullptr; }, [&]() { return xa_air_sroa_tt_imm(a); });
  const auto ib = al_if(al_is_sym(b), [&]() { return nullptr; }, [&]() { return xa_air_sroa_tt_imm(b); });
  if (al_is_null(ia) || al_is_null(ib)) {
    return nullptr;
  } else {
    const auto r = xa_air_opt_h_eval_eq(ia, ib, AlMap{});
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_truthy(al_tail(r))) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  }
}

/// Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
/// immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
/// word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
/// stops before such a block).
[[nodiscard]] AlVal xa_air_sroa_tt_insts(auto insts, auto i, auto n, auto env, auto cvm) {
  if (i >= n) {
    return env;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_sroa_dst1(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_is_null(d) || (!al_is_pair(args))) {
      return nullptr;
    } else if (al_equal(op, "h.const")) {
      const auto c = xa_air_sroa_tt_imm(al_head(args));
      return xa_air_sroa_tt_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(env, d, al_if(al_is_null(c), [&]() { return al_list(al_sym("var"), d); }, [&]() { return al_list(al_sym("cst"), c); })),
        cvm
      );
    } else if ((al_equal(op, "h.eq") || al_equal(op, "h.ne")) && al_is_pair(al_tail(args))) {
      const auto r = xa_air_sroa_tt_eq(
        xa_air_sroa_tt_val(al_nth(int64_t{0}, args), env, cvm),
        xa_air_sroa_tt_val(al_nth(int64_t{1}, args), env, cvm)
      );
      return xa_air_sroa_tt_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(env, d, [&]() -> AlVal {
          if (al_is_null(r)) {
            return al_list(al_sym("var"), d);
          } else if (al_equal(op, "h.eq")) {
            return r;
          } else if (al_eq(r, al_sym("true"))) {
            return al_sym("false");
          } else {
            return al_sym("true");
          }
        }()),
        cvm
      );
    } else {
      return nullptr;
    }
  }
}

/// Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
/// region-local, name, which the safety check then rejects).
[[nodiscard]] AlVal xa_air_sroa_tt_args(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto nm = xa_air_sroa_vname(a);
    const auto v = al_if(((!al_is_null(nm)) && al_has(env, nm)), [&]() { return al_get(env, nm); }, [&]() { return a; });
    return xa_air_sroa_tt_args(
      al_tail(args),
      env,
      al_cons(al_if((al_is_sym(v) || al_eq(al_head(v), al_sym("cst"))), [&]() { return a; }, [&]() { return v; }), acc)
    );
  }
}

/// Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
/// whose condition the walk decided. Nil for any other terminator or an undecided `br`.
[[nodiscard]] AlVal xa_air_sroa_tt_next(auto term, auto env) {
  const auto op = al_str(xa_air_term_op(term));
  const auto args = xa_air_term_args(term);
  const auto c = al_if((al_equal(op, "br") && al_is_pair(args)), [&]() { return xa_air_sroa_tt_val(al_head(args), env, AlMap{}); }, [&]() { return nullptr; });
  const auto e = [&]() -> AlVal {
    if (al_equal(op, "jump")) {
      return al_head(args);
    } else if (al_eq(c, al_sym("true"))) {
      return al_nth(int64_t{1}, args);
    } else if (al_eq(c, al_sym("false"))) {
      return al_nth(int64_t{2}, args);
    } else {
      return nullptr;
    }
  }();
  if (al_eq(xa_air_v_op_tag(e), al_sym("blk-ref"))) {
    return al_list(
      al_nth(int64_t{1}, e),
      xa_air_sroa_tt_args(al_nth(int64_t{2}, e), env, nullptr),
      (!(al_equal(op, "jump")))
    );
  } else {
    return nullptr;
  }
}

/// Binds block parameters to the walk values of their edge arguments.
[[nodiscard]] AlVal xa_air_sroa_tt_bind(auto ps, auto args, auto env) {
  if (al_is_null(ps) || al_is_null(args)) {
    return env;
  } else {
    return xa_air_sroa_tt_bind(
      al_tail(ps),
      al_tail(args),
      al_put(env, xa_air_v_param_name(al_head(ps)), al_head(args))
    );
  }
}

/// Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
/// join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
/// predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
/// the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
/// chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
/// cycle without one.
[[nodiscard]] AlVal xa_air_sroa_tt_walk(auto name, auto args, auto env, auto cx, int64_t steps, auto decided, auto region) {
  const auto bi = al_get(al_nth(int64_t{1}, cx), name);
  const auto blk = al_if(al_is_null(bi), [&]() { return nullptr; }, [&]() { return al_vec_ref(al_nth(int64_t{0}, cx), bi); });
  const auto first = (al_len(region) == int64_t{0});
  if (al_is_null(blk) ||
    al_has(al_nth(int64_t{3}, cx), name) ||
    al_has(region, name) ||
    (steps <= int64_t{0}) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header")) ||
    (!(xa_list_len(xa_air_blk_params(blk)) == xa_list_len(args)))) {
    return nullptr;
  } else {
    const auto single = al_or(
      first,
      [&]() -> AlVal {
        return (xa_list_len(al_get(al_nth(int64_t{2}, cx), name)) == int64_t{1});
      }
    );
    const auto insts = xa_air_blk_insts(blk);
    const auto env1 = xa_air_sroa_tt_bind(xa_air_blk_params(blk), args, env);
    const auto env2 = al_if(al_truthy(single), [&]() { return xa_air_sroa_tt_insts(insts, int64_t{0}, al_len(insts), env1, al_nth(int64_t{4}, cx)); }, [&]() { return nullptr; });
    const auto nx = al_if(al_is_null(env2), [&]() { return nullptr; }, [&]() { return xa_air_sroa_tt_next(xa_air_blk_term(blk), env2); });
    if (!al_is_null(nx)) {
      return xa_air_sroa_tt_walk(
        al_nth(int64_t{0}, nx),
        al_nth(int64_t{1}, nx),
        env2,
        cx,
        al_fx_sub(steps, int64_t{1}),
        al_or(decided, [&]() -> AlVal { return al_nth(int64_t{2}, nx); }),
        al_put(region, name, true)
      );
    } else if (al_truthy(first)) {
      return nullptr;
    } else {
      return al_list(name, args, decided, region);
    }
  }
}

/// Adds the parameters and destinations of the region blocks `names` to the set `s`.
[[nodiscard]] AlVal xa_air_sroa_tt_defs(auto names, auto cx, auto s) {
  if (al_is_null(names)) {
    return s;
  } else {
    const auto blk = al_vec_ref(al_nth(int64_t{0}, cx), al_get(al_nth(int64_t{1}, cx), al_head(names)));
    return xa_air_sroa_tt_defs(
      al_tail(names),
      cx,
      xa_air_sroa_defs_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)
      )
    );
  }
}

/// True when an operand of `ops` (block-reference arguments included) names a member of `rn`.
[[nodiscard]] AlVal xa_air_sroa_tt_ops_use_p(auto ops, auto rn) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var")) && al_has(rn, al_nth(int64_t{1}, op))) {
      return true;
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_tt_ops_use_p(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), rn);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_tt_ops_use_p(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), rn);
    } else {
      return xa_air_sroa_tt_ops_use_p(al_tail(ops), rn);
    }
  }
}

/// True when a `len-of` fact of `facts` names a member of `rn`.
[[nodiscard]] AlVal xa_air_sroa_tt_facts_use_p(auto facts, auto rn) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "len-of") &&
    al_has(rn, al_nth(int64_t{1}, al_head(facts)))) {
    return true;
  } else {
    return xa_air_sroa_tt_facts_use_p(al_tail(facts), rn);
  }
}

/// True when an instruction of `insts` from `i` reads a member of `rn`.
[[nodiscard]] AlVal xa_air_sroa_tt_insts_use_p(auto insts, auto i, auto n, auto rn) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), rn)) ||
    al_truthy(xa_air_sroa_tt_facts_use_p(xa_air_inst_facts(al_vec_ref(insts, i)), rn))) {
    return true;
  } else {
    return xa_air_sroa_tt_insts_use_p(insts, al_fx_add(i, int64_t{1}), n, rn);
  }
}

/// True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact).
[[nodiscard]] AlVal xa_air_sroa_tt_params_use_p(auto ps, auto rn) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_tt_facts_use_p(
    al_if((al_is_pair(al_tail(al_head(ps))) && al_is_pair(al_tail(al_tail(al_head(ps))))), [&]() { return al_nth(int64_t{2}, al_head(ps)); }, [&]() { return nullptr; }),
    rn
  ))) {
    return true;
  } else {
    return xa_air_sroa_tt_params_use_p(al_tail(ps), rn);
  }
}

/// Worklist search from the thread target: true when a block reachable without entering the region reads a region
/// name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
[[nodiscard]] AlVal xa_air_sroa_tt_unsafe_p(auto work, auto cx, auto region, auto rn, auto seen) {
  if (al_is_null(work)) {
    return nullptr;
  } else {
    const auto nm = al_head(work);
    const auto bi = al_get(al_nth(int64_t{1}, cx), nm);
    if (al_has(seen, nm) || al_has(region, nm) || al_is_null(bi)) {
      return xa_air_sroa_tt_unsafe_p(al_tail(work), cx, region, rn, seen);
    } else {
      const auto blk = al_vec_ref(al_nth(int64_t{0}, cx), bi);
      const auto insts = xa_air_blk_insts(blk);
      if (al_truthy(xa_air_sroa_tt_insts_use_p(insts, int64_t{0}, al_len(insts), rn)) ||
        al_truthy(xa_air_sroa_tt_params_use_p(xa_air_blk_params(blk), rn)) ||
        al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_term_args(xa_air_blk_term(blk)), rn))) {
        return true;
      } else {
        return xa_air_sroa_tt_unsafe_p(
          xa_append_fast(xa_air_sroa_succ_names(blk, AlMap{}), al_tail(work)),
          cx,
          region,
          rn,
          al_put(seen, nm, true)
        );
      }
    }
  }
}

/// Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
/// ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
/// block it reaches without re-entering the region may read a region name.
[[nodiscard]] AlVal xa_air_sroa_tt_edge(auto e, auto pname, auto cx) {
  const auto w = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(e), al_sym("blk-ref"))) {
      return xa_air_sroa_tt_walk(
        al_nth(int64_t{1}, e),
        al_nth(int64_t{2}, e),
        AlMap{},
        cx,
        int64_t{12},
        nullptr,
        AlMap{}
      );
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(w) ||
    (!(al_truthy(al_nth(int64_t{2}, w)))) ||
    al_equal(al_nth(int64_t{0}, w), pname) ||
    al_has(al_nth(int64_t{3}, w), pname)) {
    return nullptr;
  } else {
    const auto tb = al_vec_ref(al_nth(int64_t{0}, cx), al_get(al_nth(int64_t{1}, cx), al_nth(int64_t{0}, w)));
    const auto rn = xa_air_sroa_tt_defs(al_map_keys(al_nth(int64_t{3}, w)), cx, AlMap{});
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header")) ||
      al_truthy(xa_air_sroa_tt_ops_use_p(al_nth(int64_t{1}, w), rn)) ||
      al_truthy(xa_air_sroa_tt_unsafe_p(
        al_list(al_nth(int64_t{0}, w)),
        cx,
        al_nth(int64_t{3}, w),
        rn,
        AlMap{}
      ))) {
      return nullptr;
    } else {
      return al_list(al_sym("blk-ref"), al_nth(int64_t{0}, w), al_nth(int64_t{1}, w));
    }
  }
}

/// Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`.
[[nodiscard]] AlVal xa_air_sroa_tt_term_ops(auto ops, auto pname, auto cx, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), nullptr);
  } else {
    const auto ne = xa_air_sroa_tt_edge(al_head(ops), pname, cx);
    if (al_is_null(ne)) {
      return xa_air_sroa_tt_term_ops(al_tail(ops), pname, cx, al_cons(al_head(ops), acc));
    } else {
      return al_cons(xa_append_fast(al_reverse(acc), al_cons(ne, al_tail(ops))), true);
    }
  }
}

/// Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads.
[[nodiscard]] AlVal xa_air_sroa_tt_scan(auto blocks, int64_t b, int64_t nb, auto cx) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto op = al_str(xa_air_term_op(term));
    const auto r = al_if((al_equal(op, "jump") || al_equal(op, "br")), [&]() { return xa_air_sroa_tt_term_ops(xa_air_term_args(term), xa_air_blk_name(blk), cx, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(r) || (!al_truthy(al_tail(r)))) {
      return xa_air_sroa_tt_scan(blocks, al_fx_add(b, int64_t{1}), nb, cx);
    } else {
      return xa_air_opt_h_merge_blks(
        blocks,
        int64_t{0},
        nb,
        al_put(AlMap{}, b, xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_mk_term(op, al_head(r), xa_air_term_src(term), xa_air_term_attrs(term)),
          xa_air_blk_attrs(blk)
        )),
        nullptr
      );
    }
  }
}

/// Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads.
[[nodiscard]] AlVal xa_air_sroa_tt_loop(auto blocks, int64_t nb, auto blkidx, auto cvm, int64_t fuel, auto chg) {
  if (fuel <= int64_t{0}) {
    if (al_truthy(chg)) {
      return blocks;
    } else {
      return nullptr;
    }
  } else {
    const auto cfg = xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
    const auto r = xa_air_sroa_tt_scan(
      blocks,
      int64_t{0},
      nb,
      al_list(blocks, blkidx, al_head(cfg), al_tail(cfg), cvm)
    );
    if (al_is_null(r)) {
      if (al_truthy(chg)) {
        return blocks;
      } else {
        return nullptr;
      }
    } else {
      return xa_air_sroa_tt_loop(r, nb, blkidx, cvm, al_fx_sub(fuel, int64_t{1}), true);
    }
  }
}

/// Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads).
[[nodiscard]] AlVal xa_air_sroa_tt_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{3}) ||
    (nb > int64_t{600}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto r = xa_air_sroa_tt_loop(
      blocks,
      nb,
      xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
      xa_air_sroa_cv_scan(blocks, int64_t{0}, nb, AlMap{}),
      int64_t{8},
      nullptr
    );
    if (al_is_null(r)) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn(fn, r);
    }
  }
}

/// Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
/// to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
[[nodiscard]] AlVal xa_air_sroa_f1_params(auto ps, auto args, int64_t j, auto bname, auto acc) {
  if (al_is_null(ps) || al_is_null(args)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto a = al_head(args);
    const auto ok = (al_is_null(al_if((al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; })) &&
      (!al_is_null(xa_air_sroa_vname(a))) &&
      (!(al_equal(xa_air_sroa_vname(a), xa_air_v_param_name(p)))));
    return xa_air_sroa_f1_params(
      al_tail(ps),
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      bname,
      al_if(al_truthy(ok), [&]() { return al_cons(al_put(al_head(acc), xa_air_v_param_name(p), a), al_put(al_tail(acc), bname, al_cons(j, al_get(al_tail(acc), bname)))); }, [&]() { return acc; })
    );
  }
}

/// Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
/// lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
[[nodiscard]] AlVal xa_air_sroa_f1_plan(auto blocks, int64_t b, int64_t nb, auto inc, auto badt, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nm = xa_air_blk_name(blk);
    const auto es = al_get(inc, nm);
    return xa_air_sroa_f1_plan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      inc,
      badt,
      [&]() -> AlVal {
        if (al_is_null(xa_air_blk_params(blk)) ||
          al_has(badt, nm) ||
          (!al_is_pair(es)) ||
          (!al_is_null(al_tail(es)))) {
          return acc;
        } else {
          return xa_air_sroa_f1_params(xa_air_blk_params(blk), al_head(es), int64_t{0}, nm, acc);
        }
      }()
    );
  }
}

/// Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
/// them (a cycle).
[[nodiscard]] AlVal xa_air_sroa_f1_final(auto op, auto subst, int64_t fuel) {
  const auto nm = xa_air_sroa_vname(op);
  const auto rep = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(subst, nm); });
  if (al_is_null(rep)) {
    return op;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_sroa_f1_final(rep, subst, al_fx_sub(fuel, int64_t{1}));
  }
}

/// `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
/// keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
/// single-predecessor parameters would exceed and leave a dropped parameter in use.
[[nodiscard]] AlVal xa_air_sroa_f1_flatten(auto keys, auto subst, auto out) {
  if (al_is_null(keys)) {
    return out;
  } else {
    const auto fin = xa_air_sroa_f1_final(al_get(subst, al_head(keys)), subst, al_len(subst));
    if (al_is_null(fin)) {
      return nullptr;
    } else {
      return xa_air_sroa_f1_flatten(al_tail(keys), subst, al_put(out, al_head(keys), fin));
    }
  }
}

/// Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
/// itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
[[nodiscard]] AlVal xa_air_sroa_f1_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto cfg = xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto pl = xa_air_sroa_f1_plan(
    blocks,
    int64_t{1},
    nb,
    al_head(cfg),
    al_tail(cfg),
    al_cons(AlMap{}, AlMap{})
  );
  const auto flat = al_if((al_len(al_head(pl)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_sroa_f1_flatten(al_map_keys(al_head(pl)), al_head(pl), AlMap{}); });
  if (al_is_null(flat)) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_sroa_rw_blocks(
        blocks,
        int64_t{0},
        nb,
        xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
        AlMap{},
        al_list(AlMap{}, flat, AlMap{}, al_tail(pl), AlMap{}, nullptr),
        nullptr
      )
    );
  }
}

/// Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
/// the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
[[nodiscard]] AlVal xa_air_sroa_tt_settle(auto fn, int64_t fuel) {
  const auto f1 = xa_air_sroa_f1_fn(fn);
  const auto cf = xa_air_opt_h_cfold(f1);
  const auto pr = xa_air_opt_prune_unreachable(cf);
  if ((fuel <= int64_t{0}) || (al_eq(f1, fn) && al_eq(cf, f1) && al_eq(pr, cf))) {
    return pr;
  } else {
    return xa_air_sroa_tt_settle(pr, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads.
[[nodiscard]] AlVal xa_air_sroa_tt_clean(auto fn) {
  const auto t1 = xa_air_sroa_tt_fn(fn);
  if (al_eq(t1, fn)) {
    return fn;
  } else {
    return xa_air_sroa_tt_settle(xa_air_opt_prune_unreachable(t1), int64_t{4});
  }
}

/// Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
/// `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
[[nodiscard]] AlVal xa_air_ipa_ret_st_src_a() {
  const auto lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n", "  (func use_rmv ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n", "  (func rv2_loop ((a f64) (b f64)) -> (val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n", "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n", "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n", "      (= (z f64) (l.fadd x y))\n      (ret z)))\n");
}

/// Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
/// a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
/// record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
[[nodiscard]] AlVal xa_air_ipa_ret_st_src_b() {
  const auto lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func rres_loop ((a f64) (n i64)) -> (val)\n", lo, "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n", "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n", "    (block lp2 ()\n      (jump lp x k1))\n", "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (e val) (h.vec.new te m))\n      (ret e))\n", "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n", "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n", "  (func use_rres ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n", "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n", "  (func use_rres_esc ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n", "  (func tt_join ((a f64) (f b1)) -> (f64)\n", lo, "    (block entry ((a f64) (f b1))\n      (br f ok er))\n", "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n", "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n", "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n", "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n", "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n", "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n", "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n", "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n");
}

/// Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
/// threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
/// threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
[[nodiscard]] AlVal xa_air_ipa_ret_st_src_c() {
  const auto lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n      (ret x)))\n", "  (func tt_hdr ((k val) (tag val)) -> (val)\n", lo, "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n", "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n", "      (= (c b1) (h.eq tv g))\n      (br c th el))\n", "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n", "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n", "    (block dn ()\n      (ret r))\n", "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n", "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n", "  (func tt_lenf ((x val) (c b1)) -> (val)\n", lo, "    (block entry ((x val) (c b1))\n      (br c pa pb))\n", "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n", "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n", "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n", "      (br e (tg x) (ot x)))\n", "    (block tg ((w val ((len-of v))))\n      (ret w))\n", "    (block ot ((u val))\n      (ret u)))\n", "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n", "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n");
}

/// Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it.
[[nodiscard]] AlVal xa_air_ipa_ret_st_chain_blks(int64_t k, int64_t n, auto acc) {
  if (k > n) {
    return acc;
  } else {
    const auto ks = al_str(k);
    const auto hdr = al_cat("    (block c", al_cat(ks, al_cat(" ((p", al_cat(ks, " val))\n"))));
    const auto term = al_if((k == n), [&]() { return al_cat("      (ret p", al_cat(ks, ")))\n")); }, [&]() { return al_cat("      (jump c", al_cat(al_str(al_fx_add(k, int64_t{1})), al_cat(" p", al_cat(ks, "))\n")))); });
    return xa_air_ipa_ret_st_chain_blks(
      al_fx_add(k, int64_t{1}),
      n,
      al_cat(acc, al_cat(hdr, term))
    );
  }
}

/// Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
/// the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
[[nodiscard]] AlVal xa_air_ipa_ret_st_chain_src(int64_t n) {
  return al_cat("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", al_cat("    (block entry ((x val))\n      (jump c1 x))\n", xa_air_ipa_ret_st_chain_blks(int64_t{1}, n, "")));
}

/// First block-reference target of the terminator of block `bname` in `fn`, or nil.
[[nodiscard]] AlVal xa_air_ipa_ret_st_target(auto fn, auto bname) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto bi = al_get(xa_air_sroa_blkidx(blocks, int64_t{0}, al_len(blocks), AlMap{}), bname);
  const auto ops = al_if(al_is_null(bi), [&]() { return nullptr; }, [&]() { return xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, bi))); });
  const auto ref = xa_air_ipa_ret_st_first_ref(ops);
  if (al_is_null(ref)) {
    return nullptr;
  } else {
    return al_nth(int64_t{1}, ref);
  }
}

/// First block reference among the terminator operands `ops`, or nil.
[[nodiscard]] AlVal xa_air_ipa_ret_st_first_ref(auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    return al_head(ops);
  } else {
    return xa_air_ipa_ret_st_first_ref(al_tail(ops));
  }
}

/// Operand returned by the last block of `fn`.
[[nodiscard]] AlVal xa_air_ipa_ret_st_last_ret(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return al_head(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, al_fx_sub(al_len(blocks), int64_t{1})))));
}

/// Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
/// threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
/// declares the trap effect. Returns the failing check names consed onto `acc`.
[[nodiscard]] AlVal xa_air_ipa_ret_selftest_b(auto acc) {
  const auto pr = xa_air_parse_str(al_cat("(air-module st_ipa_ret_b\n", al_cat(xa_air_ipa_ret_st_src_c(), al_cat(xa_air_ipa_ret_st_chain_src(int64_t{75}), ")\n"))));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cons(al_cat("ipa-ret-b-parse: ", al_str(al_tail(pr))), acc);
  } else {
    const auto m0 = al_tail(pr);
    const auto ch = xa_air_sroa_f1_fn(xa_air_opt_licm_st_find_fn(m0, "f1_chain"));
    const auto hd = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_hdr"));
    const auto lf = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_lenf"));
    const auto f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), AlMap{});
    const auto nt = xa_air_ipa_ret_st_clone(f1, "rmv_nt");
    const auto v0 = xa_air_verify_mod(m0);
    const auto v1 = xa_air_verify_mod(
      xa_air_ipa_ret_st_mod(
        m0,
        al_list(xa_air_opt_licm_st_find_fn(m0, "tt_work"), ch, hd, lf)
      )
    );
    const auto v2 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(m0, f1));
    return xa_append_fast(
      xa_air_opt_licm_st_fails(
        al_list(
          xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "ipa-ret-b-fixture-verify"),
          xa_air_opt_licm_st_check(
            al_equal(xa_air_ipa_ret_st_last_ret(ch), al_list(al_sym("var"), "x")),
            "ipa-ret-f1-chain75-flattened"
          ),
          xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "ipa-ret-f1-thread-verify"),
          xa_air_opt_licm_st_check(
            al_equal(xa_air_ipa_ret_st_target(hd, "bk"), "hd"),
            "ipa-ret-thread-keeps-loop-header"
          ),
          xa_air_opt_licm_st_check(
            al_equal(xa_air_ipa_ret_st_target(lf, "pa"), "jn"),
            "ipa-ret-thread-param-fact-use"
          ),
          xa_air_opt_licm_st_check(
            ((!al_is_null(nt)) && (!((xa_air_fn_effects(nt) & xa_air_eff_bit("trap")) == int64_t{0}))),
            "ipa-ret-clone-trap-effect"
          ),
          xa_air_opt_licm_st_check((!al_is_null(al_head(v2))), "ipa-ret-b-out-verify")
        ),
        nullptr
      ),
      acc
    );
  }
}

/// Module `m0` with its functions replaced by `fs`.
[[nodiscard]] AlVal xa_air_ipa_ret_st_mod(auto m0, auto fs) {
  return xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fs, xa_air_mod_attrs(m0));
}

/// First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil.
[[nodiscard]] AlVal xa_air_ipa_ret_st_clone(auto fns, auto owner) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(xa_air_v_get_attr(xa_air_fn_attrs(al_head(fns)), "ipa-owner"), al_cons(true, owner))) {
    return al_head(fns);
  } else {
    return xa_air_ipa_ret_st_clone(al_tail(fns), owner);
  }
}

/// Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil.
[[nodiscard]] AlVal xa_air_ipa_ret_st_rets(auto fns, auto owner) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(xa_air_v_get_attr(xa_air_fn_attrs(al_head(fns)), "ipa-owner"), al_cons(true, owner))) {
    return xa_air_fn_rets(al_head(fns));
  } else {
    return xa_air_ipa_ret_st_rets(al_tail(fns), owner);
  }
}

/// Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
/// after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
/// every result. Returns nil on success or a list of failing check names.
[[nodiscard]] AlVal xa_air_ipa_ret_selftest() {
  const auto pr = xa_air_parse_str(al_cat("(air-module st_ipa_ret\n", al_cat(xa_air_ipa_ret_st_src_a(), xa_air_ipa_ret_st_src_b())));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("ipa-ret-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), AlMap{});
    const auto f2 = xa_air_sroa_st_map(f1, nullptr);
    const auto mb = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f1, xa_air_mod_attrs(m0));
    const auto m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f2, xa_air_mod_attrs(m0));
    const auto tj = xa_air_opt_h_fn_dk(xa_air_opt_licm_st_find_fn(m0, "tt_join"), AlMap{});
    const auto mt = xa_air_mk_mod(
      xa_air_mod_name(m0),
      xa_air_mod_data(m0),
      al_list(tj),
      xa_air_mod_attrs(m0)
    );
    const auto v0 = xa_air_verify_mod(m0);
    const auto v1 = xa_air_verify_mod(m);
    const auto v2 = xa_air_verify_mod(mt);
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "ipa-ret-fixture-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "ipa-ret-out-verify"),
        xa_air_opt_licm_st_check(
          al_equal(xa_air_ipa_ret_st_rets(f1, "rmv_loop"), al_list("f64", "f64")),
          "ipa-ret-mv-f64-lanes"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_air_ipa_ret_st_rets(f1, "rmv_fwd"), al_list("f64", "f64")),
          "ipa-ret-mv-forwarder"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "use_rmv", "call") == int64_t{1}) &&
            (xa_air_sroa_st_n(m, "use_rmv", "h.f64.box") == int64_t{0})),
          "ipa-ret-mv-caller-unboxed"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_air_ipa_ret_st_rets(f1, "rv2_loop"), al_list("f64", "f64")),
          "ipa-ret-raw-f64-lanes"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "use_rv2", "l.alloc") == int64_t{0}),
          "ipa-ret-raw-f64-zero-alloc"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_air_ipa_ret_st_rets(f1, "rres_loop"), al_list("val", "val", "f64")),
          "ipa-ret-mix-lanes"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(mb, "use_rres", "h.vec.new") == int64_t{2}) &&
            (xa_air_sroa_st_n(mb, "use_rres", "h.eq") == int64_t{1})),
          "ipa-ret-mix-tag-dispatch"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "use_rres", "h.vec.new") == int64_t{0}),
          "ipa-ret-mix-record-gone"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(mb, "use_rres_esc", "h.vec.new") == int64_t{0}) &&
            al_eq(xa_air_opt_licm_st_find_fn(mb, "use_rres_esc"), xa_air_opt_licm_st_find_fn(m0, "use_rres_esc"))),
          "ipa-ret-mix-escape-not-rewritten"
        ),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v2))), "ipa-ret-thread-verify"),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(mt, "tt_join", "h.f64.box") == int64_t{0}) &&
            (xa_air_sroa_st_n(mt, "tt_join", "h.vec.new") == int64_t{0})),
          "ipa-ret-thread-box-gone"
        )
      ),
      xa_air_opt_ll_sb_selftest(xa_air_ipa_ret_selftest_b(nullptr))
    );
  }
}

/// AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`).
// local
[[nodiscard]] AlVal xa_air_opt_sb_st_fwd_src() {
  return al_cat("(air-module st_sb_fwd\n", "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n", "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n", "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n", "    (block pre2 () (jump (fwd n)))\n", "    (block fwd ((r13 val)) (jump (join r13)))\n", "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n", "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n", "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n", "    (block hot () (ret r13))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done ((rv val)) (ret rv))))\n");
}

/// AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards.
// local
[[nodiscard]] AlVal xa_air_opt_ll_st_guard_src() {
  return al_cat("(air-module st_ll_guard\n", "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n", "    (attrs (effects read div) loop-opt)\n", "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n", "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n", "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n", "    (attrs (effects read trap div) loop-opt)\n", "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n", "  (func leaf_tot ((n i64)) -> (val)\n", "    (attrs (effects read) total loop-opt)\n", "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n", "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n", "  (func c_nodiv () -> (val)\n", "    (attrs (effects read trap) loop-opt)\n", "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n");
}

/// Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance).
// local
[[nodiscard]] AlVal xa_air_opt_ll_sb_selftest(auto acc) {
  const auto ps = xa_air_parse_str(xa_air_opt_sb_st_fwd_src());
  const auto ms = al_if(al_truthy(al_head(ps)), [&]() { return al_tail(ps); }, [&]() { return nullptr; });
  const auto fs1 = al_if(al_truthy(ms), [&]() { return xa_air_opt_l_str_bypass_fn(al_head(xa_air_mod_funcs(ms))); }, [&]() { return nullptr; });
  const auto ms1 = [&]() -> AlVal {
    if (al_truthy(fs1)) {
      return xa_air_mk_mod(
        xa_air_mod_name(ms),
        xa_air_mod_data(ms),
        al_list(fs1),
        xa_air_mod_attrs(ms)
      );
    } else {
      return nullptr;
    }
  }();
  const auto pl = xa_air_parse_str(xa_air_opt_ll_st_guard_src());
  const auto ml = al_if(al_truthy(al_head(pl)), [&]() { return al_tail(pl); }, [&]() { return nullptr; });
  const auto fl1 = al_if(al_truthy(ml), [&]() { return xa_air_opt_h_inline_leaf_loops_fns(xa_air_mod_funcs(ml), AlMap{}); }, [&]() { return nullptr; });
  const auto ml1 = al_if(al_truthy(fl1), [&]() { return xa_air_mk_mod(xa_air_mod_name(ml), xa_air_mod_data(ml), fl1, xa_air_mod_attrs(ml)); }, [&]() { return nullptr; });
  const auto fc1 = al_if(al_truthy(ml1), [&]() { return xa_air_opt_licm_st_find_fn(ml1, "c_lenof"); }, [&]() { return nullptr; });
  const auto fc2 = al_if(al_truthy(ml1), [&]() { return xa_air_opt_licm_st_find_fn(ml1, "c_nodiv"); }, [&]() { return nullptr; });
  return xa_air_opt_licm_st_fails(
    al_list(
      xa_air_opt_licm_st_check(
        ((!al_is_null(ms1)) && (!al_is_null(al_head(xa_air_verify_mod(ms1))))),
        "sb-peel-fwd-dom"
      ),
      xa_air_opt_licm_st_check(
        ((!al_is_null(ml1)) && (!al_is_null(al_head(xa_air_verify_mod(ml1))))),
        "ll-guard-verify"
      ),
      xa_air_opt_licm_st_check(
        ((!al_is_null(fc1)) && (al_len(xa_air_fn_blocks(fc1)) == int64_t{1})),
        "ll-lenof-reject"
      ),
      xa_air_opt_licm_st_check(
        ((!al_is_null(fc2)) && (!((xa_air_fn_effects(fc2) & int64_t{64}) == int64_t{0}))),
        "ll-div-eff-prop"
      )
    ),
    acc
  );
}

/// True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact.
[[nodiscard]] AlVal xa_air_opt_ll_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto fs = xa_air_v_param_facts(al_head(ps));
    if (al_truthy(xa_air_v_has_fact_p(fs, "unique")) ||
      al_truthy(xa_air_v_has_fact_p(fs, "young")) ||
      al_truthy(xa_air_v_has_fact_p(fs, "consuming")) ||
      al_truthy(xa_air_v_has_fact_p(fs, "noescape")) ||
      al_truthy(xa_air_v_has_fact_p(fs, "len-of"))) {
      return nullptr;
    } else {
      return xa_air_opt_ll_params_ok_p(al_tail(ps));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_pure_rt_p(auto rtn) {
  return (al_equal(rtn, "rt_b_i64_vec_ref") ||
    al_equal(rtn, "rt_b_i32_vec_ref") ||
    al_equal(rtn, "rt_b_i64_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_set") ||
    al_equal(rtn, "rt_fbip_i64_vec_set") ||
    al_equal(rtn, "rt_fbip_i32_vec_set") ||
    al_equal(rtn, "rt_b_i64_vec_len") ||
    al_equal(rtn, "rt_b_i32_vec_len"));
}

/// True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
/// loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
// local
[[nodiscard]] AlVal xa_air_opt_ll_inst_ok_p(auto ins, auto valtbl, auto data_kinds, auto cname, auto vec_ok) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto info = xa_air_op_info(op);
  const auto as = xa_air_inst_args(ins);
  const auto at = xa_air_inst_attrs(ins);
  const auto s_f64_ok = al_and(
    vec_ok,
    [&]() -> AlVal {
      return al_and(
        al_equal(op, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(as),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")),
                [&]() -> AlVal {
                  return xa_air_opt_ll_pure_rt_p(al_str(xa_air_v_op_arg1(al_head(as))));
                }
              );
            }
          );
        }
      );
    }
  );
  return al_and(
    (!al_is_null(info)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_truthy(s_f64_ok)) {
          return al_and(
            (!al_truthy(xa_air_v_is_consuming_p(ins))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "ret-guard")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "noinline")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(at, "caps")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(at, "safepoint")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(xa_air_v_get_attr(at, "cap")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), valtbl)))),
                                            [&]() -> AlVal {
                                              return xa_air_opt_h_inline_data_ok_p(as, data_kinds);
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
        } else {
          return al_and(
            (!al_truthy(xa_air_v_any_call_op_p(op))),
            [&]() -> AlVal {
              return al_and(
                (!(al_equal(op, "h.cons"))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_equal(op, "h.vec.new"))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_equal(op, "h.f64.box"))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_equal(op, "h.clo.new"))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_equal(op, "h.vec.make"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_equal(op, "h.pvec.new"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_equal(op, "l.alloc"))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_equal(op, "l.store"))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_equal(op, "l.storex"))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(al_equal(op, "l.store.wb"))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (!(al_equal(op, "l.tc.store"))),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_equal(op, "l.alloca"))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                ((al_nth(int64_t{4}, info) & int64_t{158}) == int64_t{0}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    ((al_nth(int64_t{5}, info) & int64_t{193}) == int64_t{0}),
                                                                    [&]() -> AlVal {
                                                                      return xa_air_opt_h_inline_inst_ok_p(ins, valtbl, data_kinds, true, cname);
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
      }();
    }
  );
}

/// Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H.
[[nodiscard]] AlVal xa_air_opt_ll_insts_ok_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto data_kinds, auto cname, auto single_p) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(xa_air_opt_ll_inst_ok_p(al_vec_ref(insts, i), valtbl, data_kinds, cname, single_p)))) {
    return nullptr;
  } else {
    return xa_air_opt_ll_insts_ok_p(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      data_kinds,
      cname,
      single_p
    );
  }
}

/// Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject.
// local
[[nodiscard]] AlVal xa_air_opt_ll_blks_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto blkidx, auto data_kinds, auto cname, auto single_p, int64_t ni, int64_t nret, int64_t max_i) {
  if (b >= nb) {
    if (nret >= int64_t{1}) {
      return ni;
    } else {
      return int64_t{-1};
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto k = al_len(insts);
    const auto ni1 = al_fx_add(ni, k);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tm_ok = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_h_inline_data_ok_p(tas, data_kinds),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_air_term_attrs(tm)),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(top, "jump"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(top, "br"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(top, "switch"),
                              [&]() -> AlVal {
                                return al_or(
                                  xa_air_opt_nonuser_trap_p(top, tas),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(top, "ret"),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (xa_list_len(tas) == int64_t{1}),
                                          [&]() -> AlVal {
                                            return xa_air_opt_licm_var_p(al_head(tas));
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
    if ((ni1 <= max_i) &&
      al_truthy(tm_ok) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) &&
      al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) &&
      al_truthy(xa_air_opt_ll_insts_ok_p(insts, int64_t{0}, k, valtbl, data_kinds, cname, single_p))) {
      return xa_air_opt_ll_blks_ok(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        blkidx,
        data_kinds,
        cname,
        single_p,
        ni1,
        al_if(al_equal(top, "ret"), [&]() { return al_fx_add(nret, int64_t{1}); }, [&]() { return nret; }),
        max_i
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module.
// local
[[nodiscard]] AlVal xa_air_opt_ll_cnt_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    return xa_air_opt_ll_cnt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
          const auto nm = al_str(xa_air_v_op_arg1(al_head(as)));
          const auto old = al_get(acc, nm);
          return al_put(acc, nm, al_if(al_is_null(old), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(old, int64_t{1}); }));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Counts direct calls across blocks `b..nb-1` of one function.
// local
[[nodiscard]] AlVal xa_air_opt_ll_cnt_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto a1 = xa_air_opt_ll_cnt_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      acc
    );
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto a2 = [&]() -> AlVal {
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(tas) &&
        al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
        const auto nm = al_str(xa_air_v_op_arg1(al_head(tas)));
        const auto old = al_get(a1, nm);
        return al_put(a1, nm, al_if(al_is_null(old), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(old, int64_t{1}); }));
      } else {
        return a1;
      }
    }();
    return xa_air_opt_ll_cnt_blks(blocks, al_fx_add(b, int64_t{1}), nb, a2);
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_cnt_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_opt_ll_cnt_fns(
      al_tail(fns),
      xa_air_opt_ll_cnt_blks(blks, int64_t{0}, al_len(blks), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_one_lh_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t cnt) {
  if (cnt > int64_t{1}) {
    return nullptr;
  } else if (b >= nb) {
    return true;
  } else {
    return xa_air_opt_ll_one_lh_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; })
    );
  }
}

/// Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
/// `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
// local
[[nodiscard]] AlVal xa_air_opt_ll_build_cands(auto fns, auto data_kinds, auto cnts, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto sites = [&]() -> AlVal {
      const auto c = al_get(cnts, nm);
      if (al_is_null(c)) {
        return int64_t{0};
      } else {
        return c;
      }
    }();
    const auto size_p = al_or(
      xa_air_v_has_attr_p(attrs, "opt-size"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(attrs, "wasm-compact");
      }
    );
    const auto single_p = ((sites == int64_t{1}) &&
      (!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))));
    const auto vec_ok = al_and(
      single_p,
      [&]() -> AlVal {
        return (al_is_null(al_get(data_kinds, al_sym("keep-frames"))) && (!al_truthy(size_p)));
      }
    );
    const auto ok0 = al_and(
      xa_air_opt_licm_tag_p(attrs, "loop-opt"),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_fn_caps(fn), int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}),
                      [&]() -> AlVal {
                        return al_and(
                          (nb >= int64_t{2}),
                          [&]() -> AlVal {
                            return al_and(
                              (nb <= ((al_truthy(single_p) && al_truthy(vec_ok)) ? int64_t{14} : int64_t{8})),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_truthy(size_p) ? (sites == int64_t{1}) : (sites >= int64_t{1})),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_list_len(xa_air_fn_params(fn))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_air_opt_ll_one_lh_p(blocks, int64_t{0}, nb, int64_t{0}),
                                          [&]() -> AlVal {
                                            return (!(al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn)))));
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
    const auto ni = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_opt_ll_blks_ok(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          xa_air_fn_blkidx(fn),
          al_put(data_kinds, al_sym("trap-ok"), true),
          nm,
          vec_ok,
          int64_t{0},
          int64_t{0},
          [&]() -> AlVal {
            if (al_truthy(single_p)) {
              if (al_truthy(vec_ok)) {
                return int64_t{32};
              } else {
                return int64_t{24};
              }
            } else {
              return int64_t{16};
            }
          }()
        );
      } else {
        return int64_t{-1};
      }
    }();
    return xa_air_opt_ll_build_cands(
      al_tail(fns),
      data_kinds,
      cnts,
      al_if((ni >= int64_t{0}), [&]() { return al_put(acc, nm, al_cons(fn, ni)); }, [&]() { return acc; })
    );
  }
}

/// Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact.
// local
[[nodiscard]] AlVal xa_air_opt_ll_arg_facts(auto opnd, auto valtbl, auto blocks) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    if (al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd)))) {
      return al_list("fix");
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("imm-nil"))) {
    return al_list(al_list("tag", int64_t{7}));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto ve = xa_air_v_val_entry(vn, valtbl);
    const auto fs = al_if(al_is_null(ve), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ve); });
    const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
    if (al_is_int(b) && (b >= int64_t{0}) && al_is_int(idx) && (idx >= int64_t{0})) {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
      const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto pf = [&]() -> AlVal {
        if (al_equal(op, "call.rt") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
          const auto rn = al_str(xa_air_v_op_arg1(al_head(as)));
          if (al_equal(rn, "rt_b_bytes_find_byte") ||
            al_equal(rn, "rt_b_bytes_skip_ws") ||
            al_equal(rn, "rt_b_bytes_scan_atom") ||
            al_equal(rn, "rt_b_bytes_find_json_special")) {
            return "fix";
          } else if (al_equal(rn, "rt_fbip_f64_vec_set") || al_equal(rn, "rt_b_f64_vec_set")) {
            return al_list("kind", "f64-vec");
          } else if (al_equal(rn, "rt_fbip_f32_vec_set") || al_equal(rn, "rt_b_f32_vec_set")) {
            return al_list("kind", "f32-vec");
          } else if (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set")) {
            return al_list("kind", "i64-vec");
          } else if (al_equal(rn, "rt_fbip_i32_vec_set") || al_equal(rn, "rt_b_i32_vec_set")) {
            return al_list("kind", "i32-vec");
          } else if (al_equal(rn, "rt_fbip_u8_vec_set") || al_equal(rn, "rt_b_u8_vec_set")) {
            return al_list("kind", "u8-vec");
          } else {
            return xa_air_opt_h_def_proven_fact(op, as);
          }
        } else if (al_equal(op, "h.const") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
          al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(as))))) {
          return al_list("range", xa_air_v_op_arg1(al_head(as)), xa_air_v_op_arg1(al_head(as)));
        } else if (al_equal(op, "l.fix.word") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(as)))) &&
          ((xa_air_v_op_arg1(al_head(as)) & int64_t{7}) == int64_t{0}) &&
          al_truthy(xa_air_l_fixnum_fits(al_div(xa_air_v_op_arg1(al_head(as)), int64_t{8})))) {
          const auto kv = al_div(xa_air_v_op_arg1(al_head(as)), int64_t{8});
          return al_list("range", kv, kv);
        } else if (al_equal(op, "l.fix.word") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
          al_truthy(xa_air_opt_r16_fixword_i32_p(xa_air_v_op_arg1(al_head(as)), valtbl, blocks))) {
          return al_list("range", int64_t{-2147483648}, int64_t{2147483647});
        } else if (al_truthy(xa_air_opt_r16_fixword_tag0_p(ins))) {
          return "fix";
        } else {
          return xa_air_opt_h_def_proven_fact(op, as);
        }
      }();
      const auto fs1 = al_if(al_is_null(pf), [&]() { return fs; }, [&]() { return xa_air_opt_facts_add(fs, pf); });
      if (al_is_pair(pf) && al_equal(al_head(pf), "range")) {
        return xa_air_opt_facts_add(fs1, "fix");
      } else {
        return fs1;
      }
    } else {
      return fs;
    }
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_facts_cover_p(auto need, auto have) {
  if (al_is_null(need)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_facts_sub_p(al_list(al_head(need)), have))) {
    return xa_air_opt_ll_facts_cover_p(al_tail(need), have);
  } else if (al_is_pair(al_head(need)) &&
    al_equal(al_str(al_head(al_head(need))), "range") &&
    (xa_list_len(al_head(need)) == int64_t{3})) {
    const auto hr = xa_air_opt_bw_range_fact(have);
    if ((!al_is_null(hr)) &&
      (al_nth(int64_t{1}, al_head(need)) <= al_head(hr)) &&
      (al_tail(hr) <= al_nth(int64_t{2}, al_head(need)))) {
      return xa_air_opt_ll_facts_cover_p(al_tail(need), have);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_args_ok_p(auto cargs, auto cparams, auto valtbl, auto blocks) {
  if (al_is_null(cargs) && al_is_null(cparams)) {
    return true;
  } else if (al_is_null(cargs) || al_is_null(cparams)) {
    return nullptr;
  } else {
    const auto a = al_head(cargs);
    const auto p = al_head(cparams);
    const auto aty = xa_air_v_op_type(a, valtbl);
    const auto pfs = xa_air_v_param_facts(p);
    if ((!al_is_null(aty)) &&
      al_truthy(xa_air_type_eq_p(aty, xa_air_v_param_type(p))) &&
      (al_is_null(pfs) ||
        al_truthy(xa_air_opt_ll_facts_cover_p(pfs, xa_air_opt_ll_arg_facts(a, valtbl, blocks))))) {
      return xa_air_opt_ll_args_ok_p(al_tail(cargs), al_tail(cparams), valtbl, blocks);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_rets_cover_p(std::vector<AlVal> cblocks, int64_t b, int64_t nb, auto cvaltbl, auto need_facts) {
  if (al_is_null(need_facts) || (b >= nb)) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(cblocks, b));
    if ((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")) {
      if (al_truthy(xa_air_opt_ll_facts_cover_p(
        need_facts,
        xa_air_opt_ll_arg_facts(al_head(xa_air_term_args(tm)), cvaltbl, cblocks)
      ))) {
        return xa_air_opt_ll_rets_cover_p(cblocks, al_fx_add(b, int64_t{1}), nb, cvaltbl, need_facts);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_ll_rets_cover_p(cblocks, al_fx_add(b, int64_t{1}), nb, cvaltbl, need_facts);
    }
  }
}

/// Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
[[nodiscard]] AlVal xa_air_opt_ll_find_free(int64_t k, auto used_m) {
  const auto pfx = al_cat("ll", al_str(k), "#");
  if (al_has(used_m, pfx)) {
    return xa_air_opt_ll_find_free(al_fx_add(k, int64_t{1}), used_m);
  } else {
    return pfx;
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_pick_pfx(int64_t k, auto blkidx, auto valtbl) {
  return xa_air_opt_ll_find_free(
    k,
    xa_air_r5_ll_used_pfx(valtbl, xa_air_r5_ll_used_pfx(blkidx, AlMap{}))
  );
}

/// Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`.
[[nodiscard]] AlVal xa_air_opt_ll_ren_maps(std::vector<AlVal> cblocks, int64_t b, int64_t nb, auto pfx, auto vren, auto bren) {
  if (b >= nb) {
    return al_cons(vren, bren);
  } else {
    const auto blk = al_vec_ref(cblocks, b);
    const auto v1 = xa_air_opt_ll_ren_ps(xa_air_blk_params(blk), pfx, vren);
    const auto v2 = xa_air_opt_ll_ren_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      pfx,
      v1
    );
    return xa_air_opt_ll_ren_maps(
      cblocks,
      al_fx_add(b, int64_t{1}),
      nb,
      pfx,
      v2,
      al_put(bren, xa_air_blk_name(blk), al_cat(pfx, xa_air_blk_name(blk)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_ren_ps(auto ps, auto pfx, auto vren) {
  if (al_is_null(ps)) {
    return vren;
  } else {
    const auto nm = al_head(al_head(ps));
    return xa_air_opt_ll_ren_ps(
      al_tail(ps),
      pfx,
      al_put(vren, nm, al_list(al_sym("var"), al_cat(pfx, nm)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_ren_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto pfx, auto vren) {
  if (i >= n) {
    return vren;
  } else {
    return xa_air_opt_ll_ren_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      xa_air_opt_ll_ren_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren)
    );
  }
}

/// Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`.
[[nodiscard]] AlVal xa_air_opt_ll_prep_args(auto cargs, auto cparams, auto pfx, int64_t j, auto src, auto ops_acc, auto ins_acc) {
  if (al_is_null(cargs)) {
    return al_cons(al_reverse(ops_acc), al_reverse(ins_acc));
  } else {
    const auto a = al_head(cargs);
    const auto pty = al_str(xa_air_v_param_type(al_head(cparams)));
    if ((!al_truthy(xa_air_opt_licm_var_p(a))) && al_equal(pty, "val")) {
      const auto tn = al_cat(pfx, "a", al_str(j));
      const auto pf = xa_air_opt_h_def_proven_fact("h.const", al_list(a));
      const auto ci = xa_air_mk_inst(
        al_list(al_list(tn, "val")),
        "h.const",
        al_list(a),
        al_if(al_is_null(pf), [&]() { return nullptr; }, [&]() { return al_list(pf); }),
        src,
        nullptr
      );
      return xa_air_opt_ll_prep_args(
        al_tail(cargs),
        al_tail(cparams),
        pfx,
        al_fx_add(j, int64_t{1}),
        src,
        al_cons(al_list(al_sym("var"), tn), ops_acc),
        al_cons(ci, ins_acc)
      );
    } else {
      return xa_air_opt_ll_prep_args(
        al_tail(cargs),
        al_tail(cparams),
        pfx,
        al_fx_add(j, int64_t{1}),
        src,
        al_cons(a, ops_acc),
        ins_acc
      );
    }
  }
}

/// Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty.
// local
[[nodiscard]] AlVal xa_air_opt_ll_clone_blks(std::vector<AlVal> cblocks, int64_t b, int64_t nb, auto vren, auto bren, auto post_name, auto call_src, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(cblocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
    const auto tsrc = [&]() -> AlVal {
      const auto s = xa_air_term_src(tm);
      if (al_is_null(s)) {
        return call_src;
      } else {
        return s;
      }
    }();
    const auto ntm = [&]() -> AlVal {
      if (al_equal(top, "ret") && (al_len(post_name) > int64_t{0})) {
        const auto rv = xa_air_opt_bw_ren_op(al_head(xa_air_term_args(tm)), vren, bren);
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), post_name, al_list(rv))),
          tsrc,
          nullptr
        );
      } else {
        return xa_air_opt_bw_ren_term(tm, vren, bren, "", nullptr);
      }
    }();
    const auto nblk = xa_air_mk_blk(
      int64_t{-1},
      al_get(bren, xa_air_blk_name(blk)),
      xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, nullptr),
      xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), int64_t{0}, vren, bren, nullptr),
      ntm,
      xa_air_blk_attrs(blk)
    );
    return xa_air_opt_ll_clone_blks(
      cblocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vren,
      bren,
      post_name,
      call_src,
      al_cons(nblk, acc)
    );
  }
}

/// Copies instructions `insts[i..end)` into a fresh vector.
// local
[[nodiscard]] AlVal xa_air_opt_ll_vec_slice(std::vector<AlVal> insts, int64_t i, int64_t end, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_ll_vec_slice(
      insts,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(al_vec_ref(insts, i), acc)
    );
  }
}

/// Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`).
[[nodiscard]] AlVal xa_air_opt_ll_merge_eff(auto fn, auto cfn) {
  const auto fe = [&]() -> AlVal {
    const auto e = xa_air_fn_effects(fn);
    if (al_is_int(e)) {
      return e;
    } else {
      return int64_t{0};
    }
  }();
  const auto ce = [&]() -> AlVal {
    const auto e = xa_air_fn_effects(cfn);
    if (al_is_int(e)) {
      return e;
    } else {
      return int64_t{0};
    }
  }();
  const auto dv = (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "total")) ? int64_t{0} : int64_t{64});
  const auto ne = (fe | (ce | dv));
  if (ne == fe) {
    return fn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      ne,
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_fn_attrs(fn)
    );
  }
}

/// Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
/// every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
// local
[[nodiscard]] AlVal xa_air_opt_ll_eff_ok_p(auto cfn, int64_t ceff) {
  const auto e = [&]() -> AlVal {
    const auto v = xa_air_fn_effects(cfn);
    if (al_is_int(v)) {
      return v;
    } else {
      return int64_t{0};
    }
  }();
  return (((e & int64_t{30}) == int64_t{0}) || ((e & ceff) == e));
}

/// Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
/// Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_ll_find_in_blk(int64_t b, auto caller_nm, auto caller_rets, int64_t ceff, std::vector<AlVal> blocks, auto valtbl, auto cands, int64_t budget, int64_t nb, int64_t max_nb) {
  const auto blk = al_vec_ref(blocks, b);
  const auto insts = xa_air_blk_insts(blk);
  const auto hit = xa_air_opt_ll_find_inst(
    insts,
    int64_t{0},
    al_len(insts),
    b,
    caller_nm,
    ceff,
    blocks,
    valtbl,
    cands,
    budget,
    nb,
    max_nb
  );
  if (!al_is_null(hit)) {
    return hit;
  } else {
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) || (!al_is_null(xa_air_term_attrs(tm)))) {
      return nullptr;
    } else {
      const auto top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(tas) &&
        al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
        const auto cnm = al_str(xa_air_v_op_arg1(al_head(tas)));
        const auto cent = al_if(al_equal(cnm, caller_nm), [&]() { return nullptr; }, [&]() { return al_get(cands, cnm); });
        if ((!al_is_null(cent)) &&
          (al_tail(cent) <= budget) &&
          al_truthy(xa_air_opt_ll_eff_ok_p(al_head(cent), ceff)) &&
          (al_fx_add(nb, al_len(xa_air_fn_blocks(al_head(cent)))) <= max_nb) &&
          al_equal(caller_rets, xa_air_fn_rets(al_head(cent))) &&
          al_truthy(xa_air_opt_ll_args_ok_p(al_tail(tas), xa_air_fn_params(al_head(cent)), valtbl, blocks))) {
          return al_list(al_sym("tc"), b, int64_t{-1}, al_head(cent), al_tail(cent));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`.
// local
[[nodiscard]] AlVal xa_air_opt_ll_find_inst(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto caller_nm, int64_t ceff, std::vector<AlVal> blocks, auto valtbl, auto cands, int64_t budget, int64_t nb, int64_t max_nb) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi")) &&
      al_truthy(xa_air_ipa_call_ok_p(ins, valtbl))) {
      const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
      const auto cent = al_if(al_equal(cnm, caller_nm), [&]() { return nullptr; }, [&]() { return al_get(cands, cnm); });
      const auto cfn = al_if(al_is_null(cent), [&]() { return nullptr; }, [&]() { return al_head(cent); });
      const auto cblks = al_if(al_is_null(cfn), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(cfn); });
      if ((!al_is_null(cfn)) &&
        (al_tail(cent) <= budget) &&
        al_truthy(xa_air_opt_ll_eff_ok_p(cfn, ceff)) &&
        (al_fx_add(nb, al_fx_add(al_len(cblks), int64_t{1})) <= max_nb) &&
        al_truthy(xa_air_opt_h_inline_dsts_match_p(ds, xa_air_fn_rets(cfn))) &&
        al_truthy(xa_air_opt_ll_params_ok_p(
          al_list(
            al_list(
              xa_air_v_dst_name(al_head(ds)),
              xa_air_v_dst_type(al_head(ds)),
              xa_air_inst_facts(ins)
            )
          )
        )) &&
        al_truthy(xa_air_opt_ll_args_ok_p(al_tail(as), xa_air_fn_params(cfn), valtbl, blocks)) &&
        al_truthy(xa_air_r19ll_rets_cover_p(
          cfn,
          cblks,
          al_tail(as),
          valtbl,
          blocks,
          xa_air_inst_facts(ins)
        ))) {
        return al_list(al_sym("call"), b, i, cfn, al_tail(cent));
      } else {
        return xa_air_opt_ll_find_inst(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          caller_nm,
          ceff,
          blocks,
          valtbl,
          cands,
          budget,
          nb,
          max_nb
        );
      }
    } else {
      return xa_air_opt_ll_find_inst(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        caller_nm,
        ceff,
        blocks,
        valtbl,
        cands,
        budget,
        nb,
        max_nb
      );
    }
  }
}

/// Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap.
[[nodiscard]] AlVal xa_air_opt_ll_find_site_ex(int64_t b, int64_t nb, auto caller_nm, auto caller_rets, int64_t ceff, std::vector<AlVal> blocks, auto valtbl, auto cands, int64_t budget, int64_t max_nb, auto hot_only_p) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto hit = [&]() -> AlVal {
      if (al_truthy(hot_only_p) &&
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))) {
        return nullptr;
      } else {
        return xa_air_opt_ll_find_in_blk(
          b,
          caller_nm,
          caller_rets,
          ceff,
          blocks,
          valtbl,
          cands,
          budget,
          nb,
          max_nb
        );
      }
    }();
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_opt_ll_find_site_ex(
        al_fx_add(b, int64_t{1}),
        nb,
        caller_nm,
        caller_rets,
        ceff,
        blocks,
        valtbl,
        cands,
        budget,
        max_nb,
        hot_only_p
      );
    }
  }
}

/// Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout.
[[nodiscard]] AlVal xa_air_opt_ll_splice_blks(std::vector<AlVal> blocks, int64_t i, int64_t nb, int64_t b, auto new_b, auto extra, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == b) {
    return xa_air_opt_ll_splice_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      b,
      new_b,
      extra,
      xa_air_opt_bw_rev_onto(extra, al_cons(new_b, acc))
    );
  } else {
    return xa_air_opt_ll_splice_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      b,
      new_b,
      extra,
      al_cons(al_vec_ref(blocks, i), acc)
    );
  }
}

/// Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function.
[[nodiscard]] AlVal xa_air_opt_ll_apply_pub(auto fn, auto hit) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto kind = al_nth(int64_t{0}, hit);
  const auto b = al_nth(int64_t{1}, hit);
  const auto k = al_nth(int64_t{2}, hit);
  const auto cfn = al_nth(int64_t{3}, hit);
  const auto cblocks = xa_air_fn_blocks(cfn);
  const auto cnb = al_len(cblocks);
  const auto blk = al_vec_ref(blocks, b);
  const auto insts = xa_air_blk_insts(blk);
  const auto pfx = xa_air_opt_ll_pick_pfx(int64_t{0}, blkidx, valtbl);
  const auto rm = xa_air_opt_ll_ren_maps(cblocks, int64_t{0}, cnb, pfx, AlMap{}, AlMap{});
  const auto vren = al_head(rm);
  const auto bren = al_tail(rm);
  const auto centry = al_get(bren, xa_air_blk_name(al_at_c<0>(cblocks)));
  if (al_eq(kind, al_sym("tc"))) {
    const auto tm = xa_air_blk_term(blk);
    const auto tsrc = xa_air_term_src(tm);
    const auto pa = xa_air_opt_ll_prep_args(
      al_tail(xa_air_term_args(tm)),
      xa_air_fn_params(cfn),
      pfx,
      int64_t{0},
      tsrc,
      nullptr,
      nullptr
    );
    const auto ninsts = al_if(al_is_null(al_tail(pa)), [&]() { return insts; }, [&]() { return xa_air_opt_licm_vec_append(insts, int64_t{0}, al_len(insts), al_tail(pa), nullptr); });
    const auto ntm = xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), centry, al_head(pa))),
      tsrc,
      nullptr
    );
    const auto nblk = xa_air_mk_blk(
      int64_t{-1},
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      ninsts,
      ntm,
      xa_air_blk_attrs(blk)
    );
    const auto cblks = xa_air_opt_ll_clone_blks(cblocks, int64_t{0}, cnb, vren, bren, "", tsrc, nullptr);
    return xa_air_opt_ll_merge_eff(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_ll_splice_blks(blocks, int64_t{0}, nb, b, nblk, cblks, nullptr)
      ),
      cfn
    );
  } else {
    const auto ins = al_vec_ref(insts, k);
    const auto csrc = xa_air_inst_src(ins);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto dfacts = xa_air_inst_facts(ins);
    const auto pdef = al_if(al_is_null(dfacts), [&]() { return al_list(xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)); }, [&]() { return al_list(xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts); });
    const auto pa = xa_air_opt_ll_prep_args(
      al_tail(xa_air_inst_args(ins)),
      xa_air_fn_params(cfn),
      pfx,
      int64_t{0},
      csrc,
      nullptr,
      nullptr
    );
    const auto pre0 = xa_air_opt_ll_vec_slice(insts, int64_t{0}, k, nullptr);
    const auto prei = al_if(al_is_null(al_tail(pa)), [&]() { return pre0; }, [&]() { return xa_air_opt_licm_vec_append(pre0, int64_t{0}, al_len(pre0), al_tail(pa), nullptr); });
    const auto post_nm = al_cat(pfx, "post");
    const auto pre_blk = xa_air_mk_blk(
      int64_t{-1},
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      prei,
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), centry, al_head(pa))),
        csrc,
        nullptr
      ),
      xa_air_blk_attrs(blk)
    );
    const auto post_blk = xa_air_mk_blk(
      int64_t{-1},
      post_nm,
      al_list(pdef),
      xa_air_opt_ll_vec_slice(insts, al_fx_add(k, int64_t{1}), al_len(insts), nullptr),
      xa_air_blk_term(blk),
      nullptr
    );
    const auto cblks = xa_air_opt_ll_clone_blks(cblocks, int64_t{0}, cnb, vren, bren, post_nm, csrc, nullptr);
    return xa_air_opt_ll_merge_eff(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_ll_splice_blks(
          blocks,
          int64_t{0},
          nb,
          b,
          pre_blk,
          xa_append_fast(cblks, al_list(post_blk)),
          nullptr
        )
      ),
      cfn
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_fn_loop(auto fn, auto cands, int64_t rem, int64_t budget) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto ceff = [&]() -> AlVal {
    const auto v = xa_air_fn_effects(fn);
    if (al_is_int(v)) {
      return v;
    } else {
      return int64_t{0};
    }
  }();
  if ((rem <= int64_t{0}) || (budget <= int64_t{0}) || (nb > int64_t{190})) {
    return fn;
  } else {
    const auto hit = xa_air_opt_ll_find_site_ex(
      int64_t{0},
      nb,
      xa_air_fn_name(fn),
      xa_air_fn_rets(fn),
      ceff,
      blocks,
      xa_air_fn_valtbl(fn),
      cands,
      budget,
      int64_t{220},
      nullptr
    );
    if (al_is_null(hit)) {
      return fn;
    } else {
      return xa_air_opt_ll_fn_loop(
        xa_air_opt_ll_apply_pub(fn, hit),
        cands,
        al_fx_sub(rem, int64_t{1}),
        al_fx_sub(budget, al_nth(int64_t{4}, hit))
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_ll_map_fns(auto fns, auto cands, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nfn = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt")) &&
        (!al_truthy(xa_air_ipa_top_init_p(fn))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "pure")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "noalloc")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "total")))) &&
        (!(al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, al_len(blocks)))))) {
        return xa_air_opt_ll_fn_loop(fn, cands, int64_t{8}, int64_t{140});
      } else {
        return fn;
      }
    }();
    return xa_air_opt_ll_map_fns(al_tail(fns), cands, al_cons(nfn, acc));
  }
}

/// Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!).
// local
[[nodiscard]] AlVal xa_air_opt_ll_cnt_live_fns(auto fns, auto ref_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto live = al_or(
      al_has(ref_m, nm),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_has_attr_p(at, "entry"),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_has_attr_p(at, "ffi-export"),
              [&]() -> AlVal {
                return ((!(al_truthy(xa_air_v_has_attr_p(at, "mod-local")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "closed-world")))));
              }
            );
          }
        );
      }
    );
    return xa_air_opt_ll_cnt_live_fns(
      al_tail(fns),
      ref_m,
      [&]() -> AlVal {
        if (al_truthy(live)) {
          const auto blks = xa_air_fn_blocks(fn);
          return xa_air_opt_ll_cnt_blks(blks, int64_t{0}, al_len(blks), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_ll_round(auto fns, auto data_kinds) {
  const auto ref_m = xa_air_r7m_ref_fns(fns, AlMap{});
  const auto cnts = xa_air_opt_ll_cnt_live_fns(fns, ref_m, AlMap{});
  const auto cands = xa_air_opt_ll_build_cands(fns, data_kinds, cnts, AlMap{});
  if (al_len(cands) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_opt_ll_map_fns(fns, cands, nullptr);
  }
}

[[nodiscard]] AlVal xa_air_opt_h_inline_leaf_loops_fns(auto fns, auto data_kinds) {
  const auto f1 = xa_air_opt_ll_round(fns, data_kinds);
  const auto f2 = al_if(al_eq(f1, fns), [&]() { return fns; }, [&]() { return xa_air_opt_ll_round(f1, data_kinds); });
  return xa_air_opt_h_fuse_mutual_tc_fns(f2, data_kinds);
}

/// Recognizes a plain scalar instruction whose only destination is the requested SSA name.
// local
[[nodiscard]] AlVal xa_air_opt_l_guard_def_p(auto ins, auto name, auto op, auto ty) {
  const auto ds = xa_air_inst_dsts(ins);
  return (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(xa_air_v_dst_name(al_head(ds)), name) &&
    al_equal(xa_air_v_dst_type(al_head(ds)), ty) &&
    al_equal(xa_air_inst_op(ins), op) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)));
}

/// Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user.
// local
[[nodiscard]] AlVal xa_air_opt_l_pair_first_rewrite(auto b, auto p, auto pi, auto pn, auto pa, auto n, auto s, auto si, auto st, auto blocks, auto blkidx, auto valtbl, auto nil_test) {
  const auto sn = al_len(si);
  const auto ma = al_at(si, al_fx_sub(sn, int64_t{2}));
  const auto te = al_at(si, al_fx_sub(sn, int64_t{1}));
  const auto sa = xa_air_term_args(st);
  const auto m = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ma));
  const auto c = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(te));
  const auto err = al_nth(int64_t{2}, sa);
  const auto err_id = al_get(blkidx, xa_air_v_op_arg1(err));
  if (al_is_pair(m) &&
    al_equal(al_tail(m), int64_t{7}) &&
    al_is_pair(c) &&
    al_equal(al_tail(c), int64_t{1}) &&
    al_truthy([&]() -> AlVal {
      if (sn == int64_t{2}) {
        return al_equal(al_head(m), al_head(n));
      } else {
        const auto v = al_at_c<0>(si);
        const auto pv = al_at(pi, al_fx_sub(pn, int64_t{2}));
        return al_and(
          xa_air_opt_l_guard_def_p(v, al_head(m), "l.val.bits", "i64"),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_l_guard_def_p(pv, al_head(n), "l.val.bits", "i64"),
              [&]() -> AlVal {
                return al_equal(xa_air_inst_args(v), xa_air_inst_args(pv));
              }
            );
          }
        );
      }
    }()) &&
    al_equal(xa_air_v_val_type(al_head(n), valtbl), "i64") &&
    al_truthy(xa_air_opt_l_guard_def_p(ma, al_head(c), "l.and", "i64")) &&
    al_eq(xa_air_v_op_tag(al_head(sa)), al_sym("var")) &&
    al_truthy(xa_air_opt_l_guard_def_p(te, xa_air_v_op_arg1(al_head(sa)), "l.eq", "b1")) &&
    (!al_is_null(err_id)) &&
    (err_id > int64_t{0}) &&
    (!(err_id == b)) &&
    (!(al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sa)), xa_air_v_op_arg1(err)))) &&
    al_truthy([&]() -> AlVal {
      const auto eb = al_at(blocks, err_id);
      return ((al_len(xa_air_blk_insts(eb)) == int64_t{0}) &&
        al_equal(xa_air_term_op(xa_air_blk_term(eb)), "trap") &&
        al_equal(xa_air_term_args(xa_air_blk_term(eb)), sexp(sexp(al_sym("imm-sym"), "pair"))));
    }()) &&
    al_truthy([&]() -> AlVal {
      const auto name = xa_air_v_op_arg1(al_head(pa));
      return al_equal(al_get(xa_air_opt_l_fd_count_want(
        blocks,
        int64_t{0},
        al_len(blocks),
        al_put(AlMap{}, name, true),
        AlMap{}
      ), name), int64_t{1});
    }())) {
    const auto src = xa_air_term_src(st);
    const auto si1 = std::vector<AlVal>{nil_test};
    const auto pi1 = xa_air_list_to_vec(
      al_reverse(xa_air_opt_vec_to_rev_list(
        si,
        int64_t{0},
        sn,
        xa_air_opt_vec_to_rev_list(pi, int64_t{0}, al_fx_sub(pn, int64_t{1}), nullptr)
      ))
    );
    const auto pt1 = xa_air_mk_term(
      "br",
      al_list(al_head(sa), al_nth(int64_t{1}, sa), al_nth(int64_t{2}, pa)),
      src,
      nullptr
    );
    const auto st1 = xa_air_mk_term("br", al_list(al_head(pa), al_nth(int64_t{1}, pa), err), src, nullptr);
    const auto p1 = xa_air_mk_blk(
      b,
      xa_air_blk_name(p),
      xa_air_blk_params(p),
      pi1,
      pt1,
      xa_air_blk_attrs(p)
    );
    const auto s1 = xa_air_mk_blk(xa_air_blk_id(s), xa_air_blk_name(s), nullptr, si1, st1, al_list("cold"));
    return al_list(p1, xa_air_blk_id(s), s1);
  } else {
    return nullptr;
  }
}

/// Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_pair_first_blk(auto b, auto blocks, auto blkidx, auto in_cnt, auto valtbl) {
  const auto p = al_at(blocks, b);
  const auto pi = xa_air_blk_insts(p);
  const auto pn = al_len(pi);
  const auto pt = xa_air_blk_term(p);
  if ((pn >= int64_t{2}) &&
    al_equal(xa_air_term_op(pt), "br") &&
    al_is_null(xa_air_term_attrs(pt)) &&
    al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(p), "loop-header"))) {
    const auto pa = xa_air_term_args(pt);
    const auto nil_test = al_at(pi, al_fx_sub(pn, int64_t{1}));
    const auto n = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(al_head(pa)), al_sym("var")) &&
        al_truthy(xa_air_opt_l_guard_def_p(nil_test, xa_air_v_op_arg1(al_head(pa)), "l.eq", "b1"))) {
        return xa_air_opt_l_kgf_var_imm(xa_air_inst_args(nil_test));
      } else {
        return nullptr;
      }
    }();
    const auto second = al_nth(int64_t{2}, pa);
    const auto sid = [&]() -> AlVal {
      if (al_is_pair(n) &&
        al_equal(al_tail(n), int64_t{7}) &&
        al_is_null(xa_air_v_op_arg2(second)) &&
        (!(al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, pa)), xa_air_v_op_arg1(second))))) {
        return al_get(blkidx, xa_air_v_op_arg1(second));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(sid)) &&
      (sid > int64_t{0}) &&
      (!(sid == b)) &&
      al_equal(al_get(in_cnt, sid), int64_t{1})) {
      const auto s = al_at(blocks, sid);
      const auto si = xa_air_blk_insts(s);
      const auto st = xa_air_blk_term(s);
      if (((al_len(si) == int64_t{2}) || (al_len(si) == int64_t{3})) &&
        al_is_null(xa_air_blk_params(s)) &&
        al_is_null(xa_air_blk_attrs(s)) &&
        al_equal(xa_air_term_op(st), "br") &&
        al_is_null(xa_air_term_attrs(st))) {
        return xa_air_opt_l_pair_first_rewrite(
          b,
          p,
          pi,
          pn,
          pa,
          n,
          s,
          si,
          st,
          blocks,
          blkidx,
          valtbl,
          nil_test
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

/// Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_l_pair_first_loop(auto b, auto nb, auto blocks, auto blkidx, auto in_cnt, auto valtbl, auto acc) {
  if (b >= nb) {
    if (al_len(acc) == int64_t{0}) {
      return nullptr;
    } else {
      return acc;
    }
  } else {
    const auto r = al_if(al_has(acc, b), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_pair_first_blk(b, blocks, blkidx, in_cnt, valtbl); });
    return xa_air_opt_l_pair_first_loop(
      al_fx_add(b, int64_t{1}),
      nb,
      blocks,
      blkidx,
      in_cnt,
      valtbl,
      al_if(((!al_is_null(r)) && (!(al_has(acc, al_nth(int64_t{1}, r))))), [&]() { return al_put(al_put(acc, b, al_nth(int64_t{0}, r)), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r)); }, [&]() { return acc; })
    );
  }
}

/// Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first.
[[nodiscard]] AlVal xa_air_opt_l_pair_first(auto blocks, auto blkidx, auto in_cnt, auto valtbl) {
  return xa_air_opt_l_pair_first_loop(
    int64_t{0},
    al_len(blocks),
    blocks,
    blkidx,
    in_cnt,
    valtbl,
    AlMap{}
  );
}

/// Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_defs_is(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    return xa_air_opt_sb_defs_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_put(acc, xa_air_v_dst_name(al_head(ds)), al_cons(b, ins)); }, [&]() { return acc; })
    );
  }
}

/// Walks blocks `b..nb-1` collecting single-result instruction definitions.
// local
[[nodiscard]] AlVal xa_air_opt_sb_defs_bs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_sb_defs_bs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_sb_defs_is(insts, int64_t{0}, al_len(insts), b, acc)
    );
  }
}

/// True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_str_len_p(auto ln, auto s_nm, auto def_m) {
  const auto e = al_get(def_m, ln);
  if (al_is_null(e)) {
    return nullptr;
  } else {
    const auto ins = al_tail(e);
    const auto as = xa_air_inst_args(ins);
    return al_and(
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(as) == int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_nth(int64_t{0}, as)),
              [&]() -> AlVal {
                return al_and(
                  al_eq(al_head(al_nth(int64_t{0}, as)), al_sym("imm-type")),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "i64"),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)),
                          [&]() -> AlVal {
                            return (al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), s_nm) &&
                              al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, as)), int64_t{6}));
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
}

/// True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length.
// local
[[nodiscard]] AlVal xa_air_opt_sb_ult_len_p(auto cn, auto idx_nm, auto s_nm, auto def_m) {
  const auto e = al_get(def_m, cn);
  if (al_is_null(e)) {
    return nullptr;
  } else {
    const auto ins = al_tail(e);
    const auto as = xa_air_inst_args(ins);
    return al_and(
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.ult"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(as) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), idx_nm),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)),
                      [&]() -> AlVal {
                        return xa_air_opt_sb_str_len_p(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), s_nm, def_m);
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

/// True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_fix_chk_p(auto cn, auto bits_nm, auto def_m) {
  const auto e = al_get(def_m, cn);
  if (al_is_null(e)) {
    return nullptr;
  } else {
    const auto ins = al_tail(e);
    const auto as = xa_air_inst_args(ins);
    return al_and(
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(as) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)), int64_t{0}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto me = al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{0}, as)));
                      return al_and(
                        (!al_is_null(me)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(me))), "l.and"),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto mas = xa_air_inst_args(al_tail(me));
                                return al_and(
                                  (xa_list_len(mas) == int64_t{2}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_air_opt_licm_var_p(al_nth(int64_t{0}, mas)),
                                      [&]() -> AlVal {
                                        return (al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, mas)), bits_nm) &&
                                          al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, mas)), int64_t{7}));
                                      }
                                    );
                                  }
                                );
                              }();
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
        );
      }
    );
  }
}

/// True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`).
// local
[[nodiscard]] AlVal xa_air_opt_sb_dom_true_p(int64_t b, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto kind, auto a, auto b_arg, int64_t steps) {
  const auto p = al_get(idom, b);
  if (al_is_null(p) || (p == b) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, p));
    const auto hit = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_get(preds_m, b), al_list(p)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto tas = xa_air_term_args(tm);
                  const auto c = al_nth(int64_t{0}, tas);
                  const auto tr = al_nth(int64_t{1}, tas);
                  const auto fr = al_nth(int64_t{2}, tas);
                  return al_and(
                    xa_air_opt_licm_var_p(c),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_loop_ref_p(tr),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_opt_loop_ref_p(fr),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_get(blkidx, al_nth(int64_t{1}, tr)), b),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_equal(al_get(blkidx, al_nth(int64_t{1}, fr)), b))),
                                    [&]() -> AlVal {
                                      return al_if(al_eq(kind, al_sym("ult")), [&]() { return xa_air_opt_sb_ult_len_p(al_nth(int64_t{1}, c), a, b_arg, def_m); }, [&]() { return xa_air_opt_sb_fix_chk_p(al_nth(int64_t{1}, c), a, def_m); });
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
        );
      }
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xa_air_opt_sb_dom_true_p(
        p,
        blocks,
        blkidx,
        preds_m,
        idom,
        def_m,
        kind,
        a,
        b_arg,
        al_fx_sub(steps, int64_t{1})
      );
    }
  }
}

/// True when `vn` is proven a fixnum at block `b`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_proven_fix_p(auto vn, auto bits_nm, int64_t b, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl) {
  return al_or(
    xa_air_v_has_fact_p(xa_air_opt_licm_facts_of(vn, valtbl), "fix"),
    [&]() -> AlVal {
      return xa_air_opt_sb_dom_true_p(
        b,
        blocks,
        blkidx,
        preds_m,
        idom,
        def_m,
        al_sym("fix"),
        bits_nm,
        nullptr,
        int64_t{8}
      );
    }
  );
}

/// Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_match_idx(auto arg_nm, auto idx_nm, int64_t b, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl) {
  const auto ie = al_get(def_m, idx_nm);
  if (al_is_null(ie)) {
    return nullptr;
  } else {
    const auto iins = al_tail(ie);
    const auto iop = xa_air_opt_licm_opstr(xa_air_inst_op(iins));
    const auto ias = xa_air_inst_args(iins);
    if (al_equal(iop, "l.sar") &&
      (xa_list_len(ias) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, ias))) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ias)), int64_t{3})) {
      const auto bnm = al_nth(int64_t{1}, al_nth(int64_t{0}, ias));
      const auto be = al_get(def_m, bnm);
      if ((!al_is_null(be)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(be))), "l.val.bits") &&
        al_truthy([&]() -> AlVal {
          const auto bas = xa_air_inst_args(al_tail(be));
          return al_and(
            (xa_list_len(bas) == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_var_p(al_head(bas)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{1}, al_head(bas)), arg_nm),
                    [&]() -> AlVal {
                      return xa_air_opt_sb_proven_fix_p(arg_nm, bnm, b, blocks, blkidx, preds_m, idom, def_m, valtbl);
                    }
                  );
                }
              );
            }
          );
        }())) {
        return bnm;
      } else {
        return nullptr;
      }
    } else if (al_equal(iop, "l.add") &&
      (xa_list_len(ias) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, ias))) &&
      al_truthy([&]() -> AlVal {
        const auto d = xa_air_opt_loop_imm(al_nth(int64_t{1}, ias));
        return (al_is_int(d) && (d >= int64_t{1}) && (d <= int64_t{8}));
      }())) {
      const auto d = xa_air_opt_loop_imm(al_nth(int64_t{1}, ias));
      const auto s0e = al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{0}, ias)));
      const auto ae = al_get(def_m, arg_nm);
      if (al_is_null(s0e) ||
        al_is_null(ae) ||
        (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(s0e))), "l.sar"))) ||
        (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(ae))), "l.fix.word")))) {
        return nullptr;
      } else {
        const auto s0as = xa_air_inst_args(al_tail(s0e));
        const auto aas = xa_air_inst_args(al_tail(ae));
        const auto sumnm = al_if(((xa_list_len(aas) == int64_t{1}) && al_truthy(xa_air_opt_licm_var_p(al_head(aas)))), [&]() { return al_nth(int64_t{1}, al_head(aas)); }, [&]() { return nullptr; });
        const auto sume = al_if(al_is_null(sumnm), [&]() { return nullptr; }, [&]() { return al_get(def_m, sumnm); });
        if (al_is_null(sume) ||
          (!(xa_list_len(s0as) == int64_t{2})) ||
          (!(al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, s0as)), int64_t{3}))) ||
          (!(al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, s0as))))) ||
          (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(sume))), "l.add")))) {
          return nullptr;
        } else {
          const auto bnm = al_nth(int64_t{1}, al_nth(int64_t{0}, s0as));
          const auto sumas = xa_air_inst_args(al_tail(sume));
          const auto be = al_get(def_m, bnm);
          if ((xa_list_len(sumas) == int64_t{2}) &&
            al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, sumas))) &&
            al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, sumas)), bnm) &&
            al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, sumas)), al_fx_mul(d, int64_t{8})) &&
            (!al_is_null(be)) &&
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(be))), "l.val.bits") &&
            al_truthy([&]() -> AlVal {
              const auto bas = xa_air_inst_args(al_tail(be));
              return al_and(
                (xa_list_len(bas) == int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_licm_var_p(al_head(bas)),
                    [&]() -> AlVal {
                      return xa_air_opt_sb_proven_fix_p(
                        al_nth(int64_t{1}, al_head(bas)),
                        bnm,
                        b,
                        blocks,
                        blkidx,
                        preds_m,
                        idom,
                        def_m,
                        valtbl
                      );
                    }
                  );
                }
              );
            }())) {
            return sumnm;
          } else {
            return nullptr;
          }
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_scan_pre(std::vector<AlVal> insts, int64_t i, int64_t n, auto s_nm, auto arg_nm, int64_t p, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(op, "l.zext") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_pair(al_nth(int64_t{0}, as)) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "i64") &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)))) {
      const auto le = al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{1}, as)));
      if ((!al_is_null(le)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(le))), "l.loadx")) {
        const auto las = xa_air_inst_args(al_tail(le));
        const auto idx_nm = [&]() -> AlVal {
          if ((xa_list_len(las) == int64_t{5}) &&
            al_is_pair(al_nth(int64_t{0}, las)) &&
            al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, las))), "i8") &&
            al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, las))) &&
            al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, las)), s_nm) &&
            al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{2}, las))) &&
            al_equal(xa_air_opt_loop_imm(al_nth(int64_t{3}, las)), int64_t{1}) &&
            al_equal(xa_air_opt_loop_imm(al_nth(int64_t{4}, las)), int64_t{14})) {
            return al_nth(int64_t{1}, al_nth(int64_t{2}, las));
          } else {
            return nullptr;
          }
        }();
        const auto bv = [&]() -> AlVal {
          if ((!al_is_null(idx_nm)) &&
            al_truthy(xa_air_opt_sb_dom_true_p(
              p,
              blocks,
              blkidx,
              preds_m,
              idom,
              def_m,
              al_sym("ult"),
              idx_nm,
              s_nm,
              int64_t{6}
            ))) {
            return xa_air_opt_sb_match_idx(arg_nm, idx_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl);
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(bv)) {
          return al_cons(xa_air_v_dst_name(al_head(ds)), bv);
        } else {
          return xa_air_opt_sb_scan_pre(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            s_nm,
            arg_nm,
            p,
            blocks,
            blkidx,
            preds_m,
            idom,
            def_m,
            valtbl
          );
        }
      } else {
        return xa_air_opt_sb_scan_pre(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          s_nm,
          arg_nm,
          p,
          blocks,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl
        );
      }
    } else {
      return xa_air_opt_sb_scan_pre(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        s_nm,
        arg_nm,
        p,
        blocks,
        blkidx,
        preds_m,
        idom,
        def_m,
        valtbl
      );
    }
  }
}

/// Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_find_pre(int64_t cur, int64_t p, auto s_nm, auto arg_nm, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl, int64_t steps) {
  const auto insts = xa_air_blk_insts(al_vec_ref(blocks, cur));
  const auto hit = xa_air_opt_sb_scan_pre(
    insts,
    int64_t{0},
    al_len(insts),
    s_nm,
    arg_nm,
    p,
    blocks,
    blkidx,
    preds_m,
    idom,
    def_m,
    valtbl
  );
  if (!al_is_null(hit)) {
    return hit;
  } else {
    const auto par = al_get(idom, cur);
    if (al_is_null(par) || (par == cur) || (steps <= int64_t{0})) {
      return nullptr;
    } else {
      return xa_air_opt_sb_find_pre(
        par,
        p,
        s_nm,
        arg_nm,
        blocks,
        blkidx,
        preds_m,
        idom,
        def_m,
        valtbl,
        al_fx_sub(steps, int64_t{1})
      );
    }
  }
}

/// Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
/// only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
// local
[[nodiscard]] AlVal xa_air_opt_sb_peel_fwd(int64_t b, std::vector<AlVal> blocks, auto blkidx) {
  const auto blk = al_vec_ref(blocks, b);
  const auto ps = xa_air_blk_params(blk);
  const auto tm = xa_air_blk_term(blk);
  if ((b > int64_t{0}) &&
    (al_len(xa_air_blk_insts(blk)) == int64_t{0}) &&
    al_is_null(xa_air_blk_attrs(blk)) &&
    al_is_pair(ps) &&
    al_is_null(al_tail(ps)) &&
    (!al_is_null(tm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") &&
    al_truthy([&]() -> AlVal {
      const auto ref = al_head(xa_air_term_args(tm));
      const auto eas = al_if(al_truthy(xa_air_opt_loop_ref_p(ref)), [&]() { return al_nth(int64_t{2}, ref); }, [&]() { return nullptr; });
      const auto pnm = xa_air_v_param_name(al_head(ps));
      return al_and(
        al_is_pair(eas),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(eas)),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_var_p(al_head(eas)),
                [&]() -> AlVal {
                  return (al_equal(al_nth(int64_t{1}, al_head(eas)), pnm) &&
                    al_equal(al_get(xa_air_opt_l_fd_count_want(
                      blocks,
                      int64_t{0},
                      al_len(blocks),
                      al_put(AlMap{}, pnm, true),
                      AlMap{}
                    ), pnm), int64_t{1}));
                }
              );
            }
          );
        }
      );
    }())) {
    const auto tid = al_get(blkidx, al_nth(int64_t{1}, al_head(xa_air_term_args(tm))));
    if (al_is_int(tid) && (!(tid == b))) {
      return tid;
    } else {
      return b;
    }
  } else {
    return b;
  }
}

/// Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
/// Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_match_load(int64_t b_load, auto s_nm, auto idx_v, auto tr_args, std::vector<AlVal> blocks, [[maybe_unused]] auto blkidx) {
  const auto lblk = al_vec_ref(blocks, b_load);
  const auto lps = xa_air_blk_params(lblk);
  const auto linsts = xa_air_blk_insts(lblk);
  const auto ni = al_len(linsts);
  const auto tm = xa_air_blk_term(lblk);
  const auto idx_ref = [&]() -> AlVal {
    if (al_is_null(lps)) {
      return idx_v;
    } else if (al_is_pair(lps) &&
      al_is_null(al_tail(lps)) &&
      al_equal(al_str(xa_air_v_param_type(al_head(lps))), "i64") &&
      al_is_pair(tr_args) &&
      al_is_null(al_tail(tr_args)) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(tr_args))) &&
      al_equal(al_nth(int64_t{1}, al_head(tr_args)), idx_v)) {
      return xa_air_v_param_name(al_head(lps));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(idx_ref) ||
    (ni < int64_t{3}) ||
    (ni > int64_t{5}) ||
    al_is_null(tm) ||
    (!(al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "handler")) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "loop-header"))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(linsts);
    const auto i1 = al_at_c<1>(linsts);
    const auto i_cmp = al_vec_ref(linsts, al_fx_sub(ni, int64_t{1}));
    const auto d0 = xa_air_inst_dsts(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto d1 = xa_air_inst_dsts(i1);
    const auto a1 = xa_air_inst_args(i1);
    const auto b8 = [&]() -> AlVal {
      if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.loadx") &&
        al_is_pair(d0) &&
        al_is_null(al_tail(d0)) &&
        (xa_list_len(a0) == int64_t{5}) &&
        al_is_pair(al_nth(int64_t{0}, a0)) &&
        al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, a0))), "i8") &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, a0))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, a0)), s_nm) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{2}, a0))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, a0)), idx_ref) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{3}, a0)), int64_t{1}) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{4}, a0)), int64_t{14})) {
        return xa_air_v_dst_name(al_head(d0));
      } else {
        return nullptr;
      }
    }();
    const auto bz = [&]() -> AlVal {
      if ((!al_is_null(b8)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.zext") &&
        al_is_pair(d1) &&
        al_is_null(al_tail(d1)) &&
        (xa_list_len(a1) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, a1))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, a1)), b8)) {
        return xa_air_v_dst_name(al_head(d1));
      } else {
        return nullptr;
      }
    }();
    const auto bsh = [&]() -> AlVal {
      if ((!al_is_null(bz)) && (ni >= int64_t{4})) {
        const auto i2 = al_at_c<2>(linsts);
        const auto d2 = xa_air_inst_dsts(i2);
        const auto a2 = xa_air_inst_args(i2);
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i2)), "l.shl") &&
          al_is_pair(d2) &&
          al_is_null(al_tail(d2)) &&
          (xa_list_len(a2) == int64_t{2}) &&
          al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, a2))) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, a2)), bz) &&
          al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, a2)), int64_t{3})) {
          return xa_air_v_dst_name(al_head(d2));
        } else {
          return al_sym("bad");
        }
      } else {
        return nullptr;
      }
    }();
    const auto bval = [&]() -> AlVal {
      if ((!al_is_null(bsh)) && (!(al_eq(bsh, al_sym("bad")))) && (ni == int64_t{5})) {
        const auto i3 = al_at_c<3>(linsts);
        const auto d3 = xa_air_inst_dsts(i3);
        const auto a3 = xa_air_inst_args(i3);
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i3)), "l.fix.word") &&
          al_is_pair(d3) &&
          al_is_null(al_tail(d3)) &&
          (xa_list_len(a3) == int64_t{1}) &&
          al_truthy(xa_air_opt_licm_var_p(al_head(a3))) &&
          al_equal(al_nth(int64_t{1}, al_head(a3)), bsh)) {
          return xa_air_v_dst_name(al_head(d3));
        } else {
          return al_sym("bad");
        }
      } else {
        return nullptr;
      }
    }();
    const auto dc = xa_air_inst_dsts(i_cmp);
    const auto ac = xa_air_inst_args(i_cmp);
    const auto tas = xa_air_term_args(tm);
    const auto cvar = [&]() -> AlVal {
      if ((!al_is_null(bz)) &&
        (!(al_eq(bsh, al_sym("bad")))) &&
        (!(al_eq(bval, al_sym("bad")))) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i_cmp)), "l.eq") &&
        al_is_pair(dc) &&
        al_is_null(al_tail(dc)) &&
        (xa_list_len(ac) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, ac))) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, tas))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(dc)))) {
        return al_nth(int64_t{1}, al_nth(int64_t{0}, ac));
      } else {
        return nullptr;
      }
    }();
    const auto kv = [&]() -> AlVal {
      const auto imm = al_if(al_is_null(cvar), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, ac)); });
      if ((!al_is_null(bsh)) &&
        al_equal(cvar, bsh) &&
        al_is_int(imm) &&
        (imm >= int64_t{0}) &&
        (imm <= int64_t{2040}) &&
        (al_mod(imm, int64_t{8}) == int64_t{0})) {
        return al_shr(imm, int64_t{3});
      } else if (al_equal(cvar, bz) && al_is_int(imm) && (imm >= int64_t{0}) && (imm <= int64_t{255})) {
        return imm;
      } else {
        return nullptr;
      }
    }();
    if (al_is_int(kv) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, tas))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, tas)))) {
      return al_list(b_load, kv, al_nth(int64_t{1}, tas), al_nth(int64_t{2}, tas), bval, bz, bsh);
    } else {
      return nullptr;
    }
  }
}

/// Collects all blocks reachable from `wl` without entering `stop-b` into `vis`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_reach(auto wl, int64_t stop_b, std::vector<AlVal> blocks, auto blkidx, auto vis) {
  if (al_is_null(wl)) {
    return vis;
  } else if ((al_head(wl) == stop_b) || al_has(vis, al_head(wl))) {
    return xa_air_opt_sb_reach(al_tail(wl), stop_b, blocks, blkidx, vis);
  } else {
    const auto ss = xa_air_opt_blk_succs(al_vec_ref(blocks, al_head(wl)), blkidx);
    return xa_air_opt_sb_reach(
      xa_append_fast(ss, al_tail(wl)),
      stop_b,
      blocks,
      blkidx,
      al_put(vis, al_head(wl), true)
    );
  }
}

/// True when no block in `bids` reads any SSA variable in `def-set`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_clean_reads_p(auto bids, std::vector<AlVal> blocks, auto def_set) {
  if (al_is_null(bids)) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_air_opt_sb_reads_insts_p(insts, int64_t{0}, al_len(insts), def_set)) ||
      ((!al_is_null(tm)) && al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_term_args(tm), def_set)))) {
      return nullptr;
    } else {
      return xa_air_opt_sb_clean_reads_p(al_tail(bids), blocks, def_set);
    }
  }
}

/// True when any instruction in `insts[i..n)` reads a variable in `def-set`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_reads_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_set) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set))) {
    return true;
  } else {
    return xa_air_opt_sb_reads_insts_p(insts, al_fx_add(i, int64_t{1}), n, def_set);
  }
}

/// True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_reads_ops_p(auto ops, auto def_set) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else {
    const auto o = al_head(ops);
    if (al_truthy(xa_air_opt_licm_var_p(o)) && al_has(def_set, al_nth(int64_t{1}, o))) {
      return true;
    } else if (al_truthy(xa_air_opt_loop_ref_p(o))) {
      return xa_air_opt_sb_reads_ops_p(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), def_set);
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_opt_sb_reads_ops_p(xa_append_fast(al_tail(al_tail(o)), al_tail(ops)), def_set);
    } else {
      return xa_air_opt_sb_reads_ops_p(al_tail(ops), def_set);
    }
  }
}

/// Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_collect_defs(auto bids, std::vector<AlVal> blocks, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto a1 = xa_air_opt_sb_add_ps(xa_air_blk_params(blk), acc);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_sb_collect_defs(
      al_tail(bids),
      blocks,
      xa_air_opt_sb_add_is(insts, int64_t{0}, al_len(insts), a1)
    );
  }
}

/// Adds param/dst names in `ps` to set `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_add_ps(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_opt_sb_add_ps(al_tail(ps), al_put(acc, al_head(al_head(ps)), true));
  }
}

/// Adds instruction dst names in `insts[i..n)` to set `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_add_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_sb_add_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_opt_sb_add_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), acc)
    );
  }
}

/// Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
/// Returns `(s-nm load-match)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_match_chk(int64_t b_chk, auto bits_v, int64_t j, std::vector<AlVal> blocks, auto blkidx, auto pred_cnt, auto idom, auto def_m, auto valtbl) {
  const auto blk = al_vec_ref(blocks, b_chk);
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  const auto tm = xa_air_blk_term(blk);
  if ((!(al_equal(al_get(pred_cnt, b_chk), int64_t{1}))) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    (!al_is_null(xa_air_blk_attrs(blk))) ||
    (ni < int64_t{2}) ||
    (ni > int64_t{3}) ||
    al_is_null(tm) ||
    (!(al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto c = al_nth(int64_t{0}, tas);
    const auto tr = al_nth(int64_t{1}, tas);
    const auto i0 = al_at_c<0>(insts);
    const auto d0 = xa_air_inst_dsts(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto idx_v = [&]() -> AlVal {
      if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.sar") &&
        al_is_pair(d0) &&
        al_is_null(al_tail(d0)) &&
        (xa_list_len(a0) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, a0))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, a0)), bits_v) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, a0)), int64_t{3})) {
        return xa_air_v_dst_name(al_head(d0));
      } else {
        return nullptr;
      }
    }();
    const auto iu = al_vec_ref(insts, al_fx_sub(ni, int64_t{1}));
    const auto du = xa_air_inst_dsts(iu);
    const auto au = xa_air_inst_args(iu);
    const auto ok_u = al_and(
      (!al_is_null(idx_v)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(du),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(du)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(iu)), "l.ult"),
                  [&]() -> AlVal {
                    return al_and(
                      (xa_list_len(au) == int64_t{2}),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_opt_licm_var_p(al_nth(int64_t{0}, au)),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, au)), idx_v),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_opt_licm_var_p(al_nth(int64_t{1}, au)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_air_opt_licm_var_p(c),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_equal(al_nth(int64_t{1}, c), xa_air_v_dst_name(al_head(du))),
                                          [&]() -> AlVal {
                                            return xa_air_opt_loop_ref_p(tr);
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
    const auto sle = al_if(al_truthy(ok_u), [&]() { return al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{1}, au))); }, [&]() { return nullptr; });
    const auto s_nm = [&]() -> AlVal {
      if ((!al_is_null(sle)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(sle))), "l.load")) {
        const auto las = xa_air_inst_args(al_tail(sle));
        if ((xa_list_len(las) == int64_t{3}) &&
          al_is_pair(al_nth(int64_t{0}, las)) &&
          al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, las))), "i64") &&
          al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, las))) &&
          al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, las)), int64_t{6})) {
          return al_nth(int64_t{1}, al_nth(int64_t{1}, las));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto se = al_if(al_is_null(s_nm), [&]() { return nullptr; }, [&]() { return xa_air_v_val_entry(s_nm, valtbl); });
    const auto mid_ok = al_or(
      (ni == int64_t{2}),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto i1 = al_at_c<1>(insts);
          const auto a1 = xa_air_inst_args(i1);
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.load"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(a1) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_nth(int64_t{0}, a1)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, a1))), "i64"),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_opt_licm_var_p(al_nth(int64_t{1}, a1)),
                            [&]() -> AlVal {
                              return (al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, a1)), s_nm) &&
                                al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, a1)), int64_t{6}));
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
    const auto b_load = al_if(al_truthy(ok_u), [&]() { return al_get(blkidx, al_nth(int64_t{1}, tr)); }, [&]() { return nullptr; });
    if (al_is_null(s_nm) ||
      al_is_null(se) ||
      (!al_truthy(mid_ok)) ||
      al_is_null(b_load) ||
      (b_load == j) ||
      (b_load == b_chk) ||
      (!(al_truthy(xa_air_opt_licm_str_kind_p(al_nth(int64_t{2}, se))))) ||
      (!(al_is_int(al_nth(int64_t{3}, se)) &&
        al_truthy(xa_air_v_dom_p(al_nth(int64_t{3}, se), j, idom))))) {
      return nullptr;
    } else {
      const auto lm = xa_air_opt_sb_match_load(b_load, s_nm, idx_v, al_nth(int64_t{2}, tr), blocks, blkidx);
      if (al_is_null(lm)) {
        return nullptr;
      } else {
        return al_cons(s_nm, lm);
      }
    }
  }
}

/// Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_rng_info(auto rblk, auto bits_v, auto b_chk_nm, int64_t j, auto idom, auto def_m, auto valtbl) {
  const auto tm = xa_air_blk_term(rblk);
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto ce = [&]() -> AlVal {
    if ((!al_is_null(tm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, tas))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, tas))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, tas)))) {
      return al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{0}, tas)));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ce)) {
    return nullptr;
  } else {
    const auto cins = al_tail(ce);
    const auto cop = xa_air_opt_licm_opstr(xa_air_inst_op(cins));
    const auto cas = xa_air_inst_args(cins);
    const auto tr_is_chk = al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, tas)), b_chk_nm);
    const auto fr_is_chk = al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, tas)), b_chk_nm);
    if ((al_equal(cop, "l.lt") ||
        al_equal(cop, "l.ge") ||
        al_equal(cop, "l.le") ||
        al_equal(cop, "l.gt")) &&
      (al_truthy(tr_is_chk) || al_truthy(fr_is_chk)) &&
      (!(al_truthy(tr_is_chk) && al_truthy(fr_is_chk))) &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, cas))) &&
      al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, cas)), bits_v) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, cas)))) {
      const auto lbe = al_get(def_m, al_nth(int64_t{1}, al_nth(int64_t{1}, cas)));
      const auto lim_v = [&]() -> AlVal {
        if ((!al_is_null(lbe)) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(lbe))), "l.val.bits")) {
          const auto las = xa_air_inst_args(al_tail(lbe));
          if ((xa_list_len(las) == int64_t{1}) && al_truthy(xa_air_opt_licm_var_p(al_head(las)))) {
            return al_nth(int64_t{1}, al_head(las));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      const auto le = al_if(al_is_null(lim_v), [&]() { return nullptr; }, [&]() { return xa_air_v_val_entry(lim_v, valtbl); });
      if ((!al_is_null(le)) &&
        al_is_int(al_nth(int64_t{3}, le)) &&
        (!(al_nth(int64_t{3}, le) == j)) &&
        al_truthy(xa_air_v_dom_p(al_nth(int64_t{3}, le), j, idom))) {
        return al_list(cop, lim_v, tr_is_chk);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect).
// local
[[nodiscard]] AlVal xa_air_opt_sb_pure_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ok = al_or(
      al_equal(op, "l.val.bits"),
      [&]() -> AlVal {
        return al_or(
          al_equal(op, "l.and"),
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
                                    return al_and(
                                      al_equal(op, "l.load"),
                                      [&]() -> AlVal {
                                        return xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl);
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
    if (al_truthy(ok)) {
      return xa_air_opt_sb_pure_insts_p(insts, al_fx_add(i, int64_t{1}), n, valtbl);
    } else {
      return nullptr;
    }
  }
}

/// True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_args_dom_p(auto eas, auto p0, auto bval, int64_t b, auto valtbl, auto idom) {
  if (al_is_null(eas)) {
    return true;
  } else {
    const auto a = al_head(eas);
    if (al_truthy(xa_air_opt_licm_var_p(a)) &&
      (!(al_equal(al_nth(int64_t{1}, a), p0))) &&
      (!(al_is_str(bval) && al_equal(al_nth(int64_t{1}, a), bval)))) {
      const auto e = xa_air_v_val_entry(al_nth(int64_t{1}, a), valtbl);
      if ((!al_is_null(e)) &&
        al_is_int(al_nth(int64_t{3}, e)) &&
        al_truthy(xa_air_v_dom_p(al_nth(int64_t{3}, e), b, idom))) {
        return xa_air_opt_sb_args_dom_p(al_tail(eas), p0, bval, b, valtbl, idom);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_sb_args_dom_p(al_tail(eas), p0, bval, b, valtbl, idom);
    }
  }
}

/// Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
/// Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
// local
[[nodiscard]] AlVal xa_air_opt_sb_plan_join(int64_t j, std::vector<AlVal> blocks, auto blkidx, auto pred_cnt, auto idom, auto def_m, auto valtbl) {
  const auto jblk = al_vec_ref(blocks, j);
  const auto jps = xa_air_blk_params(jblk);
  const auto jinsts = xa_air_blk_insts(jblk);
  const auto jni = al_len(jinsts);
  const auto jtm = xa_air_blk_term(jblk);
  if ((j <= int64_t{0}) ||
    (!al_is_pair(jps)) ||
    (!al_is_null(al_tail(jps))) ||
    (!(al_equal(al_str(xa_air_v_param_type(al_head(jps))), "val"))) ||
    (!al_truthy(xa_air_opt_ll_params_ok_p(jps))) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "handler")) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "loop-header")) ||
    (jni < int64_t{2}) ||
    al_is_null(jtm) ||
    (!(al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jtm)), "br"))) ||
    (!(al_truthy(xa_air_opt_sb_pure_insts_p(jinsts, int64_t{0}, jni, valtbl))))) {
    return nullptr;
  } else {
    const auto p0 = xa_air_v_param_name(al_head(jps));
    const auto i0 = al_at_c<0>(jinsts);
    const auto d0 = xa_air_inst_dsts(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto bits_v = [&]() -> AlVal {
      if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits") &&
        al_is_pair(d0) &&
        al_is_null(al_tail(d0)) &&
        (xa_list_len(a0) == int64_t{1}) &&
        al_truthy(xa_air_opt_licm_var_p(al_head(a0))) &&
        al_equal(al_nth(int64_t{1}, al_head(a0)), p0)) {
        return xa_air_v_dst_name(al_head(d0));
      } else {
        return nullptr;
      }
    }();
    const auto jtas = xa_air_term_args(jtm);
    const auto tid = [&]() -> AlVal {
      if ((!al_is_null(bits_v)) &&
        al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, jtas))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, jtas)))) {
        return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, jtas)));
      } else {
        return nullptr;
      }
    }();
    const auto fid = [&]() -> AlVal {
      if ((!al_is_null(bits_v)) &&
        al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, jtas))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, jtas)))) {
        return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, jtas)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(bits_v)) {
      return nullptr;
    } else {
      const auto ca_t = al_if(al_is_int(tid), [&]() { return xa_air_opt_sb_match_chk(tid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl); }, [&]() { return nullptr; });
      const auto ca_f = al_if((al_is_null(ca_t) && al_is_int(fid)), [&]() { return xa_air_opt_sb_match_chk(fid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl); }, [&]() { return nullptr; });
      const auto found = [&]() -> AlVal {
        if (!al_is_null(ca_t)) {
          return al_list(
            int64_t{-1},
            tid,
            ca_t,
            xa_air_opt_sb_rng_info(
              jblk,
              bits_v,
              xa_air_blk_name(al_vec_ref(blocks, tid)),
              j,
              idom,
              def_m,
              valtbl
            )
          );
        } else if (!al_is_null(ca_f)) {
          return al_list(
            int64_t{-1},
            fid,
            ca_f,
            xa_air_opt_sb_rng_info(
              jblk,
              bits_v,
              xa_air_blk_name(al_vec_ref(blocks, fid)),
              j,
              idom,
              def_m,
              valtbl
            )
          );
        } else if ((jni >= int64_t{3}) &&
          al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, jtas))) &&
          al_truthy(xa_air_opt_sb_fix_chk_p(al_nth(int64_t{1}, al_nth(int64_t{0}, jtas)), bits_v, def_m)) &&
          al_is_int(tid) &&
          al_equal(al_get(pred_cnt, tid), int64_t{1})) {
          const auto rblk = al_vec_ref(blocks, tid);
          const auto rinsts = xa_air_blk_insts(rblk);
          const auto rtm = xa_air_blk_term(rblk);
          const auto rtas = [&]() -> AlVal {
            if ((!al_is_null(rtm)) &&
              al_equal(xa_air_opt_licm_opstr(xa_air_term_op(rtm)), "br") &&
              al_truthy(xa_air_opt_sb_pure_insts_p(rinsts, int64_t{0}, al_len(rinsts), valtbl))) {
              return xa_air_term_args(rtm);
            } else {
              return nullptr;
            }
          }();
          const auto rtid = [&]() -> AlVal {
            if ((!al_is_null(rtas)) &&
              al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, rtas))) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, rtas)))) {
              return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, rtas)));
            } else {
              return nullptr;
            }
          }();
          const auto rfid = [&]() -> AlVal {
            if ((!al_is_null(rtas)) &&
              al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, rtas))) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, rtas)))) {
              return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, rtas)));
            } else {
              return nullptr;
            }
          }();
          const auto cb_t = al_if(al_is_int(rtid), [&]() { return xa_air_opt_sb_match_chk(rtid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl); }, [&]() { return nullptr; });
          const auto cb_f = al_if((al_is_null(cb_t) && al_is_int(rfid)), [&]() { return xa_air_opt_sb_match_chk(rfid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl); }, [&]() { return nullptr; });
          if (!al_is_null(cb_t)) {
            return al_list(
              tid,
              rtid,
              cb_t,
              xa_air_opt_sb_rng_info(
                rblk,
                bits_v,
                xa_air_blk_name(al_vec_ref(blocks, rtid)),
                j,
                idom,
                def_m,
                valtbl
              )
            );
          } else if (!al_is_null(cb_f)) {
            return al_list(
              tid,
              rfid,
              cb_f,
              xa_air_opt_sb_rng_info(
                rblk,
                bits_v,
                xa_air_blk_name(al_vec_ref(blocks, rfid)),
                j,
                idom,
                def_m,
                valtbl
              )
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(found) || al_is_null(al_nth(int64_t{3}, found))) {
        return nullptr;
      } else {
        return xa_air_opt_sb_pick_hot(
          j,
          p0,
          al_nth(int64_t{0}, found),
          al_nth(int64_t{1}, found),
          al_nth(int64_t{2}, found),
          al_nth(int64_t{3}, found),
          blocks,
          blkidx
        );
      }
    }
  }
}

/// Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_pick_hot(int64_t j, auto p0, int64_t b_rng, int64_t b_chk, auto chkm, auto rng_info, std::vector<AlVal> blocks, auto blkidx) {
  const auto s_nm = al_head(chkm);
  const auto lm = al_tail(chkm);
  const auto b_load = al_nth(int64_t{0}, lm);
  const auto k_val = al_nth(int64_t{1}, lm);
  const auto tref = al_nth(int64_t{2}, lm);
  const auto fref = al_nth(int64_t{3}, lm);
  const auto bval = al_nth(int64_t{4}, lm);
  const auto sbids = al_if((b_rng >= int64_t{0}), [&]() { return al_list(j, b_rng, b_chk, b_load); }, [&]() { return al_list(j, b_chk, b_load); });
  const auto spine_m = xa_air_opt_sb_list_set(sbids, AlMap{});
  const auto def_set = xa_air_opt_sb_collect_defs(sbids, blocks, AlMap{});
  const auto rf = xa_air_opt_sb_arm_ok(fref, j, p0, bval, def_set, blocks, blkidx);
  const auto rt = al_if((!al_is_null(rf)), [&]() { return nullptr; }, [&]() { return xa_air_opt_sb_arm_ok(tref, j, p0, bval, def_set, blocks, blkidx); });
  if (!al_is_null(rf)) {
    return std::vector<AlVal>{
      j,
      p0,
      s_nm,
      rng_info,
      b_load,
      k_val,
      nullptr,
      fref,
      rf,
      bval,
      spine_m,
    };
  } else if (!al_is_null(rt)) {
    return std::vector<AlVal>{j, p0, s_nm, rng_info, b_load, k_val, true, tref, rt, bval, spine_m};
  } else {
    return nullptr;
  }
}

/// Builds a membership map from integer list `xs`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_list_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_opt_sb_list_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_arm_ok(auto hot_ref, int64_t j, auto p0, auto bval, auto def_set, std::vector<AlVal> blocks, auto blkidx) {
  const auto tid = al_get(blkidx, al_nth(int64_t{1}, hot_ref));
  const auto eas = al_nth(int64_t{2}, hot_ref);
  if (al_is_null(tid) ||
    (tid == j) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "cold")) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) ||
    (!(al_truthy(xa_air_opt_sb_hot_args_ok_p(eas, p0, bval, def_set))))) {
    return nullptr;
  } else {
    const auto reach = xa_air_opt_sb_reach(al_list(tid), j, blocks, blkidx, AlMap{});
    if (al_truthy(xa_air_opt_sb_clean_reads_p(al_map_keys(reach), blocks, def_set))) {
      return tid;
    } else {
      return nullptr;
    }
  }
}

/// True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_hot_args_ok_p(auto eas, auto p0, auto bval, auto def_set) {
  if (al_is_null(eas)) {
    return true;
  } else {
    const auto a = al_head(eas);
    if (al_truthy(xa_air_opt_licm_var_p(a)) &&
      al_has(def_set, al_nth(int64_t{1}, a)) &&
      (!(al_equal(al_nth(int64_t{1}, a), p0))) &&
      (!(al_is_str(bval) && al_equal(al_nth(int64_t{1}, a), bval)))) {
      return nullptr;
    } else {
      return xa_air_opt_sb_hot_args_ok_p(al_tail(eas), p0, bval, def_set);
    }
  }
}

/// Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_find_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto plan, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      al_has(al_at_c<10>(plan), b) ||
      al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_opt_sb_find_edges(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        plan,
        blkidx,
        preds_m,
        idom,
        def_m,
        valtbl,
        acc
      );
    } else {
      const auto top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
        const auto hit = xa_air_opt_sb_edge_match(
          b,
          int64_t{0},
          al_head(tas),
          plan,
          blocks,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl
        );
        return xa_air_opt_sb_find_edges(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          plan,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl,
          al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(hit, acc); })
        );
      } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
        const auto h1 = xa_air_opt_sb_edge_match(
          b,
          int64_t{1},
          al_nth(int64_t{1}, tas),
          plan,
          blocks,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl
        );
        const auto a1 = al_if(al_is_null(h1), [&]() { return acc; }, [&]() { return al_cons(h1, acc); });
        const auto h2 = xa_air_opt_sb_edge_match(
          b,
          int64_t{2},
          al_nth(int64_t{2}, tas),
          plan,
          blocks,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl
        );
        return xa_air_opt_sb_find_edges(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          plan,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl,
          al_if(al_is_null(h2), [&]() { return a1; }, [&]() { return al_cons(h2, a1); })
        );
      } else {
        return xa_air_opt_sb_find_edges(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          plan,
          blkidx,
          preds_m,
          idom,
          def_m,
          valtbl,
          acc
        );
      }
    }
  }
}

/// True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass.
// local
[[nodiscard]] AlVal xa_air_opt_sb_hot_pfacts_ok_p(auto eas, auto hps, auto p0, auto bval, auto anm, auto valtbl) {
  if (al_is_null(eas) || al_is_null(hps)) {
    return true;
  } else {
    const auto a = al_head(eas);
    const auto pfs = xa_air_v_param_facts(al_head(hps));
    const auto ok = [&]() -> AlVal {
      if (al_is_null(pfs)) {
        return true;
      } else if (al_truthy(xa_air_opt_licm_var_p(a)) && al_equal(al_nth(int64_t{1}, a), p0)) {
        return xa_air_opt_licm_facts_sub_p(
          pfs,
          xa_air_opt_facts_add(xa_air_opt_licm_facts_of(anm, valtbl), "fix")
        );
      } else if (al_truthy(xa_air_opt_licm_var_p(a)) &&
        al_is_str(bval) &&
        al_equal(al_nth(int64_t{1}, a), bval)) {
        return xa_air_opt_licm_facts_sub_p(pfs, al_list("fix"));
      } else {
        return true;
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_opt_sb_hot_pfacts_ok_p(al_tail(eas), al_tail(hps), p0, bval, anm, valtbl);
    } else {
      return nullptr;
    }
  }
}

/// Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_edge_match(int64_t b, int64_t slot, auto ref, auto plan, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto idom, auto def_m, auto valtbl) {
  if (!(al_truthy(xa_air_opt_loop_ref_p(ref)) &&
    al_is_pair(al_nth(int64_t{2}, ref)) &&
    al_is_null(al_tail(al_nth(int64_t{2}, ref))) &&
    al_truthy(xa_air_opt_licm_var_p(al_head(al_nth(int64_t{2}, ref)))))) {
    return nullptr;
  } else {
    const auto j = al_at_c<0>(plan);
    const auto s_nm = al_at_c<2>(plan);
    const auto lim_v = al_nth(int64_t{1}, al_at_c<3>(plan));
    const auto raw_tid = al_get(blkidx, al_nth(int64_t{1}, ref));
    const auto tgt = al_if(al_is_int(raw_tid), [&]() { return xa_air_opt_sb_peel_fwd(raw_tid, blocks, blkidx); }, [&]() { return int64_t{-1}; });
    const auto se = xa_air_v_val_entry(s_nm, valtbl);
    const auto le = xa_air_v_val_entry(lim_v, valtbl);
    const auto anm = al_nth(int64_t{1}, al_head(al_nth(int64_t{2}, ref)));
    const auto htgt = al_at_c<8>(plan);
    if ((!(tgt == j)) ||
      al_is_null(se) ||
      al_is_null(le) ||
      (!(al_is_int(al_nth(int64_t{3}, se)) &&
        al_truthy(xa_air_v_dom_p(al_nth(int64_t{3}, se), b, idom)))) ||
      (!(al_is_int(al_nth(int64_t{3}, le)) &&
        al_truthy(xa_air_v_dom_p(al_nth(int64_t{3}, le), b, idom)))) ||
      (!(al_truthy(xa_air_opt_sb_args_dom_p(
        al_nth(int64_t{2}, al_at_c<7>(plan)),
        al_at_c<1>(plan),
        al_at_c<9>(plan),
        b,
        valtbl,
        idom
      )))) ||
      (!(al_truthy(xa_air_opt_sb_hot_pfacts_ok_p(
        al_nth(int64_t{2}, al_at_c<7>(plan)),
        xa_air_blk_params(al_vec_ref(blocks, htgt)),
        al_at_c<1>(plan),
        al_at_c<9>(plan),
        anm,
        valtbl
      ))))) {
      return nullptr;
    } else {
      const auto pre = xa_air_opt_sb_find_pre(
        b,
        b,
        s_nm,
        anm,
        blocks,
        blkidx,
        preds_m,
        idom,
        def_m,
        valtbl,
        int64_t{6}
      );
      if (al_is_null(pre)) {
        return nullptr;
      } else {
        return al_list(b, slot, anm, al_head(pre), al_tail(pre), ref);
      }
    }
  }
}

/// Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_map_hot_args(auto eas, auto p0, auto bval, auto arg_nm, auto bval_new, auto acc) {
  if (al_is_null(eas)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(eas);
    return xa_air_opt_sb_map_hot_args(
      al_tail(eas),
      p0,
      bval,
      arg_nm,
      bval_new,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_var_p(a)) && al_equal(al_nth(int64_t{1}, a), p0)) {
          return al_list(al_sym("var"), arg_nm);
        } else if (al_truthy(xa_air_opt_licm_var_p(a)) &&
          al_is_str(bval) &&
          al_equal(al_nth(int64_t{1}, a), bval)) {
          return al_list(al_sym("var"), bval_new);
        } else {
          return a;
        }
      }(), acc)
    );
  }
}

/// Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
/// Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
// local
[[nodiscard]] AlVal xa_air_opt_sb_mk_bypass(auto ed, int64_t idx, auto plan, auto pfx) {
  const auto p0 = al_at_c<1>(plan);
  const auto rng = al_at_c<3>(plan);
  const auto k_val = al_at_c<5>(plan);
  const auto hot_t = al_at_c<6>(plan);
  const auto hot_ref = al_at_c<7>(plan);
  const auto bval = al_at_c<9>(plan);
  const auto anm = al_nth(int64_t{2}, ed);
  const auto bvar = al_nth(int64_t{3}, ed);
  const auto bitsv = al_nth(int64_t{4}, ed);
  const auto orig_ref = al_nth(int64_t{5}, ed);
  const auto epfx = al_cat(pfx, "e", al_str(idx), "_");
  const auto b0_nm = al_cat(epfx, "r");
  const auto b1_nm = al_cat(epfx, "c");
  const auto b2_nm = al_cat(epfx, "v");
  const auto fb_nm = al_cat(epfx, "fb");
  const auto nb_v = al_cat(epfx, "nb");
  const auto rc_v = al_cat(epfx, "rc");
  const auto cc_v = al_cat(epfx, "cc");
  const auto sh_v = al_cat(epfx, "sh");
  const auto fv_v = al_cat(epfx, "fv");
  const auto fb_ref = al_list(al_sym("blk-ref"), fb_nm, nullptr);
  const auto fb_blk = xa_air_mk_blk(
    int64_t{-1},
    fb_nm,
    nullptr,
    std::vector<AlVal>{},
    xa_air_mk_term("jump", al_list(orig_ref), nullptr, nullptr),
    al_list("cold")
  );
  const auto i_nb = xa_air_mk_inst(
    al_list(al_list(nb_v, "i64")),
    "l.val.bits",
    al_list(al_list(al_sym("var"), al_nth(int64_t{1}, rng))),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_rc = xa_air_mk_inst(
    al_list(al_list(rc_v, "b1")),
    al_nth(int64_t{0}, rng),
    al_list(al_list(al_sym("var"), bitsv), al_list(al_sym("var"), nb_v)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto r_tr = al_if(al_truthy(al_nth(int64_t{2}, rng)), [&]() { return al_list(al_sym("blk-ref"), b1_nm, nullptr); }, [&]() { return fb_ref; });
  const auto r_fr = al_if(al_truthy(al_nth(int64_t{2}, rng)), [&]() { return fb_ref; }, [&]() { return al_list(al_sym("blk-ref"), b1_nm, nullptr); });
  const auto blk0 = xa_air_mk_blk(
    int64_t{-1},
    b0_nm,
    nullptr,
    std::vector<AlVal>{i_nb, i_rc},
    xa_air_mk_term(
      "br",
      al_list(al_list(al_sym("var"), rc_v), r_tr, r_fr),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto need_v = al_and(
    al_is_str(bval),
    [&]() -> AlVal {
      return xa_air_opt_sb_hot_args_uses_p(al_nth(int64_t{2}, hot_ref), bval);
    }
  );
  const auto hargs = xa_air_opt_sb_map_hot_args(al_nth(int64_t{2}, hot_ref), p0, bval, anm, fv_v, nullptr);
  const auto href_new = al_list(al_sym("blk-ref"), al_nth(int64_t{1}, hot_ref), hargs);
  const auto i_cc = xa_air_mk_inst(
    al_list(al_list(cc_v, "b1")),
    "l.eq",
    al_list(al_list(al_sym("var"), bvar), al_list(al_sym("imm-i"), k_val)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto need_b2 = al_or(need_v, [&]() -> AlVal { return al_is_pair(hargs); });
  const auto htgt = al_if(al_truthy(need_b2), [&]() { return al_list(al_sym("blk-ref"), b2_nm, nullptr); }, [&]() { return href_new; });
  const auto c_tr = al_if(al_truthy(hot_t), [&]() { return htgt; }, [&]() { return fb_ref; });
  const auto c_fr = al_if(al_truthy(hot_t), [&]() { return fb_ref; }, [&]() { return htgt; });
  const auto blk1 = xa_air_mk_blk(
    int64_t{-1},
    b1_nm,
    nullptr,
    std::vector<AlVal>{i_cc},
    xa_air_mk_term(
      "br",
      al_list(al_list(al_sym("var"), cc_v), c_tr, c_fr),
      nullptr,
      nullptr
    ),
    nullptr
  );
  if (al_truthy(need_v)) {
    const auto i_sh = xa_air_mk_inst(
      al_list(al_list(sh_v, "i64")),
      "l.shl",
      al_list(al_list(al_sym("var"), bvar), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i_fv = xa_air_mk_inst(
      al_list(al_list(fv_v, "val")),
      "l.fix.word",
      al_list(al_list(al_sym("var"), sh_v)),
      al_list("fix"),
      nullptr,
      al_list(al_list("tag0", true))
    );
    const auto blk2 = xa_air_mk_blk(
      int64_t{-1},
      b2_nm,
      nullptr,
      std::vector<AlVal>{i_sh, i_fv},
      xa_air_mk_term("jump", al_list(href_new), nullptr, nullptr),
      nullptr
    );
    return al_cons(b0_nm, al_list(blk0, blk1, blk2, fb_blk));
  } else if (al_truthy(need_b2)) {
    return al_cons(b0_nm, al_list(
      blk0,
      blk1,
      xa_air_mk_blk(
        int64_t{-1},
        b2_nm,
        nullptr,
        std::vector<AlVal>{},
        xa_air_mk_term("jump", al_list(href_new), nullptr, nullptr),
        nullptr
      ),
      fb_blk
    ));
  } else {
    return al_cons(b0_nm, al_list(blk0, blk1, fb_blk));
  }
}

/// True when operand list `eas` references `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_hot_args_uses_p(auto eas, auto vn) {
  if (al_is_null(eas)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(eas))) &&
    al_equal(al_nth(int64_t{1}, al_head(eas)), vn)) {
    return true;
  } else {
    return xa_air_opt_sb_hot_args_uses_p(al_tail(eas), vn);
  }
}

/// Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred.
// local
[[nodiscard]] AlVal xa_air_opt_sb_build_bypasses(auto edges, int64_t idx, auto plan, auto pfx, auto redir_m, auto blks_m) {
  if (al_is_null(edges)) {
    return al_cons(redir_m, blks_m);
  } else {
    const auto ed = al_head(edges);
    const auto pb = al_nth(int64_t{0}, ed);
    const auto slot = al_nth(int64_t{1}, ed);
    const auto mk = xa_air_opt_sb_mk_bypass(ed, idx, plan, pfx);
    const auto old_r = al_get(redir_m, pb);
    const auto old_b = al_get(blks_m, pb);
    return xa_air_opt_sb_build_bypasses(
      al_tail(edges),
      al_fx_add(idx, int64_t{1}),
      plan,
      pfx,
      al_put(redir_m, pb, al_cons(al_cons(slot, al_head(mk)), al_if(al_is_null(old_r), [&]() { return nullptr; }, [&]() { return old_r; }))),
      al_put(blks_m, pb, xa_append_fast(
        al_if(al_is_null(old_b), [&]() { return nullptr; }, [&]() { return old_b; }),
        al_tail(mk)
      ))
    );
  }
}

/// Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_redir_term(auto tm, auto rlist) {
  const auto top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
  const auto tas = xa_air_term_args(tm);
  if (al_equal(top, "jump")) {
    const auto h = al_assoc(int64_t{0}, rlist);
    if (al_is_null(h)) {
      return tm;
    } else {
      return xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_tail(h), nullptr)),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      );
    }
  } else if (al_equal(top, "br")) {
    const auto h1 = al_assoc(int64_t{1}, rlist);
    const auto h2 = al_assoc(int64_t{2}, rlist);
    const auto nt = al_if(al_is_null(h1), [&]() { return al_nth(int64_t{1}, tas); }, [&]() { return al_list(al_sym("blk-ref"), al_tail(h1), nullptr); });
    const auto nf = al_if(al_is_null(h2), [&]() { return al_nth(int64_t{2}, tas); }, [&]() { return al_list(al_sym("blk-ref"), al_tail(h2), nullptr); });
    return xa_air_mk_term(
      "br",
      al_list(al_nth(int64_t{0}, tas), nt, nf),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
  } else {
    return tm;
  }
}

/// Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_apply(auto fn, auto plan, auto edges) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto pfx = xa_air_opt_sb_pick_pfx(int64_t{0}, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn));
  const auto built = xa_air_opt_sb_build_bypasses(edges, int64_t{0}, plan, pfx, AlMap{}, AlMap{});
  const auto nblks = xa_air_opt_sb_emit_blks(blocks, int64_t{0}, nb, al_head(built), al_tail(built), nullptr);
  return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(nblks)));
}

/// Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`.
// local
[[nodiscard]] AlVal xa_air_opt_sb_pick_pfx(int64_t k, auto blkidx, auto valtbl) {
  const auto pfx = al_cat("bp", al_str(k), "#");
  if (al_truthy(xa_air_opt_bw_pfx_free_m(blkidx, pfx)) &&
    al_truthy(xa_air_opt_bw_pfx_free_m(valtbl, pfx))) {
    return pfx;
  } else {
    return xa_air_opt_sb_pick_pfx(al_fx_add(k, int64_t{1}), blkidx, valtbl);
  }
}

/// Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality.
// local
[[nodiscard]] AlVal xa_air_opt_sb_emit_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto redir_m, auto blks_m, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm0 = xa_air_blk_term(blk);
    const auto rlist = al_get(redir_m, b);
    const auto tm1 = al_if(((!al_is_null(rlist)) && (!al_is_null(tm0))), [&]() { return xa_air_opt_sb_redir_term(tm0, rlist); }, [&]() { return tm0; });
    const auto nblk = xa_air_mk_blk(
      int64_t{-1},
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_blk_insts(blk),
      tm1,
      xa_air_blk_attrs(blk)
    );
    const auto extra = al_get(blks_m, b);
    const auto acc1 = al_if(al_is_null(extra), [&]() { return al_cons(nblk, acc); }, [&]() { return xa_air_opt_bw_rev_onto(extra, al_cons(nblk, acc)); });
    return xa_air_opt_sb_emit_blks(blocks, al_fx_add(b, int64_t{1}), nb, redir_m, blks_m, acc1);
  }
}

/// Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sb_try_rpo(auto fn, auto rpo, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto pred_cnt, auto idom, auto def_m, auto valtbl, auto done_j) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto j = al_head(rpo);
    const auto jnm = xa_air_blk_name(al_vec_ref(blocks, j));
    const auto plan = al_if(al_has(done_j, jnm), [&]() { return nullptr; }, [&]() { return xa_air_opt_sb_plan_join(j, blocks, blkidx, pred_cnt, idom, def_m, valtbl); });
    if (al_is_null(plan)) {
      return xa_air_opt_sb_try_rpo(
        fn,
        al_tail(rpo),
        blocks,
        blkidx,
        preds_m,
        pred_cnt,
        idom,
        def_m,
        valtbl,
        done_j
      );
    } else {
      const auto edges = xa_air_opt_sb_find_edges(
        blocks,
        int64_t{0},
        al_len(blocks),
        plan,
        blkidx,
        preds_m,
        idom,
        def_m,
        valtbl,
        nullptr
      );
      if (al_is_null(edges)) {
        return xa_air_opt_sb_try_rpo(
          fn,
          al_tail(rpo),
          blocks,
          blkidx,
          preds_m,
          pred_cnt,
          idom,
          def_m,
          valtbl,
          done_j
        );
      } else {
        return al_cons(xa_air_opt_sb_apply(fn, plan, edges), jnm);
      }
    }
  }
}

/// Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges).
// local
[[nodiscard]] AlVal xa_air_opt_sb_rounds(auto fn, int64_t rem, auto done_j) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((rem <= int64_t{0}) ||
    (nb < int64_t{5}) ||
    al_is_null(blkidx) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks))) {
    return fn;
  } else {
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto res = xa_air_opt_sb_try_rpo(
      fn,
      al_nth(int64_t{1}, pri),
      blocks,
      blkidx,
      al_nth(int64_t{0}, pri),
      pred_cnt,
      al_nth(int64_t{2}, pri),
      xa_air_opt_sb_defs_bs(blocks, int64_t{0}, nb, AlMap{}),
      xa_air_fn_valtbl(fn),
      done_j
    );
    if (al_is_null(res)) {
      return fn;
    } else {
      return xa_air_opt_sb_rounds(
        al_head(res),
        al_fx_sub(rem, int64_t{1}),
        al_put(done_j, al_tail(res), true)
      );
    }
  }
}

/// Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions.
[[nodiscard]] AlVal xa_air_opt_l_str_bypass_fn(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  if ((!(al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt")))) ||
    al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body"))) {
    return fn;
  } else {
    return xa_air_opt_sb_rounds(fn, int64_t{4}, AlMap{});
  }
}

/// True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules).
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_any_h_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    const auto nb = al_len(blks);
    if (al_truthy(xa_air_ipa_hrel_any_blks(blks, int64_t{0}, nb))) {
      return true;
    } else {
      return xa_air_ipa_hrel_any_h_p(al_tail(fns));
    }
  }
}

/// Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_any_blks(auto blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blks, b));
    if (al_truthy(xa_air_ipa_hrel_any_is(is, int64_t{0}, al_len(is)))) {
      return true;
    } else {
      return xa_air_ipa_hrel_any_blks(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_any_is(auto is, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(is, i)));
    if (al_equal(op, "h.str.len") || al_equal(op, "h.fx.sub")) {
      return true;
    } else {
      return xa_air_ipa_hrel_any_is(is, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_cmp(auto op) {
  if (al_equal(op, "h.fx.gt")) {
    return "l.gt";
  } else if (al_equal(op, "h.fx.ge")) {
    return "l.ge";
  } else if (al_equal(op, "h.fx.lt")) {
    return "l.lt";
  } else if (al_equal(op, "h.fx.le")) {
    return "l.le";
  } else if (al_equal(op, "h.fx.eq")) {
    return "l.eq";
  } else if (al_equal(op, "h.fx.ne")) {
    return "l.ne";
  } else {
    return nullptr;
  }
}

/// Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags).
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_merge_args(auto tgt, auto blk_edge_p, auto args, auto ps, int64_t idx, auto vrm, auto nprng, auto widen_p, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(nprng, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto pfs = xa_air_v_param_facts(p);
    const auto k = al_cat(tgt, ":", al_str(idx));
    const auto has_a = al_is_pair(args);
    const auto a = al_if(al_truthy(has_a), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto self_id = al_and(
      blk_edge_p,
      [&]() -> AlVal {
        return al_and(
          has_a,
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn));
          }
        );
      }
    );
    const auto old_r = al_get(nprng, k);
    const auto new_r = [&]() -> AlVal {
      if (al_truthy(self_id)) {
        return old_r;
      } else if (al_equal(pty, "val") &&
        (al_truthy(blk_edge_p) || al_truthy(xa_air_v_has_fact_p(pfs, "fix")))) {
        return xa_air_ipa_lr_rng_join(
          old_r,
          al_if(al_truthy(has_a), [&]() { return xa_air_ipa_lr_val_rng(a, vrm); }, [&]() { return al_sym("top"); }),
          widen_p
        );
      } else {
        return al_sym("top");
      }
    }();
    const auto r_chg = (!(al_equal(old_r, new_r)));
    return xa_air_ipa_hrel_merge_args(
      tgt,
      blk_edge_p,
      al_if(al_truthy(has_a), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      vrm,
      al_if(al_truthy(r_chg), [&]() { return al_put(nprng, k, new_r); }, [&]() { return nprng; }),
      widen_p,
      al_or(chg, [&]() -> AlVal { return r_chg; })
    );
  }
}

/// Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_merge_site(auto tgt, auto args, auto cands, auto vrm, auto nprng, auto widen_p, auto chg) {
  const auto cfn = al_get(cands, tgt);
  const auto r1 = [&]() -> AlVal {
    if (al_is_null(cfn)) {
      return al_cons(nprng, chg);
    } else {
      return xa_air_ipa_hrel_merge_args(
        tgt,
        nullptr,
        args,
        xa_air_fn_params(cfn),
        int64_t{0},
        vrm,
        nprng,
        widen_p,
        chg
      );
    }
  }();
  const auto pt = xa_air_wproof_partner(tgt);
  const auto pfn = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return al_get(cands, pt); });
  if (al_is_null(pfn)) {
    return r1;
  } else {
    return xa_air_ipa_hrel_merge_args(
      pt,
      nullptr,
      args,
      xa_air_fn_params(pfn),
      int64_t{0},
      vrm,
      al_head(r1),
      widen_p,
      al_tail(r1)
    );
  }
}

/// Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_insts(auto insts, int64_t i, int64_t n, auto valtbl, auto cands, auto vrm, auto st, auto cm, auto nprng, auto nrel, auto widen_p, auto chg) {
  if (i >= n) {
    return al_list(vrm, st, cm, nprng, nrel, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_call = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto tgt = al_if(al_truthy(is_call), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto mr = al_if(al_is_null(tgt), [&]() { return al_cons(nprng, chg); }, [&]() { return xa_air_ipa_hrel_merge_site(tgt, al_tail(args), cands, vrm, nprng, widen_p, chg); });
    const auto lr = al_if(al_is_null(tgt), [&]() { return al_cons(nrel, al_tail(mr)); }, [&]() { return xa_air_ipa_lsub_site(tgt, al_tail(args), cands, st, nrel, al_tail(mr)); });
    const auto rtn = [&]() -> AlVal {
      if (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return "";
      }
    }();
    const auto pvlen_p = al_or(
      al_equal(rtn, "rt_b_i32_vec_len"),
      [&]() -> AlVal {
        return al_or(
          al_equal(rtn, "rt_b_i64_vec_len"),
          [&]() -> AlVal {
            return al_or(
              al_equal(rtn, "rt_b_u8_vec_len"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(rtn, "rt_b_f64_vec_len"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(rtn, "rt_b_f32_vec_len"),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(rtn, "rt_b_len"),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_tail(args)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), valtbl);
                                      return al_or(
                                        xa_air_opt_licm_str_kind_p(fs),
                                        [&]() -> AlVal {
                                          return xa_air_opt_licm_pvec_kind_p(fs);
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
    const auto ctz_p = (al_equal(rtn, "rt_b_i64_ctz") ||
      al_equal(rtn, "rt_b_i64_clz") ||
      al_equal(rtn, "rt_b_i64_popcnt") ||
      al_equal(rtn, "rt_b_u64_ctz") ||
      al_equal(rtn, "rt_b_u64_clz") ||
      al_equal(rtn, "rt_b_u64_popcnt"));
    const auto vrm1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return vrm;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(al_head(args));
        if (al_truthy(xa_air_opt_kb_word_p(k)) &&
          (k >= int64_t{-1152921504606846976LL}) &&
          (k <= int64_t{1152921504606846975LL})) {
          return al_put(vrm, d0, al_cons(k, k));
        } else {
          return vrm;
        }
      } else if (al_equal(op, "h.str.len") || al_truthy(pvlen_p)) {
        return al_put(vrm, d0, al_cons(int64_t{0}, int64_t{1152921504606846975LL}));
      } else if (al_truthy(ctz_p)) {
        return al_put(vrm, d0, al_cons(int64_t{0}, int64_t{64}));
      } else if (al_equal(rtn, "rt_b_i32_vec_ref")) {
        return al_put(vrm, d0, al_cons(int64_t{-2147483648}, int64_t{2147483647}));
      } else if (al_equal(rtn, "rt_b_u8_vec_ref") ||
        al_equal(rtn, "rt_b_char_code_at") ||
        al_equal(rtn, "rt_b_bytes_u8_at")) {
        return al_put(vrm, d0, al_cons(int64_t{0}, int64_t{255}));
      } else if (al_equal(rtn, "rt_b_bytes_u16_at")) {
        return al_put(vrm, d0, al_cons(int64_t{0}, int64_t{65535}));
      } else if (al_equal(rtn, "rt_b_bytes_u32_at")) {
        return al_put(vrm, d0, al_cons(int64_t{0}, int64_t{4294967295LL}));
      } else if (al_equal(op, "h.refine") && al_is_pair(args)) {
        const auto r = xa_air_ipa_lr_val_rng(al_head(args), vrm);
        if (al_eq(r, al_sym("bot")) || al_is_pair(r)) {
          return al_put(vrm, d0, r);
        } else {
          return vrm;
        }
      } else if ((al_equal(op, "h.fx.add") || al_equal(op, "h.fx.sub")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto ra = xa_air_ipa_lr_val_rng(al_nth(int64_t{0}, args), vrm);
        const auto rb = xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm);
        if (al_eq(ra, al_sym("bot")) || al_eq(rb, al_sym("bot"))) {
          return al_put(vrm, d0, al_sym("bot"));
        } else if (al_is_pair(ra) &&
          al_is_pair(rb) &&
          (!al_is_null(al_head(ra))) &&
          (!al_is_null(al_tail(ra))) &&
          (!al_is_null(al_head(rb))) &&
          (!al_is_null(al_tail(rb)))) {
          const auto sp = al_equal(op, "h.fx.sub");
          const auto lo0 = al_if(al_truthy(sp), [&]() { return (al_head(ra) - al_tail(rb)); }, [&]() { return (al_head(ra) + al_head(rb)); });
          const auto hi0 = al_if(al_truthy(sp), [&]() { return (al_tail(ra) - al_head(rb)); }, [&]() { return (al_tail(ra) + al_tail(rb)); });
          if ((lo0 >= int64_t{-1152921504606846976LL}) && (hi0 <= int64_t{1152921504606846975LL})) {
            return al_put(vrm, d0, al_cons(lo0, hi0));
          } else {
            return vrm;
          }
        } else {
          return vrm;
        }
      } else if (al_equal(op, "h.fx.shr") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto ra = xa_air_ipa_lr_val_rng(al_nth(int64_t{0}, args), vrm);
        const auto rb = xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm);
        if (al_eq(ra, al_sym("bot")) || al_eq(rb, al_sym("bot"))) {
          return al_put(vrm, d0, al_sym("bot"));
        } else if (al_is_pair(ra) &&
          al_is_pair(rb) &&
          (!al_is_null(al_head(rb))) &&
          al_equal(al_head(rb), al_tail(rb)) &&
          (al_head(rb) >= int64_t{0}) &&
          (al_head(rb) <= int64_t{60})) {
          const auto lo0 = al_if(al_is_null(al_head(ra)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_head(ra), al_head(rb)); });
          const auto hi0 = al_if(al_is_null(al_tail(ra)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_tail(ra), al_head(rb)); });
          if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo0, hi0))) {
            return al_put(vrm, d0, al_cons(lo0, hi0));
          } else {
            return vrm;
          }
        } else {
          return vrm;
        }
      } else if (al_equal(op, "h.fx.and") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto r0 = xa_air_ipa_lr_val_rng(al_nth(int64_t{0}, args), vrm);
        const auto r1 = xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm);
        const auto nn0 = (al_is_pair(r0) && (!al_is_null(al_head(r0))) && (al_head(r0) >= int64_t{0}));
        const auto nn1 = (al_is_pair(r1) && (!al_is_null(al_head(r1))) && (al_head(r1) >= int64_t{0}));
        const auto hi0 = al_if((al_truthy(nn0) && (!al_is_null(al_tail(r0)))), [&]() { return al_tail(r0); }, [&]() { return nullptr; });
        const auto hi1 = al_if((al_truthy(nn1) && (!al_is_null(al_tail(r1)))), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
        const auto nhi = [&]() -> AlVal {
          if ((!al_is_null(hi0)) && (!al_is_null(hi1))) {
            if (hi0 < hi1) {
              return hi0;
            } else {
              return hi1;
            }
          } else if (!al_is_null(hi0)) {
            return hi0;
          } else {
            return hi1;
          }
        }();
        if (al_truthy(nn0) || al_truthy(nn1)) {
          return al_put(vrm, d0, al_cons(int64_t{0}, nhi));
        } else {
          return vrm;
        }
      } else {
        return vrm;
      }
    }();
    const auto st1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return st;
      } else if (al_equal(op, "h.str.len") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return al_put(st, al_cat("lbv:", d0), al_cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_head(args)), st), int64_t{0}));
      } else if (al_truthy(pvlen_p) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
        return al_put(st, al_cat("lbv:", d0), al_cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), st), int64_t{0}));
      } else if (al_equal(op, "h.refine") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        const auto av = xa_air_v_op_arg1(al_head(args));
        const auto s1 = al_put(st, al_cat("ref:", d0), xa_air_opt_dp_ref_get(av, st));
        const auto lb = al_get(st, al_cat("lbv:", av));
        if (al_is_null(lb)) {
          return s1;
        } else {
          return al_put(s1, al_cat("lbv:", d0), lb);
        }
      } else if (al_equal(op, "h.fx.sub") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var"))) {
        const auto lb = al_get(st, al_cat("lbv:", xa_air_v_op_arg1(al_nth(int64_t{0}, args))));
        const auto ra = xa_air_ipa_lr_val_rng(al_nth(int64_t{0}, args), vrm);
        const auto rb = xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm);
        const auto k = al_if((al_is_pair(rb) && (!al_is_null(al_head(rb))) && al_equal(al_head(rb), al_tail(rb))), [&]() { return al_head(rb); }, [&]() { return nullptr; });
        const auto no_wrap = ((!al_is_null(k)) &&
          al_is_pair(ra) &&
          (!al_is_null(al_head(ra))) &&
          ((al_head(ra) - k) >= int64_t{-1152921504606846976LL}) &&
          ((k >= int64_t{0}) ||
            ((!al_is_null(al_tail(ra))) && ((al_tail(ra) - k) <= int64_t{1152921504606846975LL}))));
        if (al_is_pair(lb) &&
          al_truthy(no_wrap) &&
          ((al_tail(lb) + k) >= int64_t{0}) &&
          ((al_tail(lb) + k) <= int64_t{64})) {
          return al_put(st, al_cat("lbv:", d0), al_cons(al_head(lb), (al_tail(lb) + k)));
        } else {
          return st;
        }
      } else {
        return st;
      }
    }();
    const auto cop = al_if((al_truthy(one) && al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_ipa_hrel_cmp(op); }, [&]() { return nullptr; });
    const auto cm1 = al_if(al_is_null(cop), [&]() { return cm; }, [&]() { return al_put(cm, d0, al_list(cop, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args))); });
    return xa_air_ipa_hrel_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      cands,
      vrm1,
      st1,
      cm1,
      al_head(mr),
      al_head(lr),
      widen_p,
      al_tail(lr)
    );
  }
}

/// Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!).
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_push(auto nm, auto op, auto blkidx, auto blks, auto cands, auto vrm, auto st, auto nprng, auto nbrng, auto nrel, auto pst, auto widen_p, auto chg) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("blk-ref")))) {
    return al_list(nprng, nbrng, nrel, pst, chg);
  } else {
    const auto tbn = al_str(xa_air_v_op_arg1(op));
    const auto tbi = al_get(blkidx, tbn);
    if (al_is_null(tbi)) {
      return al_list(nprng, nbrng, nrel, pst, chg);
    } else {
      const auto ea = xa_air_v_op_arg2(op);
      const auto bps = xa_air_blk_params(al_vec_ref(blks, tbi));
      const auto b0_c = ((tbi == int64_t{0}) && al_has(cands, nm));
      const auto mr = [&]() -> AlVal {
        if (al_truthy(b0_c)) {
          return xa_air_ipa_hrel_merge_args(nm, true, ea, bps, int64_t{0}, vrm, nprng, widen_p, chg);
        } else {
          return xa_air_ipa_hrel_merge_args(
            al_cat(nm, ":", tbn),
            true,
            ea,
            bps,
            int64_t{0},
            vrm,
            nbrng,
            widen_p,
            chg
          );
        }
      }();
      const auto lr = al_if(al_truthy(b0_c), [&]() { return xa_air_ipa_lsub_site(nm, ea, cands, st, nrel, al_tail(mr)); }, [&]() { return al_cons(nrel, al_tail(mr)); });
      const auto old = al_get(pst, tbi);
      const auto pst1 = [&]() -> AlVal {
        if (al_is_null(old)) {
          return al_put(pst, tbi, al_cons(vrm, st));
        } else if (al_eq(old, al_sym("multi"))) {
          return pst;
        } else {
          return al_put(pst, tbi, al_sym("multi"));
        }
      }();
      return al_list(
        al_if(al_truthy(b0_c), [&]() { return al_head(mr); }, [&]() { return nprng; }),
        al_if(al_truthy(b0_c), [&]() { return nbrng; }, [&]() { return al_head(mr); }),
        al_head(lr),
        pst1,
        al_tail(lr)
      );
    }
  }
}

/// Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_push_sw(auto ops, auto nm, auto blkidx, auto blks, auto cands, auto vr1, auto st1, auto np1, auto nbrng, auto nr1, auto pst, auto widen_p, auto ch1) {
  if (al_is_null(ops)) {
    return al_list(np1, nbrng, nr1, pst, ch1);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    const auto tgt = [&]() -> AlVal {
      if (al_eq(tg, al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, op);
      } else if (al_eq(tg, al_sym("blk-ref"))) {
        return op;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(tgt)) {
      return xa_air_ipa_hrel_push_sw(
        al_tail(ops),
        nm,
        blkidx,
        blks,
        cands,
        vr1,
        st1,
        np1,
        nbrng,
        nr1,
        pst,
        widen_p,
        ch1
      );
    } else {
      const auto e = xa_air_ipa_hrel_push(
        nm,
        tgt,
        blkidx,
        blks,
        cands,
        vr1,
        st1,
        np1,
        nbrng,
        nr1,
        pst,
        widen_p,
        ch1
      );
      return xa_air_ipa_hrel_push_sw(
        al_tail(ops),
        nm,
        blkidx,
        blks,
        cands,
        vr1,
        st1,
        al_nth(int64_t{0}, e),
        al_nth(int64_t{1}, e),
        al_nth(int64_t{2}, e),
        al_nth(int64_t{3}, e),
        widen_p,
        al_nth(int64_t{4}, e)
      );
    }
  }
}

/// Transfer one AIR-H function in RPO during one IPA round.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_rpo(auto fn, auto rpo, auto pi, auto cands, auto prng, auto brng, auto rel_m, auto pst, auto ex, auto nprng, auto nbrng, auto nrel, auto widen_p, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(nprng, nbrng, nrel, chg);
  } else {
    const auto b = al_head(rpo);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto blks = xa_air_fn_blocks(fn);
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto idom = al_nth(int64_t{1}, pi);
    const auto be_m = al_nth(int64_t{2}, pi);
    const auto it = al_nth(int64_t{3}, pi);
    const auto is_be = al_has(be_m, b);
    const auto bad = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(it, bn);
      }
    );
    const auto p0 = al_get(pst, b);
    const auto inh = [&]() -> AlVal {
      if (al_truthy(bad)) {
        return nullptr;
      } else if ((!al_truthy(is_be)) && al_is_pair(p0)) {
        return p0;
      } else if (b > int64_t{0}) {
        const auto d = al_get(idom, b);
        if (al_is_null(d)) {
          return nullptr;
        } else {
          return al_get(ex, d);
        }
      } else {
        return nullptr;
      }
    }();
    const auto v0 = al_if(al_is_pair(inh), [&]() { return al_head(inh); }, [&]() { return AlMap{}; });
    const auto s0 = al_if(al_is_pair(inh), [&]() { return al_tail(inh); }, [&]() { return AlMap{}; });
    const auto v1 = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return al_tail(xa_air_ipa_lr_load_entry(
          nm,
          (al_has(cands, nm) && (!al_truthy(bad))),
          xa_air_blk_params(blk),
          int64_t{0},
          AlMap{},
          prng,
          AlMap{},
          v0
        ));
      } else if (al_truthy(is_be)) {
        return al_tail(xa_air_ipa_lr_load_bp(
          al_cat(nm, ":", al_cat(bn, ":")),
          bad,
          xa_air_blk_params(blk),
          int64_t{0},
          AlMap{},
          brng,
          AlMap{},
          v0
        ));
      } else {
        return al_tail(xa_air_ipa_lr_load_bp(
          al_cat(nm, ":", al_cat(bn, ":")),
          bad,
          xa_air_blk_params(blk),
          int64_t{0},
          AlMap{},
          nbrng,
          AlMap{},
          v0
        ));
      }
    }();
    const auto s1 = [&]() -> AlVal {
      if ((b == int64_t{0}) && al_has(cands, nm) && (!al_truthy(bad))) {
        return xa_air_ipa_lsub_seed_ps(
          nm,
          xa_air_blk_params(blk),
          int64_t{0},
          xa_air_blk_params(blk),
          rel_m,
          true,
          s0
        );
      } else {
        return s0;
      }
    }();
    const auto ir = xa_air_ipa_hrel_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      xa_air_fn_valtbl(fn),
      cands,
      v1,
      s1,
      AlMap{},
      nprng,
      nrel,
      widen_p,
      chg
    );
    const auto vr1 = al_nth(int64_t{0}, ir);
    const auto st1 = al_nth(int64_t{1}, ir);
    const auto cm1 = al_nth(int64_t{2}, ir);
    const auto np1 = al_nth(int64_t{3}, ir);
    const auto nr1 = al_nth(int64_t{4}, ir);
    const auto ch1 = al_nth(int64_t{5}, ir);
    const auto ex1 = al_put(ex, b, al_cons(vr1, st1));
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (al_equal(top, "br") &&
      al_is_pair(tas) &&
      al_is_pair(al_tail(tas)) &&
      al_is_pair(al_tail(al_tail(tas)))) {
      const auto ci = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")), [&]() { return al_get(cm1, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
      const auto vt = xa_air_ipa_lr_edge_rm(ci, true, vr1, AlMap{});
      const auto vf = xa_air_ipa_lr_edge_rm(ci, nullptr, vr1, AlMap{});
      const auto e1 = xa_air_ipa_hrel_push(
        nm,
        al_nth(int64_t{1}, tas),
        xa_air_fn_blkidx(fn),
        blks,
        cands,
        vt,
        st1,
        np1,
        nbrng,
        nr1,
        pst,
        widen_p,
        ch1
      );
      const auto e2 = xa_air_ipa_hrel_push(
        nm,
        al_nth(int64_t{2}, tas),
        xa_air_fn_blkidx(fn),
        blks,
        cands,
        vf,
        st1,
        al_nth(int64_t{0}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{2}, e1),
        al_nth(int64_t{3}, e1),
        widen_p,
        al_nth(int64_t{4}, e1)
      );
      return xa_air_ipa_hrel_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        prng,
        brng,
        rel_m,
        al_nth(int64_t{3}, e2),
        ex1,
        al_nth(int64_t{0}, e2),
        al_nth(int64_t{1}, e2),
        al_nth(int64_t{2}, e2),
        widen_p,
        al_nth(int64_t{4}, e2)
      );
    } else if (al_equal(top, "jump") && al_is_pair(tas)) {
      const auto e1 = xa_air_ipa_hrel_push(
        nm,
        al_nth(int64_t{0}, tas),
        xa_air_fn_blkidx(fn),
        blks,
        cands,
        vr1,
        st1,
        np1,
        nbrng,
        nr1,
        pst,
        widen_p,
        ch1
      );
      return xa_air_ipa_hrel_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        prng,
        brng,
        rel_m,
        al_nth(int64_t{3}, e1),
        ex1,
        al_nth(int64_t{0}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{2}, e1),
        widen_p,
        al_nth(int64_t{4}, e1)
      );
    } else if (al_equal(top, "switch") && al_is_pair(tas)) {
      const auto e1 = xa_air_ipa_hrel_push_sw(
        al_tail(tas),
        nm,
        xa_air_fn_blkidx(fn),
        blks,
        cands,
        vr1,
        st1,
        np1,
        nbrng,
        nr1,
        pst,
        widen_p,
        ch1
      );
      return xa_air_ipa_hrel_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        prng,
        brng,
        rel_m,
        al_nth(int64_t{3}, e1),
        ex1,
        al_nth(int64_t{0}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{2}, e1),
        widen_p,
        al_nth(int64_t{4}, e1)
      );
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(tas) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
      const auto tgt = al_str(xa_air_v_op_arg1(al_head(tas)));
      const auto mr = xa_air_ipa_hrel_merge_site(tgt, al_tail(tas), cands, vr1, np1, widen_p, ch1);
      const auto lr = xa_air_ipa_lsub_site(tgt, al_tail(tas), cands, st1, nr1, al_tail(mr));
      return xa_air_ipa_hrel_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        prng,
        brng,
        rel_m,
        pst,
        ex1,
        al_head(mr),
        nbrng,
        al_head(lr),
        widen_p,
        al_tail(lr)
      );
    } else {
      return xa_air_ipa_hrel_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        prng,
        brng,
        rel_m,
        pst,
        ex1,
        np1,
        nbrng,
        nr1,
        widen_p,
        ch1
      );
    }
  }
}

/// Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_round(auto fns, auto pris, auto cands, auto prng, auto brng, auto rel_m, auto nprng, auto nbrng, auto nrel, auto widen_p, auto chg) {
  if (al_is_null(fns)) {
    return al_list(nprng, nbrng, nrel, chg);
  } else {
    const auto fn = al_head(fns);
    const auto pi = al_get(pris, al_str(xa_air_fn_name(fn)));
    const auto r = [&]() -> AlVal {
      if (al_is_null(pi)) {
        return al_list(nprng, nbrng, nrel, chg);
      } else {
        return xa_air_ipa_hrel_rpo(
          fn,
          al_nth(int64_t{0}, pi),
          pi,
          cands,
          prng,
          brng,
          rel_m,
          AlMap{},
          AlMap{},
          nprng,
          nbrng,
          nrel,
          widen_p,
          chg
        );
      }
    }();
    return xa_air_ipa_hrel_round(
      al_tail(fns),
      pris,
      cands,
      prng,
      brng,
      rel_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      widen_p,
      al_nth(int64_t{3}, r)
    );
  }
}

/// Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_narrow(auto fns, auto pris, auto cands, auto prng, auto brng, auto rel_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return al_cons(prng, rel_m);
  } else {
    const auto nr = xa_air_ipa_hrel_round(
      fns,
      pris,
      cands,
      prng,
      brng,
      rel_m,
      AlMap{},
      AlMap{},
      rel_m,
      nullptr,
      nullptr
    );
    const auto pr1 = xa_air_ipa_lr_narrow_inter(al_map_keys(prng), prng, al_nth(int64_t{0}, nr), AlMap{});
    const auto br1 = al_if(al_is_null(pr1), [&]() { return nullptr; }, [&]() { return xa_air_ipa_lr_narrow_inter(al_map_keys(brng), brng, al_nth(int64_t{1}, nr), AlMap{}); });
    if (al_is_null(pr1) || al_is_null(br1)) {
      return al_cons(AlMap{}, rel_m);
    } else {
      return xa_air_ipa_hrel_narrow(fns, pris, cands, pr1, br1, rel_m, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_fp(auto fns, auto pris, auto cands, auto prng, auto brng, auto rel_m, int64_t rnd) {
  if (rnd >= int64_t{36}) {
    return nullptr;
  } else {
    const auto r = xa_air_ipa_hrel_round(
      fns,
      pris,
      cands,
      prng,
      brng,
      rel_m,
      prng,
      brng,
      rel_m,
      (rnd >= int64_t{12}),
      nullptr
    );
    if (al_truthy(al_nth(int64_t{3}, r))) {
      return xa_air_ipa_hrel_fp(
        fns,
        pris,
        cands,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_fx_add(rnd, int64_t{1})
      );
    } else {
      return xa_air_ipa_hrel_narrow(
        fns,
        pris,
        cands,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        int64_t{8}
      );
    }
  }
}

/// Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil).
[[nodiscard]] AlVal xa_air_ipa_hrel_mod(auto fns, auto data) {
  if (al_is_null(fns) || (!al_truthy(xa_air_ipa_hrel_any_h_p(fns)))) {
    return nullptr;
  } else {
    const auto sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(data, AlMap{}), AlMap{});
    const auto cands = xa_air_ipa2_build_cands(fns, al_head(sc), al_tail(sc), AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return nullptr;
    } else {
      const auto res = xa_air_ipa_hrel_fp(
        fns,
        xa_air_ipa_lr_pris(fns, AlMap{}),
        cands,
        AlMap{},
        AlMap{},
        AlMap{},
        int64_t{0}
      );
      if (al_is_null(res) ||
        ((al_len(al_head(res)) == int64_t{0}) && (al_len(al_tail(res)) == int64_t{0}))) {
        return nullptr;
      } else {
        return res;
      }
    }
  }
}

/// Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped).
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_loop_fp(auto fns, auto pris, auto blen, auto brng, int64_t rnd) {
  if (rnd >= int64_t{24}) {
    return nullptr;
  } else {
    const auto r = xa_air_ipa_lr_round(
      fns,
      pris,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      blen,
      AlMap{},
      brng,
      AlMap{},
      AlMap{},
      AlMap{},
      blen,
      AlMap{},
      brng,
      AlMap{},
      (rnd >= int64_t{8}),
      nullptr
    );
    if (al_truthy(al_nth(int64_t{6}, r))) {
      return xa_air_ipa_hrel_loop_fp(
        fns,
        pris,
        al_nth(int64_t{2}, r),
        al_nth(int64_t{4}, r),
        al_fx_add(rnd, int64_t{1})
      );
    } else {
      return al_nth(int64_t{4}, xa_air_ipa_lr_narrow(
        fns,
        pris,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        al_nth(int64_t{2}, r),
        AlMap{},
        al_nth(int64_t{4}, r),
        AlMap{},
        int64_t{6}
      ));
    }
  }
}

/// Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate.
// local
[[nodiscard]] AlVal xa_air_ipa_hrel_stamp_loops(auto fn) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto pris = xa_air_ipa_lr_pris(al_list(fn), AlMap{});
  const auto pi = al_get(pris, nm);
  if (al_is_null(pi) || (al_len(al_nth(int64_t{2}, pi)) == int64_t{0})) {
    return fn;
  } else {
    const auto brng = xa_air_ipa_hrel_loop_fp(al_list(fn), pris, AlMap{}, AlMap{}, int64_t{0});
    if (al_is_null(brng) || (al_len(brng) == int64_t{0})) {
      return fn;
    } else {
      const auto ed = xa_air_ipa_lr_stamp_blks(
        nm,
        blks,
        int64_t{1},
        nb,
        true,
        al_nth(int64_t{3}, pi),
        AlMap{},
        AlMap{},
        AlMap{},
        brng,
        AlMap{}
      );
      if (al_len(ed) == int64_t{0}) {
        return fn;
      } else {
        return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blks, int64_t{0}, nb, ed, nullptr));
      }
    }
  }
}

/// Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`.
[[nodiscard]] AlVal xa_air_ipa_hrel_apply_one(auto fn, auto knm, auto hrel) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((nb == int64_t{0}) || (!al_truthy(xa_air_opt_loop_enabled_p(fn)))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto b0n = al_str(xa_air_blk_name(b0));
    const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "handler")) || al_has(it, b0n)) {
      return fn;
    } else {
      const auto prng = al_head(hrel);
      const auto rel_m = al_tail(hrel);
      const auto fp_r = xa_air_ipa_lr_stamp_ps(
        xa_air_fn_params(fn),
        knm,
        int64_t{0},
        AlMap{},
        prng,
        nullptr,
        nullptr
      );
      const auto bp_r = xa_air_ipa_lr_stamp_ps(
        xa_air_blk_params(b0),
        knm,
        int64_t{0},
        AlMap{},
        prng,
        nullptr,
        nullptr
      );
      const auto rseed = xa_air_ipa_lsub_seed_ps(
        knm,
        al_head(bp_r),
        int64_t{0},
        al_head(bp_r),
        rel_m,
        nullptr,
        AlMap{}
      );
      const auto has_rel = (al_len(rseed) > int64_t{0});
      if ((!al_truthy(al_tail(fp_r))) && (!al_truthy(al_tail(bp_r))) && (!al_truthy(has_rel))) {
        return fn;
      } else {
        const auto nb0 = [&]() -> AlVal {
          if (al_truthy(al_tail(bp_r))) {
            return xa_air_mk_blk(
              int64_t{0},
              xa_air_blk_name(b0),
              al_head(bp_r),
              xa_air_blk_insts(b0),
              xa_air_blk_term(b0),
              xa_air_blk_attrs(b0)
            );
          } else {
            return b0;
          }
        }();
        const auto nblks = al_if(al_truthy(al_tail(bp_r)), [&]() { return xa_air_opt_h_merge_blks(blks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr); }, [&]() { return blks; });
        const auto fn1 = [&]() -> AlVal {
          if (al_truthy(al_tail(fp_r)) || al_truthy(al_tail(bp_r))) {
            return xa_air_opt_rebuild_fn(
              xa_air_mk_fn(
                xa_air_fn_name(fn),
                al_head(fp_r),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                nblks,
                AlMap{},
                nullptr,
                AlMap{},
                xa_air_fn_attrs(fn)
              ),
              nblks
            );
          } else {
            return fn;
          }
        }();
        const auto fn2 = al_if((nb > int64_t{1}), [&]() { return xa_air_ipa_hrel_stamp_loops(fn1); }, [&]() { return fn1; });
        if (al_truthy(has_rel)) {
          return xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core_rel(xa_air_opt_l_sr(fn2), rseed));
        } else if (al_truthy(al_tail(fp_r)) || al_truthy(al_tail(bp_r))) {
          return xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core(xa_air_opt_l_sr(fn2)));
        } else {
          return fn2;
        }
      }
    }
  }
}

