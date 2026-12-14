// [Alien pure view (cpp) | 280 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_rec_str_lt_at(auto a, auto b, auto i);
[[nodiscard]] AlVal xa_rec_low_sym_or(auto x);
[[nodiscard]] AlVal xa_rec_canon_list(auto xs, auto tpctx, auto depth, auto acc);
[[nodiscard]] AlVal xa_rec_canon_rec(auto typ, auto tpctx, auto depth);
[[nodiscard]] AlVal xa_rec_len_names(auto stk, auto acc);
[[nodiscard]] AlVal xa_rec_nonnil_code_p(auto fc);
[[nodiscard]] AlVal xa_rec_exact_guard(auto v, auto nreq, auto opts);
[[nodiscard]] AlVal xa_rec_exact_count(auto v, auto acc, auto opts);
[[nodiscard]] AlVal xa_rec_field_of(auto fields, auto k);
[[nodiscard]] AlVal xa_rec_code_fields(auto c);
[[nodiscard]] AlVal xa_rec_codes_push_list(auto cs, auto stk);
[[nodiscard]] AlVal xa_rec_unique_name(auto base, auto used, auto i);
[[nodiscard]] AlVal xa_rec_len_occs_loop(auto stk, auto acc);
[[nodiscard]] AlVal xa_rec_list_last(auto xs);
[[nodiscard]] AlVal xa_rec_forms_use_loop(auto stk, auto n);
[[nodiscard]] AlVal xa_rec_raw_field_types_loop(auto fields, auto acc);
[[nodiscard]] AlVal xa_rec_sort_raw_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_rec_sort_raw_fields(auto fields, auto acc);
[[nodiscard]] AlVal xa_rec_alias_entry(auto hdr, auto tgt, auto acc);
[[nodiscard]] AlVal xa_rec_hdr_params(auto ps, auto acc);
[[nodiscard]] AlVal xa_rec_refine_target_loop(auto x, auto ratab, auto n);
[[nodiscard]] AlVal xa_rec_palias_p(auto e);
[[nodiscard]] AlVal xa_rec_palias_app(auto e, auto args);
[[nodiscard]] AlVal xa_rec_zip_env(auto ps, auto args, auto acc);
[[nodiscard]] AlVal xa_rec_psubst(auto x, auto env);
[[nodiscard]] AlVal xa_rec_psubst_list(auto xs, auto env, auto acc);
[[nodiscard]] AlVal xa_rec_strip_ref_core(auto typ, auto tnames, auto tpset);
[[nodiscard]] AlVal xa_rec_strip_ref_items(auto items, auto tnames, auto tpset, auto acc);
[[nodiscard]] AlVal xa_rec_refine_one(auto ftype, auto to, auto rtab, auto tnames, auto tpset, auto ctx, auto ratab, auto depth);
[[nodiscard]] AlVal xa_rec_ref_scan_loop(auto stk, auto n);
[[nodiscard]] AlVal xa_rec_ref_scan_items(auto items, auto stk);
[[nodiscard]] AlVal xa_rec_cw_fkind_nonopt(auto fc);
[[nodiscard]] AlVal xa_rec_cw_fields_loop(auto fs, auto acc);
[[nodiscard]] AlVal xa_rec_cw_lit_keys(auto args, auto acc);
[[nodiscard]] AlVal xa_rec_cw_drop_ent(auto k, auto ents, auto acc);
[[nodiscard]] AlVal xa_rec_cw_fields_memo(auto canon, auto ctx);
[[nodiscard]] AlVal xa_rec_cw_memo_fill(auto canon, auto ctx);
[[nodiscard]] AlVal xa_cwh_zip_guards(auto hs, auto gs, auto acc);
[[nodiscard]] AlVal xa_cwh_merge(auto rs, auto ps, auto oks, auto fresh, auto ks, auto hs, auto n, auto racc, auto pacc, auto oacc);
[[nodiscard]] AlVal xa_cwh_aff_bfs(auto wl, auto cs_rem, auto callers, auto dm, AlMap seen, auto acc);
[[nodiscard]] AlVal xa_cwh_iter_inc(auto defs, auto sqs, auto ir, auto cands, auto fn_sigs, auto elig, auto hyps, auto sr0, auto b0, auto round);
[[nodiscard]] AlVal xa_cwh_prune(auto names, auto hyps, auto tr, auto esc, auto changed);
[[nodiscard]] AlVal xa_cwh_keep(auto hs, auto oks, auto acc);
[[nodiscard]] AlVal xa_cwh_seeds(auto defs, auto sqs, auto elig, auto ctx, auto acc);
[[nodiscard]] AlVal xa_cwh_seed_params(auto rnames, auto gs, auto rs, auto ps, auto sq, auto loop_p, auto acc);
[[nodiscard]] AlVal xa_cwh_map_facts(auto ps, auto hs, auto acc);
[[nodiscard]] AlVal xa_cwh_wrap_plain(auto body, auto rnames, auto hs);
[[nodiscard]] AlVal xa_cwh_wrap_plain_loop(auto core, auto rnames, auto hs);
[[nodiscard]] AlVal xa_air_ptw_match_fbox_cold(auto blk);
[[nodiscard]] AlVal xa_air_ptw_kill_dsts(auto ds, auto st);
[[nodiscard]] AlVal xa_air_ptw_join_pargs(auto params, auto eargs, auto pst, auto pacc, auto first_p, auto idx);
[[nodiscard]] AlVal xa_air_ptw_add_cs(auto cs, auto acc);
[[nodiscard]] AlVal xa_air_ptw_replace_b0(auto blocks, auto i, auto nb, auto nb0, auto acc);
[[nodiscard]] AlVal xa_air_ptw_post_fns_ro(auto fns, auto ro_fns, auto acc);

/// Lowercased head name of a record type form (`"record"`, `"!record"` or the Wave-T18 borrow `"&record"`), else nil, so callers can test a raw
/// annotation without parsing it.
[[nodiscard]] AlVal xa_rec_head_name(auto typ) {
  if (al_is_pair(typ) && al_is_sym(al_head(typ)) && (!al_is_null(al_head(typ)))) {
    const auto s = al_string_downcase(al_str(al_head(typ)));
    if (al_equal(s, "record") || al_equal(s, "!record") || al_equal(s, "&record")) {
      return s;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when a raw type annotation is a `(record ...)`, `(!record ...)` or `(&record ...)` form.
[[nodiscard]] AlVal xa_rec_type_p(auto typ) {
  return (!al_is_null(xa_rec_head_name(typ)));
}

/// True when a raw type annotation is the unique (FBIP) record form `(!record ...)`.
[[nodiscard]] AlVal xa_rec_unique_p(auto typ) {
  return al_equal(xa_rec_head_name(typ), "!record");
}

/// True for every byte a record key may carry: printable, and none of the reader's delimiters, so a key always
/// survives the canonical `format-sexp` round trip unchanged.
[[nodiscard]] AlVal xa_rec_key_byte_ok_p(auto c) {
  return ((c > int64_t{32}) &&
    (c < int64_t{127}) &&
    (!(al_equal(c, int64_t{40}))) &&
    (!(al_equal(c, int64_t{41}))) &&
    (!(al_equal(c, int64_t{124}))) &&
    (!(al_equal(c, int64_t{34}))) &&
    (!(al_equal(c, int64_t{39}))) &&
    (!(al_equal(c, int64_t{59}))) &&
    (!(al_equal(c, int64_t{96}))) &&
    (!(al_equal(c, int64_t{92}))));
}

/// Scans the bytes of a key name from index `i`, failing on the first byte `xa-rec-key-byte-ok-p` rejects.
[[nodiscard]] AlVal xa_rec_key_chars_ok_p(auto s, auto i) {
  if (i >= al_len(s)) {
    return true;
  } else if (al_truthy(xa_rec_key_byte_ok_p(al_at(s, i)))) {
    return xa_rec_key_chars_ok_p(s, (i + int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Print name of a keyword symbol usable as a record key (`:host`), else nil. The reader already folded the
/// case, so the name is the exact runtime key.
[[nodiscard]] AlVal xa_rec_kw_name(auto x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    const auto s = al_str(x);
    if ((al_len(s) >= int64_t{2}) &&
      al_equal(al_at_c<0>(s), int64_t{58}) &&
      al_truthy(xa_rec_key_chars_ok_p(s, int64_t{1}))) {
      return s;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when symbol `x` is spelled `nm` (case-insensitively), used for the `&open` and `:opt` markers.
[[nodiscard]] AlVal xa_rec_sym_is_p(auto x, auto nm) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), nm));
}

/// Byte-wise lexicographic `<` on strings, the canonical field order (no string comparison builtin exists in
/// Stage-0).
[[nodiscard]] AlVal xa_rec_str_lt(auto a, auto b) {
  return xa_rec_str_lt_at(a, b, int64_t{0});
}

/// Worker of `xa-rec-str-lt` comparing from byte `i`.
[[nodiscard]] AlVal xa_rec_str_lt_at(auto a, auto b, auto i) {
  if (i >= al_len(b)) {
    return nullptr;
  } else if (i >= al_len(a)) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return nullptr;
  } else {
    return xa_rec_str_lt_at(a, b, (i + int64_t{1}));
  }
}

/// Inserts field `f` (`(key req rawT)`) into the key-sorted field list `xs`, rebuilding the prefix in `pre`.
[[nodiscard]] AlVal xa_rec_insert_field(auto f, auto xs, auto pre) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(pre, al_list(f));
  } else if (al_truthy(xa_rec_str_lt(al_head(f), al_head(al_head(xs))))) {
    return xa_rev_prepend(pre, al_cons(f, xs));
  } else {
    return xa_rec_insert_field(f, al_tail(xs), al_cons(al_head(xs), pre));
  }
}

/// Raises the malformed-field diagnostic of Section 4.8 for record field item `it`.
[[nodiscard]] AlVal xa_rec_malformed(auto it) {
  throw std::runtime_error(al_str(al_cat("Type error: malformed record field ", al_cat(al_format_sexp(it), ", expected (:key T) or (:key :opt T)"))));
}

/// Parses one field item into `(key req rawT)`, rejecting malformed shapes and non-keyword keys.
[[nodiscard]] AlVal xa_rec_parse_field(auto it) {
  if (al_is_null(al_is_pair(it)) || al_is_null(xa_proper_list_p(it))) {
    return xa_rec_malformed(it);
  } else {
    const auto n = xa_list_len(it);
    const auto k = al_head(it);
    if ((!(al_equal(n, int64_t{2}))) &&
      (!(al_equal(n, int64_t{3}) && al_truthy(xa_rec_sym_is_p(al_nth(int64_t{1}, it), ":opt"))))) {
      return xa_rec_malformed(it);
    } else if (al_is_null(xa_rec_kw_name(k))) {
      throw std::runtime_error(al_str(al_cat("Type error: record key must be a keyword symbol, got ", al_format_sexp(k))));
    } else if (al_equal(n, int64_t{2})) {
      return al_list(xa_rec_kw_name(k), true, al_nth(int64_t{1}, it));
    } else {
      return al_list(xa_rec_kw_name(k), nullptr, al_nth(int64_t{2}, it));
    }
  }
}

/// Validates the tail after `&open`: nothing, or one plain row-variable symbol, and nothing after it.
[[nodiscard]] AlVal xa_rec_parse_open_tail(auto rest) {
  if (al_is_null(rest)) {
    return nullptr;
  } else if (al_is_null(al_tail(rest)) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    (!(al_eq(al_head(rest), true))) &&
    al_is_null(xa_rec_kw_name(al_head(rest))) &&
    (al_len(al_str(al_head(rest))) > int64_t{0}) &&
    (!(al_equal(al_at_c<0>(al_str(al_head(rest))), int64_t{38}))) &&
    (!(al_equal(al_at_c<0>(al_str(al_head(rest))), int64_t{33})))) {
    return al_string_downcase(al_str(al_head(rest)));
  } else {
    throw std::runtime_error(al_str("Type error: &open must end a record type"));
  }
}

/// Adds field `f` to the key-descending field list `rfs`: one `cons` when its key follows every key so far (the
/// canonical, already sorted order every record code is printed in), else an insertion at its place.
[[nodiscard]] AlVal xa_rec_push_field(auto f, auto rfs) {
  if (al_is_null(rfs) || al_truthy(xa_rec_str_lt(al_head(al_head(rfs)), al_head(f)))) {
    return al_cons(f, rfs);
  } else {
    return al_reverse(xa_rec_insert_field(f, al_reverse(rfs), nullptr));
  }
}

/// Walks the items of a record form into sorted fields, rejecting duplicate keys and a misplaced `&open`;
/// returns `(fields open-p rowvar)`. `rfs` holds the fields in descending key order, so a canonical record code
/// parses in one pass instead of an insertion per field.
[[nodiscard]] AlVal xa_rec_parse_items(auto items, auto rfs, auto seen) {
  if (al_is_null(items)) {
    return al_list(al_reverse(rfs), nullptr, nullptr);
  } else if (al_is_null(al_is_pair(items))) {
    throw std::runtime_error(al_str("Type error: malformed record type"));
  } else if (al_truthy(xa_rec_sym_is_p(al_head(items), "&open"))) {
    return al_list(al_reverse(rfs), true, xa_rec_parse_open_tail(al_tail(items)));
  } else {
    const auto f = xa_rec_parse_field(al_head(items));
    const auto k = al_head(f);
    if (!(al_is_null(xa_sb_has_p(k, seen)))) {
      throw std::runtime_error(al_str(al_cat("Type error: duplicate record key ", k)));
    } else {
      return xa_rec_parse_items(al_tail(items), xa_rec_push_field(f, rfs), xa_avl_put(k, true, seen));
    }
  }
}

/// Parses a record type form into `(fields open-p rowvar unique-p)`; `fields` is sorted by key and each field is
/// `(key required-p raw-type)`.
[[nodiscard]] AlVal xa_rec_parse(auto typ) {
  const auto r = xa_rec_parse_items(al_tail(typ), nullptr, nullptr);
  return al_list(
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r),
    xa_rec_unique_p(typ)
  );
}

/// Field list of a parsed record.
[[nodiscard]] AlVal xa_rec_p_fields(auto pr) {
  return al_nth(int64_t{0}, pr);
}

/// Open flag of a parsed record.
[[nodiscard]] AlVal xa_rec_p_open(auto pr) {
  return al_nth(int64_t{1}, pr);
}

/// Row variable name (lowercase) of a parsed record, or nil.
[[nodiscard]] AlVal xa_rec_p_row(auto pr) {
  return al_nth(int64_t{2}, pr);
}

/// Maximum record nesting depth (Section 4.1).
[[nodiscard]] AlVal xa_rec_depth_lim() {
  return int64_t{16};
}

/// Raises the nesting-depth diagnostic once `depth` exceeds the limit.
[[nodiscard]] AlVal xa_rec_chk_depth(auto depth) {
  if (depth > xa_rec_depth_lim()) {
    throw std::runtime_error(al_str("Type error: record type nests deeper than 16 levels"));
  } else {
    return true;
  }
}

/// Key names of a field list, in order.
[[nodiscard]] AlVal xa_rec_field_keys(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_rec_field_keys(al_tail(fields), al_cons(al_head(al_head(fields)), acc));
  }
}

/// Joins key names with `", "` for diagnostics (`:host, :port`).
[[nodiscard]] AlVal xa_rec_join_keys(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_equal(acc, "")) {
    return xa_rec_join_keys(al_tail(ks), al_head(ks));
  } else {
    return xa_rec_join_keys(al_tail(ks), al_cat(acc, al_cat(", ", al_head(ks))));
  }
}

/// Lowercased symbol of `x` (nil and `t` kept), the spelling every declaration table is keyed by.
[[nodiscard]] AlVal xa_rec_low_sym(auto x) {
  if (al_is_null(x)) {
    return nullptr;
  } else if (al_eq(x, true)) {
    return true;
  } else {
    return al_sym(al_string_downcase(al_str(x)));
  }
}

/// True when a lowercase type name is a type parameter in the normalization context `tpctx`
/// (`(stbl isstypes tpset allow_alltp)`), so the canonical form erases it to `any`.
[[nodiscard]] AlVal xa_rec_tparam_p(auto low, auto tpctx) {
  return al_and(
    (!al_is_null(tpctx)),
    [&]() -> AlVal {
      return al_or(
        ((!(al_is_null(al_nth(int64_t{2}, tpctx)))) &&
          (!(al_is_null(xa_sb_has_p(low, al_nth(int64_t{2}, tpctx)))))),
        [&]() -> AlVal {
          return al_and(
            al_nth(int64_t{3}, tpctx),
            [&]() -> AlVal {
              return xa_all_tparams_type_p(low, al_nth(int64_t{0}, tpctx), al_nth(int64_t{1}, tpctx));
            }
          );
        }
      );
    }
  );
}

/// Canonical form of a type symbol: lowercased, a type parameter erased to `any`.
[[nodiscard]] AlVal xa_rec_canon_sym(auto x, auto tpctx) {
  if (al_is_null(x) || al_eq(x, true)) {
    return x;
  } else {
    const auto low = al_string_downcase(al_str(x));
    if (al_truthy(xa_rec_tparam_p(low, tpctx))) {
      return al_sym("any");
    } else {
      return al_sym(low);
    }
  }
}

/// Canonical form of any type expression: records canonicalized (sorted fields, row erased to `&open`),
/// symbols lowercased, `(struct X)` unwrapped, quoted singletons kept, other applications mapped.
[[nodiscard]] AlVal xa_rec_canon(auto typ, auto tpctx, auto depth) {
  if (al_truthy(xa_rec_type_p(typ))) {
    return xa_rec_canon_rec(typ, tpctx, (depth + int64_t{1}));
  } else if (al_is_sym(typ)) {
    return xa_rec_canon_sym(typ, tpctx);
  } else if (al_is_pair(typ) &&
    al_is_sym(al_head(typ)) &&
    al_truthy(xa_rec_sym_is_p(al_head(typ), "quote")) &&
    al_is_pair(al_tail(typ))) {
    return al_list(al_sym("quote"), xa_rec_low_sym(al_nth(int64_t{1}, typ)));
  } else if (al_is_pair(typ) &&
    al_truthy(xa_rec_sym_is_p(al_head(typ), "struct")) &&
    al_is_pair(al_tail(typ)) &&
    al_is_sym(al_nth(int64_t{1}, typ))) {
    return xa_rec_canon_sym(al_nth(int64_t{1}, typ), tpctx);
  } else if (!al_is_null(xa_vecn_parse(typ))) {
    const auto pr = xa_vecn_parse(typ);
    if (al_equal(al_nth(int64_t{0}, pr), "vec")) {
      return al_list(
        xa_rec_low_sym(al_head(typ)),
        al_head(xa_rec_canon_list(al_list(al_nth(int64_t{1}, pr)), tpctx, depth, nullptr)),
        xa_rec_low_sym_or(al_nth(int64_t{2}, pr))
      );
    } else {
      return al_list(xa_rec_low_sym(al_head(typ)), xa_rec_low_sym_or(al_nth(int64_t{2}, pr)));
    }
  } else if (al_is_pair(typ) && al_truthy(xa_proper_list_p(typ))) {
    return xa_rec_canon_list(typ, tpctx, depth, nullptr);
  } else {
    return typ;
  }
}

/// A length argument kept verbatim (lowercased when it is a symbolic length parameter, never erased: the shared
/// length guard needs its name).
[[nodiscard]] AlVal xa_rec_low_sym_or(auto x) {
  if (al_is_sym(x)) {
    return xa_rec_low_sym(x);
  } else {
    return x;
  }
}

/// Maps `xa-rec-canon` over the elements of a type application.
[[nodiscard]] AlVal xa_rec_canon_list(auto xs, auto tpctx, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_rec_canon_list(
      al_tail(xs),
      tpctx,
      depth,
      al_cons(xa_rec_canon(al_head(xs), tpctx, depth), acc)
    );
  }
}

/// Canonical field entries `(:k T)` / `(:k :opt T)` of a sorted field list.
[[nodiscard]] AlVal xa_rec_canon_fields(auto fields, auto tpctx, auto depth, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto k = al_sym(al_head(f));
    const auto ct = xa_rec_canon(al_nth(int64_t{2}, f), tpctx, depth);
    return xa_rec_canon_fields(
      al_tail(fields),
      tpctx,
      depth,
      al_cons(al_if(al_truthy(al_nth(int64_t{1}, f)), [&]() { return al_list(k, ct); }, [&]() { return al_list(k, al_sym(":opt"), ct); }), acc)
    );
  }
}

/// Canonical form of one record type at nesting `depth`: `(record <sorted fields> [&open])`, uniqueness dropped
/// (ownership is tracked separately) and the row variable erased.
[[nodiscard]] AlVal xa_rec_canon_rec(auto typ, auto tpctx, auto depth) {
  [[maybe_unused]] const auto _d = xa_rec_chk_depth(depth);
  const auto pr = xa_rec_parse(typ);
  const auto fs = xa_rec_canon_fields(xa_rec_p_fields(pr), tpctx, depth, nullptr);
  return al_cons(al_sym("record"), al_if(al_truthy(xa_rec_p_open(pr)), [&]() { return xa_append_fast(fs, al_list(al_sym("&open"))); }, [&]() { return fs; }));
}

/// Mono code `"rec:<canon>"` of a record type under normalization context `tpctx`.
[[nodiscard]] AlVal xa_rec_code(auto typ, auto tpctx) {
  return al_cat("rec:", al_format_sexp(xa_rec_canon_rec(typ, tpctx, int64_t{1})));
}

/// True for a mono code naming a record (`"rec:<canon>"`).
[[nodiscard]] AlVal xa_typ_rec_code_p(auto c) {
  return (al_is_str(c) && (al_len(c) >= int64_t{4}) && al_string_eq_at(c, int64_t{0}, "rec:"));
}

/// True for mono codes every map operation accepts: plain `"map"` and any record code (records are maps).
[[nodiscard]] AlVal xa_typ_map_like_p(auto c) {
  return al_or(al_equal(c, "map"), [&]() -> AlVal { return xa_typ_rec_code_p(c); });
}

/// Canonical text of a record code (the part after `"rec:"`).
[[nodiscard]] AlVal xa_rec_code_canon(auto c) {
  return al_sub(c, int64_t{4}, al_len(c));
}

/// True for a byte that ends a canonical token.
[[nodiscard]] AlVal xa_rec_rd_delim_p(auto c) {
  return (al_equal(c, int64_t{32}) ||
    al_equal(c, int64_t{40}) ||
    al_equal(c, int64_t{41}) ||
    al_equal(c, int64_t{10}) ||
    al_equal(c, int64_t{9}));
}

/// Index just past the token starting at `i` (a `|...|` token runs to its closing bar).
[[nodiscard]] AlVal xa_rec_rd_tok_end(auto s, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_truthy(xa_rec_rd_delim_p(al_at(s, i)))) {
    return i;
  } else {
    return xa_rec_rd_tok_end(s, (i + int64_t{1}), n);
  }
}

/// Index just past the closing `|` of a barred symbol whose opening bar is at `i - 1`.
[[nodiscard]] AlVal xa_rec_rd_bar_end(auto s, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_equal(al_at(s, i), int64_t{124})) {
    return (i + int64_t{1});
  } else {
    return xa_rec_rd_bar_end(s, (i + int64_t{1}), n);
  }
}

/// True when token text is an optionally signed decimal integer.
[[nodiscard]] AlVal xa_rec_rd_int_p(auto tk, auto i) {
  if (i >= al_len(tk)) {
    return (i > (al_equal(al_at_c<0>(tk), int64_t{45}) ? int64_t{1} : int64_t{0}));
  } else if (al_equal(i, int64_t{0}) && al_equal(al_at_c<0>(tk), int64_t{45})) {
    return xa_rec_rd_int_p(tk, int64_t{1});
  } else if ((al_at(tk, i) >= int64_t{48}) && (al_at(tk, i) <= int64_t{57})) {
    return xa_rec_rd_int_p(tk, (i + int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Datum of one canonical token: an integer, `nil`, `t`, or a symbol.
[[nodiscard]] AlVal xa_rec_rd_atom(auto tk) {
  if (al_equal(tk, "nil")) {
    return nullptr;
  } else if (al_equal(tk, "t")) {
    return true;
  } else if (al_truthy(xa_rec_rd_int_p(tk, int64_t{0}))) {
    if (al_equal(al_at_c<0>(tk), int64_t{45})) {
      return (int64_t{0} - xa_parse_uint_str(al_sub(tk, int64_t{1}, al_len(tk)), int64_t{0}, int64_t{0}));
    } else {
      return xa_parse_uint_str(tk, int64_t{0}, int64_t{0});
    }
  } else {
    return al_sym(tk);
  }
}

/// Reads the token at `i` into `(datum . next-index)`, handling `|...|` symbols.
[[nodiscard]] AlVal xa_rec_rd_token(auto s, auto i, auto n) {
  if (al_equal(al_at(s, i), int64_t{124})) {
    const auto e = xa_rec_rd_bar_end(s, (i + int64_t{1}), n);
    return al_cons(al_sym(al_sub(s, (i + int64_t{1}), (e - int64_t{1}))), e);
  } else {
    const auto e = xa_rec_rd_tok_end(s, i, n);
    return al_cons(xa_rec_rd_atom(al_sub(s, i, e)), e);
  }
}

/// Explicit-stack reader of a canonical type string printed by `format-sexp` (lists, symbols, integers and
/// `'sym` singletons): `cur` is the reversed current list and `stk` the enclosing ones.
[[nodiscard]] AlVal xa_rec_rd_loop(auto s, auto i, auto n, auto cur, auto stk) {
  if (i >= n) {
    return al_head(cur);
  } else if (al_truthy(xa_rec_rd_delim_p(al_at(s, i)))) {
    if (al_equal(al_at(s, i), int64_t{40})) {
      return xa_rec_rd_loop(s, (i + int64_t{1}), n, nullptr, al_cons(cur, stk));
    } else if (al_equal(al_at(s, i), int64_t{41})) {
      return xa_rec_rd_loop(
        s,
        (i + int64_t{1}),
        n,
        al_cons(al_reverse(cur), al_head(stk)),
        al_tail(stk)
      );
    } else {
      return xa_rec_rd_loop(s, (i + int64_t{1}), n, cur, stk);
    }
  } else if (al_equal(al_at(s, i), int64_t{39})) {
    const auto tr = xa_rec_rd_token(s, (i + int64_t{1}), n);
    return xa_rec_rd_loop(
      s,
      al_tail(tr),
      n,
      al_cons(al_list(al_sym("quote"), al_head(tr)), cur),
      stk
    );
  } else {
    const auto tr = xa_rec_rd_token(s, i, n);
    return xa_rec_rd_loop(s, al_tail(tr), n, al_cons(al_head(tr), cur), stk);
  }
}

/// Canonical record tree `(record ...)` of a record mono code.
[[nodiscard]] AlVal xa_rec_code_tree(auto c) {
  const auto s = xa_rec_code_canon(c);
  return xa_rec_rd_loop(s, int64_t{0}, al_len(s), nullptr, nullptr);
}

/// Mono code of a canonical field type: records become their own `"rec:"` code, everything else normalizes
/// through `xa-norm-type-in` without a declaration table (canonical types carry no aliases or parameters).
[[nodiscard]] AlVal xa_rec_field_code(auto ct) {
  return xa_norm_type_in(ct, nullptr, nullptr, xa_rec_len_names(al_list(ct), nullptr), nullptr);
}

/// Set of the symbolic length names a canonical type mentions (every length slot of a length-indexed vector),
/// declared for `xa-norm-type-in` so a field's `(f64-vec n)` keeps its shared-length descriptor.
[[nodiscard]] AlVal xa_rec_len_names(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_rec_len_names(al_tail(stk), acc);
  } else {
    const auto x = al_head(stk);
    const auto pr = xa_vecn_parse(x);
    const auto nm = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_vecn_len_sym_name(al_nth(int64_t{2}, pr)); });
    return xa_rec_len_names(
      xa_rev_prepend_safe(x, al_tail(stk)),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); })
    );
  }
}

/// FNV-1a 32-bit hash of string `s` from byte `i`, in pure fixnum arithmetic (no runtime hash builtin is
/// involved, so cold bootstrap is unaffected).
[[nodiscard]] AlVal xa_rec_fnv32_loop(auto s, auto i, auto h) {
  if (i >= al_len(s)) {
    return h;
  } else {
    return xa_rec_fnv32_loop(
      s,
      (i + int64_t{1}),
      (((h ^ al_at(s, i)) * int64_t{16777619}) & int64_t{4294967295LL})
    );
  }
}

/// FNV-1a 32 of `s`.
[[nodiscard]] AlVal xa_rec_fnv32(auto s) {
  return xa_rec_fnv32_loop(s, int64_t{0}, int64_t{2166136261LL});
}

/// Lowercase hex digit of nibble `d`.
[[nodiscard]] AlVal xa_rec_hex_digit(auto d) {
  if (d < int64_t{10}) {
    return al_str(d);
  } else {
    return al_sub("abcdef", (d - int64_t{10}), (d - int64_t{9}));
  }
}

