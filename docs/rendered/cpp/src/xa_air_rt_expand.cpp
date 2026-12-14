// [Alien pure view (cpp) | 247 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_rt_s_fact_add_loop(auto fs, auto xs, auto a, auto b, auto c, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_room_keys(auto ks, auto d, auto p, auto lim, auto zcap);
[[nodiscard]] AlVal xa_air_rt_s_rel_map(auto syms, auto m);
[[nodiscard]] AlVal xa_air_rt_s_cmp_facts_lin(auto op, auto a, auto b, auto pol, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_conj_facts(auto cs, auto pol, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_assign(auto fs, auto x, auto e, auto env);
[[nodiscard]] AlVal xa_air_rt_s_assign_lin(auto fs, auto x, auto l);
[[nodiscard]] AlVal xa_air_rt_s_small_top_p(auto fs, auto l, auto w);
[[nodiscard]] AlVal xa_air_rt_s_expr_type(auto x, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_unop_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_binop_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_binop_target(auto op);
[[nodiscard]] AlVal xa_air_rt_s_shift_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_shift_expr(auto op, auto a, auto b);
[[nodiscard]] AlVal xa_air_rt_s_if_value(auto c, auto a, auto b);
[[nodiscard]] AlVal xa_air_rt_s_emit_elided_load(auto w, auto extra_off, auto sl, auto idx_src, auto idx, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_read_span(auto e, auto env);
[[nodiscard]] AlVal xa_air_rt_s_after_read(auto e, auto env, auto entry, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_sym_names(auto syms, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_atomic_form(auto x, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_mmio_form(auto x, auto env, auto fs, auto write_p);
[[nodiscard]] AlVal xa_air_rt_s_stmt(auto x, auto env, auto fs, auto brk);
[[nodiscard]] AlVal xa_air_rt_s_bl_cond_p(auto c, auto env);
[[nodiscard]] AlVal xa_air_rt_s_bl_fold(auto op, auto acc, auto xs);
[[nodiscard]] AlVal xa_air_rt_s_bl_bits_args(auto xs, auto pol, auto env, auto fs, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_bl_if(auto c, auto a, auto b, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_bl_ret_pair(auto xs, auto env);
[[nodiscard]] AlVal xa_air_rt_s_fold_and(auto c, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_fold_and_loop(auto xs, auto env, auto fs, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_inv_args(auto xs, auto assigned, auto pfx, auto st, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_split_last(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_binds_sym_p(auto bs, auto v);
[[nodiscard]] AlVal xa_air_rt_s_tag_form(auto xs, int64_t keep, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_push_binds_rev(auto rbs, auto rest);
[[nodiscard]] AlVal xa_air_rt_s_subst_stk_loop(auto work, auto vals, auto v, auto k);
[[nodiscard]] AlVal xa_air_rt_s_pop_n(auto vals, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_while(auto x, auto env, auto fs, auto brk);
[[nodiscard]] AlVal xa_air_rt_s_lookup_struct(auto sname, auto env);
[[nodiscard]] AlVal xa_air_rt_s_lookup_field(auto sname, auto fname, auto env);
[[nodiscard]] AlVal xa_air_rt_s_check_def_attrs(auto as, auto isr_p);
[[nodiscard]] AlVal xa_air_rt_s_expand_call_leaf(auto callee, auto args, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_push_visits(auto cs, auto stk);
[[nodiscard]] AlVal xa_air_rt_s_fold_cond(auto c, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_fold_or_loop(auto cs, auto env, auto fs, auto acc);
[[nodiscard]] AlVal xa_air_rt_s_emit_if_fused(auto c, auto then_s, auto else_s, auto has_else);
[[nodiscard]] AlVal xa_air_rt_s_has_continue_p(auto wl);
[[nodiscard]] AlVal xa_air_rt_s_sym_eq_p(auto a, auto b, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_emit_versioned(auto lens, auto slow, auto fast, auto fs, auto depth, auto assigned);
[[nodiscard]] AlVal xa_air_rt_s_isa_expr_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_isa_stmt_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_isa_mv_p(auto op);
[[nodiscard]] AlVal xa_air_rt_s_expand_isa_expr(auto x, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_expand_isa_stmt(auto x, auto env, auto fs);
[[nodiscard]] AlVal xa_air_rt_s_expand_let_mv(auto x, auto env, auto fs, auto brk);

/// Returns true if form x is a proper list of exact length n.
[[nodiscard]] AlVal xa_air_rt_s_form_p(auto x, auto n) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(xa_air_proper_list_p(x), [&]() -> AlVal { return (xa_list_len(x) == n); });
    }
  );
}

/// Validates a typed Alien-S identifier symbol, rejecting empty, nil/t, and reserved xa-s- names.
[[nodiscard]] AlVal xa_air_rt_s_name(auto x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    const auto s = al_str(x);
    if (al_len(s) == int64_t{0}) {
      throw std::runtime_error(al_str("Alien-S: empty identifier"));
    } else if ((al_len(s) >= int64_t{5}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "xa-s-")) {
      throw std::runtime_error(al_str("Alien-S: names beginning with xa-s- are reserved"));
    } else {
      return s;
    }
  } else {
    throw std::runtime_error(al_str("Alien-S: expected an identifier"));
  }
}

/// Looks up an identifier in the typed Alien-S lexical environment or fails on unbound names.
[[nodiscard]] AlVal xa_air_rt_s_binding(auto x, auto env) {
  const auto nm = xa_air_rt_s_name(x);
  const auto entry = xa_sb_get(nm, env);
  if (al_is_null(entry)) {
    throw std::runtime_error(al_str(al_cat("Alien-S: unbound name ", nm)));
  } else {
    return al_tail(entry);
  }
}

/// Resolves a borrowed byte-slice parameter binding, rejecting scalar i64 locals.
[[nodiscard]] AlVal xa_air_rt_s_slice(auto x, auto env) {
  const auto b = xa_air_rt_s_binding(x, env);
  if (al_is_pair(b)) {
    return b;
  } else {
    throw std::runtime_error(al_str("Alien-S: expected a (slice u8) parameter"));
  }
}

/// Resolve a writable (slice u8 mut) parameter binding, rejecting read-only slices and scalars.
[[nodiscard]] AlVal xa_air_rt_s_mut_slice(auto x, auto env) {
  const auto b = xa_air_rt_s_binding(x, env);
  if (al_is_pair(b) && al_truthy(al_nth(int64_t{2}, b))) {
    return b;
  } else {
    throw std::runtime_error(al_str("Alien-S: put! requires a (slice u8 mut) parameter"));
  }
}

/// Parses typed Alien-S parameters into the lexical env, flattened 64-bit ABI params, and hoisted ptr binds.
[[nodiscard]] AlVal xa_air_rt_s_params(auto ps, auto env, auto abi_rev, auto ptr_rev) {
  if (al_is_null(ps)) {
    return al_list(env, al_reverse(abi_rev), al_reverse(ptr_rev));
  } else {
    const auto p = al_head(ps);
    const auto valid = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(p, int64_t{2}))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: expected (name type) parameter"));
      }
    }();
    const auto nm = xa_air_rt_s_name(al_head(p));
    const auto ty = al_nth(int64_t{1}, p);
    if (!(al_is_null(xa_sb_get(nm, env)))) {
      throw std::runtime_error(al_str(al_cat("Alien-S: duplicate parameter ", nm)));
    } else if (al_eq(ty, al_sym("i64"))) {
      return xa_air_rt_s_params(
        al_tail(ps),
        xa_sb_put(nm, al_sym("i64"), env),
        al_cons(p, abi_rev),
        ptr_rev
      );
    } else if (al_equal(ty, sexp(al_sym("slice"), al_sym("u8"))) ||
      al_equal(ty, sexp(al_sym("slice"), al_sym("u8"), al_sym("mut")))) {
      const auto base = al_sym(al_cat("xa-s-base-", nm));
      const auto len = al_sym(al_cat("xa-s-len-", nm));
      const auto ptr = al_sym(al_cat("xa-s-ptr-", nm));
      const auto mut = al_equal(ty, sexp(al_sym("slice"), al_sym("u8"), al_sym("mut")));
      return xa_air_rt_s_params(
        al_tail(ps),
        xa_sb_put(nm, al_list(ptr, len, mut, base), env),
        al_cons(al_list(len, al_sym("i64")), al_cons(al_list(base, al_sym("i64")), abi_rev)),
        al_cons(al_list(ptr, al_sym("ptr"), al_list(al_sym("i64->ptr"), base)), ptr_rev)
      );
    } else {
      throw std::runtime_error(al_str("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter"));
    }
  }
}

/// Atom naming the constant zero in bounds facts.
[[nodiscard]] AlVal xa_air_rt_s_zero() {
  return "xa-s-zero";
}

/// Returns true if k is an integer with |k| < 2^31, the only constants bounds facts carry.
[[nodiscard]] AlVal xa_air_rt_s_small_p(auto k) {
  return (al_is_int(k) &&
    (!al_is_f64(k)) &&
    (k >= int64_t{-2147483648}) &&
    (k <= int64_t{2147483647}));
}

/// Records the tightest fact per pair. Bounds relative to zero may describe the entire signed range.
[[nodiscard]] AlVal xa_air_rt_s_fact_add(auto fs, auto a, auto b, auto c) {
  if (!(al_truthy(xa_air_rt_s_small_p(c)) ||
    ((al_equal(a, xa_air_rt_s_zero()) || al_equal(b, xa_air_rt_s_zero())) &&
      (c >= int64_t{-9223372036854775807LL-1}) &&
      (c <= al_big_int("9223372036854775808"))))) {
    return fs;
  } else if (al_equal(a, b) && (c >= int64_t{0})) {
    return fs;
  } else {
    return xa_air_rt_s_fact_add_loop(fs, fs, a, b, c, nullptr);
  }
}

/// Scans for an existing (a b c') fact: keeps fs when c' <= c, replaces it when c is tighter, else prepends.
[[nodiscard]] AlVal xa_air_rt_s_fact_add_loop(auto fs, auto xs, auto a, auto b, auto c, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_list(a, b, c), fs);
  } else if (al_equal(al_nth(int64_t{0}, al_head(xs)), a) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), b)) {
    if (al_nth(int64_t{2}, al_head(xs)) <= c) {
      return fs;
    } else {
      return xa_rev_prepend(acc, al_cons(al_list(a, b, c), al_tail(xs)));
    }
  } else {
    return xa_air_rt_s_fact_add_loop(fs, al_tail(xs), a, b, c, al_cons(al_head(xs), acc));
  }
}

/// Records every fact of xs into fs.
[[nodiscard]] AlVal xa_air_rt_s_fact_add_all(auto fs, auto xs) {
  if (al_is_null(xs)) {
    return fs;
  } else {
    return xa_air_rt_s_fact_add_all(
      xa_air_rt_s_fact_add(
        fs,
        al_nth(int64_t{0}, al_head(xs)),
        al_nth(int64_t{1}, al_head(xs)),
        al_nth(int64_t{2}, al_head(xs))
      ),
      al_tail(xs)
    );
  }
}

/// One Bellman-Ford pass: each fact (a b c) relaxes edge b -> a with weight c; returns (changed . dist).
[[nodiscard]] AlVal xa_air_rt_s_relax(auto cs, auto dist, auto changed) {
  if (al_is_null(cs)) {
    return al_cons(changed, dist);
  } else {
    const auto c = al_head(cs);
    const auto db = xa_sb_get_val(al_nth(int64_t{1}, c), dist);
    if (al_is_null(db)) {
      return xa_air_rt_s_relax(al_tail(cs), dist, changed);
    } else {
      const auto nd = (db + al_nth(int64_t{2}, c));
      const auto da = xa_sb_get_val(al_nth(int64_t{0}, c), dist);
      if (al_is_null(da) || (nd < da)) {
        return xa_air_rt_s_relax(al_tail(cs), xa_sb_put(al_nth(int64_t{0}, c), nd, dist), true);
      } else {
        return xa_air_rt_s_relax(al_tail(cs), dist, changed);
      }
    }
  }
}

/// Repeats relaxation passes until stable; returns nil if a pass still changes after the bound (contradictory facts).
[[nodiscard]] AlVal xa_air_rt_s_dists_loop(auto fs, auto dist, auto rounds) {
  const auto r = xa_air_rt_s_relax(fs, dist, nullptr);
  if (al_is_null(al_head(r))) {
    return al_tail(r);
  } else if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_rt_s_dists_loop(fs, al_tail(r), al_fx_sub(rounds, int64_t{1}));
  }
}

/// Maps each atom x reachable from src to the tightest c with x - src <= c, or nil when the facts contradict.
[[nodiscard]] AlVal xa_air_rt_s_dists(auto fs, auto src) {
  return xa_air_rt_s_dists_loop(fs, xa_sb_put(src, int64_t{0}, AlMap{}), xa_list_len(fs));
}

/// Returns the tightest derivable c with a - b <= c, or nil when unbounded or contradictory.
[[nodiscard]] AlVal xa_air_rt_s_bound(auto fs, auto a, auto b) {
  if (al_equal(a, b)) {
    return int64_t{0};
  } else {
    const auto d = xa_air_rt_s_dists(fs, b);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return xa_sb_get_val(a, d);
    }
  }
}

/// Returns true if fs holds a direct fact (a b c') with c' <= c (the common one-step case, no path search).
[[nodiscard]] AlVal xa_air_rt_s_direct_p(auto fs, auto a, auto b, auto c) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(fs)), a) &&
    al_equal(al_nth(int64_t{1}, al_head(fs)), b) &&
    (al_nth(int64_t{2}, al_head(fs)) <= c)) {
    return true;
  } else {
    return xa_air_rt_s_direct_p(al_tail(fs), a, b, c);
  }
}

/// Returns true if a - b <= c follows from fs.
[[nodiscard]] AlVal xa_air_rt_s_prove(auto fs, auto a, auto b, auto c) {
  if (al_truthy(xa_air_rt_s_direct_p(fs, a, b, c))) {
    return true;
  } else {
    const auto k = xa_air_rt_s_bound(fs, a, b);
    return ((!al_is_null(k)) && (k <= c));
  }
}

/// Reverses every fact edge, so distances from x give bounds of x - y instead of y - x.
[[nodiscard]] AlVal xa_air_rt_s_rev(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    return xa_air_rt_s_rev(
      al_tail(fs),
      al_cons(al_list(
        al_nth(int64_t{1}, al_head(fs)),
        al_nth(int64_t{0}, al_head(fs)),
        al_nth(int64_t{2}, al_head(fs))
      ), acc)
    );
  }
}

/// Collects the distinct atoms mentioned by fs onto acc.
[[nodiscard]] AlVal xa_air_rt_s_atoms(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto a = al_nth(int64_t{0}, al_head(fs));
    const auto b = al_nth(int64_t{1}, al_head(fs));
    const auto acc1 = al_if(al_truthy(xa_air_rt_in_list_p(a, acc)), [&]() { return acc; }, [&]() { return al_cons(a, acc); });
    return xa_air_rt_s_atoms(
      al_tail(fs),
      al_if(al_truthy(xa_air_rt_in_list_p(b, acc1)), [&]() { return acc1; }, [&]() { return al_cons(b, acc1); })
    );
  }
}

/// Adds edge (atom src 0) for every atom, giving one source that reaches the whole fact graph.
[[nodiscard]] AlVal xa_air_rt_s_src_edges(auto atoms, auto src, auto acc) {
  if (al_is_null(atoms)) {
    return acc;
  } else {
    return xa_air_rt_s_src_edges(
      al_tail(atoms),
      src,
      al_cons(al_list(al_head(atoms), src, int64_t{0}), acc)
    );
  }
}

/// Returns true unless fs is contradictory (a negative cycle, i.e. an unreachable program point).
[[nodiscard]] AlVal xa_air_rt_s_feasible_p(auto fs) {
  return (!(al_is_null(xa_air_rt_s_dists(
    xa_air_rt_s_src_edges(xa_air_rt_s_atoms(fs, nullptr), "xa-s-src", fs),
    "xa-s-src"
  ))));
}

/// Splits fs around atom x into (ins outs rest): ins are (u x c) facts and outs are (x v c) facts. A self-loop
/// (x x c) (c < 0: contradictory facts, an unreachable point) moves to rest as (zero zero c), keeping the
/// contradiction without mentioning x.
[[nodiscard]] AlVal xa_air_rt_s_split(auto fs, auto x, auto ins, auto outs, auto rest) {
  if (al_is_null(fs)) {
    return al_list(ins, outs, rest);
  } else if (al_equal(al_nth(int64_t{0}, al_head(fs)), x) &&
    al_equal(al_nth(int64_t{1}, al_head(fs)), x)) {
    return xa_air_rt_s_split(
      al_tail(fs),
      x,
      ins,
      outs,
      al_cons(al_list(xa_air_rt_s_zero(), xa_air_rt_s_zero(), al_nth(int64_t{2}, al_head(fs))), rest)
    );
  } else if (al_equal(al_nth(int64_t{1}, al_head(fs)), x)) {
    return xa_air_rt_s_split(al_tail(fs), x, al_cons(al_head(fs), ins), outs, rest);
  } else if (al_equal(al_nth(int64_t{0}, al_head(fs)), x)) {
    return xa_air_rt_s_split(al_tail(fs), x, ins, al_cons(al_head(fs), outs), rest);
  } else {
    return xa_air_rt_s_split(al_tail(fs), x, ins, outs, al_cons(al_head(fs), rest));
  }
}

/// Combines one (u x c1) fact with every (x v c2) fact into u - v <= c1 + c2.
[[nodiscard]] AlVal xa_air_rt_s_elim_pair(auto in, auto outs, auto fs) {
  if (al_is_null(outs)) {
    return fs;
  } else {
    return xa_air_rt_s_elim_pair(
      in,
      al_tail(outs),
      xa_air_rt_s_fact_add(
        fs,
        al_nth(int64_t{0}, in),
        al_nth(int64_t{1}, al_head(outs)),
        (al_nth(int64_t{2}, in) + al_nth(int64_t{2}, al_head(outs)))
      )
    );
  }
}

/// Combines every (u x c1) fact with every (x v c2) fact.
[[nodiscard]] AlVal xa_air_rt_s_elim_ins(auto ins, auto outs, auto fs) {
  if (al_is_null(ins)) {
    return fs;
  } else {
    return xa_air_rt_s_elim_ins(al_tail(ins), outs, xa_air_rt_s_elim_pair(al_head(ins), outs, fs));
  }
}

/// True when string s[i..end-1] consists of one or more ASCII digits.
[[nodiscard]] AlVal xa_air_rt_s_digits_p(auto s, auto i, auto end) {
  if (i >= end) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_air_rt_s_digits_p(s, al_fx_add(i, int64_t{1}), end);
    } else {
      return nullptr;
    }
  }
}

/// True when atom a is a derived `xa-s-sar-<k>-<len-nm>` atom for slice length atom `len-nm`.
[[nodiscard]] AlVal xa_air_rt_s_sar_of_len_p(auto a, auto len_nm) {
  const auto slen = (int64_t{1} + al_len(len_nm));
  const auto alen = al_len(a);
  return al_and(
    (alen > (int64_t{9} + slen)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_sub(a, int64_t{0}, int64_t{9}), "xa-s-sar-"),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_sub(a, (alen - slen), alen), al_cat("-", len_nm)),
            [&]() -> AlVal {
              return xa_air_rt_s_digits_p(a, int64_t{9}, (alen - slen));
            }
          );
        }
      );
    }
  );
}

/// Collects all derived `xa-s-sar-<k>-<len-nm>` atoms present in `atoms`.
[[nodiscard]] AlVal xa_air_rt_s_sar_atoms_for(auto atoms, auto len_nm, auto acc) {
  if (al_is_null(atoms)) {
    return acc;
  } else {
    const auto a = al_head(atoms);
    return xa_air_rt_s_sar_atoms_for(
      al_tail(atoms),
      len_nm,
      al_if(al_truthy(xa_air_rt_s_sar_of_len_p(a, len_nm)), [&]() { return al_cons(a, acc); }, [&]() { return acc; })
    );
  }
}

/// Forgets a single atom x while keeping every implied fact between other atoms (Fourier-Motzkin elimination).
[[nodiscard]] AlVal xa_air_rt_s_elim_one(auto fs, auto x) {
  const auto sp = xa_air_rt_s_split(fs, x, nullptr, nullptr, nullptr);
  return xa_air_rt_s_elim_ins(
    al_nth(int64_t{0}, sp),
    al_nth(int64_t{1}, sp),
    al_nth(int64_t{2}, sp)
  );
}

/// Eliminates each atom in xs using single-atom Fourier-Motzkin elimination.
[[nodiscard]] AlVal xa_air_rt_s_elim_ones(auto fs, auto xs) {
  if (al_is_null(xs)) {
    return fs;
  } else {
    return xa_air_rt_s_elim_ones(xa_air_rt_s_elim_one(fs, al_head(xs)), al_tail(xs));
  }
}

/// Forgets derived MMIO base-alignment atoms (`xa-s-al4-<len-nm>`, `xa-s-al8-<len-nm>`) for slice length `len-nm`.
[[nodiscard]] AlVal xa_air_rt_s_elim_mmio_align(auto fs, auto len_nm) {
  return xa_air_rt_s_elim_ones(
    fs,
    al_list(al_cat("xa-s-al4-", len_nm), al_cat("xa-s-al8-", len_nm))
  );
}

/// Forgets atom x (and any derived `xa-s-sar-*-<x>` and MMIO-alignment atoms when x is a slice length), keeping implied facts.
[[nodiscard]] AlVal xa_air_rt_s_elim(auto fs, auto x) {
  const auto fs1 = xa_air_rt_s_elim_one(fs, x);
  if ((al_len(x) >= int64_t{9}) && al_equal(al_sub(x, int64_t{0}, int64_t{9}), "xa-s-len-")) {
    return xa_air_rt_s_elim_mmio_align(
      xa_air_rt_s_elim_ones(
        fs1,
        xa_air_rt_s_sar_atoms_for(xa_air_rt_s_atoms(fs1, nullptr), x, nullptr)
      ),
      x
    );
  } else {
    return fs1;
  }
}

/// Eliminates every atom named in xs.
[[nodiscard]] AlVal xa_air_rt_s_elim_all(auto fs, auto xs) {
  if (al_is_null(xs)) {
    return fs;
  } else {
    return xa_air_rt_s_elim_all(xa_air_rt_s_elim(fs, al_head(xs)), al_tail(xs));
  }
}

/// Rewrites facts for x := x + k: (x b c) becomes (x b c+k) and (a x c) becomes (a x c-k); a self-loop
/// (x x c) is unchanged by the shift.
[[nodiscard]] AlVal xa_air_rt_s_shift(auto fs, auto x, auto k, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto a = al_nth(int64_t{0}, f);
    const auto b = al_nth(int64_t{1}, f);
    const auto c = al_nth(int64_t{2}, f);
    return xa_air_rt_s_shift(
      al_tail(fs),
      x,
      k,
      [&]() -> AlVal {
        if (al_equal(a, x) && al_equal(b, x)) {
          return xa_air_rt_s_fact_add(acc, a, b, c);
        } else if (al_equal(a, x)) {
          return xa_air_rt_s_fact_add(acc, a, b, (c + k));
        } else if (al_equal(b, x)) {
          return xa_air_rt_s_fact_add(acc, a, b, (c - k));
        } else {
          return xa_air_rt_s_fact_add(acc, a, b, c);
        }
      }()
    );
  }
}

/// Returns the larger of two bounds.
[[nodiscard]] AlVal xa_air_rt_s_max(auto a, auto b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Adds the join of both paths' bounds of each a - src (a in atoms) to acc.
[[nodiscard]] AlVal xa_air_rt_s_join_dst(auto atoms, auto src, auto d1, auto d2, auto acc) {
  if (al_is_null(atoms)) {
    return acc;
  } else {
    const auto a = al_head(atoms);
    const auto e1 = al_if((al_is_null(d1) || al_equal(a, src)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(a, d1); });
    const auto e2 = al_if((al_is_null(d2) || al_equal(a, src)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(a, d2); });
    return xa_air_rt_s_join_dst(
      al_tail(atoms),
      src,
      d1,
      d2,
      al_if((al_is_null(e1) || al_is_null(e2)), [&]() { return acc; }, [&]() { return xa_air_rt_s_fact_add(acc, a, src, xa_air_rt_s_max(e1, e2)); })
    );
  }
}

/// Adds joined bounds for every source atom in srcs.
[[nodiscard]] AlVal xa_air_rt_s_join_src(auto srcs, auto atoms, auto f1, auto f2, auto acc) {
  if (al_is_null(srcs)) {
    return acc;
  } else {
    const auto b = al_head(srcs);
    return xa_air_rt_s_join_src(
      al_tail(srcs),
      atoms,
      f1,
      f2,
      xa_air_rt_s_join_dst(atoms, b, xa_air_rt_s_dists(f1, b), xa_air_rt_s_dists(f2, b), acc)
    );
  }
}

/// Keeps the atoms of xs that also occur in ys.
[[nodiscard]] AlVal xa_air_rt_s_common(auto xs, auto ys, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_truthy(xa_air_rt_in_list_p(al_head(xs), ys))) {
    return xa_air_rt_s_common(al_tail(xs), ys, al_cons(al_head(xs), acc));
  } else {
    return xa_air_rt_s_common(al_tail(xs), ys, acc);
  }
}

/// Facts holding after either of two paths: every bound derivable on both, at the weaker constant
/// (only atoms mentioned on both paths can be bounded on both; a contradictory path contributes nothing).
[[nodiscard]] AlVal xa_air_rt_s_join(auto f1, auto f2) {
  if (al_equal(f1, f2)) {
    return f1;
  } else if (!al_truthy(xa_air_rt_s_feasible_p(f1))) {
    return f2;
  } else if (!al_truthy(xa_air_rt_s_feasible_p(f2))) {
    return f1;
  } else {
    const auto atoms = xa_air_rt_s_common(
      xa_air_rt_s_atoms(f1, nullptr),
      xa_air_rt_s_atoms(f2, nullptr),
      nullptr
    );
    return xa_air_rt_s_join_src(atoms, atoms, f1, f2, nullptr);
  }
}

/// Joins a list of break-point fact sets into fs.
[[nodiscard]] AlVal xa_air_rt_s_join_all(auto fss, auto fs) {
  if (al_is_null(fss)) {
    return fs;
  } else {
    return xa_air_rt_s_join_all(al_tail(fss), xa_air_rt_s_join(al_head(fss), fs));
  }
}

/// Returns true if the source expression x mentions any symbol in names.
[[nodiscard]] AlVal xa_air_rt_s_mentions_p(auto stk, auto names) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk))) {
    if (al_truthy(xa_air_rt_in_list_p(al_head(stk), names))) {
      return true;
    } else {
      return xa_air_rt_s_mentions_p(al_tail(stk), names);
    }
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_rt_s_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      names
    );
  } else {
    return xa_air_rt_s_mentions_p(al_tail(stk), names);
  }
}

/// Collects the names assigned by set! anywhere in a statement worklist (conservatively ignoring shadowing).
[[nodiscard]] AlVal xa_air_rt_s_assigned(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_rt_s_assigned(al_tail(stk), acc);
  } else if (al_eq(al_head(al_head(stk)), al_sym("set!")) &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(stk)))) {
    const auto nm = al_str(al_nth(int64_t{1}, al_head(stk)));
    return xa_air_rt_s_assigned(
      al_tail(stk),
      al_if(al_truthy(xa_air_rt_in_list_p(nm, acc)), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  } else {
    return xa_air_rt_s_assigned(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  }
}

/// Returns true if atom p plus constant k stays in i64 range: some fact bounds p away from the end k moves toward.
/// Against zero the bound itself must leave room (k > 0: p <= e needs e <= INT64_MAX - k; k < 0: p >= -e needs
/// e <= 2^63 + k); against another atom y (itself in i64 range) it must keep a margin of |k|.
[[nodiscard]] AlVal xa_air_rt_s_room_p(auto fs, auto p, auto k) {
  if (al_equal(p, xa_air_rt_s_zero()) || (k == int64_t{0})) {
    return true;
  } else if ((al_len(p) >= int64_t{9}) &&
    al_equal(al_sub(p, int64_t{0}, int64_t{9}), "xa-s-sar-") &&
    al_truthy(xa_air_rt_s_small_p(k))) {
    return true;
  } else if (k > int64_t{0}) {
    return xa_air_rt_s_room_keys(
      xa_air_rt_s_atoms(fs, nullptr),
      xa_air_rt_s_dists(xa_air_rt_s_rev(fs, nullptr), p),
      p,
      (int64_t{0} - k),
      (int64_t{9223372036854775807LL} - k)
    );
  } else {
    return xa_air_rt_s_room_keys(
      xa_air_rt_s_atoms(fs, nullptr),
      xa_air_rt_s_dists(fs, p),
      p,
      k,
      (al_big_int("9223372036854775808") + k)
    );
  }
}

/// Scans atoms ks for zero bounded by at most zcap in distance map d, or another non-p atom bounded by at most lim.
[[nodiscard]] AlVal xa_air_rt_s_room_keys(auto ks, auto d, auto p, auto lim, auto zcap) {
  if (al_is_null(ks) || al_is_null(d)) {
    return nullptr;
  } else {
    const auto e = al_if(al_equal(al_head(ks), p), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_head(ks), d); });
    if (al_is_null(e)) {
      return xa_air_rt_s_room_keys(al_tail(ks), d, p, lim, zcap);
    } else if (al_equal(al_head(ks), xa_air_rt_s_zero())) {
      if (e <= zcap) {
        return true;
      } else {
        return xa_air_rt_s_room_keys(al_tail(ks), d, p, lim, zcap);
      }
    } else if (e <= lim) {
      return true;
    } else {
      return xa_air_rt_s_room_keys(al_tail(ks), d, p, lim, zcap);
    }
  }
}

/// Collects the symbols occurring anywhere in the forms of worklist stk onto acc.
[[nodiscard]] AlVal xa_air_rt_s_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_sym(al_head(stk))) {
    return xa_air_rt_s_syms(
      al_tail(stk),
      al_if((al_is_null(al_head(stk)) || al_truthy(xa_air_rt_in_list_p(al_head(stk), acc))), [&]() { return acc; }, [&]() { return al_cons(al_head(stk), acc); })
    );
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_rt_s_syms(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else {
    return xa_air_rt_s_syms(al_tail(stk), acc);
  }
}

/// Collects the symbols of the forms in stk that can carry an index-relevant value onto acc: subforms headed by
/// slice/field loads yield loaded data, so neither their slice nor their index symbols count.
[[nodiscard]] AlVal xa_air_rt_s_flow_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_sym(al_head(stk))) {
    return xa_air_rt_s_flow_syms(
      al_tail(stk),
      al_if((al_is_null(al_head(stk)) || al_truthy(xa_air_rt_in_list_p(al_head(stk), acc))), [&]() { return acc; }, [&]() { return al_cons(al_head(stk), acc); })
    );
  } else if (al_is_pair(al_head(stk)) &&
    al_truthy(xa_air_rt_in_list_p(
      al_head(al_head(stk)),
      sexp(
        al_sym("at"),
        al_sym("at-unchecked"),
        al_sym("load-u16"),
        al_sym("load-u32"),
        al_sym("load-u64"),
        al_sym("field-get")
      )
    ))) {
    return xa_air_rt_s_flow_syms(al_tail(stk), acc);
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_rt_s_flow_syms(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else {
    return xa_air_rt_s_flow_syms(al_tail(stk), acc);
  }
}

/// Collects locals and slice lengths that can affect an index through a linear alias or a bounded ALU op.
[[nodiscard]] AlVal xa_air_rt_s_value_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    if (al_is_sym(x)) {
      return xa_air_rt_s_value_syms(
        al_tail(stk),
        al_if((al_is_null(x) || al_truthy(xa_air_rt_in_list_p(x, acc))), [&]() { return acc; }, [&]() { return al_cons(x, acc); })
      );
    } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{2})) && al_eq(al_head(x), al_sym("len"))) {
      return xa_air_rt_s_value_syms(al_cons(al_nth(int64_t{1}, x), al_tail(stk)), acc);
    } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) &&
      al_truthy(xa_air_rt_in_list_p(
        al_head(x),
        sexp(
          al_sym("+"),
          al_sym("-"),
          al_sym("*"),
          al_sym("bit-and"),
          al_sym("shr"),
          al_sym("shl"),
          al_sym("sar")
        )
      ))) {
      return xa_air_rt_s_value_syms(
        al_cons(al_nth(int64_t{1}, x), al_cons(al_nth(int64_t{2}, x), al_tail(stk))),
        acc
      );
    } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{4})) && al_eq(al_head(x), al_sym("if"))) {
      return xa_air_rt_s_value_syms(
        al_cons(al_nth(int64_t{2}, x), al_cons(al_nth(int64_t{3}, x), al_tail(stk))),
        acc
      );
    } else {
      return xa_air_rt_s_value_syms(al_tail(stk), acc);
    }
  }
}

/// Adds the symbols of xs missing from rel; returns (changed . rel).
[[nodiscard]] AlVal xa_air_rt_s_rel_add(auto xs, auto rel, auto changed) {
  if (al_is_null(xs)) {
    return al_cons(changed, rel);
  } else if (al_truthy(xa_air_rt_in_list_p(al_head(xs), rel))) {
    return xa_air_rt_s_rel_add(al_tail(xs), rel, changed);
  } else {
    return xa_air_rt_s_rel_add(al_tail(xs), al_cons(al_head(xs), rel), true);
  }
}

/// Returns true if any symbol of xs is in rel.
[[nodiscard]] AlVal xa_air_rt_s_rel_any_p(auto xs, auto rel) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_rt_in_list_p(al_head(xs), rel))) {
    return true;
  } else {
    return xa_air_rt_s_rel_any_p(al_tail(xs), rel);
  }
}

/// Relevance flows both ways across one assignment or binding of name x to e: a relevant x makes the symbols
/// e may alias relevant, and a relevant one of them makes x relevant (x may alias it). Returns (changed . rel).
[[nodiscard]] AlVal xa_air_rt_s_rel_flow(auto x, auto e, auto rel, auto changed) {
  const auto xs = xa_air_rt_s_value_syms(al_list(e), nullptr);
  if (al_truthy(xa_air_rt_in_list_p(x, rel))) {
    return xa_air_rt_s_rel_add(xs, rel, changed);
  } else if (al_truthy(xa_air_rt_s_rel_any_p(xs, rel))) {
    return xa_air_rt_s_rel_add(al_list(x), rel, changed);
  } else {
    return al_cons(changed, rel);
  }
}

/// Applies the relevance flow rule to every (name i64 init) binding of a let/let* list.
[[nodiscard]] AlVal xa_air_rt_s_rel_binds(auto bs, auto rel, auto changed) {
  if (!al_is_pair(bs)) {
    return al_cons(changed, rel);
  } else if (al_truthy(xa_air_rt_s_form_p(al_head(bs), int64_t{3})) && al_is_sym(al_head(al_head(bs)))) {
    const auto r = xa_air_rt_s_rel_flow(
      al_head(al_head(bs)),
      al_nth(int64_t{2}, al_head(bs)),
      rel,
      changed
    );
    return xa_air_rt_s_rel_binds(al_tail(bs), al_tail(r), al_head(r));
  } else {
    return xa_air_rt_s_rel_binds(al_tail(bs), rel, changed);
  }
}

