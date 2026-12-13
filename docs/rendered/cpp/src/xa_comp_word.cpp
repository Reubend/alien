// [Alien pure view (cpp) | 185 fns, 0 structs | 0 effectful]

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
template <std::size_t I, typename C> inline auto al_at_c(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { std::tuple_size<D>::value; }) {
    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);
    else return AlVal{};
  } else { return al_at(c, static_cast<int64_t>(I)); }
}
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_word_strbuf_rt_p(auto rtn);
[[nodiscard]] AlVal xa_word_push_rt_width(auto rtn);
[[nodiscard]] AlVal xa_word_pushf_rt_width(auto rtn);
[[nodiscard]] AlVal xa_air_h2l_word_pushf_p(auto cname, auto args, auto valtbl, auto dst);
[[nodiscard]] AlVal xa_air_h2l_word_emit_mulhi(auto a_op, auto b_op, auto a_fix, auto b_fix, auto a_const, auto b_const, auto dst, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_emit_push(auto args, auto k, auto kf, auto float_, auto ksb, auto dst, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_push_val(auto x_op, auto float_, auto kf, auto fail, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_push_raw(auto x_op, auto fk, auto fv, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_push_cold(auto args, auto uv, auto u64v, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_str_word(auto s_op, auto idx_op, auto is_i64_idx, auto known_str, auto known_fix_idx, auto const_k, auto ty, auto rtn, auto dst, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_emit_wide(auto ty, auto raw, auto sh, auto s_op, auto idx_op, auto is_i64_idx, auto rtn, auto dst, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_bounds_tr(auto ui_op, auto n, auto span, auto rebase, auto tblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_guard_trap(auto skip, auto gblk, auto s_op, auto idx_op, auto is_i64_idx, auto rtn, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_raw_idx(auto idx_op, auto is_i64_idx, auto const_k, auto st);
[[nodiscard]] AlVal xa_air_h2l_word_emit_u8load(auto v_op, auto idx_op, auto known_v, auto known_fix, auto const_k, auto width, auto rtn, auto dst, auto st);
[[nodiscard]] AlVal xa_word_u64_rt1_p(auto rtn);
[[nodiscard]] AlVal xa_word_u64_rt2_p(auto rtn);
[[nodiscard]] AlVal xa_word_u64_canon_rt_p(auto rtn);
[[nodiscard]] AlVal xa_word_u64_put_map(auto dst, auto rvar, auto signed_p, auto st);
[[nodiscard]] AlVal xa_word_u64_lookup(auto x_op, auto st);
[[nodiscard]] AlVal xa_word_u64_lookup_canon(auto x_op, auto st);
[[nodiscard]] AlVal xa_word_u64_has_call_insts(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_word_u64_peel_clean_insts(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_word_u64_peel_term_edges(auto ops, auto target, auto acc);
[[nodiscard]] AlVal xa_word_u64_peel_sfx_free_p(auto ks, auto s);
[[nodiscard]] AlVal xa_word_u64_peel_add_ps(auto ps, auto sfx, auto vmap);
[[nodiscard]] AlVal xa_word_u64_peel_add_is(auto insts, auto i, auto n, auto sfx, auto vmap);
[[nodiscard]] AlVal xa_word_u64_peel_add_ds(auto ds, auto sfx, auto vmap);
[[nodiscard]] AlVal xa_word_u64_peel_ds(auto ds, auto vmap, auto acc);
[[nodiscard]] AlVal xa_word_u64_scan_prods_is(auto insts, auto i, auto n, auto b, auto subst, auto kmap, auto valtbl, auto def_blk, auto canon_set, auto cands, auto signed_set);
[[nodiscard]] AlVal xa_word_u64_add_bcands(auto ps, auto b, auto fp_conv, auto cands);
[[nodiscard]] AlVal xa_word_u64_edge_prune_ps(auto ps, auto j, auto edges, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto blocks, auto dkmap, auto chg);
[[nodiscard]] AlVal xa_word_u64_edges_all_ok(auto edges, auto j, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto blocks, auto dkmap);
[[nodiscard]] AlVal xa_word_u64_scan_puses_is(auto insts, auto i, auto n, auto subst, auto valtbl, auto ucands, auto kmap, auto bad);
[[nodiscard]] AlVal xa_word_u64_scan_tm_ops(auto ops, auto subst, auto ucands, auto bpm, auto bad, auto deps);
[[nodiscard]] AlVal xa_word_u64_scan_edge_deps(auto args, auto qs, auto subst, auto ucands, auto bad, auto deps);
[[nodiscard]] AlVal xa_word_u64_filter_names(auto ps, auto kset, auto acc);
[[nodiscard]] AlVal xa_word_u64_eq_prune_ps(auto ps, auto j, auto edges, auto subst, auto canon_set, auto need, auto kset, auto mb, auto valtbl, auto blocks, auto dkmap, auto chg);
[[nodiscard]] AlVal xa_word_u64_scan_elide(auto blocks, auto b, auto nb, auto valtbl, auto subst, auto def_blk, auto canon_set, auto signed_set, auto kmap, auto uconv, auto bpm, auto must_box);
[[nodiscard]] AlVal xa_word_u64_scan_elide_is(auto insts, auto i, auto n, auto b, auto valtbl, auto subst, auto def_blk, auto canon_set, auto signed_set, auto kmap, auto must_box);
[[nodiscard]] AlVal xa_word_u64_mat_blk(auto ps, auto uconv, auto st);
[[nodiscard]] AlVal xa_word_u64_unbox_op(auto x_op, auto orig_op, auto kmap, auto valtbl, auto blocks, auto st);
[[nodiscard]] AlVal xa_word_l_ops_has_var_p(auto ops, auto vn);

/// Builtin table partition for the word builtins, consulted by xa-builtin-info-b, -fx and -st after their own
/// entries: `(arity direct-rt-label closure-rt-label)`, or nil for any other name.
[[nodiscard]] AlVal xa_word_builtin_info(auto name) {
  if (al_equal(name, "bytes-u16-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u16_at", "rt_clo_bytes_u16_at");
  } else if (al_equal(name, "bytes-u56-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u56_at", "rt_clo_bytes_u56_at");
  } else if (al_equal(name, "bytes-u16be-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u16be_at", "rt_clo_bytes_u16be_at");
  } else if (al_equal(name, "bytes-u32be-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u32be_at", "rt_clo_bytes_u32be_at");
  } else if (al_equal(name, "fxmulhi")) {
    return al_list(int64_t{2}, "rt_b_fxmulhi", "rt_clo_fxmulhi");
  } else if (al_equal(name, "strbuf-push-u16!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_u16", "rt_clo_strbuf_push_u16");
  } else if (al_equal(name, "strbuf-push-u32!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_u32", "rt_clo_strbuf_push_u32");
  } else if (al_equal(name, "strbuf-push-u56!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_u56", "rt_clo_strbuf_push_u56");
  } else if (al_equal(name, "strbuf-push-u64!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_u64", "rt_clo_strbuf_push_u64");
  } else if (al_equal(name, "bytes-f64-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_f64_at", "rt_clo_bytes_f64_at");
  } else if (al_equal(name, "bytes-f32-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_f32_at", "rt_clo_bytes_f32_at");
  } else if (al_equal(name, "bytes-f64be-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_f64be_at", "rt_clo_bytes_f64be_at");
  } else if (al_equal(name, "f64-vec-make")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_make", "rt_clo_f64_vec_make");
  } else if (al_equal(name, "vec-make")) {
    return al_list(int64_t{2}, "rt_b_vec_make", "rt_clo_vec_make");
  } else if (al_equal(name, "bytes-ascii-upcase")) {
    return al_list(int64_t{1}, "rt_b_bytes_ascii_upcase", "rt_clo_bytes_ascii_upcase");
  } else if (al_equal(name, "bytes-ascii-downcase")) {
    return al_list(int64_t{1}, "rt_b_bytes_ascii_downcase", "rt_clo_bytes_ascii_downcase");
  } else if (al_equal(name, "bytes-xxh32")) {
    return al_list(int64_t{4}, "rt_b_bytes_xxh32", "rt_clo_bytes_xxh32");
  } else if (al_equal(name, "bytes-xxh64")) {
    return al_list(int64_t{4}, "rt_b_bytes_xxh64", "rt_clo_bytes_xxh64");
  } else if (al_equal(name, "bytes-xxh64-low")) {
    return al_list(int64_t{4}, "rt_b_bytes_xxh64_low", "rt_clo_bytes_xxh64_low");
  } else if (al_equal(name, "strbuf-push-f64!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_f64", "rt_clo_strbuf_push_f64");
  } else if (al_equal(name, "strbuf-push-f32!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_f32", "rt_clo_strbuf_push_f32");
  } else if (al_equal(name, "bytes-aes128-ecb-block")) {
    return al_list(int64_t{2}, "rt_b_bytes_aes128_ecb_block", "rt_clo_bytes_aes128_ecb_block");
  } else if (al_equal(name, "bytes-aes256-ecb-block")) {
    return al_list(int64_t{2}, "rt_b_bytes_aes256_ecb_block", "rt_clo_bytes_aes256_ecb_block");
  } else if (al_equal(name, "bytes-aes128-ecb-decrypt-block")) {
    return al_list(
      int64_t{2},
      "rt_b_bytes_aes128_ecb_decrypt_block",
      "rt_clo_bytes_aes128_ecb_decrypt_block"
    );
  } else if (al_equal(name, "bytes-aes256-ecb-decrypt-block")) {
    return al_list(
      int64_t{2},
      "rt_b_bytes_aes256_ecb_decrypt_block",
      "rt_clo_bytes_aes256_ecb_decrypt_block"
    );
  } else if (al_equal(name, "bytes-aes128-cbc-mac")) {
    return al_list(int64_t{3}, "rt_b_bytes_aes128_cbc_mac", "rt_clo_bytes_aes128_cbc_mac");
  } else if (al_equal(name, "bytes-aes128-ctr32be")) {
    return al_list(int64_t{3}, "rt_b_bytes_aes128_ctr32be", "rt_clo_bytes_aes128_ctr32be");
  } else if (al_equal(name, "bytes-aes128-gcm-seal")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes128_gcm_seal", "rt_clo_bytes_aes128_gcm_seal");
  } else if (al_equal(name, "bytes-aes128-gcm-open")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes128_gcm_open", "rt_clo_bytes_aes128_gcm_open");
  } else if (al_equal(name, "bytes-aes256-gcm-seal")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes256_gcm_seal", "rt_clo_bytes_aes256_gcm_seal");
  } else if (al_equal(name, "bytes-aes256-gcm-open")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes256_gcm_open", "rt_clo_bytes_aes256_gcm_open");
  } else if (al_equal(name, "bytes-aes128-gcm-seal-iv")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes128_gcm_seal_iv", "rt_clo_bytes_aes128_gcm_seal_iv");
  } else if (al_equal(name, "bytes-aes128-gcm-open-iv")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes128_gcm_open_iv", "rt_clo_bytes_aes128_gcm_open_iv");
  } else if (al_equal(name, "bytes-aes256-gcm-seal-iv")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes256_gcm_seal_iv", "rt_clo_bytes_aes256_gcm_seal_iv");
  } else if (al_equal(name, "bytes-aes256-gcm-open-iv")) {
    return al_list(int64_t{4}, "rt_b_bytes_aes256_gcm_open_iv", "rt_clo_bytes_aes256_gcm_open_iv");
  } else if (al_equal(name, "bytes-chacha20-poly1305-seal")) {
    return al_list(
      int64_t{4},
      "rt_b_bytes_chacha20_poly1305_seal",
      "rt_clo_bytes_chacha20_poly1305_seal"
    );
  } else if (al_equal(name, "bytes-chacha20-poly1305-open")) {
    return al_list(
      int64_t{4},
      "rt_b_bytes_chacha20_poly1305_open",
      "rt_clo_bytes_chacha20_poly1305_open"
    );
  } else if (al_equal(name, "bytes-aes256-gcm-siv-seal")) {
    return al_list(
      int64_t{4},
      "rt_b_bytes_aes256_gcm_siv_seal",
      "rt_clo_bytes_aes256_gcm_siv_seal"
    );
  } else if (al_equal(name, "bytes-aes256-gcm-siv-open")) {
    return al_list(
      int64_t{4},
      "rt_b_bytes_aes256_gcm_siv_open",
      "rt_clo_bytes_aes256_gcm_siv_open"
    );
  } else if (al_equal(name, "secret-slot-from-bytes")) {
    return al_list(int64_t{1}, "rt_b_secret_slot_from_bytes", "rt_clo_secret_slot_from_bytes");
  } else if (al_equal(name, "secret-slot-from-ffi")) {
    return al_list(int64_t{2}, "rt_b_secret_slot_from_ffi", "rt_clo_secret_slot_from_ffi");
  } else if (al_equal(name, "secret-slot-random")) {
    return al_list(int64_t{1}, "rt_b_secret_slot_random", "rt_clo_secret_slot_random");
  } else if (al_equal(name, "secret-slot-len")) {
    return al_list(int64_t{1}, "rt_b_secret_slot_len", "rt_clo_secret_slot_len");
  } else if (al_equal(name, "secret-slot-live-p")) {
    return al_list(int64_t{1}, "rt_b_secret_slot_live_p", "rt_clo_secret_slot_live_p");
  } else if (al_equal(name, "secret-slot-slice")) {
    return al_list(int64_t{3}, "rt_b_secret_slot_slice", "rt_clo_secret_slot_slice");
  } else if (al_equal(name, "secret-slot-concat")) {
    return al_list(int64_t{2}, "rt_b_secret_slot_concat", "rt_clo_secret_slot_concat");
  } else if (al_equal(name, "secret-slot-wipe!")) {
    return al_list(int64_t{1}, "rt_b_secret_slot_wipe", "rt_clo_secret_slot_wipe");
  } else if (al_equal(name, "secret-slot-aead-seal")) {
    return al_list(int64_t{5}, "rt_b_secret_slot_aead_seal", "rt_clo_secret_slot_aead_seal");
  } else if (al_equal(name, "secret-slot-aead-open")) {
    return al_list(int64_t{5}, "rt_b_secret_slot_aead_open", "rt_clo_secret_slot_aead_open");
  } else if (al_equal(name, "secret-slot-aead-seal-into")) {
    return al_list(
      int64_t{7},
      "rt_b_secret_slot_aead_seal_into",
      "rt_clo_secret_slot_aead_seal_into"
    );
  } else if (al_equal(name, "secret-slot-aead-open-into")) {
    return al_list(
      int64_t{7},
      "rt_b_secret_slot_aead_open_into",
      "rt_clo_secret_slot_aead_open_into"
    );
  } else if (al_equal(name, "secret-slot-tls13-seal")) {
    return al_list(int64_t{5}, "rt_b_secret_slot_tls13_seal", "rt_clo_secret_slot_tls13_seal");
  } else if (al_equal(name, "secret-slot-tls13-open")) {
    return al_list(int64_t{4}, "rt_b_secret_slot_tls13_open", "rt_clo_secret_slot_tls13_open");
  } else if (al_equal(name, "secret-slot-hmac-into")) {
    return al_list(int64_t{3}, "rt_b_secret_slot_hmac_into", "rt_clo_secret_slot_hmac_into");
  } else if (al_equal(name, "secret-slot-hkdf-expand")) {
    return al_list(int64_t{4}, "rt_b_secret_slot_hkdf_expand", "rt_clo_secret_slot_hkdf_expand");
  } else if (al_equal(name, "secret-slot-hkdf-iv12")) {
    return al_list(int64_t{3}, "rt_b_secret_slot_hkdf_iv12", "rt_clo_secret_slot_hkdf_iv12");
  } else if (al_equal(name, "secret-slot-aes128-ecb")) {
    return al_list(int64_t{2}, "rt_b_secret_slot_aes128_ecb", "rt_clo_secret_slot_aes128_ecb");
  } else if (al_equal(name, "secret-slot-ct-eq")) {
    return al_list(int64_t{2}, "rt_b_secret_slot_ct_eq", "rt_clo_secret_slot_ct_eq");
  } else if (al_equal(name, "bytes-keccak-f1600")) {
    return al_list(int64_t{1}, "rt_b_bytes_keccak_f1600", "rt_clo_bytes_keccak_f1600");
  } else if (al_equal(name, "bytes-sha512")) {
    return al_list(int64_t{1}, "rt_b_bytes_sha512", "rt_clo_bytes_sha512");
  } else if (al_equal(name, "bytes-sha384")) {
    return al_list(int64_t{1}, "rt_b_bytes_sha384", "rt_clo_bytes_sha384");
  } else if (al_equal(name, "bytes-sha1")) {
    return al_list(int64_t{1}, "rt_b_bytes_sha1", "rt_clo_bytes_sha1");
  } else if (al_equal(name, "bytes-hmac-sha1")) {
    return al_list(int64_t{2}, "rt_b_bytes_hmac_sha1", "rt_clo_bytes_hmac_sha1");
  } else if (al_equal(name, "bytes-hmac-sha256-init")) {
    return al_list(int64_t{1}, "rt_b_bytes_hmac_sha256_init", "rt_clo_bytes_hmac_sha256_init");
  } else if (al_equal(name, "bytes-hmac-sha256-mac")) {
    return al_list(int64_t{2}, "rt_b_bytes_hmac_sha256_mac", "rt_clo_bytes_hmac_sha256_mac");
  } else if (al_equal(name, "bytes-sha256-midstate")) {
    return al_list(int64_t{1}, "rt_b_bytes_sha256_midstate", "rt_clo_bytes_sha256_midstate");
  } else if (al_equal(name, "bytes-sha256-from-midstate")) {
    return al_list(
      int64_t{5},
      "rt_b_bytes_sha256_from_midstate",
      "rt_clo_bytes_sha256_from_midstate"
    );
  } else if (al_equal(name, "bytes-sha256-slice")) {
    return al_list(int64_t{4}, "rt_b_bytes_sha256_slice", "rt_clo_bytes_sha256_slice");
  } else if (al_equal(name, "bytes-blake2b")) {
    return al_list(int64_t{3}, "rt_b_bytes_blake2b", "rt_clo_bytes_blake2b");
  } else if (al_equal(name, "bytes-blake2b-param")) {
    return al_list(int64_t{5}, "rt_b_bytes_blake2b_param", "rt_clo_bytes_blake2b_param");
  } else if (al_equal(name, "bytes-modexp-ct")) {
    return al_list(int64_t{3}, "rt_b_bytes_modexp_ct", "rt_clo_bytes_modexp_ct");
  } else if (al_equal(name, "bytes-keccak-absorb")) {
    return al_list(int64_t{3}, "rt_b_bytes_keccak_absorb", "rt_clo_bytes_keccak_absorb");
  } else if (al_equal(name, "bytes-keccak-sponge")) {
    return al_list(int64_t{4}, "rt_b_bytes_keccak_sponge", "rt_clo_bytes_keccak_sponge");
  } else if (al_equal(name, "bytes-keccak-f1600-4x")) {
    return al_list(int64_t{1}, "rt_b_bytes_keccak_f1600_4x", "rt_clo_bytes_keccak_f1600_4x");
  } else if (al_equal(name, "bytes-keccak-xof4x")) {
    return al_list(int64_t{4}, "rt_b_bytes_keccak_xof4x", "rt_clo_bytes_keccak_xof4x");
  } else if (al_equal(name, "f64->bits")) {
    return al_list(int64_t{1}, "rt_b_f64_to_bits", "rt_clo_f64_to_bits");
  } else if (al_equal(name, "bits->f64")) {
    return al_list(int64_t{1}, "rt_b_bits_to_f64", "rt_clo_bits_to_f64");
  } else if (al_equal(name, "f16-bits->f32")) {
    return al_list(int64_t{1}, "rt_b_f16_bits_to_f32", "rt_clo_f16_bits_to_f32");
  } else if (al_equal(name, "f32->f16-bits")) {
    return al_list(int64_t{1}, "rt_b_f32_to_f16_bits", "rt_clo_f32_to_f16_bits");
  } else if (al_equal(name, "i64-popcnt")) {
    return al_list(int64_t{1}, "rt_b_i64_popcnt", "rt_clo_i64_popcnt");
  } else if (al_equal(name, "i64-ctz")) {
    return al_list(int64_t{1}, "rt_b_i64_ctz", "rt_clo_i64_ctz");
  } else if (al_equal(name, "i64-clz")) {
    return al_list(int64_t{1}, "rt_b_i64_clz", "rt_clo_i64_clz");
  } else if (al_equal(name, "crc32-ieee-str")) {
    return al_list(int64_t{4}, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str");
  } else if (al_equal(name, "crc32-ieee-u8-vec")) {
    return al_list(int64_t{4}, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec");
  } else if (al_equal(name, "adler32-update")) {
    return al_list(int64_t{4}, "rt_b_adler32_update", "rt_clo_adler32_update");
  } else if (al_equal(name, "adler32-combine")) {
    return al_list(int64_t{3}, "rt_b_adler32_combine", "rt_clo_adler32_combine");
  } else if (al_equal(name, "u64")) {
    return al_list(int64_t{1}, "rt_b_u64", "rt_clo_u64");
  } else if (al_equal(name, "u64->i64")) {
    return al_list(int64_t{1}, "rt_b_u64_to_i64", "rt_clo_u64_to_i64");
  } else if (al_equal(name, "u64-not")) {
    return al_list(int64_t{1}, "rt_b_u64_not", "rt_clo_u64_not");
  } else if (al_equal(name, "u64-bswap")) {
    return al_list(int64_t{1}, "rt_b_u64_bswap", "rt_clo_u64_bswap");
  } else if (al_equal(name, "u64+")) {
    return al_list(int64_t{2}, "rt_b_u64_add", "rt_clo_u64_add");
  } else if (al_equal(name, "u64-")) {
    return al_list(int64_t{2}, "rt_b_u64_sub", "rt_clo_u64_sub");
  } else if (al_equal(name, "u64*")) {
    return al_list(int64_t{2}, "rt_b_u64_mul", "rt_clo_u64_mul");
  } else if (al_equal(name, "u64-mulhi")) {
    return al_list(int64_t{2}, "rt_b_u64_mulhi", "rt_clo_u64_mulhi");
  } else if (al_equal(name, "u64-div")) {
    return al_list(int64_t{2}, "rt_b_u64_div", "rt_clo_u64_div");
  } else if (al_equal(name, "u64-rem")) {
    return al_list(int64_t{2}, "rt_b_u64_rem", "rt_clo_u64_rem");
  } else if (al_equal(name, "u64-add-carry")) {
    return al_list(int64_t{2}, "rt_b_u64_add_carry", "rt_clo_u64_add_carry");
  } else if (al_equal(name, "u64-sub-borrow")) {
    return al_list(int64_t{2}, "rt_b_u64_sub_borrow", "rt_clo_u64_sub_borrow");
  } else if (al_equal(name, "u64-and")) {
    return al_list(int64_t{2}, "rt_b_u64_and", "rt_clo_u64_and");
  } else if (al_equal(name, "u64-or")) {
    return al_list(int64_t{2}, "rt_b_u64_or", "rt_clo_u64_or");
  } else if (al_equal(name, "u64-xor")) {
    return al_list(int64_t{2}, "rt_b_u64_xor", "rt_clo_u64_xor");
  } else if (al_equal(name, "u64-shl")) {
    return al_list(int64_t{2}, "rt_b_u64_shl", "rt_clo_u64_shl");
  } else if (al_equal(name, "u64-shr")) {
    return al_list(int64_t{2}, "rt_b_u64_shr", "rt_clo_u64_shr");
  } else if (al_equal(name, "u64-sar")) {
    return al_list(int64_t{2}, "rt_b_u64_sar", "rt_clo_u64_sar");
  } else if (al_equal(name, "u64-rotl")) {
    return al_list(int64_t{2}, "rt_b_u64_rotl", "rt_clo_u64_rotl");
  } else if (al_equal(name, "u64-rotr")) {
    return al_list(int64_t{2}, "rt_b_u64_rotr", "rt_clo_u64_rotr");
  } else if (al_equal(name, "u64=")) {
    return al_list(int64_t{2}, "rt_b_u64_eq", "rt_clo_u64_eq");
  } else if (al_equal(name, "u64<")) {
    return al_list(int64_t{2}, "rt_b_u64_lt", "rt_clo_u64_lt");
  } else if (al_equal(name, "u64<=")) {
    return al_list(int64_t{2}, "rt_b_u64_le", "rt_clo_u64_le");
  } else if (al_equal(name, "u64>")) {
    return al_list(int64_t{2}, "rt_b_u64_gt", "rt_clo_u64_gt");
  } else if (al_equal(name, "u64>=")) {
    return al_list(int64_t{2}, "rt_b_u64_ge", "rt_clo_u64_ge");
  } else {
    return nullptr;
  }
}

/// The strbuf integer appends: two arguments, builder first, returning the builder (an affine update for FBIP).
[[nodiscard]] AlVal xa_word_push_p(auto hn) {
  return xa_str_in(
    hn,
    "strbuf-push-u16!",
    "strbuf-push-u32!",
    "strbuf-push-u56!",
    "strbuf-push-u64!"
  );
}

/// The strbuf float appends, shaped like the integer ones: the 8 IEEE-754 bytes of a number as f64, or the 4 of its
/// single rounding.
[[nodiscard]] AlVal xa_word_pushf_p(auto hn) {
  return xa_str_in(hn, "strbuf-push-f64!", "strbuf-push-f32!");
}

/// Pure two-argument word builtins (the existing `bytes-u32-at` included) that never allocate and always return a
/// fixnum (static type `i64`).
[[nodiscard]] AlVal xa_word_pure2_p(auto hn) {
  return xa_str_in(
    hn,
    "bytes-u16-at",
    "bytes-u32-at",
    "bytes-u56-at",
    "bytes-u16be-at",
    "bytes-u32be-at",
    "fxmulhi",
    "u8-vec-u16-at",
    "u8-vec-u32-at",
    "u8-vec-u56-at"
  );
}

/// The float string loads: little-endian f64, little-endian f32 widened to f64 and big-endian f64.
[[nodiscard]] AlVal xa_word_f64load_p(auto hn) {
  return xa_str_in(hn, "bytes-f64-at", "bytes-f32-at", "bytes-f64be-at");
}

/// The ASCII case maps, each returning its argument itself when no byte changes.
[[nodiscard]] AlVal xa_word_case_p(auto hn) {
  return xa_str_in(hn, "bytes-ascii-upcase", "bytes-ascii-downcase");
}

/// The range hashes `(s start end seed)`: XXH32, the exact XXH64 and the low 32 bits of the XXH64.
[[nodiscard]] AlVal xa_word_xxh_p(auto hn) {
  return xa_str_in(hn, "bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low");
}

/// The 4-argument AEAD seal/open builtins `(key nonce aad data)`.
[[nodiscard]] AlVal xa_word_aead4_p(auto hn) {
  return xa_str_in(
    hn,
    "bytes-aes128-gcm-seal",
    "bytes-aes128-gcm-open",
    "bytes-aes256-gcm-seal",
    "bytes-aes256-gcm-open",
    "bytes-aes128-gcm-seal-iv",
    "bytes-aes128-gcm-open-iv",
    "bytes-aes256-gcm-seal-iv",
    "bytes-aes256-gcm-open-iv",
    "bytes-chacha20-poly1305-seal",
    "bytes-chacha20-poly1305-open",
    "bytes-aes256-gcm-siv-seal",
    "bytes-aes256-gcm-siv-open"
  );
}

/// The Keccak builtins `(bytes-keccak-f1600 st)`, `(bytes-keccak-absorb msg rate ds)`,
/// `(bytes-keccak-sponge msg rate ds outlen)` and the 4-way `(bytes-keccak-f1600-4x st4)` and
/// `(bytes-keccak-xof4x msgs rate ds outlen)`, keyed by their exact arity.
[[nodiscard]] AlVal xa_word_keccak_p(auto hn, auto argc) {
  if (al_equal(hn, "bytes-keccak-f1600")) {
    return al_equal(argc, int64_t{1});
  } else if (al_equal(hn, "bytes-keccak-absorb")) {
    return al_equal(argc, int64_t{3});
  } else if (al_equal(hn, "bytes-keccak-sponge")) {
    return al_equal(argc, int64_t{4});
  } else if (al_equal(hn, "bytes-keccak-f1600-4x")) {
    return al_equal(argc, int64_t{1});
  } else if (al_equal(hn, "bytes-keccak-xof4x")) {
    return al_equal(argc, int64_t{4});
  } else {
    return nullptr;
  }
}

/// The one-argument SHA-2 builtins `(bytes-sha512 s)` and `(bytes-sha384 s)`.
[[nodiscard]] AlVal xa_word_sha512_p(auto hn) {
  return xa_str_in(hn, "bytes-sha512", "bytes-sha384");
}

/// The RFC 7693 BLAKE2b builtins `(bytes-blake2b data out-len key)` and `(bytes-blake2b-param data out-len key salt personal)`.
[[nodiscard]] AlVal xa_word_blake2b_p(auto hn, auto argc) {
  if (al_equal(hn, "bytes-blake2b")) {
    return al_equal(argc, int64_t{3});
  } else if (al_equal(hn, "bytes-blake2b-param")) {
    return al_equal(argc, int64_t{5});
  } else {
    return nullptr;
  }
}

/// The FIPS 180-4 SHA-1 and RFC 2104 HMAC-SHA1 builtins `(bytes-sha1 data)` and `(bytes-hmac-sha1 key msg)`.
[[nodiscard]] AlVal xa_word_sha1_p(auto hn, auto argc) {
  if (al_equal(hn, "bytes-sha1")) {
    return al_equal(argc, int64_t{1});
  } else if (al_equal(hn, "bytes-hmac-sha1")) {
    return al_equal(argc, int64_t{2});
  } else {
    return nullptr;
  }
}

/// The keyed HMAC-SHA256 and SHA-256 midstate/slice builtins `(bytes-hmac-sha256-init key)`, `(bytes-hmac-sha256-mac state64 msg)`,
/// `(bytes-sha256-midstate blk)`, `(bytes-sha256-from-midstate st32 hdr msg prefix-bytes out-len)`, and `(bytes-sha256-slice hdr data off len)`.
[[nodiscard]] AlVal xa_word_hmac_keyed_p(auto hn, auto argc) {
  if (al_equal(hn, "bytes-hmac-sha256-init")) {
    return al_equal(argc, int64_t{1});
  } else if (al_equal(hn, "bytes-hmac-sha256-mac")) {
    return al_equal(argc, int64_t{2});
  } else if (al_equal(hn, "bytes-sha256-midstate")) {
    return al_equal(argc, int64_t{1});
  } else if (al_equal(hn, "bytes-sha256-from-midstate")) {
    return al_equal(argc, int64_t{5});
  } else if (al_equal(hn, "bytes-sha256-slice")) {
    return al_equal(argc, int64_t{4});
  } else {
    return nullptr;
  }
}

/// The constant-time Montgomery modular exponentiation builtin `(bytes-modexp-ct base exp mod)`.
[[nodiscard]] AlVal xa_word_modexp_p(auto hn, auto argc) {
  return (al_equal(hn, "bytes-modexp-ct") && al_equal(argc, int64_t{3}));
}

/// Static return type of a wave-2 or wave-3 builtin call (0 when unknown): f64 for the float loads, an f64-vec for
/// f64-vec-make, a vec for vec-make, a string for the ASCII case maps and AEAD seals/ECB, a fixnum for XXH32 and the
/// XXH64 low word, an int for XXH64, and for the IEEE-754 bit casts an int (`f64->bits`, a BigInt from 2^60 up) or an
/// f64 (`bits->f64`).
[[nodiscard]] AlVal xa_word_ret_type(auto hn, auto argc) {
  if (al_equal(argc, int64_t{2}) && al_truthy(xa_word_f64load_p(hn))) {
    return "f64";
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f64-vec-make")) {
    return "f64-vec";
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "vec-make")) {
    return "vec";
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(
      hn,
      "bytes-aes128-ecb-block",
      "bytes-aes256-ecb-block",
      "bytes-aes128-ecb-decrypt-block",
      "bytes-aes256-ecb-decrypt-block"
    ))) {
    return "str";
  } else if (al_equal(argc, int64_t{3}) &&
    al_truthy(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_word_case_p(hn))) {
    return "str";
  } else if (al_equal(argc, int64_t{4}) && al_truthy(xa_word_xxh_p(hn))) {
    if (al_equal(hn, "bytes-xxh64")) {
      return "int";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) &&
    al_truthy(xa_str_in(
      hn,
      "bytes-aes128-gcm-seal",
      "bytes-aes256-gcm-seal",
      "bytes-aes128-gcm-seal-iv",
      "bytes-aes256-gcm-seal-iv",
      "bytes-chacha20-poly1305-seal",
      "bytes-aes256-gcm-siv-seal"
    ))) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_str_in(hn, "secret-slot-from-bytes", "secret-slot-random", "secret-slot-len"))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(hn, "secret-slot-concat", "secret-slot-from-ffi"))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "secret-slot-slice")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{5}) &&
    al_truthy(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-tls13-seal"))) {
    return "str";
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "secret-slot-aead-seal-into")) {
    return "u8-vec";
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "secret-slot-aead-open-into")) {
    return "opt:u8-vec";
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "i32-vec-argon2-fill-block")) {
    return "i32-vec";
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "i32-vec-vp8l-xform")) {
    return "i32-vec";
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "i32-vec-jpeg-idct8x8")) {
    return "i32-vec";
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "i64-vec-jpeg-fdct8x8")) {
    return "i64-vec";
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "secret-slot-hmac-into")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "secret-slot-hkdf-expand")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "secret-slot-hkdf-iv12")) {
    return "str";
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "secret-slot-aes128-ecb")) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "f64->bits")) {
    return "int";
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "bits->f64", "f16-bits->f32"))) {
    return "f64";
  } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "f32->f16-bits")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{3}) && al_truthy(xa_str_in(hn, "f64-fma", "f32-fma"))) {
    return "f64";
  } else if (al_truthy(xa_word_keccak_p(hn, argc))) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_word_sha512_p(hn))) {
    return "str";
  } else if (al_truthy(xa_word_blake2b_p(hn, argc))) {
    return "str";
  } else if (al_truthy(xa_word_sha1_p(hn, argc))) {
    return "str";
  } else if (al_truthy(xa_word_hmac_keyed_p(hn, argc))) {
    return "str";
  } else if (al_truthy(xa_word_modexp_p(hn, argc))) {
    return "str";
  } else if (al_equal(argc, int64_t{4}) &&
    al_truthy(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) {
    return "i64-vec";
  } else if ((al_equal(argc, int64_t{4}) &&
      al_truthy(xa_str_in(hn, "crc32-ieee-str", "crc32-ieee-u8-vec", "adler32-update"))) ||
    (al_equal(argc, int64_t{3}) && al_equal(hn, "adler32-combine"))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))) {
    return "int";
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(
      hn,
      "u64+",
      "u64-",
      "u64*",
      "u64-mulhi",
      "u64-div",
      "u64-rem",
      "u64-and",
      "u64-or",
      "u64-xor",
      "u64-shl",
      "u64-shr",
      "u64-sar",
      "u64-rotl",
      "u64-rotr"
    ))) {
    return "int";
  } else if (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "u64-add-carry", "u64-sub-borrow"))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(hn, "u64=", "u64<", "u64<=", "u64>", "u64>="))) {
    return "bool";
  } else {
    return int64_t{0};
  }
}