/// Eight lowercase hex digits of a 32-bit value.
[[nodiscard]] AlVal xa_rec_hex8(auto h, auto i, auto acc) {
  if (i >= int64_t{8}) {
    return acc;
  } else {
    return xa_rec_hex8(
      al_shr(h, int64_t{4}),
      (i + int64_t{1}),
      al_cat(xa_rec_hex_digit((h & int64_t{15})), acc)
    );
  }
}

/// Default unit-local predicate name `__xa_recg_<8 hex FNV-1a of canon>` of a record code.
[[nodiscard]] AlVal xa_rec_default_pred_name(auto c) {
  return al_cat("__xa_recg_", xa_rec_hex8(xa_rec_fnv32(xa_rec_code_canon(c)), int64_t{0}, ""));
}

/// Predicate name of record code `c` in this unit: the collision-resolved name `xa-rec-cmod-add-preds` recorded in
/// the struct-type table, else the default name.
[[nodiscard]] AlVal xa_rec_pred_name(auto c, auto cmod) {
  const auto tt = al_if(al_is_null(cmod), [&]() { return nullptr; }, [&]() { return xa_cmod_typtbl(cmod); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto hit = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?recg:", c), st); });
  if (al_is_str(hit)) {
    return hit;
  } else {
    return xa_rec_default_pred_name(c);
  }
}

/// Guard of one field value bound to `__air_rv`, or nil when the field type carries no runtime check. Mode
/// `'inline` (lambda guards, built before module lowering) expands nested records inline; mode `'cmod` calls the
/// unit's predicates for nested records.
[[nodiscard]] AlVal xa_rec_field_guard(auto fc, auto mode, auto ctx) {
  if (al_equal(fc, int64_t{0}) || al_is_null(fc) || al_equal(fc, "bool")) {
    return nullptr;
  } else if (al_eq(mode, al_sym("inline"))) {
    return xa_inline_type_guard_core(al_sym("__air_rv"), fc, ctx);
  } else {
    return al_or(
      xa_air_l_cmod_struct_guard_expr(al_sym("__air_rv"), fc, ctx),
      [&]() -> AlVal {
        return xa_air_l_cmod_member_guard_expr(al_sym("__air_rv"), fc, ctx);
      }
    );
  }
}

/// `(let ((__air_rv (__xa_b_map-get v 'k))) g)`: reads field `k` once for its value guard.
[[nodiscard]] AlVal xa_rec_field_read(auto v, auto qk, auto g) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("__air_rv"), al_list(al_sym("__xa_b_map-get"), v, qk))),
    g
  );
}

/// Builds the conjuncts of a record guard over `v` for the sorted canonical fields, then the closed-record
/// exactness test; `nreq` counts required keys and `opts` collects optional quoted keys.
[[nodiscard]] AlVal xa_rec_guard_fields(auto fields, auto v, auto mode, auto ctx, auto acc, auto nreq, auto opts, auto open_p) {
  if (al_is_null(fields)) {
    return al_reverse(al_if(al_truthy(open_p), [&]() { return acc; }, [&]() { return al_cons(xa_rec_exact_guard(v, nreq, opts), acc); }));
  } else {
    const auto f = al_head(fields);
    const auto qk = al_list(al_sym("quote"), al_sym(al_head(f)));
    const auto req = al_nth(int64_t{1}, f);
    const auto fc = xa_rec_field_code(al_nth(int64_t{2}, f));
    const auto g = xa_rec_field_guard(fc, mode, ctx);
    if (al_truthy(req)) {
      return xa_rec_guard_fields(
        al_tail(fields),
        v,
        mode,
        ctx,
        [&]() -> AlVal {
          if (al_is_null(g)) {
            return al_cons(al_list(al_sym("__xa_b_map-has"), v, qk), acc);
          } else if (al_truthy(xa_rec_nonnil_code_p(fc))) {
            return al_cons(xa_rec_field_read(v, qk, g), acc);
          } else {
            return al_cons(xa_rec_field_read(v, qk, g), al_cons(al_list(al_sym("__xa_b_map-has"), v, qk), acc));
          }
        }(),
        (nreq + int64_t{1}),
        opts,
        open_p
      );
    } else {
      return xa_rec_guard_fields(
        al_tail(fields),
        v,
        mode,
        ctx,
        [&]() -> AlVal {
          if (al_is_null(g)) {
            return acc;
          } else {
            return al_cons(al_list(
              al_sym("if"),
              al_list(al_sym("__xa_b_map-has"), v, qk),
              xa_rec_field_read(v, qk, g),
              true
            ), acc);
          }
        }(),
        nreq,
        al_cons(qk, opts),
        open_p
      );
    }
  }
}

/// True for a field type code whose runtime guard rejects `nil` (so a missing key, which `map-get` reads as `nil`, fails
/// it): the non-nullable primitive kinds, records, and the plain-vector shapes (structs, tuples, `pvec`, length-indexed
/// vectors), each of whose checks starts with a kind test `nil` never passes. `sym`, `list`, `bool`, `any`, symbol
/// literals, `opt:` codes and unions may accept `nil` and keep their separate `map-has` presence test.
[[nodiscard]] AlVal xa_rec_nonnil_code_p(auto fc) {
  if (al_equal(fc, int64_t{1})) {
    return true;
  } else if (!al_is_str(fc)) {
    return nullptr;
  } else if (al_truthy(xa_typ_rec_code_p(fc))) {
    return true;
  } else if (((al_len(fc) >= int64_t{7}) && al_string_eq_at(fc, int64_t{0}, "struct:")) ||
    ((al_len(fc) >= int64_t{4}) && al_string_eq_at(fc, int64_t{0}, "tup:")) ||
    al_equal(fc, "pvec")) {
    return true;
  } else if (!al_is_null(xa_air_l_vn_spec(fc))) {
    return true;
  } else {
    return xa_air_l_cmod_in_str_list_p(
      fc,
      al_list(
        "i64",
        "int",
        "integer",
        "num",
        "number",
        "f64",
        "str",
        "pair",
        "fn",
        "vec",
        "map",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid",
        "future",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
      )
    );
  }
}

/// Exactness conjunct of a closed record: the map holds exactly the required keys plus the present optional ones.
[[nodiscard]] AlVal xa_rec_exact_guard(auto v, auto nreq, auto opts) {
  return al_list(
    al_sym("__xa_b_fx="),
    al_list(al_sym("__xa_b_map-len"), v),
    xa_rec_exact_count(v, nreq, opts)
  );
}

/// Expected `map-len` expression: `nreq` plus one for every present optional key.
[[nodiscard]] AlVal xa_rec_exact_count(auto v, auto acc, auto opts) {
  if (al_is_null(opts)) {
    return acc;
  } else {
    return xa_rec_exact_count(
      v,
      al_list(
        al_sym("__xa_b_fx+"),
        acc,
        al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_map-has"), v, al_head(opts)),
          int64_t{1},
          int64_t{0}
        )
      ),
      al_tail(opts)
    );
  }
}

/// Mono-pass type of `(get r ':k)` on a record-coded `r`: the field's code when it is a required singleton symbol
/// or closed symbol union (what Wave-T12 exhaustive `case` reads), else `0`. Other field codes are not trusted
/// here, since `-O2` reads mono types and an unguarded binder could hold an unvalidated map under
/// `--no-typecheck`; symbol types enable no unchecked operation.
[[nodiscard]] AlVal xa_rec_mono_get(auto c, auto k) {
  if (al_is_null(xa_typ_rec_code_p(c))) {
    return int64_t{0};
  } else {
    const auto f = xa_rec_field_of(xa_rec_code_fields(c), k);
    if (al_is_null(f) || al_is_null(al_nth(int64_t{1}, f))) {
      return int64_t{0};
    } else {
      const auto fc = xa_rec_field_code(al_nth(int64_t{2}, f));
      if (al_is_null(xa_sym_members_mono(fc))) {
        return int64_t{0};
      } else {
        return fc;
      }
    }
  }
}

/// Field of key `k` in a parsed field list, or nil.
[[nodiscard]] AlVal xa_rec_field_of(auto fields, auto k) {
  if (al_is_null(fields)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(fields)), k)) {
    return al_head(fields);
  } else {
    return xa_rec_field_of(al_tail(fields), k);
  }
}

/// Parsed record `(fields open-p rowvar unique-p)` of a record code: one canonical read and one in-order field pass
/// (xa-rec-push-field), shared by the field, open-flag and guard readers below.
[[nodiscard]] AlVal xa_rec_code_parse(auto c) {
  return xa_rec_parse(xa_rec_code_tree(c));
}

/// Parsed field list `((key req canonT) ...)` of a record code (already sorted canonically).
[[nodiscard]] AlVal xa_rec_code_fields(auto c) {
  return xa_rec_p_fields(xa_rec_code_parse(c));
}

/// Open flag of a record code.
[[nodiscard]] AlVal xa_rec_code_open_p(auto c) {
  return xa_rec_p_open(xa_rec_code_parse(c));
}

/// Runtime guard AST of record code `c` over variable `v` (Section 4.6): `mapp`, each required key present with
/// a valid value, each present optional key valid, and exactness for closed records. Only shadow-proof
/// `__xa_b_*` aliases and the reserved `__air_rv` temporary are referenced.
[[nodiscard]] AlVal xa_rec_guard_ast(auto v, auto c, auto mode, auto ctx) {
  const auto pr = xa_rec_code_parse(c);
  return al_cons(al_sym("and"), al_cons(al_list(al_sym("__xa_b_mapp"), v), xa_rec_guard_fields(
    xa_rec_p_fields(pr),
    v,
    mode,
    ctx,
    nullptr,
    int64_t{0},
    nullptr,
    xa_rec_p_open(pr)
  )));
}

/// Parameter or field guard of record code `c` in a lowered unit: one call to the unit's predicate.
[[nodiscard]] AlVal xa_rec_pred_call(auto v, auto c, auto cmod) {
  return al_list(al_sym(xa_rec_pred_name(c, cmod)), v);
}

/// Pushes every record code reachable inside a mono code (`"rec:"`, `"opt:rec:"`, unions, nullable descriptors)
/// onto worklist `stk`.
[[nodiscard]] AlVal xa_rec_codes_push(auto c, auto stk) {
  if (al_truthy(xa_typ_rec_code_p(c))) {
    return al_cons(c, stk);
  } else if (al_is_str(c) && (al_len(c) >= int64_t{8}) && al_string_eq_at(c, int64_t{0}, "opt:rec:")) {
    return al_cons(al_sub(c, int64_t{4}, al_len(c)), stk);
  } else if (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf")))) {
    if (al_truthy(xa_proper_list_p(al_tail(c)))) {
      return xa_rec_codes_push_list(al_tail(c), stk);
    } else {
      return stk;
    }
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
    const auto d = al_tail(c);
    if (al_is_pair(d) && al_is_null(al_tail(d)) && (!al_is_sym(al_head(d)))) {
      return xa_rec_codes_push(al_head(d), stk);
    } else {
      return xa_rec_codes_push(d, stk);
    }
  } else {
    return stk;
  }
}

/// `xa-rec-codes-push` over a list of mono codes.
[[nodiscard]] AlVal xa_rec_codes_push_list(auto cs, auto stk) {
  if (al_is_null(cs)) {
    return stk;
  } else {
    return xa_rec_codes_push_list(al_tail(cs), xa_rec_codes_push(al_head(cs), stk));
  }
}

/// Pushes the record codes of every field type of record code `c`.
[[nodiscard]] AlVal xa_rec_codes_push_fields(auto fields, auto stk) {
  if (al_is_null(fields)) {
    return stk;
  } else {
    return xa_rec_codes_push_fields(
      al_tail(fields),
      xa_rec_codes_push(xa_rec_field_code(al_nth(int64_t{2}, al_head(fields))), stk)
    );
  }
}

/// Closes a worklist of record codes under nested field records, returning the distinct codes in a set.
[[nodiscard]] AlVal xa_rec_codes_close(auto stk, auto seen) {
  if (al_is_null(stk)) {
    return seen;
  } else if (!(al_is_null(xa_sb_has_p(al_head(stk), seen)))) {
    return xa_rec_codes_close(al_tail(stk), seen);
  } else {
    return xa_rec_codes_close(
      xa_rec_codes_push_fields(xa_rec_code_fields(al_head(stk)), al_tail(stk)),
      xa_avl_put(al_head(stk), true, seen)
    );
  }
}

/// Pushes the record codes of every signature `(ptypes . rtype)` of the named functions.
[[nodiscard]] AlVal xa_rec_sig_codes(auto names, auto ft, auto stk) {
  if (al_is_null(names)) {
    return stk;
  } else {
    const auto hit = xa_sb_get_val(al_head(names), ft);
    return xa_rec_sig_codes(
      al_tail(names),
      ft,
      [&]() -> AlVal {
        if (al_is_pair(hit)) {
          return xa_rec_codes_push(
            al_tail(hit),
            al_if(al_truthy(xa_proper_list_p(al_head(hit))), [&]() { return xa_rec_codes_push_list(al_head(hit), stk); }, [&]() { return stk; })
          );
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Inserts string `s` into sorted list `xs`.
[[nodiscard]] AlVal xa_rec_insert_str(auto s, auto xs, auto pre) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(pre, al_list(s));
  } else if (al_truthy(xa_rec_str_lt(s, al_head(xs)))) {
    return xa_rev_prepend(pre, al_cons(s, xs));
  } else {
    return xa_rec_insert_str(s, al_tail(xs), al_cons(al_head(xs), pre));
  }
}

/// Sorts a list of strings.
[[nodiscard]] AlVal xa_rec_sort_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_rec_sort_strs(al_tail(xs), xa_rec_insert_str(al_head(xs), acc, nullptr));
  }
}

/// Assigns unit-local predicate names to sorted codes: the default FNV name, with a `_2`, `_3` ... suffix when an
/// earlier code (in sorted order) already took it. Returns `(name-table . names-in-order)`.
[[nodiscard]] AlVal xa_rec_assign_names(auto codes, auto used, auto st, auto acc) {
  if (al_is_null(codes)) {
    return al_cons(st, al_reverse(acc));
  } else {
    const auto base = xa_rec_default_pred_name(al_head(codes));
    const auto nm = xa_rec_unique_name(base, used, int64_t{2});
    return xa_rec_assign_names(
      al_tail(codes),
      xa_avl_put(nm, true, used),
      xa_sb_put(al_cat(" ?recg:", al_head(codes)), nm, st),
      al_cons(nm, acc)
    );
  }
}

/// First of `base`, `base_2`, `base_3` ... not yet in `used`.
[[nodiscard]] AlVal xa_rec_unique_name(auto base, auto used, auto i) {
  const auto nm = al_if(al_equal(i, int64_t{2}), [&]() { return base; }, [&]() { return al_cat(base, al_cat("_", al_str((i - int64_t{1})))); });
  if (al_is_null(xa_sb_has_p(nm, used))) {
    return nm;
  } else {
    return xa_rec_unique_name(base, used, (i + int64_t{1}));
  }
}

/// Builds the predicate function records `(id arity (v) (guard))` of the codes, keyed by name into `funs`.
[[nodiscard]] AlVal xa_rec_pred_frecs(auto codes, auto names, auto cmod, auto funs, auto locs) {
  if (al_is_null(codes)) {
    return al_cons(funs, locs);
  } else {
    const auto frec = al_list(
      int64_t{0},
      int64_t{1},
      al_list(al_sym("v")),
      al_list(xa_rec_guard_ast(al_sym("v"), al_head(codes), al_sym("cmod"), cmod))
    );
    return xa_rec_pred_frecs(
      al_tail(codes),
      al_tail(names),
      cmod,
      xa_sb_put(al_head(names), frec, funs),
      xa_sb_put(al_head(names), true, locs)
    );
  }
}

/// Adds one pure, unit-local predicate definition `__xa_recg_<h>` per distinct record code reachable from the
/// unit's function signatures (struct constructors included), so record parameter, return and nested field
/// guards are single calls. Predicates take one untyped parameter, carry no capability and are never exported.
[[nodiscard]] AlVal xa_rec_cmod_add_preds(auto cmod) {
  const auto tt = xa_cmod_typtbl(cmod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto names = xa_cmod_xcmfunord(cmod);
  const auto stk = al_if(al_is_null(ft), [&]() { return nullptr; }, [&]() { return xa_rec_sig_codes(names, ft, nullptr); });
  if (al_is_null(stk)) {
    return cmod;
  } else {
    const auto set = xa_rec_codes_close(stk, nullptr);
    const auto codes = xa_rec_sort_strs(al_map_keys(set), nullptr);
    const auto st0 = al_if(al_is_null(tt), [&]() { return AlMap{}; }, [&]() { return al_head(al_tail(tt)); });
    const auto an = xa_rec_assign_names(
      codes,
      nullptr,
      al_if(al_is_null(st0), [&]() { return AlMap{}; }, [&]() { return st0; }),
      nullptr
    );
    const auto cmod1 = xa_cmod_set_typtbl(cmod, al_list(ft, al_head(an)));
    const auto fr = xa_rec_pred_frecs(
      codes,
      al_tail(an),
      cmod1,
      xa_cmod_xcmfuns(cmod1),
      xa_cmod_xcmlocals(cmod1)
    );
    const auto v = al_tail(al_tail(al_tail(cmod1)));
    return xa_cmod_with_v(
      cmod1,
      al_put(al_put(al_put(v, int64_t{0}, al_head(fr)), int64_t{1}, xa_append_fast(names, al_tail(an))), int64_t{15}, al_tail(fr))
    );
  }
}

/// Symbolic-length occurrences `(expr name nullable)` of the fields of record code `pt` read from `base` (Wave-T12
/// shared lengths across parameters and record fields). Nested records are walked with an explicit worklist; a
/// field below an optional key or a nullable record is read nil-tolerantly and is itself nullable.
[[nodiscard]] AlVal xa_rec_len_occs(auto base, auto pt) {
  if (al_truthy(xa_typ_rec_code_p(pt))) {
    return xa_rec_len_occs_loop(al_list(al_list(xa_rec_code_fields(pt), base, nullptr)), nullptr);
  } else if (al_is_str(pt) && (al_len(pt) >= int64_t{8}) && al_string_eq_at(pt, int64_t{0}, "opt:rec:")) {
    return xa_rec_len_occs_loop(
      al_list(al_list(xa_rec_code_fields(al_sub(pt, int64_t{4}, al_len(pt))), base, true)),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Worker of `xa-rec-len-occs` over `(fields base ancestor-optional)` items.
[[nodiscard]] AlVal xa_rec_len_occs_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_null(al_nth(int64_t{0}, al_head(stk)))) {
    return xa_rec_len_occs_loop(al_tail(stk), acc);
  } else {
    const auto it = al_head(stk);
    const auto f = al_head(al_nth(int64_t{0}, it));
    const auto base = al_nth(int64_t{1}, it);
    const auto anc = al_nth(int64_t{2}, it);
    const auto qk = al_list(al_sym("quote"), al_sym(al_head(f)));
    const auto rd = [&]() -> AlVal {
      if (al_truthy(anc)) {
        return al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_null"), base),
          nullptr,
          al_list(al_sym("__xa_b_map-get"), base, qk)
        );
      } else {
        return al_list(al_sym("__xa_b_map-get"), base, qk);
      }
    }();
    const auto fc = xa_rec_field_code(al_nth(int64_t{2}, f));
    const auto opt = al_or(
      anc,
      [&]() -> AlVal {
        return al_or(
          al_is_null(al_nth(int64_t{1}, f)),
          [&]() -> AlVal {
            return (al_is_str(fc) && (al_len(fc) >= int64_t{4}) && al_string_eq_at(fc, int64_t{0}, "opt:"));
          }
        );
      }
    );
    const auto rest = al_cons(al_list(al_tail(al_nth(int64_t{0}, it)), base, anc), al_tail(stk));
    const auto nm = xa_vecn_ptype_sym(fc);
    if (!al_is_null(nm)) {
      return xa_rec_len_occs_loop(rest, al_cons(al_list(rd, nm, opt), acc));
    } else if (al_truthy(xa_typ_rec_code_p(fc))) {
      return xa_rec_len_occs_loop(al_cons(al_list(xa_rec_code_fields(fc), rd, opt), rest), acc);
    } else if (al_is_str(fc) && (al_len(fc) >= int64_t{8}) && al_string_eq_at(fc, int64_t{0}, "opt:rec:")) {
      return xa_rec_len_occs_loop(
        al_cons(al_list(xa_rec_code_fields(al_sub(fc, int64_t{4}, al_len(fc))), rd, true), rest),
        acc
      );
    } else {
      return xa_rec_len_occs_loop(rest, acc);
    }
  }
}

/// Pushes a record form's items onto the vecn role-scan worklist: field types as value types, the row variable after
/// `&open` tagged `'row`, so one signature cannot use a header name both as a row variable and as a type.
[[nodiscard]] AlVal xa_rec_roles_push(auto items, auto rem) {
  if (al_is_null(al_is_pair(items))) {
    return rem;
  } else if (al_is_sym(al_head(items)) &&
    (!al_is_null(al_head(items))) &&
    al_equal(al_string_downcase(al_str(al_head(items))), "&open")) {
    if (al_is_pair(al_tail(items)) && al_is_sym(al_head(al_tail(items)))) {
      return al_cons(al_cons(al_head(al_tail(items)), al_sym("row")), rem);
    } else {
      return rem;
    }
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    al_is_pair(al_tail(al_head(items)))) {
    return xa_rec_roles_push(
      al_tail(items),
      al_cons(al_cons(xa_rec_list_last(al_head(items)), nullptr), rem)
    );
  } else {
    return xa_rec_roles_push(al_tail(items), rem);
  }
}

/// Last element of a non-empty proper list.
[[nodiscard]] AlVal xa_rec_list_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_rec_list_last(al_tail(xs));
  }
}

/// Raises when a header name is used both as a row variable (`" row:<n>"` entries of the role scan) and as a value
/// type or a vector length in one signature.
[[nodiscard]] AlVal xa_rec_chk_row_roles(auto keys, auto lens, auto vals, auto fname) {
  if (al_is_null(keys)) {
    return true;
  } else if ((al_len(al_head(keys)) >= int64_t{5}) &&
    al_string_eq_at(al_head(keys), int64_t{0}, " row:")) {
    const auto nm = al_sub(al_head(keys), int64_t{5}, al_len(al_head(keys)));
    if (al_truthy(xa_sb_has_p(nm, vals)) || al_truthy(xa_sb_has_p(nm, lens))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_str(fname), al_cat(": ", al_cat(nm, " cannot be both a row variable and a type"))))));
    } else {
      return xa_rec_chk_row_roles(al_tail(keys), lens, vals, fname);
    }
  } else {
    return xa_rec_chk_row_roles(al_tail(keys), lens, vals, fname);
  }
}

/// Bounded scan for a `record` / `!record` head anywhere in the forms, the fast-path gate of the record hooks
/// (like `xa-ta-has-alias-p` for aliases); past the node budget it answers t, which only costs speed.
[[nodiscard]] AlVal xa_rec_forms_use_p(auto forms) {
  return xa_rec_forms_use_loop(al_list(forms), int64_t{0});
}

/// Worker of `xa-rec-forms-use-p`.
[[nodiscard]] AlVal xa_rec_forms_use_loop(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > int64_t{2000000}) {
    return true;
  } else {
    const auto x = al_head(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      if (al_truthy(xa_str_in(al_string_downcase(al_str(x)), "record", "!record", "&record"))) {
        return true;
      } else {
        return xa_rec_forms_use_loop(al_tail(stk), (n + int64_t{1}));
      }
    } else if (al_is_pair(x)) {
      return xa_rec_forms_use_loop(
        al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))),
        (n + int64_t{1})
      );
    } else {
      return xa_rec_forms_use_loop(al_tail(stk), (n + int64_t{1}));
    }
  }
}

/// True for a quoted keyword literal `':k`, the only key spelling record literal inference accepts.
[[nodiscard]] AlVal xa_rec_kw_lit_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        xa_rec_sym_is_p(al_head(x), "quote"),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(x)) &&
            al_is_null(al_tail(al_tail(x))) &&
            (!(al_is_null(xa_rec_kw_name(al_nth(int64_t{1}, x))))));
        }
      );
    }
  );
}

/// True for an expanded keyword-key map literal step `(map-put m ':k v)` (the reader expands `(map ':k v ...)` into
/// a `map-put` chain), so the pre-scans route the unit through the generic checker that infers literal records.
[[nodiscard]] AlVal xa_rec_kw_put_p(auto hn, auto args) {
  return al_and(
    al_equal(hn, "map-put"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(args)),
            [&]() -> AlVal {
              return xa_rec_kw_lit_p(al_nth(int64_t{1}, args));
            }
          );
        }
      );
    }
  );
}

/// Rejects a declared type name that starts with a space: `|...|` symbols can spell one, and names starting with
/// `" rec"` are reserved for the checker's record encoding.
[[nodiscard]] AlVal xa_rec_chk_decl_name(auto nm) {
  if (al_is_str(nm) && (al_len(nm) > int64_t{0}) && al_equal(al_at_c<0>(nm), int64_t{32})) {
    throw std::runtime_error(al_str(al_cat("Type error: type name |", al_cat(nm, "| is reserved: names may not start with a space"))));
  } else {
    return true;
  }
}

/// Raw field types of a record form, in canonical order (used by the surface walkers).
[[nodiscard]] AlVal xa_rec_raw_field_types(auto typ) {
  return xa_rec_raw_field_types_loop(xa_rec_p_fields(xa_rec_parse(typ)), nullptr);
}

/// Worker of `xa-rec-raw-field-types`.
[[nodiscard]] AlVal xa_rec_raw_field_types_loop(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_rec_raw_field_types_loop(
      al_tail(fields),
      al_cons(al_nth(int64_t{2}, al_head(fields)), acc)
    );
  }
}

/// Interface spelling of a raw type: every record form inside it gets its fields sorted by key (row variable and
/// field spellings kept), so reordering a record's fields in the source leaves the export interface text unchanged.
[[nodiscard]] AlVal xa_rec_sort_raw(auto typ) {
  if (al_truthy(xa_rec_type_p(typ))) {
    const auto pr = xa_rec_parse(typ);
    return al_cons(al_head(typ), xa_append_fast(
      xa_rec_sort_raw_fields(xa_rec_p_fields(pr), nullptr),
      [&]() -> AlVal {
        if (!al_is_null(xa_rec_p_row(pr))) {
          return al_list(al_sym("&open"), al_sym(xa_rec_p_row(pr)));
        } else if (al_truthy(xa_rec_p_open(pr))) {
          return al_list(al_sym("&open"));
        } else {
          return nullptr;
        }
      }()
    ));
  } else if (al_is_pair(typ) &&
    al_truthy(xa_proper_list_p(typ)) &&
    (!(al_truthy(xa_rec_sym_is_p(al_head(typ), "quote"))))) {
    return xa_rec_sort_raw_list(typ, nullptr);
  } else {
    return typ;
  }
}

/// Maps `xa-rec-sort-raw` over a type application.
[[nodiscard]] AlVal xa_rec_sort_raw_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_rec_sort_raw_list(al_tail(xs), al_cons(xa_rec_sort_raw(al_head(xs)), acc));
  }
}

/// Sorted raw field entries of a parsed record.
[[nodiscard]] AlVal xa_rec_sort_raw_fields(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto k = al_sym(al_head(f));
    const auto rt = xa_rec_sort_raw(al_nth(int64_t{2}, f));
    return xa_rec_sort_raw_fields(
      al_tail(fields),
      al_cons(al_if(al_truthy(al_nth(int64_t{1}, f)), [&]() { return al_list(k, rt); }, [&]() { return al_list(k, al_sym(":opt"), rt); }), acc)
    );
  }
}

/// Interface parameter list with record types in sorted spelling (`xa-rec-sort-raw`); markers kept verbatim.
[[nodiscard]] AlVal xa_rec_sort_raw_params(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_rev_prepend(acc, ps);
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return xa_rec_sort_raw_params(
      al_tail(ps),
      al_cons(al_cons(al_head(al_head(ps)), al_cons(xa_rec_sort_raw(al_nth(int64_t{1}, al_head(ps))), al_tail(al_tail(al_head(ps))))), acc)
    );
  } else {
    return xa_rec_sort_raw_params(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Collects the unit's record-valued aliases `(type Name (record ...))` (and plain aliases of them) into a table
/// name -> record form, so the refinement desugar can read a parameter typed `Config` as its record. A
/// parameterized alias `(type (Cfg a) T)` records `(" ?palias" params T)`, instantiated at each `(Cfg X)` use.
[[nodiscard]] AlVal xa_rec_collect_aliases(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type") &&
      al_truthy(xa_proper_list_p(f)) &&
      al_equal(xa_list_len(f), int64_t{3})) {
      return xa_rec_collect_aliases(
        al_tail(forms),
        xa_rec_alias_entry(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f), acc)
      );
    } else {
      return xa_rec_collect_aliases(al_tail(forms), acc);
    }
  }
}

