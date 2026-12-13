// [Alien pure view (cpp) | 258 fns, 0 structs | 5 effectful]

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
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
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
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_wasm_ops_vars(auto ops, auto acc);
[[nodiscard]] AlVal xa_be_wasm_ops_brefs(auto ops, auto acc);
[[nodiscard]] AlVal xa_be_wasm_gc_scan_blks(auto blks, auto i, auto n, auto known, auto gc, auto cs);
[[nodiscard]] AlVal xa_be_wasm_gc_scan_insts(auto insts, auto i, auto n, auto known, auto gc, auto cs);
[[nodiscard]] AlVal xa_be_wasm_gc_scan_term(auto tm, auto known, auto gc, auto cs);
[[nodiscard]] AlVal xa_be_wasm_gc_add_callers(auto cs, auto nm, auto rev);
[[nodiscard]] AlVal xa_be_wasm_filter_vals(auto names, auto valtbl, auto acc);
[[nodiscard]] AlVal xa_be_wasm_gen_add(auto uses, auto kill, auto gen);
[[nodiscard]] AlVal xa_be_wasm_genkill_loop(auto insts, auto i, auto n, auto valtbl, auto gen, auto kill);
[[nodiscard]] AlVal xa_be_wasm_bidx_loop(auto blks, auto i, auto n, auto m);
[[nodiscard]] AlVal xa_be_wasm_blk_infos(auto blks, auto i, auto n, auto bidx, auto valtbl, auto acc);
[[nodiscard]] AlVal xa_be_wasm_names_to_idx(auto names, auto bidx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_kconst_uses_insts(auto insts, auto i, auto n, auto m);
[[nodiscard]] AlVal xa_be_wasm_kconst_count(auto names, auto m);
[[nodiscard]] AlVal xa_be_wasm_kconst_blks(auto blks, auto bi, auto nb, auto lvt, auto dm, auto uses, auto m);
[[nodiscard]] AlVal xa_be_wasm_kconst_insts(auto insts, auto i, auto n, auto lvt, auto dm, auto uses, auto m);
[[nodiscard]] AlVal xa_be_wasm_ssync_inter(auto ks, auto b, auto acc);
[[nodiscard]] AlVal xa_be_wasm_sync_lims(auto nbs, auto acc);
[[nodiscard]] AlVal xa_be_wasm_compact_stub_body(auto nm, auto mc);
[[nodiscard]] AlVal xa_be_wasm_fatal_stub_body(auto lbl, auto n, auto mc);
[[nodiscard]] AlVal xa_be_wasm_restore_state_body(auto mc);
[[nodiscard]] AlVal xa_be_wasm_host_return_body(auto mc);
[[nodiscard]] AlVal xa_be_wasm_reset_state_body(auto mc);
[[nodiscard]] AlVal xa_be_wasm_thunk_args(auto ptys, auto i, auto acc);
[[nodiscard]] AlVal xa_be_wasm_thunk_ret(auto rvt, auto acc);
[[nodiscard]] AlVal xa_be_wasm_gen_fx(auto np, auto n);
[[nodiscard]] AlVal xa_be_wasm_gen_locals();
[[nodiscard]] AlVal xa_be_wasm_q_intern_list(auto xs, auto mc);
[[nodiscard]] AlVal xa_be_wasm_init_gc_stress(auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_init_call_prog(auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_init_try(auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_init_catch(auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_o(auto mc, auto k);
[[nodiscard]] AlVal xa_be_wasm_helper_guard(auto sv, auto bt, auto body, auto dflt, auto mc);
[[nodiscard]] AlVal xa_be_wasm_exit_throw(auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_segments_loop(auto bs, auto pos, auto cur, auto cur_start, auto zrun, auto remaining, auto acc);
[[nodiscard]] AlVal xa_be_wasm_drop_n(auto xs, auto n);
[[nodiscard]] AlVal xa_be_wasm_ptypes(auto ps, auto acc);
[[nodiscard]] AlVal xa_be_wasm_debug_name(auto nm);
[[nodiscard]] AlVal xa_be_wasm_exp_specs(auto exps, auto acc);
[[nodiscard]] AlVal xa_be_wasm_import_types(auto imps, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_import_names(auto imps, auto acc);
[[nodiscard]] AlVal xa_be_wasm_iota_from(auto base, auto n, auto acc);
[[nodiscard]] AlVal xa_be_wasm_simd_fx_reds(auto t, auto vty, auto a, auto rops, auto k, auto acc);
[[nodiscard]] AlVal xa_be_wasm_simd_fx_widen(auto ts, auto td, auto slot, auto acc);
[[nodiscard]] AlVal xa_be_wasm_globals(auto memlim, auto ffi_base, auto ffi_limit, auto mc);

/// Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB).
[[nodiscard]] AlVal xa_be_wasm_tc_base() {
  return int64_t{4096};
}

/// Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi).
[[nodiscard]] AlVal xa_be_wasm_shadow_lo() {
  return int64_t{135168};
}

/// One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default.
[[nodiscard]] AlVal xa_be_wasm_shadow_hi(auto mc) {
  const auto sk = xa_be_wasm_o(mc, "stack-kib");
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return int64_t{36864};
  } else if (al_is_int(sk)) {
    return al_fx_add(xa_be_wasm_shadow_lo(), al_fx_mul(sk, int64_t{1024}));
  } else if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    return int64_t{331776};
  } else {
    return int64_t{1183744};
  }
}

/// Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack.
[[nodiscard]] AlVal xa_be_wasm_outbuf(auto mc) {
  return xa_be_wasm_shadow_hi(mc);
}

/// Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact).
[[nodiscard]] AlVal xa_be_wasm_outbuf_cap(auto mc) {
  if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    return int64_t{4096};
  } else {
    return int64_t{1048576};
  }
}

/// NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer).
[[nodiscard]] AlVal xa_be_wasm_lasterr(auto mc) {
  return (xa_be_wasm_outbuf(mc) + xa_be_wasm_outbuf_cap(mc));
}

/// Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result.
[[nodiscard]] AlVal xa_be_wasm_scratch(auto mc) {
  return (xa_be_wasm_lasterr(mc) + int64_t{4096});
}

/// Base address of the static data image (runtime + user data).
[[nodiscard]] AlVal xa_be_wasm_data_base(auto mc) {
  return (xa_be_wasm_scratch(mc) + int64_t{4096});
}

/// Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact).
[[nodiscard]] AlVal xa_be_wasm_ffi_size(auto mc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return int64_t{0};
  } else if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    return int64_t{65536};
  } else {
    return int64_t{4194304};
  }
}

/// Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB).
[[nodiscard]] AlVal xa_be_wasm_max_pages() {
  return int64_t{4096};
}

/// Global index of the heap pointer ($hp).
[[nodiscard]] AlVal xa_be_wasm_g_hp() {
  return int64_t{0};
}

/// Global index of the heap limit ($hl).
[[nodiscard]] AlVal xa_be_wasm_g_hl() {
  return int64_t{1};
}

/// Global index of the current shadow frame pointer ($fp, 0 = none).
[[nodiscard]] AlVal xa_be_wasm_g_fp() {
  return int64_t{2};
}

/// Global index of the shadow stack pointer ($ssp, lowest used byte).
[[nodiscard]] AlVal xa_be_wasm_g_ssp() {
  return int64_t{3};
}

/// Global index of the current closure ($clo, read by l.clo.self).
[[nodiscard]] AlVal xa_be_wasm_g_clo() {
  return int64_t{4};
}

/// Global index of the dynamic result count ($mvn, i32).
[[nodiscard]] AlVal xa_be_wasm_g_mvn() {
  return int64_t{5};
}

/// Global index of extra result register k (1..7).
[[nodiscard]] AlVal xa_be_wasm_g_mv(auto k) {
  return al_fx_add(int64_t{5}, k);
}

/// Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64).
[[nodiscard]] AlVal xa_be_wasm_g_memlim() {
  return int64_t{13};
}

/// Global index of the runtime-initialized flag ($inited, i32).
[[nodiscard]] AlVal xa_be_wasm_g_inited() {
  return int64_t{14};
}

/// Global index of the FFI arena bump pointer ($ffibrk, i64).
[[nodiscard]] AlVal xa_be_wasm_g_ffibrk() {
  return int64_t{15};
}

/// Global index of the FFI arena end ($ffiend, i64).
[[nodiscard]] AlVal xa_be_wasm_g_ffiend() {
  return int64_t{16};
}

/// Global index of the allocation stress flag (i32, off by default).
[[nodiscard]] AlVal xa_be_wasm_g_gc_stress() {
  return int64_t{17};
}

/// Global index of the number of collections requested by the stress flag.
[[nodiscard]] AlVal xa_be_wasm_g_gc_stress_count() {
  return int64_t{18};
}

/// Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
/// cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
/// previous activation.
[[nodiscard]] AlVal xa_be_wasm_g_act() {
  return int64_t{19};
}

/// Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none).
[[nodiscard]] AlVal xa_be_wasm_g_imp_rec() {
  return int64_t{20};
}

/// Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths.
[[nodiscard]] AlVal xa_be_wasm_g_lim(auto nb) {
  if (nb == int64_t{1}) {
    return int64_t{21};
  } else if (nb == int64_t{2}) {
    return int64_t{22};
  } else if (nb == int64_t{4}) {
    return int64_t{23};
  } else if (nb == int64_t{8}) {
    return int64_t{24};
  } else if (nb == int64_t{16}) {
    return int64_t{25};
  } else {
    return nullptr;
  }
}

/// Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)).
[[nodiscard]] AlVal xa_be_wasm_g_tsb() {
  return int64_t{26};
}

/// Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
/// noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
[[nodiscard]] AlVal xa_be_wasm_shadow_soft() {
  return al_fx_add(xa_be_wasm_shadow_lo(), int64_t{65536});
}

/// Absolute address of the with-arena depth TC slot (TC[65496]).
[[nodiscard]] AlVal xa_be_wasm_tc_arena_depth() {
  return al_fx_add(xa_be_wasm_tc_base(), int64_t{65496});
}

/// Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top).
[[nodiscard]] AlVal xa_be_wasm_tc_ffi_top() {
  return al_fx_add(xa_be_wasm_tc_base(), int64_t{70064});
}

/// Absolute address of the c-str scratch arena top offset (TC[70080]).
[[nodiscard]] AlVal xa_be_wasm_tc_cstr_top() {
  return al_fx_add(xa_be_wasm_tc_base(), int64_t{70080});
}

/// Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks).
[[nodiscard]] AlVal xa_be_wasm_tc_arena_save() {
  return al_fx_add(xa_be_wasm_tc_base(), int64_t{70088});
}

/// Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
/// top, $act} at offsets 0..40.
[[nodiscard]] AlVal xa_be_wasm_host_rec_size() {
  return int64_t{48};
}

/// Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output).
[[nodiscard]] AlVal xa_be_wasm_msg_oob() {
  return "LispError: Memory access out of bounds\n";
}

/// Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached.
[[nodiscard]] AlVal xa_be_wasm_msg_stk() {
  return "LispError: Stack overflow\n";
}

/// Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64.
[[nodiscard]] AlVal xa_be_wasm_clo_type() {
  return int64_t{0};
}

/// Type index of the empty () -> () signature (exception tags).
[[nodiscard]] AlVal xa_be_wasm_void_type() {
  return int64_t{1};
}

/// Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes).
[[nodiscard]] AlVal xa_be_wasm_exit_tag() {
  return int64_t{0};
}

/// Exception tag index used by catch-return / xa-try non-local exits.
[[nodiscard]] AlVal xa_be_wasm_nlx_tag() {
  return int64_t{1};
}

/// Round up to a multiple of a power-of-two alignment.
[[nodiscard]] AlVal xa_be_wasm_align(auto n, auto a) {
  return (al_div((n + (a - int64_t{1})), a) * a);
}

/// Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`).
[[nodiscard]] AlVal xa_be_wasm_mput(auto k, auto v, auto m) {
  return al_put(m, k, v);
}

/// Fetch a string-keyed entry from a persistent map context, or nil.
[[nodiscard]] AlVal xa_be_wasm_mg(auto m, auto k) {
  return al_get(m, k);
}

/// Prepend every element of a forward list onto a reversed accumulator.
[[nodiscard]] AlVal xa_be_wasm_revcat(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_wasm_revcat(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case.
// local
[[nodiscard]] AlVal xa_be_wasm_str_eqs(auto v, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_str_eqs(
      v,
      al_tail(ks),
      al_cons(al_list(al_sym("equal"), v, al_head(ks)), acc)
    );
  }
}

/// Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t).
// local
[[nodiscard]] AlVal xa_be_wasm_str_clauses(auto v, auto cls, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    const auto pat = al_head(cl);
    const auto body = al_tail(cl);
    if (al_is_sym(pat) && (al_eq(pat, true) || al_equal(al_string_downcase(al_str(pat)), "else"))) {
      return xa_be_wasm_str_clauses(v, al_tail(cls), al_cons(al_cons(true, body), acc));
    } else if (al_is_str(pat)) {
      return xa_be_wasm_str_clauses(
        v,
        al_tail(cls),
        al_cons(al_cons(al_list(al_sym("equal"), v, pat), body), acc)
      );
    } else if (al_is_pair(pat) && al_is_null(al_tail(pat)) && al_is_str(al_head(pat))) {
      return xa_be_wasm_str_clauses(
        v,
        al_tail(cls),
        al_cons(al_cons(al_list(al_sym("equal"), v, al_head(pat)), body), acc)
      );
    } else if (al_is_pair(pat)) {
      return xa_be_wasm_str_clauses(
        v,
        al_tail(cls),
        al_cons(al_cons(al_cons(al_sym("or"), xa_be_wasm_str_eqs(v, pat, nullptr)), body), acc)
      );
    } else {
      throw std::runtime_error(al_str("xa-be-wasm-str-case: invalid key pattern"));
    }
  }
}

/// Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation.
// macro
[[nodiscard]] AlVal xa_be_wasm_str_case(auto v, const std::vector<AlVal>& clauses) {
  if (al_is_sym(v) && (!al_is_null(v)) && (!(al_eq(v, true)))) {
    return al_cons(al_sym("cond"), xa_be_wasm_str_clauses(v, clauses, nullptr));
  } else {
    const auto sv = al_quasiquote(al_sym("v#"));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_unquote(sv), al_unquote(v))),
      al_unquote(al_cons(al_sym("cond"), xa_be_wasm_str_clauses(sv, clauses, nullptr)))
    ));
  }
}

/// Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged.
// local
[[nodiscard]] AlVal xa_be_wasm_asm_step(auto form) {
  if (al_is_sym(form) && (!al_is_null(form)) && (!(al_eq(form, true)))) {
    return al_list(form);
  } else if (al_is_pair(form) && al_is_sym(al_head(form))) {
    const auto h = al_string_downcase(al_str(al_head(form)));
    const auto a = al_tail(form);
    return xa_be_wasm_str_case(
      h,
      "lget"(al_list(al_cons(al_sym("xa-obj-wasm-local-get"), a))),
      "lset"(al_list(al_cons(al_sym("xa-obj-wasm-local-set"), a))),
      "ltee"(al_list(al_cons(al_sym("xa-obj-wasm-local-tee"), a))),
      "gget"(al_list(al_cons(al_sym("xa-obj-wasm-global-get"), a))),
      "gset"(al_list(al_cons(al_sym("xa-obj-wasm-global-set"), a))),
      "i32"(al_list(al_cons(al_sym("xa-obj-wasm-i32-const"), a))),
      "i64"(al_list(al_cons(al_sym("xa-obj-wasm-i64-const"), a))),
      "f64b"(al_list(al_cons(al_sym("xa-obj-wasm-f64-const-bits"), a))),
      "op"(al_list(al_cons(al_sym("xa-obj-wasm-op"), a))),
      "mem"(al_list(al_cons(al_sym("xa-obj-wasm-mem"), a))),
      "call"(al_list(al_cons(al_sym("xa-obj-wasm-call"), a))),
      "call-fn"(al_list(
        al_list(
          al_sym("xa-obj-wasm-call"),
          al_list(al_sym("xa-be-wasm-fidx"), al_head(a), al_head(al_tail(a)))
        )
      )),
      "rcall"(al_list(al_cons(al_sym("xa-be-wasm-rcall"), a))),
      "icall"(al_list(al_cons(al_sym("xa-obj-wasm-call-indirect"), a))),
      "ricall"(al_list(al_cons(al_sym("xa-be-wasm-ricall"), a))),
      "if"(al_list(al_cons(al_sym("xa-obj-wasm-if"), a))),
      "else"(al_list(sexp(al_sym("xa-obj-wasm-else")))),
      "end"(al_list(sexp(al_sym("xa-obj-wasm-end")))),
      "br"(al_list(al_cons(al_sym("xa-obj-wasm-br"), a))),
      "drop"(al_list(sexp(al_sym("xa-obj-wasm-drop")))),
      "ret"(al_list(sexp(al_sym("xa-obj-wasm-return")))),
      "unreach"(al_list(sexp(al_sym("xa-obj-wasm-unreachable")))),
      "select"(al_list(sexp(al_sym("xa-obj-wasm-select")))),
      "try"(al_list(al_cons(al_sym("xa-obj-wasm-try"), a))),
      "catch"(al_list(al_cons(al_sym("xa-obj-wasm-catch"), a))),
      "catch-all"(al_list(sexp(al_sym("xa-obj-wasm-catch-all")))),
      "rethrow"(al_list(al_cons(al_sym("xa-obj-wasm-rethrow"), a))),
      "throw"(al_list(al_cons(al_sym("xa-obj-wasm-throw"), a))),
      "mcopy"(al_list(sexp(al_sym("xa-obj-wasm-memory-copy")))),
      "mfill"(al_list(sexp(al_sym("xa-obj-wasm-memory-fill")))),
      "msize"(al_list(sexp(al_sym("xa-obj-wasm-memory-size")))),
      "mgrow"(al_list(sexp(al_sym("xa-obj-wasm-memory-grow")))),
      "trap-if"(al_list(
        sexp(al_sym("xa-obj-wasm-if"), int64_t{64}),
        al_list(
          al_sym("xa-obj-wasm-call"),
          al_list(al_sym("xa-be-wasm-fidx"), al_head(a), al_head(al_tail(a)))
        ),
        sexp(al_sym("xa-obj-wasm-unreachable")),
        sexp(al_sym("xa-obj-wasm-end"))
      )),
      else_(al_list(form))
    );
  } else {
    throw std::runtime_error(al_str("xa-be-wasm-asm: invalid instruction form"));
  }
}

/// Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps.
// local
[[nodiscard]] AlVal xa_be_wasm_asm_steps(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_asm_steps(
      al_tail(ops),
      xa_be_wasm_revcat(xa_be_wasm_asm_step(al_head(ops)), acc)
    );
  }
}

/// Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>.
// macro
[[nodiscard]] AlVal xa_be_wasm_asm(auto acc, const std::vector<AlVal>& ops) {
  return al_cons(al_sym("->>"), al_cons(acc, xa_be_wasm_asm_steps(ops, nullptr)));
}

/// Append a reversed-accumulator fragment (newest first) onto another reversed accumulator.
[[nodiscard]] AlVal xa_be_wasm_acc_append(auto frag_rev, auto acc) {
  return xa_be_wasm_revcat(al_reverse(frag_rev), acc);
}

/// Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128).
[[nodiscard]] AlVal xa_be_wasm_vt(auto ty) {
  const auto s = [&]() -> AlVal {
    if (al_is_str(ty)) {
      return ty;
    } else if (al_is_sym(ty)) {
      return al_str(ty);
    } else if (al_is_pair(ty)) {
      return "vec";
    } else {
      return "val";
    }
  }();
  if (al_equal(s, "f64")) {
    return int64_t{124};
  } else if (al_equal(s, "f32")) {
    return int64_t{125};
  } else if (al_equal(s, "b1")) {
    return int64_t{127};
  } else if (al_equal(s, "vec")) {
    return int64_t{123};
  } else {
    return int64_t{126};
  }
}

/// Normalize an AIR type to a plain string name ("vec" for SIMD vector types).
[[nodiscard]] AlVal xa_be_wasm_tyname(auto ty) {
  if (al_is_str(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    return al_str(ty);
  } else if (al_is_pair(ty)) {
    return "vec";
  } else {
    return "val";
  }
}

/// Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals).
[[nodiscard]] AlVal xa_be_wasm_res_vts(auto rets) {
  if (al_is_null(rets)) {
    return nullptr;
  } else {
    return al_list(xa_be_wasm_vt(al_head(rets)));
  }
}

/// Map an AIR parameter list ((name type facts) ...) to wasm valtypes.
[[nodiscard]] AlVal xa_be_wasm_param_vts(auto params, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_param_vts(
      al_tail(params),
      al_cons(xa_be_wasm_vt(xa_air_v_param_type(al_head(params))), acc)
    );
  }
}

/// Return a list of n copies of x.
[[nodiscard]] AlVal xa_be_wasm_repeat(auto x, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_wasm_repeat(x, al_fx_sub(n, int64_t{1}), al_cons(x, acc));
  }
}

/// Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout).
[[nodiscard]] AlVal xa_be_wasm_addr64(auto lbl, auto addend, auto acc) {
  return al_cons(al_list(al_sym("a64"), lbl, addend), acc);
}

/// Push an address placeholder for data label `lbl` + `addend` as an `i32.const`.
[[nodiscard]] AlVal xa_be_wasm_addr32(auto lbl, auto addend, auto acc) {
  return al_cons(al_list(al_sym("a32"), lbl, addend), acc);
}

/// Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
/// `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
[[nodiscard]] AlVal xa_be_wasm_resolve_body(auto rev, auto amap, auto thunks, auto out) {
  if (al_is_null(rev)) {
    return out;
  } else {
    const auto x = al_head(rev);
    if (al_is_pair(x) && (al_eq(al_head(x), al_sym("a64")) || al_eq(al_head(x), al_sym("a32")))) {
      const auto lbl = al_nth(int64_t{1}, x);
      const auto a = al_get(amap, lbl);
      (void)([&]() -> AlVal {
        if (al_is_null(a)) {
          throw std::runtime_error(al_str(al_cat("xa-be-wasm: unresolved data label ", al_str(lbl))));
        } else {
          return true;
        }
      }());
      const auto v = (a + al_nth(int64_t{2}, x));
      const auto bs = al_if(al_eq(al_head(x), al_sym("a64")), [&]() { return xa_obj_wasm_i64_const(v, nullptr); }, [&]() { return xa_obj_wasm_i32_const(v, nullptr); });
      return xa_be_wasm_resolve_body(al_tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out));
    } else if (al_is_pair(x) && al_eq(al_head(x), al_sym("tslot"))) {
      const auto fnm = al_nth(int64_t{1}, x);
      const auto sl = al_if(al_is_null(thunks), [&]() { return nullptr; }, [&]() { return al_get(thunks, fnm); });
      (void)([&]() -> AlVal {
        if (al_is_null(sl)) {
          throw std::runtime_error(al_str(al_cat("xa-be-wasm: unresolved thunk slot ", al_str(fnm))));
        } else {
          return true;
        }
      }());
      const auto bs = xa_obj_wasm_i64_const(sl, nullptr);
      return xa_be_wasm_resolve_body(al_tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out));
    } else {
      return xa_be_wasm_resolve_body(al_tail(rev), amap, thunks, al_cons(x, out));
    }
  }
}

/// Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs).
[[nodiscard]] AlVal xa_be_wasm_intrinsic_sigs(auto m) {
  [[maybe_unused]] const auto _x_th_1 = m;
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put("rt_wasm_memory_size", al_list("i64"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put("rt_wasm_memory_grow", al_list("i64"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_sb_put("rt_wasm_host_write", al_list("i64"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_sb_put("rt_wasm_host_read", al_list("i64"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_sb_put("rt_wasm_host_exit", nullptr, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_sb_put("rt_wasm_clock_ns", al_list("i64"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_sb_put("rt_wasm_wall_ns", al_list("i64"), _x_th_7);
  return xa_sb_put("rt_wasm_stack_trap", nullptr, _x_th_8);
}

/// Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers.
[[nodiscard]] AlVal xa_be_wasm_rt_sys_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_mmap",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("len"), al_sym("i64")),
        sexp(al_sym("prot"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fd"), int64_t{-1}),
        sexp(al_sym("ret"), int64_t{-19})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("len"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("len"), int64_t{1073741824}),
        sexp(al_sym("ret"), int64_t{-12})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("len"), int64_t{4095}), int64_t{-4096})
          ),
          sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_mm_free")),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("prev")),
              int64_t{0}
            )
          ),
          sexp(al_sym("bc"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_mm_brk")),
          sexp(
            al_sym("top"),
            al_sym("i64"),
            sexp(al_sym("shl"), sexp(al_sym("call"), "rt_wasm_memory_size"), int64_t{16})
          ),
          sexp(al_sym("zl"), al_sym("i64"), al_sym("sz"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("u<"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
              al_sym("sz")
            )
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("brk"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bc")), int64_t{0})
              ),
              sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("brk"), al_sym("sz")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>"), al_sym("need"), al_sym("top")),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_wasm_memory_grow",
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("-"), sexp(al_sym("+"), al_sym("need"), int64_t{65535}), al_sym("top")),
                      int64_t{16}
                    )
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("bc")),
              int64_t{0},
              al_sym("need")
            ),
            sexp(
              al_sym("set!"),
              al_sym("zl"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("need"), al_sym("top")),
                al_sym("sz"),
                sexp(al_sym("-"), al_sym("top"), al_sym("brk"))
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("brk"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("csz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              ),
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("csz"), al_sym("sz")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("sz")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rem")),
                  int64_t{0},
                  al_sym("nxt")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rem")),
                  int64_t{8},
                  sexp(al_sym("-"), al_sym("csz"), al_sym("sz"))
                ),
                sexp(al_sym("set!"), al_sym("nxt"), al_sym("rem"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("prev")),
              int64_t{0},
              al_sym("nxt")
            )
          )
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), al_sym("cur")),
          int64_t{0},
          al_sym("zl")
        ),
        sexp(al_sym("ret"), al_sym("cur"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_munmap",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("len"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bc"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_mm_brk")),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("addr"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("len"), int64_t{4095}), int64_t{-4096})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("len"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("addr"), int64_t{4095}), int64_t{0}),
            sexp(al_sym("<"), al_sym("addr"), sexp(al_sym("sym-addr"), "rt_wasm_mmap_base")),
            sexp(
              al_sym("u>"),
              al_sym("end"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bc")), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), int64_t{-22})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_wasm_fl_put",
          sexp(al_sym("sym-addr"), "rt_wasm_mm_free"),
          al_sym("addr"),
          al_sym("end"),
          al_sym("bc")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_fl_put",
      sexp(
        sexp(al_sym("head"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("bc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pp"), al_sym("i64"), al_sym("head")),
          sexp(al_sym("p"), al_sym("i64"), al_sym("head")),
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("head")),
              int64_t{0}
            )
          ),
          sexp(al_sym("a"), al_sym("i64"), al_sym("h"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("u<"),
            sexp(al_sym("-"), al_sym("c"), int64_t{1}),
            sexp(al_sym("-"), al_sym("h"), int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("pp"), al_sym("p")),
          sexp(al_sym("set!"), al_sym("p"), al_sym("c")),
          sexp(
            al_sym("set!"),
            al_sym("c"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pe"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("p"), al_sym("head")),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  al_sym("p"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("pe"), al_sym("h")),
              sexp(
                al_sym("u<"),
                sexp(al_sym("-"), al_sym("c"), int64_t{1}),
                sexp(al_sym("-"), al_sym("end"), int64_t{1})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), al_sym("end")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("end"),
                sexp(
                  al_sym("+"),
                  al_sym("c"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{8})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pe"), al_sym("h")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("h")),
                int64_t{8},
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("a"), al_sym("p")),
              sexp(al_sym("set!"), al_sym("p"), al_sym("pp"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("bc"), int64_t{0}),
              sexp(
                al_sym("=="),
                al_sym("end"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bc")), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("bc")),
              int64_t{0},
              al_sym("a")
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("a")),
                int64_t{0},
                al_sym("c")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("a")),
                int64_t{8},
                sexp(al_sym("-"), al_sym("end"), al_sym("a"))
              ),
              sexp(al_sym("set!"), al_sym("c"), al_sym("a"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            al_sym("c")
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_write",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(al_sym("tailcall"), "rt_wasm_host_write", al_sym("fd"), al_sym("buf"), al_sym("n"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_read",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(al_sym("tailcall"), "rt_wasm_host_read", al_sym("fd"), al_sym("buf"), al_sym("n"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_exit_group",
      sexp(sexp(al_sym("code"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_wasm_host_exit", al_sym("code")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_exit",
      sexp(sexp(al_sym("code"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_wasm_host_exit", al_sym("code")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sys_clock_gettime",
      sexp(sexp(al_sym("clk"), al_sym("i64")), sexp(al_sym("ts"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_wasm_clock_ns", al_sym("clk"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ns"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("ns"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{0},
          sexp(al_sym("udiv"), al_sym("ns"), int64_t{1000000000})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{8},
          sexp(al_sym("urem"), al_sym("ns"), int64_t{1000000000})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_retguard",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("code"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7})),
          sexp(
            al_sym("kd"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("v"))
            ),
            sexp(al_sym("call-void"), "rt_err_i64_val", al_sym("w")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{2}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{216}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{3}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{4}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{5}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{6}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("w"), int64_t{7}),
              sexp(al_sym("=="), al_sym("tg"), int64_t{1})
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{7}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("kd"), int64_t{104}),
              sexp(al_sym("=="), al_sym("kd"), int64_t{120}),
              sexp(al_sym("=="), al_sym("kd"), int64_t{152})
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{168}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{9}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{10}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{200}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{11}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{72}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{12}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{136}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{13}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{56}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{14}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{88}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{15}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{184}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{16}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{248}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{17}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
              sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
              sexp(al_sym("=="), al_sym("kd"), int64_t{216})
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{18}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{19}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{176}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{20}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{120}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{21}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{152}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{22}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{64}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("code"), int64_t{23}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kd"), int64_t{96}),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(al_sym("call-void"), "rt_err_type"),
        sexp(al_sym("ret"), al_sym("v"))
      )
    )
  );
}

/// Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks.
[[nodiscard]] AlVal xa_be_wasm_rt_override_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit_raw",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{266240})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{266240})
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_time_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("call"), "rt_wasm_clock_ns", int64_t{1}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ns"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("ns"), int64_t{3}), int64_t{3}),
            al_sym("ns")
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ns"), int64_t{3}))
          )
        ),
        sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("ns"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_wall_seconds",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("call"), "rt_wasm_wall_ns"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ns"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sec"),
              al_sym("i64"),
              sexp(al_sym("sdiv"), al_sym("ns"), int64_t{1000000000})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("sec"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}), int64_t{3}),
                al_sym("sec")
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_print_backtrace",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_fatal_str",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_err_pfx")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
      sexp(al_sym("call-void"), "rt_fatal_nl", al_sym("msg")),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_init_fsgsbase",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sigaction_ign_pipe",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_init_main_stk",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_main_stk_limit")),
        int64_t{0},
        int64_t{266240}
      ),
      sexp(al_sym("tc-store"), al_sym("stack-limit"), int64_t{266240}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sb_stack_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_wasm_stack_trap"),
      sexp(al_sym("ret"))
    )
  );
}

/// Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc.
[[nodiscard]] AlVal xa_be_wasm_op_vars(auto op, auto acc) {
  if (!al_is_pair(op)) {
    return acc;
  } else if (al_eq(al_head(op), al_sym("var"))) {
    return al_cons(al_nth(int64_t{1}, op), acc);
  } else if (al_eq(al_head(op), al_sym("blk-ref"))) {
    return xa_be_wasm_ops_vars(al_nth(int64_t{2}, op), acc);
  } else if (al_is_sym(al_head(op))) {
    return xa_be_wasm_ops_vars(al_tail(op), acc);
  } else {
    return xa_be_wasm_ops_vars(op, acc);
  }
}

/// Collect SSA variable names referenced by a list of operands.
[[nodiscard]] AlVal xa_be_wasm_ops_vars(auto ops, auto acc) {
  if (!al_is_pair(ops)) {
    return acc;
  } else {
    return xa_be_wasm_ops_vars(al_tail(ops), xa_be_wasm_op_vars(al_head(ops), acc));
  }
}

/// Collect block-ref target names reachable from an operand tree onto acc.
[[nodiscard]] AlVal xa_be_wasm_op_brefs(auto op, auto acc) {
  if (!al_is_pair(op)) {
    return acc;
  } else if (al_eq(al_head(op), al_sym("blk-ref"))) {
    return al_cons(al_nth(int64_t{1}, op), acc);
  } else if (al_eq(al_head(op), al_sym("var"))) {
    return acc;
  } else if (al_is_sym(al_head(op))) {
    return xa_be_wasm_ops_brefs(al_tail(op), acc);
  } else {
    return xa_be_wasm_ops_brefs(op, acc);
  }
}

/// Collect block-ref target names from a list of operands.
[[nodiscard]] AlVal xa_be_wasm_ops_brefs(auto ops, auto acc) {
  if (!al_is_pair(ops)) {
    return acc;
  } else {
    return xa_be_wasm_ops_brefs(al_tail(ops), xa_be_wasm_op_brefs(al_head(ops), acc));
  }
}

/// Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable).
[[nodiscard]] AlVal xa_be_wasm_term_succs(auto tm) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    return al_reverse(xa_be_wasm_ops_brefs(xa_air_term_args(tm), nullptr));
  }
}

/// Return the AIR type string of a value name from the function value table (defaults to "val").
[[nodiscard]] AlVal xa_be_wasm_vty(auto name, auto valtbl) {
  const auto e = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, name); });
  if (al_is_null(e)) {
    return "val";
  } else {
    return xa_be_wasm_tyname(al_nth(int64_t{1}, e));
  }
}

/// Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`).
[[nodiscard]] AlVal xa_be_wasm_val_p(auto name, auto valtbl) {
  const auto e = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, name); });
  return (al_equal(al_if(al_is_null(e), [&]() { return "val"; }, [&]() { return xa_be_wasm_tyname(al_nth(int64_t{1}, e)); }), "val") &&
    (!(al_is_pair(e) &&
      (al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, e), "fix")) ||
        al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, e), "nogc-imm"))))));
}

/// Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list).
[[nodiscard]] AlVal xa_be_wasm_rt_nogc_p(auto nm) {
  return al_or(
    ((al_len(nm) >= int64_t{8}) &&
      al_equal(al_sub(nm, int64_t{0}, int64_t{8}), "rt_wasm_") &&
      (!(al_equal(nm, "rt_wasm_retguard"))) &&
      (!(al_equal(nm, "rt_wasm_f64_from_num")))),
    [&]() -> AlVal {
      return al_or(al_equal(nm, "rt_rem_slot"), [&]() -> AlVal { return xa_be_a64_rt_nogc_p(nm); });
    }
  );
}

/// Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
/// the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
[[nodiscard]] AlVal xa_be_wasm_safepoint_p(auto ins, auto ng) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
    (!(al_is_null(al_get(ng, xa_air_v_callee_name(args)))))) {
    return nullptr;
  } else if (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "h.arena.enter") ||
    al_equal(op, "h.arena.exit")) {
    return true;
  } else if (al_equal(op, "h.clo.new")) {
    return (xa_list_len(args) > int64_t{1});
  } else if (al_equal(op, "call.rt")) {
    const auto nm = xa_air_v_callee_name(args);
    return (!(al_is_str(nm) && al_truthy(xa_be_wasm_rt_nogc_p(nm))));
  } else {
    return nullptr;
  }
}

/// Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
/// that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
[[nodiscard]] AlVal xa_be_wasm_gc_scan_fn(auto f, auto known) {
  const auto blks = xa_air_fn_blocks(f);
  return xa_be_wasm_gc_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), known, nullptr, nullptr);
}

/// Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn.
[[nodiscard]] AlVal xa_be_wasm_gc_scan_blks(auto blks, auto i, auto n, auto known, auto gc, auto cs) {
  if (i >= n) {
    return al_cons(gc, cs);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto r = xa_be_wasm_gc_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), known, gc, cs);
    const auto tr = xa_be_wasm_gc_scan_term(xa_air_blk_term(b), known, al_head(r), al_tail(r));
    return xa_be_wasm_gc_scan_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      known,
      al_head(tr),
      al_tail(tr)
    );
  }
}

/// Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it.
[[nodiscard]] AlVal xa_be_wasm_gc_call(auto nm, auto rt_p, auto known, auto gc, auto cs) {
  if (!al_is_str(nm)) {
    return al_cons(true, cs);
  } else if (al_truthy(rt_p) && al_truthy(xa_be_wasm_rt_nogc_p(nm))) {
    return al_cons(gc, cs);
  } else if (!(al_is_null(al_get(known, nm)))) {
    return al_cons(gc, al_cons(nm, cs));
  } else {
    return al_cons(true, cs);
  }
}

/// Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn.
[[nodiscard]] AlVal xa_be_wasm_gc_scan_insts(auto insts, auto i, auto n, auto known, auto gc, auto cs) {
  if (i >= n) {
    return al_cons(gc, cs);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto r = [&]() -> AlVal {
      if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        return xa_be_wasm_gc_call(
          xa_air_v_callee_name(xa_air_inst_args(ins)),
          al_equal(op, "call.rt"),
          known,
          gc,
          cs
        );
      } else if (al_truthy(xa_be_wasm_safepoint_p(ins, AlMap{}))) {
        return al_cons(true, cs);
      } else {
        return al_cons(gc, cs);
      }
    }();
    return xa_be_wasm_gc_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      known,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
/// returns, branches and traps (which never resume a wasm caller frame) do not.
[[nodiscard]] AlVal xa_be_wasm_gc_scan_term(auto tm, auto known, auto gc, auto cs) {
  const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
    const auto r = xa_be_wasm_gc_call(
      xa_air_v_callee_name(xa_air_term_args(tm)),
      al_equal(op, "tailcall.rt"),
      known,
      gc,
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
    return al_cons(gc, cs);
  } else if (al_equal(op, "ret") || al_equal(op, "ret.u")) {
    return al_cons(al_or(
      gc,
      [&]() -> AlVal {
        return (!al_is_null(xa_be_wasm_retguard(xa_air_term_attrs(tm))));
      }
    ), cs);
  } else {
    return al_cons(true, cs);
  }
}

/// Name -> t map of the given AIR functions.
[[nodiscard]] AlVal xa_be_wasm_fn_name_set(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    return xa_be_wasm_fn_name_set(al_tail(fns), al_put(m, xa_air_fn_name(al_head(fns)), true));
  }
}

/// Scan every function: (seed-gc-names . callee->callers map).
[[nodiscard]] AlVal xa_be_wasm_gc_summaries(auto fns, auto known, auto seeds, auto rev) {
  if (al_is_null(fns)) {
    return al_cons(seeds, rev);
  } else {
    const auto nm = xa_air_fn_name(al_head(fns));
    const auto r = xa_be_wasm_gc_scan_fn(al_head(fns), known);
    return xa_be_wasm_gc_summaries(
      al_tail(fns),
      known,
      al_if(al_truthy(al_head(r)), [&]() { return al_cons(nm, seeds); }, [&]() { return seeds; }),
      xa_be_wasm_gc_add_callers(al_tail(r), nm, rev)
    );
  }
}

/// List stored under key k of map m (nil when absent).
[[nodiscard]] AlVal xa_be_wasm_mg_list(auto m, auto k) {
  const auto v = al_get(m, k);
  if (al_is_null(v)) {
    return nullptr;
  } else {
    return v;
  }
}

/// Record nm as a caller of each callee in cs.
[[nodiscard]] AlVal xa_be_wasm_gc_add_callers(auto cs, auto nm, auto rev) {
  if (al_is_null(cs)) {
    return rev;
  } else {
    return xa_be_wasm_gc_add_callers(
      al_tail(cs),
      nm,
      al_put(rev, al_head(cs), al_cons(nm, xa_be_wasm_mg_list(rev, al_head(cs))))
    );
  }
}

/// Mark the worklist names and, transitively, all their callers as able to collect.
[[nodiscard]] AlVal xa_be_wasm_gc_close(auto work, auto rev, auto gcs) {
  if (al_is_null(work)) {
    return gcs;
  } else if (!(al_is_null(al_get(gcs, al_head(work))))) {
    return xa_be_wasm_gc_close(al_tail(work), rev, gcs);
  } else {
    return xa_be_wasm_gc_close(
      xa_append_fast(xa_be_wasm_mg_list(rev, al_head(work)), al_tail(work)),
      rev,
      al_put(gcs, al_head(work), true)
    );
  }
}

/// Known functions outside the collecting set.
[[nodiscard]] AlVal xa_be_wasm_gc_complement(auto fns, auto gcs, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else if (!(al_is_null(al_get(gcs, xa_air_fn_name(al_head(fns)))))) {
    return xa_be_wasm_gc_complement(al_tail(fns), gcs, m);
  } else {
    return xa_be_wasm_gc_complement(
      al_tail(fns),
      gcs,
      al_put(m, xa_air_fn_name(al_head(fns)), true)
    );
  }
}

/// Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
/// path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
/// a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
[[nodiscard]] AlVal xa_be_wasm_nogc_set(auto fns) {
  const auto known = xa_be_wasm_fn_name_set(fns, AlMap{});
  const auto sm = xa_be_wasm_gc_summaries(fns, known, nullptr, AlMap{});
  return xa_be_wasm_gc_complement(
    fns,
    xa_be_wasm_gc_close(al_head(sm), al_tail(sm), AlMap{}),
    AlMap{}
  );
}

/// Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating.
[[nodiscard]] AlVal xa_be_wasm_post_uses(auto ins, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "h.clo.new")) {
    return xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(al_tail(args), nullptr), valtbl, nullptr);
  } else if (al_equal(op, "l.alloc.fill")) {
    return xa_be_wasm_filter_vals(
      xa_be_wasm_ops_vars(al_tail(al_tail(args)), nullptr),
      valtbl,
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Keep only val-typed names from a list.
[[nodiscard]] AlVal xa_be_wasm_filter_vals(auto names, auto valtbl, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if (al_truthy(xa_be_wasm_val_p(al_head(names), valtbl))) {
    return xa_be_wasm_filter_vals(al_tail(names), valtbl, al_cons(al_head(names), acc));
  } else {
    return xa_be_wasm_filter_vals(al_tail(names), valtbl, acc);
  }
}

/// Add a list of names to a set map.
[[nodiscard]] AlVal xa_be_wasm_set_add_list(auto names, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xa_be_wasm_set_add_list(al_tail(names), al_put(m, al_head(names), true));
  }
}

/// Remove a list of names from a set map.
[[nodiscard]] AlVal xa_be_wasm_set_del_list(auto names, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xa_be_wasm_set_del_list(al_tail(names), al_del(m, al_head(names)));
  }
}

/// Union of set maps b into a.
[[nodiscard]] AlVal xa_be_wasm_set_union(auto a, auto b) {
  return xa_be_wasm_set_add_list(al_map_keys(b), a);
}

/// Names of an instruction's destinations.
[[nodiscard]] AlVal xa_be_wasm_dst_names(auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_dst_names(al_tail(dsts), al_cons(xa_air_v_dst_name(al_head(dsts)), acc));
  }
}

/// Names of a block's parameters.
[[nodiscard]] AlVal xa_be_wasm_param_names(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_param_names(al_tail(ps), al_cons(xa_air_v_param_name(al_head(ps)), acc));
  }
}

/// Compute (gen . kill) val sets of one block (gen = upward-exposed val uses).
[[nodiscard]] AlVal xa_be_wasm_blk_genkill(auto blk, auto valtbl) {
  const auto insts = xa_air_blk_insts(blk);
  const auto kill0 = xa_be_wasm_set_add_list(
    xa_be_wasm_param_names(xa_air_blk_params(blk), nullptr),
    AlMap{}
  );
  const auto r = xa_be_wasm_genkill_loop(
    insts,
    int64_t{0},
    xa_air_v_ninsts(insts),
    valtbl,
    AlMap{},
    kill0
  );
  const auto tm = xa_air_blk_term(blk);
  const auto tuses = [&]() -> AlVal {
    if (al_is_null(tm)) {
      return nullptr;
    } else {
      return xa_be_wasm_filter_vals(
        xa_be_wasm_ops_vars(xa_air_term_args(tm), nullptr),
        valtbl,
        nullptr
      );
    }
  }();
  const auto gen = xa_be_wasm_gen_add(tuses, al_tail(r), al_head(r));
  return al_cons(gen, al_tail(r));
}

/// Add uses not yet killed to gen.
[[nodiscard]] AlVal xa_be_wasm_gen_add(auto uses, auto kill, auto gen) {
  if (al_is_null(uses)) {
    return gen;
  } else if (!(al_is_null(al_get(kill, al_head(uses))))) {
    return xa_be_wasm_gen_add(al_tail(uses), kill, gen);
  } else {
    return xa_be_wasm_gen_add(al_tail(uses), kill, al_put(gen, al_head(uses), true));
  }
}

/// Walk a block's instructions forward accumulating (gen . kill).
[[nodiscard]] AlVal xa_be_wasm_genkill_loop(auto insts, auto i, auto n, auto valtbl, auto gen, auto kill) {
  if (i >= n) {
    return al_cons(gen, kill);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto uses = xa_be_wasm_filter_vals(
      xa_be_wasm_ops_vars(xa_air_inst_args(ins), nullptr),
      valtbl,
      nullptr
    );
    const auto gen1 = xa_be_wasm_gen_add(uses, kill, gen);
    const auto kill1 = xa_be_wasm_set_add_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), nullptr), kill);
    return xa_be_wasm_genkill_loop(insts, al_fx_add(i, int64_t{1}), n, valtbl, gen1, kill1);
  }
}

/// Build per-block vectors: names, succ index lists, gen and kill sets.
[[nodiscard]] AlVal xa_be_wasm_cfg_info(auto blks, auto valtbl) {
  const auto n = xa_air_v_nblks(blks);
  const auto bidx = xa_be_wasm_bidx_loop(blks, int64_t{0}, n, AlMap{});
  return al_list(n, bidx, xa_be_wasm_blk_infos(blks, int64_t{0}, n, bidx, valtbl, AlMap{}));
}

/// Map block names to dispatcher indices.
[[nodiscard]] AlVal xa_be_wasm_bidx_loop(auto blks, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_wasm_bidx_loop(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, xa_air_blk_name(xa_air_v_blk_at(blks, i)), i)
    );
  }
}

/// Per-block (succ-indices gen kill) records as an index-keyed map.
[[nodiscard]] AlVal xa_be_wasm_blk_infos(auto blks, auto i, auto n, auto bidx, auto valtbl, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto succs = xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(xa_air_blk_term(b)), bidx, nullptr);
    const auto gk = xa_be_wasm_blk_genkill(b, valtbl);
    return xa_be_wasm_blk_infos(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      bidx,
      valtbl,
      al_put(acc, i, al_list(succs, al_head(gk), al_tail(gk)))
    );
  }
}

/// Translate block names to indices.
[[nodiscard]] AlVal xa_be_wasm_names_to_idx(auto names, auto bidx, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto i = al_get(bidx, al_head(names));
    if (al_is_null(i)) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: unknown block target ", al_str(al_head(names)))));
    } else {
      return xa_be_wasm_names_to_idx(al_tail(names), bidx, al_cons(i, acc));
    }
  }
}

/// Fetch the live-in set of block i (empty map when not yet computed).
[[nodiscard]] AlVal xa_be_wasm_set_of(auto livein, auto i) {
  const auto s = al_get(livein, i);
  if (al_is_null(s)) {
    return AlMap{};
  } else {
    return s;
  }
}

/// Live-out of block i = union of successor live-ins.
[[nodiscard]] AlVal xa_be_wasm_live_out(auto succs, auto livein, auto acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    return xa_be_wasm_live_out(
      al_tail(succs),
      livein,
      xa_be_wasm_set_union(acc, xa_be_wasm_set_of(livein, al_head(succs)))
    );
  }
}

/// One backward sweep of live-in recomputation; returns (changed-p . livein-vec).
[[nodiscard]] AlVal xa_be_wasm_live_sweep(auto infos, auto livein, auto i, auto changed) {
  if (i < int64_t{0}) {
    return al_cons(changed, livein);
  } else {
    const auto inf = al_get(infos, i);
    const auto out = xa_be_wasm_live_out(al_nth(int64_t{0}, inf), livein, AlMap{});
    const auto in = xa_be_wasm_set_union(
      al_nth(int64_t{1}, inf),
      xa_be_wasm_set_del_list(al_map_keys(al_nth(int64_t{2}, inf)), out)
    );
    const auto old = xa_be_wasm_set_of(livein, i);
    const auto same = (al_len(al_map_keys(in)) == al_len(al_map_keys(old)));
    if (al_truthy(same)) {
      return xa_be_wasm_live_sweep(infos, livein, al_fx_sub(i, int64_t{1}), changed);
    } else {
      return xa_be_wasm_live_sweep(infos, al_put(livein, i, in), al_fx_sub(i, int64_t{1}), true);
    }
  }
}

/// Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets).
[[nodiscard]] AlVal xa_be_wasm_live_fix(auto infos, auto livein, auto n) {
  const auto r = xa_be_wasm_live_sweep(infos, livein, al_fx_sub(n, int64_t{1}), nullptr);
  if (al_truthy(al_head(r))) {
    return xa_be_wasm_live_fix(infos, al_tail(r), n);
  } else {
    return al_tail(r);
  }
}

/// Backward walk over one block recording, for each safepoint instruction, the val names live across it.
[[nodiscard]] AlVal xa_be_wasm_across_blk(auto insts, auto i, auto live, auto valtbl, auto bi, auto ng, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto dn = xa_be_wasm_dst_names(xa_air_inst_dsts(ins), nullptr);
    const auto after = xa_be_wasm_set_del_list(dn, live);
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_safepoint_p(ins, ng))) {
        const auto xs = xa_be_wasm_set_add_list(xa_be_wasm_post_uses(ins, valtbl), after);
        return al_put(acc, al_fx_add(al_fx_mul(bi, int64_t{100000}), i), al_map_keys(xs));
      } else {
        return acc;
      }
    }();
    const auto uses = xa_be_wasm_filter_vals(
      xa_be_wasm_ops_vars(xa_air_inst_args(ins), nullptr),
      valtbl,
      nullptr
    );
    const auto before = xa_be_wasm_set_add_list(uses, after);
    return xa_be_wasm_across_blk(insts, al_fx_sub(i, int64_t{1}), before, valtbl, bi, ng, acc1);
  }
}

/// Compute the across map (key bi*100000+ii -> val names) over all blocks.
[[nodiscard]] AlVal xa_be_wasm_across_all(auto blks, auto infos, auto livein, auto i, auto n, auto valtbl, auto ng, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto inf = al_get(infos, i);
    const auto out = xa_be_wasm_live_out(al_nth(int64_t{0}, inf), livein, AlMap{});
    const auto tm = xa_air_blk_term(b);
    const auto tuses = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_be_wasm_filter_vals(
          xa_be_wasm_ops_vars(xa_air_term_args(tm), nullptr),
          valtbl,
          nullptr
        );
      }
    }();
    const auto live = xa_be_wasm_set_add_list(tuses, out);
    const auto insts = xa_air_blk_insts(b);
    return xa_be_wasm_across_all(
      blks,
      infos,
      livein,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      ng,
      xa_be_wasm_across_blk(
        insts,
        al_fx_sub(xa_air_v_ninsts(insts), int64_t{1}),
        live,
        valtbl,
        i,
        ng,
        acc
      )
    );
  }
}

/// Count how many non-cold safepoints each val name crosses across the `across` map.
[[nodiscard]] AlVal xa_be_wasm_across_counts(auto keys, auto across, auto blks, auto m) {
  if (al_is_null(keys)) {
    return m;
  } else {
    const auto b = al_if(al_is_null(blks), [&]() { return nullptr; }, [&]() { return xa_air_v_blk_at(blks, al_div(al_head(keys), int64_t{100000})); });
    return xa_be_wasm_across_counts(
      al_tail(keys),
      across,
      blks,
      al_if(((!al_is_null(b)) && al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold"))), [&]() { return m; }, [&]() { return xa_be_wasm_kconst_count(al_get(across, al_head(keys)), m); })
    );
  }
}

/// Count how many distinct val names map to each shadow slot index in `slots`.
[[nodiscard]] AlVal xa_be_wasm_slot_mult(auto ks, auto slots, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto sl = al_get(slots, al_head(ks));
    const auto c = [&]() -> AlVal {
      const auto v = al_get(m, sl);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    return xa_be_wasm_slot_mult(al_tail(ks), slots, al_put(m, sl, al_fx_add(c, int64_t{1})));
  }
}

/// Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
/// restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
[[nodiscard]] AlVal xa_be_wasm_slot_res_loop(auto names, auto slots, auto mult, auto acnt, auto uses, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    const auto nm = al_head(names);
    const auto sl = al_get(slots, nm);
    const auto s = [&]() -> AlVal {
      const auto v = al_get(acnt, nm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto u = [&]() -> AlVal {
      const auto v = al_get(uses, nm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    return xa_be_wasm_slot_res_loop(
      al_tail(names),
      slots,
      mult,
      acnt,
      uses,
      [&]() -> AlVal {
        if ((al_get(mult, sl) == int64_t{1}) &&
          (s >= int64_t{1}) &&
          (al_fx_mul(int64_t{3}, u) <= al_fx_mul(int64_t{7}, s))) {
          return al_put(m, nm, sl);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets.
[[nodiscard]] AlVal xa_be_wasm_slot_res_map(auto slots, auto across, auto uses, auto blks) {
  const auto ks = al_map_keys(slots);
  if (al_list_empty(ks)) {
    return AlMap{};
  } else {
    return xa_be_wasm_slot_res_loop(
      ks,
      slots,
      xa_be_wasm_slot_mult(ks, slots, AlMap{}),
      xa_be_wasm_across_counts(al_map_keys(across), across, blks, AlMap{}),
      uses,
      AlMap{}
    );
  }
}

/// Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`.
[[nodiscard]] AlVal xa_be_wasm_assign_slots(auto keys, auto across, auto m, auto k) {
  if (al_is_null(keys)) {
    return al_cons(m, k);
  } else {
    const auto adj = xa_be_wasm_build_adj(keys, across, AlMap{});
    return xa_be_wasm_color_loop(al_map_keys(adj), adj, m, k, k);
  }
}

/// Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil.
[[nodiscard]] AlVal xa_be_wasm_kconst_word(auto op) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-nil"))) {
    return int64_t{7};
  } else if (al_eq(tag, al_sym("imm-i")) &&
    al_is_int(a1) &&
    (!al_is_f64(a1)) &&
    al_truthy(xa_be_a64_fixnum_fits(a1))) {
    return (a1 * int64_t{8});
  } else {
    return nullptr;
  }
}

/// Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1.
[[nodiscard]] AlVal xa_be_wasm_kconst_uses(auto blks, auto bi, auto nb, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    const auto m1 = xa_be_wasm_kconst_count(
      al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_be_wasm_ops_vars(xa_air_term_args(tm), nullptr); }),
      m
    );
    return xa_be_wasm_kconst_uses(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      xa_be_wasm_kconst_uses_insts(
        xa_air_blk_insts(b),
        int64_t{0},
        xa_air_v_ninsts(xa_air_blk_insts(b)),
        m1
      )
    );
  }
}

/// Count the variable operands of instructions i..n-1 onto m.
[[nodiscard]] AlVal xa_be_wasm_kconst_uses_insts(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_wasm_kconst_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_wasm_kconst_count(
        xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), nullptr),
        m
      )
    );
  }
}

/// Add one use for each name of the list.
[[nodiscard]] AlVal xa_be_wasm_kconst_count(auto names, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xa_be_wasm_kconst_count(
      al_tail(names),
      al_put(m, al_head(names), al_fx_add(int64_t{1}, [&]() -> AlVal {
        const auto c = al_get(m, al_head(names));
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }()))
    );
  }
}

/// True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
/// boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
[[nodiscard]] AlVal xa_be_wasm_static_const_p(auto op, auto dm) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-str"))) {
    return (al_is_str(a1) && (al_len(a1) > int64_t{0}));
  } else if (al_eq(tag, al_sym("imm-f"))) {
    return true;
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto e = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, a1); });
    return ((!al_is_null(e)) &&
      al_equal(al_nth(int64_t{0}, e), "string") &&
      al_is_str(al_nth(int64_t{1}, e)) &&
      (al_len(al_nth(int64_t{1}, e)) > int64_t{0}));
  } else {
    return nullptr;
  }
}

/// Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
/// nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
[[nodiscard]] AlVal xa_be_wasm_kconst_map(auto blks, auto nb, auto lvt, auto dm) {
  if (nb == int64_t{0}) {
    return al_cons(AlMap{}, AlMap{});
  } else {
    return xa_be_wasm_kconst_blks(
      blks,
      int64_t{0},
      nb,
      lvt,
      dm,
      xa_be_wasm_kconst_uses(blks, int64_t{0}, nb, AlMap{}),
      al_cons(AlMap{}, AlMap{})
    );
  }
}

/// Scan blocks bi..nb-1 for xa-be-wasm-kconst-map.
[[nodiscard]] AlVal xa_be_wasm_kconst_blks(auto blks, auto bi, auto nb, auto lvt, auto dm, auto uses, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_kconst_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      lvt,
      dm,
      uses,
      xa_be_wasm_kconst_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), lvt, dm, uses, m)
    );
  }
}

/// Scan instructions i..n-1 for xa-be-wasm-kconst-blks.
[[nodiscard]] AlVal xa_be_wasm_kconst_insts(auto insts, auto i, auto n, auto lvt, auto dm, auto uses, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto onm = al_str(xa_air_inst_op(ins));
    const auto hc = (al_equal(onm, "h.const") && al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto fw = (al_equal(onm, "l.fix.word") && al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto op = al_if(al_truthy(hc), [&]() { return al_head(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
    const auto w = al_if(al_truthy(hc), [&]() { return xa_be_wasm_kconst_word(op); }, [&]() { return nullptr; });
    const auto nm = al_if((al_truthy(hc) || al_truthy(fw)), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (al_is_null(nm)) {
        return int64_t{0};
      } else {
        const auto c = al_get(uses, nm);
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }
    }();
    const auto rm = [&]() -> AlVal {
      if ((!al_is_null(w)) &&
        al_eq(al_get(lvt, nm), int64_t{126}) &&
        ((k <= int64_t{1}) || ((w >= int64_t{-64}) && (w < int64_t{64})))) {
        return al_put(al_head(m), nm, w);
      } else {
        return al_head(m);
      }
    }();
    const auto np = [&]() -> AlVal {
      if (al_truthy(fw) ||
        (al_truthy(hc) && ((!al_is_null(w)) || al_truthy(xa_be_wasm_static_const_p(op, dm))))) {
        return al_put(al_tail(m), nm, true);
      } else {
        return al_tail(m);
      }
    }();
    return xa_be_wasm_kconst_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      lvt,
      dm,
      uses,
      al_cons(rm, np)
    );
  }
}

/// Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot.
[[nodiscard]] AlVal xa_be_wasm_kconst_valtbl(auto names, auto valtbl) {
  if (al_is_null(names)) {
    return valtbl;
  } else {
    return xa_be_wasm_kconst_valtbl(
      al_tail(names),
      al_put(al_if(al_is_null(valtbl), [&]() { return AlMap{}; }, [&]() { return valtbl; }), al_head(names), al_list(al_head(names), "i64", nullptr))
    );
  }
}

/// True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch.
[[nodiscard]] AlVal xa_be_wasm_alloc_imm_p(auto op_n) {
  return (al_eq(xa_air_v_op_tag(op_n), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(op_n) > int64_t{0}) &&
    (xa_air_v_op_arg1(op_n) <= int64_t{536870912}));
}

/// Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
/// with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
/// and kills redefined destinations.
[[nodiscard]] AlVal xa_be_wasm_ssync_step(auto ins, auto k, auto s, auto across, auto slots) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto xs = al_get(across, k);
  const auto s0 = [&]() -> AlVal {
    if (al_is_null(xs) || al_is_null(slots) || (al_len(s) == int64_t{0})) {
      return s;
    } else {
      return xa_be_wasm_ssync_kill_clob(
        al_map_keys(s),
        s,
        slots,
        xa_be_wasm_ssync_owners(xs, slots, AlMap{})
      );
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_equal(op, "h.arena.exit")) {
      return xa_be_wasm_set_add_list(xs, AlMap{});
    } else if (al_equal(op, "l.alloc") &&
      al_truthy(xa_be_wasm_alloc_imm_p(al_head(xa_air_inst_args(ins))))) {
      return s0;
    } else {
      return xa_be_wasm_set_add_list(xs, s0);
    }
  }();
  return xa_be_wasm_set_del_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), nullptr), s1);
}

/// Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
/// each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
[[nodiscard]] AlVal xa_be_wasm_ssync_insts(auto insts, auto i, auto n, auto bi, auto s, auto across, auto slots, auto skip) {
  if (i >= n) {
    return al_cons(s, skip);
  } else {
    const auto k = al_fx_add(al_fx_mul(bi, int64_t{100000}), i);
    const auto xs = al_get(across, k);
    const auto skip1 = al_if((al_is_null(skip) || al_is_null(xs)), [&]() { return skip; }, [&]() { return al_put(skip, k, xa_be_wasm_ssync_inter(xs, s, AlMap{})); });
    return xa_be_wasm_ssync_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bi,
      xa_be_wasm_ssync_step(xa_air_v_inst_at(insts, i), k, s, across, slots),
      across,
      slots,
      skip1
    );
  }
}

/// Set of the names in list ks that set map b holds.
[[nodiscard]] AlVal xa_be_wasm_ssync_inter(auto ks, auto b, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_is_null(al_get(b, al_head(ks)))) {
    return xa_be_wasm_ssync_inter(al_tail(ks), b, acc);
  } else {
    return xa_be_wasm_ssync_inter(al_tail(ks), b, al_put(acc, al_head(ks), true));
  }
}

/// Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection).
[[nodiscard]] AlVal xa_be_wasm_ssync_meet(auto ps, auto outs, auto found, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(found, acc);
  } else if (al_is_null(al_get(outs, al_head(ps)))) {
    return xa_be_wasm_ssync_meet(al_tail(ps), outs, found, acc);
  } else if (!al_truthy(found)) {
    return xa_be_wasm_ssync_meet(al_tail(ps), outs, true, al_head(al_get(outs, al_head(ps))));
  } else {
    return xa_be_wasm_ssync_meet(
      al_tail(ps),
      outs,
      true,
      xa_be_wasm_ssync_inter(al_map_keys(acc), al_head(al_get(outs, al_head(ps))), AlMap{})
    );
  }
}

/// Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
/// entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
[[nodiscard]] AlVal xa_be_wasm_ssync_in(auto bi, auto preds, auto outs, auto bparams) {
  const auto ps = xa_be_wasm_mg_list(preds, bi);
  if ((bi == int64_t{0}) || al_is_null(ps)) {
    return AlMap{};
  } else {
    const auto r = xa_be_wasm_ssync_meet(ps, outs, nullptr, nullptr);
    if (al_truthy(al_head(r))) {
      return xa_be_wasm_set_del_list(al_get(bparams, bi), al_tail(r));
    } else {
      return nullptr;
    }
  }
}

/// Predecessor lists (block index -> list) from the per-block successor indices in infos.
[[nodiscard]] AlVal xa_be_wasm_ssync_preds(auto infos, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_wasm_ssync_preds(
      infos,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_wasm_gc_add_callers(al_nth(int64_t{0}, al_get(infos, i)), i, m)
    );
  }
}

/// One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
/// Sets only shrink once known, so an unchanged size means an unchanged set.
[[nodiscard]] AlVal xa_be_wasm_ssync_sweep(auto blks, auto i, auto n, auto preds, auto bparams, auto across, auto slots, auto outs, auto changed) {
  if (i >= n) {
    return al_cons(changed, outs);
  } else {
    const auto s = xa_be_wasm_ssync_in(i, preds, outs, bparams);
    if (al_is_null(s)) {
      return xa_be_wasm_ssync_sweep(
        blks,
        al_fx_add(i, int64_t{1}),
        n,
        preds,
        bparams,
        across,
        slots,
        outs,
        changed
      );
    } else {
      const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
      const auto out = al_head(xa_be_wasm_ssync_insts(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        i,
        s,
        across,
        slots,
        nullptr
      ));
      const auto old = al_get(outs, i);
      const auto same = ((!al_is_null(old)) && (al_len(al_head(old)) == al_len(out)));
      return xa_be_wasm_ssync_sweep(
        blks,
        al_fx_add(i, int64_t{1}),
        n,
        preds,
        bparams,
        across,
        slots,
        al_if(al_truthy(same), [&]() { return outs; }, [&]() { return al_put(outs, i, al_list(out)); }),
        al_or(changed, [&]() -> AlVal { return (!al_truthy(same)); })
      );
    }
  }
}

/// Iterate sweeps to the greatest fixed point.
[[nodiscard]] AlVal xa_be_wasm_ssync_fix(auto blks, auto n, auto preds, auto bparams, auto across, auto slots, auto outs) {
  const auto r = xa_be_wasm_ssync_sweep(
    blks,
    int64_t{0},
    n,
    preds,
    bparams,
    across,
    slots,
    outs,
    nullptr
  );
  if (al_truthy(al_head(r))) {
    return xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable).
[[nodiscard]] AlVal xa_be_wasm_ssync_record(auto blks, auto i, auto n, auto preds, auto bparams, auto across, auto slots, auto outs, auto skip) {
  if (i >= n) {
    return skip;
  } else {
    const auto s = xa_be_wasm_ssync_in(i, preds, outs, bparams);
    return xa_be_wasm_ssync_record(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      preds,
      bparams,
      across,
      slots,
      outs,
      [&]() -> AlVal {
        if (al_is_null(s)) {
          return skip;
        } else {
          const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
          return al_tail(xa_be_wasm_ssync_insts(
            insts,
            int64_t{0},
            xa_air_v_ninsts(insts),
            i,
            s,
            across,
            slots,
            skip
          ));
        }
      }()
    );
  }
}

/// Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed).
[[nodiscard]] AlVal xa_be_wasm_ssync_skip(auto blks, auto infos, auto n, auto across, auto bparams, auto slots) {
  if (al_len(across) == int64_t{0}) {
    return AlMap{};
  } else {
    const auto preds = xa_be_wasm_ssync_preds(infos, int64_t{0}, n, AlMap{});
    const auto outs = xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, AlMap{});
    return xa_be_wasm_ssync_record(
      blks,
      int64_t{0},
      n,
      preds,
      bparams,
      across,
      slots,
      outs,
      AlMap{}
    );
  }
}

/// Arithmetic, memory, and non-allocating string-print helpers the lowering calls.
[[nodiscard]] AlVal xa_be_wasm_rt_helper_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_bswap64",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), al_sym("x"), int64_t{8}),
                int64_t{71777214294589695LL}
              ),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), al_sym("x"), int64_t{71777214294589695LL}),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), al_sym("a"), int64_t{16}),
                int64_t{281470681808895LL}
              ),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), al_sym("a"), int64_t{281470681808895LL}),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("b"), int64_t{32}),
            sexp(al_sym("shl"), al_sym("b"), int64_t{32})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_umulh",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("alo"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("a"), int64_t{4294967295LL})
          ),
          sexp(al_sym("ahi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("a"), int64_t{32})),
          sexp(
            al_sym("blo"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("b"), int64_t{4294967295LL})
          ),
          sexp(al_sym("bhi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("b"), int64_t{32})),
          sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("*"), al_sym("alo"), al_sym("blo"))),
          sexp(al_sym("p1"), al_sym("i64"), sexp(al_sym("*"), al_sym("alo"), al_sym("bhi"))),
          sexp(al_sym("p2"), al_sym("i64"), sexp(al_sym("*"), al_sym("ahi"), al_sym("blo"))),
          sexp(al_sym("p3"), al_sym("i64"), sexp(al_sym("*"), al_sym("ahi"), al_sym("bhi"))),
          sexp(
            al_sym("mid"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("p0"), int64_t{32}),
                sexp(al_sym("and"), al_sym("p1"), int64_t{4294967295LL})
              ),
              sexp(al_sym("and"), al_sym("p2"), int64_t{4294967295LL})
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("p3"), sexp(al_sym("shr"), al_sym("p1"), int64_t{32})),
              sexp(al_sym("shr"), al_sym("p2"), int64_t{32})
            ),
            sexp(al_sym("shr"), al_sym("mid"), int64_t{32})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_mulh",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_wasm_umulh", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("a"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("-"), al_sym("h"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("b"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("-"), al_sym("h"), al_sym("a")))
        ),
        sexp(al_sym("ret"), al_sym("h"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_alloc_fill",
      sexp(
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("wbs"), al_sym("i64")),
        sexp(al_sym("valp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("n"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{8}),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("i"), al_sym("sz")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("i"))),
            int64_t{0},
            al_sym("v")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("valp"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("v"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), al_sym("v"), int64_t{7})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("u>="),
                sexp(
                  al_sym("-"),
                  al_sym("p"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{16})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{32})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65496})),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("i"), al_sym("wbs")),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("i"), al_sym("sz")),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(al_sym("+"), al_sym("p"), al_sym("i")),
                  al_sym("v")
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              )
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_write_all",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_host_write",
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
                sexp(al_sym("break")),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
              )
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_print_str_sp",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_wasm_write_all",
          al_sym("fd"),
          sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
        ),
        sexp(
          al_sym("call-void"),
          "rt_wasm_write_all",
          al_sym("fd"),
          sexp(al_sym("sym-addr"), "rt_wasm_sp_nl"),
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_print_str_fd",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_wasm_write_all",
          al_sym("fd"),
          sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
        ),
        sexp(
          al_sym("call-void"),
          "rt_wasm_write_all",
          al_sym("fd"),
          sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_wasm_sp_nl"), int64_t{1}),
          int64_t{1}
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_print_nl_fd",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_write_all",
        al_sym("fd"),
        sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_wasm_sp_nl"), int64_t{1}),
        int64_t{1}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
}

/// Index of a callable by name (error when missing).
[[nodiscard]] AlVal xa_be_wasm_fidx(auto nm, auto mc) {
  const auto info = xa_be_wasm_fn_info(nm, mc);
  if (al_is_null(info)) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: missing function ", nm)));
  } else {
    return al_nth(int64_t{0}, info);
  }
}

/// Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets.
[[nodiscard]] AlVal xa_be_wasm_ld64_specs() {
  return al_list(
    al_list(
      "__wasm_ld64",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_o",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_m5",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_3",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_6",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_7",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_8",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_11",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_14",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_15",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_16",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_19",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_24",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld64_27",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8_o",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st8",
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_st8_o",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    )
  );
}

/// Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128).
[[nodiscard]] AlVal xa_be_wasm_compact_specs() {
  return xa_append_fast(
    xa_be_wasm_ld64_specs(),
    xa_append_fast(
      xa_be_wasm_diet_stub_specs(),
      al_list(
        al_list(
          "__wasm_st64",
          al_list("i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_st64_o",
          al_list("i64", "i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_st64_8",
          al_list("i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_st64_16",
          al_list("i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_st64_24",
          al_list("i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_st64_32",
          al_list("i64", "i64"),
          nullptr,
          al_list(int64_t{126}, int64_t{126}),
          nullptr
        ),
        al_list(
          "__wasm_chk1",
          al_list("i64"),
          al_list("i32"),
          al_list(int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_chk2",
          al_list("i64"),
          al_list("i32"),
          al_list(int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_chk4",
          al_list("i64"),
          al_list("i32"),
          al_list(int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_chk8",
          al_list("i64"),
          al_list("i32"),
          al_list(int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_chk16",
          al_list("i64"),
          al_list("i32"),
          al_list(int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_chk16_off",
          al_list("i64", "i64"),
          al_list("i32"),
          al_list(int64_t{126}, int64_t{126}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_pro",
          al_list("i32", "i32"),
          al_list("i32"),
          al_list(int64_t{127}, int64_t{127}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_pro_ng",
          al_list("i32", "i32"),
          al_list("i32"),
          al_list(int64_t{127}, int64_t{127}),
          al_list(int64_t{127})
        ),
        al_list(
          "__wasm_pro_v",
          al_list("i32", "i32"),
          nullptr,
          al_list(int64_t{127}, int64_t{127}),
          nullptr
        ),
        al_list(
          "__wasm_pro_v_ng",
          al_list("i32", "i32"),
          nullptr,
          al_list(int64_t{127}, int64_t{127}),
          nullptr
        ),
        al_list("__wasm_pro0", nullptr, nullptr, nullptr, nullptr),
        al_list("__wasm_pro0_ng", nullptr, nullptr, nullptr, nullptr),
        al_list("__wasm_epi", nullptr, nullptr, nullptr, nullptr),
        al_list("__wasm_epi1", nullptr, nullptr, nullptr, nullptr),
        al_list(
          "__wasm_try_alloc",
          al_list("i64"),
          al_list("i64"),
          al_list(int64_t{126}),
          al_list(int64_t{126})
        ),
        al_list(
          "__wasm_alloc_hdr",
          al_list("i64", "i64"),
          al_list("i64"),
          al_list(int64_t{126}, int64_t{126}),
          al_list(int64_t{126})
        )
      )
    )
  );
}

/// Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results).
[[nodiscard]] AlVal xa_be_wasm_stub_specs() {
  return xa_append_fast(
    xa_be_wasm_compact_specs(),
    al_list(
      al_list("rt_gc_entry", nullptr, nullptr, nullptr, nullptr),
      al_list(
        "rt_call_clo",
        al_list("val", "i64", "ptr"),
        al_list("val"),
        al_list(int64_t{126}, int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_call_clo_vec",
        al_list("val", "val"),
        al_list("val"),
        al_list(int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_sha256_blocks_shani",
        al_list("i64", "i64", "i64"),
        nullptr,
        al_list(int64_t{126}, int64_t{126}, int64_t{126}),
        nullptr
      ),
      al_list(
        "rt_crc32c_hw",
        al_list("i64", "i64", "i64"),
        al_list("i64"),
        al_list(int64_t{126}, int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list("rt_wasm_memory_size", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
      al_list(
        "rt_wasm_memory_grow",
        al_list("i64"),
        al_list("i64"),
        al_list(int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_wasm_host_write",
        al_list("i64", "i64", "i64"),
        al_list("i64"),
        al_list(int64_t{126}, int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_wasm_host_read",
        al_list("i64", "i64", "i64"),
        al_list("i64"),
        al_list(int64_t{126}, int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list("rt_wasm_host_exit", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
      al_list(
        "rt_wasm_clock_ns",
        al_list("i64"),
        al_list("i64"),
        al_list(int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list("rt_wasm_wall_ns", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
      al_list("rt_sb_longjmp", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
      al_list(
        "rt_jit_invoke_tramp",
        al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64"),
        al_list("val"),
        al_list(
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126}
        ),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_clone_thread",
        al_list("i64", "i64", "i64", "i64"),
        al_list("i64"),
        al_list(int64_t{126}, int64_t{126}, int64_t{126}, int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list(
        "rt_lib_run_init_on_tc",
        al_list("i64"),
        al_list("i64"),
        al_list(int64_t{126}),
        al_list(int64_t{126})
      ),
      al_list("rt_wasm_oob_trap", nullptr, nullptr, nullptr, nullptr),
      al_list("rt_wasm_stack_trap", nullptr, nullptr, nullptr, nullptr),
      al_list("rt_wasm_reset_state", nullptr, nullptr, nullptr, nullptr),
      al_list(
        "rt_wasm_restore_state",
        al_list("i64", "i64", "i64", "i64", "i64", "i64"),
        nullptr,
        al_list(
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126},
          int64_t{126}
        ),
        nullptr
      ),
      al_list("rt_wasm_host_return", nullptr, nullptr, nullptr, nullptr),
      al_list("rt_wasm_sync_memlim", nullptr, nullptr, nullptr, nullptr),
      al_list("rt_wasm_leaf_cold", al_list("i32"), nullptr, al_list(int64_t{127}), nullptr)
    )
  );
}

/// Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating.
[[nodiscard]] AlVal xa_be_wasm_buf_append(auto buf, auto cap, auto len_addr, auto lsrc, auto ln, auto lt, auto nul_term_p, auto acc) {
  const auto base = xa_be_wasm_asm(
    acc,
    i32(cap),
    i32(len_addr),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    op(int64_t{107}),
    lget(ln),
    op(int64_t{167}),
    ltee(lt),
    i32(cap),
    i32(len_addr),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    op(int64_t{107}),
    lget(lt),
    op(int64_t{73}),
    select(),
    lset(lt),
    i32(buf),
    i32(len_addr),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    op(int64_t{106}),
    lget(lsrc),
    op(int64_t{167}),
    lget(lt),
    mcopy(),
    i32(len_addr),
    i32(len_addr),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lget(lt),
    op(int64_t{106})
  );
  if (al_truthy(nul_term_p)) {
    return xa_be_wasm_asm(
      base,
      ltee(lt),
      mem(int64_t{54}, int64_t{2}, int64_t{0}),
      i32(buf),
      lget(lt),
      op(int64_t{106}),
      i32(int64_t{0}),
      mem(int64_t{58}, int64_t{0}, int64_t{0})
    );
  } else {
    return xa_obj_wasm_mem(int64_t{54}, int64_t{2}, int64_t{0}, base);
  }
}

/// Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
/// and mark `g_inited = 3` and `g_leaf_err = 3` so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
[[nodiscard]] AlVal xa_be_wasm_lasterr_append(auto lsrc, auto ln, auto lt, auto mc, auto acc) {
  return xa_be_wasm_lasterr_append_vec(lsrc, ln, lt, mc, acc);
}

/// Load the table index only after checking the untagged closure address.
[[nodiscard]] AlVal xa_be_wasm_load_clo_index(auto clo, auto fx, auto mc, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(clo),
    i64(int64_t{-8}),
    op(int64_t{131}),
    xa_be_wasm_chk_addr(int64_t{16}, fx, mc),
    mem(int64_t{41}, int64_t{3}, int64_t{8}),
    op(int64_t{167})
  );
}

/// Dispatch apply's vector through a counted, non-moving copy of its argument values.
[[nodiscard]] AlVal xa_be_wasm_call_vector_body(auto mc) {
  const auto fx = xa_be_wasm_gen_fx(int64_t{2}, int64_t{1030});
  const auto vec = al_get(fx, "ti");
  const auto argc = al_get(fx, "ti2");
  return al_list(
    xa_be_wasm_gen_locals(),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64(int64_t{7}),
      op(int64_t{131}),
      i64(int64_t{4}),
      op(int64_t{82}),
      trap_if("rt_err_notfn", mc),
      lget(int64_t{1}),
      i64(int64_t{7}),
      op(int64_t{131}),
      i64(int64_t{5}),
      op(int64_t{82}),
      trap_if("rt_err_not_vec", mc),
      lget(int64_t{1}),
      i64(int64_t{5}),
      op(int64_t{125}),
      xa_be_wasm_chk_addr(int64_t{16}, fx, mc),
      ltee(vec),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      i64(int64_t{248}),
      op(int64_t{131}),
      i64(int64_t{104}),
      op(int64_t{82}),
      trap_if("rt_err_not_vec", mc),
      lget(vec),
      mem(int64_t{41}, int64_t{3}, int64_t{8}),
      ltee(al_get(fx, "tb")),
      i64(int64_t{1030}),
      op(int64_t{86}),
      trap_if("rt_prim_oob", mc),
      lget(al_get(fx, "tb")),
      op(int64_t{167}),
      lset(argc),
      lget(vec),
      op(int64_t{173}),
      i64(int64_t{4080}),
      op(int64_t{125}),
      lget(al_get(fx, "tb")),
      i64(int64_t{3}),
      op(int64_t{134}),
      op(int64_t{124}),
      gget(xa_be_wasm_g_memlim()),
      op(int64_t{86}),
      xa_be_wasm_oob_br(),
      xa_be_wasm_pro(fx, mc),
      lget(al_get(fx, "tsb")),
      lget(vec),
      i32(int64_t{16}),
      op(int64_t{106}),
      lget(argc),
      i32(int64_t{3}),
      op(int64_t{116}),
      mcopy(),
      lget(int64_t{0}),
      lget(al_get(fx, "tsb")),
      lget(argc),
      xa_be_wasm_load_clo_index(int64_t{0}, fx, mc),
      icall(xa_be_wasm_clo_type()),
      xa_be_wasm_epi(fx, mc)
    )
  );
}

/// Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32.
[[nodiscard]] AlVal xa_be_wasm_wasi_fd_io(auto scr, auto wasi_fn, auto mc, auto pre) {
  return al_list(
    al_list(int64_t{127}),
    xa_be_wasm_asm(
      pre,
      i32((scr + int64_t{16})),
      lget(int64_t{1}),
      op(int64_t{167}),
      mem(int64_t{54}, int64_t{2}, int64_t{0}),
      i32((scr + int64_t{20})),
      lget(int64_t{2}),
      op(int64_t{167}),
      mem(int64_t{54}, int64_t{2}, int64_t{0}),
      lget(int64_t{0}),
      op(int64_t{167}),
      i32((scr + int64_t{16})),
      i32(int64_t{1}),
      i32((scr + int64_t{32})),
      call_fn(wasi_fn, mc),
      ltee(int64_t{3}),
      if_(int64_t{126}),
      i64(int64_t{0}),
      lget(int64_t{3}),
      op(int64_t{173}),
      op(int64_t{125}),
      else_(),
      i32((scr + int64_t{32})),
      mem(int64_t{53}, int64_t{2}, int64_t{0}),
      end()
    )
  );
}

/// Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
/// stack: i64 pages).
[[nodiscard]] AlVal xa_be_wasm_sync_memlim(auto acc) {
  return xa_be_wasm_sync_lims(
    al_list(int64_t{1}, int64_t{2}, int64_t{4}, int64_t{8}, int64_t{16}),
    xa_be_wasm_asm(
      acc,
      i64(int64_t{16}),
      op(int64_t{134}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      gset(xa_be_wasm_g_memlim())
    )
  );
}

/// Set each per-width limit global of widths nbs to $memlim4k - nb.
[[nodiscard]] AlVal xa_be_wasm_sync_lims(auto nbs, auto acc) {
  if (al_is_null(nbs)) {
    return acc;
  } else {
    return xa_be_wasm_sync_lims(
      al_tail(nbs),
      xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_memlim()),
        i64(al_head(nbs)),
        op(int64_t{125}),
        gset(xa_be_wasm_g_lim(al_head(nbs)))
      )
    );
  }
}

/// Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev).
[[nodiscard]] AlVal xa_be_wasm_stub_body(auto nm, auto mc) {
  const auto wasi = al_get(mc, "wasi");
  const auto scr = xa_be_wasm_scratch(mc);
  return xa_be_wasm_str_case(
    nm,
    "rt_gc_entry"(al_list(nullptr, xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_run", mc), nullptr))),
    "rt_call_clo"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        i64(int64_t{7}),
        op(int64_t{131}),
        i64(int64_t{4}),
        op(int64_t{82}),
        trap_if("rt_err_notfn", mc),
        lget(int64_t{0}),
        lget(int64_t{2}),
        op(int64_t{167}),
        lget(int64_t{1}),
        op(int64_t{167}),
        xa_be_wasm_load_clo_index(int64_t{0}, al_put(AlMap{}, "ta", int64_t{3}), mc),
        ricall(xa_be_wasm_clo_type(), mc)
      )
    )),
    "rt_call_clo_vec"(xa_be_wasm_call_vector_body(mc)),
    ("rt_sha256_blocks_shani"("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))(al_list(nullptr, xa_obj_wasm_unreachable(nullptr))),
    "rt_crc32c_hw"(al_list(nullptr, xa_obj_wasm_i64_const(int64_t{0}, nullptr))),
    "rt_clone_thread"(al_list(nullptr, xa_obj_wasm_i64_const(int64_t{-38}, nullptr))),
    "rt_wasm_memory_size"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        msize(),
        op(int64_t{173}),
        ltee(int64_t{0}),
        xa_be_wasm_sync_memlim(),
        lget(int64_t{0})
      )
    )),
    "rt_wasm_memory_grow"(al_list(
      al_list(int64_t{127}),
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        i64(int64_t{65536}),
        op(int64_t{86}),
        if_(int64_t{64}),
        i64(int64_t{-1}),
        ret(),
        end(),
        lget(int64_t{0}),
        op(int64_t{167}),
        mgrow(),
        ltee(int64_t{1}),
        i32(int64_t{-1}),
        op(int64_t{71}),
        if_(int64_t{64}),
        msize(),
        op(int64_t{173}),
        xa_be_wasm_sync_memlim(),
        end(),
        lget(int64_t{1}),
        op(int64_t{172})
      )
    )),
    "rt_wasm_host_write"([&]() -> AlVal {
      const auto pre = xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        i64(int64_t{2}),
        op(int64_t{81}),
        if_(int64_t{64}),
        xa_be_wasm_lasterr_append(int64_t{1}, int64_t{2}, int64_t{3}, mc),
        end()
      );
      if (al_truthy(wasi)) {
        return xa_be_wasm_wasi_fd_io(scr, "wasi_fd_write", mc, pre);
      } else {
        return al_list(
          al_list(int64_t{127}),
          xa_be_wasm_asm(
            pre,
            lget(int64_t{0}),
            i64(int64_t{1}),
            op(int64_t{81}),
            lget(int64_t{0}),
            i64(int64_t{2}),
            op(int64_t{81}),
            op(int64_t{114}),
            op(int64_t{69}),
            if_(int64_t{64}),
            i64(int64_t{-9}),
            ret(),
            end(),
            xa_be_wasm_buf_append(
              xa_be_wasm_outbuf(mc),
              xa_be_wasm_outbuf_cap(mc),
              scr,
              int64_t{1},
              int64_t{2},
              int64_t{3},
              nullptr
            ),
            lget(int64_t{2})
          )
        );
      }
    }()),
    "rt_wasm_host_read"(al_if(al_truthy(wasi), [&]() { return xa_be_wasm_wasi_fd_io(scr, "wasi_fd_read", mc, nullptr); }, [&]() { return al_list(nullptr, xa_obj_wasm_i64_const(int64_t{0}, nullptr)); })),
    "rt_wasm_host_exit"([&]() -> AlVal {
      if (al_truthy(wasi) && (!(al_truthy(al_get(mc, "lib-p"))))) {
        return al_list(
          nullptr,
          xa_be_wasm_asm(
            nullptr,
            lget(int64_t{0}),
            op(int64_t{167}),
            call_fn("wasi_proc_exit", mc),
            unreach()
          )
        );
      } else {
        return al_list(
          nullptr,
          xa_be_wasm_asm(
            nullptr,
            i32((scr + int64_t{8})),
            lget(int64_t{0}),
            mem(int64_t{55}, int64_t{3}, int64_t{0}),
            xa_be_wasm_exit_throw(mc)
          )
        );
      }
    }()),
    "rt_wasm_clock_ns"([&]() -> AlVal {
      if (al_truthy(wasi)) {
        return al_list(
          nullptr,
          xa_be_wasm_asm(
            nullptr,
            lget(int64_t{0}),
            i64(int64_t{3}),
            op(int64_t{86}),
            if_(int64_t{127}),
            i32(int64_t{1}),
            else_(),
            lget(int64_t{0}),
            op(int64_t{167}),
            end(),
            i64(int64_t{1}),
            i32((scr + int64_t{48})),
            call_fn("wasi_clock_time_get", mc),
            if_(int64_t{126}),
            i64(int64_t{-5}),
            else_(),
            i32((scr + int64_t{48})),
            mem(int64_t{41}, int64_t{3}, int64_t{0}),
            end()
          )
        );
      } else {
        return al_list(
          nullptr,
          xa_be_wasm_asm(
            nullptr,
            i32((scr + int64_t{48})),
            i32((scr + int64_t{48})),
            mem(int64_t{41}, int64_t{3}, int64_t{0}),
            i64(int64_t{1000}),
            op(int64_t{124}),
            mem(int64_t{55}, int64_t{3}, int64_t{0}),
            i32((scr + int64_t{48})),
            mem(int64_t{41}, int64_t{3}, int64_t{0})
          )
        );
      }
    }()),
    "rt_wasm_wall_ns"(al_list(
      nullptr,
      [&]() -> AlVal {
        if (al_truthy(wasi)) {
          return xa_be_wasm_asm(
            nullptr,
            i32(int64_t{0}),
            i64(int64_t{1}),
            i32((scr + int64_t{48})),
            call_fn("wasi_clock_time_get", mc),
            if_(int64_t{126}),
            i64(int64_t{-5}),
            else_(),
            i32((scr + int64_t{48})),
            mem(int64_t{41}, int64_t{3}, int64_t{0}),
            end()
          );
        } else {
          return xa_obj_wasm_i64_const(int64_t{-5}, nullptr);
        }
      }()
    )),
    "rt_wasm_oob_trap"(al_list(
      nullptr,
      xa_be_wasm_fatal_stub_body("rt_wasm_msg_oob", al_len(xa_be_wasm_msg_oob()), mc)
    )),
    "rt_wasm_stack_trap"(al_list(
      nullptr,
      xa_be_wasm_fatal_stub_body("rt_wasm_msg_stk", al_len(xa_be_wasm_msg_stk()), mc)
    )),
    "rt_wasm_reset_state"(al_list(al_list(int64_t{127}, int64_t{127}), xa_be_wasm_reset_state_body(mc))),
    "rt_wasm_restore_state"(al_list(al_list(int64_t{127}), xa_be_wasm_restore_state_body(mc))),
    "rt_wasm_host_return"(al_list(al_list(int64_t{127}, int64_t{127}), xa_be_wasm_host_return_body(mc))),
    "rt_wasm_sync_memlim"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        msize(),
        op(int64_t{173}),
        i64(int64_t{16}),
        op(int64_t{134}),
        i64(int64_t{4096}),
        op(int64_t{125}),
        ltee(int64_t{0}),
        gget(xa_be_wasm_g_memlim()),
        op(int64_t{82}),
        if_(int64_t{64}),
        lget(int64_t{0}),
        gset(xa_be_wasm_g_memlim()),
        xa_be_wasm_sync_lims(al_list(int64_t{1}, int64_t{2}, int64_t{4}, int64_t{8}, int64_t{16})),
        end()
      )
    )),
    "rt_wasm_leaf_cold"(al_list(nullptr, xa_be_wasm_leaf_cold_body(mc))),
    else_(xa_be_wasm_compact_stub_body(nm, mc))
  );
}

/// Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16).
[[nodiscard]] AlVal xa_be_wasm_chk_body(auto nb, auto mc) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{0}),
      op(int64_t{167})
    )
  );
}

/// Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`.
[[nodiscard]] AlVal xa_be_wasm_ld64_k_body(auto off, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{1}),
      gget(xa_be_wasm_g_lim(int64_t{8})),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{1}),
      op(int64_t{167}),
      mem(int64_t{41}, int64_t{3}, int64_t{4096})
    )
  );
}

/// Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`.
[[nodiscard]] AlVal xa_be_wasm_st64_k_body(auto off, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{2}),
      gget(xa_be_wasm_g_lim(int64_t{8})),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{2}),
      op(int64_t{167}),
      lget(int64_t{1}),
      mem(int64_t{55}, int64_t{3}, int64_t{4096})
    )
  );
}

/// Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`.
[[nodiscard]] AlVal xa_be_wasm_pro_body(auto ng, auto void_p, auto mc) {
  const auto lim = al_if(al_truthy(ng), [&]() { return xa_be_wasm_shadow_lo_mc(mc); }, [&]() { return xa_be_wasm_shadow_soft_mc(mc); });
  const auto err = ((al_truthy(ng) || al_is_null(xa_be_wasm_fn_info("rt_sb_stack_err", mc))) ? "rt_wasm_stack_trap" : "rt_sb_stack_err");
  const auto core = xa_be_wasm_asm(
    nullptr,
    gget(xa_be_wasm_g_ssp()),
    lget(int64_t{1}),
    i32(int64_t{3}),
    op(int64_t{116}),
    ltee(int64_t{4}),
    lget(int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{16}),
    op(int64_t{106}),
    op(int64_t{173}),
    op(int64_t{125}),
    ltee(int64_t{2}),
    i64(lim),
    op(int64_t{83}),
    trap_if(err, mc),
    lget(int64_t{2}),
    op(int64_t{167}),
    lget(int64_t{0}),
    op(int64_t{106}),
    ltee(int64_t{3}),
    lget(int64_t{4}),
    op(int64_t{106}),
    ltee(int64_t{5}),
    gget(xa_be_wasm_g_fp()),
    mem(int64_t{55}, int64_t{3}, int64_t{8}),
    lget(int64_t{5}),
    lget(int64_t{1}),
    op(int64_t{173}),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    xa_be_wasm_pro_zero_slots(int64_t{3}, int64_t{1}, int64_t{4}),
    lget(int64_t{5}),
    i32(int64_t{8}),
    op(int64_t{106}),
    op(int64_t{173}),
    gset(xa_be_wasm_g_fp()),
    lget(int64_t{2}),
    gset(xa_be_wasm_g_ssp()),
    xa_be_wasm_set_tsb_opt(int64_t{3}, mc)
  );
  return al_list(
    al_list(int64_t{126}, int64_t{127}, int64_t{127}, int64_t{127}),
    al_if(al_truthy(void_p), [&]() { return core; }, [&]() { return xa_obj_wasm_local_get(int64_t{3}, core); })
  );
}

/// Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns).
[[nodiscard]] AlVal xa_be_wasm_pro0_body(auto ng, auto mc) {
  const auto lim = al_if(al_truthy(ng), [&]() { return xa_be_wasm_shadow_lo_mc(mc); }, [&]() { return xa_be_wasm_shadow_soft_mc(mc); });
  const auto err = ((al_truthy(ng) || al_is_null(xa_be_wasm_fn_info("rt_sb_stack_err", mc))) ? "rt_wasm_stack_trap" : "rt_sb_stack_err");
  return al_list(
    al_list(int64_t{126}, int64_t{127}),
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_ssp()),
      i64(int64_t{16}),
      op(int64_t{125}),
      ltee(int64_t{0}),
      i64(lim),
      op(int64_t{83}),
      trap_if(err, mc),
      lget(int64_t{0}),
      op(int64_t{167}),
      ltee(int64_t{1}),
      gget(xa_be_wasm_g_fp()),
      mem(int64_t{55}, int64_t{3}, int64_t{8}),
      lget(int64_t{1}),
      i64(int64_t{0}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      lget(int64_t{1}),
      i32(int64_t{8}),
      op(int64_t{106}),
      op(int64_t{173}),
      gset(xa_be_wasm_g_fp()),
      lget(int64_t{0}),
      gset(xa_be_wasm_g_ssp())
    )
  );
}

/// Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs.
[[nodiscard]] AlVal xa_be_wasm_compact_stub_body(auto nm, auto mc) {
  return xa_be_wasm_str_case(
    nm,
    "__wasm_ld64"(xa_be_wasm_ld64_k_body(int64_t{0}, mc)),
    "__wasm_ld64_o"(xa_be_wasm_ld_o_body(int64_t{8}, int64_t{41}, int64_t{3}, mc)),
    "__wasm_ld64_m5"(xa_be_wasm_ld64_k_body(int64_t{-5}, mc)),
    "__wasm_ld64_3"(xa_be_wasm_ld64_k_body(int64_t{3}, mc)),
    "__wasm_ld64_6"(xa_be_wasm_ld64_k_body(int64_t{6}, mc)),
    "__wasm_ld64_7"(xa_be_wasm_ld64_k_body(int64_t{7}, mc)),
    "__wasm_ld64_8"(xa_be_wasm_ld64_k_body(int64_t{8}, mc)),
    "__wasm_ld64_11"(xa_be_wasm_ld64_k_body(int64_t{11}, mc)),
    "__wasm_ld64_14"(xa_be_wasm_ld64_k_body(int64_t{14}, mc)),
    "__wasm_ld64_15"(xa_be_wasm_ld64_k_body(int64_t{15}, mc)),
    "__wasm_ld64_16"(xa_be_wasm_ld64_k_body(int64_t{16}, mc)),
    "__wasm_ld64_19"(xa_be_wasm_ld64_k_body(int64_t{19}, mc)),
    "__wasm_ld64_24"(xa_be_wasm_ld64_k_body(int64_t{24}, mc)),
    "__wasm_ld64_27"(xa_be_wasm_ld64_k_body(int64_t{27}, mc)),
    "__wasm_ld8"(xa_be_wasm_ld_k_body(int64_t{0}, int64_t{1}, int64_t{48}, int64_t{0}, mc)),
    "__wasm_ld8_o"(xa_be_wasm_ld_o_body(int64_t{1}, int64_t{48}, int64_t{0}, mc)),
    "__wasm_st8"(xa_be_wasm_st_k_body(int64_t{0}, int64_t{1}, int64_t{60}, int64_t{0}, mc)),
    "__wasm_st8_o"(xa_be_wasm_st_o_body(int64_t{1}, int64_t{60}, int64_t{0}, mc)),
    "__wasm_st64"(xa_be_wasm_st64_k_body(int64_t{0}, mc)),
    "__wasm_st64_o"(xa_be_wasm_st_o_body(int64_t{8}, int64_t{55}, int64_t{3}, mc)),
    "__wasm_st64_8"(xa_be_wasm_st64_k_body(int64_t{8}, mc)),
    "__wasm_st64_16"(xa_be_wasm_st64_k_body(int64_t{16}, mc)),
    "__wasm_st64_24"(xa_be_wasm_st64_k_body(int64_t{24}, mc)),
    "__wasm_st64_32"(xa_be_wasm_st64_k_body(int64_t{32}, mc)),
    "__wasm_chk1"(xa_be_wasm_chk_body(int64_t{1}, mc)),
    "__wasm_chk2"(xa_be_wasm_chk_body(int64_t{2}, mc)),
    "__wasm_chk4"(xa_be_wasm_chk_body(int64_t{4}, mc)),
    "__wasm_chk8"(xa_be_wasm_chk_body(int64_t{8}, mc)),
    "__wasm_chk16"(xa_be_wasm_chk_body(int64_t{16}, mc)),
    "__wasm_chk16_off"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{125}),
        gget(xa_be_wasm_g_lim(int64_t{16})),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        op(int64_t{167})
      )
    )),
    "__wasm_pro"(xa_be_wasm_pro_body(nullptr, nullptr, mc)),
    "__wasm_pro_ng"(xa_be_wasm_pro_body(true, nullptr, mc)),
    "__wasm_pro_v"(xa_be_wasm_pro_body(nullptr, true, mc)),
    "__wasm_pro_v_ng"(xa_be_wasm_pro_body(true, true, mc)),
    "__wasm_pro0"(xa_be_wasm_pro0_body(nullptr, mc)),
    "__wasm_pro0_ng"(xa_be_wasm_pro0_body(true, mc)),
    "__wasm_epi"(al_list(
      al_list(int64_t{126}, int64_t{127}),
      xa_be_wasm_asm(
        nullptr,
        gget(xa_be_wasm_g_fp()),
        ltee(int64_t{0}),
        op(int64_t{167}),
        mem(int64_t{41}, int64_t{3}, int64_t{0}),
        gset(xa_be_wasm_g_fp()),
        lget(int64_t{0}),
        i64(int64_t{8}),
        op(int64_t{124}),
        gset(xa_be_wasm_g_ssp()),
        xa_be_wasm_sync_tsb_opt(int64_t{1}, mc)
      )
    )),
    "__wasm_epi1"(al_list(
      al_list(int64_t{126}, int64_t{127}),
      xa_be_wasm_asm(
        nullptr,
        i32(int64_t{1}),
        gset(xa_be_wasm_g_mvn()),
        gget(xa_be_wasm_g_fp()),
        ltee(int64_t{0}),
        op(int64_t{167}),
        mem(int64_t{41}, int64_t{3}, int64_t{0}),
        gset(xa_be_wasm_g_fp()),
        lget(int64_t{0}),
        i64(int64_t{8}),
        op(int64_t{124}),
        gset(xa_be_wasm_g_ssp()),
        xa_be_wasm_sync_tsb_opt(int64_t{1}, mc)
      )
    )),
    "__wasm_try_alloc"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        gget(xa_be_wasm_g_hp()),
        lget(int64_t{0}),
        op(int64_t{124}),
        ltee(int64_t{1}),
        gget(xa_be_wasm_g_hp()),
        op(int64_t{90}),
        lget(int64_t{1}),
        gget(xa_be_wasm_g_hl()),
        op(int64_t{88}),
        op(int64_t{113}),
        gget(xa_be_wasm_g_gc_stress()),
        op(int64_t{69}),
        op(int64_t{113}),
        if_(int64_t{126}),
        gget(xa_be_wasm_g_hp()),
        lget(int64_t{1}),
        gset(xa_be_wasm_g_hp()),
        else_(),
        i64(int64_t{0}),
        end()
      )
    )),
    "__wasm_alloc_hdr"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        call_fn("__wasm_try_alloc", mc),
        ltee(int64_t{2}),
        op(int64_t{80}),
        if_(int64_t{64}),
        lget(int64_t{0}),
        call_fn("rt_alloc_slow", mc),
        lset(int64_t{2}),
        end(),
        lget(int64_t{2}),
        op(int64_t{167}),
        lget(int64_t{1}),
        mem(int64_t{55}, int64_t{3}, int64_t{0}),
        lget(int64_t{2})
      )
    )),
    else_(xa_be_wasm_diet_stub_body(nm, mc))
  );
}

/// Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
/// write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
/// proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
[[nodiscard]] AlVal xa_be_wasm_fatal_stub_body(auto lbl, auto n, auto mc) {
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(int64_t{2}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_addr64(lbl, int64_t{0}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i64_const(n, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_write", mc), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_drop(_x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_i64_const(int64_t{1}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_exit", mc), _x_th_7);
  return xa_obj_wasm_unreachable(_x_th_8);
}

/// Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
/// Omitted when closed-world analysis proves the module never enters an arena.
[[nodiscard]] AlVal xa_be_wasm_unwind_arena_to(auto tgt, auto mc, auto acc) {
  const auto caps = al_get(mc, "caps");
  if ((!al_is_null(caps)) && al_is_null(al_get(caps, "uses-arena"))) {
    return acc;
  } else {
    const auto uw = xa_be_wasm_fn_info("rt_w2p_wasm_arena_unwind", mc);
    const auto a0 = [&]() -> AlVal {
      if (al_is_null(uw)) {
        return acc;
      } else {
        return xa_be_wasm_asm(
          acc,
          i32(xa_be_wasm_tc_arena_save()),
          mem(int64_t{41}, int64_t{3}, int64_t{0}),
          i64(int64_t{0}),
          op(int64_t{82}),
          if_(int64_t{64}),
          gget(xa_be_wasm_g_ssp()),
          call(al_nth(int64_t{0}, uw)),
          end()
        );
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_arena_depth(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_acc_append(tgt, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{82}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_if(int64_t{64}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_acc_append(tgt, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_i64_const(int64_t{1}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_arena_unwind_to_depth", mc), _x_th_8);
    return xa_obj_wasm_end(_x_th_9);
  }
}

/// Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
/// only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
[[nodiscard]] AlVal xa_be_wasm_unwind_ffi_to(auto tgt, auto mc, auto acc) {
  const auto caps = al_get(mc, "caps");
  if ((!al_is_null(caps)) && al_is_null(al_get(caps, "uses-ffi-cleanup"))) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_ffi_top(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_acc_append(tgt, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{82}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_if(int64_t{64}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_acc_append(tgt, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cleanup_unwind", mc), _x_th_7);
    return xa_obj_wasm_end(_x_th_8);
  }
}

/// Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode.
[[nodiscard]] AlVal xa_be_wasm_set_cstr_top(auto tgt, auto mc, auto acc) {
  if (al_truthy(al_get(mc, "mcu-nogc"))) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_cstr_top(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_acc_append(tgt, _x_th_2);
    return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, _x_th_3);
  }
}

/// Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
/// point saved on entry, releasing the arenas and FFI buffers the activation left behind.
[[nodiscard]] AlVal xa_be_wasm_restore_state_body(auto mc) {
  return xa_be_wasm_asm(
    nullptr,
    lget(int64_t{0}),
    gset(xa_be_wasm_g_ssp()),
    lget(int64_t{1}),
    gset(xa_be_wasm_g_fp()),
    xa_be_wasm_sync_tsb_from_fp(int64_t{6}),
    xa_be_wasm_unwind_arena_to(xa_obj_wasm_local_get(int64_t{2}, nullptr), mc),
    xa_be_wasm_unwind_ffi_to(xa_obj_wasm_local_get(int64_t{3}, nullptr), mc),
    xa_be_wasm_set_cstr_top(xa_obj_wasm_local_get(int64_t{4}, nullptr), mc),
    lget(int64_t{5}),
    gset(xa_be_wasm_g_imp_rec())
  );
}

/// Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top.
[[nodiscard]] AlVal xa_be_wasm_restore_imp_rec(auto mc, auto acc) {
  const auto rec = xa_obj_wasm_local_get(int64_t{0}, nullptr);
  return xa_be_wasm_asm(
    acc,
    gget(xa_be_wasm_g_imp_rec()),
    op(int64_t{167}),
    lset(int64_t{0}),
    lget(int64_t{0}),
    op(int64_t{173}),
    gset(xa_be_wasm_g_ssp()),
    lget(int64_t{0}),
    mem(int64_t{41}, int64_t{3}, int64_t{8}),
    gset(xa_be_wasm_g_fp()),
    xa_be_wasm_sync_tsb_from_fp(int64_t{1}),
    xa_be_wasm_unwind_arena_to(
      xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{16}, rec),
      mc
    ),
    xa_be_wasm_unwind_ffi_to(xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{24}, rec), mc),
    xa_be_wasm_set_cstr_top(xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{32}, rec), mc)
  );
}

/// Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
/// $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
/// (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
/// routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
[[nodiscard]] AlVal xa_be_wasm_host_return_body(auto mc) {
  return xa_be_wasm_asm(
    nullptr,
    call_fn("rt_wasm_sync_memlim", mc),
    xa_be_wasm_restore_imp_rec(mc),
    lget(int64_t{0}),
    mem(int64_t{41}, int64_t{3}, int64_t{40}),
    op(int64_t{167}),
    gset(xa_be_wasm_g_act()),
    lget(int64_t{0}),
    mem(int64_t{41}, int64_t{3}, int64_t{0}),
    gset(xa_be_wasm_g_imp_rec()),
    lget(int64_t{0}),
    op(int64_t{173}),
    i64(xa_be_wasm_host_rec_size()),
    op(int64_t{124}),
    gset(xa_be_wasm_g_ssp())
  );
}

/// Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy.
[[nodiscard]] AlVal xa_be_wasm_poison_busy_handles(auto mc, auto acc) {
  const auto info = xa_be_wasm_fn_info("rt_ffi_handle_poison_busy", mc);
  if (al_is_null(info)) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(al_fx_add(xa_be_wasm_tc_base(), int64_t{73704}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i64_const(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{82}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_if(int64_t{64}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_call(al_nth(int64_t{0}, info), _x_th_6);
    return xa_obj_wasm_end(_x_th_7);
  }
}

/// Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
/// previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
/// import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
[[nodiscard]] AlVal xa_be_wasm_reset_state_body(auto mc) {
  const auto zero = xa_obj_wasm_i64_const(int64_t{0}, nullptr);
  return xa_be_wasm_asm(
    nullptr,
    gget(xa_be_wasm_g_imp_rec()),
    op(int64_t{80}),
    if_(int64_t{64}),
    i64(xa_be_wasm_shadow_hi(mc)),
    gset(xa_be_wasm_g_ssp()),
    i64(int64_t{0}),
    gset(xa_be_wasm_g_fp()),
    i32(int64_t{0}),
    gset(xa_be_wasm_g_tsb()),
    xa_be_wasm_unwind_arena_to(zero, mc),
    xa_be_wasm_unwind_ffi_to(zero, mc),
    xa_be_wasm_set_cstr_top(zero, mc),
    else_(),
    xa_be_wasm_restore_imp_rec(mc),
    end(),
    xa_be_wasm_poison_busy_handles(mc),
    i32(int64_t{0}),
    gset(xa_be_wasm_g_act())
  );
}

/// Root a variadic tail handoff before calling code that can allocate or enter another closure.
[[nodiscard]] AlVal xa_be_wasm_thunk_var(auto info, auto rvt, auto mc, auto acc) {
  const auto fx = xa_be_wasm_gen_fx(int64_t{3}, int64_t{1024});
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{1}),
    xa_be_wasm_addr32("rt_wasm_tail_argv", int64_t{0}),
    op(int64_t{70}),
    if_(al_if(al_is_null(rvt), [&]() { return int64_t{64}; }, [&]() { return rvt; })),
    xa_be_wasm_pro(fx, mc),
    lget(al_get(fx, "tsb")),
    lget(int64_t{1}),
    lget(int64_t{2}),
    i32(int64_t{3}),
    op(int64_t{116}),
    mcopy(),
    lget(int64_t{2}),
    op(int64_t{173}),
    lget(al_get(fx, "tsb")),
    op(int64_t{173}),
    call(al_nth(int64_t{0}, info)),
    xa_be_wasm_epi(fx, mc),
    else_(),
    lget(int64_t{2}),
    op(int64_t{173}),
    lget(int64_t{1}),
    op(int64_t{173}),
    call(al_nth(int64_t{0}, info)),
    end()
  );
}

/// Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`.
[[nodiscard]] AlVal xa_be_wasm_thunk_body(auto nm, auto mc) {
  const auto info = xa_be_wasm_fn_info(nm, mc);
  const auto ptys = al_nth(int64_t{1}, info);
  const auto n = xa_list_len(ptys);
  const auto rvt = xa_be_wasm_info_rvt(info);
  if (al_truthy(xa_be_wasm_variadic_p(nm, mc))) {
    const auto a = xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      gset(xa_be_wasm_g_clo()),
      xa_be_wasm_thunk_var(info, rvt, mc)
    );
    return xa_be_wasm_thunk_ret(rvt, a);
  } else {
    const auto a0 = xa_be_wasm_asm(
      nullptr,
      lget(int64_t{2}),
      i32(n),
      op(int64_t{71}),
      if_(int64_t{64}),
      lget(int64_t{0}),
      lget(int64_t{2}),
      op(int64_t{173}),
      call_fn("rt_err_arity_clo", mc),
      unreach(),
      end(),
      lget(int64_t{0}),
      gset(xa_be_wasm_g_clo())
    );
    const auto a1 = xa_be_wasm_thunk_args(ptys, int64_t{0}, a0);
    if ((!(al_truthy(al_nth(int64_t{4}, info)))) && (!al_is_null(rvt)) && (rvt == int64_t{126})) {
      return xa_be_wasm_rcall(al_nth(int64_t{0}, info), mc, a1);
    } else {
      return xa_be_wasm_thunk_ret(
        rvt,
        xa_be_wasm_call_legacy(info, xa_obj_wasm_call(al_nth(int64_t{0}, info), a1))
      );
    }
  }
}

/// Load thunk arguments argv[i] converted to the callee's parameter valtypes.
[[nodiscard]] AlVal xa_be_wasm_thunk_args(auto ptys, auto i, auto acc) {
  if (al_is_null(ptys)) {
    return acc;
  } else {
    return xa_be_wasm_thunk_args(
      al_tail(ptys),
      al_fx_add(i, int64_t{1}),
      xa_be_wasm_conv(
        int64_t{126},
        xa_be_wasm_vt(al_head(ptys)),
        xa_obj_wasm_mem(
          int64_t{41},
          int64_t{3},
          al_fx_mul(int64_t{8}, i),
          xa_obj_wasm_local_get(int64_t{1}, acc)
        )
      )
    );
  }
}

/// Convert a thunk callee's primary result to the uniform i64 result.
[[nodiscard]] AlVal xa_be_wasm_thunk_ret(auto rvt, auto acc) {
  if (al_is_null(rvt)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _x_th_2);
    return xa_obj_wasm_i64_const(int64_t{7}, _x_th_3);
  } else {
    return xa_be_wasm_conv(rvt, int64_t{126}, acc);
  }
}

/// The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
/// instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
/// Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
/// Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
[[nodiscard]] AlVal xa_be_wasm_rt_ffi_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_ffi_take",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("avail"), al_sym("i64")),
        sexp(al_sym("link"), al_sym("i64")),
        sexp(al_sym("next"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("avail"), al_sym("sz")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("+"), al_sym("h"), al_sym("sz")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rem")),
            int64_t{0},
            al_sym("next")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rem")),
            int64_t{8},
            sexp(al_sym("-"), al_sym("avail"), al_sym("sz"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("link")),
            int64_t{0},
            al_sym("rem")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("link")),
          int64_t{0},
          al_sym("next")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("h")),
        int64_t{8},
        sexp(al_sym("or"), al_sym("sz"), int64_t{1})
      ),
      sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("h"), int64_t{16}))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_ffi_grow",
      sexp(
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("last"), al_sym("i64")),
        sexp(al_sym("last-link"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("head"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_ffi_free_head")),
          sexp(
            al_sym("extent-cell"),
            al_sym("i64"),
            sexp(al_sym("sym-addr"), "rt_wasm_ffi_extent")
          ),
          sexp(
            al_sym("extent"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("extent-cell")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("extent")),
              int64_t{8}
            )
          ),
          sexp(al_sym("mm"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_mm_brk")),
          sexp(
            al_sym("brk"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mm")), int64_t{0})
          ),
          sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("+"), al_sym("brk"), int64_t{16})),
          sexp(al_sym("link"), al_sym("i64"), al_sym("last"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("brk"), al_sym("end")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("h"), al_sym("brk")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("last"), al_sym("head")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("+"),
                    al_sym("last"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("last")),
                      int64_t{8}
                    )
                  ),
                  al_sym("brk")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("h"), al_sym("last")),
                  sexp(al_sym("set!"), al_sym("link"), al_sym("last-link"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("need"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), al_sym("h"), al_sym("sz"), int64_t{65535}),
                int64_t{-65536}
              )
            ),
            sexp(
              al_sym("top"),
              al_sym("i64"),
              sexp(al_sym("shl"), sexp(al_sym("call"), "rt_wasm_memory_size"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("need"), al_sym("top")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_memory_grow",
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("need"), al_sym("top")), int64_t{16})
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("brk"), al_sym("end")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("brk")),
                int64_t{0},
                al_sym("extent")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("extent-cell")),
                int64_t{0},
                al_sym("brk")
              ),
              sexp(al_sym("set!"), al_sym("extent"), al_sym("brk"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("extent")),
            int64_t{8},
            al_sym("need")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("mm")),
            int64_t{0},
            al_sym("need")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_wasm_ffi_take",
              al_sym("h"),
              al_sym("sz"),
              sexp(al_sym("-"), al_sym("need"), al_sym("h")),
              al_sym("link"),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_ffi_alloc",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("n"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("n"), int64_t{16})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{15}), int64_t{-16}),
              int64_t{16}
            )
          ),
          sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_ffi_free_head")),
          sexp(al_sym("prev-link"), al_sym("i64"), al_sym("prev")),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("prev")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("csz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              ),
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("csz"), al_sym("sz")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_ffi_take",
                  al_sym("cur"),
                  al_sym("sz"),
                  al_sym("csz"),
                  al_sym("prev"),
                  al_sym("nxt")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("prev-link"), al_sym("prev")),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_wasm_ffi_grow",
            al_sym("sz"),
            al_sym("prev"),
            al_sym("prev-link")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_ffi_free",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_ffi_base"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("p"), sexp(al_sym("+"), al_sym("base"), int64_t{32})),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("p"), int64_t{15}), int64_t{0})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("n"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("n"), int64_t{16})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("-"), al_sym("p"), int64_t{16})),
            sexp(
              al_sym("sz"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{15}), int64_t{-16}),
                int64_t{16}
              )
            ),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("h"), al_sym("sz"))),
            sexp(
              al_sym("extent"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_wasm_ffi_extent")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("extent"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("h"), sexp(al_sym("+"), al_sym("extent"), int64_t{16}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("extent"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("extent")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("extent"), int64_t{0}),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u>"),
              al_sym("end"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("extent")),
                int64_t{8}
              )
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{8}),
              sexp(al_sym("or"), al_sym("sz"), int64_t{1})
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_fl_put",
                  sexp(al_sym("sym-addr"), "rt_wasm_ffi_free_head"),
                  al_sym("h"),
                  al_sym("end"),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  );
}