/// Static argument type of a wave-2 or wave-3 builtin call (0 = any): the loads take a string and an integer
/// offset, f64-vec-make an integer count and any number, vec-make an integer count and any fill, the ASCII case maps
/// and AEAD builtins take strings, the range hashes a string, two fixnum bounds and an exact integer seed, and
/// `bits->f64` an exact integer (`f64->bits` is typed with the other unary f64 builtins in xa_comp_types.aln).
[[nodiscard]] AlVal xa_word_arg_type(auto hn, auto argc, auto idx) {
  if (al_equal(argc, int64_t{2}) && al_truthy(xa_word_f64load_p(hn))) {
    if (al_equal(idx, int64_t{0})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "f64-vec-make", "vec-make"))) {
    if (al_equal(idx, int64_t{0})) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(
      hn,
      "bytes-aes128-ecb-block",
      "bytes-aes256-ecb-block",
      "bytes-aes128-ecb-decrypt-block",
      "bytes-aes256-ecb-decrypt-block"
    ))) {
    return "str";
  } else if (al_equal(argc, int64_t{3}) &&
    al_truthy(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_word_case_p(hn))) {
    return "str";
  } else if (al_equal(argc, int64_t{4}) && al_truthy(xa_word_xxh_p(hn))) {
    if (al_equal(idx, int64_t{0})) {
      return "str";
    } else if (al_equal(idx, int64_t{3})) {
      return "int";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_truthy(xa_word_aead4_p(hn))) {
    return "str";
  } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "secret-slot-from-bytes")) {
    return "str";
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "secret-slot-from-ffi")) {
    return "int";
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_str_in(
      hn,
      "secret-slot-random",
      "secret-slot-len",
      "secret-slot-live-p",
      "secret-slot-wipe!"
    ))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "secret-slot-concat")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "secret-slot-slice")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{5}) &&
    al_truthy(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-aead-open"))) {
    if (idx < int64_t{2}) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "secret-slot-tls13-seal")) {
    if (idx < int64_t{4}) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "secret-slot-tls13-open")) {
    if (idx < int64_t{3}) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{7}) &&
    al_truthy(xa_str_in(hn, "secret-slot-aead-seal-into", "secret-slot-aead-open-into"))) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{5})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{3}) || al_equal(idx, int64_t{4})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "i32-vec-argon2-fill-block")) {
    if (al_equal(idx, int64_t{0})) {
      return "i32-vec";
    } else if (al_equal(idx, int64_t{2}) || al_equal(idx, int64_t{4})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "i32-vec-vp8l-xform")) {
    if (al_equal(idx, int64_t{1}) || al_equal(idx, int64_t{3})) {
      return "i32-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "i32-vec-jpeg-idct8x8")) {
    if (al_equal(idx, int64_t{0})) {
      return "i32-vec";
    } else if (al_equal(idx, int64_t{3})) {
      return "i64-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "i64-vec-jpeg-fdct8x8")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{5})) {
      return "i64-vec";
    } else if (al_equal(idx, int64_t{2})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{3}) &&
    al_truthy(xa_str_in(hn, "secret-slot-hmac-into", "secret-slot-hkdf-iv12"))) {
    if (idx < int64_t{2}) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "secret-slot-hkdf-expand")) {
    if (al_equal(idx, int64_t{2})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "secret-slot-aes128-ecb")) {
    if (al_equal(idx, int64_t{0})) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "secret-slot-ct-eq")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "bits->f64", "f16-bits->f32"))) {
    return "int";
  } else if (al_truthy(xa_word_keccak_p(hn, argc))) {
    if (al_equal(idx, int64_t{0})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_word_sha512_p(hn))) {
    return "str";
  } else if (al_truthy(xa_word_blake2b_p(hn, argc))) {
    if (al_equal(idx, int64_t{1})) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_truthy(xa_word_sha1_p(hn, argc))) {
    return "str";
  } else if (al_truthy(xa_word_hmac_keyed_p(hn, argc))) {
    if ((al_equal(hn, "bytes-sha256-from-midstate") && (idx >= int64_t{3})) ||
      (al_equal(hn, "bytes-sha256-slice") && (idx >= int64_t{2}))) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_truthy(xa_word_modexp_p(hn, argc))) {
    return "str";
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "i64-vec-ntt")) {
    if (al_equal(idx, int64_t{0})) {
      return "i64-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "i64-vec-pqmul")) {
    if (idx < int64_t{3}) {
      return "i64-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "i64-vec-ecc")) {
    if (al_equal(idx, int64_t{0})) {
      return "i64-vec";
    } else if (al_equal(idx, int64_t{1})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "crc32-ieee-str")) {
    if (al_equal(idx, int64_t{1})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "crc32-ieee-u8-vec")) {
    if (al_equal(idx, int64_t{1})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "adler32-update")) {
    if (al_equal(idx, int64_t{1})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "adler32-combine")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))) {
    return "int";
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(
      hn,
      "u64+",
      "u64-",
      "u64*",
      "u64-mulhi",
      "u64-div",
      "u64-rem",
      "u64-add-carry",
      "u64-sub-borrow",
      "u64-and",
      "u64-or",
      "u64-xor",
      "u64-shl",
      "u64-shr",
      "u64-sar",
      "u64-rotl",
      "u64-rotr",
      "u64=",
      "u64<",
      "u64<=",
      "u64>",
      "u64>="
    ))) {
    return "int";
  } else {
    return int64_t{0};
  }
}

/// Runtime labels of the float string loads: each returns a boxed f64 that the inline lowering keeps unboxed.
[[nodiscard]] AlVal xa_word_rt_f64_p(auto rtn) {
  return xa_str_in(rtn, "rt_b_bytes_f64_at", "rt_b_bytes_f32_at", "rt_b_bytes_f64be_at");
}

/// Runtime labels of the 64-bit bit-manipulation builtins (`i64-popcnt`, `i64-ctz`, `i64-clz`).
[[nodiscard]] AlVal xa_word_rt_bitop_p(auto rtn) {
  return xa_str_in(rtn, "rt_b_i64_popcnt", "rt_b_i64_ctz", "rt_b_i64_clz");
}

/// AIR-L opcode for a 64-bit bit-manipulation runtime label, or nil.
[[nodiscard]] AlVal xa_word_bitop_lop(auto rtn) {
  if (al_equal(rtn, "rt_b_i64_popcnt")) {
    return "l.popcnt";
  } else if (al_equal(rtn, "rt_b_i64_ctz")) {
    return "l.ctz";
  } else if (al_equal(rtn, "rt_b_i64_clz")) {
    return "l.clz";
  } else {
    return nullptr;
  }
}

/// Runtime labels of the IEEE-754 bit casts: `rt_b_f64_to_bits` (an exact integer) and `rt_b_bits_to_f64` (an f64).
[[nodiscard]] AlVal xa_word_rt_bits_p(auto rtn) {
  return xa_str_in(rtn, "rt_b_f64_to_bits", "rt_b_bits_to_f64");
}

/// Proven result kind of a wave-2 or wave-3 runtime label for the AIR-H facts and the H-to-L kind map, or nil
/// (XXH32 and the XXH64 low word always return a fixnum or raise; `rt_b_bits_to_f64` an f64 or raises; a builder
/// routine returns a builder or raises).
[[nodiscard]] AlVal xa_word_rt_kind(auto rtn) {
  if (al_truthy(xa_word_rt_f64_p(rtn)) || al_equal(rtn, "rt_b_bits_to_f64")) {
    return "f64";
  } else if (al_equal(rtn, "rt_b_f64_vec_make")) {
    return "f64-vec";
  } else if (al_equal(rtn, "rt_b_vec_make") || al_equal(rtn, "rt_b_list_to_vec")) {
    return "vec";
  } else if (al_truthy(xa_str_in(
    rtn,
    "rt_b_bytes_ascii_upcase",
    "rt_b_bytes_ascii_downcase",
    "rt_b_bytes_aes128_ecb_block",
    "rt_b_bytes_aes256_ecb_block",
    "rt_b_bytes_aes128_ecb_decrypt_block",
    "rt_b_bytes_aes256_ecb_decrypt_block",
    "rt_b_bytes_aes128_cbc_mac",
    "rt_b_bytes_aes128_ctr32be",
    "rt_b_bytes_aes128_gcm_seal",
    "rt_b_bytes_aes256_gcm_seal",
    "rt_b_bytes_aes128_gcm_seal_iv",
    "rt_b_bytes_aes256_gcm_seal_iv",
    "rt_b_bytes_chacha20_poly1305_seal",
    "rt_b_bytes_aes256_gcm_siv_seal",
    "rt_b_secret_slot_aead_seal",
    "rt_b_secret_slot_tls13_seal",
    "rt_b_secret_slot_aes128_ecb",
    "rt_b_secret_slot_hkdf_iv12",
    "rt_b_strbuf_to_str",
    "rt_fbip_strbuf_to_str",
    "rt_b_bytes_keccak_f1600",
    "rt_b_bytes_keccak_absorb",
    "rt_b_bytes_keccak_sponge",
    "rt_b_bytes_sha512",
    "rt_b_bytes_sha384",
    "rt_b_bytes_sha1",
    "rt_b_bytes_hmac_sha1",
    "rt_b_bytes_hmac_sha256_init",
    "rt_b_bytes_hmac_sha256_mac",
    "rt_b_bytes_sha256_midstate",
    "rt_b_bytes_sha256_from_midstate",
    "rt_b_bytes_sha256_slice",
    "rt_b_bytes_blake2b",
    "rt_b_bytes_blake2b_param",
    "rt_b_bytes_modexp_ct",
    "rt_b_bytes_keccak_f1600_4x",
    "rt_b_bytes_keccak_xof4x"
  ))) {
    return "string";
  } else if (al_truthy(xa_word_rt_bitop_p(rtn)) ||
    al_truthy(xa_str_in(
      rtn,
      "rt_b_bytes_xxh32",
      "rt_b_bytes_xxh64_low",
      "rt_b_crc32_ieee_str",
      "rt_b_crc32_ieee_u8_vec",
      "rt_b_adler32_update",
      "rt_b_adler32_combine",
      "rt_b_secret_slot_from_bytes",
      "rt_b_secret_slot_from_ffi",
      "rt_b_secret_slot_random",
      "rt_b_secret_slot_len",
      "rt_b_secret_slot_slice",
      "rt_b_secret_slot_concat",
      "rt_b_secret_slot_hmac_into",
      "rt_b_secret_slot_hkdf_expand",
      "rt_b_u64_add_carry",
      "rt_b_u64_sub_borrow"
    ))) {
    return "fix";
  } else if (al_truthy(xa_str_in(
    rtn,
    "rt_b_u8_vec_set_u16",
    "rt_fbip_u8_vec_set_u16",
    "rt_b_u8_vec_set_u32",
    "rt_fbip_u8_vec_set_u32",
    "rt_b_u8_vec_set_u56",
    "rt_fbip_u8_vec_set_u56",
    "rt_b_u8_vec_copy",
    "rt_fbip_u8_vec_copy",
    "rt_b_u8_vec_fill",
    "rt_fbip_u8_vec_fill",
    "rt_b_secret_slot_aead_seal_into",
    "rt_fbip_secret_slot_aead_seal_into",
    "rt_b_u8_vec_byte_op",
    "rt_fbip_u8_vec_byte_op",
    "rt_b_u8_vec_lut256",
    "rt_fbip_u8_vec_lut256",
    "rt_b_u8_vec_swizzle4",
    "rt_fbip_u8_vec_swizzle4",
    "rt_b_u8_vec_deinterleave",
    "rt_fbip_u8_vec_deinterleave",
    "rt_b_u8_vec_interleave",
    "rt_fbip_u8_vec_interleave",
    "rt_b_u8_vec_macc_u8",
    "rt_fbip_u8_vec_macc_u8",
    "rt_b_u8_vec_resample_v16",
    "rt_fbip_u8_vec_resample_v16",
    "rt_b_u8_vec_png_unfilter_row",
    "rt_fbip_u8_vec_png_unfilter_row",
    "rt_b_u8_vec_vp8_lpf",
    "rt_fbip_u8_vec_vp8_lpf"
  ))) {
    return "u8-vec";
  } else if (al_is_str(rtn) &&
    (al_string_eq_at(rtn, int64_t{0}, "rt_b_r5_") ||
      al_string_eq_at(rtn, int64_t{0}, "rt_fbip_r5_"))) {
    return "u8-vec";
  } else if (al_truthy(xa_str_in(
    rtn,
    "rt_b_u8_vec_resample_h",
    "rt_fbip_u8_vec_resample_h",
    "rt_b_i32_vec_argon2_fill_block",
    "rt_fbip_i32_vec_argon2_fill_block",
    "rt_b_i32_vec_vp8l_xform",
    "rt_fbip_i32_vec_vp8l_xform",
    "rt_b_i32_vec_jpeg_idct8x8",
    "rt_fbip_i32_vec_jpeg_idct8x8"
  ))) {
    return "i32-vec";
  } else if (al_truthy(xa_str_in(rtn, "rt_b_i64_vec_jpeg_fdct8x8", "rt_fbip_i64_vec_jpeg_fdct8x8"))) {
    return "i64-vec";
  } else if (al_truthy(xa_word_strbuf_rt_p(rtn))) {
    return "strbuf";
  } else {
    return nullptr;
  }
}

/// Runtime labels whose every normal return is a string builder: `strbuf-new` and the shared and affine appends and
/// clears, each of which validates its builder (or allocates a fresh one) before returning it and raises otherwise.
[[nodiscard]] AlVal xa_word_strbuf_rt_p(auto rtn) {
  return al_and(
    al_is_str(rtn),
    [&]() -> AlVal {
      return al_or(
        al_string_eq_at(rtn, int64_t{0}, "rt_b_strbuf_push_"),
        [&]() -> AlVal {
          return al_or(
            al_string_eq_at(rtn, int64_t{0}, "rt_fbip_strbuf_push_"),
            [&]() -> AlVal {
              return xa_str_in(rtn, "rt_b_strbuf_new", "rt_b_strbuf_clear", "rt_fbip_strbuf_clear");
            }
          );
        }
      );
    }
  );
}

/// AIR-H proven `kind` fact of a heap result that xa-air-opt-h-rt-proven-fact does not list itself (vec-make's
/// fresh boxed vector, a string builder, or a u8-vec word/copy/fill update), else nil.
[[nodiscard]] AlVal xa_word_rt_kind_fact(auto rtn) {
  const auto k = xa_word_rt_kind(rtn);
  if (al_equal(k, "vec") ||
    al_equal(k, "strbuf") ||
    al_equal(k, "u8-vec") ||
    al_equal(k, "i32-vec") ||
    al_equal(k, "i64-vec")) {
    return al_list("kind", k);
  } else {
    return nullptr;
  }
}

/// Runtime labels of the pure word builtins: they return a fixnum, never allocate and never reach a safepoint.
[[nodiscard]] AlVal xa_word_rt_fix_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_bytes_u16_at",
    "rt_b_bytes_u32_at",
    "rt_b_bytes_u56_at",
    "rt_b_bytes_u16be_at",
    "rt_b_bytes_u32be_at",
    "rt_b_fxmulhi",
    "rt_b_u8_vec_u16_at",
    "rt_b_u8_vec_u32_at",
    "rt_b_u8_vec_u56_at"
  );
}

/// Runtime labels whose result is always a fixnum (the AIR-H `fix` fact): the pure word builtins, plus the wave-3
/// labels of proven kind `fix` (XXH32 and the XXH64 low word, which raise rather than return anything else).
[[nodiscard]] AlVal xa_word_rt_fixres_p(auto rtn) {
  return al_or(
    xa_word_rt_fix_p(rtn),
    [&]() -> AlVal {
      return al_equal(xa_word_rt_kind(rtn), "fix");
    }
  );
}

/// Runtime calls the word lowering emits that never allocate or reach a safepoint: the pure word builtins, the
/// 64-bit bitops, the in-place writability probe of the inline appends, and the hand-assembled AEAD hardware leaves.
[[nodiscard]] AlVal xa_word_rt_nogc_p(auto rtn) {
  return al_or(
    xa_word_rt_fix_p(rtn),
    [&]() -> AlVal {
      return al_or(
        xa_word_rt_bitop_p(rtn),
        [&]() -> AlVal {
          return al_or(
            al_equal(rtn, "rt_b_i64_bit_raw"),
            [&]() -> AlVal {
              return xa_str_in(
                rtn,
                "rt_w1d_strbuf_writable",
                "rt_aead_hw_probe",
                "rt_aead_aes128_ecb_hw",
                "rt_aead_aes_ecb_hw",
                "rt_aead_aes128_cbcmac_hw",
                "rt_aead_aes128_ctr_hw",
                "rt_aead_aes128_gcm_hw",
                "rt_aead_aes256_gcm_hw",
                "rt_aead_chacha20_avx2",
                "rt_aead_chacha20_avx512",
                "rt_aead_aes256_gcm_siv_hw",
                "rt_argon2_fill_block_avx512",
                "rt_argon2_fill_block_avx2",
                "rt_media_hw_probe",
                "rt_crc32_ieee_hw",
                "rt_adler32_hw",
                "rt_r4_byte_op_hw",
                "rt_r4_swizzle4_hw",
                "rt_r4_deinterleave_hw",
                "rt_r4_interleave_hw",
                "rt_r4_macc_u8_hw",
                "rt_r4_resample_h_hw",
                "rt_r4_resample_v16_hw",
                "rt_r5_png_unfilter_hw",
                "rt_r5_media_ext_hw",
                "rt_r5_inflate_hw",
                "rt_r5_color_hw",
                "rt_r5_jdec_hw",
                "rt_r5_jenc_hw",
                "rt_r5_vp8l_xform_hw",
                "rt_r5_idct8x8_hw",
                "rt_r5_fdct8x8_hw",
                "rt_r5_vp8_lpf_hw",
                "rt_b_crc32_ieee_str",
                "rt_b_crc32_ieee_u8_vec",
                "rt_b_adler32_update",
                "rt_b_adler32_combine",
                "rt_ext_bytes_len",
                "rt_ext_bytes_u8_at",
                "rt_ext_bytes_u16_at",
                "rt_ext_bytes_u32_at",
                "rt_ext_bytes_eq",
                "rt_ext_bytes_eq_str_at",
                "rt_ext_bytes_cmp_str_range",
                "rt_ext_bytes_crc32c",
                "rt_ext_bytes_f32_dot_at_u",
                "rt_ext_bytes_f32_l2_at_u",
                "rt_mut_bytes_len",
                "rt_mut_bytes_u8_at",
                "rt_mut_bytes_u16_at",
                "rt_mut_bytes_u32_at",
                "rt_mut_bytes_set_u8",
                "rt_mut_bytes_set_u16",
                "rt_mut_bytes_set_u32",
                "rt_mut_bytes_set_i64",
                "rt_mut_bytes_fill",
                "rt_mut_bytes_copy_from",
                "rt_mut_bytes_swizzle4",
                "rt_mut_bytes_color_conv",
                "rt_mut_bytes_png_unfilter",
                "rt_mut_bytes_yuv420_to_rgba",
                "rt_w1d_val_to_low_u64",
                "rt_b_u64_add_carry",
                "rt_b_u64_sub_borrow",
                "rt_b_u64_eq",
                "rt_b_u64_lt",
                "rt_b_u64_le",
                "rt_b_u64_gt",
                "rt_b_u64_ge"
              );
            }
          );
        }
      );
    }
  );
}

/// Runtime labels of the word builtins, their integer and float appends, the float loads, f64-vec-make, vec-make and
/// AES-ECB, all of fixed arity two (backend ABI descriptors).
[[nodiscard]] AlVal xa_word_rt_arity2_p(auto rtn) {
  return al_or(
    xa_word_rt_fix_p(rtn),
    [&]() -> AlVal {
      return al_or(
        (xa_word_push_rt_width(rtn) > int64_t{0}),
        [&]() -> AlVal {
          return al_or(
            (xa_word_pushf_rt_width(rtn) > int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                xa_word_rt_f64_p(rtn),
                [&]() -> AlVal {
                  return al_or(
                    xa_str_in(
                      rtn,
                      "rt_b_f64_vec_make",
                      "rt_b_vec_make",
                      "rt_b_bytes_aes128_ecb_block",
                      "rt_b_bytes_aes256_ecb_block",
                      "rt_b_bytes_aes128_ecb_decrypt_block",
                      "rt_b_bytes_aes256_ecb_decrypt_block",
                      "rt_b_bytes_hmac_sha1",
                      "rt_b_bytes_hmac_sha256_mac",
                      "rt_b_secret_slot_aes128_ecb",
                      "rt_b_secret_slot_ct_eq",
                      "rt_b_secret_slot_concat",
                      "rt_b_secret_slot_from_ffi",
                      "rt_ext_bytes_u8_at",
                      "rt_ext_bytes_u16_at",
                      "rt_ext_bytes_u32_at",
                      "rt_ext_bytes_i64_at",
                      "rt_ext_bytes_u64_at",
                      "rt_ext_bytes_eq",
                      "rt_mut_bytes_u8_at",
                      "rt_mut_bytes_u16_at",
                      "rt_mut_bytes_u32_at",
                      "rt_mut_bytes_i64_at"
                    ),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(rtn, "rt_keccak4x_hw"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(rtn, "rt_keccak1x_hw"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(rtn, "rt_keccak1x_avx512"),
                                [&]() -> AlVal {
                                  return xa_word_u64_rt2_p(rtn);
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

/// Runtime labels taking exactly one argument for the backend ABI descriptors: the ASCII case maps, the IEEE-754 bit
/// casts, the 64-bit bitops, the inline FBIP ownership probes (AArch64 calls them; x86-64 expands `rt_w1d_in_nursery`
/// and `rt_w1d_vec_writable` inline), the AEAD hardware leaf entrypoints, the SHA-2 builtins and the SHA-512 HW probe.
[[nodiscard]] AlVal xa_word_rt_arity1_p(auto rtn) {
  return al_or(
    xa_word_rt_bits_p(rtn),
    [&]() -> AlVal {
      return al_or(
        xa_word_rt_bitop_p(rtn),
        [&]() -> AlVal {
          return al_or(
            al_equal(rtn, "rt_b_i64_bit_raw"),
            [&]() -> AlVal {
              return al_or(
                xa_str_in(
                  rtn,
                  "rt_b_bytes_ascii_upcase",
                  "rt_b_bytes_ascii_downcase",
                  "rt_b_list_to_vec",
                  "rt_w1d_strbuf_writable",
                  "rt_w1d_vec_writable",
                  "rt_w1d_in_nursery",
                  "rt_aead_hw_probe",
                  "rt_aead_aes128_ecb_hw",
                  "rt_aead_aes_ecb_hw",
                  "rt_aead_aes128_cbcmac_hw",
                  "rt_aead_aes128_ctr_hw",
                  "rt_aead_aes128_gcm_hw",
                  "rt_aead_aes256_gcm_hw",
                  "rt_aead_chacha20_avx2",
                  "rt_aead_chacha20_avx512",
                  "rt_aead_aes256_gcm_siv_hw",
                  "rt_b_bytes_keccak_f1600",
                  "rt_b_bytes_sha512",
                  "rt_b_bytes_sha384",
                  "rt_b_bytes_sha1",
                  "rt_b_bytes_hmac_sha256_init",
                  "rt_b_bytes_sha256_midstate",
                  "rt_sha512_hw_probe",
                  "rt_b_bytes_keccak_f1600_4x",
                  "rt_pqc_hw_probe",
                  "rt_media_hw_probe",
                  "rt_ext_bytes_from_str",
                  "rt_ext_bytes_len",
                  "rt_ffi_ext_bytes_wrap",
                  "rt_mut_bytes_p",
                  "rt_mut_bytes_len",
                  "rt_b_secret_slot_from_bytes",
                  "rt_b_secret_slot_random",
                  "rt_b_secret_slot_len",
                  "rt_b_secret_slot_live_p",
                  "rt_b_secret_slot_wipe",
                  "rt_w1d_val_to_low_u64",
                  "rt_w1d_u64_to_val",
                  "rt_w1d_i64_to_val"
                ),
                [&]() -> AlVal {
                  return xa_word_u64_rt1_p(rtn);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// The `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc` runtime labels: the copying `rt_b_` forms and the in-place `rt_fbip_`
/// forms, each returning an i64-vec or raising.
[[nodiscard]] AlVal xa_word_ntt_rt_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_i64_vec_ntt",
    "rt_fbip_i64_vec_ntt",
    "rt_b_i64_vec_pqmul",
    "rt_fbip_i64_vec_pqmul",
    "rt_b_i64_vec_ecc",
    "rt_fbip_i64_vec_ecc"
  );
}

/// Runtime labels taking exactly three arguments for the backend ABI descriptors: Keccak absorb, BLAKE2b, modexp,
/// SecretSlot HMAC/IV12, Adler-32 combine, and u8-vec LE word stores.
[[nodiscard]] AlVal xa_word_rt_arity3_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_bytes_keccak_absorb",
    "rt_b_bytes_blake2b",
    "rt_b_bytes_modexp_ct",
    "rt_b_adler32_combine",
    "rt_b_bytes_aes128_cbc_mac",
    "rt_b_bytes_aes128_ctr32be",
    "rt_b_secret_slot_hmac_into",
    "rt_b_secret_slot_hkdf_iv12",
    "rt_b_secret_slot_slice",
    "rt_b_u8_vec_set_u16",
    "rt_fbip_u8_vec_set_u16",
    "rt_b_u8_vec_set_u32",
    "rt_fbip_u8_vec_set_u32",
    "rt_b_u8_vec_set_u56",
    "rt_fbip_u8_vec_set_u56",
    "rt_ext_bytes_slice",
    "rt_ext_bytes_to_str",
    "rt_ext_bytes_eq_str_at",
    "rt_mut_bytes_set_u8",
    "rt_mut_bytes_set_u16",
    "rt_mut_bytes_set_u32",
    "rt_mut_bytes_set_i64"
  );
}

/// Runtime labels taking exactly five arguments for the backend ABI descriptors: parameterized BLAKE2b, SecretSlot AEAD,
/// u8-vec-copy, and R4 5-arg hardware leaves.
[[nodiscard]] AlVal xa_word_rt_arity5_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_bytes_blake2b_param",
    "rt_b_bytes_sha256_from_midstate",
    "rt_b_secret_slot_aead_seal",
    "rt_b_secret_slot_aead_open",
    "rt_b_secret_slot_tls13_seal",
    "rt_b_u8_vec_copy",
    "rt_fbip_u8_vec_copy",
    "rt_b_u8_vec_eq_range",
    "rt_keccak1x_absorb_avx512",
    "rt_r4_swizzle4_hw",
    "rt_r4_macc_u8_hw",
    "rt_r5_png_unfilter_hw",
    "rt_r5_media_ext_hw",
    "rt_r5_inflate_hw",
    "rt_r5_color_hw",
    "rt_r5_jdec_hw",
    "rt_r5_jenc_hw",
    "rt_b_i32_vec_jpeg_idct8x8",
    "rt_fbip_i32_vec_jpeg_idct8x8",
    "rt_mut_bytes_copy_from"
  );
}

/// Runtime labels taking exactly six arguments for the backend ABI descriptors: R4/R5 6-arg builtins and HW leaves.
[[nodiscard]] AlVal xa_word_rt_arity6_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_u8_vec_lut256",
    "rt_fbip_u8_vec_lut256",
    "rt_b_u8_vec_swizzle4",
    "rt_fbip_u8_vec_swizzle4",
    "rt_r4_byte_op_hw",
    "rt_r4_deinterleave_hw",
    "rt_r4_interleave_hw",
    "rt_r4_resample_h_hw",
    "rt_r4_resample_v16_hw",
    "rt_r5_fdct8x8_hw",
    "rt_b_i32_vec_vp8l_xform",
    "rt_fbip_i32_vec_vp8l_xform",
    "rt_b_u8_vec_vp8_lpf",
    "rt_fbip_u8_vec_vp8_lpf",
    "rt_mut_bytes_swizzle4"
  );
}

/// Runtime labels taking exactly seven arguments for the backend ABI descriptors: R4/R5 7-arg builtins.
[[nodiscard]] AlVal xa_word_rt_arity7_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_u8_vec_deinterleave",
    "rt_fbip_u8_vec_deinterleave",
    "rt_b_u8_vec_interleave",
    "rt_fbip_u8_vec_interleave",
    "rt_b_i32_vec_argon2_fill_block",
    "rt_fbip_i32_vec_argon2_fill_block",
    "rt_b_i64_vec_jpeg_fdct8x8",
    "rt_fbip_i64_vec_jpeg_fdct8x8"
  );
}

/// Runtime labels taking exactly eight arguments for the backend ABI descriptors: R4 8-arg builtins.
[[nodiscard]] AlVal xa_word_rt_arity8_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_u8_vec_byte_op",
    "rt_fbip_u8_vec_byte_op",
    "rt_b_u8_vec_macc_u8",
    "rt_fbip_u8_vec_macc_u8",
    "rt_b_u8_vec_resample_h",
    "rt_fbip_u8_vec_resample_h",
    "rt_b_u8_vec_resample_v16",
    "rt_fbip_u8_vec_resample_v16"
  );
}

/// Runtime labels taking exactly four arguments for the backend ABI descriptors: the range hashes, AEAD seal/open, the
/// Keccak sponge, the NTT, the SHA-512 hardware compressor, IEEE CRC-32 / Adler-32 checksums, and u8-vec-fill.
[[nodiscard]] AlVal xa_word_rt_arity4_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_bytes_xxh32",
    "rt_b_bytes_xxh64",
    "rt_b_bytes_xxh64_low",
    "rt_b_bytes_aes128_gcm_seal",
    "rt_b_bytes_aes128_gcm_open",
    "rt_b_bytes_aes256_gcm_seal",
    "rt_b_bytes_aes256_gcm_open",
    "rt_b_bytes_aes128_gcm_seal_iv",
    "rt_b_bytes_aes128_gcm_open_iv",
    "rt_b_bytes_aes256_gcm_seal_iv",
    "rt_b_bytes_aes256_gcm_open_iv",
    "rt_b_bytes_chacha20_poly1305_seal",
    "rt_b_bytes_chacha20_poly1305_open",
    "rt_b_bytes_aes256_gcm_siv_seal",
    "rt_b_bytes_aes256_gcm_siv_open",
    "rt_ext_bytes_crc32c",
    "rt_ext_bytes_cmp_str_range",
    "rt_ext_bytes_f32_dot_at",
    "rt_ext_bytes_f32_l2_at",
    "rt_ext_bytes_f32_dot_at_u",
    "rt_ext_bytes_f32_l2_at_u",
    "rt_b_secret_slot_hkdf_expand",
    "rt_b_secret_slot_tls13_open",
    "rt_b_bytes_keccak_sponge",
    "rt_b_i64_vec_ntt",
    "rt_fbip_i64_vec_ntt",
    "rt_sha512_blocks_hw",
    "rt_sha512_blocks_avx512",
    "rt_argon2_fill_block_avx512",
    "rt_argon2_fill_block_avx2",
    "rt_b_bytes_keccak_xof4x",
    "rt_b_bytes_sha256_slice",
    "rt_ntt_avx2",
    "rt_b_i64_vec_pqmul",
    "rt_fbip_i64_vec_pqmul",
    "rt_b_i64_vec_ecc",
    "rt_fbip_i64_vec_ecc",
    "rt_b_crc32_ieee_str",
    "rt_b_crc32_ieee_u8_vec",
    "rt_crc32_ieee_hw",
    "rt_b_adler32_update",
    "rt_adler32_hw",
    "rt_b_u8_vec_fill",
    "rt_fbip_u8_vec_fill",
    "rt_mut_bytes_fill",
    "rt_r5_vp8l_xform_hw",
    "rt_r5_idct8x8_hw",
    "rt_r5_vp8_lpf_hw"
  );
}

/// Runtime labels taking exactly nine arguments: R5 per-codec entrypoints and `mut-bytes` 9-arg pixel kernels.
[[nodiscard]] AlVal xa_word_rt_arity9_p(auto rtn) {
  return al_and(
    al_is_str(rtn),
    [&]() -> AlVal {
      return (al_string_eq_at(rtn, int64_t{0}, "rt_b_r5_") ||
        al_string_eq_at(rtn, int64_t{0}, "rt_fbip_r5_") ||
        al_equal(rtn, "rt_mut_bytes_color_conv") ||
        al_equal(rtn, "rt_mut_bytes_png_unfilter") ||
        al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba"));
    }
  );
}

/// True when both backend kits give runtime label `rtn` the fixed arity `n`.
[[nodiscard]] AlVal xa_word_abi_arity_ok_p(auto rtn, auto n) {
  return ((xa_be_x64_rt_fixed_arity_1(rtn) == n) && (xa_be_a64_rt_fixed_arity_1(rtn) == n));
}

/// Backend ABI regression check run by xa-be-x64-selftest: both kits give the range hashes arity 4, the float
/// appends arity 2 and the IEEE-754 bit casts arity 1; raises on any mismatch.
[[nodiscard]] AlVal xa_word_abi_selftest() {
  if (al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh32", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64_low", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_strbuf_push_f64", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_strbuf_push_f32", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_f64_to_bits", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bits_to_f64", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_popcnt", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_ctz", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_clz", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_bit_raw", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b_param", int64_t{5})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha1", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha1", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_init", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_mac", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_midstate", int64_t{1})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_from_midstate", int64_t{5})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_slice", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_modexp_ct", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_str", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_u8_vec", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_adler32_update", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_adler32_combine", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u16_at", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u32_at", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u56_at", int64_t{2})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u16", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u16", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u32", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u32", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u56", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u56", int64_t{3})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_copy", int64_t{5})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_copy", int64_t{5})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_fill", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_fill", int64_t{4})) &&
    al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_eq_range", int64_t{5}))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: word builtin runtime arity regression (range hashes 4, float appends 2, bit casts 1)"));
  }
}

