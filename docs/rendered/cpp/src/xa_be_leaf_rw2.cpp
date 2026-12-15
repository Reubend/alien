// [Alien pure view (cpp) | 296 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps(auto ps, auto pn, auto ty);
[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps_acc(auto ps, auto pn, auto ty, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pass_step(auto ref, auto ns, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_pass_ps(auto ps, auto j, auto rs, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_all_args_in_p(auto rs, auto j, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_count_ref_args(auto rs, auto nm, auto n);
[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_ok_p(auto ref, auto rs, auto nm, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_in_p(auto as, auto ps, auto nm, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_jump_tgt(auto tm, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_word_of_p(auto ref, auto w, auto q);
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_ns(auto ref, auto ns, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_at(auto ref, auto hn, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_word_eq_p(auto ref, auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_rw_type_trap_p(auto tm);
[[nodiscard]] AlVal xa_be_leaf_rw_sweep_pass(auto ref, auto ns, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pidx(auto ps, auto pn, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_q(auto ref, auto pset, auto q, auto ss, auto ws, auto ts);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_w(auto ref, auto w, auto ss, auto ts);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_uses_ok_p(auto ref, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_sites_ok_p(auto ss, auto tn);
[[nodiscard]] AlVal xa_be_leaf_rw_collapse_q(auto ref, auto q, auto heads);
[[nodiscard]] AlVal xa_be_leaf_rw_no_val_reads_p(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_cdrs(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_eqs(auto ref, auto ts, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts_acc(auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard(auto ref, auto pn, auto ws);
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard_ws(auto ref, auto pn, auto ws, auto found);
[[nodiscard]] AlVal xa_be_leaf_rw_guard_fold_keep(auto ref, auto g);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_q(auto ref, auto pset, auto q, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites_p(auto ss, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites(auto ref, auto ss, auto q);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_op_wl(auto ref, auto pset, auto w, auto wl, auto seen);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_ok_wl(auto ref, auto pset, auto wl);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites(auto ref, auto pset, auto ss, auto q, auto w, auto depth);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites_wl(auto ref, auto pset, auto wl);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_sib_rw(auto ref, auto pset, auto o, auto q, auto w, auto depth);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_sib_wl(auto ref, auto pset, auto q, auto w, auto wl, auto seen);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_op_rw(auto ref, auto pset, auto o, auto q, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_bool_q_ext(auto ref, auto pset, auto q, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool_acc(auto ref, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_set_add(auto m, auto xs);
[[nodiscard]] AlVal xa_be_leaf_rw_find_param(auto ps, auto n);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_is(auto ref, auto bn, auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_box_tail(auto ref, auto p, auto is, auto st);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_boxes(auto bs, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote(auto ref, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ns(auto ref, auto ns, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_is(auto is, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ps(auto ps, auto j, auto rs, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues_is(auto ref, auto adm, auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_true_p(auto ref, auto adm, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_base_p(auto ref, auto adm, auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_load_p(auto ref, auto adm, auto h);
[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues_ns(auto ref, auto ns, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_true_params(auto ref, auto ns, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_true_ps(auto ps, auto j, auto rs, auto trues);
[[nodiscard]] AlVal xa_be_leaf_rw_tagword_ok_p(auto ref, auto trues, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_uses_ok_p(auto ref, auto trues, auto h);
[[nodiscard]] AlVal xa_be_leaf_rw_chain_ok_p(auto ref, auto trues, auto ss, auto w, auto mask);
[[nodiscard]] AlVal xa_be_leaf_rw_true_uses_ok_p(auto ref, auto trues, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_uses_ok_p(auto ref, auto trues, auto c);
[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_sites_p(auto ref, auto trues, auto ss, auto c);
[[nodiscard]] AlVal xa_be_leaf_rw_refine_ok_p(auto ref, auto adm, auto trues, auto r);
[[nodiscard]] AlVal xa_be_leaf_rw_refine_sites_p(auto ref, auto adm, auto trues, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads(auto ref, auto adm, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads_is(auto ref, auto adm, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_prune_true_params(auto ref, auto trues, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_prune_tps(auto ref, auto bn, auto trues, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_chains(auto ref, auto adm);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_pass(auto ref, auto adm, auto ns, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_chain_inst_p(auto ref, auto adm, auto i);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_boxes(auto ref, auto bs);
[[nodiscard]] AlVal xa_be_leaf_rw_box_named(auto bs, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_box_insts(auto ref, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_del_insts(auto ref, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_retype(auto ref, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_adm_sub_p(auto adm, auto adm1, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_live(auto ref, auto ks);
[[nodiscard]] AlVal xa_be_leaf_rw_f64_live_acc(auto ref, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_boxes_gone_p(auto ref, auto bs);
[[nodiscard]] AlVal xa_be_leaf_rw_tag_all(auto m, auto ps, auto tg);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64(auto ref, auto ps);
[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64_acc(auto ref, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_after(auto is, auto p);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_scan(auto is, auto p, auto sz, auto fmap, auto sts);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_w_ok_p(auto w, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fsy_w(auto ref, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fsy_c(auto ref, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fold_tag(auto ref, auto w, auto tbits);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_ft_a(auto ref, auto ss, auto tbits, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_ft_eq(auto ref, auto ss, auto tbits, auto chg);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bdefs_ok_p(auto ref, auto is, auto inm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ds_in_p(auto ref, auto ds, auto inm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ss_in_p(auto ss, auto inm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_preds_in_p(auto rs, auto hn, auto seen);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_step_nx(auto ref, auto refs, auto cn, auto jn, auto csig, auto seen, auto colds, auto wl);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_jpreds_ok_p(auto ref, auto rs, auto okm, auto cm, auto st);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cpreds_ok_p(auto ref, auto cs, auto okm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_any_br_pred_p(auto ref, auto rs);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sl_is(auto ref, auto an, auto tch, auto cm, auto hn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fis_ok_p(auto is, auto div_p);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_frefs_ok_p(auto ref, auto rs, auto jn, auto rsym, auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cmp_op(auto rsym, auto uns_p);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_grow_ar(auto ref, auto an, auto tch, auto ns, auto cm, auto am);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_grow_ps(auto ref, auto ns, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_gp(auto ref, auto ps, auto j, auto rs, auto cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_pargs_sort(auto ref, auto rs, auto j, auto cm, auto cur, auto has_cm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_own_ar(auto am, auto ks, auto delm, auto slm, auto hdm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_own_cmp(auto cs, auto delm, auto slm, auto hdm, auto cmpm);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bargs_ok_p(auto cm, auto vs, auto v, auto as, auto ps, auto rebox_ok);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_tops_ok_p(auto ref, auto cm, auto vs, auto v, auto os);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eq_br_ok_p(auto delm, auto hdm, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_w_ok_p(auto ref, auto delm, auto hdm, auto w, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_or_ok_p(auto ref, auto delm, auto hdm, auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_keep(auto ref, auto an, auto tch, auto cm, auto am, auto own, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_maybe_rebox(auto ref, auto cm, auto hn, auto bref, auto uv);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_needs_rebox_p(auto cm, auto as, auto ps, auto v);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_subst_as(auto cm, auto as, auto ps, auto v, auto rep, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_one_ar(auto ref, auto cm, auto d);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_one_sl(auto ref, auto cm, auto kind, auto _hn, auto call_i, auto jp, auto a, auto b, auto ex, auto _hb);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eops(auto ref, auto cm, auto os, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eargs(auto ref, auto cm, auto as, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_all_words(auto ref, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_op_uses(auto ref, auto vs, auto op, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ou_ss(auto ss, auto op, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bo_ns(auto ref, auto ns, auto tch);
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_q(auto ref, auto pset, auto q, auto ss, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_untag3_p(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_free_ss(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_imm_s(auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dist_emit(auto ref, auto bn, auto ins, auto nm, auto op, auto a, auto p, auto q, auto pre, auto g);
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dist_mask(auto ref, auto bn, auto ins, auto nm, auto a, auto side, auto fold, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_r12_opt(auto ref, auto nm, auto g);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_def(auto ref, auto an, auto n, auto st);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_ins(auto ref, auto an, auto rs, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_uses(auto ref, auto n, auto ss, auto work, auto st);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_targets(auto ref, auto rs, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_tgt_ps(auto as, auto ps, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_ops_imm(auto os, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_ins(auto ref, auto rs, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_uses(auto ref, auto n, auto ss, auto work, auto ws);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_cmp_read_p(auto ss);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_args(auto as, auto k, auto bn, auto slot, auto j, auto o, auto acc, auto hit);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_nth(auto xs, auto j, auto o, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_fixw(auto ref, auto y);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_z_p(auto ref, auto an, auto y, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_zs_p(auto ref, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_m8_p(auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_need_rs(auto ref, auto mem, auto rs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_const(auto ref, auto y);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_refs(auto ref, auto an, auto mem, auto bn, auto rs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_loop_p(auto ref, auto mem, auto ms);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_masked_p(auto ref, auto mem, auto ms);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_masked_rs(auto ref, auto mem, auto rs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_closed_p(auto ref, auto ms, auto pset);
[[nodiscard]] AlVal xa_be_leaf_rw_r14_edges_in_p(auto ref, auto n, auto ss, auto pset);

/// True when operand o is `(imm-i v)`.
[[nodiscard]] AlVal xa_be_leaf_rw_imm_p(auto o, auto v) {
  return (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, o)) &&
    (al_nth(int64_t{1}, o) == v));
}

/// Instruction defining nm when its opcode is op, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_dop(auto ref, auto nm, auto op) {
  const auto i = al_if(al_truthy(nm), [&]() { return xa_be_leaf_rw_dinst(ref, nm); }, [&]() { return nullptr; });
  if (al_truthy(i) && al_equal(xa_be_leaf_rw_op(i), op)) {
    return i;
  } else {
    return nullptr;
  }
}

/// `(call.rt (sym s) args...)` symbol name of ins, or "".
[[nodiscard]] AlVal xa_be_leaf_rw_rt_sym(auto ins) {
  const auto a = xa_air_inst_args(ins);
  if (al_equal(xa_be_leaf_rw_op(ins), "call.rt") &&
    al_is_pair(a) &&
    al_is_pair(al_head(a)) &&
    al_eq(al_head(al_head(a)), al_sym("imm-sym"))) {
    return al_str(al_nth(int64_t{1}, al_head(a)));
  } else {
    return "";
  }
}

/// Operand i of ins.
[[nodiscard]] AlVal xa_be_leaf_rw_arg(auto ins, auto i) {
  return al_nth(i, xa_air_inst_args(ins));
}

/// True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
/// which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
/// terminator and matching edges, and scans `order` on multi-pred joins).
[[nodiscard]] AlVal xa_be_leaf_rw_single_entry_p(auto ref, auto bn, auto pb, auto k) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto rs = xa_be_leaf_rw_refs_to(ref, bn);
  return al_and(
    b,
    [&]() -> AlVal {
      return (al_is_null(xa_be_leaf_rb_params(b)) &&
        al_is_pair(rs) &&
        al_is_null(al_tail(rs)) &&
        al_equal(al_nth(int64_t{0}, al_head(rs)), pb) &&
        (al_nth(int64_t{1}, al_head(rs)) == k));
    }
  );
}

/// Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_param(auto ref, auto pn, auto ty) {
  const auto d = xa_be_leaf_rw_def(ref, pn);
  const auto b = al_if(al_truthy(d), [&]() { return xa_be_leaf_rw_blk(ref, al_head(d)); }, [&]() { return nullptr; });
  const auto r1 = al_if((al_truthy(b) && al_equal(al_head(d), al_head(al_get(ref, "order")))), [&]() { return al_put(ref, "params", xa_be_leaf_rw_retype_ps(al_get(ref, "params"), pn, ty)); }, [&]() { return ref; });
  if (al_is_null(b)) {
    return r1;
  } else {
    return xa_be_leaf_rw_put_blk(
      r1,
      xa_be_leaf_rb_mk(
        al_head(d),
        xa_be_leaf_rw_retype_ps(xa_be_leaf_rb_params(b), pn, ty),
        xa_be_leaf_rb_insts(b),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps(auto ps, auto pn, auto ty) {
  return xa_be_leaf_rw_retype_ps_acc(ps, pn, ty, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_retype_ps_acc(auto ps, auto pn, auto ty, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(ps)), pn)) {
    return xa_rev_prepend(acc, al_cons(al_list(pn, ty, nullptr), al_tail(ps)));
  } else {
    return xa_be_leaf_rw_retype_ps_acc(al_tail(ps), pn, ty, al_cons(al_head(ps), acc));
  }
}

/// Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_dst(auto ref, auto nm, auto ty, auto args) {
  const auto d = xa_be_leaf_rw_def(ref, nm);
  const auto ins = al_tail(d);
  return xa_be_leaf_rw_repl_inst(
    ref,
    al_head(d),
    ins,
    xa_air_mk_inst(
      al_list(al_list(nm, ty)),
      xa_air_inst_op(ins),
      al_if(al_is_null(args), [&]() { return xa_air_inst_args(ins); }, [&]() { return args; }),
      nullptr,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    )
  );
}

/// Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
/// reference (R10's enumeration). Returns the list.
[[nodiscard]] AlVal xa_be_leaf_rw_pass_closure(auto ref, auto pset) {
  const auto n = xa_be_leaf_rw_pass_step(ref, al_tail(al_get(ref, "order")), pset);
  if (xa_list_len(n) == xa_list_len(pset)) {
    return pset;
  } else {
    return xa_be_leaf_rw_pass_closure(ref, n);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pass_step(auto ref, auto ns, auto pset) {
  if (al_is_null(ns)) {
    return pset;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto rs = xa_be_leaf_rw_refs_to(ref, al_head(ns));
    return xa_be_leaf_rw_pass_step(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_pass_ps(xa_be_leaf_rb_params(b), int64_t{0}, rs, pset)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pass_ps(auto ps, auto j, auto rs, auto pset) {
  if (al_is_null(ps)) {
    return pset;
  } else if (al_is_pair(rs) &&
    (!(al_truthy(al_member(al_head(al_head(ps)), pset)))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, pset))) {
    return xa_be_leaf_rw_pass_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_cons(al_head(al_head(ps)), pset)
    );
  } else {
    return xa_be_leaf_rw_pass_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, pset);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_args_in_p(auto rs, auto j, auto pset) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(rs)));
    return al_and(
      xa_be_leaf_rw_vname(a),
      [&]() -> AlVal {
        return al_member(xa_be_leaf_rw_vname(a), pset);
      }
    );
  }())) {
    return xa_be_leaf_rw_all_args_in_p(al_tail(rs), j, pset);
  } else {
    return nullptr;
  }
}

/// True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
[[nodiscard]] AlVal xa_be_leaf_rw_edge_site_p(auto ref, auto s, auto nm, auto pset) {
  return al_and(
    al_eq(al_nth(int64_t{1}, s), al_sym("term")),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_edge_args_ok_p(
          ref,
          xa_be_leaf_iv_term_refs(al_nth(int64_t{2}, s)),
          nm,
          pset
        ),
        [&]() -> AlVal {
          return (xa_be_leaf_rw_count_ops(xa_air_term_args(al_nth(int64_t{2}, s)), nm, int64_t{0}) == xa_be_leaf_rw_count_ref_args(
            xa_be_leaf_iv_term_refs(al_nth(int64_t{2}, s)),
            nm,
            int64_t{0}
          ));
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_count_ref_args(auto rs, auto nm, auto n) {
  if (al_is_null(rs)) {
    return n;
  } else {
    return xa_be_leaf_rw_count_ref_args(
      al_tail(rs),
      nm,
      xa_be_leaf_rw_count_ops(al_nth(int64_t{2}, al_head(rs)), nm, n)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_ok_p(auto ref, auto rs, auto nm, auto pset) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_edge_args_in_p(
    al_nth(int64_t{2}, al_head(rs)),
    xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(rs)))),
    nm,
    pset
  ))) {
    return xa_be_leaf_rw_edge_args_ok_p(ref, al_tail(rs), nm, pset);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_edge_args_in_p(auto as, auto ps, auto nm, auto pset) {
  if (al_is_null(as) || al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(as), nm)) &&
    (!(al_truthy(al_member(al_head(al_head(ps)), pset))))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_edge_args_in_p(al_tail(as), al_tail(ps), nm, pset);
  }
}

/// Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
/// `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
/// `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
/// one parameter and exactly the two predecessors F and C.
[[nodiscard]] AlVal xa_be_leaf_rw_r4_match(auto ref, auto hn, auto q) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tt = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tt, "l.and");
  const auto w = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto fn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto fb = al_if(al_truthy(fn), [&]() { return xa_be_leaf_rw_blk(ref, fn); }, [&]() { return nullptr; });
  const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
  if (al_truthy(w) &&
    al_truthy(xa_be_leaf_rw_word_of_p(ref, w, q)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
    const auto fi = xa_be_leaf_rb_insts(fb);
    const auto ci2 = xa_be_leaf_rb_insts(cb);
    const auto ftm = xa_be_leaf_rb_term(fb);
    const auto ctm = xa_be_leaf_rb_term(cb);
    const auto x = [&]() -> AlVal {
      if (al_is_pair(fi) &&
        al_is_null(al_tail(fi)) &&
        al_equal(xa_be_leaf_rw_op(al_head(fi)), "l.sar") &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(fi), int64_t{1}), int64_t{3})) &&
        al_truthy(xa_be_leaf_rw_word_of_p(
          ref,
          xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(fi), int64_t{0})),
          q
        ))) {
        return xa_be_leaf_rw_d0(al_head(fi));
      } else {
        return nullptr;
      }
    }();
    const auto y = [&]() -> AlVal {
      if (al_is_pair(ci2) &&
        al_is_null(al_tail(ci2)) &&
        al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
        al_equal(xa_be_leaf_rw_rt_sym(al_head(ci2)), "rt_w1d_val_to_low_u64") &&
        (xa_list_len(xa_air_inst_args(al_head(ci2))) == int64_t{2}) &&
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(ci2), int64_t{1}), q))) {
        return xa_be_leaf_rw_d0(al_head(ci2));
      } else {
        return nullptr;
      }
    }();
    const auto jn = xa_be_leaf_rw_jump_tgt(ftm, x);
    const auto jb = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_blk(ref, jn); }, [&]() { return nullptr; });
    if (al_truthy(x) &&
      al_truthy(y) &&
      al_truthy(jn) &&
      al_equal(jn, xa_be_leaf_rw_jump_tgt(ctm, y)) &&
      al_truthy(jb) &&
      (xa_list_len(xa_be_leaf_rb_params(jb)) == int64_t{1}) &&
      (xa_list_len(xa_be_leaf_rw_refs_to(ref, jn)) == int64_t{2})) {
      return al_list(fn, cn, jn, tt, c);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_jump_tgt(auto tm, auto v) {
  const auto ta = xa_air_term_args(tm);
  if (al_truthy(v) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(ta) &&
    al_is_pair(al_nth(int64_t{2}, al_head(ta))) &&
    al_is_null(al_tail(al_nth(int64_t{2}, al_head(ta)))) &&
    al_truthy(xa_be_leaf_rw_var_p(al_head(al_nth(int64_t{2}, al_head(ta))), v))) {
    return al_nth(int64_t{1}, al_head(ta));
  } else {
    return nullptr;
  }
}

/// True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
[[nodiscard]] AlVal xa_be_leaf_rw_word_of_p(auto ref, auto w, auto q) {
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_equal(w, q)) {
    return true;
  } else {
    const auto i = xa_be_leaf_rw_dop(ref, w, "l.val.bits");
    return al_and(
      i,
      [&]() -> AlVal {
        return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), q);
      }
    );
  }
}

/// Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
/// becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
[[nodiscard]] AlVal xa_be_leaf_rw_r4_apply(auto ref, auto hn, auto m, auto word) {
  const auto jn = al_nth(int64_t{2}, m);
  const auto jb = xa_be_leaf_rw_blk(ref, jn);
  const auto pn = al_head(al_head(xa_be_leaf_rb_params(jb)));
  const auto r1 = xa_be_leaf_rw_put_blk(
    ref,
    xa_be_leaf_rb_mk(
      jn,
      nullptr,
      xa_be_leaf_rb_insts(jb),
      xa_be_leaf_rb_term(jb),
      xa_be_leaf_rb_attrs(jb)
    )
  );
  const auto r2 = xa_be_leaf_rw_set_term(
    r1,
    hn,
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jn, nullptr)),
      nullptr,
      nullptr
    )
  );
  const auto r3 = xa_be_leaf_rw_rm_blks(r2, al_list(al_nth(int64_t{0}, m), al_nth(int64_t{1}, m)));
  return xa_be_leaf_rw_log(xa_be_leaf_rw_subst(r3, pn, word), al_list(al_sym("r4"), hn, jn));
}

/// Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
/// tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
/// head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard(auto ref, auto w) {
  return xa_be_leaf_rw_int_guard_ns(ref, al_get(ref, "order"), w);
}

[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_ns(auto ref, auto ns, auto w) {
  if (al_is_null(ns)) {
    return nullptr;
  } else {
    const auto m = xa_be_leaf_rw_int_guard_at(ref, al_head(ns), w);
    if (al_truthy(m)) {
      return m;
    } else {
      return xa_be_leaf_rw_int_guard_ns(ref, al_tail(ns), w);
    }
  }
}

/// Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
/// congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_n1(auto ref, auto nb, auto nta, auto tn, auto w) {
  const auto g1 = al_if(al_truthy(nta), [&]() { return xa_be_leaf_rw_vname(al_head(nta)); }, [&]() { return nullptr; });
  const auto g1i = xa_be_leaf_rw_dop(ref, g1, "l.eq");
  const auto is = xa_be_leaf_rb_insts(nb);
  if (al_is_null(g1i) ||
    (!(al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, int64_t{1}), int64_t{6})))) ||
    (!(xa_be_leaf_rw_nuses(ref, g1) == int64_t{1}))) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, int64_t{0}), tn)) &&
    al_equal(is, al_list(g1i))) {
    return al_cons(g1, nullptr);
  } else if ((xa_list_len(is) == int64_t{3}) && al_equal(al_nth(int64_t{2}, is), g1i)) {
    const auto i0 = al_nth(int64_t{0}, is);
    const auto i1 = al_nth(int64_t{1}, is);
    const auto w2 = xa_be_leaf_rw_d0(i0);
    const auto t2 = xa_be_leaf_rw_d0(i1);
    if (al_equal(xa_be_leaf_rw_op(i0), "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_word_eq_p(ref, w2, w)) &&
      al_equal(xa_be_leaf_rw_op(i1), "l.and") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, int64_t{0}), w2)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i1, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, int64_t{0}), t2)) &&
      (xa_be_leaf_rw_nuses(ref, w2) == int64_t{1}) &&
      (xa_be_leaf_rw_nuses(ref, t2) == int64_t{1})) {
      return al_cons(g1, al_list(w2, t2));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_int_guard_at(auto ref, auto hn, auto w) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if(al_equal(xa_be_leaf_rw_top(h), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto g0 = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto gi = xa_be_leaf_rw_dop(ref, g0, "l.eq");
  const auto tn = [&]() -> AlVal {
    if (al_truthy(gi) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(gi, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(gi, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tn, "l.and");
  const auto ok = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_word_eq_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0})), w))) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
    } else {
      return nullptr;
    }
  }();
  const auto n1 = al_if(al_truthy(ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto nb = al_if(al_truthy(n1), [&]() { return xa_be_leaf_rw_blk(ref, n1); }, [&]() { return nullptr; });
  const auto nta = al_if((al_truthy(nb) && al_equal(xa_be_leaf_rw_top(nb), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(nb)); }, [&]() { return nullptr; });
  const auto m1 = al_if(al_truthy(nta), [&]() { return xa_be_leaf_rw_int_guard_n1(ref, nb, nta, tn, w); }, [&]() { return nullptr; });
  const auto tr = al_if(al_truthy(nta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, nta)); }, [&]() { return nullptr; });
  const auto trb = al_if(al_truthy(tr), [&]() { return xa_be_leaf_rw_blk(ref, tr); }, [&]() { return nullptr; });
  if (al_truthy(m1) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, nta)), ok) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, nta))) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, n1, hn, int64_t{2})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, tr, n1, int64_t{2})) &&
    al_truthy(trb) &&
    al_truthy(xa_be_leaf_rw_cold_p(trb)) &&
    al_is_null(xa_be_leaf_rb_insts(trb)) &&
    al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb)))) {
    return al_list(hn, n1, tr, tn, g0, al_head(m1));
  } else {
    return nullptr;
  }
}

/// True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
[[nodiscard]] AlVal xa_be_leaf_rw_word_eq_p(auto ref, auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    const auto ia = xa_be_leaf_rw_dop(ref, a, "l.val.bits");
    const auto ib = xa_be_leaf_rw_dop(ref, b, "l.val.bits");
    return al_and(
      ia,
      [&]() -> AlVal {
        return al_and(
          ib,
          [&]() -> AlVal {
            return al_equal(xa_be_leaf_rw_arg(ia, int64_t{0}), xa_be_leaf_rw_arg(ib, int64_t{0}));
          }
        );
      }
    );
  }
}

/// True when tm is exactly `(trap (sym type))`.
[[nodiscard]] AlVal xa_be_leaf_rw_type_trap_p(auto tm) {
  return (al_equal(al_str(xa_air_term_op(tm)), "trap") &&
    al_is_pair(xa_air_term_args(tm)) &&
    al_is_null(al_tail(xa_air_term_args(tm))) &&
    al_equal(xa_air_v_trap_kind_norm(al_head(xa_air_term_args(tm))), "type"));
}

/// Delete, to a fixpoint, every pure instruction among names ns that became dead.
[[nodiscard]] AlVal xa_be_leaf_rw_sweep(auto ref, auto ns) {
  const auto r = xa_be_leaf_rw_sweep_pass(ref, ns, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_leaf_rw_sweep(al_head(r), ns);
  } else {
    return al_head(r);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sweep_pass(auto ref, auto ns, auto chg) {
  if (al_is_null(ns)) {
    return al_cons(ref, chg);
  } else {
    const auto i = xa_be_leaf_rw_dinst(ref, al_head(ns));
    if (al_truthy(i) &&
      al_truthy(xa_be_leaf_rw_pure_p(i)) &&
      al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(i), nullptr)))) {
      return xa_be_leaf_rw_sweep_pass(
        xa_be_leaf_rw_del_def(ref, al_head(ns), al_sym("r10")),
        al_tail(ns),
        true
      );
    } else {
      return xa_be_leaf_rw_sweep_pass(ref, al_tail(ns), chg);
    }
  }
}

/// Every SSA name defined by an instruction in ref.
[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts(auto ref) {
  return xa_be_leaf_rw_all_dsts_ns(ref, al_get(ref, "order"), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_dsts_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_rw_all_dsts_ns(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), acc)
    );
  }
}

/// True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
[[nodiscard]] AlVal xa_be_leaf_rw_entry_pass_p(auto ref, auto pn) {
  const auto en = al_head(al_get(ref, "order"));
  const auto j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, en)), pn, int64_t{0});
  return al_and(
    j,
    [&]() -> AlVal {
      return xa_be_leaf_rw_all_args_in_p(xa_be_leaf_rw_refs_to(ref, en), j, al_list(pn));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_pidx(auto ps, auto pn, auto i) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ps)), pn)) {
    return i;
  } else {
    return xa_be_leaf_rw_pidx(al_tail(ps), pn, al_fx_add(i, int64_t{1}));
  }
}

/// Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
/// `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
/// only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
/// `(words tags)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_u64_closure(auto ref, auto pset, auto qs, auto ws, auto ts) {
  if (al_is_null(qs)) {
    return al_list(ws, ts);
  } else {
    const auto r = xa_be_leaf_rw_u64_q(
      ref,
      pset,
      al_head(qs),
      xa_be_leaf_rw_sites(ref, al_head(qs)),
      ws,
      ts
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_u64_closure(
        ref,
        pset,
        al_tail(qs),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_q(auto ref, auto pset, auto q, auto ss, auto ws, auto ts) {
  if (al_is_null(ss)) {
    return al_list(ws, ts);
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_u64_q(ref, pset, q, al_tail(ss), ws, ts);
    } else if (al_equal(op, "call.rt") && al_equal(xa_be_leaf_rw_rt_sym(ins), "rt_w1d_val_to_low_u64")) {
      return xa_be_leaf_rw_u64_q(ref, pset, q, al_tail(ss), ws, ts);
    } else if (al_equal(op, "l.val.bits")) {
      const auto tr = xa_be_leaf_rw_u64_w(
        ref,
        xa_be_leaf_rw_d0(ins),
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        ts
      );
      if (al_eq(tr, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_u64_q(
          ref,
          pset,
          q,
          al_tail(ss),
          al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), ws),
          tr
        );
      }
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_w(auto ref, auto w, auto ss, auto ts) {
  if (al_is_null(ss)) {
    return ts;
  } else {
    const auto ins = al_nth(int64_t{2}, al_head(ss));
    const auto op = al_if(al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
    if (al_equal(op, "l.and") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), w)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, int64_t{1}), int64_t{7})) &&
      al_truthy(xa_be_leaf_rw_tag_uses_ok_p(ref, xa_be_leaf_rw_d0(ins)))) {
      return xa_be_leaf_rw_u64_w(ref, w, al_tail(ss), al_cons(xa_be_leaf_rw_d0(ins), ts));
    } else if (al_equal(op, "l.sar") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), w)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_u64_w(ref, w, al_tail(ss), ts);
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_uses_ok_p(auto ref, auto tn) {
  return xa_be_leaf_rw_tag_sites_ok_p(xa_be_leaf_rw_sites(ref, tn), tn);
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_sites_ok_p(auto ss, auto tn) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_op(i), "l.eq"),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), tn),
              [&]() -> AlVal {
                return al_or(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{0}),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{6});
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_tag_sites_ok_p(al_tail(ss), tn);
  } else {
    return nullptr;
  }
}

/// Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
/// entry-guard head g0name.
[[nodiscard]] AlVal xa_be_leaf_rw_diamond_heads(auto ref, auto q, auto ns, auto g0name, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
    const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
    const auto ti = [&]() -> AlVal {
      if (al_truthy(ci) &&
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
        return xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0})), "l.and");
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_and(
      ti,
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(c, g0name))),
          [&]() -> AlVal {
            return xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0})), q);
          }
        );
      }
    );
    return xa_be_leaf_rw_diamond_heads(
      ref,
      q,
      al_tail(ns),
      g0name,
      al_if(al_truthy(hit), [&]() { return al_cons(al_head(ns), acc); }, [&]() { return acc; })
    );
  }
}

/// Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
/// match exactly.
[[nodiscard]] AlVal xa_be_leaf_rw_collapse_all(auto ref, auto qs, auto g0name) {
  if (al_is_null(qs)) {
    return ref;
  } else {
    const auto r = xa_be_leaf_rw_collapse_q(
      ref,
      al_head(qs),
      xa_be_leaf_rw_diamond_heads(ref, al_head(qs), al_get(ref, "order"), g0name, nullptr)
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_collapse_all(r, al_tail(qs), g0name);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_collapse_q(auto ref, auto q, auto heads) {
  if (al_is_null(heads)) {
    return ref;
  } else {
    const auto m = xa_be_leaf_rw_r4_match(ref, al_head(heads), q);
    if (al_is_null(m)) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_collapse_q(
        xa_be_leaf_rw_r4_apply(ref, al_head(heads), m, al_list(al_sym("var"), q)),
        q,
        al_tail(heads)
      );
    }
  }
}

/// True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
[[nodiscard]] AlVal xa_be_leaf_rw_closure_empty_p(auto ref, auto qs) {
  if (al_is_null(qs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_no_val_reads_p(xa_be_leaf_rw_sites(ref, al_head(qs))))) {
    return xa_be_leaf_rw_closure_empty_p(ref, al_tail(qs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_no_val_reads_p(auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_truthy(xa_be_x64_leaf_in_p(
      xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))),
      sexp("l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx")
    ))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_no_val_reads_p(al_tail(ss));
  }
}

/// Retype every name of qs (block or function parameters) to ty.
[[nodiscard]] AlVal xa_be_leaf_rw_retype_all(auto ref, auto qs, auto ty) {
  if (al_is_null(qs)) {
    return ref;
  } else {
    return xa_be_leaf_rw_retype_all(
      xa_be_leaf_rw_retype_param(ref, al_head(qs), ty),
      al_tail(qs),
      ty
    );
  }
}

/// (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
/// pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
/// diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
/// tagged fallback tag).
[[nodiscard]] AlVal xa_be_leaf_rw_r11_u64(auto ref, auto pn) {
  const auto tg = al_get(al_get(ref, "tags"), pn);
  const auto pset = [&]() -> AlVal {
    if ((al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) &&
      al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn))) {
      return xa_be_leaf_rw_pass_closure(ref, al_list(pn));
    } else {
      return nullptr;
    }
  }();
  const auto cl = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_u64_closure(ref, pset, pset, nullptr, nullptr); }, [&]() { return al_sym("fail"); });
  const auto g = al_if(al_eq(cl, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_u64_guard(ref, pn, al_nth(int64_t{0}, cl)); });
  if (al_eq(cl, al_sym("fail")) || al_eq(g, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = al_if(al_is_null(g), [&]() { return ref; }, [&]() { return xa_be_leaf_rw_guard_fold_keep(ref, g); });
    const auto r2 = xa_be_leaf_rw_collapse_all(
      r1,
      pset,
      al_if(al_truthy(g), [&]() { return al_nth(int64_t{4}, g); }, [&]() { return nullptr; })
    );
    const auto r3 = [&]() -> AlVal {
      if (al_eq(r2, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_sweep(
          r2,
          xa_append_fast(
            xa_be_leaf_rw_tag_eqs(ref, al_nth(int64_t{1}, cl), nullptr),
            xa_append_fast(
              al_nth(int64_t{1}, cl),
              xa_be_leaf_rw_cdrs(al_nth(int64_t{0}, cl), nullptr)
            )
          )
        );
      }
    }();
    const auto r4 = al_if(al_eq(r3, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_retype_all(r3, pset, "i64"); });
    if (al_eq(r4, al_sym("fail")) || (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r4, pset))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(r4, "tags", al_put(al_get(r4, "tags"), pn, "raw-u64-mod")),
          al_list(al_sym("r11"), pn, "raw-u64-mod")
        )
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_cdrs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_cdrs(al_tail(xs), al_cons(al_tail(al_head(xs)), acc));
  }
}

/// Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
[[nodiscard]] AlVal xa_be_leaf_rw_tag_eqs(auto ref, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_be_leaf_rw_tag_eqs(
      ref,
      al_tail(ts),
      xa_append_fast(xa_be_leaf_rw_site_dsts(xa_be_leaf_rw_sites(ref, al_head(ts))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts(auto ss) {
  return xa_be_leaf_rw_site_dsts_acc(ss, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_site_dsts_acc(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst"))) {
    return xa_be_leaf_rw_site_dsts_acc(
      al_tail(ss),
      al_cons(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), acc)
    );
  } else {
    return xa_be_leaf_rw_site_dsts_acc(al_tail(ss), acc);
  }
}

/// The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
/// tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard(auto ref, auto pn, auto ws) {
  return xa_be_leaf_rw_u64_guard_ws(ref, pn, ws, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_u64_guard_ws(auto ref, auto pn, auto ws, auto found) {
  if (al_is_null(ws)) {
    return found;
  } else {
    const auto g = al_if(al_equal(al_head(al_head(ws)), pn), [&]() { return xa_be_leaf_rw_int_guard(ref, al_tail(al_head(ws))); }, [&]() { return nullptr; });
    if (al_truthy(g) &&
      al_truthy(found) &&
      (!(al_equal(al_nth(int64_t{0}, g), al_nth(int64_t{0}, found))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_u64_guard_ws(
        ref,
        pn,
        al_tail(ws),
        al_if(al_truthy(g), [&]() { return g; }, [&]() { return found; })
      );
    }
  }
}

/// Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
[[nodiscard]] AlVal xa_be_leaf_rw_guard_fold_keep(auto ref, auto g) {
  const auto h = xa_be_leaf_rw_blk(ref, al_nth(int64_t{0}, g));
  if (al_is_null(h) || (!(al_equal(xa_be_leaf_rw_top(h), "br")))) {
    return ref;
  } else {
    const auto ok = al_nth(int64_t{1}, xa_air_term_args(xa_be_leaf_rb_term(h)));
    const auto r1 = xa_be_leaf_rw_set_term(
      ref,
      al_nth(int64_t{0}, g),
      xa_air_mk_term("jump", al_list(ok), nullptr, nullptr)
    );
    return xa_be_leaf_rw_log(
      xa_be_leaf_rw_sweep(
        xa_be_leaf_rw_prune(r1),
        al_list(al_nth(int64_t{4}, g), al_nth(int64_t{3}, g))
      ),
      al_list(al_sym("guard"), al_nth(int64_t{0}, g))
    );
  }
}

/// Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
/// reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_closure(auto ref, auto pset, auto qs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_bool_q(ref, pset, al_head(qs), xa_be_leaf_rw_sites(ref, al_head(qs)), acc);
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_bool_closure(ref, pset, al_tail(qs), r);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_q(auto ref, auto pset, auto q, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_bool_q(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(ins)), "ret")) {
      return xa_be_leaf_rw_bool_q(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_truthy_sites_p(
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        xa_be_leaf_rw_d0(ins)
      ))) {
      return xa_be_leaf_rw_bool_q(
        ref,
        pset,
        q,
        al_tail(ss),
        al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), acc)
      );
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites_p(auto ss, auto w) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          (al_equal(xa_be_leaf_rw_op(i), "l.eq") || al_equal(xa_be_leaf_rw_op(i), "l.ne")),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
              [&]() -> AlVal {
                return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7});
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_truthy_sites_p(al_tail(ss), w);
  } else {
    return nullptr;
  }
}

/// Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
/// words (R7 consumers).
[[nodiscard]] AlVal xa_be_leaf_rw_truthy_rewrite(auto ref, auto ws) {
  if (al_is_null(ws)) {
    return ref;
  } else {
    const auto q = al_head(al_head(ws));
    const auto w = al_tail(al_head(ws));
    const auto r1 = xa_be_leaf_rw_truthy_sites(ref, xa_be_leaf_rw_sites(ref, w), q);
    return xa_be_leaf_rw_truthy_rewrite(xa_be_leaf_rw_del_def(r1, w, al_sym("r7")), al_tail(ws));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_truthy_sites(auto ref, auto ss, auto q) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    const auto ni = xa_air_mk_inst(
      xa_air_inst_dsts(i),
      xa_air_inst_op(i),
      al_list(al_list(al_sym("var"), q), al_list(al_sym("imm-i"), int64_t{0})),
      xa_air_inst_facts(i),
      xa_air_inst_src(i),
      xa_air_inst_attrs(i)
    );
    return xa_be_leaf_rw_truthy_sites(
      xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, al_head(ss)), i, ni),
      al_tail(ss),
      q
    );
  }
}

/// (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
/// (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
/// (sort `val-bool`).
[[nodiscard]] AlVal xa_be_leaf_rw_r11_bool(auto ref, auto pn) {
  const auto tg = al_get(al_get(ref, "tags"), pn);
  const auto pset = al_if((al_equal(tg, "val-bool-pending") && al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn))), [&]() { return xa_be_leaf_rw_pass_closure(ref, al_list(pn)); }, [&]() { return nullptr; });
  const auto ws = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_bool_closure(ref, pset, pset, nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_truthy_rewrite(ref, ws), pset, "i64");
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(al_put(r1, "tags", al_put(al_get(r1, "tags"), pn, "raw-bool")), "vb", xa_be_leaf_rw_set_add(al_get(r1, "vb"), pset)),
          al_list(al_sym("r11"), pn, "raw-bool")
        )
      );
    }
  }
}

/// Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_canon(auto ref, auto pset, auto o) {
  const auto wn = xa_be_leaf_rw_vname(o);
  const auto wi = al_if(al_truthy(wn), [&]() { return xa_be_leaf_rw_dop(ref, wn, "l.val.bits"); }, [&]() { return nullptr; });
  const auto vn = al_if(al_truthy(wi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, int64_t{0})); }, [&]() { return nullptr; });
  if (al_is_null(vn)) {
    return nullptr;
  } else if (al_truthy(al_member(vn, pset))) {
    return al_list(al_sym("var"), vn);
  } else {
    return xa_be_leaf_rw_bool_const(ref, vn);
  }
}

/// True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
/// equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
/// True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
/// or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
/// worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_op_p(auto ref, auto pset, auto o, auto w) {
  return xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, al_list(al_cons(o, int64_t{3})), AlMap{});
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_op_wl(auto ref, auto pset, auto w, auto wl, auto seen) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto o = al_head(al_head(wl));
    const auto depth = al_tail(al_head(wl));
    const auto rest = al_tail(wl);
    if (al_truthy(xa_be_leaf_rw_var_p(o, w)) ||
      al_truthy(xa_be_leaf_rw_imm_p(o, int64_t{7})) ||
      al_truthy(xa_be_leaf_rw_imm_p(o, int64_t{15})) ||
      (!(al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, o))))) {
      return xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, rest, seen);
    } else if (depth <= int64_t{0}) {
      return nullptr;
    } else {
      const auto sn = xa_be_leaf_rw_vname(o);
      const auto si = al_if((al_truthy(sn) && (!(al_has(seen, sn))) && (xa_be_leaf_rw_nuses(ref, sn) == int64_t{1})), [&]() { return xa_be_leaf_rw_dop(ref, sn, "l.select"); }, [&]() { return nullptr; });
      if (al_truthy(si) &&
        al_equal(xa_be_leaf_rw_dty(si), "i64") &&
        (!(al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, int64_t{0}), w))))) {
        const auto d1 = al_fx_sub(depth, int64_t{1});
        return xa_be_leaf_rw_bool_sel_op_wl(
          ref,
          pset,
          w,
          al_cons(al_cons(xa_be_leaf_rw_arg(si, int64_t{1}), d1), al_cons(al_cons(xa_be_leaf_rw_arg(si, int64_t{2}), d1), rest)),
          al_put(seen, sn, true)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
/// whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_ok_p(auto ref, auto pset, auto ss, auto w) {
  return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, al_list(al_list(ss, w, int64_t{4})));
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_ok_wl(auto ref, auto pset, auto wl) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto item = al_head(wl);
    const auto ss = al_nth(int64_t{0}, item);
    const auto w = al_nth(int64_t{1}, item);
    const auto depth = al_nth(int64_t{2}, item);
    const auto rest = al_tail(wl);
    if (al_is_null(ss)) {
      return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, rest);
    } else if (depth < int64_t{0}) {
      return nullptr;
    } else {
      const auto i = al_nth(int64_t{2}, al_head(ss));
      const auto op = al_if(al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
      const auto as = al_if(al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")), [&]() { return xa_air_inst_args(i); }, [&]() { return nullptr; });
      const auto a0 = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
      const auto a1 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
      const auto a2 = al_if((al_is_pair(as) && al_is_pair(al_tail(as)) && al_is_pair(al_tail(al_tail(as)))), [&]() { return al_nth(int64_t{2}, as); }, [&]() { return nullptr; });
      const auto tail = al_cons(al_list(al_tail(ss), w, depth), rest);
      if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        ((al_truthy(xa_be_leaf_rw_var_p(a0, w)) &&
            (al_truthy(xa_be_leaf_rw_imm_p(a1, int64_t{7})) ||
              al_truthy(xa_be_leaf_rw_imm_p(a1, int64_t{15})) ||
              (!(al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, a1)))))) ||
          (al_truthy(xa_be_leaf_rw_var_p(a1, w)) &&
            (al_truthy(xa_be_leaf_rw_imm_p(a0, int64_t{7})) ||
              al_truthy(xa_be_leaf_rw_imm_p(a0, int64_t{15})) ||
              (!(al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, a0)))))))) {
        return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, tail);
      } else if (al_equal(op, "l.select") &&
        al_equal(xa_be_leaf_rw_dty(i), "i64") &&
        (!(al_truthy(xa_be_leaf_rw_var_p(a0, w)))) &&
        al_truthy(xa_be_leaf_rw_bool_sel_op_p(ref, pset, a1, w)) &&
        al_truthy(xa_be_leaf_rw_bool_sel_op_p(ref, pset, a2, w))) {
        const auto d = xa_be_leaf_rw_d0(i);
        return xa_be_leaf_rw_bool_word_ok_wl(
          ref,
          pset,
          al_cons(al_list(xa_be_leaf_rw_sites(ref, d), d, al_fx_sub(depth, int64_t{1})), tail)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
/// the `l.val.bits` words (R7/R7b consumers).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_words_rw(auto ref, auto pset, auto ws) {
  if (al_is_null(ws)) {
    return ref;
  } else {
    const auto q = al_head(al_head(ws));
    const auto w = al_tail(al_head(ws));
    const auto r1 = xa_be_leaf_rw_bool_word_sites(ref, pset, xa_be_leaf_rw_sites(ref, w), q, w, int64_t{4});
    return xa_be_leaf_rw_bool_words_rw(
      xa_be_leaf_rw_del_def(r1, w, al_sym("r7")),
      pset,
      al_tail(ws)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites(auto ref, auto pset, auto ss, auto q, auto w, auto depth) {
  return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, al_list(al_list(ss, q, w, depth)));
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_word_sites_wl(auto ref, auto pset, auto wl) {
  if (al_is_null(wl)) {
    return ref;
  } else {
    const auto item = al_head(wl);
    const auto ss = al_nth(int64_t{0}, item);
    const auto q = al_nth(int64_t{1}, item);
    const auto w = al_nth(int64_t{2}, item);
    const auto depth = al_nth(int64_t{3}, item);
    const auto rest = al_tail(wl);
    if (al_is_null(ss) || (depth < int64_t{0})) {
      return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, rest);
    } else {
      const auto bn = al_nth(int64_t{0}, al_head(ss));
      const auto i = al_nth(int64_t{2}, al_head(ss));
      const auto op = xa_be_leaf_rw_op(i);
      const auto tail = al_cons(al_list(al_tail(ss), q, w, depth), rest);
      if (al_equal(op, "l.select")) {
        const auto d = xa_be_leaf_rw_d0(i);
        const auto ci = xa_be_leaf_rw_dinst(ref, d);
        const auto a0 = xa_be_leaf_rw_arg(ci, int64_t{0});
        const auto a1 = xa_be_leaf_rw_arg(ci, int64_t{1});
        const auto a2 = xa_be_leaf_rw_arg(ci, int64_t{2});
        const auto r0 = xa_be_leaf_rw_bool_sel_sib_rw(ref, pset, a1, q, w, int64_t{3});
        const auto r0b = xa_be_leaf_rw_bool_sel_sib_rw(r0, pset, a2, q, w, int64_t{3});
        const auto na1 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a1, q, w);
        const auto na2 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a2, q, w);
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ci),
          xa_air_inst_op(ci),
          al_list(a0, na1, na2),
          xa_air_inst_facts(ci),
          xa_air_inst_src(ci),
          xa_air_inst_attrs(ci)
        );
        const auto r1 = xa_be_leaf_rw_repl_inst(r0b, bn, ci, ni);
        return xa_be_leaf_rw_bool_word_sites_wl(
          r1,
          pset,
          al_cons(al_list(xa_be_leaf_rw_sites(r1, d), d, d, al_fx_sub(depth, int64_t{1})), tail)
        );
      } else {
        const auto d = xa_be_leaf_rw_d0(i);
        const auto ci = xa_be_leaf_rw_dinst(ref, d);
        if (al_is_null(ci)) {
          return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, tail);
        } else {
          const auto a0 = xa_be_leaf_rw_arg(ci, int64_t{0});
          const auto a1 = xa_be_leaf_rw_arg(ci, int64_t{1});
          const auto na0 = xa_be_leaf_rw_bool_op_rw(ref, pset, a0, q, w);
          const auto na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w);
          const auto ni = xa_air_mk_inst(
            xa_air_inst_dsts(ci),
            xa_air_inst_op(ci),
            al_list(na0, na1),
            xa_air_inst_facts(ci),
            xa_air_inst_src(ci),
            xa_air_inst_attrs(ci)
          );
          return xa_be_leaf_rw_bool_word_sites_wl(xa_be_leaf_rw_repl_inst(ref, bn, ci, ni), pset, tail);
        }
      }
    }
  }
}

/// Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_sib_rw(auto ref, auto pset, auto o, auto q, auto w, auto depth) {
  return xa_be_leaf_rw_bool_sel_sib_wl(ref, pset, q, w, al_list(al_cons(o, depth)), AlMap{});
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_sel_sib_wl(auto ref, auto pset, auto q, auto w, auto wl, auto seen) {
  if (al_is_null(wl)) {
    return ref;
  } else {
    const auto o = al_head(al_head(wl));
    const auto depth = al_tail(al_head(wl));
    const auto rest = al_tail(wl);
    const auto sn = [&]() -> AlVal {
      if ((depth > int64_t{0}) &&
        (!(al_truthy(xa_be_leaf_rw_var_p(o, w)))) &&
        al_is_null(xa_be_leaf_rw_bool_word_canon(ref, pset, o))) {
        return xa_be_leaf_rw_vname(o);
      } else {
        return nullptr;
      }
    }();
    const auto si = al_if((al_truthy(sn) && (!(al_has(seen, sn)))), [&]() { return xa_be_leaf_rw_dop(ref, sn, "l.select"); }, [&]() { return nullptr; });
    if (al_is_null(si) || (!(al_equal(xa_be_leaf_rw_dty(si), "i64")))) {
      return xa_be_leaf_rw_bool_sel_sib_wl(ref, pset, q, w, rest, seen);
    } else {
      const auto sbn = al_head(xa_be_leaf_rw_def(ref, sn));
      const auto a0 = xa_be_leaf_rw_arg(si, int64_t{0});
      const auto a1 = xa_be_leaf_rw_arg(si, int64_t{1});
      const auto a2 = xa_be_leaf_rw_arg(si, int64_t{2});
      const auto na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w);
      const auto na2 = xa_be_leaf_rw_bool_op_rw(ref, pset, a2, q, w);
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(si),
        xa_air_inst_op(si),
        al_list(a0, na1, na2),
        xa_air_inst_facts(si),
        xa_air_inst_src(si),
        xa_air_inst_attrs(si)
      );
      const auto r1 = xa_be_leaf_rw_repl_inst(ref, sbn, si, ni);
      const auto d1 = al_fx_sub(depth, int64_t{1});
      return xa_be_leaf_rw_bool_sel_sib_wl(
        r1,
        pset,
        q,
        w,
        al_cons(al_cons(a1, d1), al_cons(al_cons(a2, d1), rest)),
        al_put(seen, sn, true)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_op_rw(auto ref, auto pset, auto o, auto q, auto w) {
  if (al_truthy(xa_be_leaf_rw_var_p(o, w))) {
    return al_list(al_sym("var"), q);
  } else if (al_truthy(xa_be_leaf_rw_imm_p(o, int64_t{7}))) {
    return al_list(al_sym("imm-i"), int64_t{0});
  } else if (al_truthy(xa_be_leaf_rw_imm_p(o, int64_t{15}))) {
    return al_list(al_sym("imm-i"), int64_t{1});
  } else if (al_truthy([&]() -> AlVal {
    const auto c = xa_be_leaf_rw_bool_word_canon(ref, pset, o);
    return al_and(c, [&]() -> AlVal { return al_eq(al_head(c), al_sym("imm-i")); });
  }())) {
    return xa_be_leaf_rw_bool_word_canon(ref, pset, o);
  } else {
    return o;
  }
}

/// Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
[[nodiscard]] AlVal xa_be_leaf_rw_bool_closure_ext(auto ref, auto pset, auto qs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_bool_q_ext(
      ref,
      pset,
      al_head(qs),
      xa_be_leaf_rw_sites(ref, al_head(qs)),
      acc
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_bool_closure_ext(ref, pset, al_tail(qs), r);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_bool_q_ext(auto ref, auto pset, auto q, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_bool_q_ext(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(ins)), "ret")) {
      return xa_be_leaf_rw_bool_q_ext(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_bool_word_ok_p(
        ref,
        pset,
        xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)),
        xa_be_leaf_rw_d0(ins)
      ))) {
      return xa_be_leaf_rw_bool_q_ext(
        ref,
        pset,
        q,
        al_tail(ss),
        al_cons(al_cons(q, xa_be_leaf_rw_d0(ins)), acc)
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Pending `bool` parameters of ref.
[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool(auto ref, auto ps) {
  return xa_be_leaf_rw_pending_bool_acc(ref, ps, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_bool_acc(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_get(al_get(ref, "tags"), al_head(al_head(ps))), "val-bool-pending")) {
    return xa_be_leaf_rw_pending_bool_acc(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_rw_pending_bool_acc(ref, al_tail(ps), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_entry_pass_p(auto ref, auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_entry_pass_p(ref, al_head(ps)))) {
    return xa_be_leaf_rw_all_entry_pass_p(ref, al_tail(ps));
  } else {
    return nullptr;
  }
}

/// (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
/// `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
[[nodiscard]] AlVal xa_be_leaf_rw_r11_bool_joint(auto ref) {
  const auto bpend = xa_be_leaf_rw_pending_bool(ref, al_get(ref, "params"));
  const auto pset = al_if((al_is_pair(bpend) && al_truthy(xa_be_leaf_rw_all_entry_pass_p(ref, bpend))), [&]() { return xa_be_leaf_rw_pass_closure(ref, bpend); }, [&]() { return nullptr; });
  const auto ws = al_if(al_truthy(pset), [&]() { return xa_be_leaf_rw_bool_closure_ext(ref, pset, pset, nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_bool_words_rw(ref, pset, ws), pset, "i64");
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(al_put(r1, "tags", xa_be_leaf_rw_tag_all(al_get(r1, "tags"), bpend, "raw-bool")), "vb", xa_be_leaf_rw_set_add(al_get(r1, "vb"), pset)),
          al_list(al_sym("r11"), bpend, "raw-bool")
        )
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_set_add(auto m, auto xs) {
  if (al_is_null(xs)) {
    if (al_is_null(m)) {
      return AlMap{};
    } else {
      return m;
    }
  } else {
    return xa_be_leaf_rw_set_add(
      al_put(al_if(al_is_null(m), [&]() { return AlMap{}; }, [&]() { return m; }), al_head(xs), true),
      al_tail(xs)
    );
  }
}

/// f64-typed operand check: an `f64` SSA value of ref.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_var_p(auto ref, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  return al_and(
    n,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto d = xa_be_leaf_rw_def(ref, n);
        if (al_is_null(d)) {
          return nullptr;
        } else if (al_eq(al_tail(d), al_sym("param"))) {
          return al_equal(al_str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(d))), n))), "f64");
        } else {
          return al_equal(xa_be_leaf_rw_dty(al_tail(d)), "f64");
        }
      }();
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_find_param(auto ps, auto n) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ps)), n)) {
    return al_head(ps);
  } else {
    return xa_be_leaf_rw_find_param(al_tail(ps), n);
  }
}

/// Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
/// `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
/// `b = call.rt rt_f64_box r`.
[[nodiscard]] AlVal xa_be_leaf_rw_boxes(auto ref) {
  return xa_be_leaf_rw_boxes_ns(ref, al_get(ref, "order"), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_boxes_ns(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_boxes_is(
        ref,
        al_head(ns),
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_is(auto ref, auto bn, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    if (al_equal(xa_be_leaf_rw_rt_sym(i), "rt_f64_box") &&
      (xa_list_len(xa_air_inst_args(i)) == int64_t{2}) &&
      al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(i, int64_t{1})))) {
      return xa_be_leaf_rw_boxes_is(
        ref,
        bn,
        al_tail(is),
        al_cons(al_list(xa_be_leaf_rw_d0(i), xa_be_leaf_rw_arg(i, int64_t{1}), al_list(i), bn), acc)
      );
    } else if (al_equal(op, "l.alloc") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{0}), int64_t{16})) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{4312}))) {
      const auto m = xa_be_leaf_rw_box_tail(ref, xa_be_leaf_rw_d0(i), al_tail(is), nullptr);
      return xa_be_leaf_rw_boxes_is(
        ref,
        bn,
        al_tail(is),
        [&]() -> AlVal {
          if (al_truthy(m)) {
            return al_cons(al_list(
              al_nth(int64_t{0}, m),
              al_nth(int64_t{1}, m),
              al_cons(i, al_nth(int64_t{2}, m)),
              bn
            ), acc);
          } else {
            return acc;
          }
        }()
      );
    } else {
      return xa_be_leaf_rw_boxes_is(ref, bn, al_tail(is), acc);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_box_tail(auto ref, auto p, auto is, auto st) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_is_null(st) &&
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.store") &&
    (xa_list_len(xa_air_inst_args(al_head(is))) == int64_t{4}) &&
    al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), "f64")) &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(is), int64_t{1}), p)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{2}), int64_t{8})) &&
    al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(al_head(is), int64_t{3})))) {
    return xa_be_leaf_rw_box_tail(ref, p, al_tail(is), al_head(is));
  } else if (al_truthy(st) &&
    al_equal(xa_be_leaf_rw_op(al_head(is)), "l.tag") &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), p)) &&
    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{1}), int64_t{5})) &&
    (xa_be_leaf_rw_nuses(ref, p) == int64_t{2})) {
    return al_list(
      xa_be_leaf_rw_d0(al_head(is)),
      xa_be_leaf_rw_arg(st, int64_t{3}),
      al_list(st, al_head(is))
    );
  } else {
    return xa_be_leaf_rw_box_tail(ref, p, al_tail(is), st);
  }
}

/// Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
/// then promoted `f64` selects and block parameters to a fixpoint.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit(auto ref, auto fpend, auto boxes) {
  return xa_be_leaf_rw_f64_promote(
    ref,
    xa_be_leaf_rw_f64_admit_boxes(boxes, xa_be_leaf_rw_f64_admit_ps(fpend, AlMap{}))
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_rw_f64_admit_ps(
      al_tail(ps),
      al_put(m, al_head(ps), al_list(al_sym("var"), al_head(ps)))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_admit_boxes(auto bs, auto m) {
  if (al_is_null(bs)) {
    return m;
  } else {
    return xa_be_leaf_rw_f64_admit_boxes(
      al_tail(bs),
      al_put(m, al_nth(int64_t{0}, al_head(bs)), al_nth(int64_t{1}, al_head(bs)))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote(auto ref, auto adm) {
  const auto adm1 = xa_be_leaf_rw_f64_promote_ns(ref, al_get(ref, "order"), adm);
  if (al_len(adm1) == al_len(adm)) {
    return adm;
  } else {
    return xa_be_leaf_rw_f64_promote(ref, adm1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ns(auto ref, auto ns, auto adm) {
  if (al_is_null(ns)) {
    return adm;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto adm1 = xa_be_leaf_rw_f64_promote_is(xa_be_leaf_rb_insts(b), adm);
    const auto a2 = [&]() -> AlVal {
      if (al_equal(al_head(ns), al_head(al_get(ref, "order")))) {
        return adm1;
      } else {
        return xa_be_leaf_rw_f64_promote_ps(
          xa_be_leaf_rb_params(b),
          int64_t{0},
          xa_be_leaf_rw_refs_to(ref, al_head(ns)),
          adm1
        );
      }
    }();
    return xa_be_leaf_rw_f64_promote_ns(ref, al_tail(ns), a2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_is(auto is, auto adm) {
  if (al_is_null(is)) {
    return adm;
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.select") &&
    al_equal(xa_be_leaf_rw_dty(al_head(is)), "val") &&
    (!(al_has(adm, xa_be_leaf_rw_d0(al_head(is))))) &&
    al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{1}))) &&
    al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{1}))) &&
    al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{2}))) &&
    al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{2})))) {
    return xa_be_leaf_rw_f64_promote_is(
      al_tail(is),
      al_put(adm, xa_be_leaf_rw_d0(al_head(is)), al_list(al_sym("var"), xa_be_leaf_rw_d0(al_head(is))))
    );
  } else {
    return xa_be_leaf_rw_f64_promote_is(al_tail(is), adm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_promote_ps(auto ps, auto j, auto rs, auto adm) {
  if (al_is_null(ps)) {
    return adm;
  } else if (al_is_pair(rs) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val") &&
    (!(al_has(adm, al_head(al_head(ps))))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, al_map_keys(adm)))) {
    return xa_be_leaf_rw_f64_promote_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_put(adm, al_head(al_head(ps)), al_list(al_sym("var"), al_head(al_head(ps))))
    );
  } else {
    return xa_be_leaf_rw_f64_promote_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, adm);
  }
}

/// Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
/// `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues(auto ref, auto adm, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_rw_f64_trues(
      ref,
      adm,
      al_tail(ns),
      xa_be_leaf_rw_f64_trues_is(
        ref,
        adm,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_trues_is(auto ref, auto adm, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    return xa_be_leaf_rw_f64_trues_is(
      ref,
      adm,
      al_tail(is),
      al_if(al_truthy(xa_be_leaf_rw_f64_true_p(ref, adm, al_head(is))), [&]() { return al_cons(xa_be_leaf_rw_d0(al_head(is)), acc); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_true_p(auto ref, auto adm, auto i) {
  return al_and(
    al_equal(xa_be_leaf_rw_op(i), "l.eq"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto t1 = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})), "l.and");
        return al_and(
          t1,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{5})) &&
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, int64_t{1}), int64_t{7}))) {
                const auto w = xa_be_leaf_rw_dop(
                  ref,
                  xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, int64_t{0})),
                  "l.val.bits"
                );
                return al_and(
                  w,
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(w, int64_t{0}));
                  }
                );
              } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{216})) &&
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, int64_t{1}), int64_t{248}))) {
                const auto h = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, int64_t{0})), "l.load");
                return al_and(h, [&]() -> AlVal { return xa_be_leaf_rw_hdr_load_p(ref, adm, h); });
              } else {
                return nullptr;
              }
            }();
          }
        );
      }();
    }
  );
}

/// Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_base_p(auto ref, auto adm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_is_null(n)) {
    return nullptr;
  } else if (al_has(adm, n)) {
    return true;
  } else {
    const auto r = xa_be_leaf_rw_dop(ref, n, "h.refine");
    return al_and(
      r,
      [&]() -> AlVal {
        return al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(r, int64_t{0})));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_hdr_load_p(auto ref, auto adm, auto h) {
  return al_and(
    xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, int64_t{0}), "i64"),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, int64_t{2}), int64_t{-5}),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(h)) == int64_t{3}),
            [&]() -> AlVal {
              return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, int64_t{1}));
            }
          );
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_pay_load_p(auto ref, auto adm, auto h) {
  return al_and(
    al_equal(xa_be_leaf_rw_op(h), "l.load"),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, int64_t{0}), "f64"),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, int64_t{2}), int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(xa_air_inst_args(h)) == int64_t{3}),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, int64_t{1}));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
/// parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues(auto ref, auto trues, auto fuel) {
  const auto r1 = xa_be_leaf_rw_prune(xa_be_leaf_rw_fold_trues_ns(ref, al_get(ref, "order"), trues));
  const auto trues1 = xa_be_leaf_rw_true_params(r1, al_tail(al_get(r1, "order")), trues);
  if ((fuel <= int64_t{0}) || (xa_list_len(trues1) == xa_list_len(trues))) {
    return r1;
  } else {
    return xa_be_leaf_rw_fold_trues(r1, trues1, al_fx_sub(fuel, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_fold_trues_ns(auto ref, auto ns, auto trues) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "br"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_fold_trues_ns(
      [&]() -> AlVal {
        if (al_truthy(c) && al_truthy(al_member(c, trues))) {
          return xa_be_leaf_rw_log(
            xa_be_leaf_rw_set_term(
              ref,
              al_head(ns),
              xa_air_mk_term("jump", al_list(al_nth(int64_t{1}, ta)), nullptr, nullptr)
            ),
            al_list(al_sym("r11f"), al_head(ns))
          );
        } else {
          return ref;
        }
      }(),
      al_tail(ns),
      trues
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_params(auto ref, auto ns, auto trues) {
  if (al_is_null(ns)) {
    return trues;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto rs = xa_be_leaf_rw_refs_to(ref, al_head(ns));
    return xa_be_leaf_rw_true_params(
      ref,
      al_tail(ns),
      xa_be_leaf_rw_true_ps(xa_be_leaf_rb_params(b), int64_t{0}, rs, trues)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_ps(auto ps, auto j, auto rs, auto trues) {
  if (al_is_null(ps)) {
    return trues;
  } else if (al_is_pair(rs) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ps))), "b1") &&
    (!(al_truthy(al_member(al_head(al_head(ps)), trues)))) &&
    al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, trues))) {
    return xa_be_leaf_rw_true_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_cons(al_head(al_head(ps)), trues)
    );
  } else {
    return xa_be_leaf_rw_true_ps(al_tail(ps), al_fx_add(j, int64_t{1}), rs, trues);
  }
}

/// Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
/// value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
/// `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_sites(auto ref, auto adm, auto trues, auto a, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, a, al_map_keys(adm)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      al_equal(al_str(xa_air_term_op(i)), "ret") &&
      al_equal(al_get(ref, "cret"), "f64")) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_equal(op, "l.select") &&
      al_has(adm, xa_be_leaf_rw_d0(i)) &&
      (!(al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), a))))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), acc);
    } else if (al_equal(op, "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_tagword_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "h.refine") &&
      al_truthy(xa_be_leaf_rw_refine_ok_p(ref, adm, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "l.load") &&
      al_truthy(xa_be_leaf_rw_hdr_load_p(ref, adm, i)) &&
      al_truthy(xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else if (al_equal(op, "l.load") && al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, i))) {
      return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, al_tail(ss), al_cons(i, acc));
    } else {
      return al_sym("fail");
    }
  }
}

/// A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
[[nodiscard]] AlVal xa_be_leaf_rw_tagword_ok_p(auto ref, auto trues, auto w) {
  return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, w), w, int64_t{7});
}

/// A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
[[nodiscard]] AlVal xa_be_leaf_rw_hdr_uses_ok_p(auto ref, auto trues, auto h) {
  return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, h), h, int64_t{248});
}

[[nodiscard]] AlVal xa_be_leaf_rw_chain_ok_p(auto ref, auto trues, auto ss, auto w, auto mask) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_be_leaf_rw_op(i), "l.and"),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), w),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), mask),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_true_uses_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_chain_ok_p(ref, trues, al_tail(ss), w, mask);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_uses_ok_p(auto ref, auto trues, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_truthy(al_member(xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss))), trues)) &&
    al_truthy(xa_be_leaf_rw_true_edge_uses_ok_p(
      ref,
      trues,
      xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss)))
    ))) {
    return xa_be_leaf_rw_true_uses_ok_p(ref, trues, al_tail(ss));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_uses_ok_p(auto ref, auto trues, auto c) {
  return xa_be_leaf_rw_true_edge_sites_p(ref, trues, xa_be_leaf_rw_sites(ref, c), c);
}

[[nodiscard]] AlVal xa_be_leaf_rw_true_edge_sites_p(auto ref, auto trues, auto ss, auto c) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, al_head(ss), c, trues))) {
    return xa_be_leaf_rw_true_edge_sites_p(ref, trues, al_tail(ss), c);
  } else {
    return nullptr;
  }
}

/// An `h.refine` alias read only by header and payload loads.
[[nodiscard]] AlVal xa_be_leaf_rw_refine_ok_p(auto ref, auto adm, auto trues, auto r) {
  return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, xa_be_leaf_rw_sites(ref, r));
}

[[nodiscard]] AlVal xa_be_leaf_rw_refine_sites_p(auto ref, auto adm, auto trues, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_leaf_rw_hdr_load_p(ref, adm, i),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_leaf_rw_op(i), "l.load"),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i));
                }
              );
            }
          ),
          [&]() -> AlVal {
            return xa_be_leaf_rw_pay_load_p(ref, adm, i);
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, al_tail(ss));
  } else {
    return nullptr;
  }
}

/// Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_classify(auto ref, auto adm, auto trues, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_f64_sites(
      ref,
      adm,
      trues,
      al_head(ks),
      xa_be_leaf_rw_sites(ref, al_head(ks)),
      acc
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_f64_classify(ref, adm, trues, al_tail(ks), r);
    }
  }
}

/// Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_payload(auto ref, auto adm, auto o) {
  const auto n = xa_be_leaf_rw_vname(o);
  if (al_has(adm, n)) {
    return al_get(adm, n);
  } else {
    return al_get(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(xa_be_leaf_rw_dop(ref, n, "h.refine"), int64_t{0})));
  }
}

/// Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
/// incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
/// payload, and admitted selects / parameters retyped to `f64`.
[[nodiscard]] AlVal xa_be_leaf_rw_f64_apply(auto ref, auto adm, auto trues, auto boxes, [[maybe_unused]] auto rule) {
  const auto r1 = xa_be_leaf_rw_f64_payloads(ref, adm, al_get(ref, "order"));
  const auto r2 = xa_be_leaf_rw_prune_true_params(r1, trues, al_tail(al_get(r1, "order")));
  const auto r3 = xa_be_leaf_rw_f64_del_chains(r2, adm);
  const auto r4 = xa_be_leaf_rw_f64_del_boxes(r3, boxes);
  const auto r5 = xa_be_leaf_rw_f64_retype(r4, al_map_keys(adm));
  return r5;
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads(auto ref, auto adm, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    return xa_be_leaf_rw_f64_payloads(
      xa_be_leaf_rw_f64_payloads_is(
        ref,
        adm,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))
      ),
      adm,
      al_tail(ns)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_payloads_is(auto ref, auto adm, auto is) {
  if (al_is_null(is)) {
    return ref;
  } else if (al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, al_head(is)))) {
    const auto f = xa_be_leaf_rw_d0(al_head(is));
    const auto pl = xa_be_leaf_rw_f64_payload(ref, adm, xa_be_leaf_rw_arg(al_head(is), int64_t{1}));
    return xa_be_leaf_rw_f64_payloads_is(
      xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, f, pl), f, al_sym("r11f")),
      adm,
      al_tail(is)
    );
  } else {
    return xa_be_leaf_rw_f64_payloads_is(ref, adm, al_tail(is));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_prune_true_params(auto ref, auto trues, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    return xa_be_leaf_rw_prune_true_params(
      xa_be_leaf_rw_prune_tps(ref, al_head(ns), trues, int64_t{0}),
      trues,
      al_tail(ns)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_prune_tps(auto ref, auto bn, auto trues, auto j) {
  const auto ps = xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, bn));
  if (j >= xa_list_len(ps)) {
    return ref;
  } else if (al_truthy(al_member(al_head(al_nth(j, ps)), trues)) &&
    (xa_be_leaf_rw_nuses(ref, al_head(al_nth(j, ps))) == int64_t{0})) {
    const auto r = xa_be_leaf_rw_r10p(ref, bn, j);
    if (al_eq(r, al_sym("fail"))) {
      return ref;
    } else {
      return xa_be_leaf_rw_prune_tps(r, bn, trues, j);
    }
  } else {
    return xa_be_leaf_rw_prune_tps(ref, bn, trues, al_fx_add(j, int64_t{1}));
  }
}

/// Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_chains(auto ref, auto adm) {
  const auto r = xa_be_leaf_rw_f64_del_pass(ref, adm, xa_be_leaf_rw_all_dsts(ref), nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_leaf_rw_f64_del_chains(al_head(r), adm);
  } else {
    return al_head(r);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_pass(auto ref, auto adm, auto ns, auto chg) {
  if (al_is_null(ns)) {
    return al_cons(ref, chg);
  } else {
    const auto i = xa_be_leaf_rw_dinst(ref, al_head(ns));
    if (al_truthy(i) &&
      (xa_be_leaf_rw_nuses(ref, al_head(ns)) == int64_t{0}) &&
      al_truthy(xa_be_leaf_rw_f64_chain_inst_p(ref, adm, i))) {
      return xa_be_leaf_rw_f64_del_pass(
        xa_be_leaf_rw_del_def(ref, al_head(ns), al_sym("r11f")),
        adm,
        al_tail(ns),
        true
      );
    } else {
      return xa_be_leaf_rw_f64_del_pass(ref, adm, al_tail(ns), chg);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_chain_inst_p(auto ref, auto adm, auto i) {
  const auto op = xa_be_leaf_rw_op(i);
  return al_or(
    al_and(
      al_equal(op, "l.load"),
      [&]() -> AlVal {
        return xa_be_leaf_rw_hdr_load_p(ref, adm, i);
      }
    ),
    [&]() -> AlVal {
      return al_or(
        (al_equal(op, "h.refine") &&
          al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})))),
        [&]() -> AlVal {
          return al_or(
            (al_equal(op, "l.val.bits") &&
              al_has(adm, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})))),
            [&]() -> AlVal {
              return al_and(
                (al_equal(op, "l.and") || al_equal(op, "l.eq")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_pure_p(i),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto s = xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})));
                        return al_and(s, [&]() -> AlVal { return xa_be_leaf_rw_f64_chain_inst_p(ref, adm, s); });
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

[[nodiscard]] AlVal xa_be_leaf_rw_f64_del_boxes(auto ref, auto bs) {
  if (al_is_null(bs)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_box_named(xa_be_leaf_rw_boxes(ref), al_nth(int64_t{0}, al_head(bs)));
    const auto r1 = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_subst(ref, al_nth(int64_t{0}, b), al_nth(int64_t{1}, b)); }, [&]() { return ref; });
    const auto r2 = [&]() -> AlVal {
      if (al_truthy(b)) {
        return xa_be_leaf_rw_del_insts(
          r1,
          al_nth(int64_t{3}, b),
          xa_be_leaf_rw_box_insts(r1, al_nth(int64_t{3}, b), al_nth(int64_t{2}, b))
        );
      } else {
        return r1;
      }
    }();
    return xa_be_leaf_rw_f64_del_boxes(
      xa_be_leaf_rw_log(r2, al_list(al_sym("r5f"), al_nth(int64_t{0}, al_head(bs)))),
      al_tail(bs)
    );
  }
}

/// Box record named bn among bs, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_box_named(auto bs, auto bn) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(bs)), bn)) {
    return al_head(bs);
  } else {
    return xa_be_leaf_rw_box_named(al_tail(bs), bn);
  }
}

/// Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
[[nodiscard]] AlVal xa_be_leaf_rw_box_insts([[maybe_unused]] auto ref, [[maybe_unused]] auto bn, auto is) {
  return is;
}

[[nodiscard]] AlVal xa_be_leaf_rw_del_insts(auto ref, auto bn, auto is) {
  if (al_is_null(is)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    return xa_be_leaf_rw_del_insts(
      xa_be_leaf_rw_log(
        xa_be_leaf_rw_put_blk(
          ref,
          xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), al_head(is), nullptr),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
          )
        ),
        al_list(al_sym("r5f"), bn, xa_be_leaf_rw_d0(al_head(is)), xa_be_leaf_rw_op(al_head(is)))
      ),
      bn,
      al_tail(is)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_retype(auto ref, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto d = xa_be_leaf_rw_def(ref, al_head(ks));
    return xa_be_leaf_rw_f64_retype(
      [&]() -> AlVal {
        if (al_is_null(d)) {
          return ref;
        } else if (al_eq(al_tail(d), al_sym("param"))) {
          return xa_be_leaf_rw_retype_param(ref, al_head(ks), "f64");
        } else if (al_equal(xa_be_leaf_rw_op(al_tail(d)), "l.select")) {
          return xa_be_leaf_rw_retype_dst(ref, al_head(ks), "f64", nullptr);
        } else {
          return ref;
        }
      }(),
      al_tail(ks)
    );
  }
}

/// Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
/// with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
/// under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
/// the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
/// its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
/// `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
[[nodiscard]] AlVal xa_be_leaf_rw_f64_tx(auto ref, auto fpend, auto rule) {
  const auto boxes = xa_be_leaf_rw_boxes(ref);
  const auto adm = xa_be_leaf_rw_f64_admit(ref, fpend, boxes);
  const auto trues = xa_be_leaf_rw_f64_trues(ref, adm, al_get(ref, "order"), nullptr);
  if (al_is_null(fpend) && al_is_null(boxes)) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_fold_trues(ref, trues, int64_t{16});
    const auto adm1 = xa_be_leaf_rw_f64_admit(r1, fpend, xa_be_leaf_rw_boxes(r1));
    const auto trues1 = xa_be_leaf_rw_true_params(r1, al_tail(al_get(r1, "order")), trues);
    const auto cl = xa_be_leaf_rw_f64_classify(r1, adm1, trues1, al_map_keys(adm1), nullptr);
    if (al_eq(cl, al_sym("fail")) ||
      (al_len(adm1) < al_len(adm)) ||
      (!(al_truthy(xa_be_leaf_rw_adm_sub_p(adm, adm1, al_map_keys(adm)))))) {
      return al_sym("fail");
    } else {
      const auto r2 = xa_be_leaf_rw_f64_apply(r1, adm1, trues1, xa_be_leaf_rw_boxes(r1), rule);
      if ((!(al_truthy(xa_be_leaf_rw_closure_empty_p(r2, xa_be_leaf_rw_f64_live(r2, al_map_keys(adm1)))))) ||
        (!(al_truthy(xa_be_leaf_rw_boxes_gone_p(r2, boxes))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_dirty(
          xa_be_leaf_rw_log(
            al_put(r2, "tags", xa_be_leaf_rw_tag_all(al_get(r2, "tags"), fpend, "raw-f64")),
            al_list(rule, fpend)
          )
        );
      }
    }
  }
}

/// True when every key of ks (admitted in adm) is admitted in adm1.
[[nodiscard]] AlVal xa_be_leaf_rw_adm_sub_p(auto adm, auto adm1, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(adm1, al_head(ks))) {
    return xa_be_leaf_rw_adm_sub_p(adm, adm1, al_tail(ks));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_live(auto ref, auto ks) {
  return xa_be_leaf_rw_f64_live_acc(ref, ks, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_f64_live_acc(auto ref, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_rw_def(ref, al_head(ks)))) {
    return xa_be_leaf_rw_f64_live_acc(ref, al_tail(ks), al_cons(al_head(ks), acc));
  } else {
    return xa_be_leaf_rw_f64_live_acc(ref, al_tail(ks), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_boxes_gone_p(auto ref, auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (xa_be_leaf_rw_nuses(ref, al_nth(int64_t{0}, al_head(bs))) > int64_t{0}) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_boxes_gone_p(ref, al_tail(bs));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_tag_all(auto m, auto ps, auto tg) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_rw_tag_all(al_put(m, al_head(ps), tg), al_tail(ps), tg);
  }
}

/// (R11, joint `raw-f64` batch) over every pending `f64` parameter.
[[nodiscard]] AlVal xa_be_leaf_rw_r11_f64(auto ref) {
  const auto fpend = xa_be_leaf_rw_pending_f64(ref, al_get(ref, "params"));
  if (al_is_null(fpend)) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_f64_tx(ref, fpend, al_sym("r11"));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64(auto ref, auto ps) {
  return xa_be_leaf_rw_pending_f64_acc(ref, ps, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_pending_f64_acc(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_get(al_get(ref, "tags"), al_head(al_head(ps))), "f64-pending")) {
    return xa_be_leaf_rw_pending_f64_acc(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_rw_pending_f64_acc(ref, al_tail(ps), acc);
  }
}

/// (R5f) Box-only transaction (no pending `f64` parameter).
[[nodiscard]] AlVal xa_be_leaf_rw_r5f(auto ref) {
  if (al_is_pair(xa_be_leaf_rw_pending_f64(ref, al_get(ref, "params")))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_f64_tx(ref, nullptr, al_sym("r5f"));
  }
}

/// Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
/// initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
/// in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
/// Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_info(auto ref, auto abn, auto p) {
  const auto ai = xa_be_leaf_rw_dop(ref, p, "l.alloc");
  const auto a0 = al_if(al_truthy(ai), [&]() { return xa_be_leaf_rw_arg(ai, int64_t{0}); }, [&]() { return nullptr; });
  const auto a1 = al_if(al_truthy(ai), [&]() { return xa_be_leaf_rw_arg(ai, int64_t{1}); }, [&]() { return nullptr; });
  const auto sz = al_if((al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-i"))), [&]() { return al_nth(int64_t{1}, a0); }, [&]() { return int64_t{-1}; });
  const auto hdr = al_if((al_is_pair(a1) && al_eq(al_head(a1), al_sym("imm-i"))), [&]() { return al_nth(int64_t{1}, a1); }, [&]() { return nullptr; });
  if (!(al_truthy(ai) &&
    al_truthy(hdr) &&
    ((hdr == int64_t{6152}) || ((hdr & int64_t{248}) == int64_t{104})) &&
    (sz >= int64_t{16}) &&
    (sz <= int64_t{64}) &&
    ((sz & int64_t{7}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto is = xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, abn));
    const auto tail = xa_be_leaf_rw_r5s_after(is, p);
    const auto sc = al_if(al_truthy(tail), [&]() { return xa_be_leaf_rw_r5s_scan(tail, p, sz, AlMap{}, nullptr); }, [&]() { return nullptr; });
    const auto nu = xa_be_leaf_rw_nuses(ref, p);
    if (al_truthy(sc) &&
      al_truthy(al_nth(int64_t{0}, sc)) &&
      (nu == al_fx_add(xa_list_len(al_nth(int64_t{3}, sc)), int64_t{1}))) {
      return al_list(
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        hdr,
        al_nth(int64_t{2}, sc),
        al_nth(int64_t{3}, sc),
        al_nth(int64_t{4}, sc),
        ai
      );
    } else if (al_truthy(sc) &&
      al_is_null(al_nth(int64_t{0}, sc)) &&
      (nu == xa_list_len(al_nth(int64_t{3}, sc)))) {
      return al_list(
        nullptr,
        int64_t{0},
        hdr,
        al_nth(int64_t{2}, sc),
        al_nth(int64_t{3}, sc),
        nullptr,
        ai
      );
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_after(auto is, auto p) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_d0(al_head(is)), p)) {
    return al_tail(is);
  } else {
    return xa_be_leaf_rw_r5s_after(al_tail(is), p);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_scan(auto is, auto p, auto sz, auto fmap, auto sts) {
  if (al_is_null(is)) {
    return al_list(nullptr, int64_t{0}, fmap, al_reverse(sts), nullptr);
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    if (al_equal(op, "l.store") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{1}), p))) {
      const auto ta = xa_be_leaf_rw_arg(i, int64_t{0});
      const auto ty = al_if((al_is_pair(ta) && al_eq(al_head(ta), al_sym("imm-type"))), [&]() { return al_str(al_nth(int64_t{1}, ta)); }, [&]() { return ""; });
      const auto oa = xa_be_leaf_rw_arg(i, int64_t{2});
      const auto off = al_if((al_is_pair(oa) && al_eq(al_head(oa), al_sym("imm-i"))), [&]() { return al_nth(int64_t{1}, oa); }, [&]() { return int64_t{-1}; });
      const auto vop = xa_be_leaf_rw_arg(i, int64_t{3});
      if (al_truthy(al_member(ty, sexp("i64", "val", "f64"))) &&
        (off >= int64_t{8}) &&
        (off < sz) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        (!(al_has(fmap, off)))) {
        return xa_be_leaf_rw_r5s_scan(
          al_tail(is),
          p,
          sz,
          al_put(fmap, off, al_cons(ty, vop)),
          al_cons(i, sts)
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.tag") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), p))) {
      const auto tb = xa_be_leaf_rw_arg(i, int64_t{1});
      const auto tbits = al_if((al_is_pair(tb) && al_eq(al_head(tb), al_sym("imm-i"))), [&]() { return al_nth(int64_t{1}, tb); }, [&]() { return int64_t{-1}; });
      if ((tbits == int64_t{1}) || (tbits == int64_t{5})) {
        return al_list(xa_be_leaf_rw_d0(i), tbits, fmap, al_reverse(sts), i);
      } else {
        return nullptr;
      }
    } else {
      return xa_be_leaf_rw_r5s_scan(al_tail(is), p, sz, fmap, sts);
    }
  }
}

/// True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
/// `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
/// and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_immut_p(auto ref, auto b, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    return al_and(
      al_or(
        al_and(
          al_equal(op, "l.load"),
          [&]() -> AlVal {
            return xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{1}), b);
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_equal(op, "l.val.bits"),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), b),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5s_w_ok_p(
                    xa_be_leaf_rw_d0(i),
                    xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                  );
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5s_immut_p(ref, b, al_tail(ss));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_w_ok_p(auto w, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto as = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_air_inst_args(i); }, [&]() { return nullptr; });
    const auto a0 = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
    const auto a1 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
    return al_and(
      al_or(
        al_and(
          al_equal(op, "l.and"),
          [&]() -> AlVal {
            return al_or(
              al_and(
                xa_be_leaf_rw_var_p(a0, w),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_imm_p(a1, int64_t{7});
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_var_p(a1, w),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_imm_p(a0, int64_t{7});
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            (al_equal(op, "l.eq") || al_equal(op, "l.ne")),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  xa_be_leaf_rw_var_p(a0, w),
                  [&]() -> AlVal {
                    return (al_is_pair(a1) && al_eq(al_head(a1), al_sym("imm-i")));
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_rw_var_p(a1, w),
                    [&]() -> AlVal {
                      return (al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-i")));
                    }
                  );
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5s_w_ok_p(w, al_tail(ss));
      }
    );
  }
}

/// Symbol name of `(h.const (imm-sym S))` defining `v`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_sym_const(auto ref, auto o) {
  const auto vn = xa_be_leaf_rw_vname(o);
  const auto wi = al_if(al_truthy(vn), [&]() { return xa_be_leaf_rw_dop(ref, vn, "l.val.bits"); }, [&]() { return nullptr; });
  const auto sv = al_if(al_truthy(wi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, int64_t{0})); }, [&]() { return vn; });
  const auto ci = al_if(al_truthy(sv), [&]() { return xa_be_leaf_rw_dop(ref, sv, "h.const"); }, [&]() { return nullptr; });
  const auto a0 = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_arg(ci, int64_t{0}); }, [&]() { return nullptr; });
  if (al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-sym"))) {
    return al_str(al_nth(int64_t{1}, a0));
  } else {
    return nullptr;
  }
}

/// Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fold_symeq(auto ref, auto v) {
  return xa_be_leaf_rw_r5s_fsy_w(ref, xa_be_leaf_rw_sites(ref, v));
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fsy_w(auto ref, auto ss) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(i), "l.val.bits")) {
      return xa_be_leaf_rw_r5s_fsy_w(
        xa_be_leaf_rw_r5s_fsy_c(ref, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))),
        al_tail(ss)
      );
    } else {
      return xa_be_leaf_rw_r5s_fsy_w(ref, al_tail(ss));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fsy_c(auto ref, auto ss) {
  if (al_is_null(ss)) {
    return ref;
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
      const auto s0 = xa_be_leaf_rw_sym_const(ref, xa_be_leaf_rw_arg(i, int64_t{0}));
      const auto s1 = xa_be_leaf_rw_sym_const(ref, xa_be_leaf_rw_arg(i, int64_t{1}));
      if (al_truthy(s0) && al_truthy(s1)) {
        const auto eqp = al_equal(s0, s1);
        const auto kv = [&]() -> AlVal {
          if (al_equal(op, "l.eq")) {
            if (al_truthy(eqp)) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          } else if (al_truthy(eqp)) {
            return int64_t{0};
          } else {
            return int64_t{1};
          }
        }();
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(i),
          "l.eq",
          al_list(al_list(al_sym("imm-i"), kv), al_list(al_sym("imm-i"), int64_t{1})),
          xa_air_inst_facts(i),
          xa_air_inst_src(i),
          xa_air_inst_attrs(i)
        );
        return xa_be_leaf_rw_r5s_fsy_c(
          xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, s), i, ni),
          al_tail(ss)
        );
      } else {
        return xa_be_leaf_rw_r5s_fsy_c(ref, al_tail(ss));
      }
    } else {
      return xa_be_leaf_rw_r5s_fsy_c(ref, al_tail(ss));
    }
  }
}

/// Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`).
[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fwd_sites(auto ref, auto idom, auto abi, auto b, auto tbits, auto hdr, auto fmap, auto ss, auto chg) {
  if (al_is_null(ss)) {
    return al_cons(ref, chg);
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto bi = xa_be_leaf_iv_bidx(al_get(ref, "an"), bn);
    const auto dom_p = al_and(bi, [&]() -> AlVal { return xa_be_leaf_iv_dom_p(idom, abi, bi); });
    if (al_truthy(dom_p) &&
      al_equal(op, "l.load") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{1}), b))) {
      const auto ta = xa_be_leaf_rw_arg(i, int64_t{0});
      const auto ty = al_if((al_is_pair(ta) && al_eq(al_head(ta), al_sym("imm-type"))), [&]() { return al_str(al_nth(int64_t{1}, ta)); }, [&]() { return ""; });
      const auto oa = xa_be_leaf_rw_arg(i, int64_t{2});
      const auto off = al_if((al_is_pair(oa) && al_eq(al_head(oa), al_sym("imm-i"))), [&]() { return al_fx_add(al_nth(int64_t{1}, oa), tbits); }, [&]() { return int64_t{-1}; });
      const auto dn = xa_be_leaf_rw_d0(i);
      const auto rep = [&]() -> AlVal {
        if ((off == int64_t{0}) && al_equal(ty, "i64")) {
          return al_list(al_sym("imm-i"), hdr);
        } else if (al_has(fmap, off) && al_equal(al_head(al_get(fmap, off)), ty)) {
          return al_tail(al_get(fmap, off));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(rep)) {
        return xa_be_leaf_rw_r5s_fwd_sites(ref, idom, abi, b, tbits, hdr, fmap, al_tail(ss), chg);
      } else {
        const auto r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, dn, rep), dn, al_sym("r5s"));
        const auto rv = xa_be_leaf_rw_vname(rep);
        const auto r2 = al_if((al_truthy(rv) && al_equal(ty, "val")), [&]() { return xa_be_leaf_rw_r5s_fold_symeq(r1, rv); }, [&]() { return r1; });
        return xa_be_leaf_rw_r5s_fwd_sites(r2, idom, abi, b, tbits, hdr, fmap, al_tail(ss), true);
      }
    } else if (al_truthy(dom_p) &&
      al_equal(op, "l.val.bits") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), b))) {
      const auto res = xa_be_leaf_rw_r5s_fold_tag(ref, xa_be_leaf_rw_d0(i), tbits);
      return xa_be_leaf_rw_r5s_fwd_sites(
        al_head(res),
        idom,
        abi,
        b,
        tbits,
        hdr,
        fmap,
        al_tail(ss),
        al_or(chg, [&]() -> AlVal { return al_tail(res); })
      );
    } else {
      return xa_be_leaf_rw_r5s_fwd_sites(ref, idom, abi, b, tbits, hdr, fmap, al_tail(ss), chg);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_fold_tag(auto ref, auto w, auto tbits) {
  return xa_be_leaf_rw_r5s_ft_a(ref, xa_be_leaf_rw_sites(ref, w), tbits, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_ft_a(auto ref, auto ss, auto tbits, auto chg) {
  if (al_is_null(ss)) {
    return al_cons(ref, chg);
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    if (al_equal(op, "l.and") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7}))) {
      const auto r1 = xa_be_leaf_rw_r5s_ft_eq(ref, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)), tbits, chg);
      return xa_be_leaf_rw_r5s_ft_a(al_head(r1), al_tail(ss), tbits, al_tail(r1));
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_is_pair(xa_be_leaf_rw_arg(i, int64_t{1})) &&
      al_eq(al_head(xa_be_leaf_rw_arg(i, int64_t{1})), al_sym("imm-i")) &&
      (!(al_mod(al_nth(int64_t{1}, xa_be_leaf_rw_arg(i, int64_t{1})), int64_t{8}) == tbits))) {
      const auto kv = (al_equal(op, "l.eq") ? int64_t{0} : int64_t{1});
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(i),
        "l.eq",
        al_list(al_list(al_sym("imm-i"), kv), al_list(al_sym("imm-i"), int64_t{1})),
        xa_air_inst_facts(i),
        xa_air_inst_src(i),
        xa_air_inst_attrs(i)
      );
      return xa_be_leaf_rw_r5s_ft_a(
        xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, s), i, ni),
        al_tail(ss),
        tbits,
        true
      );
    } else {
      return xa_be_leaf_rw_r5s_ft_a(ref, al_tail(ss), tbits, chg);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5s_ft_eq(auto ref, auto ss, auto tbits, auto chg) {
  if (al_is_null(ss)) {
    return al_cons(ref, chg);
  } else {
    const auto s = al_head(ss);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_is_pair(xa_be_leaf_rw_arg(i, int64_t{1})) &&
      al_eq(al_head(xa_be_leaf_rw_arg(i, int64_t{1})), al_sym("imm-i"))) {
      const auto k = al_nth(int64_t{1}, xa_be_leaf_rw_arg(i, int64_t{1}));
      const auto eqp = (k == tbits);
      const auto kv = [&]() -> AlVal {
        if (al_equal(op, "l.eq")) {
          if (al_truthy(eqp)) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        } else if (al_truthy(eqp)) {
          return int64_t{0};
        } else {
          return int64_t{1};
        }
      }();
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(i),
        "l.eq",
        al_list(al_list(al_sym("imm-i"), kv), al_list(al_sym("imm-i"), int64_t{1})),
        xa_air_inst_facts(i),
        xa_air_inst_src(i),
        xa_air_inst_attrs(i)
      );
      return xa_be_leaf_rw_r5s_ft_eq(
        xa_be_leaf_rw_repl_inst(ref, al_nth(int64_t{0}, s), i, ni),
        al_tail(ss),
        tbits,
        true
      );
    } else {
      return xa_be_leaf_rw_r5s_ft_eq(ref, al_tail(ss), tbits, chg);
    }
  }
}

