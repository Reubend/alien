// [Alien pure view (cpp) | 257 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_be_leaf_iv_pow2_acc(auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_bcm_loop(auto m, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_uand_acc(auto u1, auto u2, auto bit, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_shift2(auto op, auto a, auto b, auto ob);
[[nodiscard]] AlVal xa_be_leaf_iv_shift_rng(auto op, auto a, auto klo, auto khi);
[[nodiscard]] AlVal xa_be_leaf_iv_rf_swap(auto p);
[[nodiscard]] AlVal xa_be_leaf_iv_brefs(auto os, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_names(auto blks, auto b, auto nb, auto m);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_ptys(auto ps, auto m);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_blks(auto blks, auto b, auto nb, auto bi, auto c);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_pblks(auto ps, auto b, auto m);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_bp_tys(auto ps, auto ty, auto seen, auto entry_p);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_insts(auto insts, auto i, auto n, auto b, auto im, auto ty);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_dsts(auto ds, auto b, auto ins, auto im, auto ty);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_edges(auto refs, auto b, auto bi, auto sm, auto pm);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_uses(auto blks, auto b, auto nb, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_uses_insts(auto insts, auto i, auto n, auto b, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_uses_ops(auto os, auto b, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_xuses(auto cfg, auto b, auto nb, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_pidx(auto ps, auto vn, auto i);
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_cmp(auto cfg, auto oc, auto b, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_insts(auto cfg, auto insts, auto i, auto n, auto b, auto um);
[[nodiscard]] AlVal xa_be_leaf_iv_preds(auto cfg, auto b);
[[nodiscard]] AlVal xa_be_leaf_iv_rpo_loop(auto cfg, auto stk, auto seen, auto post);
[[nodiscard]] AlVal xa_be_leaf_iv_idom_fix(auto cfg, auto rest, auto pos, auto idom, auto guard);
[[nodiscard]] AlVal xa_be_leaf_iv_idom_pass(auto cfg, auto bs, auto pos, auto idom, auto chg);
[[nodiscard]] AlVal xa_be_leaf_iv_idom_preds(auto ps, auto pos, auto idom, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_isect(auto a, auto b, auto pos, auto idom);
[[nodiscard]] AlVal xa_be_leaf_iv_retreat_ok_p(auto rs, auto b, auto pos, auto idom);
[[nodiscard]] AlVal xa_be_leaf_iv_def(auto cfg, auto nm);
[[nodiscard]] AlVal xa_be_leaf_iv_def_blk(auto cfg, auto nm);
[[nodiscard]] AlVal xa_be_leaf_iv_key_f(auto cfg, auto nm, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_vkey_f(auto cfg, auto v, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_ckey(auto cfg, auto nm);
[[nodiscard]] AlVal xa_be_leaf_iv_oty(auto cfg, auto o);
[[nodiscard]] AlVal xa_be_leaf_iv_env_merge_ks(auto a, auto b, auto ks);
[[nodiscard]] AlVal xa_be_leaf_iv_vargs(auto ins);
[[nodiscard]] AlVal xa_be_leaf_iv_sr_lin(auto st, auto env, auto cfg, auto sub_p, auto oa, auto ob);
[[nodiscard]] AlVal xa_be_leaf_iv_select_eval(auto st, auto env, auto cfg, auto oc, auto ox, auto oy);
[[nodiscard]] AlVal xa_be_leaf_iv_sel_op(auto st, auto env, auto cfg, auto o, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_sel_op_step(auto st, auto env, auto cfg, auto k, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_rem(auto cfg, auto oa, auto ob, auto va);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_qd(auto cfg, auto qdi);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_shq(auto cfg, auto sop, auto qop, auto sub_p);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_i64_dst_p(auto i);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_q_ok_p(auto cfg, auto q, auto xk, auto d, auto xhi);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_ineq(auto m, auto p, auto d, auto xhi);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_umulh(auto cfg, auto src, auto xk);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_addsh(auto cfg, auto src, auto xk);
[[nodiscard]] AlVal xa_be_leaf_iv_gm_addsh1(auto cfg, auto t1, auto t3, auto xk);
[[nodiscard]] AlVal xa_be_leaf_iv_pidx_name(auto ps, auto nm, auto j);
[[nodiscard]] AlVal xa_be_leaf_iv_single_edge_var(auto pr, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_mask_rem(auto cfg, auto oa, auto ob, auto va);
[[nodiscard]] AlVal xa_be_leaf_iv_mid(auto st, auto env, auto cfg, auto oa, auto ob);
[[nodiscard]] AlVal xa_be_leaf_iv_mid1(auto st, auto env, auto cfg, auto oa, auto om);
[[nodiscard]] AlVal xa_be_leaf_iv_hconst(auto o, auto dty);
[[nodiscard]] AlVal xa_be_leaf_iv_b1_of(auto st, auto o);
[[nodiscard]] AlVal xa_be_leaf_iv_rf_map(auto st, auto env, auto cfg, auto as, auto pr);
[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp(auto st, auto p, auto e0);
[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_ks(auto st, auto im, auto ks, auto e0);
[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_e0(auto cfg, auto st, auto p, auto pm, auto im, auto rks, auto e0);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_chain_parent(auto cfg, auto st, auto p, auto pm, auto e0, auto im, auto nk, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_ps(auto st, auto pks, auto e0);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_entry_ps(auto cfg, auto ps, auto seeds, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ps(auto cfg, auto ks, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_blks(auto cfg, auto b, auto nb, auto ks, auto strict_p);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ps1(auto cfg, auto ps, auto j, auto pr, auto ks, auto strict_p);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_args_in_p(auto cfg, auto pr, auto j, auto ks, auto strict_p, auto hit);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_br_ns(auto cfg, auto b, auto nb, auto pks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ns(auto cfg, auto ks, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_sub_src(auto cfg, auto st, auto eenv, auto nm);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_live_in_p(auto st, auto b, auto pm, auto k);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_pidx(auto cfg, auto ps, auto j, auto m);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_edge_ok_p(auto st, auto pm, auto e, auto n, auto pk);
[[nodiscard]] AlVal xa_be_leaf_iv_blk_imp_ns(auto st, auto b, auto pm, auto frs, auto env, auto nks, auto pks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_blk_imp_ps(auto st, auto b, auto pm, auto frs, auto env, auto n, auto pks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_eq_ks(auto a, auto b, auto ks);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_sound_ks(auto st, auto b, auto pm, auto frs, auto im, auto ks);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_sound_ps(auto st, auto b, auto pm, auto frs, auto n, auto pks);
[[nodiscard]] AlVal xa_be_leaf_iv_step_addsub(auto cfg, auto z, auto xk, auto shl3_p);
[[nodiscard]] AlVal xa_be_leaf_iv_step_base_p(auto cfg, auto o, auto xk, auto shl3_p);
[[nodiscard]] AlVal xa_be_leaf_iv_invariant_p(auto cfg, auto idom, auto h, auto o, auto pass_names);
[[nodiscard]] AlVal xa_be_leaf_iv_entry_param_p(auto cfg, auto k);
[[nodiscard]] AlVal xa_be_leaf_iv_hdr_off(auto cfg, auto ps, auto pass, auto op, auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_iv_slot_ref(auto rs, auto k);
[[nodiscard]] AlVal xa_be_leaf_iv_backs_dom_p(auto idom, auto c, auto backs);
[[nodiscard]] AlVal xa_be_leaf_iv_all_same_p(auto xs, auto x);
[[nodiscard]] AlVal xa_be_leaf_iv_steps_z8_p(auto xs);
[[nodiscard]] AlVal xa_be_leaf_iv_list_max(auto xs);
[[nodiscard]] AlVal xa_be_leaf_iv_list_ext(auto xs, auto acc, auto max_p);
[[nodiscard]] AlVal xa_be_leaf_iv_list_min(auto xs);
[[nodiscard]] AlVal xa_be_leaf_iv_pcontribs(auto st, auto b, auto rs, auto j, auto ps);
[[nodiscard]] AlVal xa_be_leaf_iv_gvals(auto st, auto b, auto ents, auto env, auto ps, auto lp, auto fr, auto gl, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_gfacts(auto cfg, auto gs, auto m);
[[nodiscard]] AlVal xa_be_leaf_iv_plist(auto st, auto b, auto frs, auto ents, auto aps, auto ps, auto j, auto lp, auto fr, auto gs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_env_eq_ks(auto a, auto b, auto ks);
[[nodiscard]] AlVal xa_be_leaf_iv_ef_stale(auto ef, auto b, auto efk);
[[nodiscard]] AlVal xa_be_leaf_iv_ef_drop(auto ef, auto ks);
[[nodiscard]] AlVal xa_be_leaf_iv_dependents_ck(auto st, auto b, auto ck);
[[nodiscard]] AlVal xa_be_leaf_iv_ref_tgts(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_readers(auto st, auto nms, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_readers(auto imp, auto bs, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_imp_mentions_p(auto im, auto ks, auto k);
[[nodiscard]] AlVal xa_be_leaf_iv_wl_ins(auto wl, auto b, auto pos);
[[nodiscard]] AlVal xa_be_leaf_iv_wl_ins_acc(auto wl, auto b, auto pos, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_minus_refs(auto frs, auto ents);
[[nodiscard]] AlVal xa_be_leaf_iv_minus_refs_acc(auto frs, auto ents, auto acc);
[[nodiscard]] AlVal xa_be_leaf_iv_chk_facts(auto st, auto fs);

/// 2^63, 2^64 and the signed/unsigned word bounds.
[[nodiscard]] AlVal xa_be_leaf_iv_p63() {
  return al_big_int("9223372036854775808");
}

[[nodiscard]] AlVal xa_be_leaf_iv_p64() {
  return al_big_int("18446744073709551616");
}

[[nodiscard]] AlVal xa_be_leaf_iv_smin() {
  return int64_t{-9223372036854775807LL-1};
}

[[nodiscard]] AlVal xa_be_leaf_iv_smax() {
  return int64_t{9223372036854775807LL};
}

[[nodiscard]] AlVal xa_be_leaf_iv_umax() {
  return al_big_int("18446744073709551615");
}

/// Exact integer minimum / maximum.
[[nodiscard]] AlVal xa_be_leaf_iv_min(auto a, auto b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_max(auto a, auto b) {
  if (a < b) {
    return b;
  } else {
    return a;
  }
}

/// Exact 2^k for 0 <= k.
[[nodiscard]] AlVal xa_be_leaf_iv_pow2(auto k) {
  return xa_be_leaf_iv_pow2_acc(k, int64_t{1});
}

[[nodiscard]] AlVal xa_be_leaf_iv_pow2_acc(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_iv_pow2_acc(al_fx_sub(k, int64_t{1}), (int64_t{2} * acc));
  }
}

/// Floor division of exact integer x by positive d (exact for negative x too).
[[nodiscard]] AlVal xa_be_leaf_iv_fdiv(auto x, auto d) {
  return al_div((x - al_mod(x, d)), d);
}

/// Round x up / down to a multiple of 8.
[[nodiscard]] AlVal xa_be_leaf_iv_ceil8(auto x) {
  if (al_mod(x, int64_t{8}) == int64_t{0}) {
    return x;
  } else {
    return (x + (int64_t{8} - al_mod(x, int64_t{8})));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_floor8(auto x) {
  return (x - al_mod(x, int64_t{8}));
}

/// Smallest 2^k - 1 >= max(a, b) for non-negative a, b (`bit_ceil_mask`).
[[nodiscard]] AlVal xa_be_leaf_iv_bcm(auto a, auto b) {
  return xa_be_leaf_iv_bcm_loop(xa_be_leaf_iv_max(a, b), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_iv_bcm_loop(auto m, auto acc) {
  if (m <= acc) {
    return acc;
  } else {
    return xa_be_leaf_iv_bcm_loop(m, ((acc * int64_t{2}) + int64_t{1}));
  }
}

/// Put every `key value` pair of the flat list kvs into map m.
[[nodiscard]] AlVal xa_be_leaf_iv_puts(auto m, auto kvs) {
  if (al_is_null(kvs) || al_is_null(al_tail(kvs))) {
    return m;
  } else {
    return xa_be_leaf_iv_puts(
      al_put(m, al_head(kvs), al_nth(int64_t{1}, kvs)),
      al_tail(al_tail(kvs))
    );
  }
}

/// Field accessors.
[[nodiscard]] AlVal xa_be_leaf_iv_lo(auto v) {
  return al_at_c<0>(v);
}

[[nodiscard]] AlVal xa_be_leaf_iv_hi(auto v) {
  return al_at_c<1>(v);
}

[[nodiscard]] AlVal xa_be_leaf_iv_ulo(auto v) {
  return al_at_c<2>(v);
}

[[nodiscard]] AlVal xa_be_leaf_iv_uhi(auto v) {
  return al_at_c<3>(v);
}

[[nodiscard]] AlVal xa_be_leaf_iv_z(auto v) {
  return al_at_c<4>(v);
}

/// The top word `(top_s, top_u, Z = false)`.
[[nodiscard]] AlVal xa_be_leaf_iv_top() {
  return std::vector<AlVal>{
    xa_be_leaf_iv_smin(),
    xa_be_leaf_iv_smax(),
    int64_t{0},
    xa_be_leaf_iv_umax(),
    nullptr,
  };
}

/// True when AV v is the top word.
[[nodiscard]] AlVal xa_be_leaf_iv_top_p(auto v) {
  return (al_is_vec(v) &&
    (xa_be_leaf_iv_lo(v) == xa_be_leaf_iv_smin()) &&
    (xa_be_leaf_iv_hi(v) == xa_be_leaf_iv_smax()) &&
    (xa_be_leaf_iv_ulo(v) == int64_t{0}) &&
    (xa_be_leaf_iv_uhi(v) == xa_be_leaf_iv_umax()) &&
    (!al_truthy(xa_be_leaf_iv_z(v))));
}

/// One bridging + Z-rounding pass: `lo >= 0 -> U := U intersect S`, `uhi <= 2^63 - 1 -> S := S intersect U` (the ONLY
/// cross-view inference), and `Z` rounds both views inward to multiples of 8.
[[nodiscard]] AlVal xa_be_leaf_iv_bridge(auto lo, auto hi, auto ulo, auto uhi, auto z) {
  const auto u1lo = al_if((lo >= int64_t{0}), [&]() { return xa_be_leaf_iv_max(ulo, lo); }, [&]() { return ulo; });
  const auto u1hi = al_if((lo >= int64_t{0}), [&]() { return xa_be_leaf_iv_min(uhi, hi); }, [&]() { return uhi; });
  const auto s1lo = al_if((u1hi <= xa_be_leaf_iv_smax()), [&]() { return xa_be_leaf_iv_max(lo, u1lo); }, [&]() { return lo; });
  const auto s1hi = al_if((u1hi <= xa_be_leaf_iv_smax()), [&]() { return xa_be_leaf_iv_min(hi, u1hi); }, [&]() { return hi; });
  if (al_truthy(z)) {
    return al_list(
      xa_be_leaf_iv_ceil8(s1lo),
      xa_be_leaf_iv_floor8(s1hi),
      xa_be_leaf_iv_ceil8(u1lo),
      xa_be_leaf_iv_floor8(u1hi)
    );
  } else {
    return al_list(s1lo, s1hi, u1lo, u1hi);
  }
}

/// Normalize raw bounds into an AV: clamp to the word ranges, bridge twice, and return 'bot when any view is empty
/// (an inverted interval is never stored).
[[nodiscard]] AlVal xa_be_leaf_iv_norm(auto lo, auto hi, auto ulo, auto uhi, auto z) {
  const auto b1 = xa_be_leaf_iv_bridge(
    xa_be_leaf_iv_max(lo, xa_be_leaf_iv_smin()),
    xa_be_leaf_iv_min(hi, xa_be_leaf_iv_smax()),
    xa_be_leaf_iv_max(ulo, int64_t{0}),
    xa_be_leaf_iv_min(uhi, xa_be_leaf_iv_umax()),
    z
  );
  const auto b2 = xa_be_leaf_iv_bridge(
    al_nth(int64_t{0}, b1),
    al_nth(int64_t{1}, b1),
    al_nth(int64_t{2}, b1),
    al_nth(int64_t{3}, b1),
    z
  );
  if ((al_nth(int64_t{0}, b2) > al_nth(int64_t{1}, b2)) ||
    (al_nth(int64_t{2}, b2) > al_nth(int64_t{3}, b2))) {
    return al_sym("bot");
  } else {
    return std::vector<AlVal>{
      al_nth(int64_t{0}, b2),
      al_nth(int64_t{1}, b2),
      al_nth(int64_t{2}, b2),
      al_nth(int64_t{3}, b2),
      al_if(al_truthy(z), [&]() { return true; }, [&]() { return nullptr; }),
    };
  }
}

/// An AV from a signed interval only (top unsigned view), or top_s when `ok` is false or the bounds leave the word.
[[nodiscard]] AlVal xa_be_leaf_iv_sv(auto ok, auto lo, auto hi, auto z) {
  if (al_truthy(ok) &&
    (lo >= xa_be_leaf_iv_smin()) &&
    (hi <= xa_be_leaf_iv_smax()) &&
    (lo <= hi)) {
    return xa_be_leaf_iv_norm(lo, hi, int64_t{0}, xa_be_leaf_iv_umax(), z);
  } else {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_smin(),
      xa_be_leaf_iv_smax(),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      z
    );
  }
}

/// Combine an S result `sv` and a U result `(uok ulo uhi)` into one AV (each view keeps its own proof).
[[nodiscard]] AlVal xa_be_leaf_iv_su(auto sv, auto uok, auto ulo, auto uhi, auto z) {
  const auto u_ok = al_and(
    uok,
    [&]() -> AlVal {
      return ((ulo >= int64_t{0}) && (uhi <= xa_be_leaf_iv_umax()) && (ulo <= uhi));
    }
  );
  if (al_eq(sv, al_sym("bot"))) {
    return al_sym("bot");
  } else {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_lo(sv),
      xa_be_leaf_iv_hi(sv),
      al_if(al_truthy(u_ok), [&]() { return ulo; }, [&]() { return int64_t{0}; }),
      al_if(al_truthy(u_ok), [&]() { return uhi; }, [&]() { return xa_be_leaf_iv_umax(); }),
      z
    );
  }
}

/// Hull (non-loop block-parameter join); 'bot is the identity.
[[nodiscard]] AlVal xa_be_leaf_iv_join(auto a, auto b) {
  if (al_eq(a, al_sym("bot"))) {
    return b;
  } else if (al_eq(b, al_sym("bot"))) {
    return a;
  } else {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_min(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b)),
      xa_be_leaf_iv_max(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)),
      xa_be_leaf_iv_min(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)),
      xa_be_leaf_iv_max(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)),
      al_and(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); })
    );
  }
}

/// Intersection (refinement); 'bot when empty.
[[nodiscard]] AlVal xa_be_leaf_iv_meet(auto a, auto b) {
  if (al_eq(a, al_sym("bot")) || al_eq(b, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b)),
      xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)),
      xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)),
      xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)),
      al_or(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); })
    );
  }
}

/// Containment `a subset-of b` (every concretization of a is one of b).
[[nodiscard]] AlVal xa_be_leaf_iv_leq(auto a, auto b) {
  if (al_eq(a, al_sym("bot"))) {
    return true;
  } else if (al_eq(b, al_sym("bot"))) {
    return nullptr;
  } else {
    return al_and(
      (xa_be_leaf_iv_lo(a) >= xa_be_leaf_iv_lo(b)),
      [&]() -> AlVal {
        return al_and(
          (xa_be_leaf_iv_hi(a) <= xa_be_leaf_iv_hi(b)),
          [&]() -> AlVal {
            return al_and(
              (xa_be_leaf_iv_ulo(a) >= xa_be_leaf_iv_ulo(b)),
              [&]() -> AlVal {
                return al_and(
                  (xa_be_leaf_iv_uhi(a) <= xa_be_leaf_iv_uhi(b)),
                  [&]() -> AlVal {
                    return al_or((!al_truthy(xa_be_leaf_iv_z(b))), [&]() -> AlVal { return xa_be_leaf_iv_z(a); });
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

/// Exact equality of two AVs.
[[nodiscard]] AlVal xa_be_leaf_iv_eqv(auto a, auto b) {
  return al_and(xa_be_leaf_iv_leq(a, b), [&]() -> AlVal { return xa_be_leaf_iv_leq(b, a); });
}

/// Raw `i64` immediate k normalized to its 64-bit machine word FIRST (Sol R4-1): `u = k mod 2^64`,
/// `s = u - 2^64` if `u >= 2^63`; returns `(s . u)`.
[[nodiscard]] AlVal xa_be_leaf_iv_word(auto k) {
  const auto u = al_mod(k, xa_be_leaf_iv_p64());
  return al_cons(al_if((u >= xa_be_leaf_iv_p63()), [&]() { return (u - xa_be_leaf_iv_p64()); }, [&]() { return u; }), u);
}

/// The singleton AV of raw immediate k: `S = [s, s]`, `U = [u, u]`, `Z = ((u & 7) == 0)`.
[[nodiscard]] AlVal xa_be_leaf_iv_const(auto k) {
  const auto w = xa_be_leaf_iv_word(k);
  return std::vector<AlVal>{
    al_head(w),
    al_head(w),
    al_tail(w),
    al_tail(w),
    (al_mod(al_tail(w), int64_t{8}) == int64_t{0}),
  };
}

/// Signed 61-bit fixnum range check of a raw `h.const` integer (NO wrapping: an out-of-range n is a BigInt).
[[nodiscard]] AlVal xa_be_leaf_iv_fix_p(auto n) {
  return (al_is_int(n) &&
    (n >= int64_t{-1152921504606846976LL}) &&
    (n <= int64_t{1152921504606846975LL}));
}

/// Representation-tag seed of a packed parameter word (Section 3.3 Seeds), or nil for a tag with no word seed.
[[nodiscard]] AlVal xa_be_leaf_iv_seed(auto tag) {
  if (al_equal(tag, "tagged-56-ptr")) {
    return xa_be_leaf_iv_norm(
      int64_t{0},
      (xa_be_leaf_iv_pow2(int64_t{59}) - int64_t{8}),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else if (al_equal(tag, "tagged-61-signed")) {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_smin(),
      (xa_be_leaf_iv_p63() - int64_t{8}),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else if (al_equal(tag, "tagged-60-unsigned")) {
    return xa_be_leaf_iv_norm(
      int64_t{0},
      (xa_be_leaf_iv_p63() - int64_t{8}),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else if (al_equal(tag, "raw-i32")) {
    return xa_be_leaf_iv_norm(
      (int64_t{0} - xa_be_leaf_iv_pow2(int64_t{34})),
      (xa_be_leaf_iv_pow2(int64_t{34}) - int64_t{8}),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else if (al_equal(tag, "raw-u32")) {
    return xa_be_leaf_iv_norm(
      int64_t{0},
      (xa_be_leaf_iv_pow2(int64_t{35}) - int64_t{8}),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else if (al_equal(tag, "raw-u64-mod")) {
    return xa_be_leaf_iv_top();
  } else if (al_equal(tag, "raw-bool")) {
    return xa_be_leaf_iv_norm(int64_t{0}, int64_t{1}, int64_t{0}, int64_t{1}, nullptr);
  } else {
    return nullptr;
  }
}

/// Normalized immediate shift count `u` when operand o is `(imm-i k)` with `0 <= u <= 63`, else nil (Sol R3-1).
[[nodiscard]] AlVal xa_be_leaf_iv_shcnt(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    const auto u = al_tail(xa_be_leaf_iv_word(al_nth(int64_t{1}, o)));
    if (u <= int64_t{63}) {
      return u;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Normalized `(s . u)` word of operand o when it is an `(imm-i k)` immediate, else nil.
[[nodiscard]] AlVal xa_be_leaf_iv_immw(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return xa_be_leaf_iv_word(al_nth(int64_t{1}, o));
  } else {
    return nullptr;
  }
}

/// Bit width of a raw integer AIR type string (b1 counts as 1), or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_width(auto ty) {
  if (al_equal(ty, "i8")) {
    return int64_t{8};
  } else if (al_equal(ty, "i16")) {
    return int64_t{16};
  } else if (al_equal(ty, "i32")) {
    return int64_t{32};
  } else if (al_equal(ty, "i64")) {
    return int64_t{64};
  } else if (al_equal(ty, "b1")) {
    return int64_t{1};
  } else {
    return nullptr;
  }
}

/// `l.add` / `l.sub` exact S and U views with Z when both operands have Z.
[[nodiscard]] AlVal xa_be_leaf_iv_addsub(auto sub_p, auto a, auto b) {
  const auto lo = al_if(al_truthy(sub_p), [&]() { return (xa_be_leaf_iv_lo(a) - xa_be_leaf_iv_hi(b)); }, [&]() { return (xa_be_leaf_iv_lo(a) + xa_be_leaf_iv_lo(b)); });
  const auto hi = al_if(al_truthy(sub_p), [&]() { return (xa_be_leaf_iv_hi(a) - xa_be_leaf_iv_lo(b)); }, [&]() { return (xa_be_leaf_iv_hi(a) + xa_be_leaf_iv_hi(b)); });
  const auto z = al_and(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); });
  const auto sv = xa_be_leaf_iv_sv(true, lo, hi, z);
  if (al_truthy(sub_p)) {
    return xa_be_leaf_iv_su(
      sv,
      (xa_be_leaf_iv_ulo(a) >= xa_be_leaf_iv_uhi(b)),
      (xa_be_leaf_iv_ulo(a) - xa_be_leaf_iv_uhi(b)),
      (xa_be_leaf_iv_uhi(a) - xa_be_leaf_iv_ulo(b)),
      z
    );
  } else {
    return xa_be_leaf_iv_su(
      sv,
      true,
      (xa_be_leaf_iv_ulo(a) + xa_be_leaf_iv_ulo(b)),
      (xa_be_leaf_iv_uhi(a) + xa_be_leaf_iv_uhi(b)),
      z
    );
  }
}

/// Singleton normalized `(s . u)` word of AV v when either view is a singleton, else nil.
[[nodiscard]] AlVal xa_be_leaf_iv_singw(auto v) {
  if (al_is_null(v)) {
    return nullptr;
  } else if (xa_be_leaf_iv_lo(v) == xa_be_leaf_iv_hi(v)) {
    return xa_be_leaf_iv_word(xa_be_leaf_iv_lo(v));
  } else if (xa_be_leaf_iv_ulo(v) == xa_be_leaf_iv_uhi(v)) {
    return xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(v));
  } else {
    return nullptr;
  }
}

/// `l.mul` (d): constant/singleton factor (either operand order) or general 4-corner exact interval multiply; Z when either.
[[nodiscard]] AlVal xa_be_leaf_iv_mul(auto a, auto b, auto oa, auto ob) {
  const auto wb = [&]() -> AlVal {
    const auto iw = xa_be_leaf_iv_immw(ob);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xa_be_leaf_iv_singw(b);
    }
  }();
  const auto wa = [&]() -> AlVal {
    const auto iw = xa_be_leaf_iv_immw(oa);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xa_be_leaf_iv_singw(a);
    }
  }();
  const auto x = al_if(al_is_null(wb), [&]() { return b; }, [&]() { return a; });
  const auto w = al_if(al_is_null(wb), [&]() { return wa; }, [&]() { return wb; });
  const auto z = al_or(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); });
  if (al_is_null(w)) {
    const auto la = xa_be_leaf_iv_lo(a);
    const auto ha = xa_be_leaf_iv_hi(a);
    const auto lb = xa_be_leaf_iv_lo(b);
    const auto hb = xa_be_leaf_iv_hi(b);
    const auto p1 = (la * lb);
    const auto p2 = (la * hb);
    const auto p3 = (ha * lb);
    const auto p4 = (ha * hb);
    const auto sv = xa_be_leaf_iv_sv(
      true,
      xa_be_leaf_iv_min(xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_min(p3, p4)),
      xa_be_leaf_iv_max(xa_be_leaf_iv_max(p1, p2), xa_be_leaf_iv_max(p3, p4)),
      z
    );
    return xa_be_leaf_iv_su(
      sv,
      true,
      (xa_be_leaf_iv_ulo(a) * xa_be_leaf_iv_ulo(b)),
      (xa_be_leaf_iv_uhi(a) * xa_be_leaf_iv_uhi(b)),
      z
    );
  } else {
    const auto c = al_head(w);
    const auto p1 = (xa_be_leaf_iv_lo(x) * c);
    const auto p2 = (xa_be_leaf_iv_hi(x) * c);
    const auto sv = xa_be_leaf_iv_sv(true, xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_max(p1, p2), z);
    return xa_be_leaf_iv_su(
      sv,
      (c >= int64_t{0}),
      (xa_be_leaf_iv_ulo(x) * c),
      (xa_be_leaf_iv_uhi(x) * c),
      z
    );
  }
}

/// `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0.
/// Exact 64-bit unsigned bitwise AND of non-negative integers `u1`, `u2` (Stage-0 BigInt-safe, zero 61-bit fixnum truncation).
[[nodiscard]] AlVal xa_be_leaf_iv_uand(auto u1, auto u2) {
  return xa_be_leaf_iv_uand_acc(u1, u2, int64_t{1}, int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_iv_uand_acc(auto u1, auto u2, auto bit, auto acc) {
  if ((u1 == int64_t{0}) || (u2 == int64_t{0})) {
    return acc;
  } else {
    return xa_be_leaf_iv_uand_acc(
      al_div(u1, int64_t{2}),
      al_div(u2, int64_t{2}),
      (bit * int64_t{2}),
      al_if(((al_mod(u1, int64_t{2}) == int64_t{1}) && (al_mod(u2, int64_t{2}) == int64_t{1})), [&]() { return (acc + bit); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_and(auto a, auto b, auto oa, auto ob) {
  const auto wb = [&]() -> AlVal {
    const auto iw = xa_be_leaf_iv_immw(ob);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xa_be_leaf_iv_singw(b);
    }
  }();
  const auto wa = [&]() -> AlVal {
    const auto iw = xa_be_leaf_iv_immw(oa);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xa_be_leaf_iv_singw(a);
    }
  }();
  const auto x = al_if(al_is_null(wb), [&]() { return b; }, [&]() { return a; });
  const auto w = al_if(al_is_null(wb), [&]() { return wa; }, [&]() { return wb; });
  if (al_truthy(wa) && al_truthy(wb)) {
    return xa_be_leaf_iv_const(al_head(xa_be_leaf_iv_word(xa_be_leaf_iv_uand(al_tail(wa), al_tail(wb)))));
  } else if (al_is_null(w)) {
    const auto z = al_or(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); });
    const auto nn = ((xa_be_leaf_iv_lo(a) >= int64_t{0}) && (xa_be_leaf_iv_lo(b) >= int64_t{0}));
    const auto sv = xa_be_leaf_iv_sv(
      nn,
      int64_t{0},
      xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)),
      z
    );
    return xa_be_leaf_iv_su(
      sv,
      true,
      int64_t{0},
      xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)),
      z
    );
  } else {
    const auto ms = al_head(w);
    const auto mu = al_tail(w);
    const auto z = al_or(xa_be_leaf_iv_z(x), [&]() -> AlVal { return (al_mod(mu, int64_t{8}) == int64_t{0}); });
    if (al_truthy(xa_be_leaf_iv_z(x)) && (ms >= int64_t{0}) && (ms <= int64_t{7})) {
      return xa_be_leaf_iv_const(int64_t{0});
    } else {
      return xa_be_leaf_iv_su(
        xa_be_leaf_iv_sv(
          (ms >= int64_t{0}),
          int64_t{0},
          al_if((xa_be_leaf_iv_lo(x) >= int64_t{0}), [&]() { return xa_be_leaf_iv_min(xa_be_leaf_iv_hi(x), ms); }, [&]() { return ms; }),
          z
        ),
        true,
        int64_t{0},
        xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(x), mu),
        z
      );
    }
  }
}

/// `l.or` / `l.xor` of non-negative signed intervals; `l.or` also has an unsigned rule. Z when both.
[[nodiscard]] AlVal xa_be_leaf_iv_orxor(auto xor_p, auto a, auto b) {
  const auto z = al_and(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); });
  const auto nn = ((xa_be_leaf_iv_lo(a) >= int64_t{0}) && (xa_be_leaf_iv_lo(b) >= int64_t{0}));
  const auto sv = [&]() -> AlVal {
    if (al_truthy(nn)) {
      return xa_be_leaf_iv_sv(
        true,
        al_if(al_truthy(xor_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b)); }),
        xa_be_leaf_iv_bcm(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)),
        z
      );
    } else {
      return xa_be_leaf_iv_sv(nullptr, int64_t{0}, int64_t{0}, z);
    }
  }();
  return xa_be_leaf_iv_su(
    sv,
    (!al_truthy(xor_p)),
    xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)),
    xa_be_leaf_iv_bcm(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)),
    z
  );
}

/// `l.shl` / `l.shr` / `l.sar` by a normalized immediate count `0 <= k <= 63` or a variable count whose proven unsigned
/// interval lies inside `[0, 63]` (no mod-64 wrap); any out-of-range immediate count is top with NO Z (Sol R3-1).
[[nodiscard]] AlVal xa_be_leaf_iv_shift(auto op, auto a, auto ob) {
  return xa_be_leaf_iv_shift2(op, a, nullptr, ob);
}

[[nodiscard]] AlVal xa_be_leaf_iv_shift2(auto op, auto a, auto b, auto ob) {
  const auto imm_p = (al_is_pair(ob) && al_eq(al_head(ob), al_sym("imm-i")));
  const auto k = al_if(al_truthy(imm_p), [&]() { return xa_be_leaf_iv_shcnt(ob); }, [&]() { return nullptr; });
  const auto var_ok = ((!al_truthy(imm_p)) &&
    al_is_pair(ob) &&
    al_eq(al_head(ob), al_sym("var")) &&
    (!al_is_null(b)) &&
    (xa_be_leaf_iv_uhi(b) <= int64_t{63}));
  if (!al_is_null(k)) {
    return xa_be_leaf_iv_shift_rng(op, a, k, k);
  } else if (al_truthy(var_ok)) {
    return xa_be_leaf_iv_shift_rng(op, a, xa_be_leaf_iv_ulo(b), xa_be_leaf_iv_uhi(b));
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(ob) &&
    al_eq(al_head(ob), al_sym("var")) &&
    al_truthy(xa_be_leaf_iv_z(a))) {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_smin(),
      xa_be_leaf_iv_smax(),
      int64_t{0},
      xa_be_leaf_iv_umax(),
      true
    );
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// Exact `l.shl` / `l.shr` / `l.sar` over proven shift-count range `0 <= klo <= khi <= 63`.
[[nodiscard]] AlVal xa_be_leaf_iv_shift_rng(auto op, auto a, auto klo, auto khi) {
  const auto plo = xa_be_leaf_iv_pow2(klo);
  const auto phi = xa_be_leaf_iv_pow2(khi);
  if (al_equal(op, "l.shl")) {
    const auto z = al_or((klo >= int64_t{3}), [&]() -> AlVal { return xa_be_leaf_iv_z(a); });
    const auto alo = xa_be_leaf_iv_lo(a);
    const auto ahi = xa_be_leaf_iv_hi(a);
    const auto slo = al_if((alo >= int64_t{0}), [&]() { return (alo * plo); }, [&]() { return (alo * phi); });
    const auto shi = al_if((ahi <= int64_t{0}), [&]() { return (ahi * plo); }, [&]() { return (ahi * phi); });
    return xa_be_leaf_iv_su(
      xa_be_leaf_iv_sv(true, slo, shi, z),
      true,
      (xa_be_leaf_iv_ulo(a) * plo),
      (xa_be_leaf_iv_uhi(a) * phi),
      z
    );
  } else if (al_equal(op, "l.shr")) {
    return xa_be_leaf_iv_su(
      xa_be_leaf_iv_sv(
        (xa_be_leaf_iv_lo(a) >= int64_t{0}),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), phi),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), plo),
        nullptr
      ),
      true,
      xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(a), phi),
      xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(a), plo),
      nullptr
    );
  } else {
    return xa_be_leaf_iv_sv(
      true,
      xa_be_leaf_iv_min(
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), plo),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), phi)
      ),
      xa_be_leaf_iv_max(
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), plo),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), phi)
      ),
      nullptr
    );
  }
}

/// Exact unbounded range of an overflow-checked op (c): `(lo . hi)`.
[[nodiscard]] AlVal xa_be_leaf_iv_ovf_range(auto op, auto a, auto b) {
  if (al_equal(op, "l.add.ovf")) {
    return al_cons((xa_be_leaf_iv_lo(a) + xa_be_leaf_iv_lo(b)), (xa_be_leaf_iv_hi(a) + xa_be_leaf_iv_hi(b)));
  } else if (al_equal(op, "l.sub.ovf")) {
    return al_cons((xa_be_leaf_iv_lo(a) - xa_be_leaf_iv_hi(b)), (xa_be_leaf_iv_hi(a) - xa_be_leaf_iv_lo(b)));
  } else {
    const auto p1 = (xa_be_leaf_iv_lo(a) * xa_be_leaf_iv_lo(b));
    const auto p2 = (xa_be_leaf_iv_lo(a) * xa_be_leaf_iv_hi(b));
    const auto p3 = (xa_be_leaf_iv_hi(a) * xa_be_leaf_iv_lo(b));
    const auto p4 = (xa_be_leaf_iv_hi(a) * xa_be_leaf_iv_hi(b));
    return al_cons(xa_be_leaf_iv_min(xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_min(p3, p4)), xa_be_leaf_iv_max(xa_be_leaf_iv_max(p1, p2), xa_be_leaf_iv_max(p3, p4)));
  }
}

/// True when the exact overflow-op range lies inside the signed word, so its flag is the constant false.
[[nodiscard]] AlVal xa_be_leaf_iv_ovf_fits_p(auto op, auto a, auto b) {
  const auto r = xa_be_leaf_iv_ovf_range(op, a, b);
  return ((al_head(r) >= xa_be_leaf_iv_smin()) && (al_tail(r) <= xa_be_leaf_iv_smax()));
}

/// Result `r` of an overflow-checked op: the exact range when it fits, else top_s; Z per (e).
[[nodiscard]] AlVal xa_be_leaf_iv_ovf_val(auto op, auto a, auto b) {
  const auto r = xa_be_leaf_iv_ovf_range(op, a, b);
  const auto z = al_if(al_equal(op, "l.mul.ovf"), [&]() { return al_or(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); }); }, [&]() { return al_and(xa_be_leaf_iv_z(a), [&]() -> AlVal { return xa_be_leaf_iv_z(b); }); });
  return xa_be_leaf_iv_sv(xa_be_leaf_iv_ovf_fits_p(op, a, b), al_head(r), al_tail(r), z);
}

/// Transfer of one `i64`-destination ALU op over operand AVs `a`, `b` (operands `oa`, `ob`, source type `sty` of the
/// first operand for `l.zext`/`l.sext`). Every op without an exact rule is top (Z false).
[[nodiscard]] AlVal xa_be_leaf_iv_xfer(auto op, auto a, auto b, auto oa, auto ob, auto sty) {
  if (al_equal(op, "l.add")) {
    return xa_be_leaf_iv_addsub(nullptr, a, b);
  } else if (al_equal(op, "l.sub")) {
    return xa_be_leaf_iv_addsub(true, a, b);
  } else if (al_equal(op, "l.mul")) {
    return xa_be_leaf_iv_mul(a, b, oa, ob);
  } else if (al_equal(op, "l.neg")) {
    return xa_be_leaf_iv_sv(
      (xa_be_leaf_iv_lo(a) > xa_be_leaf_iv_smin()),
      (int64_t{0} - xa_be_leaf_iv_hi(a)),
      (int64_t{0} - xa_be_leaf_iv_lo(a)),
      xa_be_leaf_iv_z(a)
    );
  } else if (al_equal(op, "l.not")) {
    return xa_be_leaf_iv_norm(
      (int64_t{-1} - xa_be_leaf_iv_hi(a)),
      (int64_t{-1} - xa_be_leaf_iv_lo(a)),
      (xa_be_leaf_iv_umax() - xa_be_leaf_iv_uhi(a)),
      (xa_be_leaf_iv_umax() - xa_be_leaf_iv_ulo(a)),
      nullptr
    );
  } else if (al_equal(op, "l.and")) {
    return xa_be_leaf_iv_and(a, b, oa, ob);
  } else if (al_equal(op, "l.or")) {
    return xa_be_leaf_iv_orxor(nullptr, a, b);
  } else if (al_equal(op, "l.xor")) {
    return xa_be_leaf_iv_orxor(true, a, b);
  } else if (al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar")) {
    return xa_be_leaf_iv_shift2(op, a, b, ob);
  } else if (al_equal(op, "l.urem")) {
    if (al_truthy(b) && (xa_be_leaf_iv_ulo(b) >= int64_t{1})) {
      return xa_be_leaf_iv_norm(
        xa_be_leaf_iv_smin(),
        xa_be_leaf_iv_smax(),
        int64_t{0},
        xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), (xa_be_leaf_iv_uhi(b) - int64_t{1})),
        nullptr
      );
    } else {
      return xa_be_leaf_iv_top();
    }
  } else if (al_equal(op, "l.udiv")) {
    if (al_truthy(b) && (xa_be_leaf_iv_ulo(b) >= int64_t{1})) {
      return xa_be_leaf_iv_norm(
        xa_be_leaf_iv_smin(),
        xa_be_leaf_iv_smax(),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_uhi(b)),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_ulo(b)),
        nullptr
      );
    } else {
      return xa_be_leaf_iv_top();
    }
  } else if (al_equal(op, "l.srem")) {
    if (al_truthy(b) && (xa_be_leaf_iv_lo(b) >= int64_t{1})) {
      return xa_be_leaf_iv_sv(
        true,
        al_if((xa_be_leaf_iv_lo(a) >= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), (int64_t{1} - xa_be_leaf_iv_hi(b))); }),
        al_if((xa_be_leaf_iv_hi(a) <= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), (xa_be_leaf_iv_hi(b) - int64_t{1})); }),
        nullptr
      );
    } else {
      return xa_be_leaf_iv_top();
    }
  } else if (al_equal(op, "l.sdiv")) {
    if (al_truthy(b) && (xa_be_leaf_iv_lo(a) >= int64_t{0}) && (xa_be_leaf_iv_lo(b) >= int64_t{1})) {
      return xa_be_leaf_iv_sv(
        true,
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_hi(b)),
        xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_lo(b)),
        nullptr
      );
    } else {
      return xa_be_leaf_iv_top();
    }
  } else if (al_equal(op, "l.umulh")) {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_smin(),
      xa_be_leaf_iv_smax(),
      int64_t{0},
      xa_be_leaf_iv_fdiv((xa_be_leaf_iv_uhi(a) * xa_be_leaf_iv_uhi(b)), xa_be_leaf_iv_p64()),
      nullptr
    );
  } else if (al_equal(op, "l.ctz") || al_equal(op, "l.clz")) {
    if (!(al_equal(sty, "i64") && al_is_vec(a))) {
      return xa_be_leaf_iv_top();
    } else {
      if ((xa_be_leaf_iv_ulo(a) == int64_t{0}) && (xa_be_leaf_iv_uhi(a) == int64_t{0})) {
        return xa_be_leaf_iv_const(int64_t{64});
      } else if ((xa_be_leaf_iv_ulo(a) >= int64_t{1}) || (xa_be_leaf_iv_hi(a) < int64_t{0})) {
        return xa_be_leaf_iv_norm(int64_t{0}, int64_t{63}, int64_t{0}, int64_t{63}, nullptr);
      } else {
        return xa_be_leaf_iv_norm(int64_t{0}, int64_t{64}, int64_t{0}, int64_t{64}, nullptr);
      }
    }
  } else if (al_equal(op, "l.popcnt")) {
    if (!(al_equal(sty, "i64") && al_is_vec(a))) {
      return xa_be_leaf_iv_top();
    } else {
      if ((xa_be_leaf_iv_ulo(a) == int64_t{0}) && (xa_be_leaf_iv_uhi(a) == int64_t{0})) {
        return xa_be_leaf_iv_const(int64_t{0});
      } else if ((xa_be_leaf_iv_ulo(a) >= int64_t{1}) || (xa_be_leaf_iv_hi(a) < int64_t{0})) {
        return xa_be_leaf_iv_norm(int64_t{1}, int64_t{64}, int64_t{1}, int64_t{64}, nullptr);
      } else {
        return xa_be_leaf_iv_norm(int64_t{0}, int64_t{64}, int64_t{0}, int64_t{64}, nullptr);
      }
    }
  } else if (al_equal(op, "l.zext")) {
    const auto w = xa_be_leaf_iv_width(sty);
    if (al_is_null(w)) {
      return xa_be_leaf_iv_top();
    } else if (w == int64_t{64}) {
      return a;
    } else {
      return xa_be_leaf_iv_norm(
        int64_t{0},
        (xa_be_leaf_iv_pow2(w) - int64_t{1}),
        int64_t{0},
        (xa_be_leaf_iv_pow2(w) - int64_t{1}),
        nullptr
      );
    }
  } else if (al_equal(op, "l.sext")) {
    const auto w = xa_be_leaf_iv_width(sty);
    if (al_is_null(w) || (w == int64_t{1})) {
      return xa_be_leaf_iv_top();
    } else if (w == int64_t{64}) {
      return a;
    } else {
      return xa_be_leaf_iv_sv(
        true,
        (int64_t{0} - xa_be_leaf_iv_pow2(al_fx_sub(w, int64_t{1}))),
        (xa_be_leaf_iv_pow2(al_fx_sub(w, int64_t{1})) - int64_t{1}),
        nullptr
      );
    }
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// Constrain the S (or U when `u-p`) view of v to [lo, hi].
[[nodiscard]] AlVal xa_be_leaf_iv_cs(auto v, auto u_p, auto lo, auto hi) {
  if (al_truthy(u_p)) {
    return xa_be_leaf_iv_meet(
      v,
      xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), lo, hi, nullptr)
    );
  } else {
    return xa_be_leaf_iv_meet(
      v,
      xa_be_leaf_iv_norm(lo, hi, int64_t{0}, xa_be_leaf_iv_umax(), nullptr)
    );
  }
}

