// [Alien pure view (cpp) | 200 fns, 0 structs | 4 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }

/// Type aliases for common native verifier container, result, and predicate shapes.
using XanStrList = std::vector<std::string>;

using XanSymList = std::vector<AlSym>;

using XanIntList = std::vector<int64_t>;

using XanStrMap = std::unordered_map<std::string, std::string>;

using XanStrSet = std::unordered_map<std::string, bool>;

using XanSymSet = std::unordered_map<AlSym, bool>;

using XanIntSet = std::unordered_map<int64_t, bool>;

using XanIntUSet = std::unordered_map<int64_t, bool>;

using XanIntAnyUMap = std::unordered_map<int64_t, AlVal>;

using XanIntCntUMap = std::unordered_map<int64_t, int64_t>;

using XanAnyUMap = std::unordered_map<AlVal, AlVal>;

using XanStrPair = std::pair<std::string, std::string>;

using XanResPair = std::pair<bool, AlVal>;

template <typename A = AlVal>
using XanRes = std::pair<bool, A>;

template <typename A = AlVal>
using XanPred = std::function<bool(A)>;

[[nodiscard]] AlVal xan_name_sym_p(auto x);
[[nodiscard]] AlVal xan_special_decl_head_p(auto op);
[[nodiscard]] AlVal xan_pure_special_p(auto op);
[[nodiscard]] AlVal xan_has_slash_p(auto s);
[[nodiscard]] AlVal xan_hdr_param_tv(auto p);
[[nodiscard]] AlVal xan_mod_cycle_imps(auto imps, auto mods, auto visiting, auto visited, auto cur);
[[nodiscard]] AlVal xan_mod_rw_type_list(auto xs, auto cur_mod, auto local_typs, auto impenv, auto mods, auto tparams, auto acc);
[[nodiscard]] AlVal xan_mod_rw_pat_list(auto ps, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto bnd, auto acc);
[[nodiscard]] AlVal xan_mod_rw_expr(auto expr, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd);
[[nodiscard]] AlVal xan_mod_bind_syms(auto syms, auto bnd);
[[nodiscard]] AlVal xan_mod_or_type_p(auto expr, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams);
[[nodiscard]] AlVal xan_mod_rw_supers_list(auto svs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto acc);
[[nodiscard]] AlVal xan_mod_rw_assoc_decl(auto e, auto cur_mod, auto ltyps, auto impenv, auto mods);
[[nodiscard]] AlVal xan_mod_impl_tyvars(auto ps, auto acc);
[[nodiscard]] AlVal xan_mod_rw_where_cons(auto cs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tps, auto acc);
[[nodiscard]] AlVal xan_mod_rw_def_tail(auto f, auto hd, auto nhdr, auto ps1, auto bnd, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tp_set);
[[nodiscard]] AlVal xan_mod_expand_trait_exports(auto body, auto exps, auto seen, auto acc);
[[nodiscard]] AlVal xan_mod_add_new_exports(auto ms, auto exps, auto acc);
[[nodiscard]] AlVal xan_thread_pat_bind(auto pat, auto bnd);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_expr(auto expr, auto n, auto used, auto bnd);

/// Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early.
// macro
[[nodiscard]] AlVal xan_let_ok(auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("car"), al_sym("res#"))),
        al_sym("res#"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(al_sym("xan-let-ok"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Construct a (cons nil msg) error Result by concatenating two string fragments.
// macro
[[nodiscard]] AlVal xan_err_cat(auto a, auto b) {
  return al_quasiquote(sexp(al_sym("cons"), nullptr, sexp(al_sym("cat"), al_unquote(a), al_unquote(b))));
}

/// Write text to stdout without duplicating a trailing newline.
// effects: !io
[[nodiscard]] AlVal xan_write_stdout(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(s);
  }
}

/// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// effects: (!io !fs-ro)
[[nodiscard]] AlVal xan_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (!al_is_null(al_sys_stat("/dev/stderr"))) {
    if (al_at(s, int64_t{-1}) == int64_t{10}) {
      return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
    } else {
      return al_print_err(s);
    }
  } else {
    return xan_write_stdout(s);
  }
}

/// Print a formatted alien-verify CLI error to stderr and return exit code 1.
// effects: (!io !fs-ro)
[[nodiscard]] int64_t xan_err(std::string msg) {
  (void)(xan_write_stderr(al_cat("alien-verify: error: ", msg, "\n")));
  return int64_t{1};
}

/// Tail-recursively prepend reversed list elements onto a tail without stack growth.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xan_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xan_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Concatenate two lists in O(n) via tail-recursive reverse-append.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xan_append_fast(std::vector<A> xs, std::vector<A> ys) {
  return xan_rev_append(al_reverse(xs), ys);
}

/// Tail-recursively verify that every element of a list satisfies a predicate function.
template <typename A = AlVal>
[[nodiscard]] bool xan_list_all_p(XanPred<A> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xan_list_all_p(pred, al_tail(xs));
  } else {
    return false;
  }
}

/// Tail-recursively check whether some element of a list satisfies a predicate function.
template <typename A = AlVal>
[[nodiscard]] bool xan_list_any_p(XanPred<A> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xan_list_any_p(pred, al_tail(xs));
  }
}

/// Tail-recursively transform each list element through a pure function into a reversed accumulator.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xan_list_map_rev(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xan_list_map_rev(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Map a pure function over a list in linear time preserving element order.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xan_list_map(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs) {
  return xan_list_map_rev(f, xs, {});
}

/// Tail-recursive proper-list length counter returning -1 on improper/dotted lists.
[[nodiscard]] int64_t xan_proper_list_len_loop(AlVal xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xan_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Return the length of a proper list, or -1 if improper/dotted.
[[nodiscard]] int64_t xan_proper_list_len(AlVal xs) {
  return xan_proper_list_len_loop(xs, int64_t{0});
}

/// Return true if a value is a proper nil-terminated list.
[[nodiscard]] bool xan_proper_list_p(AlVal xs) {
  return (xan_proper_list_len(xs) >= int64_t{0});
}

/// Verify that every element of a proper list is a symbol.
[[nodiscard]] bool xan_all_symbols_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs))) {
    return xan_all_symbols_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form.
[[nodiscard]] AlVal xan_law_form_valid_p(auto f) {
  return al_and(
    (xan_proper_list_len(f) == int64_t{5}),
    [&]() -> AlVal {
      return al_and(
        xan_name_sym_p(al_head(al_tail(f))),
        [&]() -> AlVal {
          return xan_all_symbols_p(al_nth(int64_t{2}, f));
        }
      );
    }
  );
}

/// Compute exact BigInt absolute value for GCD and linear-combination weights.
[[nodiscard]] AlVal xan_abs(auto n) {
  if (n < int64_t{0}) {
    return (int64_t{0} - n);
  } else {
    return n;
  }
}

/// Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts.
[[nodiscard]] AlVal xan_gcd_loop(auto a, auto b) {
  if (b == int64_t{0}) {
    return a;
  } else {
    return xan_gcd_loop(b, al_mod(a, b));
  }
}

/// Exact ceiling division for d > 0 using Alien's exact floor division / and mod
[[nodiscard]] AlVal xan_ceil_div(auto a, auto d) {
  const auto q = al_div(a, d);
  const auto r = al_mod(a, d);
  if (r == int64_t{0}) {
    return q;
  } else {
    return (q + int64_t{1});
  }
}

/// Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// effects: (!fs-ro !try)
[[nodiscard]] bool xan_regular_file_p(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (!(al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    const auto st = al_at_c<1>(r);
    return ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
  }
}

/// Format a nanosecond duration as milliseconds with one decimal place.
[[nodiscard]] std::string xan_format_ms(auto dt_ns) {
  const auto safe_dt = al_if((dt_ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return dt_ns; });
  const auto tenths = al_div((safe_dt + int64_t{50000}), int64_t{100000});
  const auto whole = al_div(tenths, int64_t{10});
  const auto frac = al_mod(tenths, int64_t{10});
  return al_cat(al_str(whole), ".", al_str(frac));
}

/// Recognize a literal byte prefix without an interpreted per-byte loop.
[[nodiscard]] bool xan_str_starts_with_p(std::string s, std::string pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Return true if a literal byte substring is present.
[[nodiscard]] bool xan_str_contains_p(std::string hay, std::string needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Escape quotes, backslashes, and control characters for --json diagnostic output.
[[nodiscard]] std::string xan_json_esc_loop(std::string s, int64_t i, int64_t n, XanStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return xan_json_esc_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons([&]() -> AlVal {
        if (c == int64_t{34}) {
          return "\\\"";
        } else if (c == int64_t{92}) {
          return "\\\\";
        } else if (c == int64_t{10}) {
          return "\\n";
        } else if (c == int64_t{13}) {
          return "\\r";
        } else if (c == int64_t{9}) {
          return "\\t";
        } else if (c < int64_t{32}) {
          return " ";
        } else {
          return al_string_ref(s, i);
        }
      }(), acc)
    );
  }
}

/// Format a string as a JSON-escaped double-quoted string literal.
[[nodiscard]] std::string xan_json_str(std::string s) {
  return al_cat("\"", xan_json_esc_loop(s, int64_t{0}, al_len(s), {}), "\"");
}

/// Convert vector elements from high to low index into a list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xan_vec_to_list_loop(std::vector<A> v, int64_t i, std::vector<A> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xan_vec_to_list_loop(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), acc));
  }
}

/// Convert a vector literal into a list for AST scanning.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xan_vec_to_list(std::vector<A> v) {
  return xan_vec_to_list_loop(v, al_fx_sub(al_len(v), int64_t{1}), {});
}

/// Runtime exact domain bounds (matching compiled Alien runtime & xa_lean)
[[nodiscard]] AlVal xan_fx_min() {
  return (int64_t{0} - int64_t{1152921504606846976LL});
}

/// Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1).
[[nodiscard]] AlVal xan_fx_max() {
  return int64_t{1152921504606846975LL};
}

/// Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes.
[[nodiscard]] AlVal xan_i64_raw_min() {
  return (int64_t{0} - al_big_int("9223372036854775808"));
}

/// Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes.
[[nodiscard]] AlVal xan_i64_raw_max() {
  return int64_t{9223372036854775807LL};
}

/// Return the maximum sound runtime container length bound (2^47).
[[nodiscard]] AlVal xan_vlen_max() {
  return int64_t{140737488355328LL};
}

/// True for an exact integer literal outside the signed 64-bit range, whose only source type is the
/// arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
[[nodiscard]] bool xan_bigint_lit_p(auto v) {
  return (al_is_int(v) && ((v > xan_i64_raw_max()) || (v < xan_i64_raw_min())));
}

/// Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds.
[[nodiscard]] AlVal xan_i32_min() {
  return (int64_t{0} - int64_t{2147483648LL});
}

/// Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds.
[[nodiscard]] AlVal xan_i32_max() {
  return int64_t{2147483647};
}

/// Return the runtime maximum element count cap for i64-vec and f64-vec allocations.
[[nodiscard]] AlVal xan_i64vec_cap() {
  return int64_t{33554432};
}

/// Return the runtime maximum element count cap for i32-vec allocations.
[[nodiscard]] AlVal xan_i32vec_cap() {
  return int64_t{134217724};
}

/// Return the runtime maximum element count cap for f32-vec allocations.
[[nodiscard]] AlVal xan_f32vec_cap() {
  return int64_t{134217724};
}

/// Return the runtime maximum element count cap for u8-vec allocations.
[[nodiscard]] AlVal xan_u8vec_cap() {
  return int64_t{268435456};
}

/// Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N).
[[nodiscard]] AlVal xan_tylen_max() {
  return int64_t{1048576};
}

/// Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
/// compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
/// ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
/// (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
/// AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
/// float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
/// float literal, and is accepted).
[[nodiscard]] bool xan_has_f64_p(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_f64(x)) {
      return true;
    } else if (al_is_pair(x)) {
      return xan_has_f64_p(al_cons(al_head(x), al_cons(al_tail(x), rest)));
    } else if (al_is_vec(x)) {
      return xan_has_f64_p(xan_rev_append(al_reverse(xan_vec_to_list(x)), rest));
    } else {
      return xan_has_f64_p(rest);
    }
  }
}

/// Push vector elements onto an explicit `(expr . depth)` worklist at depth `d1` in O(1) stack.
// local
[[nodiscard]] AlVal xan_ast_depth_push_vec(auto v, int64_t i, int64_t d1, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xan_ast_depth_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      d1,
      al_cons(al_cons(al_at(v, i), d1), stk)
    );
  }
}

/// Return true when any nested list or vector in worklist `stk` exceeds nesting depth `cap` (O(1) stack).
// local
[[nodiscard]] bool xan_ast_depth_exceeds_p(auto stk, int64_t cap) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto x = al_head(item);
    const auto d = al_tail(item);
    const auto rest = al_tail(stk);
    if (d > cap) {
      return true;
    } else if (al_is_pair(x)) {
      const auto a = al_head(x);
      const auto b = al_tail(x);
      const auto s1 = al_if((al_is_pair(b) || al_is_vec(b)), [&]() { return al_cons(al_cons(b, d), rest); }, [&]() { return rest; });
      const auto s2 = al_if((al_is_pair(a) || al_is_vec(a)), [&]() { return al_cons(al_cons(a, al_fx_add(d, int64_t{1})), s1); }, [&]() { return s1; });
      return xan_ast_depth_exceeds_p(s2, cap);
    } else if (al_is_vec(x)) {
      return xan_ast_depth_exceeds_p(
        xan_ast_depth_push_vec(
          x,
          al_fx_sub(al_len(x), int64_t{1}),
          al_fx_add(d, int64_t{1}),
          rest
        ),
        cap
      );
    } else {
      return xan_ast_depth_exceeds_p(rest, cap);
    }
  }
}

/// Parses Alien source with pure `try-parse-lisp` without `!try`, enforcing a 2048 AST nesting cap and rejecting f64 literals.
[[nodiscard]] XanResPair xan_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return XanResPair{nullptr, al_cat("parse error: ", al_str(al_at_c<1>(r)))};
  } else if (xan_ast_depth_exceeds_p(al_list(al_cons(al_at_c<1>(r), int64_t{0})), int64_t{2048})) {
    return XanResPair{nullptr, "parse error: AST nesting depth exceeds maximum (2048)"};
  } else if (xan_has_f64_p(std::vector<AlVal>{al_at_c<1>(r)})) {
    return XanResPair{nullptr, "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)"};
  } else {
    return XanResPair{true, al_at_c<1>(r)};
  }
}

/// Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil.
[[nodiscard]] AlVal xan_bang_base_p(auto s) {
  return (al_equal(s, "strbuf") ||
    al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Recognize a packed vector base name that may carry a length index, as in (i64-vec N).
[[nodiscard]] AlVal xan_packed_vec_base_p(auto s) {
  return (al_equal(s, "i64-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "f64-vec"));
}

/// Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap.
[[nodiscard]] AlVal xan_tylen_lit_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= xan_tylen_max()));
}

/// Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
/// (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
[[nodiscard]] AlVal xan_tylen_len_op(auto s) {
  if (al_equal(s, "i64-vec")) {
    return al_sym("i64-vec-len");
  } else if (al_equal(s, "i32-vec")) {
    return al_sym("i32-vec-len");
  } else if (al_equal(s, "u8-vec")) {
    return al_sym("u8-vec-len");
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return al_sym("vec-len");
  } else {
    return nullptr;
  }
}

/// Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it.
[[nodiscard]] AlVal xan_unbang_type_str(auto sym) {
  const auto s = al_string_downcase(al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return sym; }));
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    const auto base = al_sub(s, int64_t{1}, al_len(s));
    if (al_truthy(xan_bang_base_p(base))) {
      return base;
    } else {
      return s;
    }
  } else {
    return s;
  }
}

/// Recognize reserved built-in type and keyword names forbidden as type parameter or alias names.
[[nodiscard]] AlVal xan_builtin_type_name_p(auto s) {
  return (al_equal(s, "any") ||
    al_equal(s, "val") ||
    al_equal(s, "t") ||
    al_equal(s, "nil") ||
    al_equal(s, "_") ||
    al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "integer") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "num") ||
    al_equal(s, "number") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol") ||
    al_equal(s, "slice") ||
    al_equal(s, "strbuf") ||
    al_equal(s, "ext-bytes") ||
    al_equal(s, "mut-bytes") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "vec") ||
    al_equal(s, "vector") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "pid") ||
    al_equal(s, "pair") ||
    al_equal(s, "list") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "?") ||
    al_equal(s, "or") ||
    al_equal(s, "&rest") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_equal(s, "values") ||
    al_equal(s, "struct") ||
    al_equal(s, "defstruct") ||
    al_equal(s, "data") ||
    al_equal(s, "type") ||
    al_equal(s, "module") ||
    al_equal(s, "import") ||
    al_equal(s, "export") ||
    al_equal(s, "__xan_nom"));
}

/// Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
/// among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
/// shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
/// PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
[[nodiscard]] bool xan_decl_reserved_type_name_p(auto s) {
  return (al_truthy(xan_builtin_type_name_p(s)) &&
    (!(al_equal(s, "num"))) &&
    (!(al_equal(s, "number"))));
}

/// Check whether a symbol names a built-in Alien primitive or container type.
[[nodiscard]] AlVal xan_known_prim_type_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = xan_unbang_type_str(sym);
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "integer") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "slice") ||
      al_equal(s, "strbuf") ||
      al_equal(s, "ext-bytes") ||
      al_equal(s, "mut-bytes") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_equal(s, "pid") ||
      al_equal(s, "any") ||
      al_equal(s, "val") ||
      al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "future"));
  }
}

/// Return true if x is a bindable name: a symbol other than nil and t.
[[nodiscard]] AlVal xan_name_sym_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
}

/// Return true if a token is the '->' return-type separator symbol.
[[nodiscard]] AlVal xan_arrow_sym_p(auto x) {
  return (al_is_sym(x) && al_equal(al_str(x), "->"));
}

/// Return true if a symbol begins with '!' (capability annotation or uniqueness sigil).
[[nodiscard]] AlVal xan_sym_bang_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
      }();
    }
  );
}

/// Validate a lowercased capability name against Alien's static capability set.
[[nodiscard]] AlVal xan_cap_name_valid_p(auto low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn") ||
    al_equal(low, "ffi"));
}

/// Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name.
[[nodiscard]] AlVal xan_eff_var_p(auto x) {
  return al_and(
    xan_name_sym_p(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto raw = al_str(x);
        return al_and(
          (al_len(raw) > int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (al_at_c<0>(raw) == int64_t{33}),
              [&]() -> AlVal {
                return al_and(
                  (!al_truthy(xan_has_slash_p(raw))),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
                      return ((!(al_equal(low, "pure"))) &&
                        (!al_truthy(xan_cap_name_valid_p(low))) &&
                        (!al_truthy(xan_bang_base_p(low))));
                    }();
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

/// Detect whether a header token is a capability annotation (!cap or (!cap ...)).
[[nodiscard]] AlVal xan_cap_form_p(auto c0) {
  return al_or(
    xan_sym_bang_p(c0),
    [&]() -> AlVal {
      return al_and(al_is_pair(c0), [&]() -> AlVal { return xan_sym_bang_p(al_head(c0)); });
    }
  );
}

/// Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects.
[[nodiscard]] AlVal xan_parse_one_cap(auto sym, auto ep_set) {
  if (!al_is_sym(sym)) {
    return xan_err_cat("Unknown capability annotation: ", al_str(sym));
  } else {
    const auto raw = al_str(sym);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return xan_err_cat("Unknown capability annotation: ", raw);
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      if (al_equal(low, "pure")) {
        return al_cons(nullptr, "Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xan_cap_name_valid_p(low))) {
        return al_cons(true, low);
      } else if (al_truthy(xan_eff_var_p(sym)) && (!al_is_null(ep_set)) && al_has(ep_set, sym)) {
        return al_cons(true, al_string_downcase(raw));
      } else {
        return xan_err_cat("Unknown capability annotation: ", raw);
      }
    }
  }
}

/// Validate and format a parenthesized list of capability annotations and in-scope effect variables.
[[nodiscard]] AlVal xan_parse_cap_list_loop(auto xs, auto hasother, auto acc, auto ep_set) {
  if (al_is_null(xs)) {
    if (al_is_null(hasother)) {
      return al_cons(nullptr, "Unknown capability annotation: empty capability list");
    } else {
      return al_cons(true, std::vector<AlVal>{
        al_sym("effect"),
        nullptr,
        al_bytes_concat(al_reverse(al_cons(")", acc))),
      });
    }
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, "Unknown capability annotation: invalid capability list");
  } else {
    return xan_let_ok(
      (pr(xan_parse_one_cap(al_head(xs), ep_set)))(),
      [&]() -> AlVal {
        const auto sep = (al_is_null(al_tail(acc)) ? "" : " ");
        const auto nacc = al_cons(al_str(al_head(xs)), al_cons(sep, acc));
        return xan_parse_cap_list_loop(al_tail(xs), true, nacc, ep_set);
      }()
    );
  }
}

/// Parse a function header capability clause into (vec cap-mode cap-err cap-spec).
[[nodiscard]] AlVal xan_parse_fn_cap_spec(auto c0, auto ep_set) {
  if (al_is_sym(c0)) {
    const auto pr = xan_parse_one_cap(c0, ep_set);
    if (al_is_null(al_head(pr))) {
      return std::vector<AlVal>{al_sym("effect"), al_tail(pr), al_str(c0)};
    } else {
      return std::vector<AlVal>{al_sym("effect"), nullptr, al_str(c0)};
    }
  } else if (al_is_pair(c0) && xan_proper_list_p(c0)) {
    const auto res = xan_parse_cap_list_loop(c0, nullptr, al_list("("), ep_set);
    if (al_is_null(al_head(res))) {
      return std::vector<AlVal>{al_sym("effect"), al_tail(res), ""};
    } else {
      return al_tail(res);
    }
  } else {
    return std::vector<AlVal>{
      al_sym("effect"),
      "Unknown capability annotation: invalid capability spec",
      "",
    };
  }
}

/// Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e).
[[nodiscard]] AlVal xan_valid_fn_eff_list_p(auto xs, auto ep_set) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto c = al_head(xs);
    if (!al_is_sym(c)) {
      return nullptr;
    } else {
      const auto raw = al_str(c);
      if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
        return nullptr;
      } else {
        const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
        if (al_truthy(xan_cap_name_valid_p(low)) ||
          (al_truthy(xan_eff_var_p(c)) && (!al_is_null(ep_set)) && al_has(ep_set, c))) {
          return xan_valid_fn_eff_list_p(al_tail(xs), ep_set);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...).
[[nodiscard]] AlVal xan_valid_fn_eff_p(auto eff, auto ep_set) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    const auto raw = al_str(eff);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      return al_or(
        al_equal(low, "pure"),
        [&]() -> AlVal {
          return al_or(
            xan_cap_name_valid_p(low),
            [&]() -> AlVal {
              return al_and(
                xan_eff_var_p(eff),
                [&]() -> AlVal {
                  return ((!al_is_null(ep_set)) && al_has(ep_set, eff));
                }
              );
            }
          );
        }
      );
    }
  } else if (al_is_pair(eff) && xan_proper_list_p(eff)) {
    return xan_valid_fn_eff_list_p(eff, ep_set);
  } else {
    return nullptr;
  }
}

/// Compare two strings lexicographically by byte value for deterministic effect-set canonicalization.
[[nodiscard]] AlVal xan_str_lt_loop(auto a, auto b, auto i, auto na, auto nb) {
  if ((i >= na) && (i >= nb)) {
    return nullptr;
  } else if (i >= na) {
    return true;
  } else if (i >= nb) {
    return nullptr;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return nullptr;
  } else {
    return xan_str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
  }
}

/// Insert a lowercased effect name into a strictly sorted deduplicated list.
[[nodiscard]] AlVal xan_insert_str_sorted(auto s, auto xs) {
  if (al_is_null(xs)) {
    return al_list(s);
  } else if (al_equal(s, al_head(xs))) {
    return xs;
  } else if (al_truthy(xan_str_lt_loop(s, al_head(xs), int64_t{0}, al_len(s), al_len(al_head(xs))))) {
    return al_cons(s, xs);
  } else {
    return al_cons(al_head(xs), xan_insert_str_sorted(s, al_tail(xs)));
  }
}

/// Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names.
[[nodiscard]] AlVal xan_norm_fn_eff_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_norm_fn_eff_list(
      al_tail(xs),
      xan_insert_str_sorted(al_string_downcase(al_str(al_head(xs))), acc)
    );
  }
}

/// Recognize the ':when' guard keyword inside match clauses.
[[nodiscard]] AlVal xan_when_kw_p(auto x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), ":when"));
}

/// Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions.
[[nodiscard]] AlVal xan_split_match_clause(auto cl) {
  if ((!al_is_pair(cl)) || (!xan_proper_list_p(cl))) {
    return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, nullptr};
  } else {
    const auto pat = al_head(cl);
    const auto rest = al_tail(cl);
    if (al_is_pair(rest) && al_truthy(xan_when_kw_p(al_head(rest)))) {
      if (al_is_pair(al_tail(rest)) && al_is_pair(al_tail(al_tail(rest)))) {
        return std::vector<AlVal>{true, pat, true, al_nth(int64_t{1}, rest), al_tail(al_tail(rest))};
      } else {
        return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, nullptr};
      }
    } else if (al_is_null(rest)) {
      return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, nullptr};
    } else {
      return std::vector<AlVal>{true, pat, nullptr, true, rest};
    }
  }
}

/// Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values.
[[nodiscard]] AlVal xan_special_head_p(auto op) {
  return al_or(xan_pure_special_p(op), [&]() -> AlVal { return xan_special_decl_head_p(op); });
}

/// Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords.
// local
[[nodiscard]] AlVal xan_special_decl_head_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("->>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("def"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("defun"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("def-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("defun-local"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("struct"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("defstruct"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("data"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("law"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("bidi-law"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("verify-theorem"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("module"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("import"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("export"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("extern-c"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("export-c"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("requires"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("ensures"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("decreases"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognize all top-level and module-level function definition heads.
[[nodiscard]] AlVal xan_def_head_p(auto hd) {
  return (al_eq(hd, al_sym("def")) ||
    al_eq(hd, al_sym("defun")) ||
    al_eq(hd, al_sym("def-")) ||
    al_eq(hd, al_sym("defun-local")));
}

/// Recognize pure special forms permitted inside verified pure expressions.
[[nodiscard]] AlVal xan_pure_special_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("quote"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("__xa_vec_lit"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("__xan_float"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("if"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("par-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("bind"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("values"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("progn"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("with-arena"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("and"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cond"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("case"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("match"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("lambda"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code.
[[nodiscard]] AlVal xan_impure_op_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto raw = al_string_downcase(al_str(sym));
    const auto s = al_if(((al_len(raw) > int64_t{7}) && al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "__xa_b_")), [&]() { return al_sub(raw, int64_t{7}, al_len(raw)); }, [&]() { return raw; });
    return (al_equal(s, "defvar") ||
      al_equal(s, "setq") ||
      al_equal(s, "while") ||
      al_equal(s, "print") ||
      al_equal(s, "print-err") ||
      al_equal(s, "write-stdout") ||
      al_equal(s, "read-file") ||
      al_equal(s, "write-file") ||
      al_equal(s, "append-file") ||
      al_equal(s, "bytes-write-file") ||
      al_equal(s, "bytes-patch-u32") ||
      al_equal(s, "read-line") ||
      al_equal(s, "mmap-file") ||
      al_equal(s, "cli-args") ||
      al_equal(s, "spawn") ||
      al_equal(s, "pmap") ||
      al_equal(s, "pmap-vec") ||
      al_equal(s, "pfold") ||
      al_equal(s, "par-run") ||
      al_equal(s, "future") ||
      al_equal(s, "force") ||
      al_equal(s, "futurep") ||
      al_equal(s, "spawn-future") ||
      al_equal(s, "await") ||
      al_equal(s, "self") ||
      al_equal(s, "send") ||
      al_equal(s, "recv") ||
      al_equal(s, "recv-timeout") ||
      al_equal(s, "recv-match") ||
      al_equal(s, "monitor") ||
      al_equal(s, "demonitor") ||
      al_equal(s, "make-pid") ||
      al_equal(s, "spawn-link") ||
      al_equal(s, "spawn-monitor") ||
      al_equal(s, "trap-exit") ||
      al_equal(s, "__xa_recv_stash_take") ||
      al_equal(s, "__xa_recv_stash_put") ||
      al_equal(s, "__xa_recv_deadline") ||
      al_equal(s, "__xa_recv_mbox_raw") ||
      al_equal(s, "xa-write-elf-raw") ||
      al_equal(s, "xa-try") ||
      al_equal(s, "error") ||
      al_equal(s, "return-val") ||
      al_equal(s, "catch-return") ||
      al_equal(s, "apply") ||
      al_equal(s, "funcall") ||
      al_equal(s, "map-fold") ||
      al_equal(s, "sys-argv") ||
      al_equal(s, "sys-stat") ||
      al_equal(s, "sys-lstat") ||
      al_equal(s, "sys-readlink") ||
      al_equal(s, "sys-getcwd") ||
      al_equal(s, "sys-mkdir") ||
      al_equal(s, "sys-rename") ||
      al_equal(s, "sys-unlink") ||
      al_equal(s, "sys-time-ns") ||
      al_equal(s, "sys-wall-seconds") ||
      al_equal(s, "sys-readdir") ||
      al_equal(s, "sys-exec") ||
      al_equal(s, "proc-spawn") ||
      al_equal(s, "proc-write") ||
      al_equal(s, "proc-read-line") ||
      al_equal(s, "proc-wait") ||
      al_equal(s, "unix-listen") ||
      al_equal(s, "unix-accept") ||
      al_equal(s, "unix-connect") ||
      al_equal(s, "unix-read-line") ||
      al_equal(s, "unix-read-line-bounded") ||
      al_equal(s, "unix-write") ||
      al_equal(s, "unix-write-bounded") ||
      al_equal(s, "unix-close") ||
      al_equal(s, "node-listen") ||
      al_equal(s, "node-connect") ||
      al_equal(s, "xa-jit-call") ||
      al_equal(s, "xa-jit-sandbox") ||
      al_equal(s, "xa-jit-sandbox-stats") ||
      al_equal(s, "xa-jit-sandbox-isolated") ||
      al_equal(s, "f64-vec-make") ||
      al_equal(s, "f64-vec-from-list") ||
      al_equal(s, "f64-vec-len") ||
      al_equal(s, "f64-vec-ref") ||
      al_equal(s, "f64-vec-set") ||
      al_equal(s, "f64-vec-add") ||
      al_equal(s, "f64-vec-mul") ||
      al_equal(s, "f64-vec-scale") ||
      al_equal(s, "f64-vec-axpy") ||
      al_equal(s, "f64-vec-dot") ||
      al_equal(s, "f64-vec-sum") ||
      al_equal(s, "f32-vec-dot") ||
      al_equal(s, "f32-vec-sum") ||
      al_equal(s, "ffi-ptr-add") ||
      al_equal(s, "ffi-read-bytes") ||
      al_equal(s, "ffi-write-bytes") ||
      al_equal(s, "ffi-read-str") ||
      al_equal(s, "ffi-read-cstr") ||
      al_equal(s, "ffi-read-i64") ||
      al_equal(s, "ffi-read-i64-fx") ||
      al_equal(s, "ffi-write-i64") ||
      al_equal(s, "ffi-read-i32") ||
      al_equal(s, "ffi-read-u32") ||
      al_equal(s, "ffi-write-i32") ||
      al_equal(s, "ffi-read-f64") ||
      al_equal(s, "ffi-write-f64") ||
      al_equal(s, "ffi-read-f32") ||
      al_equal(s, "ffi-write-f32") ||
      al_equal(s, "ffi-read-u32-be") ||
      al_equal(s, "ffi-write-u32-be") ||
      al_equal(s, "ffi-read-u64-be") ||
      al_equal(s, "ffi-write-u64-be") ||
      al_equal(s, "ffi-read-u8") ||
      al_equal(s, "ffi-write-u8") ||
      al_equal(s, "ffi-memcpy") ||
      al_equal(s, "ffi-memset") ||
      al_equal(s, "ffi-find-json-special") ||
      al_equal(s, "ffi-skip-json-ws") ||
      al_equal(s, "ffi-span-eq") ||
      al_equal(s, "ffi-memeq") ||
      al_equal(s, "ffi-copy-at") ||
      al_equal(s, "ffi-scan-copy-json-str") ||
      al_equal(s, "ffi-parse-i64-to") ||
      al_equal(s, "ffi-parse-f64-to") ||
      al_equal(s, "ffi-read-leb128-to") ||
      al_equal(s, "ffi-read-zigzag-to") ||
      al_equal(s, "ffi-read-zigzag-array") ||
      al_equal(s, "ffi-write-i64-dec") ||
      al_equal(s, "ffi-write-leb128") ||
      al_equal(s, "ffi-write-zigzag") ||
      al_equal(s, "ffi-write-zigzag-from") ||
      al_equal(s, "ffi-write-zigzag-array") ||
      al_equal(s, "ffi-read-f64-vec") ||
      al_equal(s, "ffi-read-f64-vec-into!") ||
      al_equal(s, "ffi-write-f64-vec") ||
      al_equal(s, "ffi-read-i64-vec") ||
      al_equal(s, "ffi-write-i64-vec") ||
      al_equal(s, "ffi-f64-dot-ptr") ||
      al_equal(s, "ffi-f64-dot-norm-ptr") ||
      al_equal(s, "ffi-alloc-buf") ||
      al_equal(s, "ffi-free-buf") ||
      al_equal(s, "ffi-state-get") ||
      al_equal(s, "ffi-state-set") ||
      al_equal(s, "ffi-secret-alloc") ||
      al_equal(s, "ffi-zeroize!") ||
      al_equal(s, "ffi-ext-bytes-wrap") ||
      al_equal(s, "mut-bytes-set-u8!") ||
      al_equal(s, "mut-bytes-set-u16!") ||
      al_equal(s, "mut-bytes-set-u32!") ||
      al_equal(s, "mut-bytes-set-i64!") ||
      al_equal(s, "mut-bytes-fill!") ||
      al_equal(s, "mut-bytes-copy-from!") ||
      al_equal(s, "mut-bytes-swizzle4!") ||
      al_equal(s, "mut-bytes-color-conv!") ||
      al_equal(s, "mut-bytes-png-unfilter-row!") ||
      al_equal(s, "mut-bytes-yuv420-to-rgba!") ||
      al_equal(s, "sys-fd-read-ptr") ||
      al_equal(s, "sys-fd-read-exact-ptr") ||
      al_equal(s, "sys-fd-write-ptr") ||
      al_equal(s, "sys-fd-read-bytes") ||
      al_equal(s, "sys-fd-write-bytes"));
  }
}

/// Allowlist of pure built-in functions permitted during the static purity audit.
[[nodiscard]] AlVal xan_pure_builtin_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cddr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("caar"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cdar"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("reverse"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("nth"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("assoc"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("member"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fixnump"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("slicep"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("strbufp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("ext-bytes-p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mut-bytes-p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("functionp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-push"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-sub"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-take"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-drop"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-tail"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-empty"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-push"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("try-parse-lisp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-find"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("make-map"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-get"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-put"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-has"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-del"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("get"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("put"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("has"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("del"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cat"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("substring"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("sub"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("char-code-at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("byte"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbol-to-string"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-to-symbol"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("sym"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("number-to-string"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-to-number"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("at"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Reserve the native byte and word primitives without treating them as proved or exempting their range checks.
[[nodiscard]] AlVal xan_reserved_op_p(auto sym) {
  return al_or(
    xan_special_head_p(sym),
    [&]() -> AlVal {
      return al_or(
        xan_pure_builtin_p(sym),
        [&]() -> AlVal {
          return al_or(
            xan_impure_op_p(sym),
            [&]() -> AlVal {
              return al_or(
                al_eq(sym, al_sym("bytes-find-non-ascii")),
                [&]() -> AlVal {
                  return al_or(
                    al_eq(sym, al_sym("u8-vec-copy-str")),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto xar_case_k = sym;
                        if (al_equal(xar_case_k, al_sym("u8-vec-copy-str-2d")) || al_equal(xar_case_k, al_sym("u8-vec-blit-2d")) || al_equal(xar_case_k, al_sym("bytes-find-html-special")) || al_equal(xar_case_k, al_sym("bytes-u16-at")) || al_equal(xar_case_k, al_sym("bytes-u56-at")) || al_equal(xar_case_k, al_sym("bytes-u16be-at")) || al_equal(xar_case_k, al_sym("bytes-u32be-at")) || al_equal(xar_case_k, al_sym("fxmulhi")) || al_equal(xar_case_k, al_sym("strbuf-push-u16!")) || al_equal(xar_case_k, al_sym("strbuf-push-u32!")) || al_equal(xar_case_k, al_sym("strbuf-push-u56!")) || al_equal(xar_case_k, al_sym("strbuf-push-u64!")) || al_equal(xar_case_k, al_sym("bytes-f64-at")) || al_equal(xar_case_k, al_sym("bytes-f32-at")) || al_equal(xar_case_k, al_sym("bytes-f64be-at")) || al_equal(xar_case_k, al_sym("bytes-ascii-upcase")) || al_equal(xar_case_k, al_sym("bytes-ascii-downcase")) || al_equal(xar_case_k, al_sym("bytes-xxh32")) || al_equal(xar_case_k, al_sym("bytes-xxh64")) || al_equal(xar_case_k, al_sym("bytes-xxh64-low")) || al_equal(xar_case_k, al_sym("strbuf-push-f64!")) || al_equal(xar_case_k, al_sym("strbuf-push-f32!")) || al_equal(xar_case_k, al_sym("vec-make")) || al_equal(xar_case_k, al_sym("f64->bits")) || al_equal(xar_case_k, al_sym("bits->f64")) || al_equal(xar_case_k, al_sym("f64-fma")) || al_equal(xar_case_k, al_sym("f32-fma")) || al_equal(xar_case_k, al_sym("f64-floor")) || al_equal(xar_case_k, al_sym("f64-ceil")) || al_equal(xar_case_k, al_sym("f64-trunc")) || al_equal(xar_case_k, al_sym("f16-bits->f32")) || al_equal(xar_case_k, al_sym("f32->f16-bits")) || al_equal(xar_case_k, al_sym("i64-popcnt")) || al_equal(xar_case_k, al_sym("i64-ctz")) || al_equal(xar_case_k, al_sym("i64-clz")) || al_equal(xar_case_k, al_sym("crc32-ieee-str")) || al_equal(xar_case_k, al_sym("crc32-ieee-u8-vec")) || al_equal(xar_case_k, al_sym("adler32-update")) || al_equal(xar_case_k, al_sym("adler32-combine")) || al_equal(xar_case_k, al_sym("u8-vec-u16-at")) || al_equal(xar_case_k, al_sym("u8-vec-u32-at")) || al_equal(xar_case_k, al_sym("u8-vec-u56-at")) || al_equal(xar_case_k, al_sym("u8-vec-set-u16")) || al_equal(xar_case_k, al_sym("u8-vec-set-u32")) || al_equal(xar_case_k, al_sym("u8-vec-set-u56")) || al_equal(xar_case_k, al_sym("u8-vec-copy")) || al_equal(xar_case_k, al_sym("u8-vec-fill")) || al_equal(xar_case_k, al_sym("u8-vec-eq-range"))) {
                          return true;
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
      );
    }
  );
}

/// Module name validation & flattening
/// Validate the leading ASCII letter or underscore of a module-name path segment.
[[nodiscard]] AlVal xan_mod_seg_start_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment.
[[nodiscard]] AlVal xan_mod_seg_char_p(auto c) {
  return al_or(
    xan_mod_seg_start_p(c),
    [&]() -> AlVal {
      return (((c >= int64_t{48}) && (c <= int64_t{57})) || (c == int64_t{45}));
    }
  );
}

/// Validate dot-separated module name segments (up to 8 segments, no empty segments).
[[nodiscard]] AlVal xan_mod_valid_name_loop(auto s, auto i, auto n, auto seg_len, auto seg_cnt) {
  if (i >= n) {
    return ((seg_len > int64_t{0}) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      if ((seg_len == int64_t{0}) || (seg_cnt >= int64_t{8})) {
        return nullptr;
      } else {
        return xan_mod_valid_name_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{0},
          al_fx_add(seg_cnt, int64_t{1})
        );
      }
    } else if (seg_len == int64_t{0}) {
      if (al_truthy(xan_mod_seg_start_p(c))) {
        return xan_mod_valid_name_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, seg_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xan_mod_seg_char_p(c))) {
      return xan_mod_valid_name_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(seg_len, int64_t{1}),
        seg_cnt
      );
    } else {
      return nullptr;
    }
  }
}

/// Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal).
[[nodiscard]] AlVal xan_mod_valid_name_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return xan_mod_valid_name_loop(s, int64_t{0}, al_len(s), int64_t{0}, int64_t{1});
            }
          );
        }
      );
    }
  );
}

/// Find the index of the final '/' byte in a symbol/module string, or -1 if none.
[[nodiscard]] AlVal xan_last_slash_loop(auto s, auto i, auto last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xan_last_slash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      al_if((al_at(s, i) == int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Return true if a string contains a '/' qualified-reference separator.
[[nodiscard]] AlVal xan_has_slash_p(auto s) {
  return (xan_last_slash_loop(s, int64_t{0}, int64_t{-1}) >= int64_t{0});
}

/// Construct the flattened module-qualified symbol <module>__<name>.
[[nodiscard]] AlVal xan_mod_qual_sym(auto mname, auto name) {
  return al_sym(al_cat(mname, "__", name));
}

/// Fast-path check for whether a program contains any top-level module or import forms.
[[nodiscard]] AlVal xan_mod_has_forms_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("module")) || al_eq(al_head(f), al_sym("import")))) {
      return true;
    } else {
      return xan_mod_has_forms_p(al_tail(forms));
    }
  }
}

/// Parse a plain or parameterized struct/data/type header into (name . type-params).
[[nodiscard]] AlVal xan_parse_type_header(auto hdr) {
  if (al_truthy(xan_name_sym_p(hdr))) {
    return al_cons(hdr, nullptr);
  } else if (al_is_pair(hdr) &&
    xan_proper_list_p(hdr) &&
    (xan_proper_list_len(hdr) >= int64_t{2}) &&
    al_truthy(xan_name_sym_p(al_head(hdr))) &&
    xan_all_symbols_p(al_tail(hdr))) {
    return hdr;
  } else {
    return nullptr;
  }
}

/// Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
/// `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
[[nodiscard]] AlVal xan_hdr_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_is_null(xan_hdr_param_tv(al_head(ps)))) {
    return nullptr;
  } else {
    return xan_hdr_params_ok_p(al_tail(ps));
  }
}

/// Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
/// header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
[[nodiscard]] AlVal xan_parse_def_header(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
    return al_cons(hdr, nullptr);
  } else if (al_is_pair(hdr) &&
    xan_proper_list_p(hdr) &&
    (xan_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))) &&
    al_truthy(xan_hdr_params_ok_p(al_tail(hdr)))) {
    return hdr;
  } else {
    return nullptr;
  }
}

/// Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
/// without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
[[nodiscard]] AlVal xan_mod_where_split(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_cons(al_reverse(acc), nullptr);
  } else if (al_eq(al_head(ps), al_sym(":where"))) {
    return al_cons(al_reverse(acc), ps);
  } else {
    return xan_mod_where_split(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
/// xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
[[nodiscard]] AlVal xan_mod_parse_where_hdr(auto h) {
  if (al_is_pair(h) && xan_proper_list_p(h)) {
    const auto sp = xan_mod_where_split(al_tail(h), nullptr);
    return al_cons(xan_parse_def_header(al_if(al_is_null(al_head(sp)), [&]() { return al_head(h); }, [&]() { return al_cons(al_head(h), al_head(sp)); })), al_tail(sp));
  } else {
    return al_cons(xan_parse_def_header(h), nullptr);
  }
}

/// Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
/// admitting Wave-T9B effect binders (!e) alongside value type parameters.
[[nodiscard]] AlVal xan_validate_tparams_loop(auto tps, auto seen, auto ctx) {
  if (al_is_null(tps)) {
    return al_cons(true, nullptr);
  } else {
    const auto tp = al_head(tps);
    if ((!al_is_sym(tp)) || al_is_null(tp) || al_eq(tp, true)) {
      return al_cons(nullptr, al_cat("Invalid type parameter in ", ctx, ": ", al_str(tp)));
    } else {
      const auto raw = al_str(tp);
      const auto low = al_string_downcase(raw);
      if ((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{33})) {
        if (!al_truthy(xan_eff_var_p(tp))) {
          return al_cons(nullptr, al_cat("Invalid effect parameter '", raw, "' in ", ctx));
        } else if (al_has(seen, low)) {
          return al_cons(nullptr, al_cat("Duplicate effect parameter '", low, "' in ", ctx));
        } else {
          return xan_validate_tparams_loop(al_tail(tps), al_put(seen, low, true), ctx);
        }
      } else if ((al_len(raw) == int64_t{0}) ||
        al_truthy(xan_has_slash_p(raw)) ||
        al_truthy(xan_builtin_type_name_p(low))) {
        return al_cons(nullptr, al_cat("Invalid type parameter '", raw, "' in ", ctx));
      } else if (al_has(seen, low)) {
        return al_cons(nullptr, al_cat("Duplicate type parameter '", low, "' in ", ctx));
      } else {
        return xan_validate_tparams_loop(al_tail(tps), al_put(seen, low, true), ctx);
      }
    }
  }
}

/// Validate a list of type parameter symbols for struct, data, or type alias declarations.
[[nodiscard]] AlVal xan_validate_tparams(auto tps, auto ctx) {
  return xan_validate_tparams_loop(tps, AlMap{}, ctx);
}

/// Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects.
[[nodiscard]] AlVal xan_tparam_epflags_loop(auto tps, auto any, auto acc) {
  if (al_is_null(tps)) {
    if (al_truthy(any)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto e = xan_sym_bang_p(al_head(tps));
    return xan_tparam_epflags_loop(
      al_tail(tps),
      al_or(any, [&]() -> AlVal { return e; }),
      al_cons(e, acc)
    );
  }
}

/// Return the positional effect-binder flags of a type header so use sites can check each argument's position.
[[nodiscard]] AlVal xan_tparam_epflags(auto tps) {
  return xan_tparam_epflags_loop(tps, nullptr, nullptr);
}

/// Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters.
[[nodiscard]] AlVal xan_tmap_entry(auto tps) {
  const auto fl = xan_tparam_epflags(tps);
  if (al_is_null(fl)) {
    return xan_proper_list_len(tps);
  } else {
    return al_cons(xan_proper_list_len(tps), fl);
  }
}

/// Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
/// generic ADTs from structs, containers and type aliases before `dmap` is built.
[[nodiscard]] AlVal xan_tmap_entry_data(auto tps) {
  return std::vector<AlVal>{al_sym("data"), xan_proper_list_len(tps), xan_tparam_epflags(tps)};
}

/// Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector.
[[nodiscard]] AlVal xan_tmap_arity(auto tmap, auto tn) {
  const auto v = al_get(tmap, tn);
  if (al_is_vec(v)) {
    return al_at_c<1>(v);
  } else if (al_is_pair(v)) {
    return al_head(v);
  } else {
    return v;
  }
}

/// Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters.
[[nodiscard]] AlVal xan_tmap_epflags(auto tmap, auto tn) {
  const auto v = al_get(tmap, tn);
  if (al_is_vec(v)) {
    return al_at_c<2>(v);
  } else if (al_is_pair(v)) {
    return al_tail(v);
  } else {
    return nullptr;
  }
}

/// True when `tn` is registered in `tmap` as a declared `data` (ADT) type.
[[nodiscard]] AlVal xan_tmap_data_p(auto tmap, auto tn) {
  return ((!al_is_null(tmap)) &&
    al_has(tmap, tn) &&
    al_is_vec(al_get(tmap, tn)) &&
    al_eq(al_at_c<0>(al_get(tmap, tn)), al_sym("data")));
}

/// Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
/// entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
[[nodiscard]] AlVal xan_hdr_param_tv(auto p) {
  if (al_is_sym(p)) {
    return p;
  } else if (al_is_pair(p) &&
    xan_proper_list_p(p) &&
    (xan_proper_list_len(p) >= int64_t{2}) &&
    al_is_sym(al_head(p)) &&
    xan_all_symbols_p(al_tail(p))) {
    return al_head(p);
  } else {
    return nullptr;
  }
}

/// Tail-recursively split and validate polymorphic function header params into value type params and !e effect params.
[[nodiscard]] AlVal xan_split_def_params_loop(auto ps, auto seen_tp, auto seen_ep, auto tps, auto eps, auto ctx) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(tps), al_reverse(eps)));
  } else {
    const auto p = xan_hdr_param_tv(al_head(ps));
    if ((!al_is_sym(p)) || al_is_null(p) || al_eq(p, true)) {
      return al_cons(nullptr, al_cat("Invalid parameter in ", ctx, ": ", al_str(al_head(ps))));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if ((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{33})) {
        if (!al_truthy(xan_eff_var_p(p))) {
          return al_cons(nullptr, al_cat("Invalid effect parameter '", raw, "' in ", ctx));
        } else if (al_has(seen_ep, low)) {
          return al_cons(nullptr, al_cat("Duplicate effect parameter '", low, "' in ", ctx));
        } else {
          return xan_split_def_params_loop(
            al_tail(ps),
            seen_tp,
            al_put(seen_ep, low, true),
            tps,
            al_cons(p, eps),
            ctx
          );
        }
      } else if ((al_len(raw) == int64_t{0}) ||
        al_truthy(xan_has_slash_p(raw)) ||
        al_truthy(xan_builtin_type_name_p(low))) {
        return al_cons(nullptr, al_cat("Invalid type parameter '", raw, "' in ", ctx));
      } else if (al_has(seen_tp, low)) {
        return al_cons(nullptr, al_cat("Duplicate type parameter '", low, "' in ", ctx));
      } else {
        return xan_split_def_params_loop(
          al_tail(ps),
          al_put(seen_tp, low, true),
          seen_ep,
          al_cons(p, tps),
          eps,
          ctx
        );
      }
    }
  }
}

/// Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams).
[[nodiscard]] AlVal xan_split_def_params(auto ps, auto ctx) {
  return xan_split_def_params_loop(ps, AlMap{}, AlMap{}, nullptr, nullptr, ctx);
}

/// Return true if a token is the '&rest' variadic parameter keyword.
[[nodiscard]] AlVal xan_rest_kw_p(auto x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), "&rest"));
}

/// Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T).
[[nodiscard]] AlVal xan_rest_type_valid_p(auto ty) {
  if (al_is_sym(ty)) {
    return al_equal(al_string_downcase(al_str(ty)), "list");
  } else if (al_is_pair(ty) &&
    xan_proper_list_p(ty) &&
    (xan_proper_list_len(ty) == int64_t{2}) &&
    al_is_sym(al_head(ty))) {
    return al_equal(al_string_downcase(al_str(al_head(ty))), "list");
  } else {
    return nullptr;
  }
}

/// Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries.
[[nodiscard]] AlVal xan_parse_bind_specs_loop(auto specs, auto seen, auto names, auto has_t, auto acc, auto ctx) {
  if (al_is_null(specs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(names), al_reverse(acc), has_t});
  } else {
    const auto s = al_head(specs);
    if (al_truthy(xan_name_sym_p(s)) && (!al_truthy(xan_rest_kw_p(s)))) {
      if (al_has(seen, s)) {
        return al_cons(nullptr, al_cat("Duplicate binder '", al_str(s), "' in ", ctx));
      } else {
        return xan_parse_bind_specs_loop(
          al_tail(specs),
          al_put(seen, s, true),
          al_cons(s, names),
          has_t,
          al_cons(std::vector<AlVal>{s, nullptr, nullptr}, acc),
          ctx
        );
      }
    } else if (al_is_pair(s) &&
      xan_proper_list_p(s) &&
      (xan_proper_list_len(s) == int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(s))) &&
      (!al_truthy(xan_rest_kw_p(al_head(s))))) {
      const auto nm = al_head(s);
      const auto ty = al_head(al_tail(s));
      if (al_has(seen, nm)) {
        return al_cons(nullptr, al_cat("Duplicate binder '", al_str(nm), "' in ", ctx));
      } else {
        return xan_parse_bind_specs_loop(
          al_tail(specs),
          al_put(seen, nm, true),
          al_cons(nm, names),
          true,
          al_cons(std::vector<AlVal>{nm, true, ty}, acc),
          ctx
        );
      }
    } else {
      return al_cons(nullptr, al_cat("Malformed binder in ", ctx, ": ", al_str(s)));
    }
  }
}

/// Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed).
[[nodiscard]] AlVal xan_parse_bind_specs(auto specs, auto ctx) {
  if ((!xan_proper_list_p(specs)) || al_is_null(specs)) {
    return al_cons(nullptr, al_cat("Malformed binder list in ", ctx));
  } else {
    return xan_parse_bind_specs_loop(specs, AlMap{}, nullptr, nullptr, nullptr, ctx);
  }
}

/// Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items.
[[nodiscard]] AlVal xan_parse_lambda_rest(auto tail, auto seen, auto names, auto has_t, auto acc, auto ctx) {
  if (al_is_null(tail) || (!al_is_pair(tail)) || (!al_is_null(al_tail(tail)))) {
    return al_cons(nullptr, al_cat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter"));
  } else {
    const auto p = al_head(tail);
    if (al_truthy(xan_name_sym_p(p)) && (!al_truthy(xan_rest_kw_p(p)))) {
      if (al_has(seen, p)) {
        return al_cons(nullptr, al_cat("Duplicate lambda parameter '", al_str(p), "' in ", ctx));
      } else {
        return al_cons(true, std::vector<AlVal>{
          al_reverse(al_cons(p, names)),
          al_reverse(acc),
          has_t,
          true,
          std::vector<AlVal>{p, nullptr, nullptr},
        });
      }
    } else if (al_is_pair(p) &&
      xan_proper_list_p(p) &&
      (xan_proper_list_len(p) == int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(p))) &&
      (!al_truthy(xan_rest_kw_p(al_head(p))))) {
      const auto nm = al_head(p);
      const auto ty = al_head(al_tail(p));
      if (al_has(seen, nm)) {
        return al_cons(nullptr, al_cat("Duplicate lambda parameter '", al_str(nm), "' in ", ctx));
      } else {
        return al_cons(true, std::vector<AlVal>{
          al_reverse(al_cons(nm, names)),
          al_reverse(acc),
          true,
          true,
          std::vector<AlVal>{nm, true, ty},
        });
      }
    } else {
      return al_cons(nullptr, al_cat("Malformed &rest lambda parameter in ", ctx, ": ", al_str(p)));
    }
  }
}

/// Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec).
[[nodiscard]] AlVal xan_parse_lambda_params_loop(auto ps, auto seen, auto names, auto has_t, auto acc, auto ctx) {
  if (al_is_null(ps)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(names), al_reverse(acc), has_t, nullptr, nullptr});
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xan_rest_kw_p(p))) {
      return xan_parse_lambda_rest(al_tail(ps), seen, names, has_t, acc, ctx);
    } else if (al_truthy(xan_name_sym_p(p))) {
      if (al_has(seen, p)) {
        return al_cons(nullptr, al_cat("Duplicate lambda parameter '", al_str(p), "' in ", ctx));
      } else {
        return xan_parse_lambda_params_loop(
          al_tail(ps),
          al_put(seen, p, true),
          al_cons(p, names),
          has_t,
          al_cons(std::vector<AlVal>{p, nullptr, nullptr}, acc),
          ctx
        );
      }
    } else if (al_is_pair(p) &&
      xan_proper_list_p(p) &&
      (xan_proper_list_len(p) == int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(p))) &&
      (!al_truthy(xan_rest_kw_p(al_head(p))))) {
      const auto nm = al_head(p);
      const auto ty = al_head(al_tail(p));
      if (al_has(seen, nm)) {
        return al_cons(nullptr, al_cat("Duplicate lambda parameter '", al_str(nm), "' in ", ctx));
      } else {
        return xan_parse_lambda_params_loop(
          al_tail(ps),
          al_put(seen, nm, true),
          al_cons(nm, names),
          true,
          al_cons(std::vector<AlVal>{nm, true, ty}, acc),
          ctx
        );
      }
    } else {
      return al_cons(nullptr, al_cat("Malformed lambda parameter in ", ctx, ": ", al_str(p)));
    }
  }
}

/// Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec).
[[nodiscard]] AlVal xan_split_lambda(auto expr, auto ctx) {
  if ((!al_is_pair(expr)) ||
    (!xan_proper_list_p(expr)) ||
    (xan_proper_list_len(expr) < int64_t{3}) ||
    (!xan_proper_list_p(al_head(al_tail(expr))))) {
    return al_cons(nullptr, al_cat("Malformed lambda in ", ctx));
  } else {
    return xan_let_ok(
      (pv(
        xan_parse_lambda_params_loop(
          al_head(al_tail(expr)),
          AlMap{},
          nullptr,
          nullptr,
          nullptr,
          ctx
        )
      ))(),
      [&]() -> AlVal {
        const auto rest = al_tail(al_tail(expr));
        if (al_is_pair(rest) && al_truthy(xan_arrow_sym_p(al_head(rest)))) {
          if ((!al_is_pair(al_tail(rest))) || (!al_is_pair(al_tail(al_tail(rest))))) {
            return al_cons(nullptr, al_cat("Malformed lambda return annotation or empty body in ", ctx));
          } else {
            return al_cons(true, std::vector<AlVal>{
              al_at_c<0>(pv),
              al_at_c<1>(pv),
              al_at_c<2>(pv),
              true,
              al_head(al_tail(rest)),
              al_tail(al_tail(rest)),
              al_at_c<3>(pv),
              al_at_c<4>(pv),
            });
          }
        } else if (al_is_null(rest)) {
          return al_cons(nullptr, al_cat("Empty lambda body in ", ctx));
        } else {
          return al_cons(true, std::vector<AlVal>{
            al_at_c<0>(pv),
            al_at_c<1>(pv),
            al_at_c<2>(pv),
            nullptr,
            nullptr,
            rest,
            al_at_c<3>(pv),
            al_at_c<4>(pv),
          });
        }
      }()
    );
  }
}

/// Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists.
[[nodiscard]] AlVal xan_extract_binder_names(auto specs, auto acc) {
  if (!al_is_pair(specs)) {
    return al_reverse(acc);
  } else if (al_truthy(xan_rest_kw_p(al_head(specs)))) {
    return xan_extract_binder_names(al_tail(specs), acc);
  } else if (al_is_sym(al_head(specs))) {
    return xan_extract_binder_names(al_tail(specs), al_cons(al_head(specs), acc));
  } else if (al_is_pair(al_head(specs)) && al_is_sym(al_head(al_head(specs)))) {
    return xan_extract_binder_names(al_tail(specs), al_cons(al_head(al_head(specs)), acc));
  } else {
    return xan_extract_binder_names(al_tail(specs), acc);
  }
}

/// Register module-local struct field accessors and updaters while forbidding builtin shadowing.
[[nodiscard]] AlVal xan_mod_add_struct_names(auto nstr, auto fields, auto defmap) {
  if (al_is_null(fields)) {
    return al_cons(true, defmap);
  } else {
    const auto f0 = al_head(fields);
    const auto fsym = al_if(al_is_pair(f0), [&]() { return al_head(f0); }, [&]() { return f0; });
    if ((!al_is_sym(fsym)) ||
      al_is_null(fsym) ||
      al_eq(fsym, true) ||
      al_truthy(xan_has_slash_p(al_str(fsym)))) {
      return xan_err_cat("Module error: invalid struct field in ", nstr);
    } else {
      const auto fnm = al_string_downcase(al_str(fsym));
      const auto get_nm = al_cat(nstr, "-", fnm);
      const auto with_nm = al_cat(nstr, "-with-", fnm);
      if (al_truthy(xan_reserved_op_p(al_sym(get_nm))) ||
        al_truthy(xan_reserved_op_p(al_sym(with_nm)))) {
        return xan_err_cat("Module error: struct accessor/updater shadows builtin in ", nstr);
      } else {
        const auto d1 = al_put(defmap, get_nm, true);
        const auto d2 = al_put(d1, with_nm, true);
        return xan_mod_add_struct_names(nstr, al_tail(fields), d2);
      }
    }
  }
}

/// Register module-local ADT variant field accessors while forbidding builtin shadowing.
[[nodiscard]] AlVal xan_mod_add_data_var_fields(auto vn, auto fspecs, auto defmap) {
  if (al_is_null(fspecs)) {
    return al_cons(true, defmap);
  } else {
    const auto f0 = al_head(fspecs);
    const auto fsym = al_if(al_is_pair(f0), [&]() { return al_head(f0); }, [&]() { return f0; });
    if ((!al_is_sym(fsym)) ||
      al_is_null(fsym) ||
      al_eq(fsym, true) ||
      al_truthy(xan_has_slash_p(al_str(fsym)))) {
      return xan_err_cat("Module error: invalid field in variant ", vn);
    } else {
      const auto acc_nm = al_cat(vn, "-", al_string_downcase(al_str(fsym)));
      if (al_truthy(xan_reserved_op_p(al_sym(acc_nm)))) {
        return al_cons(nullptr, al_cat("Module error: variant accessor '", acc_nm, "' shadows builtin"));
      } else {
        return xan_mod_add_data_var_fields(vn, al_tail(fspecs), al_put(defmap, acc_nm, true));
      }
    }
  }
}

/// Register module-local ADT variant constructors, predicates, and nullary/ctor tags.
[[nodiscard]] AlVal xan_mod_add_data_vars(auto tname, auto vars, auto defmap, auto adtset) {
  if (al_is_null(vars)) {
    return al_cons(true, al_cons(defmap, adtset));
  } else {
    const auto v = al_head(vars);
    const auto vsym = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return v;
      } else if (al_is_pair(v)) {
        return al_head(v);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_sym(vsym)) ||
      al_is_null(vsym) ||
      al_eq(vsym, true) ||
      al_truthy(xan_has_slash_p(al_str(vsym)))) {
      return xan_err_cat("Module error: invalid variant in ", tname);
    } else {
      const auto vn = al_string_downcase(al_str(vsym));
      const auto fspecs = [&]() -> AlVal {
        if (al_is_sym(v)) {
          return nullptr;
        } else if (xan_proper_list_p(al_tail(v))) {
          return al_tail(v);
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(xan_reserved_op_p(vsym)) ||
        al_truthy(xan_reserved_op_p(al_sym(al_cat(vn, "-p"))))) {
        return al_cons(nullptr, al_cat("Module error: variant '", vn, "' shadows builtin/special op"));
      } else {
        const auto d1 = al_put(al_put(defmap, al_cat(vn, "-p"), true), vn, true);
        return xan_let_ok(
          (fr(xan_mod_add_data_var_fields(vn, fspecs, d1)))(),
          [&]() -> AlVal {
            const auto a1 = al_put(adtset, vn, (al_is_null(fspecs) ? al_sym("nullary") : al_sym("ctor")));
            return xan_mod_add_data_vars(tname, al_tail(vars), fr, a1);
          }()
        );
      }
    }
  }
}

/// Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once.
[[nodiscard]] AlVal xan_mod_collect_exps(auto syms, auto mname, auto exps, auto seen) {
  if (al_is_null(syms)) {
    return al_cons(true, al_cons(exps, seen));
  } else {
    const auto s = al_head(syms);
    if ((!al_is_sym(s)) ||
      al_is_null(s) ||
      al_eq(s, true) ||
      al_truthy(xan_has_slash_p(al_str(s)))) {
      return xan_err_cat("Module error: invalid export in module ", mname);
    } else {
      const auto nm = al_string_downcase(al_str(s));
      if (al_has(seen, nm)) {
        return xan_mod_collect_exps(al_tail(syms), mname, exps, seen);
      } else {
        return xan_mod_collect_exps(al_tail(syms), mname, al_cons(nm, exps), al_put(seen, nm, true));
      }
    }
  }
}

/// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
[[nodiscard]] AlVal xan_mod_assoc_entry_p(auto e) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), ":type"));
}

/// Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
/// scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
[[nodiscard]] AlVal xan_mod_assoc_name(auto e, auto mname) {
  const auto nm = al_if(al_is_pair(al_tail(e)), [&]() { return al_head(al_tail(e)); }, [&]() { return nullptr; });
  if ((!al_is_sym(nm)) ||
    al_is_null(nm) ||
    al_eq(nm, true) ||
    al_truthy(xan_has_slash_p(al_str(nm)))) {
    return xan_err_cat("Module error: malformed associated type in module ", mname);
  } else if (xan_decl_reserved_type_name_p(al_string_downcase(al_str(nm)))) {
    return al_cons(nullptr, al_cat("Module error: associated type '", al_string_downcase(al_str(nm)), "' shadows a builtin type name in module ", mname));
  } else {
    return al_cons(true, al_string_downcase(al_str(nm)));
  }
}

/// Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
/// bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
[[nodiscard]] AlVal xan_mod_scan_trait_items(auto items, auto mname, auto defmap, auto typmap) {
  if (al_is_null(items)) {
    return al_cons(true, al_cons(defmap, typmap));
  } else if (al_is_sym(al_head(items)) &&
    al_equal(al_string_downcase(al_str(al_head(items))), ":super") &&
    al_is_pair(al_tail(items))) {
    return xan_mod_scan_trait_items(al_tail(al_tail(items)), mname, defmap, typmap);
  } else if (!(al_is_pair(al_head(items)) &&
    xan_proper_list_p(al_head(items)) &&
    al_is_sym(al_head(al_head(items))))) {
    return xan_err_cat("Module error: malformed trait member in module ", mname);
  } else if (al_truthy(xan_mod_assoc_entry_p(al_head(items)))) {
    return xan_let_ok(
      (an(xan_mod_assoc_name(al_head(items), mname)))(),
      xan_mod_scan_trait_items(al_tail(items), mname, defmap, al_put(typmap, an, true))
    );
  } else {
    const auto it = al_head(items);
    const auto msym = [&]() -> AlVal {
      if (al_truthy(xan_def_head_p(al_head(it)))) {
        if (al_is_pair(al_tail(it))) {
          return al_head(al_tail(it));
        } else {
          return nullptr;
        }
      } else {
        return al_head(it);
      }
    }();
    if ((!al_is_sym(msym)) ||
      al_is_null(msym) ||
      al_eq(msym, true) ||
      al_truthy(xan_has_slash_p(al_str(msym))) ||
      al_truthy(xan_reserved_op_p(msym))) {
      return xan_err_cat("Module error: invalid trait method name in module ", mname);
    } else {
      return xan_mod_scan_trait_items(
        al_tail(items),
        mname,
        al_put(defmap, al_string_downcase(al_str(msym)), true),
        typmap
      );
    }
  }
}

/// True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
/// checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
[[nodiscard]] AlVal xan_mod_tyvar_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_eq(al_head(xs), true))))) {
    return nullptr;
  } else {
    return xan_mod_tyvar_list_p(al_tail(xs));
  }
}

/// Validate a module-scoped trait header and index the names it contributes to its module's scope.
[[nodiscard]] AlVal xan_mod_scan_trait(auto f, auto mname, auto defmap, auto typmap) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_is_pair(hdr) &&
    xan_proper_list_p(hdr) &&
    (xan_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))) &&
    (!al_truthy(xan_has_slash_p(al_str(al_head(hdr))))) &&
    al_truthy(xan_mod_tyvar_list_p(al_tail(hdr))))) {
    return xan_err_cat("Module error: malformed trait header in module ", mname);
  } else {
    const auto tn = al_string_downcase(al_str(al_head(hdr)));
    if (xan_decl_reserved_type_name_p(tn)) {
      return al_cons(nullptr, al_cat("Module error: trait '", tn, "' shadows a builtin type name in module ", mname));
    } else {
      return xan_mod_scan_trait_items(al_tail(al_tail(f)), mname, defmap, al_put(typmap, tn, true));
    }
  }
}