/// Returns `(list v)` if `while` form `f` has a constant-bound `(while (<|<= v HI) ... (set! v (+ v STEP)))` shape.
// local
[[nodiscard]] AlVal xa_air_rt_s_const_loop_var(auto f) {
  const auto c = al_nth(int64_t{1}, f);
  const auto body = al_tail(al_tail(f));
  if (al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    (al_eq(al_head(c), al_sym("<")) || al_eq(al_head(c), al_sym("<="))) &&
    al_is_sym(al_nth(int64_t{1}, c)) &&
    al_is_pair(body) &&
    al_is_pair(al_tail(body)) &&
    al_truthy([&]() -> AlVal {
      const auto hi = al_nth(int64_t{2}, c);
      return ((al_is_int(hi) && (!al_is_f64(hi))) ||
        (al_is_pair(hi) &&
          (al_eq(al_head(hi), al_sym("sizeof")) || al_eq(al_head(hi), al_sym("offsetof")))));
    }())) {
    const auto v = al_nth(int64_t{1}, c);
    const auto last = al_tail(xa_air_rt_s_split_last(body, nullptr));
    if (al_truthy(xa_air_rt_s_form_p(last, int64_t{3})) &&
      al_eq(al_head(last), al_sym("set!")) &&
      al_eq(al_nth(int64_t{1}, last), v) &&
      al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, last), int64_t{3})) &&
      al_eq(al_head(al_nth(int64_t{2}, last)), al_sym("+")) &&
      al_eq(al_nth(int64_t{1}, al_nth(int64_t{2}, last)), v) &&
      al_is_int(al_nth(int64_t{2}, al_nth(int64_t{2}, last))) &&
      (!(al_is_f64(al_nth(int64_t{2}, al_nth(int64_t{2}, last))))) &&
      (al_nth(int64_t{2}, al_nth(int64_t{2}, last)) >= int64_t{1})) {
      return al_list(v);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// One relevance pass over a worklist of source forms: index operands of slice/field loads and stores are relevant;
/// relevance flows both ways across assignments and bindings and to every symbol of a comparison that mentions a
/// relevant one, plus counters of constant-bound loops eligible for unrolling. Returns (changed . rel).
[[nodiscard]] AlVal xa_air_rt_s_rel_pass(auto stk, auto rel, auto changed) {
  if (al_is_null(stk)) {
    return al_cons(changed, rel);
  } else {
    const auto f = al_head(stk);
    if (!(al_is_pair(f) && al_truthy(xa_air_proper_list_p(f)))) {
      return xa_air_rt_s_rel_pass(al_tail(stk), rel, changed);
    } else {
      const auto op = al_head(f);
      const auto n = xa_list_len(f);
      const auto r = [&]() -> AlVal {
        if (al_truthy(xa_air_rt_in_list_p(
            op,
            sexp(
              al_sym("at"),
              al_sym("load-u16"),
              al_sym("load-u32"),
              al_sym("load-u64"),
              al_sym("put!"),
              al_sym("put-u16!"),
              al_sym("put-u32!"),
              al_sym("put-u64!"),
              al_sym("mmio-load-u8"),
              al_sym("mmio-load-u16"),
              al_sym("mmio-load-u32"),
              al_sym("mmio-load-u64"),
              al_sym("mmio-put-u8!"),
              al_sym("mmio-put-u16!"),
              al_sym("mmio-put-u32!"),
              al_sym("mmio-put-u64!"),
              al_sym("atomic-load-acq-u64"),
              al_sym("atomic-store-rel-u64!"),
              al_sym("atomic-cas-u64!"),
              al_sym("atomic-xadd-u64!")
            )
          )) &&
          (n >= int64_t{3})) {
          return xa_air_rt_s_rel_add(
            xa_air_rt_s_syms(al_list(al_nth(int64_t{2}, f)), nullptr),
            rel,
            changed
          );
        } else if ((al_eq(op, al_sym("field-get")) || al_eq(op, al_sym("field-put!"))) && (n >= int64_t{5})) {
          return xa_air_rt_s_rel_add(
            xa_air_rt_s_syms(al_list(al_nth(int64_t{4}, f)), nullptr),
            rel,
            changed
          );
        } else if (al_eq(op, al_sym("set!")) && (n == int64_t{3}) && al_is_sym(al_nth(int64_t{1}, f))) {
          return xa_air_rt_s_rel_flow(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f), rel, changed);
        } else if ((al_eq(op, al_sym("let")) || al_eq(op, al_sym("let*"))) && (n >= int64_t{2})) {
          return xa_air_rt_s_rel_binds(al_nth(int64_t{1}, f), rel, changed);
        } else if (al_eq(op, al_sym("while")) && (n >= int64_t{3})) {
          const auto cv = xa_air_rt_s_const_loop_var(f);
          if (al_is_null(cv)) {
            return al_cons(changed, rel);
          } else {
            return xa_air_rt_s_rel_add(cv, rel, changed);
          }
        } else if ((n == int64_t{3}) &&
          al_truthy(xa_air_rt_in_list_p(
            op,
            sexp(
              al_sym("<"),
              al_sym("<="),
              al_sym(">"),
              al_sym(">="),
              al_sym("="),
              al_sym("!="),
              al_sym("u<"),
              al_sym("u<="),
              al_sym("u>"),
              al_sym("u>=")
            )
          ))) {
          const auto xs = xa_air_rt_s_flow_syms(al_tail(f), nullptr);
          if (al_truthy(xa_air_rt_s_rel_any_p(xs, rel))) {
            return xa_air_rt_s_rel_add(xs, rel, changed);
          } else {
            return al_cons(changed, rel);
          }
        } else {
          return al_cons(changed, rel);
        }
      }();
      return xa_air_rt_s_rel_pass(
        xa_append_fast(
          al_if(al_is_pair(op), [&]() { return f; }, [&]() { return al_tail(f); }),
          al_tail(stk)
        ),
        al_tail(r),
        al_head(r)
      );
    }
  }
}

/// Repeats relevance passes over the body until no symbol is added.
[[nodiscard]] AlVal xa_air_rt_s_rel_fix(auto body, auto rel) {
  const auto r = xa_air_rt_s_rel_pass(body, rel, nullptr);
  if (al_truthy(al_head(r))) {
    return xa_air_rt_s_rel_fix(body, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Map of locals that can matter to a bounds proof (by name, flow-insensitively), seeded with the slice
/// parameter names so locals tied to a length count; facts about other locals are never recorded, which keeps
/// the fact graph small and only ever loses precision.
[[nodiscard]] AlVal xa_air_rt_s_relevant(auto body, auto seeds) {
  return xa_air_rt_s_rel_map(xa_air_rt_s_rel_fix(body, seeds), AlMap{});
}

/// Symbols of the slice parameters in a typed parameter list (the relevance seeds).
[[nodiscard]] AlVal xa_air_rt_s_slice_syms(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_truthy(xa_air_rt_s_form_p(al_head(ps), int64_t{2})) &&
    al_is_pair(al_nth(int64_t{1}, al_head(ps))) &&
    al_is_sym(al_head(al_head(ps)))) {
    return xa_air_rt_s_slice_syms(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_air_rt_s_slice_syms(al_tail(ps), acc);
  }
}

/// Converts a symbol list into a name-string set.
[[nodiscard]] AlVal xa_air_rt_s_rel_map(auto syms, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    return xa_air_rt_s_rel_map(al_tail(syms), xa_sb_put(al_str(al_head(syms)), true, m));
  }
}

/// Returns true if fact atom a may carry facts: zero, slice lengths, sar-scaled lengths, and relevant locals.
[[nodiscard]] AlVal xa_air_rt_s_rel_p(auto a, auto env) {
  const auto rel = xa_sb_get_val("xa-s-rel", env);
  return al_or(
    al_is_null(rel),
    [&]() -> AlVal {
      return al_or(
        al_equal(a, xa_air_rt_s_zero()),
        [&]() -> AlVal {
          return al_or(
            ((al_len(a) >= int64_t{9}) && al_equal(al_sub(a, int64_t{0}, int64_t{9}), "xa-s-len-")),
            [&]() -> AlVal {
              return al_or(
                ((al_len(a) >= int64_t{9}) && al_equal(al_sub(a, int64_t{0}, int64_t{9}), "xa-s-sar-")),
                [&]() -> AlVal {
                  return xa_sb_has_p(a, rel);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Returns k when x is an integer literal usable as a bounds-fact constant (|k| < 2^31), else nil.
[[nodiscard]] AlVal xa_air_rt_s_small_lit(auto x) {
  if (al_is_int(x) && (!al_is_f64(x)) && al_truthy(xa_air_rt_s_small_p(x))) {
    return x;
  } else {
    return nullptr;
  }
}

/// Resolves a compile-time `(sizeof S)` or `(offsetof S f)` constant against env's struct-layout table, or nil.
[[nodiscard]] AlVal xa_air_rt_s_const_form(auto x, auto env) {
  const auto stbl = xa_sb_get_val("xa-s-structs", env);
  if (al_is_null(stbl) || (!al_is_pair(x))) {
    return nullptr;
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{2})) &&
    al_eq(al_head(x), al_sym("sizeof")) &&
    al_is_sym(al_nth(int64_t{1}, x))) {
    const auto se = xa_sb_get(al_str(al_nth(int64_t{1}, x)), stbl);
    if (al_is_null(se)) {
      return nullptr;
    } else {
      return al_nth(int64_t{0}, al_tail(se));
    }
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) &&
    al_eq(al_head(x), al_sym("offsetof")) &&
    al_is_sym(al_nth(int64_t{1}, x)) &&
    al_is_sym(al_nth(int64_t{2}, x))) {
    const auto se = xa_sb_get(al_str(al_nth(int64_t{1}, x)), stbl);
    if (al_is_null(se)) {
      return nullptr;
    } else {
      const auto fe = xa_sb_get(al_str(al_nth(int64_t{2}, x)), al_nth(int64_t{2}, al_tail(se)));
      if (al_is_null(fe)) {
        return nullptr;
      } else {
        return al_nth(int64_t{0}, al_tail(fe));
      }
    }
  } else {
    return nullptr;
  }
}

/// Returns k when x is an integer literal or struct sizeof/offsetof constant with |k| < 2^31, else nil.
[[nodiscard]] AlVal xa_air_rt_s_small_lit_env(auto x, auto env) {
  const auto k = xa_air_rt_s_small_lit(x);
  if (!al_is_null(k)) {
    return k;
  } else {
    const auto ck = xa_air_rt_s_const_form(x, env);
    if ((!al_is_null(ck)) && al_truthy(xa_air_rt_s_small_p(ck))) {
      return ck;
    } else {
      return nullptr;
    }
  }
}

/// Canonical fact atom name for `(sar (len s) k)` given shift k and slice length atom `len-nm`.
[[nodiscard]] AlVal xa_air_rt_s_sar_atom(auto k, auto len_nm) {
  return al_cat("xa-s-sar-", al_cat(al_str(k), al_cat("-", len_nm)));
}

/// Resolves the innermost term of a constant chain: an i64 local, `(len s)`, `(sar (len s) k)`, or a literal/const.
[[nodiscard]] AlVal xa_air_rt_s_lin_atom(auto x, auto env) {
  const auto k = xa_air_rt_s_small_lit_env(x, env);
  if (!al_is_null(k)) {
    return al_cons(xa_air_rt_s_zero(), k);
  } else if (al_is_sym(x)) {
    const auto e = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_str(x), env); });
    if ((!al_is_null(e)) && al_eq(al_tail(e), al_sym("i64"))) {
      return al_cons(al_str(x), int64_t{0});
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{2})) &&
    al_eq(al_head(x), al_sym("len")) &&
    al_is_sym(al_nth(int64_t{1}, x))) {
    const auto e = al_if(al_is_null(al_nth(int64_t{1}, x)), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_str(al_nth(int64_t{1}, x)), env); });
    if ((!al_is_null(e)) && al_is_pair(al_tail(e))) {
      return al_cons(al_str(al_nth(int64_t{1}, al_tail(e))), int64_t{0});
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) &&
    al_eq(al_head(x), al_sym("sar")) &&
    al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{1}, x), int64_t{2})) &&
    al_eq(al_head(al_nth(int64_t{1}, x)), al_sym("len")) &&
    al_is_sym(al_nth(int64_t{1}, al_nth(int64_t{1}, x)))) {
    const auto sh = xa_air_rt_s_small_lit_env(al_nth(int64_t{2}, x), env);
    const auto e = al_if(al_is_null(al_nth(int64_t{1}, al_nth(int64_t{1}, x))), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, x))), env); });
    if ((!al_is_null(sh)) &&
      (sh >= int64_t{1}) &&
      (sh <= int64_t{30}) &&
      (!al_is_null(e)) &&
      al_is_pair(al_tail(e))) {
      return al_cons(xa_air_rt_s_sar_atom(sh, al_str(al_nth(int64_t{1}, al_tail(e)))), int64_t{0});
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Peels `(+ e k)`, `(+ k e)` and `(- e k)` layers off x, pushing each constant (outermost last) onto ks.
/// Returns (innermost-term . constants innermost-first).
[[nodiscard]] AlVal xa_air_rt_s_lin_peel(auto x, auto env, auto ks) {
  if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) &&
    (al_eq(al_head(x), al_sym("+")) || al_eq(al_head(x), al_sym("-")))) {
    const auto kr = xa_air_rt_s_small_lit_env(al_nth(int64_t{2}, x), env);
    const auto kl = al_if(al_eq(al_head(x), al_sym("+")), [&]() { return xa_air_rt_s_small_lit_env(al_nth(int64_t{1}, x), env); }, [&]() { return nullptr; });
    if (!al_is_null(kr)) {
      return xa_air_rt_s_lin_peel(
        al_nth(int64_t{1}, x),
        env,
        al_cons(al_if(al_eq(al_head(x), al_sym("+")), [&]() { return kr; }, [&]() { return (int64_t{0} - kr); }), ks)
      );
    } else if (!al_is_null(kl)) {
      return xa_air_rt_s_lin_peel(al_nth(int64_t{2}, x), env, al_cons(kl, ks));
    } else {
      return al_cons(x, ks);
    }
  } else {
    return al_cons(x, ks);
  }
}

/// Adds the peeled constants innermost-first, requiring each partial sum atom + k to stay in i64 range.
[[nodiscard]] AlVal xa_air_rt_s_lin_sum(auto fs, auto p, auto k, auto ks) {
  if (al_is_null(ks)) {
    return al_cons(p, k);
  } else {
    const auto k1 = (k + al_head(ks));
    if (al_truthy(xa_air_rt_s_small_p(k1)) && al_truthy(xa_air_rt_s_room_p(fs, p, k1))) {
      return xa_air_rt_s_lin_sum(fs, p, k1, al_tail(ks));
    } else {
      return nullptr;
    }
  }
}

/// Returns (atom . k) when expression x equals atom + k without wrapping, or nil when x is not such a linear term.
[[nodiscard]] AlVal xa_air_rt_s_lin(auto x, auto env, auto fs) {
  const auto pk = xa_air_rt_s_lin_peel(x, env, nullptr);
  const auto base = xa_air_rt_s_lin_atom(al_head(pk), env);
  if (al_is_null(base)) {
    return nullptr;
  } else {
    return xa_air_rt_s_lin_sum(fs, al_head(base), al_tail(base), al_tail(pk));
  }
}

/// Records lin(a) - lin(b) <= c when both sides are linear terms.
[[nodiscard]] AlVal xa_air_rt_s_fact_lin(auto fs, auto la, auto lb, auto c) {
  if (al_is_null(la) || al_is_null(lb)) {
    return fs;
  } else {
    return xa_air_rt_s_fact_add(fs, al_head(la), al_head(lb), ((c - al_tail(la)) + al_tail(lb)));
  }
}

/// Linear term of x when its atom may carry facts (see xa-air-rt-s-rel-p), else nil.
[[nodiscard]] AlVal xa_air_rt_s_rel_lin(auto x, auto env, auto fs) {
  const auto l = xa_air_rt_s_lin(x, env, fs);
  if ((!al_is_null(l)) && al_truthy(xa_air_rt_s_rel_p(al_head(l), env))) {
    return l;
  } else {
    return nullptr;
  }
}

/// Returns true if linear term l is provably >= 0.
[[nodiscard]] AlVal xa_air_rt_s_nonneg_p(auto fs, auto l) {
  return al_and(
    (!al_is_null(l)),
    [&]() -> AlVal {
      return xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), al_head(l), al_tail(l));
    }
  );
}

/// Adds the facts implied by comparison `(op a b)` evaluating to pol.
[[nodiscard]] AlVal xa_air_rt_s_cmp_facts(auto op, auto a, auto b, auto pol, auto env, auto fs) {
  if (al_eq(op, al_sym(">"))) {
    return xa_air_rt_s_cmp_facts_lin(al_sym("<"), b, a, pol, env, fs);
  } else if (al_eq(op, al_sym(">="))) {
    return xa_air_rt_s_cmp_facts_lin(al_sym("<="), b, a, pol, env, fs);
  } else if (al_eq(op, al_sym("u>"))) {
    return xa_air_rt_s_cmp_facts_lin(al_sym("u<"), b, a, pol, env, fs);
  } else if (al_eq(op, al_sym("u>="))) {
    return xa_air_rt_s_cmp_facts_lin(al_sym("u<="), b, a, pol, env, fs);
  } else {
    return xa_air_rt_s_cmp_facts_lin(op, a, b, pol, env, fs);
  }
}

/// Adds the facts of a normalized comparison (op is <, <=, =, !=, u< or u<=) evaluating to pol.
[[nodiscard]] AlVal xa_air_rt_s_cmp_facts_lin(auto op, auto a, auto b, auto pol, auto env, auto fs) {
  const auto fa = xa_air_rt_s_after_read(a, env, fs, fs);
  const auto fs_2 = xa_air_rt_s_after_read(b, env, fs, fa);
  const auto la = xa_air_rt_s_rel_lin(a, env, fs_2);
  const auto lb = xa_air_rt_s_rel_lin(b, env, fs_2);
  const auto z = al_cons(xa_air_rt_s_zero(), int64_t{0});
  if (al_eq(op, al_sym("<"))) {
    if (al_truthy(pol)) {
      return xa_air_rt_s_fact_lin(fs_2, la, lb, int64_t{-1});
    } else {
      return xa_air_rt_s_fact_lin(fs_2, lb, la, int64_t{0});
    }
  } else if (al_eq(op, al_sym("<="))) {
    if (al_truthy(pol)) {
      return xa_air_rt_s_fact_lin(fs_2, la, lb, int64_t{0});
    } else {
      return xa_air_rt_s_fact_lin(fs_2, lb, la, int64_t{-1});
    }
  } else if ((al_eq(op, al_sym("=")) && al_truthy(pol)) ||
    (al_eq(op, al_sym("!=")) && (!al_truthy(pol)))) {
    return xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(fs_2, la, lb, int64_t{0}), lb, la, int64_t{0});
  } else if (al_eq(op, al_sym("u<")) || al_eq(op, al_sym("u<="))) {
    const auto strict = (al_eq(op, al_sym("u<")) ? int64_t{-1} : int64_t{0});
    if (al_truthy(pol) && al_truthy(xa_air_rt_s_nonneg_p(fs_2, lb))) {
      return xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(fs_2, z, la, int64_t{0}), la, lb, strict);
    } else if ((!al_truthy(pol)) && al_truthy(xa_air_rt_s_nonneg_p(fs_2, la))) {
      return xa_air_rt_s_fact_lin(
        xa_air_rt_s_fact_lin(fs_2, z, lb, int64_t{0}),
        lb,
        la,
        (int64_t{-1} - strict)
      );
    } else {
      return fs_2;
    }
  } else {
    return fs_2;
  }
}

/// Adds the facts implied by bool condition c evaluating to pol (and/or/not follow short-circuit order).
[[nodiscard]] AlVal xa_air_rt_s_cond_facts(auto c, auto pol, auto env, auto fs) {
  if (!(al_is_pair(c) && al_truthy(xa_air_proper_list_p(c)))) {
    return fs;
  } else {
    const auto op = al_head(c);
    const auto n = xa_list_len(c);
    if (al_eq(op, al_sym("not")) && (n == int64_t{2})) {
      return xa_air_rt_s_cond_facts(al_nth(int64_t{1}, c), (!al_truthy(pol)), env, fs);
    } else if (al_eq(op, al_sym("and"))) {
      if (al_truthy(pol)) {
        return xa_air_rt_s_conj_facts(al_tail(c), true, env, fs);
      } else {
        return fs;
      }
    } else if (al_eq(op, al_sym("or"))) {
      if (al_truthy(pol)) {
        return fs;
      } else {
        return xa_air_rt_s_conj_facts(al_tail(c), nullptr, env, fs);
      }
    } else if ((n == int64_t{3}) &&
      al_truthy(xa_air_rt_in_list_p(
        op,
        sexp(
          al_sym("<"),
          al_sym("<="),
          al_sym(">"),
          al_sym(">="),
          al_sym("="),
          al_sym("!="),
          al_sym("u<"),
          al_sym("u<="),
          al_sym("u>"),
          al_sym("u>=")
        )
      ))) {
      return xa_air_rt_s_cmp_facts(op, al_nth(int64_t{1}, c), al_nth(int64_t{2}, c), pol, env, fs);
    } else {
      return fs;
    }
  }
}

/// Adds the facts of every operand of an and (pol true) or or (pol false) in evaluation order.
[[nodiscard]] AlVal xa_air_rt_s_conj_facts(auto cs, auto pol, auto env, auto fs) {
  if (al_is_null(cs)) {
    return fs;
  } else {
    return xa_air_rt_s_conj_facts(
      al_tail(cs),
      pol,
      env,
      xa_air_rt_s_cond_facts(al_head(cs), pol, env, fs)
    );
  }
}

/// Facts after local x takes the value of an if-expression: the join of both arms under their conditions.
[[nodiscard]] AlVal xa_air_rt_s_assign_if(auto fs, auto x, auto e, auto env) {
  return xa_air_rt_s_join(
    xa_air_rt_s_assign(
      xa_air_rt_s_cond_facts(al_nth(int64_t{1}, e), true, env, fs),
      x,
      al_nth(int64_t{2}, e),
      env
    ),
    xa_air_rt_s_assign(
      xa_air_rt_s_cond_facts(al_nth(int64_t{1}, e), nullptr, env, fs),
      x,
      al_nth(int64_t{3}, e),
      env
    )
  );
}

/// Returns the absolute upper bound of a linear expression, if known against zero.
[[nodiscard]] AlVal xa_air_rt_s_upper(auto e, auto env, auto fs) {
  const auto l = xa_air_rt_s_lin(e, env, fs);
  const auto hi = al_if(al_is_null(l), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_bound(fs, al_head(l), xa_air_rt_s_zero()); });
  if (al_is_null(hi)) {
    return nullptr;
  } else {
    return (hi + al_tail(l));
  }
}

/// A nonnegative AND operand bounds the result above and clears its sign bit.
[[nodiscard]] AlVal xa_air_rt_s_mask_upper(auto e, auto env, auto fs) {
  const auto c = xa_air_rt_s_const_form(e, env);
  const auto k = al_if(al_is_int(e), [&]() { return e; }, [&]() { return c; });
  const auto hi = al_if(al_is_null(k), [&]() { return xa_air_rt_s_upper(e, env, fs); }, [&]() { return k; });
  if ((!al_is_null(hi)) &&
    (hi >= int64_t{0}) &&
    ((!al_is_null(k)) || al_truthy(xa_air_rt_s_nonneg_p(fs, xa_air_rt_s_lin(e, env, fs))))) {
    return hi;
  } else {
    return nullptr;
  }
}

/// Bounds directly recognizable unsigned loads, logical shifts, and nonnegative linear expressions.
[[nodiscard]] AlVal xa_air_rt_s_upper_atom(auto e, auto env, auto fs) {
  const auto span = xa_air_rt_s_read_span(e, env);
  if (!al_is_null(span)) {
    const auto w = al_nth(int64_t{3}, span);
    if (w < int64_t{8}) {
      return (xa_air_h2l_pow2_val_loop((int64_t{8} * w), int64_t{1}) - int64_t{1});
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{3})) && al_eq(al_head(e), al_sym("shr"))) {
    const auto k = al_nth(int64_t{2}, e);
    const auto n = al_if(al_is_int(k), [&]() { return al_mod((al_mod(k, int64_t{64}) + int64_t{64}), int64_t{64}); }, [&]() { return int64_t{0}; });
    if (n > int64_t{0}) {
      return (xa_air_h2l_pow2_val_loop((int64_t{64} - n), int64_t{1}) - int64_t{1});
    } else {
      return nullptr;
    }
  } else {
    return xa_air_rt_s_mask_upper(e, env, fs);
  }
}

/// Combines two bounds, rejecting additions and multiplications that can wrap into the signed range.
[[nodiscard]] AlVal xa_air_rt_s_upper_merge(auto op, auto a, auto b) {
  if (al_eq(op, al_sym("bit-and"))) {
    if (al_is_null(a)) {
      return b;
    } else if (al_is_null(b)) {
      return a;
    } else if (a < b) {
      return a;
    } else {
      return b;
    }
  } else if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    const auto hi = al_if(al_eq(op, al_sym("*")), [&]() { return (a * b); }, [&]() { return (a + b); });
    if (hi <= int64_t{9223372036854775807LL}) {
      return hi;
    } else {
      return nullptr;
    }
  }
}

/// Evaluates bounds in postorder using an explicit stack, keeping Stage-0 recursion tail-only.
[[nodiscard]] AlVal xa_air_rt_s_upper_loop(auto work, auto vals, auto env, auto fs) {
  if (al_is_null(work)) {
    return al_head(vals);
  } else {
    const auto op = al_head(al_head(work));
    const auto rest = al_tail(work);
    if (al_eq(op, al_sym("expr"))) {
      const auto e = al_nth(int64_t{1}, al_head(work));
      const auto bin = al_if(al_truthy(xa_air_rt_s_form_p(e, int64_t{3})), [&]() { return al_head(e); }, [&]() { return nullptr; });
      if (al_truthy(xa_air_rt_in_list_p(bin, sexp(al_sym("bit-and"), al_sym("+"), al_sym("*"))))) {
        return xa_air_rt_s_upper_loop(
          al_cons(al_list(al_sym("expr"), al_nth(int64_t{1}, e)), al_cons(al_list(al_sym("expr"), al_nth(int64_t{2}, e)), al_cons(al_list(bin), rest))),
          vals,
          env,
          fs
        );
      } else if (al_eq(bin, al_sym("shl")) &&
        al_truthy([&]() -> AlVal {
          const auto k0 = al_nth(int64_t{2}, e);
          const auto k = al_if(al_is_int(k0), [&]() { return k0; }, [&]() { return xa_air_rt_s_const_form(k0, env); });
          return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= int64_t{62}));
        }())) {
        const auto k0 = al_nth(int64_t{2}, e);
        const auto k = al_if(al_is_int(k0), [&]() { return k0; }, [&]() { return xa_air_rt_s_const_form(k0, env); });
        return xa_air_rt_s_upper_loop(
          al_cons(al_list(al_sym("expr"), al_nth(int64_t{1}, e)), al_cons(al_list(al_sym("shl-k"), k), rest)),
          vals,
          env,
          fs
        );
      } else {
        return xa_air_rt_s_upper_loop(rest, al_cons(xa_air_rt_s_upper_atom(e, env, fs), vals), env, fs);
      }
    } else if (al_eq(op, al_sym("shl-k"))) {
      const auto a = al_head(vals);
      const auto k = al_nth(int64_t{1}, al_head(work));
      const auto hi = al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return (a * xa_air_h2l_pow2_val_loop(k, int64_t{1})); });
      return xa_air_rt_s_upper_loop(
        rest,
        al_cons(al_if(((!al_is_null(hi)) && (hi <= int64_t{9223372036854775807LL})), [&]() { return hi; }, [&]() { return nullptr; }), al_tail(vals)),
        env,
        fs
      );
    } else {
      return xa_air_rt_s_upper_loop(
        rest,
        al_cons(xa_air_rt_s_upper_merge(op, al_head(vals), al_nth(int64_t{1}, vals)), al_tail(al_tail(vals))),
        env,
        fs
      );
    }
  }
}

/// Returns an absolute upper bound for a nonnegative expression, or nil when it cannot be proved.
[[nodiscard]] AlVal xa_air_rt_s_unsigned_upper(auto e, auto env, auto fs) {
  return xa_air_rt_s_upper_loop(al_list(al_list(al_sym("expr"), e)), nullptr, env, fs);
}

/// Returns exponent k (1..30) when c == 2^k, or nil otherwise.
[[nodiscard]] AlVal xa_air_rt_s_pow2_shift(auto c) {
  if (al_is_int(c) && (!al_is_f64(c)) && (c >= int64_t{2}) && (c <= int64_t{1073741824})) {
    const auto k = xa_air_opt_u64_pow2_exp(c);
    if ((k >= int64_t{1}) && (k <= int64_t{30})) {
      return k;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Recognizes a power-of-two scaled expression `(* base 2^k)`, `(* 2^k base)`, or `(shl base k)` for 1 <= k <= 30.
[[nodiscard]] AlVal xa_air_rt_s_scale_expr(auto e, auto env) {
  if (!(al_truthy(xa_air_rt_s_form_p(e, int64_t{3})))) {
    return nullptr;
  } else {
    const auto op = al_head(e);
    if (al_eq(op, al_sym("shl"))) {
      const auto k = xa_air_rt_s_small_lit_env(al_nth(int64_t{2}, e), env);
      if ((!al_is_null(k)) && (k >= int64_t{1}) && (k <= int64_t{30})) {
        return al_cons(al_nth(int64_t{1}, e), k);
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("*"))) {
      const auto kr = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(al_nth(int64_t{2}, e), env));
      const auto kl = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(al_nth(int64_t{1}, e), env));
      if (!al_is_null(kr)) {
        return al_cons(al_nth(int64_t{1}, e), kr);
      } else if (!al_is_null(kl)) {
        return al_cons(al_nth(int64_t{2}, e), kl);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Given linear term lb >= 0 and shift k (1..30), proves margin c*2^k when fs shows lb <= sar(len, k) - c (c >= 1).
/// Since floor(len / 2^k) >= lb + c >= 1 and len <= INT64_MAX, lb * 2^k cannot wrap and satisfies 0 <= lb*2^k <= len - margin.
[[nodiscard]] AlVal xa_air_rt_s_sar_margin(auto fs, auto lb, auto sar_atom, auto k) {
  if (!(al_truthy(xa_air_rt_s_nonneg_p(fs, lb)))) {
    return nullptr;
  } else {
    const auto ub = xa_air_rt_s_bound(fs, al_head(lb), sar_atom);
    if (al_is_null(ub)) {
      return nullptr;
    } else {
      const auto d = (ub + al_tail(lb));
      if (d >= int64_t{0}) {
        return nullptr;
      } else {
        const auto c = (int64_t{0} - d);
        const auto stride = xa_air_h2l_pow2_val_loop(k, int64_t{1});
        const auto m = (c * stride);
        if (al_truthy(xa_air_rt_s_small_p(m))) {
          return m;
        } else {
          return stride;
        }
      }
    }
  }
}

/// Collects (len-name . margin) bounds implied by `e = base * 2^k` against every `xa-s-sar-k-<len>` atom in fs.
[[nodiscard]] AlVal xa_air_rt_s_sar_bounds_loop(auto atoms, auto pfx, auto plen, auto fs, auto lb, auto k, auto acc) {
  if (al_is_null(atoms)) {
    return acc;
  } else {
    const auto a = al_head(atoms);
    if ((al_len(a) > plen) && al_equal(al_sub(a, int64_t{0}, plen), pfx)) {
      const auto m = xa_air_rt_s_sar_margin(fs, lb, a, k);
      return xa_air_rt_s_sar_bounds_loop(
        al_tail(atoms),
        pfx,
        plen,
        fs,
        lb,
        k,
        al_if(al_is_null(m), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sub(a, plen, al_len(a)), m), acc); })
      );
    } else {
      return xa_air_rt_s_sar_bounds_loop(al_tail(atoms), pfx, plen, fs, lb, k, acc);
    }
  }
}

/// Adds proven `(0 <= x <= len - margin)` and `(len >= margin)` facts for every `(len . margin)` pair in bs.
[[nodiscard]] AlVal xa_air_rt_s_sar_add_bounds(auto fs, auto x, auto bs) {
  if (al_is_null(bs)) {
    return fs;
  } else {
    const auto len_nm = al_head(al_head(bs));
    const auto m = al_tail(al_head(bs));
    const auto fs1 = xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), x, int64_t{0});
    const auto fs2 = xa_air_rt_s_fact_add(fs1, x, len_nm, (int64_t{0} - m));
    const auto fs3 = xa_air_rt_s_fact_add(fs2, xa_air_rt_s_zero(), len_nm, (int64_t{0} - m));
    return xa_air_rt_s_sar_add_bounds(fs3, x, al_tail(bs));
  }
}

/// Derives slice-relative bounds when local x is assigned a power-of-two multiple of a `sar(len, k)`-bounded index.
[[nodiscard]] AlVal xa_air_rt_s_sar_bounds(auto fs, auto e, auto env) {
  const auto sc = xa_air_rt_s_scale_expr(e, env);
  if (al_is_null(sc)) {
    return nullptr;
  } else {
    const auto lb = xa_air_rt_s_lin(al_head(sc), env, fs);
    const auto k = al_tail(sc);
    const auto pfx = al_cat("xa-s-sar-", al_cat(al_str(k), "-"));
    if (al_truthy(xa_air_rt_s_nonneg_p(fs, lb))) {
      return xa_air_rt_s_sar_bounds_loop(
        xa_air_rt_s_atoms(fs, nullptr),
        pfx,
        al_len(pfx),
        fs,
        lb,
        k,
        nullptr
      );
    } else {
      return nullptr;
    }
  }
}

/// Checks that every partial constant offset sum stays inside `[0, max-disp]`, preventing intermediate i64 wraparound.
[[nodiscard]] AlVal xa_air_rt_s_disp_safe_p(auto ks, auto cur, auto max_disp) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto s = (cur + al_head(ks));
    if ((s >= int64_t{0}) && (s <= max_disp)) {
      return xa_air_rt_s_disp_safe_p(al_tail(ks), s, max_disp);
    } else {
      return nullptr;
    }
  }
}

/// Proves direct scaled index `(* base 2^k) + disp` in bounds for slice length `n` and span `w` from `sar(len, k)` facts.
[[nodiscard]] AlVal xa_air_rt_s_scaled_inbounds_p(auto idx, auto n, auto w, auto env, auto fs) {
  const auto pk = xa_air_rt_s_lin_peel(idx, env, nullptr);
  const auto sc = xa_air_rt_s_scale_expr(al_head(pk), env);
  if (al_is_null(sc)) {
    return nullptr;
  } else {
    const auto lb = xa_air_rt_s_lin(al_head(sc), env, fs);
    const auto k = al_tail(sc);
    const auto sar_atom = xa_air_rt_s_sar_atom(k, n);
    const auto margin = al_if(al_is_null(lb), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_sar_margin(fs, lb, sar_atom, k); });
    return al_and(
      (!al_is_null(margin)),
      [&]() -> AlVal {
        return al_and(
          (margin >= w),
          [&]() -> AlVal {
            return xa_air_rt_s_disp_safe_p(al_tail(pk), int64_t{0}, (margin - w));
          }
        );
      }
    );
  }
}

/// Facts after local x takes the value of e: use linear relations first, then sar-scaled and nonnegative intervals.
[[nodiscard]] AlVal xa_air_rt_s_assign(auto fs, auto x, auto e, auto env) {
  if (!(al_truthy(xa_air_rt_s_rel_p(x, env)))) {
    return xa_air_rt_s_elim(fs, x);
  } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{4})) && al_eq(al_head(e), al_sym("if"))) {
    return xa_air_rt_s_assign_if(fs, x, e, env);
  } else {
    const auto l = xa_air_rt_s_rel_lin(e, env, fs);
    const auto sbs = al_if(al_is_null(l), [&]() { return xa_air_rt_s_sar_bounds(fs, e, env); }, [&]() { return nullptr; });
    const auto next = xa_air_rt_s_sar_add_bounds(xa_air_rt_s_assign_lin(fs, x, l), x, sbs);
    const auto hi = al_if(al_is_null(l), [&]() { return xa_air_rt_s_unsigned_upper(e, env, fs); }, [&]() { return nullptr; });
    if (al_is_null(hi)) {
      return next;
    } else {
      return xa_air_rt_s_fact_add(
        xa_air_rt_s_fact_add(next, xa_air_rt_s_zero(), x, int64_t{0}),
        x,
        xa_air_rt_s_zero(),
        hi
      );
    }
  }
}

