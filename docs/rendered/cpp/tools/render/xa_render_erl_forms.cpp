// [Alien pure view (cpp) | 51 fns, 0 structs | 0 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_sum(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {
    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;
    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;
  } else { (void)xs; return int64_t{0}; }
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
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
template <typename F> inline AlVal al_future(F&& fn) { return fn(); }
inline AlVal al_force(AlVal f) { return f; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline double al_f64_trunc(double x) { return std::trunc(x); }

[[nodiscard]] AlVal xar_erl_data_field_types(auto fields, auto env, auto stbl, auto tpset, auto acc);
[[nodiscard]] AlVal xar_erl_tvar_used_p(auto tp, auto ty);
[[nodiscard]] AlVal xar_erl_type_safe_p(auto ty, auto env, auto stbl, auto tpset, auto safe_set);
[[nodiscard]] AlVal xar_erl_env_apply_import(auto env, auto f, auto stbl);
[[nodiscard]] AlVal xar_erl_render_trait(auto f, auto env, auto stbl, auto doc, auto annotate);
[[nodiscard]] std::string xar_erl_trait_supers_note(auto f, std::string tname, auto stbl);
[[nodiscard]] std::string xar_erl_trait_defaults_note(auto f, auto kw, auto stbl);
[[nodiscard]] bool xar_erl_stub_def_p(auto d, auto stbl);
[[nodiscard]] AlVal xar_erl_render_impl(auto f, auto env, auto stbl, auto doc, auto annotate);

/// Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies.
[[nodiscard]] AlVal xar_erl_render_decreases(auto decs, auto env, auto stbl, auto acc) {
  if (al_is_null(decs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [es, _u] = xar_erl_expr(al_head(decs), env, stbl, nullptr, int64_t{0});
    return xar_erl_render_decreases(
      al_tail(decs),
      env,
      stbl,
      al_cons(al_cat("    % decreases: ", xar_sanitize_comment(es, nullptr), "\n"), acc)
    );
  }
}

/// Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`.
[[nodiscard]] AlVal xar_erl_fmt_spec_params(auto ptypes, auto acc) {
  if (al_is_null(ptypes)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_erl_fmt_spec_params(
      al_tail(ptypes),
      al_cons(al_if(al_is_null(al_head(ptypes)), [&]() { return "any()"; }, [&]() { return al_head(ptypes); }), acc)
    );
  }
}

/// Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed.
[[nodiscard]] AlVal xar_erl_has_any_type_p(auto ptypes) {
  if (al_is_null(ptypes)) {
    return nullptr;
  } else if (!al_is_null(al_head(ptypes))) {
    return true;
  } else {
    return xar_erl_has_any_type_p(al_tail(ptypes));
  }
}

/// Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks.
[[nodiscard]] AlVal xar_erl_render_defun(auto form, auto is_local, auto is_macro, auto env0, auto stbl, auto doc, auto annotate) {
  const auto [_fn_sym, raw_fn, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto raw_ps = al_head(al_tail(al_tail(form)));
  const auto params = xar_append_fast(
    xar_t15_erl_where_params(al_head(al_tail(form))),
    al_if(al_truthy(xar_proper_list_p(raw_ps)), [&]() { return raw_ps; }, [&]() { return nullptr; })
  );
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_erl_env_kw(env0);
  const auto cm = xar_erl_env_curmod(env0);
  const auto fn_name = xar_erl_flat_fn_name(raw_fn, cm, kw, stbl);
  const auto mod_ctx = xar_env_to_mod_ctx(
    xar_env_with_mod(
      xar_env_empty("py"),
      cm,
      xar_erl_env_aliases(env0),
      xar_erl_env_unqual(env0)
    )
  );
  const auto tpset = xar_t12_tpset_with_lens(
    al_if(al_is_null(tparams), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(tparams, AlMap{}); }),
    lenvs
  );
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(form); }, [&]() { return ""; });
  const auto [has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, evset);
  const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto fn_env0 = xar_erl_env_make(
    AlMap{},
    AlMap{},
    kw,
    cm,
    xar_erl_env_aliases(env0),
    xar_erl_env_unqual(env0),
    xar_erl_env_funs(env0),
    xar_erl_env_vars(env0)
  );
  const auto [pnames, ptypes, param_reqs, uniq_ps, env1] = xar_erl_bind_params_ex(
    params,
    is_macro,
    fn_env0,
    stbl_tp,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto reqs = xar_append_fast(param_reqs, reqs0);
  const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
  const auto ret_ty = al_if(al_truthy(has_ret), [&]() { return xar_erl_render_type(ret_ty_expr, env1, stbl_tp, tpset); }, [&]() { return nullptr; });
  const auto uniq_all = al_if((al_truthy(has_ret) && al_truthy(xar_ty_is_unique_p(ret_ty_expr))), [&]() { return xar_append_fast(uniq_ps, al_list(al_cat("-> ", al_str(ret_ty_expr)))); }, [&]() { return uniq_ps; });
  const auto spec_cmt = al_if((al_truthy(has_ret) || al_truthy(xar_erl_has_any_type_p(ptypes))), [&]() { return al_cat("% -spec ", fn_name, "(", xar_erl_fmt_spec_params(ptypes, nullptr), ") -> ", al_if(al_truthy(has_ret), [&]() { return ret_ty; }, [&]() { return "any()"; }), ".\n"); }, [&]() { return ""; });
  const auto bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(al_head(al_tail(form))), nullptr);
  const auto benv = std::vector<AlVal>{
    AlMap{},
    AlMap{},
    kw,
    cm,
    xar_erl_env_aliases(env0),
    xar_erl_env_unqual(env0),
  };
  const auto req_cmt = al_cat([&]() -> AlVal {
    if (al_truthy(xar_any_bounds_p(bounds))) {
      return al_cat("% requires: ", xar_sanitize_comment(
        xar_bounds_note_in(
          xar_pascal_tparams(tparams, kw, nullptr),
          bounds,
          benv,
          stbl,
          kw,
          "py",
          nullptr
        ),
        nullptr
      ), "\n");
    } else {
      return "";
    }
  }(), xar_t15_erl_where_comment(al_head(al_tail(form)), env1, stbl_tp));
  const auto loc_cmt = [&]() -> AlVal {
    if (al_truthy(is_macro)) {
      return "% @macro\n";
    } else if (al_truthy(is_local)) {
      return "% local\n";
    } else {
      return "";
    }
  }();
  const auto cap_s = [&]() -> AlVal {
    if (al_truthy(has_cap)) {
      return xar_fmt_cap_spec(cap_spec);
    } else if (!al_is_null(evars)) {
      return al_string_join(evars, " ");
    } else {
      return nullptr;
    }
  }();
  const auto cap_cmt = al_if(al_is_null(cap_s), [&]() { return ""; }, [&]() { return al_cat("% !caps: ", xar_sanitize_comment(cap_s, nullptr), "\n"); });
  const auto uniq_cmt = al_if(al_is_null(uniq_all), [&]() { return ""; }, [&]() { return al_cat("% !unique: ", xar_sanitize_comment(al_string_join(uniq_all, ", "), nullptr), "\n"); });
  const auto bor_cmt = xar_t21_bor_comment(params, pnames, "% &borrow: ");
  const auto dec_s = xar_erl_render_decreases(decs, env1, stbl_tp, nullptr);
  const auto [req_lines, u1] = xar_erl_render_asserts(reqs, "requires", env1, stbl_tp, nullptr);
  const auto env2 = xar_erl_env_with_used(env1, u1);
  const auto req_pfx = al_if(al_is_null(req_lines), [&]() { return ""; }, [&]() { return al_cat(al_string_join(req_lines, ",\n"), ",\n"); });
  if (al_is_null(ens)) {
    const auto [bstr, _u2] = xar_erl_render_body(body, env2, stbl_tp, true, int64_t{1});
    return al_cat(ann, doc, loc_cmt, cap_cmt, uniq_cmt, bor_cmt, req_cmt, spec_cmt, fn_name, "(", al_string_join(pnames, ", "), ") ->\n", dec_s, req_pfx, "    ", bstr, ".\n\n");
  } else {
    const auto [rvar, env3] = xar_erl_fresh_tmp("Result", env2);
    const auto [bstr, u2] = xar_erl_render_body(body, env3, stbl_tp, nullptr, int64_t{1});
    const auto ens_env = xar_erl_env_make(
      al_put(xar_erl_env_rmap(env3), "result", rvar),
      u2,
      kw,
      cm,
      xar_erl_env_aliases(env3),
      xar_erl_env_unqual(env3),
      xar_erl_env_funs(env3),
      xar_erl_env_vars(env3)
    );
    const auto [ens_lines, _u3] = xar_erl_render_asserts(ens, "ensures", ens_env, stbl_tp, nullptr);
    return al_cat(ann, doc, loc_cmt, cap_cmt, uniq_cmt, bor_cmt, req_cmt, spec_cmt, fn_name, "(", al_string_join(pnames, ", "), ") ->\n", dec_s, req_pfx, "    ", rvar, " = ", bstr, ",\n", al_string_join(ens_lines, ",\n"), ",\n", "    ", rvar, ".\n\n");
  }
}

/// Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
/// Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
/// Alien field spellings while record patterns match the mangled Erlang field atoms.
[[nodiscard]] AlVal xar_erl_struct_field_pairs(auto fields, auto kw, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [fsym, _ht, _ty] = xar_split_typed_item(al_head(fields));
    const auto raw = al_str(fsym);
    return xar_erl_struct_field_pairs(
      al_tail(fields),
      kw,
      al_cons(al_cons(raw, xar_erl_atom_ident(raw, kw)), acc)
    );
  }
}

/// Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs.
[[nodiscard]] AlVal xar_erl_pair_cdrs(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xar_erl_pair_cdrs(al_tail(ps), al_cons(al_tail(al_head(ps)), acc));
  }
}

/// Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
/// a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_struct_ctor_args(auto fatoms, auto used, auto acc_v, auto acc_p) {
  if (al_is_null(fatoms)) {
    return std::make_tuple(al_reverse(acc_v), al_reverse(acc_p));
  } else {
    const auto fa = al_head(fatoms);
    const auto base = xar_erl_var_base(fa);
    const auto vn = al_if(al_has(used, base), [&]() { return xar_erl_fresh_var_loop(base, int64_t{1}, used); }, [&]() { return base; });
    return xar_erl_struct_ctor_args(
      al_tail(fatoms),
      al_put(used, vn, true),
      al_cons(vn, acc_v),
      al_cons(al_cat(fa, " = ", vn), acc_p)
    );
  }
}

/// Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
/// Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_struct_field_helpers(auto rname, auto sraw, auto curmod, auto fentries, auto kw, auto stbl, auto seen, auto acc) {
  if (al_is_null(fentries)) {
    return std::make_tuple(al_bytes_concat(al_reverse(acc)), seen);
  } else {
    const auto fraw = al_head(al_head(fentries));
    const auto fa = al_tail(al_head(fentries));
    const auto gfn = xar_erl_flat_fn_name(al_cat(sraw, "-", fraw), curmod, kw, stbl);
    const auto wfn = xar_erl_flat_fn_name(al_cat(sraw, "-with-", fraw), curmod, kw, stbl);
    const auto gkey = al_cat("__def_", gfn, "/1");
    const auto wkey = al_cat("__def_", wfn, "/2");
    const auto has_g = al_has(seen, gkey);
    const auto gline = al_if(al_truthy(has_g), [&]() { return ""; }, [&]() { return al_cat(gfn, "(#", rname, "{", fa, " = Val}) -> Val.\n"); });
    const auto seen1 = al_if(al_truthy(has_g), [&]() { return seen; }, [&]() { return al_put(seen, gkey, true); });
    const auto has_w = al_has(seen1, wkey);
    const auto wline = al_if(al_truthy(has_w), [&]() { return ""; }, [&]() { return al_cat(wfn, "(Rec, Val) -> Rec#", rname, "{", fa, " = Val}.\n"); });
    const auto seen2 = al_if(al_truthy(has_w), [&]() { return seen1; }, [&]() { return al_put(seen1, wkey, true); });
    return xar_erl_struct_field_helpers(
      rname,
      sraw,
      curmod,
      al_tail(fentries),
      kw,
      stbl,
      seen2,
      al_cons(al_cat(gline, wline), acc)
    );
  }
}

/// Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
/// `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_render_struct(auto form, auto env, auto stbl, auto doc, auto annotate) {
  const auto [_ssym, sname_raw, tparams0] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto [tparams, _evs] = xar_partition_tparams(tparams0);
  const auto kw = xar_erl_env_kw(env);
  const auto cm = xar_erl_env_curmod(env);
  const auto rname = xar_erl_flat_fn_name(sname_raw, cm, kw, stbl);
  const auto mod_ctx = xar_env_to_mod_ctx(
    xar_env_with_mod(
      xar_env_empty("py"),
      cm,
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env)
    )
  );
  const auto tpset = xar_tparam_strs_to_set(tparams, AlMap{});
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
  const auto fields = xar_struct_fields_ctx(form, stbl_tp, tpset, mod_ctx);
  const auto fentries = xar_erl_struct_field_pairs(fields, kw, nullptr);
  const auto fatoms = xar_erl_pair_cdrs(fentries, nullptr);
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(form); }, [&]() { return ""; });
  const auto rec_decl = al_cat(ann, doc, "-record(", rname, ", {", al_string_join(fatoms, ", "), "}).\n\n");
  const auto funs = xar_erl_env_funs(env);
  const auto nfields = xar_proper_list_len(fatoms);
  const auto mk_fn = xar_erl_flat_fn_name(al_cat("make-", sname_raw), cm, kw, stbl);
  const auto p_fn = xar_erl_flat_fn_name(al_cat(sname_raw, "-p"), cm, kw, stbl);
  const auto mk_key = al_cat("__def_", mk_fn, "/", al_str(nfields));
  const auto p_key = al_cat("__def_", p_fn, "/1");
  const auto [vargs, fpairs] = xar_erl_struct_ctor_args(fatoms, AlMap{}, nullptr, nullptr);
  const auto has_mk = al_has(funs, mk_key);
  const auto mk_line = al_if(al_truthy(has_mk), [&]() { return ""; }, [&]() { return al_cat(mk_fn, "(", al_string_join(vargs, ", "), ") -> #", rname, "{", al_string_join(fpairs, ", "), "}.\n"); });
  const auto seen1 = al_if(al_truthy(has_mk), [&]() { return funs; }, [&]() { return al_put(funs, mk_key, true); });
  const auto [flines, seen2] = xar_erl_struct_field_helpers(rname, sname_raw, cm, fentries, kw, stbl, seen1, nullptr);
  const auto has_p = al_has(seen2, p_key);
  const auto p_line = al_if(al_truthy(has_p), [&]() { return ""; }, [&]() { return al_cat(p_fn, "(X) -> is_record(X, ", rname, ").\n"); });
  const auto seen3 = al_if(al_truthy(has_p), [&]() { return seen2; }, [&]() { return al_put(seen2, p_key, true); });
  const auto hblock = al_cat(mk_line, p_line, flines);
  return std::make_tuple(rec_decl, al_if((al_len(hblock) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(hblock, "\n"); }), seen3);
}

/// Data ADT -> tagged tuple -type comment/spec
[[nodiscard]] AlVal xar_erl_data_var_type(auto v, auto env, auto stbl, auto tpset) {
  const auto kw = xar_erl_env_kw(env);
  if (al_is_sym(v)) {
    return al_cat("{", xar_erl_adt_tag(al_str(v), kw), "}");
  } else if (!al_is_pair(v)) {
    return "any()";
  } else {
    const auto vraw = al_str(al_head(v));
    const auto tag = xar_erl_adt_tag(vraw, kw);
    const auto ftys = xar_erl_data_field_types(al_tail(v), env, stbl, tpset, nullptr);
    if (al_is_null(ftys)) {
      return al_cat("{", tag, "}");
    } else {
      return al_cat("{", tag, ", ", al_string_join(ftys, ", "), "}");
    }
  }
}

/// Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`.
[[nodiscard]] AlVal xar_erl_data_field_types(auto fields, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    const auto [_fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    return xar_erl_data_field_types(
      al_tail(fields),
      env,
      stbl,
      tpset,
      al_cons(al_if(al_truthy(has_ty), [&]() { return xar_erl_render_type(ty, env, stbl, tpset); }, [&]() { return "any()"; }), acc)
    );
  }
}

/// Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions.
[[nodiscard]] AlVal xar_erl_data_variants_types(auto vs, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(vs)) {
    return al_reverse(acc);
  } else {
    return xar_erl_data_variants_types(
      al_tail(vs),
      env,
      stbl,
      tpset,
      al_cons(xar_erl_data_var_type(al_head(vs), env, stbl, tpset), acc)
    );
  }
}

/// Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments.
[[nodiscard]] AlVal xar_erl_tparams_vars(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    return xar_erl_tparams_vars(al_tail(tps), al_cons(xar_erl_tvar_name(al_head(tps)), acc));
  }
}

/// Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment.
[[nodiscard]] AlVal xar_erl_render_data(auto form, auto env, auto stbl, auto doc, auto annotate) {
  const auto [_tsym, tname_raw, tparams0] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto [tparams, _evs] = xar_partition_tparams(tparams0);
  const auto kw = xar_erl_env_kw(env);
  const auto cm = xar_erl_env_curmod(env);
  const auto tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl);
  const auto tpset = xar_tparam_strs_to_set(tparams, AlMap{});
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
  const auto tvars = xar_erl_tparams_vars(tparams, nullptr);
  const auto vstrs = xar_erl_data_variants_types(al_tail(al_tail(form)), env, stbl_tp, tpset, nullptr);
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(form); }, [&]() { return ""; });
  const auto rhs = al_if(al_is_null(vstrs), [&]() { return "none()"; }, [&]() { return al_string_join(vstrs, " | "); });
  return al_cat(ann, doc, "%% -type ", tatom, "(", al_string_join(tvars, ", "), ") :: ", rhs, ".\n\n");
}

/// Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types.
[[nodiscard]] AlVal xar_erl_prim_type_p(auto nm) {
  return (al_equal(nm, "i64") ||
    al_equal(nm, "int") ||
    al_equal(nm, "fixnum") ||
    al_equal(nm, "num") ||
    al_equal(nm, "f64") ||
    al_equal(nm, "float") ||
    al_equal(nm, "bool") ||
    al_equal(nm, "boolean") ||
    al_equal(nm, "str") ||
    al_equal(nm, "string") ||
    al_equal(nm, "slice") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "symbol") ||
    al_equal(nm, "pid") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val") ||
    al_equal(nm, "t") ||
    al_equal(nm, "f64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i64-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec") ||
    al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "map") ||
    al_equal(nm, "pair") ||
    al_equal(nm, "tuple") ||
    al_equal(nm, "future"));
}

/// Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes.
[[nodiscard]] AlVal xar_erl_builtin_type_set() {
  return xar_list_to_set(
    al_list(
      "integer/0",
      "string/0",
      "list/0",
      "list/1",
      "map/0",
      "boolean/0",
      "term/0",
      "number/0",
      "node/0",
      "timeout/0",
      "byte/0",
      "char/0",
      "any/0",
      "none/0",
      "tuple/0",
      "atom/0",
      "float/0",
      "binary/0",
      "bitstring/0",
      "pid/0",
      "port/0",
      "reference/0",
      "function/0",
      "fun/0",
      "iolist/0",
      "iodata/0",
      "module/0",
      "mfa/0",
      "arity/0",
      "identifier/0",
      "no_return/0",
      "pos_integer/0",
      "neg_integer/0",
      "non_neg_integer/0",
      "nonempty_list/0",
      "nonempty_list/1",
      "maybe_improper_list/0",
      "maybe_improper_list/2",
      "nonempty_improper_list/2",
      "nonempty_maybe_improper_list/0",
      "nonempty_maybe_improper_list/2",
      "nonempty_string/0",
      "nonempty_binary/0",
      "nonempty_bitstring/0",
      "nil/0",
      "dynamic/0"
    )
  );
}

/// Check whether a list of type parameter names contains duplicate Erlang variable spellings.
[[nodiscard]] AlVal xar_erl_tparams_dup_p(auto tps, auto seen) {
  if (al_is_null(tps)) {
    return nullptr;
  } else {
    const auto v = xar_erl_tvar_name(al_head(tps));
    if (al_has(seen, v)) {
      return true;
    } else {
      return xar_erl_tparams_dup_p(al_tail(tps), al_put(seen, v, true));
    }
  }
}

/// Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions.
[[nodiscard]] AlVal xar_erl_tvar_used_list_p(auto tp, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(xs)) {
    if (al_truthy(xar_erl_tvar_used_p(tp, al_head(xs)))) {
      return true;
    } else {
      return xar_erl_tvar_used_list_p(tp, al_tail(xs));
    }
  } else {
    return nullptr;
  }
}

/// Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed.
[[nodiscard]] AlVal xar_erl_tvar_used_p(auto tp, auto ty) {
  if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_erl_record_tvar_used_p(tp, ty);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return al_equal(nm, tp);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = al_tail(ty);
    if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "?")) {
      return al_and(al_is_pair(args), [&]() -> AlVal { return xar_erl_tvar_used_p(tp, al_head(args)); });
    } else if (al_truthy(xar_str_eq2(hn, "map", "pair"))) {
      return al_or(
        al_and(al_is_pair(args), [&]() -> AlVal { return xar_erl_tvar_used_p(tp, al_head(args)); }),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(args)),
                [&]() -> AlVal {
                  return xar_erl_tvar_used_p(tp, al_head(al_tail(args)));
                }
              );
            }
          );
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "values", "tuple"))) {
      return al_and(
        xar_proper_list_p(args),
        [&]() -> AlVal {
          return xar_erl_tvar_used_list_p(tp, args);
        }
      );
    } else if (al_equal(hn, "future")) {
      return nullptr;
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      return al_or(
        al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              xar_proper_list_p(al_head(args)),
              [&]() -> AlVal {
                return xar_erl_tvar_used_list_p(tp, al_head(args));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(args)),
                [&]() -> AlVal {
                  return xar_erl_tvar_used_p(tp, al_head(al_tail(args)));
                }
              );
            }
          );
        }
      );
    } else if (al_equal(hn, "struct")) {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(args)),
            [&]() -> AlVal {
              return xar_erl_tvar_used_p(tp, al_head(args));
            }
          );
        }
      );
    } else if (al_equal(hn, "or")) {
      return al_and(
        xar_proper_list_p(args),
        [&]() -> AlVal {
          return xar_erl_tvar_used_list_p(tp, args);
        }
      );
    } else if (al_equal(hn, "pid")) {
      return nullptr;
    } else {
      return al_and(
        xar_proper_list_p(args),
        [&]() -> AlVal {
          return xar_erl_tvar_used_list_p(tp, args);
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them.
[[nodiscard]] AlVal xar_erl_alias_tparams_vars(auto tps, auto ty, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto tp = al_head(tps);
    const auto v0 = xar_erl_tvar_name(tp);
    const auto v = [&]() -> AlVal {
      if (al_truthy(xar_erl_tvar_used_p(tp, ty)) ||
        ((al_len(v0) > int64_t{0}) && (al_at_c<0>(v0) == int64_t{95}))) {
        return v0;
      } else {
        return al_cat("_", v0);
      }
    }();
    return xar_erl_alias_tparams_vars(al_tail(tps), ty, al_cons(v, acc));
  }
}

/// Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute.
[[nodiscard]] AlVal xar_erl_type_safe_list_p(auto xs, auto env, auto stbl, auto tpset, auto safe_set) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_truthy(xar_erl_type_safe_p(al_head(xs), env, stbl, tpset, safe_set))) {
      return xar_erl_type_safe_list_p(al_tail(xs), env, stbl, tpset, safe_set);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases.
[[nodiscard]] AlVal xar_erl_type_safe_p(auto ty, auto env, auto stbl, auto tpset, auto safe_set) {
  if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_erl_record_safe_p(ty, env, stbl, tpset, safe_set);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return true;
  } else if (al_truthy(xar_t15_projection_trait(ty, stbl))) {
    return true;
  } else if (al_is_sym(ty)) {
    const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
    if ((!al_is_null(tpset)) && al_has(tpset, nm)) {
      return true;
    } else if (al_truthy(xar_erl_prim_type_p(nm))) {
      return true;
    } else {
      const auto [tatom, is_rem] = xar_erl_resolve_type_atom(raw_sym, env, stbl);
      return ((!al_truthy(is_rem)) && al_has(safe_set, al_cat(tatom, "/0")));
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = al_tail(ty);
    const auto raw_hd = al_if(al_truthy(isb), [&]() { return al_sub(al_str(al_head(ty)), int64_t{1}, al_len(al_str(al_head(ty)))); }, [&]() { return al_str(al_head(ty)); });
    if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "?")) {
      if (al_is_pair(args)) {
        return xar_erl_type_safe_p(al_head(args), env, stbl, tpset, safe_set);
      } else {
        return true;
      }
    } else if (al_truthy(xar_str_eq2(hn, "map", "pair"))) {
      return al_and(
        al_if(al_is_pair(args), [&]() { return xar_erl_type_safe_p(al_head(args), env, stbl, tpset, safe_set); }, [&]() { return true; }),
        [&]() -> AlVal {
          return al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_erl_type_safe_p(al_head(al_tail(args)), env, stbl, tpset, safe_set); }, [&]() { return true; });
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "values", "tuple"))) {
      return al_and(
        xar_proper_list_p(args),
        [&]() -> AlVal {
          return xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set);
        }
      );
    } else if (al_equal(hn, "future")) {
      return true;
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      return al_and(
        al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_erl_type_safe_list_p(al_head(args), env, stbl, tpset, safe_set); }, [&]() { return true; }),
        [&]() -> AlVal {
          return al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_erl_type_safe_p(al_head(al_tail(args)), env, stbl, tpset, safe_set); }, [&]() { return true; });
        }
      );
    } else if (al_equal(hn, "struct")) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return xar_erl_type_safe_p(al_head(args), env, stbl, tpset, safe_set);
      } else {
        return true;
      }
    } else if (al_equal(hn, "or")) {
      return al_and(
        xar_proper_list_p(args),
        [&]() -> AlVal {
          return xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set);
        }
      );
    } else if (al_equal(hn, "pid")) {
      return true;
    } else if (al_truthy(xar_prim_vec_head_p(hn))) {
      return (xar_prim_vec_len(args) >= int64_t{0});
    } else {
      const auto [tatom, is_rem] = xar_erl_resolve_type_atom(raw_hd, env, stbl);
      const auto vargs = xar_strip_eff_type_args(
        args,
        al_string_downcase(al_str(al_head(ty))),
        stbl,
        xar_env_to_mod_ctx(env)
      );
      const auto n = xar_proper_list_len(vargs);
      return al_and(
        (!al_truthy(is_rem)),
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                al_has(safe_set, al_cat(tatom, "/", al_str(n))),
                [&]() -> AlVal {
                  return xar_erl_type_safe_list_p(vargs, env, stbl, tpset, safe_set);
                }
              );
            }
          );
        }
      );
    }
  } else {
    return true;
  }
}

/// Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_collect_type_aliases_loop(auto forms, auto env, auto stbl, auto pos_pfx, auto idx, auto builtins, auto seen, auto acc) {
  if (al_is_null(forms)) {
    return std::make_tuple(al_reverse(acc), seen);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto nidx = al_fx_add(idx, int64_t{1});
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "import")) {
        return xar_erl_collect_type_aliases_loop(
          rem,
          xar_erl_env_apply_import(env, f, stbl),
          stbl,
          pos_pfx,
          nidx,
          builtins,
          seen,
          acc
        );
      } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mlow = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto cpfx = al_if(al_equal(pos_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return al_cat(pos_pfx, al_str(idx), ":"); });
        const auto menv = xar_erl_env_with_mod(env, mlow, AlMap{}, AlMap{});
        const auto [sub_entries, seen1] = xar_erl_collect_type_aliases_loop(
          al_tail(al_tail(f)),
          menv,
          stbl,
          cpfx,
          int64_t{0},
          builtins,
          seen,
          nullptr
        );
        return xar_erl_collect_type_aliases_loop(
          rem,
          env,
          stbl,
          pos_pfx,
          nidx,
          builtins,
          seen1,
          xar_rev_append(sub_entries, acc)
        );
      } else if ((al_equal(hn, "type") || al_equal(hn, "newtype")) &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, tparams0] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto [tparams, _evs] = xar_partition_tparams(tparams0);
        const auto kw = xar_erl_env_kw(env);
        const auto cm = xar_erl_env_curmod(env);
        const auto tatom = xar_erl_flat_fn_name(traw, cm, kw, stbl);
        const auto arity = xar_proper_list_len(tparams);
        const auto ta_key = al_cat(tatom, "/", al_str(arity));
        const auto pos_key = al_cat(pos_pfx, al_str(idx));
        const auto dup_tp = xar_erl_tparams_dup_p(tparams, AlMap{});
        const auto raw_tgt = al_head(al_tail(al_tail(f)));
        const auto tgt = [&]() -> AlVal {
          if (al_equal(hn, "newtype")) {
            const auto [bc, _a] = xar_t21a_unwrap_base(raw_tgt, stbl, xar_env_to_mod_ctx(env));
            return bc;
          } else {
            return raw_tgt;
          }
        }();
        if (al_truthy(dup_tp) || al_has(seen, ta_key) || al_has(builtins, ta_key)) {
          return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc);
        } else {
          return xar_erl_collect_type_aliases_loop(
            rem,
            env,
            stbl,
            pos_pfx,
            nidx,
            builtins,
            al_put(seen, ta_key, true),
            al_cons(std::vector<AlVal>{ta_key, pos_key, tparams, tgt, env, tparams0}, acc)
          );
        }
      } else {
        return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc);
      }
    }
  }
}

/// Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_filter_safe_once(auto entries, auto stbl, auto safe_set, auto next_set, auto dropped) {
  if (al_is_null(entries)) {
    return std::make_tuple(next_set, dropped);
  } else {
    const auto e = al_head(entries);
    const auto ta_key = al_at_c<0>(e);
    const auto tparams = al_at_c<2>(e);
    const auto target = al_at_c<3>(e);
    const auto eenv = al_at_c<4>(e);
    const auto tparams0 = al_if((al_len(e) > int64_t{5}), [&]() { return al_at_c<5>(e); }, [&]() { return tparams; });
    if (!(al_has(safe_set, ta_key))) {
      return xar_erl_filter_safe_once(al_tail(entries), stbl, safe_set, next_set, dropped);
    } else {
      const auto tpset = al_if(al_is_null(tparams), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(tparams, AlMap{}); });
      const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
      if (al_truthy(xar_erl_type_safe_p(target, eenv, stbl_tp, tpset, safe_set))) {
        return xar_erl_filter_safe_once(
          al_tail(entries),
          stbl,
          safe_set,
          al_put(next_set, ta_key, true),
          dropped
        );
      } else {
        return xar_erl_filter_safe_once(al_tail(entries), stbl, safe_set, next_set, true);
      }
    }
  }
}

/// Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases.
[[nodiscard]] AlVal xar_erl_compute_safe_types(auto entries, auto stbl, auto safe_set) {
  const auto [next_set, dropped] = xar_erl_filter_safe_once(entries, stbl, safe_set, AlMap{}, nullptr);
  if (al_truthy(dropped)) {
    return xar_erl_compute_safe_types(entries, stbl, next_set);
  } else {
    return next_set;
  }
}

/// Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_finalize_safe_types(auto entries, auto safe_set, auto safe_pos, auto exp_acc) {
  if (al_is_null(entries)) {
    return std::make_tuple(safe_pos, al_reverse(exp_acc));
  } else {
    const auto e = al_head(entries);
    const auto ta_key = al_at_c<0>(e);
    const auto pos_key = al_at_c<1>(e);
    if (al_has(safe_set, ta_key)) {
      return xar_erl_finalize_safe_types(
        al_tail(entries),
        safe_set,
        al_put(safe_pos, pos_key, true),
        al_cons(ta_key, exp_acc)
      );
    } else {
      return xar_erl_finalize_safe_types(al_tail(entries), safe_set, safe_pos, exp_acc);
    }
  }
}

/// Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise.
[[nodiscard]] AlVal xar_erl_render_type_alias(auto form, auto env, auto stbl, auto doc, auto annotate, auto pos_key) {
  const auto [_tsym, tname_raw, tparams0] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto [tparams, _evs] = xar_partition_tparams(tparams0);
  const auto target_ty = al_head(al_tail(al_tail(form)));
  const auto kw = xar_erl_env_kw(env);
  const auto cm = xar_erl_env_curmod(env);
  const auto tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl);
  const auto tpset = al_if(al_is_null(tparams), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(tparams, AlMap{}); });
  const auto stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
  const auto tvars = xar_erl_alias_tparams_vars(tparams, target_ty, nullptr);
  const auto rhs = xar_erl_render_type(target_ty, env, stbl_tp, tpset);
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(form); }, [&]() { return ""; });
  const auto note = al_if(al_truthy(xar_t12_refine_p(target_ty, stbl, xar_env_to_mod_ctx(env))), [&]() { return al_cat("% ", xar_t12_refine_note(target_ty), "\n"); }, [&]() { return ""; });
  const auto spos = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__erl_safe_pos"); });
  const auto pfx = (((!al_is_null(spos)) && al_has(spos, pos_key)) ? "-type " : "%% -type ");
  return al_cat(ann, doc, note, pfx, tatom, "(", al_string_join(tvars, ", "), ") :: ", rhs, ".\n\n");
}

/// Apply (import ...) to Erlang env
[[nodiscard]] AlVal xar_erl_env_apply_import(auto env, auto f, auto stbl) {
  if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
    return env;
  } else {
    const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
    const auto apfx = al_if(al_truthy(has_al), [&]() { return al_string_downcase(al_str(alias)); }, [&]() { return tm; });
    const auto al1 = al_put(xar_erl_env_aliases(env), apfx, tm);
    const auto uq0 = xar_erl_env_unqual(env);
    const auto uq1 = [&]() -> AlVal {
      if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
        return xar_env_add_only(uq0, tm, onlys);
      } else if (al_truthy(has_al)) {
        return uq0;
      } else {
        const auto exp_all = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exp_all_", tm)); });
        const auto exps = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exps_", tm)); });
        if ((!al_truthy(exp_all)) && (!al_is_null(exps))) {
          return xar_env_add_keys(uq0, tm, al_map_keys(exps));
        } else {
          const auto defs = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_defs_", tm)); });
          if (al_is_null(defs)) {
            return uq0;
          } else {
            return xar_env_add_keys(uq0, tm, al_map_keys(defs));
          }
        }
      }
    }();
    return xar_erl_env_with_mod(env, xar_erl_env_curmod(env), al1, uq1);
  }
}

/// Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_erl_render_forms_loop(auto forms, auto env, auto stbl, auto docs, auto doc_pfx, auto pos_pfx, auto idx, auto annotate, auto rec_acc, auto type_acc, auto fn_acc, auto top_acc) {
  if (al_is_null(forms)) {
    return std::make_tuple(rec_acc, type_acc, fn_acc, top_acc);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto nidx = al_fx_add(idx, int64_t{1});
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_erl_render_forms_loop(
        rem,
        env,
        stbl,
        docs,
        doc_pfx,
        pos_pfx,
        nidx,
        annotate,
        rec_acc,
        type_acc,
        fn_acc,
        al_cons(f, top_acc)
      );
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      const auto doc = xar_render_docblock_for(f, docs, doc_pfx, idx, "erl");
      if ((flen >= int64_t{3}) &&
        (((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
          (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
        const auto code = xar_erl_render_defun(
          f,
          xar_str_eq2(hn, "def-", "defun-local"),
          al_equal(hn, "defmacro"),
          env,
          stbl,
          doc,
          annotate
        );
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          al_cons(code, fn_acc),
          top_acc
        );
      } else if (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [rdecl, hcode, funs2] = xar_erl_render_struct(f, env, stbl, doc, annotate);
        const auto env2 = xar_erl_env_make(
          xar_erl_env_rmap(env),
          xar_erl_env_used(env),
          xar_erl_env_kw(env),
          xar_erl_env_curmod(env),
          xar_erl_env_aliases(env),
          xar_erl_env_unqual(env),
          funs2,
          xar_erl_env_vars(env)
        );
        return xar_erl_render_forms_loop(
          rem,
          env2,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          al_cons(rdecl, rec_acc),
          type_acc,
          al_if((al_len(hcode) == int64_t{0}), [&]() { return fn_acc; }, [&]() { return al_cons(hcode, fn_acc); }),
          top_acc
        );
      } else if (al_equal(hn, "data") &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto tdecl = xar_erl_render_data(f, env, stbl, doc, annotate);
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          al_cons(tdecl, type_acc),
          fn_acc,
          top_acc
        );
      } else if (al_equal(hn, "type") &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto tdecl = xar_erl_render_type_alias(f, env, stbl, doc, annotate, al_cat(pos_pfx, al_str(idx)));
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          al_cons(tdecl, type_acc),
          fn_acc,
          top_acc
        );
      } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
        const auto tdecl = xar_t21a_render_erl_decl(f, env, stbl, doc, annotate, al_cat(pos_pfx, al_str(idx)));
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          al_cons(tdecl, type_acc),
          fn_acc,
          top_acc
        );
      } else if (al_equal(hn, "defvar") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto raw = al_str(al_head(al_tail(f)));
        const auto kw = xar_erl_env_kw(env);
        const auto cm = xar_erl_env_curmod(env);
        const auto vfn = xar_erl_flat_fn_name(raw, cm, kw, stbl);
        const auto init = al_if((flen >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(f))); }, [&]() { return nullptr; });
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(f); }, [&]() { return ""; });
        const auto [istr, _u] = xar_erl_expr(init, env, stbl, true, int64_t{1});
        const auto code = al_cat(ann, vfn, "() ->\n    ", istr, ".\n\n");
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          al_cons(code, fn_acc),
          top_acc
        );
      } else if (al_truthy(xar_trait_form_p(f))) {
        const auto tdecl = xar_erl_render_trait(f, env, stbl, doc, annotate);
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          al_cons(tdecl, type_acc),
          fn_acc,
          top_acc
        );
      } else if (al_truthy(xar_impl_form_p(f))) {
        const auto code = xar_erl_render_impl(f, env, stbl, doc, annotate);
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          al_cons(code, fn_acc),
          top_acc
        );
      } else if (al_equal(hn, "export")) {
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          fn_acc,
          top_acc
        );
      } else if (al_equal(hn, "extern-c")) {
        const auto code = al_cat(doc, xar_render_extern_c(f, xar_env_empty_s("erl", stbl), "erl"));
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          al_cons(code, fn_acc),
          top_acc
        );
      } else if (al_equal(hn, "export-c")) {
        const auto code = al_cat(doc, xar_render_export_c(f, xar_env_empty_s("erl", stbl), "erl"));
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          al_cons(code, fn_acc),
          top_acc
        );
      } else if (al_equal(hn, "import")) {
        const auto env2 = xar_erl_env_apply_import(env, f, stbl);
        return xar_erl_render_forms_loop(
          rem,
          env2,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          fn_acc,
          top_acc
        );
      } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mraw = al_str(al_head(al_tail(f)));
        const auto mlow = al_string_downcase(mraw);
        const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
        const auto pcpfx = al_if(al_equal(pos_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return al_cat(pos_pfx, al_str(idx), ":"); });
        const auto mhdr = al_cat(doc, "% module ", xar_sanitize_comment(mraw, nullptr), "\n\n");
        const auto menv = xar_erl_env_with_mod(env, mlow, AlMap{}, AlMap{});
        const auto [r1, t1, f1, top1] = xar_erl_render_forms_loop(
          al_tail(al_tail(f)),
          menv,
          stbl,
          docs,
          cpfx,
          pcpfx,
          int64_t{0},
          annotate,
          rec_acc,
          type_acc,
          al_cons(mhdr, fn_acc),
          top_acc
        );
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          r1,
          t1,
          f1,
          top1
        );
      } else {
        return xar_erl_render_forms_loop(
          rem,
          env,
          stbl,
          docs,
          doc_pfx,
          pos_pfx,
          nidx,
          annotate,
          rec_acc,
          type_acc,
          fn_acc,
          al_cons(f, top_acc)
        );
      }
    }
  }
}

/// Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`).
[[nodiscard]] AlVal xar_erl_helpers_used(auto body) {
  const auto u0 = xar_list_to_set(xar_helpers_used_loop(xar_erl_helper_names(), body, nullptr));
  const auto u1 = al_if(al_has(u0, "al_assert"), [&]() { return al_put(u0, "al_truthy", true); }, [&]() { return u0; });
  const auto u2 = al_if(al_has(u1, "al_f64"), [&]() { return al_put(u1, "al_int", true); }, [&]() { return u1; });
  return u2;
}

/// Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module.
[[nodiscard]] AlVal xar_erl_render_helpers(auto body) {
  const auto used = xar_erl_helpers_used(body);
  if (al_list_empty(al_map_keys(used))) {
    return "";
  } else {
    return al_cat("%% Alien semantics helpers\n\n", xar_cge_m_prelude(
      used,
      "al_truthy"("al_truthy(nil) -> false;\n", "al_truthy(false) -> false;\n", "al_truthy(_) -> true.\n\n"),
      "al_assert"("al_assert(Cond, Kind) ->\n", "    case al_truthy(Cond) of\n", "        true -> ok;\n", "        false -> erlang:error({contract_failed, Kind})\n", "    end.\n\n"),
      "al_div"("al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n", "    Q = A div B,\n", "    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n", "        true -> Q - 1;\n", "        false -> Q\n", "    end;\n", "al_div(A, B) when is_float(A), is_float(B) ->\n", "    A / B.\n\n"),
      "al_mod"("al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n", "    M = A rem B,\n", "    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n", "        true -> M + B;\n", "        false -> M\n", "    end.\n\n"),
      "al_wrap"("al_wrap(X) when is_integer(X) ->\n", "    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n"),
      "al_equal"("al_equal(A, B) -> A =:= B.\n\n"),
      "al_eq"("al_eq(A, B) -> A =:= B.\n\n"),
      "al_vec"("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
      "al_at"("al_at(nil, _) -> nil;\n", "al_at({al_vec, L}, I) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    lists:nth(K + 1, L);\n", "al_at(L, I) when is_list(L) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    lists:nth(K + 1, L).\n\n"),
      "al_map_get_or"("al_map_get_or(M, K, D) when is_map(M) ->\n", "    case maps:find(K, M) of\n", "        {ok, V} -> V;\n", "        error -> D\n", "    end;\n", "al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n"),
      "al_map_fold"("al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n", "    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n", "al_map_fold(_, _, _) -> erlang:error(badarg).\n\n"),
      "al_vec_get_or"("al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    case K >= 0 andalso K < Len of\n", "        true -> lists:nth(K + 1, L);\n", "        false -> D\n", "    end;\n", "al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n"),
      "al_list_head_or"("al_list_head_or(nil, D) -> D;\n", "al_list_head_or([], D) -> D;\n", "al_list_head_or([H | _], _) -> H;\n", "al_list_head_or(_, _) -> erlang:error(badarg).\n\n"),
      "al_try_parse_lisp"("al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n", "al_try_parse_lisp(_) -> erlang:error(badarg).\n\n"),
      "al_put"("al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n", "al_put({al_vec, L}, I, V) ->\n", "    Len = length(L),\n", "    K = case I < 0 of true -> Len + I; false -> I end,\n", "    {Prefix, [_ | Suffix]} = lists:split(K, L),\n", "    {al_vec, Prefix ++ [V | Suffix]}.\n\n"),
      "al_len"("al_len(nil) -> 0;\n", "al_len({al_vec, L}) -> length(L);\n", "al_len(M) when is_map(M) -> map_size(M);\n", "al_len(L) when is_list(L) -> length(L);\n", "al_len(B) when is_binary(B) -> byte_size(B).\n\n"),
      "al_sub"("al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n", "al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n"),
      "al_nth"("al_nth(I, L) when is_list(L), I >= 0 ->\n", "    case I < length(L) of\n", "        true -> lists:nth(I + 1, L);\n", "        false -> nil\n", "    end;\n", "al_nth(_, _) -> nil.\n\n"),
      "al_cons"("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
      "al_car"("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
      "al_cdr"("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
      "al_str"("al_str(X) when is_integer(X) -> integer_to_list(X);\n", "al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n", "al_str(X) when is_atom(X) -> atom_to_list(X);\n", "al_str(X) when is_list(X) -> X;\n", "al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n"),
      "al_int"("al_int(X) when is_integer(X) -> X;\n", "al_int(X) when is_float(X) -> trunc(X);\n", "al_int(S) when is_list(S) ->\n", "    case string:to_integer(string:trim(S, leading)) of\n", "        {N, _} when is_integer(N) -> N;\n", "        _ -> 0\n", "    end.\n\n"),
      "al_f64"("al_f64(X) when is_float(X) -> X;\n", "al_f64(X) when is_integer(X) ->\n", "    try float(X)\n", "    catch\n", "        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n", "        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n", "    end;\n", "al_f64(S) when is_list(S) ->\n", "    case string:to_float(S) of\n", "        {F, _} when is_float(F) -> F;\n", "        _ -> al_f64(al_int(S))\n", "    end.\n\n"),
      "al_f64_trunc"("al_f64_trunc(X) when X == 0.0 -> X;\n", "al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n", "al_f64_trunc(X) -> math:floor(X).\n\n"),
      "al_sym"("al_sym(S) when is_list(S) -> list_to_atom(S);\n", "al_sym(A) when is_atom(A) -> A.\n\n"),
      "al_vec_sum"("al_vec_sum({al_vec, L}) -> lists:sum(L);\n", "al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n"),
      "al_apply"("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
      "al_future"("al_future(Thunk) ->\n", "    Ref = make_ref(),\n", "    Parent = self(),\n", "    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n", "    {al_future, Ref}.\n\n"),
      "al_force"("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
      "al_try"("al_try(Thunk) ->\n", "    try {al_vec, [ok, Thunk()]}\n", "    catch _:Reason -> {al_vec, [err, Reason]}\n", "    end.\n\n"),
      "al_while"("al_while(Cond, Body) ->\n", "    case Cond() of\n", "        true -> Body(), al_while(Cond, Body);\n", "        false -> nil\n", "    end.\n\n"),
      "al_pairp"("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
      "al_null"("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
      "al_vecp"("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
      "al_futurep"("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n")
    ));
  }
}

/// Render the parameter types of a trait method header for an Erlang callback comment.
[[nodiscard]] std::string xar_erl_trait_ptys(auto params, auto env, auto stbl, auto tpset, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [_ps, has_ty, ty] = xar_split_typed_item(al_head(params));
    return xar_erl_trait_ptys(
      al_tail(params),
      env,
      stbl,
      tpset,
      al_cons(al_if(al_truthy(has_ty), [&]() { return xar_erl_render_type(ty, env, stbl, tpset); }, [&]() { return "any()"; }), acc)
    );
  }
}

/// Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets.
[[nodiscard]] std::string xar_erl_trait_callbacks(auto ms, auto env, auto stbl, auto kw, auto tpset, XarStrlist acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    return xar_erl_trait_callbacks(
      al_tail(ms),
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("% -callback ", xar_erl_flat_fn_name(mraw, xar_erl_env_curmod(env), kw, stbl), "(", xar_erl_trait_ptys(params, env, stbl, tpset, nullptr), ") -> ", al_if(al_truthy(has_ret), [&]() { return xar_erl_render_type(ret, env, stbl, tpset); }, [&]() { return "any()"; }), ".\n"), acc)
    );
  }
}

/// Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
/// since the dispatch itself is resolved before any Erlang code exists.
[[nodiscard]] AlVal xar_erl_render_trait(auto f, auto env, auto stbl, auto doc, auto annotate) {
  if (al_truthy(xar_t15_trait_p(f))) {
    return xar_t15_erl_render_trait(f, env, stbl, doc, annotate);
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_erl_env_kw(env);
    const auto cm = xar_erl_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_raw(
      traw,
      cm,
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env),
      stbl
    );
    const auto tbase = al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
    const auto tname = al_if(((!al_is_null(cm)) && (!(al_truthy(xar_erl_is_single_mod_p(cm, stbl))))), [&]() { return al_cat(xar_erl_mod_atom(cm, kw), "__", tbase); }, [&]() { return tbase; });
    const auto tpset = al_if(al_equal(tyvar, ""), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(al_list(tyvar), AlMap{}); });
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(f); }, [&]() { return ""; });
    return al_cat(doc, ann, "% ", xar_sanitize_comment(xar_trait_note(tname), nullptr), "\n", xar_t18b_trait_eff_comment(f, "% "), xar_erl_trait_supers_note(f, tname, stbl), xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, nullptr), xar_erl_trait_defaults_note(f, kw, stbl), "\n");
  }
}

/// Comment recording a trait's supertraits: every impl of the trait also implements each of them.
[[nodiscard]] std::string xar_erl_trait_supers_note(auto f, std::string tname, auto stbl) {
  const auto sups = xar_map_list(
    xar_trait_super_raws(f),
    [=](auto r) -> AlVal {
      return al_map_get_or(stbl, al_cat("__trait_pascal_", al_string_downcase(r)), r);
    }
  );
  if (al_is_null(sups)) {
    return "";
  } else {
    return al_cat("% Supertraits: ", al_string_join(sups, ", "), " (every ", tname, " impl also implements each).\n");
  }
}

/// Comment marking a trait's default methods as optional callbacks and naming the shared default
/// function an impl that omits one falls back to.
[[nodiscard]] std::string xar_erl_trait_defaults_note(auto f, auto kw, auto stbl) {
  const auto ds = xar_trait_defaults(f);
  if (al_is_null(ds)) {
    return "";
  } else {
    const auto [traw, _tv] = xar_trait_hdr(f);
    const auto tlow = al_string_downcase(traw);
    const auto arity = [=](auto d) -> AlVal {
      return al_str(xar_proper_list_len(xar_strip_rest_marker(al_head(al_tail(al_tail(d))), nullptr)));
    };
    const auto opts = xar_map_list(
      ds,
      [=](auto d) -> AlVal {
        return al_cat(xar_erl_flat_fn_name(al_str(al_head(al_tail(d))), nullptr, kw, stbl), "/", arity(d));
      }
    );
    const auto dfl = xar_map_list(
      ds,
      [=](auto d) -> AlVal {
        return al_cat(xar_erl_flat_fn_name(
          al_str(xar_trait_default_ref(f, al_string_downcase(al_str(al_head(al_tail(d)))))),
          nullptr,
          kw,
          stbl
        ), "/", arity(d));
      }
    );
    return al_cat("% -optional_callbacks([", al_string_join(opts, ", "), "]).\n", "% Defaults: an impl omitting a method falls back to ", al_string_join(dfl, ", "), ".\n");
  }
}

/// Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
/// `(f64-vec 4)` stay disjoint regardless of impl declaration order.
[[nodiscard]] std::string xar_erl_vec_elem_guard(std::string base, std::string vn, std::string elem) {
  if (al_equal(elem, "f64")) {
    return al_cat(base, ", (element(2, ", vn, ") =:= [] orelse is_float(hd(element(2, ", vn, "))))");
  } else if (al_equal(elem, "i64")) {
    return al_cat(base, ", (element(2, ", vn, ") =:= [] orelse is_integer(hd(element(2, ", vn, "))))");
  } else if (al_equal(elem, "bool")) {
    return al_cat(base, ", (element(2, ", vn, ") =:= [] orelse is_boolean(hd(element(2, ", vn, "))) orelse hd(element(2, ", vn, ")) =:= nil)");
  } else if (al_equal(elem, "str")) {
    return al_cat(base, ", (element(2, ", vn, ") =:= [] orelse is_list(hd(element(2, ", vn, "))))");
  } else {
    return base;
  }
}

/// Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
/// ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
[[nodiscard]] AlVal xar_erl_impl_resolve_tkey(std::string tlab, auto env, auto stbl) {
  if (al_is_null(stbl) || (al_len(tlab) == int64_t{0})) {
    return nullptr;
  } else {
    const auto n = al_len(tlab);
    const auto sl = xar_last_slash_loop(tlab, int64_t{0}, n, int64_t{-1});
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(tlab, int64_t{0}, sl));
      const auto meml = al_string_downcase(al_sub(tlab, al_fx_add(sl, int64_t{1}), n));
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_erl_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      const auto qk = al_cat(tm, "/", meml);
      if (al_has(stbl, al_cat("__is_struct_", qk)) || al_has(stbl, al_cat("__adt_vraws_", qk))) {
        return qk;
      } else {
        return nullptr;
      }
    } else {
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_erl_env_curmod(env); });
      const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_erl_env_unqual(env); });
      const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, tlab); });
      const auto ck = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_cat(cm, "/", tlab); });
      const auto uk = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_cat(tm, "/", tlab); });
      if ((!al_is_null(ck)) &&
        (al_has(stbl, al_cat("__is_struct_", ck)) || al_has(stbl, al_cat("__adt_vraws_", ck)))) {
        return ck;
      } else if ((!al_is_null(uk)) &&
        (al_has(stbl, al_cat("__is_struct_", uk)) || al_has(stbl, al_cat("__adt_vraws_", uk)))) {
        return uk;
      } else if (al_has(stbl, al_cat("__is_struct_", tlab)) || al_has(stbl, al_cat("__adt_vraws_", tlab))) {
        return tlab;
      } else {
        return nullptr;
      }
    }
  }
}

/// Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard.
[[nodiscard]] AlVal xar_erl_adt_tag_checks(auto vraws, std::string vn, auto kw, auto acc) {
  if (!al_is_pair(vraws)) {
    return al_reverse(acc);
  } else {
    const auto tag = xar_erl_adt_tag(al_head(vraws), kw);
    return xar_erl_adt_tag_checks(
      al_tail(vraws),
      vn,
      kw,
      al_cons(al_cat("element(1, ", vn, ") =:= ", tag), acc)
    );
  }
}