/// Refine `x < y` (strict) or `x <= y` on the S or U view: `(x' . y')`, or 'bot when infeasible.
[[nodiscard]] AlVal xa_be_leaf_iv_rf_lt(auto x, auto y, auto strict, auto u_p) {
  const auto d = (al_truthy(strict) ? int64_t{1} : int64_t{0});
  const auto xhi = al_if(al_truthy(u_p), [&]() { return xa_be_leaf_iv_uhi(y); }, [&]() { return xa_be_leaf_iv_hi(y); });
  const auto ylo = al_if(al_truthy(u_p), [&]() { return xa_be_leaf_iv_ulo(x); }, [&]() { return xa_be_leaf_iv_lo(x); });
  const auto x1 = xa_be_leaf_iv_cs(
    x,
    u_p,
    al_if(al_truthy(u_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_leaf_iv_smin(); }),
    (xhi - d)
  );
  const auto y1 = xa_be_leaf_iv_cs(
    y,
    u_p,
    (ylo + d),
    al_if(al_truthy(u_p), [&]() { return xa_be_leaf_iv_umax(); }, [&]() { return xa_be_leaf_iv_smax(); })
  );
  if (al_eq(x1, al_sym("bot")) || al_eq(y1, al_sym("bot"))) {
    return al_sym("bot");
  } else {
    return al_cons(x1, y1);
  }
}

/// Remove the single word of y from x on both views when y is a singleton in either view and the point sits on a bound
/// (x != y). Both views name the SAME word, so a signed singleton c is the unsigned word `c mod 2^64` and an unsigned
/// singleton u is the signed word `u - 2^64` when `u >= 2^63`: the unsigned point is never read from a U view that a
/// transfer left at top_u (a computed negative singleton such as `(l.sub 0 8)` keeps `U = top_u`).
[[nodiscard]] AlVal xa_be_leaf_iv_rf_ne1(auto x, auto y) {
  if ((xa_be_leaf_iv_lo(y) == xa_be_leaf_iv_hi(y)) ||
    (xa_be_leaf_iv_ulo(y) == xa_be_leaf_iv_uhi(y))) {
    const auto s1 = (xa_be_leaf_iv_lo(y) == xa_be_leaf_iv_hi(y));
    const auto u1 = (xa_be_leaf_iv_ulo(y) == xa_be_leaf_iv_uhi(y));
    const auto c = al_if(al_truthy(s1), [&]() { return xa_be_leaf_iv_lo(y); }, [&]() { return al_head(xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(y))); });
    const auto cu = al_if(al_truthy(u1), [&]() { return xa_be_leaf_iv_ulo(y); }, [&]() { return al_tail(xa_be_leaf_iv_word(xa_be_leaf_iv_lo(y))); });
    const auto lo = al_if((xa_be_leaf_iv_lo(x) == c), [&]() { return (c + int64_t{1}); }, [&]() { return xa_be_leaf_iv_lo(x); });
    const auto hi = al_if((xa_be_leaf_iv_hi(x) == c), [&]() { return (c - int64_t{1}); }, [&]() { return xa_be_leaf_iv_hi(x); });
    const auto ulo = al_if((xa_be_leaf_iv_ulo(x) == cu), [&]() { return (cu + int64_t{1}); }, [&]() { return xa_be_leaf_iv_ulo(x); });
    const auto uhi = al_if((xa_be_leaf_iv_uhi(x) == cu), [&]() { return (cu - int64_t{1}); }, [&]() { return xa_be_leaf_iv_uhi(x); });
    return xa_be_leaf_iv_norm(lo, hi, ulo, uhi, xa_be_leaf_iv_z(x));
  } else {
    return x;
  }
}

/// Refine operand AVs `(x . y)` of compare op on edge truth `tv`: `(x' . y')`, 'bot when that edge is infeasible,
/// or nil when op is not a refinable compare.
[[nodiscard]] AlVal xa_be_leaf_iv_refine(auto op, auto x, auto y, auto tv) {
  const auto u_p = (al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
  if (al_equal(op, "l.lt") || al_equal(op, "l.ult")) {
    if (al_truthy(tv)) {
      return xa_be_leaf_iv_rf_lt(x, y, true, u_p);
    } else {
      return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, nullptr, u_p));
    }
  } else if (al_equal(op, "l.le") || al_equal(op, "l.ule")) {
    if (al_truthy(tv)) {
      return xa_be_leaf_iv_rf_lt(x, y, nullptr, u_p);
    } else {
      return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, true, u_p));
    }
  } else if (al_equal(op, "l.gt") || al_equal(op, "l.ugt")) {
    if (al_truthy(tv)) {
      return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, true, u_p));
    } else {
      return xa_be_leaf_iv_rf_lt(x, y, nullptr, u_p);
    }
  } else if (al_equal(op, "l.ge") || al_equal(op, "l.uge")) {
    if (al_truthy(tv)) {
      return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, nullptr, u_p));
    } else {
      return xa_be_leaf_iv_rf_lt(x, y, true, u_p);
    }
  } else if ((al_equal(op, "l.eq") && al_truthy(tv)) || (al_equal(op, "l.ne") && (!al_truthy(tv)))) {
    const auto m = xa_be_leaf_iv_meet(x, y);
    if (al_eq(m, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      return al_cons(m, m);
    }
  } else if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
    const auto x1 = xa_be_leaf_iv_rf_ne1(x, y);
    const auto y1 = xa_be_leaf_iv_rf_ne1(y, x);
    if (al_eq(x1, al_sym("bot")) || al_eq(y1, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      return al_cons(x1, y1);
    }
  } else {
    return nullptr;
  }
}

/// Swap a refinement pair (or pass 'bot through).
[[nodiscard]] AlVal xa_be_leaf_iv_rf_swap(auto p) {
  if (al_eq(p, al_sym("bot"))) {
    return al_sym("bot");
  } else {
    return al_cons(al_tail(p), al_head(p));
  }
}

/// Evaluate a compare to 'true / 'false / nil: an infeasible true edge proves false, an infeasible false edge true.
[[nodiscard]] AlVal xa_be_leaf_iv_cmp_eval(auto op, auto x, auto y) {
  const auto rt = xa_be_leaf_iv_refine(op, x, y, true);
  const auto rf = xa_be_leaf_iv_refine(op, x, y, nullptr);
  if (al_is_null(rt) || al_is_null(rf)) {
    return nullptr;
  } else if (al_eq(rt, al_sym("bot")) && al_eq(rf, al_sym("bot"))) {
    return nullptr;
  } else if (al_eq(rt, al_sym("bot"))) {
    return al_sym("false");
  } else if (al_eq(rf, al_sym("bot"))) {
    return al_sym("true");
  } else {
    return nullptr;
  }
}

/// True when op is an integer compare the domain refines.
[[nodiscard]] AlVal xa_be_leaf_iv_cmp_op_p(auto op) {
  return xa_be_x64_leaf_in_p(
    op,
    sexp("l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge")
  );
}

/// Collect `(slot name args)` for every block reference of terminator `tm` (slot 0 jump, 1/2 br true/false, 3.. switch).
[[nodiscard]] AlVal xa_be_leaf_iv_term_refs(auto tm) {
  const auto op = al_str(xa_air_term_op(tm));
  const auto ta = xa_air_term_args(tm);
  if (al_equal(op, "jump")) {
    return xa_be_leaf_iv_brefs(ta, int64_t{0}, nullptr);
  } else if (al_equal(op, "br")) {
    return xa_be_leaf_iv_brefs(al_tail(ta), int64_t{1}, nullptr);
  } else if (al_equal(op, "switch")) {
    return xa_be_leaf_iv_brefs(al_tail(ta), int64_t{3}, nullptr);
  } else {
    return nullptr;
  }
}

/// Walk operands `os` from slot `k`, collecting blk-refs directly or one level inside a switch arm.
[[nodiscard]] AlVal xa_be_leaf_iv_brefs(auto os, auto k, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_iv_brefs(
      al_tail(os),
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(k, al_nth(int64_t{1}, al_head(os)), al_nth(int64_t{2}, al_head(os))), acc)
    );
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("sw-arm")) &&
    al_is_pair(al_tail(al_tail(al_head(os)))) &&
    al_is_pair(al_nth(int64_t{2}, al_head(os))) &&
    al_eq(al_head(al_nth(int64_t{2}, al_head(os))), al_sym("blk-ref"))) {
    const auto r = al_nth(int64_t{2}, al_head(os));
    return xa_be_leaf_iv_brefs(
      al_tail(os),
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(k, al_nth(int64_t{1}, r), al_nth(int64_t{2}, r)), acc)
    );
  } else {
    return xa_be_leaf_iv_brefs(al_tail(os), k, acc);
  }
}

/// Index block names, instruction definitions, SSA types and use sites into a CFG map, or 'fail on an unknown target
/// or a duplicate block/SSA name.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto bi = xa_be_leaf_iv_cfg_names(blks, int64_t{0}, nb, AlMap{});
  if (al_eq(bi, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto c = xa_be_leaf_iv_cfg_blks(
      blks,
      int64_t{0},
      nb,
      bi,
      xa_be_leaf_iv_puts(
        AlMap{},
        al_list(
          "nb",
          nb,
          "bidx",
          bi,
          "succ",
          AlMap{},
          "pred",
          AlMap{},
          "ins",
          AlMap{},
          "pblk",
          AlMap{},
          "ty",
          xa_be_leaf_iv_cfg_ptys(xa_air_fn_params(fn), AlMap{})
        )
      )
    );
    if (al_eq(c, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto c1 = al_put(al_put(c, "blks", blks), "uses", xa_be_leaf_iv_cfg_uses(blks, int64_t{0}, nb, AlMap{}));
      const auto xu = xa_be_leaf_iv_cfg_xuses(c1, int64_t{0}, nb, al_get(c1, "uses"));
      return al_put(c1, "uses", xu);
    }
  }
}

/// Map block names to indices, rejecting duplicates.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_names(auto blks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto nm = xa_air_blk_name(xa_air_v_blk_at(blks, b));
    if (al_has(m, nm)) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_iv_cfg_names(blks, al_fx_add(b, int64_t{1}), nb, al_put(m, nm, b));
    }
  }
}

/// Record function parameter types.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_ptys(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_iv_cfg_ptys(
      al_tail(ps),
      al_put(m, xa_air_v_param_name(al_head(ps)), al_str(xa_air_v_param_type(al_head(ps))))
    );
  }
}

/// Add one block's parameters, instructions and terminator edges to CFG map c.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_blks(auto blks, auto b, auto nb, auto bi, auto c) {
  if (b >= nb) {
    return c;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto bps = xa_air_blk_params(blk);
    const auto ty1 = xa_be_leaf_iv_cfg_bp_tys(bps, al_get(c, "ty"), AlMap{}, (b == int64_t{0}));
    const auto pb1 = xa_be_leaf_iv_cfg_pblks(bps, b, al_get(c, "pblk"));
    const auto ii = [&]() -> AlVal {
      if (al_eq(ty1, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_iv_cfg_insts(
          xa_air_blk_insts(blk),
          int64_t{0},
          xa_air_v_ninsts(xa_air_blk_insts(blk)),
          b,
          al_get(c, "ins"),
          ty1
        );
      }
    }();
    const auto refs = xa_be_leaf_iv_term_refs(xa_air_blk_term(blk));
    const auto e = al_if(al_eq(ii, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_iv_cfg_edges(refs, b, bi, al_get(c, "succ"), al_get(c, "pred")); });
    if (al_eq(e, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_iv_cfg_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        al_put(al_put(al_put(al_put(al_put(c, "ins", al_head(ii)), "ty", al_tail(ii)), "pblk", pb1), "succ", al_head(e)), "pred", al_tail(e))
      );
    }
  }
}

/// Record `param-name -> defining block index` for every block parameter (including block 0 and spliced headers).
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_pblks(auto ps, auto b, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_iv_cfg_pblks(al_tail(ps), b, al_put(m, xa_air_v_param_name(al_head(ps)), b));
  }
}

/// Record block-parameter types (the entry block's parameters mirror the function parameters).
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_bp_tys(auto ps, auto ty, auto seen, auto entry_p) {
  if (al_is_null(ps)) {
    return ty;
  } else if ((!al_truthy(entry_p)) && al_has(ty, xa_air_v_param_name(al_head(ps)))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_iv_cfg_bp_tys(
      al_tail(ps),
      al_put(ty, xa_air_v_param_name(al_head(ps)), al_str(xa_air_v_param_type(al_head(ps)))),
      seen,
      entry_p
    );
  }
}

/// Record `name -> (block . inst)` and destination types for instructions i..n-1 of block b.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_insts(auto insts, auto i, auto n, auto b, auto im, auto ty) {
  if (i >= n) {
    return al_cons(im, ty);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto r = xa_be_leaf_iv_cfg_dsts(xa_air_inst_dsts(ins), b, ins, im, ty);
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_iv_cfg_insts(insts, al_fx_add(i, int64_t{1}), n, b, al_head(r), al_tail(r));
    }
  }
}

/// Record each destination of one instruction.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_dsts(auto ds, auto b, auto ins, auto im, auto ty) {
  if (al_is_null(ds)) {
    return al_cons(im, ty);
  } else if (al_is_null(xa_air_v_dst_name(al_head(ds))) || al_has(ty, xa_air_v_dst_name(al_head(ds)))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_iv_cfg_dsts(
      al_tail(ds),
      b,
      ins,
      al_put(im, xa_air_v_dst_name(al_head(ds)), al_cons(b, ins)),
      al_put(ty, xa_air_v_dst_name(al_head(ds)), al_str(xa_air_v_dst_type(al_head(ds))))
    );
  }
}

/// Record successor refs `(slot tgt args)` of b and predecessor refs `(b slot args)` of each target.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_edges(auto refs, auto b, auto bi, auto sm, auto pm) {
  if (al_is_null(refs)) {
    return al_cons(al_if(al_has(sm, b), [&]() { return sm; }, [&]() { return al_put(sm, b, nullptr); }), pm);
  } else {
    const auto r = al_head(refs);
    const auto tgt = al_if(al_has(bi, al_nth(int64_t{1}, r)), [&]() { return al_get(bi, al_nth(int64_t{1}, r)); }, [&]() { return nullptr; });
    if (al_is_null(tgt)) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_iv_cfg_edges(
        al_tail(refs),
        b,
        bi,
        al_put(sm, b, xa_append_fast(
          al_if(al_has(sm, b), [&]() { return al_get(sm, b); }, [&]() { return nullptr; }),
          al_list(al_list(al_nth(int64_t{0}, r), tgt, al_nth(int64_t{2}, r)))
        )),
        al_put(pm, tgt, xa_append_fast(
          al_if(al_has(pm, tgt), [&]() { return al_get(pm, tgt); }, [&]() { return nullptr; }),
          al_list(al_list(b, al_nth(int64_t{0}, r), al_nth(int64_t{2}, r)))
        ))
      );
    }
  }
}