/// Byte width of an append routine (`rt_b_` or `rt_fbip_strbuf_push_uN`), or 0 for any other label.
[[nodiscard]] AlVal xa_word_push_rt_width(auto rtn) {
  if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16"))) {
    return int64_t{2};
  } else if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32"))) {
    return int64_t{4};
  } else if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56"))) {
    return int64_t{7};
  } else if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64"))) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Byte width of a float append routine (`rt_b_` or `rt_fbip_strbuf_push_f64` / `_f32`), or 0 for any other label.
[[nodiscard]] AlVal xa_word_pushf_rt_width(auto rtn) {
  if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64"))) {
    return int64_t{8};
  } else if (al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32"))) {
    return int64_t{4};
  } else {
    return int64_t{0};
  }
}

/// Byte width of an inline u8-vec little-endian word load (`rt_b_u8_vec_u{16,32,56}_at`), or 0.
[[nodiscard]] AlVal xa_word_u8load_width(auto rtn) {
  if (al_equal(rtn, "rt_b_u8_vec_u16_at")) {
    return int64_t{2};
  } else if (al_equal(rtn, "rt_b_u8_vec_u32_at")) {
    return int64_t{4};
  } else if (al_equal(rtn, "rt_b_u8_vec_u56_at")) {
    return int64_t{7};
  } else {
    return int64_t{0};
  }
}

/// Byte width of an affine inline u8-vec little-endian word store (`rt_fbip_u8_vec_set_u{16,32,56}`), or 0.
[[nodiscard]] AlVal xa_word_u8set_width(auto rtn) {
  if (al_equal(rtn, "rt_fbip_u8_vec_set_u16")) {
    return int64_t{2};
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u32")) {
    return int64_t{4};
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u56")) {
    return int64_t{7};
  } else {
    return int64_t{0};
  }
}

/// Load kind of a string word read routine for xa-air-h2l-emit-str-word, or nil for any other label. The 64-bit
/// loads (`i64s` signed, `u64` unsigned) return a BigInt for a word outside the fixnum range.
[[nodiscard]] AlVal xa_word_load_rt_kind(auto rtn) {
  if (al_equal(rtn, "rt_b_bytes_u32_at")) {
    return "i32";
  } else if (al_equal(rtn, "rt_b_bytes_u16_at")) {
    return "i16";
  } else if (al_equal(rtn, "rt_b_bytes_u56_at")) {
    return "u56";
  } else if (al_equal(rtn, "rt_b_bytes_u16be_at")) {
    return "be16";
  } else if (al_equal(rtn, "rt_b_bytes_u32be_at")) {
    return "be32";
  } else if (al_equal(rtn, "rt_b_bytes_i64_at")) {
    return "i64s";
  } else if (al_equal(rtn, "rt_b_bytes_u64_at")) {
    return "u64";
  } else {
    return nullptr;
  }
}

/// Selects the word builtin `call.rt` sites lowered inline by xa-air-h2l-word-emit: a word load on a proven string,
/// a u8-vec LE word load, an affine integer or float append (`rt_fbip_strbuf_push_uN`, `_f64`, `_f32`) and `fxmulhi`,
/// each with two tagged `val` arguments.
[[nodiscard]] AlVal xa_air_h2l_word_p(auto cname, auto args, auto orig_args, auto ak1, auto kmap, auto valtbl, auto dst) {
  return al_and(
    (xa_list_len(args) == int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                if (!al_is_null(xa_word_load_rt_kind(cname))) {
                  return xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "string");
                } else if (xa_word_u8load_width(cname) > int64_t{0}) {
                  return ((!al_is_null(dst)) && al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")));
                } else if (al_equal(cname, "rt_b_fxmulhi")) {
                  return (!al_is_null(dst));
                } else if (xa_word_push_rt_width(cname) > int64_t{0}) {
                  return (al_string_eq_at(cname, int64_t{0}, "rt_fbip_") &&
                    (!al_is_null(dst)) &&
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")));
                } else if (xa_word_pushf_rt_width(cname) > int64_t{0}) {
                  return xa_air_h2l_word_pushf_p(cname, args, valtbl, dst);
                } else {
                  return nullptr;
                }
              }();
            }
          );
        }
      );
    }
  );
}

/// Selects the affine float appends lowered inline (`rt_fbip_strbuf_push_f64` / `_f32` on a named builder, with two
/// tagged arguments and a destination). The H-to-L box-elision scan applies the same test, since such a site reads
/// its value from `f64-unbox-map` when the producer's box was elided.
[[nodiscard]] AlVal xa_air_h2l_word_pushf_p(auto cname, auto args, auto valtbl, auto dst) {
  return (al_string_eq_at(cname, int64_t{0}, "rt_fbip_") &&
    (xa_word_pushf_rt_width(cname) > int64_t{0}) &&
    (xa_list_len(args) == int64_t{3}) &&
    (!al_is_null(dst)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"));
}

/// Lowers a call accepted by xa-air-h2l-word-p. A constant or proven-fixnum operand drops its tag check.
[[nodiscard]] AlVal xa_air_h2l_word_emit(auto cname, auto args, auto orig_args, auto ak1, auto ak2, auto kmap, auto valtbl, auto blocks, auto dst, auto st) {
  const auto a1 = al_nth(int64_t{1}, args);
  const auto a2 = al_nth(int64_t{2}, args);
  const auto c2 = xa_air_h2l_const_fixnum(a2, valtbl, blocks);
  const auto kf2 = al_or(
    al_equal(ak2, "fix"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_op_is_kind_p(a2, kmap, "fix"),
        [&]() -> AlVal {
          return xa_air_h2l_op_known_fix_p(a2, valtbl, blocks);
        }
      );
    }
  );
  const auto lk = xa_word_load_rt_kind(cname);
  const auto u8w = xa_word_u8load_width(cname);
  if (!al_is_null(lk)) {
    const auto ck = xa_air_h2l_const_nonneg_idx(a2, nullptr, c2, int64_t{268435450});
    return xa_air_h2l_emit_str_word(a1, a2, nullptr, true, kf2, ck, lk, cname, dst, st);
  } else if (u8w > int64_t{0}) {
    const auto ck = xa_air_h2l_const_nonneg_idx(a2, nullptr, c2, int64_t{268435450});
    const auto kv = xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "u8-vec");
    return xa_air_h2l_word_emit_u8load(a1, a2, kv, kf2, ck, u8w, cname, dst, st);
  } else if (al_equal(cname, "rt_b_fxmulhi")) {
    const auto c1 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
    return xa_air_h2l_word_emit_mulhi(
      a1,
      a2,
      al_or(
        (!al_is_null(c1)),
        [&]() -> AlVal {
          return xa_air_h2l_arg_fix_p(int64_t{1}, ak1, orig_args, args, kmap, valtbl, blocks);
        }
      ),
      al_or((!al_is_null(c2)), [&]() -> AlVal { return kf2; }),
      c1,
      c2,
      dst,
      st
    );
  } else if (xa_word_pushf_rt_width(cname) > int64_t{0}) {
    return xa_air_h2l_word_emit_push(
      args,
      xa_word_pushf_rt_width(cname),
      xa_air_h2l_arg_kind_p(int64_t{2}, ak2, orig_args, args, kmap, "f64"),
      true,
      xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "strbuf"),
      dst,
      st
    );
  } else {
    return xa_air_h2l_word_emit_push(
      args,
      xa_word_push_rt_width(cname),
      kf2,
      nullptr,
      xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "strbuf"),
      dst,
      st
    );
  }
}

/// `fxmulhi`: the signed high word of the tagged product is floor(a * b / 2^58); doubling it and clearing the low
/// three bits gives the tagged floor(a * b / 2^60), wrapping only for a = b = -2^60. The final `and -8` (not the
/// equal `(H & -4) << 1`) lets alien-ir-verify prove a tagged fixnum live across safepoints. Non-fixnums trap.
[[nodiscard]] AlVal xa_air_h2l_word_emit_mulhi(auto a_op, auto b_op, auto a_fix, auto b_fix, auto a_const, auto b_const, auto dst, auto st) {
  const auto gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st);
  const auto hr = xa_air_h2l_emit_fresh(
    "i64",
    "l.mulh",
    al_list(al_nth(int64_t{0}, gr), al_nth(int64_t{1}, gr)),
    al_nth(int64_t{2}, gr)
  );
  const auto sr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{1})),
    al_tail(hr)
  );
  const auto mr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(sr)), al_list(al_sym("imm-i"), int64_t{-8})),
    al_tail(sr)
  );
  return xa_air_h2l_emit_dst(
    dst,
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(mr))),
    al_list(al_list("tag0", true)),
    al_tail(mr)
  );
}

/// Continue in a fresh block when the `b1` comparison `cmp` holds, else branch to `fail`.
[[nodiscard]] AlVal xa_air_h2l_word_guard(auto cmp, auto args, auto fail, auto src, auto st) {
  const auto test = xa_air_h2l_emit_fresh("b1", cmp, args, st);
  const auto next = xa_air_h2l_fresh_blk(al_tail(test));
  [[maybe_unused]] const auto _x_th_1 = al_tail(next);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(test), al_head(next), nullptr, fail, nullptr, src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(al_head(next), nullptr, nullptr, _x_th_2);
}

/// In-place ownership guard of the inline FBIP fast paths for a tagged heap object `v-op` (a string builder; the
/// packed-vector setters emit the same probe): `rt_w1d_vec_writable` on its base address, the nursery or current
/// arena, or old space outside arenas and the sandbox, exactly the test the runtime FBIP routines and
/// `rt_w1d_strbuf_writable` apply, so large builders stay inline (x86-64 expands the probe without a call). Returns
/// the state in the block where `v-op` may be updated in place; a frozen, arena-foreign or sandboxed object
/// branches to `fail`.
[[nodiscard]] AlVal xa_air_h2l_word_owner_guard(auto v_op, auto fail, auto src, auto st) {
  const auto vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(v_op), st);
  const auto obj = xa_air_h2l_emit_fresh(
    "i64",
    "l.sub",
    al_list(al_list(al_sym("var"), al_head(vw)), al_list(al_sym("imm-i"), int64_t{5})),
    al_tail(vw)
  );
  const auto own = xa_air_h2l_emit_fresh(
    "i64",
    "call.rt",
    al_list(
      al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"),
      al_list(al_sym("var"), al_head(obj))
    ),
    al_tail(obj)
  );
  return xa_air_h2l_word_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(own)), al_list(al_sym("imm-i"), int64_t{0})),
    fail,
    src,
    al_tail(own)
  );
}

/// Store the low `k` bytes of raw word `raw` at the builder's length `n`: one exact-width store for 2, 4 or 8 bytes,
/// one 8-byte store for 7 (the guard reserved 8 bytes; the extra byte lies past the new length and is never read).
[[nodiscard]] AlVal xa_air_h2l_word_push_store(auto sb_op, auto n_op, auto raw_op, auto k, auto st) {
  const auto sty = [&]() -> AlVal {
    if (k == int64_t{2}) {
      return "i16";
    } else if (k == int64_t{4}) {
      return "i32";
    } else {
      return "i64";
    }
  }();
  const auto vr = [&]() -> AlVal {
    if (al_equal(sty, "i64")) {
      return al_cons(raw_op, st);
    } else {
      const auto tr = xa_air_h2l_emit_fresh(
        sty,
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), sty), raw_op),
        st
      );
      return al_cons(al_list(al_sym("var"), al_head(tr)), al_tail(tr));
    }
  }();
  return xa_air_h2l_emit_facts(
    nullptr,
    "l.storex",
    al_list(
      al_list(al_sym("imm-type"), sty),
      sb_op,
      n_op,
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{19}),
      al_head(vr)
    ),
    nullptr,
    nullptr,
    al_tail(vr)
  );
}

/// Inline an affine strbuf integer or float append into a writable builder with room for the store
/// (xa-air-h2l-word-owner-guard: the nursery or current arena, or old space outside arenas, so large builders stay
/// inline): length and capacity loads, the store and a length bump. Sandbox mode 2, a non-builder, a frozen or short
/// builder and a value outside the inline case (a non-fixnum for the integer appends, BigInts included; anything but
/// an f64 for the float appends, integers included) branch to the cold `rt_fbip_strbuf_push_*` routine, which owns
/// those cases. `kf` proves the value a fixnum (integer) or an f64 (`float`), and `ksb` the builder (its tag and
/// subtag guards are skipped). The value check comes first, so the sandbox check heads the checks the writable-flag
/// pass (xa-air-opt-pwf-fn) elides.
[[nodiscard]] AlVal xa_air_h2l_word_emit_push(auto args, auto k, auto kf, auto float_, auto ksb, auto dst, auto st) {
  const auto sb_op = al_nth(int64_t{1}, args);
  const auto x_op = al_nth(int64_t{2}, args);
  const auto uv = al_if(al_truthy(float_), [&]() { return xa_air_h2l_lookup_unboxed_f64(x_op, st); }, [&]() { return nullptr; });
  const auto u64v = al_if(((!al_truthy(float_)) && (k == int64_t{8})), [&]() { return xa_word_u64_lookup(x_op, st); }, [&]() { return nullptr; });
  const auto src = xa_air_h2l_st_src(st);
  const auto slow = xa_air_h2l_fresh_blk(st);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto xr = al_if((!al_is_null(u64v)), [&]() { return al_cons(u64v, al_tail(join)); }, [&]() { return xa_air_h2l_word_push_val(x_op, float_, kf, fail, src, al_tail(join)); });
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(xr)
  );
  const auto s0 = xa_air_h2l_word_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    fail,
    src,
    al_tail(sbm)
  );
  const auto s1 = al_if(al_truthy(ksb), [&]() { return s0; }, [&]() { return xa_air_h2l_emit_subtag_guard(sb_op, int64_t{208}, fail, src, s0); });
  const auto s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s1);
  const auto nr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), sb_op, al_list(al_sym("imm-i"), int64_t{3})),
    s3
  );
  const auto capr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      sb_op,
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    al_tail(nr)
  );
  const auto endr = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(
      al_list(al_sym("var"), al_head(nr)),
      al_list(
        al_sym("imm-i"),
        al_if((k == int64_t{7}), [&]() { return int64_t{8}; }, [&]() { return k; })
      )
    ),
    al_tail(capr)
  );
  const auto s4 = xa_air_h2l_word_guard(
    "l.ule",
    al_list(al_list(al_sym("var"), al_head(endr)), al_list(al_sym("var"), al_head(capr))),
    fail,
    src,
    al_tail(endr)
  );
  const auto rw = [&]() -> AlVal {
    if (!al_is_null(u64v)) {
      return al_cons(al_list(al_sym("var"), u64v), s4);
    } else {
      return xa_air_h2l_word_push_raw(
        x_op,
        al_if(al_truthy(float_), [&]() { return k; }, [&]() { return int64_t{0}; }),
        al_head(xr),
        s4
      );
    }
  }();
  const auto s5 = xa_air_h2l_word_push_store(
    sb_op,
    al_list(al_sym("var"), al_head(nr)),
    al_head(rw),
    k,
    al_tail(rw)
  );
  const auto n1 = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(nr)), al_list(al_sym("imm-i"), k)),
    s5
  );
  const auto s6 = xa_air_h2l_emit_facts(
    nullptr,
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      sb_op,
      al_list(al_sym("imm-i"), int64_t{3}),
      al_list(al_sym("var"), al_head(n1))
    ),
    nullptr,
    nullptr,
    al_tail(n1)
  );
  const auto s7 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(xa_air_v_op_arg1(sb_op)), src),
    s6
  );
  const auto s8 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s7);
  const auto ret = xa_air_h2l_word_push_cold(args, uv, u64v, s8);
  const auto s9 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s9);
}

/// Value check of an inline append, as `(f64-var . state)`: the fixnum tag guard of an integer append (skipped when
/// `kf` proves it; no f64), or the unboxed f64 of a float append (the elided box's value, a proven f64's payload or a
/// checked f64 box; anything else, an integer included, branches to `fail`).
[[nodiscard]] AlVal xa_air_h2l_word_push_val(auto x_op, auto float_, auto kf, auto fail, auto src, auto st) {
  if (al_truthy(float_)) {
    return xa_air_h2l_unbox_f64_chk(x_op, kf, fail, src, st);
  } else if (al_truthy(kf)) {
    return al_cons(nullptr, st);
  } else {
    return al_cons(nullptr, xa_air_h2l_emit_fix_guard(x_op, fail, src, st));
  }
}

/// Raw little-endian word an inline append stores, as `(operand . state)`: the untagged fixnum `x-op` (`fk` 0), the
/// bits of the f64 `fv` (`fk` 8), or the zero-extended bits of its single rounding (`fk` 4, like f32-vec-set).
[[nodiscard]] AlVal xa_air_h2l_word_push_raw(auto x_op, auto fk, auto fv, auto st) {
  if (fk == int64_t{8}) {
    const auto b = xa_air_h2l_emit_fresh(
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), fv)),
      st
    );
    return al_cons(al_list(al_sym("var"), al_head(b)), al_tail(b));
  } else if (fk == int64_t{4}) {
    const auto c = xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", al_list(al_list(al_sym("var"), fv)), st);
    const auto b = xa_air_h2l_emit_fresh(
      "i32",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), al_head(c))),
      al_tail(c)
    );
    const auto z = xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(b))),
      al_tail(b)
    );
    return al_cons(al_list(al_sym("var"), al_head(z)), al_tail(z));
  } else {
    const auto xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto raw = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(xw)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(xw)
    );
    return al_cons(al_list(al_sym("var"), al_head(raw)), al_tail(raw));
  }
}

/// Cold call of an inline append: the original runtime call, re-boxing an elided f64 or u64 operand when needed.
[[nodiscard]] AlVal xa_air_h2l_word_push_cold(auto args, auto uv, auto u64v, auto st) {
  if (!al_is_null(uv)) {
    const auto bx = xa_air_h2l_box_f64_to(uv, nullptr, nullptr, nullptr, st);
    return xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        al_list(al_sym("var"), al_head(bx))
      ),
      al_tail(bx)
    );
  } else if (!al_is_null(u64v)) {
    const auto bx = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_w1d_u64_to_val"), al_list(al_sym("var"), u64v)),
      st
    );
    return xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        al_list(al_sym("var"), al_head(bx))
      ),
      al_tail(bx)
    );
  } else {
    return xa_air_h2l_emit_fresh("val", "call.rt", args, st);
  }
}

/// Bytes spanned by a string word load kind (see xa-air-h2l-emit-str-word).
[[nodiscard]] AlVal xa_air_h2l_word_span(auto ty) {
  if (al_equal(ty, "i8")) {
    return int64_t{1};
  } else if (al_truthy(xa_str_in(ty, "i16", "be16"))) {
    return int64_t{2};
  } else if (al_equal(ty, "u56")) {
    return int64_t{7};
  } else if (al_truthy(xa_str_in(ty, "i64s", "u64"))) {
    return int64_t{8};
  } else {
    return int64_t{4};
  }
}

/// `(memory-type . payload-displacement)` of a string word load kind. The payload starts at +14 from the tagged
/// pointer; `be16` reads the 32-bit word ending at offset + 2 and `u56` the 64-bit word ending at offset + 7, so
/// neither touches a byte past the string (both stay inside the length word at offset 0).
[[nodiscard]] AlVal xa_air_h2l_word_mem(auto ty) {
  if (al_equal(ty, "u56")) {
    return al_cons("i64", int64_t{13});
  } else if (al_equal(ty, "be16")) {
    return al_cons("i32", int64_t{12});
  } else if (al_equal(ty, "be32")) {
    return al_cons("i32", int64_t{14});
  } else if (al_truthy(xa_str_in(ty, "i64s", "u64"))) {
    return al_cons("i64", int64_t{14});
  } else {
    return al_cons(ty, int64_t{14});
  }
}

/// Turn the loaded `mty` word `wv` into the zero-extended unsigned value of load kind `ty` (the 64-bit kinds keep
/// the whole word): `(var . state)`.
[[nodiscard]] AlVal xa_air_h2l_word_value(auto ty, auto mty, auto wv, auto st) {
  if (al_truthy(xa_str_in(ty, "i64s", "u64"))) {
    return al_cons(wv, st);
  } else if (al_equal(ty, "u56")) {
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{8})),
      st
    );
  } else if (al_truthy(xa_str_in(ty, "be16", "be32"))) {
    const auto sw = xa_air_h2l_emit_fresh(mty, "l.bswap", al_list(al_list(al_sym("var"), wv)), st);
    const auto zr = xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(sw))),
      al_tail(sw)
    );
    if (al_equal(ty, "be32")) {
      return zr;
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{65535})),
        al_tail(zr)
      );
    }
  } else {
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), wv)),
      st
    );
  }
}

/// Emit the string tag and fixnum index checks of a word load (each skipped when proven) and return the state
/// positioned in the block where both passed; a failed check branches to `sblk`.
[[nodiscard]] AlVal xa_air_h2l_word_str_guards(auto s_op, auto idx_op, auto known_str, auto idx_known, auto sblk, auto src, auto st1) {
  if (al_truthy(known_str) && al_truthy(idx_known)) {
    return st1;
  } else if (al_truthy(known_str)) {
    const auto brl = xa_air_h2l_fresh_blk(st1);
    const auto lblk = al_head(brl);
    const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), al_tail(brl));
    const auto itr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wir)
    );
    const auto ifr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(itr)
    );
    const auto s0 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ifr), lblk, nullptr, sblk, nullptr, src),
      al_tail(ifr)
    );
    return xa_air_h2l_open_blk(lblk, nullptr, nullptr, s0);
  } else {
    const auto brl = xa_air_h2l_fresh_blk(st1);
    const auto lblk = al_head(brl);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(s_op), al_tail(brl));
    const auto tgr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto i2r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{2})),
      al_tail(tgr)
    );
    const auto s0 = [&]() -> AlVal {
      if (al_truthy(idx_known)) {
        return xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(i2r), lblk, nullptr, sblk, nullptr, src),
          al_tail(i2r)
        );
      } else {
        const auto brix = xa_air_h2l_fresh_blk(al_tail(i2r));
        const auto ixblk = al_head(brix);
        const auto s0a = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(i2r), ixblk, nullptr, sblk, nullptr, src),
          al_tail(brix)
        );
        const auto s0b = xa_air_h2l_open_blk(ixblk, nullptr, nullptr, s0a);
        const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), s0b);
        const auto itr = xa_air_h2l_emit_fresh(
          "i64",
          "l.and",
          al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{7})),
          al_tail(wir)
        );
        const auto ifr = xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), al_head(itr)), al_list(al_sym("imm-i"), int64_t{0})),
          al_tail(itr)
        );
        return xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(ifr), lblk, nullptr, sblk, nullptr, src),
          al_tail(ifr)
        );
      }
    }();
    return xa_air_h2l_open_blk(lblk, nullptr, nullptr, s0);
  }
}

/// The 64-bit loads keep only fixnum-range words inline, `raw` being the loaded word and `sh` its tagged shift:
/// `i64s` when shifting the tag back out restores the signed word, `u64` when the top four bits are clear. Any other
/// word branches to `sblk`, whose runtime call boxes the exact BigInt. Every narrower kind fits and passes `st` on.
[[nodiscard]] AlVal xa_air_h2l_word_fix_check(auto ty, auto raw, auto sh, auto sblk, auto src, auto st) {
  if (al_equal(ty, "i64s")) {
    const auto back = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), sh), al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
    return xa_air_h2l_word_guard(
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(back)), al_list(al_sym("var"), raw)),
      sblk,
      src,
      al_tail(back)
    );
  } else if (al_equal(ty, "u64")) {
    const auto top = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), raw), al_list(al_sym("imm-i"), int64_t{60})),
      st
    );
    return xa_air_h2l_word_guard(
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(top)), al_list(al_sym("imm-i"), int64_t{0})),
      sblk,
      src,
      al_tail(top)
    );
  } else {
    return st;
  }
}

