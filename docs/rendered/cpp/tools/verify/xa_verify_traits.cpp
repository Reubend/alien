// [Alien pure view (cpp) | 229 fns, 0 structs | 0 effectful]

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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xan_t9c_type_exprs_p(auto xs);
[[nodiscard]] AlVal xan_t9c_sop_vfields(auto vstr, auto fs, auto acc);
[[nodiscard]] AlVal xan_t9c_parse_method_sig(auto spec, auto tvlc, auto tname, auto mts, auto ctx);
[[nodiscard]] AlVal xan_t9c_super_list(auto trlcs, auto traits, auto acc, auto fuel);
[[nodiscard]] AlVal xan_t9c_split_impl_tail(auto tail, auto acc, auto ctx);
[[nodiscard]] AlVal xan_t9c_ty_depth_list(auto xs, auto acc);
[[nodiscard]] AlVal xan_t9c_demand_add_list(auto xs, auto acc);
[[nodiscard]] AlVal xan_t9c_container_ty_p(auto e);
[[nodiscard]] AlVal xan_t9c_parse_ghdr(auto ps, auto traits, auto gname, auto seen, auto tvs, auto trs, auto eps);
[[nodiscard]] AlVal xan_t9c_add_sig(auto f, auto smap, auto mts);
[[nodiscard]] AlVal xan_t9c_subst_ty(auto ty, auto tymap);
[[nodiscard]] AlVal xan_t9c_subst_ty_list(auto tys, auto tymap, auto acc);
[[nodiscard]] AlVal xan_t9c_subst_params(auto ps, auto tymap, auto acc, auto mts);
[[nodiscard]] AlVal xan_t9c_subst_body(auto e, auto tymap, auto mts);
[[nodiscard]] AlVal xan_t9c_subst_body_list(auto es, auto tymap, auto acc, auto mts);
[[nodiscard]] AlVal xan_t9c_subst_tail(auto tail, auto tymap, auto tvs, auto mts);
[[nodiscard]] AlVal xan_t9c_member_lc_p(auto x, auto xs);
[[nodiscard]] AlVal xan_t9c_typeof(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_ftypeof(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_ftypeof_call(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_sig_ret(auto sig, auto args, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_ty_tvs(auto ty, auto tvs, auto acc);
[[nodiscard]] AlVal xan_t9c_ty_tvs_list(auto xs, auto tvs, auto acc);
[[nodiscard]] AlVal xan_t9c_unify_ty(auto pty, auto aty, auto tvs, auto bm);
[[nodiscard]] AlVal xan_t9c_unify_ty_list(auto ps, auto as, auto tvs, auto bm);
[[nodiscard]] AlVal xan_t9c_unify_params(auto ps, auto args, auto tvs, auto bm, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_param_type(auto p);
[[nodiscard]] AlVal xan_t9c_has_all_impls(auto tr_list, auto tylc, auto implset);
[[nodiscard]] AlVal xan_t9c_solve(auto g, auto args, auto env, auto gt);
[[nodiscard]] AlVal xan_t9c_tvs_of(auto e, auto tvenv, auto gt);
[[nodiscard]] AlVal xan_t9c_poly_scalar_builtin_p(auto hlc);
[[nodiscard]] AlVal xan_t9c_check_recv_args(auto ps, auto args, auto tvlc, auto rty, auto trlc, auto env, auto tvenv, auto cmap, auto gt, auto what);
[[nodiscard]] AlVal xan_t9c_rw(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx);
[[nodiscard]] AlVal xan_t9c_emit_impl(auto ms, auto trlc, auto tylc, auto implmeth, auto gt, auto acc);
[[nodiscard]] AlVal xan_t9c_mask_gt(auto gt, auto hdr);
[[nodiscard]] AlVal xan_t9c_tuple_count(auto trs, auto impltypes, auto acc, auto cap);
[[nodiscard]] AlVal xan_t9c_pick_traits(auto forms, auto want, auto acc);
[[nodiscard]] AlVal xan_t9c_rmap_sops(auto keys, auto sops, auto rmap);
[[nodiscard]] AlVal xan_prepare_forms_1(auto raw_forms0);

/// Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table.
[[nodiscard]] AlVal xan_t9c_lc(auto x) {
  return al_string_downcase(al_str(x));
}

/// Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
/// container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
/// impl and can never collide with a declared name (a declared name holds no parenthesis).
[[nodiscard]] AlVal xan_t9c_ty_key(auto ty) {
  const auto c = xan_canon_prim_type_expr(ty);
  if (al_is_sym(c)) {
    return xan_t9c_lc(c);
  } else {
    return al_string_downcase(al_format_sexp(c));
  }
}

/// Membership of a type in a list of types, compared by canonical key so container types compare structurally.
[[nodiscard]] AlVal xan_t9c_ty_mem_p(auto ty, auto tys) {
  if (al_is_null(tys)) {
    return nullptr;
  } else if (al_equal(xan_t9c_ty_key(ty), xan_t9c_ty_key(al_head(tys)))) {
    return true;
  } else {
    return xan_t9c_ty_mem_p(ty, al_tail(tys));
  }
}

/// The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
/// unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
[[nodiscard]] AlVal xan_t9c_scalar_type_p(auto s) {
  return (al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "bool") || al_equal(s, "str"));
}

/// Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
/// the modelled scalars plus the declared pure struct and data types collected in `mts`.
[[nodiscard]] AlVal xan_t9c_modeled_type_p(auto ty, auto mts) {
  return al_and(
    xan_name_sym_p(ty),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = xan_t9c_ty_key(ty);
        return al_or(xan_t9c_scalar_type_p(s), [&]() -> AlVal { return al_has(mts, s); });
      }();
    }
  );
}

/// A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
/// else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
[[nodiscard]] AlVal xan_t9c_type_expr_p(auto ty) {
  if (al_truthy(xan_name_sym_p(ty))) {
    return ((!al_truthy(xan_sym_bang_p(ty))) && (!al_truthy(xan_has_slash_p(al_str(ty)))));
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    return xan_t9c_type_exprs_p(ty);
  } else {
    return nullptr;
  }
}

/// Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`.
[[nodiscard]] AlVal xan_t9c_type_exprs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_int(al_head(xs))) {
    return xan_t9c_type_exprs_p(al_tail(xs));
  } else if (!al_truthy(xan_t9c_type_expr_p(al_head(xs)))) {
    return nullptr;
  } else {
    return xan_t9c_type_exprs_p(al_tail(xs));
  }
}

/// Canonical head of a container type expression, or the empty string for anything else.
[[nodiscard]] AlVal xan_t9c_ty_head(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    return xan_t9c_lc(al_head(ty));
  } else {
    return "";
  }
}

/// Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
/// This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
[[nodiscard]] AlVal xan_t9c_car_ty(auto ty) {
  const auto h = xan_t9c_ty_head(ty);
  const auto n = xan_proper_list_len(ty);
  if ((n == int64_t{2}) && (al_equal(h, "list") || al_equal(h, "pvec"))) {
    return al_nth(int64_t{1}, ty);
  } else if ((n == int64_t{3}) && al_equal(h, "pair")) {
    return al_nth(int64_t{1}, ty);
  } else {
    return nullptr;
  }
}

/// Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component.
[[nodiscard]] AlVal xan_t9c_cdr_ty(auto ty) {
  const auto h = xan_t9c_ty_head(ty);
  const auto n = xan_proper_list_len(ty);
  if ((n == int64_t{2}) && al_equal(h, "list")) {
    return ty;
  } else if ((n == int64_t{3}) && al_equal(h, "pair")) {
    return al_nth(int64_t{2}, ty);
  } else {
    return nullptr;
  }
}

/// Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`.
[[nodiscard]] AlVal xan_t9c_vec_elem_ty(auto ty) {
  const auto h = xan_t9c_ty_head(ty);
  const auto n = xan_proper_list_len(ty);
  if ((n == int64_t{2}) && (al_equal(h, "vec") || al_equal(h, "pvec"))) {
    return al_nth(int64_t{1}, ty);
  } else if ((n == int64_t{3}) && al_equal(h, "vec") && al_is_int(al_nth(int64_t{2}, ty))) {
    return al_nth(int64_t{1}, ty);
  } else {
    return nullptr;
  }
}

/// A type the receiver environment may carry: a modelled type, or a container of modelled types whose
/// elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
[[nodiscard]] AlVal xan_t9c_env_type_p(auto ty, auto mts) {
  if (al_truthy(xan_t9c_modeled_type_p(ty, mts))) {
    return true;
  } else if (!al_is_pair(ty)) {
    return nullptr;
  } else {
    const auto h = xan_t9c_ty_head(ty);
    const auto n = xan_proper_list_len(ty);
    if ((n == int64_t{2}) && (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec"))) {
      return xan_t9c_env_type_p(al_nth(int64_t{1}, ty), mts);
    } else if ((n == int64_t{3}) && al_equal(h, "vec") && al_is_int(al_nth(int64_t{2}, ty))) {
      return xan_t9c_env_type_p(al_nth(int64_t{1}, ty), mts);
    } else if ((n == int64_t{3}) && al_equal(h, "pair")) {
      return al_and(
        xan_t9c_env_type_p(al_nth(int64_t{1}, ty), mts),
        [&]() -> AlVal {
          return xan_t9c_env_type_p(al_nth(int64_t{2}, ty), mts);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
/// `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
[[nodiscard]] AlVal xan_t9c_mts_sfields(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_is_pair(fs) &&
    al_is_pair(al_head(fs)) &&
    al_truthy(xan_proper_list_p(al_head(fs))) &&
    (xan_proper_list_len(al_head(fs)) >= int64_t{2}) &&
    al_is_sym(al_head(al_head(fs))) &&
    (!al_is_null(al_head(al_head(fs)))))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xan_t9c_mts_sfields(al_tail(fs), al_cons(al_nth(int64_t{1}, al_head(fs)), acc));
  }
}

/// Field types of every variant of one data declaration, with the same readability flag.
[[nodiscard]] AlVal xan_t9c_mts_dfields(auto vars, auto acc) {
  if (al_is_null(vars)) {
    return al_cons(true, acc);
  } else if (al_truthy(xan_name_sym_p(al_head(vars)))) {
    return xan_t9c_mts_dfields(al_tail(vars), acc);
  } else if (al_is_pair(al_head(vars)) &&
    al_truthy(xan_proper_list_p(al_head(vars))) &&
    al_is_sym(al_head(al_head(vars))) &&
    (!al_is_null(al_head(al_head(vars))))) {
    const auto r = xan_t9c_mts_sfields(al_tail(al_head(vars)), nullptr);
    if (al_is_null(al_head(r))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_t9c_mts_dfields(al_tail(vars), xan_append_fast(acc, al_tail(r)));
    }
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Candidate declared types with their field types. A parameterized header or an unreadable field shape is
/// left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
[[nodiscard]] AlVal xan_t9c_mts_cands(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xan_t9c_mts_cands(
      al_tail(forms),
      [&]() -> AlVal {
        if (!(al_is_pair(f) &&
          al_truthy(xan_proper_list_p(f)) &&
          al_is_sym(al_head(f)) &&
          al_is_pair(al_tail(f)) &&
          al_truthy(xan_name_sym_p(al_head(al_tail(f)))))) {
          return acc;
        } else {
          const auto hd = al_head(f);
          const auto nm = al_head(al_tail(f));
          if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
            const auto r = xan_t9c_mts_sfields(al_tail(al_tail(f)), nullptr);
            if (al_truthy(al_head(r))) {
              return al_put(acc, xan_t9c_lc(nm), al_tail(r));
            } else {
              return acc;
            }
          } else if (al_eq(hd, al_sym("data"))) {
            const auto r = xan_t9c_mts_dfields(al_tail(al_tail(f)), nullptr);
            if (al_truthy(al_head(r))) {
              return al_put(acc, xan_t9c_lc(nm), al_tail(r));
            } else {
              return acc;
            }
          } else {
            return acc;
          }
        }
      }()
    );
  }
}

/// Seed the fixpoint with every candidate, which the removal rounds then narrow.
[[nodiscard]] AlVal xan_t9c_mts_seed(auto keys, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    return xan_t9c_mts_seed(al_tail(keys), al_put(acc, al_head(keys), true));
  }
}

/// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
[[nodiscard]] AlVal xan_t9c_mts_fields_ok_p(auto tys, auto cur) {
  if (al_is_null(tys)) {
    return true;
  } else if (!(al_truthy(xan_name_sym_p(al_head(tys))) &&
    al_truthy([&]() -> AlVal {
      const auto s = xan_t9c_lc(al_head(tys));
      return al_or(xan_t9c_scalar_type_p(s), [&]() -> AlVal { return al_has(cur, s); });
    }()))) {
    return nullptr;
  } else {
    return xan_t9c_mts_fields_ok_p(al_tail(tys), cur);
  }
}

/// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
[[nodiscard]] AlVal xan_t9c_mts_round(auto keys, auto cands, auto cur, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    return xan_t9c_mts_round(
      al_tail(keys),
      cands,
      cur,
      al_if(al_truthy(xan_t9c_mts_fields_ok_p(al_map_get_or(cands, al_head(keys), nullptr), cur)), [&]() { return al_put(acc, al_head(keys), true); }, [&]() { return acc; })
    );
  }
}

/// Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
/// so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
/// type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
[[nodiscard]] AlVal xan_t9c_mts_fix(auto cands, auto cur, auto fuel) {
  const auto nxt = xan_t9c_mts_round(al_map_keys(cur), cands, cur, AlMap{});
  if ((al_len(nxt) == al_len(cur)) || (fuel <= int64_t{0})) {
    return nxt;
  } else {
    return xan_t9c_mts_fix(cands, nxt, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
/// `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
/// generates all resolve on the newtype's own nominal key.
[[nodiscard]] AlVal xan_t9c_mts_add_nominal(auto ks, auto cands) {
  if (al_is_null(ks)) {
    return cands;
  } else {
    return xan_t9c_mts_add_nominal(al_tail(ks), al_put(cands, al_head(ks), nullptr));
  }
}

/// Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name.
[[nodiscard]] AlVal xan_t9c_mts(auto forms, auto nts) {
  const auto cands = xan_t9c_mts_add_nominal(al_map_keys(nts), xan_t9c_mts_cands(forms, AlMap{}));
  const auto ks = al_map_keys(cands);
  return xan_t9c_mts_fix(cands, xan_t9c_mts_seed(ks, AlMap{}), xan_proper_list_len(ks));
}

/// Result types of the accessors and functional updaters one struct declaration generates.
[[nodiscard]] AlVal xan_t9c_sop_fields(auto nstr, auto nm, auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto fnm = xan_t9c_lc(al_head(al_head(fs)));
    const auto fty = al_nth(int64_t{1}, al_head(fs));
    return xan_t9c_sop_fields(
      nstr,
      nm,
      al_tail(fs),
      al_put(al_if(al_truthy(xan_t9c_type_expr_p(fty)), [&]() { return al_put(acc, al_cat(nstr, "-", fnm), fty); }, [&]() { return acc; }), al_cat(nstr, "-with-", fnm), nm)
    );
  }
}

/// Result types of every operation one struct declaration generates, so a trait call on a field read or on a
/// freshly constructed record resolves at the type the compiler gives it.
[[nodiscard]] AlVal xan_t9c_sop_struct(auto nm, auto fs, auto acc) {
  const auto nstr = xan_t9c_lc(nm);
  return xan_t9c_sop_fields(
    nstr,
    nm,
    fs,
    xan_t9c_put_sym_keys(
      xan_struct_make_syms(nm),
      nm,
      al_put(acc, al_cat(nstr, "-p"), al_sym("bool"))
    )
  );
}

/// Result types of the constructor, predicate and accessors of one data variant.
[[nodiscard]] AlVal xan_t9c_sop_var(auto dnm, auto v, auto acc) {
  if (al_truthy(xan_name_sym_p(v))) {
    return al_put(al_put(acc, xan_t9c_lc(v), dnm), al_cat(xan_t9c_lc(v), "-p"), al_sym("bool"));
  } else {
    const auto vstr = xan_t9c_lc(al_head(v));
    return xan_t9c_sop_vfields(
      vstr,
      al_tail(v),
      al_put(al_put(acc, vstr, dnm), al_cat(vstr, "-p"), al_sym("bool"))
    );
  }
}

/// Accessor result types of one data variant's fields.
[[nodiscard]] AlVal xan_t9c_sop_vfields(auto vstr, auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto fnm = xan_t9c_lc(al_head(al_head(fs)));
    const auto fty = al_nth(int64_t{1}, al_head(fs));
    return xan_t9c_sop_vfields(
      vstr,
      al_tail(fs),
      al_if(al_truthy(xan_t9c_type_expr_p(fty)), [&]() { return al_put(acc, al_cat(vstr, "-", fnm), fty); }, [&]() { return acc; })
    );
  }
}

/// Result types of every operation one data declaration generates, variant by variant.
[[nodiscard]] AlVal xan_t9c_sop_data(auto nm, auto vars, auto acc) {
  if (al_is_null(vars)) {
    return acc;
  } else {
    return xan_t9c_sop_data(nm, al_tail(vars), xan_t9c_sop_var(nm, al_head(vars), acc));
  }
}

/// Index the operations every readable struct and data declaration generates with their result types.
[[nodiscard]] AlVal xan_t9c_sops(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xan_t9c_sops(
      al_tail(forms),
      [&]() -> AlVal {
        if (!(al_is_pair(f) &&
          al_truthy(xan_proper_list_p(f)) &&
          al_is_sym(al_head(f)) &&
          al_is_pair(al_tail(f)) &&
          al_truthy(xan_name_sym_p(al_head(al_tail(f)))))) {
          return acc;
        } else {
          const auto hd = al_head(f);
          const auto nm = al_head(al_tail(f));
          if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
            const auto r = xan_t9c_mts_sfields(al_tail(al_tail(f)), nullptr);
            if (al_truthy(al_head(r))) {
              return xan_t9c_sop_struct(nm, al_tail(al_tail(f)), acc);
            } else {
              return acc;
            }
          } else if (al_eq(hd, al_sym("data"))) {
            const auto r = xan_t9c_mts_dfields(al_tail(al_tail(f)), nullptr);
            if (al_truthy(al_head(r))) {
              return xan_t9c_sop_data(
                nm,
                al_tail(al_tail(f)),
                al_put(acc, al_cat(xan_t9c_lc(nm), "-p"), al_sym("bool"))
              );
            } else {
              return acc;
            }
          } else {
            return acc;
          }
        }
      }()
    );
  }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
[[nodiscard]] AlVal xan_t9c_hex(auto v) {
  return al_sub("0123456789abcdef", v, al_fx_add(v, int64_t{1}));
}

/// Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
/// doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
[[nodiscard]] AlVal xan_t9c_zenc_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    return xan_t9c_zenc_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, [&]() -> AlVal {
        if (c == int64_t{122}) {
          return "zz";
        } else if (((c >= int64_t{97}) && (c <= int64_t{122})) || ((c >= int64_t{48}) && (c <= int64_t{57}))) {
          return al_sub(s, i, al_fx_add(i, int64_t{1}));
        } else {
          return al_cat("z", xan_t9c_hex(al_div(c, int64_t{16})), xan_t9c_hex(al_mod(c, int64_t{16})));
        }
      }())
    );
  }
}

/// Z-encoded component of a generated name.
[[nodiscard]] AlVal xan_t9c_zenc(auto s) {
  return xan_t9c_zenc_loop(s, int64_t{0}, al_len(s), "");
}

/// Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
/// module name to a member name with exactly that separator.
[[nodiscard]] AlVal xan_t9c_last_uu(auto s, auto i, auto last) {
  if (al_fx_add(i, int64_t{1}) >= al_len(s)) {
    return last;
  } else if ((al_at(s, i) == int64_t{95}) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{95})) {
    return xan_t9c_last_uu(s, al_fx_add(i, int64_t{2}), al_fx_add(i, int64_t{2}));
  } else {
    return xan_t9c_last_uu(s, al_fx_add(i, int64_t{1}), last);
  }
}

/// Method component of a lowered impl name: the method's own base name, with its trait's module prefix
/// stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
/// injective and identical to the compiler's, which also names the method by its base name.
[[nodiscard]] AlVal xan_t9c_meth_base(auto trlc, auto mlc) {
  const auto cut = xan_t9c_last_uu(trlc, int64_t{0}, int64_t{0});
  if ((cut > int64_t{0}) &&
    (al_len(mlc) > cut) &&
    al_string_eq_at(mlc, int64_t{0}, al_sub(trlc, int64_t{0}, cut))) {
    return al_sub(mlc, cut, al_len(mlc));
  } else {
    return mlc;
  }
}

/// Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
/// the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
[[nodiscard]] AlVal xan_t9c_impl_name(auto trlc, auto tylc, auto mlc) {
  return al_sym(al_cat("__xat_impl_", xan_t9c_zenc(trlc), "_", xan_t9c_zenc(tylc), "_", xan_t9c_zenc(xan_t9c_meth_base(trlc, mlc))));
}

/// Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter.
[[nodiscard]] AlVal xan_t9c_inst_sfx(auto tys, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xan_t9c_inst_sfx(
      al_tail(tys),
      al_cat(acc, "_", xan_t9c_zenc(xan_t9c_ty_key(al_head(tys))))
    );
  }
}

/// Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64.
[[nodiscard]] AlVal xan_t9c_inst_name(auto f, auto tys) {
  return al_sym(al_cat(al_str(f), "__xat", xan_t9c_inst_sfx(tys, "")));
}

/// Impl table key pairing a trait with the concrete type it is implemented for.
[[nodiscard]] AlVal xan_t9c_impl_key(auto trlc, auto tylc) {
  return al_cat(trlc, "|", tylc);
}

/// Impl table key of one lowered method inside a (trait, type) impl block.
[[nodiscard]] AlVal xan_t9c_meth_key(auto trlc, auto tylc, auto mlc) {
  return al_cat(trlc, "|", tylc, "|", mlc);
}

/// Declared traits, keyed by canonical trait name.
[[nodiscard]] AlVal xan_t9c_gt_traits(auto gt) {
  return al_at_c<0>(gt);
}

/// Owning trait of every globally unique trait method name.
[[nodiscard]] AlVal xan_t9c_gt_mmap(auto gt) {
  return al_at_c<1>(gt);
}

/// Set of (trait, type) pairs that have an impl block.
[[nodiscard]] AlVal xan_t9c_gt_implset(auto gt) {
  return al_at_c<2>(gt);
}

/// Lowered record of every impl method, keyed by trait, type, and method.
[[nodiscard]] AlVal xan_t9c_gt_implmeth(auto gt) {
  return al_at_c<3>(gt);
}

/// Constrained generic records, keyed by canonical function name.
[[nodiscard]] AlVal xan_t9c_gt_gmap(auto gt) {
  return al_at_c<5>(gt);
}

/// Declared return types of every callable name, used to infer trait receivers through calls.
[[nodiscard]] AlVal xan_t9c_gt_rmap(auto gt) {
  return al_at_c<6>(gt);
}

/// Concrete type tuples each constrained generic is monomorphized at.
[[nodiscard]] AlVal xan_t9c_gt_imap(auto gt) {
  return al_at_c<7>(gt);
}

/// Declared struct and data types this verifier models exactly, the types an impl may be written for.
[[nodiscard]] AlVal xan_t9c_gt_mts(auto gt) {
  return al_at_c<8>(gt);
}

/// Signatures of the program's plain parametric defs, so a call through one still types its result.
[[nodiscard]] AlVal xan_t9c_gt_smap(auto gt) {
  return al_at_c<9>(gt);
}

/// Name of a plain or parameterized def header without validating it, for error context and collision checks.
[[nodiscard]] AlVal xan_t9c_hdr_name(auto hdr) {
  if (al_is_sym(hdr)) {
    return hdr;
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return al_head(hdr);
  } else {
    return nullptr;
  }
}

/// Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained.
[[nodiscard]] AlVal xan_t9c_any_constraint_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xan_proper_list_p(al_head(ps))) &&
    (xan_proper_list_len(al_head(ps)) >= int64_t{2})) {
    return true;
  } else {
    return xan_t9c_any_constraint_p(al_tail(ps));
  }
}