/// Facts after local x takes the value lin l = (atom . k) (or an unknown value when l is nil).
[[nodiscard]] AlVal xa_air_rt_s_assign_lin(auto fs, auto x, auto l) {
  if (al_is_null(l)) {
    return xa_air_rt_s_elim(fs, x);
  } else if (al_equal(al_head(l), x)) {
    return xa_air_rt_s_shift(fs, x, al_tail(l), nullptr);
  } else {
    const auto fs1 = xa_air_rt_s_elim(fs, x);
    return xa_air_rt_s_fact_add(
      xa_air_rt_s_fact_add(fs1, x, al_head(l), al_tail(l)),
      al_head(l),
      x,
      (int64_t{0} - al_tail(l))
    );
  }
}

/// Selects residual guards. A proven minimum length permits one unsigned index comparison for wide accesses.
[[nodiscard]] AlVal xa_air_rt_s_check_mode(auto idx, auto sl, auto w, auto env, auto fs) {
  const auto l = xa_air_rt_s_lin(idx, env, fs);
  const auto n = al_str(al_nth(int64_t{1}, sl));
  const auto lo = xa_air_rt_s_nonneg_p(fs, l);
  const auto hi = al_and(
    (!al_is_null(l)),
    [&]() -> AlVal {
      return xa_air_rt_s_prove(fs, al_head(l), n, (int64_t{0} - (al_tail(l) + w)));
    }
  );
  if ((al_truthy(lo) && al_truthy(hi)) ||
    al_truthy(xa_air_rt_s_scaled_inbounds_p(idx, n, w, env, fs))) {
    return al_sym("none");
  } else if (al_truthy(hi)) {
    return al_sym("neg");
  } else if ((w > int64_t{1}) &&
    al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), n, (int64_t{0} - w)))) {
    return al_sym("range");
  } else if (al_truthy(lo) && (w > int64_t{1}) && al_truthy(xa_air_rt_s_small_top_p(fs, l, w))) {
    return al_sym("bounded");
  } else if (al_truthy(lo)) {
    return al_sym("end");
  } else {
    return al_sym("both");
  }
}

/// True when linear term l has a derivable upper bound that keeps `l + w` far from i64 overflow, so the single
/// guard `len < idx + w` is exact for a nonnegative index ("bounded" check mode).
[[nodiscard]] AlVal xa_air_rt_s_small_top_p(auto fs, auto l, auto w) {
  const auto u = xa_air_rt_s_bound(fs, al_head(l), xa_air_rt_s_zero());
  return ((!al_is_null(u)) && ((u + (al_tail(l) + w)) <= int64_t{4611686018427387904LL}));
}

/// Keeps the facts of cands that still follow from fs.
[[nodiscard]] AlVal xa_air_rt_s_provable(auto fs, auto cands, auto acc) {
  if (al_is_null(cands)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cands);
    return xa_air_rt_s_provable(
      fs,
      al_tail(cands),
      [&]() -> AlVal {
        if (al_truthy(xa_air_rt_s_prove(
          fs,
          al_nth(int64_t{0}, c),
          al_nth(int64_t{1}, c),
          al_nth(int64_t{2}, c)
        ))) {
          return al_cons(c, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds candidate invariants relating assigned local x to every atom y the loop leaves unchanged.
[[nodiscard]] AlVal xa_air_rt_s_cands_ys(auto ys, auto x, auto dfw, auto dbw, auto assigned, auto acc) {
  if (al_is_null(ys)) {
    return acc;
  } else {
    const auto y = al_head(ys);
    const auto ef = al_if((al_is_null(dfw) || al_truthy(xa_air_rt_in_list_p(y, assigned))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(y, dfw); });
    const auto eb = al_if((al_is_null(dbw) || al_truthy(xa_air_rt_in_list_p(y, assigned))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(y, dbw); });
    const auto acc1 = al_if(al_is_null(ef), [&]() { return acc; }, [&]() { return xa_air_rt_s_fact_add(acc, y, x, ef); });
    return xa_air_rt_s_cands_ys(
      al_tail(ys),
      x,
      dfw,
      dbw,
      assigned,
      al_if(al_is_null(eb), [&]() { return acc1; }, [&]() { return xa_air_rt_s_fact_add(acc1, x, y, eb); })
    );
  }
}

/// Candidate loop invariants: every bound between an assigned local and an atom the loop leaves unchanged.
[[nodiscard]] AlVal xa_air_rt_s_loop_cands(auto xs, auto fs, auto assigned, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xa_air_rt_s_loop_cands(
      al_tail(xs),
      fs,
      assigned,
      xa_air_rt_s_cands_ys(
        xa_air_rt_s_atoms(fs, nullptr),
        x,
        xa_air_rt_s_dists(fs, x),
        xa_air_rt_s_dists(xa_air_rt_s_rev(fs, nullptr), x),
        assigned,
        acc
      )
    );
  }
}

/// Drops facts about names from the break-point fact sets recorded since old (they leave a let scope).
[[nodiscard]] AlVal xa_air_rt_s_brk_elim(auto brk, auto old, auto names, auto acc) {
  if (al_eq(brk, old) || (!al_is_pair(brk))) {
    return xa_rev_prepend(acc, brk);
  } else {
    return xa_air_rt_s_brk_elim(
      al_tail(brk),
      old,
      names,
      al_cons(xa_air_rt_s_elim_all(al_head(brk), names), acc)
    );
  }
}

/// Typechecks and expands a typed Alien-S expression, enforcing that its inferred type equals want.
[[nodiscard]] AlVal xa_air_rt_s_expr(auto x, auto want, auto env, auto fs) {
  const auto typed = xa_air_rt_s_expr_type(x, env, fs);
  const auto actual = al_head(typed);
  if (al_eq(actual, want)) {
    return al_tail(typed);
  } else {
    throw std::runtime_error(al_str(al_cat("Alien-S: expected ", al_str(want), ", got ", al_str(actual))));
  }
}

/// Expands and/or operands in order, each under the facts its evaluation implies (and: earlier true, or: earlier false).
[[nodiscard]] AlVal xa_air_rt_s_bool_args(auto xs, auto pol, auto env, auto fs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto e = xa_air_rt_s_expr(al_head(xs), al_sym("bool"), env, fs);
    return xa_air_rt_s_bool_args(
      al_tail(xs),
      pol,
      env,
      xa_air_rt_s_cond_facts(al_head(xs), pol, env, fs),
      al_cons(e, acc)
    );
  }
}

/// Infers type ('i64 or 'bool) and expands a whitelisted typed Alien-S expression into routine-DSL form.
[[nodiscard]] AlVal xa_air_rt_s_expr_type(auto x, auto env, auto fs) {
  if (al_is_int(x) && (!al_is_f64(x))) {
    if ((x < int64_t{-9223372036854775807LL-1}) || (x > int64_t{9223372036854775807LL})) {
      throw std::runtime_error(al_str("Alien-S: i64 literal out of range"));
    } else {
      return al_cons(al_sym("i64"), x);
    }
  } else if (al_is_sym(x)) {
    if (al_eq(xa_air_rt_s_binding(x, env), al_sym("i64"))) {
      return al_cons(al_sym("i64"), x);
    } else {
      throw std::runtime_error(al_str("Alien-S: a slice isn't a scalar; use len or at"));
    }
  } else if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
    const auto op = al_head(x);
    if (al_eq(op, al_sym("len")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{2}))) {
      return al_cons(al_sym("i64"), al_nth(int64_t{1}, xa_air_rt_s_slice(al_nth(int64_t{1}, x), env)));
    } else if (al_eq(op, al_sym("at")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      const auto sl = xa_air_rt_s_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, int64_t{1}, env, fs);
      return al_cons(al_sym("i64"), [&]() -> AlVal {
        if (al_eq(mode, al_sym("none"))) {
          return xa_air_rt_s_emit_elided_load(
            int64_t{1},
            int64_t{0},
            sl,
            al_nth(int64_t{2}, x),
            idx,
            env,
            fs
          );
        } else {
          return al_list(al_sym("xa-s-byte-at"), mode, al_head(sl), al_nth(int64_t{1}, sl), idx);
        }
      }());
    } else if (al_eq(op, al_sym("at-unchecked")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      const auto sl = xa_air_rt_s_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      return al_cons(al_sym("i64"), al_list(
        al_sym("zext"),
        al_sym("i64"),
        al_list(al_sym("load"), al_sym("i8"), al_head(sl), idx)
      ));
    } else if (al_eq(op, al_sym("load-u64")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      const auto sl = xa_air_rt_s_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, int64_t{8}, env, fs);
      return al_cons(al_sym("i64"), [&]() -> AlVal {
        if (al_eq(mode, al_sym("none"))) {
          return xa_air_rt_s_emit_elided_load(
            int64_t{8},
            int64_t{0},
            sl,
            al_nth(int64_t{2}, x),
            idx,
            env,
            fs
          );
        } else {
          return al_list(al_sym("xa-s-load-u64"), mode, al_head(sl), al_nth(int64_t{1}, sl), idx);
        }
      }());
    } else if ((al_eq(op, al_sym("load-u16")) || al_eq(op, al_sym("load-u32"))) &&
      al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      const auto w = (al_eq(op, al_sym("load-u16")) ? int64_t{2} : int64_t{4});
      const auto sl = xa_air_rt_s_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, w, env, fs);
      return al_cons(al_sym("i64"), [&]() -> AlVal {
        if (al_eq(mode, al_sym("none"))) {
          return xa_air_rt_s_emit_elided_load(w, int64_t{0}, sl, al_nth(int64_t{2}, x), idx, env, fs);
        } else {
          return al_list(
            al_sym("xa-s-load-w"),
            w,
            int64_t{0},
            mode,
            al_head(sl),
            al_nth(int64_t{1}, sl),
            idx
          );
        }
      }());
    } else if (al_truthy(xa_air_rt_in_list_p(
        op,
        sexp(
          al_sym("mmio-load-u8"),
          al_sym("mmio-load-u16"),
          al_sym("mmio-load-u32"),
          al_sym("mmio-load-u64")
        )
      )) &&
      al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      return al_cons(al_sym("i64"), xa_air_rt_s_mmio_form(x, env, fs, nullptr));
    } else if (al_truthy(xa_air_rt_s_isa_expr_p(op))) {
      return al_cons(al_sym("i64"), xa_air_rt_s_expand_isa_expr(x, env, fs));
    } else if ((al_eq(op, al_sym("atomic-load-acq-u64")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) ||
      (al_eq(op, al_sym("atomic-xadd-u64!")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{4}))) ||
      (al_eq(op, al_sym("atomic-cas-u64!")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{5})))) {
      return al_cons(al_sym("i64"), xa_air_rt_s_atomic_form(x, env, fs));
    } else if (al_eq(op, al_sym("sizeof")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{2}))) {
      return al_cons(al_sym("i64"), al_nth(int64_t{0}, xa_air_rt_s_lookup_struct(al_nth(int64_t{1}, x), env)));
    } else if (al_eq(op, al_sym("offsetof")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{3}))) {
      return al_cons(al_sym("i64"), al_nth(int64_t{0}, xa_air_rt_s_lookup_field(al_nth(int64_t{1}, x), al_nth(int64_t{2}, x), env)));
    } else if (al_eq(op, al_sym("field-get")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{5}))) {
      const auto fld = xa_air_rt_s_lookup_field(al_nth(int64_t{1}, x), al_nth(int64_t{2}, x), env);
      const auto off = al_nth(int64_t{0}, fld);
      const auto w = al_nth(int64_t{1}, fld);
      const auto sl = xa_air_rt_s_slice(al_nth(int64_t{3}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{4}, x), al_sym("i64"), env, fs);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{4}, x), sl, (off + w), env, fs);
      return al_cons(al_sym("i64"), al_if(al_eq(mode, al_sym("none")), [&]() { return xa_air_rt_s_emit_elided_load(w, off, sl, al_nth(int64_t{4}, x), idx, env, fs); }, [&]() { return al_list(al_sym("xa-s-load-w"), w, off, mode, al_head(sl), al_nth(int64_t{1}, sl), idx); }));
    } else if (al_eq(op, al_sym("call-leaf")) && (xa_list_len(x) >= int64_t{2})) {
      return al_cons(al_sym("i64"), xa_air_rt_s_expand_call_leaf(al_nth(int64_t{1}, x), al_tail(al_tail(x)), env, fs));
    } else if (al_truthy(xa_air_rt_s_unop_p(op)) && al_truthy(xa_air_rt_s_form_p(x, int64_t{2}))) {
      [[maybe_unused]] const auto _isr = [&]() -> AlVal {
        if (al_eq(op, al_sym("popcnt")) && al_truthy(xa_sb_get_val("xa-s-isr", env))) {
          throw std::runtime_error(al_str("Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves"));
        } else {
          return true;
        }
      }();
      const auto e = xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs);
      return al_cons(al_sym("i64"), al_if(al_eq(op, al_sym("bit-not")), [&]() { return al_list(al_sym("xor"), e, int64_t{-1}); }, [&]() { return al_list(op, e); }));
    } else if (al_eq(op, al_sym("if")) &&
      al_truthy(xa_air_rt_s_form_p(x, int64_t{4})) &&
      (!(al_is_null(xa_air_rt_s_bl_if(
        al_nth(int64_t{1}, x),
        al_nth(int64_t{2}, x),
        al_nth(int64_t{3}, x),
        env,
        fs
      ))))) {
      return al_cons(al_sym("i64"), xa_air_rt_s_bl_if(
        al_nth(int64_t{1}, x),
        al_nth(int64_t{2}, x),
        al_nth(int64_t{3}, x),
        env,
        fs
      ));
    } else if (al_eq(op, al_sym("if")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{4}))) {
      const auto c = xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, fs);
      const auto a = xa_air_rt_s_expr(
        al_nth(int64_t{2}, x),
        al_sym("i64"),
        env,
        xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), true, env, fs)
      );
      const auto b = xa_air_rt_s_expr(
        al_nth(int64_t{3}, x),
        al_sym("i64"),
        env,
        xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), nullptr, env, fs)
      );
      return al_cons(al_sym("i64"), [&]() -> AlVal {
        if ((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
          al_truthy(xa_air_rt_s_bl_cond_p(al_nth(int64_t{1}, x), env)) &&
          ((al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, x), int64_t{3})) &&
              al_eq(al_head(al_nth(int64_t{2}, x)), al_sym("-")) &&
              al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, x)), int64_t{0}) &&
              al_is_sym(al_nth(int64_t{3}, x)) &&
              al_eq(al_nth(int64_t{2}, al_nth(int64_t{2}, x)), al_nth(int64_t{3}, x))) ||
            (al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{3}, x), int64_t{3})) &&
              al_eq(al_head(al_nth(int64_t{3}, x)), al_sym("-")) &&
              al_equal(al_nth(int64_t{1}, al_nth(int64_t{3}, x)), int64_t{0}) &&
              al_is_sym(al_nth(int64_t{2}, x)) &&
              al_eq(al_nth(int64_t{2}, al_nth(int64_t{3}, x)), al_nth(int64_t{2}, x))))) {
          return al_list(al_sym("select"), c, a, b);
        } else {
          return xa_air_rt_s_if_value(c, a, b);
        }
      }());
    } else if ((al_eq(op, al_sym("and")) || al_eq(op, al_sym("or"))) && (xa_list_len(x) >= int64_t{2})) {
      return al_cons(al_sym("bool"), al_cons(op, xa_air_rt_s_bool_args(al_tail(x), al_eq(op, al_sym("and")), env, fs, nullptr)));
    } else if (al_eq(op, al_sym("not")) && al_truthy(xa_air_rt_s_form_p(x, int64_t{2}))) {
      return al_cons(al_sym("bool"), al_list(al_sym("not"), xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, fs)));
    } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) && al_truthy(xa_air_rt_s_binop_p(op))) {
      const auto math = xa_air_rt_in_list_p(
        op,
        sexp(
          al_sym("+"),
          al_sym("-"),
          al_sym("*"),
          al_sym("umulh"),
          al_sym("mulh"),
          al_sym("bit-and"),
          al_sym("bit-or"),
          al_sym("bit-xor")
        )
      );
      const auto a = xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs);
      const auto b = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      return al_cons((al_truthy(math) ? al_sym("i64") : al_sym("bool")), al_list(xa_air_rt_s_binop_target(op), a, b));
    } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) && al_truthy(xa_air_rt_s_shift_p(op))) {
      const auto a = xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs);
      const auto b = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      return al_cons(al_sym("i64"), xa_air_rt_s_shift_expr(op, a, b));
    } else {
      throw std::runtime_error(al_str("Alien-S: unsupported expression or wrong operand count"));
    }
  } else {
    throw std::runtime_error(al_str("Alien-S: expected an i64 expression"));
  }
}

/// Returns true if op is a whitelisted total 64-bit unary ALU operator.
[[nodiscard]] AlVal xa_air_rt_s_unop_p(auto op) {
  return xa_air_rt_in_list_p(
    op,
    sexp(
      al_sym("ctz"),
      al_sym("clz"),
      al_sym("popcnt"),
      al_sym("popcnt-swar"),
      al_sym("bswap64"),
      al_sym("neg"),
      al_sym("bit-not")
    )
  );
}

/// Returns true if op is a whitelisted binary arithmetic, bitwise, or signed/unsigned comparison operator.
[[nodiscard]] AlVal xa_air_rt_s_binop_p(auto op) {
  return xa_air_rt_in_list_p(
    op,
    sexp(
      al_sym("+"),
      al_sym("-"),
      al_sym("*"),
      al_sym("umulh"),
      al_sym("mulh"),
      al_sym("bit-and"),
      al_sym("bit-or"),
      al_sym("bit-xor"),
      al_sym("="),
      al_sym("!="),
      al_sym("<"),
      al_sym("<="),
      al_sym(">"),
      al_sym(">="),
      al_sym("u<"),
      al_sym("u<="),
      al_sym("u>"),
      al_sym("u>=")
    )
  );
}

/// Map a typed Alien-S binary operator symbol to the underlying routine-DSL operator.
[[nodiscard]] AlVal xa_air_rt_s_binop_target(auto op) {
  if (al_eq(op, al_sym("bit-and"))) {
    return al_sym("and");
  } else if (al_eq(op, al_sym("bit-or"))) {
    return al_sym("or");
  } else if (al_eq(op, al_sym("bit-xor"))) {
    return al_sym("xor");
  } else if (al_eq(op, al_sym("="))) {
    return al_sym("==");
  } else {
    return op;
  }
}

/// Return true if op is one of the 64-bit i64 shift operators (shl, shr, sar).
[[nodiscard]] AlVal xa_air_rt_s_shift_p(auto op) {
  return xa_air_rt_in_list_p(op, sexp(al_sym("shl"), al_sym("shr"), al_sym("sar")));
}

/// Fold constant left shifts to the signed i64 bit pattern; other shifts keep AIR's modulo-64 semantics.
[[nodiscard]] AlVal xa_air_rt_s_shift_expr(auto op, auto a, auto b) {
  const auto n = al_if(al_is_int(b), [&]() { return al_mod((al_mod(b, int64_t{64}) + int64_t{64}), int64_t{64}); }, [&]() { return b; });
  if (al_eq(op, al_sym("shl")) && al_is_int(a) && al_is_int(n)) {
    const auto u = al_mod((al_mod((a * xa_air_h2l_pow2_val_loop(n, int64_t{1})), al_big_int("18446744073709551616")) + al_big_int("18446744073709551616")), al_big_int("18446744073709551616"));
    return xa_air_opt_i64_wrap(u);
  } else {
    return al_list(op, a, n);
  }
}

/// Materialize a single-bit mask from a boolean without branching. All other conditional arms stay lazy.
[[nodiscard]] AlVal xa_air_rt_s_if_value(auto c, auto a, auto b) {
  if (al_is_int(a) && al_is_int(b)) {
    const auto flip = (a == int64_t{0});
    const auto bit = al_if(al_truthy(flip), [&]() { return b; }, [&]() { return a; });
    const auto z = al_if(al_truthy(flip), [&]() { return a; }, [&]() { return b; });
    const auto k = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(bit));
    if ((z == int64_t{0}) && (bit == int64_t{1})) {
      return al_list(
        al_sym("zext"),
        al_sym("i64"),
        al_if(al_truthy(flip), [&]() { return al_list(al_sym("not"), c); }, [&]() { return c; })
      );
    } else if ((z == int64_t{0}) && (k >= int64_t{0})) {
      return al_list(
        al_sym("shl"),
        al_list(
          al_sym("zext"),
          al_sym("i64"),
          al_if(al_truthy(flip), [&]() { return al_list(al_sym("not"), c); }, [&]() { return c; })
        ),
        k
      );
    } else {
      return al_list(al_sym("if"), c, a, b);
    }
  } else {
    return al_list(al_sym("if"), c, a, b);
  }
}

/// Finds the tightest strictly smaller exact-equality local `root` in `fs` with `atom == root + d` (`d > 0`)
/// such that `0 <= base-k + d <= max-off`; returns `(root . (+ base-k d))` or `(atom . base-k)`.
[[nodiscard]] AlVal xa_air_rt_s_eq_root(auto fs, auto cur, auto atom, auto base_k, auto max_off, auto env, auto best_r, auto best_d) {
  if (al_is_null(cur)) {
    if (al_is_null(best_r)) {
      return al_cons(atom, base_k);
    } else {
      return al_cons(best_r, (base_k + best_d));
    }
  } else {
    const auto f = al_head(cur);
    const auto a = al_nth(int64_t{0}, f);
    const auto b = al_nth(int64_t{1}, f);
    const auto d = al_nth(int64_t{2}, f);
    if (al_equal(a, atom) &&
      (!(al_equal(b, atom))) &&
      (d > best_d) &&
      al_eq(xa_sb_get_val(b, env), al_sym("i64")) &&
      ((base_k + d) >= int64_t{0}) &&
      ((base_k + d) <= max_off) &&
      al_truthy(xa_air_rt_s_direct_p(fs, b, atom, (int64_t{0} - d)))) {
      return xa_air_rt_s_eq_root(fs, al_tail(cur), atom, base_k, max_off, env, b, d);
    } else {
      return xa_air_rt_s_eq_root(fs, al_tail(cur), atom, base_k, max_off, env, best_r, best_d);
    }
  }
}