/// Checked inline string read (`ty` "i8" for `byte`/`char-code-at`, else a word load) into a fixnum `dst`: a bad index
/// reaches the shared `bounds` trap and a failed guard re-runs `rtn`, so the hot path keeps no call and no join (a
/// 64-bit word outside the fixnum range joins from a cold `rtn` call that returns the exact BigInt).
[[nodiscard]] AlVal xa_air_h2l_emit_str_word(auto s_op, auto idx_op, auto is_i64_idx, auto known_str, auto known_fix_idx, auto const_k, auto ty, auto rtn, auto dst, auto st) {
  const auto has_const_k = (!al_is_null(const_k));
  const auto span = xa_air_h2l_word_span(ty);
  const auto mem = xa_air_h2l_word_mem(ty);
  const auto idx_known = al_or(
    is_i64_idx,
    [&]() -> AlVal {
      return al_or(known_fix_idx, [&]() -> AlVal { return has_const_k; });
    }
  );
  if ((span == int64_t{1}) &&
    al_truthy(known_str) &&
    al_truthy(idx_known) &&
    (!al_truthy(is_i64_idx)) &&
    al_truthy(xa_air_h2l_vs_inb_p(dst, st))) {
    const auto uir = xa_air_h2l_word_raw_idx(idx_op, nullptr, const_k, st);
    const auto b8r = [&]() -> AlVal {
      if (al_truthy(has_const_k)) {
        return xa_air_h2l_emit_fresh(
          al_head(mem),
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), al_head(mem)),
            s_op,
            al_list(al_sym("imm-i"), (al_tail(mem) + const_k))
          ),
          al_tail(uir)
        );
      } else {
        return xa_air_h2l_emit_fresh(
          al_head(mem),
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), al_head(mem)),
            s_op,
            al_head(uir),
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), al_tail(mem))
          ),
          al_tail(uir)
        );
      }
    }();
    const auto zr = xa_air_h2l_word_value(ty, al_head(mem), al_head(b8r), al_tail(b8r));
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(zr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brg = xa_air_h2l_fresh_blk(st);
    const auto brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, al_tail(brg));
    const auto st4 = xa_air_h2l_word_str_guards(
      s_op,
      idx_op,
      known_str,
      idx_known,
      al_head(brg),
      src,
      al_tail(brt)
    );
    const auto uir = xa_air_h2l_word_raw_idx(idx_op, is_i64_idx, const_k, st4);
    const auto lr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), s_op, al_list(al_sym("imm-i"), int64_t{6})),
      al_tail(uir)
    );
    const auto cr = xa_air_h2l_word_bounds_tr(
      al_head(uir),
      al_head(lr),
      span,
      ((span == int64_t{1}) && (!al_truthy(has_const_k))),
      al_head(brt),
      src,
      al_tail(lr)
    );
    const auto st5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(al_tail(cr));
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_finish_local_trap_blk("bounds", al_head(brt), src, _x_th_1);
      return xa_air_h2l_word_guard_trap(
        al_and(known_str, [&]() -> AlVal { return idx_known; }),
        al_head(brg),
        s_op,
        idx_op,
        is_i64_idx,
        rtn,
        src,
        _x_th_2
      );
    }();
    const auto st6 = xa_air_h2l_open_blk(
      al_head(cr),
      al_if(al_is_null(al_nth(int64_t{1}, cr)), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_nth(int64_t{1}, cr), "i64", nullptr)); }),
      nullptr,
      st5
    );
    const auto ui_op = al_if(al_is_null(al_nth(int64_t{1}, cr)), [&]() { return al_head(uir); }, [&]() { return al_list(al_sym("var"), al_nth(int64_t{1}, cr)); });
    const auto b8r = [&]() -> AlVal {
      if (al_truthy(has_const_k)) {
        return xa_air_h2l_emit_fresh(
          al_head(mem),
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), al_head(mem)),
            s_op,
            al_list(al_sym("imm-i"), (al_tail(mem) + const_k))
          ),
          st6
        );
      } else {
        return xa_air_h2l_emit_fresh(
          al_head(mem),
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), al_head(mem)),
            s_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), al_tail(mem))
          ),
          st6
        );
      }
    }();
    const auto zr = xa_air_h2l_word_value(ty, al_head(mem), al_head(b8r), al_tail(b8r));
    if (al_truthy(xa_str_in(ty, "i64s", "u64")) &&
      al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(al_tail(zr))))) {
      return xa_word_u64_put_map(dst, al_head(zr), al_equal(ty, "i64s"), al_tail(zr));
    } else {
      const auto shr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(zr)
      );
      if (al_truthy(xa_str_in(ty, "i64s", "u64"))) {
        return xa_air_h2l_word_emit_wide(
          ty,
          al_head(zr),
          al_head(shr),
          s_op,
          idx_op,
          is_i64_idx,
          rtn,
          dst,
          src,
          al_tail(shr)
        );
      } else {
        return xa_air_h2l_emit_dst(
          dst,
          "val",
          "l.fix.word",
          al_list(al_list(al_sym("var"), al_head(shr))),
          al_list(al_list("tag0", true)),
          al_tail(shr)
        );
      }
    }
  }
}

/// Tags the 64-bit word `raw` (tagged shift `sh`) into `dst` when it fits a fixnum (xa-air-h2l-word-fix-check); any
/// other word joins from a cold `rtn` call on the original operands, which returns the exact BigInt.
[[nodiscard]] AlVal xa_air_h2l_word_emit_wide(auto ty, auto raw, auto sh, auto s_op, auto idx_op, auto is_i64_idx, auto rtn, auto dst, auto src, auto st) {
  const auto brs = xa_air_h2l_fresh_blk(st);
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto stf = xa_air_h2l_word_fix_check(ty, raw, sh, sblk, src, al_tail(brj));
  const auto fwr = xa_air_h2l_emit_fresh_attrs(
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), sh)),
    al_list(al_list("tag0", true)),
    stf
  );
  const auto st7 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
    al_tail(fwr)
  );
  const auto st8 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st7);
  const auto boxr = al_if(al_truthy(is_i64_idx), [&]() { return xa_air_h2l_box_i64_idx(idx_op, st8); }, [&]() { return al_cons(idx_op, st8); });
  const auto svr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), rtn), s_op, al_head(boxr)),
    al_tail(boxr)
  );
  const auto st9 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
    al_tail(svr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st9);
}

/// Check untagged `ui-op` (first byte, then a word's last) against length `n` into a fresh load block, else `tblk`;
/// `rebase` re-enters a negative index plus `n` from a cold block. Returns `(load-blk index-param-or-nil . st)`.
[[nodiscard]] AlVal xa_air_h2l_word_bounds_tr(auto ui_op, auto n, auto span, auto rebase, auto tblk, auto src, auto st) {
  const auto brl = xa_air_h2l_fresh_blk(st);
  const auto pr = al_if(al_truthy(rebase), [&]() { return xa_air_h2l_fresh_val(al_tail(brl)); }, [&]() { return al_cons(nullptr, al_tail(brl)); });
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(rebase) && (!(al_eq(xa_air_v_op_tag(ui_op), al_sym("var"))))) {
      const auto ar = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        al_list(al_list(al_sym("var"), n), ui_op),
        al_tail(pr)
      );
      const auto c2 = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), n)),
        al_tail(ar)
      );
      return xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(c2), al_head(brl), al_list(al_head(ar)), tblk, nullptr, src),
        al_tail(c2)
      );
    } else if (al_truthy(rebase)) {
      const auto c1 = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(ui_op, al_list(al_sym("var"), n)),
        al_tail(pr)
      );
      const auto brn = xa_air_h2l_fresh_blk(al_tail(c1));
      const auto s0 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(brn);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(
            al_head(c1),
            al_head(brl),
            al_list(xa_air_v_op_arg1(ui_op)),
            al_head(brn),
            nullptr,
            src
          ),
          _x_th_1
        );
        return xa_air_h2l_open_blk(al_head(brn), nullptr, al_list("cold"), _x_th_2);
      }();
      const auto ar = xa_air_h2l_emit_fresh("i64", "l.add", al_list(ui_op, al_list(al_sym("var"), n)), s0);
      const auto c2 = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), n)),
        al_tail(ar)
      );
      return xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(c2), al_head(brl), al_list(al_head(ar)), tblk, nullptr, src),
        al_tail(c2)
      );
    } else {
      const auto c1 = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(ui_op, al_list(al_sym("var"), n)),
        al_tail(pr)
      );
      const auto more = xa_air_h2l_fresh_blk(al_tail(c1));
      const auto c2 = [&]() -> AlVal {
        if (span == int64_t{1}) {
          return al_cons(al_head(c1), al_tail(more));
        } else {
          const auto s0 = [&]() -> AlVal {
            [[maybe_unused]] const auto _x_th_1 = al_tail(more);
            [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
              xa_air_h2l_br_term(al_head(c1), al_head(more), nullptr, tblk, nullptr, src),
              _x_th_1
            );
            return xa_air_h2l_open_blk(al_head(more), nullptr, nullptr, _x_th_2);
          }();
          const auto last = xa_air_h2l_emit_fresh(
            "i64",
            "l.add",
            al_list(ui_op, al_list(al_sym("imm-i"), al_fx_sub(span, int64_t{1}))),
            s0
          );
          return xa_air_h2l_emit_fresh(
            "b1",
            "l.ult",
            al_list(al_list(al_sym("var"), al_head(last)), al_list(al_sym("var"), n)),
            al_tail(last)
          );
        }
      }();
      return xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(c2), al_head(brl), nullptr, tblk, nullptr, src),
        al_tail(c2)
      );
    }
  }();
  return al_cons(al_head(brl), al_cons(al_head(pr), st1));
}

/// Unless `skip`, emit the cold block `gblk` of a failed string or index guard: `rtn` on the original operands (a raw
/// i64 index boxed, saturating) raises the exact error.
[[nodiscard]] AlVal xa_air_h2l_word_guard_trap(auto skip, auto gblk, auto s_op, auto idx_op, auto is_i64_idx, auto rtn, auto src, auto st) {
  if (al_truthy(skip)) {
    return st;
  } else {
    const auto st1 = xa_air_h2l_open_blk(gblk, nullptr, al_list("cold"), st);
    const auto boxr = al_if(al_truthy(is_i64_idx), [&]() { return xa_air_h2l_box_i64_idx(idx_op, st1); }, [&]() { return al_cons(idx_op, st1); });
    return xa_air_h2l_close_trap_call(rtn, s_op, al_head(boxr), src, al_tail(boxr));
  }
}

/// Raw string index operand of a checked read: the constant offset, the raw i64 index, or the untagged fixnum
/// index, as `(operand . state)`.
[[nodiscard]] AlVal xa_air_h2l_word_raw_idx(auto idx_op, auto is_i64_idx, auto const_k, auto st) {
  if (!al_is_null(const_k)) {
    return al_cons(al_list(al_sym("imm-i"), const_k), st);
  } else if (al_truthy(is_i64_idx)) {
    return al_cons(idx_op, st);
  } else {
    const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx_op), st);
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(wir)
    );
    return al_cons(al_list(al_sym("var"), al_head(sr)), al_tail(sr));
  }
}

/// Unsigned bounds check of a span-byte string read at raw index ui-op against the length at +6: the first byte,
/// then (span > 1) the last one, since adding span - 1 to an index below the length cannot wrap. Returns the state
/// opened in `fblk`, where both held; a failure branches to `sblk`.
[[nodiscard]] AlVal xa_air_h2l_word_bounds(auto s_op, auto ui_op, auto span, auto fblk, auto sblk, auto src, auto st) {
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), s_op, al_list(al_sym("imm-i"), int64_t{6})),
    st
  );
  const auto bndr = [&]() -> AlVal {
    if (span == int64_t{1}) {
      return xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(ui_op, al_list(al_sym("var"), al_head(lr))),
        al_tail(lr)
      );
    } else {
      const auto first = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(ui_op, al_list(al_sym("var"), al_head(lr))),
        al_tail(lr)
      );
      const auto more = xa_air_h2l_fresh_blk(al_tail(first));
      const auto sb = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(more);
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(first), al_head(more), nullptr, sblk, nullptr, src),
          _x_th_1
        );
        return xa_air_h2l_open_blk(al_head(more), nullptr, nullptr, _x_th_2);
      }();
      const auto last = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        al_list(ui_op, al_list(al_sym("imm-i"), al_fx_sub(span, int64_t{1}))),
        sb
      );
      return xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(al_list(al_sym("var"), al_head(last)), al_list(al_sym("var"), al_head(lr))),
        al_tail(last)
      );
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = al_tail(bndr);
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(bndr), fblk, nullptr, sblk, nullptr, src),
    _x_th_1
  );
  return xa_air_h2l_open_blk(fblk, nullptr, nullptr, _x_th_2);
}

/// Selects the float string load `call.rt` sites lowered inline by xa-air-h2l-word-emit-f64 (two tagged arguments);
/// the H-to-L box-elision scan uses the same test, since every such site joins an unboxed f64.
[[nodiscard]] AlVal xa_air_h2l_word_f64_p(auto cname, auto args, auto valtbl) {
  return al_and(
    xa_word_rt_f64_p(cname),
    [&]() -> AlVal {
      return ((xa_list_len(args) == int64_t{3}) &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"));
    }
  );
}

/// Load the float at raw index ui-op (constant offset ck when known) as `(f64-var . state)`: one unaligned f64 load,
/// an f32 load widened by `l.cvt.f64.f32` (exact), or a byte-swapped i64 bitcast to f64 for the big-endian load.
[[nodiscard]] AlVal xa_air_h2l_word_f64_load(auto cname, auto s_op, auto ui_op, auto ck, auto st) {
  const auto mty = [&]() -> AlVal {
    if (al_equal(cname, "rt_b_bytes_f64_at")) {
      return "f64";
    } else if (al_equal(cname, "rt_b_bytes_f32_at")) {
      return "f32";
    } else {
      return "i64";
    }
  }();
  const auto lr = [&]() -> AlVal {
    if (al_is_null(ck)) {
      return xa_air_h2l_emit_fresh(
        mty,
        "l.loadx",
        al_list(
          al_list(al_sym("imm-type"), mty),
          s_op,
          ui_op,
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{14})
        ),
        st
      );
    } else {
      return xa_air_h2l_emit_fresh(
        mty,
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), mty),
          s_op,
          al_list(al_sym("imm-i"), (int64_t{14} + ck))
        ),
        st
      );
    }
  }();
  if (al_equal(mty, "f64")) {
    return lr;
  } else if (al_equal(mty, "f32")) {
    return xa_air_h2l_emit_fresh(
      "f64",
      "l.cvt.f64.f32",
      al_list(al_list(al_sym("var"), al_head(lr))),
      al_tail(lr)
    );
  } else {
    const auto sw = xa_air_h2l_emit_fresh(
      "i64",
      "l.bswap",
      al_list(al_list(al_sym("var"), al_head(lr))),
      al_tail(lr)
    );
    return xa_air_h2l_emit_fresh(
      "f64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("var"), al_head(sw))),
      al_tail(sw)
    );
  }
}

/// Lowers a float string load inline: string tag and fixnum index guards (each skipped when proven), the unsigned
/// bounds check, one load converted to an unboxed f64 and its box, which an f64 consumer elides. A failed check
/// calls the runtime routine (cold) for the error, whose boxed result the join unboxes.
[[nodiscard]] AlVal xa_air_h2l_word_emit_f64(auto cname, auto args, auto orig_args, auto ak1, auto ak2, auto kmap, auto valtbl, auto blocks, auto dst, auto facts, auto attrs, auto st) {
  const auto s_op = al_nth(int64_t{1}, args);
  const auto idx_op = al_nth(int64_t{2}, args);
  const auto ck = xa_air_h2l_const_nonneg_idx(
    idx_op,
    nullptr,
    xa_air_h2l_const_fixnum(idx_op, valtbl, blocks),
    int64_t{268435450}
  );
  const auto kf = al_or(
    (!al_is_null(ck)),
    [&]() -> AlVal {
      return al_or(
        al_equal(ak2, "fix"),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_op_is_kind_p(idx_op, kmap, "fix"),
            [&]() -> AlVal {
              return xa_air_h2l_op_known_fix_p(idx_op, valtbl, blocks);
            }
          );
        }
      );
    }
  );
  const auto src = xa_air_h2l_st_src(st);
  const auto brf = xa_air_h2l_fresh_blk(st);
  const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto st4 = xa_air_h2l_word_str_guards(
    s_op,
    idx_op,
    xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "string"),
    kf,
    sblk,
    src,
    al_tail(brj)
  );
  const auto uir = xa_air_h2l_word_raw_idx(idx_op, nullptr, ck, st4);
  const auto st6 = xa_air_h2l_word_bounds(
    s_op,
    al_head(uir),
    (al_equal(cname, "rt_b_bytes_f32_at") ? int64_t{4} : int64_t{8}),
    al_head(brf),
    sblk,
    src,
    al_tail(uir)
  );
  const auto fr = xa_air_h2l_word_f64_load(cname, s_op, al_head(uir), ck, st6);
  const auto st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(fr)), src), al_tail(fr));
  const auto st8 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st7);
  const auto svr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), cname), s_op, idx_op),
    st8
  );
  const auto uvr = xa_air_h2l_emit_fresh(
    "f64",
    "call.rt",
    al_list(
      al_list(al_sym("imm-sym"), "rt_f64_unbox"),
      al_list(al_sym("var"), al_head(svr))
    ),
    al_tail(svr)
  );
  const auto st9 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(uvr)), src),
    al_tail(uvr)
  );
  const auto fvr = xa_air_h2l_fresh_val(st9);
  const auto st10 = xa_air_h2l_open_blk(
    jblk,
    al_list(al_list(al_head(fvr), "f64", nullptr)),
    nullptr,
    al_tail(fvr)
  );
  return al_tail(xa_air_h2l_box_f64_to(al_head(fvr), dst, facts, attrs, st10));
}

/// Selects the `rt_b_f64_to_bits` sites lowered inline (one tagged argument and a destination). The H-to-L
/// box-elision scan applies the same test, since such a site reads its operand from `f64-unbox-map` when the
/// producer's box was elided.
[[nodiscard]] AlVal xa_air_h2l_word_f2b_p(auto cname, auto args, auto valtbl, auto dst) {
  return (al_equal(cname, "rt_b_f64_to_bits") &&
    (xa_list_len(args) == int64_t{2}) &&
    (!al_is_null(dst)) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"));
}

/// Lowers `(f64->bits x)` inline: the unboxed f64 (an elided box's value, a proven f64's payload or a checked box),
/// its raw bits by `l.bitcast`, tagged in place when the top four bits are clear. Anything but an f64 (the runtime
/// raises) and a pattern from 2^60 up (the runtime returns the exact BigInt) join from a cold `rt_b_f64_to_bits`
/// call, which re-boxes an elided operand.
[[nodiscard]] AlVal xa_air_h2l_word_emit_f2b(auto x_op, auto kf, auto dst, auto st) {
  if (al_truthy(kf) && al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st)))) {
    const auto fr = xa_air_h2l_unbox_f64_chk(x_op, true, nullptr, xa_air_h2l_st_src(st), st);
    const auto br = xa_air_h2l_emit_fresh(
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(fr))),
      al_tail(fr)
    );
    return xa_word_u64_put_map(dst, al_head(br), nullptr, al_tail(br));
  } else {
    const auto uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, al_tail(brj));
    const auto br = xa_air_h2l_emit_fresh(
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(fr))),
      al_tail(fr)
    );
    const auto st1 = xa_air_h2l_word_fix_check("u64", al_head(br), nullptr, sblk, src, al_tail(br));
    const auto shr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(br)), al_list(al_sym("imm-i"), int64_t{3})),
      st1
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      al_list(al_list("tag0", true)),
      al_tail(shr)
    );
    const auto st2 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st3 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st2);
    const auto ar = [&]() -> AlVal {
      if (al_is_null(uv)) {
        return al_cons(x_op, st3);
      } else {
        const auto bx = xa_air_h2l_box_f64_to(uv, nullptr, nullptr, nullptr, st3);
        return al_cons(al_list(al_sym("var"), al_head(bx)), al_tail(bx));
      }
    }();
    const auto cr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_f64_to_bits"), al_head(ar)),
      al_tail(ar)
    );
    const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st4);
  }
}

/// Selects the `rt_b_bits_to_f64` sites lowered inline (one tagged argument). The H-to-L box-elision scan uses the
/// same test, since every such site joins an unboxed f64 under its (elidable) box.
[[nodiscard]] AlVal xa_air_h2l_word_b2f_p(auto cname, auto args, auto valtbl) {
  return (al_equal(cname, "rt_b_bits_to_f64") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"));
}

/// The BigInt half of the inline `bits->f64`, from its own block: a two-limb BigInt with a non-negative sign (the
/// canonical form of every pattern from 2^60 up) is the pattern itself, one 64-bit load of its limbs; any other value
/// branches to `sblk`. Returns `(f64-var . state)`.
[[nodiscard]] AlVal xa_air_h2l_word_b2f_big(auto x_op, auto w, auto sblk, auto src, auto st) {
  const auto tg = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
    st
  );
  const auto st1 = xa_air_h2l_word_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tg)), al_list(al_sym("imm-i"), int64_t{6})),
    sblk,
    src,
    al_tail(tg)
  );
  const auto nl = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{10})),
    st1
  );
  const auto st2 = xa_air_h2l_word_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(nl)), al_list(al_sym("imm-i"), int64_t{2})),
    sblk,
    src,
    al_tail(nl)
  );
  const auto sg = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{2})),
    st2
  );
  const auto sh = xa_air_h2l_emit_fresh(
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(sg)), al_list(al_sym("imm-i"), int64_t{63})),
    al_tail(sg)
  );
  const auto st3 = xa_air_h2l_word_guard(
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sh)), al_list(al_sym("imm-i"), int64_t{0})),
    sblk,
    src,
    al_tail(sh)
  );
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{18})),
    st3
  );
  return xa_air_h2l_emit_fresh(
    "f64",
    "l.bitcast",
    al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("var"), al_head(lr))),
    al_tail(lr)
  );
}

/// Lowers `(bits->f64 u)` inline: a non-negative fixnum (one test of its tag and sign bits; the sign alone when `kf`
/// proves a fixnum) untags to the pattern, a canonical BigInt (xa-air-h2l-word-b2f-big) loads it, and either bitcasts
/// to the unboxed f64 its box wraps (elided for an f64 consumer). A negative, oversized or non-integer value joins from
/// the cold `rt_b_bits_to_f64` call, which owns the exact range check and the errors.
[[nodiscard]] AlVal xa_air_h2l_word_emit_b2f(auto x_op, auto kf, auto dst, auto facts, auto attrs, auto st) {
  const auto u64v = xa_word_u64_lookup_canon(x_op, st);
  if (!al_is_null(u64v)) {
    const auto fr = xa_air_h2l_emit_fresh(
      "f64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("var"), u64v)),
      st
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(fr), dst, facts, attrs, al_tail(fr)));
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brb = al_if(al_truthy(kf), [&]() { return al_cons(sblk, al_tail(brs)); }, [&]() { return xa_air_h2l_fresh_blk(al_tail(brs)); });
    const auto bblk = al_head(brb);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brb));
    const auto jblk = al_head(brj);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), al_tail(brj));
    const auto sg = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{63})),
      al_tail(wr)
    );
    const auto tr = [&]() -> AlVal {
      if (al_truthy(kf)) {
        return al_cons(al_head(sg), al_tail(sg));
      } else {
        const auto tg = xa_air_h2l_emit_fresh(
          "i64",
          "l.and",
          al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
          al_tail(sg)
        );
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.or",
          al_list(al_list(al_sym("var"), al_head(tg)), al_list(al_sym("var"), al_head(sg))),
          al_tail(tg)
        );
      }
    }();
    const auto st1 = xa_air_h2l_word_guard(
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{0})),
      bblk,
      src,
      al_tail(tr)
    );
    const auto rr = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
      st1
    );
    const auto fr = xa_air_h2l_emit_fresh(
      "f64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("var"), al_head(rr))),
      al_tail(rr)
    );
    const auto st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(fr)), src), al_tail(fr));
    const auto st3 = [&]() -> AlVal {
      if (al_truthy(kf)) {
        return st2;
      } else {
        const auto gr = xa_air_h2l_word_b2f_big(
          x_op,
          al_head(wr),
          sblk,
          src,
          xa_air_h2l_open_blk(bblk, nullptr, nullptr, st2)
        );
        return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(gr)), src), al_tail(gr));
      }
    }();
    const auto st4 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st3);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_bits_to_f64"), x_op),
      st4
    );
    const auto uvr = xa_air_h2l_emit_fresh(
      "f64",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_f64_unbox"),
        al_list(al_sym("var"), al_head(svr))
      ),
      al_tail(svr)
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(uvr)), src),
      al_tail(uvr)
    );
    const auto fvr = xa_air_h2l_fresh_val(st5);
    const auto st6 = xa_air_h2l_open_blk(
      jblk,
      al_list(al_list(al_head(fvr), "f64", nullptr)),
      nullptr,
      al_tail(fvr)
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(fvr), dst, facts, attrs, st6));
  }
}

/// Selects the `rt_b_i64_{popcnt,ctz,clz}` sites lowered inline (one tagged argument and a destination).
[[nodiscard]] AlVal xa_air_h2l_word_bitop_p(auto cname, auto args, auto valtbl, auto dst) {
  return al_and(
    xa_word_rt_bitop_p(cname),
    [&]() -> AlVal {
      return ((xa_list_len(args) == int64_t{2}) &&
        (!al_is_null(dst)) &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"));
    }
  );
}

/// Lowers `(i64-popcnt x)` / `(i64-ctz x)` / `(i64-clz x)` inline to native `l.popcnt`/`l.ctz`/`l.clz`.
/// Proven fixnums emit zero branches and zero calls; unproven values guard tag 0 and delegate BigInt/errors cold.
[[nodiscard]] AlVal xa_air_h2l_word_emit_bitop(auto cname, auto x_op, auto kf, auto dst, auto st) {
  const auto lop = xa_word_bitop_lop(cname);
  const auto u64v = xa_word_u64_lookup(x_op, st);
  if (!al_is_null(u64v)) {
    const auto br = xa_air_h2l_emit_fresh("i64", lop, al_list(al_list(al_sym("var"), u64v)), st);
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(br)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(br)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("tag0", true)),
      al_tail(sr)
    );
  } else if (al_truthy(kf)) {
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto ur = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(wr)
    );
    const auto br = xa_air_h2l_emit_fresh(
      "i64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ur))),
      al_tail(ur)
    );
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(br)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(br)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("tag0", true)),
      al_tail(sr)
    );
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto brs = xa_air_h2l_fresh_blk(st);
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), al_tail(brj));
    const auto tg = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto st1 = xa_air_h2l_word_guard(
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tg)), al_list(al_sym("imm-i"), int64_t{0})),
      sblk,
      src,
      al_tail(tg)
    );
    const auto ur = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
      st1
    );
    const auto br = xa_air_h2l_emit_fresh(
      "i64",
      lop,
      al_list(al_list(al_sym("var"), al_head(ur))),
      al_tail(ur)
    );
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(br)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(br)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("tag0", true)),
      al_tail(sr)
    );
    const auto st2 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st3 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st2);
    const auto cr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), cname), x_op),
      st3
    );
    const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st4);
  }
}

/// Emit exact little-endian load of `width` (2, 4, or 7) bytes from u8-vec `v-op` at raw index `ui-op` or constant
/// `const-k`; width 7 composes i32 + i16 + i8 so byte `off + 7` is never read. Returns `(i64-var . state)`.
[[nodiscard]] AlVal xa_air_h2l_word_u8load_raw(auto v_op, auto ui_op, auto const_k, auto width, auto st) {
  const auto has_ck = (!al_is_null(const_k));
  if (width == int64_t{2}) {
    const auto lr = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_fresh(
          "i16",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{11} + const_k))
          ),
          st
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "i16",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{11})
          ),
          st
        );
      }
    }();
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(lr))),
      al_tail(lr)
    );
  } else if (width == int64_t{4}) {
    const auto lr = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_fresh(
          "i32",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{11} + const_k))
          ),
          st
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "i32",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{11})
          ),
          st
        );
      }
    }();
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(lr))),
      al_tail(lr)
    );
  } else {
    const auto l0 = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_fresh(
          "i32",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{11} + const_k))
          ),
          st
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "i32",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{11})
          ),
          st
        );
      }
    }();
    const auto z0 = xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(l0))),
      al_tail(l0)
    );
    const auto l1 = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_fresh(
          "i16",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{15} + const_k))
          ),
          al_tail(z0)
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "i16",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{15})
          ),
          al_tail(z0)
        );
      }
    }();
    const auto z1 = xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(l1))),
      al_tail(l1)
    );
    const auto s1 = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(z1)), al_list(al_sym("imm-i"), int64_t{32})),
      al_tail(z1)
    );
    const auto o1 = xa_air_h2l_emit_fresh(
      "i64",
      "l.or",
      al_list(al_list(al_sym("var"), al_head(z0)), al_list(al_sym("var"), al_head(s1))),
      al_tail(s1)
    );
    const auto l2 = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_fresh(
          "i8",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i8"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{17} + const_k))
          ),
          al_tail(o1)
        );
      } else {
        return xa_air_h2l_emit_fresh(
          "i8",
          "l.loadx",
          al_list(
            al_list(al_sym("imm-type"), "i8"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{17})
          ),
          al_tail(o1)
        );
      }
    }();
    const auto z2 = xa_air_h2l_emit_fresh(
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(l2))),
      al_tail(l2)
    );
    const auto s2 = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(z2)), al_list(al_sym("imm-i"), int64_t{48})),
      al_tail(z2)
    );
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.or",
      al_list(al_list(al_sym("var"), al_head(o1)), al_list(al_sym("var"), al_head(s2))),
      al_tail(s2)
    );
  }
}

/// Checked inline u8-vec little-endian word read (`u8-vec-u{16,32,56}-at`) into fixnum `dst`: bad offsets hit the
/// shared `bounds` trap and wrong receivers delegate cold to `rtn`, keeping zero calls and zero joins on the hot path.
[[nodiscard]] AlVal xa_air_h2l_word_emit_u8load(auto v_op, auto idx_op, auto known_v, auto known_fix, auto const_k, auto width, auto rtn, auto dst, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto has_ck = (!al_is_null(const_k));
  const auto brg = al_if(al_truthy(known_v), [&]() { return al_cons(nullptr, st); }, [&]() { return xa_air_h2l_fresh_blk(st); });
  const auto brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, al_tail(brg));
  const auto tblk = al_head(brt);
  const auto st1 = al_if(al_truthy(known_v), [&]() { return al_tail(brt); }, [&]() { return xa_air_h2l_emit_subtag_guard(v_op, int64_t{248}, al_head(brg), src, al_tail(brt)); });
  const auto st2 = al_if((al_truthy(has_ck) || al_truthy(known_fix)), [&]() { return st1; }, [&]() { return xa_air_h2l_emit_fix_guard(idx_op, tblk, src, st1); });
  const auto uir = xa_air_h2l_word_raw_idx(idx_op, nullptr, const_k, st2);
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(uir)
  );
  const auto cr = [&]() -> AlVal {
    if (al_truthy(has_ck)) {
      const auto c1 = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(
          al_list(al_sym("imm-i"), (const_k + (width - int64_t{1}))),
          al_list(al_sym("var"), al_head(lr))
        ),
        al_tail(lr)
      );
      const auto brl = xa_air_h2l_fresh_blk(al_tail(c1));
      return al_cons(al_head(brl), al_cons(nullptr, xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(c1), al_head(brl), nullptr, tblk, nullptr, src),
        al_tail(brl)
      )));
    } else {
      return xa_air_h2l_word_bounds_tr(
        al_head(uir),
        al_head(lr),
        width,
        nullptr,
        tblk,
        src,
        al_tail(lr)
      );
    }
  }();
  const auto st5 = xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, al_tail(al_tail(cr)));
  const auto st6 = [&]() -> AlVal {
    if (al_truthy(known_v)) {
      return st5;
    } else {
      return xa_air_h2l_close_trap_call(
        rtn,
        v_op,
        idx_op,
        src,
        xa_air_h2l_open_blk(al_head(brg), nullptr, al_list("cold"), st5)
      );
    }
  }();
  const auto st7 = xa_air_h2l_open_blk(al_head(cr), nullptr, nullptr, st6);
  const auto zr = xa_air_h2l_word_u8load_raw(v_op, al_head(uir), const_k, width, st7);
  const auto shr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(zr)
  );
  return xa_air_h2l_emit_dst(
    dst,
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(shr))),
    al_list(al_list("tag0", true)),
    al_tail(shr)
  );
}

