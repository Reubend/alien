// [Alien pure view (cpp) | 176 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_fncap_cap_member_p(auto c, auto xs);
[[nodiscard]] AlVal xa_fncap_rawt_or_fn_eff(auto ms);
[[nodiscard]] AlVal xa_fncap_rawt_cont_eff(auto rawt);
[[nodiscard]] AlVal xa_fncap_rawt_arg_eff(auto rawt);
[[nodiscard]] AlVal xa_fncap_rawt_arg_eff_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_fncap_evars_all_in_p(auto evs, auto target);
[[nodiscard]] AlVal xa_fncap_bnd_peff_any(auto nm, auto bnd);
[[nodiscard]] AlVal xa_fncap_rawt_calls_eff_p(auto stk);
[[nodiscard]] AlVal xa_fncap_rawt_scalar_p(auto s);
[[nodiscard]] AlVal xa_fncap_expand_eff_args(auto args, auto idx, auto eps, auto bnd, auto aacc, auto eacc, auto nidx);
[[nodiscard]] AlVal xa_fncap_scan_eff_args_loop(auto callee, auto args, auto idx, auto eps, auto bnd, auto funs, auto stypes, auto notc, auto st, auto sr);
[[nodiscard]] AlVal xa_fncap_cont_split(auto a, auto bnd);
[[nodiscard]] AlVal xa_fncap_all_eff_eps(auto xs, auto idx, auto pe, auto acc);
[[nodiscard]] AlVal xa_fncap_scan_loop(auto stk, auto funs, auto st, auto effctx);
[[nodiscard]] AlVal xa_fncap_push_body_loop(auto bnd, auto nbnd, auto exprs, auto acc);
[[nodiscard]] AlVal xa_fncap_rawt_evars(auto stk, auto acc);
[[nodiscard]] AlVal xa_fncap_targ_repub_p(auto ta, auto encl, auto funs, auto info, auto globs, auto stypes);
[[nodiscard]] AlVal xa_fncap_ret_pubs_evars_p(auto callee, auto evs, auto stypes);
[[nodiscard]] AlVal xa_fncap_fn_mask(auto nm, auto info, auto globs);
[[nodiscard]] AlVal xa_fncap_unknown_ext_p(auto nm, auto funs, auto info, auto globs);
[[nodiscard]] AlVal xa_fncap_fn_hasdyn_p(auto nm, auto fncaps, auto info, auto globs);
[[nodiscard]] AlVal xa_fncap_targs_has_poly_or_unk_p(auto stk, auto funs, auto info, auto globs);
[[nodiscard]] AlVal xa_fncap_deps_poly_or_ind_p(auto deps, auto info, auto stypes);
[[nodiscard]] AlVal xa_fncap_dep_poly_or_ind_p(auto d, auto info, auto stypes);

/// Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
/// `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
[[nodiscard]] AlVal xa_cap_one_mask(auto c) {
  return xa_str_case(
    c,
    "io"(int64_t{1}),
    "fs-ro"(int64_t{2}),
    "fs-rw"(int64_t{4}),
    "fs"(int64_t{6}),
    "net"(int64_t{8}),
    "exec"(int64_t{16}),
    "actors"(int64_t{32}),
    "jit"(int64_t{64}),
    "try"(int64_t{128}),
    "dyn"(int64_t{256}),
    "ffi"(int64_t{512}),
    "io+ffi"(int64_t{513}),
    "io+fs-ro"(int64_t{3}),
    "io+fs-rw"(int64_t{5}),
    t(int64_t{0})
  );
}

/// Folds a list of capability names into a combined capability bitmask.
[[nodiscard]] AlVal xa_caps_to_mask_loop(auto caps, auto acc) {
  if (al_is_null(caps)) {
    return acc;
  } else {
    return xa_caps_to_mask_loop(al_tail(caps), (acc | xa_cap_one_mask(al_head(caps))));
  }
}

/// Converts a list of capability name strings into a single integer bitmask.
[[nodiscard]] AlVal xa_caps_to_mask(auto caps) {
  return xa_caps_to_mask_loop(caps, int64_t{0});
}

/// Decodes a capability bitmask back into its ordered list of capability name strings.
[[nodiscard]] AlVal xa_mask_to_caps(auto mask) {
  const auto c9 = al_if((!(al_equal((mask & int64_t{512}), int64_t{0}))), [&]() { return al_list("ffi"); }, [&]() { return nullptr; });
  const auto c8 = al_if((!(al_equal((mask & int64_t{256}), int64_t{0}))), [&]() { return al_cons("dyn", c9); }, [&]() { return c9; });
  const auto c7 = al_if((!(al_equal((mask & int64_t{128}), int64_t{0}))), [&]() { return al_cons("try", c8); }, [&]() { return c8; });
  const auto c6 = al_if((!(al_equal((mask & int64_t{64}), int64_t{0}))), [&]() { return al_cons("jit", c7); }, [&]() { return c7; });
  const auto c5 = al_if((!(al_equal((mask & int64_t{32}), int64_t{0}))), [&]() { return al_cons("actors", c6); }, [&]() { return c6; });
  const auto c4 = al_if((!(al_equal((mask & int64_t{16}), int64_t{0}))), [&]() { return al_cons("exec", c5); }, [&]() { return c5; });
  const auto c3 = al_if((!(al_equal((mask & int64_t{8}), int64_t{0}))), [&]() { return al_cons("net", c4); }, [&]() { return c4; });
  const auto c2 = al_if((!(al_equal((mask & int64_t{4}), int64_t{0}))), [&]() { return al_cons("fs-rw", c3); }, [&]() { return c3; });
  const auto c1 = al_if((!(al_equal((mask & int64_t{2}), int64_t{0}))), [&]() { return al_cons("fs-ro", c2); }, [&]() { return c2; });
  if (!(al_equal((mask & int64_t{1}), int64_t{0}))) {
    return al_cons("io", c1);
  } else {
    return c1;
  }
}

/// Inserts a non-nil string into a small deduplicated capability/callee list.
[[nodiscard]] AlVal xa_fncap_add_cap(auto c, auto acc) {
  if (al_is_null(c)) {
    return acc;
  } else if (al_is_str(c)) {
    if (al_truthy(xa_str_in_list_p(c, acc))) {
      return acc;
    } else {
      return al_cons(c, acc);
    }
  } else if (al_truthy(xa_fncap_cap_member_p(c, acc))) {
    return acc;
  } else {
    return al_cons(c, acc);
  }
}

/// Structural membership test for a non-string capability item, so an instantiated call-site effect
/// variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
[[nodiscard]] AlVal xa_fncap_cap_member_p(auto c, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), c)) {
    return true;
  } else {
    return xa_fncap_cap_member_p(c, al_tail(xs));
  }
}

/// Unions two deduplicated string lists used during per-function capability and escape scanning.
[[nodiscard]] AlVal xa_fncap_union_caps(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xa_fncap_union_caps(al_tail(cs), xa_fncap_add_cap(al_head(cs), acc));
  }
}

/// Separates `"dyn"` from concrete capability names in a function's declared capability list.
[[nodiscard]] AlVal xa_fncap_split_dyn(auto cs, auto hasdyn, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(hasdyn, al_reverse(acc));
  } else if (al_equal(al_head(cs), "dyn")) {
    return xa_fncap_split_dyn(al_tail(cs), true, acc);
  } else {
    return xa_fncap_split_dyn(al_tail(cs), hasdyn, al_cons(al_head(cs), acc));
  }
}

/// Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`.
[[nodiscard]] AlVal xa_fncap_ext_lookup(auto nm, auto globs) {
  if (al_is_null(globs)) {
    return nullptr;
  } else {
    const auto h1 = xa_sb_get(al_cat(" ?xc ", al_string_downcase(nm)), globs);
    if (al_is_null(al_is_null(h1))) {
      return h1;
    } else {
      return xa_sb_get(al_cat(" ?xc ", nm), globs);
    }
  }
}

/// Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack.
[[nodiscard]] AlVal xa_fncap_push_cond(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_push_exprs_with(bnd, stk, cl); }, [&]() { return stk; });
    return xa_fncap_push_cond(al_tail(cls), bnd, s1);
  }
}

/// Pushes all `case` clause bodies onto the per-function capability scan stack.
[[nodiscard]] AlVal xa_fncap_push_case(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_push_exprs_with(bnd, stk, al_tail(cl)); }, [&]() { return stk; });
    return xa_fncap_push_case(al_tail(cls), bnd, s1);
  }
}

/// Pushes `let` initializer RHS expressions onto the per-function capability scan stack.
[[nodiscard]] AlVal xa_fncap_push_let_rhss(auto bnds, auto bnd, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), bnd), stk); }, [&]() { return stk; });
    return xa_fncap_push_let_rhss(al_tail(bnds), bnd, s1);
  }
}

/// Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning.
[[nodiscard]] AlVal xa_fncap_push_letstar(auto bnds, auto bnd, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(bnd, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
      return xa_fncap_push_letstar(al_tail(bnds), bnd, stk);
    } else {
      const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), bnd), stk);
      const auto nm = al_str(xa_mac_bnd_var(b));
      return xa_fncap_push_letstar(al_tail(bnds), xa_avl_put(nm, true, bnd), s1);
    }
  }
}

/// Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
/// Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
[[nodiscard]] AlVal xa_fncap_st_new(auto caps0) {
  return al_list(
    caps0,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    nullptr,
    nullptr
  );
}

/// Sets a required capability's bit in slot 0 of the capability scan state.
[[nodiscard]] AlVal xa_fncap_st_cap(auto st, auto rc) {
  if (al_is_null(rc)) {
    return st;
  } else {
    const auto cm = xa_cap_one_mask(rc);
    const auto oldm = al_nth(int64_t{0}, st);
    if (al_equal((oldm & cm), cm)) {
      return st;
    } else {
      return al_list(
        (oldm | cm),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st),
        al_nth(int64_t{3}, st),
        al_nth(int64_t{4}, st),
        al_nth(int64_t{5}, st),
        al_nth(int64_t{6}, st),
        al_nth(int64_t{7}, st),
        al_nth(int64_t{8}, st),
        al_nth(int64_t{9}, st),
        al_nth(int64_t{10}, st),
        al_nth(int64_t{11}, st),
        al_nth(int64_t{12}, st)
      );
    }
  }
}

/// Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state.
[[nodiscard]] AlVal xa_fncap_st_mask(auto st, auto mask) {
  const auto oldm = al_nth(int64_t{0}, st);
  if (al_equal((oldm & mask), mask)) {
    return st;
  } else {
    return al_list(
      (oldm | mask),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      al_nth(int64_t{10}, st),
      al_nth(int64_t{11}, st),
      al_nth(int64_t{12}, st)
    );
  }
}

/// Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state.
[[nodiscard]] AlVal xa_fncap_st_evars(auto st, auto evs) {
  if (al_is_null(evs)) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      al_nth(int64_t{10}, st),
      al_nth(int64_t{11}, st),
      xa_fncap_union_caps(evs, al_nth(int64_t{12}, st))
    );
  }
}

/// Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state.
[[nodiscard]] AlVal xa_fncap_st_targ(auto st, auto item) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st),
    al_nth(int64_t{8}, st),
    al_nth(int64_t{9}, st),
    al_nth(int64_t{10}, st),
    al_cons(item, al_nth(int64_t{11}, st)),
    al_nth(int64_t{12}, st)
  );
}

/// Records a direct user-function call dependency in slots 1–2 of the capability scan state.
[[nodiscard]] AlVal xa_fncap_st_callee(auto st, auto hn) {
  if (!(al_is_null(xa_sb_has_p(hn, al_nth(int64_t{1}, st))))) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      xa_avl_put(hn, true, al_nth(int64_t{1}, st)),
      al_cons(hn, al_nth(int64_t{2}, st)),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      al_nth(int64_t{10}, st),
      al_nth(int64_t{11}, st),
      al_nth(int64_t{12}, st)
    );
  }
}

/// Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
/// tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
[[nodiscard]] AlVal xa_fncap_st_ind(auto st) {
  if (al_eq(al_nth(int64_t{3}, st), true)) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      true,
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      al_nth(int64_t{10}, st),
      al_nth(int64_t{11}, st),
      al_nth(int64_t{12}, st)
    );
  }
}

/// Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
/// type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
/// say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
[[nodiscard]] AlVal xa_fncap_st_ind_tracked(auto st) {
  if (al_is_null(al_nth(int64_t{3}, st))) {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_sym("tracked"),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      al_nth(int64_t{10}, st),
      al_nth(int64_t{11}, st),
      al_nth(int64_t{12}, st)
    );
  } else {
    return st;
  }
}

/// Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
/// which wins over no indirection at all.
[[nodiscard]] AlVal xa_fncap_ind_join(auto a, auto b) {
  if (al_eq(a, true) || al_eq(b, true)) {
    return true;
  } else if (al_is_null(a) && al_is_null(b)) {
    return nullptr;
  } else if ((al_is_null(a) || al_eq(a, al_sym("tracked"))) &&
    (al_is_null(b) || al_eq(b, al_sym("tracked")))) {
    return al_sym("tracked");
  } else {
    return true;
  }
}

/// Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`).
[[nodiscard]] AlVal xa_fncap_st_escbi(auto st, auto nm, auto rc) {
  const auto nc = (al_nth(int64_t{0}, st) | xa_cap_one_mask(rc));
  const auto nb = xa_fncap_add_cap(nm, al_nth(int64_t{9}, st));
  return al_list(
    nc,
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    true,
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st),
    al_nth(int64_t{8}, st),
    nb,
    al_nth(int64_t{10}, st),
    al_nth(int64_t{11}, st),
    al_nth(int64_t{12}, st)
  );
}

/// Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
/// `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
[[nodiscard]] AlVal xa_fncap_st_escpv(auto st, auto nm, auto rc) {
  return xa_fncap_st_escbi(st, al_cat(" ?pv ", nm), rc);
}

/// Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks.
[[nodiscard]] AlVal xa_fncap_st_escfn(auto st, auto nm) {
  const auto nf = xa_fncap_add_cap(nm, al_nth(int64_t{5}, st));
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    nf,
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st),
    al_nth(int64_t{8}, st),
    al_nth(int64_t{9}, st),
    al_nth(int64_t{10}, st),
    al_nth(int64_t{11}, st),
    al_nth(int64_t{12}, st)
  );
}

/// Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis.
[[nodiscard]] AlVal xa_fncap_st_esclam(auto st, auto nbnd, auto lbody) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_cons(al_list(nbnd, lbody), al_nth(int64_t{6}, st)),
    al_nth(int64_t{7}, st),
    al_nth(int64_t{8}, st),
    al_nth(int64_t{9}, st),
    al_nth(int64_t{10}, st),
    al_nth(int64_t{11}, st),
    al_nth(int64_t{12}, st)
  );
}

/// Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
/// purity verification.
[[nodiscard]] AlVal xa_fncap_st_pmapfn(auto st, auto nm) {
  const auto np = xa_fncap_add_cap(nm, al_nth(int64_t{7}, st));
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    np,
    al_nth(int64_t{8}, st),
    al_nth(int64_t{9}, st),
    al_nth(int64_t{10}, st),
    al_nth(int64_t{11}, st),
    al_nth(int64_t{12}, st)
  );
}

/// Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification.
[[nodiscard]] AlVal xa_fncap_st_pmaplam(auto st, auto nbnd, auto lbody) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st),
    al_cons(al_list(nbnd, lbody), al_nth(int64_t{8}, st)),
    al_nth(int64_t{9}, st),
    al_nth(int64_t{10}, st),
    al_nth(int64_t{11}, st),
    al_nth(int64_t{12}, st)
  );
}

/// Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
/// `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
[[nodiscard]] AlVal xa_fncap_st_uniq_bit(auto st, auto bit) {
  const auto old = al_nth(int64_t{10}, st);
  if ((old & bit) == bit) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st),
      al_nth(int64_t{8}, st),
      al_nth(int64_t{9}, st),
      (old | bit),
      al_nth(int64_t{11}, st),
      al_nth(int64_t{12}, st)
    );
  }
}

/// Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
/// trigger uniqueness checking.
[[nodiscard]] AlVal xa_fncap_st_uniq(auto st) {
  return xa_fncap_st_uniq_bit(st, int64_t{1});
}

/// Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`.
[[nodiscard]] AlVal xa_fncap_rawt_fn_eff(auto rawt) {
  if (al_is_pair(rawt) &&
    al_truthy(xa_proper_list_p(rawt)) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(al_string_downcase(al_str(al_head(rawt))), "?") &&
    al_equal(xa_list_len(al_tail(rawt)), int64_t{1})) {
    return xa_fncap_rawt_fn_eff(al_nth(int64_t{1}, rawt));
  } else if (al_is_pair(rawt) &&
    al_truthy(xa_proper_list_p(rawt)) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(al_string_downcase(al_str(al_head(rawt))), "or")) {
    return xa_fncap_rawt_or_fn_eff(al_tail(rawt));
  } else if (al_is_pair(rawt) &&
    al_truthy(xa_proper_list_p(rawt)) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(al_string_downcase(al_str(al_head(rawt))), "fn") &&
    al_equal(xa_list_len(al_tail(rawt)), int64_t{3})) {
    return xa_parse_fn_type_eff(al_nth(int64_t{3}, rawt), nullptr, nullptr);
  } else {
    return nullptr;
  }
}

/// True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
/// (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
[[nodiscard]] AlVal xa_fncap_rawt_may_be_fn_p(auto rawt) {
  if (al_is_null(rawt)) {
    return nullptr;
  } else if (al_is_sym(rawt)) {
    return xa_str_in(al_string_downcase(al_str(rawt)), "any", "fn", "function");
  } else if (al_is_pair(rawt) && al_truthy(xa_proper_list_p(rawt)) && al_is_sym(al_head(rawt))) {
    const auto hs = al_string_downcase(al_str(al_head(rawt)));
    if (al_truthy(xa_str_in(hs, "fn", "function"))) {
      return true;
    } else if (al_equal(hs, "?") && al_equal(xa_list_len(al_tail(rawt)), int64_t{1})) {
      return xa_fncap_rawt_may_be_fn_p(al_nth(int64_t{1}, rawt));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
/// returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
[[nodiscard]] AlVal xa_fncap_rawt_or_fn_eff_loop(auto ms, auto found, auto mask, auto evs) {
  if (al_is_null(al_is_pair(ms))) {
    if (al_truthy(found)) {
      return al_list("eff", mask, evs);
    } else {
      return nullptr;
    }
  } else {
    const auto m = al_head(ms);
    const auto pe = xa_fncap_rawt_fn_eff(m);
    if (!al_is_null(pe)) {
      return xa_fncap_rawt_or_fn_eff_loop(
        al_tail(ms),
        true,
        (mask | al_nth(int64_t{1}, pe)),
        xa_fncap_union_caps(al_nth(int64_t{2}, pe), evs)
      );
    } else if (al_truthy(xa_fncap_rawt_may_be_fn_p(m))) {
      return nullptr;
    } else {
      return xa_fncap_rawt_or_fn_eff_loop(al_tail(ms), found, mask, evs);
    }
  }
}

/// Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
/// member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
[[nodiscard]] AlVal xa_fncap_rawt_or_fn_eff(auto ms) {
  return xa_fncap_rawt_or_fn_eff_loop(ms, nullptr, int64_t{0}, nullptr);
}

/// Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
/// to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
/// entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
/// ignoring it, because merely projecting a callback out of such a parameter is not an escape.
/// Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
[[nodiscard]] AlVal xa_fncap_put_bnd(auto nm, auto val, auto bnd) {
  if (al_eq(val, true)) {
    return xa_avl_put(nm, true, bnd);
  } else {
    return xa_avl_put(" ?has_eff_bnd", true, xa_avl_put(nm, val, bnd));
  }
}

/// Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked.
[[nodiscard]] AlVal xa_fncap_init_bnd(auto params, auto rawps, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto nm = al_str(al_head(params));
    const auto rt = al_if(al_is_pair(rawps), [&]() { return al_head(rawps); }, [&]() { return nullptr; });
    const auto pe = xa_fncap_rawt_fn_eff(rt);
    const auto ce = al_if(al_is_null(pe), [&]() { return xa_fncap_rawt_cont_eff(rt); }, [&]() { return nullptr; });
    const auto rnext = al_if(al_is_pair(rawps), [&]() { return al_tail(rawps); }, [&]() { return nullptr; });
    return xa_fncap_init_bnd(
      al_tail(params),
      rnext,
      xa_fncap_put_bnd(
        nm,
        [&]() -> AlVal {
          if (!al_is_null(pe)) {
            return pe;
          } else if (!al_is_null(ce)) {
            return ce;
          } else {
            return true;
          }
        }(),
        acc
      )
    );
  }
}

/// Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
/// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
/// other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
[[nodiscard]] AlVal xa_fncap_rawt_cont_eff(auto rawt) {
  const auto pe = xa_fncap_rawt_arg_eff(rawt);
  if (al_is_pair(pe) &&
    (!(al_is_null(al_nth(int64_t{2}, pe)))) &&
    al_truthy(xa_fncap_rawt_calls_eff_p(al_list(rawt)))) {
    return al_list("eff", al_nth(int64_t{1}, pe), al_nth(int64_t{2}, pe), "cont");
  } else {
    return nullptr;
  }
}

/// Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
/// annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
[[nodiscard]] AlVal xa_fncap_bind_lam_params(auto rawps, auto bnd) {
  if (al_is_null(rawps)) {
    return bnd;
  } else {
    const auto p = al_head(rawps);
    if (al_is_pair(p) && al_is_sym(al_head(p)) && al_is_pair(al_tail(p))) {
      return xa_fncap_bind_lam_params(al_tail(rawps), xa_avl_put(al_str(al_head(p)), true, bnd));
    } else if (al_is_sym(p)) {
      return xa_fncap_bind_lam_params(al_tail(rawps), xa_avl_put(al_str(p), true, bnd));
    } else {
      return xa_fncap_bind_lam_params(al_tail(rawps), bnd);
    }
  }
}

/// True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
/// `error` parameter shadowing the builtin `error`.
[[nodiscard]] AlVal xa_fncap_stub_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xa_proper_list_p(p)) &&
      al_equal(xa_list_len(p), int64_t{2}) &&
      al_is_sym(al_head(p)) &&
      (!(al_equal(al_string_downcase(al_str(al_head(p))), "error"))) &&
      (!(al_equal(al_string_downcase(al_str(al_head(p))), "&rest")))) {
      return xa_fncap_stub_params_ok_p(al_tail(ps));
    } else {
      return nullptr;
    }
  }
}