/// A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair.
[[nodiscard]] AlVal xan_t9c_constrained_hdr_p(auto hdr) {
  return al_and(
    al_is_pair(hdr),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(hdr),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(hdr)),
            [&]() -> AlVal {
              return xan_t9c_any_constraint_p(al_tail(hdr));
            }
          );
        }
      );
    }
  );
}

/// True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path.
[[nodiscard]] AlVal xan_t9c_present_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(forms)) &&
    al_truthy(xan_proper_list_p(al_head(forms))) &&
    al_is_sym(al_head(al_head(forms))))) {
    return xan_t9c_present_p(al_tail(forms));
  } else {
    const auto f = al_head(forms);
    if (al_eq(al_head(f), al_sym("trait")) || al_eq(al_head(f), al_sym("impl"))) {
      return true;
    } else if (al_truthy(xan_def_head_p(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xan_t9c_constrained_hdr_p(al_head(al_tail(f))))) {
      return true;
    } else {
      return xan_t9c_present_p(al_tail(forms));
    }
  }
}

/// Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too.
[[nodiscard]] AlVal xan_t9c_push_vec(auto v, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xan_t9c_push_vec(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), acc));
  }
}

/// Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name.
[[nodiscard]] AlVal xan_t9c_scan_reserved(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_pair(e)) {
      return xan_t9c_scan_reserved(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))));
    } else if (al_is_vec(e)) {
      return xan_t9c_scan_reserved(xan_t9c_push_vec(e, al_fx_sub(al_len(e), int64_t{1}), al_tail(stk)));
    } else if (al_is_sym(e) && (!al_is_null(e)) && al_truthy(xan_str_contains_p(xan_t9c_lc(e), "__xat_"))) {
      return al_str(e);
    } else {
      return xan_t9c_scan_reserved(al_tail(stk));
    }
  }
}

/// True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes.
[[nodiscard]] AlVal xan_t9c_has_letter_p(auto s, auto i) {
  if (i >= al_len(s)) {
    return nullptr;
  } else if ((al_at(s, i) >= int64_t{97}) && (al_at(s, i) <= int64_t{122})) {
    return true;
  } else {
    return xan_t9c_has_letter_p(s, al_fx_add(i, int64_t{1}));
  }
}

/// Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
/// either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
/// choosing, so none of them may name a trait method or a constrained generic.
[[nodiscard]] AlVal xan_t9c_syntax_name_p(auto s) {
  return (al_equal(s, "when") ||
    al_equal(s, "unless") ||
    al_equal(s, "assert") ||
    al_equal(s, "defmacro") ||
    al_equal(s, "quasiquote") ||
    al_equal(s, "unquote") ||
    al_equal(s, "unquote-splicing") ||
    al_equal(s, "setq") ||
    al_equal(s, "defvar") ||
    al_equal(s, "while") ||
    al_equal(s, "loop") ||
    al_equal(s, "dotimes") ||
    al_equal(s, "catch-return") ||
    al_equal(s, "return-val") ||
    al_equal(s, "future") ||
    al_equal(s, "recv-match") ||
    al_equal(s, "try") ||
    al_equal(s, "xa-try") ||
    al_equal(s, "throw") ||
    al_equal(s, "newtype") ||
    al_equal(s, "uniq") ||
    al_equal(s, "if-let") ||
    al_equal(s, "when-let") ||
    al_equal(s, "and-let*") ||
    al_equal(s, "cond-let") ||
    al_equal(s, "let-ok") ||
    al_equal(s, "let-result") ||
    al_equal(s, "let-some") ||
    al_equal(s, "doto") ||
    al_equal(s, "do-with") ||
    al_equal(s, "as->") ||
    al_equal(s, "some->") ||
    al_equal(s, "cond->") ||
    al_equal(s, "->") ||
    al_equal(s, "->>") ||
    al_equal(s, "extern-c") ||
    al_equal(s, "export-c") ||
    al_equal(s, "law") ||
    al_equal(s, "bidi-law") ||
    al_equal(s, "verify-theorem") ||
    al_equal(s, "with-arena") ||
    al_equal(s, "par-let"));
}

/// A trait method or constrained generic may never take the name of a builtin, special form, declaration
/// keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
/// would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
/// never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
[[nodiscard]] AlVal xan_t9c_reserved_name_p(auto nm) {
  return al_or(
    xan_reserved_op_p(nm),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = xan_t9c_lc(nm);
        return al_or(
          al_equal(s, "type"),
          [&]() -> AlVal {
            return al_or(
              al_equal(s, "trait"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(s, "impl"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(s, "result"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(s, "->"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(s, "&rest"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(s, "_"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(s, "t"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(s, "nil"),
                                          [&]() -> AlVal {
                                            return al_or(
                                              xan_builtin_type_name_p(s),
                                              [&]() -> AlVal {
                                                return al_or(
                                                  xan_t9c_syntax_name_p(s),
                                                  [&]() -> AlVal {
                                                    return (al_string_eq_at(s, int64_t{0}, "__") ||
                                                      (!(al_truthy(xan_t9c_has_letter_p(s, int64_t{0})))));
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
      }();
    }
  );
}

/// True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
/// refinement predicate, read exactly as the compiler's return splitter reads it so a container type
/// such as `(list (list i64))` is never mistaken for one.
[[nodiscard]] bool xan_t9c_refined_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    (xan_proper_list_len(ty) == int64_t{2}) &&
    al_truthy(xan_name_sym_p(al_head(ty))) &&
    al_truthy(xan_cc_ret_pred_head_p(al_head(al_tail(ty)))));
}

/// Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
/// while every trait/impl signature comparison looks at the base type alone.
[[nodiscard]] AlVal xan_t9c_ty_base(auto ty) {
  if (xan_t9c_refined_ty_p(ty)) {
    return al_head(ty);
  } else {
    return ty;
  }
}

/// A trait method parameter or return type is either the trait's own type variable or a modelled type.
[[nodiscard]] AlVal xan_t9c_mtype_ok_p(auto ty, auto tvlc, auto mts) {
  const auto b = xan_t9c_ty_base(ty);
  return al_or(
    al_and(xan_name_sym_p(b), [&]() -> AlVal { return al_equal(xan_t9c_lc(b), tvlc); }),
    [&]() -> AlVal {
      return xan_t9c_modeled_type_p(b, mts);
    }
  );
}

/// Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types.
[[nodiscard]] AlVal xan_t9c_parse_mparams(auto ps, auto tvlc, auto seen, auto acc, auto ctx, auto mts) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(ps)) {
    return xan_err_cat("Malformed parameter list in ", ctx);
  } else {
    const auto p = al_head(ps);
    if (!(al_is_pair(p) &&
      al_truthy(xan_proper_list_p(p)) &&
      (xan_proper_list_len(p) == int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(p))) &&
      (!al_truthy(xan_sym_bang_p(al_head(p)))))) {
      return xan_err_cat("Every parameter must be a typed (name type) pair in ", ctx);
    } else if (al_has(seen, xan_t9c_lc(al_head(p)))) {
      return xan_err_cat("Duplicate parameter in ", ctx);
    } else if (al_equal(xan_t9c_lc(al_head(p)), "result")) {
      return xan_err_cat(
        "A trait method may not name a parameter result (result names the return value in contracts) in ",
        ctx
      );
    } else if (!(al_truthy(xan_t9c_mtype_ok_p(al_nth(int64_t{1}, p), tvlc, mts)))) {
      return xan_err_cat("Unmodelled trait method parameter type in ", ctx);
    } else {
      return xan_t9c_parse_mparams(
        al_tail(ps),
        tvlc,
        al_put(seen, xan_t9c_lc(al_head(p)), true),
        al_cons(p, acc),
        ctx,
        mts
      );
    }
  }
}

/// Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation.
[[nodiscard]] AlVal xan_t9c_parse_contracts(auto tail, auto acc, auto ctx) {
  if (al_is_null(tail)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto c = al_head(tail);
    if (al_truthy(xan_cap_form_p(c))) {
      return xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx);
    } else if (al_is_pair(c) &&
      al_truthy(xan_proper_list_p(c)) &&
      al_is_sym(al_head(c)) &&
      (al_eq(al_head(c), al_sym("requires")) || al_eq(al_head(c), al_sym("ensures")))) {
      return xan_t9c_parse_contracts(al_tail(tail), al_cons(c, acc), ctx);
    } else {
      return xan_err_cat("Only requires/ensures clauses may follow the return type in ", ctx);
    }
  }
}

/// Supertraits a trait declares, canonical and in declaration order.
[[nodiscard]] AlVal xan_t9c_trec_supers(auto trec) {
  if (al_len(trec) >= int64_t{4}) {
    return al_at_c<3>(trec);
  } else {
    return nullptr;
  }
}

/// Default body of a trait method, or nil for a bodyless declaration an impl must supply.
[[nodiscard]] AlVal xan_t9c_mrec_default(auto mrec) {
  if (al_len(mrec) >= int64_t{5}) {
    return al_at_c<4>(mrec);
  } else {
    return nullptr;
  }
}

/// Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record.
[[nodiscard]] AlVal xan_t9c_parse_method(auto spec, auto tvlc, auto tname, auto mts) {
  const auto ctx = al_cat("trait method in trait ", al_str(tname));
  if (!(al_is_pair(spec) &&
    al_truthy(xan_proper_list_p(spec)) &&
    (xan_proper_list_len(spec) >= int64_t{4}))) {
    return xan_err_cat("Malformed ", ctx);
  } else if (!(al_truthy(xan_name_sym_p(al_head(spec))) &&
    (!al_truthy(xan_sym_bang_p(al_head(spec)))) &&
    (!al_truthy(xan_has_slash_p(al_str(al_head(spec))))))) {
    return xan_err_cat("Invalid method name in ", ctx);
  } else if (al_truthy(xan_t9c_reserved_name_p(al_head(spec)))) {
    return xan_err_cat(
      "A trait method may not redefine a builtin or special name: ",
      al_str(al_head(spec))
    );
  } else if (!(al_truthy(xan_proper_list_p(al_nth(int64_t{1}, spec))))) {
    return xan_err_cat(
      "Malformed parameter list in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (al_is_null(al_nth(int64_t{1}, spec))) {
    return xan_err_cat(
      "A trait method needs a receiver parameter in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (!(al_truthy(xan_arrow_sym_p(al_nth(int64_t{2}, spec))))) {
    return xan_err_cat(
      "Missing -> return type in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (!(al_truthy(xan_t9c_mtype_ok_p(al_nth(int64_t{3}, spec), tvlc, mts)))) {
    return xan_err_cat(
      "Unmodelled trait method return type in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else {
    const auto mctx = al_cat(ctx, al_cat(": ", al_str(al_head(spec))));
    return xan_let_ok(
      (pv(xan_t9c_parse_mparams(al_nth(int64_t{1}, spec), tvlc, AlMap{}, nullptr, mctx, mts)))(cs(xan_t9c_parse_contracts(al_tail(al_tail(al_tail(al_tail(spec)))), nullptr, mctx))),
      al_if((!(al_equal(xan_t9c_lc(al_nth(int64_t{1}, al_head(pv))), tvlc))), [&]() { return xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx); }, [&]() { return al_cons(true, std::vector<AlVal>{al_head(spec), pv, al_nth(int64_t{3}, spec), cs, nullptr}); })
    );
  }
}

/// Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
/// checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
/// proves the trait's contracts at its own concrete type.
[[nodiscard]] AlVal xan_t9c_parse_default_method(auto d, auto tvlc, auto tname, auto mts) {
  const auto ctx = al_cat("default method in trait ", al_str(tname));
  if (!(al_truthy(xan_proper_list_p(d)) && (xan_proper_list_len(d) >= int64_t{5}))) {
    return xan_err_cat("Malformed ", ctx);
  } else {
    return xan_let_ok(
      (mr(xan_t9c_parse_method_sig(al_tail(d), tvlc, tname, mts, ctx)))(sp(
        xan_t9c_split_impl_tail(
          al_tail(al_tail(al_tail(al_tail(al_tail(d))))),
          nullptr,
          al_cat(ctx, al_cat(": ", al_str(al_head(al_tail(d)))))
        )
      )),
      al_cons(true, std::vector<AlVal>{
        al_at_c<0>(mr),
        al_at_c<1>(mr),
        al_at_c<2>(mr),
        al_head(sp),
        al_tail(sp),
      })
    );
  }
}

/// Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
/// the default spellings share. It returns the record without contracts or body, which each caller fills in.
[[nodiscard]] AlVal xan_t9c_parse_method_sig(auto spec, auto tvlc, [[maybe_unused]] auto tname, auto mts, auto ctx) {
  if (!(al_is_pair(spec) &&
    al_truthy(xan_proper_list_p(spec)) &&
    (xan_proper_list_len(spec) >= int64_t{4}))) {
    return xan_err_cat("Malformed ", ctx);
  } else if (!(al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec))) &&
    (!(al_eq(al_head(spec), true))) &&
    (!al_truthy(xan_sym_bang_p(al_head(spec)))) &&
    (!al_truthy(xan_has_slash_p(al_str(al_head(spec))))))) {
    return xan_err_cat("Invalid method name in ", ctx);
  } else if (al_truthy(xan_t9c_reserved_name_p(al_head(spec)))) {
    return xan_err_cat(
      "A trait method may not redefine a builtin or special name: ",
      al_str(al_head(spec))
    );
  } else if (!(al_truthy(xan_proper_list_p(al_nth(int64_t{1}, spec))))) {
    return xan_err_cat(
      "Malformed parameter list in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (al_is_null(al_nth(int64_t{1}, spec))) {
    return xan_err_cat(
      "A trait method needs a receiver parameter in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (!(al_truthy(xan_arrow_sym_p(al_nth(int64_t{2}, spec))))) {
    return xan_err_cat(
      "Missing -> return type in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else if (!(al_truthy(xan_t9c_mtype_ok_p(al_nth(int64_t{3}, spec), tvlc, mts)))) {
    return xan_err_cat(
      "Unmodelled trait method return type in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(spec))))
    );
  } else {
    const auto mctx = al_cat(ctx, al_cat(": ", al_str(al_head(spec))));
    return xan_let_ok(
      (pv(xan_t9c_parse_mparams(al_nth(int64_t{1}, spec), tvlc, AlMap{}, nullptr, mctx, mts)))(),
      al_if((!(al_equal(xan_t9c_lc(al_nth(int64_t{1}, al_head(pv))), tvlc))), [&]() { return xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx); }, [&]() { return al_cons(true, std::vector<AlVal>{al_head(spec), pv, al_nth(int64_t{3}, spec)}); })
    );
  }
}

/// Dispatch one trait member to the bodyless or the default-method parser.
[[nodiscard]] AlVal xan_t9c_parse_trait_item(auto spec, auto tvlc, auto tname, auto mts) {
  if (al_is_pair(spec) &&
    al_truthy(xan_proper_list_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    al_truthy(xan_def_head_p(al_head(spec)))) {
    return xan_t9c_parse_default_method(spec, tvlc, tname, mts);
  } else {
    return xan_t9c_parse_method(spec, tvlc, tname, mts);
  }
}

/// Validate every method spec of a trait, refusing duplicate method names inside the declaration.
[[nodiscard]] AlVal xan_t9c_parse_methods(auto ms, auto tvlc, auto tname, auto seen, auto acc, auto mts) {
  if (al_is_null(ms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (m(xan_t9c_parse_trait_item(al_head(ms), tvlc, tname, mts)))(),
      [&]() -> AlVal {
        if (al_has(seen, xan_t9c_lc(al_at_c<0>(m)))) {
          return xan_err_cat(
            "Duplicate trait method ",
            al_cat(al_str(al_at_c<0>(m)), al_cat(" in trait ", al_str(tname)))
          );
        } else {
          return xan_t9c_parse_methods(
            al_tail(ms),
            tvlc,
            tname,
            al_put(seen, xan_t9c_lc(al_at_c<0>(m)), true),
            al_cons(m, acc),
            mts
          );
        }
      }()
    );
  }
}

/// Register a trait's methods as globally unique call names so every trait call has exactly one owning trait.
[[nodiscard]] AlVal xan_t9c_reg_methods(auto ms, auto trlc, auto mmap) {
  if (al_is_null(ms)) {
    return al_cons(true, mmap);
  } else {
    const auto mlc = xan_t9c_lc(al_at_c<0>(al_head(ms)));
    if (al_has(mmap, mlc)) {
      return xan_err_cat("Trait method name is not unique across traits: ", mlc);
    } else {
      return xan_t9c_reg_methods(al_tail(ms), trlc, al_put(mmap, mlc, trlc));
    }
  }
}

/// Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
/// declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
/// only name traits declared before it).
[[nodiscard]] AlVal xan_t9c_parse_super(auto e, auto traits, auto tvlc, auto tname) {
  if (!(al_is_pair(e) &&
    al_truthy(xan_proper_list_p(e)) &&
    (xan_proper_list_len(e) == int64_t{2}) &&
    al_is_sym(al_head(e)) &&
    al_is_sym(al_nth(int64_t{1}, e)))) {
    return xan_err_cat("Malformed :super entry in trait ", al_str(tname));
  } else if (!(al_has(traits, xan_t9c_lc(al_head(e))))) {
    return xan_err_cat(
      "Undeclared supertrait in trait ",
      al_cat(al_str(tname), al_cat(": ", al_str(al_head(e))))
    );
  } else if (al_equal(xan_t9c_lc(al_head(e)), xan_t9c_lc(tname))) {
    return xan_err_cat("A trait may not be its own supertrait: ", al_str(tname));
  } else if (!(al_equal(xan_t9c_lc(al_nth(int64_t{1}, e)), tvlc))) {
    return xan_err_cat(
      "A supertrait must be applied to the trait's own type parameter in ",
      al_str(tname)
    );
  } else {
    return al_cons(true, xan_t9c_lc(al_head(e)));
  }
}

/// Collect every `:super` entry of one trait, refusing duplicates.
[[nodiscard]] AlVal xan_t9c_parse_supers_loop(auto es, auto traits, auto tvlc, auto tname, auto seen, auto acc) {
  if (al_is_null(es)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (sl(xan_t9c_parse_super(al_head(es), traits, tvlc, tname)))(),
      [&]() -> AlVal {
        if (al_has(seen, sl)) {
          return xan_err_cat("Duplicate supertrait in trait ", al_cat(al_str(tname), al_cat(": ", sl)));
        } else {
          return xan_t9c_parse_supers_loop(
            al_tail(es),
            traits,
            tvlc,
            tname,
            al_put(seen, sl, true),
            al_cons(sl, acc)
          );
        }
      }()
    );
  }
}

/// Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling.
[[nodiscard]] AlVal xan_t9c_parse_supers(auto sv, auto traits, auto tvlc, auto tname) {
  if (!(al_is_pair(sv) && al_truthy(xan_proper_list_p(sv)))) {
    return xan_err_cat("Malformed :super option in trait ", al_str(tname));
  } else if (al_is_sym(al_head(sv))) {
    return xan_t9c_parse_supers_loop(al_list(sv), traits, tvlc, tname, AlMap{}, nullptr);
  } else {
    return xan_t9c_parse_supers_loop(sv, traits, tvlc, tname, AlMap{}, nullptr);
  }
}

/// Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk.
[[nodiscard]] AlVal xan_t9c_super_add(auto trlc, auto traits, auto acc, auto fuel) {
  if (fuel <= int64_t{0}) {
    return acc;
  } else if (al_truthy(xan_type_member_p(trlc, acc))) {
    return acc;
  } else if (!(al_has(traits, trlc))) {
    return al_cons(trlc, acc);
  } else {
    return xan_t9c_super_list(
      xan_t9c_trec_supers(al_get(traits, trlc)),
      traits,
      al_cons(trlc, acc),
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Walk a list of supertraits during the closure.
[[nodiscard]] AlVal xan_t9c_super_list(auto trlcs, auto traits, auto acc, auto fuel) {
  if (al_is_null(trlcs)) {
    return acc;
  } else {
    return xan_t9c_super_list(
      al_tail(trlcs),
      traits,
      xan_t9c_super_add(al_head(trlcs), traits, acc, fuel),
      fuel
    );
  }
}

/// Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
/// supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
[[nodiscard]] AlVal xan_t9c_super_closure(auto trlcs, auto traits) {
  return al_reverse(xan_t9c_super_list(trlcs, traits, nullptr, int64_t{64}));
}

/// Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
/// supertrait bound justifies always has a lowered target.
[[nodiscard]] AlVal xan_t9c_check_super_types(auto tys, auto sups, auto trlc, auto implset) {
  if (al_is_null(tys)) {
    return al_cons(true, nullptr);
  } else if (!(al_truthy(xan_t9c_has_all_impls(sups, xan_t9c_ty_key(al_head(tys)), implset)))) {
    return xan_err_cat(
      "Missing supertrait impl for ",
      al_cat(trlc, al_cat(" at type ", xan_t9c_ty_key(al_head(tys))))
    );
  } else {
    return xan_t9c_check_super_types(al_tail(tys), sups, trlc, implset);
  }
}

/// Check the supertrait obligation of every declared trait against the program's impl set.
[[nodiscard]] AlVal xan_t9c_check_super_impls(auto trkeys, auto traits, auto impltypes, auto implset) {
  if (al_is_null(trkeys)) {
    return al_cons(true, nullptr);
  } else {
    const auto sups = xan_t9c_trec_supers(al_get(traits, al_head(trkeys)));
    if (al_is_null(sups)) {
      return xan_t9c_check_super_impls(al_tail(trkeys), traits, impltypes, implset);
    } else {
      return xan_let_ok(
        (_c(
          xan_t9c_check_super_types(
            al_map_get_or(impltypes, al_head(trkeys), nullptr),
            sups,
            al_head(trkeys),
            implset
          )
        ))(),
        xan_t9c_check_super_impls(al_tail(trkeys), traits, impltypes, implset)
      );
    }
  }
}

/// Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names.
[[nodiscard]] AlVal xan_t9c_add_trait(auto f, auto traits, auto mmap, auto mts) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  const auto rest = al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; });
  const auto sup_p = (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(xan_t9c_lc(al_head(rest)), ":super") &&
    al_is_pair(al_tail(rest)));
  const auto sup_v = al_if(al_truthy(sup_p), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
  const auto ms = al_if(al_truthy(sup_p), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  if (!(al_is_pair(hdr) &&
    al_truthy(xan_proper_list_p(hdr)) &&
    (xan_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    al_is_sym(al_nth(int64_t{1}, hdr)))) {
    return al_cons(nullptr, "Invalid trait header: expected (trait (Name a) method ...)");
  } else if (al_is_null(al_head(hdr)) ||
    al_eq(al_head(hdr), true) ||
    al_truthy(xan_sym_bang_p(al_head(hdr))) ||
    al_truthy(xan_has_slash_p(al_str(al_head(hdr)))) ||
    al_truthy(xan_decl_reserved_type_name_p(xan_t9c_lc(al_head(hdr))))) {
    return xan_err_cat("Invalid trait name: ", al_str(al_head(hdr)));
  } else if (al_is_null(al_nth(int64_t{1}, hdr)) ||
    al_eq(al_nth(int64_t{1}, hdr), true) ||
    al_truthy(xan_sym_bang_p(al_nth(int64_t{1}, hdr))) ||
    al_truthy(xan_has_slash_p(al_str(al_nth(int64_t{1}, hdr)))) ||
    al_truthy(xan_builtin_type_name_p(xan_t9c_lc(al_nth(int64_t{1}, hdr))))) {
    return xan_err_cat("Invalid trait type parameter in trait ", al_str(al_head(hdr)));
  } else if (al_has(traits, xan_t9c_lc(al_head(hdr)))) {
    return xan_err_cat("Duplicate trait declaration: ", al_str(al_head(hdr)));
  } else if (al_is_null(ms)) {
    return xan_err_cat("Trait declares no methods: ", al_str(al_head(hdr)));
  } else {
    return xan_let_ok(
      (sups(al_if(al_truthy(sup_p), [&]() { return xan_t9c_parse_supers(sup_v, traits, xan_t9c_lc(al_nth(int64_t{1}, hdr)), al_head(hdr)); }, [&]() { return al_cons(true, nullptr); })))(mr(
        xan_t9c_parse_methods(
          ms,
          xan_t9c_lc(al_nth(int64_t{1}, hdr)),
          al_head(hdr),
          AlMap{},
          nullptr,
          mts
        )
      ), nm(xan_t9c_reg_methods(mr, xan_t9c_lc(al_head(hdr)), mmap))),
      al_cons(true, al_cons(al_put(traits, xan_t9c_lc(al_head(hdr)), std::vector<AlVal>{al_head(hdr), al_nth(int64_t{1}, hdr), mr, sups}), nm))
    );
  }
}

/// Look up one method record of a trait by its canonical name.
[[nodiscard]] AlVal xan_t9c_find_method(auto ms, auto mlc) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(xan_t9c_lc(al_at_c<0>(al_head(ms))), mlc)) {
    return al_head(ms);
  } else {
    return xan_t9c_find_method(al_tail(ms), mlc);
  }
}

/// Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types.
[[nodiscard]] AlVal xan_t9c_params_match_p(auto ips, auto tps, auto tvlc, auto tylc) {
  if (al_is_null(ips) && al_is_null(tps)) {
    return true;
  } else if (al_is_null(ips) || al_is_null(tps)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(ips)) &&
    al_truthy(xan_proper_list_p(al_head(ips))) &&
    ((xan_proper_list_len(al_head(ips)) == int64_t{2}) ||
      ((xan_proper_list_len(al_head(ips)) == int64_t{3}) &&
        al_truthy(xan_cc_ret_pred_head_p(al_nth(int64_t{2}, al_head(ips)))))) &&
    al_is_sym(al_head(al_head(ips))) &&
    al_truthy(xan_t9c_type_expr_p(al_nth(int64_t{1}, al_head(ips)))))) {
    return nullptr;
  } else if (!(al_equal(xan_t9c_lc(al_head(al_head(ips))), xan_t9c_lc(al_head(al_head(tps)))))) {
    return nullptr;
  } else if (!(al_equal(xan_t9c_ty_key(al_nth(int64_t{1}, al_head(ips))), al_if(al_equal(xan_t9c_ty_key(al_nth(int64_t{1}, al_head(tps))), tvlc), [&]() { return tylc; }, [&]() { return xan_t9c_ty_key(al_nth(int64_t{1}, al_head(tps))); })))) {
    return nullptr;
  } else {
    return xan_t9c_params_match_p(al_tail(ips), al_tail(tps), tvlc, tylc);
  }
}

/// Split an impl member's tail into its contract clauses and its body, refusing capability annotations.
[[nodiscard]] AlVal xan_t9c_split_impl_tail(auto tail, auto acc, auto ctx) {
  if (al_is_null(tail)) {
    return xan_err_cat("Empty impl method body in ", ctx);
  } else if (al_truthy(xan_cap_form_p(al_head(tail)))) {
    return xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx);
  } else if (al_is_pair(al_head(tail)) &&
    al_truthy(xan_proper_list_p(al_head(tail))) &&
    al_is_sym(al_head(al_head(tail))) &&
    (al_eq(al_head(al_head(tail)), al_sym("requires")) ||
      al_eq(al_head(al_head(tail)), al_sym("ensures")) ||
      al_eq(al_head(al_head(tail)), al_sym("decreases")))) {
    return xan_t9c_split_impl_tail(al_tail(tail), al_cons(al_head(tail), acc), ctx);
  } else {
    return al_cons(true, al_cons(al_reverse(acc), tail));
  }
}

/// Tests whether a parameter list binds the name `result`, which a contract reads as the return value.
[[nodiscard]] AlVal xan_t9c_binds_result_p(auto ps) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps)))) &&
    al_equal(xan_t9c_lc(al_head(al_head(ps))), "result")) {
    return true;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(xan_t9c_lc(al_head(ps)), "result")) {
    return true;
  } else {
    return xan_t9c_binds_result_p(al_tail(ps));
  }
}

/// Validate one impl member against its trait method spec and return its lowered record.
[[nodiscard]] AlVal xan_t9c_parse_impl_def(auto d, auto trec, auto trlc, auto tylc, auto tname) {
  const auto ctx = al_cat("impl (", al_cat(al_str(tname), al_cat(" ", al_cat(tylc, ")"))));
  if (!(al_is_pair(d) &&
    al_truthy(xan_proper_list_p(d)) &&
    (xan_proper_list_len(d) >= int64_t{6}) &&
    al_is_sym(al_head(d)) &&
    al_eq(al_head(d), al_sym("def")))) {
    return xan_err_cat("Every member must be a plain typed (def ...) method in ", ctx);
  } else if (!al_truthy(xan_name_sym_p(al_head(al_tail(d))))) {
    return xan_err_cat("An impl method may not carry type parameters in ", ctx);
  } else if (al_is_null(xan_t9c_find_method(al_at_c<2>(trec), xan_t9c_lc(al_head(al_tail(d)))))) {
    return xan_err_cat(
      "Unknown trait method in ",
      al_cat(ctx, al_cat(": ", al_str(al_head(al_tail(d)))))
    );
  } else {
    const auto mrec = xan_t9c_find_method(al_at_c<2>(trec), xan_t9c_lc(al_head(al_tail(d))));
    const auto mctx = al_cat(ctx, al_cat(": ", al_str(al_head(al_tail(d)))));
    const auto ps = al_nth(int64_t{2}, d);
    const auto tvlc = xan_t9c_lc(al_at_c<1>(trec));
    if (!al_truthy(xan_proper_list_p(ps))) {
      return xan_err_cat("Malformed parameter list in ", mctx);
    } else if (al_truthy(xan_t9c_binds_result_p(ps))) {
      return xan_err_cat(
        "An impl method may not name a parameter result (result names the return value in contracts) in ",
        mctx
      );
    } else if (!(al_truthy(xan_t9c_params_match_p(ps, al_at_c<1>(mrec), tvlc, tylc)))) {
      return xan_err_cat("Impl method signature does not match its trait method in ", mctx);
    } else if (!(al_truthy(xan_arrow_sym_p(al_nth(int64_t{3}, d))))) {
      return xan_err_cat("Missing -> return type in ", mctx);
    } else if (!(al_equal(xan_t9c_ty_key(xan_t9c_ty_base(al_nth(int64_t{4}, d))), [&]() -> AlVal {
      const auto b = xan_t9c_ty_base(al_at_c<2>(mrec));
      if (al_equal(xan_t9c_ty_key(b), tvlc)) {
        return tylc;
      } else {
        return xan_t9c_ty_key(b);
      }
    }()))) {
      return xan_err_cat("Impl method return type does not match its trait method in ", mctx);
    } else {
      return xan_let_ok(
        (sp(xan_t9c_split_impl_tail(al_tail(al_tail(al_tail(al_tail(al_tail(d))))), nullptr, mctx)))(),
        al_cons(true, std::vector<AlVal>{
          al_head(al_tail(d)),
          ps,
          al_nth(int64_t{4}, d),
          xan_append_fast(al_at_c<3>(mrec), al_head(sp)),
          al_tail(sp),
          xan_t9c_impl_name(trlc, tylc, xan_t9c_lc(al_head(al_tail(d)))),
        })
      );
    }
  }
}

/// Validate every member of an impl block and index the lowered records by trait, type, and method.
[[nodiscard]] AlVal xan_t9c_parse_impl_defs(auto ds, auto trec, auto trlc, auto tylc, auto tname, auto seen, auto implmeth) {
  if (al_is_null(ds)) {
    return al_cons(true, al_cons(seen, implmeth));
  } else {
    return xan_let_ok(
      (r(xan_t9c_parse_impl_def(al_head(ds), trec, trlc, tylc, tname)))(),
      [&]() -> AlVal {
        const auto mlc = xan_t9c_lc(al_at_c<0>(r));
        if (al_has(seen, mlc)) {
          return xan_err_cat("Duplicate impl method ", al_cat(mlc, al_cat(" for ", tylc)));
        } else {
          return xan_t9c_parse_impl_defs(
            al_tail(ds),
            trec,
            trlc,
            tylc,
            tname,
            al_put(seen, mlc, true),
            al_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), r)
          );
        }
      }()
    );
  }
}

