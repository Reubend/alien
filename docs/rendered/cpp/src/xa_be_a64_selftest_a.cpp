// [Alien pure view (cpp) | 93 fns, 0 structs | 1 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_be_a64_p4_codegen_selftest_exact_armv8_word_encodings();
[[nodiscard]] AlVal xa_be_a64_p4_codegen_selftest_peephole_unit_checks_jump();
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_exact_armv8_word_encodings();
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_full_air_l_compilation();
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_x29_derived();
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_rev_ok(auto rev_hp, auto rev_fl, auto rev_al, auto rev_tr, auto rev_gc_bl, auto rev_gc_tr, auto rev_fp_mv, auto rev_fp_sub, auto rev_xzr, auto rev_fp_alias, auto rev_fp_off, auto rev_fp_loop);
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_peephole_round_3_cmp();
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_sw_ok(auto fr_unc, auto fr_cnt, auto sw_out, auto sw_haz);
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_full_air_l_compilation(auto fr_cnt);
[[nodiscard]] AlVal xa_be_a64_csp_own_peep_selftest();
[[nodiscard]] AlVal xa_be_a64_td_x1617_selftest();
[[nodiscard]] AlVal xa_be_a64_cold_stub_csel_selftest();
[[nodiscard]] AlVal xa_be_a64_compile_fns_packed_loop_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sst, auto sv_m, auto nhr);
[[nodiscard]] AlVal xa_be_a64_compile_mod_packed_par_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto nhr);
[[nodiscard]] AlVal xa_be_a64_compile_mod_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p);

/// Selftest helper: check whether an AArch64 IR list contains any instruction with mnemonic `op`.
[[nodiscard]] AlVal xa_be_a64_ir_has_op_p(auto ir, auto op) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), op)) {
    return true;
  } else {
    return xa_be_a64_ir_has_op_p(al_tail(ir), op);
  }
}

/// Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
[[nodiscard]] AlVal xa_be_a64_ir_has_exact_op_p(auto ir, auto pat) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), pat)) {
    return true;
  } else {
    return xa_be_a64_ir_has_exact_op_p(al_tail(ir), pat);
  }
}

/// Selftest helper: return the 0-based index of the first AArch64 IR instruction matching `pat`, or -1 if absent.
[[nodiscard]] AlVal xa_be_a64_ir_index_exact(auto ir, auto pat, auto idx) {
  if (al_is_null(ir)) {
    return int64_t{-1};
  } else if (al_equal(al_head(ir), pat)) {
    return idx;
  } else {
    return xa_be_a64_ir_index_exact(al_tail(ir), pat, al_fx_add(idx, int64_t{1}));
  }
}

/// Selftest helper: return the 0-based index of the first AArch64 IR instruction with mnemonic `op`, or -1 if absent.
[[nodiscard]] AlVal xa_be_a64_ir_index_op(auto ir, auto op, auto idx) {
  if (al_is_null(ir)) {
    return int64_t{-1};
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), op)) {
    return idx;
  } else {
    return xa_be_a64_ir_index_op(al_tail(ir), op, al_fx_add(idx, int64_t{1}));
  }
}

/// Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
[[nodiscard]] AlVal xa_be_a64_ir_count_op_loop(auto ir, auto op, auto acc) {
  if (al_is_null(ir)) {
    return acc;
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), op)) {
    return xa_be_a64_ir_count_op_loop(al_tail(ir), op, al_fx_add(acc, int64_t{1}));
  } else {
    return xa_be_a64_ir_count_op_loop(al_tail(ir), op, acc);
  }
}

/// Selftest helper: check whether an AArch64 IR list defines `(lbl <lbl>)`.
[[nodiscard]] AlVal xa_be_a64_ir_has_lbl_def_p(auto ir, auto lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(al_sym("lbl"), lbl))) {
    return true;
  } else {
    return xa_be_a64_ir_has_lbl_def_p(al_tail(ir), lbl);
  }
}

/// Selftest helper: check whether an AArch64 IR list branches to or calls `lbl`.
[[nodiscard]] AlVal xa_be_a64_ir_has_lbl_ref_p(auto ir, auto lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy([&]() -> AlVal {
      const auto op = al_head(al_head(ir));
      return (((al_eq(op, al_sym("b")) || al_eq(op, al_sym("bl"))) &&
          al_equal(al_nth(int64_t{1}, al_head(ir)), lbl)) ||
        ((al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
          al_equal(al_nth(int64_t{2}, al_head(ir)), lbl)) ||
        ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
          al_equal(al_nth(int64_t{3}, al_head(ir)), lbl)));
    }())) {
    return true;
  } else {
    return xa_be_a64_ir_has_lbl_ref_p(al_tail(ir), lbl);
  }
}

/// Return the multi-function AIR selftest module exercising arithmetic, FP/f32, SIMD, atomics, arenas, catches, and batch alloc.
[[nodiscard]] AlVal xa_be_a64_selftest_src() {
  return "(air-module be_a64_test\n    (data d_str string \"hello\")\n    (data d_big bigint 123456789012345678901234567890)\n    (data d_f64 f64 3.5)\n    (data d_pair pair (1 . 2))\n    (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n      (attrs (effects read write alloc move hp) (caps))\n      (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) a)\n        (l.store (type val) p (i 16) g)\n        (= (pv val) (l.tag p (i 1)))\n        (l.store.wb (type val) pv (i 7) b)\n        (ret pv g)))\n    (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n      (attrs (effects div trap) (caps))\n      (block entry ((x i64) (y i64) (fx f64) (fy f64))\n        (= ((s i64) (ovf b1)) (l.add.ovf x y))\n        (= ((mp i64) (mov b1)) (l.mul.ovf x y))\n        (= (q i64) (l.sdiv s y))\n        (= (r i64) (l.srem mp y))\n        (= (sh i64) (l.shl q r))\n        (= (rt i32) (l.trunc q))\n        (= (r32 i32) (l.trunc r))\n        (= (rr i32) (l.rotr32 rt r32))\n        (= (pc i64) (l.popcnt sh))\n        (= (lz i64) (l.clz pc))\n        (= (tz i64) (l.ctz lz))\n        (= (has_neon b1) (l.cpu.has (sym neon)))\n        (= (fz f64) (l.fadd fx fy))\n        (= (fm f64) (l.fma fx fy fz))\n        (= (fs f64) (l.fsqrt fm))\n        (= (fc b1) (l.fcmp (sym ult) fx fs))\n        (= (f32a f32) (l.cvt.f32.f64 fx))\n        (= (f32b f32) (l.cvt.f32.f64 fy))\n        (= (f32m f32) (l.fma f32a f32b f32a))\n        (= (f32s f32) (l.fsqrt f32m))\n        (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n        (= (fc64 i64) (l.zext fc))\n        (= (f32c64 i64) (l.zext f32c))\n        (= (cboth i64) (l.or fc64 f32c64))\n        (= (tzc i64) (l.add tz cboth))\n        (= (rri i64) (l.zext rr))\n        (= (tzi i64) (l.add tzc rri))\n        (= (fi i64) (l.cvt.i64.f64 fm))\n        (= (mov64 i64) (l.zext mov))\n        (= (sel0 i64) (l.select ovf fi tzi))\n        (= (sel i64) (l.add sel0 mov64))\n        (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n      (block b0 ((v0 i64))\n        (= (b0v i64) (l.add v0 (i 10)))\n        (ret b0v))\n      (block b1 ((v1 i64))\n        (= (b1v i64) (l.sub v1 (i 1)))\n        (ret b1v))\n      (block bdef ((vd i64))\n        (ret vd)))\n    (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n      (attrs (effects) (caps))\n      (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n        (= (s89 f64) (l.fadd a8 a9))\n        (= (s f64) (l.fadd a0 s89))\n        (= (cinf val) (h.const (f inf)))\n        (ret cinf s)))\n    (func simd_mem ((p ptr) (n i64)) -> (i64)\n      (attrs (effects read write alloc move hp sync) (caps))\n      (block entry ((p ptr) (n i64))\n        (l.storex (type i64) p n (i 8) (i 0) (i 42))\n        (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n        (= (c1 i32) (l.trunc (i 1)))\n        (= (c2 i32) (l.trunc (i 2)))\n        (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n        (= (cnil val) (h.const nil))\n        (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n        (= (dynt val) (l.tag dynp (i 1)))\n        (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n        (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n        (= (vc (vec f64 2)) (v.fma va vb va))\n        (v.store (type (vec f64 2)) dynp (i 0) vc)\n        (= (rsum f64) (v.reduce vc))\n        (= (c7 i32) (l.trunc (i 7)))\n        (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n        (= (vj (vec i32 4)) (v.add vi vi))\n        (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n        (= (msk i64) (v.movemask vceq))\n        (= (ri i64) (l.cvt.i64.f64 rsum))\n        (= (s1 i64) (l.add msk ri))\n        (= (s2 i64) (l.add lv s1))\n        (ret s2)))\n    (func arena_catch_mv ((x val) (n i64)) -> (val)\n      (attrs (effects read write alloc move hp trap div) (caps dyn))\n      (block entry ((x val) (n i64))\n        (= cnil (h.const nil))\n        (= ct (h.const t))\n        (= csym (h.const (sym foo)))\n        (= cstr (h.const \"hi\"))\n        (= cs (h.const (data d_str)))\n        (= cb (h.const (data d_big)))\n        (= cf (h.const (data d_f64)))\n        (= cp (h.const (data d_pair)))\n        (= clo0 (h.clo.new (sym helper)))\n        (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n        (h.arena.enter)\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) r0)\n        (l.store (type val) p (i 16) r1)\n        (= (av val) (l.tag p (i 1)))\n        (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n        (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n        (h.catch.enter (blk hblk))\n        (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n        (h.catch.exit)\n        (ret cv))\n      (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n        (ret hv0)))\n    (func tail_fp_target ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (= (s f64) (l.fadd a b))\n        (ret s)))\n    (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (tailcall tail_fp_target b a)))\n    (func m3_features ((x val) (y i64)) -> (val)\n      (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n      (block entry ((x val) (y i64))\n        (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n        (l.store (type val) p1 (i 8) x)\n        (l.store (type val) p1 (i 16) x)\n        (= (t1 val) (l.tag p1 (i 1)))\n        (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n        (l.store (type val) p2 (i 8) t1)\n        (l.store (type val) p2 (i 16) t1)\n        (= (t2 val) (l.tag p2 (i 1)))\n        (ret t2)))\n    (func reg_fixes ((p ptr) (idx i64) (a f32)) -> (f32)\n      (attrs (effects read write) (caps))\n      (block entry ((p ptr) (idx i64) (a f32))\n        (l.store (type f64) p idx (f #x3ff0000000000001))\n        (= (fa f32) (l.fadd a a))\n        (ret fa))))";
}

/// Return the privileged AIR selftest module testing `l.sys`, `l.hp.get/set`, `noguard`, and `(entry ...)` aliases.
[[nodiscard]] AlVal xa_be_a64_selftest_priv_src() {
  return "(air-module be_a64_priv (attrs privileged)\n    (func sys_demo ((fd i64) (buf ptr) (n i64)) -> (i64)\n      (attrs (effects read write move hp trap div sync) (caps io) noguard (entry \"my_sys_alias\"))\n      (block entry ((fd i64) (buf ptr) (n i64))\n        (= (r i64) (l.sys (sym write) fd buf n))\n        (= (hp i64) (l.hp.get))\n        (l.hp.set hp)\n        (ret r))))";
}

/// Verify that far-branch widening encodes unconditional `AL`/`NV` (cond 14/15) as `B target; NOP` in ELF and XAO1.
[[nodiscard]] AlVal xa_be_a64_far_unconditional_selftest() {
  const auto tbl = al_put(AlMap{}, "far", al_cons(int64_t{1048584}, true));
  const auto expected = al_cons(int64_t{335806466}, int64_t{3573751839LL});
  const auto local = xa_be_a64_enc_text_xao_bcond_far("nv", "far", int64_t{0}, tbl, nullptr, nullptr);
  const auto external = xa_be_a64_enc_text_xao_bcond_far(
    int64_t{15},
    "external",
    int64_t{0},
    tbl,
    nullptr,
    nullptr
  );
  if (al_equal(expected, xa_be_a64_bcond_far_words("al", "far", int64_t{0}, tbl)) &&
    al_equal(expected, xa_be_a64_bcond_far_words(int64_t{15}, "far", int64_t{0}, tbl)) &&
    al_equal(local, al_list(
      al_list(xa_pk_u32(int64_t{3573751839LL}), xa_pk_u32(int64_t{335806466})),
      nullptr
    )) &&
    al_equal(external, al_list(
      al_list(xa_pk_u32(int64_t{3573751839LL}), xa_pk_u32(int64_t{335544320})),
      al_list(al_list("TEXT_REL_A64_JUMP26", int64_t{0}, "external"))
    ))) {
    return true;
  } else {
    throw std::runtime_error(al_str("AArch64 far AL/NV branch encoding failed"));
  }
}

/// Verify that streaming packed assembly encodes local and external `bcond-far` with `AL`/`NV` correctly.
[[nodiscard]] AlVal xa_be_a64_packed_far_unconditional_selftest() {
  const auto ltbl = al_put(AlMap{}, int64_t{1}, al_cons(int64_t{1048584}, true));
  const auto local = xa_be_a64_fn_encode_loop(
    al_list(al_list(al_sym("bcond-far"), "nv", int64_t{1})),
    int64_t{0},
    int64_t{0},
    ltbl,
    AlMap{},
    nullptr,
    nullptr,
    int64_t{0}
  );
  const auto external = xa_be_a64_fn_encode_loop(
    al_list(al_list(al_sym("bcond-far"), int64_t{15}, "external")),
    int64_t{0},
    int64_t{0},
    ltbl,
    AlMap{},
    nullptr,
    nullptr,
    int64_t{0}
  );
  if (al_equal(local, al_list(
      al_list(xa_pk_u32(int64_t{3573751839LL}), xa_pk_u32(int64_t{335806466})),
      nullptr,
      int64_t{2}
    )) &&
    al_equal(external, al_list(
      al_list(xa_pk_u32(int64_t{3573751839LL}), xa_pk_u32(int64_t{0})),
      al_list(al_list(al_sym("b26"), int64_t{0}, "external", int64_t{335544320})),
      int64_t{2}
    ))) {
    return true;
  } else {
    throw std::runtime_error(al_str("AArch64 packed far NV branch encoding failed"));
  }
}

