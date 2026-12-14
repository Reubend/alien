// [Alien pure view (cpp) | 81 fns, 0 structs | 14 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_acr_c_drop_dbg_lbls(auto xs, auto acc);
[[nodiscard]] AlVal xa_acr_c_full_manifest_r15(auto r15_p);
[[nodiscard]] AlVal xa_acr_c_front_lower(auto cmod0, auto top_fn, auto fn_lbl_map0, auto par_p);
[[nodiscard]] AlVal xa_acr_lib_forms();
[[nodiscard]] AlVal xa_acr_lib_expected_sigs();
[[nodiscard]] AlVal xa_acr_compile_x64_obj_td_fpc(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes, auto fp_contract);
[[nodiscard]] AlVal xa_acr_obj_write_outputs(auto opts, auto out_obj, auto res);

/// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
[[nodiscard]] AlVal xa_acr_c_asm_args_match(auto args, auto types, auto table) {
  if (al_is_null(args)) {
    return al_is_null(types);
  } else if (al_is_null(types)) {
    return nullptr;
  } else if (al_equal(xa_air_v_op_type(al_head(args), table), al_head(types))) {
    return xa_acr_c_asm_args_match(al_tail(args), al_tail(types), table);
  } else {
    return nullptr;
  }
}

/// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
[[nodiscard]] AlVal xa_acr_c_asm_sig_ok(auto args, auto rets, auto table, auto roots_m) {
  const auto root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
  return al_or(
    al_is_null(root),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{2}, root), rets),
        [&]() -> AlVal {
          return xa_acr_c_asm_args_match(al_tail(args), al_nth(int64_t{1}, root), table);
        }
      );
    }
  );
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
[[nodiscard]] AlVal xa_acr_c_check_asm_insts(auto is, auto i, auto n, auto table, auto roots_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    const auto op = xa_air_inst_op(ins);
    if (al_truthy(xa_air_v_any_call_op_p(op)) &&
      (!(al_truthy(xa_acr_c_asm_sig_ok(
        xa_air_inst_args(ins),
        xa_acr_param_types(xa_air_inst_dsts(ins), nullptr),
        table,
        roots_m
      ))))) {
      throw std::runtime_error(al_str(al_cat("acr-compile: ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins)))));
    } else {
      return xa_acr_c_check_asm_insts(is, al_fx_add(i, int64_t{1}), n, table, roots_m);
    }
  }
}

/// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
[[nodiscard]] AlVal xa_acr_c_check_asm_blocks(auto bs, auto i, auto n, auto table, auto rets, auto roots_m) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    const auto is = xa_air_blk_insts(b);
    const auto term = xa_air_blk_term(b);
    const auto op = xa_air_term_op(term);
    (void)(xa_acr_c_check_asm_insts(is, int64_t{0}, xa_air_v_ninsts(is), table, roots_m));
    if ((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xa_acr_c_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m))))) {
      throw std::runtime_error(al_str(al_cat("acr-compile: ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term)))));
    } else {
      return xa_acr_c_check_asm_blocks(bs, al_fx_add(i, int64_t{1}), n, table, rets, roots_m);
    }
  }
}

/// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
[[nodiscard]] AlVal xa_acr_c_check_asm_calls_m(auto fs, auto roots_m) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto f = al_head(fs);
    const auto bs = xa_air_fn_blocks(f);
    (void)(xa_acr_c_check_asm_blocks(
      bs,
      int64_t{0},
      xa_air_v_nblks(bs),
      xa_air_fn_valtbl(f),
      xa_air_fn_rets(f),
      roots_m
    ));
    return xa_acr_c_check_asm_calls_m(al_tail(fs), roots_m);
  }
}

/// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
[[nodiscard]] AlVal xa_acr_c_check_asm_calls(auto fs, auto roots) {
  return xa_acr_c_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, AlMap{}));
}

/// Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality.
// local
[[nodiscard]] AlVal xa_acr_c_peephole(auto ir_list, auto cmod, auto o2_p) {
  if (al_truthy(o2_p) || al_is_null(xa_cmod_sandbox_p(cmod))) {
    return xa_peephole_o2(ir_list);
  } else {
    return xa_peephole_for_mod(ir_list, cmod);
  }
}

/// Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p.
// local
[[nodiscard]] AlVal xa_acr_c_verify_user_ir(auto fname, auto ir_list, auto jtbl_map, auto preempt_p, auto r15_p) {
  if (al_is_null(preempt_p)) {
    return true;
  } else {
    const auto vr = xa_acr_verify_post_ra_cfg_norm(fname, ir_list, jtbl_map, r15_p);
    if (al_is_pair(vr) && al_truthy(al_head(vr))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("acr-compile: post-RA CFG verification failed in ", fname)));
    }
  }
}

/// Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
/// address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
/// Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
// local
[[nodiscard]] AlVal xa_acr_c_frame_bytes(auto ir_list, auto acc) {
  if (al_is_null(ir_list)) {
    return acc;
  } else {
    const auto ins = al_head(ir_list);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto add = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{18}:
          case int64_t{20}:
          {
            return int64_t{8};
          }
          case int64_t{12}:
          {
            const auto k = al_nth(int64_t{2}, ins);
            if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) && al_is_int(k) && (k > int64_t{0})) {
              return k;
            } else {
              return int64_t{0};
            }
          }
          case int64_t{11}:
          {
            const auto k = al_nth(int64_t{2}, ins);
            if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) && al_is_int(k) && (k < int64_t{0})) {
              return (int64_t{0} - k);
            } else {
              return int64_t{0};
            }
          }
          case int64_t{14}:
          {
            const auto k = al_nth(int64_t{3}, ins);
            if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
              al_equal(al_nth(int64_t{2}, ins), int64_t{4}) &&
              al_is_int(k) &&
              (k < int64_t{0})) {
              return (int64_t{0} - k);
            } else {
              return int64_t{0};
            }
          }
          case int64_t{31}:
          {
            if (al_equal(al_nth(int64_t{1}, ins), int64_t{4})) {
              return int64_t{16};
            } else {
              return int64_t{0};
            }
          }
          default: break;
        }
      }
      return int64_t{0};
    }();
    return xa_acr_c_frame_bytes(al_tail(ir_list), (acc + add));
  }
}

/// Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list.
// local
[[nodiscard]] AlVal xa_acr_c_max_frame(auto mf, auto ir_list) {
  const auto fb = xa_acr_c_frame_bytes(ir_list, int64_t{8});
  if (fb > mf) {
    return fb;
  } else {
    return mf;
  }
}

/// Compile and check one function with a pre-allocated RA target before handing IR to either assembler path.
// local
[[nodiscard]] AlVal xa_acr_c_compile_one(auto afn, auto fn_lbl_map, auto data_map, auto cmod, auto o2_p, auto preempt_p, auto target) {
  const auto old_data = xa_cmod_xcmdata(cmod);
  const auto res = xa_be_x64_compile_fn_with_tgt(
    afn,
    fn_lbl_map,
    data_map,
    cmod,
    nullptr,
    (!al_is_null(xa_cmod_sandbox_p(cmod))),
    target
  );
  if (al_truthy(xa_air_err_p(res))) {
    throw std::runtime_error(al_str(al_tail(res)));
  } else {
    const auto payload = al_tail(res);
    const auto new_cmod = al_nth(int64_t{1}, payload);
    const auto opt0 = xa_acr_c_peephole(al_head(payload), new_cmod, o2_p);
    const auto opt = al_if(al_truthy(preempt_p), [&]() { return xa_acr_inline_poll_x64(opt0, xa_air_fn_name(afn), nullptr); }, [&]() { return opt0; });
    const auto jtbl_map = al_if(al_truthy(preempt_p), [&]() { return xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, nullptr, AlMap{}); }, [&]() { return nullptr; });
    (void)(xa_acr_c_verify_user_ir(
      xa_air_fn_name(afn),
      al_if(al_is_null(xa_cmod_xcmdbg(new_cmod)), [&]() { return opt; }, [&]() { return xa_acr_c_drop_dbg_lbls(opt, nullptr); }),
      jtbl_map,
      preempt_p,
      nullptr
    ));
    return al_cons(opt, xa_par_reset_code(new_cmod));
  }
}

/// `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
/// post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
// local
[[nodiscard]] AlVal xa_acr_c_drop_dbg_lbls(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_acr_c_drop_dbg_lbls(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_pair(ins) &&
          al_equal(al_head(ins), int64_t{0}) &&
          al_is_str(al_nth(int64_t{1}, ins)) &&
          (al_string_find(al_nth(int64_t{1}, ins), "xdbg_", int64_t{0}) == int64_t{0})) {
          return acc;
        } else {
          return al_cons(ins, acc);
        }
      }()
    );
  }
}

/// Stream checked non-top user definitions sequentially, retaining their maximum frame claim.
// local
[[nodiscard]] AlVal xa_acr_c_compile_user_fns_seq(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto o2_p, auto preempt_p, auto target, auto sst, auto mf) {
  if (al_is_null(funcs)) {
    return al_list(cmod, sst, mf);
  } else {
    const auto r = xa_acr_c_compile_one(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      o2_p,
      preempt_p,
      target
    );
    const auto ir = al_head(r);
    return xa_acr_c_compile_user_fns_seq(
      al_tail(funcs),
      fn_lbl_map,
      data_map,
      al_tail(r),
      o2_p,
      preempt_p,
      target,
      xa_stream_add_fn_ir(ir, int64_t{4194304}, sst),
      xa_acr_c_max_frame(mf, ir)
    );
  }
}

/// Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions.
// local
[[nodiscard]] AlVal xa_acr_c_par_compile_user_loop(auto funcs, auto fn_lbl_map, auto data_map, auto mod, auto o2_p, auto preempt_p, auto target, auto sst, auto sdefs, auto mf) {
  if (al_is_null(funcs)) {
    return al_list(mod, sst, sdefs, mf);
  } else {
    const auto r = xa_acr_c_compile_one(al_head(funcs), fn_lbl_map, data_map, mod, o2_p, preempt_p, target);
    const auto opt = al_head(r);
    const auto nmod = al_tail(r);
    const auto streamed = xa_par_stream_fn(opt, sst, sdefs);
    return xa_acr_c_par_compile_user_loop(
      al_tail(funcs),
      fn_lbl_map,
      data_map,
      nmod,
      o2_p,
      preempt_p,
      target,
      al_head(streamed),
      al_tail(streamed),
      xa_acr_c_max_frame(mf, opt)
    );
  }
}

/// Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order.
// local
[[nodiscard]] AlVal xa_acr_c_push_str_pk_rev(auto s, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_acr_c_push_str_pk_rev(s, al_fx_sub(i, int64_t{1}), al_cons(xa_pk1(al_at(s, i)), acc));
  }
}

/// Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
/// for xa-par-pack-cacc without modifying stock xa_comp_mod.
// local
[[nodiscard]] AlVal xa_acr_c_norm_cacc_strs(auto cacc, auto acc) {
  if (al_is_null(cacc)) {
    return al_reverse(acc);
  } else {
    const auto el = al_head(cacc);
    if (al_is_str(el)) {
      return xa_acr_c_norm_cacc_strs(
        al_tail(cacc),
        xa_acr_c_push_str_pk_rev(el, al_fx_sub(al_len(el), int64_t{1}), acc)
      );
    } else {
      return xa_acr_c_norm_cacc_strs(al_tail(cacc), al_cons(el, acc));
    }
  }
}

/// Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim.
[[nodiscard]] AlVal xa_acr_c_par_compile_user_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto mod1b = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto o2_p = al_nth(int64_t{5}, task);
  const auto preempt_p = al_nth(int64_t{6}, task);
  const auto m0 = xa_cmod_upd(
    mod1b,
    al_sym(":code"),
    nullptr,
    al_sym(":cold"),
    nullptr,
    al_sym(":id"),
    base_id,
    al_sym(":lams"),
    nullptr,
    al_sym(":symord"),
    nullptr,
    al_sym(":strord"),
    nullptr,
    al_sym(":bigord"),
    nullptr,
    al_sym(":quos"),
    nullptr,
    al_sym(":data"),
    nullptr
  );
  const auto target = xa_air_ra_target_x64();
  const auto res = xa_acr_c_par_compile_user_loop(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    o2_p,
    preempt_p,
    target,
    xa_stream_new(int64_t{0}, nullptr),
    nullptr,
    int64_t{0}
  );
  const auto mf_mod = al_nth(int64_t{0}, res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto sdefs = al_nth(int64_t{2}, res);
  const auto chunk_mf = al_nth(int64_t{3}, res);
  const auto cpos0 = al_head(csst);
  const auto cpad = xa_align32_pad(cpos0);
  const auto cpos = al_fx_add(cpos0, cpad);
  const auto cacc = xa_acr_c_norm_cacc_strs(xa_push_nops(cpad, al_nth(int64_t{2}, csst)), nullptr);
  const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed),
    sdefs,
    xa_cmod_xcmcold(mf_mod),
    xa_cmod_xcmsymord(mf_mod),
    xa_cmod_xcmstrord(mf_mod),
    xa_cmod_xcmbigord(mf_mod),
    xa_cmod_xcmquos(mf_mod),
    xa_cmod_xcmdata(mf_mod),
    chunk_mf
  );
}

/// Fold the maximum frame byte claim across all parallel x86-64 worker chunk results.
// local
[[nodiscard]] AlVal xa_acr_c_fold_chunk_mf(auto res_vec, auto i, auto n, auto mf) {
  if (i >= n) {
    return mf;
  } else {
    const auto cmf = al_nth(int64_t{11}, al_at(res_vec, i));
    return xa_acr_c_fold_chunk_mf(
      res_vec,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((cmf > mf), [&]() { return cmf; }, [&]() { return mf; })
    );
  }
}

/// Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist.
// local
[[nodiscard]] AlVal xa_acr_c_compile_user_fns(auto funcs, auto mod_data, auto fn_lbl_map, auto data_map, auto cmod, auto o2_p, auto preempt_p, auto sst, auto mf) {
  const auto n_fns = xa_list_len(funcs);
  if ((n_fns >= int64_t{16}) && al_is_null(xa_cmod_sandbox_p(cmod))) {
    const auto cmodp = xa_air_preintern_data_loop(mod_data, cmod);
    const auto cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
    const auto nworkers = ((n_fns >= int64_t{32}) ? int64_t{8} : int64_t{4});
    const auto id0 = xa_cmod_xcmid(cmodp);
    const auto tasks = xa_air_split_chunks_rr(
      funcs,
      nworkers,
      id0,
      int64_t{10000000},
      cmodw,
      fn_lbl_map,
      data_map,
      o2_p,
      preempt_p
    );
    const auto res_vec = al_pmap(xa_acr_c_par_compile_user_chunk, tasks);
    const auto mf1 = xa_acr_c_fold_chunk_mf(res_vec, int64_t{0}, al_len(res_vec), mf);
    const auto pos0 = al_head(sst);
    const auto pad0 = xa_align32_pad(pos0);
    const auto pos0a = al_fx_add(pos0, pad0);
    const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst));
    const auto merged = xa_par_merge_chunks_opts(
      res_vec,
      int64_t{0},
      cmodp,
      int64_t{4194304},
      pos0a,
      al_nth(int64_t{1}, sst),
      acc0a,
      xa_cmod_xcmcold(cmodp),
      xa_cmod_xcmsyms(cmodp),
      xa_cmod_xcmsymord(cmodp),
      xa_cmod_xcmstrs(cmodp),
      xa_cmod_xcmstrord(cmodp),
      xa_cmod_xcmbigs(cmodp),
      xa_cmod_xcmbigord(cmodp),
      xa_cmod_xcmquos(cmodp),
      xa_cmod_xcmdata(cmodp),
      true
    );
    return al_list(al_head(merged), al_tail(merged), mf1);
  } else {
    return xa_acr_c_compile_user_fns_seq(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      o2_p,
      preempt_p,
      xa_air_ra_target_x64(),
      sst,
      mf
    );
  }
}

/// Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive.
// local
[[nodiscard]] AlVal xa_acr_c_compile_opt_fns(auto opt_fns, auto opt_data, auto merged_lbls, auto opt_dm, auto cmod0d, auto sst2) {
  const auto n_opt = xa_list_len(opt_fns);
  if ((n_opt >= int64_t{16}) && al_is_null(xa_cmod_sandbox_p(cmod0d))) {
    const auto cmodp = xa_air_preintern_data_loop(opt_data, cmod0d);
    const auto cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
    const auto nworkers = ((n_opt >= int64_t{32}) ? int64_t{8} : int64_t{4});
    const auto id0 = xa_cmod_xcmid(cmodp);
    const auto tasks = xa_air_split_chunks_rr(
      opt_fns,
      nworkers,
      id0,
      int64_t{10000000},
      cmodw,
      merged_lbls,
      opt_dm,
      nullptr,
      nullptr
    );
    const auto res_vec = al_pmap(xa_air_par_compile_chunk, tasks);
    const auto pos0 = al_head(sst2);
    const auto pad0 = xa_align32_pad(pos0);
    const auto pos0a = al_fx_add(pos0, pad0);
    const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst2));
    return xa_par_merge_chunks_opts(
      res_vec,
      int64_t{0},
      cmodp,
      int64_t{4194304},
      pos0a,
      al_nth(int64_t{1}, sst2),
      acc0a,
      xa_cmod_xcmcold(cmodp),
      xa_cmod_xcmsyms(cmodp),
      xa_cmod_xcmsymord(cmodp),
      xa_cmod_xcmstrs(cmodp),
      xa_cmod_xcmstrord(cmodp),
      xa_cmod_xcmbigs(cmodp),
      xa_cmod_xcmbigord(cmodp),
      xa_cmod_xcmquos(cmodp),
      xa_cmod_xcmdata(cmodp),
      true
    );
  } else {
    return xa_air_compile_fns_loop(opt_fns, merged_lbls, opt_dm, cmod0d, nullptr, sst2);
  }
}

/// Collect sequential top-init IR while retaining its contribution to the frame guard.
// local
[[nodiscard]] AlVal xa_acr_c_compile_top_fns(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto o2_p, auto preempt_p, auto target, auto acc, auto mf) {
  if (al_is_null(funcs)) {
    return al_list(cmod, al_reverse(acc), mf);
  } else {
    const auto r = xa_acr_c_compile_one(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      o2_p,
      preempt_p,
      target
    );
    const auto ir = al_head(r);
    return xa_acr_c_compile_top_fns(
      al_tail(funcs),
      fn_lbl_map,
      data_map,
      al_tail(r),
      o2_p,
      preempt_p,
      target,
      al_cons(ir, acc),
      xa_acr_c_max_frame(mf, ir)
    );
  }
}

/// Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
/// label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
// local
[[nodiscard]] AlVal xa_acr_c_patch_max_frame(auto xs, auto mf, auto acc) {
  if (al_is_null(xs)) {
    throw std::runtime_error(al_str("acr-compile: acr_max_frame missing from the ACR runtime .data"));
  } else if (al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), "acr_max_frame")) {
    if (al_is_pair(al_tail(xs)) &&
      al_is_pair(al_head(al_tail(xs))) &&
      al_equal(al_head(al_head(al_tail(xs))), int64_t{46})) {
      return xa_append_fast(
        al_reverse(acc),
        al_cons(al_head(xs), al_cons(al_list(int64_t{46}, mf), al_tail(al_tail(xs))))
      );
    } else {
      throw std::runtime_error(al_str("acr-compile: acr_max_frame is not followed by a quad"));
    }
  } else {
    return xa_acr_c_patch_max_frame(al_tail(xs), mf, al_cons(al_head(xs), acc));
  }
}

/// Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
/// prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
// local
[[nodiscard]] AlVal xa_acr_c_switch_prefetch_bytes() {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{24}),
    al_bytes_byte(int64_t{14}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{24}),
    al_bytes_byte(int64_t{10}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{24}),
    al_bytes_byte(int64_t{138}),
    al_bytes_u32(int64_t{122880})
  ));
}

/// Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
/// Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
// local
[[nodiscard]] AlVal xa_acr_c_patch_switch_loop(auto xs, auto in_sw, auto done, auto acc) {
  if (al_is_null(xs)) {
    if (al_truthy(done)) {
      return al_reverse(acc);
    } else {
      throw std::runtime_error(al_str("acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection"));
    }
  } else if ((!al_truthy(done)) &&
    (al_equal(al_head(xs), al_list(xa_op_id("label"), "rt_acr_ctx_switch")) ||
      al_equal(al_head(xs), al_list("label", "rt_acr_ctx_switch")))) {
    return xa_acr_c_patch_switch_loop(al_tail(xs), true, nullptr, al_cons(al_head(xs), acc));
  } else if (al_truthy(in_sw) &&
    (!al_truthy(done)) &&
    (al_equal(al_head(xs), al_list(xa_op_id("push"), int64_t{5})) ||
      al_equal(al_head(xs), al_list("push", int64_t{5})))) {
    return xa_acr_c_patch_switch_loop(
      al_tail(xs),
      nullptr,
      true,
      al_cons(al_head(xs), al_cons(al_list(xa_op_id("ascii"), xa_acr_c_switch_prefetch_bytes()), acc))
    );
  } else {
    return xa_acr_c_patch_switch_loop(al_tail(xs), in_sw, done, al_cons(al_head(xs), acc));
  }
}

/// Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list.
// local
[[nodiscard]] AlVal xa_acr_c_patch_switch_ir(auto asm_ir) {
  return xa_acr_c_patch_switch_loop(asm_ir, nullptr, nullptr, nullptr);
}

/// Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
/// (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
[[nodiscard]] AlVal xa_acr_cl_len_set_form(auto w_sym, auto out_sym) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cl_ls"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("cl_ls"), int64_t{0}),
      sexp(al_sym("set!"), al_unquote(out_sym), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl_ld"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ls"), int64_t{128000})),
                int64_t{0}
              ),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ls"), int64_t{127936})),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_unquote(out_sym),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cl_ld"), int64_t{0}),
            al_sym("cl_ld"),
            int64_t{0}
          )
        )
      )
    )
  ));
}

/// Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
/// Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
[[nodiscard]] AlVal xa_acr_cl_owner_depth_form(auto w_sym, auto out_sym) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_ds"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cl_db"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ds"), int64_t{128064})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_dc"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ds"), int64_t{128072})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("cl_db"), al_sym("cl_dc")),
      sexp(al_sym("set!"), al_unquote(out_sym), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl_dt"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ds"), int64_t{127936})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ds"), int64_t{128072})),
          int64_t{0},
          al_sym("cl_dt")
        ),
        sexp(
          al_sym("set!"),
          al_unquote(out_sym),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cl_db"), al_sym("cl_dt")),
            sexp(al_sym("-"), al_sym("cl_db"), al_sym("cl_dt")),
            int64_t{0}
          )
        )
      )
    )
  ));
}

/// Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
/// Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
[[nodiscard]] AlVal xa_acr_cl_owner_empty_form(auto w_sym, auto empty_sym) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_es"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cl_eb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_es"), int64_t{128064})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_ec"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_es"), int64_t{128072})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("cl_eb"), al_sym("cl_ec")),
      sexp(al_sym("set!"), al_unquote(empty_sym), int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym(">"),
          al_sym("cl_eb"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_es"), int64_t{128000})),
            int64_t{0}
          )
        ),
        sexp(al_sym("set!"), al_unquote(empty_sym), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cl_et"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_es"), int64_t{127936})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_es"), int64_t{128072})),
            int64_t{0},
            al_sym("cl_et")
          ),
          sexp(
            al_sym("set!"),
            al_unquote(empty_sym),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("cl_eb"), al_sym("cl_et")),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      )
    )
  ));
}

/// Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
/// CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
/// idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
/// keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
[[nodiscard]] AlVal xa_acr_cl_push_ex_form(auto w_sym, auto act_sym, auto held_lock_p, auto pub_all_p) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_ps"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cl_pb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128064})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_pt"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128072})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cl_pb"), al_sym("cl_pt")), int64_t{256}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("cl_pt"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{127936})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128072})),
          int64_t{0},
          al_sym("cl_pt")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), sexp(al_sym("-"), al_sym("cl_pb"), al_sym("cl_pt")), int64_t{256}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cl_nb"), al_sym("i64"), sexp(al_sym("+"), al_sym("cl_pb"), int64_t{1})),
          sexp(
            al_sym("cl_sp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128000})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128128})),
          sexp(al_sym("and"), al_sym("cl_pb"), int64_t{255}),
          int64_t{8},
          int64_t{0},
          al_unquote(act_sym)
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128064})),
          int64_t{0},
          al_sym("cl_nb")
        ),
        al_unquote([&]() -> AlVal {
          if (al_truthy(pub_all_p)) {
            return al_quasiquote(sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128000})),
              int64_t{0},
              al_sym("cl_nb")
            ));
          } else {
            return al_quasiquote(sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128000})),
                int64_t{0},
                al_sym("cl_nb")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cl_nb"), al_sym("cl_sp")), int64_t{16}),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ps"), int64_t{128000})),
                  int64_t{0},
                  sexp(al_sym("-"), al_sym("cl_nb"), int64_t{8})
                )
              )
            ));
          }
        }())
      ),
      al_unquote([&]() -> AlVal {
        if (al_truthy(held_lock_p)) {
          return al_quasiquote(sexp(
            al_sym("call-void"),
            "rt_acr_runq_push_locked",
            al_unquote(w_sym),
            al_unquote(act_sym)
          ));
        } else {
          return al_quasiquote(sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_unquote(w_sym))
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_runq_push_locked",
              al_unquote(w_sym),
              al_unquote(act_sym)
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
              int64_t{0},
              int64_t{0}
            )
          ));
        }
      }())
    )
  ));
}

/// Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle).
[[nodiscard]] AlVal xa_acr_cl_push_form(auto w_sym, auto act_sym, auto held_lock_p) {
  return xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, nullptr);
}

/// Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders).
[[nodiscard]] AlVal xa_acr_cl_push_pub_form(auto w_sym, auto act_sym, auto held_lock_p) {
  return xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, true);
}

/// Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
/// Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
/// items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
/// any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
[[nodiscard]] AlVal xa_acr_cl_pop_bottom_form(auto w_sym, auto out_sym) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_bs"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cl_b0"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_s0"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("cl_b0"), al_sym("cl_s0")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cl_b"), al_sym("i64"), sexp(al_sym("-"), al_sym("cl_b0"), int64_t{1}))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
          int64_t{0},
          al_sym("cl_b")
        ),
        sexp(
          al_sym("set!"),
          al_unquote(out_sym),
          sexp(
            al_sym("loadx"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128128})),
            sexp(al_sym("and"), al_sym("cl_b"), int64_t{255}),
            int64_t{8},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("cl_b"), al_sym("cl_s0")),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
            int64_t{0},
            al_sym("cl_b")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym(">"),
          al_sym("cl_s0"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128072})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cl_av"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                al_sym("cl_s0"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128072})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("cl_idle"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("cl_tk0"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("cl_av"), int64_t{1}), int64_t{1})
            ),
            sexp(
              al_sym("cl_tk"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cl_idle"), int64_t{0}),
                int64_t{1},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cl_tk0"), int64_t{1}),
                  int64_t{1},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("cl_tk0"), int64_t{8}),
                    int64_t{8},
                    al_sym("cl_tk0")
                  )
                )
              )
            ),
            sexp(
              al_sym("cl_ns"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("cl_s0"), al_sym("cl_tk"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
            int64_t{0},
            al_sym("cl_ns")
          ),
          sexp(al_sym("fence")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_t"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{127936})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128072})),
              int64_t{0},
              al_sym("cl_t")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cl_t"), al_sym("cl_ns")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("cl_p"), al_sym("i64"), sexp(al_sym("-"), al_sym("cl_s0"), int64_t{1}))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
                  int64_t{0},
                  al_sym("cl_p")
                ),
                sexp(
                  al_sym("set!"),
                  al_unquote(out_sym),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128128})),
                    sexp(al_sym("and"), al_sym("cl_p"), int64_t{255}),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("cl_t"), sexp(al_sym("-"), al_sym("cl_s0"), int64_t{1})),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cl_p"), al_sym("i64"), sexp(al_sym("-"), al_sym("cl_s0"), int64_t{1}))),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("cl_t"), int64_t{1})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
                    int64_t{0},
                    al_sym("cl_p")
                  ),
                  sexp(
                    al_sym("set!"),
                    al_unquote(out_sym),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128128})),
                      sexp(al_sym("and"), al_sym("cl_p"), int64_t{255}),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cl_t"), sexp(al_sym("-"), al_sym("cl_s0"), int64_t{1})),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cl_a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128128})),
                          sexp(al_sym("and"), al_sym("cl_t"), int64_t{255}),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("_cl_o"), al_sym("i64")), sexp(al_sym("cl_ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{127936})),
                        int64_t{0},
                        al_sym("cl_t"),
                        sexp(al_sym("+"), al_sym("cl_t"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("cl_t"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("cl_t"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128072})),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("cl_t"), int64_t{1})
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("cl_ok"),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                                  int64_t{152}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{130304})),
                                  int64_t{0}
                                ),
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("xadd"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                              int64_t{160},
                              int64_t{1}
                            )
                          ),
                          sexp(al_sym("set!"), al_unquote(out_sym), al_sym("cl_a"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128000})),
                      int64_t{0},
                      al_sym("cl_t")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_bs"), int64_t{128064})),
                      int64_t{0},
                      al_sym("cl_t")
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
}

/// Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
/// Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
[[nodiscard]] AlVal xa_acr_cl_pop_top_form(auto w_sym, auto out_sym) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_ts"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("cl_tb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128064})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym(">"),
        al_sym("cl_tb"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128072})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl_sp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128000})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("cl_sp"), al_sym("cl_tb")),
            sexp(
              al_sym("<="),
              al_sym("cl_sp"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{127936})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("cl_sp"), al_sym("cl_tb")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128000})),
              int64_t{0},
              al_sym("cl_sp")
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_tt"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{127936})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("cl_tt"), al_sym("cl_sp")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128072})),
                  int64_t{0},
                  al_sym("cl_tt")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cl_sp"), al_sym("cl_tb")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("cl_sp"), al_sym("cl_tb")),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128000})),
                      int64_t{0},
                      al_sym("cl_sp")
                    ),
                    sexp(al_sym("continue"))
                  )
                ),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cl_ta"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128128})),
                    sexp(al_sym("and"), al_sym("cl_tt"), int64_t{255}),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("_cl_to"), al_sym("i64")), sexp(al_sym("cl_tok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{127936})),
                  int64_t{0},
                  al_sym("cl_tt"),
                  sexp(al_sym("+"), al_sym("cl_tt"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  al_sym("cl_tok"),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{128072})),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("cl_tt"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("+"), al_sym("cl_tt"), int64_t{1}), al_sym("cl_tb")),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                            int64_t{152}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cl_ts"), int64_t{130304})),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                        int64_t{160},
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("set!"), al_unquote(out_sym), al_sym("cl_ta")),
                    sexp(al_sym("break"))
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
}

/// Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
/// (tc+127944) into w+56 while holding w.lock.
[[nodiscard]] AlVal xa_acr_cl_flush_load_locked_form(auto w_sym, auto tc_sym) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cl_ld"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{127576})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_so"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{127944})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("xchg"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{127944})),
            int64_t{0},
            int64_t{0}
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("cl_ld"), int64_t{0}),
        sexp(al_sym("!="), al_sym("cl_so"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cl_ld"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{127576})),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{56},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
              int64_t{56}
            ),
            sexp(al_sym("-"), al_sym("cl_ld"), al_sym("cl_so"))
          )
        )
      )
    )
  ));
}

/// Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
/// when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
/// 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
/// room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
[[nodiscard]] AlVal xa_acr_cl_drain_ovf_unlock_form(auto w_sym, auto tc_sym, auto act_sym) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cl_hd"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("cl_ovf"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
          int64_t{152}
        )
      ),
      sexp(
        al_sym("cl_b"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128064})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cl_t"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{127936})),
          int64_t{0}
        )
      ),
      sexp(al_sym("cl_batch"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128072})),
      int64_t{0},
      al_sym("cl_t")
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("cl_hd"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym(">"), al_sym("streak"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
              int64_t{128}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cl_nx0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
                int64_t{56}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
            int64_t{8},
            al_sym("cl_nx0")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cl_nx0"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
              int64_t{16},
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_runq_dec_locked", al_unquote(w_sym), int64_t{1}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_unquote(act_sym), al_sym("cl_hd")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
            int64_t{16},
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cl_room"),
              al_sym("i64"),
              sexp(al_sym("-"), int64_t{256}, sexp(al_sym("-"), al_sym("cl_b"), al_sym("cl_t")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("cl_ovf"), int64_t{0}),
              sexp(al_sym("<="), al_sym("cl_ovf"), al_sym("cl_room"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("cl_batch"), al_sym("cl_hd")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{8},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{16},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{152},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("cl_ovf"), int64_t{1}),
                  sexp(al_sym("<="), al_sym("cl_b"), al_sym("cl_t")),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{130304})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                  int64_t{160},
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cl_lim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("cl_room"), int64_t{16}),
                    int64_t{16},
                    al_sym("cl_room")
                  )
                ),
                sexp(
                  al_sym("cl_cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
                    int64_t{56}
                  )
                ),
                sexp(al_sym("cl_dr"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
                int64_t{56},
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_unquote(act_sym), al_sym("cl_hd")),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("cl_cur"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("cl_dr"), al_sym("cl_lim"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cl_nx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cl_cur")),
                        int64_t{56}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cl_cur")),
                    int64_t{56},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128128})),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cl_b"), al_sym("cl_dr")), int64_t{255}),
                    int64_t{8},
                    int64_t{0},
                    al_sym("cl_cur")
                  ),
                  sexp(al_sym("set!"), al_sym("cl_dr"), sexp(al_sym("+"), al_sym("cl_dr"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("cl_cur"), al_sym("cl_nx"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{8},
                al_sym("cl_cur")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cl_cur"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                  int64_t{16},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cl_rem"),
                    al_sym("i64"),
                    sexp(al_sym("-"), al_sym("cl_ovf"), sexp(al_sym("+"), al_sym("cl_dr"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                  int64_t{152},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("cl_rem"), int64_t{0}),
                    al_sym("cl_rem"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cl_hd")),
                int64_t{16},
                int64_t{1}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cl_dr"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cl_nb"), al_sym("i64"), sexp(al_sym("+"), al_sym("cl_b"), al_sym("cl_dr")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128064})),
                    int64_t{0},
                    al_sym("cl_nb")
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128000})),
                    int64_t{0},
                    al_sym("cl_nb")
                  ),
                  sexp(al_sym("fence")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_unquote(w_sym))
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("cl_batch"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl_cur2"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cl_batch")),
              int64_t{56}
            )
          ),
          sexp(al_sym("cl_dr2"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cl_batch")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_unquote(act_sym), al_sym("cl_batch")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cl_batch")),
          int64_t{16},
          int64_t{1}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cl_cur2"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_nx2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cl_cur2")),
                  int64_t{56}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cl_cur2")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128128})),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cl_b"), al_sym("cl_dr2")), int64_t{255}),
              int64_t{8},
              int64_t{0},
              al_sym("cl_cur2")
            ),
            sexp(al_sym("set!"), al_sym("cl_dr2"), sexp(al_sym("+"), al_sym("cl_dr2"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("cl_cur2"), al_sym("cl_nx2"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cl_dr2"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_nb2"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("cl_b"), al_sym("cl_dr2"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128064})),
              int64_t{0},
              al_sym("cl_nb2")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(tc_sym), int64_t{128000})),
              int64_t{0},
              al_sym("cl_nb2")
            ),
            sexp(al_sym("fence")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_unquote(w_sym))
            )
          )
        )
      )
    )
  ));
}

/// Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
/// (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
[[nodiscard]] AlVal xa_acr_cl_steal_victim_form(auto w_sym, auto wid_sym, [[maybe_unused]] auto victim_sym, auto v_stc_sym, auto v_cl_sym, auto snap_sym) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("cl_want"),
        al_sym("i64"),
        sexp(al_sym("shr"), al_unquote(v_cl_sym), int64_t{1})
      ),
      sexp(
        al_sym("cl_lim"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("cl_want"), int64_t{1}),
          int64_t{1},
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cl_want"), int64_t{16}),
            int64_t{16},
            al_sym("cl_want")
          )
        )
      ),
      sexp(al_sym("cl_got"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("cl_fail"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("cl_first"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("and"),
        sexp(al_sym("<"), al_sym("cl_got"), al_sym("cl_lim")),
        sexp(al_sym("<"), al_sym("cl_fail"), int64_t{3})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cl_st"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(v_stc_sym), int64_t{127936})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cl_ss"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(v_stc_sym), int64_t{128000})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("cl_st"), al_sym("cl_ss")),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cl_sa"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(v_stc_sym), int64_t{128128})),
                  sexp(al_sym("and"), al_sym("cl_st"), int64_t{255}),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_cl_so"), al_sym("i64")), sexp(al_sym("cl_sok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(v_stc_sym), int64_t{127936})),
                int64_t{0},
                al_sym("cl_st"),
                sexp(al_sym("+"), al_sym("cl_st"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                al_sym("cl_sok"),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cl_fail"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(v_stc_sym), int64_t{127944})),
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cl_sa")),
                    int64_t{8},
                    al_unquote(wid_sym)
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cl_sa")),
                    int64_t{56},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("cl_first"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cl_sa")),
                        int64_t{16},
                        int64_t{1}
                      ),
                      sexp(al_sym("set!"), al_sym("cl_first"), al_sym("cl_sa"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cl_sa")),
                        int64_t{16},
                        int64_t{0}
                      ),
                      al_unquote(xa_acr_cl_push_pub_form(w_sym, al_sym("cl_sa"), nullptr))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cl_got"), sexp(al_sym("+"), al_sym("cl_got"), int64_t{1}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("cl_fail"),
                  sexp(al_sym("+"), al_sym("cl_fail"), int64_t{1})
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("cl_first"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(snap_sym)),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cl_ldp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_unquote(w_sym)),
                  int64_t{48}
                ),
                int64_t{127576}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cl_ldp")),
            int64_t{0},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cl_ldp")),
                int64_t{0}
              ),
              al_sym("cl_got")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cl_got"), int64_t{1}),
          sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_unquote(w_sym)),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_unquote(v_cl_sym), al_sym("cl_got")),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_unquote(w_sym))
          )
        ),
        sexp(al_sym("ret"), al_sym("cl_first"))
      )
    )
  ));
}

/// Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
/// next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
[[nodiscard]] AlVal xa_acr_cl_park_io_switch_form() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("ntc"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("next")),
          int64_t{32}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{16},
      int64_t{5}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{120},
      sexp(
        al_sym("+"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{120}
        ),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{128},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122896})),
      int64_t{0},
      al_sym("w")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("next")),
      int64_t{16},
      int64_t{1}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122912})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122928})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc"), int64_t{122880})),
      int64_t{0},
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("next")),
            int64_t{192}
          ),
          int64_t{2}
        ),
        int64_t{0},
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slice_budget")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{88},
      al_sym("next")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{96},
      sexp(al_sym("-"), al_sym("w"), int64_t{64})
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{120},
      sexp(al_sym("+"), al_sym("streak"), int64_t{1})
    ),
    sexp(al_sym("set!"), al_sym("handed"), int64_t{1}),
    sexp(
      al_sym("call-void"),
      "rt_acr_ctx_switch",
      sexp(al_sym("+"), al_sym("act"), int64_t{24}),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("next")),
        int64_t{24}
      ),
      al_sym("ntc")
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("w2"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("w2"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("prev"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w2")), int64_t{96})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w2")),
                int64_t{96},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("prev")),
                int64_t{64},
                int64_t{0}
              )
            )
          )
        )
      )
    )
  );
}

/// Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
/// Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
/// When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
/// woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
[[nodiscard]] AlVal xa_acr_cl_park_io_handoff_form() {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("stc"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
      ),
      sexp(
        al_sym("th0"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{24}
        )
      ),
      sexp(
        al_sym("slim"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126472})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("th0"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("th0")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            )
          ),
          int64_t{15},
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{80}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            int64_t{127},
            int64_t{63}
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
          int64_t{0}
        ),
        sexp(al_sym("<"), al_sym("streak"), al_sym("slim")),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{144}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("impl"),
          sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{8}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{80}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{192}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("<="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128064})),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128072})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("oa_p")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_poll_shard",
                  al_sym("w"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  al_sym("oa_p")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("next"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("oa_p")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("next"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("next"), al_sym("act")),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("act")),
                            int64_t{216}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("next")),
                            int64_t{24}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("next")),
                            int64_t{32}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("xchg"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("w")),
                              int64_t{0},
                              int64_t{1}
                            ),
                            int64_t{0}
                          ),
                          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{216}
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("next")),
                              int64_t{16},
                              int64_t{0}
                            ),
                            sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("next")),
                            sexp(
                              al_sym("store-rel"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("w")),
                              int64_t{0},
                              int64_t{0}
                            ),
                            sexp(al_sym("continue"))
                          )
                        ),
                        al_unquote(xa_acr_cl_park_io_switch_form())
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("xchg"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("w")),
                              int64_t{0},
                              int64_t{1}
                            ),
                            int64_t{0}
                          ),
                          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("next")),
                          int64_t{16},
                          int64_t{0}
                        ),
                        sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("next")),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("w")),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("act")),
                              int64_t{216}
                            ),
                            int64_t{0}
                          ),
                          sexp(al_sym("continue"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("act")),
                            int64_t{216}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("continue"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("w")),
                            int64_t{8}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128080})),
                          int64_t{0},
                          int64_t{1}
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("handed"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{8}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{216}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("next"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("next"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("next"), al_sym("act")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("next")),
                      int64_t{24}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("next")),
                      int64_t{32}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nxt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("next")),
                        int64_t{56}
                      )
                    ),
                    sexp(
                      al_sym("ql_d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{152}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("next")),
                    int64_t{56},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{8},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{152},
                    al_sym("ql_d")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ql_d"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("<="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128064})),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127936})),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{160},
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("nxt"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{16},
                      int64_t{0}
                    )
                  ),
                  al_unquote(xa_acr_cl_park_io_switch_form())
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("handed"), int64_t{0}),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128064})),
                int64_t{0}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128072})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("next"), al_sym("i64"), int64_t{0})),
            al_unquote(xa_acr_cl_pop_top_form(al_sym("w"), al_sym("next"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("next"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("next"), al_sym("act")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("next")),
                      int64_t{24}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("next")),
                      int64_t{32}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{216}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("next"), true)),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("continue"))
                    )
                  ),
                  al_unquote(xa_acr_cl_park_io_switch_form())
                ),
                al_unquote(xa_acr_cl_push_form(al_sym("w"), al_sym("next"), nullptr))
              )
            )
          )
        )
      )
    )
  ));
}

/// Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation.
// local
[[nodiscard]] AlVal xa_acr_c_full_manifest() {
  return xa_acr_c_full_manifest_r15(nullptr);
}

/// Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
/// touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
/// epoll_pwait2 return -ENOSYS without a syscall).
// local
[[nodiscard]] AlVal xa_acr_c_full_manifest_r15(auto r15_p) {
  const auto all_forms = xa_append_fast(
    xa_acr_rt_forms(),
    xa_append_fast(
      xa_acr_dio_forms(),
      xa_append_fast(
        xa_acr_reactor_forms(),
        xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms())
      )
    )
  );
  const auto all_sigs = xa_append_fast(
    xa_acr_rt_expected_sigs(),
    xa_append_fast(
      xa_acr_dio_expected_sigs(),
      xa_append_fast(
        xa_acr_reactor_expected_sigs(),
        xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
      )
    )
  );
  const auto all_asm = xa_append_fast(
    xa_acr_c_patch_switch_ir(al_if(al_truthy(r15_p), [&]() { return xa_acr_rt_asm_ir_r15(); }, [&]() { return xa_acr_rt_asm_ir(); })),
    al_if(al_truthy(r15_p), [&]() { return xa_acr_reactor_x64_asm_ir_android(); }, [&]() { return xa_acr_reactor_x64_asm_ir(); })
  );
  const auto all_roots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true));
  const auto all_data = xa_append_fast(
    xa_acr_rt_data_ir(),
    xa_append_fast(
      xa_acr_dio_data_ir(),
      xa_append_fast(
        xa_acr_reactor_data_ir(),
        xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
      )
    )
  );
  const auto all_dlbls = xa_append_fast(
    xa_acr_rt_data_labels(),
    xa_append_fast(
      xa_acr_dio_data_labels(),
      xa_append_fast(
        xa_acr_reactor_data_labels(),
        xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
      )
    )
  );
  const auto all_relocs = xa_append_fast(
    xa_acr_rt_reloc_targets(),
    xa_append_fast(
      xa_acr_dio_reloc_targets(),
      xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
    )
  );
  return xa_acr_mk_manifest(
    "xa_acr_runtime_dio_reactor_par",
    all_forms,
    all_sigs,
    nullptr,
    all_asm,
    all_roots,
    all_data,
    all_dlbls,
    all_relocs
  );
}

/// ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
/// `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
/// prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_front_opts(auto forms, auto o2_p, auto preempt_p, auto jit_msg, auto caps_str, auto contracts, auto dbg) {
  if (al_equal(caps_str, "all") && al_is_null(contracts) && al_is_null(dbg)) {
    return xa_acr_front(forms, o2_p, preempt_p, jit_msg);
  } else {
    const auto cmod00 = xa_air_prep_cmod_opts(
      forms,
      caps_str,
      true,
      nullptr,
      true,
      o2_p,
      contracts,
      nullptr,
      true
    );
    const auto cmod01 = al_if(al_is_null(dbg), [&]() { return cmod00; }, [&]() { return xa_cmod_upd(cmod00, al_sym(":dbg"), dbg); });
    const auto cmod0 = al_if(al_truthy(preempt_p), [&]() { return xa_cmod_with_acr_preempt(cmod01); }, [&]() { return cmod01; });
    const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
    const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod0)), xa_list_len(xa_cmod_xcmtops(cmod0)));
    const auto par_p = (al_is_null(xa_cmod_sandbox_p(cmod0)) &&
      al_is_null(xa_cmod_caps(cmod0)) &&
      (n_f0 >= int64_t{160}) &&
      al_is_null(xa_air_wproof_module_proposals_p(cmod0)));
    const auto lw = xa_acr_c_front_lower(cmod0, top_fn, xa_air_build_fn_lbl_map(cmod0, top_fn), par_p);
    const auto cmod0b = al_nth(int64_t{1}, lw);
    const auto lmod = al_nth(int64_t{3}, lw);
    if (al_truthy(xa_air_rt_mod_uses_jit_p(lmod))) {
      throw std::runtime_error(al_str(jit_msg));
    } else {
      const auto pr = xa_acr_audit_and_rewrite_mod(
        lmod,
        cmod0b,
        xa_air_rt_collect_bclo_refs(lmod, cmod0b),
        preempt_p
      );
      return al_list(
        top_fn,
        al_nth(int64_t{0}, lw),
        cmod0b,
        al_nth(int64_t{2}, lw),
        al_nth(int64_t{0}, pr),
        al_nth(int64_t{1}, pr),
        al_nth(int64_t{2}, pr)
      );
    }
  }
}

/// Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
/// parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
/// lmod).
// local
[[nodiscard]] AlVal xa_acr_c_front_lower(auto cmod0, auto top_fn, auto fn_lbl_map0, auto par_p) {
  if (al_truthy(par_p)) {
    const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      const auto defs = al_nth(int64_t{1}, al_tail(sr));
      const auto n_defs = xa_list_len(defs);
      const auto tasks = xa_air_split_chunks_loop(
        defs,
        int64_t{0},
        int64_t{8},
        al_div(n_defs, int64_t{8}),
        al_mod(n_defs, int64_t{8}),
        int64_t{0},
        int64_t{1000000},
        al_nth(int64_t{0}, al_tail(sr)),
        top_fn,
        xa_air_l_cmod_pure_clo_p(cmod0, true),
        nullptr,
        nullptr,
        nullptr
      );
      const auto mpr = xa_air_merge_lower_chunks(
        al_pmap(xa_air_m4b_par_vhl_chunk, tasks),
        int64_t{0},
        nullptr,
        nullptr
      );
      const auto lfuncs = al_head(mpr);
      const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
      return al_list(
        fn_lbl_map,
        xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
        xa_air_build_data_map_loop(al_tail(mpr), AlMap{}),
        xa_air_mk_mod("module", al_tail(mpr), lfuncs, al_list("target-independent"))
      );
    }
  } else {
    const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
    const auto hmod = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(lr))) {
        throw std::runtime_error(al_str(al_tail(lr)));
      } else {
        return al_tail(lr);
      }
    }();
    const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
    const auto lfuncs = xa_air_mod_funcs(lmod);
    const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
    return al_list(
      fn_lbl_map,
      xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
      xa_air_build_data_map_loop(xa_air_mod_data(hmod), AlMap{}),
      lmod
    );
  }
}

/// Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
[[nodiscard]] AlVal xa_acr_c_gc_run_gate_x64(auto ir, auto seen, auto acc) {
  if (al_is_null(ir)) {
    if (al_truthy(seen)) {
      return al_reverse(acc);
    } else {
      throw std::runtime_error(al_str("acr-compile: rt_gc_entry call to rt_gc_run missing"));
    }
  } else if (al_equal(al_head(ir), al_list(int64_t{9}, "rt_gc_run")) ||
    al_equal(al_head(ir), al_list("call", "rt_gc_run"))) {
    return xa_acr_c_gc_run_gate_x64(
      al_tail(ir),
      true,
      al_cons(al_list(al_head(al_head(ir)), "rt_acr_gc_run"), acc)
    );
  } else {
    return xa_acr_c_gc_run_gate_x64(al_tail(ir), seen, al_cons(al_head(ir), acc));
  }
}

/// Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run.
// local
[[nodiscard]] AlVal xa_acr_c_stage2_rt(auto u_refs, auto cmod0b, auto bclo_refs0) {
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
  const auto raw = xa_air_m4b_select_rt_raw_prep(
    u_refs,
    cmod0b,
    nullptr,
    bclo_refs0,
    nullptr,
    bclo_tbl,
    index,
    nullptr,
    nullptr
  );
  const auto rt_data = al_nth(int64_t{0}, raw);
  const auto rt_rforms = al_nth(int64_t{1}, raw);
  const auto rt_fn_lbl_map = al_nth(int64_t{3}, raw);
  const auto cli_main_p = xa_air_m4b_main_export_p(cmod0b);
  const auto tramp = xa_acr_c_gc_run_gate_x64(xa_air_m4b_trampoline_ir_opts(cli_main_p), nullptr, nullptr);
  const auto sst1a = xa_stream_add_ir(tramp, int64_t{4194304}, xa_stream_new(xa_elf_code_off(), nullptr));
  const auto stubs = xa_air_m4b_nonjit_stubs_ir(al_nth(int64_t{4}, raw));
  const auto sst1 = al_if(al_is_null(stubs), [&]() { return sst1a; }, [&]() { return xa_stream_add_ir(stubs, int64_t{4194304}, sst1a); });
  const auto rpr = xa_air_par_lower_compile_rt(
    rt_rforms,
    "x86-64",
    al_nth(int64_t{2}, raw),
    bclo_tbl,
    rt_data,
    rt_fn_lbl_map,
    nullptr,
    cmod0b,
    sst1,
    index
  );
  const auto bclo_refs = xa_air_m4b_merge_bclos(
    bclo_refs0,
    xa_air_rt_bclo_refs_from_fn_lists(al_nth(int64_t{2}, rpr), rt_data, nullptr, bclo_tbl)
  );
  return al_list(al_nth(int64_t{0}, rpr), al_nth(int64_t{1}, rpr), bclo_refs);
}

/// Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
/// Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
/// live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
/// merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
/// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
// local
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_user_forms(auto forms, auto o2_p, auto preempt_p, auto caps_str, auto contracts, auto dbg) {
  const auto fr = xa_acr_front_opts(
    forms,
    o2_p,
    preempt_p,
    "acr-compile: JIT-host compilation is not supported by the ACR runtime",
    caps_str,
    contracts,
    dbg
  );
  const auto top_fn = al_nth(int64_t{0}, fr);
  const auto fn_lbl_map0 = al_nth(int64_t{1}, fr);
  const auto cmod0b = al_nth(int64_t{2}, fr);
  const auto data_map = al_nth(int64_t{3}, fr);
  const auto lmod1 = al_nth(int64_t{4}, fr);
  const auto bclo_refs1 = al_nth(int64_t{5}, fr);
  const auto fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))));
  const auto man = xa_acr_c_full_manifest();
  const auto manifest = xa_acr_prepare_manifest(man);
  const auto stock_raw = al_tail(manifest);
  const auto vr = al_head(manifest);
  if (!al_truthy(xa_acr_ok_p(vr))) {
    throw std::runtime_error(al_str(al_tail(vr)));
  } else if (!al_is_null(xa_acr_man_bridge_map(man))) {
    throw std::runtime_error(al_str("acr-compile: unexpected bridge-map in bundled ACR runtime manifest"));
  } else {
    const auto vv = al_tail(vr);
    const auto opt_data = al_nth(int64_t{0}, vv);
    const auto opt_rforms0 = al_nth(int64_t{1}, vv);
    const auto opt_sigs = al_nth(int64_t{2}, vv);
    const auto opt_lbls = al_nth(int64_t{3}, vv);
    const auto asm_norm = al_nth(int64_t{4}, vv);
    const auto data_norm0 = al_nth(int64_t{5}, vv);
    const auto user_lfuncs = xa_air_mod_funcs(lmod1);
    const auto u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, nullptr);
    const auto has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0);
    const auto has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0);
    const auto opt_user_refs0 = xa_acr_add_stash_opt_refs(
      u_refs0,
      al_if(al_is_null(bclo_refs1), [&]() { return u_refs0; }, [&]() { return xa_rev_prepend(bclo_refs1, u_refs0); })
    );
    const auto opt_user_refs1 = al_cons("rt_acr_gc_run", opt_user_refs0);
    const auto opt_user_refs = al_if(al_truthy(preempt_p), [&]() { return al_cons("rt_acr_poll_slow", opt_user_refs1); }, [&]() { return opt_user_refs1; });
    const auto asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, nullptr);
    const auto shaken = xa_acr_shake_opt_bundle(
      opt_rforms0,
      data_norm0,
      asm_opt_refs,
      opt_user_refs,
      fn_lbl_map,
      "x86-64"
    );
    const auto opt_rforms = al_nth(int64_t{0}, shaken);
    const auto data_norm = al_nth(int64_t{1}, shaken);
    const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
    const auto merged_lbls = xa_acr_merge_map(opt_lbls, al_nth(int64_t{3}, stock_raw));
    const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, al_nth(int64_t{3}, shaken), merged_sigs);
    const auto opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
    [[maybe_unused]] const auto _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
    const auto opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged"));
    const auto ver = xa_acr_verify_mod_par(opt_lmod, true);
    if (al_is_null(al_nth(int64_t{0}, ver))) {
      throw std::runtime_error(al_str(al_cat("acr-compile: optional AIR verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, ver)))));
    } else {
      const auto u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), nullptr);
      const auto asm_refs = xa_acr_rt_stock_asm_refs();
      const auto u_refs = al_if(al_is_null(asm_refs), [&]() { return u_refs1; }, [&]() { return xa_append_fast(asm_refs, u_refs1); });
      const auto s2 = xa_acr_c_stage2_rt(u_refs, cmod0b, bclo_refs1);
      const auto cmod0d = al_nth(int64_t{0}, s2);
      const auto sst2 = al_nth(int64_t{1}, s2);
      const auto bclo_refs = al_nth(int64_t{2}, s2);
      const auto opt_dm = xa_be_x64_build_data_map_loop(opt_data, AlMap{});
      const auto opr = xa_acr_c_compile_opt_fns(opt_fns, opt_data, merged_lbls, opt_dm, cmod0d, sst2);
      const auto cmod_opt = xa_cmod_upd(al_head(opr), al_sym(":code"), nullptr);
      const auto sst_opt0 = al_tail(opr);
      const auto st_ir0 = al_if(al_truthy(has_st_put), [&]() { return xa_norm_insts(sexp(sexp("label", "rt_b_recv_stash_put"), sexp("jmp", "rt_acr_recv_stash_put"))); }, [&]() { return nullptr; });
      const auto st_ir = [&]() -> AlVal {
        if (al_truthy(has_st_take)) {
          return xa_append_fast(
            st_ir0,
            xa_norm_insts(sexp(sexp("label", "rt_b_recv_stash_take"), sexp("jmp", "rt_acr_recv_stash_take")))
          );
        } else {
          return st_ir0;
        }
      }();
      const auto asm_live = xa_append_fast(st_ir, xa_acr_shake_asm(asm_norm, int64_t{0}, shaken));
      const auto sst_opt = al_if(al_is_null(asm_live), [&]() { return sst_opt0; }, [&]() { return xa_stream_add_ir(asm_live, int64_t{4194304}, sst_opt0); });
      const auto f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod_opt), nullptr, nullptr);
      const auto fpr = xa_acr_c_compile_user_fns(
        al_head(f_sp),
        xa_air_mod_data(lmod1),
        fn_lbl_map,
        data_map,
        cmod_opt,
        o2_p,
        preempt_p,
        sst_opt,
        int64_t{0}
      );
      const auto cmod1 = xa_cmod_upd(al_nth(int64_t{0}, fpr), al_sym(":code"), nullptr);
      const auto sst3 = al_nth(int64_t{1}, fpr);
      const auto tpr = xa_acr_c_compile_top_fns(
        al_tail(f_sp),
        fn_lbl_map,
        data_map,
        cmod1,
        o2_p,
        preempt_p,
        xa_air_ra_target_x64(),
        nullptr,
        al_nth(int64_t{2}, fpr)
      );
      const auto ipr = xa_air_m4b_compile_init_program(al_nth(int64_t{0}, tpr), top_fn, sst3);
      const auto modf = al_head(ipr);
      const auto sstf = xa_air_stream_irs(al_nth(int64_t{1}, tpr), al_tail(ipr));
      const auto bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(nullptr, modf));
      const auto rtdata0 = xa_air_m4b_rt_data_opts(bclo_refs_f, nullptr);
      const auto mf = al_nth(int64_t{2}, tpr);
      const auto data_split = xa_acr_uring_split_data(data_norm);
      const auto rtdata = xa_append_fast(
        rtdata0,
        al_cons(al_list(xa_op_id("align8")), xa_acr_c_patch_max_frame(al_head(data_split), mf, nullptr))
      );
      const auto udata = xa_append_fast(xa_build_user_data(modf), al_tail(data_split));
      return xa_dwarf_finish_elf(modf, sstf, rtdata, udata, nullptr);
    }
  }
}

/// Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines.
// local
[[nodiscard]] AlVal xa_acr_lib_thread_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_spawn_tc",
      sexp(
        sexp(al_sym("entry"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("out_tid"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_lock")),
              sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_tab")),
              sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_n"))
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tab"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{0})
                ),
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("np")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("tab"),
                    sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{8192})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("tab"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                      sexp(al_sym("ret"), int64_t{-12})
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tp")),
                    int64_t{0},
                    al_sym("tab")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("n"), int64_t{512}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"), int64_t{-11})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_thread_spawn_tc_opts",
                      al_sym("entry"),
                      al_sym("arg"),
                      al_sym("tc"),
                      al_sym("out_tid"),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(al_sym("ret"), al_sym("rc"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
                  ),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out_tid")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
                  ),
                  int64_t{8},
                  al_sym("tc")
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("np")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("n"), int64_t{1})
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_pal_thread_spawn_tc",
            al_sym("entry"),
            al_sym("arg"),
            al_sym("tc"),
            al_sym("out_tid")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_thr_forget",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_lock")),
              sexp(
                al_sym("tab"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_tab")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_n")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("np")), int64_t{0})
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{8}
                    ),
                    al_sym("tc")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{0},
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            al_sym("tab"),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{4})
                          )
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{8},
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            al_sym("tab"),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{4})
                          )
                        ),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("np")),
                      int64_t{0},
                      sexp(al_sym("-"), al_sym("n"), int64_t{1})
                    ),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("call-ext-raw-void"),
              "pthread_detach",
              int64_t{0},
              sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_track",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("len"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_thr_lock")),
              sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_lib_map_tab"))
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pg"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("pg"), int64_t{0}),
                  sexp(
                    al_sym(">="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8}),
                    int64_t{255}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nb"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{4096})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("nb"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                      sexp(al_sym("ret"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("nb")),
                    int64_t{0},
                    al_sym("pg")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("hp")),
                    int64_t{0},
                    al_sym("nb")
                  ),
                  sexp(al_sym("set!"), al_sym("pg"), al_sym("nb"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("pg"), sexp(al_sym("shl"), al_sym("c"), int64_t{4}))
                  ),
                  int64_t{16},
                  al_sym("addr")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("pg"), sexp(al_sym("shl"), al_sym("c"), int64_t{4}))
                  ),
                  int64_t{24},
                  al_sym("len")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pg")),
                  int64_t{8},
                  sexp(al_sym("+"), al_sym("c"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them.
// local
[[nodiscard]] AlVal xa_acr_lib_stop_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_bump_wake",
      sexp(sexp(al_sym("addr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("addr")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_pal_futex_table"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("addr"), int64_t{3}), int64_t{63}),
                    int64_t{7}
                  )
                )
              )
            ),
            sexp(al_sym("call-ext-raw-void"), "pthread_mutex_lock", int64_t{0}, al_sym("b")),
            sexp(
              al_sym("call-ext-raw-void"),
              "pthread_cond_broadcast",
              int64_t{0},
              sexp(al_sym("+"), al_sym("b"), int64_t{64})
            ),
            sexp(al_sym("call-ext-raw-void"), "pthread_mutex_unlock", int64_t{0}, al_sym("b"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            al_sym("addr"),
            int64_t{129},
            int64_t{2147483647},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_wake_all",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("warr"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("shs"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nsh"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sbase"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("one"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("one")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("warr"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
            sexp(
              al_sym("call-void"),
              "rt_acr_lib_bump_wake",
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i"), int64_t{192})),
                int64_t{32}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shs"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nsh")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("write"), al_sym("ev"), al_sym("one"), int64_t{8})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sbase"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("sbase"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("kp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("one")))),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{0}, int64_t{1}),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      al_sym("kp"),
                      int64_t{8},
                      sexp(al_sym("trunc"), al_sym("i16"), int64_t{-10})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      al_sym("kp"),
                      int64_t{10},
                      sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("kp"),
                      int64_t{12},
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{16777216})
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{16}, int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{24}, int64_t{0}),
                    sexp(
                      al_sym("call-ext-raw-void"),
                      "kevent",
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8}),
                      al_sym("one"),
                      int64_t{1},
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{0}, int64_t{1})
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ev"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("write"), al_sym("ev"), al_sym("one"), int64_t{8})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_lib_bump_wake",
          sexp(al_sym("sym-addr"), "acr_ctrl_q_futex")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_lib_bump_wake",
          sexp(al_sym("sym-addr"), "acr_dio_q_futex")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_lib_bump_wake",
          sexp(al_sym("sym-addr"), "acr_dio_fast_q_futex")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_stop_threads",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tab"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_tab")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_n")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ts"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(al_sym("waited"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
                sexp(al_sym("=="), al_sym("n"), int64_t{0})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
              int64_t{0},
              int64_t{1}
            ),
            sexp(al_sym("fence")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ts")),
              int64_t{8},
              int64_t{1000000}
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("live"), al_sym("i64"), int64_t{0})),
                sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                              ),
                              int64_t{8}
                            ),
                            int64_t{192}
                          )
                        ),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("live"), sexp(al_sym("+"), al_sym("live"), int64_t{1}))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("live"), int64_t{0}),
                  sexp(al_sym("break"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("waited"), int64_t{5000}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("waited"), int64_t{15}), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_lib_wake_all")
                ),
                sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("waited"), sexp(al_sym("+"), al_sym("waited"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ep"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("tc"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "pthread_join",
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("etc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{124104})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127520})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127520})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127520})),
                    int64_t{8},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127600})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127600})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127600})),
                    int64_t{8},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_lib_drain_old_mags", al_sym("tc")),
                  sexp(al_sym("call-void"), "rt_acr_lib_drain_nur_mags", al_sym("tc")),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_lib_zero_words",
                    sexp(al_sym("+"), al_sym("tc"), int64_t{127616}),
                    int64_t{22}
                  ),
                  sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("etc"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("etc"), int64_t{131072})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_n")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-1}))
      )
    )
  );
}

/// Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs.
// local
[[nodiscard]] AlVal xa_acr_lib_free_reactor_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_free_shards",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("base"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
              ),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
              ),
              sexp(
                al_sym("ev"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{16})
              ),
              sexp(
                al_sym("hp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{112}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("ep"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("ep"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("ev"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("hp"), int64_t{0}),
                sexp(al_sym(">"), al_sym("cap"), int64_t{0})
              ),
              sexp(
                al_sym("call-void"),
                "rt_pal_munmap_raw",
                al_sym("hp"),
                sexp(al_sym("shl"), al_sym("cap"), int64_t{4})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_free_reactor",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sbase"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("shs"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nsh"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("fst"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("rbufs"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_rbufs")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("pins"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins_raw")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_lib_free_shards",
          al_sym("sbase"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sbase"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sbase"), int64_t{4096})
        ),
        sexp(al_sym("call-void"), "rt_acr_lib_free_shards", al_sym("shs"), al_sym("nsh")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shs"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("shs"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("nsh"), int64_t{7}), int64_t{4095}),
              int64_t{-4096}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fst"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("fst"), int64_t{67108864})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("rbufs"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("rbufs"), int64_t{50200576})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pins"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("pins"), int64_t{16384})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ub"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_udp_batch_cache")),
            sexp(al_sym("us"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("us"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("up"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xchg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("ub"), sexp(al_sym("shl"), al_sym("us"), int64_t{3}))
                    ),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("up"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("up"), int64_t{69632})
              )
            ),
            sexp(al_sym("set!"), al_sym("us"), sexp(al_sym("+"), al_sym("us"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hi0"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_hi")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("hi0"), int64_t{1048576}),
                  int64_t{1048576},
                  al_sym("hi0")
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("slot"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
                  ),
                  sexp(
                    al_sym("fd1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("slot")),
                        int64_t{8}
                      ),
                      int64_t{2097151}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_upb_spill_drop", al_sym("slot")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("fd1"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("close"), sexp(al_sym("-"), al_sym("fd1"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tbl"), int64_t{67108864})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_stg_drain"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_cap")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_miss")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_shard_base")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nshards")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_hi")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_rbufs")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_pins_raw")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_inited")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_nworkers")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_inited")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_nworkers")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free.
// local
[[nodiscard]] AlVal xa_acr_lib_free_sched_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_zero_words",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("addr"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            ),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_drain_cap_list",
      sexp(sexp(al_sym("hd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pgz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("hd"), al_sym("pgz")),
            sexp(al_sym("set!"), al_sym("hd"), al_sym("nx"))
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_drain_old_mags",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("b"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{6}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("tc"),
                  sexp(al_sym("+"), int64_t{127792}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                )
              ),
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mslot")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{65536}, al_sym("b")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mslot")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mslot")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("hd"), al_sym("sz")),
                sexp(al_sym("set!"), al_sym("hd"), al_sym("nx"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_drain_nur_mags",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("b"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{4}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("tc"),
                  sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                )
              ),
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mslot")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{32768}, al_sym("b")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mslot")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mslot")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("hd"), al_sym("sz")),
                sexp(al_sym("set!"), al_sym("hd"), al_sym("nx"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_free_sched",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("warr"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cold"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cold_pages")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("pg"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_map_tab")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("slab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("warr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("h"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i"), int64_t{192}))
                      ),
                      int64_t{24}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("h"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_pal_munmap_raw",
                    al_sym("h"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{8}),
                        int64_t{1}
                      ),
                      int64_t{4}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("call-void"),
              "rt_pal_munmap_raw",
              al_sym("warr"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nw"), int64_t{192}), int64_t{4095}),
                int64_t{-4096}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tbl"), int64_t{2113536})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cold"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cold")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cold"), int64_t{4096}),
            sexp(al_sym("set!"), al_sym("cold"), al_sym("nx"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("pg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{0})
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pg")), int64_t{8})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("c")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("len"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("pg"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{24}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), al_sym("len"), sexp(al_sym("shl"), int64_t{1}, int64_t{62})),
                      int64_t{0}
                    ),
                    sexp(al_sym("!="), al_sym("slab"), int64_t{0})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_pal_munmap_raw",
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("pg"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{16}
                    ),
                    sexp(al_sym("and"), al_sym("len"), int64_t{4294967295LL})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("pg"), int64_t{4096}),
            sexp(al_sym("set!"), al_sym("pg"), al_sym("nx"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_lib_drain_cap_list",
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_free")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tab"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_tab")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tab"), int64_t{8192})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_msg_pool_drain"),
        sexp(al_sym("call-void"), "rt_acr_old_pool_drain"),
        sexp(al_sym("call-void"), "rt_acr_nur_pool_drain"),
        sexp(al_sym("tailcall"), "rt_acr_lib_reset_sched")
      )
    )
  );
}

/// Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions.
// local
[[nodiscard]] AlVal xa_acr_lib_gate_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_reset_sched",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("call-void"),
        "rt_acr_lib_zero_words",
        sexp(al_sym("sym-addr"), "acr_cblk_free"),
        int64_t{32}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_lib_zero_words",
        sexp(al_sym("sym-addr"), "acr_cblk_batches"),
        int64_t{32}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_lib_zero_words",
        sexp(al_sym("sym-addr"), "acr_dimg_hints"),
        int64_t{64}
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_lib_zero_words",
        sexp(al_sym("sym-addr"), "acr_sleep_bits"),
        int64_t{32}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_tab")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_n")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_map_tab")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tbl_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_desc_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_desc_end")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_desc_free")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_desc_batches")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_main_act")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_free")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cur")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_end")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_batches")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_cold_pages")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_warm_count")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_growing")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_growing")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_act")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_seen")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_ns")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_act")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_seen")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_ns")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_free")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_end")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sarg_batches")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_free")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_cur")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_attached")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tc_eff_cap")),
        int64_t{0},
        int64_t{1024}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_glane_any")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_grown")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cblk_end")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_ptr")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_end")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_bytes")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cap")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_spinner")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_free")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_cnt")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_inited")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_precheck",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_peer_buckets")),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("b"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{256}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("bk"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                ),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{8},
          int64_t{1000000}
        ),
        sexp(al_sym("set!"), al_sym("b"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("b"), int64_t{2000}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate.
// local
[[nodiscard]] AlVal xa_acr_lib_shutdown_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_lib_teardown",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_lib_precheck"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_lib_stop_threads"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_lib_stop_threads"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(al_sym("call-void"), "rt_acr_lib_free_reactor"),
      sexp(al_sym("call-void"), "rt_acr_lib_free_sched"),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_live_p",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_peer_buckets")),
          sexp(al_sym("b"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_thr_n")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_dio_fast_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{256}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("bk"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                ),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_init_rollback",
      sexp(sexp(al_sym("itc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_lib_teardown"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-3})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("itc"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("itc"))
          ),
          sexp(al_sym("call-void"), "rt_lib_release_globals"),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_shutdown_poisoned",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
        int64_t{0},
        int64_t{4}
      ),
      sexp(al_sym("call-void"), "rt_lib_lock_release"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_lib_teardown"))),
        sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
          int64_t{0},
          int64_t{-3}
        ),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("tailcall"), "rt_lib_shutdown")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_lib_shutdown",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("st"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("st"), int64_t{-3}),
              sexp(al_sym("tailcall"), "rt_acr_lib_shutdown_poisoned")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("st"), int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("live"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_lib_live_p"))),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("live"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(al_sym("tailcall"), "rt_lib_shutdown")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0},
              int64_t{3}
            ),
            sexp(al_sym("call-void"), "rt_lib_lock_release")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_lib_precheck"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_lib_lock_release"),
              sexp(al_sym("ret"), int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_lib_teardown"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_lib_lock_release"),
              sexp(al_sym("ret"), int64_t{-1})
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
            int64_t{0},
            int64_t{-2}
          ),
          sexp(
            al_sym("call-ext-raw-void"),
            "pthread_key_delete",
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_release_globals"),
          sexp(al_sym("call-void"), "rt_lib_lock_release"),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("tailcall"), "rt_lib_shutdown"))
      )
    )
  );
}

/// Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them).
[[nodiscard]] AlVal xa_acr_lib_forms() {
  return xa_append_fast(
    xa_acr_lib_thread_routines(),
    xa_append_fast(
      xa_acr_lib_stop_routines(),
      xa_append_fast(
        xa_acr_lib_free_reactor_routines(),
        xa_append_fast(
          xa_acr_lib_free_sched_routines(),
          xa_append_fast(xa_acr_lib_gate_routines(), xa_acr_lib_shutdown_routines())
        )
      )
    )
  );
}

/// Return the exact signature allowlist matching xa-acr-lib-forms.
[[nodiscard]] AlVal xa_acr_lib_expected_sigs() {
  return al_list(
    al_list("rt_acr_lib_spawn_tc", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_lib_thr_forget", nullptr, nullptr),
    al_list("rt_acr_lib_track", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_lib_bump_wake", al_list("i64"), nullptr),
    al_list("rt_acr_lib_wake_all", nullptr, nullptr),
    al_list("rt_acr_lib_stop_threads", nullptr, al_list("i64")),
    al_list("rt_acr_lib_free_shards", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_lib_free_reactor", nullptr, nullptr),
    al_list("rt_acr_lib_zero_words", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_lib_drain_cap_list", al_list("i64"), nullptr),
    al_list("rt_acr_lib_drain_old_mags", al_list("i64"), nullptr),
    al_list("rt_acr_lib_drain_nur_mags", al_list("i64"), nullptr),
    al_list("rt_acr_lib_free_sched", nullptr, nullptr),
    al_list("rt_acr_lib_reset_sched", nullptr, nullptr),
    al_list("rt_acr_lib_precheck", nullptr, al_list("i64")),
    al_list("rt_acr_lib_teardown", nullptr, al_list("i64")),
    al_list("rt_acr_lib_live_p", nullptr, al_list("i64")),
    al_list("rt_acr_lib_init_rollback", al_list("i64"), al_list("i64")),
    al_list("rt_acr_lib_shutdown_poisoned", nullptr, al_list("i64")),
    al_list("rt_acr_lib_shutdown", nullptr, al_list("i64"))
  );
}

/// Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib".
[[nodiscard]] AlVal xa_acr_lib_td(auto td, auto lib_p) {
  const auto td0 = [&]() -> AlVal {
    if (al_truthy(xa_tgt_linux_p(td)) && al_truthy(xa_tgt_x64_p(td))) {
      return xa_tgt_lookup("x86-64-linux-android");
    } else if (al_truthy(lib_p) && al_truthy(xa_tgt_linux_p(td))) {
      return xa_tgt_lookup("aarch64-linux-android");
    } else {
      return td;
    }
  }();
  if (!al_truthy(lib_p)) {
    return td0;
  } else {
    return al_list(
      al_nth(int64_t{0}, td0),
      al_nth(int64_t{1}, td0),
      al_nth(int64_t{2}, td0),
      al_nth(int64_t{3}, td0),
      al_nth(int64_t{4}, td0),
      al_nth(int64_t{5}, td0),
      al_nth(int64_t{6}, td0),
      al_cons("acr-lib", xa_tgt_impl_chain(td0))
    );
  }
}

/// Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper.
[[nodiscard]] AlVal xa_acr_lib_user_refs(auto lib_p, auto refs) {
  if (al_truthy(lib_p)) {
    return al_cons("rt_acr_lib_shutdown", al_cons("rt_acr_lib_init_rollback", al_cons("rt_acr_lib_spawn_tc", refs)));
  } else {
    return refs;
  }
}

/// Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
/// stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
[[nodiscard]] AlVal xa_acr_lib_rt_lbls(auto lib_p, auto lbls, auto rt_lbls) {
  const auto h = al_if(al_truthy(lib_p), [&]() { return al_get(lbls, "rt_acr_lib_init_rollback"); }, [&]() { return nullptr; });
  if (al_is_null(h)) {
    return rt_lbls;
  } else {
    return xa_sb_put("rt_acr_lib_init_rollback", h, rt_lbls);
  }
}

/// Add ACR GC and preemption slow-path roots to the optional runtime shake root list.
[[nodiscard]] AlVal xa_acr_add_core_opt_roots(auto preempt_p, auto refs) {
  return al_cons("rt_acr_gc_run", al_if(al_truthy(preempt_p), [&]() { return al_cons("rt_acr_poll_slow", refs); }, [&]() { return refs; }));
}

/// Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc.
[[nodiscard]] AlVal xa_acr_lib_lbls(auto lib_p, auto lbls) {
  if (al_truthy(lib_p)) {
    return xa_sb_put(
      "rt_pal_thread_spawn_tc",
      al_list("rt_acr_lib_spawn_tc", nullptr, int64_t{4}),
      lbls
    );
  } else {
    return lbls;
  }
}

/// Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map.
[[nodiscard]] AlVal xa_acr_all_bclo_fn_lbls(auto fn_lbl_map) {
  return xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map))));
}

/// Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
/// post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
[[nodiscard]] AlVal xa_acr_x64_obj_compile_user(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto preempt_p, auto ra_tgt, auto td, auto irs, auto mf) {
  if (al_is_null(funcs)) {
    return al_list(cmod, irs, mf);
  } else {
    const auto afn = al_head(funcs);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = xa_be_x64_compile_fn_td(afn, fn_lbl_map, data_map, cmod, nullptr, nullptr, ra_tgt, td);
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto ir0 = xa_peephole_for_mod(al_nth(int64_t{0}, payload), new_cmod);
      const auto ir = al_if(al_truthy(preempt_p), [&]() { return xa_acr_inline_poll_x64(ir0, xa_air_fn_name(afn), true); }, [&]() { return ir0; });
      const auto jtbl_map = al_if(al_truthy(preempt_p), [&]() { return xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, nullptr, AlMap{}); }, [&]() { return nullptr; });
      (void)(xa_acr_c_verify_user_ir(xa_air_fn_name(afn), ir, jtbl_map, preempt_p, true));
      return xa_acr_x64_obj_compile_user(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        xa_cmod_upd(new_cmod, al_sym(":code"), nullptr),
        preempt_p,
        ra_tgt,
        td,
        al_cons(ir, irs),
        xa_acr_c_max_frame(mf, ir)
      );
    }
  }
}

/// Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
/// stops and joins every ACR thread before the stock teardown (or fails closed with -1).
[[nodiscard]] AlVal xa_acr_lib_shutdown_gate_x64(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(int64_t{7}, "rt_lib_shutdown"))) {
    return xa_acr_lib_shutdown_gate_x64(
      al_tail(ir),
      al_cons(al_list(int64_t{7}, "rt_acr_lib_shutdown"), acc)
    );
  } else {
    return xa_acr_lib_shutdown_gate_x64(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs.
// local
[[nodiscard]] AlVal xa_acr_x64_shani_tramp_ir(auto t2, auto rt_mod, auto opt_fns, auto user_lfuncs) {
  const auto refs = xa_air_rt_shake_scan_mod_fns(
    xa_air_mod_funcs(rt_mod),
    xa_air_rt_shake_scan_mod_fns(
      opt_fns,
      xa_air_rt_shake_scan_mod_fns(user_lfuncs, nullptr)
    )
  );
  const auto t2b = al_if((!(al_is_null(xa_air_rt_in_list_p("rt_crc32c_hw", refs)))), [&]() { return xa_rt_crc32c_hw_onto(t2); }, [&]() { return t2; });
  const auto t2c0 = [&]() -> AlVal {
    if ((!(al_is_null(xa_air_rt_in_list_p("rt_x64_detect_avx2_fma", refs)))) ||
      (!(al_is_null(xa_air_rt_in_list_p("rt_x64_detect_avx512vl_dq", refs))))) {
      return xa_rt_x64_detect_avx2_onto(t2b);
    } else {
      return t2b;
    }
  }();
  const auto t2c = [&]() -> AlVal {
    if ((!(al_is_null(xa_air_rt_in_list_p("rt_x64_detect_sse41", refs)))) ||
      (!(al_is_null(xa_air_rt_in_list_p("rt_x64_detect_sha_ni", refs))))) {
      return xa_rt_x64_detect_sse41_onto(t2c0);
    } else {
      return t2c0;
    }
  }();
  if ((!(al_is_null(xa_air_rt_in_list_p("rt_sha256_blocks_shani", refs)))) ||
    (!(al_is_null(xa_air_rt_in_list_p("rt_sha1_blocks_shani", refs))))) {
    return xa_air_m4b_tramp_shani_only_ir(t2c);
  } else {
    return t2c;
  }
}

/// Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names.
// local
[[nodiscard]] AlVal xa_acr_x64_append_hw_leaves(auto base, auto rt_mod) {
  const auto rt_names = xa_air_rt_fn_names_map(xa_air_mod_funcs(rt_mod), AlMap{});
  const auto b1 = al_if(al_truthy(xa_rt_aead_needed_p(rt_names)), [&]() { return xa_append_fast(base, xa_rt_aead_x64_ir()); }, [&]() { return base; });
  const auto b2 = al_if(al_truthy(xa_rt_ecc_needed_p(rt_names)), [&]() { return xa_append_fast(b1, xa_rt_ecc_x64_ir()); }, [&]() { return b1; });
  const auto b3 = al_if(al_truthy(xa_rt_modexp_needed_p(rt_names)), [&]() { return xa_append_fast(b2, xa_rt_modexp_x64_ir()); }, [&]() { return b2; });
  if (al_truthy(xa_rt_ffi_bmi2_needed_p(rt_names))) {
    return xa_append_fast(b3, xa_rt_ffi_bmi2_x64_ir());
  } else {
    return b3;
  }
}

/// Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts).
// local
[[nodiscard]] AlVal xa_acr_x64_obj_td(auto td0, auto lib_p) {
  const auto base = al_if((al_truthy(xa_tgt_linux_p(td0)) && al_truthy(xa_tgt_x64_p(td0))), [&]() { return xa_tgt_lookup("x86-64-linux-android"); }, [&]() { return td0; });
  return xa_acr_lib_td(base, lib_p);
}

/// Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
/// TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
/// reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
/// Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
/// xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_x64_obj_td(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes) {
  return xa_acr_compile_x64_obj_td_fpc(
    forms,
    td,
    o2_p,
    preempt_p,
    lib_p,
    lib_pfx,
    nursery_bytes,
    nullptr
  );
}

/// `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_x64_obj_td_fpc(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes, auto fp_contract) {
  const auto td0 = al_if(al_is_str(td), [&]() { return xa_tgt_lookup(td); }, [&]() { return td; });
  [[maybe_unused]] const auto _tchk = [&]() -> AlVal {
    if (al_is_null(td0)) {
      throw std::runtime_error(al_str(al_cat("acr-compile-x64-obj: unknown target: ", al_str(td))));
    } else {
      return true;
    }
  }();
  const auto td1 = xa_acr_x64_obj_td(td0, lib_p);
  [[maybe_unused]] const auto _achk = [&]() -> AlVal {
    if (al_truthy(xa_tgt_x64_p(td1)) && al_truthy(xa_tgt_android_p(td1))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("acr-compile-x64-obj: not an x86-64 Linux or Android target: ", al_str(td))));
    }
  }();
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto s1 = xa_air_m4b_stage1_user_mt_fpc(
    forms,
    "all",
    true,
    true,
    o2_p,
    xa_mt_opts_mk_cli(td1, true, lib_p, pfx, nullptr, nullptr, nullptr),
    preempt_p,
    fp_contract
  );
  const auto top_fn = al_nth(int64_t{0}, s1);
  const auto fn_lbl_map0 = al_nth(int64_t{1}, s1);
  const auto cmod0b = al_nth(int64_t{2}, s1);
  const auto data_map = al_nth(int64_t{3}, s1);
  const auto lmod0 = al_nth(int64_t{4}, s1);
  const auto uses_jit_p = al_nth(int64_t{5}, s1);
  const auto bclo_refs0 = al_nth(int64_t{6}, s1);
  if (al_truthy(uses_jit_p)) {
    throw std::runtime_error(al_str("acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime"));
  } else {
    const auto pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p);
    const auto lmod1 = al_nth(int64_t{0}, pass_res);
    const auto bclo_refs1 = al_nth(int64_t{1}, pass_res);
    const auto fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0);
    const auto man = xa_acr_c_full_manifest_r15(true);
    const auto manifest = xa_acr_prepare_manifest(man);
    const auto stock_raw = al_tail(manifest);
    const auto vr = al_head(manifest);
    if (!al_truthy(xa_acr_ok_p(vr))) {
      throw std::runtime_error(al_str(al_tail(vr)));
    } else if (!al_is_null(xa_acr_man_bridge_map(man))) {
      throw std::runtime_error(al_str("acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest"));
    } else {
      const auto vv = al_tail(vr);
      const auto opt_data = al_nth(int64_t{0}, vv);
      const auto opt_rforms0 = al_nth(int64_t{1}, vv);
      const auto opt_sigs = al_nth(int64_t{2}, vv);
      const auto opt_lbls = al_nth(int64_t{3}, vv);
      const auto asm_norm = al_nth(int64_t{4}, vv);
      const auto data_norm0 = al_nth(int64_t{5}, vv);
      const auto user_lfuncs = xa_air_mod_funcs(lmod1);
      const auto u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, nullptr);
      const auto opt_user_refs = xa_acr_lib_user_refs(
        lib_p,
        xa_acr_add_core_opt_roots(
          preempt_p,
          al_if(al_is_null(bclo_refs1), [&]() { return u_refs0; }, [&]() { return xa_rev_prepend(bclo_refs1, u_refs0); })
        )
      );
      const auto asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, nullptr);
      const auto shaken = xa_acr_shake_opt_bundle(
        opt_rforms0,
        data_norm0,
        asm_opt_refs,
        opt_user_refs,
        fn_lbl_map,
        td1
      );
      const auto opt_rforms = al_nth(int64_t{0}, shaken);
      const auto data_norm = al_nth(int64_t{1}, shaken);
      const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
      const auto merged_lbls = xa_acr_lib_lbls(lib_p, xa_acr_merge_map(opt_lbls, al_nth(int64_t{3}, stock_raw)));
      const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td1, merged_sigs);
      const auto opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
      [[maybe_unused]] const auto _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
      const auto opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged"));
      const auto ver = xa_acr_verify_mod_par(opt_lmod, true);
      [[maybe_unused]] const auto _ver = [&]() -> AlVal {
        if (al_is_null(al_nth(int64_t{0}, ver))) {
          throw std::runtime_error(al_str(al_cat("acr-compile-x64-obj: optional AIR verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, ver)))));
        } else {
          return true;
        }
      }();
      const auto ra_tgt = xa_air_ra_target_for_x64_td(td1);
      const auto cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b);
      const auto ur = xa_acr_x64_obj_compile_user(
        user_lfuncs,
        fn_lbl_map,
        data_map,
        cmod0p,
        preempt_p,
        ra_tgt,
        td1,
        nullptr,
        int64_t{0}
      );
      const auto cmod0c = al_nth(int64_t{0}, ur);
      const auto u_irs = al_reverse(al_nth(int64_t{1}, ur));
      const auto mf = al_nth(int64_t{2}, ur);
      const auto bclo_tbl = xa_air_rt_bclo_table();
      const auto bclo_refs2 = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
      const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, nullptr);
      const auto u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0);
      const auto asm_refs = xa_acr_rt_stock_asm_refs();
      const auto u_refs = al_if(al_is_null(asm_refs), [&]() { return u_refs1; }, [&]() { return xa_append_fast(asm_refs, u_refs1); });
      const auto ffi = xa_cmod_ffi(cmod0b);
      const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
      const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
      const auto cbs = xa_ffi_collect_callbacks(cmod0b);
      const auto has_ffi = ((!al_is_null(exps)) || (!al_is_null(exts)) || (!al_is_null(cbs)));
      const auto extra_roots = xa_append_fast(
        al_if(al_truthy(lib_p), [&]() { return xa_ffi_eb_rt_roots(); }, [&]() { return nullptr; }),
        xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p, has_ffi, bclo_flbls))
      );
      const auto rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, nullptr, extra_roots, nullptr);
      const auto rt_mod = al_head(rt_pr);
      const auto rt_lbl_map = xa_acr_lib_rt_lbls(lib_p, merged_lbls, al_tail(rt_pr));
      const auto bclo_refs3 = xa_air_m4b_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
      const auto rt_mod_data = xa_air_mod_data(rt_mod);
      const auto rt_dm = xa_air_build_data_map_loop(rt_mod_data, AlMap{});
      const auto cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
      const auto pswap = xa_obj_x64_android_pthread_swap(true, xa_air_mod_funcs(rt_mod));
      const auto rr = xa_obj_x64_compile_rt_td(al_head(pswap), rt_lbl_map, rt_dm, cmod0r, ra_tgt, td1);
      const auto cmod1 = al_head(rr);
      const auto rt_irs = al_tail(rr);
      const auto opt_dm = xa_air_build_data_map_loop(opt_data, AlMap{});
      const auto cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
      const auto or1 = xa_obj_x64_compile_fns_td(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, td1, nullptr);
      const auto cmod2 = al_head(or1);
      const auto opt_irs = al_tail(or1);
      const auto ipr = xa_obj_x64_init_program_ir_opts(cmod2, top_fn, true);
      const auto modf = al_head(ipr);
      const auto init_ir = al_tail(ipr);
      const auto bclo_refs = xa_air_m4b_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(nullptr, modf));
      const auto t0 = xa_air_m4b_tramp_clo_ir_opts(nullptr, true);
      const auto t1 = xa_air_m4b_tramp_try_unwind_ir_td(
        t0,
        true,
        al_or(lib_p, [&]() -> AlVal { return has_ffi; })
      );
      const auto t2 = xa_air_m4b_tramp_par_sb_ir_td(t1, true, true);
      const auto t3 = xa_acr_x64_shani_tramp_ir(t2, rt_mod, opt_fns, user_lfuncs);
      const auto tramp_ir = xa_acr_x64_append_hw_leaves(
        xa_append_fast(
          xa_acr_c_gc_run_gate_x64(al_reverse(t3), nullptr, nullptr),
          al_tail(pswap)
        ),
        rt_mod
      );
      const auto exp_ir = xa_be_x64_emit_export_c_tramps_td(exps, pfx, td1, fn_lbl_map, lib_p, user_lfuncs, u_irs);
      const auto cb_ir = xa_be_x64_emit_callback_tramps(
        xa_obj_norm_cbs_for_x64_loop(cbs, nullptr),
        td1,
        fn_lbl_map
      );
      const auto sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
      const auto cb_enter_ir = al_if(al_truthy(sa_p), [&]() { return xa_obj_x64_standalone_cb_enter_ir(true); }, [&]() { return nullptr; });
      const auto main_ir0 = al_if(al_truthy(lib_p), [&]() { return nullptr; }, [&]() { return xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes); });
      const auto entry_ir = [&]() -> AlVal {
        if (al_truthy(lib_p)) {
          return xa_acr_lib_shutdown_gate_x64(
            xa_be_x64_emit_lib_lifecycle_wrappers_td(pfx, td1),
            nullptr
          );
        } else if (al_truthy(sa_p)) {
          return xa_obj_x64_sa_anchor_main(main_ir0, true);
        } else {
          return main_ir0;
        }
      }();
      const auto code_all = xa_obj_flatten_irs_rev(
        al_list(
          entry_ir,
          cb_enter_ir,
          exp_ir,
          cb_ir,
          tramp_ir,
          asm_norm,
          xa_obj_flatten_irs_rev(rt_irs, nullptr),
          xa_obj_flatten_irs_rev(opt_irs, nullptr),
          xa_obj_flatten_irs_rev(u_irs, nullptr),
          init_ir
        ),
        nullptr
      );
      const auto rt_split = xa_rt_bss_split(
        xa_append_fast(
          xa_air_m4b_rt_data_opts(bclo_refs, nullptr),
          xa_air_m4b_rt_data_pal_for(td1)
        ),
        int64_t{0},
        int64_t{49}
      );
      const auto rt_bss_labels = al_tail(al_tail(rt_split));
      const auto data_split = xa_acr_uring_split_data(data_norm);
      const auto acr_data = al_cons(al_list(xa_op_id("align8")), xa_acr_c_patch_max_frame(
        al_head(data_split),
        al_if((mf > int64_t{4096}), [&]() { return mf; }, [&]() { return int64_t{4096}; }),
        nullptr
      ));
      const auto udata0 = xa_build_user_data(modf);
      const auto udata = xa_append_fast(
        al_if(al_truthy(sa_p), [&]() { return xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()); }, [&]() { return udata0; }),
        al_tail(data_split)
      );
      const auto ncode = xa_norm_insts(code_all);
      const auto ndata = xa_norm_insts(xa_append_fast(al_head(rt_split), xa_append_fast(acr_data, udata)));
      const auto watch = xa_obj_str_set_loop(
        al_if(al_truthy(lib_p), [&]() { return xa_ffi_lifecycle_names_for_tgt(pfx, td1); }, [&]() { return al_list("main"); }),
        xa_obj_str_set_loop(xa_obj_export_c_syms(exps, nullptr), AlMap{})
      );
      [[maybe_unused]] const auto _dup = xa_obj_x64_check_dup_labels(
        ndata,
        watch,
        xa_obj_x64_check_dup_labels(ncode, watch, AlMap{})
      );
      const auto def_m = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_put(AlMap{}, "xa_bss_base", true);
        [[maybe_unused]] const auto _x_th_2 = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_defs(ncode, _x_th_2);
        return xa_obj_x64_collect_defs(ndata, _x_th_3);
      }();
      [[maybe_unused]] const auto _xcol = xa_obj_check_extern_collisions(exts, def_m);
      const auto ext_syms = xa_obj_x64_collect_exts(ncode, def_m, AlMap{}, nullptr);
      const auto acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, nullptr);
      [[maybe_unused]] const auto _xchk = xa_obj_check_exts(
        ext_syms,
        xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1))
      );
      const auto exp_csyms = xa_obj_export_c_syms(exps, nullptr);
      const auto gdefs = al_if(al_truthy(lib_p), [&]() { return xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms); }, [&]() { return al_cons("main", exp_csyms); });
      return al_cons(xa_obj_elf_emit(
        xa_emit_x64_obj_bundle_opts(
          ncode,
          ndata,
          al_head(al_tail(rt_split)),
          gdefs,
          ext_syms,
          al_list(
            al_cons(al_sym("lib-p"), lib_p),
            al_cons(al_sym("lib-pfx"), pfx),
            al_cons(al_sym("rt-bss-labels"), rt_bss_labels),
            al_cons(al_sym("tc-r15"), true),
            al_cons(al_sym("win64"), nullptr),
            al_cons(al_sym("target"), td1)
          )
        )
      ), ffi);
    }
  }
}

/// CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
/// Bionic pthreads); --gc-size sets the executable's main nursery.
// effects: (!io !fs !try !jit)
[[nodiscard]] AlVal xa_acr_compile_x64_obj_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  const auto defaults = al_put(al_put(AlMap{}, "target", "x86-64-linux-android"), "lib-prefix", "");
  const auto opts = xa_obj_cli_parse(av, defaults);
  const auto tgt = al_get(opts, "target");
  const auto out_obj = al_get(opts, "out-obj");
  const auto file_path = al_get(opts, "file");
  const auto lib_p = (!(al_is_null(al_get(opts, "lib"))));
  const auto lib_pfx = al_get(opts, "lib-prefix");
  const auto o2 = al_get(opts, "o2");
  [[maybe_unused]] const auto _chk1 = [&]() -> AlVal {
    if (al_is_str(out_obj) && (al_len(out_obj) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>"));
    }
  }();
  [[maybe_unused]] const auto _chk2 = [&]() -> AlVal {
    if (al_is_str(file_path) && (al_len(file_path) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-acr-compile-x64-obj-cli: missing --file <path.aln>"));
    }
  }();
  [[maybe_unused]] const auto _chk3 = [&]() -> AlVal {
    if (!(al_is_null(al_get(opts, "lib-tc")))) {
      throw std::runtime_error(al_str(al_cat("Target error: --acr cannot be combined with --lib-tc=", al_get(opts, "lib-tc"))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _chk3w = [&]() -> AlVal {
    if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
      throw std::runtime_error(al_str("Target error: --acr cannot be combined with --win64-leaf-tier2"));
    } else {
      return true;
    }
  }();
  const auto forms = xa_obj_read_forms_loop(al_list(file_path), nullptr);
  return xa_acr_obj_write_outputs(
    opts,
    out_obj,
    xa_acr_compile_x64_obj_td_fpc(
      forms,
      tgt,
      o2,
      true,
      lib_p,
      lib_pfx,
      xa_obj_main_nursery_bytes_td(al_get(opts, "gc-size"), xa_tgt_lookup(tgt)),
      al_get(opts, "fp-contract")
    )
  );
}

/// Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xa_acr_obj_write_outputs(auto opts, auto out_obj, auto res) {
  const auto hdr = al_get(opts, "emit-header");
  const auto mm = al_get(opts, "emit-modulemap");
  const auto has_hdr = (al_is_str(hdr) && (al_len(hdr) > int64_t{0}));
  const auto has_mm = (al_is_str(mm) && (al_len(mm) > int64_t{0}));
  const auto ffi = al_tail(res);
  const auto pfx = al_if(al_is_str(al_get(opts, "lib-prefix")), [&]() { return al_get(opts, "lib-prefix"); }, [&]() { return ""; });
  [[maybe_unused]] const auto _mchk = [&]() -> AlVal {
    if (al_truthy(has_mm) && (!al_truthy(has_hdr))) {
      throw std::runtime_error(al_str("acr-compile-obj: --emit-modulemap requires --emit-header <path>"));
    } else {
      return true;
    }
  }();
  const auto hdr_text = [&]() -> AlVal {
    if (al_truthy(has_hdr)) {
      return xa_ffi_emit_header_ext(
        al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; }),
        al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; }),
        pfx
      );
    } else {
      return nullptr;
    }
  }();
  const auto mm_text = [&]() -> AlVal {
    if (al_truthy(has_mm)) {
      return xa_ffi_emit_modulemap(
        xa_obj_modmap_name(pfx, hdr),
        xa_obj_modmap_hdr_ref(mm, hdr, xa_obj_safe_cwd())
      );
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(has_hdr)) {
    (void)(xa_obj_check_out_path_safe(hdr, "--emit-header"));
  } else {
    (void)(true);
  }
  if (al_truthy(has_mm)) {
    (void)(xa_obj_check_out_path_safe(mm, "--emit-modulemap"));
  } else {
    (void)(true);
  }
  (void)(xa_obj_check_out_path_safe(out_obj, "--out-obj"));
  if (al_truthy(has_hdr)) {
    (void)(al_write_file(hdr, hdr_text));
  }
  if (al_truthy(has_mm)) {
    (void)(al_write_file(mm, mm_text));
  }
  (void)(xa_obj_write_file(out_obj, al_head(res)));
  return out_obj;
}

/// Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_packed(auto forms) {
  return xa_acr_compile_user_forms(forms, nullptr, true, "all", nullptr, nullptr);
}

/// Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_o2_packed(auto forms) {
  return xa_acr_compile_user_forms(forms, true, true, "all", nullptr, nullptr);
}

/// Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_coop_packed(auto forms) {
  return xa_acr_compile_user_forms(forms, nullptr, nullptr, "all", nullptr, nullptr);
}

/// Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
/// (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
/// contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
// effects: (!jit !io !fs-ro !try)
[[nodiscard]] AlVal xa_acr_compile_elf_opts(auto forms, auto o2_p, auto preempt_p, auto rt_qos_p, auto caps_str, auto contracts, auto dbg) {
  const auto r = xa_acr_compile_user_forms(
    al_if(al_truthy(rt_qos_p), [&]() { return xa_acr_rt_qos_stamp_forms(forms); }, [&]() { return forms; }),
    o2_p,
    preempt_p,
    al_if(al_is_str(caps_str), [&]() { return caps_str; }, [&]() { return "all"; }),
    contracts,
    al_if(al_is_null(dbg), [&]() { return nullptr; }, [&]() { return xa_dws_ctx(al_nth(int64_t{1}, dbg)); })
  );
  if (al_is_null(dbg)) {
    return r;
  } else if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("xa-dwarf-capture"))) {
    return xa_dwarf_elf_from_capture(r, dbg, nullptr);
  } else {
    throw std::runtime_error(al_str("-g: internal error: the ACR x86-64 pipeline dropped the debug-info request"));
  }
}

/// Print one self-test result line cleanly regardless of whether the check returned a string or value.
// local
// effects: !io
[[nodiscard]] AlVal xa_acr_c_show_selftest(auto res) {
  return al_print(al_if(al_is_str(res), [&]() { return res; }, [&]() { return al_str(res); }));
}

/// True when the quad right after (label lbl) in normalized .data xs holds exactly v.
[[nodiscard]] AlVal xa_acr_c_quad_after_p(auto xs, auto lbl, auto v) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_equal(al_head(al_head(xs)), int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), lbl)) {
    return (al_equal(al_head(al_head(al_tail(xs))), int64_t{46}) &&
      al_equal(al_nth(int64_t{1}, al_head(al_tail(xs))), v));
  } else {
    return xa_acr_c_quad_after_p(al_tail(xs), lbl, v);
  }
}

/// Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
/// `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
// effects: (!try)
[[nodiscard]] AlVal xa_acr_selftest_frame_guard() {
  const auto ir = al_list(
    al_list(int64_t{0}, "xfn_fg"),
    al_list(int64_t{70}, int64_t{11}, int64_t{504}),
    al_list(int64_t{22}, int64_t{4}, int64_t{11}),
    al_list(int64_t{5}, "be", "rt_sb_stack_err"),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{3}),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{20}, int64_t{7}),
    al_list(int64_t{12}, int64_t{4}, int64_t{4096}),
    al_list(int64_t{11}, int64_t{4}, int64_t{-64}),
    al_list(int64_t{11}, int64_t{4}, int64_t{64}),
    al_list(int64_t{14}, int64_t{4}, int64_t{4}, int64_t{-128}),
    al_list(int64_t{14}, int64_t{4}, int64_t{4}, int64_t{128}),
    al_list(int64_t{31}, int64_t{4}, int64_t{-16}),
    al_list(int64_t{9}, "rt_acr_poll"),
    al_list(int64_t{1}, int64_t{4}, int64_t{5}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{21})
  );
  const auto fb = xa_acr_c_frame_bytes(ir, int64_t{8});
  const auto mf = xa_acr_c_max_frame(xa_acr_c_max_frame(int64_t{0}, ir), al_list(al_list(int64_t{21})));
  const auto dn = xa_norm_insts(xa_acr_rt_data_ir());
  const auto pd = xa_acr_c_patch_max_frame(dn, int64_t{12345}, nullptr);
  const auto miss = al_try([=]() -> AlVal {
    return xa_acr_c_patch_max_frame(
      al_list(al_list(int64_t{0}, "acr_other"), al_list(int64_t{46}, int64_t{0})),
      int64_t{1},
      nullptr
    );
  });
  if (!(al_equal(fb, int64_t{4344}))) {
    throw std::runtime_error(al_str(al_cat("acr-frame-guard-selftest: frame bytes ", al_str(fb), " != 4344")));
  } else if (!(al_equal(mf, int64_t{4344}))) {
    throw std::runtime_error(al_str(al_cat("acr-frame-guard-selftest: max frame ", al_str(mf), " != 4344")));
  } else if (!(al_truthy(xa_acr_c_quad_after_p(pd, "acr_max_frame", int64_t{12345})))) {
    throw std::runtime_error(al_str("acr-frame-guard-selftest: acr_max_frame was not patched"));
  } else if (!(al_equal(xa_list_len(pd), xa_list_len(dn)))) {
    throw std::runtime_error(al_str("acr-frame-guard-selftest: patch changed the .data length"));
  } else if (al_is_vec(miss) && al_eq(al_at_c<0>(miss), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-frame-guard-selftest: missing acr_max_frame label accepted"));
  } else {
    return "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)";
  }
}

/// True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
/// FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
// local
[[nodiscard]] AlVal xa_acr_x64_ir_bad_android_p(auto ir, auto nums, auto prev) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(ir);
    return ((al_head(ins) == xa_op_id("ascii")) &&
      al_is_str(al_nth(int64_t{1}, ins)) &&
      (al_len(al_nth(int64_t{1}, ins)) > int64_t{0}) &&
      ((al_at_c<0>(al_nth(int64_t{1}, ins)) == int64_t{101}) ||
        ((al_len(al_nth(int64_t{1}, ins)) > int64_t{3}) &&
          (al_at_c<0>(al_nth(int64_t{1}, ins)) == int64_t{243}) &&
          (al_at_c<2>(al_nth(int64_t{1}, ins)) == int64_t{15}) &&
          (al_at_c<3>(al_nth(int64_t{1}, ins)) == int64_t{174}))));
  }())) {
    return true;
  } else if ((al_head(al_head(ir)) == xa_op_id("syscall")) &&
    al_is_pair(prev) &&
    (al_head(prev) == xa_op_id("mov-ri")) &&
    al_equal(al_nth(int64_t{1}, prev), int64_t{0}) &&
    (!(al_is_null(al_member(al_nth(int64_t{2}, prev), nums))))) {
    return true;
  } else {
    return xa_acr_x64_ir_bad_android_p(al_tail(ir), nums, al_head(ir));
  }
}

/// Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
/// and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_selftest_x64_android() {
  const auto man = xa_acr_c_full_manifest_r15(true);
  const auto vr = xa_acr_validate_manifest(man);
  const auto asm_r15 = xa_norm_insts(xa_acr_man_extra_asm_ir(man));
  const auto asm_lnx = xa_norm_insts(xa_acr_man_extra_asm_ir(xa_acr_c_full_manifest()));
  if (!al_truthy(xa_acr_ok_p(vr))) {
    throw std::runtime_error(al_str(al_cat("acr-x64-android-selftest: manifest failed: ", al_tail(vr))));
  } else if (al_truthy(xa_acr_x64_ir_bad_android_p(
    asm_r15,
    al_list(
      int64_t{158},
      int64_t{56},
      int64_t{435},
      int64_t{425},
      int64_t{426},
      int64_t{427},
      int64_t{441}
    ),
    nullptr
  ))) {
    throw std::runtime_error(al_str("acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall"));
  } else if (!(al_truthy(xa_acr_x64_ir_bad_android_p(asm_lnx, al_list(int64_t{158}), nullptr)))) {
    throw std::runtime_error(al_str("acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)"));
  } else {
    return "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)";
  }
}

/// True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe).
// local
[[nodiscard]] AlVal xa_acr_c_form_has_sub_p(auto wl, auto needle) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_equal(al_head(wl), needle)) {
    return true;
  } else if (al_is_pair(al_head(wl))) {
    return xa_acr_c_form_has_sub_p(
      al_cons(al_head(al_head(wl)), al_cons(al_tail(al_head(wl)), al_tail(wl))),
      needle
    );
  } else {
    return xa_acr_c_form_has_sub_p(al_tail(wl), needle);
  }
}

/// Find named `(routine name ...)` form in `forms`, or nil.
// local
[[nodiscard]] AlVal xa_acr_c_find_routine(auto forms, auto name) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_equal(al_str(al_head(al_head(forms))), "routine") &&
    al_equal(al_nth(int64_t{1}, al_head(forms)), name)) {
    return al_head(forms);
  } else {
    return xa_acr_c_find_routine(al_tail(forms), name);
  }
}

/// Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger.
// local
[[nodiscard]] AlVal xa_acr_c_check_dekker_peer_wake() {
  const auto rforms = xa_acr_man_rt_forms(xa_acr_rt_manifest());
  const auto sp = xa_acr_c_find_routine(rforms, "rt_acr_spawn_enqueue");
  const auto dl = xa_acr_c_find_routine(rforms, "rt_acr_deliver_msg");
  const auto ql_pat = sexp(al_sym("<="), al_sym("ql"), int64_t{2});
  if (!((!al_is_null(sp)) &&
    (!al_is_null(dl)) &&
    al_truthy(xa_acr_c_form_has_sub_p(al_list(sp), ql_pat)) &&
    al_truthy(xa_acr_c_form_has_sub_p(al_list(dl), ql_pat)))) {
    throw std::runtime_error(al_str("acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate"));
  } else {
    return true;
  }
}

/// Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
/// par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_selftest_all() {
  [[maybe_unused]] const auto _dk = xa_acr_c_check_dekker_peer_wake();
  const auto r1 = xa_acr_selftest_manifest();
  [[maybe_unused]] const auto _1 = xa_acr_c_show_selftest(r1);
  const auto r2 = xa_acr_selftest_asm_signature();
  [[maybe_unused]] const auto _2 = xa_acr_c_show_selftest(r2);
  const auto r3 = xa_acr_selftest_runtime();
  [[maybe_unused]] const auto _3 = xa_acr_c_show_selftest(r3);
  const auto r4 = xa_acr_selftest_dirty_io();
  [[maybe_unused]] const auto _4 = xa_acr_c_show_selftest(r4);
  const auto r5 = xa_acr_selftest_reactor();
  [[maybe_unused]] const auto _5 = xa_acr_c_show_selftest(r5);
  const auto r6 = xa_acr_selftest_pass();
  [[maybe_unused]] const auto _6 = xa_acr_c_show_selftest(r6);
  const auto r7 = xa_acr_selftest_par();
  [[maybe_unused]] const auto _7 = xa_acr_c_show_selftest(r7);
  const auto r8 = xa_acr_selftest_frame_guard();
  [[maybe_unused]] const auto _8 = xa_acr_c_show_selftest(r8);
  const auto r9 = xa_acr_selftest_rt_qos();
  [[maybe_unused]] const auto _9 = xa_acr_c_show_selftest(r9);
  const auto r10 = xa_acr_selftest_x64_android();
  [[maybe_unused]] const auto _10 = xa_acr_c_show_selftest(r10);
  return "acr-selftest-all ok (10/10)";
}

