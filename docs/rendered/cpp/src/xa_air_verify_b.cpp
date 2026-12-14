// [Alien pure view (cpp) | 106 fns, 0 structs | 0 effectful]
// effects: pmap=1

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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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

[[nodiscard]] AlVal xa_air_v_check_late_handler_insts(auto insts, auto i, auto n, auto ce_blk, auto ce_idx, auto valtbl, auto fn_name, auto blk_name, auto errs);

/// Counts the number of active arena frames currently nested on a LIFO region stack.
[[nodiscard]] AlVal xa_air_v_stack_arena_depth(auto rstk, auto acc) {
  if (al_is_null(rstk)) {
    return acc;
  } else if (al_eq(al_head(rstk), al_sym("arena"))) {
    return xa_air_v_stack_arena_depth(al_tail(rstk), al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_v_stack_arena_depth(al_tail(rstk), acc);
  }
}

/// Returns the innermost active (catch hid blk idx) frame on a LIFO region stack, or nil.
[[nodiscard]] AlVal xa_air_v_stack_catch_frame(auto rstk) {
  if (al_is_null(rstk)) {
    return nullptr;
  } else if (al_is_pair(al_head(rstk)) && al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
    return al_head(rstk);
  } else {
    return xa_air_v_stack_catch_frame(al_tail(rstk));
  }
}

/// Returns the arena nesting depth strictly below the innermost active catch frame on `rstk`.
[[nodiscard]] AlVal xa_air_v_stack_catch_arena_depth(auto rstk) {
  if (al_is_null(rstk)) {
    return int64_t{0};
  } else if (al_is_pair(al_head(rstk)) && al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
    return xa_air_v_stack_arena_depth(al_tail(rstk), int64_t{0});
  } else {
    return xa_air_v_stack_catch_arena_depth(al_tail(rstk));
  }
}

/// Rejects handler uses of SSA values defined in the same block at or after the h.catch.enter site.
[[nodiscard]] AlVal xa_air_v_check_late_catch_vars(auto vars, auto ce_blk, auto ce_idx, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    const auto ve = xa_air_v_val_entry(vn, valtbl);
    if (al_is_null(ve)) {
      return xa_air_v_check_late_catch_vars(
        al_tail(vars),
        ce_blk,
        ce_idx,
        valtbl,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      const auto def_blk = al_nth(int64_t{3}, ve);
      const auto def_idx = al_nth(int64_t{4}, ve);
      if ((def_blk == ce_blk) && (def_idx >= ce_idx)) {
        return xa_air_v_check_late_catch_vars(
          al_tail(vars),
          ce_blk,
          ce_idx,
          valtbl,
          fn_name,
          blk_name,
          src,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("Catch handler uses value ", al_cat(al_str(vn), " defined after h.catch.enter"))
          )
        );
      } else {
        return xa_air_v_check_late_catch_vars(
          al_tail(vars),
          ce_blk,
          ce_idx,
          valtbl,
          fn_name,
          blk_name,
          src,
          errs
        );
      }
    }
  }
}

/// Audits all instruction and terminator uses in a handler block for post-h.catch.enter definitions.
[[nodiscard]] AlVal xa_air_v_check_late_handler_blk(auto hblk, auto ce_blk, auto ce_idx, auto valtbl, auto fn_name, auto errs) {
  const auto bname = xa_air_blk_name(hblk);
  const auto insts = xa_air_blk_insts(hblk);
  const auto n = xa_air_v_ninsts(insts);
  const auto e1 = xa_air_v_check_late_handler_insts(
    insts,
    int64_t{0},
    n,
    ce_blk,
    ce_idx,
    valtbl,
    fn_name,
    bname,
    errs
  );
  const auto term = xa_air_blk_term(hblk);
  if (al_is_null(term)) {
    return e1;
  } else {
    return xa_air_v_check_late_catch_vars(
      xa_air_v_term_vars(term),
      ce_blk,
      ce_idx,
      valtbl,
      fn_name,
      bname,
      xa_air_term_src(term),
      e1
    );
  }
}

/// Checks all instructions in a handler-reachable block for illegal late-catch variable uses.
[[nodiscard]] AlVal xa_air_v_check_late_handler_insts(auto insts, auto i, auto n, auto ce_blk, auto ce_idx, auto valtbl, auto fn_name, auto blk_name, auto errs) {
  if (i >= n) {
    return errs;
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    return xa_air_v_check_late_handler_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ce_blk,
      ce_idx,
      valtbl,
      fn_name,
      blk_name,
      xa_air_v_check_late_catch_vars(
        xa_air_v_inst_vars(inst),
        ce_blk,
        ce_idx,
        valtbl,
        fn_name,
        blk_name,
        xa_air_inst_src(inst),
        errs
      )
    );
  }
}

/// Enqueues unvisited successor blocks onto a traversal worklist while updating the visited set.
[[nodiscard]] AlVal xa_air_v_push_unvisited(auto succs, auto wl, auto visited) {
  if (al_is_null(succs)) {
    return al_cons(wl, visited);
  } else {
    const auto s = al_head(succs);
    if (al_truthy(xa_sb_has_p(s, visited))) {
      return xa_air_v_push_unvisited(al_tail(succs), wl, visited);
    } else {
      return xa_air_v_push_unvisited(al_tail(succs), al_cons(s, wl), xa_sb_put(s, true, visited));
    }
  }
}

/// Worklist traversal checking all blocks reachable from a catch handler for post-h.catch.enter uses.
[[nodiscard]] AlVal xa_air_v_check_late_handler_wl(auto wl, auto visited, auto ce_blk, auto ce_idx, auto blocks, auto succs_m, auto valtbl, auto fn_name, auto errs) {
  if (al_is_null(wl)) {
    return errs;
  } else {
    const auto bid = al_head(wl);
    const auto rem = al_tail(wl);
    const auto blk = xa_air_v_blk_at(blocks, bid);
    const auto e1 = xa_air_v_check_late_handler_blk(blk, ce_blk, ce_idx, valtbl, fn_name, errs);
    const auto succs = xa_sb_get_val(bid, succs_m);
    const auto pr = xa_air_v_push_unvisited(succs, rem, visited);
    return xa_air_v_check_late_handler_wl(
      al_head(pr),
      al_tail(pr),
      ce_blk,
      ce_idx,
      blocks,
      succs_m,
      valtbl,
      fn_name,
      e1
    );
  }
}

/// Initiates handler reachability checking (excluding re-entry to the catch block) for late variable uses.
[[nodiscard]] AlVal xa_air_v_check_late_handler_reach(auto hid, auto ce_blk, auto ce_idx, auto blocks, auto succs_m, auto valtbl, auto fn_name, auto errs) {
  if (hid == ce_blk) {
    return errs;
  } else {
    const auto vis = xa_sb_put(hid, true, xa_sb_put(ce_blk, true, AlMap{}));
    return xa_air_v_check_late_handler_wl(
      al_list(hid),
      vis,
      ce_blk,
      ce_idx,
      blocks,
      succs_m,
      valtbl,
      fn_name,
      errs
    );
  }
}

/// Abstractly executes catch/arena enter and exit ops on the LIFO region stack, flagging non-LIFO mismatches.
[[nodiscard]] AlVal xa_air_v_step_region_insts(auto insts, auto i, auto n, auto b, auto rstk, auto blocks, auto blkidx, auto succs_m, auto valtbl, auto fn_name, auto blk_name, auto errs, auto handler_targets) {
  if (i >= n) {
    return al_list(rstk, errs, al_reverse(handler_targets));
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto src = xa_air_inst_src(inst);
    if ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter")) {
      const auto hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, nullptr);
      const auto hid = al_if(al_is_pair(hes), [&]() { return al_head(al_head(hes)); }, [&]() { return nullptr; });
      const auto e1 = [&]() -> AlVal {
        if (al_is_null(hid)) {
          return errs;
        } else if (al_is_null(succs_m)) {
          return xa_air_v_check_late_handler_blk(
            xa_air_v_blk_at(blocks, hid),
            b,
            i,
            valtbl,
            fn_name,
            errs
          );
        } else {
          return xa_air_v_check_late_handler_reach(hid, b, i, blocks, succs_m, valtbl, fn_name, errs);
        }
      }();
      const auto nht = al_if(al_is_null(hid), [&]() { return handler_targets; }, [&]() { return al_cons(al_list(hid, rstk), handler_targets); });
      const auto nr = al_cons(al_list(al_sym("catch"), hid, b, i), rstk);
      return xa_air_v_step_region_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nr,
        blocks,
        blkidx,
        succs_m,
        valtbl,
        fn_name,
        blk_name,
        e1,
        nht
      );
    } else if ((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) {
      if (al_is_null(rstk) ||
        (!(al_is_pair(al_head(rstk)) && al_eq(al_head(al_head(rstk)), al_sym("catch"))))) {
        return xa_air_v_step_region_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          rstk,
          blocks,
          blkidx,
          succs_m,
          valtbl,
          fn_name,
          blk_name,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "h.catch.exit without matching active catch frame (non-LIFO)"
          ),
          handler_targets
        );
      } else {
        return xa_air_v_step_region_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          al_tail(rstk),
          blocks,
          blkidx,
          succs_m,
          valtbl,
          fn_name,
          blk_name,
          errs,
          handler_targets
        );
      }
    } else if ((!((flags & int64_t{32}) == int64_t{0})) || al_equal(opstr, "h.arena.enter")) {
      return xa_air_v_step_region_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        al_cons(al_sym("arena"), rstk),
        blocks,
        blkidx,
        succs_m,
        valtbl,
        fn_name,
        blk_name,
        errs,
        handler_targets
      );
    } else if ((!((flags & int64_t{64}) == int64_t{0})) || al_equal(opstr, "h.arena.exit")) {
      if (al_is_null(rstk) || (!(al_eq(al_head(rstk), al_sym("arena"))))) {
        return xa_air_v_step_region_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          rstk,
          blocks,
          blkidx,
          succs_m,
          valtbl,
          fn_name,
          blk_name,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "h.arena.exit without matching active arena frame (non-LIFO)"
          ),
          handler_targets
        );
      } else {
        return xa_air_v_step_region_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          al_tail(rstk),
          blocks,
          blkidx,
          succs_m,
          valtbl,
          fn_name,
          blk_name,
          errs,
          handler_targets
        );
      }
    } else {
      return xa_air_v_step_region_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        rstk,
        blocks,
        blkidx,
        succs_m,
        valtbl,
        fn_name,
        blk_name,
        errs,
        handler_targets
      );
    }
  }
}

/// Propagates an exit region stack to successor blocks and flags stack mismatches at CFG merge points.
[[nodiscard]] AlVal xa_air_v_prop_rstack_targets(auto targets, auto rstk, auto blocks, auto rstack_m, auto wl, auto in_wl, auto fn_name, auto src, auto errs) {
  if (al_is_null(targets)) {
    return al_list(rstack_m, wl, in_wl, errs);
  } else {
    const auto tb = al_head(targets);
    const auto rh = xa_sb_get(tb, rstack_m);
    if (al_is_null(rh)) {
      const auto wp = xa_air_v_wl_push(tb, wl, in_wl);
      return xa_air_v_prop_rstack_targets(
        al_tail(targets),
        rstk,
        blocks,
        xa_sb_put(tb, rstk, rstack_m),
        al_head(wp),
        al_tail(wp),
        fn_name,
        src,
        errs
      );
    } else if (al_equal(al_tail(rh), rstk)) {
      return xa_air_v_prop_rstack_targets(
        al_tail(targets),
        rstk,
        blocks,
        rstack_m,
        wl,
        in_wl,
        fn_name,
        src,
        errs
      );
    } else {
      const auto tbname = xa_air_blk_name(xa_air_v_blk_at(blocks, tb));
      return xa_air_v_prop_rstack_targets(
        al_tail(targets),
        rstk,
        blocks,
        rstack_m,
        wl,
        in_wl,
        fn_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          tbname,
          src,
          al_cat("Region stack mismatch at merge block ", al_str(tbname))
        )
      );
    }
  }
}

/// Propagates the pre-catch region stack to each h.catch.enter handler target.
[[nodiscard]] AlVal xa_air_v_prop_rstack_handlers(auto hlist, auto blocks, auto rstack_m, auto wl, auto in_wl, auto fn_name, auto errs) {
  if (al_is_null(hlist)) {
    return al_list(rstack_m, wl, in_wl, errs);
  } else {
    const auto h = al_head(hlist);
    const auto res = xa_air_v_prop_rstack_targets(
      al_list(al_head(h)),
      al_nth(int64_t{1}, h),
      blocks,
      rstack_m,
      wl,
      in_wl,
      fn_name,
      nullptr,
      errs
    );
    return xa_air_v_prop_rstack_handlers(
      al_tail(hlist),
      blocks,
      al_head(res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      fn_name,
      al_nth(int64_t{3}, res)
    );
  }
}

/// Worklist pass verifying consistent LIFO catch/arena stacks across reachable blocks and empty stacks on exit.
[[nodiscard]] AlVal xa_air_v_region_depth_loop(auto wl, auto in_wl, auto blocks, auto blkidx, auto succs_m, auto valtbl, auto rstack_m, auto fn_name, auto errs) {
  if (al_is_null(wl)) {
    return al_cons(rstack_m, errs);
  } else {
    const auto b = al_head(wl);
    const auto rem_wl = al_tail(wl);
    const auto rem_iwl = xa_air_v_set_del(b, in_wl);
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_tail(rh);
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto sres = xa_air_v_step_region_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      b,
      rstk,
      blocks,
      blkidx,
      succs_m,
      valtbl,
      fn_name,
      bname,
      errs,
      nullptr
    );
    const auto orstk = al_head(sres);
    const auto e1 = al_nth(int64_t{1}, sres);
    const auto htargets = al_nth(int64_t{2}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return e1;
      } else {
        const auto top = al_str(xa_air_term_op(term));
        const auto tsrc = xa_air_term_src(term);
        if (al_equal(top, "ret")) {
          if (al_is_null(orstk)) {
            return e1;
          } else {
            return xa_air_v_push_err(
              e1,
              fn_name,
              bname,
              tsrc,
              "ret with non-empty catch/arena region stack"
            );
          }
        } else if (al_truthy(xa_air_v_tailcall_op_p(top))) {
          if (al_is_null(orstk)) {
            return e1;
          } else {
            return xa_air_v_push_err(
              e1,
              fn_name,
              bname,
              tsrc,
              al_cat(top, " illegal inside catch/arena region")
            );
          }
        } else {
          return e1;
        }
      }
    }();
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto tsuccs = xa_air_v_edges_to_succs(tedges, nullptr);
    const auto pres1 = xa_air_v_prop_rstack_targets(
      tsuccs,
      orstk,
      blocks,
      rstack_m,
      rem_wl,
      rem_iwl,
      fn_name,
      al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_src(term); }),
      e2
    );
    const auto pres2 = xa_air_v_prop_rstack_handlers(
      htargets,
      blocks,
      al_head(pres1),
      al_nth(int64_t{1}, pres1),
      al_nth(int64_t{2}, pres1),
      fn_name,
      al_nth(int64_t{3}, pres1)
    );
    return xa_air_v_region_depth_loop(
      al_nth(int64_t{1}, pres2),
      al_nth(int64_t{2}, pres2),
      blocks,
      blkidx,
      succs_m,
      valtbl,
      al_head(pres2),
      fn_name,
      al_nth(int64_t{3}, pres2)
    );
  }
}

/// Moves arena-allocated SSA values deeper than the new arena depth from live avals into the killed set.
[[nodiscard]] AlVal xa_air_v_kill_arena_above(auto vnames, auto avals, auto killed, auto new_ad) {
  if (al_is_null(vnames)) {
    return al_cons(avals, killed);
  } else {
    const auto vn = al_head(vnames);
    const auto ad = xa_sb_get_val(vn, avals);
    if ((!al_is_null(ad)) && (ad > new_ad)) {
      return xa_air_v_kill_arena_above(
        al_tail(vnames),
        xa_air_v_set_del(vn, avals),
        xa_sb_put(vn, true, killed),
        new_ad
      );
    } else {
      return xa_air_v_kill_arena_above(al_tail(vnames), avals, killed, new_ad);
    }
  }
}

/// Records newly defined val destinations at the current arena depth and clears them from the killed set.
[[nodiscard]] AlVal xa_air_v_add_arena_dsts(auto dsts, auto ad, auto avals, auto killed) {
  if (al_is_null(dsts)) {
    return al_cons(avals, killed);
  } else {
    const auto d = al_head(dsts);
    const auto nm = xa_air_v_dst_name(d);
    const auto ty = xa_air_v_dst_type(d);
    const auto k2 = xa_air_v_set_del(nm, killed);
    const auto a2 = al_if(((ad > int64_t{0}) && al_truthy(xa_air_v_type_is_p(ty, "val"))), [&]() { return xa_sb_put(nm, ad, avals); }, [&]() { return avals; });
    return xa_air_v_add_arena_dsts(al_tail(dsts), ad, a2, k2);
  }
}