/// Scan module body -> (cons t (vec exps defmap typmap adtset imps))
[[nodiscard]] AlVal xan_mod_scan_body(auto body, auto mname, auto exps, auto expseen, auto defmap, auto typmap, auto adtset, auto imps) {
  if (al_is_null(body)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(exps), defmap, typmap, adtset, al_reverse(imps)});
  } else {
    const auto f = al_head(body);
    if ((!al_is_pair(f)) || (!xan_proper_list_p(f)) || (!al_is_sym(al_head(f)))) {
      return xan_err_cat("Module error: malformed form inside module ", mname);
    } else {
      const auto hd = al_head(f);
      if (al_eq(hd, al_sym("module"))) {
        return al_cons(nullptr, "Module error: nested modules are not allowed");
      } else if (al_eq(hd, al_sym("import"))) {
        if (al_is_null(al_tail(f)) ||
          (!al_is_sym(al_head(al_tail(f)))) ||
          (!al_truthy(xan_mod_valid_name_p(al_string_downcase(al_str(al_head(al_tail(f)))))))) {
          return xan_err_cat("Module error: invalid import inside module ", mname);
        } else {
          return xan_mod_scan_body(
            al_tail(body),
            mname,
            exps,
            expseen,
            defmap,
            typmap,
            adtset,
            al_cons(f, imps)
          );
        }
      } else if (al_eq(hd, al_sym("export"))) {
        return xan_let_ok(
          (er(xan_mod_collect_exps(al_tail(f), mname, exps, expseen)))(),
          xan_mod_scan_body(
            al_tail(body),
            mname,
            al_head(er),
            al_tail(er),
            defmap,
            typmap,
            adtset,
            imps
          )
        );
      } else if (al_truthy(xan_def_head_p(hd))) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(xan_mod_parse_where_hdr(al_head(al_tail(f)))); }, [&]() { return nullptr; });
        if ((xan_proper_list_len(f) < int64_t{4}) ||
          al_is_null(hdr) ||
          al_truthy(xan_has_slash_p(al_str(al_head(hdr)))) ||
          (!(xan_proper_list_p(al_nth(int64_t{2}, f))))) {
          return xan_err_cat("Module error: invalid def in module ", mname);
        } else if (al_truthy(xan_reserved_op_p(al_head(hdr)))) {
          return al_cons(nullptr, al_cat("Module error: cannot redefine builtin/special op '", al_str(al_head(hdr)), "' in module ", mname));
        } else {
          return xan_let_ok(
            (_tchk(
              xan_split_def_params(
                al_tail(hdr),
                al_cat("def ", al_str(al_head(hdr)), " in module ", mname)
              )
            ))(),
            xan_mod_scan_body(
              al_tail(body),
              mname,
              exps,
              expseen,
              al_put(defmap, al_string_downcase(al_str(al_head(hdr))), true),
              typmap,
              adtset,
              imps
            )
          );
        }
      } else if (al_eq(hd, al_sym("type"))) {
        const auto hdr = al_if((xan_proper_list_len(f) == int64_t{3}), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr) ||
          al_truthy(xan_has_slash_p(al_str(al_head(hdr)))) ||
          al_truthy(xan_sym_bang_p(al_head(hdr)))) {
          return xan_err_cat("Module error: invalid type alias in module ", mname);
        } else {
          const auto tn = al_string_downcase(al_str(al_head(hdr)));
          if (al_truthy(xan_reserved_op_p(al_head(hdr))) || xan_decl_reserved_type_name_p(tn)) {
            return al_cons(nullptr, al_cat("Module error: type alias '", tn, "' shadows reserved/builtin name in module ", mname));
          } else {
            return xan_let_ok(
              (_tchk(xan_validate_tparams(al_tail(hdr), al_cat("type ", tn, " in module ", mname))))(),
              xan_mod_scan_body(
                al_tail(body),
                mname,
                exps,
                expseen,
                defmap,
                al_put(typmap, tn, true),
                adtset,
                imps
              )
            );
          }
        }
      } else if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr) || al_truthy(xan_has_slash_p(al_str(al_head(hdr))))) {
          return xan_err_cat("Module error: invalid struct in module ", mname);
        } else {
          const auto tn = al_string_downcase(al_str(al_head(hdr)));
          if (al_truthy(xan_reserved_op_p(al_head(hdr))) ||
            al_truthy(xan_reserved_op_p(al_sym(al_cat("make-", tn)))) ||
            al_truthy(xan_reserved_op_p(al_sym(al_cat(tn, "-p"))))) {
            return al_cons(nullptr, al_cat("Module error: struct '", tn, "' shadows builtin/special op in module ", mname));
          } else {
            return xan_let_ok(
              (_tchk(xan_validate_tparams(al_tail(hdr), al_cat("struct ", tn, " in module ", mname))))(),
              [&]() -> AlVal {
                const auto d0 = al_put(al_put(al_put(defmap, al_cat("make-", tn), true), al_cat(tn, "-p"), true), tn, true);
                return xan_let_ok(
                  (sr(xan_mod_add_struct_names(tn, al_tail(al_tail(f)), d0)))(),
                  xan_mod_scan_body(
                    al_tail(body),
                    mname,
                    exps,
                    expseen,
                    sr,
                    al_put(typmap, tn, true),
                    adtset,
                    imps
                  )
                );
              }()
            );
          }
        }
      } else if (al_eq(hd, al_sym("data"))) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr) || al_truthy(xan_has_slash_p(al_str(al_head(hdr))))) {
          return xan_err_cat("Module error: invalid data in module ", mname);
        } else {
          const auto tn = al_string_downcase(al_str(al_head(hdr)));
          if (al_truthy(xan_reserved_op_p(al_head(hdr))) ||
            al_truthy(xan_reserved_op_p(al_sym(al_cat(tn, "-p"))))) {
            return al_cons(nullptr, al_cat("Module error: data '", tn, "' shadows builtin/special op in module ", mname));
          } else {
            return xan_let_ok(
              (_tchk(xan_validate_tparams(al_tail(hdr), al_cat("data ", tn, " in module ", mname))))(vr(
                xan_mod_add_data_vars(
                  tn,
                  al_tail(al_tail(f)),
                  al_put(defmap, al_cat(tn, "-p"), true),
                  adtset
                )
              )),
              xan_mod_scan_body(
                al_tail(body),
                mname,
                exps,
                expseen,
                al_head(vr),
                al_put(typmap, tn, true),
                al_tail(vr),
                imps
              )
            );
          }
        }
      } else if (al_eq(hd, al_sym("law")) ||
        al_eq(hd, al_sym("bidi-law")) ||
        al_eq(hd, al_sym("verify-theorem"))) {
        return xan_mod_scan_body(al_tail(body), mname, exps, expseen, defmap, typmap, adtset, imps);
      } else if (al_eq(hd, al_sym("trait"))) {
        return xan_let_ok(
          (tr(xan_mod_scan_trait(f, mname, defmap, typmap)))(),
          xan_mod_scan_body(
            al_tail(body),
            mname,
            exps,
            expseen,
            al_head(tr),
            al_tail(tr),
            adtset,
            imps
          )
        );
      } else if (al_eq(hd, al_sym("impl"))) {
        return xan_mod_scan_body(al_tail(body), mname, exps, expseen, defmap, typmap, adtset, imps);
      } else {
        return al_cons(nullptr, al_cat("Module error: unsupported form (", al_str(hd), ") inside module ", mname));
      }
    }
  }
}