/// Adds one `type` declaration (header `hdr`, target `tgt`) to the record alias table when it can denote a
/// record: a plain alias of a record form or a name, or a parameterized alias of a record form, name or application.
[[nodiscard]] AlVal xa_rec_alias_entry(auto hdr, auto tgt, auto acc) {
  if (al_is_sym(hdr) &&
    (!al_is_null(hdr)) &&
    (al_truthy(xa_rec_type_p(tgt)) || (al_is_sym(tgt) && (!al_is_null(tgt))))) {
    return xa_avl_put(al_string_downcase(al_str(hdr)), tgt, acc);
  } else if (al_is_pair(hdr) &&
    al_truthy(xa_proper_list_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    al_is_pair(al_tail(hdr)) &&
    (al_truthy(xa_rec_type_p(tgt)) ||
      (al_is_sym(tgt) && (!al_is_null(tgt))) ||
      (al_is_pair(tgt) && al_truthy(xa_proper_list_p(tgt))))) {
    return xa_avl_put(
      al_string_downcase(al_str(al_head(hdr))),
      al_list(" ?palias", xa_rec_hdr_params(al_tail(hdr), nullptr), tgt),
      acc
    );
  } else {
    return acc;
  }
}

/// Lowercased parameter names of a parameterized alias header (a constrained `(a Trait)` parameter by its name).
[[nodiscard]] AlVal xa_rec_hdr_params(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ps)) && al_is_sym(al_head(al_head(ps)))) {
    return xa_rec_hdr_params(
      al_tail(ps),
      al_cons(al_string_downcase(al_str(al_head(al_head(ps)))), acc)
    );
  } else if (al_is_sym(al_head(ps))) {
    return xa_rec_hdr_params(al_tail(ps), al_cons(al_string_downcase(al_str(al_head(ps))), acc));
  } else {
    return xa_rec_hdr_params(al_tail(ps), al_cons("", acc));
  }
}

/// Record form a raw annotation denotes for refinement purposes: the form itself, or the target of a
/// record-valued alias; nil otherwise.
[[nodiscard]] AlVal xa_rec_refine_target(auto rawt, auto ratab) {
  return xa_rec_refine_target_loop(rawt, ratab, int64_t{0});
}

/// Follows plain alias chains (`(type Cfg2 Cfg1)`) and parameterized alias applications (`(Cfg str)`, its
/// parameters substituted) up to 16 hops to the record form they name, else nil.
[[nodiscard]] AlVal xa_rec_refine_target_loop(auto x, auto ratab, auto n) {
  if (al_truthy(xa_rec_type_p(x))) {
    return x;
  } else if (al_is_null(ratab) || (n >= int64_t{16})) {
    return nullptr;
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    const auto e = xa_sb_get_val(al_string_downcase(al_str(x)), ratab);
    if (al_truthy(xa_rec_palias_p(e))) {
      return nullptr;
    } else {
      return xa_rec_refine_target_loop(e, ratab, (n + int64_t{1}));
    }
  } else if (al_is_pair(x) &&
    al_truthy(xa_proper_list_p(x)) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x)))) {
    return xa_rec_refine_target_loop(
      xa_rec_palias_app(
        xa_sb_get_val(al_string_downcase(al_str(al_head(x))), ratab),
        al_tail(x)
      ),
      ratab,
      (n + int64_t{1})
    );
  } else {
    return nullptr;
  }
}

/// True for a parameterized alias entry of the record alias table.
[[nodiscard]] AlVal xa_rec_palias_p(auto e) {
  return (al_is_pair(e) && al_equal(al_head(e), " ?palias"));
}

/// Body of parameterized alias entry `e` instantiated with type arguments `args`, or nil when `e` is no such
/// entry or the arity differs.
[[nodiscard]] AlVal xa_rec_palias_app(auto e, auto args) {
  if (al_truthy(xa_rec_palias_p(e)) &&
    al_equal(xa_list_len(al_nth(int64_t{1}, e)), xa_list_len(args))) {
    return xa_rec_psubst(
      al_nth(int64_t{2}, e),
      xa_rec_zip_env(al_nth(int64_t{1}, e), args, nullptr)
    );
  } else {
    return nullptr;
  }
}

/// Lookup table parameter name -> type argument.
[[nodiscard]] AlVal xa_rec_zip_env(auto ps, auto args, auto acc) {
  if (al_is_null(ps) || al_is_null(args)) {
    return acc;
  } else {
    return xa_rec_zip_env(al_tail(ps), al_tail(args), xa_avl_put(al_head(ps), al_head(args), acc));
  }
}

/// Raw type `x` with every parameter symbol bound in `env` replaced by its argument (a row name after `&open`
/// stays verbatim, so the record form always parses).
[[nodiscard]] AlVal xa_rec_psubst(auto x, auto env) {
  if (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!(al_eq(x, true))) &&
    (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(x)), env))))) {
    return xa_sb_get_val(al_string_downcase(al_str(x)), env);
  } else if (al_is_pair(x) && al_truthy(xa_proper_list_p(x))) {
    return xa_rec_psubst_list(x, env, nullptr);
  } else {
    return x;
  }
}

/// Maps `xa-rec-psubst` over the elements of a raw type application.
[[nodiscard]] AlVal xa_rec_psubst_list(auto xs, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_rec_sym_is_p(al_head(xs), "&open"))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_rec_psubst_list(al_tail(xs), env, al_cons(xa_rec_psubst(al_head(xs), env), acc));
  }
}

/// Base spelling of a raw type for the record refinement lowering: an inline refinement `(i64 p (> p 0))` on a
/// record field (at any record depth, also under `(? ...)`) is replaced by its base, its predicate going to the
/// synthesized contract; every other type is kept verbatim.
[[nodiscard]] AlVal xa_rec_strip_ref(auto typ, auto tnames, auto tpset) {
  const auto uw = xa_ref_unwrap_opt(typ, int64_t{0});
  if (al_equal(al_tail(uw), int64_t{0})) {
    return xa_rec_strip_ref_core(typ, tnames, tpset);
  } else {
    return xa_ref_rewrap_opt(xa_rec_strip_ref_core(al_head(uw), tnames, tpset), al_tail(uw));
  }
}

/// `xa-rec-strip-ref` of a type with its `(? ...)` wrappers already peeled.
[[nodiscard]] AlVal xa_rec_strip_ref_core(auto typ, auto tnames, auto tpset) {
  if (al_truthy(xa_rec_type_p(typ))) {
    return al_cons(al_head(typ), xa_rec_strip_ref_items(al_tail(typ), tnames, tpset, nullptr));
  } else if (!(al_is_null(xa_ref_ctr_parts(typ, tnames)))) {
    return xa_ref_ctr_strip(typ, tnames, tpset);
  } else if (al_equal(xa_ref_spec_kind(typ, tnames, tpset), int64_t{2})) {
    return al_head(typ);
  } else {
    return typ;
  }
}

/// Strips the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
[[nodiscard]] AlVal xa_rec_strip_ref_items(auto items, auto tnames, auto tpset, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return xa_rev_prepend(acc, items);
  } else if (al_truthy(xa_rec_sym_is_p(al_head(items), "&open"))) {
    return xa_rev_prepend(acc, items);
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{2})) {
    return xa_rec_strip_ref_items(
      al_tail(items),
      tnames,
      tpset,
      al_cons(al_list(
        al_head(al_head(items)),
        xa_rec_strip_ref(al_nth(int64_t{1}, al_head(items)), tnames, tpset)
      ), acc)
    );
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{3})) {
    return xa_rec_strip_ref_items(
      al_tail(items),
      tnames,
      tpset,
      al_cons(al_list(
        al_head(al_head(items)),
        al_nth(int64_t{1}, al_head(items)),
        xa_rec_strip_ref(al_nth(int64_t{2}, al_head(items)), tnames, tpset)
      ), acc)
    );
  } else {
    return xa_rec_strip_ref_items(al_tail(items), tnames, tpset, al_cons(al_head(items), acc));
  }
}

/// Fresh local naming a field read below value `to`: distinct from every enclosing one (it extends `to`'s own
/// name), so a nested `null` / `has` test narrows a variable, never a `map-get` expression.
[[nodiscard]] AlVal xa_rec_rf_var(auto to) {
  if (al_is_sym(to) && (!al_is_null(to)) && al_truthy(xa_ref_prefix_p(al_str(to), "__xa_rf"))) {
    return al_sym(al_cat(al_str(to), "_"));
  } else {
    return al_sym("__xa_rf");
  }
}

/// Conjoins the field predicates of a record over local `to`. Each field is read with the shadow-proof
/// `__xa_b_map-get` into a fresh `let` local the field predicate tests; an optional field only checks when its
/// key is present (`(or (not (__xa_b_map-has to ...)) pred)`, which narrows `to`), so an absent field never traps.
[[nodiscard]] AlVal xa_rec_refine_fields(auto fields, auto to, auto rtab, auto tnames, auto tpset, auto ctx, auto ratab, auto depth, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    const auto qk = al_list(al_sym("quote"), al_sym(al_head(f)));
    const auto v = xa_rec_rf_var(to);
    const auto p0 = xa_rec_refine_one(al_nth(int64_t{2}, f), v, rtab, tnames, tpset, ctx, ratab, depth);
    const auto p = [&]() -> AlVal {
      if (al_is_null(p0)) {
        return nullptr;
      } else {
        return al_list(
          al_sym("let"),
          al_list(al_list(v, al_list(al_sym("__xa_b_map-get"), to, qk))),
          p0
        );
      }
    }();
    const auto gp = [&]() -> AlVal {
      if (al_list_empty(p)) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{1}, f))) {
        return p;
      } else {
        return al_list(
          al_sym("or"),
          al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_map-has"), to, qk)),
          p
        );
      }
    }();
    return xa_rec_refine_fields(
      al_tail(fields),
      to,
      rtab,
      tnames,
      tpset,
      ctx,
      ratab,
      depth,
      xa_ref_conj(acc, gp)
    );
  }
}

/// Predicate a field type contributes over `to`: a nested record recurses (bounded by the depth limit), any
/// other type goes through the ordinary refinement split `xa-ref-type-pred`.
[[nodiscard]] AlVal xa_rec_refine_one(auto ftype, auto to, auto rtab, auto tnames, auto tpset, auto ctx, auto ratab, auto depth) {
  const auto rt = xa_rec_refine_target(ftype, ratab);
  if (!al_is_null(rt)) {
    [[maybe_unused]] const auto _d = xa_rec_chk_depth((depth + int64_t{1}));
    return xa_rec_refine_fields(
      xa_rec_p_fields(xa_rec_parse(rt)),
      to,
      rtab,
      tnames,
      tpset,
      ctx,
      ratab,
      (depth + int64_t{1}),
      nullptr
    );
  } else {
    const auto r = xa_ref_type_pred(ftype, to, rtab, tnames, tpset, ctx);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_tail(r);
    }
  }
}

/// Binder contract of a record-typed parameter or return (`(base . pred)`), or nil when no field is refined (or the
/// name is a generic type parameter of `tpset`, which shadows a record alias of the same spelling);
/// the base type keeps its spelling with inline field refinements stripped (`xa-rec-strip-ref`), and alias
/// expansion reduces refined field aliases to their base later.
[[nodiscard]] AlVal xa_rec_refine_pred(auto rawt, auto to, auto rtab, auto tnames, auto tpset, auto ctx, auto ratab) {
  const auto rt = xa_ref_recal_tgt(rawt, ratab, tpset);
  if (al_is_null(rt)) {
    return nullptr;
  } else {
    const auto p = xa_rec_refine_fields(
      xa_rec_p_fields(xa_rec_parse(rt)),
      to,
      rtab,
      tnames,
      tpset,
      ctx,
      ratab,
      int64_t{1},
      nullptr
    );
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_cons(xa_rec_strip_ref(rawt, tnames, tpset), p);
    }
  }
}

/// True when a record type (directly, under `(? ...)`, or nested in a field) has a field type that may be an
/// inline refinement spec (a list of 3+ items), so the refinement desugar's shallow scan runs on its unit.
[[nodiscard]] AlVal xa_rec_ref_scan_p(auto typ) {
  return xa_rec_ref_scan_loop(al_list(typ), int64_t{0});
}

/// Worklist worker of `xa-rec-ref-scan-p`, bounded by a node budget.
[[nodiscard]] AlVal xa_rec_ref_scan_loop(auto stk, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_truthy(xa_rec_type_p(x))) {
      return xa_rec_ref_scan_loop(xa_rec_ref_scan_items(al_tail(x), al_tail(stk)), (n + int64_t{1}));
    } else if (al_is_pair(x) &&
      al_truthy(xa_proper_list_p(x)) &&
      al_equal(xa_list_len(x), int64_t{2}) &&
      al_truthy(xa_rec_sym_is_p(al_head(x), "?"))) {
      return xa_rec_ref_scan_loop(al_cons(al_nth(int64_t{1}, x), al_tail(stk)), (n + int64_t{1}));
    } else if ((n > int64_t{0}) && al_truthy(xa_ref_spec_maybe_p(x))) {
      return true;
    } else {
      return xa_rec_ref_scan_loop(al_tail(stk), (n + int64_t{1}));
    }
  }
}

/// Pushes the field type of every `(:k T)` / `(:k :opt T)` item of a record form onto `stk`.
[[nodiscard]] AlVal xa_rec_ref_scan_items(auto items, auto stk) {
  if (al_is_null(al_is_pair(items))) {
    return stk;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    (xa_list_len(al_head(items)) >= int64_t{2})) {
    return xa_rec_ref_scan_items(al_tail(items), al_cons(al_head(al_reverse(al_head(items))), stk));
  } else {
    return xa_rec_ref_scan_items(al_tail(items), stk);
  }
}

/// Body-wrapping guard `g` of record-typed parameter `p` prefixed by an inline `mapp` test: the predicate call proves
/// nothing to AIR lowering, while the `mapp` conjunct refines `p` to kind `map` for the whole guarded body, so every
/// `get`/`put` on the parameter takes the inline HAMT path. Any other guard is returned unchanged.
[[nodiscard]] AlVal xa_rec_param_guard_refine(auto p, auto pt, auto g) {
  if ((!al_is_null(g)) && al_truthy(xa_typ_rec_code_p(pt))) {
    return al_list(al_sym("and"), al_list(al_sym("__xa_b_mapp"), p), g);
  } else {
    return g;
  }
}

/// True for a closed-world record kind (see `xa-air-l-cw-*`): `(M "<canon>")` for a value that passed, or provably
/// satisfies, the record predicate of canonical text `canon`, or `(L (key . kind) ...)` for a map built by a literal
/// `(map)` / keyword `map-put` chain holding exactly those distinct keys. Both are maps; a guard is never `L`.
[[nodiscard]] AlVal xa_rec_cw_k_p(auto k) {
  return (al_is_pair(k) && (al_eq(al_head(k), al_sym("m")) || al_eq(al_head(k), al_sym("l"))));
}

/// Closed-world kind every value passing the record field guard of field type code `fc` has (mirroring
/// `xa-rec-field-guard`): `'any` when the field has no guard, the AIR kind of a primitive guard, `(M canon)` for a
/// nested record, `(O . k)` for a nullable one, and `'none` (never provable) for every other code. `num`/`number` stay
/// `'none`: a user `Num`/`Number` struct, ADT or alias may shadow them, and the field guard then checks that type.
[[nodiscard]] AlVal xa_rec_cw_fkind(auto fc) {
  if (al_is_str(fc) && (al_len(fc) >= int64_t{5}) && al_string_eq_at(fc, int64_t{0}, "opt:")) {
    const auto ik = xa_rec_cw_fkind_nonopt(xa_air_l_strip_opt_pfx(fc));
    if (al_eq(ik, al_sym("any")) || al_eq(ik, al_sym("none")) || al_equal(ik, "list")) {
      return ik;
    } else {
      return al_cons(al_sym("o"), ik);
    }
  } else {
    return xa_rec_cw_fkind_nonopt(fc);
  }
}

/// `xa-rec-cw-fkind` of a code without an `opt:` prefix.
[[nodiscard]] AlVal xa_rec_cw_fkind_nonopt(auto fc) {
  if (al_equal(fc, int64_t{0}) || al_is_null(fc) || al_equal(fc, "bool")) {
    return al_sym("any");
  } else if (al_equal(fc, int64_t{1})) {
    return "fix";
  } else if (al_truthy(xa_typ_rec_code_p(fc))) {
    return al_list(al_sym("m"), xa_rec_code_canon(fc));
  } else if (!al_is_str(fc)) {
    return al_sym("none");
  } else if (al_truthy(xa_air_l_cmod_in_str_list_p(
    fc,
    al_list(
      "i64",
      "int",
      "integer",
      "f64",
      "str",
      "sym",
      "pair",
      "list",
      "map",
      "fn",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    )
  ))) {
    return xa_air_l_guard_kind_sym(fc);
  } else {
    return al_sym("none");
  }
}

/// Closed-world field table `(open-p (key required-p fkind) ...)` of a record's canonical text.
[[nodiscard]] AlVal xa_rec_cw_fields(auto canon) {
  const auto pr = xa_rec_code_parse(al_cat("rec:", canon));
  return al_cons(xa_rec_p_open(pr), xa_rec_cw_fields_loop(xa_rec_p_fields(pr), nullptr));
}

/// Worker of `xa-rec-cw-fields` over parsed `(key req canonT)` fields.
[[nodiscard]] AlVal xa_rec_cw_fields_loop(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xa_rec_cw_fields_loop(
      al_tail(fs),
      al_cons(al_list(
        al_head(f),
        al_nth(int64_t{1}, f),
        xa_rec_cw_fkind(xa_rec_field_code(al_nth(int64_t{2}, f)))
      ), acc)
    );
  }
}

/// True when a value of kind `vk` passes a field guard of closed-world kind `fk`.
[[nodiscard]] AlVal xa_rec_cw_val_ok_p(auto vk, auto fk) {
  if (al_eq(fk, al_sym("any"))) {
    return true;
  } else if (al_eq(fk, al_sym("none"))) {
    return nullptr;
  } else {
    return xa_air_l_cw_sat_p(vk, fk);
  }
}

/// Entry `(key . kind)` of key `k` in a literal kind's entry list, else nil.
[[nodiscard]] AlVal xa_rec_cw_ent(auto k, auto ents) {
  if (al_is_null(ents)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ents)), k)) {
    return al_head(ents);
  } else {
    return xa_rec_cw_ent(k, al_tail(ents));
  }
}

/// Field `(key req fkind)` of key `k` in a closed-world field list, else nil.
[[nodiscard]] AlVal xa_rec_cw_field(auto k, auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(fs)), k)) {
    return al_head(fs);
  } else {
    return xa_rec_cw_field(k, al_tail(fs));
  }
}

/// True when the literal entries `ents` satisfy every field of `fs`: a required field present, and each present field's
/// value kind passing its guard.
[[nodiscard]] AlVal xa_rec_cw_lit_fields_ok_p(auto fs, auto ents) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto f = al_head(fs);
    const auto hit = xa_rec_cw_ent(al_head(f), ents);
    if (al_is_null(hit)) {
      if (al_truthy(al_nth(int64_t{1}, f))) {
        return nullptr;
      } else {
        return xa_rec_cw_lit_fields_ok_p(al_tail(fs), ents);
      }
    } else if (al_truthy(xa_rec_cw_val_ok_p(al_tail(hit), al_nth(int64_t{2}, f)))) {
      return xa_rec_cw_lit_fields_ok_p(al_tail(fs), ents);
    } else {
      return nullptr;
    }
  }
}

/// True when every literal key is a declared field (the exactness a closed record's predicate checks).
[[nodiscard]] AlVal xa_rec_cw_lit_keys_in_p(auto ents, auto fs) {
  if (al_is_null(ents)) {
    return true;
  } else if (al_is_null(xa_rec_cw_field(al_head(al_head(ents)), fs))) {
    return nullptr;
  } else {
    return xa_rec_cw_lit_keys_in_p(al_tail(ents), fs);
  }
}

/// True when every map of literal kind `lk` passes the record predicate of `canon`.
[[nodiscard]] AlVal xa_rec_cw_lit_sat_p(auto lk, auto canon) {
  const auto tb = xa_rec_cw_fields(canon);
  return al_and(
    xa_rec_cw_lit_fields_ok_p(al_tail(tb), al_tail(lk)),
    [&]() -> AlVal {
      return al_or(
        al_head(tb),
        [&]() -> AlVal {
          return xa_rec_cw_lit_keys_in_p(al_tail(lk), al_tail(tb));
        }
      );
    }
  );
}

/// True when every value of kind `k` passes record guard kind `g` (`(M canon)`): the same canonical record, or a literal
/// satisfying it. Distinct canonical texts are never related, so any other shape keeps its guard.
[[nodiscard]] AlVal xa_rec_cw_sat_p(auto k, auto g) {
  if (al_equal(k, g)) {
    return true;
  } else if (!(al_eq(al_head(g), al_sym("m")))) {
    return nullptr;
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("l"))) {
    return xa_rec_cw_lit_sat_p(k, al_nth(int64_t{1}, g));
  } else {
    return nullptr;
  }
}

/// Upper bound of two closed-world kinds at least one of which is a record kind: a literal joins the record it
/// satisfies, and every other mix widens to plain `map` (joined on with the other side).
[[nodiscard]] AlVal xa_rec_cw_join_any(auto a, auto b) {
  if (!al_truthy(xa_rec_cw_k_p(b))) {
    return xa_air_l_cw_join_nonopt("map", b);
  } else if (!al_truthy(xa_rec_cw_k_p(a))) {
    return xa_air_l_cw_join_nonopt(a, "map");
  } else if (al_equal(a, b)) {
    return a;
  } else if (al_eq(al_head(a), al_sym("m")) &&
    al_eq(al_head(b), al_sym("l")) &&
    al_truthy(xa_rec_cw_lit_sat_p(b, al_nth(int64_t{1}, a)))) {
    return a;
  } else if (al_eq(al_head(b), al_sym("m")) &&
    al_eq(al_head(a), al_sym("l")) &&
    al_truthy(xa_rec_cw_lit_sat_p(a, al_nth(int64_t{1}, b)))) {
    return b;
  } else {
    return "map";
  }
}

/// Keyword name of a quoted keyword literal argument AST (`':k` -> `":k"`), else nil.
[[nodiscard]] AlVal xa_rec_cw_qkey(auto x) {
  if (al_truthy(xa_rec_kw_lit_p(x))) {
    return xa_rec_kw_name(al_nth(int64_t{1}, x));
  } else {
    return nullptr;
  }
}

/// Closed-world frame of a builtin call: `(rput key bn)` for `put`/`map-put` with a quoted keyword key, `(rget key bn)`
/// for a 2-argument `get`/`map-get` with one, `(rlit keys)` for a keyword-keyed `map` literal (or the empty
/// `(make-map)` its sugar expands from), else `(bi bn argc)`.
[[nodiscard]] AlVal xa_rec_cw_bi_frame(auto bn, auto args, auto argc) {
  if (al_equal(argc, int64_t{3}) &&
    (al_equal(bn, "put") || al_equal(bn, "map-put")) &&
    (!(al_is_null(xa_rec_cw_qkey(al_nth(int64_t{1}, args)))))) {
    return al_list(al_sym("rput"), xa_rec_cw_qkey(al_nth(int64_t{1}, args)), bn);
  } else if (al_equal(argc, int64_t{2}) &&
    (al_equal(bn, "get") || al_equal(bn, "map-get")) &&
    (!(al_is_null(xa_rec_cw_qkey(al_nth(int64_t{1}, args)))))) {
    return al_list(al_sym("rget"), xa_rec_cw_qkey(al_nth(int64_t{1}, args)), bn);
  } else if (al_equal(argc, int64_t{0}) && al_equal(bn, "make-map")) {
    return al_list(al_sym("rlit"), nullptr);
  } else if (al_equal(bn, "map") && (!(al_eq(xa_rec_cw_lit_keys(args, nullptr), al_sym("bad"))))) {
    return al_list(al_sym("rlit"), xa_rec_cw_lit_keys(args, nullptr));
  } else {
    const auto vf = xa_vlin_sv_cw_frame(bn, args, argc);
    if (al_is_null(vf)) {
      return al_list(al_sym("bi"), bn, argc);
    } else {
      return vf;
    }
  }
}

/// Keys of a `(map ':k1 v1 ...)` literal's argument ASTs in order, or `'bad` unless every key is a quoted keyword and
/// the arguments pair up.
[[nodiscard]] AlVal xa_rec_cw_lit_keys(auto args, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if ((!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    al_is_null(xa_rec_cw_qkey(al_head(args)))) {
    return al_sym("bad");
  } else {
    return xa_rec_cw_lit_keys(al_tail(al_tail(args)), al_cons(xa_rec_cw_qkey(al_head(args)), acc));
  }
}

/// Literal kind of the entries `keys` with value kinds at the odd positions of `kinds` (push order), inserted in order
/// like the `map-put` chain the literal lowers to, so a repeated key keeps its last value.
[[nodiscard]] AlVal xa_rec_cw_lit_kind(auto keys, auto kinds, auto ents) {
  if (al_is_null(keys) || (!al_is_pair(kinds)) || (!al_is_pair(al_tail(kinds)))) {
    return al_cons(al_sym("l"), ents);
  } else {
    return xa_rec_cw_lit_kind(
      al_tail(keys),
      al_tail(al_tail(kinds)),
      xa_append_fast(
        xa_rec_cw_drop_ent(al_head(keys), ents, nullptr),
        al_list(al_cons(al_head(keys), xa_air_l_cw_k1(al_nth(int64_t{1}, kinds))))
      )
    );
  }
}

/// Kind of a keyword `put` of a value of kind `kv` under key `k` into a map of kind `k0`: a record stays itself when the
/// value passes the field's guard (or the key is an extra key of an open record), a literal records the entry, and
/// anything else takes the builtin's own result kind.
[[nodiscard]] AlVal xa_rec_cw_put_kind(auto k, auto bn, auto ks, auto ctx) {
  const auto k0 = al_head(ks);
  const auto kv = al_nth(int64_t{2}, ks);
  if (al_eq(k0, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_pair(k0) && al_eq(al_head(k0), al_sym("m"))) {
    const auto tb = xa_rec_cw_fields_memo(al_nth(int64_t{1}, k0), ctx);
    const auto f = xa_rec_cw_field(k, al_tail(tb));
    if (al_is_null(f)) {
      if (al_truthy(al_head(tb))) {
        return k0;
      } else {
        return "map";
      }
    } else if (al_truthy(xa_rec_cw_val_ok_p(kv, al_nth(int64_t{2}, f)))) {
      return k0;
    } else {
      return "map";
    }
  } else if (al_is_pair(k0) && al_eq(al_head(k0), al_sym("l"))) {
    return al_cons(al_sym("l"), xa_append_fast(xa_rec_cw_drop_ent(k, al_tail(k0), nullptr), al_list(al_cons(k, kv))));
  } else {
    return xa_air_l_cw_bi_kind(bn, int64_t{3}, ks);
  }
}

/// Literal entries without key `k`.
[[nodiscard]] AlVal xa_rec_cw_drop_ent(auto k, auto ents, auto acc) {
  if (al_is_null(ents)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(ents)), k)) {
    return xa_rec_cw_drop_ent(k, al_tail(ents), acc);
  } else {
    return xa_rec_cw_drop_ent(k, al_tail(ents), al_cons(al_head(ents), acc));
  }
}

/// Kind of a keyword `get` of key `k` from a map of kind `k0`: a required record field's guard kind (nullable for an
/// optional field), a literal entry's kind (`nil` when absent), else the builtin's own result kind.
[[nodiscard]] AlVal xa_rec_cw_get_kind(auto k, auto bn, auto ks, auto ctx) {
  const auto k0 = al_head(ks);
  if (al_eq(k0, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_pair(k0) && al_eq(al_head(k0), al_sym("m"))) {
    const auto f = xa_rec_cw_field(k, al_tail(xa_rec_cw_fields_memo(al_nth(int64_t{1}, k0), ctx)));
    if (al_is_null(f) ||
      al_eq(al_nth(int64_t{2}, f), al_sym("any")) ||
      al_eq(al_nth(int64_t{2}, f), al_sym("none"))) {
      return al_sym("none");
    } else if (al_truthy(al_nth(int64_t{1}, f))) {
      return al_nth(int64_t{2}, f);
    } else {
      return xa_air_l_cw_join("nil", al_nth(int64_t{2}, f));
    }
  } else if (al_is_pair(k0) && al_eq(al_head(k0), al_sym("l"))) {
    const auto e = xa_rec_cw_ent(k, al_tail(k0));
    if (al_is_null(e)) {
      return "nil";
    } else {
      return al_tail(e);
    }
  } else {
    return xa_air_l_cw_bi_kind(bn, int64_t{2}, ks);
  }
}

/// Run one closed-world record frame (`rput`, `rget`, `rlit`) over kind stack `vs`, returning `(new-stack . ctx)` (the
/// context's field-table memo slot 9 is filled for the record a `put`/`get` reads).
[[nodiscard]] AlVal xa_rec_cw_step(auto fr, auto vs, auto ctx) {
  if (al_eq(al_head(fr), al_sym("vop"))) {
    return xa_vlin_sv_cw_step(fr, vs, ctx);
  } else if (al_eq(al_head(fr), al_sym("rlit"))) {
    const auto pr = xa_air_l_cw_take(
      vs,
      al_fx_mul(int64_t{2}, xa_list_len(al_nth(int64_t{1}, fr))),
      nullptr
    );
    return al_cons(al_cons(xa_rec_cw_lit_kind(al_nth(int64_t{1}, fr), al_head(pr), nullptr), al_tail(pr)), ctx);
  } else {
    const auto put_p = al_eq(al_head(fr), al_sym("rput"));
    const auto pr = xa_air_l_cw_take(vs, (al_truthy(put_p) ? int64_t{3} : int64_t{2}), nullptr);
    const auto ks = xa_air_l_cw_k1_all(al_head(pr), nullptr);
    const auto k0 = al_head(ks);
    const auto ctx1 = al_if((al_is_pair(k0) && al_eq(al_head(k0), al_sym("m"))), [&]() { return xa_rec_cw_memo_fill(al_nth(int64_t{1}, k0), ctx); }, [&]() { return ctx; });
    return al_cons(al_cons(al_if(al_truthy(put_p), [&]() { return xa_rec_cw_put_kind(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), ks, ctx1); }, [&]() { return xa_rec_cw_get_kind(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), ks, ctx1); }), al_tail(pr)), ctx1);
  }
}