/// Map each SSA name to the list of block indices whose instructions or terminator read it.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_uses(auto blks, auto b, auto nb, auto um) {
  if (b >= nb) {
    return um;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto u1 = xa_be_leaf_iv_uses_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      xa_air_v_ninsts(xa_air_blk_insts(blk)),
      b,
      um
    );
    return xa_be_leaf_iv_cfg_uses(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_leaf_iv_uses_ops(xa_air_term_args(xa_air_blk_term(blk)), b, u1)
    );
  }
}

/// Add the reads of instructions i..n-1 of block b.
[[nodiscard]] AlVal xa_be_leaf_iv_uses_insts(auto insts, auto i, auto n, auto b, auto um) {
  if (i >= n) {
    return um;
  } else {
    return xa_be_leaf_iv_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      xa_be_leaf_iv_uses_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), b, um)
    );
  }
}

/// Add every `(var x)` inside operand list os (block-ref arguments included) as a read in block b.
[[nodiscard]] AlVal xa_be_leaf_iv_uses_ops(auto os, auto b, auto um) {
  if (al_is_null(os)) {
    return um;
  } else if (!al_is_pair(al_head(os))) {
    return xa_be_leaf_iv_uses_ops(al_tail(os), b, um);
  } else if (al_eq(al_head(al_head(os)), al_sym("var")) && al_is_str(al_nth(int64_t{1}, al_head(os)))) {
    const auto v = al_nth(int64_t{1}, al_head(os));
    return xa_be_leaf_iv_uses_ops(
      al_tail(os),
      b,
      al_put(um, v, al_cons(b, al_if(al_has(um, v), [&]() { return al_get(um, v); }, [&]() { return nullptr; })))
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_iv_uses_ops(
      xa_append_fast(al_nth(int64_t{2}, al_head(os)), al_tail(os)),
      b,
      um
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_iv_uses_ops(
      xa_append_fast(al_tail(al_tail(al_head(os))), al_tail(os)),
      b,
      um
    );
  } else {
    return xa_be_leaf_iv_uses_ops(al_tail(os), b, um);
  }
}

/// Add indirect SSA reads in block b (compare operands of `br`/`l.select`, 3-hop `select-eval` operands, and `mid`
/// subtraction base) so the worklist always revisits b when an indirect input widens without changing intermediate facts.
[[nodiscard]] AlVal xa_be_leaf_iv_cfg_xuses(auto cfg, auto b, auto nb, auto um) {
  if (b >= nb) {
    return um;
  } else {
    const auto blk = xa_air_v_blk_at(al_get(cfg, "blks"), b);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = xa_air_term_args(tm);
    const auto u1 = al_if((al_equal(al_str(xa_air_term_op(tm)), "br") && al_is_pair(ta)), [&]() { return xa_be_leaf_iv_xuses_cmp(cfg, al_head(ta), b, um); }, [&]() { return um; });
    const auto insts = xa_air_blk_insts(blk);
    return xa_be_leaf_iv_cfg_xuses(
      cfg,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_leaf_iv_xuses_insts(cfg, insts, int64_t{0}, xa_air_v_ninsts(insts), b, u1)
    );
  }
}

/// Record block b as a reader of SSA name v without consecutive duplicates.
[[nodiscard]] AlVal xa_be_leaf_iv_uses_add(auto um, auto v, auto b) {
  const auto cur = al_if(al_has(um, v), [&]() { return al_get(um, v); }, [&]() { return nullptr; });
  if (al_is_pair(cur) && (al_head(cur) == b)) {
    return um;
  } else {
    return al_put(um, v, al_cons(b, cur));
  }
}

/// Add operand o to block b's reader map when o is `(var x)`.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_op(auto o, auto b, auto um) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var")) && al_is_str(al_nth(int64_t{1}, o))) {
    return xa_be_leaf_iv_uses_add(um, al_nth(int64_t{1}, o), b);
  } else {
    return um;
  }
}

/// Unwrap up to `fuel` single-predecessor non-entry block parameters (fuel is charged per parameter followed) to reach
/// `(l.sar|l.shr (var w) (i 3))`: returns `(cons op wop)` or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_sar3_src(auto cfg, auto vn, auto fuel) {
  if (al_is_null(vn)) {
    return nullptr;
  } else {
    const auto ins = xa_be_leaf_iv_def(cfg, vn);
    if (al_truthy(ins)) {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = al_if((al_equal(op, "l.sar") || al_equal(op, "l.shr")), [&]() { return xa_be_leaf_iv_vargs(ins); }, [&]() { return nullptr; });
      if (al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_equal(xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, as)), int64_t{3}) &&
        al_is_pair(al_head(as)) &&
        al_eq(al_head(al_head(as)), al_sym("var")) &&
        al_equal(xa_be_leaf_iv_oty(cfg, al_head(as)), "i64")) {
        return al_cons(op, al_head(as));
      } else {
        return nullptr;
      }
    } else {
      const auto pb = xa_be_leaf_iv_def_blk(cfg, vn);
      const auto prs = al_if((pb > int64_t{0}), [&]() { return xa_be_leaf_iv_preds(cfg, pb); }, [&]() { return nullptr; });
      if (al_is_pair(prs) && al_is_null(al_tail(prs)) && (fuel > int64_t{0})) {
        const auto bps = xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), pb));
        const auto j = xa_be_leaf_iv_pidx(bps, vn, int64_t{0});
        const auto a = al_if((al_truthy(j) && (j < xa_list_len(al_nth(int64_t{2}, al_head(prs))))), [&]() { return al_nth(j, al_nth(int64_t{2}, al_head(prs))); }, [&]() { return nullptr; });
        if (al_is_pair(a) && al_eq(al_head(a), al_sym("var"))) {
          return xa_be_leaf_iv_sar3_src(cfg, al_nth(int64_t{1}, a), al_fx_sub(fuel, int64_t{1}));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_pidx(auto ps, auto vn, auto i) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), vn)) {
    return i;
  } else {
    return xa_be_leaf_iv_pidx(al_tail(ps), vn, al_fx_add(i, int64_t{1}));
  }
}

/// Add compare operands of condition operand oc (when defined by a compare instruction) to block b's reader map,
/// including the base word of `(l.sar|l.shr w 3)` so back-propagated refinements revisit b if `w` widens.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_cmp_op(auto cfg, auto o, auto b, auto um) {
  const auto u1 = xa_be_leaf_iv_xuses_op(o, b, um);
  const auto sr = al_if((al_is_pair(o) && al_eq(al_head(o), al_sym("var"))), [&]() { return xa_be_leaf_iv_sar3_src(cfg, al_nth(int64_t{1}, o), int64_t{4}); }, [&]() { return nullptr; });
  if (al_truthy(sr)) {
    return xa_be_leaf_iv_xuses_op(al_tail(sr), b, u1);
  } else {
    return u1;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_xuses_cmp(auto cfg, auto oc, auto b, auto um) {
  const auto cv = al_if((al_is_pair(oc) && al_eq(al_head(oc), al_sym("var"))), [&]() { return al_nth(int64_t{1}, oc); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(cv), [&]() { return xa_be_leaf_iv_def(cfg, cv); }, [&]() { return nullptr; });
  const auto cop = al_if(al_truthy(ci), [&]() { return al_str(xa_air_inst_op(ci)); }, [&]() { return ""; });
  const auto cas = al_if(al_truthy(ci), [&]() { return xa_be_leaf_iv_vargs(ci); }, [&]() { return nullptr; });
  if (al_truthy(ci) &&
    al_truthy(xa_be_leaf_iv_cmp_op_p(cop)) &&
    al_is_pair(cas) &&
    al_is_pair(al_tail(cas))) {
    return xa_be_leaf_iv_xuses_cmp_op(
      cfg,
      al_nth(int64_t{1}, cas),
      b,
      xa_be_leaf_iv_xuses_cmp_op(cfg, al_head(cas), b, um)
    );
  } else {
    return um;
  }
}

/// Tail-recursive 3-hop `select-eval` indirect-reader collector over worklist wl of `(operand . fuel)` pairs.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_sel(auto cfg, auto wl, auto b, auto um) {
  if (al_is_null(wl)) {
    return um;
  } else {
    const auto o = al_head(al_head(wl));
    const auto fuel = al_tail(al_head(wl));
    const auto rest = al_tail(wl);
    if ((fuel <= int64_t{0}) || (!(al_is_pair(o) && al_eq(al_head(o), al_sym("var"))))) {
      return xa_be_leaf_iv_xuses_sel(cfg, rest, b, um);
    } else {
      const auto k = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, o));
      const auto ins = xa_be_leaf_iv_def(cfg, k);
      const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
      const auto as = al_if(al_truthy(ins), [&]() { return xa_be_leaf_iv_vargs(ins); }, [&]() { return nullptr; });
      const auto f1 = al_fx_sub(fuel, int64_t{1});
      if ((al_equal(op, "l.fix.word") ||
          al_equal(op, "l.sar") ||
          al_equal(op, "l.shr") ||
          al_equal(op, "l.shl")) &&
        al_is_pair(as)) {
        return xa_be_leaf_iv_xuses_sel(
          cfg,
          al_cons(al_cons(al_head(as), f1), rest),
          b,
          xa_be_leaf_iv_xuses_op(al_head(as), b, um)
        );
      } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as))) {
        return xa_be_leaf_iv_xuses_sel(
          cfg,
          al_cons(al_cons(al_head(as), f1), al_cons(al_cons(al_nth(int64_t{1}, as), f1), rest)),
          b,
          xa_be_leaf_iv_xuses_op(
            al_nth(int64_t{1}, as),
            b,
            xa_be_leaf_iv_xuses_op(al_head(as), b, um)
          )
        );
      } else {
        return xa_be_leaf_iv_xuses_sel(cfg, rest, b, um);
      }
    }
  }
}

/// Add the indirect `b` operand of `mid`'s `(l.sub b a)` under `l.and`/`l.shl` + `l.sar` to block b's reader map.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_mid(auto cfg, auto om, auto b, auto um) {
  if (!(al_is_pair(om) && al_eq(al_head(om), al_sym("var")))) {
    return um;
  } else {
    const auto mi = xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, om));
    const auto mop = al_if(al_truthy(mi), [&]() { return al_str(xa_air_inst_op(mi)); }, [&]() { return ""; });
    const auto mas = al_if(al_truthy(mi), [&]() { return xa_air_inst_args(mi); }, [&]() { return nullptr; });
    const auto hn = [&]() -> AlVal {
      if (al_equal(mop, "l.and") && al_is_pair(mas) && al_is_pair(al_tail(mas))) {
        if (al_is_pair(al_head(mas)) && al_eq(al_head(al_head(mas)), al_sym("var"))) {
          return al_nth(int64_t{1}, al_head(mas));
        } else if (al_is_pair(al_nth(int64_t{1}, mas)) &&
          al_eq(al_head(al_nth(int64_t{1}, mas)), al_sym("var"))) {
          return al_nth(int64_t{1}, al_nth(int64_t{1}, mas));
        } else {
          return nullptr;
        }
      } else if (al_equal(mop, "l.shl") &&
        al_is_pair(mas) &&
        al_is_pair(al_head(mas)) &&
        al_eq(al_head(al_head(mas)), al_sym("var"))) {
        return al_nth(int64_t{1}, al_head(mas));
      } else {
        return al_nth(int64_t{1}, om);
      }
    }();
    const auto hi = al_if(al_truthy(hn), [&]() { return xa_be_leaf_iv_def(cfg, hn); }, [&]() { return nullptr; });
    const auto has = al_if((al_truthy(hi) && al_equal(al_str(xa_air_inst_op(hi)), "l.sar")), [&]() { return xa_air_inst_args(hi); }, [&]() { return nullptr; });
    const auto di = al_if((al_is_pair(has) && al_is_pair(al_head(has)) && al_eq(al_head(al_head(has)), al_sym("var"))), [&]() { return xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, al_head(has))); }, [&]() { return nullptr; });
    const auto das = al_if((al_truthy(di) && al_equal(al_str(xa_air_inst_op(di)), "l.sub")), [&]() { return xa_air_inst_args(di); }, [&]() { return nullptr; });
    if (al_is_pair(das)) {
      return xa_be_leaf_iv_xuses_op(al_head(das), b, um);
    } else {
      return um;
    }
  }
}

/// Add the indirect base operand `x` of a strength-reduced `(l.shl x (imm-i k))` operand to block b's reader map.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_sr(auto cfg, auto om, auto b, auto um) {
  if (!(al_is_pair(om) && al_eq(al_head(om), al_sym("var")))) {
    return um;
  } else {
    const auto si = xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, om));
    const auto sas = al_if((al_truthy(si) && al_equal(al_str(xa_air_inst_op(si)), "l.shl")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
    if (al_is_pair(sas) && al_is_pair(al_tail(sas))) {
      return xa_be_leaf_iv_xuses_op(al_head(sas), b, um);
    } else {
      return um;
    }
  }
}

/// Scan instructions i..n-1 of block b for `l.select`, `mid`, and strength-reduced linear-combination indirect SSA reads.
[[nodiscard]] AlVal xa_be_leaf_iv_xuses_insts(auto cfg, auto insts, auto i, auto n, auto b, auto um) {
  if (i >= n) {
    return um;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_be_leaf_iv_vargs(ins);
    const auto u1 = [&]() -> AlVal {
      if (al_equal(op, "l.select") &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_is_pair(al_tail(al_tail(as)))) {
        const auto u0 = xa_be_leaf_iv_xuses_cmp(cfg, al_head(as), b, um);
        return xa_be_leaf_iv_xuses_sel(
          cfg,
          al_list(
            al_cons(al_nth(int64_t{1}, as), int64_t{3}),
            al_cons(al_nth(int64_t{2}, as), int64_t{3})
          ),
          b,
          u0
        );
      } else if (al_equal(op, "l.add") && al_is_pair(as) && al_is_pair(al_tail(as))) {
        const auto u0 = xa_be_leaf_iv_xuses_mid(
          cfg,
          al_head(as),
          b,
          xa_be_leaf_iv_xuses_mid(cfg, al_nth(int64_t{1}, as), b, um)
        );
        return xa_be_leaf_iv_xuses_sr(
          cfg,
          al_head(as),
          b,
          xa_be_leaf_iv_xuses_sr(cfg, al_nth(int64_t{1}, as), b, u0)
        );
      } else if (al_equal(op, "l.sub") && al_is_pair(as) && al_is_pair(al_tail(as))) {
        return xa_be_leaf_iv_xuses_sr(
          cfg,
          al_head(as),
          b,
          xa_be_leaf_iv_xuses_sr(cfg, al_nth(int64_t{1}, as), b, um)
        );
      } else {
        return um;
      }
    }();
    return xa_be_leaf_iv_xuses_insts(cfg, insts, al_fx_add(i, int64_t{1}), n, b, u1);
  }
}

/// Successor refs / predecessor refs of block b.
[[nodiscard]] AlVal xa_be_leaf_iv_succs(auto cfg, auto b) {
  const auto m = al_get(cfg, "succ");
  if (al_has(m, b)) {
    return al_get(m, b);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_preds(auto cfg, auto b) {
  const auto m = al_get(cfg, "pred");
  if (al_has(m, b)) {
    return al_get(m, b);
  } else {
    return nullptr;
  }
}

/// Reverse postorder of the blocks reachable from entry (iterative DFS).
[[nodiscard]] AlVal xa_be_leaf_iv_rpo(auto cfg) {
  return xa_be_leaf_iv_rpo_loop(
    cfg,
    al_list(al_cons(int64_t{0}, xa_be_leaf_iv_succs(cfg, int64_t{0}))),
    al_put(AlMap{}, int64_t{0}, true),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_iv_rpo_loop(auto cfg, auto stk, auto seen, auto post) {
  if (al_is_null(stk)) {
    return post;
  } else {
    const auto top = al_head(stk);
    const auto b = al_head(top);
    const auto rs = al_tail(top);
    if (al_is_null(rs)) {
      return xa_be_leaf_iv_rpo_loop(cfg, al_tail(stk), seen, al_cons(b, post));
    } else if (al_has(seen, al_nth(int64_t{1}, al_head(rs)))) {
      return xa_be_leaf_iv_rpo_loop(cfg, al_cons(al_cons(b, al_tail(rs)), al_tail(stk)), seen, post);
    } else {
      const auto s = al_nth(int64_t{1}, al_head(rs));
      return xa_be_leaf_iv_rpo_loop(
        cfg,
        al_cons(al_cons(s, xa_be_leaf_iv_succs(cfg, s)), al_cons(al_cons(b, al_tail(rs)), al_tail(stk))),
        al_put(seen, s, true),
        post
      );
    }
  }
}

/// Map block -> RPO position.
[[nodiscard]] AlVal xa_be_leaf_iv_rpo_pos(auto rpo, auto i, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    return xa_be_leaf_iv_rpo_pos(
      al_tail(rpo),
      al_fx_add(i, int64_t{1}),
      al_put(m, al_head(rpo), i)
    );
  }
}

/// Immediate dominators over the RPO (Cooper-Harvey-Kennedy), restricted to reachable predecessors.
[[nodiscard]] AlVal xa_be_leaf_iv_idom(auto cfg, auto rpo, auto pos) {
  return xa_be_leaf_iv_idom_fix(
    cfg,
    al_tail(rpo),
    pos,
    al_put(AlMap{}, int64_t{0}, int64_t{0}),
    int64_t{0}
  );
}

[[nodiscard]] AlVal xa_be_leaf_iv_idom_fix(auto cfg, auto rest, auto pos, auto idom, auto guard) {
  const auto r = xa_be_leaf_iv_idom_pass(cfg, rest, pos, idom, nullptr);
  if ((!al_truthy(al_tail(r))) || (guard > int64_t{1024})) {
    return al_head(r);
  } else {
    return xa_be_leaf_iv_idom_fix(cfg, rest, pos, al_head(r), al_fx_add(guard, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_idom_pass(auto cfg, auto bs, auto pos, auto idom, auto chg) {
  if (al_is_null(bs)) {
    return al_cons(idom, chg);
  } else {
    const auto b = al_head(bs);
    const auto nd = xa_be_leaf_iv_idom_preds(xa_be_leaf_iv_preds(cfg, b), pos, idom, nullptr);
    if (al_is_null(nd) || (al_has(idom, b) && al_equal(al_get(idom, b), nd))) {
      return xa_be_leaf_iv_idom_pass(cfg, al_tail(bs), pos, idom, chg);
    } else {
      return xa_be_leaf_iv_idom_pass(cfg, al_tail(bs), pos, al_put(idom, b, nd), true);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_idom_preds(auto ps, auto pos, auto idom, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (!(al_has(idom, al_head(al_head(ps))))) {
    return xa_be_leaf_iv_idom_preds(al_tail(ps), pos, idom, acc);
  } else if (al_is_null(acc)) {
    return xa_be_leaf_iv_idom_preds(al_tail(ps), pos, idom, al_head(al_head(ps)));
  } else {
    return xa_be_leaf_iv_idom_preds(
      al_tail(ps),
      pos,
      idom,
      xa_be_leaf_iv_isect(al_head(al_head(ps)), acc, pos, idom)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_isect(auto a, auto b, auto pos, auto idom) {
  if (a == b) {
    return a;
  } else if (al_get(pos, a) > al_get(pos, b)) {
    return xa_be_leaf_iv_isect(al_get(idom, a), b, pos, idom);
  } else {
    return xa_be_leaf_iv_isect(a, al_get(idom, b), pos, idom);
  }
}

/// True when block a dominates block b (both reachable).
[[nodiscard]] AlVal xa_be_leaf_iv_dom_p(auto idom, auto a, auto b) {
  if (a == b) {
    return true;
  } else if ((!(al_has(idom, b))) || (b == int64_t{0})) {
    return nullptr;
  } else {
    return xa_be_leaf_iv_dom_p(idom, a, al_get(idom, b));
  }
}

/// Reducibility gate (Sol R3-5): every RPO-retreating edge must target a dominator of its source, which is
/// equivalent to every cyclic SCC having a single dominating header at every nesting level.
[[nodiscard]] AlVal xa_be_leaf_iv_reducible_p(auto cfg, auto rpo, auto pos, auto idom) {
  if (al_is_null(rpo)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_retreat_ok_p(
    xa_be_leaf_iv_succs(cfg, al_head(rpo)),
    al_head(rpo),
    pos,
    idom
  ))) {
    return xa_be_leaf_iv_reducible_p(cfg, al_tail(rpo), pos, idom);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_retreat_ok_p(auto rs, auto b, auto pos, auto idom) {
  if (al_is_null(rs)) {
    return true;
  } else if ((al_get(pos, al_nth(int64_t{1}, al_head(rs))) <= al_get(pos, b)) &&
    (!(al_truthy(xa_be_leaf_iv_dom_p(idom, al_nth(int64_t{1}, al_head(rs)), b))))) {
    return nullptr;
  } else {
    return xa_be_leaf_iv_retreat_ok_p(al_tail(rs), b, pos, idom);
  }
}

/// Defining instruction of SSA name nm, or nil for a parameter.
[[nodiscard]] AlVal xa_be_leaf_iv_def(auto cfg, auto nm) {
  const auto m = al_get(cfg, "ins");
  if (al_has(m, nm)) {
    return al_tail(al_get(m, nm));
  } else {
    return nullptr;
  }
}

/// Defining block of nm (instruction def or block/function parameter; -1 only for unknown names).
[[nodiscard]] AlVal xa_be_leaf_iv_def_blk(auto cfg, auto nm) {
  const auto m = al_get(cfg, "ins");
  const auto pm = al_get(cfg, "pblk");
  if (al_has(m, nm)) {
    return al_head(al_get(m, nm));
  } else if (al_truthy(pm) && al_has(pm, nm)) {
    return al_get(pm, nm);
  } else {
    return int64_t{-1};
  }
}

/// AIR type string of SSA name nm, or "".
[[nodiscard]] AlVal xa_be_leaf_iv_ty(auto cfg, auto nm) {
  const auto m = al_get(cfg, "ty");
  if (al_has(m, nm)) {
    return al_get(m, nm);
  } else {
    return "";
  }
}

/// Operand-1 SSA name of instruction ins when it is `(var x)`, else nil.
[[nodiscard]] AlVal xa_be_leaf_iv_a0var(auto ins) {
  const auto a = xa_air_inst_args(ins);
  if (al_is_pair(a) && al_is_pair(al_head(a)) && al_eq(al_head(al_head(a)), al_sym("var"))) {
    return al_nth(int64_t{1}, al_head(a));
  } else {
    return nullptr;
  }
}

/// vb-m key of an `i64` word: `(l.val.bits v)` shares the key of `v`; other names key themselves.
[[nodiscard]] AlVal xa_be_leaf_iv_key(auto cfg, auto nm) {
  return xa_be_leaf_iv_key_f(cfg, nm, int64_t{64});
}

[[nodiscard]] AlVal xa_be_leaf_iv_key_f(auto cfg, auto nm, auto fuel) {
  const auto ins = xa_be_leaf_iv_def(cfg, nm);
  if (al_truthy(ins) &&
    (fuel > int64_t{0}) &&
    al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
    al_truthy(xa_be_leaf_iv_a0var(ins))) {
    return xa_be_leaf_iv_vkey_f(cfg, xa_be_leaf_iv_a0var(ins), al_fx_sub(fuel, int64_t{1}));
  } else {
    return nm;
  }
}

/// vb-m key of a `val`: `h.refine` is identity on the word; `l.fix.word` clears the low three bits and therefore
/// keeps its own key (evaluated by `xa-be-leaf-iv-mask8` in `inst-eval`, never conflated with an unmasked input).
[[nodiscard]] AlVal xa_be_leaf_iv_vkey(auto cfg, auto v) {
  return xa_be_leaf_iv_vkey_f(cfg, v, int64_t{64});
}

[[nodiscard]] AlVal xa_be_leaf_iv_vkey_f(auto cfg, auto v, auto fuel) {
  const auto ins = xa_be_leaf_iv_def(cfg, v);
  const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
  if (al_is_null(ins) || (fuel <= int64_t{0}) || al_is_null(xa_be_leaf_iv_a0var(ins))) {
    return v;
  } else if (al_equal(op, "h.refine")) {
    return xa_be_leaf_iv_vkey_f(cfg, xa_be_leaf_iv_a0var(ins), al_fx_sub(fuel, int64_t{1}));
  } else {
    return v;
  }
}

/// Exact 64-bit `w & ~7` transfer for `l.fix.word`: Euclidean `floor8` matches two's-complement bit clearing on both
/// signed and unsigned bounds and sets `Z = true`.
[[nodiscard]] AlVal xa_be_leaf_iv_mask8(auto a) {
  return xa_be_leaf_iv_norm(
    xa_be_leaf_iv_floor8(xa_be_leaf_iv_lo(a)),
    xa_be_leaf_iv_floor8(xa_be_leaf_iv_hi(a)),
    xa_be_leaf_iv_floor8(xa_be_leaf_iv_ulo(a)),
    xa_be_leaf_iv_floor8(xa_be_leaf_iv_uhi(a)),
    true
  );
}

/// Canonical key of any SSA name by its type (val names use the val congruence).
[[nodiscard]] AlVal xa_be_leaf_iv_ckey(auto cfg, auto nm) {
  if (al_equal(xa_be_leaf_iv_ty(cfg, nm), "val")) {
    return xa_be_leaf_iv_vkey(cfg, nm);
  } else {
    return xa_be_leaf_iv_key(cfg, nm);
  }
}

/// Stored base AV of key k (top when not yet computed).
[[nodiscard]] AlVal xa_be_leaf_iv_base(auto st, auto k) {
  const auto vals = al_get(st, "vals");
  if (al_has(vals, k)) {
    return al_get(vals, k);
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// AV of operand o under refinement map env: immediates by their word, nil/val consts by their word.
[[nodiscard]] AlVal xa_be_leaf_iv_opv_env(auto st, auto env, auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return xa_be_leaf_iv_const(al_nth(int64_t{1}, o));
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    const auto k = xa_be_leaf_iv_ckey(al_get(st, "cfg"), al_nth(int64_t{1}, o));
    const auto b = xa_be_leaf_iv_base(st, k);
    if (al_truthy(env) && al_has(env, k)) {
      return xa_be_leaf_iv_meet(b, al_get(env, k));
    } else {
      return b;
    }
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// Stored refinement map at the entry of block b.
[[nodiscard]] AlVal xa_be_leaf_iv_env(auto st, auto b) {
  const auto m = al_get(st, "env");
  if (al_has(m, b)) {
    return al_get(m, b);
  } else {
    return AlMap{};
  }
}

/// AV of operand o used in block b (base value met with every refinement dominating b).
[[nodiscard]] AlVal xa_be_leaf_iv_at(auto st, auto b, auto o) {
  return xa_be_leaf_iv_opv_env(st, xa_be_leaf_iv_env(st, b), o);
}

/// Operand type string (immediates are `i64`).
[[nodiscard]] AlVal xa_be_leaf_iv_oty(auto cfg, auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i"))) {
    return "i64";
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    return xa_be_leaf_iv_ty(cfg, al_nth(int64_t{1}, o));
  } else {
    return "";
  }
}

/// Meet one refinement into a refinement map.
[[nodiscard]] AlVal xa_be_leaf_iv_env_add(auto env, auto k, auto v) {
  if (al_has(env, k)) {
    return al_put(env, k, xa_be_leaf_iv_meet(al_get(env, k), v));
  } else {
    return al_put(env, k, v);
  }
}

/// Meet every entry of refinement map b into a (either may be 'bot).
[[nodiscard]] AlVal xa_be_leaf_iv_env_merge(auto a, auto b) {
  if (al_eq(a, al_sym("bot")) || al_eq(b, al_sym("bot"))) {
    return al_sym("bot");
  } else {
    return xa_be_leaf_iv_env_merge_ks(a, b, al_map_keys(b));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_env_merge_ks(auto a, auto b, auto ks) {
  if (al_is_null(ks)) {
    return a;
  } else {
    const auto a1 = xa_be_leaf_iv_env_add(a, al_head(ks), al_get(b, al_head(ks)));
    if (al_eq(al_get(a1, al_head(ks)), al_sym("bot"))) {
      return al_sym("bot");
    } else {
      return xa_be_leaf_iv_env_merge_ks(a1, b, al_tail(ks));
    }
  }
}

/// Operand list of ins with a leading `(imm-type ...)` dropped.
[[nodiscard]] AlVal xa_be_leaf_iv_vargs(auto ins) {
  const auto a = xa_air_inst_args(ins);
  if (al_is_pair(a) && al_is_pair(al_head(a)) && al_eq(al_head(al_head(a)), al_sym("imm-type"))) {
    return al_tail(a);
  } else {
    return a;
  }
}

/// Abstract result of one instruction under env: a list of `('av key AV)` / `('bc name const)` facts.
[[nodiscard]] AlVal xa_be_leaf_iv_inst_eval(auto st, auto env, auto ins) {
  const auto cfg = al_get(st, "cfg");
  const auto op = al_str(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto d0 = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_pair(ds), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
  const auto as = xa_be_leaf_iv_vargs(ins);
  const auto oa = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
  const auto ob = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
  if (al_is_null(d0)) {
    return nullptr;
  } else if (al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) {
    return nullptr;
  } else if (al_equal(op, "l.fix.word")) {
    const auto a = xa_be_leaf_iv_opv_env(st, env, oa);
    const auto m = xa_be_leaf_iv_mask8(a);
    const auto t0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0");
    return al_list(
      al_list(
        al_sym("av"),
        d0,
        al_if((al_truthy(t0) && (!al_truthy(xa_be_leaf_iv_z(a)))), [&]() { return xa_be_leaf_iv_join(a, m); }, [&]() { return m; })
      )
    );
  } else if (al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf")) {
    const auto a = xa_be_leaf_iv_opv_env(st, env, oa);
    const auto b = xa_be_leaf_iv_opv_env(st, env, ob);
    if (al_is_pair(al_tail(ds)) &&
      al_equal(xa_be_leaf_iv_oty(cfg, oa), "i64") &&
      al_equal(xa_be_leaf_iv_oty(cfg, ob), "i64")) {
      return al_list(
        al_list(al_sym("av"), d0, xa_be_leaf_iv_ovf_val(op, a, b)),
        al_list(
          al_sym("bc"),
          xa_air_v_dst_name(al_nth(int64_t{1}, ds)),
          al_if(al_truthy(xa_be_leaf_iv_ovf_fits_p(op, a, b)), [&]() { return al_sym("false"); }, [&]() { return nullptr; })
        )
      );
    } else {
      return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_top()));
    }
  } else if (al_equal(dty, "b1")) {
    if (al_truthy(xa_be_leaf_iv_cmp_op_p(op)) &&
      al_equal(xa_be_leaf_iv_oty(cfg, oa), "i64") &&
      al_equal(xa_be_leaf_iv_oty(cfg, ob), "i64")) {
      return al_list(
        al_list(
          al_sym("bc"),
          d0,
          xa_be_leaf_iv_cmp_eval(
            op,
            xa_be_leaf_iv_opv_env(st, env, oa),
            xa_be_leaf_iv_opv_env(st, env, ob)
          )
        )
      );
    } else {
      return al_list(al_list(al_sym("bc"), d0, nullptr));
    }
  } else if (al_equal(op, "h.const")) {
    return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_hconst(oa, dty)));
  } else if (al_equal(op, "l.select") && (!(al_equal(dty, "i64") || al_equal(dty, "val")))) {
    return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_top()));
  } else if (al_equal(op, "l.select")) {
    const auto c = xa_be_leaf_iv_b1_of(st, oa);
    if (al_eq(c, al_sym("true"))) {
      return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_opv_env(st, env, ob)));
    } else if (al_eq(c, al_sym("false"))) {
      return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_opv_env(st, env, al_nth(int64_t{2}, as))));
    } else {
      return al_list(
        al_list(
          al_sym("av"),
          d0,
          xa_be_leaf_iv_select_eval(st, env, cfg, oa, ob, al_nth(int64_t{2}, as))
        )
      );
    }
  } else if (al_equal(op, "l.zext") &&
    al_equal(dty, "i64") &&
    al_equal(xa_be_leaf_iv_oty(cfg, oa), "b1")) {
    const auto c = xa_be_leaf_iv_b1_of(st, oa);
    return al_list(
      al_list(
        al_sym("av"),
        d0,
        [&]() -> AlVal {
          if (al_eq(c, al_sym("true"))) {
            return xa_be_leaf_iv_const(int64_t{1});
          } else if (al_eq(c, al_sym("false"))) {
            return xa_be_leaf_iv_const(int64_t{0});
          } else {
            return xa_be_leaf_iv_norm(int64_t{0}, int64_t{1}, int64_t{0}, int64_t{1}, nullptr);
          }
        }()
      )
    );
  } else if (al_equal(dty, "i64")) {
    const auto va = xa_be_leaf_iv_opv_env(st, env, oa);
    const auto vb = al_if(al_is_null(ob), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_opv_env(st, env, ob); });
    const auto r0 = xa_be_leaf_iv_xfer(op, va, vb, oa, ob, xa_be_leaf_iv_oty(cfg, oa));
    const auto gm = al_if(al_equal(op, "l.sub"), [&]() { return xa_be_leaf_iv_gm_rem(cfg, oa, ob, va); }, [&]() { return nullptr; });
    const auto mr = al_if(al_equal(op, "l.sub"), [&]() { return xa_be_leaf_iv_mask_rem(cfg, oa, ob, va); }, [&]() { return nullptr; });
    const auto md = al_if(al_equal(op, "l.add"), [&]() { return xa_be_leaf_iv_mid(st, env, cfg, oa, ob); }, [&]() { return nullptr; });
    const auto sr = al_if((al_equal(op, "l.add") || al_equal(op, "l.sub")), [&]() { return xa_be_leaf_iv_sr_lin(st, env, cfg, al_equal(op, "l.sub"), oa, ob); }, [&]() { return nullptr; });
    const auto r1 = al_if(al_truthy(gm), [&]() { return xa_be_leaf_iv_meet(r0, gm); }, [&]() { return r0; });
    const auto r2 = al_if(al_truthy(mr), [&]() { return xa_be_leaf_iv_meet(r1, mr); }, [&]() { return r1; });
    const auto r3 = al_if(al_truthy(md), [&]() { return xa_be_leaf_iv_meet(r2, md); }, [&]() { return r2; });
    return al_list(
      al_list(
        al_sym("av"),
        d0,
        al_if(al_truthy(sr), [&]() { return xa_be_leaf_iv_meet(r3, sr); }, [&]() { return r3; })
      )
    );
  } else {
    return al_list(al_list(al_sym("av"), d0, xa_be_leaf_iv_top()));
  }
}

/// Decompose operand o as `(base-var-op . scale)` for strength-reduced `(l.shl x (imm-i k))` (`1 <= k <= 62`) or `x` (`scale = 1`).
[[nodiscard]] AlVal xa_be_leaf_iv_shl_factor(auto cfg, auto o) {
  if (!(al_is_pair(o) && al_eq(al_head(o), al_sym("var")))) {
    return nullptr;
  } else {
    const auto si = xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, o));
    const auto sas = al_if((al_truthy(si) && al_equal(al_str(xa_air_inst_op(si)), "l.shl")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (al_is_pair(sas) &&
        al_is_pair(al_tail(sas)) &&
        al_is_pair(al_head(sas)) &&
        al_eq(al_head(al_head(sas)), al_sym("var"))) {
        return xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, sas));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(k)) && (k >= int64_t{1}) && (k <= int64_t{62})) {
      return al_cons(al_head(sas), xa_be_leaf_iv_pow2(k));
    } else {
      return al_cons(o, int64_t{1});
    }
  }
}

/// Strength-reduced linear combination `(l.sub|l.add (l.shl x k1) (l.shl x k2))` / `(l.sub|l.add (l.shl x k) x)` / `(l.sub x x)`
/// on the same canonical `vb-m` base key `x`: in Z / 2^64 Z, `(ca * x mod 2^64) +/- (cb * x mod 2^64) == ((ca +/- cb) * x) mod 2^64`,
/// yielding exact signed and unsigned bounds whenever the combined product `c * x` does not wrap 64-bit bounds.
[[nodiscard]] AlVal xa_be_leaf_iv_sr_lin(auto st, auto env, auto cfg, auto sub_p, auto oa, auto ob) {
  const auto fa = xa_be_leaf_iv_shl_factor(cfg, oa);
  const auto fb = xa_be_leaf_iv_shl_factor(cfg, ob);
  if (!(al_truthy(fa) &&
    al_truthy(fb) &&
    al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(fa))), xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(fb)))))) {
    return nullptr;
  } else {
    const auto c = al_if(al_truthy(sub_p), [&]() { return (al_tail(fa) - al_tail(fb)); }, [&]() { return (al_tail(fa) + al_tail(fb)); });
    if (c <= int64_t{0}) {
      return nullptr;
    } else {
      const auto vx = xa_be_leaf_iv_opv_env(st, env, al_head(fa));
      const auto z = al_or(xa_be_leaf_iv_z(vx), [&]() -> AlVal { return (al_mod(c, int64_t{8}) == int64_t{0}); });
      const auto sv = xa_be_leaf_iv_sv(true, (xa_be_leaf_iv_lo(vx) * c), (xa_be_leaf_iv_hi(vx) * c), z);
      return xa_be_leaf_iv_su(sv, true, (xa_be_leaf_iv_ulo(vx) * c), (xa_be_leaf_iv_uhi(vx) * c), z);
    }
  }
}

