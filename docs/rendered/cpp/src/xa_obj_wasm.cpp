// [Alien pure view (cpp) | 209 fns, 0 structs | 3 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline AlVal al_print(const AlVal&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_obj_wasm_uleb_loop(auto v, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_str_bytes(auto s, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_len_loop(auto xs, auto n);
[[nodiscard]] AlVal xa_obj_wasm_br_table_loop(auto ds, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_limits(auto mn, auto mx, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_idx_loop(auto xs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_enc_customs(auto cs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_enc_tags(auto ts, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_top_loop(auto acc, auto ds);
[[nodiscard]] AlVal xa_obj_wasm_pp_drop_top_loop(auto acc, auto ds);
[[nodiscard]] AlVal xa_obj_wasm_pp_lop(auto op, auto v, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp(auto op);
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp_lo(auto op);
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp_hi(auto op);
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_set(auto op, auto r, auto lp, auto d, auto w, auto pend, auto lc, auto cs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_get(auto xs, auto v, auto lp, auto d, auto w, auto pend, auto lc, auto cs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_op(auto op, auto xs, auto lp, auto d, auto w, auto cs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_pp_body_rw(auto body, auto np, auto locals, auto rv, auto trap_fn);
[[nodiscard]] AlVal xa_obj_wasm_pp_relocal(auto rev, auto np, auto locals);
[[nodiscard]] AlVal xa_obj_wasm_pp_revcat(auto xs, auto acc);
[[nodiscard]] AlVal xa_obj_wasm_dw_inl_dies(auto nodes, auto abs_map, auto acc);

/// Valtype byte for i32 values.
[[nodiscard]] AlVal xa_obj_wasm_i32() {
  return int64_t{127};
}

/// Valtype byte for i64 values.
[[nodiscard]] AlVal xa_obj_wasm_i64() {
  return int64_t{126};
}

/// Valtype byte for f32 values.
[[nodiscard]] AlVal xa_obj_wasm_f32() {
  return int64_t{125};
}

/// Valtype byte for f64 values.
[[nodiscard]] AlVal xa_obj_wasm_f64() {
  return int64_t{124};
}

/// Block type byte for an empty (void) structured block.
[[nodiscard]] AlVal xa_obj_wasm_bt_void() {
  return int64_t{64};
}

/// Prepend one byte (masked to 0..255) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_b(auto x, auto acc) {
  return al_cons((x & int64_t{255}), acc);
}

/// Prepend a list of literal bytes (in forward order) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_bs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_wasm_bs(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_uleb(auto v, auto acc) {
  if (v < int64_t{0}) {
    throw std::runtime_error(al_str("xa-obj-wasm: negative unsigned LEB128 immediate"));
  } else {
    return xa_obj_wasm_uleb_loop(v, acc);
  }
}

/// Emit the remaining groups after checking the unsigned LEB128 input.
[[nodiscard]] AlVal xa_obj_wasm_uleb_loop(auto v, auto acc) {
  const auto byte = al_mod(v, int64_t{128});
  const auto rest = al_div((v - byte), int64_t{128});
  if (rest == int64_t{0}) {
    return al_cons(byte, acc);
  } else {
    return xa_obj_wasm_uleb_loop(rest, al_cons((byte + int64_t{128}), acc));
  }
}

/// Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_sleb(auto v, auto acc) {
  const auto byte = al_mod(v, int64_t{128});
  const auto rest = al_div((v - byte), int64_t{128});
  const auto sign = (byte & int64_t{64});
  if (((rest == int64_t{0}) && (sign == int64_t{0})) ||
    ((rest == int64_t{-1}) && (sign == int64_t{64}))) {
    return al_cons(byte, acc);
  } else {
    return xa_obj_wasm_sleb(rest, al_cons((byte + int64_t{128}), acc));
  }
}

/// Normalize a raw 64-bit bit pattern for the signed LEB128 representation.
[[nodiscard]] AlVal xa_obj_wasm_norm_i64(auto v) {
  if ((v >= int64_t{-9223372036854775807LL-1}) && (v < al_big_int("9223372036854775808"))) {
    return v;
  } else {
    const auto m = al_mod(v, al_big_int("18446744073709551616"));
    if (m >= al_big_int("9223372036854775808")) {
      return (m - al_big_int("18446744073709551616"));
    } else {
      return m;
    }
  }
}

/// Normalize an integer into the signed 32-bit range.
[[nodiscard]] AlVal xa_obj_wasm_norm_i32(auto v) {
  const auto m = al_mod(v, int64_t{4294967296LL});
  if (m >= int64_t{2147483648LL}) {
    return (m - int64_t{4294967296LL});
  } else {
    return m;
  }
}

/// Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_le(auto v, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto byte = al_mod(v, int64_t{256});
    return xa_obj_wasm_le(
      al_div((v - byte), int64_t{256}),
      al_fx_sub(n, int64_t{1}),
      al_cons(byte, acc)
    );
  }
}

/// Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_name(auto s, auto acc) {
  return xa_obj_wasm_str_bytes(s, int64_t{0}, al_len(s), xa_obj_wasm_uleb(al_len(s), acc));
}

/// Prepend the bytes of `s[i..n)` onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_str_bytes(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_obj_wasm_str_bytes(s, al_fx_add(i, int64_t{1}), n, al_cons(al_at(s, i), acc));
  }
}

/// Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites).
[[nodiscard]] AlVal xa_obj_wasm_fwd(auto xs, auto acc) {
  return xa_obj_wasm_bs(xs, acc);
}

/// Return the length of a list without Stage-0 recursion.
[[nodiscard]] AlVal xa_obj_wasm_len(auto xs) {
  return xa_obj_wasm_len_loop(xs, int64_t{0});
}

/// Tail-recursive list length counter.
[[nodiscard]] AlVal xa_obj_wasm_len_loop(auto xs, auto n) {
  if (al_is_null(xs)) {
    return n;
  } else {
    return xa_obj_wasm_len_loop(al_tail(xs), al_fx_add(n, int64_t{1}));
  }
}

/// Reverse a list (forward bytes from a reversed accumulator).
[[nodiscard]] AlVal xa_obj_wasm_rev(auto xs) {
  return al_reverse(xs);
}

/// Emit a one-byte opcode.
[[nodiscard]] AlVal xa_obj_wasm_op(auto code, auto acc) {
  return al_cons(code, acc);
}

/// Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices).
[[nodiscard]] AlVal xa_obj_wasm_op_u(auto code, auto x, auto acc) {
  return xa_obj_wasm_uleb(x, al_cons(code, acc));
}

/// Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg).
[[nodiscard]] AlVal xa_obj_wasm_op_uu(auto code, auto x, auto y, auto acc) {
  return xa_obj_wasm_uleb(y, xa_obj_wasm_uleb(x, al_cons(code, acc)));
}

/// Emit `i32.const v`.
[[nodiscard]] AlVal xa_obj_wasm_i32_const(auto v, auto acc) {
  return xa_obj_wasm_sleb(xa_obj_wasm_norm_i32(v), al_cons(int64_t{65}, acc));
}

/// Emit `i64.const v`.
[[nodiscard]] AlVal xa_obj_wasm_i64_const(auto v, auto acc) {
  return xa_obj_wasm_sleb(xa_obj_wasm_norm_i64(v), al_cons(int64_t{66}, acc));
}

/// Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian).
[[nodiscard]] AlVal xa_obj_wasm_f64_const_bits(auto bits, auto acc) {
  return xa_obj_wasm_le(
    al_mod(bits, al_big_int("18446744073709551616")),
    int64_t{8},
    al_cons(int64_t{68}, acc)
  );
}

/// Emit `f32.const` from a raw 32-bit IEEE bit pattern.
[[nodiscard]] AlVal xa_obj_wasm_f32_const_bits(auto bits, auto acc) {
  return xa_obj_wasm_le(
    al_mod(bits, int64_t{4294967296LL}),
    int64_t{4},
    al_cons(int64_t{67}, acc)
  );
}

/// Emit `local.get i`.
[[nodiscard]] AlVal xa_obj_wasm_local_get(auto i, auto acc) {
  return xa_obj_wasm_uleb(i, al_cons(int64_t{32}, acc));
}

/// Emit `local.set i`.
[[nodiscard]] AlVal xa_obj_wasm_local_set(auto i, auto acc) {
  return xa_obj_wasm_uleb(i, al_cons(int64_t{33}, acc));
}

/// Emit `local.tee i`.
[[nodiscard]] AlVal xa_obj_wasm_local_tee(auto i, auto acc) {
  return xa_obj_wasm_uleb(i, al_cons(int64_t{34}, acc));
}

/// Emit `global.get i`.
[[nodiscard]] AlVal xa_obj_wasm_global_get(auto i, auto acc) {
  return xa_obj_wasm_uleb(i, al_cons(int64_t{35}, acc));
}

/// Emit `global.set i`.
[[nodiscard]] AlVal xa_obj_wasm_global_set(auto i, auto acc) {
  return xa_obj_wasm_uleb(i, al_cons(int64_t{36}, acc));
}

/// Emit `call f`.
[[nodiscard]] AlVal xa_obj_wasm_call(auto f, auto acc) {
  return xa_obj_wasm_uleb(f, al_cons(int64_t{16}, acc));
}

/// Emit `return_call f` (tail-call proposal).
[[nodiscard]] AlVal xa_obj_wasm_return_call(auto f, auto acc) {
  return xa_obj_wasm_uleb(f, al_cons(int64_t{18}, acc));
}

/// Emit `call_indirect type table0`.
[[nodiscard]] AlVal xa_obj_wasm_call_indirect(auto ty, auto acc) {
  return al_cons(int64_t{0}, xa_obj_wasm_uleb(ty, al_cons(int64_t{17}, acc)));
}

/// Emit `return_call_indirect type table0` (tail-call proposal).
[[nodiscard]] AlVal xa_obj_wasm_return_call_indirect(auto ty, auto acc) {
  return al_cons(int64_t{0}, xa_obj_wasm_uleb(ty, al_cons(int64_t{19}, acc)));
}

/// Emit `br depth`.
[[nodiscard]] AlVal xa_obj_wasm_br(auto d, auto acc) {
  return xa_obj_wasm_uleb(d, al_cons(int64_t{12}, acc));
}

/// Emit `br_if depth`.
[[nodiscard]] AlVal xa_obj_wasm_br_if(auto d, auto acc) {
  return xa_obj_wasm_uleb(d, al_cons(int64_t{13}, acc));
}

/// Emit `br_table` with a forward list of label depths and a default depth.
[[nodiscard]] AlVal xa_obj_wasm_br_table(auto depths, auto dflt, auto acc) {
  return xa_obj_wasm_uleb(
    dflt,
    xa_obj_wasm_br_table_loop(
      depths,
      xa_obj_wasm_uleb(xa_obj_wasm_len(depths), al_cons(int64_t{14}, acc))
    )
  );
}

/// Emit each br_table target depth.
[[nodiscard]] AlVal xa_obj_wasm_br_table_loop(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_obj_wasm_br_table_loop(al_tail(ds), xa_obj_wasm_uleb(al_head(ds), acc));
  }
}

/// Emit `block` with a block type byte (64 = void, or a valtype byte).
[[nodiscard]] AlVal xa_obj_wasm_block(auto bt, auto acc) {
  return al_cons(bt, al_cons(int64_t{2}, acc));
}

/// Emit `loop` with a block type byte.
[[nodiscard]] AlVal xa_obj_wasm_loop(auto bt, auto acc) {
  return al_cons(bt, al_cons(int64_t{3}, acc));
}

/// Emit `if` with a block type byte.
[[nodiscard]] AlVal xa_obj_wasm_if(auto bt, auto acc) {
  return al_cons(bt, al_cons(int64_t{4}, acc));
}

/// Emit `else`.
[[nodiscard]] AlVal xa_obj_wasm_else(auto acc) {
  return al_cons(int64_t{5}, acc);
}

/// Emit `end`.
[[nodiscard]] AlVal xa_obj_wasm_end(auto acc) {
  return al_cons(int64_t{11}, acc);
}

/// Emit `return`.
[[nodiscard]] AlVal xa_obj_wasm_return(auto acc) {
  return al_cons(int64_t{15}, acc);
}

/// Emit `unreachable`.
[[nodiscard]] AlVal xa_obj_wasm_unreachable(auto acc) {
  return al_cons(int64_t{0}, acc);
}

/// Emit `drop`.
[[nodiscard]] AlVal xa_obj_wasm_drop(auto acc) {
  return al_cons(int64_t{26}, acc);
}

/// Emit `select` (numeric operands).
[[nodiscard]] AlVal xa_obj_wasm_select(auto acc) {
  return al_cons(int64_t{27}, acc);
}

/// Emit a load/store opcode with memarg (align log2, offset).
[[nodiscard]] AlVal xa_obj_wasm_mem(auto code, auto align, auto off, auto acc) {
  return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, al_cons(code, acc)));
}

/// Emit `memory.size 0`.
[[nodiscard]] AlVal xa_obj_wasm_memory_size(auto acc) {
  return al_cons(int64_t{0}, al_cons(int64_t{63}, acc));
}

/// Emit `memory.grow 0`.
[[nodiscard]] AlVal xa_obj_wasm_memory_grow(auto acc) {
  return al_cons(int64_t{0}, al_cons(int64_t{64}, acc));
}

/// Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`.
[[nodiscard]] AlVal xa_obj_wasm_fc(auto sub, auto acc) {
  return xa_obj_wasm_uleb(sub, al_cons(int64_t{252}, acc));
}

/// Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes).
[[nodiscard]] AlVal xa_obj_wasm_simd(auto sub, auto acc) {
  return xa_obj_wasm_uleb(sub, al_cons(int64_t{253}, acc));
}

/// Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index.
[[nodiscard]] AlVal xa_obj_wasm_simd_lane(auto sub, auto lane, auto acc) {
  return al_cons((lane & int64_t{255}), xa_obj_wasm_simd(sub, acc));
}

/// Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs.
[[nodiscard]] AlVal xa_obj_wasm_simd_bytes(auto sub, auto bs, auto acc) {
  return xa_obj_wasm_bs(bs, xa_obj_wasm_simd(sub, acc));
}

/// Emit `memory.copy 0 0`.
[[nodiscard]] AlVal xa_obj_wasm_memory_copy(auto acc) {
  return al_cons(int64_t{0}, al_cons(int64_t{0}, xa_obj_wasm_fc(int64_t{10}, acc)));
}

/// Emit `memory.fill 0`.
[[nodiscard]] AlVal xa_obj_wasm_memory_fill(auto acc) {
  return al_cons(int64_t{0}, xa_obj_wasm_fc(int64_t{11}, acc));
}

/// Emit legacy-EH `try` with a block type.
[[nodiscard]] AlVal xa_obj_wasm_try(auto bt, auto acc) {
  return al_cons(bt, al_cons(int64_t{6}, acc));
}

/// Emit legacy-EH `catch tag`.
[[nodiscard]] AlVal xa_obj_wasm_catch(auto tag, auto acc) {
  return xa_obj_wasm_uleb(tag, al_cons(int64_t{7}, acc));
}

/// Emit legacy-EH `catch_all`.
[[nodiscard]] AlVal xa_obj_wasm_catch_all(auto acc) {
  return al_cons(int64_t{25}, acc);
}

/// Emit legacy-EH `throw tag`.
[[nodiscard]] AlVal xa_obj_wasm_throw(auto tag, auto acc) {
  return xa_obj_wasm_uleb(tag, al_cons(int64_t{8}, acc));
}

/// Emit legacy-EH `rethrow depth`.
[[nodiscard]] AlVal xa_obj_wasm_rethrow(auto d, auto acc) {
  return xa_obj_wasm_uleb(d, al_cons(int64_t{9}, acc));
}

/// Fetch an alist entry value from a module spec, or nil.
[[nodiscard]] AlVal xa_obj_wasm_spec_get(auto spec, auto k) {
  if (al_is_null(spec)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(spec)), k)) {
    return al_tail(al_head(spec));
  } else {
    return xa_obj_wasm_spec_get(al_tail(spec), k);
  }
}

/// Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_valtypes(auto vs, auto acc) {
  return xa_obj_wasm_bs(vs, xa_obj_wasm_uleb(xa_obj_wasm_len(vs), acc));
}

/// Encode the type section entries.
[[nodiscard]] AlVal xa_obj_wasm_enc_types(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto t0 = al_head(ts);
    return xa_obj_wasm_enc_types(
      al_tail(ts),
      xa_obj_wasm_valtypes(
        al_nth(int64_t{1}, t0),
        xa_obj_wasm_valtypes(al_nth(int64_t{0}, t0), al_cons(int64_t{96}, acc))
      )
    );
  }
}

/// Encode function import entries.
[[nodiscard]] AlVal xa_obj_wasm_enc_imports(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    const auto i0 = al_head(is);
    return xa_obj_wasm_enc_imports(
      al_tail(is),
      xa_obj_wasm_uleb(
        al_nth(int64_t{2}, i0),
        al_cons(int64_t{0}, xa_obj_wasm_name(al_nth(int64_t{1}, i0), xa_obj_wasm_name(al_nth(int64_t{0}, i0), acc)))
      )
    );
  }
}

/// Validate non-shared linear memory limits (1 <= mn <= mx <= 65536).
[[nodiscard]] AlVal xa_obj_wasm_check_mem_limits(auto mn, auto mx) {
  if ((!al_is_int(mn)) || (mn < int64_t{1})) {
    throw std::runtime_error(al_str(al_cat("xa-obj-wasm: invalid memory min pages ", al_str(mn))));
  } else if ((!al_is_int(mx)) || (mx < mn) || (mx > int64_t{65536})) {
    throw std::runtime_error(al_str(al_cat("xa-obj-wasm: invalid memory max pages ", al_str(mx), " (min ", al_str(mn), ")")));
  } else {
    return true;
  }
}

/// Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max).
[[nodiscard]] AlVal xa_obj_wasm_enc_mem_import(auto mi, auto acc) {
  const auto md = al_nth(int64_t{0}, mi);
  const auto fl = al_nth(int64_t{1}, mi);
  const auto mn = al_nth(int64_t{2}, mi);
  const auto mx = al_nth(int64_t{3}, mi);
  if ((!al_is_str(md)) || (al_len(md) == int64_t{0})) {
    throw std::runtime_error(al_str("xa-obj-wasm: mem-import module must be a non-empty string"));
  } else if ((!al_is_str(fl)) || (al_len(fl) == int64_t{0})) {
    throw std::runtime_error(al_str("xa-obj-wasm: mem-import field must be a non-empty string"));
  } else {
    (void)(xa_obj_wasm_check_mem_limits(mn, mx));
    return xa_obj_wasm_limits(
      mn,
      mx,
      al_cons(int64_t{2}, xa_obj_wasm_name(fl, xa_obj_wasm_name(md, acc)))
    );
  }
}

/// Encode the function section (type index per defined function).
[[nodiscard]] AlVal xa_obj_wasm_enc_funcsec(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    return xa_obj_wasm_enc_funcsec(
      al_tail(fs),
      xa_obj_wasm_uleb(al_nth(int64_t{0}, al_head(fs)), acc)
    );
  }
}