/// Verify that an impl block implements every method its trait declares, failing closed on a missing one.
/// A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
[[nodiscard]] AlVal xan_t9c_check_complete(auto ms, auto seen, auto trlc, auto tylc) {
  if (al_is_null(ms)) {
    return al_cons(true, nullptr);
  } else if (al_has(seen, xan_t9c_lc(al_at_c<0>(al_head(ms)))) ||
    (!al_is_null(xan_t9c_mrec_default(al_head(ms))))) {
    return xan_t9c_check_complete(al_tail(ms), seen, trlc, tylc);
  } else {
    return xan_err_cat(
      "Missing impl method ",
      al_cat(xan_t9c_lc(al_at_c<0>(al_head(ms))), al_cat(" for ", al_cat(trlc, al_cat(" ", tylc))))
    );
  }
}

/// Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
/// function the trait call resolves to exists and carries the trait's own contracts at that type.
[[nodiscard]] AlVal xan_t9c_fill_defaults(auto ms, auto seen, auto trlc, auto tylc, auto tyexpr, auto tvlc, auto implmeth, auto mts) {
  if (al_is_null(ms)) {
    return al_cons(true, implmeth);
  } else {
    const auto m = al_head(ms);
    const auto mlc = xan_t9c_lc(al_at_c<0>(m));
    const auto body = xan_t9c_mrec_default(m);
    if (al_has(seen, mlc) || al_is_null(body)) {
      return xan_t9c_fill_defaults(al_tail(ms), seen, trlc, tylc, tyexpr, tvlc, implmeth, mts);
    } else {
      const auto tymap = al_put(AlMap{}, tvlc, tyexpr);
      const auto rec = std::vector<AlVal>{
        al_at_c<0>(m),
        xan_t9c_subst_params(al_at_c<1>(m), tymap, nullptr, mts),
        xan_t9c_subst_ty(al_at_c<2>(m), tymap),
        xan_t9c_subst_body_list(al_at_c<3>(m), tymap, nullptr, mts),
        xan_t9c_subst_body_list(body, tymap, nullptr, mts),
        xan_t9c_impl_name(trlc, tylc, mlc),
      };
      return xan_t9c_fill_defaults(
        al_tail(ms),
        seen,
        trlc,
        tylc,
        tyexpr,
        tvlc,
        al_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), rec),
        mts
      );
    }
  }
}

/// Append one concrete type to a trait's impl list, keeping monomorphization deterministic.
[[nodiscard]] AlVal xan_t9c_add_impl_type(auto impltypes, auto trlc, auto ty) {
  return al_put(impltypes, trlc, xan_append_fast(al_map_get_or(impltypes, trlc, nullptr), al_list(ty)));
}

/// Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function.
[[nodiscard]] AlVal xan_t9c_add_impl(auto f, auto traits, auto implset, auto implmeth, auto impltypes, auto mts) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  const auto ds = al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_is_pair(hdr) &&
    al_truthy(xan_proper_list_p(hdr)) &&
    (xan_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)))) {
    return al_cons(nullptr, "Invalid impl header: expected (impl (Trait Type) def ...)");
  } else if (!(al_has(traits, xan_t9c_lc(al_head(hdr))))) {
    return xan_err_cat("Impl for undeclared trait: ", al_str(al_head(hdr)));
  } else if (!(al_truthy(xan_t9c_env_type_p(al_nth(int64_t{1}, hdr), mts)))) {
    return xan_err_cat("Unmodelled trait type in impl of ", al_str(al_head(hdr)));
  } else if (al_has(implset, xan_t9c_impl_key(xan_t9c_lc(al_head(hdr)), xan_t9c_ty_key(al_nth(int64_t{1}, hdr))))) {
    return xan_err_cat(
      "Duplicate impl: ",
      xan_t9c_impl_key(xan_t9c_lc(al_head(hdr)), xan_t9c_ty_key(al_nth(int64_t{1}, hdr)))
    );
  } else if (al_is_null(ds)) {
    return xan_err_cat("Impl block declares no methods: ", al_str(al_head(hdr)));
  } else {
    const auto trlc = xan_t9c_lc(al_head(hdr));
    const auto tylc = xan_t9c_ty_key(al_nth(int64_t{1}, hdr));
    const auto trec = al_get(traits, trlc);
    return xan_let_ok(
      (pr(xan_t9c_parse_impl_defs(ds, trec, trlc, tylc, al_head(hdr), AlMap{}, implmeth)))(_c(xan_t9c_check_complete(al_at_c<2>(trec), al_head(pr), trlc, tylc)), fm(
        xan_t9c_fill_defaults(
          al_at_c<2>(trec),
          al_head(pr),
          trlc,
          tylc,
          al_nth(int64_t{1}, hdr),
          xan_t9c_lc(al_at_c<1>(trec)),
          al_tail(pr),
          mts
        )
      )),
      al_cons(true, std::vector<AlVal>{
        al_put(implset, xan_t9c_impl_key(trlc, tylc), true),
        fm,
        xan_t9c_add_impl_type(
          impltypes,
          trlc,
          al_if(al_is_sym(al_nth(int64_t{1}, hdr)), [&]() { return al_sym(tylc); }, [&]() { return al_nth(int64_t{1}, hdr); })
        ),
      })
    );
  }
}

/// Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
/// on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
[[nodiscard]] AlVal xan_t9c_ty_depth(auto ty) {
  if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)))) {
    return int64_t{0};
  } else {
    return al_fx_add(int64_t{1}, xan_t9c_ty_depth_list(al_tail(ty), int64_t{0}));
  }
}

/// Deepest component of a container type expression.
[[nodiscard]] AlVal xan_t9c_ty_depth_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto d = xan_t9c_ty_depth(al_head(xs));
    return xan_t9c_ty_depth_list(
      al_tail(xs),
      al_if((d > acc), [&]() { return d; }, [&]() { return acc; })
    );
  }
}

/// Deepest type a parameterized impl may be monomorphized at.
[[nodiscard]] AlVal xan_t9c_pimpl_depth_cap() {
  return int64_t{16};
}

/// Most monomorphic instances of parameterized impls one program may demand.
[[nodiscard]] AlVal xan_t9c_pimpl_cap() {
  return int64_t{64};
}

/// True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
/// element is a constraint list rather than the `(Trait Type)` header of a plain impl.
[[nodiscard]] AlVal xan_t9c_pimpl_form_p(auto f) {
  return al_and(
    al_is_pair(al_tail(f)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_head(al_tail(f))),
        [&]() -> AlVal {
          return al_and(
            xan_proper_list_p(al_head(al_tail(f))),
            [&]() -> AlVal {
              return al_is_pair(al_head(al_head(al_tail(f))));
            }
          );
        }
      );
    }
  );
}

/// True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
/// instance is ever selected with an unsolved parameter.
[[nodiscard]] AlVal xan_t9c_tvs_all_used_p(auto tvs, auto tmpl) {
  if (al_is_null(tvs)) {
    return true;
  } else if (!(al_truthy(xan_type_member_p(xan_t9c_lc(al_head(tvs)), xan_t9c_ty_tvs(tmpl, tvs, nullptr))))) {
    return nullptr;
  } else {
    return xan_t9c_tvs_all_used_p(al_tail(tvs), tmpl);
  }
}

/// Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record.
[[nodiscard]] AlVal xan_t9c_parse_pimpl(auto f, auto traits) {
  const auto cps = al_head(al_tail(f));
  const auto hdr = al_if(al_is_pair(al_tail(al_tail(f))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; });
  const auto ds = al_if(al_is_pair(al_tail(al_tail(f))), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return nullptr; });
  if (!(al_is_pair(hdr) &&
    al_truthy(xan_proper_list_p(hdr)) &&
    (xan_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return al_cons(nullptr, "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)");
  } else if (!(al_has(traits, xan_t9c_lc(al_head(hdr))))) {
    return xan_err_cat("Impl for undeclared trait: ", al_str(al_head(hdr)));
  } else if (al_is_null(ds)) {
    return xan_err_cat("Impl block declares no methods: ", al_str(al_head(hdr)));
  } else {
    return xan_let_ok(
      (hv(xan_t9c_parse_ghdr(cps, traits, al_head(hdr), AlMap{}, nullptr, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto tvs = al_at_c<0>(hv);
        const auto tmpl = al_nth(int64_t{1}, hdr);
        if (!al_is_null(al_at_c<2>(hv))) {
          return al_cons(nullptr, "A parameterized impl may not bind an effect parameter");
        } else if (al_is_null(tvs)) {
          return al_cons(nullptr, "A parameterized impl must bind at least one constrained type parameter");
        } else if (!(al_is_pair(tmpl) && al_truthy(xan_t9c_type_expr_p(tmpl)))) {
          return xan_err_cat(
            "A parameterized impl needs a container type in impl of ",
            al_str(al_head(hdr))
          );
        } else if (!(al_truthy(xan_t9c_tvs_all_used_p(tvs, tmpl)))) {
          return xan_err_cat(
            "Every type parameter must occur in the implemented type in impl of ",
            al_str(al_head(hdr))
          );
        } else {
          return xan_let_ok(
            (pr(
              xan_t9c_parse_impl_defs(
                ds,
                al_get(traits, xan_t9c_lc(al_head(hdr))),
                xan_t9c_lc(al_head(hdr)),
                xan_t9c_ty_key(tmpl),
                al_head(hdr),
                AlMap{},
                AlMap{}
              )
            ))(_c(
              xan_t9c_check_complete(
                al_at_c<2>(al_get(traits, xan_t9c_lc(al_head(hdr)))),
                al_head(pr),
                xan_t9c_lc(al_head(hdr)),
                xan_t9c_ty_key(tmpl)
              )
            )),
            al_cons(true, std::vector<AlVal>{
              xan_t9c_lc(al_head(hdr)),
              tvs,
              al_at_c<1>(hv),
              tmpl,
              ds,
              al_head(hdr),
            })
          );
        }
      }()
    );
  }
}

/// Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
/// impls sharing one would both match a single concrete type, so the later one is refused.
[[nodiscard]] AlVal xan_t9c_pimpl_key(auto pi) {
  return al_cat(al_at_c<0>(pi), "|", xan_t9c_ty_head(al_at_c<3>(pi)), "/", al_str(xan_proper_list_len(al_at_c<3>(pi))));
}

/// Reject a second parameterized impl whose type could match the same concrete types as an earlier one.
[[nodiscard]] AlVal xan_t9c_check_pimpl_overlap(auto pis, auto seen) {
  if (al_is_null(pis)) {
    return al_cons(true, nullptr);
  } else if (al_has(seen, xan_t9c_pimpl_key(al_head(pis)))) {
    return xan_err_cat("Overlapping parameterized impls for ", xan_t9c_pimpl_key(al_head(pis)));
  } else {
    return xan_t9c_check_pimpl_overlap(
      al_tail(pis),
      al_put(seen, xan_t9c_pimpl_key(al_head(pis)), true)
    );
  }
}

/// True when every type parameter of a parameterized impl was solved by matching its type.
[[nodiscard]] AlVal xan_t9c_bm_complete_p(auto tvs, auto bm) {
  if (al_is_null(tvs)) {
    return true;
  } else if (!(al_has(bm, xan_t9c_lc(al_head(tvs))))) {
    return nullptr;
  } else {
    return xan_t9c_bm_complete_p(al_tail(tvs), bm);
  }
}

/// True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
/// instance is built only where each element type already carries the impls its methods will call.
[[nodiscard]] AlVal xan_t9c_bounds_ok_p(auto tvs, auto trs, auto bm, auto implset) {
  if (al_is_null(tvs) || al_is_null(trs)) {
    return true;
  } else if (!(al_truthy(xan_t9c_has_all_impls(
    al_head(trs),
    xan_t9c_ty_key(al_get(bm, xan_t9c_lc(al_head(tvs)))),
    implset
  )))) {
    return nullptr;
  } else {
    return xan_t9c_bounds_ok_p(al_tail(tvs), al_tail(trs), bm, implset);
  }
}

/// Substitute solved type arguments through one impl member, covering its parameter types, its return type
/// and every type position its contracts and body hold.
[[nodiscard]] AlVal xan_t9c_subst_def(auto d, auto tymap, auto tvs, auto mts) {
  if (!(al_is_pair(d) &&
    al_truthy(xan_proper_list_p(d)) &&
    (xan_proper_list_len(d) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_nth(int64_t{2}, d))))) {
    return d;
  } else {
    return al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(xan_t9c_subst_params(al_nth(int64_t{2}, d), tymap, nullptr, mts), xan_t9c_subst_tail(al_tail(al_tail(al_tail(d))), tymap, tvs, mts))));
  }
}

/// Substitute through every member of a parameterized impl block.
[[nodiscard]] AlVal xan_t9c_subst_defs(auto ds, auto tymap, auto tvs, auto mts, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xan_t9c_subst_defs(
      al_tail(ds),
      tymap,
      tvs,
      mts,
      al_cons(xan_t9c_subst_def(al_head(ds), tymap, tvs, mts), acc)
    );
  }
}

/// Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
/// type does not match its template or its element types do not carry the bounds it declares.
[[nodiscard]] AlVal xan_t9c_pimpl_try(auto pi, auto ty, auto traits, auto implset, auto implmeth, auto impltypes, auto genkeys, auto mts) {
  if (al_has(genkeys, xan_t9c_impl_key(al_at_c<0>(pi), xan_t9c_ty_key(ty))) ||
    (xan_t9c_ty_depth(ty) > xan_t9c_pimpl_depth_cap())) {
    return al_cons(true, nullptr);
  } else {
    const auto u = xan_t9c_unify_ty(al_at_c<3>(pi), ty, al_at_c<1>(pi), AlMap{});
    if (al_is_null(al_head(u)) ||
      (!(al_truthy(xan_t9c_bm_complete_p(al_at_c<1>(pi), al_tail(u))))) ||
      (!(al_equal(xan_t9c_ty_key(xan_t9c_subst_ty(al_at_c<3>(pi), al_tail(u))), xan_t9c_ty_key(ty)))) ||
      (!(al_truthy(xan_t9c_bounds_ok_p(al_at_c<1>(pi), al_at_c<2>(pi), al_tail(u), implset))))) {
      return al_cons(true, nullptr);
    } else if (al_has(implset, xan_t9c_impl_key(al_at_c<0>(pi), xan_t9c_ty_key(ty)))) {
      return xan_err_cat(
        "Overlapping parameterized and concrete impls for ",
        xan_t9c_impl_key(al_at_c<0>(pi), xan_t9c_ty_key(ty))
      );
    } else {
      return xan_t9c_add_impl(
        al_cons(al_sym("impl"), al_cons(al_list(al_at_c<5>(pi), ty), xan_t9c_subst_defs(al_at_c<4>(pi), al_tail(u), al_at_c<1>(pi), mts, nullptr))),
        traits,
        implset,
        implmeth,
        impltypes,
        mts
      );
    }
  }
}

/// Try every demanded type against one parameterized impl, accumulating the instances it produces.
[[nodiscard]] AlVal xan_t9c_pimpl_tys(auto pi, auto tys, auto traits, auto st, auto mts) {
  if (al_is_null(tys)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (r(
        xan_t9c_pimpl_try(
          pi,
          al_head(tys),
          traits,
          al_at_c<0>(st),
          al_at_c<1>(st),
          al_at_c<2>(st),
          al_at_c<6>(st),
          mts
        )
      ))(),
      [&]() -> AlVal {
        if (al_is_null(r)) {
          return xan_t9c_pimpl_tys(pi, al_tail(tys), traits, st, mts);
        } else if (al_at_c<3>(st) >= xan_t9c_pimpl_cap()) {
          return al_cons(nullptr, "Too many monomorphic instances of parameterized impls (limit 64)");
        } else {
          return xan_t9c_pimpl_tys(
            pi,
            al_tail(tys),
            traits,
            std::vector<AlVal>{
              al_at_c<0>(r),
              al_at_c<1>(r),
              al_at_c<2>(r),
              al_fx_add(al_at_c<3>(st), int64_t{1}),
              true,
              al_cons(al_cons(al_at_c<0>(pi), xan_t9c_ty_key(al_head(tys))), al_at_c<5>(st)),
              al_put(al_at_c<6>(st), xan_t9c_impl_key(al_at_c<0>(pi), xan_t9c_ty_key(al_head(tys))), true),
            },
            mts
          );
        }
      }()
    );
  }
}

