// [Alien pure view (cpp) | 103 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_gtyp_eval_sym(auto expr, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_lambda_arm(auto args, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_else_arm(auto hd, auto args, auto expr, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_fold_atoms(auto hn, auto args, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont(auto val, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at(auto val, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at_1(auto val, auto env, auto fr, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at_2(auto val, auto fr, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at_3(auto val, auto fr, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at_7(auto val, auto fr, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_cont_at_11(auto val, auto fr, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_push_seq(auto exprs, auto env, auto exp_, auto stk);
[[nodiscard]] AlVal xa_gtyp_chk_loop(auto stk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_lambda_arm(auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_vec_arm(auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_if_arm(auto args, auto env, auto exp_, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_else_arm(auto hd, auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_fn_exp_p(auto exp_, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_push_all(auto xs, auto env, auto exp_, auto rem);
[[nodiscard]] AlVal xa_gtyp_infer_one(auto fn, auto params, auto body, auto ptypes, auto sktmap, auto funs, auto ft2, auto st0, auto mset, auto grtbl, auto wlim, auto w);
[[nodiscard]] AlVal xa_gtyp_infer_names_idx(auto names, auto funs, auto gidx, auto acc);
[[nodiscard]] AlVal xa_gtyp_cg_walk(auto x, auto stk, auto info, int64_t fid, auto acc, auto selfr, AlMap nsym, AlMap seen, AlMap deps, AlMap selfs);
[[nodiscard]] AlVal xa_gtyp_chk_defuns_idx(auto names, auto funs, auto ft2, auto st0, auto has_gen, auto gidx, auto midx, auto tpidx, auto efidx, auto fnidx, auto msets, auto grtbl, auto wlim, auto w);
[[nodiscard]] AlVal xa_gtyp_infer_mod(auto names, auto eligible, auto funs, auto ft2, auto st0, auto has_gen, auto msets, auto wlim, auto f1);
[[nodiscard]] AlVal xa_typ_chk_defuns(auto names, auto funs, auto ftypes, auto stypes, auto msets);
[[nodiscard]] AlVal xa_inline_or_guard(auto ms, auto vsym, auto st0, auto acc);
[[nodiscard]] AlVal xa_strip_la_eval(auto expr, auto kstk, auto st0, auto tpset);
[[nodiscard]] AlVal xa_strip_la_cont(auto val, auto kstk, auto st0, auto tpset);
[[nodiscard]] AlVal xa_rw_need_push(auto kind, auto rest, auto stk);
[[nodiscard]] AlVal xa_rw_need_step(auto x, auto kind, auto rest, auto stk, auto mode);
[[nodiscard]] AlVal xa_strip_la_need_expr(auto x, auto kind, auto rest, auto stk);
[[nodiscard]] AlVal xa_strict_check_typed_binders(auto bs, auto st0, auto fn, auto what);
[[nodiscard]] AlVal xa_infer_types_mod_core(auto mod, auto do_chk, auto do_f64abi, auto defer);
[[nodiscard]] AlVal xa_xif_merge_extft(auto ft, auto st);
[[nodiscard]] AlVal xa_gtyp_check_mod_lim_sub(auto names, auto chk_names, auto funs, auto tops, auto ft2, auto st0, auto msets, auto wlim);

/// Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
/// `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
[[nodiscard]] AlVal xa_gtyp_eval(auto expr, auto env, auto kstk, auto state, auto dyn) {
  if (al_is_null(expr)) {
    return xa_gtyp_cont("nil", env, kstk, state, dyn);
  } else if (al_is_f64(expr)) {
    return xa_gtyp_cont("f64", env, kstk, state, dyn);
  } else if (al_is_int(expr)) {
    return xa_gtyp_cont(xa_gtyp_int_lit_type(expr), env, kstk, state, dyn);
  } else if (al_is_str(expr)) {
    return xa_gtyp_cont("str", env, kstk, state, dyn);
  } else if (al_is_sym(expr)) {
    const auto sr = xa_gtyp_eval_sym(expr, env, state, dyn);
    return xa_gtyp_cont(al_head(sr), env, kstk, state, al_tail(sr));
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_gtyp_eval(
        hd,
        env,
        al_cons(std::vector<AlVal>{int64_t{0}, "", expr, nullptr, args, env}, kstk),
        state,
        dyn
      );
    } else {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("quote"))) {
        const auto qr = xa_gtyp_quote_eval(al_head(args), nullptr, dyn);
        return xa_gtyp_cont(al_head(qr), env, kstk, state, al_tail(qr));
      } else if (al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("with-arena"))) {
        if (al_is_null(args)) {
          return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
        } else if (al_is_null(al_tail(args))) {
          return xa_gtyp_eval(al_head(args), env, kstk, state, dyn);
        } else {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{4},
              xa_gtyp_push_pairs_env(al_tail(args), env),
              true,
              nullptr,
            }, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*"))) {
        const auto bnds = al_head(args);
        const auto body = al_tail(args);
        if (al_is_null(body)) {
          return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
        } else {
          const auto bprog = xa_mac_mk_progn(body);
          if (al_is_null(bnds)) {
            return xa_gtyp_eval(bprog, env, kstk, state, dyn);
          } else {
            const auto b0 = al_head(bnds);
            const auto v0 = al_str(xa_mac_bnd_var(b0));
            const auto r0 = al_nth(int64_t{1}, b0);
            const auto bgid = al_tail(dyn);
            const auto fr = al_if(al_eq(hd, al_sym("let*")), [&]() { return std::vector<AlVal>{int64_t{3}, v0, al_tail(bnds), bprog, env, bgid, r0}; }, [&]() { return std::vector<AlVal>{int64_t{2}, v0, al_tail(bnds), bprog, env, env, bgid, r0}; });
            return xa_gtyp_eval(r0, env, al_cons(fr, kstk), state, dyn);
          }
        }
      } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
        } else {
          return xa_gtyp_eval(
            al_nth(int64_t{1}, args),
            env,
            al_cons(std::vector<AlVal>{int64_t{14}, al_head(args), al_tail(al_tail(args)), env}, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("lambda"))) {
        return xa_gtyp_eval_lambda_arm(args, env, kstk, state, dyn);
      } else if (al_equal(xar_case_k, al_sym("values"))) {
        if (al_is_null(args)) {
          return xa_gtyp_cont(al_list("values", nullptr), env, kstk, state, dyn);
        } else if (al_is_null(al_tail(args))) {
          return xa_gtyp_eval(al_head(args), env, kstk, state, dyn);
        } else {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{int64_t{13}, nullptr, al_tail(args), env}, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("future"))) {
        if (al_is_pair(args)) {
          [[maybe_unused]] const auto _wp = xa_gtyp_chk_worker_eff(
            "future",
            xa_gtyp_lam_eff_body(al_list(al_head(args)), env, state, al_head(dyn)),
            state
          );
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{int64_t{15}, env}, kstk),
            state,
            dyn
          );
        } else {
          return xa_gtyp_cont("future", env, kstk, state, dyn);
        }
      } else if (al_equal(xar_case_k, al_sym("if"))) {
        if (al_is_null(args)) {
          return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
        } else if (!al_is_pair(al_tail(args))) {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{4},
              xa_gtyp_push_pairs_env(al_tail(args), env),
              nullptr,
              nullptr,
            }, kstk),
            state,
            dyn
          );
        } else if (al_is_null(al_tail(al_tail(args)))) {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{5},
              al_list(al_head(args), al_head(al_tail(args)), nullptr),
              env,
              true,
            }, kstk),
            state,
            dyn
          );
        } else if (al_is_pair(al_tail(al_tail(args))) && al_is_null(al_tail(al_tail(al_tail(args))))) {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{int64_t{5}, args, env, nullptr}, kstk),
            state,
            dyn
          );
        } else {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{4},
              xa_gtyp_push_pairs_env(al_tail(args), env),
              nullptr,
              nullptr,
            }, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("cond"))) {
        return xa_gtyp_eval_cond(args, env, nullptr, "__err__", kstk, state, dyn, nullptr);
      } else if (al_equal(xar_case_k, al_sym("case"))) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
        } else {
          const auto scrut = al_head(args);
          [[maybe_unused]] const auto _lchk = al_if((al_is_pair(scrut) && al_equal(al_head(scrut), al_sym("if"))), [&]() { return xa_mty_chk_legacy_case(scrut, al_tail(args), env, state, dyn); }, [&]() { return true; });
          const auto hasdef = xa_gtyp_case_has_def_p(al_tail(args), nullptr);
          return xa_gtyp_eval(
            scrut,
            env,
            al_cons(std::vector<AlVal>{int64_t{8}, scrut, al_tail(args), hasdef, env}, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("and"))) {
        if (al_is_null(args)) {
          return xa_gtyp_cont("bool", env, kstk, state, dyn);
        } else if (al_is_null(al_tail(args))) {
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{int64_t{9}, env, nullptr}, kstk),
            state,
            dyn
          );
        } else {
          [[maybe_unused]] const auto _lchk = [&]() -> AlVal {
            if (al_is_pair(al_head(args)) &&
              al_is_sym(al_head(al_head(args))) &&
              al_equal(al_str(al_head(al_head(args))), "__xa_plain_vec_p")) {
              return xa_mty_chk_legacy_and(expr, env, state, dyn);
            } else {
              return true;
            }
          }();
          const auto items = xa_gtyp_short_circuit_items(args, true, env, state, dyn, nullptr);
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{4},
              al_tail(items),
              true,
              std::vector<AlVal>{int64_t{9}, env, true},
            }, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("or"))) {
        if (al_is_null(args)) {
          return xa_gtyp_cont("nil", env, kstk, state, dyn);
        } else {
          const auto items = xa_gtyp_short_circuit_items(args, nullptr, env, state, dyn, nullptr);
          return xa_gtyp_eval(
            al_head(args),
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, "__err__", al_tail(items), al_sym("or")}, kstk),
            state,
            dyn
          );
        }
      } else if (al_equal(xar_case_k, al_sym("catch-return")) || al_equal(xar_case_k, al_sym("return-val"))) {
        return xa_gtyp_eval_escape(al_str(hd), args, env, kstk, state, dyn);
      } else {
        return xa_gtyp_eval_else_arm(hd, args, expr, env, kstk, state, dyn);
      }
    }
  }
}

/// `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
/// generic type), returns `bool` for `t`, and otherwise looks up a function reference.
// local
[[nodiscard]] AlVal xa_gtyp_eval_sym(auto expr, auto env, auto state, auto dyn) {
  const auto nm = al_str(expr);
  const auto bh = xa_avl_get(nm, al_head(env));
  if (!al_is_null(bh)) {
    const auto typ = al_tail(bh);
    if (al_is_null(typ)) {
      return al_cons(nullptr, dyn);
    } else {
      return xa_gtyp_env_lookup_inst(typ, dyn);
    }
  } else if (al_eq(expr, true)) {
    return al_cons("bool", dyn);
  } else {
    [[maybe_unused]] const auto _n = xa_nt_chk_pred_value(nm, al_at_c<3>(state));
    return xa_gtyp_fn_ref_type(nm, state, dyn);
  }
}

/// `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
/// `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
/// `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
// local
[[nodiscard]] AlVal xa_gtyp_eval_lambda_arm(auto args, auto env, auto kstk, auto state, auto dyn) {
  const auto lh = xa_parse_lambda_hdr(args);
  const auto rawps = al_nth(int64_t{0}, lh);
  const auto hasret = al_nth(int64_t{2}, lh);
  const auto rawret = al_nth(int64_t{3}, lh);
  const auto lbody = al_nth(int64_t{4}, lh);
  if (al_is_null(lbody)) {
    return xa_gtyp_cont(
      al_list("fn", xa_gtyp_mk_nils(xa_list_len(rawps), nullptr), nullptr),
      env,
      kstk,
      state,
      dyn
    );
  } else {
    const auto is_call_arg = (al_is_pair(kstk) &&
      al_equal(al_at_c<0>(al_head(kstk)), int64_t{0}) &&
      ((!(al_equal(al_at_c<1>(al_head(kstk)), ""))) || al_is_pair(al_at_c<3>(al_head(kstk)))));
    const auto al = xa_gtyp_alloc_lam_params(
      rawps,
      env,
      al_tail(dyn),
      nullptr,
      state,
      (!al_truthy(is_call_arg))
    );
    const auto nenv = al_nth(int64_t{0}, al);
    const auto puvs = al_nth(int64_t{1}, al);
    const auto dyn1 = al_cons(al_head(dyn), al_nth(int64_t{2}, al));
    const auto leff = xa_gtyp_lam_eff_body(lbody, nenv, state, al_head(dyn1));
    if (al_truthy(hasret)) {
      [[maybe_unused]] const auto _rv = xa_gtyp_validate_body_type(rawret, state);
      const auto declret = xa_gtyp_raw_eval(rawret, al_at_c<7>(state), al_at_c<3>(state), nullptr);
      const auto dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, nullptr), state, dyn1);
      const auto subst2 = al_head(dyn2);
      const auto rparams = xa_gtyp_resolve_list(puvs, subst2, nullptr);
      const auto rret = xa_gtyp_resolve_eval(declret, subst2, nullptr);
      const auto cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, al_cons(rret, rparams), subst2, nullptr);
      return xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), env, kstk, state, dyn2);
    } else {
      return xa_gtyp_eval(
        xa_mac_mk_progn(lbody),
        nenv,
        al_cons(std::vector<AlVal>{int64_t{6}, env, puvs, leff}, kstk),
        state,
        dyn1
      );
    }
  }
}

/// `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
/// (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
/// `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
/// keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
// local
[[nodiscard]] AlVal xa_gtyp_eval_else_arm(auto hd, auto args, auto expr, auto env, auto kstk, auto state, auto dyn) {
  const auto hn = al_str(hd);
  if (al_equal(hn, "__xa_vec_lit")) {
    const auto qr = al_if(al_truthy(xa_typ_nullary_adt_literal(args, al_at_c<0>(state), al_at_c<3>(state))), [&]() { return xa_gtyp_eval_vec("vec", args, al_list("i64"), state, dyn); }, [&]() { return xa_gtyp_quote_eval(expr, nullptr, dyn); });
    return xa_gtyp_cont(al_head(qr), env, kstk, state, al_tail(qr));
  } else if (al_equal(hn, "__xa_uniq")) {
    return xa_gtyp_eval_uniq(args, env, kstk, state, dyn);
  } else if (al_equal(hn, "__xa_while")) {
    return xa_gtyp_eval_discard_args(args, env, kstk, state, dyn);
  } else if (al_equal(hn, "__xa_setq")) {
    if (al_is_pair(al_tail(args))) {
      return xa_gtyp_eval(al_nth(int64_t{1}, args), env, kstk, state, dyn);
    } else {
      return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
    }
  } else if ((al_equal(hn, "xa-try") || al_equal(hn, "__xa_b_xa-try")) &&
    al_is_null(xa_sb_has_p(hn, al_head(env))) &&
    al_is_null(xa_sb_has_p(hn, al_at_c<1>(state))) &&
    al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_is_pair(al_head(args)) &&
    al_is_sym(al_head(al_head(args))) &&
    al_equal(al_str(al_head(al_head(args))), "lambda")) {
    const auto lps = al_if(al_is_pair(al_tail(al_head(args))), [&]() { return al_nth(int64_t{1}, al_head(args)); }, [&]() { return nullptr; });
    if (al_is_pair(lps)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": xa-try expects a 0-argument thunk, got ", al_cat(al_str(xa_list_len(lps)), "-arg lambda"))))));
    } else {
      return xa_gtyp_eval(
        al_head(args),
        env,
        al_cons(std::vector<AlVal>{int64_t{12}, "vec", env, "xa-try"}, kstk),
        state,
        dyn
      );
    }
  } else if (al_is_null(args)) {
    return xa_gtyp_apply_call(hn, nullptr, nullptr, env, kstk, state, dyn);
  } else if (al_is_null(al_at_c<8>(state))) {
    return xa_gtyp_eval_fold_atoms(hn, args, env, kstk, state, dyn);
  } else {
    return xa_gtyp_eval(
      al_head(args),
      env,
      al_cons(std::vector<AlVal>{int64_t{0}, hn, args, nullptr, al_tail(args), env}, kstk),
      state,
      dyn
    );
  }
}

/// Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
/// continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
/// fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
// local
[[nodiscard]] AlVal xa_gtyp_eval_fold_atoms(auto hn, auto args, auto env, auto kstk, auto state, auto dyn) {
  const auto lex = al_head(env);
  const auto a0 = al_head(args);
  const auto r1 = al_tail(args);
  const auto v0 = xa_gtyp_try_atom_val(a0, lex);
  if (al_is_null(v0)) {
    return xa_gtyp_eval(
      a0,
      env,
      al_cons(std::vector<AlVal>{int64_t{0}, hn, args, nullptr, r1, env}, kstk),
      state,
      dyn
    );
  } else if (al_is_null(r1)) {
    return xa_gtyp_apply_call(hn, args, al_list(al_tail(v0)), env, kstk, state, dyn);
  } else {
    const auto a1 = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto v1 = xa_gtyp_try_atom_val(a1, lex);
    if (al_is_null(v1)) {
      return xa_gtyp_eval(
        a1,
        env,
        al_cons(std::vector<AlVal>{int64_t{0}, hn, args, al_list(al_tail(v0)), r2, env}, kstk),
        state,
        dyn
      );
    } else if (al_is_null(r2)) {
      return xa_gtyp_apply_call(hn, args, al_list(al_tail(v0), al_tail(v1)), env, kstk, state, dyn);
    } else {
      const auto a2 = al_head(r2);
      const auto r3 = al_tail(r2);
      const auto v2 = xa_gtyp_try_atom_val(a2, lex);
      if (al_is_null(v2)) {
        return xa_gtyp_eval(
          a2,
          env,
          al_cons(std::vector<AlVal>{int64_t{0}, hn, args, al_list(al_tail(v1), al_tail(v0)), r3, env}, kstk),
          state,
          dyn
        );
      } else if (al_is_null(r3)) {
        return xa_gtyp_apply_call(
          hn,
          args,
          al_list(al_tail(v0), al_tail(v1), al_tail(v2)),
          env,
          kstk,
          state,
          dyn
        );
      } else {
        return xa_gtyp_eval(
          al_head(r3),
          env,
          al_cons(std::vector<AlVal>{
            int64_t{0},
            hn,
            args,
            al_list(al_tail(v2), al_tail(v1), al_tail(v0)),
            al_tail(r3),
            env,
          }, kstk),
          state,
          dyn
        );
      }
    }
  }
}

/// Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
/// arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
[[nodiscard]] AlVal xa_gtyp_cont(auto val, auto env, auto kstk, auto state, auto dyn) {
  const auto wlim = al_at_c<8>(state);
  return xa_gtyp_cont_at(
    val,
    env,
    kstk,
    state,
    al_if(al_is_null(wlim), [&]() { return dyn; }, [&]() { return xa_gtyp_charge(val, wlim, dyn); })
  );
}

/// Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
/// kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
/// `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
[[nodiscard]] AlVal xa_gtyp_cont_at(auto val, auto env, auto kstk, auto state, auto dyn) {
  if (al_is_null(kstk)) {
    return al_cons(val, dyn);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_at_c<0>(fr);
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto done = al_at_c<3>(fr);
          const auto todo = al_at_c<4>(fr);
          const auto oenv = al_at_c<5>(fr);
          const auto hn = al_at_c<1>(fr);
          const auto args_orig = al_at_c<2>(fr);
          if (al_is_null(todo)) {
            const auto vals = [&]() -> AlVal {
              if (al_is_null(done)) {
                return al_list(val);
              } else if (al_is_null(al_tail(done))) {
                return al_list(al_head(done), val);
              } else {
                return xa_rev_prepend(done, al_list(val));
              }
            }();
            return xa_gtyp_apply_call(hn, args_orig, vals, oenv, rem, state, dyn);
          } else {
            return xa_gtyp_eval(
              al_head(todo),
              oenv,
              al_cons(std::vector<AlVal>{int64_t{0}, hn, args_orig, al_cons(val, done), al_tail(todo), oenv}, rem),
              state,
              dyn
            );
          }
        }
        case int64_t{1}:
        {
          return xa_gtyp_cont_at_1(val, env, fr, rem, state, dyn);
        }
        case int64_t{2}:
        {
          return xa_gtyp_cont_at_2(val, fr, rem, state, dyn);
        }
        case int64_t{3}:
        {
          return xa_gtyp_cont_at_3(val, fr, rem, state, dyn);
        }
        case int64_t{4}:
        {
          const auto todo = al_at_c<1>(fr);
          const auto keep = al_at_c<2>(fr);
          const auto after = al_at_c<3>(fr);
          if (al_is_null(todo)) {
            if (!al_is_null(after)) {
              return xa_gtyp_cont(val, env, al_cons(after, rem), state, dyn);
            } else {
              return xa_gtyp_cont(
                al_if(al_truthy(keep), [&]() { return val; }, [&]() { return nullptr; }),
                env,
                rem,
                state,
                dyn
              );
            }
          } else {
            const auto nx = al_head(todo);
            if (al_is_null(al_tail(todo)) && al_truthy(keep) && al_is_null(after)) {
              return xa_gtyp_eval(al_head(nx), al_tail(nx), rem, state, dyn);
            } else {
              return xa_gtyp_eval(
                al_head(nx),
                al_tail(nx),
                al_cons(std::vector<AlVal>{int64_t{4}, al_tail(todo), keep, after}, rem),
                state,
                dyn
              );
            }
          }
        }
        case int64_t{5}:
        {
          const auto args = al_at_c<1>(fr);
          const auto oenv = al_at_c<2>(fr);
          const auto snil = al_at_c<3>(fr);
          const auto c0 = al_head(args);
          const auto e1 = al_nth(int64_t{1}, args);
          const auto e2 = al_nth(int64_t{2}, args);
          const auto yes = xa_gtyp_f64_test_env(c0, true, oenv, state, al_head(dyn));
          const auto no = xa_gtyp_f64_test_env(c0, nullptr, oenv, state, al_head(dyn));
          const auto tenv = al_if(al_truthy(yes), [&]() { return xa_gtyp_if_then_env(c0, al_tail(yes), state, dyn); }, [&]() { return nullptr; });
          const auto eenv = al_if(al_truthy(no), [&]() { return xa_gtyp_if_else_env(c0, al_tail(no), state, dyn); }, [&]() { return nullptr; });
          if (al_is_null(yes)) {
            if (al_truthy(no)) {
              return xa_gtyp_eval(e2, eenv, rem, state, dyn);
            } else {
              return xa_gtyp_cont("__err__", env, rem, state, dyn);
            }
          } else if (al_is_null(no)) {
            return xa_gtyp_eval(e1, tenv, rem, state, dyn);
          } else {
            return xa_gtyp_eval(
              e1,
              tenv,
              al_cons(std::vector<AlVal>{
                int64_t{1},
                "__err__",
                al_list(al_cons(e2, eenv)),
                al_if(al_truthy(snil), [&]() { return al_sym("if2"); }, [&]() { return true; }),
              }, rem),
              state,
              dyn
            );
          }
        }
        case int64_t{6}:
        {
          const auto oenv = al_at_c<1>(fr);
          const auto puvs = al_at_c<2>(fr);
          const auto leff = al_at_c<3>(fr);
          const auto subst = al_head(dyn);
          const auto rparams = xa_gtyp_resolve_list(puvs, subst, nullptr);
          const auto rret = al_if(al_equal(val, "__err__"), [&]() { return nullptr; }, [&]() { return xa_gtyp_resolve_eval(val, subst, nullptr); });
          const auto cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, al_cons(rret, rparams), subst, nullptr);
          return xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), oenv, rem, state, dyn);
        }
        case int64_t{7}:
        {
          return xa_gtyp_cont_at_7(val, fr, rem, state, dyn);
        }
        case int64_t{8}:
        {
          const auto scrut = al_at_c<1>(fr);
          const auto cls = al_at_c<2>(fr);
          const auto hasdef = xa_sym_case_chk_eval(
            scrut,
            xa_gtyp_deref(val, al_head(dyn)),
            cls,
            al_at_c<3>(fr),
            al_at_c<6>(state)
          );
          const auto oenv = al_at_c<4>(fr);
          const auto arms = xa_gtyp_push_case_items(scrut, cls, oenv, state, dyn, nullptr);
          if (al_is_null(arms)) {
            return xa_gtyp_cont(nullptr, oenv, rem, state, dyn);
          } else {
            const auto a0 = al_head(arms);
            return xa_gtyp_eval(
              al_head(a0),
              al_tail(a0),
              al_cons(std::vector<AlVal>{int64_t{1}, "__err__", al_tail(arms), hasdef}, rem),
              state,
              dyn
            );
          }
        }
        case int64_t{10}:
        {
          const auto vnm = al_at_c<1>(fr);
          const auto vexp = al_at_c<2>(fr);
          const auto oenv = al_at_c<3>(fr);
          [[maybe_unused]] const auto _bc = al_if(al_equal(val, "__err__"), [&]() { return true; }, [&]() { return xa_gtrec_chk_binder_cast(val, vexp, al_head(dyn), "setq"); });
          if (al_equal(val, "__err__") ||
            (al_is_null(val) && al_is_null(xa_gtyp_eff_cast_bad_p(vexp, al_head(dyn))))) {
            return xa_gtyp_cont(val, oenv, rem, state, dyn);
          } else {
            const auto ur = xa_gtyp_compat_one(val, vexp, dyn);
            if (al_truthy(al_head(ur))) {
              return xa_gtyp_cont(val, oenv, rem, state, al_tail(ur));
            } else {
              throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": setq ", al_cat(vnm, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(vexp, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(val, al_head(dyn), nullptr))))))))));
            }
          }
        }
        case int64_t{11}:
        {
          return xa_gtyp_cont_at_11(val, fr, rem, state, dyn);
        }
        case int64_t{12}:
        {
          return xa_gtyp_cont_at_12(val, fr, rem, state, dyn);
        }
        case int64_t{13}:
        {
          const auto ndone = al_cons(xa_gtyp_primary_type(val, al_head(dyn)), al_at_c<1>(fr));
          const auto todo = al_at_c<2>(fr);
          const auto oenv = al_at_c<3>(fr);
          if (al_is_null(todo)) {
            return xa_gtyp_cont(al_list("values", al_reverse(ndone)), oenv, rem, state, dyn);
          } else {
            return xa_gtyp_eval(
              al_head(todo),
              oenv,
              al_cons(std::vector<AlVal>{int64_t{13}, ndone, al_tail(todo), oenv}, rem),
              state,
              dyn
            );
          }
        }
        case int64_t{14}:
        {
          const auto vars = al_at_c<1>(fr);
          const auto body = al_at_c<2>(fr);
          const auto oenv = al_at_c<3>(fr);
          const auto br = xa_gtyp_bind_mvlet(vars, val, oenv, state, dyn);
          const auto nenv = al_head(br);
          const auto dyn1 = al_tail(br);
          if (al_is_null(body)) {
            return xa_gtyp_cont(nullptr, oenv, rem, state, dyn1);
          } else {
            return xa_gtyp_eval(xa_mac_mk_progn(body), nenv, rem, state, dyn1);
          }
        }
        case int64_t{15}:
        {
          return xa_gtyp_cont(
            al_list("g", "future", al_list(xa_gtyp_primary_type(val, al_head(dyn)))),
            al_at_c<1>(fr),
            rem,
            state,
            dyn
          );
        }
        default: break;
      }
    }
    const auto dval = xa_gtyp_deref_raw(val, al_head(dyn));
    const auto multi = al_at_c<2>(fr);
    if (al_equal(dval, "bool") || al_equal(dval, "nil")) {
      return xa_gtyp_cont("bool", al_at_c<1>(fr), rem, state, dyn);
    } else if (al_truthy(multi) && al_truthy(xa_gtyp_ea_p(dval))) {
      return xa_gtyp_cont(al_list("ea"), al_at_c<1>(fr), rem, state, dyn);
    } else if (al_truthy(multi) && al_truthy(xa_gtyp_ja_p(dval))) {
      return xa_gtyp_cont(xa_gtyp_mk_ja(al_list(dval, "nil")), al_at_c<1>(fr), rem, state, dyn);
    } else if (al_truthy(multi) && (!al_is_null(dval)) && (!(al_equal(dval, "__err__")))) {
      return xa_gtyp_cont(xa_gtyp_mk_opt_k(dval, true), al_at_c<1>(fr), rem, state, dyn);
    } else {
      return xa_gtyp_cont(
        al_if(al_truthy(multi), [&]() { return nullptr; }, [&]() { return val; }),
        al_at_c<1>(fr),
        rem,
        state,
        dyn
      );
    }
  }
}

/// `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
/// strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
/// `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
// local
[[nodiscard]] AlVal xa_gtyp_cont_at_1(auto val, auto env, auto fr, auto rem, auto state, auto dyn) {
  const auto todo = al_at_c<2>(fr);
  const auto keep = al_at_c<3>(fr);
  const auto jval = [&]() -> AlVal {
    if (al_eq(keep, al_sym("or")) && (!al_is_null(todo))) {
      const auto dv = xa_gtyp_deref_raw(val, al_head(dyn));
      if (al_equal(dv, "nil")) {
        return "__err__";
      } else if (al_truthy(xa_gtyp_ja_p(dv))) {
        return xa_gtyp_ja_strip_nil(dv);
      } else if (al_is_pair(dv) && al_equal(al_head(dv), "?")) {
        return al_nth(int64_t{1}, dv);
      } else {
        return val;
      }
    } else {
      return val;
    }
  }();
  const auto strict_p = al_or(
    al_at_c<10>(state),
    [&]() -> AlVal {
      return (al_eq(keep, al_sym("if2")) || (al_eq(keep, al_sym("or")) && al_is_null(todo)));
    }
  );
  const auto jr = xa_gtyp_join2_strict(al_at_c<1>(fr), jval, dyn, strict_p);
  const auto nacc = al_head(jr);
  const auto dyn1 = al_tail(jr);
  if (al_is_null(todo)) {
    return xa_gtyp_cont(
      [&]() -> AlVal {
        if (al_truthy(keep)) {
          if (al_is_null(nacc)) {
            return nullptr;
          } else {
            return nacc;
          }
        } else {
          return xa_gtyp_join_nonexh(nacc, al_head(dyn1));
        }
      }(),
      env,
      rem,
      state,
      dyn1
    );
  } else {
    const auto nx = al_head(todo);
    return xa_gtyp_eval(
      al_head(nx),
      al_tail(nx),
      al_cons(std::vector<AlVal>{int64_t{1}, nacc, al_tail(todo), keep}, rem),
      state,
      dyn1
    );
  }
}

/// `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
/// via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
// local
[[nodiscard]] AlVal xa_gtyp_cont_at_2(auto val, auto fr, auto rem, auto state, auto dyn) {
  const auto vn = al_at_c<1>(fr);
  const auto btodo = al_at_c<2>(fr);
  const auto bprog = al_at_c<3>(fr);
  const auto oenv = al_at_c<4>(fr);
  const auto cenv = al_at_c<5>(fr);
  const auto bgid = al_at_c<6>(fr);
  const auto rhs0 = al_at_c<7>(fr);
  const auto mset = al_at_c<4>(state);
  const auto pval = xa_gtyp_primary_type(val, al_head(dyn));
  const auto btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, al_head(dyn), state);
  const auto nenv = xa_vlu_env_bind_len(
    vn,
    rhs0,
    oenv,
    mset,
    state,
    al_head(dyn),
    xa_gtyp_env_put_alias(vn, btyp, rhs0, oenv, mset, cenv)
  );
  if (al_is_null(btodo)) {
    return xa_gtyp_eval(bprog, nenv, rem, state, dyn);
  } else {
    const auto bn = al_head(btodo);
    const auto nvn = al_str(xa_mac_bnd_var(bn));
    const auto nrhs = al_nth(int64_t{1}, bn);
    return xa_gtyp_eval(
      nrhs,
      oenv,
      al_cons(std::vector<AlVal>{
        int64_t{2},
        nvn,
        al_tail(btodo),
        bprog,
        oenv,
        nenv,
        al_tail(dyn),
        nrhs,
      }, rem),
      state,
      dyn
    );
  }
}

/// `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`.
// local
[[nodiscard]] AlVal xa_gtyp_cont_at_3(auto val, auto fr, auto rem, auto state, auto dyn) {
  const auto vn = al_at_c<1>(fr);
  const auto btodo = al_at_c<2>(fr);
  const auto bprog = al_at_c<3>(fr);
  const auto cenv = al_at_c<4>(fr);
  const auto bgid = al_at_c<5>(fr);
  const auto rhs0 = al_at_c<6>(fr);
  const auto mset = al_at_c<4>(state);
  const auto pval = xa_gtyp_primary_type(val, al_head(dyn));
  const auto btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, al_head(dyn), state);
  const auto nenv = xa_vlu_env_bind_len(
    vn,
    rhs0,
    cenv,
    mset,
    state,
    al_head(dyn),
    xa_gtyp_env_put_alias(vn, btyp, rhs0, cenv, mset, cenv)
  );
  if (al_is_null(btodo)) {
    return xa_gtyp_eval(bprog, nenv, rem, state, dyn);
  } else {
    const auto bn = al_head(btodo);
    const auto nvn = al_str(xa_mac_bnd_var(bn));
    const auto nrhs = al_nth(int64_t{1}, bn);
    return xa_gtyp_eval(
      nrhs,
      nenv,
      al_cons(std::vector<AlVal>{int64_t{3}, nvn, al_tail(btodo), bprog, nenv, al_tail(dyn), nrhs}, rem),
      state,
      dyn
    );
  }
}

/// `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
/// join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
/// finalizes via `xa-gtyp-join-cond-arms`.
// local
[[nodiscard]] AlVal xa_gtyp_cont_at_7(auto val, auto fr, auto rem, auto state, auto dyn) {
  const auto cls = al_at_c<1>(fr);
  const auto oenv = al_at_c<2>(fr);
  const auto arms = al_at_c<3>(fr);
  const auto oexh = al_at_c<4>(fr);
  const auto tacc = al_at_c<5>(fr);
  const auto cl = al_head(cls);
  const auto test = al_head(cl);
  const auto isdef = xa_typ_cond_catch_all_p(test, al_head(oenv), al_at_c<1>(state));
  const auto branch = xa_gtyp_f64_test_env(test, true, oenv, state, al_head(dyn));
  const auto next = xa_gtyp_f64_test_env(test, nullptr, oenv, state, al_head(dyn));
  const auto tenv = al_if(al_truthy(branch), [&]() { return xa_gtyp_if_then_env(test, al_tail(branch), state, dyn); }, [&]() { return nullptr; });
  const auto eenv = al_if(al_truthy(next), [&]() { return xa_gtyp_if_else_env(test, al_tail(next), state, dyn); }, [&]() { return nullptr; });
  const auto tonly = al_and(branch, [&]() -> AlVal { return al_is_null(al_tail(cl)); });
  const auto narms = al_if((al_truthy(branch) && (!al_truthy(tonly))), [&]() { return al_cons(al_cons(xa_mac_mk_progn(al_tail(cl)), tenv), arms); }, [&]() { return arms; });
  const auto strict_p = al_at_c<10>(state);
  const auto dt = xa_gtyp_deref_raw(xa_gtyp_primary_type(val, al_head(dyn)), al_head(dyn));
  const auto vt0 = [&]() -> AlVal {
    if (al_truthy(isdef)) {
      return "bool";
    } else if (al_truthy(xa_gtyp_ja_p(dt))) {
      return xa_gtyp_ja_strip_nil(dt);
    } else if (al_is_pair(dt) && al_equal(al_head(dt), "?") && al_is_pair(al_tail(dt))) {
      return xa_gtyp_deref_raw(al_nth(int64_t{1}, dt), al_head(dyn));
    } else {
      return dt;
    }
  }();
  const auto jr = al_if((al_is_null(tonly) || ((!al_truthy(isdef)) && al_equal(vt0, "nil"))), [&]() { return al_cons(tacc, dyn); }, [&]() { return xa_gtyp_join2_strict(tacc, vt0, dyn, strict_p); });
  const auto ntacc = al_head(jr);
  const auto dyn1 = al_tail(jr);
  const auto closed = al_or(al_is_null(next), [&]() -> AlVal { return isdef; });
  const auto exh = al_or(
    oexh,
    [&]() -> AlVal {
      return xa_gtyp_cond_local_never_nil_p(test, oenv, state, al_head(dyn1));
    }
  );
  if (al_truthy(closed) || al_is_null(al_tail(cls))) {
    return xa_gtyp_join_cond_arms(
      narms,
      ntacc,
      al_or(closed, [&]() -> AlVal { return exh; }),
      oenv,
      rem,
      state,
      dyn1
    );
  } else {
    return xa_gtyp_eval_cond(al_tail(cls), eenv, narms, ntacc, rem, state, dyn1, exh);
  }
}

/// `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
/// fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
// local
[[nodiscard]] AlVal xa_gtyp_cont_at_11(auto val, auto fr, auto rem, auto state, auto dyn) {
  const auto declt = al_at_c<1>(fr);
  const auto oenv = al_at_c<2>(fr);
  const auto cval = xa_gtyp_primary_type(val, al_head(dyn));
  if (al_is_null(declt) || al_truthy(xa_gtyp_ea_p(declt))) {
    return xa_gtyp_cont(
      al_if((al_truthy(xa_gtyp_ea_p(declt)) && al_is_null(xa_gtyp_deref_raw(cval, al_head(dyn)))), [&]() { return declt; }, [&]() { return cval; }),
      oenv,
      rem,
      state,
      dyn
    );
  } else if (al_equal(cval, "__err__")) {
    return xa_gtyp_cont(declt, oenv, rem, state, dyn);
  } else {
    [[maybe_unused]] const auto _bc = xa_gtrec_chk_binder_cast(cval, declt, al_head(dyn), "let binder");
    [[maybe_unused]] const auto _nt = xa_nt_gchk_refined(cval, declt, state, dyn);
    const auto ur0 = xa_gtyp_compat_one(cval, declt, dyn);
    const auto ur = al_if(al_truthy(al_head(ur0)), [&]() { return ur0; }, [&]() { return xa_gtyp_lit_fit(al_at_c<3>(fr), cval, declt, oenv, state, dyn); });
    if (al_truthy(al_head(ur))) {
      const auto dyn1 = al_tail(ur);
      return xa_gtyp_cont(
        al_if((al_is_str(declt) && al_truthy(xa_gtyp_eff_erase_bad_p(cval, al_head(dyn1)))), [&]() { return xa_gtyp_resolve_eval(cval, al_head(dyn1), nullptr); }, [&]() { return xa_gtyp_resolve_eval(declt, al_head(dyn1), nullptr); }),
        oenv,
        rem,
        state,
        dyn1
      );
    } else {
      const auto da = xa_gtyp_deref(cval, al_head(dyn));
      const auto dk = xa_gtyp_deref(declt, al_head(dyn));
      if (al_is_pair(da) &&
        al_equal(al_head(da), "fn") &&
        al_is_pair(dk) &&
        al_equal(al_head(dk), "fn") &&
        al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, dk))) &&
        (!(al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk)))))) {
        throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": function effect ", al_cat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)), al_cat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk)))))))));
      } else {
        [[maybe_unused]] const auto _w = xa_gtrec_raise_why(state, cval, declt, al_head(dyn));
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": let binding expected ", al_cat(xa_gtyp_fmt_eval(declt, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(cval, al_head(dyn), nullptr))))))));
      }
    }
  }
}

/// Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
/// supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
[[nodiscard]] AlVal xa_gtyp_chk_ret(auto expr, auto env, auto exp_, auto state, auto dyn) {
  const auto er = xa_gtyp_eval(expr, env, nullptr, state, dyn);
  const auto tr = al_head(er);
  const auto dyn1 = al_tail(er);
  [[maybe_unused]] const auto _nt = xa_nt_gchk_refined(tr, exp_, state, dyn1);
  if ((al_is_null(exp_) || al_truthy(xa_gtyp_ea_p(exp_))) &&
    al_is_null(xa_gtyp_eff_claim_neg_p(tr, al_head(dyn1)))) {
    return dyn1;
  } else {
    const auto dtr = xa_gtyp_deref(tr, al_head(dyn1));
    const auto dexp = xa_gtyp_deref(exp_, al_head(dyn1));
    const auto strict_p = al_at_c<10>(state);
    const auto chk_tr = [&]() -> AlVal {
      if (al_is_null(strict_p) &&
        al_is_pair(dtr) &&
        al_equal(al_head(dtr), "values") &&
        al_is_null(xa_nth_safe(int64_t{2}, dtr)) &&
        (!(al_is_pair(dexp) && al_equal(al_head(dexp), "values")))) {
        if (al_is_pair(al_nth(int64_t{1}, dtr))) {
          return al_head(al_nth(int64_t{1}, dtr));
        } else {
          return "nil";
        }
      } else {
        return tr;
      }
    }();
    const auto ur0 = xa_gtyp_compat_one(chk_tr, exp_, dyn1);
    const auto ur = al_if(al_truthy(al_head(ur0)), [&]() { return ur0; }, [&]() { return xa_gtyp_lit_fit(expr, chk_tr, exp_, env, state, dyn1); });
    if (al_truthy(al_head(ur))) {
      return al_tail(ur);
    } else if (al_is_pair(dtr) &&
      al_equal(al_head(dtr), "fn") &&
      al_is_pair(dexp) &&
      al_equal(al_head(dexp), "fn") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, dtr)), xa_list_len(al_nth(int64_t{1}, dexp))) &&
      (!(al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(dtr), xa_gtyp_fn_eff(dexp)))))) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": function effect ", al_cat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dtr)), al_cat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dexp)))))))));
    } else {
      [[maybe_unused]] const auto _w = xa_gtrec_raise_why(state, tr, exp_, al_head(dyn1));
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": return expected ", al_cat(xa_gtyp_fmt_eval(exp_, al_head(dyn1), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(tr, al_head(dyn1), nullptr))))))));
    }
  }
}

/// Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
/// variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
[[nodiscard]] AlVal xa_gtyp_chk_push_seq(auto exprs, auto env, auto exp_, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else if (al_is_null(al_tail(exprs))) {
    return al_cons(al_list(al_head(exprs), env, exp_), stk);
  } else if (al_is_sym(al_head(exprs))) {
    return xa_gtyp_chk_push_seq(al_tail(exprs), env, exp_, stk);
  } else {
    return xa_gtyp_chk_push_seq(
      al_tail(exprs),
      env,
      exp_,
      al_cons(al_list(al_head(exprs), env, nullptr), stk)
    );
  }
}

/// Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types.
[[nodiscard]] AlVal xa_gtyp_chk_let_bnds(auto bnds, auto isstar, auto oenv, auto cenv, auto state, auto dyn) {
  if (al_is_null(bnds)) {
    return al_cons(cenv, dyn);
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_str(xa_mac_bnd_var(b));
    const auto evalenv = al_if(al_truthy(isstar), [&]() { return cenv; }, [&]() { return oenv; });
    const auto bgid = al_tail(dyn);
    const auto er = xa_gtyp_eval(al_nth(int64_t{1}, b), evalenv, nullptr, state, dyn);
    const auto tb = xa_gtyp_primary_type(al_head(er), al_head(al_tail(er)));
    const auto dyn1 = al_tail(er);
    const auto tbind = xa_gtyp_bind_val_type(vn, tb, bgid, al_at_c<4>(state), al_head(dyn1), state);
    const auto nenv = xa_vlu_env_bind_len(
      vn,
      al_nth(int64_t{1}, b),
      evalenv,
      al_at_c<4>(state),
      state,
      al_head(dyn1),
      xa_gtyp_env_put_alias(
        vn,
        tbind,
        al_nth(int64_t{1}, b),
        evalenv,
        al_at_c<4>(state),
        cenv
      )
    );
    return xa_gtyp_chk_let_bnds(al_tail(bnds), isstar, oenv, nenv, state, dyn1);
  }
}

/// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
/// test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
/// returns as a refined newtype); a `nil`-typed test never takes the clause.
[[nodiscard]] AlVal xa_gtyp_chk_test_only(auto tt, auto exp_, auto state, auto dyn) {
  const auto dt = xa_gtyp_deref(xa_gtyp_primary_type(tt, al_head(dyn)), al_head(dyn));
  if (al_is_null(exp_) || al_equal(dt, "nil") || al_equal(dt, "__err__")) {
    return dyn;
  } else {
    const auto vt = al_if((al_is_pair(dt) && al_equal(al_head(dt), "?") && al_is_pair(al_tail(dt))), [&]() { return xa_gtyp_deref(al_nth(int64_t{1}, dt), al_head(dyn)); }, [&]() { return dt; });
    [[maybe_unused]] const auto _nt = al_if(al_equal(vt, "nil"), [&]() { return true; }, [&]() { return xa_nt_gchk_refined(vt, exp_, state, dyn); });
    const auto ur = al_if(al_equal(vt, "nil"), [&]() { return al_cons(true, dyn); }, [&]() { return xa_gtyp_compat_one(vt, exp_, dyn); });
    if (al_truthy(al_head(ur))) {
      return al_tail(ur);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": return expected ", al_cat(xa_gtyp_fmt_eval(exp_, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(vt, al_head(dyn), nullptr))))))));
    }
  }
}

/// Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
/// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
[[nodiscard]] AlVal xa_gtyp_chk_cond_cls(auto cls, auto env, auto exp_, auto state, auto dyn, auto stk, auto exh) {
  if (al_is_null(cls)) {
    return al_cons(dyn, al_if((al_truthy(exh) || al_is_null(exp_)), [&]() { return stk; }, [&]() { return al_cons(al_list(nullptr, env, exp_), stk); }));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_gtyp_chk_cond_cls(al_tail(cls), env, exp_, state, dyn, stk, exh);
    } else {
      const auto test = al_head(cl);
      const auto er = xa_gtyp_eval(test, env, nullptr, state, dyn);
      const auto dyn0 = al_tail(er);
      const auto isdef = xa_typ_cond_catch_all_p(test, al_head(env), al_at_c<1>(state));
      const auto branch = xa_gtyp_f64_test_env(test, true, env, state, al_head(dyn0));
      const auto next = xa_gtyp_f64_test_env(test, nullptr, env, state, al_head(dyn0));
      const auto tenv = al_if(al_truthy(branch), [&]() { return xa_gtyp_if_then_env(test, al_tail(branch), state, dyn0); }, [&]() { return nullptr; });
      const auto eenv = al_if(al_truthy(next), [&]() { return xa_gtyp_if_else_env(test, al_tail(next), state, dyn0); }, [&]() { return nullptr; });
      const auto tonly = al_and(branch, [&]() -> AlVal { return al_is_null(al_tail(cl)); });
      const auto dyn1 = [&]() -> AlVal {
        if (al_truthy(tonly)) {
          return xa_gtyp_chk_test_only(
            al_if(al_truthy(isdef), [&]() { return "bool"; }, [&]() { return al_head(er); }),
            exp_,
            state,
            dyn0
          );
        } else {
          return dyn0;
        }
      }();
      const auto s1 = al_if((al_truthy(branch) && (!al_truthy(tonly))), [&]() { return xa_gtyp_chk_push_seq(al_tail(cl), tenv, exp_, stk); }, [&]() { return stk; });
      if (al_is_null(next) || al_truthy(isdef)) {
        return al_cons(dyn1, s1);
      } else {
        return xa_gtyp_chk_cond_cls(
          al_tail(cls),
          eenv,
          exp_,
          state,
          dyn1,
          s1,
          al_or(
            exh,
            [&]() -> AlVal {
              return xa_gtyp_cond_local_never_nil_p(test, env, state, al_head(dyn1));
            }
          )
        );
      }
    }
  }
}

/// Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks.
[[nodiscard]] AlVal xa_gtyp_chk_push_tuple_elems(auto args, auto es, auto env, auto stk) {
  if (al_is_null(args) || al_is_null(es)) {
    return stk;
  } else {
    return xa_gtyp_chk_push_tuple_elems(
      al_tail(args),
      al_tail(es),
      env,
      al_cons(al_list(al_head(args), env, al_head(es)), stk)
    );
  }
}

/// Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
/// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
[[nodiscard]] AlVal xa_gtyp_chk_case_cls(auto scrut, auto cls, auto hasdef, auto env, auto exp_, auto state, auto dyn, auto stk) {
  if (al_is_null(cls)) {
    if (al_truthy(hasdef) || al_is_null(exp_)) {
      return stk;
    } else {
      return al_cons(al_list(nullptr, env, exp_), stk);
    }
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_gtyp_chk_case_cls(scrut, al_tail(cls), hasdef, env, exp_, state, dyn, stk);
    } else {
      const auto nd = al_or(
        hasdef,
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(cl)),
            [&]() -> AlVal {
              return xa_case_is_def_head_p(al_head(cl));
            }
          );
        }
      );
      const auto aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn);
      const auto s1 = [&]() -> AlVal {
        if (al_is_null(al_tail(cl))) {
          if (al_is_null(exp_)) {
            return stk;
          } else {
            return al_cons(al_list(nullptr, aenv, exp_), stk);
          }
        } else {
          return xa_gtyp_chk_push_seq(al_tail(cl), aenv, exp_, stk);
        }
      }();
      return xa_gtyp_chk_case_cls(scrut, al_tail(cls), nd, env, exp_, state, dyn, s1);
    }
  }
}

/// Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`).
[[nodiscard]] AlVal xa_gtyp_chk_push_any_list(auto xs, auto env, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_gtyp_chk_push_any_list(
      al_tail(xs),
      env,
      al_cons(al_list(al_head(xs), env, nullptr), stk)
    );
  }
}

/// Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
/// `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
[[nodiscard]] AlVal xa_gtyp_chk_loop(auto stk, auto state, auto dyn) {
  if (al_is_null(stk)) {
    return dyn;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(item);
    const auto env = al_nth(int64_t{1}, item);
    const auto exp_ = al_nth(int64_t{2}, item);
    if (al_is_null(al_is_pair(expr))) {
      if (al_is_null(exp_) && al_is_null(al_at_c<8>(state)) && al_is_null(al_is_sym(expr))) {
        return xa_gtyp_chk_loop(rem, state, dyn);
      } else {
        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
      }
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          if (al_is_null(exp_) && al_is_null(al_at_c<8>(state))) {
            return xa_gtyp_chk_loop(rem, state, dyn);
          } else {
            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          const auto cl = xa_gtyp_chk_lambda_arm(args, expr, env, exp_, rem, state, dyn);
          return xa_gtyp_chk_loop(al_head(cl), state, al_tail(cl));
        } else if (al_equal(xar_case_k, al_sym("vec"))) {
          const auto cv = xa_gtyp_chk_vec_arm(args, expr, env, exp_, rem, state, dyn);
          return xa_gtyp_chk_loop(al_head(cv), state, al_tail(cv));
        } else if (al_equal(xar_case_k, al_sym("list"))) {
          if (al_is_null(exp_) &&
            al_is_null(al_at_c<8>(state)) &&
            al_is_null(al_at_c<10>(state)) &&
            al_is_null(xa_avl_get("list", al_head(env))) &&
            al_is_null(xa_sb_get("list", al_at_c<1>(state)))) {
            return xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn);
          } else {
            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
          }
        } else if (al_equal(xar_case_k, al_sym("cons"))) {
          if (al_is_null(exp_) &&
            al_is_null(al_at_c<8>(state)) &&
            al_is_null(al_at_c<10>(state)) &&
            al_is_pair(args) &&
            al_is_pair(al_tail(args)) &&
            al_is_null(al_tail(al_tail(args))) &&
            al_is_null(xa_avl_get("cons", al_head(env))) &&
            al_is_null(xa_sb_get("cons", al_at_c<1>(state)))) {
            return xa_gtyp_chk_loop(
              al_cons(al_list(al_head(args), env, nullptr), al_cons(al_list(al_nth(int64_t{1}, args), env, nullptr), rem)),
              state,
              dyn
            );
          } else {
            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
          }
        } else if (al_equal(xar_case_k, al_sym("values"))) {
          if (al_is_null(exp_) && al_is_null(al_at_c<8>(state)) && al_is_null(al_at_c<10>(state))) {
            return xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn);
          } else {
            const auto dexp = al_if(al_is_null(exp_), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(exp_, al_head(dyn)); });
            if (al_is_pair(dexp) &&
              al_equal(al_head(dexp), "values") &&
              al_equal(xa_list_len(args), xa_list_len(al_nth(int64_t{1}, dexp)))) {
              return xa_gtyp_chk_loop(
                xa_gtyp_chk_push_tuple_elems(args, al_nth(int64_t{1}, dexp), env, rem),
                state,
                dyn
              );
            } else {
              return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
            }
          }
        } else if (al_equal(xar_case_k, al_sym("error"))) {
          if (al_is_null(xa_sb_has_p("error", al_head(env))) &&
            al_is_null(xa_sb_get("error", al_at_c<1>(state)))) {
            return xa_gtyp_chk_loop(rem, state, al_tail(xa_gtyp_eval(expr, env, nullptr, state, dyn)));
          } else {
            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
          }
        } else if (al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp_, rem), state, dyn);
        } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*"))) {
          const auto lr = xa_gtyp_chk_let_bnds(al_head(args), al_eq(hd, al_sym("let*")), env, env, state, dyn);
          return xa_gtyp_chk_loop(
            xa_gtyp_chk_push_seq(al_tail(args), al_head(lr), exp_, rem),
            state,
            al_tail(lr)
          );
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          const auto pr = xa_gtyp_eval(al_nth(int64_t{1}, args), env, nullptr, state, dyn);
          const auto br = xa_gtyp_bind_mvlet(al_head(args), al_head(pr), env, state, al_tail(pr));
          return xa_gtyp_chk_loop(
            xa_gtyp_chk_push_seq(al_tail(al_tail(args)), al_head(br), exp_, rem),
            state,
            al_tail(br)
          );
        } else if (al_equal(xar_case_k, al_sym("if"))) {
          const auto ci = xa_gtyp_chk_if_arm(args, env, exp_, rem, state, dyn);
          return xa_gtyp_chk_loop(al_head(ci), state, al_tail(ci));
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          const auto cr = xa_gtyp_chk_cond_cls(args, env, exp_, state, dyn, rem, nullptr);
          return xa_gtyp_chk_loop(al_tail(cr), state, al_head(cr));
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          [[maybe_unused]] const auto _lchk = [&]() -> AlVal {
            if (al_is_pair(args) &&
              al_is_pair(al_tail(args)) &&
              al_is_pair(al_head(args)) &&
              al_equal(al_head(al_head(args)), al_sym("if"))) {
              return xa_mty_chk_legacy_case(al_head(args), al_tail(args), env, state, dyn);
            } else {
              return true;
            }
          }();
          const auto sr = al_if(al_is_pair(args), [&]() { return xa_gtyp_eval(al_head(args), env, nullptr, state, dyn); }, [&]() { return al_cons(nullptr, dyn); });
          const auto dyn1 = al_tail(sr);
          const auto s1 = [&]() -> AlVal {
            if (al_is_pair(al_tail(args))) {
              return xa_gtyp_chk_case_cls(
                al_head(args),
                al_tail(args),
                xa_sym_case_chk_gen(
                  al_head(args),
                  xa_gtyp_deref(al_head(sr), al_head(dyn1)),
                  al_tail(args),
                  nullptr
                ),
                env,
                exp_,
                state,
                dyn1,
                rem
              );
            } else if (al_is_null(exp_)) {
              return rem;
            } else {
              return al_cons(al_list(nullptr, env, exp_), rem);
            }
          }();
          return xa_gtyp_chk_loop(s1, state, dyn1);
        } else if (al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("and"))) {
          if (al_is_pair(args) &&
            (al_eq(hd, al_sym("or")) || al_is_null(al_tail(args))) &&
            al_truthy(xa_gtyp_fn_exp_p(exp_, dyn))) {
            if (al_eq(hd, al_sym("or"))) {
              return xa_gtyp_chk_loop(xa_gtyp_chk_push_all(args, env, exp_, rem), state, dyn);
            } else {
              return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp_, rem), state, dyn);
            }
          } else {
            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
          }
        } else {
          const auto ce = xa_gtyp_chk_else_arm(hd, args, expr, env, exp_, rem, state, dyn);
          return xa_gtyp_chk_loop(al_head(ce), state, al_tail(ce));
        }
      }
    }
  }
}

/// `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
/// declared return and effect (`!e <= expected`), and queues the body under the expected return type.
// local
[[nodiscard]] AlVal xa_gtyp_chk_lambda_arm(auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn) {
  const auto dexp = xa_gtyp_unwrap_opt(exp_, al_head(dyn));
  if (al_is_pair(dexp) && al_equal(al_head(dexp), "fn") && al_is_pair(args)) {
    const auto lh = xa_parse_lambda_hdr(args);
    const auto rawps = al_nth(int64_t{0}, lh);
    const auto hasret = al_nth(int64_t{2}, lh);
    const auto rawret = al_nth(int64_t{3}, lh);
    const auto lbody = al_nth(int64_t{4}, lh);
    const auto fps = al_nth(int64_t{1}, dexp);
    const auto fret = al_nth(int64_t{2}, dexp);
    const auto deff = xa_gtyp_fn_eff(dexp);
    if (!(al_equal(xa_list_len(rawps), xa_list_len(fps)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": return expected ", al_cat(xa_gtyp_fmt_eval(dexp, al_head(dyn), nullptr), al_cat(", got ", al_cat(al_str(xa_list_len(rawps)), "-arg lambda"))))))));
    } else {
      const auto br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn);
      const auto nenv = al_head(br);
      const auto dyn0 = al_tail(br);
      const auto leff = xa_gtyp_lam_eff_body(lbody, nenv, state, al_head(dyn0));
      [[maybe_unused]] const auto _efchk = [&]() -> AlVal {
        if ((!al_is_null(deff)) && (!(al_truthy(xa_gtyp_eff_sub_p(leff, deff))))) {
          throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": function effect ", al_cat(xa_gtyp_fmt_eff(leff), al_cat(" exceeds expected ", xa_gtyp_fmt_eff(deff))))))));
        } else {
          return true;
        }
      }();
      if (al_truthy(hasret)) {
        [[maybe_unused]] const auto _rv = xa_gtyp_validate_body_type(rawret, state);
        const auto dret = xa_gtyp_raw_eval(rawret, al_at_c<7>(state), al_at_c<3>(state), nullptr);
        const auto ur = al_if(al_is_null(fret), [&]() { return al_cons(true, dyn0); }, [&]() { return xa_gtyp_unify_one(dret, fret, dyn0); });
        if (al_truthy(al_head(ur))) {
          return al_cons(xa_gtyp_chk_push_seq(lbody, nenv, dret, rem), al_tail(ur));
        } else {
          throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": return expected ", al_cat(xa_gtyp_fmt_eval(fret, al_head(dyn0), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(dret, al_head(dyn0), nullptr))))))));
        }
      } else {
        return al_cons(xa_gtyp_chk_push_seq(lbody, nenv, fret, rem), dyn0);
      }
    }
  } else {
    return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
  }
}

/// `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
/// and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
// local
[[nodiscard]] AlVal xa_gtyp_chk_vec_arm(auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn) {
  if (al_is_null(exp_) &&
    al_is_null(al_at_c<8>(state)) &&
    al_is_null(al_at_c<10>(state)) &&
    al_is_null(xa_avl_get("vec", al_head(env))) &&
    al_is_null(xa_sb_get("vec", al_at_c<1>(state)))) {
    return al_cons(xa_gtyp_chk_push_any_list(args, env, rem), dyn);
  } else if ((!al_is_null(exp_)) &&
    al_is_null(xa_avl_get("vec", al_head(env))) &&
    al_is_null(xa_sb_get("vec", al_at_c<1>(state))) &&
    al_truthy([&]() -> AlVal {
      const auto dexp = xa_gtyp_unwrap_opt(exp_, al_head(dyn));
      return (al_is_pair(dexp) &&
        al_equal(al_head(dexp), "g") &&
        al_equal(al_nth(int64_t{1}, dexp), "tuple"));
    }())) {
    const auto dexp = xa_gtyp_unwrap_opt(exp_, al_head(dyn));
    const auto es = al_nth(int64_t{2}, dexp);
    if (al_equal(xa_list_len(args), xa_list_len(es))) {
      return al_cons(xa_gtyp_chk_push_tuple_elems(args, es, env, rem), dyn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": return expected ", al_cat(xa_gtyp_fmt_eval(dexp, al_head(dyn), nullptr), al_cat(", got ", al_cat(al_str(xa_list_len(args)), "-element vec"))))))));
    }
  } else {
    return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
  }
}

/// `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
/// `then`/`else` refinement.
// local
[[nodiscard]] AlVal xa_gtyp_chk_if_arm(auto args, auto env, auto exp_, auto rem, auto state, auto dyn) {
  const auto dyn1 = al_if(al_is_pair(args), [&]() { return al_tail(xa_gtyp_eval(al_head(args), env, nullptr, state, dyn)); }, [&]() { return dyn; });
  const auto yes = al_if(al_is_pair(args), [&]() { return xa_gtyp_f64_test_env(al_head(args), true, env, state, al_head(dyn1)); }, [&]() { return al_cons(true, env); });
  const auto no = al_if(al_is_pair(args), [&]() { return xa_gtyp_f64_test_env(al_head(args), nullptr, env, state, al_head(dyn1)); }, [&]() { return al_cons(true, env); });
  const auto tenv = [&]() -> AlVal {
    if (al_truthy(yes) && al_is_pair(args)) {
      return xa_gtyp_if_then_env(al_head(args), al_tail(yes), state, dyn1);
    } else if (al_truthy(yes)) {
      return al_tail(yes);
    } else {
      return env;
    }
  }();
  const auto eenv = [&]() -> AlVal {
    if (al_truthy(no) && al_is_pair(args)) {
      return xa_gtyp_if_else_env(al_head(args), al_tail(no), state, dyn1);
    } else if (al_truthy(no)) {
      return al_tail(no);
    } else {
      return env;
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_truthy(no)) {
      return al_cons(al_list(
        al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
        eenv,
        exp_
      ), rem);
    } else {
      return rem;
    }
  }();
  const auto s2 = al_if((al_truthy(yes) && al_is_pair(al_tail(args))), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), tenv, exp_), s1); }, [&]() { return s1; });
  return al_cons(s2, dyn1);
}

/// `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
/// `__xa_uniq`) specially and otherwise falls back to a normal return check.
// local
[[nodiscard]] AlVal xa_gtyp_chk_else_arm(auto hd, auto args, auto expr, auto env, auto exp_, auto rem, auto state, auto dyn) {
  const auto hn = al_str(hd);
  if ((al_len(hn) > int64_t{0}) && (al_at_c<0>(hn) == int64_t{95})) {
    if (al_equal(hn, "__xa_vec_lit")) {
      if (al_is_null(exp_) && al_is_null(al_at_c<8>(state))) {
        return al_cons(rem, dyn);
      } else {
        return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
      }
    } else if (al_equal(hn, "__xa_contract_fail") || al_equal(hn, "__xa_b_error")) {
      return al_cons(rem, al_tail(xa_gtyp_eval(expr, env, nullptr, state, dyn)));
    } else if (al_equal(hn, "__xa_uniq")) {
      const auto mspec = xa_mty_marker_spec(args);
      if (al_is_pair(mspec) &&
        al_equal(al_str(al_head(mspec)), "__xa_mexh") &&
        al_is_pair(al_tail(args))) {
        const auto r = xa_mty_sync(al_nth(int64_t{1}, mspec), env, state, dyn);
        [[maybe_unused]] const auto _a = xa_mty_analyze(
          al_head(r),
          al_nth(int64_t{2}, mspec),
          al_nth(int64_t{3}, mspec),
          xa_mty_cx(state, al_tail(r))
        );
        return al_cons(al_cons(al_list(al_nth(int64_t{1}, args), env, exp_), rem), al_tail(r));
      } else if (al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
        return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
      } else {
        return al_cons(al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), env, exp_), rem); }, [&]() { return rem; }), dyn);
      }
    } else {
      return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
    }
  } else {
    return al_cons(rem, xa_gtyp_chk_ret(expr, env, exp_, state, dyn));
  }
}

/// Tests whether the expectation is a function type for bidirectional checking of short-circuit operands.
[[nodiscard]] AlVal xa_gtyp_fn_exp_p(auto exp_, auto dyn) {
  const auto d = xa_gtyp_deref(exp_, al_head(dyn));
  return (al_is_pair(d) && al_equal(al_head(d), "fn"));
}

/// Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
/// produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
[[nodiscard]] AlVal xa_gtyp_chk_push_all(auto xs, auto env, auto exp_, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else if (al_is_null(al_tail(xs))) {
    return al_cons(al_list(al_head(xs), env, exp_), rem);
  } else if (al_is_null(al_head(xs))) {
    return xa_gtyp_chk_push_all(al_tail(xs), env, exp_, rem);
  } else {
    return xa_gtyp_chk_push_all(
      al_tail(xs),
      env,
      exp_,
      al_cons(al_list(al_head(xs), env, xa_gtyp_mk_opt(exp_)), rem)
    );
  }
}

/// Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
/// everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
[[nodiscard]] AlVal xa_gtyp_widened_p(auto gr) {
  return al_equal(gr, "__any__");
}

/// Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
/// (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
[[nodiscard]] AlVal xa_gtyp_alpha_eq_loop(auto stk, auto m1, auto m2) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto pr = al_head(stk);
    const auto a = al_head(pr);
    const auto b = al_tail(pr);
    const auto rem = al_tail(stk);
    if (al_is_pair(a) &&
      al_is_pair(b) &&
      al_equal(al_head(a), "uv") &&
      al_equal(al_head(b), "uv") &&
      al_is_pair(al_tail(a)) &&
      al_is_pair(al_tail(b))) {
      const auto ka = al_str(al_nth(int64_t{1}, a));
      const auto kb = al_str(al_nth(int64_t{1}, b));
      const auto ha = xa_avl_get(ka, m1);
      const auto hb = xa_avl_get(kb, m2);
      if (al_is_null(ha) && al_is_null(hb)) {
        return xa_gtyp_alpha_eq_loop(rem, xa_avl_put(ka, kb, m1), xa_avl_put(kb, ka, m2));
      } else if ((!al_is_null(ha)) &&
        (!al_is_null(hb)) &&
        al_equal(al_tail(ha), kb) &&
        al_equal(al_tail(hb), ka)) {
        return xa_gtyp_alpha_eq_loop(rem, m1, m2);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(a) && al_is_pair(b)) {
      return xa_gtyp_alpha_eq_loop(
        al_cons(al_cons(al_head(a), al_head(b)), al_cons(al_cons(al_tail(a), al_tail(b)), rem)),
        m1,
        m2
      );
    } else if (al_is_pair(a) || al_is_pair(b)) {
      return nullptr;
    } else if (al_equal(a, b)) {
      return xa_gtyp_alpha_eq_loop(rem, m1, m2);
    } else {
      return nullptr;
    }
  }
}

/// Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
/// callee in `cs` has a change stamp in `ctm` later than `s`.
[[nodiscard]] AlVal xa_gtyp_stale_p(auto cs, auto ctm, auto s) {
  if (al_is_null(s)) {
    return true;
  } else if (al_is_null(cs)) {
    return nullptr;
  } else {
    const auto c = al_get(ctm, al_head(cs));
    if ((!al_is_null(c)) && (c > s)) {
      return true;
    } else {
      return xa_gtyp_stale_p(al_tail(cs), ctm, s);
    }
  }
}

/// Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
/// returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
/// function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
/// `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
/// With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
/// stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
/// callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
/// type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
[[nodiscard]] AlVal xa_gtyp_infer_round(auto names, auto funs, auto ft2, auto st0, auto has_gen, auto msets, auto selfs, auto grtbl, auto wlim, auto w, auto chg, auto full, auto deps, auto clk, auto itm, auto ctm) {
  if (al_is_null(names)) {
    return al_list(grtbl, w, chg, clk, itm, ctm);
  } else {
    const auto fn = al_head(names);
    const auto old = xa_sb_get_val(fn, grtbl);
    if (al_truthy(xa_gtyp_widened_p(old)) ||
      (al_is_null(full) && al_is_null(xa_gtyp_stale_p(al_get(deps, fn), ctm, al_get(itm, fn))))) {
      return xa_gtyp_infer_round(
        al_tail(names),
        funs,
        ft2,
        st0,
        has_gen,
        msets,
        selfs,
        grtbl,
        wlim,
        w,
        chg,
        full,
        deps,
        clk,
        itm,
        ctm
      );
    } else {
      const auto frec = al_get(funs, fn);
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      const auto midx = al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfn-mono", st0); }, [&]() { return nullptr; });
      const auto mono = al_if(al_is_null(midx), [&]() { return nullptr; }, [&]() { return al_get(midx, fn); });
      const auto fnidx = al_if(al_is_null(mono), [&]() { return xa_sb_get_val(" ?ft2-norm", st0); }, [&]() { return nullptr; });
      const auto fnent = al_if(al_is_null(fnidx), [&]() { return nullptr; }, [&]() { return al_get(fnidx, fn); });
      const auto sktmap = [&]() -> AlVal {
        if (!al_is_null(mono)) {
          return nullptr;
        } else if (al_is_null(has_gen)) {
          return nullptr;
        } else {
          const auto tpidx = xa_sb_get_val(" ?gfntp-index", st0);
          const auto fntps = al_if(al_is_null(tpidx), [&]() { return nullptr; }, [&]() { return al_get(tpidx, fn); });
          if (al_is_null(fntps)) {
            return nullptr;
          } else {
            return xa_gtyp_skolem_tmap(fntps, nullptr);
          }
        }
      }();
      const auto ptypes0 = [&]() -> AlVal {
        if (!al_is_null(mono)) {
          return al_at_c<1>(mono);
        } else if (!al_is_null(fnent)) {
          return al_at_c<1>(fnent);
        } else {
          const auto gidx = al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfn-index", st0); }, [&]() { return nullptr; });
          const auto ghit = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return al_get(gidx, fn); });
          if (al_is_null(ghit)) {
            const auto fhit = xa_sb_get_val(fn, ft2);
            if (al_is_null(fhit)) {
              return nullptr;
            } else {
              return xa_gtyp_norm_list(al_head(fhit), nullptr);
            }
          } else {
            return xa_gtyp_raw_list(al_head(ghit), sktmap, st0, nullptr);
          }
        }
      }();
      const auto ptypes = xa_rest_fix_ptypes(fn, st0, ptypes0);
      const auto mset = al_get(msets, fn);
      const auto r1 = xa_gtyp_infer_one(
        fn,
        params,
        body,
        ptypes,
        sktmap,
        funs,
        ft2,
        st0,
        mset,
        grtbl,
        wlim,
        w
      );
      const auto inf1 = al_head(r1);
      const auto good = ((!al_is_null(inf1)) && (!(al_equal(inf1, "__err__"))));
      const auto fresh = al_and(
        good,
        [&]() -> AlVal {
          return (al_is_null(old) ||
            al_is_null(xa_gtyp_alpha_eq_loop(al_list(al_cons(old, inf1)), nullptr, nullptr)));
        }
      );
      const auto selfr = al_and(fresh, [&]() -> AlVal { return xa_sb_has_p(fn, selfs); });
      const auto r2 = [&]() -> AlVal {
        if (al_truthy(selfr)) {
          return xa_gtyp_infer_one(
            fn,
            params,
            body,
            ptypes,
            sktmap,
            funs,
            ft2,
            st0,
            mset,
            xa_sb_put(fn, inf1, grtbl),
            wlim,
            al_tail(r1)
          );
        } else {
          return r1;
        }
      }();
      const auto w1 = al_tail(r2);
      const auto inf = [&]() -> AlVal {
        if (al_truthy(selfr) &&
          al_is_null(xa_gtyp_alpha_eq_loop(al_list(al_cons(inf1, al_head(r2))), nullptr, nullptr))) {
          return "__any__";
        } else {
          return inf1;
        }
      }();
      const auto itm1 = al_put(itm, fn, clk);
      const auto clk1 = al_fx_add(clk, int64_t{1});
      if (al_is_null(good)) {
        if (al_is_null(old)) {
          return xa_gtyp_infer_round(
            al_tail(names),
            funs,
            ft2,
            st0,
            has_gen,
            msets,
            selfs,
            grtbl,
            wlim,
            w1,
            chg,
            full,
            deps,
            clk1,
            itm1,
            ctm
          );
        } else {
          return xa_gtyp_infer_round(
            al_tail(names),
            funs,
            ft2,
            st0,
            has_gen,
            msets,
            selfs,
            xa_sb_put(fn, "__any__", grtbl),
            wlim,
            w1,
            al_cons(fn, chg),
            full,
            deps,
            clk1,
            itm1,
            al_put(ctm, fn, clk)
          );
        }
      } else if (al_is_null(fresh)) {
        return xa_gtyp_infer_round(
          al_tail(names),
          funs,
          ft2,
          st0,
          has_gen,
          msets,
          selfs,
          grtbl,
          wlim,
          w1,
          chg,
          full,
          deps,
          clk1,
          itm1,
          ctm
        );
      } else {
        return xa_gtyp_infer_round(
          al_tail(names),
          funs,
          ft2,
          st0,
          has_gen,
          msets,
          selfs,
          xa_sb_put(fn, inf, grtbl),
          wlim,
          w1,
          al_cons(fn, chg),
          full,
          deps,
          clk1,
          itm1,
          al_put(ctm, fn, clk)
        );
      }
    }
  }
}

/// Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
/// (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
[[nodiscard]] AlVal xa_gtyp_infer_one(auto fn, auto params, auto body, auto ptypes, auto sktmap, auto funs, auto ft2, auto st0, auto mset, auto grtbl, auto wlim, auto w) {
  const auto env0 = xa_gtyp_env_bind_params(params, ptypes, al_cons(nullptr, nullptr));
  const auto state = xa_gtyp_make_state(fn, funs, ft2, st0, mset, grtbl, true, sktmap, wlim);
  const auto er = xa_gtyp_eval(
    xa_typ_last_expr(body),
    env0,
    nullptr,
    state,
    xa_vlu_with_facts(xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, nullptr)
  );
  const auto w1 = al_if(al_is_null(wlim), [&]() { return w; }, [&]() { return al_tail(al_tail(er)); });
  const auto inf0 = xa_gtyp_resolve_eval(al_head(er), al_head(al_tail(er)), nullptr);
  const auto inf = [&]() -> AlVal {
    if (al_is_pair(inf0) &&
      al_equal(al_head(inf0), "fn") &&
      al_is_null(xa_gtyp_fn_has_concrete_p(inf0, al_head(al_tail(er))))) {
      return "fn";
    } else if (al_equal(inf0, "nil") || (al_is_pair(inf0) && al_equal(al_head(inf0), "?"))) {
      return nullptr;
    } else {
      return xa_gtyp_widen_inf_opt(inf0);
    }
  }();
  return al_cons(inf, w1);
}

/// Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_name_sym_set(auto names, auto nset, AlMap acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto low = al_string_downcase(al_str(fn));
    const auto canon = al_get(nset, low);
    const AlMap a1 = al_put(acc, al_sym(fn), canon); // !unique
    return xa_gtyp_name_sym_set(
      al_tail(names),
      nset,
      al_if(al_equal(low, fn), [&]() { return a1; }, [&]() { return al_put(a1, al_sym(low), canon); })
    );
  }
}

/// Keeps the original case-insensitive vertex mapping, including collisions with declared functions.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_name_set(auto names, AlMap acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_gtyp_name_set(
      al_tail(names),
      al_put(acc, al_string_downcase(al_str(al_head(names))), al_head(names))
    );
  }
}

/// Indexes bodies that participate in inference; declared returns and empty bodies have no inference step.
[[nodiscard]] AlVal xa_gtyp_infer_names(auto names, auto funs, auto st0, auto has_gen, auto acc) {
  return xa_gtyp_infer_names_idx(
    names,
    funs,
    al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfn-index", st0); }, [&]() { return nullptr; }),
    acc
  );
}

/// Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`.
[[nodiscard]] AlVal xa_gtyp_infer_names_idx(auto names, auto funs, auto gidx, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto body = al_nth(int64_t{3}, al_get(funs, fn));
    const auto rawret = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return al_tail(al_get(gidx, fn)); });
    return xa_gtyp_infer_names_idx(
      al_tail(names),
      funs,
      gidx,
      al_if((al_truthy(body) && al_is_null(rawret)), [&]() { return al_cons(fn, acc); }, [&]() { return acc; })
    );
  }
}

/// Advance fused call-graph builder to the next non-empty function body in `ns`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
[[nodiscard]] AlVal xa_gtyp_cg_next(auto ns, auto nset, auto funs, int64_t fid, AlMap nsym, AlMap seen, AlMap deps, AlMap selfs) {
  if (al_is_null(ns)) {
    return al_cons(deps, selfs);
  } else {
    const auto fn = al_head(ns);
    const auto body = al_nth(int64_t{3}, al_get(funs, fn));
    if (al_is_null(body)) {
      return xa_gtyp_cg_next(al_tail(ns), nset, funs, fid, nsym, seen, deps, selfs);
    } else {
      const auto low = al_string_downcase(fn);
      return xa_gtyp_cg_walk(
        body,
        nullptr,
        std::vector<AlVal>{al_tail(ns), nset, funs, fn, low, al_sym(fn), al_sym(low)},
        fid,
        nullptr,
        nullptr,
        nsym,
        seen,
        deps,
        selfs
      );
    }
  }
}

/// Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
/// module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
[[nodiscard]] AlVal xa_gtyp_cg_walk(auto x, auto stk, auto info, int64_t fid, auto acc, auto selfr, AlMap nsym, AlMap seen, AlMap deps, AlMap selfs) {
  const auto has_tail = al_is_pair(x);
  const auto hd = al_if(al_truthy(has_tail), [&]() { return al_head(x); }, [&]() { return x; });
  const auto tl = al_if(al_truthy(has_tail), [&]() { return al_tail(x); }, [&]() { return nullptr; });
  if (al_truthy(has_tail) && al_is_pair(hd)) {
    return xa_gtyp_cg_walk(
      hd,
      al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
      info,
      fid,
      acc,
      selfr,
      nsym,
      seen,
      deps,
      selfs
    );
  } else if (al_is_sym(hd) && (!al_is_null(hd))) {
    if (al_eq(hd, al_at_c<5>(info)) || al_eq(hd, al_at_c<6>(info))) {
      if (al_truthy(tl)) {
        return xa_gtyp_cg_walk(tl, stk, info, fid, acc, true, nsym, seen, deps, selfs);
      } else if (al_is_null(stk)) {
        const auto fn = al_at_c<3>(info);
        return xa_gtyp_cg_next(
          al_at_c<0>(info),
          al_at_c<1>(info),
          al_at_c<2>(info),
          al_fx_add(fid, int64_t{1}),
          nsym,
          seen,
          al_if(al_truthy(acc), [&]() { return al_put(deps, fn, acc); }, [&]() { return deps; }),
          al_put(selfs, fn, true)
        );
      } else {
        return xa_gtyp_cg_walk(
          al_head(stk),
          al_tail(stk),
          info,
          fid,
          acc,
          true,
          nsym,
          seen,
          deps,
          selfs
        );
      }
    } else {
      const auto r0 = al_get(nsym, hd);
      if (al_eq(r0, int64_t{0})) {
        if (al_truthy(tl)) {
          return xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs);
        } else if (al_is_null(stk)) {
          const auto fn = al_at_c<3>(info);
          return xa_gtyp_cg_next(
            al_at_c<0>(info),
            al_at_c<1>(info),
            al_at_c<2>(info),
            al_fx_add(fid, int64_t{1}),
            nsym,
            seen,
            al_if(al_truthy(acc), [&]() { return al_put(deps, fn, acc); }, [&]() { return deps; }),
            al_if(al_truthy(selfr), [&]() { return al_put(selfs, fn, true); }, [&]() { return selfs; })
          );
        } else {
          return xa_gtyp_cg_walk(
            al_head(stk),
            al_tail(stk),
            info,
            fid,
            acc,
            selfr,
            nsym,
            seen,
            deps,
            selfs
          );
        }
      } else if (!al_is_null(r0)) {
        const auto add = (!(al_equal(al_get(seen, r0), fid)));
        const auto a1 = al_if(al_truthy(add), [&]() { return al_cons(r0, acc); }, [&]() { return acc; });
        if (al_truthy(tl)) {
          return xa_gtyp_cg_walk(
            tl,
            stk,
            info,
            fid,
            a1,
            selfr,
            nsym,
            al_if(al_truthy(add), [&]() { return al_put(seen, r0, fid); }, [&]() { return seen; }),
            deps,
            selfs
          );
        } else if (al_is_null(stk)) {
          const auto fn = al_at_c<3>(info);
          return xa_gtyp_cg_next(
            al_at_c<0>(info),
            al_at_c<1>(info),
            al_at_c<2>(info),
            al_fx_add(fid, int64_t{1}),
            nsym,
            al_if(al_truthy(add), [&]() { return al_put(seen, r0, fid); }, [&]() { return seen; }),
            al_if(al_truthy(a1), [&]() { return al_put(deps, fn, a1); }, [&]() { return deps; }),
            al_if(al_truthy(selfr), [&]() { return al_put(selfs, fn, true); }, [&]() { return selfs; })
          );
        } else {
          return xa_gtyp_cg_walk(
            al_head(stk),
            al_tail(stk),
            info,
            fid,
            a1,
            selfr,
            nsym,
            al_if(al_truthy(add), [&]() { return al_put(seen, r0, fid); }, [&]() { return seen; }),
            deps,
            selfs
          );
        }
      } else {
        const auto s = al_str(hd);
        const auto slen = al_len(s);
        if (al_truthy(xa_str_has_upper_p(s, int64_t{0}, slen))) {
          const auto k = al_string_downcase(s);
          const auto is_self = al_equal(k, al_at_c<4>(info));
          const auto r = al_and((!al_truthy(is_self)), [&]() -> AlVal { return al_get(al_at_c<1>(info), k); });
          const auto add = al_and(r, [&]() -> AlVal { return (!(al_equal(al_get(seen, r), fid))); });
          const auto a1 = al_if(al_truthy(add), [&]() { return al_cons(r, acc); }, [&]() { return acc; });
          const auto s1 = al_or(selfr, [&]() -> AlVal { return is_self; });
          if (al_truthy(tl)) {
            return xa_gtyp_cg_walk(
              tl,
              stk,
              info,
              fid,
              a1,
              s1,
              al_if((al_truthy(is_self) || al_truthy(r)), [&]() { return nsym; }, [&]() { return al_put(nsym, hd, int64_t{0}); }),
              al_if(al_truthy(add), [&]() { return al_put(seen, r, fid); }, [&]() { return seen; }),
              deps,
              selfs
            );
          } else if (al_is_null(stk)) {
            const auto fn = al_at_c<3>(info);
            return xa_gtyp_cg_next(
              al_at_c<0>(info),
              al_at_c<1>(info),
              al_at_c<2>(info),
              al_fx_add(fid, int64_t{1}),
              al_if((al_truthy(is_self) || al_truthy(r)), [&]() { return nsym; }, [&]() { return al_put(nsym, hd, int64_t{0}); }),
              al_if(al_truthy(add), [&]() { return al_put(seen, r, fid); }, [&]() { return seen; }),
              al_if(al_truthy(a1), [&]() { return al_put(deps, fn, a1); }, [&]() { return deps; }),
              al_if(al_truthy(s1), [&]() { return al_put(selfs, fn, true); }, [&]() { return selfs; })
            );
          } else {
            return xa_gtyp_cg_walk(
              al_head(stk),
              al_tail(stk),
              info,
              fid,
              a1,
              s1,
              al_if((al_truthy(is_self) || al_truthy(r)), [&]() { return nsym; }, [&]() { return al_put(nsym, hd, int64_t{0}); }),
              al_if(al_truthy(add), [&]() { return al_put(seen, r, fid); }, [&]() { return seen; }),
              deps,
              selfs
            );
          }
        } else if (al_truthy(tl)) {
          return xa_gtyp_cg_walk(
            tl,
            stk,
            info,
            fid,
            acc,
            selfr,
            al_put(nsym, hd, int64_t{0}),
            seen,
            deps,
            selfs
          );
        } else if (al_is_null(stk)) {
          const auto fn = al_at_c<3>(info);
          return xa_gtyp_cg_next(
            al_at_c<0>(info),
            al_at_c<1>(info),
            al_at_c<2>(info),
            al_fx_add(fid, int64_t{1}),
            al_put(nsym, hd, int64_t{0}),
            seen,
            al_if(al_truthy(acc), [&]() { return al_put(deps, fn, acc); }, [&]() { return deps; }),
            al_if(al_truthy(selfr), [&]() { return al_put(selfs, fn, true); }, [&]() { return selfs; })
          );
        } else {
          return xa_gtyp_cg_walk(
            al_head(stk),
            al_tail(stk),
            info,
            fid,
            acc,
            selfr,
            al_put(nsym, hd, int64_t{0}),
            seen,
            deps,
            selfs
          );
        }
      }
    }
  } else if (al_truthy(tl)) {
    return xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs);
  } else if (al_is_null(stk)) {
    const auto fn = al_at_c<3>(info);
    return xa_gtyp_cg_next(
      al_at_c<0>(info),
      al_at_c<1>(info),
      al_at_c<2>(info),
      al_fx_add(fid, int64_t{1}),
      nsym,
      seen,
      al_if(al_truthy(acc), [&]() { return al_put(deps, fn, acc); }, [&]() { return deps; }),
      al_if(al_truthy(selfr), [&]() { return al_put(selfs, fn, true); }, [&]() { return selfs; })
    );
  } else {
    return xa_gtyp_cg_walk(
      al_head(stk),
      al_tail(stk),
      info,
      fid,
      acc,
      selfr,
      nsym,
      seen,
      deps,
      selfs
    );
  }
}

/// Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
/// A dependency on a declared function can still order inferred functions through its body; the reverse map is
/// rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
// !unique: nsym: !map, deps: !map, selfs: !map
[[nodiscard]] AlVal xa_gtyp_call_graph(auto ns, auto nset, AlMap nsym, auto funs, AlMap deps, AlMap selfs) {
  return xa_gtyp_cg_next(ns, nset, funs, int64_t{1}, nsym, {}, deps, selfs);
}

/// Records `fn` as a caller of every callee in `cs` in the reverse call map.
// !unique: rdeps: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_add_callers(auto cs, auto fn, AlMap rdeps) {
  if (al_is_null(cs)) {
    return rdeps;
  } else {
    return xa_gtyp_add_callers(
      al_tail(cs),
      fn,
      al_put(rdeps, al_head(cs), al_cons(fn, al_get(rdeps, al_head(cs))))
    );
  }
}

/// Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
/// order so every callee's caller list matches an eager build.
// !unique: rdeps: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_rdeps_loop(auto ns, auto deps, AlMap rdeps) {
  if (al_is_null(ns)) {
    return rdeps;
  } else {
    return xa_gtyp_rdeps_loop(
      al_tail(ns),
      deps,
      xa_gtyp_add_callers(al_get(deps, al_head(ns)), al_head(ns), rdeps)
    );
  }
}

/// Marks the exact names to retain after touring the full dependency graph.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_name_set_exact(auto names, AlMap acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_gtyp_name_set_exact(al_tail(names), al_put(acc, al_head(names), true));
  }
}

/// Explicit-stack DFS in the original edge order, yielding only vertices with an inference step.
// !unique: seen: !map
[[nodiscard]] AlVal xa_gtyp_topo_loop(auto todo, auto stk, auto deps, AlMap seen, auto active, auto acc) {
  if (al_is_pair(stk)) {
    const auto fr = al_head(stk);
    const auto fn = al_head(fr);
    const auto rem = al_tail(fr);
    const auto rest = al_tail(stk);
    if (al_is_null(rem)) {
      return xa_gtyp_topo_loop(
        todo,
        rest,
        deps,
        seen,
        active,
        al_if((al_is_null(active) || al_has(active, fn)), [&]() { return al_cons(fn, acc); }, [&]() { return acc; })
      );
    } else if (al_has(seen, al_head(rem))) {
      return xa_gtyp_topo_loop(
        todo,
        al_cons(al_cons(fn, al_tail(rem)), rest),
        deps,
        seen,
        active,
        acc
      );
    } else {
      const auto c = al_head(rem);
      return xa_gtyp_topo_loop(
        todo,
        al_cons(al_cons(c, al_get(deps, c)), al_cons(al_cons(fn, al_tail(rem)), rest)),
        deps,
        al_put(seen, c, true),
        active,
        acc
      );
    }
  } else if (al_is_null(todo)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(todo))) {
    return xa_gtyp_topo_loop(al_tail(todo), stk, deps, seen, active, acc);
  } else {
    return xa_gtyp_topo_loop(
      al_tail(todo),
      al_list(al_cons(al_head(todo), al_get(deps, al_head(todo)))),
      deps,
      al_put(seen, al_head(todo), true),
      active,
      acc
    );
  }
}

/// Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
/// them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
[[nodiscard]] AlVal xa_gtyp_widen_deps(auto work, auto rdeps, auto grtbl, auto seen) {
  if (al_is_null(work)) {
    return grtbl;
  } else if (al_truthy(xa_sb_has_p(al_head(work), seen))) {
    return xa_gtyp_widen_deps(al_tail(work), rdeps, grtbl, seen);
  } else {
    const auto fn = al_head(work);
    const auto g2 = al_if(al_is_null(xa_sb_get_val(fn, grtbl)), [&]() { return grtbl; }, [&]() { return xa_sb_put(fn, "__any__", grtbl); });
    return xa_gtyp_widen_deps(
      xa_rev_prepend(xa_sb_get_val(fn, rdeps), al_tail(work)),
      rdeps,
      g2,
      xa_sb_put(fn, true, seen)
    );
  }
}

/// Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
/// point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
/// round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
/// Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
[[nodiscard]] AlVal xa_gtyp_infer_fix(auto names, auto funs, auto ft2, auto st0, auto has_gen, auto msets, auto selfs, auto grtbl, auto wlim, auto w, auto left, auto cgnames, auto deps, auto chg, auto full, auto clk, auto itm, auto ctm) {
  if (left <= int64_t{0}) {
    return al_cons(xa_gtyp_widen_deps(chg, xa_gtyp_rdeps_loop(cgnames, deps, {}), grtbl, nullptr), w);
  } else {
    const auto r = xa_gtyp_infer_round(
      names,
      funs,
      ft2,
      st0,
      has_gen,
      msets,
      selfs,
      grtbl,
      wlim,
      w,
      nullptr,
      full,
      deps,
      clk,
      itm,
      ctm
    );
    if (al_is_null(al_nth(int64_t{2}, r))) {
      return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
    } else {
      return xa_gtyp_infer_fix(
        names,
        funs,
        ft2,
        st0,
        has_gen,
        msets,
        selfs,
        al_nth(int64_t{0}, r),
        wlim,
        al_nth(int64_t{1}, r),
        (left - int64_t{1}),
        cgnames,
        deps,
        al_nth(int64_t{2}, r),
        full,
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r)
      );
    }
  }
}

/// True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`.
[[nodiscard]] AlVal xa_gtyp_list_has_pair_p(auto ts) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_is_pair(al_head(ts)) && (!al_truthy(xa_gtyp_ea_p(al_head(ts))))) {
    return true;
  } else {
    return xa_gtyp_list_has_pair_p(al_tail(ts));
  }
}

/// Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`.
// local
[[nodiscard]] AlVal xa_gtyp_all_any_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if ((!al_is_null(al_head(xs))) && (!al_truthy(xa_gtyp_ea_p(al_head(xs))))) {
    return nullptr;
  } else {
    return xa_gtyp_all_any_p(al_tail(xs));
  }
}

/// Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
/// carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
[[nodiscard]] AlVal xa_gtyp_chk_defuns(auto names, auto funs, auto ft2, auto st0, auto has_gen, auto msets, auto grtbl, auto wlim, auto w) {
  return xa_gtyp_chk_defuns_idx(
    names,
    funs,
    ft2,
    st0,
    has_gen,
    al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfn-index", st0); }, [&]() { return nullptr; }),
    al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfn-mono", st0); }, [&]() { return nullptr; }),
    al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfntp-index", st0); }, [&]() { return nullptr; }),
    al_if(al_truthy(has_gen), [&]() { return xa_sb_get_val(" ?gfneff-index", st0); }, [&]() { return nullptr; }),
    xa_sb_get_val(" ?ft2-norm", st0),
    msets,
    grtbl,
    wlim,
    w
  );
}

/// Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables.
[[nodiscard]] AlVal xa_gtyp_chk_defuns_idx(auto names, auto funs, auto ft2, auto st0, auto has_gen, auto gidx, auto midx, auto tpidx, auto efidx, auto fnidx, auto msets, auto grtbl, auto wlim, auto w) {
  if (al_is_null(names)) {
    return w;
  } else {
    const auto fn = al_head(names);
    const auto frec = al_get(funs, fn);
    const auto params = al_nth(int64_t{2}, frec);
    const auto body = al_nth(int64_t{3}, frec);
    if (al_is_null(body)) {
      return xa_gtyp_chk_defuns_idx(
        al_tail(names),
        funs,
        ft2,
        st0,
        has_gen,
        gidx,
        midx,
        tpidx,
        efidx,
        fnidx,
        msets,
        grtbl,
        wlim,
        w
      );
    } else {
      const auto mono = al_if(al_is_null(midx), [&]() { return nullptr; }, [&]() { return al_get(midx, fn); });
      const auto fnent = al_if((al_is_null(mono) && (!al_is_null(fnidx))), [&]() { return al_get(fnidx, fn); }, [&]() { return nullptr; });
      const auto ghit = al_if(((!al_is_null(mono)) || al_is_null(gidx)), [&]() { return nullptr; }, [&]() { return al_get(gidx, fn); });
      const auto rawps = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_head(ghit); });
      const auto rawret = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_tail(ghit); });
      const auto fntps = al_if(((!al_is_null(mono)) || al_is_null(tpidx)), [&]() { return nullptr; }, [&]() { return al_get(tpidx, fn); });
      const auto sktmap0 = al_if(al_is_null(fntps), [&]() { return nullptr; }, [&]() { return xa_gtyp_skolem_tmap(fntps, nullptr); });
      const auto sktmap = al_if((al_is_null(mono) && (!al_is_null(efidx)) && al_has(efidx, fn)), [&]() { return xa_gtyp_ret_only_tmap(fn, rawps, st0, sktmap0); }, [&]() { return sktmap0; });
      const auto fhit = al_if(((!al_is_null(mono)) || (!al_is_null(fnent))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(fn, ft2); });
      const auto ptypes0 = [&]() -> AlVal {
        if (!al_is_null(mono)) {
          return al_at_c<1>(mono);
        } else if (!al_is_null(fnent)) {
          return al_at_c<1>(fnent);
        } else if (al_is_null(ghit)) {
          if (al_is_null(fhit)) {
            return nullptr;
          } else {
            return xa_gtyp_norm_list(al_head(fhit), nullptr);
          }
        } else {
          return xa_gtyp_raw_list(rawps, sktmap, st0, nullptr);
        }
      }();
      const auto ptypes = xa_rest_fix_ptypes(fn, st0, ptypes0);
      const auto ret = [&]() -> AlVal {
        if (!al_is_null(mono)) {
          if (al_truthy(al_at_c<2>(mono))) {
            return al_at_c<3>(mono);
          } else {
            const auto fh = xa_sb_get_val(fn, ft2);
            const auto rb = al_if(al_is_null(fh), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fh)); });
            if (al_truthy(has_gen) && al_truthy(xa_typ_stypes_generic_p(rb, st0))) {
              return nullptr;
            } else {
              return rb;
            }
          }
        } else if (!al_is_null(fnent)) {
          return al_at_c<2>(fnent);
        } else if (!al_is_null(rawret)) {
          return xa_gtyp_raw_eval(rawret, sktmap, st0, nullptr);
        } else {
          const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
          if (al_truthy(has_gen) && al_truthy(xa_typ_stypes_generic_p(rbase, st0))) {
            return nullptr;
          } else {
            return rbase;
          }
        }
      }();
      const auto mset = al_get(msets, fn);
      const auto env0 = xa_gtyp_env_bind_params(params, ptypes, al_cons(nullptr, nullptr));
      const auto state = xa_gtyp_make_state(fn, funs, ft2, st0, mset, grtbl, nullptr, sktmap, wlim);
      const auto dyn0 = xa_gtyp_chk_loop(
        xa_gtyp_chk_push_seq(body, env0, ret, nullptr),
        state,
        xa_vlu_with_facts(xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, ret)
      );
      const auto dyn = xa_gtyp_eff_tp_drain(state, dyn0);
      return xa_gtyp_chk_defuns_idx(
        al_tail(names),
        funs,
        ft2,
        st0,
        has_gen,
        gidx,
        midx,
        tpidx,
        efidx,
        fnidx,
        msets,
        grtbl,
        wlim,
        al_if(al_is_null(wlim), [&]() { return w; }, [&]() { return al_tail(dyn); })
      );
    }
  }
}

/// Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
/// and whether any `struct:`/`data:` entries exist.
[[nodiscard]] AlVal xa_gtyp_index_all(auto keys, auto st0, auto gidx, auto tpidx, auto efidx, auto has_ustd, auto has_sd) {
  if (al_is_null(keys)) {
    return al_list(gidx, tpidx, efidx, has_ustd, has_sd);
  } else {
    const auto k = al_head(keys);
    const auto n = al_len(k);
    if ((n >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?gfn:")) {
      return xa_gtyp_index_all(
        al_tail(keys),
        st0,
        al_put(gidx, al_sub(k, int64_t{6}, n), al_get(st0, k)),
        tpidx,
        efidx,
        has_ustd,
        has_sd
      );
    } else if ((n >= int64_t{8}) && al_string_eq_at(k, int64_t{0}, " ?gfntp:")) {
      return xa_gtyp_index_all(
        al_tail(keys),
        st0,
        gidx,
        al_put(tpidx, al_sub(k, int64_t{8}, n), al_get(st0, k)),
        efidx,
        has_ustd,
        has_sd
      );
    } else if ((n >= int64_t{9}) && al_string_eq_at(k, int64_t{0}, " ?gfneff:")) {
      return xa_gtyp_index_all(
        al_tail(keys),
        st0,
        gidx,
        tpidx,
        al_put(efidx, al_sub(k, int64_t{9}, n), al_get(st0, k)),
        has_ustd,
        has_sd
      );
    } else if (al_is_null(has_ustd) &&
      (n >= int64_t{11}) &&
      al_string_eq_at(k, int64_t{0}, " ?user_std:")) {
      return xa_gtyp_index_all(al_tail(keys), st0, gidx, tpidx, efidx, true, has_sd);
    } else if (al_is_null(has_sd) &&
      (((n >= int64_t{7}) && al_string_eq_at(k, int64_t{0}, "struct:")) ||
        ((n >= int64_t{5}) && al_string_eq_at(k, int64_t{0}, "data:")))) {
      return xa_gtyp_index_all(al_tail(keys), st0, gidx, tpidx, efidx, has_ustd, true);
    } else {
      return xa_gtyp_index_all(al_tail(keys), st0, gidx, tpidx, efidx, has_ustd, has_sd);
    }
  }
}

/// Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
/// non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
[[nodiscard]] AlVal xa_gtyp_build_mono(auto ks, auto gidx, auto tpidx, auto efidx, auto alltp, auto st0, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto fn = al_head(ks);
    const auto ghit = al_get(gidx, fn);
    const auto rawps = al_head(ghit);
    const auto rawret = al_tail(ghit);
    if ((al_truthy(tpidx) && al_has(tpidx, fn)) || (al_truthy(efidx) && al_has(efidx, fn))) {
      return xa_gtyp_build_mono(al_tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
    } else if (al_is_null(rawret) && al_truthy(xa_gtyp_all_nil_p(rawps))) {
      return xa_gtyp_build_mono(
        al_tail(ks),
        gidx,
        tpidx,
        efidx,
        alltp,
        st0,
        al_put(acc, fn, std::vector<AlVal>{xa_list_len(rawps), rawps, nullptr, nullptr, nullptr, true})
      );
    } else if ((!al_is_null(alltp)) &&
      (!(al_is_null(al_head(xa_gtyp_fresh_tmap_loop(al_list(rawps, rawret), alltp, nullptr, int64_t{0}, st0)))))) {
      return xa_gtyp_build_mono(al_tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
    } else {
      const auto iptypes = xa_gtyp_raw_list(rawps, nullptr, st0, nullptr);
      const auto hasret = (!al_is_null(rawret));
      const auto iret = al_if(al_truthy(hasret), [&]() { return xa_gtyp_raw_eval(rawret, nullptr, st0, nullptr); }, [&]() { return nullptr; });
      const auto bigret = al_and(
        hasret,
        [&]() -> AlVal {
          return (al_is_pair(iret) &&
            (xa_gtyp_size_n(al_list(iret), nullptr, int64_t{0}, xa_gtyp_size_lim()) > xa_gtyp_size_lim()));
        }
      );
      if (al_truthy(bigret)) {
        return xa_gtyp_build_mono(al_tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
      } else {
        const auto hasc = xa_gtyp_list_has_pair_p(iptypes);
        const auto allnil = xa_gtyp_all_any_p(iptypes);
        return xa_gtyp_build_mono(
          al_tail(ks),
          gidx,
          tpidx,
          efidx,
          alltp,
          st0,
          al_put(acc, fn, std::vector<AlVal>{xa_list_len(rawps), iptypes, hasret, iret, hasc, allnil})
        );
      }
    }
  }
}

/// Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`.
[[nodiscard]] AlVal xa_gtyp_build_ft2_norm(auto ks, auto ft2, auto gidx, auto has_gen, auto st0, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto fn = al_head(ks);
    if (al_truthy(gidx) && al_has(gidx, fn)) {
      return xa_gtyp_build_ft2_norm(al_tail(ks), ft2, gidx, has_gen, st0, acc);
    } else {
      const auto fhit = al_get(ft2, fn);
      const auto ptypes = xa_gtyp_norm_list(al_head(fhit), nullptr);
      const auto rbase = xa_gtyp_norm_base(al_tail(fhit));
      const auto rt = al_if((al_truthy(has_gen) && al_truthy(xa_typ_stypes_generic_p(rbase, st0))), [&]() { return nullptr; }, [&]() { return rbase; });
      const auto hasc = xa_gtyp_list_has_pair_p(ptypes);
      const auto allnil = xa_gtyp_all_any_p(ptypes);
      return xa_gtyp_build_ft2_norm(
        al_tail(ks),
        ft2,
        gidx,
        has_gen,
        st0,
        al_put(acc, fn, std::vector<AlVal>{xa_list_len(ptypes), ptypes, rt, hasc, allnil})
      );
    }
  }
}

/// Pre-indexes raw signatures once for this checker invocation, including cross-module signatures.
[[nodiscard]] AlVal xa_gtyp_index_raws(auto keys, auto st0, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto n = al_len(k);
    const auto a1 = al_if(((n >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?gfn:")), [&]() { return xa_sb_put(al_sub(k, int64_t{6}, n), al_get(st0, k), acc); }, [&]() { return acc; });
    return xa_gtyp_index_raws(al_tail(keys), st0, a1);
  }
}

/// Runs postorder return inference and bottom-flag discovery before checking each definition.
/// The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
/// also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
[[nodiscard]] AlVal xa_gtyp_check_mod_lim(auto names, auto funs, auto tops, auto ft2, auto st0, auto msets, auto wlim) {
  const auto has_gen = xa_sb_has_p(" ?has_gen", st0);
  const auto st1 = al_if(al_is_null(st0), [&]() { return AlMap{}; }, [&]() { return st0; });
  const auto keys = al_map_keys(st1);
  const auto ix = xa_gtyp_index_all(keys, st1, AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr);
  const auto gidx0 = al_nth(int64_t{0}, ix);
  const auto tpidx0 = al_nth(int64_t{1}, ix);
  const auto efidx0 = al_nth(int64_t{2}, ix);
  const auto has_ustd = al_nth(int64_t{3}, ix);
  const auto has_sd = al_nth(int64_t{4}, ix);
  const auto gidx = al_if((al_truthy(has_gen) && (al_len(gidx0) > int64_t{0})), [&]() { return gidx0; }, [&]() { return nullptr; });
  const auto tpidx = al_if((al_truthy(has_gen) && (al_len(tpidx0) > int64_t{0})), [&]() { return tpidx0; }, [&]() { return nullptr; });
  const auto efidx = al_if((al_truthy(has_gen) && (al_len(efidx0) > int64_t{0})), [&]() { return efidx0; }, [&]() { return nullptr; });
  const auto alltp = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?all_tparams", st1); });
  const auto midx = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return xa_gtyp_build_mono(al_map_keys(gidx), gidx, tpidx, efidx, alltp, st1, AlMap{}); });
  const auto fnidx = al_if(al_is_null(ft2), [&]() { return nullptr; }, [&]() { return xa_gtyp_build_ft2_norm(al_map_keys(ft2), ft2, gidx, has_gen, st1, AlMap{}); });
  const auto st0a = al_put(al_put(al_put(al_put(al_put(al_put(al_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd);
  const auto st0b = xa_gtyp_with_nt_noms(
    keys,
    [&]() -> AlVal {
      if (al_truthy(has_gen)) {
        return xa_gtyp_with_fn_noms(
          keys,
          xa_gtyp_with_pid_noms(
            keys,
            xa_gtyp_with_claim_noms(
              keys,
              xa_gtyp_with_tvar_noms(keys, al_put(st0a, " ?gtyp-msets", msets))
            )
          )
        );
      } else {
        return st0a;
      }
    }()
  );
  const auto evtbl = al_if(al_truthy(has_gen), [&]() { return xa_gtyp_effvar_tbl(keys, st0b); }, [&]() { return nullptr; });
  const auto st0_2 = al_if(al_is_null(evtbl), [&]() { return st0b; }, [&]() { return al_put(st0b, " ?effcov", evtbl); });
  const auto eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, nullptr);
  const auto c1 = al_if(al_truthy(has_gen), [&]() { return xa_gtyp_flag_cands(names, funs, st0_2, nullptr, true, nullptr); }, [&]() { return nullptr; });
  const auto f1 = [&]() -> AlVal {
    if (al_is_null(c1)) {
      return al_cons(nullptr, int64_t{1});
    } else {
      return xa_gtyp_flags_fix(
        c1,
        funs,
        ft2,
        st0_2,
        msets,
        xa_gtyp_flags_seed(c1, nullptr),
        int64_t{0},
        wlim,
        int64_t{1}
      );
    }
  }();
  const auto r3 = al_if(al_is_null(eligible), [&]() { return f1; }, [&]() { return xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1); });
  const auto gr3 = al_head(r3);
  const auto w3 = xa_gtyp_chk_defuns(names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, al_tail(r3));
  if (al_is_null(tops)) {
    return true;
  } else {
    const auto tmset = xa_typ_scan_mset_loop(tops, nullptr);
    const auto tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, nullptr, nullptr, wlim);
    const auto tdyn = xa_gtyp_chk_loop(
      xa_gtyp_chk_push_seq(tops, al_cons(nullptr, nullptr), nullptr, nullptr),
      tstate,
      xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3))
    );
    [[maybe_unused]] const auto _dr = xa_gtyp_eff_tp_drain(tstate, tdyn);
    return true;
  }
}

/// Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
/// re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
/// charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
/// read entry).
[[nodiscard]] AlVal xa_gtyp_infer_mod(auto names, auto eligible, auto funs, auto ft2, auto st0, auto has_gen, auto msets, auto wlim, auto f1) {
  const auto nset = xa_gtyp_name_set(names, {});
  const AlMap nsym = xa_gtyp_name_sym_set(names, nset, {}); // !unique
  const auto nn = al_len(names);
  const auto cg = xa_gtyp_call_graph(names, nset, nsym, funs, {}, {});
  const auto deps = al_head(cg);
  const auto selfs = al_tail(cg);
  const auto full = ((!al_is_null(wlim)) || (!(al_len(nset) == nn)));
  const auto active = al_if(al_eq(al_len(eligible), nn), [&]() { return nullptr; }, [&]() { return xa_gtyp_name_set_exact(eligible, {}); });
  const auto inames = xa_gtyp_topo_loop(names, nullptr, deps, {}, active, nullptr);
  const auto r1 = xa_gtyp_infer_round(
    inames,
    funs,
    ft2,
    st0,
    has_gen,
    msets,
    selfs,
    al_head(f1),
    wlim,
    al_tail(f1),
    nullptr,
    true,
    deps,
    int64_t{0},
    AlMap{},
    AlMap{}
  );
  const auto gr1 = al_nth(int64_t{0}, r1);
  const auto ch1 = al_nth(int64_t{2}, r1);
  const auto r2 = [&]() -> AlVal {
    if (al_is_null(gr1) || (al_is_null(wlim) && al_is_null(ch1))) {
      return al_cons(gr1, al_nth(int64_t{1}, r1));
    } else {
      return xa_gtyp_infer_fix(
        inames,
        funs,
        ft2,
        st0,
        has_gen,
        msets,
        selfs,
        gr1,
        wlim,
        al_nth(int64_t{1}, r1),
        int64_t{4},
        names,
        deps,
        ch1,
        full,
        al_nth(int64_t{3}, r1),
        al_nth(int64_t{4}, r1),
        al_nth(int64_t{5}, r1)
      );
    }
  }();
  const auto gr2 = al_head(r2);
  const auto c2 = al_if((al_truthy(has_gen) && al_truthy(gr2)), [&]() { return xa_gtyp_flag_cands(eligible, funs, st0, gr2, nullptr, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(c2)) {
    return r2;
  } else {
    const auto f2 = xa_gtyp_flags_fix(
      c2,
      funs,
      ft2,
      st0,
      msets,
      xa_gtyp_flags_seed(c2, gr2),
      int64_t{0},
      wlim,
      al_tail(r2)
    );
    const auto r3a = xa_gtyp_infer_round(
      inames,
      funs,
      ft2,
      st0,
      has_gen,
      msets,
      selfs,
      al_head(f2),
      wlim,
      al_tail(f2),
      nullptr,
      true,
      deps,
      int64_t{0},
      AlMap{},
      AlMap{}
    );
    if (al_is_null(al_nth(int64_t{2}, r3a))) {
      return al_cons(al_nth(int64_t{0}, r3a), al_nth(int64_t{1}, r3a));
    } else {
      return xa_gtyp_infer_fix(
        inames,
        funs,
        ft2,
        st0,
        has_gen,
        msets,
        selfs,
        al_nth(int64_t{0}, r3a),
        wlim,
        al_nth(int64_t{1}, r3a),
        int64_t{4},
        names,
        deps,
        al_nth(int64_t{2}, r3a),
        full,
        al_nth(int64_t{3}, r3a),
        al_nth(int64_t{4}, r3a),
        al_nth(int64_t{5}, r3a)
      );
    }
  }
}

/// `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error).
[[nodiscard]] AlVal xa_typ_chk_chunk_worker(auto task) {
  return xa_typ_chk_defuns(
    al_at_c<0>(task),
    al_at_c<1>(task),
    al_at_c<2>(task),
    al_at_c<3>(task),
    al_at_c<4>(task)
  );
}

/// Builds chunk task vector for parallel `xa-typ-chk-defuns-par`.
[[nodiscard]] AlVal xa_typ_chk_mk_tasks(auto chunks, auto funs, auto ftypes, auto stypes, auto msets, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_typ_chk_mk_tasks(
      al_tail(chunks),
      funs,
      ftypes,
      stypes,
      msets,
      al_cons(std::vector<AlVal>{al_head(chunks), funs, ftypes, stypes, msets}, acc)
    );
  }
}

/// Verifies every worker chunk in `res-vec` returned non-nil.
[[nodiscard]] AlVal xa_typ_chk_all_ok_p(auto rv, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_is_null(al_at(rv, i))) {
    return nullptr;
  } else {
    return xa_typ_chk_all_ok_p(rv, al_fx_add(i, int64_t{1}), n);
  }
}

/// Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs).
[[nodiscard]] AlVal xa_typ_chk_defuns_par(auto names, auto funs, auto ftypes, auto stypes, auto msets, auto sb) {
  const auto n = xa_list_len(names);
  if (al_is_null(sb) && (n >= int64_t{1024})) {
    const auto nw = int64_t{8};
    const auto chunks = xa_o2_split_names_loop(names, nw, al_fx_div(n, nw), al_mod(n, nw), nullptr);
    const auto tasks = xa_typ_chk_mk_tasks(chunks, funs, ftypes, stypes, msets, nullptr);
    const auto rv = al_pmap(xa_typ_chk_chunk_worker, tasks);
    return xa_typ_chk_all_ok_p(rv, int64_t{0}, al_len(rv));
  } else {
    return xa_typ_chk_defuns(names, funs, ftypes, stypes, msets);
  }
}

/// Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures.
[[nodiscard]] AlVal xa_typ_chk_defuns(auto names, auto funs, auto ftypes, auto stypes, auto msets) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto params = al_nth(int64_t{2}, frec);
    const auto body = al_nth(int64_t{3}, frec);
    if (al_is_null(body)) {
      return xa_typ_chk_defuns(al_tail(names), funs, ftypes, stypes, msets);
    } else {
      const auto fhit = xa_sb_get_val(fn, ftypes);
      const auto ptypes = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return al_head(fhit); });
      const auto ret = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
      const auto mset = al_get(msets, fn);
      const auto env0 = xa_typ_env_bind_params(params, ptypes, nullptr);
      const auto state = al_list(fn, ftypes, stypes, mset, nullptr, funs);
      if (al_truthy(xa_typ_chk_loop(xa_typ_chk_push_seq(body, env0, ret, nullptr), state))) {
        return xa_typ_chk_defuns(al_tail(names), funs, ftypes, stypes, msets);
      } else {
        return nullptr;
      }
    }
  }
}

/// Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
/// `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
/// without `&rest`.
[[nodiscard]] AlVal xa_typ_st_has_only_ho_p(auto st) {
  return (al_is_null(st) ||
    (al_is_map(st) &&
      al_equal(al_len(st), ((al_has(st, " ?has_ho") ? int64_t{1} : int64_t{0}) + ((al_has(st, " ?has_ho_strong") ? int64_t{1} : int64_t{0}) + (al_has(st, " ?rest_none") ? int64_t{1} : int64_t{0}))))));
}

/// Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags).
[[nodiscard]] AlVal xa_typ_table_empty_p(auto tt) {
  return al_or(
    al_is_null(tt),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_head(tt)),
        [&]() -> AlVal {
          return xa_typ_st_has_only_ho_p(al_head(al_tail(tt)));
        }
      );
    }
  );
}

/// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
/// (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
[[nodiscard]] AlVal xa_inline_type_guard_base(auto vsym, auto pt, auto st0) {
  if (al_is_null(pt) || al_equal(pt, int64_t{0}) || al_equal(pt, "bool")) {
    return nullptr;
  } else if (al_truthy(xa_norm_or_desc_p(pt))) {
    return xa_inline_or_guard(al_tail(pt), vsym, st0, nullptr);
  } else if (al_equal(pt, int64_t{1})) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_numberp"), vsym),
      al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), vsym)),
      al_list(al_sym("__xa_b_>="), vsym, int64_t{-1152921504606846976LL}),
      al_list(al_sym("__xa_b_<="), vsym, int64_t{1152921504606846975LL})
    );
  } else if (al_equal(pt, "f64")) {
    return al_list(al_sym("__xa_b_f64p"), vsym);
  } else if (al_equal(pt, "int")) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_numberp"), vsym),
      al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), vsym))
    );
  } else if (al_equal(pt, "num")) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_numberp"), vsym),
      al_list(al_sym("__xa_b_f64p"), vsym)
    );
  } else if (al_equal(pt, "str")) {
    return al_list(al_sym("__xa_b_stringp"), vsym);
  } else if (al_equal(pt, "sym")) {
    return al_list(al_sym("__xa_b_symbolp"), vsym);
  } else if (al_truthy(xa_sym_lit_p(pt))) {
    return xa_sym_guard_ast(vsym, xa_sym_lit_name(pt));
  } else if (al_equal(pt, "pair")) {
    return al_list(al_sym("__xa_b_pairp"), vsym);
  } else if (al_equal(pt, "fn")) {
    return al_list(al_sym("__xa_b_functionp"), vsym);
  } else if (al_equal(pt, "list")) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_null"), vsym),
      al_list(al_sym("__xa_b_pairp"), vsym)
    );
  } else if (al_equal(pt, "vec")) {
    return al_list(al_sym("__xa_b_vecp"), vsym);
  } else if (al_equal(pt, "map")) {
    return al_list(al_sym("__xa_b_mapp"), vsym);
  } else if (al_truthy(xa_typ_rec_code_p(pt))) {
    return xa_rec_guard_ast(vsym, pt, al_sym("inline"), st0);
  } else if (al_equal(pt, "slice")) {
    return al_list(al_sym("__xa_b_slicep"), vsym);
  } else if (al_equal(pt, "strbuf")) {
    return al_list(al_sym("__xa_b_strbufp"), vsym);
  } else if (al_equal(pt, "ext-bytes")) {
    return al_list(al_sym("__xa_b_ext-bytes-p"), vsym);
  } else if (al_equal(pt, "mut-bytes")) {
    return al_list(al_sym("__xa_b_mut-bytes-p"), vsym);
  } else if (al_equal(pt, "pid")) {
    return al_list(al_sym("__xa_b_pidp"), vsym);
  } else if (al_equal(pt, "future")) {
    return al_list(al_sym("__xa_b_futurep"), vsym);
  } else if (al_equal(pt, "i64-vec")) {
    return al_list(al_sym("__xa_b_i64-vecp"), vsym);
  } else if (al_equal(pt, "f64-vec")) {
    return al_list(al_sym("__xa_b_f64-vecp"), vsym);
  } else if (al_equal(pt, "f32-vec")) {
    return al_list(al_sym("__xa_b_f32-vecp"), vsym);
  } else if (al_equal(pt, "i32-vec")) {
    return al_list(al_sym("__xa_b_i32-vecp"), vsym);
  } else if (al_equal(pt, "u8-vec")) {
    return al_list(al_sym("__xa_b_u8-vecp"), vsym);
  } else if (al_equal(pt, "pvec")) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_plain_vec_p"), vsym),
      al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vsym), int64_t{5}),
      al_list(al_sym("__xa_b_symbolp"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{0})),
      al_list(
        al_sym("__xa_b_equal"),
        al_list(al_sym("__xa_b_str"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{0})),
        "__pvec"
      ),
      al_list(
        al_sym("let"),
        al_list(
          al_list(al_sym("__xa_pv_c"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{1})),
          al_list(al_sym("__xa_pv_s"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{2})),
          al_list(al_sym("__xa_pv_r"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{3})),
          al_list(al_sym("__xa_pv_t"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{4}))
        ),
        al_list(
          al_sym("and"),
          al_list(al_sym("__xa_b_numberp"), al_sym("__xa_pv_c")),
          al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), al_sym("__xa_pv_c"))),
          al_list(al_sym("__xa_b_>="), al_sym("__xa_pv_c"), int64_t{0}),
          al_list(al_sym("__xa_b_<="), al_sym("__xa_pv_c"), int64_t{1152921504606846975LL}),
          al_list(al_sym("__xa_b_numberp"), al_sym("__xa_pv_s")),
          al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), al_sym("__xa_pv_s"))),
          al_list(al_sym("__xa_b_>="), al_sym("__xa_pv_s"), int64_t{5}),
          al_list(al_sym("__xa_b_<="), al_sym("__xa_pv_s"), int64_t{60}),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_fxmod"), al_sym("__xa_pv_s"), int64_t{5}),
            int64_t{0}
          ),
          al_list(al_sym("__xa_plain_vec_p"), al_sym("__xa_pv_t")),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), al_sym("__xa_pv_t")),
            int64_t{32}
          ),
          al_list(
            al_sym("or"),
            al_list(al_sym("__xa_b_null"), al_sym("__xa_pv_r")),
            al_list(
              al_sym("and"),
              al_list(al_sym("__xa_plain_vec_p"), al_sym("__xa_pv_r")),
              al_list(
                al_sym("__xa_b_fx="),
                al_list(al_sym("__xa_b_vec-len"), al_sym("__xa_pv_r")),
                int64_t{32}
              )
            )
          )
        )
      )
    );
  } else if (al_truthy(xa_typ_is_vecn_p(pt))) {
    const auto k = xa_typ_vecn_kind(pt);
    const auto n = xa_typ_vecn_len(pt);
    if (al_equal(k, "vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_plain_vec_p"), vsym),
        al_list(al_sym("__xa_b_vec-len"), vsym),
        n
      );
    } else if (al_equal(k, "f64-vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_b_f64-vecp"), vsym),
        al_list(al_sym("__xa_b_f64-vec-len"), vsym),
        n
      );
    } else if (al_equal(k, "i64-vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_b_i64-vecp"), vsym),
        al_list(al_sym("__xa_b_i64-vec-len"), vsym),
        n
      );
    } else if (al_equal(k, "f32-vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_b_f32-vecp"), vsym),
        al_list(al_sym("__xa_b_f32-vec-len"), vsym),
        n
      );
    } else if (al_equal(k, "i32-vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_b_i32-vecp"), vsym),
        al_list(al_sym("__xa_b_i32-vec-len"), vsym),
        n
      );
    } else {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_b_u8-vecp"), vsym),
        al_list(al_sym("__xa_b_u8-vec-len"), vsym),
        n
      );
    }
  } else if (al_truthy(xa_typ_is_tup_p(pt))) {
    const auto n = xa_parse_uint_str(al_sub(pt, int64_t{4}, al_len(pt)), int64_t{0}, int64_t{0});
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_plain_vec_p"), vsym),
      al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vsym), n)
    );
  } else if (al_is_str(pt) && al_truthy(xa_typ_is_struct_p(pt)) && (!al_is_null(st0))) {
    const auto srec = xa_sb_get_val(pt, st0);
    if (al_is_null(srec)) {
      return nullptr;
    } else if (al_is_int(al_head(srec)) && (al_head(srec) >= int64_t{0})) {
      const auto sn = al_sub(pt, int64_t{7}, al_len(pt));
      const auto tsym = al_sym(al_cat("__struct_", sn));
      const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", sn), st0);
      const auto ntp = al_if(al_is_null(tm), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, tm); });
      const auto isf64 = al_and(
        al_equal(ntp, int64_t{0}),
        [&]() -> AlVal {
          return xa_typ_all_f64_fields_p(al_tail(srec));
        }
      );
      const auto isi64 = [&]() -> AlVal {
        if (al_truthy(isf64)) {
          return nullptr;
        } else {
          return al_and(
            al_equal(ntp, int64_t{0}),
            [&]() -> AlVal {
              return xa_typ_all_i64_fields_p(al_tail(srec));
            }
          );
        }
      }();
      if (al_truthy(isf64)) {
        return al_list(
          al_sym("__xa_raw_f64_struct_p"),
          vsym,
          al_head(srec),
          al_list(al_sym("quote"), tsym)
        );
      } else if (al_truthy(isi64)) {
        return al_list(
          al_sym("__xa_raw_i64_struct_p"),
          vsym,
          al_head(srec),
          al_list(al_sym("quote"), tsym)
        );
      } else {
        return al_list(
          al_sym("and"),
          al_list(al_sym("__xa_plain_vec_p"), vsym),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), vsym),
            (al_head(srec) + int64_t{1})
          ),
          al_list(
            al_sym("__xa_b_eq"),
            al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{0}),
            al_list(al_sym("quote"), tsym)
          )
        );
      }
    } else if (al_is_int(al_head(srec)) &&
      al_equal(al_head(srec), int64_t{-1}) &&
      al_is_pair(al_tail(srec))) {
      const auto drec = al_tail(srec);
      const auto base = al_head(drec);
      const auto nvars = xa_list_len(al_nth(int64_t{1}, drec));
      return al_list(
        al_sym("and"),
        al_list(al_sym("__xa_plain_vec_p"), vsym),
        al_list(al_sym("__xa_b_>="), al_list(al_sym("__xa_b_vec-len"), vsym), int64_t{1}),
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xa_adt_t"), al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{0}))),
          al_list(
            al_sym("and"),
            al_list(al_sym("__xa_b_numberp"), al_sym("__xa_adt_t")),
            al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), al_sym("__xa_adt_t"))),
            al_list(al_sym("__xa_b_>="), al_sym("__xa_adt_t"), base),
            al_list(al_sym("__xa_b_<"), al_sym("__xa_adt_t"), (base + nvars))
          )
        )
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
/// (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
[[nodiscard]] AlVal xa_inline_type_guard_core(auto vsym, auto pt, auto st0) {
  if (al_is_str(pt) && al_truthy(xa_typ_is_opt_p(pt))) {
    const auto ig = xa_inline_type_guard_base(vsym, xa_typ_opt_inner(pt), st0);
    if (al_is_null(ig)) {
      return nullptr;
    } else {
      return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), vsym), ig);
    }
  } else if (al_is_pair(pt) && al_eq(al_head(pt), al_sym("opt"))) {
    const auto ig = xa_inline_type_guard_base(vsym, al_tail(pt), st0);
    if (al_is_null(ig)) {
      return nullptr;
    } else {
      return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), vsym), ig);
    }
  } else {
    return xa_inline_type_guard_base(vsym, pt, st0);
  }
}

/// Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
/// is unguardable (an unguardable member makes the whole union unconstrained).
[[nodiscard]] AlVal xa_inline_or_guard(auto ms, auto vsym, auto st0, auto acc) {
  if (al_is_null(ms)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return al_cons(al_sym("or"), al_reverse(acc));
    }
  } else {
    const auto g = xa_inline_type_guard_core(vsym, al_head(ms), st0);
    if (al_is_null(g)) {
      return nullptr;
    } else {
      return xa_inline_or_guard(al_tail(ms), vsym, st0, al_cons(g, acc));
    }
  }
}

/// Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
/// (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
[[nodiscard]] AlVal xa_inline_norm_lam_type(auto rawt, auto st0, auto tpset) {
  return xa_norm_type_in(rawt, st0, true, tpset, true);
}

/// Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained.
[[nodiscard]] AlVal xa_inline_type_guard_stmt(auto vsym, auto rawt, auto msg, auto st0, auto tpset) {
  const auto pt = xa_inline_norm_lam_type(rawt, st0, tpset);
  const auto pred = xa_inline_type_guard_core(vsym, pt, st0);
  if (al_is_null(pred)) {
    return nullptr;
  } else {
    return al_list(al_sym("if"), pred, nullptr, al_list(al_sym("__xa_b_error"), msg));
  }
}

/// Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`.
[[nodiscard]] AlVal xa_wrap_lam_param_guards(auto rawps, auto st0, auto tpset, auto acc) {
  if (al_is_null(rawps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(rawps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      const auto psym = al_head(p);
      const auto rawt = al_nth(int64_t{1}, p);
      const auto g = xa_inline_type_guard_stmt(
        psym,
        rawt,
        al_cat("Type error: lambda parameter ", al_cat(al_str(psym), " failed runtime type check")),
        st0,
        tpset
      );
      return xa_wrap_lam_param_guards(
        al_tail(rawps),
        st0,
        tpset,
        al_if(al_is_null(g), [&]() { return acc; }, [&]() { return al_cons(g, acc); })
      );
    } else {
      return xa_wrap_lam_param_guards(al_tail(rawps), st0, tpset, acc);
    }
  }
}

/// Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types.
[[nodiscard]] AlVal xa_wrap_lam_mv_ret_loop(auto ts, auto idx, auto st0, auto tpset, auto syms, auto guards) {
  if (al_is_null(ts)) {
    return al_cons(al_reverse(syms), al_reverse(guards));
  } else {
    const auto vs = al_sym(al_cat("__xa_lr", al_str(idx)));
    const auto g = xa_inline_type_guard_stmt(
      vs,
      al_head(ts),
      al_cat("Type error: lambda return slot ", al_cat(al_str(idx), " failed runtime type check")),
      st0,
      tpset
    );
    return xa_wrap_lam_mv_ret_loop(
      al_tail(ts),
      (idx + int64_t{1}),
      st0,
      tpset,
      al_cons(vs, syms),
      al_if(al_is_null(g), [&]() { return guards; }, [&]() { return al_cons(g, guards); })
    );
  }
}

/// Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
/// (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
[[nodiscard]] AlVal xa_lam_rt_tail_guard_kind(auto pt) {
  if (al_is_null(pt) || al_equal(pt, int64_t{0}) || al_equal(pt, "bool")) {
    return "any";
  } else if (al_equal(pt, int64_t{1})) {
    return "fix";
  } else if (al_equal(pt, "str")) {
    return "string";
  } else if (al_equal(pt, "sym")) {
    return "symbol";
  } else if (al_equal(pt, "fn")) {
    return "closure";
  } else if (al_is_str(pt) &&
    al_truthy(xa_str_in(
      pt,
      "f64",
      "pair",
      "list",
      "vec",
      "map",
      "slice",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "future",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    ))) {
    return pt;
  } else {
    return nullptr;
  }
}

/// Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
/// via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
[[nodiscard]] AlVal xa_wrap_lam_single_ret_guard(auto body, auto rawt, auto st0, auto tpset) {
  const auto pt = xa_inline_norm_lam_type(rawt, st0, tpset);
  const auto tgk = xa_lam_rt_tail_guard_kind(pt);
  if (!al_is_null(tgk)) {
    return al_cons(tgk, body);
  } else {
    const auto pred = xa_inline_type_guard_core(al_sym("__xa_lr"), pt, st0);
    if (al_is_null(pred)) {
      return al_cons("any", body);
    } else {
      return al_cons(nullptr, al_list(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xa_lr"), xa_mac_mk_progn(body))),
          al_list(
            al_sym("if"),
            pred,
            al_sym("__xa_lr"),
            al_list(al_sym("__xa_b_error"), "Runtime type error\n")
          )
        )
      ));
    }
  }
}

/// Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
/// 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
/// guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
[[nodiscard]] AlVal xa_wrap_lam_ret_guard(auto body, auto hasret, auto rawret, auto st0, auto tpset) {
  if (al_is_null(hasret) || al_is_null(body)) {
    return al_cons(nullptr, body);
  } else if (al_is_pair(rawret) &&
    al_is_sym(al_head(rawret)) &&
    al_equal(al_string_downcase(al_str(al_head(rawret))), "values") &&
    al_is_pair(al_tail(rawret))) {
    const auto slots = al_tail(rawret);
    if (al_is_null(al_tail(slots))) {
      return xa_wrap_lam_single_ret_guard(body, al_head(slots), st0, tpset);
    } else {
      const auto mvr = xa_wrap_lam_mv_ret_loop(slots, int64_t{0}, st0, tpset, nullptr, nullptr);
      const auto syms = al_head(mvr);
      const auto guards = al_tail(mvr);
      if (al_is_null(guards)) {
        return al_cons(nullptr, body);
      } else {
        return al_cons(nullptr, al_list(al_cons(al_sym("mv-let"), al_cons(syms, al_cons(xa_mac_mk_progn(body), xa_append_fast(guards, al_list(al_cons(al_sym("values"), syms))))))));
      }
    }
  } else {
    return xa_wrap_lam_single_ret_guard(body, rawret, st0, tpset);
  }
}

/// Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations.
[[nodiscard]] AlVal xa_strip_la_list(auto xs, auto kstk, auto st0, auto tpset) {
  if (al_is_null(xs)) {
    return xa_strip_la_cont(nullptr, kstk, st0, tpset);
  } else {
    return xa_strip_la_eval(
      al_head(xs),
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs)), kstk),
      st0,
      tpset
    );
  }
}

/// Explicit-stack `case` clause walker helper for `xa-strip-la-eval`.
[[nodiscard]] AlVal xa_strip_la_clauses(auto cls, auto kstk, auto st0, auto tpset) {
  if (al_is_null(cls)) {
    return xa_strip_la_cont(nullptr, kstk, st0, tpset);
  } else {
    const auto cl0 = al_head(cls);
    return xa_strip_la_list(
      al_tail(cl0),
      al_cons(al_list(int64_t{4}, nullptr, al_tail(cls), al_head(cl0)), kstk),
      st0,
      tpset
    );
  }
}

/// Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
/// injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
/// rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
/// in-place ownership of the parameter an `ensures` reads after the body.
[[nodiscard]] AlVal xa_strip_la_eval(auto expr, auto kstk, auto st0, auto tpset) {
  if (al_is_null(al_is_pair(expr))) {
    return xa_strip_la_cont(expr, kstk, st0, tpset);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_strip_la_list(expr, kstk, st0, tpset);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_strip_la_cont(expr, kstk, st0, tpset);
      } else if (al_equal(hn, "__xa_uniq")) {
        if (al_is_null(al_is_pair(al_tail(args)))) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else if (al_is_null(al_head(args)) || al_truthy(xa_cc_borrow_read_p(al_nth(int64_t{1}, args)))) {
          return xa_strip_la_eval(al_nth(int64_t{1}, args), kstk, st0, tpset);
        } else {
          return xa_strip_la_eval(
            al_nth(int64_t{1}, args),
            al_cons(al_list(int64_t{5}, hd, al_head(args)), kstk),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        const auto bnds = al_head(args);
        const auto body = al_tail(args);
        if (al_is_null(bnds)) {
          return xa_strip_la_list(
            body,
            al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk),
            st0,
            tpset
          );
        } else {
          const auto b0 = al_head(bnds);
          return xa_strip_la_eval(
            al_nth(int64_t{1}, b0),
            al_cons(al_list(int64_t{2}, hd, nullptr, al_tail(bnds), body, al_head(b0)), kstk),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "cond")) {
        if (al_is_null(args)) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else {
          return xa_strip_la_list(
            al_head(args),
            al_cons(al_list(int64_t{3}, nullptr, al_tail(args)), al_cons(al_list(int64_t{1}, al_list(hd)), kstk)),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_null(al_is_pair(args))) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else {
          return xa_strip_la_eval(
            al_head(args),
            al_cons(al_list(int64_t{6}, hd, al_tail(args)), kstk),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "mv-let")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else {
          const auto vnames = xa_pure_param_names(al_head(args), nullptr);
          return xa_strip_la_eval(
            al_nth(int64_t{1}, args),
            al_cons(al_list(int64_t{7}, hd, vnames, al_tail(al_tail(args))), kstk),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_null(al_is_pair(args))) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else {
          const auto lh = xa_parse_lambda_hdr(args);
          const auto rawps = al_nth(int64_t{0}, lh);
          const auto pnames = al_nth(int64_t{1}, lh);
          const auto hasret = al_nth(int64_t{2}, lh);
          const auto rawret = al_nth(int64_t{3}, lh);
          const auto lbody = al_nth(int64_t{4}, lh);
          return xa_strip_la_list(
            lbody,
            al_cons(al_list(int64_t{8}, hd, rawps, pnames, hasret, rawret), kstk),
            st0,
            tpset
          );
        }
      } else if (al_equal(hn, "__xa_setq")) {
        if (al_is_null(al_is_pair(al_tail(args)))) {
          return xa_strip_la_cont(expr, kstk, st0, tpset);
        } else {
          return xa_strip_la_eval(
            al_nth(int64_t{1}, args),
            al_cons(al_list(int64_t{5}, hd, al_head(args)), kstk),
            st0,
            tpset
          );
        }
      } else {
        return xa_strip_la_list(args, al_cons(al_list(int64_t{1}, al_list(hd)), kstk), st0, tpset);
      }
    }
  }
}

/// Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`.
[[nodiscard]] AlVal xa_strip_la_cont(auto val, auto kstk, auto st0, auto tpset) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_strip_la_cont(al_reverse(ndone), rem, st0, tpset);
      } else {
        return xa_strip_la_eval(
          al_head(todo),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem),
          st0,
          tpset
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_strip_la_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem, st0, tpset);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(al_list(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      if (al_is_null(btodo)) {
        return xa_strip_la_list(
          body,
          al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(ndone))), rem),
          st0,
          tpset
        );
      } else {
        const auto bn = al_head(btodo);
        return xa_strip_la_eval(
          al_nth(int64_t{1}, bn),
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, al_head(bn)), rem),
          st0,
          tpset
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_strip_la_cont(al_reverse(ndone), rem, st0, tpset);
      } else {
        return xa_strip_la_list(
          al_head(todo),
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo)), rem),
          st0,
          tpset
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_strip_la_cont(al_reverse(ndone), rem, st0, tpset);
      } else {
        const auto nxt = al_head(todo);
        return xa_strip_la_list(
          al_tail(nxt),
          al_cons(al_list(int64_t{4}, ndone, al_tail(todo), al_head(nxt)), rem),
          st0,
          tpset
        );
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_strip_la_cont(
        al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val),
        rem,
        st0,
        tpset
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_strip_la_clauses(
        al_nth(int64_t{2}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem),
        st0,
        tpset
      );
    } else if (al_equal(kind, int64_t{7})) {
      return xa_strip_la_list(
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem),
        st0,
        tpset
      );
    } else {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto rawps = al_nth(int64_t{2}, fr);
      const auto pnames = al_nth(int64_t{3}, fr);
      const auto hasret = al_nth(int64_t{4}, fr);
      const auto rawret = al_nth(int64_t{5}, fr);
      const auto rg = xa_wrap_lam_ret_guard(val, hasret, rawret, st0, tpset);
      const auto retgk = al_head(rg);
      const auto b1 = al_tail(rg);
      const auto pgs = xa_wrap_lam_param_guards(rawps, st0, tpset, nullptr);
      const auto b2 = al_if(al_is_null(pgs), [&]() { return b1; }, [&]() { return xa_append_fast(pgs, b1); });
      const auto b3 = al_if(al_is_null(retgk), [&]() { return b2; }, [&]() { return al_cons(al_list(al_sym("__xa_lam_ret"), retgk), b2); });
      return xa_strip_la_cont(al_cons(hd, al_cons(pnames, b3)), rem, st0, tpset);
    }
  }
}

/// Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
/// 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
/// suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
/// `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
/// a shape it normalizes, or a malformed list it rejects).
[[nodiscard]] AlVal xa_rw_need_loop(auto kind, auto xs, auto stk, auto mode) {
  if (al_is_null(xs)) {
    if (al_is_null(stk)) {
      return nullptr;
    } else {
      const auto fr = al_head(stk);
      return xa_rw_need_loop(al_head(fr), al_tail(fr), al_tail(stk), mode);
    }
  } else if (al_is_null(al_is_pair(xs))) {
    return true;
  } else {
    const auto x = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_equal(kind, int64_t{1})) {
      return xa_rw_need_step(al_head(al_tail(x)), int64_t{1}, rest, stk, mode);
    } else if (al_equal(kind, int64_t{2})) {
      if (al_is_null(x)) {
        return xa_rw_need_loop(int64_t{2}, rest, stk, mode);
      } else if (al_is_pair(x)) {
        return xa_rw_need_loop(int64_t{0}, x, xa_rw_need_push(int64_t{2}, rest, stk), mode);
      } else {
        return true;
      }
    } else if (al_equal(kind, int64_t{3})) {
      if (al_is_pair(x) && al_is_null(xa_mpat_rich_p(al_head(x)))) {
        return xa_rw_need_loop(int64_t{0}, al_tail(x), xa_rw_need_push(int64_t{3}, rest, stk), mode);
      } else {
        return true;
      }
    } else if (al_equal(kind, int64_t{4})) {
      return xa_rw_need_step(x, int64_t{3}, rest, stk, mode);
    } else {
      return xa_rw_need_step(x, int64_t{0}, rest, stk, mode);
    }
  }
}

/// Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame).
[[nodiscard]] AlVal xa_rw_need_push(auto kind, auto rest, auto stk) {
  if (al_is_null(rest)) {
    return stk;
  } else {
    return al_cons(al_cons(kind, rest), stk);
  }
}

/// Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`.
[[nodiscard]] AlVal xa_rw_need_step(auto x, auto kind, auto rest, auto stk, auto mode) {
  if (al_is_null(al_is_pair(x))) {
    return xa_rw_need_loop(kind, rest, stk, mode);
  } else if (al_equal(mode, int64_t{0})) {
    return xa_strip_la_need_expr(x, kind, rest, stk);
  } else {
    return xa_ta_rw_need_expr(x, kind, rest, stk);
  }
}

/// Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
/// (symbols are interned case-folded, so `case` keys match its name comparisons).
[[nodiscard]] AlVal xa_strip_la_need_expr(auto x, auto kind, auto rest, auto stk) {
  const auto hd = al_head(x);
  const auto args = al_tail(x);
  if (al_is_null(al_is_sym(hd))) {
    return xa_rw_need_loop(int64_t{0}, x, xa_rw_need_push(kind, rest, stk), int64_t{0});
  } else {
    const auto xar_case_k = hd;
    if (al_equal(xar_case_k, al_sym("quote"))) {
      return xa_rw_need_loop(kind, rest, stk, int64_t{0});
    } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*"))) {
      if (al_is_pair(args) && al_truthy(xa_mod_bnds_pair_list_p(al_head(args)))) {
        return xa_rw_need_loop(
          int64_t{1},
          al_head(args),
          xa_rw_need_push(int64_t{0}, al_tail(args), xa_rw_need_push(kind, rest, stk)),
          int64_t{0}
        );
      } else {
        return true;
      }
    } else if (al_equal(xar_case_k, al_sym("cond"))) {
      if (al_is_null(args)) {
        return xa_rw_need_loop(kind, rest, stk, int64_t{0});
      } else {
        return xa_rw_need_loop(int64_t{2}, args, xa_rw_need_push(kind, rest, stk), int64_t{0});
      }
    } else if (al_equal(xar_case_k, al_sym("case"))) {
      if (al_is_pair(args)) {
        return xa_rw_need_loop(int64_t{4}, args, xa_rw_need_push(kind, rest, stk), int64_t{0});
      } else {
        return xa_rw_need_loop(kind, rest, stk, int64_t{0});
      }
    } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        return true;
      } else {
        return xa_rw_need_loop(kind, rest, stk, int64_t{0});
      }
    } else if (al_equal(xar_case_k, al_sym("lambda"))) {
      if (al_is_pair(args)) {
        return true;
      } else {
        return xa_rw_need_loop(kind, rest, stk, int64_t{0});
      }
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "__xa_vec_lit")) {
        return xa_rw_need_loop(kind, rest, stk, int64_t{0});
      } else if (al_equal(hn, "__xa_uniq") || al_equal(hn, "__xa_setq")) {
        if (al_is_pair(al_tail(args))) {
          return true;
        } else {
          return xa_rw_need_loop(kind, rest, stk, int64_t{0});
        }
      } else {
        return xa_rw_need_loop(int64_t{0}, args, xa_rw_need_push(kind, rest, stk), int64_t{0});
      }
    }
  }
}

/// Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
/// a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
[[nodiscard]] AlVal xa_strip_la_defuns(auto names, auto funs, auto st0) {
  if (al_is_null(names)) {
    return funs;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec) ||
      al_is_null(al_nth(int64_t{3}, frec)) ||
      (al_is_null(al_tail(al_tail(al_tail(al_tail(frec))))) &&
        al_is_null(xa_rw_need_loop(int64_t{0}, al_nth(int64_t{3}, frec), nullptr, int64_t{0})))) {
      return xa_strip_la_defuns(al_tail(names), funs, st0);
    } else {
      const auto fntps = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfntp:", fn), st0); });
      const auto tpset = al_if(al_is_null(fntps), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fntps, nullptr); });
      const auto nbody = xa_strip_la_list(al_nth(int64_t{3}, frec), nullptr, st0, tpset);
      const auto nrec = al_list(
        al_nth(int64_t{0}, frec),
        al_nth(int64_t{1}, frec),
        al_nth(int64_t{2}, frec),
        nbody
      );
      return xa_strip_la_defuns(al_tail(names), xa_sb_put(fn, nrec, funs), st0);
    }
  }
}

/// Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards.
[[nodiscard]] AlVal xa_strip_let_ann_mod(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(st) || al_is_null(xa_sb_get_val(" ?has_let_ann", st))) {
    return mod;
  } else {
    const auto names = al_if(al_truthy(xa_sb_has_p(" ?let_ann_fns", st)), [&]() { return xa_sb_get_val(" ?let_ann_fns", st); }, [&]() { return xa_cmod_xcmfunord(mod); });
    const auto nfuns = xa_strip_la_defuns(names, xa_cmod_xcmfuns(mod), st);
    const auto ntops = [&]() -> AlVal {
      const auto ts = xa_cmod_xcmtops(mod);
      if (al_is_null(ts) || al_is_null(xa_rw_need_loop(int64_t{0}, ts, nullptr, int64_t{0}))) {
        return ts;
      } else {
        return xa_strip_la_list(ts, nullptr, st, nullptr);
      }
    }();
    const auto v = al_tail(al_tail(al_tail(mod)));
    const auto mod1 = xa_cmod_with_v(mod, al_put(al_put(v, int64_t{0}, nfuns), int64_t{4}, ntops));
    const auto nst = xa_sb_put(
      " ?has_let_ann",
      nullptr,
      al_if(al_truthy(xa_sb_has_p(" ?let_ann_fns", st)), [&]() { return al_del(st, " ?let_ann_fns"); }, [&]() { return st; })
    );
    return xa_cmod_set_typtbl(mod1, al_list(al_head(tt), nst));
  }
}

/// Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
/// bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
[[nodiscard]] AlVal xa_strict_check_raw_type_loop(auto stk, auto st0, auto ctx, auto what) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(t0)) {
      return xa_strict_check_raw_type_loop(rem, st0, ctx, what);
    } else if (al_truthy(xa_bor_type_p(t0))) {
      return xa_strict_check_raw_type_loop(al_cons(xa_bor_erase(t0), rem), st0, ctx, what);
    } else if (!al_is_null(xa_eff_token_name(t0))) {
      return xa_strict_check_raw_type_loop(rem, st0, ctx, what);
    } else if (al_is_sym(t0)) {
      const auto raws = al_string_downcase(al_str(t0));
      const auto low = al_if(al_truthy(xa_type_is_unique_p(t0)), [&]() { return xa_type_unique_base(t0); }, [&]() { return raws; });
      if (al_equal(low, "any") || al_equal(low, "t")) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(ctx, al_cat(": explicit '", al_cat(low, al_cat("' is forbidden in ", what)))))));
      } else if (al_equal(low, "pid")) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(ctx, al_cat(": bare pid requires a message type argument (pid M) in ", what)))));
      } else if (al_truthy(xa_str_in(
        low,
        "vec",
        "vector",
        "list",
        "map",
        "pair",
        "pvec",
        "fn",
        "function",
        "future",
        "tuple"
      ))) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(ctx, al_cat(": unparameterized container '", al_cat(low, al_cat("' is forbidden in ", what)))))));
      } else if (al_truthy([&]() -> AlVal {
        const auto tm = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", low), st0); });
        return ((!al_is_null(tm)) && (al_nth(int64_t{0}, tm) > int64_t{0}));
      }())) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(ctx, al_cat(": unparameterized generic type '", al_cat(low, al_cat("' is forbidden in ", what)))))));
      } else {
        return xa_strict_check_raw_type_loop(rem, st0, ctx, what);
      }
    } else if (al_is_pair(t0) && al_is_sym(al_head(t0))) {
      const auto hs = al_string_downcase(al_str(al_head(t0)));
      if (al_equal(hs, "quote")) {
        return xa_strict_check_raw_type_loop(rem, st0, ctx, what);
      } else if (al_equal(hs, "fn")) {
        const auto args = al_tail(t0);
        const auto fps = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
        const auto fret = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
        const auto s1 = al_if(al_truthy(xa_proper_list_p(fps)), [&]() { return xa_rev_prepend(fps, rem); }, [&]() { return rem; });
        return xa_strict_check_raw_type_loop(al_cons(fret, s1), st0, ctx, what);
      } else {
        return xa_strict_check_raw_type_loop(
          al_if(al_truthy(xa_proper_list_p(al_tail(t0))), [&]() { return xa_rev_prepend(al_tail(t0), rem); }, [&]() { return al_cons(al_tail(t0), rem); }),
          st0,
          ctx,
          what
        );
      }
    } else if (al_is_pair(t0)) {
      return xa_strict_check_raw_type_loop(
        al_cons(al_head(t0), al_cons(al_tail(t0), rem)),
        st0,
        ctx,
        what
      );
    } else {
      return xa_strict_check_raw_type_loop(rem, st0, ctx, what);
    }
  }
}

/// Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
/// rejecting compiler-synthesized `__xa_*` bindings.
[[nodiscard]] AlVal xa_strict_push_let_bnds(auto bnds, auto rem) {
  if (al_is_null(al_is_pair(bnds))) {
    return rem;
  } else {
    const auto b = al_head(bnds);
    return xa_strict_push_let_bnds(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_nth(int64_t{1}, b), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack.
[[nodiscard]] AlVal xa_strict_push_case_cls(auto cls, auto rem) {
  if (al_is_null(al_is_pair(cls))) {
    return rem;
  } else {
    const auto cl = al_head(cls);
    return xa_strict_push_case_cls(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_rev_prepend(al_tail(cl), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack.
[[nodiscard]] AlVal xa_strict_push_cond_cls(auto cls, auto rem) {
  if (al_is_null(al_is_pair(cls))) {
    return rem;
  } else {
    const auto cl = al_head(cls);
    return xa_strict_push_cond_cls(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_rev_prepend(cl, rem); }, [&]() { return rem; })
    );
  }
}

/// Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_body_loop(auto stk, auto st0, auto fn) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_strict_check_body_loop(rem, st0, fn);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_null(al_is_sym(hd))) {
        return xa_strict_check_body_loop(xa_rev_prepend(e, rem), st0, fn);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_strict_check_body_loop(rem, st0, fn);
        } else if (al_equal(hn, "__xa_uniq") &&
          al_is_pair(al_tail(args)) &&
          al_is_pair(al_tail(al_tail(args))) &&
          al_is_pair(al_nth(int64_t{2}, args)) &&
          al_equal(al_head(al_nth(int64_t{2}, args)), al_sym("quote")) &&
          al_is_pair(al_tail(al_nth(int64_t{2}, args)))) {
          [[maybe_unused]] const auto _ok = xa_strict_check_raw_type_loop(
            al_list(al_nth(int64_t{1}, al_nth(int64_t{2}, args))),
            st0,
            fn,
            "let binding"
          );
          return xa_strict_check_body_loop(al_cons(al_nth(int64_t{1}, args), rem), st0, fn);
        } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
          const auto lh = xa_parse_lambda_hdr(args);
          [[maybe_unused]] const auto _pk = xa_strict_check_typed_binders(al_nth(int64_t{0}, lh), st0, fn, "lambda parameter");
          [[maybe_unused]] const auto _rk = [&]() -> AlVal {
            if (al_truthy(al_nth(int64_t{2}, lh))) {
              return xa_strict_check_raw_type_loop(
                al_list(al_nth(int64_t{3}, lh)),
                st0,
                fn,
                "lambda return type"
              );
            } else {
              return true;
            }
          }();
          return xa_strict_check_body_loop(xa_rev_prepend(al_nth(int64_t{4}, lh), rem), st0, fn);
        } else if (al_equal(hn, "mv-let") && al_is_pair(args) && al_is_pair(al_tail(args))) {
          [[maybe_unused]] const auto _bk = xa_strict_check_typed_binders(al_head(args), st0, fn, "bind variable");
          return xa_strict_check_body_loop(
            al_cons(al_nth(int64_t{1}, args), xa_rev_prepend(al_tail(al_tail(args)), rem)),
            st0,
            fn
          );
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*")) && al_is_pair(args)) {
          return xa_strict_check_body_loop(
            xa_rev_prepend(al_tail(args), xa_strict_push_let_bnds(al_head(args), rem)),
            st0,
            fn
          );
        } else if (al_equal(hn, "case") && al_is_pair(args)) {
          return xa_strict_check_body_loop(
            al_cons(al_head(args), xa_strict_push_case_cls(al_tail(args), rem)),
            st0,
            fn
          );
        } else if (al_equal(hn, "cond")) {
          return xa_strict_check_body_loop(xa_strict_push_cond_cls(args, rem), st0, fn);
        } else {
          return xa_strict_check_body_loop(xa_rev_prepend(args, rem), st0, fn);
        }
      }
    }
  }
}

/// Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
/// reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
[[nodiscard]] AlVal xa_strict_check_typed_binders(auto bs, auto st0, auto fn, auto what) {
  if (al_is_null(al_is_pair(bs))) {
    return true;
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && (!(al_eq(al_head(b), al_sym("__xa_re"))))) {
      [[maybe_unused]] const auto _ok = xa_strict_check_raw_type_loop(
        al_list(al_nth(int64_t{1}, b)),
        st0,
        fn,
        al_cat(what, al_cat(" ", al_str(al_head(b))))
      );
      return xa_strict_check_typed_binders(al_tail(bs), st0, fn, what);
    } else {
      return xa_strict_check_typed_binders(al_tail(bs), st0, fn, what);
    }
  }
}

/// Checks all parameter annotations of user function `fn` under `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_fn_params(auto fn, auto params, auto rawps, auto st0) {
  if (al_is_null(params)) {
    return true;
  } else {
    const auto p = al_head(params);
    const auto rt = al_if(al_is_pair(rawps), [&]() { return al_head(rawps); }, [&]() { return nullptr; });
    if (al_truthy(xa_rest_marker_p(p))) {
      return xa_strict_check_fn_params(
        fn,
        al_tail(params),
        al_if(al_is_pair(rawps), [&]() { return al_tail(rawps); }, [&]() { return nullptr; }),
        st0
      );
    } else if (al_is_null(rt)) {
      throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(fn, al_cat(": missing type annotation for parameter ", al_str(p))))));
    } else {
      [[maybe_unused]] const auto _ok = xa_strict_check_raw_type_loop(al_list(rt), st0, fn, al_cat("parameter ", al_str(p)));
      return xa_strict_check_fn_params(
        fn,
        al_tail(params),
        al_if(al_is_pair(rawps), [&]() { return al_tail(rawps); }, [&]() { return nullptr; }),
        st0
      );
    }
  }
}

/// Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_fields(auto fts, auto st0, auto ctx) {
  if (al_is_null(fts)) {
    return true;
  } else if (al_is_null(al_head(fts)) || al_equal(al_head(fts), int64_t{0})) {
    throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(ctx, ": missing field type annotation"))));
  } else {
    [[maybe_unused]] const auto _ok = xa_strict_check_raw_type_loop(al_list(al_head(fts)), st0, ctx, "field");
    return xa_strict_check_fields(al_tail(fts), st0, ctx);
  }
}

/// Checks every variant of a user `data` declaration under `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_data_vars(auto vars, auto st0, auto ctx) {
  if (al_is_null(vars)) {
    return true;
  } else {
    const auto v = al_head(vars);
    [[maybe_unused]] const auto _ok = al_if(al_is_pair(v), [&]() { return xa_strict_check_fields(al_tail(v), st0, ctx); }, [&]() { return true; });
    return xa_strict_check_data_vars(al_tail(vars), st0, ctx);
  }
}

/// Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
/// compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
[[nodiscard]] AlVal xa_strict_check_user_types(auto names, auto st0) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto nm = al_head(names);
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), st0);
    if (al_is_null(tm) || al_truthy(xa_trdyn_name_p(nm))) {
      return xa_strict_check_user_types(al_tail(names), st0);
    } else {
      [[maybe_unused]] const auto _ok = al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_strict_check_data_vars(al_nth(int64_t{2}, tm), st0, al_cat("data ", nm)); }, [&]() { return xa_strict_check_fields(al_nth(int64_t{2}, tm), st0, al_cat("struct ", nm)); });
      return xa_strict_check_user_types(al_tail(names), st0);
    }
  }
}

/// Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_user_taliases(auto aliases, auto st0) {
  if (al_is_null(aliases)) {
    return true;
  } else {
    const auto al = al_head(aliases);
    [[maybe_unused]] const auto _ok = xa_strict_check_raw_type_loop(
      al_list(al_tail(al)),
      st0,
      al_cat("type ", al_head(al)),
      "alias target"
    );
    return xa_strict_check_user_taliases(al_tail(aliases), st0);
  }
}

/// Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`.
[[nodiscard]] AlVal xa_strict_check_defuns(auto names, auto funs, auto st0) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto skip = (al_is_null(frec) ||
      al_is_null(al_nth(int64_t{3}, frec)) ||
      ((al_len(fn) >= int64_t{5}) && al_equal(al_sub(fn, int64_t{0}, int64_t{5}), "__xa_")) ||
      (!(al_is_null(xa_sb_get_val(al_cat(" ?std_fn:", fn), st0)))) ||
      (!(al_is_null(xa_sb_get_val(al_cat(" ?genfn:", fn), st0)))));
    if (al_truthy(skip)) {
      return xa_strict_check_defuns(al_tail(names), funs, st0);
    } else {
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      const auto ghit = xa_sb_get_val(al_cat(" ?gfn:", fn), st0);
      const auto rawps = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_head(ghit); });
      const auto rawret = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_tail(ghit); });
      [[maybe_unused]] const auto _pk = xa_strict_check_fn_params(fn, params, rawps, st0);
      [[maybe_unused]] const auto _rk = [&]() -> AlVal {
        if (al_is_null(rawret)) {
          throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(fn, ": missing return type annotation"))));
        } else {
          return xa_strict_check_raw_type_loop(al_list(rawret), st0, fn, "return type");
        }
      }();
      [[maybe_unused]] const auto _bk = xa_strict_check_body_loop(body, st0, fn);
      return xa_strict_check_defuns(al_tail(names), funs, st0);
    }
  }
}

/// Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
/// `any` and bare unparameterized container types across user declarations and bodies.
[[nodiscard]] AlVal xa_strict_check_mod(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto st0 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  [[maybe_unused]] const auto _ut = xa_strict_check_user_types(
    al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?user_types", st0); }),
    st0
  );
  [[maybe_unused]] const auto _ua = xa_strict_check_user_taliases(
    al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?user_taliases", st0); }),
    st0
  );
  [[maybe_unused]] const auto _ud = xa_strict_check_defuns(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), st0);
  const auto tops = xa_cmod_xcmtops(mod);
  if (al_is_null(tops)) {
    return true;
  } else {
    return xa_strict_check_body_loop(tops, st0, "<top-level>");
  }
}

/// Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
/// closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
[[nodiscard]] AlVal xa_infer_types_mod_chk_subset(auto mod, auto chk_names) {
  [[maybe_unused]] const auto _cf = xa_check_strict_notc_conflict(mod);
  const auto strict_p = xa_cmod_strict_types_p(mod);
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto hasexp = al_or(strict_p, [&]() -> AlVal { return (!al_truthy(xa_typ_table_empty_p(tt0))); });
  const auto st0pre = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto untyped_ho = al_and(
    al_is_null(hasexp),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(st0pre)),
        [&]() -> AlVal {
          return al_and(
            xa_sb_has_p(" ?has_ho_strong", st0pre),
            [&]() -> AlVal {
              return (al_is_null(xa_cmod_sandbox_p(mod)) && al_is_null(xa_sb_has_p(" ?o2_transformed", st0pre)));
            }
          );
        }
      );
    }
  );
  if (al_is_null(hasexp) &&
    al_is_null(untyped_ho) &&
    al_is_null(xa_cmod_o2_p(mod)) &&
    al_is_null(xa_nte_needed_p(st0pre))) {
    return true;
  } else {
    const auto ft0 = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(tt0); });
    const auto st0 = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
    const auto names = xa_cmod_xcmfunord(mod);
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto synced = xa_typ_sync_fix_loop(names, funs, ft0, xa_cmod_xcmfixparams(mod));
    const auto ft0s = al_head(synced);
    const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod)))));
    [[maybe_unused]] const auto _sck = [&]() -> AlVal {
      if (al_truthy(strict_p) &&
        al_is_null(notc) &&
        (al_is_null(st0) || al_is_null(xa_sb_has_p(" ?o2_transformed", st0)))) {
        return xa_strict_check_mod(mod);
      } else {
        return true;
      }
    }();
    const auto run_gtyp = al_and(
      al_is_null(notc),
      [&]() -> AlVal {
        return al_or(
          untyped_ho,
          [&]() -> AlVal {
            return al_and(
              hasexp,
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    strict_p,
                    [&]() -> AlVal {
                      return al_or(
                        xa_sb_has_p(" ?has_gen", st0),
                        [&]() -> AlVal {
                          return al_or(
                            xa_sb_has_p(" ?has_ho", st0),
                            [&]() -> AlVal {
                              return al_or(
                                xa_sb_has_p(" ?has_ho_strong", st0),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_nte_needed_p(st0),
                                    [&]() -> AlVal {
                                      return al_is_null(xa_sb_has_p(" ?nt_erased", st0));
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return (al_is_null(st0) || al_is_null(xa_sb_has_p(" ?o2_transformed", st0)));
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto ut0 = xa_cmod_utbl(mod);
    const auto msets = [&]() -> AlVal {
      if (al_truthy(notc)) {
        return AlMap{};
      } else if ((!al_is_null(ut0)) && al_truthy(xa_sb_has_p(" ?saw_setq_scan", ut0))) {
        const auto sfns = xa_sb_get_val(" ?setq_fns", ut0);
        if (al_is_null(sfns)) {
          return AlMap{};
        } else {
          return xa_typ_build_msets(sfns, funs, AlMap{});
        }
      } else {
        return xa_typ_build_msets(names, funs, AlMap{});
      }
    }();
    const auto ft1 = al_if(al_truthy(notc), [&]() { return ft0s; }, [&]() { return xa_typ_infer_round(names, funs, ft0s, st0, msets); });
    const auto ft2 = al_if((al_truthy(notc) || al_eq(ft1, ft0s)), [&]() { return ft1; }, [&]() { return xa_typ_infer_round(names, funs, ft1, st0, msets); });
    const auto ftc0 = [&]() -> AlVal {
      if (al_truthy(notc) || al_eq(ft0s, ft0)) {
        return ft2;
      } else {
        const auto fc1 = xa_typ_infer_round(names, funs, ft0, st0, msets);
        if (al_eq(fc1, ft0)) {
          return fc1;
        } else {
          return xa_typ_infer_round(names, funs, fc1, st0, msets);
        }
      }
    }();
    const auto ftc = al_if(al_truthy(notc), [&]() { return ft2; }, [&]() { return xa_xif_merge_extft(ftc0, st0); });
    const auto stg0 = [&]() -> AlVal {
      if (al_truthy(run_gtyp)) {
        const auto s1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod), st0);
        if (al_truthy(strict_p)) {
          return xa_sb_put(" ?strict_tc", true, s1);
        } else {
          return s1;
        }
      } else {
        return st0;
      }
    }();
    if (al_truthy(hasexp) && al_is_null(notc)) {
      if (al_truthy(xa_typ_chk_defuns_par(chk_names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod)))) {
        if (al_truthy(run_gtyp)) {
          return xa_gtyp_check_mod_lim_sub(
            names,
            chk_names,
            funs,
            nullptr,
            ftc,
            stg0,
            msets,
            xa_gtyp_work_lim(mod)
          );
        } else {
          return true;
        }
      } else {
        return nullptr;
      }
    } else if (al_truthy(run_gtyp)) {
      return xa_gtyp_check_mod_lim_sub(
        names,
        chk_names,
        funs,
        nullptr,
        ftc,
        stg0,
        msets,
        xa_gtyp_work_lim(mod)
      );
    } else {
      return true;
    }
  }
}

/// Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
/// enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
[[nodiscard]] AlVal xa_infer_types_mod_opts(auto mod, auto do_chk, auto do_f64abi) {
  return al_head(xa_infer_types_mod_core(mod, do_chk, do_f64abi, nullptr));
}

/// Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
/// check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
/// check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
/// (`wlim`) always checks inline.
[[nodiscard]] AlVal xa_typ_gtyp_run_or_defer(auto defer, auto names, auto funs, auto tops, auto ft2, auto st0, auto msets, auto wlim) {
  if (al_truthy(defer) && al_is_null(wlim)) {
    return al_cons(true, al_list(al_sym("gtyp"), names, funs, tops, ft2, st0, msets, wlim));
  } else {
    return al_cons(xa_gtyp_check_mod_lim(names, funs, tops, ft2, st0, msets, wlim), nullptr);
  }
}

/// `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
/// a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
/// check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
[[nodiscard]] AlVal xa_infer_types_mod_core(auto mod, auto do_chk, auto do_f64abi, auto defer) {
  [[maybe_unused]] const auto _cf = xa_check_strict_notc_conflict(mod);
  const auto strict_p = xa_cmod_strict_types_p(mod);
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto hasexp = al_or(strict_p, [&]() -> AlVal { return (!al_truthy(xa_typ_table_empty_p(tt0))); });
  const auto st0pre = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto untyped_ho = al_and(
    al_is_null(hasexp),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(st0pre)),
        [&]() -> AlVal {
          return al_and(
            xa_sb_has_p(" ?has_ho_strong", st0pre),
            [&]() -> AlVal {
              return (al_is_null(xa_cmod_sandbox_p(mod)) && al_is_null(xa_sb_has_p(" ?o2_transformed", st0pre)));
            }
          );
        }
      );
    }
  );
  const auto fixp0 = xa_cmod_xcmfixparams(mod);
  if (al_is_null(hasexp) &&
    al_is_null(untyped_ho) &&
    al_is_null(xa_cmod_o2_p(mod)) &&
    al_is_null(xa_nte_needed_p(st0pre))) {
    if (al_is_null(fixp0)) {
      return al_cons(mod, nullptr);
    } else {
      const auto names = xa_cmod_xcmfunord(mod);
      const auto funs = xa_cmod_xcmfuns(mod);
      const auto synced = xa_typ_sync_fix_loop(names, funs, nullptr, fixp0);
      const auto v = al_tail(al_tail(al_tail(mod)));
      const auto mod1 = xa_cmod_with_v(mod, al_put(v, int64_t{17}, al_tail(synced)));
      return al_cons(xa_cmod_set_typtbl(mod1, al_list(al_head(synced), nullptr)), nullptr);
    }
  } else {
    const auto ft0 = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(tt0); });
    const auto st0 = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
    const auto names = xa_cmod_xcmfunord(mod);
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto synced = xa_typ_sync_fix_loop(names, funs, ft0, fixp0);
    const auto ft0s = al_head(synced);
    const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod)))));
    [[maybe_unused]] const auto _sck = [&]() -> AlVal {
      if (al_truthy(do_chk) &&
        al_truthy(strict_p) &&
        al_is_null(notc) &&
        (al_is_null(st0) || al_is_null(xa_sb_has_p(" ?o2_transformed", st0)))) {
        return xa_strict_check_mod(mod);
      } else {
        return true;
      }
    }();
    const auto run_gtyp = al_and(
      do_chk,
      [&]() -> AlVal {
        return al_and(
          al_is_null(notc),
          [&]() -> AlVal {
            return al_or(
              untyped_ho,
              [&]() -> AlVal {
                return al_and(
                  hasexp,
                  [&]() -> AlVal {
                    return al_and(
                      al_or(
                        strict_p,
                        [&]() -> AlVal {
                          return al_or(
                            xa_sb_has_p(" ?has_gen", st0),
                            [&]() -> AlVal {
                              return al_or(
                                xa_sb_has_p(" ?has_ho", st0),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_sb_has_p(" ?has_ho_strong", st0),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_nte_needed_p(st0),
                                        [&]() -> AlVal {
                                          return al_is_null(xa_sb_has_p(" ?nt_erased", st0));
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      ),
                      [&]() -> AlVal {
                        return (al_is_null(st0) || al_is_null(xa_sb_has_p(" ?o2_transformed", st0)));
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
    const auto ut0 = xa_cmod_utbl(mod);
    const auto msets = [&]() -> AlVal {
      if (al_truthy(notc)) {
        return AlMap{};
      } else if ((!al_is_null(ut0)) && al_truthy(xa_sb_has_p(" ?saw_setq_scan", ut0))) {
        const auto sfns = xa_sb_get_val(" ?setq_fns", ut0);
        if (al_is_null(sfns)) {
          return AlMap{};
        } else {
          return xa_typ_build_msets(sfns, funs, AlMap{});
        }
      } else {
        return xa_typ_build_msets(names, funs, AlMap{});
      }
    }();
    const auto ft1 = al_if(al_truthy(notc), [&]() { return ft0s; }, [&]() { return xa_typ_infer_round(names, funs, ft0s, st0, msets); });
    const auto ft2 = al_if((al_truthy(notc) || al_eq(ft1, ft0s)), [&]() { return ft1; }, [&]() { return xa_typ_infer_round(names, funs, ft1, st0, msets); });
    const auto ftc0 = [&]() -> AlVal {
      if (al_truthy(notc) || al_is_null(do_chk) || al_eq(ft0s, ft0)) {
        return ft2;
      } else {
        const auto fc1 = xa_typ_infer_round(names, funs, ft0, st0, msets);
        if (al_eq(fc1, ft0)) {
          return fc1;
        } else {
          return xa_typ_infer_round(names, funs, fc1, st0, msets);
        }
      }
    }();
    const auto ftc = al_if((al_truthy(notc) || al_is_null(do_chk)), [&]() { return ft2; }, [&]() { return xa_xif_merge_extft(ftc0, st0); });
    const auto stg0 = [&]() -> AlVal {
      if (al_truthy(run_gtyp)) {
        const auto s1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod), st0);
        if (al_truthy(strict_p)) {
          return xa_sb_put(" ?strict_tc", true, s1);
        } else {
          return s1;
        }
      } else {
        return st0;
      }
    }();
    const auto okc = [&]() -> AlVal {
      if (al_truthy(do_chk) && al_truthy(hasexp) && al_is_null(notc)) {
        if (al_truthy(xa_typ_chk_defuns_par(names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod)))) {
          const auto tops = xa_cmod_xcmtops(mod);
          const auto oktop = [&]() -> AlVal {
            if (al_is_null(tops)) {
              return true;
            } else {
              const auto tmset = xa_typ_scan_mset_loop(tops, nullptr);
              return xa_typ_chk_loop(
                xa_typ_chk_push_all0(tops, nullptr, nullptr),
                al_list("<top>", ftc, st0, tmset, nullptr, funs)
              );
            }
          }();
          if (al_truthy(oktop) && al_truthy(run_gtyp)) {
            return xa_typ_gtyp_run_or_defer(
              defer,
              names,
              funs,
              tops,
              ftc,
              stg0,
              msets,
              xa_gtyp_work_lim(mod)
            );
          } else {
            return al_cons(oktop, nullptr);
          }
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_truthy(run_gtyp)) {
        return xa_typ_gtyp_run_or_defer(
          defer,
          names,
          funs,
          xa_cmod_xcmtops(mod),
          ftc,
          stg0,
          msets,
          xa_gtyp_work_lim(mod)
        );
      } else {
        return al_cons(true, nullptr);
      }
    }();
    if (al_truthy(al_head(okc))) {
      const auto v = al_tail(al_tail(al_tail(mod)));
      const auto mod1 = xa_cmod_with_v(mod, al_put(v, int64_t{17}, al_tail(synced)));
      const auto mod2 = al_if((al_truthy(xa_nte_needed_p(st0)) && al_is_null(xa_sb_has_p(" ?nt_erased", st0))), [&]() { return xa_nte_finish(xa_nte_cmod_with(mod1, ft2, st0)); }, [&]() { return xa_cmod_set_typtbl(mod1, al_list(ft2, st0)); });
      const auto mod3 = xa_strip_let_ann_mod(mod2);
      return al_cons(xa_nte_assert_done(al_if((al_truthy(do_f64abi) && al_is_null(notc)), [&]() { return xa_o2_attach_f64abi(mod3); }, [&]() { return mod3; })), al_tail(okc));
    } else {
      return al_cons(mod, nullptr);
    }
  }
}

/// Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
/// checking, and attaching `$f64` ABI.
[[nodiscard]] AlVal xa_infer_types_mod(auto mod) {
  return xa_infer_types_mod_opts(mod, true, true);
}

/// Extern (sibling-module) function types recorded by the linker interface live
/// under " ?extft" in the struct table. They only feed the static type check (so
/// cross-module calls are checked like whole-program builds); they never enter
/// the fn-type table that drives code generation / calling conventions.
/// Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
/// overwriting local defs.
[[nodiscard]] AlVal xa_xif_merge_extft_loop(auto es, auto ft) {
  if (al_is_null(es)) {
    return ft;
  } else {
    const auto e = al_head(es);
    return xa_xif_merge_extft_loop(
      al_tail(es),
      al_if(al_is_null(xa_sb_get(al_head(e), ft)), [&]() { return xa_sb_put(al_head(e), al_tail(e), ft); }, [&]() { return ft; })
    );
  }
}

/// Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
/// codegen `ftypes` clean.
[[nodiscard]] AlVal xa_xif_merge_extft(auto ft, auto st) {
  const auto h = xa_sb_get(" ?extft", st);
  if (al_is_null(h)) {
    return ft;
  } else {
    return xa_xif_merge_extft_loop(al_tail(h), ft);
  }
}

/// Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all).
[[nodiscard]] AlVal xa_gtyp_check_mod_lim_sub(auto names, auto chk_names, auto funs, auto tops, auto ft2, auto st0, auto msets, auto wlim) {
  const auto has_gen = xa_sb_has_p(" ?has_gen", st0);
  const auto st1 = al_if(al_is_null(st0), [&]() { return AlMap{}; }, [&]() { return st0; });
  const auto keys = al_map_keys(st1);
  const auto ix = xa_gtyp_index_all(keys, st1, AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr);
  const auto gidx0 = al_nth(int64_t{0}, ix);
  const auto tpidx0 = al_nth(int64_t{1}, ix);
  const auto efidx0 = al_nth(int64_t{2}, ix);
  const auto has_ustd = al_nth(int64_t{3}, ix);
  const auto has_sd = al_nth(int64_t{4}, ix);
  const auto gidx = al_if((al_truthy(has_gen) && (al_len(gidx0) > int64_t{0})), [&]() { return gidx0; }, [&]() { return nullptr; });
  const auto tpidx = al_if((al_truthy(has_gen) && (al_len(tpidx0) > int64_t{0})), [&]() { return tpidx0; }, [&]() { return nullptr; });
  const auto efidx = al_if((al_truthy(has_gen) && (al_len(efidx0) > int64_t{0})), [&]() { return efidx0; }, [&]() { return nullptr; });
  const auto alltp = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?all_tparams", st1); });
  const auto midx = al_if(al_is_null(gidx), [&]() { return nullptr; }, [&]() { return xa_gtyp_build_mono(al_map_keys(gidx), gidx, tpidx, efidx, alltp, st1, AlMap{}); });
  const auto fnidx = al_if(al_is_null(ft2), [&]() { return nullptr; }, [&]() { return xa_gtyp_build_ft2_norm(al_map_keys(ft2), ft2, gidx, has_gen, st1, AlMap{}); });
  const auto st0a = al_put(al_put(al_put(al_put(al_put(al_put(al_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd);
  const auto st0b = xa_gtyp_with_nt_noms(
    keys,
    [&]() -> AlVal {
      if (al_truthy(has_gen)) {
        return xa_gtyp_with_fn_noms(
          keys,
          xa_gtyp_with_pid_noms(
            keys,
            xa_gtyp_with_claim_noms(
              keys,
              xa_gtyp_with_tvar_noms(keys, al_put(st0a, " ?gtyp-msets", msets))
            )
          )
        );
      } else {
        return st0a;
      }
    }()
  );
  const auto evtbl = al_if(al_truthy(has_gen), [&]() { return xa_gtyp_effvar_tbl(keys, st0b); }, [&]() { return nullptr; });
  const auto st0_2 = al_if(al_is_null(evtbl), [&]() { return st0b; }, [&]() { return al_put(st0b, " ?effcov", evtbl); });
  const auto eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, nullptr);
  const auto c1 = al_if(al_truthy(has_gen), [&]() { return xa_gtyp_flag_cands(names, funs, st0_2, nullptr, true, nullptr); }, [&]() { return nullptr; });
  const auto f1 = [&]() -> AlVal {
    if (al_is_null(c1)) {
      return al_cons(nullptr, int64_t{1});
    } else {
      return xa_gtyp_flags_fix(
        c1,
        funs,
        ft2,
        st0_2,
        msets,
        xa_gtyp_flags_seed(c1, nullptr),
        int64_t{0},
        wlim,
        int64_t{1}
      );
    }
  }();
  const auto r3 = al_if(al_is_null(eligible), [&]() { return f1; }, [&]() { return xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1); });
  const auto gr3 = al_head(r3);
  const auto w3 = xa_gtyp_chk_defuns(chk_names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, al_tail(r3));
  if (al_is_null(tops)) {
    return true;
  } else {
    const auto tmset = xa_typ_scan_mset_loop(tops, nullptr);
    const auto tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, nullptr, nullptr, wlim);
    const auto tdyn = xa_gtyp_chk_loop(
      xa_gtyp_chk_push_seq(tops, al_cons(nullptr, nullptr), nullptr, nullptr),
      tstate,
      xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3))
    );
    [[maybe_unused]] const auto _dr = xa_gtyp_eff_tp_drain(tstate, tdyn);
    return true;
  }
}