/// A minimal framed function context for generated code with np params and n GC slots.
[[nodiscard]] AlVal xa_be_wasm_gen_fx(auto np, auto n) {
  [[maybe_unused]] const auto _x_th_1 = AlMap{};
  [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("name", "__wasm_gen", _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("loc", AlMap{}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("lvt", AlMap{}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput("ta", np, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput("tb", al_fx_add(np, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_mput("tc", al_fx_add(np, int64_t{2}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_mput("tf", al_fx_add(np, int64_t{3}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_mput("tf2", al_fx_add(np, int64_t{4}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_mput("tg", al_fx_add(np, int64_t{5}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_wasm_mput("tg2", al_fx_add(np, int64_t{6}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_wasm_mput("ti", al_fx_add(np, int64_t{7}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_wasm_mput("ti2", al_fx_add(np, int64_t{8}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_wasm_mput("tpc", al_fx_add(np, int64_t{9}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_wasm_mput("tsb", al_fx_add(np, int64_t{10}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_wasm_mput("tlow", al_fx_add(np, int64_t{11}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_wasm_mput("tprev", al_fx_add(np, int64_t{12}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_wasm_mput("slots", AlMap{}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_wasm_mput("K", n, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_be_wasm_mput("S", int64_t{0}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_be_wasm_mput("N", n, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_be_wasm_mput("R", int64_t{0}, _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_wasm_mput("framed", true, _x_th_22);
  return xa_be_wasm_mput("res", nullptr, _x_th_23);
}

/// Local valtypes of a generated function context (the 13 standard temps).
[[nodiscard]] AlVal xa_be_wasm_gen_locals() {
  return al_list(
    int64_t{126},
    int64_t{126},
    int64_t{126},
    int64_t{124},
    int64_t{124},
    int64_t{125},
    int64_t{125},
    int64_t{127},
    int64_t{127},
    int64_t{127},
    int64_t{127},
    int64_t{127},
    int64_t{126}
  );
}

/// Push frame slot k's value.
[[nodiscard]] AlVal xa_be_wasm_slot_get(auto k, auto fx, auto acc) {
  return xa_obj_wasm_mem(
    int64_t{41},
    int64_t{3},
    al_fx_mul(int64_t{8}, k),
    xa_obj_wasm_local_get(al_get(fx, "tsb"), acc)
  );
}

/// Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k.
[[nodiscard]] AlVal xa_be_wasm_slot_put(auto k, auto push_rev, auto fx, auto acc) {
  return xa_obj_wasm_mem(
    int64_t{55},
    int64_t{3},
    al_fx_mul(int64_t{8}, k),
    xa_be_wasm_acc_append(push_rev, xa_obj_wasm_local_get(al_get(fx, "tsb"), acc))
  );
}

/// Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables).
[[nodiscard]] AlVal xa_be_wasm_q_intern(auto qv, auto mc) {
  if (al_is_null(qv)) {
    return mc;
  } else if (al_is_sym(qv)) {
    if (al_equal(al_string_downcase(al_str(qv)), "t")) {
      return mc;
    } else {
      return al_put(mc, "cmod", al_tail(xa_cmod_intern_sym(al_string_downcase(al_str(qv)), al_get(mc, "cmod"))));
    }
  } else if (al_is_int(qv) && (!al_is_f64(qv)) && (!al_truthy(xa_be_a64_fixnum_fits(qv)))) {
    return al_put(mc, "cmod", al_tail(xa_cmod_intern_big(al_str(qv), al_get(mc, "cmod"))));
  } else if (al_is_pair(qv)) {
    return xa_be_wasm_q_intern_list(qv, mc);
  } else {
    return mc;
  }
}

/// Pre-intern each element of a quoted list spine (and its dotted tail).
[[nodiscard]] AlVal xa_be_wasm_q_intern_list(auto xs, auto mc) {
  if (al_is_null(xs)) {
    return mc;
  } else if (al_is_pair(xs)) {
    return xa_be_wasm_q_intern_list(al_tail(xs), xa_be_wasm_q_intern(al_head(xs), mc));
  } else {
    return xa_be_wasm_q_intern(xs, mc);
  }
}

/// Pre-intern all quotes of the cmod.
[[nodiscard]] AlVal xa_be_wasm_q_intern_all(auto quos, auto mc) {
  if (al_is_null(quos)) {
    return mc;
  } else {
    return xa_be_wasm_q_intern_all(al_tail(quos), xa_be_wasm_q_intern(al_tail(al_head(quos)), mc));
  }
}

/// Schedule reversed list elements without consuming one shadow slot per spine node.
[[nodiscard]] AlVal xa_be_wasm_q_pairs(auto elems, auto d, auto tasks) {
  if (al_is_null(elems)) {
    return tasks;
  } else {
    return xa_be_wasm_q_pairs(
      al_tail(elems),
      d,
      al_cons(al_list(al_sym("visit"), al_fx_add(d, int64_t{1}), al_head(elems)), al_cons(al_list(al_sym("pair"), d, nullptr), tasks))
    );
  }
}

/// Schedule vector elements into consecutive, GC-visible shadow slots.
[[nodiscard]] AlVal xa_be_wasm_q_vector(auto rev, auto k, auto tasks) {
  if (al_is_null(rev)) {
    return tasks;
  } else {
    return xa_be_wasm_q_vector(
      al_tail(rev),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_list(al_sym("visit"), k, al_head(rev)), tasks)
    );
  }
}

/// Emit an atomic quote value; compound values are handled by the worklist.
[[nodiscard]] AlVal xa_be_wasm_q_atom(auto qv, auto mc) {
  if (al_is_null(qv)) {
    return al_cons(xa_obj_wasm_i64_const(int64_t{7}, nullptr), mc);
  } else if (al_is_str(qv)) {
    return xa_be_wasm_str_const(qv, mc, nullptr);
  } else if (al_is_sym(qv)) {
    return xa_be_wasm_sym_const(al_str(qv), mc, nullptr);
  } else if (al_is_f64(qv)) {
    return xa_be_wasm_static_f64_box(xa_be_a64_f64_to_bits(qv), mc, nullptr);
  } else if (al_is_int(qv)) {
    return xa_be_wasm_int_val(qv, mc, nullptr);
  } else {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: quoted literal ", al_format_sexp(qv))));
  }
}

/// Construct quote objects in postorder, leaving every intermediate rooted across calls.
[[nodiscard]] AlVal xa_be_wasm_q_work(auto tasks, auto fx, auto mc, auto acc) {
  if (al_is_null(tasks)) {
    return al_cons(acc, mc);
  } else {
    const auto op = al_nth(int64_t{0}, al_head(tasks));
    const auto d = al_nth(int64_t{1}, al_head(tasks));
    const auto rest = al_tail(tasks);
    const auto qv = al_nth(int64_t{2}, al_head(tasks));
    if (al_eq(op, al_sym("pair"))) {
      const auto call = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = nullptr;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_slot_get(al_fx_add(d, int64_t{1}), fx, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_slot_get(d, fx, _x_th_2);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_cons", mc), _x_th_3);
      }();
      return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc));
    } else if (al_eq(op, al_sym("map"))) {
      const auto call = xa_obj_wasm_call(
        xa_be_wasm_fidx("rt_b_map_from_pairs", mc),
        xa_be_wasm_slot_get(al_fx_add(d, int64_t{1}), fx, nullptr)
      );
      return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc));
    } else if (al_eq(op, al_sym("vec"))) {
      const auto call = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = nullptr;
        [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(qv, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i32_const(al_fx_mul(int64_t{8}, al_fx_add(d, int64_t{1})), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{106}, _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_op(int64_t{173}, _x_th_5);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_vec", mc), _x_th_6);
      }();
      return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc));
    } else if (al_eq(op, al_sym("vset"))) {
      const auto a1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_slot_get(d, fx, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, qv)), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_slot_get(al_fx_add(d, int64_t{1}), fx, _x_th_4);
        return xa_obj_wasm_call(xa_be_wasm_fidx("rt_rem_slot", mc), _x_th_5);
      }();
      return xa_be_wasm_q_work(rest, fx, mc, a1);
    } else if (d >= al_get(fx, "N")) {
      throw std::runtime_error(al_str("unsupported on wasm32: quoted literal exceeds startup shadow slots"));
    } else if (al_is_pair(qv) && al_eq(al_head(qv), al_sym("__xa_vec_lit"))) {
      if (!al_truthy(xa_air_proper_list_p(al_tail(qv)))) {
        throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
      } else {
        const auto n = xa_list_len(al_tail(qv));
        if (n >= int64_t{32}) {
          if (al_fx_add(d, int64_t{1}) >= al_get(fx, "N")) {
            throw std::runtime_error(al_str("unsupported on wasm32: quoted vector exceeds startup shadow slots"));
          } else {
            const auto alloc = [&]() -> AlVal {
              [[maybe_unused]] const auto _x_th_1 = nullptr;
              [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(n, _x_th_1);
              return xa_obj_wasm_call(xa_be_wasm_fidx("rt_w2p_alloc_vec_nil", mc), _x_th_2);
            }();
            const auto a1 = xa_be_wasm_slot_put(d, alloc, fx, acc);
            return xa_be_wasm_q_work(
              xa_be_wasm_q_vec_fill(al_reverse(al_tail(qv)), d, al_fx_sub(n, int64_t{1}), rest),
              fx,
              mc,
              a1
            );
          }
        } else if (al_fx_add(d, n) >= al_get(fx, "N")) {
          throw std::runtime_error(al_str("unsupported on wasm32: quoted vector exceeds startup shadow slots"));
        } else {
          return xa_be_wasm_q_work(
            xa_be_wasm_q_vector(
              al_reverse(al_tail(qv)),
              al_fx_add(d, n),
              al_cons(al_list(al_sym("vec"), d, n), rest)
            ),
            fx,
            mc,
            acc
          );
        }
      }
    } else if (al_is_pair(qv) && al_eq(al_head(qv), al_sym("__xa_map_lit"))) {
      return xa_be_wasm_q_work(
        al_cons(al_list(al_sym("visit"), al_fx_add(d, int64_t{1}), al_tail(qv)), al_cons(al_list(al_sym("map"), d, nullptr), rest)),
        fx,
        mc,
        acc
      );
    } else if (al_is_pair(qv)) {
      const auto sp = xa_qpair_split(qv, nullptr);
      return xa_be_wasm_q_work(
        al_cons(al_list(al_sym("visit"), d, al_tail(sp)), xa_be_wasm_q_pairs(al_reverse(al_head(sp)), d, rest)),
        fx,
        mc,
        acc
      );
    } else {
      const auto r = xa_be_wasm_q_atom(qv, mc);
      return xa_be_wasm_q_work(rest, fx, al_tail(r), xa_be_wasm_slot_put(d, al_head(r), fx, acc));
    }
  }
}

/// Build a quoted value into one slot, using higher slots as rooted scratch.
[[nodiscard]] AlVal xa_be_wasm_qbuild(auto qv, auto d, auto fx, auto mc, auto acc) {
  return xa_be_wasm_q_work(al_list(al_list(al_sym("visit"), d, qv)), fx, mc, acc);
}

/// Emit construction of every quoted aggregate into its xq_N slot.
[[nodiscard]] AlVal xa_be_wasm_init_quotes(auto quos, auto fx, auto mc, auto acc) {
  if (al_is_null(quos)) {
    return al_cons(acc, mc);
  } else {
    const auto ent = al_head(quos);
    const auto r = xa_be_wasm_qbuild(al_tail(ent), int64_t{0}, fx, mc, acc);
    const auto lbl = xa_obj_sym("xq_", al_head(ent), al_get(al_tail(r), "cmod"));
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_addr32(lbl, int64_t{0}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_slot_get(int64_t{0}, fx, _x_th_2);
      return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, _x_th_3);
    }();
    return xa_be_wasm_init_quotes(al_tail(quos), fx, al_tail(r), a1);
  }
}

/// Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
/// recorded in mc, program init).
[[nodiscard]] AlVal xa_be_wasm_gen_rt_init(auto mc) {
  const auto tc = xa_be_wasm_tc_base();
  const auto a = xa_be_wasm_asm(
    nullptr,
    gget(xa_be_wasm_g_inited()),
    i32(int64_t{2}),
    op(int64_t{78}),
    if_(int64_t{64}),
    ret(),
    end(),
    gget(xa_be_wasm_g_inited()),
    if_(int64_t{64}),
    xa_be_wasm_exit_throw(mc),
    end(),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_inited()),
    i64(int64_t{1152921504606846980LL}),
    gset(xa_be_wasm_g_leaf_err()),
    xa_be_wasm_init_try(mc),
    i32(tc),
    i64(tc),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    i32((tc + int64_t{504})),
    i64((al_truthy(al_get(mc, "mcu-nogc")) ? int64_t{12288} : int64_t{266240})),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    xa_be_wasm_init_sync_memlim(mc),
    xa_be_wasm_addr32("rt_wasm_mm_brk", int64_t{0}),
    xa_be_wasm_addr64("rt_wasm_mmap_base", int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    xa_be_wasm_init_ffi_arena(mc),
    i64(xa_be_wasm_shadow_hi(mc)),
    gset(xa_be_wasm_g_ssp()),
    i64(int64_t{0}),
    gset(xa_be_wasm_g_fp()),
    i64(int64_t{0}),
    i64(int64_t{0}),
    i64(xa_be_wasm_mg(mc, "nursery")),
    call_fn("rt_init_main_tc", mc),
    xa_be_wasm_init_call_prog(mc),
    xa_be_wasm_init_gc_stress(mc),
    i32(int64_t{2}),
    gset(xa_be_wasm_g_inited()),
    i64(int64_t{0}),
    gset(xa_be_wasm_g_leaf_err()),
    xa_be_wasm_init_catch(mc)
  );
  return al_list("__wasm_rt_init", nullptr, nullptr, nullptr, a);
}

/// Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init.
// local
[[nodiscard]] AlVal xa_be_wasm_init_gc_stress(auto mc, auto acc) {
  if (al_truthy(al_get(al_get(mc, "caps"), "uses-heap")) &&
    (!(al_is_null(xa_be_wasm_fn_info("rt_gc_run", mc))))) {
    return xa_be_wasm_asm(
      acc,
      gget(xa_be_wasm_g_gc_stress()),
      if_(int64_t{64}),
      call_fn("rt_gc_run", mc),
      end()
    );
  } else {
    return acc;
  }
}

/// Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms.
[[nodiscard]] AlVal xa_be_wasm_init_call_prog(auto mc, auto acc) {
  if (al_truthy(al_get(mc, "has-init"))) {
    return xa_obj_wasm_call(xa_be_wasm_fidx("xa_init_program", mc), acc);
  } else {
    return acc;
  }
}

/// Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1).
[[nodiscard]] AlVal xa_be_wasm_init_try(auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-eh"))) {
    return acc;
  } else {
    return xa_obj_wasm_try(int64_t{64}, acc);
  }
}

/// Close the initializer try: a host exception marks initialization failed (-1) and propagates.
[[nodiscard]] AlVal xa_be_wasm_init_catch(auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-eh"))) {
    return acc;
  } else {
    return xa_be_wasm_asm(
      acc,
      catch_all(),
      i32(int64_t{-1}),
      gset(xa_be_wasm_g_inited()),
      rethrow(int64_t{0}),
      end()
    );
  }
}

/// Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
/// in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
/// shadow stack, arenas and FFI buffers first; then mark wasm code as running.
[[nodiscard]] AlVal xa_be_wasm_enter(auto mc, auto acc) {
  return xa_be_wasm_asm(
    acc,
    call_fn("rt_wasm_sync_memlim", mc),
    gget(xa_be_wasm_g_act()),
    if_(int64_t{64}),
    call_fn("rt_wasm_reset_state", mc),
    end(),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_act())
  );
}

/// Leave wasm for the host: clear the in-wasm flag.
[[nodiscard]] AlVal xa_be_wasm_leave(auto acc) {
  return xa_obj_wasm_global_set(xa_be_wasm_g_act(), xa_obj_wasm_i32_const(int64_t{0}, acc));
}

/// Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack).
[[nodiscard]] AlVal xa_be_wasm_restore_state(auto sv, auto mc, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(sv),
    lget(al_fx_add(sv, int64_t{1})),
    lget(al_fx_add(sv, int64_t{2})),
    lget(al_fx_add(sv, int64_t{3})),
    lget(al_fx_add(sv, int64_t{4})),
    lget(al_fx_add(sv, int64_t{5})),
    call_fn("rt_wasm_restore_state", mc)
  );
}

/// Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point.
[[nodiscard]] AlVal xa_be_wasm_state_locals() {
  return al_list(
    int64_t{126},
    int64_t{126},
    int64_t{126},
    int64_t{126},
    int64_t{126},
    int64_t{126}
  );
}

/// Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
/// export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
/// the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
[[nodiscard]] AlVal xa_be_wasm_gen_main(auto entry, auto mc) {
  const auto scr = xa_be_wasm_scratch(mc);
  const auto wasi = al_get(mc, "wasi");
  const auto sv = (al_truthy(wasi) ? int64_t{2} : int64_t{1});
  const auto einfo = al_if(al_is_null(entry), [&]() { return nullptr; }, [&]() { return xa_be_wasm_fn_info(entry, mc); });
  (void)([&]() -> AlVal {
    if (al_is_pair(einfo) && al_is_pair(al_nth(int64_t{1}, einfo))) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: entry function requires arguments: ", entry)));
    } else {
      return true;
    }
  }());
  const auto call_entry = [&]() -> AlVal {
    if (al_is_null(einfo)) {
      return xa_obj_wasm_i64_const(int64_t{7}, nullptr);
    } else if (al_is_null(xa_be_wasm_info_rvt(einfo))) {
      return xa_obj_wasm_i64_const(int64_t{7}, xa_obj_wasm_call(al_nth(int64_t{0}, einfo), nullptr));
    } else {
      return xa_be_wasm_conv(
        xa_be_wasm_info_rvt(einfo),
        int64_t{126},
        xa_be_wasm_call_legacy(einfo, xa_obj_wasm_call(al_nth(int64_t{0}, einfo), nullptr))
      );
    }
  }();
  const auto body = xa_be_wasm_asm(
    nullptr,
    call_fn("__wasm_rt_init", mc),
    xa_be_wasm_acc_append(call_entry),
    ltee(int64_t{0}),
    i64(int64_t{7}),
    op(int64_t{131}),
    op(int64_t{80}),
    if_(int64_t{127}),
    lget(int64_t{0}),
    i64(int64_t{3}),
    op(int64_t{135}),
    op(int64_t{167}),
    else_(),
    i32(int64_t{0}),
    end()
  );
  const auto dflt = xa_be_wasm_asm(
    nullptr,
    i32((scr + int64_t{8})),
    mem(int64_t{40}, int64_t{2}, int64_t{0})
  );
  const auto a0 = xa_be_wasm_helper_guard(sv, int64_t{127}, body, dflt, mc);
  if (al_truthy(wasi)) {
    return al_list(
      "_start",
      nullptr,
      nullptr,
      xa_append_fast(al_list(int64_t{126}, int64_t{127}), xa_be_wasm_state_locals()),
      xa_be_wasm_asm(
        a0,
        ltee(int64_t{1}),
        if_(int64_t{64}),
        lget(int64_t{1}),
        call_fn("wasi_proc_exit", mc),
        end()
      )
    );
  } else {
    return al_list(
      "main",
      nullptr,
      al_list(int64_t{127}),
      al_cons(int64_t{126}, xa_be_wasm_state_locals()),
      a0
    );
  }
}

/// Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
/// its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
[[nodiscard]] AlVal xa_be_wasm_ffi_in(auto ty, auto mc, auto acc) {
  const auto s = al_str(ty);
  return xa_be_wasm_str_case(
    s,
    "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), acc)),
    "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), acc)),
    "i32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), al_cons(int64_t{172}, acc))),
    "u32"("c-ptr")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), al_cons(int64_t{173}, acc))),
    "bool"(xa_be_wasm_asm(
      acc,
      i32(int64_t{255}),
      cons(int64_t{113}),
      cons(int64_t{173}),
      call_fn("rt_ffi_bool_to_val", mc)
    )),
    "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), acc)),
    "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), al_cons(int64_t{187}, acc))),
    "c-str"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cstr_to_val", mc), al_cons(int64_t{173}, acc))),
    else_(al_error(al_cat("unsupported on wasm32: export-c parameter type ", s)))
  );
}

/// Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void.
[[nodiscard]] AlVal xa_be_wasm_ffi_out(auto ty, auto mc, auto acc) {
  const auto s = al_str(ty);
  return xa_be_wasm_str_case(
    s,
    "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i64", mc), acc)),
    "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u64", mc), acc)),
    "i32"(al_cons(int64_t{167}, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i32", mc), acc))),
    "u32"("c-ptr")(al_cons(int64_t{167}, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u32", mc), acc))),
    "bool"(al_cons(int64_t{167}, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_bool", mc), acc))),
    "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f64", mc), acc)),
    "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f32", mc), acc)),
    "void"(xa_obj_wasm_drop(acc)),
    "c-str"(al_error("unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)")),
    else_(al_error(al_cat("unsupported on wasm32: export-c result type ", s)))
  );
}

/// Error sentinel value of an FFI result valtype for export-c error returns.
[[nodiscard]] AlVal xa_be_wasm_ffi_err_val(auto ty, auto on_err, auto acc) {
  const auto vt = xa_be_wasm_ffi_vt(ty);
  const auto s = al_str(ty);
  const auto v = al_if(al_is_null(on_err), [&]() { return int64_t{0}; }, [&]() { return on_err; });
  if (al_equal(s, "void")) {
    return acc;
  } else if (vt == int64_t{126}) {
    return xa_obj_wasm_i64_const(v, acc);
  } else if (vt == int64_t{124}) {
    return xa_obj_wasm_f64_const_bits(int64_t{0}, acc);
  } else if (vt == int64_t{125}) {
    return xa_obj_wasm_f32_const_bits(int64_t{0}, acc);
  } else {
    return xa_obj_wasm_i32_const(v, acc);
  }
}

/// Zero/sentinel value of an FFI result valtype for error returns.
[[nodiscard]] AlVal xa_be_wasm_ffi_zero(auto ty, auto acc) {
  return xa_be_wasm_ffi_err_val(ty, int64_t{0}, acc);
}

/// Push frame slots 0..n-1.
[[nodiscard]] AlVal xa_be_wasm_push_slots(auto i, auto n, auto fx, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_wasm_push_slots(al_fx_add(i, int64_t{1}), n, fx, xa_be_wasm_slot_get(i, fx, acc));
  }
}

/// Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
/// marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
/// restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
[[nodiscard]] AlVal xa_be_wasm_gen_export(auto d, auto mc) {
  const auto csym = xa_ffi_exp_c_sym(d);
  const auto afn = xa_ffi_exp_alien_fn(d);
  const auto ps = xa_ffi_exp_params(d);
  const auto ret = xa_ffi_exp_ret(d);
  const auto np = xa_list_len(ps);
  const auto pvts = xa_be_wasm_ffi_pvts(ps, nullptr);
  const auto nwp = xa_list_len(pvts);
  const auto rvt = al_if(al_equal(al_str(ret), "void"), [&]() { return nullptr; }, [&]() { return xa_be_wasm_ffi_vt(ret); });
  const auto info = xa_be_wasm_fn_info(afn, mc);
  (void)([&]() -> AlVal {
    if (al_is_null(info)) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: export-c target not found: ", al_str(afn))));
    } else {
      return true;
    }
  }());
  if (al_truthy(xa_be_wasm_o(mc, "no-eh")) &&
    al_truthy([&]() -> AlVal {
      const auto imps = al_get(mc, "imports");
      const auto caps = al_get(mc, "caps");
      const auto nogc = al_get(mc, "nogc");
      return al_and(
        (al_is_null(imps) || (al_len(imps) == int64_t{0})),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_get(caps, "uses-heap")),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_get(caps, "uses-arena")),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_get(caps, "uses-ffi-cleanup")),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_is_null(al_get(nogc, al_str(afn))))),
                        [&]() -> AlVal {
                          return xa_be_wasm_mcu_marshals_nogc_p(nogc, mc);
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
    al_truthy(xa_be_wasm_exp_nogc_int_p(d))) {
    return xa_be_wasm_gen_export_mcu(csym, pvts, rvt, ps, info, ret, mc);
  } else {
    const auto fx = al_put(xa_be_wasm_gen_fx(
      nwp,
      al_if((np > int64_t{0}), [&]() { return np; }, [&]() { return int64_t{1}; })
    ), "has-hnd", true);
    const auto sv = al_fx_add(nwp, int64_t{13});
    const auto bt = al_if(al_is_null(rvt), [&]() { return int64_t{64}; }, [&]() { return rvt; });
    const auto call = [&]() -> AlVal {
      const auto a = xa_obj_wasm_call(
        al_nth(int64_t{0}, info),
        xa_be_wasm_push_slots(int64_t{0}, np, fx, nullptr)
      );
      if (al_is_null(xa_be_wasm_info_rvt(info))) {
        return xa_obj_wasm_i64_const(int64_t{7}, a);
      } else {
        return xa_be_wasm_conv(
          xa_be_wasm_info_rvt(info),
          int64_t{126},
          xa_be_wasm_call_legacy(info, a)
        );
      }
    }();
    const auto body = xa_be_wasm_asm(
      nullptr,
      call_fn("__wasm_rt_init", mc),
      i32((xa_be_wasm_scratch(mc) + int64_t{24})),
      i32(int64_t{0}),
      mem(int64_t{54}, int64_t{2}, int64_t{0}),
      i32(xa_be_wasm_lasterr(mc)),
      i32(int64_t{0}),
      mem(int64_t{58}, int64_t{0}, int64_t{0}),
      i32(int64_t{2}),
      gset(xa_be_wasm_g_inited()),
      i64(int64_t{0}),
      gset(xa_be_wasm_g_leaf_err()),
      xa_be_wasm_pro(fx, mc),
      xa_be_wasm_exp_params(ps, int64_t{0}, fx, mc),
      xa_be_wasm_acc_append(call),
      xa_be_wasm_ffi_out(ret, mc)
    );
    const auto a0 = xa_be_wasm_helper_guard(
      sv,
      bt,
      body,
      xa_be_wasm_ffi_err_val(ret, xa_ffi_exp_on_error(d), nullptr),
      mc
    );
    return al_list(
      csym,
      pvts,
      al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); }),
      xa_append_fast(xa_be_wasm_gen_locals(), xa_be_wasm_state_locals()),
      a0
    );
  }
}

/// Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
/// ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
[[nodiscard]] AlVal xa_be_wasm_o(auto mc, auto k) {
  const auto o = al_get(mc, "wo");
  if (al_is_null(o)) {
    return nullptr;
  } else {
    return al_get(o, k);
  }
}

/// Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
/// save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
/// yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
/// runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
/// exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
/// top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
[[nodiscard]] AlVal xa_be_wasm_helper_guard(auto sv, auto bt, auto body, auto dflt, auto mc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-eh"))) {
    return xa_be_wasm_asm(
      nullptr,
      xa_be_wasm_enter(mc),
      xa_be_wasm_save_state(sv, mc),
      xa_be_wasm_acc_append(body),
      xa_be_wasm_restore_state(sv, mc),
      xa_be_wasm_leave()
    );
  } else {
    return xa_be_wasm_asm(
      nullptr,
      xa_be_wasm_enter(mc),
      xa_be_wasm_save_state(sv, mc),
      try_(bt),
      xa_be_wasm_acc_append(body),
      catch_(xa_be_wasm_exit_tag()),
      xa_be_wasm_poison_busy_handles(mc),
      xa_be_wasm_acc_append(dflt),
      catch_all(),
      xa_be_wasm_poison_busy_handles(mc),
      xa_be_wasm_restore_state(sv, mc),
      xa_be_wasm_leave(),
      rethrow(int64_t{0}),
      end(),
      xa_be_wasm_restore_state(sv, mc),
      xa_be_wasm_leave()
    );
  }
}

/// Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling).
[[nodiscard]] AlVal xa_be_wasm_exit_throw(auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-eh"))) {
    return xa_obj_wasm_unreachable(acc);
  } else {
    return xa_obj_wasm_throw(xa_be_wasm_exit_tag(), acc);
  }
}

/// Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
/// alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
[[nodiscard]] AlVal xa_be_wasm_gen_helpers(auto mc, auto lib_pfx) {
  const auto scr = xa_be_wasm_scratch(mc);
  const auto init = xa_be_wasm_fidx("__wasm_rt_init", mc);
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto mcu = al_get(mc, "mcu-nogc");
  return al_list(
    [&]() -> AlVal {
      if (al_truthy(mcu)) {
        return al_list(
          "alien_wasm_alloc",
          al_list(int64_t{127}),
          al_list(int64_t{127}),
          nullptr,
          xa_obj_wasm_i32_const(int64_t{0}, nullptr)
        );
      } else {
        return al_list(
          "alien_wasm_alloc",
          al_list(int64_t{127}),
          al_list(int64_t{127}),
          xa_be_wasm_state_locals(),
          xa_be_wasm_helper_guard(
            int64_t{1},
            int64_t{127},
            xa_be_wasm_asm(
              nullptr,
              call(init),
              lget(int64_t{0}),
              op(int64_t{173}),
              call_fn("rt_wasm_ffi_alloc", mc),
              op(int64_t{167})
            ),
            xa_obj_wasm_i32_const(int64_t{0}, nullptr),
            mc
          )
        );
      }
    }(),
    [&]() -> AlVal {
      if (al_truthy(mcu)) {
        return al_list(
          "alien_wasm_free",
          al_list(int64_t{127}, int64_t{127}),
          nullptr,
          nullptr,
          nullptr
        );
      } else {
        return al_list(
          "alien_wasm_free",
          al_list(int64_t{127}, int64_t{127}),
          nullptr,
          xa_be_wasm_state_locals(),
          xa_be_wasm_helper_guard(
            int64_t{2},
            int64_t{64},
            xa_be_wasm_asm(
              nullptr,
              call(init),
              lget(int64_t{0}),
              op(int64_t{173}),
              lget(int64_t{1}),
              op(int64_t{173}),
              call_fn("rt_wasm_ffi_free", mc)
            ),
            nullptr,
            mc
          )
        );
      }
    }(),
    al_list(
      "alien_wasm_reset",
      nullptr,
      nullptr,
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        i64(int64_t{0}),
        gset(xa_be_wasm_g_imp_rec()),
        call_fn("rt_wasm_reset_state", mc)
      )
    ),
    al_list(
      al_cat(pfx, "alien_abi_version"),
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_i32_const(int64_t{1}, nullptr)
    ),
    al_list(
      al_cat(pfx, "alien_last_error"),
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_be_wasm_last_error_body(mc)
    ),
    al_list(
      "alien_wasm_gc_stress",
      al_list(int64_t{127}),
      nullptr,
      nullptr,
      xa_obj_wasm_global_set(
        xa_be_wasm_g_gc_stress(),
        xa_obj_wasm_local_get(int64_t{0}, nullptr)
      )
    ),
    al_list(
      "alien_wasm_gc_stress_count",
      nullptr,
      al_list(int64_t{126}),
      nullptr,
      xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), nullptr)
    ),
    al_list(
      "alien_out_ptr",
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_i32_const(xa_be_wasm_outbuf(mc), nullptr)
    ),
    al_list(
      "alien_out_len",
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_mem(
        int64_t{40},
        int64_t{2},
        int64_t{0},
        xa_obj_wasm_i32_const(scr, nullptr)
      )
    ),
    al_list(
      "alien_out_reset",
      nullptr,
      nullptr,
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        i32(scr),
        i32(int64_t{0}),
        mem(int64_t{54}, int64_t{2}, int64_t{0})
      )
    ),
    al_list(
      "alien_exit_code",
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_mem(
        int64_t{40},
        int64_t{2},
        int64_t{0},
        xa_obj_wasm_i32_const((scr + int64_t{8}), nullptr)
      )
    ),
    [&]() -> AlVal {
      if (al_truthy(mcu) && al_truthy(xa_be_wasm_o(mc, "no-eh"))) {
        return al_list(
          al_cat(pfx, "alien_lib_init"),
          nullptr,
          al_list(int64_t{127}),
          nullptr,
          xa_be_wasm_asm(
            nullptr,
            xa_be_wasm_enter(mc),
            call(init),
            xa_be_wasm_leave(),
            i32(int64_t{0})
          )
        );
      } else {
        return al_list(
          al_cat(pfx, "alien_lib_init"),
          nullptr,
          al_list(int64_t{127}),
          xa_be_wasm_state_locals(),
          xa_be_wasm_helper_guard(
            int64_t{0},
            int64_t{127},
            xa_be_wasm_asm(nullptr, call(init), i32(int64_t{0})),
            xa_obj_wasm_i32_const(int64_t{-1}, nullptr),
            mc
          )
        );
      }
    }(),
    al_list(
      al_cat(pfx, "alien_lib_thread_detach"),
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_i32_const(int64_t{0}, nullptr)
    ),
    al_list(
      al_cat(pfx, "alien_lib_shutdown"),
      nullptr,
      al_list(int64_t{127}),
      nullptr,
      xa_obj_wasm_i32_const(int64_t{0}, nullptr)
    )
  );
}

/// Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16).
[[nodiscard]] AlVal xa_be_wasm_data_pass1(auto ins, auto pos, auto amap) {
  if (al_is_null(ins)) {
    return al_cons(pos, amap);
  } else {
    const auto x = al_head(ins);
    const auto op = al_head(x);
    if (op == int64_t{0}) {
      return xa_be_wasm_data_pass1(al_tail(ins), pos, al_put(amap, al_nth(int64_t{1}, x), pos));
    } else if ((op == int64_t{46}) || (op == int64_t{47})) {
      return xa_be_wasm_data_pass1(al_tail(ins), al_fx_add(pos, int64_t{8}), amap);
    } else if (op == int64_t{48}) {
      return xa_be_wasm_data_pass1(al_tail(ins), al_fx_add(pos, al_len(al_nth(int64_t{1}, x))), amap);
    } else if (op == int64_t{49}) {
      return xa_be_wasm_data_pass1(al_tail(ins), al_fx_add(pos, al_nth(int64_t{1}, x)), amap);
    } else if (op == int64_t{50}) {
      return xa_be_wasm_data_pass1(al_tail(ins), xa_be_wasm_align(pos, int64_t{8}), amap);
    } else if (op == int64_t{51}) {
      return xa_be_wasm_data_pass1(al_tail(ins), xa_be_wasm_align(pos, int64_t{16}), amap);
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: unsupported data IR op ", al_str(op))));
    }
  }
}

/// Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots.
[[nodiscard]] AlVal xa_be_wasm_data_pass2(auto ins, auto pos, auto amap, auto mc, auto acc) {
  if (al_is_null(ins)) {
    return al_cons(acc, mc);
  } else {
    const auto x = al_head(ins);
    const auto op = al_head(x);
    if (op == int64_t{0}) {
      return xa_be_wasm_data_pass2(al_tail(ins), pos, amap, mc, acc);
    } else if (op == int64_t{46}) {
      return xa_be_wasm_data_pass2(
        al_tail(ins),
        al_fx_add(pos, int64_t{8}),
        amap,
        mc,
        xa_obj_wasm_le(
          al_mod(al_nth(int64_t{1}, x), al_big_int("18446744073709551616")),
          int64_t{8},
          acc
        )
      );
    } else if (op == int64_t{47}) {
      const auto lbl = al_nth(int64_t{1}, x);
      const auto fnm = xa_be_wasm_code_lbl_name(lbl, mc);
      if (!al_is_null(fnm)) {
        const auto sr = xa_be_wasm_thunk_slot(fnm, mc);
        return xa_be_wasm_data_pass2(
          al_tail(ins),
          al_fx_add(pos, int64_t{8}),
          amap,
          al_tail(sr),
          xa_obj_wasm_le(al_head(sr), int64_t{8}, acc)
        );
      } else {
        const auto a = al_get(amap, lbl);
        if (al_is_null(a)) {
          throw std::runtime_error(al_str(al_cat("xa-be-wasm: unresolved data label ", al_str(lbl))));
        } else {
          return xa_be_wasm_data_pass2(
            al_tail(ins),
            al_fx_add(pos, int64_t{8}),
            amap,
            mc,
            xa_obj_wasm_le(a, int64_t{8}, acc)
          );
        }
      }
    } else if (op == int64_t{48}) {
      return xa_be_wasm_data_pass2(
        al_tail(ins),
        al_fx_add(pos, al_len(al_nth(int64_t{1}, x))),
        amap,
        mc,
        xa_obj_wasm_str_bytes(
          al_nth(int64_t{1}, x),
          int64_t{0},
          al_len(al_nth(int64_t{1}, x)),
          acc
        )
      );
    } else if (op == int64_t{49}) {
      return xa_be_wasm_data_pass2(
        al_tail(ins),
        al_fx_add(pos, al_nth(int64_t{1}, x)),
        amap,
        mc,
        xa_be_wasm_repeat(int64_t{0}, al_nth(int64_t{1}, x), acc)
      );
    } else if (op == int64_t{50}) {
      const auto np = xa_be_wasm_align(pos, int64_t{8});
      return xa_be_wasm_data_pass2(
        al_tail(ins),
        np,
        amap,
        mc,
        xa_be_wasm_repeat(int64_t{0}, al_fx_sub(np, pos), acc)
      );
    } else if (op == int64_t{51}) {
      const auto np = xa_be_wasm_align(pos, int64_t{16});
      return xa_be_wasm_data_pass2(
        al_tail(ins),
        np,
        amap,
        mc,
        xa_be_wasm_repeat(int64_t{0}, al_fx_sub(np, pos), acc)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: unsupported data IR op ", al_str(op))));
    }
  }
}

/// Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit.
[[nodiscard]] AlVal xa_be_wasm_segments(auto bs, auto pos) {
  return xa_be_wasm_segments_loop(
    bs,
    pos,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{100000},
    nullptr
  );
}

/// Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
/// Sixteen pays for the new offset/length header and avoids splitting common qword padding.
[[nodiscard]] AlVal xa_be_wasm_segments_loop(auto bs, auto pos, auto cur, auto cur_start, auto zrun, auto remaining, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(al_list(cur_start, al_reverse(xa_be_wasm_drop_n(cur, zrun))), acc); }));
  } else if (al_head(bs) == int64_t{0}) {
    if (al_is_null(cur)) {
      return xa_be_wasm_segments_loop(
        al_tail(bs),
        al_fx_add(pos, int64_t{1}),
        nullptr,
        cur_start,
        int64_t{0},
        remaining,
        acc
      );
    } else if ((remaining > int64_t{1}) && (al_fx_add(zrun, int64_t{1}) >= int64_t{16})) {
      return xa_be_wasm_segments_loop(
        al_tail(bs),
        al_fx_add(pos, int64_t{1}),
        nullptr,
        int64_t{0},
        int64_t{0},
        al_fx_sub(remaining, int64_t{1}),
        al_cons(al_list(cur_start, al_reverse(xa_be_wasm_drop_n(cur, zrun))), acc)
      );
    } else {
      return xa_be_wasm_segments_loop(
        al_tail(bs),
        al_fx_add(pos, int64_t{1}),
        al_cons(int64_t{0}, cur),
        cur_start,
        al_fx_add(zrun, int64_t{1}),
        remaining,
        acc
      );
    }
  } else {
    if (al_is_null(cur)) {
      return xa_be_wasm_segments_loop(
        al_tail(bs),
        al_fx_add(pos, int64_t{1}),
        al_list(al_head(bs)),
        pos,
        int64_t{0},
        remaining,
        acc
      );
    } else {
      return xa_be_wasm_segments_loop(
        al_tail(bs),
        al_fx_add(pos, int64_t{1}),
        al_cons(al_head(bs), cur),
        cur_start,
        int64_t{0},
        remaining,
        acc
      );
    }
  }
}