/// Splits a proven-in-bounds index expression into `('const . k)` or `(base-sym . off)` (with `0 <= off <= 65544 - w`),
/// canonicalizing linear offsets and exact equality aliases so nearby accesses share one `l.ptr.add` base pointer.
[[nodiscard]] AlVal xa_air_rt_s_split_base_off(auto idx_src, auto extra_off, auto w, auto env, auto fs) {
  const auto l = xa_air_rt_s_lin(idx_src, env, fs);
  if (al_is_null(l)) {
    return nullptr;
  } else {
    const auto atom = al_head(l);
    const auto k = (al_tail(l) + extra_off);
    const auto max_off = (int64_t{65544} - w);
    if (al_equal(atom, xa_air_rt_s_zero())) {
      if ((k >= int64_t{0}) && ((k + w) <= int64_t{2147483647})) {
        return al_cons(al_sym("const"), k);
      } else {
        return nullptr;
      }
    } else if (al_eq(xa_sb_get_val(atom, env), al_sym("i64"))) {
      const auto rr = xa_air_rt_s_eq_root(fs, fs, atom, k, max_off, env, nullptr, int64_t{0});
      if ((al_tail(rr) >= int64_t{0}) && (al_tail(rr) <= max_off)) {
        return al_cons(al_sym(al_head(rr)), al_tail(rr));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Maps byte width 1/2/4/8 to its Alien-S v2 memory type symbol (`i8`/`i16`/`i32`/`i64`).
[[nodiscard]] AlVal xa_air_rt_s_mem_sym(auto w) {
  if (w == int64_t{1}) {
    return al_sym("i8");
  } else if (w == int64_t{2}) {
    return al_sym("i16");
  } else if (w == int64_t{4}) {
    return al_sym("i32");
  } else {
    return al_sym("i64");
  }
}

/// Maximum unsigned value for sub-64-bit store widths 1/2/4, or -1 for u64.
[[nodiscard]] AlVal xa_air_rt_s_vmax(auto w) {
  if (w == int64_t{1}) {
    return int64_t{255};
  } else if (w == int64_t{2}) {
    return int64_t{65535};
  } else if (w == int64_t{4}) {
    return int64_t{4294967295LL};
  } else {
    return int64_t{-1};
  }
}

/// Single-node non-recursive check that expression `e` lies in `[0, vmax]` (literals, narrow reads, linear bounds).
[[nodiscard]] AlVal xa_air_rt_s_val_atom_in_range_p(auto e, auto vmax, auto env, auto fs) {
  if (al_is_int(e) && (!al_is_f64(e))) {
    return ((e >= int64_t{0}) && (e <= vmax));
  } else if (!(al_is_null(xa_air_rt_s_read_span(e, env)))) {
    const auto rw = al_nth(int64_t{3}, xa_air_rt_s_read_span(e, env));
    return ((rw < int64_t{8}) &&
      ((xa_air_h2l_pow2_val_loop((int64_t{8} * rw), int64_t{1}) - int64_t{1}) <= vmax));
  } else {
    const auto l = xa_air_rt_s_lin(e, env, fs);
    const auto hi = al_if(al_truthy(xa_air_rt_s_nonneg_p(fs, l)), [&]() { return xa_air_rt_s_upper(e, env, fs); }, [&]() { return nullptr; });
    return ((!al_is_null(hi)) && (hi <= vmax));
  }
}

/// Tail-recursive worklist proving every `(expr vmax fs)` obligation in `stk` lies in `[0, vmax]` (`vmax = 2^k - 1`).
[[nodiscard]] AlVal xa_air_rt_s_val_range_loop(auto stk, auto env, auto fuel) {
  if (al_is_null(stk)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto rest = al_tail(stk);
    const auto e = al_nth(int64_t{0}, it);
    const auto vmax = al_nth(int64_t{1}, it);
    const auto fs = al_nth(int64_t{2}, it);
    if (vmax < int64_t{0}) {
      return nullptr;
    } else if (al_truthy(xa_air_rt_s_val_atom_in_range_p(e, vmax, env, fs))) {
      return xa_air_rt_s_val_range_loop(rest, env, al_fx_sub(fuel, int64_t{1}));
    } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{3})) && al_eq(al_head(e), al_sym("bit-and"))) {
      if (al_truthy(xa_air_rt_s_val_atom_in_range_p(al_nth(int64_t{1}, e), vmax, env, fs)) ||
        al_truthy(xa_air_rt_s_val_atom_in_range_p(al_nth(int64_t{2}, e), vmax, env, fs))) {
        return xa_air_rt_s_val_range_loop(rest, env, al_fx_sub(fuel, int64_t{1}));
      } else {
        return xa_air_rt_s_val_range_loop(
          al_cons(al_list(al_nth(int64_t{2}, e), vmax, fs), rest),
          env,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{3})) &&
      (al_eq(al_head(e), al_sym("bit-or")) || al_eq(al_head(e), al_sym("bit-xor")))) {
      return xa_air_rt_s_val_range_loop(
        al_cons(al_list(al_nth(int64_t{1}, e), vmax, fs), al_cons(al_list(al_nth(int64_t{2}, e), vmax, fs), rest)),
        env,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{3})) &&
      al_eq(al_head(e), al_sym("shr")) &&
      al_is_int(al_nth(int64_t{2}, e)) &&
      (!(al_is_f64(al_nth(int64_t{2}, e))))) {
      const auto n = al_mod((al_mod(al_nth(int64_t{2}, e), int64_t{64}) + int64_t{64}), int64_t{64});
      if ((n > int64_t{0}) &&
        ((xa_air_h2l_pow2_val_loop((int64_t{64} - n), int64_t{1}) - int64_t{1}) <= vmax)) {
        return xa_air_rt_s_val_range_loop(rest, env, al_fx_sub(fuel, int64_t{1}));
      } else if ((n > int64_t{0}) && (n <= int64_t{30})) {
        const auto hi = (((vmax + int64_t{1}) * xa_air_h2l_pow2_val_loop(n, int64_t{1})) - int64_t{1});
        return xa_air_rt_s_val_range_loop(
          al_cons(al_list(
            al_nth(int64_t{1}, e),
            al_if((hi > int64_t{9223372036854775807LL}), [&]() { return int64_t{9223372036854775807LL}; }, [&]() { return hi; }),
            fs
          ), rest),
          env,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{4})) && al_eq(al_head(e), al_sym("if"))) {
      return xa_air_rt_s_val_range_loop(
        al_cons(al_list(
          al_nth(int64_t{2}, e),
          vmax,
          xa_air_rt_s_cond_facts(al_nth(int64_t{1}, e), true, env, fs)
        ), al_cons(al_list(
          al_nth(int64_t{3}, e),
          vmax,
          xa_air_rt_s_cond_facts(al_nth(int64_t{1}, e), nullptr, env, fs)
        ), rest)),
        env,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// True when expression `e` is statically proven to lie in `[0, vmax]` (with `vmax = 2^k - 1`), eliding `l.ugt`.
[[nodiscard]] AlVal xa_air_rt_s_val_in_range_p(auto e, auto vmax, auto env, auto fs, auto fuel) {
  return xa_air_rt_s_val_range_loop(
    al_list(al_list(e, vmax, fs)),
    env,
    al_fx_mul(fuel, int64_t{4})
  );
}

/// Emits a proven-in-bounds slice load, sharing `ptr+` base pointers across offsets and direct displacements for constants.
[[nodiscard]] AlVal xa_air_rt_s_emit_elided_load(auto w, auto extra_off, auto sl, auto idx_src, auto idx, auto env, auto fs) {
  const auto ptr = al_head(sl);
  const auto slen = al_nth(int64_t{1}, sl);
  const auto ms = xa_air_rt_s_mem_sym(w);
  const auto sp = xa_air_rt_s_split_base_off(idx_src, extra_off, w, env, fs);
  if ((!al_is_null(sp)) && al_eq(al_head(sp), al_sym("const"))) {
    const auto ld = al_list(al_sym("load"), ms, ptr, al_tail(sp));
    if (w == int64_t{8}) {
      return ld;
    } else {
      return al_list(al_sym("zext"), al_sym("i64"), ld);
    }
  } else if ((w == int64_t{8}) && (extra_off == int64_t{0})) {
    return al_list(al_sym("load"), al_sym("i64"), ptr, idx);
  } else if ((!al_is_null(sp)) && (al_tail(sp) > int64_t{0})) {
    return al_list(al_sym("xa-s-load-w"), w, al_tail(sp), al_sym("none"), ptr, slen, al_head(sp));
  } else if ((!al_is_null(sp)) && ((w == int64_t{2}) || (w == int64_t{4}))) {
    return al_list(
      al_sym("zext"),
      al_sym("i64"),
      al_list(al_sym("load"), ms, al_list(al_sym("ptr+"), ptr, al_head(sp)), int64_t{0})
    );
  } else if (extra_off == int64_t{0}) {
    if (w == int64_t{8}) {
      return al_list(al_sym("load"), al_sym("i64"), ptr, idx);
    } else if (w == int64_t{1}) {
      return al_list(al_sym("zext"), al_sym("i64"), al_list(al_sym("load"), al_sym("i8"), ptr, idx));
    } else {
      return al_list(al_sym("xa-s-load-w"), w, int64_t{0}, al_sym("none"), ptr, slen, idx);
    }
  } else {
    return al_list(al_sym("xa-s-load-w"), w, extra_off, al_sym("none"), ptr, slen, idx);
  }
}

/// Emits a proven-in-bounds slice store, sharing `ptr+` base pointers and dropping `l.ugt` when value range is proven.
[[nodiscard]] AlVal xa_air_rt_s_emit_elided_store(auto w, auto extra_off, auto sl, auto idx_src, auto idx, auto val_src, auto val, auto env, auto fs) {
  const auto ptr = al_head(sl);
  const auto slen = al_nth(int64_t{1}, sl);
  const auto ms = xa_air_rt_s_mem_sym(w);
  const auto vmax = xa_air_rt_s_vmax(w);
  const auto lit_ok = ((vmax >= int64_t{0}) &&
    al_is_int(val) &&
    (!al_is_f64(val)) &&
    (val >= int64_t{0}) &&
    (val <= vmax));
  const auto val_ok = al_or(
    (w == int64_t{8}),
    [&]() -> AlVal {
      return al_or(
        lit_ok,
        [&]() -> AlVal {
          return xa_air_rt_s_val_in_range_p(val_src, vmax, env, fs, int64_t{8});
        }
      );
    }
  );
  const auto sp = xa_air_rt_s_split_base_off(idx_src, extra_off, w, env, fs);
  const auto vform = al_if((w == int64_t{8}), [&]() { return val; }, [&]() { return al_list(al_sym("trunc"), ms, val); });
  if (al_truthy(val_ok) && (!al_is_null(sp)) && al_eq(al_head(sp), al_sym("const"))) {
    return al_list(al_sym("store"), ms, ptr, al_tail(sp), vform);
  } else if ((!al_is_null(sp)) && al_eq(al_head(sp), al_sym("const"))) {
    if (w == int64_t{1}) {
      return al_list(al_sym("xa-s-byte-put"), al_sym("none"), ptr, slen, al_tail(sp), val);
    } else {
      return al_list(
        al_sym("xa-s-put-w"),
        w,
        int64_t{0},
        al_sym("none"),
        ptr,
        slen,
        al_tail(sp),
        val
      );
    }
  } else if (((w == int64_t{8}) || al_truthy(lit_ok)) &&
    (!al_is_null(sp)) &&
    (al_tail(sp) > int64_t{0})) {
    return al_list(
      al_sym("xa-s-put-w"),
      w,
      al_tail(sp),
      al_sym("none"),
      ptr,
      slen,
      al_head(sp),
      val
    );
  } else if (al_truthy(val_ok) &&
    (!al_is_null(sp)) &&
    ((al_tail(sp) > int64_t{0}) || (w == int64_t{2}) || (w == int64_t{4}))) {
    return al_list(
      al_sym("store"),
      ms,
      al_list(al_sym("ptr+"), ptr, al_head(sp)),
      al_tail(sp),
      vform
    );
  } else if (al_truthy(val_ok) && (extra_off == int64_t{0}) && ((w == int64_t{1}) || (w == int64_t{8}))) {
    return al_list(al_sym("store"), ms, ptr, idx, vform);
  } else if ((!al_is_null(sp)) && (al_tail(sp) > int64_t{0})) {
    return al_list(
      al_sym("xa-s-put-w"),
      w,
      al_tail(sp),
      al_sym("none"),
      ptr,
      slen,
      al_head(sp),
      val
    );
  } else if ((w == int64_t{1}) && (extra_off == int64_t{0})) {
    return al_list(al_sym("xa-s-byte-put"), al_sym("none"), ptr, slen, idx, val);
  } else {
    return al_list(al_sym("xa-s-put-w"), w, extra_off, al_sym("none"), ptr, slen, idx, val);
  }
}

/// Records proven natural base alignment (`2`, `4`, or `8` bytes) for slice `sl` only when `idx` is an integer literal
/// divisible by `w` (`idx mod w == 0`, so `(base | idx) & (w-1) == 0` / `(base + idx) & (w-1) == 0` strictly implies `base mod w == 0`).
[[nodiscard]] AlVal xa_air_rt_s_add_mmio_align(auto sl, auto idx, auto w, auto fs) {
  if ((w >= int64_t{2}) && al_is_int(idx) && (!al_is_f64(idx)) && (al_mod(idx, w) == int64_t{0})) {
    const auto n = al_str(al_nth(int64_t{1}, sl));
    const auto z = xa_air_rt_s_zero();
    const auto fs1 = xa_air_rt_s_fact_add(fs, al_cat("xa-s-al2-", n), z, int64_t{0});
    const auto fs2 = al_if((w >= int64_t{4}), [&]() { return xa_air_rt_s_fact_add(fs1, al_cat("xa-s-al4-", n), z, int64_t{0}); }, [&]() { return fs1; });
    if (w == int64_t{8}) {
      return xa_air_rt_s_fact_add(fs2, al_cat("xa-s-al8-", n), z, int64_t{0});
    } else {
      return fs2;
    }
  } else {
    return fs;
  }
}

/// True when `fs` already proves slice `sl` is naturally `w`-byte aligned and `idx` is an aligned constant offset.
[[nodiscard]] AlVal xa_air_rt_s_mmio_aligned_p(auto sl, auto idx, auto w, auto fs) {
  return al_or(
    (w == int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        al_is_int(idx),
        [&]() -> AlVal {
          return al_and(
            (!al_is_f64(idx)),
            [&]() -> AlVal {
              return al_and(
                (al_mod(idx, w) == int64_t{0}),
                [&]() -> AlVal {
                  return xa_air_rt_s_direct_p(
                    fs,
                    al_cat([&]() -> AlVal {
                      if (w == int64_t{8}) {
                        return "xa-s-al8-";
                      } else if (w == int64_t{4}) {
                        return "xa-s-al4-";
                      } else {
                        return "xa-s-al2-";
                      }
                    }(), al_str(al_nth(int64_t{1}, sl))),
                    xa_air_rt_s_zero(),
                    int64_t{0}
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

/// Describes a checked read as (slice index span width), or nil for a different expression.
[[nodiscard]] AlVal xa_air_rt_s_read_span(auto e, auto env) {
  if (!al_is_pair(e)) {
    return nullptr;
  } else if (al_truthy(xa_air_rt_s_form_p(e, int64_t{3}))) {
    const auto op = al_head(e);
    if (al_eq(op, al_sym("at"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{1}, int64_t{1});
    } else if (al_eq(op, al_sym("load-u16"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{2}, int64_t{2});
    } else if (al_eq(op, al_sym("load-u32"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{4}, int64_t{4});
    } else if (al_eq(op, al_sym("load-u64"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{8}, int64_t{8});
    } else if (al_eq(op, al_sym("mmio-load-u8"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{1}, int64_t{1});
    } else if (al_eq(op, al_sym("mmio-load-u16"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{2}, int64_t{2});
    } else if (al_eq(op, al_sym("mmio-load-u32"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{4}, int64_t{4});
    } else if (al_eq(op, al_sym("mmio-load-u64"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{8}, int64_t{8});
    } else if (al_eq(op, al_sym("atomic-load-acq-u64"))) {
      return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{8}, int64_t{8});
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(e), al_sym("atomic-xadd-u64!")) &&
    al_truthy(xa_air_rt_s_form_p(e, int64_t{4}))) {
    return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{8}, int64_t{8});
  } else if (al_eq(al_head(e), al_sym("atomic-cas-u64!")) &&
    al_truthy(xa_air_rt_s_form_p(e, int64_t{5}))) {
    return al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), int64_t{8}, int64_t{8});
  } else if (al_eq(al_head(e), al_sym("field-get")) && al_truthy(xa_air_rt_s_form_p(e, int64_t{5}))) {
    const auto fld = xa_air_rt_s_lookup_field(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e), env);
    return al_list(
      al_nth(int64_t{3}, e),
      al_nth(int64_t{4}, e),
      (al_nth(int64_t{0}, fld) + al_nth(int64_t{1}, fld)),
      al_nth(int64_t{1}, fld)
    );
  } else {
    return nullptr;
  }
}

/// Learns the minimum length and index bounds on the continuation of a checked access.
/// Linearization uses entry facts; the caller ensures neither operand is shadowed in fs.
[[nodiscard]] AlVal xa_air_rt_s_after_access(auto sl, auto index, auto span, auto env, auto entry, auto fs) {
  const auto n = al_str(al_nth(int64_t{1}, sl));
  const auto z = xa_air_rt_s_zero();
  const auto idx = xa_air_rt_s_rel_lin(index, env, entry);
  const auto next = xa_air_rt_s_fact_add(fs, z, n, (int64_t{0} - span));
  if (al_is_null(idx)) {
    return next;
  } else {
    return xa_air_rt_s_fact_add(
      xa_air_rt_s_fact_add(next, z, al_head(idx), al_tail(idx)),
      al_head(idx),
      n,
      (int64_t{0} - (al_tail(idx) + span))
    );
  }
}

/// Worklist walk learning bounds and MMIO alignment from strictly evaluated checked reads (never into if/and/or).
[[nodiscard]] AlVal xa_air_rt_s_after_read_loop(auto stk, auto env, auto entry, auto fs) {
  if (al_is_null(stk)) {
    return fs;
  } else {
    const auto e = al_head(stk);
    const auto rest = al_tail(stk);
    const auto span = xa_air_rt_s_read_span(e, env);
    if (!al_is_null(span)) {
      const auto sl = xa_air_rt_s_slice(al_head(span), env);
      const auto op = al_head(e);
      const auto fs1 = xa_air_rt_s_after_access(
        sl,
        al_nth(int64_t{1}, span),
        al_nth(int64_t{2}, span),
        env,
        entry,
        fs
      );
      const auto fs2 = [&]() -> AlVal {
        if (al_eq(op, al_sym("mmio-load-u16"))) {
          return xa_air_rt_s_add_mmio_align(sl, al_nth(int64_t{1}, span), int64_t{2}, fs1);
        } else if (al_eq(op, al_sym("mmio-load-u32"))) {
          return xa_air_rt_s_add_mmio_align(sl, al_nth(int64_t{1}, span), int64_t{4}, fs1);
        } else if (al_eq(op, al_sym("mmio-load-u64")) ||
          al_eq(op, al_sym("atomic-load-acq-u64")) ||
          al_eq(op, al_sym("atomic-xadd-u64!")) ||
          al_eq(op, al_sym("atomic-cas-u64!"))) {
          return xa_air_rt_s_add_mmio_align(sl, al_nth(int64_t{1}, span), int64_t{8}, fs1);
        } else {
          return fs1;
        }
      }();
      return xa_air_rt_s_after_read_loop(al_cons(al_nth(int64_t{1}, span), rest), env, entry, fs2);
    } else if (al_is_pair(e) && al_truthy(xa_air_proper_list_p(e))) {
      const auto op = al_head(e);
      const auto n = xa_list_len(e);
      if ((n == int64_t{2}) && al_truthy(xa_air_rt_s_unop_p(op))) {
        return xa_air_rt_s_after_read_loop(al_cons(al_nth(int64_t{1}, e), rest), env, entry, fs);
      } else if ((n == int64_t{3}) &&
        (al_truthy(xa_air_rt_s_binop_p(op)) || al_truthy(xa_air_rt_s_shift_p(op)))) {
        return xa_air_rt_s_after_read_loop(
          al_cons(al_nth(int64_t{1}, e), al_cons(al_nth(int64_t{2}, e), rest)),
          env,
          entry,
          fs
        );
      } else {
        return xa_air_rt_s_after_read_loop(rest, env, entry, fs);
      }
    } else {
      return xa_air_rt_s_after_read_loop(rest, env, entry, fs);
    }
  }
}

/// Learn from strictly evaluated checked reads (and MMIO alignment), never from unchecked or conditional subexpressions.
[[nodiscard]] AlVal xa_air_rt_s_after_read(auto e, auto env, auto entry, auto fs) {
  return xa_air_rt_s_after_read_loop(al_list(e), env, entry, fs);
}

/// Expands sequential let* scalar bindings left-to-right, returning (bindings env facts names).
[[nodiscard]] AlVal xa_air_rt_s_bindings(auto bs, auto env, auto fs, auto acc, auto names) {
  if (al_is_null(bs)) {
    return al_list(al_reverse(acc), env, fs, names);
  } else {
    const auto b = al_head(bs);
    const auto valid = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(b, int64_t{3})) &&
        al_eq(al_nth(int64_t{1}, b), al_sym("i64"))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: expected (name i64 initializer)"));
      }
    }();
    const auto nm = xa_air_rt_s_name(al_head(b));
    const auto e = al_nth(int64_t{2}, b);
    const auto init = xa_air_rt_s_expr(e, al_sym("i64"), env, fs);
    return xa_air_rt_s_bindings(
      al_tail(bs),
      xa_sb_put(nm, al_sym("i64"), env),
      xa_air_rt_s_assign(xa_air_rt_s_after_read(e, env, fs, fs), nm, e, env),
      al_cons(al_list(al_head(b), al_sym("i64"), init), acc),
      al_cons(nm, names)
    );
  }
}

/// Expand parallel let bindings in outer-env, rejecting duplicate names in the same binding list.
/// Initializers expand under the entry facts fs0 (they read the outer scope); fs accumulates the bindings.
/// Returns (bindings body-env facts names); an initializer naming an earlier sibling records no facts.
[[nodiscard]] AlVal xa_air_rt_s_let_bindings(auto bs, auto outer_env, auto body_env, auto fs0, auto fs, auto seen, auto acc, auto syms) {
  if (al_is_null(bs)) {
    return al_list(al_reverse(acc), body_env, fs, xa_air_rt_s_sym_names(syms, nullptr));
  } else {
    const auto b = al_head(bs);
    const auto valid = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(b, int64_t{3})) &&
        al_eq(al_nth(int64_t{1}, b), al_sym("i64"))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: expected (name i64 initializer)"));
      }
    }();
    const auto nm = xa_air_rt_s_name(al_head(b));
    const auto dup = [&]() -> AlVal {
      if (al_is_null(xa_sb_get(nm, seen))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: duplicate let binding ", nm)));
      }
    }();
    const auto e = al_nth(int64_t{2}, b);
    const auto init = xa_air_rt_s_expr(e, al_sym("i64"), outer_env, fs0);
    const auto fs1 = al_if(al_truthy(xa_air_rt_s_mentions_p(al_list(e), syms)), [&]() { return xa_air_rt_s_elim(fs, nm); }, [&]() { return xa_air_rt_s_assign(xa_air_rt_s_after_read(e, outer_env, fs0, fs), nm, e, outer_env); });
    return xa_air_rt_s_let_bindings(
      al_tail(bs),
      outer_env,
      xa_sb_put(nm, al_sym("i64"), body_env),
      fs0,
      fs1,
      xa_sb_put(nm, true, seen),
      al_cons(al_list(al_head(b), al_sym("i64"), init), acc),
      al_cons(al_head(b), syms)
    );
  }
}

/// Converts bound symbols to their name strings.
[[nodiscard]] AlVal xa_air_rt_s_sym_names(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_air_rt_s_sym_names(al_tail(syms), al_cons(al_str(al_head(syms)), acc));
  }
}

/// Expands statements in order, threading facts; returns (stmts facts exits brk).
/// After a statement that never falls through, the rest is unreachable and keeps the earlier facts.
[[nodiscard]] AlVal xa_air_rt_s_stmts(auto xs, auto env, auto fs, auto brk, auto acc, auto exits) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(acc), fs, exits, brk);
  } else {
    const auto ys = xa_air_rt_s_bl_ret_pair(xs, env);
    const auto r = xa_air_rt_s_stmt(al_head(ys), env, fs, brk);
    return xa_air_rt_s_stmts(
      al_tail(ys),
      env,
      al_if(al_truthy(al_nth(int64_t{2}, r)), [&]() { return fs; }, [&]() { return al_nth(int64_t{1}, r); }),
      al_nth(int64_t{3}, r),
      al_cons(al_nth(int64_t{0}, r), acc),
      al_or(exits, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
    );
  }
}

/// Expands a let/let* body and leaves its scope: facts about the bound names are forgotten (also at breaks inside).
[[nodiscard]] AlVal xa_air_rt_s_scope(auto head, auto b, auto body, auto brk) {
  const auto r = xa_air_rt_s_stmts(
    body,
    al_nth(int64_t{1}, b),
    al_nth(int64_t{2}, b),
    brk,
    nullptr,
    nullptr
  );
  const auto names = al_nth(int64_t{3}, b);
  return al_list(
    al_cons(head, al_cons(al_nth(int64_t{0}, b), al_nth(int64_t{0}, r))),
    xa_air_rt_s_elim_all(al_nth(int64_t{1}, r), names),
    al_nth(int64_t{2}, r),
    xa_air_rt_s_brk_elim(al_nth(int64_t{3}, r), brk, names, nullptr)
  );
}

/// Expands one if arm as a single statement, returning (stmt facts exits brk) like xa-air-rt-s-stmt.
[[nodiscard]] AlVal xa_air_rt_s_arm(auto x, auto env, auto fs, auto brk) {
  const auto r = xa_air_rt_s_stmts(al_list(x), env, fs, brk, nullptr, nullptr);
  return al_list(
    al_head(al_nth(int64_t{0}, r)),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Returns `(i-sym k bound-form bound-atom)` when `c` is `(<=|< (+ i K) bound)` (or `(+ K i)`) with `1 <= K <= 4096`
/// and loop-invariant `i64` `bound` (local symbol or `(len s)`), else `nil`.
// local
[[nodiscard]] AlVal xa_air_rt_s_match_add_cmp(auto c, auto env, auto assigned) {
  if (!(al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    (al_eq(al_head(c), al_sym("<=")) || al_eq(al_head(c), al_sym("<"))) &&
    al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{1}, c), int64_t{3})) &&
    al_eq(al_head(al_nth(int64_t{1}, c)), al_sym("+")))) {
    return nullptr;
  } else {
    const auto lhs = al_nth(int64_t{1}, c);
    const auto rhs = al_nth(int64_t{2}, c);
    const auto a = al_nth(int64_t{1}, lhs);
    const auto b = al_nth(int64_t{2}, lhs);
    const auto ik = [&]() -> AlVal {
      if (al_is_sym(a) &&
        al_eq(xa_air_rt_s_binding(a, env), al_sym("i64")) &&
        al_is_int(b) &&
        (!al_is_f64(b)) &&
        (b >= int64_t{1}) &&
        (b <= int64_t{4096})) {
        return al_cons(a, b);
      } else if (al_is_sym(b) &&
        al_eq(xa_air_rt_s_binding(b, env), al_sym("i64")) &&
        al_is_int(a) &&
        (!al_is_f64(a)) &&
        (a >= int64_t{1}) &&
        (a <= int64_t{4096})) {
        return al_cons(b, a);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(ik)) {
      return nullptr;
    } else {
      const auto bat = [&]() -> AlVal {
        if (al_is_sym(rhs) &&
          al_eq(xa_air_rt_s_binding(rhs, env), al_sym("i64")) &&
          (!(al_truthy(xa_air_rt_in_list_p(al_str(rhs), assigned))))) {
          return al_str(rhs);
        } else if (al_truthy(xa_air_rt_s_form_p(rhs, int64_t{2})) &&
          al_eq(al_head(rhs), al_sym("len")) &&
          al_is_sym(al_nth(int64_t{1}, rhs))) {
          const auto e = xa_sb_get(al_str(al_nth(int64_t{1}, rhs)), env);
          if ((!al_is_null(e)) && al_is_pair(al_tail(e))) {
            return al_str(al_nth(int64_t{1}, al_tail(e)));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(bat)) {
        return nullptr;
      } else {
        return al_list(al_head(ik), al_tail(ik), rhs, bat);
      }
    }
  }
}

/// Rewrites `(<=|< (+ i K) bound)` to `(<=|< i (- bound K))` when `fs` proves neither `i + K` nor `bound - K` wraps.
// local
[[nodiscard]] AlVal xa_air_rt_s_rewrite_add_cmp(auto c, auto env, auto fs, auto assigned) {
  const auto m = xa_air_rt_s_match_add_cmp(c, env, assigned);
  if ((!al_is_null(m)) &&
    al_truthy(xa_air_rt_s_room_p(fs, al_str(al_nth(int64_t{0}, m)), al_nth(int64_t{1}, m))) &&
    al_truthy(xa_air_rt_s_room_p(fs, al_nth(int64_t{3}, m), (int64_t{0} - al_nth(int64_t{1}, m))))) {
    return al_list(
      al_head(c),
      al_nth(int64_t{0}, m),
      al_list(al_sym("-"), al_nth(int64_t{2}, m), al_nth(int64_t{1}, m))
    );
  } else {
    return c;
  }
}

/// Expands a while loop: candidate invariants that fail at the end of the body are dropped and the body re-expanded.
[[nodiscard]] AlVal xa_air_rt_s_while_fix(auto x, auto env, auto base, auto cands, auto brk, auto assigned) {
  const auto head = xa_air_rt_s_fact_add_all(base, cands);
  const auto c0 = xa_air_rt_s_rewrite_add_cmp(
    xa_air_rt_s_fold_and(al_nth(int64_t{1}, x), env, head),
    env,
    head,
    assigned
  );
  const auto c = xa_air_rt_s_expr(c0, al_sym("bool"), env, head);
  const auto r = xa_air_rt_s_stmts(
    al_tail(al_tail(x)),
    env,
    xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), true, env, head),
    nullptr,
    nullptr,
    nullptr
  );
  const auto kept = al_if(al_truthy(al_nth(int64_t{2}, r)), [&]() { return cands; }, [&]() { return xa_air_rt_s_provable(al_nth(int64_t{1}, r), cands, nullptr); });
  if (xa_list_len(kept) < xa_list_len(cands)) {
    return xa_air_rt_s_while_fix(x, env, base, kept, brk, assigned);
  } else {
    return al_list(
      al_cons(al_sym("while"), al_cons(c, al_nth(int64_t{0}, r))),
      xa_air_rt_s_join_all(
        al_nth(int64_t{3}, r),
        xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), nullptr, env, head)
      ),
      nullptr,
      brk
    );
  }
}

/// Expands a checked aligned 64-bit atomic slice op (`atomic-load-acq-u64`, `atomic-store-rel-u64!`,
/// `atomic-cas-u64!`, `atomic-xadd-u64!`), reusing BCE bounds mode and proven 8-byte alignment facts from `fs`.
[[nodiscard]] AlVal xa_air_rt_s_atomic_form(auto x, auto env, auto fs) {
  const auto op = al_head(x);
  const auto is_ld = al_eq(op, al_sym("atomic-load-acq-u64"));
  const auto sl = al_if(al_truthy(is_ld), [&]() { return xa_air_rt_s_slice(al_nth(int64_t{1}, x), env); }, [&]() { return xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env); });
  const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, int64_t{8}, env, fs);
  const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
  const auto al_p = xa_air_rt_s_mmio_aligned_p(sl, idx, int64_t{8}, fs);
  const auto tag = al_cons(al_p, mode);
  const auto base_args = al_list(tag, al_head(sl), al_nth(int64_t{1}, sl), al_nth(int64_t{3}, sl), idx);
  if (al_truthy(is_ld)) {
    if (al_truthy(al_p) && al_eq(mode, al_sym("none"))) {
      return al_list(al_sym("load-acq"), al_sym("i64"), al_head(sl), idx);
    } else {
      return al_cons(al_sym("xa-s-atomic-load"), base_args);
    }
  } else if (al_eq(op, al_sym("atomic-store-rel-u64!"))) {
    const auto val = xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs);
    if (al_truthy(al_p) && al_eq(mode, al_sym("none"))) {
      return al_list(al_sym("store-rel"), al_sym("i64"), al_head(sl), idx, val);
    } else {
      return al_cons(al_sym("xa-s-atomic-store"), al_append(base_args, al_list(val)));
    }
  } else if (al_eq(op, al_sym("atomic-xadd-u64!"))) {
    const auto delta = xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs);
    if (al_truthy(al_p) && al_eq(mode, al_sym("none"))) {
      return al_list(al_sym("xadd"), al_sym("i64"), al_head(sl), idx, delta);
    } else {
      return al_cons(al_sym("xa-s-atomic-xadd"), al_append(base_args, al_list(delta)));
    }
  } else {
    const auto exp_ = xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs);
    const auto des = xa_air_rt_s_expr(al_nth(int64_t{4}, x), al_sym("i64"), env, fs);
    return al_cons(al_sym("xa-s-atomic-cas"), al_append(base_args, al_list(exp_, des)));
  }
}

/// Keeps the slice's raw ABI base for alignment and selects residual bounds mode from `fs`.
/// Emits a direct volatile load when bounds and natural base+offset alignment are already proven in `fs`.
[[nodiscard]] AlVal xa_air_rt_s_mmio_form(auto x, auto env, auto fs, auto write_p) {
  const auto op = al_head(x);
  const auto w = [&]() -> AlVal {
    if (al_eq(op, al_sym("mmio-load-u8")) || al_eq(op, al_sym("mmio-put-u8!"))) {
      return int64_t{1};
    } else if (al_eq(op, al_sym("mmio-load-u16")) || al_eq(op, al_sym("mmio-put-u16!"))) {
      return int64_t{2};
    } else if (al_eq(op, al_sym("mmio-load-u32")) || al_eq(op, al_sym("mmio-put-u32!"))) {
      return int64_t{4};
    } else {
      return int64_t{8};
    }
  }();
  const auto sl = al_if(al_truthy(write_p), [&]() { return xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env); }, [&]() { return xa_air_rt_s_slice(al_nth(int64_t{1}, x), env); });
  const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, w, env, fs);
  const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
  const auto args = al_list(
    al_cons(w, mode),
    al_head(sl),
    al_nth(int64_t{1}, sl),
    al_nth(int64_t{3}, sl),
    idx
  );
  if (al_truthy(write_p)) {
    return al_cons(al_sym("xa-s-mmio-put"), al_append(args, al_list(xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs))));
  } else if (al_eq(mode, al_sym("none")) && al_truthy(xa_air_rt_s_mmio_aligned_p(sl, idx, w, fs))) {
    if (w == int64_t{8}) {
      return al_list(al_sym("load-vol"), al_sym("i64"), al_head(sl), idx);
    } else {
      return al_list(
        al_sym("zext"),
        al_sym("i64"),
        al_list(al_sym("load-vol"), xa_air_rt_s_mem_sym(w), al_head(sl), idx)
      );
    }
  } else {
    return al_cons(al_sym("xa-s-mmio-load"), args);
  }
}

/// Typechecks and expands one statement; returns (stmt facts exits brk), where brk lists break-point facts
/// of the innermost while (or is 'none outside loops) and exits is true when control never falls through.
[[nodiscard]] AlVal xa_air_rt_s_stmt(auto x, auto env, auto fs, auto brk) {
  if (!(al_is_pair(x) && al_truthy(xa_air_proper_list_p(x)))) {
    throw std::runtime_error(al_str("Alien-S: expected a statement"));
  } else {
    const auto op = al_head(x);
    const auto n = xa_list_len(x);
    if (al_eq(op, al_sym("return")) && (n == int64_t{2})) {
      return al_list(
        al_list(al_sym("ret"), xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs)),
        fs,
        true,
        brk
      );
    } else if (al_eq(op, al_sym("set!")) && (n == int64_t{3})) {
      const auto v = al_nth(int64_t{1}, x);
      if (al_eq(xa_air_rt_s_binding(v, env), al_sym("i64"))) {
        return al_list(
          al_list(
            al_sym("set!"),
            v,
            xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs)
          ),
          xa_air_rt_s_assign(
            xa_air_rt_s_after_read(al_nth(int64_t{2}, x), env, fs, fs),
            al_str(v),
            al_nth(int64_t{2}, x),
            env
          ),
          nullptr,
          brk
        );
      } else {
        throw std::runtime_error(al_str("Alien-S: slice parameters cannot be assigned"));
      }
    } else if (al_eq(op, al_sym("put!")) && (n == int64_t{4})) {
      const auto sl = xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      const auto fs1 = xa_air_rt_s_after_read(al_nth(int64_t{2}, x), env, fs, fs);
      const auto val = xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs1);
      const auto fs2 = xa_air_rt_s_after_read(al_nth(int64_t{3}, x), env, fs1, fs1);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, int64_t{1}, env, fs1);
      return al_list(
        [&]() -> AlVal {
          if (al_eq(mode, al_sym("none"))) {
            return xa_air_rt_s_emit_elided_store(
              int64_t{1},
              int64_t{0},
              sl,
              al_nth(int64_t{2}, x),
              idx,
              al_nth(int64_t{3}, x),
              val,
              env,
              fs1
            );
          } else {
            return al_list(al_sym("xa-s-byte-put"), mode, al_head(sl), al_nth(int64_t{1}, sl), idx, val);
          }
        }(),
        xa_air_rt_s_after_access(sl, al_nth(int64_t{2}, x), int64_t{1}, env, fs2, fs2),
        nullptr,
        brk
      );
    } else if ((al_eq(op, al_sym("put-u16!")) ||
        al_eq(op, al_sym("put-u32!")) ||
        al_eq(op, al_sym("put-u64!"))) &&
      (n == int64_t{4})) {
      const auto w = [&]() -> AlVal {
        if (al_eq(op, al_sym("put-u16!"))) {
          return int64_t{2};
        } else if (al_eq(op, al_sym("put-u32!"))) {
          return int64_t{4};
        } else {
          return int64_t{8};
        }
      }();
      const auto sl = xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs);
      const auto fs1 = xa_air_rt_s_after_read(al_nth(int64_t{2}, x), env, fs, fs);
      const auto val = xa_air_rt_s_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, fs1);
      const auto fs2 = xa_air_rt_s_after_read(al_nth(int64_t{3}, x), env, fs1, fs1);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{2}, x), sl, w, env, fs1);
      return al_list(
        [&]() -> AlVal {
          if (al_eq(mode, al_sym("none"))) {
            return xa_air_rt_s_emit_elided_store(
              w,
              int64_t{0},
              sl,
              al_nth(int64_t{2}, x),
              idx,
              al_nth(int64_t{3}, x),
              val,
              env,
              fs1
            );
          } else {
            return al_list(
              al_sym("xa-s-put-w"),
              w,
              int64_t{0},
              mode,
              al_head(sl),
              al_nth(int64_t{1}, sl),
              idx,
              val
            );
          }
        }(),
        xa_air_rt_s_after_access(sl, al_nth(int64_t{2}, x), w, env, fs2, fs2),
        nullptr,
        brk
      );
    } else if (al_truthy(xa_air_rt_in_list_p(
        op,
        sexp(
          al_sym("mmio-put-u8!"),
          al_sym("mmio-put-u16!"),
          al_sym("mmio-put-u32!"),
          al_sym("mmio-put-u64!")
        )
      )) &&
      (n == int64_t{4})) {
      const auto w = [&]() -> AlVal {
        if (al_eq(op, al_sym("mmio-put-u8!"))) {
          return int64_t{1};
        } else if (al_eq(op, al_sym("mmio-put-u16!"))) {
          return int64_t{2};
        } else if (al_eq(op, al_sym("mmio-put-u32!"))) {
          return int64_t{4};
        } else {
          return int64_t{8};
        }
      }();
      const auto sl = xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env);
      return al_list(
        xa_air_rt_s_mmio_form(x, env, fs, true),
        xa_air_rt_s_add_mmio_align(
          sl,
          al_nth(int64_t{2}, x),
          w,
          xa_air_rt_s_after_access(sl, al_nth(int64_t{2}, x), w, env, fs, fs)
        ),
        nullptr,
        brk
      );
    } else if (al_truthy(xa_air_rt_s_isa_stmt_p(op))) {
      return al_list(xa_air_rt_s_expand_isa_stmt(x, env, fs), fs, nullptr, brk);
    } else if (al_eq(op, al_sym("let-mv")) &&
      (n >= int64_t{4}) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, x)))) {
      return xa_air_rt_s_expand_let_mv(x, env, fs, brk);
    } else if (((al_eq(op, al_sym("atomic-store-rel-u64!")) || al_eq(op, al_sym("atomic-xadd-u64!"))) &&
        (n == int64_t{4})) ||
      (al_eq(op, al_sym("atomic-cas-u64!")) && (n == int64_t{5}))) {
      const auto sl = xa_air_rt_s_mut_slice(al_nth(int64_t{1}, x), env);
      return al_list(
        xa_air_rt_s_atomic_form(x, env, fs),
        xa_air_rt_s_add_mmio_align(
          sl,
          al_nth(int64_t{2}, x),
          int64_t{8},
          xa_air_rt_s_after_access(sl, al_nth(int64_t{2}, x), int64_t{8}, env, fs, fs)
        ),
        nullptr,
        brk
      );
    } else if ((n == int64_t{1}) &&
      al_truthy(xa_air_rt_in_list_p(
        op,
        sexp(al_sym("fence-acq"), al_sym("fence-rel"), al_sym("fence-seq"))
      ))) {
      return al_list(
        al_list(
          al_sym("fence"),
          [&]() -> AlVal {
            if (al_eq(op, al_sym("fence-acq"))) {
              return al_sym("io-acq");
            } else if (al_eq(op, al_sym("fence-rel"))) {
              return al_sym("io-rel");
            } else {
              return al_sym("io-seq");
            }
          }()
        ),
        fs,
        nullptr,
        brk
      );
    } else if (al_eq(op, al_sym("field-put!")) && (n == int64_t{6})) {
      const auto fld = xa_air_rt_s_lookup_field(al_nth(int64_t{1}, x), al_nth(int64_t{2}, x), env);
      const auto off = al_nth(int64_t{0}, fld);
      const auto w = al_nth(int64_t{1}, fld);
      const auto sl = xa_air_rt_s_mut_slice(al_nth(int64_t{3}, x), env);
      const auto idx = xa_air_rt_s_expr(al_nth(int64_t{4}, x), al_sym("i64"), env, fs);
      const auto fs1 = xa_air_rt_s_after_read(al_nth(int64_t{4}, x), env, fs, fs);
      const auto val = xa_air_rt_s_expr(al_nth(int64_t{5}, x), al_sym("i64"), env, fs1);
      const auto fs2 = xa_air_rt_s_after_read(al_nth(int64_t{5}, x), env, fs1, fs1);
      const auto mode = xa_air_rt_s_check_mode(al_nth(int64_t{4}, x), sl, (off + w), env, fs1);
      return al_list(
        [&]() -> AlVal {
          if (al_eq(mode, al_sym("none"))) {
            return xa_air_rt_s_emit_elided_store(
              w,
              off,
              sl,
              al_nth(int64_t{4}, x),
              idx,
              al_nth(int64_t{5}, x),
              val,
              env,
              fs1
            );
          } else {
            return al_list(
              al_sym("xa-s-put-w"),
              w,
              off,
              mode,
              al_head(sl),
              al_nth(int64_t{1}, sl),
              idx,
              val
            );
          }
        }(),
        xa_air_rt_s_after_access(sl, al_nth(int64_t{4}, x), (off + w), env, fs2, fs2),
        nullptr,
        brk
      );
    } else if (al_eq(op, al_sym("break")) && (n == int64_t{1})) {
      if (al_eq(brk, al_sym("none"))) {
        throw std::runtime_error(al_str("Alien-S: break outside while"));
      } else {
        return al_list(al_list(al_sym("break")), fs, true, al_cons(fs, brk));
      }
    } else if (al_eq(op, al_sym("let")) &&
      (n >= int64_t{3}) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, x)))) {
      return xa_air_rt_s_scope(
        al_sym("let"),
        xa_air_rt_s_let_bindings(
          al_nth(int64_t{1}, x),
          env,
          env,
          fs,
          fs,
          AlMap{},
          nullptr,
          nullptr
        ),
        al_tail(al_tail(x)),
        brk
      );
    } else if (al_eq(op, al_sym("let*")) &&
      (n >= int64_t{3}) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, x)))) {
      return xa_air_rt_s_scope(
        al_sym("let*"),
        xa_air_rt_s_bindings(al_nth(int64_t{1}, x), env, fs, nullptr, nullptr),
        al_tail(al_tail(x)),
        brk
      );
    } else if (al_eq(op, al_sym("if")) && ((n == int64_t{3}) || (n == int64_t{4}))) {
      const auto c = xa_air_rt_s_expr(
        xa_air_rt_s_fold_cond(al_nth(int64_t{1}, x), env, fs),
        al_sym("bool"),
        env,
        fs
      );
      const auto rt = xa_air_rt_s_arm(
        al_nth(int64_t{2}, x),
        env,
        xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), true, env, fs),
        brk
      );
      const auto fe = xa_air_rt_s_cond_facts(al_nth(int64_t{1}, x), nullptr, env, fs);
      const auto re = al_if((n == int64_t{4}), [&]() { return xa_air_rt_s_arm(al_nth(int64_t{3}, x), env, fe, al_nth(int64_t{3}, rt)); }, [&]() { return al_list(nullptr, fe, nullptr, al_nth(int64_t{3}, rt)); });
      const auto ext = al_nth(int64_t{2}, rt);
      const auto exe = al_nth(int64_t{2}, re);
      return al_list(
        xa_air_rt_s_emit_if_fused(
          c,
          al_nth(int64_t{0}, rt),
          al_nth(int64_t{0}, re),
          (n == int64_t{4})
        ),
        [&]() -> AlVal {
          if (al_truthy(ext) && al_truthy(exe)) {
            return fs;
          } else if (al_truthy(ext)) {
            return al_nth(int64_t{1}, re);
          } else if (al_truthy(exe)) {
            return al_nth(int64_t{1}, rt);
          } else {
            return xa_air_rt_s_join(al_nth(int64_t{1}, rt), al_nth(int64_t{1}, re));
          }
        }(),
        al_and(ext, [&]() -> AlVal { return exe; }),
        al_nth(int64_t{3}, re)
      );
    } else if (al_eq(op, al_sym("while")) && (n >= int64_t{3})) {
      return xa_air_rt_s_while(x, env, fs, brk);
    } else if (al_eq(op, al_sym("progn"))) {
      const auto r = xa_air_rt_s_stmts(al_tail(x), env, fs, brk, nullptr, nullptr);
      return al_list(
        al_cons(al_sym("progn"), al_nth(int64_t{0}, r)),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    } else {
      throw std::runtime_error(al_str("Alien-S: unsupported statement or wrong operand count"));
    }
  }
}

/// True when x is an integer literal in the i64 range (the only literals xa-air-rt-s-expr-type accepts).
[[nodiscard]] AlVal xa_air_rt_s_i64_lit_p(auto x) {
  return (al_is_int(x) &&
    (!al_is_f64(x)) &&
    (x >= int64_t{-9223372036854775807LL-1}) &&
    (x <= int64_t{9223372036854775807LL}));
}

/// True when x is an integer literal or an i64 local: an operand that costs nothing to evaluate and cannot trap.
[[nodiscard]] AlVal xa_air_rt_s_bl_atom_p(auto x, auto env) {
  if (al_is_int(x)) {
    return xa_air_rt_s_i64_lit_p(x);
  } else if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    const auto e = xa_sb_get(al_str(x), env);
    return ((!al_is_null(e)) && al_eq(al_tail(e), al_sym("i64")));
  } else {
    return nullptr;
  }
}

/// True when x is an atom or one total ALU operation over atoms (no slice access or call, so evaluating it never traps).
[[nodiscard]] AlVal xa_air_rt_s_bl_term_p(auto x, auto env) {
  if (al_truthy(xa_air_rt_s_bl_atom_p(x, env))) {
    return true;
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{2})) && al_truthy(xa_air_rt_s_unop_p(al_head(x)))) {
    return xa_air_rt_s_bl_atom_p(al_nth(int64_t{1}, x), env);
  } else if (al_truthy(xa_air_rt_s_form_p(x, int64_t{3})) &&
    (al_truthy(xa_air_rt_in_list_p(
        al_head(x),
        sexp(
          al_sym("+"),
          al_sym("-"),
          al_sym("*"),
          al_sym("bit-and"),
          al_sym("bit-or"),
          al_sym("bit-xor")
        )
      )) ||
      al_truthy(xa_air_rt_s_shift_p(al_head(x))))) {
    return al_and(
      xa_air_rt_s_bl_atom_p(al_nth(int64_t{1}, x), env),
      [&]() -> AlVal {
        return xa_air_rt_s_bl_atom_p(al_nth(int64_t{2}, x), env);
      }
    );
  } else {
    return nullptr;
  }
}