/// Path-sensitive `l.select c x y`: when `c` is defined by an `i64` compare `(op a b)`, refine `env` for the true and
/// false arms and re-evaluate `x` under `et` and `y` under `ef` (including up to 3 hops of pure local `l.sar`/`l.sub`/
/// `l.add`/`l.fix.word` expressions so `(select (x >= 2^31) (x - 2^32) x)` and `(select (r < n) r 0)` keep exact bounds).
[[nodiscard]] AlVal xa_be_leaf_iv_select_eval(auto st, auto env, auto cfg, auto oc, auto ox, auto oy) {
  const auto cv = al_if((al_is_pair(oc) && al_eq(al_head(oc), al_sym("var"))), [&]() { return al_nth(int64_t{1}, oc); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(cv), [&]() { return xa_be_leaf_iv_def(cfg, cv); }, [&]() { return nullptr; });
  const auto cop = al_if(al_truthy(ci), [&]() { return al_str(xa_air_inst_op(ci)); }, [&]() { return ""; });
  const auto cas = al_if(al_truthy(ci), [&]() { return xa_be_leaf_iv_vargs(ci); }, [&]() { return nullptr; });
  const auto cmp_p = al_and(
    ci,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_iv_cmp_op_p(cop),
        [&]() -> AlVal {
          return (al_is_pair(cas) &&
            al_is_pair(al_tail(cas)) &&
            al_equal(xa_be_leaf_iv_oty(cfg, al_head(cas)), "i64") &&
            al_equal(xa_be_leaf_iv_oty(cfg, al_nth(int64_t{1}, cas)), "i64"));
        }
      );
    }
  );
  if (!al_truthy(cmp_p)) {
    return xa_be_leaf_iv_join(
      xa_be_leaf_iv_opv_env(st, env, ox),
      xa_be_leaf_iv_opv_env(st, env, oy)
    );
  } else {
    const auto xv = xa_be_leaf_iv_opv_env(st, env, al_head(cas));
    const auto yv = xa_be_leaf_iv_opv_env(st, env, al_nth(int64_t{1}, cas));
    const auto rt = al_if((al_eq(xv, al_sym("bot")) || al_eq(yv, al_sym("bot"))), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_rf_map(st, env, cfg, cas, xa_be_leaf_iv_refine(cop, xv, yv, true)); });
    const auto rf = al_if((al_eq(xv, al_sym("bot")) || al_eq(yv, al_sym("bot"))), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_rf_map(st, env, cfg, cas, xa_be_leaf_iv_refine(cop, xv, yv, nullptr)); });
    const auto et = al_if(al_eq(rt, al_sym("bot")), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_env_merge(env, rt); });
    const auto ef = al_if(al_eq(rf, al_sym("bot")), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_env_merge(env, rf); });
    const auto vx = al_if(al_eq(et, al_sym("bot")), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_sel_op(st, et, cfg, ox, int64_t{3}); });
    const auto vy = al_if(al_eq(ef, al_sym("bot")), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_sel_op(st, ef, cfg, oy, int64_t{3}); });
    if (al_eq(vx, al_sym("bot"))) {
      if (al_eq(vy, al_sym("bot"))) {
        return xa_be_leaf_iv_top();
      } else {
        return vy;
      }
    } else if (al_eq(vy, al_sym("bot"))) {
      return vx;
    } else {
      return xa_be_leaf_iv_join(vx, vy);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_sel_op(auto st, auto env, auto cfg, auto o, auto fuel) {
  const auto base = xa_be_leaf_iv_opv_env(st, env, o);
  if (al_eq(base, al_sym("bot")) ||
    (fuel <= int64_t{0}) ||
    (!(al_is_pair(o) && al_eq(al_head(o), al_sym("var"))))) {
    return base;
  } else {
    const auto r = xa_be_leaf_iv_sel_op_step(
      st,
      env,
      cfg,
      xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, o)),
      al_fx_sub(fuel, int64_t{1})
    );
    if (al_truthy(r)) {
      return xa_be_leaf_iv_meet(base, r);
    } else {
      return base;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_sel_op_step(auto st, auto env, auto cfg, auto k, auto fuel) {
  const auto ins = xa_be_leaf_iv_def(cfg, k);
  const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(ins), [&]() { return xa_be_leaf_iv_vargs(ins); }, [&]() { return nullptr; });
  if (al_equal(op, "l.fix.word") && al_is_pair(as)) {
    const auto a = xa_be_leaf_iv_sel_op(st, env, cfg, al_head(as), fuel);
    if (al_eq(a, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      const auto m = xa_be_leaf_iv_mask8(a);
      const auto t0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0");
      if (al_truthy(t0) && (!al_truthy(xa_be_leaf_iv_z(a)))) {
        return xa_be_leaf_iv_join(a, m);
      } else {
        return m;
      }
    }
  } else if ((al_equal(op, "l.sar") || al_equal(op, "l.shr") || al_equal(op, "l.shl")) &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as))) {
    const auto a = xa_be_leaf_iv_sel_op(st, env, cfg, al_head(as), fuel);
    if (al_eq(a, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      return xa_be_leaf_iv_shift(op, a, al_nth(int64_t{1}, as));
    }
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as))) {
    const auto a = xa_be_leaf_iv_sel_op(st, env, cfg, al_head(as), fuel);
    const auto b = xa_be_leaf_iv_sel_op(st, env, cfg, al_nth(int64_t{1}, as), fuel);
    if (al_eq(a, al_sym("bot")) || al_eq(b, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      return xa_be_leaf_iv_addsub(al_equal(op, "l.sub"), a, b);
    }
  } else {
    return nullptr;
  }
}

/// Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
/// `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every unsigned
/// word x <= uhi(x) (this analysis's own bound, so bounded-dividend magics from `xa-air-opt-kd-div-rw` qualify),
/// returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_rem(auto cfg, auto oa, auto ob, auto va) {
  const auto xk = al_if((al_is_pair(oa) && al_eq(al_head(oa), al_sym("var"))), [&]() { return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, oa)); }, [&]() { return nullptr; });
  const auto qdi = al_if((al_truthy(xk) && al_is_pair(ob) && al_eq(al_head(ob), al_sym("var"))), [&]() { return xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, ob)); }, [&]() { return nullptr; });
  const auto dw = xa_be_leaf_iv_gm_qd(cfg, qdi);
  const auto q = [&]() -> AlVal {
    if (al_truthy(dw) &&
      (al_tail(dw) >= int64_t{2}) &&
      al_is_pair(al_head(dw)) &&
      al_eq(al_head(al_head(dw)), al_sym("var"))) {
      return al_nth(int64_t{1}, al_head(dw));
    } else {
      return nullptr;
    }
  }();
  const auto d = al_if(al_truthy(q), [&]() { return al_tail(dw); }, [&]() { return nullptr; });
  if (al_truthy(q) &&
    al_truthy(xa_be_leaf_iv_gm_q_ok_p(
      cfg,
      q,
      xk,
      d,
      al_if(al_is_vec(va), [&]() { return xa_be_leaf_iv_uhi(va); }, [&]() { return nullptr; })
    ))) {
    return xa_be_leaf_iv_norm(
      xa_be_leaf_iv_smin(),
      xa_be_leaf_iv_smax(),
      int64_t{0},
      xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(va), (d - int64_t{1})),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// `(q-op . d)` when instruction `qdi` computes `q * d` (mod 2^64) for a constant d: `(l.mul q d)` (either order), or
/// the strength-reduced `(l.add (l.shl q k) q)` (d = 2^k + 1, either add order) or `(l.sub (l.shl q k) q)` (d = 2^k - 1).
/// Every matched product instruction must have one full-width `i64` destination (a narrow one would wrap).
[[nodiscard]] AlVal xa_be_leaf_iv_gm_qd(auto cfg, auto qdi) {
  const auto op = al_if(al_truthy(qdi), [&]() { return al_str(xa_air_inst_op(qdi)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(qdi), [&]() { return xa_air_inst_args(qdi); }, [&]() { return nullptr; });
  if (!(al_is_pair(as) && al_is_pair(al_tail(as)) && al_truthy(xa_be_leaf_iv_gm_i64_dst_p(qdi)))) {
    return nullptr;
  } else if (al_equal(op, "l.mul")) {
    if (al_truthy(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)))) {
      return al_cons(al_head(as), al_tail(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as))));
    } else if (al_truthy(xa_be_leaf_iv_immw(al_head(as)))) {
      return al_cons(al_nth(int64_t{1}, as), al_tail(xa_be_leaf_iv_immw(al_head(as))));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.sub")) {
    return xa_be_leaf_iv_gm_shq(cfg, al_head(as), al_nth(int64_t{1}, as), true);
  } else if (al_equal(op, "l.add")) {
    const auto r = xa_be_leaf_iv_gm_shq(cfg, al_head(as), al_nth(int64_t{1}, as), nullptr);
    if (al_truthy(r)) {
      return r;
    } else {
      return xa_be_leaf_iv_gm_shq(cfg, al_nth(int64_t{1}, as), al_head(as), nullptr);
    }
  } else {
    return nullptr;
  }
}

/// `(qop . 2^k -/+ 1)` when `sop` names `(l.shl q (imm k))` for the same SSA variable q as `qop` and 1 <= k <= 62.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_shq(auto cfg, auto sop, auto qop, auto sub_p) {
  const auto si = al_if((al_is_pair(sop) && al_eq(al_head(sop), al_sym("var"))), [&]() { return xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, sop)); }, [&]() { return nullptr; });
  const auto sas = [&]() -> AlVal {
    if (al_truthy(si) &&
      al_equal(al_str(xa_air_inst_op(si)), "l.shl") &&
      al_truthy(xa_be_leaf_iv_gm_i64_dst_p(si))) {
      return xa_air_inst_args(si);
    } else {
      return nullptr;
    }
  }();
  const auto k = al_if((al_is_pair(sas) && al_is_pair(al_tail(sas))), [&]() { return xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, sas)); }, [&]() { return nullptr; });
  if (al_truthy(k) &&
    (k >= int64_t{1}) &&
    (k <= int64_t{62}) &&
    al_is_pair(qop) &&
    al_eq(al_head(qop), al_sym("var")) &&
    al_is_pair(al_head(sas)) &&
    al_eq(al_head(al_head(sas)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, al_head(sas)), al_nth(int64_t{1}, qop))) {
    return al_cons(qop, al_if(al_truthy(sub_p), [&]() { return (xa_be_leaf_iv_pow2(k) - int64_t{1}); }, [&]() { return (xa_be_leaf_iv_pow2(k) + int64_t{1}); }));
  } else {
    return nullptr;
  }
}

/// True when instruction `i` has exactly one destination and its type is `i64`.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_i64_dst_p(auto i) {
  const auto ds = xa_air_inst_dsts(i);
  return (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"));
}

/// True when SSA name q computes exact `floor(x / d)` for every u64 word x <= xhi by either the simple
/// `(umulh x m) >> sh` or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence, every step `i64`.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_q_ok_p(auto cfg, auto q, auto xk, auto d, auto xhi) {
  const auto qi = xa_be_leaf_iv_def(cfg, q);
  const auto qop = al_if(al_truthy(qi), [&]() { return al_str(xa_air_inst_op(qi)); }, [&]() { return ""; });
  const auto qas = al_if(al_truthy(qi), [&]() { return xa_air_inst_args(qi); }, [&]() { return nullptr; });
  const auto sh = [&]() -> AlVal {
    if (al_equal(qop, "l.shr") &&
      al_is_pair(qas) &&
      al_is_pair(al_tail(qas)) &&
      al_is_pair(al_head(qas)) &&
      al_eq(al_head(al_head(qas)), al_sym("var"))) {
      return xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, qas));
    } else {
      return nullptr;
    }
  }();
  const auto sh_ok = al_or(al_is_null(sh), [&]() -> AlVal { return xa_be_leaf_iv_gm_i64_dst_p(qi); });
  const auto src = al_if((!al_is_null(sh)), [&]() { return al_nth(int64_t{1}, al_head(qas)); }, [&]() { return q; });
  const auto shn = al_if((!al_is_null(sh)), [&]() { return sh; }, [&]() { return int64_t{0}; });
  const auto m1 = xa_be_leaf_iv_gm_umulh(cfg, src, xk);
  const auto m2 = al_if(al_truthy(m1), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_gm_addsh(cfg, src, xk); });
  if (!al_truthy(sh_ok)) {
    return nullptr;
  } else if (!al_is_null(m1)) {
    return xa_be_leaf_iv_gm_ineq(m1, xa_be_leaf_iv_pow2(al_fx_add(int64_t{64}, shn)), d, xhi);
  } else if (!al_is_null(m2)) {
    return xa_be_leaf_iv_gm_ineq(
      (xa_be_leaf_iv_p64() + m2),
      xa_be_leaf_iv_pow2(al_fx_add(int64_t{65}, shn)),
      d,
      xhi
    );
  } else {
    return nullptr;
  }
}

/// Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`
/// with kmax = floor(min(xhi, 2^64 - 1) / d) for dividends x <= xhi (x = k*d + r, k <= kmax, r <= d - 1).
[[nodiscard]] AlVal xa_be_leaf_iv_gm_ineq(auto m, auto p, auto d, auto xhi) {
  const auto md = (m * d);
  const auto xm = al_if((al_is_int(xhi) && (xhi >= int64_t{0}) && (xhi < xa_be_leaf_iv_umax())), [&]() { return xhi; }, [&]() { return xa_be_leaf_iv_umax(); });
  return ((md >= p) && (((xa_be_leaf_iv_fdiv(xm, d) * (md - p)) + ((d - int64_t{1}) * m)) < p));
}

/// Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_umulh(auto cfg, auto src, auto xk) {
  const auto i = xa_be_leaf_iv_def(cfg, src);
  const auto as = [&]() -> AlVal {
    if (al_truthy(i) &&
      al_equal(al_str(xa_air_inst_op(i)), "l.umulh") &&
      al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i))) {
      return xa_air_inst_args(i);
    } else {
      return nullptr;
    }
  }();
  if (!(al_is_pair(as) && al_is_pair(al_tail(as)))) {
    return nullptr;
  } else if (al_is_pair(al_head(as)) &&
    al_eq(al_head(al_head(as)), al_sym("var")) &&
    al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(as))), xk) &&
    al_truthy(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)))) {
    return al_tail(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)));
  } else if (al_is_pair(al_nth(int64_t{1}, as)) &&
    al_eq(al_head(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_nth(int64_t{1}, as))), xk) &&
    al_truthy(xa_be_leaf_iv_immw(al_head(as)))) {
    return al_tail(xa_be_leaf_iv_immw(al_head(as)));
  } else {
    return nullptr;
  }
}

/// Match `src = (l.add t1 (l.shr (l.sub x t1) (i 1)))` (either add order) where `t1 = (l.umulh x m)`, returning m or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_gm_addsh(auto cfg, auto src, auto xk) {
  const auto i = xa_be_leaf_iv_def(cfg, src);
  const auto as = [&]() -> AlVal {
    if (al_truthy(i) &&
      al_equal(al_str(xa_air_inst_op(i)), "l.add") &&
      al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i))) {
      return xa_air_inst_args(i);
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_is_pair(al_head(as)) &&
    al_eq(al_head(al_head(as)), al_sym("var")) &&
    al_is_pair(al_nth(int64_t{1}, as)) &&
    al_eq(al_head(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto a = xa_be_leaf_iv_gm_addsh1(
      cfg,
      al_nth(int64_t{1}, al_head(as)),
      al_nth(int64_t{1}, al_nth(int64_t{1}, as)),
      xk
    );
    if (al_truthy(a)) {
      return a;
    } else {
      return xa_be_leaf_iv_gm_addsh1(
        cfg,
        al_nth(int64_t{1}, al_nth(int64_t{1}, as)),
        al_nth(int64_t{1}, al_head(as)),
        xk
      );
    }
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_gm_addsh1(auto cfg, auto t1, auto t3, auto xk) {
  const auto m = xa_be_leaf_iv_gm_umulh(cfg, t1, xk);
  const auto i3 = al_if(al_truthy(m), [&]() { return xa_be_leaf_iv_def(cfg, t3); }, [&]() { return nullptr; });
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(i3) &&
      al_equal(al_str(xa_air_inst_op(i3)), "l.shr") &&
      al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i3))) {
      return xa_air_inst_args(i3);
    } else {
      return nullptr;
    }
  }();
  const auto t2 = [&]() -> AlVal {
    if (al_is_pair(a3) &&
      al_is_pair(al_tail(a3)) &&
      al_is_pair(al_head(a3)) &&
      al_eq(al_head(al_head(a3)), al_sym("var")) &&
      al_equal(xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, a3)), int64_t{1})) {
      return al_nth(int64_t{1}, al_head(a3));
    } else {
      return nullptr;
    }
  }();
  const auto i2 = al_if(al_truthy(t2), [&]() { return xa_be_leaf_iv_def(cfg, t2); }, [&]() { return nullptr; });
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(i2) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.sub") &&
      al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i2))) {
      return xa_air_inst_args(i2);
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(a2) &&
    al_is_pair(al_tail(a2)) &&
    al_is_pair(al_head(a2)) &&
    al_eq(al_head(al_head(a2)), al_sym("var")) &&
    al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(a2))), xk) &&
    al_is_pair(al_nth(int64_t{1}, a2)) &&
    al_eq(al_head(al_nth(int64_t{1}, a2)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, a2)), t1)) {
    return m;
  } else {
    return nullptr;
  }
}

/// Unwrap single-source non-entry block parameters and `l.val.bits`/`h.refine` congruence (up to `fuel` hops).
[[nodiscard]] AlVal xa_be_leaf_iv_ssrc(auto cfg, auto nm, auto fuel) {
  const auto k = xa_be_leaf_iv_ckey(cfg, nm);
  if (fuel <= int64_t{0}) {
    return k;
  } else {
    const auto pb = al_get(cfg, "pblk");
    const auto b = al_if(al_has(pb, k), [&]() { return al_get(pb, k); }, [&]() { return nullptr; });
    if (al_is_null(b) || (b == int64_t{0})) {
      return k;
    } else {
      const auto ps = xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b));
      const auto j = xa_be_leaf_iv_pidx_name(ps, k, int64_t{0});
      const auto src = al_if(al_truthy(j), [&]() { return xa_be_leaf_iv_single_edge_var(xa_be_leaf_iv_preds(cfg, b), j, nullptr); }, [&]() { return nullptr; });
      if (al_truthy(src) && (!(al_equal(src, k)))) {
        return xa_be_leaf_iv_ssrc(cfg, src, al_fx_sub(fuel, int64_t{1}));
      } else {
        return k;
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_pidx_name(auto ps, auto nm, auto j) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return j;
  } else {
    return xa_be_leaf_iv_pidx_name(al_tail(ps), nm, al_fx_add(j, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_single_edge_var(auto pr, auto j, auto acc) {
  if (al_is_null(pr)) {
    return acc;
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(pr)));
    const auto vn = al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("var"))), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return nullptr; });
    if (al_truthy(vn) && (al_is_null(acc) || al_equal(vn, acc))) {
      return xa_be_leaf_iv_single_edge_var(al_tail(pr), j, vn);
    } else {
      return nullptr;
    }
  }
}