/// Emit exact little-endian store of the low `width` (2, 4, or 7) bytes of `raw-op` into u8-vec `v-op` at raw index
/// `ui-op` or constant `const-k`; width 7 uses exact 4+2+1 stores so byte `off + 7` is never touched.
[[nodiscard]] AlVal xa_air_h2l_word_u8set_store(auto v_op, auto ui_op, auto const_k, auto raw_op, auto width, auto st) {
  const auto has_ck = (!al_is_null(const_k));
  if (width == int64_t{2}) {
    const auto t16 = xa_air_h2l_emit_fresh(
      "i16",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i16"), raw_op),
      st
    );
    if (al_truthy(has_ck)) {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          al_list(al_sym("imm-i"), (int64_t{11} + const_k)),
          al_list(al_sym("var"), al_head(t16))
        ),
        nullptr,
        nullptr,
        al_tail(t16)
      );
    } else {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          ui_op,
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), al_head(t16))
        ),
        nullptr,
        nullptr,
        al_tail(t16)
      );
    }
  } else if (width == int64_t{4}) {
    const auto t32 = xa_air_h2l_emit_fresh(
      "i32",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i32"), raw_op),
      st
    );
    if (al_truthy(has_ck)) {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          al_list(al_sym("imm-i"), (int64_t{11} + const_k)),
          al_list(al_sym("var"), al_head(t32))
        ),
        nullptr,
        nullptr,
        al_tail(t32)
      );
    } else {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          ui_op,
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), al_head(t32))
        ),
        nullptr,
        nullptr,
        al_tail(t32)
      );
    }
  } else {
    const auto t32 = xa_air_h2l_emit_fresh(
      "i32",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i32"), raw_op),
      st
    );
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_facts(
          nullptr,
          "l.store",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{11} + const_k)),
            al_list(al_sym("var"), al_head(t32))
          ),
          nullptr,
          nullptr,
          al_tail(t32)
        );
      } else {
        return xa_air_h2l_emit_facts(
          nullptr,
          "l.storex",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{11}),
            al_list(al_sym("var"), al_head(t32))
          ),
          nullptr,
          nullptr,
          al_tail(t32)
        );
      }
    }();
    const auto r32 = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(raw_op, al_list(al_sym("imm-i"), int64_t{32})),
      s1
    );
    const auto t16 = xa_air_h2l_emit_fresh(
      "i16",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i16"), al_list(al_sym("var"), al_head(r32))),
      al_tail(r32)
    );
    const auto s2 = [&]() -> AlVal {
      if (al_truthy(has_ck)) {
        return xa_air_h2l_emit_facts(
          nullptr,
          "l.store",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            al_list(al_sym("imm-i"), (int64_t{15} + const_k)),
            al_list(al_sym("var"), al_head(t16))
          ),
          nullptr,
          nullptr,
          al_tail(t16)
        );
      } else {
        return xa_air_h2l_emit_facts(
          nullptr,
          "l.storex",
          al_list(
            al_list(al_sym("imm-type"), "i16"),
            v_op,
            ui_op,
            al_list(al_sym("imm-i"), int64_t{1}),
            al_list(al_sym("imm-i"), int64_t{15}),
            al_list(al_sym("var"), al_head(t16))
          ),
          nullptr,
          nullptr,
          al_tail(t16)
        );
      }
    }();
    const auto r48 = xa_air_h2l_emit_fresh(
      "i64",
      "l.shr",
      al_list(raw_op, al_list(al_sym("imm-i"), int64_t{48})),
      s2
    );
    const auto t8 = xa_air_h2l_emit_fresh(
      "i8",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), al_head(r48))),
      al_tail(r48)
    );
    if (al_truthy(has_ck)) {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "i8"),
          v_op,
          al_list(al_sym("imm-i"), (int64_t{17} + const_k)),
          al_list(al_sym("var"), al_head(t8))
        ),
        nullptr,
        nullptr,
        al_tail(t8)
      );
    } else {
      return xa_air_h2l_emit_facts(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i8"),
          v_op,
          ui_op,
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{17}),
          al_list(al_sym("var"), al_head(t8))
        ),
        nullptr,
        nullptr,
        al_tail(t8)
      );
    }
  }
}

/// Inline affine FBIP u8-vec word store (`rt_fbip_u8_vec_set_u{16,32,56}`), structured for `xa-air-opt-pwf` writable-flag
/// threading: checks sandbox != 2, subtag 248 (when unproven), `rt_w1d_vec_writable`, overflow-safe bounds, and fixnum
/// value BEFORE any byte store; non-writable, sandboxed, or invalid calls delegate cold to the runtime entry.
[[nodiscard]] AlVal xa_air_h2l_word_emit_u8set(auto width, auto args, auto known_v, auto known_i, auto known_x, auto const_k, auto dst, auto st) {
  const auto v = al_nth(int64_t{1}, args);
  const auto idx = al_nth(int64_t{2}, args);
  const auto x = al_nth(int64_t{3}, args);
  const auto has_ck = (!al_is_null(const_k));
  const auto src = xa_air_h2l_st_src(st);
  const auto slow = xa_air_h2l_fresh_blk(st);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sbm = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(join)
  );
  const auto s0 = xa_air_h2l_word_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(sbm)), al_list(al_sym("imm-i"), int64_t{2})),
    fail,
    src,
    al_tail(sbm)
  );
  const auto s1 = al_if(al_truthy(known_v), [&]() { return s0; }, [&]() { return xa_air_h2l_emit_subtag_guard(v, int64_t{248}, fail, src, s0); });
  const auto s3 = xa_air_h2l_word_owner_guard(v, fail, src, s1);
  const auto s4 = al_if((al_truthy(has_ck) || al_truthy(known_i)), [&]() { return s3; }, [&]() { return xa_air_h2l_emit_fix_guard(idx, fail, src, s3); });
  const auto lenr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), v, al_list(al_sym("imm-i"), int64_t{3})),
    s4
  );
  const auto br = [&]() -> AlVal {
    if (al_truthy(has_ck)) {
      return al_cons(nullptr, xa_air_h2l_word_guard(
        "l.ult",
        al_list(
          al_list(al_sym("imm-i"), (const_k + (width - int64_t{1}))),
          al_list(al_sym("var"), al_head(lenr))
        ),
        fail,
        src,
        al_tail(lenr)
      ));
    } else {
      const auto iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx), al_tail(lenr));
      const auto ui = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(iw)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(iw)
      );
      const auto sb1 = xa_air_h2l_word_guard(
        "l.ule",
        al_list(
          al_list(al_sym("imm-i"), (width - int64_t{1})),
          al_list(al_sym("var"), al_head(lenr))
        ),
        fail,
        src,
        al_tail(ui)
      );
      const auto lim = xa_air_h2l_emit_fresh(
        "i64",
        "l.sub",
        al_list(
          al_list(al_sym("var"), al_head(lenr)),
          al_list(al_sym("imm-i"), (width - int64_t{1}))
        ),
        sb1
      );
      return al_cons(al_list(al_sym("var"), al_head(ui)), xa_air_h2l_word_guard(
        "l.ult",
        al_list(al_list(al_sym("var"), al_head(ui)), al_list(al_sym("var"), al_head(lim))),
        fail,
        src,
        al_tail(lim)
      ));
    }
  }();
  const auto s6 = al_if(al_truthy(known_x), [&]() { return al_tail(br); }, [&]() { return xa_air_h2l_emit_fix_guard(x, fail, src, al_tail(br)); });
  const auto xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x), s6);
  const auto raw = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(xw)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(xw)
  );
  const auto s7 = xa_air_h2l_word_u8set_store(
    v,
    al_head(br),
    const_k,
    al_list(al_sym("var"), al_head(raw)),
    width,
    al_tail(raw)
  );
  const auto s8 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(xa_air_v_op_arg1(v)), src),
    s7
  );
  const auto s9 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s8);
  const auto ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s9);
  const auto s10 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s10);
}

/// Closed-world result kind of runtime label `rtn`: AIR-H proven fact, else `"int"` for exact-int u64/word ops.
[[nodiscard]] AlVal xa_word_u64_cw_rt_kind(auto rtn) {
  const auto fk = xa_air_l_cw_fact_kind(xa_air_opt_h_rt_proven_fact(rtn));
  if (!(al_eq(fk, al_sym("none")))) {
    return fk;
  } else if (al_truthy(xa_word_u64_canon_rt_p(rtn)) ||
    al_truthy(xa_str_in(
      rtn,
      "rt_b_u64_to_i64",
      "rt_b_bytes_u64_at",
      "rt_b_bytes_i64_at",
      "rt_b_f64_to_bits",
      "rt_b_bytes_xxh64",
      "rt_b_i64_vec_ref"
    ))) {
    return "int";
  } else {
    return al_sym("none");
  }
}

/// Closure descriptor specs for all 25 u64 builtins (`xa-air-rt-bclo-table-b`).
[[nodiscard]] AlVal xa_word_u64_bclo_specs() {
  return sexp(
    sexp("u64", int64_t{1}),
    sexp("u64_to_i64", int64_t{1}),
    sexp("u64_not", int64_t{1}),
    sexp("u64_bswap", int64_t{1}),
    sexp("u64_add", int64_t{2}),
    sexp("u64_sub", int64_t{2}),
    sexp("u64_mul", int64_t{2}),
    sexp("u64_mulhi", int64_t{2}),
    sexp("u64_div", int64_t{2}),
    sexp("u64_rem", int64_t{2}),
    sexp("u64_add_carry", int64_t{2}),
    sexp("u64_sub_borrow", int64_t{2}),
    sexp("u64_and", int64_t{2}),
    sexp("u64_or", int64_t{2}),
    sexp("u64_xor", int64_t{2}),
    sexp("u64_shl", int64_t{2}),
    sexp("u64_shr", int64_t{2}),
    sexp("u64_sar", int64_t{2}),
    sexp("u64_rotl", int64_t{2}),
    sexp("u64_rotr", int64_t{2}),
    sexp("u64_eq", int64_t{2}),
    sexp("u64_lt", int64_t{2}),
    sexp("u64_le", int64_t{2}),
    sexp("u64_gt", int64_t{2}),
    sexp("u64_ge", int64_t{2})
  );
}

/// Unary u64 runtime labels (`u64`, `u64->i64`, `u64-not`, `u64-bswap`).
[[nodiscard]] AlVal xa_word_u64_rt1_p(auto rtn) {
  return xa_str_in(rtn, "rt_b_u64", "rt_b_u64_to_i64", "rt_b_u64_not", "rt_b_u64_bswap");
}

/// Binary u64 runtime labels (arithmetic, mulhi, div/rem, carry/borrow, bitwise, shifts, rotates, compares).
[[nodiscard]] AlVal xa_word_u64_rt2_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_u64_add",
    "rt_b_u64_sub",
    "rt_b_u64_mul",
    "rt_b_u64_mulhi",
    "rt_b_u64_div",
    "rt_b_u64_rem",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_and",
    "rt_b_u64_or",
    "rt_b_u64_xor",
    "rt_b_u64_shl",
    "rt_b_u64_shr",
    "rt_b_u64_sar",
    "rt_b_u64_rotl",
    "rt_b_u64_rotr",
    "rt_b_u64_eq",
    "rt_b_u64_lt",
    "rt_b_u64_le",
    "rt_b_u64_gt",
    "rt_b_u64_ge"
  );
}

/// True for any u64 runtime builtin label (unary or binary).
[[nodiscard]] AlVal xa_word_u64_rt_p(auto rtn) {
  return al_or(xa_word_u64_rt1_p(rtn), [&]() -> AlVal { return xa_word_u64_rt2_p(rtn); });
}

/// True for u64 runtime labels that produce a canonical unsigned 64-bit exact integer in `[0, 2^64 - 1]`.
[[nodiscard]] AlVal xa_word_u64_canon_rt_p(auto rtn) {
  return xa_str_in(
    rtn,
    "rt_b_u64",
    "rt_b_u64_not",
    "rt_b_u64_bswap",
    "rt_b_u64_add",
    "rt_b_u64_sub",
    "rt_b_u64_mul",
    "rt_b_u64_mulhi",
    "rt_b_u64_div",
    "rt_b_u64_rem",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_and",
    "rt_b_u64_or",
    "rt_b_u64_xor",
    "rt_b_u64_shl",
    "rt_b_u64_shr",
    "rt_b_u64_sar",
    "rt_b_u64_rotl",
    "rt_b_u64_rotr"
  );
}

/// AIR-L binary ALU opcode for a u64 runtime label, or nil.
[[nodiscard]] AlVal xa_word_u64_bin_lop(auto rtn) {
  if (al_equal(rtn, "rt_b_u64_add")) {
    return "l.add";
  } else if (al_equal(rtn, "rt_b_u64_sub")) {
    return "l.sub";
  } else if (al_equal(rtn, "rt_b_u64_mul")) {
    return "l.mul";
  } else if (al_equal(rtn, "rt_b_u64_mulhi")) {
    return "l.umulh";
  } else if (al_equal(rtn, "rt_b_u64_and")) {
    return "l.and";
  } else if (al_equal(rtn, "rt_b_u64_or")) {
    return "l.or";
  } else if (al_equal(rtn, "rt_b_u64_xor")) {
    return "l.xor";
  } else if (al_equal(rtn, "rt_b_u64_shl")) {
    return "l.shl";
  } else if (al_equal(rtn, "rt_b_u64_shr")) {
    return "l.shr";
  } else if (al_equal(rtn, "rt_b_u64_sar")) {
    return "l.sar";
  } else {
    return nullptr;
  }
}

/// AIR-L unsigned comparison opcode for a u64 compare runtime label, or nil.
[[nodiscard]] AlVal xa_word_u64_cmp_lop(auto rtn) {
  if (al_equal(rtn, "rt_b_u64_eq")) {
    return "l.eq";
  } else if (al_equal(rtn, "rt_b_u64_lt")) {
    return "l.ult";
  } else if (al_equal(rtn, "rt_b_u64_le")) {
    return "l.ule";
  } else if (al_equal(rtn, "rt_b_u64_gt")) {
    return "l.ugt";
  } else if (al_equal(rtn, "rt_b_u64_ge")) {
    return "l.uge";
  } else {
    return nullptr;
  }
}

/// Wrap any exact integer `n` into signed two's-complement 64-bit `[-2^63, 2^63 - 1]` for AIR-L `imm-i`.
[[nodiscard]] AlVal xa_word_u64_norm_i64(auto n) {
  const auto u = al_mod(n, al_big_int("18446744073709551616"));
  if (u >= al_big_int("9223372036854775808")) {
    return (u - al_big_int("18446744073709551616"));
  } else {
    return u;
  }
}

/// Extract a compile-time 64-bit signed integer `(t . i64)` from an AIR-H operand (`imm-i`, or `h.const` of
/// `imm-i` / interned `bigint` datum in `dkmap`), or nil.
[[nodiscard]] AlVal xa_word_u64_const_i64(auto opnd, auto valtbl, auto blocks, auto dkmap) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto n = xa_air_v_op_arg1(opnd);
    if (al_is_int(n) && al_is_null(al_is_f64(n))) {
      return al_cons(true, xa_word_u64_norm_i64(n));
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    if (al_is_null(ve) ||
      (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.const"))) ||
      (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
      (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
      (al_nth(int64_t{3}, ve) < int64_t{0}) ||
      (al_nth(int64_t{4}, ve) < int64_t{0})) {
      return nullptr;
    } else {
      const auto dins = xa_air_v_inst_at(
        xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
        al_nth(int64_t{4}, ve)
      );
      const auto iargs = xa_air_inst_args(dins);
      const auto a0 = al_if(al_is_pair(iargs), [&]() { return al_head(iargs); }, [&]() { return nullptr; });
      const auto atg = xa_air_v_op_tag(a0);
      if (al_eq(atg, al_sym("imm-i"))) {
        const auto n = xa_air_v_op_arg1(a0);
        if (al_is_int(n) && al_is_null(al_is_f64(n))) {
          return al_cons(true, xa_word_u64_norm_i64(n));
        } else {
          return nullptr;
        }
      } else if (al_eq(atg, al_sym("imm-data"))) {
        const auto v = xa_sb_get_val(al_cat("$i:", al_str(xa_air_v_op_arg1(a0))), dkmap);
        if (al_is_int(v) && al_is_null(al_is_f64(v))) {
          return al_cons(true, v);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Classify a compile-time constant operand in canonical unsigned `[0, 2^64 - 1]`: `'fix` (`< 2^60`), `'big`
/// (`2^60 <= v < 2^64`), or nil for negative/wider/non-constant operands.
[[nodiscard]] AlVal xa_word_u64_const_canon(auto opnd, auto valtbl, auto blocks, auto dkmap) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto n = xa_air_v_op_arg1(opnd);
    if (al_is_int(n) &&
      al_is_null(al_is_f64(n)) &&
      (n >= int64_t{0}) &&
      (n < int64_t{1152921504606846976LL})) {
      return al_sym("fix");
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    if (al_is_null(ve) ||
      (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.const"))) ||
      (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
      (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
      (al_nth(int64_t{3}, ve) < int64_t{0}) ||
      (al_nth(int64_t{4}, ve) < int64_t{0})) {
      return nullptr;
    } else {
      const auto dins = xa_air_v_inst_at(
        xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
        al_nth(int64_t{4}, ve)
      );
      const auto iargs = xa_air_inst_args(dins);
      const auto a0 = al_if(al_is_pair(iargs), [&]() { return al_head(iargs); }, [&]() { return nullptr; });
      const auto atg = xa_air_v_op_tag(a0);
      if (al_eq(atg, al_sym("imm-i"))) {
        const auto n = xa_air_v_op_arg1(a0);
        if (al_is_int(n) &&
          al_is_null(al_is_f64(n)) &&
          (n >= int64_t{0}) &&
          (n < int64_t{1152921504606846976LL})) {
          return al_sym("fix");
        } else {
          return nullptr;
        }
      } else if (al_eq(atg, al_sym("imm-data"))) {
        if (al_truthy(xa_sb_has_p(al_cat("$u:", al_str(xa_air_v_op_arg1(a0))), dkmap))) {
          return al_sym("big");
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Record raw `i64` SSA vreg `rvar` in `u64-unbox-map` under `dst`: bare string for canonical `[0, 2^64 - 1]`
/// producers (`signed-p` = nil), or `(rvar . 'signed)` for signed `[-2^63, 2^63 - 1]` producers (`u64->i64`,
/// `bytes-i64-at`, `i64-vec-ref`). An unboxed consumer may skip only the domain checks guaranteed by its kind.
[[nodiscard]] AlVal xa_word_u64_put_map(auto dst, auto rvar, auto signed_p, auto st) {
  return xa_air_h2l_st_set_u64map(
    st,
    xa_sb_put(
      dst,
      al_if(al_truthy(signed_p), [&]() { return al_cons(rvar, al_sym("signed")); }, [&]() { return rvar; }),
      xa_air_h2l_st_u64map(st)
    )
  );
}

/// Look up an already-live raw `i64` SSA vreg for `val` operand `x-op` in `u64-unbox-map` (any domain kind), else nil.
[[nodiscard]] AlVal xa_word_u64_lookup(auto x_op, auto st) {
  if (al_eq(xa_air_v_op_tag(x_op), al_sym("var"))) {
    const auto e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
    if (al_is_str(e)) {
      return e;
    } else if (al_is_pair(e)) {
      return al_head(e);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Look up a canonical `[0, 2^64 - 1]` raw `i64` vreg for `x-op` (for range-checked unsigned consumers like `bits->f64`).
[[nodiscard]] AlVal xa_word_u64_lookup_canon(auto x_op, auto st) {
  if (al_eq(xa_air_v_op_tag(x_op), al_sym("var"))) {
    const auto e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
    if (al_is_str(e)) {
      return e;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Look up a signed `[-2^63, 2^63 - 1]` raw `i64` vreg for `x-op` (for range-checked signed consumers like `i64-vec-set`).
[[nodiscard]] AlVal xa_word_u64_lookup_signed(auto x_op, auto st) {
  if (al_eq(xa_air_v_op_tag(x_op), al_sym("var"))) {
    const auto e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
    if (al_is_pair(e)) {
      return al_head(e);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `blocks[b..nb-1]` contains at least one `call.rt` to a `u64` runtime builtin.
[[nodiscard]] AlVal xa_word_u64_has_call_blks(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_word_u64_has_call_insts(
    xa_air_blk_insts(al_vec_ref(blocks, b)),
    int64_t{0},
    al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))
  ))) {
    return true;
  } else {
    return xa_word_u64_has_call_blks(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when `insts[i..n-1]` contains a `call.rt` to a `u64` runtime builtin.
[[nodiscard]] AlVal xa_word_u64_has_call_insts(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call.rt") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      al_truthy(xa_word_u64_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
      return true;
    } else {
      return xa_word_u64_has_call_insts(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when `fn`'s blocks are free of handlers, regions, `h.case` and `wproof` attributes so peeling is sound.
[[nodiscard]] AlVal xa_word_u64_peel_clean_blks(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      (!(al_truthy(xa_word_u64_peel_clean_insts(insts, int64_t{0}, al_len(insts)))))) {
      return nullptr;
    } else {
      return xa_word_u64_peel_clean_blks(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// True when `insts[i..n-1]` contains no catch/arena/case ops or instruction-level `blk-ref`s.
[[nodiscard]] AlVal xa_word_u64_peel_clean_insts(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit") ||
      al_equal(op, "h.case") ||
      (!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "wproof")))) ||
      (al_len(xa_air_h2l_mark_inst_blkrefs(args, AlMap{})) > int64_t{0})) {
      return nullptr;
    } else {
      return xa_word_u64_peel_clean_insts(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Collect all incoming edge argument lists to `target` from terminators of `blocks[b..nb-1]`.
[[nodiscard]] AlVal xa_word_u64_peel_edges(auto blocks, auto b, auto nb, auto target, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_word_u64_peel_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      target,
      al_if(al_is_null(term), [&]() { return acc; }, [&]() { return xa_word_u64_peel_term_edges(xa_air_term_args(term), target, acc); })
    );
  }
}

/// Collect `blk-ref` argument lists targeting `target` inside a terminator operand list.
[[nodiscard]] AlVal xa_word_u64_peel_term_edges(auto ops, auto target, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) &&
      al_eq(al_head(o), al_sym("blk-ref")) &&
      al_equal(al_nth(int64_t{1}, o), target)) {
      return xa_word_u64_peel_term_edges(al_tail(ops), target, al_cons(al_nth(int64_t{2}, o), acc));
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_word_u64_peel_term_edges(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), target, acc);
    } else {
      return xa_word_u64_peel_term_edges(al_tail(ops), target, acc);
    }
  }
}

/// True when `vname` is defined by a canonical `u64` producer call in `blocks`.
[[nodiscard]] AlVal xa_word_u64_peel_prod_p(auto vname, auto valtbl, auto blocks) {
  const auto ve = xa_air_v_val_entry(vname, valtbl);
  if (al_is_null(ve) ||
    (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
    (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
    (al_nth(int64_t{3}, ve) < int64_t{0}) ||
    (al_nth(int64_t{4}, ve) < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(
      xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
      al_nth(int64_t{4}, ve)
    );
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    return al_and(
      al_equal(op, "call.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
              [&]() -> AlVal {
                return al_or(
                  xa_word_u64_canon_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))),
                  [&]() -> AlVal {
                    return al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_bytes_u64_at");
                  }
                );
              }
            );
          }
        );
      }
    );
  }
}

/// True when parameter `j` (`pnm`) receives only canonical u64 producers/constants/self across all back-edges `edges`,
/// with at least one real `u64` producer edge.
[[nodiscard]] AlVal xa_word_u64_peel_param_ok(auto edges, auto j, auto pnm, auto valtbl, auto blocks, auto dkmap, auto saw_prod) {
  if (al_is_null(edges)) {
    return saw_prod;
  } else {
    const auto args = al_head(edges);
    const auto a = al_if((j < xa_list_len(args)), [&]() { return al_nth(j, args); }, [&]() { return nullptr; });
    const auto tg = xa_air_v_op_tag(a);
    if (al_is_null(a)) {
      return nullptr;
    } else if (!(al_is_null(xa_word_u64_const_canon(a, valtbl, blocks, dkmap)))) {
      return xa_word_u64_peel_param_ok(al_tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod);
    } else if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return xa_word_u64_peel_param_ok(al_tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod);
    } else if (al_eq(tg, al_sym("var")) &&
      al_truthy(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks))) {
      return xa_word_u64_peel_param_ok(al_tail(edges), j, pnm, valtbl, blocks, dkmap, true);
    } else {
      return nullptr;
    }
  }
}

/// True when parameter `j` (`pnm`) of `b1` needs entry-iteration peeling because `entry-args[j]` from a preheader
/// block 0 is neither a canonical `u64` constant nor a canonical `u64` producer (otherwise Pass B already unboxes it).
// local
[[nodiscard]] AlVal xa_word_u64_peel_entry_needs_p(auto entry_args, auto j, auto valtbl, auto blocks, auto dkmap) {
  if (al_is_null(entry_args)) {
    return true;
  } else {
    const auto a = al_if((j < xa_list_len(entry_args)), [&]() { return al_nth(j, entry_args); }, [&]() { return nullptr; });
    const auto tg = xa_air_v_op_tag(a);
    return ((!al_is_null(a)) &&
      al_is_null(xa_word_u64_const_canon(a, valtbl, blocks, dkmap)) &&
      (!(al_eq(tg, al_sym("var")) &&
        al_truthy(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks)))));
  }
}

/// True when at least one `val` parameter of the loop header satisfies `xa-word-u64-peel-param-ok` and needs peeling.
[[nodiscard]] AlVal xa_word_u64_peel_any_param(auto ps, auto j, auto edges, auto entry_args, auto valtbl, auto blocks, auto dkmap) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_equal(al_str(al_nth(int64_t{1}, p)), "val") &&
      al_truthy(xa_word_u64_peel_param_ok(
        edges,
        j,
        al_nth(int64_t{0}, p),
        valtbl,
        blocks,
        dkmap,
        nullptr
      )) &&
      al_truthy(xa_word_u64_peel_entry_needs_p(entry_args, j, valtbl, blocks, dkmap))) {
      return true;
    } else {
      return xa_word_u64_peel_any_param(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        entry_args,
        valtbl,
        blocks,
        dkmap
      );
    }
  }
}

/// Pick a collision-free clone suffix `_u<k>` disjoint from all names in `valtbl` and `blkidx`.
[[nodiscard]] AlVal xa_word_u64_peel_sfx(auto k, auto valtbl, auto blkidx) {
  const auto s = al_cat("_u", al_str(k));
  if (al_truthy(xa_word_u64_peel_sfx_free_p(al_map_keys(valtbl), s)) &&
    al_truthy(xa_word_u64_peel_sfx_free_p(al_map_keys(blkidx), s))) {
    return s;
  } else {
    return xa_word_u64_peel_sfx(al_fx_add(k, int64_t{1}), valtbl, blkidx);
  }
}

/// True when no string in `ks` ends with suffix `s`.
[[nodiscard]] AlVal xa_word_u64_peel_sfx_free_p(auto ks, auto s) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    const auto ls = al_len(s);
    return (al_is_str(k) && (al_len(k) >= ls) && al_string_eq_at(k, al_fx_sub(al_len(k), ls), s));
  }())) {
    return nullptr;
  } else {
    return xa_word_u64_peel_sfx_free_p(al_tail(ks), s);
  }
}

/// Build `(bmap . vmap)` renaming every block name, block parameter and instruction destination in `blocks[b..nb-1]`.
[[nodiscard]] AlVal xa_word_u64_peel_maps(auto blocks, auto b, auto nb, auto sfx, auto bmap, auto vmap) {
  if (b >= nb) {
    return al_cons(bmap, vmap);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = xa_air_blk_name(blk);
    const auto bm1 = xa_sb_put(bn, al_cat(bn, sfx), bmap);
    const auto vm1 = xa_word_u64_peel_add_ps(xa_air_blk_params(blk), sfx, vmap);
    const auto insts = xa_air_blk_insts(blk);
    const auto vm2 = xa_word_u64_peel_add_is(insts, int64_t{0}, al_len(insts), sfx, vm1);
    return xa_word_u64_peel_maps(blocks, al_fx_add(b, int64_t{1}), nb, sfx, bm1, vm2);
  }
}

/// Add renamed block parameters to `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_add_ps(auto ps, auto sfx, auto vmap) {
  if (al_is_null(ps)) {
    return vmap;
  } else {
    return xa_word_u64_peel_add_ps(
      al_tail(ps),
      sfx,
      xa_sb_put(
        al_nth(int64_t{0}, al_head(ps)),
        al_cat(al_nth(int64_t{0}, al_head(ps)), sfx),
        vmap
      )
    );
  }
}

/// Add renamed instruction destinations in `insts[i..n-1]` to `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_add_is(auto insts, auto i, auto n, auto sfx, auto vmap) {
  if (i >= n) {
    return vmap;
  } else {
    return xa_word_u64_peel_add_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      sfx,
      xa_word_u64_peel_add_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), sfx, vmap)
    );
  }
}

/// Add renamed destinations `ds` to `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_add_ds(auto ds, auto sfx, auto vmap) {
  if (al_is_null(ds)) {
    return vmap;
  } else {
    return xa_word_u64_peel_add_ds(
      al_tail(ds),
      sfx,
      xa_sb_put(
        al_nth(int64_t{0}, al_head(ds)),
        al_cat(al_nth(int64_t{0}, al_head(ds)), sfx),
        vmap
      )
    );
  }
}

/// Rename peer references inside fact list `fs` through `vmap` (dropping any peer fact whose peer is absent).
[[nodiscard]] AlVal xa_word_u64_peel_facts(auto fs, auto vmap, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    if (!al_truthy(xa_air_fact_peer_p(f))) {
      return xa_word_u64_peel_facts(al_tail(fs), vmap, al_cons(f, acc));
    } else if (al_equal(al_head(f), "len-of")) {
      const auto nv = xa_sb_get_val(al_nth(int64_t{1}, f), vmap);
      return xa_word_u64_peel_facts(
        al_tail(fs),
        vmap,
        al_if(al_is_null(nv), [&]() { return acc; }, [&]() { return al_cons(al_list("len-of", nv), acc); })
      );
    } else {
      return xa_word_u64_peel_facts(al_tail(fs), vmap, acc);
    }
  }
}

/// Rename a flat operand list (no nested `blk-ref`/`sw-arm`, e.g., `blk-ref` argument list) through `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_vops(auto ops, auto vmap, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    return xa_word_u64_peel_vops(
      al_tail(ops),
      vmap,
      al_cons([&]() -> AlVal {
        if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
          const auto nv = xa_sb_get_val(al_nth(int64_t{1}, o), vmap);
          if (al_is_null(nv)) {
            return o;
          } else {
            return al_list(al_sym("var"), nv);
          }
        } else {
          return o;
        }
      }(), acc)
    );
  }
}

