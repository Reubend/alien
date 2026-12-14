// [Alien pure view (cpp) | 228 fns, 0 structs | 4 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_be_x64_ipra_callees(auto funcs, auto leaf_m, auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_callees_blks(auto blocks, auto i, auto n, auto leaf_m, auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_callees_insts(auto insts, auto j, auto n, auto leaf_m, auto m);
[[nodiscard]] AlVal xa_cmod_map_p(auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_leaf_set(auto funcs, auto nhr, auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_int_tys_p(auto tys);
[[nodiscard]] AlVal xa_be_x64_ipra_int_params_p(auto ps);
[[nodiscard]] AlVal xa_be_x64_ipra_own_lbls(auto ir, auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_put_lbls(auto ir, auto mask, auto m);
[[nodiscard]] AlVal xa_be_x64_ipra_ir_mask(auto ir, auto own, auto lbl_m, auto acc);
[[nodiscard]] AlVal xa_be_x64_ipra_apply_blks(auto blocks, auto i, auto n, auto mblks, auto ipra_m, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_ipra_apply_insts(auto insts, auto j, auto n, auto minsts, auto ipra_m, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_ipra_site_mask(auto ins, auto mi, auto ipra_m, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_compile_fn_with_facts_ipra(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns, auto nhr_ctx, auto ipra_m);
[[nodiscard]] AlVal xa_be_x64_map_or_nil(auto m);
[[nodiscard]] AlVal xa_be_x64_ra_remat_ipra(auto air_fn00, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_x64_ra_remat_core(auto air_fn00, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra_sv_td_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m);
[[nodiscard]] AlVal xa_be_x64_r15b_saves_r15_p(auto ir, auto lim, auto top, auto seen);
[[nodiscard]] AlVal xa_be_x64_r15b_st_with(auto g, auto body, auto ins);
[[nodiscard]] AlVal xa_be_x64_r15b_st_fails(auto cs, auto acc);
[[nodiscard]] AlVal xa_be_x64_compile_fn_legalized(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m);
[[nodiscard]] AlVal xa_be_x64_compile_fn_legalized_b(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m, auto r15b_ok);
[[nodiscard]] AlVal xa_be_x64_ipra_align(auto ipra, auto fn, auto ir);
[[nodiscard]] AlVal xa_be_x64_jit_par_nchunks(auto n);
[[nodiscard]] AlVal xa_be_x64_r4_iv_calls_fn(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname);
[[nodiscard]] AlVal xa_be_x64_r3_latch_fallthrough(auto ord, auto blks, auto air_fn);

/// Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
[[nodiscard]] AlVal xa_be_x64_sv_scan_blks(auto blks, auto i, auto n, auto fn_lbl_map, auto deps) {
  if (i >= n) {
    return al_cons(true, deps);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_be_x64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
    } else {
      const auto top0 = xa_air_term_op(tm);
      const auto top = [&]() -> AlVal {
        if (al_is_str(top0)) {
          return top0;
        } else if (al_is_sym(top0)) {
          return al_str(top0);
        } else {
          return al_str(top0);
        }
      }();
      const auto targs = xa_air_term_args(tm);
      if (al_equal(top, "ret")) {
        if (xa_list_len(targs) > int64_t{1}) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_x64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
        }
      } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
        const auto flbl = xa_be_x64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
        return xa_be_x64_sv_scan_blks(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          fn_lbl_map,
          al_cons(flbl, deps)
        );
      } else if (al_equal(top, "tailcall.rt")) {
        const auto rnm = xa_air_v_callee_name(targs);
        if (al_truthy(xa_be_x64_peep_rt_sv_p(rnm))) {
          return xa_be_x64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(top, "tailcall.clo") || al_equal(top, "h.catch-ret")) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_be_x64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
      }
    }
  }
}

/// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
[[nodiscard]] AlVal xa_be_x64_sv_init_loop(auto funcs, auto fn_lbl_map, auto sv_m, auto deps) {
  if (al_is_null(funcs)) {
    return al_cons(sv_m, deps);
  } else {
    const auto fn = al_head(funcs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto flbl = xa_be_x64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map);
    const auto sr = al_if(al_truthy(xa_air_fn_no_sv_clear_p(fn)), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_x64_sv_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), fn_lbl_map, nullptr); });
    if (al_truthy(al_head(sr))) {
      return xa_be_x64_sv_init_loop(
        al_tail(funcs),
        fn_lbl_map,
        al_put(sv_m, flbl, true),
        al_if(al_is_null(al_tail(sr)), [&]() { return deps; }, [&]() { return al_cons(al_cons(flbl, al_tail(sr)), deps); })
      );
    } else {
      return xa_be_x64_sv_init_loop(al_tail(funcs), fn_lbl_map, sv_m, deps);
    }
  }
}

/// Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
[[nodiscard]] AlVal xa_be_x64_sv_deps_ok_p(auto ds, auto sv_m) {
  if (al_is_null(ds)) {
    return true;
  } else if (!(al_has(sv_m, al_head(ds)))) {
    return nullptr;
  } else {
    return xa_be_x64_sv_deps_ok_p(al_tail(ds), sv_m);
  }
}

/// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
[[nodiscard]] AlVal xa_be_x64_sv_prune_pass(auto deps, auto sv_m, auto keep, auto chg) {
  if (al_is_null(deps)) {
    return al_list(sv_m, keep, chg);
  } else {
    const auto ent = al_head(deps);
    const auto flbl = al_head(ent);
    if (!(al_has(sv_m, flbl))) {
      return xa_be_x64_sv_prune_pass(al_tail(deps), sv_m, keep, chg);
    } else if (al_truthy(xa_be_x64_sv_deps_ok_p(al_tail(ent), sv_m))) {
      return xa_be_x64_sv_prune_pass(al_tail(deps), sv_m, al_cons(ent, keep), chg);
    } else {
      return xa_be_x64_sv_prune_pass(al_tail(deps), al_del(sv_m, flbl), keep, true);
    }
  }
}

/// Iterate single-value tailcall pruning to a fixed point.
[[nodiscard]] AlVal xa_be_x64_sv_fixpoint(auto deps, auto sv_m) {
  const auto pr = xa_be_x64_sv_prune_pass(deps, sv_m, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{2}, pr))) {
    return xa_be_x64_sv_fixpoint(al_nth(int64_t{1}, pr), al_nth(int64_t{0}, pr));
  } else {
    return al_nth(int64_t{0}, pr);
  }
}

/// Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`.
[[nodiscard]] AlVal xa_be_x64_compute_sv_lbls(auto funcs, auto fn_lbl_map) {
  const auto ir = xa_be_x64_sv_init_loop(funcs, fn_lbl_map, AlMap{}, nullptr);
  if (al_is_null(al_tail(ir))) {
    return al_head(ir);
  } else {
    return xa_be_x64_sv_fixpoint(al_tail(ir), al_head(ir));
  }
}

/// Classify a call for transitive GC analysis. Only explicit, audited runtime
/// entries qualify; an instruction-level `nogc` hint is not a transitive proof.
// local
[[nodiscard]] AlVal xa_be_x64_nogc_call_deps(auto op, auto args, auto attrs, auto deps) {
  const auto callee = xa_air_v_callee_name(args);
  if (al_is_null(callee) || al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))) {
    return nullptr;
  } else if (al_truthy(xa_air_v_call_op_p(op))) {
    return al_cons(callee, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; }));
  } else if (al_truthy(xa_be_x64_rt_nogc_p(callee)) &&
    (!(al_string_eq_at(callee, int64_t{0}, "rt_arena_"))) &&
    (!(al_equal(op, "tailcall.rt") && al_truthy(xa_be_x64_rt_variadic_p(callee))))) {
    return deps;
  } else {
    return nullptr;
  }
}

/// Scan one block's instructions. Dependencies are t (none yet), a nonempty
/// list of callees, or nil for a locally unproved function.
// local
[[nodiscard]] AlVal xa_be_x64_nogc_inst_deps(auto insts, auto i, auto n, auto deps) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "call.rt")) {
        return xa_be_x64_nogc_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps);
      } else if (al_equal(op, "h.const") || al_equal(op, "h.refine")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "v.")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "l.") &&
        (!(al_equal(op, "l.alloc") ||
          al_equal(op, "l.alloc.fill") ||
          al_equal(op, "l.gc.poll") ||
          al_equal(op, "l.sys") ||
          al_equal(op, "l.store.wb")))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_nogc_inst_deps(insts, al_fx_add(i, int64_t{1}), n, d1);
  }
}

/// Scan every block, including cold overflow paths and tail jumps that leave
/// no MIR safepoint in this frame but can still allocate in the destination.
// local
[[nodiscard]] AlVal xa_be_x64_nogc_blk_deps(auto blocks, auto i, auto n, auto deps) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto ins = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
        return nullptr;
      } else if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "tailcall.rt")) {
        return xa_be_x64_nogc_call_deps(op, args, xa_air_term_attrs(tm), deps);
      } else if (al_equal(op, "ret") ||
        al_equal(op, "jump") ||
        al_equal(op, "br") ||
        al_equal(op, "switch") ||
        al_equal(op, "unreachable")) {
        return deps;
      } else if (al_equal(op, "trap") && (!(al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_nogc_blk_deps(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_nogc_inst_deps(ins, int64_t{0}, xa_air_v_ninsts(ins), d1)
    );
  }
}

/// Collect optimistic candidates and edges. Calls to missing or GC-capable
/// functions are rejected by pruning, while closed recursive cycles survive.
// local
[[nodiscard]] AlVal xa_be_x64_nogc_init(auto funcs, auto candidates, auto edges) {
  if (al_is_null(funcs)) {
    return al_cons(candidates, edges);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto deps = xa_be_x64_nogc_blk_deps(blocks, int64_t{0}, xa_air_v_nblks(blocks), true);
    return xa_be_x64_nogc_init(
      al_tail(funcs),
      al_if(al_truthy(deps), [&]() { return al_put(candidates, nm, true); }, [&]() { return candidates; }),
      al_if(al_is_pair(deps), [&]() { return al_cons(al_cons(nm, deps), edges); }, [&]() { return edges; })
    );
  }
}

/// Prove transitive no-GC over the functions actually supplied to this backend
/// invocation. External callees (including other XAO shards) remain unknown.
[[nodiscard]] AlVal xa_be_x64_compute_nogc_fns(auto funcs) {
  const auto init = xa_be_x64_nogc_init(funcs, AlMap{}, nullptr);
  return xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(al_tail(init), al_head(init)));
}

/// Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
/// and never require GC-rooted argv staging.
[[nodiscard]] AlVal xa_be_x64_rt_nhr_p(auto callee) {
  return al_and(
    xa_be_x64_rt_nogc_p(callee),
    [&]() -> AlVal {
      return ((!(al_string_eq_at(callee, int64_t{0}, "rt_arena_"))) &&
        (!al_truthy(xa_be_x64_rt_variadic_p(callee))) &&
        (!(al_equal(callee, "rt_rem_slot"))) &&
        (!(al_equal(callee, "rt_b_recv_stash_put"))) &&
        (!(al_equal(callee, "rt_ffi_memset"))) &&
        (!(al_equal(callee, "rt_fatal_str"))) &&
        (!(al_equal(callee, "rt_w1d_in_nursery"))) &&
        (!(al_equal(callee, "rt_w1d_vec_writable"))) &&
        (!(al_equal(callee, "rt_w1d_hash_seed"))) &&
        (!(al_equal(callee, "rt_w1d_strbuf_writable"))) &&
        (!(al_equal(callee, "rt_b_equal"))) &&
        (!(al_equal(callee, "rt_equal_bool"))) &&
        (!(al_equal(callee, "rt_b_map_get"))) &&
        (!(al_equal(callee, "rt_b_map_has"))) &&
        (!(al_equal(callee, "rt_b_map_get_raw"))) &&
        (!(al_equal(callee, "rt_b_map_get_id_sub"))) &&
        (!(al_equal(callee, "rt_b_map_has_raw"))) &&
        (!(al_equal(callee, "rt_b_map_get_str_sub"))) &&
        (!(al_equal(callee, "rt_b_map_get_sym_raw"))) &&
        (!(al_equal(callee, "rt_b_map_has_sym_raw"))) &&
        (!(al_equal(callee, "rt_map_get_str_range"))) &&
        (!(al_equal(callee, "rt_b_fx_add"))) &&
        (!(al_equal(callee, "rt_b_fx_sub"))) &&
        (!(al_equal(callee, "rt_b_fx_mul"))) &&
        (!(al_equal(callee, "rt_b_fx_div"))) &&
        (!(al_equal(callee, "rt_b_fx_mod"))));
    }
  );
}

/// Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled.
[[nodiscard]] AlVal xa_be_x64_leaf_fns(auto funcs, auto m) {
  if (al_is_null(funcs)) {
    return m;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(funcs)), "no-tc"))) {
    return xa_be_x64_leaf_fns(al_tail(funcs), al_put(m, xa_air_fn_name(al_head(funcs)), true));
  } else {
    return xa_be_x64_leaf_fns(al_tail(funcs), m);
  }
}

/// A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
/// the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
/// treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
[[nodiscard]] AlVal xa_be_x64_leaf_call_p(auto op, auto callee, auto attrs, auto leaf_m) {
  return al_and(
    (!al_is_null(leaf_m)),
    [&]() -> AlVal {
      return al_and(
        al_equal(op, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            al_has(leaf_m, callee),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(attrs),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto ng = xa_air_v_get_attr(attrs, "nogc");
                    return ((!al_is_null(ng)) &&
                      (!al_is_null(al_tail(ng))) &&
                      ((al_tail(xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr)) & int64_t{28}) == int64_t{0}));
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

/// Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers
/// and variadic staging calls so `r12`/`r13` can be unlocked as callee-saved GPRs in uncounted frames).
// local
[[nodiscard]] AlVal xa_be_x64_nhr_call_deps(auto op, auto args, auto attrs, auto deps, auto leaf_m) {
  const auto callee = xa_air_v_callee_name(args);
  if (al_is_null(callee) || al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))) {
    return nullptr;
  } else if (al_truthy(xa_air_v_call_op_p(op))) {
    return al_cons(callee, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; }));
  } else if (al_truthy(xa_be_x64_rt_nhr_p(callee))) {
    return deps;
  } else if (al_truthy(xa_be_x64_leaf_call_p(op, callee, attrs, leaf_m))) {
    return al_cons(callee, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; }));
  } else {
    return nullptr;
  }
}

/// Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get).
// local
[[nodiscard]] AlVal xa_be_x64_nhr_inst_deps(auto insts, auto i, auto n, auto deps, auto leaf_m) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "call.rt")) {
        return xa_be_x64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps, leaf_m);
      } else if (al_equal(op, "h.const") || al_equal(op, "h.refine")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "v.")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "l.") &&
        (!(al_equal(op, "l.alloc") ||
          al_equal(op, "l.alloc.fill") ||
          al_equal(op, "l.gc.poll") ||
          al_equal(op, "l.sys") ||
          al_equal(op, "l.store.wb") ||
          al_equal(op, "l.fp.get") ||
          al_equal(op, "l.arena.enter") ||
          al_equal(op, "l.arena.exit") ||
          al_equal(op, "l.hp.get") ||
          al_equal(op, "l.hp.set") ||
          al_equal(op, "l.hl.get") ||
          al_equal(op, "l.hl.set")))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_nhr_inst_deps(insts, al_fx_add(i, int64_t{1}), n, d1, leaf_m);
  }
}

/// Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls).
// local
[[nodiscard]] AlVal xa_be_x64_nhr_blk_deps(auto blocks, auto i, auto n, auto deps, auto leaf_m) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto ins = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
        return nullptr;
      } else if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "tailcall.rt")) {
        return xa_be_x64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps, leaf_m);
      } else if (al_equal(op, "ret") ||
        al_equal(op, "jump") ||
        al_equal(op, "br") ||
        al_equal(op, "switch") ||
        al_equal(op, "unreachable")) {
        return deps;
      } else if (al_equal(op, "trap") && (!(al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_nhr_blk_deps(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_nhr_inst_deps(ins, int64_t{0}, xa_air_v_ninsts(ins), d1, leaf_m),
      leaf_m
    );
  }
}

/// Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning.
// local
[[nodiscard]] AlVal xa_be_x64_nhr_init(auto funcs, auto candidates, auto edges, auto leaf_m) {
  if (al_is_null(funcs)) {
    return al_cons(candidates, edges);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto deps = xa_be_x64_nhr_blk_deps(blocks, int64_t{0}, xa_air_v_nblks(blocks), true, leaf_m);
    return xa_be_x64_nhr_init(
      al_tail(funcs),
      al_if(al_truthy(deps), [&]() { return al_put(candidates, nm, true); }, [&]() { return candidates; }),
      al_if(al_is_pair(deps), [&]() { return al_cons(al_cons(nm, deps), edges); }, [&]() { return edges; }),
      leaf_m
    );
  }
}

/// Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
/// directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
[[nodiscard]] AlVal xa_be_x64_compute_nhr_fns(auto funcs) {
  const auto init = xa_be_x64_nhr_init(funcs, AlMap{}, nullptr, xa_be_x64_leaf_fns(funcs, AlMap{}));
  return xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(al_tail(init), al_head(init)));
}

/// Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies).
[[nodiscard]] AlVal xa_be_x64_mk_nhr_ctx(auto funcs, auto target) {
  if (al_is_null(target) || (!(al_equal(xa_air_ra_tgt_name(target), "x86-64")))) {
    return nullptr;
  } else {
    const auto nhr = xa_be_x64_compute_nhr_fns(funcs);
    if (al_is_null(nhr)) {
      return nullptr;
    } else {
      return al_cons(nhr, xa_air_ra_target_x64_for_nhr(target));
    }
  }
}

/// True when every callee name in `deps` equals `self-nm` (for single-function self-only no-heap-regs checks).
// local
[[nodiscard]] AlVal xa_be_x64_nhr_all_self_p(auto deps, auto self_nm) {
  if (al_is_null(deps)) {
    return true;
  } else if (al_equal(al_head(deps), self_nm)) {
    return xa_be_x64_nhr_all_self_p(al_tail(deps), self_nm);
  } else {
    return nullptr;
  }
}

/// Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
/// or purely self-recursive functions.
[[nodiscard]] AlVal xa_be_x64_fn_local_nhr_p(auto air_fn) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto deps = xa_be_x64_nhr_blk_deps(blocks, int64_t{0}, xa_air_v_nblks(blocks), true, nullptr);
  if (al_is_null(deps)) {
    return nullptr;
  } else if (al_eq(deps, true)) {
    return true;
  } else {
    return xa_be_x64_nhr_all_self_p(deps, xa_air_fn_name(air_fn));
  }
}

/// Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
/// leaves called from inside the module), or nil.
[[nodiscard]] AlVal xa_be_x64_ipra_init(auto funcs, auto nhr_ctx) {
  const auto nhr = al_if(al_is_pair(nhr_ctx), [&]() { return al_head(nhr_ctx); }, [&]() { return nullptr; });
  if (!al_truthy(xa_cmod_map_p(nhr))) {
    return nullptr;
  } else {
    const auto leaf_m = xa_be_x64_ipra_leaf_set(funcs, nhr, AlMap{});
    if (al_len(leaf_m) == int64_t{0}) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        leaf_m,
        AlMap{},
        AlMap{},
        xa_be_x64_ipra_callees(funcs, leaf_m, AlMap{}),
      };
    }
  }
}

/// Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p).
[[nodiscard]] AlVal xa_be_x64_ipra_callees(auto funcs, auto leaf_m, auto m) {
  if (al_is_null(funcs)) {
    return m;
  } else {
    const auto blocks = xa_air_fn_blocks(al_head(funcs));
    return xa_be_x64_ipra_callees(
      al_tail(funcs),
      leaf_m,
      xa_be_x64_ipra_callees_blks(blocks, int64_t{0}, xa_air_v_nblks(blocks), leaf_m, m)
    );
  }
}

/// Block walk of xa-be-x64-ipra-callees.
[[nodiscard]] AlVal xa_be_x64_ipra_callees_blks(auto blocks, auto i, auto n, auto leaf_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    return xa_be_x64_ipra_callees_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      leaf_m,
      xa_be_x64_ipra_callees_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), leaf_m, m)
    );
  }
}

/// Instruction walk of xa-be-x64-ipra-callees.
[[nodiscard]] AlVal xa_be_x64_ipra_callees_insts(auto insts, auto j, auto n, auto leaf_m, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, j);
    const auto args = xa_air_inst_args(ins);
    const auto callee = al_if(al_is_pair(args), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
    return xa_be_x64_ipra_callees_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      leaf_m,
      [&]() -> AlVal {
        if (al_is_str(callee) &&
          al_truthy(xa_be_x64_leaf_call_p(
            al_str(xa_air_inst_op(ins)),
            callee,
            xa_air_inst_attrs(ins),
            leaf_m
          ))) {
          return al_put(m, callee, true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local).
[[nodiscard]] AlVal xa_cmod_map_p(auto m) {
  return ((!al_is_null(m)) && (!al_is_sym(m)) && (!al_is_pair(m)) && (al_len(m) > int64_t{0}));
}

/// Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
/// whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
/// which the narrowed clobbers never list).
[[nodiscard]] AlVal xa_be_x64_ipra_leaf_set(auto funcs, auto nhr, auto m) {
  if (al_is_null(funcs)) {
    return m;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(funcs)), "no-tc")) &&
    al_has(nhr, xa_air_fn_name(al_head(funcs))) &&
    al_truthy(xa_be_x64_ipra_int_params_p(xa_air_fn_params(al_head(funcs)))) &&
    al_truthy(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(al_head(funcs))))) {
    return xa_be_x64_ipra_leaf_set(
      al_tail(funcs),
      nhr,
      al_put(m, xa_air_fn_name(al_head(funcs)), true)
    );
  } else {
    return xa_be_x64_ipra_leaf_set(al_tail(funcs), nhr, m);
  }
}

/// True for the integer and raw-pointer AIR types that travel in GPRs only.
[[nodiscard]] AlVal xa_be_x64_ipra_int_ty_p(auto ty) {
  const auto t0 = al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_str(ty); });
  return (al_equal(t0, "i64") ||
    al_equal(t0, "i32") ||
    al_equal(t0, "i16") ||
    al_equal(t0, "i8") ||
    al_equal(t0, "b1") ||
    al_equal(t0, "ptr"));
}

/// True when every type in the list is an integer or raw pointer type.
[[nodiscard]] AlVal xa_be_x64_ipra_int_tys_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_truthy(xa_be_x64_ipra_int_ty_p(al_head(tys)))) {
    return xa_be_x64_ipra_int_tys_p(al_tail(tys));
  } else {
    return nullptr;
  }
}

/// True when every `(name type)` parameter has an integer or raw pointer type.
[[nodiscard]] AlVal xa_be_x64_ipra_int_params_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_truthy(xa_be_x64_ipra_int_ty_p(al_nth(int64_t{1}, al_head(ps))))) {
    return xa_be_x64_ipra_int_params_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when every call argument is an integer literal or an integer/pointer variable.
[[nodiscard]] AlVal xa_be_x64_ipra_int_args_p(auto args, auto valtbl) {
  if (al_is_null(args)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
    return xa_be_x64_ipra_int_args_p(al_tail(args), valtbl);
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_op_type(al_head(args), valtbl)))) {
    return xa_be_x64_ipra_int_args_p(al_tail(args), valtbl);
  } else {
    return nullptr;
  }
}

/// True when every `(name type)` destination has an integer or raw pointer type.
[[nodiscard]] AlVal xa_be_x64_ipra_int_dsts_p(auto ds) {
  if (al_is_null(ds)) {
    return true;
  } else if (al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_dst_type(al_head(ds))))) {
    return xa_be_x64_ipra_int_dsts_p(al_tail(ds));
  } else {
    return nullptr;
  }
}

/// Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR.
[[nodiscard]] AlVal xa_be_x64_ipra_record(auto ipra, auto fn, auto ir) {
  if (al_is_null(ipra) || (!(al_has(al_at_c<0>(ipra), xa_air_fn_name(fn))))) {
    return ipra;
  } else {
    const auto mask = xa_be_x64_ipra_ir_mask(
      ir,
      xa_be_x64_ipra_own_lbls(ir, AlMap{}),
      al_at_c<2>(ipra),
      int64_t{0}
    );
    if (mask < int64_t{0}) {
      return ipra;
    } else {
      return std::vector<AlVal>{
        al_at_c<0>(ipra),
        al_put(al_at_c<1>(ipra), xa_air_fn_name(fn), mask),
        xa_be_x64_ipra_put_lbls(ir, mask, al_at_c<2>(ipra)),
        al_at_c<3>(ipra),
      };
    }
  }
}

/// String labels defined in a function's IR (its entry label and aliases).
[[nodiscard]] AlVal xa_be_x64_ipra_own_lbls(auto ir, auto m) {
  if (al_is_null(ir)) {
    return m;
  } else if ((al_head(al_head(ir)) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return xa_be_x64_ipra_own_lbls(al_tail(ir), al_put(m, al_nth(int64_t{1}, al_head(ir)), true));
  } else {
    return xa_be_x64_ipra_own_lbls(al_tail(ir), m);
  }
}

/// Maps every string label defined in `ir` to `mask`.
[[nodiscard]] AlVal xa_be_x64_ipra_put_lbls(auto ir, auto mask, auto m) {
  if (al_is_null(ir)) {
    return m;
  } else if ((al_head(al_head(ir)) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return xa_be_x64_ipra_put_lbls(
      al_tail(ir),
      mask,
      al_put(m, al_nth(int64_t{1}, al_head(ir)), mask)
    );
  } else {
    return xa_be_x64_ipra_put_lbls(al_tail(ir), mask, m);
  }
}

/// Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
/// no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
[[nodiscard]] AlVal xa_be_x64_ipra_tgt_mask(auto tgt, auto own, auto lbl_m) {
  if (al_is_int(tgt)) {
    return int64_t{0};
  } else if (!al_is_str(tgt)) {
    return int64_t{-1};
  } else if (al_has(own, tgt)) {
    return int64_t{0};
  } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
    return int64_t{0};
  } else if (al_has(lbl_m, tgt)) {
    return al_get(lbl_m, tgt);
  } else {
    return int64_t{-1};
  }
}

/// GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
/// an FP/SIMD register.
[[nodiscard]] AlVal xa_be_x64_ipra_ins_mask(auto ins, auto own, auto lbl_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{9}:
      {
        return xa_be_x64_ipra_tgt_mask(al_nth(int64_t{1}, ins), own, lbl_m);
      }
      case int64_t{5}:
      case int64_t{6}:
      {
        return xa_be_x64_ipra_tgt_mask(al_nth(int64_t{2}, ins), own, lbl_m);
      }
      case int64_t{7}:
      case int64_t{8}:
      {
        return xa_be_x64_ipra_tgt_mask(al_nth(int64_t{1}, ins), own, lbl_m);
      }
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{75}:
      {
        return int64_t{0};
      }
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{57}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{79}:
      case int64_t{92}:
      {
        return int64_t{-1};
      }
      default: break;
    }
  }
  return xa_be_x64_ccw_ins_gpr_mask(ins);
}

/// Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
/// every function's own frame), or -1 as soon as one instruction is unknown.
[[nodiscard]] AlVal xa_be_x64_ipra_ir_mask(auto ir, auto own, auto lbl_m, auto acc) {
  if (al_is_null(ir)) {
    return (acc & int64_t{4039});
  } else {
    const auto m = xa_be_x64_ipra_ins_mask(al_head(ir), own, lbl_m);
    if (m < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xa_be_x64_ipra_ir_mask(al_tail(ir), own, lbl_m, (acc | m));
    }
  }
}

/// Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated).
[[nodiscard]] AlVal xa_be_x64_ipra_gpr_name(auto r) {
  const auto xar_case_k = r;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "rax";
      }
      case int64_t{1}:
      {
        return "rcx";
      }
      case int64_t{2}:
      {
        return "rdx";
      }
      case int64_t{6}:
      {
        return "rsi";
      }
      case int64_t{7}:
      {
        return "rdi";
      }
      case int64_t{8}:
      {
        return "r8";
      }
      case int64_t{9}:
      {
        return "r9";
      }
      case int64_t{10}:
      {
        return "r10";
      }
      default: break;
    }
  }
  return nullptr;
}

/// Register names for the bits of `mask` among `regs`.
[[nodiscard]] AlVal xa_be_x64_ipra_mask_names(auto regs, auto mask, auto acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else if ((mask & al_shl(int64_t{1}, al_head(regs))) == int64_t{0}) {
    return xa_be_x64_ipra_mask_names(al_tail(regs), mask, acc);
  } else {
    return xa_be_x64_ipra_mask_names(
      al_tail(regs),
      mask,
      al_cons(xa_be_x64_ipra_gpr_name(al_head(regs)), acc)
    );
  }
}

/// Mask of the first `n` SysV integer argument registers (rdi rsi rdx rcx r8 r9), written by the call setup.
[[nodiscard]] AlVal xa_be_x64_ipra_arg_mask(auto n) {
  const auto xar_case_k = n;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return int64_t{0};
      }
      case int64_t{1}:
      {
        return int64_t{128};
      }
      case int64_t{2}:
      {
        return int64_t{192};
      }
      case int64_t{3}:
      {
        return int64_t{196};
      }
      case int64_t{4}:
      {
        return int64_t{198};
      }
      case int64_t{5}:
      {
        return int64_t{454};
      }
      default: break;
    }
  }
  return int64_t{966};
}

/// Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
/// xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
[[nodiscard]] AlVal xa_be_x64_ipra_apply(auto mir, auto air_fn, auto ipra_m) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  if (al_is_null(ipra_m) ||
    (al_len(ipra_m) == int64_t{0}) ||
    al_truthy(xa_air_ra_blocks_have_handler_p(blocks, int64_t{0}, xa_air_v_nblks(blocks)))) {
    return mir;
  } else {
    const auto mfn = al_nth(int64_t{0}, mir);
    return al_cons(al_vec_set(mfn, int64_t{3}, xa_be_x64_ipra_apply_blks(
      blocks,
      int64_t{0},
      xa_air_v_nblks(blocks),
      xa_air_ra_mfn_blks(mfn),
      ipra_m,
      xa_air_fn_valtbl(air_fn)
    )), al_tail(mir));
  }
}

/// Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector.
[[nodiscard]] AlVal xa_be_x64_ipra_apply_blks(auto blocks, auto i, auto n, auto mblks, auto ipra_m, auto valtbl) {
  if (i >= n) {
    return mblks;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    const auto mb = al_vec_ref(mblks, i);
    const auto ms = xa_air_ra_mblk_minsts(mb);
    const auto ms1 = xa_be_x64_ipra_apply_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      ms,
      ipra_m,
      valtbl
    );
    return xa_be_x64_ipra_apply_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_eq(ms1, ms), [&]() { return mblks; }, [&]() { return al_vec_set(mblks, i, al_vec_set(mb, int64_t{4}, ms1)); }),
      ipra_m,
      valtbl
    );
  }
}

/// Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
/// the updated instruction vector.
[[nodiscard]] AlVal xa_be_x64_ipra_apply_insts(auto insts, auto j, auto n, auto minsts, auto ipra_m, auto valtbl) {
  if (j >= n) {
    return minsts;
  } else {
    const auto mi = al_vec_ref(minsts, j);
    const auto mask = xa_be_x64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl);
    return xa_be_x64_ipra_apply_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (mask >= int64_t{0}) {
          return al_vec_set(minsts, j, xa_air_ra_mk_minst(
            al_at_c<0>(mi),
            al_at_c<1>(mi),
            al_at_c<2>(mi),
            al_cons("flags", xa_be_x64_ipra_mask_names(
              sexp(
                int64_t{0},
                int64_t{1},
                int64_t{2},
                int64_t{6},
                int64_t{7},
                int64_t{8},
                int64_t{9},
                int64_t{10}
              ),
              mask,
              nullptr
            )),
            int64_t{0}
          ));
        } else {
          return minsts;
        }
      }(),
      ipra_m,
      valtbl
    );
  }
}

/// Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
/// integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
/// cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
/// stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
[[nodiscard]] AlVal xa_be_x64_ipra_site_mask(auto ins, auto mi, auto ipra_m, auto valtbl) {
  const auto args = xa_air_inst_args(ins);
  const auto callee = al_if(al_is_pair(args), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
  if (al_is_str(callee) &&
    al_has(ipra_m, callee) &&
    (al_at_c<4>(mi) == int64_t{2}) &&
    (xa_list_len(al_tail(args)) <= int64_t{6}) &&
    al_truthy(xa_be_x64_ipra_int_args_p(al_tail(args), valtbl)) &&
    al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins))) &&
    al_truthy(xa_be_x64_leaf_call_p(
      al_str(xa_air_inst_op(ins)),
      callee,
      xa_air_inst_attrs(ins),
      ipra_m
    ))) {
    return (al_get(ipra_m, callee) | (int64_t{1} | xa_be_x64_ipra_arg_mask(xa_list_len(al_tail(args)))));
  } else {
    return int64_t{-1};
  }
}

/// Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
[[nodiscard]] AlVal xa_be_x64_compile_fn_with_facts_nhr(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns, auto nhr_ctx) {
  return xa_be_x64_compile_fn_with_facts_ipra(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nogc_fns,
    nhr_ctx,
    nullptr
  );
}

/// As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
[[nodiscard]] AlVal xa_be_x64_compile_fn_with_facts_ipra(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns, auto nhr_ctx, auto ipra_m) {
  const auto wide_site = xa_be_x64_wide_abi_site(air_l_fn);
  if (al_is_null(wide_site)) {
    return xa_be_x64_compile_fn_ra_sv_td_ipra(
      air_l_fn,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      sv_m,
      nullptr,
      nogc_fns,
      nhr_ctx,
      ipra_m
    );
  } else {
    return xa_air_err(al_cat("x64 SIMD: 256-bit vector crosses a function boundary as ", al_cat(wide_site, al_cat(" in ", al_str(xa_air_fn_name(air_l_fn))))));
  }
}

/// Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check).
// local
[[nodiscard]] AlVal xa_be_x64_compile_fn_with_facts(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns) {
  return xa_be_x64_compile_fn_with_facts_nhr(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nogc_fns,
    al_sym("local")
  );
}

/// Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
/// a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
[[nodiscard]] AlVal xa_be_x64_compile_fn_with_tgt(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target) {
  return xa_be_x64_compile_fn_with_facts(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    nullptr,
    nullptr
  );
}

/// An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups.
[[nodiscard]] AlVal xa_be_x64_map_or_nil(auto m) {
  if (al_len(m) == int64_t{0}) {
    return nullptr;
  } else {
    return m;
  }
}

/// MIR build (with the `nogc-fns` callee set) plus allocation `(air-fn mir-res ra-res)`: small constants live across a
/// safepoint are first cloned at their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function
/// is re-lowered once with the spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no
/// larger. The O(N) fast allocator does neither.
[[nodiscard]] AlVal xa_be_x64_ra_remat(auto air_fn0, auto fast_ra_p, auto check_p, auto target, auto nogc_fns) {
  return xa_be_x64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, nogc_fns, nullptr, nullptr);
}

/// xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
/// optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
/// (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
/// allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
/// allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
/// compile.
[[nodiscard]] AlVal xa_be_x64_ra_remat_ipra(auto air_fn00, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m, auto fn_lbl_map) {
  const auto dual = xa_air_opt_lv_avx2_p(air_fn00);
  const auto r = [&]() -> AlVal {
    if (al_truthy(dual) && al_truthy(fast_ra_p)) {
      return nullptr;
    } else {
      return xa_be_x64_ra_remat_core(
        air_fn00,
        fast_ra_p,
        check_p,
        target,
        nogc_fns,
        ipra_m,
        fn_lbl_map
      );
    }
  }();
  if (al_truthy(dual) &&
    (al_is_null(r) ||
      al_truthy(xa_be_x64_wide_unlowered_p(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, al_nth(int64_t{1}, r)),
        xa_air_ra_res_loc_map(al_nth(int64_t{2}, r))
      )))) {
    return xa_be_x64_ra_remat_core(
      xa_air_opt_lv_avx2_strip_fn(air_fn00),
      fast_ra_p,
      check_p,
      target,
      nogc_fns,
      ipra_m,
      fn_lbl_map
    );
  } else {
    return r;
  }
}

/// Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split).
[[nodiscard]] AlVal xa_be_x64_r1w_fix_params(auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    return xa_be_x64_r1w_fix_params(
      al_tail(params),
      al_if(al_equal(ty, "val"), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`.
[[nodiscard]] AlVal xa_be_x64_r1w_pneed_insts(auto insts, auto i, auto n, auto mask) {
  if ((i >= n) || (mask == int64_t{3})) {
    return mask;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto m1 = al_if(al_truthy(xa_air_l_r1w_call_ins_p(ins)), [&]() { return (mask | int64_t{1}); }, [&]() { return mask; });
    const auto m2 = [&]() -> AlVal {
      if (al_equal(op, "l.fix.word") &&
        al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) {
        return (m1 | int64_t{2});
      } else {
        return m1;
      }
    }();
    return xa_be_x64_r1w_pneed_insts(insts, al_fx_add(i, int64_t{1}), n, m2);
  }
}

/// True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`.
[[nodiscard]] AlVal xa_be_x64_r1w_pneed_p(auto blocks, auto b, auto nb, auto mask) {
  if (mask == int64_t{3}) {
    return true;
  } else if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_be_x64_r1w_pneed_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_x64_r1w_pneed_insts(insts, int64_t{0}, al_len(insts), mask)
    );
  }
}

/// True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_guard_safe_op_p(auto op) {
  return (al_equal(op, "l.val.bits") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shr") ||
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
    al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "h.const"));
}

/// Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_var_imm_eq(auto as, auto k) {
  if (!(al_is_pair(as) && al_is_pair(al_tail(as)) && al_is_null(al_tail(al_tail(as))))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(a1), k)) {
      return xa_air_v_op_arg1(a0);
    } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(a0), k)) {
      return xa_air_v_op_arg1(a1);
    } else {
      return nullptr;
    }
  }
}

/// Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
/// resetting whenever a MIR-block-splitting or unsafe op intervenes.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_blk_bits(auto insts, auto i, auto end, auto bits_m) {
  if (i >= end) {
    return bits_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (!al_truthy(xa_be_x64_r1w_guard_safe_op_p(op))) {
      return xa_be_x64_r1w_blk_bits(insts, al_fx_add(i, int64_t{1}), end, AlMap{});
    } else if (al_equal(op, "l.val.bits") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      return xa_be_x64_r1w_blk_bits(
        insts,
        al_fx_add(i, int64_t{1}),
        end,
        al_put(bits_m, xa_air_v_dst_name(al_head(ds)), xa_air_v_op_arg1(al_head(as)))
      );
    } else {
      return xa_be_x64_r1w_blk_bits(insts, al_fx_add(i, int64_t{1}), end, bits_m);
    }
  }
}

/// Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_csp_raw_pairs(auto pos, auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else {
    const auto sv = al_head(pairs);
    const auto rl = al_nth(int64_t{0}, sv);
    const auto sl = al_nth(int64_t{1}, sv);
    return xa_be_x64_r1w_csp_raw_pairs(
      pos,
      al_tail(pairs),
      al_if((al_truthy(xa_air_ra_raw_slot_p(sl)) && al_is_str(rl)), [&]() { return al_put(m, rl, al_cons(pos, al_get(m, rl))); }, [&]() { return m; })
    );
  }
}

/// Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_csp_raw_pos(auto plan, auto m) {
  if (al_is_null(plan)) {
    return m;
  } else {
    const auto ent = al_head(plan);
    return xa_be_x64_r1w_csp_raw_pos(
      al_tail(plan),
      xa_be_x64_r1w_csp_raw_pairs(al_head(ent), al_tail(ent), m)
    );
  }
}

/// Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_rev_pos_m(auto ks, auto m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_x64_r1w_rev_pos_m(
      al_tail(ks),
      m,
      al_put(acc, al_head(ks), al_reverse(al_get(m, al_head(ks))))
    );
  }
}

/// Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_csp_raw_vids_loop(auto ivs, auto loc_map, auto rpos_m, auto acc) {
  if (al_is_null(ivs)) {
    return acc;
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto loc = al_get(loc_map, vid);
    const auto ps = al_if(al_is_str(loc), [&]() { return al_get(rpos_m, loc); }, [&]() { return nullptr; });
    const auto hit = (al_is_pair(ps) &&
      al_is_pair(xa_air_ra_ranges_keep_across(ps, xa_air_ra_iv_ranges(iv), nullptr)));
    return xa_be_x64_r1w_csp_raw_vids_loop(
      al_tail(ivs),
      loc_map,
      rpos_m,
      al_if(al_truthy(hit), [&]() { return al_put(acc, vid, true); }, [&]() { return acc; })
    );
  }
}

/// Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_csp_raw_vids(auto ra, auto loc_map) {
  const auto plan = xa_air_ra_res_save_plan(ra);
  if (al_is_null(plan)) {
    return AlMap{};
  } else {
    const auto rpm0 = xa_be_x64_r1w_csp_raw_pos(plan, AlMap{});
    if (al_len(rpm0) == int64_t{0}) {
      return AlMap{};
    } else {
      const auto rpm = xa_be_x64_r1w_rev_pos_m(al_map_keys(rpm0), rpm0, AlMap{});
      const auto ivi = xa_air_ra_res_ivinfo(ra);
      if (al_is_null(ivi)) {
        return AlMap{};
      } else {
        return xa_be_x64_r1w_csp_raw_vids_loop(xa_air_ra_ivinfo_ivs(ivi), loc_map, rpm, AlMap{});
      }
    }
  }
}

/// True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
/// Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
/// the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_raw_spilled_p(auto vn, auto vmap, auto loc_map) {
  const auto vid = xa_air_ra_vmap_get(vmap, vn);
  const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
  return al_and((!al_is_null(loc)), [&]() -> AlVal { return xa_air_ra_raw_slot_p(loc); });
}

/// True when SSA name `vn` is assigned a GPR (not a stack slot).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_gpr_clean_p(auto vn, auto vmap, auto loc_map) {
  const auto vid = xa_air_ra_vmap_get(vmap, vn);
  const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
  return al_is_str(loc);
}

/// True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
/// any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_dec_reg_p(auto vn, auto vmap, auto loc_map, auto raw_vids) {
  const auto vid = xa_air_ra_vmap_get(vmap, vn);
  const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
  return (al_is_str(loc) &&
    (!(al_has(raw_vids, vid))) &&
    (!(al_equal(loc, "r12"))) &&
    (!(al_equal(loc, "r13"))) &&
    (!(al_equal(loc, "r14"))) &&
    (!(al_equal(loc, "r15"))) &&
    (!(al_equal(loc, "rsp"))) &&
    (!(al_equal(loc, "rbp"))));
}

/// Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
/// returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
/// Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
/// `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
/// `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_blk_guard(auto blk, auto blocks, auto blkidx, auto pm0, auto ucm, auto vmap, auto loc_map) {
  const auto tm = xa_air_blk_term(blk);
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  if (!((ni >= int64_t{2}) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    al_is_null(xa_air_term_attrs(tm)) &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto cname = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto tref = al_nth(int64_t{1}, ta);
    const auto fref = al_nth(int64_t{2}, ta);
    const auto tnm = xa_air_v_op_arg1(tref);
    const auto fnm = xa_air_v_op_arg1(fref);
    const auto tid = al_get(blkidx, tnm);
    const auto fid = al_get(blkidx, fnm);
    const auto last_ins = al_vec_ref(insts, al_fx_sub(ni, int64_t{1}));
    const auto lop = al_str(xa_air_inst_op(last_ins));
    const auto lds = xa_air_inst_dsts(last_ins);
    const auto mname = [&]() -> AlVal {
      if ((al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) &&
        al_is_pair(lds) &&
        al_is_null(al_tail(lds)) &&
        al_equal(xa_air_v_dst_name(al_head(lds)), cname) &&
        al_equal(xa_be_x64_use_cnt(ucm, cname), int64_t{1})) {
        return xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(last_ins), int64_t{0});
      } else {
        return nullptr;
      }
    }();
    const auto succ_id = [&]() -> AlVal {
      if (al_is_null(mname)) {
        return int64_t{-1};
      } else if (al_equal(lop, "l.eq")) {
        return tid;
      } else {
        return fid;
      }
    }();
    const auto succ_ref = al_if(al_equal(lop, "l.eq"), [&]() { return tref; }, [&]() { return fref; });
    if (al_is_null(mname) ||
      (!al_is_int(tid)) ||
      (!al_is_int(fid)) ||
      (tid == fid) ||
      (!al_is_int(succ_id)) ||
      (succ_id <= int64_t{0}) ||
      (!(al_is_null(al_nth(int64_t{2}, succ_ref)))) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, succ_id)), "handler")) ||
      (!(al_equal(xa_be_x64_use_cnt(ucm, mname), int64_t{1})))) {
      return nullptr;
    } else {
      const auto prev_ins = al_vec_ref(insts, al_fx_sub(ni, int64_t{2}));
      const auto pop = al_str(xa_air_inst_op(prev_ins));
      const auto pds = xa_air_inst_dsts(prev_ins);
      const auto xname = [&]() -> AlVal {
        if (al_equal(pop, "l.and") &&
          al_is_pair(pds) &&
          al_is_null(al_tail(pds)) &&
          al_equal(xa_air_v_dst_name(al_head(pds)), mname) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(pds))), "i64")) {
          return xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(prev_ins), int64_t{7});
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(xname)) {
        return nullptr;
      } else {
        const auto bm2 = xa_be_x64_r1w_blk_bits(insts, int64_t{0}, al_fx_sub(ni, int64_t{2}), AlMap{});
        if (al_has(bm2, xname)) {
          const auto p = al_get(bm2, xname);
          if (al_truthy(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map))) {
            const auto p_ok = al_and(
              (!(al_truthy(xa_be_x64_r1w_raw_spilled_p(p, vmap, loc_map)))),
              [&]() -> AlVal {
                return al_or(
                  al_has(pm0, p),
                  [&]() -> AlVal {
                    return xa_be_x64_r1w_gpr_clean_p(p, vmap, loc_map);
                  }
                );
              }
            );
            return al_cons(succ_id, al_if(al_truthy(p_ok), [&]() { return al_list(p, xname); }, [&]() { return al_list(xname); }));
          } else {
            return nullptr;
          }
        } else if (ni < int64_t{3}) {
          return nullptr;
        } else {
          const auto ins3 = al_vec_ref(insts, al_fx_sub(ni, int64_t{3}));
          const auto op3 = al_str(xa_air_inst_op(ins3));
          const auto ds3 = xa_air_inst_dsts(ins3);
          const auto as3 = xa_air_inst_args(ins3);
          if (!(al_equal(op3, "l.or") &&
            al_is_pair(ds3) &&
            al_is_null(al_tail(ds3)) &&
            al_equal(xa_air_v_dst_name(al_head(ds3)), xname) &&
            al_equal(xa_be_x64_use_cnt(ucm, xname), int64_t{1}) &&
            al_is_pair(as3) &&
            al_is_pair(al_tail(as3)) &&
            al_is_null(al_tail(al_tail(as3))) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as3)), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as3)), al_sym("var")))) {
            return nullptr;
          } else {
            const auto b0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as3));
            const auto b1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as3));
            const auto bm3 = xa_be_x64_r1w_blk_bits(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), AlMap{});
            if (al_has(bm3, b0) &&
              al_has(bm3, b1) &&
              al_truthy(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map)) &&
              al_truthy(xa_be_x64_r1w_gpr_clean_p(b0, vmap, loc_map)) &&
              al_truthy(xa_be_x64_r1w_gpr_clean_p(b1, vmap, loc_map))) {
              const auto p0 = al_get(bm3, b0);
              const auto p1 = al_get(bm3, b1);
              const auto g0 = al_list(b0, b1);
              const auto g1 = [&]() -> AlVal {
                if ((!(al_truthy(xa_be_x64_r1w_raw_spilled_p(p0, vmap, loc_map)))) &&
                  (al_has(pm0, p0) || al_truthy(xa_be_x64_r1w_gpr_clean_p(p0, vmap, loc_map)))) {
                  return al_cons(p0, g0);
                } else {
                  return g0;
                }
              }();
              const auto g2 = [&]() -> AlVal {
                if ((!(al_truthy(xa_be_x64_r1w_raw_spilled_p(p1, vmap, loc_map)))) &&
                  (al_has(pm0, p1) || al_truthy(xa_be_x64_r1w_gpr_clean_p(p1, vmap, loc_map)))) {
                  return al_cons(p1, g1);
                } else {
                  return g1;
                }
              }();
              return al_cons(succ_id, g2);
            } else {
              return nullptr;
            }
          }
        }
      }
    }
  }
}

/// Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_all_guards(auto blocks, auto b, auto nb, auto blkidx, auto pm0, auto ucm, auto vmap, auto loc_map, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_x64_r1w_all_guards(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      pm0,
      ucm,
      vmap,
      loc_map,
      al_cons(xa_be_x64_r1w_blk_guard(al_vec_ref(blocks, b), blocks, blkidx, pm0, ucm, vmap, loc_map), acc)
    );
  }
}

/// Insert all keys in list `ks` into map `m`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_put_all(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_x64_r1w_put_all(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Intersect map `m1` (whose keys are `ks`) with map `m2`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_map_inter(auto ks, auto m1, auto m2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_has(m2, al_head(ks))) {
    return xa_be_x64_r1w_map_inter(al_tail(ks), m1, m2, al_put(acc, al_head(ks), true));
  } else {
    return xa_be_x64_r1w_map_inter(al_tail(ks), m1, m2, acc);
  }
}

/// Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_edge_guards(auto src, auto dst, auto g_in, auto guards) {
  const auto gb0 = al_get(g_in, src);
  const auto gb = al_if(al_is_null(gb0), [&]() { return AlMap{}; }, [&]() { return gb0; });
  const auto gd = al_vec_ref(guards, src);
  if ((!al_is_null(gd)) && (dst == al_head(gd))) {
    return xa_be_x64_r1w_put_all(al_tail(gd), gb);
  } else {
    return gb;
  }
}

/// Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_gf_edges(auto b, auto ops, auto blocks, auto blkidx, auto guards, auto g_in, auto chg) {
  if (al_is_null(ops)) {
    return al_cons(g_in, chg);
  } else {
    const auto a = al_head(ops);
    const auto br = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto sid = al_if(al_is_null(br), [&]() { return nullptr; }, [&]() { return al_get(blkidx, xa_air_v_op_arg1(br)); });
    if ((!al_is_int(sid)) ||
      (sid <= int64_t{0}) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sid)), "handler"))) {
      return xa_be_x64_r1w_gf_edges(b, al_tail(ops), blocks, blkidx, guards, g_in, chg);
    } else {
      const auto eg = xa_be_x64_r1w_edge_guards(b, sid, g_in, guards);
      const auto cur = al_get(g_in, sid);
      if (al_is_null(cur)) {
        return xa_be_x64_r1w_gf_edges(
          b,
          al_tail(ops),
          blocks,
          blkidx,
          guards,
          al_put(g_in, sid, eg),
          true
        );
      } else {
        const auto inter = xa_be_x64_r1w_map_inter(al_map_keys(cur), cur, eg, AlMap{});
        if (al_len(inter) < al_len(cur)) {
          return xa_be_x64_r1w_gf_edges(
            b,
            al_tail(ops),
            blocks,
            blkidx,
            guards,
            al_put(g_in, sid, inter),
            true
          );
        } else {
          return xa_be_x64_r1w_gf_edges(b, al_tail(ops), blocks, blkidx, guards, g_in, chg);
        }
      }
    }
  }
}

/// One forward intersection sweep of guard facts across `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_gf_sweep(auto blocks, auto b, auto nb, auto blkidx, auto guards, auto g_in, auto chg) {
  if (b >= nb) {
    return al_cons(g_in, chg);
  } else if (!(al_has(g_in, b))) {
    return xa_be_x64_r1w_gf_sweep(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, guards, g_in, chg);
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    if (al_is_null(tm)) {
      return xa_be_x64_r1w_gf_sweep(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, guards, g_in, chg);
    } else {
      const auto r = xa_be_x64_r1w_gf_edges(b, xa_air_term_args(tm), blocks, blkidx, guards, g_in, chg);
      return xa_be_x64_r1w_gf_sweep(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        guards,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
/// and unreachable/unguarded paths).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_guard_flow_loop(auto blocks, auto nb, auto blkidx, auto guards, auto g_in) {
  const auto r = xa_be_x64_r1w_gf_sweep(blocks, int64_t{0}, nb, blkidx, guards, g_in, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, al_head(r));
  } else {
    return al_head(r);
  }
}

/// Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_gf_seed_handlers(auto blocks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
    return xa_be_x64_r1w_gf_seed_handlers(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(m, b, AlMap{})
    );
  } else {
    return xa_be_x64_r1w_gf_seed_handlers(blocks, al_fx_add(b, int64_t{1}), nb, m);
  }
}

/// Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_guard_flow(auto blocks, auto nb, auto blkidx, auto guards) {
  return xa_be_x64_r1w_guard_flow_loop(
    blocks,
    nb,
    blkidx,
    guards,
    xa_be_x64_r1w_gf_seed_handlers(
      blocks,
      int64_t{0},
      nb,
      al_put(AlMap{}, int64_t{0}, AlMap{})
    )
  );
}

/// True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_mul8_p(auto op, auto args) {
  return ((al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(al_nth(int64_t{0}, args))) &&
        (!(al_is_f64(xa_air_v_op_arg1(al_nth(int64_t{0}, args))))) &&
        (al_mod(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), int64_t{8}) == int64_t{0})) ||
      (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
        (!(al_is_f64(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) &&
        (al_mod(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{8}) == int64_t{0}))));
}

/// True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
/// or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_clears_x64_p(auto ins) {
  return al_or(
    xa_air_l_r1w_clears_p(ins),
    [&]() -> AlVal {
      return xa_be_x64_r1w_mul8_p(al_str(xa_air_inst_op(ins)), xa_air_inst_args(ins));
    }
  );
}

/// True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_arg_p(auto a, auto ok_i64, auto gb) {
  const auto tg = xa_air_v_op_tag(a);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(a);
    return (al_is_int(k) && (!al_is_f64(k)) && (al_mod(k, int64_t{8}) == int64_t{0}));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(a);
    return (al_has(ok_i64, v) || al_has(gb, v));
  } else {
    return nullptr;
  }
}

/// Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
/// `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_entry_vk1_vals(auto params, auto gpr_i, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto is_fp = (al_equal(ty, "f64") || al_equal(ty, "f32"));
    const auto next_g = al_if(al_truthy(is_fp), [&]() { return gpr_i; }, [&]() { return al_fx_add(gpr_i, int64_t{1}); });
    const auto ok = (al_equal(ty, "val") && (gpr_i < int64_t{6}));
    return xa_be_x64_r1w_entry_vk1_vals(
      al_tail(params),
      next_g,
      al_if(al_truthy(ok), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_imm32_p(auto a) {
  return al_and(
    al_eq(xa_air_v_op_tag(a), al_sym("imm-i")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto k = xa_air_v_op_arg1(a);
        return (al_is_int(k) &&
          (!al_is_f64(k)) &&
          (k >= int64_t{-2147483648}) &&
          (k <= int64_t{2147483647}));
      }();
    }
  );
}

/// True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
/// `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_preserves_vk1_p(auto ins, auto ok_val, auto ok_i64, auto gb, auto dec_m) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  if (al_truthy(xa_be_x64_r1w_clears_x64_p(ins))) {
    return true;
  } else if (al_equal(op, "l.val.bits")) {
    return al_and(
      al_is_pair(as),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto v = xa_air_v_op_arg1(al_head(as));
              return (al_has(ok_val, v) || al_has(gb, v));
            }();
          }
        );
      }
    );
  } else if (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf")) {
    return al_and(
      al_is_pair(as),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(as)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{0}, as), ok_i64, gb),
              [&]() -> AlVal {
                return xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{1}, as), ok_i64, gb);
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{0}, as), ok_i64, gb))) {
    return true;
  } else if ((al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as))) {
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    return al_or(
      al_and(
        xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb),
        [&]() -> AlVal {
          return xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb);
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb),
            [&]() -> AlVal {
              return xa_be_x64_r1w_imm32_p(a1);
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_equal(op, "l.mul"),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb),
                    [&]() -> AlVal {
                      return xa_be_x64_r1w_imm32_p(a0);
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb),
                    [&]() -> AlVal {
                      return (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && al_has(dec_m, xa_air_v_op_arg1(a1)));
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb),
                      [&]() -> AlVal {
                        return (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_has(dec_m, xa_air_v_op_arg1(a0)));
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
  } else if (al_equal(op, "l.select") && (xa_list_len(as) >= int64_t{3})) {
    return al_and(
      xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{1}, as), ok_i64, gb),
      [&]() -> AlVal {
        return xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{2}, as), ok_i64, gb);
      }
    );
  } else {
    return nullptr;
  }
}

/// Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
/// AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
/// `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
/// unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_rt_vk1_p(auto tgt) {
  return al_and(
    al_is_str(tgt),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = tgt;
        if (al_equal(xar_case_k, "rt_b_bytes_skip_ws") || al_equal(xar_case_k, "rt_b_bytes_scan_atom") || al_equal(xar_case_k, "rt_b_bytes_find_byte") || al_equal(xar_case_k, "rt_b_bytes_find_byte_in") || al_equal(xar_case_k, "rt_b_bytes_find_html_special") || al_equal(xar_case_k, "rt_b_len") || al_equal(xar_case_k, "rt_b_vec_len") || al_equal(xar_case_k, "rt_b_str_len") || al_equal(xar_case_k, "rt_b_map_len") || al_equal(xar_case_k, "rt_b_at") || al_equal(xar_case_k, "rt_b_vec_ref") || al_equal(xar_case_k, "rt_b_car") || al_equal(xar_case_k, "rt_b_cdr") || al_equal(xar_case_k, "rt_b_nth") || al_equal(xar_case_k, "rt_b_map_get") || al_equal(xar_case_k, "rt_b_map_get_id_sub") || al_equal(xar_case_k, "rt_b_map_get_sym_raw") || al_equal(xar_case_k, "rt_b_map_has_sym_raw") || al_equal(xar_case_k, "rt_b_map_get_str_sub") || al_equal(xar_case_k, "rt_add2") || al_equal(xar_case_k, "rt_sub2") || al_equal(xar_case_k, "rt_mul2") || al_equal(xar_case_k, "rt_div2") || al_equal(xar_case_k, "rt_mod2") || al_equal(xar_case_k, "rt_neg") || al_equal(xar_case_k, "rt_add2_fold") || al_equal(xar_case_k, "rt_sub2_fold") || al_equal(xar_case_k, "rt_mul2_fold") || al_equal(xar_case_k, "rt_i64_to_val") || al_equal(xar_case_k, "rt_u64_to_val") || al_equal(xar_case_k, "rt_str_range_to_sym") || al_equal(xar_case_k, "rt_str_range_to_str")) {
          return true;
        } else {
          return nullptr;
        }
      }();
    }
  );
}

/// True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_f64abi_p(auto s) {
  return (al_is_str(s) &&
    (al_len(s) >= int64_t{4}) &&
    al_string_eq_at(s, al_fx_sub(al_len(s), int64_t{4}), "$f64"));
}

/// True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_ipra_tgt_p(auto tgt, auto ipra_m) {
  return (al_is_str(tgt) && (!al_is_null(ipra_m)) && al_has(ipra_m, tgt));
}

/// Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
/// (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_seed_mv_vals(auto ds, auto idx, auto ok_val) {
  if (al_is_null(ds) || (idx >= int64_t{4})) {
    return ok_val;
  } else {
    const auto d = al_head(ds);
    if (al_equal(al_str(xa_air_v_dst_type(d)), "val")) {
      return xa_be_x64_r1w_seed_mv_vals(
        al_tail(ds),
        al_fx_add(idx, int64_t{1}),
        al_put(ok_val, xa_air_v_dst_name(d), true)
      );
    } else {
      return ok_val;
    }
  }
}

/// True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_call_vk1_p(auto op, auto as, auto ipra_m) {
  if (al_equal(op, "call.clo")) {
    return true;
  } else if (al_equal(op, "call") || al_equal(op, "call.u")) {
    const auto tgt = al_if(al_is_pair(as), [&]() { return xa_air_v_callee_name(as); }, [&]() { return nullptr; });
    return (al_is_str(tgt) &&
      (!al_truthy(xa_be_x64_r1w_f64abi_p(tgt))) &&
      ((!(al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))) ||
        (!((al_get(ipra_m, tgt) & int64_t{1}) == int64_t{0}))));
  } else if (al_equal(op, "call.rt")) {
    const auto tgt = al_if(al_is_pair(as), [&]() { return xa_air_v_callee_name(as); }, [&]() { return nullptr; });
    return al_and(
      xa_be_x64_r1w_rt_vk1_p(tgt),
      [&]() -> AlVal {
        return ((!(al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))) ||
          (!((al_get(ipra_m, tgt) & int64_t{1}) == int64_t{0})));
      }
    );
  } else {
    return nullptr;
  }
}

/// True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_mv_call_vk1_p(auto op, auto as, auto attrs, auto ipra_m) {
  return al_and(
    (al_equal(op, "call") || al_equal(op, "call.u")),
    [&]() -> AlVal {
      return al_and(
        (!(al_is_null(xa_air_v_get_attr(attrs, "mv-exact")))),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(as),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto tgt = xa_air_v_callee_name(as);
                return (al_is_str(tgt) &&
                  (!(al_equal(tgt, "rt_b_funcall"))) &&
                  (!al_truthy(xa_be_x64_r1w_f64abi_p(tgt))) &&
                  (!(al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))));
              }();
            }
          );
        }
      );
    }
  );
}

/// Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
/// and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_seed_insts(auto insts, auto j, auto n, auto vmap, auto loc_map, auto ipra_m, auto ok_val, auto ok_i64) {
  if (j >= n) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto ins = al_vec_ref(insts, j);
    const auto ds = xa_air_inst_dsts(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d0 = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dt = al_if(al_is_pair(ds), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto ov1 = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_pair(al_tail(ds)) &&
        al_truthy(xa_be_x64_r1w_mv_call_vk1_p(op, as, xa_air_inst_attrs(ins), ipra_m))) {
        return xa_be_x64_r1w_seed_mv_vals(ds, int64_t{0}, ok_val);
      } else if ((!al_is_null(d0)) &&
        al_equal(dt, "val") &&
        ((al_equal(op, "h.const") &&
            al_is_pair(as) &&
            al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
            al_truthy([&]() -> AlVal {
              const auto k = xa_air_v_op_arg1(al_head(as));
              return al_and(
                al_is_int(k),
                [&]() -> AlVal {
                  return al_and((!al_is_f64(k)), [&]() -> AlVal { return xa_be_x64_fixnum_fits(k); });
                }
              );
            }())) ||
          al_equal(op, "l.fix.word") ||
          al_equal(op, "l.select") ||
          al_equal(op, "h.refine") ||
          al_equal(op, "l.copy") ||
          al_truthy(xa_be_x64_r1w_call_vk1_p(op, as, ipra_m)))) {
        return al_put(ok_val, d0, true);
      } else {
        return ok_val;
      }
    }();
    const auto oi1 = [&]() -> AlVal {
      if ((!al_is_null(d0)) &&
        al_equal(dt, "i64") &&
        (!(al_truthy(xa_be_x64_r1w_raw_spilled_p(d0, vmap, loc_map))))) {
        return al_put(ok_i64, d0, true);
      } else {
        return ok_i64;
      }
    }();
    return xa_be_x64_r1w_vk1_seed_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      vmap,
      loc_map,
      ipra_m,
      ov1,
      oi1
    );
  }
}

/// Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_seed_ps(auto ps, auto vmap, auto loc_map, auto ok_val, auto ok_i64) {
  if (al_is_null(ps)) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto ov1 = al_if(al_equal(ty, "val"), [&]() { return al_put(ok_val, nm, true); }, [&]() { return ok_val; });
    const auto oi1 = al_if((al_equal(ty, "i64") && (!(al_truthy(xa_be_x64_r1w_raw_spilled_p(nm, vmap, loc_map))))), [&]() { return al_put(ok_i64, nm, true); }, [&]() { return ok_i64; });
    return xa_be_x64_r1w_vk1_seed_ps(al_tail(ps), vmap, loc_map, ov1, oi1);
  }
}

/// Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_seed_blks(auto blocks, auto b, auto nb, auto vmap, auto loc_map, auto ipra_m, auto ok_val, auto ok_i64) {
  if (b >= nb) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto r0 = al_if(((b > int64_t{0}) && (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))), [&]() { return xa_be_x64_r1w_vk1_seed_ps(xa_air_blk_params(blk), vmap, loc_map, ok_val, ok_i64); }, [&]() { return al_cons(ok_val, ok_i64); });
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_be_x64_r1w_vk1_seed_insts(
      insts,
      int64_t{0},
      al_len(insts),
      vmap,
      loc_map,
      ipra_m,
      al_head(r0),
      al_tail(r0)
    );
    return xa_be_x64_r1w_vk1_seed_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vmap,
      loc_map,
      ipra_m,
      al_head(r1),
      al_tail(r1)
    );
  }
}

/// Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
/// Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
/// operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
/// `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_insts(auto insts, auto j, auto n, auto gb, auto vmap, auto loc_map, auto raw_regs, auto tm0, auto dec_m, auto ok_val, auto ok_i64) {
  if (j >= n) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto ins = al_vec_ref(insts, j);
    const auto ds = xa_air_inst_dsts(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d0 = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dt = al_if(al_is_pair(ds), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto ov1 = [&]() -> AlVal {
      if (al_is_null(d0) || (!(al_equal(dt, "val"))) || (!(al_has(ok_val, d0)))) {
        return ok_val;
      } else if (al_equal(op, "h.const") ||
        al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "call.clo") ||
        al_equal(op, "call.rt")) {
        return ok_val;
      } else if (al_equal(op, "l.fix.word")) {
        if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0")))) ||
          (al_is_pair(as) &&
            (al_truthy(xa_be_x64_r1w_vk1_arg_p(al_head(as), ok_i64, gb)) ||
              (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
                al_has(tm0, xa_air_v_op_arg1(al_head(as))))))) {
          return ok_val;
        } else {
          return al_del(ok_val, d0);
        }
      } else if (al_equal(op, "l.select") && (xa_list_len(as) >= int64_t{3})) {
        const auto a1 = al_nth(int64_t{1}, as);
        const auto a2 = al_nth(int64_t{2}, as);
        if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_truthy([&]() -> AlVal {
            const auto v1 = xa_air_v_op_arg1(a1);
            return (al_has(ok_val, v1) || al_has(gb, v1));
          }()) &&
          al_eq(xa_air_v_op_tag(a2), al_sym("var")) &&
          al_truthy([&]() -> AlVal {
            const auto v2 = xa_air_v_op_arg1(a2);
            return (al_has(ok_val, v2) || al_has(gb, v2));
          }())) {
          return ok_val;
        } else {
          return al_del(ok_val, d0);
        }
      } else if (al_equal(op, "h.refine") || al_equal(op, "l.copy")) {
        if (al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
          al_truthy([&]() -> AlVal {
            const auto v0 = xa_air_v_op_arg1(al_head(as));
            return (al_has(ok_val, v0) || al_has(gb, v0));
          }())) {
          return ok_val;
        } else {
          return al_del(ok_val, d0);
        }
      } else {
        return al_del(ok_val, d0);
      }
    }();
    const auto oi1 = [&]() -> AlVal {
      if ((!al_is_null(d0)) &&
        al_equal(dt, "i64") &&
        al_has(ok_i64, d0) &&
        (!(al_truthy(xa_be_x64_r1w_preserves_vk1_p(ins, ov1, ok_i64, gb, dec_m))))) {
        return al_del(ok_i64, d0);
      } else {
        return ok_i64;
      }
    }();
    const auto dec1 = [&]() -> AlVal {
      if (al_equal(op, "l.select") || al_truthy(xa_air_l_r1w_call_ins_p(ins))) {
        return AlMap{};
      } else if (al_equal(op, "l.sar") &&
        (!al_is_null(d0)) &&
        al_equal(dt, "i64") &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
        al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(int64_t{0}, as), oi1, gb)) &&
        al_truthy(xa_be_x64_r1w_dec_reg_p(d0, vmap, loc_map, raw_regs))) {
        return al_put(dec_m, d0, true);
      } else {
        return dec_m;
      }
    }();
    return xa_be_x64_r1w_vk1_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      gb,
      vmap,
      loc_map,
      raw_regs,
      tm0,
      dec1,
      ov1,
      oi1
    );
  }
}

/// Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_inc_edges_ops(auto src, auto ops, auto inc_m) {
  if (al_is_null(ops)) {
    return inc_m;
  } else {
    const auto a = al_head(ops);
    const auto br = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_r1w_inc_edges_ops(
      src,
      al_tail(ops),
      [&]() -> AlVal {
        if (al_is_null(br)) {
          return inc_m;
        } else {
          const auto nm = xa_air_v_op_arg1(br);
          return al_put(inc_m, nm, al_cons(al_cons(src, al_nth(int64_t{2}, br)), al_get(inc_m, nm)));
        }
      }()
    );
  }
}

/// Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_inc_edges(auto blocks, auto b, auto nb, auto inc_m) {
  if (b >= nb) {
    return inc_m;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_be_x64_r1w_inc_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(tm), [&]() { return inc_m; }, [&]() { return xa_be_x64_r1w_inc_edges_ops(b, xa_air_term_args(tm), inc_m); })
    );
  }
}

/// True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
/// or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
/// alias in `aliases`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_self_tc_p(auto op, auto ta, auto fn_lbl, auto aliases, auto fn_lbl_map) {
  return al_and(
    al_is_pair(ta),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto cn = xa_air_v_callee_name(ta);
        return al_and(
          al_is_str(cn),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto tgt = [&]() -> AlVal {
                if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
                  return xa_be_x64_fn_lbl(cn, fn_lbl_map);
                } else if (al_equal(op, "tailcall.rt") && (!al_truthy(xa_be_x64_rt_variadic_p(cn)))) {
                  return cn;
                } else {
                  return nullptr;
                }
              }();
              return ((!al_is_null(tgt)) &&
                (al_equal(tgt, fn_lbl) || (al_is_pair(aliases) && (!(al_is_null(al_member(tgt, aliases)))))));
            }();
          }
        );
      }();
    }
  );
}

/// Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
/// (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_self_tc_edges(auto blocks, auto b, auto nb, auto fn_lbl, auto aliases, auto fn_lbl_map, auto b0nm, auto inc_m) {
  if (b >= nb) {
    return inc_m;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    return xa_be_x64_r1w_self_tc_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fn_lbl,
      aliases,
      fn_lbl_map,
      b0nm,
      al_if(al_truthy(xa_be_x64_r1w_self_tc_p(op, ta, fn_lbl, aliases, fn_lbl_map)), [&]() { return al_put(inc_m, b0nm, al_cons(al_cons(b, al_tail(ta)), al_get(inc_m, b0nm))); }, [&]() { return inc_m; })
    );
  }
}