/// Worklist check for xa-air-rt-s-bl-cond-p: k counts the comparisons seen so far (at most 4 are eager).
[[nodiscard]] AlVal xa_air_rt_s_bl_cond_loop(auto stk, auto env, auto k) {
  if (k > int64_t{4}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return true;
  } else {
    const auto c = al_head(stk);
    if (!(al_is_pair(c) && al_truthy(xa_air_proper_list_p(c)))) {
      return nullptr;
    } else if (al_eq(al_head(c), al_sym("not")) && al_truthy(xa_air_rt_s_form_p(c, int64_t{2}))) {
      return xa_air_rt_s_bl_cond_loop(al_cons(al_nth(int64_t{1}, c), al_tail(stk)), env, k);
    } else if ((al_eq(al_head(c), al_sym("and")) || al_eq(al_head(c), al_sym("or"))) &&
      (xa_list_len(c) >= int64_t{2})) {
      return xa_air_rt_s_bl_cond_loop(xa_append_fast(al_tail(c), al_tail(stk)), env, k);
    } else if (al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
      al_truthy(xa_air_rt_in_list_p(
        al_head(c),
        sexp(
          al_sym("<"),
          al_sym("<="),
          al_sym(">"),
          al_sym(">="),
          al_sym("="),
          al_sym("!="),
          al_sym("u<"),
          al_sym("u<="),
          al_sym("u>"),
          al_sym("u>=")
        )
      ))) {
      return al_and(
        xa_air_rt_s_bl_term_p(al_nth(int64_t{1}, c), env),
        [&]() -> AlVal {
          return al_and(
            xa_air_rt_s_bl_term_p(al_nth(int64_t{2}, c), env),
            [&]() -> AlVal {
              return xa_air_rt_s_bl_cond_loop(al_tail(stk), env, al_fx_add(k, int64_t{1}));
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// True when condition c is at most 4 comparisons of trap-free terms joined by and/or/not, so evaluating all of it
/// eagerly (no short circuit) has the same result and no effect.
[[nodiscard]] AlVal xa_air_rt_s_bl_cond_p(auto c, auto env) {
  return xa_air_rt_s_bl_cond_loop(al_list(c), env, int64_t{0});
}

/// The comparison that holds exactly when `(op a b)` does not.
[[nodiscard]] AlVal xa_air_rt_s_neg_cmp(auto op) {
  if (al_eq(op, al_sym("<"))) {
    return al_sym(">=");
  } else if (al_eq(op, al_sym(">="))) {
    return al_sym("<");
  } else if (al_eq(op, al_sym(">"))) {
    return al_sym("<=");
  } else if (al_eq(op, al_sym("<="))) {
    return al_sym(">");
  } else if (al_eq(op, al_sym("="))) {
    return al_sym("!=");
  } else if (al_eq(op, al_sym("!="))) {
    return al_sym("=");
  } else if (al_eq(op, al_sym("u<"))) {
    return al_sym("u>=");
  } else if (al_eq(op, al_sym("u>="))) {
    return al_sym("u<");
  } else if (al_eq(op, al_sym("u>"))) {
    return al_sym("u<=");
  } else {
    return al_sym("u>");
  }
}

/// Expands an eager condition (xa-air-rt-s-bl-cond-p) to an i64 that is 1 when c evaluates to pol and 0 otherwise:
/// each comparison (negated for pol false) becomes a zext bit and and/or become bitwise and/or (De Morgan).
[[nodiscard]] AlVal xa_air_rt_s_bl_bits(auto c, auto pol, auto env, auto fs) {
  const auto op = al_head(c);
  if (al_eq(op, al_sym("not"))) {
    return xa_air_rt_s_bl_bits(al_nth(int64_t{1}, c), (!al_truthy(pol)), env, fs);
  } else if (al_eq(op, al_sym("and")) || al_eq(op, al_sym("or"))) {
    const auto bits = xa_air_rt_s_bl_bits_args(al_tail(c), pol, env, fs, nullptr);
    return xa_air_rt_s_bl_fold(
      (al_eq(al_eq(op, al_sym("and")), pol) ? al_sym("and") : al_sym("or")),
      al_head(bits),
      al_tail(bits)
    );
  } else {
    return al_list(
      al_sym("zext"),
      al_sym("i64"),
      xa_air_rt_s_expr(
        al_if(al_truthy(pol), [&]() { return c; }, [&]() { return al_list(xa_air_rt_s_neg_cmp(op), al_nth(int64_t{1}, c), al_nth(int64_t{2}, c)); }),
        al_sym("bool"),
        env,
        fs
      )
    );
  }
}

/// Folds expanded 0/1 operands into nested binary bitwise `(op (op a b) c)` forms (a single operand is itself).
[[nodiscard]] AlVal xa_air_rt_s_bl_fold(auto op, auto acc, auto xs) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_rt_s_bl_fold(op, al_list(op, acc, al_head(xs)), al_tail(xs));
  }
}

/// Expands each operand of an eager and/or with xa-air-rt-s-bl-bits.
[[nodiscard]] AlVal xa_air_rt_s_bl_bits_args(auto xs, auto pol, auto env, auto fs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_s_bl_bits_args(
      al_tail(xs),
      pol,
      env,
      fs,
      al_cons(xa_air_rt_s_bl_bits(al_head(xs), pol, env, fs), acc)
    );
  }
}

/// Branch-free `(if c a b)` for eager `c`: handles `{0, 2^k}` on all leaves, and `{-1, 1}` / 3-way `(-1, 1, 0)` on module leaves.
[[nodiscard]] AlVal xa_air_rt_s_bl_if(auto c, auto a, auto b, auto env, auto fs) {
  if (!(al_truthy(xa_air_rt_s_bl_cond_p(c, env)))) {
    return nullptr;
  } else if ((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
    al_equal(a, int64_t{-1}) &&
    al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    al_eq(al_head(c), al_sym("<")) &&
    al_truthy(xa_air_rt_s_form_p(b, int64_t{4})) &&
    al_eq(al_head(b), al_sym("if")) &&
    al_equal(al_nth(int64_t{2}, b), int64_t{1}) &&
    al_equal(al_nth(int64_t{3}, b), int64_t{0}) &&
    al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{1}, b), int64_t{3})) &&
    al_eq(al_head(al_nth(int64_t{1}, b)), al_sym(">")) &&
    al_equal(al_nth(int64_t{1}, c), al_nth(int64_t{1}, al_nth(int64_t{1}, b))) &&
    al_equal(al_nth(int64_t{2}, c), al_nth(int64_t{2}, al_nth(int64_t{1}, b)))) {
    return al_list(
      al_sym("-"),
      xa_air_rt_s_bl_bits(al_nth(int64_t{1}, b), true, env, fs),
      xa_air_rt_s_bl_bits(c, true, env, fs)
    );
  } else if (!(al_truthy(xa_air_rt_s_i64_lit_p(a)) && al_truthy(xa_air_rt_s_i64_lit_p(b)) && (!(a == b)))) {
    return nullptr;
  } else if ((a == int64_t{0}) || (b == int64_t{0})) {
    const auto pol = (!(a == int64_t{0}));
    const auto bit = al_if(al_truthy(pol), [&]() { return a; }, [&]() { return b; });
    const auto k = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(bit));
    if (bit == int64_t{1}) {
      return xa_air_rt_s_bl_bits(c, pol, env, fs);
    } else if (k >= int64_t{0}) {
      return al_list(al_sym("shl"), xa_air_rt_s_bl_bits(c, pol, env, fs), k);
    } else {
      return nullptr;
    }
  } else if ((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
    (((a == int64_t{-1}) && (b == int64_t{1})) || ((a == int64_t{1}) && (b == int64_t{-1})))) {
    return al_list(
      al_sym("-"),
      al_list(al_sym("shl"), xa_air_rt_s_bl_bits(c, (a == int64_t{1}), env, fs), int64_t{1}),
      int64_t{1}
    );
  } else {
    return nullptr;
  }
}

/// Rewrites `(if c (return a))` followed by `(return b)`, for integer literals a/b, into `(return (if c a b))`, which
/// xa-air-rt-s-bl-if can then expand branch-free; other statement lists are returned unchanged.
[[nodiscard]] AlVal xa_air_rt_s_bl_ret_pair(auto xs, auto env) {
  const auto s1 = al_head(xs);
  const auto s2 = al_if(al_is_pair(al_tail(xs)), [&]() { return al_head(al_tail(xs)); }, [&]() { return nullptr; });
  if (al_truthy(xa_air_rt_s_form_p(s1, int64_t{3})) &&
    al_eq(al_head(s1), al_sym("if")) &&
    al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, s1), int64_t{2})) &&
    al_eq(al_head(al_nth(int64_t{2}, s1)), al_sym("return")) &&
    al_truthy(xa_air_rt_s_form_p(s2, int64_t{2})) &&
    al_eq(al_head(s2), al_sym("return")) &&
    al_truthy(xa_air_rt_s_i64_lit_p(al_nth(int64_t{1}, al_nth(int64_t{2}, s1)))) &&
    al_truthy(xa_air_rt_s_i64_lit_p(al_nth(int64_t{1}, s2))) &&
    al_truthy(xa_air_rt_s_bl_cond_p(al_nth(int64_t{1}, s1), env))) {
    return al_cons(al_list(
      al_sym("return"),
      al_list(
        al_sym("if"),
        al_nth(int64_t{1}, s1),
        al_nth(int64_t{1}, al_nth(int64_t{2}, s1)),
        al_nth(int64_t{1}, s2)
      )
    ), al_tail(al_tail(xs)));
  } else {
    return xs;
  }
}

/// True when facts fs prove that eager condition c holds: assuming its negation leaves the facts contradictory.
[[nodiscard]] AlVal xa_air_rt_s_proven_p(auto c, auto env, auto fs) {
  return al_and(
    xa_air_rt_s_bl_cond_p(c, env),
    [&]() -> AlVal {
      return (!(al_truthy(xa_air_rt_s_feasible_p(xa_air_rt_s_cond_facts(c, nullptr, env, fs)))));
    }
  );
}

/// Drops the operands of a top-level `and` that the facts (plus the earlier operands) already prove, keeping at
/// least the last operand; c is unchanged when it is not an `and`. The result evaluates the same under fs.
[[nodiscard]] AlVal xa_air_rt_s_fold_and(auto c, auto env, auto fs) {
  if (al_is_pair(c) &&
    al_eq(al_head(c), al_sym("and")) &&
    al_truthy(xa_air_proper_list_p(c)) &&
    (xa_list_len(c) >= int64_t{3})) {
    const auto kept = xa_air_rt_s_fold_and_loop(al_tail(c), env, fs, nullptr);
    if (al_is_null(kept)) {
      return al_head(al_reverse(al_tail(c)));
    } else if (al_is_null(al_tail(kept))) {
      return al_head(kept);
    } else {
      return al_cons(al_sym("and"), kept);
    }
  } else {
    return c;
  }
}

/// Keeps each operand of xs not proven by fs, threading every operand's facts left to right.
[[nodiscard]] AlVal xa_air_rt_s_fold_and_loop(auto xs, auto env, auto fs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_s_fold_and_loop(
      al_tail(xs),
      env,
      xa_air_rt_s_cond_facts(al_head(xs), true, env, fs),
      al_if(al_truthy(xa_air_rt_s_proven_p(al_head(xs), env, fs)), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// Counts the residual bounds guards (accesses with a mode other than none) in an expanded statement worklist.
[[nodiscard]] AlVal xa_air_rt_s_guard_count(auto stk, auto k) {
  if (al_is_null(stk)) {
    return k;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_rt_s_guard_count(al_tail(stk), k);
  } else {
    const auto f = al_head(stk);
    const auto hd = al_head(f);
    const auto mode = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_in_list_p(
          hd,
          sexp(al_sym("xa-s-byte-at"), al_sym("xa-s-load-u64"), al_sym("xa-s-byte-put"))
        )) &&
        al_is_pair(al_tail(f))) {
        return al_nth(int64_t{1}, f);
      } else if (al_truthy(xa_air_rt_in_list_p(hd, sexp(al_sym("xa-s-load-w"), al_sym("xa-s-put-w")))) &&
        (xa_list_len(f) >= int64_t{4})) {
        return al_nth(int64_t{3}, f);
      } else if (al_truthy(xa_air_rt_in_list_p(
          hd,
          sexp(
            al_sym("xa-s-mmio-load"),
            al_sym("xa-s-mmio-put"),
            al_sym("xa-s-atomic-load"),
            al_sym("xa-s-atomic-store"),
            al_sym("xa-s-atomic-cas"),
            al_sym("xa-s-atomic-xadd")
          )
        )) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_nth(int64_t{1}, f))) {
        return al_tail(al_nth(int64_t{1}, f));
      } else {
        return al_sym("none");
      }
    }();
    return xa_air_rt_s_guard_count(
      al_cons(al_head(f), al_cons(al_tail(f), al_tail(stk))),
      al_if(al_eq(mode, al_sym("none")), [&]() { return k; }, [&]() { return al_fx_add(k, int64_t{1}); })
    );
  }
}

/// True when `sym` is proven equal to any symbol in `xs` under bounds facts `fs`.
// local
[[nodiscard]] AlVal xa_air_rt_s_sym_eq_any_p(auto sym, auto xs, auto fs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_rt_s_sym_eq_p(sym, al_head(xs), fs))) {
    return true;
  } else {
    return xa_air_rt_s_sym_eq_any_p(sym, al_tail(xs), fs);
  }
}

/// True when atom `nm` is already proven to lie in `[0, 2^62 - 1]` under `fs`.
// local
[[nodiscard]] AlVal xa_air_rt_s_len_in_range_p(auto fs, auto nm) {
  return al_and(
    xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), nm, int64_t{0}),
    [&]() -> AlVal {
      return xa_air_rt_s_prove(fs, nm, xa_air_rt_s_zero(), int64_t{4611686018427387903LL});
    }
  );
}

/// Length atoms (xa-s-len-NAME symbols) of the slices loop x mentions whose length fs does not prove in `[0, 2^62 - 1]`.
[[nodiscard]] AlVal xa_air_rt_s_loop_lens(auto syms, auto env, auto fs, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto e = xa_sb_get(al_str(al_head(syms)), env);
    const auto ln = al_if(((!al_is_null(e)) && al_is_pair(al_tail(e))), [&]() { return al_nth(int64_t{1}, al_tail(e)); }, [&]() { return nullptr; });
    return xa_air_rt_s_loop_lens(
      al_tail(syms),
      env,
      fs,
      [&]() -> AlVal {
        if (al_is_null(ln) ||
          al_truthy(xa_air_rt_s_sym_eq_any_p(ln, acc, fs)) ||
          al_truthy(xa_air_rt_s_len_in_range_p(fs, al_str(ln)))) {
          return acc;
        } else {
          return al_cons(ln, acc);
        }
      }()
    );
  }
}

/// Also appends loop-invariant `bound` symbol of `(<=|< (+ i K) bound)` to `lens` when not proven in `[0, 2^62 - 1]`.
// local
[[nodiscard]] AlVal xa_air_rt_s_add_cond_bound(auto c, auto env, auto fs, auto assigned, auto lens) {
  const auto m = xa_air_rt_s_match_add_cmp(c, env, assigned);
  if ((!al_is_null(m)) &&
    al_is_sym(al_nth(int64_t{2}, m)) &&
    (!(al_truthy(xa_air_rt_s_sym_eq_any_p(al_nth(int64_t{2}, m), lens, fs)))) &&
    (!(al_truthy(xa_air_rt_s_len_in_range_p(fs, al_nth(int64_t{3}, m)))))) {
    return al_cons(al_nth(int64_t{2}, m), lens);
  } else {
    return lens;
  }
}

/// Adds `0 <= s <= 2^62 - 1` (`4611686018427387903`) for every symbol in `lens` to `fs`.
[[nodiscard]] AlVal xa_air_rt_s_nonneg_lens(auto lens, auto fs) {
  if (al_is_null(lens)) {
    return fs;
  } else {
    const auto nm = al_str(al_head(lens));
    const auto z = xa_air_rt_s_zero();
    const auto fs1 = xa_air_rt_s_fact_add(fs, z, nm, int64_t{0});
    const auto fs2 = xa_air_rt_s_fact_add(fs1, nm, z, int64_t{4611686018427387903LL});
    return xa_air_rt_s_nonneg_lens(al_tail(lens), fs2);
  }
}

/// Folds a non-empty symbol list into nested routine-DSL bitwise `(or ...)` expressions.
// local
[[nodiscard]] AlVal xa_air_rt_s_or_syms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_rt_s_or_syms(al_tail(xs), al_list(al_sym("or"), acc, al_head(xs)));
  }
}

/// Routine-DSL test that some symbol in `lens` lies outside `[0, 2^62 - 1]` (`(!= (shr (or l1 ...) 62) 0)`).
[[nodiscard]] AlVal xa_air_rt_s_lens_test(auto lens) {
  return al_list(
    al_sym("!="),
    al_list(al_sym("shr"), xa_air_rt_s_or_syms(al_tail(lens), al_head(lens)), int64_t{62}),
    int64_t{0}
  );
}

/// True when `rhs` is `(+ v step)` or `(+ step v)` matching `k` (`k == 0` accepts any literal `1..4096`; `k > 0` requires exact `k`).
// local
[[nodiscard]] AlVal xa_air_rt_s_step_rhs_p(auto v, auto rhs, auto k) {
  return al_and(
    xa_air_rt_s_form_p(rhs, int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(rhs), al_sym("+")),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = [&]() -> AlVal {
              if (al_eq(al_nth(int64_t{1}, rhs), v)) {
                return al_nth(int64_t{2}, rhs);
              } else if (al_eq(al_nth(int64_t{2}, rhs), v)) {
                return al_nth(int64_t{1}, rhs);
              } else {
                return nullptr;
              }
            }();
            return al_and(
              al_is_int(c),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_f64(c)),
                  [&]() -> AlVal {
                    return ((k == int64_t{0}) ? ((c >= int64_t{1}) && (c <= int64_t{4096})) : al_equal(c, k));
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

/// Worklist check: returns `t` when `v` has >= 1 `set!` in `stk` and every `set!` matches `xa-air-rt-s-step-rhs-p` with `k`.
// local
[[nodiscard]] AlVal xa_air_rt_s_step_walk(auto stk, auto v, auto k, auto seen) {
  if (al_is_null(stk)) {
    return seen;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_rt_s_step_walk(al_tail(stk), v, k, seen);
  } else {
    const auto f = al_head(stk);
    if (al_eq(al_head(f), al_sym("set!")) &&
      al_is_pair(al_tail(f)) &&
      al_eq(al_nth(int64_t{1}, f), v)) {
      if (al_truthy(xa_air_rt_s_form_p(f, int64_t{3})) &&
        al_truthy(xa_air_rt_s_step_rhs_p(v, al_nth(int64_t{2}, f), k))) {
        return xa_air_rt_s_step_walk(al_tail(stk), v, k, true);
      } else {
        return nullptr;
      }
    } else if ((al_eq(al_head(f), al_sym("let")) || al_eq(al_head(f), al_sym("let*"))) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xa_air_rt_s_binds_sym_p(al_nth(int64_t{1}, f), v))) {
      return nullptr;
    } else {
      return xa_air_rt_s_step_walk(
        al_cons(al_head(f), al_cons(al_tail(f), al_tail(stk))),
        v,
        k,
        seen
      );
    }
  }
}

/// Collects relevant monotonically-incremented `i64` IVs in `assigned` not yet proven `>= 0` in `fs`.
// local
[[nodiscard]] AlVal xa_air_rt_s_mono_ivs(auto assigned, auto body, auto env, auto fs, auto acc) {
  if (al_is_null(assigned)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(assigned);
    const auto sym = al_sym(nm);
    const auto e = xa_sb_get(nm, env);
    const auto ok = al_and(
      (!al_is_null(e)),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_tail(e), al_sym("i64")),
          [&]() -> AlVal {
            return al_and(
              xa_air_rt_s_rel_p(nm, env),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), nm, int64_t{0})))),
                  [&]() -> AlVal {
                    return xa_air_rt_s_step_walk(body, sym, int64_t{0}, nullptr);
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_rt_s_mono_ivs(
      al_tail(assigned),
      body,
      env,
      fs,
      al_if(al_truthy(ok), [&]() { return al_cons(sym, acc); }, [&]() { return acc; })
    );
  }
}

/// Adds `0 <= v` for each IV symbol in `ivs` to `fs`.
// local
[[nodiscard]] AlVal xa_air_rt_s_nonneg_ivs(auto ivs, auto fs) {
  if (al_is_null(ivs)) {
    return fs;
  } else {
    return xa_air_rt_s_nonneg_ivs(
      al_tail(ivs),
      xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), al_str(al_head(ivs)), int64_t{0})
    );
  }
}

/// Routine-DSL test that some IV in `ivs` is negative (`(< (or v1 ...) 0)`).
// local
[[nodiscard]] AlVal xa_air_rt_s_ivs_test(auto ivs) {
  return al_list(al_sym("<"), xa_air_rt_s_or_syms(al_tail(ivs), al_head(ivs)), int64_t{0});
}

/// True when x is an integer literal or a symbol the loop never assigns (names in assigned).
[[nodiscard]] AlVal xa_air_rt_s_inv_atom_p(auto x, auto assigned) {
  if (al_is_int(x)) {
    return (!al_is_f64(x));
  } else if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    return (!(al_truthy(xa_air_rt_in_list_p(al_str(x), assigned))));
  } else {
    return nullptr;
  }
}

/// True when routine-DSL x is a total i64 ALU operation of two loop-invariant atoms, at least one a symbol. `and`/`or`
/// are never hoisted: in a loop test they may be the boolean short-circuit forms rather than bitwise ops.
[[nodiscard]] AlVal xa_air_rt_s_inv_p(auto x, auto assigned) {
  return al_and(
    xa_air_rt_s_form_p(x, int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        xa_air_rt_in_list_p(
          al_head(x),
          sexp(
            al_sym("+"),
            al_sym("-"),
            al_sym("*"),
            al_sym("shl"),
            al_sym("shr"),
            al_sym("sar"),
            al_sym("xor")
          )
        ),
        [&]() -> AlVal {
          return al_and(
            xa_air_rt_s_inv_atom_p(al_nth(int64_t{1}, x), assigned),
            [&]() -> AlVal {
              return al_and(
                xa_air_rt_s_inv_atom_p(al_nth(int64_t{2}, x), assigned),
                [&]() -> AlVal {
                  return (!(al_is_int(al_nth(int64_t{1}, x)) && al_is_int(al_nth(int64_t{2}, x))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Replaces each loop-invariant term (xa-air-rt-s-inv-p) of routine-DSL form x by a fresh local named pfx + K;
/// st is (next-K . reversed let bindings). Returns (x' . st').
[[nodiscard]] AlVal xa_air_rt_s_inv_term(auto x, auto assigned, auto pfx, auto st) {
  if (al_truthy(xa_air_rt_s_inv_p(x, assigned))) {
    const auto nm = al_sym(al_cat(pfx, al_str(al_head(st))));
    return al_cons(nm, al_cons(al_fx_add(al_head(st), int64_t{1}), al_cons(al_list(nm, al_sym("i64"), x), al_tail(st))));
  } else if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
    const auto r = xa_air_rt_s_inv_args(al_tail(x), assigned, pfx, st, nullptr);
    return al_cons(al_cons(al_head(x), al_head(r)), al_tail(r));
  } else {
    return al_cons(x, st);
  }
}

/// Applies xa-air-rt-s-inv-term to each operand of a routine-DSL form.
[[nodiscard]] AlVal xa_air_rt_s_inv_args(auto xs, auto assigned, auto pfx, auto st, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto r = xa_air_rt_s_inv_term(al_head(xs), assigned, pfx, st);
    return xa_air_rt_s_inv_args(al_tail(xs), assigned, pfx, al_tail(r), al_cons(al_head(r), acc));
  }
}

/// Inverts an expanded `(while c body...)` to bottom-tested form when `fs` proves eager condition `src-c` holds on
/// entry and `body` contains no `continue`, eliminating the initial jump and redundant entry test.
// local
[[nodiscard]] AlVal xa_air_rt_s_invert_proven(auto stmt, auto src_c, auto env, auto fs) {
  if (al_is_pair(stmt) &&
    al_eq(al_head(stmt), al_sym("while")) &&
    (!(al_equal(al_nth(int64_t{1}, stmt), sexp(al_sym("=="), int64_t{1}, int64_t{1})))) &&
    al_truthy(xa_air_rt_s_feasible_p(fs)) &&
    al_truthy(xa_air_rt_s_proven_p(src_c, env, fs)) &&
    (!al_truthy(xa_air_rt_s_has_continue_p(al_tail(al_tail(stmt)))))) {
    return al_cons(al_sym("while"), al_cons(sexp(al_sym("=="), int64_t{1}, int64_t{1}), al_append(al_tail(al_tail(stmt)), al_list(
      al_list(
        al_sym("if"),
        al_list(al_sym("not"), al_nth(int64_t{1}, stmt)),
        sexp(al_sym("break"))
      )
    ))));
  } else {
    return stmt;
  }
}

/// Hoists the loop-invariant total ALU terms of an expanded `(while c body...)` test into a `let` around the loop, so
/// they are computed once (operands never change in the loop and the operations cannot trap). The locals are named
/// xa-s-inv-<loop depth>-<k>, so a nested loop's hoisted names never shadow an enclosing loop's.
[[nodiscard]] AlVal xa_air_rt_s_hoist_while(auto stmt, auto assigned, auto depth) {
  const auto r = xa_air_rt_s_inv_term(
    al_nth(int64_t{1}, stmt),
    assigned,
    al_cat("xa-s-inv-", al_str(depth), "-"),
    al_cons(int64_t{0}, nullptr)
  );
  if (al_is_null(al_tail(al_tail(r)))) {
    return stmt;
  } else {
    return al_list(
      al_sym("let"),
      al_reverse(al_tail(al_tail(r))),
      al_cons(al_sym("while"), al_cons(al_head(r), al_tail(al_tail(stmt))))
    );
  }
}

/// Hoists invariant loop test terms and inverts the loop to bottom-tested form when entry facts prove `src-c`.
// local
[[nodiscard]] AlVal xa_air_rt_s_hoist_and_invert(auto stmt, auto src_c, auto env, auto fs, auto assigned, auto depth) {
  const auto r = xa_air_rt_s_inv_term(
    al_nth(int64_t{1}, stmt),
    assigned,
    al_cat("xa-s-inv-", al_str(depth), "-"),
    al_cons(int64_t{0}, nullptr)
  );
  const auto w1 = xa_air_rt_s_invert_proven(
    al_cons(al_sym("while"), al_cons(al_head(r), al_tail(al_tail(stmt)))),
    src_c,
    env,
    fs
  );
  if (al_is_null(al_tail(al_tail(r)))) {
    return w1;
  } else {
    return al_list(al_sym("let"), al_reverse(al_tail(al_tail(r))), w1);
  }
}

/// Splits non-empty list `xs` into `(prefix . last)` (tail-recursive for Stage-0).
[[nodiscard]] AlVal xa_air_rt_s_split_last(auto xs, auto acc) {
  if (al_is_null(al_tail(xs))) {
    return al_cons(al_reverse(acc), al_head(xs));
  } else {
    return xa_air_rt_s_split_last(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// True when any binding in `bs` declares symbol `v` or names `v` as its type.
// local
[[nodiscard]] AlVal xa_air_rt_s_binds_sym_p(auto bs, auto v) {
  if (!al_is_pair(bs)) {
    return nullptr;
  } else if (al_is_pair(al_head(bs)) &&
    (al_eq(al_head(al_head(bs)), v) ||
      (al_is_pair(al_tail(al_head(bs))) && al_eq(al_nth(int64_t{1}, al_head(bs)), v)))) {
    return true;
  } else {
    return xa_air_rt_s_binds_sym_p(al_tail(bs), v);
  }
}

/// Checks that worklist `wl` has <= `lim` nodes and no disallowed ops (mutating/shadowing `v`, loops, exits, calls,
/// MMIO, quoted data, or `v` appearing in a non-expression struct/field/slice name slot).
// local
[[nodiscard]] AlVal xa_air_rt_s_unroll_body_ok_p(auto wl, auto v, int64_t lim) {
  if (lim < int64_t{0}) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return true;
  } else {
    const auto f = al_head(wl);
    if (al_is_null(f)) {
      return xa_air_rt_s_unroll_body_ok_p(al_tail(wl), v, lim);
    } else if (!al_is_pair(f)) {
      return xa_air_rt_s_unroll_body_ok_p(al_tail(wl), v, al_fx_sub(lim, int64_t{1}));
    } else {
      const auto hd = al_head(f);
      if (al_eq(hd, v)) {
        return nullptr;
      } else if (al_truthy(xa_air_rt_in_list_p(
        hd,
        sexp(
          al_sym("while"),
          al_sym("break"),
          al_sym("continue"),
          al_sym("return"),
          al_sym("call-leaf"),
          al_sym("quote"),
          al_sym("quasiquote"),
          al_sym("let-mv"),
          al_sym("mmio-load-u8"),
          al_sym("mmio-load-u16"),
          al_sym("mmio-load-u32"),
          al_sym("mmio-load-u64"),
          al_sym("mmio-put-u8!"),
          al_sym("mmio-put-u16!"),
          al_sym("mmio-put-u32!"),
          al_sym("mmio-put-u64!"),
          al_sym("fence-acq"),
          al_sym("fence-rel"),
          al_sym("fence-seq"),
          al_sym("x64-in8"),
          al_sym("x64-in16"),
          al_sym("x64-in32"),
          al_sym("x64-out8!"),
          al_sym("x64-out16!"),
          al_sym("x64-out32!"),
          al_sym("x64-rdmsr"),
          al_sym("x64-wrmsr!"),
          al_sym("x64-cpuid"),
          al_sym("x64-rdtsc"),
          al_sym("x64-rdrand"),
          al_sym("x64-rdseed"),
          al_sym("x64-hlt"),
          al_sym("a64-mrs"),
          al_sym("a64-msr!"),
          al_sym("a64-rndr"),
          al_sym("a64-rndrrs"),
          al_sym("a64-hvc0"),
          al_sym("a64-smc0"),
          al_sym("a64-wfi"),
          al_sym("a64-dc-cvac"),
          al_sym("a64-dc-civac"),
          al_sym("a64-dc-ivac"),
          al_sym("a64-ic-ivau"),
          al_sym("a64-dsb-sy"),
          al_sym("a64-dsb-ish"),
          al_sym("a64-dsb-ishst"),
          al_sym("a64-isb")
        )
      ))) {
        return nullptr;
      } else if (al_eq(hd, al_sym("set!")) && al_is_pair(al_tail(f)) && al_eq(al_nth(int64_t{1}, f), v)) {
        return nullptr;
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xa_air_rt_s_binds_sym_p(al_nth(int64_t{1}, f), v))) {
        return nullptr;
      } else if ((al_eq(hd, al_sym("field-get")) || al_eq(hd, al_sym("field-put!"))) &&
        (xa_list_len(f) >= int64_t{4}) &&
        (al_eq(al_nth(int64_t{1}, f), v) ||
          al_eq(al_nth(int64_t{2}, f), v) ||
          al_eq(al_nth(int64_t{3}, f), v))) {
        return nullptr;
      } else if (al_truthy(xa_air_rt_in_list_p(
          hd,
          sexp(
            al_sym("sizeof"),
            al_sym("offsetof"),
            al_sym("len"),
            al_sym("at"),
            al_sym("at-unchecked"),
            al_sym("load-u16"),
            al_sym("load-u32"),
            al_sym("load-u64"),
            al_sym("put!"),
            al_sym("put-u16!"),
            al_sym("put-u32!"),
            al_sym("put-u64!"),
            al_sym("atomic-load-acq-u64"),
            al_sym("atomic-store-rel-u64!"),
            al_sym("atomic-xadd-u64!"),
            al_sym("atomic-cas-u64!")
          )
        )) &&
        al_is_pair(al_tail(f)) &&
        al_eq(al_nth(int64_t{1}, f), v)) {
        return nullptr;
      } else if (al_is_pair(hd)) {
        return xa_air_rt_s_unroll_body_ok_p(
          al_cons(hd, xa_append_fast(al_tail(f), al_tail(wl))),
          v,
          al_fx_sub(lim, int64_t{1})
        );
      } else {
        return xa_air_rt_s_unroll_body_ok_p(
          xa_append_fast(al_tail(f), al_tail(wl)),
          v,
          al_fx_sub(lim, int64_t{1})
        );
      }
    }
  }
}

/// Number of leading non-expression list items (operator + non-expr name/binder slots) preserved verbatim by `subst`.
// local
[[nodiscard]] AlVal xa_air_rt_s_subst_keep_n(auto hd) {
  if (al_eq(hd, al_sym("field-get")) || al_eq(hd, al_sym("field-put!"))) {
    return int64_t{4};
  } else if (al_eq(hd, al_sym("set!"))) {
    return int64_t{2};
  } else if (al_truthy(xa_air_rt_in_list_p(
    hd,
    sexp(
      al_sym("len"),
      al_sym("at"),
      al_sym("at-unchecked"),
      al_sym("load-u16"),
      al_sym("load-u32"),
      al_sym("load-u64"),
      al_sym("put!"),
      al_sym("put-u16!"),
      al_sym("put-u32!"),
      al_sym("put-u64!"),
      al_sym("atomic-load-acq-u64"),
      al_sym("atomic-store-rel-u64!"),
      al_sym("atomic-xadd-u64!"),
      al_sym("atomic-cas-u64!")
    )
  ))) {
    return int64_t{2};
  } else {
    return int64_t{1};
  }
}

/// Pushes `('lit . elem)` for the first `keep` items of `xs` and `('down . elem)` for the remaining expression items.
// local
[[nodiscard]] AlVal xa_air_rt_s_push_form(auto xs, int64_t keep, auto rest) {
  return xa_obj_wasm_bs(al_reverse(xa_air_rt_s_tag_form(xs, keep, nullptr)), rest);
}

/// Tags the first `keep` elements of `xs` as `'lit` (non-expression positions) and the rest as `'down` (expressions).
// local
[[nodiscard]] AlVal xa_air_rt_s_tag_form(auto xs, int64_t keep, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_s_tag_form(
      al_tail(xs),
      al_fx_sub(keep, int64_t{1}),
      al_cons(al_cons(((keep > int64_t{0}) ? al_sym("lit") : al_sym("down")), al_head(xs)), acc)
    );
  }
}

/// Pushes `let`/`let*` bindings `(name [ty] init)` so `name`/`ty` stay `'lit` and `init` substitutes as `'down`.
// local
[[nodiscard]] AlVal xa_air_rt_s_push_binds(auto binds, auto rest) {
  return xa_air_rt_s_push_binds_rev(
    al_reverse(binds),
    al_cons(al_cons(al_sym("up"), xa_list_len(binds)), rest)
  );
}

/// Reversed helper for `xa-air-rt-s-push-binds`.
// local
[[nodiscard]] AlVal xa_air_rt_s_push_binds_rev(auto rbs, auto rest) {
  if (al_is_null(rbs)) {
    return rest;
  } else {
    const auto b = al_head(rbs);
    return xa_air_rt_s_push_binds_rev(
      al_tail(rbs),
      [&]() -> AlVal {
        if (al_is_pair(b) && al_is_pair(al_tail(b))) {
          const auto n = xa_list_len(b);
          return xa_air_rt_s_push_form(
            b,
            ((n >= int64_t{3}) ? int64_t{2} : int64_t{1}),
            al_cons(al_cons(al_sym("up"), n), rest)
          );
        } else {
          return al_cons(al_cons(al_sym("lit"), b), rest);
        }
      }()
    );
  }
}

/// Expression-position-only substitution of `v -> k` inside a statement list (skips quotes, binders, and name slots).
// local
[[nodiscard]] AlVal xa_air_rt_s_subst_sym_stk(auto stmts, auto v, auto k) {
  const auto w0 = xa_obj_wasm_bs(
    al_reverse(xa_air_rt_s_tag_form(stmts, int64_t{0}, nullptr)),
    al_list(al_cons(al_sym("up"), xa_list_len(stmts)))
  );
  return xa_air_rt_s_subst_stk_loop(w0, nullptr, v, k);
}

/// Stack machine for `xa-air-rt-s-subst-sym-stk`: `work` entries are `('down . node)`, `('lit . node)`, or `('up . n)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_subst_stk_loop(auto work, auto vals, auto v, auto k) {
  if (al_is_null(work)) {
    return al_head(vals);
  } else {
    const auto item = al_head(work);
    const auto rest = al_tail(work);
    if (al_eq(al_head(item), al_sym("up"))) {
      const auto r = xa_air_rt_s_pop_n(vals, al_tail(item), nullptr);
      return xa_air_rt_s_subst_stk_loop(rest, al_cons(al_head(r), al_tail(r)), v, k);
    } else if (al_eq(al_head(item), al_sym("lit"))) {
      return xa_air_rt_s_subst_stk_loop(rest, al_cons(al_tail(item), vals), v, k);
    } else {
      const auto nd = al_tail(item);
      if (al_eq(nd, v)) {
        return xa_air_rt_s_subst_stk_loop(rest, al_cons(k, vals), v, k);
      } else if (!al_is_pair(nd)) {
        return xa_air_rt_s_subst_stk_loop(rest, al_cons(nd, vals), v, k);
      } else if (al_truthy(xa_air_rt_in_list_p(
        al_head(nd),
        sexp(al_sym("quote"), al_sym("quasiquote"), al_sym("sizeof"), al_sym("offsetof"))
      ))) {
        return xa_air_rt_s_subst_stk_loop(rest, al_cons(nd, vals), v, k);
      } else if ((al_eq(al_head(nd), al_sym("let")) || al_eq(al_head(nd), al_sym("let*"))) &&
        al_is_pair(al_tail(nd)) &&
        al_is_pair(al_nth(int64_t{1}, nd))) {
        const auto w_body = xa_air_rt_s_push_form(
          al_tail(al_tail(nd)),
          int64_t{0},
          al_cons(al_cons(al_sym("up"), xa_list_len(nd)), rest)
        );
        const auto w_bnd = xa_air_rt_s_push_binds(al_nth(int64_t{1}, nd), w_body);
        return xa_air_rt_s_subst_stk_loop(
          al_cons(al_cons(al_sym("lit"), al_head(nd)), w_bnd),
          vals,
          v,
          k
        );
      } else {
        const auto w1 = xa_air_rt_s_push_form(
          nd,
          xa_air_rt_s_subst_keep_n(al_head(nd)),
          al_cons(al_cons(al_sym("up"), xa_list_len(nd)), rest)
        );
        return xa_air_rt_s_subst_stk_loop(w1, vals, v, k);
      }
    }
  }
}

/// Pops `n` values from `vals` into a list in order, returning `(list . remaining-vals)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_pop_n(auto vals, int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vals);
  } else {
    return xa_air_rt_s_pop_n(al_tail(vals), al_fx_sub(n, int64_t{1}), al_cons(al_head(vals), acc));
  }
}

/// Computes `f^n(u)` over GF(2) where `f(x) = (x >> 1) ^ (if (x & 1) == 1 then c else 0)` for non-negative `u, c`.
// local
[[nodiscard]] AlVal xa_air_rt_s_gf2_pow(auto u, auto c, int64_t n) {
  if (n <= int64_t{0}) {
    return u;
  } else {
    const auto odd = (al_mod(u, int64_t{2}) == int64_t{1});
    const auto h = al_div(u, int64_t{2});
    return xa_air_rt_s_gf2_pow(
      al_if(al_truthy(odd), [&]() { return (h ^ c); }, [&]() { return h; }),
      c,
      al_fx_sub(n, int64_t{1})
    );
  }
}

/// Builds the list of bit-masked GF(2) terms `(bit-and (sar (shl acc (63 - b)) 63) f^n(2^b))` for `b = 0..n-1`.
// local
[[nodiscard]] AlVal xa_air_rt_s_gf2_terms(auto acc, auto c, int64_t b, int64_t n, auto out) {
  if (b >= n) {
    return al_reverse(out);
  } else {
    const auto mb = xa_air_rt_s_gf2_pow(xa_air_h2l_pow2_val_loop(b, int64_t{1}), c, n);
    const auto term = [&]() -> AlVal {
      if (mb == int64_t{0}) {
        return nullptr;
      } else {
        return al_list(
          al_sym("bit-and"),
          al_list(
            al_sym("sar"),
            al_list(al_sym("shl"), acc, al_fx_sub(int64_t{63}, b)),
            int64_t{63}
          ),
          mb
        );
      }
    }();
    return xa_air_rt_s_gf2_terms(
      acc,
      c,
      al_fx_add(b, int64_t{1}),
      n,
      al_if(al_list_empty(term), [&]() { return out; }, [&]() { return al_cons(term, out); })
    );
  }
}

/// Folds expression list `xs` into a left-associative `bit-xor` chain onto `acc`.
// local
[[nodiscard]] AlVal xa_air_rt_s_xor_chain(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_rt_s_xor_chain(al_tail(xs), al_list(al_sym("bit-xor"), acc, al_head(xs)));
  }
}

/// Splits `xs` into alternating even/odd lists `(evens . odds)` for low-register 2-accumulator XOR reduction.
// local
[[nodiscard]] AlVal xa_air_rt_s_split_eo(auto xs, auto ev, auto od) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(ev), al_reverse(od));
  } else if (al_is_null(al_tail(xs))) {
    return al_cons(al_reverse(al_cons(al_head(xs), ev)), al_reverse(od));
  } else {
    return xa_air_rt_s_split_eo(
      al_tail(al_tail(xs)),
      al_cons(al_head(xs), ev),
      al_cons(al_nth(int64_t{1}, xs), od)
    );
  }
}

/// Reduces `xs` into a 2-accumulator `bit-xor` tree (halves serial depth while keeping at most 2 live temps).
// local
[[nodiscard]] AlVal xa_air_rt_s_xor_tree(auto xs) {
  const auto sp = xa_air_rt_s_split_eo(xs, nullptr, nullptr);
  const auto ev = al_head(sp);
  const auto od = al_tail(sp);
  if (al_is_null(od)) {
    return xa_air_rt_s_xor_chain(al_tail(ev), al_head(ev));
  } else {
    return al_list(
      al_sym("bit-xor"),
      xa_air_rt_s_xor_chain(al_tail(ev), al_head(ev)),
      xa_air_rt_s_xor_chain(al_tail(od), al_head(od))
    );
  }
}

/// True when `e` matches `(- 0 (bit-and acc 1))` or `(- 0 (bit-and 1 acc))`.
// local
[[nodiscard]] AlVal xa_air_rt_s_bit0_mask_p(auto e, auto acc) {
  return al_and(
    xa_air_rt_s_form_p(e, int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(e), al_sym("-")),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, e), int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                xa_air_rt_s_form_p(al_nth(int64_t{2}, e), int64_t{3}),
                [&]() -> AlVal {
                  return (al_eq(al_head(al_nth(int64_t{2}, e)), al_sym("bit-and")) &&
                    ((al_eq(al_nth(int64_t{1}, al_nth(int64_t{2}, e)), acc) &&
                        al_equal(al_nth(int64_t{2}, al_nth(int64_t{2}, e)), int64_t{1})) ||
                      (al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, e)), int64_t{1}) &&
                        al_eq(al_nth(int64_t{2}, al_nth(int64_t{2}, e)), acc))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Matches `(bit-and C (- 0 (bit-and acc 1)))` (either operand order) for non-negative constant `C < 2^60`; returns `C` or `nil`.
// local
[[nodiscard]] AlVal xa_air_rt_s_lfsr_poly(auto e, auto acc) {
  if (!(al_truthy(xa_air_rt_s_form_p(e, int64_t{3})) && al_eq(al_head(e), al_sym("bit-and")))) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{1}, e);
    const auto b = al_nth(int64_t{2}, e);
    if (al_is_int(a) &&
      (!al_is_f64(a)) &&
      (a >= int64_t{1}) &&
      (a <= int64_t{1152921504606846975LL}) &&
      al_truthy(xa_air_rt_s_bit0_mask_p(b, acc))) {
      return a;
    } else if (al_is_int(b) &&
      (!al_is_f64(b)) &&
      (b >= int64_t{1}) &&
      (b <= int64_t{1152921504606846975LL}) &&
      al_truthy(xa_air_rt_s_bit0_mask_p(a, acc))) {
      return b;
    } else {
      return nullptr;
    }
  }
}