/// True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
/// contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
/// declared effect annotation stays sound even under `--no-typecheck`.
[[nodiscard]] AlVal xa_fncap_pure_err_lam_p(auto val, auto bnd, auto funs) {
  return al_and(
    al_is_pair(val),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(val),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(val), int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(val)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_string_downcase(al_str(al_head(val))), "lambda"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_fncap_stub_params_ok_p(al_nth(int64_t{1}, val)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_sym(al_nth(int64_t{2}, val)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_str(al_nth(int64_t{2}, val)), "->"),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(xa_sb_has_p("error", bnd)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(xa_sb_has_p("error", funs)),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto body = al_nth(int64_t{4}, val);
                                            return al_and(
                                              al_is_pair(body),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xa_proper_list_p(body),
                                                  [&]() -> AlVal {
                                                    return (al_equal(xa_list_len(body), int64_t{2}) &&
                                                      al_is_sym(al_head(body)) &&
                                                      al_equal(al_str(al_head(body)), "error") &&
                                                      al_is_str(al_nth(int64_t{1}, body)));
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

/// Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
/// RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
/// `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
[[nodiscard]] AlVal xa_fncap_let_bnd_peff(auto b, auto notc, auto bnd, auto funs) {
  if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
    return nullptr;
  } else {
    const auto rhs = al_nth(int64_t{1}, b);
    if (al_is_pair(rhs) &&
      al_is_sym(al_head(rhs)) &&
      al_equal(al_str(al_head(rhs)), "__xa_uniq") &&
      al_is_pair(al_tail(rhs)) &&
      al_is_pair(al_tail(al_tail(rhs))) &&
      al_is_pair(al_tail(al_tail(al_tail(rhs)))) &&
      al_is_pair(al_nth(int64_t{3}, rhs)) &&
      al_equal(al_head(al_nth(int64_t{3}, rhs)), al_sym("quote")) &&
      al_is_pair(al_tail(al_nth(int64_t{3}, rhs)))) {
      const auto pe = xa_fncap_rawt_fn_eff(al_nth(int64_t{1}, al_nth(int64_t{3}, rhs)));
      const auto val = al_nth(int64_t{2}, rhs);
      if (al_is_pair(val) &&
        al_is_sym(al_head(val)) &&
        al_equal(al_string_downcase(al_str(al_head(val))), "lambda") &&
        (al_is_null(notc) ||
          ((!(al_eq(funs, al_sym("no-funs")))) && al_truthy(xa_fncap_pure_err_lam_p(val, bnd, funs))))) {
        return pe;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled.
[[nodiscard]] AlVal xa_fncap_bind_let_bnds(auto bnds, auto bnd, auto notc) {
  if (al_is_null(bnds)) {
    return bnd;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto nm = al_str(xa_mac_bnd_var(b));
      const auto pe = xa_fncap_let_bnd_peff(b, notc, bnd, al_sym("no-funs"));
      return xa_fncap_bind_let_bnds(
        al_tail(bnds),
        xa_fncap_put_bnd(
          nm,
          al_if(al_is_null(pe), [&]() { return true; }, [&]() { return pe; }),
          bnd
        ),
        notc
      );
    } else {
      return xa_fncap_bind_let_bnds(al_tail(bnds), bnd, notc);
    }
  }
}

/// Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled.
[[nodiscard]] AlVal xa_fncap_push_letstar_eff(auto bnds, auto bnd, auto stk, auto notc) {
  if (al_is_null(bnds)) {
    return al_cons(bnd, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
      return xa_fncap_push_letstar_eff(al_tail(bnds), bnd, stk, notc);
    } else {
      const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), bnd), stk);
      const auto nm = al_str(xa_mac_bnd_var(b));
      const auto pe = xa_fncap_let_bnd_peff(b, notc, bnd, al_sym("no-funs"));
      return xa_fncap_push_letstar_eff(
        al_tail(bnds),
        xa_fncap_put_bnd(
          nm,
          al_if(al_is_null(pe), [&]() { return true; }, [&]() { return pe; }),
          bnd
        ),
        s1,
        notc
      );
    }
  }
}

/// Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
/// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
/// may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
/// site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
/// keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
/// left to the precise generic checker.
[[nodiscard]] AlVal xa_fncap_rawt_arg_eff(auto rawt) {
  const auto direct = xa_fncap_rawt_fn_eff(rawt);
  if (!al_is_null(direct)) {
    return direct;
  } else if (al_is_null(al_is_pair(rawt)) ||
    al_is_null(xa_proper_list_p(rawt)) ||
    al_is_null(al_is_sym(al_head(rawt)))) {
    return nullptr;
  } else {
    const auto hs = al_string_downcase(al_str(al_head(rawt)));
    if (al_equal(hs, "fn")) {
      return nullptr;
    } else {
      return xa_fncap_rawt_arg_eff_list(al_tail(rawt), nullptr);
    }
  }
}

/// Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
/// there is none, or `'multi` when two different ones appear (which no single positional effect can
/// describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
/// keeps the historical "cannot escape as first-class value without !dyn" treatment.
[[nodiscard]] AlVal xa_fncap_rawt_arg_eff_list(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else {
    const auto pe = xa_fncap_rawt_arg_eff(al_head(xs));
    if (al_eq(pe, al_sym("multi"))) {
      return al_sym("multi");
    } else if (al_is_null(pe) || al_is_null(al_nth(int64_t{2}, pe))) {
      return xa_fncap_rawt_arg_eff_list(al_tail(xs), acc);
    } else if (al_is_null(acc)) {
      return xa_fncap_rawt_arg_eff_list(al_tail(xs), pe);
    } else if (al_equal(acc, pe)) {
      return xa_fncap_rawt_arg_eff_list(al_tail(xs), acc);
    } else {
      return al_sym("multi");
    }
  }
}

/// Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
/// Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
/// container's element effect counts only when the callee itself declares every effect variable it names,
/// because only then can the callee propagate that effect to its own caller.
[[nodiscard]] AlVal xa_fncap_param_eff(auto rawt, auto decl) {
  const auto direct = xa_fncap_rawt_fn_eff(rawt);
  if (!al_is_null(direct)) {
    return direct;
  } else {
    const auto pe = xa_fncap_rawt_arg_eff(rawt);
    if (al_is_pair(pe) && al_truthy(xa_fncap_evars_all_in_p(al_nth(int64_t{2}, pe), decl))) {
      return pe;
    } else {
      return nullptr;
    }
  }
}

/// Tests whether every effect variable name in `evs` is declared in `target`.
[[nodiscard]] AlVal xa_fncap_evars_all_in_p(auto evs, auto target) {
  if (al_is_null(evs)) {
    return true;
  } else if (al_is_str(al_head(evs)) && al_truthy(xa_str_in_list_p(al_head(evs), target))) {
    return xa_fncap_evars_all_in_p(al_tail(evs), target);
  } else {
    return nullptr;
  }
}

/// Collect declared effect-parameter indices for a generic function signature.
[[nodiscard]] AlVal xa_fncap_eff_params_loop(auto rawps, auto idx, auto decl, auto acc) {
  if (al_is_null(rawps)) {
    return al_reverse(acc);
  } else {
    const auto pe = xa_fncap_param_eff(al_head(rawps), decl);
    return xa_fncap_eff_params_loop(
      al_tail(rawps),
      (idx + int64_t{1}),
      decl,
      al_if(al_is_null(pe), [&]() { return acc; }, [&]() { return al_cons(al_cons(idx, pe), acc); })
    );
  }
}

/// Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none).
[[nodiscard]] AlVal xa_fncap_callee_eff_params(auto callee, auto stypes) {
  if (al_is_null(stypes)) {
    return nullptr;
  } else {
    const auto ghit = xa_sb_get_val(al_cat(" ?gfn:", callee), stypes);
    if (al_is_null(ghit)) {
      return nullptr;
    } else {
      return xa_fncap_eff_params_loop(
        al_head(ghit),
        int64_t{0},
        xa_sb_get_val(al_cat(" ?fneffdecl:", callee), stypes),
        nullptr
      );
    }
  }
}

/// Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`.
[[nodiscard]] AlVal xa_fncap_eff_param_at(auto idx, auto eps) {
  if (al_is_null(eps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(eps)), idx)) {
    return al_tail(al_head(eps));
  } else {
    return xa_fncap_eff_param_at(idx, al_tail(eps));
  }
}

/// Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
/// A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
/// is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
[[nodiscard]] AlVal xa_fncap_bnd_peff(auto nm, auto bnd) {
  const auto pe = xa_fncap_bnd_peff_any(nm, bnd);
  if ((!al_is_null(pe)) && al_is_null(xa_nth_safe(int64_t{3}, pe))) {
    return pe;
  } else {
    return nullptr;
  }
}

/// Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
/// whether a dynamic call target is effect-tracked.
[[nodiscard]] AlVal xa_fncap_bnd_peff_any(auto nm, auto bnd) {
  const auto bh = xa_avl_get(nm, bnd);
  if ((!al_is_null(bh)) && al_is_pair(al_tail(bh)) && al_equal(al_head(al_tail(bh)), "eff")) {
    return al_tail(bh);
  } else {
    return nullptr;
  }
}

/// Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
/// travels with the element, so calling that element is still an accounted dynamic call.
[[nodiscard]] AlVal xa_fncap_proj_bi_p(auto bn) {
  return xa_str_in(
    bn,
    "car",
    "cdr",
    "at",
    "vec-ref",
    "pvec-get",
    "get",
    "get-or",
    "map-get",
    "map-get-or",
    "vec-get-or",
    "pvec-get-or",
    "list-head-or",
    "first",
    "second",
    "third",
    "last",
    "rest"
  );
}

/// True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
/// also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
/// function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
/// the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
/// no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
/// and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
/// call through the result effect-tracked.
[[nodiscard]] AlVal xa_fncap_fn_ret_evars_p(auto fn, auto stypes) {
  const auto ghit = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfn:", fn), stypes); });
  if (al_is_null(ghit)) {
    return nullptr;
  } else {
    const auto revs = xa_fncap_rawt_evars(al_list(al_tail(ghit)), nullptr);
    return al_and(
      (!al_is_null(revs)),
      [&]() -> AlVal {
        return al_and(
          xa_fncap_evars_all_in_p(revs, xa_fncap_rawt_evars(al_head(ghit), nullptr)),
          [&]() -> AlVal {
            return xa_fncap_rawt_calls_eff_p(al_list(al_tail(ghit)));
          }
        );
      }
    );
  }
}

/// True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
/// explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
/// name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
[[nodiscard]] AlVal xa_fncap_rawt_calls_eff_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_int(x)) {
      return xa_fncap_rawt_calls_eff_p(rem);
    } else if (al_is_sym(x)) {
      if (al_truthy(xa_fncap_rawt_scalar_p(al_string_downcase(al_str(x))))) {
        return xa_fncap_rawt_calls_eff_p(rem);
      } else {
        return nullptr;
      }
    } else if (al_is_null(al_is_pair(x)) ||
      al_is_null(xa_proper_list_p(x)) ||
      al_is_null(al_is_sym(al_head(x)))) {
      return nullptr;
    } else {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      if (al_equal(hs, "fn")) {
        if (al_is_null(xa_fncap_rawt_fn_eff(x))) {
          return nullptr;
        } else {
          return xa_fncap_rawt_calls_eff_p(rem);
        }
      } else if (al_truthy(xa_str_in(
        hs,
        "list",
        "vec",
        "pvec",
        "pair",
        "tuple",
        "?",
        "or",
        "values",
        "map",
        "future"
      ))) {
        return xa_fncap_rawt_calls_eff_p(xa_rev_prepend(al_tail(x), rem));
      } else if (al_truthy(xa_fncap_rawt_scalar_p(hs))) {
        return xa_fncap_rawt_calls_eff_p(rem);
      } else {
        return nullptr;
      }
    }
  }
}

/// Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors).
[[nodiscard]] AlVal xa_fncap_rawt_scalar_p(auto s) {
  return al_or(
    xa_str_in(
      s,
      "i64",
      "f64",
      "f32",
      "i32",
      "u8",
      "bool",
      "str",
      "sym",
      "nil",
      "slice",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid"
    ),
    [&]() -> AlVal {
      return xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec");
    }
  );
}

/// Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
/// `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
/// argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
[[nodiscard]] AlVal xa_fncap_rawt_nom_evars(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto ev = xa_eff_token_name(x);
      return xa_fncap_rawt_nom_evars(
        rem,
        al_if(al_is_str(ev), [&]() { return xa_fncap_add_cap(ev, acc); }, [&]() { return acc; })
      );
    } else if (al_is_null(al_is_pair(x)) || al_is_null(xa_proper_list_p(x))) {
      return xa_fncap_rawt_nom_evars(rem, acc);
    } else if (al_is_sym(al_head(x)) && al_equal(al_string_downcase(al_str(al_head(x))), "fn")) {
      const auto ps = xa_nth_safe(int64_t{1}, x);
      const auto r1 = al_cons(xa_nth_safe(int64_t{2}, x), rem);
      return xa_fncap_rawt_nom_evars(
        al_if(al_truthy(xa_proper_list_p(ps)), [&]() { return xa_rev_prepend(ps, r1); }, [&]() { return r1; }),
        acc
      );
    } else if (al_truthy(xa_eff_list_targ_p(x))) {
      return xa_fncap_rawt_nom_evars(xa_rev_prepend(x, rem), acc);
    } else {
      return xa_fncap_rawt_nom_evars(xa_rev_prepend(al_tail(x), rem), acc);
    }
  }
}

/// True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
/// effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
/// the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
/// dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
[[nodiscard]] AlVal xa_fncap_fn_nom_evars_p(auto fn, auto stypes) {
  const auto ghit = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfn:", fn), stypes); });
  return ((!al_is_null(ghit)) &&
    (!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", fn), stypes)))) &&
    (!(al_is_null(xa_fncap_rawt_nom_evars(al_head(ghit), nullptr)))));
}

/// Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
/// projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
/// tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
/// publishes an effect variable.
/// The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
/// dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
[[nodiscard]] AlVal xa_fncap_eff_tracked_p(auto e, auto bnd, auto stypes, auto depth) {
  if (depth > int64_t{8}) {
    return nullptr;
  } else if (al_is_sym(e)) {
    const auto bh = xa_avl_get(al_str(e), bnd);
    return ((!al_is_null(bh)) &&
      (al_eq(al_tail(bh), al_sym("tracked-val")) ||
        (!(al_is_null(xa_fncap_bnd_peff_any(al_str(e), bnd))))));
  } else if (al_is_null(al_is_pair(e)) ||
    al_is_null(xa_proper_list_p(e)) ||
    al_is_null(al_is_sym(al_head(e))) ||
    al_is_null(al_is_pair(al_tail(e)))) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_has_p(al_str(al_head(e)), bnd)))) {
    return nullptr;
  } else if (al_truthy(xa_trdyn_dynm_callee_p(e))) {
    return true;
  } else if (al_equal(al_str(al_head(e)), "__xa_uniq") && al_is_pair(al_tail(al_tail(e)))) {
    const auto spec = xa_gtyp_mfld_spec(al_tail(e));
    return al_or(
      al_and(
        (!al_is_null(spec)),
        [&]() -> AlVal {
          return xa_fncap_fn_ret_evars_p(al_str(al_head(spec)), stypes);
        }
      ),
      [&]() -> AlVal {
        return xa_fncap_eff_tracked_p(al_nth(int64_t{2}, e), bnd, stypes, (depth + int64_t{1}));
      }
    );
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    if (al_truthy(xa_fncap_fn_ret_evars_p(hn, stypes))) {
      return true;
    } else if (al_equal(xa_bi_name(hn), "nth")) {
      return xa_fncap_eff_tracked_p(xa_nth_safe(int64_t{2}, e), bnd, stypes, (depth + int64_t{1}));
    } else if (al_truthy(xa_fncap_proj_bi_p(xa_bi_name(hn)))) {
      return xa_fncap_eff_tracked_p(al_nth(int64_t{1}, e), bnd, stypes, (depth + int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
/// escaping here is not covered by the declared return type's effect variables. Only a function whose return
/// type publishes an effect variable pays for the marker, so the common path allocates nothing.
[[nodiscard]] AlVal xa_fncap_noret(auto bnd, auto effctx) {
  if (al_is_null(xa_nth_safe(int64_t{4}, effctx)) ||
    (!(al_is_null(xa_sb_has_p(" ?noret", bnd))))) {
    return bnd;
  } else {
    return xa_avl_put(" ?noret", true, bnd);
  }
}

/// Pure constructors that build the returned value itself (including the in-place field update a generated
/// struct updater emits): return-position status propagates into their arguments and into nothing else, so a
/// callback reaching the return value through one of them is still published by the declared return type.
/// `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
/// `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
[[nodiscard]] AlVal xa_fncap_ret_ctor_p(auto hn, auto bnd) {
  return al_and(
    al_is_null(xa_sb_has_p(hn, bnd)),
    [&]() -> AlVal {
      return xa_str_in(
        xa_bi_name(hn),
        "list",
        "vec",
        "__xa_vec_lit",
        "cons",
        "tuple",
        "pair",
        "vec-set",
        "put",
        "map-put",
        "__xa_raw_i64_struct",
        "__xa_raw_f64_struct"
      );
    }
  );
}

/// Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
/// bindings nor the module declares any return-effect-polymorphic functions.
[[nodiscard]] AlVal xa_fncap_eff_tracked_ctx_p(auto rhs, auto bnd, auto effctx) {
  const auto idx = xa_nth_safe(int64_t{6}, effctx);
  if ((!al_is_null(idx)) &&
    al_is_null(al_at_c<3>(idx)) &&
    al_is_null(xa_sb_has_p(" ?has_eff_bnd", bnd))) {
    return xa_trdyn_dynm_callee_p(rhs);
  } else {
    return xa_fncap_eff_tracked_p(rhs, bnd, al_nth(int64_t{0}, effctx), int64_t{0});
  }
}

/// Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
/// annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
/// calling the name later stays an accounted dynamic call), else an opaque `t`.
[[nodiscard]] AlVal xa_fncap_let_bnd_val(auto b, auto rhs, auto bnd, auto funs, auto effctx) {
  const auto pe = xa_fncap_let_bnd_peff(b, xa_nth_safe(int64_t{3}, effctx), bnd, funs);
  if (!al_is_null(pe)) {
    return pe;
  } else if (al_truthy(xa_fncap_eff_tracked_ctx_p(rhs, bnd, effctx))) {
    return al_sym("tracked-val");
  } else {
    return true;
  }
}

/// Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing.
[[nodiscard]] AlVal xa_fncap_chk_evars_decl(auto evars, auto effdecl_set, auto curfn, auto what) {
  if (al_is_null(evars)) {
    return true;
  } else if ((!al_is_null(effdecl_set)) && al_truthy(xa_sb_has_p(al_head(evars), effdecl_set))) {
    return xa_fncap_chk_evars_decl(al_tail(evars), effdecl_set, curfn, what);
  } else {
    throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(curfn, al_cat(": ", al_cat(what, al_cat(" requires effect !", al_cat(al_head(evars), al_cat(" not declared on ", curfn)))))))));
  }
}

/// Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics.
[[nodiscard]] AlVal xa_fncap_fmt_mask_loop(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_cat(acc, ")");
  } else {
    const auto sep = (al_equal(al_len(acc), int64_t{1}) ? "" : " ");
    return xa_fncap_fmt_mask_loop(al_tail(cs), al_cat(acc, al_cat(sep, al_cat("!", al_head(cs)))));
  }
}

/// Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`).
[[nodiscard]] AlVal xa_fncap_fmt_mask(auto mask) {
  if (al_equal(mask, int64_t{0})) {
    return "()";
  } else {
    const auto cs = xa_mask_to_caps(mask);
    if (al_is_null(al_tail(cs))) {
      return al_cat("!", al_head(cs));
    } else {
      return xa_fncap_fmt_mask_loop(cs, "(");
    }
  }
}

/// Tests whether any effect variable in `evs` appears in `target-list`.
[[nodiscard]] AlVal xa_fncap_any_in_list_p(auto evs, auto target_list) {
  if (al_is_null(evs) || al_is_null(target_list)) {
    return nullptr;
  } else if (al_truthy(xa_str_in_list_p(al_head(evs), target_list))) {
    return true;
  } else {
    return xa_fncap_any_in_list_p(al_tail(evs), target_list);
  }
}

/// Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
/// `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
[[nodiscard]] AlVal xa_fncap_ho_kind(auto hn0) {
  const auto hn = xa_bi_name(hn0);
  if (al_len(hn) < int64_t{4}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{95}:
        {
          if (al_equal(hn, "__xa_future")) {
            return int64_t{6};
          } else if (al_equal(hn, "__xa_par_run")) {
            return int64_t{7};
          } else {
            return nullptr;
          }
        }
        case int64_t{97}:
        {
          if (al_equal(hn, "apply")) {
            return int64_t{3};
          } else {
            return nullptr;
          }
        }
        case int64_t{102}:
        {
          if (al_equal(hn, "funcall")) {
            return int64_t{3};
          } else {
            return nullptr;
          }
        }
        case int64_t{109}:
        {
          if (al_equal(hn, "map-fold")) {
            return int64_t{3};
          } else {
            return nullptr;
          }
        }
        case int64_t{112}:
        {
          if (al_equal(hn, "pmap")) {
            return int64_t{2};
          } else if (al_equal(hn, "pmap-vec")) {
            return int64_t{4};
          } else if (al_equal(hn, "pfold")) {
            return int64_t{5};
          } else {
            return nullptr;
          }
        }
        case int64_t{115}:
        {
          if (al_equal(hn, "spawn")) {
            return int64_t{0};
          } else {
            return nullptr;
          }
        }
        case int64_t{120}:
        {
          if (al_equal(hn, "xa-try")) {
            return int64_t{1};
          } else {
            return nullptr;
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`).
[[nodiscard]] AlVal xa_fncap_ho_req(auto kind) {
  if (al_equal(kind, int64_t{0}) || al_equal(kind, int64_t{2})) {
    return "actors";
  } else if (al_equal(kind, int64_t{1})) {
    return "try";
  } else {
    return nullptr;
  }
}

/// Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly.
[[nodiscard]] AlVal xa_fncap_is_inline_lam_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_str(al_head(x)), "lambda") &&
    al_is_pair(al_tail(x)));
}

/// Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
/// worker must be pure.
[[nodiscard]] AlVal xa_fncap_pure_worker_kind_p(auto kind) {
  return (al_equal(kind, int64_t{2}) ||
    al_equal(kind, int64_t{4}) ||
    al_equal(kind, int64_t{5}) ||
    al_equal(kind, int64_t{6}) ||
    al_equal(kind, int64_t{7}));
}

/// Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
/// functions (`stypes`) and recording user fns/lambdas for purity checks.
[[nodiscard]] AlVal xa_fncap_scan_pure_arg(auto targ, auto kind, auto bnd, auto funs, auto stypes, auto st, auto sr) {
  if (al_is_sym(targ) && al_is_null(xa_sb_has_p(al_str(targ), bnd))) {
    const auto tn = al_str(targ);
    if (al_truthy(xa_sb_has_p(tn, funs))) {
      return al_cons(xa_fncap_st_pmapfn(st, tn), sr);
    } else {
      const auto ext_p = xa_extern_c_p(tn, stypes);
      const auto rc = al_if(al_truthy(ext_p), [&]() { return "ffi"; }, [&]() { return xa_op_required_cap(tn); });
      const auto thk = al_if(al_truthy(ext_p), [&]() { return nullptr; }, [&]() { return xa_fncap_ho_kind(tn); });
      if (!al_is_null(rc)) {
        throw std::runtime_error(al_str((al_equal(kind, int64_t{2}) ? "Capability error: pmap worker function must be pure" : "Capability error: worker function must be pure")));
      } else if (al_equal(thk, int64_t{4}) ||
        al_equal(thk, int64_t{5}) ||
        al_equal(thk, int64_t{6}) ||
        al_equal(thk, int64_t{7})) {
        throw std::runtime_error(al_str(al_cat("Capability error: ", al_cat(tn, " cannot be used as first-class value (worker purity requires direct call)"))));
      } else if (al_equal(thk, int64_t{2})) {
        throw std::runtime_error(al_str("Capability error: indirect pmap call cannot verify worker purity"));
      } else if ((!al_is_null(thk)) || al_is_null(xa_builtin_info(tn))) {
        return al_cons(xa_fncap_st_pmaplam(st, bnd, al_list(al_list(al_sym("funcall"), nullptr))), sr);
      } else {
        return al_cons(st, sr);
      }
    }
  } else if (al_is_sym(targ) && (!(al_is_null(xa_fncap_bnd_peff(al_str(targ), bnd))))) {
    const auto pe = xa_fncap_bnd_peff(al_str(targ), bnd);
    if (al_equal(al_nth(int64_t{1}, pe), int64_t{0}) && al_is_null(al_nth(int64_t{2}, pe))) {
      return al_cons(st, sr);
    } else {
      throw std::runtime_error(al_str((al_equal(kind, int64_t{2}) ? "Capability error: pmap worker function must be pure" : "Capability error: worker function must be pure")));
    }
  } else if (al_truthy(xa_fncap_is_inline_lam_p(targ))) {
    const auto lh = xa_parse_lambda_hdr(al_tail(targ));
    [[maybe_unused]] const auto _lhok = xa_chk_lam_hdr_types(lh);
    const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), bnd);
    const auto lbody = al_nth(int64_t{4}, lh);
    const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st); }, [&]() { return st; });
    const auto st2 = [&]() -> AlVal {
      if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
        al_truthy(al_nth(int64_t{2}, lh))) {
        return xa_fncap_st_uniq_bit(st1, int64_t{2});
      } else {
        return st1;
      }
    }();
    return al_cons(xa_fncap_st_pmaplam(st2, nbnd, lbody), sr);
  } else {
    return al_cons(xa_fncap_st_pmaplam(st, bnd, al_list(al_list(al_sym("funcall"), nullptr))), al_cons(al_cons(targ, bnd), sr));
  }
}

/// Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity.
[[nodiscard]] AlVal xa_fncap_scan_par_vec(auto elems, auto kind, auto bnd, auto funs, auto stypes, auto st, auto sr) {
  if (al_is_null(elems)) {
    return al_cons(st, sr);
  } else {
    const auto res = xa_fncap_scan_pure_arg(al_head(elems), kind, bnd, funs, stypes, st, sr);
    return xa_fncap_scan_par_vec(
      al_tail(elems),
      kind,
      bnd,
      funs,
      stypes,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
/// for caps, indirection, and worker purity.
[[nodiscard]] AlVal xa_fncap_scan_ho(auto kind, auto args, auto bnd, auto rem, auto funs, auto st, auto effctx) {
  const auto st0 = xa_fncap_st_cap(st, xa_fncap_ho_req(kind));
  const auto nbd = xa_fncap_noret(bnd, effctx);
  if (al_is_null(al_is_pair(args))) {
    if (al_equal(kind, int64_t{7})) {
      return xa_fncap_scan_loop(
        rem,
        funs,
        xa_fncap_st_pmaplam(st0, bnd, al_list(al_list(al_sym("funcall"), nullptr))),
        effctx
      );
    } else {
      return xa_fncap_scan_loop(rem, funs, st0, effctx);
    }
  } else if (al_equal(kind, int64_t{7})) {
    const auto a0 = al_head(args);
    if (al_is_null(al_tail(args)) &&
      al_is_pair(a0) &&
      al_is_sym(al_head(a0)) &&
      al_equal(al_str(al_head(a0)), "__xa_par_vec")) {
      const auto pr = xa_fncap_scan_par_vec(
        al_tail(a0),
        kind,
        bnd,
        funs,
        al_nth(int64_t{0}, effctx),
        st0,
        rem
      );
      return xa_fncap_scan_loop(al_tail(pr), funs, al_head(pr), effctx);
    } else {
      return xa_fncap_scan_loop(
        xa_push_exprs_with(nbd, rem, args),
        funs,
        xa_fncap_st_pmaplam(st0, bnd, al_list(al_list(al_sym("funcall"), nullptr))),
        effctx
      );
    }
  } else if (al_equal(kind, int64_t{5})) {
    const auto rest1 = al_tail(args);
    if (al_is_pair(rest1)) {
      const auto sr0 = xa_push_exprs_with(nbd, rem, al_tail(rest1));
      const auto p0 = xa_fncap_scan_pure_arg(
        al_head(args),
        kind,
        bnd,
        funs,
        al_nth(int64_t{0}, effctx),
        st0,
        sr0
      );
      const auto p1 = xa_fncap_scan_pure_arg(
        al_head(rest1),
        kind,
        bnd,
        funs,
        al_nth(int64_t{0}, effctx),
        al_head(p0),
        al_tail(p0)
      );
      return xa_fncap_scan_loop(al_tail(p1), funs, al_head(p1), effctx);
    } else {
      const auto p0 = xa_fncap_scan_pure_arg(
        al_head(args),
        kind,
        bnd,
        funs,
        al_nth(int64_t{0}, effctx),
        st0,
        rem
      );
      return xa_fncap_scan_loop(al_tail(p0), funs, al_head(p0), effctx);
    }
  } else if (al_truthy(xa_fncap_pure_worker_kind_p(kind))) {
    const auto sr0 = xa_push_exprs_with(nbd, rem, al_tail(args));
    const auto p0 = xa_fncap_scan_pure_arg(
      al_head(args),
      kind,
      bnd,
      funs,
      al_nth(int64_t{0}, effctx),
      st0,
      sr0
    );
    return xa_fncap_scan_loop(al_tail(p0), funs, al_head(p0), effctx);
  } else {
    const auto targ = al_head(args);
    const auto sr = xa_push_exprs_with(nbd, rem, al_tail(args));
    if (al_is_sym(targ) && (!(al_is_null(xa_fncap_bnd_peff(al_str(targ), bnd))))) {
      const auto pe = xa_fncap_bnd_peff(al_str(targ), bnd);
      [[maybe_unused]] const auto _evok = xa_fncap_chk_evars_decl(
        al_nth(int64_t{2}, pe),
        al_nth(int64_t{2}, effctx),
        al_nth(int64_t{1}, effctx),
        al_cat("calling ", al_str(targ))
      );
      return xa_fncap_scan_loop(
        sr,
        funs,
        xa_fncap_st_evars(xa_fncap_st_mask(st0, al_nth(int64_t{1}, pe)), al_nth(int64_t{2}, pe)),
        effctx
      );
    } else if (al_is_sym(targ) && al_is_null(xa_sb_has_p(al_str(targ), bnd))) {
      const auto tn = al_str(targ);
      if (al_truthy(xa_sb_has_p(tn, funs))) {
        return xa_fncap_scan_loop(
          sr,
          funs,
          xa_fncap_st_callee(
            al_if(al_truthy(xa_fncap_fn_nom_evars_p(tn, al_nth(int64_t{0}, effctx))), [&]() { return xa_fncap_st_ind(st0); }, [&]() { return st0; }),
            tn
          ),
          effctx
        );
      } else {
        const auto ext_p = xa_extern_c_p(tn, al_nth(int64_t{0}, effctx));
        const auto rc = al_if(al_truthy(ext_p), [&]() { return "ffi"; }, [&]() { return xa_op_required_cap(tn); });
        const auto thk = al_if(al_truthy(ext_p), [&]() { return nullptr; }, [&]() { return xa_fncap_ho_kind(tn); });
        if (!al_is_null(rc)) {
          if (al_equal(thk, int64_t{2})) {
            throw std::runtime_error(al_str("Capability error: indirect pmap call cannot verify worker purity"));
          } else {
            const auto st1 = xa_fncap_st_cap(st0, rc);
            const auto st2 = al_if((al_truthy(ext_p) || (!al_is_null(thk))), [&]() { return xa_fncap_st_ind(st1); }, [&]() { return st1; });
            return xa_fncap_scan_loop(sr, funs, st2, effctx);
          }
        } else if (al_equal(thk, int64_t{4}) ||
          al_equal(thk, int64_t{5}) ||
          al_equal(thk, int64_t{6}) ||
          al_equal(thk, int64_t{7})) {
          throw std::runtime_error(al_str(al_cat("Capability error: ", al_cat(tn, " cannot be used as first-class value (worker purity requires direct call)"))));
        } else if ((!al_is_null(thk)) || al_is_null(xa_builtin_info(tn))) {
          return xa_fncap_scan_loop(sr, funs, xa_fncap_st_ind(st0), effctx);
        } else {
          return xa_fncap_scan_loop(sr, funs, st0, effctx);
        }
      }
    } else if (al_truthy(xa_fncap_is_inline_lam_p(targ))) {
      const auto lh = xa_parse_lambda_hdr(al_tail(targ));
      [[maybe_unused]] const auto _lhok = xa_chk_lam_hdr_types(lh);
      const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), bnd);
      const auto lbody = al_nth(int64_t{4}, lh);
      const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st0); }, [&]() { return st0; });
      const auto st2 = xa_fncap_st_uniq_bit(
        st1,
        [&]() -> AlVal {
          if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
            al_truthy(al_nth(int64_t{2}, lh))) {
            return int64_t{10};
          } else {
            return int64_t{8};
          }
        }()
      );
      return xa_fncap_scan_loop(xa_push_exprs_with(nbnd, sr, lbody), funs, st2, effctx);
    } else {
      return xa_fncap_scan_loop(
        al_cons(al_cons(targ, nbd), sr),
        funs,
        [&]() -> AlVal {
          if (al_equal(kind, int64_t{3}) &&
            al_is_null(xa_nth_safe(int64_t{3}, effctx)) &&
            al_truthy(xa_fncap_eff_tracked_ctx_p(targ, bnd, effctx))) {
            return xa_fncap_st_ind_tracked(st0);
          } else {
            return xa_fncap_st_ind(st0);
          }
        }(),
        effctx
      );
    }
  }
}

/// Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
/// container constructor in an effect-checked position first so its elements are checked one by one.
[[nodiscard]] AlVal xa_fncap_scan_eff_args(auto callee, auto args, auto idx, auto eps, auto bnd, auto funs, auto stypes, auto notc, auto st, auto sr) {
  const auto ex = xa_fncap_expand_eff_args(args, idx, eps, bnd, nullptr, nullptr, idx);
  return xa_fncap_scan_eff_args_loop(
    callee,
    al_head(ex),
    idx,
    al_tail(ex),
    bnd,
    funs,
    stypes,
    notc,
    st,
    sr
  );
}

/// Expands an inline container constructor sitting in an effect-checked argument position into its own
/// elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
/// tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
/// elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
/// passed through unchanged.
[[nodiscard]] AlVal xa_fncap_expand_eff_args(auto args, auto idx, auto eps, auto bnd, auto aacc, auto eacc, auto nidx) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(aacc), eacc);
  } else {
    const auto a = al_head(args);
    const auto pe = xa_fncap_eff_param_at(idx, eps);
    const auto sp = al_if(al_is_null(pe), [&]() { return nullptr; }, [&]() { return xa_fncap_cont_split(a, bnd); });
    if (!al_is_null(sp)) {
      const auto es = al_head(sp);
      const auto os = al_tail(sp);
      const auto ne = xa_list_len(es);
      return xa_fncap_expand_eff_args(
        al_tail(args),
        (idx + int64_t{1}),
        eps,
        bnd,
        xa_rev_prepend(os, xa_rev_prepend(es, aacc)),
        xa_fncap_all_eff_eps(es, nidx, pe, eacc),
        (nidx + (ne + xa_list_len(os)))
      );
    } else {
      return xa_fncap_expand_eff_args(
        al_tail(args),
        (idx + int64_t{1}),
        eps,
        bnd,
        al_cons(a, aacc),
        al_if(al_is_null(pe), [&]() { return eacc; }, [&]() { return al_cons(al_cons(nidx, pe), eacc); }),
        (nidx + int64_t{1})
      );
    }
  }
}

/// Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal
[[nodiscard]] AlVal xa_fncap_scan_eff_args_loop(auto callee, auto args, auto idx, auto eps, auto bnd, auto funs, auto stypes, auto notc, auto st, auto sr) {
  if (al_is_null(args)) {
    return al_cons(st, sr);
  } else {
    const auto a = al_head(args);
    const auto pe = xa_fncap_eff_param_at(idx, eps);
    if (al_is_null(pe)) {
      return xa_fncap_scan_eff_args_loop(
        callee,
        al_tail(args),
        (idx + int64_t{1}),
        eps,
        bnd,
        funs,
        stypes,
        notc,
        st,
        al_cons(al_cons(a, bnd), sr)
      );
    } else {
      const auto emask = al_nth(int64_t{1}, pe);
      const auto eevars = al_nth(int64_t{2}, pe);
      const auto ecnt = xa_nth_safe(int64_t{3}, pe);
      if (al_is_null(a) || al_is_int(a) || al_is_str(a)) {
        return xa_fncap_scan_eff_args_loop(
          callee,
          al_tail(args),
          (idx + int64_t{1}),
          eps,
          bnd,
          funs,
          stypes,
          notc,
          st,
          sr
        );
      } else if (al_truthy(xa_fncap_is_inline_lam_p(a))) {
        const auto lh = xa_parse_lambda_hdr(al_tail(a));
        [[maybe_unused]] const auto _lhok = xa_chk_lam_hdr_types(lh);
        const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), bnd);
        const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st); }, [&]() { return st; });
        const auto st2 = [&]() -> AlVal {
          if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
            al_truthy(al_nth(int64_t{2}, lh))) {
            return xa_fncap_st_uniq_bit(st1, int64_t{2});
          } else {
            return st1;
          }
        }();
        const auto st3 = xa_fncap_st_targ(
          st2,
          al_list(
            callee,
            emask,
            eevars,
            al_sym("lam"),
            al_list(nbnd, al_nth(int64_t{4}, lh)),
            ecnt
          )
        );
        return xa_fncap_scan_eff_args_loop(
          callee,
          al_tail(args),
          (idx + int64_t{1}),
          eps,
          bnd,
          funs,
          stypes,
          notc,
          st3,
          sr
        );
      } else if (al_is_sym(a) && (!(al_is_null(xa_fncap_bnd_peff(al_str(a), bnd))))) {
        const auto st1 = xa_fncap_st_targ(
          st,
          al_list(callee, emask, eevars, al_sym("peff"), xa_fncap_bnd_peff(al_str(a), bnd), ecnt)
        );
        return xa_fncap_scan_eff_args_loop(
          callee,
          al_tail(args),
          (idx + int64_t{1}),
          eps,
          bnd,
          funs,
          stypes,
          notc,
          st1,
          sr
        );
      } else if (al_is_sym(a) && al_is_null(xa_sb_has_p(al_str(a), bnd))) {
        const auto sn = al_str(a);
        if (al_truthy(xa_sb_has_p(sn, funs))) {
          return xa_fncap_scan_eff_args_loop(
            callee,
            al_tail(args),
            (idx + int64_t{1}),
            eps,
            bnd,
            funs,
            stypes,
            notc,
            [&]() -> AlVal {
              if (!(al_is_null(xa_fncap_callee_eff_params(sn, stypes)))) {
                return xa_fncap_st_targ(
                  xa_fncap_st_callee(xa_fncap_st_ind(st), sn),
                  al_list(callee, emask, eevars, al_sym("dyn"), nullptr, ecnt)
                );
              } else if ((!al_is_null(stypes)) &&
                (!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", sn), stypes))))) {
                return xa_fncap_st_targ(
                  xa_fncap_st_ind(st),
                  al_list(callee, emask, eevars, al_sym("dyn"), nullptr, ecnt)
                );
              } else {
                return xa_fncap_st_targ(st, al_list(callee, emask, eevars, al_sym("fn"), sn, ecnt));
              }
            }(),
            sr
          );
        } else if (!al_is_null(xa_builtin_info(xa_bi_name(sn)))) {
          const auto ext_p = xa_extern_c_p(sn, stypes);
          const auto rc = al_if(al_truthy(ext_p), [&]() { return "ffi"; }, [&]() { return xa_op_required_cap(sn); });
          const auto thk = al_if(al_truthy(ext_p), [&]() { return nullptr; }, [&]() { return xa_fncap_ho_kind(sn); });
          const auto bm = al_if(al_is_null(rc), [&]() { return int64_t{0}; }, [&]() { return xa_cap_one_mask(rc); });
          if (al_equal(thk, int64_t{2}) ||
            al_equal(thk, int64_t{4}) ||
            al_equal(thk, int64_t{5}) ||
            al_equal(thk, int64_t{6}) ||
            al_equal(thk, int64_t{7})) {
            throw std::runtime_error(al_str(al_cat("Capability error: ", al_cat(sn, " cannot be used as first-class value (worker purity requires direct call)"))));
          } else if (!al_is_null(thk)) {
            return xa_fncap_scan_eff_args_loop(
              callee,
              al_tail(args),
              (idx + int64_t{1}),
              eps,
              bnd,
              funs,
              stypes,
              notc,
              xa_fncap_st_targ(
                xa_fncap_st_mask(xa_fncap_st_ind(st), bm),
                al_list(callee, emask, eevars, al_sym("dyn"), nullptr, ecnt)
              ),
              sr
            );
          } else {
            return xa_fncap_scan_eff_args_loop(
              callee,
              al_tail(args),
              (idx + int64_t{1}),
              eps,
              bnd,
              funs,
              stypes,
              notc,
              xa_fncap_st_targ(
                st,
                al_list(callee, emask, eevars, al_sym("bi"), al_cons(sn, bm), ecnt)
              ),
              sr
            );
          }
        } else {
          return xa_fncap_scan_eff_args_loop(
            callee,
            al_tail(args),
            (idx + int64_t{1}),
            eps,
            bnd,
            funs,
            stypes,
            notc,
            xa_fncap_st_targ(
              xa_fncap_st_ind(st),
              al_list(callee, emask, eevars, al_sym("dyn"), nullptr, ecnt)
            ),
            al_cons(al_cons(a, bnd), sr)
          );
        }
      } else {
        return xa_fncap_scan_eff_args_loop(
          callee,
          al_tail(args),
          (idx + int64_t{1}),
          eps,
          bnd,
          funs,
          stypes,
          notc,
          xa_fncap_st_targ(
            al_if((al_is_null(notc) && al_truthy(xa_fncap_eff_tracked_p(a, bnd, stypes, int64_t{0}))), [&]() { return xa_fncap_st_ind_tracked(st); }, [&]() { return xa_fncap_st_ind(st); }),
            al_list(callee, emask, eevars, al_sym("dyn"), nullptr, ecnt)
          ),
          al_cons(al_cons(a, bnd), sr)
        );
      }
    }
  }
}

/// Classifies an inline container constructor argument whose elements land in a parameter whose element
/// type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
/// a `put`/`map-put` insertion (only the value is), `0` for anything else.
[[nodiscard]] AlVal xa_fncap_cont_kind(auto a, auto bnd) {
  if (al_is_null(al_is_pair(a)) ||
    al_is_null(al_is_sym(al_head(a))) ||
    al_is_null(xa_proper_list_p(a)) ||
    al_is_null(al_is_pair(al_tail(a))) ||
    (!(al_is_null(xa_sb_has_p(al_str(al_head(a)), bnd))))) {
    return int64_t{0};
  } else {
    const auto bn = xa_bi_name(al_str(al_head(a)));
    if (al_truthy(xa_str_in(bn, "list", "vec", "__xa_vec_lit"))) {
      return int64_t{1};
    } else if (al_truthy(xa_str_in(bn, "put", "map-put")) &&
      al_equal(xa_list_len(al_tail(a)), int64_t{3})) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  }
}

/// Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
/// `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
/// each element is checked against that effect instead of counting as an unconstrained escape.
[[nodiscard]] AlVal xa_fncap_container_ctor_p(auto a, auto bnd) {
  return (xa_fncap_cont_kind(a, bnd) > int64_t{0});
}

/// Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`.
[[nodiscard]] AlVal xa_fncap_cont_items(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_fncap_cont_items(al_tail(xs), al_cons(al_cons(al_head(xs), true), acc));
  }
}

/// Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
/// candidate becomes an element unless it is itself a container, in which case its own parts are queued.
/// `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
/// which leaves the argument opaque exactly as before this expansion existed.
[[nodiscard]] AlVal xa_fncap_cont_split_loop(auto stk, auto bnd, auto elems, auto others, auto n) {
  if (al_is_null(stk)) {
    return al_cons(al_reverse(elems), al_reverse(others));
  } else if (n > int64_t{512}) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto rem = al_tail(stk);
    const auto k = xa_fncap_cont_kind(x, bnd);
    if (al_equal(k, int64_t{1})) {
      return xa_fncap_cont_split_loop(
        xa_append_fast(xa_fncap_cont_items(al_tail(x), nullptr), rem),
        bnd,
        elems,
        others,
        (n + int64_t{1})
      );
    } else if (al_equal(k, int64_t{2})) {
      const auto as = al_tail(x);
      return xa_fncap_cont_split_loop(
        al_cons(al_cons(al_nth(int64_t{0}, as), nullptr), al_cons(al_cons(al_nth(int64_t{1}, as), nullptr), al_cons(al_cons(al_nth(int64_t{2}, as), true), rem))),
        bnd,
        elems,
        others,
        (n + int64_t{1})
      );
    } else if (al_is_null(al_tail(it))) {
      return xa_fncap_cont_split_loop(rem, bnd, elems, al_cons(x, others), (n + int64_t{1}));
    } else {
      return xa_fncap_cont_split_loop(rem, bnd, al_cons(x, elems), others, (n + int64_t{1}));
    }
  }
}

/// Splits a container-constructor argument into the element expressions that inherit the parameter's
/// element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
/// containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
/// Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
[[nodiscard]] AlVal xa_fncap_cont_split(auto a, auto bnd) {
  if (al_is_null(xa_fncap_container_ctor_p(a, bnd))) {
    return nullptr;
  } else {
    return xa_fncap_cont_split_loop(al_list(al_cons(a, true)), bnd, nullptr, nullptr, int64_t{0});
  }
}

/// Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
/// carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
/// module-wide laundering check can tell a closure built into a container from one passed directly.
[[nodiscard]] AlVal xa_fncap_all_eff_eps(auto xs, auto idx, auto pe, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_fncap_all_eff_eps(
      al_tail(xs),
      (idx + int64_t{1}),
      pe,
      al_cons(al_cons(idx, al_list("eff", al_nth(int64_t{1}, pe), al_nth(int64_t{2}, pe), "cont")), acc)
    );
  }
}

/// Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
/// effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
[[nodiscard]] AlVal xa_fncap_cb_target(auto args, auto bnd, auto funs, auto stypes) {
  if (al_is_pair(args) &&
    al_is_sym(al_head(args)) &&
    (!al_is_null(al_head(args))) &&
    al_is_null(xa_sb_has_p(al_str(al_head(args)), bnd))) {
    const auto tn = al_str(al_head(args));
    if (al_truthy(xa_sb_has_p(tn, funs))) {
      const auto eps = xa_fncap_callee_eff_params(tn, stypes);
      if (al_is_null(eps)) {
        return nullptr;
      } else {
        return al_cons(tn, eps);
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
/// (the ones an `apply`/`spawn` feeds from a runtime list).
[[nodiscard]] AlVal xa_fncap_dyn_eff_params(auto callee, auto eps, auto from, auto st) {
  if (al_is_null(eps)) {
    return st;
  } else if (al_head(al_head(eps)) >= from) {
    const auto pe = al_tail(al_head(eps));
    return xa_fncap_dyn_eff_params(
      callee,
      al_tail(eps),
      from,
      xa_fncap_st_targ(
        xa_fncap_st_ind(st),
        al_list(callee, al_nth(int64_t{1}, pe), al_nth(int64_t{2}, pe), al_sym("dyn"), nullptr)
      )
    );
  } else {
    return xa_fncap_dyn_eff_params(callee, al_tail(eps), from, st);
  }
}

/// Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
/// callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
[[nodiscard]] AlVal xa_fncap_scan_ho_cb(auto bn, auto cbt, auto args, auto bnd, auto rem, auto funs, auto st, auto effctx) {
  const auto tn = al_head(cbt);
  const auto eps = al_tail(cbt);
  const auto rest = al_tail(args);
  const auto nrest = xa_list_len(rest);
  const auto abnd = xa_fncap_noret(bnd, effctx);
  const auto npos = [&]() -> AlVal {
    if (al_equal(bn, "funcall")) {
      return nrest;
    } else if (al_equal(bn, "apply") && (nrest > int64_t{0})) {
      return (nrest - int64_t{1});
    } else {
      return int64_t{0};
    }
  }();
  const auto td = xa_take_drop(rest, npos, nullptr);
  const auto pr = xa_fncap_scan_eff_args(
    tn,
    al_head(td),
    int64_t{0},
    eps,
    abnd,
    funs,
    al_nth(int64_t{0}, effctx),
    xa_nth_safe(int64_t{3}, effctx),
    xa_fncap_st_callee(st, tn),
    xa_push_exprs_with(abnd, rem, al_tail(td))
  );
  const auto st1 = al_if(al_equal(bn, "funcall"), [&]() { return al_head(pr); }, [&]() { return xa_fncap_dyn_eff_params(tn, eps, npos, al_head(pr)); });
  const auto st2 = al_if(al_truthy(xa_fncap_fn_nom_evars_p(tn, al_nth(int64_t{0}, effctx))), [&]() { return xa_fncap_st_ind(st1); }, [&]() { return st1; });
  return xa_fncap_scan_loop(al_tail(pr), funs, st2, effctx);
}

/// Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
/// skipping inert literals (numbers, strings, `nil`, `t`, floats).
[[nodiscard]] AlVal xa_fncap_push_exprs(auto bnd, auto acc, auto xs) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xa_fncap_push_exprs(
      bnd,
      al_if((al_is_pair(x) || al_is_sym(x)), [&]() { return al_cons(al_cons(x, bnd), acc); }, [&]() { return acc; }),
      al_tail(xs)
    );
  }
}

/// Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`.
[[nodiscard]] AlVal xa_fncap_mark_uq_name(auto st, auto nm, auto effctx) {
  const auto idx = xa_nth_safe(int64_t{6}, effctx);
  if (al_is_null(idx) || (al_len(idx) < int64_t{5})) {
    return st;
  } else {
    const auto up = al_at_c<4>(idx);
    if (al_is_null(up)) {
      return st;
    } else if (al_has(al_head(up), nm)) {
      return xa_fncap_st_uniq_bit(st, int64_t{16});
    } else if (al_truthy(xa_str_has_upper_p(nm, int64_t{0}, al_len(nm))) &&
      al_has(al_tail(up), al_string_downcase(nm))) {
      return xa_fncap_st_uniq_bit(st, int64_t{16});
    } else {
      return st;
    }
  }
}

/// True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`.
[[nodiscard]] AlVal xa_fncap_names_in_up_p(auto nms, auto up) {
  if (al_is_null(nms)) {
    return nullptr;
  } else {
    const auto nm = al_head(nms);
    if (al_has(al_head(up), nm) ||
      (al_truthy(xa_str_has_upper_p(nm, int64_t{0}, al_len(nm))) &&
        al_has(al_tail(up), al_string_downcase(nm)))) {
      return true;
    } else {
      return xa_fncap_names_in_up_p(al_tail(nms), up);
    }
  }
}

/// True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`.
[[nodiscard]] AlVal xa_fncap_targs_in_up_p(auto stk, auto up) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ta = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    if (al_eq(kind, al_sym("fn"))) {
      if (al_has(al_head(up), aval) ||
        (al_truthy(xa_str_has_upper_p(aval, int64_t{0}, al_len(aval))) &&
          al_has(al_tail(up), al_string_downcase(aval)))) {
        return true;
      } else {
        return xa_fncap_targs_in_up_p(rem, up);
      }
    } else if (al_eq(kind, al_sym("lamrec"))) {
      return xa_fncap_targs_in_up_p(xa_append_fast(al_nth(int64_t{9}, aval), rem), up);
    } else {
      return xa_fncap_targs_in_up_p(rem, up);
    }
  }
}

/// Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning.
[[nodiscard]] AlVal xa_fncap_build_upstr_loop(auto ks, auto utbl, auto em, auto lm) {
  if (al_is_null(ks)) {
    if (al_len(em) == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(em, lm);
    }
  } else {
    const auto fn = al_head(ks);
    const auto uhit = xa_sb_get_val(fn, utbl);
    if (al_is_pair(uhit) && (!al_is_null(al_head(uhit)))) {
      return xa_fncap_build_upstr_loop(
        al_tail(ks),
        utbl,
        al_put(em, fn, true),
        al_put(lm, al_string_downcase(fn), true)
      );
    } else {
      return xa_fncap_build_upstr_loop(al_tail(ks), utbl, em, lm);
    }
  }
}

/// Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys).
[[nodiscard]] AlVal xa_fncap_build_upstr(auto utbl) {
  if (al_is_null(utbl)) {
    return nullptr;
  } else {
    const auto pfns = xa_sb_get_val(" ?uq_pfns", utbl);
    if (!al_is_null(pfns)) {
      return xa_fncap_build_upstr_loop(pfns, utbl, AlMap{}, AlMap{});
    } else {
      return xa_fncap_build_upstr_loop(al_map_keys(utbl), utbl, AlMap{}, AlMap{});
    }
  }
}

/// True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
/// references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
[[nodiscard]] AlVal xa_fncap_rec_needs_uq_p(auto rec1, auto fidx) {
  const auto h = al_nth(int64_t{9}, rec1);
  if (!((h & int64_t{17}) == int64_t{0})) {
    return true;
  } else if (al_is_null(fidx) || (al_len(fidx) < int64_t{5}) || al_is_null(al_at_c<4>(fidx))) {
    return nullptr;
  } else {
    const auto up = al_at_c<4>(fidx);
    return al_or(
      xa_fncap_names_in_up_p(al_nth(int64_t{2}, rec1), up),
      [&]() -> AlVal {
        return al_or(
          xa_fncap_names_in_up_p(al_nth(int64_t{6}, rec1), up),
          [&]() -> AlVal {
            return al_and(
              (!(al_is_null(al_nth(int64_t{10}, rec1)))),
              [&]() -> AlVal {
                return xa_fncap_targs_in_up_p(al_nth(int64_t{10}, rec1), up);
              }
            );
          }
        );
      }
    );
  }
}

/// Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
/// `extern-c` calls, local effect variables, and callee typed-effect arguments.
[[nodiscard]] AlVal xa_fncap_scan_call(auto hn, auto args, auto bnd, auto rem, auto funs, auto st, auto effctx) {
  const auto abnd = al_if((al_is_null(xa_nth_safe(int64_t{4}, effctx)) || al_truthy(xa_fncap_ret_ctor_p(hn, bnd))), [&]() { return bnd; }, [&]() { return xa_fncap_noret(bnd, effctx); });
  const auto s1 = xa_fncap_push_exprs(abnd, rem, args);
  const auto st0 = xa_fncap_mark_uq_name(st, hn, effctx);
  const auto st_2 = al_if((al_equal(hn, "vec-make") || al_equal(hn, "__xa_b_vec-make")), [&]() { return xa_fncap_st_uniq_bit(st0, int64_t{16}); }, [&]() { return st0; });
  if ((al_equal(hn, "__xa_b_xa-try") ||
      (al_equal(hn, "xa-try") &&
        al_is_null(xa_sb_has_p(hn, bnd)) &&
        al_is_null(xa_sb_get_val(hn, funs)) &&
        al_is_null(xa_extern_c_p(hn, al_nth(int64_t{0}, effctx))))) &&
    al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_truthy(xa_fncap_is_inline_lam_p(al_head(args))) &&
    al_is_pair(al_head(al_tail(al_head(args))))) {
    throw std::runtime_error(al_str(al_cat("Type error: xa-try expects a 0-argument thunk, got ", al_cat(al_str(xa_list_len(al_head(al_tail(al_head(args))))), "-arg lambda"))));
  } else if (al_equal(hn, "__xa_par_run") || al_equal(hn, "__xa_future")) {
    return xa_fncap_scan_ho(xa_fncap_ho_kind(hn), args, bnd, rem, funs, st_2, effctx);
  } else if (al_equal(hn, "__xa_par_vec") || al_equal(hn, "__xa_par_ref")) {
    return xa_fncap_scan_loop(s1, funs, st_2, effctx);
  } else {
    const auto bh = xa_avl_get(hn, bnd);
    if (!al_is_null(bh)) {
      const auto bv = al_tail(bh);
      if (al_is_pair(bv) && al_equal(al_head(bv), "eff") && al_is_null(xa_nth_safe(int64_t{3}, bv))) {
        [[maybe_unused]] const auto _evok = xa_fncap_chk_evars_decl(
          al_nth(int64_t{2}, bv),
          al_nth(int64_t{2}, effctx),
          al_nth(int64_t{1}, effctx),
          al_cat("calling ", hn)
        );
        const auto st1 = xa_fncap_st_evars(
          xa_fncap_st_mask(st_2, al_nth(int64_t{1}, bv)),
          al_nth(int64_t{2}, bv)
        );
        return xa_fncap_scan_loop(s1, funs, st1, effctx);
      } else if (al_eq(bv, al_sym("local-lam"))) {
        return xa_fncap_scan_loop(s1, funs, st_2, effctx);
      } else {
        return xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx);
      }
    } else if (al_truthy(xa_extern_c_p(hn, al_nth(int64_t{0}, effctx)))) {
      return xa_fncap_scan_loop(s1, funs, xa_fncap_st_cap(st_2, "ffi"), effctx);
    } else {
      const auto frec = xa_sb_get_val(hn, funs);
      if (!al_is_null(frec)) {
        if (xa_list_len(args) == al_nth(int64_t{1}, frec)) {
          const auto st1 = xa_fncap_st_callee(st_2, hn);
          const auto idx = xa_nth_safe(int64_t{6}, effctx);
          const auto eps = [&]() -> AlVal {
            if (!al_is_null(idx)) {
              const auto epm = al_at_c<2>(idx);
              if (al_is_null(epm)) {
                return nullptr;
              } else {
                return al_get(epm, hn);
              }
            } else {
              return xa_fncap_callee_eff_params(hn, al_nth(int64_t{0}, effctx));
            }
          }();
          if (al_is_null(eps)) {
            return xa_fncap_scan_loop(s1, funs, st1, effctx);
          } else {
            const auto pr = xa_fncap_scan_eff_args(
              hn,
              args,
              int64_t{0},
              eps,
              abnd,
              funs,
              al_nth(int64_t{0}, effctx),
              xa_nth_safe(int64_t{3}, effctx),
              st1,
              rem
            );
            return xa_fncap_scan_loop(al_tail(pr), funs, al_head(pr), effctx);
          }
        } else {
          return xa_fncap_scan_loop(s1, funs, xa_fncap_st_ind(st_2), effctx);
        }
      } else {
        const auto hk = xa_fncap_ho_kind(hn);
        const auto cbt = al_if((al_equal(hk, int64_t{0}) || al_equal(hk, int64_t{3})), [&]() { return xa_fncap_cb_target(args, bnd, funs, al_nth(int64_t{0}, effctx)); }, [&]() { return nullptr; });
        if (!al_is_null(cbt)) {
          return xa_fncap_scan_ho_cb(
            xa_bi_name(hn),
            cbt,
            args,
            bnd,
            rem,
            funs,
            xa_fncap_st_cap(st_2, xa_fncap_ho_req(hk)),
            effctx
          );
        } else if (!al_is_null(hk)) {
          return xa_fncap_scan_ho(hk, args, bnd, rem, funs, st_2, effctx);
        } else {
          const auto bn = xa_bi_name(hn);
          const auto s2 = [&]() -> AlVal {
            if ((al_equal(bn, "null") || al_equal(bn, "not") || al_equal(bn, "functionp")) &&
              al_is_pair(args) &&
              al_is_null(al_tail(args)) &&
              al_is_sym(al_head(args)) &&
              al_truthy(xa_sb_has_p(" ?has_eff_bnd", bnd)) &&
              (!(al_is_null(xa_fncap_bnd_peff(al_str(al_head(args)), bnd))))) {
              return rem;
            } else {
              return s1;
            }
          }();
          return xa_fncap_scan_loop(
            s2,
            funs,
            xa_fncap_st_cap(st_2, xa_op_call_required_cap(hn, args)),
            effctx
          );
        }
      }
    }
  }
}