/// Rename one `blk-ref` operand through `bmap`/`vmap` (`full-p` = clone; nil = redirect `e-name` only).
[[nodiscard]] AlVal xa_word_u64_peel_bref(auto o, auto bmap, auto vmap, auto e_name, auto full_p) {
  const auto tn = al_nth(int64_t{1}, o);
  const auto nt = al_if((al_truthy(full_p) || al_equal(tn, e_name)), [&]() { return xa_sb_get_val(tn, bmap); }, [&]() { return tn; });
  const auto na = al_if(al_truthy(full_p), [&]() { return xa_word_u64_peel_vops(al_nth(int64_t{2}, o), vmap, nullptr); }, [&]() { return al_nth(int64_t{2}, o); });
  return al_list(
    al_sym("blk-ref"),
    al_if(al_is_null(nt), [&]() { return tn; }, [&]() { return nt; }),
    na
  );
}

/// Rename operand list `ops` through `bmap` and `vmap` (`full-p` = clone; nil = redirect `e-name` only).
[[nodiscard]] AlVal xa_word_u64_peel_ops(auto ops, auto bmap, auto vmap, auto e_name, auto full_p, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    if (al_truthy(full_p) && al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
      const auto nv = xa_sb_get_val(al_nth(int64_t{1}, o), vmap);
      return xa_word_u64_peel_ops(
        al_tail(ops),
        bmap,
        vmap,
        e_name,
        full_p,
        al_cons(al_if(al_is_null(nv), [&]() { return o; }, [&]() { return al_list(al_sym("var"), nv); }), acc)
      );
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_word_u64_peel_ops(
        al_tail(ops),
        bmap,
        vmap,
        e_name,
        full_p,
        al_cons(xa_word_u64_peel_bref(o, bmap, vmap, e_name, full_p), acc)
      );
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_word_u64_peel_ops(
        al_tail(ops),
        bmap,
        vmap,
        e_name,
        full_p,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          xa_word_u64_peel_bref(al_nth(int64_t{2}, o), bmap, vmap, e_name, full_p)
        ), acc)
      );
    } else {
      return xa_word_u64_peel_ops(al_tail(ops), bmap, vmap, e_name, full_p, al_cons(o, acc));
    }
  }
}

/// Clone block parameter list `ps` through `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_ps(auto ps, auto vmap, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nv = xa_sb_get_val(al_nth(int64_t{0}, p), vmap);
    return xa_word_u64_peel_ps(
      al_tail(ps),
      vmap,
      al_cons(al_list(
        al_if(al_is_null(nv), [&]() { return al_nth(int64_t{0}, p); }, [&]() { return nv; }),
        al_nth(int64_t{1}, p),
        xa_word_u64_peel_facts(al_nth(int64_t{2}, p), vmap, nullptr)
      ), acc)
    );
  }
}

/// Convert an instruction vector `v[i..n-1]` into a plain list for `xa-air-l-build-blks-loop`.
[[nodiscard]] AlVal xa_word_u64_vec_to_list(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_word_u64_vec_to_list(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Clone instruction vector `insts[i..n-1]` through `bmap` and `vmap`, returning an instruction list.
[[nodiscard]] AlVal xa_word_u64_peel_is(auto insts, auto i, auto n, auto bmap, auto vmap, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto nds = xa_word_u64_peel_ds(xa_air_inst_dsts(ins), vmap, nullptr);
    const auto nargs = xa_word_u64_peel_ops(xa_air_inst_args(ins), bmap, vmap, "", true, nullptr);
    const auto nfs = xa_word_u64_peel_facts(xa_air_inst_facts(ins), vmap, nullptr);
    return xa_word_u64_peel_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bmap,
      vmap,
      al_cons(xa_air_mk_inst(
        nds,
        xa_air_inst_op(ins),
        nargs,
        nfs,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Clone instruction destination list `ds` through `vmap`.
[[nodiscard]] AlVal xa_word_u64_peel_ds(auto ds, auto vmap, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nv = xa_sb_get_val(al_nth(int64_t{0}, d), vmap);
    return xa_word_u64_peel_ds(
      al_tail(ds),
      vmap,
      al_cons(al_list(
        al_if(al_is_null(nv), [&]() { return al_nth(int64_t{0}, d); }, [&]() { return nv; }),
        al_nth(int64_t{1}, d)
      ), acc)
    );
  }
}

/// Drop `"loop-header"` from an attribute list when peeling block 0 into an entry preheader.
[[nodiscard]] AlVal xa_word_u64_drop_lh(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_equal(al_str(al_head(attrs)), "loop-header")) {
    return xa_word_u64_drop_lh(al_tail(attrs), acc);
  } else {
    return xa_word_u64_drop_lh(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Rewrite blocks `b..nb-1` for iteration 0 (redirecting `e-name` edges to cloned loop header), returning raw block list.
[[nodiscard]] AlVal xa_word_u64_peel_orig(auto blocks, auto b, auto nb, auto bmap, auto e_name, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, AlMap{}, e_name, nullptr, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto ats = al_if(al_equal(xa_air_blk_name(blk), e_name), [&]() { return xa_word_u64_drop_lh(xa_air_blk_attrs(blk), nullptr); }, [&]() { return xa_air_blk_attrs(blk); });
    return xa_word_u64_peel_orig(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bmap,
      e_name,
      al_cons(al_list(
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_word_u64_vec_to_list(
          xa_air_blk_insts(blk),
          int64_t{0},
          al_len(xa_air_blk_insts(blk)),
          nullptr
        ),
        ntm,
        ats
      ), acc)
    );
  }
}

/// Clone blocks `b..nb-1` into the raw-u64 hot loop body.
[[nodiscard]] AlVal xa_word_u64_peel_clone(auto blocks, auto b, auto nb, auto bmap, auto vmap, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = xa_sb_get_val(xa_air_blk_name(blk), bmap);
    const auto ps = xa_word_u64_peel_ps(xa_air_blk_params(blk), vmap, nullptr);
    const auto is = xa_word_u64_peel_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      bmap,
      vmap,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, vmap, "", true, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_word_u64_peel_clone(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bmap,
      vmap,
      al_cons(al_list(bn, ps, is, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

/// Extract `(b1-name . entry-args)` when block 0 is a straight-line preheader unconditionally jumping to block 1.
// local
[[nodiscard]] AlVal xa_word_u64_peel_pre0_args(auto blocks, auto nb) {
  if (nb < int64_t{2}) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blocks);
    const auto tm0 = xa_air_blk_term(b0);
    const auto ta = [&]() -> AlVal {
      if ((!al_is_null(tm0)) &&
        al_equal(al_str(xa_air_term_op(tm0)), "jump") &&
        al_is_null(xa_air_term_attrs(tm0))) {
        return xa_air_term_args(tm0);
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(ta) &&
      al_is_null(al_tail(ta)) &&
      al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(al_head(ta)), xa_air_blk_name(al_at_c<1>(blocks))) &&
      al_is_pair(xa_air_v_op_arg2(al_head(ta))) &&
      (xa_list_len(xa_air_v_op_arg2(al_head(ta))) == xa_list_len(xa_air_blk_params(al_at_c<1>(blocks))))) {
      return xa_air_v_op_arg2(al_head(ta));
    } else {
      return nullptr;
    }
  }
}

/// Peel 1 entry iteration of a small (`<= 16` loop blocks) self-tail-recursive loop at block 0 (or at block 1 behind a
/// straight-line entry preheader such as `ptwc_pre0`) carrying at least one canonical `u64` accumulator, turning the
/// first iteration into a 1-time validation preheader and the cloned header into a non-entry `loop-header` whose `u64`
/// parameters unbox completely into raw `i64` GPRs.
[[nodiscard]] AlVal xa_word_u64_peel_entry(auto fn, auto dkmap) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((nb < int64_t{1}) ||
    (nb > int64_t{17}) ||
    (!(al_truthy(xa_word_u64_has_call_blks(blocks, int64_t{0}, nb)))) ||
    (!(al_truthy(xa_word_u64_peel_clean_blks(blocks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blocks);
    const auto e0_edges = xa_word_u64_peel_edges(blocks, int64_t{0}, nb, xa_air_blk_name(b0), nullptr);
    const auto entry_args = al_if(al_is_null(e0_edges), [&]() { return xa_word_u64_peel_pre0_args(blocks, nb); }, [&]() { return nullptr; });
    const auto use_b1 = (!al_is_null(entry_args));
    const auto hbid = (al_truthy(use_b1) ? int64_t{1} : int64_t{0});
    if (al_fx_sub(nb, hbid) > int64_t{16}) {
      return fn;
    } else {
      const auto hb = al_vec_ref(blocks, hbid);
      const auto e_name = xa_air_blk_name(hb);
      const auto ps0 = xa_air_blk_params(hb);
      const auto edges = al_if(al_truthy(use_b1), [&]() { return xa_word_u64_peel_edges(blocks, int64_t{1}, nb, e_name, nullptr); }, [&]() { return e0_edges; });
      if (al_is_null(ps0) ||
        al_is_null(edges) ||
        (!(al_truthy(xa_word_u64_peel_any_param(
          ps0,
          int64_t{0},
          edges,
          entry_args,
          xa_air_fn_valtbl(fn),
          blocks,
          dkmap
        ))))) {
        return fn;
      } else {
        const auto sfx = xa_word_u64_peel_sfx(int64_t{0}, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn));
        const auto maps = xa_word_u64_peel_maps(blocks, hbid, nb, sfx, AlMap{}, AlMap{});
        const auto orig0 = xa_word_u64_peel_orig(blocks, hbid, nb, al_head(maps), e_name, nullptr);
        const auto orig = [&]() -> AlVal {
          if (al_truthy(use_b1)) {
            return al_cons(al_list(
              xa_air_blk_name(b0),
              xa_air_blk_params(b0),
              xa_word_u64_vec_to_list(
                xa_air_blk_insts(b0),
                int64_t{0},
                al_len(xa_air_blk_insts(b0)),
                nullptr
              ),
              xa_air_blk_term(b0),
              xa_air_blk_attrs(b0)
            ), orig0);
          } else {
            return orig0;
          }
        }();
        const auto raw = xa_append_fast(
          orig,
          xa_word_u64_peel_clone(blocks, hbid, nb, al_head(maps), al_tail(maps), nullptr)
        );
        const auto bi = xa_air_l_build_blks_loop(
          raw,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          AlMap{},
          nullptr,
          int64_t{0},
          AlMap{}
        );
        return xa_air_mk_fn(
          xa_air_fn_name(fn),
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
          al_nth(int64_t{1}, bi),
          al_nth(int64_t{2}, bi),
          al_nth(int64_t{3}, bi),
          xa_air_fn_attrs(fn)
        );
      }
    }
  }
}

/// Classify an AIR-H instruction as a `u64` box-elision producer: `'canon` (always in `[0, 2^64 - 1]`),
/// `'signed` (raw 64-bit two's complement, elidable only when every use is a `u64` consumer), `'to-i64`
/// (`rt_b_u64_to_i64`, also feeds `rt_fbip_i64_vec_set`), or nil.
[[nodiscard]] AlVal xa_word_u64_prod_kind(auto ins, auto subst, auto kmap, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  if (!(al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_truthy([&]() -> AlVal {
      const auto ty = xa_air_v_dst_type(al_head(dsts));
      return (al_is_null(ty) || al_equal(ty, "val"));
    }()) &&
    al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap")))) {
    return nullptr;
  } else {
    const auto orig_args = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(orig_args, subst);
    const auto cname = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
    const auto n = xa_list_len(args);
    if (al_truthy(xa_word_u64_canon_rt_p(cname)) &&
      ((al_truthy(xa_word_u64_rt1_p(cname)) &&
          (n == int64_t{2}) &&
          al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) ||
        (al_truthy(xa_word_u64_rt2_p(cname)) &&
          (n == int64_t{3}) &&
          al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
          al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")))) {
      return al_sym("canon");
    } else if (al_equal(cname, "rt_b_u64_to_i64") &&
      (n == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("to-i64");
    } else if (al_equal(cname, "rt_b_bytes_u64_at") &&
      (n == int64_t{3}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
      al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, nullptr, orig_args, args, kmap, "string"))) {
      return al_sym("canon");
    } else if (al_equal(cname, "rt_b_bytes_i64_at") &&
      (n == int64_t{3}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
      al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, nullptr, orig_args, args, kmap, "string"))) {
      return al_sym("signed");
    } else if (al_equal(cname, "rt_b_f64_to_bits") &&
      (n == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, nullptr, orig_args, args, kmap, "f64"))) {
      return al_sym("canon");
    } else if (al_eq(xa_air_h2l_tvec_ref_kind(
        cname,
        args,
        orig_args,
        dsts,
        xa_air_inst_attrs(ins),
        kmap,
        valtbl
      ), al_sym("i64")) &&
      ((!(al_equal(cname, "rt_b_at"))) ||
        al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, nullptr, orig_args, args, kmap, "i64-vec")))) {
      return al_sym("signed");
    } else {
      return nullptr;
    }
  }
}

/// Collect `(def-blk canon-set cands signed-set)` over all instructions in `blocks[b..nb-1]`.
[[nodiscard]] AlVal xa_word_u64_scan_prods(auto blocks, auto b, auto nb, auto subst, auto kmap, auto valtbl, auto def_blk, auto canon_set, auto cands, auto signed_set) {
  if (b >= nb) {
    return al_list(def_blk, canon_set, cands, signed_set);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_word_u64_scan_prods_is(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      subst,
      kmap,
      valtbl,
      def_blk,
      canon_set,
      cands,
      signed_set
    );
    return xa_word_u64_scan_prods(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      subst,
      kmap,
      valtbl,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Collect `u64` producer candidates within block `b`'s instruction vector.
[[nodiscard]] AlVal xa_word_u64_scan_prods_is(auto insts, auto i, auto n, auto b, auto subst, auto kmap, auto valtbl, auto def_blk, auto canon_set, auto cands, auto signed_set) {
  if (i >= n) {
    return al_list(def_blk, canon_set, cands, signed_set);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto pk = xa_word_u64_prod_kind(ins, subst, kmap, valtbl);
    if (al_is_null(pk)) {
      return xa_word_u64_scan_prods_is(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        subst,
        kmap,
        valtbl,
        def_blk,
        canon_set,
        cands,
        signed_set
      );
    } else {
      const auto d = al_head(al_head(xa_air_inst_dsts(ins)));
      return xa_word_u64_scan_prods_is(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        subst,
        kmap,
        valtbl,
        xa_sb_put(d, b, def_blk),
        al_if(al_eq(pk, al_sym("canon")), [&]() { return xa_sb_put(d, true, canon_set); }, [&]() { return canon_set; }),
        al_cons(d, cands),
        al_if((al_eq(pk, al_sym("signed")) || al_eq(pk, al_sym("to-i64"))), [&]() { return xa_sb_put(d, true, signed_set); }, [&]() { return signed_set; })
      );
    }
  }
}

/// Classify an AIR-H instruction as an inline `u64` consumer: `'u1` (arg 1, mod-2^64 or [-2^63, 2^64-1]), `'u2`
/// (args 1 & 2, mod-2^64), `'b2f` (arg 1 of `rt_b_bits_to_f64`, requires canonical [0, 2^64-1]), `'push` (arg 2 of
/// `rt_fbip_strbuf_push_u64`), `'iset` (arg 3 of `rt_fbip_i64_vec_set`, requires signed [-2^63, 2^63-1]), or nil.
[[nodiscard]] AlVal xa_word_u64_cons_kind(auto op, auto args, auto dsts, auto attrs, auto valtbl) {
  if (!(al_equal(op, "call.rt") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_is_null(xa_air_v_get_attr(attrs, "cap")))) {
    return nullptr;
  } else {
    const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
    const auto n = xa_list_len(args);
    const auto has_d = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      (!(al_is_null(al_nth(int64_t{0}, al_head(dsts))))));
    if (al_truthy(has_d) &&
      al_truthy(xa_word_u64_rt1_p(cn)) &&
      (n == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("u1");
    } else if (al_truthy(has_d) &&
      al_truthy(xa_word_u64_rt2_p(cn)) &&
      (n == int64_t{3}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
      return al_sym("u2");
    } else if (al_truthy(has_d) &&
      al_equal(cn, "rt_fbip_strbuf_push_u64") &&
      (n == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
      return al_sym("push");
    } else if (al_truthy(has_d) &&
      al_equal(cn, "rt_b_bits_to_f64") &&
      (n == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("b2f");
    } else if (al_truthy(has_d) &&
      al_truthy(xa_word_rt_bitop_p(cn)) &&
      (n == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("u1");
    } else if (al_truthy(has_d) &&
      al_equal(cn, "rt_fbip_i64_vec_set") &&
      (n == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val")) {
      return al_sym("iset");
    } else {
      return nullptr;
    }
  }
}

/// Candidate non-entry block params (`b >= 1`, non-handler, not in `irefs`, `type == "val"`, not in `fp-conv`),
/// returning `(cands . bparams-map)` where `cands` maps `pnm -> b`.
[[nodiscard]] AlVal xa_word_u64_param_cands(auto blocks, auto b, auto nb, auto emap, auto irefs, auto fp_conv, auto cands) {
  if (b >= nb) {
    return cands;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = xa_air_blk_name(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto edges = xa_sb_get_val(bn, emap);
    const auto ok = al_and(
      al_is_pair(ps),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(edges),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_sb_get_val(bn, irefs)),
                  [&]() -> AlVal {
                    return xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps));
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_word_u64_param_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      emap,
      irefs,
      fp_conv,
      al_if(al_truthy(ok), [&]() { return xa_word_u64_add_bcands(ps, b, fp_conv, cands); }, [&]() { return cands; })
    );
  }
}

/// Add `"val"` parameters of block `b` not in `fp-conv` into candidate map `cands`.
[[nodiscard]] AlVal xa_word_u64_add_bcands(auto ps, auto b, auto fp_conv, auto cands) {
  if (al_is_null(ps)) {
    return cands;
  } else {
    const auto p = al_head(ps);
    return xa_word_u64_add_bcands(
      al_tail(ps),
      b,
      fp_conv,
      [&]() -> AlVal {
        if (al_equal(al_str(al_nth(int64_t{1}, p)), "val") &&
          (!(al_truthy(xa_sb_has_p(al_nth(int64_t{0}, p), fp_conv))))) {
          return xa_sb_put(al_nth(int64_t{0}, p), b, cands);
        } else {
          return cands;
        }
      }()
    );
  }
}

/// True when edge argument `a` from source block `sb` is provably canonical `u64` under current `ucands`.
[[nodiscard]] AlVal xa_word_u64_edge_ok_p(auto a, auto sb, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto blocks, auto dkmap) {
  const auto cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap);
  if (al_eq(cc, al_sym("fix"))) {
    return true;
  } else if (al_eq(cc, al_sym("big"))) {
    return true;
  } else if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
    return nullptr;
  } else {
    const auto rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, int64_t{0});
    if (al_truthy(xa_sb_has_p(rv, ucands))) {
      return true;
    } else if (al_truthy(xa_sb_has_p(rv, canon_set))) {
      const auto db = xa_sb_get_val(rv, def_blk);
      return ((!al_is_null(db)) && (db <= sb));
    } else {
      return nullptr;
    }
  }
}

/// One greatest-fixpoint pass pruning any candidate parameter in `ucands` whose incoming edges do not all pass
/// canonical `u64` values. Returns `(ucands . changed)`.
[[nodiscard]] AlVal xa_word_u64_edge_prune(auto blocks, auto b, auto nb, auto emap, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto dkmap, auto chg) {
  if (b >= nb) {
    return al_cons(ucands, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto edges = xa_sb_get_val(xa_air_blk_name(blk), emap);
    const auto r = [&]() -> AlVal {
      if (al_is_pair(ps) && al_is_pair(edges)) {
        return xa_word_u64_edge_prune_ps(
          ps,
          int64_t{0},
          edges,
          subst,
          def_blk,
          canon_set,
          ucands,
          valtbl,
          blocks,
          dkmap,
          chg
        );
      } else {
        return al_cons(ucands, chg);
      }
    }();
    return xa_word_u64_edge_prune(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      emap,
      subst,
      def_blk,
      canon_set,
      al_head(r),
      valtbl,
      dkmap,
      al_tail(r)
    );
  }
}

/// Prune parameters of one block against its incoming edge list `edges`.
[[nodiscard]] AlVal xa_word_u64_edge_prune_ps(auto ps, auto j, auto edges, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto blocks, auto dkmap, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(ucands, chg);
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(ps));
    if (!(al_truthy(xa_sb_has_p(pnm, ucands)))) {
      return xa_word_u64_edge_prune_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        subst,
        def_blk,
        canon_set,
        ucands,
        valtbl,
        blocks,
        dkmap,
        chg
      );
    } else if (al_truthy(xa_word_u64_edges_all_ok(
      edges,
      j,
      subst,
      def_blk,
      canon_set,
      ucands,
      valtbl,
      blocks,
      dkmap
    ))) {
      return xa_word_u64_edge_prune_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        subst,
        def_blk,
        canon_set,
        ucands,
        valtbl,
        blocks,
        dkmap,
        chg
      );
    } else {
      return xa_word_u64_edge_prune_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        subst,
        def_blk,
        canon_set,
        al_del(ucands, pnm),
        valtbl,
        blocks,
        dkmap,
        true
      );
    }
  }
}

/// True when every `(src-blk . arg-list)` in `edges` passes a canonical `u64` at parameter index `j`.
[[nodiscard]] AlVal xa_word_u64_edges_all_ok(auto edges, auto j, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto blocks, auto dkmap) {
  if (al_is_null(edges)) {
    return true;
  } else if (al_truthy(xa_word_u64_edge_ok_p(
    al_nth(j, al_tail(al_head(edges))),
    al_head(al_head(edges)),
    subst,
    def_blk,
    canon_set,
    ucands,
    valtbl,
    blocks,
    dkmap
  ))) {
    return xa_word_u64_edges_all_ok(
      al_tail(edges),
      j,
      subst,
      def_blk,
      canon_set,
      ucands,
      valtbl,
      blocks,
      dkmap
    );
  } else {
    return nullptr;
  }
}

/// Iterate `xa-word-u64-edge-prune` to fixpoint.
[[nodiscard]] AlVal xa_word_u64_edge_fix(auto blocks, auto nb, auto emap, auto subst, auto def_blk, auto canon_set, auto ucands, auto valtbl, auto dkmap) {
  const auto r = xa_word_u64_edge_prune(
    blocks,
    int64_t{1},
    nb,
    emap,
    subst,
    def_blk,
    canon_set,
    ucands,
    valtbl,
    dkmap,
    nullptr
  );
  if (al_truthy(al_tail(r))) {
    return xa_word_u64_edge_fix(
      blocks,
      nb,
      emap,
      subst,
      def_blk,
      canon_set,
      al_head(r),
      valtbl,
      dkmap
    );
  } else {
    return al_head(r);
  }
}

/// Collect every candidate param in `ucands` used boxed in `stk` into `acc` (either `bad` outside `er` or per-block `bm`).
[[nodiscard]] AlVal xa_word_u64_mark_box(auto stk, auto subst, auto ucands, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto o = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(o)) {
      return xa_word_u64_mark_box(rem, subst, ucands, acc);
    } else if (al_eq(al_head(o), al_sym("var"))) {
      const auto rv = xa_air_h2l_resolve_var(al_nth(int64_t{1}, o), subst, int64_t{0});
      return xa_word_u64_mark_box(
        rem,
        subst,
        ucands,
        al_if(al_truthy(xa_sb_has_p(rv, ucands)), [&]() { return xa_sb_put(rv, true, acc); }, [&]() { return acc; })
      );
    } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_word_u64_mark_box(xa_append_fast(al_nth(int64_t{2}, o), rem), subst, ucands, acc);
    } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_word_u64_mark_box(al_cons(al_nth(int64_t{2}, o), rem), subst, ucands, acc);
    } else {
      return xa_word_u64_mark_box(rem, subst, ucands, acc);
    }
  }
}

/// Scan all blocks for uses of `ucands`, mirroring `xa-air-h2l-fp-scan-blks`: returns `(bad deps rets mat r1)`,
/// where `mat` maps each exit-region block name (`er[bn]`) to the candidates it uses boxed and `r1` maps each
/// single-value `(ret p)` block name to `p`, ready for `xa-air-h2l-fp-ev-bad`.
[[nodiscard]] AlVal xa_word_u64_scan_puses(auto blocks, auto b, auto nb, auto subst, auto valtbl, auto ucands, auto kmap, auto bpm, auto er, auto bad, auto deps, auto rets, auto mat, auto r1) {
  if (b >= nb) {
    return al_list(bad, deps, rets, mat, r1);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = xa_air_blk_name(blk);
    const auto is = xa_air_blk_insts(blk);
    const auto exit_p = xa_sb_has_p(bn, er);
    const auto bad1 = xa_word_u64_scan_puses_is(
      is,
      int64_t{0},
      al_len(is),
      subst,
      valtbl,
      ucands,
      kmap,
      al_if(al_truthy(exit_p), [&]() { return AlMap{}; }, [&]() { return bad; })
    );
    const auto tm = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ret1 = (al_equal(top, "ret") &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")));
    const auto rv = al_if(al_truthy(ret1), [&]() { return xa_air_h2l_resolve_var(xa_air_v_op_arg1(al_head(targs)), subst, int64_t{0}); }, [&]() { return nullptr; });
    const auto r = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return al_cons(bad1, deps);
      } else if (al_truthy(ret1) && al_truthy(xa_sb_has_p(rv, ucands))) {
        return al_cons(bad1, deps);
      } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
        return xa_word_u64_scan_tm_ops(targs, subst, ucands, bpm, bad1, deps);
      } else {
        return al_cons(xa_word_u64_mark_box(targs, subst, ucands, bad1), deps);
      }
    }();
    const auto bm = al_if(al_truthy(exit_p), [&]() { return al_head(r); }, [&]() { return nullptr; });
    return xa_word_u64_scan_puses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      subst,
      valtbl,
      ucands,
      kmap,
      bpm,
      er,
      al_if(al_truthy(exit_p), [&]() { return bad; }, [&]() { return al_head(r); }),
      al_tail(r),
      al_if((al_truthy(ret1) && al_truthy(xa_sb_has_p(rv, ucands))), [&]() { return xa_sb_put(rv, true, rets); }, [&]() { return rets; }),
      al_if((al_is_null(bm) || (al_len(bm) == int64_t{0})), [&]() { return mat; }, [&]() { return xa_sb_put(bn, al_map_keys(bm), mat); }),
      al_if((al_truthy(ret1) && al_truthy(xa_sb_has_p(rv, ucands))), [&]() { return xa_sb_put(bn, rv, r1); }, [&]() { return r1; })
    );
  }
}

/// Scan instructions `insts[i..n-1]` for boxed uses of `ucands` (selected params are canonical `[0, 2^64-1]`, so
/// `'u1`, `'u2`, `'b2f`, and `'push` arg 2 consume them unboxed, while `'iset` requires signed and counts as boxed).
[[nodiscard]] AlVal xa_word_u64_scan_puses_is(auto insts, auto i, auto n, auto subst, auto valtbl, auto ucands, auto kmap, auto bad) {
  if (i >= n) {
    return bad;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto oargs = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(oargs, subst);
    const auto ck = [&]() -> AlVal {
      if (al_equal(op, "h.check") &&
        al_truthy(xa_air_h2l_check_known_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
          al_nth(int64_t{1}, args),
          kmap
        ))) {
        return al_sym("skip");
      } else {
        return xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl);
      }
    }();
    const auto box_ops = [&]() -> AlVal {
      if (al_eq(ck, al_sym("skip")) ||
        al_eq(ck, al_sym("u1")) ||
        al_eq(ck, al_sym("u2")) ||
        al_eq(ck, al_sym("b2f"))) {
        return nullptr;
      } else if (al_eq(ck, al_sym("push"))) {
        return al_list(al_nth(int64_t{1}, oargs));
      } else {
        return oargs;
      }
    }();
    const auto nbad = al_if(al_is_null(box_ops), [&]() { return bad; }, [&]() { return xa_word_u64_mark_box(box_ops, subst, ucands, bad); });
    return xa_word_u64_scan_puses_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      subst,
      valtbl,
      ucands,
      kmap,
      nbad
    );
  }
}

/// Walk terminator operands of `jump`/`br`/`switch` tracking `ucands` edge dependencies and boxed uses.
[[nodiscard]] AlVal xa_word_u64_scan_tm_ops(auto ops, auto subst, auto ucands, auto bpm, auto bad, auto deps) {
  if (al_is_null(ops)) {
    return al_cons(bad, deps);
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      const auto r = xa_word_u64_scan_edge_deps(
        al_nth(int64_t{2}, o),
        xa_sb_get_val(al_nth(int64_t{1}, o), bpm),
        subst,
        ucands,
        bad,
        deps
      );
      return xa_word_u64_scan_tm_ops(al_tail(ops), subst, ucands, bpm, al_head(r), al_tail(r));
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_word_u64_scan_tm_ops(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        subst,
        ucands,
        bpm,
        bad,
        deps
      );
    } else {
      return xa_word_u64_scan_tm_ops(
        al_tail(ops),
        subst,
        ucands,
        bpm,
        xa_word_u64_mark_box(al_list(o), subst, ucands, bad),
        deps
      );
    }
  }
}

/// Walk one `blk-ref` edge's arguments against target params `qs`, adding `p -> q` deps for `ucands`.
[[nodiscard]] AlVal xa_word_u64_scan_edge_deps(auto args, auto qs, auto subst, auto ucands, auto bad, auto deps) {
  if (al_is_null(args)) {
    return al_cons(bad, deps);
  } else {
    const auto a = al_head(args);
    const auto q = al_if(al_is_pair(qs), [&]() { return al_head(qs); }, [&]() { return nullptr; });
    const auto qnm = al_if(al_is_pair(q), [&]() { return al_nth(int64_t{0}, q); }, [&]() { return nullptr; });
    if ((!al_is_null(qnm)) && al_truthy(xa_sb_has_p(qnm, ucands))) {
      const auto rv = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, int64_t{0}); }, [&]() { return nullptr; });
      const auto nd = al_if(((!al_is_null(rv)) && al_truthy(xa_sb_has_p(rv, ucands))), [&]() { return xa_sb_put(rv, al_cons(qnm, xa_sb_get_val(rv, deps)), deps); }, [&]() { return deps; });
      return xa_word_u64_scan_edge_deps(al_tail(args), al_tail(qs), subst, ucands, bad, nd);
    } else {
      return xa_word_u64_scan_edge_deps(
        al_tail(args),
        al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
        subst,
        ucands,
        xa_word_u64_mark_box(al_list(a), subst, ucands, bad),
        deps
      );
    }
  }
}

/// Filter exit-block `mat` lists (`bname -> list of params`) to only kept parameters in `kset`.
[[nodiscard]] AlVal xa_word_u64_filter_umat(auto ks, auto mat, auto kset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto bn = al_head(ks);
    const auto ps = xa_word_u64_filter_names(xa_sb_get_val(bn, mat), kset, nullptr);
    return xa_word_u64_filter_umat(
      al_tail(ks),
      mat,
      kset,
      al_if(al_is_null(ps), [&]() { return acc; }, [&]() { return xa_sb_put(bn, ps, acc); })
    );
  }
}

/// Keep elements of `ps` present in `kset`.
[[nodiscard]] AlVal xa_word_u64_filter_names(auto ps, auto kset, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_word_u64_filter_names(
      al_tail(ps),
      kset,
      al_if(al_truthy(xa_sb_has_p(al_head(ps), kset)), [&]() { return al_cons(al_head(ps), acc); }, [&]() { return acc; })
    );
  }
}