/// Non-negative mask remainder `x - (x & m)` when `lo(x) >= 0`: since `0 <= (x & m) <= x` for every 64-bit mask `m`,
/// `0 <= x - (x & m) <= x` (preserving `Z` when `x` and `m` preserve low 3 zero bits, and capping `hi <= (-m) - 1`
/// when `m < 0` is `-2^k`, e.g. `m = -8` or `m = -64`). Follows single-source block parameters and `l.fix.word`.
[[nodiscard]] AlVal xa_be_leaf_iv_mask_rem(auto cfg, auto oa, auto ob, auto va) {
  if (!((xa_be_leaf_iv_lo(va) >= int64_t{0}) &&
    al_is_pair(oa) &&
    al_eq(al_head(oa), al_sym("var")) &&
    al_is_pair(ob) &&
    al_eq(al_head(ob), al_sym("var")))) {
    return nullptr;
  } else {
    const auto xk = xa_be_leaf_iv_ssrc(cfg, al_nth(int64_t{1}, oa), int64_t{8});
    const auto bk0 = xa_be_leaf_iv_ssrc(cfg, al_nth(int64_t{1}, ob), int64_t{8});
    const auto bi0 = xa_be_leaf_iv_def(cfg, bk0);
    const auto fw_p = al_and(
      bi0,
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_inst_op(bi0)), "l.fix.word"),
          [&]() -> AlVal {
            return xa_be_leaf_iv_a0var(bi0);
          }
        );
      }
    );
    const auto bk = al_if(al_truthy(fw_p), [&]() { return xa_be_leaf_iv_ssrc(cfg, xa_be_leaf_iv_a0var(bi0), int64_t{4}); }, [&]() { return bk0; });
    const auto bi = xa_be_leaf_iv_def(cfg, bk);
    const auto bas = al_if((al_truthy(bi) && al_equal(al_str(xa_air_inst_op(bi)), "l.and")), [&]() { return xa_air_inst_args(bi); }, [&]() { return nullptr; });
    const auto mw0 = [&]() -> AlVal {
      if (al_is_pair(bas) && al_is_pair(al_tail(bas))) {
        if (al_is_pair(al_head(bas)) &&
          al_eq(al_head(al_head(bas)), al_sym("var")) &&
          al_equal(xa_be_leaf_iv_ssrc(cfg, al_nth(int64_t{1}, al_head(bas)), int64_t{8}), xk) &&
          al_truthy(xa_be_leaf_iv_immw(al_nth(int64_t{1}, bas)))) {
          return al_head(xa_be_leaf_iv_immw(al_nth(int64_t{1}, bas)));
        } else if (al_is_pair(al_nth(int64_t{1}, bas)) &&
          al_eq(al_head(al_nth(int64_t{1}, bas)), al_sym("var")) &&
          al_equal(xa_be_leaf_iv_ssrc(cfg, al_nth(int64_t{1}, al_nth(int64_t{1}, bas)), int64_t{8}), xk) &&
          al_truthy(xa_be_leaf_iv_immw(al_head(bas)))) {
          return al_head(xa_be_leaf_iv_immw(al_head(bas)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto mw = [&]() -> AlVal {
      if (al_is_null(mw0)) {
        return nullptr;
      } else if (al_truthy(fw_p)) {
        return xa_be_leaf_iv_floor8(mw0);
      } else {
        return mw0;
      }
    }();
    if (al_is_null(mw)) {
      return nullptr;
    } else {
      const auto neg_p = ((mw < int64_t{0}) && (mw > xa_be_leaf_iv_smin()));
      const auto p = al_if(al_truthy(neg_p), [&]() { return (int64_t{0} - mw); }, [&]() { return int64_t{0}; });
      const auto pow2_p = al_and(
        neg_p,
        [&]() -> AlVal {
          return ((p > int64_t{0}) && (xa_be_leaf_iv_bcm((p - int64_t{1}), int64_t{0}) == (p - int64_t{1})));
        }
      );
      const auto hi = al_if(al_truthy(pow2_p), [&]() { return xa_be_leaf_iv_min(xa_be_leaf_iv_hi(va), (p - int64_t{1})); }, [&]() { return xa_be_leaf_iv_hi(va); });
      return xa_be_leaf_iv_sv(
        true,
        int64_t{0},
        hi,
        al_and(
          xa_be_leaf_iv_z(va),
          [&]() -> AlVal {
            return (al_mod(mw, int64_t{8}) == int64_t{0});
          }
        )
      );
    }
  }
}

/// Binary-search midpoint convexity bound for `a + ((b - a) >>_arith k)`, `a + (((b - a) >>_arith k) & -8)`, or
/// `a + (((b - a) >>_arith k0) << 3)` (either operand order, `1 <= k <= 63`, `k0 > 3`): when `b - a` cannot overflow
/// signed 64-bit, the result stays within `[min(lo(a), lo(b)), max(hi(a), hi(b) - step)]` where `step = 8` for masked
/// or `<< 3` tag-0 words (`Z(a) && Z(b)`) and `1` otherwise (proven for both `a < b` and `a >= b`). Returns AV or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_mid(auto st, auto env, auto cfg, auto oa, auto ob) {
  const auto r = xa_be_leaf_iv_mid1(st, env, cfg, oa, ob);
  if (al_truthy(r)) {
    return r;
  } else {
    return xa_be_leaf_iv_mid1(st, env, cfg, ob, oa);
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_mid1(auto st, auto env, auto cfg, auto oa, auto om) {
  if (!(al_is_pair(oa) &&
    al_eq(al_head(oa), al_sym("var")) &&
    al_is_pair(om) &&
    al_eq(al_head(om), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ak = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, oa));
    const auto mi = xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, om));
    const auto mop = al_if(al_truthy(mi), [&]() { return al_str(xa_air_inst_op(mi)); }, [&]() { return ""; });
    const auto mas = al_if(al_truthy(mi), [&]() { return xa_air_inst_args(mi); }, [&]() { return nullptr; });
    const auto m8_p = al_and(
      al_equal(mop, "l.and"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(mas),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(mas)),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    al_is_pair(al_head(mas)),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(al_head(mas)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_leaf_iv_immw(al_nth(int64_t{1}, mas)),
                            [&]() -> AlVal {
                              return (al_head(xa_be_leaf_iv_immw(al_nth(int64_t{1}, mas))) == int64_t{-8});
                            }
                          );
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_nth(int64_t{1}, mas)),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(al_head(al_nth(int64_t{1}, mas)), al_sym("var")),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_leaf_iv_immw(al_head(mas)),
                              [&]() -> AlVal {
                                return (al_head(xa_be_leaf_iv_immw(al_head(mas))) == int64_t{-8});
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
    const auto sh_s = [&]() -> AlVal {
      if (al_equal(mop, "l.shl") &&
        al_is_pair(mas) &&
        al_is_pair(al_tail(mas)) &&
        al_is_pair(al_head(mas)) &&
        al_eq(al_head(al_head(mas)), al_sym("var"))) {
        return xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, mas));
      } else {
        return nullptr;
      }
    }();
    const auto sh_p = al_and(sh_s, [&]() -> AlVal { return ((sh_s >= int64_t{1}) && (sh_s <= int64_t{62})); });
    const auto hn = [&]() -> AlVal {
      if (al_truthy(m8_p)) {
        if (al_is_pair(al_head(mas)) && al_eq(al_head(al_head(mas)), al_sym("var"))) {
          return al_nth(int64_t{1}, al_head(mas));
        } else {
          return al_nth(int64_t{1}, al_nth(int64_t{1}, mas));
        }
      } else if (al_truthy(sh_p)) {
        return al_nth(int64_t{1}, al_head(mas));
      } else {
        return al_nth(int64_t{1}, om);
      }
    }();
    const auto hi = xa_be_leaf_iv_def(cfg, hn);
    const auto has = al_if((al_truthy(hi) && al_equal(al_str(xa_air_inst_op(hi)), "l.sar")), [&]() { return xa_air_inst_args(hi); }, [&]() { return nullptr; });
    const auto k0 = [&]() -> AlVal {
      if (al_is_pair(has) &&
        al_is_pair(al_tail(has)) &&
        al_is_pair(al_head(has)) &&
        al_eq(al_head(al_head(has)), al_sym("var"))) {
        return xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, has));
      } else {
        return nullptr;
      }
    }();
    const auto k = [&]() -> AlVal {
      if (al_is_null(k0)) {
        return nullptr;
      } else if (al_truthy(sh_p)) {
        if (k0 > sh_s) {
          return al_fx_sub(k0, sh_s);
        } else {
          return nullptr;
        }
      } else {
        return k0;
      }
    }();
    const auto align8_p = al_or(
      m8_p,
      [&]() -> AlVal {
        return al_and(sh_p, [&]() -> AlVal { return (sh_s == int64_t{3}); });
      }
    );
    const auto di = al_if((al_truthy(k) && (k >= int64_t{1}) && (k <= int64_t{63})), [&]() { return xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, al_head(has))); }, [&]() { return nullptr; });
    const auto das = al_if((al_truthy(di) && al_equal(al_str(xa_air_inst_op(di)), "l.sub")), [&]() { return xa_air_inst_args(di); }, [&]() { return nullptr; });
    if (al_is_pair(das) &&
      al_is_pair(al_tail(das)) &&
      al_is_pair(al_nth(int64_t{1}, das)) &&
      al_eq(al_head(al_nth(int64_t{1}, das)), al_sym("var")) &&
      al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_nth(int64_t{1}, das))), ak)) {
      const auto va = xa_be_leaf_iv_opv_env(st, env, oa);
      const auto vb = xa_be_leaf_iv_opv_env(st, env, al_head(das));
      if (al_eq(va, al_sym("bot")) || al_eq(vb, al_sym("bot"))) {
        return nullptr;
      } else {
        const auto alo = xa_be_leaf_iv_lo(va);
        const auto ahi = xa_be_leaf_iv_hi(va);
        const auto blo = xa_be_leaf_iv_lo(vb);
        const auto bhi = xa_be_leaf_iv_hi(vb);
        const auto za = xa_be_leaf_iv_z(va);
        const auto zb = xa_be_leaf_iv_z(vb);
        const auto no_ovf = (((bhi - alo) <= xa_be_leaf_iv_smax()) && ((blo - ahi) >= xa_be_leaf_iv_smin()));
        if (!al_truthy(no_ovf)) {
          return nullptr;
        } else if (al_truthy(align8_p) && al_truthy(za) && al_truthy(zb)) {
          return xa_be_leaf_iv_sv(
            true,
            xa_be_leaf_iv_min(alo, blo),
            xa_be_leaf_iv_max(ahi, (bhi - int64_t{8})),
            true
          );
        } else if (!(al_truthy(m8_p) || al_truthy(sh_p))) {
          return xa_be_leaf_iv_sv(
            true,
            xa_be_leaf_iv_min(alo, blo),
            xa_be_leaf_iv_max(ahi, (bhi - int64_t{1})),
            nullptr
          );
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Word AV of an `h.const`: an in-range `val` fixnum is the word `8n` (Z), out-of-range `imm-i` is top (a BigInt),
/// `imm-nil` is the word 7, `imm-t` is the symbolic `sym-t` (top, Z false); an `i64` immediate is its word.
[[nodiscard]] AlVal xa_be_leaf_iv_hconst(auto o, auto dty) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_equal(dty, "val")) {
    if (al_truthy(xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, o)))) {
      return xa_be_leaf_iv_const((int64_t{8} * al_nth(int64_t{1}, o)));
    } else {
      return xa_be_leaf_iv_top();
    }
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return xa_be_leaf_iv_const(al_nth(int64_t{1}, o));
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-nil"))) {
    return xa_be_leaf_iv_const(int64_t{7});
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// Proven b1 constant of operand o ('true / 'false / nil).
[[nodiscard]] AlVal xa_be_leaf_iv_b1_of(auto st, auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    const auto m = al_get(st, "bc");
    if (al_has(m, al_nth(int64_t{1}, o))) {
      return al_get(m, al_nth(int64_t{1}, o));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Branch facts of block p: `(decision rf-true rf-false)`; decision 'true / 'false / nil, each rf a refinement map
/// or 'bot. Rule (f) zero-trip continuation edges are 'bot and their continuation facts are met into their slot.
[[nodiscard]] AlVal xa_be_leaf_iv_br_info(auto st, auto p) {
  const auto cfg = al_get(st, "cfg");
  const auto tm = xa_air_blk_term(xa_air_v_blk_at(al_get(cfg, "blks"), p));
  const auto ta = xa_air_term_args(tm);
  const auto cv = [&]() -> AlVal {
    if (al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_is_pair(ta) &&
      al_is_pair(al_head(ta)) &&
      al_eq(al_head(al_head(ta)), al_sym("var"))) {
      return al_nth(int64_t{1}, al_head(ta));
    } else {
      return nullptr;
    }
  }();
  const auto ins = al_if(al_truthy(cv), [&]() { return xa_be_leaf_iv_def(cfg, cv); }, [&]() { return nullptr; });
  const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(ins), [&]() { return xa_be_leaf_iv_vargs(ins); }, [&]() { return nullptr; });
  const auto cmp_p = al_and(
    ins,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_iv_cmp_op_p(op),
        [&]() -> AlVal {
          return (al_is_pair(as) &&
            al_is_pair(al_tail(as)) &&
            al_equal(xa_be_leaf_iv_oty(cfg, al_head(as)), "i64") &&
            al_equal(xa_be_leaf_iv_oty(cfg, al_nth(int64_t{1}, as)), "i64"));
        }
      );
    }
  );
  const auto env = xa_be_leaf_iv_env(st, p);
  const auto xv = al_if(al_truthy(cmp_p), [&]() { return xa_be_leaf_iv_opv_env(st, env, al_head(as)); }, [&]() { return nullptr; });
  const auto yv = al_if(al_truthy(cmp_p), [&]() { return xa_be_leaf_iv_opv_env(st, env, al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
  const auto rt = al_if(al_truthy(cmp_p), [&]() { return xa_be_leaf_iv_rf_map(st, env, cfg, as, xa_be_leaf_iv_refine(op, xv, yv, true)); }, [&]() { return AlMap{}; });
  const auto rf = al_if(al_truthy(cmp_p), [&]() { return xa_be_leaf_iv_rf_map(st, env, cfg, as, xa_be_leaf_iv_refine(op, xv, yv, nullptr)); }, [&]() { return AlMap{}; });
  const auto b1 = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_b1_of(st, al_head(ta)); });
  const auto d0 = [&]() -> AlVal {
    if (al_is_null(cv)) {
      return nullptr;
    } else if (al_eq(rt, al_sym("bot"))) {
      return al_sym("false");
    } else if (al_eq(rf, al_sym("bot"))) {
      return al_sym("true");
    } else {
      return b1;
    }
  }();
  const auto ef = al_get(st, "ef");
  const auto e1 = al_if(al_has(ef, al_cat(al_str(p), ":1")), [&]() { return al_get(ef, al_cat(al_str(p), ":1")); }, [&]() { return nullptr; });
  const auto e2 = al_if(al_has(ef, al_cat(al_str(p), ":2")), [&]() { return al_get(ef, al_cat(al_str(p), ":2")); }, [&]() { return nullptr; });
  const auto rt1 = [&]() -> AlVal {
    if (al_eq(d0, al_sym("false"))) {
      return al_sym("bot");
    } else if (al_is_null(e1)) {
      return rt;
    } else {
      return xa_be_leaf_iv_env_merge(rt, e1);
    }
  }();
  const auto rf1 = [&]() -> AlVal {
    if (al_eq(d0, al_sym("true"))) {
      return al_sym("bot");
    } else if (al_is_null(e2)) {
      return rf;
    } else {
      return xa_be_leaf_iv_env_merge(rf, e2);
    }
  }();
  return al_list(
    [&]() -> AlVal {
      if (al_eq(rt1, al_sym("bot"))) {
        if (al_eq(rf1, al_sym("bot"))) {
          return d0;
        } else {
          return al_sym("false");
        }
      } else if (al_eq(rf1, al_sym("bot"))) {
        return al_sym("true");
      } else {
        return d0;
      }
    }(),
    rt1,
    rf1
  );
}

/// Add `(ckey o) -> av` to refinement map `m`; when `o = (var vn)` is `(l.sar|l.shr (var w) (i 3))` with `Z(w) = true`
/// under `(st, env)`, also back-propagate the exact 8x word bounds onto `ckey(w)`.
[[nodiscard]] AlVal xa_be_leaf_iv_rf_add(auto st, auto env, auto cfg, auto m, auto o, auto av) {
  if (al_eq(m, al_sym("bot")) || al_eq(av, al_sym("bot"))) {
    return al_sym("bot");
  } else if (!(al_is_pair(o) && al_eq(al_head(o), al_sym("var")))) {
    return m;
  } else {
    const auto vn = al_nth(int64_t{1}, o);
    const auto k = xa_be_leaf_iv_ckey(cfg, vn);
    const auto m1 = xa_be_leaf_iv_env_add(m, k, av);
    if (al_eq(al_get(m1, k), al_sym("bot"))) {
      return al_sym("bot");
    } else {
      const auto sr = xa_be_leaf_iv_sar3_src(cfg, vn, int64_t{4});
      const auto op = al_if(al_truthy(sr), [&]() { return al_head(sr); }, [&]() { return ""; });
      const auto wop = al_if(al_truthy(sr), [&]() { return al_tail(sr); }, [&]() { return nullptr; });
      const auto wv = al_if(al_truthy(wop), [&]() { return xa_be_leaf_iv_opv_env(st, env, wop); }, [&]() { return nullptr; });
      if (al_is_vec(wv) && al_truthy(xa_be_leaf_iv_z(wv))) {
        const auto wav = [&]() -> AlVal {
          if (al_equal(op, "l.sar")) {
            return xa_be_leaf_iv_norm(
              (int64_t{8} * xa_be_leaf_iv_lo(av)),
              (int64_t{8} * xa_be_leaf_iv_hi(av)),
              int64_t{0},
              xa_be_leaf_iv_umax(),
              true
            );
          } else {
            return xa_be_leaf_iv_norm(
              xa_be_leaf_iv_smin(),
              xa_be_leaf_iv_smax(),
              (int64_t{8} * xa_be_leaf_iv_ulo(av)),
              (int64_t{8} * xa_be_leaf_iv_uhi(av)),
              true
            );
          }
        }();
        const auto wk = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, wop));
        const auto m2 = al_if(al_eq(wav, al_sym("bot")), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_env_add(m1, wk, wav); });
        if (al_eq(m2, al_sym("bot")) || al_eq(al_get(m2, wk), al_sym("bot"))) {
          return al_sym("bot");
        } else {
          return m2;
        }
      } else {
        return m1;
      }
    }
  }
}

/// Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty).
[[nodiscard]] AlVal xa_be_leaf_iv_rf_map(auto st, auto env, auto cfg, auto as, auto pr) {
  if (al_eq(pr, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_null(pr)) {
    return AlMap{};
  } else {
    return xa_be_leaf_iv_rf_add(
      st,
      env,
      cfg,
      xa_be_leaf_iv_rf_add(st, env, cfg, AlMap{}, al_head(as), al_head(pr)),
      al_nth(int64_t{1}, as),
      al_tail(pr)
    );
  }
}

/// Refinement map of edge (p, slot), or 'bot when p is unreached or the edge is proven never taken.
[[nodiscard]] AlVal xa_be_leaf_iv_edge_rf(auto st, auto p, auto slot) {
  if (!(al_has(al_get(st, "reach"), p))) {
    return al_sym("bot");
  } else if ((slot == int64_t{1}) || (slot == int64_t{2})) {
    const auto bi = xa_be_leaf_iv_br_info(st, p);
    if (slot == int64_t{1}) {
      return al_nth(int64_t{1}, bi);
    } else {
      return al_nth(int64_t{2}, bi);
    }
  } else {
    return AlMap{};
  }
}

/// Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement, then
/// closed under p's checked `n > 0 => ptr >= 8` implications).
[[nodiscard]] AlVal xa_be_leaf_iv_edge_env(auto st, auto p, auto slot) {
  const auto e0 = xa_be_leaf_iv_env_merge(xa_be_leaf_iv_env(st, p), xa_be_leaf_iv_edge_rf(st, p, slot));
  if (al_eq(e0, al_sym("bot"))) {
    return al_sym("bot");
  } else {
    return xa_be_leaf_iv_apply_imp(st, p, e0);
  }
}

/// Checked `n > 0 => p >= 8` implication map stored at block b (`n-ckey -> list of p-ckeys`).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_of(auto st, auto b) {
  const auto m = al_get(st, "imp");
  if (al_truthy(m) && al_has(m, b)) {
    return al_get(m, b);
  } else {
    return AlMap{};
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_has_p(auto im, auto n, auto pk) {
  return al_and(al_has(im, n), [&]() -> AlVal { return xa_be_x64_leaf_in_p(pk, al_get(im, n)); });
}

/// Modus ponens on edge env e0 at block p's exit using p's checked live-in implications `im`: tightens `pk` to
/// `lo >= 8` whenever `lo(n) > 0` directly for `n` in `im`, or when a refined key `rk` in `e0` with `lo(rk) > 0`
/// reaches a live-in parent `n` in `im` along a current-iteration non-negative sub-count chain.
[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp(auto st, auto p, auto e0) {
  const auto im = xa_be_leaf_iv_imp_of(st, p);
  if (al_len(im) == int64_t{0}) {
    return e0;
  } else {
    const auto e1 = xa_be_leaf_iv_apply_imp_ks(st, im, al_map_keys(im), e0);
    if (al_eq(e1, al_sym("bot"))) {
      return al_sym("bot");
    } else {
      const auto cfg = al_get(st, "cfg");
      const auto pm = xa_be_leaf_iv_imp_pidx(
        cfg,
        xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), p)),
        int64_t{0},
        AlMap{}
      );
      return xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, al_map_keys(e1), e1);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_ks(auto st, auto im, auto ks, auto e0) {
  if (al_is_null(ks) || al_eq(e0, al_sym("bot"))) {
    return e0;
  } else {
    const auto av = xa_be_leaf_iv_opv_env(st, e0, al_list(al_sym("var"), al_head(ks)));
    if (al_eq(av, al_sym("bot"))) {
      return al_sym("bot");
    } else if (xa_be_leaf_iv_lo(av) > int64_t{0}) {
      return xa_be_leaf_iv_apply_imp_ks(
        st,
        im,
        al_tail(ks),
        xa_be_leaf_iv_apply_imp_ps(st, al_get(im, al_head(ks)), e0)
      );
    } else {
      return xa_be_leaf_iv_apply_imp_ks(st, im, al_tail(ks), e0);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_e0(auto cfg, auto st, auto p, auto pm, auto im, auto rks, auto e0) {
  if (al_is_null(rks) || al_eq(e0, al_sym("bot"))) {
    return e0;
  } else {
    const auto av = al_if(al_has(im, al_head(rks)), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_opv_env(st, e0, al_list(al_sym("var"), al_head(rks))); });
    if (al_eq(av, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_truthy(av) && (xa_be_leaf_iv_lo(av) > int64_t{0})) {
      const auto par = xa_be_leaf_iv_imp_chain_parent(cfg, st, p, pm, e0, im, al_head(rks), int64_t{4});
      return xa_be_leaf_iv_apply_imp_e0(
        cfg,
        st,
        p,
        pm,
        im,
        al_tail(rks),
        al_if(al_truthy(par), [&]() { return xa_be_leaf_iv_apply_imp_ps(st, al_get(im, par), e0); }, [&]() { return e0; })
      );
    } else {
      return xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, al_tail(rks), e0);
    }
  }
}

/// Find a live-in parent key `n` in `im` implied by `nk > 0` at block `p`'s exit under `e0`, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_imp_chain_parent(auto cfg, auto st, auto p, auto pm, auto e0, auto im, auto nk, auto fuel) {
  if (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, p, pm, nk)) && al_has(im, nk)) {
    return nk;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto db = xa_be_leaf_iv_def_blk(cfg, nk);
    if ((db >= int64_t{0}) && al_truthy(xa_be_leaf_iv_dom_p(al_get(st, "idom"), db, p))) {
      const auto par = xa_be_leaf_iv_imp_sub_src(cfg, st, e0, nk);
      if (al_truthy(par) && (!(al_equal(par, nk)))) {
        return xa_be_leaf_iv_imp_chain_parent(cfg, st, p, pm, e0, im, par, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_apply_imp_ps(auto st, auto pks, auto e0) {
  if (al_is_null(pks) || al_eq(e0, al_sym("bot"))) {
    return e0;
  } else {
    const auto pk = al_head(pks);
    const auto av = xa_be_leaf_iv_opv_env(st, e0, al_list(al_sym("var"), pk));
    const auto nv = [&]() -> AlVal {
      if (al_eq(av, al_sym("bot"))) {
        return al_sym("bot");
      } else if (xa_be_leaf_iv_lo(av) >= int64_t{8}) {
        return av;
      } else {
        return xa_be_leaf_iv_cs(av, nullptr, int64_t{8}, xa_be_leaf_iv_smax());
      }
    }();
    if (al_eq(nv, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_truthy(xa_be_leaf_iv_eqv(nv, av))) {
      return xa_be_leaf_iv_apply_imp_ps(st, al_tail(pks), e0);
    } else {
      return xa_be_leaf_iv_apply_imp_ps(st, al_tail(pks), xa_be_leaf_iv_env_add(e0, pk, nv));
    }
  }
}

/// Candidate `tagged-56-ptr` pointer keys (entry `c-ptr` params plus pass-through block params receiving them).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_seed_ps(auto cfg, auto seeds) {
  const auto p0 = xa_be_leaf_iv_imp_entry_ps(
    cfg,
    xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), int64_t{0})),
    seeds,
    nullptr
  );
  if (al_is_null(p0)) {
    return nullptr;
  } else {
    return xa_be_leaf_iv_imp_grow_ps(cfg, p0, int64_t{8});
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_entry_ps(auto cfg, auto ps, auto seeds, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto sv = al_if(al_has(seeds, pn), [&]() { return al_get(seeds, pn); }, [&]() { return nullptr; });
    const auto ptr_p = al_and(
      sv,
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_z(sv),
          [&]() -> AlVal {
            return ((xa_be_leaf_iv_lo(sv) == int64_t{0}) &&
              (xa_be_leaf_iv_hi(sv) == int64_t{576460752303423480LL}));
          }
        );
      }
    );
    return xa_be_leaf_iv_imp_entry_ps(
      cfg,
      al_tail(ps),
      seeds,
      al_if(al_truthy(ptr_p), [&]() { return al_cons(xa_be_leaf_iv_ckey(cfg, pn), acc); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ps(auto cfg, auto ks, auto fuel) {
  if ((fuel <= int64_t{0}) || (xa_list_len(ks) >= int64_t{12})) {
    return ks;
  } else {
    const auto ks1 = xa_be_leaf_iv_imp_grow_blks(cfg, int64_t{1}, al_get(cfg, "nb"), ks, true);
    if (xa_list_len(ks1) == xa_list_len(ks)) {
      return ks;
    } else {
      return xa_be_leaf_iv_imp_grow_ps(cfg, ks1, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_blks(auto cfg, auto b, auto nb, auto ks, auto strict_p) {
  if ((b >= nb) || (xa_list_len(ks) >= (al_truthy(strict_p) ? int64_t{12} : int64_t{24}))) {
    return ks;
  } else {
    const auto ps = xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b));
    const auto pr = xa_be_leaf_iv_preds(cfg, b);
    return xa_be_leaf_iv_imp_grow_blks(
      cfg,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_leaf_iv_imp_grow_ps1(cfg, ps, int64_t{0}, pr, ks, strict_p),
      strict_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ps1(auto cfg, auto ps, auto j, auto pr, auto ks, auto strict_p) {
  if (al_is_null(ps) || (xa_list_len(ks) >= (al_truthy(strict_p) ? int64_t{12} : int64_t{24}))) {
    return ks;
  } else {
    const auto k = xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(al_head(ps)));
    const auto add_p = al_and(
      al_is_pair(pr),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_be_x64_leaf_in_p(k, ks)))),
          [&]() -> AlVal {
            return xa_be_leaf_iv_imp_args_in_p(cfg, pr, j, ks, strict_p, nullptr);
          }
        );
      }
    );
    return xa_be_leaf_iv_imp_grow_ps1(
      cfg,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      pr,
      al_if(al_truthy(add_p), [&]() { return al_cons(k, ks); }, [&]() { return ks; }),
      strict_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_args_in_p(auto cfg, auto pr, auto j, auto ks, auto strict_p, auto hit) {
  if (al_is_null(pr)) {
    return hit;
  } else {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(pr)));
    const auto vn = al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("var"))), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return nullptr; });
    const auto ak = al_if(al_truthy(vn), [&]() { return xa_be_leaf_iv_ckey(cfg, vn); }, [&]() { return nullptr; });
    const auto c0 = al_and(
      (!al_truthy(strict_p)),
      [&]() -> AlVal {
        return al_and(
          vn,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto di = xa_be_leaf_iv_def(cfg, vn);
              return al_and(
                di,
                [&]() -> AlVal {
                  return (al_equal(al_str(xa_air_inst_op(di)), "h.const") &&
                    al_is_pair(al_head(xa_air_inst_args(di))) &&
                    al_eq(al_head(al_head(xa_air_inst_args(di))), al_sym("imm-i")) &&
                    (al_nth(int64_t{1}, al_head(xa_air_inst_args(di))) == int64_t{0}));
                }
              );
            }();
          }
        );
      }
    );
    if (al_truthy(ak) && al_truthy(xa_be_x64_leaf_in_p(ak, ks))) {
      return xa_be_leaf_iv_imp_args_in_p(cfg, al_tail(pr), j, ks, strict_p, true);
    } else if (al_truthy(c0)) {
      return xa_be_leaf_iv_imp_args_in_p(cfg, al_tail(pr), j, ks, strict_p, hit);
    } else {
      return nullptr;
    }
  }
}

/// Candidate length/count keys tested in `br` compares (plus pass-through copies, capped at 32).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_seed_ns(auto cfg, auto pks) {
  if (al_is_null(pks)) {
    return nullptr;
  } else {
    const auto n0 = xa_be_leaf_iv_imp_br_ns(cfg, int64_t{0}, al_get(cfg, "nb"), pks, nullptr);
    if (al_is_null(n0)) {
      return nullptr;
    } else {
      return xa_be_leaf_iv_imp_grow_ns(cfg, n0, int64_t{8});
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_br_add(auto cfg, auto o, auto pks, auto acc) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var")) && (xa_list_len(acc) < int64_t{24})) {
    const auto k = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, o));
    if ((!(al_truthy(xa_be_x64_leaf_in_p(k, pks)))) && (!(al_truthy(xa_be_x64_leaf_in_p(k, acc))))) {
      return al_cons(k, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_br_ns(auto cfg, auto b, auto nb, auto pks, auto acc) {
  if ((b >= nb) || (xa_list_len(acc) >= int64_t{24})) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(al_get(cfg, "blks"), b));
    const auto ta = xa_air_term_args(tm);
    const auto cv = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_term_op(tm)), "br") &&
        al_is_pair(ta) &&
        al_is_pair(al_head(ta)) &&
        al_eq(al_head(al_head(ta)), al_sym("var"))) {
        return al_nth(int64_t{1}, al_head(ta));
      } else {
        return nullptr;
      }
    }();
    const auto ins = al_if(al_truthy(cv), [&]() { return xa_be_leaf_iv_def(cfg, cv); }, [&]() { return nullptr; });
    const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
    const auto as = al_if(al_truthy(ins), [&]() { return xa_be_leaf_iv_vargs(ins); }, [&]() { return nullptr; });
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(xa_be_leaf_iv_cmp_op_p(op)) && al_is_pair(as) && al_is_pair(al_tail(as))) {
        return xa_be_leaf_iv_imp_br_add(
          cfg,
          al_nth(int64_t{1}, as),
          pks,
          xa_be_leaf_iv_imp_br_add(cfg, al_head(as), pks, acc)
        );
      } else {
        return acc;
      }
    }();
    return xa_be_leaf_iv_imp_br_ns(cfg, al_fx_add(b, int64_t{1}), nb, pks, acc1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_grow_ns(auto cfg, auto ks, auto fuel) {
  if ((fuel <= int64_t{0}) || (xa_list_len(ks) >= int64_t{32})) {
    return ks;
  } else {
    const auto ks1 = xa_be_leaf_iv_imp_grow_blks(cfg, int64_t{1}, al_get(cfg, "nb"), ks, nullptr);
    if (xa_list_len(ks1) == xa_list_len(ks)) {
      return ks;
    } else {
      return xa_be_leaf_iv_imp_grow_ns(cfg, ks1, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// True when AV `av` is non-bot with non-negative signed lower bound `lo(av) >= 0`.
[[nodiscard]] AlVal xa_be_leaf_iv_nonneg_p(auto av) {
  return ((!(al_eq(av, al_sym("bot")))) && (xa_be_leaf_iv_lo(av) >= int64_t{0}));
}

/// Parent key `x` of non-negative sub-count `nm` (`y > 0 => x > 0`): `l.and x imm`, `l.sub x (imm >= 0)`,
/// `l.shr`/`l.sar x imm`, `l.fix.word x` (Z), or non-wrapping `l.shl x imm` when `lo(x) >= 0` in `eenv`.
[[nodiscard]] AlVal xa_be_leaf_iv_imp_sub_src(auto cfg, auto st, auto eenv, auto nm) {
  const auto ins = xa_be_leaf_iv_def(cfg, nm);
  const auto op = al_if(al_truthy(ins), [&]() { return al_str(xa_air_inst_op(ins)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(ins), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  const auto a0 = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
  const auto xk = [&]() -> AlVal {
    if (al_equal(op, "l.fix.word") && al_is_pair(a0) && al_eq(al_head(a0), al_sym("var"))) {
      const auto av = xa_be_leaf_iv_opv_env(st, eenv, a0);
      if (al_truthy(xa_be_leaf_iv_nonneg_p(av)) && al_truthy(xa_be_leaf_iv_z(av))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.and") &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("var")) &&
      al_truthy(xa_be_leaf_iv_immw(a1))) {
      if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.and") &&
      al_is_pair(a1) &&
      al_eq(al_head(a1), al_sym("var")) &&
      al_truthy(xa_be_leaf_iv_immw(a0))) {
      if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a1)))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a1));
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.sub") &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("var")) &&
      al_truthy(xa_be_leaf_iv_immw(a1)) &&
      (al_head(xa_be_leaf_iv_immw(a1)) >= int64_t{0})) {
      if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.sub") &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("var")) &&
      al_is_pair(a1) &&
      al_eq(al_head(a1), al_sym("var"))) {
      if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0))) &&
        al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a1)))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else if ((al_equal(op, "l.shr") || al_equal(op, "l.sar")) &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("var")) &&
      al_truthy(xa_be_leaf_iv_shcnt(a1))) {
      if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.shl") &&
      al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("var")) &&
      al_truthy(xa_be_leaf_iv_shcnt(a1))) {
      const auto av = xa_be_leaf_iv_opv_env(st, eenv, a0);
      const auto p2 = xa_be_leaf_iv_pow2(xa_be_leaf_iv_shcnt(a1));
      if (al_truthy(xa_be_leaf_iv_nonneg_p(av)) &&
        ((xa_be_leaf_iv_hi(av) * p2) <= xa_be_leaf_iv_smax())) {
        return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, a0));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  return xk;
}