/// Reports verifier errors whenever an instruction or terminator references an arena val killed by h.arena.exit.
[[nodiscard]] AlVal xa_air_v_check_killed_vars(auto vars, auto killed, auto emit_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(emit_p) || al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    if (!(al_truthy(xa_sb_has_p(vn, killed)))) {
      return xa_air_v_check_killed_vars(al_tail(vars), killed, emit_p, fn_name, blk_name, src, errs);
    } else {
      return xa_air_v_check_killed_vars(
        al_tail(vars),
        killed,
        emit_p,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Use of killed arena val ", al_cat(al_str(vn), " after h.arena.exit"))
        )
      );
    }
  }
}

/// Steps arena-lifetime tracking across a block, killing values on h.arena.exit and collecting handler snapshots.
[[nodiscard]] AlVal xa_air_v_step_arena_insts(auto insts, auto i, auto n, auto rstk, auto avals, auto killed, auto ordered_vars, auto blkidx, auto emit_p, auto fn_name, auto blk_name, auto errs, auto handler_outs) {
  if (i >= n) {
    return al_list(rstk, avals, killed, errs, handler_outs);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto dsts = xa_air_inst_dsts(inst);
    const auto src = xa_air_inst_src(inst);
    const auto ad = xa_air_v_stack_arena_depth(rstk, int64_t{0});
    const auto e1 = xa_air_v_check_killed_vars(
      xa_air_v_inst_vars(inst),
      killed,
      emit_p,
      fn_name,
      blk_name,
      src,
      errs
    );
    const auto cf = xa_air_v_stack_catch_frame(rstk);
    const auto nh1 = [&]() -> AlVal {
      if ((!al_is_null(cf)) &&
        (!(al_is_null(al_nth(int64_t{1}, cf)))) &&
        al_truthy(xa_air_v_any_call_op_p(opstr))) {
        const auto hid = al_nth(int64_t{1}, cf);
        const auto h_ad = xa_air_v_stack_catch_arena_depth(rstk);
        const auto akeys = al_if((al_is_null(avals) || (al_len(avals) == int64_t{0})), [&]() { return nullptr; }, [&]() { return al_map_keys(avals); });
        const auto kres = xa_air_v_kill_arena_above(akeys, avals, killed, h_ad);
        return al_cons(al_list(al_list(al_list(hid, nullptr, true)), al_head(kres), al_tail(kres)), handler_outs);
      } else {
        return handler_outs;
      }
    }();
    if ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter")) {
      const auto hedges = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, nullptr);
      const auto akeys = al_if((al_is_null(avals) || (al_len(avals) == int64_t{0})), [&]() { return nullptr; }, [&]() { return al_map_keys(avals); });
      const auto res = xa_air_v_kill_arena_above(akeys, avals, killed, ad);
      const auto hout = al_list(hedges, al_head(res), al_tail(res));
      const auto dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed);
      const auto hid = al_if(al_is_pair(hedges), [&]() { return al_head(al_head(hedges)); }, [&]() { return nullptr; });
      const auto nr = al_cons(al_list(al_sym("catch"), hid, int64_t{0}, int64_t{0}), rstk);
      return xa_air_v_step_arena_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        al_head(dk),
        al_tail(dk),
        ordered_vars,
        blkidx,
        emit_p,
        fn_name,
        blk_name,
        e1,
        al_cons(hout, nh1)
      );
    } else if ((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) {
      const auto nr = [&]() -> AlVal {
        if (al_is_pair(rstk) &&
          al_is_pair(al_head(rstk)) &&
          al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
          return al_tail(rstk);
        } else {
          return rstk;
        }
      }();
      const auto nad = xa_air_v_stack_arena_depth(nr, int64_t{0});
      const auto dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed);
      return xa_air_v_step_arena_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        al_head(dk),
        al_tail(dk),
        ordered_vars,
        blkidx,
        emit_p,
        fn_name,
        blk_name,
        e1,
        nh1
      );
    } else if ((!((flags & int64_t{32}) == int64_t{0})) || al_equal(opstr, "h.arena.enter")) {
      const auto nr = al_cons(al_sym("arena"), rstk);
      const auto nad = al_fx_add(ad, int64_t{1});
      const auto dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed);
      return xa_air_v_step_arena_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        al_head(dk),
        al_tail(dk),
        ordered_vars,
        blkidx,
        emit_p,
        fn_name,
        blk_name,
        e1,
        nh1
      );
    } else if ((!((flags & int64_t{64}) == int64_t{0})) || al_equal(opstr, "h.arena.exit")) {
      const auto nr = al_if((al_is_pair(rstk) && al_eq(al_head(rstk), al_sym("arena"))), [&]() { return al_tail(rstk); }, [&]() { return rstk; });
      const auto nad = xa_air_v_stack_arena_depth(nr, int64_t{0});
      const auto akeys = al_if((al_is_null(avals) || (al_len(avals) == int64_t{0})), [&]() { return nullptr; }, [&]() { return al_map_keys(avals); });
      const auto kres = xa_air_v_kill_arena_above(akeys, avals, killed, nad);
      const auto dk = xa_air_v_add_arena_dsts(dsts, nad, al_head(kres), al_tail(kres));
      return xa_air_v_step_arena_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        al_head(dk),
        al_tail(dk),
        ordered_vars,
        blkidx,
        emit_p,
        fn_name,
        blk_name,
        e1,
        nh1
      );
    } else {
      const auto dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed);
      return xa_air_v_step_arena_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rstk,
        al_head(dk),
        al_tail(dk),
        ordered_vars,
        blkidx,
        emit_p,
        fn_name,
        blk_name,
        e1,
        nh1
      );
    }
  }
}

/// Joins two arena-depth maps at a merge point by taking the maximum (deepest) arena depth per value.
[[nodiscard]] AlVal xa_air_v_merge_arena_vals_loop(auto keys, auto m1, auto m2, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto v1 = xa_sb_get_val(k, m1);
    const auto v2 = xa_sb_get_val(k, m2);
    if (al_is_null(v1) && al_is_null(v2)) {
      return xa_air_v_merge_arena_vals_loop(al_tail(keys), m1, m2, acc);
    } else if (al_is_null(v1)) {
      return xa_air_v_merge_arena_vals_loop(al_tail(keys), m1, m2, xa_sb_put(k, v2, acc));
    } else if (al_is_null(v2)) {
      return xa_air_v_merge_arena_vals_loop(al_tail(keys), m1, m2, xa_sb_put(k, v1, acc));
    } else {
      const auto v = al_if((v1 >= v2), [&]() { return v1; }, [&]() { return v2; });
      return xa_air_v_merge_arena_vals_loop(al_tail(keys), m1, m2, xa_sb_put(k, v, acc));
    }
  }
}

/// Checks key-by-key depth equality between two arena-value depth maps of equal size.
[[nodiscard]] AlVal xa_air_v_arena_vals_eq_loop(auto keys, auto m1, auto m2) {
  if (al_is_null(keys)) {
    return true;
  } else {
    const auto k = al_head(keys);
    const auto v1 = xa_sb_get_val(k, m1);
    const auto v2 = xa_sb_get_val(k, m2);
    if (al_is_null(v1) && al_is_null(v2)) {
      return xa_air_v_arena_vals_eq_loop(al_tail(keys), m1, m2);
    } else if (al_is_null(v1) || al_is_null(v2)) {
      return nullptr;
    } else if (v1 == v2) {
      return xa_air_v_arena_vals_eq_loop(al_tail(keys), m1, m2);
    } else {
      return nullptr;
    }
  }
}

/// Tests whether two arena-value depth maps are identical for dataflow fixpoint convergence.
[[nodiscard]] AlVal xa_air_v_arena_vals_eq_p(auto m1, auto m2, [[maybe_unused]] auto ordered_vars) {
  const auto n1 = al_if(al_is_null(m1), [&]() { return int64_t{0}; }, [&]() { return al_len(m1); });
  const auto n2 = al_if(al_is_null(m2), [&]() { return int64_t{0}; }, [&]() { return al_len(m2); });
  if (!(n1 == n2)) {
    return nullptr;
  } else if (n1 == int64_t{0}) {
    return true;
  } else {
    return xa_air_v_arena_vals_eq_loop(al_map_keys(m1), m1, m2);
  }
}

/// Transfers arena-depth and killed status from edge arguments to a successor block's parameters.
[[nodiscard]] AlVal xa_air_v_arena_edge_params(auto arg_ops, auto params, auto tb_ad, auto aout, auto kout, auto aacc, auto kacc) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return al_cons(aacc, kacc);
  } else {
    const auto aop = al_head(arg_ops);
    const auto bp = al_head(params);
    const auto bnm = xa_air_v_param_name(bp);
    const auto bty = xa_air_v_param_type(bp);
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
      const auto anm = xa_air_v_op_arg1(aop);
      const auto k2 = al_if((!(al_truthy(xa_sb_has_p(anm, kout)))), [&]() { return kacc; }, [&]() { return xa_sb_put(bnm, true, kacc); });
      const auto ad = xa_sb_get_val(anm, aout);
      const auto a2 = al_if((al_truthy(xa_air_v_type_is_p(bty, "val")) && (!al_is_null(ad))), [&]() { return xa_sb_put(bnm, ad, aacc); }, [&]() { return aacc; });
      return xa_air_v_arena_edge_params(al_tail(arg_ops), al_tail(params), tb_ad, aout, kout, a2, k2);
    } else {
      return xa_air_v_arena_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        tb_ad,
        aout,
        kout,
        aacc,
        kacc
      );
    }
  }
}

/// Propagates arena-value and killed sets across outgoing CFG edges, enqueuing successors on changes.
[[nodiscard]] AlVal xa_air_v_prop_arena_edges(auto edges, auto aout, auto kout, auto blocks, auto rstack_m, auto ain_m, auto kin_m, auto wl, auto in_wl, auto ordered_vars) {
  if (al_is_null(edges)) {
    return al_list(ain_m, kin_m, wl, in_wl);
  } else {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto tblk = xa_air_v_blk_at(blocks, tb);
    const auto tparams = xa_air_blk_params(tblk);
    const auto rh = xa_sb_get(tb, rstack_m);
    const auto tb_ad = al_if(al_is_null(rh), [&]() { return int64_t{0}; }, [&]() { return xa_air_v_stack_arena_depth(al_tail(rh), int64_t{0}); });
    const auto aclean = xa_air_v_set_del_params(tparams, aout);
    const auto kclean = xa_air_v_set_del_params(tparams, kout);
    const auto ep = xa_air_v_arena_edge_params(arg_ops, tparams, tb_ad, aout, kout, aclean, kclean);
    const auto edge_a = al_head(ep);
    const auto edge_k = al_tail(ep);
    const auto old_ah = xa_sb_get(tb, ain_m);
    const auto old_kh = xa_sb_get(tb, kin_m);
    const auto seen_p = (!al_is_null(old_ah));
    const auto new_a = [&]() -> AlVal {
      if (al_is_null(seen_p)) {
        return edge_a;
      } else if (al_is_null(al_tail(old_ah)) || (al_len(al_tail(old_ah)) == int64_t{0})) {
        return edge_a;
      } else if (al_is_null(edge_a) || (al_len(edge_a) == int64_t{0})) {
        return al_tail(old_ah);
      } else {
        return xa_air_v_merge_arena_vals_loop(
          al_map_keys(edge_a),
          al_tail(old_ah),
          edge_a,
          al_tail(old_ah)
        );
      }
    }();
    const auto new_k = al_if(al_is_null(seen_p), [&]() { return edge_k; }, [&]() { return xa_air_v_set_union(al_tail(old_kh), edge_k, ordered_vars); });
    const auto changed = al_or(
      al_is_null(seen_p),
      [&]() -> AlVal {
        return al_or(
          (!(al_truthy(xa_air_v_arena_vals_eq_p(al_tail(old_ah), new_a, ordered_vars)))),
          [&]() -> AlVal {
            return xa_air_v_set_grew_p(al_tail(old_kh), new_k);
          }
        );
      }
    );
    const auto wp = al_if(al_truthy(changed), [&]() { return xa_air_v_wl_push(tb, wl, in_wl); }, [&]() { return al_cons(wl, in_wl); });
    return xa_air_v_prop_arena_edges(
      al_tail(edges),
      aout,
      kout,
      blocks,
      rstack_m,
      xa_sb_put(tb, new_a, ain_m),
      xa_sb_put(tb, new_k, kin_m),
      al_head(wp),
      al_tail(wp),
      ordered_vars
    );
  }
}

/// Propagates mid-block catch/call arena snapshots to handler targets during arena dataflow.
[[nodiscard]] AlVal xa_air_v_prop_arena_handlers(auto houts, auto blocks, auto rstack_m, auto ain_m, auto kin_m, auto wl, auto in_wl, auto ordered_vars) {
  if (al_is_null(houts)) {
    return al_list(ain_m, kin_m, wl, in_wl);
  } else {
    const auto ho = al_head(houts);
    const auto res = xa_air_v_prop_arena_edges(
      al_head(ho),
      al_nth(int64_t{1}, ho),
      al_nth(int64_t{2}, ho),
      blocks,
      rstack_m,
      ain_m,
      kin_m,
      wl,
      in_wl,
      ordered_vars
    );
    return xa_air_v_prop_arena_handlers(
      al_tail(houts),
      blocks,
      rstack_m,
      al_head(res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      al_nth(int64_t{3}, res),
      ordered_vars
    );
  }
}

/// Forward fixpoint dataflow computing may-be-arena-allocated and may-be-killed value sets across blocks.
[[nodiscard]] AlVal xa_air_v_arena_df_loop(auto wl, auto in_wl, auto blocks, auto blkidx, auto rstack_m, auto ain_m, auto kin_m, auto ordered_vars) {
  if (al_is_null(wl)) {
    return al_cons(ain_m, kin_m);
  } else {
    const auto b = al_head(wl);
    const auto rem_wl = al_tail(wl);
    const auto rem_iwl = xa_air_v_set_del(b, in_wl);
    const auto rh = xa_sb_get(b, rstack_m);
    if (al_is_null(rh)) {
      return xa_air_v_arena_df_loop(
        rem_wl,
        rem_iwl,
        blocks,
        blkidx,
        rstack_m,
        ain_m,
        kin_m,
        ordered_vars
      );
    } else {
      const auto rstk = al_tail(rh);
      const auto blk = xa_air_v_blk_at(blocks, b);
      const auto insts = xa_air_blk_insts(blk);
      const auto ai = [&]() -> AlVal {
        const auto h = xa_sb_get(b, ain_m);
        if (al_is_null(h)) {
          return AlMap{};
        } else {
          return al_tail(h);
        }
      }();
      const auto ki = [&]() -> AlVal {
        const auto h = xa_sb_get(b, kin_m);
        if (al_is_null(h)) {
          return AlMap{};
        } else {
          return al_tail(h);
        }
      }();
      const auto sres = xa_air_v_step_arena_insts(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        rstk,
        ai,
        ki,
        ordered_vars,
        blkidx,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
      );
      const auto orstk = al_head(sres);
      const auto aout = al_nth(int64_t{1}, sres);
      const auto kout = al_nth(int64_t{2}, sres);
      const auto houts0 = al_nth(int64_t{4}, sres);
      const auto term = xa_air_blk_term(blk);
      const auto cf = xa_air_v_stack_catch_frame(orstk);
      const auto houts = [&]() -> AlVal {
        if ((!al_is_null(term)) &&
          (!al_is_null(cf)) &&
          (!(al_is_null(al_nth(int64_t{1}, cf)))) &&
          al_equal(al_str(xa_air_term_op(term)), "h.catch-ret")) {
          const auto hid = al_nth(int64_t{1}, cf);
          const auto h_ad = xa_air_v_stack_catch_arena_depth(orstk);
          const auto akeys = al_if((al_is_null(aout) || (al_len(aout) == int64_t{0})), [&]() { return nullptr; }, [&]() { return al_map_keys(aout); });
          const auto kres = xa_air_v_kill_arena_above(akeys, aout, kout, h_ad);
          return al_cons(al_list(al_list(al_list(hid, nullptr, true)), al_head(kres), al_tail(kres)), houts0);
        } else {
          return houts0;
        }
      }();
      const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
      const auto p1 = xa_air_v_prop_arena_edges(
        tedges,
        aout,
        kout,
        blocks,
        rstack_m,
        ain_m,
        kin_m,
        rem_wl,
        rem_iwl,
        ordered_vars
      );
      const auto p2 = xa_air_v_prop_arena_handlers(
        houts,
        blocks,
        rstack_m,
        al_head(p1),
        al_nth(int64_t{1}, p1),
        al_nth(int64_t{2}, p1),
        al_nth(int64_t{3}, p1),
        ordered_vars
      );
      return xa_air_v_arena_df_loop(
        al_nth(int64_t{2}, p2),
        al_nth(int64_t{3}, p2),
        blocks,
        blkidx,
        rstack_m,
        al_head(p2),
        al_nth(int64_t{1}, p2),
        ordered_vars
      );
    }
  }
}

/// Emits final use-after-h.arena.exit diagnostics across all blocks using the converged arena dataflow result.
[[nodiscard]] AlVal xa_air_v_arena_emit_blks(auto blocks, auto b, auto nb, auto rstack_m, auto ain_m, auto kin_m, auto ordered_vars, auto blkidx, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ai = [&]() -> AlVal {
      const auto h = xa_sb_get(b, ain_m);
      if (al_is_null(h)) {
        return AlMap{};
      } else {
        return al_tail(h);
      }
    }();
    const auto ki = [&]() -> AlVal {
      const auto h = xa_sb_get(b, kin_m);
      if (al_is_null(h)) {
        return AlMap{};
      } else {
        return al_tail(h);
      }
    }();
    const auto sres = xa_air_v_step_arena_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      rstk,
      ai,
      ki,
      ordered_vars,
      blkidx,
      true,
      fn_name,
      bname,
      errs,
      nullptr
    );
    const auto kout = al_nth(int64_t{2}, sres);
    const auto e1 = al_nth(int64_t{3}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return e1;
      } else {
        return xa_air_v_check_killed_vars(
          xa_air_v_term_vars(term),
          kout,
          true,
          fn_name,
          bname,
          xa_air_term_src(term),
          e1
        );
      }
    }();
    return xa_air_v_arena_emit_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rstack_m,
      ain_m,
      kin_m,
      ordered_vars,
      blkidx,
      fn_name,
      e2
    );
  }
}