/// One monomorphization round over every parameterized impl.
[[nodiscard]] AlVal xan_t9c_pimpl_round(auto pis, auto tys, auto traits, auto st, auto mts) {
  if (al_is_null(pis)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (r(xan_t9c_pimpl_tys(al_head(pis), tys, traits, st, mts)))(),
      xan_t9c_pimpl_round(al_tail(pis), tys, traits, r, mts)
    );
  }
}

/// Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
/// `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
/// and the rounds stop at the depth cap or as soon as one adds nothing.
[[nodiscard]] AlVal xan_t9c_pimpl_fix(auto pis, auto tys, auto traits, auto st, auto mts, auto fuel) {
  if (al_is_null(pis) || (fuel <= int64_t{0})) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (r(
        xan_t9c_pimpl_round(
          pis,
          tys,
          traits,
          std::vector<AlVal>{
            al_at_c<0>(st),
            al_at_c<1>(st),
            al_at_c<2>(st),
            al_at_c<3>(st),
            nullptr,
            al_at_c<5>(st),
            al_at_c<6>(st),
          },
          mts
        )
      ))(),
      al_if(al_is_null(al_at_c<4>(r)), [&]() { return al_cons(true, r); }, [&]() { return xan_t9c_pimpl_fix(pis, tys, traits, r, mts, al_fx_sub(fuel, int64_t{1})); })
    );
  }
}

/// Record one candidate receiver type and, so a nested instance can be built from the inside out, every
/// container type nested inside it.
[[nodiscard]] AlVal xan_t9c_demand_add(auto ty, auto acc) {
  if ((!al_is_pair(ty)) ||
    (!al_truthy(xan_t9c_type_expr_p(ty))) ||
    al_truthy(xan_t9c_ty_mem_p(ty, acc))) {
    return acc;
  } else {
    return xan_t9c_demand_add_list(al_tail(ty), al_cons(ty, acc));
  }
}

/// Walk the components of a collected type, recording the container types nested in it.
[[nodiscard]] AlVal xan_t9c_demand_add_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_t9c_demand_add_list(al_tail(xs), xan_t9c_demand_add(al_head(xs), acc));
  }
}

/// Collect every container type expression a program mentions, the only receiver types a trait call can
/// resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
/// carry no impl, simply builds nothing.
[[nodiscard]] AlVal xan_t9c_collect_demand(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    if (al_is_vec(e)) {
      return xan_t9c_collect_demand(
        xan_t9c_push_vec(e, al_fx_sub(al_len(e), int64_t{1}), al_tail(stk)),
        acc
      );
    } else if (!al_is_pair(e)) {
      return xan_t9c_collect_demand(al_tail(stk), acc);
    } else if (!al_truthy(xan_proper_list_p(e))) {
      return xan_t9c_collect_demand(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), acc);
    } else {
      return xan_t9c_collect_demand(
        xan_rev_append(e, al_tail(stk)),
        al_if(al_truthy(xan_t9c_container_ty_p(e)), [&]() { return xan_t9c_demand_add(e, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// True for a readable container type expression, the shape a parameterized impl's template can match.
[[nodiscard]] AlVal xan_t9c_container_ty_p(auto e) {
  return al_and(
    xan_t9c_type_expr_p(e),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto h = xan_t9c_ty_head(e);
        return (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec") || al_equal(h, "pair"));
      }();
    }
  );
}

/// Detect a &rest parameter, which monomorphization does not model.
[[nodiscard]] AlVal xan_t9c_rest_param_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_sym(al_head(ps)) && al_equal(xan_t9c_lc(al_head(ps)), "&rest")) {
    return true;
  } else {
    return xan_t9c_rest_param_p(al_tail(ps));
  }
}

/// Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
[[nodiscard]] AlVal xan_t9c_parse_trait_bounds(auto ts, auto traits, auto seen, auto ctx, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto tr = al_head(ts);
    if (!al_truthy(xan_name_sym_p(tr))) {
      return xan_err_cat("Malformed trait constraint in ", ctx);
    } else if (!(al_has(traits, xan_t9c_lc(tr)))) {
      return xan_err_cat("Undeclared trait constraint in ", al_cat(ctx, al_cat(": ", al_str(tr))));
    } else if (al_has(seen, xan_t9c_lc(tr))) {
      return xan_err_cat("Duplicate trait constraint in ", al_cat(ctx, al_cat(": ", al_str(tr))));
    } else {
      const auto tlc = xan_t9c_lc(tr);
      return xan_t9c_parse_trait_bounds(
        al_tail(ts),
        traits,
        al_put(seen, tlc, true),
        ctx,
        al_cons(tlc, acc)
      );
    }
  }
}

/// Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
/// declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
/// monomorphic instance is built only at types implementing the whole chain.
[[nodiscard]] AlVal xan_t9c_parse_bounds_closed(auto ts, auto traits, auto ctx) {
  return xan_let_ok(
    (bs(xan_t9c_parse_trait_bounds(ts, traits, AlMap{}, ctx, nullptr)))(),
    al_cons(true, xan_t9c_super_closure(bs, traits))
  );
}

/// Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds.
[[nodiscard]] AlVal xan_t9c_parse_ghdr(auto ps, auto traits, auto gname, auto seen, auto tvs, auto trs, auto eps) {
  if (al_is_null(ps)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(tvs), al_reverse(trs), al_reverse(eps)});
  } else {
    const auto p = al_head(ps);
    const auto ctx = al_cat("constrained generic ", al_str(gname));
    if (al_is_sym(p) && al_truthy(xan_sym_bang_p(p))) {
      if (!al_truthy(xan_eff_var_p(p))) {
        return xan_err_cat("Invalid effect parameter in ", ctx);
      } else if (al_has(seen, xan_t9c_lc(p))) {
        return xan_err_cat("Duplicate effect parameter in ", ctx);
      } else {
        return xan_t9c_parse_ghdr(
          al_tail(ps),
          traits,
          gname,
          al_put(seen, xan_t9c_lc(p), true),
          tvs,
          trs,
          al_cons(p, eps)
        );
      }
    } else if (al_is_sym(p)) {
      return xan_err_cat("Every value type parameter must carry a trait constraint in ", ctx);
    } else if (!(al_is_pair(p) &&
      al_truthy(xan_proper_list_p(p)) &&
      (xan_proper_list_len(p) >= int64_t{2}) &&
      al_is_sym(al_head(p)))) {
      return xan_err_cat("Malformed type parameter constraint in ", ctx);
    } else if (al_is_null(al_head(p)) ||
      al_eq(al_head(p), true) ||
      al_truthy(xan_sym_bang_p(al_head(p))) ||
      al_truthy(xan_has_slash_p(al_str(al_head(p)))) ||
      al_truthy(xan_builtin_type_name_p(xan_t9c_lc(al_head(p))))) {
      return xan_err_cat("Invalid constrained type parameter in ", ctx);
    } else if (al_has(seen, xan_t9c_lc(al_head(p)))) {
      return xan_err_cat("Duplicate type parameter in ", ctx);
    } else {
      return xan_let_ok(
        (bnds(xan_t9c_parse_bounds_closed(al_tail(p), traits, ctx)))(),
        xan_t9c_parse_ghdr(
          al_tail(ps),
          traits,
          gname,
          al_put(seen, xan_t9c_lc(al_head(p)), true),
          al_cons(al_head(p), tvs),
          al_cons(bnds, trs),
          eps
        )
      );
    }
  }
}

/// Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record.
[[nodiscard]] AlVal xan_t9c_parse_generic(auto f, auto traits) {
  const auto hdr = al_head(al_tail(f));
  const auto gname = xan_t9c_hdr_name(hdr);
  const auto ps = al_nth(int64_t{2}, f);
  if (al_is_null(gname) || al_eq(gname, true) || al_truthy(xan_has_slash_p(al_str(gname)))) {
    return al_cons(nullptr, "Invalid constrained generic function name");
  } else if (al_truthy(xan_t9c_reserved_name_p(gname))) {
    return xan_err_cat(
      "A constrained generic may not redefine a builtin or special name: ",
      al_str(gname)
    );
  } else if (!al_truthy(xan_proper_list_p(ps))) {
    return xan_err_cat("Malformed parameter list in constrained generic ", al_str(gname));
  } else if (al_truthy(xan_t9c_rest_param_p(ps))) {
    return xan_err_cat("&rest is not supported in constrained generic ", al_str(gname));
  } else {
    return xan_let_ok(
      (hv(xan_t9c_parse_ghdr(al_tail(hdr), traits, gname, AlMap{}, nullptr, nullptr, nullptr)))(),
      al_cons(true, std::vector<AlVal>{
        al_head(f),
        gname,
        al_at_c<0>(hv),
        al_at_c<1>(hv),
        al_at_c<2>(hv),
        ps,
        al_tail(al_tail(al_tail(f))),
      })
    );
  }
}

/// Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
/// type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
[[nodiscard]] AlVal xan_t9c_ret_ref_p(auto rt, auto tvs, auto mts) {
  return al_and(
    al_is_pair(rt),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(rt),
        [&]() -> AlVal {
          return al_and(
            (xan_proper_list_len(rt) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(rt)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(al_tail(rt))),
                    [&]() -> AlVal {
                      return al_or(
                        xan_t9c_modeled_type_p(al_head(rt), mts),
                        [&]() -> AlVal {
                          return al_and((!al_is_null(tvs)), [&]() -> AlVal { return xan_t9c_member_lc_p(al_head(rt), tvs); });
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

/// Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched.
[[nodiscard]] AlVal xan_t9c_ret_base(auto rt, auto tvs, auto mts) {
  if (al_truthy(xan_t9c_ret_ref_p(rt, tvs, mts))) {
    return al_head(rt);
  } else {
    return rt;
  }
}

/// Declared return type of a plain def form, container types included, or nil when it declares none or is
/// itself parameterized: a parametric def is typed from its signature record, never from an open return type.
[[nodiscard]] AlVal xan_t9c_def_ret(auto f, auto mts) {
  const auto tail = al_tail(al_tail(al_tail(f)));
  if (al_is_pair(tail) &&
    al_truthy(xan_arrow_sym_p(al_head(tail))) &&
    al_is_pair(al_tail(tail)) &&
    al_is_sym(al_head(al_tail(f)))) {
    const auto base = xan_t9c_ret_base(al_head(al_tail(tail)), nullptr, mts);
    if (al_truthy(xan_t9c_type_expr_p(base))) {
      return base;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// A struct field spec must be a typed (name type) pair before its operator names can be derived.
[[nodiscard]] AlVal xan_t9c_fieldspecs_ok_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (!al_is_pair(es)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(es)) &&
    al_truthy(xan_proper_list_p(al_head(es))) &&
    (xan_proper_list_len(al_head(es)) >= int64_t{2}) &&
    al_is_sym(al_head(al_head(es))))) {
    return nullptr;
  } else {
    return xan_t9c_fieldspecs_ok_p(al_tail(es));
  }
}

/// Accessor names a data variant's fields introduce.
[[nodiscard]] AlVal xan_t9c_var_field_names(auto vlc, auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    return xan_t9c_var_field_names(
      vlc,
      al_tail(fs),
      al_cons(al_sym(al_cat(vlc, "-", xan_t9c_lc(al_head(al_head(fs))))), acc)
    );
  }
}

/// Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
/// An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
[[nodiscard]] AlVal xan_t9c_data_names(auto vars, auto acc) {
  if (al_is_null(vars)) {
    return al_cons(true, acc);
  } else if (al_is_sym(al_head(vars)) && (!al_is_null(al_head(vars)))) {
    return xan_t9c_data_names(
      al_tail(vars),
      al_cons(al_sym(al_cat(xan_t9c_lc(al_head(vars)), "-p")), al_cons(al_head(vars), acc))
    );
  } else if (al_is_pair(al_head(vars)) &&
    al_truthy(xan_proper_list_p(al_head(vars))) &&
    al_is_sym(al_head(al_head(vars))) &&
    al_truthy(xan_t9c_fieldspecs_ok_p(al_tail(al_head(vars))))) {
    const auto vlc = xan_t9c_lc(al_head(al_head(vars)));
    return xan_t9c_data_names(
      al_tail(vars),
      xan_t9c_var_field_names(
        vlc,
        al_tail(al_head(vars)),
        al_cons(al_sym(al_cat(vlc, "-p")), al_cons(al_head(al_head(vars)), acc))
      )
    );
  } else {
    return al_cons(nullptr, "Unsupported data variant shape in a program that declares traits");
  }
}

/// Every call head a top-level declaration introduces, so no trait method or generic can capture one.
/// Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
[[nodiscard]] AlVal xan_t9c_decl_names(auto f) {
  const auto hd = al_head(f);
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  const auto nm = xan_t9c_hdr_name(hdr);
  const auto rest = al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; });
  if (al_is_null(nm)) {
    return al_cons(true, nullptr);
  } else if (al_eq(hd, al_sym("data"))) {
    return xan_t9c_data_names(rest, al_list(nm, al_sym(al_cat(xan_t9c_lc(nm), "-p"))));
  } else if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
    if (al_truthy(xan_t9c_fieldspecs_ok_p(rest))) {
      return al_cons(true, al_cons(nm, xan_struct_op_syms(nm, rest)));
    } else {
      return al_cons(nullptr, "Unsupported struct field shape in a program that declares traits");
    }
  } else {
    return al_cons(true, al_list(nm));
  }
}

/// Names a module body contributes to the top level once it is flattened or imported unqualified.
[[nodiscard]] AlVal xan_t9c_module_names(auto body, auto acc) {
  if (al_is_null(body)) {
    return al_cons(true, acc);
  } else {
    const auto f = al_head(body);
    if (!(al_is_pair(f) && al_truthy(xan_proper_list_p(f)) && al_is_sym(al_head(f)))) {
      return xan_t9c_module_names(al_tail(body), acc);
    } else if (al_eq(al_head(f), al_sym("export")) || al_eq(al_head(f), al_sym("export-c"))) {
      return xan_t9c_module_names(al_tail(body), xan_rev_append(al_tail(f), acc));
    } else if (al_truthy(xan_def_head_p(al_head(f))) ||
      al_eq(al_head(f), al_sym("struct")) ||
      al_eq(al_head(f), al_sym("defstruct")) ||
      al_eq(al_head(f), al_sym("data")) ||
      al_eq(al_head(f), al_sym("type")) ||
      al_eq(al_head(f), al_sym("extern-c"))) {
      return xan_let_ok(
        ns(xan_t9c_decl_names(f))(),
        xan_t9c_module_names(al_tail(body), xan_rev_append(ns, acc))
      );
    } else {
      return xan_t9c_module_names(al_tail(body), acc);
    }
  }
}

/// Record declaration-introduced names in the clash table with no return type, so they only ever fail closed.
[[nodiscard]] AlVal xan_t9c_add_decl_names(auto syms, auto defret) {
  if (al_is_null(syms)) {
    return defret;
  } else {
    return xan_t9c_add_decl_names(
      al_tail(syms),
      al_if(al_is_sym(al_head(syms)), [&]() { return al_put(defret, xan_t9c_lc(al_head(syms)), al_cons(nullptr, nullptr)); }, [&]() { return defret; })
    );
  }
}

/// Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level.
[[nodiscard]] AlVal xan_t9c_collect_loop(auto forms, auto traits, auto mmap, auto implset, auto implmeth, auto impltypes, auto gmap, auto defret, auto smap, auto mts) {
  if (al_is_null(forms)) {
    return al_cons(true, std::vector<AlVal>{traits, mmap, implset, implmeth, impltypes, gmap, defret, smap});
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_truthy(xan_proper_list_p(f)) && al_is_sym(al_head(f)))) {
      return xan_t9c_collect_loop(
        al_tail(forms),
        traits,
        mmap,
        implset,
        implmeth,
        impltypes,
        gmap,
        defret,
        smap,
        mts
      );
    } else if (al_eq(al_head(f), al_sym("trait"))) {
      return xan_let_ok(
        (tr(xan_t9c_add_trait(f, traits, mmap, mts)))(),
        xan_t9c_collect_loop(
          al_tail(forms),
          al_head(tr),
          al_tail(tr),
          implset,
          implmeth,
          impltypes,
          gmap,
          defret,
          smap,
          mts
        )
      );
    } else if (al_eq(al_head(f), al_sym("impl")) && al_truthy(xan_t9c_pimpl_form_p(f))) {
      return xan_t9c_collect_loop(
        al_tail(forms),
        traits,
        mmap,
        implset,
        implmeth,
        impltypes,
        gmap,
        defret,
        smap,
        mts
      );
    } else if (al_eq(al_head(f), al_sym("impl"))) {
      return xan_let_ok(
        (ir(xan_t9c_add_impl(f, traits, implset, implmeth, impltypes, mts)))(),
        xan_t9c_collect_loop(
          al_tail(forms),
          traits,
          mmap,
          al_at_c<0>(ir),
          al_at_c<1>(ir),
          al_at_c<2>(ir),
          gmap,
          defret,
          smap,
          mts
        )
      );
    } else if (al_eq(al_head(f), al_sym("struct")) ||
      al_eq(al_head(f), al_sym("defstruct")) ||
      al_eq(al_head(f), al_sym("data")) ||
      al_eq(al_head(f), al_sym("type")) ||
      al_eq(al_head(f), al_sym("extern-c")) ||
      al_eq(al_head(f), al_sym("export")) ||
      al_eq(al_head(f), al_sym("export-c")) ||
      al_eq(al_head(f), al_sym("import"))) {
      return xan_let_ok(
        (ns(al_if((al_eq(al_head(f), al_sym("export")) || al_eq(al_head(f), al_sym("export-c"))), [&]() { return al_cons(true, al_tail(f)); }, [&]() { return xan_t9c_decl_names(f); })))(),
        xan_t9c_collect_loop(
          al_tail(forms),
          traits,
          mmap,
          implset,
          implmeth,
          impltypes,
          gmap,
          xan_t9c_add_decl_names(ns, defret),
          smap,
          mts
        )
      );
    } else if (al_eq(al_head(f), al_sym("module"))) {
      return xan_let_ok(
        (ns(xan_t9c_module_names(al_tail(al_tail(f)), nullptr)))(),
        xan_t9c_collect_loop(
          al_tail(forms),
          traits,
          mmap,
          implset,
          implmeth,
          impltypes,
          gmap,
          xan_t9c_add_decl_names(al_cons(xan_t9c_hdr_name(al_head(al_tail(f))), ns), defret),
          smap,
          mts
        )
      );
    } else if (al_truthy(xan_def_head_p(al_head(f))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xan_t9c_constrained_hdr_p(al_head(al_tail(f))))) {
      return xan_let_ok(
        (g(xan_t9c_parse_generic(f, traits)))(),
        [&]() -> AlVal {
          if (al_has(gmap, xan_t9c_lc(al_at_c<1>(g)))) {
            return xan_err_cat("Duplicate constrained generic: ", al_str(al_at_c<1>(g)));
          } else {
            return xan_t9c_collect_loop(
              al_tail(forms),
              traits,
              mmap,
              implset,
              implmeth,
              impltypes,
              al_put(gmap, xan_t9c_lc(al_at_c<1>(g)), g),
              defret,
              smap,
              mts
            );
          }
        }()
      );
    } else if (al_truthy(xan_def_head_p(al_head(f))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      (!al_is_null(xan_t9c_hdr_name(al_head(al_tail(f)))))) {
      return xan_t9c_collect_loop(
        al_tail(forms),
        traits,
        mmap,
        implset,
        implmeth,
        impltypes,
        gmap,
        al_put(defret, xan_t9c_lc(xan_t9c_hdr_name(al_head(al_tail(f)))), xan_t9c_def_ret(f, mts)),
        xan_t9c_add_sig(f, smap, mts),
        mts
      );
    } else {
      return xan_t9c_collect_loop(
        al_tail(forms),
        traits,
        mmap,
        implset,
        implmeth,
        impltypes,
        gmap,
        defret,
        smap,
        mts
      );
    }
  }
}

/// Collect and validate every parameterized impl template of a program, in declaration order.
[[nodiscard]] AlVal xan_t9c_collect_pimpls(auto forms, auto traits, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) &&
      al_truthy(xan_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("impl")) &&
      al_truthy(xan_t9c_pimpl_form_p(f)))) {
      return xan_t9c_collect_pimpls(al_tail(forms), traits, acc);
    } else {
      return xan_let_ok(
        (pi(xan_t9c_parse_pimpl(f, traits)))(),
        xan_t9c_collect_pimpls(al_tail(forms), traits, al_cons(pi, acc))
      );
    }
  }
}

/// Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
/// them, so an instance of a parameterized impl is verified exactly like a hand-written one.
[[nodiscard]] AlVal xan_t9c_emit_geninsts(auto pairs, auto gt, auto acc) {
  if (al_is_null(pairs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto trlc = al_head(al_head(pairs));
    const auto tylc = al_tail(al_head(pairs));
    const auto trec = al_get(xan_t9c_gt_traits(gt), trlc);
    return xan_let_ok(
      (ds(xan_t9c_emit_impl(al_at_c<2>(trec), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, nullptr)))(),
      xan_t9c_emit_geninsts(al_tail(pairs), gt, xan_rev_append(ds, acc))
    );
  }
}

/// Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
/// shape this pass does not read, which leaves the definition without a signature and its calls untyped.
[[nodiscard]] AlVal xan_t9c_hdr_tvs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (!al_truthy(xan_name_sym_p(al_head(xs)))) {
    return nullptr;
  } else if (al_truthy(xan_sym_bang_p(al_head(xs)))) {
    return xan_t9c_hdr_tvs(al_tail(xs), acc);
  } else {
    return xan_t9c_hdr_tvs(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Index one plain parametric def's signature, so a call through it types its result from the call site:
/// `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
[[nodiscard]] AlVal xan_t9c_add_sig(auto f, auto smap, auto mts) {
  const auto hdr = al_head(al_tail(f));
  const auto nm = xan_t9c_hdr_name(hdr);
  const auto tvs = al_if((al_is_pair(hdr) && al_truthy(xan_proper_list_p(hdr))), [&]() { return xan_t9c_hdr_tvs(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
  const auto ps = al_nth(int64_t{2}, f);
  const auto tail = al_tail(al_tail(al_tail(f)));
  const auto rt = al_if((al_is_pair(tail) && al_truthy(xan_arrow_sym_p(al_head(tail))) && al_is_pair(al_tail(tail))), [&]() { return xan_t9c_ret_base(al_head(al_tail(tail)), tvs, mts); }, [&]() { return nullptr; });
  if (al_is_null(nm) ||
    al_is_null(tvs) ||
    al_is_null(rt) ||
    (!al_truthy(xan_proper_list_p(ps))) ||
    (!al_truthy(xan_t9c_type_expr_p(rt)))) {
    return smap;
  } else {
    return al_put(smap, xan_t9c_lc(nm), std::vector<AlVal>{tvs, ps, rt});
  }
}

/// Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous.
[[nodiscard]] AlVal xan_t9c_check_name_clashes(auto keys, auto other, auto what) {
  if (al_is_null(keys)) {
    return al_cons(true, nullptr);
  } else if (al_has(other, al_head(keys))) {
    return xan_err_cat(al_cat(what, " name collides with another definition: "), al_head(keys));
  } else {
    return xan_t9c_check_name_clashes(al_tail(keys), other, what);
  }
}

/// Prefix one concrete type onto every tuple of the remaining constraints.
[[nodiscard]] AlVal xan_t9c_tuple_cons(auto ty, auto rest, auto acc) {
  if (al_is_null(rest)) {
    return acc;
  } else {
    return xan_t9c_tuple_cons(ty, al_tail(rest), al_cons(al_cons(ty, al_head(rest)), acc));
  }
}

/// Join one constraint's impl types with the tuples of the remaining constraints.
[[nodiscard]] AlVal xan_t9c_tuple_join(auto tys, auto rest, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xan_t9c_tuple_join(al_tail(tys), rest, xan_t9c_tuple_cons(al_head(tys), rest, acc));
  }
}

/// Filter a candidate concrete type list to those that also appear in `other`, preserving order.
[[nodiscard]] AlVal xan_t9c_filter_types(auto tys, auto other, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else if (al_truthy(xan_t9c_ty_mem_p(al_head(tys), other))) {
    return xan_t9c_filter_types(al_tail(tys), other, al_cons(al_head(tys), acc));
  } else {
    return xan_t9c_filter_types(al_tail(tys), other, acc);
  }
}

/// Concrete types implementing every trait in `tr-list`, in declaration order of the first trait.
[[nodiscard]] AlVal xan_t9c_intersect_types_loop(auto trs, auto impltypes, auto cur) {
  if (al_is_null(trs) || al_is_null(cur)) {
    return cur;
  } else {
    return xan_t9c_intersect_types_loop(
      al_tail(trs),
      impltypes,
      xan_t9c_filter_types(cur, al_map_get_or(impltypes, al_head(trs), nullptr), nullptr)
    );
  }
}

/// Concrete types satisfying all trait bounds of one constrained type parameter.
[[nodiscard]] AlVal xan_t9c_intersect_types(auto tr_list, auto impltypes) {
  if (al_is_null(tr_list)) {
    return nullptr;
  } else {
    return xan_t9c_intersect_types_loop(
      al_tail(tr_list),
      impltypes,
      al_map_get_or(impltypes, al_head(tr_list), nullptr)
    );
  }
}

/// Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified.
[[nodiscard]] AlVal xan_t9c_tuples(auto trs, auto impltypes) {
  if (al_is_null(trs)) {
    return al_list(nullptr);
  } else {
    return xan_t9c_tuple_join(
      xan_t9c_intersect_types(al_head(trs), impltypes),
      xan_t9c_tuples(al_tail(trs), impltypes),
      nullptr
    );
  }
}

/// Every constraint set of a generic needs at least one concrete type implementing all its traits.
[[nodiscard]] AlVal xan_t9c_check_constraints(auto trs, auto impltypes, auto gname) {
  if (al_is_null(trs)) {
    return al_cons(true, nullptr);
  } else if (al_is_null(xan_t9c_intersect_types(al_head(trs), impltypes))) {
    return xan_err_cat(
      "Missing impl for trait constraint ",
      al_cat(al_head(al_head(trs)), al_cat(" of ", al_str(gname)))
    );
  } else {
    return xan_t9c_check_constraints(al_tail(trs), impltypes, gname);
  }
}

/// Bind a generic's type variables to one concrete tuple for substitution.
[[nodiscard]] AlVal xan_t9c_bind_tymap(auto tvs, auto tys, auto acc) {
  if (al_is_null(tvs) || al_is_null(tys)) {
    return acc;
  } else {
    return xan_t9c_bind_tymap(
      al_tail(tvs),
      al_tail(tys),
      al_put(acc, xan_t9c_lc(al_head(tvs)), al_head(tys))
    );
  }
}

/// Substitute concrete types for type variables inside one type expression.
[[nodiscard]] AlVal xan_t9c_subst_ty(auto ty, auto tymap) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_map_get_or(tymap, xan_t9c_lc(ty), ty);
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    return xan_t9c_subst_ty_list(ty, tymap, nullptr);
  } else {
    return ty;
  }
}

/// Substitute inside each element of a compound type expression.
[[nodiscard]] AlVal xan_t9c_subst_ty_list(auto tys, auto tymap, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xan_t9c_subst_ty_list(
      al_tail(tys),
      tymap,
      al_cons(xan_t9c_subst_ty(al_head(tys), tymap), acc)
    );
  }
}

/// Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched.
[[nodiscard]] AlVal xan_t9c_subst_params(auto ps, auto tymap, auto acc, auto mts) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xan_t9c_subst_params(
      al_tail(ps),
      tymap,
      al_cons([&]() -> AlVal {
        if (al_is_pair(p) &&
          al_truthy(xan_proper_list_p(p)) &&
          (xan_proper_list_len(p) == int64_t{2}) &&
          al_is_sym(al_head(p))) {
          return al_list(al_head(p), xan_t9c_subst_ty(al_nth(int64_t{1}, p), tymap));
        } else if (al_is_pair(p) &&
          al_truthy(xan_proper_list_p(p)) &&
          (xan_proper_list_len(p) == int64_t{3}) &&
          al_is_sym(al_head(p))) {
          return al_list(
            al_head(p),
            xan_t9c_subst_ty(al_nth(int64_t{1}, p), tymap),
            xan_t9c_subst_body(al_nth(int64_t{2}, p), tymap, mts)
          );
        } else {
          return p;
        }
      }(), acc),
      mts
    );
  }
}

/// Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas.
[[nodiscard]] AlVal xan_t9c_subst_binds(auto bs, auto tymap, auto acc, auto mts) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    return xan_t9c_subst_binds(
      al_tail(bs),
      tymap,
      al_cons([&]() -> AlVal {
        if (al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) == int64_t{2})) {
          return al_list(
            [&]() -> AlVal {
              if (al_is_pair(al_head(b)) &&
                al_truthy(xan_proper_list_p(al_head(b))) &&
                (xan_proper_list_len(al_head(b)) == int64_t{2}) &&
                al_is_sym(al_head(al_head(b)))) {
                return al_list(al_head(al_head(b)), xan_t9c_subst_ty(al_nth(int64_t{1}, al_head(b)), tymap));
              } else {
                return al_head(b);
              }
            }(),
            xan_t9c_subst_body(al_nth(int64_t{1}, b), tymap, mts)
          );
        } else {
          return b;
        }
      }(), acc),
      mts
    );
  }
}

/// Substitute type variables in the type positions of a body expression, never touching value symbols so a
/// binder that happens to share a type variable's name keeps its meaning.
[[nodiscard]] AlVal xan_t9c_subst_body(auto e, auto tymap, auto mts) {
  if (!al_is_pair(e)) {
    return e;
  } else if (!al_truthy(xan_proper_list_p(e))) {
    return e;
  } else if (!al_is_sym(al_head(e))) {
    return xan_t9c_subst_body_list(e, tymap, nullptr, mts);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return e;
  } else if ((al_eq(al_head(e), al_sym("let")) ||
      al_eq(al_head(e), al_sym("let*")) ||
      al_eq(al_head(e), al_sym("par-let"))) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return al_cons(al_head(e), al_cons(xan_t9c_subst_binds(al_head(al_tail(e)), tymap, nullptr, mts), xan_t9c_subst_body_list(al_tail(al_tail(e)), tymap, nullptr, mts)));
  } else if ((al_eq(al_head(e), al_sym("bind")) || al_eq(al_head(e), al_sym("mv-let"))) &&
    (xan_proper_list_len(e) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return al_cons(al_head(e), al_cons(xan_t9c_subst_params(al_head(al_tail(e)), tymap, nullptr, mts), al_cons(xan_t9c_subst_body(al_nth(int64_t{2}, e), tymap, mts), xan_t9c_subst_body_list(al_tail(al_tail(al_tail(e))), tymap, nullptr, mts))));
  } else if (al_eq(al_head(e), al_sym("lambda")) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return al_cons(al_head(e), al_cons(xan_t9c_subst_params(al_head(al_tail(e)), tymap, nullptr, mts), xan_t9c_subst_tail(al_tail(al_tail(e)), tymap, nullptr, mts)));
  } else {
    return xan_t9c_subst_body_list(e, tymap, nullptr, mts);
  }
}

/// Substitute inside each element of a body form list.
[[nodiscard]] AlVal xan_t9c_subst_body_list(auto es, auto tymap, auto acc, auto mts) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xan_t9c_subst_body_list(
      al_tail(es),
      tymap,
      al_cons(xan_t9c_subst_body(al_head(es), tymap, mts), acc),
      mts
    );
  }
}

/// Substitute type variables across a def tail, covering plain and refined return types and body type positions.
[[nodiscard]] AlVal xan_t9c_subst_tail(auto tail, auto tymap, auto tvs, auto mts) {
  if (al_is_pair(tail) && al_truthy(xan_arrow_sym_p(al_head(tail))) && al_is_pair(al_tail(tail))) {
    const auto rt = al_head(al_tail(tail));
    return al_cons(al_head(tail), al_cons([&]() -> AlVal {
      if (al_truthy(xan_t9c_ret_ref_p(rt, tvs, mts))) {
        return al_list(
          xan_t9c_subst_ty(al_head(rt), tymap),
          xan_t9c_subst_body(al_head(al_tail(rt)), tymap, mts)
        );
      } else {
        return xan_t9c_subst_ty(rt, tymap);
      }
    }(), xan_t9c_subst_body_list(al_tail(al_tail(tail)), tymap, nullptr, mts)));
  } else {
    return xan_t9c_subst_body_list(tail, tymap, nullptr, mts);
  }
}

/// Declared return base type of a constrained generic, before substitution.
[[nodiscard]] AlVal xan_t9c_gret(auto g, auto mts) {
  const auto tail = al_at_c<6>(g);
  if (al_is_pair(tail) && al_truthy(xan_arrow_sym_p(al_head(tail))) && al_is_pair(al_tail(tail))) {
    return xan_t9c_ret_base(al_head(al_tail(tail)), al_at_c<2>(g), mts);
  } else {
    return nullptr;
  }
}

/// Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
/// deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
[[nodiscard]] AlVal xan_t9c_bool_op_p(auto s) {
  return (al_equal(s, "not") ||
    al_equal(s, "null") ||
    al_equal(s, "=") ||
    al_equal(s, "<") ||
    al_equal(s, ">") ||
    al_equal(s, "<=") ||
    al_equal(s, ">=") ||
    al_equal(s, "fx=") ||
    al_equal(s, "fx<") ||
    al_equal(s, "fx>") ||
    al_equal(s, "fx<=") ||
    al_equal(s, "fx>=") ||
    al_equal(s, "equal") ||
    al_equal(s, "eq"));
}

/// Total builtin operators whose result is an exact integer.
[[nodiscard]] AlVal xan_t9c_int_op_p(auto s) {
  return (al_equal(s, "fx+") ||
    al_equal(s, "fx-") ||
    al_equal(s, "fx*") ||
    al_equal(s, "fxand") ||
    al_equal(s, "fxor") ||
    al_equal(s, "fxxor") ||
    al_equal(s, "fxshl") ||
    al_equal(s, "fxshr") ||
    al_equal(s, "len") ||
    al_equal(s, "string-length") ||
    al_equal(s, "char-code"));
}

/// Total builtin operators whose result is a string.
[[nodiscard]] AlVal xan_t9c_str_op_p(auto s) {
  return (al_equal(s, "cat") || al_equal(s, "str") || al_equal(s, "string-append"));
}

/// Membership test over a list of type variables by canonical name.
[[nodiscard]] AlVal xan_t9c_member_lc_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(xan_t9c_lc(x), xan_t9c_lc(al_head(xs)))) {
    return true;
  } else {
    return xan_t9c_member_lc_p(x, al_tail(xs));
  }
}

/// Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
/// or unknown operand never selects an impl.
[[nodiscard]] AlVal xan_t9c_ring_op_p(auto s) {
  return (al_equal(s, "+") || al_equal(s, "-") || al_equal(s, "*"));
}

/// True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64.
[[nodiscard]] AlVal xan_t9c_all_i64_p(auto args, auto env, auto gt) {
  if (al_is_null(args)) {
    return true;
  } else if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto ty = xan_t9c_typeof(al_head(args), env, gt);
    return al_and(
      (!al_is_null(ty)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xan_t9c_lc(ty), "i64"),
          [&]() -> AlVal {
            return xan_t9c_all_i64_p(al_tail(args), env, gt);
          }
        );
      }
    );
  }
}

/// Static type of an expression restricted to the modelled types an impl may be selected on; a container or
/// unknown type leaves the receiver unresolved, which fails the trait call closed.
[[nodiscard]] AlVal xan_t9c_typeof(auto e, auto env, auto gt) {
  const auto ty = xan_t9c_ftypeof(e, env, gt);
  if (al_truthy(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt)))) {
    return ty;
  } else {
    return nullptr;
  }
}

/// Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
/// back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
/// arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
[[nodiscard]] AlVal xan_t9c_ftypeof(auto e, auto env, auto gt) {
  if (al_is_int(e)) {
    if (al_truthy(xan_bigint_lit_p(e))) {
      return al_sym("int");
    } else {
      return al_sym("i64");
    }
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_eq(e, true)) {
    return al_sym("bool");
  } else if (al_is_null(e)) {
    return nullptr;
  } else if (al_is_sym(e)) {
    return al_map_get_or(env, xan_t9c_lc(e), nullptr);
  } else if (!al_is_pair(e)) {
    return nullptr;
  } else if (!al_truthy(xan_proper_list_p(e))) {
    return nullptr;
  } else if (!al_is_sym(al_head(e))) {
    return nullptr;
  } else {
    return xan_t9c_ftypeof_call(e, env, gt);
  }
}

/// Homogeneous list literals supply the element type for a generic parameter `(list T)`.
[[nodiscard]] AlVal xan_t9c_list_elements(auto xs, auto ty, auto env, auto gt) {
  if (al_is_null(xs)) {
    return al_list(al_sym("list"), ty);
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (!(al_equal(ty, xan_t9c_ftypeof(al_head(xs), env, gt)))) {
    return nullptr;
  } else {
    return xan_t9c_list_elements(al_tail(xs), ty, env, gt);
  }
}

/// Return type of a call: trait methods and generics resolve through their records, known functions through their
/// declared return type or signature, container reads through their receiver, and total builtins through a table.
[[nodiscard]] AlVal xan_t9c_ftypeof_call(auto e, auto env, auto gt) {
  const auto hd = al_head(e);
  const auto hlc = xan_t9c_lc(al_head(e));
  if (al_has(xan_t9c_gt_mmap(gt), hlc)) {
    const auto trec = al_get(xan_t9c_gt_traits(gt), al_get(xan_t9c_gt_mmap(gt), hlc));
    const auto mrec = xan_t9c_find_method(al_at_c<2>(trec), hlc);
    if (al_is_null(mrec)) {
      return nullptr;
    } else if (!(al_equal(xan_t9c_lc(al_at_c<2>(mrec)), xan_t9c_lc(al_at_c<1>(trec))))) {
      return al_at_c<2>(mrec);
    } else if (!al_is_pair(al_tail(e))) {
      return nullptr;
    } else {
      return xan_t9c_typeof(al_head(al_tail(e)), env, gt);
    }
  } else if (al_has(xan_t9c_gt_gmap(gt), hlc)) {
    const auto g = al_get(xan_t9c_gt_gmap(gt), hlc);
    const auto sol = xan_t9c_solve(g, al_tail(e), env, gt);
    if (al_is_null(al_head(sol))) {
      return nullptr;
    } else {
      const auto rt = xan_t9c_subst_ty(
        xan_t9c_gret(g, xan_t9c_gt_mts(gt)),
        xan_t9c_bind_tymap(al_at_c<2>(g), al_tail(sol), AlMap{})
      );
      if (al_truthy(xan_t9c_type_expr_p(rt))) {
        return rt;
      } else {
        return nullptr;
      }
    }
  } else if (al_has(xan_t9c_gt_smap(gt), hlc)) {
    return xan_t9c_sig_ret(al_get(xan_t9c_gt_smap(gt), hlc), al_tail(e), env, gt);
  } else if (al_has(xan_t9c_gt_rmap(gt), hlc)) {
    return al_get(xan_t9c_gt_rmap(gt), hlc);
  } else if (al_eq(hd, al_sym("list")) && al_is_pair(al_tail(e))) {
    const auto ty = xan_t9c_ftypeof(al_head(al_tail(e)), env, gt);
    if (al_truthy(ty)) {
      return xan_t9c_list_elements(al_tail(al_tail(e)), ty, env, gt);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xan_t9c_bool_op_p(hlc))) {
    return al_sym("bool");
  } else if (al_truthy(xan_t9c_int_op_p(hlc))) {
    return al_sym("i64");
  } else if (al_truthy(xan_t9c_str_op_p(hlc))) {
    return al_sym("str");
  } else if (al_truthy(xan_t9c_ring_op_p(hlc)) &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xan_t9c_all_i64_p(al_tail(e), env, gt))) {
    return al_sym("i64");
  } else if ((xan_proper_list_len(e) == int64_t{2}) && (al_equal(hlc, "car") || al_equal(hlc, "cdr"))) {
    const auto rty = xan_t9c_ftypeof(al_head(al_tail(e)), env, gt);
    if (al_equal(hlc, "car")) {
      return xan_t9c_car_ty(rty);
    } else {
      return xan_t9c_cdr_ty(rty);
    }
  } else if ((xan_proper_list_len(e) == int64_t{3}) &&
    (al_equal(hlc, "at") || al_equal(hlc, "vec-ref"))) {
    return xan_t9c_vec_elem_ty(xan_t9c_ftypeof(al_head(al_tail(e)), env, gt));
  } else if (al_eq(hd, al_sym("if")) && (xan_proper_list_len(e) == int64_t{4})) {
    const auto a = xan_t9c_ftypeof(al_nth(int64_t{2}, e), env, gt);
    const auto b = xan_t9c_ftypeof(al_nth(int64_t{3}, e), env, gt);
    if ((!al_is_null(a)) && (!al_is_null(b)) && al_equal(xan_t9c_lc(a), xan_t9c_lc(b))) {
      return a;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Result type of a call to a plain parametric def: its declared return type with every type parameter the
/// argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
[[nodiscard]] AlVal xan_t9c_sig_ret(auto sig, auto args, auto env, auto gt) {
  if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at_c<1>(sig)))) {
    return nullptr;
  } else {
    const auto u = xan_t9c_unify_params(al_at_c<1>(sig), args, al_at_c<0>(sig), AlMap{}, env, gt);
    if (al_is_null(al_head(u))) {
      return nullptr;
    } else {
      const auto rt = xan_t9c_subst_ty(al_at_c<2>(sig), al_tail(u));
      if (al_truthy(xan_t9c_type_expr_p(rt)) &&
        al_is_null(xan_t9c_ty_tvs(rt, al_at_c<0>(sig), nullptr))) {
        return rt;
      } else {
        return nullptr;
      }
    }
  }
}

/// Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
/// container element is checked and an unsolved parameter is detected.
[[nodiscard]] AlVal xan_t9c_ty_tvs(auto ty, auto tvs, auto acc) {
  if (al_truthy(xan_name_sym_p(ty))) {
    if (al_truthy(xan_t9c_member_lc_p(ty, tvs)) &&
      (!(al_truthy(xan_type_member_p(xan_t9c_lc(ty), acc))))) {
      return al_cons(xan_t9c_lc(ty), acc);
    } else {
      return acc;
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    return xan_t9c_ty_tvs_list(ty, tvs, acc);
  } else {
    return acc;
  }
}

/// Component walk of `xan-t9c-ty-tvs`.
[[nodiscard]] AlVal xan_t9c_ty_tvs_list(auto xs, auto tvs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_t9c_ty_tvs_list(al_tail(xs), tvs, xan_t9c_ty_tvs(al_head(xs), tvs, acc));
  }
}

/// Bind type variables by matching one declared type against one inferred type, position by position, keeping
/// the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
/// resolver cannot see through leaves its parameter unsolved and the call fails closed.
[[nodiscard]] AlVal xan_t9c_unify_ty(auto pty, auto aty, auto tvs, auto bm) {
  if (al_is_null(aty)) {
    return al_cons(true, bm);
  } else if (al_is_sym(pty) && (!al_is_null(pty)) && al_truthy(xan_t9c_member_lc_p(pty, tvs))) {
    const auto lc = xan_t9c_lc(pty);
    if (al_has(bm, lc) && (!(al_equal(xan_t9c_ty_key(al_get(bm, lc)), xan_t9c_ty_key(aty))))) {
      return al_cons(nullptr, "Inconsistent type arguments at a parameter position");
    } else if (al_has(bm, lc)) {
      return al_cons(true, bm);
    } else {
      return al_cons(true, al_put(bm, lc, aty));
    }
  } else if (al_is_sym(pty)) {
    return al_cons(true, bm);
  } else if (al_is_pair(pty) &&
    al_truthy(xan_proper_list_p(pty)) &&
    al_is_pair(aty) &&
    al_truthy(xan_proper_list_p(aty)) &&
    (xan_proper_list_len(pty) == xan_proper_list_len(aty)) &&
    al_is_sym(al_head(pty)) &&
    al_is_sym(al_head(aty)) &&
    al_equal(xan_t9c_lc(al_head(pty)), xan_t9c_lc(al_head(aty)))) {
    return xan_t9c_unify_ty_list(al_tail(pty), al_tail(aty), tvs, bm);
  } else {
    return al_cons(true, bm);
  }
}

/// Component walk of `xan-t9c-unify-ty`.
[[nodiscard]] AlVal xan_t9c_unify_ty_list(auto ps, auto as, auto tvs, auto bm) {
  if (al_is_null(ps) || al_is_null(as)) {
    return al_cons(true, bm);
  } else {
    return xan_let_ok(
      (b1(xan_t9c_unify_ty(al_head(ps), al_head(as), tvs, bm)))(),
      xan_t9c_unify_ty_list(al_tail(ps), al_tail(as), tvs, b1)
    );
  }
}

/// Unify every declared parameter type of a signature with the inferred type of its argument.
[[nodiscard]] AlVal xan_t9c_unify_params(auto ps, auto args, auto tvs, auto bm, auto env, auto gt) {
  if (al_is_null(ps) || al_is_null(args)) {
    return al_cons(true, bm);
  } else {
    return xan_let_ok(
      (b1(
        xan_t9c_unify_ty(
          xan_t9c_param_type(al_head(ps)),
          xan_t9c_ftypeof(al_head(args), env, gt),
          tvs,
          bm
        )
      ))(),
      xan_t9c_unify_params(al_tail(ps), al_tail(args), tvs, b1, env, gt)
    );
  }
}

/// Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil.
[[nodiscard]] AlVal xan_t9c_param_type(auto p) {
  if (al_is_pair(p) &&
    al_truthy(xan_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    al_truthy([&]() -> AlVal {
      const auto n = xan_proper_list_len(p);
      return ((n == int64_t{2}) || (n == int64_t{3}));
    }())) {
    return al_nth(int64_t{1}, p);
  } else {
    return nullptr;
  }
}

/// Match declared parameter types against inferred argument types, binding each type variable consistently.
/// A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
/// before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
/// solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
[[nodiscard]] AlVal xan_t9c_solve_loop(auto ps, auto args, auto env, auto gt, auto tvs, auto bm, auto gname) {
  if (al_is_null(ps) || al_is_null(args)) {
    return al_cons(true, bm);
  } else {
    const auto pty = xan_t9c_param_type(al_head(ps));
    if (al_is_sym(pty) && (!al_is_null(pty)) && al_truthy(xan_t9c_member_lc_p(pty, tvs))) {
      const auto tvlc = xan_t9c_lc(pty);
      const auto aty = xan_t9c_typeof(al_head(args), env, gt);
      if (al_is_null(aty)) {
        return xan_err_cat(
          "Cannot infer the concrete type of an argument to constrained generic ",
          gname
        );
      } else if (al_has(bm, tvlc) && (!(al_equal(xan_t9c_ty_key(al_get(bm, tvlc)), xan_t9c_ty_key(aty))))) {
        return xan_err_cat("Inconsistent type arguments for constrained generic ", gname);
      } else {
        return xan_t9c_solve_loop(
          al_tail(ps),
          al_tail(args),
          env,
          gt,
          tvs,
          al_put(bm, tvlc, aty),
          gname
        );
      }
    } else if (al_is_null(xan_t9c_ty_tvs(pty, tvs, nullptr))) {
      return xan_t9c_solve_loop(al_tail(ps), al_tail(args), env, gt, tvs, bm, gname);
    } else {
      const auto u = xan_t9c_unify_ty(pty, xan_t9c_ftypeof(al_head(args), env, gt), tvs, bm);
      if (al_is_null(al_head(u))) {
        return xan_err_cat("Inconsistent type arguments for constrained generic ", gname);
      } else {
        return xan_t9c_solve_loop(al_tail(ps), al_tail(args), env, gt, tvs, al_tail(u), gname);
      }
    }
  }
}

/// True when `tylc` implements every trait in `tr-list`.
[[nodiscard]] AlVal xan_t9c_has_all_impls(auto tr_list, auto tylc, auto implset) {
  if (al_is_null(tr_list)) {
    return true;
  } else if (!(al_has(implset, xan_t9c_impl_key(al_head(tr_list), tylc)))) {
    return nullptr;
  } else {
    return xan_t9c_has_all_impls(al_tail(tr_list), tylc, implset);
  }
}

/// Order a solved binding into header order, checking every solution implements every trait bound on it.
[[nodiscard]] AlVal xan_t9c_order_sol(auto tvs, auto trs, auto bm, auto gt, auto gname, auto acc) {
  if (al_is_null(tvs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_has(bm, xan_t9c_lc(al_head(tvs))))) {
    return xan_err_cat("Unresolved type parameter in call to constrained generic ", gname);
  } else if (!(al_truthy(xan_t9c_has_all_impls(
    al_head(trs),
    xan_t9c_ty_key(al_get(bm, xan_t9c_lc(al_head(tvs)))),
    xan_t9c_gt_implset(gt)
  )))) {
    return xan_err_cat("Missing impl for the type argument of constrained generic ", gname);
  } else {
    return xan_t9c_order_sol(
      al_tail(tvs),
      al_tail(trs),
      bm,
      gt,
      gname,
      al_cons(al_get(bm, xan_t9c_lc(al_head(tvs))), acc)
    );
  }
}

/// Solve a constrained generic's type variables from the inferred argument types at one call site.
[[nodiscard]] AlVal xan_t9c_solve(auto g, auto args, auto env, auto gt) {
  if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at_c<5>(g)))) {
    return xan_err_cat("Arity mismatch calling constrained generic ", al_str(al_at_c<1>(g)));
  } else {
    return xan_let_ok(
      (bm(
        xan_t9c_solve_loop(
          al_at_c<5>(g),
          args,
          env,
          gt,
          al_at_c<2>(g),
          AlMap{},
          al_str(al_at_c<1>(g))
        )
      ))(),
      xan_t9c_order_sol(al_at_c<2>(g), al_at_c<3>(g), bm, gt, al_str(al_at_c<1>(g)), nullptr)
    );
  }
}

/// A map's annotation can solve a type argument without making a map a supported trait receiver.
[[nodiscard]] AlVal xan_t9c_param_evidence_p(auto ty, auto mts) {
  return al_or(
    xan_t9c_env_type_p(ty, mts),
    [&]() -> AlVal {
      return al_and(
        al_equal(xan_t9c_ty_head(ty), "map"),
        [&]() -> AlVal {
          return al_and(
            (xan_proper_list_len(ty) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xan_t9c_env_type_p(al_nth(int64_t{1}, ty), mts),
                [&]() -> AlVal {
                  return xan_t9c_env_type_p(al_nth(int64_t{2}, ty), mts);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Type environment of a typed or refined parameter list, holding the modelled types and the containers of
/// modelled types resolution can read an element back out of.
[[nodiscard]] AlVal xan_t9c_param_env(auto ps, auto env, auto mts) {
  if (al_is_null(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto pty = xan_t9c_param_type(p);
    return xan_t9c_param_env(
      al_tail(ps),
      [&]() -> AlVal {
        if ((!al_is_null(pty)) && al_truthy(xan_t9c_param_evidence_p(pty, mts))) {
          return al_put(env, xan_t9c_lc(al_head(p)), pty);
        } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
          return al_del(env, xan_t9c_lc(al_head(p)));
        } else if (al_is_sym(p)) {
          return al_del(env, xan_t9c_lc(p));
        } else {
          return env;
        }
      }(),
      mts
    );
  }
}

/// Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
/// call inside a generic body is checked against the constraints the header declares, element reads included:
/// a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
[[nodiscard]] AlVal xan_t9c_param_tvenv(auto ps, auto tvs, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto pty = xan_t9c_param_type(p);
    const auto ptvs = xan_t9c_ty_tvs(pty, tvs, nullptr);
    return xan_t9c_param_tvenv(
      al_tail(ps),
      tvs,
      al_if(((!al_is_null(ptvs)) && al_is_pair(p) && al_is_sym(al_head(p))), [&]() { return al_put(env, xan_t9c_lc(al_head(p)), ptvs); }, [&]() { return env; })
    );
  }
}

/// Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy.
[[nodiscard]] AlVal xan_t9c_cmap(auto tvs, auto trs, auto acc) {
  if (al_is_null(tvs) || al_is_null(trs)) {
    return acc;
  } else {
    return xan_t9c_cmap(
      al_tail(tvs),
      al_tail(trs),
      al_put(acc, xan_t9c_lc(al_head(tvs)), al_head(trs))
    );
  }
}

/// Drop every parameter name from an environment so an inner binder is never read with an outer type.
[[nodiscard]] AlVal xan_t9c_drop_params(auto ps, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    return xan_t9c_drop_params(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p))) {
          return al_del(env, xan_t9c_lc(al_head(p)));
        } else if (al_is_sym(p)) {
          return al_del(env, xan_t9c_lc(p));
        } else {
          return env;
        }
      }()
    );
  }
}

/// Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type.
[[nodiscard]] AlVal xan_t9c_drop_pat(auto pat, auto env) {
  if (al_is_pair(pat)) {
    return xan_t9c_drop_pat(al_tail(pat), xan_t9c_drop_pat(al_head(pat), env));
  } else if (al_is_sym(pat) && (!al_is_null(pat))) {
    return al_del(env, xan_t9c_lc(pat));
  } else {
    return env;
  }
}

/// Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
/// carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
[[nodiscard]] AlVal xan_t9c_tag_pat(auto pat, auto tags, auto env) {
  if (al_is_null(tags)) {
    return xan_t9c_drop_pat(pat, env);
  } else if (al_is_pair(pat)) {
    return xan_t9c_tag_pat(al_tail(pat), tags, xan_t9c_tag_pat(al_head(pat), tags, env));
  } else if (al_is_sym(pat) && (!al_is_null(pat)) && (!(al_eq(pat, true)))) {
    return al_put(env, xan_t9c_lc(pat), tags);
  } else {
    return env;
  }
}

/// A local binder may never shadow a trait method or constrained generic name: the call head would then be
/// rewritten to a monomorphic target the binder was meant to hide.
[[nodiscard]] AlVal xan_t9c_check_shadow(auto names, auto gt, auto ctx) {
  if (al_is_null(names)) {
    return al_cons(true, nullptr);
  } else if (!al_is_sym(al_head(names))) {
    return xan_t9c_check_shadow(al_tail(names), gt, ctx);
  } else if (al_has(xan_t9c_gt_mmap(gt), xan_t9c_lc(al_head(names)))) {
    return xan_err_cat(
      "A binder may not shadow trait method ",
      al_cat(al_str(al_head(names)), al_cat(" in ", ctx))
    );
  } else if (al_has(xan_t9c_gt_gmap(gt), xan_t9c_lc(al_head(names)))) {
    return xan_err_cat(
      "A binder may not shadow constrained generic ",
      al_cat(al_str(al_head(names)), al_cat(" in ", ctx))
    );
  } else {
    return xan_t9c_check_shadow(al_tail(names), gt, ctx);
  }
}

/// Names bound by a parameter list, used by the shadowing check.
[[nodiscard]] AlVal xan_t9c_param_names(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xan_t9c_param_names(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p))) {
          return al_cons(al_head(p), acc);
        } else if (al_is_sym(p)) {
          return al_cons(p, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Every symbol a pattern mentions, so a clause can never shadow a trait method name.
[[nodiscard]] AlVal xan_t9c_pat_syms(auto pat, auto acc) {
  if (al_is_pair(pat)) {
    return xan_t9c_pat_syms(al_tail(pat), xan_t9c_pat_syms(al_head(pat), acc));
  } else if (al_is_sym(pat) && (!al_is_null(pat))) {
    return al_cons(pat, acc);
  } else {
    return acc;
  }
}

/// An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target.
[[nodiscard]] AlVal xan_t9c_rw_atom(auto e, auto env, auto gt, auto ctx) {
  if (!al_is_sym(e)) {
    return al_cons(true, e);
  } else if (al_is_null(e)) {
    return al_cons(true, e);
  } else if (al_has(env, xan_t9c_lc(e))) {
    return al_cons(true, e);
  } else if (al_has(xan_t9c_gt_mmap(gt), xan_t9c_lc(e))) {
    return xan_err_cat("Trait method used as a value: ", al_cat(al_str(e), al_cat(" in ", ctx)));
  } else if (al_has(xan_t9c_gt_gmap(gt), xan_t9c_lc(e))) {
    return xan_err_cat(
      "Constrained generic used as a value: ",
      al_cat(al_str(e), al_cat(" in ", ctx))
    );
  } else {
    return al_cons(true, e);
  }
}

/// Rewrite each element of a form list, preserving order.
[[nodiscard]] AlVal xan_t9c_rw_items(auto es, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto acc) {
  if (al_is_null(es)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (x(xan_t9c_rw(al_head(es), env, tvenv, cmap, gt, ctx)))(),
      xan_t9c_rw_items(al_tail(es), env, tvenv, cmap, gt, ctx, al_cons(x, acc))
    );
  }
}

/// Deduplicated union of two lowercase type-variable tag lists.
[[nodiscard]] AlVal xan_t9c_tvs_union(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_truthy(xan_type_member_p(al_head(a), b))) {
    return xan_t9c_tvs_union(al_tail(a), b);
  } else {
    return xan_t9c_tvs_union(al_tail(a), al_cons(al_head(a), b));
  }
}

/// Final expression of a non-empty body sequence, or nil when empty.
[[nodiscard]] AlVal xan_t9c_last_expr(auto es) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_is_null(al_tail(es))) {
    return al_head(es);
  } else {
    return xan_t9c_last_expr(al_tail(es));
  }
}

/// Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking.
[[nodiscard]] AlVal xan_t9c_tvs_binds(auto bs, auto seq, auto itv, auto ctv, auto gt) {
  if (al_is_null(bs)) {
    return ctv;
  } else {
    const auto b = al_head(bs);
    const auto ut = al_if(al_truthy(seq), [&]() { return ctv; }, [&]() { return itv; });
    if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) == int64_t{2}))) {
      return xan_t9c_tvs_binds(al_tail(bs), seq, itv, ctv, gt);
    } else {
      const auto nm = [&]() -> AlVal {
        if (al_is_pair(al_head(b)) &&
          al_truthy(xan_proper_list_p(al_head(b))) &&
          al_is_sym(al_head(al_head(b)))) {
          return al_head(al_head(b));
        } else {
          return al_head(b);
        }
      }();
      const auto tags = xan_t9c_tvs_of(al_nth(int64_t{1}, b), ut, gt);
      const auto ntv = [&]() -> AlVal {
        if (!al_is_sym(nm)) {
          return ctv;
        } else if (al_is_null(tags)) {
          return al_del(ctv, xan_t9c_lc(nm));
        } else {
          return al_put(ctv, xan_t9c_lc(nm), tags);
        }
      }();
      return xan_t9c_tvs_binds(al_tail(bs), seq, itv, ntv, gt);
    }
  }
}

/// Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
/// `(values ...)` and the pass cannot say which component reaches which binder.
[[nodiscard]] AlVal xan_t9c_tvs_bind_all(auto ps, auto tags, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return al_head(p);
      } else if (al_is_sym(p)) {
        return p;
      } else {
        return nullptr;
      }
    }();
    return xan_t9c_tvs_bind_all(
      al_tail(ps),
      tags,
      [&]() -> AlVal {
        if (al_is_null(nm)) {
          return env;
        } else if (al_is_null(tags)) {
          return al_del(env, xan_t9c_lc(nm));
        } else {
          return al_put(env, xan_t9c_lc(nm), tags);
        }
      }()
    );
  }
}

/// Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders.
[[nodiscard]] AlVal xan_t9c_tvs_bind_vals(auto ps, auto vs, auto itv, auto ctv, auto gt) {
  if (al_is_null(ps)) {
    return ctv;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return al_head(p);
      } else if (al_is_sym(p)) {
        return p;
      } else {
        return nullptr;
      }
    }();
    const auto tags = al_if(al_is_pair(vs), [&]() { return xan_t9c_tvs_of(al_head(vs), itv, gt); }, [&]() { return nullptr; });
    const auto ntv = [&]() -> AlVal {
      if (al_is_null(nm)) {
        return ctv;
      } else if (al_is_null(tags)) {
        return al_del(ctv, xan_t9c_lc(nm));
      } else {
        return al_put(ctv, xan_t9c_lc(nm), tags);
      }
    }();
    return xan_t9c_tvs_bind_vals(
      al_tail(ps),
      al_if(al_is_pair(vs), [&]() { return al_tail(vs); }, [&]() { return nullptr; }),
      itv,
      ntv,
      gt
    );
  }
}

/// Union of the type-variable tags of every expression in a list.
[[nodiscard]] AlVal xan_t9c_tvs_items(auto es, auto tvenv, auto gt, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    return xan_t9c_tvs_items(
      al_tail(es),
      tvenv,
      gt,
      xan_t9c_tvs_union(xan_t9c_tvs_of(al_head(es), tvenv, gt), acc)
    );
  }
}

/// Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
/// computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
[[nodiscard]] AlVal xan_t9c_tvs_tree(auto e, auto tvenv, auto gt, auto acc) {
  if (al_is_pair(e)) {
    return xan_t9c_tvs_tree(
      al_tail(e),
      tvenv,
      gt,
      xan_t9c_tvs_union(xan_t9c_tvs_of(al_head(e), tvenv, gt), acc)
    );
  } else if (al_is_null(e)) {
    return acc;
  } else {
    return xan_t9c_tvs_union(xan_t9c_tvs_of(e, tvenv, gt), acc);
  }
}

/// Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
/// the test itself for a body-less clause, which returns the test's own value.
[[nodiscard]] AlVal xan_t9c_tvs_cond(auto cls, auto tvenv, auto gt, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto c = al_head(cls);
    return xan_t9c_tvs_cond(
      al_tail(cls),
      tvenv,
      gt,
      [&]() -> AlVal {
        if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)))) {
          return acc;
        } else if (al_is_null(al_tail(c))) {
          return xan_t9c_tvs_union(xan_t9c_tvs_of(al_head(c), tvenv, gt), acc);
        } else {
          return xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_tail(c)), tvenv, gt), acc);
        }
      }()
    );
  }
}

/// Union of type-variable tags produced across every clause body of a `case` expression.
[[nodiscard]] AlVal xan_t9c_tvs_case(auto cls, auto tvenv, auto gt, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto c = al_head(cls);
    return xan_t9c_tvs_case(
      al_tail(cls),
      tvenv,
      gt,
      al_if((al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c))), [&]() { return xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_tail(c)), tvenv, gt), acc); }, [&]() { return acc; })
    );
  }
}

/// Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
/// with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
[[nodiscard]] AlVal xan_t9c_tvs_match(auto cls, auto stags, auto tvenv, auto gt, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto c = al_head(cls);
    return xan_t9c_tvs_match(
      al_tail(cls),
      stags,
      tvenv,
      gt,
      [&]() -> AlVal {
        if (al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c))) {
          const auto ntv = xan_t9c_tag_pat(al_head(c), stags, tvenv);
          return xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_tail(c)), ntv, gt), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
/// of the callee type variables in `gtvs`, the variables its return type is built from.
[[nodiscard]] AlVal xan_t9c_tvs_gen_ret(auto ps, auto args, auto gtvs, auto tvenv, auto gt, auto acc) {
  if (al_is_null(ps) || al_is_null(args)) {
    return acc;
  } else {
    const auto pty = xan_t9c_param_type(al_head(ps));
    return xan_t9c_tvs_gen_ret(
      al_tail(ps),
      al_tail(args),
      gtvs,
      tvenv,
      gt,
      al_if(al_is_null(xan_t9c_ty_tvs(pty, gtvs, nullptr)), [&]() { return acc; }, [&]() { return xan_t9c_tvs_union(xan_t9c_tvs_of(al_head(args), tvenv, gt), acc); })
    );
  }
}

/// Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
/// tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
/// included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
/// arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
/// argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
/// (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
/// accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
/// its subexpressions, so no wrapper can silently drop a constraint.
[[nodiscard]] AlVal xan_t9c_tvs_of(auto e, auto tvenv, auto gt) {
  if (al_is_null(tvenv) || (al_len(tvenv) == int64_t{0})) {
    return nullptr;
  } else if (al_is_sym(e) && (!al_is_null(e))) {
    return al_map_get_or(tvenv, xan_t9c_lc(e), nullptr);
  } else if (!al_is_pair(e)) {
    return nullptr;
  } else if (!(al_truthy(xan_proper_list_p(e)) && al_is_sym(al_head(e)))) {
    return xan_t9c_tvs_tree(e, tvenv, gt, nullptr);
  } else {
    const auto hd = al_head(e);
    const auto hlc = xan_t9c_lc(al_head(e));
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return nullptr;
    } else if (al_eq(hd, al_sym("if")) && (xan_proper_list_len(e) == int64_t{4})) {
      return xan_t9c_tvs_union(
        xan_t9c_tvs_of(al_nth(int64_t{2}, e), tvenv, gt),
        xan_t9c_tvs_of(al_nth(int64_t{3}, e), tvenv, gt)
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_t9c_tvs_cond(al_tail(e), tvenv, gt, nullptr);
    } else if (al_eq(hd, al_sym("case")) && (xan_proper_list_len(e) >= int64_t{2})) {
      return xan_t9c_tvs_case(al_tail(al_tail(e)), tvenv, gt, nullptr);
    } else if (al_eq(hd, al_sym("match")) && (xan_proper_list_len(e) >= int64_t{2})) {
      return xan_t9c_tvs_match(
        al_tail(al_tail(e)),
        xan_t9c_tvs_of(al_head(al_tail(e)), tvenv, gt),
        tvenv,
        gt,
        nullptr
      );
    } else if (al_eq(hd, al_sym("recv-match"))) {
      return xan_t9c_tvs_match(al_tail(e), nullptr, tvenv, gt, nullptr);
    } else if ((al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) && al_is_pair(al_tail(e))) {
      return xan_t9c_tvs_of(xan_t9c_last_expr(al_tail(e)), tvenv, gt);
    } else if (al_eq(hd, al_sym("values"))) {
      return xan_t9c_tvs_items(al_tail(e), tvenv, gt, nullptr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
      (xan_proper_list_len(e) >= int64_t{3}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      return xan_t9c_tvs_of(
        xan_t9c_last_expr(al_tail(al_tail(e))),
        xan_t9c_tvs_binds(al_head(al_tail(e)), al_eq(hd, al_sym("let*")), tvenv, tvenv, gt),
        gt
      );
    } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) &&
      (xan_proper_list_len(e) >= int64_t{4}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      const auto prod = al_nth(int64_t{2}, e);
      const auto vs = [&]() -> AlVal {
        if (al_is_pair(prod) &&
          al_truthy(xan_proper_list_p(prod)) &&
          al_eq(al_head(prod), al_sym("values"))) {
          return al_tail(prod);
        } else {
          return nullptr;
        }
      }();
      const auto base = xan_t9c_drop_params(al_head(al_tail(e)), tvenv);
      const auto ntv = al_if(al_is_null(vs), [&]() { return xan_t9c_tvs_bind_all(al_head(al_tail(e)), xan_t9c_tvs_of(prod, tvenv, gt), base); }, [&]() { return xan_t9c_tvs_bind_vals(al_head(al_tail(e)), vs, tvenv, base, gt); });
      return xan_t9c_tvs_of(xan_t9c_last_expr(al_tail(al_tail(al_tail(e)))), ntv, gt);
    } else if (al_eq(hd, al_sym("lambda")) &&
      (xan_proper_list_len(e) >= int64_t{3}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      return xan_t9c_tvs_of(
        xan_t9c_last_expr(al_tail(al_tail(e))),
        xan_t9c_drop_params(al_head(al_tail(e)), tvenv),
        gt
      );
    } else if (al_has(xan_t9c_gt_mmap(gt), hlc)) {
      const auto trec = al_get(xan_t9c_gt_traits(gt), al_get(xan_t9c_gt_mmap(gt), hlc));
      const auto mrec = xan_t9c_find_method(al_at_c<2>(trec), hlc);
      if ((!al_is_null(mrec)) &&
        al_is_null(xan_t9c_ty_tvs(al_at_c<2>(mrec), al_list(al_at_c<1>(trec)), nullptr))) {
        return nullptr;
      } else {
        return xan_t9c_tvs_items(al_tail(e), tvenv, gt, nullptr);
      }
    } else if (al_has(xan_t9c_gt_gmap(gt), hlc)) {
      const auto g = al_get(xan_t9c_gt_gmap(gt), hlc);
      const auto gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
      const auto rtvs = xan_t9c_ty_tvs(gr, al_at_c<2>(g), nullptr);
      if (al_is_null(gr)) {
        return xan_t9c_tvs_items(al_tail(e), tvenv, gt, nullptr);
      } else if (al_is_null(rtvs)) {
        return nullptr;
      } else {
        return xan_t9c_tvs_gen_ret(al_at_c<5>(g), al_tail(e), rtvs, tvenv, gt, nullptr);
      }
    } else if (al_has(xan_t9c_gt_smap(gt), hlc)) {
      const auto sig = al_get(xan_t9c_gt_smap(gt), hlc);
      const auto rtvs = xan_t9c_ty_tvs(al_at_c<2>(sig), al_at_c<0>(sig), nullptr);
      if (al_is_null(rtvs)) {
        return nullptr;
      } else {
        return xan_t9c_tvs_gen_ret(al_at_c<1>(sig), al_tail(e), rtvs, tvenv, gt, nullptr);
      }
    } else if ((!(al_has(tvenv, hlc))) &&
      al_has(xan_t9c_gt_rmap(gt), hlc) &&
      al_truthy([&]() -> AlVal {
        const auto rty = al_get(xan_t9c_gt_rmap(gt), hlc);
        return ((!al_is_null(rty)) && (!al_truthy(xan_t9c_dynamic_ann_p(rty))));
      }())) {
      return nullptr;
    } else if ((al_equal(hlc, "get") || al_equal(hlc, "map-get")) &&
      (!(al_has(tvenv, hlc))) &&
      (!(al_has(xan_t9c_gt_rmap(gt), hlc)))) {
      return nullptr;
    } else if (al_truthy(xan_t9c_poly_scalar_builtin_p(hlc)) &&
      (!(al_has(tvenv, hlc))) &&
      (!(al_has(xan_t9c_gt_rmap(gt), hlc)))) {
      return nullptr;
    } else {
      return xan_t9c_tvs_items(e, tvenv, gt, nullptr);
    }
  }
}

/// Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
/// caller type variable.
[[nodiscard]] AlVal xan_t9c_poly_scalar_builtin_p(auto hlc) {
  return al_or(
    xat9_length_p(hlc),
    [&]() -> AlVal {
      return al_or(xat9_predicate_p(hlc), [&]() -> AlVal { return al_equal(hlc, "str"); });
    }
  );
}

/// True when every caller type variable in `tvs` declares trait `trlc` in `cmap`.
[[nodiscard]] AlVal xan_t9c_tvs_have_trait_p(auto tvs, auto trlc, auto cmap) {
  if (al_is_null(tvs)) {
    return true;
  } else if (!(al_truthy(xan_type_member_p(trlc, al_map_get_or(cmap, al_head(tvs), nullptr))))) {
    return nullptr;
  } else {
    return xan_t9c_tvs_have_trait_p(al_tail(tvs), trlc, cmap);
  }
}

/// True when every caller type variable in `tvs` declares every trait required in `req-trs`.
[[nodiscard]] AlVal xan_t9c_tvs_have_all_p(auto tvs, auto req_trs, auto cmap) {
  if (al_is_null(req_trs)) {
    return true;
  } else if (!(al_truthy(xan_t9c_tvs_have_trait_p(tvs, al_head(req_trs), cmap)))) {
    return nullptr;
  } else {
    return xan_t9c_tvs_have_all_p(tvs, al_tail(req_trs), cmap);
  }
}

/// Every trait bound the callee type variables of one parameter position carry, so a constraint required
/// through a container element is demanded of the caller exactly as one required directly is.
[[nodiscard]] AlVal xan_t9c_tvs_bounds(auto ptvs, auto g_cmap, auto acc) {
  if (al_is_null(ptvs)) {
    return acc;
  } else {
    return xan_t9c_tvs_bounds(
      al_tail(ptvs),
      g_cmap,
      xan_append_fast(acc, al_map_get_or(g_cmap, al_head(ptvs), nullptr))
    );
  }
}

/// Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
/// at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
/// at a concrete (non-`any`) parameter that mentions no callee type variable.
[[nodiscard]] AlVal xan_t9c_check_gen_args(auto ps, auto args, auto g, auto tvenv, auto cmap, auto gt, auto ctx) {
  if (al_is_null(ps) || al_is_null(args)) {
    return al_cons(true, nullptr);
  } else {
    const auto pty = xan_t9c_param_type(al_head(ps));
    const auto ptvs = xan_t9c_ty_tvs(pty, al_at_c<2>(g), nullptr);
    if (al_is_null(ptvs)) {
      const auto epty = xat9_expand_ann(pty, al_at_c<11>(gt), AlMap{});
      if ((!al_is_null(pty)) &&
        (!al_truthy(xan_t9c_dynamic_ann_p(epty))) &&
        (!(al_is_null(xan_t9c_tvs_of(al_head(args), tvenv, gt)))) &&
        (!(al_truthy(xan_t9c_arg_mixed_ok_p(epty, al_head(args), tvenv, gt))))) {
        return xan_err_cat(
          "Unconstrained call to constrained generic ",
          al_cat(al_str(al_at_c<1>(g)), al_cat(" (caller type variable at concrete parameter) in ", ctx))
        );
      } else {
        return xan_t9c_check_gen_args(al_tail(ps), al_tail(args), g, tvenv, cmap, gt, ctx);
      }
    } else {
      const auto arg_tvs = xan_t9c_tvs_of(al_head(args), tvenv, gt);
      const auto g_cmap = xan_t9c_cmap(al_at_c<2>(g), al_at_c<3>(g), AlMap{});
      const auto req_trs = xan_t9c_tvs_bounds(ptvs, g_cmap, nullptr);
      if (!(al_truthy(xan_t9c_tvs_have_all_p(arg_tvs, req_trs, cmap)))) {
        return xan_err_cat(
          "Unconstrained call to constrained generic ",
          al_cat(al_str(al_at_c<1>(g)), al_cat(" in ", ctx))
        );
      } else {
        return xan_t9c_check_gen_args(al_tail(ps), al_tail(args), g, tvenv, cmap, gt, ctx);
      }
    }
  }
}

/// Rewrite let/let*/par-let bindings, extending the type environment with each binder's declared or inferred type.
/// A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
[[nodiscard]] AlVal xan_t9c_rw_binds(auto bs, auto cmap, auto gt, auto ctx, auto seq, auto ienv, auto itv, auto cenv, auto ctv, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), cenv, ctv});
  } else {
    const auto b = al_head(bs);
    const auto ue = al_if(al_truthy(seq), [&]() { return cenv; }, [&]() { return ienv; });
    const auto ut = al_if(al_truthy(seq), [&]() { return ctv; }, [&]() { return itv; });
    if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) == int64_t{2}))) {
      return al_cons(nullptr, al_cat("Malformed let binding in ", ctx));
    } else {
      return xan_let_ok(
        (iv(xan_t9c_rw(al_nth(int64_t{1}, b), ue, ut, cmap, gt, ctx)))(),
        [&]() -> AlVal {
          const auto nm = [&]() -> AlVal {
            if (al_is_pair(al_head(b)) &&
              al_truthy(xan_proper_list_p(al_head(b))) &&
              al_is_sym(al_head(al_head(b)))) {
              return al_head(al_head(b));
            } else {
              return al_head(b);
            }
          }();
          const auto dty = [&]() -> AlVal {
            if (al_is_pair(al_head(b)) &&
              al_truthy(xan_proper_list_p(al_head(b))) &&
              (xan_proper_list_len(al_head(b)) == int64_t{2})) {
              return al_nth(int64_t{1}, al_head(b));
            } else {
              return nullptr;
            }
          }();
          const auto ty = [&]() -> AlVal {
            if (al_truthy(xan_t9c_env_type_p(dty, xan_t9c_gt_mts(gt)))) {
              return dty;
            } else if (!al_is_null(dty)) {
              return nullptr;
            } else {
              return xan_t9c_ftypeof(al_nth(int64_t{1}, b), ue, gt);
            }
          }();
          const auto tvs = xan_t9c_tvs_of(al_nth(int64_t{1}, b), ut, gt);
          if (!al_is_sym(nm)) {
            return al_cons(nullptr, al_cat("Malformed let binder in ", ctx));
          } else if (al_has(xan_t9c_gt_mmap(gt), xan_t9c_lc(nm)) || al_has(xan_t9c_gt_gmap(gt), xan_t9c_lc(nm))) {
            return xan_err_cat(
              "A let binder may not shadow a trait method or constrained generic: ",
              al_str(nm)
            );
          } else {
            return xan_t9c_rw_binds(
              al_tail(bs),
              cmap,
              gt,
              ctx,
              seq,
              ienv,
              itv,
              al_if(al_truthy(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt))), [&]() { return al_put(cenv, xan_t9c_lc(nm), ty); }, [&]() { return al_del(cenv, xan_t9c_lc(nm)); }),
              al_if((!al_is_null(tvs)), [&]() { return al_put(ctv, xan_t9c_lc(nm), tvs); }, [&]() { return al_del(ctv, xan_t9c_lc(nm)); }),
              al_cons(al_list(al_head(b), iv), acc)
            );
          }
        }()
      );
    }
  }
}

