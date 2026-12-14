// [Alien pure view (cpp) | 168 fns, 0 structs | 0 effectful]
// effects: pmap=2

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_uq_eval(auto expr, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_form(auto hn, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_let(auto bnds, auto body, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_letstar(auto bnds, auto body, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_if(auto args, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_cond(auto cls, auto env, auto tdead, auto rootuids, auto accdead, auto accval, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_case(auto args, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_andor(auto isand, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_setq(auto args, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_fn_args(auto args, auto idx, auto pu, auto fname, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_collect_ro_borrows(auto args, auto env, auto acc);
[[nodiscard]] AlVal xa_uq_eval_ro_args_loop(auto args, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_ro_args(auto args0, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_eval_call(auto hn, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_apply_vec_p(auto bhn, auto args, auto env, auto state);
[[nodiscard]] AlVal xa_uq_eval_upd(auto hn, auto args, auto argc, auto tidx, auto env, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_cont(auto val, auto dead, auto uid, auto kstk, auto state);
[[nodiscard]] AlVal xa_uq_cont2(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state);
[[nodiscard]] AlVal xa_uq_cont3(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state);
[[nodiscard]] AlVal xa_uq_cont4(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state);
[[nodiscard]] AlVal xa_uq_bind_let_list(auto pairs, auto vars, auto ld, auto ad, auto uid);
[[nodiscard]] AlVal xa_uq_mentions_loop(auto stk, auto sm, auto lm);
[[nodiscard]] AlVal xa_uq_build_tbl(auto funs, auto utbl, auto globs);
[[nodiscard]] AlVal xa_uq_scan_exprs_p(auto stk);
[[nodiscard]] AlVal xa_rstl_mk_call(auto shape, auto args, auto k);
[[nodiscard]] AlVal xa_rstl_lambda(auto e, auto rmap, auto kstk);
[[nodiscard]] AlVal xa_nth_cdr_safe(auto n, auto xs);
[[nodiscard]] AlVal xa_rstl_init_ridx(auto e);
[[nodiscard]] AlVal xa_rstl_init(auto e, auto rmap, auto kstk);
[[nodiscard]] AlVal xa_rstl_expr(auto e, auto rmap, auto kstk);
[[nodiscard]] AlVal xa_rstl_form(auto hd, auto hn, auto args, auto rmap, auto kstk);
[[nodiscard]] AlVal xa_rstl_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_rstl_has_rest_qq(auto e, auto qs, auto stk);
[[nodiscard]] AlVal xa_rstl_has_rest_case(auto cls, auto stk);
[[nodiscard]] AlVal xa_rstl_push_forms(auto xs, auto stk);
[[nodiscard]] AlVal xa_rstl_has_rest_spine(auto e, auto stk);
[[nodiscard]] AlVal xa_rstl_datum_form_p(auto e);

/// Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
/// (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
[[nodiscard]] AlVal xa_fncap_init_cands(auto names, auto fncaps, auto funs, auto info, auto globs, auto stypes, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto rec = xa_sb_get_val(fn, info);
    if (al_is_null(rec) ||
      al_is_null(al_nth(int64_t{1}, rec)) ||
      al_truthy(xa_fncap_targs_has_dyn_p(al_nth(int64_t{10}, rec)))) {
      return xa_fncap_init_cands(al_tail(names), fncaps, funs, info, globs, stypes, acc);
    } else {
      const auto chit = xa_sb_get(fn, fncaps);
      const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
      const auto dcaps = al_if(al_is_null(cspec), [&]() { return nullptr; }, [&]() { return al_head(cspec); });
      const auto hasdyn = xa_str_in_list_p("dyn", dcaps);
      if (al_truthy(hasdyn)) {
        return xa_fncap_init_cands(al_tail(names), fncaps, funs, info, globs, stypes, acc);
      } else {
        const auto frec = xa_sb_get_val(fn, funs);
        if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
          return xa_fncap_init_cands(al_tail(names), fncaps, funs, info, globs, stypes, acc);
        } else {
          const auto pnames = xa_pure_param_names(al_nth(int64_t{2}, frec), nullptr);
          const auto pmap = xa_fncap_param_idx_map(pnames, int64_t{0}, nullptr);
          const auto pidxs = xa_fncap_param_ind_loop(
            xa_push_exprs_with(nullptr, nullptr, al_nth(int64_t{3}, frec)),
            pmap,
            pnames,
            funs,
            info,
            globs,
            stypes,
            nullptr
          );
          if (al_eq(pidxs, al_sym("bad")) || al_is_null(pidxs)) {
            return xa_fncap_init_cands(al_tail(names), fncaps, funs, info, globs, stypes, acc);
          } else {
            return xa_fncap_init_cands(
              al_tail(names),
              fncaps,
              funs,
              info,
              globs,
              stypes,
              xa_sb_put(fn, al_cons(true, pidxs), acc)
            );
          }
        }
      }
    }
  }
}

/// Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack.
[[nodiscard]] AlVal xa_fncap_s_push(auto exprs, auto sh, auto all_lex, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else {
    return xa_fncap_s_push(
      al_tail(exprs),
      sh,
      all_lex,
      al_cons(al_list(al_head(exprs), sh, all_lex), stk)
    );
  }
}

/// Pushes `let` RHS expressions onto the call-site verification stack.
[[nodiscard]] AlVal xa_fncap_s_push_let_rhss(auto bnds, auto sh, auto all_lex, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_list(al_nth(int64_t{1}, b), sh, all_lex), stk); }, [&]() { return stk; });
    return xa_fncap_s_push_let_rhss(al_tail(bnds), sh, all_lex, s1);
  }
}

/// Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`.
[[nodiscard]] AlVal xa_fncap_s_push_letstar(auto bnds, auto sh, auto all_lex, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(al_cons(sh, all_lex), stk);
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_list(al_nth(int64_t{1}, b), sh, all_lex), stk); }, [&]() { return stk; });
    const auto bns = xa_o2_let_bnd_names(al_list(b), nullptr);
    const auto nsh = xa_sym_set_add_list(bns, sh);
    const auto nlex = xa_sym_set_add_list(bns, all_lex);
    return xa_fncap_s_push_letstar(al_tail(bnds), nsh, nlex, s1);
  }
}

/// Pushes `cond` clause expressions onto the call-site verification stack.
[[nodiscard]] AlVal xa_fncap_s_push_cond(auto cls, auto sh, auto all_lex, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_fncap_s_push(cl, sh, all_lex, stk); }, [&]() { return stk; });
    return xa_fncap_s_push_cond(al_tail(cls), sh, all_lex, s1);
  }
}

/// Pushes `case` arm bodies onto the call-site verification stack.
[[nodiscard]] AlVal xa_fncap_s_push_case(auto cls, auto sh, auto all_lex, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_fncap_s_push(al_tail(cl), sh, all_lex, stk); }, [&]() { return stk; });
    return xa_fncap_s_push_case(al_tail(cls), sh, all_lex, s1);
  }
}

/// Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
/// with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
[[nodiscard]] AlVal xa_fncap_pure_ho_arg_p(auto arg, auto sh, auto all_lex, auto cur_fn, auto cur_pmap, auto target_fn, auto target_idx, auto funs, auto info, auto globs, auto fncaps, auto stypes) {
  if ((!al_is_null(cur_fn)) &&
    al_equal(cur_fn, target_fn) &&
    al_is_sym(arg) &&
    al_is_null(xa_sb_has_p(al_str(arg), sh))) {
    const auto ph = xa_avl_get(al_str(arg), cur_pmap);
    return ((!al_is_null(ph)) && al_equal(al_tail(ph), target_idx));
  } else if (al_truthy(xa_fncap_is_inline_lam_p(arg))) {
    const auto lh = xa_parse_lambda_hdr(al_tail(arg));
    const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), all_lex);
    const auto lr = xa_fncap_analyze_lam_work(
      al_list(al_list(nbnd, al_nth(int64_t{4}, lh))),
      funs,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      al_list(
        stypes,
        al_if(al_is_null(cur_fn), [&]() { return "<top-level>"; }, [&]() { return cur_fn; }),
        nullptr
      )
    );
    return (al_is_null(al_nth(int64_t{1}, lr)) &&
      al_is_null(xa_fncap_lam_eff_p(lr, funs, info, globs, fncaps, stypes)) &&
      al_is_null(xa_fncap_has_unknown_ext_p(al_nth(int64_t{3}, lr), funs, globs)));
  } else if (al_is_sym(arg) && al_is_null(xa_sb_has_p(al_str(arg), all_lex))) {
    const auto anm = al_str(arg);
    if (al_truthy(xa_sb_has_p(anm, funs))) {
      const auto arec = xa_sb_get_val(anm, info);
      return (al_equal(xa_fncap_fn_mask(anm, info, globs), int64_t{0}) &&
        al_is_null(xa_fncap_unknown_ext_p(anm, funs, info, globs)) &&
        al_is_null(xa_fncap_fn_hasdyn_p(anm, fncaps, info, globs)) &&
        (al_is_null(stypes) || al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", anm), stypes))) &&
        (!al_is_null(arec)) &&
        al_is_null(al_nth(int64_t{1}, arec)) &&
        al_is_null(xa_fncap_callee_eff_params(anm, stypes)));
    } else {
      return ((!al_is_null(xa_builtin_info(xa_bi_name(anm)))) &&
        al_is_null(xa_extern_c_p(anm, stypes)) &&
        al_is_null(xa_op_required_cap(anm)) &&
        al_is_null(xa_fncap_ho_kind(anm)));
    }
  } else {
    return nullptr;
  }
}

/// Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site.
[[nodiscard]] AlVal xa_fncap_cand_args_ok_p(auto pidxs, auto args, auto sh, auto all_lex, auto cur_fn, auto cur_pmap, auto target_fn, auto funs, auto info, auto globs, auto fncaps, auto stypes) {
  if (al_is_null(pidxs)) {
    return true;
  } else if (al_truthy(xa_fncap_pure_ho_arg_p(
    al_nth(al_head(pidxs), args),
    sh,
    all_lex,
    cur_fn,
    cur_pmap,
    target_fn,
    al_head(pidxs),
    funs,
    info,
    globs,
    fncaps,
    stypes
  ))) {
    return xa_fncap_cand_args_ok_p(
      al_tail(pidxs),
      args,
      sh,
      all_lex,
      cur_fn,
      cur_pmap,
      target_fn,
      funs,
      info,
      globs,
      fncaps,
      stypes
    );
  } else {
    return nullptr;
  }
}

/// Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg.
[[nodiscard]] AlVal xa_fncap_verify_sites_loop(auto stk, auto cur_fn, auto cur_pmap, auto funs, auto info, auto globs, auto fncaps, auto stypes, auto cands) {
  if (al_is_null(stk) || al_is_null(cands)) {
    return cands;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_nth(int64_t{0}, it);
    const auto sh = al_nth(int64_t{1}, it);
    const auto all_lex = al_nth(int64_t{2}, it);
    if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (al_is_null(xa_sb_has_p(nm, all_lex)) && (!(al_is_null(xa_sb_get_val(nm, cands))))) {
        return xa_fncap_verify_sites_loop(
          rem,
          cur_fn,
          cur_pmap,
          funs,
          info,
          globs,
          fncaps,
          stypes,
          xa_sb_put(nm, nullptr, cands)
        );
      } else {
        return xa_fncap_verify_sites_loop(
          rem,
          cur_fn,
          cur_pmap,
          funs,
          info,
          globs,
          fncaps,
          stypes,
          cands
        );
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_fncap_verify_sites_loop(
        rem,
        cur_fn,
        cur_pmap,
        funs,
        info,
        globs,
        fncaps,
        stypes,
        cands
      );
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_fncap_verify_sites_loop(
          xa_fncap_s_push(expr, sh, all_lex, rem),
          cur_fn,
          cur_pmap,
          funs,
          info,
          globs,
          fncaps,
          stypes,
          cands
        );
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_fncap_verify_sites_loop(
            rem,
            cur_fn,
            cur_pmap,
            funs,
            info,
            globs,
            fncaps,
            stypes,
            cands
          );
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else {
            const auto bnds = al_head(args);
            const auto s1 = xa_fncap_s_push_let_rhss(bnds, sh, all_lex, rem);
            const auto bns = xa_o2_let_bnd_names(bnds, nullptr);
            const auto nsh = xa_sym_set_add_list(bns, sh);
            const auto nlex = xa_sym_set_add_list(bns, all_lex);
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(al_tail(args), nsh, nlex, s1),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else {
            const auto lr = xa_fncap_s_push_letstar(al_head(args), sh, all_lex, rem);
            const auto nsh = al_head(al_head(lr));
            const auto nlex = al_tail(al_head(lr));
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(al_tail(args), nsh, nlex, al_tail(lr)),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else {
            const auto pns = xa_pure_param_names(al_head(args), nullptr);
            const auto nsh = xa_sym_set_add_list(pns, sh);
            const auto nlex = xa_sym_set_add_list(pns, all_lex);
            const auto s1 = al_cons(al_list(al_nth(int64_t{1}, args), sh, all_lex), xa_fncap_s_push(al_tail(al_tail(args)), nsh, nlex, rem));
            return xa_fncap_verify_sites_loop(
              s1,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else {
            const auto lh = xa_parse_lambda_hdr(args);
            const auto pns = al_nth(int64_t{1}, lh);
            const auto nsh = xa_sym_set_add_list(pns, sh);
            const auto nlex = xa_sym_set_add_list(pns, all_lex);
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(al_nth(int64_t{4}, lh), nsh, nlex, rem),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_fncap_verify_sites_loop(
            xa_fncap_s_push_cond(args, sh, all_lex, rem),
            cur_fn,
            cur_pmap,
            funs,
            info,
            globs,
            fncaps,
            stypes,
            cands
          );
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else {
            return xa_fncap_verify_sites_loop(
              al_cons(al_list(al_head(args), sh, all_lex), xa_fncap_s_push_case(al_tail(args), sh, all_lex, rem)),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        } else if (al_equal(xar_case_k, al_sym("if")) || al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("catch-return")) || al_equal(xar_case_k, al_sym("return-val")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_fncap_verify_sites_loop(
            xa_fncap_s_push(args, sh, all_lex, rem),
            cur_fn,
            cur_pmap,
            funs,
            info,
            globs,
            fncaps,
            stypes,
            cands
          );
        } else {
          const auto hn = al_str(hd);
          if (al_equal(hn, "__xa_vec_lit")) {
            return xa_fncap_verify_sites_loop(
              rem,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else if (al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq")) {
            const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), sh, all_lex), rem); }, [&]() { return rem; });
            return xa_fncap_verify_sites_loop(
              s1,
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else if (al_equal(hn, "__xa_while")) {
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(args, sh, all_lex, rem),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          } else if (al_is_null(xa_sb_has_p(hn, all_lex)) && (!(al_is_null(xa_sb_get_val(hn, cands))))) {
            const auto ce = xa_sb_get_val(hn, cands);
            const auto frec = xa_sb_get_val(hn, funs);
            const auto ok = al_and(
              (!al_is_null(frec)),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(args) == al_nth(int64_t{1}, frec)),
                  [&]() -> AlVal {
                    return xa_fncap_cand_args_ok_p(
                      al_tail(ce),
                      args,
                      sh,
                      all_lex,
                      cur_fn,
                      cur_pmap,
                      hn,
                      funs,
                      info,
                      globs,
                      fncaps,
                      stypes
                    );
                  }
                );
              }
            );
            const auto cands1 = al_if(al_truthy(ok), [&]() { return cands; }, [&]() { return xa_sb_put(hn, nullptr, cands); });
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(args, sh, all_lex, rem),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands1
            );
          } else {
            return xa_fncap_verify_sites_loop(
              xa_fncap_s_push(args, sh, all_lex, rem),
              cur_fn,
              cur_pmap,
              funs,
              info,
              globs,
              fncaps,
              stypes,
              cands
            );
          }
        }
      }
    }
  }
}

/// Runs call-site and escape verification for candidate pure HO functions across all module function bodies.
[[nodiscard]] AlVal xa_fncap_verify_all_fns(auto names, auto funs, auto info, auto globs, auto fncaps, auto stypes, auto cands) {
  if (al_is_null(names) || al_is_null(cands)) {
    return cands;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
      return xa_fncap_verify_all_fns(al_tail(names), funs, info, globs, fncaps, stypes, cands);
    } else {
      const auto pnames = xa_pure_param_names(al_nth(int64_t{2}, frec), nullptr);
      const auto pmap = xa_fncap_param_idx_map(pnames, int64_t{0}, nullptr);
      const auto plex = xa_sym_set_add_list(pnames, nullptr);
      const auto cands1 = xa_fncap_verify_sites_loop(
        xa_fncap_s_push(al_nth(int64_t{3}, frec), nullptr, plex, nullptr),
        fn,
        pmap,
        funs,
        info,
        globs,
        fncaps,
        stypes,
        cands
      );
      return xa_fncap_verify_all_fns(al_tail(names), funs, info, globs, fncaps, stypes, cands1);
    }
  }
}

/// Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
/// target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
[[nodiscard]] AlVal xa_fncap_safe_ind_info(auto names, auto funs, auto info, auto globs, auto fncaps, auto stypes, auto xcmtops) {
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_fncap_init_cands(names, fncaps, funs, info, globs, stypes, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_fncap_verify_all_fns(names, funs, info, globs, fncaps, stypes, _x_th_2);
  return xa_fncap_verify_sites_loop(
    xa_fncap_s_push(xcmtops, nullptr, nullptr, nullptr),
    nullptr,
    nullptr,
    funs,
    info,
    globs,
    fncaps,
    stypes,
    _x_th_3
  );
}

/// Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
/// call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
/// read out of an effect-parameterized container or struct field) is exempt, and never counts as the
/// `PURE_IND_CALL` an escaping effectful closure may not be linked against.
[[nodiscard]] AlVal xa_fncap_pass2_loop(auto names, auto fncaps, auto info, auto stypes, auto has_ee, auto has_pi, auto safe_info) {
  if (al_is_null(names)) {
    return has_pi;
  } else {
    const auto fn = al_head(names);
    const auto rec = xa_sb_get_val(fn, info);
    if (al_is_null(rec)) {
      return xa_fncap_pass2_loop(al_tail(names), fncaps, info, stypes, has_ee, has_pi, safe_info);
    } else {
      const auto pi0 = xa_fncap_check_pmap_ind(
        fn,
        al_nth(int64_t{6}, rec),
        al_nth(int64_t{7}, rec),
        info,
        stypes,
        has_ee,
        has_pi
      );
      if (al_is_null(al_nth(int64_t{1}, rec))) {
        return xa_fncap_pass2_loop(al_tail(names), fncaps, info, stypes, has_ee, pi0, safe_info);
      } else {
        const auto chit = xa_sb_get(fn, fncaps);
        const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
        const auto dcaps = al_if(al_is_null(cspec), [&]() { return nullptr; }, [&]() { return al_head(cspec); });
        const auto trkd = al_eq(al_nth(int64_t{1}, rec), al_sym("tracked"));
        const auto hasdyn = xa_str_in_list_p("dyn", dcaps);
        if (al_truthy(has_ee)) {
          if (al_truthy(hasdyn) ||
            al_truthy(trkd) ||
            ((!al_is_null(safe_info)) && (!(al_is_null(xa_sb_get_val(fn, safe_info)))))) {
            return xa_fncap_pass2_loop(al_tail(names), fncaps, info, stypes, has_ee, pi0, safe_info);
          } else {
            throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, ": dynamic closure call requires !dyn when module has escaping effectful closures"))));
          }
        } else {
          return xa_fncap_pass2_loop(
            al_tail(names),
            fncaps,
            info,
            stypes,
            has_ee,
            al_or(pi0, [&]() -> AlVal { return (al_is_null(hasdyn) && al_is_null(trkd)); }),
            safe_info
          );
        }
      }
    }
  }
}

/// Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`.
[[nodiscard]] AlVal xa_fncap_mark_targs_clo_ok(auto stk, auto info, auto globs, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto ta = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    if (al_eq(kind, al_sym("fn"))) {
      const auto m = xa_fncap_fn_mask(aval, info, globs);
      return xa_fncap_mark_targs_clo_ok(
        rem,
        info,
        globs,
        al_if((!(al_equal(m, int64_t{0}))), [&]() { return xa_sb_put(al_cat(" ?xcok ", al_string_downcase(aval)), m, acc); }, [&]() { return acc; })
      );
    } else if (al_eq(kind, al_sym("lamrec"))) {
      return xa_fncap_mark_targs_clo_ok(
        xa_append_fast(al_nth(int64_t{9}, aval), rem),
        info,
        globs,
        acc
      );
    } else {
      return xa_fncap_mark_targs_clo_ok(rem, info, globs, acc);
    }
  }
}

/// Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`.
[[nodiscard]] AlVal xa_fncap_mark_all_clo_ok(auto names, auto info, auto globs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto rec = xa_sb_get_val(al_head(names), info);
    return xa_fncap_mark_all_clo_ok(
      al_tail(names),
      info,
      globs,
      al_if((al_is_null(rec) || al_is_null(al_nth(int64_t{10}, rec))), [&]() { return acc; }, [&]() { return xa_fncap_mark_targs_clo_ok(al_nth(int64_t{10}, rec), info, globs, acc); })
    );
  }
}

/// Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
/// dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
/// types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
[[nodiscard]] AlVal xa_fncap_mark_safe(auto names, auto safe_info, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto ce = xa_sb_get_val(al_head(names), safe_info);
    return xa_fncap_mark_safe(
      al_tail(names),
      safe_info,
      al_if((al_is_pair(ce) && al_is_pair(al_tail(ce))), [&]() { return xa_sb_put(al_cat(" ?xsafe ", al_string_downcase(al_head(names))), al_tail(ce), acc); }, [&]() { return acc; })
    );
  }
}

/// Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
/// bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
[[nodiscard]] AlVal xa_check_fn_caps_mod(auto mod, auto check_mod_p) {
  (void)("Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module.");
  [[maybe_unused]] const auto _cbv = xa_ffi_check_callbacks_early(mod);
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto globs0 = xa_cmod_xcmglobs(mod);
  const auto fncaps = xa_cmod_fncaps(mod);
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto stypes = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto modcaps = xa_cmod_caps(mod);
  const auto hasmc = (!al_is_null(modcaps));
  const auto allowed = al_if(al_truthy(hasmc), [&]() { return al_tail(modcaps); }, [&]() { return nullptr; });
  const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod)))));
  const auto ut_pre = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs0);
  const auto upstr = xa_fncap_build_upstr(ut_pre);
  const auto fidx = xa_fncap_build_idx(stypes, upstr);
  const auto ir = xa_fncap_init_info_par(
    names,
    fncaps,
    funs,
    globs0,
    stypes,
    notc,
    fidx,
    xa_cmod_sandbox_p(mod)
  );
  const auto info0 = al_nth(int64_t{0}, ir);
  const auto depnames = al_nth(int64_t{1}, ir);
  const auto hasu0 = al_nth(int64_t{2}, ir);
  const auto uqfns = al_nth(int64_t{3}, ir);
  const auto lafns = al_nth(int64_t{4}, ir);
  const auto sqfns = al_nth(int64_t{5}, ir);
  const auto info1 = xa_fncap_fp_loop(depnames, fncaps, info0, globs0, stypes);
  const auto trec = xa_fncap_scan_exprs(
    xa_cmod_xcmtops(mod),
    nullptr,
    funs,
    globs0,
    al_list(stypes, "<top-level>", nullptr, notc, nullptr, nullptr, fidx)
  );
  const auto hasu = (hasu0 | al_nth(int64_t{9}, trec));
  const auto p1 = xa_fncap_pass1_loop(
    names,
    fncaps,
    funs,
    info1,
    globs0,
    stypes,
    check_mod_p,
    allowed,
    hasmc,
    nullptr
  );
  const auto ee1 = al_head(p1);
  const auto globs1 = al_tail(p1);
  [[maybe_unused]] const auto _ttg = xa_fncap_check_targs_loop(
    "<top-level>",
    nullptr,
    al_nth(int64_t{10}, trec),
    funs,
    fncaps,
    info1,
    globs0,
    stypes
  );
  [[maybe_unused]] const auto _tpf = xa_fncap_check_pmapfns("<top-level>", al_nth(int64_t{6}, trec), funs, info1, globs0);
  [[maybe_unused]] const auto _tpl = xa_fncap_check_pelams(
    "<top-level>",
    al_nth(int64_t{7}, trec),
    funs,
    info1,
    globs0,
    fncaps,
    stypes
  );
  const auto ee2 = xa_fncap_check_escbis("<top-level>", nullptr, true, al_nth(int64_t{8}, trec), ee1);
  const auto ee3 = xa_fncap_check_escfns(
    "<top-level>",
    nullptr,
    true,
    al_nth(int64_t{4}, trec),
    funs,
    info1,
    globs0,
    ee2
  );
  const auto ee4 = xa_fncap_check_elams(
    "<top-level>",
    nullptr,
    true,
    al_nth(int64_t{5}, trec),
    funs,
    info1,
    globs0,
    fncaps,
    stypes,
    ee3
  );
  const auto has_ee = al_or(
    ee4,
    [&]() -> AlVal {
      return al_or(
        xa_fncap_targs_dyn_ee_p(al_nth(int64_t{10}, trec), funs, fncaps, info1, globs0, stypes),
        [&]() -> AlVal {
          return al_or(
            xa_fncap_deps_ext_dyneff_p(al_nth(int64_t{2}, trec), info1, globs0),
            [&]() -> AlVal {
              return al_or(
                xa_fncap_targs_cont_ee_p(
                  al_nth(int64_t{10}, trec),
                  nullptr,
                  funs,
                  info1,
                  globs0,
                  stypes
                ),
                [&]() -> AlVal {
                  return xa_fncap_any_cont_ee_p(names, funs, info1, globs0, stypes);
                }
              );
            }
          );
        }
      );
    }
  );
  const auto pi0 = xa_fncap_check_pmap_ind(
    "<top-level>",
    al_nth(int64_t{6}, trec),
    al_nth(int64_t{7}, trec),
    info1,
    stypes,
    has_ee,
    nullptr
  );
  [[maybe_unused]] const auto _tind = [&]() -> AlVal {
    if (al_eq(al_nth(int64_t{1}, trec), true) && al_truthy(has_ee)) {
      throw std::runtime_error(al_str("Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures"));
    } else {
      const auto tmask0 = xa_fncap_merge_deps(al_nth(int64_t{2}, trec), info1, globs0, al_nth(int64_t{0}, trec));
      const auto tmask = xa_fncap_merge_targs(al_nth(int64_t{10}, trec), fncaps, info1, globs0, stypes, tmask0);
      if (!(al_equal((tmask & int64_t{256}), int64_t{0}))) {
        throw std::runtime_error(al_str("Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)"));
      } else {
        return true;
      }
    }
  }();
  const auto safe_info = al_if((al_truthy(has_ee) && al_equal(xa_cmod_xcmobjpfx(mod), "")), [&]() { return xa_fncap_safe_ind_info(names, funs, info1, globs0, fncaps, stypes, xa_cmod_xcmtops(mod)); }, [&]() { return nullptr; });
  const auto pi1 = xa_fncap_pass2_loop(names, fncaps, info1, stypes, has_ee, pi0, safe_info);
  const auto has_pi = al_or(pi1, [&]() -> AlVal { return al_eq(al_nth(int64_t{1}, trec), true); });
  const auto globs1b = xa_fncap_mark_targs_clo_ok(
    al_nth(int64_t{10}, trec),
    info1,
    globs0,
    xa_fncap_mark_all_clo_ok(names, info1, globs0, globs1)
  );
  const auto globs1c = al_if(al_is_null(safe_info), [&]() { return globs1b; }, [&]() { return xa_fncap_mark_safe(al_map_keys(safe_info), safe_info, globs1b); });
  const auto globs2 = xa_sb_put(
    " ?xi ",
    (al_truthy(has_pi) ? int64_t{1} : int64_t{0}),
    xa_sb_put(" ?xe ", (al_truthy(has_ee) ? int64_t{1} : int64_t{0}), globs1c)
  );
  const auto mod1 = xa_cmod_with_v(mod, al_put(al_tail(al_tail(al_tail(mod))), int64_t{2}, globs2));
  const auto has_real_u = (!(al_equal((hasu & int64_t{1}), int64_t{0})));
  const auto has_let_ann = (!(al_equal((hasu & int64_t{2}), int64_t{0})));
  const auto ut0 = xa_cmod_utbl(mod1);
  const auto ut1 = al_if(al_truthy(xa_sb_has_p(" ?saw_uq_scan", ut0)), [&]() { return ut0; }, [&]() { return xa_sb_put(" ?saw_uq_scan", true, ut0); });
  const auto ut2 = al_if((al_truthy(has_real_u) && al_is_null(xa_sb_has_p(" ?has_uniq_use", ut1))), [&]() { return xa_sb_put(" ?has_uniq_use", true, ut1); }, [&]() { return ut1; });
  const auto ut3 = al_if((al_is_null(globs0) && al_is_null(xa_sb_has_p(" ?no_xu", ut2))), [&]() { return xa_sb_put(" ?no_xu", true, ut2); }, [&]() { return ut2; });
  const auto ut4 = xa_sb_put(
    " ?saw_uq_mentions",
    true,
    xa_sb_put(
      " ?uq_hasu_funs",
      al_if((al_len(uqfns) == int64_t{0}), [&]() { return nullptr; }, [&]() { return uqfns; }),
      xa_sb_put(
        " ?saw_uq_hasu",
        true,
        xa_sb_put(" ?setq_fns", sqfns, xa_sb_put(" ?saw_setq_scan", true, ut3))
      )
    )
  );
  const auto mod2 = xa_cmod_set_utbl(mod1, ut4);
  if (al_truthy(has_let_ann)) {
    const auto tt = xa_cmod_typtbl(mod2);
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    [[maybe_unused]] const auto _x_th_2 = xa_sb_put(" ?has_gen", true, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_sb_put(" ?has_let_ann", true, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_sb_put(" ?let_ann_fns", lafns, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_list(ft, _x_th_4);
    return xa_cmod_set_typtbl(mod2, _x_th_5);
  } else {
    return mod2;
  }
}

/// Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`.
[[nodiscard]] AlVal xa_uq_dead_has_p(auto uid, auto dead) {
  return xa_sb_has_p(uid, al_head(dead));
}

/// Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log).
[[nodiscard]] AlVal xa_uq_dead_mark(auto uid, auto dead) {
  if (al_truthy(xa_uq_dead_has_p(uid, dead))) {
    return dead;
  } else {
    return al_cons(xa_sb_put(uid, true, al_head(dead)), al_cons(uid, al_tail(dead)));
  }
}

/// Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc.
[[nodiscard]] AlVal xa_uq_dead_join(auto br_uids, auto stop_uids, auto acc) {
  if (al_is_null(br_uids) || al_eq(br_uids, stop_uids)) {
    return acc;
  } else {
    return xa_uq_dead_join(al_tail(br_uids), stop_uids, xa_uq_dead_mark(al_head(br_uids), acc));
  }
}

/// Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment.
[[nodiscard]] AlVal xa_uq_env_vars(auto env) {
  return al_nth(int64_t{0}, env);
}

/// Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment.
[[nodiscard]] AlVal xa_uq_env_ldepth(auto env) {
  return al_nth(int64_t{1}, env);
}

/// Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment.
[[nodiscard]] AlVal xa_uq_env_adepth(auto env) {
  return al_nth(int64_t{2}, env);
}

/// Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
/// binds, so only an outer `!T` variable (uid below it) counts as captured.
[[nodiscard]] AlVal xa_uq_env_lamfloor(auto env) {
  return al_nth(int64_t{3}, env);
}

/// Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths.
[[nodiscard]] AlVal xa_uq_env_set_vars(auto env, auto nvars) {
  return al_list(nvars, xa_uq_env_ldepth(env), xa_uq_env_adepth(env), xa_uq_env_lamfloor(env));
}

/// Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids.
[[nodiscard]] AlVal xa_uq_bind_shared_list(auto syms, auto vars, auto ld, auto ad, auto uid) {
  if (al_is_null(syms)) {
    return al_cons(vars, uid);
  } else {
    const auto nm = al_str(al_head(syms));
    return xa_uq_bind_shared_list(
      al_tail(syms),
      xa_avl_put(nm, al_list(nullptr, ld, ad, uid), vars),
      ld,
      ad,
      (uid + int64_t{1})
    );
  }
}

/// Binds a function's formal parameters with their optional `!T` unique container base types at depth 0.
[[nodiscard]] AlVal xa_uq_bind_params(auto params, auto puniques, auto vars, auto uid) {
  if (al_is_null(params)) {
    return al_cons(vars, uid);
  } else {
    const auto nm = al_str(al_head(params));
    const auto ub = al_if(al_is_null(puniques), [&]() { return nullptr; }, [&]() { return al_head(puniques); });
    const auto rpu = al_if(al_is_null(puniques), [&]() { return nullptr; }, [&]() { return al_tail(puniques); });
    const auto ent = al_list(ub, int64_t{0}, int64_t{0}, uid);
    return xa_uq_bind_params(al_tail(params), rpu, xa_avl_put(nm, ent, vars), (uid + int64_t{1}));
  }
}

/// Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops).
[[nodiscard]] AlVal xa_uq_consume_any(auto val, auto env, auto dead, [[maybe_unused]] auto fn) {
  if (al_is_pair(val) && al_eq(al_head(val), al_sym("uvar"))) {
    const auto ubase = al_nth(int64_t{1}, val);
    const auto vuid = al_nth(int64_t{2}, val);
    const auto vnm = al_nth(int64_t{3}, val);
    const auto vbld = al_nth(int64_t{4}, val);
    if (al_truthy(xa_uq_dead_has_p(vuid, dead))) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: aliased/double use of unique variable ", vnm)));
    } else if (vbld < xa_uq_env_ldepth(env)) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: cannot consume outer unique variable ", al_cat(vnm, " inside loop"))));
    } else {
      return al_cons(al_list(al_sym("ufresh"), ubase), xa_uq_dead_mark(vuid, dead));
    }
  } else {
    return al_cons(val, dead);
  }
}

/// True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins.
[[nodiscard]] AlVal xa_uq_vecx_base_p(auto base) {
  return xa_str_in(base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec");
}

/// Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`.
[[nodiscard]] AlVal xa_uq_vecx_res_base(auto args, auto env) {
  if (al_is_pair(args) && al_is_sym(al_head(args))) {
    const auto hit = xa_avl_get(al_str(al_head(args)), xa_uq_env_vars(env));
    if (al_is_null(hit)) {
      return "!vecx";
    } else {
      const auto slot = al_nth(int64_t{0}, al_tail(hit));
      const auto b = [&]() -> AlVal {
        if (al_is_str(slot)) {
          return slot;
        } else if (al_truthy(xa_bor_slot_p(slot))) {
          return al_nth(int64_t{1}, slot);
        } else {
          return nullptr;
        }
      }();
      if (al_is_str(b) && al_truthy(xa_uq_vecx_base_p(b))) {
        return b;
      } else {
        return "!vecx";
      }
    }
  } else {
    return "!vecx";
  }
}

/// Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
/// verifying container base type.
[[nodiscard]] AlVal xa_uq_consume_to_uniq(auto val, auto want, auto msg, auto env, auto dead) {
  if (al_eq(val, al_sym("err"))) {
    return al_cons(al_if(al_equal(want, "!any"), [&]() { return al_sym("err"); }, [&]() { return al_list(al_sym("ufresh"), want); }), dead);
  } else if (al_is_pair(val) && al_eq(al_head(val), al_sym("uvar"))) {
    const auto ubase = al_nth(int64_t{1}, val);
    const auto vuid = al_nth(int64_t{2}, val);
    const auto vnm = al_nth(int64_t{3}, val);
    const auto vbld = al_nth(int64_t{4}, val);
    if (!(al_equal(want, "!any") || al_equal(ubase, want))) {
      throw std::runtime_error(al_str(al_cat(msg, al_cat(" (expected !", al_cat(want, al_cat(", got !", al_cat(ubase, ")")))))));
    } else if (al_truthy(xa_uq_dead_has_p(vuid, dead))) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: aliased/double use of unique variable ", vnm)));
    } else if (vbld < xa_uq_env_ldepth(env)) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: cannot consume outer unique variable ", al_cat(vnm, " inside loop"))));
    } else {
      return al_cons(al_list(al_sym("ufresh"), ubase), xa_uq_dead_mark(vuid, dead));
    }
  } else if (al_is_pair(val) && al_eq(al_head(val), al_sym("ufresh"))) {
    const auto ubase = al_nth(int64_t{1}, val);
    if (al_equal(want, "!any") || al_equal(ubase, want)) {
      return al_cons(val, dead);
    } else if (al_equal(ubase, "!vecx") && al_truthy(xa_uq_vecx_base_p(want))) {
      return al_cons(al_list(al_sym("ufresh"), want), dead);
    } else {
      throw std::runtime_error(al_str(al_cat(msg, al_cat(" (expected !", al_cat(want, al_cat(", got !", al_cat(ubase, ")")))))));
    }
  } else {
    throw std::runtime_error(al_str(msg));
  }
}

/// Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
/// reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
[[nodiscard]] AlVal xa_uq_join_vals(auto v1, auto v2) {
  if (al_truthy(xa_bor_val_p(v1))) {
    return v1;
  } else if (al_truthy(xa_bor_val_p(v2))) {
    return v2;
  } else if (al_eq(v1, al_sym("err"))) {
    return v2;
  } else if (al_eq(v2, al_sym("err"))) {
    return v1;
  } else if (al_is_pair(v1) &&
    al_is_pair(v2) &&
    al_eq(al_head(v1), al_sym("ufresh")) &&
    al_eq(al_head(v2), al_sym("ufresh"))) {
    const auto b1 = al_nth(int64_t{1}, v1);
    const auto b2 = al_nth(int64_t{1}, v2);
    if (al_equal(b1, b2)) {
      return v1;
    } else if (al_equal(b1, "!vecx") && al_truthy(xa_uq_vecx_base_p(b2))) {
      return v2;
    } else if (al_equal(b2, "!vecx") && al_truthy(xa_uq_vecx_base_p(b1))) {
      return v1;
    } else {
      return al_sym("shared");
    }
  } else {
    return al_sym("shared");
  }
}

/// Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership.
[[nodiscard]] AlVal xa_uq_ro_1arg_p(auto hn) {
  return xa_str_in(
    hn,
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "functionp",
    "futurep",
    "vecp",
    "pvecp",
    "__xa_plain_vec_p",
    "mapp",
    "pidp",
    "slicep",
    "f64p",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "len",
    "length",
    "vec-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "map-len",
    "map-keys",
    "strbuf-len",
    "strbuf-to-str",
    "strbufp",
    "i64-vec-sum",
    "f64-vec-sum",
    "f32-vec-sum",
    "i32-vec-sum",
    "u8-vec-sum"
  );
}

/// Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
/// without consuming ownership.
[[nodiscard]] AlVal xa_uq_ro_2arg_p(auto hn) {
  return xa_str_in(
    hn,
    "vec-ref",
    "__xa_par_ref",
    "i64-vec-ref",
    "f64-vec-ref",
    "f32-vec-ref",
    "i32-vec-ref",
    "u8-vec-ref",
    "u8-vec-u16-at",
    "u8-vec-u32-at",
    "u8-vec-u56-at",
    "at",
    "get",
    "has",
    "map-get",
    "map-has",
    "eq",
    "equal",
    "f64-vec-dot",
    "f32-vec-dot",
    "i32-vec-dot",
    "__xa_raw_f64_ref",
    "__xa_raw_i64_ref"
  );
}

/// Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
/// `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
[[nodiscard]] AlVal xa_uq_fresh_prod_type(auto hn, auto argc) {
  if (al_equal(argc, int64_t{1}) && al_equal(hn, "strbuf-new")) {
    return "strbuf";
  } else if (al_truthy(xa_str_in(hn, "vec", "__xa_par_vec"))) {
    return "vec";
  } else if (al_equal(hn, "make-map") && al_equal(argc, int64_t{0})) {
    return "map";
  } else if (al_equal(hn, "map") && al_equal(al_mod(argc, int64_t{2}), int64_t{0})) {
    return "map";
  } else if ((al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "i64-vec-make", "ffi-read-i64-vec"))) ||
    (al_equal(argc, int64_t{1}) && al_equal(hn, "i64-vec-from-list"))) {
    return "i64-vec";
  } else if ((al_equal(argc, int64_t{1}) && al_equal(hn, "f64-vec-from-list")) ||
    (al_equal(argc, int64_t{2}) &&
      al_truthy(xa_str_in(
        hn,
        "f64-vec-make",
        "f64-vec-add",
        "f64-vec-mul",
        "f64-vec-scale",
        "ffi-read-f64-vec"
      )))) {
    return "f64-vec";
  } else if ((al_equal(argc, int64_t{1}) && al_equal(hn, "f32-vec-from-list")) ||
    (al_equal(argc, int64_t{2}) &&
      al_truthy(xa_str_in(hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale")))) {
    return "f32-vec";
  } else if ((al_equal(argc, int64_t{1}) && al_equal(hn, "i32-vec-from-list")) ||
    (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "i32-vec-make", "i32-vec-add")))) {
    return "i32-vec";
  } else if ((al_equal(argc, int64_t{1}) && al_equal(hn, "u8-vec-from-list")) ||
    (al_equal(argc, int64_t{2}) &&
      al_truthy(xa_str_in(hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes")))) {
    return "u8-vec";
  } else if ((al_equal(argc, int64_t{2}) &&
      al_truthy(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) ||
    (al_equal(argc, int64_t{3}) && al_equal(hn, "vec-sub")) ||
    (al_equal(argc, int64_t{1}) && al_equal(hn, "vec-tail"))) {
    return "!vecx";
  } else {
    return nullptr;
  }
}

/// Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only.
[[nodiscard]] AlVal xa_uq_fresh_ro_p(auto hn, auto argc) {
  return al_or(
    al_and(
      al_equal(argc, int64_t{2}),
      [&]() -> AlVal {
        return xa_str_in(
          hn,
          "f64-vec-add",
          "f64-vec-mul",
          "f64-vec-scale",
          "f32-vec-add",
          "f32-vec-scale",
          "i32-vec-add",
          "vec-append",
          "vec-take",
          "vec-drop"
        );
      }
    ),
    [&]() -> AlVal {
      return ((al_equal(argc, int64_t{3}) && al_equal(hn, "vec-sub")) ||
        (al_equal(argc, int64_t{1}) && al_equal(hn, "vec-tail")));
    }
  );
}

/// Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
/// gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
/// the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
[[nodiscard]] AlVal xa_uq_ro_upd_idx(auto hn, auto argc) {
  if (al_equal(argc, int64_t{8}) && al_equal(hn, "f32-vec-dot-batch")) {
    return int64_t{7};
  } else if (al_equal(argc, int64_t{9}) && al_equal(hn, "ext-bytes-f32-dot-batch")) {
    return int64_t{8};
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "ext-bytes-f32-beam-search")) {
    return int64_t{3};
  } else if (al_equal(argc, int64_t{9}) && al_equal(hn, "u8-vec-png-unfilter-row")) {
    return int64_t{2};
  } else if ((al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-byte-op")) ||
    (al_equal(argc, int64_t{6}) &&
      al_truthy(xa_str_in(hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf")))) {
    return int64_t{1};
  } else if ((al_equal(argc, int64_t{8}) &&
      al_truthy(xa_str_in(
        hn,
        "u8-vec-blit-2d",
        "u8-vec-macc-u8",
        "u8-vec-resample-h",
        "u8-vec-resample-v16"
      ))) ||
    (al_equal(argc, int64_t{7}) &&
      al_truthy(xa_str_in(
        hn,
        "u8-vec-deinterleave",
        "u8-vec-interleave",
        "secret-slot-aead-seal-into",
        "secret-slot-aead-open-into",
        "i32-vec-argon2-fill-block",
        "i64-vec-jpeg-fdct8x8"
      ))) ||
    (al_equal(argc, int64_t{6}) && al_truthy(xa_str_in(hn, "u8-vec-lut256", "u8-vec-swizzle4"))) ||
    (al_equal(argc, int64_t{5}) &&
      al_truthy(xa_str_in(hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8")))) {
    return int64_t{0};
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "f32-vec-dot-rows")) {
    return int64_t{6};
  } else if (al_equal(argc, int64_t{6}) &&
    al_truthy(xa_str_in(hn, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) {
    return int64_t{5};
  } else if ((al_equal(argc, int64_t{4}) && al_equal(hn, "f64-beam-reset")) ||
    (al_equal(argc, int64_t{7}) && al_equal(hn, "f64-beam-merge")) ||
    (al_equal(argc, int64_t{2}) && al_equal(hn, "f64-beam-pop")) ||
    (al_equal(argc, int64_t{3}) && al_equal(hn, "f64-beam-sort")) ||
    (al_equal(argc, int64_t{10}) && al_equal(hn, "f32-vec-rng-select")) ||
    (al_equal(argc, int64_t{10}) && al_equal(hn, "f32-beam-step")) ||
    (al_equal(argc, int64_t{10}) && al_equal(hn, "f32-beam-search")) ||
    (al_equal(argc, int64_t{4}) &&
      al_truthy(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Arguments of a call except the one at index tidx, in order.
[[nodiscard]] AlVal xa_uq_drop_nth(auto args, auto tidx, auto i, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if (al_equal(i, tidx)) {
    return xa_uq_drop_nth(al_tail(args), tidx, (i + int64_t{1}), acc);
  } else {
    return xa_uq_drop_nth(al_tail(args), tidx, (i + int64_t{1}), al_cons(al_head(args), acc));
  }
}

/// Borrow pairs `bs` without those naming variable `nm`, in order.
[[nodiscard]] AlVal xa_uq_drop_borrow_nm(auto bs, auto nm, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else if (al_equal(al_tail(al_head(bs)), nm)) {
    return xa_uq_drop_borrow_nm(al_tail(bs), nm, acc);
  } else {
    return xa_uq_drop_borrow_nm(al_tail(bs), nm, al_cons(al_head(bs), acc));
  }
}

/// Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
/// `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
/// reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
[[nodiscard]] AlVal xa_uq_ro_upd_borrows(auto hn, auto ro, auto targ, auto env) {
  const auto bs = xa_uq_collect_ro_borrows(ro, env, nullptr);
  if (al_truthy(xa_str_in(
      hn,
      "u8-vec-blit-2d",
      "u8-vec-copy",
      "u8-vec-byte-op",
      "u8-vec-lut256",
      "u8-vec-swizzle4",
      "u8-vec-deinterleave",
      "u8-vec-interleave",
      "u8-vec-macc-u8",
      "u8-vec-png-unfilter-row",
      "i32-vec-vp8l-xform",
      "i64-vec-jpeg-fdct8x8",
      "secret-slot-aead-seal-into",
      "secret-slot-aead-open-into",
      "i32-vec-argon2-fill-block"
    )) &&
    al_is_sym(targ) &&
    (!al_is_null(targ))) {
    return xa_uq_drop_borrow_nm(bs, al_str(targ), nullptr);
  } else {
    return bs;
  }
}

/// Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
/// (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
[[nodiscard]] AlVal xa_uq_eval_ro_upd(auto hn, auto args, auto tidx, auto env, auto dead, auto uid, auto kstk, auto state) {
  const auto ro = xa_uq_drop_nth(args, tidx, int64_t{0}, nullptr);
  const auto targ = al_nth(tidx, args);
  const auto bs = xa_uq_ro_upd_borrows(hn, ro, targ, env);
  const auto k3 = al_if(al_is_null(bs), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), kstk); });
  const auto k2 = al_cons(al_list(al_sym("ro-upd-done"), env, xa_air_l_ro_upd_base(hn), hn), k3);
  return xa_uq_eval_ro_args_loop(
    ro,
    env,
    dead,
    uid,
    al_cons(al_list(al_sym("ro-upd-target"), targ, env), k2),
    state
  );
}

/// Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
/// base type it returns.
[[nodiscard]] AlVal xa_uq_upd_result_base(auto hn, auto vbase) {
  if (al_equal(hn, "i64-vec-set")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64-vec-set") ||
    al_equal(hn, "f64-vec-axpy") ||
    al_equal(hn, "ffi-read-f64-vec-into!")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vec-set")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-set")) {
    return "i32-vec";
  } else if (al_truthy(xa_str_in(
    hn,
    "u8-vec-set",
    "u8-vec-set-u16",
    "u8-vec-set-u32",
    "u8-vec-set-u56",
    "u8-vec-copy-str",
    "u8-vec-copy-str-2d",
    "u8-vec-fill"
  ))) {
    return "u8-vec";
  } else if (al_equal(hn, "vec-set")) {
    return "vec";
  } else if (al_equal(hn, "map-put") || al_equal(hn, "map-del") || al_equal(hn, "del")) {
    return "map";
  } else {
    return vbase;
  }
}

/// Returns the argument index of the consumed container target for an in-place updater (`2` for
/// `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
[[nodiscard]] AlVal xa_uq_upd_target_idx(auto hn, auto argc) {
  if (al_truthy(xa_strbuf_update_p(hn, argc)) ||
    (al_equal(argc, int64_t{1}) && al_equal(hn, "strbuf-clear!"))) {
    return int64_t{0};
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "f64-vec-axpy")) {
    return int64_t{2};
  } else if ((al_equal(argc, int64_t{3}) &&
      (al_equal(hn, "put") ||
        al_equal(hn, "vec-set") ||
        al_equal(hn, "i64-vec-set") ||
        al_equal(hn, "f64-vec-set") ||
        al_equal(hn, "f32-vec-set") ||
        al_equal(hn, "i32-vec-set") ||
        al_equal(hn, "u8-vec-set") ||
        al_equal(hn, "u8-vec-set-u16") ||
        al_equal(hn, "u8-vec-set-u32") ||
        al_equal(hn, "u8-vec-set-u56") ||
        al_equal(hn, "u8-vec-copy-str") ||
        al_equal(hn, "map-put") ||
        al_equal(hn, "ffi-read-f64-vec-into!"))) ||
    (al_equal(argc, int64_t{4}) && al_equal(hn, "u8-vec-fill")) ||
    (al_equal(argc, int64_t{5}) && al_equal(hn, "u8-vec-copy-str-2d")) ||
    (al_equal(argc, int64_t{2}) && (al_equal(hn, "map-del") || al_equal(hn, "del")))) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
/// `'shared` on borrow or `'uvar` on move.
[[nodiscard]] AlVal xa_uq_sym_readable_ent(auto nm, auto borrow_p, auto env, auto dead) {
  const auto hit = xa_avl_get(nm, xa_uq_env_vars(env));
  if (al_is_null(hit)) {
    return al_sym("shared");
  } else {
    const auto ent = al_tail(hit);
    const auto ubase = al_nth(int64_t{0}, ent);
    if (al_is_null(ubase) || al_truthy(xa_bor_slot_p(ubase))) {
      if (al_is_null(ubase)) {
        return al_sym("shared");
      } else {
        return xa_bor_read(nm, ubase, al_nth(int64_t{3}, ent), borrow_p, env);
      }
    } else {
      const auto vbld = al_nth(int64_t{1}, ent);
      const auto vbad = al_nth(int64_t{2}, ent);
      const auto vuid = al_nth(int64_t{3}, ent);
      if (al_truthy(xa_uq_dead_has_p(vuid, dead))) {
        throw std::runtime_error(al_str(al_cat((al_truthy(borrow_p) ? "Uniqueness error: use after consume of " : "Uniqueness error: aliased/double use of unique variable "), nm)));
      } else if (vuid < xa_uq_env_lamfloor(env)) {
        throw std::runtime_error(al_str(al_cat("Uniqueness error: cannot capture unique variable in closure: ", nm)));
      } else if (al_truthy(borrow_p)) {
        return al_sym("shared");
      } else {
        return al_list(al_sym("uvar"), ubase, vuid, nm, vbld, vbad);
      }
    }
  }
}

/// Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
/// `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
[[nodiscard]] AlVal xa_uq_any_nonnull_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_str(al_head(xs))) {
    return true;
  } else {
    return xa_uq_any_nonnull_p(al_tail(xs));
  }
}

/// Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name).
[[nodiscard]] AlVal xa_uq_utbl_get(auto fname, auto utbl) {
  const auto h = xa_sb_get(fname, utbl);
  if (al_is_null(h)) {
    return xa_sb_get(al_string_downcase(fname), utbl);
  } else {
    return h;
  }
}

/// Checks whether a named function requires any `!unique` parameter in `utbl`.
[[nodiscard]] AlVal xa_uq_has_uniq_param_p(auto fname, auto state) {
  const auto uhit = xa_uq_utbl_get(fname, al_nth(int64_t{1}, state));
  return al_and(
    (!al_is_null(uhit)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(al_tail(uhit))),
        [&]() -> AlVal {
          return xa_uq_any_nonnull_p(al_head(al_tail(uhit)));
        }
      );
    }
  );
}

/// Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
/// across `funcall`/`apply`).
[[nodiscard]] AlVal xa_uq_chk_fn_val(auto sym, auto env, auto state) {
  const auto nm = al_str(sym);
  if (al_is_null(xa_sb_has_p(nm, xa_uq_env_vars(env))) &&
    al_truthy(xa_uq_has_uniq_param_p(nm, state))) {
    throw std::runtime_error(al_str(al_cat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", nm)));
  } else {
    return true;
  }
}

/// Rejects `(function 'fn)` references to functions with `!unique` parameters.
[[nodiscard]] AlVal xa_uq_chk_quote_fn(auto arg, [[maybe_unused]] auto env, auto state) {
  if (al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    al_equal(al_str(al_head(arg)), "quote") &&
    al_is_pair(al_tail(arg)) &&
    al_is_sym(al_nth(int64_t{1}, arg))) {
    const auto qnm = al_str(al_nth(int64_t{1}, arg));
    if (al_truthy(xa_uq_has_uniq_param_p(qnm, state))) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", qnm)));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result.
[[nodiscard]] AlVal xa_uq_eval_seq(auto forms, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(forms)) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else if (al_is_null(al_tail(forms))) {
    return xa_uq_eval(al_head(forms), nullptr, env, dead, uid, kstk, state);
  } else {
    return xa_uq_eval(
      al_head(forms),
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("seq"), al_tail(forms), env), kstk),
      state
    );
  }
}

/// Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
/// special/call forms.
[[nodiscard]] AlVal xa_uq_eval(auto expr, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(expr) || al_is_int(expr) || al_is_str(expr) || al_eq(expr, true)) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else if (al_is_sym(expr)) {
    [[maybe_unused]] const auto _fchk = xa_uq_chk_fn_val(expr, env, state);
    return xa_uq_cont(
      xa_uq_sym_readable_ent(al_str(expr), borrow_p, env, dead),
      dead,
      uid,
      kstk,
      state
    );
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_uq_eval_fn_args(expr, int64_t{0}, nullptr, nullptr, env, dead, uid, kstk, state);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
      } else {
        return xa_uq_eval_form(hn, args, borrow_p, env, dead, uid, kstk, state);
      }
    }
  }
}

/// Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
/// fresh ownership.
[[nodiscard]] AlVal xa_uq_par_ref_form_p(auto rhs) {
  return (al_is_pair(rhs) &&
    al_is_sym(al_head(rhs)) &&
    al_equal(al_str(al_head(rhs)), "__xa_par_ref") &&
    al_is_pair(al_tail(rhs)) &&
    al_is_sym(al_head(al_tail(rhs))) &&
    al_is_pair(al_tail(al_tail(rhs))) &&
    al_is_int(al_head(al_tail(al_tail(rhs)))) &&
    al_is_null(al_tail(al_tail(al_tail(rhs)))));
}

/// Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
/// `lambda`, loops, branches, and calls.
[[nodiscard]] AlVal xa_uq_eval_form(auto hn, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_equal(hn, "__xa_uniq")) {
    const auto ubase = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto rhs = al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    if (al_truthy(xa_cc_copy_tag_p(xa_nth_safe(int64_t{2}, args)))) {
      return xa_uq_eval(
        rhs,
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-fresh"), ubase), kstk),
        state
      );
    } else if (al_is_null(ubase) && al_eq(xa_nth_safe(int64_t{2}, args), al_sym("cc-borrow"))) {
      return xa_uq_eval(
        rhs,
        true,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-shared")), kstk),
        state
      );
    } else if (al_is_null(ubase)) {
      if (al_is_pair(al_tail(args))) {
        return xa_uq_eval(rhs, borrow_p, env, dead, uid, kstk, state);
      } else {
        return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
      }
    } else if (al_is_pair(al_tail(args)) && al_truthy(xa_uq_par_ref_form_p(rhs))) {
      return xa_uq_eval_ro_args(
        al_tail(rhs),
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-fresh"), ubase), kstk),
        state
      );
    } else {
      return xa_uq_eval(
        rhs,
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("uniq-cast"), ubase, env), kstk),
        state
      );
    }
  } else if (al_equal(hn, "progn")) {
    return xa_uq_eval_seq(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "with-arena")) {
    const auto aenv = al_list(
      xa_uq_env_vars(env),
      xa_uq_env_ldepth(env),
      (xa_uq_env_adepth(env) + int64_t{1}),
      xa_uq_env_lamfloor(env)
    );
    return xa_uq_eval_seq(args, aenv, dead, uid, kstk, state);
  } else if (al_equal(hn, "let")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    } else {
      return xa_uq_eval_let(al_head(args), al_tail(args), env, dead, uid, kstk, state);
    }
  } else if (al_equal(hn, "let*")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    } else {
      return xa_uq_eval_letstar(al_head(args), al_tail(args), env, dead, uid, kstk, state);
    }
  } else if (al_equal(hn, "mv-let")) {
    if (al_is_null(al_is_pair(args)) ||
      al_is_null(al_is_pair(al_tail(args))) ||
      al_is_null(al_is_pair(al_tail(al_tail(args))))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    } else {
      return xa_uq_eval(
        al_nth(int64_t{1}, args),
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("mvlet"), al_head(args), al_tail(al_tail(args)), env), kstk),
        state
      );
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    } else {
      const auto lh = xa_parse_lambda_hdr(args);
      const auto ps = al_nth(int64_t{0}, lh);
      [[maybe_unused]] const auto _lchk = [&]() -> AlVal {
        if (al_truthy(al_tail(xa_parse_param_uniques(ps, nullptr, nullptr)))) {
          throw std::runtime_error(al_str("Uniqueness error: lambda cannot have !unique parameters"));
        } else {
          return true;
        }
      }();
      const auto pnames = al_nth(int64_t{1}, lh);
      const auto pr = xa_uq_bind_shared_list(
        pnames,
        xa_uq_env_vars(env),
        xa_uq_env_ldepth(env),
        xa_uq_env_adepth(env),
        uid
      );
      const auto lenv = al_list(al_head(pr), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid);
      return xa_uq_eval_seq(
        al_nth(int64_t{4}, lh),
        lenv,
        dead,
        al_tail(pr),
        al_cons(al_list(al_sym("lambda-done")), kstk),
        state
      );
    }
  } else if (al_equal(hn, "__xa_while")) {
    const auto wenv = al_list(
      xa_uq_env_vars(env),
      (xa_uq_env_ldepth(env) + int64_t{1}),
      xa_uq_env_adepth(env),
      xa_uq_env_lamfloor(env)
    );
    if (al_is_null(al_is_pair(args))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    } else {
      const auto tst = al_head(args);
      return xa_uq_eval(
        tst,
        al_is_sym(tst),
        wenv,
        dead,
        uid,
        al_cons(al_list(al_sym("while-body"), al_tail(args), wenv), kstk),
        state
      );
    }
  } else if (al_equal(hn, "if")) {
    return xa_uq_eval_if(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "cond")) {
    return xa_uq_eval_cond(
      args,
      env,
      dead,
      al_tail(dead),
      nullptr,
      al_sym("err"),
      uid,
      kstk,
      state
    );
  } else if (al_equal(hn, "case")) {
    return xa_uq_eval_case(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "and")) {
    return xa_uq_eval_andor(true, args, borrow_p, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "or")) {
    return xa_uq_eval_andor(nullptr, args, nullptr, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "__xa_setq")) {
    return xa_uq_eval_setq(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "function")) {
    [[maybe_unused]] const auto _fnchk = [&]() -> AlVal {
      if (al_is_pair(args)) {
        if (al_is_sym(al_head(args))) {
          return xa_uq_chk_fn_val(al_head(args), env, state);
        } else {
          return xa_uq_chk_quote_fn(al_head(args), env, state);
        }
      } else {
        return true;
      }
    }();
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else if (al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "values")) {
    if (al_equal(hn, "return-val")) {
      return xa_uq_eval_fn_args(
        args,
        int64_t{0},
        nullptr,
        hn,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-err")), kstk),
        state
      );
    } else {
      return xa_uq_eval_fn_args(
        args,
        int64_t{0},
        nullptr,
        hn,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("drop-shared"), env), kstk),
        state
      );
    }
  } else {
    return xa_uq_eval_call(hn, args, borrow_p, env, dead, uid, kstk, state);
  }
}

/// Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
/// before binding all vars.
[[nodiscard]] AlVal xa_uq_eval_let(auto bnds, auto body, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(bnds)) {
    return xa_uq_eval_seq(body, env, dead, uid, kstk, state);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_pair(al_tail(b0)))) {
      return xa_uq_eval_let(al_tail(bnds), body, env, dead, uid, kstk, state);
    } else {
      return xa_uq_eval(
        al_nth(int64_t{1}, b0),
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("let-bnd"), b0, nullptr, al_tail(bnds), body, env), kstk),
        state
      );
    }
  }
}

/// Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next.
[[nodiscard]] AlVal xa_uq_eval_letstar(auto bnds, auto body, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(bnds)) {
    return xa_uq_eval_seq(body, env, dead, uid, kstk, state);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_pair(al_tail(b0)))) {
      return xa_uq_eval_letstar(al_tail(bnds), body, env, dead, uid, kstk, state);
    } else {
      return xa_uq_eval(
        al_nth(int64_t{1}, b0),
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("letstar-bnd"), b0, al_tail(bnds), body, env), kstk),
        state
      );
    }
  }
}

/// Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state.
[[nodiscard]] AlVal xa_uq_eval_if(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  const auto argc = xa_list_len(args);
  if ((argc < int64_t{2}) || (argc > int64_t{3})) {
    return xa_uq_eval_fn_args(
      args,
      int64_t{0},
      nullptr,
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("drop-shared"), env), kstk),
      state
    );
  } else {
    const auto tst = al_head(args);
    const auto els = al_if(al_equal(argc, int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    return xa_uq_eval(
      tst,
      al_is_sym(tst),
      env,
      dead,
      uid,
      al_cons(al_list(
        al_sym("if-thn"),
        al_nth(int64_t{1}, args),
        els,
        al_equal(argc, int64_t{3}),
        env
      ), kstk),
      state
    );
  }
}

/// Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms.
[[nodiscard]] AlVal xa_uq_eval_cond(auto cls, auto env, auto tdead, auto rootuids, auto accdead, auto accval, auto uid, auto kstk, auto state) {
  if (al_is_null(cls)) {
    const auto fdead = al_if(al_is_null(accdead), [&]() { return tdead; }, [&]() { return xa_uq_dead_join(al_tail(tdead), rootuids, accdead); });
    return xa_uq_cont(
      al_if(al_is_null(accdead), [&]() { return al_sym("shared"); }, [&]() { return xa_uq_join_vals(accval, al_sym("shared")); }),
      fdead,
      uid,
      kstk,
      state
    );
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_uq_eval_cond(al_tail(cls), env, tdead, rootuids, accdead, accval, uid, kstk, state);
    } else {
      const auto tst = al_head(cl);
      const auto hasb = al_is_pair(al_tail(cl));
      const auto isdef = al_and(
        hasb,
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(cls)),
            [&]() -> AlVal {
              return xa_typ_cond_catch_all_p(tst, xa_uq_env_vars(env), al_nth(int64_t{0}, state));
            }
          );
        }
      );
      return xa_uq_eval(
        tst,
        al_if(al_truthy(hasb), [&]() { return al_is_sym(tst); }, [&]() { return nullptr; }),
        env,
        tdead,
        uid,
        al_cons(al_list(al_sym("cond-tst"), cl, al_tail(cls), isdef, env, rootuids, accdead, accval), kstk),
        state
      );
    }
  }
}

/// Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`.
[[nodiscard]] AlVal xa_uq_eval_case(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(al_is_pair(args))) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else {
    const auto keye = al_head(args);
    return xa_uq_eval(
      keye,
      al_is_sym(keye),
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("case-key"), al_tail(args), env), kstk),
      state
    );
  }
}

/// Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values.
[[nodiscard]] AlVal xa_uq_eval_case_cls(auto cls, auto hasdef, auto predead, auto accdead, auto accval, auto env, auto uid, auto kstk, auto state) {
  if (al_is_null(cls)) {
    const auto fdead = [&]() -> AlVal {
      if (al_is_null(accdead)) {
        return predead;
      } else if (al_truthy(hasdef)) {
        return accdead;
      } else {
        return xa_uq_dead_join(al_tail(predead), al_tail(predead), accdead);
      }
    }();
    const auto fval = [&]() -> AlVal {
      if (al_is_null(accdead)) {
        return al_sym("shared");
      } else if (al_truthy(hasdef)) {
        return accval;
      } else {
        return xa_uq_join_vals(accval, al_sym("shared"));
      }
    }();
    return xa_uq_cont(fval, fdead, uid, kstk, state);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return xa_uq_eval_case_cls(
        al_tail(cls),
        hasdef,
        predead,
        accdead,
        accval,
        env,
        uid,
        kstk,
        state
      );
    } else {
      const auto nd = al_or(hasdef, [&]() -> AlVal { return xa_case_is_def_head_p(al_head(cl)); });
      return xa_uq_eval_seq(
        al_tail(cl),
        env,
        predead,
        uid,
        al_cons(al_list(al_sym("case-cl"), al_tail(cls), nd, predead, accdead, accval, env), kstk),
        state
      );
    }
  }
}

/// Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
/// joining consumed sets).
[[nodiscard]] AlVal xa_uq_eval_andor(auto isand, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(args)) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else if (al_is_null(al_tail(args))) {
    return xa_uq_eval(
      al_head(args),
      al_if(al_truthy(isand), [&]() { return borrow_p; }, [&]() { return nullptr; }),
      env,
      dead,
      uid,
      kstk,
      state
    );
  } else {
    const auto e0 = al_head(args);
    return xa_uq_eval(
      e0,
      al_if(al_truthy(isand), [&]() { return al_is_sym(e0); }, [&]() { return nullptr; }),
      env,
      dead,
      uid,
      al_cons(al_list(
        al_sym("andor"),
        isand,
        al_tail(args),
        al_if(al_truthy(isand), [&]() { return borrow_p; }, [&]() { return nullptr; }),
        env
      ), kstk),
      state
    );
  }
}

/// Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`.
[[nodiscard]] AlVal xa_uq_eval_setq(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(al_is_pair(args))) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else {
    const auto v = al_head(args);
    if (al_is_sym(v)) {
      const auto vn = al_str(v);
      const auto hit = xa_avl_get(vn, xa_uq_env_vars(env));
      [[maybe_unused]] const auto _pchk = xa_borp_chk_setq(vn, hit, kstk);
      if ((xa_uq_env_adepth(env) > int64_t{0}) &&
        (al_is_null(hit) || (al_nth(int64_t{2}, al_tail(hit)) < xa_uq_env_adepth(env)))) {
        throw std::runtime_error(al_str("with-arena forbids mutating outer/global state"));
      } else if ((!al_is_null(hit)) && al_truthy(xa_bor_slot_p(al_nth(int64_t{0}, al_tail(hit))))) {
        return xa_bor_err_slot(vn, al_nth(int64_t{0}, al_tail(hit)), "be assigned");
      } else if ((!al_is_null(hit)) && (!(al_is_null(al_nth(int64_t{0}, al_tail(hit)))))) {
        throw std::runtime_error(al_str(al_cat("Uniqueness error: cannot assign to unique variable ", vn)));
      } else if (al_is_pair(al_tail(args))) {
        return xa_uq_eval(
          al_nth(int64_t{1}, args),
          nullptr,
          env,
          dead,
          uid,
          al_cons(al_list(al_sym("drop-shared"), env, al_sym("setq")), kstk),
          state
        );
      } else {
        return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
      }
    } else if (al_is_pair(al_tail(args))) {
      return xa_uq_eval(
        al_nth(int64_t{1}, args),
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("drop-shared"), env, al_sym("setq")), kstk),
        state
      );
    } else {
      return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
    }
  }
}

/// Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
/// a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
[[nodiscard]] AlVal xa_uq_eval_fn_args(auto args, auto idx, auto pu, auto fname, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(args)) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else {
    const auto pt = al_if(al_is_null(pu), [&]() { return nullptr; }, [&]() { return al_head(pu); });
    const auto rpu = al_if(al_is_null(pu), [&]() { return nullptr; }, [&]() { return al_tail(pu); });
    const auto a0 = [&]() -> AlVal {
      if (al_truthy(xa_bor_slot_p(pt))) {
        return al_head(xa_nt_unproj_args(
          al_list(al_head(args)),
          xa_nth_safe(int64_t{4}, state),
          xa_uq_env_vars(env),
          nullptr
        ));
      } else {
        return al_head(args);
      }
    }();
    return xa_uq_eval(
      a0,
      al_and(xa_bor_slot_p(pt), [&]() -> AlVal { return al_is_sym(a0); }),
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("call-arg"), pt, al_tail(args), (idx + int64_t{1}), rpu, fname, env), kstk),
      state
    );
  }
}

/// Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them.
[[nodiscard]] AlVal xa_uq_collect_ro_borrows(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a0 = al_head(args);
    if (al_is_sym(a0)) {
      const auto nm = al_str(a0);
      const auto hit = xa_avl_get(nm, xa_uq_env_vars(env));
      if ((!al_is_null(hit)) && (!(al_is_null(al_nth(int64_t{0}, al_tail(hit)))))) {
        return xa_uq_collect_ro_borrows(
          al_tail(args),
          env,
          al_cons(al_cons(al_nth(int64_t{3}, al_tail(hit)), nm), acc)
        );
      } else {
        return xa_uq_collect_ro_borrows(al_tail(args), env, acc);
      }
    } else {
      return xa_uq_collect_ro_borrows(al_tail(args), env, acc);
    }
  }
}

/// Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument.
[[nodiscard]] AlVal xa_uq_check_borrows(auto borrows, auto dead) {
  if (al_is_null(borrows)) {
    return true;
  } else {
    const auto b = al_head(borrows);
    if (al_truthy(xa_uq_dead_has_p(al_head(b), dead))) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: cannot consume borrowed unique variable ", al_cat(al_tail(b), " in sibling argument"))));
    } else {
      return xa_uq_check_borrows(al_tail(borrows), dead);
    }
  }
}

/// Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args.
[[nodiscard]] AlVal xa_uq_eval_ro_args_loop(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(args)) {
    return xa_uq_cont(al_sym("shared"), dead, uid, kstk, state);
  } else {
    const auto a0 = al_head(args);
    return xa_uq_eval(
      a0,
      al_is_sym(a0),
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("ro-arg"), al_tail(args), env), kstk),
      state
    );
  }
}

/// Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption.
[[nodiscard]] AlVal xa_uq_eval_ro_args(auto args0, auto env, auto dead, auto uid, auto kstk, auto state) {
  const auto args = xa_nt_unproj_args(args0, xa_nth_safe(int64_t{4}, state), xa_uq_env_vars(env), nullptr);
  const auto bs = xa_uq_collect_ro_borrows(args, env, nullptr);
  return xa_uq_eval_ro_args_loop(
    args,
    env,
    dead,
    uid,
    al_if(al_is_null(bs), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), kstk); }),
    state
  );
}

/// Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
/// borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
/// `!T` owners), guards `v` against sibling consumption, and returns fresh.
[[nodiscard]] AlVal xa_uq_eval_vec_push(auto bhn, auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  const auto ro_arg = xa_nt_unproj_args(
    al_list(al_nth(int64_t{0}, args)),
    xa_nth_safe(int64_t{4}, state),
    xa_uq_env_vars(env),
    nullptr
  );
  const auto bs = xa_uq_collect_ro_borrows(ro_arg, env, nullptr);
  const auto rbase = xa_uq_vecx_res_base(args, env);
  const auto k1 = al_cons(al_list(al_sym("ret-fresh"), rbase), kstk);
  const auto k2 = al_if(al_is_null(bs), [&]() { return k1; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), k1); });
  return xa_uq_eval_ro_args_loop(
    ro_arg,
    env,
    dead,
    uid,
    al_cons(al_list(
      al_sym("call-arg"),
      nullptr,
      al_list(al_nth(int64_t{1}, args)),
      int64_t{1},
      nullptr,
      bhn,
      env
    ), k2),
    state
  );
}

/// Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
/// read-only borrows, updaters, and fresh constructors.
[[nodiscard]] AlVal xa_uq_eval_call(auto hn, auto args, auto borrow_p, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_truthy(xa_nt_cast_head_p(hn)) && al_is_pair(al_tail(args))) {
    return xa_uq_eval(al_nth(int64_t{1}, args), borrow_p, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "__xa_par_vec")) {
    return xa_uq_eval_fn_args(
      args,
      int64_t{0},
      nullptr,
      hn,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("ret-fresh"), "vec"), kstk),
      state
    );
  } else if (al_equal(hn, "__xa_par_ref")) {
    if (al_equal(xa_list_len(args), int64_t{2})) {
      return xa_uq_eval_ro_args(args, env, dead, uid, kstk, state);
    } else {
      return xa_uq_eval_fn_args(
        args,
        int64_t{0},
        nullptr,
        hn,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-shared")), kstk),
        state
      );
    }
  } else if (al_equal(hn, "__xa_par_run") && al_truthy(xa_borp_shape_p(args))) {
    return xa_borp_eval(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "__xa_par_run") || al_equal(hn, "__xa_future")) {
    return xa_uq_eval_fn_args(
      args,
      int64_t{0},
      nullptr,
      hn,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("ret-shared")), kstk),
      state
    );
  } else {
    const auto is_bi = xa_bi_alias_p(hn);
    const auto bhn = al_if(al_truthy(is_bi), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
    const auto vars = xa_uq_env_vars(env);
    const auto funs = al_nth(int64_t{0}, state);
    if (al_is_null(is_bi) && (!(al_is_null(xa_sb_has_p(hn, vars))))) {
      [[maybe_unused]] const auto _chk = xa_uq_sym_readable_ent(hn, nullptr, env, dead);
      return xa_uq_eval_fn_args(
        args,
        int64_t{0},
        nullptr,
        bhn,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("ret-shared")), kstk),
        state
      );
    } else {
      const auto stypes = xa_nth_safe(int64_t{4}, state);
      if ((al_equal(bhn, "map-get-or") || al_equal(bhn, "get-or") || al_equal(bhn, "vec-get-or")) &&
        al_equal(xa_list_len(args), int64_t{3}) &&
        (al_truthy(is_bi) ||
          al_is_null(stypes) ||
          al_is_null(xa_sb_get_val(al_cat(" ?user_std:", bhn), stypes)))) {
        const auto ro_pair = al_cons(al_head(xa_nt_unproj_args(al_list(al_nth(int64_t{0}, args)), stypes, vars, nullptr)), al_list(al_nth(int64_t{1}, args)));
        const auto bs = xa_uq_collect_ro_borrows(ro_pair, env, nullptr);
        const auto k1 = al_cons(al_list(al_sym("ret-shared")), kstk);
        const auto k2 = al_if(al_is_null(bs), [&]() { return k1; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), k1); });
        return xa_uq_eval_ro_args_loop(
          ro_pair,
          env,
          dead,
          uid,
          al_cons(al_list(
            al_sym("call-arg"),
            nullptr,
            al_list(al_nth(int64_t{2}, args)),
            int64_t{2},
            nullptr,
            bhn,
            env
          ), k2),
          state
        );
      } else {
        const auto frec = [&]() -> AlVal {
          if (al_truthy(is_bi)) {
            return nullptr;
          } else {
            const auto fh0 = xa_sb_get_val(hn, funs);
            if (al_is_null(fh0)) {
              return xa_sb_get_val(al_string_downcase(hn), funs);
            } else {
              return fh0;
            }
          }
        }();
        if (!al_is_null(frec)) {
          const auto utbl = al_nth(int64_t{1}, state);
          const auto uhit = xa_uq_utbl_get(hn, utbl);
          const auto pu = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(uhit)); });
          const auto ru = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_tail(al_tail(uhit)); });
          const auto bs = xa_bor_collect_lent(
            xa_nt_unproj_args(args, xa_nth_safe(int64_t{4}, state), vars, nullptr),
            pu,
            env,
            nullptr
          );
          const auto k1 = al_cons(al_list(al_sym("ret-fn"), ru), kstk);
          return xa_uq_eval_fn_args(
            args,
            int64_t{0},
            pu,
            hn,
            env,
            dead,
            uid,
            al_if(al_is_null(bs), [&]() { return k1; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), k1); }),
            state
          );
        } else {
          const auto argc = xa_list_len(args);
          if (al_equal(bhn, "error") || al_equal(bhn, "__xa_contract_fail")) {
            return xa_uq_eval_fn_args(
              args,
              int64_t{0},
              nullptr,
              bhn,
              env,
              dead,
              uid,
              al_cons(al_list(al_sym("ret-err")), kstk),
              state
            );
          } else if (al_equal(argc, int64_t{2}) && al_equal(bhn, "vec-make")) {
            return xa_uq_eval_fn_args(
              al_list(al_head(args)),
              int64_t{0},
              nullptr,
              bhn,
              env,
              dead,
              uid,
              al_cons(al_list(al_sym("vmk-init"), al_nth(int64_t{1}, args), env), kstk),
              state
            );
          } else if (al_equal(argc, int64_t{2}) && al_equal(bhn, "vec-push")) {
            return xa_uq_eval_vec_push(bhn, args, env, dead, uid, kstk, state);
          } else if (al_truthy(xa_uq_apply_vec_p(bhn, args, env, state))) {
            return xa_uq_eval_fn_args(
              args,
              int64_t{0},
              nullptr,
              bhn,
              env,
              dead,
              uid,
              al_cons(al_list(al_sym("ret-fresh"), "vec"), kstk),
              state
            );
          } else if ((al_equal(argc, int64_t{1}) && al_truthy(xa_uq_ro_1arg_p(bhn))) ||
            (al_equal(argc, int64_t{2}) && al_truthy(xa_uq_ro_2arg_p(bhn))) ||
            (al_equal(argc, int64_t{3}) &&
              al_truthy(xa_str_in(bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p"))) ||
            (al_equal(argc, int64_t{4}) &&
              al_truthy(xa_str_in(
                bhn,
                "crc32c-u8-vec",
                "crc32-ieee-u8-vec",
                "adler32-update",
                "ext-bytes-f32-dot-at",
                "ext-bytes-f32-l2-at"
              ))) ||
            (al_equal(argc, int64_t{5}) &&
              al_truthy(xa_str_in(
                bhn,
                "fd-pwrite-u8",
                "fd-pwrite-u8-slice",
                "f32-vec-dot-at",
                "u8-vec-eq-range"
              )))) {
            return xa_uq_eval_ro_args(args, env, dead, uid, kstk, state);
          } else if (xa_uq_ro_upd_idx(bhn, argc) >= int64_t{0}) {
            return xa_uq_eval_ro_upd(bhn, args, xa_uq_ro_upd_idx(bhn, argc), env, dead, uid, kstk, state);
          } else {
            const auto tidx = xa_uq_upd_target_idx(bhn, argc);
            if (tidx >= int64_t{0}) {
              return xa_uq_eval_upd(bhn, args, argc, tidx, env, dead, uid, kstk, state);
            } else {
              const auto fprod = xa_uq_fresh_prod_type(bhn, argc);
              if (!al_is_null(fprod)) {
                const auto rbase = al_if(al_equal(fprod, "!vecx"), [&]() { return xa_uq_vecx_res_base(args, env); }, [&]() { return fprod; });
                if (al_truthy(xa_uq_fresh_ro_p(bhn, argc))) {
                  return xa_uq_eval_ro_args(
                    args,
                    env,
                    dead,
                    uid,
                    al_cons(al_list(al_sym("ret-fresh"), rbase), kstk),
                    state
                  );
                } else {
                  return xa_uq_eval_fn_args(
                    args,
                    int64_t{0},
                    nullptr,
                    bhn,
                    env,
                    dead,
                    uid,
                    al_cons(al_list(al_sym("ret-fresh"), rbase), kstk),
                    state
                  );
                }
              } else {
                [[maybe_unused]] const auto _qchk = al_if(((al_equal(bhn, "funcall") || al_equal(bhn, "apply")) && al_is_pair(args)), [&]() { return xa_uq_chk_quote_fn(al_head(args), env, state); }, [&]() { return true; });
                return xa_uq_eval_fn_args(
                  args,
                  int64_t{0},
                  nullptr,
                  bhn,
                  env,
                  dead,
                  uid,
                  al_cons(al_list(al_sym("ret-shared")), kstk),
                  state
                );
              }
            }
          }
        }
      }
    }
  }
}

/// `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
/// function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
/// spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
[[nodiscard]] AlVal xa_uq_apply_vec_p(auto bhn, auto args, auto env, auto state) {
  return al_and(
    al_equal(bhn, "apply"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(args)),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(args)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto fnm = al_str(al_head(args));
                    return (al_equal(fnm, "__xa_b_vec") ||
                      (al_equal(fnm, "vec") &&
                        al_is_null(xa_sb_has_p(fnm, xa_uq_env_vars(env))) &&
                        al_is_null(xa_sb_get_val(fnm, al_nth(int64_t{0}, state))) &&
                        al_is_null(xa_sb_has_p(fnm, al_nth(int64_t{2}, state)))));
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

/// True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
/// `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
/// vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
[[nodiscard]] AlVal xa_uq_plain_fresh_call_p(auto e, auto env, auto state) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(e)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(e))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto hn = al_str(al_head(e));
                const auto bhn = xa_bi_name(hn);
                const auto args = al_tail(e);
                const auto argc = xa_list_len(args);
                return al_and(
                  al_or(
                    xa_bi_alias_p(hn),
                    [&]() -> AlVal {
                      return (al_is_null(xa_sb_has_p(hn, xa_uq_env_vars(env))) &&
                        al_is_null(xa_sb_get_val(hn, al_nth(int64_t{0}, state))));
                    }
                  ),
                  [&]() -> AlVal {
                    return al_or(
                      (!(al_is_null(xa_uq_fresh_prod_type(bhn, argc)))),
                      [&]() -> AlVal {
                        return al_or(
                          (al_equal(argc, int64_t{2}) && al_equal(bhn, "vec-make")),
                          [&]() -> AlVal {
                            return xa_uq_apply_vec_p(bhn, args, env, state);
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
}

/// `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
/// unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
/// handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
[[nodiscard]] AlVal xa_uq_cont_vmk(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  if (al_eq(kind, al_sym("vmk-init"))) {
    const auto c = xa_uq_consume_any(val, al_nth(int64_t{2}, fr), dead, al_nth(int64_t{3}, state));
    const auto plain = xa_uq_plain_fresh_call_p(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), state);
    return xa_uq_eval(
      al_nth(int64_t{1}, fr),
      nullptr,
      al_nth(int64_t{2}, fr),
      al_tail(c),
      uid,
      al_cons(al_list(al_sym("vmk-chk"), al_nth(int64_t{2}, fr), plain), rem),
      state
    );
  } else if (al_truthy(xa_bor_val_p(val))) {
    return xa_bor_err(val, "be stored in vec-make");
  } else if (al_is_pair(val) &&
    (al_eq(al_head(val), al_sym("uvar")) ||
      (al_eq(al_head(val), al_sym("ufresh")) && al_is_null(al_nth(int64_t{2}, fr))))) {
    throw std::runtime_error(al_str(al_cat("Uniqueness error: vec-make cannot replicate unique value !", al_cat(al_str(al_nth(int64_t{1}, val)), " into every slot"))));
  } else {
    const auto c = xa_uq_consume_any(val, al_nth(int64_t{1}, fr), dead, al_nth(int64_t{3}, state));
    return xa_uq_cont(al_list(al_sym("ufresh"), "vec"), al_tail(c), uid, rem, state);
  }
}

/// Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
/// consuming the target and propagating `'ufresh`.
[[nodiscard]] AlVal xa_uq_eval_upd(auto hn, auto args, [[maybe_unused]] auto argc, auto tidx, auto env, auto dead, auto uid, auto kstk, auto state) {
  const auto targ = al_nth(tidx, args);
  if (al_is_sym(targ)) {
    [[maybe_unused]] const auto _fchk = xa_uq_chk_fn_val(targ, env, state);
    [[maybe_unused]] const auto _alive = xa_uq_sym_readable_ent(al_str(targ), nullptr, env, dead);
    [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(_alive)), [&]() { return xa_bor_err(_alive, al_cat("be updated by ", hn)); }, [&]() { return true; });
    if (al_equal(hn, "f64-vec-axpy")) {
      return xa_uq_eval(
        al_nth(int64_t{0}, args),
        nullptr,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("upd-sym-axpy"), targ, al_nth(int64_t{1}, args), env), kstk),
        state
      );
    } else {
      return xa_uq_eval_fn_args(
        al_tail(args),
        int64_t{0},
        nullptr,
        hn,
        env,
        dead,
        uid,
        al_cons(al_list(al_sym("upd-sym-finish"), hn, targ, env), kstk),
        state
      );
    }
  } else if (al_equal(hn, "f64-vec-axpy")) {
    return xa_uq_eval(
      al_nth(int64_t{0}, args),
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(
        al_sym("upd-cmpd-axpy"),
        al_nth(int64_t{1}, args),
        al_nth(int64_t{2}, args),
        env
      ), kstk),
      state
    );
  } else {
    return xa_uq_eval(
      al_head(args),
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("upd-cmpd-target"), hn, al_tail(args), env), kstk),
      state
    );
  }
}

/// Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
/// `mv-let`, `lambda`, and loops.
[[nodiscard]] AlVal xa_uq_cont(auto val, auto dead, auto uid, auto kstk, auto state) {
  if (al_is_null(kstk)) {
    return al_list(val, dead, uid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_eq(kind, al_sym("seq"))) {
      const auto c = xa_uq_consume_any(val, al_nth(int64_t{2}, fr), dead, al_nth(int64_t{3}, state));
      return xa_uq_eval_seq(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_tail(c),
        uid,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("uniq-cast"))) {
      const auto ubase = al_nth(int64_t{1}, fr);
      const auto msg = al_cat("Uniqueness error: non-unique value bound to !", ubase);
      [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_err(val, al_cat("be bound to the unique binder ", xa_bor_cast_binder(rem))); }, [&]() { return true; });
      const auto c = xa_uq_consume_to_uniq(val, ubase, msg, al_nth(int64_t{2}, fr), dead);
      return xa_uq_cont(al_head(c), al_tail(c), uid, rem, state);
    } else if (al_eq(kind, al_sym("let-bnd"))) {
      const auto b0 = al_nth(int64_t{1}, fr);
      const auto done = al_nth(int64_t{2}, fr);
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto env = al_nth(int64_t{5}, fr);
      const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
      const auto vn = al_str(xa_mac_bnd_var(b0));
      const auto rhs = al_nth(int64_t{1}, b0);
      const auto isuniq = (al_is_pair(rhs) && al_is_sym(al_head(rhs)) && al_equal(al_str(al_head(rhs)), "__xa_uniq"));
      const auto ubase = al_if(al_truthy(isuniq), [&]() { return al_head(al_tail(rhs)); }, [&]() { return nullptr; });
      const auto ndone = al_cons(al_list(
        vn,
        al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_alias_slot(val); }, [&]() { return ubase; })
      ), done);
      if (al_is_null(btodo)) {
        const auto pr = xa_uq_bind_let_list(
          al_reverse(ndone),
          xa_uq_env_vars(env),
          xa_uq_env_ldepth(env),
          xa_uq_env_adepth(env),
          uid
        );
        return xa_uq_eval_seq(
          body,
          xa_uq_env_set_vars(env, al_head(pr)),
          al_tail(c),
          al_tail(pr),
          rem,
          state
        );
      } else {
        const auto bn = al_head(btodo);
        return xa_uq_eval(
          al_nth(int64_t{1}, bn),
          nullptr,
          env,
          al_tail(c),
          uid,
          al_cons(al_list(al_sym("let-bnd"), bn, ndone, al_tail(btodo), body, env), rem),
          state
        );
      }
    } else if (al_eq(kind, al_sym("letstar-bnd"))) {
      const auto b0 = al_nth(int64_t{1}, fr);
      const auto btodo = al_nth(int64_t{2}, fr);
      const auto body = al_nth(int64_t{3}, fr);
      const auto env = al_nth(int64_t{4}, fr);
      const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
      const auto vn = al_str(xa_mac_bnd_var(b0));
      const auto rhs = al_nth(int64_t{1}, b0);
      const auto ubase = al_if((al_is_pair(rhs) && al_is_sym(al_head(rhs)) && al_equal(al_str(al_head(rhs)), "__xa_uniq")), [&]() { return al_head(al_tail(rhs)); }, [&]() { return nullptr; });
      const auto ent = al_list(
        al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_alias_slot(val); }, [&]() { return ubase; }),
        xa_uq_env_ldepth(env),
        xa_uq_env_adepth(env),
        uid
      );
      const auto nenv = xa_uq_env_set_vars(env, xa_avl_put(vn, ent, xa_uq_env_vars(env)));
      return xa_uq_eval_letstar(btodo, body, nenv, al_tail(c), (uid + int64_t{1}), rem, state);
    } else if (al_eq(kind, al_sym("mvlet"))) {
      const auto env = al_nth(int64_t{3}, fr);
      const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
      const auto pnames = xa_pure_param_names(al_nth(int64_t{1}, fr), nullptr);
      const auto pr = [&]() -> AlVal {
        if (al_truthy(xa_bor_val_p(val))) {
          return xa_bor_bind_alias_list(
            pnames,
            xa_uq_env_vars(env),
            xa_uq_env_ldepth(env),
            xa_uq_env_adepth(env),
            uid,
            xa_bor_alias_slot(val)
          );
        } else {
          return xa_uq_bind_shared_list(
            pnames,
            xa_uq_env_vars(env),
            xa_uq_env_ldepth(env),
            xa_uq_env_adepth(env),
            uid
          );
        }
      }();
      return xa_uq_eval_seq(
        al_nth(int64_t{2}, fr),
        xa_uq_env_set_vars(env, al_head(pr)),
        al_tail(c),
        al_tail(pr),
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("lambda-done"))) {
      return xa_uq_cont(al_sym("shared"), dead, uid, rem, state);
    } else if (al_eq(kind, al_sym("while-body"))) {
      const auto wenv = al_nth(int64_t{2}, fr);
      const auto c = xa_uq_consume_any(val, wenv, dead, al_nth(int64_t{3}, state));
      return xa_uq_eval_seq(
        al_nth(int64_t{1}, fr),
        wenv,
        al_tail(c),
        uid,
        al_cons(al_list(al_sym("drop-shared"), wenv), rem),
        state
      );
    } else if (al_eq(kind, al_sym("par-branch"))) {
      return xa_borp_cont(fr, val, dead, uid, rem, state);
    } else if (al_eq(kind, al_sym("drop-shared"))) {
      const auto c = xa_uq_consume_any(val, al_nth(int64_t{1}, fr), dead, al_nth(int64_t{3}, state));
      return xa_uq_cont(xa_bor_drop(val, xa_nth_safe(int64_t{2}, fr)), al_tail(c), uid, rem, state);
    } else {
      return xa_uq_cont2(kind, fr, val, dead, uid, rem, state);
    }
  }
}

/// Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
/// `cond`, and `case` arms.
[[nodiscard]] AlVal xa_uq_cont2(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  if (al_eq(kind, al_sym("if-thn"))) {
    const auto env = al_nth(int64_t{4}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto predead = al_tail(c);
    return xa_uq_eval(
      al_nth(int64_t{1}, fr),
      nullptr,
      env,
      predead,
      uid,
      al_cons(al_list(al_sym("if-els"), al_nth(int64_t{2}, fr), al_nth(int64_t{3}, fr), predead, env), rem),
      state
    );
  } else if (al_eq(kind, al_sym("if-els"))) {
    const auto env = al_nth(int64_t{4}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto predead = al_nth(int64_t{3}, fr);
    if (al_truthy(al_nth(int64_t{2}, fr))) {
      return xa_uq_eval(
        al_nth(int64_t{1}, fr),
        nullptr,
        env,
        predead,
        uid,
        al_cons(al_list(al_sym("if-done"), al_head(c), al_tail(c), predead, env), rem),
        state
      );
    } else {
      return xa_uq_cont(xa_uq_join_vals(al_head(c), al_sym("shared")), al_tail(c), uid, rem, state);
    }
  } else if (al_eq(kind, al_sym("if-done"))) {
    const auto env = al_nth(int64_t{4}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto predead = al_nth(int64_t{3}, fr);
    const auto jdead = xa_uq_dead_join(al_tail(al_tail(c)), al_tail(predead), al_nth(int64_t{2}, fr));
    return xa_uq_cont(xa_uq_join_vals(al_nth(int64_t{1}, fr), al_head(c)), jdead, uid, rem, state);
  } else if (al_eq(kind, al_sym("cond-tst"))) {
    const auto cl = al_nth(int64_t{1}, fr);
    const auto rest = al_nth(int64_t{2}, fr);
    const auto isdef = al_nth(int64_t{3}, fr);
    const auto env = al_nth(int64_t{4}, fr);
    const auto rootuids = al_nth(int64_t{5}, fr);
    const auto accdead = al_nth(int64_t{6}, fr);
    const auto accval = al_nth(int64_t{7}, fr);
    const auto hasb = al_is_pair(al_tail(cl));
    const auto ctst = al_if(al_truthy(hasb), [&]() { return al_cons(val, dead); }, [&]() { return xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state)); });
    const auto ntdead = al_tail(ctst);
    if (al_truthy(hasb)) {
      return xa_uq_eval_seq(
        al_tail(cl),
        env,
        ntdead,
        uid,
        al_cons(al_list(al_sym("cond-arm"), rest, isdef, ntdead, rootuids, accdead, accval, env), rem),
        state
      );
    } else {
      const auto naccdead = al_if(al_is_null(accdead), [&]() { return ntdead; }, [&]() { return xa_uq_dead_join(al_tail(ntdead), rootuids, accdead); });
      const auto naccval = al_if(al_is_null(accdead), [&]() { return xa_bor_tv(val); }, [&]() { return xa_uq_join_vals(accval, xa_bor_tv(val)); });
      return xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state);
    }
  } else if (al_eq(kind, al_sym("cond-arm"))) {
    const auto rest = al_nth(int64_t{1}, fr);
    const auto isdef = al_nth(int64_t{2}, fr);
    const auto ntdead = al_nth(int64_t{3}, fr);
    const auto rootuids = al_nth(int64_t{4}, fr);
    const auto accdead = al_nth(int64_t{5}, fr);
    const auto accval = al_nth(int64_t{6}, fr);
    const auto env = al_nth(int64_t{7}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto naccdead = al_if(al_is_null(accdead), [&]() { return al_tail(c); }, [&]() { return xa_uq_dead_join(al_tail(al_tail(c)), rootuids, accdead); });
    const auto naccval = al_if(al_is_null(accdead), [&]() { return al_head(c); }, [&]() { return xa_uq_join_vals(accval, al_head(c)); });
    if (al_truthy(isdef)) {
      const auto fdead = xa_uq_dead_join(al_tail(ntdead), rootuids, naccdead);
      return xa_uq_cont(naccval, fdead, uid, rem, state);
    } else {
      return xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state);
    }
  } else if (al_eq(kind, al_sym("case-key"))) {
    const auto env = al_nth(int64_t{2}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    return xa_uq_eval_case_cls(
      al_nth(int64_t{1}, fr),
      nullptr,
      al_tail(c),
      nullptr,
      al_sym("err"),
      env,
      uid,
      rem,
      state
    );
  } else if (al_eq(kind, al_sym("case-cl"))) {
    const auto env = al_nth(int64_t{6}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto predead = al_nth(int64_t{3}, fr);
    const auto accdead = al_nth(int64_t{4}, fr);
    const auto accval = al_nth(int64_t{5}, fr);
    const auto naccdead = al_if(al_is_null(accdead), [&]() { return al_tail(c); }, [&]() { return xa_uq_dead_join(al_tail(al_tail(c)), al_tail(predead), accdead); });
    const auto naccval = al_if(al_is_null(accdead), [&]() { return al_head(c); }, [&]() { return xa_uq_join_vals(accval, al_head(c)); });
    return xa_uq_eval_case_cls(
      al_nth(int64_t{1}, fr),
      al_nth(int64_t{2}, fr),
      predead,
      naccdead,
      naccval,
      env,
      uid,
      rem,
      state
    );
  } else {
    return xa_uq_cont3(kind, fr, val, dead, uid, rem, state);
  }
}

/// Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
/// borrows, and return-ownership frames.
[[nodiscard]] AlVal xa_uq_cont3(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  if (al_eq(kind, al_sym("andor"))) {
    const auto isand = al_nth(int64_t{1}, fr);
    const auto rest = al_nth(int64_t{2}, fr);
    const auto borrow_p = al_nth(int64_t{3}, fr);
    const auto env = al_nth(int64_t{4}, fr);
    const auto c = al_if(al_truthy(isand), [&]() { return al_cons(val, dead); }, [&]() { return xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state)); });
    const auto rem2 = al_if((al_is_null(isand) && al_truthy(xa_bor_val_p(val))), [&]() { return al_cons(al_list(al_sym("bor-join"), val), rem); }, [&]() { return rem; });
    if (al_is_null(al_tail(rest))) {
      return xa_uq_eval(
        al_head(rest),
        borrow_p,
        env,
        al_tail(c),
        uid,
        al_if(al_truthy(borrow_p), [&]() { return rem2; }, [&]() { return al_cons(al_list(al_sym("drop-shared"), env, al_sym("andor")), rem2); }),
        state
      );
    } else {
      return xa_uq_eval_andor(isand, rest, borrow_p, env, al_tail(c), uid, rem2, state);
    }
  } else if (al_eq(kind, al_sym("call-arg"))) {
    const auto pt = al_nth(int64_t{1}, fr);
    const auto rest = al_nth(int64_t{2}, fr);
    const auto idx = al_nth(int64_t{3}, fr);
    const auto rpu = al_nth(int64_t{4}, fr);
    const auto fname = al_nth(int64_t{5}, fr);
    const auto env = al_nth(int64_t{6}, fr);
    [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_call_arg(val, pt, idx, fname); }, [&]() { return true; });
    const auto c = [&]() -> AlVal {
      if (al_is_null(pt) || al_truthy(xa_bor_slot_p(pt))) {
        return xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
      } else {
        const auto emsg = al_if(al_equal(pt, "!any"), [&]() { return al_cat("Uniqueness error: non-unique value passed to !T param of ", fname); }, [&]() { return al_cat("Uniqueness error: non-unique value passed to !param of ", al_cat(fname, al_cat(" (expected !", al_cat(pt, ")")))); });
        return xa_uq_consume_to_uniq(val, pt, emsg, env, dead);
      }
    }();
    return xa_uq_eval_fn_args(rest, idx, rpu, fname, env, al_tail(c), uid, rem, state);
  } else if (al_eq(kind, al_sym("ro-arg"))) {
    const auto rest = al_nth(int64_t{1}, fr);
    const auto env = al_nth(int64_t{2}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    return xa_uq_eval_ro_args_loop(rest, env, al_tail(c), uid, rem, state);
  } else if (al_eq(kind, al_sym("chk-borrows"))) {
    [[maybe_unused]] const auto _ok = xa_uq_check_borrows(al_nth(int64_t{1}, fr), dead);
    return xa_uq_cont(val, dead, uid, rem, state);
  } else if (al_eq(kind, al_sym("ro-upd-target"))) {
    return xa_uq_eval(
      al_nth(int64_t{1}, fr),
      nullptr,
      al_nth(int64_t{2}, fr),
      dead,
      uid,
      rem,
      state
    );
  } else if (al_eq(kind, al_sym("ro-upd-done"))) {
    [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_err(val, al_cat("be updated by ", al_nth(int64_t{3}, fr))); }, [&]() { return true; });
    const auto c = xa_uq_consume_any(val, al_nth(int64_t{1}, fr), dead, al_nth(int64_t{3}, state));
    const auto wasu = (al_is_pair(al_head(c)) && al_eq(al_head(al_head(c)), al_sym("ufresh")));
    return xa_uq_cont(
      al_if(al_truthy(wasu), [&]() { return al_list(al_sym("ufresh"), al_nth(int64_t{2}, fr)); }, [&]() { return al_sym("shared"); }),
      al_tail(c),
      uid,
      rem,
      state
    );
  } else if (al_eq(kind, al_sym("ret-shared"))) {
    return xa_uq_cont(al_sym("shared"), dead, uid, rem, state);
  } else if (al_eq(kind, al_sym("bor-join"))) {
    return xa_uq_cont(xa_uq_join_vals(al_nth(int64_t{1}, fr), val), dead, uid, rem, state);
  } else if (al_eq(kind, al_sym("ret-err"))) {
    return xa_uq_cont(al_sym("err"), dead, uid, rem, state);
  } else if (al_eq(kind, al_sym("ret-fresh"))) {
    return xa_uq_cont(al_list(al_sym("ufresh"), al_nth(int64_t{1}, fr)), dead, uid, rem, state);
  } else if (al_eq(kind, al_sym("ret-fn"))) {
    const auto ru = al_nth(int64_t{1}, fr);
    return xa_uq_cont(
      al_if(al_is_null(ru), [&]() { return al_sym("shared"); }, [&]() { return al_list(al_sym("ufresh"), ru); }),
      dead,
      uid,
      rem,
      state
    );
  } else {
    return xa_uq_cont4(kind, fr, val, dead, uid, rem, state);
  }
}

/// Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
/// `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
/// place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
/// own fallback too) always returns a freshly allocated vector, an empty one included.
[[nodiscard]] AlVal xa_uq_cont4(auto kind, auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  if (al_eq(kind, al_sym("upd-sym-axpy"))) {
    const auto targ = al_nth(int64_t{1}, fr);
    const auto a1 = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    return xa_uq_eval(
      a1,
      al_is_sym(a1),
      env,
      al_tail(c),
      uid,
      al_cons(al_list(al_sym("upd-sym-finish"), "f64-vec-axpy", targ, env), rem),
      state
    );
  } else if (al_eq(kind, al_sym("upd-sym-finish"))) {
    const auto hn = al_nth(int64_t{1}, fr);
    const auto targ = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    const auto cs = al_if(al_equal(hn, "f64-vec-axpy"), [&]() { return al_cons(val, dead); }, [&]() { return xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state)); });
    const auto c1 = xa_uq_sym_readable_ent(al_str(targ), nullptr, env, al_tail(cs));
    if (al_is_pair(c1) && al_eq(al_head(c1), al_sym("uvar"))) {
      const auto cu = xa_uq_consume_any(c1, env, al_tail(cs), al_nth(int64_t{3}, state));
      return xa_uq_cont(
        al_list(al_sym("ufresh"), xa_uq_upd_result_base(hn, al_nth(int64_t{1}, c1))),
        al_tail(cu),
        uid,
        rem,
        state
      );
    } else if (al_equal(hn, "f64-vec-axpy")) {
      return xa_uq_cont(al_list(al_sym("ufresh"), "f64-vec"), al_tail(cs), uid, rem, state);
    } else {
      return xa_uq_cont(al_sym("shared"), al_tail(cs), uid, rem, state);
    }
  } else if (al_eq(kind, al_sym("upd-cmpd-axpy"))) {
    const auto a1 = al_nth(int64_t{1}, fr);
    const auto a2 = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto bs = xa_uq_collect_ro_borrows(al_list(a1), env, nullptr);
    return xa_uq_eval(
      a1,
      al_is_sym(a1),
      env,
      al_tail(c),
      uid,
      al_cons(al_list(al_sym("upd-cmpd-axpy2"), a2, env, bs), rem),
      state
    );
  } else if (al_eq(kind, al_sym("upd-cmpd-axpy2"))) {
    const auto env = al_nth(int64_t{2}, fr);
    const auto bs = al_nth(int64_t{3}, fr);
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto k3 = al_cons(al_list(al_sym("upd-cmpd-axpy3"), env), rem);
    return xa_uq_eval(
      al_nth(int64_t{1}, fr),
      nullptr,
      env,
      al_tail(c),
      uid,
      al_if(al_is_null(bs), [&]() { return k3; }, [&]() { return al_cons(al_list(al_sym("chk-borrows"), bs), k3); }),
      state
    );
  } else if (al_eq(kind, al_sym("upd-cmpd-axpy3"))) {
    const auto c = xa_uq_consume_any(val, al_nth(int64_t{1}, fr), dead, al_nth(int64_t{3}, state));
    [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_err(val, "be updated by f64-vec-axpy"); }, [&]() { return true; });
    return xa_uq_cont(al_list(al_sym("ufresh"), "f64-vec"), al_tail(c), uid, rem, state);
  } else if (al_eq(kind, al_sym("upd-cmpd-target"))) {
    const auto hn = al_nth(int64_t{1}, fr);
    const auto rest = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    [[maybe_unused]] const auto _bchk = al_if(al_truthy(xa_bor_val_p(val)), [&]() { return xa_bor_err(val, al_cat("be updated by ", hn)); }, [&]() { return true; });
    const auto c = xa_uq_consume_any(val, env, dead, al_nth(int64_t{3}, state));
    const auto v0 = al_head(c);
    const auto resbase = al_if((al_is_pair(v0) && al_eq(al_head(v0), al_sym("ufresh"))), [&]() { return xa_uq_upd_result_base(hn, al_nth(int64_t{1}, v0)); }, [&]() { return nullptr; });
    return xa_uq_eval_fn_args(
      rest,
      int64_t{0},
      nullptr,
      hn,
      env,
      al_tail(c),
      uid,
      al_cons(al_list(al_sym("upd-cmpd-done"), resbase), rem),
      state
    );
  } else if (al_eq(kind, al_sym("vmk-init")) || al_eq(kind, al_sym("vmk-chk"))) {
    return xa_uq_cont_vmk(kind, fr, val, dead, uid, rem, state);
  } else {
    const auto resbase = al_nth(int64_t{1}, fr);
    return xa_uq_cont(
      al_if(al_is_null(resbase), [&]() { return al_sym("shared"); }, [&]() { return al_list(al_sym("ufresh"), resbase); }),
      dead,
      uid,
      rem,
      state
    );
  }
}

/// Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids.
[[nodiscard]] AlVal xa_uq_bind_let_list(auto pairs, auto vars, auto ld, auto ad, auto uid) {
  if (al_is_null(pairs)) {
    return al_cons(vars, uid);
  } else {
    const auto p = al_head(pairs);
    const auto vn = al_nth(int64_t{0}, p);
    const auto ub = al_nth(int64_t{1}, p);
    const auto ent = al_list(ub, ld, ad, uid);
    return xa_uq_bind_let_list(
      al_tail(pairs),
      xa_avl_put(vn, ent, vars),
      ld,
      ad,
      (uid + int64_t{1})
    );
  }
}

/// Checks whether a function name in `utbl` declares at least one `!unique` parameter.
[[nodiscard]] AlVal xa_uq_fn_has_uparam_p(auto nm, auto utbl) {
  const auto uhit = xa_uq_utbl_get(nm, utbl);
  return al_and(
    (!al_is_null(uhit)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(al_tail(uhit))),
        [&]() -> AlVal {
          return xa_uq_any_nonnull_p(al_head(al_tail(uhit)));
        }
      );
    }
  );
}

/// Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions.
[[nodiscard]] AlVal xa_uq_upset_add(auto nm, auto sm, auto lm) {
  const auto low = al_string_downcase(nm);
  const auto sm1 = al_put(sm, al_sym(nm), true);
  const auto sm2 = al_if(al_equal(low, nm), [&]() { return sm1; }, [&]() { return al_put(sm1, al_sym(low), true); });
  return al_cons(sm2, al_put(lm, low, true));
}

/// Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names.
[[nodiscard]] AlVal xa_uq_upset_from_list(auto fns, auto utbl, auto sm, auto lm) {
  if (al_is_null(fns)) {
    if (al_len(sm) == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(sm, lm);
    }
  } else {
    const auto fn = al_head(fns);
    if (al_truthy(xa_uq_fn_has_uparam_p(fn, utbl))) {
      const auto pr = xa_uq_upset_add(fn, sm, lm);
      return xa_uq_upset_from_list(al_tail(fns), utbl, al_head(pr), al_tail(pr));
    } else {
      return xa_uq_upset_from_list(al_tail(fns), utbl, sm, lm);
    }
  }
}

/// Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions.
[[nodiscard]] AlVal xa_uq_upset_from_keys(auto ks, auto utbl, auto sm, auto lm) {
  if (al_is_null(ks)) {
    if (al_len(sm) == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(sm, lm);
    }
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) &&
      (!((al_len(k) >= int64_t{2}) && al_string_eq_at(k, int64_t{0}, " ?"))) &&
      al_truthy(xa_uq_fn_has_uparam_p(k, utbl))) {
      const auto pr = xa_uq_upset_add(k, sm, lm);
      return xa_uq_upset_from_keys(al_tail(ks), utbl, al_head(pr), al_tail(pr));
    } else {
      return xa_uq_upset_from_keys(al_tail(ks), utbl, sm, lm);
    }
  }
}

/// Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist).
[[nodiscard]] AlVal xa_uq_build_upset(auto utbl) {
  if (al_is_null(utbl)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl))) {
    return xa_uq_upset_from_list(xa_sb_get_val(" ?uq_pfns", utbl), utbl, AlMap{}, AlMap{});
  } else {
    return xa_uq_upset_from_keys(al_map_keys(utbl), utbl, AlMap{}, AlMap{});
  }
}

/// Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded).
[[nodiscard]] AlVal xa_uq_sym_in_upset_p(auto a, auto sm, auto lm) {
  if (al_has(sm, a)) {
    return true;
  } else {
    const auto s = al_str(a);
    const auto n = al_len(s);
    return al_and(
      xa_str_has_upper_p(s, int64_t{0}, n),
      [&]() -> AlVal {
        return al_has(lm, al_string_downcase(s));
      }
    );
  }
}

/// Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function.
[[nodiscard]] AlVal xa_uq_mentions_spine(auto e, auto stk, auto sm, auto lm) {
  if (al_is_pair(e)) {
    const auto a = al_head(e);
    if (al_is_pair(a)) {
      return xa_uq_mentions_spine(al_tail(e), al_cons(a, stk), sm, lm);
    } else if (al_is_sym(a)) {
      if (al_truthy(xa_uq_sym_in_upset_p(a, sm, lm))) {
        return true;
      } else {
        return xa_uq_mentions_spine(al_tail(e), stk, sm, lm);
      }
    } else {
      return xa_uq_mentions_spine(al_tail(e), stk, sm, lm);
    }
  } else if (al_is_sym(e) && al_truthy(xa_uq_sym_in_upset_p(e, sm, lm))) {
    return true;
  } else {
    return xa_uq_mentions_loop(stk, sm, lm);
  }
}

/// Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`).
[[nodiscard]] AlVal xa_uq_mentions_loop(auto stk, auto sm, auto lm) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_null(al_is_pair(e))) {
      if (al_is_sym(e) && al_truthy(xa_uq_sym_in_upset_p(e, sm, lm))) {
        return true;
      } else {
        return xa_uq_mentions_loop(al_tail(stk), sm, lm);
      }
    } else if (al_eq(al_head(e), al_sym("quote"))) {
      if (al_is_pair(al_tail(e)) &&
        al_is_sym(al_head(al_tail(e))) &&
        al_truthy(xa_uq_sym_in_upset_p(al_head(al_tail(e)), sm, lm))) {
        return true;
      } else {
        return xa_uq_mentions_loop(al_tail(stk), sm, lm);
      }
    } else if (al_eq(al_head(e), al_sym("__xa_vec_lit"))) {
      return xa_uq_mentions_loop(al_tail(stk), sm, lm);
    } else {
      return xa_uq_mentions_spine(e, al_tail(stk), sm, lm);
    }
  }
}

/// Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
/// proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
[[nodiscard]] AlVal xa_uq_check_funs_fast(auto names, auto funs, auto utbl, auto globs, auto stypes, auto saw_hasu, auto hasu_map, auto upset) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
      return xa_uq_check_funs_fast(
        al_tail(names),
        funs,
        utbl,
        globs,
        stypes,
        saw_hasu,
        hasu_map,
        upset
      );
    } else {
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      const auto uhit = xa_uq_utbl_get(fn, utbl);
      const auto pu = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(uhit)); });
      const auto ru = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_tail(al_tail(uhit)); });
      const auto need = al_or(
        (!al_is_null(pu)),
        [&]() -> AlVal {
          return al_or(
            (!al_is_null(ru)),
            [&]() -> AlVal {
              return al_or(
                al_if(al_truthy(saw_hasu), [&]() { return ((!al_is_null(hasu_map)) && al_has(hasu_map, fn)); }, [&]() { return xa_uq_scan_exprs_p(body); }),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(upset)),
                    [&]() -> AlVal {
                      return xa_uq_mentions_loop(body, al_head(upset), al_tail(upset));
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_is_null(need)) {
        return xa_uq_check_funs_fast(
          al_tail(names),
          funs,
          utbl,
          globs,
          stypes,
          saw_hasu,
          hasu_map,
          upset
        );
      } else {
        const auto bp = xa_uq_bind_params(params, xa_bor_env_pu(pu, fn, nullptr), nullptr, int64_t{1});
        const auto env0 = al_list(al_head(bp), int64_t{0}, int64_t{0}, int64_t{0});
        const auto res = xa_uq_eval_seq(
          body,
          env0,
          al_cons(nullptr, nullptr),
          al_tail(bp),
          nullptr,
          al_list(funs, utbl, globs, fn, stypes)
        );
        [[maybe_unused]] const auto _bret = al_if(al_truthy(xa_bor_val_p(al_nth(int64_t{0}, res))), [&]() { return xa_bor_err(al_nth(int64_t{0}, res), "be returned"); }, [&]() { return true; });
        [[maybe_unused]] const auto _rchk = [&]() -> AlVal {
          if (al_is_null(ru)) {
            return true;
          } else {
            return xa_uq_consume_to_uniq(
              al_nth(int64_t{0}, res),
              ru,
              al_cat("Uniqueness error in ", al_cat(fn, al_cat(": return must be unique !", ru))),
              env0,
              al_nth(int64_t{1}, res)
            );
          }
        }();
        return xa_uq_check_funs_fast(
          al_tail(names),
          funs,
          utbl,
          globs,
          stypes,
          saw_hasu,
          hasu_map,
          upset
        );
      }
    }
  }
}

/// `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error).
[[nodiscard]] AlVal xa_uq_check_chunk_worker(auto task) {
  return xa_uq_check_funs_fast(
    al_at_c<0>(task),
    al_at_c<1>(task),
    al_at_c<2>(task),
    al_at_c<3>(task),
    al_at_c<4>(task),
    al_at_c<5>(task),
    al_at_c<6>(task),
    al_at_c<7>(task)
  );
}

/// Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`.
[[nodiscard]] AlVal xa_uq_mk_check_tasks(auto chunks, auto funs, auto utbl, auto globs, auto stypes, auto saw_hasu, auto hasu_map, auto upset, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_uq_mk_check_tasks(
      al_tail(chunks),
      funs,
      utbl,
      globs,
      stypes,
      saw_hasu,
      hasu_map,
      upset,
      al_cons(std::vector<AlVal>{
        al_head(chunks),
        funs,
        utbl,
        globs,
        stypes,
        saw_hasu,
        hasu_map,
        upset,
      }, acc)
    );
  }
}

/// Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
/// functions) so smaller compiles never pay an early multicore promotion barrier.
[[nodiscard]] AlVal xa_uq_check_funs_par(auto names, auto funs, auto utbl, auto globs, auto stypes, auto sb) {
  const auto saw_hasu = xa_sb_has_p(" ?saw_uq_hasu", utbl);
  const auto saw_ment = xa_sb_has_p(" ?saw_uq_mentions", utbl);
  const auto hasu_map = al_if(al_truthy(saw_hasu), [&]() { return xa_sb_get_val(" ?uq_hasu_funs", utbl); }, [&]() { return nullptr; });
  const auto upset = al_if(al_truthy(saw_ment), [&]() { return nullptr; }, [&]() { return xa_uq_build_upset(utbl); });
  const auto n = xa_list_len(names);
  if (al_is_null(sb) && (!al_is_null(upset)) && (n >= int64_t{1024})) {
    const auto nw = int64_t{8};
    const auto chunks = xa_o2_split_names_loop(names, nw, al_fx_div(n, nw), al_mod(n, nw), nullptr);
    const auto tasks = xa_uq_mk_check_tasks(
      chunks,
      funs,
      utbl,
      globs,
      stypes,
      saw_hasu,
      hasu_map,
      upset,
      nullptr
    );
    [[maybe_unused]] const auto _rv = al_pmap(xa_uq_check_chunk_worker, tasks);
    return true;
  } else {
    return xa_uq_check_funs_fast(names, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset);
  }
}

/// Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
/// return annotations.
[[nodiscard]] AlVal xa_uq_check_funs_loop(auto names, auto funs, auto utbl, auto globs, auto stypes) {
  return xa_uq_check_funs_par(names, funs, utbl, globs, stypes, true);
}

/// Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions.
[[nodiscard]] AlVal xa_uq_check_tops_loop(auto tops, auto funs, auto utbl, auto globs, auto stypes, auto dead, auto uid) {
  if (al_is_null(tops)) {
    return true;
  } else {
    const auto e = al_head(tops);
    const auto res = xa_uq_eval(
      e,
      nullptr,
      al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0}),
      dead,
      uid,
      nullptr,
      al_list(funs, utbl, globs, "<top-level>", stypes)
    );
    const auto c = xa_uq_consume_any(
      al_nth(int64_t{0}, res),
      al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0}),
      al_nth(int64_t{1}, res),
      "<top-level>"
    );
    return xa_uq_check_tops_loop(
      al_tail(tops),
      funs,
      utbl,
      globs,
      stypes,
      al_tail(c),
      al_nth(int64_t{2}, res)
    );
  }
}

/// Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits).
[[nodiscard]] AlVal xa_uq_mask_to_pu(auto umask, auto idx, auto ar, auto acc) {
  if (idx >= ar) {
    return al_reverse(acc);
  } else {
    const auto is_u = al_if((idx < int64_t{60}), [&]() { return (!(al_equal((umask & al_shl(int64_t{1}, idx)), int64_t{0}))); }, [&]() { return nullptr; });
    return xa_uq_mask_to_pu(
      umask,
      (idx + int64_t{1}),
      ar,
      al_cons(al_if(al_truthy(is_u), [&]() { return "!any"; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
/// enforce `!T` ownership.
[[nodiscard]] AlVal xa_uq_build_tbl_loop(auto ks, auto globs, auto funs, auto utbl) {
  if (al_is_null(ks)) {
    return utbl;
  } else {
    const auto k = al_head(ks);
    if ((al_len(k) >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?xu ")) {
      const auto nm = al_sub(k, int64_t{5}, al_len(k));
      const auto vhit = xa_sb_get(k, globs);
      const auto umask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      if (al_is_int(umask) && (umask > int64_t{0})) {
        const auto fhit = xa_sb_get(nm, funs);
        if ((!al_is_null(fhit)) && al_is_null(xa_sb_has_p(nm, utbl))) {
          const auto ar = al_nth(int64_t{1}, al_tail(fhit));
          if (ar > int64_t{0}) {
            const auto pu = xa_uq_mask_to_pu(umask, int64_t{0}, ar, nullptr);
            const auto ut1 = xa_sb_put(" ?has_uniq", true, xa_sb_put(nm, al_cons(pu, nullptr), utbl));
            const auto ut2 = al_if(al_truthy(xa_sb_has_p(" ?saw_fnmeta", ut1)), [&]() { return xa_sb_put(" ?uq_pfns", al_cons(nm, xa_sb_get_val(" ?uq_pfns", ut1)), ut1); }, [&]() { return ut1; });
            return xa_uq_build_tbl_loop(al_tail(ks), globs, funs, ut2);
          } else {
            return xa_uq_build_tbl_loop(al_tail(ks), globs, funs, utbl);
          }
        } else {
          return xa_uq_build_tbl_loop(al_tail(ks), globs, funs, utbl);
        }
      } else {
        return xa_uq_build_tbl_loop(al_tail(ks), globs, funs, utbl);
      }
    } else {
      return xa_uq_build_tbl_loop(al_tail(ks), globs, funs, utbl);
    }
  }
}

/// Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`.
[[nodiscard]] AlVal xa_uq_build_tbl(auto funs, auto utbl, auto globs) {
  if (al_is_null(globs) || al_truthy(xa_sb_has_p(" ?no_xu", utbl))) {
    return utbl;
  } else {
    const auto ks = al_map_keys(globs);
    return xa_bor_build_ext(ks, globs, funs, utbl, xa_uq_build_tbl_loop(ks, globs, funs, utbl));
  }
}

/// Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature.
[[nodiscard]] AlVal xa_uq_utbl_any_nonnil_p(auto ks, auto utbl) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_get_val(al_head(ks), utbl)))) {
    return true;
  } else {
    return xa_uq_utbl_any_nonnil_p(al_tail(ks), utbl);
  }
}

/// Fast-path check testing whether the module has any `!T`-annotated function signatures.
[[nodiscard]] AlVal xa_uq_utbl_nonempty_p(auto utbl) {
  if (al_is_null(utbl)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl)) ||
    al_truthy(xa_sb_has_p(" ?saw_uq_scan", utbl))) {
    return xa_sb_has_p(" ?has_uniq", utbl);
  } else {
    return xa_uq_utbl_any_nonnil_p(al_map_keys(utbl), utbl);
  }
}

/// Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
/// uniqueness checking to reject it).
[[nodiscard]] AlVal xa_uq_ps_has_uniq_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      al_truthy(xa_type_is_unique_p(al_nth(int64_t{1}, p)))) {
      return true;
    } else {
      return xa_uq_ps_has_uniq_p(al_tail(ps));
    }
  }
}

/// Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params.
[[nodiscard]] AlVal xa_uq_scan_exprs_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_uq_scan_exprs_p(rem);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_sym(hd)) {
        const auto hn = al_str(hd);
        if (al_equal(hn, "with-arena") || al_equal(hn, "vec-make") || al_equal(hn, "__xa_b_vec-make")) {
          return true;
        } else if (al_equal(hn, "__xa_uniq")) {
          if (al_is_pair(args) && (!al_is_null(al_head(args)))) {
            return true;
          } else {
            return xa_uq_scan_exprs_p(al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }));
          }
        } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_uq_scan_exprs_p(rem);
        } else if (al_equal(hn, "lambda")) {
          if (al_is_pair(args) && al_truthy(xa_uq_ps_has_uniq_p(al_head(args)))) {
            return true;
          } else {
            const auto lbody = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{4}, xa_parse_lambda_hdr(args)); }, [&]() { return nullptr; });
            return xa_uq_scan_exprs_p(al_if(al_is_pair(lbody), [&]() { return al_cons(lbody, rem); }, [&]() { return rem; }));
          }
        } else {
          return xa_uq_scan_exprs_p(al_if(al_is_pair(args), [&]() { return al_cons(args, rem); }, [&]() { return rem; }));
        }
      } else {
        const auto s1 = al_if(al_is_pair(args), [&]() { return al_cons(args, rem); }, [&]() { return rem; });
        const auto s2 = al_if(al_is_pair(hd), [&]() { return al_cons(hd, s1); }, [&]() { return s1; });
        return xa_uq_scan_exprs_p(s2);
      }
    }
  }
}

/// Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker.
[[nodiscard]] AlVal xa_uq_scan_funs_uses_p(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    if ((!al_is_null(frec)) &&
      (!(al_is_null(al_nth(int64_t{3}, frec)))) &&
      al_truthy(xa_uq_scan_exprs_p(al_nth(int64_t{3}, frec)))) {
      return true;
    } else {
      return xa_uq_scan_funs_uses_p(al_tail(names), funs);
    }
  }
}

/// Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
/// with no unique or arena constructs.
[[nodiscard]] AlVal xa_check_unique_mod(auto mod) {
  (void)("Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module.");
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto globs = xa_cmod_xcmglobs(mod);
  const auto utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs);
  const auto tops = xa_cmod_xcmtops(mod);
  if (al_is_null(xa_uq_utbl_nonempty_p(utbl)) &&
    al_truthy((al_truthy(xa_sb_has_p(" ?saw_uq_scan", utbl)) ? al_is_null(xa_sb_has_p(" ?has_uniq_use", utbl)) : (al_is_null(xa_uq_scan_funs_uses_p(names, funs)) && al_is_null(xa_uq_scan_exprs_p(tops)))))) {
    return mod;
  } else {
    const auto tt = xa_cmod_typtbl(mod);
    const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    [[maybe_unused]] const auto _ok1 = xa_uq_check_funs_par(names, funs, utbl, globs, stypes, xa_cmod_sandbox_p(mod));
    [[maybe_unused]] const auto _ok2 = xa_uq_check_tops_loop(
      tops,
      funs,
      utbl,
      globs,
      stypes,
      al_cons(nullptr, nullptr),
      int64_t{1}
    );
    return mod;
  }
}

/// Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee.
[[nodiscard]] AlVal xa_rstl_get(auto nm, auto rmap) {
  const auto hit = xa_sb_get(nm, rmap);
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_tail(hit);
  }
}

/// Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name.
[[nodiscard]] AlVal xa_rstl_k(auto ent) {
  if (al_is_null(ent)) {
    return int64_t{-1};
  } else {
    return al_head(ent);
  }
}

/// Shadows a binder name so a local binding of a variadic function name never packs its call sites.
[[nodiscard]] AlVal xa_rstl_mask(auto nm, auto rmap) {
  return xa_sb_put(nm, al_cons(int64_t{-1}, nullptr), rmap);
}

/// Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map.
[[nodiscard]] AlVal xa_rstl_mask_binder(auto b, auto rmap) {
  const auto nm = xa_chk_binder_name(b);
  if (al_is_null(nm)) {
    return rmap;
  } else {
    return xa_rstl_mask(al_str(nm), rmap);
  }
}

/// Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list.
[[nodiscard]] AlVal xa_rstl_mask_binders(auto bs, auto rmap) {
  if (al_is_null(al_is_pair(bs))) {
    return rmap;
  } else {
    return xa_rstl_mask_binders(al_tail(bs), xa_rstl_mask_binder(al_head(bs), rmap));
  }
}

/// Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter.
[[nodiscard]] AlVal xa_rstl_strip_loop(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_rest_marker_p(al_head(ps)))) {
    return xa_rstl_strip_loop(al_tail(ps), acc);
  } else {
    return xa_rstl_strip_loop(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own.
[[nodiscard]] AlVal xa_rstl_strip_params(auto ps) {
  if (xa_rest_marker_idx(ps, int64_t{0}) < int64_t{0}) {
    return ps;
  } else {
    return xa_rstl_strip_loop(ps, nullptr);
  }
}

/// Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic.
[[nodiscard]] AlVal xa_rstl_lam_ridx(auto e) {
  if (al_is_pair(e) &&
    al_truthy(xa_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "lambda") &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xa_proper_list_p(al_nth(int64_t{1}, e)))) {
    return xa_rest_marker_idx(al_nth(int64_t{1}, e), int64_t{0});
  } else {
    return int64_t{-1};
  }
}

/// Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call.
[[nodiscard]] AlVal xa_rstl_pack(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    return al_cons(al_sym("__xa_b_list"), xs);
  }
}

/// Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`.
[[nodiscard]] AlVal xa_rstl_split(auto args, auto k, auto acc) {
  if ((k <= int64_t{0}) || al_is_null(al_is_pair(args))) {
    return al_cons(al_reverse(acc), args);
  } else {
    return xa_rstl_split(al_tail(args), (k - int64_t{1}), al_cons(al_head(args), acc));
  }
}

/// Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
/// `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
[[nodiscard]] AlVal xa_rstl_rebuild(auto shape, auto args) {
  if (al_equal(al_head(shape), "d")) {
    return al_cons(al_tail(shape), args);
  } else {
    return al_cons(al_head(al_tail(shape)), al_cons(al_tail(al_tail(shape)), args));
  }
}

/// True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
/// check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
/// (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
/// a quoted proper list are the only shapes proven here.
[[nodiscard]] AlVal xa_rstl_tail_proper_p(auto e, auto rmap) {
  if (al_is_null(e)) {
    return true;
  } else if (al_is_null(al_is_pair(e))) {
    return nullptr;
  } else if (al_is_null(xa_proper_list_p(e))) {
    return nullptr;
  } else if (al_is_null(al_is_sym(al_head(e)))) {
    return nullptr;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    if (al_equal(hn, "__xa_b_list")) {
      return true;
    } else if (al_equal(hn, "quote")) {
      return al_and(
        al_is_pair(al_tail(e)),
        [&]() -> AlVal {
          return xa_proper_list_p(al_nth(int64_t{1}, e));
        }
      );
    } else if (al_equal(hn, "list")) {
      return al_is_null(xa_rstl_get("list", rmap));
    } else {
      return nullptr;
    }
  }
}

/// Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
/// call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
/// certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
/// only give this branch the diverging type the call's result type needs.
[[nodiscard]] AlVal xa_rstl_apply_raise() {
  return al_list(
    al_sym("__xa_b_error"),
    al_list(
      al_sym("__xa_b_str"),
      al_list(al_sym("__xa_b_apply"), al_sym("__xa_b_list"), al_sym("__xa_rest_apply_tail"))
    )
  );
}

/// Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched.
[[nodiscard]] AlVal xa_rstl_apply_guard(auto body, auto proper) {
  if (al_truthy(proper)) {
    return body;
  } else {
    return al_list(
      al_sym("if"),
      al_list(al_sym("xa-std-proper-list-p"), al_sym("__xa_rest_apply_tail")),
      body,
      xa_rstl_apply_raise()
    );
  }
}

/// Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
/// leading arguments are appended in front of `L` to form the packed rest list.
[[nodiscard]] AlVal xa_rstl_apply_wide(auto shape, auto lead, auto k, auto tail) {
  const auto sp = xa_rstl_split(lead, k, nullptr);
  const auto extra = al_tail(sp);
  const auto rst = al_if(al_is_null(extra), [&]() { return tail; }, [&]() { return al_list(al_sym("__xa_b_append"), xa_rstl_pack(extra), tail); });
  return xa_rstl_rebuild(shape, xa_append_fast(al_head(sp), al_list(rst)));
}

/// Temporary name holding the i-th leading argument of a narrow `apply` rewrite.
[[nodiscard]] AlVal xa_rstl_tmp_sym(auto i) {
  return al_sym(al_cat("__xa_rest_apply_a", al_str(i)));
}

/// Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
/// out in front of them cannot reorder their side effects.
[[nodiscard]] AlVal xa_rstl_apply_bnds(auto lead, auto i, auto acc) {
  if (al_is_null(al_is_pair(lead))) {
    return al_reverse(acc);
  } else {
    return xa_rstl_apply_bnds(
      al_tail(lead),
      (i + int64_t{1}),
      al_cons(al_list(xa_rstl_tmp_sym(i), al_head(lead)), acc)
    );
  }
}

/// The temporaries standing in for the leading `apply` arguments, in order.
[[nodiscard]] AlVal xa_rstl_apply_names(auto lead, auto i, auto acc) {
  if (al_is_null(al_is_pair(lead))) {
    return al_reverse(acc);
  } else {
    return xa_rstl_apply_names(al_tail(lead), (i + int64_t{1}), al_cons(xa_rstl_tmp_sym(i), acc));
  }
}

/// Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0).
[[nodiscard]] AlVal xa_rstl_tail_sym(auto i) {
  if (i == int64_t{0}) {
    return al_sym("__xa_rest_apply_tail");
  } else {
    return al_sym(al_cat("__xa_rest_apply_t", al_str(i)));
  }
}

/// Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors.
[[nodiscard]] AlVal xa_rstl_step_cars(auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_rstl_step_cars(
      (i + int64_t{1}),
      n,
      al_cons(al_list(al_sym("__xa_b_car"), xa_rstl_tail_sym(i)), acc)
    );
  }
}

/// Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
/// exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
/// `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
/// on an un-narrowed non-list tail inside dead branches.
[[nodiscard]] AlVal xa_rstl_apply_err_n(auto shape, auto k, auto got) {
  return al_list(
    al_sym("__xa_b_error"),
    al_cat("Arity mismatch: ", al_cat(al_if(al_equal(al_head(shape), "d"), [&]() { return al_str(al_tail(shape)); }, [&]() { return "function"; }), al_cat(" expects at least ", al_cat(al_str(k), al_cat((al_equal(k, int64_t{1}) ? " argument, got " : " arguments, got "), al_cat(al_str(got), "\n"))))))
  );
}

/// Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
/// variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
[[nodiscard]] AlVal xa_rstl_apply_short_loop(auto shape, auto k, auto nlead, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto ti = xa_rstl_tail_sym(i);
    const auto chk = al_list(
      al_sym("if"),
      al_list(al_sym("__xa_b_pairp"), ti),
      acc,
      xa_rstl_apply_err_n(shape, k, (nlead + i))
    );
    const auto step = [&]() -> AlVal {
      if (i > int64_t{0}) {
        return al_list(
          al_sym("let"),
          al_list(al_list(ti, al_list(al_sym("__xa_b_cdr"), xa_rstl_tail_sym((i - int64_t{1}))))),
          chk
        );
      } else {
        return chk;
      }
    }();
    return xa_rstl_apply_short_loop(shape, k, nlead, (i - int64_t{1}), step);
  }
}

/// Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
/// the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
/// `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
/// plus the final packed rest list.
[[nodiscard]] AlVal xa_rstl_apply_narrow(auto shape, auto lead, auto need, auto tail, auto proper) {
  const auto nlead = xa_list_len(lead);
  const auto bnds = xa_append_fast(
    xa_rstl_apply_bnds(lead, int64_t{0}, nullptr),
    al_list(al_list(al_sym("__xa_rest_apply_tail"), tail))
  );
  const auto call = xa_rstl_rebuild(
    shape,
    xa_append_fast(
      xa_rstl_apply_names(lead, int64_t{0}, nullptr),
      xa_append_fast(
        xa_rstl_step_cars(int64_t{0}, need, nullptr),
        al_list(al_list(al_sym("__xa_b_cdr"), xa_rstl_tail_sym((need - int64_t{1}))))
      )
    )
  );
  const auto short_ = xa_rstl_apply_short_loop(shape, (nlead + need), nlead, (need - int64_t{1}), call);
  return al_list(al_sym("let*"), bnds, xa_rstl_apply_guard(short_, proper));
}

/// Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
/// A tail that is not statically a proper list is bound to a temporary and checked once before it is
/// sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
/// non-list or dotted tail would silently land in the rest slot instead of raising.
[[nodiscard]] AlVal xa_rstl_mk_apply(auto shape, auto args, auto k, auto rmap) {
  const auto n = (xa_list_len(args) - int64_t{1});
  const auto sp = xa_rstl_split(args, n, nullptr);
  const auto lead = al_head(sp);
  const auto tl = al_head(al_tail(sp));
  const auto proper = xa_rstl_tail_proper_p(tl, rmap);
  if (al_truthy(proper) &&
    al_is_pair(tl) &&
    al_is_sym(al_head(tl)) &&
    (!(al_equal(al_string_downcase(al_str(al_head(tl))), "quote"))) &&
    ((n + xa_list_len(al_tail(tl))) >= k)) {
    return xa_rstl_mk_call(shape, xa_append_fast(lead, al_tail(tl)), k);
  } else if (n < k) {
    return xa_rstl_apply_narrow(shape, lead, (k - n), tl, proper);
  } else if (al_truthy(proper)) {
    return xa_rstl_apply_wide(shape, lead, k, tl);
  } else {
    return al_list(
      al_sym("let*"),
      xa_append_fast(
        xa_rstl_apply_bnds(lead, int64_t{0}, nullptr),
        al_list(al_list(al_sym("__xa_rest_apply_tail"), tl))
      ),
      xa_rstl_apply_guard(
        xa_rstl_apply_wide(
          shape,
          xa_rstl_apply_names(lead, int64_t{0}, nullptr),
          k,
          al_sym("__xa_rest_apply_tail")
        ),
        nullptr
      )
    );
  }
}

/// Packs a direct or `funcall` variadic call site from its rewritten argument list.
[[nodiscard]] AlVal xa_rstl_mk_call(auto shape, auto args, auto k) {
  const auto sp = xa_rstl_split(args, k, nullptr);
  return xa_rstl_rebuild(shape, xa_append_fast(al_head(sp), al_list(xa_rstl_pack(al_tail(sp)))));
}

/// Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
/// positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
/// call it against the un-packed source shape.
[[nodiscard]] AlVal xa_rstl_escape_err() {
  throw std::runtime_error(al_str(al_cat("Type error: a &rest function or lambda must be called directly, through funcall/apply, ", "or bound by let/let*; it cannot escape as a value")));
}

/// Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack.
[[nodiscard]] AlVal xa_rstl_list(auto xs, auto rmap, auto kstk) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_rstl_cont(nullptr, kstk);
  } else {
    return xa_rstl_expr(
      al_head(xs),
      rmap,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), rmap), kstk)
    );
  }
}

/// Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand.
[[nodiscard]] AlVal xa_rstl_callee(auto e, auto rmap, auto kstk) {
  if (al_is_sym(e)) {
    return xa_rstl_cont(e, kstk);
  } else if (xa_rstl_lam_ridx(e) >= int64_t{0}) {
    return xa_rstl_lambda(e, rmap, kstk);
  } else {
    return xa_rstl_expr(e, rmap, kstk);
  }
}

/// Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
/// The marker is validated here because stripping it runs before the typechecker sees the lambda. The
/// `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
/// so walking it would pack or reject a type whose head happens to name a variadic function.
[[nodiscard]] AlVal xa_rstl_lambda(auto e, auto rmap, auto kstk) {
  const auto ps = al_nth(int64_t{1}, e);
  const auto ridx = xa_rest_marker_idx(ps, int64_t{0});
  [[maybe_unused]] const auto _sh = al_if((ridx < int64_t{0}), [&]() { return true; }, [&]() { return xa_chk_rest_tail(xa_nth_cdr_safe((ridx + int64_t{1}), ps)); });
  [[maybe_unused]] const auto _ty = al_if((ridx < int64_t{0}), [&]() { return true; }, [&]() { return xa_chk_rest_tail_type(xa_nth_cdr_safe((ridx + int64_t{1}), ps)); });
  const auto sig = xa_split_defun_sig(al_tail(al_tail(e)));
  const auto pre0 = al_list(al_head(e), xa_rstl_strip_params(ps));
  const auto pre1 = al_if(al_truthy(al_head(sig)), [&]() { return xa_append_fast(pre0, al_list(al_sym("->"), al_nth(int64_t{1}, sig))); }, [&]() { return pre0; });
  const auto pre = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return xa_append_fast(pre1, al_list(al_nth(int64_t{3}, sig))); }, [&]() { return pre1; });
  return xa_rstl_list(
    al_nth(int64_t{4}, sig),
    xa_rstl_mask_binders(ps, rmap),
    al_cons(al_list(int64_t{1}, pre), kstk)
  );
}

/// The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail).
[[nodiscard]] AlVal xa_nth_cdr_safe(auto n, auto xs) {
  if (n <= int64_t{0}) {
    return xs;
  } else if (al_is_pair(xs)) {
    return xa_nth_cdr_safe((n - int64_t{1}), al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope.
[[nodiscard]] AlVal xa_rstl_let(auto hd, auto bnds, auto body, auto rmap_init, auto rmap_body, auto star, auto kstk) {
  if (al_is_null(al_is_pair(bnds))) {
    return xa_rstl_list(body, rmap_body, al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk));
  } else {
    const auto b0 = al_head(bnds);
    return xa_rstl_init(
      al_nth(int64_t{1}, b0),
      rmap_init,
      al_cons(al_list(
        int64_t{2},
        hd,
        nullptr,
        al_tail(bnds),
        body,
        rmap_init,
        rmap_body,
        star,
        al_head(b0),
        xa_rstl_init_ridx(al_nth(int64_t{1}, b0))
      ), kstk)
    );
  }
}

/// Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
/// the initializer it wraps or `nil` when the expression is not such a wrapper.
[[nodiscard]] AlVal xa_rstl_uniq_inner(auto e) {
  if (al_is_pair(e) &&
    al_truthy(xa_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_str(al_head(e)), "__xa_uniq") &&
    al_equal(xa_list_len(e), int64_t{4})) {
    return al_nth(int64_t{2}, e);
  } else {
    return nullptr;
  }
}

/// Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
/// binder adds, or `-1` when the initializer is not a `&rest` lambda.
[[nodiscard]] AlVal xa_rstl_init_ridx(auto e) {
  const auto k = xa_rstl_lam_ridx(e);
  if (k >= int64_t{0}) {
    return k;
  } else {
    return xa_rstl_lam_ridx(xa_rstl_uniq_inner(e));
  }
}

/// Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
/// bare and inside the `__xa_uniq` tag a typed binder wraps it in.
[[nodiscard]] AlVal xa_rstl_init(auto e, auto rmap, auto kstk) {
  const auto inner = xa_rstl_uniq_inner(e);
  if (xa_rstl_lam_ridx(e) >= int64_t{0}) {
    return xa_rstl_lambda(e, rmap, kstk);
  } else if (xa_rstl_lam_ridx(inner) >= int64_t{0}) {
    return xa_rstl_lambda(
      inner,
      rmap,
      al_cons(al_list(
        int64_t{9},
        al_list(al_head(e), al_nth(int64_t{1}, e)),
        al_list(al_nth(int64_t{3}, e))
      ), kstk)
    );
  } else {
    return xa_rstl_expr(e, rmap, kstk);
  }
}

/// Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
/// count so its call sites pack, every other initializer only shadows the name.
[[nodiscard]] AlVal xa_rstl_bind_var(auto bvar, auto k, auto rmap) {
  const auto nm = xa_chk_binder_name(bvar);
  if (al_is_null(nm)) {
    return rmap;
  } else if (k >= int64_t{0}) {
    return xa_sb_put(al_str(nm), al_cons(k, true), rmap);
  } else {
    return xa_rstl_mask(al_str(nm), rmap);
  }
}

/// Rewrites `case` clause bodies, keeping each clause's datum head intact.
[[nodiscard]] AlVal xa_rstl_case_cls(auto pfx, auto done, auto todo, auto rmap, auto kstk) {
  if (al_is_null(al_is_pair(todo))) {
    return xa_rstl_cont(xa_append_fast(pfx, al_reverse(done)), kstk);
  } else {
    const auto cl = al_head(todo);
    if (al_is_null(al_is_pair(cl))) {
      return xa_rstl_case_cls(pfx, al_cons(cl, done), al_tail(todo), rmap, kstk);
    } else {
      return xa_rstl_list(
        al_tail(cl),
        rmap,
        al_cons(al_list(int64_t{5}, pfx, done, al_tail(todo), rmap, al_head(cl)), kstk)
      );
    }
  }
}

/// Rewrites `cond` clauses, where the test and every body form is an ordinary expression.
[[nodiscard]] AlVal xa_rstl_cond_cls(auto pfx, auto done, auto todo, auto rmap, auto kstk) {
  if (al_is_null(al_is_pair(todo))) {
    return xa_rstl_cont(xa_append_fast(pfx, al_reverse(done)), kstk);
  } else {
    const auto cl = al_head(todo);
    if (al_is_null(al_is_pair(cl))) {
      return xa_rstl_cond_cls(pfx, al_cons(cl, done), al_tail(todo), rmap, kstk);
    } else {
      return xa_rstl_list(
        cl,
        rmap,
        al_cons(al_list(int64_t{7}, pfx, done, al_tail(todo), rmap), kstk)
      );
    }
  }
}

/// Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic.
[[nodiscard]] AlVal xa_rstl_callee_k(auto e, auto rmap) {
  if (al_is_sym(e)) {
    return xa_rstl_k(xa_rstl_get(al_str(e), rmap));
  } else if (al_is_pair(e)) {
    return xa_rstl_lam_ridx(e);
  } else {
    return int64_t{-1};
  }
}

/// Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
/// symbol, otherwise a shadow-proof `funcall` on the closure value.
[[nodiscard]] AlVal xa_rstl_callee_shape(auto orig, auto rewritten, auto rmap) {
  const auto ent = al_if(al_is_sym(orig), [&]() { return xa_rstl_get(al_str(orig), rmap); }, [&]() { return nullptr; });
  if (al_is_sym(orig) && (!al_is_null(ent)) && al_is_null(al_tail(ent))) {
    return al_cons("d", orig);
  } else {
    return al_cons("f", al_cons(al_sym("__xa_b_funcall"), rewritten));
  }
}

/// Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
/// become one more fixed argument instead of a packed rest element.
[[nodiscard]] AlVal xa_rstl_thread_chk(auto steps, auto rmap) {
  if (al_is_null(al_is_pair(steps))) {
    return true;
  } else {
    const auto s = al_head(steps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(s)) {
        return al_str(s);
      } else if (al_is_pair(s) && al_is_sym(al_head(s))) {
        return al_str(al_head(s));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(nm)) && (xa_rstl_k(xa_rstl_get(nm, rmap)) >= int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Type error: &rest function ", al_cat(nm, " cannot be a ->> pipeline step"))));
    } else {
      return xa_rstl_thread_chk(al_tail(steps), rmap);
    }
  }
}

/// Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
/// lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
/// being walked as an escaping operand.
[[nodiscard]] AlVal xa_rstl_expr(auto e, auto rmap, auto kstk) {
  if (al_is_sym(e)) {
    if (xa_rstl_k(xa_rstl_get(al_str(e), rmap)) >= int64_t{0}) {
      return xa_rstl_escape_err();
    } else {
      return xa_rstl_cont(e, kstk);
    }
  } else if (al_is_null(al_is_pair(e))) {
    return xa_rstl_cont(e, kstk);
  } else if (al_is_null(xa_proper_list_p(e))) {
    return xa_rstl_cont(e, kstk);
  } else if (xa_rstl_lam_ridx(al_head(e)) >= int64_t{0}) {
    return xa_rstl_callee(
      al_head(e),
      rmap,
      al_cons(al_list(int64_t{8}, al_tail(e), rmap, xa_rstl_lam_ridx(al_head(e)), nullptr, al_head(e)), kstk)
    );
  } else if (al_is_null(al_is_sym(al_head(e)))) {
    return xa_rstl_list(e, rmap, kstk);
  } else {
    return xa_rstl_form(al_head(e), al_str(al_head(e)), al_tail(e), rmap, kstk);
  }
}

/// True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
/// `funcall` or `apply` names that value instead of the builtin.
[[nodiscard]] AlVal xa_rstl_shadowed_p(auto nm, auto rmap) {
  return (!(al_is_null(xa_sb_get(nm, rmap))));
}

/// Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
/// rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
/// falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
/// function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
/// ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
/// as it would into any other function.
[[nodiscard]] AlVal xa_rstl_form(auto hd, auto hn, auto args, auto rmap, auto kstk) {
  if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    return xa_rstl_cont(al_cons(hd, args), kstk);
  } else if (al_equal(hn, "lambda")) {
    if (xa_rest_marker_idx(
      al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; }),
      int64_t{0}
    ) >= int64_t{0}) {
      return xa_rstl_escape_err();
    } else {
      return xa_rstl_lambda(al_cons(hd, args), rmap, kstk);
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*")) && al_is_pair(args)) {
    return xa_rstl_let(hd, al_head(args), al_tail(args), rmap, rmap, al_equal(hn, "let*"), kstk);
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    return xa_rstl_expr(
      al_nth(int64_t{1}, args),
      rmap,
      al_cons(al_list(int64_t{6}, hd, al_head(args), al_tail(al_tail(args)), rmap), kstk)
    );
  } else if (al_equal(hn, "case") && al_is_pair(args)) {
    return xa_rstl_expr(
      al_head(args),
      rmap,
      al_cons(al_list(int64_t{4}, hd, al_tail(args), rmap), kstk)
    );
  } else if (al_equal(hn, "cond")) {
    return xa_rstl_cond_cls(al_list(hd), nullptr, args, rmap, kstk);
  } else if (al_equal(hn, "->>")) {
    [[maybe_unused]] const auto _ok = xa_rstl_thread_chk(
      al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      rmap
    );
    return xa_rstl_list(args, rmap, al_cons(al_list(int64_t{1}, al_list(hd)), kstk));
  } else if ((al_equal(hn, "funcall") || al_equal(hn, "apply")) &&
    al_is_pair(args) &&
    al_is_null(xa_rstl_shadowed_p(hn, rmap)) &&
    (xa_rstl_callee_k(al_head(args), rmap) >= int64_t{0}) &&
    (al_equal(hn, "funcall") || al_is_pair(al_tail(args)))) {
    return xa_rstl_callee(
      al_head(args),
      rmap,
      al_cons(al_list(
        int64_t{8},
        al_tail(args),
        rmap,
        xa_rstl_callee_k(al_head(args), rmap),
        al_equal(hn, "apply"),
        al_head(args)
      ), kstk)
    );
  } else {
    const auto k = xa_rstl_k(xa_rstl_get(hn, rmap));
    if (k < int64_t{0}) {
      return xa_rstl_list(args, rmap, al_cons(al_list(int64_t{1}, al_list(hd)), kstk));
    } else {
      return xa_rstl_list(
        args,
        rmap,
        al_cons(al_list(int64_t{3}, al_cons("d", hd), k, nullptr, rmap), kstk)
      );
    }
  }
}