/// True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_phi_all_ok_p(auto edges, auto dst, auto idx, auto pnm, auto is_val, auto g_in, auto guards, auto ok_val, auto ok_i64) {
  if (al_is_null(edges)) {
    return true;
  } else {
    const auto ed = al_head(edges);
    const auto src = al_head(ed);
    const auto args = al_tail(ed);
    const auto eg = xa_be_x64_r1w_edge_guards(src, dst, g_in, guards);
    const auto a = al_if((idx < xa_list_len(args)), [&]() { return al_nth(idx, args); }, [&]() { return nullptr; });
    if ((!al_is_null(a)) &&
      ((al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) ||
        al_truthy([&]() -> AlVal {
          if (al_truthy(is_val)) {
            return al_and(
              al_eq(xa_air_v_op_tag(a), al_sym("var")),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto v = xa_air_v_op_arg1(a);
                  return (al_has(ok_val, v) || al_has(eg, v));
                }();
              }
            );
          } else {
            return xa_be_x64_r1w_vk1_arg_p(a, ok_i64, eg);
          }
        }()))) {
      return xa_be_x64_r1w_phi_all_ok_p(
        al_tail(edges),
        dst,
        idx,
        pnm,
        is_val,
        g_in,
        guards,
        ok_val,
        ok_i64
      );
    } else {
      return nullptr;
    }
  }
}

/// Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_phis(auto ps, auto idx, auto dst, auto edges, auto g_in, auto guards, auto ok_val, auto ok_i64) {
  if (al_is_null(ps)) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto ov1 = [&]() -> AlVal {
      if (al_equal(ty, "val") &&
        al_has(ok_val, nm) &&
        (al_is_null(edges) ||
          (!(al_truthy(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, true, g_in, guards, ok_val, ok_i64)))))) {
        return al_del(ok_val, nm);
      } else {
        return ok_val;
      }
    }();
    const auto oi1 = [&]() -> AlVal {
      if (al_equal(ty, "i64") &&
        al_has(ok_i64, nm) &&
        (al_is_null(edges) ||
          (!(al_truthy(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, nullptr, g_in, guards, ov1, ok_i64)))))) {
        return al_del(ok_i64, nm);
      } else {
        return ok_i64;
      }
    }();
    return xa_be_x64_r1w_vk1_phis(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      dst,
      edges,
      g_in,
      guards,
      ov1,
      oi1
    );
  }
}

/// One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_blks(auto blocks, auto b, auto nb, auto inc_m, auto g_in, auto guards, auto vmap, auto loc_map, auto raw_vids, auto tm0, auto ok_val, auto ok_i64) {
  if (b >= nb) {
    return al_cons(ok_val, ok_i64);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto edges = al_get(inc_m, xa_air_blk_name(blk));
    const auto r0 = [&]() -> AlVal {
      if (al_is_null(ps)) {
        return al_cons(ok_val, ok_i64);
      } else if ((b == int64_t{0}) && al_is_null(edges)) {
        return al_cons(ok_val, ok_i64);
      } else {
        return xa_be_x64_r1w_vk1_phis(ps, int64_t{0}, b, edges, g_in, guards, ok_val, ok_i64);
      }
    }();
    const auto gb0 = al_get(g_in, b);
    const auto gb = al_if(al_is_null(gb0), [&]() { return AlMap{}; }, [&]() { return gb0; });
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_be_x64_r1w_vk1_insts(
      insts,
      int64_t{0},
      al_len(insts),
      gb,
      vmap,
      loc_map,
      raw_vids,
      tm0,
      AlMap{},
      al_head(r0),
      al_tail(r0)
    );
    return xa_be_x64_r1w_vk1_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      inc_m,
      g_in,
      guards,
      vmap,
      loc_map,
      raw_vids,
      tm0,
      al_head(r1),
      al_tail(r1)
    );
  }
}

/// Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_vk1_fix(auto blocks, auto nb, auto inc_m, auto g_in, auto guards, auto vmap, auto loc_map, auto raw_vids, auto tm0, auto ok_val, auto ok_i64) {
  const auto r = xa_be_x64_r1w_vk1_blks(
    blocks,
    int64_t{0},
    nb,
    inc_m,
    g_in,
    guards,
    vmap,
    loc_map,
    raw_vids,
    tm0,
    ok_val,
    ok_i64
  );
  if ((al_len(al_head(r)) == al_len(ok_val)) && (al_len(al_tail(r)) == al_len(ok_i64))) {
    return al_tail(r);
  } else {
    return xa_be_x64_r1w_vk1_fix(
      blocks,
      nb,
      inc_m,
      g_in,
      guards,
      vmap,
      loc_map,
      raw_vids,
      tm0,
      al_head(r),
      al_tail(r)
    );
  }
}

/// True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_strip_one_p(auto ins, auto tm0, auto ok_i64, auto gb) {
  return al_and(
    al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word"),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(xa_air_inst_args(ins)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto a0 = al_head(xa_air_inst_args(ins));
                return al_and(
                  al_eq(xa_air_v_op_tag(a0), al_sym("var")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto v = xa_air_v_op_arg1(a0);
                      return (al_has(tm0, v) && (!(al_has(ok_i64, v))) && (al_is_null(gb) || (!(al_has(gb, v)))));
                    }();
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

/// Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_strip_insts(auto insts, auto i, auto n, auto tm0, auto ok_i64, auto gb, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_truthy(xa_be_x64_r1w_strip_one_p(ins, tm0, ok_i64, gb))) {
      return xa_be_x64_r1w_strip_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        tm0,
        ok_i64,
        gb,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_inst_args(ins),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), nullptr)
        ), acc),
        true
      );
    } else {
      return xa_be_x64_r1w_strip_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        tm0,
        ok_i64,
        gb,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil).
// local
[[nodiscard]] AlVal xa_be_x64_r1w_strip_blks(auto blocks, auto b, auto nb, auto tm0, auto ok_i64, auto g_in, auto acc, auto chg) {
  if (b >= nb) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto gb = al_if(al_is_null(g_in), [&]() { return nullptr; }, [&]() { return al_get(g_in, b); });
    const auto ni = xa_be_x64_r1w_strip_insts(
      insts,
      int64_t{0},
      al_len(insts),
      tm0,
      ok_i64,
      gb,
      nullptr,
      nullptr
    );
    return xa_be_x64_r1w_strip_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tm0,
      ok_i64,
      g_in,
      al_cons([&]() -> AlVal {
        if (al_is_null(ni)) {
          return blk;
        } else {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return (!al_is_null(ni)); })
    );
  }
}

/// Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
/// `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
[[nodiscard]] AlVal xa_be_x64_r1w_pt_insts(auto insts, auto j, auto n, auto vtm, auto tm) {
  if (j >= n) {
    return al_cons(vtm, tm);
  } else {
    const auto ins = al_vec_ref(insts, j);
    const auto ds = xa_air_inst_dsts(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d0 = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_is_pair(ds), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto vtaint_p = al_and(
      (!al_is_null(d0)),
      [&]() -> AlVal {
        return al_and(
          al_equal(dty, "val"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_equal(op, "l.select") && (xa_list_len(as) >= int64_t{3})) {
                return al_or(
                  xa_air_l_r1w_tainted_op_p(al_nth(int64_t{1}, as), vtm),
                  [&]() -> AlVal {
                    return xa_air_l_r1w_tainted_op_p(al_nth(int64_t{2}, as), vtm);
                  }
                );
              } else if (al_equal(op, "h.refine") || al_equal(op, "l.copy")) {
                return al_and(
                  al_is_pair(as),
                  [&]() -> AlVal {
                    return xa_air_l_r1w_tainted_op_p(al_head(as), vtm);
                  }
                );
              } else if (al_equal(op, "l.fix.word") &&
                al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) {
                return al_and(
                  al_is_pair(as),
                  [&]() -> AlVal {
                    return xa_air_l_r1w_tainted_op_p(al_head(as), tm);
                  }
                );
              } else {
                return nullptr;
              }
            }();
          }
        );
      }
    );
    const auto vtm1 = al_if(al_truthy(vtaint_p), [&]() { return al_put(vtm, d0, true); }, [&]() { return vtm; });
    const auto taint_p = al_and(
      (!al_is_null(d0)),
      [&]() -> AlVal {
        return al_and(
          al_equal(dty, "i64"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_equal(op, "l.val.bits")) {
                return (al_is_pair(as) &&
                  al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
                  al_has(vtm1, xa_air_v_op_arg1(al_head(as))));
              } else if (al_truthy(xa_be_x64_r1w_clears_x64_p(ins))) {
                return nullptr;
              } else if (al_equal(op, "l.load") || al_equal(op, "l.loadx")) {
                return nullptr;
              } else if (al_string_eq_at(op, int64_t{0}, "l.")) {
                return xa_air_l_r1w_any_tainted_p(as, tm);
              } else {
                return nullptr;
              }
            }();
          }
        );
      }
    );
    return xa_be_x64_r1w_pt_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      vtm1,
      al_if(al_truthy(taint_p), [&]() { return al_put(tm, d0, true); }, [&]() { return tm; })
    );
  }
}

/// Propagate `val` and `i64` param taint along one edge `(params, vals)`.
[[nodiscard]] AlVal xa_be_x64_r1w_pt_params(auto params, auto vals, auto vtm, auto tm) {
  if (al_is_null(params) || al_is_null(vals)) {
    return al_cons(vtm, tm);
  } else {
    const auto p = al_head(params);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto nm = xa_air_v_param_name(p);
    const auto v = al_head(vals);
    return xa_be_x64_r1w_pt_params(
      al_tail(params),
      al_tail(vals),
      al_if((al_equal(ty, "val") && al_truthy(xa_air_l_r1w_tainted_op_p(v, vtm))), [&]() { return al_put(vtm, nm, true); }, [&]() { return vtm; }),
      al_if((al_equal(ty, "i64") && al_truthy(xa_air_l_r1w_tainted_op_p(v, tm))), [&]() { return al_put(tm, nm, true); }, [&]() { return tm; })
    );
  }
}

/// Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block.
[[nodiscard]] AlVal xa_be_x64_r1w_pt_edges(auto args, auto fn, auto vtm, auto tm) {
  if (al_is_null(args)) {
    return al_cons(vtm, tm);
  } else {
    const auto a = al_head(args);
    const auto br = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto bi = al_if(al_is_null(br), [&]() { return nullptr; }, [&]() { return al_get(xa_air_fn_blkidx(fn), xa_air_v_op_arg1(br)); });
    if (al_is_int(bi)) {
      const auto r = xa_be_x64_r1w_pt_params(
        xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn), bi)),
        al_nth(int64_t{2}, br),
        vtm,
        tm
      );
      return xa_be_x64_r1w_pt_edges(al_tail(args), fn, al_head(r), al_tail(r));
    } else {
      return xa_be_x64_r1w_pt_edges(al_tail(args), fn, vtm, tm);
    }
  }
}

/// One pass of `val`-param taint over `blocks[b..nb)`.
[[nodiscard]] AlVal xa_be_x64_r1w_pt_blks(auto blocks, auto b, auto nb, auto fn, auto vtm, auto tm) {
  if (b >= nb) {
    return al_cons(vtm, tm);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ri = xa_be_x64_r1w_pt_insts(insts, int64_t{0}, al_len(insts), vtm, tm);
    const auto vtm1 = al_head(ri);
    const auto tm1 = al_tail(ri);
    const auto term = xa_air_blk_term(blk);
    if (!al_is_null(term)) {
      const auto r = xa_be_x64_r1w_pt_edges(xa_air_term_args(term), fn, vtm1, tm1);
      return xa_be_x64_r1w_pt_blks(blocks, al_fx_add(b, int64_t{1}), nb, fn, al_head(r), al_tail(r));
    } else {
      return xa_be_x64_r1w_pt_blks(blocks, al_fx_add(b, int64_t{1}), nb, fn, vtm1, tm1);
    }
  }
}

/// Fixpoint of `val`-param taint returning the candidate tainted `i64` map.
[[nodiscard]] AlVal xa_be_x64_r1w_pt_fix(auto blocks, auto nb, auto fn, auto vtm, auto tm) {
  const auto r = xa_be_x64_r1w_pt_blks(blocks, int64_t{0}, nb, fn, vtm, tm);
  if ((al_len(al_head(r)) == al_len(vtm)) && (al_len(al_tail(r)) == al_len(tm))) {
    return al_tail(r);
  } else {
    return xa_be_x64_r1w_pt_fix(blocks, nb, fn, al_head(r), al_tail(r));
  }
}

/// Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
/// candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
/// strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
/// RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
[[nodiscard]] AlVal xa_be_x64_r1w_param_ra_fn(auto fn, auto mfn, auto vmap, auto ra, auto fn_lbl_map, auto ipra_m) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  if ((nb == int64_t{0}) ||
    (!(al_truthy(xa_be_x64_r1w_pneed_p(blocks, int64_t{0}, nb, int64_t{0}))))) {
    return nullptr;
  } else {
    const auto pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn), AlMap{});
    if (al_len(pm0) == int64_t{0}) {
      return nullptr;
    } else {
      const auto tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn, pm0, AlMap{});
      if (al_len(tm0) == int64_t{0}) {
        return nullptr;
      } else {
        const auto blkidx = xa_air_fn_blkidx(fn);
        const auto loc_map = xa_air_ra_res_loc_map(ra);
        const auto raw_vids = xa_be_x64_r1w_csp_raw_vids(ra, loc_map);
        const auto ucm = xa_be_x64_count_fn_uses(blocks, nb, vmap, al_len(xa_air_ra_mfn_vregs(mfn)));
        const auto fn_lbl = xa_be_x64_fn_lbl(al_str(xa_air_fn_name(fn)), fn_lbl_map);
        const auto inc_m = xa_be_x64_r1w_self_tc_edges(
          blocks,
          int64_t{0},
          nb,
          fn_lbl,
          xa_be_x64_fn_entry_aliases(xa_air_fn_attrs(fn), nullptr),
          fn_lbl_map,
          xa_air_blk_name(al_at_c<0>(blocks)),
          xa_be_x64_r1w_inc_edges(blocks, int64_t{0}, nb, AlMap{})
        );
        const auto imm_pm0 = al_if(al_is_null(al_get(inc_m, xa_air_blk_name(al_at_c<0>(blocks)))), [&]() { return pm0; }, [&]() { return AlMap{}; });
        const auto guards = xa_be_x64_r1w_all_guards(
          blocks,
          int64_t{0},
          nb,
          blkidx,
          imm_pm0,
          ucm,
          vmap,
          loc_map,
          nullptr
        );
        const auto g_in = xa_be_x64_r1w_guard_flow(blocks, nb, blkidx, guards);
        const auto ok_v0 = xa_be_x64_r1w_entry_vk1_vals(xa_air_fn_params(fn), int64_t{0}, AlMap{});
        const auto seed = xa_be_x64_r1w_vk1_seed_blks(
          blocks,
          int64_t{0},
          nb,
          vmap,
          loc_map,
          ipra_m,
          ok_v0,
          AlMap{}
        );
        const auto ok_i64 = xa_be_x64_r1w_vk1_fix(
          blocks,
          nb,
          inc_m,
          g_in,
          guards,
          vmap,
          loc_map,
          raw_vids,
          tm0,
          al_head(seed),
          al_tail(seed)
        );
        const auto nbs = xa_be_x64_r1w_strip_blks(blocks, int64_t{0}, nb, tm0, ok_i64, g_in, nullptr, nullptr);
        if (al_is_null(nbs)) {
          return nullptr;
        } else {
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nbs,
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            blkidx,
            xa_air_fn_attrs(fn)
          );
        }
      }
    }
  }
}

/// Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_strip_all_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  if ((nb == int64_t{0}) ||
    (!(al_truthy(xa_be_x64_r1w_pneed_p(blocks, int64_t{0}, nb, int64_t{0}))))) {
    return nullptr;
  } else {
    const auto pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn), AlMap{});
    if (al_len(pm0) == int64_t{0}) {
      return nullptr;
    } else {
      const auto tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn, pm0, AlMap{});
      const auto nbs = [&]() -> AlVal {
        if (al_len(tm0) == int64_t{0}) {
          return nullptr;
        } else {
          return xa_be_x64_r1w_strip_blks(
            blocks,
            int64_t{0},
            nb,
            tm0,
            AlMap{},
            nullptr,
            nullptr,
            nullptr
          );
        }
      }();
      if (al_is_null(nbs)) {
        return nullptr;
      } else {
        return xa_air_mk_fn(
          xa_air_fn_name(fn),
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          nbs,
          xa_air_fn_valtbl(fn),
          xa_air_fn_valord(fn),
          xa_air_fn_blkidx(fn),
          xa_air_fn_attrs(fn)
        );
      }
    }
  }
}

/// Single RA (+ optional remat) pass returning `(list air-fn mir ra)`.
// local
[[nodiscard]] AlVal xa_be_x64_ra_remat_once(auto air_fn, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m) {
  const auto mir0 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(air_fn, target, nogc_fns), air_fn, ipra_m);
  const auto ra0 = al_if(al_truthy(fast_ra_p), [&]() { return xa_air_ra_allocate_fast_opts(al_nth(int64_t{0}, mir0), target, check_p); }, [&]() { return xa_air_ra_allocate_opts(al_nth(int64_t{0}, mir0), target, check_p); });
  const auto fn1 = al_if(al_truthy(fast_ra_p), [&]() { return nullptr; }, [&]() { return xa_air_ra_remat_fn(air_fn, al_nth(int64_t{0}, mir0), ra0, target); });
  if (al_is_null(fn1)) {
    return al_list(air_fn, mir0, ra0);
  } else {
    const auto mir1 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(fn1, target, nogc_fns), fn1, ipra_m);
    const auto ra1 = xa_air_ra_allocate_opts(al_nth(int64_t{0}, mir1), target, check_p);
    if (al_truthy(xa_air_ra_remat_better_p(ra0, ra1))) {
      return al_list(fn1, mir1, ra1);
    } else {
      return al_list(air_fn, mir0, ra0);
    }
  }
}

/// Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
/// remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
// local
[[nodiscard]] AlVal xa_be_x64_r1w_post_ra_fix(auto air_fn, auto mir, auto ra, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m, auto fn_lbl_map, auto rem) {
  const auto nfn = xa_be_x64_r1w_param_ra_fn(
    air_fn,
    al_nth(int64_t{0}, mir),
    al_nth(int64_t{1}, mir),
    ra,
    fn_lbl_map,
    ipra_m
  );
  if (al_is_null(nfn)) {
    return al_list(air_fn, mir, ra);
  } else if (rem <= int64_t{0}) {
    const auto ffn = xa_be_x64_r1w_strip_all_fn(air_fn);
    if (al_is_null(ffn)) {
      return al_list(air_fn, mir, ra);
    } else {
      return xa_be_x64_ra_remat_once(ffn, fast_ra_p, check_p, target, nogc_fns, ipra_m);
    }
  } else {
    const auto r = xa_be_x64_ra_remat_once(nfn, fast_ra_p, check_p, target, nogc_fns, ipra_m);
    return xa_be_x64_r1w_post_ra_fix(
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      fast_ra_p,
      check_p,
      target,
      nogc_fns,
      ipra_m,
      fn_lbl_map,
      al_fx_sub(rem, int64_t{1})
    );
  }
}

/// xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
/// (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
/// unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
[[nodiscard]] AlVal xa_be_x64_ra_remat_core(auto air_fn00, auto fast_ra_p, auto check_p, auto target, auto nogc_fns, auto ipra_m, auto fn_lbl_map) {
  const auto air_fn0 = xa_be_x64_vsib_fold_fn(xa_air_l_r1w_fn(air_fn00));
  const auto air_fn = al_if(al_truthy(fast_ra_p), [&]() { return air_fn0; }, [&]() { return xa_air_ra_remat_presplit(air_fn0, target); });
  const auto r0 = xa_be_x64_ra_remat_once(air_fn, fast_ra_p, check_p, target, nogc_fns, ipra_m);
  return xa_be_x64_r1w_post_ra_fix(
    al_nth(int64_t{0}, r0),
    al_nth(int64_t{1}, r0),
    al_nth(int64_t{2}, r0),
    fast_ra_p,
    check_p,
    target,
    nogc_fns,
    ipra_m,
    fn_lbl_map,
    int64_t{3}
  );
}

/// Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
/// `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra_sv_td_nhr(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx) {
  return xa_be_x64_compile_fn_ra_sv_td_ipra(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target0,
    sv_m,
    td,
    nogc_fns,
    nhr_ctx,
    nullptr
  );
}

/// Attach internal proof metadata once per module compilation, never under a user function's string key.
[[nodiscard]] AlVal xa_be_x64_fpx_label_map(auto labels) {
  const auto m = al_if(al_is_null(labels), [&]() { return AlMap{}; }, [&]() { return labels; });
  if (al_has(m, al_sym("xa-fpx-preconditions"))) {
    return m;
  } else {
    return al_put(m, al_sym("xa-fpx-preconditions"), xa_be_x64_fpx_user_table());
  }
}

/// Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key.
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra_sv_td_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m) {
  const auto rt = al_and(
    fn_lbl_map,
    [&]() -> AlVal {
      return al_get(fn_lbl_map, al_sym("xa-fpx-runtime-preconditions"));
    }
  );
  const auto p = al_or(
    rt,
    [&]() -> AlVal {
      return al_and(
        fn_lbl_map,
        [&]() -> AlVal {
          return al_get(fn_lbl_map, al_sym("xa-fpx-preconditions"));
        }
      );
    }
  );
  return xa_be_x64_compile_fn_legalized(
    xa_be_x64_legalize_fpx(air_l_fn0, p, (!al_is_null(rt))),
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target0,
    sv_m,
    td,
    nogc_fns,
    nhr_ctx,
    ipra_m
  );
}

/// Merge `nhr` function set keys into `nogc` map so every callee in a GFP `nhr` map is also known `nogc`.
// local
[[nodiscard]] AlVal xa_be_x64_nhr_union_nogc(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_x64_nhr_union_nogc(al_tail(ks), al_put(acc, al_head(ks), true));
  }
}

/// True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`).
// local
[[nodiscard]] bool xa_be_x64_r15b_tc_op_p(int64_t op) {
  return ((op == int64_t{70}) ||
    (op == int64_t{71}) ||
    (op == int64_t{150}) ||
    (op == int64_t{177}) ||
    (op == int64_t{178}));
}

/// True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
/// the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_pfx_ins_p(auto ins) {
  const auto op = al_head(ins);
  return ((op == int64_t{0}) ||
    (op == int64_t{191}) ||
    (op == int64_t{5}) ||
    (op == int64_t{7}) ||
    al_equal(ins, al_list(int64_t{150}, int64_t{224}, int64_t{0})) ||
    ((op == int64_t{70}) && (al_nth(int64_t{1}, ins) == int64_t{11})) ||
    ((op == int64_t{22}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) == int64_t{11})) ||
    ((op == int64_t{28}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (al_nth(int64_t{2}, ins) == int64_t{11})) ||
    ((op == int64_t{11}) && (al_nth(int64_t{1}, ins) == int64_t{11})));
}

/// Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_jmp_lbl(auto ins) {
  const auto op = al_head(ins);
  if ((op == int64_t{5}) || (op == int64_t{6})) {
    return al_nth(int64_t{2}, ins);
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    return al_nth(int64_t{1}, ins);
  } else {
    return nullptr;
  }
}