/// LLVM-sourced (clang --target=aarch64-linux-gnu, objdump) words for the NEON forms of xa-be-a64-inst-word, covering
/// every mnemonic, arrangement class, shift/lane limit and register extreme the lowering emits (the FDIV / FSQRT
/// vector words come from the Arm ARM field layout, each checked against GNU objdump -m aarch64).
[[nodiscard]] AlVal xa_be_a64_neon_enc_table() {
  return sexp(
    sexp(
      sexp(al_sym("v-add"), al_sym("b8"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{237143072}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("b16"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{1311081603}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("h4"), int64_t{6}, int64_t{7}, int64_t{8}),
      int64_t{241730790}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("h8"), int64_t{9}, int64_t{10}, int64_t{11}),
      int64_t{1315669321}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("s2"), int64_t{12}, int64_t{13}, int64_t{14}),
      int64_t{246318508}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("s4"), int64_t{15}, int64_t{16}, int64_t{17}),
      int64_t{1320257039}
    ),
    sexp(
      sexp(al_sym("v-add"), al_sym("d2"), int64_t{29}, int64_t{30}, int64_t{31}),
      int64_t{1325369309}
    ),
    sexp(
      sexp(al_sym("v-mul"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{1310891040}
    ),
    sexp(
      sexp(al_sym("v-mul"), al_sym("h8"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{1315282051}
    ),
    sexp(
      sexp(al_sym("v-mul"), al_sym("s2"), int64_t{6}, int64_t{7}, int64_t{8}),
      int64_t{245931238}
    ),
    sexp(
      sexp(al_sym("v-mul"), al_sym("s4"), int64_t{30}, int64_t{31}, int64_t{0}),
      int64_t{1319149566}
    ),
    sexp(
      sexp(al_sym("v-mla"), al_sym("h4"), int64_t{1}, int64_t{2}, int64_t{3}),
      int64_t{241407041}
    ),
    sexp(
      sexp(al_sym("v-mla"), al_sym("s4"), int64_t{31}, int64_t{30}, int64_t{29}),
      int64_t{1321048031}
    ),
    sexp(
      sexp(al_sym("v-smin"), al_sym("b8"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{237136928}
    ),
    sexp(
      sexp(al_sym("v-smin"), al_sym("b16"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{1311075459}
    ),
    sexp(
      sexp(al_sym("v-smin"), al_sym("h8"), int64_t{9}, int64_t{10}, int64_t{11}),
      int64_t{1315663177}
    ),
    sexp(
      sexp(al_sym("v-smin"), al_sym("s4"), int64_t{15}, int64_t{16}, int64_t{17}),
      int64_t{1320250895}
    ),
    sexp(
      sexp(al_sym("v-smax"), al_sym("b8"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{237134880}
    ),
    sexp(
      sexp(al_sym("v-smax"), al_sym("b16"), int64_t{31}, int64_t{30}, int64_t{29}),
      int64_t{1312647135}
    ),
    sexp(
      sexp(al_sym("v-smax"), al_sym("h8"), int64_t{4}, int64_t{5}, int64_t{6}),
      int64_t{1315333284}
    ),
    sexp(
      sexp(al_sym("v-smax"), al_sym("s4"), int64_t{10}, int64_t{11}, int64_t{12}),
      int64_t{1319921002}
    ),
    sexp(
      sexp(al_sym("v-bsl"), al_sym("b8"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{778181664}
    ),
    sexp(
      sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{31}, int64_t{30}, int64_t{29}),
      int64_t{1853693919}
    ),
    sexp(
      sexp(al_sym("v-cmeq"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{1847757856}
    ),
    sexp(
      sexp(al_sym("v-cmeq"), al_sym("s2"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{782601347}
    ),
    sexp(
      sexp(al_sym("v-cmeq"), al_sym("d2"), int64_t{6}, int64_t{7}, int64_t{8}),
      int64_t{1860734182}
    ),
    sexp(
      sexp(al_sym("v-cmgt"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{1310864416}
    ),
    sexp(
      sexp(al_sym("v-cmgt"), al_sym("d2"), int64_t{6}, int64_t{7}, int64_t{8}),
      int64_t{1323840742}
    ),
    sexp(
      sexp(al_sym("v-fadd"), al_sym("s2"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{237163552}
    ),
    sexp(
      sexp(al_sym("v-fadd"), al_sym("s4"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{1311102083}
    ),
    sexp(
      sexp(al_sym("v-fadd"), al_sym("d2"), int64_t{30}, int64_t{31}, int64_t{29}),
      int64_t{1316870142}
    ),
    sexp(
      sexp(al_sym("v-fmul"), al_sym("s4"), int64_t{6}, int64_t{7}, int64_t{8}),
      int64_t{1848171750}
    ),
    sexp(
      sexp(al_sym("v-fmul"), al_sym("d2"), int64_t{9}, int64_t{10}, int64_t{11}),
      int64_t{1852562761}
    ),
    sexp(
      sexp(al_sym("v-fdiv"), al_sym("d2"), int64_t{9}, int64_t{10}, int64_t{11}),
      int64_t{1852570953}
    ),
    sexp(
      sexp(al_sym("v-fdiv"), al_sym("d2"), int64_t{31}, int64_t{30}, int64_t{29}),
      int64_t{1853751263}
    ),
    sexp(
      sexp(al_sym("v-fdiv"), al_sym("d2"), int64_t{0}, int64_t{0}, int64_t{0}),
      int64_t{1851849728}
    ),
    sexp(
      sexp(al_sym("v-fdiv"), al_sym("s4"), int64_t{3}, int64_t{4}, int64_t{5}),
      int64_t{1847983235}
    ),
    sexp(
      sexp(al_sym("v-fdiv"), al_sym("s2"), int64_t{12}, int64_t{13}, int64_t{14}),
      int64_t{774831532}
    ),
    sexp(
      sexp(al_sym("v-fsqrt"), al_sym("d2"), int64_t{9}, int64_t{10}),
      int64_t{1860303177}
    ),
    sexp(
      sexp(al_sym("v-fsqrt"), al_sym("d2"), int64_t{31}, int64_t{30}),
      int64_t{1860303839}
    ),
    sexp(
      sexp(al_sym("v-fsqrt"), al_sym("d2"), int64_t{0}, int64_t{31}),
      int64_t{1860303840}
    ),
    sexp(
      sexp(al_sym("v-fsqrt"), al_sym("s4"), int64_t{15}, int64_t{16}),
      int64_t{1856109071}
    ),
    sexp(sexp(al_sym("v-fsqrt"), al_sym("s2"), int64_t{1}, int64_t{2}), int64_t{782366785}),
    sexp(
      sexp(al_sym("v-fmla"), al_sym("s2"), int64_t{12}, int64_t{13}, int64_t{14}),
      int64_t{237948332}
    ),
    sexp(
      sexp(al_sym("v-fmla"), al_sym("s4"), int64_t{15}, int64_t{16}, int64_t{17}),
      int64_t{1311886863}
    ),
    sexp(
      sexp(al_sym("v-fmla"), al_sym("d2"), int64_t{31}, int64_t{30}, int64_t{0}),
      int64_t{1314967519}
    ),
    sexp(
      sexp(al_sym("v-fmls"), al_sym("s4"), int64_t{15}, int64_t{16}, int64_t{17}),
      int64_t{1320275471}
    ),
    sexp(
      sexp(al_sym("v-fmls"), al_sym("d2"), int64_t{31}, int64_t{30}, int64_t{0}),
      int64_t{1323356127}
    ),
    sexp(
      sexp(al_sym("v-fcmeq"), al_sym("s4"), int64_t{1}, int64_t{2}, int64_t{3}),
      int64_t{1310975041}
    ),
    sexp(
      sexp(al_sym("v-fcmeq"), al_sym("d2"), int64_t{4}, int64_t{5}, int64_t{6}),
      int64_t{1315366052}
    ),
    sexp(
      sexp(al_sym("v-fcmgt"), al_sym("s4"), int64_t{1}, int64_t{2}, int64_t{3}),
      int64_t{1856234561}
    ),
    sexp(
      sexp(al_sym("v-fcmgt"), al_sym("d2"), int64_t{4}, int64_t{5}, int64_t{6}),
      int64_t{1860625572}
    ),
    sexp(sexp(al_sym("crc32cb"), int64_t{0}, int64_t{1}, int64_t{3}), int64_t{449007648}),
    sexp(sexp(al_sym("crc32ch"), int64_t{0}, int64_t{1}, int64_t{3}), int64_t{449008672}),
    sexp(sexp(al_sym("crc32cw"), int64_t{0}, int64_t{1}, int64_t{3}), int64_t{449009696}),
    sexp(sexp(al_sym("crc32cx"), int64_t{0}, int64_t{1}, int64_t{3}), int64_t{2596494368LL}),
    sexp(sexp(al_sym("v-rev32"), int64_t{4}, int64_t{5}), int64_t{1847593124}),
    sexp(sexp(al_sym("v-sha1c"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{1577189408}),
    sexp(sexp(al_sym("v-sha1p"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{1577193504}),
    sexp(sexp(al_sym("v-sha1m"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{1577197600}),
    sexp(sexp(al_sym("v-sha1su0"), int64_t{4}, int64_t{5}, int64_t{6}), int64_t{1577463972}),
    sexp(sexp(al_sym("v-sha1h"), int64_t{2}, int64_t{0}), int64_t{1579681794}),
    sexp(sexp(al_sym("v-sha1su1"), int64_t{4}, int64_t{7}), int64_t{1579686116}),
    sexp(
      sexp(al_sym("v-sha256h"), int64_t{0}, int64_t{1}, int64_t{16}),
      int64_t{1578123296}
    ),
    sexp(
      sexp(al_sym("v-sha256h2"), int64_t{1}, int64_t{17}, int64_t{16}),
      int64_t{1578127905}
    ),
    sexp(sexp(al_sym("v-sha256su0"), int64_t{4}, int64_t{5}), int64_t{1579690148}),
    sexp(
      sexp(al_sym("v-sha256su1"), int64_t{4}, int64_t{6}, int64_t{7}),
      int64_t{1577541828}
    ),
    sexp(
      sexp(al_sym("v-orr"), al_sym("b8"), int64_t{7}, int64_t{8}, int64_t{9}),
      int64_t{245964039}
    ),
    sexp(
      sexp(al_sym("v-orr"), al_sym("b16"), int64_t{10}, int64_t{11}, int64_t{12}),
      int64_t{1319902570}
    ),
    sexp(sexp(al_sym("v-mov"), int64_t{30}, int64_t{7}), int64_t{1319574782}),
    sexp(sexp(al_sym("v-mov"), int64_t{0}, int64_t{31}), int64_t{1321148384}),
    sexp(sexp(al_sym("v-fcvtl"), int64_t{1}, int64_t{2}), int64_t{241268801}),
    sexp(sexp(al_sym("v-fcvtl2"), int64_t{30}, int64_t{31}), int64_t{1315011582}),
    sexp(sexp(al_sym("v-sxtl"), int64_t{3}, int64_t{4}), int64_t{253797507}),
    sexp(sexp(al_sym("v-smull-s4"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{241352736}),
    sexp(
      sexp(al_sym("v-smull2-s4"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{1315094560}
    ),
    sexp(sexp(al_sym("v-smull-h8"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{237158432}),
    sexp(
      sexp(al_sym("v-smull2-h8"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{1310900256}
    ),
    sexp(sexp(al_sym("v-saddlp-s4"), int64_t{0}, int64_t{1}), int64_t{1314924576}),
    sexp(sexp(al_sym("v-addp-s4"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{1319287840}),
    sexp(sexp(al_sym("v-sdot-s4"), int64_t{0}, int64_t{1}, int64_t{2}), int64_t{1317180448}),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("b8"), int64_t{0}, int64_t{1}, int64_t{1}),
      int64_t{789513248}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("b16"), int64_t{31}, int64_t{30}, int64_t{7}),
      int64_t{1862862815}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("h4"), int64_t{2}, int64_t{3}, int64_t{15}),
      int64_t{789644386}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("h8"), int64_t{4}, int64_t{5}, int64_t{16}),
      int64_t{1863320740}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("s2"), int64_t{6}, int64_t{7}, int64_t{31}),
      int64_t{790693094}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("s4"), int64_t{8}, int64_t{9}, int64_t{32}),
      int64_t{1864369448}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("d2"), int64_t{10}, int64_t{11}, int64_t{63}),
      int64_t{1866532202}
    ),
    sexp(
      sexp(al_sym("v-ushr"), al_sym("d2"), int64_t{12}, int64_t{13}, int64_t{64}),
      int64_t{1866466732}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("h4"), int64_t{31}, int64_t{31}, int64_t{7}),
      int64_t{790173695}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("h8"), int64_t{31}, int64_t{31}, int64_t{7}),
      int64_t{1863915519}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("s2"), int64_t{31}, int64_t{31}, int64_t{14}),
      int64_t{791812095}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("s4"), int64_t{31}, int64_t{31}, int64_t{14}),
      int64_t{1865553919}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("s4"), int64_t{31}, int64_t{31}, int64_t{15}),
      int64_t{1865488383}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("d2"), int64_t{31}, int64_t{31}, int64_t{28}),
      int64_t{1868830719}
    ),
    sexp(
      sexp(al_sym("v-usra"), al_sym("d2"), int64_t{31}, int64_t{31}, int64_t{31}),
      int64_t{1868634111}
    ),
    sexp(sexp(al_sym("v-addv"), al_sym("b8"), int64_t{0}, int64_t{1}), int64_t{238139424}),
    sexp(sexp(al_sym("v-addv"), al_sym("b16"), int64_t{2}, int64_t{3}), int64_t{1311881314}),
    sexp(sexp(al_sym("v-addv"), al_sym("h4"), int64_t{4}, int64_t{5}), int64_t{242333860}),
    sexp(sexp(al_sym("v-addv"), al_sym("h8"), int64_t{6}, int64_t{7}), int64_t{1316075750}),
    sexp(
      sexp(al_sym("v-addv"), al_sym("s4"), int64_t{31}, int64_t{30}),
      int64_t{1320270815}
    ),
    sexp(
      sexp(al_sym("v-sminv"), al_sym("b16"), int64_t{0}, int64_t{1}),
      int64_t{1311877152}
    ),
    sexp(sexp(al_sym("v-sminv"), al_sym("h8"), int64_t{2}, int64_t{3}), int64_t{1316071522}),
    sexp(sexp(al_sym("v-sminv"), al_sym("s4"), int64_t{4}, int64_t{5}), int64_t{1320265892}),
    sexp(sexp(al_sym("v-sminv"), al_sym("b8"), int64_t{6}, int64_t{7}), int64_t{238135526}),
    sexp(
      sexp(al_sym("v-smaxv"), al_sym("b16"), int64_t{31}, int64_t{30}),
      int64_t{1311812575}
    ),
    sexp(sexp(al_sym("v-smaxv"), al_sym("h4"), int64_t{8}, int64_t{9}), int64_t{242264360}),
    sexp(
      sexp(al_sym("v-smaxv"), al_sym("s4"), int64_t{10}, int64_t{11}),
      int64_t{1320200554}
    ),
    sexp(sexp(al_sym("v-addp-d"), int64_t{31}, int64_t{30}), int64_t{1592900575}),
    sexp(sexp(al_sym("v-faddp-d"), int64_t{1}, int64_t{2}), int64_t{2121324609}),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("b8"), int64_t{0}, int64_t{16}),
      int64_t{234950144}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("b16"), int64_t{1}, int64_t{17}),
      int64_t{1308692001}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("h4"), int64_t{2}, int64_t{3}),
      int64_t{235015266}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("h8"), int64_t{4}, int64_t{5}),
      int64_t{1308757156}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("s2"), int64_t{6}, int64_t{7}),
      int64_t{235146470}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("s4"), int64_t{30}, int64_t{0}),
      int64_t{1308888094}
    ),
    sexp(
      sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16}),
      int64_t{1309150751}
    ),
    sexp(
      sexp(al_sym("v-dup-elt"), al_sym("d2"), int64_t{0}, int64_t{31}, int64_t{0}),
      int64_t{1309149152}
    ),
    sexp(
      sexp(al_sym("v-dup-elt"), al_sym("d2"), int64_t{1}, int64_t{2}, int64_t{1}),
      int64_t{1310196801}
    ),
    sexp(
      sexp(al_sym("v-dup-elt"), al_sym("s4"), int64_t{3}, int64_t{4}, int64_t{3}),
      int64_t{1310459011}
    ),
    sexp(
      sexp(al_sym("v-dup-elt"), al_sym("s2"), int64_t{5}, int64_t{6}, int64_t{0}),
      int64_t{235144389}
    ),
    sexp(sexp(al_sym("v-dup-s"), int64_t{0}, int64_t{1}, int64_t{3}), int64_t{1578894368}),
    sexp(sexp(al_sym("v-dup-s"), int64_t{30}, int64_t{31}, int64_t{0}), int64_t{1577322494}),
    sexp(sexp(al_sym("v-dup-d"), int64_t{2}, int64_t{3}, int64_t{1}), int64_t{1578632290}),
    sexp(sexp(al_sym("v-dup-d"), int64_t{31}, int64_t{30}, int64_t{0}), int64_t{1577584607}),
    sexp(sexp(al_sym("v-umov-b"), int64_t{0}, int64_t{1}, int64_t{15}), int64_t{236928032}),
    sexp(sexp(al_sym("v-umov-b"), int64_t{16}, int64_t{31}, int64_t{0}), int64_t{234962928}),
    sexp(sexp(al_sym("v-umov-b"), int64_t{17}, int64_t{31}, int64_t{8}), int64_t{236011505}),
    sexp(sexp(al_sym("v-umov-h"), int64_t{2}, int64_t{3}, int64_t{7}), int64_t{236862562}),
    sexp(sexp(al_sym("v-umov-s"), int64_t{4}, int64_t{5}, int64_t{3}), int64_t{236731556}),
    sexp(sexp(al_sym("v-umov-d"), int64_t{6}, int64_t{7}, int64_t{1}), int64_t{1310211302}),
    sexp(
      sexp(al_sym("v-umov-d"), int64_t{16}, int64_t{31}, int64_t{0}),
      int64_t{1309163504}
    ),
    sexp(sexp(al_sym("v-smov-b"), int64_t{0}, int64_t{1}, int64_t{15}), int64_t{1310665760}),
    sexp(
      sexp(al_sym("v-smov-b"), int64_t{16}, int64_t{31}, int64_t{0}),
      int64_t{1308700656}
    ),
    sexp(sexp(al_sym("v-smov-h"), int64_t{2}, int64_t{3}, int64_t{7}), int64_t{1310600290}),
    sexp(sexp(al_sym("v-smov-s"), int64_t{4}, int64_t{5}, int64_t{3}), int64_t{1310469284}),
    sexp(sexp(al_sym("v-movi0"), int64_t{31}), int64_t{1862329375}),
    sexp(sexp(al_sym("v-movi0"), int64_t{0}), int64_t{1862329344}),
    sexp(
      sexp(al_sym("ldr-rq"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{0}),
      int64_t{1021470752}
    ),
    sexp(
      sexp(al_sym("ldr-rq"), int64_t{3}, int64_t{4}, int64_t{5}, int64_t{1}),
      int64_t{1021671555}
    ),
    sexp(
      sexp(al_sym("str-rq"), int64_t{6}, int64_t{7}, int64_t{8}, int64_t{0}),
      int64_t{1017669862}
    ),
    sexp(
      sexp(al_sym("str-rq"), int64_t{30}, int64_t{16}, int64_t{17}, int64_t{1}),
      int64_t{1018264094}
    )
  );
}

/// NEON forms the A64 IR checker must reject: reserved or unknown arrangements, registers past 31, shifts outside
/// 1..esize, lane indices past the 128-bit register (including ones whose product with the lane width would wrap a
/// fixnum) and register-offset scales other than 0/1.
[[nodiscard]] AlVal xa_be_a64_neon_bad_forms() {
  return sexp(
    sexp(al_sym("v-mul"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-mla"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-smin"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-smax"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-bsl"), al_sym("s4"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-addv"), al_sym("s2"), int64_t{0}, int64_t{1}),
    sexp(al_sym("v-addv"), al_sym("d2"), int64_t{0}, int64_t{1}),
    sexp(al_sym("v-sminv"), al_sym("d2"), int64_t{0}, int64_t{1}),
    sexp(al_sym("v-orr"), al_sym("s4"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-fadd"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-fmla"), al_sym("h8"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-add"), al_sym("q4"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-add"), al_sym("s4"), int64_t{32}, int64_t{0}, int64_t{0}),
    sexp(al_sym("v-ushr"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{0}),
    sexp(al_sym("v-ushr"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{9}),
    sexp(al_sym("v-usra"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{65}),
    sexp(al_sym("v-dup-elt"), al_sym("d2"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-dup-elt"), al_sym("b16"), int64_t{0}, int64_t{1}, int64_t{16}),
    sexp(al_sym("v-umov-b"), int64_t{0}, int64_t{1}, int64_t{16}),
    sexp(al_sym("v-smov-s"), int64_t{0}, int64_t{1}, int64_t{4}),
    sexp(al_sym("v-dup-d"), int64_t{0}, int64_t{1}, int64_t{2}),
    sexp(al_sym("v-movi0"), int64_t{32}),
    sexp(al_sym("ldr-rq"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{2}),
    sexp(al_sym("v-dup-gpr"), al_sym("x2"), int64_t{0}, int64_t{1}),
    sexp(al_sym("v-mov"), int64_t{0}, int64_t{32}),
    sexp(al_sym("v-umov-d"), int64_t{0}, int64_t{1}, int64_t{18014398509481984LL}),
    sexp(al_sym("v-umov-b"), int64_t{0}, int64_t{1}, int64_t{144115188075855872LL}),
    sexp(
      al_sym("v-dup-elt"),
      al_sym("d2"),
      int64_t{0},
      int64_t{1},
      int64_t{1152921504606846975LL}
    )
  );
}

/// Collect the table entries whose encoding differs from LLVM or which the checker rejects.
[[nodiscard]] AlVal xa_be_a64_neon_enc_loop(auto tbl, auto acc) {
  if (al_is_null(tbl)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(al_head(tbl));
    const auto want = al_nth(int64_t{1}, al_head(tbl));
    const auto got = xa_be_a64_inst_word(ins, int64_t{0}, AlMap{});
    const auto errs = xa_be_a64_chk_one_inst(ins, int64_t{0}, nullptr);
    return xa_be_a64_neon_enc_loop(
      al_tail(tbl),
      al_if((al_equal(got, want) && al_is_null(errs)), [&]() { return acc; }, [&]() { return al_cons(al_list(ins, want, got, errs), acc); })
    );
  }
}

/// Collect the forms of `forms` that the checker wrongly accepts.
[[nodiscard]] AlVal xa_be_a64_neon_bad_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_neon_bad_loop(
      al_tail(forms),
      al_if(al_is_null(xa_be_a64_chk_one_inst(al_head(forms), int64_t{0}, nullptr)), [&]() { return al_cons(al_head(forms), acc); }, [&]() { return acc; })
    );
  }
}

/// Whether instruction `ins` matches `pat` element-wise, the symbol `_` matching any element.
[[nodiscard]] AlVal xa_be_a64_ins_match_p(auto ins, auto pat) {
  if (al_is_null(pat)) {
    return al_is_null(ins);
  } else if (!al_is_pair(ins)) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("_")) || al_equal(al_head(pat), al_head(ins))) {
    return xa_be_a64_ins_match_p(al_tail(ins), al_tail(pat));
  } else {
    return nullptr;
  }
}

/// Whether some instruction of `ir` matches `pat` (see xa-be-a64-ins-match-p).
[[nodiscard]] AlVal xa_be_a64_ir_match_p(auto ir, auto pat) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_ins_match_p(al_head(ir), pat))) {
    return true;
  } else {
    return xa_be_a64_ir_match_p(al_tail(ir), pat);
  }
}

/// Concatenate a module's per-function IR lists.
[[nodiscard]] AlVal xa_be_a64_neon_cat_irs(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    return xa_be_a64_neon_cat_irs(al_tail(irs), xa_append_fast(acc, al_head(irs)));
  }
}

/// Collect the patterns no instruction of `ir` matches.
[[nodiscard]] AlVal xa_be_a64_neon_missing_loop(auto ir, auto pats, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_neon_missing_loop(
      ir,
      al_tail(pats),
      al_if(al_truthy(xa_be_a64_ir_match_p(ir, al_head(pats))), [&]() { return acc; }, [&]() { return al_cons(al_head(pats), acc); })
    );
  }
}

/// AIR module whose f64x2/f32x4/i32x4/u8x16 `v.*` ops must take their NEON forms (i64x2 multiply and multiply-add keep
/// the lane emulation); its execution counterpart is the NEON step of tests/run_air_m5a_selftest.aln.
[[nodiscard]] AlVal xa_be_a64_neon_selftest_src() {
  return "(air-module a64_neon (attrs privileged)\n     (func n_f64 ((p ptr)) -> (f64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f64 2)) (v.load (type (vec f64 2)) p (i 0)))\n         (= (b (vec f64 2)) (v.load (type (vec f64 2)) p (i 16)))\n         (= (c (vec f64 2)) (v.fma a b a))\n         (= (d (vec f64 2)) (v.mul c b))\n         (= (e (vec f64 2)) (v.add d a))\n         (= (z (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 0.0)))\n         (= (q (vec f64 2)) (v.cmpeq e z))\n         (v.store (type (vec f64 2)) p (i 32) q)\n         (= (k (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n         (v.store (type (vec f64 2)) p (i 48) k)\n         (= (h f64) (v.extract (type f64) e (i 1)))\n         (= (s f64) (v.reduce (sym add) (type (vec f64 2)) e))\n         (= (dv (vec f64 2)) (v.div e b))\n         (= (sq (vec f64 2)) (v.sqrt dv))\n         (v.store (type (vec f64 2)) p (i 64) sq)\n         (= (r f64) (l.fadd s h))\n         (ret r)))\n     (func n_f32 ((p ptr)) -> (f32)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n         (= (b (vec f32 4)) (v.fma a a a))\n         (= (w (vec f64 2)) (v.widen (type (vec f64 2)) b))\n         (v.store (type (vec f64 2)) p (i 16) w)\n         (= (s f32) (v.reduce (sym add) (type (vec f32 4)) b))\n         (ret s)))\n     (func n_i32 ((p ptr) (k i64)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (k i64))\n         (= (a (vec i32 4)) (v.load (type (vec i32 4)) p k))\n         (= (b (vec i32 4)) (v.mul a a))\n         (= (c (vec i32 4)) (v.fma a b a))\n         (= (d (vec i32 4)) (v.add c b))\n         (= (w (vec i64 2)) (v.widen (type (vec i64 2)) d))\n         (v.store (type (vec i64 2)) p k w)\n         (= (e i32) (v.extract (type i32) d (i 2)))\n         (= (s i32) (v.reduce (sym add) (type (vec i32 4)) d))\n         (= (s64 i64) (l.sext (type i64) s))\n         (= (e64 i64) (l.sext (type i64) e))\n         (= (r i64) (l.add s64 e64))\n         (ret r)))\n     (func n_u8 ((p ptr) (tg i64)) -> (i64)\n       (attrs (effects read) noguard)\n       (block b0 ((p ptr) (tg i64))\n         (= (tv (vec i8 16)) (v.broadcast (type (vec i8 16)) tg))\n         (= (a (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n         (= (e (vec i8 16)) (v.cmpeq a tv))\n         (= (g (vec i8 16)) (v.cmpgt tv a))\n         (= (o (vec i8 16)) (v.or e g))\n         (= (m i64) (v.movemask (type (vec i8 16)) o))\n         (= (lo i8) (v.reduce (sym min) (type (vec i8 16)) e))\n         (= (hi i8) (v.reduce (sym max) (type (vec i8 16)) e))\n         (= (lo64 i64) (l.sext (type i64) lo))\n         (= (hi64 i64) (l.sext (type i64) hi))\n         (= (r1 i64) (l.add m lo64))\n         (= (r i64) (l.add r1 hi64))\n         (ret r)))\n     (func n_i64 ((p ptr)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec i64 2)) (v.load (type (vec i64 2)) p (i 0)))\n         (= (b (vec i64 2)) (v.mul a a))\n         (v.store (type (vec i64 2)) p (i 16) b)\n         (= (c (vec i64 2)) (v.fma a b a))\n         (v.store (type (vec i64 2)) p (i 32) c)\n         (= (x i64) (v.extract (type i64) b (i 1)))\n         (= (s i64) (v.reduce (sym add) (type (vec i64 2)) a))\n         (= (r i64) (l.add s x))\n         (ret r))))";
}

/// NEON instruction shapes the lowering of xa-be-a64-neon-selftest-src must produce (`_` = any operand).
[[nodiscard]] AlVal xa_be_a64_neon_lower_pats() {
  return sexp(
    sexp(al_sym("v-fmla"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fmul"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fadd"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fcmeq"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-movi0"), al_sym("_")),
    sexp(al_sym("v-dup-d"), al_sym("_"), al_sym("_"), int64_t{1}),
    sexp(al_sym("v-dup-elt"), al_sym("d2"), al_sym("_"), int64_t{31}, int64_t{0}),
    sexp(al_sym("v-faddp-d"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fmla"), al_sym("s4"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fcvtl"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fcvtl2"), int64_t{30}, al_sym("_")),
    sexp(al_sym("fcvt-sd"), al_sym("_"), int64_t{31}),
    sexp(al_sym("v-mul"), al_sym("s4"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-mla"), al_sym("s4"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-add"), al_sym("s4"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-sxtl"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-smov-s"), al_sym("_"), al_sym("_"), int64_t{2}),
    sexp(al_sym("v-addv"), al_sym("s4"), int64_t{31}, al_sym("_")),
    sexp(al_sym("v-smov-s"), al_sym("_"), int64_t{31}, int64_t{0}),
    sexp(al_sym("v-dup-gpr"), al_sym("b16"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-cmeq"), al_sym("b16"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-cmgt"), al_sym("b16"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-orr"), al_sym("b16"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-ushr"), al_sym("b16"), int64_t{31}, al_sym("_"), int64_t{7}),
    sexp(al_sym("v-usra"), al_sym("h8"), int64_t{31}, int64_t{31}, int64_t{7}),
    sexp(al_sym("v-usra"), al_sym("s4"), int64_t{31}, int64_t{31}, int64_t{14}),
    sexp(al_sym("v-usra"), al_sym("d2"), int64_t{31}, int64_t{31}, int64_t{28}),
    sexp(al_sym("v-umov-b"), al_sym("_"), int64_t{31}, int64_t{0}),
    sexp(al_sym("v-umov-b"), int64_t{17}, int64_t{31}, int64_t{8}),
    sexp(al_sym("add-r-lsl"), al_sym("_"), al_sym("_"), int64_t{17}, int64_t{8}),
    sexp(al_sym("v-sminv"), al_sym("b16"), int64_t{31}, al_sym("_")),
    sexp(al_sym("v-smaxv"), al_sym("b16"), int64_t{31}, al_sym("_")),
    sexp(al_sym("v-smov-b"), al_sym("_"), int64_t{31}, int64_t{0}),
    sexp(al_sym("v-addp-d"), int64_t{31}, al_sym("_")),
    sexp(al_sym("v-umov-d"), al_sym("_"), int64_t{31}, int64_t{0}),
    sexp(al_sym("v-umov-d"), al_sym("_"), al_sym("_"), int64_t{1}),
    sexp(al_sym("v-fdiv"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_")),
    sexp(al_sym("v-fsqrt"), al_sym("d2"), al_sym("_"), al_sym("_"))
  );
}

/// Compile the NEON self-test module (full or fast RA) and return the problems: a compile error, the lowering shapes
/// it lacks, or an i64x2 multiply / multiply-add that left the lane emulation.
[[nodiscard]] AlVal xa_be_a64_neon_lower_check(auto fast_p) {
  const auto pr = xa_air_parse_str(xa_be_a64_neon_selftest_src());
  const auto cr = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_a64_compile_mod_opts(al_tail(pr), AlMap{}, xa_cmod_new(), fast_p, true); }, [&]() { return xa_air_err(al_cat("parse: ", al_str(al_tail(pr)))); });
  const auto ir = al_if(al_truthy(xa_air_err_p(cr)), [&]() { return nullptr; }, [&]() { return xa_be_a64_neon_cat_irs(al_nth(int64_t{0}, al_tail(cr)), nullptr); });
  if (al_truthy(xa_air_err_p(cr))) {
    return al_list(al_sym("compile"), al_tail(cr));
  } else if (al_truthy(xa_be_a64_ir_match_p(
      ir,
      al_list(al_sym("v-mul"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_"))
    )) ||
    al_truthy(xa_be_a64_ir_match_p(
      ir,
      al_list(al_sym("v-mla"), al_sym("d2"), al_sym("_"), al_sym("_"), al_sym("_"))
    ))) {
    return al_list(al_sym("i64-mul-not-emulated"));
  } else {
    return xa_be_a64_neon_missing_loop(
      ir,
      al_if(al_truthy(fast_p), [&]() { return xa_be_a64_neon_lower_pats(); }, [&]() { return al_cons(al_list(al_sym("ldr-rq"), al_sym("_"), al_sym("_"), al_sym("_"), int64_t{0}), al_cons(al_list(al_sym("str-rq"), al_sym("_"), al_sym("_"), al_sym("_"), int64_t{0}), xa_be_a64_neon_lower_pats())); }),
      nullptr
    );
  }
}

/// AArch64 NEON self-test: LLVM-checked encodings, checker rejections, and the NEON shapes of the v.* lowering under
/// both register allocators (i64x2 multiply stays emulated). Returns t or raises with the failures.
[[nodiscard]] AlVal xa_be_a64_neon_selftest() {
  const auto enc_bad = xa_be_a64_neon_enc_loop(xa_be_a64_neon_enc_table(), nullptr);
  const auto chk_bad = xa_be_a64_neon_bad_loop(xa_be_a64_neon_bad_forms(), nullptr);
  const auto full_bad = xa_be_a64_neon_lower_check(nullptr);
  const auto fast_bad = xa_be_a64_neon_lower_check(true);
  if (al_is_null(enc_bad) && al_is_null(chk_bad) && al_is_null(full_bad) && al_is_null(fast_bad)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("a64 NEON selftest failed: ", al_format_sexp(al_list(
  al_sym("enc"),
  enc_bad,
  al_sym("chk"),
  chk_bad,
  al_sym("full"),
  full_bad,
  al_sym("fast"),
  fast_bad
)))));
  }
}

/// Selftest helper: generate dense AIR switch arm text `(k (blk))` for keys lo..hi-1.
[[nodiscard]] AlVal xa_be_a64_jtbl_arms_text(auto k, auto hi, auto blk, auto acc) {
  if (k >= hi) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xa_be_a64_jtbl_arms_text(
      al_fx_add(k, int64_t{1}),
      hi,
      blk,
      al_cons(al_cat("(", al_cat(al_str(k), al_cat(" (", al_cat(blk, "))")))), acc)
    );
  }
}

/// Selftest helper: true when an AArch64 IR list contains `(cmp-i _ imm)`.
[[nodiscard]] AlVal xa_be_a64_ir_has_cmp_i_p(auto ir, auto imm) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_eq(al_head(al_head(ir)), al_sym("cmp-i")) &&
    al_equal(al_nth(int64_t{2}, al_head(ir)), imm)) {
    return true;
  } else {
    return xa_be_a64_ir_has_cmp_i_p(al_tail(ir), imm);
  }
}

/// Self-test for AArch64 cold-safepoint l.alloc, direct jump-tables (incl. i8 mask safety),
/// shifted-reg/madd/cmp-select isel fusions, new D/Q pair + shifted-ALU encodings, and peephole wins.
[[nodiscard]] AlVal xa_be_a64_p4_codegen_selftest() {
  [[maybe_unused]] const auto _exact_armv8_word_encodings_vals = xa_be_a64_p4_codegen_selftest_exact_armv8_word_encodings();
  const auto enc_ok = al_head(_exact_armv8_word_encodings_vals);
  const auto csp_ok = al_nth(int64_t{1}, _exact_armv8_word_encodings_vals);
  const auto jt_ok = al_nth(int64_t{2}, _exact_armv8_word_encodings_vals);
  const auto fus_ok = al_nth(int64_t{3}, _exact_armv8_word_encodings_vals);
  [[maybe_unused]] const auto _peephole_unit_checks_jump_vals = xa_be_a64_p4_codegen_selftest_peephole_unit_checks_jump();
  const auto p_out = al_head(_peephole_unit_checks_jump_vals);
  const auto peep_ok = al_nth(int64_t{1}, _peephole_unit_checks_jump_vals);
  const auto peep_snd_ok = al_nth(int64_t{2}, _peephole_unit_checks_jump_vals);
  const auto bad_ldp = al_nth(int64_t{3}, _peephole_unit_checks_jump_vals);
  if (al_truthy(enc_ok) &&
    al_truthy(csp_ok) &&
    al_truthy(jt_ok) &&
    al_truthy(fus_ok) &&
    al_truthy(peep_ok) &&
    al_truthy(peep_snd_ok) &&
    al_is_null(al_head(bad_ldp))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("a64 p4 codegen selftest failed: ", al_format_sexp(al_list(
  al_sym("enc"),
  enc_ok,
  al_sym("csp"),
  csp_ok,
  al_sym("jt"),
  jt_ok,
  al_sym("fus"),
  fus_ok,
  al_sym("peep"),
  peep_ok,
  al_sym("peep-snd"),
  peep_snd_ok,
  al_sym("bad-ldp"),
  al_head(bad_ldp),
  al_sym("p-out"),
  p_out
)))));
  }
}

/// Check segment of `xa-be-a64-p4-codegen-selftest`: Exact ARMv8 word encodings verified against objdump
/// Evaluates bindings `enc-ok` through `fus-ok` in order and returns the list (enc-ok csp-ok jt-ok fus-ok) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_p4_codegen_selftest_exact_armv8_word_encodings() {
  const auto enc_ok = ((xa_be_a64_inst_word(
      al_list(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{29}, int64_t{-2}),
      int64_t{0},
      nullptr
    ) == int64_t{1832855464}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("ldp-d-off"), int64_t{8}, int64_t{9}, int64_t{29}, int64_t{-2}),
      int64_t{0},
      nullptr
    ) == int64_t{1837049768}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("stp-q-off"), int64_t{0}, int64_t{1}, int64_t{0}, int64_t{2}),
      int64_t{0},
      nullptr
    ) == int64_t{2902524928LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("ldp-q-off"), int64_t{0}, int64_t{1}, int64_t{1}, int64_t{-2}),
      int64_t{0},
      nullptr
    ) == int64_t{2910782496LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("add-r-lsr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2336363552LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("add-r-asr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2340557856LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("sub-r-lsr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{3410105376LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("sub-r-asr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{3414299680LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("and-r-lsl"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2315392032LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("and-r-lsr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2319586336LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("and-r-asr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2323780640LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("orr-r-lsl"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2852262944LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("orr-r-lsr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2856457248LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("orr-r-asr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{2860651552LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("eor-r-lsl"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{3389133856LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("eor-r-lsr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{3393328160LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("eor-r-asr"), int64_t{0}, int64_t{1}, int64_t{2}, int64_t{5}),
      int64_t{0},
      nullptr
    ) == int64_t{3397522464LL}));
  const auto csp_src = "(air-module a64_csp_test\n              (func cons5 ((a val) (b val) (c val) (d val) (e val) (f f64)) -> (val f64)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p1 (i 8) a)\n                  (l.store (type val) p1 (i 16) b)\n                  (= (v1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p2 (i 8) c)\n                  (l.store (type val) p2 (i 16) d)\n                  (= (v2 val) (l.tag p2 (i 1)))\n                  (= (p3 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p3 (i 8) v1)\n                  (l.store (type val) p3 (i 16) e)\n                  (= (v3 val) (l.tag p3 (i 1)))\n                  (= (p4 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p4 (i 8) v2)\n                  (l.store (type val) p4 (i 16) v3)\n                  (= (v4 val) (l.tag p4 (i 1)))\n                  (ret v4 f))))";
  const auto csp_pr = xa_air_parse_str(csp_src);
  const auto csp_mod = [&]() -> AlVal {
    if (al_truthy(al_head(csp_pr))) {
      return al_tail(csp_pr);
    } else {
      throw std::runtime_error(al_str(al_cat("a64 csp parse: ", al_tail(csp_pr))));
    }
  }();
  const auto csp_tgt = xa_air_ra_target_a64();
  const auto csp_mir = xa_be_a64_build_mir(al_head(xa_air_mod_funcs(csp_mod)), csp_tgt);
  const auto csp_ra = xa_air_ra_allocate_opts(al_nth(int64_t{0}, csp_mir), csp_tgt, true);
  const auto csp_cr = xa_be_a64_compile_mod_opts(csp_mod, AlMap{}, xa_cmod_new(), nullptr, true);
  const auto csp_ir = al_if(al_truthy(xa_air_err_p(csp_cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{0}, al_tail(csp_cr))); });
  const auto csp_ok = al_and(
    (!al_truthy(xa_air_err_p(csp_cr))),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(xa_air_ra_res_save_plan(csp_ra)),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_op_p(csp_ir, al_sym("bl")),
            [&]() -> AlVal {
              return xa_be_a64_ir_has_op_p(csp_ir, al_sym("stp-off"));
            }
          );
        }
      );
    }
  );
  const auto jtbl_src = al_string_join(al_list(
    "(air-module a64_jtbl_mask",
    "(func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
    "(= (x i8) (l.and a (i 128))) (switch x",
    xa_be_a64_jtbl_arms_text(int64_t{0}, int64_t{64}, "b0", nullptr),
    "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
    "(block bd () (ret (i 42))))",
    "(func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
    "(= (x i64) (l.and a (i 7))) (switch x",
    xa_be_a64_jtbl_arms_text(int64_t{0}, int64_t{8}, "b0", nullptr),
    "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
  ), " ");
  const auto jt_pr = xa_air_parse_str(jtbl_src);
  const auto jt_cr = al_if(al_truthy(al_head(jt_pr)), [&]() { return xa_be_a64_compile_mod_opts(al_tail(jt_pr), AlMap{}, xa_cmod_new(), nullptr, true); }, [&]() { return xa_air_err("jt parse"); });
  const auto jt_irs = al_if(al_truthy(xa_air_err_p(jt_cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(jt_cr)); });
  const auto jt_ok = al_and(
    al_is_pair(jt_irs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(jt_irs)),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_op_p(al_nth(int64_t{0}, jt_irs), al_sym("ldr-rx")),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_cmp_i_p(al_nth(int64_t{0}, jt_irs), int64_t{129}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_op_p(al_nth(int64_t{1}, jt_irs), al_sym("ldr-rx")),
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_a64_ir_has_cmp_i_p(al_nth(int64_t{1}, jt_irs), int64_t{8}))));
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
  const auto fus_src = "(air-module a64_fus_test\n              (func fus_all ((a i64) (b i64) (c i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((a i64) (b i64) (c i64))\n                  (= (lt b1) (l.ult a (i 4)))\n                  (= (cl i64) (l.select lt a (i 4)))\n                  (= (sh i64) (l.shl b (i 5)))\n                  (= (xr i64) (l.xor cl sh))\n                  (= (sh2 i64) (l.shr xr (i 16)))\n                  (= (bf i64) (l.and sh2 (i 127)))\n                  (= (p1 i64) (l.mul a b))\n                  (= (m1 i64) (l.add p1 bf))\n                  (= (p2 i64) (l.mul b c))\n                  (= (m2 i64) (l.sub m1 p2))\n                  (= (ng i64) (l.sub (i 0) m2))\n                  (ret ng))))";
  const auto fus_pr = xa_air_parse_str(fus_src);
  const auto fus_cr = al_if(al_truthy(al_head(fus_pr)), [&]() { return xa_be_a64_compile_mod_opts(al_tail(fus_pr), AlMap{}, xa_cmod_new(), nullptr, true); }, [&]() { return xa_air_err("fus parse"); });
  const auto fus_ir = al_if(al_truthy(xa_air_err_p(fus_cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{0}, al_tail(fus_cr))); });
  const auto fus_ok = al_and(
    (!al_truthy(xa_air_err_p(fus_cr))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_a64_ir_has_op_p(fus_ir, al_sym("cset"))))),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_op_p(fus_ir, al_sym("csel")),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_op_p(fus_ir, al_sym("eor-r-lsl")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_op_p(fus_ir, al_sym("ubfm")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_op_p(fus_ir, al_sym("madd")),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_op_p(fus_ir, al_sym("msub")),
                            [&]() -> AlVal {
                              return xa_be_a64_ir_has_op_p(fus_ir, al_sym("neg-r"));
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
  return al_list(enc_ok, csp_ok, jt_ok, fus_ok);
}

/// Check segment of `xa-be-a64-p4-codegen-selftest`: Peephole unit checks (jump-thread, mov-op/mem fwd, retarget, ubfx, ext-m, tst->tbz, mov...
/// Evaluates bindings `p-out` through `bad-ldp` in order and returns the list (p-out peep-ok peep-snd-ok bad-ldp) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_p4_codegen_selftest_peephole_unit_checks_jump() {
  const auto p_out = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "p4_fn"),
      al_list(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
      al_list(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{2}),
      al_list(al_sym("add-i"), int64_t{2}, int64_t{0}, int64_t{14}),
      al_list(al_sym("add-i"), int64_t{2}, int64_t{0}, int64_t{14}),
      al_list(al_sym("movz"), int64_t{16}, int64_t{6152}, int64_t{0}),
      al_list(al_sym("movz"), int64_t{16}, int64_t{6152}, int64_t{0}),
      al_list(al_sym("ubfm"), int64_t{3}, int64_t{0}, int64_t{16}, int64_t{63}),
      al_list(al_sym("and-bm"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{6}),
      al_list(al_sym("v-smov-b"), int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(al_sym("add-i"), int64_t{5}, int64_t{0}, int64_t{1}),
      al_list(al_sym("mov-rr"), int64_t{6}, int64_t{5}),
      al_list(al_sym("mov-rr"), int64_t{5}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{16}, int64_t{2}, int64_t{24}),
      al_list(al_sym("str-x"), int64_t{4}, int64_t{2}, int64_t{40}),
      al_list(al_sym("str-x"), int64_t{6}, int64_t{2}, int64_t{56}),
      al_list(al_sym("str-x"), int64_t{5}, int64_t{2}, int64_t{72}),
      al_list(al_sym("tst-bm"), int64_t{0}, int64_t{61}, int64_t{0}),
      al_list(al_sym("bcond"), "eq", int64_t{101}),
      al_list(al_sym("lbl"), int64_t{100}),
      al_list(al_sym("b"), int64_t{102}),
      al_list(al_sym("lbl"), int64_t{101}),
      al_list(al_sym("stur-q"), int64_t{30}, int64_t{29}, int64_t{-32}),
      al_list(al_sym("ldur-q"), int64_t{30}, int64_t{29}, int64_t{-32}),
      al_list(al_sym("ldur-q"), int64_t{1}, int64_t{0}, int64_t{0}),
      al_list(al_sym("ldur-q"), int64_t{2}, int64_t{0}, int64_t{16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{2}, int64_t{8}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{2}, int64_t{16}),
      al_list(al_sym("add-r"), int64_t{7}, int64_t{0}, int64_t{1}),
      al_list(al_sym("ldur-x"), int64_t{7}, int64_t{7}, int64_t{0}),
      al_list(al_sym("add-r-lsl"), int64_t{8}, int64_t{0}, int64_t{1}, int64_t{3}),
      al_list(al_sym("ldur-x"), int64_t{8}, int64_t{8}, int64_t{0}),
      al_list(al_sym("mov-rr"), int64_t{2}, int64_t{1}),
      al_list(al_sym("cmp-i"), int64_t{2}, int64_t{7}),
      al_list(al_sym("bcond"), "eq", int64_t{102}),
      al_list(al_sym("and-bm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{2}),
      al_list(al_sym("mov-rr"), int64_t{16}, int64_t{2}),
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-48}),
      al_list(al_sym("lbl"), int64_t{102}),
      al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto ld65k = al_reverse(xa_be_a64_emit_load_off_onto(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{65496},
    int64_t{17},
    nullptr
  ));
  const auto peep_ok = al_and(
    xa_be_a64_ir_has_exact_op_p(
      p_out,
      al_list(al_sym("and-bm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{2})
    ),
    [&]() -> AlVal {
      return al_and(
        (xa_be_a64_ir_count_op_loop(p_out, al_sym("add-i"), int64_t{0}) == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            (xa_be_a64_ir_count_op_loop(p_out, al_sym("movz"), int64_t{0}) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  p_out,
                  al_list(al_sym("ubfm"), int64_t{3}, int64_t{0}, int64_t{16}, int64_t{22})
                ),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_be_a64_ir_has_op_p(p_out, al_sym("sbfm"))))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_exact_op_p(
                          p_out,
                          al_list(al_sym("add-i"), int64_t{6}, int64_t{0}, int64_t{1})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_exact_op_p(
                              p_out,
                              al_list(al_sym("tbnz"), int64_t{0}, int64_t{3}, int64_t{102})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_a64_ir_has_op_p(p_out, al_sym("tst-bm"))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
                                      p_out,
                                      al_list(al_sym("ldur-q"), int64_t{30}, int64_t{29}, int64_t{-32})
                                    )))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_a64_ir_has_exact_op_p(
                                          p_out,
                                          al_list(al_sym("ldp-q-off"), int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0})
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_ir_has_exact_op_p(
                                              p_out,
                                              al_list(al_sym("ldur-x"), int64_t{0}, int64_t{0}, int64_t{0})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_a64_ir_has_exact_op_p(
                                                  p_out,
                                                  al_list(al_sym("ldur-x"), int64_t{1}, int64_t{0}, int64_t{8})
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_a64_ir_has_exact_op_p(
                                                      p_out,
                                                      al_list(al_sym("stp-off"), int64_t{1}, int64_t{3}, int64_t{2}, int64_t{1})
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_a64_ir_has_exact_op_p(
                                                          p_out,
                                                          al_list(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-48})
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_be_a64_ir_has_exact_op_p(
                                                              p_out,
                                                              al_list(al_sym("ldr-rx"), int64_t{7}, int64_t{0}, int64_t{1}, int64_t{0})
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_a64_ir_has_exact_op_p(
                                                                  p_out,
                                                                  al_list(al_sym("ldr-rx"), int64_t{8}, int64_t{0}, int64_t{1}, int64_t{1})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_a64_ir_has_exact_op_p(p_out, al_list(al_sym("cmp-i"), int64_t{1}, int64_t{7})),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                          p_out,
                                                                          al_list(al_sym("and-bm"), int64_t{2}, int64_t{1}, int64_t{0}, int64_t{2})
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (xa_list_len(ld65k) == int64_t{2}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                  ld65k,
                                                                                  al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{15})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return xa_be_a64_ir_has_exact_op_p(
                                                                                    ld65k,
                                                                                    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{4056})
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
  const auto p_b_x16 = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "f_bx16"),
      al_list(al_sym("mov-rr"), int64_t{16}, int64_t{1}),
      al_list(al_sym("stur-x"), int64_t{2}, int64_t{16}, int64_t{0}),
      al_list(al_sym("b"), int64_t{10}),
      al_list(al_sym("lbl"), int64_t{20}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), int64_t{10}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
      al_list(al_sym("ret"))
    )
  );
  const auto p_b_rx17 = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "f_brx17"),
      al_list(al_sym("add-r-lsl"), int64_t{17}, int64_t{20}, int64_t{3}, int64_t{3}),
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{17}, int64_t{0}),
      al_list(al_sym("b"), int64_t{12}),
      al_list(al_sym("lbl"), int64_t{22}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), int64_t{12}),
      al_list(al_sym("add-i"), int64_t{0}, int64_t{17}, int64_t{16}),
      al_list(al_sym("ret"))
    )
  );
  const auto p_ovl_q = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "f_ovlq"),
      al_list(al_sym("stur-q"), int64_t{0}, int64_t{29}, int64_t{-64}),
      al_list(al_sym("stur-q"), int64_t{1}, int64_t{29}, int64_t{-72}),
      al_list(al_sym("ldur-q"), int64_t{0}, int64_t{29}, int64_t{-64}),
      al_list(al_sym("ret"))
    )
  );
  const auto p_ovl_x = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "f_ovlx"),
      al_list(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-20}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("ret"))
    )
  );
  const auto peep_snd_ok = al_and(
    xa_be_a64_ir_has_exact_op_p(p_b_x16, al_list(al_sym("mov-rr"), int64_t{16}, int64_t{1})),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(
          p_b_rx17,
          al_list(al_sym("add-r-lsl"), int64_t{17}, int64_t{20}, int64_t{3}, int64_t{3})
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              p_ovl_q,
              al_list(al_sym("ldur-q"), int64_t{0}, int64_t{29}, int64_t{-64})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  p_ovl_x,
                  al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ins_fp_below_p(
                      al_list(al_sym("add-r"), int64_t{1}, int64_t{2}, int64_t{29}),
                      int64_t{-8}
                    ),
                    [&]() -> AlVal {
                      return xa_be_a64_ins_fp_below_p(
                        al_list(al_sym("ldr-rx"), int64_t{1}, int64_t{2}, int64_t{29}, int64_t{0}),
                        int64_t{-8}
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
  const auto bad_ldp = xa_be_a64_check_ir_opts(
    al_list(
      al_list(al_sym("lbl"), "f"),
      al_list(al_sym("ldp-off"), int64_t{1}, int64_t{1}, int64_t{29}, int64_t{-2}),
      al_list(al_sym("ret"))
    ),
    nullptr,
    int64_t{0},
    true
  );
  return al_list(p_out, peep_ok, peep_snd_ok, bad_ldp);
}

/// Self-test for Round 2 AArch64 encodings, fast bitmask encoder, peephole/liveness DCE/retarget/fusions,
/// 1-apart LDP/STP + xzr STP pairing, isel (`csinc`/`csinv`/`cmp-i12`/`adds-i12`), shared epilogue, and MV clamp fix.
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest() {
  [[maybe_unused]] const auto _exact_armv8_word_encodings_vals = xa_be_a64_r2_codegen_selftest_exact_armv8_word_encodings();
  const auto enc_ok = al_head(_exact_armv8_word_encodings_vals);
  const auto adr_ok = al_nth(int64_t{1}, _exact_armv8_word_encodings_vals);
  const auto bm_ok = al_nth(int64_t{2}, _exact_armv8_word_encodings_vals);
  const auto r2_p = al_nth(int64_t{3}, _exact_armv8_word_encodings_vals);
  const auto peep2_ok = al_nth(int64_t{4}, _exact_armv8_word_encodings_vals);
  [[maybe_unused]] const auto _full_air_l_compilation_vals = xa_be_a64_r2_codegen_selftest_full_air_l_compilation();
  const auto ir_isel = al_head(_full_air_l_compilation_vals);
  const auto ir_epi = al_nth(int64_t{1}, _full_air_l_compilation_vals);
  const auto isel_ok = al_nth(int64_t{2}, _full_air_l_compilation_vals);
  const auto bad_aadd = al_nth(int64_t{3}, _full_air_l_compilation_vals);
  const auto bad_astr = al_nth(int64_t{4}, _full_air_l_compilation_vals);
  const auto bad_cmps = al_nth(int64_t{5}, _full_air_l_compilation_vals);
  const auto rev_hp = al_nth(int64_t{6}, _full_air_l_compilation_vals);
  const auto rev_fl = al_nth(int64_t{7}, _full_air_l_compilation_vals);
  const auto rev_al = al_nth(int64_t{8}, _full_air_l_compilation_vals);
  const auto rev_tr = al_nth(int64_t{9}, _full_air_l_compilation_vals);
  const auto rev_gc_bl = al_nth(int64_t{10}, _full_air_l_compilation_vals);
  const auto rev_gc_tr = al_nth(int64_t{11}, _full_air_l_compilation_vals);
  const auto rev_fp_mv = al_nth(int64_t{12}, _full_air_l_compilation_vals);
  [[maybe_unused]] const auto _g_x29_derived_registers_vals = xa_be_a64_r2_codegen_selftest_x29_derived();
  const auto rev_fp_sub = al_head(_g_x29_derived_registers_vals);
  const auto rev_xzr = al_nth(int64_t{1}, _g_x29_derived_registers_vals);
  const auto rev_fp_alias = al_nth(int64_t{2}, _g_x29_derived_registers_vals);
  const auto rev_fp_off = al_nth(int64_t{3}, _g_x29_derived_registers_vals);
  const auto rev_fp_loop = al_nth(int64_t{4}, _g_x29_derived_registers_vals);
  const auto rev_ok = xa_be_a64_r2_codegen_selftest_rev_ok(
    rev_hp,
    rev_fl,
    rev_al,
    rev_tr,
    rev_gc_bl,
    rev_gc_tr,
    rev_fp_mv,
    rev_fp_sub,
    rev_xzr,
    rev_fp_alias,
    rev_fp_off,
    rev_fp_loop
  );
  if (al_truthy(enc_ok) &&
    al_truthy(adr_ok) &&
    al_truthy(bm_ok) &&
    al_truthy(peep2_ok) &&
    al_truthy(isel_ok) &&
    al_truthy(rev_ok) &&
    al_is_null(al_head(bad_aadd)) &&
    al_is_null(al_head(bad_astr)) &&
    al_is_null(al_head(bad_cmps))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("a64 r2 codegen selftest failed: ", al_format_sexp(al_list(
  al_sym("enc"),
  enc_ok,
  al_sym("adr"),
  adr_ok,
  al_sym("bm"),
  bm_ok,
  al_sym("peep2"),
  peep2_ok,
  al_sym("isel"),
  isel_ok,
  al_sym("rev"),
  rev_ok,
  al_sym("baadd"),
  al_head(bad_aadd),
  al_sym("bastr"),
  al_head(bad_astr),
  al_sym("bcmps"),
  al_head(bad_cmps),
  al_sym("r2-p"),
  r2_p,
  al_sym("rev-hp"),
  rev_hp,
  al_sym("rev-fl"),
  rev_fl,
  al_sym("rev-al"),
  rev_al,
  al_sym("rev-tr"),
  rev_tr,
  al_sym("ir-isel"),
  ir_isel,
  al_sym("ir-epi"),
  ir_epi
)))));
  }
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: Exact ARMv8 word encodings verified against GNU objdump -D -b binary -m aarch64
/// Evaluates bindings `enc-ok` through `peep2-ok` in order and returns the list (enc-ok adr-ok bm-ok r2-p peep2-ok) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_exact_armv8_word_encodings() {
  const auto enc_ok = ((xa_be_a64_inst_word(
      al_list(al_sym("csinc"), int64_t{0}, int64_t{1}, int64_t{2}, "eq"),
      int64_t{0},
      nullptr
    ) == int64_t{2592212000LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("csinv"), int64_t{0}, int64_t{1}, int64_t{2}, "ne"),
      int64_t{0},
      nullptr
    ) == int64_t{3665956896LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("csneg"), int64_t{0}, int64_t{1}, int64_t{1}, "ge"),
      int64_t{0},
      nullptr
    ) == int64_t{3665929248LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("cmp-i12"), int64_t{0}, int64_t{1}),
      int64_t{0},
      nullptr
    ) == int64_t{4047504415LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("cmn-i12"), int64_t{0}, int64_t{1}),
      int64_t{0},
      nullptr
    ) == int64_t{2973762591LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("adds-i12"), int64_t{0}, int64_t{1}, int64_t{1}),
      int64_t{0},
      nullptr
    ) == int64_t{2973762592LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("subs-i12"), int64_t{0}, int64_t{1}, int64_t{1}),
      int64_t{0},
      nullptr
    ) == int64_t{4047504416LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("cmp-r-lsl"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3942714399LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("cmp-r-lsr"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3946908703LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("cmp-r-asr"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3951103007LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("tst-r-lsl"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3925937183LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("tst-r-lsr"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3930131487LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("tst-r-asr"), int64_t{0}, int64_t{1}, int64_t{3}),
      int64_t{0},
      nullptr
    ) == int64_t{3934325791LL}) &&
    (xa_be_a64_inst_word(
      al_list(al_sym("bic-r"), int64_t{0}, int64_t{1}, int64_t{2}),
      int64_t{0},
      nullptr
    ) == int64_t{2317484064LL}));
  const auto lbls_a = al_put(AlMap{}, "rt_val_t", al_cons(int64_t{4259856}, nullptr));
  const auto w_aldr = xa_be_a64_adrp_ldr_words(int64_t{0}, "rt_val_t", int64_t{4194480}, lbls_a);
  const auto w_aadd = xa_be_a64_adrp_add_words(int64_t{0}, "rt_val_t", int64_t{5}, int64_t{4194480}, lbls_a);
  const auto w_astr = xa_be_a64_adrp_str_words(int64_t{1}, int64_t{2}, "rt_val_t", int64_t{4194480}, lbls_a);
  const auto xao_exp = xa_be_a64_xao_widen_ext_bcond(
    al_list(
      al_list(al_sym("adr-ldr-x"), int64_t{0}, "rt_val_t"),
      al_list(al_sym("adr-lbl-add"), int64_t{1}, "xstr_0", int64_t{2}),
      al_list(al_sym("adr-str-x"), int64_t{3}, int64_t{4}, "rt_val_t")
    ),
    AlMap{},
    nullptr
  );
  const auto adr_ok = al_and(
    (al_head(w_aldr) == int64_t{2415919232LL}),
    [&]() -> AlVal {
      return al_and(
        (al_tail(w_aldr) == int64_t{4181723136LL}),
        [&]() -> AlVal {
          return al_and(
            (al_head(w_aadd) == int64_t{2415919232LL}),
            [&]() -> AlVal {
              return al_and(
                (al_tail(w_aadd) == int64_t{2432717824LL}),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(w_astr) == int64_t{2415919234LL}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_tail(w_astr) == int64_t{4177528897LL}),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_exact_op_p(xao_exp, al_list(al_sym("adr-lbl"), int64_t{0}, "rt_val_t")),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_a64_ir_has_exact_op_p(
                                  xao_exp,
                                  al_list(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0})
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_ir_has_exact_op_p(
                                      xao_exp,
                                      al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{2})
                                    ),
                                    [&]() -> AlVal {
                                      return xa_be_a64_ir_has_exact_op_p(
                                        xao_exp,
                                        al_list(al_sym("str-x"), int64_t{3}, int64_t{4}, int64_t{0})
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
  const auto bm_ok = (al_equal(xa_be_a64_encode_bitmask(int64_t{7}), sexp(int64_t{1}, int64_t{0}, int64_t{2})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{-8}), sexp(int64_t{1}, int64_t{61}, int64_t{60})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{15}), sexp(int64_t{1}, int64_t{0}, int64_t{3})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{-16}), sexp(int64_t{1}, int64_t{60}, int64_t{59})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{255}), sexp(int64_t{1}, int64_t{0}, int64_t{7})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{65535}), sexp(int64_t{1}, int64_t{0}, int64_t{15})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{4294967295LL}), sexp(int64_t{1}, int64_t{0}, int64_t{31})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{248}), sexp(int64_t{1}, int64_t{61}, int64_t{4})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{-2}), sexp(int64_t{1}, int64_t{63}, int64_t{62})) &&
    al_equal(xa_be_a64_encode_bitmask(int64_t{-65536}), sexp(int64_t{1}, int64_t{48}, int64_t{47})) &&
    al_is_null(xa_be_a64_encode_bitmask(int64_t{0})) &&
    al_is_null(xa_be_a64_encode_bitmask(int64_t{-1})) &&
    al_is_null(xa_be_a64_encode_bitmask(int64_t{5})));
  const auto r2_p = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "r2_fn"),
      al_list(al_sym("add-i"), int64_t{9}, int64_t{0}, int64_t{99}),
      al_list(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
      al_list(al_sym("cset"), int64_t{10}, "lt"),
      al_list(al_sym("neg-r"), int64_t{11}, int64_t{1}),
      al_list(al_sym("cmp-i"), int64_t{10}, int64_t{0}),
      al_list(al_sym("csel"), int64_t{1}, int64_t{11}, int64_t{1}, "ne"),
      al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      al_list(al_sym("cset"), int64_t{12}, "gt"),
      al_list(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{12}),
      al_list(al_sym("mvn-r"), int64_t{13}, int64_t{3}),
      al_list(al_sym("and-r"), int64_t{3}, int64_t{2}, int64_t{13}),
      al_list(al_sym("ubfm"), int64_t{4}, int64_t{1}, int64_t{61}, int64_t{60}),
      al_list(al_sym("and-bm"), int64_t{4}, int64_t{4}, int64_t{61}, int64_t{60}),
      al_list(al_sym("ubfm"), int64_t{6}, int64_t{3}, int64_t{8}, int64_t{7}),
      al_list(al_sym("sbfm"), int64_t{6}, int64_t{6}, int64_t{56}, int64_t{63}),
      al_list(al_sym("ubfm"), int64_t{7}, int64_t{4}, int64_t{61}, int64_t{60}),
      al_list(al_sym("cmp-r"), int64_t{6}, int64_t{7}),
      al_list(al_sym("bcond"), "eq", int64_t{20}),
      al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("stur-x"), int64_t{6}, int64_t{29}, int64_t{-8}),
      al_list(al_sym("ldur-x"), int64_t{14}, int64_t{29}, int64_t{-32}),
      al_list(al_sym("add-i"), int64_t{0}, int64_t{4}, int64_t{1}),
      al_list(al_sym("ldur-x"), int64_t{15}, int64_t{29}, int64_t{-24}),
      al_list(al_sym("adr-lbl"), int64_t{16}, "rt_val_t"),
      al_list(al_sym("ldr-x"), int64_t{16}, int64_t{16}, int64_t{0}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{14}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{15}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{2}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{3}),
      al_list(al_sym("add-i"), int64_t{5}, int64_t{0}, int64_t{8}),
      al_list(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-48}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{5}),
      al_list(al_sym("lbl"), int64_t{20}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto r2_haz = xa_be_a64_peep_pair_ldst(
    al_list(
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
      al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16})
    ),
    nullptr
  );
  const auto peep2_ok = al_and(
    (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
      r2_p,
      al_list(al_sym("add-i"), int64_t{9}, int64_t{0}, int64_t{99})
    )))),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(
          r2_p,
          al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8})
        ),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_be_a64_ir_has_exact_op_p(r2_p, al_list(al_sym("mov-rr"), int64_t{0}, int64_t{5}))))),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  r2_p,
                  al_list(al_sym("csneg"), int64_t{1}, int64_t{1}, int64_t{1}, "ge")
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(
                      r2_p,
                      al_list(al_sym("csinc"), int64_t{2}, int64_t{2}, int64_t{2}, "le")
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_exact_op_p(
                          r2_p,
                          al_list(al_sym("bic-r"), int64_t{3}, int64_t{2}, int64_t{3})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_a64_ir_has_op_p(r2_p, al_sym("and-bm"))))),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_a64_ir_has_exact_op_p(
                                  r2_p,
                                  al_list(al_sym("sbfm"), int64_t{6}, int64_t{3}, int64_t{0}, int64_t{7})
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_ir_has_exact_op_p(
                                      r2_p,
                                      al_list(al_sym("cmp-r-lsl"), int64_t{6}, int64_t{4}, int64_t{3})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_a64_ir_has_exact_op_p(
                                          r2_p,
                                          al_list(al_sym("stp-off"), int64_t{31}, int64_t{6}, int64_t{29}, int64_t{-2})
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_ir_has_exact_op_p(
                                              r2_p,
                                              al_list(al_sym("ldp-off"), int64_t{14}, int64_t{15}, int64_t{29}, int64_t{-4})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_a64_ir_has_exact_op_p(r2_p, al_list(al_sym("adr-ldr-x"), int64_t{16}, "rt_val_t")),
                                                [&]() -> AlVal {
                                                  return (!(al_truthy(xa_be_a64_ir_has_op_p(r2_haz, al_sym("stp-off")))));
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
  return al_list(enc_ok, adr_ok, bm_ok, r2_p, peep2_ok);
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: Full AIR-L compilation checks: cmp-i12/cmn-i12/adds-i12, select->csinc/csinv, shared ep...
/// Evaluates bindings `r2-src` through `rev-fp-mv` in order and returns the list (ir-isel ir-epi isel-ok bad-aadd bad-astr bad-cmps rev-hp rev-fl rev-al rev-tr rev-gc-bl rev-gc-tr rev-fp-mv) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_full_air_l_compilation() {
  const auto r2_src = "(air-module a64_r2_isel\n              (func callee ((x val)) -> (val val)\n                (attrs (effects) (caps))\n                (block entry ((x val)) (ret x x)))\n              (func r2_isel ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c1 b1) (l.eq x (i 4096)))\n                  (= (s1 i64) (l.select c1 y (i 1)))\n                  (= (c2 b1) (l.eq s1 (i -4096)))\n                  (= (s2 i64) (l.select c2 (i -1) s1))\n                  (= ((s3 i64) (ov b1)) (l.add.ovf s2 (i 4096)))\n                  (ret s3)))\n              (func r2_epi ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap) (caps))\n                (block entry ((x val) (n i64))\n                  (= ((r0 val) (r1 val)) (call (sym callee) x))\n                  (= (c1 b1) (l.eq n (i 1)))\n                  (br c1 (b1) (b2)))\n                (block b1 () (ret r0))\n                (block b2 ()\n                  (= (c2 b1) (l.eq n (i 2)))\n                  (br c2 (b3) (b4)))\n                (block b3 () (attrs cold) (ret r1))\n                (block b4 () (attrs cold) (ret x))))";
  const auto r2_pr = xa_air_parse_str(r2_src);
  const auto r2_mod = [&]() -> AlVal {
    if (al_truthy(al_head(r2_pr))) {
      return al_tail(r2_pr);
    } else {
      throw std::runtime_error(al_str(al_cat("r2 parse: ", al_tail(r2_pr))));
    }
  }();
  const auto r2_fmap = al_put(al_put(al_put(AlMap{}, "callee", al_list("xfn_callee", "xclo_callee", int64_t{1})), "r2_isel", al_list("xfn_r2_isel", "xclo_r2_isel", int64_t{2})), "r2_epi", al_list("xfn_r2_epi", "xclo_r2_epi", int64_t{2}));
  const auto r2_cr = xa_be_a64_compile_mod_opts(r2_mod, r2_fmap, xa_cmod_new(), nullptr, true);
  const auto r2_irs = al_if(al_truthy(xa_air_err_p(r2_cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r2_cr)); });
  const auto ir_isel = al_if(al_is_pair(r2_irs), [&]() { return al_nth(int64_t{1}, r2_irs); }, [&]() { return nullptr; });
  const auto ir_epi = al_if(al_is_pair(r2_irs), [&]() { return al_nth(int64_t{2}, r2_irs); }, [&]() { return nullptr; });
  const auto isel_ok = al_and(
    (!al_truthy(xa_air_err_p(r2_cr))),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_op_p(ir_isel, al_sym("cmp-i12")),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_op_p(ir_isel, al_sym("cmn-i12")),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_op_p(ir_isel, al_sym("adds-i12")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_op_p(ir_isel, al_sym("csinc")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_op_p(ir_isel, al_sym("csinv")),
                        [&]() -> AlVal {
                          return ((xa_be_a64_ir_count_op_loop(ir_epi, al_sym("ret"), int64_t{0}) == int64_t{1}) &&
                            (xa_be_a64_ir_count_op_loop(ir_epi, al_sym("csel"), int64_t{0}) == int64_t{1}));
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
  const auto bad_aadd = xa_be_a64_check_ir_opts(
    al_list(
      al_list(al_sym("lbl"), "f"),
      al_list(al_sym("adr-lbl-add"), int64_t{0}, "xstr_0", int64_t{8}),
      al_list(al_sym("ret"))
    ),
    nullptr,
    int64_t{0},
    true
  );
  const auto bad_astr = xa_be_a64_check_ir_opts(
    al_list(
      al_list(al_sym("lbl"), "f"),
      al_list(al_sym("adr-str-x"), int64_t{1}, int64_t{1}, "rt_val_t"),
      al_list(al_sym("ret"))
    ),
    nullptr,
    int64_t{0},
    true
  );
  const auto bad_cmps = xa_be_a64_check_ir_opts(
    al_list(
      al_list(al_sym("lbl"), "f"),
      al_list(al_sym("cmp-r-lsl"), int64_t{0}, int64_t{1}, int64_t{64}),
      al_list(al_sym("ret"))
    ),
    nullptr,
    int64_t{0},
    true
  );
  const auto rev_hp = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_hp"),
      al_list(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{24}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{27}),
      al_list(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{16}),
      al_list(al_sym("ldr-x"), int64_t{1}, int64_t{26}, int64_t{0}),
      al_list(al_sym("bl"), "rt_gc_run"),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fl = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fl"),
      al_list(al_sym("cmp-i"), int64_t{0}, int64_t{1}),
      al_list(al_sym("cset"), int64_t{2}, "eq"),
      al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      al_list(al_sym("csel"), int64_t{1}, int64_t{3}, int64_t{4}, "ne"),
      al_list(al_sym("lbl"), int64_t{10}),
      al_list(al_sym("bcond"), "eq", int64_t{10}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_al = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_al"),
      al_list(al_sym("adr-lbl"), int64_t{0}, "rt_gc_run"),
      al_list(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_tr = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_tr"),
      al_list(al_sym("adr-lbl"), int64_t{16}, int64_t{10}),
      al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
      al_list(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{5}),
      al_list(al_sym("b"), "rt_err_type"),
      al_list(al_sym("lbl"), int64_t{10}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_gc_bl = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_gc_bl"),
      al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
      al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}),
      al_list(al_sym("bl"), "rt_arena_exit"),
      al_list(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{29}, int64_t{-4}),
      al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
      al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_gc_tr = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_gc_tr"),
      al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}),
      al_list(al_sym("b"), "rt_err_type")
    )
  );
  const auto rev_fp_mv = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_mv"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("mov-rr"), int64_t{2}, int64_t{29}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{2}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  return al_list(
    ir_isel,
    ir_epi,
    isel_ok,
    bad_aadd,
    bad_astr,
    bad_cmps,
    rev_hp,
    rev_fl,
    rev_al,
    rev_tr,
    rev_gc_bl,
    rev_gc_tr,
    rev_fp_mv
  );
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: (g) x29-derived registers (rev-4 R10 LOW-1): a store through a copy/offset of x29 made...
/// Evaluates bindings `rev-fp-sub` through `rev-fp-loop` in order and returns the list (rev-fp-sub rev-xzr rev-fp-alias rev-fp-off rev-fp-loop) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_x29_derived() {
  const auto rev_fp_sub = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_sub"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("subs-i"), int64_t{2}, int64_t{29}, int64_t{16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{2}, int64_t{0}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_xzr = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_xzr"),
      al_list(al_sym("ubfm"), int64_t{1}, int64_t{0}, int64_t{61}, int64_t{60}),
      al_list(al_sym("and-bm"), int64_t{31}, int64_t{1}, int64_t{61}, int64_t{60}),
      al_list(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_alias = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_alias"),
      al_list(al_sym("mov-rr"), int64_t{2}, int64_t{29}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{2}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_off = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_off"),
      al_list(al_sym("sub-i"), int64_t{2}, int64_t{29}, int64_t{16}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{2}, int64_t{0}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_loop = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_loop"),
      al_list(al_sym("movz"), int64_t{19}, int64_t{0}, int64_t{0}),
      al_list(al_sym("lbl"), int64_t{13}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{19}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("mov-rr"), int64_t{19}, int64_t{29}),
      al_list(al_sym("cbnz"), int64_t{0}, int64_t{13}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  return al_list(rev_fp_sub, rev_xzr, rev_fp_alias, rev_fp_off, rev_fp_loop);
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: indirect entries: a `br` target (non-local label) and an address-taken catch handler en...
/// Evaluates bindings `rev-fp-esc` through `rev-ok` in order and returns `rev-ok`.
// local
[[nodiscard]] AlVal xa_be_a64_r2_codegen_selftest_rev_ok(auto rev_hp, auto rev_fl, auto rev_al, auto rev_tr, auto rev_gc_bl, auto rev_gc_tr, auto rev_fp_mv, auto rev_fp_sub, auto rev_xzr, auto rev_fp_alias, auto rev_fp_off, auto rev_fp_loop) {
  const auto rev_fp_esc = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_esc"),
      al_list(al_sym("sub-i"), int64_t{2}, int64_t{29}, int64_t{16}),
      al_list(al_sym("str-x"), int64_t{2}, int64_t{5}, int64_t{0}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("ldr-x"), int64_t{4}, int64_t{5}, int64_t{0}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{4}, int64_t{0}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_cs = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_cs"),
      al_list(al_sym("mov-rr"), int64_t{19}, int64_t{29}),
      al_list(al_sym("bl"), "rt_fp_any"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{19}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_br = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_br"),
      al_list(al_sym("mov-rr"), int64_t{19}, int64_t{29}),
      al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{8}),
      al_list(al_sym("br"), int64_t{16}),
      al_list(al_sym("lbl"), "rev_fp_br_t"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{19}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_catch = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_catch"),
      al_list(al_sym("mov-rr"), int64_t{19}, int64_t{29}),
      al_list(al_sym("adr-lbl"), int64_t{0}, ".Lrev_fp_h"),
      al_list(al_sym("bl"), "rt_fp_try"),
      al_list(al_sym("b"), ".Lrev_fp_out"),
      al_list(al_sym("lbl"), ".Lrev_fp_h"),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{19}, int64_t{-16}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("lbl"), ".Lrev_fp_out"),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_fp_alloca = xa_be_a64_peephole_ex(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_alloca"),
      al_list(al_sym("sub-i"), int64_t{2}, int64_t{29}, int64_t{128}),
      al_list(al_sym("sub-i"), int64_t{4}, int64_t{29}, int64_t{16}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("str-x"), int64_t{3}, int64_t{2}, int64_t{0}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("stur-x"), int64_t{3}, int64_t{4}, int64_t{-8}),
      al_list(al_sym("ldur-x"), int64_t{5}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{5}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    ),
    int64_t{-64},
    true
  );
  const auto rev_fp_heap = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "rev_fp_heap"),
      al_list(al_sym("sub-i12"), int64_t{17}, int64_t{29}, int64_t{1}),
      al_list(al_sym("stur-x"), int64_t{6}, int64_t{17}, int64_t{-16}),
      al_list(al_sym("add-i"), int64_t{17}, int64_t{5}, int64_t{8}),
      al_list(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("movz"), int64_t{3}, int64_t{22}, int64_t{0}),
      al_list(al_sym("str-x"), int64_t{3}, int64_t{17}, int64_t{0}),
      al_list(al_sym("str-x"), int64_t{3}, int64_t{7}, int64_t{8}),
      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto rev_ok = al_and(
    xa_be_a64_ir_has_exact_op_p(
      rev_hp,
      al_list(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{24})
    ),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(rev_hp, al_list(al_sym("mov-rr"), int64_t{0}, int64_t{27})),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              rev_hp,
              al_list(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{16})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(rev_fl, al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0})),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(rev_fl, al_list(al_sym("cset"), int64_t{2}, "eq")),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xa_be_a64_peep_aligned8_lbl_p("rt_gc_run"))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_truthy(xa_be_a64_peep_aligned8_lbl_p("rt_gc_entry"))),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_truthy(xa_be_a64_peep_aligned8_lbl_p("rt_cli_file_arg"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!al_truthy(xa_be_a64_peep_aligned8_lbl_p("rt_val_to_i64"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_a64_peep_aligned8_lbl_p("rt_val_t"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_peep_aligned8_lbl_p("rt_val_empty_str"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_a64_peep_aligned8_lbl_p("rt_cli_argc"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(al_truthy(xa_be_a64_ir_has_op_p(rev_al, al_sym("adr-ldr-x"))))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_a64_ir_has_exact_op_p(rev_al, al_list(al_sym("adr-lbl"), int64_t{0}, "rt_gc_run")),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_be_a64_ir_has_exact_op_p(
                                                              rev_tr,
                                                              al_list(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{5})
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_a64_ir_has_exact_op_p(
                                                                  rev_gc_bl,
                                                                  al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_a64_ir_has_exact_op_p(
                                                                      rev_gc_bl,
                                                                      al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0})
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                          rev_gc_tr,
                                                                          al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0})
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_a64_ir_has_exact_op_p(
                                                                              rev_fp_mv,
                                                                              al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                  rev_fp_sub,
                                                                                  al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    (!(al_truthy(xa_be_a64_ir_has_exact_op_p(rev_xzr, al_list(al_sym("mov-rr"), int64_t{31}, int64_t{1}))))),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                                          rev_fp_alias,
                                                                                          al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_a64_ir_has_exact_op_p(
                                                                                              rev_fp_off,
                                                                                              al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                                  rev_fp_loop,
                                                                                                  al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    xa_be_a64_ir_has_exact_op_p(
                                                                                                      rev_fp_esc,
                                                                                                      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                    ),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                                                          rev_fp_cs,
                                                                                                          al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                        ),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xa_be_a64_ir_has_exact_op_p(
                                                                                                              rev_fp_br,
                                                                                                              al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                            ),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                                                  rev_fp_catch,
                                                                                                                  al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                                ),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
                                                                                                                      rev_fp_alloca,
                                                                                                                      al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                                    )))),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                                                                          rev_fp_alloca,
                                                                                                                          al_list(al_sym("ldur-x"), int64_t{5}, int64_t{29}, int64_t{-16})
                                                                                                                        ),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
                                                                                                                            rev_fp_heap,
                                                                                                                            al_list(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16})
                                                                                                                          ))));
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
  return rev_ok;
}