/// True when canonical key k is live-in at block b: either a block parameter of b (in pm) or defined in a block
/// that strictly dominates b (never defined in b's own body or reaching b only around a backedge).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_live_in_p(auto st, auto b, auto pm, auto k) {
  return al_or(
    al_has(pm, k),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto db = xa_be_leaf_iv_def_blk(al_get(st, "cfg"), k);
        return al_and(
          (db >= int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (!(db == b)),
              [&]() -> AlVal {
                return xa_be_leaf_iv_dom_p(al_get(st, "idom"), db, b);
              }
            );
          }
        );
      }();
    }
  );
}

/// Follow derived non-negative sub-count parents from nk at src's exit; matches `im` (which describes src's entry)
/// ONLY when both the matched count key and pointer key pk are live-in at src.
[[nodiscard]] AlVal xa_be_leaf_iv_imp_chain_has_p(auto cfg, auto st, auto src, auto src_pm, auto eenv, auto im, auto nk, auto pk, auto fuel) {
  if (!(al_truthy(xa_be_leaf_iv_imp_live_in_p(st, src, src_pm, pk)))) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, src, src_pm, nk)) &&
    al_truthy(xa_be_leaf_iv_imp_has_p(im, nk, pk))) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto db = xa_be_leaf_iv_def_blk(cfg, nk);
    if ((db >= int64_t{0}) && al_truthy(xa_be_leaf_iv_dom_p(al_get(st, "idom"), db, src))) {
      const auto p = xa_be_leaf_iv_imp_sub_src(cfg, st, eenv, nk);
      if (al_truthy(p) && (!(al_equal(p, nk)))) {
        return xa_be_leaf_iv_imp_chain_has_p(
          cfg,
          st,
          src,
          src_pm,
          eenv,
          im,
          p,
          pk,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Map `ckey(param_j) -> j` for block b's parameter list.
[[nodiscard]] AlVal xa_be_leaf_iv_imp_pidx(auto cfg, auto ps, auto j, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_iv_imp_pidx(
      cfg,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      al_put(m, xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(al_head(ps))), j)
    );
  }
}

/// True when `(n => pk)` holds on EVERY feasible incoming edge e in frs for block b (with param-index map pm).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_holds_p(auto st, auto pm, auto frs, auto n, auto pk) {
  if (al_is_null(frs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_imp_edge_ok_p(st, pm, al_head(frs), n, pk))) {
    return xa_be_leaf_iv_imp_holds_p(st, pm, al_tail(frs), n, pk);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_edge_ok_p(auto st, auto pm, auto e, auto n, auto pk) {
  const auto cfg = al_get(st, "cfg");
  const auto src = al_nth(int64_t{0}, e);
  const auto args = al_nth(int64_t{2}, e);
  const auto eenv = al_nth(int64_t{3}, e);
  const auto on = al_if(al_has(pm, n), [&]() { return al_nth(al_get(pm, n), args); }, [&]() { return al_list(al_sym("var"), n); });
  const auto op = al_if(al_has(pm, pk), [&]() { return al_nth(al_get(pm, pk), args); }, [&]() { return al_list(al_sym("var"), pk); });
  const auto avn = xa_be_leaf_iv_opv_env(st, eenv, on);
  const auto avp = xa_be_leaf_iv_opv_env(st, eenv, op);
  return al_or(
    al_eq(avn, al_sym("bot")),
    [&]() -> AlVal {
      return al_or(
        al_eq(avp, al_sym("bot")),
        [&]() -> AlVal {
          return al_or(
            (xa_be_leaf_iv_hi(avn) <= int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                (xa_be_leaf_iv_lo(avp) >= int64_t{8}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(on),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(on), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(op),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(al_head(op), al_sym("var")),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto src_pm = xa_be_leaf_iv_imp_pidx(
                                      cfg,
                                      xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), src)),
                                      int64_t{0},
                                      AlMap{}
                                    );
                                    return xa_be_leaf_iv_imp_chain_has_p(
                                      cfg,
                                      st,
                                      src,
                                      src_pm,
                                      eenv,
                                      xa_be_leaf_iv_imp_of(st, src),
                                      xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, on)),
                                      xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, op)),
                                      int64_t{4}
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

/// Compute the checked `n > 0 => p >= 8` implication map for block b from its feasible incoming edges frs,
/// strictly admitting only live-in count and pointer keys at b.
[[nodiscard]] AlVal xa_be_leaf_iv_blk_imp(auto st, auto b, auto frs, auto env) {
  const auto pks = al_get(st, "imp-ps");
  const auto nks = al_get(st, "imp-ns");
  if ((b == int64_t{0}) || al_is_null(pks) || al_is_null(nks) || al_is_null(frs)) {
    return AlMap{};
  } else {
    const auto cfg = al_get(st, "cfg");
    const auto pm = xa_be_leaf_iv_imp_pidx(
      cfg,
      xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b)),
      int64_t{0},
      AlMap{}
    );
    return xa_be_leaf_iv_blk_imp_ns(st, b, pm, frs, env, nks, pks, AlMap{});
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_blk_imp_ns(auto st, auto b, auto pm, auto frs, auto env, auto nks, auto pks, auto acc) {
  if (al_is_null(nks)) {
    return acc;
  } else {
    const auto n = al_head(nks);
    const auto avn = al_if(al_has(pm, n), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_opv_env(st, env, al_list(al_sym("var"), n)); });
    const auto ps1 = [&]() -> AlVal {
      if ((!(al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, n)))) ||
        ((!(al_has(pm, n))) && (al_eq(avn, al_sym("bot")) || (xa_be_leaf_iv_hi(avn) <= int64_t{0})))) {
        return nullptr;
      } else {
        return xa_be_leaf_iv_blk_imp_ps(st, b, pm, frs, env, n, pks, nullptr);
      }
    }();
    return xa_be_leaf_iv_blk_imp_ns(
      st,
      b,
      pm,
      frs,
      env,
      al_tail(nks),
      pks,
      al_if(al_is_pair(ps1), [&]() { return al_put(acc, n, ps1); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_blk_imp_ps(auto st, auto b, auto pm, auto frs, auto env, auto n, auto pks, auto acc) {
  if (al_is_null(pks)) {
    return al_reverse(acc);
  } else {
    const auto pk = al_head(pks);
    const auto avp = al_if(al_has(pm, pk), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_opv_env(st, env, al_list(al_sym("var"), pk)); });
    const auto ok = al_and(
      (!(al_equal(n, pk))),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_imp_live_in_p(st, b, pm, pk),
          [&]() -> AlVal {
            return al_and(
              (al_has(pm, pk) || ((!(al_eq(avp, al_sym("bot")))) && (xa_be_leaf_iv_lo(avp) < int64_t{8}))),
              [&]() -> AlVal {
                return xa_be_leaf_iv_imp_holds_p(st, pm, frs, n, pk);
              }
            );
          }
        );
      }
    );
    return xa_be_leaf_iv_blk_imp_ps(
      st,
      b,
      pm,
      frs,
      env,
      n,
      al_tail(pks),
      al_if(al_truthy(ok), [&]() { return al_cons(pk, acc); }, [&]() { return acc; })
    );
  }
}

/// Equality and independent post-fixpoint soundness check for `imp` maps (independently enforcing live-in domination).
[[nodiscard]] AlVal xa_be_leaf_iv_imp_eq(auto a, auto b) {
  return al_and(
    (al_len(a) == al_len(b)),
    [&]() -> AlVal {
      return xa_be_leaf_iv_imp_eq_ks(a, b, al_map_keys(a));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_eq_ks(auto a, auto b, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(b, al_head(ks)) && al_equal(al_get(a, al_head(ks)), al_get(b, al_head(ks)))) {
    return xa_be_leaf_iv_imp_eq_ks(a, b, al_tail(ks));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_sound_p(auto st, auto b, auto frs, auto im) {
  if (al_len(im) == int64_t{0}) {
    return true;
  } else if ((b == int64_t{0}) || al_is_null(frs)) {
    return nullptr;
  } else {
    const auto cfg = al_get(st, "cfg");
    const auto pm = xa_be_leaf_iv_imp_pidx(
      cfg,
      xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b)),
      int64_t{0},
      AlMap{}
    );
    return xa_be_leaf_iv_imp_sound_ks(st, b, pm, frs, im, al_map_keys(im));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_sound_ks(auto st, auto b, auto pm, auto frs, auto im, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, al_head(ks))) &&
    al_truthy(xa_be_leaf_iv_imp_sound_ps(st, b, pm, frs, al_head(ks), al_get(im, al_head(ks))))) {
    return xa_be_leaf_iv_imp_sound_ks(st, b, pm, frs, im, al_tail(ks));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_sound_ps(auto st, auto b, auto pm, auto frs, auto n, auto pks) {
  if (al_is_null(pks)) {
    return true;
  } else if ((!(al_equal(n, al_head(pks)))) &&
    al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, al_head(pks))) &&
    al_truthy(xa_be_leaf_iv_imp_holds_p(st, pm, frs, n, al_head(pks)))) {
    return xa_be_leaf_iv_imp_sound_ps(st, b, pm, frs, n, al_tail(pks));
  } else {
    return nullptr;
  }
}

/// Classify predecessor refs of header h into `(backs . ents)` (a backedge source is dominated by h).
[[nodiscard]] AlVal xa_be_leaf_iv_split_preds(auto ps, auto h, auto idom, auto reach, auto backs, auto ents) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(backs), al_reverse(ents));
  } else if (!(al_has(idom, al_head(al_head(ps))))) {
    return xa_be_leaf_iv_split_preds(al_tail(ps), h, idom, reach, backs, ents);
  } else if (al_truthy(xa_be_leaf_iv_dom_p(idom, h, al_head(al_head(ps))))) {
    return xa_be_leaf_iv_split_preds(
      al_tail(ps),
      h,
      idom,
      reach,
      al_cons(al_head(ps), backs),
      ents
    );
  } else {
    return xa_be_leaf_iv_split_preds(
      al_tail(ps),
      h,
      idom,
      reach,
      backs,
      al_cons(al_head(ps), ents)
    );
  }
}

/// True when every backedge ref passes `(var pn)` itself at parameter position j (a pass-through parameter).
[[nodiscard]] AlVal xa_be_leaf_iv_pass_p(auto backs, auto j, auto pn) {
  if (al_is_null(backs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_nth(j, al_nth(int64_t{2}, al_head(backs)));
    return (al_is_pair(a) && al_eq(al_head(a), al_sym("var")) && al_equal(al_nth(int64_t{1}, a), pn));
  }())) {
    return xa_be_leaf_iv_pass_p(al_tail(backs), j, pn);
  } else {
    return nullptr;
  }
}

/// Signed step of a backedge argument for loop header key xk: returns `(step . shl3-p)` or nil. Admits
/// `(l.fix.word (l.add|l.sub X' (imm-i s)))` (for `val`, strictly requiring `s mod 8 == 0` so the tag mask is
/// redundant once entry `Z` holds), `(l.add|l.sub X' (imm-i s))` (for `i64`), and the `-O2` `uiv2` unboxed-IV step
/// `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s)) 3)` (for `i64`, `shl3-p = t` so `closed-f` also verifies `8*X`
/// never wraps). Any `l.add.ovf` join stays unmatched per Section 3.3 (f).
[[nodiscard]] AlVal xa_be_leaf_iv_step_of(auto cfg, auto a, auto xk, auto val_p) {
  const auto y = al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("var"))), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return nullptr; });
  const auto yi = al_if(al_truthy(y), [&]() { return xa_be_leaf_iv_def(cfg, y); }, [&]() { return nullptr; });
  const auto yop = al_if(al_truthy(yi), [&]() { return al_str(xa_air_inst_op(yi)); }, [&]() { return ""; });
  const auto z = [&]() -> AlVal {
    if (al_is_null(yi)) {
      return nullptr;
    } else if (!al_truthy(val_p)) {
      return y;
    } else if (al_equal(yop, "l.fix.word")) {
      return xa_be_leaf_iv_a0var(yi);
    } else {
      return nullptr;
    }
  }();
  const auto s0 = xa_be_leaf_iv_step_addsub(cfg, z, xk, nullptr);
  if ((!al_is_null(s0)) && ((!al_truthy(val_p)) || (al_mod(s0, int64_t{8}) == int64_t{0}))) {
    return al_cons(s0, nullptr);
  } else if ((!al_truthy(val_p)) &&
    al_truthy(yi) &&
    al_equal(yop, "l.sar") &&
    al_equal(xa_be_leaf_iv_ty(cfg, y), "i64") &&
    al_is_pair(xa_air_inst_args(yi)) &&
    al_is_pair(al_tail(xa_air_inst_args(yi))) &&
    al_equal(xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, xa_air_inst_args(yi))), int64_t{3})) {
    const auto s1 = xa_be_leaf_iv_step_addsub(cfg, xa_be_leaf_iv_a0var(yi), xk, true);
    if (al_truthy(s1) && (al_mod(s1, int64_t{8}) == int64_t{0})) {
      return al_cons(xa_be_leaf_iv_fdiv(s1, int64_t{8}), true);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extract signed immediate step from `z = (l.add|l.sub base (imm-i s))` where base is congruent to xk (or `(l.shl X' 3)`
/// when `shl3-p` is true).
[[nodiscard]] AlVal xa_be_leaf_iv_step_addsub(auto cfg, auto z, auto xk, auto shl3_p) {
  const auto zi = al_if(al_truthy(z), [&]() { return xa_be_leaf_iv_def(cfg, z); }, [&]() { return nullptr; });
  const auto zop = al_if(al_truthy(zi), [&]() { return al_str(xa_air_inst_op(zi)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(zi), [&]() { return xa_air_inst_args(zi); }, [&]() { return nullptr; });
  if (!(al_truthy(zi) &&
    al_equal(xa_be_leaf_iv_ty(cfg, z), "i64") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)))) {
    return nullptr;
  } else if (al_equal(zop, "l.add") &&
    al_truthy(xa_be_leaf_iv_step_base_p(cfg, al_head(as), xk, shl3_p)) &&
    al_truthy(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)))) {
    return al_head(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)));
  } else if (al_equal(zop, "l.add") &&
    al_truthy(xa_be_leaf_iv_step_base_p(cfg, al_nth(int64_t{1}, as), xk, shl3_p)) &&
    al_truthy(xa_be_leaf_iv_immw(al_head(as)))) {
    return al_head(xa_be_leaf_iv_immw(al_head(as)));
  } else if (al_equal(zop, "l.sub") &&
    al_truthy(xa_be_leaf_iv_step_base_p(cfg, al_head(as), xk, shl3_p)) &&
    al_truthy(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as)))) {
    return (int64_t{0} - al_head(xa_be_leaf_iv_immw(al_nth(int64_t{1}, as))));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_step_base_p(auto cfg, auto o, auto xk, auto shl3_p) {
  if (!(al_is_pair(o) && al_eq(al_head(o), al_sym("var")))) {
    return nullptr;
  } else if (!al_truthy(shl3_p)) {
    return al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, o)), xk);
  } else {
    const auto si = xa_be_leaf_iv_def(cfg, al_nth(int64_t{1}, o));
    const auto sas = al_if((al_truthy(si) && al_equal(al_str(xa_air_inst_op(si)), "l.shl")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
    return (al_is_pair(sas) &&
      al_is_pair(al_tail(sas)) &&
      al_is_pair(al_head(sas)) &&
      al_eq(al_head(al_head(sas)), al_sym("var")) &&
      al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(sas))), xk) &&
      al_equal(xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, sas)), int64_t{3}));
  }
}

/// Steps of every backedge at parameter j as `(steps . any-shl3-p)`, or nil when any backedge fails the step shape.
[[nodiscard]] AlVal xa_be_leaf_iv_steps(auto cfg, auto backs, auto j, auto xk, auto val_p, auto acc, auto shl3) {
  if (al_is_null(backs)) {
    return al_cons(al_reverse(acc), shl3);
  } else {
    const auto sr = xa_be_leaf_iv_step_of(cfg, al_nth(j, al_nth(int64_t{2}, al_head(backs))), xk, val_p);
    if (al_is_null(sr) || (al_head(sr) == int64_t{0})) {
      return nullptr;
    } else {
      return xa_be_leaf_iv_steps(
        cfg,
        al_tail(backs),
        j,
        xk,
        val_p,
        al_cons(al_head(sr), acc),
        al_or(shl3, [&]() -> AlVal { return al_tail(sr); })
      );
    }
  }
}

/// Canonical step operand of one rule (g) backedge argument `a` from latch block `lb` for parameter `qn` (`valp` when `val`):
/// returns `('imm . c)` for immediate `c >= 0` (`c mod 8 == 0` for `val`), `('var . k)` for a loop-invariant `i64` operand
/// whose `ckey` is `k`, or `('latch lb . sv)` for a loop-body `i64` operand `sv` (bounded at latch `lb`), else nil.
[[nodiscard]] AlVal xa_be_leaf_iv_qstep_one(auto cfg, auto idom, auto h, auto pass, auto lb, auto a, auto qk, auto valp) {
  const auto y = al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("var"))), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return nullptr; });
  const auto yi = al_if(al_truthy(y), [&]() { return xa_be_leaf_iv_def(cfg, y); }, [&]() { return nullptr; });
  const auto z = [&]() -> AlVal {
    if (al_is_null(yi)) {
      return nullptr;
    } else if (!al_truthy(valp)) {
      return y;
    } else if (al_equal(al_str(xa_air_inst_op(yi)), "l.fix.word")) {
      return xa_be_leaf_iv_a0var(yi);
    } else {
      return nullptr;
    }
  }();
  const auto zi = al_if(al_truthy(z), [&]() { return xa_be_leaf_iv_def(cfg, z); }, [&]() { return nullptr; });
  const auto as = [&]() -> AlVal {
    if (al_truthy(zi) &&
      al_equal(al_str(xa_air_inst_op(zi)), "l.add") &&
      al_equal(xa_be_leaf_iv_ty(cfg, z), "i64")) {
      return xa_air_inst_args(zi);
    } else {
      return nullptr;
    }
  }();
  const auto other = [&]() -> AlVal {
    if (!(al_is_pair(as) && al_is_pair(al_tail(as)))) {
      return nullptr;
    } else if (al_is_pair(al_head(as)) &&
      al_eq(al_head(al_head(as)), al_sym("var")) &&
      al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(as))), qk)) {
      return al_nth(int64_t{1}, as);
    } else if (al_is_pair(al_nth(int64_t{1}, as)) &&
      al_eq(al_head(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_nth(int64_t{1}, as))), qk)) {
      return al_head(as);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(other)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_iv_immw(other))) {
    const auto c = al_head(xa_be_leaf_iv_immw(other));
    if ((c >= int64_t{0}) && ((!al_truthy(valp)) || (al_mod(c, int64_t{8}) == int64_t{0}))) {
      return al_cons(al_sym("imm"), c);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(other) &&
    al_eq(al_head(other), al_sym("var")) &&
    al_equal(xa_be_leaf_iv_oty(cfg, other), "i64")) {
    const auto k = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, other));
    if (al_truthy(xa_be_leaf_iv_invariant_p(cfg, idom, h, other, pass))) {
      return al_cons(al_sym("var"), k);
    } else if (al_equal(k, qk)) {
      return nullptr;
    } else {
      return al_cons(al_sym("latch"), al_cons(lb, al_nth(int64_t{1}, other)));
    }
  } else {
    return nullptr;
  }
}

/// Lockstep step of header parameter q across all backedges: returns `('imm . c)`, `('var . k)`, or `('latches . pairs)`, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_qstep_expand(auto lbs, auto sp, auto acc) {
  if (al_is_null(lbs)) {
    return acc;
  } else {
    return xa_be_leaf_iv_qstep_expand(al_tail(lbs), sp, al_cons(al_cons(al_head(lbs), sp), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_qstep(auto cfg, auto idom, auto h, auto pass, auto backs, auto j, auto qk, auto valp, auto prev, auto prev_lbs) {
  if (al_is_null(backs)) {
    return prev;
  } else {
    const auto bk = al_head(backs);
    const auto lb = al_head(bk);
    const auto st = xa_be_leaf_iv_qstep_one(
      cfg,
      idom,
      h,
      pass,
      lb,
      al_nth(j, al_nth(int64_t{2}, bk)),
      qk,
      valp
    );
    if (al_is_null(st)) {
      return nullptr;
    } else if (al_is_null(prev)) {
      return xa_be_leaf_iv_qstep(
        cfg,
        idom,
        h,
        pass,
        al_tail(backs),
        j,
        qk,
        valp,
        al_if(al_eq(al_head(st), al_sym("latch")), [&]() { return al_cons(al_sym("latches"), al_list(al_tail(st))); }, [&]() { return st; }),
        al_list(lb)
      );
    } else if ((!(al_eq(al_head(prev), al_sym("latches")))) && al_equal(prev, st)) {
      return xa_be_leaf_iv_qstep(
        cfg,
        idom,
        h,
        pass,
        al_tail(backs),
        j,
        qk,
        valp,
        prev,
        al_cons(lb, prev_lbs)
      );
    } else if (al_eq(al_head(prev), al_sym("latches"))) {
      const auto p1 = al_if(al_eq(al_head(st), al_sym("latch")), [&]() { return al_tail(st); }, [&]() { return al_cons(lb, st); });
      return xa_be_leaf_iv_qstep(
        cfg,
        idom,
        h,
        pass,
        al_tail(backs),
        j,
        qk,
        valp,
        al_cons(al_sym("latches"), al_cons(p1, al_tail(prev))),
        nullptr
      );
    } else {
      const auto p0 = al_if(al_eq(al_head(st), al_sym("latch")), [&]() { return al_tail(st); }, [&]() { return al_cons(lb, st); });
      return xa_be_leaf_iv_qstep(
        cfg,
        idom,
        h,
        pass,
        al_tail(backs),
        j,
        qk,
        valp,
        al_cons(al_sym("latches"), al_cons(p0, xa_be_leaf_iv_qstep_expand(prev_lbs, prev, nullptr))),
        nullptr
      );
    }
  }
}

/// Index of the header parameter whose congruence key is xk, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_phi_idx(auto cfg, auto ps, auto xk, auto i) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(al_head(ps))), xk)) {
    return i;
  } else {
    return xa_be_leaf_iv_phi_idx(cfg, al_tail(ps), xk, al_fx_add(i, int64_t{1}));
  }
}

/// True when every element of xs satisfies the sign of `pos-p`.
[[nodiscard]] AlVal xa_be_leaf_iv_all_sign_p(auto xs, auto pos_p) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy((al_truthy(pos_p) ? (al_head(xs) > int64_t{0}) : (al_head(xs) < int64_t{0})))) {
    return xa_be_leaf_iv_all_sign_p(al_tail(xs), pos_p);
  } else {
    return nullptr;
  }
}

/// True when every element of xs equals x.
[[nodiscard]] AlVal xa_be_leaf_iv_all_eq_p(auto xs, auto x) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_head(xs) == x) {
    return xa_be_leaf_iv_all_eq_p(al_tail(xs), x);
  } else {
    return nullptr;
  }
}

/// Loop invariance of bound operand o at header h: an immediate, a key defined outside the loop (not dominated by h),
/// or a pass-through parameter of h.
[[nodiscard]] AlVal xa_be_leaf_iv_invariant_p(auto cfg, auto idom, auto h, auto o, auto pass_names) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i"))) {
    return true;
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    const auto k = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, o));
    const auto d = xa_be_leaf_iv_def_blk(cfg, k);
    if (al_truthy(xa_be_x64_leaf_in_p(k, pass_names))) {
      return true;
    } else if (d >= int64_t{0}) {
      return (!(al_truthy(xa_be_leaf_iv_dom_p(idom, h, d))));
    } else {
      return al_and((h > int64_t{0}), [&]() -> AlVal { return xa_be_leaf_iv_entry_param_p(cfg, k); });
    }
  } else {
    return nullptr;
  }
}

/// True when name k is a function (entry-block) parameter.
[[nodiscard]] AlVal xa_be_leaf_iv_entry_param_p(auto cfg, auto k) {
  return xa_be_x64_leaf_in_p(
    k,
    xa_be_x64_leaf_names(
      xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), int64_t{0})),
      nullptr
    )
  );
}

/// Names of the pass-through parameters of header params ps.
[[nodiscard]] AlVal xa_be_leaf_iv_pass_names(auto ps, auto backs, auto j, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_truthy(xa_be_leaf_iv_pass_p(backs, j, xa_air_v_param_name(al_head(ps))))) {
    return xa_be_leaf_iv_pass_names(
      al_tail(ps),
      backs,
      al_fx_add(j, int64_t{1}),
      al_cons(xa_air_v_param_name(al_head(ps)), acc)
    );
  } else {
    return xa_be_leaf_iv_pass_names(al_tail(ps), backs, al_fx_add(j, int64_t{1}), acc);
  }
}

/// Collect rule (g) parameters `(j qname step-spec valp)` of header params ps (`i64` or `val`, not the loop word itself).
[[nodiscard]] AlVal xa_be_leaf_iv_gparams(auto cfg, auto idom, auto h, auto pass, auto ps, auto backs, auto j, auto phi_j, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto valp = al_equal(pty, "val");
    const auto ok = al_and(
      (!(j == phi_j)),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_be_x64_leaf_in_p(pn, pass)))),
          [&]() -> AlVal {
            return al_or(valp, [&]() -> AlVal { return al_equal(pty, "i64"); });
          }
        );
      }
    );
    const auto sp = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return xa_be_leaf_iv_qstep(
          cfg,
          idom,
          h,
          pass,
          backs,
          j,
          xa_be_leaf_iv_ckey(cfg, pn),
          valp,
          nullptr,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return xa_be_leaf_iv_gparams(
      cfg,
      idom,
      h,
      pass,
      al_tail(ps),
      backs,
      al_fx_add(j, int64_t{1}),
      phi_j,
      al_if(al_is_null(sp), [&]() { return acc; }, [&]() { return al_cons(al_list(j, pn, sp, valp), acc); })
    );
  }
}

/// Swap an ordered compare opcode when flipping operand order (`B op X` -> `X op' B`).
[[nodiscard]] AlVal xa_be_leaf_iv_flip_cmp(auto op) {
  if (al_equal(op, "l.lt")) {
    return "l.gt";
  } else if (al_equal(op, "l.le")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.lt";
  } else if (al_equal(op, "l.ge")) {
    return "l.le";
  } else {
    return "";
  }
}

/// Match operand o as a non-pass-through header parameter `(j xk csh coff)`: direct phi `(j k nil 0)`, `-O2`
/// unboxed-IV scaled form `(l.shl phi (imm-i 3))` `(ju ku t 0)`, or constant-offset `(l.add|l.sub X (imm-i c))`
/// `(ja ka nil c)` / `(ja ka nil -c)` (chunked buffer loops `(<= (+ i k) n)`).
[[nodiscard]] AlVal xa_be_leaf_iv_hdr_phi(auto cfg, auto ps, auto pass, auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    const auto v = al_nth(int64_t{1}, o);
    const auto k = xa_be_leaf_iv_ckey(cfg, v);
    const auto j = xa_be_leaf_iv_phi_idx(cfg, ps, k, int64_t{0});
    if (al_truthy(j) &&
      (!(al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(j, ps)), pass))))) {
      return al_list(j, k, nullptr, int64_t{0});
    } else {
      const auto si = xa_be_leaf_iv_def(cfg, v);
      const auto sop = al_if(al_truthy(si), [&]() { return al_str(xa_air_inst_op(si)); }, [&]() { return ""; });
      const auto sas = al_if((al_truthy(si) && al_equal(xa_be_leaf_iv_ty(cfg, v), "i64")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
      if (al_equal(sop, "l.shl") &&
        al_is_pair(sas) &&
        al_is_pair(al_tail(sas)) &&
        al_is_pair(al_head(sas)) &&
        al_eq(al_head(al_head(sas)), al_sym("var")) &&
        al_equal(xa_be_leaf_iv_shcnt(al_nth(int64_t{1}, sas)), int64_t{3})) {
        const auto ku = xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(sas)));
        const auto ju = xa_be_leaf_iv_phi_idx(cfg, ps, ku, int64_t{0});
        if (al_truthy(ju) &&
          al_equal(al_str(xa_air_v_param_type(al_nth(ju, ps))), "i64") &&
          (!(al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(ju, ps)), pass))))) {
          return al_list(ju, ku, true, int64_t{0});
        } else {
          return nullptr;
        }
      } else if ((al_equal(sop, "l.add") || al_equal(sop, "l.sub")) &&
        al_is_pair(sas) &&
        al_is_pair(al_tail(sas))) {
        return xa_be_leaf_iv_hdr_off(cfg, ps, pass, sop, al_head(sas), al_nth(int64_t{1}, sas));
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Match constant-offset `(l.add|l.sub X (imm-i c))` (either order for `l.add`) against header phi list ps.
[[nodiscard]] AlVal xa_be_leaf_iv_hdr_off(auto cfg, auto ps, auto pass, auto op, auto a, auto b) {
  const auto wb = xa_be_leaf_iv_immw(b);
  const auto wa = al_if((al_is_null(wb) && al_equal(op, "l.add")), [&]() { return xa_be_leaf_iv_immw(a); }, [&]() { return nullptr; });
  const auto vo = [&]() -> AlVal {
    if (al_truthy(wb)) {
      return a;
    } else if (al_truthy(wa)) {
      return b;
    } else {
      return nullptr;
    }
  }();
  const auto c = [&]() -> AlVal {
    if (al_truthy(wb)) {
      if (al_equal(op, "l.sub")) {
        return (int64_t{0} - al_head(wb));
      } else {
        return al_head(wb);
      }
    } else if (al_truthy(wa)) {
      return al_head(wa);
    } else {
      return nullptr;
    }
  }();
  const auto k = al_if((al_truthy(c) && al_is_pair(vo) && al_eq(al_head(vo), al_sym("var"))), [&]() { return xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, vo)); }, [&]() { return nullptr; });
  const auto j = al_if(al_truthy(k), [&]() { return xa_be_leaf_iv_phi_idx(cfg, ps, k, int64_t{0}); }, [&]() { return nullptr; });
  if (al_truthy(j) &&
    (!(al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(al_nth(j, ps)), pass))))) {
    return al_list(j, k, nullptr, c);
  } else {
    return nullptr;
  }
}