/// Closed-world field table of `canon` from the context memo (slot 9), parsing it when absent.
[[nodiscard]] AlVal xa_rec_cw_fields_memo(auto canon, auto ctx) {
  const auto hit = xa_sb_get_val(canon, al_at_c<9>(ctx));
  if (al_is_null(hit)) {
    return xa_rec_cw_fields(canon);
  } else {
    return hit;
  }
}

/// Context with `canon`'s closed-world field table memoized in slot 9 (field tables are never nil).
[[nodiscard]] AlVal xa_rec_cw_memo_fill(auto canon, auto ctx) {
  if (al_truthy(xa_sb_has_p(canon, al_at_c<9>(ctx)))) {
    return ctx;
  } else {
    return xa_air_l_cw_ctx_set(
      ctx,
      int64_t{9},
      xa_sb_put(canon, xa_rec_cw_fields(canon), al_at_c<9>(ctx))
    );
  }
}

/// Struct kind of a raw struct constructor `(__xa_raw_{f64,i64}_struct 'tag f1 ... fn)`: its `n` fields and tag are
/// exactly what the struct guard checks (the plain raw kind when the tag is not a symbol).
[[nodiscard]] AlVal xa_air_l_cw_raw_ctor_kind(auto f64_p, auto args, auto argc) {
  const auto tg = al_if(al_is_pair(args), [&]() { return xa_air_l_unwrap_tag_sym(al_head(args)); }, [&]() { return nullptr; });
  if (al_is_sym(tg) && (!al_is_null(tg)) && (argc >= int64_t{2})) {
    return al_list(
      al_sym("s"),
      (al_truthy(f64_p) ? al_sym("raw-f64-struct") : al_sym("raw-i64-struct")),
      al_fx_sub(argc, int64_t{1}),
      al_str(tg)
    );
  } else if (al_truthy(f64_p)) {
    return "raw-f64-struct";
  } else {
    return "raw-i64-struct";
  }
}

/// Struct/tuple kind of a builtin `(vec x0 ...)` call: boxed struct when `x0` is a quoted non-nil symbol, ADT tag range
/// with exact length when `x0` is a fixnum literal, else plain tuple `(S tup argc)`.
[[nodiscard]] AlVal xa_air_l_cw_vec_lit_kind(auto args, auto argc) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  if (argc < int64_t{1}) {
    return al_list(al_sym("s"), al_sym("tup"), int64_t{0});
  } else if (al_is_pair(a0) &&
    al_truthy(xa_air_proper_list_p(a0)) &&
    (xa_list_len(a0) == int64_t{2}) &&
    al_truthy(xa_air_l_sym_eq(al_head(a0), "quote")) &&
    al_is_sym(al_nth(int64_t{1}, a0)) &&
    (!(al_is_null(al_nth(int64_t{1}, a0))))) {
    return al_list(
      al_sym("s"),
      al_sym("struct"),
      al_fx_sub(argc, int64_t{1}),
      al_str(al_nth(int64_t{1}, a0))
    );
  } else if (al_is_int(a0) && (!al_is_f64(a0)) && al_truthy(xa_air_l_fixnum_fits(a0))) {
    return al_list(al_sym("r"), a0, a0, argc);
  } else {
    return al_list(al_sym("s"), al_sym("tup"), argc);
  }
}

/// The kind a verified plain-vector hypothesis assumes: a plain boxed vector of unknown length.
[[nodiscard]] AlVal xa_cwh_plain_kind() {
  return al_list(al_sym("s"), al_sym("tup"), nullptr);
}

/// True when every value of closed-world kind `k` is a plain tag-5 boxed vector (subtag 104): a plain vector or tuple,
/// a boxed struct, a `pvec` root, or an ADT value (`(R lo hi ...)`, which also types a vector literal whose first
/// element is a fixnum).
[[nodiscard]] AlVal xa_cwh_plain_k_p(auto k) {
  return (al_is_pair(k) &&
    al_is_pair(al_tail(k)) &&
    (al_eq(al_head(k), al_sym("r")) ||
      (al_eq(al_head(k), al_sym("s")) &&
        (al_eq(al_nth(int64_t{1}, k), al_sym("tup")) ||
          al_eq(al_nth(int64_t{1}, k), al_sym("struct")) ||
          al_eq(al_nth(int64_t{1}, k), al_sym("pvec"))))));
}

/// True when an argument of kind `k` satisfies hypothesis `h` (`'bot`, a value that never arrives, satisfies all).
[[nodiscard]] AlVal xa_cwh_sat_p(auto k, auto h) {
  if (al_eq(k, al_sym("bot"))) {
    return true;
  } else if (al_truthy(xa_cwh_plain_k_p(h))) {
    return xa_cwh_plain_k_p(k);
  } else {
    return xa_air_l_cw_sat_p(k, h);
  }
}

/// Hypothesis-eligible helpers: non-entry `def-` definitions that are neither hook names nor explicitly exported,
/// mapped to their def records (a name defined twice maps to `'dup` and is never eligible). A unit record predicate
/// `__xa_recg_*` never is: synthesized guards call it before their parameter's guard kind holds, which the walk (binding
/// each parameter to its guard kind throughout the body) would otherwise count as a proof.
[[nodiscard]] AlVal xa_cwh_elig(auto defs, auto locals, auto exports, auto tfn, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    return xa_cwh_elig(
      al_tail(defs),
      locals,
      exports,
      tfn,
      [&]() -> AlVal {
        if (!(al_is_str(nm) && al_truthy(xa_sb_get_val(nm, locals)))) {
          return acc;
        } else if (al_truthy(xa_sb_has_p(nm, acc))) {
          return xa_sb_put(nm, al_sym("dup"), acc);
        } else if ((!(al_is_null(al_nth(int64_t{5}, d)))) ||
          al_equal(nm, tfn) ||
          al_truthy(xa_air_l_cw_hook_name_p(nm)) ||
          al_truthy(xa_sb_has_p(nm, exports)) ||
          al_string_eq_at(nm, int64_t{0}, "__xa_recg_")) {
          return acc;
        } else {
          return xa_sb_put(nm, d, acc);
        }
      }()
    );
  }
}

/// True when `nm` is a hypothesis-eligible helper of the closed-world context `ctx`.
[[nodiscard]] AlVal xa_cwh_elig_p(auto nm, auto ctx) {
  const auto eh = al_at_c<10>(ctx);
  return (al_is_pair(eh) && al_is_pair(xa_sb_get_val(nm, al_head(eh))));
}

/// Guard kinds of `nm`'s parameters with each hypothesis of `nm` in force taking its slot's place.
[[nodiscard]] AlVal xa_cwh_guards(auto nm, auto gs, auto ctx) {
  const auto eh = al_at_c<10>(ctx);
  const auto hs = al_if(al_is_pair(eh), [&]() { return xa_sb_get_val(nm, al_tail(eh)); }, [&]() { return nullptr; });
  if (al_is_null(hs)) {
    return gs;
  } else {
    return xa_cwh_zip_guards(hs, gs, nullptr);
  }
}

/// Worker of `xa-cwh-guards`: a hypothesis wins over the guard kind of its slot.
[[nodiscard]] AlVal xa_cwh_zip_guards(auto hs, auto gs, auto acc) {
  if ((!al_is_pair(hs)) && (!al_is_pair(gs))) {
    return al_reverse(acc);
  } else {
    return xa_cwh_zip_guards(
      al_if(al_is_pair(hs), [&]() { return al_tail(hs); }, [&]() { return nullptr; }),
      al_if(al_is_pair(gs), [&]() { return al_tail(gs); }, [&]() { return nullptr; }),
      al_cons([&]() -> AlVal {
        if (al_is_pair(hs) && (!al_is_null(al_head(hs)))) {
          return al_head(hs);
        } else if (al_is_pair(gs)) {
          return al_head(gs);
        } else {
          return nullptr;
        }
      }(), acc)
    );
  }
}

/// Track one direct call of eligible helper `nm` with argument kinds `kinds` in context slot 11.
[[nodiscard]] AlVal xa_cwh_note(auto nm, auto kinds, auto ctx) {
  const auto eh = al_at_c<10>(ctx);
  if ((!al_is_pair(eh)) || (!(al_is_pair(xa_sb_get_val(nm, al_head(eh)))))) {
    return ctx;
  } else {
    const auto tr = al_at_c<11>(ctx);
    const auto old = xa_sb_get_val(nm, tr);
    const auto n = xa_list_len(al_nth(int64_t{1}, xa_sb_get_val(nm, al_head(eh))));
    return xa_air_l_cw_ctx_set(
      ctx,
      int64_t{11},
      xa_sb_put(
        nm,
        xa_cwh_merge(
          xa_air_l_nth_or_nil(old, int64_t{0}),
          xa_air_l_nth_or_nil(old, int64_t{1}),
          xa_air_l_nth_or_nil(old, int64_t{2}),
          al_is_null(old),
          kinds,
          xa_sb_get_val(nm, al_tail(eh)),
          n,
          nullptr,
          nullptr,
          nullptr
        ),
        tr
      )
    );
  }
}

/// Per-parameter call tracking `(recs plains oks)`: the record kind every call passing one passed (`'mix` for two
/// different ones), whether some call passed a plain vector, and whether every call satisfied the slot's hypothesis.
[[nodiscard]] AlVal xa_cwh_merge(auto rs, auto ps, auto oks, auto fresh, auto ks, auto hs, auto n, auto racc, auto pacc, auto oacc) {
  if (n <= int64_t{0}) {
    return al_list(al_reverse(racc), al_reverse(pacc), al_reverse(oacc));
  } else {
    const auto k = al_if(al_is_pair(ks), [&]() { return xa_air_l_cw_k1(al_head(ks)); }, [&]() { return al_sym("none"); });
    const auto r0 = al_if(al_is_pair(rs), [&]() { return al_head(rs); }, [&]() { return nullptr; });
    const auto h = al_if(al_is_pair(hs), [&]() { return al_head(hs); }, [&]() { return nullptr; });
    const auto r1 = [&]() -> AlVal {
      if (!al_truthy(xa_rec_cw_k_p(k))) {
        return r0;
      } else if (al_is_null(r0) || al_equal(r0, k)) {
        return k;
      } else {
        return al_sym("mix");
      }
    }();
    const auto p1 = al_if(((al_is_pair(ps) && al_truthy(al_head(ps))) || al_truthy(xa_cwh_plain_k_p(k))), [&]() { return true; }, [&]() { return nullptr; });
    const auto o1 = [&]() -> AlVal {
      if ((al_truthy(fresh) || (al_is_pair(oks) && al_truthy(al_head(oks)))) &&
        (al_is_null(h) || al_truthy(xa_cwh_sat_p(k, h)))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    return xa_cwh_merge(
      al_if(al_is_pair(rs), [&]() { return al_tail(rs); }, [&]() { return nullptr; }),
      al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; }),
      al_if(al_is_pair(oks), [&]() { return al_tail(oks); }, [&]() { return nullptr; }),
      fresh,
      al_if(al_is_pair(ks), [&]() { return al_tail(ks); }, [&]() { return nullptr; }),
      al_if(al_is_pair(hs), [&]() { return al_tail(hs); }, [&]() { return nullptr; }),
      al_fx_sub(n, int64_t{1}),
      al_cons(r1, racc),
      al_cons(p1, pacc),
      al_cons(o1, oacc)
    );
  }
}

/// One closed-world walk under hypotheses `hyps`, returning `(list sr ctx1 logs)` so `xa-cwh-solve` can reuse the base
/// pass's converged return kinds, caller graph, and logs for incremental hypothesis iterations.
// local
[[nodiscard]] AlVal xa_cwh_pass_raw(auto defs, auto sqs, auto ir, auto cands, auto fn_sigs, auto elig, auto hyps) {
  const auto names = al_tail(ir);
  const auto bottoms = xa_air_l_cw_bot_kinds(names, AlMap{});
  const auto eh = al_cons(elig, hyps);
  const auto ctx0 = std::vector<AlVal>{
    cands,
    fn_sigs,
    AlMap{},
    AlMap{},
    bottoms,
    AlMap{},
    nullptr,
    nullptr,
    AlMap{},
    AlMap{},
    eh,
    AlMap{},
    AlMap{},
  };
  const auto fx = xa_air_l_cw_fix(
    names,
    bottoms,
    al_head(ir),
    ctx0,
    al_fx_add(al_fx_mul(int64_t{8}, xa_list_len(names)), int64_t{64}),
    AlMap{}
  );
  const auto ctx1 = al_head(fx);
  const auto sctx = std::vector<AlVal>{
    cands,
    fn_sigs,
    xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
    AlMap{},
    al_at_c<4>(ctx1),
    AlMap{},
    nullptr,
    nullptr,
    al_at_c<8>(ctx1),
    al_at_c<9>(ctx1),
    eh,
    AlMap{},
    AlMap{},
  };
  const auto sr = al_if(al_is_null(al_tail(fx)), [&]() { return xa_air_l_cw_scan_defs(defs, sqs, sctx, AlMap{}); }, [&]() { return xa_air_l_cw_scan_logged(defs, sqs, al_head(ir), al_tail(fx), sctx, AlMap{}); });
  return al_list(sr, ctx1, al_tail(fx));
}

/// One closed-world walk under hypotheses `hyps` (the return-kind fixpoint, then the final scan), returning its
/// `(ctx . body-kinds)`; `ir` is xa-air-l-cw-infer-defs of `defs`.
[[nodiscard]] AlVal xa_cwh_pass(auto defs, auto sqs, auto ir, auto cands, auto fn_sigs, auto elig, auto hyps) {
  return al_nth(int64_t{0}, xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, hyps));
}

/// Seeds the backward BFS queue and seen set with every hypothesis target in `dm`, then runs `xa-cwh-aff-bfs`.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_cwh_aff_seed(auto ks, auto callers, auto dm, auto wl, AlMap seen) {
  if (al_is_null(ks)) {
    return xa_cwh_aff_bfs(wl, nullptr, callers, dm, seen, wl);
  } else {
    const auto nm = al_head(ks);
    if (al_truthy(xa_sb_has_p(nm, dm)) && (!(al_has(seen, nm)))) {
      return xa_cwh_aff_seed(al_tail(ks), callers, dm, al_cons(nm, wl), al_put(seen, nm, true));
    } else {
      return xa_cwh_aff_seed(al_tail(ks), callers, dm, wl, seen);
    }
  }
}

/// Backward BFS over caller graph `callers`: collects every inferred def in `dm` that is in `hyps` or transitively calls
/// one, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_cwh_aff_bfs(auto wl, auto cs_rem, auto callers, auto dm, AlMap seen, auto acc) {
  if (al_is_pair(cs_rem)) {
    const auto c = al_head(cs_rem);
    if (al_truthy(xa_sb_has_p(c, dm)) && (!(al_has(seen, c)))) {
      return xa_cwh_aff_bfs(
        al_cons(c, wl),
        al_tail(cs_rem),
        callers,
        dm,
        al_put(seen, c, true),
        al_cons(c, acc)
      );
    } else {
      return xa_cwh_aff_bfs(wl, al_tail(cs_rem), callers, dm, seen, acc);
    }
  } else if (al_is_null(wl)) {
    return al_cons(acc, seen);
  } else {
    const auto nm = al_head(wl);
    const auto cs = xa_sb_get_val(nm, callers);
    return xa_cwh_aff_bfs(
      al_tail(wl),
      al_if(al_is_null(cs), [&]() { return nullptr; }, [&]() { return al_map_keys(cs); }),
      callers,
      dm,
      seen,
      acc
    );
  }
}

/// Resets return kinds of affected defs `xs` to `'bot` while leaving all unaffected entries of `rk` intact.
// local
[[nodiscard]] AlVal xa_cwh_reset_rk(auto xs, auto rk) {
  if (al_is_null(xs)) {
    return rk;
  } else {
    return xa_cwh_reset_rk(al_tail(xs), xa_sb_put(al_head(xs), al_sym("bot"), rk));
  }
}

/// Incremental closed-world walk under `hyps`: re-runs `xa-air-l-cw-fix` only on the backward-reachable affected subset
/// from `hyps` (reusing `base`'s converged return kinds, caller graph, memo caches, and logs for all unaffected defs).
// local
[[nodiscard]] AlVal xa_cwh_pass_inc(auto defs, auto sqs, auto ir, auto cands, auto fn_sigs, auto elig, auto hyps, auto base) {
  const auto logs0 = al_nth(int64_t{2}, base);
  if (al_is_null(logs0)) {
    return xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps);
  } else {
    const auto dm = al_head(ir);
    const auto names = al_tail(ir);
    const auto ctx_b = al_nth(int64_t{1}, base);
    const auto rk0 = al_at_c<4>(ctx_b);
    const auto callers0 = al_at_c<5>(ctx_b);
    const auto bcache0 = al_at_c<8>(ctx_b);
    const auto rcache0 = al_at_c<9>(ctx_b);
    const auto aff = xa_cwh_aff_seed(al_map_keys(hyps), callers0, dm, nullptr, {});
    const auto aff_list = al_head(aff);
    const auto aff_set = al_tail(aff);
    const auto eh = al_cons(elig, hyps);
    if (al_is_null(aff_list)) {
      const auto sctx = std::vector<AlVal>{
        cands,
        fn_sigs,
        xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
        AlMap{},
        rk0,
        AlMap{},
        nullptr,
        nullptr,
        bcache0,
        rcache0,
        eh,
        AlMap{},
        AlMap{},
      };
      return xa_air_l_cw_scan_logged(defs, sqs, dm, logs0, sctx, AlMap{});
    } else {
      const auto rk_seed = xa_cwh_reset_rk(aff_list, rk0);
      const auto ctx0 = std::vector<AlVal>{
        cands,
        fn_sigs,
        AlMap{},
        AlMap{},
        rk_seed,
        callers0,
        nullptr,
        nullptr,
        bcache0,
        rcache0,
        eh,
        AlMap{},
        AlMap{},
      };
      const auto fx = xa_air_l_cw_fix(
        aff_list,
        aff_set,
        dm,
        ctx0,
        al_fx_add(al_fx_mul(int64_t{8}, xa_list_len(names)), int64_t{64}),
        logs0
      );
      const auto ctx1 = al_head(fx);
      const auto sctx = std::vector<AlVal>{
        cands,
        fn_sigs,
        xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
        AlMap{},
        al_at_c<4>(ctx1),
        AlMap{},
        nullptr,
        nullptr,
        al_at_c<8>(ctx1),
        al_at_c<9>(ctx1),
        eh,
        AlMap{},
        AlMap{},
      };
      if (al_is_null(al_tail(fx))) {
        return xa_air_l_cw_scan_defs(defs, sqs, sctx, AlMap{});
      } else {
        return xa_air_l_cw_scan_logged(defs, sqs, dm, al_tail(fx), sctx, AlMap{});
      }
    }
  }
}

/// Closed-world analysis with verified parameter kind hypotheses: the walk without hypotheses when no helper seeds one,
/// else the first walk under which every remaining hypothesis holds (at most 5 rounds, then none).
[[nodiscard]] AlVal xa_cwh_solve(auto defs, auto sqs, auto cands, auto fn_sigs, auto elig) {
  const auto ir = xa_air_l_cw_infer_defs(defs, sqs, AlMap{}, nullptr);
  const auto b0 = xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, AlMap{});
  const auto sr0 = al_nth(int64_t{0}, b0);
  const auto seeds = xa_cwh_seeds(defs, sqs, elig, al_head(sr0), AlMap{});
  if (al_len(seeds) == int64_t{0}) {
    return sr0;
  } else {
    return xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, seeds, sr0, b0, int64_t{0});
  }
}

/// Incremental re-walk under `hyps` until no hypothesis fails; `sr0`/`b0` hold the base walk without hypotheses.
// local
[[nodiscard]] AlVal xa_cwh_iter_inc(auto defs, auto sqs, auto ir, auto cands, auto fn_sigs, auto elig, auto hyps, auto sr0, auto b0, auto round) {
  const auto sr = xa_cwh_pass_inc(defs, sqs, ir, cands, fn_sigs, elig, hyps, b0);
  const auto pr = xa_cwh_prune(
    al_map_keys(hyps),
    hyps,
    al_at_c<11>(al_head(sr)),
    al_at_c<3>(al_head(sr)),
    nullptr
  );
  if (!al_truthy(al_tail(pr))) {
    return sr;
  } else if ((round >= int64_t{4}) || (al_len(al_head(pr)) == int64_t{0})) {
    return sr0;
  } else {
    return xa_cwh_iter_inc(
      defs,
      sqs,
      ir,
      cands,
      fn_sigs,
      elig,
      al_head(pr),
      sr0,
      b0,
      al_fx_add(round, int64_t{1})
    );
  }
}

/// Hypotheses without the ones a call failed (all of a helper that escaped or was never called); `(hyps . changed)`.
[[nodiscard]] AlVal xa_cwh_prune(auto names, auto hyps, auto tr, auto esc, auto changed) {
  if (al_is_null(names)) {
    return al_cons(hyps, changed);
  } else {
    const auto nm = al_head(names);
    const auto te = xa_sb_get_val(nm, tr);
    const auto hs = xa_sb_get_val(nm, hyps);
    const auto nhs = al_if((al_is_null(te) || al_truthy(xa_sb_has_p(nm, esc))), [&]() { return nullptr; }, [&]() { return xa_cwh_keep(hs, al_nth(int64_t{2}, te), nullptr); });
    if (al_equal(nhs, hs)) {
      return xa_cwh_prune(al_tail(names), hyps, tr, esc, changed);
    } else if (al_truthy(xa_air_l_has_nonnil_p(nhs))) {
      return xa_cwh_prune(al_tail(names), xa_sb_put(nm, nhs, hyps), tr, esc, true);
    } else {
      return xa_cwh_prune(al_tail(names), al_del(hyps, nm), tr, esc, true);
    }
  }
}