/// Rewrite a let/let*/par-let form under the environment its own binders establish.
[[nodiscard]] AlVal xan_t9c_rw_let(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  return xan_let_ok(
    (br(
      xan_t9c_rw_binds(
        al_head(al_tail(e)),
        cmap,
        gt,
        ctx,
        al_eq(al_head(e), al_sym("let*")),
        env,
        tvenv,
        env,
        tvenv,
        nullptr
      )
    ))(),
    xan_let_ok(
      (bod(
        xan_t9c_rw_items(
          al_tail(al_tail(e)),
          al_at_c<1>(br),
          al_at_c<2>(br),
          cmap,
          gt,
          ctx,
          nullptr
        )
      ))(),
      al_cons(true, al_cons(al_head(e), al_cons(al_at_c<0>(br), bod)))
    )
  );
}

/// Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments.
[[nodiscard]] AlVal xan_t9c_rw_bind(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  const auto ps = al_head(al_tail(e));
  const auto prod = al_nth(int64_t{2}, e);
  return xan_let_ok(
    (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps, nullptr), gt, ctx)))(pr(xan_t9c_rw(prod, env, tvenv, cmap, gt, ctx))),
    [&]() -> AlVal {
      const auto vs = [&]() -> AlVal {
        if (al_is_pair(prod) &&
          al_truthy(xan_proper_list_p(prod)) &&
          al_eq(al_head(prod), al_sym("values"))) {
          return al_tail(prod);
        } else {
          return nullptr;
        }
      }();
      const auto nenv = xan_t9c_param_env(ps, env, xan_t9c_gt_mts(gt));
      const auto ntv = [&]() -> AlVal {
        if (al_is_null(vs)) {
          return xan_t9c_tvs_bind_all(
            ps,
            xan_t9c_tvs_of(prod, tvenv, gt),
            xan_t9c_drop_params(ps, tvenv)
          );
        } else {
          return xan_t9c_tvs_bind_vals(ps, vs, tvenv, xan_t9c_drop_params(ps, tvenv), gt);
        }
      }();
      return xan_let_ok(
        (bod(xan_t9c_rw_items(al_tail(al_tail(al_tail(e))), nenv, ntv, cmap, gt, ctx, nullptr)))(),
        al_cons(true, al_cons(al_head(e), al_cons(ps, al_cons(pr, bod))))
      );
    }()
  );
}

/// Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name.
[[nodiscard]] AlVal xan_t9c_rw_lambda(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  return xan_let_ok(
    (_s(xan_t9c_check_shadow(xan_t9c_param_names(al_head(al_tail(e)), nullptr), gt, ctx)))(tl(
      xan_t9c_rw_items(
        al_tail(al_tail(e)),
        xan_t9c_param_env(al_head(al_tail(e)), env, xan_t9c_gt_mts(gt)),
        xan_t9c_drop_params(al_head(al_tail(e)), tvenv),
        cmap,
        gt,
        ctx,
        nullptr
      )
    )),
    al_cons(true, al_cons(al_head(e), al_cons(al_head(al_tail(e)), tl)))
  );
}

/// Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
/// environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
[[nodiscard]] AlVal xan_t9c_rw_clauses(auto cs, auto stags, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto c = al_head(cs);
    if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)))) {
      return xan_t9c_rw_clauses(al_tail(cs), stags, env, tvenv, cmap, gt, ctx, al_cons(c, acc));
    } else {
      return xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_pat_syms(al_head(c), nullptr), gt, ctx)))(bod(
          xan_t9c_rw_items(
            al_tail(c),
            xan_t9c_drop_pat(al_head(c), env),
            xan_t9c_tag_pat(al_head(c), stags, tvenv),
            cmap,
            gt,
            ctx,
            nullptr
          )
        )),
        xan_t9c_rw_clauses(
          al_tail(cs),
          stags,
          env,
          tvenv,
          cmap,
          gt,
          ctx,
          al_cons(al_cons(al_head(c), bod), acc)
        )
      );
    }
  }
}

/// Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called.
[[nodiscard]] AlVal xan_t9c_rw_case_clauses(auto cs, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto c = al_head(cs);
    if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)))) {
      return xan_t9c_rw_case_clauses(al_tail(cs), env, tvenv, cmap, gt, ctx, al_cons(c, acc));
    } else {
      return xan_let_ok(
        (bod(xan_t9c_rw_items(al_tail(c), env, tvenv, cmap, gt, ctx, nullptr)))(),
        xan_t9c_rw_case_clauses(
          al_tail(cs),
          env,
          tvenv,
          cmap,
          gt,
          ctx,
          al_cons(al_cons(al_head(c), bod), acc)
        )
      );
    }
  }
}

/// Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches.
[[nodiscard]] AlVal xan_t9c_rw_case(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  return xan_let_ok(
    (sc(xan_t9c_rw(al_head(al_tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xan_t9c_rw_case_clauses(al_tail(al_tail(e)), env, tvenv, cmap, gt, ctx, nullptr))),
    al_cons(true, al_cons(al_head(e), al_cons(sc, cs)))
  );
}

/// Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags.
[[nodiscard]] AlVal xan_t9c_rw_match(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  return xan_let_ok(
    (sc(xan_t9c_rw(al_head(al_tail(e)), env, tvenv, cmap, gt, ctx)))(cs(
      xan_t9c_rw_clauses(
        al_tail(al_tail(e)),
        al_if(al_eq(al_head(e), al_sym("match")), [&]() { return xan_t9c_tvs_of(al_head(al_tail(e)), tvenv, gt); }, [&]() { return nullptr; }),
        env,
        tvenv,
        cmap,
        gt,
        ctx,
        nullptr
      )
    )),
    al_cons(true, al_cons(al_head(e), al_cons(sc, cs)))
  );
}

/// Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps.
[[nodiscard]] AlVal xan_t9c_rw_trait_call(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  const auto m = al_head(e);
  const auto mlc = xan_t9c_lc(al_head(e));
  const auto trlc = al_get(xan_t9c_gt_mmap(gt), mlc);
  const auto trec = al_get(xan_t9c_gt_traits(gt), trlc);
  const auto mrec = xan_t9c_find_method(al_at_c<2>(trec), mlc);
  const auto args = al_tail(e);
  if (!(xan_proper_list_len(args) == xan_proper_list_len(al_at_c<1>(mrec)))) {
    return xan_err_cat(
      "Trait method call arity mismatch for ",
      al_cat(al_str(m), al_cat(" in ", ctx))
    );
  } else if (!(al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(al_head(args), tvenv, gt), trlc, cmap)))) {
    return xan_err_cat("Unconstrained trait method call: ", al_cat(al_str(m), al_cat(" in ", ctx)));
  } else {
    const auto rty = xan_t9c_typeof(al_head(args), env, gt);
    const auto tvlc = xan_t9c_lc(al_at_c<1>(trec));
    if (al_is_null(rty)) {
      return xan_err_cat(
        "Unconstrained trait method call (receiver type unknown): ",
        al_cat(al_str(m), al_cat(" in ", ctx))
      );
    } else if (!(al_has(xan_t9c_gt_implset(gt), xan_t9c_impl_key(trlc, xan_t9c_ty_key(rty))))) {
      return xan_err_cat(
        "Missing impl for trait method call ",
        al_cat(al_str(m), al_cat(" at type ", xan_t9c_ty_key(rty)))
      );
    } else {
      return xan_let_ok(
        (_r(
          xan_t9c_check_recv_args(
            al_at_c<1>(mrec),
            args,
            tvlc,
            rty,
            trlc,
            env,
            tvenv,
            cmap,
            gt,
            al_cat(al_str(m), al_cat(" in ", ctx))
          )
        ))(as(xan_t9c_rw_items(args, env, tvenv, cmap, gt, ctx, nullptr))),
        al_cons(true, al_cons(xan_t9c_impl_name(trlc, xan_t9c_ty_key(rty), mlc), as))
      );
    }
  }
}

/// Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
/// the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
/// the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
/// arguments carrying a caller type variable.
[[nodiscard]] AlVal xan_t9c_check_recv_args(auto ps, auto args, auto tvlc, auto rty, auto trlc, auto env, auto tvenv, auto cmap, auto gt, auto what) {
  if (al_is_null(ps) || al_is_null(args)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_sym(xan_t9c_param_type(al_head(ps))) &&
    al_equal(xan_t9c_lc(xan_t9c_param_type(al_head(ps))), tvlc))) {
    const auto pty = xan_t9c_param_type(al_head(ps));
    const auto arg_tvs = xan_t9c_tvs_of(al_head(args), tvenv, gt);
    if ((!al_is_null(pty)) && (!(al_is_null(xan_t9c_ty_tvs(pty, al_list(al_sym(tvlc)), nullptr))))) {
      if (!(al_truthy(xan_t9c_tvs_have_trait_p(arg_tvs, trlc, cmap)))) {
        return xan_err_cat("Unconstrained trait method call: ", what);
      } else {
        return xan_t9c_check_recv_args(
          al_tail(ps),
          al_tail(args),
          tvlc,
          rty,
          trlc,
          env,
          tvenv,
          cmap,
          gt,
          what
        );
      }
    } else if ((!al_is_null(pty)) &&
      al_truthy([&]() -> AlVal {
        const auto epty = xat9_expand_ann(pty, al_at_c<11>(gt), AlMap{});
        return ((!al_truthy(xan_t9c_dynamic_ann_p(epty))) &&
          (!al_is_null(arg_tvs)) &&
          (!(al_truthy(xan_t9c_arg_mixed_ok_p(epty, al_head(args), tvenv, gt)))));
      }())) {
      return xan_err_cat(
        "Unconstrained trait method call (caller type variable at concrete parameter): ",
        what
      );
    } else {
      return xan_t9c_check_recv_args(
        al_tail(ps),
        al_tail(args),
        tvlc,
        rty,
        trlc,
        env,
        tvenv,
        cmap,
        gt,
        what
      );
    }
  } else if (!(al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(al_head(args), tvenv, gt), trlc, cmap)))) {
    return xan_err_cat("Unconstrained trait method call: ", what);
  } else if (!(al_truthy([&]() -> AlVal {
    const auto aty = xan_t9c_typeof(al_head(args), env, gt);
    return (((!al_is_null(aty)) && al_equal(xan_t9c_ty_key(aty), xan_t9c_ty_key(rty))) ||
      (al_is_null(al_head(args)) && al_equal(xan_t9c_ty_key(rty), "bool")));
  }()))) {
    return xan_err_cat("Inconsistent receiver types in trait method call ", what);
  } else {
    return xan_t9c_check_recv_args(
      al_tail(ps),
      al_tail(args),
      tvlc,
      rty,
      trlc,
      env,
      tvenv,
      cmap,
      gt,
      what
    );
  }
}

/// Resolve a call to a constrained generic into the monomorphic instance its argument types select,
/// after checking that any caller type variable passed in satisfies the callee's trait bounds.
[[nodiscard]] AlVal xan_t9c_rw_generic_call(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  const auto g = al_get(xan_t9c_gt_gmap(gt), xan_t9c_lc(al_head(e)));
  return xan_let_ok(
    (sol(xan_t9c_solve(g, al_tail(e), env, gt)))(_ck(xan_t9c_check_gen_args(al_at_c<5>(g), al_tail(e), g, tvenv, cmap, gt, ctx)), as(xan_t9c_rw_items(al_tail(e), env, tvenv, cmap, gt, ctx, nullptr))),
    al_cons(true, al_cons(xan_t9c_inst_name(al_at_c<1>(g), sol), as))
  );
}

/// Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target.
[[nodiscard]] AlVal xan_t9c_rw(auto e, auto env, auto tvenv, auto cmap, auto gt, auto ctx) {
  if (!al_is_pair(e)) {
    return xan_t9c_rw_atom(e, env, gt, ctx);
  } else if (!al_truthy(xan_proper_list_p(e))) {
    return al_cons(true, e);
  } else if (!al_is_sym(al_head(e))) {
    return xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, nullptr);
  } else if (al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit")) ||
    al_eq(al_head(e), al_sym("__xan_float"))) {
    return al_cons(true, e);
  } else if ((al_eq(al_head(e), al_sym("let")) ||
      al_eq(al_head(e), al_sym("let*")) ||
      al_eq(al_head(e), al_sym("par-let"))) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_t9c_rw_let(e, env, tvenv, cmap, gt, ctx);
  } else if ((al_eq(al_head(e), al_sym("bind")) || al_eq(al_head(e), al_sym("mv-let"))) &&
    (xan_proper_list_len(e) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_t9c_rw_bind(e, env, tvenv, cmap, gt, ctx);
  } else if (al_eq(al_head(e), al_sym("lambda")) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_t9c_rw_lambda(e, env, tvenv, cmap, gt, ctx);
  } else if ((al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))) &&
    (xan_proper_list_len(e) >= int64_t{2})) {
    return xan_t9c_rw_match(e, env, tvenv, cmap, gt, ctx);
  } else if (al_eq(al_head(e), al_sym("case")) && (xan_proper_list_len(e) >= int64_t{2})) {
    return xan_t9c_rw_case(e, env, tvenv, cmap, gt, ctx);
  } else if (al_has(xan_t9c_gt_mmap(gt), xan_t9c_lc(al_head(e)))) {
    return xan_t9c_rw_trait_call(e, env, tvenv, cmap, gt, ctx);
  } else if (al_has(xan_t9c_gt_gmap(gt), xan_t9c_lc(al_head(e)))) {
    return xan_t9c_rw_generic_call(e, env, tvenv, cmap, gt, ctx);
  } else {
    return xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, nullptr);
  }
}

/// Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`.
[[nodiscard]] AlVal xan_t9c_rw_params(auto ps, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xan_proper_list_p(p)) &&
      (xan_proper_list_len(p) == int64_t{3}) &&
      al_is_sym(al_head(p))) {
      return xan_let_ok(
        (pr(xan_t9c_rw(al_nth(int64_t{2}, p), env, tvenv, cmap, gt, ctx)))(),
        xan_t9c_rw_params(
          al_tail(ps),
          env,
          tvenv,
          cmap,
          gt,
          ctx,
          al_cons(al_list(al_head(p), al_nth(int64_t{1}, p), pr), acc)
        )
      );
    } else {
      return xan_t9c_rw_params(al_tail(ps), env, tvenv, cmap, gt, ctx, al_cons(p, acc));
    }
  }
}

/// Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses.
[[nodiscard]] AlVal xan_t9c_rw_def_body(auto es, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto ret_ty, auto ret_tvs, auto acc) {
  if (al_is_null(es)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto e = al_head(es);
    const auto is_ens = al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          xan_proper_list_p(e),
          [&]() -> AlVal {
            return (al_is_sym(al_head(e)) && al_equal(xan_t9c_lc(al_head(e)), "ensures"));
          }
        );
      }
    );
    const auto e_env = al_if((al_truthy(is_ens) && al_truthy(xan_t9c_env_type_p(ret_ty, xan_t9c_gt_mts(gt)))), [&]() { return al_put(env, "result", ret_ty); }, [&]() { return env; });
    const auto e_tv = al_if((al_truthy(is_ens) && (!al_is_null(ret_tvs))), [&]() { return al_put(tvenv, "result", ret_tvs); }, [&]() { return tvenv; });
    return xan_let_ok(
      (r(xan_t9c_rw(e, e_env, e_tv, cmap, gt, ctx)))(),
      xan_t9c_rw_def_body(
        al_tail(es),
        env,
        tvenv,
        cmap,
        gt,
        ctx,
        ret_ty,
        ret_tvs,
        al_cons(r, acc)
      )
    );
  }
}

/// Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
/// preserve any capability annotation, and rewrite contracts and body forms.
[[nodiscard]] AlVal xan_t9c_rw_tail(auto tl, auto env, auto tvenv, auto cmap, auto gt, auto ctx, auto ret_tvs) {
  const auto has_ret = al_and(
    al_is_pair(tl),
    [&]() -> AlVal {
      return al_and(xan_arrow_sym_p(al_head(tl)), [&]() -> AlVal { return al_is_pair(al_tail(tl)); });
    }
  );
  const auto rt = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(tl)); }, [&]() { return nullptr; });
  const auto mts = xan_t9c_gt_mts(gt);
  const auto is_ref = al_and(has_ret, [&]() -> AlVal { return xan_t9c_ret_ref_p(rt, nullptr, mts); });
  const auto rbase = al_if(al_truthy(has_ret), [&]() { return xan_t9c_ret_base(rt, nullptr, mts); }, [&]() { return nullptr; });
  const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(tl)); }, [&]() { return tl; });
  const auto r_env = al_if(al_truthy(xan_t9c_env_type_p(rbase, mts)), [&]() { return al_put(env, "result", rbase); }, [&]() { return env; });
  const auto r_tv = al_if((!al_is_null(ret_tvs)), [&]() { return al_put(tvenv, "result", ret_tvs); }, [&]() { return tvenv; });
  return xan_let_ok(
    (rt2(
      [&]() -> AlVal {
        if (al_truthy(is_ref)) {
          return xan_let_ok(
            (pr(xan_t9c_rw(al_head(al_tail(rt)), r_env, r_tv, cmap, gt, ctx)))(),
            al_cons(true, al_list(al_head(rt), pr))
          );
        } else {
          return al_cons(true, rt);
        }
      }()
    ))(bd(xan_t9c_rw_def_body(rest1, env, tvenv, cmap, gt, ctx, rbase, ret_tvs, nullptr))),
    al_cons(true, al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(tl), al_cons(rt2, bd)); }, [&]() { return bd; }))
  );
}

/// Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
/// contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
[[nodiscard]] AlVal xan_t9c_emit_impl(auto ms, auto trlc, auto tylc, auto implmeth, auto gt, auto acc) {
  if (al_is_null(ms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = al_get(implmeth, xan_t9c_meth_key(trlc, tylc, xan_t9c_lc(al_at_c<0>(al_head(ms)))));
    const auto nm = al_at_c<5>(r);
    const auto env = xan_t9c_param_env(al_at_c<1>(r), AlMap{}, xan_t9c_gt_mts(gt));
    const auto ctx = al_cat("impl method ", al_str(nm));
    return xan_let_ok(
      (_s(xan_t9c_check_shadow(xan_t9c_param_names(al_at_c<1>(r), nullptr), gt, ctx)))(cs(
        xan_t9c_rw_def_body(
          al_at_c<3>(r),
          env,
          AlMap{},
          AlMap{},
          gt,
          ctx,
          al_at_c<2>(r),
          nullptr,
          nullptr
        )
      ), bd(xan_t9c_rw_items(al_at_c<4>(r), env, AlMap{}, AlMap{}, gt, ctx, nullptr))),
      xan_t9c_emit_impl(
        al_tail(ms),
        trlc,
        tylc,
        implmeth,
        gt,
        al_cons(al_cons(al_sym("def"), al_cons(nm, al_cons(al_at_c<1>(r), al_cons(al_sym("->"), al_cons(al_at_c<2>(r), xan_append_fast(cs, bd)))))), acc)
      )
    );
  }
}

/// Emit one monomorphic instance of a constrained generic at a concrete type tuple.
[[nodiscard]] AlVal xan_t9c_emit_inst(auto g, auto tys, auto gt) {
  const auto tymap = xan_t9c_bind_tymap(al_at_c<2>(g), tys, AlMap{});
  const auto nm = xan_t9c_inst_name(al_at_c<1>(g), tys);
  const auto ps0 = xan_t9c_subst_params(al_at_c<5>(g), tymap, nullptr, xan_t9c_gt_mts(gt));
  const auto env = xan_t9c_param_env(ps0, AlMap{}, xan_t9c_gt_mts(gt));
  const auto tvenv = xan_t9c_param_tvenv(al_at_c<5>(g), al_at_c<2>(g), AlMap{});
  const auto cmap = xan_t9c_cmap(al_at_c<2>(g), al_at_c<3>(g), AlMap{});
  const auto gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
  const auto ret_tvs = xan_t9c_ty_tvs(gret, al_at_c<2>(g), nullptr);
  const auto ctx = al_cat("constrained generic instance ", al_str(nm));
  return xan_let_ok(
    (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps0, nullptr), gt, ctx)))(ps(xan_t9c_rw_params(ps0, env, tvenv, cmap, gt, ctx, nullptr)), tl(
      xan_t9c_rw_tail(
        xan_t9c_subst_tail(al_at_c<6>(g), tymap, al_at_c<2>(g), xan_t9c_gt_mts(gt)),
        env,
        tvenv,
        cmap,
        gt,
        ctx,
        ret_tvs
      )
    )),
    al_cons(true, al_cons(al_at_c<0>(g), al_cons(al_if(al_is_null(al_at_c<4>(g)), [&]() { return nm; }, [&]() { return al_cons(nm, al_at_c<4>(g)); }), al_cons(ps, tl))))
  );
}

/// Emit every instance a constrained generic needs, one per concrete type tuple of its constraints.
[[nodiscard]] AlVal xan_t9c_emit_insts(auto g, auto tuples, auto gt, auto acc) {
  if (al_is_null(tuples)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (i(xan_t9c_emit_inst(g, al_head(tuples), gt)))(),
      xan_t9c_emit_insts(g, al_tail(tuples), gt, al_cons(i, acc))
    );
  }
}

/// Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets.
[[nodiscard]] AlVal xan_t9c_emit_def(auto f, auto gt0) {
  const auto gt = xan_t9c_mask_gt(gt0, al_head(al_tail(f)));
  const auto ctx = al_cat("function ", al_str(xan_t9c_hdr_name(al_head(al_tail(f)))));
  const auto env = xan_t9c_param_env(al_nth(int64_t{2}, f), AlMap{}, xan_t9c_gt_mts(gt));
  return xan_let_ok(
    (_s(xan_t9c_check_shadow(xan_t9c_param_names(al_nth(int64_t{2}, f), nullptr), gt, ctx)))(ps(xan_t9c_rw_params(al_nth(int64_t{2}, f), env, AlMap{}, AlMap{}, gt, ctx, nullptr)), tl(xan_t9c_rw_tail(al_tail(al_tail(al_tail(f))), env, AlMap{}, AlMap{}, gt, ctx, nullptr))),
    al_cons(true, al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps, tl))))
  );
}

/// Remove one definition's own type parameter names from the modelled-type set.
[[nodiscard]] AlVal xan_t9c_mask_mts(auto names, auto mts) {
  if (!al_is_pair(names)) {
    return mts;
  } else if (al_truthy(xan_name_sym_p(al_head(names)))) {
    return xan_t9c_mask_mts(al_tail(names), al_del(mts, xan_t9c_lc(al_head(names))));
  } else if (al_is_pair(al_head(names)) &&
    al_is_sym(al_head(al_head(names))) &&
    (!al_is_null(al_head(al_head(names))))) {
    return xan_t9c_mask_mts(al_tail(names), al_del(mts, xan_t9c_lc(al_head(al_head(names)))));
  } else {
    return xan_t9c_mask_mts(al_tail(names), mts);
  }
}

/// Table of one definition: inside a parameterized def its own type variables shadow any declared type of
/// the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
[[nodiscard]] AlVal xan_t9c_mask_gt(auto gt, auto hdr) {
  if (!(al_is_pair(hdr) && al_truthy(xan_proper_list_p(hdr)) && al_is_pair(al_tail(hdr)))) {
    return gt;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(gt),
      al_at_c<1>(gt),
      al_at_c<2>(gt),
      al_at_c<3>(gt),
      al_at_c<4>(gt),
      al_at_c<5>(gt),
      al_at_c<6>(gt),
      al_at_c<7>(gt),
      xan_t9c_mask_mts(al_tail(hdr), xan_t9c_gt_mts(gt)),
      al_at_c<9>(gt),
      al_at_c<10>(gt),
      al_at_c<11>(gt),
    };
  }
}

/// Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings.
[[nodiscard]] AlVal xan_t9c_emit_loop(auto forms, auto gt, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_truthy(xan_proper_list_p(f)) && al_is_sym(al_head(f)))) {
      return xan_t9c_emit_loop(al_tail(forms), gt, al_cons(f, acc));
    } else if (al_eq(al_head(f), al_sym("trait"))) {
      return xan_t9c_emit_loop(al_tail(forms), gt, acc);
    } else if (al_eq(al_head(f), al_sym("impl")) && al_truthy(xan_t9c_pimpl_form_p(f))) {
      return xan_t9c_emit_loop(al_tail(forms), gt, acc);
    } else if (al_eq(al_head(f), al_sym("impl"))) {
      const auto trlc = xan_t9c_lc(al_head(al_head(al_tail(f))));
      const auto tylc = xan_t9c_ty_key(al_nth(int64_t{1}, al_head(al_tail(f))));
      const auto trec = al_get(xan_t9c_gt_traits(gt), trlc);
      return xan_let_ok(
        (ds(xan_t9c_emit_impl(al_at_c<2>(trec), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, nullptr)))(),
        xan_t9c_emit_loop(al_tail(forms), gt, xan_rev_append(ds, acc))
      );
    } else if (al_truthy(xan_def_head_p(al_head(f))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xan_t9c_constrained_hdr_p(al_head(al_tail(f))))) {
      const auto g = al_get(xan_t9c_gt_gmap(gt), xan_t9c_lc(xan_t9c_hdr_name(al_head(al_tail(f)))));
      return xan_let_ok(
        (_raw(xan_t9c_check_generic_raw(g, gt)))(is(
          xan_t9c_emit_insts(
            g,
            al_get(xan_t9c_gt_imap(gt), xan_t9c_lc(al_at_c<1>(g))),
            gt,
            nullptr
          )
        )),
        xan_t9c_emit_loop(al_tail(forms), gt, xan_rev_append(is, acc))
      );
    } else if (al_truthy(xan_def_head_p(al_head(f))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xan_proper_list_p(al_nth(int64_t{2}, f)))) {
      return xan_let_ok(
        (nf(xan_t9c_emit_def(f, gt)))(),
        xan_t9c_emit_loop(al_tail(forms), gt, al_cons(nf, acc))
      );
    } else {
      return xan_t9c_emit_loop(al_tail(forms), gt, al_cons(f, acc));
    }
  }
}

/// Seed the return-type table from the program's plain defs, keeping every readable declared return type.
[[nodiscard]] AlVal xan_t9c_rmap_defs(auto keys, auto defret, auto rmap) {
  if (al_is_null(keys)) {
    return rmap;
  } else {
    const auto v = al_get(defret, al_head(keys));
    return xan_t9c_rmap_defs(
      al_tail(keys),
      defret,
      al_put(rmap, al_head(keys), al_if(al_truthy(xan_t9c_type_expr_p(v)), [&]() { return v; }, [&]() { return nullptr; }))
    );
  }
}

/// Index the lowered impl functions with their concrete return types, so callers infer through a trait call.
[[nodiscard]] AlVal xan_t9c_rmap_impls(auto keys, auto implmeth, auto rmap) {
  if (al_is_null(keys)) {
    return rmap;
  } else {
    const auto r = al_get(implmeth, al_head(keys));
    return xan_t9c_rmap_impls(
      al_tail(keys),
      implmeth,
      al_put(rmap, xan_t9c_lc(al_at_c<5>(r)), al_if(al_truthy(xan_t9c_type_expr_p(al_at_c<2>(r))), [&]() { return al_at_c<2>(r); }, [&]() { return nullptr; }))
    );
  }
}

/// Index every monomorphic instance with its substituted return type.
[[nodiscard]] AlVal xan_t9c_rmap_insts(auto g, auto tuples, auto rmap, auto mts) {
  if (al_is_null(tuples)) {
    return rmap;
  } else {
    const auto rt = xan_t9c_subst_ty(
      xan_t9c_gret(g, mts),
      xan_t9c_bind_tymap(al_at_c<2>(g), al_head(tuples), AlMap{})
    );
    return xan_t9c_rmap_insts(
      g,
      al_tail(tuples),
      al_put(rmap, xan_t9c_lc(xan_t9c_inst_name(al_at_c<1>(g), al_head(tuples))), al_if(al_truthy(xan_t9c_type_expr_p(rt)), [&]() { return rt; }, [&]() { return nullptr; })),
      mts
    );
  }
}

/// Build the instance table of every constrained generic, bounding how many instances one program may demand.
[[nodiscard]] AlVal xan_t9c_build_imap(auto gkeys, auto gmap, auto impltypes, auto imap, auto rmap, auto total, auto mts) {
  if (al_is_null(gkeys)) {
    return al_cons(true, al_cons(imap, rmap));
  } else {
    const auto g = al_get(gmap, al_head(gkeys));
    return xan_let_ok(
      (_c(xan_t9c_check_constraints(al_at_c<3>(g), impltypes, al_at_c<1>(g))))(),
      [&]() -> AlVal {
        if (xan_t9c_tuple_count(al_at_c<3>(g), impltypes, int64_t{1}, int64_t{64}) > int64_t{64}) {
          return al_cons(nullptr, "Too many monomorphic instances of constrained generics (limit 64)");
        } else {
          const auto tuples = xan_t9c_tuples(al_at_c<3>(g), impltypes);
          const auto n = al_fx_add(total, xan_proper_list_len(tuples));
          if (n > int64_t{64}) {
            return al_cons(nullptr, "Too many monomorphic instances of constrained generics (limit 64)");
          } else {
            return xan_t9c_build_imap(
              al_tail(gkeys),
              gmap,
              impltypes,
              al_put(imap, al_head(gkeys), tuples),
              xan_t9c_rmap_insts(g, tuples, rmap, mts),
              n,
              mts
            );
          }
        }
      }()
    );
  }
}

/// Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built.
[[nodiscard]] AlVal xan_t9c_tuple_count(auto trs, auto impltypes, auto acc, auto cap) {
  if (al_is_null(trs)) {
    return acc;
  } else if (acc > cap) {
    return acc;
  } else {
    return xan_t9c_tuple_count(
      al_tail(trs),
      impltypes,
      al_fx_mul(acc, xan_proper_list_len(xan_t9c_intersect_types(al_head(trs), impltypes))),
      cap
    );
  }
}

/// Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
/// hoists whole modules above the top level, so without this a module's impl or constrained generic could be
/// collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
/// still has to name a trait declared before it.
[[nodiscard]] AlVal xan_t9c_traits_first(auto forms) {
  return xan_append_fast(
    xan_t9c_pick_traits(forms, true, nullptr),
    xan_t9c_pick_traits(forms, nullptr, nullptr)
  );
}

/// One side of the trait partition: `want` selects the trait declarations, its negation everything else.
[[nodiscard]] AlVal xan_t9c_pick_traits(auto forms, auto want, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto is_tr = al_and(
      al_is_pair(al_head(forms)),
      [&]() -> AlVal {
        return al_and(
          xan_proper_list_p(al_head(forms)),
          [&]() -> AlVal {
            return (al_is_sym(al_head(al_head(forms))) && al_eq(al_head(al_head(forms)), al_sym("trait")));
          }
        );
      }
    );
    return xan_t9c_pick_traits(
      al_tail(forms),
      want,
      al_if(((al_truthy(want) && al_truthy(is_tr)) || (al_is_null(want) && (!al_truthy(is_tr)))), [&]() { return al_cons(al_head(forms), acc); }, [&]() { return acc; })
    );
  }
}

/// Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
/// It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
/// it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
/// over a modelled scalar, which carry impls on their own nominal key.
[[nodiscard]] AlVal xan_t9c_desugar(auto forms0, auto nts) {
  if (!al_truthy(xan_t9c_present_p(forms0))) {
    return al_cons(true, forms0);
  } else {
    return xan_let_ok(
      (forms1(al_cons(true, forms0)))(),
      [&]() -> AlVal {
        const auto forms = xan_t9c_traits_first(xan_norm_struct_forms(forms1, nullptr));
        const auto bad = xan_t9c_scan_reserved(al_list(forms));
        if (!al_is_null(bad)) {
          return xan_err_cat("Reserved Wave-T9C name is not allowed in source: ", bad);
        } else {
          const auto mts = xan_t9c_mts(forms, nts);
          const auto sops = xan_t9c_sops(forms, AlMap{});
          return xan_let_ok(
            (c(
              xan_t9c_collect_loop(
                forms,
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                AlMap{},
                mts
              )
            ))(),
            [&]() -> AlVal {
              const auto traits = al_at_c<0>(c);
              const auto mmap = al_at_c<1>(c);
              const auto gmap = al_at_c<5>(c);
              const auto defret = al_at_c<6>(c);
              const auto smap = al_at_c<7>(c);
              return xan_let_ok(
                (pis(xan_t9c_collect_pimpls(forms, traits, nullptr)))(_po(xan_t9c_check_pimpl_overlap(pis, AlMap{})), pst(
                  xan_t9c_pimpl_fix(
                    pis,
                    xan_t9c_collect_demand(al_list(forms), nullptr),
                    traits,
                    std::vector<AlVal>{
                      al_at_c<2>(c),
                      al_at_c<3>(c),
                      al_at_c<4>(c),
                      int64_t{0},
                      nullptr,
                      nullptr,
                      AlMap{},
                    },
                    mts,
                    xan_t9c_pimpl_depth_cap()
                  )
                )),
                [&]() -> AlVal {
                  const auto implset = al_at_c<0>(pst);
                  const auto implmeth = al_at_c<1>(pst);
                  const auto impltypes = al_at_c<2>(pst);
                  const auto geninsts = al_reverse(al_at_c<5>(pst));
                  return xan_let_ok(
                    (_c1(xan_t9c_check_name_clashes(al_map_keys(mmap), defret, "Trait method")))(_c2(xan_t9c_check_name_clashes(al_map_keys(gmap), defret, "Constrained generic")), _c3(xan_t9c_check_name_clashes(al_map_keys(mmap), gmap, "Trait method")), _c4(xan_t9c_check_super_impls(al_map_keys(traits), traits, impltypes, implset)), im(
                      xan_t9c_build_imap(
                        al_map_keys(gmap),
                        gmap,
                        impltypes,
                        AlMap{},
                        xan_t9c_rmap_sops(
                          al_map_keys(sops),
                          sops,
                          xan_t9c_rmap_impls(
                            al_map_keys(implmeth),
                            implmeth,
                            xan_t9c_rmap_defs(al_map_keys(defret), defret, AlMap{})
                          )
                        ),
                        int64_t{0},
                        mts
                      )
                    )),
                    [&]() -> AlVal {
                      const auto tsigs = xat9_signatures(forms, AlMap{});
                      const auto aerr = xat9_alias_error(tsigs);
                      if (al_truthy(aerr)) {
                        return al_cons(nullptr, aerr);
                      } else {
                        const auto gt = std::vector<AlVal>{
                          traits,
                          mmap,
                          implset,
                          implmeth,
                          impltypes,
                          gmap,
                          al_tail(im),
                          al_head(im),
                          mts,
                          smap,
                          xan_t9c_pmap(forms, AlMap{}),
                          tsigs,
                        };
                        return xan_let_ok(
                          (main_(xan_t9c_emit_loop(forms, gt, nullptr)))(gen(xan_t9c_emit_geninsts(geninsts, gt, nullptr))),
                          al_cons(true, xan_append_fast(gen, main_))
                        );
                      }
                    }()
                  );
                }()
              );
            }()
          );
        }
      }()
    );
  }
}

/// Carry the result types of the operations a struct or data declaration generates into the return-type
/// table, never over a type a definition of the same name already supplied.
[[nodiscard]] AlVal xan_t9c_rmap_sops(auto keys, auto sops, auto rmap) {
  if (al_is_null(keys)) {
    return rmap;
  } else {
    return xan_t9c_rmap_sops(
      al_tail(keys),
      sops,
      al_if(al_is_null(al_map_get_or(rmap, al_head(keys), nullptr)), [&]() { return al_put(rmap, al_head(keys), al_get(sops, al_head(keys))); }, [&]() { return rmap; })
    );
  }
}

/// Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err)
[[nodiscard]] AlVal xan_prepare_forms(auto raw_forms0) {
  return xan_let_ok(rf(xan_t21_refine_desugar(raw_forms0))(), xan_prepare_forms_1(rf));
}

/// Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`).
[[nodiscard]] AlVal xan_prepare_forms_1(auto raw_forms0) {
  const auto struct_forms = xan_norm_struct_forms(raw_forms0, nullptr);
  const auto nts = xan_t21a_nominal_scalars(struct_forms);
  return xan_let_ok(
    t21af(xan_t21a_desugar(struct_forms))(t18f(xan_t18a_desugar(t21af)), nforms(al_if(al_truthy(xan_mnorm_needed_p(t18f, nullptr)), [&]() { return xan_mnorm_eval(t18f, nullptr); }, [&]() { return al_cons(true, t18f); })), flat(xan_flatten_modules(nforms)), threaded(xan_expand_thread_forms(flat)), t21f(al_if(al_truthy(xat21_has_dyn_p(al_list(threaded))), [&]() { return xan_t21_dyn_desugar(threaded, nforms, xan_t18b_compute_reach(threaded), nts); }, [&]() { return al_cons(true, threaded); })), t18bf(xan_t18b_desugar(t21f)), t15f(xan_t15_desugar(t18bf)), forms(xan_t9c_desugar(t15f, nts)), tav(xan_collect_type_arities(forms, AlMap{}, AlMap{}, nullptr, AlMap{})), rr(xan_t12_collect_refines(al_at_c<2>(tav), al_at_c<0>(tav), al_at_c<1>(tav), AlMap{})), rawmap(
      xan_t12_inherit_refines(
        al_at_c<2>(tav),
        xan_t12_max_ref_depth(),
        al_tail(rr),
        al_head(rr)
      )
    ), _ar(xan_t12_check_alias_refines(al_at_c<2>(tav), al_tail(rr), rawmap)), namap0(xan_validate_and_norm_aliases(al_at_c<2>(tav), al_at_c<0>(tav), al_tail(rr))), norm_amap(xan_t12_attach_refines(al_at_c<2>(tav), rawmap, namap0, AlMap{})), dv(
      xan_collect_decls(
        forms,
        al_at_c<0>(tav),
        norm_amap,
        AlMap{},
        nullptr,
        AlMap{},
        AlMap{},
        nullptr,
        AlMap{},
        nullptr,
        AlMap{},
        AlMap{},
        AlMap{}
      )
    )),
    [&]() -> AlVal {
      const auto tmap = al_at_c<0>(tav);
      const auto smap = al_at_c<0>(dv);
      const auto snames = al_at_c<1>(dv);
      const auto dmap = al_at_c<2>(dv);
      const auto vmap = al_at_c<3>(dv);
      const auto defuns = al_at_c<4>(dv);
      const auto fnmap = al_at_c<5>(dv);
      const auto laws = al_at_c<6>(dv);
      const auto effects = al_at_c<7>(dv);
      const auto allowed = al_at_c<8>(dv);
      return xan_let_ok(
        (_a1(xan_audit_all_defuns(defuns, allowed, effects, dmap, smap, vmap, tmap, norm_amap)))(_a2(xan_audit_all_laws(laws, allowed, effects, dmap, smap, vmap, AlMap{}, tmap, norm_amap))),
        [&]() -> AlVal {
          const auto cg = xan_build_cg(defuns, fnmap, AlMap{});
          const auto recursion = xan_cg_scan_typed(defuns, cg, AlMap{});
          return xan_let_ok(
            (tsigs(xan_build_tsigs(defuns, smap, dmap, recursion, AlMap{})))(),
            al_cons(true, std::vector<AlVal>{
              smap,
              dmap,
              vmap,
              defuns,
              fnmap,
              laws,
              tsigs,
              cg,
              xan_build_sopmap(snames, smap, AlMap{}),
              recursion,
              tmap,
              norm_amap,
              allowed,
              effects,
            })
          );
        }()
      );
    }()
  );
}

/// Master Verification Entrypoint for parsed AST forms
/// Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
[[nodiscard]] AlVal xan_verify_forms(auto raw_forms) {
  return xan_let_ok(
    p(xan_prepare_forms(raw_forms))(),
    [&]() -> AlVal {
      const auto smap = al_at_c<0>(p);
      const auto dmap = al_at_c<1>(p);
      const auto vmap = al_at_c<2>(p);
      const auto defuns = al_at_c<3>(p);
      const auto fnmap = al_at_c<4>(p);
      const auto laws = al_at_c<5>(p);
      const auto tsigs = al_at_c<6>(p);
      const auto cg = al_at_c<7>(p);
      const auto sopmap = al_at_c<8>(p);
      const auto tmap = al_at_c<10>(p);
      const auto norm_amap = al_at_c<11>(p);
      return xan_let_ok(
        (_cv(xan_t12_check_call_vlens(defuns, fnmap)))(_ec(xan_t12_check_eff_ctors_in(defuns, sopmap, vmap, smap, dmap, tsigs)), vd(
          xan_verify_all_defuns(
            defuns,
            smap,
            dmap,
            vmap,
            fnmap,
            tsigs,
            cg,
            sopmap,
            al_at_c<9>(p),
            tmap,
            norm_amap,
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        ), vl(
          xan_verify_all_laws(
            laws,
            smap,
            dmap,
            vmap,
            fnmap,
            tsigs,
            cg,
            sopmap,
            tmap,
            norm_amap,
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )),
        al_cons(true, std::vector<AlVal>{
          xan_proper_list_len(defuns),
          al_at_c<0>(vd),
          al_at_c<0>(vl),
          al_fx_add(al_at_c<1>(vd), al_at_c<1>(vl)),
          al_fx_add(al_at_c<2>(vd), al_at_c<2>(vl)),
        })
      );
    }()
  );
}

/// Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification.
[[nodiscard]] XanRespair xan_verify_source(std::string src) {
  return xan_let_ok(
    forms(xan_parse_lisp(src))(),
    xan_verify_forms(xan_t18c_erase_forms(forms, nullptr))
  );
}