/// Checks unreachable blocks in isolation for non-LIFO region ops and ret/tailcall with open regions.
[[nodiscard]] AlVal xa_air_v_check_unreach_regions(auto blocks, auto b, auto nb, auto rstack_m, auto blkidx, auto succs_m, auto valtbl, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else if (al_truthy(xa_sb_has_p(b, rstack_m))) {
    return xa_air_v_check_unreach_regions(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rstack_m,
      blkidx,
      succs_m,
      valtbl,
      fn_name,
      errs
    );
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto sres = xa_air_v_step_region_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      b,
      nullptr,
      blocks,
      blkidx,
      succs_m,
      valtbl,
      fn_name,
      bname,
      errs,
      nullptr
    );
    const auto orstk = al_head(sres);
    const auto e1 = al_nth(int64_t{1}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return e1;
      } else {
        const auto top = al_str(xa_air_term_op(term));
        const auto tsrc = xa_air_term_src(term);
        if (al_equal(top, "ret") && (!al_is_null(orstk))) {
          return xa_air_v_push_err(
            e1,
            fn_name,
            bname,
            tsrc,
            "ret with non-empty catch/arena region stack"
          );
        } else if (al_truthy(xa_air_v_tailcall_op_p(top)) && (!al_is_null(orstk))) {
          return xa_air_v_push_err(
            e1,
            fn_name,
            bname,
            tsrc,
            al_cat(top, " illegal inside catch/arena region")
          );
        } else {
          return e1;
        }
      }
    }();
    return xa_air_v_check_unreach_regions(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rstack_m,
      blkidx,
      succs_m,
      valtbl,
      fn_name,
      e2
    );
  }
}

/// Orchestrates LIFO catch/arena stack verification and (when arena ops exist) arena lifetime kill checking.
[[nodiscard]] AlVal xa_air_v_check_regions_cfg(auto fn, auto ordered_vars, auto check_arena_p, auto succs_m, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto fn_name = xa_air_fn_name(fn);
  const auto dres = xa_air_v_region_depth_loop(
    al_list(int64_t{0}),
    xa_sb_put(int64_t{0}, true, AlMap{}),
    blocks,
    blkidx,
    succs_m,
    valtbl,
    xa_sb_put(int64_t{0}, nullptr, AlMap{}),
    fn_name,
    errs
  );
  const auto rstack_m = al_head(dres);
  const auto e1 = al_tail(dres);
  const auto e2 = xa_air_v_check_unreach_regions(
    blocks,
    int64_t{0},
    nb,
    rstack_m,
    blkidx,
    succs_m,
    valtbl,
    fn_name,
    e1
  );
  if (al_is_null(check_arena_p)) {
    return al_cons(rstack_m, e2);
  } else {
    const auto ares = xa_air_v_arena_df_loop(
      al_list(int64_t{0}),
      xa_sb_put(int64_t{0}, true, AlMap{}),
      blocks,
      blkidx,
      rstack_m,
      xa_sb_put(int64_t{0}, AlMap{}, AlMap{}),
      xa_sb_put(int64_t{0}, AlMap{}, AlMap{}),
      ordered_vars
    );
    return al_cons(rstack_m, xa_air_v_arena_emit_blks(
      blocks,
      int64_t{0},
      nb,
      rstack_m,
      al_head(ares),
      al_tail(ares),
      ordered_vars,
      blkidx,
      fn_name,
      e2
    ));
  }
}

/// Builds the CFG and runs region verification with optional arena-kill checking.
[[nodiscard]] AlVal xa_air_v_check_regions_ext(auto fn, auto ordered_vars, auto check_arena_p, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto cfg = xa_air_v_build_cfg_loop(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  return xa_air_v_check_regions_cfg(
    fn,
    ordered_vars,
    check_arena_p,
    al_nth(int64_t{1}, cfg),
    errs
  );
}

/// Runs full catch/arena region and arena-kill verification on a function.
[[nodiscard]] AlVal xa_air_v_check_regions(auto fn, auto ordered_vars, auto errs) {
  return xa_air_v_check_regions_ext(fn, ordered_vars, true, errs);
}

/// Tests whether any var operand in an argument list is present in a taint or tracking map.
[[nodiscard]] AlVal xa_air_v_args_any_in_map_p(auto args, auto m) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_truthy(xa_sb_has_p(xa_air_v_op_arg1(a), m))) {
      return true;
    } else {
      return xa_air_v_args_any_in_map_p(al_tail(args), m);
    }
  }
}

/// Tests whether an instruction introduces or propagates a raw heap ptr (l.addr/l.alloc or tainted ptr input).
[[nodiscard]] AlVal xa_air_v_inst_defines_heap_ptr_p(auto inst, auto hptrs) {
  const auto dsts = xa_air_inst_dsts(inst);
  const auto opstr = al_str(xa_air_inst_op(inst));
  if (al_is_null(dsts)) {
    return nullptr;
  } else if (al_equal(opstr, "l.addr") || al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) {
    return true;
  } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_head(dsts)), "ptr"))) {
    return xa_air_v_args_any_in_map_p(xa_air_inst_args(inst), hptrs);
  } else {
    return nullptr;
  }
}

/// Scans a block's instructions to taint newly defined heap-derived ptr SSA values.
[[nodiscard]] AlVal xa_air_v_heap_ptr_insts(auto insts, auto i, auto n, auto m, auto changed) {
  if (i >= n) {
    return al_cons(m, changed);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto dsts = xa_air_inst_dsts(inst);
    if (al_is_pair(dsts) && al_truthy(xa_air_v_inst_defines_heap_ptr_p(inst, m))) {
      const auto dnm = xa_air_v_dst_name(al_head(dsts));
      if (!(al_truthy(xa_sb_has_p(dnm, m)))) {
        return xa_air_v_heap_ptr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_sb_put(dnm, true, m),
          true
        );
      } else {
        return xa_air_v_heap_ptr_insts(insts, al_fx_add(i, int64_t{1}), n, m, changed);
      }
    } else {
      return xa_air_v_heap_ptr_insts(insts, al_fx_add(i, int64_t{1}), n, m, changed);
    }
  }
}

/// Propagates heap-pointer taint from CFG edge arguments into successor block parameters.
[[nodiscard]] AlVal xa_air_v_heap_ptr_edge_params(auto arg_ops, auto params, auto hptrs, auto changed) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return al_cons(hptrs, changed);
  } else {
    const auto aop = al_head(arg_ops);
    const auto pname = xa_air_v_param_name(al_head(params));
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var")) &&
      al_truthy(xa_sb_has_p(xa_air_v_op_arg1(aop), hptrs)) &&
      (!(al_truthy(xa_sb_has_p(pname, hptrs))))) {
      return xa_air_v_heap_ptr_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        xa_sb_put(pname, true, hptrs),
        true
      );
    } else {
      return xa_air_v_heap_ptr_edge_params(al_tail(arg_ops), al_tail(params), hptrs, changed);
    }
  }
}

/// Propagates heap-pointer taint along all outgoing CFG edges of a block.
[[nodiscard]] AlVal xa_air_v_heap_ptr_prop_edges(auto edges, auto blocks, auto hptrs, auto changed) {
  if (al_is_null(edges)) {
    return al_cons(hptrs, changed);
  } else {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
    const auto res = xa_air_v_heap_ptr_edge_params(al_nth(int64_t{1}, ed), tparams, hptrs, changed);
    return xa_air_v_heap_ptr_prop_edges(al_tail(edges), blocks, al_head(res), al_tail(res));
  }
}

/// Iterates heap-pointer taint propagation over all blocks and edges until fixpoint.
[[nodiscard]] AlVal xa_air_v_heap_ptr_fixpoint(auto blocks, auto b, auto nb, auto edges_m, auto hptrs, auto changed) {
  if (b >= nb) {
    if (al_is_null(changed)) {
      return hptrs;
    } else {
      return xa_air_v_heap_ptr_fixpoint(blocks, int64_t{0}, nb, edges_m, hptrs, nullptr);
    }
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_air_v_heap_ptr_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), hptrs, changed);
    const auto edges = xa_sb_get_val(b, edges_m);
    const auto r2 = xa_air_v_heap_ptr_prop_edges(edges, blocks, al_head(r1), al_tail(r1));
    return xa_air_v_heap_ptr_fixpoint(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      edges_m,
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Computes the set of all SSA ptr values that may point into the GC-managed heap.
[[nodiscard]] AlVal xa_air_v_compute_heap_ptrs(auto blocks, auto edges_m) {
  return xa_air_v_heap_ptr_fixpoint(
    blocks,
    int64_t{0},
    xa_air_v_nblks(blocks),
    edges_m,
    AlMap{},
    nullptr
  );
}

/// Lists low-level store/atomic opcodes that bypass the GC write barrier and require a young base for val stores.
[[nodiscard]] AlVal xa_air_v_wb_op_p(auto opstr) {
  return (al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.storex") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "v.store"));
}

/// Extracts the stored value operand(s) from a barrier-less store, l.xchg, or l.cas instruction.
[[nodiscard]] AlVal xa_air_v_wb_val_ops(auto opstr, auto args) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  if (al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.xchg")) {
    if (al_is_pair(rem) && al_is_pair(al_tail(al_tail(rem)))) {
      return al_list(al_nth(int64_t{2}, rem));
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.cas")) {
    if (al_is_pair(rem) && al_is_pair(al_tail(al_tail(al_tail(rem))))) {
      return al_list(al_nth(int64_t{2}, rem), al_nth(int64_t{3}, rem));
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.storex") || al_equal(opstr, "v.store")) {
    if (al_is_pair(rem)) {
      return al_list(al_head(al_reverse(rem)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tests whether any operand in a list has GC-managed val type.
[[nodiscard]] AlVal xa_air_v_any_op_is_val_p(auto ops, auto valtbl) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_head(ops), valtbl), "val"))) {
    return true;
  } else {
    return xa_air_v_any_op_is_val_p(al_tail(ops), valtbl);
  }
}

/// Rejects barrier-less val stores into a val or heap-ptr base not provably young (requiring l.store.wb).
[[nodiscard]] AlVal xa_air_v_check_wb_inst(auto inst, auto valtbl, auto hptrs, auto yset, auto emit_p, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(emit_p)) {
    return errs;
  } else {
    const auto opstr = al_str(xa_air_inst_op(inst));
    if (al_is_null(xa_air_v_wb_op_p(opstr))) {
      return errs;
    } else {
      const auto args = xa_air_inst_args(inst);
      const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
      const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
      const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
      const auto base_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
      const auto val_ops = xa_air_v_wb_val_ops(opstr, args);
      const auto is_val_store = al_or(
        xa_air_v_type_is_p(mty, "val"),
        [&]() -> AlVal {
          return xa_air_v_any_op_is_val_p(val_ops, valtbl);
        }
      );
      if (al_is_null(is_val_store) || (!(al_eq(xa_air_v_op_tag(base_op), al_sym("var"))))) {
        return errs;
      } else {
        const auto bname = xa_air_v_op_arg1(base_op);
        const auto bty = xa_air_v_val_type(bname, valtbl);
        const auto needs_young = al_or(xa_air_v_type_is_p(bty, "val"), [&]() -> AlVal { return xa_sb_has_p(bname, hptrs); });
        if (al_truthy(needs_young) && (!(al_truthy(xa_sb_has_p(bname, yset))))) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            xa_air_inst_src(inst),
            xa_cat4(
              "Plain ",
              opstr,
              " of val into non-young base ",
              al_cat(al_str(bname), " (requires l.store.wb)")
            )
          );
        } else {
          return errs;
        }
      }
    }
  }
}

/// Tests whether an h.refine operand list attempts to assert the young fact.
[[nodiscard]] AlVal xa_air_v_args_have_young_fact_p(auto args) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("imm-fact")) &&
      al_equal(al_str(xa_air_v_op_arg1(a)), "young")) {
      return true;
    } else {
      return xa_air_v_args_have_young_fact_p(al_tail(args));
    }
  }
}

/// Rejects destinations carrying a young fact not backed by the verifier's recomputed young set.
[[nodiscard]] AlVal xa_air_v_check_young_dsts(auto dsts, auto opstr, auto args, auto valtbl, auto inst_facts, auto yset, auto emit_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(emit_p) || al_is_null(dsts)) {
    return errs;
  } else {
    const auto dname = xa_air_v_dst_name(al_head(dsts));
    const auto vfacts = xa_air_v_val_facts(dname, valtbl);
    const auto has_y = al_or(
      xa_air_v_has_fact_p(vfacts, "young"),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_has_fact_p(inst_facts, "young"),
          [&]() -> AlVal {
            return al_and(
              al_equal(opstr, "h.refine"),
              [&]() -> AlVal {
                return xa_air_v_args_have_young_fact_p(args);
              }
            );
          }
        );
      }
    );
    if (al_truthy(has_y) && (!(al_truthy(xa_sb_has_p(dname, yset))))) {
      return xa_air_v_check_young_dsts(
        al_tail(dsts),
        opstr,
        args,
        valtbl,
        inst_facts,
        yset,
        emit_p,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Value ", al_cat(al_str(dname), " carries young fact but is not provably young"))
        )
      );
    } else {
      return xa_air_v_check_young_dsts(
        al_tail(dsts),
        opstr,
        args,
        valtbl,
        inst_facts,
        yset,
        emit_p,
        fn_name,
        blk_name,
        src,
        errs
      );
    }
  }
}