/// Hypotheses `hs` with each slot every call did not satisfy (`oks`) cleared.
[[nodiscard]] AlVal xa_cwh_keep(auto hs, auto oks, auto acc) {
  if (!al_is_pair(hs)) {
    return al_reverse(acc);
  } else {
    return xa_cwh_keep(
      al_tail(hs),
      al_if(al_is_pair(oks), [&]() { return al_tail(oks); }, [&]() { return nullptr; }),
      al_cons(al_if(((!al_is_null(al_head(hs))) && al_is_pair(oks) && al_truthy(al_head(oks))), [&]() { return al_head(hs); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Seed hypotheses from the tracking of a walk without them: per eligible, non-escaped helper, its parameters' seeds. A
/// plain-vector seed needs a single-form, setq-free, self-tail loop body: the shape whose entry guards the self-tail
/// bypass (xa-air-l-s1-plan) skips on every iteration.
[[nodiscard]] AlVal xa_cwh_seeds(auto defs, auto sqs, auto elig, auto ctx, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto te = [&]() -> AlVal {
      if (al_is_str(nm) &&
        al_eq(xa_sb_get_val(nm, elig), d) &&
        (!(al_truthy(xa_sb_has_p(nm, al_at_c<3>(ctx)))))) {
        return xa_sb_get_val(nm, al_at_c<11>(ctx));
      } else {
        return nullptr;
      }
    }();
    const auto body = al_nth(int64_t{4}, d);
    const auto sq = al_head(sqs);
    const auto loop_p = al_and(
      al_is_pair(te),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(body),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(body)),
              [&]() -> AlVal {
                return al_and(
                  (al_is_null(sq) || (al_len(sq) == int64_t{0})),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_l_cw_tail_self_p(nm, body),
                      [&]() -> AlVal {
                        return xa_air_l_s1_mentions_p(al_list(al_head(body)), al_sym(nm));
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
    const auto hs = [&]() -> AlVal {
      if (al_is_null(te)) {
        return nullptr;
      } else {
        return xa_cwh_seed_params(
          al_nth(int64_t{9}, d),
          xa_air_l_cw_guards(d),
          al_nth(int64_t{0}, te),
          al_nth(int64_t{1}, te),
          sq,
          loop_p,
          nullptr
        );
      }
    }();
    return xa_cwh_seeds(
      al_tail(defs),
      al_tail(sqs),
      elig,
      ctx,
      al_if(al_truthy(xa_air_l_has_nonnil_p(hs)), [&]() { return xa_sb_put(nm, hs, acc); }, [&]() { return acc; })
    );
  }
}

/// Per-parameter seeds: the record kind every record-passing call agreed on, for an unguarded or `map`-guarded
/// parameter, or the plain-vector kind for an unguarded or `vec`-guarded loop parameter some call passes one; never a
/// parameter the body reassigns (`sq`).
[[nodiscard]] AlVal xa_cwh_seed_params(auto rnames, auto gs, auto rs, auto ps, auto sq, auto loop_p, auto acc) {
  if (!al_is_pair(rnames)) {
    return al_reverse(acc);
  } else {
    const auto pn = al_head(rnames);
    const auto g = al_if(al_is_pair(gs), [&]() { return al_head(gs); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_pair(rs), [&]() { return al_head(rs); }, [&]() { return nullptr; });
    const auto h = [&]() -> AlVal {
      if ((!al_is_str(pn)) || ((!al_is_null(sq)) && al_truthy(xa_sb_has_p(pn, sq)))) {
        return nullptr;
      } else if ((al_is_null(g) || al_equal(g, "map")) && al_truthy(xa_rec_cw_k_p(r))) {
        return r;
      } else if (al_equal(g, "list")) {
        return "plist";
      } else if (al_truthy(loop_p) &&
        al_is_pair(ps) &&
        al_truthy(al_head(ps)) &&
        (al_is_null(g) || al_equal(g, "vec"))) {
        return xa_cwh_plain_kind();
      } else {
        return nullptr;
      }
    }();
    return xa_cwh_seed_params(
      al_tail(rnames),
      al_if(al_is_pair(gs), [&]() { return al_tail(gs); }, [&]() { return nullptr; }),
      al_if(al_is_pair(rs), [&]() { return al_tail(rs); }, [&]() { return nullptr; }),
      al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; }),
      sq,
      loop_p,
      al_cons(h, acc)
    );
  }
}

/// Apply verified hypotheses (`eh`, context slot 10) to the rewritten definitions: a `(kind map)` fact on each record
/// parameter, and a never-failing `__xa_plain_vec_p` guard around the body for each plain-vector one.
[[nodiscard]] AlVal xa_cwh_apply_defs(auto defs, auto sqs, auto eh, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto hs = al_if((al_is_pair(eh) && al_is_str(al_nth(int64_t{0}, d))), [&]() { return xa_sb_get_val(al_nth(int64_t{0}, d), al_tail(eh)); }, [&]() { return nullptr; });
    return xa_cwh_apply_defs(
      al_tail(defs),
      al_tail(sqs),
      eh,
      al_cons([&]() -> AlVal {
        if (al_is_null(hs)) {
          return d;
        } else {
          return xa_dws_def_keep(
            d,
            al_cons(al_nth(int64_t{0}, d), al_cons(xa_cwh_map_facts(al_nth(int64_t{1}, d), hs, nullptr), al_cons(al_nth(int64_t{2}, d), al_cons(al_nth(int64_t{3}, d), al_cons(xa_cwh_wrap_plain(al_nth(int64_t{4}, d), al_nth(int64_t{9}, d), hs), xa_air_l_def_tail(d, int64_t{5}))))))
          );
        }
      }(), acc)
    );
  }
}

/// Parameter specs with `(kind map)` / `(kind list)` added for verified record / proper-list hypotheses.
[[nodiscard]] AlVal xa_cwh_map_facts(auto ps, auto hs, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto f0 = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto h = al_if(al_is_pair(hs), [&]() { return al_head(hs); }, [&]() { return nullptr; });
    const auto nf = [&]() -> AlVal {
      if (al_truthy(xa_rec_cw_k_p(h))) {
        return al_list("kind", "map");
      } else if (al_equal(h, "plist")) {
        return al_list("kind", "list");
      } else {
        return nullptr;
      }
    }();
    const auto add_p = ((!al_is_null(nf)) &&
      al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      (!(al_truthy(xa_air_h2l_bce_mem_fact_p(nf, f0)))));
    return xa_cwh_map_facts(
      al_tail(ps),
      al_if(al_is_pair(hs), [&]() { return al_tail(hs); }, [&]() { return nullptr; }),
      al_cons(al_if(al_truthy(add_p), [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), al_cons(nf, f0)); }, [&]() { return p; }), acc)
    );
  }
}

/// Single-form body wrapped in one `(if (__xa_plain_vec_p p) ... (__xa_b_error ...))` guard per plain-vector parameter,
/// the synthesized guard shape xa-air-l-s1-plan peels.
[[nodiscard]] AlVal xa_cwh_wrap_plain(auto body, auto rnames, auto hs) {
  if ((!al_is_pair(body)) || (!al_is_null(al_tail(body)))) {
    return body;
  } else {
    return al_list(xa_cwh_wrap_plain_loop(al_head(body), rnames, hs));
  }
}

/// Worker of `xa-cwh-wrap-plain`.
[[nodiscard]] AlVal xa_cwh_wrap_plain_loop(auto core, auto rnames, auto hs) {
  if ((!al_is_pair(rnames)) || (!al_is_pair(hs))) {
    return core;
  } else {
    return xa_cwh_wrap_plain_loop(
      [&]() -> AlVal {
        if (al_truthy(xa_cwh_plain_k_p(al_head(hs))) && al_is_str(al_head(rnames))) {
          return al_list(
            al_sym("if"),
            al_list(al_sym("__xa_plain_vec_p"), al_sym(al_head(rnames))),
            core,
            al_list(al_sym("__xa_b_error"), "Runtime type error\n")
          );
        } else {
          return core;
        }
      }(),
      al_tail(rnames),
      al_tail(hs)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_gvn_val_el_store_p(auto op, auto args, auto valtbl) {
  if (al_equal(op, "l.storex") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_pair(al_tail(al_tail(al_tail(args)))) &&
    al_is_pair(al_tail(al_tail(al_tail(al_tail(args)))))) {
    const auto base = al_nth(int64_t{1}, args);
    const auto idx = al_nth(int64_t{2}, args);
    const auto off = al_nth(int64_t{4}, args);
    return al_and(
      al_eq(xa_air_v_op_tag(base), al_sym("var")),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"),
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) &&
              al_is_int(xa_air_v_op_arg1(off)) &&
              (xa_air_v_op_arg1(off) >= int64_t{11}) &&
              (!(al_eq(xa_air_v_op_tag(idx), al_sym("imm-i")) &&
                al_is_int(xa_air_v_op_arg1(idx)) &&
                (xa_air_v_op_arg1(idx) < int64_t{0}))));
          }
        );
      }
    );
  } else if (al_equal(op, "l.store") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto base = al_nth(int64_t{1}, args);
    const auto off = al_nth(int64_t{2}, args);
    return al_and(
      al_eq(xa_air_v_op_tag(base), al_sym("var")),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"),
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) &&
              al_is_int(xa_air_v_op_arg1(off)) &&
              (xa_air_v_op_arg1(off) >= int64_t{11}));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_gvn_store_keep_key_p(auto k, auto val_el_p, auto valtbl) {
  if (!al_truthy(xa_air_opt_gvn_key_mem_p(k))) {
    return true;
  } else if (!al_truthy(val_el_p)) {
    return nullptr;
  } else if (al_equal(k, "l.tc.load:sandbox")) {
    return true;
  } else if (al_string_eq_at(k, int64_t{0}, "l.load.imm:")) {
    return true;
  } else if (al_string_eq_at(k, int64_t{0}, "l.load:var:-5:i64:")) {
    return true;
  } else if (al_string_eq_at(k, int64_t{0}, "l.load:var:3:i64:") && (al_len(k) > int64_t{17})) {
    return xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(al_sub(k, int64_t{17}, al_len(k)), valtbl));
  } else {
    return nullptr;
  }
}

/// Filter GVN state across a plain store via O(1) safe-pm check + unordered `map-fold` (zero `map-keys` sort).
[[nodiscard]] AlVal xa_air_opt_gvn_filter_store(auto av, auto op, auto args, auto valtbl) {
  const auto m = al_at_c<0>(av);
  const auto spm = xa_air_opt_gvn_av_safe(av);
  if ((al_len(m) == int64_t{0}) || al_eq(al_at_c<0>(spm), m)) {
    return av;
  } else {
    const auto val_el_p = xa_air_opt_gvn_val_el_store_p(op, args, valtbl);
    const auto pm = al_map_fold([=](auto acc, auto k, auto ent) -> AlVal {
      if ((!al_is_null(ent)) && al_truthy(xa_air_opt_gvn_store_keep_key_p(k, val_el_p, valtbl))) {
        return xa_air_opt_pmap_add(acc, k, ent);
      } else {
        return acc;
      }
    }, xa_air_opt_pmap_empty(), m);
    if (al_at_c<2>(pm) == al_len(m)) {
      return av;
    } else {
      return std::vector<AlVal>{al_at_c<0>(pm), al_at_c<1>(pm), al_at_c<2>(pm), spm};
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_kind_ok_p(auto k) {
  return (al_eq(k, al_sym("i64")) ||
    al_eq(k, al_sym("f64")) ||
    al_eq(k, al_sym("i32")) ||
    al_eq(k, al_sym("f32")) ||
    al_eq(k, al_sym("u8")));
}

// local
[[nodiscard]] AlVal xa_air_ptw_kind_str(auto k) {
  if (al_eq(k, al_sym("i64"))) {
    return "i64-vec";
  } else if (al_eq(k, al_sym("f64"))) {
    return "f64-vec";
  } else if (al_eq(k, al_sym("i32"))) {
    return "i32-vec";
  } else if (al_eq(k, al_sym("f32"))) {
    return "f32-vec";
  } else if (al_eq(k, al_sym("u8"))) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_trap_rt_p(auto rtn) {
  return al_and(
    al_is_str(rtn),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(rtn, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return (al_string_eq_at(rtn, int64_t{0}, "rt_err_") ||
            al_string_eq_at(rtn, int64_t{0}, "rt_prim_oob") ||
            al_string_eq_at(rtn, int64_t{0}, "rt_w1d_err_") ||
            al_equal(rtn, "rt_sb_stack_err"));
        }
      );
    }
  );
}

/// Pure read-only zero-alloc-on-return runtime callees safe inside `<fn>__pwf` twins (cannot allocate or trigger GC on
/// any returning path, so the entry `rt_w1d_vec_writable` proof holds; `rt_b_vec_ref` is excluded because raw-f64
/// structs box via `rt_f64_box`; `rt_b_u8_vec_eq_range` never charges sandbox fuel since twin entry proves `sandbox != 2`).
// local
[[nodiscard]] AlVal xa_air_ptw_ro_rt_p(auto rtn) {
  return (al_is_str(rtn) &&
    (al_equal(rtn, "rt_b_u8_vec_ref") ||
      al_equal(rtn, "rt_b_i32_vec_ref") ||
      al_equal(rtn, "rt_b_u8_vec_u16_at") ||
      al_equal(rtn, "rt_b_u8_vec_u32_at") ||
      al_equal(rtn, "rt_b_u8_vec_u56_at") ||
      al_equal(rtn, "rt_b_char_code_at") ||
      al_equal(rtn, "rt_b_u8_vec_eq_range") ||
      al_equal(rtn, "rt_b_car") ||
      al_equal(rtn, "rt_b_cdr")));
}

// local
[[nodiscard]] AlVal xa_air_ptw_fbip_rt_p(auto rtn) {
  const auto k = xa_air_pwf_rt_kind(rtn);
  return al_and((!al_is_null(k)), [&]() -> AlVal { return xa_air_ptw_kind_ok_p(k); });
}

// local
[[nodiscard]] AlVal xa_air_ptw_sites_kind_ok_p(auto sites) {
  if (al_is_null(sites)) {
    return true;
  } else if (!(al_truthy(xa_air_ptw_kind_ok_p(al_nth(int64_t{5}, al_head(sites)))))) {
    return nullptr;
  } else {
    return xa_air_ptw_sites_kind_ok_p(al_tail(sites));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_has_pfx_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_is_str(al_head(ks)) && al_string_eq_at(al_head(ks), int64_t{0}, "ptw_")) {
    return true;
  } else {
    return xa_air_ptw_has_pfx_p(al_tail(ks));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_in_ints_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (x == al_head(xs)) {
    return true;
  } else {
    return xa_air_ptw_in_ints_p(x, al_tail(xs));
  }
}

/// True when every predecessor edge of block `f` originates inside `guards` (making `f` 100% dead in `<fn>__pwf`).
// local
[[nodiscard]] AlVal xa_air_ptw_fpreds_all_guards_p(auto es, auto guards) {
  if (al_is_null(es)) {
    return true;
  } else if (!(al_truthy(xa_air_ptw_in_ints_p(al_nth(int64_t{0}, al_head(es)), guards)))) {
    return nullptr;
  } else {
    return xa_air_ptw_fpreds_all_guards_p(al_tail(es), guards);
  }
}

/// Collect fail blocks of `sites` whose every predecessor is in `guards` (dead after PTW skips `guards`).
// local
[[nodiscard]] AlVal xa_air_ptw_collect_deadf(auto sites, auto preds, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    const auto s = al_head(sites);
    const auto f = al_nth(int64_t{3}, s);
    const auto es = al_get(preds, f);
    return xa_air_ptw_collect_deadf(
      al_tail(sites),
      preds,
      al_if((al_is_pair(es) && al_truthy(xa_air_ptw_fpreds_all_guards_p(es, al_nth(int64_t{6}, s)))), [&]() { return al_put(acc, f, true); }, [&]() { return acc; })
    );
  }
}

/// Collect cold 4-inst fbox fail blocks belonging strictly to recognized sites whose vector & kind match.
// local
[[nodiscard]] AlVal xa_air_ptw_collect_fbox(auto sites, auto blocks, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    const auto s = al_head(sites);
    const auto f = al_nth(int64_t{3}, s);
    const auto m = xa_air_ptw_match_fbox_cold(al_vec_ref(blocks, f));
    return xa_air_ptw_collect_fbox(
      al_tail(sites),
      blocks,
      [&]() -> AlVal {
        if ((!al_is_null(m)) &&
          al_eq(al_nth(int64_t{0}, m), al_nth(int64_t{5}, s)) &&
          al_equal(xa_air_pwf_var(al_nth(int64_t{1}, m)), al_nth(int64_t{4}, s))) {
          return al_put(acc, f, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_ovf_alu_p(auto op) {
  return (al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf"));
}

// local
[[nodiscard]] AlVal xa_air_ptw_match_fbox_cold(auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) &&
    al_is_null(xa_air_blk_params(blk)) &&
    (xa_air_v_ninsts(insts) == int64_t{4}) &&
    (!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "jump") &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(insts, int64_t{0});
    const auto i1 = xa_air_v_inst_at(insts, int64_t{1});
    const auto i2 = xa_air_v_inst_at(insts, int64_t{2});
    const auto i3 = xa_air_v_inst_at(insts, int64_t{3});
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto a3 = xa_air_inst_args(i3);
    const auto p0 = xa_air_pwf_dst(i0);
    const auto bx = xa_air_pwf_dst(i2);
    const auto dst = xa_air_pwf_dst(i3);
    const auto rtn = [&]() -> AlVal {
      if (al_equal(xa_air_pwf_op(i3), "call.rt") &&
        (xa_list_len(a3) == int64_t{4}) &&
        (!al_is_null(dst))) {
        return xa_air_v_callee_name(a3);
      } else {
        return nullptr;
      }
    }();
    const auto kind = [&]() -> AlVal {
      if (al_equal(rtn, "rt_fbip_f64_vec_set")) {
        return al_sym("f64");
      } else if (al_equal(rtn, "rt_fbip_f32_vec_set")) {
        return al_sym("f32");
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(kind)) &&
      (!al_is_null(p0)) &&
      (!al_is_null(bx)) &&
      al_is_null(xa_air_inst_attrs(i0)) &&
      al_is_null(xa_air_inst_attrs(i1)) &&
      al_is_null(xa_air_inst_attrs(i2)) &&
      al_is_null(xa_air_inst_attrs(i3)) &&
      al_equal(xa_air_pwf_op(i0), "l.alloc") &&
      al_equal(a0, sexp(sexp(al_sym("imm-i"), int64_t{16}), sexp(al_sym("imm-i"), int64_t{4312}))) &&
      al_equal(xa_air_pwf_op(i1), "l.store") &&
      (xa_list_len(a1) == int64_t{4}) &&
      al_equal(al_nth(int64_t{0}, a1), sexp(al_sym("imm-type"), "f64")) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{1}, a1)), p0) &&
      al_equal(al_nth(int64_t{2}, a1), sexp(al_sym("imm-i"), int64_t{8})) &&
      al_equal(xa_air_pwf_op(i2), "l.tag") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{0}, a2)), p0) &&
      al_equal(al_nth(int64_t{1}, a2), sexp(al_sym("imm-i"), int64_t{5})) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{3}, a3)), bx)) {
      return al_list(
        kind,
        al_nth(int64_t{1}, a3),
        al_nth(int64_t{2}, a3),
        al_nth(int64_t{3}, a1),
        dst,
        xa_air_v_op_arg1(al_head(targs)),
        xa_air_v_op_arg2(al_head(targs)),
        p0,
        bx
      );
    } else {
      return nullptr;
    }
  }
}

