// [Alien pure view (cpp) | 93 fns, 0 structs | 70 effectful]
// effects: sys-exec=20

#include <any>
#include <cmath>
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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline double al_f64_floor(double x) { return std::floor(x); }
inline double al_f64_ceil(double x) { return std::ceil(x); }
inline double al_f64_trunc(double x) { return std::trunc(x); }

[[nodiscard]] AlVal xar_td_of(auto path);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_py(auto path);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_js(auto path);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_ts(auto path);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_rust(auto path, auto td);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_go(auto path);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_erl(auto path, auto td);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_cpp(auto path);
[[nodiscard]] AlVal xar_trim(auto s);
[[nodiscard]] AlVal xar_st_float_check(auto td, auto py, auto js, auto ts, auto rs);
[[nodiscard]] AlVal xar_st_fpx_check(auto td);

/// Assert that none of `needles` appear in pre-bound haystack `h`.
// macro
[[nodiscard]] AlVal xar_st_m_has_none_in(auto h, const std::vector<AlVal>& needles) {
  if (al_list_empty(needles)) {
    return al_quasiquote(sexp(al_sym("not"), nullptr));
  } else if (al_list_empty(al_tail(needles))) {
    return al_quasiquote(sexp(
      al_sym("not"),
      sexp(al_sym("xar-str-contains-p"), al_unquote(h), al_unquote(al_head(needles)))
    ));
  } else {
    return al_quasiquote(sexp(
      al_sym("and"),
      sexp(
        al_sym("not"),
        sexp(al_sym("xar-str-contains-p"), al_unquote(h), al_unquote(al_head(needles)))
      ),
      sexp(al_sym("xar-st-m-has-none-in"), al_unquote(h), al_unquote_splice(al_tail(needles)))
    ));
  }
}

/// Evaluate `hay` once and assert that none of the listed substrings appear in it.
// macro
[[nodiscard]] AlVal xar_st_m_has_none(auto hay, const std::vector<AlVal>& needles) {
  if (al_list_empty(needles)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote(hay), sexp(al_sym("not"), nullptr)));
  } else {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("h#"), al_unquote(hay))),
      sexp(al_sym("xar-st-m-has-none-in"), al_sym("h#"), al_unquote_splice(needles))
    ));
  }
}

/// Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions.
// macro
[[nodiscard]] AlVal xar_st_m_chk(auto hay, const std::vector<AlVal>& clauses) {
  const auto go = [=](auto self, auto h, auto cls, auto acc) -> AlVal {
    if (al_is_null(cls)) {
      return al_reverse(acc);
    } else {
      const auto cl = al_head(cls);
      const auto chk = al_if(al_eq(al_head(cl), al_sym(":no")), [&]() { return al_quasiquote(sexp(al_sym("xar-st-m-has-none-in"), al_unquote(h), al_unquote_splice(al_tail(cl)))); }, [&]() { return al_quasiquote(sexp(al_sym("xar-has-all-in"), al_unquote(h), al_unquote_splice(al_tail(cl)))); });
      return self(self, h, al_tail(cls), al_cons(chk, acc));
    }
  };
  if (al_list_empty(clauses)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote(hay), sexp(al_sym("not"), nullptr)));
  } else {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("h#"), al_unquote(hay))),
      sexp(
        al_sym("and"),
        al_unquote_splice(go(go, al_quasiquote(al_sym("h#")), clauses, nullptr))
      )
    ));
  }
}

/// Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`.
// macro
[[nodiscard]] AlVal xar_st_m_render(auto forms, auto specs, const std::vector<AlVal>& body) {
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  const auto go = [=](auto self, auto f, auto sp, auto acc) -> AlVal {
    if (al_is_null(sp)) {
      return al_reverse(acc);
    } else {
      const auto it = al_head(sp);
      const auto v = al_head(it);
      const auto lg = al_head(al_tail(it));
      const auto an = al_if(al_is_null(al_tail(al_tail(it))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(al_tail(it))); });
      return self(self, f, al_tail(sp), al_cons(al_quasiquote(sexp(
        al_unquote(v),
        sexp(al_sym("xar-st-m-r"), al_unquote(f), al_unquote(lg), al_unquote(an))
      )), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("fs#"), al_unquote(forms))),
    sexp(
      al_sym("let"),
      al_unquote(go(go, al_quasiquote(al_sym("fs#")), specs, nullptr)),
      al_unquote_splice(bforms)
    )
  ));
}

/// Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`.
// macro
[[nodiscard]] AlVal xar_st_m_render_src(auto src, auto forms, auto specs, const std::vector<AlVal>& body) {
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  const auto go = [=](auto self, auto s, auto f, auto sp, auto acc) -> AlVal {
    if (al_is_null(sp)) {
      return al_reverse(acc);
    } else {
      const auto it = al_head(sp);
      const auto v = al_head(it);
      const auto lg = al_head(al_tail(it));
      const auto an = al_if(al_is_null(al_tail(al_tail(it))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(al_tail(it))); });
      const auto rhs = [&]() -> AlVal {
        if (al_eq(lg, al_sym(":go"))) {
          return al_quasiquote(sexp(al_sym("xar-st-m-rgo"), al_unquote(s), al_unquote(f), al_unquote(an)));
        } else if (al_eq(lg, al_sym(":cmp-src"))) {
          return al_quasiquote(sexp(
            al_sym("xar-st-m-rcmp-src"),
            al_unquote(s),
            al_unquote(f),
            al_unquote(al_if(al_is_null(an), [&]() { return sexp(al_sym("map")); }, [&]() { return an; }))
          ));
        } else if (al_eq(lg, al_sym(":cmp"))) {
          return al_quasiquote(sexp(
            al_sym("xar-st-m-rcmp"),
            al_unquote(f),
            al_unquote(al_if(al_is_null(an), [&]() { return ""; }, [&]() { return an; })),
            sexp(al_sym("map"))
          ));
        } else {
          return al_quasiquote(sexp(
            al_sym("xar-st-m-rs"),
            al_unquote(s),
            al_unquote(f),
            al_unquote(lg),
            al_unquote(an)
          ));
        }
      }();
      return self(self, s, f, al_tail(sp), al_cons(al_quasiquote(sexp(al_unquote(v), al_unquote(rhs))), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("src#"), al_unquote(src)), sexp(al_sym("fs#"), al_unquote(forms))),
    sexp(
      al_sym("let"),
      al_unquote(go(go, al_quasiquote(al_sym("src#")), al_quasiquote(al_sym("fs#")), specs, nullptr)),
      al_unquote_splice(bforms)
    )
  ));
}

/// Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink.
// macro
[[nodiscard]] AlVal xar_st_m_with_val(auto td, auto specs, const std::vector<AlVal>& body) {
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  const auto go = [=](auto self, auto tdv, auto sp) -> AlVal {
    if (al_is_null(sp)) {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(bforms)));
    } else {
      const auto it = al_head(sp);
      const auto okv = al_head(it);
      const auto errv = al_head(al_tail(it));
      const auto fn = al_head(al_tail(al_tail(it)));
      const auto cnt = al_head(al_tail(al_tail(al_tail(it))));
      const auto knd = al_head(al_tail(al_tail(al_tail(al_tail(it)))));
      return al_quasiquote(sexp(
        al_sym("bind"),
        sexp(al_unquote(okv), al_unquote(errv)),
        sexp(
          al_sym("xar-st-m-val"),
          al_unquote(tdv),
          al_unquote(fn),
          al_unquote(cnt),
          al_unquote(knd)
        ),
        al_unquote(self(self, tdv, al_tail(sp)))
      ));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("td#"), al_unquote(td))),
    al_unquote(go(go, al_quasiquote(al_sym("td#")), specs))
  ));
}

/// Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`.
// macro
[[nodiscard]] AlVal xar_st_m_flags(const std::vector<AlVal>& pairs) {
  const auto go = [=](auto self, auto ps, auto acc) -> AlVal {
    if (al_is_null(ps)) {
      return al_reverse(acc);
    } else {
      const auto p = al_head(ps);
      return self(self, al_tail(ps), al_cons(al_quasiquote(sexp(al_sym("xar-st-m-tf"), al_unquote(al_head(al_tail(p))))), al_cons(al_cat(" ", al_head(p), "="), acc)));
    }
  };
  return al_quasiquote(sexp(al_sym("cat"), al_unquote_splice(go(go, pairs, nullptr))));
}

/// Format validator result triples `((label ok err) ...)` using `xar-okstr`.
// macro
[[nodiscard]] AlVal xar_st_m_okstrs(const std::vector<AlVal>& triples) {
  const auto go = [=](auto self, auto ts, auto first, auto acc) -> AlVal {
    if (al_is_null(ts)) {
      return al_reverse(acc);
    } else {
      const auto it = al_head(ts);
      const auto lbl = al_if(al_truthy(first), [&]() { return al_cat(al_head(it), "="); }, [&]() { return al_cat(" ", al_head(it), "="); });
      return self(self, al_tail(ts), nullptr, al_cons(al_quasiquote(sexp(
        al_sym("xar-okstr"),
        al_unquote(al_head(al_tail(it))),
        al_unquote(al_head(al_tail(al_tail(it))))
      )), al_cons(lbl, acc)));
    }
  };
  return al_quasiquote(sexp(al_sym("cat"), al_unquote_splice(go(go, triples, true, nullptr))));
}

/// Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings.
// local
[[nodiscard]] AlVal xar_st_m_tf(auto b) {
  if (al_truthy(b)) {
    return "t";
  } else {
    return "nil";
  }
}

/// Render `forms` to `lang` and return only the rendered output string.
// local
[[nodiscard]] AlVal xar_st_m_r(auto forms, auto lang, auto ann) {
  const auto [out, _d, _s, _i, _l] = xar_render_program(forms, lang, ann);
  return out;
}

/// Render `forms` with original `src` to `lang` and return only the rendered output string.
// local
[[nodiscard]] AlVal xar_st_m_rs(auto src, auto forms, auto lang, auto ann) {
  const auto [out, _d, _s, _i, _l] = xar_render_program_src(src, forms, lang, ann);
  return out;
}

/// Render `forms` with original `src` to Go and return only the rendered output string.
// local
[[nodiscard]] AlVal xar_st_m_rgo(auto src, auto forms, auto ann) {
  const auto [out, _d, _s, _i, _l] = xar_render_go_program_src(src, forms, ann);
  return out;
}

/// Render `forms` with original `src` to Compact Alien and return only the rendered output string.
// local
[[nodiscard]] AlVal xar_st_m_rcmp_src(auto src, auto forms, auto docmap) {
  const auto [out, _d, _s, _i, _l] = xar_render_compact_src(src, forms, docmap);
  return out;
}

/// Render `forms` from AST to Compact Alien and return only the rendered output string.
// local
[[nodiscard]] AlVal xar_st_m_rcmp(auto forms, auto pfx, auto docmap) {
  const auto [out, _d, _s, _i, _l] = xar_render_compact(forms, pfx, docmap);
  return out;
}

/// Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`.
// local
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_m_val(auto td, auto fname, auto content, auto kind) {
  const auto p = xar_path_join(td, fname);
  (void)(al_write_file(p, content));
  const auto [ok, err] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_equal(kind, "py")) {
      return xar_validate_py(p);
    } else if (al_equal(kind, "js")) {
      return xar_validate_js(p);
    } else if (al_equal(kind, "ts")) {
      return xar_validate_ts(p);
    } else if (al_equal(kind, "rust")) {
      return xar_validate_rust(p, td);
    } else if (al_equal(kind, "go")) {
      return xar_validate_go(p);
    } else if (al_equal(kind, "erl")) {
      return xar_validate_erl(p, td);
    } else {
      return xar_validate_cpp(p);
    }
  }();
  (void)(xar_safe_unlink(p));
  if (al_equal(kind, "erl") && (al_len(fname) > int64_t{4})) {
    (void)(xar_safe_unlink(
      xar_path_join(
        td,
        al_cat(al_sub(fname, int64_t{0}, al_fx_sub(al_len(fname), int64_t{4})), ".beam")
      )
    ));
  }
  return std::make_tuple(ok, err);
}

/// Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
/// outcome.
// effects: !io
[[nodiscard]] AlVal xar_st_report(auto name, auto ok, auto detail) {
  (void)(al_print(al_cat((al_truthy(ok) ? "[PASS] " : "[FAIL] "), name, al_if((al_len(detail) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" -- ", detail); }))));
  return ok;
}

/// ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
/// sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
/// exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
/// $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
// effects: !fs-ro
[[nodiscard]] AlVal xar_exec_file_p(auto p) {
  const auto st = al_sys_stat(p);
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
/// (if group-writable) is owned by root or current user's group.
// effects: !exec
[[nodiscard]] AlVal xar_trusted_sys_path_p(auto p) {
  const auto sh_cmd = "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\"";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", p), "");
  return (al_head(ex) == int64_t{0});
}

/// Probe a list of standard binary directories for an executable regular file matching the requested
/// tool name.
// effects: !fs-ro
[[nodiscard]] AlVal xar_which_loop(auto name, auto dirs) {
  if (al_is_null(dirs)) {
    return "";
  } else {
    const auto p = al_cat(al_head(dirs), "/", name);
    if (al_truthy(xar_exec_file_p(p))) {
      return p;
    } else {
      return xar_which_loop(name, al_tail(dirs));
    }
  }
}

/// Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
/// and non-world-writable checks.
// effects: !exec
[[nodiscard]] AlVal xar_which_local(auto name) {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
  if (al_head(ex) == int64_t{0}) {
    return al_head(al_tail(ex));
  } else {
    return "";
  }
}

/// Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code.
// effects: !exec
[[nodiscard]] AlVal xar_py310_ok_p(auto p) {
  const auto ex = al_sys_exec(al_list(p, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"), "");
  return (al_head(ex) == int64_t{0});
}

/// Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback.
// effects: (!fs-ro !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_which_py_loop(auto cands, auto first_any, auto check_trust) {
  if (al_is_null(cands)) {
    return std::make_tuple(nullptr, first_any);
  } else {
    const auto p = al_head(cands);
    if ((al_len(p) > int64_t{0}) &&
      al_truthy(xar_exec_file_p(p)) &&
      ((!al_truthy(check_trust)) ||
        (!(al_string_eq_at(p, int64_t{0}, "/usr/local/"))) ||
        al_truthy(xar_trusted_sys_path_p(p)))) {
      if (al_truthy(xar_py310_ok_p(p))) {
        return std::make_tuple(true, p);
      } else {
        return xar_which_py_loop(
          al_tail(cands),
          al_if(al_equal(first_any, ""), [&]() { return p; }, [&]() { return first_any; }),
          check_trust
        );
      }
    } else {
      return xar_which_py_loop(al_tail(cands), first_any, check_trust);
    }
  }
}

/// Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xar_which_py() {
  const auto [ok0, p0] = xar_which_py_loop(
    al_list("/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"),
    "",
    true
  );
  if (al_truthy(ok0)) {
    return p0;
  } else {
    const auto loc_cands = al_list(
      xar_which_local("python3"),
      xar_which_local("python3.12"),
      xar_which_local("python3.11"),
      xar_which_local("python3.10")
    );
    const auto [_ok1, p1] = xar_which_py_loop(loc_cands, p0, nullptr);
    return p1;
  }
}

/// Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
/// validated `$HOME/.local/bin`.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xar_which(auto name) {
  if (al_equal(name, "python3")) {
    return xar_which_py();
  } else {
    const auto p = xar_which_loop(name, al_list("/usr/bin", "/bin", "/usr/local/bin"));
    if (al_equal(p, "")) {
      return xar_which_local(name);
    } else {
      return p;
    }
  }
}

/// Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xar_trusted_cached_tool_p(auto name, auto p) {
  if (al_equal(p, "")) {
    return true;
  } else if (al_equal(p, al_cat("/usr/bin/", name)) || al_equal(p, al_cat("/bin/", name))) {
    return xar_exec_file_p(p);
  } else if (al_equal(p, al_cat("/usr/local/bin/", name))) {
    return al_and(xar_exec_file_p(p), [&]() -> AlVal { return xar_trusted_sys_path_p(p); });
  } else if (al_equal(name, "python3")) {
    return (al_equal(p, xar_which_local("python3")) ||
      al_equal(p, xar_which_local("python3.12")) ||
      al_equal(p, xar_which_local("python3.11")) ||
      al_equal(p, xar_which_local("python3.10")));
  } else {
    return al_equal(p, xar_which_local(name));
  }
}

/// Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it.
// effects: !exec
[[nodiscard]] AlVal xar_cache_dir_safe_p(auto td) {
  const auto sh_cmd = "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", td), "");
  return (al_head(ex) == int64_t{0});
}

/// Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery.
// effects: !exec
[[nodiscard]] AlVal xar_write_tool_cache(auto td, auto name, auto p) {
  const auto sh_cmd = "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }";
  return al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", td, name, p), "");
}

/// Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
/// spawning workers). Strictly validates both td ownership/mode and the cached executable against
/// the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
// effects: (!fs !exec)
[[nodiscard]] AlVal xar_which_cached(auto name, auto ref_path) {
  const auto td = xar_td_of(ref_path);
  const auto cf = al_if(al_equal(td, ""), [&]() { return ""; }, [&]() { return al_cat(td, "/tool_", name, ".path"); });
  if ((al_len(cf) > int64_t{0}) &&
    (!al_is_null(al_sys_stat(cf))) &&
    al_truthy(xar_cache_dir_safe_p(td))) {
    const auto p = al_read_file(cf);
    if (al_truthy(xar_trusted_cached_tool_p(name, p))) {
      return p;
    } else {
      return xar_which(name);
    }
  } else {
    return xar_which(name);
  }
}

/// Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
/// logging.
[[nodiscard]] AlVal xar_td_of(auto path) {
  const auto pos = al_string_find(path, "xa_render_st_", int64_t{0});
  if (pos < int64_t{0}) {
    return "";
  } else {
    const auto sl = al_string_find(path, "/", pos);
    if (sl < int64_t{0}) {
      return path;
    } else {
      return al_sub(path, int64_t{0}, sl);
    }
  }
}

/// Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`.
[[nodiscard]] AlVal xar_skip_td_of(auto path) {
  const auto pos = al_string_find(path, "xa_render_st_", int64_t{0});
  if (pos < int64_t{0}) {
    return "";
  } else {
    const auto sl = al_string_find(path, "/", pos);
    if (sl < int64_t{0}) {
      return path;
    } else {
      const auto nxt = al_fx_add(sl, int64_t{1});
      if (al_string_eq_at(path, nxt, "c_")) {
        const auto sl2 = al_string_find(path, "/", nxt);
        if (sl2 < int64_t{0}) {
          return path;
        } else {
          return al_sub(path, int64_t{0}, sl2);
        }
      } else {
        return al_sub(path, int64_t{0}, sl);
      }
    }
  }
}

/// Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
/// `skips.log`.
// effects: (!io !fs)
[[nodiscard]] AlVal xar_skip(auto tool, auto label, auto ref_path) {
  const auto td = xar_skip_td_of(ref_path);
  (void)(al_print(al_cat("[SKIP] ", label, ": ", tool, " not found")));
  if (al_equal(td, "")) {
    (void)(nullptr);
  } else {
    const auto lp = al_cat(td, "/skips.log");
    const auto old = al_if(al_is_null(al_sys_stat(lp)), [&]() { return ""; }, [&]() { return al_read_file(lp); });
    (void)(al_write_file(lp, al_cat(old, tool, "|", label, "\n")));
  }
  return nullptr;
}

/// Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`).
[[nodiscard]] AlVal xar_count_nl(auto s, auto idx, auto acc) {
  if (idx >= al_len(s)) {
    return acc;
  } else {
    return xar_count_nl(
      s,
      al_fx_add(idx, int64_t{1}),
      al_if((al_at(s, idx) == int64_t{10}), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Read `skips.log` from the self-test temp directory and return the total number of skipped
/// optional-tool checks.
// effects: !fs
[[nodiscard]] AlVal xar_skip_count(auto td) {
  const auto lp = al_cat(td, "/skips.log");
  if (al_is_null(al_sys_stat(lp))) {
    return int64_t{0};
  } else {
    return xar_count_nl(al_read_file(lp), int64_t{0}, int64_t{0});
  }
}

/// "t" / "nil" / "skip" for report details
[[nodiscard]] AlVal xar_okstr(auto ok, auto err) {
  if (al_equal(err, "SKIPPED")) {
    return "skip";
  } else if (al_truthy(ok)) {
    return "t";
  } else {
    return "nil";
  }
}

/// Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
/// When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_exec_expect(auto tool_name, auto tool_path, auto argv, auto stdin_s, auto want, auto label, auto ref_path) {
  if (al_equal(tool_path, "")) {
    (void)(xar_skip(tool_name, label, ref_path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(argv, stdin_s);
    const auto rc = al_head(res);
    const auto got = xar_trim(al_head(al_tail(res)));
    const auto err = xar_trim(al_nth(int64_t{2}, res));
    if ((rc == int64_t{0}) && al_equal(got, want)) {
      return std::make_tuple(true, got);
    } else {
      return std::make_tuple(nullptr, al_cat("rc=", al_str(rc), " got=", got, " err=", err));
    }
  }
}

/// Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
/// optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_exec_expect_ok(auto tool_name, auto tool_path, auto argv, auto stdin_s, auto want, auto label, auto ref_path) {
  const auto [ok, _det] = xar_exec_expect(tool_name, tool_path, argv, stdin_s, want, label, ref_path);
  return ok;
}

/// Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran.
[[nodiscard]] AlVal xar_live_skip_note(auto d1, auto d2) {
  if (al_equal(d1, "SKIPPED") || al_equal(d2, "SKIPPED")) {
    return " (optional live exec SKIPPED)";
  } else {
    return "";
  }
}

/// Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_preflight_td(auto td) {
  (void)(al_print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---"));
  {
    const auto py = xar_which("python3");
    const auto nd = xar_which("node");
    const auto tsc = xar_which("tsc");
    const auto gf = xar_which("gofmt");
    const auto el = xar_which("erlc");
    const auto erl = xar_which("erl");
    const auto rs = xar_which("rustc");
    const auto gp = xar_which("g++");
    const auto go = xar_which("go");
    const auto sw = xar_which("swiftc");
    const auto kt = xar_which("kotlinc");
    (void)(xar_write_tool_cache(td, "go", go));
    (void)(xar_write_tool_cache(td, "python3", py));
    (void)(xar_write_tool_cache(td, "node", nd));
    (void)(xar_write_tool_cache(td, "tsc", tsc));
    (void)(xar_write_tool_cache(td, "gofmt", gf));
    (void)(xar_write_tool_cache(td, "erlc", el));
    (void)(xar_write_tool_cache(td, "erl", erl));
    (void)(xar_write_tool_cache(td, "rustc", rs));
    (void)(xar_write_tool_cache(td, "g++", gp));
    (void)(xar_write_tool_cache(td, "swiftc", sw));
    (void)(xar_write_tool_cache(td, "kotlinc", kt));
    (void)(al_print(al_cat("  python3: ", al_if(al_equal(py, ""), [&]() { return "MISSING"; }, [&]() { return py; }))));
    (void)(al_print(al_cat("  node: ", al_if(al_equal(nd, ""), [&]() { return "MISSING"; }, [&]() { return nd; }))));
    (void)(al_print(al_cat("  tsc: ", al_if(al_equal(tsc, ""), [&]() { return "MISSING"; }, [&]() { return tsc; }))));
    (void)(al_print(al_cat("  gofmt: ", al_if(al_equal(gf, ""), [&]() { return "MISSING"; }, [&]() { return gf; }))));
    (void)(al_print(al_cat("  erlc: ", al_if(al_equal(el, ""), [&]() { return "MISSING"; }, [&]() { return el; }))));
    (void)(al_print(al_cat("  erl: ", al_if(al_equal(erl, ""), [&]() { return "MISSING"; }, [&]() { return erl; }))));
    (void)(al_print(al_cat("  rustc: ", al_if(al_equal(rs, ""), [&]() { return "MISSING"; }, [&]() { return rs; }))));
    (void)(al_print(al_cat("  g++: ", al_if(al_equal(gp, ""), [&]() { return "MISSING"; }, [&]() { return gp; }))));
    (void)(al_print(al_cat("  go: ", al_if(al_equal(go, ""), [&]() { return "MISSING"; }, [&]() { return go; }))));
    (void)(al_print(al_cat("  swiftc: ", al_if(al_equal(sw, ""), [&]() { return "MISSING"; }, [&]() { return sw; }))));
    (void)(al_print(al_cat("  kotlinc: ", al_if(al_equal(kt, ""), [&]() { return "MISSING"; }, [&]() { return kt; }))));
  }
  return al_print("--- end preflight ---");
}

/// Print the startup dependency preflight banner reporting whether optional host validator tools
/// were found.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xar_preflight() {
  (void)(al_print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---"));
  {
    const auto py = xar_which("python3");
    const auto nd = xar_which("node");
    const auto tsc = xar_which("tsc");
    const auto gf = xar_which("gofmt");
    const auto el = xar_which("erlc");
    const auto erl = xar_which("erl");
    const auto gp = xar_which("g++");
    const auto sw = xar_which("swiftc");
    const auto kt = xar_which("kotlinc");
    (void)(al_print(al_cat("  python3: ", al_if(al_equal(py, ""), [&]() { return "MISSING"; }, [&]() { return py; }))));
    (void)(al_print(al_cat("  node: ", al_if(al_equal(nd, ""), [&]() { return "MISSING"; }, [&]() { return nd; }))));
    (void)(al_print(al_cat("  tsc: ", al_if(al_equal(tsc, ""), [&]() { return "MISSING"; }, [&]() { return tsc; }))));
    (void)(al_print(al_cat("  gofmt: ", al_if(al_equal(gf, ""), [&]() { return "MISSING"; }, [&]() { return gf; }))));
    (void)(al_print(al_cat("  erlc: ", al_if(al_equal(el, ""), [&]() { return "MISSING"; }, [&]() { return el; }))));
    (void)(al_print(al_cat("  erl: ", al_if(al_equal(erl, ""), [&]() { return "MISSING"; }, [&]() { return erl; }))));
    (void)(al_print(al_cat("  g++: ", al_if(al_equal(gp, ""), [&]() { return "MISSING"; }, [&]() { return gp; }))));
    (void)(al_print(al_cat("  swiftc: ", al_if(al_equal(sw, ""), [&]() { return "MISSING"; }, [&]() { return sw; }))));
    (void)(al_print(al_cat("  kotlinc: ", al_if(al_equal(kt, ""), [&]() { return "MISSING"; }, [&]() { return kt; }))));
  }
  return al_print("--- end preflight ---");
}

/// Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
/// "SKIPPED")` if `python3` is absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_py(auto path) {
  const auto py = xar_which_cached("python3", path);
  if (al_equal(py, "")) {
    (void)(xar_skip("python3", al_cat("python syntax check ", path), path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(al_list(py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", path), "");
    return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
  }
}

/// Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
/// absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_js(auto path) {
  const auto node = xar_which_cached("node", path);
  if (al_equal(node, "")) {
    (void)(xar_skip("node", al_cat("javascript syntax check ", path), path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(al_list(node, "--check", path), "");
    return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
  }
}

/// Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
/// `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_ts(auto path) {
  const auto node = xar_which_cached("node", path);
  if (al_equal(node, "")) {
    (void)(xar_skip("node", al_cat("typescript syntax check ", path), path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto js_cmd = al_cat("const fs=require('fs'), m=require('module'), cp=require('child_process');", "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}", "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});", "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});", "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}");
    const auto res = al_sys_exec(al_list(node, "-e", js_cmd, path), "");
    if ((al_head(res) == int64_t{0}) && al_equal(al_nth(int64_t{1}, res), "NO_STRIP_TS")) {
      (void)(xar_skip("node(stripTypeScriptTypes)", al_cat("typescript syntax check ", path), path));
      return std::make_tuple(true, "SKIPPED");
    } else {
      return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
    }
  }
}

/// Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
/// returning `(values t "SKIPPED")` if `rustc` is absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_rust(auto path, auto td) {
  const auto rs = xar_which_cached("rustc", path);
  if (al_equal(rs, "")) {
    (void)(xar_skip("rustc", al_cat("rust syntax check ", path), path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto rmeta = xar_path_join(td, "check.rmeta");
    const auto res = al_sys_exec(al_list(rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", rmeta, path), "");
    (void)(xar_safe_unlink(rmeta));
    return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
  }
}

/// Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_go(auto path) {
  const auto gf = xar_which_cached("gofmt", path);
  if (al_equal(gf, "")) {
    (void)(xar_skip("gofmt", "go syntax check", path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(al_list(gf, "-e", path), "");
    return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
  }
}

/// Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_erl(auto path, auto td) {
  const auto erlc = xar_which_cached("erlc", path);
  if (al_equal(erlc, "")) {
    (void)(xar_skip("erlc", "erlang erlc check", path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(al_list(erlc, "-o", td, path), "");
    return std::make_tuple((al_head(res) == int64_t{0}), al_cat(al_nth(int64_t{1}, res), al_nth(int64_t{2}, res)));
  }
}

/// Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_validate_cpp(auto path) {
  const auto gpp = xar_which_cached("g++", path);
  if (al_equal(gpp, "")) {
    (void)(xar_skip("g++", "c++20 syntax check", path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto res = al_sys_exec(al_list(gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", path), "");
    return std::make_tuple((al_head(res) == int64_t{0}), al_nth(int64_t{2}, res));
  }
}

/// Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_compile_run_cpp(auto tool, auto path, auto td, auto want_out) {
  const auto bin = xar_which_cached(tool, path);
  if (al_equal(bin, "")) {
    (void)(xar_skip(tool, al_cat("c++20 compile+run (", tool, ")"), path));
    return std::make_tuple(true, "SKIPPED");
  } else {
    const auto exe = xar_path_join(td, al_cat("run_", tool));
    const auto cres = al_sys_exec(al_list(bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", exe), "");
    if (!(al_head(cres) == int64_t{0})) {
      (void)(xar_safe_unlink(exe));
      return std::make_tuple(nullptr, al_cat(tool, " compile: ", al_nth(int64_t{2}, cres)));
    } else {
      const auto rres = al_sys_exec(al_list(exe), "");
      (void)(xar_safe_unlink(exe));
      if ((al_head(rres) == int64_t{0}) && al_equal(al_nth(int64_t{1}, rres), want_out)) {
        return std::make_tuple(true, "");
      } else {
        return std::make_tuple(nullptr, al_cat(tool, " run rc=", al_str(al_head(rres)), " out=", al_nth(int64_t{1}, rres), " err=", al_nth(int64_t{2}, rres)));
      }
    }
  }
}

/// Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
/// `match`, f64, vectors, and quotes.
[[nodiscard]] AlVal xar_st_synthetic_src() {
  return al_cat("(export calc-pt)\n", "(defstruct pt x y)\n", "(defstruct box tag inner)\n", "(defun-local helper-inc (x)\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", "(defun match-stmt-demo (bx)\n", "  (match bx\n", "    ((box 'ok (pt px py)) (fx+ px py))\n", "    (_ 0)))\n", "(defun calc-pt (a b s m v)\n", "  (let ((pt1 (make-pt a b))\n", "        (a (fx+ a 10)))\n", "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n", "      (let* ((fn (lambda (k) (fx+ k q)))\n", "             (sub (slice s 0 2))\n", "             (ch (char-code-at sub 0))\n", "             (mv1 (map-put (make-map) 'k r))\n", "             (has (map-has mv1 'k))\n", "             (got (map-get mv1 'k))\n", "             (v0 (vec-ref v 0))\n", "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n", "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n", "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n", "             (m1 (match (make-box 'ok pt1)\n", "                   ((box 'ok (pt px py)) (fx+ px py))\n", "                   (_ (error \"bad box\")))))\n", "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n", "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n");
}

/// Strip trailing ASCII whitespace and newlines from a string.
[[nodiscard]] AlVal xar_trim_ws_end(auto s, auto i) {
  if (i <= int64_t{0}) {
    return "";
  } else {
    const auto cc = al_at(s, al_fx_sub(i, int64_t{1}));
    if ((cc == int64_t{10}) || (cc == int64_t{13}) || (cc == int64_t{32}) || (cc == int64_t{9})) {
      return xar_trim_ws_end(s, al_fx_sub(i, int64_t{1}));
    } else {
      return al_sub(s, int64_t{0}, i);
    }
  }
}

/// Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout).
[[nodiscard]] AlVal xar_trim(auto s) {
  return xar_trim_ws_end(s, al_len(s));
}

/// Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
/// execution checks.
// effects: !exec
[[nodiscard]] AlVal xar_make_temp_dir() {
  const auto res = al_sys_exec(al_list("mktemp", "-d", "/tmp/xa_render_st_XXXXXX"), "");
  if (al_head(res) == int64_t{0}) {
    const auto raw = al_nth(int64_t{1}, res);
    const auto td = xar_trim_ws_end(raw, al_len(raw));
    if (al_len(td) > int64_t{0}) {
      return td;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Remove `skips.log` and the self-test temporary directory once all checks complete.
// effects: (!fs-rw !exec)
[[nodiscard]] AlVal xar_rm_temp_dir(auto td) {
  if (!al_is_null(td)) {
    return al_sys_exec(al_list("/bin/rm", "-rf", "--", td), "");
  } else {
    return nullptr;
  }
}

/// Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
/// syntax and idioms.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_synthetic(auto td) {
  return xar_with_parsed(
    "synthetic-all-features",
    forms,
    xar_st_synthetic_src(),
    xar_st_m_render(
      forms,
      (py_out("py", true))(js_out("js", true), ts_out("ts"), rs_out("rust")),
      xar_with_py_js_check(
        td,
        "syn",
        py_out,
        js_out,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto has_pure = al_and(
            xar_has_all(py_out, "pure view (python)", "0 effectful"),
            [&]() -> AlVal {
              return xar_has_all(js_out, "pure view (js)", "0 effectful");
            }
          );
          const auto has_idioms = al_and(
            xar_has_all(py_out, "@dataclass(frozen=True)", "match "),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(js_out, "function "),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(ts_out, "export interface "),
                    [&]() -> AlVal {
                      return xar_str_contains_p(rs_out, "pub struct ");
                    }
                  );
                }
              );
            }
          );
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(has_pure, [&]() -> AlVal { return has_idioms; });
                }
              );
            }
          );
          return xar_st_report(
            "synthetic-all-features",
            ok,
            al_if(al_truthy(ok), [&]() { return "py ast.parse=0, js node--check=0, ts/rust idioms ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("pure"(has_pure), "idioms"(has_idioms)), " py_err=", py_err, " js_err=", js_err); })
          );
        }()
      )
    )
  );
}

/// Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
/// `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_effects_pure_by_default(auto td) {
  const auto src = al_cat("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n", "(def log-msg ((s str)) -> i64 !io (print s) 0)\n", "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n", "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n", "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n");
  return xar_with_parsed(
    "effects-pure-by-default",
    forms,
    src,
    [&]() -> AlVal {
      const auto [py_out, _d1, _s1, ef1, _l1] = xar_render_program(forms, "py", nullptr);
      return xar_st_m_render(
        forms,
        js_out("js")(ts_out("ts"), rs_out("rust")),
        [&]() -> AlVal {
          const auto [cmp_out, _d5, _s5, ef5, _l5] = xar_render_program(forms, "compact", nullptr);
          return xar_with_py_js_check(
            td,
            "eff",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            [&]() -> AlVal {
              const auto re_cmp = xar_parse_lisp(cmp_out);
              const auto no_legacy = ((!(al_truthy(xar_str_contains_p(py_out, "!IMPURE")))) &&
                (!(al_truthy(xar_str_contains_p(js_out, "!IMPURE")))) &&
                (!(al_truthy(xar_str_contains_p(py_out, "!pure")))) &&
                (!(al_truthy(xar_str_contains_p(js_out, "@pure")))));
              const auto has_banner = al_and(
                (ef1 == int64_t{4}),
                [&]() -> AlVal {
                  return al_and(
                    (ef5 == int64_t{4}),
                    [&]() -> AlVal {
                      return al_and(
                        xar_has_all(
                          py_out,
                          "[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
                          "effects: sys-exec=1"
                        ),
                        [&]() -> AlVal {
                          return xar_str_contains_p(js_out, "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]");
                        }
                      );
                    }
                  );
                }
              );
              const auto has_caps = al_and(
                xar_has_all(
                  py_out,
                  "# !caps: !io\n",
                  "# !caps: (!io !fs-ro)\n",
                  "# !caps: !dyn\n",
                  "# !caps: !exec\n"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xar_has_all(js_out, "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(ts_out, "@caps !dyn"),
                        [&]() -> AlVal {
                          return al_and(
                            xar_has_all(rs_out, "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n"),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_is_null(al_head(re_cmp))),
                                [&]() -> AlVal {
                                  return xar_has_all(cmp_out, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn");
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
              const auto ok = al_and(
                py_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_ok,
                    [&]() -> AlVal {
                      return al_and(
                        no_legacy,
                        [&]() -> AlVal {
                          return al_and(has_banner, [&]() -> AlVal { return has_caps; });
                        }
                      );
                    }
                  );
                }
              );
              return xar_st_report(
                "effects-pure-by-default",
                ok,
                al_if(al_truthy(ok), [&]() { return "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("leg"(no_legacy), "bnr"(has_banner), "caps"(has_caps)), " py_err=", py_err, " js_err=", js_err); })
              );
            }()
          );
        }()
      );
    }()
  );
}

/// Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
/// syntax-checking both.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_mini_alien(auto td) {
  if (!al_truthy(xar_regular_file_p("bench/mini_alien.aln"))) {
    (void)(xar_skip("bench/mini_alien.aln", "stress-mini-alien", al_cat(td, "/x")));
    return true;
  } else {
    const auto t0 = al_sys_time_ns();
    return xar_with_parsed(
      "stress-mini-alien",
      forms,
      al_read_file("bench/mini_alien.aln"),
      [&]() -> AlVal {
        const auto [py_out, df, _st, _imp, pyl] = xar_render_program(forms, "py", nullptr);
        const auto [js_out, _df2, _st2, _imp2, jsl] = xar_render_program(forms, "js", nullptr);
        const auto dt_ms = xar_format_ms((al_sys_time_ns() - t0));
        return xar_with_py_js_check(
          td,
          "mini",
          py_out,
          js_out,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto ok = al_and(py_ok, [&]() -> AlVal { return js_ok; });
            return xar_st_report(
              "stress-mini-alien",
              ok,
              al_if(al_truthy(ok), [&]() { return al_cat("defuns=", al_str(df), " py_lines=", al_str(pyl), " js_lines=", al_str(jsl), " render_ms=", dt_ms); }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_err=", py_err, " js_err=", js_err); })
            );
          }()
        );
      }()
    );
  }
}

/// Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
/// and short alias ops across all 4 target languages.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_typed_hints(auto td) {
  const auto src = al_cat("(defstruct point (x i64) (y i64))\n", "(defstruct box (val f64))\n", "(defstruct legacy-pt (x y))\n", "(defstruct node (tag sym) val (next any))\n", "(struct pair-box (a i64) (b str))\n", "(defun add-pts ((a point) (b point)) -> point\n", "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n", "        ((y i64) (fx+ (point-y a) (point-y b))))\n", "    (make-point x y)))\n", "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n", "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n", "         (v (f64-vec-ref fv 0)))\n", "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n", "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n", "  (bind (k c) (values (len xs) (byte s 0))\n", "    (let* ((m0 (map))\n", "           (m1 (map \"a\" k \"b\" c))\n", "           (m2 (put m1 \"c\" (int v)))\n", "           (m3 (del m2 \"b\"))\n", "           (ok (has m3 \"a\"))\n", "           (g (get m3 \"a\"))\n", "           (s1 (cat (sub s 0 1) (str g)))\n", "           (x0 (at xs 0))\n", "           (sy (sym s1)))\n", "      (values (if ok (+ x0 g) 0) (str sy)))))\n", "(def- local-inc ((x i64)) -> i64 (+ x 1))\n");
  return xar_with_parsed(
    "typed-hints-all-langs",
    forms,
    src,
    xar_st_m_render(
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      xar_with_py_js_check(
        td,
        "ty",
        py_out,
        js_out,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto py_chk = xar_has_all(
            py_out,
            "def add_pts(a: Point, b: Point) -> Point:",
            "x: int",
            "val: float",
            "list[int]",
            "dict[str, int]",
            "list[float]",
            "tuple[int, str]",
            "y: object",
            "class PairBox:",
            "def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
            "al_at(s, 0)",
            "al_int(v)",
            "map_del(m2, \"b\")",
            "def local_inc(x: int) -> int:"
          );
          const auto js_chk = xar_has_all(
            js_out,
            "@param {Point}",
            "@returns {Point}",
            "new Map([[\"a\", k], [\"b\", c]])",
            "al_at(s, 0n)",
            "al_int(v)"
          );
          const auto ts_chk = xar_has_all(
            ts_out,
            "export function addPts(a: Point, b: Point): Point",
            "readonly x: bigint;",
            "readonly val: number;",
            "ReadonlyMap<string, bigint>",
            "Float64Array",
            "export interface PairBox",
            "export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
            "new Map()",
            "al_len(xs)"
          );
          const auto rs_chk = xar_has_all(
            rs_out,
            "pub fn add_pts(a: Point, b: Point) -> Point",
            "pub x: i64,",
            "pub val: f64,",
            "HashMap<String, i64>",
            "Vec<f64>",
            "pub struct PairBox",
            "pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
            "HashMap::new()",
            "HashMap::from([(\"a\", k), (\"b\", c)])",
            "al_at(s, 0)",
            "(v as i64)",
            "g.to_string()"
          );
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    py_chk,
                    [&]() -> AlVal {
                      return al_and(js_chk, [&]() -> AlVal { return al_and(ts_chk, [&]() -> AlVal { return rs_chk; }); });
                    }
                  );
                }
              );
            }
          );
          return xar_st_report(
            "typed-hints-all-langs",
            ok,
            al_if(al_truthy(ok), [&]() { return "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err); })
          );
        }()
      )
    )
  );
}

/// Self-test verifying source-preserving compact rewriting: canonical renames, preserved
/// comments/quotes, shadowing safety, size shrink, and re-parse parity.
// effects: !io
[[nodiscard]] AlVal xar_st_compact() {
  const auto src = al_cat("; keep-this-comment!\n", "(defstruct pt (x i64) (y i64))\n", "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n", "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n", "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n", "    (let* ((m0 (make-map))\n", "           (m1 (map-put m0 \"k\" (number-to-string a)))\n", "           (g (map-get m1 \"k\"))\n", "           (c (char-code-at s i))\n", "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n", "           (q '(defun string-append map-get))\n", "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n", "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n", "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n", "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n", "                  (fx+ (string-length sub) (len msg)))))\n", "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n");
  return xar_with_parsed(
    "compact-rerender-roundtrip",
    forms,
    src,
    [&]() -> AlVal {
      const auto cmp_out = xar_st_m_rcmp_src(src, forms, AlMap{});
      const auto has_renames = xar_has_all(
        cmp_out,
        "(def ",
        "(def- ",
        "(struct ",
        "(bind ",
        "(map)",
        "(cat ",
        "(get ",
        "(number-to-string a)",
        "(vec-ref v 0)",
        "(char-code-at s i)"
      );
      const auto has_comment = xar_str_contains_p(cmp_out, "; keep-this-comment!");
      const auto has_quote = xar_str_contains_p(cmp_out, "'(defun string-append map-get)");
      const auto has_f64vec = xar_has_all(cmp_out, "(f64-vec-len fv)", "(f64-vec-ref fv 0)");
      const auto has_shadow = xar_has_all(cmp_out, "(number-to-string 5)", "(sub 1)", "(string-length sub)");
      const auto has_types = xar_str_contains_p(cmp_out, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64");
      const auto shrank_ok = ((al_len(cmp_out) < al_len(src)) && (xar_count_lines(cmp_out) == xar_count_lines(src)));
      const auto reparsed_std = xa_std_parse_lisp(cmp_out);
      const auto reparsed_fast = xar_parse_lisp(cmp_out);
      const auto parse_ok = ((!al_is_null(al_head(reparsed_fast))) &&
        (xar_proper_list_len(reparsed_std) == int64_t{3}) &&
        (xar_proper_list_len(al_tail(reparsed_fast)) == int64_t{3}));
      const auto ok = al_and(
        has_renames,
        [&]() -> AlVal {
          return al_and(
            has_comment,
            [&]() -> AlVal {
              return al_and(
                has_quote,
                [&]() -> AlVal {
                  return al_and(
                    has_f64vec,
                    [&]() -> AlVal {
                      return al_and(
                        has_shadow,
                        [&]() -> AlVal {
                          return al_and(
                            has_types,
                            [&]() -> AlVal {
                              return al_and(shrank_ok, [&]() -> AlVal { return parse_ok; });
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
      return xar_st_report(
        "compact-rerender-roundtrip",
        ok,
        [&]() -> AlVal {
          if (al_truthy(ok)) {
            return "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok";
          } else {
            return al_cat("renames=", xar_st_m_tf(has_renames), xar_st_m_flags(
              "comment"(has_comment),
              "quote"(has_quote),
              "f64vec"(has_f64vec),
              "shadow"(has_shadow),
              "types"(has_types),
              "shrink"(shrank_ok),
              "parse"(parse_ok)
            ));
          }
        }()
      );
    }()
  );
}

/// Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
/// and `xa-jit-sandbox` rendering across all 5 targets.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_contracts(auto td) {
  const auto src = al_cat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n", "  (requires (> (vec-len xs) 0))\n", "  (ensures (>= result 0))\n", "  (let* ((v1 (i64-vec-make 3 1))\n", "         (v2 (i64-vec-from-list '(1 2 3)))\n", "         (v3 (i64-vec-set v1 0 9))\n", "         (s1 (i64-vec-sum v3))\n", "         (fv2 (f64-vec-set fv 0 (f64 1)))\n", "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n", "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n", "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n");
  return xar_with_parsed(
    "contracts-and-wave1",
    forms,
    src,
    xar_st_m_render(
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      [&]() -> AlVal {
        const auto cmp_out = xar_st_m_rcmp_src(src, forms, AlMap{});
        return xar_with_py_js_check(
          td,
          "ctr",
          py_out,
          js_out,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto py_chk = xar_has_all(
              py_out,
              "assert (lo <= hi), \"requires\"",
              "assert ((result >= lo) and (result <= hi)), \"ensures\"",
              "return result",
              "xs: list[int]",
              "f64_vec_set(",
              "isinstance(fv, list)",
              "sum("
            );
            const auto js_chk = xar_has_all(
              js_out,
              "@requires (lo <= hi)",
              "@ensures ((result >= lo) && (result <= hi))",
              "f64VecSet(",
              "(fv instanceof Float64Array)",
              "@param {bigint[]} xs"
            );
            const auto ts_chk = xar_has_all(
              ts_out,
              "@requires (lo <= hi)",
              "@ensures ((result >= lo) && (result <= hi))",
              "f64VecSet(",
              "xs: bigint[]"
            );
            const auto rs_chk = xar_has_all(
              rs_out,
              "debug_assert!((lo <= hi));",
              "debug_assert!(((result >= lo) && (result <= hi)));",
              "xs: Vec<i64>",
              "f64_vec_set(",
              "let result ="
            );
            const auto cmp_chk = xar_has_all(
              cmp_out,
              "(requires (<= lo hi))",
              "(requires (> (vec-len xs) 0))",
              "(f64-vec-set ",
              "(f64-vecp fv)",
              "(ensures (>= result 0))"
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      py_chk,
                      [&]() -> AlVal {
                        return al_and(
                          js_chk,
                          [&]() -> AlVal {
                            return al_and(
                              ts_chk,
                              [&]() -> AlVal {
                                return al_and(rs_chk, [&]() -> AlVal { return cmp_chk; });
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
            return xar_st_report(
              "contracts-and-wave1",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok";
                } else {
                  return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags(
                    "py_chk"(py_chk),
                    "js_chk"(js_chk),
                    "ts_chk"(ts_chk),
                    "rs_chk"(rs_chk),
                    "cmp_chk"(cmp_chk)
                  ), " py_err=", py_err, " js_err=", js_err);
                }
              }()
            );
          }()
        );
      }()
    )
  );
}

/// Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
/// `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_adt_and_decreases(auto td) {
  const auto src = al_cat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit n) n)\n", "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n", "(def sample-expr () -> Expr\n", "  (Add (Lit 2) (Lit 3)))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit _) 1)\n", "    (t 0)))\n", "(def is-lit-expr ((e Expr)) -> i64\n", "  (+ 0 (match e\n", "         ((Lit _) 1)\n", "         (t 0))))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e\n", "    ((Add _ _) 1)\n", "    (else 0)))\n", "(def bool-t ((b bool)) -> i64\n", "  (match b\n", "    (t 1)\n", "    (else 0)))\n", "(def sum-to ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n", "  (let* ((raw (mmap-file p))\n", "         (ax (f64-vec-axpy a x y))\n", "         (st (xa-jit-sandbox-stats))\n", "         (srv (unix-listen \"/tmp/s\"))\n", "         (cli (unix-connect \"/tmp/s\"))\n", "         (acc (unix-accept srv))\n", "         (ln (unix-read-line acc))\n", "         (wr (unix-write cli \"ok\")))\n", "    (unix-close acc)\n", "    (unix-close cli)\n", "    (unix-close srv)\n", "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n");
  return xar_with_parsed(
    "adt-and-decreases",
    forms,
    src,
    xar_st_m_render(
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      [&]() -> AlVal {
        const auto cmp_out = xar_st_m_rcmp_src(src, forms, AlMap{});
        return xar_with_py_js_check(
          td,
          "adt",
          py_out,
          js_out,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto py_chk = xar_has_all(
              py_out,
              "@dataclass(frozen=True)",
              "class Lit:",
              "class Add:",
              "Expr = Lit | Add",
              "case _:",
              "case True:",
              "(1 if isinstance(",
              "# decreases: n",
              "assert (n >= 0), \"requires\"",
              "assert (result >= 0), \"ensures\"",
              "mmap_file(",
              "f64_vec_axpy(",
              "xa_jit_sandbox_stats(",
              "unix_listen(",
              "effects: xa-jit-call=1, io=9"
            );
            const auto js_chk = xar_has_all(
              js_out,
              "@typedef",
              "function Lit(n)",
              "function Add(a, b)",
              "} else {",
              "(__xar_m === true)",
              "// decreases: n",
              "mmapFile(",
              "f64VecAxpy("
            );
            const auto ts_chk = xar_has_all(
              ts_out,
              "export type Expr = ",
              "export function Lit(",
              "export function Add(",
              "} else {",
              "(__xar_m === true)",
              "// decreases: n"
            );
            const auto rs_chk = xar_has_all(
              rs_out,
              "#[derive(Debug, Clone, PartialEq)]",
              "pub enum Expr",
              "Lit(i64),",
              "Add(Box<Expr>, Box<Expr>),",
              "Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
              "_ => {",
              "true => {",
              "// decreases: n"
            );
            const auto cmp_fast = xar_parse_lisp(cmp_out);
            const auto cmp_chk = al_and(
              (!al_is_null(al_head(cmp_fast))),
              [&]() -> AlVal {
                return xar_has_all(
                  cmp_out,
                  "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))",
                  "(decreases n)"
                );
              }
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      py_chk,
                      [&]() -> AlVal {
                        return al_and(
                          js_chk,
                          [&]() -> AlVal {
                            return al_and(
                              ts_chk,
                              [&]() -> AlVal {
                                return al_and(rs_chk, [&]() -> AlVal { return cmp_chk; });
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
            return xar_st_report(
              "adt-and-decreases",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok";
                } else {
                  return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags(
                    "py_chk"(py_chk),
                    "js_chk"(js_chk),
                    "ts_chk"(ts_chk),
                    "rs_chk"(rs_chk),
                    "cmp_chk"(cmp_chk)
                  ), " py_err=", py_err, " js_err=", js_err);
                }
              }()
            );
          }()
        );
      }()
    )
  );
}

/// Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
/// JS/TS `_tag`, comment `*/`/newline sanitization, and `_xa_m0` hygiene.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_security_fixes(auto td) {
  const auto src = al_cat("(data Opt (None) (Some (val i64)))\n", "(data TagNode (Leaf (tag sym)) (EmptyVal))\n", "(def opt-or ((o Opt) (d i64)) -> i64\n", "  (match o (None d) ((Some v) v)))\n", "(def mk-none () -> Opt None)\n", "(def mk-empty-tag () -> TagNode EmptyVal)\n", "(def match-tag ((n TagNode)) -> sym\n", "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n", "(def cmt-safe ((s str) (n i64)) -> i64\n", "  (requires (equal s \"*/ alert(1) /*\"))\n", "  (decreases \"a\\nb\")\n", "  n)\n", "(def py-sym-match ((_g0 i64) (x any)) -> i64\n", "  (match x ('ok _g0) (_ 0)))\n");
  return xar_with_parsed(
    "security-fixes",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      xar_with_py_js_check(
        td,
        "sec",
        py_out,
        js_out,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto san_nl = al_equal(xar_sanitize_comment("a\nb*/c", true), "a b* /c");
          const auto py_chk = al_and(
            san_nl,
            [&]() -> AlVal {
              return xar_has_all(
                py_out,
                "return None_()",
                "case None_():",
                "class EmptyVal:",
                "TagNode = Leaf | EmptyVal",
                "return EmptyVal()",
                "case EmptyVal():",
                "_xa_m0",
                "# decreases: \"a\\nb\""
              );
            }
          );
          const auto js_chk = xar_st_m_chk(
            js_out,
            _has(
              "return None();",
              "=== \"None\"",
              "_tag: \"Leaf\", tag",
              "return EmptyVal();",
              "_tag === \"EmptyVal\"",
              "// decreases: \"a\\nb\"",
              "* / alert(1)"
            ),
            _no("*/ alert(1)")
          );
          const auto ts_chk = xar_st_m_chk(
            ts_out,
            _has(
              "return None();",
              "export type TagNode =",
              "return EmptyVal();",
              "{ _tag: \"Leaf\"; tag:",
              "_tag === \"EmptyVal\"",
              "// decreases: \"a\\nb\"",
              "* / alert(1)"
            ),
            _no("*/ alert(1)")
          );
          const auto rs_chk = xar_has_all(
            rs_out,
            "Opt::None",
            "pub enum TagNode",
            "TagNode::EmptyVal =>",
            "// decreases: \"a\\nb\""
          );
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    py_chk,
                    [&]() -> AlVal {
                      return al_and(js_chk, [&]() -> AlVal { return al_and(ts_chk, [&]() -> AlVal { return rs_chk; }); });
                    }
                  );
                }
              );
            }
          );
          return xar_st_report(
            "security-fixes",
            ok,
            al_if(al_truthy(ok), [&]() { return "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err); })
          );
        }()
      )
    )
  );
}

/// Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
/// `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_sprint234(auto td) {
  const auto src = al_cat("(data (Option a) (None) (Some (val a)))\n", "(data (Result a e) (Ok (val a)) (Err (err e)))\n", "(struct (Box a) (val a))\n", "(data Msg (Ping (n i64)))\n", "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n", "  (Some x))\n", "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n", "  (match o\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some v) 0)\n", "    (None 0)))\n", "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n", "  (funcall f x))\n", "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n", "  (with-arena\n", "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n", "      (let ((d (f32-vec-dot a tmp))\n", "            (s1 (i32-vec-sum b))\n", "            (idx (u8-vec-find c 65 0)))\n", "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n", "(def check-res ((r (Result i64 str))) -> i64\n", "  (match r\n", "    ((Ok v) :when (> v 10) v)\n", "    ((Ok v) (unwrap-pos (Some v)))\n", "    ((Err _) -1)))\n", "(def guard-fall ((x i64)) -> i64\n", "  (match x\n", "    (n :when (> n 5) n)\n", "    (_ 0)))\n", "(def wait-msg () -> i64\n", "  (recv-match\n", "    ((Ping v) :when (> v 0) v)\n", "    ((:after 50) 0)))\n", "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n", "  (par-let (((a i64) (force (future 10)))\n", "            (b (if (futurep (future 1)) 1 0)))\n", "    (let ((ys (pmap-vec f xs)))\n", "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n", "(module Geo\n", "  (export norm2)\n", "  (import Extra :only (helper) :as ex)\n", "  (def norm2 ((x i64)) -> i64\n", "    (+ (ex/helper x) 1)))\n");
  return xar_with_parsed(
    "sprint234",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust"), cmp_src(al_sym(":cmp-src"), nullptr)),
      [&]() -> AlVal {
        const auto cmp_ast = xar_st_m_r(forms, "compact", nullptr);
        return xar_with_py_js_check(
          td,
          "sp234",
          py_out,
          js_out,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto re_src = xar_parse_lisp(cmp_src);
            const auto re_ast = xar_parse_lisp(cmp_ast);
            const auto py_chk = xar_st_m_chk(
              py_out,
              _has(
                "Generic[A]",
                "Option[int]",
                "Result[int, str]",
                "f32_vec_dot",
                "if (v > 0):",
                "if (n > 5):",
                "# with-arena",
                "# par-let",
                "pmap_vec",
                "pfold",
                "futurep",
                "force(future(10))",
                "# recv-match",
                "pure view (python)",
                "2 effectful",
                "# !caps: (!io !fs-ro)",
                "# !caps: !dyn",
                "ex.helper",
                "!unique"
              ),
              _no("!pure")
            );
            const auto js_chk = xar_st_m_chk(
              js_out,
              _has(
                "f32VecDot",
                "@caps (!io !fs-ro)",
                "@caps !dyn",
                "with-arena",
                "// par-let",
                "pmapVec",
                "pfold",
                "recv-match",
                "ex.helper",
                "&&"
              ),
              _no("@pure")
            );
            const auto ts_chk = xar_has_all(
              ts_out,
              "type Option<A> =",
              "type Result<A, E> =",
              "interface Box<A>",
              "Option<bigint>",
              "Result<bigint, string>",
              "@caps !dyn",
              "namespace geo",
              "ex.helper",
              "// par-let",
              "pmapVec",
              "Float32Array"
            );
            const auto rs_chk = xar_has_all(
              rs_out,
              "pub enum Option<A>",
              "pub struct Box<A>",
              "Option<i64>",
              "Result<i64, String>",
              "// !caps: !dyn",
              "if (v > 0) =>",
              "pub mod geo",
              "ex::helper",
              "// par-let",
              "pmap_vec",
              "Vec<f32>"
            );
            const auto cmp_chk = al_and(
              (!al_is_null(al_head(re_src))),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(al_head(re_ast))),
                  [&]() -> AlVal {
                    return al_and(
                      xar_has_all(
                        cmp_src,
                        "(Option a)",
                        "!f32-vec",
                        "(!io !fs-ro)",
                        "-> i64 !dyn",
                        "(x i64 (> x 0))",
                        "-> (i64 (>= result 0))",
                        ":when",
                        "(with-arena",
                        "(par-let",
                        "(recv-match",
                        "(module Geo"
                      ),
                      [&]() -> AlVal {
                        return xar_has_all(
                          cmp_ast,
                          "!f32-vec",
                          "(!io !fs-ro)",
                          "-> i64 !dyn",
                          ":when",
                          "(with-arena",
                          "(par-let",
                          "(pmap-vec",
                          "(pfold",
                          "(recv-match",
                          "(module geo"
                        );
                      }
                    );
                  }
                );
              }
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      py_chk,
                      [&]() -> AlVal {
                        return al_and(
                          js_chk,
                          [&]() -> AlVal {
                            return al_and(
                              ts_chk,
                              [&]() -> AlVal {
                                return al_and(rs_chk, [&]() -> AlVal { return cmp_chk; });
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
            return xar_st_report(
              "sprint234",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok";
                } else {
                  return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags(
                    "py_chk"(py_chk),
                    "js_chk"(js_chk),
                    "ts_chk"(ts_chk),
                    "rs_chk"(rs_chk),
                    "cmp_chk"(cmp_chk)
                  ), " py_err=", py_err, " js_err=", js_err);
                }
              }()
            );
          }()
        );
      }()
    )
  );
}

/// Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
/// truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
[[nodiscard]] AlVal xar_st_fid_src() {
  return al_cat("(def foo-bar (x) (+ x 1))\n", "(def foo_bar (x) (+ x 1000))\n", "(def a? (x) x)\n", "(def a-p (x) x)\n", "(def class (x) x)\n", "(def class_ (x) x)\n", "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n", "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n", "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n", "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n", "(def truthy (x) (if x 'yes 'no))\n", "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n", "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n", "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n", "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n", "(def big () 100000000000000000000)\n");
}

/// Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
/// parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_fidelity(auto td) {
  return xar_with_parsed(
    "render-fidelity",
    forms,
    xar_st_fid_src(),
    xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust")),
      xar_with_py_js_check(
        td,
        "fid",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto m_py = xar_has_all(
            py,
            "def foo_bar(x)",
            "def foo_bar_2(x)",
            "foo_bar_2(1)",
            "def a_p_2(x)",
            "def class__2(x)"
          );
          const auto m_js = xar_has_all(
            js,
            "function fooBar(x)",
            "function foo_bar(x)",
            "function aP(x)",
            "function aP_2(x)"
          );
          const auto m_rs = xar_has_all(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x");
          const auto d_py = xar_has_all(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))");
          const auto d_js = xar_st_m_chk(
            js,
            _has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"),
            _no("(a / b)", "(a % b)")
          );
          const auto d_ts = xar_has_all(ts, "al_div(a, b)", "function al_mod(a: any, b: any)");
          const auto d_rs = xar_st_m_chk(
            rs,
            _has(
              "al_div(a, b)",
              "al_mod(a, b)",
              "fn al_div(a: i64, b: i64)",
              "(if (a == 1) { 42 } else { None })"
            ),
            _no("(a / b)")
          );
          const auto l_rs = xar_has_all(rs, "let x_2 = y;", "let y_2 = x;");
          const auto l_py = xar_has_all(py, "x_2 = y", "y_2 = x", "x_2 = 2");
          const auto t_py = xar_st_m_chk(
            py,
            _has(
              "if al_truthy(x):",
              "def al_truthy(x)",
              "al_truthy(a)",
              "al_or(",
              "((a < 1) and al_truthy(g(b)))"
            ),
            _no("if x:")
          );
          const auto t_js = xar_st_m_chk(js, _has("if (al_truthy(x))", "const al_truthy ="), _no("if (x)"));
          const auto t_ts = xar_str_contains_p(ts, "al_truthy(x)");
          const auto e_js = xar_has_all(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)");
          const auto e_py = xar_has_all(py, "al_eq(a, b)", "def al_eq(a, b)");
          const auto i_all = al_and(
            xar_str_contains_p(py, "al_at(v, -1)"),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(js, "al_at(v, -1n)"),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(rs, "al_vec_ref(v, -2)"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(js, "al_vec_ref(v, 1n)"),
                        [&]() -> AlVal {
                          return xar_str_contains_p(py, "v[1]");
                        }
                      );
                    }
                  );
                }
              );
            }
          );
          const auto w_all = al_and(
            xar_has_all(py, "al_wrap((a + 1))", "def al_wrap(x)"),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(js, "al_wrap((a * a))"),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(rs, "al_wrap((a << 3))"),
                    [&]() -> AlVal {
                      return xar_str_contains_p(ts, "al_wrap((-a))");
                    }
                  );
                }
              );
            }
          );
          const auto b_all = al_and(
            xar_str_contains_p(js, "100000000000000000000n"),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(py, "return 100000000000000000000"),
                [&]() -> AlVal {
                  return xar_str_contains_p(rs, "100000000000000000000i128");
                }
              );
            }
          );
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    m_py,
                    [&]() -> AlVal {
                      return al_and(
                        m_js,
                        [&]() -> AlVal {
                          return al_and(
                            m_rs,
                            [&]() -> AlVal {
                              return al_and(
                                d_py,
                                [&]() -> AlVal {
                                  return al_and(
                                    d_js,
                                    [&]() -> AlVal {
                                      return al_and(
                                        d_ts,
                                        [&]() -> AlVal {
                                          return al_and(
                                            d_rs,
                                            [&]() -> AlVal {
                                              return al_and(
                                                l_rs,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    l_py,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        t_py,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            t_js,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                t_ts,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    e_js,
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        e_py,
                                                                        [&]() -> AlVal {
                                                                          return al_and(i_all, [&]() -> AlVal { return al_and(w_all, [&]() -> AlVal { return b_all; }); });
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
          return xar_st_report(
            "render-fidelity",
            ok,
            al_if(al_truthy(ok), [&]() { return "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " mangle=", xar_st_m_tf(m_py), xar_st_m_tf(m_js), xar_st_m_tf(m_rs), " div=", xar_st_m_tf(d_py), xar_st_m_tf(d_js), xar_st_m_tf(d_ts), xar_st_m_tf(d_rs), " let=", xar_st_m_tf(l_rs), xar_st_m_tf(l_py), " truthy=", xar_st_m_tf(t_py), xar_st_m_tf(t_js), xar_st_m_tf(t_ts), " eq=", xar_st_m_tf(e_js), xar_st_m_tf(e_py), xar_st_m_flags("at"(i_all), "wrap"(w_all), "big"(b_all)), " py_err=", py_err, " js_err=", js_err); })
          );
        }()
      )
    )
  );
}

/// Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
/// rewritten to non-equivalent polymorphic aliases.
[[nodiscard]] AlVal xar_st_cf_kept(auto o) {
  return xar_has_all(
    o,
    "(number-to-string a)",
    "(symbol-to-string a)",
    "(string-length s)",
    "(vec-ref a 0)",
    "(char-code-at s 0)",
    "(map-put a b 1)",
    "(vec-set a 0 1)",
    "(string-to-number s)",
    "(f64->str a)",
    "(f64->int a)",
    "(string-to-symbol s)",
    "(map-len a)",
    "(vec-len a)"
  );
}

/// Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
/// `map-get`/`has`/`del`) still canonicalize.
[[nodiscard]] AlVal xar_st_cf_safe(auto o) {
  return xar_has_all(o, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)");
}

/// Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
/// exact aliases, and respect pattern-bound shadowing.
// effects: !io
[[nodiscard]] AlVal xar_st_compact_fidelity() {
  const auto src = al_cat("(def f (a b s)\n", "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n", "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n", "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n", "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n", "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n");
  return xar_with_parsed(
    "compact-fidelity",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      out(al_sym(":cmp-src"))(out2(al_sym(":cmp"))),
      [&]() -> AlVal {
        const auto ok = al_and(
          xar_st_cf_kept(out),
          [&]() -> AlVal {
            return al_and(
              xar_st_cf_kept(out2),
              [&]() -> AlVal {
                return al_and(
                  xar_st_cf_safe(out),
                  [&]() -> AlVal {
                    return al_and(
                      xar_st_cf_safe(out2),
                      [&]() -> AlVal {
                        return al_and(
                          xar_str_contains_p(out, "(substring \"ab\" 0 1)"),
                          [&]() -> AlVal {
                            return xar_str_contains_p(out2, "(substring \"ab\" 0 1)");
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
        return xar_st_report(
          "compact-fidelity",
          ok,
          al_if(al_truthy(ok), [&]() { return "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize"; }, [&]() { return al_cat("src-rewriter=", out, " ast-rewriter=", out2); })
        );
      }()
    )
  );
}

/// Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
/// generic-arity vs refinement return-type disambiguation.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_mod_scope_and_refinements(auto td) {
  const auto src = al_cat("(struct Point (x i64) (y i64))\n", "(struct (Box a) (val a))\n", "(data (Option a) (None) (Some (val a)))\n", "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n", "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n", "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n", "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n", "(module Alpha\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 1))\n", "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n", "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n", "(module Beta\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 10))\n", "  (def use-beta ((x i64)) -> i64 (helper x)))\n", "(module foo-bar (export k) (def k () -> i64 1))\n", "(module foo_bar (export k) (def k () -> i64 2))\n", "(import Alpha :as al)\n", "(import Beta :only (helper))\n", "(import ExtMod :only (extfn))\n", "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n");
  return xar_with_parsed(
    "mod-scope-and-refinements",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      [&]() -> AlVal {
        const auto cmp_ast = xar_st_m_r(forms, "compact", nullptr);
        return xar_with_py_js_check(
          td,
          "r3m2h1",
          py_out,
          js_out,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto py_chk = xar_st_m_chk(
              py_out,
              _has(
                "def use_box_opt(x: int) -> Box[Option[int]]:",
                "def use_box_ref(x: int) -> Box[int]:",
                "def use_point_ref(x: int) -> Point:",
                "assert (point_x(result) > 0), \"ensures\"",
                "assert (not (result is None)), \"ensures\"",
                "assert (box_val(result) > 0), \"ensures\"",
                "def alpha__helper(",
                "def beta__helper(",
                "class Alpha__Tag:",
                "class Beta__Tag:",
                "class Alpha__MakeTag:",
                "class Beta__MakeTag:",
                "alpha__helper(5)",
                "beta__helper(5)",
                "return beta__helper(x)",
                "from extmod import extfn"
              ),
              _no("import alpha", "from beta import")
            );
            const auto js_chk = xar_st_m_chk(
              js_out,
              _has(
                "@returns {Box<Option<bigint>>}",
                "@ensures (pointX(result) > 0n)",
                "@ensures (!(result === null))",
                "function alpha__helper(",
                "function beta__helper(",
                "class Alpha__Tag",
                "class Beta__Tag",
                "alpha__helper(5n)",
                "beta__helper(5n)",
                "// import extmod (extfn)"
              ),
              _no("// import alpha", "// import beta")
            );
            const auto ts_rs_cmp_chk = al_and(
              xar_has_all(
                ts_out,
                "Box<Option<bigint>>",
                "@ensures (pointX(result) > 0n)",
                "import al = alpha;"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    rs_out,
                    "Box<Option<i64>>",
                    "pub mod foo_bar",
                    "pub mod foo_bar_2",
                    "use crate::alpha as al;",
                    "debug_assert!((point_x(result) > 0));"
                  ),
                  [&]() -> AlVal {
                    return xar_has_all(
                      cmp_ast,
                      "-> (box (option i64))",
                      "-> (point (> (point-x result) 0))",
                      "-> (list (not (null result)))"
                    );
                  }
                );
              }
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      py_chk,
                      [&]() -> AlVal {
                        return al_and(js_chk, [&]() -> AlVal { return ts_rs_cmp_chk; });
                      }
                    );
                  }
                );
              }
            );
            return xar_st_report(
              "mod-scope-and-refinements",
              ok,
              al_if(al_truthy(ok), [&]() { return "inline module scoping (py/js) & generic-arity refinements ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "trc"(ts_rs_cmp_chk)), " py_err=", py_err, " js_err=", js_err); })
            );
          }()
        );
      }()
    )
  );
}

/// Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
/// Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
/// match patterns, and non-literal symbol tokens.
[[nodiscard]] AlVal xar_st_float_src() {
  return al_cat("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n", "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n", "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n", "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n", "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n");
}

/// f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
/// literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_float_literals(auto td) {
  return xar_with_parsed(
    "float-literals",
    forms,
    xar_st_float_src(),
    xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust")),
      [&]() -> AlVal {
        const auto lits_ok = xar_st_float_check(td, py, js, ts, rs);
        const auto builtins_ok = xar_st_fpx_check(td);
        return al_and(lits_ok, [&]() -> AlVal { return builtins_ok; });
      }()
    )
  );
}

/// Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
/// literal rendering and non-literal symbol preservation.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_float_check(auto td, auto py, auto js, auto ts, auto rs) {
  const auto pyp = xar_path_join(td, "fl.py");
  const auto jsp = xar_path_join(td, "fl.js");
  (void)(al_write_file(pyp, py));
  (void)(al_write_file(jsp, js));
  const auto [py_ok, py_err] = xar_validate_py(pyp);
  const auto [js_ok, js_err] = xar_validate_js(jsp);
  const auto pyb = xar_which_cached("python3", td);
  const auto nodeb = xar_which_cached("node", td);
  const auto [py_run, py_det] = xar_exec_expect(
    "python3",
    pyb,
    al_list(pyb, "-"),
    al_cat(py, "\nprint(plain())\n"),
    "[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]",
    "float-literals python execution",
    pyp
  );
  const auto [js_run, js_det] = xar_exec_expect(
    "node",
    nodeb,
    al_list(nodeb, "-"),
    al_cat(js, "\nconsole.log(plain().join(\",\"));\n"),
    "1.5,1e+22,5e-324,0.1,100000,0.25",
    "float-literals node execution",
    jsp
  );
  const auto txt_ok = al_and(
    xar_has_all(
      py,
      "(3.14159 * (r * r))",
      "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
      "al_equal(__xar_m, 1.5)",
      "sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")"
    ),
    [&]() -> AlVal {
      return al_and(
        xar_has_all(
          js,
          "(3.14159 * (r * r))",
          "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
          "(__xar_m === 1.5)"
        ),
        [&]() -> AlVal {
          return al_and(
            xar_has_all(ts, "(3.14159 * (r * r))", "-0.0"),
            [&]() -> AlVal {
              return xar_has_all(
                rs,
                "(3.14159 * (r * r))",
                "vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                "1.5 =>"
              );
            }
          );
        }
      );
    }
  );
  const auto run_ok = al_and(py_run, [&]() -> AlVal { return js_run; });
  const auto ok = al_and(
    py_ok,
    [&]() -> AlVal {
      return al_and(js_ok, [&]() -> AlVal { return al_and(txt_ok, [&]() -> AlVal { return run_ok; }); });
    }
  );
  (void)(xar_safe_unlink(pyp));
  (void)(xar_safe_unlink(jsp));
  return xar_st_report(
    "float-literals",
    ok,
    al_if(al_truthy(ok), [&]() { return al_cat("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat("txt=", xar_st_m_tf(txt_ok), " run=", xar_st_m_tf(run_ok), " py_err=", py_err, " js_err=", js_err, " py=", py_det, " js=", js_det, "\n", py); })
  );
}

/// Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_fpx_check(auto td) {
  return xar_with_parsed(
    "float-builtins",
    forms,
    al_cat("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n", "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n", "(def rfl ((x f64)) -> f64 (f64-floor x))\n", "(def rcl ((x f64)) -> f64 (f64-ceil x))\n", "(def rtr ((x f64)) -> f64 (f64-trunc x))\n", "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n", "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n", "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
    xar_st_m_render(
      forms,
      py("py")(ts("ts"), js("js"), rs("rust"), cpp("cpp"), go("go"), sw("swift"), kt("kotlin"), erl("erl")),
      [&]() -> AlVal {
        const auto txt_ok = al_and(
          xar_has_all(
            py,
            "from math import fma",
            "return al_round_f32(s)",
            "struct.pack('>e', x)",
            "def al_f64_floor(x):",
            "def al_f64_ceil(x):",
            "def al_f64_trunc(x):"
          ),
          [&]() -> AlVal {
            return al_and(
              xar_has_all(
                ts,
                "function al_soft_fma(a: number",
                "Math.fround",
                "h: bigint",
                "return 0x7e00n",
                "Math.floor(x)",
                "Math.ceil(x)",
                "Math.trunc(x)"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    rs,
                    "f64::mul_add",
                    "f32::mul_add",
                    "f64::from_bits",
                    "(x as f32).to_bits()",
                    "f64::floor(x)",
                    "f64::ceil(x)",
                    "f64::trunc(x)"
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xar_has_all(
                        cpp,
                        "#include <bit>",
                        "#include <cmath>",
                        "std::fma(static_cast<float>(a)",
                        "std::floor(x)",
                        "std::ceil(x)",
                        "std::trunc(x)"
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          xar_has_all(
                            go,
                            "import alMath \"math\"",
                            "alMath.FMA",
                            "alMath.Nextafter",
                            "alMath.Float32bits",
                            "alF16Narrow(alNegZero())",
                            "alMath.Floor(x)",
                            "alMath.Ceil(x)",
                            "alMath.Trunc(x)"
                          ),
                          [&]() -> AlVal {
                            return al_and(
                              xar_has_all(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)"),
                              [&]() -> AlVal {
                                return al_and(
                                  xar_has_all(
                                    kt,
                                    "kotlin.math.floor(x)",
                                    "kotlin.math.ceil(x)",
                                    "kotlin.math.truncate(x)"
                                  ),
                                  [&]() -> AlVal {
                                    return xar_has_all(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)");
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
        const auto nodeb = xar_which_cached("node", td);
        const auto pyb = xar_which_cached("python3", td);
        const auto [js_ok, js_det] = xar_exec_expect(
          "node",
          nodeb,
          al_list(nodeb, "-"),
          al_cat(js, "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n", "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n", "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n", "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"),
          "true",
          "float-builtins node execution",
          xar_path_join(td, "fpx.js")
        );
        const auto [py_ok, py_det] = xar_exec_expect(
          "python3",
          pyb,
          al_list(pyb, "-"),
          al_cat(py, "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n", "assert math.copysign(1, widen_half(0x18000)) == -1\n", "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n", "print('ok')\n"),
          "ok",
          "float-builtins python execution",
          xar_path_join(td, "fpx.py")
        );
        const auto py_fma = [&]() -> AlVal {
          if (al_equal(pyb, "")) {
            return "";
          } else {
            const auto probe = al_sys_exec(al_list(pyb, "-c", "from math import fma"), "");
            if (al_head(probe) == int64_t{0}) {
              return pyb;
            } else {
              return "";
            }
          }
        }();
        const auto dfma_ok = xar_exec_expect_ok(
          "Python 3.13+ with math.fma",
          py_fma,
          al_list(py_fma, "-"),
          al_cat(py, "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"),
          "ok",
          "float-builtins Python f64-fma execution",
          xar_path_join(td, "fpx-f64.py")
        );
        return xar_st_report(
          "float-builtins",
          al_and(
            txt_ok,
            [&]() -> AlVal {
              return al_and(js_ok, [&]() -> AlVal { return al_and(py_ok, [&]() -> AlVal { return dfma_ok; }); });
            }
          ),
          al_cat("mappings=", xar_st_m_tf(txt_ok), "; Python=", py_det, "; Node=", js_det)
        );
      }()
    )
  );
}

/// JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
/// and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_js_ints(auto td) {
  const auto src = al_cat("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n", "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)", " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)", " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)", " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))", " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")", " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n", "(def bad () (+ 1 1.5))\n", "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("js-integers", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      js("js")(ts("ts")),
      [&]() -> AlVal {
        const auto nodeb = xar_which_cached("node", td);
        const auto want = "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30";
        const auto [js_run, js_det] = xar_exec_expect(
          "node",
          nodeb,
          al_list(nodeb, "-"),
          al_cat(js, "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n", "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"),
          want,
          "js-integers execution",
          al_cat(td, "/x")
        );
        const auto ok = al_and(
          js_run,
          [&]() -> AlVal {
            return al_and(
              xar_has_all(js, "9007199254740993n", "integer model: every Alien integer is a BigInt"),
              [&]() -> AlVal {
                return xar_str_contains_p(ts, "bigint");
              }
            );
          }
        );
        return xar_st_report(
          "js-integers",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws", xar_live_skip_note(js_det, "")); }, [&]() { return al_cat("js=", js_det); })
        );
      }()
    );
  }
}

/// Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
/// confirming a `nil` `case` key never matches.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_bytes_case(auto td) {
  const auto src = al_cat("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n", "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n", "(def cm (x) (case x (nil 0) (else 3)))\n");
  return xar_with_parsed(
    "bytes-and-nil-case",
    forms,
    src,
    xar_st_m_render(
      forms,
      py("py")(js("js"), rs("rust")),
      [&]() -> AlVal {
        const auto pyb = xar_which_cached("python3", td);
        const auto nodeb = xar_which_cached("node", td);
        const auto [py_run, py_det] = xar_exec_expect(
          "python3",
          pyb,
          al_list(pyb, "-"),
          al_cat(py, "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"),
          "[6, 195, 195, 3] 9 3 1 1 9",
          "bytes-and-nil-case python execution",
          al_cat(td, "/x")
        );
        const auto [js_run, js_det] = xar_exec_expect(
          "node",
          nodeb,
          al_list(nodeb, "-"),
          al_cat(js, "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"),
          "6,195,195,3 9 3 1 1 9",
          "bytes-and-nil-case javascript execution",
          al_cat(td, "/x")
        );
        const auto ok = al_and(
          py_run,
          [&]() -> AlVal {
            return al_and(
              js_run,
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xar_str_contains_p(py, "case None")))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xar_str_contains_p(js, "case null")))),
                      [&]() -> AlVal {
                        return xar_st_m_chk(rs, _has("approximate: byte-string sub"), _no("None =>"));
                      }
                    );
                  }
                );
              }
            );
          }
        );
        return xar_st_report(
          "bytes-and-nil-case",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat("py=", py_det, " js=", js_det); })
        );
      }()
    )
  );
}

/// Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
/// defs and deduplicate across all 4 targets.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_shadowing(auto td) {
  const auto src = al_cat("(def g () 10)\n", "(def- h () 5)\n", "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n", "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n", "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n", "(def f3 (g) (+ g 1))\n", "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n", "(module ShMod\n", "  (export mg mf)\n", "  (def mg () 10)\n", "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n", "(import ShMod)\n", "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n");
  return xar_with_parsed(
    "shadowing-dedup",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")),
      xar_with_py_js_check(
        td,
        "shad",
        py_out,
        js_out,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto py_chk = xar_st_m_chk(
            py_out,
            _has(
              "g_2 = 20",
              "y = (g() + 1)",
              "return (g_2 + y)",
              "h_2 = 20",
              "x_2 = 20",
              "def f3(g):",
              "def mf_imp():",
              "mg_2 = 20"
            ),
            _no("par_let(x(")
          );
          const auto js_chk = xar_st_m_chk(
            js_out,
            _has(
              "const g_2 = 20n;",
              "const y = (g() + 1n);",
              "return (g_2 + y);",
              "const h_2 = 20n;",
              "const x_2 = 20n;",
              "function f3(g)",
              "const mg_2 = 20n;"
            ),
            _no("parLet(x(")
          );
          const auto ts_chk = xar_st_m_chk(
            ts_out,
            _has(
              "const g_2 = 20n;",
              "const y = (g() + 1n);",
              "const h_2 = 20n;",
              "const x_2 = 20n;",
              "function f3(g: unknown)",
              "const mg_2 = 20n;"
            ),
            _no("parLet(x(", "const mg = 20n;")
          );
          const auto rs_chk = xar_st_m_chk(
            rs_out,
            _has(
              "let g_2 = 20;",
              "let y = (g() + 1);",
              "(g_2 + y)",
              "let h_2 = 20;",
              "let x_2 = 20;",
              "let y = (x + 1);",
              "pub fn f3(g: Val)",
              "let mg_2 = 20;"
            ),
            _no("par_let(x(", "let mg = 20;")
          );
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    py_chk,
                    [&]() -> AlVal {
                      return al_and(js_chk, [&]() -> AlVal { return al_and(ts_chk, [&]() -> AlVal { return rs_chk; }); });
                    }
                  );
                }
              );
            }
          );
          return xar_st_report(
            "shadowing-dedup",
            ok,
            al_if(al_truthy(ok), [&]() { return "top-level/module def shadowing & Rust let dedup ok"; }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err); })
          );
        }()
      )
    )
  );
}

/// Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
/// in JS/Rust, compact preservation, and bad-step rejection.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_thread_last(auto td) {
  const auto src = al_cat("(def inc (x) (+ x 1))\n", "(def g (a b) (+ a b))\n", "(def h (a b) (- a b))\n", "(def demo () (->> 5 inc (- 20) inc))\n", "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n", "(print (demo))\n", "(print (ord))\n");
  return xar_with_parsed(
    "thread-last-render",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), rs_out("rust")),
      [&]() -> AlVal {
        const auto cmp_out = xar_compact_src_rewrite(src, forms);
        const auto py_p = xar_path_join(td, "th.py");
        [[maybe_unused]] const auto _w = al_write_file(py_p, py_out);
        const auto pyb = xar_which_cached("python3", td);
        const auto [py_ok, py_det] = xar_exec_expect(
          "python3",
          pyb,
          al_list(pyb, py_p),
          "",
          "15\n1\n2\n3\n85",
          "thread-last-render python execution",
          al_cat(td, "/x")
        );
        [[maybe_unused]] const auto _u = xar_safe_unlink(py_p);
        const auto js_chk = xar_has_all(js_out, "__th_1", "inc(");
        const auto rs_chk = xar_has_all(rs_out, "__th_1", "inc(");
        const auto cmp_chk = xar_str_contains_p(cmp_out, "(->> 5 inc (- 20) inc)");
        const auto bad_chk = ((!al_truthy(xar_thread_step_ok_p(int64_t{42}))) &&
          (!al_truthy(xar_thread_step_ok_p(true))) &&
          (!(al_truthy(xar_thread_step_ok_p(sexp(true, int64_t{1}))))) &&
          (!(al_truthy(xar_thread_step_ok_p(sexp(nullptr, int64_t{2}))))) &&
          (!(al_truthy(xar_thread_step_ok_p(sexp(int64_t{42}, int64_t{2}))))) &&
          (!(al_truthy(xar_thread_step_ok_p(sexp(al_sym("let"), sexp(sexp(al_sym("x"), int64_t{1})), al_sym("x")))))));
        const auto ok = al_and(
          py_ok,
          [&]() -> AlVal {
            return al_and(
              js_chk,
              [&]() -> AlVal {
                return al_and(
                  rs_chk,
                  [&]() -> AlVal {
                    return al_and(cmp_chk, [&]() -> AlVal { return bad_chk; });
                  }
                );
              }
            );
          }
        );
        return xar_st_report(
          "thread-last-render",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("py=15,1,2,3,85 js/rs/compact/bad-step ok", xar_live_skip_note(py_det, "")); }, [&]() { return al_cat("py=", py_det, xar_st_m_flags("js"(js_chk), "rs"(rs_chk), "cmp"(cmp_chk), "bad"(bad_chk))); })
        );
      }()
    )
  );
}

/// ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
/// renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
/// with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
/// Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
/// comments, and malformed inputs) for reader-parity testing.
[[nodiscard]] AlVal xar_rc_snippets() {
  return al_list(
    "(def f (x) (+ x 1) '|;| (+ x 1000))",
    "(def zz () '|nil)|) (def y () 1)",
    "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
    "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
    "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
    "(a",
    "\"abc",
    "(a |b)",
    ")",
    "#(a . b)",
    "'",
    "(a '(",
    "|"
  );
}

/// Check that two parsed ASTs are structurally equal and format identically via `format-program`.
[[nodiscard]] AlVal xar_rc_same(auto a, auto b) {
  return (al_equal(a, b) && al_equal(format_program(a), format_program(b)));
}

/// Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
/// yields the exact adapted AST.
// effects: !try
[[nodiscard]] AlVal xar_rc_check(auto txt) {
  const auto b = al_try([=]() -> AlVal {
    return al_parse_lisp(txt);
  });
  const auto m = xar_parse_lisp(txt);
  if (al_eq(al_at_c<0>(b), al_sym("ok"))) {
    if (al_is_null(al_head(m))) {
      return "tool rejects input the compiler accepts";
    } else if (al_truthy(xar_rc_same(xar_vl(al_at_c<1>(b)), al_tail(m)))) {
      return nullptr;
    } else {
      return "AST differs from the compiler's reader";
    }
  } else if (al_truthy(al_head(m))) {
    return "tool accepts input the compiler rejects";
  } else {
    return nullptr;
  }
}

/// Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
/// mismatch or nil.
// effects: !try
[[nodiscard]] AlVal xar_rc_check_all(auto items, auto i) {
  if (al_is_null(items)) {
    return nullptr;
  } else {
    const auto e = xar_rc_check(al_head(items));
    if (al_is_null(e)) {
      return xar_rc_check_all(al_tail(items), al_fx_add(i, int64_t{1}));
    } else {
      return al_cat("snippet ", al_str(i), ": ", e);
    }
  }
}

/// Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory.
// effects: !fs-ro
[[nodiscard]] AlVal xar_rc_corpus_path() {
  if (!al_is_null(al_sys_stat("tests/reader_corpus.aln"))) {
    return "tests/reader_corpus.aln";
  } else if (!al_is_null(al_sys_stat("../tests/reader_corpus.aln"))) {
    return "../tests/reader_corpus.aln";
  } else {
    return nullptr;
  }
}

/// names defined by "def NAME(" lines of a python rendering
[[nodiscard]] XarStrlist xar_rc_py_def_names(std::string py, int64_t i, int64_t n, XarStrlist acc) {
  const auto p = al_string_find(py, "\ndef ", i);
  if (p < int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto q = al_string_find(py, "(", al_fx_add(p, int64_t{5}));
    if (q < int64_t{0}) {
      return al_reverse(acc);
    } else {
      return xar_rc_py_def_names(py, q, n, al_cons(al_sub(py, al_fx_add(p, int64_t{5}), q), acc));
    }
  }
}

/// Return true when all rendered Python `def` names in a list are pairwise distinct.
[[nodiscard]] bool xar_rc_distinct_p(XarStrlist names, XarStrset seen) {
  if (al_is_null(names)) {
    return true;
  } else if (al_has(seen, al_head(names))) {
    return false;
  } else {
    return xar_rc_distinct_p(al_tail(names), al_put(seen, al_head(names), true));
  }
}

/// Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
/// `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_reader_parity(auto td) {
  const auto e1 = xar_rc_check_all(xar_rc_snippets(), int64_t{0});
  const auto cp = xar_rc_corpus_path();
  const auto src = al_if(al_is_null(cp), [&]() { return nullptr; }, [&]() { return al_read_file(cp); });
  const auto e2 = al_if(al_is_null(src), [&]() { return nullptr; }, [&]() { return xar_rc_check(src); });
  const auto pres = al_if(al_is_null(src), [&]() { return al_cons(true, nullptr); }, [&]() { return xar_parse_lisp(src); });
  const auto forms = al_tail(pres);
  const auto clash_src = "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n";
  const auto cres = xar_parse_lisp(clash_src);
  if (al_is_null(cp)) {
    (void)(xar_skip("tests/reader_corpus.aln", "reader-corpus", al_cat(td, "/x")));
  } else {
    (void)(al_print(al_cat((al_is_null(e2) ? "[PASS] " : "[FAIL] "), "reader-corpus ", cp, al_if(al_is_null(e2), [&]() { return ""; }, [&]() { return al_cat(": ", e2); }))));
  }
  const auto ok1 = al_is_null(e1);
  const auto ok2 = al_is_null(e2);
  (void)(al_print(al_cat((al_truthy(ok1) ? "[PASS] " : "[FAIL] "), "reader-snippets", al_if(al_truthy(ok1), [&]() { return ""; }, [&]() { return al_cat(": ", e1); }))));
  const auto cpy = xar_st_m_r(al_tail(cres), "py", nullptr);
  const auto names = xar_rc_py_def_names(al_cat("\n", cpy), int64_t{0}, al_len(cpy), nullptr);
  const auto ok3 = ((al_len(names) == int64_t{5}) && xar_rc_distinct_p(names, AlMap{}));
  (void)(al_print(al_cat((al_truthy(ok3) ? "[PASS] " : "[FAIL] "), "mangled-names-distinct (|a b| a_b |a-b| |a;b|): ", al_format_sexp(names))));
  if (al_is_null(src)) {
    return al_and(ok1, [&]() -> AlVal { return ok3; });
  } else {
    return xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust")),
      [&]() -> AlVal {
        const auto cmp = xar_compact_src_rewrite(src, forms);
        const auto cmp_ast = xar_parse_lisp(cmp);
        const auto ok4 = al_and(al_head(cmp_ast), [&]() -> AlVal { return xar_rc_same(al_tail(cmp_ast), forms); });
        const auto pyp = xar_path_join(td, "rc.py");
        const auto jsp = xar_path_join(td, "rc.js");
        (void)(al_write_file(pyp, py));
        (void)(al_write_file(jsp, js));
        const auto [py_ok, py_err] = xar_validate_py(pyp);
        const auto [js_ok, js_err] = xar_validate_js(jsp);
        const auto all = al_and(
          ok1,
          [&]() -> AlVal {
            return al_and(
              ok2,
              [&]() -> AlVal {
                return al_and(
                  ok3,
                  [&]() -> AlVal {
                    return al_and(
                      ok4,
                      [&]() -> AlVal {
                        return al_and(
                          py_ok,
                          [&]() -> AlVal {
                            return al_and(
                              js_ok,
                              [&]() -> AlVal {
                                return al_and(
                                  xar_has_all(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xar_str_contains_p(js, "(x + 1000n)"),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xar_str_contains_p(rs, "(x + 1000)"),
                                          [&]() -> AlVal {
                                            return xar_str_contains_p(ts, "(x + 1000n)");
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
        (void)(xar_safe_unlink(pyp));
        (void)(xar_safe_unlink(jsp));
        return xar_st_report(
          "reader-render-corpus",
          all,
          al_if(al_truthy(all), [&]() { return "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept"; }, [&]() { return al_cat("compact=", xar_st_m_tf(ok4), " py_err=", py_err, " js_err=", js_err, "\n", py); })
        );
      }()
    );
  }
}

/// Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
/// Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
// effects: !io
[[nodiscard]] AlVal xar_st_render_py(std::string src) {
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return al_cons(nullptr, al_tail(pres));
  } else {
    return xar_st_m_render(
      al_tail(pres),
      py("py")(js("js"), rs("rust")),
      al_cons(true, al_list(py, js, rs))
    );
  }
}

/// Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
/// compare stdout against expected output.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_run_py(auto td, auto label, auto py, auto tail, auto want) {
  const auto pyb = xar_which_cached("python3", td);
  if (al_equal(pyb, "")) {
    (void)(xar_skip("python3", label, al_cat(td, "/x")));
    return true;
  } else {
    const auto r = al_sys_exec(al_list(pyb, "-"), al_cat(py, "\n", tail, "\n"));
    return ((al_head(r) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(r))), want));
  }
}

/// Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
/// literals, and non-UTF-8 byte escaping across Py/JS/Rust.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_fix3(auto td) {
  const auto r1 = xar_st_render_py(al_cat("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n", "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n"));
  const auto r2 = xar_st_render_py(al_cat("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n", "(def q () 'a)\n", "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n"));
  const auto r3 = xar_st_render_py("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n");
  const auto r4 = xar_st_render_py(al_cat("(def main () (len \"a", al_bytes_byte(int64_t{255}), "b", al_bytes_byte(int64_t{128}), "\"))\n(def u () \"caf", al_bytes_byte(int64_t{195}), al_bytes_byte(int64_t{169}), "\")\n"));
  const auto ok1 = al_and(
    al_head(r1),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xar_str_contains_p(al_head(al_tail(r1)), "a.b")))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xar_str_contains_p(al_head(al_tail(r1)), "c.d")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xar_str_contains_p(al_nth(int64_t{2}, r1), "a.b")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xar_str_contains_p(al_nth(int64_t{3}, r1), "a::b")))),
                    [&]() -> AlVal {
                      return xar_st_run_py(
                        td,
                        "slash-binders python execution",
                        al_head(al_tail(r1)),
                        "print(main())",
                        "[6, 3, 100]"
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
  const auto ok2 = al_and(
    al_head(r2),
    [&]() -> AlVal {
      return al_and(
        xar_str_contains_p(al_head(al_tail(r2)), "sym_2(1)"),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xar_str_contains_p(al_head(al_tail(r2)), "string_to_symbol")))),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(al_head(al_tail(r2)), "return sym(\"a\")"),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(al_nth(int64_t{2}, r2), "len_2(2n)"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(al_nth(int64_t{3}, r2), "len_2(2)"),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xar_str_contains_p(al_head(al_tail(r2)), "al_len")))),
                            [&]() -> AlVal {
                              return xar_st_run_py(
                                td,
                                "shadowed-builtins python execution",
                                al_head(al_tail(r2)),
                                "sym = lambda s: s\nprint(main())",
                                "73"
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
  const auto ok3 = al_and(
    al_head(r3),
    [&]() -> AlVal {
      return al_and(
        xar_str_contains_p(al_head(al_tail(r3)), "float('inf')"),
        [&]() -> AlVal {
          return al_and(
            xar_str_contains_p(al_nth(int64_t{2}, r3), "Infinity"),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(al_nth(int64_t{3}, r3), "f64::INFINITY"),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(al_nth(int64_t{3}, r3), "f64::NEG_INFINITY"),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xar_str_contains_p(al_head(al_tail(r3)), "case inf:")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xar_str_contains_p(al_nth(int64_t{3}, r3), "inf =>")))),
                            [&]() -> AlVal {
                              return xar_st_run_py(
                                td,
                                "inf-literals python execution",
                                al_head(al_tail(r3)),
                                "print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])",
                                "[inf, -inf, [inf, 2.5]] [1, -1, 0]"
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
  const auto ok4 = al_and(
    al_head(r4),
    [&]() -> AlVal {
      return al_and(
        xar_str_contains_p(al_head(al_tail(r4)), "\\udcff"),
        [&]() -> AlVal {
          return al_and(
            xar_str_contains_p(al_head(al_tail(r4)), "\\udc80"),
            [&]() -> AlVal {
              return al_and(
                xar_str_contains_p(
                  al_head(al_tail(r4)),
                  al_cat("caf", al_bytes_byte(int64_t{195}), al_bytes_byte(int64_t{169}))
                ),
                [&]() -> AlVal {
                  return al_and(
                    xar_str_contains_p(al_nth(int64_t{2}, r4), "\\udcff"),
                    [&]() -> AlVal {
                      return al_and(
                        xar_str_contains_p(al_nth(int64_t{3}, r4), "\\u{FFFD}"),
                        [&]() -> AlVal {
                          return xar_st_run_py(
                            td,
                            "non-utf8-bytes python execution",
                            al_head(al_tail(r4)),
                            "print(main())",
                            "4"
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
  const auto ok = al_and(
    ok1,
    [&]() -> AlVal {
      return al_and(ok2, [&]() -> AlVal { return al_and(ok3, [&]() -> AlVal { return ok4; }); });
    }
  );
  return xar_st_report(
    "fix3-slash-shadow-inf-bytes",
    ok,
    al_if(al_truthy(ok), [&]() { return "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes"; }, [&]() { return al_cat("slash=", xar_st_m_tf(ok1), xar_st_m_flags("shadow"(ok2), "inf"(ok3), "bytes"(ok4))); })
  );
}

/// Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
/// The rendered code is executed under python3 / node and compared with what Alien itself returns.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_sym_case(auto td) {
  const auto src = al_cat("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n", "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n", "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n", "(def cs (x) (case x (a 1) (b 2) (else 3)))\n", "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n", "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n", "(def ints () (list (int \"", al_bytes_byte(int64_t{11}), "12\") (int \"", al_bytes_byte(int64_t{12}), "12\") (int \"", al_bytes_byte(int64_t{0}), "12\") ", "(int \"12", al_bytes_byte(int64_t{0}), "5\") (int \" ", al_bytes_byte(int64_t{11}), "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n");
  const auto want = "all,all,all,one,dflt,2,3,1,2,4,3,1,1";
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("symbol-case-keys", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust")),
      [&]() -> AlVal {
        const auto pyb = xar_which_cached("python3", td);
        const auto nodeb = xar_which_cached("node", td);
        const auto [py_run, py_det] = xar_exec_expect(
          "python3",
          pyb,
          al_list(pyb, "-"),
          al_cat(py, "\nprint(\",\".join(map(str, main())))\n"),
          want,
          "symbol-case-keys python execution",
          al_cat(td, "/x")
        );
        const auto [js_run, js_det] = xar_exec_expect(
          "node",
          nodeb,
          al_list(nodeb, "-"),
          al_cat(js, "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"),
          al_cat(want, " 0,0,0,12,0,-7,5,0"),
          "symbol-case-keys javascript execution",
          al_cat(td, "/x")
        );
        const auto ok = al_and(
          py_run,
          [&]() -> AlVal {
            return al_and(
              js_run,
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):"),
                  [&]() -> AlVal {
                    return xar_st_m_chk(rs, _has("== sym(\"a\")"), _no("const sym"));
                  }
                );
              }
            );
          }
        );
        return xar_st_report(
          "symbol-case-keys",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat("py=", py_det, " js=", js_det); })
        );
      }()
    );
  }
}

/// Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_docblocks(auto td) {
  const auto src = al_cat(";;; FILE-HEADER-MUST-NOT-ATTACH\n", ";;; Second file header line\n", "\n", ";;; ========\n", ";; --------\n", ";; Core math module.\r\n", "(module doc.math\n", "  (export Box make-box Val ok-p add-safe)\n", "  ;; Tagged value ADT.\n", "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n", "  (struct Box (x i64))\n", "\n", "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n", "  ;;\n", "  ;;   - preserves extra leading space\n", "  (def add-safe ((x i64) (y i64)) -> i64\n", "    (+ x y)))\n", "\n", "(import doc.math :as dm)\n", "\n", ";; Private helper after elided inline import.\n", "(def- helper-double ((n i64)) -> i64\n", "  (dm/add-safe n n))\n", "\n", ";;; ========\n", ";;; SECTION-BANNER-MUST-NOT-ATTACH\n", ";;; ========\n", "(def no-doc-after-divider ((n i64)) -> i64 n)\n", "\n", ";; Pipe-escaped function docblock.\n", "(def |pipe-fn| ((x i64)) -> i64 x)\n", "\n", ";; Macro docblock.\n", "(defmacro id-mac (x) x)\n");
  return xar_with_parsed(
    "docblocks",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust"), go_out("go"), erl_out("erl"), py_ann("py", true), js_ann("js", true), rs_ann("rust", true)),
      xar_with_py_js_check(
        td,
        "doc",
        py_out,
        js_out,
        py_ok,
        py_err,
        js_ok,
        js_err,
        xar_with_py_js_check(
          td,
          "docann",
          py_ann,
          js_ann,
          pya_ok,
          pya_err,
          jsa_ok,
          jsa_err,
          [&]() -> AlVal {
            const auto py_chk = al_and(
              xar_has_all(
                py_out,
                "# Core math module.\n# module doc.math",
                "# Tagged value ADT.\n",
                "# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
                "# Private helper after elided inline import.\n# local\ndef helper_double",
                "# Pipe-escaped function docblock.\n",
                "# Macro docblock.\n"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(py_ann, "# Alien: ", "# Private helper after elided inline import."),
                  [&]() -> AlVal {
                    return xar_st_m_has_none(
                      py_out,
                      "FILE-HEADER-MUST-NOT-ATTACH",
                      "SECTION-BANNER-MUST-NOT-ATTACH",
                      "TRAILING-MUST-NOT-ATTACH",
                      "========",
                      "--------",
                      "\r"
                    );
                  }
                );
              }
            );
            const auto js_chk = al_and(
              xar_has_all(
                js_out,
                "/** Core math module. */\n// module doc.math",
                "/** Tagged value ADT. */\n",
                "/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
                "/** Private helper after elided inline import. */\n// local\n",
                "/** Macro docblock. */\n"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(js_ann, "// Alien: ", "/** Private helper after elided inline import. */"),
                  [&]() -> AlVal {
                    return xar_st_m_has_none(
                      js_out,
                      "*/ alert(1)",
                      "FILE-HEADER-MUST-NOT-ATTACH",
                      "SECTION-BANNER-MUST-NOT-ATTACH",
                      "TRAILING-MUST-NOT-ATTACH",
                      "========"
                    );
                  }
                );
              }
            );
            const auto ts_chk = xar_st_m_chk(
              ts_out,
              _has(
                "/** Core math module. */\nexport namespace doc.math",
                "  /** Tagged value ADT. */\n",
                "  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
                "/** Private helper after elided inline import. */\n"
              ),
              _no(
                "*/ alert(1)",
                "FILE-HEADER-MUST-NOT-ATTACH",
                "SECTION-BANNER-MUST-NOT-ATTACH",
                "TRAILING-MUST-NOT-ATTACH"
              )
            );
            const auto rs_chk = al_and(
              xar_has_all(
                rs_out,
                "/// Core math module.\npub mod doc {",
                "        /// Tagged value ADT.\n",
                "        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
                "/// Private helper after elided inline import.\n// local\nfn helper_double",
                "/// Macro docblock.\n"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(rs_ann, "// Alien: ", "/// Private helper after elided inline import."),
                  [&]() -> AlVal {
                    return xar_st_m_has_none(
                      rs_out,
                      "FILE-HEADER-MUST-NOT-ATTACH",
                      "SECTION-BANNER-MUST-NOT-ATTACH",
                      "TRAILING-MUST-NOT-ATTACH",
                      "========"
                    );
                  }
                );
              }
            );
            const auto go_chk = xar_st_m_chk(
              go_out,
              _has(
                "// Core math module.\n// module doc.math",
                "// Pipe-escaped function docblock.\nfunc pipeFn",
                "// Private helper after elided inline import.\n// local\nfunc helperDouble"
              ),
              _no(
                "FILE-HEADER-MUST-NOT-ATTACH",
                "SECTION-BANNER-MUST-NOT-ATTACH",
                "TRAILING-MUST-NOT-ATTACH"
              )
            );
            const auto erl_chk = xar_st_m_chk(
              erl_out,
              _has(
                "%% Core math module.\n% module doc.math",
                "%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
                "%% Private helper after elided inline import.\n% local\n"
              ),
              _no(
                "FILE-HEADER-MUST-NOT-ATTACH",
                "SECTION-BANNER-MUST-NOT-ATTACH",
                "TRAILING-MUST-NOT-ATTACH"
              )
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      pya_ok,
                      [&]() -> AlVal {
                        return al_and(
                          jsa_ok,
                          [&]() -> AlVal {
                            return al_and(
                              py_chk,
                              [&]() -> AlVal {
                                return al_and(
                                  js_chk,
                                  [&]() -> AlVal {
                                    return al_and(
                                      ts_chk,
                                      [&]() -> AlVal {
                                        return al_and(
                                          rs_chk,
                                          [&]() -> AlVal {
                                            return al_and(go_chk, [&]() -> AlVal { return erl_chk; });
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
            return xar_st_report(
              "docblocks",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)";
                } else {
                  return al_cat(xar_st_m_okstrs(
                    "py_ok"(py_ok, py_err),
                    "js_ok"(js_ok, js_err),
                    "pya_ok"(pya_ok, pya_err),
                    "jsa_ok"(jsa_ok, jsa_err)
                  ), xar_st_m_flags(
                    "py_chk"(py_chk),
                    "js_chk"(js_chk),
                    "ts_chk"(ts_chk),
                    "rs_chk"(rs_chk),
                    "go_chk"(go_chk),
                    "erl_chk"(erl_chk)
                  ), " py_err=", py_err, " js_err=", js_err);
                }
              }()
            );
          }()
        )
      )
    )
  );
}

/// Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_go_check_one(auto td, auto stem, auto src_go) {
  return xar_st_m_with_val(
    td,
    (ok(err, al_cat(stem, ".go"), src_go, "go"))(),
    al_values(ok, err)
  );
}

/// Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_go(auto td) {
  const auto norm_ok = (al_equal(xar_norm_lang("go"), "go") &&
    al_equal(xar_norm_lang("golang"), "go") &&
    al_equal(xar_norm_lang("GoLang"), "go"));
  const auto rich_src = al_cat(";;; ============================================================================\n", ";;; Section 1: Should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Injective mangling + Go keywords + literals + actors.\n", "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n", "  (+ type func range select))\n", "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n", "  (let* ((big 1000000000000000000000000000000)\n", "         (inf 1e999)\n", "         (ninf -1e999)\n", "         (nan (f64/ (f64 0) (f64 0)))\n", "         (raw \"a\\nb\\t\\\"", al_bytes_byte(int64_t{255}), al_bytes_byte(int64_t{128}), "caf", al_bytes_byte(int64_t{195}), al_bytes_byte(int64_t{169}), "\")\n", "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n", "         (res (adt/unwrap-pos opt 0))\n", "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n", "         (rm (recv-match\n", "               ((or 'ping 'pong) 1)\n", "               ((:after 100) 0))))\n", "    (with-arena\n", "      (catch-return\n", "        (if (> res 0)\n", "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n", "          (foo-bar 1 2 3 4))))))\n", "(def punct-arg (|-|) (+ |-| 1))\n");
  const auto pres1 = xar_parse_lisp(xar_st_synthetic_src());
  const auto pres2 = xar_parse_lisp(rich_src);
  if (al_is_null(al_head(pres1)) || al_is_null(al_head(pres2))) {
    return xar_st_report("go-renderer", nullptr, "failed to parse go self-test sources");
  } else {
    const auto go_syn = xar_st_m_r(al_tail(pres1), "go", true);
    return xar_st_m_render_src(
      rich_src,
      al_tail(pres2),
      go_rich("go")(go_rich_ann("go", true)),
      [&]() -> AlVal {
        const auto [ok1, err1] = xar_st_go_check_one(td, "go_syn", go_syn);
        const auto [ok2, err2] = xar_st_go_check_one(td, "go_rich", go_rich);
        const auto [ok3, err3] = xar_st_go_check_one(td, "go_rich_ann", go_rich_ann);
        const auto syn_chk = xar_has_all(
          go_syn,
          "// [Alien pure view (go)",
          "package alien",
          "// Alien: ",
          "type Pt struct",
          "func makePt(",
          "switch ",
          "alSym(",
          "alWrap("
        );
        const auto rich_chk = xar_st_m_chk(
          go_rich,
          _has(
            "type AdtCore__Option[A any] interface",
            "type AdtCore__None[A any] struct{}",
            "type AdtCore__Some[A any] struct",
            "type AdtCore__Result[Ok any, Err any] interface",
            "\tVal Ok\n",
            "\tMsg Err\n",
            "type AdtCore__Box[A any] struct",
            "func adt_core__whenOk(c any, body ...any)",
            "func fooBar(",
            "func foo_bar(",
            "type_ int64",
            "func_ int64",
            "range_ int64",
            "select_ int64",
            "alBigInt(\"1000000000000000000000000000000\")",
            "alInf(1)",
            "alInf(-1)",
            "\\xff\\x80",
            "alAssert(",
            "// decreases: ",
            "// !caps: !actors",
            "alFuture(",
            "alRecvTimeout(",
            "alCatchReturn(",
            "alQuasiquote(",
            "_, ok := __xar_m.(AdtCore__None[int64])",
            "_, ok := __xar_m.(AdtCore__Some[int64])",
            "if r := recover(); r != nil"
          ),
          _no("alIsStruct", "func punctArg(_ ", "import \"")
        );
        const auto doc_chk = al_and(
          xar_st_m_chk(
            go_rich,
            _has(
              "// Core ADT module.\n// module adt.core\n",
              "// Generic option sum type.\ntype AdtCore__Option",
              "// Boxed value struct.\ntype AdtCore__Box",
              "// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
              "// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
              "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
            ),
            _no("Should NOT attach", "Detached comment")
          ),
          [&]() -> AlVal {
            return xar_has_all(
              go_rich_ann,
              "// Alien: ",
              "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
            );
          }
        );
        const auto ok = al_and(
          norm_ok,
          [&]() -> AlVal {
            return al_and(
              ok1,
              [&]() -> AlVal {
                return al_and(
                  ok2,
                  [&]() -> AlVal {
                    return al_and(
                      ok3,
                      [&]() -> AlVal {
                        return al_and(
                          syn_chk,
                          [&]() -> AlVal {
                            return al_and(rich_chk, [&]() -> AlVal { return doc_chk; });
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
        return xar_st_report(
          "go-renderer",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("gofmt=", xar_okstr(ok1, err1), "/", xar_okstr(ok2, err2), "/", xar_okstr(ok3, err3), ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok"); }, [&]() { return al_cat("norm=", xar_st_m_tf(norm_ok), " ok1=", xar_okstr(ok1, err1), " ok2=", xar_okstr(ok2, err2), " ok3=", xar_okstr(ok3, err3), xar_st_m_flags("syn"(syn_chk), "rich"(rich_chk), "doc"(doc_chk)), " e1=", err1, " e2=", err2, " e3=", err3); })
        );
      }()
    );
  }
}

/// Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_erl(auto td) {
  const auto src = al_cat(";;; ============================================================================\n", ";;; Section 1: Erlang self-test\n", ";;; ============================================================================\n", "\n", ";; Detached comment followed by blank line must NOT attach.\n", "\n", ";; Option ADT for testing tagged tuples.\n", "(data (Option a) (None) (Some (val a)))\n", ";; Point record.\n", "(defstruct pt x y)\n", ";; Helper with shadowed let* bindings.\n", "(def- helper-inc ((x i64))\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", ";; Actor demo with spawn, send, recv-match, and timeout.\n", "(def actor-demo ((opt (Option i64))) !actors\n", "  (let* ((me (self))\n", "         (_p (spawn helper-inc (list 5)))\n", "         (_s (send me (Some 42)))\n", "         (v (match opt\n", "              (None 0)\n", "              ((Some n) :when (> n 0) n)\n", "              ((Some _) 0)))\n", "         (r (recv-match\n", "              ((Some m) :when (> m 0) m)\n", "              ((:after 100) nil))))\n", "    (if (and r (> v 0))\n", "      (+ r v 1000000000000000000000000000000)\n", "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n", "(def foo-bar (x) x)\n", "(def foo_bar (x) (+ x 1))\n", "(def case (after) (if after 1 2))\n", "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n", "(def under-arg (__) (+ __ 1))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("erlang-renderer", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    const auto [out, df, st, ef, _lines] = xar_render_program_src(src, forms, "erl", nullptr);
    const auto out_ann = xar_st_m_rs(src, forms, "erl", true);
    const auto out_nodoc = xar_st_m_r(forms, "erl", nullptr);
    const auto ep = xar_path_join(td, "alien_mod.erl");
    (void)(al_write_file(ep, out));
    const auto [erlc_ok, erlc_err] = xar_validate_erl(ep, td);
    (void)(xar_safe_unlink(ep));
    (void)(xar_safe_unlink(xar_path_join(td, "alien_mod.beam")));
    const auto ok_hdr = xar_has_all(
      out,
      "% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
      "-module(alien_mod).",
      "-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1])."
    );
    const auto ok_no_priv = (!(al_truthy(xar_str_contains_p(out, "helper_inc/1"))));
    const auto ok_structs = xar_has_all(
      out,
      "-record(pt, {x, y}).",
      "%% -type option(A) :: {none} | {some, A}.",
      "make_pt(X, Y) -> #pt{x = X, y = Y}."
    );
    const auto ok_shadow = xar_has_all(out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))");
    const auto ok_actors = xar_has_all(
      out,
      "self()",
      "spawn(fun() -> helper_inc(5) end)",
      "(Me ! {some, 42})",
      "receive",
      "{some, M} when (M > 0) -> M",
      "after 100 ->"
    );
    const auto ok_exprs = xar_st_m_chk(
      out,
      _has(
        "case ",
        "true -> ",
        "false -> ",
        "1000000000000000000000000000000",
        "al_vec([1, 2])",
        "#{k => 1}",
        "al_wrap(",
        "al_truthy(",
        "case_(After) ->",
        "when ((X =/= nil) andalso (X =/= false)) -> 1",
        "when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
        "under_arg(_V) ->"
      ),
      _no("when al_truthy(", "when (al_truthy(", "under_arg(_)")
    );
    const auto ok_no_unused_helpers = (!(al_truthy(xar_str_contains_p(out, "al_div("))));
    const auto ok_docs = al_and(
      xar_st_m_chk(
        out,
        _has(
          "%% Option ADT for testing tagged tuples.\n%% -type option(A)",
          "%% Point record.\n-record(pt, {x, y}).",
          "%% Helper with shadowed let* bindings.\n% local\n",
          "%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors"
        ),
        _no("Detached comment", "Section 1: Erlang self-test")
      ),
      [&]() -> AlVal {
        return al_and(
          xar_has_all(out_ann, "% Alien: (def actor-demo", "%% Actor demo with spawn"),
          [&]() -> AlVal {
            return xar_st_m_chk(out_nodoc, _has("-module(alien_mod)."), _no("%% Actor demo with spawn"));
          }
        );
      }
    );
    const auto ok_counts = ((df == int64_t{7}) && (st == int64_t{2}) && (ef == int64_t{1}));
    const auto ok = al_and(
      erlc_ok,
      [&]() -> AlVal {
        return al_and(
          ok_hdr,
          [&]() -> AlVal {
            return al_and(
              ok_no_priv,
              [&]() -> AlVal {
                return al_and(
                  ok_structs,
                  [&]() -> AlVal {
                    return al_and(
                      ok_shadow,
                      [&]() -> AlVal {
                        return al_and(
                          ok_actors,
                          [&]() -> AlVal {
                            return al_and(
                              ok_exprs,
                              [&]() -> AlVal {
                                return al_and(
                                  ok_no_unused_helpers,
                                  [&]() -> AlVal {
                                    return al_and(ok_docs, [&]() -> AlVal { return ok_counts; });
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
    return xar_st_report(
      "erlang-renderer",
      ok,
      al_if(al_truthy(ok), [&]() { return al_cat("erlc=", xar_okstr(erlc_ok, erlc_err), " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok"); }, [&]() { return al_cat("erlc=", xar_okstr(erlc_ok, erlc_err), " err=", xar_trim(erlc_err), " hdr=", al_str(ok_hdr), " nopriv=", al_str(ok_no_priv), " structs=", al_str(ok_structs), " shadow=", al_str(ok_shadow), " actors=", al_str(ok_actors), " exprs=", al_str(ok_exprs), " unused=", al_str(ok_no_unused_helpers), " docs=", al_str(ok_docs), " counts=", al_str(ok_counts)); })
    );
  }
}

/// Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed.
[[nodiscard]] bool xar_st_compact_shadow_kept_p(std::string src) {
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return false;
  } else {
    const auto forms = al_tail(pres);
    const auto [cmp, _a, _b, _c, _d] = xar_render_compact(forms, "", nullptr);
    const auto cs = xar_st_m_rcmp_src(src, forms, nullptr);
    return (al_truthy(xar_str_contains_p(cmp, "(map-get-or m")) &&
      al_truthy(xar_str_contains_p(cs, "(map-get-or m")));
  }
}

/// Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
/// container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
/// compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_containers_and_helpers(auto td) {
  const auto src = al_cat("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n", "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n", "  (let* (((u (!vec i64)) v)\n", "         (a (map-get-or m \"a\" 99))\n", "         (b (get-or m \"nilk\" 99))\n", "         (c (map-get-or m \"missing\" 7))\n", "         (d (vec-get-or u -1 -1))\n", "         (e (vec-get-or u 9 -5))\n", "         (f (pvec-get-or p 0 -2))\n", "         (g (pvec-get-or p -9 -3))\n", "         (h (list-head-or xs 11))\n", "         (k (list-head-or nil 13)))\n", "    (list a b c d e f g h k)))\n", "(def parse-demo ((s str)) (try-parse-lisp s))\n", "(def run-demo ()\n", "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("containers-and-helpers", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out("go"), erl_out("erl")),
      [&]() -> AlVal {
        const auto [cmp, _a7, _b7, _c7, _d7] = xar_render_compact(forms, "", nullptr);
        return xar_st_m_with_val(
          td,
          (go_fmt_ok(go_fmt_err, "ct_helpers.go", go_out, "go"))(erlc_ok(erlc_err, "alien_mod.erl", erl_out, "erl")),
          [&]() -> AlVal {
            const auto pyb = xar_which_cached("python3", td);
            const auto nodeb = xar_which_cached("node", td);
            const auto py_want = "1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
            const auto js_want = "1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
            const auto py_drv = al_cat(py, "\ndef _chk(fn):\n", "    try:\n", "        fn()\n", "        return 'bad'\n", "    except TypeError:\n", "        return 'ok'\n", "print(\",\".join(map(str, run_demo()))", " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))", " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))", " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))", " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))", " + '|' + _chk(lambda: al_list_head_or('abc', -1))", " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n");
            const auto js_drv = al_cat(js, "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n", "console.log(runDemo().map(String).join(',')", " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))", " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))", " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))", " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))", " + '|' + _chk(() => al_list_head_or('abc', -1n))", " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n");
            const auto [py_run, py_det] = xar_exec_expect(
              "python3",
              pyb,
              al_list(pyb, "-"),
              py_drv,
              py_want,
              "containers-and-helpers python",
              al_cat(td, "/x")
            );
            const auto [js_run, js_det] = xar_exec_expect(
              "node",
              nodeb,
              al_list(nodeb, "-"),
              js_drv,
              js_want,
              "containers-and-helpers node",
              al_cat(td, "/x")
            );
            const auto py_ok = al_and(
              py_run,
              [&]() -> AlVal {
                return xar_has_all(
                  py,
                  "pv: list[int]",
                  "uv: list[str]",
                  "um: dict[str, int]",
                  "pr: tuple[str, int]",
                  "u: list[int] = v  # !unique",
                  "try_parse_lisp(s)"
                );
              }
            );
            const auto js_ok = al_and(js_run, [&]() -> AlVal { return xar_str_contains_p(js, "tryParseLisp(s)"); });
            const auto ts_ok = xar_has_all(
              ts,
              "pv: readonly bigint[]",
              "uv: readonly string[]",
              "um: ReadonlyMap<string, bigint>",
              "pr: [string, bigint]",
              "nested: readonly (readonly bigint[])[]",
              "const u: readonly bigint[] = v; // !unique",
              "al_map_get_or",
              "al_vec_get_or",
              "al_list_head_or"
            );
            const auto rs_ok = xar_has_all(
              rs,
              "pv: Vec<i64>",
              "uv: Vec<String>",
              "um: HashMap<String, i64>",
              "pr: (String, i64)",
              "let u: Vec<i64> = v; // !unique",
              "try_parse_lisp(s)"
            );
            const auto go_ok = al_and(
              go_fmt_ok,
              [&]() -> AlVal {
                return xar_has_all(
                  go_out,
                  "Pv []int64",
                  "Uv []string",
                  "Um map[string]int64",
                  "Nested [][]int64",
                  "alMapGetOr(",
                  "alVecGetOr(",
                  "alListHeadOr(",
                  "tryParseLisp(s)"
                );
              }
            );
            const auto erl_ok = al_and(
              erlc_ok,
              [&]() -> AlVal {
                return xar_has_all(
                  erl_out,
                  "list(integer())",
                  "#{string() => integer()}",
                  "al_map_get_or(",
                  "al_vec_get_or(",
                  "al_list_head_or(",
                  "al_try_parse_lisp(S)"
                );
              }
            );
            const auto cmp_re = xar_parse_lisp(cmp);
            const auto sh_ok = (xar_st_compact_shadow_kept_p("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n") &&
              xar_st_compact_shadow_kept_p("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n") &&
              xar_st_compact_shadow_kept_p("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n") &&
              xar_st_compact_shadow_kept_p("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n"));
            const auto cmp_ok = al_and(
              (!al_is_null(al_head(cmp_re))),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    cmp,
                    "(pvec i64)",
                    "(!vec i64)",
                    "(!map str i64)",
                    "(get-or m",
                    "(vec-get-or u",
                    "(pvec-get-or p",
                    "(list-head-or xs",
                    "(try-parse-lisp s)"
                  ),
                  [&]() -> AlVal {
                    return sh_ok;
                  }
                );
              }
            );
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      ts_ok,
                      [&]() -> AlVal {
                        return al_and(
                          rs_ok,
                          [&]() -> AlVal {
                            return al_and(go_ok, [&]() -> AlVal { return al_and(erl_ok, [&]() -> AlVal { return cmp_ok; }); });
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
            const auto ok_orig = xar_st_report(
              "containers-and-helpers",
              ok,
              al_if(al_truthy(ok), [&]() { return al_cat("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat("py=", al_str(py_ok), ":", py_det, " js=", al_str(js_ok), ":", js_det, " ts=", al_str(ts_ok), " rs=", al_str(rs_ok), " go=", al_str(go_ok), ":", go_fmt_err, " erl=", al_str(erl_ok), ":", erlc_err, " cmp=", al_str(cmp_ok), " sh=", al_str(sh_ok)); })
            );
            const auto ok_t15 = xar_t15_test_run(td);
            const auto ok_t18b = xar_t18b_test_run(td);
            const auto ok_t21a = xar_t21a_test_run(td);
            return al_and(
              ok_orig,
              [&]() -> AlVal {
                return al_and(
                  ok_t15,
                  [&]() -> AlVal {
                    return al_and(ok_t18b, [&]() -> AlVal { return ok_t21a; });
                  }
                );
              }
            );
          }()
        );
      }()
    );
  }
}

/// R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_r4_10_match(auto td) {
  const auto src = al_cat("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n", "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n", "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n", "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n", "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n", "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("r4-10-match-or-cons-rust", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts"), rs("rust")),
      xar_with_py_js_check(
        td,
        "r410",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto pyb = xar_which_cached("python3", td);
          const auto nodeb = xar_which_cached("node", td);
          const auto py_want = "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope";
          const auto js_want = "7,7,7,0,8,8";
          const auto [py_run, py_det] = xar_exec_expect(
            "python3",
            pyb,
            al_list(pyb, "-"),
            al_cat(py, "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), ", "fexpr(A(10, 3)), fexpr(B(3, 10)), ", "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"),
            py_want,
            "r4-10 python execution",
            al_cat(td, "/x")
          );
          const auto [js_run, js_det] = xar_exec_expect(
            "node",
            nodeb,
            al_list(nodeb, "-"),
            al_cat(js, "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), ", "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"),
            js_want,
            "r4-10 node execution",
            al_cat(td, "/x")
          );
          const auto rs_ok = xar_st_m_chk(
            rs,
            _has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"),
            _no("y_2", "x_2", "===", "null")
          );
          const auto ts_ok = xar_has_all(ts, "const x = __xar_m.x;", "const y = __xar_m.y;");
          const auto py_txt = xar_st_m_chk(py, _has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), _no("*["));
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(
                    py_run,
                    [&]() -> AlVal {
                      return al_and(
                        js_run,
                        [&]() -> AlVal {
                          return al_and(rs_ok, [&]() -> AlVal { return al_and(ts_ok, [&]() -> AlVal { return py_txt; }); });
                        }
                      );
                    }
                  );
                }
              );
            }
          );
          return xar_st_report(
            "r4-10-match-or-cons-rust",
            ok,
            al_if(al_truthy(ok), [&]() { return al_cat("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_run=", py_det, " js_run=", js_det, xar_st_m_flags("rs"(rs_ok), "ts"(ts_ok), "py_txt"(py_txt))); })
          );
        }()
      )
    );
  }
}

/// Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output.
// effects: !try
[[nodiscard]] AlVal xar_st_render_raises_p(auto forms, auto lang) {
  const auto r = al_try([=]() -> AlVal {
    const auto out = xar_st_m_r(forms, lang, nullptr);
    return out;
  });
  return (!(al_eq(al_at_c<0>(r), al_sym("ok"))));
}

/// Tests whether rendering fails closed for every language in a list.
// effects: !try
[[nodiscard]] AlVal xar_st_render_raises_all_p(auto forms, auto langs) {
  if (al_is_null(langs)) {
    return true;
  } else if (al_truthy(xar_st_render_raises_p(forms, al_head(langs)))) {
    return xar_st_render_raises_all_p(forms, al_tail(langs));
  } else {
    return nullptr;
  }
}

/// Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
/// compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xar_st_else_or_patterns(auto td) {
  const auto src = al_cat("(data Wrapper (WrapElse (item any)))\n", "(data Pair2 (P2 (a any) (b any)))\n", "(def f ()\n", "  (let ((else 1))\n", "    (list (match (WrapElse 99) ((WrapElse else) else))\n", "          (match (P2 3 4) ((P2 _ else) else))\n", "          (match 7 (else else))\n", "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n", "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n", "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n");
  const auto nogo_src = al_cat("(data Wrapper (WrapElse (item any)))\n", "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n");
  const auto asym_src = "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n";
  const auto pres = xar_parse_lisp(src);
  const auto gres = xar_parse_lisp(nogo_src);
  const auto ares = xar_parse_lisp(asym_src);
  if (al_is_null(al_head(pres)) || al_is_null(al_head(gres)) || al_is_null(al_head(ares))) {
    return xar_st_report("else-or-pattern-semantics", nullptr, "self-test source parse error");
  } else {
    const auto forms = al_tail(pres);
    const auto gforms = al_tail(gres);
    const auto aforms = al_tail(ares);
    return xar_st_m_render(
      forms,
      py("py")(js("js")),
      xar_st_m_render(
        gforms,
        rs("rust")(er("erl"), go("go")),
        xar_with_py_js_check(
          td,
          "elsepat",
          py,
          js,
          py_ok,
          py_err,
          js_ok,
          js_err,
          [&]() -> AlVal {
            const auto pyb = xar_which_cached("python3", td);
            const auto nodeb = xar_which_cached("node", td);
            const auto py_want = "[99, 4, 1, 5, 8] 0 3 0";
            const auto js_want = "99,4,1,5,8 0 3 0";
            const auto [py_run, py_det] = xar_exec_expect(
              "python3",
              pyb,
              al_list(pyb, "-"),
              al_cat(py, "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"),
              py_want,
              "else-pattern python execution",
              al_cat(td, "/x")
            );
            const auto [js_run, js_det] = xar_exec_expect(
              "node",
              nodeb,
              al_list(nodeb, "-"),
              al_cat(js, "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"),
              js_want,
              "else-pattern node execution",
              al_cat(td, "/x")
            );
            const auto rs_ok = (!(al_truthy(xar_str_contains_p(rs, "WrapElse(_)"))));
            const auto er_ok = (!(al_truthy(xar_str_contains_p(er, "{wrapelse, _} -> Else"))));
            const auto go_ok = xar_has_all(
              go,
              "if __xar_v, ok := __xar_m.(",
              "else__2 := __xar_v.Item",
              "return else__2"
            );
            const auto rej_asym = xar_st_render_raises_all_p(aforms, al_list("py", "js", "ts", "rust", "go", "erl"));
            const auto rej_guard = xar_st_render_raises_all_p(forms, al_list("rust", "erl"));
            const auto ok = al_and(
              py_ok,
              [&]() -> AlVal {
                return al_and(
                  js_ok,
                  [&]() -> AlVal {
                    return al_and(
                      py_run,
                      [&]() -> AlVal {
                        return al_and(
                          js_run,
                          [&]() -> AlVal {
                            return al_and(
                              rs_ok,
                              [&]() -> AlVal {
                                return al_and(
                                  er_ok,
                                  [&]() -> AlVal {
                                    return al_and(
                                      go_ok,
                                      [&]() -> AlVal {
                                        return al_and(rej_asym, [&]() -> AlVal { return rej_guard; });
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
            return xar_st_report(
              "else-or-pattern-semantics",
              ok,
              [&]() -> AlVal {
                if (al_truthy(ok)) {
                  return al_cat("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed", xar_live_skip_note(py_det, js_det));
                } else {
                  return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_run=", py_det, " js_run=", js_det, xar_st_m_flags(
                    "rs"(rs_ok),
                    "erl"(er_ok),
                    "go"(go_ok),
                    "rej_asym"(rej_asym),
                    "rej_guard"(rej_guard)
                  ));
                }
              }()
            );
          }()
        )
      )
    );
  }
}

/// R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_r4_11_sem(auto td) {
  const auto src = al_cat("(def f ()\n", "  (list (eq t 1) (equal 1 1.0)\n", "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n", "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n", "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n", "        (+ (+) 1) (* (*) 5)\n", "        (not t) (not nil)\n", "        (int \"12abc\") (int \"abc\") (int -3.7)\n", "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n", "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n", "        (case (= 1 1) (1 10) (else 20))\n", "        (case 1.0 (1 10) (else 30))))\n", "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("r4-11-sem-parity", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      py("py")(js("js"), ts("ts")),
      xar_with_py_js_check(
        td,
        "r411",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto pyb = xar_which_cached("python3", td);
          const auto nodeb = xar_which_cached("node", td);
          const auto py_want = "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]";
          const auto js_want = "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9";
          const auto [py_run, py_det] = xar_exec_expect(
            "python3",
            pyb,
            al_list(pyb, "-"),
            al_cat(py, "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"),
            py_want,
            "r4-11 python execution",
            al_cat(td, "/x")
          );
          const auto [js_run, js_det] = xar_exec_expect(
            "node",
            nodeb,
            al_list(nodeb, "-"),
            al_cat(js, "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"),
            js_want,
            "r4-11 node execution",
            al_cat(td, "/x")
          );
          const auto ts_ok = xar_has_all(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n");
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(py_run, [&]() -> AlVal { return al_and(js_run, [&]() -> AlVal { return ts_ok; }); });
                }
              );
            }
          );
          return xar_st_report(
            "r4-11-sem-parity",
            ok,
            al_if(al_truthy(ok), [&]() { return al_cat("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py=", py_det, " js=", js_det, " ts=", xar_st_m_tf(ts_ok)); })
          );
        }()
      )
    );
  }
}

/// Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
/// dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xar_st_rev_parity(auto td) {
  const auto src = al_cat("(data E (A (x any) (y any)) (B (y any) (x any)))\n", "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n", "(def mcons (xs)\n", "  (match xs\n", "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n", "    ((cons a (cons b rest)) (list a b rest))\n", "    (nil 'empty)\n", "    (_ 'other)))\n", "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n", "(def mguard-shadow (e)\n", "  (+ 10 (match e\n", "          ((or (A not _) (B _ not)) :when (not 1) 5)\n", "          (_ 0))))\n", "(def sem-extra ()\n", "  (list\n", "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n", "    (equal (map 1 10) (map t 10))\n", "    (equal (map 1 10) (map 1.0 10))\n", "    (equal (map 1 10) (map 1 10))\n", "    (mguard-shadow (A (lambda (z) 0) 99))\n", "    (mguard-shadow (B 99 (lambda (z) 0)))\n", "    (mguard-shadow (A (lambda (z) nil) 99))\n", "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n", "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n", "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return xar_st_report("rev-h5-m1-m3-m4-l1-l2", nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render(
      forms,
      py("py")(js("js")),
      xar_with_py_js_check(
        td,
        "revp",
        py,
        js,
        py_ok,
        py_err,
        js_ok,
        js_err,
        [&]() -> AlVal {
          const auto pyb = xar_which_cached("python3", td);
          const auto nodeb = xar_which_cached("node", td);
          const auto py_want = "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]";
          const auto js_want = "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null";
          const auto [py_run, py_det] = xar_exec_expect(
            "python3",
            pyb,
            al_list(pyb, "-"),
            al_cat(py, "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"),
            py_want,
            "rev-parity python execution",
            al_cat(td, "/x")
          );
          const auto [js_run, js_det] = xar_exec_expect(
            "node",
            nodeb,
            al_list(nodeb, "-"),
            al_cat(js, "\nconsole.log(semExtra().map(String).join(\",\"));\n"),
            js_want,
            "rev-parity node execution",
            al_cat(td, "/x")
          );
          const auto py_txt = xar_st_m_chk(py, _has("al_num_eq(", "rest = rest or None"), _no("case 1:"));
          const auto ok = al_and(
            py_ok,
            [&]() -> AlVal {
              return al_and(
                js_ok,
                [&]() -> AlVal {
                  return al_and(py_run, [&]() -> AlVal { return al_and(js_run, [&]() -> AlVal { return py_txt; }); });
                }
              );
            }
          );
          return xar_st_report(
            "rev-h5-m1-m3-m4-l1-l2",
            ok,
            al_if(al_truthy(ok), [&]() { return al_cat("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok", xar_live_skip_note(py_det, js_det)); }, [&]() { return al_cat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py=", py_det, " js=", js_det, " txt=", xar_st_m_tf(py_txt)); })
          );
        }()
      )
    );
  }
}

/// Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|.
// effects: !io
[[nodiscard]] AlVal xar_st_sol_5_compact() {
  const auto src = al_cat("(def q () `(defun foo () (string-append \"a\" \"b\")))\n", "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n", "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n", "(def s (|cat|) (string-append \"a\" \"b\"))\n", "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def ok-act () (string-append \"a\" \"b\"))\n");
  return xar_with_parsed(
    "sol-5-compact-qq-bar",
    forms,
    src,
    xar_st_m_render_src(
      src,
      forms,
      out_src(al_sym(":cmp-src"))(out_ast(al_sym(":cmp"))),
      [&]() -> AlVal {
        const auto src_ok = xar_st_m_chk(
          out_src,
          _has(
            "`(defun foo () (string-append \"a\" \"b\"))",
            ",(cat x \"b\")",
            "`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
            "(quasiquote (defun bar () (string-append \"x\" \"y\")))",
            "(def s (|cat|) (string-append \"a\" \"b\"))",
            "(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
            "(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
            "(def ok-act () (cat \"a\" \"b\"))"
          ),
          _no("`(def foo")
        );
        const auto ast_ok = xar_st_m_chk(
          out_ast,
          _has(
            "(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
            "(unquote (cat x \"b\"))",
            "(unquote (string-append \"c\" \"d\"))",
            "(unquote (cat x \"e\"))",
            "(def s (cat) (string-append \"a\" \"b\"))",
            "(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
            "(def ok-act ()\n  (cat \"a\" \"b\"))"
          ),
          _no("(quasiquote (def foo")
        );
        const auto ok = al_and(src_ok, [&]() -> AlVal { return ast_ok; });
        return xar_st_report(
          "sol-5-compact-qq-bar",
          ok,
          al_if(al_truthy(ok), [&]() { return "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders"; }, [&]() { return al_cat("src_ok=", xar_st_m_tf(src_ok), " ast_ok=", xar_st_m_tf(ast_ok), "\nSRC:\n", out_src, "\nAST:\n", out_ast); })
        );
      }()
    )
  );
}

/// Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
/// colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
// effects: (!io !fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_st_wave2_edge_checks(auto td) {
  const auto src = al_cat("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n", "(type (ColAlias a-b a_b) (pair a-b a_b))\n", "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n", "(def (take-uniq a) ((x !a)) -> !a x)\n", "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n", "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n", "(module Outer (module Inner (type DeepAlias i64)))\n", "(type (UnderTp _) i64)\n", "(type (UnderUse _) _)\n", "(type (ExtraList a b) (list a b))\n", "(type (ExtraPair a b c) (pair a b c))\n", "(type (ExtraStruct a b) (struct a b))\n", "(type (BadHead a) ((i64 a) i64))\n", "(type (ImpFn a b) (fn (a . b) i64))\n", "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n", "(import ValOnly)\n", "(type foo i64)\n", "(type bar foo)\n", "(type node i64)\n", "(type (list a) a)\n");
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return std::make_tuple(nullptr, al_tail(pres));
  } else {
    const auto forms = al_tail(pres);
    return xar_st_m_render_src(
      src,
      forms,
      py("py")(js("js"), ts("ts"), rs("rust"), go_out(al_sym(":go")), erl_out("erl"), cmp_ast(al_sym(":cmp"))),
      [&]() -> AlVal {
        const auto pyp = xar_path_join(td, "w2_edge.py");
        const auto jsp = xar_path_join(td, "w2_edge.js");
        const auto gp = xar_path_join(td, "w2_edge.go");
        const auto ep = xar_path_join(td, "alien_mod.erl");
        (void)(al_write_file(pyp, py));
        (void)(al_write_file(jsp, js));
        (void)(al_write_file(gp, go_out));
        (void)(al_write_file(ep, erl_out));
        const auto [js_ok, js_err] = xar_validate_js(jsp);
        const auto [go_ok, go_err] = xar_validate_go(gp);
        const auto [erlc_ok, erlc_err] = xar_validate_erl(ep, td);
        const auto pyb = xar_which_cached("python3", td);
        const auto pyc_res = [&]() -> AlVal {
          if (al_equal(pyb, "")) {
            (void)(xar_skip("python3", "wave2-edge python compile", al_cat(td, "/x")));
            return al_list(int64_t{0}, "", "SKIPPED");
          } else {
            return al_sys_exec(al_list(
              pyb,
              "-c",
              "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')",
              pyp
            ), "");
          }
        }();
        const auto py_ok = (al_head(pyc_res) == int64_t{0});
        const auto py_err = al_nth(int64_t{2}, pyc_res);
        (void)(xar_safe_unlink(pyp));
        (void)(xar_safe_unlink(jsp));
        (void)(xar_safe_unlink(gp));
        (void)(xar_safe_unlink(ep));
        (void)(xar_safe_unlink(xar_path_join(td, "alien_mod.beam")));
        const auto h2_ok = al_and(
          xar_has_all(
            py,
            "AB = TypeVar(\"AB\")",
            "AB2 = TypeVar(\"AB2\")",
            "class ColBox(Generic[AB, AB2]):",
            "type ColAlias[AB, AB2] = tuple[AB, AB2]",
            "def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:"
          ),
          [&]() -> AlVal {
            return al_and(
              xar_has_all(
                ts,
                "export type ColAlias<AB, AB2> = [AB, AB2];",
                "export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]"
              ),
              [&]() -> AlVal {
                return al_and(
                  xar_has_all(
                    rs,
                    "pub type ColAlias<AB, AB2> = (AB, AB2);",
                    "pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)"
                  ),
                  [&]() -> AlVal {
                    return xar_has_all(
                      go_out,
                      "type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
                      "func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }"
                    );
                  }
                );
              }
            );
          }
        );
        const auto m4_ok = al_and(
          xar_str_contains_p(py, "def take_uniq[A](x: A) -> A:"),
          [&]() -> AlVal {
            return al_and(
              xar_str_contains_p(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}"),
              [&]() -> AlVal {
                return al_and(
                  xar_str_contains_p(ts, "export function takeUniq<A>(x: A): A"),
                  [&]() -> AlVal {
                    return al_and(
                      xar_str_contains_p(rs, "pub fn take_uniq<A>(x: A) -> A"),
                      [&]() -> AlVal {
                        return al_and(
                          xar_str_contains_p(go_out, "func takeUniq[A any](x A) A"),
                          [&]() -> AlVal {
                            return xar_str_contains_p(erl_out, "-spec take_uniq(A) -> A.");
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
        const auto m6_ok = xar_st_m_chk(cmp_ast, _has("(fn ()"), _no("(fn nil"));
        const auto m8_ok = xar_str_contains_p(
          rs,
          "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64"
        );
        const auto erl_ok = al_and(
          erlc_ok,
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xar_str_contains_p(erlc_err, "local redefinition of built-in type")))),
              [&]() -> AlVal {
                return xar_st_m_chk(
                  erl_out,
                  _has(
                    "inner__deepalias/0",
                    "-type inner__deepalias() :: integer().",
                    "-type undertp(_V) :: integer().",
                    "-type underuse(_V) :: _V.",
                    "-type extralist(A, _B) :: list(A).",
                    "-type extrapair(A, B, _C) :: {A, B}.",
                    "-type extrastruct(_A, _B) :: any().",
                    "-type badhead(_A) :: any().",
                    "-type impfn(_A, _B) :: fun(() -> integer()).",
                    "-type foo() :: integer().",
                    "-type bar() :: foo().",
                    "%% -type node() :: integer().",
                    "%% -type list(A) :: A."
                  ),
                  _no("valonly__foo()", "node/0", "list/1")
                );
              }
            );
          }
        );
        const auto ok = al_and(
          py_ok,
          [&]() -> AlVal {
            return al_and(
              js_ok,
              [&]() -> AlVal {
                return al_and(
                  go_ok,
                  [&]() -> AlVal {
                    return al_and(
                      erl_ok,
                      [&]() -> AlVal {
                        return al_and(
                          h2_ok,
                          [&]() -> AlVal {
                            return al_and(m4_ok, [&]() -> AlVal { return al_and(m6_ok, [&]() -> AlVal { return m8_ok; }); });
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
        return al_values(ok, al_if(al_truthy(ok), [&]() { return ""; }, [&]() { return al_cat("edge[py=", xar_okstr(py_ok, py_err), " js=", xar_okstr(js_ok, js_err), " go=", xar_okstr(go_ok, go_err), " erlc=", xar_okstr(erlc_ok, erlc_err), xar_st_m_flags("h2"(h2_ok), "m4"(m4_ok), "m6"(m6_ok), "m8"(m8_ok), "erl"(erl_ok)), "]"); }));
      }()
    );
  }
}

