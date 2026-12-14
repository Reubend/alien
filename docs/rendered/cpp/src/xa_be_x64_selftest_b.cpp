// [Alien pure view (cpp) | 107 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_be_x64_param_fty(auto p);
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err);
[[nodiscard]] AlVal xa_be_x64_count_param_tys(auto params, auto ng, auto nf);
[[nodiscard]] AlVal xa_be_x64_tramp_catch_barrier_onto(auto c_sym, auto acc);
[[nodiscard]] AlVal xa_be_x64_tramp_clear_err_onto(auto l_skip, auto acc);
[[nodiscard]] AlVal xa_be_x64_st_avx2_bad_go(auto insts, auto valtbl, auto vmap, auto lm, int64_t k, auto acc);
[[nodiscard]] AlVal xa_be_x64_lv_setcc_ztest_selftest();
[[nodiscard]] AlVal xa_be_x64_nosb2_imm_selftest();

/// Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
[[nodiscard]] AlVal xa_be_x64_tramp_nil_slots(auto idx, auto m, auto acc) {
  if (idx >= m) {
    return acc;
  } else {
    return xa_be_x64_tramp_nil_slots(
      al_fx_add(idx, int64_t{1}),
      m,
      al_cons(al_list(
        int64_t{142},
        int64_t{5},
        al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8})),
        int64_t{7}
      ), acc)
    );
  }
}

/// Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc(auto offs, auto idx, auto base_off, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto tc_off = al_head(offs);
    const auto slot_off = al_fx_sub(base_off, al_fx_mul(idx, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, tc_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{5}, slot_off, int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_save_tc(al_tail(offs), al_fx_add(idx, int64_t{1}), base_off, _x_th_3);
  }
}

/// Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
[[nodiscard]] AlVal xa_be_x64_tramp_restore_tc(auto offs, auto idx, auto base_off, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto tc_off = al_head(offs);
    const auto slot_off = al_fx_sub(base_off, al_fx_mul(idx, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, slot_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, tc_off, int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_restore_tc(al_tail(offs), al_fx_add(idx, int64_t{1}), base_off, _x_th_3);
  }
}

/// Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
/// skips wrgsbase / arch_prctl when old_gs == tc (already installed).
[[nodiscard]] AlVal xa_be_x64_tramp_emit_gs_restore(auto lprctl, auto ldone, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{128}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{70032}, int64_t{11}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, int64_t{112}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{120}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{22}, int64_t{6}, int64_t{11}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "e", ldone), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{5}, "e", lprctl), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{178}, int64_t{6}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{7}, ldone), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{0}, lprctl), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{4}, int64_t{0}, int64_t{158}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{4}, int64_t{7}, int64_t{4097}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{53}), _x_th_15);
  return al_cons(al_list(int64_t{0}, ldone), _x_th_16);
}

/// Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
[[nodiscard]] AlVal xa_be_x64_tramp_save_gprs(auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto reg = al_nth(i, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    return xa_be_x64_tramp_save_gprs(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(int64_t{3}, int64_t{4}, al_fx_mul(i, int64_t{8}), reg), acc)
    );
  }
}

/// Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
[[nodiscard]] AlVal xa_be_x64_tramp_save_fprs(auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_x64_tramp_save_fprs(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(int64_t{96}, int64_t{4}, al_fx_add(int64_t{48}, al_fx_mul(i, int64_t{8})), i), acc)
    );
  }
}

/// Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
/// branching per argument; all C argument registers remain intact until the single guard branch completes.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_leaf_cnt_i64(auto params, auto n) {
  if (al_is_null(params)) {
    return n;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    return xa_be_x64_tramp_leaf_cnt_i64(
      al_tail(params),
      al_if((al_equal(fty, "i64") || al_equal(fty, "int")), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_tramp_leaf_chk_loop(auto params, auto gi, auto use_bias, auto lslow, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    if (al_truthy(use_bias) && (al_equal(fty, "i64") || al_equal(fty, "int"))) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{148}, int64_t{0}, reg, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{61}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_leaf_chk_loop(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        use_bias,
        lslow,
        _x_th_4
      );
    } else if (al_equal(fty, "i64") || al_equal(fty, "int")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{27}, int64_t{0}, reg), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_5);
      return xa_be_x64_tramp_leaf_chk_loop(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        use_bias,
        lslow,
        _x_th_6
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{60}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_leaf_chk_loop(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        use_bias,
        lslow,
        _x_th_4
      );
    } else {
      return xa_be_x64_tramp_leaf_chk_loop(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        use_bias,
        lslow,
        acc
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_tramp_leaf_chk_args(auto params, auto gi, auto lslow, auto acc) {
  const auto use_bias = ((gi == int64_t{0}) && (xa_be_x64_tramp_leaf_cnt_i64(params, int64_t{0}) >= int64_t{2}));
  const auto acc0 = al_if(al_truthy(use_bias), [&]() { return al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{1152921504606846976LL}), acc); }, [&]() { return acc; });
  return xa_be_x64_tramp_leaf_chk_loop(params, gi, use_bias, lslow, acc0);
}

/// Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
/// trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
/// a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
[[nodiscard]] AlVal xa_be_x64_tramp_leaf_tag_args(auto params, auto gi, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto reg = al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    if (al_equal(fty, "i64") ||
      al_equal(fty, "int") ||
      al_equal(fty, "u64") ||
      al_equal(fty, "c-ptr")) {
      return xa_be_x64_tramp_leaf_tag_args(
        al_tail(params),
        al_fx_add(gi, int64_t{1}),
        al_cons(al_list(int64_t{34}, reg, int64_t{3}), acc)
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{145}, int64_t{32}, reg, reg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{34}, reg, int64_t{3}), _x_th_2);
      return xa_be_x64_tramp_leaf_tag_args(al_tail(params), al_fx_add(gi, int64_t{1}), _x_th_3);
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{56}, reg, reg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{34}, reg, int64_t{3}), _x_th_2);
      return xa_be_x64_tramp_leaf_tag_args(al_tail(params), al_fx_add(gi, int64_t{1}), _x_th_3);
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{141}, reg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, reg, reg), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{1}, reg, int64_t{11}), _x_th_6);
      return xa_be_x64_tramp_leaf_tag_args(al_tail(params), al_fx_add(gi, int64_t{1}), _x_th_7);
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-tramp-leaf-tag-args: unsupported type: ", fty)));
    }
  }
}

/// Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
[[nodiscard]] AlVal xa_be_x64_tramp_load_alien_args(auto idx, auto n, auto acc) {
  if (idx >= n) {
    if (n > int64_t{6}) {
      return al_cons(al_list(int64_t{150}, int64_t{200}, al_fx_sub(n, int64_t{6})), acc);
    } else {
      return acc;
    }
  } else {
    const auto slot_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    if (idx < int64_t{6}) {
      const auto reg = al_nth(idx, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      return xa_be_x64_tramp_load_alien_args(
        al_fx_add(idx, int64_t{1}),
        n,
        al_cons(al_list(int64_t{2}, reg, int64_t{5}, slot_off), acc)
      );
    } else {
      const auto ex_off = al_fx_add(int64_t{512}, al_fx_mul(al_fx_sub(idx, int64_t{6}), int64_t{8}));
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, slot_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, ex_off, int64_t{11}), _x_th_2);
      return xa_be_x64_tramp_load_alien_args(al_fx_add(idx, int64_t{1}), n, _x_th_3);
    }
  }
}

/// Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
/// inlining the fixnum fast path for i64/int/u64/c-ptr returns.
[[nodiscard]] AlVal xa_be_x64_tramp_unmarshal_ret(auto ret_ty, auto outer_off, auto c_sym, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    const auto l_sl = al_cat(".Ltramp_ri64s_", c_sym);
    const auto l_dn = al_cat(".Ltramp_ri64d_", c_sym);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{10}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{5}, "ne", l_sl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{7}, l_dn), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_sl), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i64"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_dn), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_12);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_13);
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    const auto l_sl = al_cat(".Ltramp_ru64s_", c_sym);
    const auto l_dn = al_cat(".Ltramp_ru64d_", c_sym);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{10}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{5}, "ne", l_sl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{10}, int64_t{7}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "l", l_sl), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{7}, l_dn), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_sl), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u64"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{0}, l_dn), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_14);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_15);
  } else if (al_equal(ret_ty, "i32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "bool")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_6);
  } else if (al_equal(ret_ty, "f64")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{96}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "f32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{117}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_4);
    return al_cons(al_list(int64_t{115}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_5);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty)));
  }
}

/// Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_opts(auto export_decl, [[maybe_unused]] auto lib_pfx, auto alien_fn_lbl) {
  return xa_be_x64_emit_export_c_tramp_sysv_v2_err(
    xa_ffi_exp_c_sym(export_decl),
    al_if(al_is_str(alien_fn_lbl), [&]() { return alien_fn_lbl; }, [&]() { return al_str(xa_ffi_exp_alien_fn(export_decl)); }),
    xa_ffi_exp_params(export_decl),
    al_str(xa_ffi_exp_ret(export_decl)),
    nullptr,
    xa_ffi_exp_on_error(export_decl)
  );
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl(auto export_decl, auto lib_pfx, auto alien_fn_lbl) {
  return xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, alien_fn_lbl);
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp(auto export_decl, auto lib_pfx) {
  return xa_be_x64_emit_export_c_tramp_lbl(
    export_decl,
    lib_pfx,
    al_str(xa_ffi_exp_alien_fn(export_decl))
  );
}

/// Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
[[nodiscard]] AlVal xa_be_x64_emit_eb_lifecycle_wrappers(auto pfx) {
  return al_list(
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_registry_init")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_registry_init"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_bind_registry")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_bind_registry"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_disable_host_reg")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_disable_host_reg"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_set_va_cap")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_set_va_cap"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_reserve")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_reserve"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_release")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_release"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_quarantine_raw")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_quarantine_raw"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_register")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_register"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_pin")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_pin"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_unpin")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_unpin"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_revoke")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_revoke"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_force_revoke_tag")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_force_revoke_tag"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_force_revoke_thread")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_force_revoke_thread")
  );
}

/// Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers_opt(auto lib_pfx, auto eb_p) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  return xa_append_fast(
    al_if(al_truthy(eb_p), [&]() { return xa_be_x64_emit_eb_lifecycle_wrappers(pfx); }, [&]() { return nullptr; }),
    al_list(
      al_list(int64_t{0}, al_cat(pfx, "alien_abi_version")),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_init")),
      al_list(int64_t{7}, "rt_lib_init"),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_thread_detach")),
      al_list(int64_t{7}, "rt_lib_thread_detach"),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_shutdown")),
      al_list(int64_t{7}, "rt_lib_shutdown"),
      al_list(int64_t{0}, al_cat(pfx, "alien_last_error")),
      al_list(int64_t{7}, "rt_lib_last_error"),
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{7}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "pthread_getspecific"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{0}, ".Lrt_lib_enter_got"),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_prctl"),
      al_list(int64_t{177}, int64_t{2}),
      al_list(int64_t{22}, int64_t{0}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_gs_done"),
      al_list(int64_t{178}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_lib_enter_gs_done"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{9}, "rt_lib_attach_tc_slow"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_got"),
      al_list(int64_t{163}, int64_t{2}, int64_t{2}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_prctl"),
      al_list(int64_t{1}, int64_t{8}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
      al_list(int64_t{1}, int64_t{6}, int64_t{4}),
      al_list(int64_t{53}),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{22}, int64_t{8}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_prdone"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{1}, int64_t{6}, int64_t{8}),
      al_list(int64_t{53}),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_lib_enter_prdone"),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{11}, int64_t{4}, int64_t{24}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "rt_lib_run_init_on_tc"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_init_gs_prctl"),
      al_list(int64_t{177}, int64_t{2}),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{2}),
      al_list(int64_t{178}, int64_t{7}),
      al_list(int64_t{7}, ".Lrt_init_gs_done"),
      al_list(int64_t{0}, ".Lrt_init_gs_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
      al_list(int64_t{1}, int64_t{6}, int64_t{4}),
      al_list(int64_t{53}),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{8}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_init_gs_done"),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{71}, int64_t{70032}, int64_t{2}),
      al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
      al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
      al_list(int64_t{4}, int64_t{3}, int64_t{7}),
      al_list(int64_t{4}, int64_t{14}, int64_t{7}),
      al_list(int64_t{4}, int64_t{15}, int64_t{7}),
      al_list(int64_t{1}, int64_t{10}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
      al_list(int64_t{71}, int64_t{344}, int64_t{5}),
      al_list(int64_t{71}, int64_t{352}, int64_t{4}),
      al_list(int64_t{15}, int64_t{11}, ".Lrt_init_catch"),
      al_list(int64_t{71}, int64_t{360}, int64_t{11}),
      al_list(int64_t{150}, int64_t{320}, int64_t{3}),
      al_list(int64_t{9}, "rt_lib_init_globals_on_tc"),
      al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
      al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{4}, int64_t{3}, int64_t{0}),
      al_list(int64_t{7}, ".Lrt_init_restore_gs"),
      al_list(int64_t{0}, ".Lrt_init_catch"),
      al_list(int64_t{4}, int64_t{3}, int64_t{7}),
      al_list(int64_t{4}, int64_t{14}, int64_t{7}),
      al_list(int64_t{4}, int64_t{15}, int64_t{7}),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_ffi_set_last_err_val"),
      al_list(int64_t{4}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_ffi_cleanup_unwind"),
      al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
      al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{4}, int64_t{3}, int64_t{-1}),
      al_list(int64_t{0}, ".Lrt_init_restore_gs"),
      al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_init_rs_prctl"),
      al_list(int64_t{178}, int64_t{6}),
      al_list(int64_t{7}, ".Lrt_init_done"),
      al_list(int64_t{0}, ".Lrt_init_rs_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_init_done"),
      al_list(int64_t{1}, int64_t{0}, int64_t{3}),
      al_list(int64_t{11}, int64_t{4}, int64_t{24}),
      al_list(int64_t{19}, int64_t{15}),
      al_list(int64_t{19}, int64_t{14}),
      al_list(int64_t{19}, int64_t{13}),
      al_list(int64_t{19}, int64_t{12}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{19}, int64_t{3}),
      al_list(int64_t{21})
    )
  );
}

/// Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers(auto lib_pfx) {
  return xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true);
}

/// Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
[[nodiscard]] AlVal xa_be_x64_pthread_sa_link_ir() {
  return al_list(
    al_list(int64_t{3}, int64_t{3}, int64_t{70088}, int64_t{4}),
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_thr_sa_lk1"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_in"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_thr_sa_lk1"),
    al_list(int64_t{0}, ".Lrt_thr_sa_in"),
    al_list(int64_t{16}, int64_t{10}, "rt_sa_thr_head"),
    al_list(int64_t{3}, int64_t{3}, int64_t{70096}, int64_t{10}),
    al_list(int64_t{142}, int64_t{3}, int64_t{70104}, int64_t{0}),
    al_list(int64_t{28}, int64_t{10}, int64_t{10}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_h1"),
    al_list(int64_t{3}, int64_t{10}, int64_t{70104}, int64_t{3}),
    al_list(int64_t{0}, ".Lrt_thr_sa_h1"),
    al_list(int64_t{17}, "rt_sa_thr_head", int64_t{3}),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0})
  );
}

/// Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
[[nodiscard]] AlVal xa_be_x64_pthread_sa_unlink_ir() {
  return al_list(
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_thr_sa_lk2"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_out"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_thr_sa_lk2"),
    al_list(int64_t{0}, ".Lrt_thr_sa_out"),
    al_list(int64_t{2}, int64_t{10}, int64_t{3}, int64_t{70104}),
    al_list(int64_t{2}, int64_t{9}, int64_t{3}, int64_t{70096}),
    al_list(int64_t{28}, int64_t{10}, int64_t{10}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_unh"),
    al_list(int64_t{3}, int64_t{10}, int64_t{70096}, int64_t{9}),
    al_list(int64_t{7}, ".Lrt_thr_sa_unn"),
    al_list(int64_t{0}, ".Lrt_thr_sa_unh"),
    al_list(int64_t{17}, "rt_sa_thr_head", int64_t{9}),
    al_list(int64_t{0}, ".Lrt_thr_sa_unn"),
    al_list(int64_t{28}, int64_t{9}, int64_t{9}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_done"),
    al_list(int64_t{3}, int64_t{9}, int64_t{70104}, int64_t{10}),
    al_list(int64_t{0}, ".Lrt_thr_sa_done"),
    al_list(int64_t{142}, int64_t{3}, int64_t{70096}, int64_t{0}),
    al_list(int64_t{142}, int64_t{3}, int64_t{70104}, int64_t{0}),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0})
  );
}

/// Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
/// `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
[[nodiscard]] AlVal xa_be_x64_emit_pthread_start_tramp(auto sa_p) {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_thr_pthread_start"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{7}, int64_t{16}),
      al_list(int64_t{3}, int64_t{3}, int64_t{0}, int64_t{3}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{24}),
      al_list(int64_t{3}, int64_t{3}, int64_t{70032}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_thr_start_prctl"),
      al_list(int64_t{178}, int64_t{3}),
      al_list(int64_t{7}, ".Lrt_thr_start_gs"),
      al_list(int64_t{0}, ".Lrt_thr_start_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{1}, int64_t{6}, int64_t{3}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_thr_start_gs"),
      al_list(int64_t{70}, int64_t{12}, int64_t{16}),
      al_list(int64_t{70}, int64_t{13}, int64_t{24}),
      al_list(int64_t{70}, int64_t{0}, int64_t{504}),
      al_list(int64_t{10}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_thr_start_slok"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{12}, int64_t{0}, int64_t{262144}),
      al_list(int64_t{71}, int64_t{504}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_thr_start_slok")
    ),
    xa_append_fast(
      al_if(al_truthy(sa_p), [&]() { return xa_be_x64_pthread_sa_link_ir(); }, [&]() { return nullptr; }),
      xa_append_fast(
        al_list(
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}),
          al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{8}),
          al_list(int64_t{4}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{3}, int64_t{7}),
          al_list(int64_t{4}, int64_t{14}, int64_t{7}),
          al_list(int64_t{4}, int64_t{15}, int64_t{7}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{70}, int64_t{3}, int64_t{0})
        ),
        xa_append_fast(
          al_if(al_truthy(sa_p), [&]() { return xa_be_x64_pthread_sa_unlink_ir(); }, [&]() { return nullptr; }),
          al_list(
            al_list(int64_t{2}, int64_t{6}, int64_t{3}, int64_t{70032}),
            al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
            al_list(int64_t{10}, int64_t{11}, int64_t{0}),
            al_list(int64_t{5}, "e", ".Lrt_thr_end_prctl"),
            al_list(int64_t{178}, int64_t{6}),
            al_list(int64_t{7}, ".Lrt_thr_end_gs"),
            al_list(int64_t{0}, ".Lrt_thr_end_prctl"),
            al_list(int64_t{4}, int64_t{0}, int64_t{158}),
            al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
            al_list(int64_t{53}),
            al_list(int64_t{0}, ".Lrt_thr_end_gs"),
            al_list(int64_t{11}, int64_t{4}, int64_t{24}),
            al_list(int64_t{19}, int64_t{15}),
            al_list(int64_t{19}, int64_t{14}),
            al_list(int64_t{19}, int64_t{13}),
            al_list(int64_t{19}, int64_t{12}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{19}, int64_t{3}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21})
          )
        )
      )
    )
  );
}

/// Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
/// rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
[[nodiscard]] AlVal xa_be_x64_emit_pthread_start_tramp_r15(auto sa_p) {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_thr_pthread_start"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{2}, int64_t{15}, int64_t{7}, int64_t{16}),
      al_list(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{15}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{24}),
      al_list(int64_t{3}, int64_t{15}, int64_t{70032}, int64_t{0}),
      al_list(int64_t{70}, int64_t{12}, int64_t{16}),
      al_list(int64_t{70}, int64_t{13}, int64_t{24}),
      al_list(int64_t{70}, int64_t{0}, int64_t{504}),
      al_list(int64_t{10}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_thr_start_slok"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{12}, int64_t{0}, int64_t{262144}),
      al_list(int64_t{71}, int64_t{504}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_thr_start_slok")
    ),
    xa_append_fast(
      al_if(al_truthy(sa_p), [&]() { return al_cons(al_list(int64_t{1}, int64_t{3}, int64_t{15}), xa_be_x64_pthread_sa_link_ir()); }, [&]() { return nullptr; }),
      xa_append_fast(
        al_list(
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}),
          al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{8}),
          al_list(int64_t{4}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{3}, int64_t{7}),
          al_list(int64_t{4}, int64_t{14}, int64_t{7}),
          al_list(int64_t{59}, int64_t{0})
        ),
        xa_append_fast(
          al_if(al_truthy(sa_p), [&]() { return al_cons(al_list(int64_t{1}, int64_t{3}, int64_t{15}), xa_be_x64_pthread_sa_unlink_ir()); }, [&]() { return nullptr; }),
          al_list(
            al_list(int64_t{11}, int64_t{4}, int64_t{24}),
            al_list(int64_t{19}, int64_t{15}),
            al_list(int64_t{19}, int64_t{14}),
            al_list(int64_t{19}, int64_t{13}),
            al_list(int64_t{19}, int64_t{12}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{19}, int64_t{3}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21})
          )
        )
      )
    )
  );
}

/// Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
[[nodiscard]] AlVal xa_be_x64_emit_tc_r15_run_init() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_run_init_on_tc"),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{18}, int64_t{12}),
    al_list(int64_t{18}, int64_t{13}),
    al_list(int64_t{18}, int64_t{14}),
    al_list(int64_t{18}, int64_t{15}),
    al_list(int64_t{12}, int64_t{4}, int64_t{8}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{1}, int64_t{15}, int64_t{7}),
    al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
    al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{1}, int64_t{10}, int64_t{4}),
    al_list(int64_t{4}, int64_t{11}, int64_t{0}),
    al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{12}, int64_t{4}, int64_t{24}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
    al_list(int64_t{71}, int64_t{344}, int64_t{5}),
    al_list(int64_t{71}, int64_t{352}, int64_t{4}),
    al_list(int64_t{15}, int64_t{11}, ".Lrt_init_catch"),
    al_list(int64_t{71}, int64_t{360}, int64_t{11}),
    al_list(int64_t{150}, int64_t{320}, int64_t{3}),
    al_list(int64_t{9}, "rt_lib_init_globals_on_tc"),
    al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
    al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
    al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{10}),
    al_list(int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(int64_t{7}, ".Lrt_init_done"),
    al_list(int64_t{0}, ".Lrt_init_catch"),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{1}, int64_t{7}, int64_t{0}),
    al_list(int64_t{9}, "rt_ffi_set_last_err_val"),
    al_list(int64_t{4}, int64_t{7}, int64_t{0}),
    al_list(int64_t{9}, "rt_ffi_cleanup_unwind"),
    al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
    al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
    al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{10}),
    al_list(int64_t{4}, int64_t{0}, int64_t{-1}),
    al_list(int64_t{0}, ".Lrt_init_done"),
    al_list(int64_t{11}, int64_t{4}, int64_t{8}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21})
  );
}

/// Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
/// tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_posix_r15_lib_helpers() {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{7}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "pthread_getspecific"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{7}, "rt_lib_attach_tc_slow")
    ),
    xa_be_x64_emit_tc_r15_run_init()
  );
}

/// Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
/// + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
/// `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_win64_lib_helpers() {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{1}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "TlsGetValue"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{40}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{40}),
      al_list(int64_t{7}, "rt_lib_attach_tc_slow")
    ),
    xa_be_x64_emit_tc_r15_run_init()
  );
}

/// Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
/// lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
/// `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
[[nodiscard]] AlVal xa_be_x64_standalone_cb_enter_sysv_ir() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_enter"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_main_tc"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{16}, int64_t{1}, "rt_sa_main_sp_hi"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_thr"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_ok"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_ok"),
    al_list(int64_t{0}, ".Lrt_sa_enter_thr"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_thr_head"),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_sa_enter_lk"),
    al_list(int64_t{4}, int64_t{1}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{1}),
    al_list(int64_t{28}, int64_t{1}, int64_t{1}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_scan"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_sa_enter_lk"),
    al_list(int64_t{0}, ".Lrt_sa_enter_scan"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_thr_head"),
    al_list(int64_t{0}, ".Lrt_sa_enter_lp"),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_unlk_fail"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{70088}),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_nxt"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_found"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_found"),
    al_list(int64_t{0}, ".Lrt_sa_enter_nxt"),
    al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{70096}),
    al_list(int64_t{7}, ".Lrt_sa_enter_lp"),
    al_list(int64_t{0}, ".Lrt_sa_enter_found"),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_ok"),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_prctl"),
    al_list(int64_t{177}, int64_t{2}),
    al_list(int64_t{22}, int64_t{2}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_ret"),
    al_list(int64_t{178}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_ret"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_prctl"),
    al_list(int64_t{1}, int64_t{8}, int64_t{0}),
    al_list(int64_t{12}, int64_t{4}, int64_t{16}),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
    al_list(int64_t{1}, int64_t{6}, int64_t{4}),
    al_list(int64_t{53}),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
    al_list(int64_t{22}, int64_t{2}, int64_t{8}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_prdone"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{1}, int64_t{6}, int64_t{8}),
    al_list(int64_t{53}),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_prdone"),
    al_list(int64_t{1}, int64_t{0}, int64_t{8}),
    al_list(int64_t{11}, int64_t{4}, int64_t{16}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_unlk_fail"),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_fail"),
    al_list(int64_t{163}, int64_t{0}, int64_t{0}),
    al_list(int64_t{163}, int64_t{2}, int64_t{2}),
    al_list(int64_t{21})
  );
}

/// Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
[[nodiscard]] AlVal xa_be_x64_standalone_cb_enter_tcr15_ir() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_enter"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_main_tc"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{16}, int64_t{1}, "rt_sa_main_sp_hi"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_fail"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_ok"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_fail"),
    al_list(int64_t{0}, ".Lrt_sa_enter_ok"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_fail"),
    al_list(int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21})
  );
}

/// Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
[[nodiscard]] AlVal xa_be_x64_sa_anchor_ins(auto tc_r15_p) {
  if (al_truthy(tc_r15_p)) {
    return al_list(
      al_list(int64_t{17}, "rt_sa_main_tc", int64_t{15}),
      al_list(int64_t{17}, "rt_sa_main_sp_hi", int64_t{4})
    );
  } else {
    return al_list(
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{17}, "rt_sa_main_tc", int64_t{0}),
      al_list(int64_t{17}, "rt_sa_main_sp_hi", int64_t{4})
    );
  }
}

/// Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
[[nodiscard]] AlVal xa_be_x64_emit_x64_c_main(auto entry_fn_lbl, auto nursery_bytes) {
  const auto a0 = al_list(
    al_list(int64_t{0}, "main"),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{18}, int64_t{12}),
    al_list(int64_t{18}, int64_t{13}),
    al_list(int64_t{18}, int64_t{14}),
    al_list(int64_t{18}, int64_t{15}),
    al_list(int64_t{12}, int64_t{4}, int64_t{40}),
    al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
    al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{6}),
    al_list(int64_t{9}, "rt_pal_init_fsgsbase"),
    al_list(int64_t{4}, int64_t{7}, int64_t{131072}),
    al_list(int64_t{9}, "rt_pal_mmap_anon_raw"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "le", ".Lx64_cmain_fail"),
    al_list(int64_t{3}, int64_t{4}, int64_t{24}, int64_t{0}),
    al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lx64_cmain_prctl"),
    al_list(int64_t{177}, int64_t{2}),
    al_list(int64_t{3}, int64_t{4}, int64_t{16}, int64_t{2}),
    al_list(int64_t{178}, int64_t{0}),
    al_list(int64_t{7}, ".Lx64_cmain_gs_ok"),
    al_list(int64_t{0}, ".Lx64_cmain_prctl"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
    al_list(int64_t{1}, int64_t{6}, int64_t{4}),
    al_list(int64_t{11}, int64_t{6}, int64_t{16}),
    al_list(int64_t{53}),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{24}),
    al_list(int64_t{53}),
    al_list(int64_t{0}, ".Lx64_cmain_gs_ok"),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{16}),
    al_list(int64_t{71}, int64_t{70032}, int64_t{2}),
    al_list(int64_t{1}, int64_t{0}, int64_t{4}),
    al_list(int64_t{12}, int64_t{0}, int64_t{6291456}),
    al_list(int64_t{71}, int64_t{504}, int64_t{0}),
    al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{8}),
    al_list(int64_t{4}, int64_t{2}, nursery_bytes),
    al_list(int64_t{9}, "rt_init_main_tc"),
    al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
    al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{4}, int64_t{15}, int64_t{7}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{9}, "xa_init_program")
  );
  const auto a1 = [&]() -> AlVal {
    if (al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})) {
      return xa_append_fast(
        a0,
        al_list(
          al_list(int64_t{9}, "rt_freeze_const_globals"),
          al_list(int64_t{9}, entry_fn_lbl)
        )
      );
    } else {
      return xa_append_fast(a0, al_list(al_list(int64_t{163}, int64_t{0}, int64_t{0})));
    }
  }();
  const auto a2 = al_list(
    al_list(int64_t{1}, int64_t{11}, int64_t{0}),
    al_list(int64_t{31}, int64_t{11}, int64_t{7}),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "ne", ".Lx64_cmain_zret"),
    al_list(int64_t{36}, int64_t{0}, int64_t{3}),
    al_list(int64_t{7}, ".Lx64_cmain_ret"),
    al_list(int64_t{0}, ".Lx64_cmain_zret"),
    al_list(int64_t{163}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lx64_cmain_ret"),
    al_list(int64_t{1}, int64_t{3}, int64_t{0}),
    al_list(int64_t{11}, int64_t{4}, int64_t{16}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{16}),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lx64_cmain_rs_prctl"),
    al_list(int64_t{178}, int64_t{6}),
    al_list(int64_t{7}, ".Lx64_cmain_done"),
    al_list(int64_t{0}, ".Lx64_cmain_rs_prctl"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{53}),
    al_list(int64_t{0}, ".Lx64_cmain_done"),
    al_list(int64_t{1}, int64_t{0}, int64_t{3}),
    al_list(int64_t{11}, int64_t{4}, int64_t{40}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lx64_cmain_fail"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{11}, int64_t{4}, int64_t{40}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21})
  );
  return xa_append_fast(a1, a2);
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td_nhr(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td, auto nogc_fns, auto nhr_ctx) {
  const auto wide_site = xa_be_x64_wide_abi_site(fn);
  if (al_is_null(wide_site)) {
    return xa_be_x64_compile_fn_ra_sv_td_nhr(
      fn,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      ra_tgt,
      nullptr,
      td,
      nogc_fns,
      nhr_ctx
    );
  } else {
    return xa_air_err(al_cat("x64 SIMD: 256-bit vector crosses a function boundary as ", al_cat(wide_site, al_cat(" in ", al_str(xa_air_fn_name(fn))))));
  }
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td_nogc(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td, auto nogc_fns) {
  return xa_be_x64_compile_fn_td_nhr(
    fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    ra_tgt,
    td,
    nogc_fns,
    al_sym("local")
  );
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td) {
  return xa_be_x64_compile_fn_td_nogc(
    fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    ra_tgt,
    td,
    nullptr
  );
}

/// Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
[[nodiscard]] AlVal xa_be_x64_param_fty(auto p) {
  if (!al_is_pair(p)) {
    return al_str(p);
  } else if (al_is_pair(al_tail(p))) {
    return al_str(al_head(al_tail(p)));
  } else {
    return al_str(al_tail(p));
  }
}

/// Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
/// stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_sysv(auto params, auto idx, auto gi, auto fi, auto so, auto outer_off, auto c_sym, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto gc_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    const auto is_fp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const auto in_stack = (al_truthy(is_fp) ? (fi >= int64_t{8}) : (gi >= int64_t{6}));
    const auto src_off = [&]() -> AlVal {
      if (al_truthy(in_stack)) {
        return al_fx_add(int64_t{208}, so);
      } else if (al_truthy(is_fp)) {
        return al_fx_add(int64_t{48}, al_fx_mul(fi, int64_t{8}));
      } else {
        return al_fx_mul(gi, int64_t{8});
      }
    }();
    const auto ngi = al_if((al_truthy(is_fp) || al_truthy(in_stack)), [&]() { return gi; }, [&]() { return al_fx_add(gi, int64_t{1}); });
    const auto nfi = al_if(((!al_truthy(is_fp)) || al_truthy(in_stack)), [&]() { return fi; }, [&]() { return al_fx_add(fi, int64_t{1}); });
    const auto nso = al_if(al_truthy(in_stack), [&]() { return al_fx_add(so, int64_t{8}); }, [&]() { return so; });
    const auto a0 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), acc);
    if (al_equal(fty, "i64") || al_equal(fty, "int")) {
      const auto l_dn = al_cat(".Ltramp_ai64_", al_cat(c_sym, al_cat("_", al_str(idx))));
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{36}, int64_t{11}, int64_t{3}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{22}, int64_t{7}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_dn), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_ffi_i64_to_val"), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_dn), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_10);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_11
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr")) {
      const auto l_dn = al_cat(".Ltramp_au64_", al_cat(c_sym, al_cat("_", al_str(idx))));
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{35}, int64_t{11}, int64_t{60}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_dn), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_ffi_u64_to_val"), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_dn), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_10);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_11
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{56}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{38}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{11}), _x_th_7);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_8
      );
    } else if (al_equal(fty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_4
      );
    } else if (al_equal(fty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{116}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "c-str")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_cstr_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_4
      );
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      const auto len_in_stk = (ngi >= int64_t{6});
      const auto len_off = al_if(al_truthy(len_in_stk), [&]() { return al_fx_add(int64_t{208}, nso); }, [&]() { return al_fx_mul(ngi, int64_t{8}); });
      const auto ngi2 = al_if(al_truthy(len_in_stk), [&]() { return ngi; }, [&]() { return al_fx_add(ngi, int64_t{1}); });
      const auto nso2 = al_if(al_truthy(len_in_stk), [&]() { return al_fx_add(nso, int64_t{8}); }, [&]() { return nso; });
      const auto rt_fn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, len_off), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, rt_fn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi2,
        nfi,
        nso2,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: ", fty)));
    }
  }
}

/// Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
// local
[[nodiscard]] AlVal xa_be_x64_win64_slot_off(auto slot, auto is_fp) {
  if (slot < int64_t{4}) {
    return al_fx_add((al_truthy(is_fp) ? int64_t{224} : int64_t{192}), al_fx_mul(slot, int64_t{8}));
  } else {
    return al_fx_add(int64_t{368}, al_fx_mul(al_fx_sub(slot, int64_t{4}), int64_t{8}));
  }
}

/// Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_win64_at(auto params, auto idx, auto slot, auto outer_off, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto gc_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    const auto is_fp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const auto src_off = xa_be_x64_win64_slot_off(slot, is_fp);
    const auto a0 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), acc);
    if (al_equal(fty, "i64") || al_equal(fty, "int")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_i64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_u64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{56}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{38}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{11}), _x_th_7);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_8
      );
    } else if (al_equal(fty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{116}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "c-str")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_cstr_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      const auto len_off = xa_be_x64_win64_slot_off(al_fx_add(slot, int64_t{1}), nullptr);
      const auto rt_fn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, len_off), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, rt_fn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{2}),
        outer_off,
        _x_th_5
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: ", fty)));
    }
  }
}

/// Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_win64(auto params, auto idx, auto outer_off, auto acc) {
  return xa_be_x64_tramp_marshal_args_win64_at(params, idx, idx, outer_off, acc);
}

/// Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
[[nodiscard]] AlVal xa_be_x64_tramp_unmarshal_ret_off(auto ret_ty, auto outer_off, auto dst_off, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "i32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "bool")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_6);
  } else if (al_equal(ret_ty, "f64")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{96}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "f32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{117}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_4);
    return al_cons(al_list(int64_t{115}, int64_t{10}, dst_off, int64_t{0}), _x_th_5);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty)));
  }
}

/// Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
[[nodiscard]] AlVal xa_be_x64_win64_save_xmms(auto k, auto acc) {
  if (k > int64_t{15}) {
    return acc;
  } else {
    return xa_be_x64_win64_save_xmms(
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(
        int64_t{151},
        int64_t{4},
        al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(k, int64_t{6}), int64_t{16})),
        k
      ), acc)
    );
  }
}

/// Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
[[nodiscard]] AlVal xa_be_x64_win64_restore_xmms(auto k, auto acc) {
  if (k > int64_t{15}) {
    return acc;
  } else {
    return xa_be_x64_win64_restore_xmms(
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(
        int64_t{81},
        k,
        int64_t{4},
        al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(k, int64_t{6}), int64_t{16}))
      ), acc)
    );
  }
}

/// Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
[[nodiscard]] AlVal xa_be_x64_tramp_err_ret_onto(auto ret_ty, auto on_err, auto acc) {
  const auto fp_ret_p = (al_equal(ret_ty, "f64") || al_equal(ret_ty, "f32"));
  const auto r0 = al_if((al_is_null(on_err) || al_equal(on_err, int64_t{0})), [&]() { return al_cons(al_list(int64_t{163}, int64_t{0}, int64_t{0}), acc); }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{0}, on_err), acc); });
  if (al_truthy(fp_ret_p)) {
    return al_cons(al_list(int64_t{168}, int64_t{0}, int64_t{0}), r0);
  } else {
    return r0;
  }
}

/// Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
/// reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_entry_onto(auto c_sym, auto tc_offs, auto base_off, auto acc) {
  const auto l_reent_in = al_cat(".Ltramp_rin_", c_sym);
  const auto l_body = al_cat(".Ltramp_body_", c_sym);
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_clr_in = al_cat(".Ltramp_clrin_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{70040}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70072}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{70064}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "ne", l_reent_in), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{256}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{320}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{16}), int64_t{11}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{504}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{24}), int64_t{11}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{80}), int64_t{11}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{96}), int64_t{11}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_f), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{15}, int64_t{8704}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{142}, int64_t{2}, int64_t{0}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{7}, l_body), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(int64_t{0}, l_reent_in), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{256}, int64_t{1}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{1}), _x_th_31);
    return al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{0}), _x_th_32);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_save_tc(tc_offs, int64_t{0}, base_off, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{150}, int64_t{320}, int64_t{3}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_r), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_tramp_catch_barrier_onto(c_sym, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_body), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{5}, "e", l_clr_in), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{9}, "rt_ffi_clear_last_err"), _x_th_15);
  return al_cons(al_list(int64_t{0}, l_clr_in), _x_th_16);
}

/// Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_exit_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto acc) {
  const auto l_reent_ex = al_cat(".Ltramp_rex_", c_sym);
  const auto l_cln_f = al_cat(".Ltramp_clnf_", c_sym);
  const auto l_cln_r = al_cat(".Ltramp_clnr_", c_sym);
  const auto l_epi_ok = al_cat(".Ltramp_epok_", c_sym);
  const auto l_clr_ex = al_cat(".Ltramp_clrex_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{256}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{5}, "ne", l_reent_ex), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_cln_f), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_cln_f), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{7}, l_epi_ok), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{0}, l_reent_ex), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{22}, int64_t{11}, int64_t{7}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{5}, "e", l_cln_r), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_29);
    return al_cons(al_list(int64_t{0}, l_cln_r), _x_th_30);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{0}, l_epi_ok), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "e", l_clr_ex), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_clear_last_err"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_clr_ex), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_12);
  return al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_13);
}

/// Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_catch_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto acc) {
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_epi_er = al_cat(".Ltramp_eper_", c_sym);
  const auto af = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_f), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_26);
    return al_cons(al_list(int64_t{7}, l_epi_er), _x_th_27);
  }();
  const auto ar = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_r), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_9);
    return al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_10);
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, ar);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_7);
  return al_cons(al_list(int64_t{0}, l_epi_er), _x_th_8);
}

/// Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
/// preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_win64_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err) {
  const auto nparams = xa_list_len(params);
  const auto m_slots = al_if((nparams > int64_t{0}), [&]() { return nparams; }, [&]() { return int64_t{1}; });
  const auto base_off = al_fx_sub(int64_t{-16}, al_fx_mul(m_slots, int64_t{8}));
  const auto outer_off = al_fx_sub(base_off, int64_t{120});
  const auto raw_frame = al_fx_add(al_fx_mul(m_slots, int64_t{8}), int64_t{128});
  const auto frame_sz = al_if(((raw_frame & int64_t{15}) == int64_t{0}), [&]() { return raw_frame; }, [&]() { return al_fx_add(raw_frame, int64_t{8}); });
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto l_fail = al_cat(".Ltramp_fail_", c_sym);
  const auto a0 = xa_be_x64_win64_save_xmms(
    int64_t{6},
    al_list(
      al_list(int64_t{12}, int64_t{4}, int64_t{264}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{6}),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{0}, c_sym)
    )
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{5}, int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{192}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{200}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{208}, int64_t{8}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{216}, int64_t{9}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{224}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{232}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{240}, int64_t{2}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{248}, int64_t{3}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "GetLastError"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{256}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{9}, "rt_lib_enter"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{1}, int64_t{15}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{256}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{9}, "SetLastError"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{10}, int64_t{15}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{5}, "e", l_fail), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{1}, int64_t{10}, int64_t{4}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{20}, m_slots), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{12}, int64_t{4}, al_fx_add(frame_sz, int64_t{8})), _x_th_26);
    return al_cons(al_list(int64_t{3}, int64_t{5}, outer_off, int64_t{10}), _x_th_27);
  }();
  const auto a2 = xa_be_x64_tramp_nil_slots(int64_t{0}, m_slots, a1);
  const auto a4 = xa_be_x64_tramp_win64_entry_onto(c_sym, tc_offs, base_off, a2);
  const auto a5 = xa_be_x64_tramp_marshal_args_win64(params, int64_t{0}, outer_off, a4);
  const auto a6 = xa_be_x64_tramp_load_alien_args(int64_t{0}, nparams, a5);
  const auto a7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, alien_fn), _x_th_1);
    return al_cons(al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}), _x_th_2);
  }();
  const auto a8 = xa_be_x64_tramp_unmarshal_ret_off(ret_ty, outer_off, int64_t{192}, a7);
  const auto a11 = xa_be_x64_tramp_win64_exit_onto(c_sym, tc_offs, base_off, outer_off, a8);
  const auto a12 = [&]() -> AlVal {
    if (al_equal(ret_ty, "void")) {
      return a11;
    } else if (al_equal(ret_ty, "f64")) {
      return al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    } else if (al_equal(ret_ty, "f32")) {
      return al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    } else {
      return al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    }
  }();
  const auto a13 = xa_be_x64_win64_restore_xmms(
    int64_t{6},
    al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), a12)
  );
  const auto a14 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a13;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  const auto a17 = xa_be_x64_tramp_win64_catch_onto(c_sym, tc_offs, base_off, outer_off, a14);
  const auto a18 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a17);
  const auto a19 = xa_be_x64_win64_restore_xmms(
    int64_t{6},
    al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), a18)
  );
  const auto a20 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a19;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  const auto a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, al_cons(al_list(int64_t{0}, l_fail), a20));
  const auto a23 = xa_be_x64_win64_restore_xmms(int64_t{6}, a22);
  const auto a24 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a23;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  return al_reverse(a24);
}

/// Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_win64(auto c_sym, auto alien_fn, auto params, auto ret_ty) {
  return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, int64_t{0});
}

/// Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc_ptr(auto offs, auto idx, auto acc) {
  if (al_is_null(offs)) {
    return al_cons(sexp(int64_t{21}), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, al_head(offs)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
      int64_t{3},
      int64_t{7},
      al_fx_sub(int64_t{0}, al_fx_mul(idx, int64_t{8})),
      int64_t{11}
    ), _x_th_2);
    return xa_be_x64_tramp_save_tc_ptr(al_tail(offs), al_fx_add(idx, int64_t{1}), _x_th_3);
  }
}

/// Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_rest_tc_ptr(auto offs, auto idx, auto acc) {
  if (al_is_null(offs)) {
    return al_cons(sexp(int64_t{21}), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
      int64_t{2},
      int64_t{11},
      int64_t{7},
      al_fx_sub(int64_t{0}, al_fx_mul(idx, int64_t{8}))
    ), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, al_head(offs), int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_rest_tc_ptr(al_tail(offs), al_fx_add(idx, int64_t{1}), _x_th_3);
  }
}

/// Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers.
[[nodiscard]] AlVal xa_be_x64_tramp_shared_helpers(auto tc_r15_p) {
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto a1 = xa_be_x64_tramp_save_tc_ptr(
    tc_offs,
    int64_t{0},
    sexp(sexp(int64_t{0}, "__xa_x64_tramp_tc_save"))
  );
  const auto a2 = xa_be_x64_tramp_rest_tc_ptr(
    tc_offs,
    int64_t{0},
    al_cons(sexp(int64_t{0}, "__xa_x64_tramp_tc_rest"), a1)
  );
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a2;
    } else {
      return al_cons(sexp(int64_t{21}), xa_be_x64_tramp_emit_gs_restore(
        ".Ltramp_sh_gsp",
        ".Ltramp_sh_gsd",
        al_cons(sexp(int64_t{0}, "__xa_x64_tramp_gs_rest"), a2)
      ));
    }
  }();
  return al_reverse(a3);
}

/// Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc_opt(auto tc_offs, auto base_off, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_save"), al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), acc));
  } else {
    return xa_be_x64_tramp_save_tc(tc_offs, int64_t{0}, base_off, acc);
  }
}

/// Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_rest_tc_opt(auto tc_offs, auto base_off, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_rest"), al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), acc));
  } else {
    return xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, acc);
  }
}

/// Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
/// admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
/// `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_entry_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto tc_r15_p, auto out_p, auto acc) {
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_reent_in = al_cat(".Ltramp_rin_", c_sym);
  const auto l_body = al_cat(".Ltramp_body_", c_sym);
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto a_f0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{70040}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70072}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{70064}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "ne", l_reent_in), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{0}), _x_th_7);
    return al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{1}), _x_th_8);
  }();
  const auto a_f1 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_clrf_", c_sym), a_f0);
  const auto a_f2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a_f1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{320}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{16}), int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{504}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{24}), int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{80}), int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{96}), int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_f), _x_th_11);
    return al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_12);
  }();
  const auto a_f3 = al_if(al_truthy(tc_r15_p), [&]() { return al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{15}, int64_t{8704}), a_f2); }, [&]() { return al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{8704}), al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), a_f2)); });
  const auto a_r0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a_f3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{142}, int64_t{2}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{7}, l_body), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, l_reent_in), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{1}), _x_th_10);
    return al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{0}), _x_th_11);
  }();
  const auto a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, out_p, a_r0);
  const auto a_r2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a_r1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{320}, int64_t{3}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_4);
    return xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_clrr_", c_sym), _x_th_5);
  }();
  [[maybe_unused]] const auto _x_th_1 = a_r2;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_r), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_tramp_catch_barrier_onto(c_sym, _x_th_5);
  return al_cons(al_list(int64_t{0}, l_body), _x_th_6);
}

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_entry_onto(auto c_sym, auto tc_offs, auto base_off, auto tc_r15_p, auto acc) {
  return xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, nullptr, acc);
}

/// Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
/// `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
/// guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_exit_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto outer_off, [[maybe_unused]] auto nparams, [[maybe_unused]] auto tc_r15_p, auto out_p, auto acc) {
  const auto l_cln_r = al_cat(".Ltramp_clnr_", c_sym);
  const auto l_reent_ex = al_cat(".Ltramp_rex_", c_sym);
  const auto l_cln_f = al_cat(".Ltramp_clnf_", c_sym);
  const auto l_epi_ok = al_cat(".Ltramp_epok_", c_sym);
  const auto af0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{136}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{5}, "ne", l_reent_ex), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_cln_f), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_cln_f), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_cexf_", c_sym), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_13);
    return al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_14);
  }();
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{7}, l_epi_ok), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{0}, l_reent_ex), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{22}, int64_t{11}, int64_t{7}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{5}, "e", l_cln_r), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_19);
    return al_cons(al_list(int64_t{0}, l_cln_r), _x_th_20);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_cexr_", c_sym), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_8);
  return al_cons(al_list(int64_t{0}, l_epi_ok), _x_th_9);
}

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_exit_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto nparams, auto tc_r15_p, auto acc) {
  return xa_be_x64_tramp_sysv_exit_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    nparams,
    tc_r15_p,
    nullptr,
    acc
  );
}

/// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
/// guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_catch_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto tc_r15_p, auto out_p, auto acc) {
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_epi_er = al_cat(".Ltramp_eper_", c_sym);
  const auto af0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_f), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
  }();
  const auto af1 = al_if(al_truthy(tc_r15_p), [&]() { return af0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), af0); });
  const auto af = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_23);
    return al_cons(al_list(int64_t{7}, l_epi_er), _x_th_24);
  }();
  const auto ar0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_r), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
  }();
  const auto ar1 = al_if(al_truthy(tc_r15_p), [&]() { return ar0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), ar0); });
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = ar1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_6);
    return al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_7);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{1}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_8);
  return al_cons(al_list(int64_t{0}, l_epi_er), _x_th_9);
}

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_catch_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto tc_r15_p, auto acc) {
  return xa_be_x64_tramp_sysv_catch_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    tc_r15_p,
    nullptr,
    acc
  );
}

/// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_opt(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err, auto out_p) {
  const auto nparams = xa_list_len(params);
  const auto arg_cnts = xa_be_x64_count_param_tys(params, int64_t{0}, int64_t{0});
  const auto ngpr = al_head(arg_cnts);
  const auto nfpr = al_tail(arg_cnts);
  const auto m_slots = al_if((nparams > int64_t{0}), [&]() { return nparams; }, [&]() { return int64_t{1}; });
  const auto base_off = al_fx_sub(int64_t{-16}, al_fx_mul(m_slots, int64_t{8}));
  const auto outer_off = al_fx_sub(base_off, int64_t{120});
  const auto raw_frame = al_fx_add(al_fx_mul(m_slots, int64_t{8}), int64_t{128});
  const auto frame_sz = al_if(((raw_frame & int64_t{15}) == int64_t{0}), [&]() { return raw_frame; }, [&]() { return al_fx_add(raw_frame, int64_t{8}); });
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto l_fail = al_cat(".Ltramp_fail_", c_sym);
  const auto l_pr_ok = al_cat(".Ltramp_prok_", c_sym);
  const auto l_dn_ok = al_cat(".Ltramp_dnok_", c_sym);
  const auto l_pr_er = al_cat(".Ltramp_prer_", c_sym);
  const auto l_dn_er = al_cat(".Ltramp_dner_", c_sym);
  const auto l_gs_keep = al_cat(".Ltramp_gsk_", c_sym);
  const auto a0_pre = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{0}, c_sym));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{18}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{18}, int64_t{5}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{18}, int64_t{12}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{18}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{18}, int64_t{14}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{18}, int64_t{15}), _x_th_6);
    return al_cons(al_list(int64_t{12}, int64_t{4}, int64_t{152}), _x_th_7);
  }();
  const auto a0_g = xa_be_x64_tramp_save_gprs(
    int64_t{0},
    al_if((ngpr > int64_t{6}), [&]() { return int64_t{6}; }, [&]() { return ngpr; }),
    a0_pre
  );
  const auto a0_f = xa_be_x64_tramp_save_fprs(
    int64_t{0},
    al_if((nfpr > int64_t{8}), [&]() { return int64_t{8}; }, [&]() { return nfpr; }),
    a0_g
  );
  const auto a0 = al_cons(al_list(int64_t{9}, "rt_lib_enter"), a0_f);
  const auto a1a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_1);
    return al_cons(al_list(int64_t{5}, "e", l_fail), _x_th_2);
  }();
  const auto a1b = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      [[maybe_unused]] const auto _x_th_1 = a1a;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{15}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_4);
      return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_5);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a1a;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{112}, int64_t{2}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{120}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70032}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{128}, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "e", l_gs_keep), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70032}, int64_t{2}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, l_gs_keep), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_12);
      return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), _x_th_13);
    }
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1b;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{10}, int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{20}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{1}, int64_t{5}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{20}, m_slots), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{12}, int64_t{4}, frame_sz), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{5}, outer_off, int64_t{10}), _x_th_6);
  }();
  const auto a2 = xa_be_x64_tramp_nil_slots(int64_t{0}, m_slots, a1);
  const auto a4 = xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, a2);
  const auto a5 = xa_be_x64_tramp_marshal_args_sysv(
    params,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    outer_off,
    c_sym,
    a4
  );
  const auto a6 = xa_be_x64_tramp_load_alien_args(int64_t{0}, nparams, a5);
  const auto a7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, alien_fn), _x_th_1);
    return al_cons(al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}), _x_th_2);
  }();
  const auto a8 = xa_be_x64_tramp_unmarshal_ret(ret_ty, outer_off, c_sym, a7);
  const auto a11 = xa_be_x64_tramp_sysv_exit_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    nparams,
    tc_r15_p,
    out_p,
    a8
  );
  const auto a12 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a11;
    } else if (al_truthy(out_p)) {
      return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_gs_rest"), a11);
    } else {
      return xa_be_x64_tramp_emit_gs_restore(l_pr_ok, l_dn_ok, a11);
    }
  }();
  const auto a13 = [&]() -> AlVal {
    if (al_equal(ret_ty, "void")) {
      return a12;
    } else if (al_equal(ret_ty, "f64")) {
      return al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    } else if (al_equal(ret_ty, "f32")) {
      return al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    } else {
      return al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    }
  }();
  const auto a14 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a13;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_8);
    return al_cons(al_list(int64_t{21}), _x_th_9);
  }();
  const auto a17 = xa_be_x64_tramp_sysv_catch_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    tc_r15_p,
    out_p,
    a14
  );
  const auto a18 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a17;
    } else if (al_truthy(out_p)) {
      return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_gs_rest"), a17);
    } else {
      return xa_be_x64_tramp_emit_gs_restore(l_pr_er, l_dn_er, a17);
    }
  }();
  const auto a19 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a18);
  const auto a20 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a19;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_8);
    return al_cons(al_list(int64_t{21}), _x_th_9);
  }();
  const auto a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, al_cons(al_list(int64_t{0}, l_fail), a20));
  const auto a23 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a22;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_7);
    return al_cons(al_list(int64_t{21}), _x_th_8);
  }();
  return al_reverse(a23);
}

/// Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err) {
  return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    tc_r15_p,
    on_err,
    nullptr
  );
}

/// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p) {
  return xa_be_x64_emit_export_c_tramp_sysv_v2_err(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    tc_r15_p,
    int64_t{0}
  );
}

/// Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
[[nodiscard]] AlVal xa_be_x64_count_param_tys(auto params, auto ng, auto nf) {
  if (al_is_null(params)) {
    return al_cons(ng, nf);
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64") || al_equal(fty, "f32")) {
      return xa_be_x64_count_param_tys(al_tail(params), ng, al_fx_add(nf, int64_t{1}));
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      return xa_be_x64_count_param_tys(al_tail(params), al_fx_add(ng, int64_t{2}), nf);
    } else {
      return xa_be_x64_count_param_tys(al_tail(params), al_fx_add(ng, int64_t{1}), nf);
    }
  }
}

/// Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_td_opt(auto export_decl, [[maybe_unused]] auto lib_pfx, auto flbl, auto td, auto out_p) {
  const auto c_sym = xa_ffi_exp_c_sym(export_decl);
  const auto alien_fn = al_if(al_is_str(flbl), [&]() { return flbl; }, [&]() { return al_str(xa_ffi_exp_alien_fn(export_decl)); });
  const auto params = xa_ffi_exp_params(export_decl);
  const auto ret_ty = al_str(xa_ffi_exp_ret(export_decl));
  const auto on_err = xa_ffi_exp_on_error(export_decl);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  if (al_truthy(win64_p)) {
    return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err);
  } else if (al_truthy(tc_r15_p)) {
    return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
      c_sym,
      alien_fn,
      params,
      ret_ty,
      true,
      on_err,
      out_p
    );
  } else {
    return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
      c_sym,
      alien_fn,
      params,
      ret_ty,
      nullptr,
      on_err,
      out_p
    );
  }
}

/// Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_td(auto export_decl, auto lib_pfx, auto flbl, auto td) {
  return xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl, lib_pfx, flbl, td, nullptr);
}

/// Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
/// trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
/// nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
[[nodiscard]] AlVal xa_be_x64_tramp_catch_barrier_onto(auto c_sym, auto acc) {
  const auto l_cb_zero = al_cat(".Ltramp_cbz_", c_sym);
  const auto l_cb_chk = al_cat(".Ltramp_cbc_", c_sym);
  const auto l_cb_push = al_cat(".Ltramp_cbp_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{208}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{1}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", l_cb_zero), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{63392}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "ne", l_cb_chk), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{66624}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{7}, l_cb_push), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{0}, l_cb_chk), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{69632}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{5}, "ae", "rt_err_catch_depth"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{7}, l_cb_push), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{0}, l_cb_zero), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{8704}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{0}, l_cb_push), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_26);
  return al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_27);
}

/// Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
/// inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
/// count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
/// Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
[[nodiscard]] AlVal xa_be_x64_tramp_clear_err_onto(auto l_skip, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", l_skip), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{15}, int64_t{11}, "rt_lib_err_active"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{-1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{72}, int64_t{11}, int64_t{0}, int64_t{10}), _x_th_7);
  return al_cons(al_list(int64_t{0}, l_skip), _x_th_8);
}

/// Helper: true if any instruction in `ir` has opcode `op`.
// local
[[nodiscard]] AlVal xa_be_x64_st_has_op_p(auto ir, auto op) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_head(al_head(ir)) == op) {
    return true;
  } else {
    return xa_be_x64_st_has_op_p(al_tail(ir), op);
  }
}

/// Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores.
[[nodiscard]] AlVal xa_be_x64_peep_sext_selftest() {
  const auto p1 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{14}, int64_t{6}, int64_t{1}, int64_t{-4}),
      al_list(int64_t{148}, int64_t{11}, int64_t{0}, int64_t{6}, int64_t{1}, int64_t{0}),
      al_list(int64_t{135}, int64_t{0}, int64_t{11}, int64_t{0}),
      al_list(int64_t{136}, int64_t{7}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto p2 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{143}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{16}, int64_t{2}, int64_t{2}),
      al_list(int64_t{144}, int64_t{7}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto p3 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{43}, int64_t{7}, int64_t{6}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto n1 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{136}, int64_t{7}, int64_t{0}, int64_t{2}),
      al_list(int64_t{23}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto n2 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{136}, int64_t{2}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto n3 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto n4 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{143}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{16}, int64_t{2}, int64_t{2}),
      al_list(int64_t{136}, int64_t{7}, int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  const auto n5 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{135}, int64_t{2}, int64_t{0}, int64_t{0}),
      al_list(int64_t{145}, int64_t{32}, int64_t{2}, int64_t{2}),
      al_list(int64_t{43}, int64_t{7}, int64_t{2}, int64_t{2}),
      al_list(int64_t{21})
    )
  );
  if ((!(al_truthy(xa_be_x64_st_has_op_p(p1, int64_t{145})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(p2, int64_t{145})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(p3, int64_t{145})))) &&
    al_truthy(xa_be_x64_st_has_op_p(n1, int64_t{145})) &&
    al_truthy(xa_be_x64_st_has_op_p(n2, int64_t{145})) &&
    al_truthy(xa_be_x64_st_has_op_p(n3, int64_t{145})) &&
    al_truthy(xa_be_x64_st_has_op_p(n4, int64_t{145})) &&
    al_truthy(xa_be_x64_st_has_op_p(n5, int64_t{145}))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: dead movs{b,w,l}q peephole regression"));
  }
}

/// Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination.
[[nodiscard]] AlVal xa_be_x64_peep_ctz_selftest() {
  const auto p1 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lz"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto p2 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{10}, int64_t{2}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lz"),
      al_list(int64_t{4}, int64_t{11}, int64_t{127}),
      al_list(int64_t{139}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{33}, int64_t{0}, int64_t{63}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{64}),
      al_list(int64_t{21})
    )
  );
  const auto p3 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{1}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lhit"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lhit"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{1}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21})
    )
  );
  const auto n1 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "ne", ".Lz"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto n2 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{6}, int64_t{6}),
      al_list(int64_t{5}, "e", ".Lmid"),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lz"),
      al_list(int64_t{0}, ".Lmid"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto n3 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{6}, int64_t{6}),
      al_list(int64_t{5}, "e", ".Lz"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto n4 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lz"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{2}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{23}, int64_t{0}, int64_t{11}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lz"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto n5 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{28}, int64_t{1}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lhit"),
      al_list(int64_t{7}, ".Lhit"),
      al_list(int64_t{0}, ".Lhit"),
      al_list(int64_t{4}, int64_t{11}, int64_t{64}),
      al_list(int64_t{78}, int64_t{0}, int64_t{1}),
      al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
      al_list(int64_t{21})
    )
  );
  if ((!(al_truthy(xa_be_x64_st_has_op_p(p1, int64_t{76})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(p2, int64_t{76})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(p3, int64_t{76})))) &&
    al_truthy(xa_be_x64_st_has_op_p(n1, int64_t{76})) &&
    al_truthy(xa_be_x64_st_has_op_p(n2, int64_t{76})) &&
    al_truthy(xa_be_x64_st_has_op_p(n3, int64_t{76})) &&
    al_truthy(xa_be_x64_st_has_op_p(n4, int64_t{76})) &&
    al_truthy(xa_be_x64_st_has_op_p(n5, int64_t{76}))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: non-zero bsf/bsr cmove peephole regression"));
  }
}

/// AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
/// combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
/// sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
/// Neon 98cef53d MEDIUM-1) that must keep their shifts.
[[nodiscard]] AlVal xa_be_x64_rot_selftest_src() {
  return "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))";
}

/// Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order.
// local
[[nodiscard]] AlVal xa_be_x64_st_ror64_cnts(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == int64_t{183})) {
    return xa_be_x64_st_ror64_cnts(al_tail(ir), al_cons(al_nth(int64_t{2}, al_head(ir)), acc));
  } else {
    return xa_be_x64_st_ror64_cnts(al_tail(ir), acc);
  }
}

/// The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
/// keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
/// x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
[[nodiscard]] AlVal xa_be_x64_rotate_selftest() {
  const auto pr = xa_air_parse_str(xa_be_x64_rot_selftest_src());
  const auto full = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), nullptr); }, [&]() { return xa_air_err("rot parse"); });
  const auto fast = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), true); }, [&]() { return xa_air_err("rot parse"); });
  const auto fi = al_if(al_truthy(xa_air_err_p(full)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(full)); });
  const auto ai = al_if(al_truthy(xa_air_err_p(fast)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(fast)); });
  const auto r9 = al_list(int64_t{183}, int64_t{9}, int64_t{33});
  if ((!al_truthy(xa_air_err_p(full))) &&
    (!al_truthy(xa_air_err_p(fast))) &&
    al_equal(xa_be_x64_st_ror64_cnts(al_nth(int64_t{0}, fi), nullptr), al_list(int64_t{33})) &&
    al_equal(xa_be_x64_st_ror64_cnts(al_nth(int64_t{1}, fi), nullptr), al_list(int64_t{1})) &&
    al_equal(xa_be_x64_st_ror64_cnts(al_nth(int64_t{2}, fi), nullptr), al_list(int64_t{57})) &&
    al_equal(xa_be_x64_st_ror64_cnts(al_nth(int64_t{0}, ai), nullptr), al_list(int64_t{33})) &&
    al_equal(xa_be_x64_st_ror64_cnts(al_nth(int64_t{2}, ai), nullptr), al_list(int64_t{57})) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{0}, fi), int64_t{34})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{0}, fi), int64_t{35})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{1}, fi), int64_t{34})))) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{1}, fi), int64_t{35})))) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{3}, fi), nullptr)) &&
    al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{3}, fi), int64_t{35})) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{4}, fi), nullptr)) &&
    al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{4}, fi), int64_t{35})) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{5}, fi), nullptr)) &&
    al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{5}, fi), int64_t{35})) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{6}, fi), nullptr)) &&
    al_truthy(xa_be_x64_st_has_op_p(al_nth(int64_t{6}, fi), int64_t{36})) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{7}, fi), nullptr)) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{8}, fi), nullptr)) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{9}, fi), nullptr)) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{8}, ai), nullptr)) &&
    al_is_null(xa_be_x64_st_ror64_cnts(al_nth(int64_t{9}, ai), nullptr)) &&
    (xa_inst_size(r9, int64_t{0}) == int64_t{4}) &&
    (xa_inst_size_opts(r9, int64_t{0}, true) == int64_t{4}) &&
    al_equal(xa_enc_inst_raw_opts(r9, int64_t{0}, AlMap{}, nullptr, true, true), xa_enc_ror64_raw(int64_t{9}, int64_t{33}, nullptr)) &&
    al_equal(xa_enc_inst_raw_opts(r9, int64_t{0}, AlMap{}, nullptr, nullptr, true), xa_enc_inst_raw(r9, int64_t{0}, AlMap{}, nullptr))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: 64-bit rotate idiom (ror r64) regression"));
  }
}

/// Helper: build a stub AIR-L instruction with op and optional symbolic callee arg.
// local
[[nodiscard]] AlVal xa_be_x64_st_nhr_ins(auto op, auto callee) {
  return xa_air_mk_inst(
    nullptr,
    op,
    al_if(al_is_null(callee), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_sym("imm-sym"), callee)); }),
    nullptr,
    nullptr,
    nullptr
  );
}

/// Helper: build a minimal one-block AIR-L function from an explicit instruction list.
// local
[[nodiscard]] AlVal xa_be_x64_st_nhr_fn(auto name, auto insts) {
  return xa_air_mk_fn(
    name,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(
      xa_air_mk_blk(
        nullptr,
        nullptr,
        nullptr,
        insts,
        xa_air_mk_term(al_sym("ret"), nullptr, nullptr, nullptr),
        nullptr
      )
    ),
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers.
[[nodiscard]] AlVal xa_be_x64_nhr_harden_selftest() {
  const auto fn_pure = xa_be_x64_st_nhr_fn("nhr_pure", nullptr);
  const auto fn_okcall = xa_be_x64_st_nhr_fn(
    "nhr_okcall",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call"), "nhr_pure"))
  );
  const auto fn_sbuf = xa_be_x64_st_nhr_fn(
    "nhr_sbuf",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_w1d_strbuf_writable"))
  );
  const auto fn_eq = xa_be_x64_st_nhr_fn(
    "nhr_eq",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_b_equal"))
  );
  const auto fn_map = xa_be_x64_st_nhr_fn(
    "nhr_map",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_b_map_get"))
  );
  const auto fn_ar = xa_be_x64_st_nhr_fn(
    "nhr_ar",
    al_list(xa_be_x64_st_nhr_ins(al_sym("l.arena.enter"), nullptr))
  );
  const auto fn_badcall = xa_be_x64_st_nhr_fn(
    "nhr_badcall",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call"), "nhr_eq"))
  );
  const auto fn_dot = xa_be_x64_st_nhr_fn(
    "nhr_dot",
    al_list(
      xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_b_f64_vec_dot_u"),
      xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_b_f64_vec_sum_u")
    )
  );
  const auto fn_axpy = xa_be_x64_st_nhr_fn(
    "nhr_axpy",
    al_list(xa_be_x64_st_nhr_ins(al_sym("call.rt"), "rt_fbip_f64_vec_axpy_u"))
  );
  const auto m = xa_be_x64_compute_nhr_fns(al_list(fn_pure, fn_okcall, fn_sbuf, fn_eq, fn_map, fn_ar, fn_badcall, fn_dot, fn_axpy));
  if (al_truthy(m) &&
    al_has(m, "nhr_pure") &&
    al_has(m, "nhr_okcall") &&
    (!(al_has(m, "nhr_sbuf"))) &&
    (!(al_has(m, "nhr_eq"))) &&
    (!(al_has(m, "nhr_map"))) &&
    (!(al_has(m, "nhr_ar"))) &&
    (!(al_has(m, "nhr_badcall"))) &&
    al_has(m, "nhr_dot") &&
    (!(al_has(m, "nhr_axpy")))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: no-heap-regs hardening regression"));
  }
}

/// Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences.
[[nodiscard]] AlVal xa_be_x64_mmio_selftest_src() {
  return "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))";
}

/// Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks.
// local
[[nodiscard]] AlVal xa_be_x64_st_nonfp_mem_cnt(auto ir, auto store_p, auto n) {
  if (al_is_null(ir)) {
    return n;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto hit = (al_truthy(store_p) ? (((op == int64_t{3}) || (op == int64_t{142})) && (!(al_nth(int64_t{1}, ins) == int64_t{5}))) : ((op == int64_t{2}) && (!(al_nth(int64_t{2}, ins) == int64_t{5}))));
    return xa_be_x64_st_nonfp_mem_cnt(
      al_tail(ir),
      store_p,
      al_if(al_truthy(hit), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Collect opcode-186 fence kinds in order from an x86-64 IR list.
// local
[[nodiscard]] AlVal xa_be_x64_st_fence_kinds(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == int64_t{186})) {
    return xa_be_x64_st_fence_kinds(al_tail(ir), al_cons(al_nth(int64_t{1}, al_head(ir)), acc));
  } else {
    return xa_be_x64_st_fence_kinds(al_tail(ir), acc);
  }
}

/// Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences.
[[nodiscard]] AlVal xa_be_x64_mmio_selftest() {
  const auto pr = xa_air_parse_str(xa_be_x64_mmio_selftest_src());
  const auto full = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), nullptr); }, [&]() { return xa_air_err("mmio parse"); });
  const auto fast = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), true); }, [&]() { return xa_air_err("mmio parse"); });
  const auto fi = al_if(al_truthy(xa_air_err_p(full)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(full)); });
  const auto ai = al_if(al_truthy(xa_air_err_p(fast)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(fast)); });
  const auto rw32 = al_if(al_is_null(fi), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, fi); });
  const auto rw64 = al_if(al_is_null(fi), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, fi); });
  const auto rw64_p = al_if(al_is_null(rw64), [&]() { return nullptr; }, [&]() { return xa_peephole_o2(rw64); });
  const auto leg = al_if(al_is_null(fi), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, fi); });
  if ((!al_truthy(xa_air_err_p(full))) &&
    (!al_truthy(xa_air_err_p(fast))) &&
    al_truthy(xa_be_x64_st_has_op_p(rw32, int64_t{136})) &&
    al_truthy(xa_be_x64_st_has_op_p(rw32, int64_t{135})) &&
    (!(al_truthy(xa_be_x64_st_has_op_p(rw32, int64_t{73})))) &&
    al_equal(xa_be_x64_st_fence_kinds(rw32, nullptr), al_list(int64_t{1}, int64_t{0})) &&
    al_equal(xa_be_x64_st_fence_kinds(al_nth(int64_t{0}, ai), nullptr), al_list(int64_t{1}, int64_t{0})) &&
    al_equal(xa_be_x64_st_fence_kinds(rw64, nullptr), al_list(int64_t{2})) &&
    (xa_be_x64_st_nonfp_mem_cnt(rw64, true, int64_t{0}) == int64_t{2}) &&
    (xa_be_x64_st_nonfp_mem_cnt(rw64, nullptr, int64_t{0}) == int64_t{2}) &&
    (xa_be_x64_st_nonfp_mem_cnt(rw64_p, nullptr, int64_t{0}) == int64_t{2}) &&
    al_truthy(xa_be_x64_st_has_op_p(leg, int64_t{73})) &&
    al_is_null(xa_be_x64_st_fence_kinds(leg, nullptr)) &&
    (xa_op_id("fence") == int64_t{186}) &&
    (xa_inst_size(sexp(int64_t{186}, int64_t{0}), int64_t{0}) == int64_t{3}) &&
    (xa_inst_size_opts(sexp(int64_t{186}, int64_t{2}), int64_t{0}, true) == int64_t{3}) &&
    al_equal(xa_enc_inst_raw(sexp(int64_t{186}, int64_t{0}), int64_t{0}, AlMap{}, nullptr), al_list(xa_pk3(int64_t{15}, int64_t{174}, int64_t{232}))) &&
    al_equal(xa_enc_inst_raw(sexp(int64_t{186}, int64_t{1}), int64_t{0}, AlMap{}, nullptr), al_list(xa_pk3(int64_t{15}, int64_t{174}, int64_t{248}))) &&
    al_equal(xa_enc_inst_raw(sexp(int64_t{186}, int64_t{2}), int64_t{0}, AlMap{}, nullptr), al_list(xa_pk3(int64_t{15}, int64_t{174}, int64_t{240}))) &&
    al_equal(xa_gas_inst(sexp(int64_t{186}, int64_t{0})), "  lfence\n") &&
    al_equal(xa_gas_inst(sexp(int64_t{186}, int64_t{1})), "  sfence\n") &&
    al_equal(xa_gas_inst(sexp(int64_t{186}, int64_t{2})), "  mfence\n") &&
    al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{186}, int64_t{0}), int64_t{0}, nullptr)) &&
    al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{186}, int64_t{1}), int64_t{0}, nullptr)) &&
    al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{186}, int64_t{2}), int64_t{0}, nullptr)) &&
    (!(al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{186}, int64_t{3}), int64_t{0}, nullptr)))) &&
    al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{184}, int64_t{0}, int64_t{1}), int64_t{0}, nullptr)) &&
    al_is_null(xa_be_x64_chk_one_inst(sexp(int64_t{185}, int64_t{8}, int64_t{1}), int64_t{0}, nullptr)) &&
    (xa_inst_size(sexp(int64_t{184}, int64_t{0}, int64_t{1}), int64_t{0}) == int64_t{4}) &&
    (xa_inst_size(sexp(int64_t{185}, int64_t{8}, int64_t{1}), int64_t{0}) == int64_t{5})) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: MMIO volatile load/store and op 186 fence regression"));
  }
}

/// Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
/// and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
[[nodiscard]] AlVal xa_be_x64_crf_demote_selftest() {
  const auto kept = al_list(al_cons(int64_t{-16}, int64_t{3}));
  const auto p_loop = sexp(
    sexp(int64_t{0}, "f1"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{3}, int64_t{7}),
    sexp(int64_t{0}, int64_t{1}),
    sexp(int64_t{23}, int64_t{0}, int64_t{3}),
    sexp(int64_t{12}, int64_t{6}, int64_t{1}),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{5}, "g", int64_t{1}),
    sexp(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{8}),
    sexp(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto p_call = sexp(
    sexp(int64_t{0}, "f2"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{148}, int64_t{3}, int64_t{7}, int64_t{6}, int64_t{0}, int64_t{0}),
    sexp(int64_t{3}, int64_t{3}, int64_t{8}, int64_t{0}),
    sexp(int64_t{9}, "xfn_cal"),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_call = sexp(
    sexp(int64_t{0}, "f3"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{3}, int64_t{7}),
    sexp(int64_t{9}, "xfn_cal"),
    sexp(int64_t{23}, int64_t{0}, int64_t{3}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_ent = sexp(
    sexp(int64_t{0}, "f4"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{23}, int64_t{0}, int64_t{3}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_ovl = sexp(
    sexp(int64_t{0}, "f5"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{3}, int64_t{7}),
    sexp(int64_t{1}, int64_t{11}, int64_t{6}),
    sexp(int64_t{23}, int64_t{0}, int64_t{3}),
    sexp(int64_t{23}, int64_t{0}, int64_t{11}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_dwcs = sexp(
    sexp(int64_t{0}, "f6"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{6}),
    sexp(int64_t{4}, int64_t{3}, int64_t{9}),
    sexp(int64_t{1}, int64_t{0}, int64_t{11}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_dw11 = sexp(
    sexp(int64_t{0}, "f7"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{3}, int64_t{7}),
    sexp(int64_t{4}, int64_t{11}, int64_t{9}),
    sexp(int64_t{1}, int64_t{0}, int64_t{3}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_both = sexp(
    sexp(int64_t{0}, "f8"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{7}),
    sexp(int64_t{1}, int64_t{3}, int64_t{11}),
    sexp(int64_t{1}, int64_t{0}, int64_t{3}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto n_ripr = sexp(
    sexp(int64_t{0}, "f9"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{8}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    sexp(int64_t{1}, int64_t{3}, int64_t{7}),
    sexp(int64_t{17}, "xg", int64_t{3}),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto r1 = xa_be_x64_crf_demote_loop(p_loop, kept, AlMap{}, nullptr);
  const auto r2 = xa_be_x64_crf_demote_loop(p_call, kept, AlMap{}, nullptr);
  if (al_is_null(al_tail(r1)) &&
    al_equal(al_nth(int64_t{6}, al_head(r1)), sexp(int64_t{1}, int64_t{11}, int64_t{7})) &&
    al_equal(al_nth(int64_t{8}, al_head(r1)), sexp(int64_t{23}, int64_t{0}, int64_t{11})) &&
    al_is_null(al_tail(r2)) &&
    al_equal(al_nth(int64_t{6}, al_head(r2)), sexp(int64_t{148}, int64_t{11}, int64_t{7}, int64_t{6}, int64_t{0}, int64_t{0})) &&
    al_equal(al_nth(int64_t{7}, al_head(r2)), sexp(int64_t{3}, int64_t{11}, int64_t{8}, int64_t{0})) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_call, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_ent, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_ovl, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_dwcs, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_dw11, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_both, kept, AlMap{}, nullptr)), kept) &&
    al_equal(al_tail(xa_be_x64_crf_demote_loop(n_ripr, kept, AlMap{}, nullptr)), kept)) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: CRF cs->r11 demotion regression"));
  }
}

/// Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
/// `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
/// `-56` (never read), then guard-traps to rt_err_i64_val.
// local
[[nodiscard]] AlVal xa_be_x64_st_dss_nhr_ir(auto hdr) {
  return al_list(
    al_list(int64_t{0}, "f_nhr"),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, hdr),
    al_list(int64_t{12}, int64_t{4}, int64_t{56}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{12}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{13}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3}),
    al_list(int64_t{13}, int64_t{6}, int64_t{7}),
    al_list(int64_t{5}, "ne", int64_t{1}),
    al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{5}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, int64_t{1}),
    al_list(int64_t{1}, int64_t{7}, int64_t{6}),
    al_list(int64_t{9}, "rt_err_i64_val"),
    al_list(int64_t{75})
  );
}

/// Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56.
// local
[[nodiscard]] AlVal xa_be_x64_st_dss_nhr_kept(auto hdr) {
  const auto ir = xa_be_x64_st_dss_nhr_ir(hdr);
  const auto out = xa_be_x64_dss_filter(
    ir,
    int64_t{-8},
    int64_t{-1000000000},
    xa_be_x64_dss_scan(ir, AlMap{}),
    nullptr
  );
  return al_list(
    xa_be_x64_ir_has_exact_op_p(
      out,
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{12})
    ),
    xa_be_x64_ir_has_exact_op_p(
      out,
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{13})
    ),
    xa_be_x64_ir_has_exact_op_p(
      out,
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3})
    )
  );
}

/// Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
/// makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
/// them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
/// another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
[[nodiscard]] AlVal xa_be_x64_dss_nhr_selftest() {
  const auto emg_ir = al_list(
    al_list(int64_t{0}, "f_emg"),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{2}),
    al_list(int64_t{12}, int64_t{4}, int64_t{48}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
    al_list(int64_t{1}, int64_t{1}, int64_t{7}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
    al_list(int64_t{1}, int64_t{1}, int64_t{6}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{1}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
    al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-24}),
    al_list(int64_t{4}, int64_t{7}, int64_t{1}),
    al_list(int64_t{9}, "rt_b_string_append"),
    al_list(int64_t{0}, int64_t{9}),
    al_list(int64_t{96}, int64_t{5}, int64_t{-48}, int64_t{0}),
    al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-48}),
    al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
    al_list(int64_t{1}, int64_t{4}, int64_t{5}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{21})
  );
  const auto emg_out = xa_be_x64_liveness_opt_r3(
    emg_ir,
    nullptr,
    nullptr,
    nullptr,
    int64_t{-1000000000},
    nullptr
  );
  const auto dss_gc_lea = xa_be_x64_dss_scan_ex(
    al_list(
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
      al_list(int64_t{21})
    ),
    int64_t{-24},
    int64_t{-1000000000},
    AlMap{}
  );
  const auto dss_raw_lea = xa_be_x64_dss_scan_ex(
    al_list(
      al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
      al_list(int64_t{21})
    ),
    int64_t{-24},
    int64_t{-1000000000},
    AlMap{}
  );
  const auto dss_fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    true,
    nullptr,
    int64_t{4},
    int64_t{0},
    int64_t{5},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-80},
    int64_t{-96},
    int64_t{-112},
    int64_t{-128},
    int64_t{144},
    int64_t{144},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
    nullptr,
    int64_t{0},
    true,
  };
  const auto dss_catch_str = xa_be_x64_dead_slot_stores(
    al_list(
      al_list(int64_t{0}, "f_dss_catch_s"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3}),
      al_list(int64_t{15}, int64_t{0}, ".Lh"),
      al_list(int64_t{9}, "xfn_risky"),
      al_list(int64_t{7}, ".Lok"),
      al_list(int64_t{0}, ".Lok"),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lh"),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{21})
    ),
    dss_fr,
    int64_t{-1000000000},
    nullptr
  );
  const auto dss_catch_int = xa_be_x64_dead_slot_stores(
    al_list(
      al_list(int64_t{0}, "f_dss_catch_i"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3}),
      al_list(int64_t{15}, int64_t{0}, int64_t{7}),
      al_list(int64_t{9}, "xfn_risky"),
      al_list(int64_t{7}, int64_t{8}),
      al_list(int64_t{0}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{21})
    ),
    dss_fr,
    int64_t{-1000000000},
    nullptr
  );
  const auto dss_cfg_dead = xa_be_x64_dead_slot_stores(
    al_list(
      al_list(int64_t{0}, "f_dss_cfg_dead"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3}),
      al_list(int64_t{7}, ".Lb1"),
      al_list(int64_t{0}, ".Lb1"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{21})
    ),
    dss_fr,
    int64_t{-1000000000},
    nullptr
  );
  const auto dss_ufr = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    sexp("rbx", "r14", "r15"),
    sexp(
      al_cons("rbx", int64_t{-16}),
      al_cons("r14", int64_t{-24}),
      al_cons("r15", int64_t{-32})
    ),
    AlMap{},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{-96},
    int64_t{96},
    int64_t{104},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{8},
    AlMap{},
    nullptr,
    int64_t{0},
    true,
  };
  const auto dss_trap = xa_be_x64_dead_slot_stores(
    al_list(
      al_list(int64_t{0}, "f_dss_trap"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{96}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{14}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{15}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{70}, int64_t{3}, int64_t{528}),
      al_list(int64_t{9}, "rt_err_type"),
      al_list(int64_t{75})
    ),
    dss_ufr,
    int64_t{-1000000000},
    nullptr
  );
  if (al_equal(xa_be_x64_st_dss_nhr_kept(int64_t{1515870806}), al_list(true, true, nullptr)) &&
    al_equal(xa_be_x64_st_dss_nhr_kept(int64_t{1515870800}), al_list(true, nullptr, nullptr)) &&
    al_equal(xa_be_x64_st_dss_nhr_kept(int64_t{1515870726}), al_list(nullptr, true, nullptr)) &&
    al_equal(xa_be_x64_st_dss_nhr_kept(int64_t{0}), al_list(nullptr, nullptr, nullptr)) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      emg_out,
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1})
    )))) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      emg_out,
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48})
    )))) &&
    (!(al_eq(dss_gc_lea, al_sym("bail")))) &&
    al_eq(dss_raw_lea, al_sym("bail")) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_catch_str,
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3})
    )) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_catch_int,
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3})
    )) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_cfg_dead,
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{3})
    )))) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_cfg_dead,
      al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{1})
    )) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_trap,
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3})
    )) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_trap,
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{14})
    )) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_trap,
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{15})
    )) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      dss_trap,
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1})
    ))))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: dead-slot-store / emergency-scratch liveness regression failed"));
  }
}

/// Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
/// r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
// local
[[nodiscard]] AlVal xa_be_x64_st_vsib_golden() {
  return al_list(
    al_cons(sexp(
      int64_t{210},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ), "660f100408"),
    al_cons(sexp(
      int64_t{210},
      int64_t{15},
      int64_t{5},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ), "66440f107c0d00"),
    al_cons(sexp(
      int64_t{210},
      int64_t{0},
      int64_t{13},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1}
    ), "f3410f6f440500"),
    al_cons(sexp(
      int64_t{210},
      int64_t{8},
      int64_t{13},
      int64_t{12},
      int64_t{-129},
      int64_t{3},
      int64_t{1}
    ), "f3470f6f84e57fffffff"),
    al_cons(sexp(
      int64_t{211},
      int64_t{4},
      int64_t{0},
      int64_t{7},
      int64_t{127},
      int64_t{3},
      int64_t{0}
    ), "660f117cc47f"),
    al_cons(sexp(
      int64_t{211},
      int64_t{12},
      int64_t{13},
      int64_t{15},
      int64_t{128},
      int64_t{0},
      int64_t{3}
    ), "c4017e7fbc2c80000000"),
    al_cons(sexp(
      int64_t{210},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2}
    ), "c4e17d100408")
  );
}

/// True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length.
// local
[[nodiscard]] AlVal xa_be_x64_st_vsib_golden_ok(auto gs) {
  if (al_is_null(gs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto chs = xa_enc_inst_raw(al_head(al_head(gs)), int64_t{0}, AlMap{}, nullptr);
    return (al_equal(xa_chunks_to_hex_safe(al_reverse(chs)), al_tail(al_head(gs))) &&
      (xa_inst_size(al_head(al_head(gs)), int64_t{0}) == xa_enc_chunks_len(chs, int64_t{0})) &&
      al_is_null(xa_be_x64_chk_one_inst(al_head(al_head(gs)), int64_t{0}, nullptr)));
  }())) {
    return xa_be_x64_st_vsib_golden_ok(al_tail(gs));
  } else {
    return nullptr;
  }
}

/// Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
/// r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
/// 128, -128, -129, 4096} x kinds 0..3 x load / store.
// local
[[nodiscard]] AlVal xa_be_x64_st_vsib_matrix(auto n, auto bad) {
  if (n >= int64_t{16128}) {
    return bad;
  } else {
    const auto q1 = al_fx_div(n, int64_t{6});
    const auto q2 = al_fx_div(q1, int64_t{6});
    const auto q3 = al_fx_div(q2, int64_t{4});
    const auto q4 = al_fx_div(q3, int64_t{2});
    const auto q5 = al_fx_div(q4, int64_t{7});
    const auto b = al_nth(al_mod(n, int64_t{6}), sexp(int64_t{0}, int64_t{5}, int64_t{4}, int64_t{8}, int64_t{12}, int64_t{13}));
    const auto i = al_nth(al_mod(q1, int64_t{6}), sexp(int64_t{0}, int64_t{1}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{13}));
    const auto x = al_nth(al_mod(q2, int64_t{4}), sexp(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}));
    const auto sc = al_fx_mul(int64_t{3}, al_mod(q3, int64_t{2}));
    const auto d = al_nth(al_mod(q4, int64_t{7}), sexp(
      int64_t{0},
      int64_t{8},
      int64_t{127},
      int64_t{128},
      int64_t{-128},
      int64_t{-129},
      int64_t{4096}
    ));
    const auto k = al_mod(q5, int64_t{4});
    const auto ins = al_if((al_fx_div(q5, int64_t{4}) == int64_t{0}), [&]() { return al_list(int64_t{210}, x, b, i, d, sc, k); }, [&]() { return al_list(int64_t{211}, b, i, x, d, sc, k); });
    return xa_be_x64_st_vsib_matrix(
      al_fx_add(n, int64_t{1}),
      al_if((xa_inst_size(ins, int64_t{0}) == xa_enc_chunks_len(xa_enc_inst_raw(ins, int64_t{0}, AlMap{}, nullptr), int64_t{0})), [&]() { return bad; }, [&]() { return al_fx_add(bad, int64_t{1}); })
    );
  }
}

/// Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
/// disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
// local
[[nodiscard]] AlVal xa_be_x64_st_vsib_addr(auto ob, auto oo, auto ext) {
  const auto fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-16},
    int64_t{-24},
    int64_t{-32},
    int64_t{-40},
    int64_t{48},
    int64_t{48},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto vm = al_put(al_put(al_put(al_put(AlMap{}, "s", int64_t{3}), "sp", int64_t{2}), "i", int64_t{1}), "b", int64_t{0});
  const auto lm = al_put(al_put(al_put(al_put(AlMap{}, int64_t{3}, al_list(al_sym("gc-slot"), int64_t{2})), int64_t{2}, "rsp"), int64_t{1}, "r12"), int64_t{0}, "r13");
  const auto ad = xa_be_x64_v_mem_addr(ob, oo, ext, lm, vm, fr, al_list(nullptr, nullptr, xa_cmod_new()));
  if (al_is_null(ad)) {
    return nullptr;
  } else {
    return al_list(
      al_nth(int64_t{0}, ad),
      al_nth(int64_t{1}, ad),
      al_nth(int64_t{2}, ad),
      al_nth(int64_t{3}, ad),
      al_nth(int64_t{0}, al_nth(int64_t{4}, ad))
    );
  }
}

/// AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
/// non-vector use and r is returned, so both stay.
// local
[[nodiscard]] AlVal xa_be_x64_st_vsib_fold_src() {
  return "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))";
}

/// Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
/// checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
[[nodiscard]] AlVal xa_be_x64_vsib_selftest() {
  const auto pr = xa_air_parse_str(xa_be_x64_st_vsib_fold_src());
  const auto fn0 = al_if(al_truthy(al_head(pr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(pr))); }, [&]() { return nullptr; });
  const auto fn1 = al_if(al_is_null(fn0), [&]() { return nullptr; }, [&]() { return xa_be_x64_vsib_fold_fn(fn0); });
  const auto ins1 = al_if(al_is_null(fn1), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(al_at_c<0>(xa_air_fn_blocks(fn1))); });
  const auto vt1 = al_if(al_is_null(fn1), [&]() { return nullptr; }, [&]() { return xa_air_fn_valtbl(fn1); });
  if (al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_vsib_golden())) &&
    (xa_be_x64_st_vsib_matrix(int64_t{0}, int64_t{0}) == int64_t{0}) &&
    (!(al_is_null(xa_be_x64_chk_one_inst(
      sexp(
        int64_t{210},
        int64_t{0},
        int64_t{8},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      int64_t{0},
      nullptr
    )))) &&
    (!(al_is_null(xa_be_x64_chk_one_inst(
      sexp(
        int64_t{211},
        int64_t{8},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1}
      ),
      int64_t{0},
      nullptr
    )))) &&
    (!(al_is_null(xa_be_x64_chk_one_inst(
      sexp(
        int64_t{210},
        int64_t{0},
        int64_t{8},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4}
      ),
      int64_t{0},
      nullptr
    )))) &&
    (!(al_is_null(xa_be_x64_chk_one_inst(
      sexp(
        int64_t{211},
        int64_t{8},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{0}
      ),
      int64_t{0},
      nullptr
    )))) &&
    al_equal(xa_be_x64_st_vsib_addr(sexp(al_sym("var"), "b"), sexp(al_sym("var"), "i"), nullptr), sexp(int64_t{13}, int64_t{12}, int64_t{0}, int64_t{0}, nullptr)) &&
    al_equal(xa_be_x64_st_vsib_addr(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("var"), "i"),
      sexp(sexp(al_sym("imm-i"), int64_t{-129}))
    ), sexp(int64_t{13}, int64_t{12}, int64_t{-129}, int64_t{0}, nullptr)) &&
    al_equal(xa_be_x64_st_vsib_addr(sexp(al_sym("var"), "b"), sexp(al_sym("var"), "sp"), nullptr), sexp(int64_t{4}, int64_t{13}, int64_t{0}, int64_t{0}, nullptr)) &&
    al_equal(xa_be_x64_st_vsib_addr(
      sexp(al_sym("var"), "s"),
      sexp(al_sym("var"), "i"),
      sexp(sexp(al_sym("imm-i"), int64_t{8}))
    ), sexp(
      int64_t{11},
      int64_t{12},
      int64_t{8},
      int64_t{0},
      sexp(sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-32}))
    )) &&
    al_equal(xa_be_x64_st_vsib_addr(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("imm-i"), int64_t{4096}),
      nullptr
    ), sexp(int64_t{13}, int64_t{-1}, int64_t{4096}, int64_t{0}, nullptr)) &&
    al_is_null(xa_be_x64_st_vsib_addr(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("imm-i"), int64_t{4294967296LL}),
      nullptr
    )) &&
    al_is_null(xa_be_x64_st_vsib_addr(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("var"), "i"),
      sexp(sexp(al_sym("imm-i"), int64_t{2147483648LL}))
    )) &&
    al_is_null(xa_be_x64_st_vsib_addr(sexp(al_sym("var"), "s"), sexp(al_sym("var"), "s"), nullptr)) &&
    (!al_is_null(ins1)) &&
    (al_len(ins1) == int64_t{6}) &&
    al_equal(al_tail(xa_air_inst_args(al_at_c<2>(ins1))), sexp(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("var"), "x"),
      sexp(al_sym("imm-i"), int64_t{24})
    )) &&
    al_equal(al_tail(xa_air_inst_args(al_at_c<3>(ins1))), sexp(
      sexp(al_sym("var"), "b"),
      sexp(al_sym("var"), "x"),
      sexp(al_sym("var"), "v"),
      sexp(al_sym("imm-i"), int64_t{-8})
    )) &&
    al_equal(al_tail(xa_air_inst_args(al_at_c<4>(ins1))), sexp(sexp(al_sym("var"), "b"), sexp(al_sym("var"), "q"))) &&
    al_is_null(xa_air_v_val_entry("o", vt1)) &&
    al_equal(al_nth(int64_t{4}, xa_air_v_val_entry("z", vt1)), int64_t{5})) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression"));
  }
}

/// AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
/// of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_src() {
  return "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))";
}

/// True when some IR list of `irs` contains opcode `op`.
// local
[[nodiscard]] AlVal xa_be_x64_st_irs_op_p(auto irs, int64_t op) {
  if (al_is_null(irs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_ir_has_op_p(al_head(irs), op))) {
    return true;
  } else {
    return xa_be_x64_st_irs_op_p(al_tail(irs), op);
  }
}

/// True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`).
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_flag_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    (al_head(al_head(ir)) == int64_t{16}) &&
    al_equal(al_nth(int64_t{2}, al_head(ir)), "rt_has_avx2_fma")) {
    return true;
  } else {
    return xa_be_x64_st_avx2_flag_p(al_tail(ir));
  }
}

/// Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
/// low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_golden() {
  return al_list(
    al_cons(sexp(int64_t{212}, int64_t{0}, int64_t{1}, int64_t{2}), "c4e1755cc2"),
    al_cons(sexp(int64_t{212}, int64_t{8}, int64_t{9}, int64_t{10}), "c441355cc2"),
    al_cons(sexp(int64_t{213}, int64_t{15}, int64_t{0}, int64_t{15}), "c4417d5eff"),
    al_cons(sexp(int64_t{213}, int64_t{3}, int64_t{12}, int64_t{4}), "c4e11d5edc"),
    al_cons(sexp(int64_t{214}, int64_t{0}, int64_t{1}), "c4e17d51c1"),
    al_cons(sexp(int64_t{214}, int64_t{12}, int64_t{9}), "c4417d51e1"),
    al_cons(sexp(int64_t{214}, int64_t{2}, int64_t{15}), "c4c17d51d7")
  );
}

/// The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_loop_mod() {
  const auto pr = xa_air_parse_str(al_cat("(air-module lv_st (attrs privileged)\n", al_cat(xa_air_opt_lv_st_ms_src(), ")\n")));
  if (al_truthy(al_head(pr))) {
    return xa_air_opt_loop_mod(al_tail(pr));
  } else {
    return nullptr;
  }
}

/// Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
/// spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
/// outside the signed 32-bit range.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_forms() {
  return al_list(
    al_cons(sexp(int64_t{0}, int64_t{-1}, true, al_sym("imm-i"), int64_t{8}, int64_t{0}), al_sym("imm")),
    al_cons(sexp(int64_t{-1}, int64_t{-1}, true, al_sym("imm-i"), int64_t{8}, int64_t{0}), al_sym("imm-r11")),
    al_cons(sexp(int64_t{-1}, int64_t{-1}, nullptr, al_sym("imm-i"), int64_t{8}, int64_t{0}), nullptr),
    al_cons(sexp(int64_t{0}, int64_t{1}, true, al_sym("var"), nullptr, int64_t{0}), al_sym("sib")),
    al_cons(sexp(int64_t{0}, int64_t{4}, true, al_sym("var"), nullptr, int64_t{0}), al_sym("sib-swap")),
    al_cons(sexp(int64_t{4}, int64_t{4}, true, al_sym("var"), nullptr, int64_t{0}), nullptr),
    al_cons(sexp(int64_t{-1}, int64_t{1}, true, al_sym("var"), nullptr, int64_t{0}), al_sym("b11")),
    al_cons(sexp(int64_t{-1}, int64_t{4}, true, al_sym("var"), nullptr, int64_t{0}), al_sym("b11-swap")),
    al_cons(sexp(int64_t{-1}, int64_t{1}, nullptr, al_sym("var"), nullptr, int64_t{0}), nullptr),
    al_cons(sexp(int64_t{0}, int64_t{-1}, true, al_sym("var"), nullptr, int64_t{0}), al_sym("o11")),
    al_cons(sexp(int64_t{-1}, int64_t{-1}, true, al_sym("var"), nullptr, int64_t{0}), nullptr),
    al_cons(sexp(int64_t{0}, int64_t{1}, true, al_sym("var"), nullptr, int64_t{2147483648LL}), nullptr),
    al_cons(sexp(int64_t{0}, int64_t{-1}, true, al_sym("imm-i"), int64_t{2147483648LL}, int64_t{0}), nullptr),
    al_cons(sexp(int64_t{0}, int64_t{1}, true, al_sym("imm-f"), nullptr, int64_t{0}), nullptr)
  );
}

/// True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_forms_ok(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_head(al_head(cs));
    return al_eq(xa_be_x64_v_mem_form(
      al_nth(int64_t{0}, a),
      al_nth(int64_t{1}, a),
      al_nth(int64_t{2}, a),
      al_nth(int64_t{3}, a),
      al_nth(int64_t{4}, a),
      al_nth(int64_t{5}, a)
    ), al_tail(al_head(cs)));
  }())) {
    return xa_be_x64_st_avx2_forms_ok(al_tail(cs));
  } else {
    return nullptr;
  }
}

/// AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
/// and store, a 128-bit load and a 256-bit `i64` broadcast.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_alloc_src() {
  return "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))";
}

/// Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_vmap(auto ns, int64_t i, auto m) {
  if (al_is_null(ns)) {
    return m;
  } else {
    return xa_be_x64_st_avx2_vmap(al_tail(ns), al_fx_add(i, int64_t{1}), al_put(m, al_head(ns), i));
  }
}

/// Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
/// entries left unallocated.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_locs(auto locs, int64_t i, auto m) {
  if (al_is_null(locs)) {
    return m;
  } else if (al_is_null(al_head(locs))) {
    return xa_be_x64_st_avx2_locs(al_tail(locs), al_fx_add(i, int64_t{1}), m);
  } else {
    return xa_be_x64_st_avx2_locs(
      al_tail(locs),
      al_fx_add(i, int64_t{1}),
      al_put(m, i, al_head(locs))
    );
  }
}

/// Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
/// of booleans.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_bad(auto insts, auto valtbl, auto vmap, auto locs) {
  return xa_be_x64_st_avx2_bad_go(
    insts,
    valtbl,
    vmap,
    xa_be_x64_st_avx2_locs(locs, int64_t{0}, AlMap{}),
    int64_t{8},
    nullptr
  );
}

/// Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_bad_go(auto insts, auto valtbl, auto vmap, auto lm, int64_t k, auto acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    return xa_be_x64_st_avx2_bad_go(
      insts,
      valtbl,
      vmap,
      lm,
      al_fx_sub(k, int64_t{1}),
      al_cons(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, k), valtbl, vmap, lm), acc)
    );
  }
}

/// Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
/// registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
/// whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
/// not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
/// 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
/// failure list.
// local
[[nodiscard]] AlVal xa_be_x64_st_avx2_unlowered() {
  const auto pr = xa_air_parse_str(xa_be_x64_st_avx2_alloc_src());
  const auto fn = al_if(al_truthy(al_head(pr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(pr))); }, [&]() { return nullptr; });
  const auto insts = al_if(al_is_null(fn), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(al_at_c<0>(xa_air_fn_blocks(fn))); });
  const auto vt = al_if(al_is_null(fn), [&]() { return nullptr; }, [&]() { return xa_air_fn_valtbl(fn); });
  const auto vm = xa_be_x64_st_avx2_vmap(
    al_list("p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"),
    int64_t{0},
    AlMap{}
  );
  const auto rs = al_list(
    "rdi",
    "rsi",
    "rdx",
    "xmm0",
    "xmm1",
    "xmm2",
    "xmm3",
    "xmm4",
    "xmm5",
    "xmm6",
    "xmm7",
    "xmm8"
  );
  const auto sl0 = al_list(al_sym("raw-slot"), int64_t{0});
  const auto sl1 = al_list(al_sym("raw-slot"), int64_t{1});
  const auto sl2 = al_list(al_sym("raw-slot"), int64_t{2}, al_sym("simd"));
  if (al_is_null(insts)) {
    return al_list(al_sym("avx2-alloc-parse"));
  } else {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_if(al_truthy(xa_be_x64_st_avx2_forms_ok(xa_be_x64_st_avx2_forms())), [&]() { return nullptr; }, [&]() { return al_list(al_sym("avx2-mem-forms")); }), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_if(al_equal(xa_be_x64_st_avx2_bad(insts, vt, vm, rs), al_list(nullptr, nullptr, nullptr, nullptr, nullptr, true, nullptr, nullptr, true)), [&]() { return nullptr; }, [&]() { return al_list(al_sym("avx2-alloc-regs")); }), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons([&]() -> AlVal {
      if (al_equal(xa_be_x64_st_avx2_bad(
        insts,
        vt,
        vm,
        al_list(
          sl0,
          "rsi",
          sl1,
          "xmm0",
          "xmm1",
          "xmm2",
          "xmm3",
          "xmm4",
          "xmm5",
          "xmm6",
          "xmm7",
          "xmm8"
        )
      ), al_list(true, nullptr, nullptr, nullptr, nullptr, true, nullptr, true, true))) {
        return nullptr;
      } else {
        return al_list(al_sym("avx2-alloc-both-spilled"));
      }
    }(), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons([&]() -> AlVal {
      if (al_equal(xa_be_x64_st_avx2_bad(
        insts,
        vt,
        vm,
        al_list(
          sl0,
          "rsi",
          "rdx",
          "xmm0",
          "xmm1",
          "xmm2",
          "xmm3",
          "xmm4",
          "xmm5",
          "xmm6",
          "xmm7",
          "xmm8"
        )
      ), al_list(nullptr, nullptr, nullptr, nullptr, nullptr, true, nullptr, nullptr, true))) {
        return nullptr;
      } else {
        return al_list(al_sym("avx2-alloc-base-spilled"));
      }
    }(), _x_th_4);
    return al_cons([&]() -> AlVal {
      if (al_equal(xa_be_x64_st_avx2_bad(
        insts,
        vt,
        vm,
        al_list(
          "rdi",
          "rsi",
          "rdx",
          "xmm0",
          sl2,
          "xmm2",
          nullptr,
          "xmm4",
          "xmm5",
          "xmm6",
          "xmm7",
          "xmm8"
        )
      ), al_list(true, nullptr, true, true, nullptr, true, nullptr, nullptr, true))) {
        return nullptr;
      } else {
        return al_list(al_sym("avx2-alloc-vector-spilled"));
      }
    }(), _x_th_5);
  }
}

/// AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
/// 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
/// synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
/// arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
/// its 128-bit arm. Returns the failure list (nil when all pass).
[[nodiscard]] AlVal xa_be_x64_avx2_dual_selftest() {
  const auto pr = xa_air_parse_str(xa_be_x64_st_avx2_src());
  const auto res = [&]() -> AlVal {
    if (al_truthy(al_head(pr))) {
      return xa_be_x64_compile_mod_full_opts(
        al_tail(pr),
        AlMap{},
        xa_cmod_new(),
        nullptr,
        true,
        true,
        true
      );
    } else {
      return xa_air_err("parse");
    }
  }();
  const auto ir = al_if(al_truthy(xa_air_err_p(res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{0}, al_tail(res))); });
  const auto lm = xa_be_x64_st_avx2_loop_mod();
  const auto full = al_if(al_is_null(lm), [&]() { return xa_air_err("loop"); }, [&]() { return xa_be_x64_compile_mod_full_opts(lm, AlMap{}, xa_cmod_new(), nullptr, true, true, true); });
  const auto fast = al_if(al_is_null(lm), [&]() { return xa_air_err("loop"); }, [&]() { return xa_be_x64_compile_mod_full_opts(lm, AlMap{}, xa_cmod_new(), true, true, true, true); });
  const auto firs = al_if(al_truthy(xa_air_err_p(full)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(full)); });
  const auto sirs = al_if(al_truthy(xa_air_err_p(fast)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(fast)); });
  [[maybe_unused]] const auto _x_th_1 = xa_be_x64_st_avx2_unlowered();
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_if(al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_avx2_golden())), [&]() { return nullptr; }, [&]() { return al_list(al_sym("avx2-golden")); }), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_if(al_truthy(xa_air_err_p(res)), [&]() { return al_list(al_sym("avx2-ops"), al_tail(res)); }, [&]() { return nullptr; }), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons([&]() -> AlVal {
    if (al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{212})) &&
      al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{213})) &&
      al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{214})) &&
      al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{165})) &&
      al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{109})) &&
      al_truthy(xa_be_x64_ir_has_op_p(ir, int64_t{105})) &&
      al_truthy(xa_be_x64_st_avx2_flag_p(ir))) {
      return nullptr;
    } else {
      return al_list(al_sym("avx2-lowering"), ir);
    }
  }(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_if(al_truthy(xa_air_err_p(full)), [&]() { return al_list(al_sym("avx2-loop-full"), al_tail(full)); }, [&]() { return nullptr; }), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_if(al_truthy(xa_air_err_p(fast)), [&]() { return al_list(al_sym("avx2-loop-fast"), al_tail(fast)); }, [&]() { return nullptr; }), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons([&]() -> AlVal {
    if (al_truthy(xa_be_x64_st_irs_op_p(firs, int64_t{105})) &&
      al_truthy(xa_be_x64_st_irs_op_p(firs, int64_t{108})) &&
      al_truthy(xa_be_x64_st_irs_op_p(firs, int64_t{109}))) {
      return nullptr;
    } else {
      return al_list(al_sym("avx2-loop-ymm"));
    }
  }(), _x_th_6);
  return al_cons([&]() -> AlVal {
    if (al_is_null(sirs) ||
      al_truthy(xa_be_x64_st_irs_op_p(sirs, int64_t{105})) ||
      al_truthy(xa_be_x64_st_irs_op_p(sirs, int64_t{108})) ||
      al_truthy(xa_be_x64_st_irs_op_p(sirs, int64_t{109})) ||
      al_truthy(xa_be_x64_st_irs_op_p(sirs, int64_t{212}))) {
      return al_list(al_sym("avx2-loop-fast-strip"));
    } else {
      return nullptr;
    }
  }(), _x_th_7);
}

/// Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
/// TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
/// `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
[[nodiscard]] AlVal xa_be_x64_raw_mv_peep_selftest() {
  const auto lv_ir = al_list(
    al_list(int64_t{0}, "xfn_rmv_lv"),
    al_list(int64_t{4}, int64_t{0}, int64_t{8}),
    al_list(int64_t{4}, int64_t{2}, int64_t{16}),
    al_list(int64_t{4}, int64_t{1}, int64_t{24}),
    al_list(int64_t{4}, int64_t{8}, int64_t{32}),
    al_list(int64_t{21})
  );
  const auto lv_mv = xa_be_x64_liveness_opt_r3(lv_ir, nullptr, nullptr, nullptr, nullptr, true);
  const auto lv_sv = xa_be_x64_liveness_opt_r3(lv_ir, nullptr, nullptr, nullptr, nullptr, nullptr);
  const auto fr_cs = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    nullptr,
    al_list(al_cons("rbx", int64_t{-16})),
    AlMap{},
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto rcs_ir = al_list(
    al_list(int64_t{0}, "xfn_rmv_rcs"),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{12}, int64_t{4}, int64_t{8}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
    al_list(int64_t{4}, int64_t{8}, int64_t{7}),
    al_list(int64_t{4}, int64_t{10}, int64_t{1}),
    al_list(int64_t{4}, int64_t{9}, int64_t{2}),
    al_list(int64_t{4}, int64_t{0}, int64_t{3}),
    al_list(int64_t{4}, int64_t{1}, int64_t{4}),
    al_list(int64_t{4}, int64_t{2}, int64_t{5}),
    al_list(int64_t{1}, int64_t{3}, int64_t{7}),
    al_list(int64_t{23}, int64_t{0}, int64_t{6}),
    al_list(int64_t{23}, int64_t{0}, int64_t{7}),
    al_list(int64_t{23}, int64_t{0}, int64_t{9}),
    al_list(int64_t{23}, int64_t{0}, int64_t{10}),
    al_list(int64_t{23}, int64_t{1}, int64_t{2}),
    al_list(int64_t{23}, int64_t{0}, int64_t{1}),
    al_list(int64_t{23}, int64_t{0}, int64_t{2}),
    al_list(int64_t{1}, int64_t{2}, int64_t{3}),
    al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{5}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{21})
  );
  const auto rcs_mv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, nullptr, nullptr, nullptr, true);
  const auto rcs_sv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, nullptr, nullptr, nullptr, nullptr);
  const auto pp_k63 = xa_be_x64_post_peep_raw(
    al_list(
      sexp(int64_t{0}, "xfn_pp_k63"),
      sexp(int64_t{4}, int64_t{0}, al_big_int("9223372036854775808")),
      sexp(int64_t{28}, int64_t{0}, int64_t{0}),
      sexp(int64_t{5}, "s", int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{222}),
      sexp(int64_t{21}),
      sexp(int64_t{0}, int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{111}),
      sexp(int64_t{21})
    )
  );
  const auto pp_k64 = xa_be_x64_post_peep_raw(
    al_list(
      sexp(int64_t{0}, "xfn_pp_k64"),
      sexp(int64_t{4}, int64_t{0}, al_big_int("18446744073709551616")),
      sexp(int64_t{28}, int64_t{0}, int64_t{0}),
      sexp(int64_t{5}, "e", int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{222}),
      sexp(int64_t{21}),
      sexp(int64_t{0}, int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{111}),
      sexp(int64_t{21})
    )
  );
  const auto pp_pos = xa_be_x64_post_peep_raw(
    al_list(
      sexp(int64_t{0}, "xfn_pp_pos"),
      sexp(int64_t{4}, int64_t{0}, int64_t{42}),
      sexp(int64_t{28}, int64_t{0}, int64_t{0}),
      sexp(int64_t{5}, "s", int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{222}),
      sexp(int64_t{21}),
      sexp(int64_t{0}, int64_t{1}),
      sexp(int64_t{4}, int64_t{0}, int64_t{111}),
      sexp(int64_t{21})
    )
  );
  const auto ok = al_and(
    xa_be_x64_ir_has_exact_op_p(lv_mv, al_list(int64_t{4}, int64_t{2}, int64_t{16})),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_exact_op_p(lv_mv, al_list(int64_t{4}, int64_t{1}, int64_t{24})),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(lv_mv, al_list(int64_t{4}, int64_t{8}, int64_t{32})),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(lv_sv, al_list(int64_t{4}, int64_t{8}, int64_t{32}))))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_exact_op_p(
                      rcs_mv,
                      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_be_x64_ir_has_exact_op_p(rcs_mv, al_list(int64_t{1}, int64_t{8}, int64_t{7}))))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
                              rcs_sv,
                              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3})
                            )))),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_exact_op_p(rcs_sv, al_list(int64_t{1}, int64_t{8}, int64_t{7})),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_exact_op_p(pp_k63, sexp(int64_t{5}, "s", int64_t{1})),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_exact_op_p(pp_k64, sexp(int64_t{5}, "e", int64_t{1})),
                                        [&]() -> AlVal {
                                          return ((!(al_truthy(xa_be_x64_ir_has_exact_op_p(pp_pos, sexp(int64_t{5}, "s", int64_t{1}))))) &&
                                            al_eq(xa_be_x64_peep_static_jcc(
                                              "e",
                                              sexp(al_sym("test-rr"), int64_t{0}, int64_t{0}),
                                              al_list(al_cons(int64_t{0}, al_big_int("18446744073709551616")))
                                            ), al_sym("taken")) &&
                                            (xa_be_x64_rt_fixed_arity_1("rt_b_sys_random_bytes") == int64_t{1}));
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
  if (al_truthy(ok)) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 raw-mv peephole/RCS selftest failed"));
  }
}

/// Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
/// post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
[[nodiscard]] AlVal xa_be_x64_noop_tmpsave_selftest() {
  const auto fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    true,
    nullptr,
    int64_t{4},
    int64_t{0},
    int64_t{5},
    int64_t{0},
    nullptr,
    nullptr,
    al_put(al_put(AlMap{}, int64_t{1}, int64_t{-48}), int64_t{0}, int64_t{-56}),
    int64_t{-80},
    int64_t{-96},
    int64_t{-112},
    int64_t{-128},
    int64_t{144},
    int64_t{144},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
    nullptr,
    int64_t{0},
    true,
  };
  const auto ir_pos = al_list(
    al_list(int64_t{0}, "xfn_nts_pos"),
    al_list(int64_t{14}, int64_t{2}, int64_t{5}, int64_t{-40}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_pos = xa_be_x64_drop_noop_tmpsave(ir_pos, fr, int64_t{-1000000000}, nullptr);
  const auto ir_wr = al_list(
    al_list(int64_t{0}, "xfn_nts_wr"),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{4}, int64_t{1}, int64_t{7}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_wr = xa_be_x64_drop_noop_tmpsave(ir_wr, fr, int64_t{-1000000000}, nullptr);
  const auto ir_rd = al_list(
    al_list(int64_t{0}, "xfn_nts_rd"),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{2}, int64_t{6}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_rd = xa_be_x64_drop_noop_tmpsave(ir_rd, fr, int64_t{-1000000000}, nullptr);
  const auto ir_ue = al_list(
    al_list(int64_t{0}, "xfn_nts_ue"),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{0}, int64_t{1}),
    al_list(int64_t{2}, int64_t{6}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_ue = xa_be_x64_drop_noop_tmpsave(ir_ue, fr, int64_t{-1000000000}, nullptr);
  const auto ir_esc = al_list(
    al_list(int64_t{0}, "xfn_nts_esc"),
    al_list(int64_t{14}, int64_t{2}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_esc = xa_be_x64_drop_noop_tmpsave(ir_esc, fr, int64_t{-1000000000}, nullptr);
  const auto ir_def = al_list(
    al_list(int64_t{0}, "xfn_nts_def"),
    al_list(int64_t{4}, int64_t{1}, int64_t{9}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1}),
    al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11}),
    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
    al_list(int64_t{21})
  );
  const auto out_def = xa_be_x64_drop_noop_tmpsave(ir_def, fr, int64_t{-1000000000}, nullptr);
  const auto ok = al_and(
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      out_pos,
      al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
    )))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
          out_pos,
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
        )))),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(
              out_pos,
              al_list(int64_t{148}, int64_t{0}, int64_t{2}, int64_t{11}, int64_t{0}, int64_t{11})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_exact_op_p(
                  out_wr,
                  al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_exact_op_p(
                      out_wr,
                      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_exact_op_p(
                          out_rd,
                          al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_ir_has_exact_op_p(
                              out_rd,
                              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_exact_op_p(
                                  out_ue,
                                  al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_exact_op_p(
                                      out_ue,
                                      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_exact_op_p(
                                          out_esc,
                                          al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_exact_op_p(
                                              out_esc,
                                              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_exact_op_p(
                                                  out_def,
                                                  al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{1})
                                                ),
                                                [&]() -> AlVal {
                                                  return xa_be_x64_ir_has_exact_op_p(
                                                    out_def,
                                                    al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96})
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
  if (al_truthy(ok) &&
    al_truthy(xa_be_x64_lv_setcc_ztest_selftest()) &&
    al_truthy(xa_be_x64_nosb2_imm_selftest())) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 noop-tmpsave selftest failed"));
  }
}

/// Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
/// `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
[[nodiscard]] AlVal xa_be_x64_lv_setcc_ztest_selftest() {
  const auto ir_setp = al_list(
    sexp(int64_t{0}, "xfn_setp_cmove"),
    sexp(int64_t{140}, "p", int64_t{8}),
    sexp(int64_t{141}, int64_t{8}),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
    sexp(int64_t{21})
  );
  const auto out_setp = xa_be_x64_liveness_opt(ir_setp);
  const auto ir_zfl = al_list(
    sexp(int64_t{0}, "xfn_ztest_fl"),
    sexp(int64_t{4}, int64_t{8}, int64_t{0}),
    sexp(int64_t{11}, int64_t{0}, int64_t{1}),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{5}, "e", int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{99}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{10}),
    sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
    sexp(int64_t{21})
  );
  const auto out_zfl = xa_be_x64_liveness_opt(ir_zfl);
  const auto ir_zok = al_list(
    sexp(int64_t{0}, "xfn_ztest_ok"),
    sexp(int64_t{4}, int64_t{8}, int64_t{0}),
    sexp(int64_t{11}, int64_t{0}, int64_t{1}),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{5}, "e", int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{99}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{7}),
    sexp(int64_t{21})
  );
  const auto out_zok = xa_be_x64_liveness_opt(ir_zok);
  if (al_truthy(xa_be_x64_ir_has_exact_op_p(out_setp, sexp(int64_t{140}, "p", int64_t{8}))) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(out_setp, sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}))) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(out_zfl, sexp(int64_t{28}, int64_t{8}, int64_t{8}))) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(out_zfl, sexp(int64_t{5}, "e", int64_t{10}))) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(out_zok, sexp(int64_t{28}, int64_t{8}, int64_t{8}))))) &&
    al_truthy(xa_be_x64_ir_has_exact_op_p(out_zok, sexp(int64_t{7}, int64_t{10})))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 lv setcc-parity / ztest live-flags selftest failed"));
  }
}

/// Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch.
[[nodiscard]] AlVal xa_be_x64_avx_exit_live_selftest() {
  const auto rev = sexp(
    sexp(int64_t{21}),
    sexp(int64_t{5}, "g", int64_t{9}),
    sexp(int64_t{12}, int64_t{7}, int64_t{1}),
    sexp(int64_t{4}, int64_t{6}, int64_t{0}),
    sexp(int64_t{23}, int64_t{0}, int64_t{6}),
    sexp(int64_t{5}, "l", int64_t{9}),
    sexp(int64_t{10}, int64_t{3}, int64_t{8000}),
    sexp(int64_t{11}, int64_t{3}, int64_t{8})
  );
  const auto l2b = al_put(AlMap{}, int64_t{9}, int64_t{0});
  const auto lim = al_i64_vec_make(int64_t{1}, int64_t{1});
  const auto el = xa_be_x64_avx_exit_live(
    rev,
    int64_t{5},
    int64_t{1},
    sexp(int64_t{5}, "l", int64_t{9}),
    l2b,
    lim,
    int64_t{1}
  );
  const auto mis = xa_be_x64_avx_exit_live(
    rev,
    int64_t{1},
    int64_t{1},
    sexp(int64_t{5}, "l", int64_t{9}),
    l2b,
    lim,
    int64_t{1}
  );
  const auto neg = xa_be_x64_avx_exit_live(
    rev,
    int64_t{-1},
    int64_t{1},
    sexp(int64_t{5}, "l", int64_t{9}),
    l2b,
    lim,
    int64_t{1}
  );
  if ((!((el & int64_t{64}) == int64_t{0})) &&
    (!((el & int64_t{128}) == int64_t{0})) &&
    (mis == int64_t{-1}) &&
    (neg == int64_t{-1})) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 avx-exit-live selftest failed"));
  }
}

/// Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
/// (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
[[nodiscard]] AlVal xa_be_x64_nosb2_imm_selftest() {
  const auto src = al_cat("(air-module m_nosb2_st\n", "  (func f ((a val) (b val)) -> (val)\n", "    (block entry ((a val) (b val))\n", "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n", "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n", "      (= (r val) (l.select c a b))\n", "      (ret r))))");
  const auto pr = xa_air_parse_str(src);
  const auto m1 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return xa_air_opt_no_sb2_mod(al_tail(pr)); });
  const auto v1 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod_opts(m1, nullptr); });
  const auto v2 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return xa_air_verify_str(xa_air_print_mod(m1)); });
  const auto ins0 = al_if(al_is_null(m1), [&]() { return nullptr; }, [&]() { return al_at_c<0>(xa_air_blk_insts(al_at_c<0>(xa_air_fn_blocks(al_head(xa_air_mod_funcs(m1)))))); });
  const auto ok_sb = al_and(
    (!al_is_null(ins0)),
    [&]() -> AlVal {
      return al_and(
        al_head(v1),
        [&]() -> AlVal {
          return al_and(
            al_head(v2),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_air_inst_facts(ins0)),
                [&]() -> AlVal {
                  return xa_air_v_has_attr_p(xa_air_inst_attrs(ins0), "k0");
                }
              );
            }
          );
        }
      );
    }
  );
  const auto ok_imm = al_and(
    xa_be_x64_imm_op_p(al_list(al_sym("imm-i"), int64_t{42}), AlMap{}),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_imm_op_p(al_list(al_sym("imm-bool"), true), AlMap{}),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_imm_op_p(al_list(al_sym("imm-nil")), AlMap{}),
            [&]() -> AlVal {
              return (!(al_truthy(xa_be_x64_imm_op_p(
                al_list(al_sym("imm-i"), al_big_int("100000000000000000000")),
                AlMap{}
              ))));
            }
          );
        }
      );
    }
  );
  if (al_truthy(ok_sb) && al_truthy(ok_imm)) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 nosb2 facts/attrs or imm-op bigint selftest failed"));
  }
}