/// Recomputes provably young values through a block, killing at safepoints/arenas and birthing on small l.alloc.
[[nodiscard]] AlVal xa_air_v_step_young_insts(auto insts, auto i, auto n, auto yset, auto valtbl, auto hptrs, auto fn_map, auto priv_p, auto emit_p, auto fn_name, auto blk_name, auto errs) {
  if (i >= n) {
    return al_cons(yset, errs);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto args = xa_air_inst_args(inst);
    const auto dsts = xa_air_inst_dsts(inst);
    const auto ifacts = xa_air_inst_facts(inst);
    const auto src = xa_air_inst_src(inst);
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto e1 = al_if(al_truthy(priv_p), [&]() { return errs; }, [&]() { return xa_air_v_check_wb_inst(inst, valtbl, hptrs, yset, emit_p, fn_name, blk_name, errs); });
    const auto kills_y = al_or(
      xa_air_v_safepoint_op_p(inst, opstr, flags, fn_map, priv_p),
      [&]() -> AlVal {
        return ((!((flags & int64_t{96}) == int64_t{0})) ||
          al_equal(opstr, "h.arena.enter") ||
          al_equal(opstr, "h.arena.exit"));
      }
    );
    const auto y1 = al_if(al_truthy(kills_y), [&]() { return AlMap{}; }, [&]() { return yset; });
    const auto y2 = [&]() -> AlVal {
      if (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) {
        if (al_is_pair(dsts) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
          const auto sz = xa_air_v_op_arg1(al_head(args));
          if ((sz > int64_t{0}) && (sz <= xa_air_young_max()) && (al_mod(sz, int64_t{8}) == int64_t{0})) {
            return xa_sb_put(xa_air_v_dst_name(al_head(dsts)), true, y1);
          } else {
            return y1;
          }
        } else {
          return y1;
        }
      } else if (al_equal(opstr, "l.tag")) {
        if (al_is_pair(dsts) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
          al_truthy(xa_sb_has_p(xa_air_v_op_arg1(al_head(args)), y1))) {
          return xa_sb_put(xa_air_v_dst_name(al_head(dsts)), true, y1);
        } else {
          return y1;
        }
      } else {
        return xa_air_v_set_del_dsts(dsts, y1);
      }
    }();
    const auto e2 = xa_air_v_check_young_dsts(
      dsts,
      opstr,
      args,
      valtbl,
      ifacts,
      y2,
      emit_p,
      fn_name,
      blk_name,
      src,
      e1
    );
    return xa_air_v_step_young_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      y2,
      valtbl,
      hptrs,
      fn_map,
      priv_p,
      emit_p,
      fn_name,
      blk_name,
      e2
    );
  }
}

/// Propagates provably young membership from CFG edge arguments to successor block parameters.
[[nodiscard]] AlVal xa_air_v_young_edge_params(auto arg_ops, auto params, auto yout, auto m) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return m;
  } else {
    const auto aop = al_head(arg_ops);
    const auto pname = xa_air_v_param_name(al_head(params));
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var")) &&
      al_truthy(xa_sb_has_p(xa_air_v_op_arg1(aop), yout))) {
      return xa_air_v_young_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        yout,
        xa_sb_put(pname, true, m)
      );
    } else {
      return xa_air_v_young_edge_params(al_tail(arg_ops), al_tail(params), yout, m);
    }
  }
}

/// Computes the must-be-young set at block entry by intersecting incoming edges (emptying on handler edges).
[[nodiscard]] AlVal xa_air_v_young_meet_in(auto in_edges, auto bparams, auto yout_m, auto ordered_vars, auto acc, auto has_any) {
  if (al_is_null(in_edges)) {
    if (al_truthy(has_any)) {
      return acc;
    } else {
      return AlMap{};
    }
  } else {
    const auto ed = al_head(in_edges);
    const auto pred = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto handler_p = al_nth(int64_t{2}, ed);
    const auto ph = xa_sb_get(pred, yout_m);
    if (al_is_null(ph)) {
      return xa_air_v_young_meet_in(al_tail(in_edges), bparams, yout_m, ordered_vars, acc, has_any);
    } else if (al_truthy(handler_p)) {
      return AlMap{};
    } else {
      const auto py = al_tail(ph);
      const auto clean_py = xa_air_v_set_del_params(bparams, py);
      const auto edge_y = xa_air_v_young_edge_params(arg_ops, bparams, py, clean_py);
      if (al_is_null(has_any)) {
        return xa_air_v_young_meet_in(al_tail(in_edges), bparams, yout_m, ordered_vars, edge_y, true);
      } else {
        return xa_air_v_young_meet_in(
          al_tail(in_edges),
          bparams,
          yout_m,
          ordered_vars,
          xa_air_v_set_inter(acc, edge_y, ordered_vars),
          true
        );
      }
    }
  }
}

/// Tests whether a block's instruction sequence contains any non-tail call instruction.
[[nodiscard]] AlVal xa_air_v_blk_has_catch_call_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto opstr = al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)));
    if (al_truthy(xa_air_v_any_call_op_p(opstr))) {
      return true;
    } else {
      return xa_air_v_blk_has_catch_call_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Forward must-analysis worklist computing provably young entry and exit sets across reachable blocks.
[[nodiscard]] AlVal xa_air_v_young_df_loop(auto wl, auto in_wl, auto blocks, auto succs_m, auto in_edges_m, auto yin_m, auto yout_m, auto valtbl, auto hptrs, auto fn_map, auto priv_p, auto ordered_vars) {
  if (al_is_null(wl)) {
    return al_cons(yin_m, yout_m);
  } else {
    const auto b = al_head(wl);
    const auto rem_wl = al_tail(wl);
    const auto rem_iwl = xa_air_v_set_del(b, in_wl);
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bparams = xa_air_blk_params(blk);
    const auto new_yin = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return AlMap{};
      } else {
        const auto ies = xa_sb_get_val(b, in_edges_m);
        return xa_air_v_young_meet_in(ies, bparams, yout_m, ordered_vars, nullptr, nullptr);
      }
    }();
    const auto old_yin_h = xa_sb_get(b, yin_m);
    const auto old_yout_h = xa_sb_get(b, yout_m);
    const auto need_run = (al_is_null(old_yout_h) ||
      al_is_null(old_yin_h) ||
      (!(al_truthy(xa_air_v_set_eq_p(al_tail(old_yin_h), new_yin, ordered_vars)))));
    if (al_is_null(need_run)) {
      return xa_air_v_young_df_loop(
        rem_wl,
        rem_iwl,
        blocks,
        succs_m,
        in_edges_m,
        yin_m,
        yout_m,
        valtbl,
        hptrs,
        fn_map,
        priv_p,
        ordered_vars
      );
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto sres = xa_air_v_step_young_insts(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        new_yin,
        valtbl,
        hptrs,
        fn_map,
        priv_p,
        nullptr,
        nullptr,
        nullptr,
        nullptr
      );
      const auto new_yout = al_head(sres);
      const auto succs = xa_sb_get_val(b, succs_m);
      const auto wp = [&]() -> AlVal {
        if (al_is_null(old_yout_h) ||
          (!(al_truthy(xa_air_v_set_eq_p(al_tail(old_yout_h), new_yout, ordered_vars))))) {
          return xa_air_v_wl_push_list(succs, rem_wl, rem_iwl);
        } else {
          return al_cons(rem_wl, rem_iwl);
        }
      }();
      return xa_air_v_young_df_loop(
        al_head(wp),
        al_tail(wp),
        blocks,
        succs_m,
        in_edges_m,
        xa_sb_put(b, new_yin, yin_m),
        xa_sb_put(b, new_yout, yout_m),
        valtbl,
        hptrs,
        fn_map,
        priv_p,
        ordered_vars
      );
    }
  }
}

/// Rejects block parameters carrying a young fact that does not hold on all incoming paths.
[[nodiscard]] AlVal xa_air_v_check_young_blk_params(auto params, auto yin, auto valtbl, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(params)) {
    return errs;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto pfacts = xa_air_v_param_facts(p);
    const auto vfacts = xa_air_v_val_facts(nm, valtbl);
    const auto has_y = al_or(
      xa_air_v_has_fact_p(pfacts, "young"),
      [&]() -> AlVal {
        return xa_air_v_has_fact_p(vfacts, "young");
      }
    );
    if (al_truthy(has_y) && (!(al_truthy(xa_sb_has_p(nm, yin))))) {
      return xa_air_v_check_young_blk_params(
        al_tail(params),
        yin,
        valtbl,
        fn_name,
        blk_name,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          nullptr,
          al_cat("Parameter ", al_cat(al_str(nm), " carries young fact but is not provably young on all paths"))
        )
      );
    } else {
      return xa_air_v_check_young_blk_params(al_tail(params), yin, valtbl, fn_name, blk_name, errs);
    }
  }
}

/// Emits young-fact and write-barrier violations across all blocks using converged young entry sets.
[[nodiscard]] AlVal xa_air_v_young_emit_blks(auto blocks, auto b, auto nb, auto rpo_num, auto yin_m, auto valtbl, auto hptrs, auto fn_map, auto priv_p, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto yin = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(b, rpo_num)))) {
        return AlMap{};
      } else {
        const auto h = xa_sb_get(b, yin_m);
        if (al_is_null(h)) {
          return AlMap{};
        } else {
          return al_tail(h);
        }
      }
    }();
    const auto e1 = xa_air_v_check_young_blk_params(
      xa_air_blk_params(blk),
      yin,
      valtbl,
      fn_name,
      bname,
      errs
    );
    const auto insts = xa_air_blk_insts(blk);
    const auto sres = xa_air_v_step_young_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      yin,
      valtbl,
      hptrs,
      fn_map,
      priv_p,
      true,
      fn_name,
      bname,
      e1
    );
    return xa_air_v_young_emit_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rpo_num,
      yin_m,
      valtbl,
      hptrs,
      fn_map,
      priv_p,
      fn_name,
      al_tail(sres)
    );
  }
}

/// Runs the young recomputation dataflow pass and checks young facts and write-barrier invariants.
[[nodiscard]] AlVal xa_air_v_check_young_and_wb(auto fn, auto rpo, auto rpo_num, auto succs_m, auto in_edges_m, auto hptrs, auto fn_map, auto priv_p, auto ordered_vars, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto fn_name = xa_air_fn_name(fn);
  const auto winit = xa_air_v_wl_init_loop(rpo, nullptr, AlMap{});
  const auto dfres = xa_air_v_young_df_loop(
    al_head(winit),
    al_tail(winit),
    blocks,
    succs_m,
    in_edges_m,
    AlMap{},
    AlMap{},
    valtbl,
    hptrs,
    fn_map,
    priv_p,
    ordered_vars
  );
  return xa_air_v_young_emit_blks(
    blocks,
    int64_t{0},
    nb,
    rpo_num,
    al_head(dfres),
    valtbl,
    hptrs,
    fn_map,
    priv_p,
    fn_name,
    errs
  );
}

/// Reports Rule P1 violations when an instruction or terminator reads a raw ptr poisoned by a safepoint.
[[nodiscard]] AlVal xa_air_v_check_p1_vars(auto vars, auto poisoned, auto emit_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(emit_p) || al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    if (!(al_truthy(xa_sb_has_p(vn, poisoned)))) {
      return xa_air_v_check_p1_vars(al_tail(vars), poisoned, emit_p, fn_name, blk_name, src, errs);
    } else {
      return xa_air_v_check_p1_vars(
        al_tail(vars),
        poisoned,
        emit_p,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Rule P1 violation: ptr ", al_cat(al_str(vn), " used after a safepoint"))
        )
      );
    }
  }
}

/// Reports Rule P1 violations when a live heap ptr is passed to a safepointing external or closure call.
[[nodiscard]] AlVal xa_air_v_check_p1_call_ptrs(auto vars, auto defd, auto emit_p, auto opstr, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(emit_p) || al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    if (!(al_truthy(xa_sb_has_p(vn, defd)))) {
      return xa_air_v_check_p1_call_ptrs(
        al_tail(vars),
        defd,
        emit_p,
        opstr,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      return xa_air_v_check_p1_call_ptrs(
        al_tail(vars),
        defd,
        emit_p,
        opstr,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(
            "Rule P1 violation: live heap ptr ",
            al_str(vn),
            " passed to safepointing ",
            opstr
          )
        )
      );
    }
  }
}

/// Marks all currently live ptr variables in defd as poisoned upon crossing a GC safepoint.
[[nodiscard]] AlVal xa_air_v_poison_all(auto keys, auto defd, auto poisoned) {
  if (al_is_null(keys)) {
    return poisoned;
  } else {
    const auto k = al_head(keys);
    if (!(al_truthy(xa_sb_has_p(k, defd)))) {
      return xa_air_v_poison_all(al_tail(keys), defd, poisoned);
    } else {
      return xa_air_v_poison_all(al_tail(keys), defd, xa_sb_put(k, true, poisoned));
    }
  }
}

/// Records newly defined ptr-typed instruction destinations into the live defd set.
[[nodiscard]] AlVal xa_air_v_add_ptr_dsts(auto dsts, auto defd) {
  if (al_is_null(dsts)) {
    return defd;
  } else {
    const auto d = al_head(dsts);
    const auto nd = al_if(al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr")), [&]() { return xa_sb_put(xa_air_v_dst_name(d), true, defd); }, [&]() { return defd; });
    return xa_air_v_add_ptr_dsts(al_tail(dsts), nd);
  }
}

/// Propagates safepoint poisoning to ptr destinations derived from already-poisoned operands.
[[nodiscard]] AlVal xa_air_v_poison_ptr_dsts(auto dsts, auto poisoned) {
  if (al_is_null(dsts)) {
    return poisoned;
  } else {
    const auto d = al_head(dsts);
    const auto np = al_if(al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr")), [&]() { return xa_sb_put(xa_air_v_dst_name(d), true, poisoned); }, [&]() { return poisoned; });
    return xa_air_v_poison_ptr_dsts(al_tail(dsts), np);
  }
}

/// Rule P1 pseudo-root standing for every memory word that may hold a stored raw ptr: a safepoint poisons it like a
/// live SSA ptr, and a ptr reloaded from memory afterwards inherits that poison ("(mem)" is never an AIR SSA name).
[[nodiscard]] AlVal xa_air_v_p1_mem_key() {
  return "(mem)";
}

/// True when a store or atomic writes a live SSA ptr (a member of `defd`) into memory.
[[nodiscard]] AlVal xa_air_v_p1_stores_ptr_p(auto opstr, auto args, auto defd) {
  return al_and(
    xa_air_v_ptr_mem_store_op_p(opstr),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto v = xa_air_v_last_arg(args);
        return al_and(
          al_eq(xa_air_v_op_tag(v), al_sym("var")),
          [&]() -> AlVal {
            return xa_sb_has_p(xa_air_v_op_arg1(v), defd);
          }
        );
      }();
    }
  );
}

/// True iff every block in vector `blks[i..n)` already holds vector-form instructions.
// local
[[nodiscard]] bool xa_air_v_p1_blks_vec_p(auto blks, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (!(al_is_vec(xa_air_blk_insts(al_vec_ref(blks, i))))) {
    return false;
  } else {
    return xa_air_v_p1_blks_vec_p(blks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Normalizes list-form blocks and per-block instruction lists into flat vectors for dense P1 checking.
// local
[[nodiscard]] std::vector<AlVal> xa_air_v_p1_norm(auto src, int64_t i, int64_t n, auto acc) {
  if (al_truthy((al_is_vec(src) ? (i >= n) : al_is_null(src)))) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_if(al_is_vec(src), [&]() { return al_vec_ref(src, i); }, [&]() { return al_head(src); });
    const auto is = xa_air_blk_insts(blk);
    const auto nb = [&]() -> AlVal {
      if (al_is_vec(is)) {
        return blk;
      } else {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_list_to_vec(is),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_v_p1_norm(
      al_if(al_is_vec(src), [&]() { return src; }, [&]() { return al_tail(src); }),
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(nb, acc)
    );
  }
}

/// Runs Rule P1 verification on `fn` using dense bitsets (normalizing list-form AIR fixtures once if needed).
[[nodiscard]] AlVal xa_air_v_p1_run(auto fn, auto rpo_num, auto rstack_m, auto fn_map, auto priv_p, auto errs) {
  const auto raw = xa_air_fn_blocks(fn);
  const auto blocks = [&]() -> AlVal {
    if (al_is_vec(raw)) {
      if (xa_air_v_p1_blks_vec_p(raw, int64_t{0}, al_len(raw))) {
        return raw;
      } else {
        return xa_air_v_p1_norm(raw, int64_t{0}, al_len(raw), nullptr);
      }
    } else if (al_is_null(raw)) {
      return std::vector<AlVal>{};
    } else {
      return xa_air_v_p1_norm(raw, int64_t{0}, int64_t{0}, nullptr);
    }
  }();
  const auto nb = al_len(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  if (nb <= int64_t{0}) {
    return errs;
  } else {
    const auto c1 = xa_air_v_p1_col_all(
      xa_air_fn_params(fn),
      blocks,
      int64_t{0},
      nb,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      valtbl,
      AlMap{},
      int64_t{1},
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{2}, c1)))) {
      return errs;
    } else {
      const auto pmap = al_nth(int64_t{0}, c1);
      const auto nbits = al_nth(int64_t{1}, c1);
      const auto nw = al_fx_add(al_fx_div(al_fx_sub(nbits, int64_t{1}), int64_t{58}), int64_t{1});
      const auto zbs = al_if((nw == int64_t{1}), [&]() { return int64_t{0}; }, [&]() { return al_i64_vec_make(nw, int64_t{0}); });
      const auto b0d0 = xa_air_v_p1_bs_seed(xa_air_fn_params(fn), valtbl, pmap, zbs, nw);
      const auto b0d = xa_air_v_p1_bs_seed(xa_air_blk_params(al_at_c<0>(blocks)), valtbl, pmap, b0d0, nw);
      const auto ctx = std::vector<AlVal>{
        pmap,
        nw,
        zbs,
        blocks,
        xa_air_fn_blkidx(fn),
        fn_map,
        priv_p,
        rstack_m,
        xa_air_fn_name(fn),
      };
      const auto df = xa_air_v_p1_bs_df(
        al_list(int64_t{0}),
        ctx,
        al_vec_set(xa_air_mk_vec_fill(nb, zbs), int64_t{0}, b0d),
        xa_air_mk_vec_fill(nb, zbs),
        al_vec_set(al_i64_vec_make(nb, int64_t{0}), int64_t{0}, int64_t{1}),
        al_vec_set(al_i64_vec_make(nb, int64_t{0}), int64_t{0}, int64_t{1})
      );
      return xa_air_v_p1_bs_emit(
        blocks,
        int64_t{0},
        nb,
        rpo_num,
        al_nth(int64_t{0}, df),
        al_nth(int64_t{1}, df),
        al_nth(int64_t{2}, df),
        ctx,
        errs
      );
    }
  }
}

/// Transfers live and poisoned ptr status from CFG edge arguments to successor block parameters.
[[nodiscard]] AlVal xa_air_v_p1_edge_params(auto arg_ops, auto params, auto dout, auto pout, auto dacc, auto pacc) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return al_cons(dacc, pacc);
  } else {
    const auto aop = al_head(arg_ops);
    const auto pname = xa_air_v_param_name(al_head(params));
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
      const auto anm = xa_air_v_op_arg1(aop);
      const auto d2 = al_if((!(al_truthy(xa_sb_has_p(anm, dout)))), [&]() { return dacc; }, [&]() { return xa_sb_put(pname, true, dacc); });
      const auto p2 = al_if((!(al_truthy(xa_sb_has_p(anm, pout)))), [&]() { return pacc; }, [&]() { return xa_sb_put(pname, true, pacc); });
      return xa_air_v_p1_edge_params(al_tail(arg_ops), al_tail(params), dout, pout, d2, p2);
    } else {
      return xa_air_v_p1_edge_params(al_tail(arg_ops), al_tail(params), dout, pout, dacc, pacc);
    }
  }
}