/// Verify that every symbol listed in a module's export set is actually defined in that module.
[[nodiscard]] AlVal xan_mod_verify_exports(auto exps, auto defmap, auto typmap, auto mname) {
  if (al_is_null(exps)) {
    return al_cons(true, nullptr);
  } else {
    const auto nm = al_head(exps);
    if (al_has(defmap, nm) || al_has(typmap, nm)) {
      return xan_mod_verify_exports(al_tail(exps), defmap, typmap, mname);
    } else {
      return al_cons(nullptr, al_cat("Module error: exported name '", nm, "' not defined in module ", mname));
    }
  }
}

/// Parse :as alias and :only symbol-list options on an (import ...) form.
[[nodiscard]] AlVal xan_mod_parse_import_opts(auto opts, auto alias, auto onlys, auto has_only) {
  if (al_is_null(opts)) {
    return al_cons(true, std::vector<AlVal>{alias, onlys, has_only});
  } else {
    const auto kw = al_head(opts);
    if (al_is_sym(kw) &&
      al_equal(al_string_downcase(al_str(kw)), ":as") &&
      al_is_pair(al_tail(opts)) &&
      al_is_sym(al_head(al_tail(opts))) &&
      (!al_truthy(xan_has_slash_p(al_str(al_head(al_tail(opts))))))) {
      return xan_mod_parse_import_opts(
        al_tail(al_tail(opts)),
        al_string_downcase(al_str(al_head(al_tail(opts)))),
        onlys,
        has_only
      );
    } else if (al_is_sym(kw) &&
      al_equal(al_string_downcase(al_str(kw)), ":only") &&
      al_is_pair(al_tail(opts)) &&
      xan_proper_list_p(al_head(al_tail(opts))) &&
      xan_all_symbols_p(al_head(al_tail(opts)))) {
      return xan_mod_parse_import_opts(al_tail(al_tail(opts)), alias, al_head(al_tail(opts)), true);
    } else {
      return al_cons(nullptr, "Module error: invalid import option");
    }
  }
}

/// Convert a list of symbols or strings into a lowercased string membership map.
template <typename A = AlVal>
[[nodiscard]] XanStrSet xan_mod_list_to_str_set(std::vector<A> syms, XanStrSet m) {
  if (al_list_empty(syms)) {
    return m;
  } else {
    return xan_mod_list_to_str_set(
      al_tail(syms),
      al_put(m, al_string_downcase(al_str(al_head(syms))), true)
    );
  }
}

/// Verify that every symbol requested in an import's :only list is exported by the target module.
[[nodiscard]] XanResPair xan_mod_check_only_exported(XanSymList onlys, XanStrSet exp_set, std::string target) {
  if (al_list_empty(onlys)) {
    return XanResPair{true, nullptr};
  } else {
    const auto nm = al_string_downcase(al_str(al_head(onlys)));
    if (al_has(exp_set, nm)) {
      return xan_mod_check_only_exported(al_tail(onlys), exp_set, target);
    } else {
      return XanResPair{nullptr, al_cat("Module error: '", nm, "' is not exported by module ", target)};
    }
  }
}

/// Check whether an imported symbol's (module . name) origin is a nullary ADT constructor.
[[nodiscard]] AlVal xan_mod_is_nullary_orig_p(auto orig, auto mods) {
  return (al_is_pair(orig) &&
    al_has(mods, al_head(orig)) &&
    al_eq(al_get(al_at_c<3>(al_get(mods, al_head(orig))), al_tail(orig)), al_sym("nullary")));
}

/// Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins.
[[nodiscard]] AlVal xan_mod_add_unqual_exps(auto exps, auto target, auto only_set, auto has_only, auto mods, auto umap, auto amb, auto uorig) {
  if (al_is_null(exps)) {
    return std::vector<AlVal>{umap, amb, uorig};
  } else {
    const auto nm = al_head(exps);
    if (al_truthy(has_only) && (!(al_has(only_set, nm)))) {
      return xan_mod_add_unqual_exps(
        al_tail(exps),
        target,
        only_set,
        has_only,
        mods,
        umap,
        amb,
        uorig
      );
    } else {
      const auto q = xan_mod_qual_sym(target, nm);
      if (al_has(umap, nm) && (!(al_eq(al_get(umap, nm), q)))) {
        const auto old_o = al_map_get_or(uorig, nm, nullptr);
        const auto any_null = al_or(
          al_eq(old_o, al_sym("amb-null")),
          [&]() -> AlVal {
            return al_or(
              xan_mod_is_nullary_orig_p(old_o, mods),
              [&]() -> AlVal {
                return xan_mod_is_nullary_orig_p(al_cons(target, nm), mods);
              }
            );
          }
        );
        const auto uorig1 = al_if(al_truthy(any_null), [&]() { return al_put(uorig, nm, al_sym("amb-null")); }, [&]() { return al_del(uorig, nm); });
        return xan_mod_add_unqual_exps(
          al_tail(exps),
          target,
          only_set,
          has_only,
          mods,
          umap,
          al_put(amb, nm, true),
          uorig1
        );
      } else {
        return xan_mod_add_unqual_exps(
          al_tail(exps),
          target,
          only_set,
          has_only,
          mods,
          al_put(umap, nm, q),
          amb,
          al_put(uorig, nm, al_cons(target, nm))
        );
      }
    }
  }
}

/// Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin)
[[nodiscard]] AlVal xan_mod_build_impenv(auto imps, auto cur_mod, auto mods, auto umap, auto amb, auto amap, auto iset, auto uorig) {
  if (al_is_null(imps)) {
    return al_cons(true, std::vector<AlVal>{umap, amb, amap, iset, uorig});
  } else {
    const auto f = al_head(imps);
    const auto target = al_string_downcase(al_str(al_head(al_tail(f))));
    if ((!al_is_null(cur_mod)) && al_equal(target, cur_mod)) {
      return al_cons(nullptr, al_cat("Module error: circular import ", cur_mod, " -> ", cur_mod));
    } else if (!(al_has(mods, target))) {
      return al_cons(nullptr, al_cat("Module error: unknown imported module '", target, "'"));
    } else {
      return xan_let_ok(
        (ov(xan_mod_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr)))(),
        [&]() -> AlVal {
          const auto alias = al_at_c<0>(ov);
          const auto onlys = al_at_c<1>(ov);
          const auto has_only = al_at_c<2>(ov);
          const auto minfo = al_get(mods, target);
          const auto exps = al_at_c<0>(minfo);
          const auto expset = al_at_c<5>(minfo);
          return xan_let_ok(
            (cr(al_if(al_truthy(has_only), [&]() { return xan_mod_check_only_exported(onlys, expset, target); }, [&]() { return al_cons(true, nullptr); })))(),
            [&]() -> AlVal {
              const auto only_set = al_if(al_truthy(has_only), [&]() { return xan_mod_list_to_str_set(onlys, {}); }, [&]() { return AlMap{}; });
              const auto amap1 = al_if((!al_is_null(alias)), [&]() { return al_put(amap, alias, target); }, [&]() { return amap; });
              const auto iset1 = al_put(iset, target, true);
              if (!al_is_null(alias)) {
                return xan_mod_build_impenv(al_tail(imps), cur_mod, mods, umap, amb, amap1, iset1, uorig);
              } else {
                const auto ur = xan_mod_add_unqual_exps(exps, target, only_set, has_only, mods, umap, amb, uorig);
                return xan_mod_build_impenv(
                  al_tail(imps),
                  cur_mod,
                  mods,
                  al_at_c<0>(ur),
                  al_at_c<1>(ur),
                  amap1,
                  iset1,
                  al_at_c<2>(ur)
                );
              }
            }()
          );
        }()
      );
    }
  }
}

/// DFS cycle detection across modules
[[nodiscard]] AlVal xan_mod_cycle_dfs(auto mname, auto mods, auto visiting, auto visited) {
  if (al_has(visiting, mname)) {
    return xan_err_cat("Module error: circular import involving ", mname);
  } else if (al_has(visited, mname)) {
    return al_cons(true, visited);
  } else {
    const auto minfo = al_get(mods, mname);
    const auto imps = al_at_c<4>(minfo);
    const auto vis1 = al_put(visiting, mname, true);
    return xan_mod_cycle_imps(imps, mods, vis1, visited, mname);
  }
}

/// Traverse a module's import edges during DFS import-cycle detection.
[[nodiscard]] AlVal xan_mod_cycle_imps(auto imps, auto mods, auto visiting, auto visited, auto cur) {
  if (al_is_null(imps)) {
    return al_cons(true, al_put(visited, cur, true));
  } else {
    const auto target = al_string_downcase(al_str(al_head(al_tail(al_head(imps)))));
    if (!(al_has(mods, target))) {
      return xan_err_cat("Module error: unknown module ", target);
    } else {
      return xan_let_ok(
        (r(xan_mod_cycle_dfs(target, mods, visiting, visited)))(),
        xan_mod_cycle_imps(al_tail(imps), mods, visiting, r, cur)
      );
    }
  }
}

/// Rewrite identifier in module/top-level scope
[[nodiscard]] AlVal xan_mod_rewrite_sym(auto sym, auto cur_mod, auto local_defs, auto local_typs, auto impenv, auto mods, auto bnd) {
  if ((!al_is_sym(sym)) || al_is_null(sym) || al_eq(sym, true) || al_has(bnd, sym)) {
    return al_cons(true, sym);
  } else {
    const auto s = al_string_downcase(al_str(sym));
    const auto sl = xan_last_slash_loop(s, int64_t{0}, int64_t{-1});
    if (sl >= int64_t{0}) {
      const auto pfx = al_sub(s, int64_t{0}, sl);
      const auto nm = al_sub(s, al_fx_add(sl, int64_t{1}), al_len(s));
      const auto amap = al_at_c<2>(impenv);
      const auto iset = al_at_c<3>(impenv);
      const auto target = [&]() -> AlVal {
        if (al_has(amap, pfx)) {
          return al_get(amap, pfx);
        } else if (al_has(iset, pfx)) {
          return pfx;
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(target)) {
        return al_cons(nullptr, al_cat("Module error: unimported qualified reference '", s, "'"));
      } else {
        const auto minfo = al_get(mods, target);
        const auto expset = al_at_c<5>(minfo);
        if (al_has(expset, nm)) {
          return al_cons(true, xan_mod_qual_sym(target, nm));
        } else {
          return al_cons(nullptr, al_cat("Module error: '", nm, "' is not exported by module ", target));
        }
      }
    } else if ((!al_is_null(cur_mod)) && (al_has(local_defs, s) || al_has(local_typs, s))) {
      return al_cons(true, xan_mod_qual_sym(cur_mod, s));
    } else if (al_is_null(cur_mod) && (al_has(local_defs, s) || al_has(local_typs, s))) {
      return al_cons(true, sym);
    } else if (al_has(al_at_c<1>(impenv), s)) {
      return al_cons(nullptr, al_cat("Module error: ambiguous unqualified import '", s, "'"));
    } else if (al_has(al_at_c<0>(impenv), s)) {
      return al_cons(true, al_get(al_at_c<0>(impenv), s));
    } else {
      return al_cons(true, sym);
    }
  }
}

/// Qualify user-defined type references inside a type expression during module flattening.
[[nodiscard]] AlVal xan_mod_rw_type(auto ty, auto cur_mod, auto local_typs, auto impenv, auto mods, auto tparams) {
  if (al_is_sym(ty)) {
    if (al_has(tparams, ty) ||
      al_truthy(xan_sym_bang_p(ty)) ||
      al_truthy(xan_known_prim_type_p(ty)) ||
      al_truthy([&]() -> AlVal {
        const auto s = al_string_downcase(al_str(ty));
        return (al_equal(s, "fn") ||
          al_equal(s, "function") ||
          al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "?") ||
          al_equal(s, "or") ||
          al_equal(s, "nil") ||
          al_equal(s, "tuple") ||
          al_equal(s, "future") ||
          al_equal(s, "dyn") ||
          al_equal(s, "="));
      }())) {
      return al_cons(true, ty);
    } else {
      return xan_mod_rewrite_sym(ty, cur_mod, AlMap{}, local_typs, impenv, mods, tparams);
    }
  } else if (al_is_pair(ty) && xan_proper_list_p(ty)) {
    if (al_is_sym(al_head(ty)) &&
      al_equal(al_string_downcase(al_str(al_head(ty))), "fn") &&
      ((xan_proper_list_len(ty) == int64_t{3}) || (xan_proper_list_len(ty) == int64_t{4})) &&
      xan_proper_list_p(al_head(al_tail(ty)))) {
      return xan_let_ok(
        (pr(
          xan_mod_rw_type_list(
            al_head(al_tail(ty)),
            cur_mod,
            local_typs,
            impenv,
            mods,
            tparams,
            nullptr
          )
        ))(rr(xan_mod_rw_type(al_nth(int64_t{2}, ty), cur_mod, local_typs, impenv, mods, tparams))),
        al_if((xan_proper_list_len(ty) == int64_t{4}), [&]() { return al_cons(true, al_list(al_head(ty), pr, rr, al_nth(int64_t{3}, ty))); }, [&]() { return al_cons(true, al_list(al_head(ty), pr, rr)); })
      );
    } else {
      return xan_mod_rw_type_list(ty, cur_mod, local_typs, impenv, mods, tparams, nullptr);
    }
  } else {
    return al_cons(true, ty);
  }
}

/// Qualify a list of type argument expressions during module flattening.
[[nodiscard]] AlVal xan_mod_rw_type_list(auto xs, auto cur_mod, auto local_typs, auto impenv, auto mods, auto tparams, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_mod_rw_type(al_head(xs), cur_mod, local_typs, impenv, mods, tparams)))(),
      xan_mod_rw_type_list(
        al_tail(xs),
        cur_mod,
        local_typs,
        impenv,
        mods,
        tparams,
        al_cons(r, acc)
      )
    );
  }
}

/// Rewrite symbol references across a list of expressions in module scope.
[[nodiscard]] AlVal xan_mod_rw_expr_list(auto xs, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_mod_rw_expr(al_head(xs), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(),
      xan_mod_rw_expr_list(
        al_tail(xs),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tparams,
        bnd,
        al_cons(r, acc)
      )
    );
  }
}

/// Parse a let/let*/par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`.
[[nodiscard]] AlVal xan_let_lhs_parts(auto lhs) {
  if (al_truthy(xan_name_sym_p(lhs)) && (!al_truthy(xan_rest_kw_p(lhs)))) {
    return al_cons(lhs, nullptr);
  } else if (al_is_pair(lhs) &&
    (xan_proper_list_len(lhs) == int64_t{2}) &&
    (!al_is_null(al_head(al_tail(lhs)))) &&
    al_is_sym(al_head(lhs)) &&
    (!al_is_null(al_head(lhs))) &&
    (!(al_eq(al_head(lhs), true))) &&
    (!al_truthy(xan_rest_kw_p(al_head(lhs))))) {
    return al_cons(al_head(lhs), al_head(al_tail(lhs)));
  } else {
    return nullptr;
  }
}