/// Rule (f)/(g) shape match of header h: a map of the loop description, or a map with only "backs"/"pass" when the
/// counted-loop rule is unmatched (its parameters then widen). Accepts `(op X B)`, `(op (l.shl X 3) B)`,
/// `(op (l.add|l.sub X c) B)`, and symmetric forms.
[[nodiscard]] AlVal xa_be_leaf_iv_match_loop(auto cfg, auto idom, auto h, auto backs, auto ents) {
  const auto blk = xa_air_v_blk_at(al_get(cfg, "blks"), h);
  const auto ps = xa_air_blk_params(blk);
  const auto pass = xa_be_leaf_iv_pass_names(ps, backs, int64_t{0}, nullptr);
  const auto base = al_put(al_put(al_put(AlMap{}, "backs", backs), "ents", ents), "pass", pass);
  const auto tm = xa_air_blk_term(blk);
  const auto ta = xa_air_term_args(tm);
  const auto cv = [&]() -> AlVal {
    if (al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_is_pair(ta) &&
      al_is_pair(al_head(ta)) &&
      al_eq(al_head(al_head(ta)), al_sym("var"))) {
      return al_nth(int64_t{1}, al_head(ta));
    } else {
      return nullptr;
    }
  }();
  const auto ci = al_if(al_truthy(cv), [&]() { return xa_be_leaf_iv_def(cfg, cv); }, [&]() { return nullptr; });
  const auto op0 = al_if(al_truthy(ci), [&]() { return al_str(xa_air_inst_op(ci)); }, [&]() { return ""; });
  const auto as = al_if(al_truthy(ci), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
  const auto ord_p = al_and(
    xa_be_x64_leaf_in_p(op0, sexp("l.lt", "l.le", "l.gt", "l.ge")),
    [&]() -> AlVal {
      return (al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_equal(xa_be_leaf_iv_oty(cfg, al_head(as)), "i64") &&
        al_equal(xa_be_leaf_iv_oty(cfg, al_nth(int64_t{1}, as)), "i64"));
    }
  );
  const auto m0 = al_if(al_truthy(ord_p), [&]() { return xa_be_leaf_iv_hdr_phi(cfg, ps, pass, al_head(as)); }, [&]() { return nullptr; });
  const auto m1 = al_if((al_truthy(ord_p) && al_is_null(m0)), [&]() { return xa_be_leaf_iv_hdr_phi(cfg, ps, pass, al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
  const auto flip = (al_is_null(m0) && (!al_is_null(m1)));
  const auto mh = al_if(al_truthy(flip), [&]() { return m1; }, [&]() { return m0; });
  const auto op = al_if(al_truthy(flip), [&]() { return xa_be_leaf_iv_flip_cmp(op0); }, [&]() { return op0; });
  const auto j = al_if(al_truthy(mh), [&]() { return al_nth(int64_t{0}, mh); }, [&]() { return nullptr; });
  const auto xk = al_if(al_truthy(mh), [&]() { return al_nth(int64_t{1}, mh); }, [&]() { return nullptr; });
  const auto csh = al_if(al_truthy(mh), [&]() { return al_nth(int64_t{2}, mh); }, [&]() { return nullptr; });
  const auto coff = al_if(al_truthy(mh), [&]() { return al_nth(int64_t{3}, mh); }, [&]() { return int64_t{0}; });
  const auto bop = [&]() -> AlVal {
    if (al_truthy(ord_p)) {
      if (al_truthy(flip)) {
        return al_head(as);
      } else {
        return al_nth(int64_t{1}, as);
      }
    } else {
      return nullptr;
    }
  }();
  const auto pn = al_if(al_truthy(j), [&]() { return xa_air_v_param_name(al_nth(j, ps)); }, [&]() { return nullptr; });
  const auto valp = al_and(
    j,
    [&]() -> AlVal {
      return al_equal(al_str(xa_air_v_param_type(al_nth(j, ps))), "val");
    }
  );
  const auto sr = al_if(al_truthy(j), [&]() { return xa_be_leaf_iv_steps(cfg, backs, j, xk, valp, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto steps = al_if(al_truthy(sr), [&]() { return al_head(sr); }, [&]() { return nullptr; });
  const auto shl3 = al_if(al_truthy(sr), [&]() { return al_tail(sr); }, [&]() { return nullptr; });
  const auto inc = al_and(steps, [&]() -> AlVal { return xa_be_leaf_iv_all_sign_p(steps, true); });
  const auto dec = al_and(steps, [&]() -> AlVal { return xa_be_leaf_iv_all_sign_p(steps, nullptr); });
  const auto slot = [&]() -> AlVal {
    if (al_is_null(steps)) {
      return nullptr;
    } else if (al_truthy(inc)) {
      if (al_equal(op, "l.lt") || al_equal(op, "l.le")) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    } else if (al_truthy(dec)) {
      if (al_equal(op, "l.gt") || al_equal(op, "l.ge")) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    } else {
      return nullptr;
    }
  }();
  const auto strict = (al_truthy(inc) ? (al_equal(op, "l.lt") || al_equal(op, "l.ge")) : (al_equal(op, "l.gt") || al_equal(op, "l.le")));
  const auto cref = al_if(al_truthy(slot), [&]() { return xa_be_leaf_iv_slot_ref(xa_be_leaf_iv_succs(cfg, h), slot); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(cref), [&]() { return al_nth(int64_t{1}, cref); }, [&]() { return nullptr; });
  if (al_truthy(c) &&
    (xa_list_len(xa_be_leaf_iv_preds(cfg, c)) == int64_t{1}) &&
    (xa_list_len(backs) > int64_t{0}) &&
    al_truthy(xa_be_leaf_iv_backs_dom_p(idom, c, backs)) &&
    al_truthy(xa_be_leaf_iv_invariant_p(cfg, idom, h, bop, pass)) &&
    (!(al_truthy(xa_be_x64_leaf_in_p(pn, pass))))) {
    return xa_be_leaf_iv_puts(
      base,
      al_list(
        "f",
        true,
        "j",
        j,
        "pn",
        pn,
        "xk",
        xk,
        "bop",
        bop,
        "slot",
        slot,
        "strict",
        strict,
        "inc",
        inc,
        "steps",
        steps,
        "shl3",
        shl3,
        "csh",
        csh,
        "coff",
        coff,
        "valp",
        valp,
        "c",
        c,
        "g",
        al_if((al_truthy(inc) && al_truthy(xa_be_leaf_iv_all_eq_p(steps, al_head(steps)))), [&]() { return xa_be_leaf_iv_gparams(cfg, idom, h, pass, ps, backs, int64_t{0}, j, nullptr); }, [&]() { return nullptr; })
      )
    );
  } else {
    return base;
  }
}

/// The successor ref of slot k.
[[nodiscard]] AlVal xa_be_leaf_iv_slot_ref(auto rs, auto k) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(rs)) == k) {
    return al_head(rs);
  } else {
    return xa_be_leaf_iv_slot_ref(al_tail(rs), k);
  }
}

/// True when block c dominates every backedge source.
[[nodiscard]] AlVal xa_be_leaf_iv_backs_dom_p(auto idom, auto c, auto backs) {
  if (al_is_null(backs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_dom_p(idom, c, al_head(al_head(backs))))) {
    return xa_be_leaf_iv_backs_dom_p(idom, c, al_tail(backs));
  } else {
    return nullptr;
  }
}

/// Map every loop header (a block with a backedge predecessor) to its loop description.
[[nodiscard]] AlVal xa_be_leaf_iv_loops(auto cfg, auto rpo, auto idom, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto h = al_head(rpo);
    const auto sp = xa_be_leaf_iv_split_preds(
      xa_be_leaf_iv_preds(cfg, h),
      h,
      idom,
      nullptr,
      nullptr,
      nullptr
    );
    return xa_be_leaf_iv_loops(
      cfg,
      al_tail(rpo),
      idom,
      al_if(al_is_null(al_head(sp)), [&]() { return acc; }, [&]() { return al_put(acc, h, xa_be_leaf_iv_match_loop(cfg, idom, h, al_head(sp), al_tail(sp))); })
    );
  }
}

/// Hull of a list of AVs ('bot when empty).
[[nodiscard]] AlVal xa_be_leaf_iv_hull(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_iv_hull(al_tail(xs), xa_be_leaf_iv_join(acc, al_head(xs)));
  }
}

/// Join of a list of b1 constants: the common constant, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_b1_join(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_head(xs))) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_iv_all_same_p(al_tail(xs), al_head(xs)))) {
    return al_head(xs);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_all_same_p(auto xs, auto x) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_eq(al_head(xs), x)) {
    return xa_be_leaf_iv_all_same_p(al_tail(xs), x);
  } else {
    return nullptr;
  }
}

/// Feasible incoming refs of block b: `(p slot args env)` for every reached predecessor whose edge is not 'bot.
[[nodiscard]] AlVal xa_be_leaf_iv_feasible(auto st, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(ps);
    const auto e = al_if(al_has(al_get(st, "reach"), al_nth(int64_t{0}, r)), [&]() { return xa_be_leaf_iv_edge_env(st, al_nth(int64_t{0}, r), al_nth(int64_t{1}, r)); }, [&]() { return al_sym("bot"); });
    return xa_be_leaf_iv_feasible(
      st,
      al_tail(ps),
      al_if(al_eq(e, al_sym("bot")), [&]() { return acc; }, [&]() { return al_cons(al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), e), acc); })
    );
  }
}

/// Contribution of argument a (to a parameter of type pty) evaluated at the end of its predecessor under env e.
[[nodiscard]] AlVal xa_be_leaf_iv_contrib(auto st, auto pty, auto a, auto e) {
  if (al_equal(pty, "b1")) {
    return xa_be_leaf_iv_b1_of(st, a);
  } else {
    return xa_be_leaf_iv_opv_env(st, e, a);
  }
}

/// Contributions at parameter position j from refs rs.
[[nodiscard]] AlVal xa_be_leaf_iv_contribs(auto st, auto rs, auto j, auto pty, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_iv_contribs(
      st,
      al_tail(rs),
      j,
      pty,
      al_cons(xa_be_leaf_iv_contrib(
        st,
        pty,
        al_nth(j, al_nth(int64_t{2}, al_head(rs))),
        al_nth(int64_t{3}, al_head(rs))
      ), acc)
    );
  }
}

/// Synthetic entry-edge seed of function parameter pn (Section 3.3): its representation-tag seed, top otherwise.
[[nodiscard]] AlVal xa_be_leaf_iv_seed_of(auto st, auto pn, auto pty) {
  const auto sd = al_get(st, "seeds");
  if (al_equal(pty, "b1")) {
    return nullptr;
  } else if (al_has(sd, pn) && (!(al_is_null(al_get(sd, pn))))) {
    return al_get(sd, pn);
  } else {
    return xa_be_leaf_iv_top();
  }
}

/// Rule (f) closed form at header h from entry-side hull `eh` of the loop word and bound AV bv:
/// `(hdr cont cont-bot xmax ilo)` or nil when the overflow precondition fails (rule unmatched).
[[nodiscard]] AlVal xa_be_leaf_iv_closed_f(auto lp, auto eh, auto bv) {
  const auto steps = al_get(lp, "steps");
  const auto shl3 = al_get(lp, "shl3");
  const auto csh = al_get(lp, "csh");
  const auto coff0 = al_get(lp, "coff");
  const auto coff = al_if(al_is_int(coff0), [&]() { return coff0; }, [&]() { return int64_t{0}; });
  const auto zs = xa_be_leaf_iv_steps_z8_p(steps);
  const auto zx = al_and(xa_be_leaf_iv_z(eh), [&]() -> AlVal { return zs; });
  const auto zb = xa_be_leaf_iv_z(bv);
  const auto ilo = xa_be_leaf_iv_lo(eh);
  const auto ihi = xa_be_leaf_iv_hi(eh);
  const auto smin = xa_be_leaf_iv_smin();
  const auto smax = xa_be_leaf_iv_smax();
  if (al_truthy(al_get(lp, "valp")) && (!al_truthy(zx))) {
    return nullptr;
  } else if (al_truthy(csh) && (((int64_t{8} * ilo) < smin) || ((int64_t{8} * ihi) > smax))) {
    return nullptr;
  } else if ((!(coff == int64_t{0})) && (((ilo + coff) < smin) || ((ihi + coff) > smax))) {
    return nullptr;
  } else if (al_truthy(al_get(lp, "inc"))) {
    const auto smx = xa_be_leaf_iv_list_max(steps);
    const auto bhi = xa_be_leaf_iv_hi(bv);
    const auto xmax = [&]() -> AlVal {
      if (al_truthy(csh)) {
        return xa_be_leaf_iv_fdiv(
          al_if(al_truthy(al_get(lp, "strict")), [&]() { return (bhi - int64_t{1}); }, [&]() { return bhi; }),
          int64_t{8}
        );
      } else if (!(al_truthy(al_get(lp, "strict")))) {
        return (bhi - coff);
      } else if (al_truthy(zx) && al_truthy(zb) && (al_mod(coff, int64_t{8}) == int64_t{0})) {
        return ((bhi - int64_t{8}) - coff);
      } else {
        return ((bhi - int64_t{1}) - coff);
      }
    }();
    const auto hhi = xa_be_leaf_iv_max(ihi, (xmax + smx));
    const auto coff_ok = ((coff == int64_t{0}) || (((ilo + coff) >= smin) && ((hhi + coff) <= smax)));
    const auto sh_ok = [&]() -> AlVal {
      if (al_truthy(csh)) {
        return (((int64_t{8} * ilo) >= smin) && ((int64_t{8} * hhi) <= smax));
      } else if (al_truthy(shl3)) {
        return (((int64_t{8} * ilo) >= smin) && ((int64_t{8} * (xmax + smx)) <= smax));
      } else {
        return true;
      }
    }();
    if (xmax < ilo) {
      return al_list(xa_be_leaf_iv_sv(true, ilo, ihi, zx), al_sym("bot"), true, xmax, ilo);
    } else if (al_truthy(coff_ok) && al_truthy(sh_ok) && ((xmax + smx) <= smax)) {
      return al_list(
        xa_be_leaf_iv_sv(true, ilo, hhi, zx),
        xa_be_leaf_iv_sv(true, ilo, xmax, zx),
        nullptr,
        xmax,
        ilo
      );
    } else {
      return nullptr;
    }
  } else {
    const auto smn = xa_be_leaf_iv_list_min(steps);
    const auto blo = xa_be_leaf_iv_lo(bv);
    const auto xmin = [&]() -> AlVal {
      if (al_truthy(csh)) {
        return xa_be_leaf_iv_fdiv(
          (blo + (al_truthy(al_get(lp, "strict")) ? int64_t{8} : int64_t{7})),
          int64_t{8}
        );
      } else if (!(al_truthy(al_get(lp, "strict")))) {
        return (blo - coff);
      } else if (al_truthy(zx) && al_truthy(zb) && (al_mod(coff, int64_t{8}) == int64_t{0})) {
        return ((blo + int64_t{8}) - coff);
      } else {
        return ((blo + int64_t{1}) - coff);
      }
    }();
    const auto hlo = xa_be_leaf_iv_min(ilo, (xmin + smn));
    const auto coff_ok = ((coff == int64_t{0}) || (((hlo + coff) >= smin) && ((ihi + coff) <= smax)));
    const auto sh_ok = [&]() -> AlVal {
      if (al_truthy(csh)) {
        return (((int64_t{8} * hlo) >= smin) && ((int64_t{8} * ihi) <= smax));
      } else if (al_truthy(shl3)) {
        return (((int64_t{8} * (xmin + smn)) >= smin) && ((int64_t{8} * ihi) <= smax));
      } else {
        return true;
      }
    }();
    if (xmin > ihi) {
      return al_list(xa_be_leaf_iv_sv(true, ilo, ihi, zx), al_sym("bot"), true, xmin, ihi);
    } else if (al_truthy(coff_ok) && al_truthy(sh_ok) && ((xmin + smn) >= smin)) {
      return al_list(
        xa_be_leaf_iv_sv(true, hlo, ihi, zx),
        xa_be_leaf_iv_sv(true, xmin, ihi, zx),
        nullptr,
        xmin,
        ihi
      );
    } else {
      return nullptr;
    }
  }
}

/// True when every step is a multiple of 8.
[[nodiscard]] AlVal xa_be_leaf_iv_steps_z8_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_mod(al_head(xs), int64_t{8}) == int64_t{0}) {
    return xa_be_leaf_iv_steps_z8_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_list_max(auto xs) {
  return xa_be_leaf_iv_list_ext(al_tail(xs), al_head(xs), true);
}

[[nodiscard]] AlVal xa_be_leaf_iv_list_ext(auto xs, auto acc, auto max_p) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_iv_list_ext(
      al_tail(xs),
      al_if(al_truthy(max_p), [&]() { return xa_be_leaf_iv_max(acc, al_head(xs)); }, [&]() { return xa_be_leaf_iv_min(acc, al_head(xs)); }),
      max_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_list_min(auto xs) {
  return xa_be_leaf_iv_list_ext(al_tail(xs), al_head(xs), nullptr);
}

/// Rule (g) closed form of a lockstep `i64` parameter with entry hull qh, step c, loop step s, and rule (f) result fr:
/// `(hdr . cont)`, or nil when `qhi + c*(T + 1)` leaves the signed word (q then widens).
/// Rule (g) closed form for lockstep parameter with entry hull `qh`, non-negative step AV `cav` (`valp` requires Z),
/// loop step `s > 0`, and matched rule (f) result `fr`: `(hdr . cont)` or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_closed_g(auto qh, auto cav, auto valp, auto s, auto fr) {
  const auto clo = xa_be_leaf_iv_lo(cav);
  const auto chi = xa_be_leaf_iv_hi(cav);
  const auto zq = al_and(xa_be_leaf_iv_z(qh), [&]() -> AlVal { return xa_be_leaf_iv_z(cav); });
  const auto qlo = xa_be_leaf_iv_lo(qh);
  const auto qhi = xa_be_leaf_iv_hi(qh);
  if ((clo < int64_t{0}) || (al_truthy(valp) && (!al_truthy(zq)))) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{2}, fr))) {
    return al_cons(xa_be_leaf_iv_sv(true, qlo, qhi, zq), al_sym("bot"));
  } else {
    const auto tt = xa_be_leaf_iv_fdiv((al_nth(int64_t{3}, fr) - al_nth(int64_t{4}, fr)), s);
    const auto top1 = (qhi + (chi * (tt + int64_t{1})));
    if (top1 <= xa_be_leaf_iv_smax()) {
      return al_cons(xa_be_leaf_iv_sv(true, qlo, top1, zq), xa_be_leaf_iv_sv(true, qlo, (qhi + (chi * tt)), zq));
    } else {
      return nullptr;
    }
  }
}

/// Entry refinement map of block b from its feasible refs frs: the edge env of a single feasible ref (that edge
/// dominates b), otherwise the env of b's immediate dominator; the entry block has none.
[[nodiscard]] AlVal xa_be_leaf_iv_blk_env(auto st, auto b, auto frs) {
  if (b == int64_t{0}) {
    return AlMap{};
  } else if (al_is_pair(frs) && al_is_null(al_tail(frs))) {
    return al_nth(int64_t{3}, al_head(frs));
  } else {
    const auto idom = al_get(st, "idom");
    if (al_has(idom, b)) {
      return xa_be_leaf_iv_env(st, al_get(idom, b));
    } else {
      return AlMap{};
    }
  }
}

/// Refs among frs whose source is NOT dominated by header h (entry-side contributions).
[[nodiscard]] AlVal xa_be_leaf_iv_ents(auto st, auto h, auto frs, auto acc) {
  if (al_is_null(frs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_iv_dom_p(al_get(st, "idom"), h, al_nth(int64_t{0}, al_head(frs))))) {
    return xa_be_leaf_iv_ents(st, h, al_tail(frs), acc);
  } else {
    return xa_be_leaf_iv_ents(st, h, al_tail(frs), al_cons(al_head(frs), acc));
  }
}

/// Parameter results of block b: `(plist efacts)` where plist holds `(name type kind value)` (kind 'join / 'cf /
/// 'widen) and efacts is nil or `(slot . refmap-or-bot)` for a matched counted loop's continuation edge.
[[nodiscard]] AlVal xa_be_leaf_iv_params_eval(auto st, auto b, auto frs, auto env) {
  const auto cfg = al_get(st, "cfg");
  const auto ps = xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b));
  const auto lps = al_get(st, "loops");
  const auto lp = al_if((al_has(lps, b) && (!(al_has(al_get(st, "um"), b)))), [&]() { return al_get(lps, b); }, [&]() { return nullptr; });
  const auto ents = al_if(al_truthy(lp), [&]() { return xa_be_leaf_iv_ents(st, b, frs, nullptr); }, [&]() { return frs; });
  const auto fp = al_and(lp, [&]() -> AlVal { return al_get(lp, "f"); });
  const auto j0 = al_if(al_truthy(fp), [&]() { return al_get(lp, "j"); }, [&]() { return int64_t{-1}; });
  const auto eh = al_if(al_truthy(fp), [&]() { return xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, j0, ps), al_sym("bot")); }, [&]() { return al_sym("bot"); });
  const auto fr = al_if((al_truthy(fp) && (!(al_eq(eh, al_sym("bot"))))), [&]() { return xa_be_leaf_iv_closed_f(lp, eh, xa_be_leaf_iv_opv_env(st, env, al_get(lp, "bop"))); }, [&]() { return nullptr; });
  const auto gs = al_if(al_truthy(fr), [&]() { return xa_be_leaf_iv_gvals(st, b, ents, env, ps, lp, fr, al_get(lp, "g"), nullptr); }, [&]() { return nullptr; });
  return al_list(
    xa_be_leaf_iv_plist(st, b, frs, ents, ps, ps, int64_t{0}, lp, fr, gs, nullptr),
    al_if(al_truthy(fr), [&]() { return al_cons(al_get(lp, "slot"), al_if(al_truthy(al_nth(int64_t{2}, fr)), [&]() { return al_sym("bot"); }, [&]() { return xa_be_leaf_iv_gfacts(cfg, gs, al_put(AlMap{}, al_get(lp, "xk"), al_nth(int64_t{1}, fr))); })); }, [&]() { return nullptr; })
  );
}

/// Contributions at parameter j of block b from refs rs, plus the synthetic entry edge when b is the entry block.
[[nodiscard]] AlVal xa_be_leaf_iv_pcontribs(auto st, auto b, auto rs, auto j, auto ps) {
  const auto p = al_nth(j, ps);
  const auto pty = al_str(xa_air_v_param_type(p));
  const auto cs = xa_be_leaf_iv_contribs(st, rs, j, pty, nullptr);
  if (b == int64_t{0}) {
    return al_cons(xa_be_leaf_iv_seed_of(st, xa_air_v_param_name(p), pty), cs);
  } else {
    return cs;
  }
}

/// Hull of step AVs across all latch entries `ps` (`(lb . sv-or-spec)`), or nil when any latch is unreachable yet.
[[nodiscard]] AlVal xa_be_leaf_iv_gstep_latches(auto st, auto env, auto ps, auto acc) {
  if (al_is_null(ps)) {
    if (al_eq(acc, al_sym("bot"))) {
      return nullptr;
    } else {
      return acc;
    }
  } else {
    const auto it = al_head(ps);
    const auto lb = al_head(it);
    const auto sv = al_tail(it);
    if (!(al_has(al_get(st, "reach"), lb))) {
      return nullptr;
    } else {
      const auto av = [&]() -> AlVal {
        if (al_is_str(sv)) {
          return xa_be_leaf_iv_opv_env(st, xa_be_leaf_iv_env(st, lb), al_list(al_sym("var"), sv));
        } else if (al_is_pair(sv) && al_eq(al_head(sv), al_sym("imm"))) {
          return xa_be_leaf_iv_const(al_tail(sv));
        } else if (al_is_pair(sv) && al_eq(al_head(sv), al_sym("var"))) {
          return xa_be_leaf_iv_opv_env(st, env, al_list(al_sym("var"), al_tail(sv)));
        } else {
          return xa_be_leaf_iv_top();
        }
      }();
      return xa_be_leaf_iv_gstep_latches(st, env, al_tail(ps), xa_be_leaf_iv_join(acc, av));
    }
  }
}

/// Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists.
[[nodiscard]] AlVal xa_be_leaf_iv_gvals(auto st, auto b, auto ents, auto env, auto ps, auto lp, auto fr, auto gl, auto acc) {
  if (al_is_null(gl)) {
    return al_reverse(acc);
  } else {
    const auto g = al_head(gl);
    const auto sp = al_nth(int64_t{2}, g);
    const auto cav = [&]() -> AlVal {
      if (al_eq(al_head(sp), al_sym("imm"))) {
        return xa_be_leaf_iv_const(al_tail(sp));
      } else if (al_eq(al_head(sp), al_sym("var"))) {
        return xa_be_leaf_iv_opv_env(st, env, al_list(al_sym("var"), al_tail(sp)));
      } else if (al_eq(al_head(sp), al_sym("latches"))) {
        return xa_be_leaf_iv_gstep_latches(st, env, al_tail(sp), al_sym("bot"));
      } else {
        return nullptr;
      }
    }();
    const auto qh = xa_be_leaf_iv_hull(
      xa_be_leaf_iv_pcontribs(st, b, ents, al_nth(int64_t{0}, g), ps),
      al_sym("bot")
    );
    const auto cg = al_if((al_is_null(cav) || al_eq(qh, al_sym("bot"))), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_closed_g(qh, cav, al_nth(int64_t{3}, g), al_head(al_get(lp, "steps")), fr); });
    return xa_be_leaf_iv_gvals(
      st,
      b,
      ents,
      env,
      ps,
      lp,
      fr,
      al_tail(gl),
      al_if(al_is_null(cg), [&]() { return acc; }, [&]() { return al_cons(al_list(al_nth(int64_t{0}, g), al_nth(int64_t{1}, g), al_head(cg), al_tail(cg)), acc); })
    );
  }
}

/// Add each rule (g) continuation fact to refinement map m.
[[nodiscard]] AlVal xa_be_leaf_iv_gfacts(auto cfg, auto gs, auto m) {
  if (al_is_null(gs)) {
    return m;
  } else {
    return xa_be_leaf_iv_gfacts(
      cfg,
      al_tail(gs),
      al_put(m, xa_be_leaf_iv_ckey(cfg, al_nth(int64_t{1}, al_head(gs))), al_nth(int64_t{3}, al_head(gs)))
    );
  }
}

/// Rule (g) entry for parameter index j, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_gfind(auto gs, auto j) {
  if (al_is_null(gs)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(gs)) == j) {
    return al_head(gs);
  } else {
    return xa_be_leaf_iv_gfind(al_tail(gs), j);
  }
}

/// Per-parameter results in order (aps is the full parameter list, ps its unvisited tail at index j).
[[nodiscard]] AlVal xa_be_leaf_iv_plist(auto st, auto b, auto frs, auto ents, auto aps, auto ps, auto j, auto lp, auto fr, auto gs, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto g = xa_be_leaf_iv_gfind(gs, j);
    const auto r = [&]() -> AlVal {
      if (al_equal(pty, "b1")) {
        return al_list(
          al_sym("join"),
          xa_be_leaf_iv_b1_join(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps))
        );
      } else if (al_truthy(fr) && (j == al_get(lp, "j"))) {
        return al_list(al_sym("cf"), al_nth(int64_t{0}, fr));
      } else if (al_truthy(g)) {
        return al_list(al_sym("cf"), al_nth(int64_t{2}, g));
      } else if (al_truthy(lp) && al_truthy(xa_be_x64_leaf_in_p(pn, al_get(lp, "pass")))) {
        return al_list(
          al_sym("join"),
          xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, j, aps), al_sym("bot"))
        );
      } else if (al_truthy(lp)) {
        return al_list(
          al_sym("widen"),
          xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps), al_sym("bot"))
        );
      } else {
        return al_list(
          al_sym("join"),
          xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps), al_sym("bot"))
        );
      }
    }();
    return xa_be_leaf_iv_plist(
      st,
      b,
      frs,
      ents,
      aps,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      lp,
      fr,
      gs,
      al_cons(al_list(pn, pty, al_nth(int64_t{0}, r), al_nth(int64_t{1}, r)), acc)
    );
  }
}