/// Propagates Rule P1 defd and poisoned sets along outgoing CFG edges, enqueuing successors on growth.
[[nodiscard]] AlVal xa_air_v_p1_prop_edges(auto edges, auto dout, auto pout, auto blocks, auto din_m, auto pin_m, auto wl, auto in_wl, auto ordered_vars) {
  if (al_is_null(edges)) {
    return al_list(din_m, pin_m, wl, in_wl);
  } else {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto tblk = xa_air_v_blk_at(blocks, tb);
    const auto tparams = xa_air_blk_params(tblk);
    const auto dclean = xa_air_v_set_del_params(tparams, dout);
    const auto pclean = xa_air_v_set_del_params(tparams, pout);
    const auto ep = xa_air_v_p1_edge_params(arg_ops, tparams, dout, pout, dclean, pclean);
    const auto edge_d = al_head(ep);
    const auto edge_p = al_tail(ep);
    const auto old_dh = xa_sb_get(tb, din_m);
    const auto old_ph = xa_sb_get(tb, pin_m);
    const auto seen_p = (!al_is_null(old_dh));
    const auto new_d = al_if(al_is_null(seen_p), [&]() { return edge_d; }, [&]() { return xa_air_v_set_union(al_tail(old_dh), edge_d, ordered_vars); });
    const auto new_p = al_if(al_is_null(seen_p), [&]() { return edge_p; }, [&]() { return xa_air_v_set_union(al_tail(old_ph), edge_p, ordered_vars); });
    const auto changed = al_or(
      al_is_null(seen_p),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_set_grew_p(al_tail(old_dh), new_d),
          [&]() -> AlVal {
            return xa_air_v_set_grew_p(al_tail(old_ph), new_p);
          }
        );
      }
    );
    const auto wp = al_if(al_truthy(changed), [&]() { return xa_air_v_wl_push(tb, wl, in_wl); }, [&]() { return al_cons(wl, in_wl); });
    return xa_air_v_p1_prop_edges(
      al_tail(edges),
      dout,
      pout,
      blocks,
      xa_sb_put(tb, new_d, din_m),
      xa_sb_put(tb, new_p, pin_m),
      al_head(wp),
      al_tail(wp),
      ordered_vars
    );
  }
}

/// Propagates mid-block catch/call Rule P1 states (with live ptrs poisoned) to handler targets.
[[nodiscard]] AlVal xa_air_v_p1_prop_handlers(auto hstates, auto blkidx, auto blocks, auto din_m, auto pin_m, auto wl, auto in_wl, auto ordered_vars) {
  if (al_is_null(hstates)) {
    return al_list(din_m, pin_m, wl, in_wl);
  } else {
    const auto hs = al_head(hstates);
    const auto raw = al_head(hs);
    const auto hedges = al_if((al_is_pair(raw) && al_is_pair(al_head(raw)) && al_is_int(al_head(al_head(raw)))), [&]() { return raw; }, [&]() { return xa_air_v_inst_handler_edges_args(raw, blkidx, nullptr); });
    const auto res = xa_air_v_p1_prop_edges(
      hedges,
      al_nth(int64_t{1}, hs),
      al_nth(int64_t{2}, hs),
      blocks,
      din_m,
      pin_m,
      wl,
      in_wl,
      ordered_vars
    );
    return xa_air_v_p1_prop_handlers(
      al_tail(hstates),
      blkidx,
      blocks,
      al_head(res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      al_nth(int64_t{3}, res),
      ordered_vars
    );
  }
}

/// Determines whether a tailcall terminator may trigger GC, honoring callee effects and privileged nogc.
[[nodiscard]] AlVal xa_air_v_tailcall_safepoint_p(auto term, auto fn_map, auto priv_p) {
  const auto opstr = al_str(xa_air_term_op(term));
  const auto args = xa_air_term_args(term);
  const auto attrs = xa_air_term_attrs(term);
  if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
    const auto cname = xa_air_v_callee_name(args);
    if (al_is_null(cname)) {
      return true;
    } else {
      const auto callee = xa_sb_get_val(cname, fn_map);
      if (al_is_null(callee)) {
        return true;
      } else {
        const auto ceff = xa_air_fn_effects(callee);
        if (al_is_null(ceff)) {
          return nullptr;
        } else {
          return (!((ceff & int64_t{28}) == int64_t{0}));
        }
      }
    }
  } else if (al_equal(opstr, "tailcall.clo")) {
    return true;
  } else if (al_equal(opstr, "tailcall.rt")) {
    const auto ng = xa_air_v_get_attr(attrs, "nogc");
    const auto aeres = xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr);
    if (al_truthy(priv_p) &&
      (!al_is_null(ng)) &&
      (!al_is_null(al_tail(ng))) &&
      ((al_tail(aeres) & int64_t{28}) == int64_t{0})) {
      return nullptr;
    } else {
      return true;
    }
  } else {
    return nullptr;
  }
}

/// Maps a numeric heap header kind byte (8, 16, 24, 32, 48, or default) to its 3-bit runtime pointer tag.
[[nodiscard]] AlVal xa_air_v_hdr_kind_tag(auto kind) {
  if (kind == int64_t{8}) {
    return int64_t{1};
  } else if (kind == int64_t{16}) {
    return int64_t{2};
  } else if (kind == int64_t{24}) {
    return int64_t{3};
  } else if (kind == int64_t{32}) {
    return int64_t{4};
  } else if (kind == int64_t{48}) {
    return int64_t{6};
  } else {
    return int64_t{5};
  }
}

/// Validates that an allocation header's low kind byte matches a defined heap object kind.
[[nodiscard]] AlVal xa_air_v_hdr_kind_valid_p(auto kind) {
  return ((kind == int64_t{8}) ||
    (kind == int64_t{16}) ||
    (kind == int64_t{24}) ||
    (kind == int64_t{32}) ||
    (kind == int64_t{40}) ||
    (kind == int64_t{48}) ||
    (kind == int64_t{56}) ||
    (kind == int64_t{72}) ||
    (kind == int64_t{88}) ||
    (kind == int64_t{104}) ||
    (kind == int64_t{120}) ||
    (kind == int64_t{136}) ||
    (kind == int64_t{152}) ||
    (kind == int64_t{168}) ||
    (kind == int64_t{176}) ||
    (kind == int64_t{184}) ||
    (kind == int64_t{200}) ||
    (kind == int64_t{216}) ||
    (kind == int64_t{208}) ||
    (kind == int64_t{232}) ||
    (kind == int64_t{248}));
}

/// Identifies heap object header kinds that contain at least one GC-traced `val` field.
[[nodiscard]] AlVal xa_air_v_hdr_kind_has_val_p(auto kind) {
  return ((kind == int64_t{8}) ||
    (kind == int64_t{24}) ||
    (kind == int64_t{32}) ||
    (kind == int64_t{40}) ||
    (kind == int64_t{104}) ||
    (kind == int64_t{120}) ||
    (kind == int64_t{152}) ||
    (kind == int64_t{168}) ||
    (kind == int64_t{176}) ||
    (kind == int64_t{200}) ||
    (kind == int64_t{232}));
}

/// Validates that an allocation byte size satisfies the exact or minimum size rule for a heap header kind.
[[nodiscard]] AlVal xa_air_v_hdr_kind_size_ok_p(auto kind, auto sz) {
  if (kind == int64_t{8}) {
    return (sz == int64_t{24});
  } else if ((kind == int64_t{40}) || (kind == int64_t{72}) || (kind == int64_t{216})) {
    return (sz == int64_t{16});
  } else if ((kind == int64_t{168}) || (kind == int64_t{176})) {
    return (sz == int64_t{24});
  } else if ((kind == int64_t{24}) || (kind == int64_t{200})) {
    return (sz == int64_t{32});
  } else if (kind == int64_t{48}) {
    return (sz >= int64_t{24});
  } else if (kind == int64_t{32}) {
    return (sz >= int64_t{40});
  } else if (kind == int64_t{208}) {
    return (sz >= int64_t{56});
  } else if ((kind == int64_t{16}) ||
    (kind == int64_t{56}) ||
    (kind == int64_t{88}) ||
    (kind == int64_t{104}) ||
    (kind == int64_t{120}) ||
    (kind == int64_t{136}) ||
    (kind == int64_t{152}) ||
    (kind == int64_t{184}) ||
    (kind == int64_t{232}) ||
    (kind == int64_t{248})) {
    return (sz >= int64_t{16});
  } else {
    return nullptr;
  }
}

/// Identifies internal runtime header kinds whose allocation is restricted to privileged modules.
[[nodiscard]] AlVal xa_air_v_hdr_kind_priv_alloc_p(auto kind) {
  return ((kind == int64_t{24}) ||
    (kind == int64_t{32}) ||
    (kind == int64_t{168}) ||
    (kind == int64_t{176}) ||
    (kind == int64_t{200}) ||
    (kind == int64_t{208}) ||
    (kind == int64_t{232}));
}

/// Identifies header kinds with non-`val` payload fields that cannot be initialized solely via `l.alloc.fill`.
[[nodiscard]] AlVal xa_air_v_hdr_kind_no_fill_p(auto kind) {
  return al_or(
    xa_air_v_hdr_kind_priv_alloc_p(kind),
    [&]() -> AlVal {
      return ((kind == int64_t{120}) || (kind == int64_t{152}));
    }
  );
}

/// Checks whether a byte range `[off, off + width)` overlaps any GC-traced `val` field for a header kind and size.
[[nodiscard]] AlVal xa_air_v_hdr_range_hits_val_p(auto kind, auto hsz, auto off, auto width) {
  const auto end = (off + width);
  if (kind == int64_t{8}) {
    return ((off < int64_t{24}) && (end > int64_t{8}));
  } else if ((kind == int64_t{24}) ||
    (kind == int64_t{40}) ||
    (kind == int64_t{120}) ||
    (kind == int64_t{152}) ||
    (kind == int64_t{176}) ||
    (kind == int64_t{200})) {
    return ((off < int64_t{16}) && (end > int64_t{8}));
  } else if (kind == int64_t{168}) {
    return ((off < int64_t{24}) && (end > int64_t{16}));
  } else if (kind == int64_t{32}) {
    return ((off < hsz) && (end > int64_t{32}));
  } else if ((kind == int64_t{104}) || (kind == int64_t{232})) {
    return ((off < hsz) && (end > int64_t{16}));
  } else {
    return nullptr;
  }
}