/// (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
/// header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
/// once `b` has zero remaining uses.
[[nodiscard]] AlVal xa_be_leaf_rw_r5s(auto ref, auto p) {
  const auto d = xa_be_leaf_rw_def(ref, p);
  const auto abn = al_if((al_truthy(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_head(d); }, [&]() { return nullptr; });
  const auto info = al_if(al_truthy(abn), [&]() { return xa_be_leaf_rw_r5s_info(ref, abn, p); }, [&]() { return nullptr; });
  if (al_is_null(info)) {
    return al_sym("fail");
  } else {
    const auto b = al_nth(int64_t{0}, info);
    const auto tbits = al_nth(int64_t{1}, info);
    const auto hdr = al_nth(int64_t{2}, info);
    const auto fmap = al_nth(int64_t{3}, info);
    const auto sts = al_nth(int64_t{4}, info);
    const auto ti = al_nth(int64_t{5}, info);
    const auto ai = al_nth(int64_t{6}, info);
    if (al_is_null(b)) {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          xa_be_leaf_rw_del_insts(ref, abn, xa_append_fast(sts, al_list(ai))),
          al_list(al_sym("r5s"), p)
        )
      );
    } else {
      const auto bss = xa_be_leaf_rw_sites(ref, b);
      if (!(al_truthy(xa_be_leaf_rw_r5s_immut_p(ref, b, bss)))) {
        return al_sym("fail");
      } else {
        const auto ra = xa_be_leaf_rw_an(ref);
        const auto ref1 = al_head(ra);
        const auto an = al_tail(ra);
        const auto abi = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_bidx(an, abn); });
        if (al_is_null(abi)) {
          return al_sym("fail");
        } else {
          const auto fw = xa_be_leaf_rw_r5s_fwd_sites(
            ref1,
            al_get(an, "idom"),
            abi,
            b,
            tbits,
            hdr,
            fmap,
            bss,
            nullptr
          );
          const auto r1 = al_head(fw);
          const auto chg = al_tail(fw);
          const auto dead_p = (xa_be_leaf_rw_nuses(r1, b) == int64_t{0});
          const auto r2 = al_if(al_truthy(dead_p), [&]() { return xa_be_leaf_rw_del_insts(r1, abn, al_cons(ti, xa_append_fast(sts, al_list(ai)))); }, [&]() { return r1; });
          if (al_truthy(chg) || al_truthy(dead_p)) {
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, al_list(al_sym("r5s"), p)));
          } else {
            return al_sym("fail");
          }
        }
      }
    }
  }
}

/// Insert new block `blk` into `ref` immediately after `after` in block order.
[[nodiscard]] AlVal xa_be_leaf_rw_add_blk(auto ref, auto after, auto blk) {
  const auto r1 = xa_be_leaf_rw_put_blk(ref, blk);
  return al_put(r1, "order", xa_be_leaf_rw_splice(
    al_get(r1, "order"),
    after,
    al_list(after, xa_be_leaf_rb_name(blk))
  ));
}

/// Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_big(auto ref, auto n) {
  const auto hi = al_if(al_truthy(n), [&]() { return xa_be_leaf_rw_dop(ref, n, "h.const"); }, [&]() { return nullptr; });
  const auto a0 = al_if(al_truthy(hi), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
  const auto bigs = al_get(ref, "bigs");
  if (al_is_pair(a0) &&
    al_eq(al_head(a0), al_sym("imm-data")) &&
    al_is_map(bigs) &&
    al_has(bigs, al_str(al_nth(int64_t{1}, a0)))) {
    return al_get(bigs, al_str(al_nth(int64_t{1}, a0)));
  } else {
    return nullptr;
  }
}

/// Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_imm(auto v) {
  return al_list(al_sym("imm-i"), al_head(xa_be_leaf_iv_word(v)));
}

/// True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_uconst(auto ref, auto n) {
  const auto b = xa_be_leaf_rw_r5u64a_big(ref, n);
  if (al_truthy(b) && (b >= int64_t{0}) && (b <= al_big_int("18446744073709551615"))) {
    return b;
  } else {
    return nullptr;
  }
}

/// True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sconst(auto ref, auto n) {
  const auto b = xa_be_leaf_rw_r5u64a_big(ref, n);
  if (al_truthy(b) &&
    (b >= int64_t{-9223372036854775807LL-1}) &&
    (b <= int64_t{9223372036854775807LL})) {
    return b;
  } else {
    return nullptr;
  }
}

/// True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fx_rng(auto an, auto bn, auto n) {
  const auto av = xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), n));
  if (al_truthy(xa_be_leaf_iv_z(av))) {
    return al_cons(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(av), int64_t{8}), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(av), int64_t{8}));
  } else {
    return nullptr;
  }
}

/// Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_head(auto ref, auto hn) {
  const auto h = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(h) && al_equal(xa_be_leaf_rw_top(h), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(h)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tt = [&]() -> AlVal {
    if (al_truthy(ci) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tt, "l.and");
  const auto mv = [&]() -> AlVal {
    if (al_truthy(ti) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else {
      return nullptr;
    }
  }();
  const auto fn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  if (al_truthy(mv) &&
    al_truthy(fn) &&
    al_truthy(cn) &&
    (!(al_equal(fn, cn))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
    return al_list(fn, cn, c, tt, mv);
  } else {
    return nullptr;
  }
}

/// Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cold_call(auto ref, auto cb) {
  const auto cis = [&]() -> AlVal {
    if (al_truthy(cb) &&
      al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
      al_equal(xa_be_leaf_rw_top(cb), "jump") &&
      al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb))) {
      return xa_be_leaf_rb_insts(cb);
    } else {
      return nullptr;
    }
  }();
  const auto call = [&]() -> AlVal {
    if (al_is_pair(cis) && al_is_null(al_tail(cis))) {
      return al_head(cis);
    } else if (al_is_pair(cis) &&
      al_is_pair(al_tail(cis)) &&
      al_is_null(al_tail(al_tail(cis))) &&
      al_equal(xa_be_leaf_rw_op(al_head(cis)), "h.const")) {
      return al_nth(int64_t{1}, cis);
    } else {
      return nullptr;
    }
  }();
  const auto rsym = al_if((al_truthy(call) && (xa_list_len(xa_air_inst_args(call)) == int64_t{3})), [&]() { return xa_be_leaf_rw_rt_sym(call); }, [&]() { return ""; });
  const auto jn = al_if(al_truthy(call), [&]() { return xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call)); }, [&]() { return nullptr; });
  const auto a = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, int64_t{1})); }, [&]() { return nullptr; });
  const auto b = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, int64_t{2})); }, [&]() { return nullptr; });
  if (al_truthy(a) &&
    al_truthy(b) &&
    al_truthy(xa_be_x64_leaf_in_p(rsym, sexp("rt_div2", "rt_sub2", "rt_mul2", "rt_add2")))) {
    return al_list(rsym, a, b, jn);
  } else {
    return nullptr;
  }
}

/// True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_same_cold_p(auto ref, auto c2, auto csig) {
  const auto s2 = xa_be_leaf_rw_r5u64a_cold_call(ref, xa_be_leaf_rw_blk(ref, c2));
  return al_and(
    s2,
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{0}, s2), al_nth(int64_t{0}, csig)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, s2), al_nth(int64_t{1}, csig)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{3}, s2), al_nth(int64_t{3}, csig)),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(al_nth(int64_t{2}, s2), al_nth(int64_t{2}, csig)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto k1 = xa_be_leaf_rw_u64_const(ref, al_nth(int64_t{2}, csig));
                        const auto k2 = xa_be_leaf_rw_u64_const(ref, al_nth(int64_t{2}, s2));
                        return al_and(
                          k1,
                          [&]() -> AlVal {
                            return al_and(k2, [&]() -> AlVal { return (al_nth(int64_t{1}, k1) == al_nth(int64_t{1}, k2)); });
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

/// True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_defs_in_p(auto ref, auto bs, auto inm) {
  if (al_is_null(bs)) {
    return true;
  } else {
    return al_and(
      xa_be_leaf_rw_r5u64a_bdefs_ok_p(
        ref,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(bs))),
        inm
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_defs_in_p(ref, al_tail(bs), inm);
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bdefs_ok_p(auto ref, auto is, auto inm) {
  if (al_is_null(is)) {
    return true;
  } else {
    return al_and(
      xa_be_leaf_rw_r5u64a_ds_in_p(ref, xa_air_inst_dsts(al_head(is)), inm),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref, al_tail(is), inm);
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ds_in_p(auto ref, auto ds, auto inm) {
  if (al_is_null(ds)) {
    return true;
  } else {
    return al_and(
      xa_be_leaf_rw_r5u64a_ss_in_p(
        xa_be_leaf_rw_sites(ref, xa_air_v_dst_name(al_head(ds))),
        inm
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_ds_in_p(ref, al_tail(ds), inm);
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ss_in_p(auto ss, auto inm) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_has(inm, al_nth(int64_t{0}, al_head(ss)))) {
    return xa_be_leaf_rw_r5u64a_ss_in_p(al_tail(ss), inm);
  } else {
    return nullptr;
  }
}

/// Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
/// path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fblks(auto ref, auto hn, auto fn, auto cn, auto jn, auto csig, auto wl, auto seen, auto colds, auto fuel) {
  if (al_is_null(wl)) {
    const auto fs = al_map_keys(seen);
    const auto cs = al_map_keys(colds);
    const auto inm = xa_be_leaf_rw_set_add(seen, cs);
    if (al_truthy(xa_be_leaf_rw_r5u64a_defs_in_p(ref, fs, inm))) {
      return al_cons(fs, cs);
    } else {
      return nullptr;
    }
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto bn = al_head(wl);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    if (al_is_null(b) ||
      (!(al_truthy(xa_be_leaf_rw_r5u64a_preds_in_p(xa_be_leaf_rw_refs_to(ref, bn), hn, seen))))) {
      return nullptr;
    } else {
      const auto top = xa_be_leaf_rw_top(b);
      const auto ta = xa_air_term_args(xa_be_leaf_rb_term(b));
      const auto nx = [&]() -> AlVal {
        if (al_equal(top, "jump")) {
          return al_list(al_head(ta));
        } else if (al_equal(top, "br")) {
          return al_list(al_nth(int64_t{1}, ta), al_nth(int64_t{2}, ta));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(nx)) {
        return nullptr;
      } else {
        const auto w1 = xa_be_leaf_rw_r5u64a_step_nx(ref, nx, cn, jn, csig, seen, colds, al_tail(wl));
        if (al_eq(w1, al_sym("bad"))) {
          return nullptr;
        } else {
          return xa_be_leaf_rw_r5u64a_fblks(
            ref,
            hn,
            fn,
            cn,
            jn,
            csig,
            al_nth(int64_t{0}, w1),
            al_nth(int64_t{1}, w1),
            al_nth(int64_t{2}, w1),
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_preds_in_p(auto rs, auto hn, auto seen) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_equal(al_nth(int64_t{0}, al_head(rs)), hn) ||
    al_has(seen, al_nth(int64_t{0}, al_head(rs)))) {
    return xa_be_leaf_rw_r5u64a_preds_in_p(al_tail(rs), hn, seen);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_step_nx(auto ref, auto refs, auto cn, auto jn, auto csig, auto seen, auto colds, auto wl) {
  if (al_is_null(refs)) {
    return al_list(wl, seen, colds);
  } else {
    const auto r = al_head(refs);
    const auto t0 = al_if((al_is_pair(r) && al_eq(al_head(r), al_sym("blk-ref"))), [&]() { return al_nth(int64_t{1}, r); }, [&]() { return nullptr; });
    const auto as = al_if(al_truthy(t0), [&]() { return al_nth(int64_t{2}, r); }, [&]() { return nullptr; });
    if (al_is_null(t0)) {
      return al_sym("bad");
    } else if (al_equal(t0, cn) && al_is_null(as)) {
      return xa_be_leaf_rw_r5u64a_step_nx(ref, al_tail(refs), cn, jn, csig, seen, colds, wl);
    } else if (al_is_null(as) && al_truthy(xa_be_leaf_rw_r5u64a_same_cold_p(ref, t0, csig))) {
      return xa_be_leaf_rw_r5u64a_step_nx(
        ref,
        al_tail(refs),
        cn,
        jn,
        csig,
        seen,
        al_put(colds, t0, true),
        wl
      );
    } else if (al_equal(t0, jn) && al_is_pair(as) && al_is_null(al_tail(as))) {
      return xa_be_leaf_rw_r5u64a_step_nx(ref, al_tail(refs), cn, jn, csig, seen, colds, wl);
    } else if (al_is_null(as) && al_has(seen, t0)) {
      return xa_be_leaf_rw_r5u64a_step_nx(ref, al_tail(refs), cn, jn, csig, seen, colds, wl);
    } else if (al_is_null(as)) {
      return xa_be_leaf_rw_r5u64a_step_nx(
        ref,
        al_tail(refs),
        cn,
        jn,
        csig,
        al_put(seen, t0, true),
        colds,
        al_cons(t0, wl)
      );
    } else {
      return al_sym("bad");
    }
  }
}

/// Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
/// predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_rsort(auto ref, auto rsym, auto b) {
  if (al_equal(rsym, "rt_add2")) {
    return al_sym("s");
  } else if (al_equal(rsym, "rt_sub2") && al_is_null(xa_be_leaf_rw_r5u64a_big(ref, b))) {
    return al_sym("s");
  } else {
    return al_sym("u");
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_closed_dia_p(auto ref, auto hn, auto cblks, auto jn, auto fblks, auto cm, auto st) {
  const auto okm = xa_be_leaf_rw_set_add(xa_be_leaf_rw_set_add(al_put(AlMap{}, hn, true), fblks), cblks);
  return al_and(
    xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref, cblks, okm),
    [&]() -> AlVal {
      return xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref, xa_be_leaf_rw_refs_to(ref, jn), okm, cm, st);
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_jpreds_ok_p(auto ref, auto rs, auto okm, auto cm, auto st) {
  if (al_is_null(rs)) {
    return true;
  } else {
    const auto r = al_head(rs);
    const auto p = al_nth(int64_t{0}, r);
    const auto as = al_nth(int64_t{2}, r);
    const auto vn = al_if((al_is_pair(as) && al_is_null(al_tail(as))), [&]() { return xa_be_leaf_rw_vname(al_head(as)); }, [&]() { return nullptr; });
    return al_and(
      al_or(
        al_has(okm, p),
        [&]() -> AlVal {
          return al_and(
            vn,
            [&]() -> AlVal {
              return ((al_has(cm, vn) && al_eq(al_get(cm, vn), st)) ||
                (al_eq(st, al_sym("s")) && (!(al_is_null(xa_be_leaf_rw_r5u64a_sconst(ref, vn))))) ||
                (al_eq(st, al_sym("u")) && (!(al_is_null(xa_be_leaf_rw_r5u64a_uconst(ref, vn))))));
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref, al_tail(rs), okm, cm, st);
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cpreds_ok_p(auto ref, auto cs, auto okm) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_refs_to(ref, al_head(cs)), okm))) {
    return xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref, al_tail(cs), okm);
  } else {
    return nullptr;
  }
}

/// True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_in_br_dia_p(auto ref, auto hn, auto b) {
  return al_and(
    xa_be_leaf_rw_cold_p(b),
    [&]() -> AlVal {
      return xa_be_leaf_rw_r5u64a_any_br_pred_p(ref, xa_be_leaf_rw_refs_to(ref, hn));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_any_br_pred_p(auto ref, auto rs) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, al_nth(int64_t{0}, al_head(rs)))), "br")) {
    return true;
  } else {
    return xa_be_leaf_rw_r5u64a_any_br_pred_p(ref, al_tail(rs));
  }
}

/// Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
/// `(kind sort hn call-inst dst nil a b extra)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sline(auto ref, auto an, auto tch, auto cm, auto hn) {
  const auto b = xa_be_leaf_rw_blk(ref, hn);
  const auto is = al_if((al_truthy(b) && (!(al_truthy(xa_be_leaf_rw_r5u64a_in_br_dia_p(ref, hn, b))))), [&]() { return xa_be_leaf_rb_insts(b); }, [&]() { return nullptr; });
  return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, is);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sl_is(auto ref, auto an, auto tch, auto cm, auto hn, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else {
    const auto i = al_head(is);
    const auto rsym = al_if((xa_list_len(xa_air_inst_args(i)) == int64_t{3}), [&]() { return xa_be_leaf_rw_rt_sym(i); }, [&]() { return ""; });
    const auto dn = al_if(al_truthy(xa_be_x64_leaf_in_p(rsym, sexp("rt_div2", "rt_sub2", "rt_add2"))), [&]() { return xa_be_leaf_rw_d0(i); }, [&]() { return nullptr; });
    if (al_is_null(dn) || al_has(cm, dn)) {
      return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, al_tail(is));
    } else {
      const auto a = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{1}));
      const auto b = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{2}));
      const auto au = al_and(
        a,
        [&]() -> AlVal {
          return ((al_has(cm, a) && al_eq(al_get(cm, a), al_sym("u"))) ||
            (!(al_is_null(xa_be_leaf_rw_r5u64a_uconst(ref, a)))));
        }
      );
      const auto bu = al_and(b, [&]() -> AlVal { return (al_has(cm, b) && al_eq(al_get(cm, b), al_sym("u"))); });
      const auto ar = al_if(al_truthy(a), [&]() { return xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a); }, [&]() { return nullptr; });
      const auto br = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b); }, [&]() { return nullptr; });
      const auto ab = al_if(al_truthy(a), [&]() { return xa_be_leaf_rw_r5u64a_big(ref, a); }, [&]() { return nullptr; });
      const auto bb = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_r5u64a_big(ref, b); }, [&]() { return nullptr; });
      if (al_equal(rsym, "rt_div2") && al_truthy(au) && (al_truthy(bu) || al_truthy(br))) {
        return al_list(
          al_sym("sl-udiv"),
          al_sym("u"),
          hn,
          i,
          dn,
          nullptr,
          a,
          b,
          al_cons((al_truthy(bu) ? al_sym("u") : al_sym("fx")), true)
        );
      } else if (al_equal(rsym, "rt_sub2") &&
        al_truthy(ar) &&
        al_truthy(bb) &&
        ((al_head(ar) - bb) >= int64_t{0}) &&
        ((al_tail(ar) - bb) <= al_big_int("18446744073709551615"))) {
        return al_list(al_sym("sl-usub"), al_sym("u"), hn, i, dn, nullptr, a, b, bb);
      } else if (al_equal(rsym, "rt_add2") &&
        al_truthy(ab) &&
        (ab == int64_t{-9223372036854775807LL-1}) &&
        al_truthy(bu)) {
        return al_list(al_sym("sl-sadd"), al_sym("s"), hn, i, dn, nullptr, b, a, ab);
      } else if (al_equal(rsym, "rt_add2") &&
        al_truthy(bb) &&
        (bb == int64_t{-9223372036854775807LL-1}) &&
        al_has(cm, a) &&
        al_eq(al_get(cm, a), al_sym("u"))) {
        return al_list(al_sym("sl-sadd"), al_sym("s"), hn, i, dn, nullptr, a, b, bb);
      } else {
        return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, al_tail(is));
      }
    }
  }
}

/// True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_wop_p(auto ref, auto o, auto v) {
  if (!al_is_pair(o)) {
    return nullptr;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    return xa_be_leaf_rw_word_of_p(ref, al_nth(int64_t{1}, o), v);
  } else if (al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    const auto hi = xa_be_leaf_rw_dop(ref, v, "h.const");
    const auto a0 = al_if(al_truthy(hi), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
    return al_and(
      al_is_pair(a0),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(a0), al_sym("imm-i")),
          [&]() -> AlVal {
            return al_and(
              al_is_int(al_nth(int64_t{1}, a0)),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0)),
                  [&]() -> AlVal {
                    return (al_nth(int64_t{1}, o) == (int64_t{8} * al_nth(int64_t{1}, a0)));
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

/// True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_rop_p(auto ref, auto o, auto v) {
  if (!al_is_pair(o)) {
    return nullptr;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    const auto si = xa_be_leaf_rw_dop(ref, al_nth(int64_t{1}, o), "l.sar");
    return al_and(
      si,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, int64_t{1}), int64_t{3}),
          [&]() -> AlVal {
            return xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(si, int64_t{0}), v);
          }
        );
      }
    );
  } else if (al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    const auto hi = xa_be_leaf_rw_dop(ref, v, "h.const");
    const auto a0 = al_if(al_truthy(hi), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
    return al_and(
      al_is_pair(a0),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(a0), al_sym("imm-i")),
          [&]() -> AlVal {
            return al_and(
              al_is_int(al_nth(int64_t{1}, a0)),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0)),
                  [&]() -> AlVal {
                    return (al_nth(int64_t{1}, o) == al_nth(int64_t{1}, a0));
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

/// True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fixconst_p(auto ref, auto v) {
  const auto hi = xa_be_leaf_rw_dop(ref, v, "h.const");
  const auto a0 = al_if(al_truthy(hi), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(a0),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(a0), al_sym("imm-i")),
        [&]() -> AlVal {
          return al_and(
            al_is_int(al_nth(int64_t{1}, a0)),
            [&]() -> AlVal {
              return xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0));
            }
          );
        }
      );
    }
  );
}

/// True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_mv_ok_p(auto ref, auto an, auto hn, auto mv, auto a, auto b) {
  const auto oi = xa_be_leaf_rw_dop(ref, mv, "l.or");
  if (al_truthy(oi) && (xa_list_len(xa_air_inst_args(oi)) == int64_t{2})) {
    const auto o0 = xa_be_leaf_rw_arg(oi, int64_t{0});
    const auto o1 = xa_be_leaf_rw_arg(oi, int64_t{1});
    return al_or(
      al_and(
        xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a),
        [&]() -> AlVal {
          return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b);
        }
      ),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b),
          [&]() -> AlVal {
            return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, al_list(al_sym("var"), mv), a)) &&
    ((!(al_is_null(xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b)))) ||
      al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(ref, b)))) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, al_list(al_sym("var"), mv), b)) &&
    ((!(al_is_null(xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a)))) ||
      al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(ref, a)))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sdiv_inst_p(auto ref, auto q, auto a, auto b) {
  const auto qi = al_if(al_truthy(q), [&]() { return xa_be_leaf_rw_dop(ref, q, "l.sdiv"); }, [&]() { return nullptr; });
  return al_and(
    qi,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_r5u64a_rop_p(ref, xa_be_leaf_rw_arg(qi, int64_t{0}), a),
        [&]() -> AlVal {
          return xa_be_leaf_rw_r5u64a_rop_p(ref, xa_be_leaf_rw_arg(qi, int64_t{1}), b);
        }
      );
    }
  );
}

/// True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sdiv_of_p(auto ref, auto q, auto a, auto b) {
  const auto qi = al_if(al_truthy(q), [&]() { return xa_be_leaf_rw_dinst(ref, q); }, [&]() { return nullptr; });
  if (al_is_null(qi)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_op(qi), "l.sdiv")) {
    return xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q, a, b);
  } else if (al_equal(xa_be_leaf_rw_op(qi), "l.add")) {
    return al_or(
      xa_be_leaf_rw_r5u64a_sdiv_inst_p(
        ref,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, int64_t{0})),
        a,
        b
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_sdiv_inst_p(
          ref,
          xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, int64_t{1})),
          a,
          b
        );
      }
    );
  } else if (al_equal(xa_be_leaf_rw_op(qi), "l.select")) {
    const auto q1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, int64_t{1}));
    const auto q2 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, int64_t{2}));
    return al_or(
      xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q2, a, b),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q1, a, b);
      }
    );
  } else {
    return nullptr;
  }
}

/// True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fval_ok_p(auto ref, auto vout, auto rsym, auto a, auto b) {
  const auto vn = xa_be_leaf_rw_vname(vout);
  const auto fi = xa_be_leaf_rw_dop(ref, vn, "l.fix.word");
  const auto rw = al_if(al_truthy(fi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, int64_t{0})); }, [&]() { return nullptr; });
  const auto ri = al_if(al_truthy(rw), [&]() { return xa_be_leaf_rw_dinst(ref, rw); }, [&]() { return nullptr; });
  const auto rop = al_if(al_truthy(ri), [&]() { return xa_be_leaf_rw_op(ri); }, [&]() { return ""; });
  if (al_is_null(ri)) {
    return nullptr;
  } else if (al_equal(rsym, "rt_add2") && (al_equal(rop, "l.add.ovf") || al_equal(rop, "l.add"))) {
    const auto o0 = xa_be_leaf_rw_arg(ri, int64_t{0});
    const auto o1 = xa_be_leaf_rw_arg(ri, int64_t{1});
    return al_or(
      al_and(
        xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a),
        [&]() -> AlVal {
          return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b);
        }
      ),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b),
          [&]() -> AlVal {
            return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a);
          }
        );
      }
    );
  } else if (al_equal(rsym, "rt_sub2") && (al_equal(rop, "l.sub.ovf") || al_equal(rop, "l.sub"))) {
    return al_and(
      xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(ri, int64_t{0}), a),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(ri, int64_t{1}), b);
      }
    );
  } else if (al_equal(rsym, "rt_mul2") && (al_equal(rop, "l.mul.ovf") || al_equal(rop, "l.mul"))) {
    const auto o0 = xa_be_leaf_rw_arg(ri, int64_t{0});
    const auto o1 = xa_be_leaf_rw_arg(ri, int64_t{1});
    return al_or(
      al_and(
        xa_be_leaf_rw_r5u64a_rop_p(ref, o0, a),
        [&]() -> AlVal {
          return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b);
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a),
            [&]() -> AlVal {
              return xa_be_leaf_rw_r5u64a_rop_p(ref, o1, b);
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                xa_be_leaf_rw_r5u64a_rop_p(ref, o0, b),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a);
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_r5u64a_rop_p(ref, o1, a);
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_equal(rsym, "rt_div2")) {
    if (al_equal(rop, "l.shl") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, int64_t{1}), int64_t{3}))) {
      return xa_be_leaf_rw_r5u64a_sdiv_of_p(
        ref,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, int64_t{0})),
        a,
        b
      );
    } else if (al_equal(rop, "l.and") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, int64_t{1}), int64_t{-8}))) {
      const auto si = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, int64_t{0})), "l.sar");
      const auto k = [&]() -> AlVal {
        if (al_truthy(si) &&
          al_is_pair(xa_be_leaf_rw_arg(si, int64_t{1})) &&
          al_eq(al_head(xa_be_leaf_rw_arg(si, int64_t{1})), al_sym("imm-i"))) {
          return al_nth(int64_t{1}, xa_be_leaf_rw_arg(si, int64_t{1}));
        } else {
          return int64_t{-1};
        }
      }();
      const auto bc = xa_be_leaf_rw_u64_const(ref, b);
      return al_and(
        si,
        [&]() -> AlVal {
          return al_and(
            bc,
            [&]() -> AlVal {
              return al_and(
                (k >= int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    (k <= int64_t{60}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{1}, bc) == xa_be_leaf_iv_pow2(k)),
                        [&]() -> AlVal {
                          return xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(si, int64_t{0}), a);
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
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
/// passes the matching fixnum computation on `(a, b)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fblks_ok_p(auto ref, auto fblks, auto jn, auto rsym, auto a, auto b) {
  if (al_is_null(fblks)) {
    return true;
  } else {
    const auto blk = xa_be_leaf_rw_blk(ref, al_head(fblks));
    return al_and(
      blk,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(blk), al_equal(rsym, "rt_div2")),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_r5u64a_frefs_ok_p(
                ref,
                xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(blk)),
                jn,
                rsym,
                a,
                b
              ),
              [&]() -> AlVal {
                return xa_be_leaf_rw_r5u64a_fblks_ok_p(ref, al_tail(fblks), jn, rsym, a, b);
              }
            );
          }
        );
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_fis_ok_p(auto is, auto div_p) {
  if (al_is_null(is)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_pure_p(al_head(is))) ||
    (al_truthy(div_p) &&
      (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.sdiv") ||
        al_equal(xa_be_leaf_rw_op(al_head(is)), "l.srem")))) {
    return xa_be_leaf_rw_r5u64a_fis_ok_p(al_tail(is), div_p);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_frefs_ok_p(auto ref, auto rs, auto jn, auto rsym, auto a, auto b) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_equal(al_nth(int64_t{1}, al_head(rs)), jn)) {
    return al_and(
      al_is_pair(al_nth(int64_t{2}, al_head(rs))),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(al_nth(int64_t{2}, al_head(rs)))),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_rw_r5u64a_fval_ok_p(
                ref,
                al_head(al_nth(int64_t{2}, al_head(rs))),
                rsym,
                a,
                b
              ),
              [&]() -> AlVal {
                return xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, al_tail(rs), jn, rsym, a, b);
              }
            );
          }
        );
      }
    );
  } else {
    return xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, al_tail(rs), jn, rsym, a, b);
  }
}