/// Store one block parameter result under the per-SSA widening budget (Neon R4-3): at most 4 `(S, U)` growths per
/// round (a 5th is absorbing top), unmatched loop-header parameters widen still-growing bounds after 2 visits.
/// Returns `(st . changed-p)`.
[[nodiscard]] AlVal xa_be_leaf_iv_put_param(auto st, auto pe) {
  const auto pn = al_nth(int64_t{0}, pe);
  const auto pty = al_nth(int64_t{1}, pe);
  const auto kind = al_nth(int64_t{2}, pe);
  const auto val = al_nth(int64_t{3}, pe);
  if (al_equal(pty, "b1")) {
    const auto bc = al_get(st, "bc");
    const auto old = al_if(al_has(bc, pn), [&]() { return al_get(bc, pn); }, [&]() { return al_sym("none"); });
    const auto v = [&]() -> AlVal {
      if (al_eq(old, al_sym("none"))) {
        return val;
      } else if (al_eq(old, val)) {
        return val;
      } else {
        return nullptr;
      }
    }();
    return al_cons(al_put(st, "bc", al_put(bc, pn, v)), (!(al_eq(old, v))));
  } else {
    const auto vals = al_get(st, "vals");
    const auto old = al_if(al_has(vals, pn), [&]() { return al_get(vals, pn); }, [&]() { return al_sym("bot"); });
    const auto nv = al_if(al_eq(val, al_sym("bot")), [&]() { return xa_be_leaf_iv_top(); }, [&]() { return val; });
    const auto v0 = al_if(al_eq(kind, al_sym("cf")), [&]() { return nv; }, [&]() { return xa_be_leaf_iv_join(old, nv); });
    const auto sug = ((!(al_eq(old, al_sym("bot")))) &&
      (!(al_truthy(xa_be_leaf_iv_leq(
        xa_be_leaf_iv_norm(
          xa_be_leaf_iv_lo(v0),
          xa_be_leaf_iv_hi(v0),
          xa_be_leaf_iv_ulo(v0),
          xa_be_leaf_iv_uhi(v0),
          nullptr
        ),
        xa_be_leaf_iv_norm(
          xa_be_leaf_iv_lo(old),
          xa_be_leaf_iv_hi(old),
          xa_be_leaf_iv_ulo(old),
          xa_be_leaf_iv_uhi(old),
          nullptr
        )
      )))));
    const auto gm = al_get(st, "grow");
    const auto gn = [&]() -> AlVal {
      if (al_truthy(sug)) {
        return al_fx_add(al_if(al_has(gm, pn), [&]() { return al_get(gm, pn); }, [&]() { return int64_t{0}; }), int64_t{1});
      } else if (al_has(gm, pn)) {
        return al_get(gm, pn);
      } else {
        return int64_t{0};
      }
    }();
    const auto vm = al_get(st, "vis");
    const auto vn = al_fx_add(al_if(al_has(vm, pn), [&]() { return al_get(vm, pn); }, [&]() { return int64_t{0}; }), int64_t{1});
    const auto v = [&]() -> AlVal {
      if (gn > int64_t{4}) {
        return xa_be_leaf_iv_top();
      } else if (al_eq(kind, al_sym("widen")) && al_truthy(sug) && (gn > int64_t{1})) {
        if (al_truthy(xa_be_leaf_iv_z(v0))) {
          const auto wlo = al_if((xa_be_leaf_iv_lo(v0) < xa_be_leaf_iv_lo(old)), [&]() { return xa_be_leaf_iv_smin(); }, [&]() { return xa_be_leaf_iv_lo(old); });
          const auto whi = al_if((xa_be_leaf_iv_hi(v0) > xa_be_leaf_iv_hi(old)), [&]() { return xa_be_leaf_iv_smax(); }, [&]() { return xa_be_leaf_iv_hi(old); });
          return xa_be_leaf_iv_sv(true, wlo, whi, true);
        } else {
          return xa_be_leaf_iv_norm(
            xa_be_leaf_iv_smin(),
            xa_be_leaf_iv_smax(),
            int64_t{0},
            xa_be_leaf_iv_umax(),
            nullptr
          );
        }
      } else {
        return v0;
      }
    }();
    return al_cons(al_put(al_put(al_put(st, "vals", al_put(vals, pn, v)), "grow", al_put(gm, pn, gn)), "vis", al_put(vm, pn, vn)), (!((!(al_eq(old, al_sym("bot")))) && al_truthy(xa_be_leaf_iv_eqv(v, old)))));
  }
}

/// Store all parameter results; `(st . changed-keys)`.
[[nodiscard]] AlVal xa_be_leaf_iv_put_params(auto st, auto pl, auto chg) {
  if (al_is_null(pl)) {
    return al_cons(st, chg);
  } else {
    const auto r = xa_be_leaf_iv_put_param(st, al_head(pl));
    return xa_be_leaf_iv_put_params(
      al_head(r),
      al_tail(pl),
      al_if(al_truthy(al_tail(r)), [&]() { return al_cons(al_nth(int64_t{0}, al_head(pl)), chg); }, [&]() { return chg; })
    );
  }
}

/// Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-keys)`.
[[nodiscard]] AlVal xa_be_leaf_iv_put_facts(auto st, auto fs, auto chg) {
  if (al_is_null(fs)) {
    return al_cons(st, chg);
  } else {
    const auto f = al_head(fs);
    if (al_eq(al_nth(int64_t{0}, f), al_sym("bc"))) {
      const auto bc = al_get(st, "bc");
      const auto old = al_if(al_has(bc, al_nth(int64_t{1}, f)), [&]() { return al_get(bc, al_nth(int64_t{1}, f)); }, [&]() { return al_sym("none"); });
      const auto v = [&]() -> AlVal {
        if (al_eq(old, al_sym("none"))) {
          return al_nth(int64_t{2}, f);
        } else if (al_eq(old, al_nth(int64_t{2}, f))) {
          return old;
        } else {
          return nullptr;
        }
      }();
      return xa_be_leaf_iv_put_facts(
        al_put(st, "bc", al_put(bc, al_nth(int64_t{1}, f), v)),
        al_tail(fs),
        al_if((!(al_eq(old, v))), [&]() { return al_cons(al_nth(int64_t{1}, f), chg); }, [&]() { return chg; })
      );
    } else {
      const auto vals = al_get(st, "vals");
      const auto old = al_if(al_has(vals, al_nth(int64_t{1}, f)), [&]() { return al_get(vals, al_nth(int64_t{1}, f)); }, [&]() { return al_sym("bot"); });
      const auto v = xa_be_leaf_iv_join(old, al_nth(int64_t{2}, f));
      return xa_be_leaf_iv_put_facts(
        al_put(st, "vals", al_put(vals, al_nth(int64_t{1}, f), v)),
        al_tail(fs),
        al_if((al_eq(old, al_sym("bot")) || (!(al_truthy(xa_be_leaf_iv_eqv(v, old))))), [&]() { return al_cons(al_nth(int64_t{1}, f), chg); }, [&]() { return chg; })
      );
    }
  }
}

/// Evaluate and store instructions i..n-1 of a block under env; `(st . changed-keys)`.
[[nodiscard]] AlVal xa_be_leaf_iv_put_insts(auto st, auto env, auto insts, auto i, auto n, auto chg) {
  if (i >= n) {
    return al_cons(st, chg);
  } else {
    const auto r = xa_be_leaf_iv_put_facts(
      st,
      xa_be_leaf_iv_inst_eval(st, env, xa_air_v_inst_at(insts, i)),
      chg
    );
    return xa_be_leaf_iv_put_insts(al_head(r), env, insts, al_fx_add(i, int64_t{1}), n, al_tail(r));
  }
}

/// Equality of two refinement maps (or 'bot).
[[nodiscard]] AlVal xa_be_leaf_iv_env_eq(auto a, auto b) {
  if (al_eq(a, al_sym("bot")) || al_eq(b, al_sym("bot"))) {
    return al_eq(a, b);
  } else if (al_is_null(a) || al_is_null(b)) {
    return (al_is_null(a) && al_is_null(b));
  } else if (!(al_len(a) == al_len(b))) {
    return nullptr;
  } else {
    return xa_be_leaf_iv_env_eq_ks(a, b, al_map_keys(a));
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_env_eq_ks(auto a, auto b, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(b, al_head(ks)) &&
    al_truthy(xa_be_leaf_iv_eqv(al_get(a, al_head(ks)), al_get(b, al_head(ks))))) {
    return xa_be_leaf_iv_env_eq_ks(a, b, al_tail(ks));
  } else {
    return nullptr;
  }
}

/// Published outgoing edge-env list for block b (slots 1 and 2 for `br`, slot 0 for other blocks with successors).
[[nodiscard]] AlVal xa_be_leaf_iv_out_eenvs(auto st, auto b) {
  const auto cfg = al_get(st, "cfg");
  const auto tm = xa_air_blk_term(xa_air_v_blk_at(al_get(cfg, "blks"), b));
  if (al_equal(al_str(xa_air_term_op(tm)), "br")) {
    return al_list(
      xa_be_leaf_iv_edge_env(st, b, int64_t{1}),
      xa_be_leaf_iv_edge_env(st, b, int64_t{2})
    );
  } else if (al_is_pair(xa_be_leaf_iv_succs(cfg, b))) {
    return al_list(xa_be_leaf_iv_edge_env(st, b, int64_t{0}));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_eenvs_eq(auto a, auto b) {
  if (al_is_null(a) && al_is_null(b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_iv_env_eq(al_head(a), al_head(b)))) {
    return xa_be_leaf_iv_eenvs_eq(al_tail(a), al_tail(b));
  } else {
    return nullptr;
  }
}

/// Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts, counted-loop
/// continuation facts, and outgoing edge-envs. Returns `(st . blocks-to-enqueue)`.
[[nodiscard]] AlVal xa_be_leaf_iv_visit(auto st, auto b) {
  const auto cfg = al_get(st, "cfg");
  const auto frs = xa_be_leaf_iv_feasible(st, xa_be_leaf_iv_preds(cfg, b), nullptr);
  if ((!(b == int64_t{0})) && al_is_null(frs)) {
    return al_cons(st, nullptr);
  } else {
    const auto first = (!(al_has(al_get(st, "reach"), b)));
    const auto env = xa_be_leaf_iv_blk_env(st, b, frs);
    const auto env_chg = al_or(
      first,
      [&]() -> AlVal {
        return (!(al_truthy(xa_be_leaf_iv_env_eq(env, xa_be_leaf_iv_env(st, b)))));
      }
    );
    const auto imp1 = xa_be_leaf_iv_blk_imp(st, b, frs, env);
    const auto imp_chg = al_or(
      first,
      [&]() -> AlVal {
        return (!(al_truthy(xa_be_leaf_iv_imp_eq(imp1, xa_be_leaf_iv_imp_of(st, b)))));
      }
    );
    const auto st1 = al_put(al_put(al_put(st, "reach", al_put(al_get(st, "reach"), b, true)), "env", al_put(al_get(st, "env"), b, env)), "imp", al_put(al_get(st, "imp"), b, imp1));
    const auto pe = xa_be_leaf_iv_params_eval(st1, b, frs, env);
    const auto r2 = xa_be_leaf_iv_put_params(st1, al_nth(int64_t{0}, pe), nullptr);
    const auto efk = al_if(al_truthy(al_nth(int64_t{1}, pe)), [&]() { return al_cat(al_str(b), ":", al_str(al_head(al_nth(int64_t{1}, pe)))); }, [&]() { return nullptr; });
    const auto ef0 = al_get(al_head(r2), "ef");
    const auto stale = xa_be_leaf_iv_ef_stale(ef0, b, efk);
    const auto ef = xa_be_leaf_iv_ef_drop(ef0, stale);
    const auto ef_chg = al_or(
      al_is_pair(stale),
      [&]() -> AlVal {
        return al_and(
          efk,
          [&]() -> AlVal {
            return ((!(al_has(ef, efk))) ||
              (!(al_truthy(xa_be_leaf_iv_env_eq(al_get(ef, efk), al_tail(al_nth(int64_t{1}, pe)))))));
          }
        );
      }
    );
    const auto st3 = al_put(al_head(r2), "ef", al_if(al_truthy(efk), [&]() { return al_put(ef, efk, al_tail(al_nth(int64_t{1}, pe))); }, [&]() { return ef; }));
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(al_get(cfg, "blks"), b));
    const auto r4 = xa_be_leaf_iv_put_insts(st3, env, insts, int64_t{0}, xa_air_v_ninsts(insts), nullptr);
    const auto st4 = al_head(r4);
    const auto ee = xa_be_leaf_iv_out_eenvs(st4, b);
    const auto eem = al_get(st4, "eenv");
    const auto ee_chg = al_or(
      first,
      [&]() -> AlVal {
        return ((!(al_has(eem, b))) || (!(al_truthy(xa_be_leaf_iv_eenvs_eq(ee, al_get(eem, b))))));
      }
    );
    const auto st5 = al_if(al_truthy(ee_chg), [&]() { return al_put(st4, "eenv", al_put(eem, b, ee)); }, [&]() { return st4; });
    const auto ck = xa_append_fast(al_tail(r2), al_tail(r4));
    if (al_truthy(first) ||
      al_truthy(env_chg) ||
      al_truthy(imp_chg) ||
      al_truthy(ef_chg) ||
      al_truthy(ee_chg) ||
      al_is_pair(ck)) {
      return al_cons(st5, xa_be_leaf_iv_dependents_ck(st5, b, ck));
    } else {
      return al_cons(st5, nullptr);
    }
  }
}

/// Keys of the continuation-edge facts `b:1` / `b:2` stored in ef for header b other than efk (the slot the current
/// visit matched, nil when rule (f) is unmatched or its closed form failed): every such fact is stale and must go.
[[nodiscard]] AlVal xa_be_leaf_iv_ef_stale(auto ef, auto b, auto efk) {
  const auto k1 = al_cat(al_str(b), ":1");
  const auto k2 = al_cat(al_str(b), ":2");
  return xa_append_fast(
    al_if((al_has(ef, k1) && (!(al_equal(k1, efk)))), [&]() { return al_list(k1); }, [&]() { return nullptr; }),
    al_if((al_has(ef, k2) && (!(al_equal(k2, efk)))), [&]() { return al_list(k2); }, [&]() { return nullptr; })
  );
}

/// ef without the keys ks.
[[nodiscard]] AlVal xa_be_leaf_iv_ef_drop(auto ef, auto ks) {
  if (al_is_null(ks)) {
    return ef;
  } else {
    return xa_be_leaf_iv_ef_drop(al_del(ef, al_head(ks)), al_tail(ks));
  }
}

/// Blocks to revisit after block b changed: CFG successors, dominator children (inheriting env/imp from b), and
/// readers of only the keys `ck` whose stored `vals`/`bc` entry actually changed (preventing O(V^2) wakeups from
/// unchanged `l.val.bits`/`h.refine` aliases).
[[nodiscard]] AlVal xa_be_leaf_iv_dependents_ck(auto st, auto b, auto ck) {
  const auto cfg = al_get(st, "cfg");
  const auto s1 = xa_be_leaf_iv_ref_tgts(xa_be_leaf_iv_succs(cfg, b), nullptr);
  const auto s2 = al_if(al_is_null(ck), [&]() { return s1; }, [&]() { return xa_be_leaf_iv_readers(st, ck, s1); });
  const auto kids = al_get(st, "kids");
  return xa_append_fast(
    al_if(al_has(kids, b), [&]() { return al_get(kids, b); }, [&]() { return nullptr; }),
    s2
  );
}

/// Targets of successor refs rs.
[[nodiscard]] AlVal xa_be_leaf_iv_ref_tgts(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_iv_ref_tgts(al_tail(rs), al_cons(al_nth(int64_t{1}, al_head(rs)), acc));
  }
}

/// Blocks reading any name congruent (same key) to a name of nms (including blocks whose `imp` map mentions key k).
[[nodiscard]] AlVal xa_be_leaf_iv_readers(auto st, auto nms, auto acc) {
  if (al_is_null(nms)) {
    return acc;
  } else {
    const auto ku = al_get(st, "kuses");
    const auto k = xa_be_leaf_iv_ckey(al_get(st, "cfg"), al_head(nms));
    const auto a1 = xa_append_fast(
      al_if(al_has(ku, k), [&]() { return al_get(ku, k); }, [&]() { return nullptr; }),
      acc
    );
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_leaf_in_p(k, al_get(st, "imp-ns"))) ||
        al_truthy(xa_be_x64_leaf_in_p(k, al_get(st, "imp-ps")))) {
        return xa_be_leaf_iv_imp_readers(al_get(st, "imp"), al_map_keys(al_get(st, "imp")), k, a1);
      } else {
        return a1;
      }
    }();
    return xa_be_leaf_iv_readers(st, al_tail(nms), a2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_readers(auto imp, auto bs, auto k, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto im = al_get(imp, al_head(bs));
    return xa_be_leaf_iv_imp_readers(
      imp,
      al_tail(bs),
      k,
      [&]() -> AlVal {
        if ((al_len(im) > int64_t{0}) &&
          al_truthy(xa_be_leaf_iv_imp_mentions_p(im, al_map_keys(im), k))) {
          return al_cons(al_head(bs), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_imp_mentions_p(auto im, auto ks, auto k) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_equal(al_head(ks), k) || al_truthy(xa_be_x64_leaf_in_p(k, al_get(im, al_head(ks))))) {
    return true;
  } else {
    return xa_be_leaf_iv_imp_mentions_p(im, al_tail(ks), k);
  }
}

/// Insert the blocks of bs into the RPO-sorted, deduplicated worklist wl.
[[nodiscard]] AlVal xa_be_leaf_iv_wl_add(auto wl, auto bs, auto pos) {
  if (al_is_null(bs)) {
    return wl;
  } else {
    return xa_be_leaf_iv_wl_add(xa_be_leaf_iv_wl_ins(wl, al_head(bs), pos), al_tail(bs), pos);
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_wl_ins(auto wl, auto b, auto pos) {
  return xa_be_leaf_iv_wl_ins_acc(wl, b, pos, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_iv_wl_ins_acc(auto wl, auto b, auto pos, auto acc) {
  if (!(al_has(pos, b))) {
    return xa_rev_prepend(acc, wl);
  } else if (al_is_null(wl)) {
    return al_reverse(al_cons(b, acc));
  } else if (al_head(wl) == b) {
    return xa_rev_prepend(acc, wl);
  } else if (al_get(pos, b) < al_get(pos, al_head(wl))) {
    return xa_rev_prepend(acc, al_cons(b, wl));
  } else {
    return xa_be_leaf_iv_wl_ins_acc(al_tail(wl), b, pos, al_cons(al_head(wl), acc));
  }
}

/// Deduplicated worklist that always pops the earliest queued block in RPO, hard-capped at `fuel` visits
/// (reaching the cap is an implementation fault: 'fail declines cloning).
[[nodiscard]] AlVal xa_be_leaf_iv_wl(auto st, auto wl, auto fuel) {
  if (al_is_null(wl)) {
    return st;
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else {
    const auto r = xa_be_leaf_iv_visit(st, al_head(wl));
    return xa_be_leaf_iv_wl(
      al_head(r),
      xa_be_leaf_iv_wl_add(al_tail(wl), al_tail(r), al_get(st, "pos")),
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// True when every key of the stored env `se` is refined at least as tightly by the recomputed env `re`.
[[nodiscard]] AlVal xa_be_leaf_iv_env_sound_p(auto re, auto se, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_eq(re, al_sym("bot"))) {
    return true;
  } else if (al_has(re, al_head(ks)) &&
    al_truthy(xa_be_leaf_iv_leq(al_get(re, al_head(ks)), al_get(se, al_head(ks))))) {
    return xa_be_leaf_iv_env_sound_p(re, se, al_tail(ks));
  } else {
    return nullptr;
  }
}

/// True when every AV of xs is contained in stored AV s.
[[nodiscard]] AlVal xa_be_leaf_iv_all_leq_p(auto xs, auto s) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_leq(al_head(xs), s))) {
    return xa_be_leaf_iv_all_leq_p(al_tail(xs), s);
  } else {
    return nullptr;
  }
}

/// Check one recomputed parameter result against the stored state (closed forms must equal and contain every latch).
[[nodiscard]] AlVal xa_be_leaf_iv_chk_param(auto st, [[maybe_unused]] auto b, auto frs, auto ents, [[maybe_unused]] auto ps, auto j, auto pe) {
  const auto pn = al_nth(int64_t{0}, pe);
  const auto pty = al_nth(int64_t{1}, pe);
  const auto kind = al_nth(int64_t{2}, pe);
  const auto val = al_nth(int64_t{3}, pe);
  if (al_equal(pty, "b1")) {
    const auto bc = al_get(st, "bc");
    return (al_has(bc, pn) && (al_is_null(al_get(bc, pn)) || al_eq(al_get(bc, pn), val)));
  } else {
    const auto vals = al_get(st, "vals");
    return al_and(
      al_has(vals, pn),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(al_get(vals, pn), al_sym("bot")))),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_eq(kind, al_sym("cf"))) {
                return al_and(
                  xa_be_leaf_iv_eqv(val, al_get(vals, pn)),
                  [&]() -> AlVal {
                    return xa_be_leaf_iv_all_leq_p(
                      xa_be_leaf_iv_contribs(st, xa_be_leaf_iv_minus_refs(frs, ents), j, pty, nullptr),
                      al_get(vals, pn)
                    );
                  }
                );
              } else {
                return xa_be_leaf_iv_leq(val, al_get(vals, pn));
              }
            }();
          }
        );
      }
    );
  }
}

/// Refs of frs not in ents (by identity).
[[nodiscard]] AlVal xa_be_leaf_iv_minus_refs(auto frs, auto ents) {
  return xa_be_leaf_iv_minus_refs_acc(frs, ents, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_iv_minus_refs_acc(auto frs, auto ents, auto acc) {
  if (al_is_null(frs)) {
    return al_reverse(acc);
  } else if (al_truthy(al_member(al_head(frs), ents))) {
    return xa_be_leaf_iv_minus_refs_acc(al_tail(frs), ents, acc);
  } else {
    return xa_be_leaf_iv_minus_refs_acc(al_tail(frs), ents, al_cons(al_head(frs), acc));
  }
}

/// Check every parameter result of block b.
[[nodiscard]] AlVal xa_be_leaf_iv_chk_params(auto st, auto b, auto frs, auto ents, auto ps, auto j, auto pl) {
  if (al_is_null(pl)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_chk_param(st, b, frs, ents, ps, j, al_head(pl)))) {
    return xa_be_leaf_iv_chk_params(st, b, frs, ents, ps, al_fx_add(j, int64_t{1}), al_tail(pl));
  } else {
    return nullptr;
  }
}

/// Check recomputed instruction facts of insts i..n-1 against the stored ones.
[[nodiscard]] AlVal xa_be_leaf_iv_chk_insts(auto st, auto env, auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_chk_facts(
    st,
    xa_be_leaf_iv_inst_eval(st, env, xa_air_v_inst_at(insts, i))
  ))) {
    return xa_be_leaf_iv_chk_insts(st, env, insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_iv_chk_facts(auto st, auto fs) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_eq(al_nth(int64_t{0}, al_head(fs)), al_sym("bc"))) {
    const auto bc = al_get(st, "bc");
    const auto f = al_head(fs);
    return al_and(
      al_has(bc, al_nth(int64_t{1}, f)),
      [&]() -> AlVal {
        return al_and(
          (al_is_null(al_get(bc, al_nth(int64_t{1}, f))) ||
            al_eq(al_get(bc, al_nth(int64_t{1}, f)), al_nth(int64_t{2}, f))),
          [&]() -> AlVal {
            return xa_be_leaf_iv_chk_facts(st, al_tail(fs));
          }
        );
      }
    );
  } else {
    const auto vals = al_get(st, "vals");
    const auto f = al_head(fs);
    return al_and(
      al_has(vals, al_nth(int64_t{1}, f)),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_leq(al_nth(int64_t{2}, f), al_get(vals, al_nth(int64_t{1}, f))),
          [&]() -> AlVal {
            return xa_be_leaf_iv_chk_facts(st, al_tail(fs));
          }
        );
      }
    );
  }
}

/// Checked post-fixpoint for block b (Opus R4-1, Neon R4-1, Sol R3-5): reachability agrees with stored facts, the
/// stored env is sound, every parameter contains each reachable incoming contribution (closed forms equal), counted
/// loop continuation facts equal their closed forms, and every transfer is contained in the stored value.
[[nodiscard]] AlVal xa_be_leaf_iv_chk_blk(auto st, auto b) {
  const auto cfg = al_get(st, "cfg");
  const auto frs = xa_be_leaf_iv_feasible(st, xa_be_leaf_iv_preds(cfg, b), nullptr);
  const auto now = ((b == int64_t{0}) || al_is_pair(frs));
  const auto stored = al_has(al_get(st, "reach"), b);
  if (al_truthy(now) && (!al_truthy(stored))) {
    return nullptr;
  } else if (!al_truthy(stored)) {
    return true;
  } else {
    const auto env = xa_be_leaf_iv_blk_env(st, b, frs);
    const auto senv = xa_be_leaf_iv_env(st, b);
    const auto pe = xa_be_leaf_iv_params_eval(st, b, frs, senv);
    const auto lps = al_get(st, "loops");
    const auto lp = al_if((al_has(lps, b) && (!(al_has(al_get(st, "um"), b)))), [&]() { return al_get(lps, b); }, [&]() { return nullptr; });
    const auto ents = al_if(al_truthy(lp), [&]() { return xa_be_leaf_iv_ents(st, b, frs, nullptr); }, [&]() { return frs; });
    const auto ps = xa_air_blk_params(xa_air_v_blk_at(al_get(cfg, "blks"), b));
    const auto efk = al_if(al_truthy(al_nth(int64_t{1}, pe)), [&]() { return al_cat(al_str(b), ":", al_str(al_head(al_nth(int64_t{1}, pe)))); }, [&]() { return nullptr; });
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(al_get(cfg, "blks"), b));
    return al_and(
      xa_be_leaf_iv_env_sound_p(env, senv, al_map_keys(senv)),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_iv_imp_sound_p(st, b, frs, xa_be_leaf_iv_imp_of(st, b)),
          [&]() -> AlVal {
            return al_and(
              xa_be_leaf_iv_chk_params(st, b, frs, ents, ps, int64_t{0}, al_nth(int64_t{0}, pe)),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_be_leaf_iv_ef_stale(al_get(st, "ef"), b, efk)),
                  [&]() -> AlVal {
                    return al_and(
                      al_or(
                        al_is_null(efk),
                        [&]() -> AlVal {
                          return al_and(
                            al_has(al_get(st, "ef"), efk),
                            [&]() -> AlVal {
                              return xa_be_leaf_iv_env_eq(al_get(al_get(st, "ef"), efk), al_tail(al_nth(int64_t{1}, pe)));
                            }
                          );
                        }
                      ),
                      [&]() -> AlVal {
                        return xa_be_leaf_iv_chk_insts(st, senv, insts, int64_t{0}, xa_air_v_ninsts(insts));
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

/// Check every block of the RPO.
[[nodiscard]] AlVal xa_be_leaf_iv_chk_all(auto st, auto rpo) {
  if (al_is_null(rpo)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_chk_blk(st, al_head(rpo)))) {
    return xa_be_leaf_iv_chk_all(st, al_tail(rpo));
  } else {
    return nullptr;
  }
}

/// Map every key to the blocks reading any congruent name.
[[nodiscard]] AlVal xa_be_leaf_iv_kuses(auto cfg, auto ks, auto um, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = xa_be_leaf_iv_ckey(cfg, al_head(ks));
    return xa_be_leaf_iv_kuses(
      cfg,
      al_tail(ks),
      um,
      al_put(acc, k, xa_append_fast(
        al_get(um, al_head(ks)),
        al_if(al_has(acc, k), [&]() { return al_get(acc, k); }, [&]() { return nullptr; })
      ))
    );
  }
}

/// Map every block to its dominator-tree children.
[[nodiscard]] AlVal xa_be_leaf_iv_kids(auto rpo, auto idom, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto b = al_head(rpo);
    return xa_be_leaf_iv_kids(
      al_tail(rpo),
      idom,
      al_if((b == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, al_get(idom, b), al_cons(b, al_if(al_has(acc, al_get(idom, b)), [&]() { return al_get(acc, al_get(idom, b)); }, [&]() { return nullptr; }))); })
    );
  }
}

/// Total block-parameter count of blks.
[[nodiscard]] AlVal xa_be_leaf_iv_nparams(auto blks, auto b, auto nb, auto n) {
  if (b >= nb) {
    return n;
  } else {
    return xa_be_leaf_iv_nparams(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_fx_add(n, xa_list_len(xa_air_blk_params(xa_air_v_blk_at(blks, b))))
    );
  }
}

/// One round of the Section 3.3 abstract interpretation on fn with parameter seeds `seeds` (name -> AV): the
/// reducibility gate, the deduplicated RPO worklist under the 7-transition per-SSA budget and the
/// `#blocks * (7 * #block-params + 1)` visit cap, then the checked post-fixpoint. Returns the analysis state or 'fail.
[[nodiscard]] AlVal xa_be_leaf_iv_analyze(auto fn, auto seeds) {
  const auto cfg = xa_be_leaf_iv_cfg(fn);
  if (al_eq(cfg, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    const auto rpo = xa_be_leaf_iv_rpo(cfg);
    const auto pos = xa_be_leaf_iv_rpo_pos(rpo, int64_t{0}, AlMap{});
    const auto idom = xa_be_leaf_iv_idom(cfg, rpo, pos);
    if (!(al_truthy(xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom)))) {
      return al_sym("fail");
    } else {
      const auto nb = al_get(cfg, "nb");
      const auto cap = al_fx_mul(nb, al_fx_add(al_fx_mul(int64_t{7}, xa_be_leaf_iv_nparams(al_get(cfg, "blks"), int64_t{0}, nb, int64_t{0})), int64_t{1}));
      const auto ips = xa_be_leaf_iv_imp_seed_ps(cfg, seeds);
      const auto ins = xa_be_leaf_iv_imp_seed_ns(cfg, ips);
      const auto st0 = xa_be_leaf_iv_puts(
        AlMap{},
        al_list(
          "cfg",
          cfg,
          "rpo",
          rpo,
          "pos",
          pos,
          "idom",
          idom,
          "seeds",
          seeds,
          "loops",
          xa_be_leaf_iv_loops(cfg, rpo, idom, AlMap{}),
          "um",
          AlMap{},
          "kuses",
          xa_be_leaf_iv_kuses(cfg, al_map_keys(al_get(cfg, "uses")), al_get(cfg, "uses"), AlMap{}),
          "kids",
          xa_be_leaf_iv_kids(rpo, idom, AlMap{}),
          "imp-ps",
          ips,
          "imp-ns",
          ins,
          "imp",
          AlMap{},
          "vals",
          AlMap{},
          "bc",
          AlMap{},
          "env",
          AlMap{},
          "eenv",
          AlMap{},
          "reach",
          AlMap{},
          "grow",
          AlMap{},
          "vis",
          AlMap{},
          "ef",
          AlMap{}
        )
      );
      const auto st1 = xa_be_leaf_iv_wl(st0, al_list(int64_t{0}), cap);
      if (al_eq(st1, al_sym("fail")) || (!(al_truthy(xa_be_leaf_iv_chk_all(st1, rpo))))) {
        return al_sym("fail");
      } else {
        return st1;
      }
    }
  }
}

/// True when block b is reachable in analysis state st.
[[nodiscard]] AlVal xa_be_leaf_iv_reached_p(auto st, auto b) {
  return al_has(al_get(st, "reach"), b);
}

/// Proven branch decision of reachable block b ('true / 'false / nil): an infeasible or rule (f) 'bot edge is never
/// taken.
[[nodiscard]] AlVal xa_be_leaf_iv_decision(auto st, auto b) {
  if (al_truthy(xa_be_leaf_iv_reached_p(st, b))) {
    return al_nth(int64_t{0}, xa_be_leaf_iv_br_info(st, b));
  } else {
    return nullptr;
  }
}

/// Block index of block name nm in analysis state st, or nil.
[[nodiscard]] AlVal xa_be_leaf_iv_bidx(auto st, auto nm) {
  const auto bi = al_get(al_get(st, "cfg"), "bidx");
  if (al_has(bi, nm)) {
    return al_get(bi, nm);
  } else {
    return nullptr;
  }
}