/// Tests whether symbol name `nm` appears in a list of binding symbols `syms`.
[[nodiscard]] AlVal xa_fncap_sym_in_list_p(auto nm, auto syms) {
  if (al_is_null(syms)) {
    return nullptr;
  } else if (al_is_sym(al_head(syms)) && al_equal(al_str(al_head(syms)), nm)) {
    return true;
  } else {
    return xa_fncap_sym_in_list_p(nm, al_tail(syms));
  }
}

/// Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders.
[[nodiscard]] AlVal xa_fncap_dup_bnd_p(auto nm, auto bnds, auto cnt) {
  if (al_is_null(al_is_pair(bnds))) {
    return (cnt > int64_t{1});
  } else if (al_is_pair(al_head(bnds)) &&
    al_is_sym(xa_mac_bnd_var(al_head(bnds))) &&
    al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), nm)) {
    return xa_fncap_dup_bnd_p(nm, al_tail(bnds), (cnt + int64_t{1}));
  } else {
    return xa_fncap_dup_bnd_p(nm, al_tail(bnds), cnt);
  }
}

/// Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation.
[[nodiscard]] AlVal xa_fncap_lam_has_eff_param_p(auto rawps) {
  if (al_is_null(al_is_pair(rawps))) {
    return nullptr;
  } else if (al_is_pair(al_head(rawps)) &&
    al_is_pair(al_tail(al_head(rawps))) &&
    (!(al_is_null(xa_fncap_rawt_fn_eff(al_nth(int64_t{1}, al_head(rawps))))))) {
    return true;
  } else {
    return xa_fncap_lam_has_eff_param_p(al_tail(rawps));
  }
}

/// Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries.
[[nodiscard]] AlVal xa_fncap_direct_push_let_rhss(auto bnds, auto in_lam, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_sym("bad");
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
      return al_sym("bad");
    } else {
      return xa_fncap_direct_push_let_rhss(
        al_tail(bnds),
        in_lam,
        al_cons(al_cons(al_nth(int64_t{1}, b), in_lam), stk)
      );
    }
  }
}

/// Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists.
[[nodiscard]] AlVal xa_fncap_direct_let_shadows_p(auto bnds, auto nm) {
  if (al_is_null(bnds)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_sym("bad");
  } else if (al_is_null(al_is_pair(al_head(bnds))) ||
    al_is_null(al_is_sym(xa_mac_bnd_var(al_head(bnds))))) {
    return al_sym("bad");
  } else if (al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), nm)) {
    return true;
  } else {
    return xa_fncap_direct_let_shadows_p(al_tail(bnds), nm);
  }
}

/// Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack.
[[nodiscard]] AlVal xa_fncap_direct_push_letstar(auto bnds, auto body, auto nm, auto in_lam, auto stk) {
  if (al_is_null(bnds)) {
    return xa_push_exprs_with(in_lam, stk, body);
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_sym("bad");
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) ||
      al_is_null(al_is_pair(al_tail(b))) ||
      al_is_null(al_is_sym(xa_mac_bnd_var(b)))) {
      return al_sym("bad");
    } else {
      const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), in_lam), stk);
      if (al_equal(al_str(xa_mac_bnd_var(b)), nm)) {
        return s1;
      } else {
        return xa_fncap_direct_push_letstar(al_tail(bnds), body, nm, in_lam, s1);
      }
    }
  }
}

/// Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
[[nodiscard]] AlVal xa_fncap_direct_push_cond(auto cls, auto in_lam, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else if (al_is_null(al_is_pair(cls)) ||
    al_is_null(al_is_pair(al_head(cls))) ||
    al_is_null(xa_proper_list_p(al_head(cls)))) {
    return al_sym("bad");
  } else {
    return xa_fncap_direct_push_cond(
      al_tail(cls),
      in_lam,
      xa_push_exprs_with(in_lam, stk, al_head(cls))
    );
  }
}

/// Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
[[nodiscard]] AlVal xa_fncap_direct_push_case(auto cls, auto in_lam, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else if (al_is_null(al_is_pair(cls)) ||
    al_is_null(al_is_pair(al_head(cls))) ||
    al_is_null(xa_proper_list_p(al_head(cls)))) {
    return al_sym("bad");
  } else {
    return xa_fncap_direct_push_case(
      al_tail(cls),
      in_lam,
      xa_push_exprs_with(in_lam, stk, al_tail(al_head(cls)))
    );
  }
}

/// Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
/// and never referenced outside direct same-level call head position `(nm arg ...)`.
[[nodiscard]] AlVal xa_fncap_var_direct_loop(auto stk, auto nm) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(it);
    const auto in_lam = al_tail(it);
    if (al_is_sym(expr)) {
      if (al_equal(al_str(expr), nm)) {
        return nullptr;
      } else {
        return xa_fncap_var_direct_loop(rem, nm);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_fncap_var_direct_loop(rem, nm);
    } else if (al_is_null(xa_proper_list_p(expr))) {
      return nullptr;
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, expr), nm);
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_fncap_var_direct_loop(rem, nm);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return nullptr;
          } else {
            const auto s1 = xa_fncap_direct_push_let_rhss(al_head(args), in_lam, rem);
            const auto sh = xa_fncap_direct_let_shadows_p(al_head(args), nm);
            if (al_eq(s1, al_sym("bad")) || al_eq(sh, al_sym("bad"))) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(
                al_if(al_truthy(sh), [&]() { return s1; }, [&]() { return xa_push_exprs_with(in_lam, s1, al_tail(args)); }),
                nm
              );
            }
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return nullptr;
          } else {
            const auto s1 = xa_fncap_direct_push_letstar(al_head(args), al_tail(args), nm, in_lam, rem);
            if (al_eq(s1, al_sym("bad"))) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(s1, nm);
            }
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args)))) ||
            al_is_null(xa_proper_list_p(al_head(args)))) {
            return nullptr;
          } else {
            const auto sh = xa_fncap_sym_in_list_p(nm, xa_pure_param_names(al_head(args), nullptr));
            const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), in_lam), al_if(al_truthy(sh), [&]() { return rem; }, [&]() { return xa_push_exprs_with(in_lam, rem, al_tail(al_tail(args))); }));
            return xa_fncap_var_direct_loop(s1, nm);
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args))) {
            return nullptr;
          } else {
            const auto lh = xa_parse_lambda_hdr(args);
            if (al_truthy(xa_fncap_sym_in_list_p(nm, al_nth(int64_t{1}, lh)))) {
              return xa_fncap_var_direct_loop(rem, nm);
            } else {
              return xa_fncap_var_direct_loop(xa_push_exprs_with(true, rem, al_nth(int64_t{4}, lh)), nm);
            }
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          const auto s1 = xa_fncap_direct_push_cond(args, in_lam, rem);
          if (al_eq(s1, al_sym("bad"))) {
            return nullptr;
          } else {
            return xa_fncap_var_direct_loop(s1, nm);
          }
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_null(al_is_pair(args))) {
            return nullptr;
          } else {
            const auto s1 = xa_fncap_direct_push_case(
              al_tail(args),
              in_lam,
              al_cons(al_cons(al_head(args), in_lam), rem)
            );
            if (al_eq(s1, al_sym("bad"))) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(s1, nm);
            }
          }
        } else if (al_equal(xar_case_k, al_sym("if")) || al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("catch-return")) || al_equal(xar_case_k, al_sym("return-val")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm);
        } else {
          const auto hn = al_str(hd);
          if (al_equal(hn, "__xa_vec_lit")) {
            return xa_fncap_var_direct_loop(rem, nm);
          } else if (al_equal(hn, "__xa_setq")) {
            if (al_is_null(al_is_pair(args)) ||
              al_is_null(al_is_pair(al_tail(args))) ||
              al_is_null(al_is_sym(al_head(args)))) {
              return nullptr;
            } else if (al_equal(al_str(al_head(args)), nm)) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(al_cons(al_cons(al_nth(int64_t{1}, args), in_lam), rem), nm);
            }
          } else if (al_equal(hn, "__xa_uniq")) {
            if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(al_cons(al_cons(al_nth(int64_t{1}, args), in_lam), rem), nm);
            }
          } else if (al_equal(hn, "__xa_while")) {
            return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm);
          } else if (al_equal(hn, nm)) {
            if (al_truthy(in_lam)) {
              return nullptr;
            } else {
              return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm);
            }
          } else {
            return xa_fncap_var_direct_loop(xa_push_exprs_with(in_lam, rem, args), nm);
          }
        }
      }
    }
  }
}

/// Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
/// the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
/// scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
[[nodiscard]] AlVal xa_fncap_scan_let_bnds(auto bnds, auto allb, auto body, auto obnd, auto nbnd, auto funs, auto st, auto stk, auto effctx) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_list(nbnd, st, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
      return xa_fncap_scan_let_bnds(al_tail(bnds), allb, body, obnd, nbnd, funs, st, stk, effctx);
    } else {
      const auto v0 = al_head(b);
      const auto rhs = al_nth(int64_t{1}, b);
      const auto nm = al_str(xa_mac_bnd_var(b));
      if (al_is_sym(v0) &&
        (!al_is_null(v0)) &&
        al_is_null(al_tail(al_tail(b))) &&
        al_truthy(xa_fncap_is_inline_lam_p(rhs)) &&
        al_is_null(xa_fncap_dup_bnd_p(nm, allb, int64_t{0})) &&
        al_truthy([&]() -> AlVal {
          const auto lh = xa_parse_lambda_hdr(al_tail(rhs));
          return al_and(
            al_is_null(xa_fncap_lam_has_eff_param_p(al_nth(int64_t{0}, lh))),
            [&]() -> AlVal {
              return xa_fncap_var_direct_loop(xa_push_exprs_with(nullptr, nullptr, body), nm);
            }
          );
        }())) {
        const auto lh = xa_parse_lambda_hdr(al_tail(rhs));
        const auto lbnd = xa_fncap_bind_lam_params(al_nth(int64_t{0}, lh), xa_fncap_noret(obnd, effctx));
        const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st); }, [&]() { return st; });
        const auto st2 = xa_fncap_st_uniq_bit(
          st1,
          [&]() -> AlVal {
            if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
              al_truthy(al_nth(int64_t{2}, lh))) {
              return int64_t{10};
            } else {
              return int64_t{8};
            }
          }()
        );
        const auto stk1 = xa_push_exprs_with(lbnd, stk, al_nth(int64_t{4}, lh));
        return xa_fncap_scan_let_bnds(
          al_tail(bnds),
          allb,
          body,
          obnd,
          xa_avl_put(nm, al_sym("local-lam"), nbnd),
          funs,
          st2,
          stk1,
          effctx
        );
      } else {
        return xa_fncap_scan_let_bnds(
          al_tail(bnds),
          allb,
          body,
          obnd,
          xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, obnd, funs, effctx), nbnd),
          funs,
          st,
          al_cons(al_cons(rhs, xa_fncap_noret(obnd, effctx)), stk),
          effctx
        );
      }
    }
  }
}

/// Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
/// into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
[[nodiscard]] AlVal xa_fncap_scan_letstar_bnds(auto bnds, auto body, auto cbnd, auto funs, auto st, auto stk, auto effctx) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_list(cbnd, st, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) || al_is_null(al_is_pair(al_tail(b)))) {
      return xa_fncap_scan_letstar_bnds(al_tail(bnds), body, cbnd, funs, st, stk, effctx);
    } else {
      const auto v0 = al_head(b);
      const auto rhs = al_nth(int64_t{1}, b);
      const auto nm = al_str(xa_mac_bnd_var(b));
      const auto tail = al_tail(bnds);
      if (al_is_sym(v0) &&
        (!al_is_null(v0)) &&
        al_is_null(al_tail(al_tail(b))) &&
        al_truthy(xa_fncap_is_inline_lam_p(rhs)) &&
        al_truthy([&]() -> AlVal {
          const auto lh = xa_parse_lambda_hdr(al_tail(rhs));
          return al_and(
            al_is_null(xa_fncap_lam_has_eff_param_p(al_nth(int64_t{0}, lh))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto s0 = xa_fncap_direct_push_letstar(tail, body, nm, nullptr, nullptr);
                return al_and(
                  (!(al_eq(s0, al_sym("bad")))),
                  [&]() -> AlVal {
                    return xa_fncap_var_direct_loop(s0, nm);
                  }
                );
              }();
            }
          );
        }())) {
        const auto lh = xa_parse_lambda_hdr(al_tail(rhs));
        const auto lbnd = xa_fncap_bind_lam_params(al_nth(int64_t{0}, lh), xa_fncap_noret(cbnd, effctx));
        const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st); }, [&]() { return st; });
        const auto st2 = xa_fncap_st_uniq_bit(
          st1,
          [&]() -> AlVal {
            if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
              al_truthy(al_nth(int64_t{2}, lh))) {
              return int64_t{10};
            } else {
              return int64_t{8};
            }
          }()
        );
        const auto stk1 = xa_push_exprs_with(lbnd, stk, al_nth(int64_t{4}, lh));
        return xa_fncap_scan_letstar_bnds(
          tail,
          body,
          xa_avl_put(nm, al_sym("local-lam"), cbnd),
          funs,
          st2,
          stk1,
          effctx
        );
      } else {
        return xa_fncap_scan_letstar_bnds(
          tail,
          body,
          xa_fncap_put_bnd(nm, xa_fncap_let_bnd_val(b, rhs, cbnd, funs, effctx), cbnd),
          funs,
          st,
          al_cons(al_cons(rhs, xa_fncap_noret(cbnd, effctx)), stk),
          effctx
        );
      }
    }
  }
}

/// Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`).
[[nodiscard]] AlVal xa_fncap_push_seq(auto bnd, auto stk, auto exprs, auto effctx) {
  if (al_is_null(xa_nth_safe(int64_t{4}, effctx)) || al_truthy(xa_sb_has_p(" ?noret", bnd))) {
    return xa_push_exprs_with(bnd, stk, exprs);
  } else {
    return xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, stk);
  }
}

/// Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
/// non-final body expressions are marked outside return position (`?noret`).
[[nodiscard]] AlVal xa_fncap_push_cond_ret(auto cls, auto bnd, auto stk, auto effctx) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = [&]() -> AlVal {
      if (al_is_pair(cl)) {
        if (al_is_null(al_tail(cl))) {
          return al_cons(al_cons(al_head(cl), bnd), stk);
        } else {
          return al_cons(al_cons(al_head(cl), xa_fncap_noret(bnd, effctx)), xa_fncap_push_seq(bnd, stk, al_tail(cl), effctx));
        }
      } else {
        return stk;
      }
    }();
    return xa_fncap_push_cond_ret(al_tail(cls), bnd, s1, effctx);
  }
}

/// Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`).
[[nodiscard]] AlVal xa_fncap_push_case_ret(auto cls, auto bnd, auto stk, auto effctx) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_fncap_push_seq(bnd, stk, al_tail(cl), effctx); }, [&]() { return stk; });
    return xa_fncap_push_case_ret(al_tail(cls), bnd, s1, effctx);
  }
}

/// Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches.
[[nodiscard]] AlVal xa_fncap_push_if_ret(auto args, auto bnd, auto stk, auto effctx) {
  if (al_is_null(al_is_pair(args))) {
    return stk;
  } else {
    const auto skip_test = al_and(
      al_is_sym(al_head(args)),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(" ?has_eff_bnd", bnd),
          [&]() -> AlVal {
            return (!(al_is_null(xa_fncap_bnd_peff(al_str(al_head(args)), bnd))));
          }
        );
      }
    );
    if (al_truthy(skip_test)) {
      return xa_fncap_push_exprs(bnd, stk, al_tail(args));
    } else {
      return al_cons(al_cons(al_head(args), xa_fncap_noret(bnd, effctx)), xa_fncap_push_exprs(bnd, stk, al_tail(args)));
    }
  }
}

/// Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type.
[[nodiscard]] AlVal xa_fncap_values_comps(auto rawret) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_proper_list_p(rawret)) &&
    al_is_sym(al_head(rawret)) &&
    al_equal(al_string_downcase(al_str(al_head(rawret))), "values")) {
    return al_tail(rawret);
  } else {
    return nullptr;
  }
}

/// Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
/// declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
/// component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
[[nodiscard]] AlVal xa_fncap_push_values_loop(auto args, auto idx, auto comps, auto bnd, auto nbnd, auto stk) {
  if (al_is_null(al_is_pair(args))) {
    return stk;
  } else {
    return xa_fncap_push_values_loop(
      al_tail(args),
      (idx + int64_t{1}),
      comps,
      bnd,
      nbnd,
      al_cons(al_cons(al_head(args), al_if(al_is_null(xa_fncap_rawt_evars(al_list(xa_nth_safe(idx, comps)), nullptr)), [&]() { return nbnd; }, [&]() { return bnd; })), stk)
    );
  }
}

/// Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all.
[[nodiscard]] AlVal xa_fncap_push_values(auto args, auto bnd, auto rem, auto effctx) {
  if (al_is_null(xa_nth_safe(int64_t{4}, effctx))) {
    return xa_push_exprs_with(bnd, rem, args);
  } else {
    return xa_fncap_push_values_loop(
      args,
      int64_t{0},
      xa_fncap_values_comps(xa_nth_safe(int64_t{5}, effctx)),
      bnd,
      xa_fncap_noret(bnd, effctx),
      rem
    );
  }
}

/// Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
/// `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
[[nodiscard]] AlVal xa_fncap_scan_loop(auto stk, auto funs, auto st, auto effctx) {
  if (al_is_null(stk)) {
    return st;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(it);
    const auto bnd = al_tail(it);
    if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      const auto bh = xa_avl_get(nm, bnd);
      if (al_is_null(bh)) {
        if (((al_len(nm) > int64_t{0}) &&
            (al_at_c<0>(nm) == int64_t{95}) &&
            (al_equal(nm, "__xa_par_run") || al_equal(nm, "__xa_future"))) ||
          al_eq(expr, al_sym("pmap")) ||
          al_eq(expr, al_sym("pmap-vec")) ||
          al_eq(expr, al_sym("pfold"))) {
          throw std::runtime_error(al_str(al_cat("Capability error: ", al_cat(nm, " cannot be used as first-class value (worker purity requires direct call)"))));
        } else {
          const auto st0 = xa_fncap_mark_uq_name(st, nm, effctx);
          const auto rc = al_if(al_truthy(xa_extern_c_p(nm, al_nth(int64_t{0}, effctx))), [&]() { return "ffi"; }, [&]() { return xa_op_required_cap(nm); });
          if (!al_is_null(rc)) {
            return xa_fncap_scan_loop(rem, funs, xa_fncap_st_escbi(st0, nm, rc), effctx);
          } else if (al_truthy(xa_sb_has_p(nm, funs))) {
            return xa_fncap_scan_loop(rem, funs, xa_fncap_st_escfn(st0, nm), effctx);
          } else {
            return xa_fncap_scan_loop(rem, funs, st0, effctx);
          }
        }
      } else if (al_is_null(xa_sb_has_p(" ?has_eff_bnd", bnd))) {
        return xa_fncap_scan_loop(rem, funs, st, effctx);
      } else {
        const auto bv = al_tail(bh);
        if (al_is_pair(bv) &&
          al_equal(al_head(bv), "eff") &&
          al_is_null(xa_nth_safe(int64_t{3}, bv)) &&
          ((!(al_equal(al_nth(int64_t{1}, bv), int64_t{0}))) ||
            (!(al_is_null(al_nth(int64_t{2}, bv)))))) {
          [[maybe_unused]] const auto _evok = xa_fncap_chk_evars_decl(
            al_nth(int64_t{2}, bv),
            al_nth(int64_t{2}, effctx),
            al_nth(int64_t{1}, effctx),
            al_cat("escaping ", nm)
          );
          const auto retok = al_and(
            al_is_null(xa_sb_has_p(" ?noret", bnd)),
            [&]() -> AlVal {
              return xa_fncap_evars_all_in_p(al_nth(int64_t{2}, bv), xa_nth_safe(int64_t{4}, effctx));
            }
          );
          const auto st1 = xa_fncap_st_evars(xa_fncap_st_mask(st, al_nth(int64_t{1}, bv)), al_nth(int64_t{2}, bv));
          return xa_fncap_scan_loop(
            rem,
            funs,
            [&]() -> AlVal {
              if (!(al_equal(al_nth(int64_t{1}, bv), int64_t{0}))) {
                return xa_fncap_st_escpv(st1, nm, al_head(xa_mask_to_caps(al_nth(int64_t{1}, bv))));
              } else if (al_truthy(retok)) {
                return st1;
              } else {
                return xa_fncap_st_escpv(st1, nm, "dyn");
              }
            }(),
            effctx
          );
        } else {
          return xa_fncap_scan_loop(rem, funs, st, effctx);
        }
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_fncap_scan_loop(rem, funs, st, effctx);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_fncap_scan_loop(
          xa_push_exprs_with(bnd, rem, expr),
          funs,
          xa_fncap_st_ind(st),
          effctx
        );
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_fncap_scan_loop(rem, funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_scan_loop(rem, funs, st, effctx);
          } else {
            const auto bnds = al_head(args);
            const auto body = al_tail(args);
            const auto lr = xa_fncap_scan_let_bnds(bnds, bnds, body, bnd, bnd, funs, st, rem, effctx);
            return xa_fncap_scan_loop(
              xa_fncap_push_seq(al_nth(int64_t{0}, lr), al_nth(int64_t{2}, lr), body, effctx),
              funs,
              al_nth(int64_t{1}, lr),
              effctx
            );
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_scan_loop(rem, funs, st, effctx);
          } else {
            const auto body = al_tail(args);
            const auto lr = xa_fncap_scan_letstar_bnds(al_head(args), body, bnd, funs, st, rem, effctx);
            return xa_fncap_scan_loop(
              xa_fncap_push_seq(al_nth(int64_t{0}, lr), al_nth(int64_t{2}, lr), body, effctx),
              funs,
              al_nth(int64_t{1}, lr),
              effctx
            );
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_fncap_scan_loop(rem, funs, st, effctx);
          } else {
            [[maybe_unused]] const auto _uqok = xa_chk_binder_uniq_loop(al_head(args));
            [[maybe_unused]] const auto _nvok = xa_chk_binder_not_values_loop(al_head(args));
            const auto nbnd = xa_sym_set_add_list(xa_pure_param_names(al_head(args), nullptr), bnd);
            const auto st1 = al_if(al_truthy(xa_pure_typed_binder_p(al_head(args))), [&]() { return xa_fncap_st_uniq_bit(st, int64_t{10}); }, [&]() { return st; });
            const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), xa_fncap_noret(bnd, effctx)), xa_fncap_push_seq(nbnd, rem, al_tail(al_tail(args)), effctx));
            return xa_fncap_scan_loop(s1, funs, st1, effctx);
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_scan_loop(rem, funs, st, effctx);
          } else {
            const auto lh = xa_parse_lambda_hdr(args);
            [[maybe_unused]] const auto _rtok = [&]() -> AlVal {
              if (al_truthy(al_nth(int64_t{2}, lh)) &&
                al_truthy(xa_lam_ret_has_uniq_p(al_nth(int64_t{3}, lh)))) {
                throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda return type"));
              } else {
                return true;
              }
            }();
            [[maybe_unused]] const auto _lhok = xa_chk_lam_hdr_types(lh);
            const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), bnd);
            const auto st1 = al_if(al_truthy(xa_uq_ps_has_uniq_p(al_nth(int64_t{0}, lh))), [&]() { return xa_fncap_st_uniq(st); }, [&]() { return st; });
            const auto st2 = xa_fncap_st_uniq_bit(
              st1,
              [&]() -> AlVal {
                if (al_truthy(xa_pure_typed_binder_p(al_nth(int64_t{0}, lh))) ||
                  al_truthy(al_nth(int64_t{2}, lh))) {
                  return int64_t{10};
                } else {
                  return int64_t{8};
                }
              }()
            );
            return xa_fncap_scan_loop(
              rem,
              funs,
              xa_fncap_st_esclam(st2, nbnd, al_nth(int64_t{4}, lh)),
              effctx
            );
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_fncap_scan_loop(xa_fncap_push_cond_ret(args, bnd, rem, effctx), funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_scan_loop(rem, funs, st, effctx);
          } else {
            const auto s1 = al_cons(al_cons(al_head(args), xa_fncap_noret(bnd, effctx)), rem);
            return xa_fncap_scan_loop(
              xa_fncap_push_case_ret(al_tail(args), bnd, s1, effctx),
              funs,
              st,
              effctx
            );
          }
        } else if (al_equal(xar_case_k, al_sym("if"))) {
          return xa_fncap_scan_loop(xa_fncap_push_if_ret(args, bnd, rem, effctx), funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("catch-return"))) {
          return xa_fncap_scan_loop(xa_fncap_push_seq(bnd, rem, args, effctx), funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("or"))) {
          return xa_fncap_scan_loop(xa_fncap_push_exprs(bnd, rem, args), funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("return-val"))) {
          return xa_fncap_scan_loop(
            xa_fncap_push_exprs(xa_fncap_noret(bnd, effctx), rem, args),
            funs,
            st,
            effctx
          );
        } else if (al_equal(xar_case_k, al_sym("values"))) {
          return xa_fncap_scan_loop(xa_fncap_push_values(args, bnd, rem, effctx), funs, st, effctx);
        } else if (al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_fncap_scan_loop(
            xa_fncap_push_seq(bnd, rem, args, effctx),
            funs,
            xa_fncap_st_uniq(st),
            effctx
          );
        } else {
          const auto hn = al_str(hd);
          if ((al_len(hn) > int64_t{0}) && (al_at_c<0>(hn) == int64_t{95})) {
            if (al_equal(hn, "__xa_vec_lit")) {
              return xa_fncap_scan_loop(rem, funs, st, effctx);
            } else if (al_equal(hn, "__xa_setq")) {
              const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), xa_fncap_noret(bnd, effctx)), rem); }, [&]() { return rem; });
              return xa_fncap_scan_loop(s1, funs, xa_fncap_st_uniq_bit(st, int64_t{4}), effctx);
            } else if (al_truthy(xa_nt_cast_head_p(hn)) && al_is_pair(al_tail(args))) {
              return xa_fncap_scan_loop(
                al_cons(al_cons(al_nth(int64_t{1}, args), bnd), rem),
                funs,
                st,
                effctx
              );
            } else if (al_equal(hn, "__xa_uniq")) {
              const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), bnd), rem); }, [&]() { return rem; });
              const auto b1 = ((al_is_pair(args) && (!al_is_null(al_head(args)))) ? int64_t{1} : int64_t{0});
              const auto b2 = ((al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) ? int64_t{2} : int64_t{0});
              const auto bits = (int64_t{8} | (b1 | b2));
              const auto st1 = xa_fncap_st_uniq_bit(st, bits);
              return xa_fncap_scan_loop(s1, funs, st1, effctx);
            } else if (al_equal(hn, "__xa_while")) {
              return xa_fncap_scan_loop(
                xa_push_exprs_with(xa_fncap_noret(bnd, effctx), rem, args),
                funs,
                st,
                effctx
              );
            } else {
              return xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx);
            }
          } else {
            return xa_fncap_scan_call(hn, args, bnd, rem, funs, st, effctx);
          }
        }
      }
    }
  }
}

/// Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning.
[[nodiscard]] AlVal xa_fncap_targs_lams(auto targs, auto acc) {
  if (al_is_null(targs)) {
    return acc;
  } else {
    const auto ta = al_head(targs);
    return xa_fncap_targs_lams(
      al_tail(targs),
      al_if(al_eq(al_nth(int64_t{3}, ta), al_sym("lam")), [&]() { return al_cons(al_nth(int64_t{4}, ta), acc); }, [&]() { return acc; })
    );
  }
}

/// Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
/// a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
[[nodiscard]] AlVal xa_fncap_escbis_mask(auto escbis, auto stypes, auto mask) {
  if (al_is_null(escbis)) {
    return mask;
  } else {
    const auto rc = al_if(al_truthy(xa_extern_c_p(al_head(escbis), stypes)), [&]() { return "ffi"; }, [&]() { return xa_op_required_cap(al_head(escbis)); });
    return xa_fncap_escbis_mask(
      al_tail(escbis),
      stypes,
      al_if(al_is_null(rc), [&]() { return mask; }, [&]() { return (mask | xa_cap_one_mask(rc)); })
    );
  }
}

/// Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
/// args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
[[nodiscard]] AlVal xa_fncap_analyze_lam_work(auto work, auto funs, auto caps, auto ind, auto effesc, auto callist, auto escfns, auto pmapfns, auto pmaplams, auto escbis, auto hasu, auto targs, auto evars, auto esclams, auto effctx) {
  if (al_is_null(work)) {
    return al_list(
      caps,
      ind,
      effesc,
      callist,
      escfns,
      pmapfns,
      pmaplams,
      escbis,
      hasu,
      targs,
      evars,
      esclams
    );
  } else {
    const auto lam = al_head(work);
    const auto nbnd = al_nth(int64_t{0}, lam);
    const auto lbody = al_nth(int64_t{1}, lam);
    const auto lst = xa_fncap_scan_loop(
      xa_push_exprs_with(nbnd, nullptr, lbody),
      funs,
      xa_fncap_st_new(int64_t{0}),
      effctx
    );
    const auto nwork0 = xa_append_fast(al_nth(int64_t{6}, lst), al_tail(work));
    const auto nwork = xa_fncap_targs_lams(al_nth(int64_t{11}, lst), nwork0);
    return xa_fncap_analyze_lam_work(
      nwork,
      funs,
      (al_nth(int64_t{0}, lst) | caps),
      al_or(ind, [&]() -> AlVal { return al_nth(int64_t{3}, lst); }),
      al_or(effesc, [&]() -> AlVal { return al_nth(int64_t{4}, lst); }),
      xa_fncap_union_caps(al_nth(int64_t{2}, lst), callist),
      xa_fncap_union_caps(al_nth(int64_t{5}, lst), escfns),
      xa_fncap_union_caps(al_nth(int64_t{7}, lst), pmapfns),
      xa_append_fast(al_nth(int64_t{8}, lst), pmaplams),
      xa_fncap_union_caps(al_nth(int64_t{9}, lst), escbis),
      (hasu | al_nth(int64_t{10}, lst)),
      xa_append_fast(al_nth(int64_t{11}, lst), targs),
      xa_fncap_union_caps(al_nth(int64_t{12}, lst), evars),
      xa_append_fast(al_nth(int64_t{6}, lst), esclams),
      effctx
    );
  }
}

/// Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
/// container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
/// and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
[[nodiscard]] AlVal xa_fncap_analyze_targs_loop(auto todo, auto funs, auto effctx, auto ind, auto effesc, auto escfns, auto pmapfns, auto pmaplams, auto escbis, auto hasu, auto esclams, auto acc) {
  if (al_is_null(todo)) {
    return al_list(ind, pmapfns, pmaplams, hasu, al_reverse(acc), effesc, escfns, escbis, esclams);
  } else {
    const auto ta = al_head(todo);
    const auto kind = al_nth(int64_t{3}, ta);
    if (al_eq(kind, al_sym("lam"))) {
      const auto lr = xa_fncap_analyze_lam_work(
        al_list(al_nth(int64_t{4}, ta)),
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
        effctx
      );
      const auto ntodo = xa_append_fast(al_nth(int64_t{9}, lr), al_tail(todo));
      const auto nta = al_list(
        al_nth(int64_t{0}, ta),
        al_nth(int64_t{1}, ta),
        al_nth(int64_t{2}, ta),
        al_sym("lamrec"),
        lr,
        xa_nth_safe(int64_t{5}, ta)
      );
      return xa_fncap_analyze_targs_loop(
        ntodo,
        funs,
        effctx,
        al_or(ind, [&]() -> AlVal { return al_nth(int64_t{1}, lr); }),
        al_or(effesc, [&]() -> AlVal { return al_nth(int64_t{2}, lr); }),
        xa_fncap_union_caps(al_nth(int64_t{4}, lr), escfns),
        xa_fncap_union_caps(al_nth(int64_t{5}, lr), pmapfns),
        xa_append_fast(al_nth(int64_t{6}, lr), pmaplams),
        xa_fncap_union_caps(al_nth(int64_t{7}, lr), escbis),
        (hasu | al_nth(int64_t{8}, lr)),
        xa_append_fast(al_nth(int64_t{11}, lr), esclams),
        al_cons(nta, acc)
      );
    } else {
      return xa_fncap_analyze_targs_loop(
        al_tail(todo),
        funs,
        effctx,
        ind,
        effesc,
        escfns,
        pmapfns,
        pmaplams,
        escbis,
        hasu,
        esclams,
        al_cons(ta, acc)
      );
    }
  }
}

/// Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
/// their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
[[nodiscard]] AlVal xa_fncap_analyze_lams(auto lams, auto funs, auto caps, auto ind, auto callist, auto escfns, auto pmapfns, auto pmaplams, auto hasu, auto targs, auto effctx, auto acc) {
  if (al_is_null(lams)) {
    return al_list(caps, ind, callist, escfns, pmapfns, pmaplams, hasu, al_reverse(acc), targs);
  } else {
    const auto r0 = xa_fncap_analyze_lam_work(
      al_list(al_head(lams)),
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
      effctx
    );
    const auto tr = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{9}, r0))) {
        return al_list(
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        );
      } else {
        return xa_fncap_analyze_targs_loop(
          al_nth(int64_t{9}, r0),
          funs,
          effctx,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    const auto atargs = al_nth(int64_t{4}, tr);
    const auto r = al_list(
      al_nth(int64_t{0}, r0),
      al_or(al_nth(int64_t{1}, r0), [&]() -> AlVal { return al_nth(int64_t{0}, tr); }),
      al_or(al_nth(int64_t{2}, r0), [&]() -> AlVal { return al_nth(int64_t{5}, tr); }),
      al_nth(int64_t{3}, r0),
      xa_fncap_union_caps(al_nth(int64_t{6}, tr), al_nth(int64_t{4}, r0)),
      xa_fncap_union_caps(al_nth(int64_t{1}, tr), al_nth(int64_t{5}, r0)),
      xa_append_fast(al_nth(int64_t{2}, tr), al_nth(int64_t{6}, r0)),
      xa_fncap_union_caps(al_nth(int64_t{7}, tr), al_nth(int64_t{7}, r0)),
      (al_nth(int64_t{8}, r0) | al_nth(int64_t{3}, tr)),
      atargs,
      al_nth(int64_t{10}, r0)
    );
    return xa_fncap_analyze_lams(
      al_tail(lams),
      funs,
      (al_nth(int64_t{0}, r) | caps),
      al_or(ind, [&]() -> AlVal { return al_nth(int64_t{1}, r); }),
      xa_fncap_union_caps(al_nth(int64_t{3}, r), callist),
      xa_fncap_union_caps(al_nth(int64_t{4}, r), escfns),
      xa_fncap_union_caps(al_nth(int64_t{5}, r), pmapfns),
      xa_append_fast(al_nth(int64_t{6}, r), pmaplams),
      (hasu | al_nth(int64_t{8}, r)),
      xa_append_fast(atargs, targs),
      effctx,
      al_cons(r, acc)
    );
  }
}

/// Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
/// (forcing conservative `ind`).
[[nodiscard]] AlVal xa_fncap_has_unknown_ext_p(auto deps, auto funs, auto globs) {
  if (al_is_null(deps)) {
    return nullptr;
  } else {
    const auto d = al_head(deps);
    const auto frec = xa_sb_get_val(d, funs);
    if ((!al_is_null(frec)) &&
      al_is_null(al_nth(int64_t{3}, frec)) &&
      al_is_null(xa_fncap_ext_lookup(d, globs))) {
      return true;
    } else {
      return xa_fncap_has_unknown_ext_p(al_tail(deps), funs, globs);
    }
  }
}

/// Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
/// preserving all nested typed-effect arguments for capability propagation and checking.
[[nodiscard]] AlVal xa_fncap_collect_plams_loop(auto todo, auto funs, auto ind, auto pmapfns, auto pelams, auto hasu, auto ptargs, auto effctx) {
  if (al_is_null(todo)) {
    return al_list(ind, pmapfns, pelams, hasu, ptargs);
  } else {
    const auto pr = xa_fncap_analyze_lams(
      todo,
      funs,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      effctx,
      nullptr
    );
    return xa_fncap_collect_plams_loop(
      al_nth(int64_t{5}, pr),
      funs,
      al_or(ind, [&]() -> AlVal { return al_nth(int64_t{1}, pr); }),
      xa_fncap_union_caps(al_nth(int64_t{4}, pr), pmapfns),
      xa_append_fast(al_nth(int64_t{7}, pr), pelams),
      (hasu | al_nth(int64_t{6}, pr)),
      xa_append_fast(al_nth(int64_t{8}, pr), ptargs),
      effctx
    );
  }
}

/// Pushes a function body onto the scan stack, marking every form but the last as outside return position:
/// only the value the function actually returns is published by its declared return type, so a callback
/// escaping into an earlier statement is not covered by the return type's effect variables.
[[nodiscard]] AlVal xa_fncap_push_body_loop(auto bnd, auto nbnd, auto exprs, auto acc) {
  if (al_is_null(al_is_pair(exprs))) {
    return acc;
  } else if (al_is_null(al_is_pair(al_tail(exprs)))) {
    return al_cons(al_cons(al_head(exprs), bnd), acc);
  } else {
    return xa_fncap_push_body_loop(
      bnd,
      nbnd,
      al_tail(exprs),
      al_cons(al_cons(al_head(exprs), nbnd), acc)
    );
  }
}

/// Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
/// variable in its return type (then no escape is ever covered and the marker would only cost work).
[[nodiscard]] AlVal xa_fncap_push_body(auto bnd, auto exprs, auto effctx) {
  if (al_is_null(xa_nth_safe(int64_t{4}, effctx))) {
    return xa_push_exprs_with(bnd, nullptr, exprs);
  } else {
    return xa_fncap_push_body_loop(bnd, xa_fncap_noret(bnd, effctx), exprs, nullptr);
  }
}

/// Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record.
[[nodiscard]] AlVal xa_fncap_scan_exprs(auto exprs, auto bnd0, auto funs, auto globs, auto effctx) {
  const auto st0 = xa_fncap_scan_loop(
    xa_fncap_push_body(bnd0, exprs, effctx),
    funs,
    xa_fncap_st_new(int64_t{0}),
    effctx
  );
  if (al_is_null(al_nth(int64_t{6}, st0)) &&
    al_is_null(al_nth(int64_t{8}, st0)) &&
    al_is_null(al_nth(int64_t{11}, st0))) {
    const auto prop0 = xa_fncap_union_caps(
      xa_trdyn_drop_thunks(al_nth(int64_t{5}, st0), nullptr),
      al_nth(int64_t{2}, st0)
    );
    const auto own_ind = xa_fncap_ind_join(
      al_nth(int64_t{3}, st0),
      al_if(al_truthy(xa_fncap_has_unknown_ext_p(prop0, funs, globs)), [&]() { return true; }, [&]() { return nullptr; })
    );
    return al_list(
      al_nth(int64_t{0}, st0),
      own_ind,
      prop0,
      al_nth(int64_t{4}, st0),
      al_nth(int64_t{5}, st0),
      nullptr,
      al_nth(int64_t{7}, st0),
      nullptr,
      al_nth(int64_t{9}, st0),
      al_nth(int64_t{10}, st0),
      nullptr
    );
  } else {
    const auto tr = xa_fncap_analyze_targs_loop(
      al_nth(int64_t{11}, st0),
      funs,
      effctx,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr
    );
    const auto all_elam_raw = xa_append_fast(al_nth(int64_t{8}, tr), al_nth(int64_t{6}, st0));
    const auto er = xa_fncap_analyze_lams(
      all_elam_raw,
      funs,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      effctx,
      nullptr
    );
    const auto all_plams = xa_append_fast(
      al_nth(int64_t{2}, tr),
      xa_append_fast(al_nth(int64_t{8}, st0), al_nth(int64_t{5}, er))
    );
    const auto pr = xa_fncap_collect_plams_loop(
      all_plams,
      funs,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      effctx
    );
    const auto all_targs = xa_append_fast(
      al_nth(int64_t{4}, tr),
      xa_append_fast(al_nth(int64_t{8}, er), al_nth(int64_t{4}, pr))
    );
    const auto all_effesc = al_or(al_nth(int64_t{4}, st0), [&]() -> AlVal { return al_nth(int64_t{5}, tr); });
    const auto all_escfns = xa_fncap_union_caps(al_nth(int64_t{6}, tr), al_nth(int64_t{5}, st0));
    const auto all_escbis = xa_fncap_union_caps(al_nth(int64_t{7}, tr), al_nth(int64_t{9}, st0));
    const auto prop0 = xa_fncap_union_caps(
      xa_trdyn_drop_thunks(al_nth(int64_t{3}, er), nullptr),
      xa_fncap_union_caps(
        al_nth(int64_t{2}, er),
        xa_fncap_union_caps(xa_trdyn_drop_thunks(all_escfns, nullptr), al_nth(int64_t{2}, st0))
      )
    );
    const auto own_ind = xa_fncap_ind_join(
      al_nth(int64_t{3}, st0),
      xa_fncap_ind_join(
        al_nth(int64_t{1}, er),
        xa_fncap_ind_join(
          al_nth(int64_t{0}, tr),
          xa_fncap_ind_join(
            al_nth(int64_t{0}, pr),
            al_if(al_truthy(xa_fncap_has_unknown_ext_p(prop0, funs, globs)), [&]() { return true; }, [&]() { return nullptr; })
          )
        )
      )
    );
    const auto caps0 = (xa_fncap_escbis_mask(al_nth(int64_t{7}, tr), al_nth(int64_t{0}, effctx), int64_t{0}) | (al_nth(int64_t{0}, er) | al_nth(int64_t{0}, st0)));
    const auto all_pfns = xa_fncap_union_caps(
      al_nth(int64_t{1}, tr),
      xa_fncap_union_caps(
        al_nth(int64_t{1}, pr),
        xa_fncap_union_caps(al_nth(int64_t{4}, er), al_nth(int64_t{7}, st0))
      )
    );
    const auto hasu = (al_nth(int64_t{10}, st0) | (al_nth(int64_t{6}, er) | (al_nth(int64_t{3}, tr) | al_nth(int64_t{3}, pr))));
    return al_list(
      caps0,
      own_ind,
      prop0,
      all_effesc,
      all_escfns,
      al_nth(int64_t{7}, er),
      all_pfns,
      al_nth(int64_t{2}, pr),
      all_escbis,
      hasu,
      all_targs
    );
  }
}

/// Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
/// is allowed exactly when the function's declared return type publishes that effect to its caller.
[[nodiscard]] AlVal xa_fncap_rawt_evars(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto ev = xa_eff_token_name(x);
      return xa_fncap_rawt_evars(
        rem,
        al_if(al_is_str(ev), [&]() { return xa_fncap_add_cap(ev, acc); }, [&]() { return acc; })
      );
    } else if (al_is_pair(x)) {
      return xa_fncap_rawt_evars(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else {
      return xa_fncap_rawt_evars(rem, acc);
    }
  }
}

/// Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token.
[[nodiscard]] AlVal xa_fncap_rawt_has_evar_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_is_str(xa_eff_token_name(x))) {
        return true;
      } else {
        return xa_fncap_rawt_has_evar_p(rem);
      }
    } else if (al_is_pair(x)) {
      return xa_fncap_rawt_has_evar_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_fncap_rawt_has_evar_p(rem);
    }
  }
}

/// True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`).
[[nodiscard]] AlVal xa_fncap_rawps_has_pair_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_pair(al_head(ps))) {
    return true;
  } else {
    return xa_fncap_rawps_has_pair_p(al_tail(ps));
  }
}

/// Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism.
[[nodiscard]] AlVal xa_fncap_index_stypes(auto ks, auto stypes, auto gfn, auto fneff, auto retp) {
  if (al_is_null(ks)) {
    return al_list(gfn, fneff, retp);
  } else {
    const auto k = al_head(ks);
    const auto n = al_len(k);
    if ((n >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?gfn:")) {
      const auto fn = al_sub(k, int64_t{6}, n);
      const auto g = al_get(stypes, k);
      const auto nretp = al_if((al_truthy(retp) || al_is_null(al_tail(g))), [&]() { return retp; }, [&]() { return xa_fncap_rawt_has_evar_p(al_list(al_tail(g))); });
      return xa_fncap_index_stypes(al_tail(ks), stypes, al_put(gfn, fn, g), fneff, nretp);
    } else if ((n >= int64_t{12}) && al_string_eq_at(k, int64_t{0}, " ?fneffdecl:")) {
      return xa_fncap_index_stypes(
        al_tail(ks),
        stypes,
        gfn,
        al_put(fneff, al_sub(k, int64_t{12}, n), al_get(stypes, k)),
        retp
      );
    } else {
      return xa_fncap_index_stypes(al_tail(ks), stypes, gfn, fneff, retp);
    }
  }
}

/// Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types.
[[nodiscard]] AlVal xa_fncap_build_epm(auto ks, auto gfn, auto fneff, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto fn = al_head(ks);
    const auto rawps = al_head(al_get(gfn, fn));
    if (al_truthy(xa_fncap_rawps_has_pair_p(rawps))) {
      const auto eps = xa_fncap_eff_params_loop(
        rawps,
        int64_t{0},
        al_if(al_is_null(fneff), [&]() { return nullptr; }, [&]() { return al_get(fneff, fn); }),
        nullptr
      );
      return xa_fncap_build_epm(
        al_tail(ks),
        gfn,
        fneff,
        al_if(al_is_null(eps), [&]() { return acc; }, [&]() { return al_put(acc, fn, eps); })
      );
    } else {
      return xa_fncap_build_epm(al_tail(ks), gfn, fneff, acc);
    }
  }
}

/// Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`.
[[nodiscard]] AlVal xa_fncap_build_idx(auto stypes, auto upstr) {
  if (al_is_null(stypes) ||
    (al_is_null(xa_sb_has_p(" ?has_gen", stypes)) &&
      al_is_null(xa_sb_has_p(" ?has_fneffdecl", stypes)))) {
    return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, upstr};
  } else {
    const auto ir = xa_fncap_index_stypes(al_map_keys(stypes), stypes, AlMap{}, AlMap{}, nullptr);
    const auto gfn0 = al_nth(int64_t{0}, ir);
    const auto fneff0 = al_nth(int64_t{1}, ir);
    const auto retp = al_nth(int64_t{2}, ir);
    const auto gfn = al_if((al_len(gfn0) == int64_t{0}), [&]() { return nullptr; }, [&]() { return gfn0; });
    const auto fneff = al_if((al_len(fneff0) == int64_t{0}), [&]() { return nullptr; }, [&]() { return fneff0; });
    const auto epm0 = al_if(al_is_null(gfn), [&]() { return nullptr; }, [&]() { return xa_fncap_build_epm(al_map_keys(gfn), gfn, fneff, AlMap{}); });
    const auto epm = al_if((al_is_null(epm0) || (al_len(epm0) == int64_t{0})), [&]() { return nullptr; }, [&]() { return epm0; });
    return std::vector<AlVal>{gfn, fneff, epm, retp, upstr};
  }
}

/// Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`.
[[nodiscard]] AlVal xa_fncap_init_one(auto fn, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx) {
  const auto frec = xa_sb_get_val(fn, funs);
  if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
    return nullptr;
  } else {
    const auto params = al_nth(int64_t{2}, frec);
    const auto body = al_nth(int64_t{3}, frec);
    const auto gfn = al_if(al_is_null(fidx), [&]() { return nullptr; }, [&]() { return al_at_c<0>(fidx); });
    const auto fneff = al_if(al_is_null(fidx), [&]() { return nullptr; }, [&]() { return al_at_c<1>(fidx); });
    const auto ghit = [&]() -> AlVal {
      if (!al_is_null(fidx)) {
        if (al_is_null(gfn)) {
          return nullptr;
        } else {
          return al_get(gfn, fn);
        }
      } else if (al_is_null(stypes)) {
        return nullptr;
      } else {
        return xa_sb_get_val(al_cat(" ?gfn:", fn), stypes);
      }
    }();
    const auto rawps = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_head(ghit); });
    const auto bnd0 = xa_fncap_init_bnd(params, rawps, nullptr);
    const auto efdecl = [&]() -> AlVal {
      if (!al_is_null(fidx)) {
        if (al_is_null(fneff)) {
          return nullptr;
        } else {
          return al_get(fneff, fn);
        }
      } else if (al_is_null(stypes) || al_is_null(xa_sb_has_p(" ?has_fneffdecl", stypes))) {
        return nullptr;
      } else {
        return xa_sb_get_val(al_cat(" ?fneffdecl:", fn), stypes);
      }
    }();
    const auto efset = al_if(al_is_null(efdecl), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(efdecl, nullptr); });
    const auto retefs = [&]() -> AlVal {
      if (al_is_null(ghit) ||
        al_is_null(al_tail(ghit)) ||
        ((!al_is_null(fidx)) && al_is_null(al_at_c<3>(fidx)))) {
        return nullptr;
      } else {
        return xa_fncap_rawt_evars(al_list(al_tail(ghit)), nullptr);
      }
    }();
    const auto effctx = al_list(
      stypes,
      fn,
      efset,
      notc,
      retefs,
      al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_tail(ghit); }),
      fidx
    );
    const auto rec = xa_fncap_scan_exprs(body, bnd0, funs, globs, effctx);
    const auto chit = xa_sb_get(fn, fncaps);
    const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
    const auto dcaps = al_if(al_is_null(cspec), [&]() { return nullptr; }, [&]() { return al_head(cspec); });
    const auto rec1 = [&]() -> AlVal {
      if (al_truthy(xa_str_in_list_p("dyn", dcaps))) {
        const auto c1 = (int64_t{256} | al_nth(int64_t{0}, rec));
        return al_list(
          c1,
          al_nth(int64_t{1}, rec),
          al_nth(int64_t{2}, rec),
          al_nth(int64_t{3}, rec),
          al_nth(int64_t{4}, rec),
          al_nth(int64_t{5}, rec),
          al_nth(int64_t{6}, rec),
          al_nth(int64_t{7}, rec),
          al_nth(int64_t{8}, rec),
          al_nth(int64_t{9}, rec),
          al_nth(int64_t{10}, rec)
        );
      } else {
        return rec;
      }
    }();
    return al_cons(rec1, (!al_is_null(al_tail(al_tail(al_tail(al_tail(frec)))))));
  }
}

/// True when a scanned function summary may need post-typecheck let/lambda annotation stripping.
[[nodiscard]] AlVal xa_fncap_rec_needs_la_p(auto rec1, auto has5) {
  return al_or(
    has5,
    [&]() -> AlVal {
      return ((!((al_nth(int64_t{9}, rec1) & int64_t{10}) == int64_t{0})) ||
        (!(al_is_null(al_nth(int64_t{5}, rec1)))) ||
        (!(al_is_null(al_nth(int64_t{7}, rec1)))) ||
        (!(al_is_null(al_nth(int64_t{10}, rec1)))));
    }
  );
}

/// Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets.
[[nodiscard]] AlVal xa_fncap_init_info_seq(auto names, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx, auto tbl, auto depnames, auto hasu, auto uqfns, auto lafns, auto sqfns) {
  if (al_is_null(names)) {
    return al_list(tbl, al_reverse(depnames), hasu, uqfns, al_reverse(lafns), al_reverse(sqfns));
  } else {
    const auto fn = al_head(names);
    const auto r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx);
    if (al_is_null(r)) {
      return xa_fncap_init_info_seq(
        al_tail(names),
        fncaps,
        funs,
        globs,
        stypes,
        notc,
        fidx,
        tbl,
        depnames,
        hasu,
        uqfns,
        lafns,
        sqfns
      );
    } else {
      const auto rec1 = al_head(r);
      const auto has5 = al_tail(r);
      const auto h = al_nth(int64_t{9}, rec1);
      const auto ndep = al_if((al_is_null(al_nth(int64_t{2}, rec1)) && al_is_null(al_nth(int64_t{10}, rec1))), [&]() { return depnames; }, [&]() { return al_cons(fn, depnames); });
      const auto nuq = al_if(al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)), [&]() { return al_put(uqfns, fn, true); }, [&]() { return uqfns; });
      const auto nla = al_if(al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)), [&]() { return al_cons(fn, lafns); }, [&]() { return lafns; });
      const auto nsq = al_if(((h & int64_t{4}) == int64_t{0}), [&]() { return sqfns; }, [&]() { return al_cons(fn, sqfns); });
      return xa_fncap_init_info_seq(
        al_tail(names),
        fncaps,
        funs,
        globs,
        stypes,
        notc,
        fidx,
        xa_sb_put(fn, rec1, tbl),
        ndep,
        (hasu | h),
        nuq,
        nla,
        nsq
      );
    }
  }
}

/// Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries.
[[nodiscard]] AlVal xa_fncap_init_chunk_loop(auto names, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx);
    if (al_is_null(r)) {
      return xa_fncap_init_chunk_loop(al_tail(names), fncaps, funs, globs, stypes, notc, fidx, acc);
    } else {
      const auto rec1 = al_head(r);
      const auto has5 = al_tail(r);
      return xa_fncap_init_chunk_loop(
        al_tail(names),
        fncaps,
        funs,
        globs,
        stypes,
        notc,
        fidx,
        al_cons(al_if(al_truthy(xa_ast_exceeds_depth_p(rec1, int64_t{200})), [&]() { return al_cons(al_sym("deep"), fn); }, [&]() { return al_list(fn, rec1, has5); }), acc)
      );
    }
  }
}

/// `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`.
[[nodiscard]] AlVal xa_fncap_init_chunk_worker(auto task) {
  return xa_fncap_init_chunk_loop(
    al_at_c<0>(task),
    al_at_c<1>(task),
    al_at_c<2>(task),
    al_at_c<3>(task),
    al_at_c<4>(task),
    al_at_c<5>(task),
    al_at_c<6>(task),
    nullptr
  );
}

/// Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`.
[[nodiscard]] AlVal xa_fncap_mk_init_tasks(auto chunks, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_fncap_mk_init_tasks(
      al_tail(chunks),
      fncaps,
      funs,
      globs,
      stypes,
      notc,
      fidx,
      al_cons(std::vector<AlVal>{al_head(chunks), fncaps, funs, globs, stypes, notc, fidx}, acc)
    );
  }
}

/// Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order.
[[nodiscard]] AlVal xa_fncap_merge_init_items(auto items, auto tbl, auto depnames, auto hasu, auto uqfns, auto lafns, auto sqfns, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx) {
  if (al_is_null(items)) {
    return al_list(tbl, depnames, hasu, uqfns, lafns, sqfns);
  } else {
    const auto it = al_head(items);
    if (al_eq(al_head(it), al_sym("deep"))) {
      const auto fn = al_tail(it);
      const auto r = xa_fncap_init_one(fn, fncaps, funs, globs, stypes, notc, fidx);
      const auto rec1 = al_head(r);
      const auto has5 = al_tail(r);
      const auto h = al_nth(int64_t{9}, rec1);
      const auto ndep = al_if((al_is_null(al_nth(int64_t{2}, rec1)) && al_is_null(al_nth(int64_t{10}, rec1))), [&]() { return depnames; }, [&]() { return al_cons(fn, depnames); });
      const auto nuq = al_if(al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)), [&]() { return al_put(uqfns, fn, true); }, [&]() { return uqfns; });
      const auto nla = al_if(al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)), [&]() { return al_cons(fn, lafns); }, [&]() { return lafns; });
      const auto nsq = al_if(((h & int64_t{4}) == int64_t{0}), [&]() { return sqfns; }, [&]() { return al_cons(fn, sqfns); });
      return xa_fncap_merge_init_items(
        al_tail(items),
        xa_sb_put(fn, rec1, tbl),
        ndep,
        (hasu | h),
        nuq,
        nla,
        nsq,
        fncaps,
        funs,
        globs,
        stypes,
        notc,
        fidx
      );
    } else {
      const auto fn = al_nth(int64_t{0}, it);
      const auto rec1 = al_nth(int64_t{1}, it);
      const auto has5 = al_nth(int64_t{2}, it);
      const auto h = al_nth(int64_t{9}, rec1);
      const auto ndep = al_if((al_is_null(al_nth(int64_t{2}, rec1)) && al_is_null(al_nth(int64_t{10}, rec1))), [&]() { return depnames; }, [&]() { return al_cons(fn, depnames); });
      const auto nuq = al_if(al_truthy(xa_fncap_rec_needs_uq_p(rec1, fidx)), [&]() { return al_put(uqfns, fn, true); }, [&]() { return uqfns; });
      const auto nla = al_if(al_truthy(xa_fncap_rec_needs_la_p(rec1, has5)), [&]() { return al_cons(fn, lafns); }, [&]() { return lafns; });
      const auto nsq = al_if(((h & int64_t{4}) == int64_t{0}), [&]() { return sqfns; }, [&]() { return al_cons(fn, sqfns); });
      return xa_fncap_merge_init_items(
        al_tail(items),
        xa_sb_put(fn, rec1, tbl),
        ndep,
        (hasu | h),
        nuq,
        nla,
        nsq,
        fncaps,
        funs,
        globs,
        stypes,
        notc,
        fidx
      );
    }
  }
}

/// Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order.
[[nodiscard]] AlVal xa_fncap_merge_init_vec(auto res_vec, auto idx, auto n, auto tbl, auto depnames, auto hasu, auto uqfns, auto lafns, auto sqfns, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx) {
  if (idx >= n) {
    return al_list(tbl, al_reverse(depnames), hasu, uqfns, al_reverse(lafns), al_reverse(sqfns));
  } else {
    const auto m = xa_fncap_merge_init_items(
      al_at(res_vec, idx),
      tbl,
      depnames,
      hasu,
      uqfns,
      lafns,
      sqfns,
      fncaps,
      funs,
      globs,
      stypes,
      notc,
      fidx
    );
    return xa_fncap_merge_init_vec(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      al_nth(int64_t{0}, m),
      al_nth(int64_t{1}, m),
      al_nth(int64_t{2}, m),
      al_nth(int64_t{3}, m),
      al_nth(int64_t{4}, m),
      al_nth(int64_t{5}, m),
      fncaps,
      funs,
      globs,
      stypes,
      notc,
      fidx
    );
  }
}

/// Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
/// `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
[[nodiscard]] AlVal xa_fncap_init_info_par(auto names, auto fncaps, auto funs, auto globs, auto stypes, auto notc, auto fidx, auto sb) {
  const auto n = xa_list_len(names);
  if (al_is_null(sb) && (n >= int64_t{1024})) {
    const auto nw = int64_t{8};
    const auto chunks = xa_o2_split_names_loop(names, nw, al_fx_div(n, nw), al_mod(n, nw), nullptr);
    const auto tasks = xa_fncap_mk_init_tasks(chunks, fncaps, funs, globs, stypes, notc, fidx, nullptr);
    const auto rv = al_pmap(xa_fncap_init_chunk_worker, tasks);
    return xa_fncap_merge_init_vec(
      rv,
      int64_t{0},
      al_len(rv),
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      nullptr,
      nullptr,
      fncaps,
      funs,
      globs,
      stypes,
      notc,
      fidx
    );
  } else {
    return xa_fncap_init_info_seq(
      names,
      fncaps,
      funs,
      globs,
      stypes,
      notc,
      fidx,
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      nullptr,
      nullptr
    );
  }
}

/// Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
/// params in `bnd0`) and tracks uniqueness/typed-binder usage.
[[nodiscard]] AlVal xa_fncap_init_info(auto names, auto fncaps, auto funs, auto globs, auto stypes, auto tbl, auto depnames, auto hasu, auto notc) {
  const auto fidx = xa_fncap_build_idx(stypes, nullptr);
  const auto r = xa_fncap_init_info_seq(
    names,
    fncaps,
    funs,
    globs,
    stypes,
    notc,
    fidx,
    al_if(al_is_null(tbl), [&]() { return AlMap{}; }, [&]() { return tbl; }),
    depnames,
    hasu,
    AlMap{},
    nullptr,
    nullptr
  );
  return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
}

/// Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`.
[[nodiscard]] AlVal xa_fncap_merge_deps(auto deps, auto info, auto globs, auto mask) {
  if (al_is_null(deps)) {
    return mask;
  } else {
    const auto d = al_head(deps);
    const auto irec = xa_sb_get_val(d, info);
    if (!al_is_null(irec)) {
      return xa_fncap_merge_deps(al_tail(deps), info, globs, (al_nth(int64_t{0}, irec) | mask));
    } else {
      const auto xhit = xa_fncap_ext_lookup(d, globs);
      if (al_is_null(xhit)) {
        return xa_fncap_merge_deps(al_tail(deps), info, globs, mask);
      } else {
        return xa_fncap_merge_deps(al_tail(deps), info, globs, (al_tail(xhit) | mask));
      }
    }
  }
}

/// Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments.
[[nodiscard]] AlVal xa_fncap_targ_mask_work(auto stk, auto info, auto globs, auto stypes, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto ta = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    if (al_eq(kind, al_sym("fn"))) {
      return xa_fncap_targ_mask_work(
        rem,
        info,
        globs,
        stypes,
        (acc | xa_fncap_fn_mask(aval, info, globs))
      );
    } else if (al_eq(kind, al_sym("bi"))) {
      return xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | al_tail(aval)));
    } else if (al_eq(kind, al_sym("peff"))) {
      return xa_fncap_targ_mask_work(rem, info, globs, stypes, (acc | al_nth(int64_t{1}, aval)));
    } else if (al_eq(kind, al_sym("lamrec"))) {
      const auto m1 = xa_fncap_merge_deps(al_nth(int64_t{3}, aval), info, globs, al_nth(int64_t{0}, aval));
      const auto m2 = xa_fncap_merge_deps(
        xa_trdyn_drop_thunks(al_nth(int64_t{4}, aval), nullptr),
        info,
        globs,
        m1
      );
      const auto nrem = xa_append_fast(al_nth(int64_t{9}, aval), rem);
      return xa_fncap_targ_mask_work(nrem, info, globs, stypes, (acc | m2));
    } else {
      return xa_fncap_targ_mask_work(rem, info, globs, stypes, acc);
    }
  }
}

/// Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
/// arguments) passes an unchecked dynamic value (`'dyn`).
[[nodiscard]] AlVal xa_fncap_targs_has_dyn_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ta = al_head(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    if (al_eq(kind, al_sym("dyn"))) {
      return true;
    } else if (al_eq(kind, al_sym("lamrec"))) {
      return xa_fncap_targs_has_dyn_p(xa_append_fast(al_nth(int64_t{9}, al_nth(int64_t{4}, ta)), al_tail(stk)));
    } else {
      return xa_fncap_targs_has_dyn_p(al_tail(stk));
    }
  }
}

/// Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`).
[[nodiscard]] AlVal xa_fncap_targs_has_poly_or_ind_p(auto stk, auto funs, auto info, auto globs, auto stypes) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ta = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    if (al_eq(kind, al_sym("dyn"))) {
      return true;
    } else if (al_eq(kind, al_sym("peff")) && (!(al_is_null(al_nth(int64_t{2}, aval))))) {
      return true;
    } else if (al_eq(kind, al_sym("fn"))) {
      const auto irec = xa_sb_get_val(aval, info);
      if (((!al_is_null(stypes)) &&
          (!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", aval), stypes))))) ||
        al_truthy(xa_fncap_unknown_ext_p(aval, funs, info, globs)) ||
        ((!al_is_null(irec)) && al_truthy(al_nth(int64_t{1}, irec)))) {
        return true;
      } else {
        return xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes);
      }
    } else if (al_eq(kind, al_sym("lamrec"))) {
      if (al_truthy(al_nth(int64_t{1}, aval)) || (!(al_is_null(al_nth(int64_t{10}, aval))))) {
        return true;
      } else {
        return xa_fncap_targs_has_poly_or_ind_p(
          xa_append_fast(al_nth(int64_t{9}, aval), rem),
          funs,
          info,
          globs,
          stypes
        );
      }
    } else {
      return xa_fncap_targs_has_poly_or_ind_p(rem, funs, info, globs, stypes);
    }
  }
}

/// Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`.
[[nodiscard]] AlVal xa_fncap_merge_targs(auto targs, auto fncaps, auto info, auto globs, auto stypes, auto mask) {
  if (al_is_null(targs)) {
    return mask;
  } else {
    const auto ta = al_head(targs);
    const auto callee = al_nth(int64_t{0}, ta);
    const auto eevars = al_nth(int64_t{2}, ta);
    const auto cdecl = al_if((al_is_null(eevars) || al_is_null(stypes)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?fneffdecl:", callee), stypes); });
    const auto prop = al_or(
      xa_fncap_any_in_list_p(eevars, cdecl),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(eevars)),
          [&]() -> AlVal {
            return xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs);
          }
        );
      }
    );
    if (al_truthy(prop)) {
      const auto am = xa_fncap_targ_mask_work(al_list(ta), info, globs, stypes, int64_t{0});
      return xa_fncap_merge_targs(al_tail(targs), fncaps, info, globs, stypes, (mask | am));
    } else {
      return xa_fncap_merge_targs(al_tail(targs), fncaps, info, globs, stypes, mask);
    }
  }
}

/// Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`.
[[nodiscard]] AlVal xa_fncap_check_targs_loop(auto fn, auto effdecl_set, auto targs, auto funs, auto fncaps, auto info, auto globs, auto stypes) {
  if (al_is_null(targs)) {
    return true;
  } else {
    const auto ta = al_head(targs);
    const auto callee = al_nth(int64_t{0}, ta);
    const auto emask = al_nth(int64_t{1}, ta);
    const auto eevars = al_nth(int64_t{2}, ta);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    const auto amask = xa_fncap_targ_mask_work(al_list(ta), info, globs, stypes, int64_t{0});
    if (al_is_null(eevars)) {
      if (!(al_equal((amask & emask), amask))) {
        throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": argument to ", al_cat(callee, al_cat(" has effect ", al_cat(xa_fncap_fmt_mask(amask), al_cat(" exceeding expected ", xa_fncap_fmt_mask(emask))))))))));
      } else if (al_truthy(xa_fncap_targs_has_poly_or_ind_p(al_list(ta), funs, info, globs, stypes))) {
        throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": polymorphic or dynamic effect argument to ", al_cat(callee, al_cat(" exceeds expected ", xa_fncap_fmt_mask(emask))))))));
      } else {
        return xa_fncap_check_targs_loop(
          fn,
          effdecl_set,
          al_tail(targs),
          funs,
          fncaps,
          info,
          globs,
          stypes
        );
      }
    } else {
      const auto cdecl = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?fneffdecl:", callee), stypes); });
      const auto prop = al_or(
        xa_fncap_any_in_list_p(eevars, cdecl),
        [&]() -> AlVal {
          return xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs);
        }
      );
      [[maybe_unused]] const auto _evok = [&]() -> AlVal {
        if (al_eq(kind, al_sym("peff")) && al_truthy(prop)) {
          return xa_fncap_chk_evars_decl(
            al_nth(int64_t{2}, aval),
            effdecl_set,
            fn,
            al_cat("call to ", callee)
          );
        } else if (al_eq(kind, al_sym("lamrec")) &&
          al_truthy(prop) &&
          (!(al_is_null(al_nth(int64_t{10}, aval))))) {
          return xa_fncap_chk_evars_decl(
            al_nth(int64_t{10}, aval),
            effdecl_set,
            fn,
            al_cat("call to ", callee)
          );
        } else {
          return true;
        }
      }();
      return xa_fncap_check_targs_loop(
        fn,
        effdecl_set,
        al_tail(targs),
        funs,
        fncaps,
        info,
        globs,
        stypes
      );
    }
  }
}

/// Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects).
[[nodiscard]] AlVal xa_fncap_targs_dyn_ee_p(auto targs, auto funs, auto fncaps, auto info, auto globs, auto stypes) {
  if (al_is_null(targs)) {
    return nullptr;
  } else {
    const auto ta = al_head(targs);
    const auto callee = al_nth(int64_t{0}, ta);
    const auto eevars = al_nth(int64_t{2}, ta);
    if ((!al_is_null(eevars)) &&
      al_truthy(xa_fncap_fn_hasdyn_p(callee, fncaps, info, globs)) &&
      ((!(al_equal(xa_fncap_targ_mask_work(al_list(ta), info, globs, stypes, int64_t{0}), int64_t{0}))) ||
        al_truthy(xa_fncap_targs_has_poly_or_unk_p(al_list(ta), funs, info, globs)))) {
      return true;
    } else {
      return xa_fncap_targs_dyn_ee_p(al_tail(targs), funs, fncaps, info, globs, stypes);
    }
  }
}

/// Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
/// becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
/// parameter whose effect variable the callee publishes in its declared return type, so the callable may come
/// back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
/// so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
/// an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
/// Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
/// worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
/// arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
[[nodiscard]] AlVal xa_fncap_targs_cont_ee_p(auto targs, auto encl, auto funs, auto info, auto globs, auto stypes) {
  if (al_is_null(targs)) {
    return nullptr;
  } else {
    const auto ta = al_head(targs);
    const auto cont = (!(al_is_null(xa_nth_safe(int64_t{5}, ta))));
    if ((al_truthy(cont) ||
        al_truthy(xa_fncap_ret_pubs_evars_p(al_nth(int64_t{0}, ta), al_nth(int64_t{2}, ta), stypes))) &&
      ((!(al_equal(xa_fncap_targ_mask_work(al_list(ta), info, globs, stypes, int64_t{0}), int64_t{0}))) ||
        (al_truthy(xa_fncap_targs_has_poly_or_unk_p(al_list(ta), funs, info, globs)) &&
          (al_truthy(cont) || al_is_null(xa_fncap_targ_repub_p(ta, encl, funs, info, globs, stypes)))))) {
      return true;
    } else {
      return xa_fncap_targs_cont_ee_p(al_tail(targs), encl, funs, info, globs, stypes);
    }
  }
}

/// True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
/// those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
/// `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
/// with a value whose type names those variables, so every caller instantiating them with an effectful callable
/// is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
[[nodiscard]] AlVal xa_fncap_targ_repub_p(auto ta, auto encl, auto funs, auto info, auto globs, auto stypes) {
  const auto kind = al_nth(int64_t{3}, ta);
  const auto aval = al_nth(int64_t{4}, ta);
  const auto evs = [&]() -> AlVal {
    if (al_eq(kind, al_sym("peff"))) {
      return al_nth(int64_t{2}, aval);
    } else if (al_eq(kind, al_sym("lamrec")) &&
      al_is_null(xa_fncap_targs_has_poly_or_unk_p(al_nth(int64_t{9}, aval), funs, info, globs))) {
      return al_nth(int64_t{10}, aval);
    } else {
      return nullptr;
    }
  }();
  const auto ghit = al_if((al_is_null(encl) || al_is_null(stypes)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfn:", encl), stypes); });
  return ((!al_is_null(evs)) &&
    (!al_is_null(ghit)) &&
    al_is_null(xa_gtyp_evars_minus(evs, xa_fncap_rawt_evars(al_list(al_tail(ghit)), nullptr), nullptr)));
}

/// True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
/// parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
[[nodiscard]] AlVal xa_fncap_ret_pubs_evars_p(auto callee, auto evs, auto stypes) {
  if (al_is_null(evs) || al_is_null(stypes)) {
    return nullptr;
  } else {
    const auto ghit = xa_sb_get_val(al_cat(" ?gfn:", callee), stypes);
    return al_and(
      (!al_is_null(ghit)),
      [&]() -> AlVal {
        return xa_fncap_any_in_list_p(evs, xa_fncap_rawt_evars(al_list(al_tail(ghit)), nullptr));
      }
    );
  }
}

/// Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record.
[[nodiscard]] AlVal xa_fncap_any_cont_ee_p(auto names, auto funs, auto info, auto globs, auto stypes) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto rec = xa_sb_get_val(al_head(names), info);
    if ((!al_is_null(rec)) &&
      al_truthy(xa_fncap_targs_cont_ee_p(
        al_nth(int64_t{10}, rec),
        al_head(names),
        funs,
        info,
        globs,
        stypes
      ))) {
      return true;
    } else {
      return xa_fncap_any_cont_ee_p(al_tail(names), funs, info, globs, stypes);
    }
  }
}

/// Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls.
[[nodiscard]] AlVal xa_fncap_fp_step(auto names, auto fncaps, auto info, auto globs, auto stypes, auto changed) {
  if (al_is_null(names)) {
    return al_cons(changed, info);
  } else {
    const auto fn = al_head(names);
    const auto rec = xa_sb_get_val(fn, info);
    if (al_is_null(rec)) {
      return xa_fncap_fp_step(al_tail(names), fncaps, info, globs, stypes, changed);
    } else {
      const auto ocaps = al_nth(int64_t{0}, rec);
      const auto ncaps0 = xa_fncap_merge_deps(al_nth(int64_t{2}, rec), info, globs, ocaps);
      const auto ncaps = xa_fncap_merge_targs(al_nth(int64_t{10}, rec), fncaps, info, globs, stypes, ncaps0);
      if (!(al_equal(ncaps, ocaps))) {
        const auto nrec = al_list(
          ncaps,
          al_nth(int64_t{1}, rec),
          al_nth(int64_t{2}, rec),
          al_nth(int64_t{3}, rec),
          al_nth(int64_t{4}, rec),
          al_nth(int64_t{5}, rec),
          al_nth(int64_t{6}, rec),
          al_nth(int64_t{7}, rec),
          al_nth(int64_t{8}, rec),
          al_nth(int64_t{9}, rec),
          al_nth(int64_t{10}, rec)
        );
        return xa_fncap_fp_step(al_tail(names), fncaps, xa_sb_put(fn, nrec, info), globs, stypes, true);
      } else {
        return xa_fncap_fp_step(al_tail(names), fncaps, info, globs, stypes, changed);
      }
    }
  }
}

/// Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph.
[[nodiscard]] AlVal xa_fncap_fp_loop(auto names, auto fncaps, auto info, auto globs, auto stypes) {
  if (al_is_null(names)) {
    return info;
  } else {
    const auto st = xa_fncap_fp_step(names, fncaps, info, globs, stypes, nullptr);
    if (al_truthy(al_head(st))) {
      return xa_fncap_fp_loop(names, fncaps, al_tail(st), globs, stypes);
    } else {
      return al_tail(st);
    }
  }
}

/// Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist.
[[nodiscard]] AlVal xa_fncap_chk_decl_allowed(auto fn, auto dcaps, auto allowed) {
  if (al_is_null(dcaps)) {
    return true;
  } else {
    const auto dc = al_head(dcaps);
    if (al_equal(dc, "dyn") || al_truthy(xa_cap_allowed_p(dc, allowed))) {
      return xa_fncap_chk_decl_allowed(fn, al_tail(dcaps), allowed);
    } else {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": declared !", al_cat(dc, " not allowed by module --caps"))))));
    }
  }
}

/// Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics).
[[nodiscard]] AlVal xa_fncap_chk_inf_caps(auto fn, auto icaps, auto deffcaps, auto hasdecl, auto rawstr) {
  if (al_is_null(icaps)) {
    return true;
  } else {
    const auto ic = al_head(icaps);
    if (al_truthy(xa_cap_allowed_p(ic, deffcaps))) {
      return xa_fncap_chk_inf_caps(fn, al_tail(icaps), deffcaps, hasdecl, rawstr);
    } else if (al_truthy(hasdecl)) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": requires !", al_cat(ic, al_cat(" not in ", rawstr)))))));
    } else {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": requires !", al_cat(ic, al_cat(" (functions are pure by default; annotate !", al_cat(ic, " if intended)"))))))));
    }
  }
}

/// Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`.
[[nodiscard]] AlVal xa_fncap_fn_mask(auto nm, auto info, auto globs) {
  const auto irec = xa_sb_get_val(nm, info);
  if (!al_is_null(irec)) {
    return al_nth(int64_t{0}, irec);
  } else {
    const auto xhit = xa_fncap_ext_lookup(nm, globs);
    if (al_is_null(xhit)) {
      return int64_t{0};
    } else {
      return al_tail(xhit);
    }
  }
}

/// Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
/// potentially effectful).
[[nodiscard]] AlVal xa_fncap_unknown_ext_p(auto nm, auto funs, auto info, auto globs) {
  return al_and(
    al_is_null(xa_sb_has_p(nm, info)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_fncap_ext_lookup(nm, globs)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto frec = xa_sb_get_val(nm, funs);
            return ((!al_is_null(frec)) && al_is_null(al_nth(int64_t{3}, frec)));
          }();
        }
      );
    }
  );
}

/// Tests whether a local or external function carries the `!dyn` dynamic-effect permission.
[[nodiscard]] AlVal xa_fncap_fn_hasdyn_p(auto nm, auto fncaps, auto info, auto globs) {
  const auto irec = xa_sb_get_val(nm, info);
  if (!al_is_null(irec)) {
    if (!(al_equal((al_nth(int64_t{0}, irec) & int64_t{256}), int64_t{0}))) {
      return true;
    } else {
      const auto chit = xa_sb_get(nm, fncaps);
      if (al_is_null(chit) || al_is_null(al_tail(chit))) {
        return nullptr;
      } else {
        return al_head(xa_fncap_split_dyn(al_head(al_tail(chit)), nullptr, nullptr));
      }
    }
  } else {
    const auto xhit = xa_fncap_ext_lookup(nm, globs);
    if (al_is_null(xhit)) {
      return nullptr;
    } else {
      return (!(al_equal((al_tail(xhit) & int64_t{256}), int64_t{0})));
    }
  }
}

/// Enforces that every user function passed as a parallel worker
/// (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
[[nodiscard]] AlVal xa_fncap_check_pmapfns(auto fn, auto pmapfns, auto funs, auto info, auto globs) {
  if (al_is_null(pmapfns)) {
    return true;
  } else {
    const auto pfn = al_head(pmapfns);
    if ((!(al_equal(xa_fncap_fn_mask(pfn, info, globs), int64_t{0}))) ||
      al_truthy(xa_fncap_unknown_ext_p(pfn, funs, info, globs))) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": pmap target ", al_cat(pfn, " must be pure"))))));
    } else {
      return xa_fncap_check_pmapfns(fn, al_tail(pmapfns), funs, info, globs);
    }
  }
}

/// Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`.
[[nodiscard]] AlVal xa_fncap_any_dep_eff_p(auto deps, auto funs, auto info, auto globs, auto chk_dyn, auto fncaps) {
  if (al_is_null(deps)) {
    return nullptr;
  } else {
    const auto d = al_head(deps);
    if ((!(al_equal(xa_fncap_fn_mask(d, info, globs), int64_t{0}))) ||
      al_truthy(xa_fncap_unknown_ext_p(d, funs, info, globs)) ||
      (al_truthy(chk_dyn) && al_truthy(xa_fncap_fn_hasdyn_p(d, fncaps, info, globs)))) {
      return true;
    } else {
      return xa_fncap_any_dep_eff_p(al_tail(deps), funs, info, globs, chk_dyn, fncaps);
    }
  }
}

/// Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
/// invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
/// which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
[[nodiscard]] AlVal xa_fncap_targs_has_poly_or_unk_p(auto stk, auto funs, auto info, auto globs) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ta = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_nth(int64_t{3}, ta);
    const auto aval = al_nth(int64_t{4}, ta);
    if (al_eq(kind, al_sym("peff")) && (!(al_is_null(al_nth(int64_t{2}, aval))))) {
      return true;
    } else if (al_eq(kind, al_sym("fn")) && al_truthy(xa_fncap_unknown_ext_p(aval, funs, info, globs))) {
      return true;
    } else if (al_eq(kind, al_sym("lamrec"))) {
      if (!(al_is_null(al_nth(int64_t{10}, aval)))) {
        return true;
      } else {
        return xa_fncap_targs_has_poly_or_unk_p(
          xa_append_fast(al_nth(int64_t{9}, aval), rem),
          funs,
          info,
          globs
        );
      }
    } else {
      return xa_fncap_targs_has_poly_or_unk_p(rem, funs, info, globs);
    }
  }
}

/// Decides whether a lambda record can perform or escape any side effect (directly or via callees,
/// polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
/// lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
/// in `xa-fncap-check-elams`.
[[nodiscard]] AlVal xa_fncap_lam_eff_p(auto lam, auto funs, auto info, auto globs, auto fncaps, auto stypes) {
  return al_or(
    (!(al_equal(al_nth(int64_t{0}, lam), int64_t{0}))),
    [&]() -> AlVal {
      return al_or(
        al_nth(int64_t{2}, lam),
        [&]() -> AlVal {
          return al_or(
            (!(al_is_null(al_nth(int64_t{7}, lam)))),
            [&]() -> AlVal {
              return al_or(
                (!(al_is_null(xa_nth_safe(int64_t{10}, lam)))),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_equal(xa_fncap_targ_mask_work(al_nth(int64_t{9}, lam), info, globs, stypes, int64_t{0}), int64_t{0}))),
                    [&]() -> AlVal {
                      return al_or(
                        xa_fncap_targs_has_poly_or_unk_p(al_nth(int64_t{9}, lam), funs, info, globs),
                        [&]() -> AlVal {
                          return al_or(
                            xa_fncap_any_dep_eff_p(al_nth(int64_t{3}, lam), funs, info, globs, true, fncaps),
                            [&]() -> AlVal {
                              return al_or(
                                xa_fncap_any_dep_eff_p(
                                  xa_trdyn_drop_thunks(al_nth(int64_t{4}, lam), nullptr),
                                  funs,
                                  info,
                                  globs,
                                  true,
                                  fncaps
                                ),
                                [&]() -> AlVal {
                                  return xa_fncap_any_dep_eff_p(al_nth(int64_t{5}, lam), funs, info, globs, true, fncaps);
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

/// Enforces that every inline parallel-worker lambda is strictly pure.
[[nodiscard]] AlVal xa_fncap_check_pelams(auto fn, auto pelams, auto funs, auto info, auto globs, auto fncaps, auto stypes) {
  if (al_is_null(pelams)) {
    return true;
  } else if (al_truthy(xa_fncap_lam_eff_p(al_head(pelams), funs, info, globs, fncaps, stypes))) {
    throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, ": pmap worker function must be pure"))));
  } else {
    return xa_fncap_check_pelams(fn, al_tail(pelams), funs, info, globs, fncaps, stypes);
  }
}

/// Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
/// binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
/// effect is not a builtin), every other entry is an effectful builtin.
[[nodiscard]] AlVal xa_fncap_esc_what(auto nm) {
  if ((al_len(nm) > int64_t{5}) && al_equal(al_sub(nm, int64_t{0}, int64_t{5}), " ?pv ")) {
    return al_cat("effect-carrying value ", al_sub(nm, int64_t{5}, al_len(nm)));
  } else {
    return al_cat("effectful builtin ", nm);
  }
}

/// Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
/// module-wide `has-ee`.
[[nodiscard]] AlVal xa_fncap_check_escbis(auto fn, auto hasdyn, auto istop, auto escbis, auto has_ee) {
  if (al_is_null(escbis)) {
    return has_ee;
  } else if (al_is_null(istop) && al_is_null(hasdyn)) {
    throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": ", al_cat(xa_fncap_esc_what(al_head(escbis)), " cannot escape as first-class value without !dyn"))))));
  } else {
    return true;
  }
}

/// Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
/// updates `has-ee`.
[[nodiscard]] AlVal xa_fncap_check_escfns(auto fn, auto hasdyn, auto istop, auto escfns, auto funs, auto info, auto globs, auto has_ee) {
  if (al_is_null(escfns)) {
    return has_ee;
  } else {
    const auto efn = al_head(escfns);
    if ((!(al_equal(xa_fncap_fn_mask(efn, info, globs), int64_t{0}))) ||
      al_truthy(xa_fncap_unknown_ext_p(efn, funs, info, globs))) {
      if (al_is_null(istop) && al_is_null(hasdyn) && al_is_null(xa_trdyn_thunk_fn_p(efn))) {
        throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, al_cat(": effectful function ", al_cat(efn, " cannot escape as first-class value without !dyn"))))));
      } else {
        return xa_fncap_check_escfns(fn, hasdyn, istop, al_tail(escfns), funs, info, globs, true);
      }
    } else {
      return xa_fncap_check_escfns(fn, hasdyn, istop, al_tail(escfns), funs, info, globs, has_ee);
    }
  }
}

/// Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`.
[[nodiscard]] AlVal xa_fncap_check_elams(auto fn, auto hasdyn, auto istop, auto elams, auto funs, auto info, auto globs, auto fncaps, auto stypes, auto has_ee) {
  if (al_is_null(elams)) {
    return has_ee;
  } else if (al_truthy(xa_fncap_lam_eff_p(al_head(elams), funs, info, globs, fncaps, stypes))) {
    if (al_is_null(istop) && al_is_null(hasdyn)) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, ": effectful closure cannot escape as first-class value without !dyn"))));
    } else {
      return xa_fncap_check_elams(
        fn,
        hasdyn,
        istop,
        al_tail(elams),
        funs,
        info,
        globs,
        fncaps,
        stypes,
        true
      );
    }
  } else {
    return xa_fncap_check_elams(
      fn,
      hasdyn,
      istop,
      al_tail(elams),
      funs,
      info,
      globs,
      fncaps,
      stypes,
      al_or(
        has_ee,
        [&]() -> AlVal {
          return xa_fncap_any_dep_eff_p(
            xa_trdyn_keep_thunks(al_nth(int64_t{4}, al_head(elams)), nullptr),
            funs,
            info,
            globs,
            true,
            fncaps
          );
        }
      )
    );
  }
}

/// Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
/// compilation units.
[[nodiscard]] AlVal xa_fncap_deps_ext_dyneff_p(auto deps, auto info, auto globs) {
  if (al_is_null(deps)) {
    return nullptr;
  } else {
    const auto d = al_head(deps);
    if (al_is_null(xa_sb_has_p(d, info))) {
      const auto xhit = xa_fncap_ext_lookup(d, globs);
      if ((!al_is_null(xhit)) &&
        al_is_int(al_tail(xhit)) &&
        (!(al_equal((al_tail(xhit) & int64_t{256}), int64_t{0})))) {
        return true;
      } else {
        return xa_fncap_deps_ext_dyneff_p(al_tail(deps), info, globs);
      }
    } else {
      return xa_fncap_deps_ext_dyneff_p(al_tail(deps), info, globs);
    }
  }
}

/// Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
/// effectful escapes, and records ` ?xf <fn>` masks.
[[nodiscard]] AlVal xa_fncap_pass1_loop(auto names, auto fncaps, auto funs, auto info, auto globs, auto stypes, auto check_mod_p, auto allowed_mod, auto has_modcaps, auto has_ee) {
  if (al_is_null(names)) {
    return al_cons(has_ee, globs);
  } else {
    const auto fn = al_head(names);
    const auto rec = xa_sb_get_val(fn, info);
    if (al_is_null(rec)) {
      return xa_fncap_pass1_loop(
        al_tail(names),
        fncaps,
        funs,
        info,
        globs,
        stypes,
        check_mod_p,
        allowed_mod,
        has_modcaps,
        has_ee
      );
    } else {
      const auto chit = xa_sb_get(fn, fncaps);
      const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
      const auto hasdecl = (!al_is_null(cspec));
      const auto dcaps = al_if(al_truthy(hasdecl), [&]() { return al_head(cspec); }, [&]() { return nullptr; });
      const auto rawstr = al_if(al_truthy(hasdecl), [&]() { return al_tail(cspec); }, [&]() { return ""; });
      const auto hasdyn = xa_str_in_list_p("dyn", dcaps);
      const auto efdecl = al_if((al_is_null(stypes) || al_is_null(xa_sb_has_p(" ?has_fneffdecl", stypes))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?fneffdecl:", fn), stypes); });
      const auto efset = al_if(al_is_null(efdecl), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(efdecl, nullptr); });
      [[maybe_unused]] const auto _mck = al_if((al_truthy(check_mod_p) && al_truthy(has_modcaps)), [&]() { return xa_fncap_chk_decl_allowed(fn, dcaps, allowed_mod); }, [&]() { return true; });
      [[maybe_unused]] const auto _tck = xa_fncap_check_targs_loop(
        fn,
        efset,
        al_nth(int64_t{10}, rec),
        funs,
        fncaps,
        info,
        globs,
        stypes
      );
      [[maybe_unused]] const auto _pfk = xa_fncap_check_pmapfns(fn, al_nth(int64_t{6}, rec), funs, info, globs);
      [[maybe_unused]] const auto _plk = xa_fncap_check_pelams(fn, al_nth(int64_t{7}, rec), funs, info, globs, fncaps, stypes);
      const auto ee1 = xa_fncap_check_escbis(fn, hasdyn, nullptr, al_nth(int64_t{8}, rec), has_ee);
      const auto ee2 = xa_fncap_check_escfns(
        fn,
        hasdyn,
        nullptr,
        al_nth(int64_t{4}, rec),
        funs,
        info,
        globs,
        ee1
      );
      const auto ee3 = xa_fncap_check_elams(
        fn,
        hasdyn,
        nullptr,
        al_nth(int64_t{5}, rec),
        funs,
        info,
        globs,
        fncaps,
        stypes,
        ee2
      );
      const auto imask = al_nth(int64_t{0}, rec);
      [[maybe_unused]] const auto _cck = al_if(al_equal(imask, int64_t{0}), [&]() { return true; }, [&]() { return xa_fncap_chk_inf_caps(fn, xa_mask_to_caps(imask), dcaps, hasdecl, rawstr); });
      const auto ee4 = al_or(
        ee3,
        [&]() -> AlVal {
          return al_or(
            xa_fncap_targs_dyn_ee_p(al_nth(int64_t{10}, rec), funs, fncaps, info, globs, stypes),
            [&]() -> AlVal {
              return xa_fncap_deps_ext_dyneff_p(al_nth(int64_t{2}, rec), info, globs);
            }
          );
        }
      );
      const auto dmask = xa_caps_to_mask(dcaps);
      const auto globs1 = xa_sb_put(
        al_cat(" ?xd ", al_string_downcase(fn)),
        dmask,
        xa_sb_put(al_cat(" ?xf ", al_string_downcase(fn)), imask, globs)
      );
      return xa_fncap_pass1_loop(
        al_tail(names),
        fncaps,
        funs,
        info,
        globs1,
        stypes,
        check_mod_p,
        allowed_mod,
        has_modcaps,
        ee4
      );
    }
  }
}

/// Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
/// it calls (`xa-fncap-deps-poly-or-ind-p`).
[[nodiscard]] AlVal xa_fncap_pelams_ind_p(auto pelams, auto info, auto stypes) {
  if (al_is_null(pelams)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(pelams)))) {
    return true;
  } else if (al_truthy(xa_fncap_deps_poly_or_ind_p(al_nth(int64_t{3}, al_head(pelams)), info, stypes))) {
    return true;
  } else {
    return xa_fncap_pelams_ind_p(al_tail(pelams), info, stypes);
  }
}

/// True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
/// effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
/// effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
/// callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
/// callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
[[nodiscard]] AlVal xa_fncap_deps_poly_or_ind_p(auto deps, auto info, auto stypes) {
  if (al_is_null(deps)) {
    return nullptr;
  } else if (al_truthy(xa_fncap_dep_poly_or_ind_p(al_head(deps), info, stypes))) {
    return true;
  } else {
    return xa_fncap_deps_poly_or_ind_p(al_tail(deps), info, stypes);
  }
}

/// One callee of `xa-fncap-deps-poly-or-ind-p`.
[[nodiscard]] AlVal xa_fncap_dep_poly_or_ind_p(auto d, auto info, auto stypes) {
  const auto irec = xa_sb_get_val(d, info);
  return (((!al_is_null(irec)) && al_eq(al_nth(int64_t{1}, irec), al_sym("tracked"))) ||
    ((!al_is_null(stypes)) && (!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", d), stypes))))));
}

/// Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
/// or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
/// too, since its arguments (list elements, fold accumulators) are unchecked.
[[nodiscard]] AlVal xa_fncap_pmapfns_ind_p(auto pmapfns, auto info, auto stypes) {
  if (al_is_null(pmapfns)) {
    return nullptr;
  } else {
    const auto pfn = al_head(pmapfns);
    const auto irec = xa_sb_get_val(pfn, info);
    if (((!al_is_null(irec)) && al_truthy(al_nth(int64_t{1}, irec))) ||
      ((!al_is_null(irec)) &&
        al_truthy(xa_fncap_deps_poly_or_ind_p(al_nth(int64_t{2}, irec), info, stypes))) ||
      ((!al_is_null(stypes)) &&
        (!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", pfn), stypes))))) ||
      (!(al_is_null(xa_fncap_callee_eff_params(pfn, stypes))))) {
      return true;
    } else {
      return xa_fncap_pmapfns_ind_p(al_tail(pmapfns), info, stypes);
    }
  }
}

/// Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`).
[[nodiscard]] AlVal xa_fncap_check_pmap_ind(auto fn, auto pmapfns, auto pelams, auto info, auto stypes, auto has_ee, auto has_pi) {
  if (al_is_null(pmapfns) && al_is_null(pelams)) {
    return has_pi;
  } else {
    const auto l_ind = xa_fncap_pelams_ind_p(pelams, info, stypes);
    const auto f_ind = xa_fncap_pmapfns_ind_p(pmapfns, info, stypes);
    if (al_truthy(l_ind) && al_truthy(has_ee)) {
      throw std::runtime_error(al_str("Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures"));
    } else if (al_truthy(f_ind) && al_truthy(has_ee)) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(fn, ": pmap target cannot perform dynamic closure call when module has escaping effectful closures"))));
    } else {
      return al_or(has_pi, [&]() -> AlVal { return al_or(l_ind, [&]() -> AlVal { return f_ind; }); });
    }
  }
}

/// Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table.
[[nodiscard]] AlVal xa_fncap_param_idx_map(auto pnames, auto idx, auto acc) {
  if (al_is_null(pnames)) {
    return acc;
  } else {
    return xa_fncap_param_idx_map(
      al_tail(pnames),
      (idx + int64_t{1}),
      xa_avl_put(al_str(al_head(pnames)), idx, acc)
    );
  }
}

/// Checks whether an integer parameter index is already recorded in `xs`.
[[nodiscard]] AlVal xa_fncap_int_in_list_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_fncap_int_in_list_p(x, al_tail(xs));
  }
}

/// Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
/// returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
[[nodiscard]] AlVal xa_fncap_param_ind_loop(auto stk, auto pmap, auto pset, auto funs, auto info, auto globs, auto stypes, auto pidxs) {
  if (al_is_null(stk)) {
    return pidxs;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(it);
    const auto sh = al_tail(it);
    if (al_is_null(al_is_pair(expr))) {
      return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return al_sym("bad");
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else {
            const auto bnds = al_head(args);
            const auto s1 = xa_fncap_push_let_rhss(bnds, sh, rem);
            const auto nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, nullptr), sh);
            return xa_fncap_param_ind_loop(
              xa_push_exprs_with(nsh, s1, al_tail(args)),
              pmap,
              pset,
              funs,
              info,
              globs,
              stypes,
              pidxs
            );
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else {
            const auto lr = xa_fncap_push_letstar(al_head(args), sh, rem);
            return xa_fncap_param_ind_loop(
              xa_push_exprs_with(al_head(lr), al_tail(lr), al_tail(args)),
              pmap,
              pset,
              funs,
              info,
              globs,
              stypes,
              pidxs
            );
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else {
            const auto nsh = xa_sym_set_add_list(xa_pure_param_names(al_head(args), nullptr), sh);
            const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), sh), xa_push_exprs_with(nsh, rem, al_tail(al_tail(args))));
            return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else {
            const auto lh = xa_parse_lambda_hdr(args);
            const auto allb = xa_sym_set_add_list(al_nth(int64_t{1}, lh), xa_sym_set_add_list(pset, sh));
            const auto lr = xa_fncap_analyze_lam_work(
              al_list(al_list(allb, al_nth(int64_t{4}, lh))),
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
              al_list(stypes, "", nullptr)
            );
            if (al_truthy(al_nth(int64_t{1}, lr)) ||
              al_truthy(xa_fncap_has_unknown_ext_p(al_nth(int64_t{3}, lr), funs, globs))) {
              return al_sym("bad");
            } else {
              return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            }
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_fncap_param_ind_loop(
            xa_fncap_push_cond(args, sh, rem),
            pmap,
            pset,
            funs,
            info,
            globs,
            stypes,
            pidxs
          );
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else {
            return xa_fncap_param_ind_loop(
              al_cons(al_cons(al_head(args), sh), xa_fncap_push_case(al_tail(args), sh, rem)),
              pmap,
              pset,
              funs,
              info,
              globs,
              stypes,
              pidxs
            );
          }
        } else if (al_equal(xar_case_k, al_sym("if")) || al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("catch-return")) || al_equal(xar_case_k, al_sym("return-val")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_fncap_param_ind_loop(
            xa_push_exprs_with(sh, rem, args),
            pmap,
            pset,
            funs,
            info,
            globs,
            stypes,
            pidxs
          );
        } else {
          const auto hn = al_str(hd);
          if (al_equal(hn, "__xa_vec_lit")) {
            return xa_fncap_param_ind_loop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          } else if (al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq")) {
            const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), sh), rem); }, [&]() { return rem; });
            return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
          } else if (al_equal(hn, "__xa_while")) {
            return xa_fncap_param_ind_loop(
              xa_push_exprs_with(sh, rem, args),
              pmap,
              pset,
              funs,
              info,
              globs,
              stypes,
              pidxs
            );
          } else if (al_truthy(xa_sb_has_p(hn, sh))) {
            return al_sym("bad");
          } else if (!(al_is_null(xa_avl_get(hn, pmap)))) {
            const auto pidx = al_tail(xa_avl_get(hn, pmap));
            const auto np = al_if(al_truthy(xa_fncap_int_in_list_p(pidx, pidxs)), [&]() { return pidxs; }, [&]() { return al_cons(pidx, pidxs); });
            return xa_fncap_param_ind_loop(
              xa_push_exprs_with(sh, rem, args),
              pmap,
              pset,
              funs,
              info,
              globs,
              stypes,
              np
            );
          } else if (!(al_is_null(xa_sb_get_val(hn, funs)))) {
            const auto frec = xa_sb_get_val(hn, funs);
            if ((xa_list_len(args) == al_nth(int64_t{1}, frec)) &&
              al_is_null(xa_fncap_unknown_ext_p(hn, funs, info, globs)) &&
              al_is_null(xa_fncap_callee_eff_params(hn, stypes)) &&
              (al_is_null(stypes) || al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", hn), stypes)))) {
              return xa_fncap_param_ind_loop(
                xa_push_exprs_with(sh, rem, args),
                pmap,
                pset,
                funs,
                info,
                globs,
                stypes,
                pidxs
              );
            } else {
              return al_sym("bad");
            }
          } else {
            const auto hk = xa_fncap_ho_kind(hn);
            if (al_is_null(hk)) {
              return xa_fncap_param_ind_loop(
                xa_push_exprs_with(sh, rem, args),
                pmap,
                pset,
                funs,
                info,
                globs,
                stypes,
                pidxs
              );
            } else if (al_equal(hk, int64_t{3})) {
              if (al_is_null(al_is_pair(args))) {
                return al_sym("bad");
              } else {
                const auto t0 = al_head(args);
                const auto s1 = xa_push_exprs_with(sh, rem, al_tail(args));
                if (al_is_sym(t0) && al_is_null(xa_sb_has_p(al_str(t0), sh))) {
                  const auto tn = al_str(t0);
                  const auto ph = xa_avl_get(tn, pmap);
                  if (!al_is_null(ph)) {
                    const auto pidx = al_tail(ph);
                    const auto np = al_if(al_truthy(xa_fncap_int_in_list_p(pidx, pidxs)), [&]() { return pidxs; }, [&]() { return al_cons(pidx, pidxs); });
                    return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, np);
                  } else if (al_truthy(xa_sb_has_p(tn, funs)) &&
                    al_is_null(xa_fncap_unknown_ext_p(tn, funs, info, globs)) &&
                    (al_is_null(stypes) || al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", tn), stypes)))) {
                    return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                  } else if ((!al_is_null(xa_builtin_info(xa_bi_name(tn)))) &&
                    al_is_null(xa_fncap_ho_kind(tn)) &&
                    al_is_null(xa_extern_c_p(tn, stypes))) {
                    return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                  } else {
                    return al_sym("bad");
                  }
                } else if (al_truthy(xa_fncap_is_inline_lam_p(t0))) {
                  const auto lh = xa_parse_lambda_hdr(al_tail(t0));
                  const auto nsh = xa_sym_set_add_list(al_nth(int64_t{1}, lh), sh);
                  return xa_fncap_param_ind_loop(
                    xa_push_exprs_with(nsh, s1, al_nth(int64_t{4}, lh)),
                    pmap,
                    pset,
                    funs,
                    info,
                    globs,
                    stypes,
                    pidxs
                  );
                } else {
                  return al_sym("bad");
                }
              }
            } else if (al_equal(hk, int64_t{0}) || al_equal(hk, int64_t{1})) {
              if (al_is_null(al_is_pair(args))) {
                return al_sym("bad");
              } else {
                const auto t0 = al_head(args);
                const auto s1 = xa_push_exprs_with(sh, rem, al_tail(args));
                if (al_truthy(xa_fncap_is_inline_lam_p(t0))) {
                  const auto lh = xa_parse_lambda_hdr(al_tail(t0));
                  const auto nsh = xa_sym_set_add_list(al_nth(int64_t{1}, lh), sh);
                  return xa_fncap_param_ind_loop(
                    xa_push_exprs_with(nsh, s1, al_nth(int64_t{4}, lh)),
                    pmap,
                    pset,
                    funs,
                    info,
                    globs,
                    stypes,
                    pidxs
                  );
                } else if (al_is_sym(t0) &&
                  al_is_null(xa_sb_has_p(al_str(t0), sh)) &&
                  al_truthy(xa_sb_has_p(al_str(t0), funs)) &&
                  al_is_null(xa_fncap_unknown_ext_p(al_str(t0), funs, info, globs)) &&
                  (al_is_null(stypes) ||
                    al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", al_str(t0)), stypes)))) {
                  return xa_fncap_param_ind_loop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                } else {
                  return al_sym("bad");
                }
              }
            } else {
              return xa_fncap_param_ind_loop(
                xa_push_exprs_with(sh, rem, args),
                pmap,
                pset,
                funs,
                info,
                globs,
                stypes,
                pidxs
              );
            }
          }
        }
      }
    }
  }
}