/// True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_uses_r15_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(int64_t{18}, int64_t{15})) ||
    ((al_head(al_head(ir)) == int64_t{3}) &&
      (al_nth(int64_t{1}, al_head(ir)) == int64_t{5}) &&
      al_equal(al_nth(int64_t{3}, al_head(ir)), int64_t{15}))) {
    return true;
  } else {
    return xa_be_x64_r15b_uses_r15_p(al_tail(ir));
  }
}

/// Set of the labels `ir` defines (`(0 lbl)`), added to map `m`.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_lbls(auto ir, auto m) {
  if (al_is_null(ir)) {
    return m;
  } else if (al_head(al_head(ir)) == int64_t{0}) {
    return xa_be_x64_r15b_lbls(al_tail(ir), al_put(m, al_nth(int64_t{1}, al_head(ir)), true));
  } else {
    return xa_be_x64_r15b_lbls(al_tail(ir), m);
  }
}

/// Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
/// reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_ir_ok_p(auto ir, auto pfx, auto defs, auto bad, auto pend) {
  if (al_is_null(ir)) {
    return true;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto l = xa_be_x64_r15b_jmp_lbl(ins);
    if ((op == int64_t{9}) || (op == int64_t{59}) || (op == int64_t{53}) || (op == int64_t{60})) {
      return nullptr;
    } else if (al_truthy(pfx) &&
      al_truthy(xa_be_x64_r15b_pfx_ins_p(ins)) &&
      (al_is_null(l) ||
        al_equal(l, "rt_sb_stack_err") ||
        (al_has(defs, l) && (!(al_truthy(al_member(l, bad)))) && (!(al_truthy(al_member(l, pend))))))) {
      if (op == int64_t{0}) {
        return xa_be_x64_r15b_ir_ok_p(
          al_tail(ir),
          true,
          defs,
          bad,
          al_cons(al_nth(int64_t{1}, ins), pend)
        );
      } else if (xa_be_x64_r15b_tc_op_p(op) || al_equal(l, "rt_sb_stack_err")) {
        return xa_be_x64_r15b_ir_ok_p(al_tail(ir), true, defs, al_append(pend, bad), nullptr);
      } else {
        return xa_be_x64_r15b_ir_ok_p(al_tail(ir), true, defs, bad, pend);
      }
    } else if (xa_be_x64_r15b_tc_op_p(op)) {
      return nullptr;
    } else if ((!al_is_null(l)) && ((!(al_has(defs, l))) || al_truthy(al_member(l, bad)))) {
      return nullptr;
    } else {
      return xa_be_x64_r15b_ir_ok_p(al_tail(ir), nullptr, defs, bad, pend);
    }
  }
}

/// True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
/// mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_frame_ok_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_r15b_pfx_ins_p(al_head(ir)))) {
    return xa_be_x64_r15b_frame_ok_p(al_tail(ir));
  } else if (al_equal(al_head(ir), al_list(int64_t{18}, int64_t{5})) &&
    al_is_pair(al_tail(ir)) &&
    al_equal(al_head(al_tail(ir)), al_list(int64_t{1}, int64_t{5}, int64_t{4}))) {
    const auto r = al_tail(al_tail(ir));
    const auto hdr = (al_is_pair(r) && (al_head(al_head(r)) == int64_t{20}));
    const auto r2 = al_if(al_truthy(hdr), [&]() { return al_tail(r); }, [&]() { return r; });
    return al_and(
      al_is_pair(r2),
      [&]() -> AlVal {
        return al_and(
          (al_head(al_head(r2)) == int64_t{12}),
          [&]() -> AlVal {
            return al_and(
              (al_nth(int64_t{1}, al_head(r2)) == int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  al_is_int(al_nth(int64_t{2}, al_head(r2))),
                  [&]() -> AlVal {
                    return xa_be_x64_r15b_saves_r15_p(
                      al_tail(r2),
                      al_fx_add(al_nth(int64_t{2}, al_head(r2)), (al_truthy(hdr) ? int64_t{8} : int64_t{0})),
                      (al_truthy(hdr) ? int64_t{-16} : int64_t{-8}),
                      nullptr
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
    return nullptr;
  }
}

/// True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
/// `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_saves_r15_p(auto ir, auto lim, auto top, auto seen) {
  const auto ins = al_if(al_is_pair(ir), [&]() { return al_head(ir); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        (al_head(ins) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, ins) == int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                al_is_int(al_nth(int64_t{2}, ins)),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{2}, ins) <= top),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, ins) >= al_fx_sub(int64_t{0}, lim)),
                        [&]() -> AlVal {
                          return al_and(
                            ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                xa_dwc_cs_reg_p(al_nth(int64_t{3}, ins)),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(al_member(al_nth(int64_t{3}, ins), seen)))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(al_member(al_nth(int64_t{2}, ins), seen)))),
                                        [&]() -> AlVal {
                                          return al_or(
                                            (al_nth(int64_t{3}, ins) == int64_t{15}),
                                            [&]() -> AlVal {
                                              return xa_be_x64_r15b_saves_r15_p(
                                                al_tail(ir),
                                                lim,
                                                top,
                                                al_cons(al_nth(int64_t{3}, ins), al_cons(al_nth(int64_t{2}, ins), seen))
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

/// True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
/// its thread has a TC, so it must never gain one.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_has_mv_reset_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return true;
  } else {
    return xa_be_x64_r15b_has_mv_reset_p(al_tail(ir));
  }
}

/// True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_entry_lead_p(auto ir) {
  const auto op = al_head(al_head(ir));
  if (op == int64_t{0}) {
    return al_is_str(al_nth(int64_t{1}, al_head(ir)));
  } else if ((op == int64_t{51}) || (op == int64_t{191})) {
    return al_and(
      al_is_pair(al_tail(ir)),
      [&]() -> AlVal {
        return xa_be_x64_r15b_entry_lead_p(al_tail(ir));
      }
    );
  } else {
    return nullptr;
  }
}

/// Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
/// the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_move_mv_reset(auto ir, auto lead, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return xa_be_x64_r15b_move_mv_reset(al_tail(ir), lead, acc);
  } else if (al_truthy(lead) && al_truthy(xa_be_x64_r15b_entry_lead_p(ir))) {
    return xa_be_x64_r15b_move_mv_reset(al_tail(ir), true, al_cons(al_head(ir), acc));
  } else if (al_truthy(lead)) {
    return xa_be_x64_r15b_move_mv_reset(
      ir,
      nullptr,
      al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), acc)
    );
  } else {
    return xa_be_x64_r15b_move_mv_reset(al_tail(ir), nullptr, al_cons(al_head(ir), acc));
  }
}

/// xa-be-x64-r15b-ir-ok-p over a whole synthetic function body `ir`.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_st_ok(auto ir) {
  return xa_be_x64_r15b_ir_ok_p(ir, true, xa_be_x64_r15b_lbls(ir, AlMap{}), nullptr, nullptr);
}

/// Self-test of the `r15` borrowing safety net and reset motion on synthetic MIR; returns the failing check names.
[[nodiscard]] AlVal xa_be_x64_r15b_selftest() {
  const auto g = al_list(
    al_list(int64_t{0}, "f"),
    al_list(int64_t{70}, int64_t{11}, int64_t{504}),
    al_list(int64_t{22}, int64_t{4}, int64_t{11}),
    al_list(int64_t{5}, "be", "rt_sb_stack_err"),
    al_list(int64_t{150}, int64_t{224}, int64_t{0})
  );
  const auto body = al_list(
    al_list(int64_t{0}, ".L1"),
    al_list(int64_t{1}, int64_t{15}, int64_t{7}),
    al_list(int64_t{5}, "ne", ".L1"),
    al_list(int64_t{21})
  );
  const auto mv = xa_be_x64_r15b_move_mv_reset(
    al_list(
      al_list(int64_t{0}, "f"),
      al_list(int64_t{0}, "f_alias"),
      al_list(int64_t{191}),
      al_list(int64_t{1}, int64_t{15}, int64_t{7}),
      al_list(int64_t{150}, int64_t{224}, int64_t{0}),
      al_list(int64_t{21}),
      al_list(int64_t{150}, int64_t{224}, int64_t{0}),
      al_list(int64_t{21})
    ),
    true,
    nullptr
  );
  const auto cs = al_list(
    al_cons("r15b-guard-prefix-ok", xa_be_x64_r15b_st_ok(al_append(g, body))),
    al_cons("r15b-call-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{9}, "rt_x"))))))),
    al_cons("r15b-syscall-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{53}))))))),
    al_cons("r15b-indirect-jump-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{60}, int64_t{11}))))))),
    al_cons("r15b-late-tc-op-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{150}, int64_t{224}, int64_t{0}))))))),
    al_cons("r15b-prefix-r15-write-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(al_cons(al_list(int64_t{0}, "f"), al_cons(al_list(int64_t{70}, int64_t{15}, int64_t{504}), body))))))),
    al_cons("r15b-external-jump-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{5}, "e", "rt_prim_oob"))))))),
    al_cons("r15b-undefined-label-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{7}, ".Lnowhere"))))))),
    al_cons("r15b-reentry-into-prefix-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(xa_be_x64_r15b_st_with(g, body, al_list(int64_t{7}, "f"))))))),
    al_cons("r15b-reset-before-entry-loop-label", al_equal(xa_be_x64_r15b_move_mv_reset(
      al_list(
        al_list(int64_t{0}, "f"),
        al_list(int64_t{191}),
        al_list(int64_t{0}, int64_t{1}),
        al_list(int64_t{150}, int64_t{224}, int64_t{0}),
        al_list(int64_t{21})
      ),
      true,
      nullptr
    ), al_list(
      al_list(int64_t{0}, "f"),
      al_list(int64_t{150}, int64_t{224}, int64_t{0}),
      al_list(int64_t{191}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ))),
    al_cons("r15b-raw-frame-save-ok", xa_be_x64_r15b_frame_ok_p(
      al_list(
        al_list(int64_t{0}, "f"),
        al_list(int64_t{150}, int64_t{224}, int64_t{0}),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{9}),
        al_list(int64_t{12}, int64_t{4}, int64_t{40}),
        al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
        al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{15}),
        al_list(int64_t{1}, int64_t{15}, int64_t{7})
      )
    )),
    al_cons("r15b-frameless-push-rejected", al_and(
      xa_be_x64_r15b_uses_r15_p(
        al_list(
          al_list(int64_t{0}, "f"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{18}, int64_t{15}),
          al_list(int64_t{1}, int64_t{15}, int64_t{7})
        )
      ),
      [&]() -> AlVal {
        return (!(al_truthy(xa_be_x64_r15b_frame_ok_p(
          al_list(
            al_list(int64_t{0}, "f"),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{18}, int64_t{15}),
            al_list(int64_t{1}, int64_t{15}, int64_t{7})
          )
        ))));
      }
    )),
    al_cons("r15b-reentry-into-guard-branch-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(
      al_list(
        al_list(int64_t{0}, "f"),
        al_list(int64_t{70}, int64_t{11}, int64_t{504}),
        al_list(int64_t{22}, int64_t{4}, int64_t{11}),
        al_list(int64_t{0}, ".Lg"),
        al_list(int64_t{5}, "be", "rt_sb_stack_err"),
        al_list(int64_t{0}, ".L1"),
        al_list(int64_t{1}, int64_t{15}, int64_t{7}),
        al_list(int64_t{7}, ".Lg"),
        al_list(int64_t{21})
      )
    ))))),
    al_cons("r15b-prefix-back-jump-bounce-rejected", (!(al_truthy(xa_be_x64_r15b_st_ok(
      al_list(
        al_list(int64_t{0}, "f"),
        al_list(int64_t{150}, int64_t{224}, int64_t{0}),
        al_list(int64_t{0}, ".Lp"),
        al_list(int64_t{5}, "e", "f"),
        al_list(int64_t{0}, ".L1"),
        al_list(int64_t{1}, int64_t{15}, int64_t{7}),
        al_list(int64_t{7}, ".Lp"),
        al_list(int64_t{21})
      )
    ))))),
    al_cons("r15b-duplicate-or-missing-sub-rejected", al_and(
      (!(al_truthy(xa_be_x64_r15b_frame_ok_p(
        al_list(
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{9}),
          al_list(int64_t{12}, int64_t{4}, int64_t{40}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{15})
        )
      )))),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_r15b_frame_ok_p(
            al_list(
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{9}),
              al_list(int64_t{12}, int64_t{4}, int64_t{40}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{15})
            )
          ),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_be_x64_r15b_frame_ok_p(
                al_list(
                  al_list(int64_t{18}, int64_t{5}),
                  al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                  al_list(int64_t{20}, int64_t{9}),
                  al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{15})
                )
              )))) &&
              (!(al_truthy(xa_be_x64_r15b_frame_ok_p(
                al_list(
                  al_list(int64_t{18}, int64_t{5}),
                  al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                  al_list(int64_t{20}, int64_t{9}),
                  al_list(int64_t{12}, int64_t{4}, int64_t{40}),
                  al_list(int64_t{3}, int64_t{5}, int64_t{-8}, int64_t{15})
                )
              )))));
          }
        );
      }
    )),
    al_cons("r15b-late-r15-save-rejected", (!(al_truthy(xa_be_x64_r15b_frame_ok_p(
      al_list(
        al_list(int64_t{0}, "f"),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{9}),
        al_list(int64_t{12}, int64_t{4}, int64_t{40}),
        al_list(int64_t{1}, int64_t{3}, int64_t{7}),
        al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{15})
      )
    ))))),
    al_cons("r15b-has-reset", al_and(
      xa_be_x64_r15b_has_mv_reset_p(g),
      [&]() -> AlVal {
        return (!al_truthy(xa_be_x64_r15b_has_mv_reset_p(body)));
      }
    )),
    al_cons("r15b-reset-moved-after-entry-labels", al_equal(mv, al_list(
      al_list(int64_t{0}, "f"),
      al_list(int64_t{0}, "f_alias"),
      al_list(int64_t{150}, int64_t{224}, int64_t{0}),
      al_list(int64_t{191}),
      al_list(int64_t{1}, int64_t{15}, int64_t{7}),
      al_list(int64_t{21}),
      al_list(int64_t{21})
    )))
  );
  return xa_be_x64_r15b_st_fails(cs, nullptr);
}

/// Synthetic function `g` + `body` with instruction `ins` placed after the first body instruction past the prefix.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_st_with(auto g, auto body, auto ins) {
  return al_append(g, al_cons(al_head(body), al_cons(al_head(al_tail(body)), al_cons(ins, al_tail(al_tail(body))))));
}

/// Names of the checks in the `(name . ok)` list `cs` whose `ok` is false.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_st_fails(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (al_truthy(al_tail(al_head(cs)))) {
    return xa_be_x64_r15b_st_fails(al_tail(cs), acc);
  } else {
    return xa_be_x64_r15b_st_fails(al_tail(cs), al_cons(al_head(al_head(cs)), acc));
  }
}

/// True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
/// code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
// local
[[nodiscard]] bool xa_be_x64_r15b_insts_ok_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto o = al_str(xa_air_inst_op(ins));
    return al_and(
      xa_air_l_r1w_call_ins_p(ins),
      [&]() -> AlVal {
        return ((!(al_equal(o, "h.const"))) &&
          (!(al_equal(o, "h.refine"))) &&
          (!(al_equal(o, "l.alloca"))));
      }
    );
  }())) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)));
    return (al_string_eq_at(o, int64_t{0}, "l.tc.") || al_equal(o, "l.sys"));
  }())) {
    return false;
  } else {
    return xa_be_x64_r15b_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
/// (no trap, tail call, jump-table `switch` or multi-value return).
// local
[[nodiscard]] bool xa_be_x64_r15b_blks_ok_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    return (xa_be_x64_r15b_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts)) &&
      (al_equal(op, "jump") ||
        al_equal(op, "br") ||
        (al_equal(op, "ret") && (xa_list_len(xa_air_term_args(tm)) <= int64_t{1}))) &&
      xa_be_x64_r15b_blks_ok_p(blocks, al_fx_add(b, int64_t{1}), nb));
  }
}

/// True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
/// leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_cand_p(auto fn, auto target, auto td, auto cmod, auto data_map) {
  return al_and(
    (!al_is_null(td)),
    [&]() -> AlVal {
      return al_and(
        xa_tgt_tc_r15_p(td),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_tgt_win64_abi_p(td))),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(xa_cmod_sandbox_p(cmod))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_be_leaf_ctx_of(data_map)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_ra_tgt_name(target), "x86-64"),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_ra_tgt_is_pinned_p(target, "r15"),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_ra_tgt_is_pinned_p(target, "rbx")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (xa_list_len(xa_air_fn_rets(fn)) <= int64_t{1}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_list_len(xa_air_fn_params(fn)) <= int64_t{6}),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto blocks = xa_air_fn_blocks(fn);
                                            return xa_be_x64_r15b_blks_ok_p(blocks, int64_t{0}, xa_air_v_nblks(blocks));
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

/// The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free.
// local
[[nodiscard]] AlVal xa_be_x64_r15b_target(auto target) {
  if (al_truthy(xa_air_ra_tgt_is_pinned_p(target, "r12"))) {
    return xa_air_ra_target_x64();
  } else {
    return xa_air_ra_target_x64_nhr();
  }
}

/// Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
/// `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
[[nodiscard]] AlVal xa_be_x64_compile_fn_legalized(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m) {
  return xa_be_x64_compile_fn_legalized_b(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target0,
    sv_m,
    td,
    nogc_fns,
    nhr_ctx,
    ipra_m,
    (!al_truthy(fast_ra_p))
  );
}

/// xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`.
// local
[[nodiscard]] AlVal xa_be_x64_compile_fn_legalized_b(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target0, auto sv_m, auto td, auto nogc_fns, auto nhr_ctx, auto ipra_m, auto r15b_ok) {
  if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "x64-hw-leaf")) &&
    (al_is_null(td) || (!al_truthy(xa_tgt_windows_p(td))))) {
    return xa_x64_compile_media_leaf(xa_air_fn_name(air_l_fn0), cmod);
  } else if (al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani") &&
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "hw-sha1")) &&
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "noguard")) &&
    (al_is_null(td) || (!al_truthy(xa_tgt_windows_p(td))))) {
    const auto bl = xa_be_x64_reserve_blk_lbls(int64_t{2}, cmod);
    return xa_air_ok(
      al_list(
        xa_be_x64_sha1_hw_ir(
          xa_be_x64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map),
          al_head(bl),
          al_fx_add(al_head(bl), int64_t{1})
        ),
        al_tail(bl),
        al_list(
          int64_t{0},
          int64_t{0},
          int64_t{0},
          al_sym("fast"),
          al_if(al_truthy(check_p), [&]() { return al_list(nullptr, int64_t{0}, true, int64_t{0}); }, [&]() { return nullptr; })
        )
      )
    );
  } else {
    const auto fn0_name = xa_air_fn_name(air_l_fn0);
    const auto nhr_tag = al_if(al_is_pair(nhr_ctx), [&]() { return al_head(nhr_ctx); }, [&]() { return nhr_ctx; });
    const auto nhr_tgt = al_if(al_is_pair(nhr_ctx), [&]() { return al_tail(nhr_ctx); }, [&]() { return nullptr; });
    const auto is_nhr = al_and(
      (!al_truthy(fast_ra_p)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xa_cmod_sandbox_p(cmod))),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_ra_tgt_name(target0), "x86-64"),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_eq(nhr_tag, al_sym("local"))) {
                    return xa_be_x64_fn_local_nhr_p(air_l_fn0);
                  } else if (al_is_null(nhr_tag)) {
                    return nullptr;
                  } else {
                    return al_has(nhr_tag, fn0_name);
                  }
                }();
              }
            );
          }
        );
      }
    );
    const auto target1 = [&]() -> AlVal {
      if (al_truthy(is_nhr)) {
        if (al_is_null(nhr_tgt)) {
          return xa_air_ra_target_x64_for_nhr(target0);
        } else {
          return nhr_tgt;
        }
      } else {
        return target0;
      }
    }();
    const auto r15b_p = al_and(
      r15b_ok,
      [&]() -> AlVal {
        return xa_be_x64_r15b_cand_p(air_l_fn0, target1, td, cmod, data_map);
      }
    );
    const auto target = al_if(al_truthy(r15b_p), [&]() { return xa_be_x64_r15b_target(target1); }, [&]() { return target1; });
    const auto eff_nogc = [&]() -> AlVal {
      if (!al_truthy(is_nhr)) {
        return nogc_fns;
      } else if (al_is_null(nogc_fns)) {
        if (al_truthy(xa_cmod_map_p(nhr_tag))) {
          return nhr_tag;
        } else {
          return al_put(AlMap{}, fn0_name, true);
        }
      } else if (al_truthy(xa_cmod_map_p(nhr_tag))) {
        return xa_be_x64_nhr_union_nogc(al_map_keys(nhr_tag), nogc_fns);
      } else if (al_has(nogc_fns, fn0_name)) {
        return nogc_fns;
      } else {
        return al_put(nogc_fns, fn0_name, true);
      }
    }();
    const auto rm = xa_be_x64_ra_remat_ipra(
      air_l_fn0,
      fast_ra_p,
      check_p,
      target,
      eff_nogc,
      ipra_m,
      fn_lbl_map
    );
    const auto air_l_fn = al_nth(int64_t{0}, rm);
    const auto mir_res = al_nth(int64_t{1}, rm);
    const auto mfn = al_nth(int64_t{0}, mir_res);
    const auto vmap = al_nth(int64_t{1}, mir_res);
    const auto vrep_m = al_nth(int64_t{2}, mir_res);
    const auto bmap = al_nth(int64_t{3}, mir_res);
    const auto clo_self_vids = al_nth(int64_t{4}, mir_res);
    const auto ra_res = al_nth(int64_t{2}, rm);
    const auto ra_chk = al_if(al_truthy(check_p), [&]() { return xa_air_ra_check_result(mfn, target, ra_res); }, [&]() { return al_list(true, nullptr); });
    if (al_is_null(al_nth(int64_t{0}, ra_chk))) {
      return xa_air_err(al_cat("Post-RA check failed in ", al_cat(xa_air_fn_name(air_l_fn), al_cat(": ", xa_be_x64_join_errs(al_nth(int64_t{1}, ra_chk))))));
    } else {
      const auto fname = xa_air_fn_name(air_l_fn);
      const auto fn_lbl = xa_be_x64_fn_lbl(fname, fn_lbl_map);
      const auto fattrs = xa_air_fn_attrs(air_l_fn);
      const auto noguard_p = xa_air_v_has_attr_p(fattrs, "noguard");
      const auto entry_aliases = xa_be_x64_fn_entry_aliases(fattrs, nullptr);
      const auto blks = xa_air_fn_blocks(air_l_fn);
      const auto nblks = xa_air_v_nblks(blks);
      const auto bl_res = xa_be_x64_reserve_blk_lbls(nblks, cmod);
      const auto blk_lbl_map = al_head(bl_res);
      const auto cmod1 = al_tail(bl_res);
      const auto loc_map = xa_air_ra_res_loc_map(ra_res);
      const auto use_cnt_m = xa_be_x64_count_fn_uses(blks, nblks, vmap, al_len(xa_air_ra_mfn_vregs(mfn)));
      const auto bjoin_m = xa_be_x64_map_or_nil(xa_be_x64_build_bool_joins(blks, int64_t{0}, nblks, use_cnt_m, AlMap{}));
      const auto emit_ord0 = xa_be_x64_partition_cold_order_ex(
        xa_air_ra_res_order(ra_res),
        blks,
        bjoin_m,
        nullptr,
        nullptr
      );
      const auto emit_ord = xa_be_x64_r3_latch_fallthrough(emit_ord0, blks, air_l_fn);
      const auto leaf_plan = xa_be_leaf_c_abi_plan(data_map);
      const auto xcands = [&]() -> AlVal {
        if ((!al_is_null(td)) &&
          al_truthy(xa_tgt_win64_abi_p(td)) &&
          (!al_is_null(xa_be_leaf_ctx_of(data_map)))) {
          return sexp(int64_t{5}, int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, int64_t{0});
        } else {
          return nullptr;
        }
      }();
      const auto fmode0 = ((!al_is_null(leaf_plan)) ? al_sym("force-frame") : al_sym("try-frameless"));
      const auto fr0 = xa_be_x64_fr_with_xmm_cands(
        xa_be_x64_fr_with_scratch(
          xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, fmode0),
          target
        ),
        xcands
      );
      const auto res0 = xa_be_x64_emit_fn_body_sv_td(
        air_l_fn,
        ra_res,
        loc_map,
        vmap,
        fr0,
        fn_lbl_map,
        data_map,
        fn_lbl,
        entry_aliases,
        noguard_p,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        emit_ord,
        target,
        clo_self_vids,
        cmod1,
        sv_m,
        td
      );
      const auto need_retry = al_and(
        xa_be_x64_fr_frameless_p(fr0),
        [&]() -> AlVal {
          return xa_be_x64_ir_uses_neg_rbp_p(al_head(res0));
        }
      );
      const auto fr = [&]() -> AlVal {
        if (al_truthy(need_retry)) {
          return xa_be_x64_fr_with_xmm_cands(
            xa_be_x64_fr_with_scratch(
              xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, al_sym("force-frame")),
              target
            ),
            xcands
          );
        } else {
          return fr0;
        }
      }();
      const auto res1 = [&]() -> AlVal {
        if (al_truthy(need_retry)) {
          return xa_be_x64_emit_fn_body_sv_td(
            air_l_fn,
            ra_res,
            loc_map,
            vmap,
            fr,
            fn_lbl_map,
            data_map,
            fn_lbl,
            entry_aliases,
            noguard_p,
            blk_lbl_map,
            bmap,
            use_cnt_m,
            bjoin_m,
            emit_ord,
            target,
            clo_self_vids,
            cmod1,
            sv_m,
            td
          );
        } else {
          return res0;
        }
      }();
      const auto ir_list = al_if((al_truthy(r15b_p) && al_truthy(xa_be_x64_r15b_has_mv_reset_p(al_head(res1)))), [&]() { return xa_be_x64_r15b_move_mv_reset(al_head(res1), true, nullptr); }, [&]() { return al_head(res1); });
      const auto new_cmod = al_tail(res1);
      const auto n_vregs = al_len(xa_air_ra_mfn_vregs(mfn));
      const auto n_gc_slots = xa_be_x64_fr_n_tot(fr);
      const auto tot_bytes = xa_be_x64_fr_tot_bytes(fr);
      const auto pushi0 = xa_be_x64_ir_first_pushi(ir_list);
      const auto n_gc_min = al_if((al_is_int(pushi0) && (pushi0 < n_gc_slots) && al_truthy(xa_cmod_o2_p(cmod1))), [&]() { return xa_list_len(xa_be_x64_fr_saved_roots(fr)); }, [&]() { return n_gc_slots; });
      const auto min_guard = al_if(al_truthy(xa_be_x64_fr_frameless_p(fr)), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(tot_bytes, int64_t{16}); });
      const auto chk = [&]() -> AlVal {
        if (al_truthy(check_p)) {
          return xa_be_x64_check_ir_full(
            ir_list,
            xa_be_x64_fr_counted_p(fr),
            n_gc_min,
            noguard_p,
            min_guard
          );
        } else {
          return al_cons(true, nullptr);
        }
      }();
      if (al_truthy(r15b_p) &&
        ((!(al_truthy(xa_be_x64_r15b_ir_ok_p(
            ir_list,
            true,
            xa_be_x64_r15b_lbls(ir_list, AlMap{}),
            nullptr,
            nullptr
          )))) ||
          (al_truthy(xa_be_x64_r15b_uses_r15_p(ir_list)) &&
            (!al_truthy(xa_be_x64_r15b_frame_ok_p(ir_list)))) ||
          (!(al_eq(xa_cmod_xcmquos(new_cmod), xa_cmod_xcmquos(cmod)))))) {
        return xa_be_x64_compile_fn_legalized_b(
          air_l_fn0,
          fn_lbl_map,
          data_map,
          cmod,
          fast_ra_p,
          check_p,
          target0,
          sv_m,
          td,
          nogc_fns,
          nhr_ctx,
          ipra_m,
          nullptr
        );
      } else if (al_is_null(al_head(chk))) {
        return xa_air_err(al_cat("Post-emission IR check failed in ", al_cat(fname, al_cat(": ", xa_be_x64_join_errs(al_tail(chk))))));
      } else {
        return xa_air_ok(
          al_list(
            ir_list,
            new_cmod,
            al_list(
              n_vregs,
              n_gc_slots,
              tot_bytes,
              xa_air_ra_res_mode(ra_res),
              al_if(al_truthy(check_p), [&]() { return al_list(xa_be_x64_fr_counted_p(fr), n_gc_min, noguard_p, min_guard); }, [&]() { return nullptr; }),
              al_if((!al_is_null(leaf_plan)), [&]() { return xa_be_x64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr); }, [&]() { return nullptr; })
            )
          )
        );
      }
    }
  }
}

/// Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
/// the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
[[nodiscard]] AlVal xa_be_x64_final_ir_err(auto fname, auto ir, auto meta) {
  const auto ca = xa_nth_safe(int64_t{4}, meta);
  const auto chk = [&]() -> AlVal {
    if (al_is_pair(ca)) {
      return xa_be_x64_check_ir_full(
        ir,
        al_nth(int64_t{0}, ca),
        al_nth(int64_t{1}, ca),
        al_nth(int64_t{2}, ca),
        al_nth(int64_t{3}, ca)
      );
    } else {
      return al_cons(nullptr, al_list("no post-emission frame facts"));
    }
  }();
  if (al_truthy(al_head(chk))) {
    return nullptr;
  } else {
    return al_cat("Post-peephole IR check failed in ", al_cat(fname, al_cat(": ", xa_be_x64_join_errs(al_tail(chk)))));
  }
}

/// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`.
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra_sv_td(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto td, auto nogc_fns) {
  return xa_be_x64_compile_fn_ra_sv_td_nhr(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    td,
    nogc_fns,
    al_sym("local")
  );
}

/// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`.
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra_sv(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m) {
  return xa_be_x64_compile_fn_ra_sv_td(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nullptr,
    nullptr
  );
}

/// Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
/// emission with automatic framed retry on negative-rbp access, and IR check.
[[nodiscard]] AlVal xa_be_x64_compile_fn_ra(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target) {
  return xa_be_x64_compile_fn_ra_sv(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    nullptr
  );
}

/// Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags.
[[nodiscard]] AlVal xa_be_x64_compile_fn_opts(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p) {
  return xa_be_x64_compile_fn_with_tgt(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    xa_air_ra_target_x64()
  );
}

/// Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled.
[[nodiscard]] AlVal xa_be_x64_compile_fn(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p) {
  return xa_be_x64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, true);
}

/// Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering.
[[nodiscard]] AlVal xa_be_x64_build_data_map_loop(auto entries, auto dm) {
  if (al_is_null(entries)) {
    return dm;
  } else {
    const auto d = al_head(entries);
    return xa_be_x64_build_data_map_loop(
      al_tail(entries),
      al_put(dm, al_str(al_nth(int64_t{0}, d)), al_list(al_str(al_nth(int64_t{1}, d)), al_nth(int64_t{2}, d)))
    );
  }
}

/// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
/// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
[[nodiscard]] AlVal xa_be_x64_data_quote(auto kind, auto lbl, auto payload, auto cm) {
  if (al_equal(kind, "vec") ||
    (al_equal(kind, "f64") &&
      al_is_f64(payload) &&
      al_is_null(xa_be_x64_float_special_bits(al_str(payload))))) {
    const auto hit = xa_cmod_quote_lbl_get(lbl, payload, cm);
    if (al_is_null(hit)) {
      return xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), cm);
    } else {
      return al_cons(hit, cm);
    }
  } else {
    return xa_cmod_add_quote(xa_be_x64_norm_qval(payload), cm);
  }
}

/// Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
/// the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
/// caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
/// Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
// local
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop_facts_ex(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns, auto nhr_ctx, auto ipra, auto keep_call_trap_p, auto acc) {
  if (al_is_null(funcs)) {
    return xa_air_ok(al_list(al_reverse(acc), cmod));
  } else {
    const auto res = xa_be_x64_compile_fn_with_facts_ipra(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      sv_m,
      nogc_fns,
      nhr_ctx,
      al_if(al_is_null(ipra), [&]() { return nullptr; }, [&]() { return al_at_c<1>(ipra); })
    );
    if (al_truthy(xa_air_err_p(res))) {
      return res;
    } else {
      const auto payload = al_tail(res);
      const auto fn_ir = xa_be_x64_peep_keep_call_trap(al_nth(int64_t{0}, payload), keep_call_trap_p);
      const auto cmod1 = al_nth(int64_t{1}, payload);
      const auto e = [&]() -> AlVal {
        if (al_truthy(check_p)) {
          return xa_be_x64_final_ir_err(
            xa_air_fn_name(al_head(funcs)),
            xa_be_x64_peep_keep_call_trap(xa_peephole_for_mod(fn_ir, cmod1), keep_call_trap_p),
            al_nth(int64_t{2}, payload)
          );
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(e)) {
        return xa_air_err(e);
      } else {
        return xa_be_x64_compile_mod_loop_facts_ex(
          al_tail(funcs),
          fn_lbl_map,
          data_map,
          cmod1,
          fast_ra_p,
          check_p,
          target,
          sv_m,
          nogc_fns,
          nhr_ctx,
          xa_be_x64_ipra_record(ipra, al_head(funcs), fn_ir),
          keep_call_trap_p,
          al_cons(xa_be_x64_ipra_align(ipra, al_head(funcs), fn_ir), acc)
        );
      }
    }
  }
}

/// Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates.
// local
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop_facts(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nogc_fns, auto nhr_ctx, auto ipra, auto acc) {
  return xa_be_x64_compile_mod_loop_facts_ex(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nogc_fns,
    nhr_ctx,
    ipra,
    nullptr,
    acc
  );
}

/// Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
/// leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
[[nodiscard]] AlVal xa_be_x64_ipra_align(auto ipra, auto fn, auto ir) {
  if (al_is_null(ipra) || (!(al_has(al_at_c<3>(ipra), xa_air_fn_name(fn))))) {
    return ir;
  } else {
    return al_cons(sexp(int64_t{191}), ir);
  }
}

/// Compute the GC and no-heap-regs facts once for all functions supplied to the module backend.
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop_tgt_sv(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto acc) {
  const auto nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target);
  return xa_be_x64_compile_mod_loop_facts(
    funcs,
    xa_be_x64_fpx_label_map(fn_lbl_map),
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    xa_be_x64_compute_nogc_fns(funcs),
    nhr_ctx,
    al_if(al_truthy(fast_ra_p), [&]() { return nullptr; }, [&]() { return xa_be_x64_ipra_init(funcs, nhr_ctx); }),
    acc
  );
}

/// Compile every function in an AIR-L module sequentially using a hoisted target descriptor.
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop_tgt(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto acc) {
  return xa_be_x64_compile_mod_loop_tgt_sv(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    nullptr,
    acc
  );
}

/// Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop_opts(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto acc) {
  return xa_be_x64_compile_mod_loop_tgt_sv(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    xa_air_ra_target_x64(),
    xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map),
    acc
  );
}

/// Compile a module's function list with post-RA and post-emission checks enabled.
[[nodiscard]] AlVal xa_be_x64_compile_mod_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto acc) {
  return xa_be_x64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, true, acc);
}

/// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags.
[[nodiscard]] AlVal xa_be_x64_compile_mod_full_opts_ex(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p, auto verify_p, auto check_p, auto keep_call_trap_p) {
  const auto vres = al_if(al_truthy(verify_p), [&]() { return xa_air_verify_mod_opts(air_l_mod, allow_priv_p); }, [&]() { return al_list(true, nullptr); });
  if (al_is_null(al_nth(int64_t{0}, vres))) {
    return xa_air_err(al_cat("AIR module verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, vres))));
  } else {
    const auto dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(air_l_mod), AlMap{});
    const auto funcs = xa_air_mod_funcs(air_l_mod);
    const auto target = xa_air_ra_target_x64();
    const auto sv_m = xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map);
    const auto nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target);
    return xa_be_x64_compile_mod_loop_facts_ex(
      funcs,
      xa_be_x64_fpx_label_map(fn_lbl_map),
      dm,
      cmod,
      fast_ra_p,
      check_p,
      target,
      sv_m,
      xa_be_x64_compute_nogc_fns(funcs),
      nhr_ctx,
      al_if(al_truthy(fast_ra_p), [&]() { return nullptr; }, [&]() { return xa_be_x64_ipra_init(funcs, nhr_ctx); }),
      keep_call_trap_p,
      nullptr
    );
  }
}

/// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags.
[[nodiscard]] AlVal xa_be_x64_compile_mod_full_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p, auto verify_p, auto check_p) {
  return xa_be_x64_compile_mod_full_opts_ex(
    air_l_mod,
    fn_lbl_map,
    cmod,
    fast_ra_p,
    allow_priv_p,
    verify_p,
    check_p,
    nullptr
  );
}

/// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
[[nodiscard]] AlVal xa_be_x64_compile_mod_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p) {
  return xa_be_x64_compile_mod_full_opts(
    air_l_mod,
    fn_lbl_map,
    cmod,
    fast_ra_p,
    allow_priv_p,
    true,
    true
  );
}

/// Public entry point to verify and compile a standard (non-privileged) AIR-L module to x86-64 IR.
[[nodiscard]] AlVal xa_be_x64_compile_mod(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p) {
  return xa_be_x64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, nullptr);
}

/// Emit a verified AIR-L fixture as ELF64 so tests can inspect the module
/// backend (exercising module-wide nogc propagation).
// effects: (!io !fs-rw)
[[nodiscard]] AlVal xa_be_x64_nogc_fixture_cli() {
  const auto args = xa_obj_cli_after_dd(al_sys_argv());
  const auto parsed = xa_air_parse_str(al_read_file(al_head(args)));
  const auto md = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto cm = xa_cmod_new();
  const auto r = xa_be_x64_compile_mod_opts(md, AlMap{}, cm, nullptr, true);
  const auto irs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(r))) {
      throw std::runtime_error(al_str(al_tail(r)));
    } else {
      return al_head(al_tail(r));
    }
  }();
  const auto code = xa_norm_insts(xa_obj_flatten_irs_rev(irs, nullptr));
  const auto defs = xa_obj_x64_collect_defs(code, AlMap{});
  const auto exts = xa_obj_x64_collect_exts(code, defs, AlMap{}, nullptr);
  const auto obj = xa_emit_x64_obj_bundle(code, nullptr, int64_t{0}, nullptr, exts, nullptr);
  (void)(xa_obj_write_file(al_head(al_tail(args)), xa_obj_elf_emit(obj)));
  return int64_t{0};
}

/// Compile an AIR-L module form + raw x86-64 driver + data forms into a standalone Linux x86-64 ELF64 binary.
[[nodiscard]] AlVal xa_be_x64_emit_air_raw_elf(auto forms) {
  const auto pr = xa_air_parse_mod(al_head(forms));
  const auto unit = al_if((al_truthy(al_head(pr)) && al_truthy(al_nth(int64_t{3}, forms))), [&]() { return xa_air_rt_link_fixture(al_tail(pr)); }, [&]() { return al_cons(al_tail(pr), AlMap{}); });
  const auto cr = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod_opts(al_head(unit), al_tail(unit), xa_cmod_new(), nullptr, true); }, [&]() { return xa_air_err(al_cat("parse: ", al_str(al_tail(pr)))); });
  if (al_truthy(xa_air_err_p(cr))) {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-air-raw-elf: ", al_str(al_tail(cr)))));
  } else {
    const auto drv = xa_norm_insts(al_head(al_tail(forms)));
    const auto dat = xa_append_fast(
      xa_norm_insts(al_nth(int64_t{2}, forms)),
      xa_norm_insts(al_reverse(xa_cmod_xcmdata(al_nth(int64_t{1}, al_tail(cr)))))
    );
    const auto code = xa_append_fast(
      drv,
      xa_norm_insts(xa_obj_flatten_irs_rev(al_nth(int64_t{0}, al_tail(cr)), nullptr))
    );
    return xa_emit_elf_packed(code, dat, int64_t{0});
  }
}

/// Build the external-symbol map (host runtime name -> absolute address) from the `rt_jit_symtab` alist.
[[nodiscard]] AlVal xa_be_x64_jit_ext_tbl(auto symalist, auto tbl) {
  if (al_is_null(symalist)) {
    return tbl;
  } else {
    const auto ent = al_head(symalist);
    return xa_be_x64_jit_ext_tbl(al_tail(symalist), al_put(tbl, al_head(ent), al_tail(ent)));
  }
}

/// Seed the assembler's global label table with host symbols not shadowed by a unit-local label, so a forward
/// reference to a local definition can never be pre-bound to a same-named runtime address.
[[nodiscard]] AlVal xa_be_x64_jit_seed_tbl(auto symalist, auto local_lbls, auto tbl) {
  if (al_is_null(symalist)) {
    return tbl;
  } else {
    const auto ent = al_head(symalist);
    return xa_be_x64_jit_seed_tbl(
      al_tail(symalist),
      local_lbls,
      al_if(al_has(local_lbls, al_head(ent)), [&]() { return tbl; }, [&]() { return xa_lbl_put(al_head(ent), al_tail(ent), tbl); })
    );
  }
}

/// Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`.
[[nodiscard]] AlVal xa_be_x64_jit_lookup_ext(auto sym, auto ext_tbl) {
  const auto hit = al_get(ext_tbl, sym);
  if (al_is_null(hit)) {
    throw std::runtime_error(al_str(al_cat("Unknown x86-64 JIT symbol: ", al_str(sym))));
  } else {
    return hit;
  }
}

/// True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
/// reaches `addr` without signed 32-bit displacement overflow.
[[nodiscard]] AlVal xa_be_x64_jit_rel32_safe_p(auto addr, auto jitvbase) {
  return (((addr - (jitvbase + int64_t{33619968})) >= int64_t{-2147483648}) &&
    ((addr - jitvbase) <= int64_t{2147483647}));
}

/// Record every string label defined in a normalized IR/data list (numeric labels stay function-local).
[[nodiscard]] AlVal xa_be_x64_jit_collect_lbls(auto insts, auto tbl) {
  if (al_is_null(insts)) {
    return tbl;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) && (al_head(ins) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, ins))) {
      return xa_be_x64_jit_collect_lbls(al_tail(insts), al_put(tbl, al_nth(int64_t{1}, ins), true));
    } else {
      return xa_be_x64_jit_collect_lbls(al_tail(insts), tbl);
    }
  }
}

/// Record the string labels of every normalized function IR in `irs`.
[[nodiscard]] AlVal xa_be_x64_jit_collect_irs_lbls(auto irs, auto tbl) {
  if (al_is_null(irs)) {
    return tbl;
  } else {
    return xa_be_x64_jit_collect_irs_lbls(
      al_tail(irs),
      xa_be_x64_jit_collect_lbls(al_head(irs), tbl)
    );
  }
}

/// Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
/// does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
/// in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
[[nodiscard]] AlVal xa_be_x64_jit_need_lbls(auto insts, auto local_lbls, auto need) {
  if (al_is_null(insts)) {
    return need;
  } else {
    const auto ins = al_head(insts);
    const auto lbl = [&]() -> AlVal {
      const auto xar_case_k = al_head(ins);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{9}:
          case int64_t{17}:
          case int64_t{47}:
          {
            return al_nth(int64_t{1}, ins);
          }
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{180}:
          {
            return al_nth(int64_t{2}, ins);
          }
          default: break;
        }
      }
      return nullptr;
    }();
    return xa_be_x64_jit_need_lbls(
      al_tail(insts),
      local_lbls,
      al_if((al_is_str(lbl) && (!(al_has(local_lbls, lbl))) && (!(al_has(need, lbl)))), [&]() { return al_put(need, lbl, true); }, [&]() { return need; })
    );
  }
}

/// Collect the external labels referenced by every normalized function IR in `irs`.
[[nodiscard]] AlVal xa_be_x64_jit_need_irs(auto irs, auto local_lbls, auto need) {
  if (al_is_null(irs)) {
    return need;
  } else {
    return xa_be_x64_jit_need_irs(
      al_tail(irs),
      local_lbls,
      xa_be_x64_jit_need_lbls(al_head(irs), local_lbls, need)
    );
  }
}

/// Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
/// `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
/// symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
[[nodiscard]] AlVal xa_be_x64_jit_ext_need(auto symalist, auto need, auto tbl) {
  if (al_is_null(symalist)) {
    return tbl;
  } else {
    const auto ent = al_head(symalist);
    return xa_be_x64_jit_ext_need(
      al_tail(symalist),
      need,
      al_if(al_has(need, al_head(ent)), [&]() { return al_put(tbl, al_head(ent), al_tail(ent)); }, [&]() { return tbl; })
    );
  }
}

/// Normalize every function IR in `irs` to numeric opcodes, preserving order.
[[nodiscard]] AlVal xa_be_x64_jit_norm_irs(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_jit_norm_irs(al_tail(irs), al_cons(xa_norm_insts(al_head(irs)), acc));
  }
}

/// External target of a label operand: a string label not defined by the unit itself, else nil.
[[nodiscard]] AlVal xa_be_x64_jit_ext_target(auto lbl, auto local_lbls) {
  if (al_is_str(lbl) && (!(al_has(local_lbls, lbl)))) {
    return lbl;
  } else {
    return nullptr;
  }
}

/// Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
/// macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
[[nodiscard]] AlVal xa_be_x64_cmod_reset_code(auto mod) {
  return al_cons(nullptr, al_cons(nullptr, al_tail(al_tail(mod))));
}

/// Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata.
[[nodiscard]] AlVal xa_be_x64_cmod_reset_hot(auto mod) {
  return al_cons(nullptr, al_tail(mod));
}

/// Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules.
[[nodiscard]] AlVal xa_be_x64_cmod_set_pure_o2(auto mod, auto o2val) {
  return xa_cmod_with_v(
    mod,
    al_put(al_put(al_tail(al_tail(al_tail(mod))), int64_t{20}, true), int64_t{21}, o2val)
  );
}

/// First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label.
[[nodiscard]] AlVal xa_be_x64_jit_free_ven_id(auto id, auto local_lbls, auto ext_tbl) {
  const auto vlbl = al_cat(".Ljit_ven_", al_str(id));
  if (al_has(local_lbls, vlbl) || al_has(ext_tbl, vlbl)) {
    return xa_be_x64_jit_free_ven_id(al_fx_add(id, int64_t{1}), local_lbls, ext_tbl);
  } else {
    return id;
  }
}

/// Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
/// `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
/// Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
[[nodiscard]] AlVal xa_be_x64_jit_add_veneer(auto sym, auto jc, auto next_id, auto ven_map, auto ven_rev) {
  const auto hit = al_get(ven_map, sym);
  if (!al_is_null(hit)) {
    return al_list(hit, next_id, ven_map, ven_rev);
  } else {
    const auto addr = xa_be_x64_jit_lookup_ext(sym, al_nth(int64_t{1}, jc));
    const auto vid = xa_be_x64_jit_free_ven_id(next_id, al_nth(int64_t{0}, jc), al_nth(int64_t{1}, jc));
    const auto vlbl = al_cat(".Ljit_ven_", al_str(vid));
    const auto ven_rev2 = al_cons(al_list(int64_t{46}, addr), al_cons(al_list(int64_t{46}, int64_t{796855659068007935LL}), al_cons(al_list(int64_t{0}, vlbl), ven_rev)));
    return al_list(vlbl, al_fx_add(vid, int64_t{1}), al_put(ven_map, sym, vlbl), ven_rev2);
  }
}

/// Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
/// short rel8 forms are widened since external targets are never within rel8 range.
[[nodiscard]] AlVal xa_be_x64_jit_rw_branch(auto wop, auto cc, auto ext, auto jc, auto next_id, auto ven_map, auto ven_rev, auto acc) {
  const auto addr = xa_be_x64_jit_lookup_ext(ext, al_nth(int64_t{1}, jc));
  if (al_truthy(xa_be_x64_jit_rel32_safe_p(addr, al_nth(int64_t{2}, jc)))) {
    return al_list(
      al_cons(al_if(al_is_null(cc), [&]() { return al_list(wop, ext); }, [&]() { return al_list(wop, cc, ext); }), acc),
      next_id,
      ven_map,
      ven_rev
    );
  } else {
    const auto vr = xa_be_x64_jit_add_veneer(ext, jc, next_id, ven_map, ven_rev);
    const auto vlbl = al_nth(int64_t{0}, vr);
    return al_list(
      al_cons(al_if(al_is_null(cc), [&]() { return al_list(wop, vlbl); }, [&]() { return al_list(wop, cc, vlbl); }), acc),
      al_nth(int64_t{1}, vr),
      al_nth(int64_t{2}, vr),
      al_nth(int64_t{3}, vr)
    );
  }
}

/// Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
/// (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
/// through r11, and external `quad-label` words become absolute quads.
[[nodiscard]] AlVal xa_be_x64_jit_rw_ins(auto ins, auto jc, auto next_id, auto ven_map, auto ven_rev, auto acc) {
  const auto op = al_head(ins);
  const auto local_lbls = al_nth(int64_t{0}, jc);
  const auto ext_tbl = al_nth(int64_t{1}, jc);
  const auto jitvbase = al_nth(int64_t{2}, jc);
  if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{1}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      return xa_be_x64_jit_rw_branch(
        ((op == int64_t{9}) ? int64_t{9} : int64_t{7}),
        nullptr,
        ext,
        jc,
        next_id,
        ven_map,
        ven_rev,
        acc
      );
    }
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{2}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      return xa_be_x64_jit_rw_branch(
        int64_t{5},
        al_nth(int64_t{1}, ins),
        ext,
        jc,
        next_id,
        ven_map,
        ven_rev,
        acc
      );
    }
  } else if ((op == int64_t{15}) || (op == int64_t{16})) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{2}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      const auto addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
      const auto reg = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
        return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
      } else if (op == int64_t{15}) {
        return al_list(al_cons(al_list(int64_t{4}, reg, addr), acc), next_id, ven_map, ven_rev);
      } else {
        return al_list(
          al_cons(al_list(int64_t{2}, reg, reg, int64_t{0}), al_cons(al_list(int64_t{4}, reg, addr), acc)),
          next_id,
          ven_map,
          ven_rev
        );
      }
    }
  } else if (op == int64_t{17}) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{1}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      const auto addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
      const auto reg = al_nth(int64_t{2}, ins);
      if (al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
        return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
      } else if (reg == int64_t{11}) {
        throw std::runtime_error(al_str("x86-64 JIT far mov-ripr from r11 unsupported"));
      } else {
        return al_list(
          al_cons(al_list(int64_t{3}, int64_t{11}, int64_t{0}, reg), al_cons(al_list(int64_t{4}, int64_t{11}, addr), acc)),
          next_id,
          ven_map,
          ven_rev
        );
      }
    }
  } else if (op == int64_t{180}) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{2}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      const auto addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
      const auto reg = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
        return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
      } else {
        return al_list(
          al_cons(al_list(int64_t{81}, reg, int64_t{11}, int64_t{0}), al_cons(al_list(int64_t{4}, int64_t{11}, addr), acc)),
          next_id,
          ven_map,
          ven_rev
        );
      }
    }
  } else if (op == int64_t{47}) {
    const auto ext = xa_be_x64_jit_ext_target(al_nth(int64_t{1}, ins), local_lbls);
    if (al_is_null(ext)) {
      return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
    } else {
      return al_list(
        al_cons(al_list(int64_t{46}, xa_be_x64_jit_lookup_ext(ext, ext_tbl)), acc),
        next_id,
        ven_map,
        ven_rev
      );
    }
  } else {
    return al_list(al_cons(ins, acc), next_id, ven_map, ven_rev);
  }
}

/// Rewrite normalized function IR, threading veneer state only for opcodes with possible external references.
[[nodiscard]] AlVal xa_be_x64_jit_rw_loop(auto insts, auto jc, auto next_id, auto ven_map, auto ven_rev, auto acc) {
  if (al_is_null(insts)) {
    return al_list(al_reverse(acc), next_id, ven_map, ven_rev);
  } else {
    const auto ins = al_head(insts);
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{9}:
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        case int64_t{47}:
        case int64_t{180}:
        {
          const auto r = xa_be_x64_jit_rw_ins(ins, jc, next_id, ven_map, ven_rev, acc);
          return xa_be_x64_jit_rw_loop(
            al_tail(insts),
            jc,
            al_nth(int64_t{1}, r),
            al_nth(int64_t{2}, r),
            al_nth(int64_t{3}, r),
            al_nth(int64_t{0}, r)
          );
        }
        default: break;
      }
    }
    return xa_be_x64_jit_rw_loop(al_tail(insts), jc, next_id, ven_map, ven_rev, al_cons(ins, acc));
  }
}

/// Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute).
[[nodiscard]] AlVal xa_be_x64_jit_rewrite_data(auto dforms, auto local_lbls, auto ext_tbl, auto acc) {
  if (al_is_null(dforms)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(dforms);
    const auto ext = al_if((al_head(ins) == int64_t{47}), [&]() { return xa_be_x64_jit_ext_target(al_nth(int64_t{1}, ins), local_lbls); }, [&]() { return nullptr; });
    return xa_be_x64_jit_rewrite_data(
      al_tail(dforms),
      local_lbls,
      ext_tbl,
      al_cons(al_if(al_is_null(ext), [&]() { return ins; }, [&]() { return al_list(int64_t{46}, xa_be_x64_jit_lookup_ext(ext, ext_tbl)); }), acc)
    );
  }
}

/// Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
/// returns (sst next-id ven-map ven-rev).
[[nodiscard]] AlVal xa_be_x64_jit_stream_irs(auto irs, auto jc, auto next_id, auto ven_map, auto ven_rev, auto sst) {
  if (al_is_null(irs)) {
    return al_list(sst, next_id, ven_map, ven_rev);
  } else {
    const auto rw = xa_be_x64_jit_rw_loop(al_head(irs), jc, next_id, ven_map, ven_rev, nullptr);
    return xa_be_x64_jit_stream_irs(
      al_tail(irs),
      jc,
      al_nth(int64_t{1}, rw),
      al_nth(int64_t{2}, rw),
      al_nth(int64_t{3}, rw),
      xa_stream_add_fn_ir(al_nth(int64_t{0}, rw), al_nth(int64_t{2}, jc), sst)
    );
  }
}

/// Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
/// `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
/// table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
/// units); it doubles as the assembler seed since no referenced external is a unit-local label.
[[nodiscard]] AlVal xa_be_x64_emit_jit(auto u_irs, auto init_ir, auto top_irs, auto udata, auto symalist, auto jitvbase) {
  const auto u_n = xa_be_x64_jit_norm_irs(u_irs, nullptr);
  const auto init_n = xa_norm_insts(init_ir);
  const auto top_n = xa_be_x64_jit_norm_irs(top_irs, nullptr);
  const auto udata_n = xa_norm_insts(udata);
  const auto local_lbls = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_jit_collect_irs_lbls(u_n, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_jit_collect_lbls(init_n, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_jit_collect_irs_lbls(top_n, _x_th_3);
    return xa_be_x64_jit_collect_lbls(udata_n, _x_th_4);
  }();
  const auto need = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_jit_need_irs(u_n, local_lbls, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_jit_need_lbls(init_n, local_lbls, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_jit_need_irs(top_n, local_lbls, _x_th_3);
    return xa_be_x64_jit_need_lbls(udata_n, local_lbls, _x_th_4);
  }();
  const auto ext_tbl = al_if((al_len(need) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_be_x64_jit_ext_need(symalist, need, AlMap{}); });
  const auto jc = al_list(local_lbls, ext_tbl, jitvbase);
  const auto sst0 = xa_stream_new(int64_t{0}, ext_tbl);
  const auto r1 = xa_be_x64_jit_stream_irs(u_n, jc, int64_t{0}, AlMap{}, nullptr, sst0);
  const auto r2 = xa_be_x64_jit_stream_irs(
    al_list(init_n),
    jc,
    al_nth(int64_t{1}, r1),
    al_nth(int64_t{2}, r1),
    al_nth(int64_t{3}, r1),
    al_nth(int64_t{0}, r1)
  );
  const auto r3 = xa_be_x64_jit_stream_irs(
    top_n,
    jc,
    al_nth(int64_t{1}, r2),
    al_nth(int64_t{2}, r2),
    al_nth(int64_t{3}, r2),
    al_nth(int64_t{0}, r2)
  );
  const auto ven_rev = al_nth(int64_t{3}, r3);
  const auto sst4 = al_if(al_is_null(ven_rev), [&]() { return al_nth(int64_t{0}, r3); }, [&]() { return xa_stream_add_ir(al_reverse(ven_rev), jitvbase, al_nth(int64_t{0}, r3)); });
  return xa_stream_finish_jit(
    sst4,
    xa_be_x64_jit_rewrite_data(udata_n, local_lbls, ext_tbl, nullptr),
    jitvbase
  );
}

/// Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
/// symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
/// to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
/// const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
[[nodiscard]] AlVal xa_be_x64_jit_init_program_ir(auto cmod, auto top_fn, auto fn_lbl_map) {
  const auto initregs = al_list(int64_t{3}, int64_t{14}, int64_t{15});
  const auto ctx0 = make_xa_fnctx(
    "",
    "",
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    initregs,
    int64_t{0},
    nullptr
  );
  const auto qmod0 = xa_be_x64_cmod_reset_code(cmod);
  const auto rq = xa_init_quotes_loop(al_reverse(xa_cmod_xcmquos(qmod0)), ctx0, qmod0);
  const auto qmod1 = al_tail(rq);
  const auto quocode = al_reverse(xa_cmod_xcmcode(qmod1));
  const auto smod2 = xa_be_x64_cmod_reset_hot(qmod1);
  const auto objpfx = xa_cmod_xcmobjpfx(smod2);
  const auto nslots0 = al_fx_add(int64_t{3}, xa_fnctx_xfcmaxslot(al_head(rq)));
  const auto nslots = al_if(((nslots0 & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(nslots0, int64_t{1}); }, [&]() { return nslots0; });
  const auto sb_p = xa_cmod_sandbox_p(smod2);
  [[maybe_unused]] const auto _sb_fchk = [&]() -> AlVal {
    if (al_truthy(sb_p) && (nslots > int64_t{4096})) {
      throw std::runtime_error(al_str("Sandbox frame size limit exceeded"));
    } else {
      return true;
    }
  }();
  const auto sg_st = xa_be_x64_emit_stack_guard(
    al_fx_mul(int64_t{8}, al_fx_add(nslots, int64_t{4})),
    al_list(al_list(al_list(int64_t{0}, "xa_init_program")), nullptr, smod2)
  );
  const auto b0 = al_nth(int64_t{0}, sg_st);
  const auto smod3 = al_nth(int64_t{2}, sg_st);
  const auto b1 = [&]() -> AlVal {
    if (al_truthy(sb_p)) {
      return xa_asm(
        b0,
        mov_rgs(int64_t{11}, int64_t{328}),
        sub_ri(int64_t{11}, int64_t{1}),
        mov_gsr(int64_t{328}, int64_t{11}),
        jcc("l", "rt_sandbox_fuel_err")
      );
    } else {
      return b0;
    }
  }();
  const auto b2 = xa_rt_pro_with(nslots, int64_t{0}, b1);
  const auto b3 = xa_init_syms_buf(al_reverse(xa_cmod_xcmsymord(smod3)), objpfx, b2);
  const auto b4 = xa_init_bigs_buf(al_reverse(xa_cmod_xcmbigord(smod3)), objpfx, b3);
  const auto b5 = xa_rev_prepend(quocode, b4);
  const auto b5f = al_if(al_truthy(sb_p), [&]() { return b5; }, [&]() { return xa_asm(b5, call("rt_w2s_jit_init_freeze")); });
  const auto b6 = al_if(al_is_null(xa_cmod_xcmtops(smod3)), [&]() { return b5f; }, [&]() { return xa_asm(b5f, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map))); });
  const auto b7 = xa_rt_epi_onto(b6);
  return al_cons(smod3, xa_peephole_for_mod(al_reverse(b7), smod3));
}

/// Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
/// non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
[[nodiscard]] AlVal xa_be_x64_jit_compile_irs_seq(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto o2_peep_p, auto target, auto nogc_fns, auto nhr_ctx, auto acc) {
  if (al_is_null(funcs)) {
    return al_cons(al_reverse(acc), cmod);
  } else {
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      nullptr,
      nogc_fns,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto cmod1 = xa_be_x64_cmod_reset_hot(al_nth(int64_t{1}, payload));
      const auto ir = al_nth(int64_t{0}, payload);
      const auto opt = al_if(al_truthy(o2_peep_p), [&]() { return xa_peephole_o2(ir); }, [&]() { return xa_peephole_for_mod(ir, cmod1); });
      return xa_be_x64_jit_compile_irs_seq(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        cmod1,
        fast_ra_p,
        check_p,
        o2_peep_p,
        target,
        nogc_fns,
        nhr_ctx,
        al_cons(opt, acc)
      );
    }
  }
}

/// Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
/// labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
[[nodiscard]] AlVal xa_be_x64_jit_par_span() {
  return int64_t{10000000};
}

/// Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
/// cold code, intern order lists, quotes and data, and the chunk's private label-id base.
[[nodiscard]] AlVal xa_be_x64_jit_par_cmod(auto mod, auto base_id) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  return al_cons(nullptr, al_cons(nullptr, al_cons(base_id, al_put(al_put(al_put(al_put(al_put(v, int64_t{7}, nullptr), int64_t{9}, nullptr), int64_t{11}, nullptr), int64_t{12}, nullptr), int64_t{13}, nullptr))));
}

/// `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
/// fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
/// what the chunk added (newest first).
[[nodiscard]] AlVal xa_be_x64_jit_par_chunk(auto task) {
  const auto r = xa_be_x64_jit_compile_irs_seq(
    al_at_c<1>(task),
    al_at_c<3>(task),
    al_at_c<4>(task),
    al_at_c<2>(task),
    al_at_c<5>(task),
    al_at_c<6>(task),
    al_at_c<7>(task),
    xa_air_ra_target_x64(),
    al_at_c<8>(task),
    al_at_c<9>(task),
    nullptr
  );
  const auto cm = al_tail(r);
  return std::vector<AlVal>{
    al_head(r),
    xa_cmod_xcmsymord(cm),
    xa_cmod_xcmstrord(cm),
    xa_cmod_xcmbigord(cm),
    xa_cmod_xcmquos(cm),
    xa_cmod_xcmdata(cm),
    xa_cmod_xcmcold(cm),
    al_at_c<0>(task),
    xa_cmod_xcmid(cm),
  };
}

/// Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`.
[[nodiscard]] AlVal xa_be_x64_jit_par_tasks(auto chunks, auto k, auto id0, auto cmod, auto fn_lbl_map, auto data_map, auto fast_ra_p, auto check_p, auto o2_peep_p, auto nogc_fns, auto nhr_ctx, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto base = al_fx_add(id0, al_fx_mul(al_fx_add(k, int64_t{1}), xa_be_x64_jit_par_span()));
    return xa_be_x64_jit_par_tasks(
      al_tail(chunks),
      al_fx_add(k, int64_t{1}),
      id0,
      cmod,
      fn_lbl_map,
      data_map,
      fast_ra_p,
      check_p,
      o2_peep_p,
      nogc_fns,
      nhr_ctx,
      al_cons(std::vector<AlVal>{
        base,
        al_head(chunks),
        xa_be_x64_jit_par_cmod(cmod, base),
        fn_lbl_map,
        data_map,
        fast_ra_p,
        check_p,
        o2_peep_p,
        nogc_fns,
        nhr_ctx,
      }, acc)
    );
  }
}

/// Codegen cost proxy of one AIR-L function: its instruction count plus one per block.
[[nodiscard]] AlVal xa_be_x64_jit_fn_weight_loop(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_x64_jit_fn_weight_loop(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, al_fx_add(int64_t{1}, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i)))))
    );
  }
}

/// Weights of `funcs` in order.
[[nodiscard]] AlVal xa_be_x64_jit_fn_weights(auto funcs, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(acc);
  } else {
    const auto blks = xa_air_fn_blocks(al_head(funcs));
    return xa_be_x64_jit_fn_weights(
      al_tail(funcs),
      al_cons(xa_be_x64_jit_fn_weight_loop(blks, int64_t{0}, xa_air_v_nblks(blks), int64_t{0}), acc)
    );
  }
}

/// Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached.
[[nodiscard]] AlVal xa_be_x64_jit_par_next_j(auto c, auto k, auto wt, auto j) {
  if ((j < k) && (al_fx_mul(c, k) >= al_fx_mul(j, wt))) {
    return xa_be_x64_jit_par_next_j(c, k, wt, al_fx_add(j, int64_t{1}));
  } else {
    return j;
  }
}

/// Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
/// closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
[[nodiscard]] AlVal xa_be_x64_jit_par_split(auto funcs, auto ws, auto k, auto wt, auto c, auto j, auto cur, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(al_reverse(cur), acc); }));
  } else {
    const auto c1 = al_fx_add(c, al_head(ws));
    const auto cur1 = al_cons(al_head(funcs), cur);
    if ((j < k) && (al_fx_mul(c1, k) >= al_fx_mul(j, wt))) {
      return xa_be_x64_jit_par_split(
        al_tail(funcs),
        al_tail(ws),
        k,
        wt,
        c1,
        xa_be_x64_jit_par_next_j(c1, k, wt, j),
        nullptr,
        al_cons(al_reverse(cur1), acc)
      );
    } else {
      return xa_be_x64_jit_par_split(al_tail(funcs), al_tail(ws), k, wt, c1, j, cur1, acc);
    }
  }
}

/// Sum of a weight list.
[[nodiscard]] AlVal xa_be_x64_jit_sum(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_be_x64_jit_sum(al_tail(ws), al_fx_add(acc, al_head(ws)));
  }
}

/// Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
/// that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
/// the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
[[nodiscard]] AlVal xa_be_x64_jit_par_merge_ord(auto fwd, auto pfx, auto mod, auto tbl, auto mord, auto ren) {
  if (al_is_null(fwd)) {
    return al_list(tbl, mord, ren);
  } else {
    const auto it = al_head(fwd);
    const auto hit = xa_sb_get_val(al_tail(it), tbl);
    if (al_is_null(hit)) {
      return xa_be_x64_jit_par_merge_ord(
        al_tail(fwd),
        pfx,
        mod,
        xa_sb_put(al_tail(it), al_head(it), tbl),
        al_cons(it, mord),
        ren
      );
    } else {
      return xa_be_x64_jit_par_merge_ord(
        al_tail(fwd),
        pfx,
        mod,
        tbl,
        mord,
        al_put(ren, xa_obj_sym(pfx, al_head(it), mod), xa_obj_sym(pfx, hit, mod))
      );
    }
  }
}

/// The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
/// numeric), or nil when it carries no label from `ren`.
[[nodiscard]] AlVal xa_be_x64_jit_par_ren_lbl(auto ins, auto ren) {
  const auto op = al_if(al_is_int(al_head(ins)), [&]() { return al_head(ins); }, [&]() { return xa_op_id(al_head(ins)); });
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{17}:
      case int64_t{47}:
      {
        return al_get(ren, al_nth(int64_t{1}, ins));
      }
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{15}:
      case int64_t{16}:
      {
        return al_get(ren, al_nth(int64_t{2}, ins));
      }
      default: break;
    }
  }
  return nullptr;
}

/// True when some instruction of `insts` references a label renamed in `ren`.
[[nodiscard]] AlVal xa_be_x64_jit_par_ren_hit_p(auto insts, auto ren) {
  if (al_is_null(insts)) {
    return nullptr;
  } else if (al_is_null(xa_be_x64_jit_par_ren_lbl(al_head(insts), ren))) {
    return xa_be_x64_jit_par_ren_hit_p(al_tail(insts), ren);
  } else {
    return true;
  }
}

/// Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form).
[[nodiscard]] AlVal xa_be_x64_jit_par_ren_insts(auto insts, auto ren, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(insts);
    const auto nl = xa_be_x64_jit_par_ren_lbl(ins, ren);
    const auto op = al_if(al_is_int(al_head(ins)), [&]() { return al_head(ins); }, [&]() { return xa_op_id(al_head(ins)); });
    return xa_be_x64_jit_par_ren_insts(
      al_tail(insts),
      ren,
      al_cons([&]() -> AlVal {
        if (al_is_null(nl)) {
          return ins;
        } else if (al_truthy([&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{7}:
              case int64_t{8}:
              case int64_t{9}:
              case int64_t{17}:
              case int64_t{47}:
              {
                return true;
              }
              default: break;
            }
          }
          return nullptr;
        }())) {
          return al_cons(op, al_cons(nl, al_tail(al_tail(ins))));
        } else {
          return al_cons(op, al_cons(al_nth(int64_t{1}, ins), al_cons(nl, al_tail(al_tail(al_tail(ins))))));
        }
      }(), acc)
    );
  }
}

/// Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label.
[[nodiscard]] AlVal xa_be_x64_jit_par_ren_irs(auto irs, auto ren, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_jit_par_ren_irs(
      al_tail(irs),
      ren,
      al_cons(al_if(al_truthy(xa_be_x64_jit_par_ren_hit_p(al_head(irs), ren)), [&]() { return xa_be_x64_jit_par_ren_insts(al_head(irs), ren, nullptr); }, [&]() { return al_head(irs); }), acc)
    );
  }
}

/// Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
/// above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
/// sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
[[nodiscard]] AlVal xa_be_x64_jit_par_merge(auto res_vec, auto idx, auto mod, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data, auto cold, auto irs_rev) {
  if (idx >= al_len(res_vec)) {
    const auto v = al_tail(al_tail(al_tail(mod)));
    return al_cons(al_reverse(irs_rev), al_cons(nullptr, al_cons(cold, al_cons(al_fx_add(xa_cmod_xcmid(mod), al_fx_mul(al_fx_add(idx, int64_t{1}), xa_be_x64_jit_par_span())), al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(v, int64_t{6}, syms), int64_t{7}, symord), int64_t{8}, strs), int64_t{9}, strord), int64_t{10}, bigs), int64_t{11}, bigord), int64_t{12}, quos), int64_t{13}, data)))));
  } else {
    const auto res = al_at(res_vec, idx);
    if (al_at_c<8>(res) >= al_fx_add(al_at_c<7>(res), xa_be_x64_jit_par_span())) {
      throw std::runtime_error(al_str("x86-64 JIT parallel codegen: chunk label-id span exhausted"));
    } else {
      const auto ms = xa_be_x64_jit_par_merge_ord(
        al_reverse(al_at_c<1>(res)),
        "xsym_",
        mod,
        syms,
        symord,
        AlMap{}
      );
      const auto mt = xa_be_x64_jit_par_merge_ord(
        al_reverse(al_at_c<2>(res)),
        "xstr_",
        mod,
        strs,
        strord,
        al_nth(int64_t{2}, ms)
      );
      const auto mb = xa_be_x64_jit_par_merge_ord(
        al_reverse(al_at_c<3>(res)),
        "xbig_",
        mod,
        bigs,
        bigord,
        al_nth(int64_t{2}, mt)
      );
      const auto ren = al_nth(int64_t{2}, mb);
      const auto dup_p = (al_len(ren) > int64_t{0});
      const auto cirs = al_if(al_truthy(dup_p), [&]() { return xa_be_x64_jit_par_ren_irs(al_at_c<0>(res), ren, nullptr); }, [&]() { return al_at_c<0>(res); });
      const auto cdata = al_if(al_truthy(dup_p), [&]() { return xa_be_x64_jit_par_ren_insts(al_at_c<5>(res), ren, nullptr); }, [&]() { return al_at_c<5>(res); });
      return xa_be_x64_jit_par_merge(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        mod,
        al_nth(int64_t{0}, ms),
        al_nth(int64_t{1}, ms),
        al_nth(int64_t{0}, mt),
        al_nth(int64_t{1}, mt),
        al_nth(int64_t{0}, mb),
        al_nth(int64_t{1}, mb),
        xa_append_fast(al_at_c<4>(res), quos),
        xa_append_fast(cdata, data),
        xa_append_fast(al_at_c<6>(res), cold),
        xa_rev_prepend(cirs, irs_rev)
      );
    }
  }
}

/// Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
/// `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
/// non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
/// so chunks never build a second quote object for a label another chunk also references.
[[nodiscard]] AlVal xa_be_x64_jit_par_compile_irs(auto funcs, auto n, auto fn_lbl_map, auto data_map, auto cmod0, auto fast_ra_p, auto check_p, auto o2_peep_p) {
  const auto cmod = xa_cmod_prereg_quote_dm(data_map, cmod0);
  const auto ws = xa_be_x64_jit_fn_weights(funcs, nullptr);
  const auto k = xa_be_x64_jit_par_nchunks(n);
  const auto chunks = xa_be_x64_jit_par_split(
    funcs,
    ws,
    k,
    xa_be_x64_jit_sum(ws, int64_t{0}),
    int64_t{0},
    int64_t{1},
    nullptr,
    nullptr
  );
  const auto tasks = xa_be_x64_jit_par_tasks(
    chunks,
    int64_t{0},
    xa_cmod_xcmid(cmod),
    cmod,
    fn_lbl_map,
    data_map,
    fast_ra_p,
    check_p,
    o2_peep_p,
    xa_be_x64_compute_nogc_fns(funcs),
    xa_be_x64_mk_nhr_ctx(funcs, xa_air_ra_target_x64()),
    nullptr
  );
  const auto res_vec = al_pmap(xa_be_x64_jit_par_chunk, tasks);
  return xa_be_x64_jit_par_merge(
    res_vec,
    int64_t{0},
    cmod,
    xa_cmod_xcmsyms(cmod),
    xa_cmod_xcmsymord(cmod),
    xa_cmod_xcmstrs(cmod),
    xa_cmod_xcmstrord(cmod),
    xa_cmod_xcmbigs(cmod),
    xa_cmod_xcmbigord(cmod),
    xa_cmod_xcmquos(cmod),
    xa_cmod_xcmdata(cmod),
    xa_cmod_xcmcold(cmod),
    nullptr
  );
}

/// Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance.
[[nodiscard]] AlVal xa_be_x64_jit_par_nchunks(auto n) {
  const auto k = al_fx_div(n, int64_t{3});
  if (k < int64_t{8}) {
    return int64_t{8};
  } else if (k > int64_t{24}) {
    return int64_t{24};
  } else {
    return k;
  }
}

/// Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
/// fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
/// to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
[[nodiscard]] AlVal xa_be_x64_jit_compile_irs(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto o2_peep_p, auto target, auto acc) {
  const auto n = al_if((al_is_null(acc) && al_is_null(xa_cmod_sandbox_p(cmod))), [&]() { return xa_list_len(funcs); }, [&]() { return int64_t{0}; });
  if (n >= int64_t{24}) {
    return xa_be_x64_jit_par_compile_irs(
      funcs,
      n,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      o2_peep_p
    );
  } else {
    return xa_be_x64_jit_compile_irs_seq(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      o2_peep_p,
      target,
      xa_be_x64_compute_nogc_fns(funcs),
      xa_be_x64_mk_nhr_ctx(funcs, target),
      acc
    );
  }
}

/// Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
/// sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
/// `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
[[nodiscard]] AlVal xa_be_x64_compile_jit_from_cmod(auto cmod0, auto symalist, auto jitvbase) {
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
  const auto data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), AlMap{});
  const auto sb = (!al_is_null(xa_cmod_sandbox_p(cmod0)));
  const auto lmod = al_if(al_truthy(sb), [&]() { return xa_air_opt_verify_hmod(true, hmod); }, [&]() { return xa_air_opt_compile_hmod(nullptr, hmod); });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
  const auto target = xa_air_ra_target_x64();
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), nullptr, nullptr);
  const auto upr = xa_be_x64_jit_compile_irs(
    al_head(f_sp),
    fn_lbl_map,
    data_map,
    cmod0b,
    sb,
    sb,
    (!al_truthy(sb)),
    target,
    nullptr
  );
  const auto tpr = xa_be_x64_jit_compile_irs(
    al_tail(f_sp),
    fn_lbl_map,
    data_map,
    al_tail(upr),
    sb,
    sb,
    nullptr,
    target,
    nullptr
  );
  const auto ipr = xa_be_x64_jit_init_program_ir(al_tail(tpr), top_fn, fn_lbl_map);
  return xa_be_x64_emit_jit(
    al_head(upr),
    al_tail(ipr),
    al_head(tpr),
    xa_build_user_data(al_head(ipr)),
    symalist,
    jitvbase
  );
}

/// Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
/// lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
/// error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_x64_jit_frontend(auto forms) {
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
  return al_cons(mod1ty, uforms);
}

/// Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
/// AIR W^X JIT package linked against the host runtime symbols in `symalist`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_x64_compile_jit(auto forms, auto symalist, auto jitvbase) {
  return xa_be_x64_compile_jit_from_cmod(
    al_head(xa_be_x64_jit_frontend(forms)),
    symalist,
    jitvbase
  );
}

/// Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
/// compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
/// budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
/// `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
/// user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
/// their `__xa_b_` aliases (`xa-umac-shield-forms`).
// effects: !io
[[nodiscard]] AlVal xa_be_x64_compile_jit_sandbox(auto forms0, auto symalist, auto jitvbase, auto caps) {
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
  const auto mod0 = xa_be_x64_cmod_set_pure_o2(mod0a, al_list(nullptr, nullptr, nullptr, cf));
  const auto mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), true));
  const auto mod1s = al_if(al_truthy(mscratch), [&]() { return xa_umac_scratch_shake(mod1u, uforms, stdforms); }, [&]() { return xa_shake_mod(mod1u, nullptr); });
  const auto mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, true));
  const auto mod1f = xa_infer_fixparams(mod1c);
  const auto mod1ty = xa_infer_types_mod(mod1f);
  return xa_be_x64_compile_jit_from_cmod(mod1ty, symalist, jitvbase);
}

/// Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
/// proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
// local
[[nodiscard]] AlVal xa_be_x64_lea11_safe_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{115}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops.
// local
[[nodiscard]] AlVal xa_be_x64_dedup_lea11_loop(auto xs, auto cur, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{148}) &&
      (xa_list_len(ins) >= int64_t{4}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{11})) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{11}))) {
      if (al_equal(ins, cur)) {
        return xa_be_x64_dedup_lea11_loop(al_tail(xs), cur, acc);
      } else {
        return xa_be_x64_dedup_lea11_loop(al_tail(xs), ins, al_cons(ins, acc));
      }
    } else if ((!al_is_null(cur)) && al_truthy(xa_be_x64_lea11_safe_op_p(op))) {
      return xa_be_x64_dedup_lea11_loop(al_tail(xs), cur, al_cons(ins, acc));
    } else {
      return xa_be_x64_dedup_lea11_loop(al_tail(xs), nullptr, al_cons(ins, acc));
    }
  }
}

/// Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores.
[[nodiscard]] AlVal xa_be_x64_dedup_lea_r11(auto ir) {
  if (al_is_pair(ir)) {
    return xa_be_x64_dedup_lea11_loop(ir, nullptr, nullptr);
  } else {
    return ir;
  }
}

/// Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`.
// local
[[nodiscard]] AlVal xa_be_x64_lbl_tail_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_lbl_tail_map(
      al_tail(xs),
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(m, al_nth(int64_t{1}, ins), al_tail(xs)); }, [&]() { return m; })
    );
  }
}

/// Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
/// Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
// local
[[nodiscard]] AlVal xa_be_x64_r11_dead_wl(auto cur, auto wl, auto lbl_m, auto defs, auto seen, int64_t budget) {
  if (budget <= int64_t{0}) {
    return nullptr;
  } else if (al_eq(cur, al_sym("done"))) {
    if (al_is_null(wl)) {
      return true;
    } else {
      return xa_be_x64_r11_dead_wl(
        al_head(wl),
        al_tail(wl),
        lbl_m,
        defs,
        seen,
        al_fx_sub(budget, int64_t{1})
      );
    }
  } else if (al_is_null(cur)) {
    return nullptr;
  } else {
    const auto ins = al_head(cur);
    const auto op = al_head(ins);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
      } else {
        return xa_be_x64_r11_dead_wl(al_tail(cur), wl, lbl_m, defs, al_put(seen, lbl, true), b1);
      }
    } else if (op == int64_t{21}) {
      return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_has(lbl_m, tgt)) {
        if (al_has(seen, tgt)) {
          return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
        } else {
          return xa_be_x64_r11_dead_wl(al_get(lbl_m, tgt), wl, lbl_m, defs, al_put(seen, tgt, true), b1);
        }
      } else if (al_truthy(xa_be_x64_r11_ext_clobber_p(tgt, defs))) {
        return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if (al_has(lbl_m, tgt)) {
        const auto wl1 = al_if(al_has(seen, tgt), [&]() { return wl; }, [&]() { return al_cons(al_get(lbl_m, tgt), wl); });
        const auto s1 = al_if(al_has(seen, tgt), [&]() { return seen; }, [&]() { return al_put(seen, tgt, true); });
        return xa_be_x64_r11_dead_wl(al_tail(cur), wl1, lbl_m, defs, s1, b1);
      } else if (al_truthy(xa_be_x64_r11_ext_clobber_p(tgt, defs))) {
        return xa_be_x64_r11_dead_wl(al_tail(cur), wl, lbl_m, defs, seen, b1);
      } else {
        return nullptr;
      }
    } else if (op == int64_t{9}) {
      if (al_truthy(xa_be_x64_r11_ext_clobber_p(al_nth(int64_t{1}, ins), defs))) {
        return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{78}) || (op == int64_t{139})) {
      if (al_nth(int64_t{2}, ins) == int64_t{11}) {
        return nullptr;
      } else {
        return xa_be_x64_r11_dead_wl(al_tail(cur), wl, lbl_m, defs, seen, b1);
      }
    } else {
      const auto u = xa_be_x64_lv_step(ins, int64_t{0}, nullptr, nullptr, nullptr, int64_t{61759});
      const auto a = xa_be_x64_lv_step(ins, int64_t{131071}, nullptr, nullptr, nullptr, int64_t{61759});
      if (!((u & int64_t{2048}) == int64_t{0})) {
        return nullptr;
      } else if ((a & int64_t{2048}) == int64_t{0}) {
        return xa_be_x64_r11_dead_wl(al_sym("done"), wl, lbl_m, defs, seen, b1);
      } else {
        return xa_be_x64_r11_dead_wl(al_tail(cur), wl, lbl_m, defs, seen, b1);
      }
    }
  }
}

/// True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed).
[[nodiscard]] AlVal xa_be_x64_r11_dead_cfg_p(auto xs, auto lbl_m, auto defs) {
  return xa_be_x64_r11_dead_wl(xs, nullptr, lbl_m, defs, AlMap{}, int64_t{96});
}

/// Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`.
[[nodiscard]] AlVal xa_be_x64_tc_ovf_lbl_tails(auto ir) {
  return xa_be_x64_lbl_tail_map(ir, AlMap{});
}

/// Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
/// hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
// local
[[nodiscard]] AlVal xa_be_x64_r3_latch_insts_ok(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.fix.word")) {
      return xa_be_x64_r3_latch_insts_ok(iv, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r3_tiny_latch_p(auto blk, auto blks, auto blkidx) {
  const auto tm = xa_air_blk_term(blk);
  const auto at = xa_air_blk_attrs(blk);
  const auto iv = xa_air_blk_insts(blk);
  return al_and(
    al_is_null(xa_air_blk_params(blk)),
    [&]() -> AlVal {
      return al_and(
        (al_len(iv) <= int64_t{5}),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_r3_latch_insts_ok(iv, int64_t{0}, al_len(iv)),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_is_null(tm)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_str(xa_air_term_op(tm)), "jump"),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto as = xa_air_term_args(tm);
                                    const auto tid = al_if((al_is_pair(as) && al_eq(xa_air_v_op_tag(al_head(as)), al_sym("blk-ref"))), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_head(as)))); }, [&]() { return nullptr; });
                                    return al_and(
                                      (!al_is_null(tid)),
                                      [&]() -> AlVal {
                                        return xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, tid)), "loop-header");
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

// local
[[nodiscard]] AlVal xa_be_x64_r4_guard_cmp_p(std::string op) {
  return (al_equal(op, "l.ule") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"));
}

/// If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil.
// local
[[nodiscard]] AlVal xa_be_x64_r4_fast_guard_latch(int64_t gid, int64_t b, auto blks, auto blkidx, auto pred_cnt) {
  if ((gid <= int64_t{0}) || (gid == b) || (!(al_equal(al_get(pred_cnt, gid), int64_t{1})))) {
    return nullptr;
  } else {
    const auto gblk = al_vec_ref(blks, gid);
    const auto gt = xa_air_blk_term(gblk);
    const auto gat = xa_air_blk_attrs(gblk);
    const auto giv = xa_air_blk_insts(gblk);
    if (al_is_pair(xa_air_blk_params(gblk)) ||
      (al_len(giv) > int64_t{1}) ||
      ((al_len(giv) == int64_t{1}) &&
        (!al_truthy(xa_be_x64_r4_guard_cmp_p(al_str(xa_air_inst_op(al_at_c<0>(giv))))))) ||
      al_truthy(xa_air_v_has_attr_p(gat, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(gat, "handler")) ||
      al_truthy(xa_air_v_has_attr_p(gat, "loop-header")) ||
      al_is_null(gt) ||
      (!(al_equal(al_str(xa_air_term_op(gt)), "br")))) {
      return nullptr;
    } else {
      const auto tas = xa_air_term_args(gt);
      const auto t2 = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto f2 = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto t2_ok = al_and(
        (!al_is_null(t2)),
        [&]() -> AlVal {
          return al_and(
            (t2 > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(t2 == b)),
                [&]() -> AlVal {
                  return al_and(
                    (!(t2 == gid)),
                    [&]() -> AlVal {
                      return al_and(
                        [&]() -> AlVal {
                          const auto pc = al_get(pred_cnt, t2);
                          return ((!al_is_null(pc)) && (pc <= int64_t{2}));
                        }(),
                        [&]() -> AlVal {
                          return xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, t2), blks, blkidx);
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
      const auto f2_ok = al_and(
        (!al_is_null(f2)),
        [&]() -> AlVal {
          return al_and(
            (f2 > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(f2 == b)),
                [&]() -> AlVal {
                  return al_and(
                    (!(f2 == gid)),
                    [&]() -> AlVal {
                      return al_and(
                        [&]() -> AlVal {
                          const auto pc = al_get(pred_cnt, f2);
                          return ((!al_is_null(pc)) && (pc <= int64_t{2}));
                        }(),
                        [&]() -> AlVal {
                          return xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, f2), blks, blkidx);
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
      if (al_truthy(t2_ok) && (!al_truthy(f2_ok))) {
        return t2;
      } else if (al_truthy(f2_ok) && (!al_truthy(t2_ok))) {
        return f2;
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r3_drop_id(auto ord, int64_t mv, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else if (al_head(ord) == mv) {
    return xa_be_x64_r3_drop_id(al_tail(ord), mv, acc);
  } else {
    return xa_be_x64_r3_drop_id(al_tail(ord), mv, al_cons(al_head(ord), acc));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r3_ins_after(auto ord, int64_t aft, int64_t mv, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else if (al_head(ord) == aft) {
    return xa_be_x64_r3_ins_after(al_tail(ord), aft, mv, al_cons(mv, al_cons(al_head(ord), acc)));
  } else {
    return xa_be_x64_r3_ins_after(al_tail(ord), aft, mv, al_cons(al_head(ord), acc));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r3_latch_find(auto ord, auto blks, auto blkidx, auto pred_cnt) {
  if (al_is_null(ord) || al_is_null(al_tail(ord))) {
    return nullptr;
  } else {
    const auto b = al_head(ord);
    const auto nx = al_head(al_tail(ord));
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_be_x64_r3_latch_find(al_tail(ord), blks, blkidx, pred_cnt);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto tid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto fid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto ft = al_and(
        (!al_is_null(fid)),
        [&]() -> AlVal {
          return al_and(
            (fid > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(fid == nx)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto pc = al_get(pred_cnt, fid);
                      return ((!al_is_null(pc)) && (pc <= int64_t{2}));
                    }(),
                    [&]() -> AlVal {
                      return xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, fid), blks, blkidx);
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto tt = al_and(
        (!al_is_null(tid)),
        [&]() -> AlVal {
          return al_and(
            (tid > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(tid == nx)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto pc = al_get(pred_cnt, tid);
                      return ((!al_is_null(pc)) && (pc <= int64_t{2}));
                    }(),
                    [&]() -> AlVal {
                      return xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, tid), blks, blkidx);
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto tg = al_if((al_truthy(ft) || al_truthy(tt) || al_is_null(tid)), [&]() { return nullptr; }, [&]() { return xa_be_x64_r4_fast_guard_latch(tid, b, blks, blkidx, pred_cnt); });
      const auto fg = al_if((al_truthy(ft) || al_truthy(tt) || (!al_is_null(tg)) || al_is_null(fid)), [&]() { return nullptr; }, [&]() { return xa_be_x64_r4_fast_guard_latch(fid, b, blks, blkidx, pred_cnt); });
      if (al_truthy(ft) && (!al_truthy(tt))) {
        return al_list(b, fid);
      } else if (al_truthy(tt) && (!al_truthy(ft))) {
        return al_list(b, tid);
      } else if (!al_is_null(tg)) {
        return al_list(b, tid, tg);
      } else if (!al_is_null(fg)) {
        return al_list(b, fid, fg);
      } else {
        return xa_be_x64_r3_latch_find(al_tail(ord), blks, blkidx, pred_cnt);
      }
    }
  }
}

/// Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit.
// local
[[nodiscard]] AlVal xa_be_x64_r4_has_self_call_p(auto wl, auto blks, auto bi, auto fname, auto seen, int64_t fuel) {
  if (al_is_null(wl)) {
    return al_sym("no");
  } else if (fuel <= int64_t{0}) {
    return al_sym("unk");
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_r4_has_self_call_p(al_tail(wl), blks, bi, fname, seen, fuel);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_be_x64_r4_iv_calls_fn(iv, int64_t{0}, al_len(iv), fname))) {
      return al_sym("yes");
    } else {
      const auto tgs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr); });
      return xa_be_x64_r4_has_self_call_p(
        xa_rev_prepend(tgs, al_tail(wl)),
        blks,
        bi,
        fname,
        al_put(seen, b, true),
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r4_iv_calls_fn(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname)) {
      return true;
    } else {
      return xa_be_x64_r4_iv_calls_fn(iv, al_fx_add(i, int64_t{1}), n, fname);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r4_reach_blks(auto wl, auto blks, auto bi, auto seen, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return seen;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_r4_reach_blks(al_tail(wl), blks, bi, seen, fuel);
  } else {
    const auto b = al_head(wl);
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto tgs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr); });
    return xa_be_x64_r4_reach_blks(
      xa_rev_prepend(tgs, al_tail(wl)),
      blks,
      bi,
      al_put(seen, b, true),
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r4_part_ord(auto ord, auto lset, auto keep_a, auto tail_a) {
  if (al_is_null(ord)) {
    return xa_append_fast(al_reverse(keep_a), al_reverse(tail_a));
  } else {
    const auto b = al_head(ord);
    if (al_has(lset, b)) {
      return xa_be_x64_r4_part_ord(al_tail(ord), lset, keep_a, al_cons(b, tail_a));
    } else {
      return xa_be_x64_r4_part_ord(al_tail(ord), lset, al_cons(b, keep_a), tail_a);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r4_set_diff(auto ks, auto rset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_x64_r4_set_diff(
      al_tail(ks),
      rset,
      al_if(al_has(rset, al_head(ks)), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), true); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r4_entry_rec_fallthrough(auto ord, auto blks, auto air_fn, auto bi) {
  if (al_is_null(ord) || al_is_null(al_tail(ord)) || (!(al_head(ord) == int64_t{0}))) {
    return ord;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto tm = xa_air_blk_term(b0);
    const auto nx = al_head(al_tail(ord));
    if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
      return ord;
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto tid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto fid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto fnm = al_str(xa_air_fn_name(air_fn));
      if ((!al_is_null(tid)) &&
        (!al_is_null(fid)) &&
        (tid == nx) &&
        (!(fid == nx)) &&
        (fid > int64_t{0}) &&
        al_eq(xa_be_x64_r4_has_self_call_p(al_list(tid), blks, bi, fnm, AlMap{}, int64_t{128}), al_sym("no")) &&
        al_eq(xa_be_x64_r4_has_self_call_p(al_list(fid), blks, bi, fnm, AlMap{}, int64_t{128}), al_sym("yes"))) {
        const auto l0 = xa_be_x64_r4_reach_blks(al_list(tid), blks, bi, AlMap{}, int64_t{256});
        const auto r0 = xa_be_x64_r4_reach_blks(al_list(fid), blks, bi, AlMap{}, int64_t{256});
        const auto lonly = al_del(xa_be_x64_r4_set_diff(al_map_keys(l0), r0, AlMap{}), int64_t{0});
        if (al_has(lonly, fid)) {
          return ord;
        } else {
          return xa_be_x64_r4_part_ord(ord, lonly, nullptr, nullptr);
        }
      } else {
        return ord;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_r3_latch_fallthrough(auto ord, auto blks, auto air_fn) {
  const auto bi = xa_air_fn_blkidx(air_fn);
  const auto nb = al_len(blks);
  const auto ord0 = xa_be_x64_r4_entry_rec_fallthrough(ord, blks, air_fn, bi);
  const auto pc = al_if((nb < int64_t{4}), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{}); });
  const auto hit = al_if(al_is_null(pc), [&]() { return nullptr; }, [&]() { return xa_be_x64_r3_latch_find(ord0, blks, bi, pc); });
  if (al_is_null(hit)) {
    return ord0;
  } else if (xa_list_len(hit) == int64_t{2}) {
    return xa_be_x64_r3_ins_after(
      xa_be_x64_r3_drop_id(ord0, al_nth(int64_t{1}, hit), nullptr),
      al_nth(int64_t{0}, hit),
      al_nth(int64_t{1}, hit),
      nullptr
    );
  } else {
    const auto b = al_nth(int64_t{0}, hit);
    const auto g = al_nth(int64_t{1}, hit);
    const auto l = al_nth(int64_t{2}, hit);
    const auto o1 = xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(ord0, g, nullptr), b, g, nullptr);
    return xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(o1, l, nullptr), g, l, nullptr);
  }
}

/// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
[[nodiscard]] AlVal xa_be_x64_ir_has_op_p(auto ir, auto op) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == op)) {
    return true;
  } else {
    return xa_be_x64_ir_has_op_p(al_tail(ir), op);
  }
}