/// Unit & adversarial regression tests for Round 3 AArch64 codegen: callee-saved remapping + frameless leaf recovery,
/// early-exit shrink-wrapping (with BTBL trap framing & swap hazard rejection), tbz/tbnz #63, ubfx/sbfx, LHS shift-cmp,
/// narrow-load boxed char cmp, spilled-base ldr-rx/str-rx, trap DCE, rt_tail_guard_chk x11 liveness, and dup mvclr removal.
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest() {
  [[maybe_unused]] const auto _peephole_round_3_cmp_vals = xa_be_a64_r3_codegen_selftest_peephole_round_3_cmp();
  const auto r3_p = al_head(_peephole_round_3_cmp_vals);
  const auto peep3_ok = al_nth(int64_t{1}, _peephole_round_3_cmp_vals);
  const auto fr_unc = al_nth(int64_t{2}, _peephole_round_3_cmp_vals);
  const auto rcs_leaf = al_nth(int64_t{3}, _peephole_round_3_cmp_vals);
  const auto rcs_ok = al_nth(int64_t{4}, _peephole_round_3_cmp_vals);
  const auto fr_cnt = al_nth(int64_t{5}, _peephole_round_3_cmp_vals);
  const auto sw_out = al_nth(int64_t{6}, _peephole_round_3_cmp_vals);
  const auto sw_haz = al_nth(int64_t{7}, _peephole_round_3_cmp_vals);
  const auto sw_ok = xa_be_a64_r3_codegen_selftest_sw_ok(fr_unc, fr_cnt, sw_out, sw_haz);
  [[maybe_unused]] const auto _full_air_l_compilation_vals = xa_be_a64_r3_codegen_selftest_full_air_l_compilation(fr_cnt);
  const auto ir_r3 = al_head(_full_air_l_compilation_vals);
  const auto isel3_ok = al_nth(int64_t{1}, _full_air_l_compilation_vals);
  const auto mv3_ok = al_nth(int64_t{2}, _full_air_l_compilation_vals);
  if (al_truthy(peep3_ok) &&
    al_truthy(rcs_ok) &&
    al_truthy(sw_ok) &&
    al_truthy(isel3_ok) &&
    al_truthy(mv3_ok)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("a64 r3 codegen selftest failed: ", al_format_sexp(al_list(
  al_sym("peep3"),
  peep3_ok,
  al_sym("rcs"),
  rcs_ok,
  al_sym("sw"),
  sw_ok,
  al_sym("isel3"),
  isel3_ok,
  al_sym("mv3"),
  mv3_ok,
  al_sym("r3-p"),
  r3_p,
  al_sym("rcs-leaf"),
  rcs_leaf,
  al_sym("sw-out"),
  sw_out,
  al_sym("sw-haz"),
  sw_haz,
  al_sym("ir-r3"),
  ir_r3
)))));
  }
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Peephole Round 3: cmp-i 0 + b.lt/b.ge -> tbnz/tbz #63, 1-bit and-bm+cbz -> tbz,
/// Evaluates bindings `r3-p` through `sw-haz` in order and returns the list (r3-p peep3-ok fr-unc rcs-leaf rcs-ok fr-cnt sw-out sw-haz) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_peephole_round_3_cmp() {
  const auto r3_p = xa_be_a64_peephole(
    al_list(
      al_list(al_sym("lbl"), "r3_fn"),
      al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
      al_list(al_sym("bcond"), "lt", int64_t{10}),
      al_list(al_sym("and-bm"), int64_t{4}, int64_t{1}, int64_t{62}, int64_t{0}),
      al_list(al_sym("cbz"), int64_t{4}, int64_t{10}),
      al_list(al_sym("and-bm"), int64_t{5}, int64_t{2}, int64_t{0}, int64_t{10}),
      al_list(al_sym("ubfm"), int64_t{2}, int64_t{5}, int64_t{10}, int64_t{63}),
      al_list(al_sym("ubfm"), int64_t{6}, int64_t{3}, int64_t{48}, int64_t{47}),
      al_list(al_sym("sbfm"), int64_t{3}, int64_t{6}, int64_t{24}, int64_t{63}),
      al_list(al_sym("ubfm"), int64_t{7}, int64_t{1}, int64_t{61}, int64_t{60}),
      al_list(al_sym("cmp-r"), int64_t{7}, int64_t{2}),
      al_list(al_sym("bcond"), "lt", int64_t{10}),
      al_list(al_sym("ldr-rb"), int64_t{8}, int64_t{1}, int64_t{2}, int64_t{0}),
      al_list(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{61}, int64_t{60}),
      al_list(al_sym("cmp-i"), int64_t{8}, int64_t{736}),
      al_list(al_sym("bcond"), "eq", int64_t{20}),
      al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}),
      al_list(al_sym("bl"), "rt_err_pair"),
      al_list(al_sym("brk"), int64_t{0}),
      al_list(al_sym("lbl"), int64_t{10}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("add-r"), int64_t{0}, int64_t{2}, int64_t{3}),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), int64_t{20}),
      al_list(al_sym("movz"), int64_t{11}, int64_t{5}, int64_t{0}),
      al_list(al_sym("bl"), "rt_tail_guard_chk"),
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      al_list(al_sym("ret"))
    )
  );
  const auto peep3_ok = al_and(
    xa_be_a64_ir_has_exact_op_p(
      r3_p,
      al_list(al_sym("tbnz"), int64_t{0}, int64_t{63}, int64_t{10})
    ),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(
          r3_p,
          al_list(al_sym("tbz"), int64_t{1}, int64_t{2}, int64_t{10})
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              r3_p,
              al_list(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{10}, int64_t{10})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  r3_p,
                  al_list(al_sym("sbfm"), int64_t{3}, int64_t{3}, int64_t{8}, int64_t{47})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(
                      r3_p,
                      al_list(al_sym("cmp-r-lsl"), int64_t{2}, int64_t{1}, int64_t{3})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_exact_op_p(r3_p, al_list(al_sym("bcond"), "gt", int64_t{10})),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_exact_op_p(r3_p, al_list(al_sym("cmp-i"), int64_t{8}, int64_t{92})),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_a64_ir_has_exact_op_p(r3_p, al_list(al_sym("mov-rr"), int64_t{9}, int64_t{0}))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_ir_has_exact_op_p(
                                      r3_p,
                                      al_list(al_sym("movz"), int64_t{11}, int64_t{5}, int64_t{0})
                                    ),
                                    [&]() -> AlVal {
                                      return (xa_be_a64_ir_count_op_loop(r3_p, al_sym("str-x"), int64_t{0}) == int64_t{2});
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
  const auto fr_unc = std::vector<AlVal>{
    al_sym("a64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    sexp("x19"),
    sexp(al_cons("x19", int64_t{-16})),
    sexp(al_cons("x23", int64_t{-24})),
    nullptr,
    AlMap{},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{-96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{32},
    AlMap{},
  };
  const auto ir_leaf_cs = al_list(
    al_list(al_sym("lbl"), "r3_leaf"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{23}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{1}, int64_t{5}),
    al_list(al_sym("cbz"), int64_t{19}, int64_t{10}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{19}, int64_t{23}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{23}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{10}),
    al_list(al_sym("bl"), "rt_err_type"),
    al_list(al_sym("brk"), int64_t{0})
  );
  const auto rcs_leaf = xa_be_a64_remap_callee_saved(ir_leaf_cs, fr_unc, nullptr, nullptr, AlMap{});
  const auto ir_catch_cs = al_list(
    al_list(al_sym("lbl"), "r3_catch"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{23}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("adr-lbl"), int64_t{16}, int64_t{10}),
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
    al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{23}, int64_t{1}, int64_t{5}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{19}, int64_t{23}),
    al_list(al_sym("lbl"), int64_t{10}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{23}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto rcs_catch = xa_be_a64_remap_callee_saved(ir_catch_cs, fr_unc, nullptr, nullptr, AlMap{});
  const auto rcs_ok = al_and(
    (!(al_truthy(xa_be_a64_ir_has_op_p(rcs_leaf, al_sym("stp-off"))))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_a64_ir_has_op_p(rcs_leaf, al_sym("ldp-off"))))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_be_a64_ir_has_op_p(rcs_leaf, al_sym("ldp-post"))))),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(xa_be_a64_ir_uses_neg_fp_p(rcs_leaf))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(
                      rcs_leaf,
                      al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        al_head(xa_be_a64_check_ir_opts(rcs_leaf, nullptr, int64_t{0}, nullptr)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_op_p(rcs_catch, al_sym("stp-off")),
                            [&]() -> AlVal {
                              return xa_be_a64_ir_has_op_p(rcs_catch, al_sym("ldp-off"));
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
  const auto fr_cnt = std::vector<AlVal>{
    al_sym("a64-frame"),
    true,
    nullptr,
    int64_t{2},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    sexp("x19", "x20"),
    nullptr,
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{-96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{32},
    AlMap{},
  };
  const auto ir_sw_in = al_list(
    al_list(al_sym("lbl"), "r3_sw"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", int64_t{10}),
    al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
    al_list(al_sym("cbz"), int64_t{19}, int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{20}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{20}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{10}),
    al_list(al_sym("bl"), "rt_err_type"),
    al_list(al_sym("brk"), int64_t{0})
  );
  const auto sw_out = al_head(xa_be_a64_shrink_wrap(ir_sw_in, fr_cnt, nullptr, nullptr, xa_cmod_new()));
  const auto ir_sw_haz = al_list(
    al_list(al_sym("lbl"), "r3_swhaz"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{20}, int64_t{1}),
    al_list(al_sym("cbz"), int64_t{2}, int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{20}),
    al_list(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{19}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_haz = al_head(xa_be_a64_shrink_wrap(ir_sw_haz, fr_unc, true, nullptr, xa_cmod_new()));
  return al_list(r3_p, peep3_ok, fr_unc, rcs_leaf, rcs_ok, fr_cnt, sw_out, sw_haz);
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Regression #1: multi-insn movz/movk x16 entry constant MUST NOT split across prologue
/// Evaluates bindings `ir-sw-x16a` through `sw-ok` in order and returns `sw-ok`.
// local
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_sw_ok(auto fr_unc, auto fr_cnt, auto sw_out, auto sw_haz) {
  const auto ir_sw_x16a = al_list(
    al_list(al_sym("lbl"), "r3_sw_x16a"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{46080}, int64_t{0}),
    al_list(al_sym("movk"), int64_t{16}, int64_t{37282}, int64_t{1}),
    al_list(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
    al_list(al_sym("bcond"), "eq", int64_t{20}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{6216}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_x16a = al_head(xa_be_a64_shrink_wrap(ir_sw_x16a, fr_unc, nullptr, nullptr, xa_cmod_new()));
  const auto ir_sw_x16b = al_list(
    al_list(al_sym("lbl"), "r3_sw_x16b"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("mul"), int64_t{3}, int64_t{0}, int64_t{16}),
    al_list(al_sym("cmp-i"), int64_t{3}, int64_t{168}),
    al_list(al_sym("bcond"), "eq", int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{7992}, int64_t{0}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_x16b = al_head(xa_be_a64_shrink_wrap(ir_sw_x16b, fr_cnt, nullptr, nullptr, xa_cmod_new()));
  const auto ir_sw_x16c = al_list(
    al_list(al_sym("lbl"), "r3_sw_x16c"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("stp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-32}),
    al_list(al_sym("cbz"), int64_t{0}, int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_x16c = al_head(xa_be_a64_shrink_wrap(ir_sw_x16c, fr_cnt, nullptr, nullptr, xa_cmod_new()));
  const auto ir_sw_x17a = al_list(
    al_list(al_sym("lbl"), "r15_sw_x17a"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{17}, int64_t{16}, int64_t{29}, int64_t{-2}),
    al_list(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-4}),
    al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_list(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{17}, "gt"),
    al_list(al_sym("cbz"), int64_t{1}, int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_x17a = al_head(xa_be_a64_shrink_wrap(ir_sw_x17a, fr_cnt, nullptr, nullptr, xa_cmod_new()));
  const auto ir_sw_x17b = al_list(
    al_list(al_sym("lbl"), "r15_sw_x17b"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{17}, int64_t{16}, int64_t{29}, int64_t{-2}),
    al_list(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-4}),
    al_list(al_sym("cbz"), int64_t{0}, int64_t{20}),
    al_list(al_sym("bl"), "rt_alloc"),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), int64_t{20}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{17}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ret"))
  );
  const auto sw_x17b = al_head(xa_be_a64_shrink_wrap(ir_sw_x17b, fr_cnt, nullptr, nullptr, xa_cmod_new()));
  const auto scm_adj_ir = sexp(
    sexp(al_sym("lbl"), "f"),
    sexp(al_sym("cbz"), int64_t{0}, int64_t{100}),
    sexp(al_sym("mov-rr"), int64_t{5}, int64_t{3}),
    sexp(al_sym("cbnz"), int64_t{1}, int64_t{200}),
    sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}),
    sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{5}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{100}),
    sexp(al_sym("lbl"), int64_t{200}),
    sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{0}),
    sexp(al_sym("ret"))
  );
  const auto scm_adj_out = xa_be_a64_peep_sink_cold_mov(scm_adj_ir);
  const auto scm_ok_ir = sexp(
    sexp(al_sym("lbl"), "f"),
    sexp(al_sym("mov-rr"), int64_t{5}, int64_t{3}),
    sexp(al_sym("cbnz"), int64_t{1}, int64_t{200}),
    sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}),
    sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{5}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{200}),
    sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{0}),
    sexp(al_sym("ret"))
  );
  const auto scm_ok_out = xa_be_a64_peep_sink_cold_mov(scm_ok_ir);
  const auto sw_ok = al_and(
    (xa_be_a64_ir_index_exact(
      sw_out,
      al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
      int64_t{0}
    ) < xa_be_a64_ir_index_exact(
      sw_out,
      al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      int64_t{0}
    )),
    [&]() -> AlVal {
      return al_and(
        (xa_be_a64_ir_index_exact(
          sw_out,
          al_list(al_sym("cbz"), int64_t{0}, al_nth(int64_t{2}, al_nth(int64_t{5}, sw_out))),
          int64_t{0}
        ) < xa_be_a64_ir_index_exact(
          sw_out,
          al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          int64_t{0}
        )),
        [&]() -> AlVal {
          return al_and(
            al_head(xa_be_a64_check_ir_opts(sw_out, true, int64_t{3}, nullptr)),
            [&]() -> AlVal {
              return al_and(
                (xa_be_a64_ir_index_exact(
                  sw_haz,
                  al_list(al_sym("cbz"), int64_t{2}, int64_t{20}),
                  int64_t{0}
                ) > xa_be_a64_ir_index_exact(
                  sw_haz,
                  al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
                  int64_t{0}
                )),
                [&]() -> AlVal {
                  return al_and(
                    (xa_be_a64_ir_index_exact(
                      sw_x16a,
                      al_list(al_sym("movz"), int64_t{16}, int64_t{46080}, int64_t{0}),
                      int64_t{0}
                    ) < xa_be_a64_ir_index_exact(
                      sw_x16a,
                      al_list(al_sym("movk"), int64_t{16}, int64_t{37282}, int64_t{1}),
                      int64_t{0}
                    )),
                    [&]() -> AlVal {
                      return al_and(
                        al_head(xa_be_a64_check_ir_opts(sw_x16a, nullptr, int64_t{0}, nullptr)),
                        [&]() -> AlVal {
                          return ((xa_be_a64_ir_index_exact(
                              sw_x16b,
                              al_list(al_sym("mul"), int64_t{3}, int64_t{0}, int64_t{16}),
                              int64_t{0}
                            ) > xa_be_a64_ir_index_exact(
                              sw_x16b,
                              al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
                              int64_t{0}
                            )) &&
                            (xa_be_a64_ir_index_exact(
                              sw_x16c,
                              al_list(al_sym("cbz"), int64_t{0}, int64_t{20}),
                              int64_t{0}
                            ) > xa_be_a64_ir_index_exact(
                              sw_x16c,
                              al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
                              int64_t{0}
                            )) &&
                            (xa_be_a64_ir_index_exact(
                              sw_x17a,
                              al_list(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{17}, "gt"),
                              int64_t{0}
                            ) > xa_be_a64_ir_index_exact(
                              sw_x17a,
                              al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
                              int64_t{0}
                            )) &&
                            (xa_be_a64_ir_index_exact(
                              sw_x17b,
                              al_list(al_sym("cbz"), int64_t{0}, int64_t{20}),
                              int64_t{0}
                            ) > xa_be_a64_ir_index_exact(
                              sw_x17b,
                              al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
                              int64_t{0}
                            )) &&
                            al_equal(scm_adj_out, scm_adj_ir) &&
                            al_equal(scm_ok_out, sexp(
                              sexp(al_sym("lbl"), "f"),
                              sexp(al_sym("cbnz"), int64_t{1}, int64_t{200}),
                              sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}),
                              sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{5}),
                              sexp(al_sym("ret")),
                              sexp(al_sym("lbl"), int64_t{200}),
                              sexp(al_sym("mov-rr"), int64_t{5}, int64_t{3}),
                              sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{0}),
                              sexp(al_sym("ret"))
                            )));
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
  return sw_ok;
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Full AIR-L compilation checks: sign-bit tbnz #63, and+shr -> ubfx, shl+sar -> sbfx, shi...
/// Evaluates bindings `r3-src` through `mv3-ok` in order and returns the list (ir-r3 isel3-ok mv3-ok) consumed by later checks.
// local
[[nodiscard]] AlVal xa_be_a64_r3_codegen_selftest_full_air_l_compilation(auto fr_cnt) {
  const auto r3_src = "(air-module a64_r3_isel\n              (func r3_sign ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x (i 0)))\n                  (br c (neg) (pos)))\n                (block neg () (ret y))\n                (block pos ()\n                  (= (a i64) (l.and x (i 2047)))\n                  (= (u i64) (l.shr a (i 10)))\n                  (= (s1 i64) (l.shl y (i 16)))\n                  (= (s2 i64) (l.sar s1 (i 24)))\n                  (= (r i64) (l.add u s2))\n                  (= (sh i64) (l.shl r (i 3)))\n                  (= (c2 b1) (l.lt sh x))\n                  (br c2 (lo) (hi)))\n                (block lo () (ret r))\n                (block hi () (ret x))))";
  const auto r3_pr = xa_air_parse_str(r3_src);
  const auto r3_mod = [&]() -> AlVal {
    if (al_truthy(al_head(r3_pr))) {
      return al_tail(r3_pr);
    } else {
      throw std::runtime_error(al_str(al_cat("r3 parse: ", al_tail(r3_pr))));
    }
  }();
  const auto r3_fmap = al_put(AlMap{}, "r3_sign", al_list("xfn_r3_sign", "xclo_r3_sign", int64_t{2}));
  const auto r3_cr = xa_be_a64_compile_mod_opts(r3_mod, r3_fmap, xa_cmod_new(), nullptr, true);
  const auto ir_r3 = al_if(al_truthy(xa_air_err_p(r3_cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{0}, al_tail(r3_cr))); });
  const auto isel3_ok = al_and(
    (!al_truthy(xa_air_err_p(r3_cr))),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_be_a64_ir_has_op_p(ir_r3, al_sym("tbnz")),
          [&]() -> AlVal {
            return xa_be_a64_ir_has_op_p(ir_r3, al_sym("tbz"));
          }
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              ir_r3,
              al_list(al_sym("ubfm"), int64_t{2}, int64_t{0}, int64_t{10}, int64_t{10})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_op_p(ir_r3, al_sym("sbfm")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_op_p(ir_r3, al_sym("cmp-r-lsl")),
                    [&]() -> AlVal {
                      return ((xa_be_a64_rt_fixed_arity_1("rt_b_cons") == int64_t{2}) &&
                        (xa_be_a64_rt_fixed_arity_1("rt_b_self") == int64_t{0}) &&
                        (xa_be_a64_rt_fixed_arity_1("rt_jit_invoke_tramp") == int64_t{7}) &&
                        (xa_be_a64_rt_fixed_arity_1("rt_b_bytes_find_non_ascii") == int64_t{2}) &&
                        (xa_be_a64_rt_fixed_arity_1("rt_unknown_xyz") == int64_t{-1}));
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
  const auto mv_dead_ir = al_reverse(al_nth(int64_t{0}, xa_be_a64_emit_mv_gpr_recv_core(
    sexp("x0", "x1", "x2"),
    al_list(
      al_cons(al_sym("gpr"), int64_t{0}),
      al_cons(al_sym("gpr"), int64_t{1}),
      al_cons(al_sym("gpr"), int64_t{2})
    ),
    al_list(true, nullptr, nullptr),
    fr_cnt,
    nullptr,
    al_list(nullptr, nullptr, xa_cmod_new())
  )));
  const auto mv_live_ir = al_reverse(al_nth(int64_t{0}, xa_be_a64_emit_mv_gpr_recv_core(
    sexp("x0", "x1", "x2"),
    al_list(
      al_cons(al_sym("gpr"), int64_t{0}),
      al_cons(al_sym("gpr"), int64_t{1}),
      al_cons(al_sym("gpr"), int64_t{2})
    ),
    al_list(true, true, nullptr),
    fr_cnt,
    nullptr,
    al_list(nullptr, nullptr, xa_cmod_new())
  )));
  const auto mv3_ok = al_and(
    (!(al_truthy(xa_be_a64_ir_has_op_p(mv_dead_ir, al_sym("ldp-off"))))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
          mv_dead_ir,
          al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224})
        )))),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              mv_dead_ir,
              al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  mv_live_ir,
                  al_list(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(
                      mv_live_ir,
                      al_list(al_sym("ccmp-i"), int64_t{17}, int64_t{1}, int64_t{4}, "eq")
                    ),
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_a64_ir_has_op_p(mv_live_ir, al_sym("bcond")))));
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
  return al_list(ir_r3, isel3_ok, mv3_ok);
}

/// Exercise late branch, addressing, and frame peepholes and their rejection cases.
[[nodiscard]] AlVal xa_be_a64_r5_local_peep_selftest() {
  const auto loop_ir = sexp(
    sexp(al_sym("lbl"), "fn"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}),
    sexp(al_sym("bcond"), "ge", int64_t{12}),
    sexp(al_sym("lbl"), int64_t{11}),
    sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
    sexp(al_sym("b"), int64_t{10}),
    sexp(al_sym("lbl"), int64_t{12}),
    sexp(al_sym("ret"))
  );
  const auto loop_out = sexp(
    sexp(al_sym("lbl"), "fn"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    sexp(al_sym("b"), int64_t{10}),
    sexp(al_sym("lbl"), int64_t{11}),
    sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}),
    sexp(al_sym("bcond"), "lt", int64_t{11}),
    sexp(al_sym("lbl"), int64_t{12}),
    sexp(al_sym("ret"))
  );
  const auto no_rotate = sexp(
    sexp(al_sym("lbl"), "fn"),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("cbz"), int64_t{3}, int64_t{12}),
    sexp(al_sym("lbl"), int64_t{11}),
    sexp(al_sym("align8")),
    sexp(al_sym("b"), int64_t{10}),
    sexp(al_sym("lbl"), int64_t{12}),
    sexp(al_sym("ret"))
  );
  const auto adr = sexp(al_sym("add-r-lsl"), int64_t{13}, int64_t{8}, int64_t{12}, int64_t{3});
  const auto mid = sexp(al_sym("ldr-rx"), int64_t{14}, int64_t{9}, int64_t{12}, int64_t{0});
  const auto mem = sexp(al_sym("stur-x"), int64_t{14}, int64_t{13}, int64_t{0});
  const auto store_ir = sexp(
    sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("stp-off"), int64_t{1}, int64_t{2}, int64_t{29}, int64_t{-4}),
    sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("lbl"), int64_t{1}),
    sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
    sexp(al_sym("ret"))
  );
  const auto store_out = sexp(
    sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("stp-off"), int64_t{1}, int64_t{2}, int64_t{29}, int64_t{-4}),
    sexp(al_sym("lbl"), int64_t{1}),
    sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
    sexp(al_sym("ret"))
  );
  const auto wide = al_reverse(al_nth(int64_t{0}, xa_be_a64_init_nil_slots(int64_t{0}, int64_t{10}, al_list(nullptr, nullptr, nullptr))));
  const auto wide_edge = al_reverse(al_nth(int64_t{0}, xa_be_a64_init_nil_slots(int64_t{119}, int64_t{127}, al_list(nullptr, nullptr, nullptr))));
  return al_and(
    al_equal(xa_be_a64_peep_rotate_loops(loop_ir, nullptr), loop_out),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_be_a64_peep_rotate_loops(no_rotate, nullptr), no_rotate),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_be_a64_peep_branch_select(
              sexp(al_sym("bcond"), "eq", int64_t{12}),
              sexp(
                sexp(al_sym("add-i"), int64_t{0}, int64_t{1}, int64_t{1}),
                sexp(al_sym("lbl"), int64_t{12})
              ),
              int64_t{12}
            ), sexp(al_sym("csinc"), int64_t{0}, int64_t{0}, int64_t{1}, "eq")),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_a64_peep_branch_select(
                  sexp(al_sym("bcond"), "ne", int64_t{12}),
                  sexp(
                    sexp(al_sym("movn"), int64_t{2}, int64_t{0}, int64_t{0}),
                    sexp(al_sym("lbl"), int64_t{12})
                  ),
                  int64_t{12}
                ), sexp(al_sym("csinv"), int64_t{2}, int64_t{2}, int64_t{31}, "ne")),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_be_a64_peep_branch_select(
                      sexp(al_sym("bcond"), "eq", int64_t{12}),
                      sexp(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}), sexp(al_sym("lbl"), int64_t{12})),
                      int64_t{12}
                    )),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xa_be_a64_peep_branch_select(
                          sexp(al_sym("bcond"), "eq", int64_t{12}),
                          sexp(
                            sexp(al_sym("lbl"), int64_t{11}),
                            sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
                            sexp(al_sym("lbl"), int64_t{12})
                          ),
                          int64_t{12}
                        )),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_be_a64_peep_bwd_fold_addr_middle(adr, mid, mem, int64_t{0}), sexp(al_sym("str-rx"), int64_t{14}, int64_t{8}, int64_t{12}, int64_t{1})),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_null(xa_be_a64_peep_bwd_fold_addr_middle(
                                  adr,
                                  sexp(al_sym("ldr-rx"), int64_t{8}, int64_t{9}, int64_t{12}, int64_t{0}),
                                  mem,
                                  int64_t{0}
                                )),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(xa_be_a64_peep_bwd_fold_addr_middle(
                                      adr,
                                      sexp(al_sym("ldr-rx"), int64_t{14}, int64_t{9}, int64_t{13}, int64_t{0}),
                                      mem,
                                      int64_t{0}
                                    )),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(xa_be_a64_peep_bwd_fold_addr_middle(adr, mid, mem, xa_be_a64_peep_gbit(int64_t{13}))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xa_be_a64_peep_final_reloads(store_ir, int64_t{-64}, nullptr), store_out),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(xa_be_a64_peep_final_reloads(store_ir, int64_t{-8}, nullptr), store_ir),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(wide, sexp(
                                                      sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
                                                      sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16}),
                                                      sexp(al_sym("stp-q-off"), int64_t{31}, int64_t{31}, int64_t{29}, int64_t{-3}),
                                                      sexp(al_sym("stp-q-off"), int64_t{31}, int64_t{31}, int64_t{29}, int64_t{-5}),
                                                      sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-88})
                                                    )),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(wide_edge, sexp(
                                                          sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16}),
                                                          sexp(al_sym("stp-q-off"), int64_t{31}, int64_t{31}, int64_t{29}, int64_t{-62}),
                                                          sexp(al_sym("stp-q-off"), int64_t{31}, int64_t{31}, int64_t{29}, int64_t{-64})
                                                        )),
                                                        [&]() -> AlVal {
                                                          return xa_be_a64_csp_own_peep_selftest();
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
        }
      );
    }
  );
}