/// Rewrite let/let*/par-let binding RHSes and optional type annotations, extending the local binder mask.
[[nodiscard]] AlVal xan_mod_rw_let_binds(auto binds, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto eval_bnd, auto body_bnd, auto seq_p, auto acc) {
  if (al_is_null(binds)) {
    return al_cons(true, al_cons(al_reverse(acc), body_bnd));
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xan_proper_list_len(b) == int64_t{2})), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(lp)) {
      return al_cons(nullptr, "Module error: malformed let binding");
    } else {
      return xan_let_ok(
        (nlhs(
          [&]() -> AlVal {
            if (al_is_null(al_tail(lp))) {
              return al_cons(true, al_head(lp));
            } else {
              return xan_let_ok(
                (nty(xan_mod_rw_type(al_tail(lp), cur_mod, ltyps, impenv, mods, tparams)))(),
                al_cons(true, al_list(al_head(lp), nty))
              );
            }
          }()
        ))(vr(
          xan_mod_rw_expr(
            al_head(al_tail(b)),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            eval_bnd
          )
        )),
        [&]() -> AlVal {
          const auto nbnd = al_put(body_bnd, al_head(lp), true);
          const auto neval = al_if(al_truthy(seq_p), [&]() { return nbnd; }, [&]() { return eval_bnd; });
          return xan_mod_rw_let_binds(
            al_tail(binds),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            neval,
            nbnd,
            seq_p,
            al_cons(al_list(nlhs, vr), acc)
          );
        }()
      );
    }
  }
}

/// Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope.
[[nodiscard]] AlVal xan_mod_rw_typed_specs(auto pspecs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams, auto acc) {
  if (al_is_null(pspecs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto sp = al_head(pspecs);
    if (al_truthy(al_at_c<1>(sp))) {
      return xan_let_ok(
        (tr(xan_mod_rw_type(al_at_c<2>(sp), cur_mod, ltyps, impenv, mods, tparams)))(),
        xan_mod_rw_typed_specs(
          al_tail(pspecs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          tparams,
          al_cons(al_list(al_at_c<0>(sp), tr), acc)
        )
      );
    } else {
      return xan_mod_rw_typed_specs(
        al_tail(pspecs),
        cur_mod,
        ltyps,
        impenv,
        mods,
        tparams,
        al_cons(al_at_c<0>(sp), acc)
      );
    }
  }
}

/// Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
/// pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
[[nodiscard]] AlVal xan_mod_rw_pat(auto pat, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto bnd) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return al_cons(true, al_cons(pat, bnd));
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_"))) {
      return al_cons(true, al_cons(pat, bnd));
    } else {
      const auto s = al_string_downcase(al_str(pat));
      const auto is_loc_null = al_and(
        (!al_is_null(cur_mod)),
        [&]() -> AlVal {
          return al_and(
            al_has(ldefs, s),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto minfo = al_get(mods, cur_mod);
                return al_eq(al_get(al_at_c<3>(minfo), s), al_sym("nullary"));
              }();
            }
          );
        }
      );
      const auto imp_orig = al_map_get_or(al_at_c<4>(impenv), s, nullptr);
      if ((!al_truthy(is_loc_null)) &&
        (!((!al_is_null(cur_mod)) && al_has(ldefs, s))) &&
        al_eq(imp_orig, al_sym("amb-null"))) {
        return al_cons(nullptr, al_cat("Module error: ambiguous imported nullary ADT constructor '", s, "' in match pattern"));
      } else if (al_truthy(is_loc_null) ||
        al_truthy(xan_mod_is_nullary_orig_p(imp_orig, mods)) ||
        al_truthy(xan_has_slash_p(s))) {
        return xan_let_ok(
          (rr(xan_mod_rewrite_sym(pat, cur_mod, ldefs, ltyps, impenv, mods, AlMap{})))(),
          al_cons(true, al_cons(rr, bnd))
        );
      } else {
        return al_cons(true, al_cons(pat, al_put(bnd, pat, true)));
      }
    }
  } else if (al_is_pair(pat) && xan_proper_list_p(pat) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return al_cons(true, al_cons(pat, bnd));
    } else if (al_eq(hd, al_sym("cons")) || al_eq(hd, al_sym("or"))) {
      return xan_let_ok(
        (ar(xan_mod_rw_pat_list(al_tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, nullptr)))(),
        al_cons(true, al_cons(al_cons(hd, al_head(ar)), al_tail(ar)))
      );
    } else {
      return xan_let_ok(
        (hr(xan_mod_rewrite_sym(hd, cur_mod, ldefs, ltyps, impenv, mods, AlMap{})))(ar(xan_mod_rw_pat_list(al_tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, nullptr))),
        al_cons(true, al_cons(al_cons(hr, al_head(ar)), al_tail(ar)))
      );
    }
  } else {
    return al_cons(true, al_cons(pat, bnd));
  }
}

/// Rewrite a list of nested match sub-patterns while threading newly bound pattern variables.
[[nodiscard]] AlVal xan_mod_rw_pat_list(auto ps, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto bnd, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(acc), bnd));
  } else {
    return xan_let_ok(
      (r(xan_mod_rw_pat(al_head(ps), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(),
      xan_mod_rw_pat_list(
        al_tail(ps),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        al_tail(r),
        al_cons(al_head(r), acc)
      )
    );
  }
}

/// Rewrite match clause patterns, :when guards, and bodies in module scope.
[[nodiscard]] AlVal xan_mod_rw_match_clauses(auto cls, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, "Module error: malformed match clause");
    } else {
      return xan_let_ok(
        (pr(xan_mod_rw_pat(al_at_c<1>(sr), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(g1(
          [&]() -> AlVal {
            if (al_truthy(al_at_c<2>(sr))) {
              return xan_mod_rw_expr(
                al_at_c<3>(sr),
                cur_mod,
                ldefs,
                ltyps,
                impenv,
                mods,
                tparams,
                al_tail(pr)
              );
            } else {
              return al_cons(true, nullptr);
            }
          }()
        ), b1(
          xan_mod_rw_expr_list(
            al_at_c<4>(sr),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            al_tail(pr),
            nullptr
          )
        )),
        [&]() -> AlVal {
          const auto cl1 = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return al_cons(al_head(pr), al_cons(al_sym(":when"), al_cons(g1, b1))); }, [&]() { return al_cons(al_head(pr), b1); });
          return xan_mod_rw_match_clauses(
            al_tail(cls),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            bnd,
            al_cons(cl1, acc)
          );
        }()
      );
    }
  }
}

/// Rewrite all test and body expressions in cond clauses within module scope.
[[nodiscard]] AlVal xan_mod_rw_cond_clauses(auto cls, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && xan_proper_list_p(cl))) {
      return al_cons(nullptr, "Module error: malformed cond clause");
    } else {
      return xan_let_ok(
        (e1(xan_mod_rw_expr_list(cl, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, nullptr)))(),
        xan_mod_rw_cond_clauses(
          al_tail(cls),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tparams,
          bnd,
          al_cons(e1, acc)
        )
      );
    }
  }
}

/// Rewrite case branch bodies while keeping literal dispatch keys untouched.
[[nodiscard]] AlVal xan_mod_rw_case_clauses(auto cls, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && xan_proper_list_p(cl) && al_is_pair(al_tail(cl)))) {
      return al_cons(nullptr, "Module error: malformed case clause");
    } else {
      return xan_let_ok(
        (e1(
          xan_mod_rw_expr_list(
            al_tail(cl),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            bnd,
            nullptr
          )
        ))(),
        xan_mod_rw_case_clauses(
          al_tail(cls),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tparams,
          bnd,
          al_cons(al_cons(al_head(cl), e1), acc)
        )
      );
    }
  }
}

/// Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing.
[[nodiscard]] AlVal xan_mod_rw_expr(auto expr, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd) {
  if (al_is_sym(expr)) {
    return xan_mod_rewrite_sym(
      expr,
      cur_mod,
      ldefs,
      al_if(al_is_null(cur_mod), [&]() { return AlMap{}; }, [&]() { return ltyps; }),
      impenv,
      mods,
      bnd
    );
  } else if (!al_is_pair(expr)) {
    return al_cons(true, expr);
  } else if (!xan_proper_list_p(expr)) {
    return al_cons(true, expr);
  } else {
    const auto hd = al_head(expr);
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return al_cons(true, expr);
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
      if ((xan_proper_list_len(expr) < int64_t{3}) || (!xan_proper_list_p(al_head(al_tail(expr))))) {
        return xan_err_cat("Module error: malformed ", al_str(hd));
      } else {
        return xan_let_ok(
          (br(
            xan_mod_rw_let_binds(
              al_head(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd,
              bnd,
              al_eq(hd, al_sym("let*")),
              nullptr
            )
          ))(bd(
            xan_mod_rw_expr_list(
              al_tail(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              al_tail(br),
              nullptr
            )
          )),
          al_cons(true, al_cons(hd, al_cons(al_head(br), bd)))
        );
      }
    } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) && (!(al_has(bnd, hd)))) {
      if (xan_proper_list_len(expr) < int64_t{4}) {
        return xan_err_cat("Module error: malformed ", al_str(hd));
      } else {
        return xan_let_ok(
          (bv(xan_parse_bind_specs(al_head(al_tail(expr)), al_cat("module ", al_str(hd)))))(bs1(xan_mod_rw_typed_specs(al_at_c<1>(bv), cur_mod, ltyps, impenv, mods, tparams, nullptr)), p1(
            xan_mod_rw_expr(
              al_nth(int64_t{2}, expr),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd
            )
          ), bd(
            xan_mod_rw_expr_list(
              al_tail(al_tail(al_tail(expr))),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              xan_mod_bind_syms(al_at_c<0>(bv), bnd),
              nullptr
            )
          )),
          al_cons(true, al_cons(hd, al_cons(bs1, al_cons(p1, bd))))
        );
      }
    } else if (al_eq(hd, al_sym("lambda")) && (!(al_has(bnd, hd)))) {
      return xan_let_ok(
        (lv(xan_split_lambda(expr, "module lambda")))(ps1(xan_mod_rw_typed_specs(al_at_c<1>(lv), cur_mod, ltyps, impenv, mods, tparams, nullptr)), rps(
          [&]() -> AlVal {
            if (al_truthy(al_at_c<6>(lv))) {
              const auto rsp = al_at_c<7>(lv);
              if (al_truthy(al_at_c<1>(rsp))) {
                return xan_let_ok(
                  (rtr(xan_mod_rw_type(al_at_c<2>(rsp), cur_mod, ltyps, impenv, mods, tparams)))(),
                  al_cons(true, al_append(ps1, al_list(al_sym("&rest"), al_list(al_at_c<0>(rsp), rtr))))
                );
              } else {
                return al_cons(true, al_append(ps1, al_list(al_sym("&rest"), al_at_c<0>(rsp))));
              }
            } else {
              return al_cons(true, ps1);
            }
          }()
        ), rr(al_if(al_truthy(al_at_c<3>(lv)), [&]() { return xan_mod_rw_type(al_at_c<4>(lv), cur_mod, ltyps, impenv, mods, tparams); }, [&]() { return al_cons(true, nullptr); })), bd(
          xan_mod_rw_expr_list(
            al_at_c<5>(lv),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            xan_mod_bind_syms(al_at_c<0>(lv), bnd),
            nullptr
          )
        )),
        [&]() -> AlVal {
          const auto tail = al_if(al_truthy(al_at_c<3>(lv)), [&]() { return al_cons(al_sym("->"), al_cons(rr, bd)); }, [&]() { return bd; });
          return al_cons(true, al_cons(al_sym("lambda"), al_cons(rps, tail)));
        }()
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_let_ok(
        (c1(
          xan_mod_rw_cond_clauses(
            al_tail(expr),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            bnd,
            nullptr
          )
        ))(),
        al_cons(true, al_cons(al_sym("cond"), c1))
      );
    } else if (al_eq(hd, al_sym("case"))) {
      if (xan_proper_list_len(expr) < int64_t{2}) {
        return al_cons(nullptr, "Module error: malformed case");
      } else {
        return xan_let_ok(
          (s1(
            xan_mod_rw_expr(
              al_head(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd
            )
          ))(c1(
            xan_mod_rw_case_clauses(
              al_tail(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd,
              nullptr
            )
          )),
          al_cons(true, al_cons(al_sym("case"), al_cons(s1, c1)))
        );
      }
    } else if (al_eq(hd, al_sym("match"))) {
      if (xan_proper_list_len(expr) < int64_t{2}) {
        return al_cons(nullptr, "Module error: malformed match");
      } else {
        return xan_let_ok(
          (s1(
            xan_mod_rw_expr(
              al_head(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd
            )
          ))(c1(
            xan_mod_rw_match_clauses(
              al_tail(al_tail(expr)),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd,
              nullptr
            )
          )),
          al_cons(true, al_cons(al_sym("match"), al_cons(s1, c1)))
        );
      }
    } else if (al_eq(hd, al_sym("pack-dyn")) &&
      (!(al_has(bnd, hd))) &&
      (xan_proper_list_len(expr) == int64_t{3})) {
      return xan_let_ok(
        (sp(xan_mod_rw_type(al_head(al_tail(expr)), cur_mod, ltyps, impenv, mods, tparams)))(v1(
          xan_mod_rw_expr(
            al_nth(int64_t{2}, expr),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            bnd
          )
        )),
        al_cons(true, al_list(al_sym("pack-dyn"), sp, v1))
      );
    } else {
      const auto hs = al_string_downcase(al_str(hd));
      const auto shadow_res = al_and(
        xan_reserved_op_p(hd),
        [&]() -> AlVal {
          return (((!al_is_null(cur_mod)) && al_has(ldefs, hs)) || al_has(al_at_c<0>(impenv), hs));
        }
      );
      if (al_truthy(shadow_res)) {
        return al_cons(nullptr, al_cat("Module error: cannot shadow builtin/special op '", hs, "'"));
      } else {
        return xan_let_ok(
          (h1(
            [&]() -> AlVal {
              if (al_truthy(xan_reserved_op_p(hd))) {
                return al_cons(true, hd);
              } else {
                return xan_mod_rewrite_sym(
                  hd,
                  cur_mod,
                  ldefs,
                  al_if(al_is_null(cur_mod), [&]() { return AlMap{}; }, [&]() { return ltyps; }),
                  impenv,
                  mods,
                  bnd
                );
              }
            }()
          ))(a1(
            xan_mod_rw_expr_list(
              al_tail(expr),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              bnd,
              nullptr
            )
          )),
          al_cons(true, al_cons(h1, a1))
        );
      }
    }
  }
}

/// Insert a list of bound local variable symbols into a lexical binder set.
[[nodiscard]] AlVal xan_mod_bind_syms(auto syms, auto bnd) {
  if (al_is_null(syms)) {
    return bnd;
  } else {
    return xan_mod_bind_syms(al_tail(syms), al_put(bnd, al_head(syms), true));
  }
}

/// Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax.
[[nodiscard]] AlVal xan_mod_rw_params(auto ps, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(acc), bnd));
  } else if (!al_is_pair(ps)) {
    return al_cons(nullptr, "Module error: malformed parameter list");
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xan_rest_kw_p(p))) {
      if (al_is_null(al_tail(ps)) ||
        (!al_is_pair(al_tail(ps))) ||
        (!al_is_null(al_tail(al_tail(ps))))) {
        return al_cons(nullptr, "Module error: malformed &rest parameter");
      } else {
        const auto rp = al_head(al_tail(ps));
        if (al_truthy(xan_name_sym_p(rp)) && (!al_truthy(xan_rest_kw_p(rp)))) {
          return al_cons(true, al_cons(al_reverse(al_cons(rp, al_cons(p, acc))), al_put(bnd, rp, true)));
        } else if (al_is_pair(rp) &&
          (xan_proper_list_len(rp) == int64_t{2}) &&
          al_is_sym(al_head(rp)) &&
          (!al_is_null(al_head(rp))) &&
          (!(al_eq(al_head(rp), true))) &&
          (!al_truthy(xan_rest_kw_p(al_head(rp))))) {
          return xan_let_ok(
            (tr(xan_mod_rw_type(al_head(al_tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(),
            al_cons(true, al_cons(al_reverse(al_cons(al_list(al_head(rp), tr), al_cons(p, acc))), al_put(bnd, al_head(rp), true)))
          );
        } else if (al_is_pair(rp) &&
          (xan_proper_list_len(rp) == int64_t{3}) &&
          al_is_sym(al_head(rp)) &&
          (!al_is_null(al_head(rp))) &&
          (!(al_eq(al_head(rp), true))) &&
          (!al_truthy(xan_rest_kw_p(al_head(rp))))) {
          return xan_let_ok(
            (tr(xan_mod_rw_type(al_head(al_tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(),
            [&]() -> AlVal {
              const auto nbnd = al_put(bnd, al_head(rp), true);
              return xan_let_ok(
                (pr(
                  xan_mod_rw_expr(
                    al_nth(int64_t{2}, rp),
                    cur_mod,
                    ldefs,
                    ltyps,
                    impenv,
                    mods,
                    tparams,
                    nbnd
                  )
                ))(),
                al_cons(true, al_cons(al_reverse(al_cons(al_list(al_head(rp), tr, pr), al_cons(p, acc))), nbnd))
              );
            }()
          );
        } else {
          return al_cons(nullptr, "Module error: malformed &rest parameter");
        }
      }
    } else if (al_is_sym(p)) {
      return xan_mod_rw_params(
        al_tail(ps),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tparams,
        al_put(bnd, p, true),
        al_cons(p, acc)
      );
    } else if (al_is_pair(p) && (xan_proper_list_len(p) == int64_t{2}) && al_is_sym(al_head(p))) {
      return xan_let_ok(
        (tr(xan_mod_rw_type(al_head(al_tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(),
        xan_mod_rw_params(
          al_tail(ps),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tparams,
          al_put(bnd, al_head(p), true),
          al_cons(al_list(al_head(p), tr), acc)
        )
      );
    } else if (al_is_pair(p) && (xan_proper_list_len(p) == int64_t{3}) && al_is_sym(al_head(p))) {
      return xan_let_ok(
        (tr(xan_mod_rw_type(al_head(al_tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(),
        [&]() -> AlVal {
          const auto nbnd = al_put(bnd, al_head(p), true);
          return xan_let_ok(
            (pr(
              xan_mod_rw_expr(
                al_nth(int64_t{2}, p),
                cur_mod,
                ldefs,
                ltyps,
                impenv,
                mods,
                tparams,
                nbnd
              )
            ))(),
            xan_mod_rw_params(
              al_tail(ps),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tparams,
              nbnd,
              al_cons(al_list(al_head(p), tr, pr), acc)
            )
          );
        }()
      );
    } else {
      return al_cons(nullptr, "Module error: malformed parameter");
    }
  }
}

/// Rewrite field type expressions in a struct declaration during module flattening.
[[nodiscard]] AlVal xan_mod_rw_struct_fields(auto fs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(fs);
    if (al_is_pair(f) && (xan_proper_list_len(f) == int64_t{2}) && al_is_sym(al_head(f))) {
      return xan_let_ok(
        (tr(xan_mod_rw_type(al_head(al_tail(f)), cur_mod, ltyps, impenv, mods, tparams)))(),
        xan_mod_rw_struct_fields(
          al_tail(fs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          tparams,
          al_cons(al_list(al_head(f), tr), acc)
        )
      );
    } else {
      return xan_mod_rw_struct_fields(
        al_tail(fs),
        cur_mod,
        ltyps,
        impenv,
        mods,
        tparams,
        al_cons(f, acc)
      );
    }
  }
}

/// Qualify ADT variant names and rewrite variant field types during module flattening.
[[nodiscard]] AlVal xan_mod_rw_data_vars(auto vs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams, auto acc) {
  if (al_is_null(vs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto v = al_head(vs);
    if (al_is_sym(v)) {
      const auto nv = al_if(al_is_null(cur_mod), [&]() { return v; }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(v))); });
      return xan_mod_rw_data_vars(
        al_tail(vs),
        cur_mod,
        ltyps,
        impenv,
        mods,
        tparams,
        al_cons(nv, acc)
      );
    } else if (al_is_pair(v) && xan_proper_list_p(v) && al_is_sym(al_head(v))) {
      const auto nv = al_if(al_is_null(cur_mod), [&]() { return al_head(v); }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(al_head(v)))); });
      return xan_let_ok(
        (fr(xan_mod_rw_struct_fields(al_tail(v), cur_mod, ltyps, impenv, mods, tparams, nullptr)))(),
        xan_mod_rw_data_vars(
          al_tail(vs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          tparams,
          al_cons(al_cons(nv, fr), acc)
        )
      );
    } else {
      return al_cons(nullptr, "Module error: malformed data variant");
    }
  }
}

/// Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types.
[[nodiscard]] AlVal xan_mod_is_type_head_p(auto sym, [[maybe_unused]] auto cur_mod, auto ltyps, auto impenv, auto mods) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(sym));
    return al_or(
      xan_known_prim_type_p(sym),
      [&]() -> AlVal {
        return al_or(
          al_equal(s, "fn"),
          [&]() -> AlVal {
            return al_or(
              al_equal(s, "function"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(s, "values"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(s, "struct"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(s, "?"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(s, "tuple"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(s, "future"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_has(ltyps, s),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_and(
                                            al_has(al_at_c<4>(impenv), s),
                                            [&]() -> AlVal {
                                              return [&]() -> AlVal {
                                                const auto orig = al_get(al_at_c<4>(impenv), s);
                                                return (al_is_pair(orig) && al_has(al_at_c<2>(al_get(mods, al_head(orig))), al_tail(orig)));
                                              }();
                                            }
                                          ),
                                          [&]() -> AlVal {
                                            return [&]() -> AlVal {
                                              const auto sl = xan_last_slash_loop(s, int64_t{0}, int64_t{-1});
                                              if (sl >= int64_t{0}) {
                                                const auto pfx = al_sub(s, int64_t{0}, sl);
                                                const auto nm = al_sub(s, al_fx_add(sl, int64_t{1}), al_len(s));
                                                const auto amap = al_at_c<2>(impenv);
                                                const auto iset = al_at_c<3>(impenv);
                                                const auto tgt = [&]() -> AlVal {
                                                  if (al_has(amap, pfx)) {
                                                    return al_get(amap, pfx);
                                                  } else if (al_has(iset, pfx)) {
                                                    return pfx;
                                                  } else {
                                                    return nullptr;
                                                  }
                                                }();
                                                return ((!al_is_null(tgt)) && al_has(al_at_c<2>(al_get(mods, tgt)), nm));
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
}

/// Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
/// skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
[[nodiscard]] AlVal xan_ret_mentions_result_loop(auto stk, auto cur_mod, auto ltyps, auto impenv, auto mods) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_equal(al_string_downcase(al_str(e)), "result")) {
        return true;
      } else {
        return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods);
      }
    } else if (al_is_pair(e)) {
      const auto hd = al_head(e);
      if (al_is_sym(hd) &&
        (al_eq(hd, al_sym("quote")) ||
          al_eq(hd, al_sym("__xa_vec_lit")) ||
          al_eq(hd, al_sym("__xan_float")))) {
        return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods);
      } else if (al_is_sym(hd) && al_truthy(xan_mod_is_type_head_p(hd, cur_mod, ltyps, impenv, mods))) {
        return xan_ret_mentions_result_loop(al_cons(al_tail(e), rem), cur_mod, ltyps, impenv, mods);
      } else {
        return xan_ret_mentions_result_loop(
          al_cons(hd, al_cons(al_tail(e), rem)),
          cur_mod,
          ltyps,
          impenv,
          mods
        );
      }
    } else {
      return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods);
    }
  }
}

/// Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args.
[[nodiscard]] AlVal xan_ret_mentions_result_p(auto expr, auto cur_mod, auto ltyps, auto impenv, auto mods) {
  return xan_ret_mentions_result_loop(al_list(expr), cur_mod, ltyps, impenv, mods);
}

/// Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope.
[[nodiscard]] AlVal xan_mod_or_members_type_p(auto xs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    const auto m = al_head(xs);
    return al_and(
      [&]() -> AlVal {
        if (al_is_null(m)) {
          return true;
        } else if (al_is_sym(m)) {
          return al_or(
            al_has(tparams, m),
            [&]() -> AlVal {
              return xan_mod_is_type_head_p(m, cur_mod, ltyps, impenv, mods);
            }
          );
        } else if (al_is_pair(m) && xan_proper_list_p(m) && al_is_sym(al_head(m))) {
          if (al_equal(al_string_downcase(al_str(al_head(m))), "or")) {
            return xan_mod_or_type_p(m, cur_mod, ltyps, impenv, mods, tparams);
          } else {
            return xan_mod_is_type_head_p(al_head(m), cur_mod, ltyps, impenv, mods);
          }
        } else {
          return nullptr;
        }
      }(),
      [&]() -> AlVal {
        return xan_mod_or_members_type_p(al_tail(xs), cur_mod, ltyps, impenv, mods, tparams);
      }
    );
  } else {
    return nullptr;
  }
}

/// Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression.
[[nodiscard]] AlVal xan_mod_or_type_p(auto expr, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tparams) {
  return al_and(
    al_is_pair(expr),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(expr),
        [&]() -> AlVal {
          return al_and(
            (xan_proper_list_len(expr) >= int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(expr)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_string_downcase(al_str(al_head(expr))), "or"),
                    [&]() -> AlVal {
                      return xan_mod_or_members_type_p(al_tail(expr), cur_mod, ltyps, impenv, mods, tparams);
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

/// Rewrite a return type or inline refined return spec (with 'result bound) during module flattening.
[[nodiscard]] AlVal xan_mod_rw_ret_spec(auto spec, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd) {
  if (al_is_pair(spec) &&
    (xan_proper_list_len(spec) == int64_t{2}) &&
    al_is_pair(al_head(al_tail(spec))) &&
    (!(al_is_sym(al_head(spec)) &&
      al_truthy([&]() -> AlVal {
        const auto s0 = al_string_downcase(al_str(al_head(spec)));
        return (al_equal(s0, "?") ||
          al_equal(s0, "or") ||
          al_equal(s0, "tuple") ||
          al_equal(s0, "values") ||
          al_equal(s0, "fn") ||
          al_equal(s0, "struct"));
      }()))) &&
    (!(al_is_sym(al_head(spec)) &&
      al_truthy([&]() -> AlVal {
        const auto s0 = al_string_downcase(al_str(al_head(spec)));
        return al_or(
          al_equal(s0, "list"),
          [&]() -> AlVal {
            return al_or(
              al_equal(s0, "vec"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(s0, "pvec"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(s0, "!vec"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(s0, "future"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(s0, "pid"),
                              [&]() -> AlVal {
                                return al_and(
                                  (!al_truthy(xan_known_prim_type_p(al_head(spec)))),
                                  [&]() -> AlVal {
                                    return xan_mod_is_type_head_p(al_head(spec), cur_mod, ltyps, impenv, mods);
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
      }()) &&
      al_truthy(xan_mod_or_type_p(al_head(al_tail(spec)), cur_mod, ltyps, impenv, mods, tparams)) &&
      (!(al_truthy(xan_ret_mentions_result_p(al_head(al_tail(spec)), cur_mod, ltyps, impenv, mods)))))) &&
    (al_truthy(xan_ret_mentions_result_p(al_head(al_tail(spec)), cur_mod, ltyps, impenv, mods)) ||
      (!(al_truthy(xan_mod_is_type_head_p(al_head(al_head(al_tail(spec))), cur_mod, ltyps, impenv, mods)))))) {
    return xan_let_ok(
      (tr(xan_mod_rw_type(al_head(spec), cur_mod, ltyps, impenv, mods, tparams)))(er(
        xan_mod_rw_expr(
          al_head(al_tail(spec)),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tparams,
          al_put(bnd, al_sym("result"), true)
        )
      )),
      al_cons(true, al_list(tr, er))
    );
  } else {
    return xan_mod_rw_type(spec, cur_mod, ltyps, impenv, mods, tparams);
  }
}

/// Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope.
[[nodiscard]] AlVal xan_mod_rw_clauses_and_body(auto rest, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tparams, auto bnd, auto acc) {
  if (al_is_null(rest)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(rest);
    if (al_is_pair(f) &&
      xan_proper_list_p(f) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("requires")) ||
        al_eq(al_head(f), al_sym("ensures")) ||
        al_eq(al_head(f), al_sym("decreases")))) {
      const auto ebnd = al_if(al_eq(al_head(f), al_sym("ensures")), [&]() { return al_put(bnd, al_sym("result"), true); }, [&]() { return bnd; });
      return xan_let_ok(
        (er(
          xan_mod_rw_expr_list(
            al_tail(f),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tparams,
            ebnd,
            nullptr
          )
        ))(),
        xan_mod_rw_clauses_and_body(
          al_tail(rest),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tparams,
          bnd,
          al_cons(al_cons(al_head(f), er), acc)
        )
      );
    } else {
      return xan_let_ok(
        (br(xan_mod_rw_expr_list(rest, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, nullptr)))(),
        al_cons(true, xan_rev_append(acc, br))
      );
    }
  }
}

/// Base name of a possibly `mod/name` qualified source reference: everything after the last `/`.
[[nodiscard]] AlVal xan_mod_base_name(auto s) {
  const auto sl = xan_last_slash_loop(s, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return s;
  } else {
    return al_sub(s, al_fx_add(sl, int64_t{1}), al_len(s));
  }
}

/// Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
/// flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
/// the methods of the trait another module declares, exactly as the shared naming contract requires.
[[nodiscard]] AlVal xan_mod_trait_prefix(auto resolved, auto raw) {
  const auto r = al_string_downcase(al_str(resolved));
  const auto b = xan_mod_base_name(al_string_downcase(al_str(raw)));
  const auto n = al_len(r);
  const auto m = al_len(b);
  if ((n > m) && al_equal(al_sub(r, al_fx_sub(n, m), n), b)) {
    return al_sub(r, int64_t{0}, al_fx_sub(n, m));
  } else {
    return "";
  }
}

/// Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
/// imported scopes, so a bound written inside a module names that module's own flattened trait.
[[nodiscard]] AlVal xan_mod_rw_trait_names(auto ts, auto cur_mod, auto ltyps, auto impenv, auto mods, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_mod_rewrite_sym(al_head(ts), cur_mod, AlMap{}, ltyps, impenv, mods, AlMap{})))(),
      xan_mod_rw_trait_names(al_tail(ts), cur_mod, ltyps, impenv, mods, al_cons(r, acc))
    );
  }
}

/// Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone.
[[nodiscard]] AlVal xan_mod_rw_hdr_params(auto ps, auto cur_mod, auto ltyps, auto impenv, auto mods, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = al_head(ps);
    if (!(al_is_pair(p) &&
      xan_proper_list_p(p) &&
      (xan_proper_list_len(p) >= int64_t{2}) &&
      al_is_sym(al_head(p)))) {
      return xan_mod_rw_hdr_params(al_tail(ps), cur_mod, ltyps, impenv, mods, al_cons(p, acc));
    } else {
      return xan_let_ok(
        (trs(xan_mod_rw_trait_names(al_tail(p), cur_mod, ltyps, impenv, mods, nullptr)))(),
        xan_mod_rw_hdr_params(
          al_tail(ps),
          cur_mod,
          ltyps,
          impenv,
          mods,
          al_cons(al_cons(al_head(p), trs), acc)
        )
      );
    }
  }
}

/// Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
/// `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
[[nodiscard]] AlVal xan_mod_rw_supers(auto sv, auto cur_mod, auto ltyps, auto impenv, auto mods) {
  if (!(al_is_pair(sv) && xan_proper_list_p(sv))) {
    return al_cons(nullptr, "Module error: malformed :super list in trait");
  } else if (al_is_sym(al_head(sv))) {
    return xan_let_ok(
      (hr(xan_mod_rewrite_sym(al_head(sv), cur_mod, AlMap{}, ltyps, impenv, mods, AlMap{})))(),
      al_cons(true, al_cons(hr, al_tail(sv)))
    );
  } else {
    return xan_mod_rw_supers_list(sv, cur_mod, ltyps, impenv, mods, nullptr);
  }
}

/// Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list.
[[nodiscard]] AlVal xan_mod_rw_supers_list(auto svs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto acc) {
  if (al_is_null(svs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto e = al_head(svs);
    if (!(al_is_pair(e) && xan_proper_list_p(e) && al_is_sym(al_head(e)))) {
      return al_cons(nullptr, "Module error: malformed :super entry in trait");
    } else {
      return xan_let_ok(
        (hr(xan_mod_rewrite_sym(al_head(e), cur_mod, AlMap{}, ltyps, impenv, mods, AlMap{})))(),
        xan_mod_rw_supers_list(
          al_tail(svs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          al_cons(al_cons(hr, al_tail(e)), acc)
        )
      );
    }
  }
}

/// Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
/// types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
[[nodiscard]] AlVal xan_mod_rw_method_spec(auto m, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tps) {
  if (!((xan_proper_list_len(m) >= int64_t{4}) &&
    al_is_sym(al_head(m)) &&
    xan_proper_list_p(al_head(al_tail(m))) &&
    al_truthy(xan_arrow_sym_p(al_nth(int64_t{2}, m))))) {
    return al_cons(nullptr, "Module error: malformed trait method spec");
  } else {
    return xan_let_ok(
      (nm(xan_mod_rewrite_sym(al_head(m), cur_mod, ldefs, AlMap{}, impenv, mods, AlMap{})))(pr(
        xan_mod_rw_params(
          al_head(al_tail(m)),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tps,
          AlMap{},
          nullptr
        )
      )),
      [&]() -> AlVal {
        const auto bnd = al_tail(pr);
        const auto tail0 = al_tail(al_tail(al_tail(al_tail(m))));
        const auto has_cap = al_and(al_is_pair(tail0), [&]() -> AlVal { return xan_cap_form_p(al_head(tail0)); });
        const auto tail1 = al_if(al_truthy(has_cap), [&]() { return al_tail(tail0); }, [&]() { return tail0; });
        return xan_let_ok(
          (rr(
            xan_mod_rw_ret_spec(
              al_nth(int64_t{3}, m),
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tps,
              bnd
            )
          ))(cr(
            xan_mod_rw_clauses_and_body(
              tail1,
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tps,
              bnd,
              nullptr
            )
          )),
          [&]() -> AlVal {
            const auto tail2 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(tail0), cr); }, [&]() { return cr; });
            return al_cons(true, al_cons(nm, al_cons(al_head(pr), al_cons(al_sym("->"), al_cons(rr, tail2)))));
          }()
        );
      }()
    );
  }
}

/// Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
/// It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
[[nodiscard]] AlVal xan_mod_rw_trait_def(auto d, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tps, auto nmfx) {
  if (!((xan_proper_list_len(d) >= int64_t{4}) &&
    al_is_sym(al_head(al_tail(d))) &&
    xan_proper_list_p(al_nth(int64_t{2}, d)))) {
    return al_cons(nullptr, "Module error: malformed default trait method");
  } else {
    return xan_let_ok(
      (nm(
        [&]() -> AlVal {
          if (al_truthy(xan_has_slash_p(al_str(al_head(al_tail(d)))))) {
            return al_cons(nullptr, al_cat("Module error: an impl or trait method name may not be qualified: ", al_str(al_head(al_tail(d)))));
          } else if (!al_is_null(nmfx)) {
            return al_cons(true, al_sym(al_cat(nmfx, al_string_downcase(al_str(al_head(al_tail(d)))))));
          } else {
            return xan_mod_rewrite_sym(al_head(al_tail(d)), cur_mod, ldefs, AlMap{}, impenv, mods, AlMap{});
          }
        }()
      ))(pr(
        xan_mod_rw_params(
          al_nth(int64_t{2}, d),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tps,
          AlMap{},
          nullptr
        )
      )),
      [&]() -> AlVal {
        const auto bnd = al_tail(pr);
        const auto rest0 = al_tail(al_tail(al_tail(d)));
        const auto has_ret = al_and(
          al_is_pair(rest0),
          [&]() -> AlVal {
            return al_and(
              xan_arrow_sym_p(al_head(rest0)),
              [&]() -> AlVal {
                return al_is_pair(al_tail(rest0));
              }
            );
          }
        );
        const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
        const auto has_cap = al_and(
          al_is_pair(rest1),
          [&]() -> AlVal {
            return al_and(
              xan_cap_form_p(al_head(rest1)),
              [&]() -> AlVal {
                return al_is_pair(al_tail(rest1));
              }
            );
          }
        );
        const auto rest2 = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
        return xan_let_ok(
          (rr(
            [&]() -> AlVal {
              if (al_truthy(has_ret)) {
                return xan_mod_rw_ret_spec(
                  al_head(al_tail(rest0)),
                  cur_mod,
                  ldefs,
                  ltyps,
                  impenv,
                  mods,
                  tps,
                  bnd
                );
              } else {
                return al_cons(true, nullptr);
              }
            }()
          ))(br(
            xan_mod_rw_clauses_and_body(
              rest2,
              cur_mod,
              ldefs,
              ltyps,
              impenv,
              mods,
              tps,
              bnd,
              nullptr
            )
          )),
          [&]() -> AlVal {
            const auto br2 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(rest1), br); }, [&]() { return br; });
            return al_cons(true, al_cons(al_head(d), al_cons(nm, al_cons(al_head(pr), al_if(al_truthy(has_ret), [&]() { return al_cons(al_sym("->"), al_cons(rr, br2)); }, [&]() { return br2; })))));
          }()
        );
      }()
    );
  }
}

/// Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
/// Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
[[nodiscard]] AlVal xan_mod_rw_trait_items(auto items, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tps, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_sym(al_head(items)) &&
    al_equal(al_string_downcase(al_str(al_head(items))), ":super") &&
    al_is_pair(al_tail(items))) {
    return xan_let_ok(
      (sr(xan_mod_rw_supers(al_head(al_tail(items)), cur_mod, ltyps, impenv, mods)))(),
      xan_mod_rw_trait_items(
        al_tail(al_tail(items)),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tps,
        al_cons(sr, al_cons(al_head(items), acc))
      )
    );
  } else if (!(al_is_pair(al_head(items)) &&
    xan_proper_list_p(al_head(items)) &&
    al_is_sym(al_head(al_head(items))))) {
    return al_cons(nullptr, "Module error: malformed trait member");
  } else if (al_truthy(xan_mod_assoc_entry_p(al_head(items)))) {
    return xan_let_ok(
      (ar(xan_mod_rw_assoc_decl(al_head(items), cur_mod, ltyps, impenv, mods)))(),
      xan_mod_rw_trait_items(
        al_tail(items),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tps,
        al_cons(ar, acc)
      )
    );
  } else if (al_truthy(xan_def_head_p(al_head(al_head(items))))) {
    return xan_let_ok(
      (dr(xan_mod_rw_trait_def(al_head(items), cur_mod, ldefs, ltyps, impenv, mods, tps, nullptr)))(),
      xan_mod_rw_trait_items(
        al_tail(items),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tps,
        al_cons(dr, acc)
      )
    );
  } else {
    return xan_let_ok(
      (sr(xan_mod_rw_method_spec(al_head(items), cur_mod, ldefs, ltyps, impenv, mods, tps)))(),
      xan_mod_rw_trait_items(
        al_tail(items),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tps,
        al_cons(sr, acc)
      )
    );
  }
}

/// Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
/// spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
[[nodiscard]] AlVal xan_mod_rw_assoc_decl(auto e, auto cur_mod, auto ltyps, auto impenv, auto mods) {
  return xan_let_ok(
    (an(
      xan_mod_assoc_name(
        e,
        al_if(al_is_null(cur_mod), [&]() { return "<top>"; }, [&]() { return cur_mod; })
      )
    ))(bs(xan_mod_rw_trait_names(al_tail(al_tail(e)), cur_mod, ltyps, impenv, mods, nullptr))),
    al_cons(true, al_cons(al_head(e), al_cons(al_if(al_is_null(cur_mod), [&]() { return al_head(al_tail(e)); }, [&]() { return xan_mod_qual_sym(cur_mod, an); }), bs)))
  );
}

/// Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
/// the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
/// rewritten as a type with the impl's own type parameters kept.
[[nodiscard]] AlVal xan_mod_rw_assoc_bind(auto e, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tps) {
  if (!(xan_proper_list_p(e) &&
    (xan_proper_list_len(e) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(e))) &&
    (!al_is_null(al_head(al_tail(e)))))) {
    return al_cons(nullptr, "Module error: malformed associated type binding, expected (:type Name T)");
  } else {
    return xan_let_ok(
      (nr(xan_mod_rewrite_sym(al_head(al_tail(e)), cur_mod, AlMap{}, ltyps, impenv, mods, tps)))(tr(xan_mod_rw_type(al_nth(int64_t{2}, e), cur_mod, ltyps, impenv, mods, tps))),
      al_cons(true, al_list(al_head(e), nr, tr))
    );
  }
}

/// Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
/// module m becomes m's own trait with m's own method and associated type names and no two modules collide.
/// A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
[[nodiscard]] AlVal xan_mod_rw_trait(auto f, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_is_pair(hdr) &&
    xan_proper_list_p(hdr) &&
    (xan_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    al_truthy(xan_mod_tyvar_list_p(al_tail(hdr))))) {
    return al_cons(nullptr, "Module error: malformed trait header, expected (trait (Name a ...) method ...)");
  } else {
    const auto tn = al_head(hdr);
    const auto tvs = al_tail(hdr);
    const auto ntn = al_if(al_is_null(cur_mod), [&]() { return tn; }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(tn))); });
    const auto tps = xan_mod_bind_syms(tvs, AlMap{});
    return xan_let_ok(
      (mr(
        xan_mod_rw_trait_items(
          al_tail(al_tail(f)),
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tps,
          nullptr
        )
      ))(),
      al_cons(true, al_list(al_cons(al_sym("trait"), al_cons(al_cons(ntn, tvs), mr))))
    );
  }
}

/// Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
/// declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
/// binding resolves its name in the type scope instead.
[[nodiscard]] AlVal xan_mod_rw_impl_defs(auto ds, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tps, auto nmfx, auto acc) {
  if (al_is_null(ds)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (dr(al_if(al_truthy(xan_mod_assoc_entry_p(al_head(ds))), [&]() { return xan_mod_rw_assoc_bind(al_head(ds), cur_mod, ltyps, impenv, mods, tps); }, [&]() { return xan_mod_rw_trait_def(al_head(ds), cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx); })))(),
      xan_mod_rw_impl_defs(
        al_tail(ds),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        tps,
        nmfx,
        al_cons(dr, acc)
      )
    );
  }
}

/// Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
/// `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
/// top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
/// so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
[[nodiscard]] AlVal xan_mod_rw_impl(auto f, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods) {
  const auto parm = xan_t15_pimpl_p(f);
  const auto a1 = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  const auto hdr = al_if(al_truthy(parm), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return a1; });
  const auto cons_ps = al_if(al_truthy(parm), [&]() { return a1; }, [&]() { return nullptr; });
  const auto ds = [&]() -> AlVal {
    if (al_truthy(parm)) {
      return al_tail(al_tail(al_tail(f)));
    } else if (al_is_pair(al_tail(f))) {
      return al_tail(al_tail(f));
    } else {
      return nullptr;
    }
  }();
  if (!(al_is_pair(hdr) &&
    xan_proper_list_p(hdr) &&
    (xan_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    xan_proper_list_p(ds) &&
    ((!al_truthy(parm)) || xan_proper_list_p(cons_ps)))) {
    return al_cons(nullptr, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)");
  } else {
    const auto sw = xan_mod_where_split(cons_ps, nullptr);
    const auto pre_ps = al_head(sw);
    const auto wtail = al_tail(sw);
    const auto tps = xan_mod_bind_syms(xan_mod_impl_tyvars(pre_ps, nullptr), AlMap{});
    return xan_let_ok(
      (trn(xan_mod_rewrite_sym(al_head(hdr), cur_mod, AlMap{}, ltyps, impenv, mods, AlMap{})))(cps0(xan_mod_rw_hdr_params(pre_ps, cur_mod, ltyps, impenv, mods, nullptr)), wcs(al_if(al_is_null(wtail), [&]() { return al_cons(true, nullptr); }, [&]() { return xan_mod_rw_where_cons(al_tail(wtail), cur_mod, ltyps, impenv, mods, tps, nullptr); })), tyr(xan_mod_rw_type_list(al_tail(hdr), cur_mod, ltyps, impenv, mods, tps, nullptr)), dr(
        xan_mod_rw_impl_defs(
          ds,
          cur_mod,
          ldefs,
          ltyps,
          impenv,
          mods,
          tps,
          xan_mod_trait_prefix(trn, al_head(hdr)),
          nullptr
        )
      )),
      [&]() -> AlVal {
        const auto cps = al_if(al_is_null(wtail), [&]() { return cps0; }, [&]() { return xan_append_fast(cps0, al_cons(al_head(wtail), wcs)); });
        return al_cons(true, al_list(al_cons(al_sym("impl"), al_if(al_truthy(parm), [&]() { return al_cons(cps, al_cons(al_cons(trn, tyr), dr)); }, [&]() { return al_cons(al_cons(trn, tyr), dr); }))));
      }()
    );
  }
}

/// Type variables a parameterized impl's constraint list binds, which its implemented type may mention.
[[nodiscard]] AlVal xan_mod_impl_tyvars(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto tv = xan_hdr_param_tv(al_head(ps));
    return xan_mod_impl_tyvars(
      al_tail(ps),
      al_if(al_is_null(tv), [&]() { return acc; }, [&]() { return al_cons(tv, acc); })
    );
  }
}

/// Qualify a type/struct/data header name into the current module, keeping its type parameters.
// local
[[nodiscard]] AlVal xan_mod_qual_type_hdr(auto tn, auto tps, auto cur_mod) {
  const auto ntn = al_if(al_is_null(cur_mod), [&]() { return tn; }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(tn))); });
  if (al_is_null(tps)) {
    return ntn;
  } else {
    return al_cons(ntn, tps);
  }
}

/// Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
/// does: each trait name resolves through the module's own declarations and imports, and every type argument
/// and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
[[nodiscard]] AlVal xan_mod_rw_where_cons(auto cs, auto cur_mod, auto ltyps, auto impenv, auto mods, auto tps, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cs)) {
    return al_cons(nullptr, "Module error: malformed :where constraint list");
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && xan_proper_list_p(c) && al_eq(al_head(c), al_sym("="))) {
      return xan_let_ok(
        (r(xan_mod_rw_type_list(al_tail(c), cur_mod, ltyps, impenv, mods, tps, nullptr)))(),
        xan_mod_rw_where_cons(
          al_tail(cs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          tps,
          al_cons(al_cons(al_head(c), r), acc)
        )
      );
    } else if (al_is_pair(c) &&
      xan_proper_list_p(c) &&
      al_is_sym(al_head(c)) &&
      (!al_is_null(al_head(c)))) {
      return xan_let_ok(
        (tn(xan_mod_rewrite_sym(al_head(c), cur_mod, AlMap{}, ltyps, impenv, mods, AlMap{})))(r(xan_mod_rw_type_list(al_tail(c), cur_mod, ltyps, impenv, mods, tps, nullptr))),
        xan_mod_rw_where_cons(
          al_tail(cs),
          cur_mod,
          ltyps,
          impenv,
          mods,
          tps,
          al_cons(al_cons(tn, r), acc)
        )
      );
    } else {
      return xan_mod_rw_where_cons(al_tail(cs), cur_mod, ltyps, impenv, mods, tps, al_cons(c, acc));
    }
  }
}

/// Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
/// Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
[[nodiscard]] AlVal xan_mod_rw_def_form(auto f, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods) {
  const auto hd = al_head(f);
  const auto hw = al_if(al_is_pair(al_tail(f)), [&]() { return xan_mod_parse_where_hdr(al_head(al_tail(f))); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto hdr = al_head(hw);
  const auto wtail = al_tail(hw);
  if ((xan_proper_list_len(f) < int64_t{4}) ||
    al_is_null(hdr) ||
    (!(xan_proper_list_p(al_nth(int64_t{2}, f))))) {
    return al_cons(nullptr, "Module error: malformed def/defun form");
  } else {
    const auto nm = al_head(hdr);
    const auto raw_ps = al_tail(hdr);
    const auto nnm = al_if(al_is_null(cur_mod), [&]() { return nm; }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(nm))); });
    const auto ps = al_nth(int64_t{2}, f);
    return xan_let_ok(
      (sp(xan_split_def_params(raw_ps, al_cat("def ", al_str(nm)))))(rps(xan_mod_rw_hdr_params(raw_ps, cur_mod, ltyps, impenv, mods, nullptr))),
      [&]() -> AlVal {
        const auto tp_set = xan_mod_bind_syms(al_head(sp), AlMap{});
        return xan_let_ok(
          (wr(xan_mod_rw_where_cons(al_tail(wtail), cur_mod, ltyps, impenv, mods, tp_set, nullptr)))(),
          [&]() -> AlVal {
            const auto nhdr = [&]() -> AlVal {
              if (!al_is_null(wtail)) {
                return al_cons(nnm, xan_append_fast(rps, al_cons(al_head(wtail), wr)));
              } else if (al_is_null(raw_ps)) {
                return nnm;
              } else {
                return al_cons(nnm, rps);
              }
            }();
            return xan_let_ok(
              (pr(xan_mod_rw_params(ps, cur_mod, ldefs, ltyps, impenv, mods, tp_set, AlMap{}, nullptr)))(),
              xan_mod_rw_def_tail(
                f,
                hd,
                nhdr,
                al_head(pr),
                al_tail(pr),
                cur_mod,
                ldefs,
                ltyps,
                impenv,
                mods,
                tp_set
              )
            );
          }()
        );
      }()
    );
  }
}

/// Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form.
[[nodiscard]] AlVal xan_mod_rw_def_tail(auto f, auto hd, auto nhdr, auto ps1, auto bnd, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto tp_set) {
  const auto rest0 = al_tail(al_tail(al_tail(f)));
  const auto has_ret = al_and(
    al_is_pair(rest0),
    [&]() -> AlVal {
      return al_and(
        xan_arrow_sym_p(al_head(rest0)),
        [&]() -> AlVal {
          return al_is_pair(al_tail(rest0));
        }
      );
    }
  );
  return xan_let_ok(
    (rr(
      [&]() -> AlVal {
        if (al_truthy(has_ret)) {
          return xan_mod_rw_ret_spec(
            al_head(al_tail(rest0)),
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tp_set,
            bnd
          );
        } else {
          return al_cons(true, nullptr);
        }
      }()
    ))(),
    [&]() -> AlVal {
      const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
      const auto has_cap = al_and(
        al_is_pair(rest1),
        [&]() -> AlVal {
          return al_and(
            xan_cap_form_p(al_head(rest1)),
            [&]() -> AlVal {
              return al_is_pair(al_tail(rest1));
            }
          );
        }
      );
      const auto cap_tok = al_if(al_truthy(has_cap), [&]() { return al_head(rest1); }, [&]() { return nullptr; });
      const auto rest2 = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
      return xan_let_ok(
        (br(
          xan_mod_rw_clauses_and_body(
            rest2,
            cur_mod,
            ldefs,
            ltyps,
            impenv,
            mods,
            tp_set,
            bnd,
            nullptr
          )
        ))(),
        [&]() -> AlVal {
          const auto tail1 = al_if(al_truthy(has_cap), [&]() { return al_cons(cap_tok, br); }, [&]() { return br; });
          const auto tail2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_sym("->"), al_cons(rr, tail1)); }, [&]() { return tail1; });
          return al_cons(true, al_list(al_cons(hd, al_cons(nhdr, al_cons(ps1, tail2)))));
        }()
      );
    }()
  );
}

/// Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form.
[[nodiscard]] AlVal xan_mod_rw_form(auto f, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods) {
  if ((!al_is_pair(f)) || (!xan_proper_list_p(f)) || (!al_is_sym(al_head(f)))) {
    return al_cons(true, al_list(f));
  } else {
    const auto hd = al_head(f);
    if (al_eq(hd, al_sym("import")) || al_eq(hd, al_sym("export"))) {
      return al_cons(true, nullptr);
    } else if (al_eq(hd, al_sym("trait"))) {
      return xan_mod_rw_trait(f, cur_mod, ldefs, ltyps, impenv, mods);
    } else if (al_eq(hd, al_sym("impl"))) {
      return xan_mod_rw_impl(f, cur_mod, ldefs, ltyps, impenv, mods);
    } else if (al_truthy(xan_def_head_p(hd))) {
      return xan_mod_rw_def_form(f, cur_mod, ldefs, ltyps, impenv, mods);
    } else if (al_eq(hd, al_sym("type"))) {
      const auto hdr = al_if((xan_proper_list_len(f) == int64_t{3}), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
      if (al_is_null(hdr)) {
        return al_cons(nullptr, "Module error: malformed type alias");
      } else {
        const auto tn = al_head(hdr);
        const auto tps = al_tail(hdr);
        const auto nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
        const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
        return xan_let_ok(
          (_tchk(xan_validate_tparams(tps, al_cat("type ", al_str(tn)))))(tr(xan_mod_rw_type(al_nth(int64_t{2}, f), cur_mod, ltyps, impenv, mods, tp_set))),
          al_cons(true, al_list(al_list(al_sym("type"), nhdr, tr)))
        );
      }
    } else if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
      const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
      if (al_is_null(hdr)) {
        return al_cons(nullptr, "Module error: malformed struct");
      } else {
        const auto tn = al_head(hdr);
        const auto tps = al_tail(hdr);
        const auto nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
        const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
        return xan_let_ok(
          (_tchk(xan_validate_tparams(tps, al_cat("struct ", al_str(tn)))))(fr(
            xan_mod_rw_struct_fields(
              al_tail(al_tail(f)),
              cur_mod,
              ltyps,
              impenv,
              mods,
              tp_set,
              nullptr
            )
          )),
          al_cons(true, al_list(al_cons(hd, al_cons(nhdr, fr))))
        );
      }
    } else if (al_eq(hd, al_sym("data"))) {
      const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xan_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
      if (al_is_null(hdr)) {
        return al_cons(nullptr, "Module error: malformed data");
      } else {
        const auto tn = al_head(hdr);
        const auto tps = al_tail(hdr);
        const auto nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
        const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
        return xan_let_ok(
          (_tchk(xan_validate_tparams(tps, al_cat("data ", al_str(tn)))))(vr(xan_mod_rw_data_vars(al_tail(al_tail(f)), cur_mod, ltyps, impenv, mods, tp_set, nullptr))),
          al_cons(true, al_list(al_cons(al_sym("data"), al_cons(nhdr, vr))))
        );
      }
    } else if (al_eq(hd, al_sym("law")) ||
      al_eq(hd, al_sym("bidi-law")) ||
      al_eq(hd, al_sym("verify-theorem"))) {
      if (!al_truthy(xan_law_form_valid_p(f))) {
        return al_cons(nullptr, "Module error: malformed law form");
      } else {
        const auto lnm = al_head(al_tail(f));
        const auto nlnm = al_if(al_is_null(cur_mod), [&]() { return lnm; }, [&]() { return xan_mod_qual_sym(cur_mod, al_string_downcase(al_str(lnm))); });
        const auto lvars = al_nth(int64_t{2}, f);
        return xan_let_ok(
          (_vchk(xan_check_unique_syms(lvars, AlMap{}, al_cat("law ", al_str(nlnm)))))(),
          [&]() -> AlVal {
            const auto lbnd = xan_mod_bind_syms(lvars, AlMap{});
            return xan_let_ok(
              (lr(
                xan_mod_rw_expr(
                  al_nth(int64_t{3}, f),
                  cur_mod,
                  ldefs,
                  ltyps,
                  impenv,
                  mods,
                  AlMap{},
                  lbnd
                )
              ))(rr(
                xan_mod_rw_expr(
                  al_nth(int64_t{4}, f),
                  cur_mod,
                  ldefs,
                  ltyps,
                  impenv,
                  mods,
                  AlMap{},
                  lbnd
                )
              )),
              al_cons(true, al_list(al_list(hd, nlnm, lvars, lr, rr)))
            );
          }()
        );
      }
    } else {
      return xan_let_ok(
        (er(xan_mod_rw_expr(f, cur_mod, ldefs, ltyps, impenv, mods, AlMap{}, AlMap{})))(),
        al_cons(true, al_list(er))
      );
    }
  }
}

/// Flatten a list of module or top-level forms into a single flat form stream.
[[nodiscard]] AlVal xan_mod_rw_form_list(auto fs, auto cur_mod, auto ldefs, auto ltyps, auto impenv, auto mods, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_mod_rw_form(al_head(fs), cur_mod, ldefs, ltyps, impenv, mods)))(),
      xan_mod_rw_form_list(
        al_tail(fs),
        cur_mod,
        ldefs,
        ltyps,
        impenv,
        mods,
        xan_rev_append(r, acc)
      )
    );
  }
}