/// True when edge argument `a` entering a box-reaching parameter (`need`) preserves `eq` identity without a memo:
/// fixnum constant (`< 2^60`, immediate), another kept param, or an elided canonical producer (not in `mb`).
/// Rejects `>= 2^60` static BigInt constants and non-elided producers whose pre-existing heap box could be `eq`-compared.
[[nodiscard]] AlVal xa_word_u64_eq_edge_ok_p(auto a, auto subst, auto canon_set, auto kset, auto mb, auto valtbl, auto blocks, auto dkmap) {
  const auto cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap);
  if (al_eq(cc, al_sym("fix"))) {
    return true;
  } else if (al_eq(cc, al_sym("big"))) {
    return nullptr;
  } else if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
    return nullptr;
  } else {
    const auto rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, int64_t{0});
    return al_or(
      xa_sb_has_p(rv, kset),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(rv, canon_set),
          [&]() -> AlVal {
            return (!(al_truthy(xa_sb_has_p(rv, mb))));
          }
        );
      }
    );
  }
}

/// True when every incoming edge at param index `j` passes an `eq`-safe argument.
[[nodiscard]] AlVal xa_word_u64_eq_edges_ok(auto edges, auto j, auto subst, auto canon_set, auto kset, auto mb, auto valtbl, auto blocks, auto dkmap) {
  if (al_is_null(edges)) {
    return true;
  } else if (al_truthy(xa_word_u64_eq_edge_ok_p(
    al_nth(j, al_tail(al_head(edges))),
    subst,
    canon_set,
    kset,
    mb,
    valtbl,
    blocks,
    dkmap
  ))) {
    return xa_word_u64_eq_edges_ok(
      al_tail(edges),
      j,
      subst,
      canon_set,
      kset,
      mb,
      valtbl,
      blocks,
      dkmap
    );
  } else {
    return nullptr;
  }
}

/// Prune any parameter in `need` (kept params reaching a box event) that receives an edge violating `eq`-identity.
[[nodiscard]] AlVal xa_word_u64_eq_prune_blks(auto blocks, auto b, auto nb, auto emap, auto subst, auto canon_set, auto need, auto kset, auto mb, auto valtbl, auto dkmap, auto chg) {
  if (b >= nb) {
    return al_cons(kset, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto edges = xa_sb_get_val(xa_air_blk_name(blk), emap);
    const auto r = [&]() -> AlVal {
      if (al_is_pair(ps) && al_is_pair(edges)) {
        return xa_word_u64_eq_prune_ps(
          ps,
          int64_t{0},
          edges,
          subst,
          canon_set,
          need,
          kset,
          mb,
          valtbl,
          blocks,
          dkmap,
          chg
        );
      } else {
        return al_cons(kset, chg);
      }
    }();
    return xa_word_u64_eq_prune_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      emap,
      subst,
      canon_set,
      need,
      al_head(r),
      mb,
      valtbl,
      dkmap,
      al_tail(r)
    );
  }
}

/// Check parameters of one block against `need` and `eq`-safety.
[[nodiscard]] AlVal xa_word_u64_eq_prune_ps(auto ps, auto j, auto edges, auto subst, auto canon_set, auto need, auto kset, auto mb, auto valtbl, auto blocks, auto dkmap, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(kset, chg);
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(ps));
    if ((!(al_truthy(xa_sb_has_p(pnm, need)))) ||
      (!(al_truthy(xa_sb_has_p(pnm, kset)))) ||
      al_truthy(xa_word_u64_eq_edges_ok(edges, j, subst, canon_set, kset, mb, valtbl, blocks, dkmap))) {
      return xa_word_u64_eq_prune_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        subst,
        canon_set,
        need,
        kset,
        mb,
        valtbl,
        blocks,
        dkmap,
        chg
      );
    } else {
      return xa_word_u64_eq_prune_ps(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        subst,
        canon_set,
        need,
        al_del(kset, pnm),
        mb,
        valtbl,
        blocks,
        dkmap,
        true
      );
    }
  }
}

/// Iterate `must-box` + `eq`-identity pruning to fixpoint; returns `(kset . mb)`.
[[nodiscard]] AlVal xa_word_u64_eq_fix(auto blocks, auto nb, auto emap, auto subst, auto def_blk, auto canon_set, auto signed_set, auto kmap, auto bpm, auto valtbl, auto dkmap, auto deps, auto rets, auto mat, auto mbox, auto kset) {
  const auto mb = xa_word_u64_scan_elide(
    blocks,
    int64_t{0},
    nb,
    valtbl,
    subst,
    def_blk,
    canon_set,
    signed_set,
    kmap,
    kset,
    bpm,
    mbox
  );
  const auto need0 = xa_air_h2l_fp_mat_cands(al_map_keys(mat), mat, rets);
  const auto need = [&]() -> AlVal {
    if (al_len(kset) == int64_t{0}) {
      return AlMap{};
    } else {
      return xa_air_h2l_fp_memo_fix(
        al_map_keys(kset),
        deps,
        kset,
        xa_air_h2l_fp_only_kept(al_map_keys(need0), kset, AlMap{})
      );
    }
  }();
  const auto pr = [&]() -> AlVal {
    if (al_len(need) == int64_t{0}) {
      return al_cons(kset, nullptr);
    } else {
      return xa_word_u64_eq_prune_blks(
        blocks,
        int64_t{1},
        nb,
        emap,
        subst,
        canon_set,
        need,
        kset,
        mb,
        valtbl,
        dkmap,
        nullptr
      );
    }
  }();
  if (al_truthy(al_tail(pr))) {
    return xa_word_u64_eq_fix(
      blocks,
      nb,
      emap,
      subst,
      def_blk,
      canon_set,
      signed_set,
      kmap,
      bpm,
      valtbl,
      dkmap,
      deps,
      rets,
      mat,
      mbox,
      xa_air_h2l_fp_prune_fix(deps, al_head(pr))
    );
  } else {
    return al_cons(kset, mb);
  }
}

/// Assign fresh raw `i64` parameter names for every selected `u64` parameter in `names`; returns `(uconv . st)`.
[[nodiscard]] AlVal xa_word_u64_param_names(auto names, auto uconv, auto st) {
  if (al_is_null(names)) {
    return al_cons(uconv, st);
  } else {
    const auto rr = xa_air_h2l_fresh_val(st);
    return xa_word_u64_param_names(
      al_tail(names),
      xa_sb_put(al_head(names), al_head(rr), uconv),
      al_tail(rr)
    );
  }
}

/// Mark a `u64` consumer operand as `must-box` if it crosses back across blocks (`db > b`), aliases differently,
/// or lacks the required domain set (`req-set`: `canon-set` for `bits->f64`, `signed-set` for `i64-vec-set`, else nil).
[[nodiscard]] AlVal xa_word_u64_mark_arg(auto opnd, auto orig_op, auto b, auto def_blk, auto req_set, auto must_box) {
  const auto mb0 = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(orig_op), al_sym("var")) &&
      ((!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) ||
        (!(al_equal(xa_air_v_op_arg1(orig_op), xa_air_v_op_arg1(opnd)))))) {
      return xa_sb_put(xa_air_v_op_arg1(orig_op), true, must_box);
    } else {
      return must_box;
    }
  }();
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return mb0;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto db = xa_sb_get_val(vn, def_blk);
    if (al_is_null(db) ||
      (db > b) ||
      ((!al_is_null(req_set)) && (!(al_truthy(xa_sb_has_p(vn, req_set)))))) {
      return xa_sb_put(vn, true, mb0);
    } else {
      return mb0;
    }
  }
}

/// Scan all instructions & terminators of `blocks[b..nb-1]` to compute `must-box` for `u64` box elision.
[[nodiscard]] AlVal xa_word_u64_scan_elide(auto blocks, auto b, auto nb, auto valtbl, auto subst, auto def_blk, auto canon_set, auto signed_set, auto kmap, auto uconv, auto bpm, auto must_box) {
  if (b >= nb) {
    return must_box;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto mb1 = xa_word_u64_scan_elide_is(
      is,
      int64_t{0},
      al_len(is),
      b,
      valtbl,
      subst,
      def_blk,
      canon_set,
      signed_set,
      kmap,
      must_box
    );
    const auto tm = xa_air_blk_term(blk);
    const auto mb2 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return mb1;
      } else if (al_len(uconv) == int64_t{0}) {
        return xa_air_h2l_mark_vars_stk(xa_air_term_args(tm), subst, mb1);
      } else {
        return xa_air_h2l_fp_mark_term(xa_air_term_args(tm), b, subst, def_blk, uconv, bpm, mb1);
      }
    }();
    return xa_word_u64_scan_elide(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      subst,
      def_blk,
      canon_set,
      signed_set,
      kmap,
      uconv,
      bpm,
      mb2
    );
  }
}

/// Scan one block's instructions `insts[i..n-1]` for non-`u64` or domain-mismatched uses of box-elidable producers.
[[nodiscard]] AlVal xa_word_u64_scan_elide_is(auto insts, auto i, auto n, auto b, auto valtbl, auto subst, auto def_blk, auto canon_set, auto signed_set, auto kmap, auto must_box) {
  if (i >= n) {
    return must_box;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto oargs = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(oargs, subst);
    const auto ck = [&]() -> AlVal {
      if (al_equal(op, "h.check") &&
        al_truthy(xa_air_h2l_check_known_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
          al_nth(int64_t{1}, args),
          kmap
        ))) {
        return al_sym("skip");
      } else {
        return xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl);
      }
    }();
    const auto nmb = [&]() -> AlVal {
      if (al_eq(ck, al_sym("skip"))) {
        return must_box;
      } else if (al_eq(ck, al_sym("u1"))) {
        return xa_word_u64_mark_arg(
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, oargs),
          b,
          def_blk,
          nullptr,
          must_box
        );
      } else if (al_eq(ck, al_sym("b2f"))) {
        return xa_word_u64_mark_arg(
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, oargs),
          b,
          def_blk,
          canon_set,
          must_box
        );
      } else if (al_eq(ck, al_sym("u2"))) {
        return xa_word_u64_mark_arg(
          al_nth(int64_t{2}, args),
          al_nth(int64_t{2}, oargs),
          b,
          def_blk,
          nullptr,
          xa_word_u64_mark_arg(
            al_nth(int64_t{1}, args),
            al_nth(int64_t{1}, oargs),
            b,
            def_blk,
            nullptr,
            must_box
          )
        );
      } else if (al_eq(ck, al_sym("push"))) {
        return xa_word_u64_mark_arg(
          al_nth(int64_t{2}, args),
          al_nth(int64_t{2}, oargs),
          b,
          def_blk,
          nullptr,
          xa_air_h2l_mark_vars_stk(al_list(al_nth(int64_t{1}, oargs)), subst, must_box)
        );
      } else if (al_eq(ck, al_sym("iset"))) {
        return xa_word_u64_mark_arg(
          al_nth(int64_t{3}, args),
          al_nth(int64_t{3}, oargs),
          b,
          def_blk,
          signed_set,
          xa_air_h2l_mark_vars_stk(
            al_list(al_nth(int64_t{1}, oargs), al_nth(int64_t{2}, oargs)),
            subst,
            must_box
          )
        );
      } else {
        return xa_air_h2l_mark_vars_stk(oargs, subst, must_box);
      }
    }();
    return xa_word_u64_scan_elide_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      valtbl,
      subst,
      def_blk,
      canon_set,
      signed_set,
      kmap,
      nmb
    );
  }
}

/// Resolve exit-region box events without memo parameters: unlike f64, u64 params carry no memo box, so every
/// `p -> q` edge in `er` propagates unboxed ancestry (empty `mat` to `fp-rdeps`) and any clashing final-region
/// candidate also stays boxed (empty `ercs` to `fp-mat-bad`).
[[nodiscard]] AlVal xa_word_u64_ev_bad(auto us, auto mat, auto r1, auto blocks, auto nb, auto blkidx, auto bpm, auto er, auto subst, auto cands, auto pdef, auto bad) {
  const auto es = xa_air_h2l_fp_edges(blocks, int64_t{0}, nb, subst, nullptr);
  const auto ncap = xa_air_h2l_fp_set_add(
    al_map_keys(pdef),
    xa_air_h2l_fp_set_add(al_map_keys(cands), AlMap{})
  );
  const auto cb = xa_air_h2l_fp_cand_blks(
    blocks,
    int64_t{0},
    nb,
    cands,
    er,
    xa_air_h2l_merge_maps(al_map_keys(pdef), pdef, AlMap{}),
    AlMap{}
  );
  const auto anc = xa_air_h2l_fp_anc_map(
    xa_air_h2l_fp_evs_of(us, mat, r1, nullptr),
    xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, AlMap{}, AlMap{}),
    AlMap{}
  );
  const auto al = xa_air_h2l_fp_al_fix(
    es,
    bpm,
    er,
    cands,
    ncap,
    al_head(cb),
    blkidx,
    al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, blkidx)),
    AlMap{}
  );
  return xa_air_h2l_fp_mat_bad(
    us,
    mat,
    r1,
    anc,
    al,
    cands,
    AlMap{},
    blocks,
    blkidx,
    er,
    al_cons(bad, AlMap{})
  );
}

/// Analyze one AIR-H function for `u64` block-parameter unboxing and producer box elision; installs `elide-u64`
/// and `u64map` seed on `st` and returns `(up . st1)` where `up` is `(uconv bpm umat)` or nil.
[[nodiscard]] AlVal xa_word_u64_init(auto blocks, auto nb, auto blkidx, auto escan, auto kmap, auto subst, auto valtbl, auto dkmap, auto has_reg, auto fp_conv, auto st) {
  if (!(al_truthy(xa_word_u64_has_call_blks(blocks, int64_t{0}, nb)))) {
    return al_cons(nullptr, st);
  } else {
    const auto pi = xa_word_u64_scan_prods(
      blocks,
      int64_t{0},
      nb,
      subst,
      kmap,
      valtbl,
      AlMap{},
      AlMap{},
      nullptr,
      AlMap{}
    );
    const auto def_blk = al_nth(int64_t{0}, pi);
    const auto canon_set = al_nth(int64_t{1}, pi);
    const auto cands = al_nth(int64_t{2}, pi);
    const auto signed_set = al_nth(int64_t{3}, pi);
    const auto bpm = xa_air_h2l_fp_bparams(blocks, int64_t{0}, nb, AlMap{});
    const auto uc0 = [&]() -> AlVal {
      if (al_truthy(has_reg)) {
        return AlMap{};
      } else {
        return xa_word_u64_param_cands(
          blocks,
          int64_t{1},
          nb,
          al_head(escan),
          al_tail(escan),
          fp_conv,
          AlMap{}
        );
      }
    }();
    const auto uc1 = [&]() -> AlVal {
      if (al_len(uc0) == int64_t{0}) {
        return uc0;
      } else {
        return xa_word_u64_edge_fix(
          blocks,
          nb,
          al_head(escan),
          subst,
          def_blk,
          canon_set,
          uc0,
          valtbl,
          dkmap
        );
      }
    }();
    const auto sr = [&]() -> AlVal {
      if (al_len(uc1) == int64_t{0}) {
        return al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{});
      } else {
        const auto er = xa_air_h2l_fp_er(blocks, nb, al_tail(escan), AlMap{});
        const auto ur = xa_word_u64_scan_puses(
          blocks,
          int64_t{0},
          nb,
          subst,
          valtbl,
          uc1,
          kmap,
          bpm,
          er,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto mat = al_nth(int64_t{3}, ur);
        const auto r1 = al_nth(int64_t{4}, ur);
        const auto us = al_map_keys(xa_air_h2l_fp_set_add(al_map_keys(r1), xa_air_h2l_fp_set_add(al_map_keys(mat), AlMap{})));
        const auto bm = [&]() -> AlVal {
          if (al_list_empty(us)) {
            return al_cons(al_nth(int64_t{0}, ur), AlMap{});
          } else {
            return xa_word_u64_ev_bad(
              us,
              mat,
              r1,
              blocks,
              nb,
              blkidx,
              bpm,
              er,
              subst,
              uc1,
              def_blk,
              al_nth(int64_t{0}, ur)
            );
          }
        }();
        const auto k0 = xa_air_h2l_fp_prune_fix(
          al_nth(int64_t{1}, ur),
          xa_air_h2l_fp_keep(al_map_keys(uc1), al_head(bm), al_nth(int64_t{1}, ur), AlMap{})
        );
        return al_list(k0, al_nth(int64_t{1}, ur), al_nth(int64_t{2}, ur), mat, al_tail(bm));
      }
    }();
    const auto eqr = xa_word_u64_eq_fix(
      blocks,
      nb,
      al_head(escan),
      subst,
      def_blk,
      canon_set,
      signed_set,
      kmap,
      bpm,
      valtbl,
      dkmap,
      al_nth(int64_t{1}, sr),
      al_nth(int64_t{2}, sr),
      al_nth(int64_t{3}, sr),
      al_nth(int64_t{4}, sr),
      al_nth(int64_t{0}, sr)
    );
    const auto kset = al_head(eqr);
    const auto mb = al_tail(eqr);
    const auto umat = [&]() -> AlVal {
      if (al_len(kset) == int64_t{0}) {
        return AlMap{};
      } else {
        return xa_word_u64_filter_umat(
          al_map_keys(al_nth(int64_t{3}, sr)),
          al_nth(int64_t{3}, sr),
          kset,
          AlMap{}
        );
      }
    }();
    const auto elide = xa_air_h2l_build_elide_set(cands, mb, AlMap{});
    const auto st1 = xa_air_h2l_st_set_elideu64(st, elide);
    if (al_len(kset) == int64_t{0}) {
      return al_cons(nullptr, st1);
    } else {
      const auto nr = xa_word_u64_param_names(al_map_keys(kset), AlMap{}, st1);
      const auto uconv = al_head(nr);
      const auto st2 = xa_air_h2l_st_set_u64map(al_tail(nr), uconv);
      return al_cons(al_list(uconv, bpm, umat), st2);
    }
  }
}

/// Replace selected `u64` block parameters in `ps` with their raw `i64` parameter names.
[[nodiscard]] AlVal xa_word_u64_block_params(auto ps, auto uconv, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto raw = xa_sb_get_val(al_nth(int64_t{0}, p), uconv);
    return xa_word_u64_block_params(
      al_tail(ps),
      uconv,
      al_cons(al_if(al_is_null(raw), [&]() { return p; }, [&]() { return al_list(raw, "i64", nullptr); }), acc)
    );
  }
}

/// Helper for `xa-air-h2l-blks-loop`: apply both `fp` and `up` block parameter rewrites, open block `bname`,
/// and run exit-block materializations. Returns `(list st1 bvt)`.
[[nodiscard]] AlVal xa_word_u64_blk_setup(auto bname, auto bparams0, auto battrs, auto b, auto fp, auto up, auto seed, auto valtbl, auto st) {
  const auto bp1 = al_if(al_is_null(fp), [&]() { return bparams0; }, [&]() { return xa_air_h2l_fp_block_params(bparams0, al_nth(int64_t{0}, fp), nullptr, nullptr); });
  const auto bp2 = al_if(al_is_null(up), [&]() { return bp1; }, [&]() { return xa_word_u64_block_params(bp1, al_nth(int64_t{0}, up), nullptr); });
  const auto st0 = xa_air_h2l_open_blk(bname, bp2, battrs, xa_air_h2l_vs_enter(b, st));
  const auto st1a = al_if((b == int64_t{0}), [&]() { return xa_air_h2l_st_set_f64map(st0, seed); }, [&]() { return st0; });
  const auto fmats = al_if(al_is_null(fp), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(bname, al_nth(int64_t{3}, fp)); });
  const auto st1b = al_if(al_is_null(fmats), [&]() { return st1a; }, [&]() { return xa_air_h2l_fp_mat_blk(fmats, al_nth(int64_t{0}, fp), st1a); });
  const auto umats = al_if(al_is_null(up), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(bname, al_nth(int64_t{2}, up)); });
  const auto st1 = al_if(al_is_null(umats), [&]() { return st1b; }, [&]() { return xa_word_u64_mat_blk(umats, al_nth(int64_t{0}, up), st1b); });
  const auto bvt1 = al_if(al_is_null(fmats), [&]() { return valtbl; }, [&]() { return xa_air_h2l_fp_mat_vt(fmats, xa_air_h2l_st_subst(st1), valtbl); });
  const auto bvt = al_if(al_is_null(umats), [&]() { return bvt1; }, [&]() { return xa_air_h2l_fp_mat_vt(umats, xa_air_h2l_st_subst(st1), bvt1); });
  return al_list(st1, bvt);
}

/// Materialize each `u64` parameter in `ps` once at the top of an exit block via `rt_w1d_u64_to_val`.
[[nodiscard]] AlVal xa_word_u64_mat_blk(auto ps, auto uconv, auto st) {
  if (al_is_null(ps)) {
    return st;
  } else {
    const auto p = al_head(ps);
    const auto raw = xa_sb_get_val(p, uconv);
    if (al_is_null(raw)) {
      return xa_word_u64_mat_blk(al_tail(ps), uconv, st);
    } else {
      const auto br = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_w1d_u64_to_val"), al_list(al_sym("var"), raw)),
        st
      );
      const auto st1 = xa_air_h2l_st_set_subst(
        al_tail(br),
        xa_sb_put(p, al_head(br), xa_air_h2l_st_subst(al_tail(br)))
      );
      const auto st2 = xa_air_h2l_st_set_u64map(st1, xa_sb_put(al_head(br), raw, xa_air_h2l_st_u64map(st1)));
      return xa_word_u64_mat_blk(al_tail(ps), uconv, st2);
    }
  }
}

/// Produce a raw `i64` SSA variable for edge argument `a` entering an unboxed `u64` block parameter.
[[nodiscard]] AlVal xa_word_u64_edge_arg(auto a, auto uconv, auto valtbl, auto blocks, auto st) {
  const auto uv = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
      const auto c = xa_sb_get_val(xa_air_v_op_arg1(a), uconv);
      if (!al_is_null(c)) {
        return c;
      } else {
        return xa_word_u64_lookup(a, st);
      }
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(uv)) {
    return al_cons(al_list(al_sym("var"), uv), st);
  } else {
    const auto ci = xa_word_u64_const_i64(a, valtbl, blocks, xa_air_h2l_st_dkmap(st));
    if (al_is_pair(ci)) {
      const auto vr = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        al_list(al_list(al_sym("imm-i"), al_tail(ci)), al_list(al_sym("imm-i"), int64_t{0})),
        st
      );
      return al_cons(al_list(al_sym("var"), al_head(vr)), al_tail(vr));
    } else {
      const auto ur = xa_word_u64_unbox_op(a, a, xa_air_h2l_st_kmap(st), valtbl, blocks, st);
      if (al_eq(xa_air_v_op_tag(al_head(ur)), al_sym("var"))) {
        return ur;
      } else {
        const auto vr = xa_air_h2l_emit_fresh(
          "i64",
          "l.add",
          al_list(al_head(ur), al_list(al_sym("imm-i"), int64_t{0})),
          al_tail(ur)
        );
        return al_cons(al_list(al_sym("var"), al_head(vr)), al_tail(vr));
      }
    }
  }
}

/// Rewrite edge arguments `args` against original block parameters `qs` for selected `u64` params.
[[nodiscard]] AlVal xa_word_u64_edge_args(auto args, auto qs, auto uconv, auto valtbl, auto blocks, auto acc, auto st) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto a = al_head(args);
    const auto q = al_if(al_is_pair(qs), [&]() { return al_head(qs); }, [&]() { return nullptr; });
    if (al_is_pair(q) && al_truthy(xa_sb_has_p(al_nth(int64_t{0}, q), uconv))) {
      const auto r = xa_word_u64_edge_arg(a, uconv, valtbl, blocks, st);
      return xa_word_u64_edge_args(
        al_tail(args),
        al_tail(qs),
        uconv,
        valtbl,
        blocks,
        al_cons(al_head(r), acc),
        al_tail(r)
      );
    } else {
      return xa_word_u64_edge_args(
        al_tail(args),
        al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
        uconv,
        valtbl,
        blocks,
        al_cons(a, acc),
        st
      );
    }
  }
}

/// Rewrite terminator operands `ops` targeting blocks with unboxed `u64` parameters.
[[nodiscard]] AlVal xa_word_u64_term_ops(auto ops, auto uconv, auto bpm, auto valtbl, auto blocks, auto acc, auto st) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      const auto r = xa_word_u64_edge_args(
        al_nth(int64_t{2}, o),
        xa_sb_get_val(al_nth(int64_t{1}, o), bpm),
        uconv,
        valtbl,
        blocks,
        nullptr,
        st
      );
      return xa_word_u64_term_ops(
        al_tail(ops),
        uconv,
        bpm,
        valtbl,
        blocks,
        al_cons(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, o), al_head(r)), acc),
        al_tail(r)
      );
    } else if (al_is_pair(o) &&
      al_eq(al_head(o), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      const auto b = al_nth(int64_t{2}, o);
      const auto r = xa_word_u64_edge_args(
        al_nth(int64_t{2}, b),
        xa_sb_get_val(al_nth(int64_t{1}, b), bpm),
        uconv,
        valtbl,
        blocks,
        nullptr,
        st
      );
      return xa_word_u64_term_ops(
        al_tail(ops),
        uconv,
        bpm,
        valtbl,
        blocks,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          al_list(al_sym("blk-ref"), al_nth(int64_t{1}, b), al_head(r))
        ), acc),
        al_tail(r)
      );
    } else {
      return xa_word_u64_term_ops(al_tail(ops), uconv, bpm, valtbl, blocks, al_cons(o, acc), st);
    }
  }
}

/// Close block with terminator `term` honoring both `fp` (unboxed f64 params) and `up` (unboxed u64 params).
[[nodiscard]] AlVal xa_word_u64_close_both(auto term, auto fp, auto up, auto valtbl, auto blocks, auto st) {
  if (al_is_null(term)) {
    return xa_air_h2l_close_blk(term, st);
  } else if (al_is_null(up)) {
    if (al_is_null(fp)) {
      return xa_air_h2l_close_blk(term, st);
    } else {
      return xa_air_h2l_fp_close(term, al_nth(int64_t{0}, fp), al_nth(int64_t{2}, fp), st);
    }
  } else {
    const auto uconv = al_nth(int64_t{0}, up);
    const auto ubpm = al_nth(int64_t{1}, up);
    const auto top = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    const auto src = xa_air_term_src(term);
    const auto tattrs = xa_air_term_attrs(term);
    const auto uraw = [&]() -> AlVal {
      if (al_equal(top, "ret") &&
        al_is_pair(targs) &&
        al_is_null(al_tail(targs)) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))) {
        return xa_sb_get_val(xa_air_v_op_arg1(al_head(targs)), uconv);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(uraw)) {
      const auto br = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_w1d_u64_to_val"), al_list(al_sym("var"), uraw)),
        st
      );
      return xa_air_h2l_close_blk(
        xa_air_mk_term("ret", al_list(al_list(al_sym("var"), al_head(br))), src, tattrs),
        al_tail(br)
      );
    } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
      const auto r = xa_word_u64_term_ops(targs, uconv, ubpm, valtbl, blocks, nullptr, st);
      const auto t1 = xa_air_mk_term(xa_air_term_op(term), al_head(r), src, tattrs);
      if (al_is_null(fp)) {
        return xa_air_h2l_close_blk(t1, al_tail(r));
      } else {
        return xa_air_h2l_fp_close(t1, al_nth(int64_t{0}, fp), al_nth(int64_t{2}, fp), al_tail(r));
      }
    } else {
      if (al_is_null(fp)) {
        return xa_air_h2l_close_blk(term, st);
      } else {
        return xa_air_h2l_fp_close(term, al_nth(int64_t{0}, fp), al_nth(int64_t{2}, fp), st);
      }
    }
  }
}

/// Obtain a raw `i64` operand (`(var r)` or `(imm-i c)`) for `u64` argument `x-op`: reuses `u64map` (0 insns),
/// compile-time integer constant (0 insns), proven fixnum (`sar 3`, 1 insn), or tag-0 fast path + cold
/// `rt_w1d_val_to_low_u64`. Returns `(operand . st)`.
[[nodiscard]] AlVal xa_word_u64_unbox_op(auto x_op, auto orig_op, auto kmap, auto valtbl, auto blocks, auto st) {
  const auto uv = xa_word_u64_lookup(x_op, st);
  if (!al_is_null(uv)) {
    return al_cons(al_list(al_sym("var"), uv), st);
  } else {
    const auto ci = xa_word_u64_const_i64(x_op, valtbl, blocks, xa_air_h2l_st_dkmap(st));
    if (al_is_pair(ci)) {
      return al_cons(al_list(al_sym("imm-i"), al_tail(ci)), st);
    } else if (al_truthy(xa_air_h2l_op_is_kind_p(orig_op, kmap, "fix")) ||
      al_truthy(xa_air_h2l_op_is_kind_p(x_op, kmap, "fix")) ||
      al_truthy(xa_air_h2l_op_known_fix_p(x_op, valtbl, blocks))) {
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(wr)
      );
      return al_cons(al_list(al_sym("var"), al_head(sr)), al_tail(sr));
    } else {
      const auto src = xa_air_h2l_st_src(st);
      const auto brf = xa_air_h2l_fresh_blk(st);
      const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
      const auto jv = xa_air_h2l_fresh_val(al_tail(brj));
      const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), al_tail(jv));
      const auto tg = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(wr)
      );
      const auto is0 = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tg)), al_list(al_sym("imm-i"), int64_t{0})),
        al_tail(tg)
      );
      const auto s1 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(is0), al_head(brf), nullptr, al_head(brs), nullptr, src),
        al_tail(is0)
      );
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
        xa_air_h2l_open_blk(al_head(brf), nullptr, nullptr, s1)
      );
      const auto s2 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(al_head(brj), al_list(al_head(sr)), src),
        al_tail(sr)
      );
      const auto cr = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_w1d_val_to_low_u64"), x_op),
        xa_air_h2l_open_blk(al_head(brs), nullptr, al_list("cold"), s2)
      );
      const auto s3 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(al_head(brj), al_list(al_head(cr)), src),
        al_tail(cr)
      );
      return al_cons(al_list(al_sym("var"), al_head(jv)), xa_air_h2l_open_blk(
        al_head(brj),
        al_list(al_list(al_head(jv), "i64", nullptr)),
        nullptr,
        s3
      ));
    }
  }
}

/// Ensure `opnd` is an `i64` variable (materializing an immediate once if needed for ops requiring a `var`).
[[nodiscard]] AlVal xa_word_u64_as_var(auto opnd, auto st) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    return al_cons(xa_air_v_op_arg1(opnd), st);
  } else {
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.add",
      al_list(opnd, al_list(al_sym("imm-i"), int64_t{0})),
      st
    );
  }
}

/// Record raw `i64` `rvar` in `u64map` under `dst` and skip boxing when `dst` is in `elide-u64`; else box to
/// fixnum (when `fix-safe-p` guarantees `< 2^60`), signed `rt_w1d_i64_to_val`, or unsigned `rt_w1d_u64_to_val`.
[[nodiscard]] AlVal xa_word_u64_box_to(auto rvar, auto dst, auto fix_safe_p, auto signed_p, auto st) {
  const auto st1 = xa_word_u64_put_map(dst, rvar, signed_p, st);
  if (al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1)))) {
    return st1;
  } else if (al_truthy(fix_safe_p)) {
    const auto sh = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), rvar), al_list(al_sym("imm-i"), int64_t{3})),
      st1
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sh))),
      al_list(al_list("tag0", true)),
      al_tail(sh)
    );
  } else {
    const auto rt = (al_truthy(signed_p) ? "rt_w1d_i64_to_val" : "rt_w1d_u64_to_val");
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rt), al_list(al_sym("var"), rvar)),
      nullptr,
      st1
    );
  }
}