/// Verify csp-v1 owner tracking across diamond csel/csneg and fused tbnz, plus fpd/x17 cold-safepoint save preservation.
[[nodiscard]] AlVal xa_be_a64_csp_own_peep_selftest() {
  const auto o7 = std::vector<AlVal>{int64_t{7}, int64_t{1}, nullptr};
  const auto o8 = std::vector<AlVal>{int64_t{8}, int64_t{0}, nullptr};
  const auto o9 = std::vector<AlVal>{int64_t{9}, int64_t{0}, nullptr};
  const auto o12a = std::vector<AlVal>{int64_t{12}, int64_t{0}, nullptr};
  const auto o12b = std::vector<AlVal>{int64_t{12}, int64_t{3}, nullptr};
  const auto o12c = std::vector<AlVal>{int64_t{12}, int64_t{4}, nullptr};
  const auto o16 = std::vector<AlVal>{int64_t{16}, int64_t{0}, nullptr};
  const auto i_movz = al_list(al_sym("movz"), int64_t{21}, int64_t{8192}, int64_t{1});
  const auto i_ldur = al_list(al_sym("ldur-x"), int64_t{0}, int64_t{19}, int64_t{6});
  const auto csel_in = al_list(
    al_list(al_sym("bcond"), "gt", int64_t{10}),
    al_list(al_sym("mov-rr"), int64_t{21}, int64_t{1}),
    al_list(al_sym("b"), int64_t{11}),
    al_list(al_sym("lbl"), int64_t{10}),
    i_movz,
    al_list(al_sym("lbl"), int64_t{11}),
    i_ldur
  );
  const auto csel_oin = al_list(o7, o7, o7, o8, o8, o9, o9);
  const auto csel_out = al_list(
    i_movz,
    al_list(al_sym("csel"), int64_t{21}, int64_t{21}, int64_t{1}, "gt"),
    i_ldur
  );
  const auto csel_oout = xa_be_a64_own_step(csel_in, csel_oin, csel_out);
  const auto csneg_oout = xa_be_a64_own_step(
    csel_in,
    csel_oin,
    al_list(
      i_movz,
      al_list(al_sym("csneg"), int64_t{21}, int64_t{21}, int64_t{21}, "le"),
      i_ldur
    )
  );
  const auto i_bl = al_list(al_sym("bl"), "xfn_1");
  const auto i_lbl16 = al_list(al_sym("lbl"), int64_t{20});
  const auto br_in = al_list(
    i_bl,
    al_list(al_sym("tst-bm"), int64_t{0}, int64_t{54}, int64_t{0}),
    al_list(al_sym("bcond"), "ne", int64_t{21}),
    i_lbl16
  );
  const auto br_oin = al_list(o12a, o12b, o12c, o16);
  const auto br_oout = xa_be_a64_own_step(
    br_in,
    br_oin,
    al_list(i_bl, al_list(al_sym("tbnz"), int64_t{0}, int64_t{10}, int64_t{21}), i_lbl16)
  );
  const auto sw_oout = xa_be_a64_own_step(
    br_in,
    br_oin,
    al_list(
      i_bl,
      al_list(al_sym("cmp-i"), int64_t{0}, int64_t{7}),
      al_list(al_sym("cbnz"), int64_t{0}, int64_t{21}),
      i_lbl16
    )
  );
  const auto cm = sexp(al_cons(int64_t{10}, int64_t{3}), al_cons(int64_t{12}, int64_t{3}));
  const auto fpd8 = xa_be_a64_peep_gbit(int64_t{8});
  return al_and(
    al_equal(al_nth(int64_t{1}, csel_oout), o8),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, csneg_oout), o8),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, br_oout), o12c),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_nth(int64_t{2}, sw_oout)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_be_a64_peep_copy_prop_fpd(
                      sexp(al_sym("str-x"), int64_t{10}, int64_t{17}, int64_t{0}),
                      cm,
                      int64_t{0}
                    ), sexp(al_sym("str-x"), int64_t{10}, int64_t{17}, int64_t{0})),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_be_a64_peep_copy_prop_fpd(
                          sexp(al_sym("str-x"), int64_t{10}, int64_t{8}, int64_t{0}),
                          cm,
                          fpd8
                        ), sexp(al_sym("str-x"), int64_t{10}, int64_t{8}, int64_t{0})),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_be_a64_peep_copy_prop_fpd(
                              sexp(al_sym("stp-off"), int64_t{10}, int64_t{12}, int64_t{8}, int64_t{-2}),
                              cm,
                              fpd8
                            ), sexp(al_sym("stp-off"), int64_t{10}, int64_t{12}, int64_t{8}, int64_t{-2})),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_be_a64_peep_copy_prop_fpd(
                                  sexp(al_sym("str-x"), int64_t{10}, int64_t{5}, int64_t{0}),
                                  cm,
                                  fpd8
                                ), sexp(al_sym("str-x"), int64_t{3}, int64_t{5}, int64_t{0})),
                                [&]() -> AlVal {
                                  return xa_be_a64_td_x1617_selftest();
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

/// Verify `xa-be-a64-peep-fold-tail-diamond` rejects upward-exposed `x16`/`x17`/`movk` reads in `seq-s` while allowing
/// internal `x16` definitions and non-scratch `seq-s`, plus `xa-be-a64-own-step` dst-retarget same-tail ownership.
[[nodiscard]] AlVal xa_be_a64_td_x1617_selftest() {
  const auto ref = al_put(AlMap{}, int64_t{10}, int64_t{1});
  const auto bm = AlMap{};
  const auto br = sexp(al_sym("bcond"), "gt", int64_t{10});
  const auto td_x16 = sexp(
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-64}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto td_x17 = sexp(
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{17}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-64}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{17}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto td_movk = sexp(
    sexp(al_sym("movk"), int64_t{16}, int64_t{1}, int64_t{1}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-64}),
    sexp(al_sym("movk"), int64_t{16}, int64_t{1}, int64_t{1}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto td_def16 = sexp(
    sexp(al_sym("movz"), int64_t{16}, int64_t{42}, int64_t{0}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("neg-r"), int64_t{2}, int64_t{2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{42}, int64_t{0}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto td_def16k = sexp(
    sexp(al_sym("movz"), int64_t{16}, int64_t{42}, int64_t{0}),
    sexp(al_sym("movk"), int64_t{16}, int64_t{1}, int64_t{1}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("neg-r"), int64_t{2}, int64_t{2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{42}, int64_t{0}),
    sexp(al_sym("movk"), int64_t{16}, int64_t{1}, int64_t{1}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto td_ok = sexp(
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
    sexp(al_sym("b"), int64_t{11}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("neg-r"), int64_t{1}, int64_t{1}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
    sexp(al_sym("lbl"), int64_t{11})
  );
  const auto i_st = al_list(al_sym("stur-x"), int64_t{1}, int64_t{0}, int64_t{24});
  const auto i_b = al_list(al_sym("b"), int64_t{3});
  const auto o4 = std::vector<AlVal>{int64_t{6}, int64_t{4}, nullptr};
  const auto o5 = std::vector<AlVal>{int64_t{6}, int64_t{5}, nullptr};
  const auto o6 = std::vector<AlVal>{int64_t{6}, int64_t{6}, nullptr};
  const auto o8 = std::vector<AlVal>{int64_t{6}, int64_t{8}, nullptr};
  const auto o10 = std::vector<AlVal>{int64_t{6}, int64_t{10}, nullptr};
  const auto own_in = al_list(
    i_st,
    al_list(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{5}),
    al_list(al_sym("ldur-x"), int64_t{19}, int64_t{1}, int64_t{19}),
    al_list(al_sym("mov-rr"), int64_t{2}, int64_t{20}),
    al_list(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{8}),
    al_list(al_sym("mov-rr"), int64_t{20}, int64_t{2}),
    i_b
  );
  const auto own_oin = al_list(o4, o5, o6, std::vector<AlVal>{int64_t{6}, int64_t{7}, nullptr}, o8, o10, o10);
  const auto own_out = al_list(
    i_st,
    al_list(al_sym("ldr-x"), int64_t{19}, int64_t{0}, int64_t{24}),
    al_list(al_sym("add-i"), int64_t{20}, int64_t{20}, int64_t{8}),
    i_b
  );
  const auto own_res = xa_be_a64_own_step(own_in, own_oin, own_out);
  const auto o56 = std::vector<AlVal>{int64_t{56}, int64_t{0}, nullptr};
  const auto o57 = std::vector<AlVal>{int64_t{57}, int64_t{0}, nullptr};
  const auto o59 = std::vector<AlVal>{int64_t{59}, int64_t{0}, nullptr};
  const auto ld_in = al_list(
    i_st,
    al_list(al_sym("ldur-x"), int64_t{0}, int64_t{21}, int64_t{35}),
    al_list(al_sym("ldur-x"), int64_t{1}, int64_t{21}, int64_t{43}),
    al_list(al_sym("mov-rr"), int64_t{2}, int64_t{1}),
    al_list(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
    i_b
  );
  const auto ld_res = xa_be_a64_own_step(
    ld_in,
    al_list(o4, o56, o57, o59, o59, o10),
    al_list(
      i_st,
      al_list(al_sym("ldur-x"), int64_t{1}, int64_t{21}, int64_t{35}),
      al_list(al_sym("ldur-x"), int64_t{2}, int64_t{21}, int64_t{43}),
      i_b
    )
  );
  return al_and(
    al_is_null(xa_be_a64_peep_fold_tail_diamond(br, td_x16, int64_t{10}, ref, bm)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_be_a64_peep_fold_tail_diamond(br, td_x17, int64_t{10}, ref, bm)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_be_a64_peep_fold_tail_diamond(br, td_movk, int64_t{10}, ref, bm)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(xa_be_a64_peep_fold_tail_diamond(br, td_def16, int64_t{10}, ref, bm)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(xa_be_a64_peep_fold_tail_diamond(br, td_def16k, int64_t{10}, ref, bm)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(xa_be_a64_peep_fold_tail_diamond(br, td_ok, int64_t{10}, ref, bm)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_nth(int64_t{1}, own_res), o6),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_nth(int64_t{2}, own_res), o8),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{1}, ld_res), o56),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(al_nth(int64_t{2}, ld_res), o57),
                                        [&]() -> AlVal {
                                          return xa_be_a64_cold_stub_csel_selftest();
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

/// Verify A-CSP cold-range isolation across shrink-wrap early-ret + cold rt_div_zero stubs and 3/4-insn csneg/csinv folding.
[[nodiscard]] AlVal xa_be_a64_cold_stub_csel_selftest() {
  const auto ir_cs = sexp(
    sexp(al_sym("lbl"), "f"),
    sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
    sexp(al_sym("bcond"), "le", int64_t{13}),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{3}, int64_t{3}, int64_t{63}),
    sexp(al_sym("cbz"), int64_t{2}, int64_t{14}),
    sexp(al_sym("sdiv"), int64_t{5}, int64_t{4}, int64_t{2}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{11}),
    sexp(al_sym("bl"), "rt_err_not_num"),
    sexp(al_sym("brk"), int64_t{0}),
    sexp(al_sym("lbl"), int64_t{13}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
    sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{14}),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("bl"), "rt_div_zero"),
    sexp(al_sym("brk"), int64_t{0})
  );
  const auto v_cs = xa_air_list_to_vec(ir_cs);
  const auto o02 = std::vector<AlVal>{int64_t{0}, int64_t{2}, nullptr};
  const auto o41 = std::vector<AlVal>{int64_t{4}, int64_t{1}, nullptr};
  const auto o42 = std::vector<AlVal>{int64_t{4}, int64_t{2}, nullptr};
  const auto o80 = std::vector<AlVal>{int64_t{8}, int64_t{0}, nullptr};
  const auto o42c = std::vector<AlVal>{int64_t{4}, int64_t{2}, true};
  const auto os_cs = al_list(
    al_sym("pro"),
    o02,
    o02,
    o41,
    nullptr,
    o42,
    o42,
    o80,
    o80,
    o80,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    o42c,
    o42c
  );
  const auto pos_cs = al_put(al_put(al_put(AlMap{}, int64_t{0}, int64_t{0}), int64_t{4}, int64_t{1}), int64_t{8}, int64_t{2});
  const auto fin = xa_be_a64_ev_final_owners(v_cs, ir_cs, os_cs, pos_cs);
  const auto ir_rt = sexp(
    sexp(al_sym("lbl"), "f"),
    sexp(al_sym("cbz"), int64_t{0}, int64_t{10}),
    sexp(al_sym("cbz"), int64_t{1}, int64_t{13}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("bl"), "rt_div_zero"),
    sexp(al_sym("brk"), int64_t{0}),
    sexp(al_sym("lbl"), int64_t{13}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
    sexp(al_sym("ret"))
  );
  const auto os_rt = al_list(al_sym("pro"), o02, o41, o42, o42c, o42c, o42c, nullptr, nullptr, nullptr);
  const auto st_rt = xa_be_a64_ev_stubs(
    ir_rt,
    os_rt,
    nullptr,
    nullptr,
    nullptr,
    xa_be_a64_ev_br_owners(ir_rt, os_rt, AlMap{})
  );
  const auto f_neg = xa_be_a64_peep_fold_csel_fuse3(
    sexp(al_sym("neg-r"), int64_t{6}, int64_t{1}),
    sexp(
      sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{5}, int64_t{1}, int64_t{6}, "eq"),
      sexp(al_sym("ret"))
    ),
    sexp(int64_t{64}, int64_t{0}, int64_t{0})
  );
  const auto f_imm4 = xa_be_a64_peep_fold_csel_fuse3(
    sexp(al_sym("movz"), int64_t{4}, int64_t{56}, int64_t{0}),
    sexp(
      sexp(al_sym("movn"), int64_t{5}, int64_t{55}, int64_t{0}),
      sexp(al_sym("cmp-r"), int64_t{0}, int64_t{1}),
      sexp(al_sym("csel"), int64_t{4}, int64_t{4}, int64_t{5}, "eq"),
      sexp(al_sym("ret"))
    ),
    sexp(int64_t{48}, int64_t{48}, int64_t{16}, int64_t{0})
  );
  const auto f_inv3 = xa_be_a64_peep_fold_csel_fuse3(
    sexp(al_sym("movz"), int64_t{4}, int64_t{42}, int64_t{0}),
    sexp(
      sexp(al_sym("movn"), int64_t{5}, int64_t{42}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{4}, int64_t{4}, int64_t{5}, "gt"),
      sexp(al_sym("ret"))
    ),
    sexp(int64_t{48}, int64_t{16}, int64_t{0})
  );
  const auto m_dup = xa_be_a64_ev_mono(
    al_list(
      o41,
      std::vector<AlVal>{int64_t{8}, int64_t{0}, nullptr, int64_t{1}},
      o41,
      std::vector<AlVal>{int64_t{4}, int64_t{0}, nullptr},
      o42
    ),
    pos_cs,
    al_sym("pro"),
    nullptr,
    AlMap{},
    nullptr
  );
  return (al_equal(al_at_c<10>(fin), o80) &&
    al_equal(al_at_c<13>(fin), o80) &&
    al_equal(al_at_c<14>(fin), std::vector<AlVal>{int64_t{4}, int64_t{1}, true}) &&
    al_equal(al_at_c<18>(fin), std::vector<AlVal>{int64_t{4}, int64_t{1}, true}) &&
    al_equal(al_nth(int64_t{7}, st_rt), std::vector<AlVal>{int64_t{-1}, int64_t{-1}, true}) &&
    al_equal(al_nth(int64_t{9}, st_rt), std::vector<AlVal>{int64_t{-1}, int64_t{-1}, true}) &&
    al_is_pair(f_neg) &&
    al_equal(al_nth(int64_t{1}, f_neg), sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0})) &&
    al_equal(al_nth(int64_t{2}, f_neg), sexp(al_sym("csneg"), int64_t{5}, int64_t{1}, int64_t{1}, "eq")) &&
    al_is_pair(f_imm4) &&
    al_equal(al_nth(int64_t{1}, f_imm4), sexp(al_sym("movz"), int64_t{4}, int64_t{56}, int64_t{0})) &&
    al_equal(al_nth(int64_t{2}, f_imm4), sexp(al_sym("cmp-r"), int64_t{0}, int64_t{1})) &&
    al_equal(al_head(al_nth(int64_t{3}, f_imm4)), sexp(al_sym("csneg"), int64_t{4}, int64_t{4}, int64_t{4}, "eq")) &&
    al_is_pair(f_inv3) &&
    al_equal(al_nth(int64_t{1}, f_inv3), sexp(al_sym("movz"), int64_t{4}, int64_t{42}, int64_t{0})) &&
    al_equal(al_nth(int64_t{2}, f_inv3), sexp(al_sym("csinv"), int64_t{4}, int64_t{4}, int64_t{4}, "gt")) &&
    al_equal(al_nth(int64_t{0}, m_dup), o41) &&
    al_equal(al_nth(int64_t{1}, m_dup), std::vector<AlVal>{int64_t{8}, int64_t{0}, nullptr, int64_t{1}}) &&
    al_equal(al_nth(int64_t{2}, m_dup), std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}}) &&
    al_equal(al_nth(int64_t{3}, m_dup), std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}}) &&
    al_equal(al_nth(int64_t{4}, m_dup), o42));
}

/// Seed parcopy simulator state `(cons regs mem)`: register location `"xN"`/`"dN"` or `(raw-slot k)` (via frame `fr`)
/// initially holds the location itself as a unique token.
[[nodiscard]] AlVal xa_be_a64_pcmix_seed(auto loc, auto regs, auto mem, auto fr) {
  if (al_is_str(loc)) {
    return al_cons(al_put(regs, loc, loc), mem);
  } else {
    return al_cons(regs, al_put(mem, al_get(xa_be_a64_fr_raw_map(fr), al_nth(int64_t{1}, loc)), loc));
  }
}

/// Seed every destination and source location of a parallel copy `copies` (`(dst . src)` pairs) with its own token.
[[nodiscard]] AlVal xa_be_a64_pcmix_init(auto copies, auto regs, auto mem, auto fr) {
  if (al_is_null(copies)) {
    return al_cons(regs, mem);
  } else {
    const auto s1 = xa_be_a64_pcmix_seed(al_head(al_head(copies)), regs, mem, fr);
    const auto s2 = xa_be_a64_pcmix_seed(al_tail(al_head(copies)), al_head(s1), al_tail(s1), fr);
    return xa_be_a64_pcmix_init(al_tail(copies), al_head(s2), al_tail(s2), fr);
  }
}

/// Execute the `x29`-relative move subset a lowered parallel copy may contain over register map `regs` and 8-byte slot
/// map `mem` (a 16-byte `q` store also writes `hi` into the upper lane); returns `(cons regs mem)`, or nil on other ops.
[[nodiscard]] AlVal xa_be_a64_pcmix_sim(auto xs, auto regs, auto mem) {
  if (al_is_null(xs)) {
    return al_cons(regs, mem);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto a = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto off = al_if(al_is_pair(al_tail(al_tail(al_tail(ins)))), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return int64_t{0}; });
    const auto mem_p = al_equal(b, int64_t{29});
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      return xa_be_a64_pcmix_sim(
        al_tail(xs),
        al_put(regs, al_cat("x", al_str(a)), al_get(regs, al_cat("x", al_str(b)))),
        mem
      );
    } else if (al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("v-mov"))) {
      return xa_be_a64_pcmix_sim(
        al_tail(xs),
        al_put(regs, al_cat("d", al_str(a)), al_get(regs, al_cat("d", al_str(b)))),
        mem
      );
    } else if (al_equal(xar_case_k, al_sym("fmov-xd"))) {
      return xa_be_a64_pcmix_sim(
        al_tail(xs),
        al_put(regs, al_cat("x", al_str(a)), al_get(regs, al_cat("d", al_str(b)))),
        mem
      );
    } else if (al_equal(xar_case_k, al_sym("fmov-dx"))) {
      return xa_be_a64_pcmix_sim(
        al_tail(xs),
        al_put(regs, al_cat("d", al_str(a)), al_get(regs, al_cat("x", al_str(b)))),
        mem
      );
    } else if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x"))) {
      if (al_truthy(mem_p)) {
        return xa_be_a64_pcmix_sim(
          al_tail(xs),
          al_put(regs, al_cat("x", al_str(a)), al_get(mem, off)),
          mem
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
      if (al_truthy(mem_p)) {
        return xa_be_a64_pcmix_sim(
          al_tail(xs),
          regs,
          al_put(mem, off, al_get(regs, al_cat("x", al_str(a))))
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q"))) {
      if (al_truthy(mem_p)) {
        return xa_be_a64_pcmix_sim(
          al_tail(xs),
          al_put(regs, al_cat("d", al_str(a)), al_get(mem, off)),
          mem
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
      if (al_truthy(mem_p)) {
        return xa_be_a64_pcmix_sim(
          al_tail(xs),
          regs,
          al_put(mem, off, al_get(regs, al_cat("d", al_str(a))))
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      if (al_truthy(mem_p)) {
        return xa_be_a64_pcmix_sim(
          al_tail(xs),
          regs,
          al_put(al_put(mem, off, al_get(regs, al_cat("d", al_str(a)))), al_fx_add(off, int64_t{8}), al_sym("hi"))
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when every `(dst . src)` copy in `rem` finds `src`'s initial token at `dst` in the final simulator state.
[[nodiscard]] AlVal xa_be_a64_pcmix_check(auto rem, auto regs, auto mem, auto fr) {
  if (al_is_null(rem)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_head(al_head(rem));
    return al_equal(al_if(al_is_str(d), [&]() { return al_get(regs, d); }, [&]() { return al_get(mem, al_get(xa_be_a64_fr_raw_map(fr), al_nth(int64_t{1}, d))); }), al_tail(al_head(rem)));
  }())) {
    return xa_be_a64_pcmix_check(al_tail(rem), regs, mem, fr);
  } else {
    return nullptr;
  }
}

/// Resolve, lower and simulate one AArch64 parallel copy, returning true when it delivers every source to its destination.
[[nodiscard]] AlVal xa_be_a64_pcmix_run(auto copies, auto fr) {
  const auto movs = xa_air_ra_resolve_parcopy(copies, "x16");
  const auto ins = al_reverse(al_head(xa_be_a64_emit_parcopy_movs(movs, fr, al_list(nullptr, nullptr, nullptr))));
  const auto init = xa_be_a64_pcmix_init(copies, AlMap{}, AlMap{}, fr);
  const auto fin = xa_be_a64_pcmix_sim(ins, al_head(init), al_tail(init));
  return al_and(
    (!al_is_null(fin)),
    [&]() -> AlVal {
      return xa_be_a64_pcmix_check(copies, al_head(fin), al_tail(fin), fr);
    }
  );
}

/// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux AArch64 ELF64 executable
/// whose `_start` calls `xfn_main` and exits with its return code (for multi-target qemu-aarch64 regression tests).
// effects: (!io !fs-rw)
[[nodiscard]] AlVal xa_be_a64_air_elf_cli() {
  const auto args = xa_obj_cli_after_dd(al_sys_argv());
  const auto in_path = al_nth(int64_t{0}, args);
  const auto out_path = al_nth(int64_t{1}, args);
  const auto pr = xa_air_parse_str(al_read_file(in_path));
  const auto m = [&]() -> AlVal {
    if (al_truthy(al_head(pr))) {
      return al_tail(pr);
    } else {
      throw std::runtime_error(al_str(al_cat("A64 AIR-L parse failed: ", al_str(al_tail(pr)))));
    }
  }();
  const auto cmod = al_if(((xa_list_len(args) >= int64_t{3}) && al_equal(al_nth(int64_t{2}, args), "--a64-dotprod")), [&]() { return xa_be_a64_cmod_with_dotprod(xa_cmod_new(), al_sym("on")); }, [&]() { return xa_cmod_new(); });
  const auto res = xa_be_a64_compile_mod_opts(m, AlMap{}, cmod, nullptr, true);
  const auto irs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_str(al_tail(res))));
    } else {
      return al_nth(int64_t{1}, res);
    }
  }();
  const auto fn_ir = xa_obj_flatten_irs_rev(irs, nullptr);
  const auto start_ir = sexp(
    sexp(al_sym("lbl"), "_start"),
    sexp(al_sym("adr-lbl"), int64_t{28}, "tc_stub"),
    sexp(al_sym("bl"), "xfn_main"),
    sexp(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    sexp(al_sym("svc"), int64_t{0})
  );
  const auto elf = xa_be_a64_emit_elf(
    xa_append_fast(start_ir, fn_ir),
    sexp(
      sexp(al_sym("align16")),
      sexp(al_sym("lbl"), "tc_stub"),
      sexp(al_sym("zeros"), int64_t{4096})
    ),
    int64_t{0}
  );
  (void)(xa_obj_write_file(out_path, xa_chunks_to_bytes(al_tail(elf))));
  return int64_t{0};
}

/// Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
[[nodiscard]] AlVal xa_be_a64_emit_c_tramp_core(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto lib_p, auto tgt_desc) {
  const auto lse_p = ((!al_is_null(tgt_desc)) &&
    (al_equal(xa_tgt_os(tgt_desc), "darwin") || al_equal(xa_tgt_os(tgt_desc), "ios-sim")));
  return xa_be_a64_emit_c_tramp_core_lse(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p);
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
[[nodiscard]] AlVal xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(auto export_decl, [[maybe_unused]] auto lib_pfx, auto tgt_desc, auto alien_fn_lbl, auto lib_p, auto lse_p, auto out_p) {
  const auto c_sym = xa_ffi_exp_c_sym(export_decl);
  const auto alien_fn = al_if(al_is_str(alien_fn_lbl), [&]() { return alien_fn_lbl; }, [&]() { return al_str(xa_ffi_exp_alien_fn(export_decl)); });
  const auto params = xa_ffi_exp_params(export_decl);
  const auto ret_ty = xa_ffi_exp_ret(export_decl);
  const auto on_err = xa_ffi_exp_on_error(export_decl);
  return xa_be_a64_emit_c_tramp_core_lse_err_opt(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    lib_p,
    tgt_desc,
    lse_p,
    on_err,
    out_p
  );
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
[[nodiscard]] AlVal xa_be_a64_emit_export_c_tramp_lbl_opts_lse(auto export_decl, auto lib_pfx, auto tgt_desc, auto alien_fn_lbl, auto lib_p, auto lse_p) {
  return xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(
    export_decl,
    lib_pfx,
    tgt_desc,
    alien_fn_lbl,
    lib_p,
    lse_p,
    nullptr
  );
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
[[nodiscard]] AlVal xa_be_a64_emit_export_c_tramp_lbl_opts(auto export_decl, auto lib_pfx, auto tgt_desc, auto alien_fn_lbl, auto lib_p) {
  const auto lse_p = ((!al_is_null(tgt_desc)) &&
    (al_equal(xa_tgt_os(tgt_desc), "darwin") || al_equal(xa_tgt_os(tgt_desc), "ios-sim")));
  return xa_be_a64_emit_export_c_tramp_lbl_opts_lse(
    export_decl,
    lib_pfx,
    tgt_desc,
    alien_fn_lbl,
    lib_p,
    lse_p
  );
}

/// Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
[[nodiscard]] AlVal xa_be_a64_emit_export_c_tramp_lbl(auto export_decl, auto lib_pfx, auto tgt_desc, auto alien_fn_lbl) {
  return xa_be_a64_emit_export_c_tramp_lbl_opts(
    export_decl,
    lib_pfx,
    tgt_desc,
    alien_fn_lbl,
    true
  );
}

/// Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
[[nodiscard]] AlVal xa_be_a64_emit_callback_tramps_loop(auto cbs, auto lib_p, auto tgt_desc, auto fn_lbl_map, auto lse_p, auto acc) {
  if (al_is_null(cbs)) {
    return al_reverse(acc);
  } else {
    const auto cb = al_head(cbs);
    const auto cb_lbl = al_nth(int64_t{0}, cb);
    const auto afn = al_nth(int64_t{1}, cb);
    const auto params = al_nth(int64_t{2}, cb);
    const auto ret_ty = al_nth(int64_t{3}, cb);
    const auto k = al_string_downcase(al_str(afn));
    const auto hit = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return xa_sb_get(k, fn_lbl_map); });
    const auto flbl = al_if(al_is_null(hit), [&]() { return xa_be_a64_fn_lbl(k, fn_lbl_map); }, [&]() { return al_head(al_tail(hit)); });
    const auto tir = xa_be_a64_emit_c_tramp_core_lse(cb_lbl, flbl, params, ret_ty, lib_p, tgt_desc, lse_p);
    return xa_be_a64_emit_callback_tramps_loop(
      al_tail(cbs),
      lib_p,
      tgt_desc,
      fn_lbl_map,
      lse_p,
      xa_rev_prepend(tir, acc)
    );
  }
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
[[nodiscard]] AlVal xa_be_a64_emit_callback_tramps_lse(auto cbs, auto lib_p, auto tgt_desc, auto fn_lbl_map, auto lse_p) {
  return xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, nullptr);
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
[[nodiscard]] AlVal xa_be_a64_emit_callback_tramps(auto cbs, auto lib_p, auto tgt_desc, auto fn_lbl_map) {
  const auto lse_p = ((!al_is_null(tgt_desc)) &&
    (al_equal(xa_tgt_os(tgt_desc), "darwin") || al_equal(xa_tgt_os(tgt_desc), "ios-sim")));
  return xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, nullptr);
}

/// Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
[[nodiscard]] AlVal xa_be_a64_emit_export_c_tramp(auto export_decl, auto lib_pfx, auto tgt_desc) {
  return xa_be_a64_emit_export_c_tramp_lbl(
    export_decl,
    lib_pfx,
    tgt_desc,
    al_str(xa_ffi_exp_alien_fn(export_decl))
  );
}

/// Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
[[nodiscard]] AlVal xa_be_a64_emit_lib_lifecycle_wrappers_opt(auto lib_pfx, auto eb_p) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto saved_regs = xa_append_fast(
    al_list(al_cons(int64_t{29}, int64_t{32}), al_cons(int64_t{30}, int64_t{40})),
    xa_be_a64_tramp_reg_pairs(int64_t{19}, int64_t{28}, int64_t{48}, nullptr)
  );
  const auto frame_sz = int64_t{128};
  const auto a0 = al_list(al_list(al_sym("lbl"), "rt_lib_run_init_on_tc"));
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off_onto(
      int64_t{31},
      int64_t{31},
      al_fx_sub(int64_t{0}, frame_sz),
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_save_regs(al_sym("x"), saved_regs, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("mov-rr"), int64_t{28}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_add_off_onto(
      int64_t{29},
      int64_t{31},
      int64_t{16},
      int64_t{17},
      _x_th_10
    );
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{29}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{29},
      int64_t{28},
      int64_t{344},
      int64_t{17},
      _x_th_13
    );
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{352},
      int64_t{17},
      _x_th_15
    );
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("adr-lbl"), int64_t{16}, ".Lrt_a64_init_catch"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{360},
      int64_t{17},
      _x_th_17
    );
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{320},
      int64_t{17},
      _x_th_19
    );
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("bl"), "rt_lib_init_globals_on_tc"), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_21
    );
    [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_22
    );
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("b"), ".Lrt_a64_init_done"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("lbl"), ".Lrt_a64_init_catch"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{29},
      int64_t{28},
      int64_t{344},
      int64_t{17},
      _x_th_30
    );
    [[maybe_unused]] const auto _x_th_32 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      int64_t{352},
      int64_t{17},
      _x_th_31
    );
    [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{16}, int64_t{0}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("bl"), "rt_ffi_set_last_err_val"), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(al_sym("bl"), "rt_ffi_cleanup_unwind"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_36
    );
    [[maybe_unused]] const auto _x_th_38 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_37
    );
    [[maybe_unused]] const auto _x_th_39 = al_cons(al_list(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(al_list(al_sym("lbl"), ".Lrt_a64_init_done"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = xa_be_a64_tramp_load_regs(al_sym("x"), saved_regs, _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = xa_be_a64_emit_add_off_onto(int64_t{31}, int64_t{31}, frame_sz, int64_t{17}, _x_th_41);
    return al_cons(al_list(al_sym("ret")), _x_th_42);
  }();
  return xa_append_fast(
    al_list(
      al_list(al_sym("lbl"), al_cat(pfx, "alien_abi_version")),
      al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_init")),
      al_list(al_sym("b"), "rt_lib_init"),
      al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_thread_detach")),
      al_list(al_sym("b"), "rt_lib_thread_detach"),
      al_list(al_sym("lbl"), al_cat(pfx, "alien_lib_shutdown")),
      al_list(al_sym("b"), "rt_lib_shutdown"),
      al_list(al_sym("lbl"), al_cat(pfx, "alien_last_error")),
      al_list(al_sym("b"), "rt_lib_last_error")
    ),
    xa_append_fast(
      [&]() -> AlVal {
        if (al_truthy(eb_p)) {
          return al_list(
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_registry_init")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_registry_init"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_bind_registry")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_bind_registry"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_disable_host_reg")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_disable_host_reg"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_set_va_cap")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_set_va_cap"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_va_reserve")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_va_reserve"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_va_release")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_va_release"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_va_quarantine_raw")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_va_quarantine_raw"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_register")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_register"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_pin")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_pin"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_unpin")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_unpin"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_revoke")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_revoke"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_force_revoke_tag")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_force_revoke_tag"),
            al_list(al_sym("lbl"), al_cat(pfx, "alien_ext_bytes_force_revoke_thread")),
            al_list(al_sym("b"), "rt_lib_ext_bytes_force_revoke_thread")
          );
        } else {
          return nullptr;
        }
      }(),
      al_reverse(a1)
    )
  );
}

/// Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
[[nodiscard]] AlVal xa_be_a64_emit_lib_lifecycle_wrappers(auto lib_pfx) {
  return xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true);
}

/// Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
/// pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
/// x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
/// runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
[[nodiscard]] AlVal xa_be_a64_emit_pthread_start_tramp() {
  const auto gprs = xa_append_fast(
    al_list(al_cons(int64_t{29}, int64_t{0}), al_cons(int64_t{30}, int64_t{8})),
    xa_be_a64_tramp_reg_pairs(int64_t{19}, int64_t{28}, int64_t{16}, nullptr)
  );
  const auto fprs = xa_be_a64_tramp_reg_pairs(int64_t{8}, int64_t{15}, int64_t{96}, nullptr);
  const auto a0 = al_list(al_list(al_sym("lbl"), "rt_thr_pthread_start"));
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off_onto(
      int64_t{31},
      int64_t{31},
      int64_t{-176},
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_save_regs(al_sym("x"), gprs, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_tramp_save_regs(al_sym("d"), fprs, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{160}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{28}, int64_t{0}, int64_t{16}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-x"), int64_t{27}, int64_t{28}, int64_t{16}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-x"), int64_t{26}, int64_t{28}, int64_t{24}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("bcond"), "ne", ".La_thr_start_sg_ok"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("sub-i12"), int64_t{16}, int64_t{31}, int64_t{64}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{504}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("lbl"), ".La_thr_start_sg_ok"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("movz"), int64_t{29}, int64_t{0}, int64_t{0}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("blr"), int64_t{9}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_be_a64_tramp_load_regs(al_sym("d"), fprs, _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = xa_be_a64_tramp_load_regs(al_sym("x"), gprs, _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit_add_off_onto(
      int64_t{31},
      int64_t{31},
      int64_t{176},
      int64_t{17},
      _x_th_25
    );
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_26);
    return al_cons(al_list(al_sym("ret")), _x_th_27);
  }();
  return al_reverse(a1);
}

/// Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
[[nodiscard]] AlVal xa_be_a64_emit_darwin_main_sized(auto entry_fn_lbl, auto tgt_desc, auto nursery_bytes) {
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if ((!al_is_null(tgt_desc)) && al_truthy(xa_tgt_darwin_p(tgt_desc))) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target"));
    }
  }();
  const auto saved_regs = xa_append_fast(
    al_list(al_cons(int64_t{29}, int64_t{32}), al_cons(int64_t{30}, int64_t{40})),
    xa_be_a64_tramp_reg_pairs(int64_t{19}, int64_t{28}, int64_t{48}, nullptr)
  );
  const auto frame_sz = int64_t{128};
  const auto fail_lbl = ".Ldarwin_main_fail";
  const auto done_lbl = ".Ldarwin_main_done";
  const auto a0 = al_list(al_list(al_sym("lbl"), "main"));
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off_onto(
      int64_t{31},
      int64_t{31},
      al_fx_sub(int64_t{0}, frame_sz),
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_save_regs(al_sym("x"), saved_regs, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}), _x_th_3);
    return al_cons(al_list(al_sym("mov-rr"), int64_t{20}, int64_t{1}), _x_th_4);
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("bl"), "rt_pal_futex_table_init"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_2);
    return al_cons(al_list(al_sym("bcond"), "lt", fail_lbl), _x_th_3);
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64_onto(int64_t{1}, int64_t{131072}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{4098}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movn"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("bl"), "mmap"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("cmn-i"), int64_t{0}, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("bcond"), "eq", fail_lbl), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("mov-rr"), int64_t{28}, int64_t{0}), _x_th_10);
    return al_cons(al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}), _x_th_11);
  }();
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("bl"), "pthread_self"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{21}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{21}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bl"), "pthread_get_stackaddr_np"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("mov-rr"), int64_t{22}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{21}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("bl"), "pthread_get_stacksize_np"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("sub-r"), int64_t{22}, int64_t{22}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_add_off_onto(
      int64_t{22},
      int64_t{22},
      int64_t{65536},
      int64_t{17},
      _x_th_9
    );
    return xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{22},
      int64_t{28},
      int64_t{504},
      int64_t{17},
      _x_th_10
    );
  }();
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a4;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{19}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{1}, int64_t{20}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_imm64_onto(int64_t{2}, nursery_bytes, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bl"), "rt_init_main_tc"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit_add_off_onto(
      int64_t{29},
      int64_t{31},
      int64_t{16},
      int64_t{17},
      _x_th_11
    );
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{29}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("bl"), "rt_sigaction_ign_pipe"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("bl"), "xa_init_program"), _x_th_15);
    return al_cons(al_list(al_sym("bl"), "rt_freeze_const_globals"), _x_th_16);
  }();
  const auto a5b = al_if((al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})), [&]() { return al_cons(al_list(al_sym("bl"), entry_fn_lbl), a5); }, [&]() { return al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), a5); });
  const auto a5c = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a5b;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("sbfm"), int64_t{16}, int64_t{0}, int64_t{3}, int64_t{63}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("csel"), int64_t{0}, int64_t{16}, int64_t{17}, "eq"), _x_th_4);
    return al_cons(al_list(al_sym("b"), done_lbl), _x_th_5);
  }();
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a5c;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), fail_lbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("lbl"), done_lbl), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_tramp_load_regs(al_sym("x"), saved_regs, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_add_off_onto(int64_t{31}, int64_t{31}, frame_sz, int64_t{17}, _x_th_5);
    return al_cons(al_list(al_sym("ret")), _x_th_6);
  }();
  return al_reverse(a6);
}

/// Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
[[nodiscard]] AlVal xa_be_a64_emit_darwin_main(auto entry_fn_lbl, auto tgt_desc) {
  return xa_be_a64_emit_darwin_main_sized(entry_fn_lbl, tgt_desc, int64_t{4194304});
}

/// Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
[[nodiscard]] AlVal xa_be_a64_emit_linux_c_main(auto entry_fn_lbl, auto nursery_bytes) {
  const auto saved_regs = xa_append_fast(
    al_list(al_cons(int64_t{29}, int64_t{32}), al_cons(int64_t{30}, int64_t{40})),
    xa_be_a64_tramp_reg_pairs(int64_t{19}, int64_t{28}, int64_t{48}, nullptr)
  );
  const auto frame_sz = int64_t{128};
  const auto fail_lbl = ".La64_cmain_fail";
  const auto done_lbl = ".La64_cmain_done";
  const auto a0 = al_list(al_list(al_sym("lbl"), "main"));
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off_onto(
      int64_t{31},
      int64_t{31},
      al_fx_sub(int64_t{0}, frame_sz),
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_save_regs(al_sym("x"), saved_regs, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("mov-rr"), int64_t{19}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("mov-rr"), int64_t{20}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{2}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("bl"), "a64_detect_cpu_features"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_imm64_onto(int64_t{0}, int64_t{131072}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("bl"), "rt_pal_mmap_anon_raw"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("bcond"), "le", fail_lbl), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("mov-rr"), int64_t{28}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("bl"), "rt_pal_stack_limit_raw"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{0},
      int64_t{28},
      int64_t{504},
      int64_t{17},
      _x_th_14
    );
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{19}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("mov-rr"), int64_t{1}, int64_t{20}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_imm64_onto(int64_t{2}, nursery_bytes, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("bl"), "rt_init_main_tc"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{27},
      int64_t{28},
      int64_t{70016},
      int64_t{17},
      _x_th_19
    );
    [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{26},
      int64_t{28},
      int64_t{70024},
      int64_t{17},
      _x_th_20
    );
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit_add_off_onto(
      int64_t{29},
      int64_t{31},
      int64_t{16},
      int64_t{17},
      _x_th_25
    );
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{29}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("bl"), "xa_init_program"), _x_th_28);
    return al_cons(al_list(al_sym("bl"), "rt_freeze_const_globals"), _x_th_29);
  }();
  const auto a2 = al_if((al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})), [&]() { return al_cons(al_list(al_sym("bl"), entry_fn_lbl), a1); }, [&]() { return al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), a1); });
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("sbfm"), int64_t{16}, int64_t{0}, int64_t{3}, int64_t{63}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("csel"), int64_t{0}, int64_t{16}, int64_t{17}, "eq"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("b"), done_lbl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), fail_lbl), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), done_lbl), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_a64_tramp_load_regs(al_sym("x"), saved_regs, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_add_off_onto(int64_t{31}, int64_t{31}, frame_sz, int64_t{17}, _x_th_10);
    return al_cons(al_list(al_sym("ret")), _x_th_11);
  }();
  return al_reverse(a3);
}

/// Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
[[nodiscard]] AlVal xa_be_a64_compile_mod_par(auto funcs, auto fn_lbl_map, auto data_map, auto cmod0, auto fast_ra_p, auto check_p) {
  const auto nfuncs = xa_list_len(funcs);
  const auto cmod = al_if((nfuncs < int64_t{32}), [&]() { return cmod0; }, [&]() { return xa_cmod_prereg_quote_dm(data_map, cmod0); });
  if (nfuncs < int64_t{32}) {
    return xa_be_a64_compile_mod_loop_opts(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      nullptr
    );
  } else {
    const auto nworkers = int64_t{8};
    const auto q = al_div(nfuncs, nworkers);
    const auto r = al_mod(nfuncs, nworkers);
    const auto id0 = xa_cmod_xcmid(cmod);
    const auto id_step = int64_t{10000000};
    const auto tasks = xa_be_a64_par_split_tasks(
      funcs,
      int64_t{0},
      nworkers,
      q,
      r,
      id0,
      id_step,
      cmod,
      fn_lbl_map,
      data_map,
      fast_ra_p,
      check_p,
      nullptr
    );
    const auto res_vec = al_pmap(xa_be_a64_par_compile_chunk, tasks);
    const auto new_id = (id0 + ((nworkers + int64_t{1}) * id_step));
    return xa_be_a64_par_merge_res(
      res_vec,
      int64_t{0},
      nworkers,
      cmod,
      new_id,
      nullptr,
      xa_cmod_xcmsyms(cmod),
      xa_cmod_xcmsymord(cmod),
      xa_cmod_xcmstrs(cmod),
      xa_cmod_xcmstrord(cmod),
      xa_cmod_xcmbigs(cmod),
      xa_cmod_xcmbigord(cmod),
      xa_cmod_xcmquos(cmod),
      xa_cmod_xcmdata(cmod)
    );
  }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
[[nodiscard]] AlVal xa_be_a64_compile_fns_packed_loop_sv(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sst, auto sv_m) {
  return xa_be_a64_compile_fns_packed_loop_nhr(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sst,
    sv_m,
    nullptr
  );
}

/// `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
[[nodiscard]] AlVal xa_be_a64_compile_fns_packed_loop_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sst, auto sv_m, auto nhr) {
  if (al_is_null(funcs)) {
    return xa_air_ok(al_list(xa_be_a64_stream_finish_chunk(sst), cmod));
  } else {
    const auto res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      sv_m,
      nhr
    );
    if (al_truthy(xa_air_err_p(res))) {
      return res;
    } else {
      const auto payload = al_tail(res);
      const auto cmod1 = al_nth(int64_t{1}, payload);
      const auto fn_ir = xa_be_a64_qs_guard_fn_ir(al_nth(int64_t{0}, payload), cmod1, cmod);
      const auto sst1 = xa_be_a64_stream_add_fn_ir(fn_ir, int64_t{0}, sst);
      return xa_be_a64_compile_fns_packed_loop_nhr(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        cmod1,
        fast_ra_p,
        check_p,
        target,
        sst1,
        sv_m,
        nhr
      );
    }
  }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