/// Scan instructions of one block for strict no-alloc/no-GC/no-sandbox eligibility; returns (ok . callees).
/// Direct calls are tagged `'call`; tailcalls are tagged `'tc` in `xa-air-ptw-scan-blks`.
// local
[[nodiscard]] AlVal xa_air_ptw_scan_insts(auto insts, auto i, auto n, auto callees) {
  if (i >= n) {
    return al_cons(true, callees);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_air_pwf_safe_inst_p(ins)) || al_truthy(xa_air_ptw_ovf_alu_p(op))) {
      return xa_air_ptw_scan_insts(insts, al_fx_add(i, int64_t{1}), n, callees);
    } else if (al_equal(op, "call.rt")) {
      const auto rtn = xa_air_v_callee_name(args);
      if (al_truthy(xa_air_ptw_trap_rt_p(rtn)) ||
        al_truthy(xa_air_ptw_fbip_rt_p(rtn)) ||
        al_truthy(xa_air_ptw_ro_rt_p(rtn))) {
        return xa_air_ptw_scan_insts(insts, al_fx_add(i, int64_t{1}), n, callees);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof"))))) {
      return xa_air_ptw_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_cons(al_sym("call"), al_cons(al_str(xa_air_v_op_arg1(al_head(args))), al_tail(args))), callees)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Scan all blocks of fn for no-alloc/no-GC eligibility (`deadf` & cold fbox blocks are replaced in `<fn>__pwf`).
// local
[[nodiscard]] AlVal xa_air_ptw_scan_blks(auto blocks, auto b, auto nb, auto deadf, auto fboxm, auto callees) {
  if (b >= nb) {
    return al_cons(true, callees);
  } else if (al_has(deadf, b) || al_has(fboxm, b)) {
    return xa_air_ptw_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, deadf, fboxm, callees);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto ir = xa_air_ptw_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), callees);
      if (!al_truthy(al_head(ir))) {
        return al_cons(nullptr, nullptr);
      } else if (al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")) {
        return xa_air_ptw_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, deadf, fboxm, al_tail(ir));
      } else if (al_equal(top, "tailcall") &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(term), "wproof"))))) {
        return xa_air_ptw_scan_blks(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          deadf,
          fboxm,
          al_cons(al_cons(al_sym("tc"), al_cons(al_str(xa_air_v_op_arg1(al_head(targs))), al_tail(targs))), al_tail(ir))
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_has_loop_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else {
    return xa_air_ptw_has_loop_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_sites_kind(auto sites, auto k) {
  if (al_is_null(sites)) {
    return k;
  } else {
    const auto sk = al_nth(int64_t{5}, al_head(sites));
    if (al_is_null(k)) {
      return xa_air_ptw_sites_kind(al_tail(sites), sk);
    } else if (al_eq(k, sk)) {
      return xa_air_ptw_sites_kind(al_tail(sites), k);
    } else {
      return al_sym("mix");
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_all_names(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_ptw_all_names(al_tail(fns), al_put(acc, xa_air_fn_name(al_head(fns)), true));
  }
}

/// Analyze one function into `#(fn plist avail-ps kind sites callees blkidx rr preds deadf)` or nil.
// local
[[nodiscard]] AlVal xa_air_ptw_analyze_fn(auto fn, auto all_names) {
  const auto fname = xa_air_fn_name(fn);
  const auto flen = al_len(fname);
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto elig = al_and(
    (nb >= int64_t{2}),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(attrs, "loop-opt"),
        [&]() -> AlVal {
          return ((!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "acr-preempt")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-calls")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) &&
            (!((flen >= int64_t{5}) && al_string_eq_at(fname, al_fx_sub(flen, int64_t{5}), "__pwf"))) &&
            (!(al_has(all_names, al_cat(fname, "__pwf")))) &&
            (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_blkidx(fn))))) &&
            (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_valtbl(fn))))));
        }
      );
    }
  );
  if (!al_truthy(elig)) {
    return nullptr;
  } else {
    const auto vps = xa_air_ptw_pick_params(
      xa_air_blk_params(al_at_c<0>(blocks)),
      int64_t{0},
      int64_t{2},
      nullptr
    );
    if (al_is_null(vps)) {
      return nullptr;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto cfg = xa_air_pwf_cfg(blocks, int64_t{0}, nb, blkidx, AlMap{}, AlMap{});
      const auto preds = al_head(cfg);
      const auto defs = xa_air_pwf_defs(blocks, int64_t{0}, nb, nullptr, int64_t{0}, AlMap{});
      const auto uses = xa_air_pwf_uses(blocks, int64_t{0}, nb, AlMap{});
      const auto sites = xa_air_pwf_sites(blocks, int64_t{0}, nb, preds, defs, uses, blkidx, nullptr);
      if (!al_truthy(xa_air_ptw_sites_kind_ok_p(sites))) {
        return nullptr;
      } else {
        const auto sk = xa_air_ptw_sites_kind(sites, nullptr);
        if (al_eq(sk, al_sym("mix"))) {
          return nullptr;
        } else {
          const auto deadf = xa_air_ptw_collect_deadf(sites, preds, AlMap{});
          const auto fboxm = xa_air_ptw_collect_fbox(sites, blocks, AlMap{});
          const auto sr = xa_air_ptw_scan_blks(blocks, int64_t{0}, nb, deadf, fboxm, nullptr);
          if (!al_truthy(al_head(sr))) {
            return nullptr;
          } else {
            const auto rr = xa_air_opt_blks_rpo(blocks, blkidx);
            const auto p1 = al_list(al_head(vps));
            const auto p2 = al_if(al_is_pair(al_tail(vps)), [&]() { return al_list(al_head(al_tail(vps))); }, [&]() { return nullptr; });
            const auto plist = [&]() -> AlVal {
              if (al_is_null(sites) || al_list_empty(p2)) {
                return p1;
              } else if (al_truthy(xa_air_ptw_local_sites_ok_p(al_head(rr), blocks, preds, deadf, sites, p1, sk))) {
                return p1;
              } else if (al_truthy(xa_air_ptw_local_sites_ok_p(al_head(rr), blocks, preds, deadf, sites, p2, sk))) {
                return p2;
              } else {
                return vps;
              }
            }();
            return std::vector<AlVal>{fn, plist, vps, sk, sites, al_tail(sr), blkidx, rr, preds, deadf};
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_collect(auto fns, auto all_names, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto r = xa_air_ptw_analyze_fn(al_head(fns), all_names);
    return xa_air_ptw_collect(
      al_tail(fns),
      all_names,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_put(acc, xa_air_fn_name(al_head(fns)), r); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_prop_kind_callees(auto cs, auto cands, auto k, auto maxnp) {
  if (al_is_null(cs)) {
    return al_cons(k, maxnp);
  } else {
    const auto cn = al_head(al_tail(al_head(cs)));
    const auto cr = al_get(cands, cn);
    const auto ck = al_if(al_is_null(cr), [&]() { return nullptr; }, [&]() { return al_at_c<3>(cr); });
    const auto cnp = al_if(al_is_null(cr), [&]() { return int64_t{1}; }, [&]() { return xa_list_len(al_at_c<1>(cr)); });
    const auto nnp = al_if((cnp > maxnp), [&]() { return cnp; }, [&]() { return maxnp; });
    if (al_is_null(ck)) {
      return xa_air_ptw_prop_kind_callees(al_tail(cs), cands, k, nnp);
    } else if (al_is_null(k)) {
      return xa_air_ptw_prop_kind_callees(al_tail(cs), cands, ck, nnp);
    } else if (al_eq(k, ck)) {
      return xa_air_ptw_prop_kind_callees(al_tail(cs), cands, k, nnp);
    } else {
      return al_cons(al_sym("mix"), nnp);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_prop_kinds_step(auto ks, auto cands, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(cands, chg);
  } else {
    const auto nm = al_head(ks);
    const auto r = al_get(cands, nm);
    const auto k0 = al_at_c<3>(r);
    const auto pl0 = al_at_c<1>(r);
    const auto vps = al_at_c<2>(r);
    const auto pr = xa_air_ptw_prop_kind_callees(al_at_c<5>(r), cands, k0, xa_list_len(pl0));
    const auto nk = al_head(pr);
    const auto nnp = al_tail(pr);
    const auto new_k = al_if((al_is_null(k0) && (!al_is_null(nk)) && (!(al_eq(nk, al_sym("mix"))))), [&]() { return nk; }, [&]() { return k0; });
    const auto new_pl = xa_air_ptw_infer_caller_pl(al_at_c<5>(r), cands, vps, pl0, al_at_c<4>(r), nnp);
    if ((!(al_eq(new_k, k0))) || (!(al_equal(new_pl, pl0)))) {
      return xa_air_ptw_prop_kinds_step(
        al_tail(ks),
        al_put(cands, nm, std::vector<AlVal>{
          al_at_c<0>(r),
          new_pl,
          vps,
          new_k,
          al_at_c<4>(r),
          al_at_c<5>(r),
          al_at_c<6>(r),
          al_at_c<7>(r),
          al_at_c<8>(r),
          al_at_c<9>(r),
        }),
        true
      );
    } else {
      return xa_air_ptw_prop_kinds_step(al_tail(ks), cands, chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_prop_kinds(auto cands, auto rounds) {
  if (rounds <= int64_t{0}) {
    return cands;
  } else {
    const auto pr = xa_air_ptw_prop_kinds_step(al_map_keys(cands), cands, nullptr);
    if (al_truthy(al_tail(pr))) {
      return xa_air_ptw_prop_kinds(al_head(pr), al_fx_sub(rounds, int64_t{1}));
    } else {
      return al_head(pr);
    }
  }
}

/// Direct `call` callees must be in `cands` without external tailcall exits, or in `ro-fns`; `tailcall` may exit anywhere.
// local
[[nodiscard]] AlVal xa_air_ptw_callees_in_p(auto cs, auto cands, auto ro_fns, auto ext_tc) {
  if (al_is_null(cs)) {
    return true;
  } else {
    const auto c = al_head(cs);
    const auto tag = al_head(c);
    const auto cn = al_head(al_tail(c));
    if (al_eq(tag, al_sym("tc"))) {
      return xa_air_ptw_callees_in_p(al_tail(cs), cands, ro_fns, ext_tc);
    } else if ((al_has(cands, cn) && (!(al_has(ext_tc, cn)))) || al_has(ro_fns, cn)) {
      return xa_air_ptw_callees_in_p(al_tail(cs), cands, ro_fns, ext_tc);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_prune_callees(auto ks, auto cands, auto ro_fns, auto ext_tc, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(cands, chg);
  } else {
    const auto nm = al_head(ks);
    const auto r = al_get(cands, nm);
    if ((!al_is_null(al_at_c<3>(r))) &&
      al_truthy(xa_air_ptw_callees_in_p(al_at_c<5>(r), cands, ro_fns, ext_tc))) {
      return xa_air_ptw_prune_callees(al_tail(ks), cands, ro_fns, ext_tc, chg);
    } else {
      return xa_air_ptw_prune_callees(al_tail(ks), al_del(cands, nm), ro_fns, ext_tc, true);
    }
  }
}

/// True when every required writable param `(idx . _)` in `plist` has its call-site arg proven of kind `sk` in `st`.
/// For multi-param twins (`multi-p`), requires every writable arg to carry a non-nil, pairwise-distinct object provenance
/// root (so `v` and `v2 = l.copy v`, or unknown-origin call returns, cannot bypass disjointness on twin-to-twin calls).
// local
[[nodiscard]] AlVal xa_air_ptw_call_args_ok_loop(auto plist, auto cargs, auto st, auto sk, auto multi_p, auto seen) {
  if (al_is_null(plist)) {
    return true;
  } else {
    const auto ca = al_nth(al_head(al_head(plist)), cargs);
    const auto cv = al_if(al_is_null(ca), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(ca); });
    const auto ve = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return al_get(st, cv); });
    const auto vr = xa_air_ptw_vroot(ve);
    if ((!al_is_null(cv)) &&
      al_eq(xa_air_ptw_vk(ve), sk) &&
      ((!al_truthy(multi_p)) || ((!al_is_null(vr)) && (!(al_has(seen, vr)))))) {
      return xa_air_ptw_call_args_ok_loop(
        al_tail(plist),
        cargs,
        st,
        sk,
        multi_p,
        al_if(al_truthy(multi_p), [&]() { return al_put(seen, vr, true); }, [&]() { return seen; })
      );
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_air_ptw_call_args_ok_p(auto plist, auto cargs, auto st, auto sk) {
  return xa_air_ptw_call_args_ok_loop(
    plist,
    cargs,
    st,
    sk,
    (al_is_pair(plist) && al_is_pair(al_tail(plist))),
    AlMap{}
  );
}

// local
[[nodiscard]] AlVal xa_air_ptw_xfer_insts(auto insts, auto i, auto n, auto st, auto cands, auto ro_fns, auto retp) {
  if (i >= n) {
    return al_cons(true, st);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = [&]() -> AlVal {
        if (al_is_null(dst)) {
          return st;
        } else if (al_is_null(vk)) {
          return xa_air_pwf_kill(st, dst);
        } else {
          return al_put(st, dst, vk);
        }
      }();
      return xa_air_ptw_xfer_insts(insts, al_fx_add(i, int64_t{1}), n, st1, cands, ro_fns, retp);
    } else if (al_equal(op, "call")) {
      const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto cr = al_get(cands, cn);
      if (!al_is_null(cr)) {
        if (!(al_truthy(xa_air_ptw_call_args_ok_p(al_at_c<1>(cr), al_tail(args), st, al_at_c<3>(cr))))) {
          return al_cons(nullptr, st);
        } else {
          const auto rk = al_get(retp, cn);
          const auto st1 = [&]() -> AlVal {
            if (al_is_null(dst)) {
              return st;
            } else if (al_is_null(rk)) {
              return xa_air_pwf_kill(st, dst);
            } else {
              return al_put(st, dst, al_cons(rk, nullptr));
            }
          }();
          return xa_air_ptw_xfer_insts(insts, al_fx_add(i, int64_t{1}), n, st1, cands, ro_fns, retp);
        }
      } else if (al_has(ro_fns, cn)) {
        return xa_air_ptw_xfer_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
          cands,
          ro_fns,
          retp
        );
      } else {
        return al_cons(nullptr, st);
      }
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto ok = ((!al_is_null(v)) && al_eq(xa_air_ptw_vk(ve), fk));
      if (!al_truthy(ok)) {
        return al_cons(nullptr, st);
      } else {
        const auto st1 = al_if(al_is_null(dst), [&]() { return st; }, [&]() { return al_put(st, dst, ve); });
        return xa_air_ptw_xfer_insts(insts, al_fx_add(i, int64_t{1}), n, st1, cands, ro_fns, retp);
      }
    } else {
      return xa_air_ptw_xfer_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
        cands,
        ro_fns,
        retp
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_kill_dsts(auto ds, auto st) {
  if (al_is_null(ds)) {
    return st;
  } else {
    return xa_air_ptw_kill_dsts(al_tail(ds), xa_air_pwf_kill(st, xa_air_v_dst_name(al_head(ds))));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_meet_two(auto ks, auto m1, auto m2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto mv = xa_air_ptw_meet_val(al_get(m1, k), al_get(m2, k));
    return xa_air_ptw_meet_two(
      al_tail(ks),
      m1,
      m2,
      al_if(al_is_null(mv), [&]() { return acc; }, [&]() { return al_put(acc, k, mv); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_join_edges(auto es, auto exits, auto params, auto pacc, auto st_acc, auto first_p, auto strict_p, auto deadf) {
  if (al_is_null(es)) {
    return al_cons(st_acc, pacc);
  } else {
    const auto e = al_head(es);
    const auto pr = al_nth(int64_t{0}, e);
    if (al_has(deadf, pr)) {
      return xa_air_ptw_join_edges(
        al_tail(es),
        exits,
        params,
        pacc,
        st_acc,
        first_p,
        strict_p,
        deadf
      );
    } else {
      const auto pst0 = al_get(exits, pr);
      if (al_is_null(pst0) && (!al_truthy(strict_p))) {
        return xa_air_ptw_join_edges(
          al_tail(es),
          exits,
          params,
          pacc,
          st_acc,
          first_p,
          strict_p,
          deadf
        );
      } else {
        const auto pst = al_if(al_is_null(pst0), [&]() { return AlMap{}; }, [&]() { return pst0; });
        const auto nst = al_if(al_truthy(first_p), [&]() { return pst; }, [&]() { return xa_air_ptw_meet_two(al_map_keys(st_acc), st_acc, pst, AlMap{}); });
        const auto eargs = al_nth(int64_t{2}, e);
        const auto np = xa_air_ptw_join_pargs(params, eargs, pst, pacc, first_p, int64_t{0});
        return xa_air_ptw_join_edges(al_tail(es), exits, params, np, nst, nullptr, strict_p, deadf);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_join_pargs(auto params, auto eargs, auto pst, auto pacc, auto first_p, auto idx) {
  if (al_is_null(params) || al_is_null(eargs)) {
    return pacc;
  } else {
    const auto pn = xa_air_v_param_name(al_head(params));
    const auto av = xa_air_pwf_var(al_head(eargs));
    const auto ak = al_if(al_is_null(av), [&]() { return nullptr; }, [&]() { return al_get(pst, av); });
    const auto mv = al_if(al_truthy(first_p), [&]() { return ak; }, [&]() { return xa_air_ptw_meet_val(al_get(pacc, pn), ak); });
    const auto np = al_if(al_is_null(mv), [&]() { return xa_air_pwf_kill(pacc, pn); }, [&]() { return al_put(pacc, pn, mv); });
    return xa_air_ptw_join_pargs(
      al_tail(params),
      al_tail(eargs),
      pst,
      np,
      first_p,
      al_fx_add(idx, int64_t{1})
    );
  }
}

/// Remove every block parameter name from `st` before merging incoming edge-argument provenance.
// local
[[nodiscard]] AlVal xa_air_ptw_kill_params(auto params, auto st) {
  if (al_is_null(params)) {
    return st;
  } else {
    return xa_air_ptw_kill_params(
      al_tail(params),
      xa_air_pwf_kill(st, xa_air_v_param_name(al_head(params)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_merge_params(auto ks, auto pm, auto st) {
  if (al_is_null(ks)) {
    return st;
  } else {
    return xa_air_ptw_merge_params(
      al_tail(ks),
      pm,
      al_put(st, al_head(ks), al_get(pm, al_head(ks)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_walk_pass(auto rpo, auto blocks, auto preds, auto deadf, auto cands, auto ro_fns, auto retp, auto exits, auto entry_st, auto strict_p, auto ok_p, auto ret_k, auto ret_seen) {
  if (al_is_null(rpo) || (!al_truthy(ok_p))) {
    return al_list(ok_p, exits, ret_k, ret_seen);
  } else {
    const auto b = al_head(rpo);
    if (al_has(deadf, b)) {
      return xa_air_ptw_walk_pass(
        al_tail(rpo),
        blocks,
        preds,
        deadf,
        cands,
        ro_fns,
        retp,
        exits,
        entry_st,
        strict_p,
        ok_p,
        ret_k,
        ret_seen
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto es = al_get(preds, b);
      const auto bps = xa_air_blk_params(blk);
      const auto st0 = [&]() -> AlVal {
        if ((b == int64_t{0}) && al_is_null(es)) {
          return entry_st;
        } else if (b == int64_t{0}) {
          return al_tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, AlMap{}, nullptr, strict_p, deadf));
        } else {
          const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, strict_p, deadf);
          return xa_air_ptw_merge_params(
            al_map_keys(al_tail(jr)),
            al_tail(jr),
            xa_air_ptw_kill_params(bps, al_head(jr))
          );
        }
      }();
      const auto insts = xa_air_blk_insts(blk);
      const auto xr = xa_air_ptw_xfer_insts(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        st0,
        cands,
        ro_fns,
        retp
      );
      if (!al_truthy(al_head(xr))) {
        return al_list(nullptr, exits, nullptr, nullptr);
      } else {
        const auto st1 = al_tail(xr);
        const auto term = xa_air_blk_term(blk);
        const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
        const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
        if (al_equal(top, "tailcall")) {
          const auto cn = al_str(xa_air_v_op_arg1(al_head(targs)));
          const auto cr = al_get(cands, cn);
          const auto tok = al_if(al_is_null(cr), [&]() { return true; }, [&]() { return xa_air_ptw_call_args_ok_p(al_at_c<1>(cr), al_tail(targs), st1, al_at_c<3>(cr)); });
          const auto rk = al_if(((!al_is_null(cr)) && al_truthy(tok)), [&]() { return al_get(retp, cn); }, [&]() { return nullptr; });
          const auto nrk = [&]() -> AlVal {
            if (!al_truthy(ret_seen)) {
              return rk;
            } else if (al_eq(ret_k, rk)) {
              return ret_k;
            } else {
              return nullptr;
            }
          }();
          return xa_air_ptw_walk_pass(
            al_tail(rpo),
            blocks,
            preds,
            deadf,
            cands,
            ro_fns,
            retp,
            al_put(exits, b, st1),
            entry_st,
            strict_p,
            tok,
            nrk,
            true
          );
        } else if (al_equal(top, "ret")) {
          const auto rv = al_if((al_is_pair(targs) && al_is_null(al_tail(targs))), [&]() { return xa_air_pwf_var(al_head(targs)); }, [&]() { return nullptr; });
          const auto rk = al_if(al_is_null(rv), [&]() { return nullptr; }, [&]() { return xa_air_ptw_vk(al_get(st1, rv)); });
          const auto nrk = [&]() -> AlVal {
            if (!al_truthy(ret_seen)) {
              return rk;
            } else if (al_eq(ret_k, rk)) {
              return ret_k;
            } else {
              return nullptr;
            }
          }();
          return xa_air_ptw_walk_pass(
            al_tail(rpo),
            blocks,
            preds,
            deadf,
            cands,
            ro_fns,
            retp,
            al_put(exits, b, st1),
            entry_st,
            strict_p,
            true,
            nrk,
            true
          );
        } else {
          return xa_air_ptw_walk_pass(
            al_tail(rpo),
            blocks,
            preds,
            deadf,
            cands,
            ro_fns,
            retp,
            al_put(exits, b, st1),
            entry_st,
            strict_p,
            true,
            ret_k,
            ret_seen
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_sites_ok_p(auto sites, auto exits) {
  if (al_is_null(sites)) {
    return true;
  } else {
    const auto s = al_head(sites);
    const auto st = al_get(exits, al_nth(int64_t{0}, s));
    if ((!al_is_null(st)) &&
      al_eq(xa_air_ptw_vk(al_get(st, al_nth(int64_t{4}, s))), al_nth(int64_t{5}, s))) {
      return xa_air_ptw_sites_ok_p(al_tail(sites), exits);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_verify_fp(auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto cands, auto ro_fns, auto retp, auto est, auto exits, auto prev_exits, auto rounds) {
  if (rounds <= int64_t{0}) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto pr = xa_air_ptw_walk_pass(
      rpo,
      blocks,
      preds,
      deadf,
      cands,
      ro_fns,
      retp,
      exits,
      est,
      (!al_is_null(prev_exits)),
      true,
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{0}, pr)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto nex = al_nth(int64_t{1}, pr);
      if ((!al_is_null(prev_exits)) && al_equal(nex, prev_exits)) {
        if (al_truthy(xa_air_ptw_sites_ok_p(sites, nex))) {
          return al_list(true, al_nth(int64_t{2}, pr), nex);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else {
        return xa_air_ptw_verify_fp(
          rpo,
          blocks,
          preds,
          deadf,
          sites,
          cands,
          ro_fns,
          retp,
          est,
          nex,
          nex,
          al_fx_sub(rounds, int64_t{1})
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_verify_rec(auto rec, auto cands, auto ro_fns, auto retp) {
  const auto fn = al_at_c<0>(rec);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto rpo = al_head(al_at_c<7>(rec));
  const auto preds = al_at_c<8>(rec);
  const auto deadf = al_at_c<9>(rec);
  const auto sites = al_at_c<4>(rec);
  const auto est = xa_air_ptw_seed_est(al_at_c<1>(rec), al_at_c<3>(rec), AlMap{});
  return xa_air_ptw_verify_fp(
    rpo,
    blocks,
    preds,
    deadf,
    sites,
    cands,
    ro_fns,
    retp,
    est,
    AlMap{},
    nullptr,
    int64_t{16}
  );
}

// local
[[nodiscard]] AlVal xa_air_ptw_gfp_step(auto ks, auto cands, auto ro_fns, auto retp, auto ncands, auto nretp, auto chg) {
  if (al_is_null(ks)) {
    return al_list(ncands, nretp, chg);
  } else {
    const auto nm = al_head(ks);
    const auto r = al_get(cands, nm);
    const auto vr = xa_air_ptw_verify_rec(r, cands, ro_fns, retp);
    if (!al_truthy(al_head(vr))) {
      return xa_air_ptw_gfp_step(
        al_tail(ks),
        cands,
        ro_fns,
        retp,
        al_del(ncands, nm),
        xa_air_pwf_kill(nretp, nm),
        true
      );
    } else {
      const auto old_rk = al_get(retp, nm);
      const auto new_rk = al_nth(int64_t{1}, vr);
      const auto rk_chg = (!(al_eq(old_rk, new_rk)));
      const auto nr2 = al_if(al_is_null(new_rk), [&]() { return xa_air_pwf_kill(nretp, nm); }, [&]() { return al_put(nretp, nm, new_rk); });
      return xa_air_ptw_gfp_step(
        al_tail(ks),
        cands,
        ro_fns,
        retp,
        ncands,
        nr2,
        al_or(chg, [&]() -> AlVal { return rk_chg; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_init_retp(auto ks, auto cands, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto nm = al_head(ks);
    const auto r = al_get(cands, nm);
    const auto rets = xa_air_fn_rets(al_at_c<0>(r));
    return xa_air_ptw_init_retp(
      al_tail(ks),
      cands,
      al_if((al_is_pair(rets) && al_is_null(al_tail(rets)) && al_equal(al_str(al_head(rets)), "val")), [&]() { return al_put(acc, nm, al_at_c<3>(r)); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_gfp_pair(auto cands, auto ro_fns, auto retp, auto rounds) {
  if (al_len(cands) == int64_t{0}) {
    return al_cons(cands, retp);
  } else if (rounds <= int64_t{0}) {
    return al_cons(AlMap{}, AlMap{});
  } else {
    const auto ext_tc = xa_air_ptw_ext_tc_set(cands, ro_fns, AlMap{}, int64_t{16});
    const auto p0 = xa_air_ptw_prune_callees(al_map_keys(cands), cands, ro_fns, ext_tc, nullptr);
    const auto c1 = al_head(p0);
    const auto st = xa_air_ptw_gfp_step(al_map_keys(c1), c1, ro_fns, retp, c1, retp, al_tail(p0));
    if (al_truthy(al_nth(int64_t{2}, st))) {
      return xa_air_ptw_gfp_pair(
        al_nth(int64_t{0}, st),
        ro_fns,
        al_nth(int64_t{1}, st),
        al_fx_sub(rounds, int64_t{1})
      );
    } else {
      return al_cons(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_called_set(auto ks, auto cands, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_ptw_called_set(
      al_tail(ks),
      cands,
      xa_air_ptw_add_cs(al_at_c<5>(al_get(cands, al_head(ks))), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_add_cs(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xa_air_ptw_add_cs(al_tail(cs), al_put(acc, al_head(al_tail(al_head(cs))), true));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_select_twins(auto ks, auto cands, auto called, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto nm = al_head(ks);
    const auto r = al_get(cands, nm);
    const auto fn = al_at_c<0>(r);
    const auto blks = xa_air_fn_blocks(fn);
    const auto worth = al_or(
      al_has(called, nm),
      [&]() -> AlVal {
        return al_or(
          al_is_pair(al_at_c<5>(r)),
          [&]() -> AlVal {
            return xa_air_ptw_has_loop_p(blks, int64_t{0}, al_len(blks));
          }
        );
      }
    );
    return xa_air_ptw_select_twins(
      al_tail(ks),
      cands,
      called,
      al_if(al_truthy(worth), [&]() { return al_put(acc, nm, r); }, [&]() { return acc; })
    );
  }
}

/// Inline a cold 1-inst `rt_fbip_{i32,u8}_vec_set` fallback block inside `<fn>__pwf` into zero-alloc `nogc` AIR-L
/// matching `rt_fbip_i32_vec_set` (lines 1640-1658) and `rt_fbip_u8_vec_set` (lines 2021-2038) bit-for-bit.
// local
[[nodiscard]] AlVal xa_air_ptw_nm(auto s, auto fs) {
  return al_cat("ptw_", al_cat(s, al_cat("_", fs)));
}

/// Count occurrences of `(var vnm)` inside flat operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_ptw_count_var_ops(auto ops, auto vnm, auto n) {
  if (al_is_null(ops)) {
    return n;
  } else {
    return xa_air_ptw_count_var_ops(
      al_tail(ops),
      vnm,
      al_if(al_equal(xa_air_pwf_var(al_head(ops)), vnm), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Return the integer use count of SSA name `vnm` in `uses`, or 0 when absent.
// local
[[nodiscard]] AlVal xa_air_ptw_use_cnt(auto uses, auto vnm) {
  const auto c = al_get(uses, vnm);
  if (al_is_null(c)) {
    return int64_t{0};
  } else {
    return c;
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_expand_cold_fbip(auto blk, auto b, auto sk, auto b_st, auto uses) {
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) &&
    al_is_null(xa_air_blk_params(blk)) &&
    (xa_air_v_ninsts(insts) == int64_t{1}) &&
    (!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "jump") &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, int64_t{0});
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    const auto rtn = [&]() -> AlVal {
      if (al_equal(xa_air_pwf_op(ins), "call.rt") &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        (xa_list_len(args) == int64_t{4}) &&
        (!al_is_null(dst))) {
        return xa_air_v_callee_name(args);
      } else {
        return nullptr;
      }
    }();
    const auto is_i32 = (al_eq(sk, al_sym("i32")) && al_equal(rtn, "rt_fbip_i32_vec_set"));
    const auto is_u8 = (al_eq(sk, al_sym("u8")) && al_equal(rtn, "rt_fbip_u8_vec_set"));
    const auto vnm = al_if((al_truthy(is_i32) || al_truthy(is_u8)), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    const auto jops = xa_air_v_op_arg2(al_head(targs));
    if (!((al_truthy(is_i32) || al_truthy(is_u8)) &&
      (!al_is_null(vnm)) &&
      (!al_is_null(b_st)) &&
      al_eq(xa_air_ptw_vk(al_get(b_st, vnm)), sk) &&
      (xa_air_ptw_use_cnt(uses, dst) == xa_air_ptw_count_var_ops(jops, dst, int64_t{0})))) {
      return nullptr;
    } else {
      const auto v_op = al_nth(int64_t{1}, args);
      const auto idx_op = al_nth(int64_t{2}, args);
      const auto val_op = al_nth(int64_t{3}, args);
      const auto jbn = xa_air_v_op_arg1(al_head(targs));
      const auto jargs = xa_air_opt_subst_ops(jops, al_put(AlMap{}, dst, v_op), nullptr);
      const auto fs = al_str(b);
      const auto b_idx = xa_air_ptw_nm("idx", fs);
      const auto b_neg = xa_air_ptw_nm("neg", fs);
      const auto b_cv = xa_air_ptw_nm("cv", fs);
      const auto b_nv = xa_air_ptw_nm("nv", fs);
      const auto b_rg = xa_air_ptw_nm("rg", fs);
      const auto b_st_2 = xa_air_ptw_nm("st", fs);
      const auto b_oob = xa_air_ptw_nm("oob", fs);
      const auto b_ti = xa_air_ptw_nm("ti", fs);
      const auto b_rng = xa_air_ptw_nm("rng", fs);
      const auto v_wi = xa_air_ptw_nm("wi", fs);
      const auto v_itg = xa_air_ptw_nm("itg", fs);
      const auto v_iok = xa_air_ptw_nm("iok", fs);
      const auto v_i = xa_air_ptw_nm("i", fs);
      const auto v_n = xa_air_ptw_nm("n", fs);
      const auto v_ic = xa_air_ptw_nm("ic", fs);
      const auto v_i2 = xa_air_ptw_nm("i2", fs);
      const auto v_lt0 = xa_air_ptw_nm("lt0", fs);
      const auto v_u2 = xa_air_ptw_nm("u2", fs);
      const auto v_ok2 = xa_air_ptw_nm("ok2", fs);
      const auto v_bi = xa_air_ptw_nm("bi", fs);
      const auto v_wv = xa_air_ptw_nm("wv", fs);
      const auto v_vtg = xa_air_ptw_nm("vtg", fs);
      const auto v_vok = xa_air_ptw_nm("vok", fs);
      const auto v_big = xa_air_ptw_nm("big", fs);
      const auto v_iv = xa_air_ptw_nm("iv", fs);
      const auto v_tr = xa_air_ptw_nm("tr", fs);
      const auto v_sx = xa_air_ptw_nm("sx", fs);
      const auto v_rok = xa_air_ptw_nm("rok", fs);
      const auto b0 = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_wi, "i64")),
              "l.val.bits",
              al_list(idx_op),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_itg, "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{7})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_iok, "b1")),
              "l.eq",
              al_list(al_list(al_sym("var"), v_itg), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_iok),
            al_list(al_sym("blk-ref"), b_idx, nullptr),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b1 = xa_air_mk_blk(
        int64_t{0},
        b_idx,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_i, "i64")),
              "l.sar",
              al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_n, "i64")),
              "l.load",
              al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_ic, "b1")),
              "l.ult",
              al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_ic),
            al_list(al_sym("blk-ref"), b_cv, al_list(al_list(al_sym("var"), v_i))),
            al_list(al_sym("blk-ref"), b_neg, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b2 = xa_air_mk_blk(
        int64_t{0},
        b_neg,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_lt0, "b1")),
              "l.lt",
              al_list(al_list(al_sym("var"), v_i), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_lt0),
            al_list(al_sym("blk-ref"), xa_air_ptw_nm("ng2", fs), nullptr),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b2b = xa_air_mk_blk(
        int64_t{0},
        xa_air_ptw_nm("ng2", fs),
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_i2, "i64")),
              "l.add",
              al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_u2, "b1")),
              "l.ult",
              al_list(al_list(al_sym("var"), v_i2), al_list(al_sym("var"), v_n)),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_u2),
            al_list(al_sym("blk-ref"), b_cv, al_list(al_list(al_sym("var"), v_i2))),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b3 = xa_air_mk_blk(
        int64_t{0},
        b_cv,
        al_list(al_list(v_bi, "i64", nullptr)),
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_wv, "i64")),
              "l.val.bits",
              al_list(val_op),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_vtg, "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{7})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_vok, "b1")),
              "l.eq",
              al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_vok),
            al_list(al_sym("blk-ref"), b_rg, nullptr),
            al_list(al_sym("blk-ref"), b_nv, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b4 = xa_air_mk_blk(
        int64_t{0},
        b_nv,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_big, "b1")),
              "l.eq",
              al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{6})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_big),
            al_list(al_sym("blk-ref"), b_rng, nullptr),
            al_list(al_sym("blk-ref"), b_ti, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b5 = xa_air_mk_blk(
        int64_t{0},
        b_rg,
        nullptr,
        xa_air_list_to_vec(
          [&]() -> AlVal {
            if (al_truthy(is_i32)) {
              return al_list(
                xa_air_mk_inst(
                  al_list(al_list(v_iv, "i64")),
                  "l.sar",
                  al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  al_list(al_list(v_tr, "i32")),
                  "l.trunc",
                  al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  al_list(al_list(v_sx, "i64")),
                  "l.sext",
                  al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), v_tr)),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  al_list(al_list(v_rok, "b1")),
                  "l.eq",
                  al_list(al_list(al_sym("var"), v_sx), al_list(al_sym("var"), v_iv)),
                  nullptr,
                  nullptr,
                  nullptr
                )
              );
            } else {
              return al_list(
                xa_air_mk_inst(
                  al_list(al_list(v_iv, "i64")),
                  "l.sar",
                  al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  al_list(al_list(v_rok, "b1")),
                  "l.ule",
                  al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{255})),
                  nullptr,
                  nullptr,
                  nullptr
                )
              );
            }
          }()
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_rok),
            al_list(al_sym("blk-ref"), b_st_2, nullptr),
            al_list(al_sym("blk-ref"), b_rng, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b6 = xa_air_mk_blk(
        int64_t{0},
        b_st_2,
        nullptr,
        xa_air_list_to_vec(
          [&]() -> AlVal {
            if (al_truthy(is_i32)) {
              return al_list(
                xa_air_mk_inst(
                  nullptr,
                  "l.storex",
                  al_list(
                    al_list(al_sym("imm-type"), "i32"),
                    v_op,
                    al_list(al_sym("var"), v_bi),
                    al_list(al_sym("imm-i"), int64_t{4}),
                    al_list(al_sym("imm-i"), int64_t{11}),
                    al_list(al_sym("var"), v_tr)
                  ),
                  nullptr,
                  nullptr,
                  nullptr
                )
              );
            } else {
              return al_list(
                xa_air_mk_inst(
                  al_list(al_list(v_tr, "i8")),
                  "l.trunc",
                  al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), v_iv)),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  nullptr,
                  "l.storex",
                  al_list(
                    al_list(al_sym("imm-type"), "i8"),
                    v_op,
                    al_list(al_sym("var"), v_bi),
                    al_list(al_sym("imm-i"), int64_t{1}),
                    al_list(al_sym("imm-i"), int64_t{11}),
                    al_list(al_sym("var"), v_tr)
                  ),
                  nullptr,
                  nullptr,
                  nullptr
                )
              );
            }
          }()
        ),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b7 = xa_air_mk_blk(
        int64_t{0},
        b_oob,
        nullptr,
        xa_air_list_to_vec(nullptr),
        xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
        al_list("cold")
      );
      const auto b8 = xa_air_mk_blk(
        int64_t{0},
        b_ti,
        nullptr,
        xa_air_list_to_vec(nullptr),
        xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "int")), nullptr, nullptr),
        al_list("cold")
      );
      const auto b9 = xa_air_mk_blk(
        int64_t{0},
        b_rng,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              nullptr,
              "call.rt",
              al_list(al_list(al_sym("imm-sym"), (al_truthy(is_i32) ? "rt_err_i32_rng" : "rt_err_u8_rng"))),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term("unreachable", nullptr, nullptr, nullptr),
        al_list("cold")
      );
      return al_cons(b0, al_list(b1, b2, b2b, b3, b4, b5, b6, b7, b8, b9));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_expand_cold_fbox(auto blk, auto b, auto sk, auto b_st, auto uses) {
  const auto m = xa_air_ptw_match_fbox_cold(blk);
  const auto vnm = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, m)); });
  if (al_is_null(m) ||
    (!(al_eq(al_nth(int64_t{0}, m), sk))) ||
    al_is_null(vnm) ||
    al_is_null(b_st) ||
    (!(al_eq(xa_air_ptw_vk(al_get(b_st, vnm)), sk))) ||
    (!(xa_air_ptw_use_cnt(uses, al_nth(int64_t{7}, m)) == int64_t{2})) ||
    (!(xa_air_ptw_use_cnt(uses, al_nth(int64_t{8}, m)) == int64_t{1})) ||
    (!(xa_air_ptw_use_cnt(uses, al_nth(int64_t{4}, m)) == xa_air_ptw_count_var_ops(al_nth(int64_t{6}, m), al_nth(int64_t{4}, m), int64_t{0})))) {
    return nullptr;
  } else {
    const auto is_f64 = al_eq(al_nth(int64_t{0}, m), al_sym("f64"));
    const auto v_op = al_nth(int64_t{1}, m);
    const auto idx_op = al_nth(int64_t{2}, m);
    const auto fv_op = al_nth(int64_t{3}, m);
    const auto dst = al_nth(int64_t{4}, m);
    const auto jbn = al_nth(int64_t{5}, m);
    const auto jargs = xa_air_opt_subst_ops(al_nth(int64_t{6}, m), al_put(AlMap{}, dst, v_op), nullptr);
    const auto fs = al_str(b);
    const auto b_idx = xa_air_ptw_nm("fidx", fs);
    const auto b_neg = xa_air_ptw_nm("fneg", fs);
    const auto b_ng2 = xa_air_ptw_nm("fng2", fs);
    const auto b_st_2 = xa_air_ptw_nm("fst", fs);
    const auto b_oob = xa_air_ptw_nm("foob", fs);
    const auto v_wi = xa_air_ptw_nm("fwi", fs);
    const auto v_itg = xa_air_ptw_nm("fitg", fs);
    const auto v_iok = xa_air_ptw_nm("fiok", fs);
    const auto v_i = xa_air_ptw_nm("fi", fs);
    const auto v_n = xa_air_ptw_nm("fn", fs);
    const auto v_ic = xa_air_ptw_nm("fic", fs);
    const auto v_lt0 = xa_air_ptw_nm("flt0", fs);
    const auto v_i2 = xa_air_ptw_nm("fi2", fs);
    const auto v_u2 = xa_air_ptw_nm("fu2", fs);
    const auto v_bi = xa_air_ptw_nm("fbi", fs);
    const auto v_f32 = xa_air_ptw_nm("ff32", fs);
    const auto b0 = xa_air_mk_blk(
      b,
      xa_air_blk_name(blk),
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_wi, "i64")),
            "l.val.bits",
            al_list(idx_op),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_itg, "i64")),
            "l.and",
            al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{7})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_iok, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_itg), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_iok),
          al_list(al_sym("blk-ref"), b_idx, nullptr),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b1 = xa_air_mk_blk(
      int64_t{0},
      b_idx,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_i, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_n, "i64")),
            "l.load",
            al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_ic, "b1")),
            "l.ult",
            al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_ic),
          al_list(al_sym("blk-ref"), b_st_2, al_list(al_list(al_sym("var"), v_i))),
          al_list(al_sym("blk-ref"), b_neg, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b2 = xa_air_mk_blk(
      int64_t{0},
      b_neg,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_lt0, "b1")),
            "l.lt",
            al_list(al_list(al_sym("var"), v_i), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_lt0),
          al_list(al_sym("blk-ref"), b_ng2, nullptr),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b2b = xa_air_mk_blk(
      int64_t{0},
      b_ng2,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_i2, "i64")),
            "l.add",
            al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_u2, "b1")),
            "l.ult",
            al_list(al_list(al_sym("var"), v_i2), al_list(al_sym("var"), v_n)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_u2),
          al_list(al_sym("blk-ref"), b_st_2, al_list(al_list(al_sym("var"), v_i2))),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b3 = xa_air_mk_blk(
      int64_t{0},
      b_st_2,
      al_list(al_list(v_bi, "i64", nullptr)),
      xa_air_list_to_vec(
        [&]() -> AlVal {
          if (al_truthy(is_f64)) {
            return al_list(
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_list(al_sym("imm-type"), "f64"),
                  v_op,
                  al_list(al_sym("var"), v_bi),
                  al_list(al_sym("imm-i"), int64_t{8}),
                  al_list(al_sym("imm-i"), int64_t{11}),
                  fv_op
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(v_f32, "f32")),
                "l.cvt.f32.f64",
                al_list(fv_op),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_list(al_sym("imm-type"), "f32"),
                  v_op,
                  al_list(al_sym("var"), v_bi),
                  al_list(al_sym("imm-i"), int64_t{4}),
                  al_list(al_sym("imm-i"), int64_t{11}),
                  al_list(al_sym("var"), v_f32)
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }()
      ),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b4 = xa_air_mk_blk(
      int64_t{0},
      b_oob,
      nullptr,
      xa_air_list_to_vec(nullptr),
      xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
      al_list("cold")
    );
    return al_cons(b0, al_list(b1, b2, b2b, b3, b4));
  }
}

/// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
/// AIR-L matching `rt_w1f_u8_set_word` bit-for-bit (unsigned bounds -> `bounds` trap, non-fixnum val -> `int` trap).
// local
[[nodiscard]] AlVal xa_air_ptw_u8w_store_insts(auto width, auto v_op, auto v_bi, auto v_iv, auto fs) {
  const auto v_t1 = xa_air_ptw_nm("wt1", fs);
  const auto v_s1 = xa_air_ptw_nm("ws1", fs);
  const auto v_t2 = xa_air_ptw_nm("wt2", fs);
  const auto v_s2 = xa_air_ptw_nm("ws2", fs);
  const auto v_t3 = xa_air_ptw_nm("wt3", fs);
  if (width == int64_t{2}) {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(v_t1, "i16")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i16"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), v_t1)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else if (width == int64_t{4}) {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(v_t1, "i32")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), v_t1)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(v_t1, "i32")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), v_t1)
        ),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_s1, "i64")),
        "l.shr",
        al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{32})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_t2, "i16")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i16"), al_list(al_sym("var"), v_s1)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{15}),
          al_list(al_sym("var"), v_t2)
        ),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_s2, "i64")),
        "l.shr",
        al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{48})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_t3, "i8")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), v_s2)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i8"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{17}),
          al_list(al_sym("var"), v_t3)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  }
}

/// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
/// AIR-L matching `rt_w1f_u8_set_word` error kinds/order (`bounds` on non-fix/OOB `off`, `int` on non-fix `val`).
// local
[[nodiscard]] AlVal xa_air_ptw_expand_cold_u8w(auto blk, auto b, auto sk, auto b_st, auto uses) {
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (!(al_eq(sk, al_sym("u8")) &&
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) &&
    al_is_null(xa_air_blk_params(blk)) &&
    (xa_air_v_ninsts(insts) == int64_t{1}) &&
    (!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "jump") &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, int64_t{0});
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    const auto rtn = [&]() -> AlVal {
      if (al_equal(xa_air_pwf_op(ins), "call.rt") &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        (xa_list_len(args) == int64_t{4}) &&
        (!al_is_null(dst))) {
        return xa_air_v_callee_name(args);
      } else {
        return nullptr;
      }
    }();
    const auto w = [&]() -> AlVal {
      if (al_equal(rtn, "rt_fbip_u8_vec_set_u16")) {
        return int64_t{2};
      } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u32")) {
        return int64_t{4};
      } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u56")) {
        return int64_t{7};
      } else {
        return int64_t{0};
      }
    }();
    const auto vnm = al_if((w > int64_t{0}), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    const auto jops = xa_air_v_op_arg2(al_head(targs));
    if (!((w > int64_t{0}) &&
      (!al_is_null(vnm)) &&
      (!al_is_null(b_st)) &&
      al_eq(xa_air_ptw_vk(al_get(b_st, vnm)), al_sym("u8")) &&
      (xa_air_ptw_use_cnt(uses, dst) == xa_air_ptw_count_var_ops(jops, dst, int64_t{0})))) {
      return nullptr;
    } else {
      const auto v_op = al_nth(int64_t{1}, args);
      const auto idx_op = al_nth(int64_t{2}, args);
      const auto val_op = al_nth(int64_t{3}, args);
      const auto jbn = xa_air_v_op_arg1(al_head(targs));
      const auto jargs = xa_air_opt_subst_ops(jops, al_put(AlMap{}, dst, v_op), nullptr);
      const auto fs = al_str(b);
      const auto b_i1 = xa_air_ptw_nm("wi1", fs);
      const auto b_i2 = xa_air_ptw_nm("wi2", fs);
      const auto b_cv = xa_air_ptw_nm("wcv", fs);
      const auto b_st_n = xa_air_ptw_nm("wst", fs);
      const auto b_oob = xa_air_ptw_nm("woob", fs);
      const auto b_ti = xa_air_ptw_nm("wti", fs);
      const auto v_wi = xa_air_ptw_nm("wwi", fs);
      const auto v_itg = xa_air_ptw_nm("wit", fs);
      const auto v_iok = xa_air_ptw_nm("wik", fs);
      const auto v_i = xa_air_ptw_nm("wi", fs);
      const auto v_n = xa_air_ptw_nm("wn", fs);
      const auto v_okn = xa_air_ptw_nm("won", fs);
      const auto v_lim = xa_air_ptw_nm("wlm", fs);
      const auto v_ic = xa_air_ptw_nm("wic", fs);
      const auto v_wv = xa_air_ptw_nm("wwv", fs);
      const auto v_vtg = xa_air_ptw_nm("wvt", fs);
      const auto v_vok = xa_air_ptw_nm("wvk", fs);
      const auto v_iv = xa_air_ptw_nm("wiv", fs);
      const auto b0 = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_wi, "i64")),
              "l.val.bits",
              al_list(idx_op),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_itg, "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{7})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_iok, "b1")),
              "l.eq",
              al_list(al_list(al_sym("var"), v_itg), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_iok),
            al_list(al_sym("blk-ref"), b_i1, nullptr),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b1 = xa_air_mk_blk(
        int64_t{0},
        b_i1,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_i, "i64")),
              "l.sar",
              al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_n, "i64")),
              "l.load",
              al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_okn, "b1")),
              "l.ule",
              al_list(al_list(al_sym("imm-i"), al_fx_sub(w, int64_t{1})), al_list(al_sym("var"), v_n)),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_okn),
            al_list(al_sym("blk-ref"), b_i2, nullptr),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b2 = xa_air_mk_blk(
        int64_t{0},
        b_i2,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_lim, "i64")),
              "l.sub",
              al_list(al_list(al_sym("var"), v_n), al_list(al_sym("imm-i"), al_fx_sub(w, int64_t{1}))),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_ic, "b1")),
              "l.ult",
              al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_lim)),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_ic),
            al_list(al_sym("blk-ref"), b_cv, nullptr),
            al_list(al_sym("blk-ref"), b_oob, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b3 = xa_air_mk_blk(
        int64_t{0},
        b_cv,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(v_wv, "i64")),
              "l.val.bits",
              al_list(val_op),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_vtg, "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{7})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(v_vok, "b1")),
              "l.eq",
              al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{0})),
              nullptr,
              nullptr,
              nullptr
            )
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), v_vok),
            al_list(al_sym("blk-ref"), b_st_n, nullptr),
            al_list(al_sym("blk-ref"), b_ti, nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b4 = xa_air_mk_blk(
        int64_t{0},
        b_st_n,
        nullptr,
        xa_air_list_to_vec(
          al_cons(xa_air_mk_inst(
            al_list(al_list(v_iv, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          ), xa_air_ptw_u8w_store_insts(w, v_op, v_i, v_iv, fs))
        ),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
          nullptr,
          nullptr
        ),
        al_list("cold")
      );
      const auto b5 = xa_air_mk_blk(
        int64_t{0},
        b_oob,
        nullptr,
        xa_air_list_to_vec(nullptr),
        xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
        al_list("cold")
      );
      const auto b6 = xa_air_mk_blk(
        int64_t{0},
        b_ti,
        nullptr,
        xa_air_list_to_vec(nullptr),
        xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "int")), nullptr, nullptr),
        al_list("cold")
      );
      return al_cons(b0, al_list(b1, b2, b3, b4, b5, b6));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_inline_cold_blks(auto blocks, auto b, auto nb, auto sk, auto name_st, auto uses, auto acc, auto extra) {
  if (b >= nb) {
    return xa_air_list_to_vec(xa_append_fast(al_reverse(acc), extra));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto b_st = al_get(name_st, xa_air_blk_name(blk));
    const auto er0 = xa_air_ptw_expand_cold_fbip(blk, b, sk, b_st, uses);
    const auto er1 = al_if(al_is_null(er0), [&]() { return xa_air_ptw_expand_cold_u8w(blk, b, sk, b_st, uses); }, [&]() { return er0; });
    const auto er = al_if(al_is_null(er1), [&]() { return xa_air_ptw_expand_cold_fbox(blk, b, sk, b_st, uses); }, [&]() { return er1; });
    if (al_is_null(er)) {
      return xa_air_ptw_inline_cold_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        sk,
        name_st,
        uses,
        al_cons(blk, acc),
        extra
      );
    } else {
      return xa_air_ptw_inline_cold_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        sk,
        name_st,
        uses,
        al_cons(al_head(er), acc),
        xa_append_fast(extra, al_tail(er))
      );
    }
  }
}

/// Compute converged block-name -> proven-writable-vars map for `rec` on final `twins` (strictly fail-closed).
// local
[[nodiscard]] AlVal xa_air_ptw_name_exits(auto blocks, auto i, auto nb, auto exits, auto acc) {
  if (i >= nb) {
    return acc;
  } else {
    const auto st = al_get(exits, i);
    return xa_air_ptw_name_exits(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      exits,
      al_if(al_is_null(st), [&]() { return acc; }, [&]() { return al_put(acc, xa_air_blk_name(al_vec_ref(blocks, i)), st); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_retarget_insts(auto insts, auto i, auto n, auto twins, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto nins = [&]() -> AlVal {
      if (al_equal(op, "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        al_has(twins, al_str(xa_air_v_op_arg1(al_head(args))))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call",
          al_cons(al_list(al_sym("imm-sym"), al_cat(al_str(xa_air_v_op_arg1(al_head(args))), "__pwf")), al_tail(args)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_ptw_retarget_insts(insts, al_fx_add(i, int64_t{1}), n, twins, al_cons(nins, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_retarget_blks(auto blocks, auto b, auto nb, auto twins, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ninsts = xa_air_ptw_retarget_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), twins, nullptr);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto nterm = [&]() -> AlVal {
      if (al_equal(top, "tailcall") &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")) &&
        al_has(twins, al_str(xa_air_v_op_arg1(al_head(targs))))) {
        return xa_air_mk_term(
          "tailcall",
          al_cons(al_list(al_sym("imm-sym"), al_cat(al_str(xa_air_v_op_arg1(al_head(targs))), "__pwf")), al_tail(targs)),
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        );
      } else {
        return term;
      }
    }();
    return xa_air_ptw_retarget_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      twins,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ninsts,
        nterm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_all_decs(auto sites, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    return xa_air_ptw_all_decs(al_tail(sites), al_cons(al_cons(al_head(sites), true), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_has_kind_fact_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) && al_equal(al_str(al_head(al_head(fs))), "kind")) {
    return true;
  } else {
    return xa_air_ptw_has_kind_fact_p(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_tag_param(auto ps, auto idx, auto pidx, auto kstr, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_air_ptw_tag_param(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      pidx,
      kstr,
      al_cons([&]() -> AlVal {
        if ((idx == pidx) &&
          (!al_is_null(kstr)) &&
          (!al_truthy(xa_air_ptw_has_kind_fact_p(xa_air_v_param_facts(p))))) {
          return al_list(
            xa_air_v_param_name(p),
            xa_air_v_param_type(p),
            al_cons(al_list("kind", kstr), xa_air_v_param_facts(p))
          );
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_tag_b0(auto blocks, auto pidx, auto kstr) {
  const auto b0 = al_at_c<0>(blocks);
  const auto nb0 = xa_air_mk_blk(
    int64_t{0},
    xa_air_blk_name(b0),
    xa_air_ptw_tag_param(xa_air_blk_params(b0), int64_t{0}, pidx, kstr, nullptr),
    xa_air_blk_insts(b0),
    xa_air_blk_term(b0),
    xa_air_blk_attrs(b0)
  );
  return xa_air_ptw_replace_b0(blocks, int64_t{0}, al_len(blocks), nb0, nullptr);
}

// local
[[nodiscard]] AlVal xa_air_ptw_replace_b0(auto blocks, auto i, auto nb, auto nb0, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ptw_replace_b0(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      nb0,
      al_cons(al_if((i == int64_t{0}), [&]() { return nb0; }, [&]() { return al_vec_ref(blocks, i); }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_twin_attrs(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    const auto res = al_reverse(acc);
    if (al_truthy(xa_air_v_has_attr_p(res, "mod-local"))) {
      return res;
    } else {
      return al_cons("mod-local", res);
    }
  } else {
    const auto a = al_head(attrs);
    if (al_equal(a, "entry") || al_equal(a, "ffi-export")) {
      return xa_air_ptw_twin_attrs(al_tail(attrs), acc);
    } else {
      return xa_air_ptw_twin_attrs(al_tail(attrs), al_cons(a, acc));
    }
  }
}

/// True when twin entry parameter `pname` holds proven kind `sk` on entry and every non-dead back-edge into `b0`.
// local
[[nodiscard]] AlVal xa_air_ptw_b0_kind_ok_p(auto rec, auto pname, auto exits) {
  const auto es = al_get(al_at_c<8>(rec), int64_t{0});
  const auto sk = al_at_c<3>(rec);
  if (al_is_null(es)) {
    return true;
  } else {
    const auto b0 = al_at_c<0>(xa_air_fn_blocks(al_at_c<0>(rec)));
    const auto est = xa_air_ptw_seed_est(al_at_c<1>(rec), sk, AlMap{});
    const auto pm = al_tail(xa_air_ptw_join_edges(
      es,
      exits,
      xa_air_blk_params(b0),
      est,
      AlMap{},
      nullptr,
      true,
      al_at_c<9>(rec)
    ));
    return al_eq(xa_air_ptw_vk(al_get(pm, pname)), sk);
  }
}

/// Inside a `<fn>__pwf` twin's `lv-wdisp` loop-versioning dispatch block, fold `l.tc.load sandbox` to `0` and
/// `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits V) 5))` to `1` when `V` is proven writable at block entry (`b-st`).
// local
[[nodiscard]] AlVal xa_air_ptw_elide_wdisp_insts(auto insts, auto i, auto n, auto b_st, auto bits_m, auto ob_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    const auto bits_m1 = [&]() -> AlVal {
      if (al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        (!al_is_null(dst)) &&
        (!al_is_null(xa_air_pwf_var(al_head(args))))) {
        return al_put(bits_m, dst, xa_air_pwf_var(al_head(args)));
      } else {
        return bits_m;
      }
    }();
    const auto ob_m1 = [&]() -> AlVal {
      if (al_equal(op, "l.sub") &&
        (xa_list_len(args) == int64_t{2}) &&
        (!al_is_null(dst)) &&
        al_equal(al_nth(int64_t{1}, args), al_list(al_sym("imm-i"), int64_t{5})) &&
        (!al_is_null(xa_air_pwf_var(al_head(args)))) &&
        al_has(bits_m1, xa_air_pwf_var(al_head(args)))) {
        return al_put(ob_m, dst, al_get(bits_m1, xa_air_pwf_var(al_head(args))));
      } else {
        return ob_m;
      }
    }();
    const auto nins = [&]() -> AlVal {
      if (al_equal(op, "l.tc.load") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, args), al_list(al_sym("imm-sym"), "sandbox")) &&
        (!al_is_null(dst))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.add",
          al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        );
      } else if (al_equal(op, "call.rt") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(xa_air_v_callee_name(args), "rt_w1d_vec_writable") &&
        (!al_is_null(dst)) &&
        (!(al_is_null(xa_air_pwf_var(al_nth(int64_t{1}, args))))) &&
        al_truthy([&]() -> AlVal {
          const auto vn = al_get(ob_m1, xa_air_pwf_var(al_nth(int64_t{1}, args)));
          return ((!al_is_null(vn)) && al_has(b_st, vn));
        }())) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.add",
          al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        );
      } else {
        return ins;
      }
    }();
    return xa_air_ptw_elide_wdisp_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b_st,
      bits_m1,
      ob_m1,
      al_cons(nins, acc)
    );
  }
}

/// Apply `xa-air-ptw-elide-wdisp-insts` to every `lv-wdisp` block of a `<fn>__pwf` twin.
// local
[[nodiscard]] AlVal xa_air_ptw_elide_lv_wdisp(auto blocks, auto i, auto nb, auto nst, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto b_st = al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wdisp")), [&]() { return al_get(nst, xa_air_blk_name(blk)); }, [&]() { return nullptr; });
    const auto nblk = [&]() -> AlVal {
      if (al_is_null(b_st)) {
        return blk;
      } else {
        const auto insts = xa_air_blk_insts(blk);
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_ptw_elide_wdisp_insts(
            insts,
            int64_t{0},
            xa_air_v_ninsts(insts),
            b_st,
            AlMap{},
            AlMap{},
            nullptr
          ),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_ptw_elide_lv_wdisp(blocks, al_fx_add(i, int64_t{1}), nb, nst, al_cons(nblk, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_tag_plist(auto plist, auto rec, auto exits, auto kstr, auto bv, auto nparams) {
  if (al_is_null(plist) || al_is_null(kstr)) {
    return al_cons(bv, nparams);
  } else {
    const auto p = al_head(plist);
    const auto pidx = al_head(p);
    const auto pnm = al_tail(p);
    if (al_truthy(xa_air_ptw_b0_kind_ok_p(rec, pnm, exits))) {
      return xa_air_ptw_tag_plist(
        al_tail(plist),
        rec,
        exits,
        kstr,
        xa_air_ptw_tag_b0(bv, pidx, kstr),
        xa_air_ptw_tag_param(nparams, int64_t{0}, pidx, kstr, nullptr)
      );
    } else {
      return xa_air_ptw_tag_plist(al_tail(plist), rec, exits, kstr, bv, nparams);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_build_twin(auto rec, auto twins, auto conv, auto ro_fns, auto retp) {
  const auto fn = al_at_c<0>(rec);
  const auto vr = xa_air_ptw_verify_rec(rec, conv, ro_fns, retp);
  const auto kstr = al_if(al_truthy(al_head(vr)), [&]() { return xa_air_ptw_kind_str(al_at_c<3>(rec)); }, [&]() { return nullptr; });
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks0);
  const auto sites = al_at_c<4>(rec);
  const auto uses = xa_air_pwf_uses(blocks0, int64_t{0}, nb, AlMap{});
  const auto bv1 = [&]() -> AlVal {
    if (al_is_null(sites)) {
      return blocks0;
    } else {
      const auto decs = xa_air_ptw_all_decs(sites, nullptr);
      const auto sr = xa_air_pwf_rw_sites(
        decs,
        blocks0,
        uses,
        al_list(int64_t{0}, nullptr, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), AlMap{}),
        AlMap{},
        nullptr,
        nb
      );
      return xa_air_pwf_assemble(
        blocks0,
        int64_t{0},
        nb,
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr),
        nullptr
      );
    }
  }();
  const auto bv2 = xa_air_ptw_retarget_blks(bv1, int64_t{0}, al_len(bv1), twins, nullptr);
  const auto tr = [&]() -> AlVal {
    if (al_is_null(kstr)) {
      return al_cons(bv2, xa_air_fn_params(fn));
    } else {
      return xa_air_ptw_tag_plist(
        al_at_c<1>(rec),
        rec,
        al_nth(int64_t{2}, vr),
        kstr,
        bv2,
        xa_air_fn_params(fn)
      );
    }
  }();
  const auto bv3 = al_head(tr);
  const auto nparams = al_tail(tr);
  const auto tfn0 = xa_air_mk_fn(
    al_cat(xa_air_fn_name(fn), "__pwf"),
    nparams,
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    bv3,
    AlMap{},
    nullptr,
    AlMap{},
    xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn), nullptr)
  );
  const auto tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3));
  const auto nst = al_if(al_truthy(al_head(vr)), [&]() { return xa_air_ptw_name_exits(blocks0, int64_t{0}, nb, al_nth(int64_t{2}, vr), AlMap{}); }, [&]() { return AlMap{}; });
  const auto b1 = xa_air_fn_blocks(tfn1);
  const auto b1b = xa_air_ptw_elide_lv_wdisp(b1, int64_t{0}, al_len(b1), nst, nullptr);
  const auto uses1 = xa_air_pwf_uses(b1b, int64_t{0}, al_len(b1b), AlMap{});
  const auto b2 = xa_air_ptw_inline_cold_blks(
    b1b,
    int64_t{0},
    al_len(b1b),
    al_at_c<3>(rec),
    nst,
    uses1,
    nullptr,
    nullptr
  );
  const auto tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2));
  return xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))));
}

// local
[[nodiscard]] AlVal xa_air_ptw_fresh_params(auto ps, auto idx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_air_ptw_fresh_params(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_list(al_cat("ptw_p", al_str(idx)), xa_air_v_param_type(p), xa_air_v_param_facts(p)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_param_vars(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_ptw_param_vars(
      al_tail(ps),
      al_cons(al_list(al_sym("var"), xa_air_v_param_name(al_head(ps))), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_shift_blks(auto blocks, auto i, auto nb, auto off, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto b = al_vec_ref(blocks, i);
    return xa_air_ptw_shift_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      off,
      al_cons(xa_air_mk_blk(
        al_fx_add(i, off),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_wrap_orig(auto rec) {
  const auto fn = al_at_c<0>(rec);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto b0 = al_at_c<0>(blocks);
  const auto b0n = xa_air_blk_name(b0);
  const auto wps = xa_air_ptw_fresh_params(xa_air_blk_params(b0), int64_t{0}, nullptr);
  const auto wvs = xa_air_ptw_param_vars(wps, nullptr);
  const auto plist = al_at_c<1>(rec);
  const auto sub = xa_air_pwf_subtag(al_at_c<3>(rec));
  const auto fbref = al_list(al_sym("blk-ref"), b0n, wvs);
  const auto b_sb = xa_air_mk_blk(
    int64_t{0},
    "ptw_sb",
    wps,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list("ptw_sbv", "i64")),
          "l.tc.load",
          al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list("ptw_sbc", "b1")),
          "l.ne",
          al_list(al_list(al_sym("var"), "ptw_sbv"), al_list(al_sym("imm-i"), int64_t{2})),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), "ptw_sbc"),
        al_list(al_sym("blk-ref"), "ptw_tg", nullptr),
        fbref
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto chks = xa_air_ptw_wrap_checks(plist, int64_t{0}, int64_t{1}, wvs, sub, fbref, nullptr);
  const auto go_id = al_fx_add(int64_t{1}, al_fx_mul(int64_t{3}, xa_list_len(plist)));
  const auto b_go = xa_air_mk_blk(
    go_id,
    "ptw_go",
    nullptr,
    xa_air_list_to_vec(nullptr),
    xa_air_mk_term(
      "tailcall",
      al_cons(al_list(al_sym("imm-sym"), al_cat(xa_air_fn_name(fn), "__pwf")), wvs),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto hdr = al_cons(b_sb, xa_append_fast(chks, al_list(b_go)));
  const auto nblks = xa_air_list_to_vec(
    xa_append_fast(
      hdr,
      xa_air_ptw_shift_blks(blocks, int64_t{0}, nb, al_fx_add(go_id, int64_t{1}), nullptr)
    )
  );
  const auto fn1 = xa_air_mk_fn(
    xa_air_fn_name(fn),
    wps,
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    nblks,
    AlMap{},
    nullptr,
    AlMap{},
    al_cons("ptw-wrap", xa_air_fn_attrs(fn))
  );
  return xa_air_opt_rebuild_fn(fn1, nblks);
}

/// Parallel-safe per-function PTW rewrite returning `(orig . twin-or-nil)`.
// local
[[nodiscard]] AlVal xa_air_ptw_apply_one(auto t0) {
  const auto fn = al_nth(int64_t{0}, t0);
  const auto twins = al_nth(int64_t{1}, t0);
  const auto r = al_get(twins, xa_air_fn_name(fn));
  if (al_is_null(r)) {
    return al_cons(fn, nullptr);
  } else {
    return al_cons(xa_air_ptw_wrap_orig(r), xa_air_ptw_build_twin(
      r,
      twins,
      al_nth(int64_t{2}, t0),
      al_nth(int64_t{3}, t0),
      al_nth(int64_t{4}, t0)
    ));
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_mk_tasks(auto fns, auto twins, auto conv, auto ro_fns, auto retp, auto acc) {
  if (al_is_null(fns)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ptw_mk_tasks(
      al_tail(fns),
      twins,
      conv,
      ro_fns,
      retp,
      al_cons(al_list(al_head(fns), twins, conv, ro_fns, retp), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_unp(std::vector<AlVal> v, int64_t i, int64_t n, auto acc, auto extra) {
  if (i >= n) {
    return xa_append_fast(al_reverse(acc), al_reverse(extra));
  } else {
    const auto p = al_vec_ref(v, i);
    return xa_air_ptw_unp(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_head(p), acc),
      al_if(al_is_null(al_tail(p)), [&]() { return extra; }, [&]() { return al_cons(al_tail(p), extra); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_apply_fns(auto fns, auto twins, auto conv, auto ro_fns, auto retp, auto acc, auto extra) {
  if (al_is_null(acc) && (al_len(twins) >= int64_t{2})) {
    const auto rv = al_pmap(xa_air_ptw_apply_one, xa_air_ptw_mk_tasks(fns, twins, conv, ro_fns, retp, nullptr));
    return xa_air_ptw_unp(rv, int64_t{0}, al_len(rv), nullptr, nullptr);
  } else if (al_is_null(fns)) {
    return xa_append_fast(al_reverse(acc), al_reverse(extra));
  } else {
    const auto fn = al_head(fns);
    const auto r = al_get(twins, xa_air_fn_name(fn));
    if (al_is_null(r)) {
      return xa_air_ptw_apply_fns(al_tail(fns), twins, conv, ro_fns, retp, al_cons(fn, acc), extra);
    } else {
      return xa_air_ptw_apply_fns(
        al_tail(fns),
        twins,
        conv,
        ro_fns,
        retp,
        al_cons(xa_air_ptw_wrap_orig(r), acc),
        al_cons(xa_air_ptw_build_twin(r, twins, conv, ro_fns, retp), extra)
      );
    }
  }
}

/// True when `fn` is a large (>= 120 blks) PTW fallback wrapper whose `ptw_go` block still tail-calls `<fn>__pwf`.
[[nodiscard]] bool xa_air_ptw_cold_wrap_p(auto fn) {
  return (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ptw-wrap")) &&
    al_truthy([&]() -> AlVal {
      const auto blks = xa_air_fn_blocks(fn);
      return al_and(
        al_is_vec(blks),
        [&]() -> AlVal {
          return al_and(
            (al_len(blks) >= int64_t{120}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto gid = al_get(xa_air_fn_blkidx(fn), "ptw_go");
                return al_and(
                  al_is_int(gid),
                  [&]() -> AlVal {
                    return al_and(
                      (gid >= int64_t{0}),
                      [&]() -> AlVal {
                        return al_and(
                          (gid < al_len(blks)),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto tm = xa_air_blk_term(al_vec_ref(blks, gid));
                              const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
                              return ((!al_is_null(tm)) &&
                                al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
                                al_is_pair(as) &&
                                al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
                                al_equal(al_str(xa_air_v_op_arg1(al_head(as))), al_cat(al_str(xa_air_fn_name(fn)), "__pwf")));
                            }();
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
    }()));
}

/// Stamp `"pwf-reopt-done"` so repeated `xa-air-opt-l-fn-post-ro` calls skip re-running heavy `l-pwf-reopt` on >= 120-blk fns.
// local
[[nodiscard]] AlVal xa_air_mark_pwf_reopt_done(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  if (al_truthy(xa_air_v_has_attr_p(at, "pwf-reopt-done"))) {
    return fn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      al_cons("pwf-reopt-done", at)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_pwf_reopt(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  const auto nm = xa_air_fn_name(fn);
  const auto nl = al_len(nm);
  const auto blks = xa_air_fn_blocks(fn);
  if (xa_air_ptw_cold_wrap_p(fn) ||
    (al_truthy(xa_air_v_has_attr_p(at, "pwf-reopt-done")) &&
      al_is_vec(blks) &&
      (al_len(blks) >= int64_t{120}))) {
    return fn;
  } else if ((nl > int64_t{5}) &&
    al_equal(al_sub(nm, al_fx_sub(nl, int64_t{5}), nl), "__pwf") &&
    al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    const auto f0 = xa_air_opt_l_fn_core(xa_air_opt_br_select_fn(fn));
    const auto f1 = xa_air_opt_licm_fn(f0);
    const auto f1b = al_if(al_eq(f1, f0), [&]() { return f1; }, [&]() { return xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f1)); });
    const auto f2 = xa_air_opt_bw_fn(xa_air_opt_loop_fn(f1b));
    const auto f3 = xa_air_opt_br_select_fn(f2);
    const auto f4a = al_if((al_eq(f2, f1b) && al_eq(f3, f2)), [&]() { return f3; }, [&]() { return xa_air_opt_l_fn_core(f3); });
    const auto f4 = al_if(al_eq(f4a, f3), [&]() { return f3; }, [&]() { return xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f4a)); });
    return xa_air_mark_pwf_reopt_done(xa_air_opt_l_o2_post(f4));
  } else if (al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    const auto r = xa_air_opt_l_shl_factor_fn(fn);
    return xa_air_mark_pwf_reopt_done(al_if(al_eq(r, fn), [&]() { return fn; }, [&]() { return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(r))); }));
  } else {
    return fn;
  }
}

/// True when a dominator of block `b` (up to `n` steps) proves `k <=u len(vr)` via `(br (l.ule (i k2) N) ...)` with `k2 >= k`.
[[nodiscard]] AlVal xa_air_opt_bw_ule_dom_p(auto vr, int64_t k, int64_t b, auto cx, int64_t n) {
  const auto p = al_get(al_at_c<5>(cx), b);
  const auto tm = al_if((al_is_null(p) || (p == b)), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(xa_air_opt_bw_blk(p, cx)); });
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_is_null(tm) || (n <= int64_t{0})) {
    return nullptr;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_equal(xa_air_opt_bw_rid(al_nth(int64_t{1}, as), cx), b) &&
    (!(al_equal(xa_air_opt_bw_rid(al_nth(int64_t{2}, as), cx), b))) &&
    al_equal(al_get(al_at_c<3>(cx), b), al_list(p)) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, as), cx), "l.ule") &&
    al_truthy([&]() -> AlVal {
      const auto ca = xa_air_opt_loop_def_args(al_nth(int64_t{0}, as), cx);
      const auto k2 = al_if((xa_list_len(ca) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, ca)); }, [&]() { return nullptr; });
      return al_and(
        al_is_int(k2),
        [&]() -> AlVal {
          return al_and(
            (k2 >= k),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_var_p(al_nth(int64_t{1}, ca)),
                [&]() -> AlVal {
                  return al_equal(xa_air_opt_bw_count(al_nth(int64_t{1}, ca), p, cx), vr);
                }
              );
            }
          );
        }
      );
    }())) {
    return true;
  } else {
    return xa_air_opt_bw_ule_dom_p(vr, k, p, cx, al_fx_sub(n, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_air_any_o2_non_size_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto at = xa_air_fn_attrs(al_head(fns));
    return al_and(
      xa_air_v_has_attr_p(at, "loop-opt"),
      [&]() -> AlVal {
        return (!(al_truthy(xa_air_v_has_attr_p(at, "opt-size"))));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_any_o2_non_size_p(al_tail(fns));
  }
}

// local
[[nodiscard]] AlVal xa_air_fns_x64_tgt_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto at = xa_air_fn_attrs(al_head(fns));
    return ((!(al_truthy(xa_air_v_has_attr_p(at, "tgt-a64")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "tgt-wasm")))));
  }
}

[[nodiscard]] AlVal xa_air_opt_l_fn_post_ro(auto fn, auto ro_fns) {
  const auto f0 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(xa_air_opt_l_pwf_reopt(xa_air_opt_pwf_fn_ro(fn, ro_fns)))));
  if ((!al_truthy(xa_air_opt_loop_enabled_p(f0))) || xa_air_ptw_cold_wrap_p(f0)) {
    return xa_air_wproof_l_check(f0);
  } else {
    const auto f1 = xa_air_opt_r1_sar3_fn(xa_air_opt_r1_dedup_phi_fn(f0));
    const auto f2 = xa_air_opt_r1_ult_add_fn(xa_air_opt_r1_unbox_lh_fn(f1));
    const auto f2b = al_if(al_eq(f2, f1), [&]() { return f2; }, [&]() { return xa_air_opt_r1_sar3_fn(f2); });
    const auto f3 = xa_air_opt_r1_untag_use_fn(xa_air_opt_r1_bce_win_fn(f2b));
    const auto f3b = al_if(al_eq(f3, f2b), [&]() { return f3; }, [&]() { return xa_air_opt_r1_sar3_fn(f3); });
    const auto f4 = xa_air_opt_r1_sink_br_fn(xa_air_opt_r2_post_dom_fn(f3b));
    const auto f5 = xa_air_opt_r1_load2_win_fn(f4);
    const auto f6 = al_if(al_eq(f5, f4), [&]() { return f5; }, [&]() { return xa_air_opt_r1_sink_br_fn(f5); });
    return xa_air_wproof_l_check(xa_air_opt_r1_sink_cold_fn(f6));
  }
}

[[nodiscard]] AlVal xa_air_opt_l_fn_post(auto fn) {
  return xa_air_opt_l_fn_post_ro(fn, nullptr);
}

[[nodiscard]] AlVal xa_air_opt_l_fns_pre_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_fns_pre_loop(al_tail(fns), al_cons(xa_air_opt_l_fn_pre(al_head(fns)), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_wproof_l_check_pre_ipa(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_wproof_l_check_pre_ipa(
      al_tail(fns),
      al_cons(al_if(al_is_null(xa_air_wproof_calls_of(fn)), [&]() { return fn; }, [&]() { return xa_air_wproof_l_check(fn); }), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_ptw_post_fns_data(auto fns, auto mod_data) {
  const auto fns0 = xa_air_wproof_l_check_pre_ipa(fns, nullptr);
  const auto o2_p = xa_air_any_o2_non_size_p(fns0);
  const auto fns1 = xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(fns0, mod_data));
  const auto fns2 = al_if((al_truthy(o2_p) && al_truthy(xa_air_fns_x64_tgt_p(fns1))), [&]() { return xa_air_ipa_svnm_promote_x64(fns1); }, [&]() { return fns1; });
  const auto p1 = xa_air_opt_l_inline_straight_mod(xa_air_ptw_post_fns_ro(fns2, xa_air_pwf_ro_fns(fns2, AlMap{}), nullptr));
  return xa_air_wproof_l_check_pre_ipa(
    al_if(al_truthy(o2_p), [&]() { return xa_air_opt_r2_post_mod_data(p1, mod_data); }, [&]() { return p1; }),
    nullptr
  );
}

// local
[[nodiscard]] AlVal xa_air_ptw_post_par_task(auto t0) {
  return xa_air_opt_l_fn_post_ro(al_head(t0), al_tail(t0));
}

// local
[[nodiscard]] AlVal xa_air_ptw_post_mk_tasks(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(fns)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ptw_post_mk_tasks(
      al_tail(fns),
      ro_fns,
      al_cons(al_cons(al_head(fns), ro_fns), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_ptw_post_fns_ro(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(acc) && (xa_list_len(fns) >= int64_t{8})) {
    return xa_be_x64_vec_to_list(al_pmap(xa_air_ptw_post_par_task, xa_air_ptw_post_mk_tasks(fns, ro_fns, nullptr)));
  } else if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_ptw_post_fns_ro(
      al_tail(fns),
      ro_fns,
      al_cons(xa_air_opt_l_fn_post_ro(al_head(fns), ro_fns), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_ptw_post_fns(auto fns, auto acc) {
  return xa_air_ptw_post_fns_ro(fns, nullptr, acc);
}

/// Exact floor arithmetic right shift of signed 64-bit `w` by `k` in `0..63` (safe for negative BigInts).
[[nodiscard]] AlVal xa_air_dp_sar_exact(auto w, int64_t k) {
  if (k == int64_t{0}) {
    return w;
  } else if (w >= int64_t{0}) {
    return al_div(w, xa_air_opt_kb_pow2(k));
  } else {
    const auto p2 = xa_air_opt_kb_pow2(k);
    return (int64_t{0} - al_div(((int64_t{0} - w) + (p2 - int64_t{1})), p2));
  }
}

/// Extract signed lower bound from a `(range lo hi)` fact list, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_loop_range_lo(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    (!(al_is_f64(al_nth(int64_t{1}, al_head(fs)))))) {
    return al_nth(int64_t{1}, al_head(fs));
  } else {
    return xa_air_opt_loop_range_lo(al_tail(fs));
  }
}

/// True when constant loop limit `lim` minus known IV lower bound is statically `< mt * c` (versioned loop is dead).
[[nodiscard]] AlVal xa_air_opt_loop_short_trip_p(auto lim, auto iv, auto fx, int64_t c, int64_t mt) {
  const auto lv = xa_air_opt_loop_imm(lim);
  if (al_is_null(lv)) {
    return nullptr;
  } else {
    const auto pnm = al_at_c<1>(iv);
    const auto pval = al_at_c<2>(iv);
    const auto lo0 = xa_air_opt_loop_range_lo(xa_air_v_val_facts(pnm, al_at_c<2>(fx)));
    const auto lo = [&]() -> AlVal {
      if (al_is_null(lo0)) {
        return nullptr;
      } else if (al_truthy(pval)) {
        return (lo0 * int64_t{8});
      } else {
        return lo0;
      }
    }();
    return ((!al_is_null(lo)) && ((lv - lo) < al_fx_mul(mt, c)));
  }
}

/// Module-wide Proven-Writable Fast Twin pass on finalized AIR-L functions.
[[nodiscard]] AlVal xa_air_ptw_mod_pass(auto fns, [[maybe_unused]] auto mod_data) {
  const auto all_names = xa_air_ptw_all_names(fns, AlMap{});
  const auto ro_fns = xa_air_ptw_collect_leafs(fns, xa_air_pwf_ro_fns(fns, AlMap{}));
  const auto c0 = xa_air_ptw_collect(fns, all_names, AlMap{});
  if (al_len(c0) == int64_t{0}) {
    return fns;
  } else {
    const auto c1 = xa_air_ptw_prop_kinds(c0, int64_t{6});
    const auto retp0 = xa_air_ptw_init_retp(al_map_keys(c1), c1, AlMap{});
    const auto gp = xa_air_ptw_gfp_pair(c1, ro_fns, retp0, int64_t{12});
    const auto conv = al_head(gp);
    const auto retp = al_tail(gp);
    const auto called = xa_air_ptw_called_set(al_map_keys(conv), conv, AlMap{});
    const auto twins = xa_air_ptw_select_twins(al_map_keys(conv), conv, called, AlMap{});
    if (al_len(twins) == int64_t{0}) {
      return fns;
    } else {
      return xa_air_ptw_apply_fns(fns, twins, conv, ro_fns, retp, nullptr, nullptr);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_pro_pure_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      ((op == int64_t{20}) && al_is_int(al_nth(int64_t{1}, ins))) ||
      ((op == int64_t{18}) && al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, ins)))) ||
      ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4})) ||
      ((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
        al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{3}, ins)))) ||
      ((op == int64_t{142}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{7}))) {
      return xa_be_x64_sw_ft_pro_pure_p(al_tail(xs));
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_inst_ok_p(auto ins) {
  const auto op = al_head(ins);
  if (((op == int64_t{3}) || (op == int64_t{136})) && (xa_list_len(ins) == int64_t{4})) {
    const auto b = al_nth(int64_t{1}, ins);
    const auto d = al_nth(int64_t{2}, ins);
    const auto src = al_nth(int64_t{3}, ins);
    return (al_is_int(b) &&
      al_is_int(d) &&
      al_is_int(src) &&
      (!(b == int64_t{4})) &&
      (!(b == int64_t{5})) &&
      (!al_truthy(xa_be_x64_sw_cs_reg_p(b))) &&
      (!(src == int64_t{4})) &&
      (!(src == int64_t{5})) &&
      (!al_truthy(xa_be_x64_sw_cs_reg_p(src))));
  } else {
    const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
    return ((!al_is_null(pi)) &&
      ((al_head(pi) & int64_t{61496}) == int64_t{0}) &&
      ((al_tail(pi) & int64_t{61496}) == int64_t{0}));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_flags_dead_p(auto xs, auto tails, auto depth) {
  if (al_is_null(xs) || (depth <= int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_peep_flags_dead_next_p(xs, nullptr, int64_t{16}))) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_sw_ft_flags_dead_p(al_tail(xs), tails, depth);
    } else if ((op == int64_t{7}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto t2 = al_get(tails, al_nth(int64_t{1}, ins));
      if (al_is_null(t2)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_flags_dead_next_p(t2, nullptr, int64_t{16});
      }
    } else if ((!(al_is_null(xa_be_x64_sw_pure_info(ins, nullptr)))) &&
      (!(op == int64_t{76})) &&
      (!(op == int64_t{140}))) {
      return xa_be_x64_sw_ft_flags_dead_p(al_tail(xs), tails, al_fx_sub(depth, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// True when no branch, jump, RIP-relative label reference, or indirect switch jump in `xs` can reach `lbls`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_no_ref_p(auto xs, auto lbls) {
  if (al_is_null(xs) || (al_len(lbls) == int64_t{0})) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{60}) {
      return nullptr;
    } else if (((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{15}) || (op == int64_t{16})) &&
      al_has(lbls, al_nth(int64_t{2}, ins))) {
      return nullptr;
    } else if (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{17})) &&
      al_has(lbls, al_nth(int64_t{1}, ins))) {
      return nullptr;
    } else {
      return xa_be_x64_sw_ft_no_ref_p(al_tail(xs), lbls);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_skip_epi(auto xs, auto nrest) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((nrest < int64_t{5}) &&
    (al_head(al_head(xs)) == int64_t{2}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{5}) &&
    (al_nth(int64_t{3}, al_head(xs)) < int64_t{0}) &&
    al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, al_head(xs))))) {
    return xa_be_x64_sw_ft_skip_epi(al_tail(xs), al_fx_add(nrest, int64_t{1}));
  } else if (al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{21}))) {
    return al_tail(al_tail(al_tail(xs)));
  } else {
    return nullptr;
  }
}

/// True when neither `lslow` nor any `ft-br` target in `xs` points to a label inside `pfx-lbls`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_brs_outside_p(auto xs, auto lslow, auto pfx_lbls) {
  if (al_has(pfx_lbls, lslow)) {
    return nullptr;
  } else if (al_is_null(xs)) {
    return true;
  } else if (al_eq(al_head(al_head(xs)), al_sym("ft-br")) &&
    al_has(pfx_lbls, al_nth(int64_t{2}, al_head(xs)))) {
    return nullptr;
  } else {
    return xa_be_x64_sw_ft_brs_outside_p(al_tail(xs), lslow, pfx_lbls);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_scan(auto xs, auto k, auto tails, auto pfx_acc, auto pfx_lbls) {
  if (al_is_null(xs) || (k >= int64_t{32})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_x64_sw_ft_scan(
        r1,
        k,
        tails,
        al_cons(ins, pfx_acc),
        al_put(pfx_lbls, al_nth(int64_t{1}, ins), true)
      );
    } else if ((op == int64_t{5}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      const auto tgt = al_nth(int64_t{2}, ins);
      const auto has_lbl = (al_is_pair(r1) && (al_head(al_head(r1)) == int64_t{0}));
      const auto e0 = al_if(al_truthy(has_lbl), [&]() { return al_tail(r1); }, [&]() { return r1; });
      const auto has_mv = (al_is_pair(e0) && al_equal(al_head(e0), sexp(int64_t{150}, int64_t{224}, int64_t{0})));
      const auto epi_in = al_if(al_truthy(has_mv), [&]() { return al_tail(e0); }, [&]() { return e0; });
      const auto rem_after_epi = xa_be_x64_sw_ft_skip_epi(epi_in, int64_t{0});
      const auto ttail = al_get(tails, tgt);
      if ((!al_is_null(rem_after_epi)) &&
        (!al_is_null(ttail)) &&
        al_truthy(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, int64_t{4})) &&
        al_truthy(xa_be_x64_sw_ft_no_ref_p(
          al_if(al_truthy(has_lbl), [&]() { return r1; }, [&]() { return rem_after_epi; }),
          pfx_lbls
        )) &&
        al_truthy(xa_be_x64_sw_ft_brs_outside_p(pfx_acc, tgt, pfx_lbls))) {
        return al_list(
          al_reverse(pfx_acc),
          al_nth(int64_t{1}, ins),
          tgt,
          al_if(al_truthy(has_lbl), [&]() { return r1; }, [&]() { return rem_after_epi; }),
          has_mv
        );
      } else if ((!al_is_null(ttail)) && al_truthy(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, int64_t{4}))) {
        return xa_be_x64_sw_ft_scan(
          r1,
          al_fx_add(k, int64_t{1}),
          tails,
          al_cons(al_list(al_sym("ft-br"), al_nth(int64_t{1}, ins), tgt), pfx_acc),
          pfx_lbls
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_sw_ft_inst_ok_p(ins))) {
      return xa_be_x64_sw_ft_scan(
        r1,
        al_fx_add(k, int64_t{1}),
        tails,
        al_cons(ins, pfx_acc),
        pfx_lbls
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_ft_emit(auto xs, auto pro, auto cmod, auto pfx_acc, auto stubs_acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(pfx_acc), stubs_acc, cmod);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("ft-br"))) {
      const auto lp = xa_cmod_label(".Lswf_", cmod);
      const auto slbl = al_head(lp);
      const auto st1 = al_cons(al_list(int64_t{7}, al_nth(int64_t{2}, ins)), xa_rev_prepend(pro, al_cons(al_list(int64_t{0}, slbl), stubs_acc)));
      return xa_be_x64_sw_ft_emit(
        al_tail(xs),
        pro,
        al_tail(lp),
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), slbl), pfx_acc),
        st1
      );
    } else {
      return xa_be_x64_sw_ft_emit(al_tail(xs), pro, cmod, al_cons(ins, pfx_acc), stubs_acc);
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_sw_fallthrough_ret(auto ir, auto pre_pro, auto pro, auto rest, auto fr, auto spill_m, auto cmod) {
  if (al_truthy(xa_be_x64_fr_counted_p(fr)) ||
    (!(spill_m == int64_t{0})) ||
    (xa_list_len(pro) > int64_t{16}) ||
    (!al_truthy(xa_be_x64_sw_ft_pro_pure_p(pro)))) {
    return al_cons(ir, cmod);
  } else {
    const auto tails = xa_be_x64_sw_local_tails(rest, AlMap{});
    const auto sc = xa_be_x64_sw_ft_scan(rest, int64_t{0}, tails, nullptr, AlMap{});
    if (al_is_null(sc)) {
      return al_cons(ir, cmod);
    } else {
      const auto em = xa_be_x64_sw_ft_emit(al_nth(int64_t{0}, sc), pro, cmod, nullptr, nullptr);
      const auto pfx = al_nth(int64_t{0}, em);
      const auto stubs = al_reverse(al_nth(int64_t{1}, em));
      const auto cmod1 = al_nth(int64_t{2}, em);
      const auto win64_p = al_and(
        (!al_is_null(cmod)),
        [&]() -> AlVal {
          return xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod));
        }
      );
      if (al_truthy(win64_p) && (!al_is_null(stubs))) {
        return al_cons(ir, cmod);
      } else {
        const auto cc = al_nth(int64_t{1}, sc);
        const auto lslow = al_nth(int64_t{2}, sc);
        const auto rem = al_nth(int64_t{3}, sc);
        const auto has_mv = al_nth(int64_t{4}, sc);
        const auto lp = xa_cmod_label(".Lswp_", cmod1);
        const auto plbl = al_head(lp);
        const auto cmod2 = al_tail(lp);
        const auto fall_ok = (al_is_pair(rem) && al_equal(al_head(rem), al_list(int64_t{0}, lslow)));
        const auto slow_hdr = [&]() -> AlVal {
          if (al_truthy(fall_ok)) {
            return al_cons(al_list(int64_t{0}, plbl), pro);
          } else {
            return xa_append_fast(
              al_cons(al_list(int64_t{0}, plbl), pro),
              al_list(al_list(int64_t{7}, lslow))
            );
          }
        }();
        const auto ret_seq = [&]() -> AlVal {
          if (al_truthy(has_mv)) {
            return al_list(
              al_list(int64_t{5}, cc, plbl),
              sexp(int64_t{150}, int64_t{224}, int64_t{0}),
              sexp(int64_t{21})
            );
          } else {
            return al_list(al_list(int64_t{5}, cc, plbl), sexp(int64_t{21}));
          }
        }();
        const auto tail1 = al_if(al_is_null(stubs), [&]() { return rem; }, [&]() { return xa_append_fast(rem, stubs); });
        const auto ir1 = xa_append_fast(
          pre_pro,
          xa_append_fast(pfx, xa_append_fast(ret_seq, xa_append_fast(slow_hdr, tail1)))
        );
        return al_cons(ir1, cmod2);
      }
    }
  }
}

/// Match `(l.add (l.shl x 3) 8*k)` where `x` is a narrow `l.sext`/`l.zext` to `i64` (source width <= 32, so |x| <= 2^32)
/// and |8*k| <= 2^40, so `(x << 3) + 8*k` cannot wrap signed 64-bit and `(l.sar ... 3)` folds cleanly to `(l.add x k)`.
[[nodiscard]] AlVal xa_air_opt_l_match_sar3_add(auto a0, auto def_m, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")))) {
    return nullptr;
  } else {
    const auto da = al_get(def_m, xa_air_v_op_arg1(a0));
    if (!(al_is_pair(da) &&
      al_eq(al_head(da), al_sym("add-imm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, da)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto k8 = al_nth(int64_t{2}, da);
      const auto ds = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, da)));
      if (al_is_int(k8) &&
        (!al_is_f64(k8)) &&
        (al_mod(k8, int64_t{8}) == int64_t{0}) &&
        (k8 >= int64_t{-1099511627776LL}) &&
        (k8 <= int64_t{1099511627775LL}) &&
        al_is_pair(ds) &&
        al_eq(al_head(ds), al_sym("shl")) &&
        (al_nth(int64_t{2}, ds) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ds)), al_sym("var"))) {
        const auto xnm = xa_air_v_op_arg1(al_nth(int64_t{1}, ds));
        const auto ent = al_get(valtbl, xnm);
        const auto dty = al_if((al_is_pair(ent) && (!(al_is_null(al_nth(int64_t{1}, ent))))), [&]() { return al_str(al_nth(int64_t{1}, ent)); }, [&]() { return ""; });
        const auto dop = al_if((al_is_pair(ent) && (!(al_is_null(al_nth(int64_t{5}, ent))))), [&]() { return al_str(al_nth(int64_t{5}, ent)); }, [&]() { return ""; });
        const auto site = al_if((al_equal(dty, "i64") && (al_equal(dop, "l.sext") || al_equal(dop, "l.zext"))), [&]() { return xa_air_opt_licm_site(xnm, valtbl, blocks); }, [&]() { return nullptr; });
        const auto sargs = al_if(((!al_is_null(site)) && (!(al_is_null(al_nth(int64_t{1}, site))))), [&]() { return xa_air_inst_args(al_nth(int64_t{1}, site)); }, [&]() { return nullptr; });
        const auto src_op = [&]() -> AlVal {
          if (al_is_pair(sargs) &&
            al_eq(xa_air_v_op_tag(al_head(sargs)), al_sym("imm-type")) &&
            al_is_pair(al_tail(sargs))) {
            return al_nth(int64_t{1}, sargs);
          } else if (al_is_pair(sargs)) {
            return al_head(sargs);
          } else {
            return nullptr;
          }
        }();
        const auto sw = al_if(al_is_null(src_op), [&]() { return int64_t{0}; }, [&]() { return xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)); });
        if ((sw > int64_t{0}) && (sw <= int64_t{32})) {
          return al_cons(al_nth(int64_t{1}, ds), al_div(k8, int64_t{8}));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `a` is defined by `(l.add x y)` where one operand equals `b` and `srng` proves both `x, y >= 0`
/// with `hi(x) + hi(y) <= 2^63 - 1` (no unsigned 64-bit wrap), so `(l.ult a b)` is statically `'false`.
[[nodiscard]] AlVal xa_air_dp_ult_nonneg_add_p(auto a, auto b, auto srng, auto blocks, auto valtbl) {
  if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_eq(xa_air_v_op_tag(b), al_sym("var")))) {
    return nullptr;
  } else {
    const auto site = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks);
    if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
      return nullptr;
    } else {
      const auto ins = al_nth(int64_t{1}, site);
      const auto args = xa_air_inst_args(ins);
      if (!(al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)))) {
        return nullptr;
      } else {
        const auto x = al_nth(int64_t{0}, args);
        const auto y = al_nth(int64_t{1}, args);
        const auto other = [&]() -> AlVal {
          if (al_equal(x, b)) {
            return y;
          } else if (al_equal(y, b)) {
            return x;
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(other)) {
          return nullptr;
        } else {
          const auto ro = xa_air_opt_l_dp_op_srng(other, srng);
          const auto rb = xa_air_opt_l_dp_op_srng(b, srng);
          return (al_is_pair(ro) &&
            al_is_pair(rb) &&
            (!al_is_null(al_head(ro))) &&
            (al_head(ro) >= int64_t{0}) &&
            (!al_is_null(al_tail(ro))) &&
            (!al_is_null(al_head(rb))) &&
            (al_head(rb) >= int64_t{0}) &&
            (!al_is_null(al_tail(rb))) &&
            ((al_tail(ro) + al_tail(rb)) <= int64_t{9223372036854775807LL}));
        }
      }
    }
  }
}

/// Shared R2 fresh suffix allocator and memory-forwarding table helpers (placed here to keep `xa_air_fmt` < 3000 LOC).
[[nodiscard]] AlVal xa_air_r2_sfx_free_p(auto keys, auto sfx, auto tbl) {
  if (al_is_null(keys)) {
    return true;
  } else if (al_has(tbl, al_cat(al_head(keys), sfx))) {
    return nullptr;
  } else {
    return xa_air_r2_sfx_free_p(al_tail(keys), sfx, tbl);
  }
}

[[nodiscard]] AlVal xa_air_r2_pick_sfx(auto pfx, auto vkeys, auto bkeys, auto vt, auto bi, int64_t k) {
  const auto sfx = al_cat(pfx, al_cat(al_str(k), "_"));
  if (al_truthy(xa_air_r2_sfx_free_p(vkeys, sfx, vt)) &&
    al_truthy(xa_air_r2_sfx_free_p(bkeys, sfx, bi))) {
    return sfx;
  } else {
    return xa_air_r2_pick_sfx(pfx, vkeys, bkeys, vt, bi, al_fx_add(k, int64_t{1}));
  }
}

[[nodiscard]] int64_t xa_air_r2m_ty_sz(auto ty) {
  if (al_is_pair(ty) &&
    al_equal(al_head(ty), al_sym("vec")) &&
    al_equal(al_nth(int64_t{1}, ty), "f64") &&
    al_equal(al_nth(int64_t{2}, ty), int64_t{2})) {
    return int64_t{16};
  } else if (al_equal(ty, "f64") || al_equal(ty, "i64") || al_equal(ty, "val")) {
    return int64_t{8};
  } else if (al_equal(ty, "i32") || al_equal(ty, "f32")) {
    return int64_t{4};
  } else if (al_equal(ty, "i16")) {
    return int64_t{2};
  } else if (al_equal(ty, "i8")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

[[nodiscard]] std::string xa_air_r2m_ty_key(auto ty) {
  if (al_is_pair(ty)) {
    return al_cat("v:", al_cat(al_str(al_nth(int64_t{1}, ty)), al_cat(":", al_str(al_nth(int64_t{2}, ty)))));
  } else {
    return al_str(ty);
  }
}

/// Keep ONLY entries on the EXACT SAME base SSA name whose byte range `[ed, ed+es)` is strictly disjoint from `[d, d+sz)`.
/// Every entry on any different base SSA name (may alias!) and every overlapping entry on the same base is DROPPED.
[[nodiscard]] AlVal xa_air_r2m_kill(auto ent_list, auto base, int64_t d, int64_t sz, auto acc) {
  if (al_is_null(ent_list)) {
    return acc;
  } else {
    const auto e = al_head(ent_list);
    const auto eb = al_nth(int64_t{0}, e);
    const auto ed = al_nth(int64_t{2}, e);
    const auto es = al_nth(int64_t{3}, e);
    const auto keep = (al_equal(eb, base) && ((ed >= al_fx_add(d, sz)) || (d >= al_fx_add(ed, es))));
    return xa_air_r2m_kill(
      al_tail(ent_list),
      base,
      d,
      sz,
      al_if(al_truthy(keep), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
    );
  }
}

/// Transitively chase `sub-m` with cycle detection (fail-closed -> nil).
// local
[[nodiscard]] AlVal xa_air_r2m_chase(auto op, auto sm, auto seen, int64_t fuel) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return op;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(op);
    if (al_has(seen, vn)) {
      return nullptr;
    } else {
      const auto nx = al_get(sm, vn);
      if (al_is_null(nx)) {
        return op;
      } else {
        return xa_air_r2m_chase(nx, sm, al_put(seen, vn, true), al_fx_sub(fuel, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2m_flatten(auto ks, auto sm, int64_t lim, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = xa_air_r2m_chase(al_get(sm, al_head(ks)), sm, al_put(AlMap{}, al_head(ks), true), lim);
    if (al_is_null(v)) {
      return nullptr;
    } else {
      return xa_air_r2m_flatten(al_tail(ks), sm, lim, al_put(acc, al_head(ks), v));
    }
  }
}

[[nodiscard]] AlVal xa_air_r2m_find(auto ent_list, auto base, auto ty, int64_t d) {
  if (al_is_null(ent_list)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(ent_list)), base) &&
    al_equal(al_nth(int64_t{1}, al_head(ent_list)), ty) &&
    (al_nth(int64_t{2}, al_head(ent_list)) == d)) {
    return al_head(ent_list);
  } else {
    return xa_air_r2m_find(al_tail(ent_list), base, ty, d);
  }
}

/// True when `attrs` contains only harmless fixnum-kind hints (`k0`/`k1`) or is nil.
[[nodiscard]] AlVal xa_air_r2jt_attrs_ok_p(auto attrs) {
  if (al_is_null(attrs)) {
    return true;
  } else if (al_is_pair(al_head(attrs)) &&
    (al_equal(al_str(al_head(al_head(attrs))), "k0") ||
      al_equal(al_str(al_head(al_head(attrs))), "k1"))) {
    return xa_air_r2jt_attrs_ok_p(al_tail(attrs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_air_r2v_def_pos(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m, auto pos_m) {
  if (i >= n) {
    return al_cons(def_m, pos_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      return xa_air_r2v_def_pos(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(def_m, dn, ins),
        al_put(pos_m, dn, i)
      );
    } else {
      return xa_air_r2v_def_pos(insts, al_fx_add(i, int64_t{1}), n, def_m, pos_m);
    }
  }
}

[[nodiscard]] AlVal xa_air_r2v_ro_pure_p(auto op) {
  return (al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "h.const") ||
    al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.broadcast") ||
    al_equal(op, "v.pack") ||
    al_equal(op, "v.packh") ||
    al_equal(op, "v.extract"));
}