/// Encode resizable limits (min, optional max).
[[nodiscard]] AlVal xa_obj_wasm_limits(auto mn, auto mx, auto acc) {
  if (al_is_null(mx)) {
    return xa_obj_wasm_uleb(mn, al_cons(int64_t{0}, acc));
  } else {
    return xa_obj_wasm_uleb(mx, xa_obj_wasm_uleb(mn, al_cons(int64_t{1}, acc)));
  }
}

/// Encode global entries.
[[nodiscard]] AlVal xa_obj_wasm_enc_globals(auto gs, auto acc) {
  if (al_is_null(gs)) {
    return acc;
  } else {
    const auto g = al_head(gs);
    return xa_obj_wasm_enc_globals(
      al_tail(gs),
      al_cons(int64_t{11}, xa_obj_wasm_bs(
        al_nth(int64_t{2}, g),
        al_cons((al_truthy(al_nth(int64_t{1}, g)) ? int64_t{1} : int64_t{0}), al_cons(al_nth(int64_t{0}, g), acc))
      ))
    );
  }
}

/// Reject duplicate names across all export kinds before producing an invalid module.
[[nodiscard]] AlVal xa_obj_wasm_check_exports(auto es, auto seen) {
  if (al_is_null(es)) {
    return true;
  } else {
    const auto name = al_nth(int64_t{0}, al_head(es));
    if (al_has(seen, name)) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: duplicate export name ", name)));
    } else {
      return xa_obj_wasm_check_exports(al_tail(es), al_put(seen, name, true));
    }
  }
}

/// Encode export entries.
[[nodiscard]] AlVal xa_obj_wasm_enc_exports(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_obj_wasm_enc_exports(
      al_tail(es),
      xa_obj_wasm_uleb(
        al_nth(int64_t{2}, e),
        al_cons(al_nth(int64_t{1}, e), xa_obj_wasm_name(al_nth(int64_t{0}, e), acc))
      )
    );
  }
}

/// Encode a list of unsigned indices (length-prefixed).
[[nodiscard]] AlVal xa_obj_wasm_idx_vec(auto xs, auto acc) {
  return xa_obj_wasm_idx_loop(xs, xa_obj_wasm_uleb(xa_obj_wasm_len(xs), acc));
}

/// Encode each index of an index vector.
[[nodiscard]] AlVal xa_obj_wasm_idx_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_wasm_idx_loop(al_tail(xs), xa_obj_wasm_uleb(al_head(xs), acc));
  }
}

/// Encode active element segments for table 0 (flags 0, i32.const offset).
[[nodiscard]] AlVal xa_obj_wasm_enc_elems(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_obj_wasm_enc_elems(
      al_tail(es),
      xa_obj_wasm_idx_vec(
        al_nth(int64_t{1}, e),
        al_cons(int64_t{11}, xa_obj_wasm_i32_const(al_nth(int64_t{0}, e), al_cons(int64_t{0}, acc)))
      )
    );
  }
}

/// Encode active data segments for memory 0 (flags 0, i32.const offset).
[[nodiscard]] AlVal xa_obj_wasm_enc_datas(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    const auto d = al_head(ds);
    const auto bs = al_nth(int64_t{1}, d);
    return xa_obj_wasm_enc_datas(
      al_tail(ds),
      xa_obj_wasm_bs(
        bs,
        xa_obj_wasm_uleb(
          xa_obj_wasm_len(bs),
          al_cons(int64_t{11}, xa_obj_wasm_i32_const(al_nth(int64_t{0}, d), al_cons(int64_t{0}, acc)))
        )
      )
    );
  }
}

/// Compress a list of local valtypes into (count type) runs (reversed run list).
[[nodiscard]] AlVal xa_obj_wasm_local_runs(auto ls, auto cur, auto cnt, auto acc) {
  if (al_is_null(ls)) {
    if (cnt > int64_t{0}) {
      return al_cons(al_list(cnt, cur), acc);
    } else {
      return acc;
    }
  } else if ((cnt > int64_t{0}) && al_equal(al_head(ls), cur)) {
    return xa_obj_wasm_local_runs(al_tail(ls), cur, al_fx_add(cnt, int64_t{1}), acc);
  } else {
    return xa_obj_wasm_local_runs(
      al_tail(ls),
      al_head(ls),
      int64_t{1},
      al_if((cnt > int64_t{0}), [&]() { return al_cons(al_list(cnt, cur), acc); }, [&]() { return acc; })
    );
  }
}

/// Encode local declaration runs (already in forward order).
[[nodiscard]] AlVal xa_obj_wasm_enc_local_runs(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_obj_wasm_enc_local_runs(
      al_tail(rs),
      al_cons(al_nth(int64_t{1}, al_head(rs)), xa_obj_wasm_uleb(al_nth(int64_t{0}, al_head(rs)), acc))
    );
  }
}

/// Encode one function body (locals + instructions + end) as a size-prefixed entry.
[[nodiscard]] AlVal xa_obj_wasm_enc_body(auto f, auto acc) {
  const auto runs = al_reverse(xa_obj_wasm_local_runs(al_nth(int64_t{1}, f), int64_t{0}, int64_t{0}, nullptr));
  const auto hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), nullptr));
  const auto body = al_nth(int64_t{2}, f);
  const auto sz = al_fx_add(al_fx_add(xa_obj_wasm_len(hdr), xa_obj_wasm_len(body)), int64_t{1});
  return al_cons(int64_t{11}, xa_obj_wasm_bs(body, xa_obj_wasm_bs(al_reverse(hdr), xa_obj_wasm_uleb(sz, acc))));
}

/// Encode all function bodies of the code section.
[[nodiscard]] AlVal xa_obj_wasm_enc_code(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    return xa_obj_wasm_enc_code(al_tail(fs), xa_obj_wasm_enc_body(al_head(fs), acc));
  }
}

/// Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`.
[[nodiscard]] AlVal xa_obj_wasm_code_spans_loop(auto fs, auto off, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto runs = al_reverse(xa_obj_wasm_local_runs(al_nth(int64_t{1}, f), int64_t{0}, int64_t{0}, nullptr));
    const auto hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), nullptr));
    const auto hlen = xa_obj_wasm_len(hdr);
    const auto blen = xa_obj_wasm_len(al_nth(int64_t{2}, f));
    const auto sz = al_fx_add(al_fx_add(hlen, blen), int64_t{1});
    const auto suleb = xa_obj_wasm_len(xa_obj_wasm_uleb(sz, nullptr));
    const auto cstart = al_fx_add(al_fx_add(off, suleb), hlen);
    const auto clen = al_fx_add(blen, int64_t{1});
    return xa_obj_wasm_code_spans_loop(
      al_tail(fs),
      al_fx_add(al_fx_add(off, suleb), sz),
      al_cons(al_cons(cstart, clen), acc)
    );
  }
}

/// Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs).
[[nodiscard]] AlVal xa_obj_wasm_code_spans(auto fs) {
  return xa_obj_wasm_code_spans_loop(
    fs,
    xa_obj_wasm_len(xa_obj_wasm_uleb(xa_obj_wasm_len(fs), nullptr)),
    nullptr
  );
}

/// Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed.
[[nodiscard]] AlVal xa_obj_wasm_enc_fnames(auto ns, auto i, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else if (al_is_null(al_head(ns))) {
    return xa_obj_wasm_enc_fnames(al_tail(ns), al_fx_add(i, int64_t{1}), acc);
  } else {
    return xa_obj_wasm_enc_fnames(
      al_tail(ns),
      al_fx_add(i, int64_t{1}),
      xa_obj_wasm_name(al_head(ns), xa_obj_wasm_uleb(i, acc))
    );
  }
}

/// Number of non-nil names in ns.
[[nodiscard]] AlVal xa_obj_wasm_named_count(auto ns, auto n) {
  if (al_is_null(ns)) {
    return n;
  } else if (al_is_null(al_head(ns))) {
    return xa_obj_wasm_named_count(al_tail(ns), n);
  } else {
    return xa_obj_wasm_named_count(al_tail(ns), al_fx_add(n, int64_t{1}));
  }
}

/// Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil.
[[nodiscard]] AlVal xa_obj_wasm_section(auto id, auto content_rev, auto emit_p, auto acc) {
  if (!al_truthy(emit_p)) {
    return acc;
  } else {
    return xa_obj_wasm_bs(
      al_reverse(content_rev),
      xa_obj_wasm_uleb(xa_obj_wasm_len(content_rev), al_cons(id, acc))
    );
  }
}

/// Encode a module spec alist into the forward byte list of a binary .wasm module.
[[nodiscard]] AlVal xa_obj_wasm_emit(auto spec) {
  const auto types = xa_obj_wasm_spec_get(spec, al_sym("types"));
  const auto imports = xa_obj_wasm_spec_get(spec, al_sym("imports"));
  const auto funcs = xa_obj_wasm_spec_get(spec, al_sym("funcs"));
  const auto table = xa_obj_wasm_spec_get(spec, al_sym("table"));
  const auto memory = xa_obj_wasm_spec_get(spec, al_sym("memory"));
  const auto mem_import = xa_obj_wasm_spec_get(spec, al_sym("mem-import"));
  (void)([&]() -> AlVal {
    if ((!al_is_null(memory)) && (!al_is_null(mem_import))) {
      throw std::runtime_error(al_str("xa-obj-wasm: cannot both import and define linear memory"));
    } else {
      return true;
    }
  }());
  (void)(al_if(al_is_null(memory), [&]() { return true; }, [&]() { return xa_obj_wasm_check_mem_limits(al_nth(int64_t{0}, memory), al_nth(int64_t{1}, memory)); }));
  const auto imp_cnt = al_fx_add(xa_obj_wasm_len(imports), (al_is_null(mem_import) ? int64_t{0} : int64_t{1}));
  const auto imp_body = [&]() -> AlVal {
    if (imp_cnt == int64_t{0}) {
      return nullptr;
    } else {
      const auto b0 = xa_obj_wasm_enc_imports(imports, xa_obj_wasm_uleb(imp_cnt, nullptr));
      if (al_is_null(mem_import)) {
        return b0;
      } else {
        return xa_obj_wasm_enc_mem_import(mem_import, b0);
      }
    }
  }();
  const auto tags = xa_obj_wasm_spec_get(spec, al_sym("tags"));
  const auto globals = xa_obj_wasm_spec_get(spec, al_sym("globals"));
  const auto exports = xa_obj_wasm_spec_get(spec, al_sym("exports"));
  (void)(xa_obj_wasm_check_exports(exports, AlMap{}));
  const auto start = xa_obj_wasm_spec_get(spec, al_sym("start"));
  const auto elems = xa_obj_wasm_spec_get(spec, al_sym("elems"));
  const auto datas = xa_obj_wasm_spec_get(spec, al_sym("datas"));
  const auto names = xa_obj_wasm_spec_get(spec, al_sym("names"));
  (void)([&]() -> AlVal {
    if (xa_obj_wasm_len(names) > al_fx_add(xa_obj_wasm_len(imports), xa_obj_wasm_len(funcs))) {
      throw std::runtime_error(al_str("wasm name section: function index out of range"));
    } else {
      return true;
    }
  }());
  const auto customs = xa_obj_wasm_spec_get(spec, al_sym("customs"));
  const auto a0 = xa_obj_wasm_bs(
    al_list(
      int64_t{0},
      int64_t{97},
      int64_t{115},
      int64_t{109},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ),
    nullptr
  );
  const auto a1 = xa_obj_wasm_section(
    int64_t{1},
    xa_obj_wasm_enc_types(types, xa_obj_wasm_uleb(xa_obj_wasm_len(types), nullptr)),
    (!al_is_null(types)),
    a0
  );
  const auto a2 = xa_obj_wasm_section(int64_t{2}, imp_body, (imp_cnt > int64_t{0}), a1);
  const auto a3 = xa_obj_wasm_section(
    int64_t{3},
    xa_obj_wasm_enc_funcsec(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), nullptr)),
    (!al_is_null(funcs)),
    a2
  );
  const auto a4 = xa_obj_wasm_section(
    int64_t{4},
    [&]() -> AlVal {
      if (al_is_null(table)) {
        return nullptr;
      } else {
        return xa_obj_wasm_limits(
          al_nth(int64_t{0}, table),
          al_nth(int64_t{1}, table),
          al_list(int64_t{112}, int64_t{1})
        );
      }
    }(),
    (!al_is_null(table)),
    a3
  );
  const auto a5 = xa_obj_wasm_section(
    int64_t{5},
    [&]() -> AlVal {
      if (al_is_null(memory)) {
        return nullptr;
      } else {
        return xa_obj_wasm_limits(
          al_nth(int64_t{0}, memory),
          al_nth(int64_t{1}, memory),
          al_list(int64_t{1})
        );
      }
    }(),
    (!al_is_null(memory)),
    a4
  );
  const auto a5t = xa_obj_wasm_section(
    int64_t{13},
    xa_obj_wasm_enc_tags(tags, xa_obj_wasm_uleb(xa_obj_wasm_len(tags), nullptr)),
    (!al_is_null(tags)),
    a5
  );
  const auto a6 = xa_obj_wasm_section(
    int64_t{6},
    xa_obj_wasm_enc_globals(globals, xa_obj_wasm_uleb(xa_obj_wasm_len(globals), nullptr)),
    (!al_is_null(globals)),
    a5t
  );
  const auto a7 = xa_obj_wasm_section(
    int64_t{7},
    xa_obj_wasm_enc_exports(exports, xa_obj_wasm_uleb(xa_obj_wasm_len(exports), nullptr)),
    (!al_is_null(exports)),
    a6
  );
  const auto a8 = xa_obj_wasm_section(
    int64_t{8},
    al_if(al_is_null(start), [&]() { return nullptr; }, [&]() { return xa_obj_wasm_uleb(start, nullptr); }),
    (!al_is_null(start)),
    a7
  );
  const auto a9 = xa_obj_wasm_section(
    int64_t{9},
    xa_obj_wasm_enc_elems(elems, xa_obj_wasm_uleb(xa_obj_wasm_len(elems), nullptr)),
    (!al_is_null(elems)),
    a8
  );
  const auto a10 = xa_obj_wasm_section(
    int64_t{10},
    xa_obj_wasm_enc_code(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), nullptr)),
    (!al_is_null(funcs)),
    a9
  );
  const auto a11 = xa_obj_wasm_section(
    int64_t{11},
    xa_obj_wasm_enc_datas(datas, xa_obj_wasm_uleb(xa_obj_wasm_len(datas), nullptr)),
    (!al_is_null(datas)),
    a10
  );
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    if (al_is_null(names)) {
      return a11;
    } else {
      const auto sub = xa_obj_wasm_enc_fnames(
        names,
        int64_t{0},
        xa_obj_wasm_uleb(xa_obj_wasm_named_count(names, int64_t{0}), nullptr)
      );
      const auto sub1 = xa_obj_wasm_bs(
        al_reverse(sub),
        xa_obj_wasm_uleb(xa_obj_wasm_len(sub), al_list(int64_t{1}))
      );
      const auto content = xa_obj_wasm_name("name", nullptr);
      return xa_obj_wasm_section(int64_t{0}, xa_obj_wasm_bs(al_reverse(sub1), content), true, a11);
    }
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_enc_customs(customs, _x_th_1);
  return al_reverse(_x_th_2);
}

/// Append custom sections (name, raw string payload).
[[nodiscard]] AlVal xa_obj_wasm_enc_customs(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto c = al_head(cs);
    return xa_obj_wasm_enc_customs(
      al_tail(cs),
      xa_obj_wasm_section(
        int64_t{0},
        xa_obj_wasm_str_bytes(
          al_nth(int64_t{1}, c),
          int64_t{0},
          al_len(al_nth(int64_t{1}, c)),
          xa_obj_wasm_name(al_nth(int64_t{0}, c), nullptr)
        ),
        true,
        acc
      )
    );
  }
}

/// Encode exception tag entries (attribute 0 = exception, function type index).
[[nodiscard]] AlVal xa_obj_wasm_enc_tags(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_obj_wasm_enc_tags(
      al_tail(ts),
      xa_obj_wasm_uleb(al_head(ts), al_cons(int64_t{0}, acc))
    );
  }
}

/// Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
/// 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
[[nodiscard]] AlVal xa_obj_wasm_pp_shape(auto op) {
  if ((op <= int64_t{1}) ||
    (op == int64_t{5}) ||
    (op == int64_t{11}) ||
    (op == int64_t{15}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27})) {
    return int64_t{0};
  } else if (((op >= int64_t{2}) && (op <= int64_t{4})) || (op == int64_t{6})) {
    return int64_t{1};
  } else if (((op >= int64_t{7}) && (op <= int64_t{9})) ||
    (op == int64_t{12}) ||
    (op == int64_t{13}) ||
    (op == int64_t{16}) ||
    (op == int64_t{18})) {
    return int64_t{1};
  } else if (op == int64_t{14}) {
    return int64_t{9};
  } else if ((op == int64_t{17}) || (op == int64_t{19})) {
    return int64_t{2};
  } else if ((op >= int64_t{32}) && (op <= int64_t{38})) {
    return int64_t{1};
  } else if ((op >= int64_t{40}) && (op <= int64_t{62})) {
    return int64_t{2};
  } else if ((op == int64_t{63}) || (op == int64_t{64})) {
    return int64_t{3};
  } else if ((op == int64_t{65}) || (op == int64_t{66})) {
    return int64_t{1};
  } else if (op == int64_t{67}) {
    return int64_t{4};
  } else if (op == int64_t{68}) {
    return int64_t{8};
  } else if ((op >= int64_t{69}) && (op <= int64_t{196})) {
    return int64_t{0};
  } else if (op == int64_t{208}) {
    return int64_t{3};
  } else if (op == int64_t{209}) {
    return int64_t{0};
  } else if (op == int64_t{210}) {
    return int64_t{1};
  } else if (op == int64_t{252}) {
    return int64_t{10};
  } else if (op == int64_t{253}) {
    return int64_t{11};
  } else {
    return int64_t{-1};
  }
}

/// Read one unsigned LEB128 from a forward byte list, returning (value . rest).
[[nodiscard]] AlVal xa_obj_wasm_pp_uleb(auto xs, auto v, auto sh) {
  const auto b = al_head(xs);
  if ((b & int64_t{128}) == int64_t{0}) {
    return al_cons((v + (b * sh)), al_tail(xs));
  } else {
    return xa_obj_wasm_pp_uleb(al_tail(xs), (v + ((b & int64_t{127}) * sh)), (sh * int64_t{128}));
  }
}

/// Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc).
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_leb(auto xs, auto acc) {
  if ((al_head(xs) & int64_t{128}) == int64_t{0}) {
    return al_cons(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return xa_obj_wasm_pp_copy_leb(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc).
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_n(auto xs, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(xs, acc);
  } else {
    return xa_obj_wasm_pp_copy_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc).
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_lebs(auto xs, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_cons(xs, acc);
  } else {
    const auto r = xa_obj_wasm_pp_copy_leb(xs, acc);
    return xa_obj_wasm_pp_copy_lebs(al_head(r), al_fx_sub(k, int64_t{1}), al_tail(r));
  }
}

/// Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
/// stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
/// (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_simd(auto sub, auto xs, auto acc) {
  if ((sub <= int64_t{11}) || (sub == int64_t{92}) || (sub == int64_t{93})) {
    return xa_obj_wasm_pp_copy_lebs(xs, int64_t{2}, acc);
  } else if ((sub == int64_t{12}) || (sub == int64_t{13})) {
    return xa_obj_wasm_pp_copy_n(xs, int64_t{16}, acc);
  } else if ((sub >= int64_t{21}) && (sub <= int64_t{34})) {
    return xa_obj_wasm_pp_copy_n(xs, int64_t{1}, acc);
  } else if ((sub >= int64_t{84}) && (sub <= int64_t{91})) {
    const auto r = xa_obj_wasm_pp_copy_lebs(xs, int64_t{2}, acc);
    return xa_obj_wasm_pp_copy_n(al_head(r), int64_t{1}, al_tail(r));
  } else if (sub <= int64_t{255}) {
    return al_cons(xs, acc);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-wasm: undecodable SIMD128 opcode ", al_str(sub))));
  }
}

/// Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_prefixed(auto op, auto xs, auto acc) {
  const auto sv = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
  const auto sub = al_head(sv);
  const auto r = xa_obj_wasm_pp_copy_leb(xs, acc);
  if ((op == int64_t{252}) && (sub <= int64_t{7})) {
    return r;
  } else if ((op == int64_t{252}) && (sub == int64_t{8})) {
    const auto r2 = xa_obj_wasm_pp_copy_leb(al_head(r), al_tail(r));
    return xa_obj_wasm_pp_copy_n(al_head(r2), int64_t{1}, al_tail(r2));
  } else if ((op == int64_t{252}) && (sub == int64_t{9})) {
    return xa_obj_wasm_pp_copy_leb(al_head(r), al_tail(r));
  } else if ((op == int64_t{252}) && (sub == int64_t{10})) {
    return xa_obj_wasm_pp_copy_n(al_head(r), int64_t{2}, al_tail(r));
  } else if ((op == int64_t{252}) && (sub == int64_t{11})) {
    return xa_obj_wasm_pp_copy_n(al_head(r), int64_t{1}, al_tail(r));
  } else if (op == int64_t{253}) {
    return xa_obj_wasm_pp_copy_simd(sub, al_head(r), al_tail(r));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-wasm: undecodable prefixed opcode ", al_str(op), " ", al_str(sub))));
  }
}

/// Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc).
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_imm(auto op, auto xs, auto acc) {
  const auto sh = xa_obj_wasm_pp_shape(op);
  if (sh == int64_t{0}) {
    return al_cons(xs, acc);
  } else if (sh == int64_t{1}) {
    return xa_obj_wasm_pp_copy_leb(xs, acc);
  } else if (sh == int64_t{2}) {
    return xa_obj_wasm_pp_copy_lebs(xs, int64_t{2}, acc);
  } else if (sh == int64_t{3}) {
    return xa_obj_wasm_pp_copy_n(xs, int64_t{1}, acc);
  } else if ((sh == int64_t{4}) || (sh == int64_t{8})) {
    return xa_obj_wasm_pp_copy_n(xs, sh, acc);
  } else if (sh == int64_t{9}) {
    return xa_obj_wasm_pp_copy_lebs(
      xs,
      al_fx_add(al_head(xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1})), int64_t{2}),
      acc
    );
  } else if (sh >= int64_t{10}) {
    return xa_obj_wasm_pp_copy_prefixed(op, xs, acc);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-wasm: undecodable opcode ", al_str(op))));
  }
}

/// Increment the integer count of key k in map m.
[[nodiscard]] AlVal xa_obj_wasm_pp_inc(auto m, auto k) {
  const auto c = al_get(m, k);
  return al_put(m, k, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
}

/// True when body stream item `x` is a zero-width `(dbg src)` marker.
[[nodiscard]] AlVal xa_obj_wasm_pp_dbg_p(auto x) {
  return (al_is_pair(x) && al_eq(al_head(x), al_sym("dbg")));
}

/// Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`.
[[nodiscard]] AlVal xa_obj_wasm_pp_skip_dbg(auto xs, auto acc) {
  if (al_is_pair(xs) && al_truthy(xa_obj_wasm_pp_dbg_p(al_head(xs)))) {
    return xa_obj_wasm_pp_skip_dbg(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return al_cons(xs, acc);
  }
}

/// Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_top(auto acc) {
  return xa_obj_wasm_pp_inv_top_loop(acc, nullptr);
}

/// Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`.
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_top_loop(auto acc, auto ds) {
  if (al_is_pair(acc) && al_truthy(xa_obj_wasm_pp_dbg_p(al_head(acc)))) {
    return xa_obj_wasm_pp_inv_top_loop(al_tail(acc), al_cons(al_head(acc), ds));
  } else {
    return xa_obj_wasm_pp_revcat(ds, al_cons(xa_obj_wasm_pp_inv_cmp(al_head(acc)), al_tail(acc)));
  }
}

/// Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
[[nodiscard]] AlVal xa_obj_wasm_pp_drop_top(auto acc) {
  return xa_obj_wasm_pp_drop_top_loop(acc, nullptr);
}

/// Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`.
[[nodiscard]] AlVal xa_obj_wasm_pp_drop_top_loop(auto acc, auto ds) {
  if (al_is_pair(acc) && al_truthy(xa_obj_wasm_pp_dbg_p(al_head(acc)))) {
    return xa_obj_wasm_pp_drop_top_loop(al_tail(acc), al_cons(al_head(acc), ds));
  } else {
    return xa_obj_wasm_pp_revcat(ds, al_tail(acc));
  }
}

/// Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body.
[[nodiscard]] AlVal xa_obj_wasm_pp_scan(auto xs, auto gets, auto writes, auto ntbr, auto last) {
  if (al_is_null(xs)) {
    return al_list(gets, writes, ntbr, last);
  } else if (al_is_pair(al_head(xs))) {
    if (al_eq(al_head(al_head(xs)), al_sym("tbr"))) {
      return xa_obj_wasm_pp_scan(al_tail(xs), gets, writes, al_fx_add(ntbr, int64_t{1}), int64_t{-1});
    } else if (al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
      return xa_obj_wasm_pp_scan(al_tail(xs), gets, writes, ntbr, last);
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-wasm: unexpected body placeholder ", al_str(al_head(xs)))));
    }
  } else if ((al_head(xs) >= int64_t{32}) && (al_head(xs) <= int64_t{34})) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    if (al_head(xs) == int64_t{32}) {
      return xa_obj_wasm_pp_scan(
        al_tail(r),
        xa_obj_wasm_pp_inc(gets, al_head(r)),
        writes,
        ntbr,
        int64_t{32}
      );
    } else {
      return xa_obj_wasm_pp_scan(
        al_tail(r),
        gets,
        xa_obj_wasm_pp_inc(writes, al_head(r)),
        ntbr,
        al_head(xs)
      );
    }
  } else {
    return xa_obj_wasm_pp_scan(
      al_head(xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr)),
      gets,
      writes,
      ntbr,
      al_head(xs)
    );
  }
}

/// End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_barrier_p(auto op) {
  return ((op == int64_t{0}) ||
    ((op >= int64_t{2}) && (op <= int64_t{15})) ||
    (op == int64_t{18}) ||
    (op == int64_t{19}) ||
    (op == int64_t{25}));
}

/// Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_dst(auto xs) {
  const auto s = al_head(xa_obj_wasm_pp_skip_dbg(xs, nullptr));
  if (al_is_pair(s) && (!al_is_pair(al_head(s))) && (al_head(s) == int64_t{33})) {
    return xa_obj_wasm_pp_uleb(al_tail(s), int64_t{0}, int64_t{1});
  } else {
    return nullptr;
  }
}

/// Find single-read, single-write copies whose use is in the same region and sees the original source version.
/// A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
[[nodiscard]] AlVal xa_obj_wasm_pp_copies(auto xs, auto np, auto gets, auto writes, auto versions, auto pending, auto copies) {
  if (al_is_null(xs)) {
    return copies;
  } else if (al_is_pair(al_head(xs))) {
    return xa_obj_wasm_pp_copies(al_tail(xs), np, gets, writes, versions, pending, copies);
  } else if (al_head(xs) == int64_t{32}) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto v = al_head(r);
    const auto p = al_get(pending, v);
    const auto dst = al_if(al_is_null(p), [&]() { return xa_obj_wasm_pp_copy_dst(al_tail(r)); }, [&]() { return nullptr; });
    if ((!al_is_null(p)) && al_eq(al_tail(p), al_get(versions, al_head(p)))) {
      return xa_obj_wasm_pp_copies(
        al_tail(r),
        np,
        gets,
        writes,
        versions,
        pending,
        al_put(copies, v, al_head(p))
      );
    } else if ((!al_is_null(dst)) &&
      (al_head(dst) >= np) &&
      (!(v == al_head(dst))) &&
      al_eq(al_get(gets, al_head(dst)), int64_t{1}) &&
      al_eq(al_get(writes, al_head(dst)), int64_t{1})) {
      return xa_obj_wasm_pp_copies(
        al_tail(dst),
        np,
        gets,
        writes,
        xa_obj_wasm_pp_inc(versions, al_head(dst)),
        al_put(pending, al_head(dst), al_cons(v, al_get(versions, v))),
        copies
      );
    } else {
      return xa_obj_wasm_pp_copies(al_tail(r), np, gets, writes, versions, pending, copies);
    }
  } else if ((al_head(xs) == int64_t{33}) || (al_head(xs) == int64_t{34})) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    return xa_obj_wasm_pp_copies(
      al_tail(r),
      np,
      gets,
      writes,
      xa_obj_wasm_pp_inc(versions, al_head(r)),
      pending,
      copies
    );
  } else {
    const auto rest = al_head(xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr));
    if (al_truthy(xa_obj_wasm_pp_copy_barrier_p(al_head(xs)))) {
      return xa_obj_wasm_pp_copies(rest, np, gets, writes, AlMap{}, AlMap{}, copies);
    } else {
      return xa_obj_wasm_pp_copies(rest, np, gets, writes, versions, pending, copies);
    }
  }
}

/// Emit a pending `local.set` (pend >= 0) onto the reversed accumulator.
[[nodiscard]] AlVal xa_obj_wasm_pp_flush(auto pend, auto acc) {
  if (pend < int64_t{0}) {
    return acc;
  } else {
    return xa_obj_wasm_pp_lop(int64_t{33}, pend, acc);
  }
}

/// Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix.
[[nodiscard]] AlVal xa_obj_wasm_pp_lop(auto op, auto v, auto acc) {
  return al_cons(al_list(al_sym("loc"), op, v), acc);
}

/// Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks.
[[nodiscard]] AlVal xa_obj_wasm_pp_lbl(auto v, auto d, auto w) {
  if (v >= d) {
    return al_fx_add(v, w);
  } else {
    return v;
  }
}

/// Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc).
[[nodiscard]] AlVal xa_obj_wasm_pp_brt(auto xs, auto k, auto d, auto w, auto acc) {
  if (k <= int64_t{0}) {
    return al_cons(xs, acc);
  } else {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_obj_wasm_pp_brt(
      al_tail(r),
      al_fx_sub(k, int64_t{1}),
      d,
      w,
      xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(al_head(r), d, w), acc)
    );
  }
}

/// Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1.
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp(auto op) {
  if ((op == int64_t{70}) || (op == int64_t{81})) {
    return al_fx_add(op, int64_t{1});
  } else if ((op == int64_t{71}) || (op == int64_t{82})) {
    return al_fx_sub(op, int64_t{1});
  } else if (((op >= int64_t{72}) && (op <= int64_t{75})) ||
    ((op >= int64_t{83}) && (op <= int64_t{86}))) {
    return xa_obj_wasm_pp_inv_cmp_lo(op);
  } else if (((op >= int64_t{76}) && (op <= int64_t{79})) ||
    ((op >= int64_t{87}) && (op <= int64_t{90}))) {
    return xa_obj_wasm_pp_inv_cmp_hi(op);
  } else {
    return int64_t{-1};
  }
}

/// lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88).
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp_lo(auto op) {
  const auto k = al_if((op < int64_t{80}), [&]() { return al_fx_sub(op, int64_t{72}); }, [&]() { return al_fx_sub(op, int64_t{83}); });
  const auto base = ((op < int64_t{80}) ? int64_t{76} : int64_t{87});
  return al_fx_add(base, [&]() -> AlVal {
    if (k == int64_t{0}) {
      return int64_t{2};
    } else if (k == int64_t{1}) {
      return int64_t{3};
    } else if (k == int64_t{2}) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  }());
}

/// le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84).
[[nodiscard]] AlVal xa_obj_wasm_pp_inv_cmp_hi(auto op) {
  const auto k = al_if((op < int64_t{80}), [&]() { return al_fx_sub(op, int64_t{76}); }, [&]() { return al_fx_sub(op, int64_t{87}); });
  const auto base = ((op < int64_t{80}) ? int64_t{72} : int64_t{83});
  return al_fx_add(base, [&]() -> AlVal {
    if (k == int64_t{0}) {
      return int64_t{2};
    } else if (k == int64_t{1}) {
      return int64_t{3};
    } else if (k == int64_t{2}) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  }());
}

/// Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1.
[[nodiscard]] AlVal xa_obj_wasm_pp_swap_binop(auto op) {
  if ((op == int64_t{70}) ||
    (op == int64_t{71}) ||
    (op == int64_t{81}) ||
    (op == int64_t{82}) ||
    (op == int64_t{106}) ||
    (op == int64_t{108}) ||
    (op == int64_t{113}) ||
    (op == int64_t{114}) ||
    (op == int64_t{115}) ||
    (op == int64_t{124}) ||
    (op == int64_t{126}) ||
    (op == int64_t{131}) ||
    (op == int64_t{132}) ||
    (op == int64_t{133})) {
    return op;
  } else if ((op == int64_t{72}) ||
    (op == int64_t{73}) ||
    (op == int64_t{76}) ||
    (op == int64_t{77}) ||
    (op == int64_t{83}) ||
    (op == int64_t{84}) ||
    (op == int64_t{87}) ||
    (op == int64_t{88})) {
    return al_fx_add(op, int64_t{2});
  } else if ((op == int64_t{74}) ||
    (op == int64_t{75}) ||
    (op == int64_t{78}) ||
    (op == int64_t{79}) ||
    (op == int64_t{85}) ||
    (op == int64_t{86}) ||
    (op == int64_t{89}) ||
    (op == int64_t{90})) {
    return al_fx_sub(op, int64_t{2});
  } else {
    return int64_t{-1};
  }
}

/// Collect the set of copy-source locals that have at least one copy alias in `copies`.
[[nodiscard]] AlVal xa_obj_wasm_pp_aliased_srcs(auto ks, auto copies, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_obj_wasm_pp_aliased_srcs(
      al_tail(ks),
      copies,
      al_put(m, al_get(copies, al_head(ks)), true)
    );
  }
}

/// Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
/// Returns `(rest-after-push . emitted-rev-bytes)` or nil.
[[nodiscard]] AlVal xa_obj_wasm_pp_simple_push(auto xs, auto pend, auto lp) {
  if (al_is_null(xs) || al_is_pair(al_head(xs))) {
    return nullptr;
  } else {
    const auto op = al_head(xs);
    if ((op == int64_t{65}) || (op == int64_t{66}) || (op == int64_t{35})) {
      const auto r = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_cons(op, nullptr));
      return al_cons(al_head(r), al_tail(r));
    } else if (op == int64_t{32}) {
      const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
      const auto src = al_get(al_nth(int64_t{1}, lp), al_head(r));
      const auto u = al_if(al_is_null(src), [&]() { return al_head(r); }, [&]() { return src; });
      if ((al_head(r) == pend) || (u == pend) || (!al_is_null(xa_obj_wasm_pp_copy_dst(al_tail(r))))) {
        return nullptr;
      } else {
        return al_cons(al_tail(r), xa_obj_wasm_pp_lop(int64_t{32}, u, nullptr));
      }
    } else {
      return nullptr;
    }
  }
}

/// Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
/// Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
[[nodiscard]] AlVal xa_obj_wasm_pp_match_spg(auto xs, auto pend, auto lp) {
  if ((pend < int64_t{0}) ||
    (!(al_eq(al_get(al_nth(int64_t{0}, lp), pend), int64_t{1}))) ||
    (!(al_is_null(al_get(al_nth(int64_t{2}, lp), pend))))) {
    return nullptr;
  } else {
    const auto p = xa_obj_wasm_pp_simple_push(xs, pend, lp);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_head(p), nullptr);
      const auto r1 = al_head(sk1);
      if (al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{32})) {
        const auto g = xa_obj_wasm_pp_uleb(al_tail(r1), int64_t{0}, int64_t{1});
        const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(g), al_tail(sk1));
        const auto r2 = al_head(sk2);
        if ((al_head(g) == pend) && al_is_pair(r2) && (!al_is_pair(al_head(r2)))) {
          const auto sw = xa_obj_wasm_pp_swap_binop(al_head(r2));
          if (sw >= int64_t{0}) {
            return al_list(al_tail(r2), sw, xa_obj_wasm_pp_revcat(al_reverse(al_tail(sk2)), al_tail(p)));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
/// `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
[[nodiscard]] AlVal xa_obj_wasm_pp_rw(auto xs, auto lp, auto d, auto w, auto pend, auto lc, auto cs, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(xa_obj_wasm_pp_flush(pend, acc), cs);
  } else if (al_is_pair(al_head(xs))) {
    if (al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
      return xa_obj_wasm_pp_rw(al_tail(xs), lp, d, w, pend, lc, cs, al_cons(al_head(xs), acc));
    } else {
      return xa_obj_wasm_pp_rw(
        al_tail(xs),
        lp,
        d,
        w,
        int64_t{-1},
        int64_t{0},
        cs,
        xa_obj_wasm_br_if(
          al_fx_add(d, al_fx_sub(w, int64_t{1})),
          xa_obj_wasm_pp_flush(pend, acc)
        )
      );
    }
  } else {
    const auto spg = xa_obj_wasm_pp_match_spg(xs, pend, lp);
    if (!al_is_null(spg)) {
      const auto sw = al_nth(int64_t{1}, spg);
      return xa_obj_wasm_pp_rw(
        al_nth(int64_t{0}, spg),
        lp,
        d,
        w,
        int64_t{-1},
        ((xa_obj_wasm_pp_inv_cmp(sw) >= int64_t{0}) ? int64_t{1} : int64_t{0}),
        cs,
        al_cons(sw, xa_obj_wasm_pp_revcat(al_reverse(al_nth(int64_t{2}, spg)), acc))
      );
    } else {
      const auto op = al_head(xs);
      if (op == int64_t{32}) {
        const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
        const auto dst = xa_obj_wasm_pp_copy_dst(al_tail(r));
        const auto src = al_get(al_nth(int64_t{1}, lp), al_head(r));
        if ((!al_is_null(dst)) && al_eq(al_get(al_nth(int64_t{1}, lp), al_head(dst)), al_head(r))) {
          return xa_obj_wasm_pp_rw(
            al_tail(dst),
            lp,
            d,
            w,
            pend,
            lc,
            cs,
            al_tail(xa_obj_wasm_pp_skip_dbg(al_tail(r), acc))
          );
        } else {
          return xa_obj_wasm_pp_rw_get(
            al_tail(r),
            al_if(al_is_null(src), [&]() { return al_head(r); }, [&]() { return src; }),
            lp,
            d,
            w,
            pend,
            lc,
            cs,
            acc
          );
        }
      } else if ((op == int64_t{33}) || (op == int64_t{34})) {
        return xa_obj_wasm_pp_rw_set(
          op,
          xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1}),
          lp,
          d,
          w,
          pend,
          lc,
          cs,
          acc
        );
      } else if ((op == int64_t{69}) && (lc == int64_t{1}) && (pend < int64_t{0})) {
        return xa_obj_wasm_pp_rw(
          al_tail(xs),
          lp,
          d,
          w,
          int64_t{-1},
          int64_t{0},
          cs,
          xa_obj_wasm_pp_inv_top(acc)
        );
      } else if ((op == int64_t{167}) && (lc == int64_t{2}) && (pend < int64_t{0})) {
        return xa_obj_wasm_pp_rw(
          al_tail(xs),
          lp,
          d,
          w,
          int64_t{-1},
          int64_t{0},
          cs,
          xa_obj_wasm_pp_drop_top(acc)
        );
      } else {
        return xa_obj_wasm_pp_rw_op(op, al_tail(xs), lp, d, w, cs, xa_obj_wasm_pp_flush(pend, acc));
      }
    }
  }
}