/// Matches a 1-bit shift-xor LFSR/CRC step `(set! acc (bit-xor (shr acc 1) (bit-and C (- 0 (bit-and acc 1)))))`
/// (either `bit-xor` operand order) where `acc != v` and `1 <= C < 2^60`; returns `(acc . C)` or `nil`.
// local
[[nodiscard]] AlVal xa_air_rt_s_match_lfsr(auto prefix, auto v) {
  if (al_is_null(prefix) || (!al_is_null(al_tail(prefix)))) {
    return nullptr;
  } else {
    const auto s = al_head(prefix);
    if (!(al_truthy(xa_air_rt_s_form_p(s, int64_t{3})) &&
      al_eq(al_head(s), al_sym("set!")) &&
      al_is_sym(al_nth(int64_t{1}, s)) &&
      (!(al_eq(al_nth(int64_t{1}, s), v))) &&
      al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, s), int64_t{3})) &&
      al_eq(al_head(al_nth(int64_t{2}, s)), al_sym("bit-xor")))) {
      return nullptr;
    } else {
      const auto acc = al_nth(int64_t{1}, s);
      const auto x = al_nth(int64_t{2}, s);
      const auto a = al_nth(int64_t{1}, x);
      const auto b = al_nth(int64_t{2}, x);
      const auto sa = al_and(
        xa_air_rt_s_form_p(a, int64_t{3}),
        [&]() -> AlVal {
          return (al_eq(al_head(a), al_sym("shr")) &&
            al_eq(al_nth(int64_t{1}, a), acc) &&
            al_equal(al_nth(int64_t{2}, a), int64_t{1}));
        }
      );
      const auto sb = al_and(
        xa_air_rt_s_form_p(b, int64_t{3}),
        [&]() -> AlVal {
          return (al_eq(al_head(b), al_sym("shr")) &&
            al_eq(al_nth(int64_t{1}, b), acc) &&
            al_equal(al_nth(int64_t{2}, b), int64_t{1}));
        }
      );
      const auto poly = [&]() -> AlVal {
        if (al_truthy(sa)) {
          return xa_air_rt_s_lfsr_poly(b, acc);
        } else if (al_truthy(sb)) {
          return xa_air_rt_s_lfsr_poly(a, acc);
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(poly)) {
        return nullptr;
      } else {
        return al_cons(acc, poly);
      }
    }
  }
}

/// Builds a single parallel GF(2) `n`-bit (`2 <= n <= 8`) linear-composed LFSR/CRC step followed by `(set! v endv)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_lfsr_unroll(auto acc, auto c, int64_t ntrips, auto v, auto endv) {
  const auto terms = al_cons(al_list(al_sym("shr"), acc, ntrips), xa_air_rt_s_gf2_terms(acc, c, int64_t{0}, ntrips, nullptr));
  const auto step = al_list(al_sym("set!"), acc, xa_air_rt_s_xor_tree(terms));
  return al_list(step, al_list(al_sym("set!"), v, endv));
}

/// Builds the `N`-iteration unrolled statement list for `v = lo, lo+step, ..., lo+(n-1)*step` followed by `(set! v end)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_unroll_build(auto prefix, auto v, int64_t cur, int64_t step, int64_t rem, auto acc) {
  if (rem <= int64_t{0}) {
    return xa_append_fast(al_reverse(acc), al_list(al_list(al_sym("set!"), v, cur)));
  } else {
    return xa_air_rt_s_unroll_build(
      prefix,
      v,
      (cur + step),
      step,
      al_fx_sub(rem, int64_t{1}),
      xa_rev_prepend(xa_air_rt_s_subst_sym_stk(prefix, v, cur), acc)
    );
  }
}

/// Fully unrolls a tiny constant-trip-count (2..8 iters) `(while (<|<= v HI) prefix... (set! v (+ v STEP)))`
/// when `fs` proves `v == LO` on entry and `prefix` is small, `v`/`HI` are unmutated, and `prefix` is exit/call/MMIO-free.
// local
[[nodiscard]] AlVal xa_air_rt_s_try_unroll_const(auto x, auto env, auto fs, auto brk) {
  const auto c = al_nth(int64_t{1}, x);
  const auto body = al_tail(al_tail(x));
  if (!(al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    (al_eq(al_head(c), al_sym("<")) || al_eq(al_head(c), al_sym("<="))) &&
    al_is_sym(al_nth(int64_t{1}, c)) &&
    al_eq(xa_air_rt_s_binding(al_nth(int64_t{1}, c), env), al_sym("i64")) &&
    al_is_pair(body) &&
    al_is_pair(al_tail(body)) &&
    al_truthy(xa_air_rt_s_feasible_p(fs)))) {
    return nullptr;
  } else {
    const auto v = al_nth(int64_t{1}, c);
    const auto vn = al_str(v);
    const auto z = xa_air_rt_s_zero();
    const auto hi = al_if((al_is_int(al_nth(int64_t{2}, c)) && (!(al_is_f64(al_nth(int64_t{2}, c))))), [&]() { return al_nth(int64_t{2}, c); }, [&]() { return xa_air_rt_s_const_form(al_nth(int64_t{2}, c), env); });
    const auto hi_v = xa_air_rt_s_bound(fs, vn, z);
    const auto lo_neg = xa_air_rt_s_bound(fs, z, vn);
    const auto lo = al_if(((!al_is_null(hi_v)) && (!al_is_null(lo_neg)) && (hi_v == (int64_t{0} - lo_neg))), [&]() { return hi_v; }, [&]() { return nullptr; });
    const auto sp = xa_air_rt_s_split_last(body, nullptr);
    const auto prefix = al_head(sp);
    const auto last = al_tail(sp);
    const auto step = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(last, int64_t{3})) &&
        al_eq(al_head(last), al_sym("set!")) &&
        al_eq(al_nth(int64_t{1}, last), v) &&
        al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, last), int64_t{3})) &&
        al_eq(al_head(al_nth(int64_t{2}, last)), al_sym("+")) &&
        al_eq(al_nth(int64_t{1}, al_nth(int64_t{2}, last)), v) &&
        al_is_int(al_nth(int64_t{2}, al_nth(int64_t{2}, last))) &&
        (!(al_is_f64(al_nth(int64_t{2}, al_nth(int64_t{2}, last)))))) {
        return al_nth(int64_t{2}, al_nth(int64_t{2}, last));
      } else {
        return nullptr;
      }
    }();
    if (!((!al_is_null(lo)) &&
      (!al_is_null(hi)) &&
      (!al_is_null(step)) &&
      (step >= int64_t{1}) &&
      (step <= int64_t{4096}))) {
      return nullptr;
    } else {
      const auto inc_p = al_eq(al_head(c), al_sym("<="));
      const auto lim = al_if(al_truthy(inc_p), [&]() { return hi; }, [&]() { return (hi - int64_t{1}); });
      const auto ntrips = al_if((lo > lim), [&]() { return int64_t{0}; }, [&]() { return (al_div((lim - lo), step) + int64_t{1}); });
      const auto endv = (lo + (ntrips * step));
      const auto p_asgn = xa_air_rt_s_assigned(prefix, nullptr);
      if ((ntrips >= int64_t{2}) &&
        (ntrips <= int64_t{8}) &&
        (endv <= int64_t{2147483647}) &&
        (endv >= int64_t{-2147483648}) &&
        (!(al_truthy(xa_air_rt_in_list_p(vn, p_asgn)))) &&
        (!(al_truthy(xa_air_rt_s_mentions_p(
          al_list(al_nth(int64_t{2}, c)),
          xa_air_rt_s_assigned(body, nullptr)
        )))) &&
        al_truthy(xa_air_rt_s_unroll_body_ok_p(prefix, v, int64_t{80}))) {
        const auto lfsr = xa_air_rt_s_match_lfsr(prefix, v);
        const auto unrolled = al_if(al_is_null(lfsr), [&]() { return xa_air_rt_s_unroll_build(prefix, v, lo, step, ntrips, nullptr); }, [&]() { return xa_air_rt_s_lfsr_unroll(al_head(lfsr), al_tail(lfsr), ntrips, v, endv); });
        const auto r = xa_air_rt_s_stmts(unrolled, env, fs, brk, nullptr, nullptr);
        return al_list(
          al_cons(al_sym("progn"), al_nth(int64_t{0}, r)),
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_nth(int64_t{3}, r)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// True when expression worklist `stk` strictly evaluates a checked slice access at index `iv` with span >= `min-w`
/// (never descending into short-circuit/conditional `if`/`and`/`or` subexpressions).
// local
[[nodiscard]] AlVal xa_air_rt_s_expr_strict_hit_p(auto stk, auto iv, auto min_w, auto env) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rest = al_tail(stk);
    const auto sp = xa_air_rt_s_read_span(e, env);
    if ((!al_is_null(sp)) &&
      al_eq(al_nth(int64_t{1}, sp), iv) &&
      (al_nth(int64_t{2}, sp) >= min_w)) {
      return true;
    } else if (!al_is_null(sp)) {
      return xa_air_rt_s_expr_strict_hit_p(al_cons(al_nth(int64_t{1}, sp), rest), iv, min_w, env);
    } else if (al_is_pair(e) && al_truthy(xa_air_proper_list_p(e))) {
      const auto op = al_head(e);
      const auto n = xa_list_len(e);
      if ((n == int64_t{2}) && al_truthy(xa_air_rt_s_unop_p(op))) {
        return xa_air_rt_s_expr_strict_hit_p(al_cons(al_nth(int64_t{1}, e), rest), iv, min_w, env);
      } else if ((n == int64_t{3}) &&
        (al_truthy(xa_air_rt_s_binop_p(op)) || al_truthy(xa_air_rt_s_shift_p(op)))) {
        return xa_air_rt_s_expr_strict_hit_p(
          al_cons(al_nth(int64_t{1}, e), al_cons(al_nth(int64_t{2}, e), rest)),
          iv,
          min_w,
          env
        );
      } else {
        return xa_air_rt_s_expr_strict_hit_p(rest, iv, min_w, env);
      }
    } else {
      return xa_air_rt_s_expr_strict_hit_p(rest, iv, min_w, env);
    }
  }
}

/// True when expression worklist `wl` has <= `lim` nodes and uses ONLY the strict positive allowlist of pure
/// side-effect-free Typed Alien-S operators (no calls, writes, MMIO, atomics, fences, or ISA intrinsics).
// local
[[nodiscard]] AlVal xa_air_rt_s_ro_small_p(auto wl, int64_t lim) {
  if (lim < int64_t{0}) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return true;
  } else if (!al_is_pair(al_head(wl))) {
    return xa_air_rt_s_ro_small_p(al_tail(wl), al_fx_sub(lim, int64_t{1}));
  } else {
    const auto hd = al_head(al_head(wl));
    if (al_is_sym(hd) &&
      al_truthy(xa_air_rt_in_list_p(
        hd,
        sexp(
          al_sym("+"),
          al_sym("-"),
          al_sym("*"),
          al_sym("umulh"),
          al_sym("mulh"),
          al_sym("bit-and"),
          al_sym("bit-or"),
          al_sym("bit-xor"),
          al_sym("shl"),
          al_sym("shr"),
          al_sym("sar"),
          al_sym("ctz"),
          al_sym("clz"),
          al_sym("popcnt"),
          al_sym("popcnt-swar"),
          al_sym("bswap64"),
          al_sym("neg"),
          al_sym("bit-not"),
          al_sym("="),
          al_sym("!="),
          al_sym("<"),
          al_sym("<="),
          al_sym(">"),
          al_sym(">="),
          al_sym("u<"),
          al_sym("u<="),
          al_sym("u>"),
          al_sym("u>="),
          al_sym("and"),
          al_sym("or"),
          al_sym("not"),
          al_sym("if"),
          al_sym("len"),
          al_sym("at"),
          al_sym("at-unchecked"),
          al_sym("load-u16"),
          al_sym("load-u32"),
          al_sym("load-u64"),
          al_sym("field-get"),
          al_sym("sizeof"),
          al_sym("offsetof")
        )
      ))) {
      return xa_air_rt_s_ro_small_p(
        xa_append_fast(al_tail(al_head(wl)), al_tail(wl)),
        al_fx_sub(lim, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// True when every `(name ty init)` binding in `bs` does not shadow `iv` and has a pure `init` within `lim` nodes.
// local
[[nodiscard]] AlVal xa_air_rt_s_ro_binds_p(auto bs, auto iv, int64_t lim) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_pair(bs) &&
    al_truthy(xa_air_rt_s_form_p(al_head(bs), int64_t{3})) &&
    al_is_sym(al_head(al_head(bs))) &&
    (!(al_eq(al_head(al_head(bs)), iv))) &&
    al_truthy(xa_air_rt_s_ro_small_p(al_list(al_nth(int64_t{2}, al_head(bs))), lim))) {
    return xa_air_rt_s_ro_binds_p(al_tail(bs), iv, lim);
  } else {
    return nullptr;
  }
}

/// Checks `let`/`let*` binding initializers strictly for a checked access at `iv` (`span >= min-w`), stopping
/// immediately if any initializer is not strictly pure or shadows `iv`. Returns `'hit`, `'stop`, or `'cont`.
// local
[[nodiscard]] AlVal xa_air_rt_s_binds_strict_hit(auto bs, auto iv, auto min_w, auto env) {
  if (!al_is_pair(bs)) {
    return al_sym("cont");
  } else if (al_truthy(xa_air_rt_s_form_p(al_head(bs), int64_t{3})) && al_is_sym(al_head(al_head(bs)))) {
    const auto init = al_nth(int64_t{2}, al_head(bs));
    if (!(al_truthy(xa_air_rt_s_ro_small_p(al_list(init), int64_t{64})))) {
      return al_sym("stop");
    } else if (al_truthy(xa_air_rt_s_expr_strict_hit_p(al_list(init), iv, min_w, env))) {
      return al_sym("hit");
    } else if (al_eq(al_head(al_head(bs)), iv)) {
      return al_sym("stop");
    } else {
      return xa_air_rt_s_binds_strict_hit(al_tail(bs), iv, min_w, env);
    }
  } else {
    return al_sym("stop");
  }
}

/// True when statement list `xs` unconditionally evaluates a checked slice access at `iv` (`span >= min-w`)
/// before any observable side effect (writes, calls, MMIO, atomics, ISA), control-flow branch/exit, or `iv` mutation.
// local
[[nodiscard]] AlVal xa_air_rt_s_strict_access_p(auto xs, auto iv, auto min_w, auto env) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto s = al_head(xs);
    if (!(al_is_pair(s) && al_truthy(xa_air_proper_list_p(s)))) {
      return nullptr;
    } else {
      const auto op = al_head(s);
      const auto n = xa_list_len(s);
      if ((al_eq(op, al_sym("let")) || al_eq(op, al_sym("let*"))) && (n >= int64_t{3})) {
        const auto br = xa_air_rt_s_binds_strict_hit(al_nth(int64_t{1}, s), iv, min_w, env);
        if (al_eq(br, al_sym("hit"))) {
          return true;
        } else if (al_eq(br, al_sym("stop"))) {
          return nullptr;
        } else {
          return xa_air_rt_s_strict_access_p(al_tail(al_tail(s)), iv, min_w, env);
        }
      } else if (al_eq(op, al_sym("set!")) && (n == int64_t{3})) {
        const auto rhs = al_nth(int64_t{2}, s);
        if (!(al_truthy(xa_air_rt_s_ro_small_p(al_list(rhs), int64_t{64})))) {
          return nullptr;
        } else if (al_truthy(xa_air_rt_s_expr_strict_hit_p(al_list(rhs), iv, min_w, env))) {
          return true;
        } else if (al_eq(al_nth(int64_t{1}, s), iv)) {
          return nullptr;
        } else {
          return xa_air_rt_s_strict_access_p(al_tail(xs), iv, min_w, env);
        }
      } else if (al_eq(op, al_sym("if")) && ((n == int64_t{3}) || (n == int64_t{4}))) {
        return al_and(
          xa_air_rt_s_ro_small_p(al_list(al_nth(int64_t{1}, s)), int64_t{64}),
          [&]() -> AlVal {
            return xa_air_rt_s_expr_strict_hit_p(al_list(al_nth(int64_t{1}, s)), iv, min_w, env);
          }
        );
      } else if (al_eq(op, al_sym("return")) && (n == int64_t{2})) {
        return al_and(
          xa_air_rt_s_ro_small_p(al_list(al_nth(int64_t{1}, s)), int64_t{64}),
          [&]() -> AlVal {
            return xa_air_rt_s_expr_strict_hit_p(al_list(al_nth(int64_t{1}, s)), iv, min_w, env);
          }
        );
      } else if (al_truthy(xa_air_rt_in_list_p(
          op,
          sexp(al_sym("put!"), al_sym("put-u16!"), al_sym("put-u32!"), al_sym("put-u64!"))
        )) &&
        (n == int64_t{4})) {
        const auto w = [&]() -> AlVal {
          if (al_eq(op, al_sym("put!"))) {
            return int64_t{1};
          } else if (al_eq(op, al_sym("put-u16!"))) {
            return int64_t{2};
          } else if (al_eq(op, al_sym("put-u32!"))) {
            return int64_t{4};
          } else {
            return int64_t{8};
          }
        }();
        return al_and(
          xa_air_rt_s_ro_small_p(
            al_list(al_nth(int64_t{2}, s), al_nth(int64_t{3}, s)),
            int64_t{64}
          ),
          [&]() -> AlVal {
            return al_or(
              (al_eq(al_nth(int64_t{2}, s), iv) && (w >= min_w)),
              [&]() -> AlVal {
                return xa_air_rt_s_expr_strict_hit_p(
                  al_list(al_nth(int64_t{2}, s), al_nth(int64_t{3}, s)),
                  iv,
                  min_w,
                  env
                );
              }
            );
          }
        );
      } else if (al_eq(op, al_sym("progn"))) {
        return xa_air_rt_s_strict_access_p(xa_append_fast(al_tail(s), al_tail(xs)), iv, min_w, env);
      } else {
        return nullptr;
      }
    }
  }
}

/// Shared 2x stride-`2*k` bottom-tested loop builder; returns `(cons inv2 bot2)` when zero guards remain, else `nil`.
// local
[[nodiscard]] AlVal xa_air_rt_s_u2_build(auto i_sym, auto k, auto b_form, auto b_atom, auto brk_step, auto env2, auto fs, auto assigned, auto depth) {
  const auto k2 = al_fx_mul(k, int64_t{2});
  const auto step1 = xa_air_rt_s_subst_sym_stk(brk_step, i_sym, al_list(al_sym("+"), i_sym, k));
  const auto u2_body = xa_append_fast(
    brk_step,
    xa_append_fast(
      step1,
      al_list(al_list(al_sym("set!"), i_sym, al_list(al_sym("+"), i_sym, k2)))
    )
  );
  const auto x_u2 = al_cons(al_sym("while"), al_cons(al_list(al_sym("<="), i_sym, al_list(al_sym("-"), b_form, k2)), u2_body));
  const auto fs_u2 = xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), b_atom, (int64_t{0} - k2));
  const auto r_u2 = xa_air_rt_s_while_fix(
    x_u2,
    env2,
    xa_air_rt_s_elim_all(fs_u2, assigned),
    xa_air_rt_s_loop_cands(assigned, fs_u2, assigned, nullptr),
    nullptr,
    assigned
  );
  if (!(xa_air_rt_s_guard_count(al_list(al_head(r_u2)), int64_t{0}) == int64_t{0})) {
    return nullptr;
  } else {
    const auto inv2 = al_sym(al_cat("xa-s-inv2-", al_str(depth), "-0"));
    return al_cons(inv2, al_cons(al_sym("while"), al_cons(sexp(al_sym("=="), int64_t{1}, int64_t{1}), al_append(al_tail(al_tail(al_head(r_u2))), al_list(al_list(al_sym("if"), al_list(al_sym(">"), i_sym, inv2), sexp(al_sym("break"))))))));
  }
}

/// True when statement `s` unconditionally exits via `return` or `break` (directly or as the tail of `let`/`let*`/`progn`).
// local
[[nodiscard]] AlVal xa_air_rt_s_exit_stmt_p(auto s) {
  if (!(al_is_pair(s) && al_truthy(xa_air_proper_list_p(s)))) {
    return nullptr;
  } else if (al_eq(al_head(s), al_sym("return")) || al_eq(al_head(s), al_sym("break"))) {
    return true;
  } else if ((al_eq(al_head(s), al_sym("let")) || al_eq(al_head(s), al_sym("let*"))) &&
    (xa_list_len(s) >= int64_t{3})) {
    return xa_air_rt_s_exit_stmt_p(al_tail(xa_air_rt_s_split_last(al_tail(al_tail(s)), nullptr)));
  } else if (al_eq(al_head(s), al_sym("progn")) && al_is_pair(al_tail(s))) {
    return xa_air_rt_s_exit_stmt_p(al_tail(xa_air_rt_s_split_last(al_tail(s), nullptr)));
  } else {
    return nullptr;
  }
}

/// Rewrites a read-only single-statement early-exit scan `body` ending literally in `(set! i (+ i k))` (or `(+ k i)`)
/// into `(cons direct-p rewritten-step)`, or `nil` when ineligible.
// local
[[nodiscard]] AlVal xa_air_rt_s_scan_to_break(auto body, auto i_sym, auto k) {
  const auto sp = xa_air_rt_s_split_last(body, nullptr);
  const auto prefix = al_head(sp);
  const auto last = al_tail(sp);
  const auto step_ok = al_and(
    xa_air_rt_s_form_p(last, int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(last), al_sym("set!")),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_nth(int64_t{1}, last), i_sym),
            [&]() -> AlVal {
              return al_and(
                xa_air_rt_s_form_p(al_nth(int64_t{2}, last), int64_t{3}),
                [&]() -> AlVal {
                  return (al_eq(al_head(al_nth(int64_t{2}, last)), al_sym("+")) &&
                    ((al_eq(al_nth(int64_t{1}, al_nth(int64_t{2}, last)), i_sym) &&
                        al_equal(al_nth(int64_t{2}, al_nth(int64_t{2}, last)), k)) ||
                      (al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, last)), k) &&
                        al_eq(al_nth(int64_t{2}, al_nth(int64_t{2}, last)), i_sym))));
                }
              );
            }
          );
        }
      );
    }
  );
  if ((!al_truthy(step_ok)) || al_is_null(prefix) || (!al_is_null(al_tail(prefix)))) {
    return nullptr;
  } else {
    const auto s = al_head(prefix);
    if (al_truthy(xa_air_rt_s_form_p(s, int64_t{3})) &&
      al_eq(al_head(s), al_sym("if")) &&
      al_truthy(xa_air_rt_s_exit_stmt_p(al_nth(int64_t{2}, s))) &&
      al_truthy(xa_air_rt_s_ro_small_p(al_list(al_nth(int64_t{1}, s)), int64_t{30}))) {
      const auto lit_ret = al_and(
        xa_air_rt_s_form_p(al_nth(int64_t{2}, s), int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(al_nth(int64_t{2}, s)), al_sym("return")),
            [&]() -> AlVal {
              return xa_air_rt_s_i64_lit_p(al_nth(int64_t{1}, al_nth(int64_t{2}, s)));
            }
          );
        }
      );
      return al_cons(lit_ret, al_list(
        al_list(
          al_sym("if"),
          al_nth(int64_t{1}, s),
          al_if(al_truthy(lit_ret), [&]() { return al_nth(int64_t{2}, s); }, [&]() { return sexp(al_sym("break")); })
        )
      ));
    } else if (al_is_pair(s) &&
      (al_eq(al_head(s), al_sym("let*")) || al_eq(al_head(s), al_sym("let"))) &&
      (xa_list_len(s) == int64_t{3}) &&
      al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, s), int64_t{3})) &&
      al_eq(al_head(al_nth(int64_t{2}, s)), al_sym("if")) &&
      al_truthy(xa_air_rt_s_exit_stmt_p(al_nth(int64_t{2}, al_nth(int64_t{2}, s)))) &&
      al_truthy(xa_air_rt_s_ro_binds_p(al_nth(int64_t{1}, s), i_sym, int64_t{30})) &&
      al_truthy(xa_air_rt_s_ro_small_p(al_list(al_nth(int64_t{1}, al_nth(int64_t{2}, s))), int64_t{25}))) {
      return al_cons(nullptr, al_list(
        al_list(
          al_head(s),
          al_nth(int64_t{1}, s),
          al_list(al_sym("if"), al_nth(int64_t{1}, al_nth(int64_t{2}, s)), sexp(al_sym("break")))
        )
      ));
    } else {
      return nullptr;
    }
  }
}