/// Compute the Erlang record atom for a resolved struct key (`point` or `m/point`).
[[nodiscard]] std::string xar_erl_struct_key_atom(std::string tkey, auto kw, auto stbl) {
  const auto sl = xar_last_slash_loop(tkey, int64_t{0}, al_len(tkey), int64_t{-1});
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < al_len(tkey)) &&
    al_truthy(xar_mod_has_type_p(
      al_sub(tkey, int64_t{0}, sl),
      al_sub(tkey, al_fx_add(sl, int64_t{1}), al_len(tkey)),
      stbl
    ))) {
    return xar_erl_flat_fn_name(
      al_sub(tkey, al_fx_add(sl, int64_t{1}), al_len(tkey)),
      al_sub(tkey, int64_t{0}, sl),
      kw,
      stbl
    );
  } else {
    return xar_erl_flat_fn_name(tkey, nullptr, kw, stbl);
  }
}

/// Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
/// non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
/// when the type has no cheap guard and becomes the catch-all.
[[nodiscard]] std::string xar_erl_type_guard(auto ty, std::string vn, auto env, auto stbl) {
  const auto tlab = xar_ty_head_label(ty);
  const auto vlen = xar_ty_sized_len(ty);
  const auto elem = xar_ty_elem_head(ty);
  const auto kw = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_erl_env_kw(env); });
  const auto tkey = xar_erl_impl_resolve_tkey(tlab, env, stbl);
  const auto vraws = al_if(al_is_null(tkey), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__adt_vraws_", tkey)); });
  const auto is_struct = ((!al_is_null(tkey)) && al_has(stbl, al_cat("__is_struct_", tkey)));
  if (al_truthy(xar_str_eq2(tlab, "i64", "int"))) {
    return al_cat("is_integer(", vn, ")");
  } else if (al_truthy(xar_str_eq2(tlab, "num", "number"))) {
    return al_cat("is_number(", vn, ")");
  } else if (al_equal(tlab, "f64")) {
    return al_cat("is_float(", vn, ")");
  } else if (al_equal(tlab, "bool")) {
    return al_cat("(is_boolean(", vn, ") orelse ", vn, " =:= nil)");
  } else if (al_equal(tlab, "f64-vec") || al_equal(tlab, "f32-vec")) {
    const auto base = al_cat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
    const auto lchk = al_if((vlen >= int64_t{0}), [&]() { return al_cat(", length(element(2, ", vn, ")) =:= ", al_str(vlen)); }, [&]() { return ""; });
    return xar_erl_vec_elem_guard(al_cat(base, lchk), vn, "f64");
  } else if (al_equal(tlab, "i64-vec") || al_equal(tlab, "i32-vec") || al_equal(tlab, "u8-vec")) {
    const auto base = al_cat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
    const auto lchk = al_if((vlen >= int64_t{0}), [&]() { return al_cat(", length(element(2, ", vn, ")) =:= ", al_str(vlen)); }, [&]() { return ""; });
    return xar_erl_vec_elem_guard(al_cat(base, lchk), vn, "i64");
  } else if (al_equal(tlab, "vec") || al_equal(tlab, "pvec")) {
    const auto base = al_cat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
    const auto lchk = al_if((vlen >= int64_t{0}), [&]() { return al_cat(", length(element(2, ", vn, ")) =:= ", al_str(vlen)); }, [&]() { return ""; });
    return xar_erl_vec_elem_guard(al_cat(base, lchk), vn, elem);
  } else if (al_equal(tlab, "str") || al_equal(tlab, "list")) {
    return al_cat("is_list(", vn, ")");
  } else if (al_equal(tlab, "sym")) {
    return al_cat("is_atom(", vn, ") andalso not is_boolean(", vn, ") andalso ", vn, " =/= nil");
  } else if (al_equal(tlab, "map")) {
    return al_cat("is_map(", vn, ")");
  } else if (al_truthy(is_struct)) {
    const auto rname = xar_erl_struct_key_atom(tkey, kw, stbl);
    return al_cat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, element(1, ", vn, ") =:= ", rname);
  } else if (!al_is_null(vraws)) {
    const auto chks = xar_erl_adt_tag_checks(vraws, vn, kw, nullptr);
    if (al_is_null(chks)) {
      return "";
    } else if (al_is_null(al_tail(chks))) {
      return al_cat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, ", al_head(chks));
    } else {
      return al_cat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, (", al_string_join(chks, " orelse "), ")");
    }
  } else {
    return "";
  }
}

/// Split Erlang impl records into those with a guard and those without, resolving each impl's target
/// type in its own module scope so the unguarded catch-all lands last.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_split_guarded(auto recs, std::string vn, auto env, auto stbl, auto acc_g, auto acc_u) {
  if (al_is_null(recs)) {
    return std::make_tuple(al_reverse(acc_g), al_reverse(acc_u));
  } else {
    const auto rec = al_head(recs);
    const auto ienv = xar_erl_env_with_mod(
      env,
      xar_impl_rec_mod(rec),
      xar_impl_rec_al(rec),
      xar_impl_rec_uq(rec)
    );
    const auto [_tr, ty] = xar_impl_hdr(xar_impl_rec_form(rec));
    if (al_len(xar_erl_type_guard(ty, vn, ienv, stbl)) == int64_t{0}) {
      return xar_erl_split_guarded(al_tail(recs), vn, env, stbl, acc_g, al_cons(rec, acc_u));
    } else {
      return xar_erl_split_guarded(al_tail(recs), vn, env, stbl, al_cons(rec, acc_g), acc_u);
    }
  }
}

/// Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
/// impls it subsumes), then the single catch-all clause.
[[nodiscard]] AlVal xar_erl_order_impls(auto recs, std::string vn, auto env, auto stbl) {
  const auto [g, u] = xar_erl_split_guarded(recs, vn, env, stbl, nullptr, nullptr);
  const auto g2 = xar_num_impls_last(
    g,
    [=](auto r) -> AlVal {
      const auto [_tr, ty] = xar_impl_hdr(xar_impl_rec_form(r));
      return xar_ty_head_label(ty);
    }
  );
  if (al_is_null(u)) {
    return g2;
  } else {
    return xar_append_fast(g2, al_list(al_head(u)));
  }
}

/// Erlang variable names of a parameter list, the arguments a dispatch clause threads through.
[[nodiscard]] XarStrlist xar_erl_param_vars(auto params, XarStrlist acc) {
  if (!al_is_pair(params)) {
    return al_reverse(acc);
  } else {
    const auto [psym, _ht, _ty] = xar_split_typed_item(al_head(params));
    return xar_erl_param_vars(al_tail(params), al_cons(xar_erl_var_base(al_str(psym)), acc));
  }
}

/// Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
/// and helper function in that impl's own module scope.
[[nodiscard]] std::string xar_erl_dispatch_clauses(std::string nm, std::string tkey, std::string mlow, auto recs, XarStrlist vars, std::string vn, auto env, auto kw, auto stbl, XarStrlist acc) {
  if (al_is_null(recs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rec = al_head(recs);
    const auto f = xar_impl_rec_form(rec);
    const auto imod = xar_impl_rec_mod(rec);
    const auto ienv = xar_erl_env_with_mod(env, imod, xar_impl_rec_al(rec), xar_impl_rec_uq(rec));
    const auto [_traw, ty] = xar_impl_hdr(f);
    const auto last = al_is_null(al_tail(recs));
    const auto g = al_if(al_truthy(last), [&]() { return ""; }, [&]() { return xar_erl_type_guard(ty, vn, ienv, stbl); });
    const auto call = al_cat(xar_erl_flat_fn_name(
      al_cat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow),
      imod,
      kw,
      stbl
    ), "(", al_string_join(vars, ", "), ")");
    const auto head = al_cat(nm, "(", al_string_join(vars, ", "), ")", al_if((al_len(g) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" when ", g); }), " ->\n    ", call, (al_truthy(last) ? ".\n\n" : ";\n"));
    return xar_erl_dispatch_clauses(
      nm,
      tkey,
      mlow,
      al_tail(recs),
      vars,
      vn,
      env,
      kw,
      stbl,
      al_cons(head, acc)
    );
  }
}

/// Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module.
[[nodiscard]] std::string xar_erl_trait_dispatchers(auto mlows, std::string tkey, auto recs, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(mlows)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto kw = xar_erl_env_kw(env);
    const auto defs = xar_filter(
      recs,
      [=](auto r) -> AlVal {
        return xar_impl_has_member_p(xar_impl_rec_form(r), mlow);
      }
    );
    return xar_erl_trait_dispatchers(
      al_tail(mlows),
      tkey,
      recs,
      env,
      stbl,
      [&]() -> AlVal {
        if (al_is_null(defs) ||
          al_is_null(al_tail(defs)) ||
          (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))) {
          return acc;
        } else {
          const auto d = al_head(xar_filter(
            xar_impl_members(xar_impl_rec_form(al_head(defs))),
            [=](auto m) -> AlVal {
              return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
            }
          ));
          const auto [params, _hr, _rt] = xar_def_sig_parts(d);
          const auto vars = xar_erl_param_vars(params, nullptr);
          const auto didx = xar_trait_dispatch_idx(mlow, xar_trait_form_of(tkey, stbl));
          const auto vn = al_if(((didx < int64_t{0}) || (didx >= xar_proper_list_len(vars))), [&]() { return ""; }, [&]() { return al_nth(didx, vars); });
          const auto ordered = al_if(al_equal(vn, ""), [&]() { return al_list(al_head(defs)); }, [&]() { return xar_erl_order_impls(defs, vn, env, stbl); });
          return al_cons(al_cat("% ", xar_sanitize_comment(
            al_cat("Alien resolves trait method ", mlow, " statically; this view dispatches on the implementing argument."),
            nullptr
          ), "\n", xar_erl_dispatch_clauses(
            xar_erl_flat_fn_name(mlow, tmod, kw, stbl),
            tkey,
            mlow,
            ordered,
            vars,
            [&]() -> AlVal {
              if (al_equal(vn, "")) {
                if (al_is_null(vars)) {
                  return "X";
                } else {
                  return al_head(vars);
                }
              } else {
                return vn;
              }
            }(),
            env,
            kw,
            stbl,
            nullptr
          )), acc);
        }
      }()
    );
  }
}

/// Render every definition one impl expands to with the ordinary Erlang function renderer.
[[nodiscard]] std::string xar_erl_render_impl_defs(auto ds, auto env, auto stbl, auto annotate, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_erl_render_impl_defs(
      al_tail(ds),
      env,
      stbl,
      annotate,
      al_cons(xar_erl_render_defun(
        al_head(ds),
        nullptr,
        nullptr,
        env,
        stbl,
        "",
        al_and(annotate, [&]() -> AlVal { return (!(xar_erl_stub_def_p(al_head(ds), stbl))); })
      ), acc)
    );
  }
}

/// True when an expanded impl member is a synthesized default stub (named after one of its impl's
/// inherited defaults), which `--annotate` must not present as user source.
[[nodiscard]] bool xar_erl_stub_def_p(auto d, auto stbl) {
  const auto nm = al_string_downcase(xar_impl_member_name(d));
  return al_truthy(al_map_get_or(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), al_cat("__stub_def_", nm), nullptr));
}

/// Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
/// last impl, the monomorphic forwarders under the trait's declaring module.
[[nodiscard]] AlVal xar_erl_render_impl(auto f, auto env, auto stbl, auto doc, auto annotate) {
  if (al_truthy(xar_t15_impl_p(f, env, stbl))) {
    const auto cm = xar_erl_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_raw(
      al_str(xar_t15_impl_trait(f)),
      cm,
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env),
      stbl
    );
    const auto recs = xar_trait_impl_recs(tkey, stbl);
    const auto ddisp = al_if(al_truthy(xar_impl_is_last_rec_p(f, cm, recs)), [&]() { return xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl); }, [&]() { return ""; });
    return al_cat(xar_t15_erl_render_impl(f, env, stbl, doc, annotate), ddisp);
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto cm = xar_erl_env_curmod(env);
    const auto kw = xar_erl_env_kw(env);
    const auto tkey = xar_resolve_trait_key_raw(
      traw,
      cm,
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env),
      stbl
    );
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto tbase = al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
    const auto tname = al_if(((!al_is_null(tmod)) && (!(al_truthy(xar_erl_is_single_mod_p(tmod, stbl))))), [&]() { return al_cat(xar_erl_mod_atom(tmod, kw), "__", tbase); }, [&]() { return tbase; });
    const auto recs = xar_trait_impl_recs(tkey, stbl);
    const auto impls = xar_trait_impls(tkey, stbl);
    const auto is_last = xar_impl_is_last_rec_p(f, cm, recs);
    const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(f); }, [&]() { return ""; });
    const auto mems = xar_impl_renamed_members_in(f, tkey, cm);
    const auto fwds = al_if(al_truthy(is_last), [&]() { return xar_trait_forwarder_defs(tkey, stbl); }, [&]() { return nullptr; });
    const auto fwd_env = xar_erl_env_with_mod(env, tmod, xar_erl_env_aliases(env), xar_erl_env_unqual(env));
    const auto disp = [&]() -> AlVal {
      if (al_truthy(is_last)) {
        return xar_erl_trait_dispatchers(
          xar_trait_method_lows(xar_trait_form_of(tkey, stbl), impls),
          tkey,
          recs,
          env,
          stbl,
          nullptr
        );
      } else {
        return "";
      }
    }();
    const auto ddisp = al_if(al_truthy(is_last), [&]() { return xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl); }, [&]() { return ""; });
    return al_cat(doc, ann, "% ", xar_sanitize_comment(
      al_cat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"),
      nullptr
    ), "\n", xar_erl_render_impl_defs(mems, env, stbl, annotate, nullptr), xar_erl_render_impl_defs(fwds, fwd_env, stbl, annotate, nullptr), disp, ddisp);
  }
}

/// Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
/// single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_erl_program_docs(auto forms0, auto annotate, auto cases, auto docs) {
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto [forms, info] = xar_t11_prepare(forms0, "erl");
    const auto stats = xar_prescan_with_cases(forms, cases);
    const auto df = al_at_c<0>(stats);
    const auto st = al_at_c<1>(stats);
    const auto ef = al_at_c<2>(stats);
    const auto kw = xar_erl_build_mangle(forms, al_at_c<7>(stats));
    const auto smod = xar_erl_single_mod(forms);
    const auto stbl0 = al_put(al_at_c<7>(stats), "__kw_erl", kw);
    const auto stbl = al_if(al_is_null(smod), [&]() { return stbl0; }, [&]() { return al_put(stbl0, "__erl_single_mod", smod); });
    const auto mod_name = al_if(al_is_null(smod), [&]() { return "alien_mod"; }, [&]() { return xar_erl_mod_atom(smod, kw); });
    const auto eff = xar_format_effects(stats);
    const auto banner = al_cat("% [Alien pure view (erlang) | ", al_str(df), " fns, ", al_str(st), " structs | ", al_str(ef), " effectful]\n", al_if(al_is_null(eff), [&]() { return ""; }, [&]() { return al_cat("% effects: ", eff, "\n"); }));
    const auto [funs, vars, exps] = xar_erl_collect_funs_loop(
      forms,
      nullptr,
      xar_mod_ctx_empty(nullptr),
      kw,
      stbl,
      AlMap{},
      AlMap{},
      nullptr,
      AlMap{}
    );
    const auto env0 = xar_erl_env_make(AlMap{}, AlMap{}, kw, nullptr, AlMap{}, AlMap{}, funs, vars);
    const auto [ta_entries, ta_seen] = xar_erl_collect_type_aliases_loop(
      forms,
      env0,
      stbl,
      "t:",
      int64_t{0},
      xar_erl_builtin_type_set(),
      AlMap{},
      nullptr
    );
    const auto safe_keys = xar_erl_compute_safe_types(ta_entries, stbl, ta_seen);
    const auto [safe_pos, exp_types] = xar_erl_finalize_safe_types(ta_entries, safe_keys, AlMap{}, nullptr);
    const auto stbl2 = al_put(stbl, "__erl_safe_pos", safe_pos);
    const auto [rec_acc, type_acc, fn_acc, top_acc] = xar_erl_render_forms_loop(
      forms,
      env0,
      stbl2,
      docs,
      "t:",
      "t:",
      int64_t{0},
      annotate,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto top_exprs = al_reverse(top_acc);
    const auto top_fn = [&]() -> AlVal {
      if (al_is_null(top_exprs)) {
        return "";
      } else {
        const auto [tb, _u] = xar_erl_render_body(top_exprs, env0, stbl2, true, int64_t{1});
        return al_cat("al_toplevel() ->\n    ", tb, ".\n\n");
      }
    }();
    const auto exps_all = al_if(al_is_null(top_exprs), [&]() { return exps; }, [&]() { return xar_append_fast(exps, al_list("al_toplevel/0")); });
    const auto exp_type_line = al_if(al_is_null(exp_types), [&]() { return ""; }, [&]() { return al_cat("-export_type([", al_string_join(exp_types, ", "), "]).\n"); });
    const auto mod_hdr = al_cat("-module(", mod_name, ").\n", al_if(al_is_null(exps_all), [&]() { return "-export([]).\n"; }, [&]() { return al_cat("-export([", al_string_join(exps_all, ", "), "]).\n"); }), exp_type_line, "\n");
    const auto rec_str = al_bytes_concat(al_reverse(rec_acc));
    const auto type_str = al_bytes_concat(al_reverse(type_acc));
    const auto fn_str = al_cat(al_bytes_concat(al_reverse(fn_acc)), top_fn);
    const auto helper_str = al_cat(xar_erl_render_helpers(fn_str), xar_t11_erl_num_helpers(info), xar_t21_erl_prelude(fn_str));
    const auto out = xar_go_fix_utf8(al_cat(banner, mod_hdr, rec_str, type_str, fn_str, helper_str));
    return std::vector<AlVal>{out, df, st, ef, xar_count_lines(out)};
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

/// Render parsed Alien forms to Erlang without raw-source docblocks.
[[nodiscard]] AlVal xar_render_erl_program(auto forms, auto annotate, auto cases) {
  return xar_render_erl_program_docs(forms, annotate, cases, AlMap{});
}