/// Elide write-only locals while preserving the producer and its stack effect.
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_set(auto op, auto r, auto lp, auto d, auto w, auto pend, auto lc, auto cs, auto acc) {
  const auto v = al_head(r);
  const auto a = xa_obj_wasm_pp_flush(pend, acc);
  if (al_is_null(al_get(al_nth(int64_t{0}, lp), v)) &&
    al_is_null(al_get(al_nth(int64_t{2}, lp), v))) {
    return xa_obj_wasm_pp_rw(
      al_tail(r),
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      cs,
      al_if((op == int64_t{33}), [&]() { return xa_obj_wasm_drop(a); }, [&]() { return a; })
    );
  } else if (op == int64_t{33}) {
    return xa_obj_wasm_pp_rw(
      al_tail(r),
      lp,
      d,
      w,
      v,
      al_if((pend < int64_t{0}), [&]() { return lc; }, [&]() { return int64_t{0}; }),
      cs,
      a
    );
  } else {
    return xa_obj_wasm_pp_rw(
      al_tail(r),
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      cs,
      xa_obj_wasm_pp_lop(int64_t{34}, v, a)
    );
  }
}

/// Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store.
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_get(auto xs, auto v, auto lp, auto d, auto w, auto pend, auto lc, auto cs, auto acc) {
  if (!(v == pend)) {
    return xa_obj_wasm_pp_rw(
      xs,
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      cs,
      xa_obj_wasm_pp_lop(int64_t{32}, v, xa_obj_wasm_pp_flush(pend, acc))
    );
  } else if (al_eq(al_get(al_nth(int64_t{0}, lp), v), int64_t{1}) &&
    al_is_null(al_get(al_nth(int64_t{2}, lp), v))) {
    return xa_obj_wasm_pp_rw(xs, lp, d, w, int64_t{-1}, lc, cs, acc);
  } else {
    return xa_obj_wasm_pp_rw(
      xs,
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      cs,
      xa_obj_wasm_pp_lop(int64_t{34}, v, acc)
    );
  }
}

/// Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw.
[[nodiscard]] AlVal xa_obj_wasm_pp_rw_op(auto op, auto xs, auto lp, auto d, auto w, auto cs, auto acc) {
  if ((op == int64_t{12}) || (op == int64_t{13})) {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_obj_wasm_pp_rw(
      al_tail(r),
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      cs,
      xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(al_head(r), d, w), al_cons(op, acc))
    );
  } else if (op == int64_t{14}) {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    const auto b = xa_obj_wasm_pp_brt(
      al_tail(r),
      al_fx_add(al_head(r), int64_t{1}),
      d,
      w,
      xa_obj_wasm_uleb(al_head(r), al_cons(op, acc))
    );
    return xa_obj_wasm_pp_rw(al_head(b), lp, d, w, int64_t{-1}, int64_t{0}, cs, al_tail(b));
  } else if ((op == int64_t{16}) || (op == int64_t{18}) || (op == int64_t{210})) {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_obj_wasm_pp_rw(
      al_tail(r),
      lp,
      d,
      w,
      int64_t{-1},
      int64_t{0},
      al_cons(al_head(r), cs),
      al_cons(al_list(al_sym("call"), op, al_head(r)), acc)
    );
  } else {
    const auto r = xa_obj_wasm_pp_copy_imm(op, xs, al_cons(op, acc));
    const auto d2 = [&]() -> AlVal {
      if (((op >= int64_t{2}) && (op <= int64_t{4})) || (op == int64_t{6})) {
        return al_fx_add(d, int64_t{1});
      } else if (op == int64_t{11}) {
        return al_fx_sub(d, int64_t{1});
      } else {
        return d;
      }
    }();
    const auto lc2 = [&]() -> AlVal {
      if (xa_obj_wasm_pp_inv_cmp(op) >= int64_t{0}) {
        return int64_t{1};
      } else if ((op == int64_t{172}) || (op == int64_t{173})) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    }();
    return xa_obj_wasm_pp_rw(al_head(r), lp, d2, w, int64_t{-1}, lc2, cs, al_tail(r));
  }
}

/// Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw).
[[nodiscard]] AlVal xa_obj_wasm_pp_noreturn_p(auto op) {
  return ((op == int64_t{0}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}) ||
    (op == int64_t{12}) ||
    (op == int64_t{14}) ||
    (op == int64_t{15}) ||
    (op == int64_t{18}) ||
    (op == int64_t{19}));
}

/// Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
/// ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
/// unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
/// reachable gets an inner result block plus `return` inside the trap block.
[[nodiscard]] AlVal xa_obj_wasm_pp_body(auto body, auto np, auto locals, auto rv, auto trap_fn) {
  const auto r = xa_obj_wasm_pp_body_rw(body, np, locals, rv, trap_fn);
  const auto lr = xa_obj_wasm_pp_relocal(al_head(r), np, locals);
  return al_list(al_head(r), al_tail(r), al_head(lr), al_tail(lr));
}

/// Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets).
[[nodiscard]] AlVal xa_obj_wasm_pp_body_rw(auto body, auto np, auto locals, auto rv, auto trap_fn) {
  const auto sc = xa_obj_wasm_pp_scan(body, AlMap{}, AlMap{}, int64_t{0}, int64_t{-1});
  const auto copies = [&]() -> AlVal {
    if (al_is_null(locals)) {
      return AlMap{};
    } else {
      return xa_obj_wasm_pp_copies(
        body,
        np,
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        AlMap{},
        AlMap{},
        AlMap{}
      );
    }
  }();
  const auto ntbr = al_nth(int64_t{2}, sc);
  const auto w = [&]() -> AlVal {
    if (ntbr == int64_t{0}) {
      return int64_t{0};
    } else if (al_truthy(xa_obj_wasm_pp_noreturn_p(al_nth(int64_t{3}, sc)))) {
      return int64_t{1};
    } else {
      return int64_t{2};
    }
  }();
  const auto mv_chk = [&]() -> AlVal {
    if ((w == int64_t{2}) && (!al_is_null(rv)) && (!al_is_null(al_tail(rv)))) {
      throw std::runtime_error(al_str("wasm-pp: multi-value return unsupported in trap wrapper"));
    } else {
      return true;
    }
  }();
  const auto pre = [&]() -> AlVal {
    if (w == int64_t{0}) {
      return nullptr;
    } else if (w == int64_t{1}) {
      return xa_obj_wasm_block(int64_t{64}, nullptr);
    } else {
      return xa_obj_wasm_block(
        al_if(al_is_null(rv), [&]() { return int64_t{64}; }, [&]() { return al_head(rv); }),
        xa_obj_wasm_block(int64_t{64}, nullptr)
      );
    }
  }();
  const auto aliased = xa_obj_wasm_pp_aliased_srcs(al_map_keys(copies), copies, AlMap{});
  const auto r = xa_obj_wasm_pp_rw(
    body,
    al_list(al_nth(int64_t{0}, sc), copies, aliased),
    int64_t{0},
    w,
    int64_t{-1},
    int64_t{0},
    nullptr,
    pre
  );
  if (w == int64_t{0}) {
    return r;
  } else {
    const auto tail = al_if((w == int64_t{2}), [&]() { return xa_obj_wasm_end(xa_obj_wasm_return(xa_obj_wasm_end(al_head(r)))); }, [&]() { return xa_obj_wasm_end(al_head(r)); });
    return al_cons(xa_obj_wasm_unreachable(al_cons(al_list(al_sym("call"), int64_t{16}, trap_fn), tail)), al_cons(trap_fn, al_tail(r)));
  }
}

/// Use counts of the (loc op v) placeholders of a reversed body.
[[nodiscard]] AlVal xa_obj_wasm_pp_lcount(auto rev, auto m) {
  if (al_is_null(rev)) {
    return m;
  } else if (al_is_pair(al_head(rev)) && al_eq(al_head(al_head(rev)), al_sym("loc"))) {
    return xa_obj_wasm_pp_lcount(
      al_tail(rev),
      xa_obj_wasm_pp_inc(m, al_nth(int64_t{2}, al_head(rev)))
    );
  } else {
    return xa_obj_wasm_pp_lcount(al_tail(rev), m);
  }
}

/// Sort entries (negated-count index valtype) of the used declared locals from index i.
[[nodiscard]] AlVal xa_obj_wasm_pp_lents(auto ls, auto i, auto cnt, auto acc) {
  if (al_is_null(ls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_get(cnt, i);
    return xa_obj_wasm_pp_lents(
      al_tail(ls),
      al_fx_add(i, int64_t{1}),
      cnt,
      al_if(al_is_null(c), [&]() { return acc; }, [&]() { return al_cons(al_list(al_fx_sub(int64_t{0}, c), i, al_head(ls)), acc); })
    );
  }
}

/// Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run.
[[nodiscard]] AlVal xa_obj_wasm_pp_bytype(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_obj_wasm_pp_bytype(
      al_tail(es),
      al_cons(al_cons(al_nth(int64_t{2}, al_head(es)), al_head(es)), acc)
    );
  }
}

/// Split a list after its first n elements: (prefix . rest).
[[nodiscard]] AlVal xa_obj_wasm_pp_split(auto xs, auto n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_obj_wasm_pp_split(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap).
[[nodiscard]] AlVal xa_obj_wasm_pp_lassign(auto es, auto next, auto lacc, auto m) {
  if (al_is_null(es)) {
    return al_cons(lacc, m);
  } else {
    const auto e = al_tail(al_head(es));
    return xa_obj_wasm_pp_lassign(
      al_tail(es),
      al_fx_add(next, int64_t{1}),
      al_cons(al_nth(int64_t{2}, e), lacc),
      al_put(m, al_nth(int64_t{1}, e), next)
    );
  }
}

/// New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
/// group sorted by valtype so declarations stay a few runs), parameters unchanged.
[[nodiscard]] AlVal xa_obj_wasm_pp_relocal(auto rev, auto np, auto locals) {
  const auto es = xa_air_ra_sort_car(xa_obj_wasm_pp_lents(locals, np, xa_obj_wasm_pp_lcount(rev, AlMap{}), nullptr));
  const auto sp = xa_obj_wasm_pp_split(es, al_fx_sub(int64_t{128}, np), nullptr);
  const auto hot = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(al_head(sp), nullptr));
  const auto cold = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(al_tail(sp), nullptr));
  const auto a1 = xa_obj_wasm_pp_lassign(hot, np, nullptr, AlMap{});
  const auto a2 = xa_obj_wasm_pp_lassign(
    cold,
    al_fx_add(np, xa_obj_wasm_len(hot)),
    al_head(a1),
    al_tail(a1)
  );
  return al_cons(al_reverse(al_head(a2)), al_tail(a2));
}

/// Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
/// (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
[[nodiscard]] AlVal xa_obj_wasm_pp_fix(auto rev, auto remap, auto lmap, auto out) {
  if (al_is_null(rev)) {
    return out;
  } else if (al_is_pair(al_head(rev))) {
    const auto x = al_head(rev);
    if (al_eq(al_head(x), al_sym("dbg"))) {
      return xa_obj_wasm_pp_fix(al_tail(rev), remap, lmap, out);
    } else {
      const auto v = al_nth(int64_t{2}, x);
      const auto n = [&]() -> AlVal {
        if (al_eq(al_head(x), al_sym("loc"))) {
          const auto l = al_get(lmap, v);
          if (al_is_null(l)) {
            return v;
          } else {
            return l;
          }
        } else {
          return al_get(remap, v);
        }
      }();
      return xa_obj_wasm_pp_fix(
        al_tail(rev),
        remap,
        lmap,
        al_cons(al_nth(int64_t{1}, x), xa_obj_wasm_pp_revcat(xa_obj_wasm_uleb(n, nullptr), out))
      );
    }
  } else {
    return xa_obj_wasm_pp_fix(al_tail(rev), remap, lmap, al_cons(al_head(rev), out));
  }
}

/// Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets.
[[nodiscard]] AlVal xa_obj_wasm_pp_dbg_offs(auto ds, auto total, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xa_obj_wasm_pp_dbg_offs(
      al_tail(ds),
      total,
      al_cons(al_cons(al_fx_sub(total, al_head(al_head(ds))), al_tail(al_head(ds))), acc)
    );
  }
}

/// Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
/// with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
[[nodiscard]] AlVal xa_obj_wasm_pp_fix_dbg(auto rev, auto remap, auto lmap, auto out, auto tlen, auto ds, auto luse) {
  if (al_is_null(rev)) {
    return al_list(out, xa_obj_wasm_pp_dbg_offs(ds, tlen, nullptr), al_cons(tlen, luse));
  } else if (al_is_pair(al_head(rev))) {
    const auto x = al_head(rev);
    if (al_eq(al_head(x), al_sym("dbg"))) {
      return xa_obj_wasm_pp_fix_dbg(
        al_tail(rev),
        remap,
        lmap,
        out,
        tlen,
        al_cons(al_cons(tlen, al_nth(int64_t{1}, x)), ds),
        luse
      );
    } else {
      const auto is_loc = al_eq(al_head(x), al_sym("loc"));
      const auto v = al_nth(int64_t{2}, x);
      const auto n = [&]() -> AlVal {
        if (al_truthy(is_loc)) {
          const auto l = al_get(lmap, v);
          if (al_is_null(l)) {
            return v;
          } else {
            return l;
          }
        } else {
          return al_get(remap, v);
        }
      }();
      const auto ub = xa_obj_wasm_uleb(n, nullptr);
      const auto tlen1 = al_fx_add(tlen, al_fx_add(int64_t{1}, xa_obj_wasm_len(ub)));
      const auto luse1 = al_if(al_truthy(is_loc), [&]() { return al_put(luse, n, al_cons(al_list(al_nth(int64_t{1}, x), tlen1, tlen), al_get(luse, n))); }, [&]() { return luse; });
      return xa_obj_wasm_pp_fix_dbg(
        al_tail(rev),
        remap,
        lmap,
        al_cons(al_nth(int64_t{1}, x), xa_obj_wasm_pp_revcat(ub, out)),
        tlen1,
        ds,
        luse1
      );
    }
  } else {
    return xa_obj_wasm_pp_fix_dbg(
      al_tail(rev),
      remap,
      lmap,
      al_cons(al_head(rev), out),
      al_fx_add(tlen, int64_t{1}),
      ds,
      luse
    );
  }
}

/// Prepend the reverse of xs onto acc.
[[nodiscard]] AlVal xa_obj_wasm_pp_revcat(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_wasm_pp_revcat(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp.
[[nodiscard]] AlVal xa_obj_wasm_pp_callmap(auto fs, auto i, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else {
    return xa_obj_wasm_pp_callmap(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      al_put(m, i, al_nth(int64_t{3}, al_head(fs)))
    );
  }
}

/// Mark every function index reachable from the worklist through the call map.
[[nodiscard]] AlVal xa_obj_wasm_pp_reach(auto work, auto cm, auto seen) {
  if (al_is_null(work)) {
    return seen;
  } else if (!(al_is_null(al_get(seen, al_head(work))))) {
    return xa_obj_wasm_pp_reach(al_tail(work), cm, seen);
  } else {
    return xa_obj_wasm_pp_reach(
      xa_append_fast(al_get(cm, al_head(work)), al_tail(work)),
      cm,
      al_put(seen, al_head(work), true)
    );
  }
}

/// Identity index map for the nimp imported functions.
[[nodiscard]] AlVal xa_obj_wasm_pp_imp_map(auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_obj_wasm_pp_imp_map(al_fx_add(i, int64_t{1}), n, al_put(m, i, i));
  }
}

/// Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map.
[[nodiscard]] AlVal xa_obj_wasm_pp_renum(auto fs, auto i, auto next, auto seen, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else if (al_is_null(al_get(seen, i))) {
    return xa_obj_wasm_pp_renum(al_tail(fs), al_fx_add(i, int64_t{1}), next, seen, m);
  } else {
    return xa_obj_wasm_pp_renum(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      al_fx_add(next, int64_t{1}),
      seen,
      al_put(m, i, next)
    );
  }
}

/// Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
/// in index order.
[[nodiscard]] AlVal xa_obj_wasm_pp_keep(auto fs, auto i, auto seen, auto remap, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_get(seen, i))) {
    return xa_obj_wasm_pp_keep(al_tail(fs), al_fx_add(i, int64_t{1}), seen, remap, acc);
  } else {
    const auto f = al_head(fs);
    return xa_obj_wasm_pp_keep(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      seen,
      remap,
      al_cons(al_list(
        al_nth(int64_t{0}, f),
        al_nth(int64_t{1}, f),
        xa_obj_wasm_pp_fix(al_nth(int64_t{2}, f), remap, al_nth(int64_t{4}, f), nullptr)
      ), acc)
    );
  }
}

/// Accumulate call-site counts of targets `ts` into `m`.
[[nodiscard]] AlVal xa_obj_wasm_pp_add_calls(auto ts, auto m) {
  if (al_is_null(ts)) {
    return m;
  } else {
    return xa_obj_wasm_pp_add_calls(al_tail(ts), xa_obj_wasm_pp_inc(m, al_head(ts)));
  }
}

/// Count total call occurrences to every function across all reachable bodies in `fs`.
[[nodiscard]] AlVal xa_obj_wasm_pp_call_counts(auto fs, auto i, auto seen, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else if (al_is_null(al_get(seen, i))) {
    return xa_obj_wasm_pp_call_counts(al_tail(fs), al_fx_add(i, int64_t{1}), seen, m);
  } else {
    return xa_obj_wasm_pp_call_counts(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      seen,
      xa_obj_wasm_pp_add_calls(al_nth(int64_t{3}, al_head(fs)), m)
    );
  }
}

/// Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_ents(auto fs, auto i, auto seen, auto cnts, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_get(seen, i))) {
    return xa_obj_wasm_pp_hot_ents(al_tail(fs), al_fx_add(i, int64_t{1}), seen, cnts, acc);
  } else {
    const auto c = [&]() -> AlVal {
      const auto v = al_get(cnts, i);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    return xa_obj_wasm_pp_hot_ents(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      seen,
      cnts,
      al_cons(al_cons(al_fx_sub(int64_t{0}, c), al_cons(i, al_head(fs))), acc)
    );
  }
}

/// Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_renum(auto es, auto next, auto m) {
  if (al_is_null(es)) {
    return m;
  } else {
    return xa_obj_wasm_pp_hot_renum(
      al_tail(es),
      al_fx_add(next, int64_t{1}),
      al_put(m, al_head(al_tail(al_head(es))), next)
    );
  }
}

/// Materialize sorted surviving functions in their final index order, renumbering calls and locals.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_keep(auto es, auto remap, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    const auto f = al_tail(al_tail(al_head(es)));
    return xa_obj_wasm_pp_hot_keep(
      al_tail(es),
      remap,
      al_cons(al_list(
        al_nth(int64_t{0}, f),
        al_nth(int64_t{1}, f),
        xa_obj_wasm_pp_fix(al_nth(int64_t{2}, f), remap, al_nth(int64_t{4}, f), nullptr)
      ), acc)
    );
  }
}

/// Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_lt(auto a, auto b) {
  return ((al_head(a) < al_head(b)) ||
    ((al_head(a) == al_head(b)) && (al_head(al_tail(a)) < al_head(al_tail(b)))));
}

/// Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_obj_wasm_pp_revcat(b, acc);
  } else if (al_is_null(b)) {
    return xa_obj_wasm_pp_revcat(a, acc);
  } else if (al_truthy(xa_obj_wasm_pp_hot_lt(al_head(a), al_head(b)))) {
    return xa_obj_wasm_pp_hot_merge(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_obj_wasm_pp_hot_merge(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_runs(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    return xa_obj_wasm_pp_hot_runs(al_tail(es), al_cons(al_list(al_head(es)), acc));
  }
}

/// Merge adjacent sorted run pairs in one tail-recursive pass.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return acc;
  } else if (al_is_null(al_tail(runs))) {
    return al_cons(al_head(runs), acc);
  } else {
    return xa_obj_wasm_pp_hot_pass(
      al_tail(al_tail(runs)),
      al_cons(al_reverse(xa_obj_wasm_pp_hot_merge(al_head(runs), al_head(al_tail(runs)), nullptr)), acc)
    );
  }
}

/// Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe).
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_fold(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_pass(runs, nullptr));
  }
}

/// Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending.
[[nodiscard]] AlVal xa_obj_wasm_pp_sort_hot(auto es) {
  return xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_runs(es, nullptr));
}

/// Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
/// (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
/// than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
[[nodiscard]] AlVal xa_obj_wasm_pp_shake(auto fs, auto nimp, auto roots) {
  const auto seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, AlMap{}), AlMap{});
  const auto imp_m = xa_obj_wasm_pp_imp_map(int64_t{0}, nimp, AlMap{});
  if (al_fx_add(nimp, al_len(seen)) <= int64_t{128}) {
    const auto remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
    return al_cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, nullptr), remap);
  } else {
    const auto cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, AlMap{});
    const auto sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, nullptr));
    const auto remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m);
    return al_cons(xa_obj_wasm_pp_hot_keep(sorted, remap, nullptr), remap);
  }
}

/// Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
[[nodiscard]] AlVal xa_obj_wasm_pp_keep_dbg(auto fs, auto i, auto seen, auto remap, auto acc, auto dacc, auto lacc) {
  if (al_is_null(fs)) {
    return al_list(al_reverse(acc), al_reverse(dacc), al_reverse(lacc));
  } else if (al_is_null(al_get(seen, i))) {
    return xa_obj_wasm_pp_keep_dbg(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      seen,
      remap,
      acc,
      dacc,
      lacc
    );
  } else {
    const auto f = al_head(fs);
    const auto fxr = xa_obj_wasm_pp_fix_dbg(
      al_nth(int64_t{2}, f),
      remap,
      al_nth(int64_t{4}, f),
      nullptr,
      int64_t{0},
      nullptr,
      AlMap{}
    );
    return xa_obj_wasm_pp_keep_dbg(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      seen,
      remap,
      al_cons(al_list(al_nth(int64_t{0}, f), al_nth(int64_t{1}, f), al_nth(int64_t{0}, fxr)), acc),
      al_cons(al_nth(int64_t{1}, fxr), dacc),
      al_cons(al_cons(al_nth(int64_t{4}, f), al_nth(int64_t{2}, fxr)), lacc)
    );
  }
}

/// Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
[[nodiscard]] AlVal xa_obj_wasm_pp_hot_keep_dbg(auto es, auto remap, auto acc, auto dacc, auto lacc) {
  if (al_is_null(es)) {
    return al_list(al_reverse(acc), al_reverse(dacc), al_reverse(lacc));
  } else {
    const auto f = al_tail(al_tail(al_head(es)));
    const auto fxr = xa_obj_wasm_pp_fix_dbg(
      al_nth(int64_t{2}, f),
      remap,
      al_nth(int64_t{4}, f),
      nullptr,
      int64_t{0},
      nullptr,
      AlMap{}
    );
    return xa_obj_wasm_pp_hot_keep_dbg(
      al_tail(es),
      remap,
      al_cons(al_list(al_nth(int64_t{0}, f), al_nth(int64_t{1}, f), al_nth(int64_t{0}, fxr)), acc),
      al_cons(al_nth(int64_t{1}, fxr), dacc),
      al_cons(al_cons(al_nth(int64_t{4}, f), al_nth(int64_t{2}, fxr)), lacc)
    );
  }
}

/// Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets.
[[nodiscard]] AlVal xa_obj_wasm_pp_shake_dbg(auto fs, auto nimp, auto roots) {
  const auto seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, AlMap{}), AlMap{});
  const auto imp_m = xa_obj_wasm_pp_imp_map(int64_t{0}, nimp, AlMap{});
  if (al_fx_add(nimp, al_len(seen)) <= int64_t{128}) {
    const auto remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
    const auto kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, nullptr, nullptr, nullptr);
    return al_list(al_nth(int64_t{0}, kr), remap, al_nth(int64_t{1}, kr), al_nth(int64_t{2}, kr));
  } else {
    const auto cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, AlMap{});
    const auto sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, nullptr));
    const auto remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m);
    const auto kr = xa_obj_wasm_pp_hot_keep_dbg(sorted, remap, nullptr, nullptr, nullptr);
    return al_list(al_nth(int64_t{0}, kr), remap, al_nth(int64_t{1}, kr), al_nth(int64_t{2}, kr));
  }
}

/// Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`.
[[nodiscard]] AlVal xa_obj_wasm_rec_dbg_vmap(auto mc, auto rt_p, auto nm, auto fn, auto fx, auto pv) {
  if (al_truthy(rt_p) || al_is_null(xa_be_wasm_o(mc, "dbg"))) {
    return mc;
  } else {
    const auto vm0 = al_get(mc, "dbg-vmaps");
    const auto attrs = xa_air_fn_attrs(fn);
    const auto dl = xa_air_v_get_attr(attrs, "dbg-locals");
    const auto ioa = xa_air_v_get_attr(attrs, "ipa-owner");
    [[maybe_unused]] const auto _x_th_1 = al_if((al_is_pair(ioa) && al_is_str(al_tail(ioa))), [&]() { return al_tail(ioa); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _x_th_2 = std::vector<AlVal>{
      al_get(fx, "loc"),
      al_get(fx, "lvt"),
      pv,
      al_if(al_is_pair(dl), [&]() { return al_tail(dl); }, [&]() { return nullptr; }),
      _x_th_1,
    };
    [[maybe_unused]] const auto _x_th_3 = al_put(al_if(al_is_map(vm0), [&]() { return vm0; }, [&]() { return AlMap{}; }), al_str(nm), _x_th_2);
    return al_put(mc, "dbg-vmaps", _x_th_3);
  }
}

/// Map final user function index -> t for original user range `[i, end)` through `remap`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_user_set(auto i, auto end, auto remap, auto m) {
  if (i >= end) {
    return m;
  } else {
    const auto ni = al_get(remap, i);
    return xa_obj_wasm_dw_user_set(
      al_fx_add(i, int64_t{1}),
      end,
      remap,
      al_if(al_is_null(ni), [&]() { return m; }, [&]() { return al_put(m, ni, true); })
    );
  }
}

/// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_fl(auto nm, auto lmap) {
  const auto k = xa_dw_line_key(nm);
  const auto h = al_get(lmap, nm);
  if (al_is_null(h)) {
    return al_get(lmap, k);
  } else {
    return h;
  }
}

/// Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_subs(auto spans, auto names, auto drows, auto lmaps, auto user_set, auto lmap, auto dbg_vmaps, auto idx, auto acc) {
  if (al_is_null(spans)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(spans);
    const auto low = al_head(sp);
    const auto sz = al_tail(sp);
    const auto nm = al_if(al_is_pair(names), [&]() { return al_head(names); }, [&]() { return nullptr; });
    const auto stmts = al_if(al_is_pair(drows), [&]() { return al_head(drows); }, [&]() { return nullptr; });
    const auto lm_rec = al_if(al_is_pair(lmaps), [&]() { return al_head(lmaps); }, [&]() { return nullptr; });
    const auto lm = al_if(al_is_pair(lm_rec), [&]() { return al_head(lm_rec); }, [&]() { return nullptr; });
    const auto luse = al_if(al_is_pair(lm_rec), [&]() { return al_tail(lm_rec); }, [&]() { return nullptr; });
    const auto vmr = al_if((al_is_str(nm) && al_is_map(dbg_vmaps)), [&]() { return al_get(dbg_vmaps, nm); }, [&]() { return nullptr; });
    const auto own = al_if((al_is_vec(vmr) && (al_len(vmr) > int64_t{4}) && al_is_str(al_at_c<4>(vmr))), [&]() { return al_at_c<4>(vmr); }, [&]() { return nullptr; });
    const auto dnm = [&]() -> AlVal {
      if (al_is_str(own)) {
        return own;
      } else if (al_is_str(nm)) {
        return xa_dw_strip_twin(nm);
      } else {
        return nm;
      }
    }();
    const auto fl = al_if(((!(al_is_null(al_get(user_set, idx)))) && al_is_str(dnm) && (sz > int64_t{0})), [&]() { return xa_obj_wasm_dw_fl(dnm, lmap); }, [&]() { return nullptr; });
    return xa_obj_wasm_dw_subs(
      al_tail(spans),
      al_if(al_is_pair(names), [&]() { return al_tail(names); }, [&]() { return nullptr; }),
      al_if(al_is_pair(drows), [&]() { return al_tail(drows); }, [&]() { return nullptr; }),
      al_if(al_is_pair(lmaps), [&]() { return al_tail(lmaps); }, [&]() { return nullptr; }),
      user_set,
      lmap,
      dbg_vmaps,
      al_fx_add(idx, int64_t{1}),
      al_if(al_is_null(fl), [&]() { return acc; }, [&]() { return al_cons(al_list(nm, al_head(fl), al_tail(fl), low, sz, stmts, lm, luse, dnm), acc); })
    );
  }
}

/// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_bounds(auto subs, auto lo, auto hi) {
  if (al_is_null(subs)) {
    return al_cons(lo, hi);
  } else {
    const auto s = al_head(subs);
    const auto a = al_nth(int64_t{3}, s);
    const auto b = al_fx_add(a, al_nth(int64_t{4}, s));
    return xa_obj_wasm_dw_bounds(
      al_tail(subs),
      al_if((a < lo), [&]() { return a; }, [&]() { return lo; }),
      al_if((b > hi), [&]() { return b; }, [&]() { return hi; })
    );
  }
}

/// DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs).
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_abbrev() {
  return xa_dwc_bytes(
    al_reverse(al_list(
      int64_t{1},
      int64_t{17},
      int64_t{1},
      int64_t{37},
      int64_t{14},
      int64_t{19},
      int64_t{5},
      int64_t{3},
      int64_t{14},
      int64_t{27},
      int64_t{14},
      int64_t{16},
      int64_t{23},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{46},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{6},
      int64_t{59},
      int64_t{6},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{46},
      int64_t{1},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{6},
      int64_t{59},
      int64_t{6},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{36},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{62},
      int64_t{11},
      int64_t{11},
      int64_t{11},
      int64_t{0},
      int64_t{0},
      int64_t{5},
      int64_t{5},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{73},
      int64_t{19},
      int64_t{2},
      int64_t{24},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{52},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{73},
      int64_t{19},
      int64_t{2},
      int64_t{24},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{46},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{32},
      int64_t{11},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{29},
      int64_t{0},
      int64_t{49},
      int64_t{19},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{88},
      int64_t{15},
      int64_t{89},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{9},
      int64_t{29},
      int64_t{1},
      int64_t{49},
      int64_t{19},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{88},
      int64_t{15},
      int64_t{89},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{10},
      int64_t{19},
      int64_t{1},
      int64_t{3},
      int64_t{14},
      int64_t{11},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{11},
      int64_t{13},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{73},
      int64_t{19},
      int64_t{56},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{12},
      int64_t{15},
      int64_t{0},
      int64_t{11},
      int64_t{11},
      int64_t{73},
      int64_t{19},
      int64_t{0},
      int64_t{0},
      int64_t{13},
      int64_t{11},
      int64_t{1},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ))
  );
}

/// Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_loc_expr(auto idx) {
  const auto e = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{237}),
      xa_dw_u8(int64_t{0}),
      xa_dw_uleb(idx),
      xa_dw_u8(int64_t{159})
    )
  );
  return al_cat(xa_dw_uleb(al_len(e)), e);
}

/// Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_one_bt(auto name, auto enc, auto sz, auto st) {
  const auto sr = xa_dw_strtab_add(name, st);
  return al_cons(xa_dw_join(al_list(xa_dw_u8(int64_t{4}), xa_dw_u32(al_head(sr)), xa_dw_u8(enc), xa_dw_u8(sz))), al_tail(sr));
}

/// Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_base_types(auto off, auto st) {
  const auto r0 = xa_obj_wasm_dw_one_bt("aln_value", int64_t{5}, int64_t{8}, st);
  const auto o1 = al_fx_add(off, int64_t{7});
  const auto r1 = xa_obj_wasm_dw_one_bt("i64", int64_t{5}, int64_t{8}, al_tail(r0));
  const auto o2 = al_fx_add(o1, int64_t{7});
  const auto r2 = xa_obj_wasm_dw_one_bt("f64", int64_t{4}, int64_t{8}, al_tail(r1));
  const auto o3 = al_fx_add(o2, int64_t{7});
  const auto r3 = xa_obj_wasm_dw_one_bt("b1", int64_t{2}, int64_t{1}, al_tail(r2));
  const auto tm = al_put(al_put(al_put(al_put(AlMap{}, "val", off), "i64", o1), "f64", o2), "b1", o3);
  return std::vector<AlVal>{
    xa_dw_join(al_list(al_head(r0), al_head(r1), al_head(r2), al_head(r3))),
    tm,
    al_tail(r3),
  };
}

/// Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_members(auto fs, auto ty_map, auto st, auto parts) {
  if (al_is_null(fs)) {
    return al_cons(xa_dw_join(al_reverse(parts)), st);
  } else {
    const auto f = al_head(fs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(f), st);
    const auto t0 = al_get(ty_map, al_at_c<1>(f));
    const auto ty = al_if(al_is_int(t0), [&]() { return t0; }, [&]() { return al_get(ty_map, "val"); });
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{11}),
        xa_dw_u32(al_head(sr)),
        xa_dw_u32(ty),
        xa_dw_uleb(al_at_c<2>(f))
      )
    );
    return xa_obj_wasm_dw_members(al_tail(fs), ty_map, al_tail(sr), al_cons(die, parts));
  }
}

/// Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_structs(auto specs, auto ty_map, auto off, auto st, auto parts) {
  if (al_is_null(specs)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(parts)), ty_map, st};
  } else {
    const auto sp = al_head(specs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(sp), st);
    const auto head = xa_dw_join(al_list(xa_dw_u8(int64_t{10}), xa_dw_u32(al_head(sr)), xa_dw_uleb(al_at_c<2>(sp))));
    const auto mr = xa_obj_wasm_dw_members(al_at_c<3>(sp), ty_map, al_tail(sr), nullptr);
    const auto sdie = xa_dw_join(al_list(head, al_head(mr), xa_dw_u8(int64_t{0})));
    const auto slen = al_len(sdie);
    const auto poff = al_fx_add(off, slen);
    const auto pdie = xa_dw_join(al_list(xa_dw_u8(int64_t{12}), xa_dw_u8(int64_t{4}), xa_dw_u32(off)));
    const auto tlen = al_fx_add(slen, al_len(pdie));
    return xa_obj_wasm_dw_structs(
      al_tail(specs),
      al_put(ty_map, al_at_c<1>(sp), poff),
      al_fx_add(off, tlen),
      al_tail(mr),
      al_cons(pdie, al_cons(sdie, parts))
    );
  }
}

/// Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_abs_subs(auto callees, auto lmap, auto off, auto st, auto parts, auto m) {
  if (al_is_null(callees)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(parts)), m, st};
  } else {
    const auto nm = al_head(callees);
    const auto fl = al_if(al_is_map(lmap), [&]() { return xa_dw_get2(lmap, nm, xa_dw_line_key(nm)); }, [&]() { return nullptr; });
    const auto file = al_if(al_is_pair(fl), [&]() { return al_head(fl); }, [&]() { return int64_t{1}; });
    const auto line = al_if(al_is_pair(fl), [&]() { return al_tail(fl); }, [&]() { return int64_t{1}; });
    const auto sr = xa_dw_strtab_add(nm, st);
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{7}),
        xa_dw_u32(al_head(sr)),
        xa_dw_uleb(file),
        xa_dw_uleb(line),
        xa_dw_u8(int64_t{1})
      )
    );
    return xa_obj_wasm_dw_abs_subs(
      al_tail(callees),
      lmap,
      al_fx_add(off, al_len(die)),
      al_tail(sr),
      al_cons(die, parts),
      al_put(m, nm, off)
    );
  }
}

/// Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_inl_segs(auto stmts, auto low, auto sz, auto acc) {
  if (al_is_null(stmts)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(stmts);
    const auto rest = al_tail(stmts);
    const auto ro = al_head(r);
    const auto ch = xa_dws_src_chain(al_tail(r));
    const auto nxt = al_if((al_is_pair(rest) && (al_head(al_head(rest)) < sz)), [&]() { return al_head(al_head(rest)); }, [&]() { return sz; });
    return xa_obj_wasm_dw_inl_segs(
      rest,
      low,
      sz,
      al_if(((ro >= int64_t{0}) && (ro < nxt)), [&]() { return al_cons(std::vector<AlVal>{al_fx_add(low, ro), al_fx_add(low, nxt), ch}, acc); }, [&]() { return acc; })
    );
  }
}

/// Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_inlm(auto subs, auto m) {
  if (al_is_null(subs)) {
    return m;
  } else {
    const auto s = al_head(subs);
    const auto low = al_nth(int64_t{3}, s);
    const auto segs = xa_obj_wasm_dw_inl_segs(al_nth(int64_t{5}, s), low, al_nth(int64_t{4}, s), nullptr);
    const auto nodes = al_if(al_is_null(segs), [&]() { return nullptr; }, [&]() { return xa_dws_inl_build_level(segs, int64_t{0}, nullptr); });
    return xa_obj_wasm_dw_inlm(
      al_tail(subs),
      al_if(al_is_null(nodes), [&]() { return m; }, [&]() { return al_put(m, low, nodes); })
    );
  }
}

/// Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`).
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_inl_dies_kids(auto kids, auto abs_map) {
  return xa_obj_wasm_dw_inl_dies(kids, abs_map, nullptr);
}

/// Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_inl_dies(auto nodes, auto abs_map, auto acc) {
  if (al_is_null(nodes)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto nd = al_head(nodes);
    const auto aoff = al_get(abs_map, al_at_c<0>(nd));
    const auto kids = al_at_c<5>(nd);
    const auto cf = al_if((al_at_c<1>(nd) > int64_t{0}), [&]() { return al_at_c<1>(nd); }, [&]() { return int64_t{1}; });
    const auto cl = al_if((al_at_c<2>(nd) > int64_t{0}), [&]() { return al_at_c<2>(nd); }, [&]() { return int64_t{1}; });
    const auto lo = al_at_c<3>(nd);
    const auto hi = al_at_c<4>(nd);
    if ((!al_is_int(aoff)) || (lo >= hi)) {
      return xa_obj_wasm_dw_inl_dies(al_tail(nodes), abs_map, acc);
    } else {
      return xa_obj_wasm_dw_inl_dies(
        al_tail(nodes),
        abs_map,
        al_cons([&]() -> AlVal {
          if (al_is_null(kids)) {
            return xa_dw_join(
              al_list(
                xa_dw_u8(int64_t{8}),
                xa_dw_u32(aoff),
                xa_dw_u32(lo),
                xa_dw_u32(al_fx_sub(hi, lo)),
                xa_dw_uleb(cf),
                xa_dw_uleb(cl)
              )
            );
          } else {
            return xa_dw_join(
              al_list(
                xa_dw_u8(int64_t{9}),
                xa_dw_u32(aoff),
                xa_dw_u32(lo),
                xa_dw_u32(al_fx_sub(hi, lo)),
                xa_dw_uleb(cf),
                xa_dw_uleb(cl),
                xa_obj_wasm_dw_inl_dies_kids(kids, abs_map),
                xa_dw_u8(int64_t{0})
              )
            );
          }
        }(), acc)
      );
    }
  }
}

/// Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
/// Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
/// to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_param_dies(auto pnames, auto pv, auto k, auto ty_map, auto st, auto acc) {
  if (al_is_null(pnames) || al_is_null(pv)) {
    return al_cons(xa_dw_join(al_reverse(acc)), st);
  } else {
    const auto sr = xa_dw_strtab_add(al_head(pnames), st);
    const auto tk = ((al_head(pv) == int64_t{124}) ? "f64" : "val");
    const auto t0 = al_get(ty_map, tk);
    const auto ty = al_if(al_is_int(t0), [&]() { return t0; }, [&]() { return al_get(ty_map, "val"); });
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{5}),
        xa_dw_u32(al_head(sr)),
        xa_dw_u32(ty),
        xa_obj_wasm_dw_loc_expr(k)
      )
    );
    return xa_obj_wasm_dw_param_dies(
      al_tail(pnames),
      al_tail(pv),
      al_fx_add(k, int64_t{1}),
      ty_map,
      al_tail(sr),
      al_cons(die, acc)
    );
  }
}

/// Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_vty(auto vty, auto lvt) {
  if (al_equal(vty, "f64") || al_equal(lvt, "f64")) {
    return "f64";
  } else if (al_equal(vty, "i64") || al_equal(lvt, "i64")) {
    return "i64";
  } else if (al_equal(vty, "b1") || al_equal(lvt, "b1")) {
    return "b1";
  } else {
    return "val";
  }
}

/// Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_decl_rel(auto stmts, auto f, auto l, auto sz) {
  if (al_is_null(stmts)) {
    return nullptr;
  } else {
    const auto r = al_head(stmts);
    const auto ro = al_head(r);
    const auto src = al_tail(r);
    if ((ro >= int64_t{0}) &&
      (ro < sz) &&
      (xa_dws_src_file(src) == f) &&
      (xa_dws_src_line(src) == l)) {
      return ro;
    } else {
      return xa_obj_wasm_dw_decl_rel(al_tail(stmts), f, l, sz);
    }
  }
}

/// Count defining `local.set` (33) / `local.tee` (34) records in `recs`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_def_count(auto recs, auto cnt) {
  if (al_is_null(recs)) {
    return cnt;
  } else {
    const auto op = al_nth(int64_t{0}, al_head(recs));
    return xa_obj_wasm_dw_def_count(
      al_tail(recs),
      al_if(((op == int64_t{33}) || (op == int64_t{34})), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; })
    );
  }
}

/// Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
/// `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_lspan_from(auto recs, auto total, auto min_rel, auto def_end, auto last_end) {
  if (al_is_null(recs)) {
    if (al_is_int(def_end)) {
      return al_list(def_end, last_end, nullptr);
    } else {
      return nullptr;
    }
  } else {
    const auto r = al_head(recs);
    const auto op = al_nth(int64_t{0}, r);
    const auto ost = al_fx_sub(total, al_nth(int64_t{1}, r));
    const auto oend = al_fx_sub(total, al_nth(int64_t{2}, r));
    const auto is_def = ((op == int64_t{33}) || (op == int64_t{34}));
    if (al_is_null(def_end)) {
      if (al_truthy(is_def) && (ost >= min_rel)) {
        return xa_obj_wasm_dw_lspan_from(al_tail(recs), total, min_rel, oend, oend);
      } else {
        return xa_obj_wasm_dw_lspan_from(al_tail(recs), total, min_rel, nullptr, nullptr);
      }
    } else if (al_truthy(is_def)) {
      return al_list(def_end, last_end, ost);
    } else {
      return xa_obj_wasm_dw_lspan_from(al_tail(recs), total, min_rel, def_end, oend);
    }
  }
}

/// Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_next_stmt(auto stmts, auto bound, auto strict, auto sz) {
  if (al_is_null(stmts)) {
    return sz;
  } else {
    const auto ro = al_head(al_head(stmts));
    if ((ro <= sz) && al_truthy((al_truthy(strict) ? (ro > bound) : (ro >= bound)))) {
      return ro;
    } else {
      return xa_obj_wasm_dw_next_stmt(al_tail(stmts), bound, strict, sz);
    }
  }
}

/// Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_clamp_recs(auto recs, auto total, auto bound, auto strict, auto hi) {
  if (al_is_null(recs)) {
    return hi;
  } else {
    const auto ost = al_fx_sub(total, al_nth(int64_t{1}, al_head(recs)));
    if ((ost < hi) && al_truthy((al_truthy(strict) ? (ost > bound) : (ost >= bound)))) {
      return xa_obj_wasm_dw_clamp_recs(al_tail(recs), total, bound, strict, ost);
    } else {
      return xa_obj_wasm_dw_clamp_recs(al_tail(recs), total, bound, strict, hi);
    }
  }
}

/// Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_clamp_others(auto fins, auto fin, auto luse_m, auto total, auto bound, auto strict, auto hi) {
  if (al_is_null(fins)) {
    return hi;
  } else {
    const auto ofin = al_head(fins);
    const auto hi1 = al_if((ofin == fin), [&]() { return hi; }, [&]() { return xa_obj_wasm_dw_clamp_recs(al_get(luse_m, ofin), total, bound, strict, hi); });
    return xa_obj_wasm_dw_clamp_others(al_tail(fins), fin, luse_m, total, bound, strict, hi1);
  }
}

/// Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
/// handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_shadow_span(auto fin, auto f, auto l, auto same_fins, auto luse, auto stmts, auto sz) {
  if ((!al_is_pair(luse)) || (!al_is_map(al_tail(luse)))) {
    return nullptr;
  } else {
    const auto total = al_head(luse);
    const auto luse_m = al_tail(luse);
    const auto recs = al_get(luse_m, fin);
    const auto drel = xa_obj_wasm_dw_decl_rel(stmts, f, l, sz);
    const auto min_rel = [&]() -> AlVal {
      if (al_is_int(drel)) {
        return drel;
      } else if (xa_obj_wasm_dw_def_count(recs, int64_t{0}) == int64_t{1}) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    }();
    if (min_rel < int64_t{0}) {
      return nullptr;
    } else {
      const auto sp = xa_obj_wasm_dw_lspan_from(recs, total, min_rel, nullptr, nullptr);
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        const auto def_end = al_nth(int64_t{0}, sp);
        const auto last_end = al_nth(int64_t{1}, sp);
        const auto redef = al_nth(int64_t{2}, sp);
        const auto strict = (last_end == def_end);
        const auto hi0 = xa_obj_wasm_dw_next_stmt(stmts, last_end, strict, sz);
        const auto hi1 = al_if((al_is_int(redef) && (redef < hi0)), [&]() { return redef; }, [&]() { return hi0; });
        const auto hi = xa_obj_wasm_dw_clamp_others(same_fins, fin, luse_m, total, last_end, strict, hi1);
        if ((def_end >= int64_t{0}) && (hi > def_end) && (hi <= sz)) {
          return al_cons(def_end, hi);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_resolve_fin(auto d, auto vmap, auto lmap, auto np) {
  const auto s0 = al_at_c<2>(d);
  const auto p0 = al_if(al_is_map(vmap), [&]() { return al_get(vmap, s0); }, [&]() { return nullptr; });
  const auto f0 = [&]() -> AlVal {
    if (!al_is_int(p0)) {
      return nullptr;
    } else if (p0 < np) {
      return p0;
    } else if (al_is_map(lmap)) {
      return al_get(lmap, p0);
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(f0)) {
    return al_cons(f0, s0);
  } else if (al_len(d) > int64_t{4}) {
    const auto s1 = al_at_c<4>(d);
    const auto p1 = al_if((al_is_str(s1) && al_is_map(vmap)), [&]() { return al_get(vmap, s1); }, [&]() { return nullptr; });
    const auto f1 = [&]() -> AlVal {
      if (!al_is_int(p1)) {
        return nullptr;
      } else if (p1 < np) {
        return p1;
      } else if (al_is_map(lmap)) {
        return al_get(lmap, p1);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(f1)) {
      return nullptr;
    } else {
      return al_cons(f1, s1);
    }
  } else {
    return nullptr;
  }
}

/// Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_name_fins(auto dlocs, auto vmap, auto lmap, auto np, auto m) {
  if (al_is_null(dlocs)) {
    return m;
  } else {
    const auto d = al_head(dlocs);
    const auto vnm = al_at_c<0>(d);
    const auto rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np);
    return xa_obj_wasm_dw_name_fins(
      al_tail(dlocs),
      vmap,
      lmap,
      np,
      al_if(al_is_null(rf), [&]() { return m; }, [&]() { return al_put(m, vnm, al_cons(al_head(rf), al_get(m, vnm))); })
    );
  }
}

/// Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_inl_ranges(auto nodes, auto abs_map, auto acc) {
  if (al_is_null(nodes)) {
    return acc;
  } else {
    const auto nd = al_head(nodes);
    const auto aoff = al_get(abs_map, al_at_c<0>(nd));
    const auto lo = al_at_c<3>(nd);
    const auto hi = al_at_c<4>(nd);
    return xa_obj_wasm_dw_inl_ranges(
      al_tail(nodes),
      abs_map,
      al_if((al_is_int(aoff) && (lo < hi)), [&]() { return al_cons(al_cons(lo, hi), acc); }, [&]() { return acc; })
    );
  }
}

/// True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_overlaps_p(auto lo, auto hi, auto ranges) {
  if (al_is_null(ranges)) {
    return nullptr;
  } else if ((lo < al_tail(al_head(ranges))) && (al_head(al_head(ranges)) < hi)) {
    return true;
  } else {
    return xa_obj_wasm_dw_overlaps_p(lo, hi, al_tail(ranges));
  }
}

/// Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
/// match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_blk_add_eq(auto lo, auto hi, auto vdie, auto blks, auto acc) {
  if (al_is_null(blks)) {
    return nullptr;
  } else if ((al_nth(int64_t{0}, al_head(blks)) == lo) && (al_nth(int64_t{1}, al_head(blks)) == hi)) {
    return xa_rev_prepend(
      acc,
      al_cons(al_cons(lo, al_cons(hi, al_cons(vdie, al_tail(al_tail(al_head(blks)))))), al_tail(blks))
    );
  } else {
    return xa_obj_wasm_dw_blk_add_eq(lo, hi, vdie, al_tail(blks), al_cons(al_head(blks), acc));
  }
}

/// True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_blk_overlaps_p(auto lo, auto hi, auto blks) {
  if (al_is_null(blks)) {
    return nullptr;
  } else if ((lo < al_nth(int64_t{1}, al_head(blks))) && (al_nth(int64_t{0}, al_head(blks)) < hi)) {
    return true;
  } else {
    return xa_obj_wasm_dw_blk_overlaps_p(lo, hi, al_tail(blks));
  }
}

/// Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_emit_blks(auto blks, auto acc) {
  if (al_is_null(blks)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto b = al_head(blks);
    const auto lo = al_nth(int64_t{0}, b);
    const auto hi = al_nth(int64_t{1}, b);
    const auto vs = xa_dw_join(al_reverse(al_tail(al_tail(b))));
    return xa_obj_wasm_dw_emit_blks(
      al_tail(blks),
      al_cons(xa_dw_join(
        al_list(
          xa_dw_u8(int64_t{13}),
          xa_dw_u32(lo),
          xa_dw_u32(al_fx_sub(hi, lo)),
          vs,
          xa_dw_u8(int64_t{0})
        )
      ), acc)
    );
  }
}

/// Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
/// bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
/// or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_var_dies(auto dlocs, auto vmap, auto lvt, auto lmap, auto luse, auto np, auto ty_map, auto stmts, auto low, auto sz, auto name_fins, auto inl_ranges, auto seen, auto st, auto acc, auto blks) {
  if (al_is_null(dlocs)) {
    return al_cons(xa_dw_join(
      al_list(
        xa_dw_join(al_reverse(acc)),
        xa_obj_wasm_dw_emit_blks(al_reverse(blks), nullptr)
      )
    ), st);
  } else {
    const auto d = al_head(dlocs);
    const auto vnm = al_at_c<0>(d);
    const auto dsrc = al_at_c<1>(d);
    const auto rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np);
    const auto fin = al_if(al_is_null(rf), [&]() { return nullptr; }, [&]() { return al_head(rf); });
    const auto ssa = al_if(al_is_null(rf), [&]() { return al_at_c<2>(d); }, [&]() { return al_tail(rf); });
    const auto vty = al_if(((!al_is_null(rf)) && (!(al_equal(ssa, al_at_c<2>(d)))) && (al_len(d) > int64_t{5})), [&]() { return al_at_c<5>(d); }, [&]() { return al_at_c<3>(d); });
    if (al_is_null(fin)) {
      return xa_obj_wasm_dw_var_dies(
        al_tail(dlocs),
        vmap,
        lvt,
        lmap,
        luse,
        np,
        ty_map,
        stmts,
        low,
        sz,
        name_fins,
        inl_ranges,
        seen,
        st,
        acc,
        blks
      );
    } else {
      const auto f0 = al_if(al_is_int(dsrc), [&]() { return xa_dws_src_file(dsrc); }, [&]() { return int64_t{1}; });
      const auto l0 = al_if(al_is_int(dsrc), [&]() { return xa_dws_src_line(dsrc); }, [&]() { return int64_t{1}; });
      const auto f = al_if((f0 > int64_t{0}), [&]() { return f0; }, [&]() { return int64_t{1}; });
      const auto l = al_if((l0 > int64_t{0}), [&]() { return l0; }, [&]() { return int64_t{1}; });
      const auto shad_p = al_has(seen, vnm);
      const auto sp = al_if((al_truthy(shad_p) && (sz > int64_t{0})), [&]() { return xa_obj_wasm_dw_shadow_span(fin, f, l, al_get(name_fins, vnm), luse, stmts, sz); }, [&]() { return nullptr; });
      const auto abs_lo = al_if(al_is_null(sp), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(low, al_head(sp)); });
      const auto abs_hi = al_if(al_is_null(sp), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(low, al_tail(sp)); });
      if (al_truthy(shad_p) &&
        (al_is_null(sp) || al_truthy(xa_obj_wasm_dw_overlaps_p(abs_lo, abs_hi, inl_ranges)))) {
        return xa_obj_wasm_dw_var_dies(
          al_tail(dlocs),
          vmap,
          lvt,
          lmap,
          luse,
          np,
          ty_map,
          stmts,
          low,
          sz,
          name_fins,
          inl_ranges,
          seen,
          st,
          acc,
          blks
        );
      } else {
        const auto sr = xa_dw_strtab_add(vnm, st);
        const auto tk = xa_obj_wasm_dw_vty(
          vty,
          al_if(al_is_map(lvt), [&]() { return al_get(lvt, ssa); }, [&]() { return nullptr; })
        );
        const auto t0 = al_get(ty_map, tk);
        const auto ty = al_if(al_is_int(t0), [&]() { return t0; }, [&]() { return al_get(ty_map, "val"); });
        const auto vdie = xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{6}),
            xa_dw_u32(al_head(sr)),
            xa_dw_uleb(f),
            xa_dw_uleb(l),
            xa_dw_u32(ty),
            xa_obj_wasm_dw_loc_expr(fin)
          )
        );
        if (!al_truthy(shad_p)) {
          return xa_obj_wasm_dw_var_dies(
            al_tail(dlocs),
            vmap,
            lvt,
            lmap,
            luse,
            np,
            ty_map,
            stmts,
            low,
            sz,
            name_fins,
            inl_ranges,
            al_put(seen, vnm, true),
            al_tail(sr),
            al_cons(vdie, acc),
            blks
          );
        } else {
          const auto merged = xa_obj_wasm_dw_blk_add_eq(abs_lo, abs_hi, vdie, blks, nullptr);
          if (!al_is_null(merged)) {
            return xa_obj_wasm_dw_var_dies(
              al_tail(dlocs),
              vmap,
              lvt,
              lmap,
              luse,
              np,
              ty_map,
              stmts,
              low,
              sz,
              name_fins,
              inl_ranges,
              seen,
              al_tail(sr),
              acc,
              merged
            );
          } else if (al_truthy(xa_obj_wasm_dw_blk_overlaps_p(abs_lo, abs_hi, blks))) {
            return xa_obj_wasm_dw_var_dies(
              al_tail(dlocs),
              vmap,
              lvt,
              lmap,
              luse,
              np,
              ty_map,
              stmts,
              low,
              sz,
              name_fins,
              inl_ranges,
              seen,
              st,
              acc,
              blks
            );
          } else {
            return xa_obj_wasm_dw_var_dies(
              al_tail(dlocs),
              vmap,
              lvt,
              lmap,
              luse,
              np,
              ty_map,
              stmts,
              low,
              sz,
              name_fins,
              inl_ranges,
              seen,
              al_tail(sr),
              acc,
              al_cons(al_list(abs_lo, abs_hi, vdie), blks)
            );
          }
        }
      }
    }
  }
}

/// Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_sub_dies(auto subs, auto funs, auto ftypes, auto dbg_vmaps, auto inlm, auto ty_map, auto abs_map, auto st, auto acc) {
  if (al_is_null(subs)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto s = al_head(subs);
    const auto nm = al_nth(int64_t{0}, s);
    const auto low = al_nth(int64_t{3}, s);
    const auto sz = al_nth(int64_t{4}, s);
    const auto stmts = al_nth(int64_t{5}, s);
    const auto lmap = al_nth(int64_t{6}, s);
    const auto luse = al_nth(int64_t{7}, s);
    const auto dnm = al_if(al_is_str(al_nth(int64_t{8}, s)), [&]() { return al_nth(int64_t{8}, s); }, [&]() { return nm; });
    const auto sr = xa_dw_strtab_add(dnm, st);
    const auto vmr = al_if(al_is_map(dbg_vmaps), [&]() { return al_get(dbg_vmaps, nm); }, [&]() { return nullptr; });
    const auto pv = al_if(al_is_vec(vmr), [&]() { return al_at_c<2>(vmr); }, [&]() { return nullptr; });
    const auto np = xa_list_len(pv);
    const auto pnames = al_if(((!al_is_null(funs)) && (np > int64_t{0})), [&]() { return xa_dwl_params(xa_sb_get_val(dnm, funs)); }, [&]() { return nullptr; });
    const auto pr = al_if(al_is_null(pnames), [&]() { return al_cons("", al_tail(sr)); }, [&]() { return xa_obj_wasm_dw_param_dies(pnames, pv, int64_t{0}, ty_map, al_tail(sr), nullptr); });
    const auto inls = al_if(al_is_map(inlm), [&]() { return al_get(inlm, low); }, [&]() { return nullptr; });
    const auto inl_ranges = al_if(al_is_null(inls), [&]() { return nullptr; }, [&]() { return xa_obj_wasm_dw_inl_ranges(inls, abs_map, nullptr); });
    const auto dlocs = al_if((al_is_vec(vmr) && (al_len(vmr) > int64_t{3})), [&]() { return al_at_c<3>(vmr); }, [&]() { return nullptr; });
    const auto nfins = al_if(al_is_null(dlocs), [&]() { return nullptr; }, [&]() { return xa_obj_wasm_dw_name_fins(dlocs, al_at_c<0>(vmr), lmap, np, AlMap{}); });
    const auto vr = [&]() -> AlVal {
      if (al_is_null(dlocs)) {
        return al_cons("", al_tail(pr));
      } else {
        return xa_obj_wasm_dw_var_dies(
          dlocs,
          al_at_c<0>(vmr),
          al_at_c<1>(vmr),
          lmap,
          luse,
          np,
          ty_map,
          stmts,
          low,
          sz,
          nfins,
          inl_ranges,
          AlMap{},
          al_tail(pr),
          nullptr,
          nullptr
        );
      }
    }();
    const auto ib = al_if(al_is_null(inls), [&]() { return ""; }, [&]() { return xa_obj_wasm_dw_inl_dies(inls, abs_map, nullptr); });
    const auto kids = xa_dw_join(al_list(al_head(pr), al_head(vr), ib));
    const auto has_kids = (al_len(kids) > int64_t{0});
    const auto die = [&]() -> AlVal {
      if (al_truthy(has_kids)) {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{3}),
            xa_dw_u32(al_head(sr)),
            xa_dw_u32(al_nth(int64_t{1}, s)),
            xa_dw_u32(al_nth(int64_t{2}, s)),
            xa_dw_u32(low),
            xa_dw_u32(sz),
            kids,
            xa_dw_u8(int64_t{0})
          )
        );
      } else {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{2}),
            xa_dw_u32(al_head(sr)),
            xa_dw_u32(al_nth(int64_t{1}, s)),
            xa_dw_u32(al_nth(int64_t{2}, s)),
            xa_dw_u32(low),
            xa_dw_u32(sz)
          )
        );
      }
    }();
    return xa_obj_wasm_dw_sub_dies(
      al_tail(subs),
      funs,
      ftypes,
      dbg_vmaps,
      inlm,
      ty_map,
      abs_map,
      al_tail(vr),
      al_cons(die, acc)
    );
  }
}

/// Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_line_stmts(auto stmts, auto sz, auto cur_rel, auto cur_file, auto cur_line, auto acc) {
  if (al_is_null(stmts)) {
    return al_cons(cur_rel, acc);
  } else {
    const auto r = al_head(stmts);
    const auto ro = al_head(r);
    const auto src = al_tail(r);
    const auto f = xa_dws_src_file(src);
    const auto l = xa_dws_src_line(src);
    if ((ro <= cur_rel) ||
      (ro >= sz) ||
      (f <= int64_t{0}) ||
      (l <= int64_t{0}) ||
      ((f == cur_file) && (l == cur_line))) {
      return xa_obj_wasm_dw_line_stmts(al_tail(stmts), sz, cur_rel, cur_file, cur_line, acc);
    } else {
      const auto a1 = al_if((f == cur_file), [&]() { return acc; }, [&]() { return al_cons(xa_dw_uleb(f), al_cons(xa_dw_u8(int64_t{4}), acc)); });
      const auto a2 = al_if((l == cur_line), [&]() { return a1; }, [&]() { return al_cons(xa_dw_sleb(al_fx_sub(l, cur_line)), al_cons(xa_dw_u8(int64_t{3}), a1)); });
      const auto a3 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_uleb(al_fx_sub(ro, cur_rel)), al_cons(xa_dw_u8(int64_t{2}), a2)));
      return xa_obj_wasm_dw_line_stmts(al_tail(stmts), sz, ro, f, l, a3);
    }
  }
}

/// Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_line_seqs(auto subs, auto acc) {
  if (al_is_null(subs)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto s = al_head(subs);
    const auto f = al_nth(int64_t{1}, s);
    const auto l = al_nth(int64_t{2}, s);
    const auto low = al_nth(int64_t{3}, s);
    const auto sz = al_nth(int64_t{4}, s);
    const auto stmts = al_nth(int64_t{5}, s);
    const auto a0 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_sleb(al_fx_sub(l, int64_t{1})), al_cons(xa_dw_u8(int64_t{3}), al_cons(xa_dw_uleb(f), al_cons(xa_dw_u8(int64_t{4}), al_cons(xa_dw_u32(low), al_cons(xa_dw_u8(int64_t{2}), al_cons(xa_dw_u8(int64_t{5}), al_cons(xa_dw_u8(int64_t{0}), acc)))))))));
    const auto sr = xa_obj_wasm_dw_line_stmts(stmts, sz, int64_t{0}, f, l, a0);
    const auto a1 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_u8(int64_t{0}), al_cons(xa_dw_uleb(al_fx_sub(sz, al_head(sr))), al_cons(xa_dw_u8(int64_t{2}), al_tail(sr))))));
    return xa_obj_wasm_dw_line_seqs(al_tail(subs), a1);
  }
}

/// Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`.
// local
[[nodiscard]] AlVal xa_obj_wasm_dw_line(auto subs, auto usrcs) {
  const auto files = al_if(al_is_null(usrcs), [&]() { return al_list("<alien>"); }, [&]() { return usrcs; });
  const auto pro = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{251}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{13}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_line_files(files, nullptr)
    )
  );
  const auto prog = xa_obj_wasm_dw_line_seqs(subs, nullptr);
  const auto ulen = al_fx_add(al_fx_add(int64_t{6}, al_len(pro)), al_len(prog));
  return xa_dw_join(al_list(xa_dw_u32(ulen), xa_dw_u16(int64_t{4}), xa_dw_u32(al_len(pro)), pro, prog));
}

/// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
/// with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_wasm_dwarf_customs(auto funcs, auto all_names, auto dbg_rows, auto dbg_lmaps, auto nimp, auto u_start, auto u_end, auto remap, auto dbg, auto cmod, auto dbg_vmaps) {
  if (al_is_null(dbg)) {
    return nullptr;
  } else {
    const auto disp = xa_dw_display(dbg);
    const auto cdir = al_at_c<0>(disp);
    const auto usrcs = al_at_c<1>(disp);
    const auto scan = xa_dw_scan_sources(al_nth(int64_t{1}, dbg));
    const auto lmap = al_at_c<0>(scan);
    const auto structs = xa_dw_scan_structs(al_nth(int64_t{1}, dbg));
    const auto spans = xa_obj_wasm_code_spans(funcs);
    const auto kept = xa_be_wasm_keep_names(all_names, int64_t{0}, remap, nullptr);
    const auto fnames = xa_be_wasm_drop_n(kept, nimp);
    const auto uset = xa_obj_wasm_dw_user_set(u_start, u_end, remap, AlMap{});
    const auto subs = xa_obj_wasm_dw_subs(
      spans,
      fnames,
      dbg_rows,
      dbg_lmaps,
      uset,
      lmap,
      dbg_vmaps,
      nimp,
      nullptr
    );
    const auto bnds = al_if(al_is_null(subs), [&]() { return al_cons(int64_t{0}, int64_t{0}); }, [&]() { return xa_obj_wasm_dw_bounds(subs, al_nth(int64_t{3}, al_head(subs)), int64_t{0}); });
    const auto cu_lo = al_head(bnds);
    const auto cu_sz = al_fx_sub(al_tail(bnds), cu_lo);
    const auto p0 = xa_dw_strtab_add(xa_dw_producer(), xa_dw_strtab_new());
    const auto p1 = xa_dw_strtab_add(
      al_if(al_is_pair(usrcs), [&]() { return al_head(usrcs); }, [&]() { return "<alien>"; }),
      al_tail(p0)
    );
    const auto p2 = xa_dw_strtab_add(cdir, al_tail(p1));
    const auto cu_die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{1}),
        xa_dw_u32(al_head(p0)),
        xa_dw_u16(xa_dw_lang()),
        xa_dw_u32(al_head(p1)),
        xa_dw_u32(al_head(p2)),
        xa_dw_u32(int64_t{0}),
        xa_dw_u32(cu_lo),
        xa_dw_u32(cu_sz)
      )
    );
    const auto off0 = al_fx_add(int64_t{11}, al_len(cu_die));
    const auto bt = xa_obj_wasm_dw_base_types(off0, al_tail(p2));
    const auto off1 = al_fx_add(off0, al_len(al_at_c<0>(bt)));
    const auto st_ty = al_if(al_is_null(structs), [&]() { return std::vector<AlVal>{"", al_at_c<1>(bt), al_at_c<2>(bt)}; }, [&]() { return xa_obj_wasm_dw_structs(structs, al_at_c<1>(bt), off1, al_at_c<2>(bt), nullptr); });
    const auto off2 = al_fx_add(off1, al_len(al_at_c<0>(st_ty)));
    const auto inlm = xa_obj_wasm_dw_inlm(subs, AlMap{});
    const auto callees = al_if((al_len(inlm) > int64_t{0}), [&]() { return xa_dw_all_inl_callees(xa_dwc_isort(al_map_keys(inlm)), inlm, AlMap{}, nullptr); }, [&]() { return nullptr; });
    const auto ab = al_if(al_is_null(callees), [&]() { return std::vector<AlVal>{"", AlMap{}, al_at_c<2>(st_ty)}; }, [&]() { return xa_obj_wasm_dw_abs_subs(callees, lmap, off2, al_at_c<2>(st_ty), nullptr, AlMap{}); });
    const auto funs = al_if(al_is_null(cmod), [&]() { return nullptr; }, [&]() { return xa_cmod_xcmfuns(cmod); });
    const auto tt = al_if(al_is_null(cmod), [&]() { return nullptr; }, [&]() { return xa_cmod_typtbl(cmod); });
    const auto ftypes = al_if(al_is_pair(tt), [&]() { return al_head(tt); }, [&]() { return nullptr; });
    const auto sd = xa_obj_wasm_dw_sub_dies(
      subs,
      funs,
      ftypes,
      dbg_vmaps,
      inlm,
      al_at_c<1>(st_ty),
      al_at_c<1>(ab),
      al_at_c<2>(ab),
      nullptr
    );
    const auto body = xa_dw_join(al_cons(cu_die, al_cons(al_at_c<0>(bt), al_cons(al_at_c<0>(st_ty), al_cons(al_at_c<0>(ab), xa_append_fast(al_head(sd), al_list(xa_dw_u8(int64_t{0}))))))));
    const auto info = xa_dw_join(
      al_list(
        xa_dw_u32(al_fx_add(int64_t{7}, al_len(body))),
        xa_dw_u16(int64_t{4}),
        xa_dw_u32(int64_t{0}),
        xa_dw_u8(int64_t{4}),
        body
      )
    );
    const auto abbrev = xa_obj_wasm_dw_abbrev();
    const auto line = xa_obj_wasm_dw_line(subs, usrcs);
    const auto dstr = xa_dw_strtab_bytes(al_tail(sd));
    return al_list(
      al_list(".debug_abbrev", abbrev),
      al_list(".debug_info", info),
      al_list(".debug_line", line),
      al_list(".debug_str", dstr)
    );
  }
}

/// Mark signature indices referenced by surviving functions or imports.
[[nodiscard]] AlVal xa_obj_wasm_pp_type_uses(auto recs, auto col, auto m) {
  if (al_is_null(recs)) {
    return m;
  } else {
    return xa_obj_wasm_pp_type_uses(
      al_tail(recs),
      col,
      al_put(m, al_nth(col, al_head(recs)), true)
    );
  }
}

/// Retain live signatures, recording the old-to-new index map in declaration order.
[[nodiscard]] AlVal xa_obj_wasm_pp_type_plan(auto types, auto uses, auto i, auto j, auto m, auto acc) {
  if (al_is_null(types)) {
    return al_cons(al_reverse(acc), m);
  } else if (!(al_has(uses, i))) {
    return xa_obj_wasm_pp_type_plan(al_tail(types), uses, al_fx_add(i, int64_t{1}), j, m, acc);
  } else {
    return xa_obj_wasm_pp_type_plan(
      al_tail(types),
      uses,
      al_fx_add(i, int64_t{1}),
      al_fx_add(j, int64_t{1}),
      al_put(m, i, j),
      al_cons(al_head(types), acc)
    );
  }
}

/// Rewrite imports or defined functions, preserving all non-signature fields.
[[nodiscard]] AlVal xa_obj_wasm_pp_type_recs(auto recs, auto imports_p, auto m, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    return xa_obj_wasm_pp_type_recs(
      al_tail(recs),
      imports_p,
      m,
      al_cons(al_if(al_truthy(imports_p), [&]() { return al_list(al_head(r), al_nth(int64_t{1}, r), al_get(m, al_nth(int64_t{2}, r))); }, [&]() { return al_cons(al_get(m, al_head(r)), al_tail(r)); }), acc)
    );
  }
}

/// Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1.
[[nodiscard]] AlVal xa_obj_wasm_pp_types(auto types, auto imports, auto funcs) {
  const auto uses = xa_obj_wasm_pp_type_uses(
    imports,
    int64_t{2},
    xa_obj_wasm_pp_type_uses(
      funcs,
      int64_t{0},
      al_put(al_put(AlMap{}, int64_t{0}, true), int64_t{1}, true)
    )
  );
  const auto plan = xa_obj_wasm_pp_type_plan(types, uses, int64_t{0}, int64_t{0}, AlMap{}, nullptr);
  return al_list(
    al_head(plan),
    xa_obj_wasm_pp_type_recs(imports, true, al_tail(plan), nullptr),
    xa_obj_wasm_pp_type_recs(funcs, nullptr, al_tail(plan), nullptr)
  );
}

/// Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7).
[[nodiscard]] AlVal xa_obj_wasm_pp_run(auto body, auto rv) {
  const auto r = xa_obj_wasm_pp_body(body, int64_t{64}, nullptr, rv, int64_t{7});
  return xa_obj_wasm_pp_fix(
    al_nth(int64_t{0}, r),
    xa_obj_wasm_pp_imp_map(int64_t{0}, int64_t{16}, AlMap{}),
    al_nth(int64_t{3}, r),
    nullptr
  );
}

/// Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases.
[[nodiscard]] AlVal xa_obj_wasm_pp_rec(auto body) {
  const auto r = xa_obj_wasm_pp_body(body, int64_t{0}, nullptr, nullptr, int64_t{0});
  return al_list(
    int64_t{0},
    nullptr,
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Name of each failing post-pass case among (name got want) triples.
[[nodiscard]] AlVal xa_obj_wasm_pp_check(auto cases, auto acc) {
  if (al_is_null(cases)) {
    return al_reverse(acc);
  } else if (al_equal(al_nth(int64_t{1}, al_head(cases)), al_nth(int64_t{2}, al_head(cases)))) {
    return xa_obj_wasm_pp_check(al_tail(cases), acc);
  } else {
    return xa_obj_wasm_pp_check(al_tail(cases), al_cons(al_nth(int64_t{0}, al_head(cases)), acc));
  }
}

/// Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
/// depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
[[nodiscard]] AlVal xa_obj_wasm_pp_selftest() {
  const auto tbr = al_list(al_sym("tbr"));
  const auto sh = xa_obj_wasm_pp_shake(
    al_list(
      xa_obj_wasm_pp_rec(al_list(int64_t{16}, int64_t{3})),
      xa_obj_wasm_pp_rec(al_list(int64_t{16}, int64_t{1})),
      xa_obj_wasm_pp_rec(al_list(int64_t{16}, int64_t{0}))
    ),
    int64_t{1},
    al_list(int64_t{1})
  );
  const auto rl = xa_obj_wasm_pp_body(
    al_list(
      int64_t{32},
      int64_t{3},
      int64_t{32},
      int64_t{3},
      int64_t{124},
      int64_t{32},
      int64_t{2},
      int64_t{26},
      int64_t{34},
      int64_t{0},
      int64_t{26}
    ),
    int64_t{1},
    al_list(int64_t{126}, int64_t{127}, int64_t{126}, int64_t{126}),
    nullptr,
    int64_t{0}
  );
  const auto ts = xa_obj_wasm_pp_types(
    al_list(al_sym("closure"), al_sym("tag"), al_sym("dead"), al_sym("live")),
    al_list(al_list("env", "f", int64_t{3})),
    al_list(al_list(int64_t{3}, nullptr, nullptr))
  );
  return xa_obj_wasm_pp_check(
    al_list(
      al_list(
        "tee-and-elide",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{34},
          int64_t{1},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{26}
        )
      ),
      al_list(
        "immediates",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{66},
            int64_t{33},
            int64_t{32},
            int64_t{33},
            int64_t{33},
            int64_t{33},
            int64_t{32},
            int64_t{5},
            int64_t{65},
            int64_t{161},
            int64_t{33},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{66},
          int64_t{33},
          int64_t{32},
          int64_t{33},
          int64_t{33},
          int64_t{33},
          int64_t{32},
          int64_t{5},
          int64_t{65},
          int64_t{161},
          int64_t{33},
          int64_t{26}
        )
      ),
      al_list(
        "cmp-invert",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{32},
            int64_t{1},
            int64_t{81},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{69},
            int64_t{13},
            int64_t{0}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{32},
          int64_t{1},
          int64_t{82},
          int64_t{13},
          int64_t{0}
        )
      ),
      al_list(
        "cmp-keep",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{32},
            int64_t{1},
            int64_t{81},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{69},
            int64_t{32},
            int64_t{2},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{32},
          int64_t{1},
          int64_t{81},
          int64_t{34},
          int64_t{2},
          int64_t{69},
          int64_t{32},
          int64_t{2},
          int64_t{26}
        )
      ),
      al_list(
        "trap-depth",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{2},
            int64_t{64},
            int64_t{65},
            int64_t{1},
            tbr,
            int64_t{12},
            int64_t{1},
            int64_t{65},
            int64_t{0},
            int64_t{14},
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{11},
            int64_t{0}
          ),
          nullptr
        ),
        al_list(
          int64_t{2},
          int64_t{64},
          int64_t{2},
          int64_t{64},
          int64_t{65},
          int64_t{1},
          int64_t{13},
          int64_t{1},
          int64_t{12},
          int64_t{2},
          int64_t{65},
          int64_t{0},
          int64_t{14},
          int64_t{1},
          int64_t{0},
          int64_t{2},
          int64_t{11},
          int64_t{0},
          int64_t{11},
          int64_t{16},
          int64_t{7},
          int64_t{0}
        )
      ),
      al_list(
        "trap-result",
        xa_obj_wasm_pp_run(
          al_list(int64_t{65}, int64_t{1}, tbr, int64_t{66}, int64_t{5}),
          al_list(int64_t{126})
        ),
        al_list(
          int64_t{2},
          int64_t{64},
          int64_t{2},
          int64_t{126},
          int64_t{65},
          int64_t{1},
          int64_t{13},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{11},
          int64_t{15},
          int64_t{11},
          int64_t{16},
          int64_t{7},
          int64_t{0}
        )
      ),
      al_list("shake-funcs", xa_list_len(al_head(sh)), int64_t{2}),
      al_list(
        "shake-calls",
        al_nth(int64_t{2}, al_head(al_head(sh))),
        al_list(int64_t{16}, int64_t{2})
      ),
      al_list(
        "shake-import",
        al_nth(int64_t{2}, al_nth(int64_t{1}, al_head(sh))),
        al_list(int64_t{16}, int64_t{0})
      ),
      al_list("shake-dead", al_get(al_tail(sh), int64_t{2}), nullptr),
      al_list(
        "compact-types-keeps-implicit-indices",
        ts,
        al_list(
          al_list(al_sym("closure"), al_sym("tag"), al_sym("live")),
          al_list(al_list("env", "f", int64_t{2})),
          al_list(al_list(int64_t{2}, nullptr, nullptr))
        )
      ),
      al_list("relocal-decls", al_nth(int64_t{2}, rl), al_list(int64_t{126}, int64_t{127})),
      al_list(
        "relocal-body",
        xa_obj_wasm_pp_fix(al_nth(int64_t{0}, rl), AlMap{}, al_nth(int64_t{3}, rl), nullptr),
        al_list(
          int64_t{32},
          int64_t{1},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{32},
          int64_t{2},
          int64_t{26},
          int64_t{26}
        )
      ),
      al_list(
        "spg-add",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{66},
            int64_t{5},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(int64_t{32}, int64_t{0}, int64_t{66}, int64_t{5}, int64_t{124}, int64_t{26})
      ),
      al_list(
        "spg-lt-flip",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{2},
            int64_t{32},
            int64_t{1},
            int64_t{83},
            int64_t{69},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(int64_t{32}, int64_t{0}, int64_t{32}, int64_t{2}, int64_t{87}, int64_t{26})
      ),
      al_list(
        "spg-i32-add",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{65},
            int64_t{5},
            int64_t{32},
            int64_t{1},
            int64_t{106},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(int64_t{32}, int64_t{0}, int64_t{65}, int64_t{5}, int64_t{106}, int64_t{26})
      ),
      al_list(
        "spg-i32-lt-flip",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{2},
            int64_t{32},
            int64_t{1},
            int64_t{72},
            int64_t{69},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(int64_t{32}, int64_t{0}, int64_t{32}, int64_t{2}, int64_t{76}, int64_t{26})
      ),
      al_list(
        "spg-neg-two-reads",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{66},
            int64_t{5},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{33},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{26}
        )
      ),
      al_list(
        "spg-neg-push-pend",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{34},
          int64_t{1},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{26}
        )
      ),
      al_list(
        "spg-neg-sub",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{66},
            int64_t{5},
            int64_t{32},
            int64_t{1},
            int64_t{125},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{33},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{32},
          int64_t{1},
          int64_t{125},
          int64_t{26}
        )
      ),
      al_list(
        "spg-neg-tee",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{66},
            int64_t{5},
            int64_t{34},
            int64_t{2},
            int64_t{32},
            int64_t{1},
            int64_t{124},
            int64_t{32},
            int64_t{2},
            int64_t{124},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{33},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{34},
          int64_t{2},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{32},
          int64_t{2},
          int64_t{124},
          int64_t{26}
        )
      ),
      al_list(
        "simd-const",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{253},
            int64_t{12},
            int64_t{33},
            int64_t{0},
            int64_t{32},
            int64_t{0},
            int64_t{34},
            int64_t{1},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{34},
            int64_t{3},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{253},
          int64_t{12},
          int64_t{33},
          int64_t{0},
          int64_t{32},
          int64_t{0},
          int64_t{34},
          int64_t{1},
          int64_t{33},
          int64_t{1},
          int64_t{32},
          int64_t{1},
          int64_t{33},
          int64_t{2},
          int64_t{32},
          int64_t{2},
          int64_t{34},
          int64_t{3},
          int64_t{26}
        )
      ),
      al_list(
        "simd-lane",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{253},
            int64_t{27},
            int64_t{32},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(int64_t{32}, int64_t{0}, int64_t{253}, int64_t{27}, int64_t{32}, int64_t{26})
      ),
      al_list(
        "simd-wide-sub",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{32},
            int64_t{1},
            int64_t{253},
            int64_t{174},
            int64_t{1},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{32},
          int64_t{1},
          int64_t{253},
          int64_t{174},
          int64_t{1},
          int64_t{26}
        )
      ),
      al_list(
        "simd-memarg",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{253},
            int64_t{0},
            int64_t{4},
            int64_t{33},
            int64_t{33},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{253},
          int64_t{0},
          int64_t{4},
          int64_t{33},
          int64_t{26}
        )
      ),
      al_list(
        "simd-load-lane",
        xa_obj_wasm_pp_run(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{32},
            int64_t{1},
            int64_t{253},
            int64_t{84},
            int64_t{0},
            int64_t{0},
            int64_t{32},
            int64_t{33},
            int64_t{2},
            int64_t{32},
            int64_t{2},
            int64_t{26}
          ),
          nullptr
        ),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{32},
          int64_t{1},
          int64_t{253},
          int64_t{84},
          int64_t{0},
          int64_t{0},
          int64_t{32},
          int64_t{26}
        )
      ),
      al_list(
        "shake-ref-func",
        al_nth(int64_t{2}, al_head(al_head(xa_obj_wasm_pp_shake(
          al_list(
            xa_obj_wasm_pp_rec(al_list(int64_t{210}, int64_t{3}, int64_t{26})),
            xa_obj_wasm_pp_rec(al_list(int64_t{16}, int64_t{1})),
            xa_obj_wasm_pp_rec(al_list(int64_t{16}, int64_t{0}))
          ),
          int64_t{1},
          al_list(int64_t{1})
        )))),
        al_list(int64_t{210}, int64_t{2}, int64_t{26})
      )
    ),
    nullptr
  );
}

/// Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_test(auto body) {
  const auto r = xa_obj_wasm_pp_body_rw(
    body,
    int64_t{1},
    al_list(int64_t{126}, int64_t{126}),
    nullptr,
    int64_t{7}
  );
  return xa_obj_wasm_pp_fix(
    al_head(r),
    xa_obj_wasm_pp_imp_map(int64_t{0}, int64_t{16}, AlMap{}),
    AlMap{},
    nullptr
  );
}

/// Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains.
[[nodiscard]] AlVal xa_obj_wasm_pp_copy_selftest() {
  const auto modified = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{33},
    int64_t{1},
    int64_t{66},
    int64_t{5},
    int64_t{34},
    int64_t{0},
    int64_t{26},
    int64_t{32},
    int64_t{1},
    int64_t{26}
  );
  const auto branch = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{33},
    int64_t{1},
    int64_t{65},
    int64_t{1},
    int64_t{4},
    int64_t{64},
    int64_t{66},
    int64_t{5},
    int64_t{33},
    int64_t{0},
    int64_t{11},
    int64_t{32},
    int64_t{1},
    int64_t{26}
  );
  const auto reload = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{33},
    int64_t{1},
    int64_t{16},
    int64_t{3},
    int64_t{65},
    int64_t{0},
    int64_t{41},
    int64_t{3},
    int64_t{0},
    int64_t{33},
    int64_t{1},
    int64_t{32},
    int64_t{1},
    int64_t{26}
  );
  const auto twice = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{33},
    int64_t{1},
    int64_t{1},
    int64_t{32},
    int64_t{1},
    int64_t{32},
    int64_t{1},
    int64_t{124},
    int64_t{26}
  );
  const auto spg_alias = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{66},
    int64_t{1},
    int64_t{124},
    int64_t{33},
    int64_t{1},
    int64_t{32},
    int64_t{1},
    int64_t{33},
    int64_t{2},
    int64_t{66},
    int64_t{5},
    int64_t{32},
    int64_t{2},
    int64_t{124},
    int64_t{26}
  );
  const auto spg_alias2 = al_list(
    int64_t{32},
    int64_t{0},
    int64_t{66},
    int64_t{1},
    int64_t{124},
    int64_t{33},
    int64_t{1},
    int64_t{32},
    int64_t{1},
    int64_t{33},
    int64_t{2},
    int64_t{66},
    int64_t{5},
    int64_t{32},
    int64_t{2},
    int64_t{124},
    int64_t{32},
    int64_t{1},
    int64_t{124},
    int64_t{26}
  );
  return xa_obj_wasm_pp_check(
    al_list(
      al_list(
        "copy-single",
        xa_obj_wasm_pp_copy_test(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{26}
          )
        ),
        al_list(int64_t{1}, int64_t{32}, int64_t{0}, int64_t{26})
      ),
      al_list("copy-tee-modified", xa_obj_wasm_pp_copy_test(modified), modified),
      al_list("copy-branch-boundary", xa_obj_wasm_pp_copy_test(branch), branch),
      al_list(
        "copy-gc-reload",
        xa_obj_wasm_pp_copy_test(reload),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{33},
          int64_t{1},
          int64_t{16},
          int64_t{3},
          int64_t{65},
          int64_t{0},
          int64_t{41},
          int64_t{3},
          int64_t{0},
          int64_t{26}
        )
      ),
      al_list("copy-two-reads", xa_obj_wasm_pp_copy_test(twice), twice),
      al_list(
        "copy-chain",
        xa_obj_wasm_pp_copy_test(
          al_list(
            int64_t{32},
            int64_t{0},
            int64_t{33},
            int64_t{1},
            int64_t{1},
            int64_t{32},
            int64_t{1},
            int64_t{33},
            int64_t{2},
            int64_t{1},
            int64_t{66},
            int64_t{5},
            int64_t{33},
            int64_t{0},
            int64_t{32},
            int64_t{2},
            int64_t{26}
          )
        ),
        al_list(
          int64_t{1},
          int64_t{32},
          int64_t{0},
          int64_t{33},
          int64_t{2},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{33},
          int64_t{0},
          int64_t{32},
          int64_t{2},
          int64_t{26}
        )
      ),
      al_list(
        "spg-neg-aliased",
        xa_obj_wasm_pp_copy_test(spg_alias),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{66},
          int64_t{1},
          int64_t{124},
          int64_t{33},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{26}
        )
      ),
      al_list(
        "spg-neg-aliased-extra",
        xa_obj_wasm_pp_copy_test(spg_alias2),
        al_list(
          int64_t{32},
          int64_t{0},
          int64_t{66},
          int64_t{1},
          int64_t{124},
          int64_t{33},
          int64_t{1},
          int64_t{66},
          int64_t{5},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{32},
          int64_t{1},
          int64_t{124},
          int64_t{26}
        )
      )
    ),
    nullptr
  );
}

/// Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages).
[[nodiscard]] AlVal xa_obj_wasm_mem_import_selftest() {
  const auto only_mem = xa_obj_wasm_emit(al_list(al_cons(al_sym("mem-import"), al_list("env", "memory", int64_t{16}, int64_t{4096}))));
  const auto with_fn = xa_obj_wasm_emit(
    al_list(
      al_cons(al_sym("types"), al_list(al_list(nullptr, nullptr))),
      al_cons(al_sym("imports"), al_list(al_list("env", "p", int64_t{0}))),
      al_cons(al_sym("mem-import"), al_list("env", "memory", int64_t{64}, int64_t{32768}))
    )
  );
  const auto big_def = xa_obj_wasm_emit(al_list(al_cons(al_sym("memory"), al_list(int64_t{16}, int64_t{65536}))));
  return xa_obj_wasm_pp_check(
    al_list(
      al_list(
        "mem-import-only",
        only_mem,
        al_list(
          int64_t{0},
          int64_t{97},
          int64_t{115},
          int64_t{109},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{17},
          int64_t{1},
          int64_t{3},
          int64_t{101},
          int64_t{110},
          int64_t{118},
          int64_t{6},
          int64_t{109},
          int64_t{101},
          int64_t{109},
          int64_t{111},
          int64_t{114},
          int64_t{121},
          int64_t{2},
          int64_t{1},
          int64_t{16},
          int64_t{128},
          int64_t{32}
        )
      ),
      al_list(
        "mem-import-with-fn",
        with_fn,
        al_list(
          int64_t{0},
          int64_t{97},
          int64_t{115},
          int64_t{109},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{4},
          int64_t{1},
          int64_t{96},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{26},
          int64_t{2},
          int64_t{3},
          int64_t{101},
          int64_t{110},
          int64_t{118},
          int64_t{1},
          int64_t{112},
          int64_t{0},
          int64_t{0},
          int64_t{3},
          int64_t{101},
          int64_t{110},
          int64_t{118},
          int64_t{6},
          int64_t{109},
          int64_t{101},
          int64_t{109},
          int64_t{111},
          int64_t{114},
          int64_t{121},
          int64_t{2},
          int64_t{1},
          int64_t{64},
          int64_t{128},
          int64_t{128},
          int64_t{2}
        )
      ),
      al_list(
        "mem-def-65536",
        big_def,
        al_list(
          int64_t{0},
          int64_t{97},
          int64_t{115},
          int64_t{109},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{5},
          int64_t{6},
          int64_t{1},
          int64_t{1},
          int64_t{16},
          int64_t{128},
          int64_t{128},
          int64_t{4}
        )
      )
    ),
    nullptr
  );
}

/// CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes.
// effects: !io
[[nodiscard]] AlVal xa_obj_wasm_pp_selftest_cli() {
  const auto bad = xa_append_fast(
    xa_obj_wasm_pp_selftest(),
    xa_append_fast(xa_obj_wasm_pp_copy_selftest(), xa_obj_wasm_mem_import_selftest())
  );
  if (al_is_null(bad)) {
    (void)(al_print("[PASS] wasm body post-pass self-test (38 cases)"));
    return int64_t{0};
  } else {
    throw std::runtime_error(al_str(al_cat("wasm body post-pass self-test failed: ", al_format_sexp(bad))));
  }
}

/// Build a small module exercising every section and the tail-call, br_table, memory and EH encoders.
[[nodiscard]] AlVal xa_obj_wasm_selftest_spec() {
  const auto i64 = xa_obj_wasm_i64();
  const auto i32 = xa_obj_wasm_i32();
  const auto b0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_set(int64_t{1}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_block(int64_t{64}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_loop(int64_t{64}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_local_get(int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_op(int64_t{80}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_br_if(int64_t{1}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_block(int64_t{64}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_obj_wasm_i32_const(int64_t{0}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_obj_wasm_br_table(al_list(int64_t{0}, int64_t{0}), int64_t{0}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_obj_wasm_end(_x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_obj_wasm_local_get(int64_t{1}, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_obj_wasm_local_get(int64_t{0}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_obj_wasm_op(int64_t{124}, _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_obj_wasm_local_set(int64_t{1}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_obj_wasm_local_get(int64_t{0}, _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_obj_wasm_i64_const(int64_t{1}, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_obj_wasm_op(int64_t{125}, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_obj_wasm_local_set(int64_t{0}, _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_obj_wasm_br(int64_t{0}, _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_obj_wasm_end(_x_th_21);
    [[maybe_unused]] const auto _x_th_23 = xa_obj_wasm_end(_x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_obj_wasm_local_get(int64_t{1}, _x_th_23);
    return xa_obj_wasm_return_call(int64_t{2}, _x_th_24);
  }();
  const auto b1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(int64_t{4096}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_i32_const(int64_t{4096}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{0}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_memory_size(_x_th_6);
    return xa_obj_wasm_drop(_x_th_7);
  }();
  const auto b2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_try(int64_t{64}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_throw(int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_catch(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_end(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_i64_const(int64_t{-7046029254386353131LL}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_drop(_x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_i64_const(int64_t{5}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_i32_const(int64_t{0}, _x_th_8);
    return xa_obj_wasm_return_call_indirect(int64_t{0}, _x_th_9);
  }();
  const auto b3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_call(int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(al_big_int("9223372036854775808"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{133}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_global_set(int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_memory_grow(_x_th_6);
    return xa_obj_wasm_drop(_x_th_7);
  }();
  return al_list(
    al_cons(al_sym("types"), al_list(
      al_list(al_list(i64), al_list(i64)),
      al_list(nullptr, al_list(i64)),
      al_list(nullptr, nullptr)
    )),
    al_cons(al_sym("imports"), al_list(al_list("fixture", "init", int64_t{1}))),
    al_cons(al_sym("funcs"), al_list(
      al_list(int64_t{0}, al_list(i64), al_reverse(b0)),
      al_list(int64_t{0}, nullptr, al_reverse(b1)),
      al_list(int64_t{1}, nullptr, al_reverse(b2)),
      al_list(int64_t{2}, nullptr, al_reverse(b3))
    )),
    al_cons(al_sym("table"), al_list(int64_t{1}, int64_t{1})),
    al_cons(al_sym("memory"), al_list(int64_t{1}, int64_t{16})),
    al_cons(al_sym("tags"), al_list(int64_t{2})),
    al_cons(al_sym("globals"), al_list(al_list(i64, true, al_reverse(xa_obj_wasm_i64_const(int64_t{0}, nullptr))))),
    al_cons(al_sym("exports"), al_list(
      al_list("sum", int64_t{0}, int64_t{1}),
      al_list("eh", int64_t{0}, int64_t{3}),
      al_list("memory", int64_t{2}, int64_t{0}),
      al_list("g0", int64_t{3}, int64_t{0})
    )),
    al_cons(al_sym("start"), int64_t{4}),
    al_cons(al_sym("elems"), al_list(al_list(int64_t{0}, al_list(int64_t{2})))),
    al_cons(al_sym("datas"), al_list(al_list(int64_t{8192}, al_list(int64_t{104}, int64_t{105})))),
    al_cons(al_sym("names"), al_list("fixture_init", "sum", "mem_rt", "eh", "fixture_start")),
    al_cons(al_sym("customs"), al_list(al_list("alien.fixture", "encoder")))
  );
}

/// Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun).
[[nodiscard]] AlVal xa_obj_wasm_selftest_bytes() {
  return xa_obj_wasm_emit(xa_obj_wasm_selftest_spec());
}

/// CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module.
// effects: (!io !fs)
[[nodiscard]] AlVal xa_obj_wasm_selftest_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  const auto out = al_if(al_is_pair(av), [&]() { return al_head(av); }, [&]() { return "selftest.wasm"; });
  (void)(xa_obj_write_file(out, xa_obj_wasm_selftest_bytes()));
  return int64_t{0};
}