/// Continuation handler rebuilding each rewritten form and packing the variadic call sites.
[[nodiscard]] AlVal xa_rstl_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(al_is_pair(todo))) {
        return xa_rstl_cont(al_reverse(ndone), rem);
      } else {
        return xa_rstl_expr(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_rstl_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto bvar = al_nth(int64_t{8}, fr);
      const auto ndone = al_cons(al_list(bvar, val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto star = al_nth(int64_t{7}, fr);
      const auto nbody_map = xa_rstl_bind_var(bvar, al_nth(int64_t{9}, fr), al_nth(int64_t{6}, fr));
      const auto ninit_map = al_if(al_truthy(star), [&]() { return nbody_map; }, [&]() { return al_nth(int64_t{5}, fr); });
      if (al_is_null(al_is_pair(btodo))) {
        return xa_rstl_list(
          body,
          nbody_map,
          al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(ndone))), rem)
        );
      } else {
        return xa_rstl_init(
          al_nth(int64_t{1}, al_head(btodo)),
          ninit_map,
          al_cons(al_list(
            int64_t{2},
            hd,
            ndone,
            al_tail(btodo),
            body,
            ninit_map,
            nbody_map,
            star,
            al_head(al_head(btodo)),
            xa_rstl_init_ridx(al_nth(int64_t{1}, al_head(btodo)))
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      return xa_rstl_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{3}, fr))) {
            return xa_rstl_mk_call(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr));
          } else {
            return xa_rstl_mk_apply(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{4}, fr)
            );
          }
        }(),
        rem
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_rstl_case_cls(
        al_list(al_nth(int64_t{1}, fr), val),
        nullptr,
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        rem
      );
    } else if (al_equal(kind, int64_t{5})) {
      return xa_rstl_case_cls(
        al_nth(int64_t{1}, fr),
        al_cons(al_cons(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr)),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        rem
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_rstl_list(
        al_nth(int64_t{3}, fr),
        xa_rstl_mask_binders(al_nth(int64_t{2}, fr), al_nth(int64_t{4}, fr)),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem)
      );
    } else if (al_equal(kind, int64_t{7})) {
      return xa_rstl_cond_cls(
        al_nth(int64_t{1}, fr),
        al_cons(val, al_nth(int64_t{2}, fr)),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        rem
      );
    } else if (al_equal(kind, int64_t{8})) {
      return xa_rstl_list(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_cons(al_list(
          int64_t{3},
          xa_rstl_callee_shape(al_nth(int64_t{5}, fr), val, al_nth(int64_t{2}, fr)),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{2}, fr)
        ), rem)
      );
    } else {
      return xa_rstl_cont(
        xa_append_fast(al_nth(int64_t{1}, fr), al_cons(val, al_nth(int64_t{2}, fr))),
        rem
      );
    }
  }
}

/// Rewrites one top-level expression or function body form list.
[[nodiscard]] AlVal xa_rstl_body(auto body, auto rmap) {
  return xa_rstl_list(body, rmap, nullptr);
}

/// Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
/// counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
/// stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
/// non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
[[nodiscard]] AlVal xa_rstl_collect(auto names, auto st0, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto rhit = xa_sb_get(al_cat(" ?rest:", fn), st0);
    return xa_rstl_collect(
      al_tail(names),
      st0,
      [&]() -> AlVal {
        if (!al_is_null(rhit)) {
          return xa_sb_put(fn, al_cons(al_tail(rhit), nullptr), acc);
        } else if (al_is_null(xa_rstl_get(fn, acc))) {
          return acc;
        } else {
          return xa_rstl_mask(fn, acc);
        }
      }()
    );
  }
}

/// Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
/// and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
/// parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
/// with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
/// searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
/// `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
[[nodiscard]] AlVal xa_rstl_has_rest_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_null(al_is_pair(e))) {
      if (al_eq(e, al_sym("&rest"))) {
        return true;
      } else {
        return xa_rstl_has_rest_loop(al_tail(stk));
      }
    } else if (al_truthy(xa_rstl_datum_form_p(e))) {
      return xa_rstl_has_rest_loop(al_tail(stk));
    } else if (al_eq(al_head(e), al_sym("quasiquote"))) {
      return xa_rstl_has_rest_qq(al_tail(e), nullptr, al_tail(stk));
    } else if (al_eq(al_head(e), al_sym("case")) && al_is_pair(al_tail(e))) {
      return xa_rstl_has_rest_case(al_tail(al_tail(e)), al_cons(al_head(al_tail(e)), al_tail(stk)));
    } else {
      return xa_rstl_has_rest_spine(e, al_tail(stk));
    }
  }
}

/// Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
/// The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
/// even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
/// nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
/// the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
[[nodiscard]] AlVal xa_rstl_has_rest_qq(auto e, auto qs, auto stk) {
  if (al_is_pair(e)) {
    const auto a = al_head(e);
    if (al_is_pair(a) || al_is_vec(a)) {
      return xa_rstl_has_rest_qq(al_tail(e), al_cons(a, qs), stk);
    } else if (al_eq(a, al_sym("&rest"))) {
      return true;
    } else {
      return xa_rstl_has_rest_qq(al_tail(e), qs, stk);
    }
  } else if (al_is_vec(e)) {
    return xa_rstl_has_rest_qq(xa_qq_vec_to_list(e, (al_len(e) - int64_t{1}), nullptr), qs, stk);
  } else if (al_eq(e, al_sym("&rest"))) {
    return true;
  } else if (al_is_pair(qs)) {
    return xa_rstl_has_rest_qq(al_head(qs), al_tail(qs), stk);
  } else {
    return xa_rstl_has_rest_loop(stk);
  }
}

/// Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
/// is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
/// head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
[[nodiscard]] AlVal xa_rstl_has_rest_case(auto cls, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    if (al_eq(cls, al_sym("&rest"))) {
      return true;
    } else {
      return xa_rstl_has_rest_loop(stk);
    }
  } else if (al_is_pair(al_head(cls))) {
    return xa_rstl_has_rest_case(al_tail(cls), xa_rstl_push_forms(al_tail(al_head(cls)), stk));
  } else if (al_eq(al_head(cls), al_sym("&rest"))) {
    return true;
  } else {
    return xa_rstl_has_rest_case(al_tail(cls), stk);
  }
}

/// Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack.
[[nodiscard]] AlVal xa_rstl_push_forms(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_rstl_push_forms(al_tail(xs), al_cons(al_head(xs), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(xs, stk);
  }
}

/// Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
/// every nested list is pushed for the outer loop.
[[nodiscard]] AlVal xa_rstl_has_rest_spine(auto e, auto stk) {
  if (al_is_pair(e)) {
    const auto a = al_head(e);
    if (al_is_pair(a)) {
      return xa_rstl_has_rest_spine(al_tail(e), al_cons(a, stk));
    } else if (al_eq(a, al_sym("&rest"))) {
      return true;
    } else {
      return xa_rstl_has_rest_spine(al_tail(e), stk);
    }
  } else if (al_eq(e, al_sym("&rest"))) {
    return true;
  } else {
    return xa_rstl_has_rest_loop(stk);
  }
}

/// True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code.
[[nodiscard]] AlVal xa_rstl_datum_form_p(auto e) {
  const auto h = al_head(e);
  return (al_eq(h, al_sym("quote")) || al_eq(h, al_sym("__xa_vec_lit")));
}

/// True when any function body or top-level form still contains a `&rest` lambda.
[[nodiscard]] AlVal xa_rstl_any_lam_rest_p(auto names, auto funs, auto tops) {
  if (al_truthy(xa_rstl_has_rest_loop(tops))) {
    return true;
  } else if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    if ((!al_is_null(frec)) && al_truthy(xa_rstl_has_rest_loop(al_nth(int64_t{3}, frec)))) {
      return true;
    } else {
      return xa_rstl_any_lam_rest_p(al_tail(names), funs, tops);
    }
  }
}

/// Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
/// `fixed + 1`, and the body's variadic call sites pack their extra arguments.
[[nodiscard]] AlVal xa_rstl_fn_loop(auto names, auto funs, auto rmap) {
  if (al_is_null(names)) {
    return funs;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec)) {
      return xa_rstl_fn_loop(al_tail(names), funs, rmap);
    } else {
      const auto ps = xa_rstl_strip_params(al_nth(int64_t{2}, frec));
      const auto nbody = xa_rstl_body(
        al_nth(int64_t{3}, frec),
        xa_rstl_mask_binders(al_nth(int64_t{2}, frec), rmap)
      );
      const auto nrec = al_list(al_nth(int64_t{0}, frec), xa_list_len(ps), ps, nbody);
      return xa_rstl_fn_loop(al_tail(names), xa_sb_put(fn, nrec, funs), rmap);
    }
  }
}

/// Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
/// own rest-map entry).
[[nodiscard]] AlVal xa_rstl_mask_user_name(auto nm, auto funs, auto globs, auto rmap) {
  if ((al_truthy(xa_sb_has_p(nm, funs)) || al_truthy(xa_sb_has_p(nm, globs))) &&
    al_is_null(xa_rstl_get(nm, rmap))) {
    return xa_rstl_mask(nm, rmap);
  } else {
    return rmap;
  }
}

/// Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
/// the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
/// `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
[[nodiscard]] AlVal xa_rstl_mask_user_builtins(auto funs, auto globs, auto rmap) {
  return xa_rstl_mask_user_name(
    "funcall",
    funs,
    globs,
    xa_rstl_mask_user_name(
      "apply",
      funs,
      globs,
      xa_rstl_mask_user_name("list", funs, globs, rmap)
    )
  );
}

/// Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
/// module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
/// Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
/// cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
/// pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
/// safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
/// `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
/// scan found nothing, so that call does not rescan the module either.
[[nodiscard]] AlVal xa_rstl_lower_cmod(auto cmod) {
  const auto tt = xa_cmod_typtbl(cmod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st0 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_truthy(xa_sb_has_p(" ?rest_lowered", st0)) ||
    al_truthy(xa_sb_has_p(" ?rest_none", st0))) {
    return cmod;
  } else {
    const auto names = xa_cmod_xcmfunord(cmod);
    const auto funs = xa_cmod_xcmfuns(cmod);
    const auto tops = xa_cmod_xcmtops(cmod);
    const auto rmap = [&]() -> AlVal {
      if (al_truthy(xa_rest_any_p(st0))) {
        return xa_rstl_collect(
          names,
          st0,
          xa_rstl_collect(xa_sb_get_val(" ?rest_ext", st0), st0, nullptr)
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(rmap)) || al_truthy(xa_rstl_any_lam_rest_p(names, funs, tops))) {
      const auto rmap1 = xa_rstl_mask_user_builtins(funs, xa_cmod_xcmglobs(cmod), rmap);
      return xa_cmod_upd(
        xa_cmod_set_typtbl(cmod, al_list(ft, xa_sb_put(" ?rest_lowered", true, st0))),
        al_sym(":funs"),
        xa_rstl_fn_loop(names, funs, rmap1),
        al_sym(":tops"),
        xa_rstl_body(tops, rmap1)
      );
    } else if (al_is_null(st0)) {
      return cmod;
    } else {
      return xa_cmod_set_typtbl(cmod, al_list(ft, xa_sb_put(" ?rest_none", true, st0)));
    }
  }
}

/// Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
/// and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
/// members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
/// as code rather than rejected as declaration binders.
[[nodiscard]] AlVal xa_chk_trait_args(auto args, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return rem;
  } else {
    const auto it = al_head(args);
    if (al_is_pair(it) &&
      al_is_sym(al_head(it)) &&
      al_truthy([&]() -> AlVal {
        const auto h = al_string_downcase(al_str(al_head(it)));
        return (al_equal(h, "def") || al_equal(h, "defun"));
      }())) {
      return xa_chk_trait_args(al_tail(args), al_cons(al_cons(it, true), rem));
    } else {
      [[maybe_unused]] const auto _dok = xa_chk_decl_loop(al_list(it));
      return xa_chk_trait_args(al_tail(args), rem);
    }
  }
}

/// Counts the `!`-prefixed effect parameters of one declaration's type-parameter list.
[[nodiscard]] AlVal xa_gtyp_ev_neff(auto tps, auto n) {
  if (al_is_null(al_is_pair(tps))) {
    return n;
  } else {
    return xa_gtyp_ev_neff(
      al_tail(tps),
      [&]() -> AlVal {
        if (al_is_str(al_head(tps)) &&
          (al_len(al_head(tps)) > int64_t{1}) &&
          (al_at_c<0>(al_head(tps)) == int64_t{33})) {
          return (n + int64_t{1});
        } else {
          return n;
        }
      }()
    );
  }
}

/// Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
/// them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
[[nodiscard]] AlVal xa_gtyp_ev_nparams(auto decls, auto n) {
  if (al_is_null(decls)) {
    return n;
  } else {
    return xa_gtyp_ev_nparams(
      al_tail(decls),
      xa_gtyp_ev_neff(al_nth(int64_t{1}, al_head(decls)), n)
    );
  }
}

/// Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
/// every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
/// `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
[[nodiscard]] AlVal xa_num_exact_join(auto acc, auto t0) {
  if (al_eq(acc, al_sym("bad"))) {
    return al_sym("bad");
  } else if (al_equal(t0, "num")) {
    return al_sym("bad");
  } else if (al_truthy(xa_str_in(t0, "i64", "i64b", "int"))) {
    if (al_is_null(acc) || al_eq(acc, al_sym("exact"))) {
      return al_sym("exact");
    } else {
      return al_sym("bad");
    }
  } else if (al_equal(t0, "f64")) {
    if (al_is_null(acc) || al_eq(acc, al_sym("f64"))) {
      return al_sym("f64");
    } else {
      return al_sym("bad");
    }
  } else {
    return acc;
  }
}

/// The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness.
[[nodiscard]] AlVal xa_num_exact_err(auto fname, auto hn) {
  throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(fname, al_cat(": operands of ", al_cat(hn, " must be all exact integers or all f64"))))));
}

/// Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
/// parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
[[nodiscard]] AlVal xa_gtyp_num_fold(auto args, auto subst, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(args), subst);
    return xa_gtyp_num_fold(
      al_tail(args),
      subst,
      xa_num_exact_join(acc, al_or(xa_gtyp_tp_ref_kind(t0), [&]() -> AlVal { return t0; }))
    );
  }
}

/// Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
/// check (`=` keeps its gradual argument contract and is held only to exactness).
[[nodiscard]] AlVal xa_gtyp_chk_num_ops(auto hn, auto args, auto state, auto dyn) {
  [[maybe_unused]] const auto _x = al_if(al_eq(xa_gtyp_num_fold(args, al_head(dyn), nullptr), al_sym("bad")), [&]() { return xa_num_exact_err(al_at_c<0>(state), hn); }, [&]() { return true; });
  if (al_equal(hn, "=")) {
    return dyn;
  } else {
    return xa_gtyp_chk_num_args(hn, args, state, dyn);
  }
}

/// Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization.
[[nodiscard]] AlVal xa_typ_num_fold(auto args, auto env, auto state, auto acc) {
  if (al_is_null(al_is_pair(args))) {
    return acc;
  } else {
    return xa_typ_num_fold(
      al_tail(args),
      env,
      state,
      xa_num_exact_join(acc, xa_gtyp_norm_base(xa_typ_infer_val(al_head(args), env, state)))
    );
  }
}

/// Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
/// arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
/// before any single position is checked, because the runtime traps on both.
[[nodiscard]] AlVal xa_typ_bi_argk(auto hn, auto argc, auto args, auto idx, auto env, auto state) {
  [[maybe_unused]] const auto _x = [&]() -> AlVal {
    if (al_equal(idx, int64_t{0}) &&
      al_truthy(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "=")) &&
      al_eq(xa_typ_num_fold(args, env, state, nullptr), al_sym("bad"))) {
      return xa_num_exact_err(al_head(state), hn);
    } else {
      return true;
    }
  }();
  return xa_typ_builtin_arg_type(hn, argc, idx);
}

/// Lowercase names of a symbol list, dropping every element that is not a symbol.
[[nodiscard]] AlVal xa_tr_lows(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_tr_lows(
      al_tail(xs),
      al_if(al_is_sym(al_head(xs)), [&]() { return al_cons(al_string_downcase(al_str(al_head(xs))), acc); }, [&]() { return acc; })
    );
  }
}

/// Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
/// parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
/// stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
[[nodiscard]] AlVal xa_tr_bimpl_cons(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs)) || al_truthy(xa_tref_where_kw_p(al_head(xs)))) {
    return al_reverse(acc);
  } else {
    const auto e = al_if((al_is_pair(al_head(xs)) && al_truthy(xa_proper_list_p(al_head(xs)))), [&]() { return xa_tr_lows(al_head(xs), nullptr); }, [&]() { return nullptr; });
    return xa_tr_bimpl_cons(
      al_tail(xs),
      al_if((xa_list_len(e) >= int64_t{2}), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
    );
  }
}

/// Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
/// `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
[[nodiscard]] AlVal xa_tr_valid_impl_cons_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_null(al_is_pair(cs))) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) &&
    al_truthy(xa_proper_list_p(al_head(cs))) &&
    (xa_list_len(al_head(cs)) >= int64_t{2}) &&
    al_truthy(xa_tr_valid_supers_p(al_head(cs)))) {
    return xa_tr_valid_impl_cons_p(al_tail(cs));
  } else {
    return nullptr;
  }
}