/// Extracts the destination base-pointer operand from bulk, indexed, vector, or atomic write ops, or nil.
[[nodiscard]] AlVal xa_air_v_write_base_op(auto opstr, auto args) {
  if (al_equal(opstr, "l.memset") || al_equal(opstr, "l.memcpy")) {
    if (al_is_pair(args)) {
      return al_head(args);
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.storex") ||
    al_equal(opstr, "v.store") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xadd") ||
    al_equal(opstr, "l.xchg")) {
    const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
    if (al_is_pair(rem)) {
      return al_head(rem);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Generates an 8-byte-stepped list of field byte offsets up to a size limit for init checking.
[[nodiscard]] AlVal xa_air_v_seq_offs(auto off, auto lim, auto acc) {
  if (off >= lim) {
    return al_reverse(acc);
  } else {
    return xa_air_v_seq_offs(al_fx_add(off, int64_t{8}), lim, al_cons(off, acc));
  }
}

/// Computes required val field offsets to initialize before l.tag (or fill-only for large variable objects).
[[nodiscard]] AlVal xa_air_v_req_init_offsets(auto hdr) {
  if (al_is_null(hdr) ||
    (!al_is_int(hdr)) ||
    (hdr < int64_t{0}) ||
    (!(al_mod(hdr, int64_t{8}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto kind = al_mod(hdr, int64_t{256});
    const auto sz = al_div((hdr - al_mod(hdr, int64_t{256})), int64_t{256});
    if (kind == int64_t{8}) {
      return al_list(int64_t{8}, int64_t{16});
    } else if (kind == int64_t{24}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{40}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{120}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{152}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{168}) {
      return al_list(int64_t{16});
    } else if (kind == int64_t{176}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{200}) {
      return al_list(int64_t{8});
    } else if (kind == int64_t{32}) {
      if (sz > int64_t{4096}) {
        return al_list(al_sym("fill-only"));
      } else if (sz >= int64_t{40}) {
        return xa_air_v_seq_offs(int64_t{32}, sz, nullptr);
      } else {
        return nullptr;
      }
    } else if ((kind == int64_t{104}) || (kind == int64_t{232})) {
      if (sz > int64_t{4096}) {
        return al_list(al_sym("fill-only"));
      } else if (sz >= int64_t{24}) {
        return xa_air_v_seq_offs(int64_t{16}, sz, nullptr);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Verifies that every required val field offset of an l.alloc pointer was initialized before l.tag.
[[nodiscard]] AlVal xa_air_v_check_req_offs(auto req, auto wmap, auto any_p, auto pname, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_truthy(any_p) || al_is_null(req)) {
    return errs;
  } else if (al_eq(al_head(req), al_sym("fill-only"))) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      al_cat("Large variable-size val allocation ", al_cat(al_str(pname), " requires l.alloc.fill before l.tag"))
    );
  } else {
    const auto off = al_head(req);
    if (!(al_truthy(xa_sb_has_p(off, wmap)))) {
      return xa_air_v_check_req_offs(
        al_tail(req),
        wmap,
        any_p,
        pname,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(
            "l.alloc ptr ",
            al_str(pname),
            " missing val l.store init at offset ",
            xa_cat3(al_str(off), " before l.tag", "")
          )
        )
      );
    } else {
      return xa_air_v_check_req_offs(al_tail(req), wmap, any_p, pname, fn_name, blk_name, src, errs);
    }
  }
}

/// Emits diagnostics for any l.alloc pointers left untagged at a safepoint, catch edge, or exit.
[[nodiscard]] AlVal xa_air_v_emit_untagged_errs(auto keys, auto untagged, auto msg_sfx, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(keys)) {
    return errs;
  } else {
    const auto k = al_head(keys);
    if (!(al_truthy(xa_sb_has_p(k, untagged)))) {
      return xa_air_v_emit_untagged_errs(
        al_tail(keys),
        untagged,
        msg_sfx,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      return xa_air_v_emit_untagged_errs(
        al_tail(keys),
        untagged,
        msg_sfx,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat3("l.alloc result ", al_str(k), msg_sfx)
        )
      );
    }
  }
}

/// Validates constant l.alloc/l.alloc.fill size alignment, header kind validity, and header/size agreement.
[[nodiscard]] AlVal xa_air_v_check_alloc_imm_args(auto opstr, auto args, auto valtbl, auto data_map, auto priv_p, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto a2 = al_if((al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  const auto is_fill = al_equal(opstr, "l.alloc.fill");
  const auto fill_val_p = al_and(is_fill, [&]() -> AlVal { return xa_air_v_op_is_val_p(a2, valtbl, data_map); });
  const auto has_sz = al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"));
  const auto sz = al_if(al_truthy(has_sz), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(has_sz) && ((sz < int64_t{8}) || (!(al_mod(sz, int64_t{8}) == int64_t{0})))) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " constant size must be >= 8 and 8-byte aligned")
      );
    } else {
      return errs;
    }
  }();
  const auto has_hdr = al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"));
  const auto hdr = al_if(al_truthy(has_hdr), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
  if (al_is_null(has_hdr)) {
    if (al_is_null(priv_p)) {
      return xa_air_v_push_err(
        e1,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " requires constant header in unprivileged mode")
      );
    } else {
      return e1;
    }
  } else if ((hdr < int64_t{0}) || (!(al_mod(hdr, int64_t{8}) == int64_t{0}))) {
    return xa_air_v_push_err(
      e1,
      fn_name,
      blk_name,
      src,
      al_cat(opstr, " constant header must be >= 0 and multiple of 8")
    );
  } else {
    const auto kind = al_mod(hdr, int64_t{256});
    const auto hsz = al_div((hdr - kind), int64_t{256});
    const auto ea = [&]() -> AlVal {
      if (al_truthy(xa_air_v_hdr_kind_valid_p(kind))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, al_cat(" unknown header kind ", al_str(kind)))
        );
      }
    }();
    const auto ea2 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_hdr_kind_valid_p(kind)) &&
        (!(al_truthy(xa_air_v_hdr_kind_size_ok_p(kind, hsz))))) {
        return xa_air_v_push_err(
          ea,
          fn_name,
          blk_name,
          src,
          xa_cat4(opstr, " header kind ", al_str(kind), al_cat(" invalid size ", al_str(hsz)))
        );
      } else {
        return ea;
      }
    }();
    const auto eb = [&]() -> AlVal {
      if (al_truthy(has_sz) && (!(hsz == sz))) {
        return xa_air_v_push_err(
          ea2,
          fn_name,
          blk_name,
          src,
          xa_cat4(
            opstr,
            " header size ",
            al_str(hsz),
            al_cat(" does not match alloc size ", al_str(sz))
          )
        );
      } else if (al_is_null(has_sz) && al_is_null(priv_p)) {
        return xa_air_v_push_err(
          ea2,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " with constant header requires matching constant size")
        );
      } else {
        return ea2;
      }
    }();
    const auto ec = [&]() -> AlVal {
      if (al_is_null(priv_p) && al_truthy(xa_air_v_hdr_kind_priv_alloc_p(kind))) {
        return xa_air_v_push_err(
          eb,
          fn_name,
          blk_name,
          src,
          xa_cat4(opstr, " on header kind ", al_str(kind), " requires privileged module")
        );
      } else if (al_is_null(priv_p) && al_truthy(is_fill) && al_truthy(xa_air_v_hdr_kind_no_fill_p(kind))) {
        return xa_air_v_push_err(
          eb,
          fn_name,
          blk_name,
          src,
          al_cat("l.alloc.fill not allowed on mixed-layout header kind ", al_str(kind))
        );
      } else {
        return eb;
      }
    }();
    if (al_truthy(is_fill) &&
      (!al_truthy(fill_val_p)) &&
      (al_truthy(xa_air_v_hdr_kind_has_val_p(kind)) ||
        (!al_is_null(xa_air_v_req_init_offsets(hdr))))) {
      return xa_air_v_push_err(
        ec,
        fn_name,
        blk_name,
        src,
        al_cat("l.alloc.fill on GC-scanned header kind ", al_cat(al_str(kind), " requires tagged val fill operand"))
      );
    } else if (al_is_null(priv_p) &&
      al_truthy(is_fill) &&
      al_truthy(fill_val_p) &&
      (!al_truthy(xa_air_v_hdr_kind_has_val_p(kind)))) {
      return xa_air_v_push_err(
        ec,
        fn_name,
        blk_name,
        src,
        al_cat("l.alloc.fill with tagged val fill not allowed on raw header kind ", al_str(kind))
      );
    } else {
      return ec;
    }
  }
}

/// Validates writes to an untagged unprivileged allocation before `l.tag`, blocking header/OOB/raw-into-val stores.
[[nodiscard]] AlVal xa_air_v_check_untagged_store(auto opstr, auto args, auto st, auto valtbl, auto data_map, auto priv_p, auto fn_name, auto blk_name, auto src, auto emit_p, auto errs) {
  const auto mops = xa_air_v_mem_operands(args);
  const auto mty = al_nth(int64_t{0}, mops);
  const auto off_op = al_nth(int64_t{2}, mops);
  const auto val_op = al_nth(int64_t{3}, mops);
  const auto vty = xa_air_v_op_type(val_op, valtbl);
  const auto val_store_ok = al_and(
    al_or(
      al_equal(opstr, "l.store.wb"),
      [&]() -> AlVal {
        return al_or(al_is_null(mty), [&]() -> AlVal { return xa_air_v_type_is_p(mty, "val"); });
      }
    ),
    [&]() -> AlVal {
      return xa_air_v_op_is_val_p(val_op, valtbl, data_map);
    }
  );
  const auto hdr = al_head(st);
  const auto wmap = al_nth(int64_t{1}, st);
  const auto pref = al_nth(int64_t{2}, st);
  const auto has_hdr = (al_is_int(hdr) && (hdr >= int64_t{0}) && (al_mod(hdr, int64_t{8}) == int64_t{0}));
  const auto kind = al_if(al_truthy(has_hdr), [&]() { return al_mod(hdr, int64_t{256}); }, [&]() { return int64_t{-1}; });
  const auto hsz = al_if(al_truthy(has_hdr), [&]() { return al_div((hdr - kind), int64_t{256}); }, [&]() { return int64_t{0}; });
  const auto tb = [&]() -> AlVal {
    if (!al_is_null(mty)) {
      return xa_air_type_bytes(mty);
    } else if (!al_is_null(vty)) {
      return xa_air_type_bytes(vty);
    } else {
      return int64_t{8};
    }
  }();
  const auto sw = al_if((tb > int64_t{0}), [&]() { return tb; }, [&]() { return int64_t{8}; });
  if (!(al_eq(xa_air_v_op_tag(off_op), al_sym("imm-i")))) {
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(emit_p) && al_is_null(priv_p)) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " to untagged l.alloc ptr requires constant offset")
        );
      } else {
        return errs;
      }
    }();
    return al_cons(st, e1);
  } else {
    const auto off = xa_air_v_op_arg1(off_op);
    if (al_is_null(priv_p) && al_truthy(has_hdr) && ((off < int64_t{8}) || ((off + sw) > hsz))) {
      const auto e1 = [&]() -> AlVal {
        if (al_truthy(emit_p)) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(
              opstr,
              " to untagged l.alloc ptr offset ",
              al_str(off),
              " out of payload bounds"
            )
          );
        } else {
          return errs;
        }
      }();
      return al_cons(st, e1);
    } else if (al_truthy(has_hdr) && al_truthy(xa_air_v_hdr_range_hits_val_p(kind, hsz, off, sw))) {
      if (al_truthy(val_store_ok) && (sw == int64_t{8}) && (al_mod(off, int64_t{8}) == int64_t{0})) {
        return al_cons(al_list(hdr, xa_sb_put(off, true, wmap), pref), errs);
      } else {
        const auto e1 = [&]() -> AlVal {
          if (al_truthy(emit_p) && al_is_null(priv_p)) {
            return xa_air_v_push_err(
              errs,
              fn_name,
              blk_name,
              src,
              xa_cat4(
                opstr,
                " non-val or unaligned write to GC-scanned offset ",
                al_str(off),
                " of untagged l.alloc ptr"
              )
            );
          } else {
            return errs;
          }
        }();
        return al_cons(al_list(hdr, xa_air_v_set_del(off, wmap), pref), e1);
      }
    } else if (al_is_null(priv_p) && al_truthy(has_hdr) && (kind == int64_t{104}) && (off < int64_t{16})) {
      if ((off == int64_t{8}) &&
        (sw == int64_t{8}) &&
        al_truthy(xa_air_v_type_is_p(vty, "i64")) &&
        al_eq(xa_air_v_op_tag(val_op), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(val_op) >= int64_t{0}) &&
        (xa_air_v_op_arg1(val_op) <= al_div((hsz - int64_t{16}), int64_t{8}))) {
        return al_cons(al_list(hdr, xa_sb_put(al_sym("vec-len-ok"), true, wmap), pref), errs);
      } else {
        const auto e1 = [&]() -> AlVal {
          if (al_truthy(emit_p)) {
            return xa_air_v_push_err(
              errs,
              fn_name,
              blk_name,
              src,
              al_cat(opstr, " to untagged vec length at offset 8 must be constant i64 in 0..(sz-16)/8")
            );
          } else {
            return errs;
          }
        }();
        return al_cons(al_list(hdr, xa_air_v_set_del(al_sym("vec-len-ok"), wmap), pref), e1);
      }
    } else if (al_truthy(val_store_ok)) {
      return al_cons(al_list(hdr, xa_sb_put(off, true, wmap), pref), errs);
    } else {
      return al_cons(st, errs);
    }
  }
}

/// Steps through one block tracking untagged `l.alloc` pointers and checking pre-`l.tag` init and safepoint safety.
[[nodiscard]] AlVal xa_air_v_step_alloc_insts(auto insts, auto i, auto n, auto rstk, auto untagged, auto valtbl, auto data_map, auto fn_map, auto priv_p, auto ordered_vars, auto emit_p, auto fn_name, auto blk_name, auto errs) {
  if (i >= n) {
    return al_list(rstk, untagged, errs);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto args = xa_air_inst_args(inst);
    const auto dsts = xa_air_inst_dsts(inst);
    const auto src = xa_air_inst_src(inst);
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p);
    if (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) {
      const auto e0 = [&]() -> AlVal {
        if (al_truthy(emit_p)) {
          return xa_air_v_check_alloc_imm_args(
            opstr,
            args,
            valtbl,
            data_map,
            priv_p,
            fn_name,
            blk_name,
            src,
            errs
          );
        } else {
          return errs;
        }
      }();
      const auto e1 = [&]() -> AlVal {
        if (al_truthy(emit_p) && (al_len(untagged) > int64_t{0})) {
          return xa_air_v_emit_untagged_errs(
            ordered_vars,
            untagged,
            " not tagged with l.tag before safepoint",
            fn_name,
            blk_name,
            src,
            e0
          );
        } else {
          return e0;
        }
      }();
      const auto u1 = al_if(al_truthy(sp_p), [&]() { return AlMap{}; }, [&]() { return untagged; });
      const auto hdr = [&]() -> AlVal {
        if (al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
        } else {
          return nullptr;
        }
      }();
      const auto prefilled = al_and(
        al_equal(opstr, "l.alloc.fill"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(args)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(al_tail(args))),
                    [&]() -> AlVal {
                      return xa_air_v_op_is_val_p(al_nth(int64_t{2}, args), valtbl, data_map);
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto u2 = al_if(al_is_pair(dsts), [&]() { return xa_sb_put(xa_air_v_dst_name(al_head(dsts)), al_list(hdr, AlMap{}, prefilled), u1); }, [&]() { return u1; });
      return xa_air_v_step_alloc_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rstk,
        u2,
        valtbl,
        data_map,
        fn_map,
        priv_p,
        ordered_vars,
        emit_p,
        fn_name,
        blk_name,
        e1
      );
    } else if (al_equal(opstr, "l.store") ||
      al_equal(opstr, "l.store.vol") ||
      al_equal(opstr, "l.store.rel") ||
      al_equal(opstr, "l.store.sc") ||
      al_equal(opstr, "l.store.wb")) {
      const auto mops = xa_air_v_mem_operands(args);
      const auto base_op = al_nth(int64_t{1}, mops);
      const auto bnm = al_if(al_eq(xa_air_v_op_tag(base_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(base_op); }, [&]() { return nullptr; });
      const auto st = al_if(al_is_null(bnm), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(bnm, untagged); });
      if (al_is_null(st)) {
        return xa_air_v_step_alloc_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          rstk,
          untagged,
          valtbl,
          data_map,
          fn_map,
          priv_p,
          ordered_vars,
          emit_p,
          fn_name,
          blk_name,
          errs
        );
      } else {
        const auto sr = xa_air_v_check_untagged_store(
          opstr,
          args,
          st,
          valtbl,
          data_map,
          priv_p,
          fn_name,
          blk_name,
          src,
          emit_p,
          errs
        );
        const auto u1 = xa_sb_put(bnm, al_head(sr), untagged);
        return xa_air_v_step_alloc_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          rstk,
          u1,
          valtbl,
          data_map,
          fn_map,
          priv_p,
          ordered_vars,
          emit_p,
          fn_name,
          blk_name,
          al_tail(sr)
        );
      }
    } else if (al_equal(opstr, "l.tag")) {
      const auto p_op = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto t_op = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
      const auto pname = al_if(al_eq(xa_air_v_op_tag(p_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(p_op); }, [&]() { return nullptr; });
      const auto st = al_if(al_is_null(pname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(pname, untagged); });
      const auto e1 = [&]() -> AlVal {
        if (al_is_null(emit_p) || al_is_null(st)) {
          return errs;
        } else {
          const auto hdr = al_head(st);
          const auto e_tag = [&]() -> AlVal {
            if (al_is_int(hdr) &&
              (hdr >= int64_t{0}) &&
              (al_mod(hdr, int64_t{8}) == int64_t{0}) &&
              al_eq(xa_air_v_op_tag(t_op), al_sym("imm-i"))) {
              const auto kind = al_mod(hdr, int64_t{256});
              const auto exp_tg = xa_air_v_hdr_kind_tag(kind);
              const auto got_tg = xa_air_v_op_arg1(t_op);
              if (got_tg == exp_tg) {
                return errs;
              } else {
                return xa_air_v_push_err(
                  errs,
                  fn_name,
                  blk_name,
                  src,
                  xa_cat5(
                    "l.tag tag ",
                    al_str(got_tg),
                    " does not match header kind ",
                    al_str(kind),
                    al_cat(" (expected ", al_cat(al_str(exp_tg), ")"))
                  )
                );
              }
            } else {
              return errs;
            }
          }();
          const auto e_vlen = [&]() -> AlVal {
            if (al_is_null(priv_p) &&
              al_is_int(hdr) &&
              (hdr >= int64_t{0}) &&
              (al_mod(hdr, int64_t{8}) == int64_t{0}) &&
              (al_mod(hdr, int64_t{256}) == int64_t{104}) &&
              (!(al_truthy(xa_sb_has_p(al_sym("vec-len-ok"), al_nth(int64_t{1}, st)))))) {
              return xa_air_v_push_err(
                e_tag,
                fn_name,
                blk_name,
                src,
                al_cat("vec allocation ", al_cat(al_str(pname), " missing valid i64 length store at offset 8 before l.tag"))
              );
            } else {
              return e_tag;
            }
          }();
          const auto req = al_if(al_truthy(al_nth(int64_t{2}, st)), [&]() { return nullptr; }, [&]() { return xa_air_v_req_init_offsets(hdr); });
          return xa_air_v_check_req_offs(
            req,
            al_nth(int64_t{1}, st),
            al_nth(int64_t{2}, st),
            pname,
            fn_name,
            blk_name,
            src,
            e_vlen
          );
        }
      }();
      const auto u1 = al_if(al_is_null(pname), [&]() { return untagged; }, [&]() { return xa_air_v_set_del(pname, untagged); });
      return xa_air_v_step_alloc_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rstk,
        u1,
        valtbl,
        data_map,
        fn_map,
        priv_p,
        ordered_vars,
        emit_p,
        fn_name,
        blk_name,
        e1
      );
    } else {
      const auto wbase = al_if((al_truthy(emit_p) && al_is_null(priv_p)), [&]() { return xa_air_v_write_base_op(opstr, args); }, [&]() { return nullptr; });
      const auto e0 = [&]() -> AlVal {
        if ((!al_is_null(wbase)) &&
          al_eq(xa_air_v_op_tag(wbase), al_sym("var")) &&
          al_truthy(xa_sb_has_p(xa_air_v_op_arg1(wbase), untagged))) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat3("Illegal ", opstr, " on untagged l.alloc ptr before l.tag")
          );
        } else {
          return errs;
        }
      }();
      const auto is_ce = ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter"));
      const auto in_catch = (!al_is_null(xa_air_v_stack_catch_frame(rstk)));
      const auto is_catch_call = al_and(in_catch, [&]() -> AlVal { return xa_air_v_any_call_op_p(opstr); });
      const auto e1 = [&]() -> AlVal {
        if (al_truthy(emit_p) &&
          (al_truthy(sp_p) || al_truthy(is_ce) || al_truthy(is_catch_call)) &&
          (al_len(untagged) > int64_t{0})) {
          return xa_air_v_emit_untagged_errs(
            ordered_vars,
            untagged,
            ((al_truthy(is_ce) || al_truthy(is_catch_call)) ? " not tagged with l.tag before catch handler edge" : " not tagged with l.tag before safepoint"),
            fn_name,
            blk_name,
            src,
            e0
          );
        } else {
          return e0;
        }
      }();
      const auto nr = [&]() -> AlVal {
        if (al_truthy(is_ce)) {
          return al_cons(al_list(al_sym("catch"), nullptr, int64_t{0}, int64_t{0}), rstk);
        } else if ((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) {
          if (al_is_pair(rstk) &&
            al_is_pair(al_head(rstk)) &&
            al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
            return al_tail(rstk);
          } else {
            return rstk;
          }
        } else if ((!((flags & int64_t{32}) == int64_t{0})) || al_equal(opstr, "h.arena.enter")) {
          return al_cons(al_sym("arena"), rstk);
        } else if ((!((flags & int64_t{64}) == int64_t{0})) || al_equal(opstr, "h.arena.exit")) {
          if (al_is_pair(rstk) && al_eq(al_head(rstk), al_sym("arena"))) {
            return al_tail(rstk);
          } else {
            return rstk;
          }
        } else {
          return rstk;
        }
      }();
      const auto u1 = al_if(al_truthy(sp_p), [&]() { return AlMap{}; }, [&]() { return xa_air_v_set_del_dsts(dsts, untagged); });
      return xa_air_v_step_alloc_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        u1,
        valtbl,
        data_map,
        fn_map,
        priv_p,
        ordered_vars,
        emit_p,
        fn_name,
        blk_name,
        e1
      );
    }
  }
}