[[nodiscard]] AlVal xa_be_a64_compile_fns_packed_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sst) {
  return xa_be_a64_compile_fns_packed_loop_sv(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sst,
    nullptr
  );
}

/// Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
[[nodiscard]] AlVal xa_be_a64_par_compile_packed_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto cmod = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto fast_ra_p = al_nth(int64_t{5}, task);
  const auto check_p = al_nth(int64_t{6}, task);
  const auto sv_m = al_if((xa_list_len(task) > int64_t{7}), [&]() { return al_nth(int64_t{7}, task); }, [&]() { return nullptr; });
  const auto nhr = al_if((xa_list_len(task) > int64_t{8}), [&]() { return al_nth(int64_t{8}, task); }, [&]() { return nullptr; });
  const auto m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
  return xa_be_a64_compile_fns_packed_loop_nhr(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    fast_ra_p,
    check_p,
    xa_air_ra_target_a64(),
    xa_be_a64_stream_new(int64_t{0}, nullptr),
    sv_m,
    nhr
  );
}

/// Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
[[nodiscard]] AlVal xa_be_a64_par_merge_packed_res(auto res_vec, auto idx, auto nchunks, auto cmod, auto new_id, auto chunks_rev, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  if (idx >= nchunks) {
    return xa_air_ok(
      al_list(
        al_reverse(chunks_rev),
        xa_be_a64_cmod_merge_final(
          cmod,
          new_id,
          syms,
          symord,
          strs,
          strord,
          bigs,
          bigord,
          quos,
          data
        )
      )
    );
  } else {
    const auto cr = al_at(res_vec, idx);
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      const auto pl = al_tail(cr);
      const auto ch = al_nth(int64_t{0}, pl);
      const auto cm = al_nth(int64_t{1}, pl);
      const auto csymord = xa_cmod_xcmsymord(cm);
      const auto cstrord = xa_cmod_xcmstrord(cm);
      const auto cbigord = xa_cmod_xcmbigord(cm);
      const auto cquos = xa_cmod_xcmquos(cm);
      const auto cdata = xa_cmod_xcmdata(cm);
      return xa_be_a64_par_merge_packed_res(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        nchunks,
        xa_dws_merge_dbg_cm(cmod, cm),
        new_id,
        al_cons(ch, chunks_rev),
        xa_be_a64_par_merge_intern(csymord, syms),
        xa_append_fast(csymord, symord),
        xa_be_a64_par_merge_intern(cstrord, strs),
        xa_append_fast(cstrord, strord),
        xa_be_a64_par_merge_intern(cbigord, bigs),
        xa_append_fast(cbigord, bigord),
        xa_append_fast(cquos, quos),
        xa_append_fast(cdata, data)
      );
    }
  }
}

/// Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
[[nodiscard]] AlVal xa_be_a64_compile_mod_packed_par(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p) {
  return xa_be_a64_compile_mod_packed_par_nhr(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    nullptr
  );
}

/// `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
[[nodiscard]] AlVal xa_be_a64_compile_mod_packed_par_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto nhr) {
  const auto nfuncs = xa_list_len(funcs);
  const auto sv_m = xa_be_a64_compute_sv_lbls(funcs, fn_lbl_map);
  if ((nfuncs < int64_t{32}) || (!al_is_null(xa_cmod_sandbox_p(cmod)))) {
    const auto r = xa_be_a64_compile_fns_packed_loop_nhr(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      xa_air_ra_target_a64(),
      xa_be_a64_stream_new(int64_t{0}, nullptr),
      sv_m,
      nhr
    );
    if (al_truthy(xa_air_err_p(r))) {
      return r;
    } else {
      return xa_air_ok(al_list(al_list(al_nth(int64_t{0}, al_tail(r))), al_nth(int64_t{1}, al_tail(r))));
    }
  } else {
    const auto nworkers = int64_t{8};
    const auto q = al_div(nfuncs, nworkers);
    const auto r = al_mod(nfuncs, nworkers);
    const auto id0 = xa_cmod_xcmid(cmod);
    const auto id_step = int64_t{10000000};
    const auto tasks = xa_be_a64_par_tasks_add_nhr(
      xa_be_a64_par_split_tasks_sv(
        funcs,
        int64_t{0},
        nworkers,
        q,
        r,
        id0,
        id_step,
        cmod,
        fn_lbl_map,
        data_map,
        fast_ra_p,
        check_p,
        sv_m,
        nullptr
      ),
      int64_t{0},
      nworkers,
      nhr
    );
    const auto res_vec = al_pmap(xa_be_a64_par_compile_packed_chunk, tasks);
    const auto new_id = (id0 + ((nworkers + int64_t{1}) * id_step));
    return xa_be_a64_par_merge_packed_res(
      res_vec,
      int64_t{0},
      nworkers,
      cmod,
      new_id,
      nullptr,
      xa_cmod_xcmsyms(cmod),
      xa_cmod_xcmsymord(cmod),
      xa_cmod_xcmstrs(cmod),
      xa_cmod_xcmstrord(cmod),
      xa_cmod_xcmbigs(cmod),
      xa_cmod_xcmbigord(cmod),
      xa_cmod_xcmquos(cmod),
      xa_cmod_xcmdata(cmod)
    );
  }
}

/// Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
/// below makes this prediction safe even if a future Alien-S construct is not recognized here.
// local
[[nodiscard]] AlVal xa_be_a64_rt_sv_body(auto xs, auto next, auto deps, auto fn_lbl_map) {
  if (al_is_null(xs)) {
    if (al_is_null(next)) {
      return al_cons(true, deps);
    } else {
      return xa_be_a64_rt_sv_body(al_head(next), al_tail(next), deps, fn_lbl_map);
    }
  } else if (!al_is_pair(al_head(xs))) {
    return xa_be_a64_rt_sv_body(al_tail(xs), next, deps, fn_lbl_map);
  } else {
    const auto f = al_head(xs);
    const auto op = al_head(f);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ret"))) {
      if (al_is_pair(al_tail(al_tail(f)))) {
        return nullptr;
      } else {
        return xa_be_a64_rt_sv_body(al_tail(xs), next, deps, fn_lbl_map);
      }
    } else if (al_equal(xar_case_k, al_sym("tailcall-clo"))) {
      return nullptr;
    } else if (al_equal(xar_case_k, al_sym("tailcall"))) {
      const auto nm = xa_air_rt_lbl_str(al_head(al_tail(f)));
      if (al_truthy(xa_air_rt_nogc_ext_p(nm))) {
        if (al_truthy(xa_be_a64_peep_rt_sv_p(nm))) {
          return xa_be_a64_rt_sv_body(al_tail(xs), next, deps, fn_lbl_map);
        } else {
          return nullptr;
        }
      } else {
        return xa_be_a64_rt_sv_body(
          al_tail(xs),
          next,
          al_cons(xa_be_a64_fn_lbl(nm, fn_lbl_map), deps),
          fn_lbl_map
        );
      }
    } else if (al_equal(xar_case_k, al_sym("impl"))) {
      return xa_be_a64_rt_sv_body(
        xa_air_rt_pick_impl(al_tail(f), "aarch64"),
        al_cons(al_tail(xs), next),
        deps,
        fn_lbl_map
      );
    } else {
      return xa_be_a64_rt_sv_body(f, al_cons(al_tail(xs), next), deps, fn_lbl_map);
    }
  }
}

/// Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
// local
[[nodiscard]] AlVal xa_be_a64_rt_sv_init(auto rforms, auto fn_lbl_map, auto sv_m, auto deps) {
  if (al_is_null(rforms)) {
    return xa_be_a64_sv_fixpoint(deps, sv_m);
  } else {
    const auto hdr = xa_air_rt_parse_routine_hdr(al_head(rforms));
    const auto nm = xa_be_a64_fn_lbl(al_head(hdr), fn_lbl_map);
    const auto r = xa_be_a64_rt_sv_body(al_nth(int64_t{4}, hdr), nullptr, nullptr, fn_lbl_map);
    if (al_is_null(r)) {
      return xa_be_a64_rt_sv_init(al_tail(rforms), fn_lbl_map, sv_m, deps);
    } else {
      return xa_be_a64_rt_sv_init(
        al_tail(rforms),
        fn_lbl_map,
        al_put(sv_m, nm, true),
        al_if(al_is_null(al_tail(r)), [&]() { return deps; }, [&]() { return al_cons(al_cons(nm, al_tail(r)), deps); })
      );
    }
  }
}

/// Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
// local
[[nodiscard]] AlVal xa_be_a64_rt_sv_matches_p(auto fns, auto fn_lbl_map, auto sv_m) {
  if (al_is_null(fns)) {
    return true;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nm = xa_be_a64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map);
    const auto r = xa_be_a64_sv_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), fn_lbl_map, nullptr);
    const auto ok = al_and(al_head(r), [&]() -> AlVal { return xa_be_a64_sv_deps_ok_p(al_tail(r), sv_m); });
    return al_and(
      al_equal((!al_is_null(ok)), al_has(sv_m, nm)),
      [&]() -> AlVal {
        return xa_be_a64_rt_sv_matches_p(al_tail(fns), fn_lbl_map, sv_m);
      }
    );
  }
}

/// Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
// local
[[nodiscard]] AlVal xa_be_a64_rr_rt_tasks(auto bmap, auto k, auto nworkers, auto id0, auto id_step, auto cmod, auto fn_lbl_map, auto data_map, auto fast_p, auto shared, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_a64_rr_rt_tasks(
      bmap,
      al_fx_add(k, int64_t{1}),
      nworkers,
      id0,
      id_step,
      cmod,
      fn_lbl_map,
      data_map,
      fast_p,
      shared,
      al_cons(al_list(
        (id0 + ((k + int64_t{1}) * id_step)),
        al_reverse(xa_sb_get_val(k, bmap)),
        cmod,
        fn_lbl_map,
        data_map,
        fast_p,
        nullptr,
        shared
      ), acc)
    );
  }
}

/// Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
// local
[[nodiscard]] AlVal xa_be_a64_full_rt_chunk(auto task) {
  const auto rt_lbls = al_nth(int64_t{3}, task);
  const auto shared = al_nth(int64_t{7}, task);
  const auto fns = xa_air_rt_lower_routines(al_nth(int64_t{1}, task), "aarch64", al_head(shared));
  const auto sv_m = al_tail(shared);
  const auto cm = xa_be_a64_cmod_chunk_init(al_nth(int64_t{2}, task), al_head(task));
  if (al_truthy(xa_be_a64_rt_sv_matches_p(fns, rt_lbls, sv_m))) {
    return xa_be_a64_compile_fns_packed_loop_sv(
      fns,
      rt_lbls,
      al_nth(int64_t{4}, task),
      cm,
      al_nth(int64_t{5}, task),
      nullptr,
      xa_air_ra_target_a64(),
      xa_be_a64_stream_new(int64_t{0}, nullptr),
      sv_m
    );
  } else {
    return nullptr;
  }
}

/// A prediction mismatch discards every packed worker result before linking.
// local
[[nodiscard]] AlVal xa_be_a64_full_rt_lowered_p(auto chunks, auto i, auto n) {
  return al_or(
    (i >= n),
    [&]() -> AlVal {
      return al_and(
        (!(al_is_null(al_at(chunks, i)))),
        [&]() -> AlVal {
          return xa_be_a64_full_rt_lowered_p(chunks, al_fx_add(i, int64_t{1}), n);
        }
      );
    }
  );
}

/// Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
[[nodiscard]] AlVal xa_be_a64_compile_full_rt_packed(auto rforms, auto sigs, auto fn_lbl_map, auto data_map, auto cmod) {
  const auto n = xa_list_len(rforms);
  const auto nworkers = ((n >= int64_t{120}) ? int64_t{8} : int64_t{4});
  const auto id0 = xa_cmod_xcmid(cmod);
  const auto id_step = int64_t{10000000};
  const auto sv_m = xa_be_a64_rt_sv_init(rforms, fn_lbl_map, AlMap{}, nullptr);
  if ((n < int64_t{48}) || (!al_is_null(xa_cmod_sandbox_p(cmod)))) {
    return xa_be_a64_compile_mod_packed_par(
      xa_air_rt_lower_routines(rforms, "aarch64", sigs),
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      nullptr
    );
  } else {
    const auto bmap = xa_air_rr_deal_loop(rforms, int64_t{0}, nworkers, AlMap{});
    const auto tasks = xa_be_a64_rr_rt_tasks(
      bmap,
      int64_t{0},
      nworkers,
      id0,
      id_step,
      cmod,
      fn_lbl_map,
      data_map,
      nullptr,
      al_cons(sigs, sv_m),
      nullptr
    );
    const auto res_vec = al_pmap(xa_be_a64_full_rt_chunk, tasks);
    const auto new_id = al_fx_add(id0, al_fx_mul(al_fx_add(nworkers, int64_t{1}), id_step));
    if (al_truthy(xa_be_a64_full_rt_lowered_p(res_vec, int64_t{0}, nworkers))) {
      return xa_be_a64_par_merge_packed_res(
        res_vec,
        int64_t{0},
        nworkers,
        cmod,
        new_id,
        nullptr,
        xa_cmod_xcmsyms(cmod),
        xa_cmod_xcmsymord(cmod),
        xa_cmod_xcmstrs(cmod),
        xa_cmod_xcmstrord(cmod),
        xa_cmod_xcmbigs(cmod),
        xa_cmod_xcmbigord(cmod),
        xa_cmod_xcmquos(cmod),
        xa_cmod_xcmdata(cmod)
      );
    } else {
      return xa_be_a64_compile_mod_packed_par(
        xa_air_rt_lower_routines(rforms, "aarch64", sigs),
        fn_lbl_map,
        data_map,
        cmod,
        nullptr,
        nullptr
      );
    }
  }
}

/// Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
[[nodiscard]] AlVal xa_be_a64_ast_sv_builtin_p(auto bn) {
  return (al_is_str(bn) &&
    (al_len(bn) >= int64_t{1}) &&
    (al_equal(bn, "+") ||
      al_equal(bn, "-") ||
      al_equal(bn, "*") ||
      al_equal(bn, "/") ||
      al_equal(bn, "mod") ||
      al_equal(bn, "fx+") ||
      al_equal(bn, "fx-") ||
      al_equal(bn, "fx*") ||
      al_equal(bn, "fx/") ||
      al_equal(bn, "fxmod") ||
      al_equal(bn, "fxand") ||
      al_equal(bn, "fxor") ||
      al_equal(bn, "fxxor") ||
      al_equal(bn, "fxshl") ||
      al_equal(bn, "fxshr") ||
      al_equal(bn, "fx=") ||
      al_equal(bn, "fx<") ||
      al_equal(bn, "fx<=") ||
      al_equal(bn, "fx>") ||
      al_equal(bn, "fx>=") ||
      al_equal(bn, "=") ||
      al_equal(bn, "<") ||
      al_equal(bn, "<=") ||
      al_equal(bn, ">") ||
      al_equal(bn, ">=") ||
      al_equal(bn, "eq") ||
      al_equal(bn, "equal") ||
      al_equal(bn, "null") ||
      al_equal(bn, "not") ||
      al_equal(bn, "pairp") ||
      al_equal(bn, "symbolp") ||
      al_equal(bn, "stringp") ||
      al_equal(bn, "numberp") ||
      al_equal(bn, "f64p") ||
      al_equal(bn, "vecp") ||
      al_equal(bn, "mapp") ||
      al_equal(bn, "car") ||
      al_equal(bn, "cdr") ||
      al_equal(bn, "cadr") ||
      al_equal(bn, "cddr") ||
      al_equal(bn, "caar") ||
      al_equal(bn, "cdar") ||
      al_equal(bn, "cons") ||
      al_equal(bn, "list") ||
      al_equal(bn, "vec") ||
      al_equal(bn, "len") ||
      al_equal(bn, "length") ||
      al_equal(bn, "at") ||
      al_equal(bn, "put") ||
      al_equal(bn, "get") ||
      al_equal(bn, "get-or") ||
      al_equal(bn, "has") ||
      al_equal(bn, "del") ||
      al_equal(bn, "cat") ||
      al_equal(bn, "sub") ||
      al_equal(bn, "byte") ||
      al_equal(bn, "char-code") ||
      al_equal(bn, "char-code-at") ||
      al_equal(bn, "substring") ||
      al_equal(bn, "reverse") ||
      al_equal(bn, "string-append") ||
      al_equal(bn, "string-downcase") ||
      al_equal(bn, "bytes-concat") ||
      al_equal(bn, "bytes-skip-ws") ||
      al_equal(bn, "bytes-scan-atom") ||
      al_equal(bn, "bytes-find-byte") ||
      al_equal(bn, "bytes-find-html-special") ||
      al_equal(bn, "str-range-to-sym") ||
      al_equal(bn, "str-range-to-str") ||
      al_equal(bn, "slice") ||
      al_equal(bn, "vec-ref") ||
      al_equal(bn, "vec-len") ||
      al_equal(bn, "map") ||
      al_equal(bn, "make-map") ||
      al_equal(bn, "map-get") ||
      al_equal(bn, "map-put") ||
      al_equal(bn, "map-get-or") ||
      al_equal(bn, "map-has") ||
      al_equal(bn, "map-del") ||
      al_equal(bn, "map-keys") ||
      al_equal(bn, "map-len") ||
      al_equal(bn, "int") ||
      al_equal(bn, "str") ||
      al_equal(bn, "sym") ||
      al_equal(bn, "format-sexp") ||
      al_equal(bn, "string-to-symbol") ||
      al_equal(bn, "symbol-to-string") ||
      al_equal(bn, "string-to-number") ||
      al_equal(bn, "number-to-string") ||
      al_equal(bn, "error") ||
      al_equal(bn, "string-ref") ||
      al_equal(bn, "append") ||
      al_equal(bn, "assoc") ||
      al_equal(bn, "nth") ||
      al_equal(bn, "elt") ||
      al_equal(bn, "member")));
}

/// Push tail expression of every `cond` clause onto the AST single-value scan stack.
[[nodiscard]] AlVal xa_be_a64_ast_sv_push_cond(auto cls, auto env, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl))) {
      const auto tl = al_if(al_is_pair(al_tail(cl)), [&]() { return al_head(al_reverse(al_tail(cl))); }, [&]() { return al_head(cl); });
      return xa_be_a64_ast_sv_push_cond(al_tail(cls), env, al_cons(al_cons(tl, env), stk));
    } else {
      return xa_be_a64_ast_sv_push_cond(al_tail(cls), env, stk);
    }
  }
}

/// Push tail expression of every `case` clause onto the AST single-value scan stack.
[[nodiscard]] AlVal xa_be_a64_ast_sv_push_case(auto cls, auto env, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xa_be_a64_ast_sv_push_case(
        al_tail(cls),
        env,
        al_cons(al_cons(al_head(al_reverse(al_tail(cl))), env), stk)
      );
    } else {
      return xa_be_a64_ast_sv_push_case(al_tail(cls), env, stk);
    }
  }
}

/// Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
[[nodiscard]] AlVal xa_be_a64_ast_sv_push_all(auto es, auto env, auto stk) {
  if (al_is_null(es)) {
    return stk;
  } else {
    return xa_be_a64_ast_sv_push_all(al_tail(es), env, al_cons(al_cons(al_head(es), env), stk));
  }
}

/// Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
[[nodiscard]] AlVal xa_be_a64_ast_sv_expr_loop(auto stk, auto fn_sigs, auto fn_lbl_map, auto deps) {
  if (al_is_null(stk)) {
    return al_cons(true, deps);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto env = al_tail(it);
    if ((!al_is_pair(e)) || (!al_truthy(xa_air_proper_list_p(e)))) {
      return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
    } else if (!al_is_sym(al_head(e))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto hn0 = al_str(al_head(e));
      const auto is_ali = xa_bi_alias_p(hn0);
      const auto hn = al_if(al_truthy(is_ali), [&]() { return xa_bi_name(hn0); }, [&]() { return hn0; });
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p")) {
        return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
      } else if (al_equal(hn, "values")) {
        if (xa_list_len(args) == int64_t{1}) {
          return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(hn, "__xa_uniq")) {
        return xa_be_a64_ast_sv_expr_loop(
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), env), rem); }, [&]() { return rem; }),
          fn_sigs,
          fn_lbl_map,
          deps
        );
      } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "and")) {
        return xa_be_a64_ast_sv_expr_loop(
          al_if(al_is_null(args), [&]() { return rem; }, [&]() { return al_cons(al_cons(al_head(al_reverse(args)), env), rem); }),
          fn_sigs,
          fn_lbl_map,
          deps
        );
      } else if (al_equal(hn, "or")) {
        return xa_be_a64_ast_sv_expr_loop(
          xa_be_a64_ast_sv_push_all(args, env, rem),
          fn_sigs,
          fn_lbl_map,
          deps
        );
      } else if (al_equal(hn, "if")) {
        if (al_is_null(al_tail(args))) {
          return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
        } else {
          const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), env), rem);
          const auto s2 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, args), env), s1); }, [&]() { return s1; });
          return xa_be_a64_ast_sv_expr_loop(s2, fn_sigs, fn_lbl_map, deps);
        }
      } else if (al_equal(hn, "cond")) {
        return xa_be_a64_ast_sv_expr_loop(
          xa_be_a64_ast_sv_push_cond(args, env, rem),
          fn_sigs,
          fn_lbl_map,
          deps
        );
      } else if (al_equal(hn, "case")) {
        if (al_is_null(args)) {
          return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
        } else {
          return xa_be_a64_ast_sv_expr_loop(
            xa_be_a64_ast_sv_push_case(al_tail(args), env, rem),
            fn_sigs,
            fn_lbl_map,
            deps
          );
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto nenv = xa_air_l_bind_let_names(al_head(args), env);
          const auto bdy = al_tail(args);
          return xa_be_a64_ast_sv_expr_loop(
            al_if(al_is_null(bdy), [&]() { return rem; }, [&]() { return al_cons(al_cons(al_head(al_reverse(bdy)), nenv), rem); }),
            fn_sigs,
            fn_lbl_map,
            deps
          );
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto nenv = xa_air_l_bind_sym_names(al_head(args), env);
          const auto bdy = al_tail(al_tail(args));
          return xa_be_a64_ast_sv_expr_loop(
            al_if(al_is_null(bdy), [&]() { return rem; }, [&]() { return al_cons(al_cons(al_head(al_reverse(bdy)), nenv), rem); }),
            fn_sigs,
            fn_lbl_map,
            deps
          );
        }
      } else if (al_equal(hn, "apply")) {
        if (al_is_pair(args) &&
          al_is_sym(al_head(args)) &&
          al_truthy([&]() -> AlVal {
            const auto an0 = al_str(al_head(args));
            const auto a_ali = xa_bi_alias_p(an0);
            const auto an = al_if(al_truthy(a_ali), [&]() { return xa_bi_name(an0); }, [&]() { return an0; });
            return al_and(
              al_or(a_ali, [&]() -> AlVal { return (!(al_truthy(xa_sb_has_p(an0, env)))); }),
              [&]() -> AlVal {
                return (al_equal(an, "+") ||
                  al_equal(an, "*") ||
                  al_equal(an, "list") ||
                  al_equal(an, "vec") ||
                  al_equal(an, "append") ||
                  al_equal(an, "string-append"));
              }
            );
          }())) {
          return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "->>")) {
        return al_cons(nullptr, nullptr);
      } else if (al_truthy(is_ali)) {
        if (al_truthy(xa_be_a64_ast_sv_builtin_p(hn))) {
          return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_truthy(xa_sb_has_p(hn, env))) {
        return al_cons(nullptr, nullptr);
      } else if (al_truthy(xa_sb_has_p(hn, fn_sigs))) {
        return xa_be_a64_ast_sv_expr_loop(
          rem,
          fn_sigs,
          fn_lbl_map,
          al_cons(xa_be_a64_fn_lbl(hn, fn_lbl_map), deps)
        );
      } else if (al_truthy(xa_be_a64_ast_sv_builtin_p(hn))) {
        return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps);
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  }
}

/// Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
[[nodiscard]] AlVal xa_be_a64_ast_sv_init(auto defs, auto fn_sigs, auto fn_lbl_map, auto sv_m, auto deps) {
  if (al_is_null(defs)) {
    return al_cons(sv_m, deps);
  } else {
    const auto d = al_head(defs);
    const auto fname = al_nth(int64_t{0}, d);
    const auto sig = xa_sb_get_val(fname, fn_sigs);
    const auto body = al_nth(int64_t{4}, d);
    const auto is_main = al_nth(int64_t{5}, d);
    if ((!al_truthy(is_main)) &&
      (!al_is_null(sig)) &&
      (!(al_nth(int64_t{1}, sig) > int64_t{1})) &&
      al_is_pair(body)) {
      const auto flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
      const auto env0 = xa_air_l_seed_param_names_set(al_nth(int64_t{9}, d), AlMap{});
      const auto sr = xa_be_a64_ast_sv_expr_loop(
        al_list(al_cons(al_head(al_reverse(body)), env0)),
        fn_sigs,
        fn_lbl_map,
        nullptr
      );
      if (al_truthy(al_head(sr))) {
        return xa_be_a64_ast_sv_init(
          al_tail(defs),
          fn_sigs,
          fn_lbl_map,
          al_put(sv_m, flbl, true),
          al_if(al_is_null(al_tail(sr)), [&]() { return deps; }, [&]() { return al_cons(al_cons(flbl, al_tail(sr)), deps); })
        );
      } else {
        return xa_be_a64_ast_sv_init(al_tail(defs), fn_sigs, fn_lbl_map, sv_m, deps);
      }
    } else {
      return xa_be_a64_ast_sv_init(al_tail(defs), fn_sigs, fn_lbl_map, sv_m, deps);
    }
  }
}

/// Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
/// for the fused parallel AArch64 pipeline (`>=64` defs).
[[nodiscard]] AlVal xa_be_a64_compute_ast_sv_lbls(auto defs, auto fn_sigs, auto fn_lbl_map) {
  const auto ir = xa_be_a64_ast_sv_init(defs, fn_sigs, fn_lbl_map, AlMap{}, nullptr);
  if (al_is_null(al_tail(ir))) {
    return al_head(ir);
  } else {
    return xa_be_a64_sv_fixpoint(al_tail(ir), al_head(ir));
  }
}

/// Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
/// for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
[[nodiscard]] AlVal xa_be_a64_split_fused_chunks_loop(auto items, auto k, auto nworkers, auto q, auto r, auto id0, auto cmodp, auto fn_sigs, auto fn_lbl_map0, auto top_fn, auto prof, auto sv_m, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ck = (q + ((k < r) ? int64_t{1} : int64_t{0}));
    const auto pr = xa_be_a64_par_take_drop(items, ck, nullptr);
    const auto task = al_list(
      k,
      (id0 + ((k + int64_t{1}) * int64_t{10000000})),
      ((k + int64_t{1}) * int64_t{1000000}),
      al_head(pr),
      cmodp,
      fn_sigs,
      fn_lbl_map0,
      top_fn,
      prof,
      sv_m
    );
    return xa_be_a64_split_fused_chunks_loop(
      al_tail(pr),
      (k + int64_t{1}),
      nworkers,
      q,
      r,
      id0,
      cmodp,
      fn_sigs,
      fn_lbl_map0,
      top_fn,
      prof,
      sv_m,
      al_cons(task, acc)
    );
  }
}

/// Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
[[nodiscard]] AlVal xa_be_a64_dedup_refs_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(seen, acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_str(x) && (!(al_has(seen, x)))) {
      return xa_be_a64_dedup_refs_loop(al_tail(xs), al_put(seen, x, true), al_cons(x, acc));
    } else {
      return xa_be_a64_dedup_refs_loop(al_tail(xs), seen, acc);
    }
  }
}

/// Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
/// scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
[[nodiscard]] AlVal xa_be_a64_par_fused_chunk_loop(auto hfuncs, auto data_kinds, auto funs, auto top_fn, auto prof, auto sv_m, auto fn_lbl_map, auto data_map, auto bclo_tbl, auto mod, auto sst, auto target, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc) {
  if (al_is_null(hfuncs)) {
    return al_list(mod, sst, jit_p, bclo_seen, bclo_acc, rt_acc);
  } else {
    const auto afn1 = xa_air_opt_h_fn_dk(al_head(hfuncs), data_kinds);
    const auto afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds);
    const auto afn3 = xa_air_opt_l_fn(afn2);
    const auto afn4 = al_if(al_is_null(prof), [&]() { return afn3; }, [&]() { return xa_air_attach_prof_fid_one(afn3, funs, top_fn); });
    const auto blks = xa_air_fn_blocks(afn4);
    const auto nb = xa_air_v_nblks(blks);
    const auto fn_refs = al_if(al_truthy(jit_p), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_blks(blks, int64_t{0}, nb, nullptr); });
    const auto br = al_if(al_truthy(jit_p), [&]() { return al_cons(bclo_seen, bclo_acc); }, [&]() { return xa_air_rt_collect_blks_bclos(blks, int64_t{0}, nb, bclo_tbl, bclo_seen, bclo_acc); });
    const auto nb_seen = al_head(br);
    const auto nb_acc = al_tail(br);
    const auto jit1 = al_or(
      jit_p,
      [&]() -> AlVal {
        return al_or(
          xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn4)),
          [&]() -> AlVal {
            return al_or(
              xa_air_m4b_any_full_runtime_ref_p(fn_refs),
              [&]() -> AlVal {
                return al_and(
                  (!(al_eq(nb_acc, bclo_acc))),
                  [&]() -> AlVal {
                    return xa_air_m4b_any_full_runtime_ref_p(nb_acc);
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto rr = al_if(al_truthy(jit1), [&]() { return al_cons(rt_seen, rt_acc); }, [&]() { return xa_be_a64_dedup_refs_loop(fn_refs, rt_seen, rt_acc); });
    const auto res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
      afn4,
      fn_lbl_map,
      data_map,
      mod,
      nullptr,
      nullptr,
      target,
      sv_m,
      al_sym("local")
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto new_mod = al_nth(int64_t{1}, payload);
      const auto fn_ir = xa_be_a64_qs_guard_fn_ir(al_nth(int64_t{0}, payload), new_mod, mod);
      const auto nsst = xa_be_a64_stream_add_fn_ir(fn_ir, int64_t{0}, sst);
      return xa_be_a64_par_fused_chunk_loop(
        al_tail(hfuncs),
        data_kinds,
        funs,
        top_fn,
        prof,
        sv_m,
        fn_lbl_map,
        data_map,
        bclo_tbl,
        xa_be_a64_cmod_reset_code(new_mod),
        nsst,
        target,
        jit1,
        nb_seen,
        nb_acc,
        al_head(rr),
        al_tail(rr)
      );
    }
  }
}

/// Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
/// and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
[[nodiscard]] AlVal xa_be_a64_par_fused_chunk(auto task) {
  const auto k = al_nth(int64_t{0}, task);
  const auto base_id = al_nth(int64_t{1}, task);
  const auto base_did = al_nth(int64_t{2}, task);
  const auto chunk_defs = al_nth(int64_t{3}, task);
  const auto cmodp = al_nth(int64_t{4}, task);
  const auto fn_sigs = al_nth(int64_t{5}, task);
  const auto fn_lbl_map0 = al_nth(int64_t{6}, task);
  const auto top_fn = al_nth(int64_t{7}, task);
  const auto prof = al_nth(int64_t{8}, task);
  const auto sv_m = al_if((xa_list_len(task) > int64_t{9}), [&]() { return al_nth(int64_t{9}, task); }, [&]() { return nullptr; });
  const auto st0 = xa_air_l_mk_st(fn_sigs, AlMap{}, nullptr, base_did);
  const auto st0a = xa_air_l_st_set_opts(st0, true, nullptr, nullptr, top_fn);
  const auto lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, nullptr);
  if (al_truthy(xa_air_err_p(lr))) {
    throw std::runtime_error(al_str(al_tail(lr)));
  } else {
    const auto hfuncs = al_head(al_tail(lr));
    const auto chunk_data = al_tail(al_tail(lr));
    const auto data_map = xa_air_build_data_map_loop(chunk_data, AlMap{});
    const auto data_kinds = xa_air_h2l_build_data_kinds(chunk_data, AlMap{});
    const auto objpfx = al_cat("_c", al_cat(al_str(k), "_"));
    const auto fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs, fn_lbl_map0, objpfx, int64_t{0});
    const auto m0a = xa_be_a64_cmod_chunk_init(cmodp, base_id);
    const auto m0 = xa_be_a64_cmod_set_data(
      m0a,
      xa_air_emit_lam_clos_loop(hfuncs, fn_lbl_map, top_fn, fn_lbl_map0, xa_cmod_xcmdata(m0a))
    );
    const auto bclo_tbl = xa_air_rt_bclo_table();
    const auto target = xa_air_ra_target_a64();
    const auto res = xa_be_a64_par_fused_chunk_loop(
      hfuncs,
      data_kinds,
      xa_cmod_xcmfuns(m0),
      top_fn,
      prof,
      sv_m,
      fn_lbl_map,
      data_map,
      bclo_tbl,
      m0,
      xa_be_a64_stream_new(int64_t{0}, nullptr),
      target,
      nullptr,
      AlMap{},
      nullptr,
      AlMap{},
      nullptr
    );
    const auto mf = al_nth(int64_t{0}, res);
    const auto csst = al_nth(int64_t{1}, res);
    const auto jit0 = al_nth(int64_t{2}, res);
    const auto bseen0 = al_nth(int64_t{3}, res);
    const auto bacc0 = al_nth(int64_t{4}, res);
    const auto rt_refs = al_nth(int64_t{5}, res);
    const auto chunk = xa_be_a64_stream_finish_chunk(csst);
    const auto b1 = al_if(al_truthy(jit0), [&]() { return al_cons(bseen0, bacc0); }, [&]() { return xa_air_rt_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0); });
    const auto b2 = al_if(al_truthy(jit0), [&]() { return b1; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(mf), bclo_tbl, al_head(b1), al_tail(b1)); });
    const auto b3 = al_if(al_truthy(jit0), [&]() { return b2; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(mf), bclo_tbl, al_head(b2), al_tail(b2)); });
    const auto bclo_refs = al_if(al_truthy(jit0), [&]() { return nullptr; }, [&]() { return al_reverse(al_tail(b3)); });
    const auto uses_jit_p = al_or(jit0, [&]() -> AlVal { return xa_air_m4b_any_full_runtime_ref_p(bclo_refs); });
    const auto u_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return rt_refs; });
    return xa_air_ok(al_list(chunk, mf, u_refs, bclo_refs, uses_jit_p));
  }
}

/// Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
[[nodiscard]] AlVal xa_be_a64_par_merge_fused_res(auto res_vec, auto idx, auto nchunks, auto cmod, auto new_id, auto chunks_rev, auto urefs_rev, auto bclo_refs, auto uses_jit_p, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  if (idx >= nchunks) {
    return xa_air_ok(
      al_list(
        al_reverse(chunks_rev),
        xa_be_a64_cmod_merge_final(
          cmod,
          new_id,
          syms,
          symord,
          strs,
          strord,
          bigs,
          bigord,
          quos,
          data
        ),
        al_reverse(urefs_rev),
        bclo_refs,
        uses_jit_p
      )
    );
  } else {
    const auto cr = al_at(res_vec, idx);
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      const auto pl = al_tail(cr);
      const auto ch = al_nth(int64_t{0}, pl);
      const auto cm = al_nth(int64_t{1}, pl);
      const auto curefs = al_nth(int64_t{2}, pl);
      const auto cbclos = al_nth(int64_t{3}, pl);
      const auto cjit = al_nth(int64_t{4}, pl);
      const auto csymord = xa_cmod_xcmsymord(cm);
      const auto cstrord = xa_cmod_xcmstrord(cm);
      const auto cbigord = xa_cmod_xcmbigord(cm);
      const auto cquos = xa_cmod_xcmquos(cm);
      const auto cdata = xa_cmod_xcmdata(cm);
      return xa_be_a64_par_merge_fused_res(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        nchunks,
        xa_dws_merge_dbg_cm(cmod, cm),
        new_id,
        al_cons(ch, chunks_rev),
        xa_rev_prepend(curefs, urefs_rev),
        xa_be_a64_merge_bclos(bclo_refs, cbclos),
        al_or(uses_jit_p, [&]() -> AlVal { return cjit; }),
        xa_be_a64_par_merge_intern(csymord, syms),
        xa_append_fast(csymord, symord),
        xa_be_a64_par_merge_intern(cstrord, strs),
        xa_append_fast(cstrord, strord),
        xa_be_a64_par_merge_intern(cbigord, bigs),
        xa_append_fast(cbigord, bigord),
        xa_append_fast(cquos, quos),
        xa_append_fast(cdata, data)
      );
    }
  }
}

/// Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
[[nodiscard]] AlVal xa_be_a64_compile_mod_par_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p, auto verify_p, auto check_p) {
  const auto vres = al_if(al_truthy(verify_p), [&]() { return xa_air_verify_mod_opts(air_l_mod, allow_priv_p); }, [&]() { return al_list(true, nullptr); });
  if (al_is_null(al_nth(int64_t{0}, vres))) {
    return xa_air_err(al_cat("AIR module verification failed: ", xa_be_a64_join_errs(al_nth(int64_t{1}, vres))));
  } else {
    const auto dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), AlMap{});
    return xa_be_a64_compile_mod_par(
      xa_air_mod_funcs(air_l_mod),
      fn_lbl_map,
      dm,
      cmod,
      fast_ra_p,
      check_p
    );
  }
}

/// Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
[[nodiscard]] AlVal xa_be_a64_compile_mod_full_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p, auto verify_p, auto check_p) {
  const auto vres = al_if(al_truthy(verify_p), [&]() { return xa_air_verify_mod_opts(air_l_mod, allow_priv_p); }, [&]() { return al_list(true, nullptr); });
  if (al_is_null(al_nth(int64_t{0}, vres))) {
    return xa_air_err(al_cat("AIR module verification failed: ", xa_be_a64_join_errs(al_nth(int64_t{1}, vres))));
  } else {
    const auto dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), AlMap{});
    return xa_be_a64_compile_mod_loop_opts(
      xa_air_mod_funcs(air_l_mod),
      fn_lbl_map,
      dm,
      cmod,
      fast_ra_p,
      check_p,
      nullptr
    );
  }
}

/// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
[[nodiscard]] AlVal xa_be_a64_compile_mod_opts(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p, auto allow_priv_p) {
  return xa_be_a64_compile_mod_full_opts(
    air_l_mod,
    fn_lbl_map,
    cmod,
    fast_ra_p,
    allow_priv_p,
    true,
    true
  );
}

/// Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
[[nodiscard]] AlVal xa_be_a64_compile_mod(auto air_l_mod, auto fn_lbl_map, auto cmod, auto fast_ra_p) {
  return xa_be_a64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, nullptr);
}