/// True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(auto ref, auto fb, auto fc, auto rsym, auto a, auto b) {
  const auto fci = xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(fc));
  const auto fop = al_if(al_truthy(fci), [&]() { return xa_be_leaf_rw_op(fci); }, [&]() { return ""; });
  const auto exp_ = xa_be_leaf_rw_r5u64a_cmp_op(rsym, nullptr);
  const auto flp = [&]() -> AlVal {
    if (al_equal(exp_, "l.lt")) {
      return "l.gt";
    } else if (al_equal(exp_, "l.le")) {
      return "l.ge";
    } else if (al_equal(exp_, "l.gt")) {
      return "l.lt";
    } else if (al_equal(exp_, "l.ge")) {
      return "l.le";
    } else if (al_equal(exp_, "l.eq")) {
      return "l.eq";
    } else {
      return nullptr;
    }
  }();
  return al_and(
    fci,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(fb), nullptr),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(fci)) == int64_t{2}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto o0 = xa_be_leaf_rw_arg(fci, int64_t{0});
                const auto o1 = xa_be_leaf_rw_arg(fci, int64_t{1});
                return al_or(
                  al_and(
                    al_equal(fop, exp_),
                    [&]() -> AlVal {
                      return al_or(
                        al_and(
                          xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a),
                          [&]() -> AlVal {
                            return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b);
                          }
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_leaf_rw_r5u64a_rop_p(ref, o0, a),
                            [&]() -> AlVal {
                              return xa_be_leaf_rw_r5u64a_rop_p(ref, o1, b);
                            }
                          );
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(fop, flp),
                      [&]() -> AlVal {
                        return al_or(
                          al_and(
                            xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b),
                            [&]() -> AlVal {
                              return xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a);
                            }
                          ),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_leaf_rw_r5u64a_rop_p(ref, o0, b),
                              [&]() -> AlVal {
                                return xa_be_leaf_rw_r5u64a_rop_p(ref, o1, a);
                              }
                            );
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

/// Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
/// Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_arith(auto ref, auto an, auto tch, auto cm, auto hn) {
  const auto hd = xa_be_leaf_rw_r5u64a_head(ref, hn);
  if (al_is_null(hd)) {
    return xa_be_leaf_rw_r5u64a_sline(ref, an, tch, cm, hn);
  } else {
    const auto fn = al_nth(int64_t{0}, hd);
    const auto cn = al_nth(int64_t{1}, hd);
    const auto mv = al_nth(int64_t{4}, hd);
    const auto cb = xa_be_leaf_rw_blk(ref, cn);
    const auto csig = xa_be_leaf_rw_r5u64a_cold_call(ref, cb);
    const auto rsym = al_if(al_truthy(csig), [&]() { return al_nth(int64_t{0}, csig); }, [&]() { return ""; });
    const auto a = al_if(al_truthy(csig), [&]() { return al_nth(int64_t{1}, csig); }, [&]() { return nullptr; });
    const auto b = al_if(al_truthy(csig), [&]() { return al_nth(int64_t{2}, csig); }, [&]() { return nullptr; });
    const auto jn = al_if(al_truthy(csig), [&]() { return al_nth(int64_t{3}, csig); }, [&]() { return nullptr; });
    const auto jb = al_if(al_truthy(jn), [&]() { return xa_be_leaf_rw_blk(ref, jn); }, [&]() { return nullptr; });
    const auto jps = al_if(al_truthy(jb), [&]() { return xa_be_leaf_rb_params(jb); }, [&]() { return nullptr; });
    const auto jp = [&]() -> AlVal {
      if (al_is_pair(jps) &&
        al_is_null(al_tail(jps)) &&
        al_equal(al_str(xa_air_v_param_type(al_head(jps))), "val")) {
        return xa_air_v_param_name(al_head(jps));
      } else {
        return nullptr;
      }
    }();
    const auto fres = [&]() -> AlVal {
      if (al_truthy(jp) && al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(ref, an, hn, mv, a, b))) {
        return xa_be_leaf_rw_r5u64a_fblks(
          ref,
          hn,
          fn,
          cn,
          jn,
          csig,
          al_list(fn),
          al_put(AlMap{}, fn, true),
          al_put(AlMap{}, cn, true),
          int64_t{8}
        );
      } else {
        return nullptr;
      }
    }();
    const auto fblks = al_if(al_truthy(fres), [&]() { return al_head(fres); }, [&]() { return nullptr; });
    const auto cblks = al_if(al_truthy(fres), [&]() { return al_tail(fres); }, [&]() { return nullptr; });
    if (al_is_null(fres) ||
      (!(al_truthy(xa_be_leaf_rw_r5u64a_fblks_ok_p(ref, fblks, jn, rsym, a, b)))) ||
      (!(al_truthy(xa_be_leaf_rw_r5u64a_closed_dia_p(
        ref,
        hn,
        cblks,
        jn,
        fblks,
        cm,
        xa_be_leaf_rw_r5u64a_rsort(ref, rsym, b)
      ))))) {
      if (al_is_null(csig)) {
        return xa_be_leaf_rw_r5u64a_sline(ref, an, tch, cm, hn);
      } else {
        return nullptr;
      }
    } else {
      const auto dead = xa_append_fast(cblks, fblks);
      const auto au = ((al_has(cm, a) && al_eq(al_get(cm, a), al_sym("u"))) ||
        (!(al_is_null(xa_be_leaf_rw_r5u64a_uconst(ref, a)))));
      const auto bu = (al_has(cm, b) && al_eq(al_get(cm, b), al_sym("u")));
      const auto as = (al_has(cm, a) && al_eq(al_get(cm, a), al_sym("s")));
      const auto ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a);
      const auto br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b);
      const auto ab = xa_be_leaf_rw_r5u64a_big(ref, a);
      const auto bb = xa_be_leaf_rw_r5u64a_big(ref, b);
      const auto bc = xa_be_leaf_rw_u64_const(ref, b);
      if (al_equal(rsym, "rt_div2") && al_truthy(au) && (al_truthy(bu) || al_truthy(br))) {
        return al_list(
          al_sym("udiv"),
          al_sym("u"),
          hn,
          jn,
          jp,
          dead,
          a,
          b,
          al_cons((al_truthy(bu) ? al_sym("u") : al_sym("fx")), true)
        );
      } else if (al_equal(rsym, "rt_sub2") &&
        al_truthy(ar) &&
        al_truthy(bb) &&
        ((al_head(ar) - bb) >= int64_t{0}) &&
        ((al_tail(ar) - bb) <= al_big_int("18446744073709551615"))) {
        return al_list(al_sym("usub"), al_sym("u"), hn, jn, jp, dead, a, b, bb);
      } else if (al_equal(rsym, "rt_mul2") &&
        al_has(cm, a) &&
        al_eq(al_get(cm, a), al_sym("u")) &&
        al_truthy(br)) {
        return al_list(
          al_sym("umul"),
          al_sym("u"),
          hn,
          jn,
          jp,
          dead,
          a,
          b,
          ((al_head(br) >= int64_t{0}) ? al_sym("nn") : al_sym("chk"))
        );
      } else if (al_equal(rsym, "rt_mul2") && al_truthy(bu) && al_truthy(ar)) {
        return al_list(
          al_sym("umul"),
          al_sym("u"),
          hn,
          jn,
          jp,
          dead,
          b,
          a,
          ((al_head(ar) >= int64_t{0}) ? al_sym("nn") : al_sym("chk"))
        );
      } else if (al_equal(rsym, "rt_add2") &&
        al_truthy(ab) &&
        (ab == int64_t{-9223372036854775807LL-1}) &&
        al_truthy(bu)) {
        return al_list(al_sym("sadd"), al_sym("s"), hn, jn, jp, dead, b, a, ab);
      } else if (al_equal(rsym, "rt_add2") &&
        al_truthy(bb) &&
        (bb == int64_t{-9223372036854775807LL-1}) &&
        al_has(cm, a) &&
        al_eq(al_get(cm, a), al_sym("u"))) {
        return al_list(al_sym("sadd"), al_sym("s"), hn, jn, jp, dead, a, b, bb);
      } else if (al_equal(rsym, "rt_sub2") &&
        al_truthy(as) &&
        al_truthy(bc) &&
        (al_nth(int64_t{1}, bc) == int64_t{1})) {
        return al_list(al_sym("ssub1"), al_sym("s"), hn, jn, jp, dead, a, b, int64_t{1});
      } else {
        return nullptr;
      }
    }
  }
}

/// Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cmp_op(auto rsym, auto uns_p) {
  if (al_equal(rsym, "rt_b_lt")) {
    if (al_truthy(uns_p)) {
      return "l.ult";
    } else {
      return "l.lt";
    }
  } else if (al_equal(rsym, "rt_b_le")) {
    if (al_truthy(uns_p)) {
      return "l.ule";
    } else {
      return "l.le";
    }
  } else if (al_equal(rsym, "rt_b_gt")) {
    if (al_truthy(uns_p)) {
      return "l.ugt";
    } else {
      return "l.gt";
    }
  } else if (al_equal(rsym, "rt_b_ge")) {
    if (al_truthy(uns_p)) {
      return "l.uge";
    } else {
      return "l.ge";
    }
  } else if (al_equal(rsym, "rt_b_num_eq")) {
    return "l.eq";
  } else {
    return nullptr;
  }
}

/// Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
/// Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cmp(auto ref, auto an, auto cm, auto hn) {
  const auto hd = xa_be_leaf_rw_r5u64a_head(ref, hn);
  if (al_is_null(hd)) {
    return nullptr;
  } else {
    const auto fn = al_nth(int64_t{0}, hd);
    const auto cn = al_nth(int64_t{1}, hd);
    const auto mv = al_nth(int64_t{4}, hd);
    const auto fb = xa_be_leaf_rw_blk(ref, fn);
    const auto cb = xa_be_leaf_rw_blk(ref, cn);
    if (!(al_truthy(fb) &&
      al_truthy(cb) &&
      (!al_truthy(xa_be_leaf_rw_cold_p(fb))) &&
      al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
      al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
      al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) &&
      al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)) &&
      al_equal(xa_be_leaf_rw_top(fb), "br") &&
      al_equal(xa_be_leaf_rw_top(cb), "br"))) {
      return nullptr;
    } else {
      const auto fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
      const auto cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
      const auto cis = xa_be_leaf_rb_insts(cb);
      const auto nc = xa_list_len(cis);
      const auto i0 = [&]() -> AlVal {
        if (nc == int64_t{3}) {
          return al_nth(int64_t{0}, cis);
        } else if ((nc == int64_t{4}) && al_equal(xa_be_leaf_rw_op(al_nth(int64_t{0}, cis)), "h.const")) {
          return al_nth(int64_t{1}, cis);
        } else {
          return nullptr;
        }
      }();
      const auto i1 = [&]() -> AlVal {
        if (nc == int64_t{3}) {
          return al_nth(int64_t{1}, cis);
        } else if (nc == int64_t{4}) {
          return al_nth(int64_t{2}, cis);
        } else {
          return nullptr;
        }
      }();
      const auto i2 = [&]() -> AlVal {
        if (nc == int64_t{3}) {
          return al_nth(int64_t{2}, cis);
        } else if (nc == int64_t{4}) {
          return al_nth(int64_t{3}, cis);
        } else {
          return nullptr;
        }
      }();
      const auto rsym = al_if((al_truthy(i0) && (xa_list_len(xa_air_inst_args(i0)) == int64_t{3})), [&]() { return xa_be_leaf_rw_rt_sym(i0); }, [&]() { return ""; });
      const auto ok_cold = al_and(
        i0,
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, fta), al_nth(int64_t{1}, cta)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{2}, fta), al_nth(int64_t{2}, cta)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_be_leaf_rw_op(i1), "l.val.bits"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, int64_t{0}), xa_be_leaf_rw_d0(i0)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_be_leaf_rw_op(i2), "l.ne"),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, int64_t{0}), xa_be_leaf_rw_d0(i1)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, int64_t{1}), int64_t{7}),
                                    [&]() -> AlVal {
                                      return xa_be_leaf_rw_var_p(al_head(cta), xa_be_leaf_rw_d0(i2));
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
      const auto a = al_if(al_truthy(ok_cold), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{1})); }, [&]() { return nullptr; });
      const auto b = al_if(al_truthy(ok_cold), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{2})); }, [&]() { return nullptr; });
      if (!(al_truthy(a) &&
        al_truthy(b) &&
        al_truthy(xa_be_leaf_rw_r5u64a_cmp_op(rsym, true)) &&
        al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(ref, an, hn, mv, a, b)) &&
        al_truthy(xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(ref, fb, al_head(fta), rsym, a, b)))) {
        return nullptr;
      } else {
        const auto au = (al_has(cm, a) && al_eq(al_get(cm, a), al_sym("u")));
        const auto bu = (al_has(cm, b) && al_eq(al_get(cm, b), al_sym("u")));
        const auto as = (al_has(cm, a) && al_eq(al_get(cm, a), al_sym("s")));
        const auto bs = (al_has(cm, b) && al_eq(al_get(cm, b), al_sym("s")));
        const auto ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a);
        const auto br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b);
        if ((al_truthy(au) || al_truthy(bu)) &&
          (al_truthy(au) || (al_truthy(ar) && (al_head(ar) >= int64_t{0}))) &&
          (al_truthy(bu) || (al_truthy(br) && (al_head(br) >= int64_t{0})))) {
          const auto lop = xa_be_leaf_rw_r5u64a_cmp_op(rsym, true);
          const auto rb = [&]() -> AlVal {
            if (al_truthy(au) && (!al_truthy(bu)) && al_equal(rsym, "rt_b_ge")) {
              return al_cons(al_sym("f"), a);
            } else if (al_truthy(au) && (!al_truthy(bu)) && al_equal(rsym, "rt_b_lt")) {
              return al_cons(true, a);
            } else {
              return nullptr;
            }
          }();
          return al_list(
            al_sym("ucmp"),
            lop,
            hn,
            fn,
            cn,
            a,
            b,
            (al_truthy(au) ? al_sym("raw") : al_sym("fx")),
            (al_truthy(bu) ? al_sym("raw") : al_sym("fx")),
            al_nth(int64_t{1}, fta),
            al_nth(int64_t{2}, fta),
            rb
          );
        } else if ((al_truthy(as) || al_truthy(bs)) &&
          (al_truthy(as) || al_truthy(ar)) &&
          (al_truthy(bs) || al_truthy(br))) {
          return al_list(
            al_sym("scmp"),
            xa_be_leaf_rw_r5u64a_cmp_op(rsym, nullptr),
            hn,
            fn,
            cn,
            a,
            b,
            (al_truthy(as) ? al_sym("raw") : al_sym("fx")),
            (al_truthy(bs) ? al_sym("raw") : al_sym("fx")),
            al_nth(int64_t{1}, fta),
            al_nth(int64_t{2}, fta),
            nullptr
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_grow(auto ref, auto an, auto tch, auto cm, auto am) {
  const auto r1 = xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, al_get(ref, "order"), cm, am);
  const auto cm1 = al_head(r1);
  const auto am1 = al_tail(r1);
  const auto cm2 = xa_be_leaf_rw_r5u64a_grow_ps(ref, al_tail(al_get(ref, "order")), cm1);
  if (al_len(cm2) == al_len(cm)) {
    return al_cons(cm2, am1);
  } else {
    return xa_be_leaf_rw_r5u64a_grow(ref, an, tch, cm2, am1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_grow_ar(auto ref, auto an, auto tch, auto ns, auto cm, auto am) {
  if (al_is_null(ns)) {
    return al_cons(cm, am);
  } else {
    const auto m = xa_be_leaf_rw_r5u64a_arith(ref, an, tch, cm, al_head(ns));
    if (al_truthy(m) && (!(al_has(cm, al_nth(int64_t{4}, m))))) {
      return xa_be_leaf_rw_r5u64a_grow_ar(
        ref,
        an,
        tch,
        al_tail(ns),
        al_put(cm, al_nth(int64_t{4}, m), al_nth(int64_t{1}, m)),
        al_put(am, al_nth(int64_t{4}, m), m)
      );
    } else {
      return xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, al_tail(ns), cm, am);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_grow_ps(auto ref, auto ns, auto cm) {
  if (al_is_null(ns)) {
    return cm;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto ps = xa_be_leaf_rb_params(b);
    const auto rs = al_if(al_is_pair(ps), [&]() { return xa_be_leaf_rw_refs_to(ref, bn); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_r5u64a_grow_ps(
      ref,
      al_tail(ns),
      al_if(al_is_pair(rs), [&]() { return xa_be_leaf_rw_r5u64a_gp(ref, ps, int64_t{0}, rs, cm); }, [&]() { return cm; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_gp(auto ref, auto ps, auto j, auto rs, auto cm) {
  if (al_is_null(ps)) {
    return cm;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto st = al_if((al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val") && (!(al_has(cm, pn)))), [&]() { return xa_be_leaf_rw_r5u64a_pargs_sort(ref, rs, j, cm, nullptr, nullptr); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_r5u64a_gp(
      ref,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      rs,
      al_if(al_truthy(st), [&]() { return al_put(cm, pn, st); }, [&]() { return cm; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_pargs_sort(auto ref, auto rs, auto j, auto cm, auto cur, auto has_cm) {
  if (al_is_null(rs)) {
    if (al_truthy(has_cm)) {
      return cur;
    } else {
      return nullptr;
    }
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(rs)));
    const auto vn = xa_be_leaf_rw_vname(a);
    if (al_truthy(vn) && al_has(cm, vn)) {
      const auto s = al_get(cm, vn);
      if (al_is_null(cur) || al_eq(cur, s)) {
        return xa_be_leaf_rw_r5u64a_pargs_sort(ref, al_tail(rs), j, cm, s, true);
      } else {
        return nullptr;
      }
    } else if (al_truthy(vn) &&
      (al_is_null(cur) || al_eq(cur, al_sym("s"))) &&
      al_truthy(xa_be_leaf_rw_r5u64a_sconst(ref, vn))) {
      return xa_be_leaf_rw_r5u64a_pargs_sort(ref, al_tail(rs), j, cm, al_sym("s"), has_cm);
    } else if (al_truthy(vn) &&
      (al_is_null(cur) || al_eq(cur, al_sym("u"))) &&
      al_truthy(xa_be_leaf_rw_r5u64a_uconst(ref, vn))) {
      return xa_be_leaf_rw_r5u64a_pargs_sort(ref, al_tail(rs), j, cm, al_sym("u"), has_cm);
    } else {
      return nullptr;
    }
  }
}

/// Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_cmps(auto ref, auto an, auto cm, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto m = xa_be_leaf_rw_r5u64a_cmp(ref, an, cm, al_head(ns));
    return xa_be_leaf_rw_r5u64a_cmps(
      ref,
      an,
      cm,
      al_tail(ns),
      al_if(al_truthy(m), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
/// arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
/// heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_owned(auto am, auto ks, auto cmps) {
  const auto r1 = xa_be_leaf_rw_r5u64a_own_ar(am, ks, AlMap{}, AlMap{}, AlMap{});
  return xa_be_leaf_rw_r5u64a_own_cmp(
    cmps,
    al_nth(int64_t{0}, r1),
    al_nth(int64_t{1}, r1),
    al_nth(int64_t{2}, r1),
    AlMap{}
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_own_ar(auto am, auto ks, auto delm, auto slm, auto hdm) {
  if (al_is_null(ks)) {
    return al_list(delm, slm, hdm);
  } else {
    const auto d = al_get(am, al_head(ks));
    if (al_is_null(d)) {
      return xa_be_leaf_rw_r5u64a_own_ar(am, al_tail(ks), delm, slm, hdm);
    } else if (al_eq(al_nth(int64_t{0}, d), al_sym("sl-udiv")) ||
      al_eq(al_nth(int64_t{0}, d), al_sym("sl-usub")) ||
      al_eq(al_nth(int64_t{0}, d), al_sym("sl-sadd"))) {
      return xa_be_leaf_rw_r5u64a_own_ar(
        am,
        al_tail(ks),
        delm,
        al_put(slm, al_nth(int64_t{4}, d), true),
        hdm
      );
    } else {
      return xa_be_leaf_rw_r5u64a_own_ar(
        am,
        al_tail(ks),
        xa_be_leaf_rw_set_add(delm, al_nth(int64_t{5}, d)),
        slm,
        al_put(hdm, al_nth(int64_t{2}, d), true)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_own_cmp(auto cs, auto delm, auto slm, auto hdm, auto cmpm) {
  if (al_is_null(cs)) {
    return al_list(delm, slm, hdm, cmpm);
  } else {
    const auto c = al_head(cs);
    return xa_be_leaf_rw_r5u64a_own_cmp(
      al_tail(cs),
      al_put(al_put(delm, al_nth(int64_t{3}, c), true), al_nth(int64_t{4}, c), true),
      slm,
      al_put(hdm, al_nth(int64_t{2}, c), true),
      al_put(al_put(cmpm, al_nth(int64_t{3}, c), c), al_nth(int64_t{4}, c), c)
    );
  }
}

/// True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
/// `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bref_ok_p(auto ref, auto cm, auto vs, auto v, auto bref, auto rebox_ok) {
  const auto tb = xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, bref));
  return al_and(
    tb,
    [&]() -> AlVal {
      return xa_be_leaf_rw_r5u64a_bargs_ok_p(
        cm,
        vs,
        v,
        al_nth(int64_t{2}, bref),
        xa_be_leaf_rb_params(tb),
        rebox_ok
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bargs_ok_p(auto cm, auto vs, auto v, auto as, auto ps, auto rebox_ok) {
  if (al_is_null(as)) {
    return true;
  } else if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(as), v))) {
    const auto pn = xa_air_v_param_name(al_head(ps));
    return al_and(
      al_or(
        (al_has(cm, pn) && al_eq(al_get(cm, pn), vs)),
        [&]() -> AlVal {
          return al_and(rebox_ok, [&]() -> AlVal { return (!(al_has(cm, pn))); });
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, al_tail(as), al_tail(ps), rebox_ok);
      }
    );
  } else {
    return xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, al_tail(as), al_tail(ps), rebox_ok);
  }
}

/// True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_term_ok_p(auto ref, auto cm, auto vs, auto v, auto tm) {
  const auto op = al_str(xa_air_term_op(tm));
  return al_and(
    (!(al_equal(op, "ret"))),
    [&]() -> AlVal {
      return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, xa_air_term_args(tm));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_tops_ok_p(auto ref, auto cm, auto vs, auto v, auto os) {
  if (al_is_null(os)) {
    return true;
  } else if (!al_is_pair(al_head(os))) {
    return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, al_tail(os));
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(os), v))) {
    return nullptr;
  } else if (al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return al_and(
      xa_be_leaf_rw_r5u64a_bref_ok_p(ref, cm, vs, v, al_head(os), nullptr),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, al_tail(os));
      }
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_rw_r5u64a_tops_ok_p(
      ref,
      cm,
      vs,
      v,
      xa_append_fast(al_tail(al_tail(al_head(os))), al_tail(os))
    );
  } else {
    return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, al_tail(os));
  }
}

/// True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_tag_ok_p(auto ref, auto delm, auto hdm, auto tnm, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    return al_and(
      al_or(
        al_has(delm, bn),
        [&]() -> AlVal {
          return al_and(
            al_equal(op, "l.eq"),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{0}),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5u64a_eq_br_ok_p(
                    delm,
                    hdm,
                    xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                  );
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_tag_ok_p(ref, delm, hdm, tnm, al_tail(ss));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eq_br_ok_p(auto delm, auto hdm, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_has(delm, al_nth(int64_t{0}, al_head(ss))) ||
    (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("term")) &&
      al_has(hdm, al_nth(int64_t{0}, al_head(ss))))) {
    return xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, al_tail(ss));
  } else {
    return nullptr;
  }
}

/// True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
/// a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_uses_ok_p(auto ref, auto cm, auto own, auto v, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    const auto delm = al_nth(int64_t{0}, own);
    const auto slm = al_nth(int64_t{1}, own);
    const auto hdm = al_nth(int64_t{2}, own);
    const auto cmpm = al_nth(int64_t{3}, own);
    const auto vs = al_get(cm, v);
    return al_and(
      [&]() -> AlVal {
        if (al_eq(kind, al_sym("term")) && al_has(cmpm, bn)) {
          const auto c = al_get(cmpm, bn);
          const auto rb = al_nth(int64_t{11}, c);
          return al_and(
            xa_be_leaf_rw_r5u64a_bref_ok_p(
              ref,
              cm,
              vs,
              v,
              al_nth(int64_t{9}, c),
              al_and(
                rb,
                [&]() -> AlVal {
                  return (al_eq(al_head(rb), true) && al_equal(al_tail(rb), v));
                }
              )
            ),
            [&]() -> AlVal {
              return xa_be_leaf_rw_r5u64a_bref_ok_p(
                ref,
                cm,
                vs,
                v,
                al_nth(int64_t{10}, c),
                al_and(
                  rb,
                  [&]() -> AlVal {
                    return (al_eq(al_head(rb), al_sym("f")) && al_equal(al_tail(rb), v));
                  }
                )
              );
            }
          );
        } else if (al_has(delm, bn)) {
          return true;
        } else if (al_eq(kind, al_sym("inst")) && al_has(slm, xa_be_leaf_rw_d0(i))) {
          return true;
        } else if (al_eq(kind, al_sym("inst")) && al_equal(op, "l.val.bits")) {
          return xa_be_leaf_rw_r5u64a_w_ok_p(
            ref,
            delm,
            hdm,
            xa_be_leaf_rw_d0(i),
            xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
          );
        } else if (al_eq(kind, al_sym("term"))) {
          return xa_be_leaf_rw_r5u64a_term_ok_p(ref, cm, vs, v, i);
        } else {
          return nullptr;
        }
      }(),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_uses_ok_p(ref, cm, own, v, al_tail(ss));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_w_ok_p(auto ref, auto delm, auto hdm, auto w, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    return al_and(
      al_or(
        al_has(delm, bn),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_equal(op, "l.and"),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7}),
                  [&]() -> AlVal {
                    return al_or(
                      (!(al_is_null(xa_be_leaf_rw_int_guard(ref, w)))),
                      [&]() -> AlVal {
                        return xa_be_leaf_rw_r5u64a_tag_ok_p(
                          ref,
                          delm,
                          hdm,
                          xa_be_leaf_rw_d0(i),
                          xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                        );
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(op, "l.or"),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5u64a_or_ok_p(
                    ref,
                    delm,
                    hdm,
                    xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                  );
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_w_ok_p(ref, delm, hdm, w, al_tail(ss));
      }
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_or_ok_p(auto ref, auto delm, auto hdm, auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else {
    const auto s = al_head(ss);
    const auto bn = al_nth(int64_t{0}, s);
    const auto kind = al_nth(int64_t{1}, s);
    const auto i = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(kind, al_sym("inst")), [&]() { return xa_be_leaf_rw_op(i); }, [&]() { return ""; });
    return al_and(
      al_or(
        al_has(delm, bn),
        [&]() -> AlVal {
          return al_and(
            al_equal(op, "l.and"),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{7}),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_r5u64a_tag_ok_p(
                    ref,
                    delm,
                    hdm,
                    xa_be_leaf_rw_d0(i),
                    xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))
                  );
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r5u64a_or_ok_p(ref, delm, hdm, al_tail(ss));
      }
    );
  }
}

/// Prune `cm` to the greatest closed subset whose producers and consumers are all admitted.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_prune(auto ref, auto an, auto tch, auto cm, auto am) {
  const auto cmps = xa_be_leaf_rw_r5u64a_cmps(ref, an, cm, al_get(ref, "order"), nullptr);
  const auto own = xa_be_leaf_rw_r5u64a_owned(am, al_map_keys(cm), cmps);
  const auto cm1 = xa_be_leaf_rw_r5u64a_keep(ref, an, tch, cm, am, own, al_map_keys(cm), AlMap{});
  if (al_len(cm1) == al_len(cm)) {
    return al_list(cm1, am, cmps);
  } else {
    return xa_be_leaf_rw_r5u64a_prune(ref, an, tch, cm1, am);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_keep(auto ref, auto an, auto tch, auto cm, auto am, auto own, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = al_head(ks);
    const auto prod_ok = [&]() -> AlVal {
      if (al_has(am, v)) {
        return (!(al_is_null(xa_be_leaf_rw_r5u64a_arith(
          ref,
          an,
          tch,
          al_del(cm, v),
          al_nth(int64_t{2}, al_get(am, v))
        ))));
      } else {
        const auto d = xa_be_leaf_rw_def(ref, v);
        const auto b = al_if((al_truthy(d) && al_eq(al_tail(d), al_sym("param"))), [&]() { return xa_be_leaf_rw_blk(ref, al_head(d)); }, [&]() { return nullptr; });
        const auto j = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, int64_t{0}); }, [&]() { return nullptr; });
        return al_and(
          j,
          [&]() -> AlVal {
            return al_eq(xa_be_leaf_rw_r5u64a_pargs_sort(
              ref,
              xa_be_leaf_rw_refs_to(ref, al_head(d)),
              j,
              cm,
              nullptr,
              nullptr
            ), al_get(cm, v));
          }
        );
      }
    }();
    return xa_be_leaf_rw_r5u64a_keep(
      ref,
      an,
      tch,
      cm,
      am,
      own,
      al_tail(ks),
      [&]() -> AlVal {
        if (al_truthy(prod_ok) &&
          al_truthy(xa_be_leaf_rw_r5u64a_uses_ok_p(ref, cm, own, v, xa_be_leaf_rw_sites(ref, v)))) {
          return al_put(acc, v, al_get(cm, v));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_raw(auto ref, auto pfx, auto n, auto kind) {
  if (al_eq(kind, al_sym("raw"))) {
    return al_list(ref, al_list(al_sym("var"), n), nullptr);
  } else if (al_eq(kind, al_sym("uconst"))) {
    return al_list(ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_uconst(ref, n)), nullptr);
  } else if (al_eq(kind, al_sym("sconst"))) {
    return al_list(ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_sconst(ref, n)), nullptr);
  } else {
    const auto fr = xa_be_leaf_rw_freshes(ref, al_list(al_cat(pfx, "_w"), al_cat(pfx, "_u")), nullptr);
    const auto wn = al_nth(int64_t{0}, al_head(fr));
    const auto un = al_nth(int64_t{1}, al_head(fr));
    return al_list(
      al_tail(fr),
      al_list(al_sym("var"), un),
      al_list(
        xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", al_list(al_list(al_sym("var"), n))),
        xa_be_leaf_rw_mk(
          un,
          "i64",
          "l.sar",
          al_list(al_list(al_sym("var"), wn), al_list(al_sym("imm-i"), int64_t{3}))
        )
      )
    );
  }
}

/// Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_apply_cmps(auto ref, auto cm, auto cmps) {
  if (al_is_null(cmps)) {
    return ref;
  } else {
    const auto c = al_head(cmps);
    const auto lop = al_nth(int64_t{1}, c);
    const auto hn = al_nth(int64_t{2}, c);
    const auto fn = al_nth(int64_t{3}, c);
    const auto cn = al_nth(int64_t{4}, c);
    const auto a = al_nth(int64_t{5}, c);
    const auto b = al_nth(int64_t{6}, c);
    const auto ak = al_nth(int64_t{7}, c);
    const auto bk = al_nth(int64_t{8}, c);
    const auto tr0 = al_nth(int64_t{9}, c);
    const auto fr0 = al_nth(int64_t{10}, c);
    const auto rb = al_nth(int64_t{11}, c);
    const auto hb = xa_be_leaf_rw_blk(ref, hn);
    if (al_is_null(hb)) {
      return xa_be_leaf_rw_r5u64a_apply_cmps(ref, cm, al_tail(cmps));
    } else {
      const auto ra = xa_be_leaf_rw_r5u64a_raw(ref, al_cat(hn, "_ca"), a, ak);
      const auto rb0 = xa_be_leaf_rw_r5u64a_raw(al_nth(int64_t{0}, ra), al_cat(hn, "_cb"), b, bk);
      const auto fr1 = xa_be_leaf_rw_fresh(al_nth(int64_t{0}, rb0), al_cat(hn, "_cc"));
      const auto cnm = al_head(fr1);
      const auto r0 = al_tail(fr1);
      const auto is = xa_append_fast(
        al_nth(int64_t{2}, ra),
        xa_append_fast(
          al_nth(int64_t{2}, rb0),
          al_list(
            xa_be_leaf_rw_mk(
              cnm,
              "b1",
              lop,
              al_list(al_nth(int64_t{1}, ra), al_nth(int64_t{1}, rb0))
            )
          )
        )
      );
      const auto tr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(
        r0,
        cm,
        hn,
        tr0,
        al_if((al_truthy(rb) && al_eq(al_head(rb), true)), [&]() { return al_tail(rb); }, [&]() { return nullptr; })
      );
      const auto fr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(
        al_head(tr_rb),
        cm,
        hn,
        fr0,
        al_if((al_truthy(rb) && al_eq(al_head(rb), al_sym("f"))), [&]() { return al_tail(rb); }, [&]() { return nullptr; })
      );
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_head(fr_rb),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), is),
          xa_air_mk_term(
            "br",
            al_list(al_list(al_sym("var"), cnm), al_tail(tr_rb), al_tail(fr_rb)),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      const auto r2 = xa_be_leaf_rw_rm_blks(r1, al_list(fn, cn));
      return xa_be_leaf_rw_r5u64a_apply_cmps(r2, cm, al_tail(cmps));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_maybe_rebox(auto ref, auto cm, auto hn, auto bref, auto uv) {
  const auto tb = al_if(al_truthy(uv), [&]() { return xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, bref)); }, [&]() { return nullptr; });
  const auto ps = al_if(al_truthy(tb), [&]() { return xa_be_leaf_rb_params(tb); }, [&]() { return nullptr; });
  if (al_is_null(uv) ||
    (!(al_truthy(xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, al_nth(int64_t{2}, bref), ps, uv))))) {
    return al_cons(ref, bref);
  } else {
    const auto fr = xa_be_leaf_rw_freshes(
      ref,
      al_list(al_cat(hn, "_rbx"), al_cat(hn, "_rbs"), al_cat(hn, "_rbf")),
      nullptr
    );
    const auto rbn = al_nth(int64_t{0}, al_head(fr));
    const auto sh = al_nth(int64_t{1}, al_head(fr));
    const auto fx = al_nth(int64_t{2}, al_head(fr));
    const auto nargs = xa_be_leaf_rw_r5u64a_subst_as(
      cm,
      al_nth(int64_t{2}, bref),
      ps,
      uv,
      al_list(al_sym("var"), fx),
      nullptr
    );
    const auto rblk = xa_be_leaf_rb_mk(
      rbn,
      nullptr,
      al_list(
        xa_be_leaf_rw_mk(
          sh,
          "i64",
          "l.shl",
          al_list(al_list(al_sym("var"), uv), al_list(al_sym("imm-i"), int64_t{3}))
        ),
        xa_be_leaf_rw_mk(fx, "val", "l.fix.word", al_list(al_list(al_sym("var"), sh)))
      ),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, bref), nargs)),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto r1 = xa_be_leaf_rw_log(
      xa_be_leaf_rw_add_blk(al_tail(fr), hn, rblk),
      al_list(al_sym("r6ok"), rbn)
    );
    return al_cons(r1, al_list(al_sym("blk-ref"), rbn, nullptr));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_needs_rebox_p(auto cm, auto as, auto ps, auto v) {
  if (al_is_null(as) || al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(as), v)) &&
    (!(al_has(cm, xa_air_v_param_name(al_head(ps)))))) {
    return true;
  } else {
    return xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, al_tail(as), al_tail(ps), v);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_subst_as(auto cm, auto as, auto ps, auto v, auto rep, auto acc) {
  if (al_is_null(as) || al_is_null(ps)) {
    return xa_rev_prepend(acc, as);
  } else {
    const auto hit = al_and(
      xa_be_leaf_rw_var_p(al_head(as), v),
      [&]() -> AlVal {
        return (!(al_has(cm, xa_air_v_param_name(al_head(ps)))));
      }
    );
    return xa_be_leaf_rw_r5u64a_subst_as(
      cm,
      al_tail(as),
      al_tail(ps),
      v,
      rep,
      al_cons(al_if(al_truthy(hit), [&]() { return rep; }, [&]() { return al_head(as); }), acc)
    );
  }
}

/// Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_apply_ar(auto ref, auto cm, auto am, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto d = al_get(am, al_head(ks));
    if (al_is_null(d)) {
      return xa_be_leaf_rw_r5u64a_apply_ar(ref, cm, am, al_tail(ks));
    } else {
      return xa_be_leaf_rw_r5u64a_apply_ar(
        xa_be_leaf_rw_r5u64a_one_ar(ref, cm, d),
        cm,
        am,
        al_tail(ks)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_one_ar(auto ref, auto cm, auto d) {
  const auto kind = al_nth(int64_t{0}, d);
  const auto hn = al_nth(int64_t{2}, d);
  const auto jn = al_nth(int64_t{3}, d);
  const auto jp = al_nth(int64_t{4}, d);
  const auto dead = al_nth(int64_t{5}, d);
  const auto a = al_nth(int64_t{6}, d);
  const auto b = al_nth(int64_t{7}, d);
  const auto ex = al_nth(int64_t{8}, d);
  const auto hb = xa_be_leaf_rw_blk(ref, hn);
  if (al_is_null(hb)) {
    return ref;
  } else if (al_eq(kind, al_sym("sl-udiv")) ||
    al_eq(kind, al_sym("sl-usub")) ||
    al_eq(kind, al_sym("sl-sadd"))) {
    return xa_be_leaf_rw_r5u64a_one_sl(ref, cm, kind, hn, jn, jp, a, b, ex, hb);
  } else if (al_eq(kind, al_sym("udiv"))) {
    const auto bk = al_head(ex);
    const auto need_g = al_tail(ex);
    const auto ra = xa_be_leaf_rw_r5u64a_raw(
      ref,
      al_cat(hn, "_da"),
      a,
      (al_has(cm, a) ? al_sym("raw") : al_sym("uconst"))
    );
    const auto rb = xa_be_leaf_rw_r5u64a_raw(
      al_nth(int64_t{0}, ra),
      al_cat(hn, "_db"),
      b,
      (al_eq(bk, al_sym("u")) ? al_sym("raw") : al_sym("fx"))
    );
    if (!al_truthy(need_g)) {
      const auto fr = xa_be_leaf_rw_fresh(al_nth(int64_t{0}, rb), al_cat(hn, "_dv"));
      const auto dn = al_head(fr);
      const auto is = xa_append_fast(
        al_nth(int64_t{2}, ra),
        xa_append_fast(
          al_nth(int64_t{2}, rb),
          al_list(
            xa_be_leaf_rw_mk(
              dn,
              "i64",
              "l.udiv",
              al_list(al_nth(int64_t{1}, ra), al_nth(int64_t{1}, rb))
            )
          )
        )
      );
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_tail(fr),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), is),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), dn)))),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      return xa_be_leaf_rw_log(
        xa_be_leaf_rw_rm_blks(r1, dead),
        al_list(al_sym("r5u64add"), hn, dn, "l.udiv", al_sym("add"))
      );
    } else {
      const auto fr = xa_be_leaf_rw_freshes(
        al_nth(int64_t{0}, rb),
        al_list(al_cat(hn, "_dc"), al_cat(hn, "_dv"), al_cat(hn, "_dok"), al_cat(hn, "_dbl")),
        nullptr
      );
      const auto dc = al_nth(int64_t{0}, al_head(fr));
      const auto dn = al_nth(int64_t{1}, al_head(fr));
      const auto okn = al_nth(int64_t{2}, al_head(fr));
      const auto bln = al_nth(int64_t{3}, al_head(fr));
      const auto his = xa_append_fast(
        al_nth(int64_t{2}, ra),
        xa_append_fast(
          al_nth(int64_t{2}, rb),
          al_list(
            xa_be_leaf_rw_mk(
              dc,
              "b1",
              (al_eq(bk, al_sym("u")) ? "l.ne" : "l.gt"),
              al_list(al_nth(int64_t{1}, rb), al_list(al_sym("imm-i"), int64_t{0}))
            )
          )
        )
      );
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_tail(fr),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), his),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), dc),
              al_list(al_sym("blk-ref"), okn, nullptr),
              al_list(al_sym("blk-ref"), bln, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      const auto okb = xa_be_leaf_rb_mk(
        okn,
        nullptr,
        al_list(
          xa_be_leaf_rw_mk(
            dn,
            "i64",
            "l.udiv",
            al_list(al_nth(int64_t{1}, ra), al_nth(int64_t{1}, rb))
          )
        ),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), dn)))),
          nullptr,
          nullptr
        ),
        nullptr
      );
      const auto blb = xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"));
      const auto r2 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_add_blk(
          xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), al_list(al_sym("r6ok"), okn)),
          okn,
          blb
        ),
        al_list(al_sym("r8"), bln)
      );
      return xa_be_leaf_rw_log(
        xa_be_leaf_rw_rm_blks(r2, dead),
        al_list(al_sym("r5u64add"), okn, dn, "l.udiv", al_sym("add"))
      );
    }
  } else if (al_eq(kind, al_sym("usub"))) {
    const auto ra = xa_be_leaf_rw_r5u64a_raw(ref, al_cat(hn, "_sa"), a, al_sym("fx"));
    const auto fr = xa_be_leaf_rw_fresh(al_nth(int64_t{0}, ra), al_cat(hn, "_sb"));
    const auto dn = al_head(fr);
    const auto is = xa_append_fast(
      al_nth(int64_t{2}, ra),
      al_list(
        xa_be_leaf_rw_mk(
          dn,
          "i64",
          "l.sub",
          al_list(al_nth(int64_t{1}, ra), xa_be_leaf_rw_r5u64a_imm(ex))
        )
      )
    );
    const auto r1 = xa_be_leaf_rw_put_blk(
      al_tail(fr),
      xa_be_leaf_rb_mk(
        hn,
        xa_be_leaf_rb_params(hb),
        xa_append_fast(xa_be_leaf_rb_insts(hb), is),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), dn)))),
          nullptr,
          nullptr
        ),
        xa_be_leaf_rb_attrs(hb)
      )
    );
    return xa_be_leaf_rw_rm_blks(r1, dead);
  } else if (al_eq(kind, al_sym("sadd"))) {
    const auto fr = xa_be_leaf_rw_fresh(ref, al_cat(hn, "_ad"));
    const auto dn = al_head(fr);
    const auto is = al_list(
      xa_be_leaf_rw_mk(
        dn,
        "i64",
        "l.add",
        al_list(xa_be_leaf_rw_r5u64a_imm(ex), al_list(al_sym("var"), a))
      )
    );
    const auto r1 = xa_be_leaf_rw_put_blk(
      al_tail(fr),
      xa_be_leaf_rb_mk(
        hn,
        xa_be_leaf_rb_params(hb),
        xa_append_fast(xa_be_leaf_rb_insts(hb), is),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), dn)))),
          nullptr,
          nullptr
        ),
        xa_be_leaf_rb_attrs(hb)
      )
    );
    return xa_be_leaf_rw_rm_blks(r1, dead);
  } else if (al_eq(kind, al_sym("umul"))) {
    const auto rb = xa_be_leaf_rw_r5u64a_raw(ref, al_cat(hn, "_mb"), b, al_sym("fx"));
    const auto fr = xa_be_leaf_rw_freshes(
      al_nth(int64_t{0}, rb),
      al_list(
        al_cat(hn, "_mh"),
        al_cat(hn, "_mc"),
        al_cat(hn, "_mg"),
        al_cat(hn, "_mp"),
        al_cat(hn, "_mok1"),
        al_cat(hn, "_mok"),
        al_cat(hn, "_mbl")
      ),
      nullptr
    );
    const auto mh = al_nth(int64_t{0}, al_head(fr));
    const auto mc = al_nth(int64_t{1}, al_head(fr));
    const auto mg = al_nth(int64_t{2}, al_head(fr));
    const auto mp = al_nth(int64_t{3}, al_head(fr));
    const auto ok1 = al_nth(int64_t{4}, al_head(fr));
    const auto okn = al_nth(int64_t{5}, al_head(fr));
    const auto bln = al_nth(int64_t{6}, al_head(fr));
    const auto blb = xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"));
    const auto okb = xa_be_leaf_rb_mk(
      okn,
      nullptr,
      al_list(
        xa_be_leaf_rw_mk(
          mp,
          "i64",
          "l.mul",
          al_list(al_list(al_sym("var"), a), al_nth(int64_t{1}, rb))
        )
      ),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), mp)))),
        nullptr,
        nullptr
      ),
      nullptr
    );
    if (al_eq(ex, al_sym("chk"))) {
      const auto his = xa_append_fast(
        al_nth(int64_t{2}, rb),
        al_list(
          xa_be_leaf_rw_mk(
            mg,
            "b1",
            "l.ge",
            al_list(al_nth(int64_t{1}, rb), al_list(al_sym("imm-i"), int64_t{0}))
          )
        )
      );
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_tail(fr),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), his),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), mg),
              al_list(al_sym("blk-ref"), ok1, nullptr),
              al_list(al_sym("blk-ref"), bln, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      const auto o1b = xa_be_leaf_rb_mk(
        ok1,
        nullptr,
        al_list(
          xa_be_leaf_rw_mk(
            mh,
            "i64",
            "l.umulh",
            al_list(al_list(al_sym("var"), a), al_nth(int64_t{1}, rb))
          ),
          xa_be_leaf_rw_mk(
            mc,
            "b1",
            "l.eq",
            al_list(al_list(al_sym("var"), mh), al_list(al_sym("imm-i"), int64_t{0}))
          )
        ),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), mc),
            al_list(al_sym("blk-ref"), okn, nullptr),
            al_list(al_sym("blk-ref"), bln, nullptr)
          ),
          nullptr,
          nullptr
        ),
        nullptr
      );
      const auto r2 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_add_blk(
          xa_be_leaf_rw_log(
            xa_be_leaf_rw_add_blk(
              xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, o1b), al_list(al_sym("r6ok"), ok1)),
              ok1,
              okb
            ),
            al_list(al_sym("r6ok"), okn)
          ),
          okn,
          blb
        ),
        al_list(al_sym("r8"), bln)
      );
      return xa_be_leaf_rw_rm_blks(r2, dead);
    } else {
      const auto his = xa_append_fast(
        al_nth(int64_t{2}, rb),
        al_list(
          xa_be_leaf_rw_mk(
            mh,
            "i64",
            "l.umulh",
            al_list(al_list(al_sym("var"), a), al_nth(int64_t{1}, rb))
          ),
          xa_be_leaf_rw_mk(
            mc,
            "b1",
            "l.eq",
            al_list(al_list(al_sym("var"), mh), al_list(al_sym("imm-i"), int64_t{0}))
          )
        )
      );
      const auto r1 = xa_be_leaf_rw_put_blk(
        al_tail(fr),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(xa_be_leaf_rb_insts(hb), his),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), mc),
              al_list(al_sym("blk-ref"), okn, nullptr),
              al_list(al_sym("blk-ref"), bln, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_be_leaf_rb_attrs(hb)
        )
      );
      const auto r2 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_add_blk(
          xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), al_list(al_sym("r6ok"), okn)),
          okn,
          blb
        ),
        al_list(al_sym("r8"), bln)
      );
      return xa_be_leaf_rw_rm_blks(r2, dead);
    }
  } else if (al_eq(kind, al_sym("ssub1"))) {
    const auto fr = xa_be_leaf_rw_freshes(
      ref,
      al_list(al_cat(hn, "_sd"), al_cat(hn, "_so"), al_cat(hn, "_sok"), al_cat(hn, "_sbl")),
      nullptr
    );
    const auto sd = al_nth(int64_t{0}, al_head(fr));
    const auto so = al_nth(int64_t{1}, al_head(fr));
    const auto okn = al_nth(int64_t{2}, al_head(fr));
    const auto bln = al_nth(int64_t{3}, al_head(fr));
    const auto oi = xa_air_mk_inst(
      al_list(al_list(sd, "i64"), al_list(so, "b1")),
      "l.sub.ovf",
      al_list(al_list(al_sym("var"), a), al_list(al_sym("imm-i"), int64_t{1})),
      nullptr,
      nullptr,
      nullptr
    );
    const auto r1 = xa_be_leaf_rw_put_blk(
      al_tail(fr),
      xa_be_leaf_rb_mk(
        hn,
        xa_be_leaf_rb_params(hb),
        xa_append_fast(xa_be_leaf_rb_insts(hb), al_list(oi)),
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), so),
            al_list(al_sym("blk-ref"), bln, nullptr),
            al_list(al_sym("blk-ref"), okn, nullptr)
          ),
          nullptr,
          nullptr
        ),
        xa_be_leaf_rb_attrs(hb)
      )
    );
    const auto okb = xa_be_leaf_rb_mk(
      okn,
      nullptr,
      nullptr,
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jn, al_list(al_list(al_sym("var"), sd)))),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto blb = xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"));
    const auto r2 = xa_be_leaf_rw_log(
      xa_be_leaf_rw_add_blk(
        xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), al_list(al_sym("r6ok"), okn)),
        okn,
        blb
      ),
      al_list(al_sym("r8"), bln)
    );
    return xa_be_leaf_rw_rm_blks(r2, dead);
  } else {
    return ref;
  }
}

/// Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
/// replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_one_sl(auto ref, auto cm, auto kind, [[maybe_unused]] auto _hn, auto call_i, auto jp, auto a, auto b, auto ex, [[maybe_unused]] auto _hb) {
  const auto df = xa_be_leaf_rw_def(ref, jp);
  const auto hn = al_if((al_truthy(df) && (!(al_eq(al_tail(df), al_sym("param"))))), [&]() { return al_head(df); }, [&]() { return nullptr; });
  const auto hb = al_if(al_truthy(hn), [&]() { return xa_be_leaf_rw_blk(ref, hn); }, [&]() { return nullptr; });
  const auto sp = al_if(al_truthy(hb), [&]() { return xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(hb), call_i, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(sp)) {
    return ref;
  } else {
    const auto pre = al_head(sp);
    const auto post = al_tail(al_tail(sp));
    if (al_eq(kind, al_sym("sl-usub"))) {
      const auto r0 = xa_be_leaf_rw_log(ref, al_list(al_sym("r5u64a"), hn, jp, "call.rt"));
      const auto ra = xa_be_leaf_rw_r5u64a_raw(r0, al_cat(hn, "_sa"), a, al_sym("fx"));
      const auto ni = xa_be_leaf_rw_mk(
        jp,
        "i64",
        "l.sub",
        al_list(al_nth(int64_t{1}, ra), xa_be_leaf_rw_r5u64a_imm(ex))
      );
      return xa_be_leaf_rw_put_blk(
        al_nth(int64_t{0}, ra),
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(pre, xa_append_fast(al_nth(int64_t{2}, ra), al_cons(ni, post))),
          xa_be_leaf_rb_term(hb),
          xa_be_leaf_rb_attrs(hb)
        )
      );
    } else if (al_eq(kind, al_sym("sl-sadd"))) {
      const auto r0 = xa_be_leaf_rw_log(ref, al_list(al_sym("r5u64a"), hn, jp, "call.rt"));
      const auto ni = xa_be_leaf_rw_mk(
        jp,
        "i64",
        "l.add",
        al_list(xa_be_leaf_rw_r5u64a_imm(ex), al_list(al_sym("var"), a))
      );
      return xa_be_leaf_rw_put_blk(
        r0,
        xa_be_leaf_rb_mk(
          hn,
          xa_be_leaf_rb_params(hb),
          xa_append_fast(pre, al_cons(ni, post)),
          xa_be_leaf_rb_term(hb),
          xa_be_leaf_rb_attrs(hb)
        )
      );
    } else if (al_eq(kind, al_sym("sl-udiv"))) {
      const auto bk = al_head(ex);
      const auto need_g = al_tail(ex);
      const auto ra = xa_be_leaf_rw_r5u64a_raw(
        ref,
        al_cat(hn, "_da"),
        a,
        (al_has(cm, a) ? al_sym("raw") : al_sym("uconst"))
      );
      const auto rb = xa_be_leaf_rw_r5u64a_raw(
        al_nth(int64_t{0}, ra),
        al_cat(hn, "_db"),
        b,
        (al_eq(bk, al_sym("u")) ? al_sym("raw") : al_sym("fx"))
      );
      const auto ni = xa_be_leaf_rw_mk(
        jp,
        "i64",
        "l.udiv",
        al_list(al_nth(int64_t{1}, ra), al_nth(int64_t{1}, rb))
      );
      if (!al_truthy(need_g)) {
        return xa_be_leaf_rw_log(
          xa_be_leaf_rw_log(
            xa_be_leaf_rw_put_blk(
              al_nth(int64_t{0}, rb),
              xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(
                  pre,
                  xa_append_fast(
                    al_nth(int64_t{2}, ra),
                    xa_append_fast(al_nth(int64_t{2}, rb), al_cons(ni, post))
                  )
                ),
                xa_be_leaf_rb_term(hb),
                xa_be_leaf_rb_attrs(hb)
              )
            ),
            al_list(al_sym("r5u64a"), hn, jp, "call.rt")
          ),
          al_list(al_sym("r5u64add"), hn, jp, "l.udiv", al_sym("add"))
        );
      } else {
        const auto fr = xa_be_leaf_rw_freshes(
          al_nth(int64_t{0}, rb),
          al_list(al_cat(hn, "_dc"), al_cat(hn, "_dok"), al_cat(hn, "_dbl")),
          nullptr
        );
        const auto dc = al_nth(int64_t{0}, al_head(fr));
        const auto okn = al_nth(int64_t{1}, al_head(fr));
        const auto bln = al_nth(int64_t{2}, al_head(fr));
        const auto his = xa_append_fast(
          pre,
          xa_append_fast(
            al_nth(int64_t{2}, ra),
            xa_append_fast(
              al_nth(int64_t{2}, rb),
              al_list(
                xa_be_leaf_rw_mk(
                  dc,
                  "b1",
                  (al_eq(bk, al_sym("u")) ? "l.ne" : "l.gt"),
                  al_list(al_nth(int64_t{1}, rb), al_list(al_sym("imm-i"), int64_t{0}))
                )
              )
            )
          )
        );
        const auto r1 = xa_be_leaf_rw_put_blk(
          al_tail(fr),
          xa_be_leaf_rb_mk(
            hn,
            xa_be_leaf_rb_params(hb),
            his,
            xa_air_mk_term(
              "br",
              al_list(
                al_list(al_sym("var"), dc),
                al_list(al_sym("blk-ref"), okn, nullptr),
                al_list(al_sym("blk-ref"), bln, nullptr)
              ),
              nullptr,
              nullptr
            ),
            xa_be_leaf_rb_attrs(hb)
          )
        );
        const auto okb = xa_be_leaf_rb_mk(okn, nullptr, al_cons(ni, post), xa_be_leaf_rb_term(hb), nullptr);
        const auto blb = xa_be_leaf_rb_mk(bln, nullptr, nullptr, xa_be_leaf_rw_bail_term(), al_list("cold"));
        const auto r2 = xa_be_leaf_rw_log(
          xa_be_leaf_rw_add_blk(xa_be_leaf_rw_add_blk(r1, hn, okb), okn, blb),
          al_list(al_sym("r9g"), hn, okn, bln, jp)
        );
        return xa_be_leaf_rw_log(
          xa_be_leaf_rw_log(r2, al_list(al_sym("r5u64a"), okn, jp, "call.rt")),
          al_list(al_sym("r5u64add"), okn, jp, "l.udiv", al_sym("add"))
        );
      }
    } else {
      return ref;
    }
  }
}

/// Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_edges(auto ref, auto cm, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    const auto bn = al_head(ns);
    const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn));
    const auto ntm = xa_air_mk_term(
      xa_air_term_op(tm),
      xa_be_leaf_rw_r5u64a_eops(ref, cm, xa_air_term_args(tm), nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    return xa_be_leaf_rw_r5u64a_edges(xa_be_leaf_rw_set_term(ref, bn, ntm), cm, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eops(auto ref, auto cm, auto os, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    const auto b = xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(os)));
    return xa_be_leaf_rw_r5u64a_eops(
      ref,
      cm,
      al_tail(os),
      al_cons(al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, al_head(os)),
        xa_be_leaf_rw_r5u64a_eargs(
          ref,
          cm,
          al_nth(int64_t{2}, al_head(os)),
          xa_be_leaf_rb_params(b),
          nullptr
        )
      ), acc)
    );
  } else {
    return xa_be_leaf_rw_r5u64a_eops(ref, cm, al_tail(os), al_cons(al_head(os), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_eargs(auto ref, auto cm, auto as, auto ps, auto acc) {
  if (al_is_null(as) || al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(as);
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto vn = al_if(al_has(cm, pn), [&]() { return xa_be_leaf_rw_vname(a); }, [&]() { return nullptr; });
    const auto bv = al_if((al_truthy(vn) && (!(al_has(cm, vn)))), [&]() { return xa_be_leaf_rw_r5u64a_big(ref, vn); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_r5u64a_eargs(
      ref,
      cm,
      al_tail(as),
      al_tail(ps),
      al_cons(al_if(al_truthy(bv), [&]() { return xa_be_leaf_rw_r5u64a_imm(bv); }, [&]() { return a; }), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_retype(auto ref, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto d = xa_be_leaf_rw_def(ref, al_head(ks));
    return xa_be_leaf_rw_r5u64a_retype(
      al_if((al_truthy(d) && al_eq(al_tail(d), al_sym("param"))), [&]() { return xa_be_leaf_rw_retype_param(ref, al_head(ks), "i64"); }, [&]() { return ref; }),
      al_tail(ks)
    );
  }
}

/// Fold exempt `int` guards on every `v` in `ks`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_guards(auto ref, auto ks) {
  if (al_is_null(ks)) {
    return ref;
  } else {
    const auto ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref, al_head(ks)), nullptr);
    const auto gs = xa_be_leaf_rw_r5u64_guards(ref, ws, nullptr);
    return xa_be_leaf_rw_r5u64a_guards(xa_be_leaf_rw_fold_guards(ref, gs), al_tail(ks));
  }
}

/// Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_sweep(auto ref, auto ks) {
  const auto ws = xa_be_leaf_rw_r5u64a_all_words(ref, ks, nullptr);
  const auto ors = xa_be_leaf_rw_r5u64a_op_uses(ref, ws, "l.or", nullptr);
  const auto ands = xa_be_leaf_rw_r5u64a_op_uses(ref, xa_append_fast(ors, ws), "l.and", nullptr);
  const auto eqs = xa_be_leaf_rw_r5u64a_op_uses(ref, ands, "l.eq", nullptr);
  return xa_be_leaf_rw_sweep(
    ref,
    xa_append_fast(eqs, xa_append_fast(ands, xa_append_fast(ors, ws)))
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_all_words(auto ref, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_leaf_rw_r5u64a_all_words(
      ref,
      al_tail(ks),
      xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref, al_head(ks)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_op_uses(auto ref, auto vs, auto op, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_r5u64a_op_uses(
      ref,
      al_tail(vs),
      op,
      xa_be_leaf_rw_r5u64a_ou_ss(xa_be_leaf_rw_sites(ref, al_head(vs)), op, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_ou_ss(auto ss, auto op, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), op)) {
    const auto d = xa_be_leaf_rw_d0(al_nth(int64_t{2}, al_head(ss)));
    return xa_be_leaf_rw_r5u64a_ou_ss(
      al_tail(ss),
      op,
      al_if(al_truthy(al_member(d, acc)), [&]() { return acc; }, [&]() { return al_cons(d, acc); })
    );
  } else {
    return xa_be_leaf_rw_r5u64a_ou_ss(al_tail(ss), op, acc);
  }
}

/// True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bails_ok_p(auto ref) {
  const auto rt = xa_be_leaf_rw_touched_res(xa_be_leaf_rw_dirty(ref));
  const auto r1 = al_head(rt);
  const auto tch = al_tail(rt);
  return xa_be_leaf_rw_r5u64a_bo_ns(r1, al_get(r1, "order"), tch);
}

[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a_bo_ns(auto ref, auto ns, auto tch) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns))))) &&
    al_has(tch, al_head(ns))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_r5u64a_bo_ns(ref, al_tail(ns), tch);
  }
}

/// (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
/// `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
/// to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
[[nodiscard]] AlVal xa_be_leaf_rw_r5u64a(auto ref) {
  if (al_len(al_get(ref, "bigs")) == int64_t{0}) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    if (al_eq(an, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto rt = xa_be_leaf_rw_touched_res(ref1);
      const auto ref2 = al_head(rt);
      const auto tch = al_tail(rt);
      const auto gr = xa_be_leaf_rw_r5u64a_grow(ref2, an, tch, AlMap{}, AlMap{});
      const auto pr = al_if((al_len(al_head(gr)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_r5u64a_prune(ref2, an, tch, al_head(gr), al_tail(gr)); });
      const auto cm = al_if(al_truthy(pr), [&]() { return al_nth(int64_t{0}, pr); }, [&]() { return AlMap{}; });
      const auto am = al_if(al_truthy(pr), [&]() { return al_nth(int64_t{1}, pr); }, [&]() { return AlMap{}; });
      const auto cmps = al_if(al_truthy(pr), [&]() { return al_nth(int64_t{2}, pr); }, [&]() { return nullptr; });
      if (al_len(cm) == int64_t{0}) {
        return al_sym("fail");
      } else {
        const auto ks = al_map_keys(cm);
        const auto r1 = xa_be_leaf_rw_r5u64a_guards(ref2, ks);
        const auto r2 = xa_be_leaf_rw_r5u64a_apply_cmps(r1, cm, cmps);
        const auto r3 = xa_be_leaf_rw_r5u64a_apply_ar(r2, cm, am, ks);
        const auto r4 = xa_be_leaf_rw_r5u64a_edges(r3, cm, al_get(r3, "order"));
        const auto r5 = xa_be_leaf_rw_r5u64a_retype(r4, ks);
        const auto r6 = xa_be_leaf_rw_r5u64a_sweep(r5, ks);
        if ((!(al_truthy(xa_be_leaf_rw_closure_empty_p(r6, ks)))) ||
          ((!al_truthy(xa_be_leaf_rw_r5u64a_bails_ok_p(r6))) &&
            al_truthy(xa_be_leaf_ub_has_mem_op_p(r6, al_get(r6, "order"))))) {
          return al_sym("fail");
        } else {
          return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r6, al_list(al_sym("r5u64a"), ks)));
        }
      }
    }
  }
}

/// Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
/// edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_closure(auto ref, auto pset, auto qs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    const auto r = xa_be_leaf_rw_ptr_q(ref, pset, al_head(qs), xa_be_leaf_rw_sites(ref, al_head(qs)), acc);
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_ptr_closure(ref, pset, al_tail(qs), r);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_ptr_q(auto ref, auto pset, auto q, auto ss, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset))) {
      return xa_be_leaf_rw_ptr_q(ref, pset, q, al_tail(ss), acc);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      (xa_list_len(xa_air_inst_args(ins)) == int64_t{1}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), q)) &&
      al_equal(xa_be_leaf_rw_dty(ins), "i64")) {
      return xa_be_leaf_rw_ptr_q(
        ref,
        pset,
        q,
        al_tail(ss),
        al_cons(al_cons(al_nth(int64_t{0}, s), ins), acc)
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`.
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_words(auto ref, auto ws) {
  if (al_is_null(ws)) {
    return ref;
  } else {
    const auto bn = al_head(al_head(ws));
    const auto ins = al_tail(al_head(ws));
    const auto ni = xa_air_mk_inst(
      xa_air_inst_dsts(ins),
      "l.shl",
      al_list(xa_be_leaf_rw_arg(ins, int64_t{0}), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      xa_air_inst_src(ins),
      nullptr
    );
    return xa_be_leaf_rw_ptr_words(xa_be_leaf_rw_repl_inst(ref, bn, ins, ni), al_tail(ws));
  }
}

/// True when every name of qs is a block or function parameter of type `val`.
[[nodiscard]] AlVal xa_be_leaf_rw_val_params_p(auto ref, auto qs) {
  if (al_is_null(qs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = xa_be_leaf_rw_def(ref, al_head(qs));
    const auto b = al_if((al_is_pair(d) && al_eq(al_tail(d), al_sym("param"))), [&]() { return xa_be_leaf_rw_blk(ref, al_head(d)); }, [&]() { return nullptr; });
    const auto p = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(b), al_head(qs)); }, [&]() { return nullptr; });
    return al_and(p, [&]() -> AlVal { return al_equal(al_str(xa_air_v_param_type(p)), "val"); });
  }())) {
    return xa_be_leaf_rw_val_params_p(ref, al_tail(qs));
  } else {
    return nullptr;
  }
}

/// Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
/// or `(l.sar w (i 3))`.
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_deref_p(auto ref, auto ws) {
  if (al_is_null(ws)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_untag3_p(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(al_tail(al_head(ws))))))) {
    return true;
  } else {
    return xa_be_leaf_rw_ptr_deref_p(ref, al_tail(ws));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_untag3_p(auto ss) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_and(
          (al_equal(xa_be_leaf_rw_op(i), "l.shr") || al_equal(xa_be_leaf_rw_op(i), "l.sar")),
          [&]() -> AlVal {
            return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{3});
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_leaf_rw_untag3_p(al_tail(ss));
  }
}

/// Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
/// immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
/// tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
[[nodiscard]] AlVal xa_be_leaf_rw_ptr_free_p(auto ref, auto ws) {
  if (al_is_null(ws)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_ptr_free_ss(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(al_tail(al_head(ws))))))) {
    return xa_be_leaf_rw_ptr_free_p(ref, al_tail(ws));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_ptr_free_ss(auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_or(
          al_and(
            (al_equal(xa_be_leaf_rw_op(i), "l.shr") || al_equal(xa_be_leaf_rw_op(i), "l.sar")),
            [&]() -> AlVal {
              return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), int64_t{3});
            }
          ),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(i)),
              [&]() -> AlVal {
                return al_or(
                  xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, int64_t{0})),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, int64_t{1}));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_ptr_free_ss(al_tail(ss));
  } else {
    return nullptr;
  }
}

/// (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
/// its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
/// parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
/// carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
/// profitability filters, fails the transaction.
[[nodiscard]] AlVal xa_be_leaf_rw_r11_ptr(auto ref, auto pn) {
  const auto tg = al_get(al_get(ref, "tags"), pn);
  const auto pset = al_if((al_equal(tg, "tagged-56-ptr") && al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn))), [&]() { return xa_be_leaf_rw_pass_closure(ref, al_list(pn)); }, [&]() { return nullptr; });
  const auto ws = al_if((al_truthy(pset) && al_truthy(xa_be_leaf_rw_val_params_p(ref, pset))), [&]() { return xa_be_leaf_rw_ptr_closure(ref, pset, pset, nullptr); }, [&]() { return al_sym("fail"); });
  if (al_eq(ws, al_sym("fail")) ||
    (!(al_truthy(xa_be_leaf_rw_ptr_deref_p(ref, ws)) ||
      al_truthy(xa_be_leaf_rw_ptr_free_p(ref, ws))))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_ptr_words(ref, ws), pset, "i64");
    if (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(
        xa_be_leaf_rw_log(
          al_put(r1, "tags", al_put(al_get(r1, "tags"), pn, "raw-ptr56")),
          al_list(al_sym("r11"), pn, "raw-ptr56")
        )
      );
    }
  }
}

/// `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
/// and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
[[nodiscard]] AlVal xa_be_leaf_rw_shift_src(auto ref, auto w, auto op, auto amax) {
  const auto i = xa_be_leaf_rw_dop(ref, w, op);
  const auto k = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_arg(i, int64_t{1}); }, [&]() { return nullptr; });
  const auto x = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{0})); }, [&]() { return nullptr; });
  if (al_truthy(x) &&
    (xa_list_len(xa_air_inst_args(i)) == int64_t{2}) &&
    al_equal(xa_be_leaf_rw_dty(i), "i64") &&
    al_equal(xa_be_leaf_rw_ty(ref, x), "i64") &&
    al_is_pair(k) &&
    al_eq(al_head(k), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, k)) &&
    (al_nth(int64_t{1}, k) >= int64_t{1}) &&
    (al_nth(int64_t{1}, k) <= amax)) {
    return al_cons(x, al_nth(int64_t{1}, k));
  } else {
    return nullptr;
  }
}

/// `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_shl_src(auto ref, auto w) {
  return xa_be_leaf_rw_shift_src(ref, w, "l.shl", int64_t{62});
}

/// `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_sar_src(auto ref, auto w) {
  return xa_be_leaf_rw_shift_src(ref, w, "l.sar", int64_t{3});
}

/// Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_imm_s(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return al_head(xa_be_leaf_iv_word(al_nth(int64_t{1}, o)));
  } else {
    return nullptr;
  }
}

/// Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_shamt(auto o) {
  if (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, o)) &&
    (al_nth(int64_t{1}, o) >= int64_t{1}) &&
    (al_nth(int64_t{1}, o) <= int64_t{63})) {
    return al_nth(int64_t{1}, o);
  } else {
    return nullptr;
  }
}

/// True when the signed view of x at block bn lies in [lo, hi].
[[nodiscard]] AlVal xa_be_leaf_rw_src_in_p(auto an, auto bn, auto x, auto lo, auto hi) {
  const auto v = xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), x));
  return ((!(al_eq(v, al_sym("bot")))) && (xa_be_leaf_iv_lo(v) >= lo) && (xa_be_leaf_iv_hi(v) <= hi));
}

/// Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
/// `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
/// where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
/// 'ceil, giving `(imm . (imm-i k'))`; else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_opnd(auto ref, auto an, auto bn, auto o, auto a, auto lo, auto rd) {
  const auto xs = xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(o));
  const auto m = xa_be_leaf_iv_pow2(a);
  const auto sw = xa_be_leaf_rw_imm_s(o);
  if (al_truthy(xs) &&
    (al_tail(xs) == a) &&
    al_truthy(xa_be_leaf_rw_src_in_p(
      an,
      bn,
      al_head(xs),
      lo,
      (xa_be_leaf_iv_pow2(al_fx_sub(int64_t{63}, a)) - int64_t{1})
    ))) {
    return al_cons(al_sym("src"), al_list(al_sym("var"), al_head(xs)));
  } else if (al_is_null(sw) || ((lo >= int64_t{0}) && (sw < int64_t{0}))) {
    return nullptr;
  } else if (al_eq(rd, al_sym("floor"))) {
    return al_cons(al_sym("imm"), al_list(al_sym("imm-i"), xa_be_leaf_iv_fdiv(sw, m)));
  } else if (al_eq(rd, al_sym("ceil"))) {
    return al_cons(al_sym("imm"), al_list(al_sym("imm-i"), (int64_t{0} - xa_be_leaf_iv_fdiv((int64_t{0} - sw), m))));
  } else if (al_mod(sw, m) == int64_t{0}) {
    return al_cons(al_sym("imm"), al_list(al_sym("imm-i"), al_div(sw, m)));
  } else {
    return nullptr;
  }
}

/// Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
/// (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
/// `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_round(auto op, auto right_p) {
  if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
    return al_sym("exact");
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.lt", "l.ult", "l.ge", "l.uge")))) {
    if (al_truthy(right_p)) {
      return al_sym("ceil");
    } else {
      return al_sym("floor");
    }
  } else {
    if (al_truthy(right_p)) {
      return al_sym("floor");
    } else {
      return al_sym("ceil");
    }
  }
}

/// True when every variable operand of os has AIR type `i64`.
[[nodiscard]] AlVal xa_be_leaf_rw_i64_opnds_p(auto ref, auto os) {
  if (al_is_null(os)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_vname(al_head(os))) &&
    (!(al_equal(xa_be_leaf_rw_ty(ref, xa_be_leaf_rw_vname(al_head(os))), "i64")))) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_i64_opnds_p(ref, al_tail(os));
  }
}

/// Shift a of the first shift-word operand of a compare, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_cmp_a(auto ref, auto os) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(al_head(os))))) {
    return al_tail(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(al_head(os))));
  } else {
    return xa_be_leaf_rw_r12_cmp_a(ref, al_tail(os));
  }
}

/// R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
/// the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
/// analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
/// name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
/// read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
/// `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
/// keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
/// decide identically.
[[nodiscard]] AlVal xa_be_leaf_rw_keep_an(auto ref) {
  return ref;
}

/// Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_set(auto ref, auto bn, auto ins, auto nm, auto op, auto x, auto k) {
  return xa_be_leaf_rw_keep_an(
    [&]() -> AlVal {
      if (k == int64_t{0}) {
        return xa_be_leaf_rw_del_def(
          xa_be_leaf_rw_subst(ref, nm, al_list(al_sym("var"), x)),
          nm,
          al_sym("r12")
        );
      } else {
        return xa_be_leaf_rw_log(
          xa_be_leaf_rw_repl_inst(
            ref,
            bn,
            ins,
            xa_air_mk_inst(
              xa_air_inst_dsts(ins),
              op,
              al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), k)),
              nullptr,
              xa_air_inst_src(ins),
              nullptr
            )
          ),
          al_list(al_sym("r12"), bn, nm)
        );
      }
    }()
  );
}

/// Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
/// for an immediate multiple of 2^a, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dopnd(auto ref, auto o, auto a) {
  const auto xs = xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(o));
  if (al_truthy(xs) &&
    (al_tail(xs) == a) &&
    (xa_be_leaf_rw_nuses(ref, xa_be_leaf_rw_vname(o)) == int64_t{1})) {
    return al_list(al_sym("var"), al_head(xs));
  } else if (al_truthy(xa_be_leaf_rw_imm_s(o)) &&
    (al_mod(xa_be_leaf_rw_imm_s(o), xa_be_leaf_iv_pow2(a)) == int64_t{0})) {
    return al_list(al_sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(o), xa_be_leaf_iv_pow2(a)));
  } else {
    return nullptr;
  }
}

/// True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
/// `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
[[nodiscard]] AlVal xa_be_leaf_rw_sar_a_uses_p(auto ss, auto nm, auto a, auto g) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_nth(int64_t{2}, al_head(ss));
    return al_and(
      al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")),
      [&]() -> AlVal {
        return al_or(
          al_and(
            (al_equal(xa_be_leaf_rw_op(i), "l.sar") || al_equal(xa_be_leaf_rw_op(i), "l.shr")),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, int64_t{0}), nm),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, int64_t{1}), a);
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              g,
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_leaf_in_p(
                    xa_be_leaf_rw_op(i),
                    sexp("l.add", "l.sub", "l.and", "l.or", "l.xor")
                  ),
                  [&]() -> AlVal {
                    return al_equal(xa_be_leaf_rw_dty(i), "i64");
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_rw_sar_a_uses_p(al_tail(ss), nm, a, g);
  } else {
    return nullptr;
  }
}

/// Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
/// when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
/// as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
[[nodiscard]] AlVal xa_be_leaf_rw_r12_yfold(auto ref, auto o, auto a) {
  const auto y = xa_be_leaf_rw_vname(o);
  const auto si = al_if(al_truthy(y), [&]() { return xa_be_leaf_rw_shift_src(ref, y, "l.sar", int64_t{63}); }, [&]() { return nullptr; });
  const auto hi = al_if((al_truthy(y) && al_is_null(si)), [&]() { return xa_be_leaf_rw_shift_src(ref, y, "l.shr", int64_t{63}); }, [&]() { return nullptr; });
  if (al_truthy(si)) {
    return al_list("l.sar", al_head(si), xa_be_leaf_iv_min(int64_t{63}, al_fx_add(al_tail(si), a)));
  } else if (al_truthy(hi) && (al_fx_add(al_tail(hi), a) <= int64_t{63})) {
    return al_list("l.shr", al_head(hi), al_fx_add(al_tail(hi), a));
  } else {
    return nullptr;
  }
}

/// Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
/// `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_mask(auto o, auto a) {
  const auto sw = xa_be_leaf_rw_imm_s(o);
  if (al_truthy(sw) &&
    (sw >= int64_t{0}) &&
    (al_mod(sw, xa_be_leaf_iv_pow2(a)) == int64_t{0}) &&
    (al_div(sw, xa_be_leaf_iv_pow2(a)) < xa_be_leaf_iv_pow2(al_fx_sub(int64_t{64}, a)))) {
    return al_div(sw, xa_be_leaf_iv_pow2(a));
  } else {
    return nullptr;
  }
}

/// (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
/// `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
/// with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
/// `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
/// present). Applied only when every read of the result is a right shift by a or another distribution candidate.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dist(auto ref, auto bn, auto ins, auto nm, auto op, auto g) {
  const auto as = xa_air_inst_args(ins);
  const auto a0 = xa_be_leaf_rw_r12_cmp_a(ref, as);
  const auto a = [&]() -> AlVal {
    if (al_truthy(a0)) {
      return a0;
    } else if (al_equal(op, "l.and") &&
      (al_truthy(xa_be_leaf_rw_r12_mask(al_nth(int64_t{0}, as), int64_t{3})) ||
        al_truthy(xa_be_leaf_rw_r12_mask(al_nth(int64_t{1}, as), int64_t{3})))) {
      return int64_t{3};
    } else {
      return nullptr;
    }
  }();
  const auto p = al_if(al_truthy(a), [&]() { return xa_be_leaf_rw_r12_dopnd(ref, al_nth(int64_t{0}, as), a); }, [&]() { return nullptr; });
  const auto q = al_if(al_truthy(a), [&]() { return xa_be_leaf_rw_r12_dopnd(ref, al_nth(int64_t{1}, as), a); }, [&]() { return nullptr; });
  const auto fy = [&]() -> AlVal {
    if (al_is_null(a) || (!al_truthy(g)) || (!(al_equal(op, "l.and")))) {
      return nullptr;
    } else if (al_is_null(p) &&
      al_is_pair(q) &&
      al_eq(al_head(q), al_sym("imm-i")) &&
      al_truthy(xa_be_leaf_rw_r12_mask(al_nth(int64_t{1}, as), a))) {
      return al_cons(int64_t{0}, xa_be_leaf_rw_r12_yfold(ref, al_nth(int64_t{0}, as), a));
    } else if (al_is_null(q) &&
      al_is_pair(p) &&
      al_eq(al_head(p), al_sym("imm-i")) &&
      al_truthy(xa_be_leaf_rw_r12_mask(al_nth(int64_t{0}, as), a))) {
      return al_cons(int64_t{1}, xa_be_leaf_rw_r12_yfold(ref, al_nth(int64_t{1}, as), a));
    } else {
      return nullptr;
    }
  }();
  const auto ss = xa_be_leaf_rw_sites(ref, nm);
  if (al_is_null(a) ||
    (!al_is_pair(ss)) ||
    (!(al_truthy(xa_be_leaf_rw_sar_a_uses_p(ss, nm, a, g))))) {
    return al_sym("fail");
  } else if (al_truthy(p) &&
    al_truthy(q) &&
    (al_eq(al_head(p), al_sym("var")) || al_eq(al_head(q), al_sym("var")))) {
    return xa_be_leaf_rw_r12_dist_emit(ref, bn, ins, nm, op, a, p, q, nullptr, g);
  } else if (al_truthy(fy) && al_truthy(al_tail(fy))) {
    return xa_be_leaf_rw_r12_dist_mask(
      ref,
      bn,
      ins,
      nm,
      a,
      al_head(fy),
      al_tail(fy),
      al_if((al_head(fy) == int64_t{0}), [&]() { return q; }, [&]() { return p; })
    );
  } else {
    return al_sym("fail");
  }
}

/// Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
/// its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
/// that starts the next R12g pass).
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dist_emit(auto ref, auto bn, auto ins, auto nm, auto op, auto a, auto p, auto q, auto pre, auto g) {
  const auto fr = xa_be_leaf_rw_fresh(ref, al_cat(nm, "_r12t"));
  const auto tn = al_head(fr);
  const auto r1 = xa_be_leaf_rw_log(
    xa_be_leaf_rw_repl_inst_many(
      al_tail(fr),
      bn,
      ins,
      xa_append_fast(
        pre,
        al_list(
          xa_be_leaf_rw_mk(tn, "i64", op, al_list(p, q)),
          xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.shl",
            al_list(al_list(al_sym("var"), tn), al_list(al_sym("imm-i"), a)),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          )
        )
      )
    ),
    al_list(al_sym("r12"), bn, nm)
  );
  if (al_truthy(g)) {
    return xa_be_leaf_rw_keep_an(r1);
  } else {
    return xa_be_leaf_rw_dirty(r1);
  }
}

/// Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order.
[[nodiscard]] AlVal xa_be_leaf_rw_r12_dist_mask(auto ref, auto bn, auto ins, auto nm, auto a, auto side, auto fold, auto m) {
  const auto fr = xa_be_leaf_rw_fresh(ref, al_cat(nm, "_r12y"));
  const auto yn = al_head(fr);
  const auto yi = xa_be_leaf_rw_mk(
    yn,
    "i64",
    al_nth(int64_t{0}, fold),
    al_list(
      al_list(al_sym("var"), al_nth(int64_t{1}, fold)),
      al_list(al_sym("imm-i"), al_nth(int64_t{2}, fold))
    )
  );
  if (side == int64_t{0}) {
    return xa_be_leaf_rw_r12_dist_emit(
      al_tail(fr),
      bn,
      ins,
      nm,
      "l.and",
      a,
      al_list(al_sym("var"), yn),
      m,
      al_list(yi),
      true
    );
  } else {
    return xa_be_leaf_rw_r12_dist_emit(
      al_tail(fr),
      bn,
      ins,
      nm,
      "l.and",
      a,
      m,
      al_list(al_sym("var"), yn),
      al_list(yi),
      true
    );
  }
}

/// (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
/// `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
/// drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
/// `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
/// or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
/// compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
/// rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
/// `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
/// `x -> x * 2^a` is then exact and strictly monotonic in both views.
[[nodiscard]] AlVal xa_be_leaf_rw_r12(auto ref, auto nm) {
  return xa_be_leaf_rw_r12_opt(ref, nm, nullptr);
}

/// R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
/// further distribution candidates).
[[nodiscard]] AlVal xa_be_leaf_rw_r12_opt(auto ref, auto nm, auto g) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto d = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_def(ref1, nm); });
  const auto ins = al_if((al_is_pair(d) && (!(al_eq(al_tail(d), al_sym("param"))))), [&]() { return al_tail(d); }, [&]() { return nullptr; });
  const auto bn = al_if(al_truthy(ins), [&]() { return al_head(d); }, [&]() { return nullptr; });
  const auto op = al_if(al_truthy(ins), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
  const auto two = al_and(
    ins,
    [&]() -> AlVal {
      return ((xa_list_len(xa_air_inst_args(ins)) == int64_t{2}) &&
        al_equal(xa_be_leaf_rw_dty(ins), (al_truthy(xa_be_leaf_iv_cmp_op_p(op)) ? "b1" : "i64")));
    }
  );
  const auto b = al_if(al_truthy(two), [&]() { return xa_be_leaf_rw_shamt(xa_be_leaf_rw_arg(ins, int64_t{1})); }, [&]() { return nullptr; });
  const auto w = al_if(al_truthy(two), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ins, int64_t{0})); }, [&]() { return nullptr; });
  if (al_truthy(b) &&
    al_truthy(w) &&
    (al_equal(op, "l.sar") || al_equal(op, "l.shr")) &&
    al_truthy(xa_be_leaf_rw_shl_src(ref1, w))) {
    const auto xs = xa_be_leaf_rw_shl_src(ref1, w);
    const auto x = al_head(xs);
    const auto a = al_tail(xs);
    const auto hi = (xa_be_leaf_iv_pow2(al_fx_sub(int64_t{63}, a)) - int64_t{1});
    if (!(al_truthy(xa_be_leaf_rw_src_in_p(
      an,
      bn,
      x,
      al_if(al_equal(op, "l.sar"), [&]() { return (int64_t{0} - xa_be_leaf_iv_pow2(al_fx_sub(int64_t{63}, a))); }, [&]() { return int64_t{0}; }),
      hi
    )))) {
      return al_sym("fail");
    } else if (a >= b) {
      return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_fx_sub(a, b));
    } else {
      return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, op, x, al_fx_sub(b, a));
    }
  } else if (al_truthy(b) &&
    al_truthy(w) &&
    al_equal(op, "l.shl") &&
    al_truthy(xa_be_leaf_rw_sar_src(ref1, w))) {
    const auto xs = xa_be_leaf_rw_sar_src(ref1, w);
    const auto x = al_head(xs);
    const auto a = al_tail(xs);
    const auto v = xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), x));
    if (al_eq(v, al_sym("bot")) || (!al_truthy(xa_be_leaf_iv_z(v)))) {
      return al_sym("fail");
    } else if (b >= a) {
      return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_fx_sub(b, a));
    } else {
      return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.sar", x, al_fx_sub(a, b));
    }
  } else if (al_truthy(two) &&
    (al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      (al_truthy(g) && al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.and", "l.or", "l.xor")))))) {
    return xa_be_leaf_rw_r12_dist(ref1, bn, ins, nm, op, g);
  } else if (al_truthy(two) &&
    al_truthy(xa_be_leaf_iv_cmp_op_p(op)) &&
    al_truthy(xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins))) &&
    al_truthy(xa_be_leaf_rw_i64_opnds_p(ref1, xa_air_inst_args(ins)))) {
    const auto a = xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins));
    const auto lo = al_if(al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.ult", "l.ule", "l.ugt", "l.uge"))), [&]() { return int64_t{0}; }, [&]() { return (int64_t{0} - xa_be_leaf_iv_pow2(al_fx_sub(int64_t{63}, a))); });
    const auto p = xa_be_leaf_rw_r12_opnd(
      ref1,
      an,
      bn,
      xa_be_leaf_rw_arg(ins, int64_t{0}),
      a,
      lo,
      xa_be_leaf_rw_r12_round(op, nullptr)
    );
    const auto q = xa_be_leaf_rw_r12_opnd(
      ref1,
      an,
      bn,
      xa_be_leaf_rw_arg(ins, int64_t{1}),
      a,
      lo,
      xa_be_leaf_rw_r12_round(op, true)
    );
    if (al_truthy(p) &&
      al_truthy(q) &&
      (al_eq(al_head(p), al_sym("src")) || al_eq(al_head(q), al_sym("src")))) {
      return xa_be_leaf_rw_keep_an(
        xa_be_leaf_rw_log(
          xa_be_leaf_rw_repl_inst(
            ref1,
            bn,
            ins,
            xa_air_mk_inst(
              xa_air_inst_dsts(ins),
              xa_air_inst_op(ins),
              al_list(al_tail(p), al_tail(q)),
              xa_air_inst_facts(ins),
              xa_air_inst_src(ins),
              xa_air_inst_attrs(ins)
            )
          ),
          al_list(al_sym("r12"), bn, nm)
        )
      );
    } else {
      return al_sym("fail");
    }
  } else {
    return al_sym("fail");
  }
}

/// True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8.
[[nodiscard]] AlVal xa_be_leaf_rw_imm8_p(auto o) {
  return al_and(
    xa_be_leaf_rw_imm_s(o),
    [&]() -> AlVal {
      return (al_mod(xa_be_leaf_rw_imm_s(o), int64_t{8}) == int64_t{0});
    }
  );
}

/// `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_step(auto ins) {
  const auto op = xa_be_leaf_rw_op(ins);
  const auto as = xa_air_inst_args(ins);
  const auto a0 = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
  if ((!(al_equal(xa_be_leaf_rw_dty(ins), "i64"))) || (!(xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(op, "l.add") &&
    al_truthy(xa_be_leaf_rw_vname(a0)) &&
    al_truthy(xa_be_leaf_rw_imm8_p(a1))) {
    return al_cons(xa_be_leaf_rw_vname(a0), xa_be_leaf_rw_imm_s(a1));
  } else if (al_equal(op, "l.add") &&
    al_truthy(xa_be_leaf_rw_vname(a1)) &&
    al_truthy(xa_be_leaf_rw_imm8_p(a0))) {
    return al_cons(xa_be_leaf_rw_vname(a1), xa_be_leaf_rw_imm_s(a0));
  } else if (al_equal(op, "l.sub") &&
    al_truthy(xa_be_leaf_rw_vname(a0)) &&
    al_truthy(xa_be_leaf_rw_imm8_p(a1))) {
    return al_cons(xa_be_leaf_rw_vname(a0), (int64_t{0} - xa_be_leaf_rw_imm_s(a1)));
  } else {
    return nullptr;
  }
}

/// Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
/// `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
/// `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
/// overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_close(auto ref, auto an, auto work, auto st, auto fuel) {
  if (al_is_null(work)) {
    return st;
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else if (al_has(al_nth(int64_t{0}, st), al_head(work))) {
    return xa_be_leaf_rw_iv8_close(ref, an, al_tail(work), st, fuel);
  } else {
    const auto n = al_head(work);
    const auto st1 = al_list(
      al_put(al_nth(int64_t{0}, st), n, true),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st)
    );
    const auto r = xa_be_leaf_rw_iv8_def(ref, an, n, st1);
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto u = xa_be_leaf_rw_iv8_uses(ref, n, xa_be_leaf_rw_sites(ref, n), al_head(r), al_tail(r));
      if (al_eq(u, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_iv8_close(
          ref,
          an,
          xa_append_fast(al_head(u), al_tail(work)),
          al_tail(u),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Definition obligations of member n: `(new-work . st)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_def(auto ref, auto an, auto n, auto st) {
  const auto d = xa_be_leaf_rw_def(ref, n);
  if (al_is_null(d)) {
    return al_sym("fail");
  } else if (al_eq(al_tail(d), al_sym("param"))) {
    const auto bn = al_head(d);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto ps = xa_be_leaf_rb_params(b);
    const auto j = xa_be_leaf_rw_pidx(ps, n, int64_t{0});
    const auto p = al_if(al_truthy(j), [&]() { return al_nth(j, ps); }, [&]() { return nullptr; });
    if (al_is_null(j) ||
      al_equal(bn, al_head(al_get(ref, "order"))) ||
      (!(al_equal(al_str(xa_air_v_param_type(p)), "i64")))) {
      return al_sym("fail");
    } else {
      const auto w = xa_be_leaf_rw_iv8_ins(ref, an, xa_be_leaf_rw_refs_to(ref, bn), j, nullptr);
      if (al_eq(w, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return al_cons(w, al_list(
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          al_cons(al_cons(bn, j), al_nth(int64_t{2}, st)),
          al_nth(int64_t{3}, st)
        ));
      }
    }
  } else {
    const auto bn = al_head(d);
    const auto ins = al_tail(d);
    const auto yc = xa_be_leaf_rw_iv8_step(ins);
    const auto v = al_if(al_truthy(yc), [&]() { return xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), al_head(yc))); }, [&]() { return al_sym("bot"); });
    if (al_eq(v, al_sym("bot")) ||
      ((xa_be_leaf_iv_lo(v) + al_tail(yc)) < xa_be_leaf_iv_smin()) ||
      ((xa_be_leaf_iv_hi(v) + al_tail(yc)) > xa_be_leaf_iv_smax())) {
      return al_sym("fail");
    } else {
      return al_cons(al_list(al_head(yc)), al_list(
        al_nth(int64_t{0}, st),
        al_cons(al_cons(bn, ins), al_nth(int64_t{1}, st)),
        al_nth(int64_t{2}, st),
        al_nth(int64_t{3}, st)
      ));
    }
  }
}

/// Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_ins(auto ref, auto an, auto rs, auto j, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(rs)));
    const auto y = xa_be_leaf_rw_vname(a);
    const auto xs = al_if(al_truthy(y), [&]() { return xa_be_leaf_rw_shl_src(ref, y); }, [&]() { return nullptr; });
    if (al_truthy(xa_be_leaf_rw_imm8_p(a))) {
      return xa_be_leaf_rw_iv8_ins(ref, an, al_tail(rs), j, acc);
    } else if (al_truthy(xs) &&
      (al_tail(xs) == int64_t{3}) &&
      al_truthy(xa_be_leaf_rw_src_in_p(
        an,
        al_nth(int64_t{0}, al_head(rs)),
        al_head(xs),
        (int64_t{0} - xa_be_leaf_iv_pow2(int64_t{60})),
        (xa_be_leaf_iv_pow2(int64_t{60}) - int64_t{1})
      ))) {
      return xa_be_leaf_rw_iv8_ins(ref, an, al_tail(rs), j, acc);
    } else if (al_truthy(y) && (!al_truthy(xs))) {
      return xa_be_leaf_rw_iv8_ins(ref, an, al_tail(rs), j, al_cons(y, acc));
    } else {
      return al_sym("fail");
    }
  }
}

/// Read obligations of member n over its sites ss: `(new-work . st)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_uses(auto ref, auto n, auto ss, auto work, auto st) {
  if (al_is_null(ss)) {
    return al_cons(work, st);
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    const auto op = al_if(al_eq(al_nth(int64_t{1}, s), al_sym("inst")), [&]() { return xa_be_leaf_rw_op(ins); }, [&]() { return ""; });
    if (al_equal(op, "l.sar") &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), n)) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, int64_t{1}), int64_t{3})) &&
      (xa_list_len(xa_air_inst_args(ins)) == int64_t{2}) &&
      al_equal(xa_be_leaf_rw_dty(ins), "i64")) {
      return xa_be_leaf_rw_iv8_uses(
        ref,
        n,
        al_tail(ss),
        work,
        al_list(
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          al_nth(int64_t{2}, st),
          al_cons(xa_be_leaf_rw_d0(ins), al_nth(int64_t{3}, st))
        )
      );
    } else if (al_equal(op, "l.add") &&
      al_truthy(xa_be_leaf_rw_iv8_step(ins)) &&
      al_equal(al_head(xa_be_leaf_rw_iv8_step(ins)), n) &&
      (xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), n, int64_t{0}) == int64_t{1})) {
      return xa_be_leaf_rw_iv8_uses(ref, n, al_tail(ss), al_cons(xa_be_leaf_rw_d0(ins), work), st);
    } else if (al_equal(op, "l.sub") &&
      al_truthy(xa_be_leaf_rw_iv8_step(ins)) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), n))) {
      return xa_be_leaf_rw_iv8_uses(ref, n, al_tail(ss), al_cons(xa_be_leaf_rw_d0(ins), work), st);
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      (xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, int64_t{0}) == xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, int64_t{0}))) {
      return xa_be_leaf_rw_iv8_uses(
        ref,
        n,
        al_tail(ss),
        xa_be_leaf_rw_iv8_targets(ref, xa_be_leaf_iv_term_refs(ins), n, work),
        st
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Parameter names receiving n through the block references rs.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_targets(auto ref, auto rs, auto n, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_iv8_targets(
      ref,
      al_tail(rs),
      n,
      xa_be_leaf_rw_iv8_tgt_ps(
        al_nth(int64_t{2}, al_head(rs)),
        xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_head(rs)))),
        n,
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_tgt_ps(auto as, auto ps, auto n, auto acc) {
  if (al_is_null(as) || al_is_null(ps)) {
    return acc;
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(as), n))) {
    return xa_be_leaf_rw_iv8_tgt_ps(
      al_tail(as),
      al_tail(ps),
      n,
      al_cons(al_head(al_head(ps)), acc)
    );
  } else {
    return xa_be_leaf_rw_iv8_tgt_ps(al_tail(as), al_tail(ps), n, acc);
  }
}

/// Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged.
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_arg(auto ref, auto a) {
  const auto xs = al_if(al_truthy(xa_be_leaf_rw_vname(a)), [&]() { return xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(a)); }, [&]() { return nullptr; });
  if (al_truthy(xa_be_leaf_rw_imm8_p(a))) {
    return al_list(al_sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(a), int64_t{8}));
  } else if (al_truthy(xs) && (al_tail(xs) == int64_t{3})) {
    return al_list(al_sym("var"), al_head(xs));
  } else {
    return a;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_nth(auto ref, auto xs, auto j, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (j == int64_t{0}) {
    return xa_rev_prepend(acc, al_cons(xa_be_leaf_rw_iv8_arg(ref, al_head(xs)), al_tail(xs)));
  } else {
    return xa_be_leaf_rw_iv8_nth(
      ref,
      al_tail(xs),
      al_fx_sub(j, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_ops(auto ref, auto os, auto bn, auto j, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(os)), bn)) {
    return xa_be_leaf_rw_iv8_ops(
      ref,
      al_tail(os),
      bn,
      j,
      al_cons(al_list(
        al_sym("blk-ref"),
        bn,
        xa_be_leaf_rw_iv8_nth(ref, al_nth(int64_t{2}, al_head(os)), j, nullptr)
      ), acc)
    );
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("sw-arm")) &&
    al_is_pair(al_nth(int64_t{2}, al_head(os))) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, al_head(os))), bn)) {
    return xa_be_leaf_rw_iv8_ops(
      ref,
      al_tail(os),
      bn,
      j,
      al_cons(al_list(
        al_sym("sw-arm"),
        al_nth(int64_t{1}, al_head(os)),
        al_list(
          al_sym("blk-ref"),
          bn,
          xa_be_leaf_rw_iv8_nth(
            ref,
            al_nth(int64_t{2}, al_nth(int64_t{2}, al_head(os))),
            j,
            nullptr
          )
        )
      ), acc)
    );
  } else {
    return xa_be_leaf_rw_iv8_ops(ref, al_tail(os), bn, j, al_cons(al_head(os), acc));
  }
}

/// Descale argument j of every reference to member parameter block bn (over its predecessors pns).
[[nodiscard]] AlVal xa_be_leaf_rw_iv8_edges(auto ref, auto pns, auto bn, auto j) {
  if (al_is_null(pns)) {
    return ref;
  } else {
    const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(pns)));
    return xa_be_leaf_rw_iv8_edges(
      xa_be_leaf_rw_set_term(
        ref,
        al_head(pns),
        xa_air_mk_term(
          xa_air_term_op(tm),
          xa_be_leaf_rw_iv8_ops(ref, xa_air_term_args(tm), bn, j, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        )
      ),
      al_tail(pns),
      bn,
      j
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_params(auto ref, auto ps) {
  if (al_is_null(ps)) {
    return ref;
  } else {
    const auto bn = al_head(al_head(ps));
    const auto pr = al_get(ref, "preds");
    const auto pns = al_if(al_has(pr, bn), [&]() { return al_map_keys(al_get(pr, bn)); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_iv8_params(
      xa_be_leaf_rw_iv8_edges(ref, pns, bn, al_tail(al_head(ps))),
      al_tail(ps)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_adds(auto ref, auto as) {
  if (al_is_null(as)) {
    return ref;
  } else {
    const auto bn = al_head(al_head(as));
    const auto ins = al_tail(al_head(as));
    const auto nas = xa_be_leaf_rw_iv8_ops_imm(xa_air_inst_args(ins), nullptr);
    return xa_be_leaf_rw_iv8_adds(
      xa_be_leaf_rw_repl_inst(
        ref,
        bn,
        ins,
        xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          nas,
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        )
      ),
      al_tail(as)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_ops_imm(auto os, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_rw_imm8_p(al_head(os)))) {
    return xa_be_leaf_rw_iv8_ops_imm(
      al_tail(os),
      al_cons(al_list(al_sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(al_head(os)), int64_t{8})), acc)
    );
  } else {
    return xa_be_leaf_rw_iv8_ops_imm(al_tail(os), al_cons(al_head(os), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_iv8_cons(auto ref, auto cs) {
  if (al_is_null(cs)) {
    return ref;
  } else {
    const auto ins = xa_be_leaf_rw_dinst(ref, al_head(cs));
    const auto m = xa_be_leaf_rw_arg(ins, int64_t{0});
    return xa_be_leaf_rw_iv8_cons(
      xa_be_leaf_rw_del_def(
        xa_be_leaf_rw_subst(ref, al_head(cs), m),
        al_head(cs),
        al_sym("r13")
      ),
      al_tail(cs)
    );
  }
}

/// (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
/// only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
/// names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
/// (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
[[nodiscard]] AlVal xa_be_leaf_rw_r13(auto ref, auto q) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto st = [&]() -> AlVal {
    if (al_eq(an, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_iv8_close(
        ref1,
        an,
        al_list(q),
        al_list(AlMap{}, nullptr, nullptr, nullptr),
        int64_t{64}
      );
    }
  }();
  if (al_eq(st, al_sym("fail")) ||
    al_is_null(al_nth(int64_t{3}, st)) ||
    al_is_null(al_nth(int64_t{2}, st))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_iv8_params(ref1, al_nth(int64_t{2}, st));
    const auto r2 = xa_be_leaf_rw_iv8_adds(r1, al_nth(int64_t{1}, st));
    const auto r3 = xa_be_leaf_rw_iv8_cons(r2, al_nth(int64_t{3}, st));
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, al_list(al_sym("r13"), q)));
  }
}

/// Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
/// parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
/// every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
/// a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_close(auto ref, auto work, auto st, auto fuel) {
  if (al_is_null(work)) {
    return st;
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else if (al_has(al_nth(int64_t{0}, st), al_head(work))) {
    return xa_be_leaf_rw_r14_close(ref, al_tail(work), st, fuel);
  } else {
    const auto n = al_head(work);
    const auto d = xa_be_leaf_rw_def(ref, n);
    const auto bn = al_if((al_is_pair(d) && al_eq(al_tail(d), al_sym("param"))), [&]() { return al_head(d); }, [&]() { return nullptr; });
    const auto j = al_if(al_truthy(bn), [&]() { return xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, bn)), n, int64_t{0}); }, [&]() { return nullptr; });
    if (al_is_null(j) ||
      al_equal(bn, al_head(al_get(ref, "order"))) ||
      (!(al_equal(xa_be_leaf_rw_ty(ref, n), "val")))) {
      return al_sym("fail");
    } else {
      const auto ins = xa_be_leaf_rw_r14_ins(ref, xa_be_leaf_rw_refs_to(ref, bn), j, nullptr);
      const auto us = [&]() -> AlVal {
        if (al_eq(ins, al_sym("fail"))) {
          return al_sym("fail");
        } else {
          return xa_be_leaf_rw_r14_uses(
            ref,
            n,
            xa_be_leaf_rw_sites(ref, n),
            nullptr,
            al_nth(int64_t{2}, st)
          );
        }
      }();
      if (al_eq(us, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_r14_close(
          ref,
          xa_append_fast(ins, xa_append_fast(al_head(us), al_tail(work))),
          al_list(
            al_put(al_nth(int64_t{0}, st), n, al_cons(bn, j)),
            al_cons(n, al_nth(int64_t{1}, st)),
            al_tail(us)
          ),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
/// argument is not a `val` variable.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_ins(auto ref, auto rs, auto j, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(rs)));
    const auto y = xa_be_leaf_rw_vname(a);
    const auto d = al_if(al_truthy(y), [&]() { return xa_be_leaf_rw_def(ref, y); }, [&]() { return nullptr; });
    if (al_is_null(y) || (!(al_equal(xa_be_leaf_rw_ty(ref, y), "val")))) {
      return al_sym("fail");
    } else if (al_is_pair(d) &&
      al_eq(al_tail(d), al_sym("param")) &&
      (!(al_equal(al_head(d), al_head(al_get(ref, "order")))))) {
      return xa_be_leaf_rw_r14_ins(ref, al_tail(rs), j, al_cons(y, acc));
    } else {
      return xa_be_leaf_rw_r14_ins(ref, al_tail(rs), j, acc);
    }
  }
}

/// Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_uses(auto ref, auto n, auto ss, auto work, auto ws) {
  if (al_is_null(ss)) {
    return al_cons(work, ws);
  } else {
    const auto s = al_head(ss);
    const auto ins = al_nth(int64_t{2}, s);
    if (al_eq(al_nth(int64_t{1}, s), al_sym("inst")) &&
      al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") &&
      (xa_list_len(xa_air_inst_args(ins)) == int64_t{1}) &&
      al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, int64_t{0}), n)) &&
      al_equal(xa_be_leaf_rw_dty(ins), "i64") &&
      (!(al_truthy(xa_be_leaf_rw_r14_cmp_read_p(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins))))))) {
      return xa_be_leaf_rw_r14_uses(
        ref,
        n,
        al_tail(ss),
        work,
        al_cons(al_cons(al_nth(int64_t{0}, s), ins), ws)
      );
    } else if (al_eq(al_nth(int64_t{1}, s), al_sym("term")) &&
      (!(al_equal(al_str(xa_air_term_op(ins)), "switch"))) &&
      (xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, int64_t{0}) == xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, int64_t{0}))) {
      return xa_be_leaf_rw_r14_uses(
        ref,
        n,
        al_tail(ss),
        xa_be_leaf_rw_iv8_targets(ref, xa_be_leaf_iv_term_refs(ins), n, work),
        ws
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
/// interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_cmp_read_p(auto ss) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_truthy(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss)))))) {
    return true;
  } else {
    return xa_be_leaf_rw_r14_cmp_read_p(al_tail(ss));
  }
}

/// Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
/// 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
/// sits at that slot, targets bn and has an argument j.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_set_arg(auto ref, auto pbn, auto bn, auto slot, auto j, auto o) {
  const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, pbn));
  const auto op = al_str(xa_air_term_op(tm));
  const auto ta = xa_air_term_args(tm);
  const auto r = [&]() -> AlVal {
    if (al_equal(op, "jump")) {
      return xa_be_leaf_rw_r14_args(ta, int64_t{0}, bn, slot, j, o, nullptr, int64_t{0});
    } else if ((al_equal(op, "br") || al_equal(op, "switch")) && al_is_pair(ta)) {
      const auto rr = xa_be_leaf_rw_r14_args(
        al_tail(ta),
        (al_equal(op, "br") ? int64_t{1} : int64_t{3}),
        bn,
        slot,
        j,
        o,
        nullptr,
        int64_t{0}
      );
      return al_cons(al_cons(al_head(ta), al_head(rr)), al_tail(rr));
    } else {
      return al_cons(nullptr, int64_t{0});
    }
  }();
  if (!(al_tail(r) == int64_t{1})) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_set_term(
      ref,
      pbn,
      xa_air_mk_term(
        xa_air_term_op(tm),
        al_head(r),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      )
    );
  }
}

/// Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
/// slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_args(auto as, auto k, auto bn, auto slot, auto j, auto o, auto acc, auto hit) {
  if (al_is_null(as)) {
    return al_cons(al_reverse(acc), hit);
  } else if (al_is_pair(al_head(as)) && al_eq(al_head(al_head(as)), al_sym("blk-ref"))) {
    const auto ok = ((k == slot) &&
      al_equal(al_nth(int64_t{1}, al_head(as)), bn) &&
      (j < xa_list_len(al_nth(int64_t{2}, al_head(as)))));
    return xa_be_leaf_rw_r14_args(
      al_tail(as),
      al_fx_add(k, int64_t{1}),
      bn,
      slot,
      j,
      o,
      al_cons([&]() -> AlVal {
        if (al_truthy(ok)) {
          return al_list(
            al_sym("blk-ref"),
            bn,
            xa_be_leaf_rw_r14_nth(al_nth(int64_t{2}, al_head(as)), j, o, nullptr)
          );
        } else {
          return al_head(as);
        }
      }(), acc),
      al_if(al_truthy(ok), [&]() { return al_fx_add(hit, int64_t{1}); }, [&]() { return hit; })
    );
  } else if (al_is_pair(al_head(as)) &&
    al_eq(al_head(al_head(as)), al_sym("sw-arm")) &&
    al_is_pair(al_tail(al_tail(al_head(as)))) &&
    al_is_pair(al_nth(int64_t{2}, al_head(as))) &&
    al_eq(al_head(al_nth(int64_t{2}, al_head(as))), al_sym("blk-ref"))) {
    const auto br = al_nth(int64_t{2}, al_head(as));
    const auto ok = ((k == slot) &&
      al_equal(al_nth(int64_t{1}, br), bn) &&
      (j < xa_list_len(al_nth(int64_t{2}, br))));
    return xa_be_leaf_rw_r14_args(
      al_tail(as),
      al_fx_add(k, int64_t{1}),
      bn,
      slot,
      j,
      o,
      al_cons([&]() -> AlVal {
        if (al_truthy(ok)) {
          return al_list(
            al_sym("sw-arm"),
            al_nth(int64_t{1}, al_head(as)),
            al_list(
              al_sym("blk-ref"),
              bn,
              xa_be_leaf_rw_r14_nth(al_nth(int64_t{2}, br), j, o, nullptr)
            )
          );
        } else {
          return al_head(as);
        }
      }(), acc),
      al_if(al_truthy(ok), [&]() { return al_fx_add(hit, int64_t{1}); }, [&]() { return hit; })
    );
  } else {
    return xa_be_leaf_rw_r14_args(al_tail(as), k, bn, slot, j, o, al_cons(al_head(as), acc), hit);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r14_nth(auto xs, auto j, auto o, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (j == int64_t{0}) {
    return xa_rev_prepend(acc, al_cons(o, al_tail(xs)));
  } else {
    return xa_be_leaf_rw_r14_nth(
      al_tail(xs),
      al_fx_sub(j, int64_t{1}),
      o,
      al_cons(al_head(xs), acc)
    );
  }
}

/// Append instructions is to the end of block bn (before its terminator).
[[nodiscard]] AlVal xa_be_leaf_rw_append_insts(auto ref, auto bn, auto is) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return xa_be_leaf_rw_put_blk(
    ref,
    xa_be_leaf_rb_mk(
      bn,
      xa_be_leaf_rb_params(b),
      xa_append_fast(xa_be_leaf_rb_insts(b), is),
      xa_be_leaf_rb_term(b),
      xa_be_leaf_rb_attrs(b)
    )
  );
}

/// Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
/// is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
/// low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
/// w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
/// form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_raw(auto ref, auto an, auto pbn, auto y) {
  const auto fi = xa_be_leaf_rw_dop(ref, y, "l.fix.word");
  const auto w0 = xa_be_leaf_rw_r14_fixw(ref, y);
  const auto w = [&]() -> AlVal {
    if (al_truthy(w0) &&
      ((!(al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(fi), "tag0")))) ||
        al_truthy(xa_be_leaf_rw_r14_z_p(ref, an, y, w0)))) {
      return w0;
    } else {
      return nullptr;
    }
  }();
  const auto fr = xa_be_leaf_rw_freshes(ref, al_list(al_cat(y, "_r14w"), al_cat(y, "_r14r")), nullptr);
  const auto wn = al_nth(int64_t{0}, al_head(fr));
  const auto tn = al_nth(int64_t{1}, al_head(fr));
  if (al_truthy(xa_be_leaf_rw_r14_const(ref, y))) {
    return al_cons(ref, al_list(al_sym("imm-i"), xa_be_leaf_rw_r14_const(ref, y)));
  } else if (al_truthy(w)) {
    return al_cons(xa_be_leaf_rw_append_insts(
      al_tail(fr),
      pbn,
      al_list(
        xa_be_leaf_rw_mk(
          tn,
          "i64",
          "l.sar",
          al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3}))
        )
      )
    ), al_list(al_sym("var"), tn));
  } else {
    return al_cons(xa_be_leaf_rw_append_insts(
      al_tail(fr),
      pbn,
      al_list(
        xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", al_list(al_list(al_sym("var"), y))),
        xa_be_leaf_rw_mk(
          tn,
          "i64",
          "l.sar",
          al_list(al_list(al_sym("var"), wn), al_list(al_sym("imm-i"), int64_t{3}))
        )
      )
    ), al_list(al_sym("var"), tn));
  }
}

/// The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
/// `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_fixw(auto ref, auto y) {
  const auto fi = al_if(al_truthy(y), [&]() { return xa_be_leaf_rw_dop(ref, y, "l.fix.word"); }, [&]() { return nullptr; });
  const auto w = al_if((al_truthy(fi) && (xa_list_len(xa_air_inst_args(fi)) == int64_t{1})), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, int64_t{0})); }, [&]() { return nullptr; });
  if (al_truthy(w) && al_equal(xa_be_leaf_rw_ty(ref, w), "i64")) {
    return w;
  } else {
    return nullptr;
  }
}

/// True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
/// with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_z_p(auto ref, auto an, auto y, auto w) {
  const auto d = xa_be_leaf_rw_def(ref, y);
  return al_or(
    xa_be_leaf_rw_r14_zs_p(ref, w),
    [&]() -> AlVal {
      return al_and(
        an,
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(an, al_sym("fail")))),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(d),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_eq(xa_be_leaf_rw_av(an, al_head(d), al_list(al_sym("var"), w)), al_sym("bot")))),
                    [&]() -> AlVal {
                      return xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, al_head(d), al_list(al_sym("var"), w)));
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

/// Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
/// `(l.shl x (i k))` with `3 <= k <= 63`.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_zs_p(auto ref, auto w) {
  const auto ai = xa_be_leaf_rw_dop(ref, w, "l.and");
  const auto si = xa_be_leaf_rw_shift_src(ref, w, "l.shl", int64_t{63});
  return al_or(
    al_and(si, [&]() -> AlVal { return (al_tail(si) >= int64_t{3}); }),
    [&]() -> AlVal {
      return al_and(
        ai,
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(ai)) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_leaf_rw_dty(ai), "i64"),
                [&]() -> AlVal {
                  return al_or(
                    xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, int64_t{0})),
                    [&]() -> AlVal {
                      return xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, int64_t{1}));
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

[[nodiscard]] AlVal xa_be_leaf_rw_r14_m8_p(auto o) {
  const auto v = xa_be_leaf_rw_imm_s(o);
  return al_and(v, [&]() -> AlVal { return (al_mod(v, int64_t{8}) == int64_t{0}); });
}

/// True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
/// analysis is then needed by `xa-be-leaf-rw-r14-raw`).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_need_an_p(auto ref, auto mem, auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_r14_need_rs(
    ref,
    mem,
    xa_be_leaf_rw_refs_to(ref, al_head(al_get(mem, al_head(ms)))),
    al_tail(al_get(mem, al_head(ms)))
  ))) {
    return true;
  } else {
    return xa_be_leaf_rw_r14_need_an_p(ref, mem, al_tail(ms));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r14_need_rs(auto ref, auto mem, auto rs, auto j) {
  if (al_is_null(rs)) {
    return nullptr;
  } else {
    const auto y = xa_be_leaf_rw_vname(al_nth(j, al_nth(int64_t{2}, al_head(rs))));
    const auto w = al_if((al_truthy(y) && (!(al_has(mem, y)))), [&]() { return xa_be_leaf_rw_r14_fixw(ref, y); }, [&]() { return nullptr; });
    return al_or(
      al_and(
        w,
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_attr_flag_p(
              xa_air_inst_attrs(xa_be_leaf_rw_dop(ref, y, "l.fix.word")),
              "tag0"
            ),
            [&]() -> AlVal {
              return (!(al_truthy(xa_be_leaf_rw_r14_zs_p(ref, w))));
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_be_leaf_rw_r14_need_rs(ref, mem, al_tail(rs), j);
      }
    );
  }
}

/// The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_const(auto ref, auto y) {
  const auto i = xa_be_leaf_rw_dop(ref, y, "h.const");
  const auto a = al_if(al_truthy(i), [&]() { return xa_be_leaf_rw_arg(i, int64_t{0}); }, [&]() { return nullptr; });
  if (al_is_pair(a) &&
    al_eq(al_head(a), al_sym("imm-i")) &&
    al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a)))) {
    return al_nth(int64_t{1}, a);
  } else {
    return nullptr;
  }
}

/// Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
/// deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_edges(auto ref, auto an, auto mem, auto ms) {
  if (al_is_null(ms)) {
    return ref;
  } else {
    const auto bj = al_get(mem, al_head(ms));
    const auto r1 = xa_be_leaf_rw_r14_refs(
      ref,
      an,
      mem,
      al_head(bj),
      xa_be_leaf_rw_refs_to(ref, al_head(bj)),
      al_tail(bj)
    );
    if (al_eq(r1, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_r14_edges(r1, an, mem, al_tail(ms));
    }
  }
}

/// Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_refs(auto ref, auto an, auto mem, auto bn, auto rs, auto j) {
  if (al_is_null(rs)) {
    return ref;
  } else {
    const auto r = al_head(rs);
    const auto y = xa_be_leaf_rw_vname(al_nth(j, al_nth(int64_t{2}, r)));
    if (al_has(mem, y)) {
      return xa_be_leaf_rw_r14_refs(ref, an, mem, bn, al_tail(rs), j);
    } else {
      const auto rr = xa_be_leaf_rw_r14_raw(ref, an, al_nth(int64_t{0}, r), y);
      const auto r1 = xa_be_leaf_rw_r14_set_arg(
        al_head(rr),
        al_nth(int64_t{0}, r),
        bn,
        al_nth(int64_t{1}, r),
        j,
        al_tail(rr)
      );
      const auto yi = al_if(al_eq(r1, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_rw_dinst(r1, y); });
      if (al_eq(r1, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_r14_refs(
          [&]() -> AlVal {
            if (al_truthy(yi) &&
              (xa_be_leaf_rw_nuses(r1, y) == int64_t{0}) &&
              al_truthy(xa_be_leaf_rw_pure_p(yi))) {
              return xa_be_leaf_rw_del_def(r1, y, al_sym("r14"));
            } else {
              return r1;
            }
          }(),
          an,
          mem,
          bn,
          al_tail(rs),
          j
        );
      }
    }
  }
}

/// (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
/// only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
/// fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
/// its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
/// clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
[[nodiscard]] AlVal xa_be_leaf_rw_r14(auto ref, auto q) {
  const auto st = xa_be_leaf_rw_r14_close(
    ref,
    al_list(q),
    al_list(AlMap{}, nullptr, nullptr),
    int64_t{64}
  );
  if (al_eq(st, al_sym("fail")) ||
    al_is_null(al_nth(int64_t{1}, st)) ||
    (!(al_truthy(xa_be_leaf_rw_r14_closed_p(ref, al_nth(int64_t{1}, st), al_nth(int64_t{1}, st))))) ||
    (!(al_truthy(xa_be_leaf_rw_r14_loop_p(ref, al_nth(int64_t{0}, st), al_nth(int64_t{1}, st))))) ||
    (!(al_truthy(xa_be_leaf_rw_r14_masked_p(ref, al_nth(int64_t{0}, st), al_nth(int64_t{1}, st)))))) {
    return al_sym("fail");
  } else {
    const auto ra = al_if(al_truthy(xa_be_leaf_rw_r14_need_an_p(ref, al_nth(int64_t{0}, st), al_nth(int64_t{1}, st))), [&]() { return xa_be_leaf_rw_an(ref); }, [&]() { return nullptr; });
    const auto ref1 = al_if(al_truthy(ra), [&]() { return al_head(ra); }, [&]() { return ref; });
    const auto an = al_if(al_truthy(ra), [&]() { return al_tail(ra); }, [&]() { return nullptr; });
    const auto r1 = xa_be_leaf_rw_r14_edges(ref1, an, al_nth(int64_t{0}, st), al_nth(int64_t{1}, st));
    const auto r2 = al_if(al_eq(r1, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_ptr_words(r1, al_nth(int64_t{2}, st)); });
    const auto r3 = al_if(al_eq(r2, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_rw_retype_all(r2, al_nth(int64_t{1}, st), "i64"); });
    if (al_eq(r3, al_sym("fail")) ||
      (!(al_truthy(xa_be_leaf_rw_closure_empty_p(r3, al_nth(int64_t{1}, st)))))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, al_list(al_sym("r14"), q)));
    }
  }
}

/// True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
/// their tagged carriers, where the raw form only adds rescaling).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_loop_p(auto ref, auto mem, auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_cyclic_p(ref, al_head(al_get(mem, al_head(ms)))))) {
    return true;
  } else {
    return xa_be_leaf_rw_r14_loop_p(ref, mem, al_tail(ms));
  }
}

/// Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
/// `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
/// whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
/// in raw form, so it stays tagged).
[[nodiscard]] AlVal xa_be_leaf_rw_r14_masked_p(auto ref, auto mem, auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r14_masked_rs(
    ref,
    mem,
    xa_be_leaf_rw_refs_to(ref, al_head(al_get(mem, al_head(ms)))),
    al_tail(al_get(mem, al_head(ms)))
  ))) {
    return xa_be_leaf_rw_r14_masked_p(ref, mem, al_tail(ms));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r14_masked_rs(auto ref, auto mem, auto rs, auto j) {
  if (al_is_null(rs)) {
    return true;
  } else {
    const auto y = xa_be_leaf_rw_vname(al_nth(j, al_nth(int64_t{2}, al_head(rs))));
    const auto fi = al_if(al_truthy(y), [&]() { return xa_be_leaf_rw_dop(ref, y, "l.fix.word"); }, [&]() { return nullptr; });
    const auto wn = al_if(al_truthy(fi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, int64_t{0})); }, [&]() { return nullptr; });
    const auto ai = al_if(al_truthy(wn), [&]() { return xa_be_leaf_rw_dop(ref, wn, "l.and"); }, [&]() { return nullptr; });
    const auto ok = al_or(
      al_has(mem, y),
      [&]() -> AlVal {
        return al_or(
          (!(al_truthy(xa_be_leaf_ub_cyclic_p(ref, al_nth(int64_t{0}, al_head(rs)))))),
          [&]() -> AlVal {
            return al_or(
              al_and(
                ai,
                [&]() -> AlVal {
                  return al_or(
                    xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, int64_t{1}), int64_t{0}),
                    [&]() -> AlVal {
                      return xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, int64_t{0}), int64_t{0});
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  wn,
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_leaf_rw_shl_src(ref, wn),
                      [&]() -> AlVal {
                        return (al_tail(xa_be_leaf_rw_shl_src(ref, wn)) == int64_t{3});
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
    return al_and(ok, [&]() -> AlVal { return xa_be_leaf_rw_r14_masked_rs(ref, mem, al_tail(rs), j); });
  }
}

/// True when every edge read of each member of ms passes it only into members of pset.
[[nodiscard]] AlVal xa_be_leaf_rw_r14_closed_p(auto ref, auto ms, auto pset) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r14_edges_in_p(
    ref,
    al_head(ms),
    xa_be_leaf_rw_sites(ref, al_head(ms)),
    pset
  ))) {
    return xa_be_leaf_rw_r14_closed_p(ref, al_tail(ms), pset);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r14_edges_in_p(auto ref, auto n, auto ss, auto pset) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst"))) {
    return xa_be_leaf_rw_r14_edges_in_p(ref, n, al_tail(ss), pset);
  } else if (al_truthy(xa_be_leaf_rw_edge_site_p(ref, al_head(ss), n, pset))) {
    return xa_be_leaf_rw_r14_edges_in_p(ref, n, al_tail(ss), pset);
  } else {
    return nullptr;
  }
}