/// Intersects two initialized-offset maps so only offsets written on all incoming paths stay proven.
[[nodiscard]] AlVal xa_air_v_alloc_merge_wmap_loop(auto offs, auto w1, auto w2, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto off = al_head(offs);
    if (al_truthy(xa_sb_has_p(off, w1)) && al_truthy(xa_sb_has_p(off, w2))) {
      return xa_air_v_alloc_merge_wmap_loop(al_tail(offs), w1, w2, xa_sb_put(off, true, acc));
    } else {
      return xa_air_v_alloc_merge_wmap_loop(al_tail(offs), w1, w2, acc);
    }
  }
}

/// Tests equality between two initialized-offset sets for allocation dataflow convergence.
[[nodiscard]] AlVal xa_air_v_alloc_wmap_eq_p(auto w1, auto w2) {
  const auto n1 = al_len(w1);
  const auto n2 = al_len(w2);
  if (!(n1 == n2)) {
    return nullptr;
  } else if (n1 == int64_t{0}) {
    return true;
  } else {
    return (al_len(xa_air_v_alloc_merge_wmap_loop(al_map_keys(w1), w1, w2, AlMap{})) == n1);
  }
}

/// Merges two (hdr wmap prefilled) tracking records for the same untagged allocation at a CFG join.
[[nodiscard]] AlVal xa_air_v_alloc_merge_one(auto st1, auto st2) {
  const auto hdr = al_if(al_equal(al_head(st1), al_head(st2)), [&]() { return al_head(st1); }, [&]() { return nullptr; });
  const auto w1 = al_nth(int64_t{1}, st1);
  const auto w2 = al_nth(int64_t{1}, st2);
  const auto w = xa_air_v_alloc_merge_wmap_loop(al_map_keys(w1), w1, w2, AlMap{});
  const auto anyp = al_and(al_nth(int64_t{2}, st1), [&]() -> AlVal { return al_nth(int64_t{2}, st2); });
  return al_list(hdr, w, anyp);
}

/// Joins two untagged-allocation maps at a merge point, combining records for shared pointers.
[[nodiscard]] AlVal xa_air_v_alloc_merge_loop(auto keys, auto u1, auto u2, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto s1 = xa_sb_get_val(k, u1);
    const auto s2 = xa_sb_get_val(k, u2);
    if (al_is_null(s1) && al_is_null(s2)) {
      return xa_air_v_alloc_merge_loop(al_tail(keys), u1, u2, acc);
    } else if (al_is_null(s1)) {
      return xa_air_v_alloc_merge_loop(al_tail(keys), u1, u2, xa_sb_put(k, s2, acc));
    } else if (al_is_null(s2)) {
      return xa_air_v_alloc_merge_loop(al_tail(keys), u1, u2, xa_sb_put(k, s1, acc));
    } else {
      return xa_air_v_alloc_merge_loop(
        al_tail(keys),
        u1,
        u2,
        xa_sb_put(k, xa_air_v_alloc_merge_one(s1, s2), acc)
      );
    }
  }
}

/// Checks key-by-key equality between two untagged-allocation tracking maps of equal size.
[[nodiscard]] AlVal xa_air_v_alloc_eq_loop(auto keys, auto u1, auto u2) {
  if (al_is_null(keys)) {
    return true;
  } else {
    const auto k = al_head(keys);
    const auto s1 = xa_sb_get_val(k, u1);
    const auto s2 = xa_sb_get_val(k, u2);
    if (al_is_null(s1) && al_is_null(s2)) {
      return xa_air_v_alloc_eq_loop(al_tail(keys), u1, u2);
    } else if (al_is_null(s1) || al_is_null(s2)) {
      return nullptr;
    } else {
      if (al_equal(al_head(s1), al_head(s2)) &&
        al_equal(al_nth(int64_t{2}, s1), al_nth(int64_t{2}, s2)) &&
        al_truthy(xa_air_v_alloc_wmap_eq_p(al_nth(int64_t{1}, s1), al_nth(int64_t{1}, s2)))) {
        return xa_air_v_alloc_eq_loop(al_tail(keys), u1, u2);
      } else {
        return nullptr;
      }
    }
  }
}

/// Tests whether two untagged-allocation maps are identical for fixpoint termination.
[[nodiscard]] AlVal xa_air_v_alloc_eq_p(auto u1, auto u2, [[maybe_unused]] auto ordered_vars) {
  const auto n1 = al_if(al_is_null(u1), [&]() { return int64_t{0}; }, [&]() { return al_len(u1); });
  const auto n2 = al_if(al_is_null(u2), [&]() { return int64_t{0}; }, [&]() { return al_len(u2); });
  if (!(n1 == n2)) {
    return nullptr;
  } else if (n1 == int64_t{0}) {
    return true;
  } else {
    return xa_air_v_alloc_eq_loop(al_map_keys(u1), u1, u2);
  }
}

/// Transfers untagged-allocation tracking state from CFG edge arguments into successor block parameters.
[[nodiscard]] AlVal xa_air_v_alloc_edge_params(auto arg_ops, auto params, auto uout, auto acc) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return acc;
  } else {
    const auto aop = al_head(arg_ops);
    const auto pname = xa_air_v_param_name(al_head(params));
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
      const auto st = xa_sb_get_val(xa_air_v_op_arg1(aop), uout);
      if (al_is_null(st)) {
        return xa_air_v_alloc_edge_params(al_tail(arg_ops), al_tail(params), uout, acc);
      } else {
        return xa_air_v_alloc_edge_params(
          al_tail(arg_ops),
          al_tail(params),
          uout,
          xa_sb_put(pname, st, acc)
        );
      }
    } else {
      return xa_air_v_alloc_edge_params(al_tail(arg_ops), al_tail(params), uout, acc);
    }
  }
}

/// Propagates untagged-allocation tracking across outgoing CFG edges, enqueuing successors on changes.
[[nodiscard]] AlVal xa_air_v_alloc_prop_edges(auto edges, auto uout, auto blocks, auto uin_m, auto wl, auto in_wl, auto ordered_vars) {
  if (al_is_null(edges)) {
    return al_list(uin_m, wl, in_wl);
  } else {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
    const auto uclean = xa_air_v_set_del_params(tparams, uout);
    const auto edge_u = xa_air_v_alloc_edge_params(arg_ops, tparams, uout, uclean);
    const auto old_h = xa_sb_get(tb, uin_m);
    const auto new_u = [&]() -> AlVal {
      if (al_is_null(old_h)) {
        return edge_u;
      } else if (al_is_null(al_tail(old_h)) || (al_len(al_tail(old_h)) == int64_t{0})) {
        return edge_u;
      } else if (al_is_null(edge_u) || (al_len(edge_u) == int64_t{0})) {
        return al_tail(old_h);
      } else {
        return xa_air_v_alloc_merge_loop(al_map_keys(edge_u), al_tail(old_h), edge_u, al_tail(old_h));
      }
    }();
    const auto changed = (al_is_null(old_h) ||
      (!(al_truthy(xa_air_v_alloc_eq_p(al_tail(old_h), new_u, ordered_vars)))));
    const auto wp = al_if(al_truthy(changed), [&]() { return xa_air_v_wl_push(tb, wl, in_wl); }, [&]() { return al_cons(wl, in_wl); });
    return xa_air_v_alloc_prop_edges(
      al_tail(edges),
      uout,
      blocks,
      xa_sb_put(tb, new_u, uin_m),
      al_head(wp),
      al_tail(wp),
      ordered_vars
    );
  }
}

/// Forward fixpoint dataflow tracking untagged l.alloc pointers and initialized offsets across blocks.
[[nodiscard]] AlVal xa_air_v_alloc_df_loop(auto wl, auto in_wl, auto blocks, auto blkidx, auto rstack_m, auto uin_m, auto valtbl, auto data_map, auto fn_map, auto priv_p, auto ordered_vars) {
  if (al_is_null(wl)) {
    return uin_m;
  } else {
    const auto b = al_head(wl);
    const auto rem_wl = al_tail(wl);
    const auto rem_iwl = xa_air_v_set_del(b, in_wl);
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ui = [&]() -> AlVal {
      const auto h = xa_sb_get(b, uin_m);
      if (al_is_null(h)) {
        return AlMap{};
      } else {
        return al_tail(h);
      }
    }();
    const auto sres = xa_air_v_step_alloc_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      rstk,
      ui,
      valtbl,
      data_map,
      fn_map,
      priv_p,
      ordered_vars,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto uout = al_nth(int64_t{1}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto r1 = xa_air_v_alloc_prop_edges(tedges, uout, blocks, uin_m, rem_wl, rem_iwl, ordered_vars);
    return xa_air_v_alloc_df_loop(
      al_nth(int64_t{1}, r1),
      al_nth(int64_t{2}, r1),
      blocks,
      blkidx,
      rstack_m,
      al_head(r1),
      valtbl,
      data_map,
      fn_map,
      priv_p,
      ordered_vars
    );
  }
}

/// Identifies function-exiting terminators (ret, trap, h.catch-ret, tailcalls) where untagged allocs are forbidden.
[[nodiscard]] AlVal xa_air_v_alloc_exit_term_p(auto top) {
  return al_or(
    al_equal(top, "ret"),
    [&]() -> AlVal {
      return al_or(
        al_equal(top, "trap"),
        [&]() -> AlVal {
          return al_or(al_equal(top, "h.catch-ret"), [&]() -> AlVal { return xa_air_v_tailcall_op_p(top); });
        }
      );
    }
  );
}

/// Emits final allocation-initialization and untagged-pointer diagnostics across all blocks.
[[nodiscard]] AlVal xa_air_v_alloc_emit_blks(auto blocks, auto b, auto nb, auto rpo_num, auto rstack_m, auto uin_m, auto valtbl, auto data_map, auto fn_map, auto priv_p, auto ordered_vars, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto ui = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(b, rpo_num)))) {
        return AlMap{};
      } else {
        const auto h = xa_sb_get(b, uin_m);
        if (al_is_null(h)) {
          return AlMap{};
        } else {
          return al_tail(h);
        }
      }
    }();
    const auto sres = xa_air_v_step_alloc_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      rstk,
      ui,
      valtbl,
      data_map,
      fn_map,
      priv_p,
      ordered_vars,
      true,
      fn_name,
      bname,
      errs
    );
    const auto uout = al_nth(int64_t{1}, sres);
    const auto e1 = al_nth(int64_t{2}, sres);
    const auto term = xa_air_blk_term(blk);
    if ((!al_is_null(term)) &&
      al_truthy(xa_air_v_alloc_exit_term_p(al_str(xa_air_term_op(term)))) &&
      (al_len(uout) > int64_t{0})) {
      return xa_air_v_alloc_emit_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rpo_num,
        rstack_m,
        uin_m,
        valtbl,
        data_map,
        fn_map,
        priv_p,
        ordered_vars,
        fn_name,
        xa_air_v_emit_untagged_errs(
          ordered_vars,
          uout,
          al_cat(" not tagged with l.tag before ", al_str(xa_air_term_op(term))),
          fn_name,
          bname,
          xa_air_term_src(term),
          e1
        )
      );
    } else {
      return xa_air_v_alloc_emit_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rpo_num,
        rstack_m,
        uin_m,
        valtbl,
        data_map,
        fn_map,
        priv_p,
        ordered_vars,
        fn_name,
        e1
      );
    }
  }
}

/// Seeds the entry block's Rule P1 live-pointer set with any ptr-typed function or entry-block parameters.
[[nodiscard]] AlVal xa_air_v_seed_ptr_params(auto params, auto valtbl, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto vty = xa_air_v_val_type(nm, valtbl);
    const auto nacc = al_if((al_truthy(xa_air_v_type_is_p(ty, "ptr")) || al_truthy(xa_air_v_type_is_p(vty, "ptr"))), [&]() { return xa_sb_put(nm, true, acc); }, [&]() { return acc; });
    return xa_air_v_seed_ptr_params(al_tail(params), valtbl, nacc);
  }
}

/// Runs Rule P1 safepoint checking and/or l.alloc -> init -> l.tag verification as gated by flags.
[[nodiscard]] AlVal xa_air_v_check_p1_and_alloc_ext(auto fn, auto rpo_num, auto rstack_m, auto data_map, auto fn_map, auto priv_p, auto ordered_vars, auto do_p1, auto do_alloc, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto fn_name = xa_air_fn_name(fn);
  const auto e1 = al_if(al_is_null(do_p1), [&]() { return errs; }, [&]() { return xa_air_v_p1_run(fn, rpo_num, rstack_m, fn_map, priv_p, errs); });
  if (al_is_null(do_alloc)) {
    return e1;
  } else {
    const auto uin_m = xa_air_v_alloc_df_loop(
      al_list(int64_t{0}),
      xa_sb_put(int64_t{0}, true, AlMap{}),
      blocks,
      blkidx,
      rstack_m,
      xa_sb_put(int64_t{0}, AlMap{}, AlMap{}),
      valtbl,
      data_map,
      fn_map,
      priv_p,
      ordered_vars
    );
    return xa_air_v_alloc_emit_blks(
      blocks,
      int64_t{0},
      nb,
      rpo_num,
      rstack_m,
      uin_m,
      valtbl,
      data_map,
      fn_map,
      priv_p,
      ordered_vars,
      fn_name,
      e1
    );
  }
}

/// Runs both Rule P1 and allocation-lifecycle verification unconditionally on a function.
[[nodiscard]] AlVal xa_air_v_check_p1_and_alloc(auto fn, auto rpo_num, auto rstack_m, auto fn_map, auto priv_p, auto ordered_vars, auto errs) {
  return xa_air_v_check_p1_and_alloc_ext(
    fn,
    rpo_num,
    rstack_m,
    AlMap{},
    fn_map,
    priv_p,
    ordered_vars,
    true,
    true,
    errs
  );
}

/// Tests whether an SSA variable or its h.refine root has been consumed by an in-place reuse op.
[[nodiscard]] AlVal xa_air_v_var_consumed_p(auto vn, auto consumed, auto valtbl, auto blocks) {
  const auto root = xa_air_v_refine_root(vn, valtbl, blocks, AlMap{}, int64_t{0});
  return al_or(xa_sb_has_p(vn, consumed), [&]() -> AlVal { return xa_sb_has_p(root, consumed); });
}