/// Builds a 2x-unrolled stride-`2*k` pre-loop before the 1x cleanup when `body` is a small read-only early-exit scan
/// ending strictly in `(set! i (+ i k))` and `i` is the sole loop-mutated local, else `nil`.
// local
[[nodiscard]] AlVal xa_air_rt_s_try_unroll_2x(auto i_sym, auto k, auto b_form, auto b_exp, auto b_atom, auto body, auto env, auto env2, auto fs, auto assigned, auto depth, auto r1) {
  const auto sb = [&]() -> AlVal {
    if ((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
      al_equal(assigned, al_list(al_str(i_sym))) &&
      al_is_pair(body) &&
      al_is_pair(al_tail(body))) {
      return xa_air_rt_s_scan_to_break(body, i_sym, k);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    const auto ub = xa_air_rt_s_u2_build(i_sym, k, b_form, b_atom, al_tail(sb), env2, fs, assigned, depth);
    if (al_is_null(ub)) {
      return nullptr;
    } else {
      const auto inv2 = al_head(ub);
      const auto bot2 = al_tail(ub);
      const auto k2 = al_fx_mul(k, int64_t{2});
      const auto inv1 = al_sym(al_cat("xa-s-inv-", al_str(depth), "-0"));
      const auto wrap_e = al_list(al_sym("+"), i_sym, k);
      const auto r1_body = al_tail(al_tail(al_head(r1)));
      const auto tail1 = [&]() -> AlVal {
        if (al_truthy(al_head(sb))) {
          return al_list(
            al_sym("if"),
            al_list(al_sym("<="), i_sym, inv1),
            al_cons(al_sym("progn"), r1_body)
          );
        } else {
          return al_cons(al_sym("while"), al_cons(al_list(al_sym("<="), i_sym, inv1), r1_body));
        }
      }();
      const auto u2_if = al_list(
        al_sym("if"),
        al_list(al_sym(">="), b_exp, k2),
        al_list(
          al_sym("let"),
          al_list(al_list(inv2, al_sym("i64"), al_list(al_sym("-"), inv1, k))),
          bot2
        )
      );
      return al_list(
        al_sym("if"),
        al_list(al_sym(">="), b_exp, k),
        al_list(
          al_sym("let"),
          al_list(al_list(inv1, al_sym("i64"), al_list(al_sym("-"), b_exp, k))),
          u2_if,
          tail1,
          al_list(
            al_sym("if"),
            al_list(
              al_sym("and"),
              al_list(al_sym(">"), i_sym, inv1),
              al_list(al_sym("<"), wrap_e, int64_t{0})
            ),
            sexp(al_sym("trap"), al_sym("bounds"))
          )
        )
      );
    }
  }
}

/// Theorem 1: zero-slow-loop lowering for `(while (<= (+ i K) bound) body...)` when `i == 0` on entry, exact step `K`,
/// no `continue`, strict checked slice access of span >= `K` at `i`, and `fs + (K <= bound)` elides every guard.
// local
[[nodiscard]] AlVal xa_air_rt_s_try_zero_slow_add(auto x, auto env, auto env2, auto fs, auto assigned, auto depth, auto brk) {
  const auto c = al_nth(int64_t{1}, x);
  const auto body = al_tail(al_tail(x));
  if (!((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
    al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    al_eq(al_head(c), al_sym("<=")) &&
    (!al_truthy(xa_air_rt_s_has_continue_p(body))))) {
    return nullptr;
  } else {
    const auto m = xa_air_rt_s_match_add_cmp(c, env, assigned);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      const auto i_sym = al_nth(int64_t{0}, m);
      const auto k = al_nth(int64_t{1}, m);
      const auto b_form = al_nth(int64_t{2}, m);
      const auto b_atom = al_nth(int64_t{3}, m);
      const auto i_nm = al_str(i_sym);
      const auto z = xa_air_rt_s_zero();
      if (!(al_truthy(xa_air_rt_s_prove(fs, z, i_nm, int64_t{0})) &&
        al_truthy(xa_air_rt_s_prove(fs, i_nm, z, int64_t{0})) &&
        al_truthy(xa_air_rt_s_step_walk(body, i_sym, k, nullptr)) &&
        al_truthy(xa_air_rt_s_strict_access_p(body, i_sym, k, env)))) {
        return nullptr;
      } else {
        const auto fs_f = xa_air_rt_s_fact_add(fs, z, b_atom, (int64_t{0} - k));
        const auto x_inv = al_cons(al_sym("while"), al_cons(al_list(al_sym("<="), i_sym, al_list(al_sym("-"), b_form, k)), body));
        const auto cands = xa_air_rt_s_loop_cands(assigned, fs_f, assigned, nullptr);
        const auto base = xa_air_rt_s_elim_all(fs_f, assigned);
        const auto r2 = xa_air_rt_s_while_fix(x_inv, env2, base, cands, brk, assigned);
        if (!(xa_air_rt_s_guard_count(al_list(al_head(r2)), int64_t{0}) == int64_t{0})) {
          return nullptr;
        } else {
          const auto b_exp = xa_air_rt_s_expr(b_form, al_sym("i64"), env, fs);
          const auto u2 = xa_air_rt_s_try_unroll_2x(
            i_sym,
            k,
            b_form,
            b_exp,
            b_atom,
            body,
            env,
            env2,
            fs,
            assigned,
            depth,
            r2
          );
          if (!al_is_null(u2)) {
            return al_list(u2, xa_air_rt_s_join(fs, al_nth(int64_t{1}, r2)), nullptr, brk);
          } else {
            const auto inv_sym = al_sym(al_cat("xa-s-inv-", al_str(depth), "-0"));
            const auto wrap_e = al_list(al_sym("+"), i_sym, k);
            const auto exit_chk = al_list(
              al_sym("if"),
              al_list(al_sym(">"), i_sym, inv_sym),
              al_list(
                al_sym("progn"),
                al_list(
                  al_sym("if"),
                  al_list(al_sym("<"), wrap_e, int64_t{0}),
                  sexp(al_sym("trap"), al_sym("bounds"))
                ),
                sexp(al_sym("break"))
              )
            );
            const auto bot_loop = al_cons(al_sym("while"), al_cons(sexp(al_sym("=="), int64_t{1}, int64_t{1}), al_append(al_tail(al_tail(al_head(r2))), al_list(exit_chk))));
            const auto stmt = al_list(
              al_sym("if"),
              al_list(al_sym(">="), b_exp, k),
              al_list(
                al_sym("let"),
                al_list(al_list(inv_sym, al_sym("i64"), al_list(al_sym("-"), b_exp, k))),
                bot_loop
              )
            );
            return al_list(stmt, xa_air_rt_s_join(fs, al_nth(int64_t{1}, r2)), nullptr, brk);
          }
        }
      }
    }
  }
}

/// Theorem 2: zero-slow-loop lowering for `(while (<|<= i bound) body...)` with single monotonic IV `i` not proven `>= 0`
/// on entry, no `continue`, strict checked slice access at `i`, and `fs + (0 <= i)` eliding every guard in `body`.
/// Emits `(if (<|<= i bound) (progn (if (< i 0) (trap bounds)) (while 1 fast-body (if (not-op i bound) (break)))))`.
// local
[[nodiscard]] AlVal xa_air_rt_s_try_zero_slow_iv(auto x, auto env, auto fs, auto ivs, auto r2, [[maybe_unused]] auto depth, [[maybe_unused]] auto assigned, auto brk) {
  const auto c = al_nth(int64_t{1}, x);
  const auto body = al_tail(al_tail(x));
  if (!((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
    al_is_pair(ivs) &&
    al_is_null(al_tail(ivs)) &&
    al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    (al_eq(al_head(c), al_sym("<")) || al_eq(al_head(c), al_sym("<="))) &&
    al_eq(al_nth(int64_t{1}, c), al_head(ivs)) &&
    (!al_truthy(xa_air_rt_s_has_continue_p(body))) &&
    al_truthy(xa_air_rt_s_strict_access_p(body, al_head(ivs), int64_t{1}, env)))) {
    return nullptr;
  } else {
    const auto i_sym = al_head(ivs);
    const auto b_exp = xa_air_rt_s_expr(al_nth(int64_t{2}, c), al_sym("i64"), env, fs);
    const auto c_exp = al_list(al_head(c), i_sym, b_exp);
    const auto neg_c = al_list((al_eq(al_head(c), al_sym("<")) ? al_sym(">=") : al_sym(">")), i_sym, b_exp);
    const auto bot_loop = al_cons(al_sym("while"), al_cons(sexp(al_sym("=="), int64_t{1}, int64_t{1}), al_append(al_tail(al_tail(al_head(r2))), al_list(al_list(al_sym("if"), neg_c, sexp(al_sym("break")))))));
    const auto stmt = al_list(
      al_sym("if"),
      c_exp,
      al_list(
        al_sym("progn"),
        al_list(
          al_sym("if"),
          al_list(al_sym("<"), i_sym, int64_t{0}),
          sexp(al_sym("trap"), al_sym("bounds"))
        ),
        bot_loop
      )
    );
    return al_list(
      stmt,
      xa_air_rt_s_join(xa_air_rt_s_cond_facts(c, nullptr, env, fs), al_nth(int64_t{1}, r2)),
      nullptr,
      brk
    );
  }
}

/// Tries one versioning fact set `fs-cand` for loop `x`; returns `(list r-cand guard-count)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_try_ver(auto x, auto env2, auto fs_cand, auto assigned, auto brk) {
  const auto rc = xa_air_rt_s_while_fix(
    x,
    env2,
    xa_air_rt_s_elim_all(fs_cand, assigned),
    xa_air_rt_s_loop_cands(assigned, fs_cand, assigned, nullptr),
    brk,
    assigned
  );
  return al_list(rc, xa_air_rt_s_guard_count(al_list(al_head(rc)), int64_t{0}));
}

/// Selects and emits the cleanest versioned loop (preferring zero-slow-loop, IV-only, lens-only, then combined) or `r1`.
// local
[[nodiscard]] AlVal xa_air_rt_s_while_version(auto x, auto env, auto env2, auto fs, auto assigned, auto depth, auto brk, auto r1, auto g1, auto lens, auto ivs) {
  const auto zs_add = xa_air_rt_s_try_zero_slow_add(x, env, env2, fs, assigned, depth, brk);
  if (!al_is_null(zs_add)) {
    return zs_add;
  } else {
    const auto try_iv = al_if(al_is_null(ivs), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_try_ver(x, env2, xa_air_rt_s_nonneg_ivs(ivs, fs), assigned, brk); });
    const auto g_iv = al_if(al_is_null(try_iv), [&]() { return g1; }, [&]() { return al_nth(int64_t{1}, try_iv); });
    const auto zs_iv = [&]() -> AlVal {
      if ((!al_is_null(try_iv)) && (g_iv == int64_t{0})) {
        return xa_air_rt_s_try_zero_slow_iv(
          x,
          env,
          fs,
          ivs,
          al_nth(int64_t{0}, try_iv),
          depth,
          assigned,
          brk
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(zs_iv)) {
      return zs_iv;
    } else {
      const auto try_ln = al_if(((g_iv == int64_t{0}) || al_is_null(lens)), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_try_ver(x, env2, xa_air_rt_s_nonneg_lens(lens, fs), assigned, brk); });
      const auto g_ln = al_if(al_is_null(try_ln), [&]() { return g1; }, [&]() { return al_nth(int64_t{1}, try_ln); });
      const auto try_b = [&]() -> AlVal {
        if ((g_iv == int64_t{0}) || (g_ln == int64_t{0}) || al_is_null(ivs) || al_is_null(lens)) {
          return nullptr;
        } else {
          return xa_air_rt_s_try_ver(
            x,
            env2,
            xa_air_rt_s_nonneg_ivs(ivs, xa_air_rt_s_nonneg_lens(lens, fs)),
            assigned,
            brk
          );
        }
      }();
      const auto g_b = al_if(al_is_null(try_b), [&]() { return g1; }, [&]() { return al_nth(int64_t{1}, try_b); });
      if ((!al_is_null(try_iv)) && (g_iv < g1) && (g_iv <= g_ln) && (g_iv <= g_b)) {
        const auto r2 = al_nth(int64_t{0}, try_iv);
        return al_list(
          al_list(
            al_sym("if"),
            xa_air_rt_s_ivs_test(ivs),
            xa_air_rt_s_hoist_while(al_head(r1), assigned, depth),
            xa_air_rt_s_hoist_while(al_head(r2), assigned, depth)
          ),
          xa_air_rt_s_join(al_nth(int64_t{1}, r2), al_nth(int64_t{1}, r1)),
          nullptr,
          brk
        );
      } else if ((!al_is_null(try_ln)) && (g_ln < g1) && (g_ln <= g_b)) {
        const auto r2 = al_nth(int64_t{0}, try_ln);
        return al_list(
          xa_air_rt_s_emit_versioned(lens, al_head(r1), al_head(r2), fs, depth, assigned),
          xa_air_rt_s_join(al_nth(int64_t{1}, r2), al_nth(int64_t{1}, r1)),
          nullptr,
          brk
        );
      } else if ((!al_is_null(try_b)) && (g_b < g1)) {
        const auto r2 = al_nth(int64_t{0}, try_b);
        return al_list(
          al_list(
            al_sym("if"),
            al_list(al_sym("or"), xa_air_rt_s_lens_test(lens), xa_air_rt_s_ivs_test(ivs)),
            xa_air_rt_s_hoist_while(al_head(r1), assigned, depth),
            xa_air_rt_s_hoist_while(al_head(r2), assigned, depth)
          ),
          xa_air_rt_s_join(al_nth(int64_t{1}, r2), al_nth(int64_t{1}, r1)),
          nullptr,
          brk
        );
      } else {
        return al_list(
          xa_air_rt_s_hoist_and_invert(
            al_head(r1),
            al_nth(int64_t{1}, x),
            env,
            fs,
            assigned,
            depth
          ),
          al_nth(int64_t{1}, r1),
          al_nth(int64_t{2}, r1),
          al_nth(int64_t{3}, r1)
        );
      }
    }
  }
}

/// 2x-unrolls an already-proven zero-guard counted stride-8 scan `(while (<|<= i bound) ... (set! i (+ i 8)))`
/// on module leaves using `inv2 = bound - 16` (`bound >= 16`, so `i + 16 <= bound` never wraps even at `INT64_MAX`).
// local
[[nodiscard]] AlVal xa_air_rt_s_try_unroll_2x_g0(auto x, auto env, auto env2, auto fs, auto assigned, auto depth, auto r1) {
  const auto c = al_nth(int64_t{1}, x);
  const auto body = al_tail(al_tail(x));
  const auto sb = [&]() -> AlVal {
    if ((!(al_is_null(xa_sb_get("xa-s-fns", env)))) &&
      al_is_null(xa_sb_get("xa-s-nover", env)) &&
      al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
      (al_eq(al_head(c), al_sym("<")) || al_eq(al_head(c), al_sym("<="))) &&
      al_is_sym(al_nth(int64_t{1}, c)) &&
      al_is_sym(al_nth(int64_t{2}, c)) &&
      al_equal(assigned, al_list(al_str(al_nth(int64_t{1}, c)))) &&
      (!(al_truthy(xa_air_rt_in_list_p(al_str(al_nth(int64_t{2}, c)), assigned)))) &&
      al_eq(xa_air_rt_s_binding(al_nth(int64_t{1}, c), env), al_sym("i64")) &&
      al_eq(xa_air_rt_s_binding(al_nth(int64_t{2}, c), env), al_sym("i64")) &&
      al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), al_str(al_nth(int64_t{1}, c)), int64_t{0})) &&
      (!al_truthy(xa_air_rt_s_has_continue_p(body))) &&
      al_is_pair(body) &&
      al_is_pair(al_tail(body)) &&
      al_truthy(xa_air_rt_s_step_walk(body, al_nth(int64_t{1}, c), int64_t{8}, nullptr))) {
      return xa_air_rt_s_scan_to_break(body, al_nth(int64_t{1}, c), int64_t{8});
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    const auto i_sym = al_nth(int64_t{1}, c);
    const auto b_sym = al_nth(int64_t{2}, c);
    const auto ub = xa_air_rt_s_u2_build(
      i_sym,
      int64_t{8},
      b_sym,
      al_str(b_sym),
      al_tail(sb),
      env2,
      fs,
      assigned,
      depth
    );
    if (al_is_null(ub)) {
      return nullptr;
    } else {
      return al_list(
        al_sym("progn"),
        al_list(
          al_sym("if"),
          al_list(al_sym(">="), b_sym, int64_t{16}),
          al_list(
            al_sym("let"),
            al_list(al_list(al_head(ub), al_sym("i64"), al_list(al_sym("-"), b_sym, int64_t{16}))),
            al_list(al_sym("if"), al_list(al_sym("<="), i_sym, al_head(ub)), al_tail(ub))
          )
        ),
        xa_air_rt_s_hoist_while(al_head(r1), assigned, depth)
      );
    }
  }
}

/// Expands a while loop, unrolling tiny constant-trip loops or hoisting invariant test terms and versioning lengths/IVs.
[[nodiscard]] AlVal xa_air_rt_s_while(auto x, auto env, auto fs, auto brk) {
  const auto ur = xa_air_rt_s_try_unroll_const(x, env, fs, brk);
  if (!al_is_null(ur)) {
    return ur;
  } else {
    const auto assigned = xa_air_rt_s_assigned(al_tail(al_tail(x)), nullptr);
    const auto d0 = xa_sb_get_val("xa-s-depth", env);
    const auto depth = al_if(al_is_null(d0), [&]() { return int64_t{0}; }, [&]() { return d0; });
    const auto env2 = xa_sb_put(
      "xa-s-depth",
      al_fx_add(depth, int64_t{1}),
      xa_sb_put("xa-s-nover", true, env)
    );
    const auto r1 = xa_air_rt_s_while_fix(
      x,
      env2,
      xa_air_rt_s_elim_all(fs, assigned),
      xa_air_rt_s_loop_cands(assigned, fs, assigned, nullptr),
      brk,
      assigned
    );
    const auto g1 = xa_air_rt_s_guard_count(al_list(al_head(r1)), int64_t{0});
    const auto u2g0 = al_if((g1 == int64_t{0}), [&]() { return xa_air_rt_s_try_unroll_2x_g0(x, env, env2, fs, assigned, depth, r1); }, [&]() { return nullptr; });
    if (!al_is_null(u2g0)) {
      return al_list(u2g0, al_nth(int64_t{1}, r1), al_nth(int64_t{2}, r1), al_nth(int64_t{3}, r1));
    } else {
      const auto can_ver = ((g1 > int64_t{0}) && al_is_null(xa_sb_get("xa-s-nover", env)));
      const auto lens0 = al_if(al_truthy(can_ver), [&]() { return xa_air_rt_s_loop_lens(xa_air_rt_s_syms(al_list(x), nullptr), env, fs, nullptr); }, [&]() { return nullptr; });
      const auto lens = al_if(al_is_null(lens0), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_add_cond_bound(al_nth(int64_t{1}, x), env, fs, assigned, lens0); });
      const auto ivs = al_if(al_truthy(can_ver), [&]() { return xa_air_rt_s_mono_ivs(assigned, al_tail(al_tail(x)), env, fs, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(lens) && al_is_null(ivs)) {
        return al_list(
          xa_air_rt_s_hoist_and_invert(
            al_head(r1),
            al_nth(int64_t{1}, x),
            env,
            fs,
            assigned,
            depth
          ),
          al_nth(int64_t{1}, r1),
          al_nth(int64_t{2}, r1),
          al_nth(int64_t{3}, r1)
        );
      } else {
        return xa_air_rt_s_while_version(x, env, env2, fs, assigned, depth, brk, r1, g1, lens, ivs);
      }
    }
  }
}

/// Looks up a declared struct-layout descriptor `(size align field-map)` in env or fails with an error.
[[nodiscard]] AlVal xa_air_rt_s_lookup_struct(auto sname, auto env) {
  const auto nm = xa_air_rt_s_name(sname);
  const auto stbl = xa_sb_get_val("xa-s-structs", env);
  const auto e = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return xa_sb_get(nm, stbl); });
  if (al_is_null(e)) {
    throw std::runtime_error(al_str(al_cat("Alien-S: unknown struct-layout ", nm)));
  } else {
    return al_tail(e);
  }
}

/// Looks up a field descriptor `(offset width)` inside a declared struct-layout or fails with an error.
[[nodiscard]] AlVal xa_air_rt_s_lookup_field(auto sname, auto fname, auto env) {
  const auto sd = xa_air_rt_s_lookup_struct(sname, env);
  const auto fnm = xa_air_rt_s_name(fname);
  const auto fe = xa_sb_get(fnm, al_nth(int64_t{2}, sd));
  if (al_is_null(fe)) {
    throw std::runtime_error(al_str(al_cat("Alien-S: unknown field ", fnm, " in struct-layout ", xa_air_rt_s_name(sname))));
  } else {
    return al_tail(fe);
  }
}

/// Returns the byte width of a supported struct-layout field type (`u8`/`u16`/`u32`/`u64`/`i64`) or errors.
[[nodiscard]] AlVal xa_air_rt_s_field_width(auto ty) {
  if (al_eq(ty, al_sym("u8"))) {
    return int64_t{1};
  } else if (al_eq(ty, al_sym("u16"))) {
    return int64_t{2};
  } else if (al_eq(ty, al_sym("u32"))) {
    return int64_t{4};
  } else if (al_eq(ty, al_sym("u64")) || al_eq(ty, al_sym("i64"))) {
    return int64_t{8};
  } else {
    throw std::runtime_error(al_str("Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64"));
  }
}

/// Rounds non-negative byte offset up to the next multiple of power-of-two alignment `align`.
[[nodiscard]] AlVal xa_air_rt_s_align_up(auto off, auto align) {
  const auto rem = al_mod(off, align);
  if (rem == int64_t{0}) {
    return off;
  } else {
    return (off + (align - rem));
  }
}

/// Parses struct-layout fields into `(total-size max-align field-map)`, enforcing natural or packed alignment.
[[nodiscard]] AlVal xa_air_rt_s_parse_fields(auto fs, auto packed_p, auto off, auto maxa, auto fmap) {
  if (al_is_null(fs)) {
    const auto tot = al_if(al_truthy(packed_p), [&]() { return off; }, [&]() { return xa_air_rt_s_align_up(off, maxa); });
    if (tot > int64_t{65536}) {
      throw std::runtime_error(al_str("Alien-S: struct-layout exceeds 65536-byte limit"));
    } else {
      return al_list(tot, maxa, fmap);
    }
  } else {
    const auto f = al_head(fs);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(f, int64_t{2}))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: expected (field type) in struct-layout"));
      }
    }();
    const auto fnm = xa_air_rt_s_name(al_head(f));
    const auto dup = [&]() -> AlVal {
      if (al_is_null(xa_sb_get(fnm, fmap))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: duplicate struct field ", fnm)));
      }
    }();
    const auto w = xa_air_rt_s_field_width(al_nth(int64_t{1}, f));
    const auto fa = al_if(al_truthy(packed_p), [&]() { return int64_t{1}; }, [&]() { return w; });
    const auto aoff = xa_air_rt_s_align_up(off, fa);
    const auto nmaxa = al_if((fa > maxa), [&]() { return fa; }, [&]() { return maxa; });
    return xa_air_rt_s_parse_fields(
      al_tail(fs),
      packed_p,
      (aoff + w),
      nmaxa,
      xa_sb_put(fnm, al_list(aoff, w), fmap)
    );
  }
}

/// Parses one `(struct-layout [:packed] Name (field ty) ...)` form and inserts it into `stbl`.
[[nodiscard]] AlVal xa_air_rt_s_parse_struct(auto form, auto stbl) {
  const auto rest = al_tail(form);
  const auto packed_p = (al_is_pair(rest) && al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), ":packed"));
  const auto after = al_if(al_truthy(packed_p), [&]() { return al_tail(rest); }, [&]() { return rest; });
  if (!(al_is_pair(after) && al_is_pair(al_tail(after)))) {
    throw std::runtime_error(al_str("Alien-S: expected (struct-layout [:packed] Name (field ty) ...)"));
  } else {
    const auto snm = xa_air_rt_s_name(al_head(after));
    const auto dup = [&]() -> AlVal {
      if (al_is_null(xa_sb_get(snm, stbl))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: duplicate struct-layout ", snm)));
      }
    }();
    const auto desc = xa_air_rt_s_parse_fields(al_tail(after), packed_p, int64_t{0}, int64_t{1}, AlMap{});
    return xa_sb_put(snm, desc, stbl);
  }
}

/// Returns true if `s` starts with prefix `pfx`.
[[nodiscard]] AlVal xa_air_rt_s_pfx_p(auto s, auto pfx) {
  const auto n = al_len(pfx);
  return ((al_len(s) >= n) && al_equal(al_sub(s, int64_t{0}, n), pfx));
}

/// Validates a module-level typed Alien-S leaf name, rejecting reserved runtime and assembler namespaces.
[[nodiscard]] AlVal xa_air_rt_s_mod_fn_name(auto x) {
  const auto nm = xa_air_rt_s_name(x);
  if (al_truthy(xa_air_rt_s_pfx_p(nm, "rt_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "xa_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "m4b_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "acr_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "xfn_")) ||
    al_truthy(xa_air_rt_s_pfx_p(nm, "alien_")) ||
    al_equal(nm, "main")) {
    throw std::runtime_error(al_str(al_cat("Alien-S: reserved leaf name ", nm)));
  } else {
    return nm;
  }
}

/// Extracts parameter kinds (`i64`, `slice-ro`, `slice-mut`) and flattened ABI word count for a leaf signature.
[[nodiscard]] AlVal xa_air_rt_s_param_kinds(auto ps, auto kinds_rev, auto nwords) {
  if (al_is_null(ps)) {
    if (nwords > int64_t{6}) {
      throw std::runtime_error(al_str("Alien-S: leaf exceeds 6 flattened ABI parameter words"));
    } else {
      return al_reverse(kinds_rev);
    }
  } else {
    const auto p = al_head(ps);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(p, int64_t{2}))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: expected (name type) parameter"));
      }
    }();
    const auto ty = al_nth(int64_t{1}, p);
    if (al_eq(ty, al_sym("i64"))) {
      return xa_air_rt_s_param_kinds(
        al_tail(ps),
        al_cons(al_sym("i64"), kinds_rev),
        al_fx_add(nwords, int64_t{1})
      );
    } else if (al_equal(ty, sexp(al_sym("slice"), al_sym("u8")))) {
      return xa_air_rt_s_param_kinds(
        al_tail(ps),
        al_cons(al_sym("slice-ro"), kinds_rev),
        al_fx_add(nwords, int64_t{2})
      );
    } else if (al_equal(ty, sexp(al_sym("slice"), al_sym("u8"), al_sym("mut")))) {
      return xa_air_rt_s_param_kinds(
        al_tail(ps),
        al_cons(al_sym("slice-mut"), kinds_rev),
        al_fx_add(nwords, int64_t{2})
      );
    } else {
      throw std::runtime_error(al_str("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter"));
    }
  }
}

/// Typechecks and lowers arguments for `(call-leaf callee arg...)`, checking slice mutability and double-mut lint.
[[nodiscard]] AlVal xa_air_rt_s_call_args(auto args, auto kinds, auto env, auto fs, auto seen_sl, auto acc) {
  if (al_is_null(args) && al_is_null(kinds)) {
    return al_reverse(acc);
  } else if (al_is_null(args) || al_is_null(kinds)) {
    throw std::runtime_error(al_str("Alien-S: call-leaf argument count mismatch"));
  } else {
    const auto a = al_head(args);
    const auto k = al_head(kinds);
    if (al_eq(k, al_sym("i64"))) {
      return xa_air_rt_s_call_args(
        al_tail(args),
        al_tail(kinds),
        env,
        fs,
        seen_sl,
        al_cons(xa_air_rt_s_expr(a, al_sym("i64"), env, fs), acc)
      );
    } else if (al_eq(k, al_sym("slice-ro")) || al_eq(k, al_sym("slice-mut"))) {
      const auto sl = al_if(al_eq(k, al_sym("slice-mut")), [&]() { return xa_air_rt_s_mut_slice(a, env); }, [&]() { return xa_air_rt_s_slice(a, env); });
      const auto snm = xa_air_rt_s_name(a);
      const auto prev = xa_sb_get(snm, seen_sl);
      const auto is_mut = al_eq(k, al_sym("slice-mut"));
      const auto alias_ok = [&]() -> AlVal {
        if ((!al_is_null(prev)) && (al_truthy(is_mut) || al_truthy(al_tail(prev)))) {
          throw std::runtime_error(al_str(al_cat("Alien-S: call-leaf passes same slice twice with mutable access: ", snm)));
        } else {
          return true;
        }
      }();
      const auto seen1 = xa_sb_put(
        snm,
        al_or(
          is_mut,
          [&]() -> AlVal {
            return al_and((!al_is_null(prev)), [&]() -> AlVal { return al_tail(prev); });
          }
        ),
        seen_sl
      );
      return xa_air_rt_s_call_args(
        al_tail(args),
        al_tail(kinds),
        env,
        fs,
        seen1,
        al_cons(al_nth(int64_t{1}, sl), al_cons(al_nth(int64_t{3}, sl), acc))
      );
    } else {
      throw std::runtime_error(al_str("Alien-S: internal invalid call-leaf parameter kind"));
    }
  }
}

/// Parses optional `(attrs isr)` immediately after `-> i64` on a Typed Alien-S `def`, returning `(isr-p . body-stmts)`.
[[nodiscard]] AlVal xa_air_rt_s_parse_def_attrs(auto tail) {
  if (al_is_pair(tail) &&
    al_is_pair(al_head(tail)) &&
    al_truthy(xa_air_proper_list_p(al_head(tail))) &&
    al_eq(al_head(al_head(tail)), al_sym("attrs"))) {
    const auto as = al_tail(al_head(tail));
    const auto body = al_tail(tail);
    [[maybe_unused]] const auto _body = [&]() -> AlVal {
      if (al_is_pair(body)) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: missing body statements after (attrs ...)"));
      }
    }();
    return al_cons(xa_air_rt_s_check_def_attrs(as, nullptr), body);
  } else {
    return al_cons(nullptr, tail);
  }
}

/// Validates Typed Alien-S leaf attributes (currently only `isr`) and returns true when `isr` is present.
[[nodiscard]] AlVal xa_air_rt_s_check_def_attrs(auto as, auto isr_p) {
  if (al_is_null(as)) {
    return isr_p;
  } else {
    const auto a = al_head(as);
    if (al_eq(a, al_sym("isr"))) {
      return xa_air_rt_s_check_def_attrs(al_tail(as), true);
    } else {
      throw std::runtime_error(al_str(al_cat("Alien-S: unsupported leaf attribute ", al_format_sexp(a))));
    }
  }
}

/// Selects a sync-bearing call only when the checked module graph marks the callee as doing I/O.
/// Enforces that `(attrs isr)` leaves may only call other `(attrs isr)` leaves.
[[nodiscard]] AlVal xa_air_rt_s_expand_call_leaf(auto callee, auto args, auto env, auto fs) {
  const auto cnm = xa_air_rt_s_name(callee);
  const auto ftbl = xa_sb_get_val("xa-s-fns", env);
  const auto e = al_if(al_is_null(ftbl), [&]() { return nullptr; }, [&]() { return xa_sb_get(cnm, ftbl); });
  if (al_is_null(e)) {
    throw std::runtime_error(al_str(al_cat("Alien-S: unknown call-leaf callee ", cnm)));
  } else {
    const auto info = al_tail(e);
    const auto callee_isr = al_head(info);
    const auto kinds = al_tail(info);
    [[maybe_unused]] const auto _isr = [&]() -> AlVal {
      if (al_truthy(xa_sb_get_val("xa-s-isr", env)) && (!al_truthy(callee_isr))) {
        throw std::runtime_error(al_str(al_cat("Alien-S: ISR leaf cannot call non-ISR leaf ", cnm)));
      } else {
        return true;
      }
    }();
    const auto syncs = xa_sb_get_val("xa-s-syncs", env);
    const auto op = (al_eq(xa_sb_get_val(cnm, syncs), al_sym("sync")) ? al_sym("xa-s-call-leaf-sync") : al_sym("xa-s-call-leaf"));
    return al_cons(op, al_cons(cnm, xa_air_rt_s_call_args(args, kinds, env, fs, AlMap{}, nullptr)));
  }
}