/// Collect and scan all module declarations, top-level imports, and top-level forms before flattening.
[[nodiscard]] AlVal xan_mod_collect_all(auto forms, auto mods, auto mod_order, auto top_imps, auto top_forms) {
  if (al_is_null(forms)) {
    return al_cons(true, std::vector<AlVal>{
      mods,
      al_reverse(mod_order),
      al_reverse(top_imps),
      al_reverse(top_forms),
    });
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && xan_proper_list_p(f) && al_eq(al_head(f), al_sym("module"))) {
      if ((xan_proper_list_len(f) < int64_t{2}) || (!al_is_sym(al_head(al_tail(f))))) {
        return al_cons(nullptr, "Module error: malformed module declaration");
      } else {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        if (!al_truthy(xan_mod_valid_name_p(mname))) {
          return al_cons(nullptr, al_cat("Module error: invalid module name '", mname, "'"));
        } else if (al_has(mods, mname)) {
          return al_cons(nullptr, al_cat("Module error: duplicate module '", mname, "'"));
        } else {
          return xan_let_ok(
            (mv(
              xan_mod_scan_body(
                al_tail(al_tail(f)),
                mname,
                nullptr,
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                nullptr
              )
            ))(vr(xan_mod_verify_exports(al_at_c<0>(mv), al_at_c<1>(mv), al_at_c<2>(mv), mname))),
            [&]() -> AlVal {
              const auto exps1 = xan_mod_expand_trait_exports(
                al_tail(al_tail(f)),
                al_at_c<0>(mv),
                xan_mod_list_to_str_set(al_at_c<0>(mv), {}),
                nullptr
              );
              const auto expset = xan_mod_list_to_str_set(exps1, {});
              const auto rec = std::vector<AlVal>{
                exps1,
                al_at_c<1>(mv),
                al_at_c<2>(mv),
                al_at_c<3>(mv),
                al_at_c<4>(mv),
                expset,
                al_tail(al_tail(f)),
              };
              return xan_mod_collect_all(
                al_tail(forms),
                al_put(mods, mname, rec),
                al_cons(mname, mod_order),
                top_imps,
                top_forms
              );
            }()
          );
        }
      }
    } else if (al_is_pair(f) && xan_proper_list_p(f) && al_eq(al_head(f), al_sym("import"))) {
      if (al_is_null(al_tail(f)) ||
        (!al_is_sym(al_head(al_tail(f)))) ||
        (!al_truthy(xan_mod_valid_name_p(al_string_downcase(al_str(al_head(al_tail(f)))))))) {
        return al_cons(nullptr, "Module error: invalid top-level import");
      } else {
        return xan_mod_collect_all(al_tail(forms), mods, mod_order, al_cons(f, top_imps), top_forms);
      }
    } else {
      return xan_mod_collect_all(al_tail(forms), mods, mod_order, top_imps, al_cons(f, top_forms));
    }
  }
}

/// Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
/// module pass, its associated types, so exporting a trait exports `m/Elem` with it.
[[nodiscard]] AlVal xan_mod_trait_method_names(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(items)) &&
    al_equal(al_string_downcase(al_str(al_head(items))), ":super") &&
    al_is_pair(al_tail(items))) {
    return xan_mod_trait_method_names(al_tail(al_tail(items)), acc);
  } else if (!(al_is_pair(al_head(items)) &&
    xan_proper_list_p(al_head(items)) &&
    al_is_sym(al_head(al_head(items))))) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto msym = [&]() -> AlVal {
      if (al_truthy(xan_def_head_p(al_head(it))) || al_truthy(xan_mod_assoc_entry_p(it))) {
        if (al_is_pair(al_tail(it))) {
          return al_head(al_tail(it));
        } else {
          return nullptr;
        }
      } else {
        return al_head(it);
      }
    }();
    return xan_mod_trait_method_names(
      al_tail(items),
      al_if(al_is_sym(msym), [&]() { return al_cons(al_string_downcase(al_str(msym)), acc); }, [&]() { return acc; })
    );
  }
}

/// Append the method names of every exported trait to a module's export list: exporting a trait exports the
/// methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
[[nodiscard]] AlVal xan_mod_expand_trait_exports(auto body, auto exps, auto seen, auto acc) {
  if (al_is_null(body)) {
    return xan_append_fast(exps, al_reverse(acc));
  } else {
    const auto f = al_head(body);
    if (!(al_is_pair(f) &&
      xan_proper_list_p(f) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("trait")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f)))) &&
      al_has(seen, al_string_downcase(al_str(al_head(al_head(al_tail(f)))))))) {
      return xan_mod_expand_trait_exports(al_tail(body), exps, seen, acc);
    } else {
      return xan_mod_expand_trait_exports(
        al_tail(body),
        exps,
        seen,
        xan_mod_add_new_exports(
          xan_mod_trait_method_names(al_tail(al_tail(f)), nullptr),
          exps,
          acc
        )
      );
    }
  }
}

/// Add the method names a trait contributes, skipping any the module already exports by name.
[[nodiscard]] AlVal xan_mod_add_new_exports(auto ms, auto exps, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xan_mod_add_new_exports(
      al_tail(ms),
      exps,
      [&]() -> AlVal {
        if (al_truthy(xan_type_member_p(al_head(ms), exps)) ||
          al_truthy(xan_type_member_p(al_head(ms), acc))) {
          return acc;
        } else {
          return al_cons(al_head(ms), acc);
        }
      }()
    );
  }
}

/// Run DFS cycle detection across all declared modules to reject circular imports.
[[nodiscard]] AlVal xan_mod_check_cycles(auto morder, auto mods, auto visited) {
  if (al_is_null(morder)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_mod_cycle_dfs(al_head(morder), mods, AlMap{}, visited)))(),
      xan_mod_check_cycles(al_tail(morder), mods, r)
    );
  }
}

/// Flatten every module's body in declaration order using its resolved import environment.
[[nodiscard]] AlVal xan_mod_flatten_mods(auto morder, auto mods, auto acc) {
  if (al_is_null(morder)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto mn = al_head(morder);
    const auto minfo = al_get(mods, mn);
    return xan_let_ok(
      (ier(
        xan_mod_build_impenv(
          al_at_c<4>(minfo),
          mn,
          mods,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        )
      ))(fr(
        xan_mod_rw_form_list(
          al_at_c<6>(minfo),
          mn,
          al_at_c<1>(minfo),
          al_at_c<2>(minfo),
          ier,
          mods,
          nullptr
        )
      )),
      xan_mod_flatten_mods(al_tail(morder), mods, xan_rev_append(fr, acc))
    );
  }
}

/// Add the associated type names a top-level trait body declares to the top-level type scope.
[[nodiscard]] AlVal xan_mod_top_assoc_typs(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else if (al_truthy(xan_mod_assoc_entry_p(al_head(items))) &&
    al_is_pair(al_tail(al_head(items))) &&
    al_is_sym(al_head(al_tail(al_head(items)))) &&
    (!al_is_null(al_head(al_tail(al_head(items)))))) {
    return xan_mod_top_assoc_typs(
      al_tail(items),
      al_put(acc, al_string_downcase(al_str(al_head(al_tail(al_head(items))))), true)
    );
  } else {
    return xan_mod_top_assoc_typs(al_tail(items), acc);
  }
}

/// Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
/// type heads, and an unqualified import never captures a name the program itself declares.
[[nodiscard]] AlVal xan_mod_collect_top_typs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && xan_proper_list_p(f) && al_eq(al_head(f), al_sym("trait"))) {
      return xan_mod_collect_top_typs(
        al_tail(forms),
        xan_mod_top_assoc_typs(al_tail(al_tail(f)), acc)
      );
    } else if (al_is_pair(f) &&
      xan_proper_list_p(f) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("struct")) ||
        al_eq(al_head(f), al_sym("defstruct")) ||
        al_eq(al_head(f), al_sym("data")) ||
        al_eq(al_head(f), al_sym("type")))) {
      const auto hdr = xan_parse_type_header(al_head(al_tail(f)));
      if (al_is_null(hdr)) {
        return xan_mod_collect_top_typs(al_tail(forms), acc);
      } else {
        return xan_mod_collect_top_typs(
          al_tail(forms),
          al_put(acc, al_string_downcase(al_str(al_head(hdr))), true)
        );
      }
    } else {
      return xan_mod_collect_top_typs(al_tail(forms), acc);
    }
  }
}

/// Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports.
[[nodiscard]] AlVal xan_mod_collect_top_defs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      xan_proper_list_p(f) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xan_def_head_p(al_head(f)))) {
      const auto hdr = al_head(xan_mod_parse_where_hdr(al_head(al_tail(f))));
      if (al_is_null(hdr)) {
        return xan_mod_collect_top_defs(al_tail(forms), acc);
      } else {
        return xan_mod_collect_top_defs(
          al_tail(forms),
          al_put(acc, al_string_downcase(al_str(al_head(hdr))), true)
        );
      }
    } else {
      return xan_mod_collect_top_defs(al_tail(forms), acc);
    }
  }
}

/// True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
/// exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
/// module's private definitions, traits and trait methods from outside, straight past its export list.
[[nodiscard]] AlVal xan_mod_forged_name_p(auto s, auto mnames) {
  if (al_is_null(mnames)) {
    return nullptr;
  } else if ((al_len(s) > al_fx_add(al_len(al_head(mnames)), int64_t{2})) &&
    al_string_eq_at(s, int64_t{0}, al_cat(al_head(mnames), "__"))) {
    return true;
  } else {
    return xan_mod_forged_name_p(s, al_tail(mnames));
  }
}

/// Scan every symbol of a program for a forged flattened module member name.
[[nodiscard]] AlVal xan_mod_scan_forged(auto stk, auto mnames) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_pair(e)) {
      return xan_mod_scan_forged(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), mnames);
    } else if (al_is_vec(e)) {
      return xan_mod_scan_forged(
        xan_t9c_push_vec(e, al_fx_sub(al_len(e), int64_t{1}), al_tail(stk)),
        mnames
      );
    } else if (al_is_sym(e) &&
      (!al_is_null(e)) &&
      al_truthy(xan_mod_forged_name_p(al_string_downcase(al_str(e)), mnames))) {
      return al_str(e);
    } else {
      return xan_mod_scan_forged(al_tail(stk), mnames);
    }
  }
}

/// Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms.
[[nodiscard]] AlVal xan_flatten_modules(auto forms) {
  if (!al_truthy(xan_mod_has_forms_p(forms))) {
    return al_cons(true, forms);
  } else {
    return xan_let_ok(
      (cv(xan_mod_collect_all(forms, AlMap{}, nullptr, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto mods = al_at_c<0>(cv);
        const auto morder = al_at_c<1>(cv);
        const auto top_imps = al_at_c<2>(cv);
        const auto top_forms = al_at_c<3>(cv);
        const auto top_defs = xan_mod_collect_top_defs(top_forms, AlMap{});
        const auto top_typs = xan_mod_collect_top_typs(top_forms, AlMap{});
        return xan_let_ok(
          (cycr(xan_mod_check_cycles(morder, mods, AlMap{})))(_fg(
            [&]() -> AlVal {
              const auto bad = xan_mod_scan_forged(al_list(forms), morder);
              if (al_is_null(bad)) {
                return al_cons(true, nullptr);
              } else {
                return al_cons(nullptr, al_cat("Module error: reserved flattened module name is not allowed in source: ", bad));
              }
            }()
          )),
          xan_let_ok(
            (mr(xan_mod_flatten_mods(morder, mods, nullptr)))(tier(
              xan_mod_build_impenv(
                top_imps,
                nullptr,
                mods,
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{}
              )
            ), tfr(xan_mod_rw_form_list(top_forms, nullptr, top_defs, top_typs, tier, mods, nullptr))),
            al_cons(true, xan_append_fast(mr, tfr))
          )
        );
      }()
    );
  }
}

/// Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
/// Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
[[nodiscard]] AlVal xan_thread_bad_head_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "__xan_float") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "data") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases") ||
    al_equal(hn, "law") ||
    al_equal(hn, "bidi-law") ||
    al_equal(hn, "verify-theorem") ||
    al_equal(hn, "nil") ||
    al_equal(hn, "t"));
}

/// Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro.
[[nodiscard]] AlVal xan_has_thread_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, al_sym("->>"))) {
      return true;
    } else if (al_is_pair(e)) {
      return xan_has_thread_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
    } else if (al_is_vec(e)) {
      return xan_has_thread_loop(al_cons(xan_vec_to_list(e), rem));
    } else {
      return xan_has_thread_loop(rem);
    }
  }
}

/// Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders.
[[nodiscard]] AlVal xan_thread_used_loop(auto stk, auto used) {
  if (al_is_null(stk)) {
    return used;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      return xan_thread_used_loop(rem, al_put(used, al_string_downcase(al_str(e)), true));
    } else if (al_is_pair(e)) {
      return xan_thread_used_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), used);
    } else if (al_is_vec(e)) {
      return xan_thread_used_loop(al_cons(xan_vec_to_list(e), rem), used);
    } else {
      return xan_thread_used_loop(rem, used);
    }
  }
}

/// Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xan_thread_fresh(auto n, auto used) {
  const auto nm = al_cat("__th_", al_str(n));
  if (al_has(used, nm)) {
    return xan_thread_fresh(al_fx_add(n, int64_t{1}), used);
  } else {
    return std::make_tuple(al_sym(nm), al_fx_add(n, int64_t{1}), al_put(used, nm, true));
  }
}

/// Thread a temporary variable into the final argument position of one ->> pipeline step.
[[nodiscard]] AlVal xan_thread_apply_step(auto st, auto tsym) {
  if (al_is_sym(st)) {
    if (al_is_null(st) ||
      al_eq(st, true) ||
      al_truthy(xan_thread_bad_head_p(al_string_downcase(al_str(st))))) {
      return xan_err_cat("Invalid ->> step: ", al_format_sexp(st));
    } else {
      return al_cons(true, al_list(st, tsym));
    }
  } else if (al_is_pair(st) && xan_proper_list_p(st)) {
    const auto shd = al_head(st);
    if (al_truthy(xan_name_sym_p(shd)) &&
      (!al_truthy(xan_thread_bad_head_p(al_string_downcase(al_str(shd)))))) {
      return al_cons(true, xan_append_fast(st, al_list(tsym)));
    } else {
      return xan_err_cat("Invalid ->> step: ", al_format_sexp(st));
    }
  } else {
    return xan_err_cat("Invalid ->> step: ", al_format_sexp(st));
  }
}

/// Lower a multi-step ->> pipeline into a sequential let* binding chain.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_build_letstar(auto steps, auto prev_sym, auto n, auto used, auto acc) {
  const auto ar = xan_thread_apply_step(al_head(steps), prev_sym);
  if (al_is_null(al_head(ar))) {
    return std::make_tuple(nullptr, al_tail(ar), n, used);
  } else if (al_is_null(al_tail(steps))) {
    return std::make_tuple(true, al_list(al_sym("let*"), al_reverse(acc), al_tail(ar)), n, used);
  } else {
    const auto [nsym, n1, u1] = xan_thread_fresh(n, used);
    return xan_thread_build_letstar(
      al_tail(steps),
      nsym,
      n1,
      u1,
      al_cons(al_list(nsym, al_tail(ar)), acc)
    );
  }
}

/// Extend the lexical binder map across a list of match sub-patterns during ->> expansion.
[[nodiscard]] AlVal xan_thread_pat_bind_list(auto ps, auto bnd) {
  if (al_is_null(ps)) {
    return bnd;
  } else {
    return xan_thread_pat_bind_list(al_tail(ps), xan_thread_pat_bind(al_head(ps), bnd));
  }
}

/// Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors.
[[nodiscard]] AlVal xan_thread_pat_bind(auto pat, auto bnd) {
  if (al_is_sym(pat)) {
    if (al_is_null(pat) || al_eq(pat, true) || al_eq(pat, al_sym("_"))) {
      return bnd;
    } else {
      return al_put(bnd, pat, true);
    }
  } else if (al_is_pair(pat) && xan_proper_list_p(pat)) {
    const auto hd = al_head(pat);
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return bnd;
    } else {
      return xan_thread_pat_bind_list(al_tail(pat), bnd);
    }
  } else {
    return bnd;
  }
}

/// Hygienically expand ->> pipelines across a list of expressions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_list(auto xs, auto n, auto used, auto bnd, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto [ok, v, n1, u1] = xan_thread_expand_expr(al_head(xs), n, used, bnd);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v, n1, u1);
    } else {
      return xan_thread_expand_list(al_tail(xs), n1, u1, bnd, al_cons(v, acc));
    }
  }
}

/// Expand ->> in let/let*/par-let binding RHSes while tracking shadowed local binders.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xan_thread_expand_bnds(auto bnds, auto n, auto used, auto eval_bnd, auto body_bnd, auto seq_p, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(true, al_reverse(acc), n, used, body_bnd);
  } else {
    const auto b = al_head(bnds);
    const auto lp = al_if((al_is_pair(b) && xan_proper_list_p(b) && (xan_proper_list_len(b) == int64_t{2})), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (!al_is_null(lp)) {
      const auto [ok, rv, n1, u1] = xan_thread_expand_expr(al_head(al_tail(b)), n, used, eval_bnd);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, rv, n1, u1, body_bnd);
      } else {
        const auto nbnd = al_put(body_bnd, al_head(lp), true);
        const auto neval = al_if(al_truthy(seq_p), [&]() { return nbnd; }, [&]() { return eval_bnd; });
        return xan_thread_expand_bnds(
          al_tail(bnds),
          n1,
          u1,
          neval,
          nbnd,
          seq_p,
          al_cons(al_list(al_head(b), rv), acc)
        );
      }
    } else {
      return xan_thread_expand_bnds(
        al_tail(bnds),
        n,
        used,
        eval_bnd,
        body_bnd,
        seq_p,
        al_cons(b, acc)
      );
    }
  }
}

/// Expand ->> pipelines inside cond clause tests and bodies.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_cond(auto cls, auto n, auto used, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && xan_proper_list_p(cl)) {
      const auto [ok, cl2, n1, u1] = xan_thread_expand_list(cl, n, used, bnd, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, cl2, n1, u1);
      } else {
        return xan_thread_expand_cond(al_tail(cls), n1, u1, bnd, al_cons(cl2, acc));
      }
    } else {
      return xan_thread_expand_cond(al_tail(cls), n, used, bnd, al_cons(cl, acc));
    }
  }
}

/// Expand ->> pipelines inside case branch bodies while keeping literal keys intact.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_case(auto cls, auto n, auto used, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && xan_proper_list_p(cl)) {
      const auto [ok, b2, n1, u1] = xan_thread_expand_list(al_tail(cl), n, used, bnd, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, b2, n1, u1);
      } else {
        return xan_thread_expand_case(
          al_tail(cls),
          n1,
          u1,
          bnd,
          al_cons(al_cons(al_head(cl), b2), acc)
        );
      }
    } else {
      return xan_thread_expand_case(al_tail(cls), n, used, bnd, al_cons(cl, acc));
    }
  }
}

/// Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_match(auto cls, auto n, auto used, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && xan_proper_list_p(cl) && al_is_pair(al_tail(cl))) {
      const auto pat = al_head(cl);
      const auto rest = al_tail(cl);
      const auto abnd = xan_thread_pat_bind(pat, bnd);
      if (al_truthy(xan_when_kw_p(al_head(rest))) &&
        al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest)))) {
        const auto [ok, g2, n1, u1] = xan_thread_expand_expr(al_head(al_tail(rest)), n, used, abnd);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, g2, n1, u1);
        } else {
          const auto [ok2, b2, n2, u2] = xan_thread_expand_list(al_tail(al_tail(rest)), n1, u1, abnd, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, b2, n2, u2);
          } else {
            return xan_thread_expand_match(
              al_tail(cls),
              n2,
              u2,
              bnd,
              al_cons(al_cons(pat, al_cons(al_head(rest), al_cons(g2, b2))), acc)
            );
          }
        }
      } else {
        const auto [ok, b2, n1, u1] = xan_thread_expand_list(rest, n, used, abnd, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, b2, n1, u1);
        } else {
          return xan_thread_expand_match(al_tail(cls), n1, u1, bnd, al_cons(al_cons(pat, b2), acc));
        }
      }
    } else {
      return xan_thread_expand_match(al_tail(cls), n, used, bnd, al_cons(cl, acc));
    }
  }
}

/// Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_expr(auto expr, auto n, auto used, auto bnd) {
  if (!al_is_pair(expr)) {
    return std::make_tuple(true, expr, n, used);
  } else if (!xan_proper_list_p(expr)) {
    if (al_is_sym(al_head(expr)) && al_eq(al_head(expr), al_sym("->>"))) {
      return std::make_tuple(nullptr, "Malformed ->>: improper argument list", n, used);
    } else {
      return std::make_tuple(true, expr, n, used);
    }
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xan_thread_expand_list(expr, n, used, bnd, nullptr);
    } else if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return std::make_tuple(true, expr, n, used);
    } else if (al_eq(hd, al_sym("->>"))) {
      if (al_has(bnd, al_sym("->>"))) {
        return std::make_tuple(nullptr, "Hygiene violation: cannot call local variable '->>' in call-head position", n, used);
      } else if (al_is_null(args)) {
        return std::make_tuple(nullptr, "Syntax error: ->> requires at least 1 argument", n, used);
      } else if (al_is_null(al_tail(args))) {
        return xan_thread_expand_expr(al_head(args), n, used, bnd);
      } else {
        const auto [tsym, n1, u1] = xan_thread_fresh(n, used);
        const auto [ok, built, n2, u2] = xan_thread_build_letstar(
          al_tail(args),
          tsym,
          n1,
          u1,
          al_list(al_list(tsym, al_head(args)))
        );
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, built, n2, u2);
        } else {
          return xan_thread_expand_expr(built, n2, u2, bnd);
        }
      }
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
      al_is_pair(args) &&
      xan_proper_list_p(al_head(args))) {
      const auto [ok, b2, n1, u1, nbnd] = xan_thread_expand_bnds(
        al_head(args),
        n,
        used,
        bnd,
        bnd,
        al_eq(hd, al_sym("let*")),
        nullptr
      );
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, b2, n1, u1);
      } else {
        const auto [ok2, bd2, n2, u2] = xan_thread_expand_list(al_tail(args), n1, u1, nbnd, nullptr);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, bd2, n2, u2);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(b2, bd2)), n2, u2);
        }
      }
    } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
      (!(al_has(bnd, hd))) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto [ok, p2, n1, u1] = xan_thread_expand_expr(al_head(al_tail(args)), n, used, bnd);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, p2, n1, u1);
      } else {
        const auto nbnd = al_if(xan_proper_list_p(al_head(args)), [&]() { return xan_mod_bind_syms(xan_extract_binder_names(al_head(args), nullptr), bnd); }, [&]() { return bnd; });
        const auto [ok2, bd2, n2, u2] = xan_thread_expand_list(al_tail(al_tail(args)), n1, u1, nbnd, nullptr);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, bd2, n2, u2);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), al_cons(p2, bd2))), n2, u2);
        }
      }
    } else if (al_eq(hd, al_sym("lambda")) && (!(al_has(bnd, hd))) && al_is_pair(args)) {
      const auto nbnd = al_if(xan_proper_list_p(al_head(args)), [&]() { return xan_mod_bind_syms(xan_extract_binder_names(al_head(args), nullptr), bnd); }, [&]() { return bnd; });
      const auto lrest = al_tail(args);
      if (al_is_pair(lrest) &&
        al_truthy(xan_arrow_sym_p(al_head(lrest))) &&
        al_is_pair(al_tail(lrest)) &&
        al_is_pair(al_tail(al_tail(lrest)))) {
        const auto [ok, bd2, n1, u1] = xan_thread_expand_list(al_tail(al_tail(lrest)), n, used, nbnd, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, bd2, n1, u1);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), al_cons(al_head(lrest), al_cons(al_head(al_tail(lrest)), bd2)))), n1, u1);
        }
      } else {
        const auto [ok, bd2, n1, u1] = xan_thread_expand_list(lrest, n, used, nbnd, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, bd2, n1, u1);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), bd2)), n1, u1);
        }
      }
    } else if (al_eq(hd, al_sym("cond"))) {
      const auto [ok, c2, n1, u1] = xan_thread_expand_cond(args, n, used, bnd, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, c2, n1, u1);
      } else {
        return std::make_tuple(true, al_cons(hd, c2), n1, u1);
      }
    } else if (al_eq(hd, al_sym("case")) && al_is_pair(args)) {
      const auto [ok, k2, n1, u1] = xan_thread_expand_expr(al_head(args), n, used, bnd);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, k2, n1, u1);
      } else {
        const auto [ok2, c2, n2, u2] = xan_thread_expand_case(al_tail(args), n1, u1, bnd, nullptr);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, c2, n2, u2);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(k2, c2)), n2, u2);
        }
      }
    } else if (al_eq(hd, al_sym("match")) && al_is_pair(args)) {
      const auto [ok, s2, n1, u1] = xan_thread_expand_expr(al_head(args), n, used, bnd);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, s2, n1, u1);
      } else {
        const auto [ok2, c2, n2, u2] = xan_thread_expand_match(al_tail(args), n1, u1, bnd, nullptr);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, c2, n2, u2);
        } else {
          return std::make_tuple(true, al_cons(hd, al_cons(s2, c2)), n2, u2);
        }
      }
    } else {
      const auto [ok, a2, n1, u1] = xan_thread_expand_list(args, n, used, bnd, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, a2, n1, u1);
      } else {
        return std::make_tuple(true, al_cons(hd, a2), n1, u1);
      }
    }
  }
}

/// Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xan_thread_expand_params(auto ps, auto n, auto used, auto bnd, auto acc) {
  if (al_is_null(ps)) {
    return std::make_tuple(true, al_reverse(acc), n, used, bnd);
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xan_rest_kw_p(p))) {
      return xan_thread_expand_params(al_tail(ps), n, used, bnd, al_cons(p, acc));
    } else if (al_is_sym(p)) {
      return xan_thread_expand_params(al_tail(ps), n, used, al_put(bnd, p, true), al_cons(p, acc));
    } else if (al_is_pair(p) &&
      xan_proper_list_p(p) &&
      (xan_proper_list_len(p) == int64_t{2}) &&
      al_is_sym(al_head(p))) {
      return xan_thread_expand_params(
        al_tail(ps),
        n,
        used,
        al_put(bnd, al_head(p), true),
        al_cons(p, acc)
      );
    } else if (al_is_pair(p) &&
      xan_proper_list_p(p) &&
      (xan_proper_list_len(p) == int64_t{3}) &&
      al_is_sym(al_head(p))) {
      const auto nbnd = al_put(bnd, al_head(p), true);
      const auto [ok, pr2, n1, u1] = xan_thread_expand_expr(al_nth(int64_t{2}, p), n, used, nbnd);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, pr2, n1, u1, nbnd);
      } else {
        return xan_thread_expand_params(
          al_tail(ps),
          n1,
          u1,
          nbnd,
          al_cons(al_list(al_head(p), al_head(al_tail(p)), pr2), acc)
        );
      }
    } else {
      return xan_thread_expand_params(al_tail(ps), n, used, bnd, al_cons(p, acc));
    }
  }
}

/// Expand ->> pipelines in return refinements, contract clauses, and function body expressions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xan_thread_expand_rest(auto rest, auto n, auto used, auto bnd) {
  if (al_is_pair(rest) &&
    al_truthy(xan_arrow_sym_p(al_head(rest))) &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    const auto rt = al_head(al_tail(rest));
    const auto after = al_tail(al_tail(rest));
    const auto [ok, rt2, n1, u1] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_is_pair(rt) &&
        xan_proper_list_p(rt) &&
        (xan_proper_list_len(rt) == int64_t{2}) &&
        al_is_pair(al_head(al_tail(rt))) &&
        (!(al_is_sym(al_head(rt)) &&
          al_truthy([&]() -> AlVal {
            const auto s0 = al_string_downcase(al_str(al_head(rt)));
            return (al_equal(s0, "?") ||
              al_equal(s0, "or") ||
              al_equal(s0, "tuple") ||
              al_equal(s0, "values") ||
              al_equal(s0, "fn") ||
              al_equal(s0, "struct"));
          }())))) {
        const auto [okp, pr2, np, up] = xan_thread_expand_expr(
          al_head(al_tail(rt)),
          n,
          used,
          al_put(bnd, al_sym("result"), true)
        );
        if (al_is_null(okp)) {
          return std::make_tuple(nullptr, pr2, np, up);
        } else {
          return std::make_tuple(true, al_list(al_head(rt), pr2), np, up);
        }
      } else {
        return std::make_tuple(true, rt, n, used);
      }
    }();
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, rt2, n1, u1);
    } else if (al_is_pair(after) &&
      al_truthy(xan_cap_form_p(al_head(after))) &&
      al_is_pair(al_tail(after))) {
      const auto [ok2, b2, n2, u2] = xan_thread_expand_list(al_tail(after), n1, u1, bnd, nullptr);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b2, n2, u2);
      } else {
        return std::make_tuple(true, al_cons(al_head(rest), al_cons(rt2, al_cons(al_head(after), b2))), n2, u2);
      }
    } else {
      const auto [ok2, b2, n2, u2] = xan_thread_expand_list(after, n1, u1, bnd, nullptr);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b2, n2, u2);
      } else {
        return std::make_tuple(true, al_cons(al_head(rest), al_cons(rt2, b2)), n2, u2);
      }
    }
  } else if (al_is_pair(rest) && al_truthy(xan_cap_form_p(al_head(rest))) && al_is_pair(al_tail(rest))) {
    const auto [ok, b2, n1, u1] = xan_thread_expand_list(al_tail(rest), n, used, bnd, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, b2, n1, u1);
    } else {
      return std::make_tuple(true, al_cons(al_head(rest), b2), n1, u1);
    }
  } else {
    return xan_thread_expand_list(rest, n, used, bnd, nullptr);
  }
}

/// Expand ->> pipelines across all top-level definitions, laws, and expressions.
[[nodiscard]] AlVal xan_thread_expand_top_loop(auto forms, auto n, auto used, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && xan_proper_list_p(f) && al_is_sym(al_head(f))) {
      const auto hd = al_head(f);
      if (al_eq(hd, al_sym("struct")) ||
        al_eq(hd, al_sym("defstruct")) ||
        al_eq(hd, al_sym("data")) ||
        al_eq(hd, al_sym("type")) ||
        al_eq(hd, al_sym("export")) ||
        al_eq(hd, al_sym("extern-c")) ||
        al_eq(hd, al_sym("export-c"))) {
        return xan_thread_expand_top_loop(al_tail(forms), n, used, al_cons(f, acc));
      } else if (al_truthy(xan_def_head_p(hd)) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        xan_proper_list_p(al_nth(int64_t{2}, f))) {
        const auto [ok, ps2, n1, u1, bnd] = xan_thread_expand_params(al_nth(int64_t{2}, f), n, used, AlMap{}, nullptr);
        if (al_is_null(ok)) {
          return al_cons(nullptr, ps2);
        } else {
          const auto [ok2, r2, n2, u2] = xan_thread_expand_rest(al_tail(al_tail(al_tail(f))), n1, u1, bnd);
          if (al_is_null(ok2)) {
            return al_cons(nullptr, r2);
          } else {
            return xan_thread_expand_top_loop(
              al_tail(forms),
              n2,
              u2,
              al_cons(al_cons(hd, al_cons(al_head(al_tail(f)), al_cons(ps2, r2))), acc)
            );
          }
        }
      } else if ((al_eq(hd, al_sym("law")) ||
          al_eq(hd, al_sym("bidi-law")) ||
          al_eq(hd, al_sym("verify-theorem"))) &&
        (xan_proper_list_len(f) >= int64_t{5}) &&
        al_is_sym(al_head(al_tail(f))) &&
        xan_proper_list_p(al_nth(int64_t{2}, f))) {
        const auto lbnd = al_if(xan_all_symbols_p(al_nth(int64_t{2}, f)), [&]() { return xan_mod_bind_syms(al_nth(int64_t{2}, f), AlMap{}); }, [&]() { return AlMap{}; });
        const auto [ok1, l2, n1, u1] = xan_thread_expand_expr(al_nth(int64_t{3}, f), n, used, lbnd);
        if (al_is_null(ok1)) {
          return al_cons(nullptr, l2);
        } else {
          const auto [ok2, r2, n2, u2] = xan_thread_expand_expr(al_nth(int64_t{4}, f), n1, u1, lbnd);
          if (al_is_null(ok2)) {
            return al_cons(nullptr, r2);
          } else {
            return xan_thread_expand_top_loop(
              al_tail(forms),
              n2,
              u2,
              al_cons(al_cons(hd, al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), al_cons(l2, al_cons(r2, al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))))), acc)
            );
          }
        }
      } else {
        const auto [ok, f2, n1, u1] = xan_thread_expand_expr(f, n, used, AlMap{});
        if (al_is_null(ok)) {
          return al_cons(nullptr, f2);
        } else {
          return xan_thread_expand_top_loop(al_tail(forms), n1, u1, al_cons(f2, acc));
        }
      }
    } else if (al_is_pair(f) && al_is_sym(al_head(f)) && al_eq(al_head(f), al_sym("->>"))) {
      return al_cons(nullptr, "Malformed ->>: improper argument list");
    } else {
      return xan_thread_expand_top_loop(al_tail(forms), n, used, al_cons(f, acc));
    }
  }
}

/// Hygienically desugar all ->> thread-last forms across a flattened program.
[[nodiscard]] AlVal xan_expand_thread_forms(auto forms) {
  if (!al_truthy(xan_has_thread_loop(al_list(forms)))) {
    return al_cons(true, forms);
  } else {
    const auto used = xan_thread_used_loop(al_list(forms), AlMap{});
    return xan_thread_expand_top_loop(forms, int64_t{1}, used, nullptr);
  }
}