/// Emits diagnostics when an instruction or terminator reads a value already consumed by a reuse op.
[[nodiscard]] AlVal xa_air_v_check_consumed_vars(auto vars, auto consumed, auto valtbl, auto blocks, auto emit_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(emit_p) || al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    if (al_is_null(xa_air_v_var_consumed_p(vn, consumed, valtbl, blocks))) {
      return xa_air_v_check_consumed_vars(
        al_tail(vars),
        consumed,
        valtbl,
        blocks,
        emit_p,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      return xa_air_v_check_consumed_vars(
        al_tail(vars),
        consumed,
        valtbl,
        blocks,
        emit_p,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Use of consumed value ", al_cat(al_str(vn), " after reuse op"))
        )
      );
    }
  }
}

/// Increments root SSA use counts for each variable operand after resolving through h.refine chains.
[[nodiscard]] AlVal xa_air_v_inc_use_vars(auto vars, auto valtbl, auto blocks, auto uses_m) {
  if (al_is_null(vars)) {
    return uses_m;
  } else {
    const auto root = xa_air_v_refine_root(al_head(vars), valtbl, blocks, AlMap{}, int64_t{0});
    const auto cur = xa_sb_get_val(root, uses_m);
    const auto nuses = xa_sb_put(
      root,
      al_if(al_is_null(cur), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(cur, int64_t{1}); }),
      uses_m
    );
    return xa_air_v_inc_use_vars(al_tail(vars), valtbl, blocks, nuses);
  }
}

/// Tallies non-h.refine root SSA uses across all instructions in a block for single-use uniqueness checks.
[[nodiscard]] AlVal xa_air_v_count_uses_insts(auto insts, auto i, auto n, auto valtbl, auto blocks, auto uses_m) {
  if (i >= n) {
    return uses_m;
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(inst));
    const auto nuses = al_if(al_equal(opstr, "h.refine"), [&]() { return uses_m; }, [&]() { return xa_air_v_inc_use_vars(xa_air_v_inst_vars(inst), valtbl, blocks, uses_m); });
    return xa_air_v_count_uses_insts(insts, al_fx_add(i, int64_t{1}), n, valtbl, blocks, nuses);
  }
}

/// Computes total root SSA use counts across all blocks' instructions and terminators in a function.
[[nodiscard]] AlVal xa_air_v_count_fn_uses(auto blocks, auto b, auto nb, auto valtbl, auto uses_m) {
  if (b >= nb) {
    return uses_m;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto u1 = xa_air_v_count_uses_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      valtbl,
      blocks,
      uses_m
    );
    const auto term = xa_air_blk_term(blk);
    const auto u2 = al_if(al_is_null(term), [&]() { return u1; }, [&]() { return xa_air_v_inc_use_vars(xa_air_v_term_vars(term), valtbl, blocks, u1); });
    return xa_air_v_count_fn_uses(blocks, al_fx_add(b, int64_t{1}), nb, valtbl, u2);
  }
}

/// Verifies consuming reuse ops (unique non-constant single-use operand, no same-inst reuse) and tracks consumed roots.
[[nodiscard]] AlVal xa_air_v_step_consume_insts(auto insts, auto i, auto n, auto rstk, auto consumed, auto valtbl, auto blocks, auto blkidx, auto uses_m, auto emit_p, auto fn_name, auto blk_name, auto errs, auto houts) {
  if (i >= n) {
    return al_list(rstk, consumed, errs, houts);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto args = xa_air_inst_args(inst);
    const auto dsts = xa_air_inst_dsts(inst);
    const auto src = xa_air_inst_src(inst);
    const auto e1 = xa_air_v_check_consumed_vars(
      xa_air_v_inst_vars(inst),
      consumed,
      valtbl,
      blocks,
      emit_p,
      fn_name,
      blk_name,
      src,
      errs
    );
    const auto is_cons = xa_air_v_is_consuming_p(inst);
    const auto cargs = [&]() -> AlVal {
      if ((al_equal(opstr, "call.rt") ||
          al_equal(opstr, "tailcall.rt") ||
          al_equal(opstr, "call") ||
          al_equal(opstr, "call.u") ||
          al_equal(opstr, "tailcall")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_tail(args);
      } else {
        return args;
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(emit_p) && al_truthy(is_cons)) {
        if (al_is_pair(cargs) && al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var"))) {
          const auto xnm = xa_air_v_op_arg1(al_head(cargs));
          const auto ea = [&]() -> AlVal {
            if (al_truthy(xa_air_v_chain_has_fact_loop(xnm, "unique", valtbl, blocks, AlMap{}, int64_t{0})) &&
              al_is_null(xa_air_v_val_const_origin_loop(xnm, valtbl, blocks, AlMap{}, int64_t{0}))) {
              return e1;
            } else {
              return xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                al_cat("Consuming reuse op requires unique non-constant operand on ", al_str(xnm))
              );
            }
          }();
          const auto rest_vars = xa_air_v_collect_vars_wl(al_tail(cargs), nullptr);
          const auto eb = [&]() -> AlVal {
            if (al_truthy(xa_air_v_in_list_p(xnm, rest_vars))) {
              return xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                al_cat("Consumed value ", al_cat(al_str(xnm), " reused in same instruction args"))
              );
            } else {
              return ea;
            }
          }();
          const auto root = xa_air_v_refine_root(xnm, valtbl, blocks, AlMap{}, int64_t{0});
          const auto uc = [&]() -> AlVal {
            const auto u = xa_sb_get_val(root, uses_m);
            if (al_is_null(u)) {
              return int64_t{0};
            } else {
              return u;
            }
          }();
          if (uc > int64_t{1}) {
            return xa_air_v_push_err(
              eb,
              fn_name,
              blk_name,
              src,
              al_cat("Consuming reuse op requires single-use unique operand on ", al_cat(al_str(xnm), al_cat(" (uses=", al_cat(al_str(uc), ")"))))
            );
          } else {
            return eb;
          }
        } else {
          return xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            "Consuming reuse op requires var as first operand"
          );
        }
      } else {
        return e1;
      }
    }();
    const auto c1 = xa_air_v_set_del_dsts(dsts, consumed);
    const auto c2 = [&]() -> AlVal {
      if (al_truthy(is_cons) &&
        al_is_pair(cargs) &&
        al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var"))) {
        const auto xnm = xa_air_v_op_arg1(al_head(cargs));
        const auto root = xa_air_v_refine_root(xnm, valtbl, blocks, AlMap{}, int64_t{0});
        return xa_sb_put(root, true, xa_sb_put(xnm, true, c1));
      } else {
        return c1;
      }
    }();
    const auto cf = xa_air_v_stack_catch_frame(rstk);
    const auto nh1 = [&]() -> AlVal {
      if ((!al_is_null(cf)) &&
        (!(al_is_null(al_nth(int64_t{1}, cf)))) &&
        al_truthy(xa_air_v_any_call_op_p(opstr))) {
        return al_cons(al_list(al_list(al_list(al_nth(int64_t{1}, cf), nullptr, true)), c2), houts);
      } else {
        return houts;
      }
    }();
    if ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter")) {
      const auto hes = xa_air_v_inst_handler_edges_args(args, blkidx, nullptr);
      const auto hid = al_if(al_is_pair(hes), [&]() { return al_head(al_head(hes)); }, [&]() { return nullptr; });
      return xa_air_v_step_consume_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_list(al_sym("catch"), hid, int64_t{0}, int64_t{0}), rstk),
        c2,
        valtbl,
        blocks,
        blkidx,
        uses_m,
        emit_p,
        fn_name,
        blk_name,
        e2,
        al_cons(al_list(hes, c2), nh1)
      );
    } else if ((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) {
      const auto nr = [&]() -> AlVal {
        if (al_is_pair(rstk) &&
          al_is_pair(al_head(rstk)) &&
          al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
          return al_tail(rstk);
        } else {
          return rstk;
        }
      }();
      return xa_air_v_step_consume_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        c2,
        valtbl,
        blocks,
        blkidx,
        uses_m,
        emit_p,
        fn_name,
        blk_name,
        e2,
        nh1
      );
    } else if ((!((flags & int64_t{32}) == int64_t{0})) || al_equal(opstr, "h.arena.enter")) {
      return xa_air_v_step_consume_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_sym("arena"), rstk),
        c2,
        valtbl,
        blocks,
        blkidx,
        uses_m,
        emit_p,
        fn_name,
        blk_name,
        e2,
        nh1
      );
    } else if ((!((flags & int64_t{64}) == int64_t{0})) || al_equal(opstr, "h.arena.exit")) {
      const auto nr = al_if((al_is_pair(rstk) && al_eq(al_head(rstk), al_sym("arena"))), [&]() { return al_tail(rstk); }, [&]() { return rstk; });
      return xa_air_v_step_consume_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        c2,
        valtbl,
        blocks,
        blkidx,
        uses_m,
        emit_p,
        fn_name,
        blk_name,
        e2,
        nh1
      );
    } else {
      return xa_air_v_step_consume_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rstk,
        c2,
        valtbl,
        blocks,
        blkidx,
        uses_m,
        emit_p,
        fn_name,
        blk_name,
        e2,
        nh1
      );
    }
  }
}

/// Propagates consumed-value status from CFG edge arguments to successor block parameters.
[[nodiscard]] AlVal xa_air_v_consume_edge_params(auto arg_ops, auto params, auto cout, auto valtbl, auto blocks, auto acc) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return acc;
  } else {
    const auto aop = al_head(arg_ops);
    const auto pname = xa_air_v_param_name(al_head(params));
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var")) &&
      al_truthy(xa_air_v_var_consumed_p(xa_air_v_op_arg1(aop), cout, valtbl, blocks))) {
      return xa_air_v_consume_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        cout,
        valtbl,
        blocks,
        xa_sb_put(pname, true, acc)
      );
    } else {
      return xa_air_v_consume_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        cout,
        valtbl,
        blocks,
        acc
      );
    }
  }
}

/// Propagates the may-be-consumed value set along outgoing CFG edges, enqueuing successors on growth.
[[nodiscard]] AlVal xa_air_v_consume_prop(auto edges, auto cout, auto blocks, auto cin_m, auto wl, auto in_wl, auto valtbl, auto ordered_vars) {
  if (al_is_null(edges)) {
    return al_list(cin_m, wl, in_wl);
  } else {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
    const auto cclean = xa_air_v_set_del_params(tparams, cout);
    const auto edge_c = xa_air_v_consume_edge_params(arg_ops, tparams, cout, valtbl, blocks, cclean);
    const auto old_h = xa_sb_get(tb, cin_m);
    const auto new_c = al_if(al_is_null(old_h), [&]() { return edge_c; }, [&]() { return xa_air_v_set_union(al_tail(old_h), edge_c, ordered_vars); });
    const auto changed = al_or(
      al_is_null(old_h),
      [&]() -> AlVal {
        return xa_air_v_set_grew_p(al_tail(old_h), new_c);
      }
    );
    const auto wp = al_if(al_truthy(changed), [&]() { return xa_air_v_wl_push(tb, wl, in_wl); }, [&]() { return al_cons(wl, in_wl); });
    return xa_air_v_consume_prop(
      al_tail(edges),
      cout,
      blocks,
      xa_sb_put(tb, new_c, cin_m),
      al_head(wp),
      al_tail(wp),
      valtbl,
      ordered_vars
    );
  }
}

/// Propagates mid-block consumed sets to catch handler targets along exception edges.
[[nodiscard]] AlVal xa_air_v_consume_prop_handlers(auto houts, auto blocks, auto cin_m, auto wl, auto in_wl, auto valtbl, auto ordered_vars) {
  if (al_is_null(houts)) {
    return al_list(cin_m, wl, in_wl);
  } else {
    const auto ho = al_head(houts);
    const auto res = xa_air_v_consume_prop(
      al_head(ho),
      al_nth(int64_t{1}, ho),
      blocks,
      cin_m,
      wl,
      in_wl,
      valtbl,
      ordered_vars
    );
    return xa_air_v_consume_prop_handlers(
      al_tail(houts),
      blocks,
      al_head(res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      valtbl,
      ordered_vars
    );
  }
}

/// Forward fixpoint dataflow computing may-be-consumed SSA values across all reachable blocks.
[[nodiscard]] AlVal xa_air_v_consume_df_loop(auto wl, auto in_wl, auto blocks, auto blkidx, auto rstack_m, auto cin_m, auto valtbl, auto ordered_vars) {
  if (al_is_null(wl)) {
    return cin_m;
  } else {
    const auto b = al_head(wl);
    const auto rem_wl = al_tail(wl);
    const auto rem_iwl = xa_air_v_set_del(b, in_wl);
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ci = [&]() -> AlVal {
      const auto h = xa_sb_get(b, cin_m);
      if (al_is_null(h)) {
        return AlMap{};
      } else {
        return al_tail(h);
      }
    }();
    const auto sres = xa_air_v_step_consume_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      rstk,
      ci,
      valtbl,
      blocks,
      blkidx,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto orstk = al_head(sres);
    const auto cout = al_nth(int64_t{1}, sres);
    const auto houts0 = al_nth(int64_t{3}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto cf = xa_air_v_stack_catch_frame(orstk);
    const auto houts = [&]() -> AlVal {
      if ((!al_is_null(term)) &&
        (!al_is_null(cf)) &&
        (!(al_is_null(al_nth(int64_t{1}, cf)))) &&
        al_equal(al_str(xa_air_term_op(term)), "h.catch-ret")) {
        return al_cons(al_list(al_list(al_list(al_nth(int64_t{1}, cf), nullptr, true)), cout), houts0);
      } else {
        return houts0;
      }
    }();
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto p1 = xa_air_v_consume_prop(
      tedges,
      cout,
      blocks,
      cin_m,
      rem_wl,
      rem_iwl,
      valtbl,
      ordered_vars
    );
    const auto p2 = xa_air_v_consume_prop_handlers(
      houts,
      blocks,
      al_head(p1),
      al_nth(int64_t{1}, p1),
      al_nth(int64_t{2}, p1),
      valtbl,
      ordered_vars
    );
    return xa_air_v_consume_df_loop(
      al_nth(int64_t{1}, p2),
      al_nth(int64_t{2}, p2),
      blocks,
      blkidx,
      rstack_m,
      al_head(p2),
      valtbl,
      ordered_vars
    );
  }
}

/// Emits final use-after-consume and reuse-precondition diagnostics across all blocks.
[[nodiscard]] AlVal xa_air_v_consume_emit_blks(auto blocks, auto b, auto nb, auto rpo_num, auto rstack_m, auto cin_m, auto valtbl, auto blkidx, auto uses_m, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto rh = xa_sb_get(b, rstack_m);
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto ci = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(b, rpo_num)))) {
        return AlMap{};
      } else {
        const auto h = xa_sb_get(b, cin_m);
        if (al_is_null(h)) {
          return AlMap{};
        } else {
          return al_tail(h);
        }
      }
    }();
    const auto sres = xa_air_v_step_consume_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      rstk,
      ci,
      valtbl,
      blocks,
      blkidx,
      uses_m,
      true,
      fn_name,
      bname,
      errs,
      nullptr
    );
    const auto cout = al_nth(int64_t{1}, sres);
    const auto e1 = al_nth(int64_t{2}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return e1;
      } else {
        return xa_air_v_check_consumed_vars(
          xa_air_v_term_vars(term),
          cout,
          valtbl,
          blocks,
          true,
          fn_name,
          bname,
          xa_air_term_src(term),
          e1
        );
      }
    }();
    return xa_air_v_consume_emit_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rpo_num,
      rstack_m,
      cin_m,
      valtbl,
      blkidx,
      uses_m,
      fn_name,
      e2
    );
  }
}

/// Runs consume-on-reuse dataflow and error emission using a precomputed root use-count map.
[[nodiscard]] AlVal xa_air_v_check_consume_uses(auto fn, auto rpo_num, auto rstack_m, auto ordered_vars, auto uses_m, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto fn_name = xa_air_fn_name(fn);
  const auto cin_m = xa_air_v_consume_df_loop(
    al_list(int64_t{0}),
    xa_sb_put(int64_t{0}, true, AlMap{}),
    blocks,
    blkidx,
    rstack_m,
    xa_sb_put(int64_t{0}, AlMap{}, AlMap{}),
    valtbl,
    ordered_vars
  );
  return xa_air_v_consume_emit_blks(
    blocks,
    int64_t{0},
    nb,
    rpo_num,
    rstack_m,
    cin_m,
    valtbl,
    blkidx,
    uses_m,
    fn_name,
    errs
  );
}

/// Counts root SSA uses and runs full consume-on-reuse verification on a function.
[[nodiscard]] AlVal xa_air_v_check_consume(auto fn, auto rpo_num, auto rstack_m, auto ordered_vars, auto errs) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto uses_m = xa_air_v_count_fn_uses(blocks, int64_t{0}, nb, valtbl, AlMap{});
  return xa_air_v_check_consume_uses(fn, rpo_num, rstack_m, ordered_vars, uses_m, errs);
}