/// Drop the first n elements of a list.
[[nodiscard]] AlVal xa_be_wasm_drop_n(auto xs, auto n) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_be_wasm_drop_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
/// tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
[[nodiscard]] AlVal xa_be_wasm_own_data() {
  return al_list(
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_wasm_crc32c_init"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_wasm_crc32c_tab"),
    al_list(int64_t{49}, int64_t{4096}),
    al_list(int64_t{0}, "rt_wasm_sp_nl"),
    al_list(int64_t{48}, " \n"),
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_wasm_static_str_t"),
    al_list(int64_t{46}, int64_t{6160}),
    al_list(int64_t{46}, int64_t{1}),
    al_list(int64_t{48}, "t"),
    al_list(int64_t{49}, int64_t{7}),
    al_list(int64_t{0}, "rt_wasm_static_sym_t"),
    al_list(int64_t{46}, int64_t{8216}),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{46}, int64_t{3928219553431546053LL}),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_wasm_mm_free"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_wasm_mm_brk"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_wasm_ffi_extent"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_wasm_ffi_free_head"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_wasm_tail_argv"),
    al_list(int64_t{49}, int64_t{8192}),
    al_list(int64_t{0}, "rt_wasm_msg_oob"),
    al_list(int64_t{48}, xa_be_wasm_msg_oob()),
    al_list(int64_t{0}, "rt_wasm_msg_stk"),
    al_list(int64_t{48}, xa_be_wasm_msg_stk()),
    al_list(int64_t{0}, "rt_wasm_msg_i64ovf"),
    al_list(int64_t{48}, xa_be_wasm_msg_i64ovf()),
    al_list(int64_t{49}, int64_t{1}),
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_wasm_image_end")
  );
}

/// Collect the label set defined by a normalized data IR list.
[[nodiscard]] AlVal xa_be_wasm_data_lbls(auto ins, auto m) {
  if (al_is_null(ins)) {
    return m;
  } else {
    return xa_be_wasm_data_lbls(
      al_tail(ins),
      al_if((al_head(al_head(ins)) == int64_t{0}), [&]() { return al_put(m, al_nth(int64_t{1}, al_head(ins)), true); }, [&]() { return m; })
    );
  }
}

/// Register AIR callables, enabling native fixed multi-results only for user code.
[[nodiscard]] AlVal xa_be_wasm_reg_air(auto fns, auto idx, auto mc, auto user_p) {
  if (al_is_null(fns)) {
    return al_cons(mc, idx);
  } else {
    const auto f = al_head(fns);
    const auto rets = xa_air_fn_rets(f);
    const auto var_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results");
    const auto rec = al_list(
      idx,
      xa_be_wasm_ptypes(xa_air_fn_params(f), nullptr),
      rets,
      var_p,
      al_and(
        user_p,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(var_p)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(rets)),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(rets) <= int64_t{8}),
                    [&]() -> AlVal {
                      return xa_be_wasm_native_rets_p(xa_air_fn_blocks(f), int64_t{0}, xa_list_len(rets));
                    }
                  );
                }
              );
            }
          );
        }
      )
    );
    return xa_be_wasm_reg_air(
      al_tail(fns),
      al_fx_add(idx, int64_t{1}),
      al_put(mc, "fns", al_put(al_get(mc, "fns"), xa_air_fn_name(f), rec)),
      user_p
    );
  }
}

/// AIR parameter type names of a parameter list.
[[nodiscard]] AlVal xa_be_wasm_ptypes(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_ptypes(
      al_tail(ps),
      al_cons(xa_be_wasm_tyname(xa_air_v_param_type(al_head(ps))), acc)
    );
  }
}

/// Register named callables with explicit records (name air-params air-rets) at consecutive indices.
[[nodiscard]] AlVal xa_be_wasm_reg_named(auto specs, auto idx, auto mc) {
  if (al_is_null(specs)) {
    return al_cons(mc, idx);
  } else {
    const auto s = al_head(specs);
    return xa_be_wasm_reg_named(
      al_tail(specs),
      al_fx_add(idx, int64_t{1}),
      al_put(mc, "fns", al_put(al_get(mc, "fns"), al_nth(int64_t{0}, s), al_list(idx, al_nth(int64_t{1}, s), al_nth(int64_t{2}, s), nullptr)))
    );
  }
}

/// Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function).
[[nodiscard]] AlVal xa_be_wasm_lbl_map(auto flm, auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto h = al_get(flm, al_head(ks));
    return xa_be_wasm_lbl_map(
      flm,
      al_tail(ks),
      al_if(al_is_null(h), [&]() { return m; }, [&]() { return al_put(m, al_nth(int64_t{0}, h), al_head(ks)); })
    );
  }
}

/// Add identity label entries for a runtime label map (routine name -> label).
[[nodiscard]] AlVal xa_be_wasm_rt_lbl_map(auto rlm, auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto l = al_get(rlm, al_head(ks));
    return xa_be_wasm_rt_lbl_map(
      rlm,
      al_tail(ks),
      al_if(al_is_str(l), [&]() { return al_put(m, l, al_head(ks)); }, [&]() { return m; })
    );
  }
}

/// Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts).
[[nodiscard]] AlVal xa_be_wasm_ext_imports(auto exts, auto idx, auto ents, auto m) {
  if (al_is_null(exts)) {
    return al_list(al_reverse(ents), m, idx);
  } else {
    const auto d = al_head(exts);
    const auto sym = xa_ffi_ext_c_sym(d);
    const auto pvts = xa_be_wasm_ffi_pvts(xa_ffi_ext_params(d), nullptr);
    const auto rt = xa_ffi_ext_ret(d);
    const auto rvt = al_if(al_equal(al_str(rt), "void"), [&]() { return nullptr; }, [&]() { return xa_be_wasm_ffi_vt(rt); });
    const auto signed_ = (al_equal(al_str(rt), "i32") || al_equal(al_str(rt), "int"));
    if (!(al_is_null(al_get(m, sym)))) {
      return xa_be_wasm_ext_imports(al_tail(exts), idx, ents, m);
    } else {
      return xa_be_wasm_ext_imports(
        al_tail(exts),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_list(
          "env",
          sym,
          pvts,
          al_if(al_is_null(rvt), [&]() { return nullptr; }, [&]() { return al_list(rvt); })
        ), ents),
        al_put(m, sym, al_list(idx, pvts, rvt, signed_))
      );
    }
  }
}

/// Intern a function type (params . results) returning (typeidx . mc).
[[nodiscard]] AlVal xa_be_wasm_type_idx(auto pv, auto rv, auto mc) {
  const auto key = al_format_sexp(al_cons(pv, rv));
  const auto hit = al_get(al_get(mc, "types"), key);
  if (!al_is_null(hit)) {
    return al_cons(hit, mc);
  } else {
    const auto k = al_get(mc, "ntypes");
    return al_cons(k, [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = mc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("types", al_put(al_get(mc, "types"), key, k), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("ntypes", al_fx_add(k, int64_t{1}), _x_th_2);
      return xa_be_wasm_mput("typelist", al_cons(al_list(pv, rv), al_get(mc, "typelist")), _x_th_3);
    }());
  }
}

/// Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`.
[[nodiscard]] AlVal xa_be_wasm_name_by_new(auto names, auto i, auto remap, auto m) {
  if (al_is_null(names)) {
    return m;
  } else if (al_is_null(al_get(remap, i))) {
    return xa_be_wasm_name_by_new(al_tail(names), al_fx_add(i, int64_t{1}), remap, m);
  } else {
    return xa_be_wasm_name_by_new(
      al_tail(names),
      al_fx_add(i, int64_t{1}),
      remap,
      al_put(m, al_get(remap, i), xa_be_wasm_debug_name(al_head(names)))
    );
  }
}

/// Collect debug names in consecutive new-index order `i .. n-1` from `nmap`.
[[nodiscard]] AlVal xa_be_wasm_names_in_order(auto i, auto n, auto nmap, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_names_in_order(
      al_fx_add(i, int64_t{1}),
      n,
      nmap,
      al_cons(al_get(nmap, i), acc)
    );
  }
}

/// Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order.
[[nodiscard]] AlVal xa_be_wasm_keep_names(auto names, auto i, auto remap, [[maybe_unused]] auto acc) {
  const auto nmap = xa_be_wasm_name_by_new(names, i, remap, AlMap{});
  return xa_be_wasm_names_in_order(int64_t{0}, al_len(nmap), nmap, nullptr);
}

/// Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
/// closure-callable function) stay unnamed, since the next stack frame already names their callee.
[[nodiscard]] AlVal xa_be_wasm_debug_name(auto nm) {
  if (al_is_str(nm) &&
    (al_len(nm) > int64_t{8}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{8}), "__thunk_")) {
    return nullptr;
  } else {
    return nm;
  }
}

/// Renumber function export entries (name kind index) through remap.
[[nodiscard]] AlVal xa_be_wasm_remap_exports(auto es, auto remap, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else if (al_nth(int64_t{1}, al_head(es)) == int64_t{0}) {
    return xa_be_wasm_remap_exports(
      al_tail(es),
      remap,
      al_cons(al_list(
        al_nth(int64_t{0}, al_head(es)),
        int64_t{0},
        al_get(remap, al_nth(int64_t{2}, al_head(es)))
      ), acc)
    );
  } else {
    return xa_be_wasm_remap_exports(al_tail(es), remap, al_cons(al_head(es), acc));
  }
}

/// Renumber a list of function indices through remap.
[[nodiscard]] AlVal xa_be_wasm_remap_idxs(auto xs, auto remap, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_remap_idxs(al_tail(xs), remap, al_cons(al_get(remap, al_head(xs)), acc));
  }
}

/// Function indices of the function exports (name kind index).
[[nodiscard]] AlVal xa_be_wasm_export_fidxs(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else if (al_nth(int64_t{1}, al_head(es)) == int64_t{0}) {
    return xa_be_wasm_export_fidxs(al_tail(es), al_cons(al_nth(int64_t{2}, al_head(es)), acc));
  } else {
    return xa_be_wasm_export_fidxs(al_tail(es), acc);
  }
}

/// Build thunk records for every allocated closure slot (slot order 1..n).
[[nodiscard]] AlVal xa_be_wasm_thunk_recs(auto ord, auto mc, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto nm = al_head(ord);
    const auto locals = al_if(al_truthy(xa_be_wasm_variadic_p(nm, mc)), [&]() { return xa_be_wasm_gen_locals(); }, [&]() { return nullptr; });
    return xa_be_wasm_thunk_recs(
      al_tail(ord),
      mc,
      al_cons(al_list(
        al_cat("__thunk_", nm),
        al_list(int64_t{126}, int64_t{127}, int64_t{127}),
        al_list(int64_t{126}),
        locals,
        xa_be_wasm_thunk_body(nm, mc)
      ), acc)
    );
  }
}

/// Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable).
[[nodiscard]] AlVal xa_be_wasm_stub_recs(auto specs, auto mc, auto acc) {
  if (al_is_null(specs)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(specs);
    const auto nm = al_nth(int64_t{0}, s);
    const auto b = al_if(al_is_null(xa_be_wasm_stub_missing_dep(nm, mc)), [&]() { return xa_be_wasm_stub_body(nm, mc); }, [&]() { return al_list(nullptr, xa_obj_wasm_unreachable(nullptr)); });
    return xa_be_wasm_stub_recs(
      al_tail(specs),
      mc,
      al_cons(al_list(
        nm,
        al_nth(int64_t{3}, s),
        al_nth(int64_t{4}, s),
        al_nth(int64_t{0}, b),
        al_nth(int64_t{1}, b)
      ), acc)
    );
  }
}

/// Export entries for generated helper and entry records.
[[nodiscard]] AlVal xa_be_wasm_exports_for(auto names, auto idx, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_exports_for(
      al_tail(names),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_list(al_head(names), int64_t{0}, idx), acc)
    );
  }
}

/// Record names of a record list.
[[nodiscard]] AlVal xa_be_wasm_rec_names(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_rec_names(al_tail(recs), al_cons(al_nth(int64_t{0}, al_head(recs)), acc));
  }
}

/// Entry function choice (xa-cli-main, else main) among compiled user functions.
[[nodiscard]] AlVal xa_be_wasm_entry_name(auto mc) {
  if (!(al_is_null(xa_be_wasm_fn_info("xa-cli-main", mc)))) {
    return "xa-cli-main";
  } else if (!(al_is_null(xa_be_wasm_fn_info("main", mc)))) {
    return "main";
  } else {
    return nullptr;
  }
}

/// Specs (name air-params air-rets) of the generated functions in emission order.
[[nodiscard]] AlVal xa_be_wasm_gen_specs(auto lib_p, auto exps) {
  const auto base = al_list(
    al_list("xa_init_program", nullptr, nullptr),
    al_list("__wasm_rt_init", nullptr, nullptr)
  );
  const auto especs = xa_be_wasm_exp_specs(exps, nullptr);
  return xa_append_fast(
    base,
    al_if(al_truthy(lib_p), [&]() { return especs; }, [&]() { return al_cons(al_list("__wasm_main", nullptr, nullptr), especs); })
  );
}

/// Specs of export-c wrappers.
[[nodiscard]] AlVal xa_be_wasm_exp_specs(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_exp_specs(
      al_tail(exps),
      al_cons(al_list(al_cat("__wasm_exp_", xa_ffi_exp_c_sym(al_head(exps))), nullptr, nullptr), acc)
    );
  }
}

/// Generate export-c wrapper records.
[[nodiscard]] AlVal xa_be_wasm_gen_exports(auto exps, auto mc, auto acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_gen_exports(
      al_tail(exps),
      mc,
      al_cons(xa_be_wasm_gen_export(al_head(exps), mc), acc)
    );
  }
}

/// Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`.
[[nodiscard]] AlVal xa_be_wasm_used_fnclos(auto names, auto mod, auto ref_lbls, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    return xa_be_wasm_used_fnclos(
      al_tail(names),
      mod,
      ref_lbls,
      al_if(((!(al_is_null(al_get(ref_lbls, clbl)))) || (!(al_is_null(al_get(ref_lbls, elbl))))), [&]() { return al_cons(fname, acc); }, [&]() { return acc; })
    );
  }
}

/// Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
[[nodiscard]] AlVal xa_be_wasm_collect_data_refs(auto ins, auto m) {
  if (al_is_null(ins)) {
    return m;
  } else {
    const auto x = al_head(ins);
    return xa_be_wasm_collect_data_refs(
      al_tail(ins),
      al_if((al_is_pair(x) && (al_head(x) == int64_t{47}) && al_is_str(al_nth(int64_t{1}, x))), [&]() { return al_put(m, al_nth(int64_t{1}, x), true); }, [&]() { return m; })
    );
  }
}

/// Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`.
[[nodiscard]] AlVal xa_be_wasm_used_strs(auto strord, auto mod, auto ref_lbls, auto acc) {
  if (al_is_null(strord)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(strord);
    const auto lbl = xa_obj_sym("xstr_", al_head(ent), mod);
    return xa_be_wasm_used_strs(
      al_tail(strord),
      mod,
      ref_lbls,
      al_if((!(al_is_null(al_get(ref_lbls, lbl)))), [&]() { return al_cons(ent, acc); }, [&]() { return acc; })
    );
  }
}

/// Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set.
[[nodiscard]] AlVal xa_be_wasm_data_ref_fix(auto mod, auto funord, auto strord, auto ref) {
  const auto used_clos = xa_be_wasm_used_fnclos(funord, mod, ref, nullptr);
  const auto used_strs = xa_be_wasm_used_strs(strord, mod, ref, nullptr);
  const auto ref1 = xa_be_wasm_collect_data_refs(
    xa_norm_insts(al_reverse(xa_emit_data_fnclos(used_clos, mod, nullptr))),
    ref
  );
  const auto ref2 = xa_be_wasm_collect_data_refs(
    xa_norm_insts(al_reverse(xa_emit_data_strs(used_strs, mod, nullptr))),
    ref1
  );
  if (al_len(ref2) > al_len(ref)) {
    return xa_be_wasm_data_ref_fix(mod, funord, strord, ref2);
  } else {
    return al_cons(used_strs, used_clos);
  }
}

/// Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
/// all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
[[nodiscard]] AlVal xa_be_wasm_user_data_for(auto mod, auto ref_lbls) {
  const auto rbigs = al_reverse(xa_cmod_xcmbigord(mod));
  const auto rsyms = al_reverse(xa_cmod_xcmsymord(mod));
  const auto d0 = xa_asm(nullptr, label("xa_user_globals_start"));
  const auto d1 = xa_asm(d0, label("xa_const_globals_start"));
  const auto d2 = xa_emit_data_bigslots(rbigs, mod, d1);
  const auto d3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod)), mod, d2);
  const auto d4 = xa_emit_data_symslots(rsyms, mod, d3);
  const auto d4b = xa_asm(d4, label("xa_const_globals_end"));
  const auto d4c = xa_asm(d4b, label("xa_mut_globals_start"));
  const auto d4d = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod)), mod, d4c);
  const auto d4e = xa_asm(d4d, label("xa_mut_globals_end"));
  const auto d5 = xa_asm(d4e, label("xa_user_globals_end"));
  const auto d6 = xa_emit_data_symstrs(rsyms, mod, d5);
  const auto d7 = xa_emit_data_bigstrs(rbigs, mod, d6);
  const auto raw_pooled = xa_air_pool_raw_data(xa_cmod_xcmdata(mod));
  const auto all_exps = xa_export_names_for(mod);
  const auto tail_rev = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_asm(nullptr, label("xa_exports_table"));
    [[maybe_unused]] const auto _x_th_2 = xa_emit_data_exports_body(all_exps, mod, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_emit_exports_term_onto(_x_th_2);
    return xa_emit_data_prof_table(mod, _x_th_3);
  }();
  const auto strord = al_reverse(xa_cmod_xcmstrord(mod));
  const auto funord = xa_cmod_xcmfunord(mod);
  const auto picked = [&]() -> AlVal {
    if (al_is_null(ref_lbls)) {
      return al_cons(strord, funord);
    } else {
      [[maybe_unused]] const auto _x_th_1 = ref_lbls;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_collect_data_refs(xa_norm_insts(al_reverse(d7)), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_collect_data_refs(xa_norm_insts(raw_pooled), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_collect_data_refs(xa_norm_insts(al_reverse(tail_rev)), _x_th_3);
      return xa_be_wasm_data_ref_fix(mod, funord, strord, _x_th_4);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = d7;
  [[maybe_unused]] const auto _x_th_2 = xa_emit_data_strs(al_head(picked), mod, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_rev_prepend(raw_pooled, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_emit_data_fnclos(al_tail(picked), mod, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_rev_prepend(al_reverse(tail_rev), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_reverse(_x_th_5);
  return xa_norm_insts(_x_th_6);
}

/// Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for.
[[nodiscard]] AlVal xa_be_wasm_user_data(auto cmod) {
  return xa_be_wasm_user_data_for(cmod, nullptr);
}

/// Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
/// library lifecycle state) that relocatable builds keep out of the static zero-libc table.
[[nodiscard]] AlVal xa_be_wasm_rt_data(auto bclo_refs) {
  return xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, nullptr), xa_air_m4b_rt_data_pal());
}

/// WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web.
[[nodiscard]] AlVal xa_be_wasm_wasi_imports(auto wasi) {
  if (al_truthy(wasi)) {
    return al_list(
      al_list(
        "wasi_snapshot_preview1",
        "fd_write",
        al_list(int64_t{127}, int64_t{127}, int64_t{127}, int64_t{127}),
        al_list(int64_t{127})
      ),
      al_list(
        "wasi_snapshot_preview1",
        "fd_read",
        al_list(int64_t{127}, int64_t{127}, int64_t{127}, int64_t{127}),
        al_list(int64_t{127})
      ),
      al_list(
        "wasi_snapshot_preview1",
        "clock_time_get",
        al_list(int64_t{127}, int64_t{126}, int64_t{127}),
        al_list(int64_t{127})
      ),
      al_list("wasi_snapshot_preview1", "proc_exit", al_list(int64_t{127}), nullptr)
    );
  } else {
    return nullptr;
  }
}

/// Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
/// Lowering marks modules with validated extern-c imports privileged for FFI.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_be_wasm_compile_mod_opts_v(auto cmod, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto exps, auto exts, auto tgt_desc, auto nursery_bytes, auto shake_p, auto check_p) {
  const auto ffi_priv_p = al_and(
    al_is_pair(exts),
    [&]() -> AlVal {
      return xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged");
    }
  );
  const auto check = xa_air_verify_mod_opts(lmod, ffi_priv_p);
  (void)([&]() -> AlVal {
    if (al_truthy(al_head(check))) {
      return true;
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, check), "")));
    }
  }());
  const auto td = tgt_desc;
  const auto wasi = xa_tgt_wasi_p(td);
  const auto has_ffi = ((!al_is_null(exps)) || (!al_is_null(exts)));
  const auto lmod1 = al_if(al_truthy(shake_p), [&]() { return xa_be_wasm_shake_user_lmod(lmod, cmod, top_fn, fn_lbl_map, lib_p, exps); }, [&]() { return lmod; });
  const auto wl_pr = xa_be_wasm_prep_leaf_mod(lmod1, exps, td);
  const auto lmod2 = xa_be_wasm_spec_f64_mod(xa_be_wasm_spec_print_mod(al_head(wl_pr), data_map), cmod, td);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod2, cmod);
  const auto bclo_flbls0 = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, nullptr);
  const auto bclo_flbls1 = al_if(al_truthy(xa_be_wasm_exps_has_ty_p(exps, "c-bytes")), [&]() { return al_cons("rt_ffi_cbytes_to_val", bclo_flbls0); }, [&]() { return bclo_flbls0; });
  const auto bclo_flbls = al_if(al_truthy(xa_be_wasm_exps_has_ty_p(exps, "c-mut-bytes")), [&]() { return al_cons("rt_ffi_cmutbytes_to_val", bclo_flbls1); }, [&]() { return bclo_flbls1; });
  const auto caps0 = xa_be_wasm_analyze_caps(lmod2, data_map, exps, exts, bclo_flbls);
  const auto rt_chk = xa_be_wasm_build_rt_checked(
    td,
    lmod2,
    cmod,
    data_map,
    bclo_flbls,
    bclo_refs0,
    exps,
    exts,
    caps0,
    lib_p
  );
  const auto rt_built = al_head(rt_chk);
  const auto mcu_ok = al_tail(rt_chk);
  const auto rfns = al_nth(int64_t{0}, rt_built);
  const auto own_fns = al_nth(int64_t{1}, rt_built);
  const auto rt_dm = al_nth(int64_t{2}, rt_built);
  const auto rt_lbl_map = al_nth(int64_t{3}, rt_built);
  const auto rt_mod_data = al_nth(int64_t{4}, rt_built);
  const auto caps = al_nth(int64_t{5}, rt_built);
  const auto bclo_refs1 = al_nth(int64_t{6}, rt_built);
  const auto cmod1 = al_if(al_is_null(rt_mod_data), [&]() { return cmod; }, [&]() { return xa_air_preintern_data_loop(rt_mod_data, cmod); });
  const auto ufns = xa_air_mod_funcs(lmod2);
  const auto wasi_imps = xa_be_wasm_wasi_imports(wasi);
  const auto nwi = xa_list_len(wasi_imps);
  const auto ei = xa_be_wasm_ext_imports(exts, nwi, nullptr, AlMap{});
  const auto imports = xa_append_fast(wasi_imps, al_nth(int64_t{0}, ei));
  const auto nimp = al_nth(int64_t{2}, ei);
  const auto mc0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("cmod", cmod1, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("fns", AlMap{}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("thunks", AlMap{}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput("thunk-ord", nullptr, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput("nthunk", int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_mput("raw-lbls", AlMap{}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_mput("f64-lbls", AlMap{}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_mput("caps", caps, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_mput("wasi", wasi, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_wasm_mput("lib-p", lib_p, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_wasm_mput("imports", al_nth(int64_t{1}, ei), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_wasm_mput(
      "types",
      al_put(al_put(AlMap{}, al_format_sexp(al_cons(al_list(int64_t{126}, int64_t{127}, int64_t{127}), al_list(int64_t{126}))), int64_t{0}), al_format_sexp(al_cons(nullptr, nullptr)), int64_t{1}),
      _x_th_12
    );
    [[maybe_unused]] const auto _x_th_14 = xa_be_wasm_mput("ntypes", int64_t{2}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_wasm_mput(
      "typelist",
      al_list(
        al_list(nullptr, nullptr),
        al_list(al_list(int64_t{126}, int64_t{127}, int64_t{127}), al_list(int64_t{126}))
      ),
      _x_th_14
    );
    [[maybe_unused]] const auto _x_th_16 = xa_be_wasm_mput("flm-any", fn_lbl_map, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_wasm_mput("wo", al_nth(int64_t{8}, td), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_wasm_mput("mcu-nogc", mcu_ok, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_be_wasm_mput("wleaf-map", al_tail(wl_pr), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_be_wasm_mput("par-workers", xa_be_wasm_read_par_workers(), _x_th_19);
    return xa_be_wasm_mput(
      "nursery",
      al_if(al_is_int(nursery_bytes), [&]() { return nursery_bytes; }, [&]() { return int64_t{4194304}; }),
      _x_th_20
    );
  }();
  const auto mc0b = [&]() -> AlVal {
    if (al_truthy(wasi)) {
      return al_head(xa_be_wasm_reg_named(
        al_list(
          al_list("wasi_fd_write", nullptr, nullptr),
          al_list("wasi_fd_read", nullptr, nullptr),
          al_list("wasi_clock_time_get", nullptr, nullptr),
          al_list("wasi_proc_exit", nullptr, nullptr)
        ),
        int64_t{0},
        mc0
      ));
    } else {
      return mc0;
    }
  }();
  const auto all_air_fns = xa_append_fast(ufns, xa_append_fast(rfns, own_fns));
  const auto nogc0 = xa_be_wasm_nogc_set(all_air_fns);
  const auto mc0c = al_put(al_put(al_put(al_put(mc0b, "nogc", nogc0), "nogrow", xa_be_wasm_nogrow_set(all_air_fns)), "nat-leaf", xa_be_wasm_nat_leaf_set(all_air_fns, nogc0)), "mvn-obs", xa_be_wasm_mvn_obs_set(all_air_fns, bclo_flbls, cmod1, fn_lbl_map, rt_lbl_map));
  const auto stub_specs = xa_be_wasm_stub_specs();
  const auto r0 = xa_be_wasm_reg_named(stub_specs, nimp, mc0c);
  const auto r1 = xa_be_wasm_reg_air(ufns, al_tail(r0), al_head(r0), true);
  const auto r2 = xa_be_wasm_reg_air(rfns, al_tail(r1), al_head(r1), nullptr);
  const auto r3 = xa_be_wasm_reg_air(own_fns, al_tail(r2), al_head(r2), nullptr);
  const auto gspecs = xa_be_wasm_gen_specs(lib_p, exps);
  const auto r5 = xa_be_wasm_reg_named(gspecs, al_tail(r3), al_head(r3));
  const auto helpers_n = int64_t{14};
  const auto gen_base = al_tail(r3);
  const auto thunk_base = al_fx_add(al_tail(r5), helpers_n);
  const auto lbl2 = xa_be_wasm_rt_lbl_map(
    rt_lbl_map,
    al_map_keys(rt_lbl_map),
    xa_be_wasm_lbl_map(
      fn_lbl_map,
      al_map_keys(fn_lbl_map),
      al_put(AlMap{}, "xa_init_program", "xa_init_program")
    )
  );
  const auto rtdata0 = xa_norm_insts(xa_be_wasm_rt_data(bclo_refs1));
  const auto dlbls = xa_be_wasm_data_lbls(
    xa_be_wasm_user_data(cmod1),
    xa_be_wasm_data_lbls(rtdata0, xa_be_wasm_data_lbls(xa_be_wasm_own_data(), AlMap{}))
  );
  const auto dlbls2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = dlbls;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("rt_wasm_scratch_cells", true, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("rt_wasm_mmap_base", true, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("rt_wasm_ffi_base", true, _x_th_3);
    return xa_be_wasm_mput("rt_wasm_ffi_limit", true, _x_th_4);
  }();
  const auto mc1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r5);
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput(
      "noframe-nat",
      xa_be_wasm_noframe_nat_set(all_air_fns, nogc0, al_head(r5)),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("lbl2name", lbl2, _x_th_2);
    return xa_be_wasm_mput("data-lbls", dlbls2, _x_th_3);
  }();
  const auto cu = xa_be_wasm_compile_fns_par(ufns, data_map, fn_lbl_map, nullptr, mc1);
  const auto cr = xa_be_wasm_compile_fns_par(rfns, rt_dm, rt_lbl_map, true, al_tail(cu));
  const auto co = xa_be_wasm_compile_fns_par(own_fns, rt_dm, rt_lbl_map, true, al_tail(cr));
  const auto mc2 = al_tail(co);
  const auto stubs = xa_be_wasm_stub_recs(stub_specs, mc2, nullptr);
  const auto gi = xa_be_wasm_gen_init_program_diet(
    top_fn,
    xa_append_fast(al_head(cu), xa_append_fast(al_head(cr), al_head(co))),
    mc2
  );
  const auto mc3 = al_tail(gi);
  const auto rti = xa_be_wasm_gen_rt_init(mc3);
  const auto exp_recs = xa_be_wasm_gen_exports(
    exps,
    xa_be_wasm_mput("wleaf-recs", xa_be_wasm_index_wleaf_recs(al_head(cu), AlMap{}), mc3),
    nullptr
  );
  const auto gens = al_if(al_truthy(lib_p), [&]() { return exp_recs; }, [&]() { return al_cons(xa_be_wasm_gen_main(xa_be_wasm_entry_name(mc3), mc3), exp_recs); });
  const auto helpers = xa_be_wasm_gen_helpers(mc3, lib_pfx);
  [[maybe_unused]] const auto _hn = [&]() -> AlVal {
    if (xa_list_len(helpers) == helpers_n) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: ", al_cat(al_str(xa_list_len(helpers)), " host helper exports, but helpers-n reserves ", al_str(helpers_n)))));
    }
  }();
  const auto pre_recs = xa_append_fast(
    stubs,
    xa_append_fast(
      al_reverse(al_head(cu)),
      xa_append_fast(
        al_reverse(al_head(cr)),
        xa_append_fast(
          al_reverse(al_head(co)),
          xa_append_fast(al_list(al_head(gi), rti), xa_append_fast(gens, helpers))
        )
      )
    )
  );
  const auto gen_names = xa_be_wasm_rec_names(xa_append_fast(gens, helpers), nullptr);
  const auto exports0 = al_cons(al_list("memory", int64_t{2}, int64_t{0}), xa_be_wasm_exports_for(gen_names, al_fx_add(gen_base, int64_t{2}), nullptr));
  const auto exp_fidxs = xa_be_wasm_export_fidxs(exports0, nullptr);
  const auto root_fidxs = [&]() -> AlVal {
    if (al_truthy(shake_p)) {
      return exp_fidxs;
    } else {
      return xa_append_fast(
        exp_fidxs,
        xa_be_wasm_iota_from(al_tail(r0), al_fx_sub(al_tail(r1), al_tail(r0)), nullptr)
      );
    }
  }();
  const auto dl = xa_be_wasm_layout_data_shaken(pre_recs, nimp, root_fidxs, bclo_refs1, mc3);
  const auto segs = al_nth(int64_t{0}, dl);
  const auto amap = al_nth(int64_t{1}, dl);
  const auto ffi_base = al_nth(int64_t{2}, dl);
  const auto ffi_limit = al_nth(int64_t{3}, dl);
  const auto mmap_base = al_nth(int64_t{4}, dl);
  const auto mc4 = al_nth(int64_t{5}, dl);
  const auto live_seen = al_nth(int64_t{6}, dl);
  [[maybe_unused]] const auto _vstubs = xa_be_wasm_verify_live_stubs(stub_specs, live_seen, mc4);
  const auto thunks = xa_be_wasm_thunk_recs(al_get(mc4, "thunk-ord"), mc4, nullptr);
  const auto all_recs = xa_append_fast(pre_recs, thunks);
  const auto fin = xa_be_wasm_finish_funcs_live_par(all_recs, nimp, thunk_base, live_seen, amap, mc4);
  const auto mc5 = al_nth(int64_t{1}, fin);
  const auto imp_r = xa_be_wasm_import_types(imports, mc5, nullptr);
  const auto mc6 = al_tail(imp_r);
  const auto image_pages = al_div(mmap_base, int64_t{65536});
  const auto mplan = xa_be_wasm_mem_plan(image_pages, wasi, imports, mc6);
  const auto init_pages = al_nth(int64_t{0}, mplan);
  const auto max_pages = al_nth(int64_t{1}, mplan);
  const auto imp_mem = al_nth(int64_t{2}, mplan);
  const auto nthunk = al_get(mc6, "nthunk");
  const auto tslots = xa_be_wasm_iota_from(thunk_base, nthunk, nullptr);
  const auto dbg = xa_be_wasm_o(mc6, "dbg");
  const auto shk_roots = xa_append_fast(tslots, root_fidxs);
  const auto all_nms = xa_append_fast(xa_be_wasm_import_names(imports, nullptr), al_nth(int64_t{2}, fin));
  const auto shk = [&]() -> AlVal {
    if ((!al_is_null(dbg)) && al_truthy(xa_be_wasm_o(mc6, "compact"))) {
      return xa_be_wasm_shake_compact_dbg(al_nth(int64_t{0}, fin), nimp, shk_roots, all_nms);
    } else if (!al_is_null(dbg)) {
      return xa_obj_wasm_pp_shake_dbg(al_nth(int64_t{0}, fin), nimp, shk_roots);
    } else if (al_truthy(xa_be_wasm_o(mc6, "compact"))) {
      return xa_be_wasm_shake_compact(al_nth(int64_t{0}, fin), nimp, shk_roots, all_nms);
    } else {
      return xa_obj_wasm_pp_shake(al_nth(int64_t{0}, fin), nimp, shk_roots);
    }
  }();
  const auto shk_fns = al_head(shk);
  const auto remap = al_if(al_is_null(dbg), [&]() { return al_tail(shk); }, [&]() { return al_nth(int64_t{1}, shk); });
  const auto dbg_rows = al_if(al_is_null(dbg), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, shk); });
  const auto dbg_lmaps = al_if(al_is_null(dbg), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, shk); });
  const auto exports = xa_be_wasm_remap_exports(exports0, remap, nullptr);
  const auto types = xa_obj_wasm_pp_types(al_reverse(al_get(mc6, "typelist")), al_head(imp_r), shk_fns);
  const auto spec = al_list(
    al_cons(al_sym("types"), al_nth(int64_t{0}, types)),
    al_cons(al_sym("imports"), al_nth(int64_t{1}, types)),
    al_cons(al_sym("funcs"), al_nth(int64_t{2}, types)),
    al_cons(al_sym("table"), al_list(al_fx_add(nthunk, int64_t{1}), al_fx_add(nthunk, int64_t{1}))),
    al_cons(al_sym("memory"), al_if(al_truthy(imp_mem), [&]() { return nullptr; }, [&]() { return al_list(init_pages, max_pages); })),
    al_cons(al_sym("mem-import"), al_if(al_truthy(imp_mem), [&]() { return al_list("env", "memory", init_pages, max_pages); }, [&]() { return nullptr; })),
    al_cons(al_sym("tags"), al_if(al_truthy(xa_be_wasm_o(mc6, "no-eh")), [&]() { return nullptr; }, [&]() { return al_list(xa_be_wasm_void_type(), xa_be_wasm_void_type()); })),
    al_cons(al_sym("globals"), xa_be_wasm_globals(
      ((init_pages * int64_t{65536}) - int64_t{4096}),
      ffi_base,
      ffi_limit,
      mc6
    )),
    al_cons(al_sym("exports"), exports),
    al_cons(al_sym("start"), nullptr),
    al_cons(al_sym("elems"), al_if((nthunk == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(al_list(int64_t{1}, xa_be_wasm_remap_idxs(tslots, remap, nullptr))); })),
    al_cons(al_sym("datas"), segs),
    al_cons(al_sym("names"), al_if(al_truthy(xa_be_wasm_o(mc6, "strip")), [&]() { return nullptr; }, [&]() { return xa_be_wasm_keep_names(all_nms, int64_t{0}, remap, nullptr); })),
    al_cons(al_sym("customs"), xa_obj_wasm_dwarf_customs(
      al_nth(int64_t{2}, types),
      all_nms,
      dbg_rows,
      dbg_lmaps,
      nimp,
      al_tail(r0),
      al_tail(r1),
      remap,
      dbg,
      cmod,
      al_get(mc6, "dbg-vmaps")
    ))
  );
  const auto out_bytes = xa_obj_wasm_emit(spec);
  if (al_truthy(check_p)) {
    (void)(xa_be_wasm_verify_ir_mod(ufns, out_bytes, mc6));
  }
  return out_bytes;
}

/// Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_be_wasm_compile_mod_opts(auto cmod, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto exps, auto exts, auto tgt_desc, auto nursery_bytes, auto shake_p) {
  return xa_be_wasm_compile_mod_opts_v(
    cmod,
    lmod,
    top_fn,
    fn_lbl_map,
    data_map,
    lib_p,
    lib_pfx,
    exps,
    exts,
    tgt_desc,
    nursery_bytes,
    shake_p,
    nullptr
  );
}

/// Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_be_wasm_compile_mod(auto cmod, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto exps, auto exts, auto tgt_desc, auto nursery_bytes) {
  return xa_be_wasm_compile_mod_opts(
    cmod,
    lmod,
    top_fn,
    fn_lbl_map,
    data_map,
    lib_p,
    lib_pfx,
    exps,
    exts,
    tgt_desc,
    nursery_bytes,
    true
  );
}

/// Encoder import entries with interned type indices.
[[nodiscard]] AlVal xa_be_wasm_import_types(auto imps, auto mc, auto acc) {
  if (al_is_null(imps)) {
    return al_cons(al_reverse(acc), mc);
  } else {
    const auto i = al_head(imps);
    const auto tr = xa_be_wasm_type_idx(al_nth(int64_t{2}, i), al_nth(int64_t{3}, i), mc);
    return xa_be_wasm_import_types(
      al_tail(imps),
      al_tail(tr),
      al_cons(al_list(al_nth(int64_t{0}, i), al_nth(int64_t{1}, i), al_head(tr)), acc)
    );
  }
}

/// Debug names for imported functions.
[[nodiscard]] AlVal xa_be_wasm_import_names(auto imps, auto acc) {
  if (al_is_null(imps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_import_names(
      al_tail(imps),
      al_cons(al_cat("import:", al_nth(int64_t{1}, al_head(imps))), acc)
    );
  }
}

/// List base, base+1, ..., base+n-1.
[[nodiscard]] AlVal xa_be_wasm_iota_from(auto base, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_iota_from(
      al_fx_add(base, int64_t{1}),
      al_fx_sub(n, int64_t{1}),
      al_cons(base, acc)
    );
  }
}

/// AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch.
[[nodiscard]] AlVal xa_be_wasm_cfg_fixture() {
  return sexp(
    al_sym("air-module"),
    al_sym("wasmcfg"),
    sexp(
      al_sym("func"),
      al_sym("forward"),
      sexp(
        sexp(al_sym("flag"), al_sym("b1")),
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("y"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(
          sexp(al_sym("flag"), al_sym("b1")),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(al_sym("y"), al_sym("i64"))
        ),
        sexp(
          al_sym("br"),
          al_sym("flag"),
          sexp(al_sym("join"), al_sym("x"), al_sym("y")),
          sexp(al_sym("join"), al_sym("y"), al_sym("x"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("join"),
        sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
        sexp(al_sym("jump"), sexp(al_sym("exit"), al_sym("a"), al_sym("b")))
      ),
      sexp(
        al_sym("block"),
        al_sym("exit"),
        sexp(sexp(al_sym("c"), al_sym("i64")), sexp(al_sym("d"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("c"), al_sym("d"))
        ),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("dispatch"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("div")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("negative"), al_sym("b1")),
          sexp(al_sym("l.lt"), al_sym("n"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(
          al_sym("br"),
          al_sym("negative"),
          sexp(al_sym("special"), al_sym("n")),
          sexp(al_sym("prefix"), al_sym("n"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("prefix"),
        sexp(sexp(al_sym("normal"), al_sym("i64"))),
        sexp(
          al_sym("jump"),
          sexp(
            al_sym("head"),
            al_sym("normal"),
            sexp(al_sym("i"), int64_t{7}),
            sexp(al_sym("i"), int64_t{3})
          )
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("special"),
        sexp(sexp(al_sym("neg"), al_sym("i64"))),
        sexp(
          al_sym("jump"),
          sexp(
            al_sym("head"),
            al_sym("neg"),
            sexp(al_sym("i"), int64_t{9}),
            sexp(al_sym("i"), int64_t{3})
          )
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("head"),
        sexp(
          sexp(al_sym("left"), al_sym("i64")),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(al_sym("y"), al_sym("i64"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ready"), al_sym("b1")),
          sexp(al_sym("l.le"), al_sym("left"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(
          al_sym("br"),
          al_sym("ready"),
          sexp(al_sym("exit"), al_sym("x"), al_sym("y")),
          sexp(al_sym("dec"), al_sym("left"), al_sym("x"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("dec"),
        sexp(
          sexp(al_sym("remain"), al_sym("i64")),
          sexp(al_sym("a"), al_sym("i64")),
          sexp(al_sym("b"), al_sym("i64"))
        ),
        sexp(
          al_sym("switch"),
          al_sym("remain"),
          sexp(sexp(al_sym("i"), int64_t{1}), sexp(al_sym("one"), al_sym("a"), al_sym("b"))),
          sexp(
            al_sym("default"),
            sexp(al_sym("again"), al_sym("remain"), al_sym("a"), al_sym("b"))
          )
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("one"),
        sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
        sexp(al_sym("jump"), sexp(al_sym("exit"), al_sym("u"), al_sym("v")))
      ),
      sexp(
        al_sym("block"),
        al_sym("again"),
        sexp(
          sexp(al_sym("k"), al_sym("i64")),
          sexp(al_sym("p"), al_sym("i64")),
          sexp(al_sym("q"), al_sym("i64"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("less"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("k"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("jump"), sexp(al_sym("head"), al_sym("less"), al_sym("q"), al_sym("p")))
      ),
      sexp(
        al_sym("block"),
        al_sym("exit"),
        sexp(sexp(al_sym("c"), al_sym("i64")), sexp(al_sym("d"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("c"), al_sym("d"))
        ),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("entry_loop"),
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("s"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("div")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("s"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("ready"), al_sym("b1")),
          sexp(al_sym("l.le"), al_sym("n"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(
          al_sym("br"),
          al_sym("ready"),
          sexp(al_sym("exit"), al_sym("s")),
          sexp(al_sym("step"), al_sym("n"), al_sym("s"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("step"),
        sexp(sexp(al_sym("k"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("less"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("k"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("sum"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("a"), al_sym("k"))
        ),
        sexp(al_sym("jump"), sexp(al_sym("entry"), al_sym("less"), al_sym("sum")))
      ),
      sexp(
        al_sym("block"),
        al_sym("exit"),
        sexp(sexp(al_sym("r"), al_sym("i64"))),
        sexp(al_sym("ret"), al_sym("r"))
      )
    )
  );
}

/// Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs.
[[nodiscard]] AlVal xa_be_wasm_opt_fixture_fn(auto fn, auto type_i, auto expect_labels, auto expect_dispatch) {
  const auto mc = al_put(AlMap{}, "nogc", AlMap{});
  const auto fx = xa_be_wasm_mk_fx(fn, nullptr, nullptr, nullptr, mc);
  const auto r = xa_be_wasm_emit_body(fn, fx, mc);
  const auto pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), nullptr);
  const auto pp = xa_obj_wasm_pp_body(
    al_reverse(al_head(r)),
    xa_list_len(pv),
    al_reverse(al_get(fx, "ltypes")),
    al_list(int64_t{126}),
    int64_t{0}
  );
  if (al_eq(al_get(fx, "nlabels"), expect_labels) &&
    al_equal(al_get(fx, "dispatch-depths"), expect_dispatch)) {
    return al_list(
      type_i,
      al_nth(int64_t{2}, pp),
      xa_obj_wasm_pp_fix(al_nth(int64_t{0}, pp), AlMap{}, al_nth(int64_t{3}, pp), nullptr)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("wasm cfg fixture: incorrect label plan for ", xa_air_fn_name(fn))));
  }
}

/// Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine.
[[nodiscard]] AlVal xa_be_wasm_opt_fixture_bytes() {
  const auto parsed = xa_air_parse_mod(xa_be_wasm_cfg_fixture());
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto check = xa_air_verify_mod_opts(m, true);
  const auto fs = [&]() -> AlVal {
    if (al_truthy(al_head(check))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, check), "")));
    }
  }();
  const auto short_ = al_cons(int64_t{5}, xa_be_wasm_repeat(int64_t{0}, int64_t{15}, al_list(int64_t{9})));
  const auto data = al_list(int64_t{0}, int64_t{0});
  const auto long_ = xa_append_fast(short_, xa_be_wasm_repeat(int64_t{0}, int64_t{16}, al_list(int64_t{7})));
  const auto bs = xa_append_fast(data, xa_append_fast(long_, al_list(int64_t{0}, int64_t{0}, int64_t{0})));
  const auto segments = xa_be_wasm_segments(bs, int64_t{4096});
  const auto limited = xa_be_wasm_segments_loop(
    bs,
    int64_t{4096},
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{1},
    nullptr
  );
  if (!(al_equal(segments, al_list(al_list(int64_t{4098}, short_), al_list(int64_t{4131}, al_list(int64_t{7})))) &&
    al_equal(limited, al_list(al_list(int64_t{4098}, long_))))) {
    throw std::runtime_error(al_str("wasm zero-run fixture: unexpected segment offsets, bytes or count"));
  } else {
    return xa_obj_wasm_emit(
      al_list(
        al_cons(al_sym("types"), al_list(
          al_list(al_list(int64_t{127}, int64_t{126}, int64_t{126}), al_list(int64_t{126})),
          al_list(al_list(int64_t{126}), al_list(int64_t{126})),
          al_list(al_list(int64_t{126}, int64_t{126}), al_list(int64_t{126}))
        )),
        al_cons(al_sym("funcs"), al_list(
          xa_be_wasm_opt_fixture_fn(al_nth(int64_t{0}, fs), int64_t{0}, int64_t{0}, nullptr),
          xa_be_wasm_opt_fixture_fn(al_nth(int64_t{1}, fs), int64_t{1}, int64_t{5}, nullptr),
          xa_be_wasm_opt_fixture_fn(al_nth(int64_t{2}, fs), int64_t{2}, int64_t{1}, nullptr)
        )),
        al_cons(al_sym("memory"), al_list(int64_t{1}, int64_t{1})),
        al_cons(al_sym("datas"), segments),
        al_cons(al_sym("globals"), xa_be_wasm_globals(int64_t{61440}, int64_t{0}, int64_t{0}, AlMap{})),
        al_cons(al_sym("exports"), al_list(
          al_list("forward", int64_t{0}, int64_t{0}),
          al_list("dispatch", int64_t{0}, int64_t{1}),
          al_list("entry_loop", int64_t{0}, int64_t{2}),
          al_list("memory", int64_t{2}, int64_t{0})
        ))
      )
    );
  }
}

/// Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine.
// effects: (!io !fs)
[[nodiscard]] AlVal xa_be_wasm_opt_selftest_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  (void)(xa_obj_write_file(al_head(av), xa_be_wasm_opt_fixture_bytes()));
  return int64_t{0};
}

/// The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order.
[[nodiscard]] AlVal xa_be_wasm_simd_fx_tys() {
  return al_list(
    al_list(al_sym("vec"), al_sym("i8"), int64_t{16}),
    al_list(al_sym("vec"), al_sym("i16"), int64_t{8}),
    al_list(al_sym("vec"), al_sym("i32"), int64_t{4}),
    al_list(al_sym("vec"), al_sym("i64"), int64_t{2}),
    al_list(al_sym("vec"), al_sym("f32"), int64_t{4}),
    al_list(al_sym("vec"), al_sym("f64"), int64_t{2})
  );
}

/// Fixture SSA name `<pfx><t>_<k>` for type group t and item k.
[[nodiscard]] AlVal xa_be_wasm_simd_fx_nm(auto pfx, auto t, auto k) {
  return al_sym(al_cat(pfx, al_cat(al_str(t), al_cat("_", al_str(k)))));
}

/// Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first).
[[nodiscard]] AlVal xa_be_wasm_simd_fx_sstore(auto r, auto ety, auto t, auto k, auto slot, auto acc) {
  if (al_equal(ety, "f32") || al_equal(ety, "f64")) {
    return al_cons(al_list(
      al_sym("l.store"),
      al_list(al_sym("type"), al_sym(ety)),
      al_sym("po"),
      al_list(al_sym("i"), al_fx_mul(int64_t{16}, slot)),
      r
    ), acc);
  } else {
    const auto x = xa_be_wasm_simd_fx_nm("x", t, k);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
      al_sym("="),
      al_list(x, al_sym("i64")),
      al_list(al_sym("l.sext"), al_list(al_sym("type"), al_sym("i64")), r)
    ), _x_th_1);
    return al_cons(al_list(
      al_sym("l.store"),
      al_list(al_sym("type"), al_sym("i64")),
      al_sym("po"),
      al_list(al_sym("i"), al_fx_mul(int64_t{16}, slot)),
      x
    ), _x_th_2);
  }
}

/// Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes).
[[nodiscard]] AlVal xa_be_wasm_simd_fx_bins(auto t, auto vty, auto ops, auto k, auto acc) {
  if (al_is_null(ops)) {
    const auto f = xa_be_wasm_simd_fx_nm("r", t, k);
    const auto a = xa_be_wasm_simd_fx_nm("a", t, int64_t{0});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
      al_sym("="),
      al_list(f, vty),
      al_list(
        al_sym("v.fma"),
        a,
        xa_be_wasm_simd_fx_nm("a", t, int64_t{1}),
        xa_be_wasm_simd_fx_nm("a", t, int64_t{2})
      )
    ), _x_th_1);
    return al_cons(al_list(
      al_sym("v.store"),
      al_list(al_sym("type"), vty),
      al_sym("po"),
      al_list(al_sym("i"), al_fx_mul(int64_t{16}, al_fx_add(al_fx_mul(int64_t{16}, t), k))),
      f
    ), _x_th_2);
  } else {
    const auto r = xa_be_wasm_simd_fx_nm("r", t, k);
    return xa_be_wasm_simd_fx_bins(
      t,
      vty,
      al_tail(ops),
      al_fx_add(k, int64_t{1}),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
          al_sym("="),
          al_list(r, vty),
          al_list(
            al_head(ops),
            xa_be_wasm_simd_fx_nm("a", t, int64_t{0}),
            xa_be_wasm_simd_fx_nm("a", t, int64_t{1})
          )
        ), _x_th_1);
        return al_cons(al_list(
          al_sym("v.store"),
          al_list(al_sym("type"), vty),
          al_sym("po"),
          al_list(al_sym("i"), al_fx_mul(int64_t{16}, al_fx_add(al_fx_mul(int64_t{16}, t), k))),
          r
        ), _x_th_2);
      }()
    );
  }
}

/// Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
/// lane's extract (16t+15).
[[nodiscard]] AlVal xa_be_wasm_simd_fx_group(auto t, auto vty, auto acc) {
  const auto ety = al_str(al_nth(int64_t{1}, vty));
  const auto ty = al_list(al_sym("type"), vty);
  const auto a = xa_be_wasm_simd_fx_nm("a", t, int64_t{0});
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
      al_sym("="),
      al_list(a, vty),
      al_list(al_sym("v.load"), ty, al_sym("pa"), al_list(al_sym("i"), int64_t{0}))
    ), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
      al_sym("="),
      al_list(xa_be_wasm_simd_fx_nm("a", t, int64_t{1}), vty),
      al_list(al_sym("v.load"), ty, al_sym("pa"), al_list(al_sym("i"), int64_t{16}))
    ), _x_th_2);
    return al_cons(al_list(
      al_sym("="),
      al_list(xa_be_wasm_simd_fx_nm("a", t, int64_t{2}), vty),
      al_list(al_sym("v.load"), ty, al_sym("pa"), al_list(al_sym("i"), int64_t{32}))
    ), _x_th_3);
  }();
  const auto a1 = xa_be_wasm_simd_fx_bins(
    t,
    vty,
    al_list(
      al_sym("v.add"),
      al_sym("v.sub"),
      al_sym("v.mul"),
      al_sym("v.min"),
      al_sym("v.max"),
      al_sym("v.cmpeq"),
      al_sym("v.cmpgt"),
      al_sym("v.and"),
      al_sym("v.or"),
      al_sym("v.xor")
    ),
    int64_t{0},
    a0
  );
  const auto m = xa_be_wasm_simd_fx_nm("m", t, int64_t{0});
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("="), al_list(m, al_sym("i64")), al_list(al_sym("v.movemask"), ty, a)), _x_th_1);
    return al_cons(al_list(
      al_sym("l.store"),
      al_list(al_sym("type"), al_sym("i64")),
      al_sym("po"),
      al_list(
        al_sym("i"),
        al_fx_mul(int64_t{16}, al_fx_add(al_fx_mul(int64_t{16}, t), int64_t{11}))
      ),
      m
    ), _x_th_2);
  }();
  const auto a3 = xa_be_wasm_simd_fx_reds(
    t,
    vty,
    a,
    al_list(al_sym("add"), al_sym("min"), al_sym("max")),
    int64_t{12},
    a2
  );
  const auto e = xa_be_wasm_simd_fx_nm("e", t, int64_t{0});
  const auto a4 = al_cons(al_list(
    al_sym("="),
    al_list(e, al_nth(int64_t{1}, vty)),
    al_list(
      al_sym("v.extract"),
      al_list(al_sym("type"), al_nth(int64_t{1}, vty)),
      a,
      al_list(al_sym("i"), al_fx_sub(al_nth(int64_t{2}, vty), int64_t{1}))
    )
  ), a3);
  return xa_be_wasm_simd_fx_sstore(
    e,
    ety,
    t,
    int64_t{99},
    al_fx_add(al_fx_mul(int64_t{16}, t), int64_t{15}),
    a4
  );
}

/// v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k.
[[nodiscard]] AlVal xa_be_wasm_simd_fx_reds(auto t, auto vty, auto a, auto rops, auto k, auto acc) {
  if (al_is_null(rops)) {
    return acc;
  } else {
    const auto r = xa_be_wasm_simd_fx_nm("q", t, k);
    return xa_be_wasm_simd_fx_reds(
      t,
      vty,
      a,
      al_tail(rops),
      al_fx_add(k, int64_t{1}),
      xa_be_wasm_simd_fx_sstore(
        r,
        al_str(al_nth(int64_t{1}, vty)),
        t,
        k,
        al_if((k < int64_t{20}), [&]() { return al_fx_add(al_fx_mul(int64_t{16}, t), k); }, [&]() { return al_fx_add(int64_t{96}, k); }),
        al_cons(al_list(
          al_sym("="),
          al_list(r, al_nth(int64_t{1}, vty)),
          al_list(
            al_sym("v.reduce"),
            al_list(al_sym("sym"), al_head(rops)),
            al_list(al_sym("type"), vty),
            a
          )
        ), acc)
      )
    );
  }
}

/// Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
/// integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
[[nodiscard]] AlVal xa_be_wasm_simd_fx_misc(auto tys, auto t, auto acc) {
  if (al_is_null(tys)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_simd_fx_widen(int64_t{2}, int64_t{3}, int64_t{110}, _x_th_1);
    return xa_be_wasm_simd_fx_widen(int64_t{4}, int64_t{5}, int64_t{111}, _x_th_2);
  } else {
    const auto vty = al_head(tys);
    const auto ety = al_nth(int64_t{1}, vty);
    const auto fl = (al_eq(ety, al_sym("f32")) || al_eq(ety, al_sym("f64")));
    const auto s = xa_be_wasm_simd_fx_nm("s", t, int64_t{0});
    const auto b = xa_be_wasm_simd_fx_nm("b", t, int64_t{0});
    const auto c = xa_be_wasm_simd_fx_nm("b", t, int64_t{1});
    const auto sty = al_if(al_truthy(fl), [&]() { return ety; }, [&]() { return al_sym("i64"); });
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
        al_sym("="),
        al_list(s, sty),
        al_list(
          al_sym("l.load"),
          al_list(al_sym("type"), sty),
          al_sym("pa"),
          al_list(al_sym("i"), int64_t{0})
        )
      ), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
        al_sym("="),
        al_list(b, vty),
        al_list(al_sym("v.broadcast"), al_list(al_sym("type"), vty), s)
      ), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(
        al_sym("v.store"),
        al_list(al_sym("type"), vty),
        al_sym("po"),
        al_list(al_sym("i"), al_fx_mul(int64_t{16}, al_fx_add(int64_t{96}, t))),
        b
      ), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(
        al_sym("="),
        al_list(c, vty),
        al_list(
          al_sym("v.broadcast"),
          al_list(al_sym("type"), vty),
          al_if(al_truthy(fl), [&]() { return al_list(al_sym("f"), int64_t{3}); }, [&]() { return al_list(al_sym("i"), int64_t{-5}); })
        )
      ), _x_th_4);
      return al_cons(al_list(
        al_sym("v.store"),
        al_list(al_sym("type"), vty),
        al_sym("po"),
        al_list(al_sym("i"), al_fx_mul(int64_t{16}, al_fx_add(int64_t{102}, t))),
        c
      ), _x_th_5);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_simd_fx_reds(
      t,
      vty,
      xa_be_wasm_simd_fx_nm("a", t, int64_t{0}),
      al_if(al_truthy(fl), [&]() { return al_list(al_sym("mul")); }, [&]() { return al_list(al_sym("mul"), al_sym("and"), al_sym("or"), al_sym("xor")); }),
      al_fx_add(int64_t{20}, al_fx_mul(int64_t{4}, t)),
      _x_th_1
    );
    return xa_be_wasm_simd_fx_misc(al_tail(tys), al_fx_add(t, int64_t{1}), _x_th_2);
  }
}

/// v.widen of group ts's vector a into group td's lane shape, stored in slot.
[[nodiscard]] AlVal xa_be_wasm_simd_fx_widen(auto ts, auto td, auto slot, auto acc) {
  const auto w = xa_be_wasm_simd_fx_nm("w", ts, int64_t{0});
  const auto vty = al_nth(td, xa_be_wasm_simd_fx_tys());
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
    al_sym("="),
    al_list(w, vty),
    al_list(
      al_sym("v.widen"),
      al_list(al_sym("type"), vty),
      xa_be_wasm_simd_fx_nm("a", ts, int64_t{0})
    )
  ), _x_th_1);
  return al_cons(al_list(
    al_sym("v.store"),
    al_list(al_sym("type"), vty),
    al_sym("po"),
    al_list(al_sym("i"), al_fx_mul(int64_t{16}, slot)),
    w
  ), _x_th_2);
}

/// Walk the six lane-shape groups for xa-be-wasm-simd-fixture.
[[nodiscard]] AlVal xa_be_wasm_simd_fx_groups(auto tys, auto t, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xa_be_wasm_simd_fx_groups(
      al_tail(tys),
      al_fx_add(t, int64_t{1}),
      xa_be_wasm_simd_fx_group(t, al_head(tys), acc)
    );
  }
}

/// Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction.
[[nodiscard]] AlVal xa_be_wasm_simd_copy_cases() {
  return sexp(
    sexp(al_sym("simd_copy"), int64_t{16}, int64_t{32}),
    sexp(al_sym("simd_copy_zero"), int64_t{0}, int64_t{16}),
    sexp(al_sym("simd_copy_neg"), int64_t{-16}, int64_t{0}),
    sexp(al_sym("simd_copy_wide"), int64_t{4097}, int64_t{4113}),
    sexp(al_sym("simd_copy_limit"), int64_t{4096}, int64_t{4112})
  );
}

/// Emit one checked copy per offset pair, including both immediate fallback paths.
[[nodiscard]] AlVal xa_be_wasm_simd_copy_fns(auto cases, auto acc) {
  if (al_is_null(cases)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cases);
    return xa_be_wasm_simd_copy_fns(
      al_tail(cases),
      al_cons(al_list(
        al_sym("func"),
        al_head(c),
        sexp(sexp(al_sym("base"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("read"), al_sym("write"))),
        al_list(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("base"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("ptr"), al_sym("ptr")),
            sexp(al_sym("l.i64.to.ptr"), al_sym("base"))
          ),
          al_list(
            al_sym("="),
            sexp(al_sym("x"), sexp(al_sym("vec"), al_sym("i32"), int64_t{4})),
            al_list(
              al_sym("v.load"),
              sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("i32"), int64_t{4})),
              al_sym("ptr"),
              al_list(al_sym("i"), al_nth(int64_t{1}, c))
            )
          ),
          al_list(
            al_sym("v.store"),
            sexp(al_sym("type"), sexp(al_sym("vec"), al_sym("i32"), int64_t{4})),
            al_sym("ptr"),
            al_list(al_sym("i"), al_nth(int64_t{2}, c)),
            al_sym("x")
          ),
          sexp(al_sym("ret"), sexp(al_sym("i"), int64_t{1}))
        )
      ), acc)
    );
  }
}

/// Return the wrapped product on success or 1 on overflow (not a multiple of 8).
[[nodiscard]] AlVal xa_be_wasm_simd_fx_mul8() {
  return sexp(
    al_sym("func"),
    al_sym("mul8_overflow"),
    sexp(sexp(al_sym("x"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("block"),
      al_sym("entry"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      sexp(
        al_sym("="),
        sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
        sexp(al_sym("l.mul.ovf"), al_sym("x"), sexp(al_sym("i"), int64_t{8}))
      ),
      sexp(al_sym("br"), al_sym("ov"), al_sym("overflow"), al_sym("ok"))
    ),
    sexp(
      al_sym("block"),
      al_sym("overflow"),
      nullptr,
      sexp(al_sym("ret"), sexp(al_sym("i"), int64_t{1}))
    ),
    sexp(al_sym("block"), al_sym("ok"), nullptr, sexp(al_sym("ret"), al_sym("p")))
  );
}

/// The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries.
[[nodiscard]] AlVal xa_be_wasm_simd_fixture() {
  const auto pre = al_list(
    al_list(
      al_sym("="),
      al_list(al_sym("pa"), al_sym("ptr")),
      al_list(al_sym("l.i64.to.ptr"), al_list(al_sym("i"), int64_t{4096}))
    ),
    al_list(
      al_sym("="),
      al_list(al_sym("po"), al_sym("ptr")),
      al_list(al_sym("l.i64.to.ptr"), al_list(al_sym("i"), int64_t{8192}))
    )
  );
  const auto body = xa_be_wasm_simd_fx_misc(
    xa_be_wasm_simd_fx_tys(),
    int64_t{0},
    xa_be_wasm_simd_fx_groups(xa_be_wasm_simd_fx_tys(), int64_t{0}, al_reverse(pre))
  );
  return al_cons(al_sym("air-module"), al_cons(al_sym("wasmsimd"), al_cons(sexp(al_sym("attrs"), al_sym("privileged")), al_cons(al_list(
    al_sym("func"),
    al_sym("simd_run"),
    nullptr,
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("read"), al_sym("write"))),
    al_append(sexp(al_sym("block"), al_sym("entry"), nullptr), al_reverse(al_cons(sexp(al_sym("ret"), sexp(al_sym("i"), int64_t{0})), body)))
  ), al_append(xa_be_wasm_simd_copy_fns(xa_be_wasm_simd_copy_cases(), nullptr), al_list(xa_be_wasm_simd_fx_mul8()))))));
}

/// Encode a fixture function with an identity map for its calls into the shared check stub or host.
[[nodiscard]] AlVal xa_be_wasm_simd_fn(auto fn, auto ty, auto np, auto mc) {
  const auto fx = xa_be_wasm_mk_fx(fn, nullptr, nullptr, nullptr, mc);
  const auto r = xa_be_wasm_emit_body(fn, fx, mc);
  const auto pp = xa_obj_wasm_pp_body(
    al_reverse(al_head(r)),
    np,
    al_reverse(al_get(fx, "ltypes")),
    al_list(int64_t{126}),
    int64_t{0}
  );
  return al_list(
    ty,
    al_nth(int64_t{2}, pp),
    xa_obj_wasm_pp_fix(
      al_nth(int64_t{0}, pp),
      xa_obj_wasm_pp_imp_map(int64_t{0}, int64_t{4}, AlMap{}),
      al_nth(int64_t{3}, pp),
      nullptr
    )
  );
}

/// Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix.
[[nodiscard]] AlVal xa_be_wasm_simd_copy_encode(auto fs, auto cases, auto i, auto mc, auto bodies, auto exports) {
  if (al_is_null(cases)) {
    return al_cons(al_reverse(al_cons(xa_be_wasm_simd_fn(al_head(fs), int64_t{4}, int64_t{1}, mc), bodies)), al_reverse(al_cons(al_list("mul8_overflow", int64_t{0}, i), exports)));
  } else {
    return xa_be_wasm_simd_copy_encode(
      al_tail(fs),
      al_tail(cases),
      al_fx_add(i, int64_t{1}),
      mc,
      al_cons(xa_be_wasm_simd_fn(al_head(fs), int64_t{4}, int64_t{1}, mc), bodies),
      al_cons(al_list(al_str(al_head(al_head(cases))), int64_t{0}, i), exports)
    );
  }
}

/// Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
/// These host stubs exercise lane assembly, not the precision of the production soft helpers.
[[nodiscard]] AlVal xa_be_wasm_simd_fixture_bytes() {
  const auto parsed = xa_air_parse_mod(xa_be_wasm_simd_fixture());
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto check = xa_air_verify_mod_opts(m, true);
  const auto fs = [&]() -> AlVal {
    if (al_truthy(al_head(check))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, check), "")));
    }
  }();
  const auto infos = al_put(al_put(al_put(al_put(AlMap{}, "rt_fma_soft_f64", sexp(int64_t{1})), "rt_fma_soft_f32", sexp(int64_t{2})), "rt_wasm_oob_trap", sexp(int64_t{0})), "__wasm_chk16_off", sexp(int64_t{3}));
  const auto mc = al_put(al_put(AlMap{}, "nogc", AlMap{}), "fns", infos);
  const auto chk = al_nth(int64_t{1}, xa_be_wasm_stub_body("__wasm_chk16_off", mc));
  const auto copies = xa_be_wasm_simd_copy_encode(
    al_tail(fs),
    xa_be_wasm_simd_copy_cases(),
    int64_t{5},
    mc,
    al_list(
      xa_be_wasm_simd_fn(al_head(fs), int64_t{0}, int64_t{0}, mc),
      al_list(int64_t{3}, nullptr, al_reverse(chk))
    ),
    al_list(
      al_list("simd_run", int64_t{0}, int64_t{4}),
      al_list("memory", int64_t{2}, int64_t{0})
    )
  );
  return xa_obj_wasm_emit(
    al_list(
      al_cons(al_sym("types"), sexp(
        sexp(nullptr, sexp(int64_t{126})),
        sexp(sexp(int64_t{124}, int64_t{124}, int64_t{124}), sexp(int64_t{124})),
        sexp(nullptr, nullptr),
        sexp(sexp(int64_t{126}, int64_t{126}), sexp(int64_t{127})),
        sexp(sexp(int64_t{126}), sexp(int64_t{126})),
        sexp(sexp(int64_t{125}, int64_t{125}, int64_t{125}), sexp(int64_t{125}))
      )),
      al_cons(al_sym("imports"), sexp(
        sexp("host", "trap", int64_t{2}),
        sexp("host", "fma", int64_t{1}),
        sexp("host", "fma", int64_t{5})
      )),
      al_cons(al_sym("funcs"), al_head(copies)),
      al_cons(al_sym("memory"), al_list(int64_t{1}, int64_t{1})),
      al_cons(al_sym("globals"), xa_be_wasm_globals(int64_t{61440}, int64_t{0}, int64_t{0}, AlMap{})),
      al_cons(al_sym("exports"), al_tail(copies))
    )
  );
}

/// Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`).
// effects: (!io !fs)
[[nodiscard]] AlVal xa_be_wasm_simd_selftest_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  (void)(xa_obj_write_file(al_head(av), xa_be_wasm_simd_fixture_bytes()));
  return int64_t{0};
}

/// Mutable i64 global declaration with constant initial value v.
[[nodiscard]] AlVal xa_be_wasm_g64(auto v) {
  return al_list(int64_t{126}, true, al_reverse(xa_obj_wasm_i64_const(v, nullptr)));
}

/// Mutable i32 global declaration with constant initial value v.
[[nodiscard]] AlVal xa_be_wasm_g32(auto v) {
  return al_list(int64_t{127}, true, al_reverse(xa_obj_wasm_i32_const(v, nullptr)));
}

/// Global declarations (indices match xa-be-wasm-g-*).
[[nodiscard]] AlVal xa_be_wasm_globals(auto memlim, auto ffi_base, auto ffi_limit, auto mc) {
  return al_list(
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(xa_be_wasm_shadow_hi(mc)),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g32(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64(memlim),
    xa_be_wasm_g32(int64_t{0}),
    xa_be_wasm_g64(ffi_base),
    xa_be_wasm_g64(ffi_limit),
    xa_be_wasm_g32(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g32(int64_t{0}),
    xa_be_wasm_g64(int64_t{0}),
    xa_be_wasm_g64((memlim - int64_t{1})),
    xa_be_wasm_g64((memlim - int64_t{2})),
    xa_be_wasm_g64((memlim - int64_t{4})),
    xa_be_wasm_g64((memlim - int64_t{8})),
    xa_be_wasm_g64((memlim - int64_t{16})),
    xa_be_wasm_g32(int64_t{0}),
    xa_be_wasm_g64(int64_t{0})
  );
}