/// True when `rt_b_u64_*` binary op `lop` on raw operands `oa`, `ob` provably yields a result in `[0, 2^60 - 1]`.
[[nodiscard]] AlVal xa_word_u64_bin_fixsafe_p(auto lop, [[maybe_unused]] auto oa, auto ob) {
  if (al_equal(lop, "l.and") && al_eq(xa_air_v_op_tag(ob), al_sym("imm-i"))) {
    const auto m = xa_air_v_op_arg1(ob);
    return ((m >= int64_t{0}) && (m < int64_t{1152921504606846976LL}));
  } else if (al_equal(lop, "l.shr") && al_eq(xa_air_v_op_tag(ob), al_sym("imm-i"))) {
    const auto k = al_mod(xa_air_v_op_arg1(ob), int64_t{64});
    return (k >= int64_t{4});
  } else {
    return nullptr;
  }
}

/// Emit inline 64-bit rotate (`rotl-p` = left, else right): constant count `1..63` emits the exact 3-instruction
/// `l.shl`/`l.shr`/`l.or` idiom matched to 1-insn `ror`/`EXTR`/`i64.rotl` on x86-64, AArch64 and Wasm32.
[[nodiscard]] AlVal xa_word_u64_emit_rot(auto oa, auto ob, auto rotl_p, auto dst, auto st) {
  if (al_eq(xa_air_v_op_tag(ob), al_sym("imm-i"))) {
    const auto k0 = al_mod(xa_air_v_op_arg1(ob), int64_t{64});
    const auto k = al_if(al_truthy(rotl_p), [&]() { return k0; }, [&]() { return al_mod((int64_t{64} - k0), int64_t{64}); });
    if (k == int64_t{0}) {
      const auto vr = xa_word_u64_as_var(oa, st);
      return xa_word_u64_box_to(al_head(vr), dst, nullptr, nullptr, al_tail(vr));
    } else {
      const auto vr = xa_word_u64_as_var(oa, st);
      const auto xv = al_list(al_sym("var"), al_head(vr));
      const auto s1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(xv, al_list(al_sym("imm-i"), k)),
        al_tail(vr)
      );
      const auto s2 = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        al_list(xv, al_list(al_sym("imm-i"), al_fx_sub(int64_t{64}, k))),
        al_tail(s1)
      );
      const auto or1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        al_list(al_list(al_sym("var"), al_head(s1)), al_list(al_sym("var"), al_head(s2))),
        al_tail(s2)
      );
      return xa_word_u64_box_to(al_head(or1), dst, nullptr, nullptr, al_tail(or1));
    }
  } else {
    const auto vr = xa_word_u64_as_var(oa, st);
    const auto xv = al_list(al_sym("var"), al_head(vr));
    const auto k1 = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(ob, al_list(al_sym("imm-i"), int64_t{63})),
      al_tail(vr)
    );
    const auto nk = xa_air_h2l_emit_fresh(
      "i64",
      "l.sub",
      al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("var"), al_head(k1))),
      al_tail(k1)
    );
    const auto s1 = xa_air_h2l_emit_fresh(
      "i64",
      (al_truthy(rotl_p) ? "l.shl" : "l.shr"),
      al_list(xv, al_list(al_sym("var"), al_head(k1))),
      al_tail(nk)
    );
    const auto s2 = xa_air_h2l_emit_fresh(
      "i64",
      (al_truthy(rotl_p) ? "l.shr" : "l.shl"),
      al_list(xv, al_list(al_sym("var"), al_head(nk))),
      al_tail(s1)
    );
    const auto or1 = xa_air_h2l_emit_fresh(
      "i64",
      "l.or",
      al_list(al_list(al_sym("var"), al_head(s1)), al_list(al_sym("var"), al_head(s2))),
      al_tail(s2)
    );
    return xa_word_u64_box_to(al_head(or1), dst, nullptr, nullptr, al_tail(or1));
  }
}

/// Emit inline unsigned 64-bit div/rem (`l.udiv` / `l.urem`) with explicit `div0` trap unless divisor is a nonzero const.
[[nodiscard]] AlVal xa_word_u64_emit_udiv(auto lop, auto oa, auto ob, auto dst, auto st) {
  if (al_eq(xa_air_v_op_tag(ob), al_sym("imm-i")) && (!(xa_air_v_op_arg1(ob) == int64_t{0}))) {
    const auto rr = xa_air_h2l_emit_fresh("i64", lop, al_list(oa, ob), st);
    return xa_word_u64_box_to(al_head(rr), dst, nullptr, nullptr, al_tail(rr));
  } else {
    const auto src = xa_air_h2l_st_src(st);
    const auto nz = xa_air_h2l_emit_fresh(
      "b1",
      "l.ne",
      al_list(ob, al_list(al_sym("imm-i"), int64_t{0})),
      st
    );
    const auto bro = xa_air_h2l_fresh_blk(al_tail(nz));
    const auto brt = xa_air_h2l_ensure_type_trap_blk("div0", src, al_tail(bro));
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(brt);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(nz), al_head(bro), nullptr, al_head(brt), nullptr, src),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_finish_local_trap_blk("div0", al_head(brt), src, _x_th_2);
      return xa_air_h2l_open_blk(al_head(bro), nullptr, nullptr, _x_th_3);
    }();
    const auto rr = xa_air_h2l_emit_fresh("i64", lop, al_list(oa, ob), st1);
    return xa_word_u64_box_to(al_head(rr), dst, nullptr, nullptr, al_tail(rr));
  }
}

/// True when `call.rt` site `cname` is a `u64` builtin lowered inline by `xa-word-u64-emit`.
[[nodiscard]] AlVal xa_word_u64_call_p(auto cname, auto args, auto dst, auto valtbl) {
  return al_and(
    (!al_is_null(dst)),
    [&]() -> AlVal {
      return al_or(
        al_and(
          xa_word_u64_rt1_p(cname),
          [&]() -> AlVal {
            return ((xa_list_len(args) == int64_t{2}) &&
              al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val"));
          }
        ),
        [&]() -> AlVal {
          return al_and(
            xa_word_u64_rt2_p(cname),
            [&]() -> AlVal {
              return ((xa_list_len(args) == int64_t{3}) &&
                al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
                al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"));
            }
          );
        }
      );
    }
  );
}

/// Lower any inline `u64` builtin (`u64`, `u64->i64`, `u64+`..`u64>=`) directly to native AIR-L `i64` ops.
[[nodiscard]] AlVal xa_word_u64_emit(auto cname, auto args, auto orig_args, auto kmap, auto valtbl, auto blocks, auto dst, auto st) {
  if (al_truthy(xa_word_u64_rt1_p(cname))) {
    const auto ra = xa_word_u64_unbox_op(
      al_nth(int64_t{1}, args),
      al_nth(int64_t{1}, orig_args),
      kmap,
      valtbl,
      blocks,
      st
    );
    const auto oa = al_head(ra);
    const auto st1 = al_tail(ra);
    if (al_equal(cname, "rt_b_u64")) {
      if (al_eq(xa_air_v_op_tag(oa), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(oa) >= int64_t{0}) &&
        (xa_air_v_op_arg1(oa) <= int64_t{1152921504606846975LL}) &&
        (!(al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1)))))) {
        return xa_air_h2l_emit_dst(dst, "val", "h.const", al_list(oa), nullptr, st1);
      } else {
        const auto vr = xa_word_u64_as_var(oa, st1);
        return xa_word_u64_box_to(al_head(vr), dst, nullptr, nullptr, al_tail(vr));
      }
    } else if (al_equal(cname, "rt_b_u64_to_i64")) {
      if (al_eq(xa_air_v_op_tag(oa), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(oa))) &&
        (!(al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1)))))) {
        return xa_air_h2l_emit_dst(dst, "val", "h.const", al_list(oa), nullptr, st1);
      } else {
        const auto vr = xa_word_u64_as_var(oa, st1);
        return xa_word_u64_box_to(al_head(vr), dst, nullptr, true, al_tail(vr));
      }
    } else if (al_equal(cname, "rt_b_u64_not")) {
      const auto rr = xa_air_h2l_emit_fresh("i64", "l.not", al_list(oa), st1);
      return xa_word_u64_box_to(al_head(rr), dst, nullptr, nullptr, al_tail(rr));
    } else {
      const auto rr = xa_air_h2l_emit_fresh("i64", "l.bswap", al_list(oa), st1);
      return xa_word_u64_box_to(al_head(rr), dst, nullptr, nullptr, al_tail(rr));
    }
  } else {
    const auto ra = xa_word_u64_unbox_op(
      al_nth(int64_t{1}, args),
      al_nth(int64_t{1}, orig_args),
      kmap,
      valtbl,
      blocks,
      st
    );
    const auto rb = xa_word_u64_unbox_op(
      al_nth(int64_t{2}, args),
      al_nth(int64_t{2}, orig_args),
      kmap,
      valtbl,
      blocks,
      al_tail(ra)
    );
    const auto oa0 = al_head(ra);
    const auto ob0 = al_head(rb);
    const auto st2 = al_tail(rb);
    const auto blop = xa_word_u64_bin_lop(cname);
    const auto clop = xa_word_u64_cmp_lop(cname);
    if (!al_is_null(blop)) {
      const auto comm = xa_str_in(blop, "l.add", "l.mul", "l.umulh", "l.and", "l.or", "l.xor");
      const auto sw = al_and(
        comm,
        [&]() -> AlVal {
          return (al_eq(xa_air_v_op_tag(oa0), al_sym("imm-i")) &&
            (!(al_eq(xa_air_v_op_tag(ob0), al_sym("imm-i")))));
        }
      );
      const auto oa = al_if(al_truthy(sw), [&]() { return ob0; }, [&]() { return oa0; });
      const auto ob = al_if(al_truthy(sw), [&]() { return oa0; }, [&]() { return ob0; });
      const auto rr = xa_air_h2l_emit_fresh("i64", blop, al_list(oa, ob), st2);
      return xa_word_u64_box_to(
        al_head(rr),
        dst,
        xa_word_u64_bin_fixsafe_p(blop, oa, ob),
        nullptr,
        al_tail(rr)
      );
    } else if (!al_is_null(clop)) {
      const auto cr = xa_air_h2l_emit_fresh("b1", clop, al_list(oa0, ob0), st2);
      const auto tv = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-t"))), al_tail(cr));
      const auto nv = xa_air_h2l_emit_fresh(
        "val",
        "h.const",
        al_list(al_list(al_sym("imm-nil"))),
        al_tail(tv)
      );
      return xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.select",
        al_list(
          al_list(al_sym("var"), al_head(cr)),
          al_list(al_sym("var"), al_head(tv)),
          al_list(al_sym("var"), al_head(nv))
        ),
        nullptr,
        al_tail(nv)
      );
    } else if (al_equal(cname, "rt_b_u64_rotl") || al_equal(cname, "rt_b_u64_rotr")) {
      return xa_word_u64_emit_rot(oa0, ob0, al_equal(cname, "rt_b_u64_rotl"), dst, st2);
    } else if (al_equal(cname, "rt_b_u64_div") || al_equal(cname, "rt_b_u64_rem")) {
      return xa_word_u64_emit_udiv(
        (al_equal(cname, "rt_b_u64_div") ? "l.udiv" : "l.urem"),
        oa0,
        ob0,
        dst,
        st2
      );
    } else {
      const auto cop = (al_equal(cname, "rt_b_u64_add_carry") ? "l.add.c" : "l.sub.c");
      const auto sv = xa_air_h2l_fresh_val(st2);
      const auto cv = xa_air_h2l_fresh_val(al_tail(sv));
      const auto s3 = xa_air_h2l_emit(
        al_list(al_list(al_head(sv), "i64"), al_list(al_head(cv), "b1")),
        cop,
        al_list(oa0, ob0),
        nullptr,
        al_tail(cv)
      );
      const auto zr = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(cv))),
        s3
      );
      return xa_word_u64_box_to(al_head(zr), dst, true, nullptr, al_tail(zr));
    }
  }
}

/// Format an AIR-L i64 operand (`var` or `imm-i`) into a canonical key string for intra-block carry CSE, or nil.
// local
[[nodiscard]] AlVal xa_word_l_op_key(auto op) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return al_cat("v:", al_str(xa_air_v_op_arg1(op)));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(op)));
  } else {
    return nullptr;
  }
}

/// Lexicographic string `<` helper (Stage-0 compliant) for commutative operand-key ordering.
// local
[[nodiscard]] AlVal xa_word_l_str_lt(auto a, auto b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return (na < nb);
  } else if (i >= nb) {
    return nullptr;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return true;
    } else if (ca > cb) {
      return nullptr;
    } else {
      return xa_word_l_str_lt(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Canonical key for `(l.add|l.add.c a b)` (commutative) or `(l.sub|l.sub.c a b)` (ordered), or nil.
// local
[[nodiscard]] AlVal xa_word_l_addc_key(auto add_p, auto a0, auto a1) {
  const auto k0 = xa_word_l_op_key(a0);
  const auto k1 = xa_word_l_op_key(a1);
  if (al_is_null(k0) || al_is_null(k1)) {
    return nullptr;
  } else if (al_truthy(add_p) &&
    al_truthy(xa_word_l_str_lt(k1, k0, int64_t{0}, al_len(k1), al_len(k0)))) {
    return al_cat("a|", al_cat(k1, al_cat("|", k0)));
  } else {
    return al_cat((al_truthy(add_p) ? "a|" : "s|"), al_cat(k0, al_cat("|", k1)));
  }
}

/// True when `vn` is referenced by any instruction operand in `insts[i..hi)`.
// local
[[nodiscard]] AlVal xa_word_l_var_used_in_p(std::vector<AlVal> insts, int64_t i, int64_t hi, auto vn) {
  if (i >= hi) {
    return nullptr;
  } else if (al_truthy(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
    return true;
  } else {
    return xa_word_l_var_used_in_p(insts, al_fx_add(i, int64_t{1}), hi, vn);
  }
}

/// True when operand list `ops` contains `(var vn)`.
[[nodiscard]] AlVal xa_word_l_ops_has_var_p(auto ops, auto vn) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), vn)) {
    return true;
  } else {
    return xa_word_l_ops_has_var_p(al_tail(ops), vn);
  }
}

/// Zero-alloc scan: true when block vector contains any `l.add.c` or `l.sub.c` instruction.
// local
[[nodiscard]] AlVal xa_word_l_has_addc_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")) {
      return true;
    } else {
      return xa_word_l_has_addc_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Zero-alloc scan across blocks `b..nb-1` for any `l.add.c` or `l.sub.c` instruction.
// local
[[nodiscard]] AlVal xa_word_l_has_addc_blks_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_word_l_has_addc_insts_p(is, int64_t{0}, al_len(is));
  }())) {
    return true;
  } else {
    return xa_word_l_has_addc_blks_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Scan one block `insts[i..n)` for redundant `l.add`/`l.add.c` and `l.sub`/`l.sub.c` pairs sharing operands.
/// Returns `(drop-m repl-m subst chg)` where `drop-m` maps deleted indices and `repl-m` maps moved `l.add.c` indices.
// local
[[nodiscard]] AlVal xa_word_l_cse_addc_scan(std::vector<AlVal> insts, int64_t i, int64_t n, auto add_m, auto avail_m, auto drop_m, auto repl_m, auto subst, auto chg) {
  if (i >= n) {
    return al_list(drop_m, repl_m, subst, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(args) == int64_t{2})) {
      const auto dn = xa_air_v_dst_name(al_head(dsts));
      const auto k = xa_word_l_addc_key(
        al_equal(op, "l.add"),
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args)
      );
      const auto av = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(avail_m, k); });
      if (!al_is_null(av)) {
        return xa_word_l_cse_addc_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          add_m,
          avail_m,
          al_put(drop_m, i, true),
          repl_m,
          al_put(subst, dn, al_list(al_sym("var"), av)),
          true
        );
      } else if (!al_is_null(k)) {
        return xa_word_l_cse_addc_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(add_m, k, al_cons(i, dn)),
          avail_m,
          drop_m,
          repl_m,
          subst,
          chg
        );
      } else {
        return xa_word_l_cse_addc_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          add_m,
          avail_m,
          drop_m,
          repl_m,
          subst,
          chg
        );
      }
    } else if ((al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")) &&
      al_is_pair(dsts) &&
      al_is_pair(al_tail(dsts)) &&
      al_is_null(al_tail(al_tail(dsts))) &&
      al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, dsts))), "i64") &&
      (xa_list_len(args) == int64_t{2})) {
      const auto s2 = xa_air_v_dst_name(al_nth(int64_t{0}, dsts));
      const auto k = xa_word_l_addc_key(
        al_equal(op, "l.add.c"),
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args)
      );
      const auto prev = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(add_m, k); });
      if (al_is_null(prev)) {
        return xa_word_l_cse_addc_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          add_m,
          al_if(al_is_null(k), [&]() { return avail_m; }, [&]() { return al_put(avail_m, k, s2); }),
          drop_m,
          repl_m,
          subst,
          chg
        );
      } else {
        const auto j = al_head(prev);
        const auto s1 = al_tail(prev);
        const auto add1 = al_del(add_m, k);
        if (!(al_truthy(xa_word_l_var_used_in_p(insts, al_fx_add(j, int64_t{1}), i, s1)))) {
          return xa_word_l_cse_addc_scan(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            add1,
            al_put(avail_m, k, s2),
            al_put(drop_m, j, true),
            repl_m,
            al_put(subst, s1, al_list(al_sym("var"), s2)),
            true
          );
        } else {
          const auto moved = xa_air_mk_inst(
            al_list(al_list(s1, "i64"), al_nth(int64_t{1}, dsts)),
            op,
            args,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
          return xa_word_l_cse_addc_scan(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            add1,
            al_put(avail_m, k, s1),
            al_put(drop_m, i, true),
            al_put(repl_m, j, moved),
            al_put(subst, s2, al_list(al_sym("var"), s1)),
            true
          );
        }
      }
    } else {
      return xa_word_l_cse_addc_scan(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        add_m,
        avail_m,
        drop_m,
        repl_m,
        subst,
        chg
      );
    }
  }
}

/// Rebuild one block's instructions after `xa-word-l-cse-addc-scan`.
// local
[[nodiscard]] AlVal xa_word_l_cse_addc_rebuild(std::vector<AlVal> insts, int64_t i, int64_t n, auto drop_m, auto repl_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (al_has(drop_m, i)) {
    return xa_word_l_cse_addc_rebuild(insts, al_fx_add(i, int64_t{1}), n, drop_m, repl_m, acc);
  } else if (al_has(repl_m, i)) {
    return xa_word_l_cse_addc_rebuild(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      drop_m,
      repl_m,
      al_cons(al_get(repl_m, i), acc)
    );
  } else {
    return xa_word_l_cse_addc_rebuild(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      drop_m,
      repl_m,
      al_cons(al_vec_ref(insts, i), acc)
    );
  }
}

/// Walk blocks `b..nb-1`, fusing redundant `l.add`+`l.add.c` and `l.sub`+`l.sub.c` pairs in place.
// local
[[nodiscard]] AlVal xa_word_l_cse_addc_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto subst, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }),
      subst,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto sr = [&]() -> AlVal {
      if (al_truthy(xa_word_l_has_addc_insts_p(insts, int64_t{0}, ni))) {
        return xa_word_l_cse_addc_scan(
          insts,
          int64_t{0},
          ni,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          subst,
          nullptr
        );
      } else {
        return al_list(AlMap{}, AlMap{}, subst, nullptr);
      }
    }();
    if (al_truthy(al_nth(int64_t{3}, sr))) {
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_word_l_cse_addc_rebuild(
          insts,
          int64_t{0},
          ni,
          al_nth(int64_t{0}, sr),
          al_nth(int64_t{1}, sr),
          nullptr
        ),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      );
      return xa_word_l_cse_addc_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        al_nth(int64_t{2}, sr),
        al_cons(nblk, acc),
        true
      );
    } else {
      return xa_word_l_cse_addc_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        subst,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

/// Function-level CSE pass eliminating duplicate `l.add`/`l.sub` paired with `l.add.c`/`l.sub.c` on the same operands.
[[nodiscard]] AlVal xa_word_l_cse_addc_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (!(al_truthy(xa_word_l_has_addc_blks_p(blocks, int64_t{0}, nb)))) {
    return fn;
  } else {
    const auto r = xa_word_l_cse_addc_blks(blocks, int64_t{0}, nb, AlMap{}, nullptr, nullptr);
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn;
    } else {
      const auto bs0 = al_nth(int64_t{0}, r);
      const auto sub = al_nth(int64_t{1}, r);
      const auto bs1 = al_if((al_len(sub) == int64_t{0}), [&]() { return bs0; }, [&]() { return xa_air_opt_apply_subst_blks(bs0, int64_t{0}, al_len(bs0), sub, nullptr); });
      return xa_air_opt_rebuild_fn(fn, bs1);
    }
  }
}

/// Strength-reduce `l.umulh` on constant operands: exact constant fold, 0/1 -> 0, or 2^k (1..63) -> `l.shr x (64 - k)`.
/// Returns `(list 'const rv)`, `(list 'shr x-op shift)`, or nil.
[[nodiscard]] AlVal xa_word_l_sr_umulh(auto a0, auto a1, auto ca, auto cb) {
  if ((!al_is_null(ca)) &&
    (!al_is_null(cb)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(ca))) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(cb)))) {
    const auto ua = xa_air_opt_u64_wrap(al_tail(ca));
    const auto ub = xa_air_opt_u64_wrap(al_tail(cb));
    return al_list(
      al_sym("const"),
      xa_air_opt_i64_wrap(al_div((ua * ub), al_big_int("18446744073709551616")))
    );
  } else if (((!al_is_null(cb)) && al_truthy(xa_air_opt_kb_word_p(al_tail(cb)))) ||
    ((!al_is_null(ca)) && al_truthy(xa_air_opt_kb_word_p(al_tail(ca))))) {
    const auto right_p = al_and((!al_is_null(cb)), [&]() -> AlVal { return xa_air_opt_kb_word_p(al_tail(cb)); });
    const auto x_op = al_if(al_truthy(right_p), [&]() { return a0; }, [&]() { return a1; });
    const auto uc = xa_air_opt_u64_wrap(al_if(al_truthy(right_p), [&]() { return al_tail(cb); }, [&]() { return al_tail(ca); }));
    if ((uc == int64_t{0}) || (uc == int64_t{1})) {
      return al_list(al_sym("const"), int64_t{0});
    } else {
      const auto k = xa_air_opt_u64_pow2_exp(uc);
      if ((k >= int64_t{1}) && (k <= int64_t{63})) {
        return al_list(al_sym("shr"), x_op, al_fx_sub(int64_t{64}, k));
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Fold `(l.loadx (type T) base (l.add idx (i k)) (i sc) [(i d)])` to `(l.loadx (type T) base idx (i sc) (i k*sc+d))`
/// whenever `def-m` proves `idx + k` and `0 <= k*sc + d <= 2^31 - 1` (valid on x86-64, AArch64 and Wasm32).
[[nodiscard]] AlVal xa_word_l_fold_loadx_add(auto dsts, auto args, auto facts, auto isrc, auto attrs, auto def_m) {
  const auto n = xa_list_len(args);
  if ((n < int64_t{4}) ||
    (n > int64_t{5}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto di = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    if (al_is_null(di) ||
      (!(al_eq(al_head(di), al_sym("add-imm")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, di)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto k = al_nth(int64_t{2}, di);
      const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
      const auto d = [&]() -> AlVal {
        if (n == int64_t{5}) {
          if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
            return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
          } else {
            return nullptr;
          }
        } else {
          return int64_t{0};
        }
      }();
      if (al_is_null(d) ||
        (!al_is_int(k)) ||
        al_is_f64(k) ||
        (!al_is_int(sc)) ||
        (sc < int64_t{1}) ||
        (sc > int64_t{8}) ||
        (k < int64_t{-268435456}) ||
        (k > int64_t{268435456})) {
        return nullptr;
      } else {
        const auto comb = ((k * sc) + d);
        if ((comb >= int64_t{0}) && (comb <= int64_t{2147483647})) {
          return xa_air_mk_inst(
            dsts,
            "l.loadx",
            al_list(
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              al_nth(int64_t{1}, di),
              al_nth(int64_t{3}, args),
              al_list(al_sym("imm-i"), comb)
            ),
            facts,
            isrc,
            attrs
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Check whether every incoming edge slot `j` passes either `(var pname)` or one agreeing `(imm-i K)` constant.
/// Returns `(list 'imm-i K)` when all non-self incoming values match, or nil.
[[nodiscard]] AlVal xa_word_l_sc_check_imm(auto edges, auto j, auto pname, auto rep) {
  if (al_is_null(edges)) {
    return rep;
  } else {
    const auto arg = al_nth(j, al_head(edges));
    const auto tg = xa_air_v_op_tag(arg);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(arg), pname)) {
      return xa_word_l_sc_check_imm(al_tail(edges), j, pname, rep);
    } else if (al_eq(tg, al_sym("imm-i"))) {
      if (al_is_null(rep)) {
        return xa_word_l_sc_check_imm(al_tail(edges), j, pname, arg);
      } else if (al_equal(rep, arg)) {
        return xa_word_l_sc_check_imm(al_tail(edges), j, pname, rep);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Strength-reduction step for `l.umulh` inside `xa-air-opt-l-sr-insts`: folds constant pairs, 0/1 -> 0, or 2^k -> `l.shr`.
[[nodiscard]] AlVal xa_word_l_sr_umulh_step(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto a0, auto a1, auto ca, auto cb, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto ur = xa_word_l_sr_umulh(a0, a1, ca, cb);
  if (al_is_null(ur)) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else if (al_eq(al_head(ur), al_sym("const"))) {
    const auto rv = al_nth(int64_t{1}, ur);
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto ntag0 = al_if((al_mod(rv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(rv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.shr",
      al_list(al_nth(int64_t{1}, ur), al_list(al_sym("imm-i"), al_nth(int64_t{2}, ur))),
      facts,
      isrc,
      attrs
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  }
}

/// Reject replacing a block parameter carrying a `(kind K)` or `(tag T)` fact with an AIR-H `h.check` or
/// `h.refine` dst whose SSA name H2L may substitute back to its unrefined operand (erasing the fact before AIR-L).
// local
[[nodiscard]] AlVal xa_word_l_sc_hcheck_loss_p(auto pfacts, auto vfacts, auto ve) {
  return al_and(
    (xa_list_len(ve) >= int64_t{6}),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto op = al_str(al_nth(int64_t{5}, ve));
          return (al_equal(op, "h.check") || al_equal(op, "h.refine"));
        }(),
        [&]() -> AlVal {
          return al_or(
            xa_air_opt_tags_has_p(pfacts, "kind"),
            [&]() -> AlVal {
              return al_or(
                xa_air_opt_tags_has_p(pfacts, "tag"),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_opt_tags_has_p(vfacts, "kind"),
                    [&]() -> AlVal {
                      return xa_air_opt_tags_has_p(vfacts, "tag");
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

/// Resolve one block parameter `p` to an invariant dominating `'var` or an agreeing `'imm-i` constant (for raw `i64`
/// params without facts), or nil if non-trivial.
[[nodiscard]] AlVal xa_word_l_sc_resolve_param(auto pname, auto pty, auto pfacts, auto vfacts, auto edges, auto j, auto bp_set, auto b_rpo, auto rpo_num, auto valtbl, auto orig_blocks, auto mut_m, auto subst) {
  if (al_truthy(xa_air_opt_l_sc_protected_fact_p(pfacts)) ||
    al_truthy(xa_air_opt_l_sc_protected_fact_p(vfacts))) {
    return nullptr;
  } else {
    const auto rep = xa_air_opt_l_sc_check_param(edges, j, pname, nullptr);
    if ((!al_is_null(rep)) && (!(al_has(bp_set, rep)))) {
      const auto root_op = xa_air_opt_subst_resolve(al_list(al_sym("var"), rep), subst, int64_t{0});
      const auto root_nm = al_if((al_is_pair(root_op) && al_eq(al_head(root_op), al_sym("var"))), [&]() { return al_head(al_tail(root_op)); }, [&]() { return nullptr; });
      const auto ve = al_if(((!al_is_null(root_nm)) && (!(al_has(bp_set, root_nm)))), [&]() { return al_get(valtbl, root_nm); }, [&]() { return nullptr; });
      const auto def_rpo = al_if(al_is_null(ve), [&]() { return nullptr; }, [&]() { return xa_air_opt_rn_get(rpo_num, al_nth(int64_t{3}, ve)); });
      if ((!al_is_null(ve)) &&
        (!al_is_null(def_rpo)) &&
        (def_rpo < b_rpo) &&
        al_truthy(xa_air_type_eq_p(pty, al_nth(int64_t{1}, ve))) &&
        al_truthy(xa_air_opt_l_sc_facts_compat_p(pfacts, al_nth(int64_t{2}, ve))) &&
        al_truthy(xa_air_opt_l_sc_facts_compat_p(vfacts, al_nth(int64_t{2}, ve))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(al_nth(int64_t{2}, ve), "unique")))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(al_nth(int64_t{2}, ve), "young")))) &&
        (!(al_truthy(xa_word_l_sc_hcheck_loss_p(pfacts, vfacts, ve)))) &&
        al_truthy(xa_air_opt_l_sc_imm_ok_p(pname, root_nm, ve, valtbl, orig_blocks, mut_m))) {
        return root_op;
      } else if (al_is_pair(root_op) &&
        al_eq(al_head(root_op), al_sym("imm-i")) &&
        al_equal(al_str(pty), "i64") &&
        al_is_null(pfacts) &&
        al_is_null(vfacts)) {
        return root_op;
      } else {
        return nullptr;
      }
    } else if (al_equal(al_str(pty), "i64") && al_is_null(pfacts) && al_is_null(vfacts)) {
      return xa_word_l_sc_check_imm(edges, j, pname, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Track constant fixnum pass-through for `call.rt rt_b_u64` (`[0, 2^60 - 1]`) and `rt_b_u64_to_i64` in AIR-H caller
/// constant propagation (`xa-air-opt-kd-caller-consts`).
[[nodiscard]] AlVal xa_word_kd_caller_u64_const(auto dn, auto args, auto cm) {
  if (!(al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("var")))) {
    return cm;
  } else {
    const auto nm = al_str(xa_air_v_op_arg1(al_head(args)));
    const auto r = al_get(cm, xa_air_v_op_arg1(al_head(al_tail(args))));
    if (al_is_pair(r) &&
      (al_head(r) == al_tail(r)) &&
      (al_mod(al_head(r), int64_t{8}) == int64_t{0}) &&
      (al_equal(nm, "rt_b_u64_to_i64") ||
        (al_equal(nm, "rt_b_u64") &&
          (al_head(r) >= int64_t{0}) &&
          (al_head(r) <= int64_t{9223372036854775800LL})))) {
      return al_put(cm, dn, r);
    } else {
      return cm;
    }
  }
}

