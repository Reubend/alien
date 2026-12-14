// [Alien pure view (cpp) | 49 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_be_a64_compile_fns_packed_loop_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sst, auto sv_m, auto nhr);
[[nodiscard]] AlVal xa_be_a64_compile_mod_packed_par_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto nhr);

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

/// Concatenate a module's per-function IR lists.
[[nodiscard]] AlVal xa_be_a64_neon_cat_irs(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    return xa_be_a64_neon_cat_irs(al_tail(irs), xa_append_fast(acc, al_head(irs)));
  }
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