/// Identifies the Typed Alien-S operations that introduce hardware I/O, ISA, or atomic synchronization.
[[nodiscard]] AlVal xa_air_rt_s_io_op_p(auto op) {
  return al_or(
    al_eq(op, al_sym("fence-acq")),
    [&]() -> AlVal {
      return al_or(
        al_eq(op, al_sym("fence-rel")),
        [&]() -> AlVal {
          return al_or(
            al_eq(op, al_sym("fence-seq")),
            [&]() -> AlVal {
              return al_or(
                al_eq(op, al_sym("mmio-load-u8")),
                [&]() -> AlVal {
                  return al_or(
                    al_eq(op, al_sym("mmio-load-u16")),
                    [&]() -> AlVal {
                      return al_or(
                        al_eq(op, al_sym("mmio-load-u32")),
                        [&]() -> AlVal {
                          return al_or(
                            al_eq(op, al_sym("mmio-load-u64")),
                            [&]() -> AlVal {
                              return al_or(
                                al_eq(op, al_sym("mmio-put-u8!")),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_eq(op, al_sym("mmio-put-u16!")),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_eq(op, al_sym("mmio-put-u32!")),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_eq(op, al_sym("mmio-put-u64!")),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_eq(op, al_sym("atomic-load-acq-u64")),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_eq(op, al_sym("atomic-store-rel-u64!")),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_eq(op, al_sym("atomic-cas-u64!")),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_eq(op, al_sym("atomic-xadd-u64!")),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                xa_air_rt_s_isa_expr_p(op),
                                                                [&]() -> AlVal {
                                                                  return al_or(xa_air_rt_s_isa_stmt_p(op), [&]() -> AlVal { return xa_air_rt_s_isa_mv_p(op); });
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

/// Pushes let initializers, not bindings themselves: a variable name is not an operator.
[[nodiscard]] AlVal xa_air_rt_s_push_inits(auto bindings, auto stk) {
  if (!al_is_pair(bindings)) {
    return stk;
  } else {
    const auto b = al_head(bindings);
    return xa_air_rt_s_push_inits(
      al_tail(bindings),
      al_if((al_is_pair(b) && al_truthy(xa_air_proper_list_p(b)) && (xa_list_len(b) == int64_t{3})), [&]() { return al_cons(al_nth(int64_t{2}, b), stk); }, [&]() { return stk; })
    );
  }
}

/// Collects dependencies as (distinct-callees . direct-sync) from expression and statement nodes.
[[nodiscard]] AlVal xa_air_rt_s_collect_deps(auto stk, auto callees, auto sync) {
  if (al_is_null(stk)) {
    return al_cons(callees, sync);
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(x) && al_truthy(xa_air_proper_list_p(x)))) {
      return xa_air_rt_s_collect_deps(rest, callees, sync);
    } else {
      const auto op = al_head(x);
      const auto args = al_tail(x);
      if ((al_eq(op, al_sym("let")) || al_eq(op, al_sym("let*"))) && al_is_pair(args)) {
        return xa_air_rt_s_collect_deps(
          xa_air_rt_s_push_inits(al_head(args), xa_append_fast(al_tail(args), rest)),
          callees,
          sync
        );
      } else if (al_eq(op, al_sym("let-mv")) && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xa_air_rt_s_collect_deps(xa_append_fast(al_tail(args), rest), callees, sync);
      } else if (al_eq(op, al_sym("call-leaf")) && al_is_pair(args) && al_is_sym(al_head(args))) {
        const auto nm = al_str(al_head(args));
        const auto cs = al_if(al_truthy(xa_air_rt_in_list_p(nm, callees)), [&]() { return callees; }, [&]() { return al_cons(nm, callees); });
        return xa_air_rt_s_collect_deps(xa_append_fast(al_tail(args), rest), cs, sync);
      } else {
        const auto tail = xa_append_fast(args, rest);
        const auto todo = al_if(al_is_pair(op), [&]() { return al_cons(op, tail); }, [&]() { return tail; });
        return xa_air_rt_s_collect_deps(
          todo,
          callees,
          al_or(sync, [&]() -> AlVal { return xa_air_rt_s_io_op_p(op); })
        );
      }
    }
  }
}

/// Queries already-completed callees in dependency order to propagate synchronization transitively.
[[nodiscard]] AlVal xa_air_rt_s_sync_callee_p(auto callees, auto state) {
  if (al_is_null(callees)) {
    return nullptr;
  } else if (al_eq(xa_sb_get_val(al_head(callees), state), al_sym("sync"))) {
    return true;
  } else {
    return xa_air_rt_s_sync_callee_p(al_tail(callees), state);
  }
}

/// Checks the leaf graph for cycles and finalizes each callee's synchronization effect before its callers.
[[nodiscard]] AlVal xa_air_rt_s_dag_dfs(auto stk, auto edges, auto state) {
  if (al_is_null(stk)) {
    return state;
  } else {
    const auto top = al_head(stk);
    const auto kind = al_head(top);
    const auto nm = al_tail(top);
    const auto mark = xa_sb_get_val(nm, state);
    if (al_eq(kind, al_sym("done"))) {
      const auto dep = xa_sb_get_val(nm, edges);
      const auto sync = al_and(
        al_is_pair(dep),
        [&]() -> AlVal {
          return al_or(
            al_tail(dep),
            [&]() -> AlVal {
              return xa_air_rt_s_sync_callee_p(al_head(dep), state);
            }
          );
        }
      );
      return xa_air_rt_s_dag_dfs(
        al_tail(stk),
        edges,
        xa_sb_put(nm, (al_truthy(sync) ? al_sym("sync") : al_sym("nosync")), state)
      );
    } else if (al_eq(mark, al_sym("gray"))) {
      throw std::runtime_error(al_str(al_cat("Alien-S: recursive call-leaf cycle involving ", nm)));
    } else if (!al_is_null(mark)) {
      return xa_air_rt_s_dag_dfs(al_tail(stk), edges, state);
    } else {
      const auto dep = xa_sb_get_val(nm, edges);
      return xa_air_rt_s_dag_dfs(
        xa_air_rt_s_push_visits(
          al_if(al_is_pair(dep), [&]() { return al_head(dep); }, [&]() { return nullptr; }),
          al_cons(al_cons(al_sym("done"), nm), al_tail(stk))
        ),
        edges,
        xa_sb_put(nm, al_sym("gray"), state)
      );
    }
  }
}

/// Pushes `(visit . callee)` entries onto the DFS worklist.
[[nodiscard]] AlVal xa_air_rt_s_push_visits(auto cs, auto stk) {
  if (al_is_null(cs)) {
    return stk;
  } else {
    return xa_air_rt_s_push_visits(
      al_tail(cs),
      al_cons(al_cons(al_sym("visit"), al_head(cs)), stk)
    );
  }
}

/// Checks every leaf and returns the finalized name-to-sync-mark map.
[[nodiscard]] AlVal xa_air_rt_s_check_dag(auto names, auto edges, auto state) {
  if (al_is_null(names)) {
    return state;
  } else {
    return xa_air_rt_s_check_dag(
      al_tail(names),
      edges,
      xa_air_rt_s_dag_dfs(al_list(al_cons(al_sym("visit"), al_head(names))), edges, state)
    );
  }
}

/// Scans a typed Alien-S module's forms into `(structs fns edges def-forms def-names)`.
[[nodiscard]] AlVal xa_air_rt_s_scan_mod(auto forms, auto stbl, auto ftbl, auto edges, auto defs, auto names) {
  if (al_is_null(forms)) {
    return al_list(stbl, ftbl, edges, al_reverse(defs), al_reverse(names));
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_truthy(xa_air_proper_list_p(f)))) {
      throw std::runtime_error(al_str("Alien-S: expected (struct-layout ...) or (def ...) in module"));
    } else if (al_eq(al_head(f), al_sym("struct-layout"))) {
      return xa_air_rt_s_scan_mod(
        al_tail(forms),
        xa_air_rt_s_parse_struct(f, stbl),
        ftbl,
        edges,
        defs,
        names
      );
    } else if (al_eq(al_head(f), al_sym("def")) &&
      (xa_list_len(f) >= int64_t{6}) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{2}, f))) &&
      al_eq(al_nth(int64_t{3}, f), al_sym("->")) &&
      al_eq(al_nth(int64_t{4}, f), al_sym("i64"))) {
      const auto nm = xa_air_rt_s_mod_fn_name(al_nth(int64_t{1}, f));
      const auto dup = [&]() -> AlVal {
        if (al_is_null(xa_sb_get(nm, ftbl))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("Alien-S: duplicate leaf def ", nm)));
        }
      }();
      const auto kinds = xa_air_rt_s_param_kinds(al_nth(int64_t{2}, f), nullptr, int64_t{0});
      const auto ap = xa_air_rt_s_parse_def_attrs(al_tail(al_tail(al_tail(al_tail(al_tail(f))))));
      const auto isr_p = al_head(ap);
      const auto src = al_tail(ap);
      const auto dep = xa_air_rt_s_collect_deps(src, nullptr, nullptr);
      return xa_air_rt_s_scan_mod(
        al_tail(forms),
        stbl,
        xa_sb_put(nm, al_cons(isr_p, kinds), ftbl),
        xa_sb_put(nm, dep, edges),
        al_cons(f, defs),
        al_cons(nm, names)
      );
    } else {
      throw std::runtime_error(al_str("Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...) in module"));
    }
  }
}

/// Expands a typed Alien-S leaf with explicit struct-layout and sibling-leaf tables into a noguard routine form.
[[nodiscard]] AlVal xa_air_rt_s_expand_in(auto form, auto stbl, auto ftbl, auto syncs) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{6}) &&
    al_eq(al_head(form), al_sym("def")) &&
    al_truthy(xa_air_proper_list_p(al_nth(int64_t{2}, form))) &&
    al_eq(al_nth(int64_t{3}, form), al_sym("->")) &&
    al_eq(al_nth(int64_t{4}, form), al_sym("i64")))) {
    throw std::runtime_error(al_str("Alien-S: expected (def name (params...) -> i64 statements...)"));
  } else {
    const auto name = xa_air_rt_s_name(al_nth(int64_t{1}, form));
    const auto p = xa_air_rt_s_params(al_nth(int64_t{2}, form), AlMap{}, nullptr, nullptr);
    const auto ap = xa_air_rt_s_parse_def_attrs(al_tail(al_tail(al_tail(al_tail(al_tail(form))))));
    const auto isr_p = al_head(ap);
    const auto src = al_tail(ap);
    const auto env0 = xa_sb_put(
      "xa-s-rel",
      xa_air_rt_s_relevant(src, xa_air_rt_s_slice_syms(al_nth(int64_t{2}, form), nullptr)),
      al_nth(int64_t{0}, p)
    );
    const auto env1 = al_if(al_is_null(stbl), [&]() { return env0; }, [&]() { return xa_sb_put("xa-s-structs", stbl, env0); });
    const auto env2 = al_if(al_is_null(ftbl), [&]() { return env1; }, [&]() { return xa_sb_put("xa-s-syncs", syncs, xa_sb_put("xa-s-fns", ftbl, env1)); });
    const auto env = al_if(al_truthy(isr_p), [&]() { return xa_sb_put("xa-s-isr", true, env2); }, [&]() { return env2; });
    const auto body = al_nth(int64_t{0}, xa_air_rt_s_stmts(src, env, nullptr, al_sym("none"), nullptr, nullptr));
    const auto ptrs = al_nth(int64_t{2}, p);
    const auto stmts = al_if(al_is_null(ptrs), [&]() { return body; }, [&]() { return al_list(al_cons(al_sym("let"), al_cons(ptrs, body))); });
    const auto rattrs = [&]() -> AlVal {
      if (al_truthy(isr_p)) {
        return sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc"), al_sym("isr"));
      } else if (al_is_null(ftbl)) {
        return sexp(al_sym("attrs"), al_sym("noguard"));
      } else {
        return sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc"));
      }
    }();
    return al_append(al_list(
      al_sym("routine"),
      name,
      al_nth(int64_t{1}, p),
      al_sym("->"),
      sexp(al_sym("i64")),
      rattrs
    ), stmts);
  }
}

/// Expands a single standalone typed Alien-S leaf `(def name (params...) -> i64 stmts...)` into a noguard routine form.
[[nodiscard]] AlVal xa_air_rt_s_expand(auto form) {
  return xa_air_rt_s_expand_in(form, nullptr, nullptr, nullptr);
}

/// Expands all def forms in a scanned module into routine ASTs in declaration order.
[[nodiscard]] AlVal xa_air_rt_s_expand_defs(auto defs, auto stbl, auto ftbl, auto syncs, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_s_expand_defs(
      al_tail(defs),
      stbl,
      ftbl,
      syncs,
      al_cons(xa_air_rt_s_expand_in(al_head(defs), stbl, ftbl, syncs), acc)
    );
  }
}

/// Expands a typed Alien-S module containing `(struct-layout ...)` and `(def ...)` leaves into noguard routines.
[[nodiscard]] AlVal xa_air_rt_s_expand_mod(auto forms) {
  const auto sc = xa_air_rt_s_scan_mod(forms, AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr);
  const auto stbl = al_nth(int64_t{0}, sc);
  const auto ftbl = al_nth(int64_t{1}, sc);
  const auto edges = al_nth(int64_t{2}, sc);
  const auto defs = al_nth(int64_t{3}, sc);
  const auto names = al_nth(int64_t{4}, sc);
  const auto syncs = xa_air_rt_s_check_dag(names, edges, AlMap{});
  return xa_air_rt_s_expand_defs(defs, stbl, ftbl, syncs, nullptr);
}

/// Returns `(e . K)` (`0 <= K <= 2147483647`) matching signed upper-bound on `i64` local `e` (`hi-p` = `t`: `>`/`>=`; `nil`: `<=`/`<`).
// local
[[nodiscard]] AlVal xa_air_rt_s_urange_k(auto c, auto env, auto hi_p) {
  if (!(al_truthy(xa_air_rt_s_form_p(c, int64_t{3})))) {
    return nullptr;
  } else {
    const auto op = al_head(c);
    const auto a = al_nth(int64_t{1}, c);
    const auto b = al_nth(int64_t{2}, c);
    const auto s1 = (al_truthy(hi_p) ? al_sym(">") : al_sym("<="));
    const auto s2 = (al_truthy(hi_p) ? al_sym("<") : al_sym(">="));
    const auto w1 = (al_truthy(hi_p) ? al_sym(">=") : al_sym("<"));
    const auto w2 = (al_truthy(hi_p) ? al_sym("<=") : al_sym(">"));
    const auto p = [&]() -> AlVal {
      if (al_eq(op, s1) || al_eq(op, w1)) {
        return al_cons(a, b);
      } else if (al_eq(op, s2) || al_eq(op, w2)) {
        return al_cons(b, a);
      } else {
        return nullptr;
      }
    }();
    const auto adj = ((al_eq(op, w1) || al_eq(op, w2)) ? int64_t{1} : int64_t{0});
    if ((!al_is_null(p)) &&
      al_is_sym(al_head(p)) &&
      al_is_int(al_tail(p)) &&
      (!al_is_f64(al_tail(p))) &&
      (al_tail(p) >= adj) &&
      (al_tail(p) <= (int64_t{2147483647} + adj)) &&
      al_eq(xa_air_rt_s_binding(al_head(p), env), al_sym("i64"))) {
      return al_cons(al_head(p), (al_tail(p) - adj));
    } else {
      return nullptr;
    }
  }
}

/// Returns local `i64` symbol `e` when `c` is `(< e 0)`/`(> 0 e)` (`or-p` true) or `(>= e 0)`/`(<= 0 e)` (`or-p` nil).
// local
[[nodiscard]] AlVal xa_air_rt_s_zero_cmp_sym(auto c, auto env, auto or_p) {
  const auto o1 = (al_truthy(or_p) ? al_sym("<") : al_sym(">="));
  const auto o2 = (al_truthy(or_p) ? al_sym(">") : al_sym("<="));
  if (!(al_truthy(xa_air_rt_s_form_p(c, int64_t{3})))) {
    return nullptr;
  } else {
    const auto s = [&]() -> AlVal {
      if (al_eq(al_head(c), o1) && al_equal(al_nth(int64_t{2}, c), int64_t{0})) {
        return al_nth(int64_t{1}, c);
      } else if (al_eq(al_head(c), o2) && al_equal(al_nth(int64_t{1}, c), int64_t{0})) {
        return al_nth(int64_t{2}, c);
      } else {
        return nullptr;
      }
    }();
    if (al_is_sym(s) && al_eq(xa_air_rt_s_binding(s, env), al_sym("i64"))) {
      return s;
    } else {
      return nullptr;
    }
  }
}

/// Fuses adjacent 1-bit-differing `(!= e C1)`+`(!= e C2)` (`and`) or `(= e C1)`+`(= e C2)` (`or`) on `i64` local `e`.
// local
[[nodiscard]] AlVal xa_air_rt_s_fuse_1bit(auto c1, auto c2, auto env, auto or_p) {
  const auto op = (al_truthy(or_p) ? al_sym("=") : al_sym("!="));
  if (al_truthy(xa_air_rt_s_form_p(c1, int64_t{3})) &&
    al_truthy(xa_air_rt_s_form_p(c2, int64_t{3})) &&
    al_eq(al_head(c1), op) &&
    al_eq(al_head(c2), op) &&
    al_is_sym(al_nth(int64_t{1}, c1)) &&
    al_eq(al_nth(int64_t{1}, c1), al_nth(int64_t{1}, c2)) &&
    al_eq(xa_air_rt_s_binding(al_nth(int64_t{1}, c1), env), al_sym("i64")) &&
    al_is_int(al_nth(int64_t{2}, c1)) &&
    (!(al_is_f64(al_nth(int64_t{2}, c1)))) &&
    al_is_int(al_nth(int64_t{2}, c2)) &&
    (!(al_is_f64(al_nth(int64_t{2}, c2)))) &&
    (al_nth(int64_t{2}, c1) >= int64_t{0}) &&
    (al_nth(int64_t{2}, c1) <= int64_t{2147483647}) &&
    (al_nth(int64_t{2}, c2) >= int64_t{0}) &&
    (al_nth(int64_t{2}, c2) <= int64_t{2147483647})) {
    const auto d = (al_nth(int64_t{2}, c1) ^ al_nth(int64_t{2}, c2));
    if ((d > int64_t{0}) && ((d & al_fx_sub(d, int64_t{1})) == int64_t{0})) {
      return al_list(
        op,
        al_list(al_sym("bit-and"), al_nth(int64_t{1}, c1), al_list(al_sym("bit-not"), d)),
        (al_nth(int64_t{2}, c1) & al_nth(int64_t{2}, c2))
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Fuses adjacent signed zero+bound comparisons or 1-bit-differing constant equalities in `or`/`and`.
/// Bit-exact for all 64-bit signed `e` (including `INT64_MIN` and `-1`) when `0 <= K <= 2^31 - 1`.
// local
[[nodiscard]] AlVal xa_air_rt_s_fuse_urange(auto cs, auto env, auto or_p, auto acc) {
  const auto join_op = (al_truthy(or_p) ? al_sym("or") : al_sym("and"));
  const auto uop = (al_truthy(or_p) ? al_sym("u>") : al_sym("u<="));
  if (al_is_null(cs)) {
    const auto r = al_reverse(acc);
    if (al_is_null(al_tail(r))) {
      return al_head(r);
    } else {
      return al_cons(join_op, r);
    }
  } else if (al_is_null(al_tail(cs))) {
    return xa_air_rt_s_fuse_urange(nullptr, env, or_p, al_cons(al_head(cs), acc));
  } else {
    const auto c1 = al_head(cs);
    const auto c2 = al_head(al_tail(cs));
    const auto b1 = xa_air_rt_s_fuse_1bit(c1, c2, env, or_p);
    const auto s1 = al_if(al_is_null(b1), [&]() { return xa_air_rt_s_zero_cmp_sym(c1, env, or_p); }, [&]() { return nullptr; });
    const auto p2 = al_if(al_is_null(s1), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_urange_k(c2, env, or_p); });
    const auto s2 = al_if((al_is_null(b1) && al_is_null(p2)), [&]() { return xa_air_rt_s_zero_cmp_sym(c2, env, or_p); }, [&]() { return nullptr; });
    const auto p1 = al_if(al_is_null(s2), [&]() { return nullptr; }, [&]() { return xa_air_rt_s_urange_k(c1, env, or_p); });
    if (!al_is_null(b1)) {
      return xa_air_rt_s_fuse_urange(al_tail(al_tail(cs)), env, or_p, al_cons(b1, acc));
    } else if ((!al_is_null(s1)) && (!al_is_null(p2)) && al_eq(s1, al_head(p2))) {
      return xa_air_rt_s_fuse_urange(
        al_tail(al_tail(cs)),
        env,
        or_p,
        al_cons(al_list(uop, s1, al_tail(p2)), acc)
      );
    } else if ((!al_is_null(s2)) && (!al_is_null(p1)) && al_eq(s2, al_head(p1))) {
      return xa_air_rt_s_fuse_urange(
        al_tail(al_tail(cs)),
        env,
        or_p,
        al_cons(al_list(uop, s2, al_tail(p1)), acc)
      );
    } else {
      return xa_air_rt_s_fuse_urange(al_tail(cs), env, or_p, al_cons(c1, acc));
    }
  }
}

/// Drops operands of a top-level `and` proven true (or `or` proven false) by `fs`, fuses signed range checks on pure
/// `i64` locals into unsigned `(u> e K)` / `(u<= e K)`, and simplifies `(>=|< a (+ b 1))` when `b + 1` cannot overflow.
[[nodiscard]] AlVal xa_air_rt_s_fold_cond(auto c, auto env, auto fs) {
  if (al_is_pair(c) && al_eq(al_head(c), al_sym("and")) && al_is_pair(al_tail(c))) {
    const auto c1 = xa_air_rt_s_fold_and(c, env, fs);
    if (al_is_pair(c1) && al_eq(al_head(c1), al_sym("and")) && al_is_pair(al_tail(c1))) {
      return xa_air_rt_s_fuse_urange(al_tail(c1), env, nullptr, nullptr);
    } else {
      return c1;
    }
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("or")) && al_is_pair(al_tail(c))) {
    const auto c1 = xa_air_rt_s_fold_or_loop(al_tail(c), env, fs, nullptr);
    if (al_is_pair(c1) && al_eq(al_head(c1), al_sym("or")) && al_is_pair(al_tail(c1))) {
      return xa_air_rt_s_fuse_urange(al_tail(c1), env, true, nullptr);
    } else {
      return c1;
    }
  } else if (al_truthy(xa_air_rt_s_form_p(c, int64_t{3})) &&
    (al_eq(al_head(c), al_sym(">=")) || al_eq(al_head(c), al_sym("<"))) &&
    al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, c), int64_t{3})) &&
    al_eq(al_head(al_nth(int64_t{2}, c)), al_sym("+")) &&
    al_is_sym(al_nth(int64_t{1}, al_nth(int64_t{2}, c))) &&
    al_equal(al_nth(int64_t{2}, al_nth(int64_t{2}, c)), int64_t{1}) &&
    al_truthy(xa_air_rt_s_prove(
      fs,
      al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, c))),
      xa_air_rt_s_zero(),
      int64_t{4294967295LL}
    ))) {
    return al_list(
      (al_eq(al_head(c), al_sym(">=")) ? al_sym(">") : al_sym("<=")),
      al_nth(int64_t{1}, c),
      al_nth(int64_t{1}, al_nth(int64_t{2}, c))
    );
  } else {
    return c;
  }
}

/// Walks `or` operands, skipping any proven false under `fs` and assuming each kept operand false for the rest.
[[nodiscard]] AlVal xa_air_rt_s_fold_or_loop(auto cs, auto env, auto fs, auto acc) {
  if (al_is_null(cs)) {
    if (al_is_null(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cons(al_sym("or"), al_reverse(acc));
    }
  } else if (al_is_null(al_tail(cs)) && al_is_null(acc)) {
    return al_head(cs);
  } else if (al_truthy(xa_air_rt_s_proven_p(al_list(al_sym("not"), al_head(cs)), env, fs))) {
    return xa_air_rt_s_fold_or_loop(al_tail(cs), env, fs, acc);
  } else {
    return xa_air_rt_s_fold_or_loop(
      al_tail(cs),
      env,
      xa_air_rt_s_cond_facts(al_head(cs), nullptr, env, fs),
      al_cons(al_head(cs), acc)
    );
  }
}

/// Combines `(or (< a 0) (< b K) rest...)` (`a`, `b` symbols, `1 <= K <= 4096`) into a single sign test
/// `(< (or (or a b) (- b K)) 0)`, sharing `xa-s-lim-0 = (- b K)` when `rest` checks `(> off (- b K))`.
/// Exact for all 64-bit signed `(a, b)` including `INT64_MIN`.
[[nodiscard]] AlVal xa_air_rt_s_emit_if_fused(auto c, auto then_s, auto else_s, auto has_else) {
  if (al_is_pair(c) &&
    al_eq(al_head(c), al_sym("or")) &&
    al_is_pair(al_tail(c)) &&
    al_is_pair(al_tail(al_tail(c)))) {
    const auto c1 = al_nth(int64_t{1}, c);
    const auto c2 = al_nth(int64_t{2}, c);
    const auto rest = al_tail(al_tail(al_tail(c)));
    if (al_truthy(xa_air_rt_s_form_p(c1, int64_t{3})) &&
      al_eq(al_head(c1), al_sym("<")) &&
      al_is_sym(al_nth(int64_t{1}, c1)) &&
      al_equal(al_nth(int64_t{2}, c1), int64_t{0}) &&
      al_truthy(xa_air_rt_s_form_p(c2, int64_t{3})) &&
      al_eq(al_head(c2), al_sym("<")) &&
      al_is_sym(al_nth(int64_t{1}, c2)) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_nth(int64_t{2}, c2);
        return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{1}) && (k <= int64_t{4096}));
      }())) {
      const auto a = al_nth(int64_t{1}, c1);
      const auto b = al_nth(int64_t{1}, c2);
      const auto k = al_nth(int64_t{2}, c2);
      if (al_is_pair(rest) &&
        al_is_null(al_tail(rest)) &&
        al_truthy(xa_air_rt_s_form_p(al_head(rest), int64_t{3})) &&
        al_eq(al_head(al_head(rest)), al_sym(">")) &&
        al_equal(al_nth(int64_t{2}, al_head(rest)), al_list(al_sym("-"), b, k))) {
        const auto lim = al_sym("xa-s-lim-0");
        const auto nc = al_list(
          al_sym("or"),
          al_list(
            al_sym("<"),
            al_list(al_sym("or"), al_list(al_sym("or"), a, b), lim),
            int64_t{0}
          ),
          al_list(al_sym(">"), al_nth(int64_t{1}, al_head(rest)), lim)
        );
        return al_list(
          al_sym("let"),
          al_list(al_list(lim, al_sym("i64"), al_list(al_sym("-"), b, k))),
          al_if(al_truthy(has_else), [&]() { return al_list(al_sym("if"), nc, then_s, else_s); }, [&]() { return al_list(al_sym("if"), nc, then_s); })
        );
      } else {
        const auto s_test = al_list(
          al_sym("<"),
          al_list(al_sym("or"), al_list(al_sym("or"), a, b), al_list(al_sym("-"), b, k)),
          int64_t{0}
        );
        const auto nc = al_if(al_is_null(rest), [&]() { return s_test; }, [&]() { return al_cons(al_sym("or"), al_cons(s_test, rest)); });
        if (al_truthy(has_else)) {
          return al_list(al_sym("if"), nc, then_s, else_s);
        } else {
          return al_list(al_sym("if"), nc, then_s);
        }
      }
    } else if (al_truthy(has_else)) {
      return al_list(al_sym("if"), c, then_s, else_s);
    } else {
      return al_list(al_sym("if"), c, then_s);
    }
  } else if (al_truthy(has_else)) {
    return al_list(al_sym("if"), c, then_s, else_s);
  } else {
    return al_list(al_sym("if"), c, then_s);
  }
}

/// True when worklist `wl` contains a `(continue)` outside any nested `while` loop (tail-recursive for Stage-0).
[[nodiscard]] AlVal xa_air_rt_s_has_continue_p(auto wl) {
  if (!al_is_pair(wl)) {
    return nullptr;
  } else {
    const auto f = al_head(wl);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("continue"))) {
      return true;
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("while"))) {
      return xa_air_rt_s_has_continue_p(al_tail(wl));
    } else if (al_is_pair(f)) {
      return xa_air_rt_s_has_continue_p(al_cons(al_head(f), al_cons(al_tail(f), al_tail(wl))));
    } else {
      return xa_air_rt_s_has_continue_p(al_tail(wl));
    }
  }
}

/// True when symbol `a` is proven equal to symbol `b` in bounds facts `fs` (or syntactically identical).
[[nodiscard]] AlVal xa_air_rt_s_sym_eq_p(auto a, auto b, auto fs) {
  return al_or(
    al_eq(a, b),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(a),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(b),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto an = al_str(a);
                const auto bn = al_str(b);
                return al_and(
                  xa_air_rt_s_prove(fs, an, bn, int64_t{0}),
                  [&]() -> AlVal {
                    return xa_air_rt_s_prove(fs, bn, an, int64_t{0});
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

/// Inverts a versioned fast loop `(while (<= v (- bound K)) body...)` into a single range guard plus bottom-tested loop
/// `(if (lens-test lens) slow (if (>= bound K) (let ((inv (- bound K))) (while 1 body... (if (> v inv) (break))))))`
/// whenever `v` is proven 0 on entry, `1 <= K <= 4096`, `bound` is invariant and non-wrapping for `bound - K`, and `body` has no `continue`.
[[nodiscard]] AlVal xa_air_rt_s_try_invert_versioned(auto lens, auto slow_hoisted, auto fast_stmt, auto fs, auto depth, auto assigned) {
  if (al_is_null(lens) ||
    (!al_is_pair(fast_stmt)) ||
    (!(al_eq(al_head(fast_stmt), al_sym("while"))))) {
    return nullptr;
  } else {
    const auto cond_e = al_nth(int64_t{1}, fast_stmt);
    const auto body = al_tail(al_tail(fast_stmt));
    if (al_truthy(xa_air_rt_s_form_p(cond_e, int64_t{3})) &&
      al_eq(al_head(cond_e), al_sym("<=")) &&
      al_is_sym(al_nth(int64_t{1}, cond_e)) &&
      al_truthy(xa_air_rt_s_form_p(al_nth(int64_t{2}, cond_e), int64_t{3})) &&
      al_eq(al_head(al_nth(int64_t{2}, cond_e)), al_sym("-")) &&
      al_is_sym(al_nth(int64_t{1}, al_nth(int64_t{2}, cond_e))) &&
      (!(al_truthy(xa_air_rt_in_list_p(al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, cond_e))), assigned)))) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_nth(int64_t{2}, al_nth(int64_t{2}, cond_e));
        const auto bs = al_nth(int64_t{1}, al_nth(int64_t{2}, cond_e));
        return al_and(
          al_is_int(k),
          [&]() -> AlVal {
            return al_and(
              (!al_is_f64(k)),
              [&]() -> AlVal {
                return al_and(
                  (k >= int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      (k <= int64_t{4096}),
                      [&]() -> AlVal {
                        return al_or(
                          xa_air_rt_s_sym_eq_any_p(bs, lens, fs),
                          [&]() -> AlVal {
                            return xa_air_rt_s_room_p(fs, al_str(bs), (int64_t{0} - k));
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
      }()) &&
      al_truthy([&]() -> AlVal {
        const auto vn = al_str(al_nth(int64_t{1}, cond_e));
        return al_and(
          xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), vn, int64_t{0}),
          [&]() -> AlVal {
            return xa_air_rt_s_prove(fs, vn, xa_air_rt_s_zero(), int64_t{0});
          }
        );
      }()) &&
      (!al_truthy(xa_air_rt_s_has_continue_p(body)))) {
      const auto v_sym = al_nth(int64_t{1}, cond_e);
      const auto bound_sym = al_nth(int64_t{1}, al_nth(int64_t{2}, cond_e));
      const auto k = al_nth(int64_t{2}, al_nth(int64_t{2}, cond_e));
      const auto inv_sym = al_sym(al_cat("xa-s-inv-", al_str(depth), "-0"));
      const auto bot_loop = al_cons(al_sym("while"), al_cons(sexp(al_sym("=="), int64_t{1}, int64_t{1}), al_append(body, al_list(al_list(al_sym("if"), al_list(al_sym(">"), v_sym, inv_sym), sexp(al_sym("break")))))));
      return al_list(
        al_sym("if"),
        xa_air_rt_s_lens_test(lens),
        slow_hoisted,
        al_list(
          al_sym("if"),
          al_list(al_sym(">="), bound_sym, k),
          al_list(
            al_sym("let"),
            al_list(al_list(inv_sym, al_sym("i64"), al_list(al_sym("-"), bound_sym, k))),
            bot_loop
          )
        )
      );
    } else {
      return nullptr;
    }
  }
}

/// Emit a versioned while loop, preferring bottom-tested single-guard inversion when eligible.
[[nodiscard]] AlVal xa_air_rt_s_emit_versioned(auto lens, auto slow, auto fast, auto fs, auto depth, auto assigned) {
  const auto slow_h = xa_air_rt_s_hoist_while(slow, assigned, depth);
  const auto inv = xa_air_rt_s_try_invert_versioned(lens, slow_h, fast, fs, depth, assigned);
  if (!al_is_null(inv)) {
    return inv;
  } else {
    return al_list(
      al_sym("if"),
      xa_air_rt_s_lens_test(lens),
      slow_h,
      xa_air_rt_s_hoist_while(fast, assigned, depth)
    );
  }
}

/// True when `op` is a single-value Typed Alien-S ISA expression intrinsic.
[[nodiscard]] AlVal xa_air_rt_s_isa_expr_p(auto op) {
  return xa_air_rt_in_list_p(
    op,
    sexp(
      al_sym("x64-in8"),
      al_sym("x64-in16"),
      al_sym("x64-in32"),
      al_sym("x64-rdmsr"),
      al_sym("x64-rdtsc"),
      al_sym("a64-mrs")
    )
  );
}

/// True when `op` is a void Typed Alien-S ISA statement intrinsic.
[[nodiscard]] AlVal xa_air_rt_s_isa_stmt_p(auto op) {
  return xa_air_rt_in_list_p(
    op,
    sexp(
      al_sym("x64-out8!"),
      al_sym("x64-out16!"),
      al_sym("x64-out32!"),
      al_sym("x64-wrmsr!"),
      al_sym("x64-hlt"),
      al_sym("a64-msr!"),
      al_sym("a64-wfi"),
      al_sym("a64-dc-cvac"),
      al_sym("a64-dc-civac"),
      al_sym("a64-dc-ivac"),
      al_sym("a64-ic-ivau"),
      al_sym("a64-dsb-sy"),
      al_sym("a64-dsb-ish"),
      al_sym("a64-dsb-ishst"),
      al_sym("a64-isb")
    )
  );
}

/// True when `op` is a multi-value Typed Alien-S ISA intrinsic bound via `let-mv`.
[[nodiscard]] AlVal xa_air_rt_s_isa_mv_p(auto op) {
  return xa_air_rt_in_list_p(
    op,
    sexp(
      al_sym("x64-cpuid"),
      al_sym("x64-rdrand"),
      al_sym("x64-rdseed"),
      al_sym("a64-rndr"),
      al_sym("a64-rndrrs"),
      al_sym("a64-hvc0"),
      al_sym("a64-smc0")
    )
  );
}

/// Validates an allowlisted AArch64 system register symbol for read (`"r"`) or write (`"w"`) access.
// local
[[nodiscard]] AlVal xa_air_rt_s_chk_sysreg(auto sym, auto dir) {
  const auto ok_sym = [&]() -> AlVal {
    if (al_is_sym(sym) && (!al_is_null(sym))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Alien-S: a64-mrs/a64-msr! expects a system register symbol"));
    }
  }();
  const auto nm = al_str(sym);
  const auto info = xa_air_a64_sysreg_info(nm);
  if (al_is_null(info)) {
    throw std::runtime_error(al_str(al_cat("Alien-S: disallowed or unknown AArch64 sysreg ", nm)));
  } else if (al_equal(dir, "r") && al_equal(al_nth(int64_t{1}, info), "wo")) {
    throw std::runtime_error(al_str(al_cat("Alien-S: cannot read write-only AArch64 sysreg ", nm)));
  } else if (al_equal(dir, "w") && al_equal(al_nth(int64_t{1}, info), "ro")) {
    throw std::runtime_error(al_str(al_cat("Alien-S: cannot write read-only AArch64 sysreg ", nm)));
  } else {
    return nm;
  }
}

/// Expands a list of `i64` ISA arguments left-to-right.
// local
[[nodiscard]] AlVal xa_air_rt_s_isa_args(auto xs, auto env, auto fs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_s_isa_args(
      al_tail(xs),
      env,
      fs,
      al_cons(xa_air_rt_s_expr(al_head(xs), al_sym("i64"), env, fs), acc)
    );
  }
}

/// Expands a single-value Typed Alien-S ISA expression into an Alien-S v2 `(isa ...)` form.
[[nodiscard]] AlVal xa_air_rt_s_expand_isa_expr(auto x, auto env, auto fs) {
  const auto op = al_head(x);
  const auto n = xa_list_len(x);
  if (al_eq(op, al_sym("a64-mrs")) && (n == int64_t{2})) {
    return al_list(al_sym("isa"), "a64-mrs", xa_air_rt_s_chk_sysreg(al_nth(int64_t{1}, x), "r"));
  } else if (al_eq(op, al_sym("x64-rdtsc")) && (n == int64_t{1})) {
    return al_list(al_sym("isa"), "x64-rdtsc");
  } else if (al_truthy(xa_air_rt_in_list_p(
      op,
      sexp(al_sym("x64-in8"), al_sym("x64-in16"), al_sym("x64-in32"), al_sym("x64-rdmsr"))
    )) &&
    (n == int64_t{2})) {
    return al_list(
      al_sym("isa"),
      al_str(op),
      xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Alien-S: wrong operand count for ISA intrinsic ", al_str(op))));
  }
}

/// Expands a void Typed Alien-S ISA statement into an Alien-S v2 `(isa-void ...)` form.
[[nodiscard]] AlVal xa_air_rt_s_expand_isa_stmt(auto x, auto env, auto fs) {
  const auto op = al_head(x);
  const auto n = xa_list_len(x);
  if (al_eq(op, al_sym("a64-msr!")) && (n == int64_t{3})) {
    return al_list(
      al_sym("isa-void"),
      "a64-msr",
      xa_air_rt_s_chk_sysreg(al_nth(int64_t{1}, x), "w"),
      xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs)
    );
  } else if (al_truthy(xa_air_rt_in_list_p(
      op,
      sexp(
        al_sym("x64-hlt"),
        al_sym("a64-wfi"),
        al_sym("a64-dsb-sy"),
        al_sym("a64-dsb-ish"),
        al_sym("a64-dsb-ishst"),
        al_sym("a64-isb")
      )
    )) &&
    (n == int64_t{1})) {
    return al_list(al_sym("isa-void"), al_str(op));
  } else if (al_truthy(xa_air_rt_in_list_p(
      op,
      sexp(
        al_sym("a64-dc-cvac"),
        al_sym("a64-dc-civac"),
        al_sym("a64-dc-ivac"),
        al_sym("a64-ic-ivau")
      )
    )) &&
    (n == int64_t{2})) {
    return al_list(
      al_sym("isa-void"),
      al_str(op),
      xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs)
    );
  } else if (al_truthy(xa_air_rt_in_list_p(
      op,
      sexp(
        al_sym("x64-out8!"),
        al_sym("x64-out16!"),
        al_sym("x64-out32!"),
        al_sym("x64-wrmsr!")
      )
    )) &&
    (n == int64_t{3})) {
    const auto kind = [&]() -> AlVal {
      if (al_eq(op, al_sym("x64-out8!"))) {
        return "x64-out8";
      } else if (al_eq(op, al_sym("x64-out16!"))) {
        return "x64-out16";
      } else if (al_eq(op, al_sym("x64-out32!"))) {
        return "x64-out32";
      } else {
        return "x64-wrmsr";
      }
    }();
    return al_list(
      al_sym("isa-void"),
      kind,
      xa_air_rt_s_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, fs),
      xa_air_rt_s_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, fs)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Alien-S: wrong operand count for ISA statement ", al_str(op))));
  }
}

/// Validates `(let-mv ((name i64) ...) ...)` binding slots, returning `(bindings body-env facts names)`.
// local
[[nodiscard]] AlVal xa_air_rt_s_mv_binds(auto bs, auto env, auto fs, auto seen, auto acc, auto names) {
  if (al_is_null(bs)) {
    return al_list(al_reverse(acc), env, fs, names);
  } else {
    const auto b = al_head(bs);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_s_form_p(b, int64_t{2})) &&
        al_eq(al_nth(int64_t{1}, b), al_sym("i64"))) {
        return true;
      } else {
        throw std::runtime_error(al_str("Alien-S: let-mv binding must be (name i64)"));
      }
    }();
    const auto nm = xa_air_rt_s_name(al_head(b));
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_is_null(xa_sb_get(nm, seen))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: duplicate let-mv binding ", nm)));
      }
    }();
    return xa_air_rt_s_mv_binds(
      al_tail(bs),
      xa_sb_put(nm, al_sym("i64"), env),
      xa_air_rt_s_elim(fs, nm),
      xa_sb_put(nm, true, seen),
      al_cons(al_list(al_head(b), al_sym("i64")), acc),
      al_cons(nm, names)
    );
  }
}

/// Expands `(let-mv ((name i64) ...) <mv-isa-form> body...)` into Alien-S v2 `let-mv` over `(isa ...)`.
[[nodiscard]] AlVal xa_air_rt_s_expand_let_mv(auto x, auto env, auto fs, auto brk) {
  const auto bs_raw = al_nth(int64_t{1}, x);
  const auto mve = al_nth(int64_t{2}, x);
  const auto body = al_tail(al_tail(al_tail(x)));
  [[maybe_unused]] const auto _ok = [&]() -> AlVal {
    if (al_is_pair(mve) &&
      al_truthy(xa_air_proper_list_p(mve)) &&
      al_truthy(xa_air_rt_s_isa_mv_p(al_head(mve)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Alien-S: let-mv expects a multi-value ISA intrinsic"));
    }
  }();
  const auto kind = al_str(al_head(mve));
  const auto info = xa_air_isa_info(kind);
  const auto nargs = al_nth(int64_t{1}, info);
  const auto ndsts = al_nth(int64_t{2}, info);
  [[maybe_unused]] const auto _aok = [&]() -> AlVal {
    if (xa_list_len(al_tail(mve)) == nargs) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Alien-S: wrong operand count for ", kind)));
    }
  }();
  [[maybe_unused]] const auto _dok = [&]() -> AlVal {
    if (xa_list_len(bs_raw) == ndsts) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Alien-S: wrong let-mv binding count for ", kind)));
    }
  }();
  const auto eargs = xa_air_rt_s_isa_args(al_tail(mve), env, fs, nullptr);
  const auto b = xa_air_rt_s_mv_binds(bs_raw, env, fs, AlMap{}, nullptr, nullptr);
  const auto r = xa_air_rt_s_stmts(
    body,
    al_nth(int64_t{1}, b),
    al_nth(int64_t{2}, b),
    brk,
    nullptr,
    nullptr
  );
  const auto names = al_nth(int64_t{3}, b);
  return al_list(
    al_cons(al_sym("let-mv"), al_cons(al_nth(int64_t{0}, b), al_cons(al_cons(al_sym("isa"), al_cons(kind, eargs)), al_nth(int64_t{0}, r)))),
    xa_air_rt_s_elim_all(al_nth(int64_t{1}, r), names),
    al_nth(int64_t{2}, r),
    xa_air_rt_s_brk_elim(al_nth(int64_t{3}, r), brk, names, nullptr)
  );
}

