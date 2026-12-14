// [Alien pure view (cpp) | 133 fns, 0 structs | 1 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_acr_cfg_local_lbl_p(auto lbl);

/// Compare internal label prefixes without allocating slices for every audit or branch.
[[nodiscard]] AlVal xa_acr_p_starts_with_p(auto s, auto pfx) {
  return (al_is_str(s) && al_string_eq_at(s, int64_t{0}, pfx));
}

/// Index of the last "/" in nm at or before byte i, or -1 when nm has no module qualifier there.
// local
[[nodiscard]] AlVal xa_acr_p_last_slash(auto nm, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(nm, i) == int64_t{47}) {
    return i;
  } else {
    return xa_acr_p_last_slash(nm, al_fx_sub(i, int64_t{1}));
  }
}

/// Base name of a possibly module-qualified AIR function name: the part after its last "/"
/// (`acr_net/__acr_rt_tcp_listen` -> `__acr_rt_tcp_listen`).
// local
[[nodiscard]] AlVal xa_acr_p_base_name(auto nm) {
  const auto i = xa_acr_p_last_slash(nm, al_fx_sub(al_len(nm), int64_t{1}));
  if (i < int64_t{0}) {
    return nm;
  } else {
    return al_sub(nm, al_fx_add(i, int64_t{1}), al_len(nm));
  }
}

/// Map a hook stub name to its (rt_acr_* routine, capability, exact arity) triple, or nil. Only a base name
/// that is exactly `__acr_rt_<hook>` (optionally module-qualified) is a hook: `my__acr_rt_tcp_close` and the
/// retired raw-i64 `__acr_rt_epoll_wait_fd` stay ordinary functions. The capability is the one the trusted stubs
/// declare (lib/acr_supervisor.aln: !actors, lib/acr_net.aln: !io, or the list ("io" "fs-ro") for the file
/// transfer hook, which opens paths) and the arity is the rt_acr_* routine's. Every routine here takes and
/// returns tagged vals only.
// local
[[nodiscard]] AlVal xa_acr_p_hook_info(auto nm) {
  if (!al_is_str(nm)) {
    return nullptr;
  } else {
    const auto b = xa_acr_p_base_name(nm);
    if (al_equal(b, "__acr_rt_link")) {
      return al_list("rt_acr_link", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_unlink")) {
      return al_list("rt_acr_unlink", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_pid_alive")) {
      return al_list("rt_acr_pid_alive", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_trap_exit")) {
      return al_list("rt_acr_trap_exit", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_exit_signal")) {
      return al_list("rt_acr_exit_signal", "actors", int64_t{2});
    } else if (al_equal(b, "__acr_rt_demonitor")) {
      return al_list("rt_acr_demonitor", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_make_ref")) {
      return al_list("rt_acr_make_ref", "actors", int64_t{0});
    } else if (al_equal(b, "__acr_rt_monotonic_ns")) {
      return al_list("rt_acr_monotonic_ns", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp_listen")) {
      return al_list("rt_acr_tcp_listen", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp_listen_reuseport")) {
      return al_list("rt_acr_tcp_listen_reuseport", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp_accept")) {
      return al_list("rt_acr_tcp_accept", "io", int64_t{2});
    } else if (al_equal(b, "__acr_rt_tcp_connect")) {
      return al_list("rt_acr_tcp_connect", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_tcp_read")) {
      return al_list("rt_acr_tcp_read", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_tcp_write")) {
      return al_list("rt_acr_tcp_write", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_tcp_sendfile")) {
      return al_list("rt_acr_tcp_sendfile", al_list("io", "fs-ro"), int64_t{3});
    } else if (al_equal(b, "__acr_rt_tcp_close")) {
      return al_list("rt_acr_tcp_close", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp_peer_addr")) {
      return al_list("rt_acr_tcp_peer_addr", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_signal_arm")) {
      return al_list("rt_acr_signal_arm", "io", int64_t{0});
    } else if (al_equal(b, "__acr_rt_signal_wait")) {
      return al_list("rt_acr_signal_wait", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp_owner_cas")) {
      return al_list("rt_acr_tcp_owner_cas", "io", int64_t{4});
    } else if (al_equal(b, "__acr_rt_tcp6_listen")) {
      return al_list("rt_acr_tcp6_listen", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp6_listen_reuseport")) {
      return al_list("rt_acr_tcp6_listen_reuseport", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_tcp6_connect")) {
      return al_list("rt_acr_tcp6_connect", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_udp_bind")) {
      return al_list("rt_acr_udp_bind", "io", int64_t{2});
    } else if (al_equal(b, "__acr_rt_udp_send_to")) {
      return al_list("rt_acr_udp_send_to", "io", int64_t{5});
    } else if (al_equal(b, "__acr_rt_udp_recv_from")) {
      return al_list("rt_acr_udp_recv_from", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_udp_recv_batch")) {
      return al_list("rt_acr_udp_recv_batch", "io", int64_t{4});
    } else if (al_equal(b, "__acr_rt_udp_send_batch")) {
      return al_list("rt_acr_udp_send_batch", "io", int64_t{5});
    } else if (al_equal(b, "__acr_rt_udp_set_gro")) {
      return al_list("rt_acr_udp_set_gro", "io", int64_t{2});
    } else if (al_equal(b, "__acr_rt_udp_send_gso")) {
      return al_list("rt_acr_udp_send_gso", "io", int64_t{6});
    } else if (al_equal(b, "__acr_rt_udp_recv_gro")) {
      return al_list("rt_acr_udp_recv_gro", "io", int64_t{3});
    } else if (al_equal(b, "__acr_rt_udp_close")) {
      return al_list("rt_acr_udp_close", "io", int64_t{1});
    } else if (al_equal(b, "__acr_rt_recv_i64_vec")) {
      return al_list("rt_acr_recv_i64_vec", "actors", int64_t{1});
    } else if (al_equal(b, "__acr_rt_recv_f64_vec")) {
      return al_list("rt_acr_recv_f64_vec", "actors", int64_t{1});
    } else {
      return nullptr;
    }
  }
}

/// Map a direct call/tailcall target to the hook triple of a stub that xa-acr-p-fn-name-set approved, or nil
/// for an ordinary function (user-fns maps ordinary functions to t and approved stubs to their triple).
// local
[[nodiscard]] AlVal xa_acr_p_rewrite_link_hook(auto nm, auto user_fns) {
  if (al_is_str(nm)) {
    const auto v = xa_sb_get_val(nm, user_fns);
    if (al_is_pair(v)) {
      return v;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return t iff AIR type ty (a string or symbol) is the tagged `val` representation.
// local
[[nodiscard]] AlVal xa_acr_p_val_type_p(auto ty) {
  return ((!al_is_null(ty)) && al_equal(al_str(ty), "val"));
}

/// Return t iff every parameter entry in params is AIR type `val` (no raw i64/f64/ptr representation).
// local
[[nodiscard]] AlVal xa_acr_p_all_val_params_p(auto params) {
  if (al_is_null(params)) {
    return true;
  } else if (!al_is_pair(params)) {
    return nullptr;
  } else if (al_truthy(xa_acr_p_val_type_p(xa_air_v_param_type(al_head(params))))) {
    return xa_acr_p_all_val_params_p(al_tail(params));
  } else {
    return nullptr;
  }
}

/// Return t iff every call-site operand in ops is a `val` SSA value or a nil/t/symbol/string immediate; raw
/// i64/f64 immediates and imm-data words fail, since a hook's rt_acr_* routine reads tagged words only.
// local
[[nodiscard]] AlVal xa_acr_p_all_val_ops_p(auto ops, auto valtbl) {
  if (al_is_null(ops)) {
    return true;
  } else if (!al_is_pair(ops)) {
    return nullptr;
  } else if ((!(al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("imm-data")))) &&
    al_truthy(xa_acr_p_val_type_p(xa_air_v_op_type(al_head(ops), valtbl)))) {
    return xa_acr_p_all_val_ops_p(al_tail(ops), valtbl);
  } else {
    return nullptr;
  }
}

/// Return t iff an instruction's destination list is empty or one `val`, the only shapes a val-returning
/// rt_acr_* routine can fill.
// local
[[nodiscard]] AlVal xa_acr_p_val_dsts_p(auto dsts) {
  return al_or(
    al_is_null(dsts),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(dsts),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(dsts)),
            [&]() -> AlVal {
              return xa_acr_p_val_type_p(xa_air_v_dst_type(al_head(dsts)));
            }
          );
        }
      );
    }
  );
}

/// Return t iff a function return list rets is exactly one `val`.
// local
[[nodiscard]] AlVal xa_acr_p_val_rets_p(auto rets) {
  return al_and(
    al_is_pair(rets),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(rets)),
        [&]() -> AlVal {
          return xa_acr_p_val_type_p(al_head(rets));
        }
      );
    }
  );
}

/// Runtime capabilities required by hook triple hk under a module `--caps` allowlist: TCP/TCP6/UDP hooks
/// perform socket I/O and require `net` in addition to the stub's declared `!io` / `!fs-ro` capabilities.
// local
[[nodiscard]] AlVal xa_acr_p_hook_mod_caps(auto hk) {
  const auto rt = al_nth(int64_t{0}, hk);
  const auto sc = al_nth(int64_t{1}, hk);
  if (al_equal(rt, "rt_acr_tcp_sendfile")) {
    return al_list("io", "net", "fs-ro");
  } else if (al_truthy(xa_acr_p_starts_with_p(rt, "rt_acr_tcp")) ||
    al_truthy(xa_acr_p_starts_with_p(rt, "rt_acr_udp"))) {
    return al_list("io", "net");
  } else if (al_is_pair(sc)) {
    return sc;
  } else {
    return al_list(sc);
  }
}

/// First capability in cs not permitted by `--caps` allowlist allowed, or nil when every capability holds.
// local
[[nodiscard]] AlVal xa_acr_p_first_missing_cap(auto cs, auto allowed) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_is_null(xa_cap_allowed_p(al_head(cs), allowed))) {
    return al_head(cs);
  } else {
    return xa_acr_p_first_missing_cap(al_tail(cs), allowed);
  }
}

/// Fail closed unless a direct call/tailcall of hook hk passes the module `--caps` allowlist, passes exactly
/// hk's arity of `val` operands and (for a call) binds at most one `val` (for a tailcall dsts-ok-p says the
/// caller returns one `val`), so the rt_acr_* routine never bypasses `--caps`, reads an unset argument register,
/// or returns into the wrong register class.
// local
[[nodiscard]] AlVal xa_acr_p_check_hook_site(auto hk, auto tgt, auto ops, auto dsts_ok_p, auto valtbl, auto fn_name, auto opstr) {
  if (al_is_pair(al_tail(al_tail(al_tail(hk))))) {
    throw std::runtime_error(al_str(al_cat("Capability error in ", fn_name, ": ", tgt, " requires capability ", al_nth(int64_t{3}, hk))));
  } else if (!(xa_list_len(ops) == al_nth(int64_t{2}, hk))) {
    throw std::runtime_error(al_str(al_cat("acr-pass: hook stub ", tgt, " called with ", al_str(xa_list_len(ops)), " argument(s) in ", fn_name, " (", opstr, "), expected ", al_str(al_nth(int64_t{2}, hk)))));
  } else if (!(al_truthy(xa_acr_p_all_val_ops_p(ops, valtbl)))) {
    throw std::runtime_error(al_str(al_cat("acr-pass: hook stub ", tgt, " called with a non-val argument in ", fn_name, " (", opstr, ")")));
  } else if (!al_truthy(dsts_ok_p)) {
    throw std::runtime_error(al_str(al_cat("acr-pass: hook stub ", tgt, " result is not a single val in ", fn_name, " (", opstr, ")")));
  } else {
    return true;
  }
}

/// Fold the capability bits of hook capability names cs onto acc (tail-recursive).
// local
[[nodiscard]] AlVal xa_acr_p_hook_cap_mask_acc(auto cs, auto acc) {
  if (al_is_pair(cs)) {
    return xa_acr_p_hook_cap_mask_acc(al_tail(cs), (acc | xa_air_cap_bit(al_head(cs))));
  } else {
    return acc;
  }
}

/// Capability bitmask of a hook capability field: one capability name, or a list of names that must all hold.
// local
[[nodiscard]] AlVal xa_acr_p_hook_cap_mask(auto c) {
  if (al_is_null(c)) {
    return int64_t{0};
  } else if (al_is_pair(c)) {
    return xa_acr_p_hook_cap_mask_acc(c, int64_t{0});
  } else {
    return xa_air_cap_bit(c);
  }
}

/// Append " !<name>" for every remaining hook capability name in cs onto acc (tail-recursive).
// local
[[nodiscard]] AlVal xa_acr_p_hook_cap_str_acc(auto cs, auto acc) {
  if (al_is_pair(cs)) {
    return xa_acr_p_hook_cap_str_acc(al_tail(cs), xa_cat3(acc, " !", al_head(cs)));
  } else {
    return acc;
  }
}

/// Display form ("io" or "io !fs-ro") of a hook capability field for diagnostics.
// local
[[nodiscard]] AlVal xa_acr_p_hook_cap_str(auto c) {
  if (al_is_null(c)) {
    return "";
  } else if (al_is_pair(c)) {
    return xa_acr_p_hook_cap_str_acc(al_tail(c), al_head(c));
  } else {
    return c;
  }
}

/// Prefix the hook capability attribute ((cap <c>), or (caps <mask>) for a multi-capability hook) to a
/// rewritten call.rt/tailcall.rt attribute list, so the final AIR verification still requires the caller to
/// hold every capability the replaced stub call needed.
// local
[[nodiscard]] AlVal xa_acr_p_hook_attrs(auto attrs, auto hk) {
  if (al_is_pair(al_nth(int64_t{1}, hk))) {
    return al_cons(al_list("caps", xa_acr_p_hook_cap_mask(al_nth(int64_t{1}, hk))), attrs);
  } else {
    return al_cons(al_list("cap", al_nth(int64_t{1}, hk)), attrs);
  }
}

/// Strip the internal __xa_b_ builtin-alias prefix when present.
// local
[[nodiscard]] AlVal xa_acr_p_strip_b_pfx(auto nm) {
  if (al_is_str(nm) &&
    (al_len(nm) >= int64_t{7}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "__xa_b_")) {
    return al_sub(nm, int64_t{7}, al_len(nm));
  } else {
    return nm;
  }
}

/// Return t iff rt-name is a stock runtime routine forbidden under the ACR green-actor runtime.
// local
[[nodiscard]] AlVal xa_acr_p_forbidden_rt_p(auto nm) {
  return (al_equal(nm, "rt_b_xa_jit_call") ||
    al_equal(nm, "rt_b_xa_jit_sandbox") ||
    al_equal(nm, "rt_b_xa_jit_sandbox_stats") ||
    al_equal(nm, "rt_b_xa_jit_sandbox_isolated") ||
    al_equal(nm, "rt_b_mmap_file"));
}

/// Return t iff lbl is a stock builtin-closure label forbidden under the ACR runtime.
// local
[[nodiscard]] AlVal xa_acr_p_forbidden_clo_p(auto lbl) {
  return (al_equal(lbl, "rt_clo_xa_jit_call") ||
    al_equal(lbl, "rt_clo_xa_jit_sandbox") ||
    al_equal(lbl, "rt_clo_xa_jit_sandbox_stats") ||
    al_equal(lbl, "rt_clo_xa_jit_sandbox_isolated") ||
    al_equal(lbl, "rt_clo_mmap_file"));
}

/// Return t iff bare builtin name nm (after stripping __xa_b_) is forbidden under ACR.
// local
[[nodiscard]] AlVal xa_acr_p_forbidden_bare_p(auto nm) {
  return (al_equal(nm, "xa-jit-call") ||
    al_equal(nm, "xa-jit-sandbox") ||
    al_equal(nm, "xa-jit-sandbox-stats") ||
    al_equal(nm, "xa-jit-sandbox-isolated") ||
    al_equal(nm, "mmap-file"));
}

/// Return t iff symbol/label nm is a forbidden rt_b_* or rt_clo_* runtime label.
// local
[[nodiscard]] AlVal xa_acr_p_forbidden_sym_p(auto nm) {
  return al_and(
    xa_acr_p_starts_with_p(nm, "rt_"),
    [&]() -> AlVal {
      return al_or(xa_acr_p_forbidden_rt_p(nm), [&]() -> AlVal { return xa_acr_p_forbidden_clo_p(nm); });
    }
  );
}

/// Map a stock actor, dirty-I/O or clock (vDSO) call.rt/tailcall.rt target to its rt_acr_* replacement, or nil.
// local
[[nodiscard]] AlVal xa_acr_p_rewrite_actor_rt(auto nm) {
  if (al_equal(nm, "rt_b_self")) {
    return "rt_acr_self";
  } else if (al_equal(nm, "rt_b_spawn")) {
    return "rt_acr_spawn";
  } else if (al_equal(nm, "rt_b_send")) {
    return "rt_acr_send";
  } else if (al_equal(nm, "rt_b_recv")) {
    return "rt_acr_recv";
  } else if (al_equal(nm, "rt_b_recv_timeout")) {
    return "rt_acr_recv_timeout";
  } else if (al_equal(nm, "rt_b_recv_deadline")) {
    return "rt_acr_recv_deadline";
  } else if (al_equal(nm, "rt_b_recv_mbox_raw")) {
    return "rt_acr_recv_mbox_raw";
  } else if (al_equal(nm, "rt_b_monitor")) {
    return "rt_acr_monitor";
  } else if (al_equal(nm, "rt_b_read_file")) {
    return "rt_acr_io_read_file";
  } else if (al_equal(nm, "rt_b_write_file")) {
    return "rt_acr_io_write_file";
  } else if (al_equal(nm, "rt_b_append_file")) {
    return "rt_acr_io_append_file";
  } else if (al_equal(nm, "rt_b_bytes_write_file")) {
    return "rt_acr_io_bytes_write_file";
  } else if (al_equal(nm, "rt_b_fd_flock")) {
    return "rt_acr_io_fd_flock";
  } else if (al_equal(nm, "rt_b_fd_fdatasync")) {
    return "rt_acr_io_fd_fdatasync";
  } else if (al_equal(nm, "rt_b_fd_fsync_dir")) {
    return "rt_acr_io_fd_fsync_dir";
  } else if (al_equal(nm, "rt_b_sys_stat")) {
    return "rt_acr_io_sys_stat";
  } else if (al_equal(nm, "rt_b_sys_mkdir")) {
    return "rt_acr_io_sys_mkdir";
  } else if (al_equal(nm, "rt_b_sys_rename")) {
    return "rt_acr_io_sys_rename";
  } else if (al_equal(nm, "rt_b_sys_unlink")) {
    return "rt_acr_io_sys_unlink";
  } else if (al_equal(nm, "rt_b_read_line")) {
    return "rt_acr_io_read_line";
  } else if (al_equal(nm, "rt_b_sys_exec")) {
    return "rt_acr_io_sys_exec";
  } else if (al_equal(nm, "rt_b_proc_spawn")) {
    return "rt_acr_io_proc_spawn";
  } else if (al_equal(nm, "rt_b_proc_write")) {
    return "rt_acr_io_proc_write";
  } else if (al_equal(nm, "rt_b_proc_read_line")) {
    return "rt_acr_io_proc_read_line";
  } else if (al_equal(nm, "rt_b_proc_wait")) {
    return "rt_acr_io_proc_wait";
  } else if (al_equal(nm, "rt_b_sys_lstat")) {
    return "rt_acr_io_sys_lstat";
  } else if (al_equal(nm, "rt_b_sys_readlink")) {
    return "rt_acr_io_sys_readlink";
  } else if (al_equal(nm, "rt_b_sys_getcwd")) {
    return "rt_acr_io_sys_getcwd";
  } else if (al_equal(nm, "rt_b_sys_readdir")) {
    return "rt_acr_io_sys_readdir";
  } else if (al_equal(nm, "rt_b_unix_listen")) {
    return "rt_acr_unix_listen";
  } else if (al_equal(nm, "rt_b_unix_connect")) {
    return "rt_acr_unix_connect";
  } else if (al_equal(nm, "rt_b_unix_accept")) {
    return "rt_acr_unix_accept";
  } else if (al_equal(nm, "rt_b_unix_read_line")) {
    return "rt_acr_unix_read_line";
  } else if (al_equal(nm, "rt_b_unix_read_line_bounded")) {
    return "rt_acr_unix_read_line_bounded";
  } else if (al_equal(nm, "rt_b_unix_write")) {
    return "rt_acr_unix_write";
  } else if (al_equal(nm, "rt_b_unix_write_bounded")) {
    return "rt_acr_unix_write_bounded";
  } else if (al_equal(nm, "rt_b_unix_close")) {
    return "rt_acr_unix_close";
  } else if (al_equal(nm, "rt_b_future")) {
    return "rt_acr_future";
  } else if (al_equal(nm, "rt_b_force")) {
    return "rt_acr_force";
  } else if (al_equal(nm, "rt_b_pmap")) {
    return "rt_acr_pmap";
  } else if (al_equal(nm, "rt_b_pmap_vec")) {
    return "rt_acr_pmap_vec";
  } else if (al_equal(nm, "rt_b_pfold")) {
    return "rt_acr_pfold";
  } else if (al_equal(nm, "rt_b_par_run")) {
    return "rt_acr_par_run";
  } else if (al_equal(nm, "rt_b_node_listen")) {
    return "rt_acr_node_listen";
  } else if (al_equal(nm, "rt_b_node_connect")) {
    return "rt_acr_node_connect";
  } else if (al_equal(nm, "rt_b_shm_ring_call")) {
    return "rt_acr_io_shm_ring_call";
  } else if (al_equal(nm, "rt_b_sys_time_ns")) {
    return "rt_acr_sys_time_ns";
  } else if (al_equal(nm, "rt_b_sys_wall_seconds")) {
    return "rt_acr_sys_wall_seconds";
  } else {
    return nullptr;
  }
}

/// Map a stock actor or dirty-I/O h.clo.new target (bare, __xa_b_*, rt_b_*, or rt_clo_*) to __acr_b_*, or nil.
// local
[[nodiscard]] AlVal xa_acr_p_rewrite_actor_clo(auto nm) {
  const auto s = xa_acr_p_strip_b_pfx(nm);
  if (al_equal(s, "self") || al_equal(s, "rt_b_self") || al_equal(s, "rt_clo_self")) {
    return "__acr_b_self";
  } else if (al_equal(s, "spawn") || al_equal(s, "rt_b_spawn") || al_equal(s, "rt_clo_spawn")) {
    return "__acr_b_spawn";
  } else if (al_equal(s, "send") || al_equal(s, "rt_b_send") || al_equal(s, "rt_clo_send")) {
    return "__acr_b_send";
  } else if (al_equal(s, "recv") || al_equal(s, "rt_b_recv") || al_equal(s, "rt_clo_recv")) {
    return "__acr_b_recv";
  } else if (al_equal(s, "recv-timeout") ||
    al_equal(s, "recv_timeout") ||
    al_equal(s, "rt_b_recv_timeout") ||
    al_equal(s, "rt_clo_recv_timeout")) {
    return "__acr_b_recv_timeout";
  } else if (al_equal(s, "__xa_recv_mbox_raw") ||
    al_equal(s, "recv-mbox-raw") ||
    al_equal(s, "recv_mbox_raw") ||
    al_equal(s, "rt_b_recv_mbox_raw") ||
    al_equal(s, "rt_clo_recv_mbox_raw")) {
    return "__acr_b_recv_mbox_raw";
  } else if (al_equal(s, "monitor") || al_equal(s, "rt_b_monitor") || al_equal(s, "rt_clo_monitor")) {
    return "__acr_b_monitor";
  } else if (al_equal(s, "read-file") ||
    al_equal(s, "read_file") ||
    al_equal(s, "rt_b_read_file") ||
    al_equal(s, "rt_clo_read_file")) {
    return "__acr_b_read_file";
  } else if (al_equal(s, "write-file") ||
    al_equal(s, "write_file") ||
    al_equal(s, "rt_b_write_file") ||
    al_equal(s, "rt_clo_write_file")) {
    return "__acr_b_write_file";
  } else if (al_equal(s, "append-file") ||
    al_equal(s, "append_file") ||
    al_equal(s, "rt_b_append_file") ||
    al_equal(s, "rt_clo_append_file")) {
    return "__acr_b_append_file";
  } else if (al_equal(s, "bytes-write-file") ||
    al_equal(s, "bytes_write_file") ||
    al_equal(s, "rt_b_bytes_write_file") ||
    al_equal(s, "rt_clo_bytes_write_file")) {
    return "__acr_b_bytes_write_file";
  } else if (al_equal(s, "fd-flock") ||
    al_equal(s, "fd_flock") ||
    al_equal(s, "rt_b_fd_flock") ||
    al_equal(s, "rt_clo_fd_flock")) {
    return "__acr_b_fd_flock";
  } else if (al_equal(s, "fd-fdatasync") ||
    al_equal(s, "fd_fdatasync") ||
    al_equal(s, "rt_b_fd_fdatasync") ||
    al_equal(s, "rt_clo_fd_fdatasync")) {
    return "__acr_b_fd_fdatasync";
  } else if (al_equal(s, "fd-fsync-dir") ||
    al_equal(s, "fd_fsync_dir") ||
    al_equal(s, "rt_b_fd_fsync_dir") ||
    al_equal(s, "rt_clo_fd_fsync_dir")) {
    return "__acr_b_fd_fsync_dir";
  } else if (al_equal(s, "sys-stat") ||
    al_equal(s, "sys_stat") ||
    al_equal(s, "rt_b_sys_stat") ||
    al_equal(s, "rt_clo_sys_stat")) {
    return "__acr_b_sys_stat";
  } else if (al_equal(s, "sys-mkdir") ||
    al_equal(s, "sys_mkdir") ||
    al_equal(s, "rt_b_sys_mkdir") ||
    al_equal(s, "rt_clo_sys_mkdir")) {
    return "__acr_b_sys_mkdir";
  } else if (al_equal(s, "sys-rename") ||
    al_equal(s, "sys_rename") ||
    al_equal(s, "rt_b_sys_rename") ||
    al_equal(s, "rt_clo_sys_rename")) {
    return "__acr_b_sys_rename";
  } else if (al_equal(s, "sys-unlink") ||
    al_equal(s, "sys_unlink") ||
    al_equal(s, "rt_b_sys_unlink") ||
    al_equal(s, "rt_clo_sys_unlink")) {
    return "__acr_b_sys_unlink";
  } else if (al_equal(s, "read-line") ||
    al_equal(s, "read_line") ||
    al_equal(s, "rt_b_read_line") ||
    al_equal(s, "rt_clo_read_line")) {
    return "__acr_b_read_line";
  } else if (al_equal(s, "sys-exec") ||
    al_equal(s, "sys_exec") ||
    al_equal(s, "rt_b_sys_exec") ||
    al_equal(s, "rt_clo_sys_exec")) {
    return "__acr_b_sys_exec";
  } else if (al_equal(s, "proc-spawn") ||
    al_equal(s, "proc_spawn") ||
    al_equal(s, "rt_b_proc_spawn") ||
    al_equal(s, "rt_clo_proc_spawn")) {
    return "__acr_b_proc_spawn";
  } else if (al_equal(s, "proc-write") ||
    al_equal(s, "proc_write") ||
    al_equal(s, "rt_b_proc_write") ||
    al_equal(s, "rt_clo_proc_write")) {
    return "__acr_b_proc_write";
  } else if (al_equal(s, "proc-read-line") ||
    al_equal(s, "proc_read_line") ||
    al_equal(s, "rt_b_proc_read_line") ||
    al_equal(s, "rt_clo_proc_read_line")) {
    return "__acr_b_proc_read_line";
  } else if (al_equal(s, "proc-wait") ||
    al_equal(s, "proc_wait") ||
    al_equal(s, "rt_b_proc_wait") ||
    al_equal(s, "rt_clo_proc_wait")) {
    return "__acr_b_proc_wait";
  } else if (al_equal(s, "sys-lstat") ||
    al_equal(s, "sys_lstat") ||
    al_equal(s, "rt_b_sys_lstat") ||
    al_equal(s, "rt_clo_sys_lstat")) {
    return "__acr_b_sys_lstat";
  } else if (al_equal(s, "sys-readlink") ||
    al_equal(s, "sys_readlink") ||
    al_equal(s, "rt_b_sys_readlink") ||
    al_equal(s, "rt_clo_sys_readlink")) {
    return "__acr_b_sys_readlink";
  } else if (al_equal(s, "sys-getcwd") ||
    al_equal(s, "sys_getcwd") ||
    al_equal(s, "rt_b_sys_getcwd") ||
    al_equal(s, "rt_clo_sys_getcwd")) {
    return "__acr_b_sys_getcwd";
  } else if (al_equal(s, "sys-readdir") ||
    al_equal(s, "sys_readdir") ||
    al_equal(s, "rt_b_sys_readdir") ||
    al_equal(s, "rt_clo_sys_readdir")) {
    return "__acr_b_sys_readdir";
  } else if (al_equal(s, "unix-listen") ||
    al_equal(s, "unix_listen") ||
    al_equal(s, "rt_b_unix_listen") ||
    al_equal(s, "rt_clo_unix_listen")) {
    return "__acr_b_unix_listen";
  } else if (al_equal(s, "unix-connect") ||
    al_equal(s, "unix_connect") ||
    al_equal(s, "rt_b_unix_connect") ||
    al_equal(s, "rt_clo_unix_connect")) {
    return "__acr_b_unix_connect";
  } else if (al_equal(s, "unix-accept") ||
    al_equal(s, "unix_accept") ||
    al_equal(s, "rt_b_unix_accept") ||
    al_equal(s, "rt_clo_unix_accept")) {
    return "__acr_b_unix_accept";
  } else if (al_equal(s, "unix-read-line") ||
    al_equal(s, "unix_read_line") ||
    al_equal(s, "rt_b_unix_read_line") ||
    al_equal(s, "rt_clo_unix_read_line")) {
    return "__acr_b_unix_read_line";
  } else if (al_equal(s, "unix-read-line-bounded") ||
    al_equal(s, "unix_read_line_bounded") ||
    al_equal(s, "rt_b_unix_read_line_bounded") ||
    al_equal(s, "rt_clo_unix_read_line_bounded")) {
    return "__acr_b_unix_read_line_bounded";
  } else if (al_equal(s, "unix-write") ||
    al_equal(s, "unix_write") ||
    al_equal(s, "rt_b_unix_write") ||
    al_equal(s, "rt_clo_unix_write")) {
    return "__acr_b_unix_write";
  } else if (al_equal(s, "unix-write-bounded") ||
    al_equal(s, "unix_write_bounded") ||
    al_equal(s, "rt_b_unix_write_bounded") ||
    al_equal(s, "rt_clo_unix_write_bounded")) {
    return "__acr_b_unix_write_bounded";
  } else if (al_equal(s, "unix-close") ||
    al_equal(s, "unix_close") ||
    al_equal(s, "rt_b_unix_close") ||
    al_equal(s, "rt_clo_unix_close")) {
    return "__acr_b_unix_close";
  } else if (al_equal(s, "future") ||
    al_equal(s, "__xa_future") ||
    al_equal(s, "rt_b_future") ||
    al_equal(s, "rt_clo_future")) {
    return "__acr_b_future";
  } else if (al_equal(s, "force") || al_equal(s, "rt_b_force") || al_equal(s, "rt_clo_force")) {
    return "__acr_b_force";
  } else if (al_equal(s, "pmap") || al_equal(s, "rt_b_pmap") || al_equal(s, "rt_clo_pmap")) {
    return "__acr_b_pmap";
  } else if (al_equal(s, "pmap-vec") ||
    al_equal(s, "pmap_vec") ||
    al_equal(s, "rt_b_pmap_vec") ||
    al_equal(s, "rt_clo_pmap_vec")) {
    return "__acr_b_pmap_vec";
  } else if (al_equal(s, "pfold") || al_equal(s, "rt_b_pfold") || al_equal(s, "rt_clo_pfold")) {
    return "__acr_b_pfold";
  } else if (al_equal(s, "par-run") ||
    al_equal(s, "par_run") ||
    al_equal(s, "__xa_par_run") ||
    al_equal(s, "rt_b_par_run") ||
    al_equal(s, "rt_clo_par_run")) {
    return "__acr_b_par_run";
  } else if (al_equal(s, "node-listen") ||
    al_equal(s, "node_listen") ||
    al_equal(s, "rt_b_node_listen") ||
    al_equal(s, "rt_clo_node_listen")) {
    return "__acr_b_node_listen";
  } else if (al_equal(s, "node-connect") ||
    al_equal(s, "node_connect") ||
    al_equal(s, "rt_b_node_connect") ||
    al_equal(s, "rt_clo_node_connect")) {
    return "__acr_b_node_connect";
  } else if (al_equal(s, "shm-ring-call") ||
    al_equal(s, "shm_ring_call") ||
    al_equal(s, "rt_b_shm_ring_call") ||
    al_equal(s, "rt_clo_shm_ring_call")) {
    return "__acr_b_shm_ring_call";
  } else {
    return nullptr;
  }
}

/// Return t iff lbl is a stock actor or dirty-I/O rt_clo_* label replaced by rt_acr_clo_*.
[[nodiscard]] AlVal xa_acr_p_actor_stock_clo_p(auto lbl) {
  return (al_equal(lbl, "rt_clo_self") ||
    al_equal(lbl, "rt_clo_spawn") ||
    al_equal(lbl, "rt_clo_send") ||
    al_equal(lbl, "rt_clo_recv") ||
    al_equal(lbl, "rt_clo_recv_timeout") ||
    al_equal(lbl, "rt_clo_recv_mbox_raw") ||
    al_equal(lbl, "rt_clo_monitor") ||
    al_equal(lbl, "rt_clo_read_file") ||
    al_equal(lbl, "rt_clo_write_file") ||
    al_equal(lbl, "rt_clo_append_file") ||
    al_equal(lbl, "rt_clo_bytes_write_file") ||
    al_equal(lbl, "rt_clo_sys_stat") ||
    al_equal(lbl, "rt_clo_sys_mkdir") ||
    al_equal(lbl, "rt_clo_sys_rename") ||
    al_equal(lbl, "rt_clo_sys_unlink") ||
    al_equal(lbl, "rt_clo_read_line") ||
    al_equal(lbl, "rt_clo_sys_exec") ||
    al_equal(lbl, "rt_clo_proc_spawn") ||
    al_equal(lbl, "rt_clo_proc_write") ||
    al_equal(lbl, "rt_clo_proc_read_line") ||
    al_equal(lbl, "rt_clo_proc_wait") ||
    al_equal(lbl, "rt_clo_sys_lstat") ||
    al_equal(lbl, "rt_clo_sys_readlink") ||
    al_equal(lbl, "rt_clo_sys_getcwd") ||
    al_equal(lbl, "rt_clo_sys_readdir") ||
    al_equal(lbl, "rt_clo_unix_listen") ||
    al_equal(lbl, "rt_clo_unix_connect") ||
    al_equal(lbl, "rt_clo_unix_accept") ||
    al_equal(lbl, "rt_clo_unix_read_line") ||
    al_equal(lbl, "rt_clo_unix_read_line_bounded") ||
    al_equal(lbl, "rt_clo_unix_write") ||
    al_equal(lbl, "rt_clo_unix_write_bounded") ||
    al_equal(lbl, "rt_clo_unix_close") ||
    al_equal(lbl, "rt_clo_future") ||
    al_equal(lbl, "rt_clo_force") ||
    al_equal(lbl, "rt_clo_pmap") ||
    al_equal(lbl, "rt_clo_pmap_vec") ||
    al_equal(lbl, "rt_clo_pfold") ||
    al_equal(lbl, "rt_clo_par_run") ||
    al_equal(lbl, "rt_clo_node_listen") ||
    al_equal(lbl, "rt_clo_node_connect") ||
    al_equal(lbl, "rt_clo_shm_ring_call"));
}

/// Test whether an h.clo.new target name resolves to a forbidden builtin (respecting user shadowing).
// local
[[nodiscard]] AlVal xa_acr_p_forbidden_hclo_p(auto nm, auto user_fns) {
  if (!al_is_str(nm)) {
    return nullptr;
  } else {
    const auto prefixed_p = xa_acr_p_starts_with_p(nm, "__xa_b_");
    const auto shadowed_p = al_and((!al_truthy(prefixed_p)), [&]() -> AlVal { return xa_sb_has_p(nm, user_fns); });
    if (al_truthy(xa_acr_p_forbidden_sym_p(nm))) {
      return true;
    } else if (al_truthy(shadowed_p)) {
      return nullptr;
    } else {
      const auto subnm = xa_acr_p_strip_b_pfx(nm);
      const auto bi = xa_builtin_info(subnm);
      return al_or(
        xa_acr_p_forbidden_bare_p(subnm),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(bi)),
            [&]() -> AlVal {
              return al_or(
                xa_acr_p_forbidden_rt_p(al_nth(int64_t{1}, bi)),
                [&]() -> AlVal {
                  return xa_acr_p_forbidden_clo_p(al_nth(int64_t{2}, bi));
                }
              );
            }
          );
        }
      );
    }
  }
}

/// Push all elements of vector v onto an explicit iterative scan stack.
// local
[[nodiscard]] AlVal xa_acr_p_push_vec(auto v, auto i, auto n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_acr_p_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_at(v, i), stk));
  }
}

/// Iteratively audit arbitrary S-expression data/quotes for forbidden rt_b_* or rt_clo_* symbols.
// local
[[nodiscard]] AlVal xa_acr_p_audit_sexp_stk(auto stk, auto where) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_str(x)) {
      if (al_truthy(xa_acr_p_forbidden_sym_p(x))) {
        throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported runtime reference in ", where, ": ", x)));
      } else {
        return xa_acr_p_audit_sexp_stk(rest, where);
      }
    } else if (al_is_sym(x)) {
      const auto s = al_str(x);
      if (al_truthy(xa_acr_p_forbidden_sym_p(s))) {
        throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported runtime reference in ", where, ": ", s)));
      } else {
        return xa_acr_p_audit_sexp_stk(rest, where);
      }
    } else if (al_is_pair(x)) {
      return xa_acr_p_audit_sexp_stk(al_cons(al_head(x), al_cons(al_tail(x), rest)), where);
    } else if (al_is_vec(x)) {
      return xa_acr_p_audit_sexp_stk(xa_acr_p_push_vec(x, int64_t{0}, al_len(x), rest), where);
    } else {
      return xa_acr_p_audit_sexp_stk(rest, where);
    }
  }
}

/// Audit bclo-refs0 for forbidden closures and drop the 7 stock actor rt_clo_* entries.
// local
[[nodiscard]] AlVal xa_acr_p_filter_bclo_refs(auto refs, auto acc) {
  if (al_is_null(refs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(refs);
    if (al_truthy(xa_acr_p_forbidden_sym_p(r))) {
      throw std::runtime_error(al_str(al_cat("acr-pass: unsupported builtin closure reference: ", r)));
    } else if (al_truthy(xa_acr_p_actor_stock_clo_p(r))) {
      return xa_acr_p_filter_bclo_refs(al_tail(refs), acc);
    } else {
      return xa_acr_p_filter_bclo_refs(al_tail(refs), al_cons(r, acc));
    }
  }
}

/// Return t iff AIR function fn declares capability cap, or every capability of a cap list (its caps mask,
/// which lowering takes from the source effect tags of every non-entry function, holds those bits).
// local
[[nodiscard]] AlVal xa_acr_p_fn_declares_cap_p(auto fn, auto cap) {
  const auto c = xa_air_fn_caps(fn);
  const auto b = xa_acr_p_hook_cap_mask(cap);
  return al_and(
    al_is_int(c),
    [&]() -> AlVal {
      return al_and((b > int64_t{0}), [&]() -> AlVal { return xa_air_cap_allowed_p(b, c); });
    }
  );
}

/// Return t iff a function attribute list attrs carries var-results (the function returns a variable number of values).
// local
[[nodiscard]] AlVal xa_acr_p_var_results_p(auto attrs) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(attrs)), "var-results")) {
    return true;
  } else {
    return xa_acr_p_var_results_p(al_tail(attrs));
  }
}

/// Fail closed unless hook stub fn (hook triple hk) declares hk's capability, takes exactly hk's arity of
/// `val` parameters and returns one `val`. The stock effect checker then has required that capability of
/// every direct caller, and a wrong-arity or unboxed f64 stub can no longer hand the rt_acr_* routine an
/// unset or wrong-class argument register (or read its result from the wrong register class).
// local
[[nodiscard]] AlVal xa_acr_p_check_hook_stub(auto fn, auto hk) {
  const auto nm = xa_air_fn_name(fn);
  const auto params = xa_air_fn_params(fn);
  if (!(al_truthy(xa_acr_p_fn_declares_cap_p(fn, al_nth(int64_t{1}, hk))))) {
    throw std::runtime_error(al_str(xa_cat4(
  "acr-pass: hook stub ",
  nm,
  " must declare !",
  xa_acr_p_hook_cap_str(al_nth(int64_t{1}, hk))
)));
  } else if (!(xa_list_len(params) == al_nth(int64_t{2}, hk))) {
    throw std::runtime_error(al_str(al_cat("acr-pass: hook stub ", nm, " takes ", al_str(xa_list_len(params)), " parameter(s), expected ", al_str(al_nth(int64_t{2}, hk)))));
  } else if (!al_truthy(xa_acr_p_all_val_params_p(params))) {
    throw std::runtime_error(al_str(xa_cat3(
  "acr-pass: hook stub ",
  nm,
  " must take only val parameters (no raw i64/f64 representation)"
)));
  } else if ((!al_truthy(xa_acr_p_val_rets_p(xa_air_fn_rets(fn)))) ||
    al_truthy(xa_acr_p_var_results_p(xa_air_fn_attrs(fn)))) {
    throw std::runtime_error(al_str(xa_cat3(
  "acr-pass: hook stub ",
  nm,
  " must return a single val (no raw i64/f64 representation)"
)));
  } else {
    return true;
  }
}

/// Build a membership map of all user-defined AIR-L function names in lmod. A function whose base name is a
/// supervision/TCP/UDP hook stub maps to its (rt_acr_* routine, capability, arity[, denied-cap]) tuple once
/// xa-acr-p-check-hook-stub approves it (a malformed stub fails closed); every other function maps to t.
// local
[[nodiscard]] AlVal xa_acr_p_fn_name_set(auto fns, auto mod_caps, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto hk = xa_acr_p_hook_info(nm);
    if (al_is_null(hk)) {
      return xa_acr_p_fn_name_set(al_tail(fns), mod_caps, xa_sb_put(nm, true, acc));
    } else {
      [[maybe_unused]] const auto _ok = xa_acr_p_check_hook_stub(fn, hk);
      const auto miss = al_if(al_is_null(mod_caps), [&]() { return nullptr; }, [&]() { return xa_acr_p_first_missing_cap(xa_acr_p_hook_mod_caps(hk), al_tail(mod_caps)); });
      const auto entry = al_if(al_is_null(miss), [&]() { return hk; }, [&]() { return al_list(al_nth(int64_t{0}, hk), al_nth(int64_t{1}, hk), al_nth(int64_t{2}, hk), miss); });
      return xa_acr_p_fn_name_set(al_tail(fns), mod_caps, xa_sb_put(nm, entry, acc));
    }
  }
}

/// Audit every operand in an instruction or terminator for forbidden rt_b_* / rt_clo_* imm-sym refs.
// local
[[nodiscard]] AlVal xa_acr_p_audit_ops_stk(auto stk, auto fn_name, auto opstr) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto a = al_head(stk);
    const auto rest = al_tail(stk);
    const auto tag = xa_air_v_op_tag(a);
    if (al_eq(tag, al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(a));
      if (al_truthy(xa_acr_p_forbidden_sym_p(s))) {
        throw std::runtime_error(al_str(xa_cat3(
  "acr-pass: unsupported runtime symbol in ",
  fn_name,
  xa_cat4(" (", opstr, "): ", s)
)));
      } else {
        return xa_acr_p_audit_ops_stk(rest, fn_name, opstr);
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_acr_p_audit_ops_stk(xa_append_fast(xa_air_v_op_arg2(a), rest), fn_name, opstr);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(a);
      return xa_acr_p_audit_ops_stk(
        al_if(al_is_pair(bref), [&]() { return al_cons(bref, rest); }, [&]() { return rest; }),
        fn_name,
        opstr
      );
    } else {
      return xa_acr_p_audit_ops_stk(rest, fn_name, opstr);
    }
  }
}

/// True when a call.rt attribute list carries the lowering's (send-move "i64-vec"|"f64-vec") mark, i.e. its
/// message is a uniquely owned (`!i64-vec` / `!f64-vec`) packed vector the sender can no longer reach.
// local
[[nodiscard]] AlVal xa_acr_p_send_move_attr_p(auto attrs) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_equal(al_str(al_head(al_head(attrs))), "send-move") &&
    al_is_pair(al_tail(al_head(attrs))) &&
    (al_equal(al_nth(int64_t{1}, al_head(attrs)), "i64-vec") ||
      al_equal(al_nth(int64_t{1}, al_head(attrs)), "f64-vec"))) {
    return true;
  } else {
    return xa_acr_p_send_move_attr_p(al_tail(attrs));
  }
}

/// Audit and rewrite one AIR-L instruction of a function whose SSA value table is valtbl; returns
/// (cons new-inst delta-rewrites).
// local
[[nodiscard]] AlVal xa_acr_p_rw_inst(auto ins, auto fn_name, auto user_fns, auto valtbl) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_str(op);
  const auto args = xa_air_inst_args(ins);
  if (al_equal(opstr, "call.rt")) {
    const auto tgt = xa_air_v_callee_name(args);
    if (al_truthy(xa_acr_p_forbidden_sym_p(tgt))) {
      throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported runtime call in ", fn_name, ": ", tgt)));
    } else {
      const auto rw = al_if((al_equal(tgt, "rt_b_send") && al_truthy(xa_acr_p_send_move_attr_p(xa_air_inst_attrs(ins)))), [&]() { return "rt_acr_send_move"; }, [&]() { return xa_acr_p_rewrite_actor_rt(tgt); });
      (void)(xa_acr_p_audit_ops_stk(
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        fn_name,
        opstr
      ));
      if (al_is_null(rw)) {
        return al_cons(ins, int64_t{0});
      } else {
        return al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_cons(al_list(al_sym("imm-sym"), rw), al_tail(args)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), int64_t{1});
      }
    }
  } else if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
    const auto tgt = xa_air_v_callee_name(args);
    (void)(xa_acr_p_audit_ops_stk(
      al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      fn_name,
      opstr
    ));
    const auto hk = xa_acr_p_rewrite_link_hook(tgt, user_fns);
    if (al_is_null(hk)) {
      return al_cons(ins, int64_t{0});
    } else {
      [[maybe_unused]] const auto _ok = xa_acr_p_check_hook_site(
        hk,
        tgt,
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        xa_acr_p_val_dsts_p(xa_air_inst_dsts(ins)),
        valtbl,
        fn_name,
        opstr
      );
      return al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), al_nth(int64_t{0}, hk)), al_tail(args)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_acr_p_hook_attrs(xa_air_inst_attrs(ins), hk)
      ), int64_t{1});
    }
  } else if (al_equal(opstr, "h.clo.new")) {
    const auto tgt = xa_air_v_callee_name(args);
    if (al_truthy(xa_acr_p_forbidden_hclo_p(tgt, user_fns))) {
      throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported closure target in ", fn_name, ": ", tgt)));
    } else if (!(al_is_null(xa_acr_p_rewrite_link_hook(tgt, user_fns)))) {
      throw std::runtime_error(al_str(xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt)));
    } else {
      const auto prefixed_p = xa_acr_p_starts_with_p(tgt, "__xa_b_");
      const auto shadowed_p = al_and((!al_truthy(prefixed_p)), [&]() -> AlVal { return xa_sb_has_p(tgt, user_fns); });
      const auto rw = al_if(al_truthy(shadowed_p), [&]() { return nullptr; }, [&]() { return xa_acr_p_rewrite_actor_clo(tgt); });
      (void)(xa_acr_p_audit_ops_stk(
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        fn_name,
        opstr
      ));
      if (al_is_null(rw)) {
        return al_cons(ins, int64_t{0});
      } else {
        return al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_cons(al_list(al_sym("imm-sym"), rw), al_tail(args)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), int64_t{1});
      }
    }
  } else if (al_equal(opstr, "l.sym.addr") || al_equal(opstr, "l.sym-addr")) {
    const auto tgt = al_if(al_is_pair(args), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
    if (al_truthy(xa_acr_p_forbidden_sym_p(tgt))) {
      throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported l.sym.addr target in ", fn_name, ": ", tgt)));
    } else if (!(al_is_null(xa_acr_p_rewrite_link_hook(tgt, user_fns)))) {
      throw std::runtime_error(al_str(xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt)));
    } else {
      (void)(xa_acr_p_audit_ops_stk(args, fn_name, opstr));
      return al_cons(ins, int64_t{0});
    }
  } else {
    (void)(xa_acr_p_audit_ops_stk(args, fn_name, opstr));
    return al_cons(ins, int64_t{0});
  }
}

/// Audit and rewrite one AIR-L terminator of a function with SSA value table valtbl and return list rets;
/// returns (cons new-term delta-rewrites).
// local
[[nodiscard]] AlVal xa_acr_p_rw_term(auto term, auto fn_name, auto user_fns, auto valtbl, auto rets) {
  if (al_is_null(term)) {
    return al_cons(nullptr, int64_t{0});
  } else {
    const auto op = xa_air_term_op(term);
    const auto opstr = al_str(op);
    const auto args = xa_air_term_args(term);
    if (al_equal(opstr, "tailcall.rt")) {
      const auto tgt = xa_air_v_callee_name(args);
      if (al_truthy(xa_acr_p_forbidden_sym_p(tgt))) {
        throw std::runtime_error(al_str(xa_cat4("acr-pass: unsupported runtime tailcall in ", fn_name, ": ", tgt)));
      } else {
        const auto rw = xa_acr_p_rewrite_actor_rt(tgt);
        (void)(xa_acr_p_audit_ops_stk(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          fn_name,
          opstr
        ));
        if (al_is_null(rw)) {
          return al_cons(term, int64_t{0});
        } else {
          return al_cons(xa_air_mk_term(
            op,
            al_cons(al_list(al_sym("imm-sym"), rw), al_tail(args)),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          ), int64_t{1});
        }
      }
    } else if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
      const auto tgt = xa_air_v_callee_name(args);
      (void)(xa_acr_p_audit_ops_stk(
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        fn_name,
        opstr
      ));
      const auto hk = xa_acr_p_rewrite_link_hook(tgt, user_fns);
      if (al_is_null(hk)) {
        return al_cons(term, int64_t{0});
      } else {
        [[maybe_unused]] const auto _ok = xa_acr_p_check_hook_site(
          hk,
          tgt,
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          xa_acr_p_val_rets_p(rets),
          valtbl,
          fn_name,
          opstr
        );
        return al_cons(xa_air_mk_term(
          "tailcall.rt",
          al_cons(al_list(al_sym("imm-sym"), al_nth(int64_t{0}, hk)), al_tail(args)),
          xa_air_term_src(term),
          xa_acr_p_hook_attrs(xa_air_term_attrs(term), hk)
        ), int64_t{1});
      }
    } else {
      (void)(xa_acr_p_audit_ops_stk(args, fn_name, opstr));
      return al_cons(term, int64_t{0});
    }
  }
}

/// Rewrite all instructions in a block; returns (cons new-insts-list rewrite-count).
// local
[[nodiscard]] AlVal xa_acr_p_rw_insts_loop(auto insts, auto i, auto n, auto fn_name, auto user_fns, auto valtbl, auto acc, auto n_rw) {
  if (i >= n) {
    return al_cons(al_reverse(acc), n_rw);
  } else {
    const auto r = xa_acr_p_rw_inst(xa_air_v_inst_at(insts, i), fn_name, user_fns, valtbl);
    return xa_acr_p_rw_insts_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fn_name,
      user_fns,
      valtbl,
      al_cons(al_head(r), acc),
      al_fx_add(n_rw, al_tail(r))
    );
  }
}

/// Construct a fresh block-name to block-index map for an AIR-L function.
// local
[[nodiscard]] AlVal xa_acr_p_build_blkidx(auto blocks, auto i, auto nb, auto acc) {
  if (i >= nb) {
    return acc;
  } else {
    return xa_acr_p_build_blkidx(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      xa_sb_put(xa_air_blk_name(xa_air_v_blk_at(blocks, i)), i, acc)
    );
  }
}

/// Extract deduplicated target block IDs from blk-ref and sw-arm operands.
// local
[[nodiscard]] AlVal xa_acr_p_collect_succ_args(auto args, auto blkidx, auto seen, auto acc) {
  if (al_is_null(args)) {
    return al_cons(seen, acc);
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    const auto bname = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return xa_air_v_op_arg1(a);
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        const auto bref = xa_air_v_op_arg2(a);
        if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
          return xa_air_v_op_arg1(bref);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto bhit = al_if(al_is_null(bname), [&]() { return nullptr; }, [&]() { return xa_sb_get(bname, blkidx); });
    if (al_is_null(bhit) || al_truthy(xa_sb_has_p(al_tail(bhit), seen))) {
      return xa_acr_p_collect_succ_args(al_tail(args), blkidx, seen, acc);
    } else {
      const auto bid = al_tail(bhit);
      return xa_acr_p_collect_succ_args(
        al_tail(args),
        blkidx,
        xa_sb_put(bid, true, seen),
        al_cons(bid, acc)
      );
    }
  }
}

/// Scan block instructions for h.catch.enter and h.case outgoing block edges.
// local
[[nodiscard]] AlVal xa_acr_p_collect_succ_insts(auto insts, auto i, auto n, auto blkidx, auto seen, auto acc) {
  if (i >= n) {
    return al_cons(seen, acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    if (al_equal(opstr, "h.catch.enter") || al_equal(opstr, "h.case")) {
      const auto r = xa_acr_p_collect_succ_args(xa_air_inst_args(ins), blkidx, seen, acc);
      return xa_acr_p_collect_succ_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        al_head(r),
        al_tail(r)
      );
    } else {
      return xa_acr_p_collect_succ_insts(insts, al_fx_add(i, int64_t{1}), n, blkidx, seen, acc);
    }
  }
}

/// Collect deduplicated successor block IDs for one AIR-L basic block.
// local
[[nodiscard]] AlVal xa_acr_p_blk_succs(auto blk, auto blkidx) {
  const auto term = xa_air_blk_term(blk);
  const auto r0 = al_if(al_is_null(term), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_acr_p_collect_succ_args(xa_air_term_args(term), blkidx, AlMap{}, nullptr); });
  const auto insts = xa_air_blk_insts(blk);
  const auto r1 = xa_acr_p_collect_succ_insts(
    insts,
    int64_t{0},
    xa_air_v_ninsts(insts),
    blkidx,
    al_head(r0),
    al_tail(r0)
  );
  return al_reverse(al_tail(r1));
}

/// Build a map bid -> successor-bid-list for every block in an AIR-L function.
// local
[[nodiscard]] AlVal xa_acr_p_build_succs_map(auto blocks, auto i, auto nb, auto blkidx, auto acc) {
  if (i >= nb) {
    return acc;
  } else {
    return xa_acr_p_build_succs_map(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      blkidx,
      xa_sb_put(i, xa_acr_p_blk_succs(xa_air_v_blk_at(blocks, i), blkidx), acc)
    );
  }
}

/// Explicit-stack 3-color DFS recording every back-edge target in headers, returning (cons state headers).
// local
[[nodiscard]] AlVal xa_acr_p_find_headers_dfs(auto stk, auto state, auto headers, auto succs_m) {
  if (al_is_null(stk)) {
    return al_cons(state, headers);
  } else {
    const auto top = al_head(stk);
    const auto u = al_head(top);
    const auto rem = al_tail(top);
    if (al_is_null(rem)) {
      return xa_acr_p_find_headers_dfs(
        al_tail(stk),
        xa_sb_put(u, int64_t{2}, state),
        headers,
        succs_m
      );
    } else {
      const auto v = al_head(rem);
      const auto stk1 = al_cons(al_cons(u, al_tail(rem)), al_tail(stk));
      const auto vhit = xa_sb_get(v, state);
      if (al_is_null(vhit)) {
        const auto vs = xa_sb_get_val(v, succs_m);
        return xa_acr_p_find_headers_dfs(
          al_cons(al_cons(v, vs), stk1),
          xa_sb_put(v, int64_t{1}, state),
          headers,
          succs_m
        );
      } else if (al_tail(vhit) == int64_t{1}) {
        return xa_acr_p_find_headers_dfs(stk1, state, xa_sb_put(v, true, headers), succs_m);
      } else {
        return xa_acr_p_find_headers_dfs(stk1, state, headers, succs_m);
      }
    }
  }
}

/// Run header discovery across every block 0..nb-1 so catch-handler/unlinked regions are also covered.
// local
[[nodiscard]] AlVal xa_acr_p_find_all_headers(auto b, auto nb, auto state, auto headers, auto succs_m) {
  if (b >= nb) {
    return headers;
  } else if (al_truthy(xa_sb_has_p(b, state))) {
    return xa_acr_p_find_all_headers(al_fx_add(b, int64_t{1}), nb, state, headers, succs_m);
  } else {
    const auto sb = xa_sb_get_val(b, succs_m);
    const auto r = xa_acr_p_find_headers_dfs(
      al_list(al_cons(b, sb)),
      xa_sb_put(b, int64_t{1}, state),
      headers,
      succs_m
    );
    return xa_acr_p_find_all_headers(al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r), succs_m);
  }
}

/// Fail closed if a cycle-header block carries any raw ptr-typed block parameter.
// local
[[nodiscard]] AlVal xa_acr_p_check_no_ptr_params(auto params, auto fn_name, auto blk_name) {
  if (al_is_null(params)) {
    return true;
  } else {
    const auto pty = al_str(xa_air_v_param_type(al_head(params)));
    if (al_equal(pty, "ptr")) {
      throw std::runtime_error(al_str(xa_cat4(
  "acr-pass: cycle header has raw ptr block parameter in ",
  fn_name,
  " block ",
  blk_name
)));
    } else {
      return xa_acr_p_check_no_ptr_params(al_tail(params), fn_name, blk_name);
    }
  }
}

/// Construct the canonical AIR-L rt_acr_poll call instruction (0 dsts, GC safepoint).
// local
[[nodiscard]] AlVal xa_acr_p_mk_poll_inst() {
  return xa_air_mk_inst(
    nullptr,
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_acr_poll")),
    nullptr,
    nullptr,
    nullptr
  );
}

/// Insert poll-inst immediately after any leading l.clo.self instructions in entry block 0.
// local
[[nodiscard]] AlVal xa_acr_p_insert_after_clo_self(auto insts, auto poll_inst, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(al_cons(poll_inst, acc));
  } else {
    const auto ins = al_head(insts);
    const auto opstr = al_str(xa_air_inst_op(ins));
    if (al_equal(opstr, "l.clo.self")) {
      return xa_acr_p_insert_after_clo_self(al_tail(insts), poll_inst, al_cons(ins, acc));
    } else {
      return xa_rev_prepend(acc, al_cons(poll_inst, insts));
    }
  }
}

/// Audit, rewrite, and optionally insert preemption polls across all blocks of one AIR-L function (SSA value
/// table valtbl and return list rets feed the hook call-site checks).
// local
[[nodiscard]] AlVal xa_acr_p_proc_blks(auto blocks, auto i, auto nb, auto fn_name, auto user_fns, auto valtbl, auto rets, auto preempt_p, auto headers, auto poll_inst, auto acc, auto n_rw, auto n_polls) {
  if (i >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), n_rw, n_polls);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    const auto bparams = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto is_hdr = al_and(preempt_p, [&]() -> AlVal { return xa_sb_has_p(i, headers); });
    (void)(al_if(al_truthy(is_hdr), [&]() { return xa_acr_p_check_no_ptr_params(bparams, fn_name, bname); }, [&]() { return true; }));
    const auto ir = xa_acr_p_rw_insts_loop(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      fn_name,
      user_fns,
      valtbl,
      nullptr,
      int64_t{0}
    );
    const auto insts1 = al_head(ir);
    const auto rw_i = al_tail(ir);
    const auto tr = xa_acr_p_rw_term(xa_air_blk_term(blk), fn_name, user_fns, valtbl, rets);
    const auto term1 = al_head(tr);
    const auto rw_t = al_tail(tr);
    const auto need_poll = al_and(
      preempt_p,
      [&]() -> AlVal {
        return al_or((i == int64_t{0}), [&]() -> AlVal { return is_hdr; });
      }
    );
    const auto insts2 = [&]() -> AlVal {
      if (!al_truthy(need_poll)) {
        return insts1;
      } else if (i == int64_t{0}) {
        return xa_acr_p_insert_after_clo_self(insts1, poll_inst, nullptr);
      } else {
        return al_cons(poll_inst, insts1);
      }
    }();
    const auto nblk = xa_air_mk_blk(
      i,
      bname,
      bparams,
      xa_air_list_to_vec(insts2),
      term1,
      xa_air_blk_attrs(blk)
    );
    return xa_acr_p_proc_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      fn_name,
      user_fns,
      valtbl,
      rets,
      preempt_p,
      headers,
      poll_inst,
      al_cons(nblk, acc),
      al_fx_add(n_rw, al_fx_add(rw_i, rw_t)),
      al_fx_add(n_polls, (al_truthy(need_poll) ? int64_t{1} : int64_t{0}))
    );
  }
}

/// True when an instruction attribute list carries the `(cap ffi)` foreign-pointer marker.
// local
[[nodiscard]] AlVal xa_acr_p_rm_ffi_attr_p(auto attrs) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_equal(al_head(attrs), al_list("cap", "ffi"))) {
    return true;
  } else {
    return xa_acr_p_rm_ffi_attr_p(al_tail(attrs));
  }
}

/// The single `ptr` destination name of a `(l.i64.to.ptr x) (cap ffi)` instruction, or nil.
// local
[[nodiscard]] AlVal xa_acr_p_rm_def_name(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_head(ds); }, [&]() { return nullptr; });
  if (al_is_pair(d0) &&
    al_equal(al_str(al_nth(int64_t{1}, d0)), "ptr") &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.i64.to.ptr") &&
    al_truthy(xa_acr_p_rm_ffi_attr_p(xa_air_inst_attrs(ins)))) {
    return al_head(d0);
  } else {
    return nullptr;
  }
}

/// Map from each foreign `ptr` name defined in insts[i..n) of block b to `(b . defining-inst)`.
// local
[[nodiscard]] AlVal xa_acr_p_rm_defs_insts(auto insts, int64_t i, int64_t n, int64_t b, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto nm = xa_acr_p_rm_def_name(ins);
    return xa_acr_p_rm_defs_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_if(al_is_null(nm), [&]() { return m; }, [&]() { return al_put(m, nm, al_cons(b, ins)); })
    );
  }
}

/// Foreign `ptr` definitions of blocks[b..nb) (see xa-acr-p-rm-defs-insts).
// local
[[nodiscard]] AlVal xa_acr_p_rm_defs(auto blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
    return xa_acr_p_rm_defs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_acr_p_rm_defs_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), b, m)
    );
  }
}

/// Walks operand list ops (then the pending lists of stk) and adds each foreign `ptr` defined outside block b to
/// acc `(seen . names-in-first-use-order)`; descends into `blk-ref` edge arguments and `sw-arm` targets.
// local
[[nodiscard]] AlVal xa_acr_p_rm_ops(auto ops, auto stk, auto defs, int64_t b, auto acc) {
  if (!al_is_pair(ops)) {
    if (al_is_null(stk)) {
      return acc;
    } else {
      return xa_acr_p_rm_ops(al_head(stk), al_tail(stk), defs, b, acc);
    }
  } else if (!al_is_pair(al_head(ops))) {
    return xa_acr_p_rm_ops(al_tail(ops), stk, defs, b, acc);
  } else if (al_eq(al_head(al_head(ops)), al_sym("var"))) {
    const auto nm = al_nth(int64_t{1}, al_head(ops));
    const auto d = al_get(defs, nm);
    return xa_acr_p_rm_ops(
      al_tail(ops),
      stk,
      defs,
      b,
      al_if((al_is_null(d) || (al_head(d) == b) || al_has(al_head(acc), nm)), [&]() { return acc; }, [&]() { return al_cons(al_put(al_head(acc), nm, true), al_cons(nm, al_tail(acc))); })
    );
  } else if (al_eq(al_head(al_head(ops)), al_sym("blk-ref"))) {
    return xa_acr_p_rm_ops(
      al_nth(int64_t{2}, al_head(ops)),
      al_cons(al_tail(ops), stk),
      defs,
      b,
      acc
    );
  } else if (al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_acr_p_rm_ops(
      al_list(al_nth(int64_t{2}, al_head(ops))),
      al_cons(al_tail(ops), stk),
      defs,
      b,
      acc
    );
  } else {
    return xa_acr_p_rm_ops(al_tail(ops), stk, defs, b, acc);
  }
}

/// Foreign pointers used by insts[i..n) of block b but defined elsewhere, accumulated as in xa-acr-p-rm-ops.
// local
[[nodiscard]] AlVal xa_acr_p_rm_uses(auto insts, int64_t i, int64_t n, auto defs, int64_t b, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_acr_p_rm_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      defs,
      b,
      xa_acr_p_rm_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), nullptr, defs, b, acc)
    );
  }
}

/// The block-local copies of the pointers names (reversed onto acc) plus the substitution old -> copy.
// local
[[nodiscard]] AlVal xa_acr_p_rm_copies(auto names, auto defs, int64_t b, auto acc, auto subst) {
  if (al_is_null(names)) {
    return al_cons(acc, subst);
  } else {
    const auto ins = al_tail(al_get(defs, al_head(names)));
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto nn = al_cat(al_str(al_head(names)), "_acrm", al_str(b));
    const auto cp = xa_air_mk_inst(
      al_list(al_cons(nn, al_tail(d0))),
      xa_air_inst_op(ins),
      xa_air_inst_args(ins),
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_acr_p_rm_copies(
      al_tail(names),
      defs,
      b,
      al_cons(cp, acc),
      al_put(subst, al_head(names), al_list(al_sym("var"), nn))
    );
  }
}

/// insts[i..n) appended to the reversed list acc, as a vector.
// local
[[nodiscard]] AlVal xa_acr_p_rm_cat(auto insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_acr_p_rm_cat(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Block b with its cross-block foreign-pointer uses rematerialized at its top, or blk itself when it has none.
// local
[[nodiscard]] AlVal xa_acr_p_rm_blk(auto blk, int64_t b, auto defs) {
  const auto insts = xa_air_blk_insts(blk);
  const auto n = xa_air_v_ninsts(insts);
  const auto term = xa_air_blk_term(blk);
  const auto u0 = xa_acr_p_rm_uses(insts, int64_t{0}, n, defs, b, al_cons(AlMap{}, nullptr));
  const auto u1 = al_if(al_is_null(term), [&]() { return u0; }, [&]() { return xa_acr_p_rm_ops(xa_air_term_args(term), nullptr, defs, b, u0); });
  if ((b == int64_t{0}) || al_is_null(al_tail(u1))) {
    return blk;
  } else {
    const auto cs = xa_acr_p_rm_copies(al_reverse(al_tail(u1)), defs, b, nullptr, AlMap{});
    const auto sinsts = xa_air_opt_subst_insts_if_changed(
      xa_acr_p_rm_cat(insts, int64_t{0}, n, nullptr),
      int64_t{0},
      n,
      al_tail(cs)
    );
    return xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_acr_p_rm_cat(sinsts, int64_t{0}, n, al_head(cs)),
      xa_air_opt_subst_term(term, al_tail(cs)),
      xa_air_blk_attrs(blk)
    );
  }
}

/// blocks[b..nb) through xa-acr-p-rm-blk, as a reversed-then-restored list.
// local
[[nodiscard]] AlVal xa_acr_p_rm_blks(auto blocks, int64_t b, int64_t nb, auto defs, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    return xa_acr_p_rm_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      defs,
      al_cons(xa_acr_p_rm_blk(xa_air_v_blk_at(blocks, b), b, defs), acc)
    );
  }
}

/// fn with every foreign `ptr` read outside its defining block rematerialized there (see the section header);
/// fn itself when it defines no foreign pointer.
// local
[[nodiscard]] AlVal xa_acr_p_remat_ffi_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto defs = xa_acr_p_rm_defs(blocks, int64_t{0}, nb, AlMap{});
  if (al_len(defs) == int64_t{0}) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_list_to_vec(xa_acr_p_rm_blks(blocks, int64_t{0}, nb, defs, nullptr))
    );
  }
}

/// Process one AIR-L function: audit, rewrite actor ops, insert entry/loop polls, and rebuild via xa-air-opt-rebuild-fn.
/// Preemption first revokes the writable-versioned fast loops (xa-air-opt-loop-unforce-fn) and the loop-carried
/// writable flags (xa-air-pwf-uncarry-fn): a cycle-header poll is a GC safepoint, so no in-place store may rely on an
/// ownership proof made before it, and hoisted foreign pointers are rematerialized (xa-acr-p-remat-ffi-fn).
// local
[[nodiscard]] AlVal xa_acr_p_proc_fn(auto fn0, auto user_fns, auto preempt_p, auto poll_inst) {
  const auto fn = al_if(al_truthy(preempt_p), [&]() { return xa_acr_p_remat_ffi_fn(xa_air_pwf_uncarry_fn(xa_air_opt_loop_unforce_fn(fn0))); }, [&]() { return fn0; });
  const auto fname = xa_air_fn_name(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  if (nb <= int64_t{0}) {
    return al_list(fn, int64_t{0}, int64_t{0});
  } else {
    const auto headers = [&]() -> AlVal {
      if (al_truthy(preempt_p)) {
        const auto blkidx = xa_acr_p_build_blkidx(blocks, int64_t{0}, nb, AlMap{});
        const auto succs_m = xa_acr_p_build_succs_map(blocks, int64_t{0}, nb, blkidx, AlMap{});
        return xa_acr_p_find_all_headers(int64_t{0}, nb, AlMap{}, AlMap{}, succs_m);
      } else {
        return AlMap{};
      }
    }();
    const auto br = xa_acr_p_proc_blks(
      blocks,
      int64_t{0},
      nb,
      fname,
      user_fns,
      xa_air_fn_valtbl(fn),
      xa_air_fn_rets(fn),
      preempt_p,
      headers,
      poll_inst,
      nullptr,
      int64_t{0},
      int64_t{0}
    );
    const auto nfn = xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, br));
    return al_list(nfn, al_nth(int64_t{1}, br), al_nth(int64_t{2}, br));
  }
}

/// Process every function in lmod, accumulating rebuilt functions and rewrite/poll counts.
// local
[[nodiscard]] AlVal xa_acr_p_proc_fns(auto fns, auto user_fns, auto preempt_p, auto poll_inst, auto acc, auto n_fns, auto n_rw, auto n_polls) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(acc), n_fns, n_rw, n_polls);
  } else {
    const auto r = xa_acr_p_proc_fn(al_head(fns), user_fns, preempt_p, poll_inst);
    return xa_acr_p_proc_fns(
      al_tail(fns),
      user_fns,
      preempt_p,
      poll_inst,
      al_cons(al_nth(int64_t{0}, r), acc),
      al_fx_add(n_fns, int64_t{1}),
      al_fx_add(n_rw, al_nth(int64_t{1}, r)),
      al_fx_add(n_polls, al_nth(int64_t{2}, r))
    );
  }
}

/// Minimum function count before an ACR phase pays for the worker pool; smaller modules stay sequential.
[[nodiscard]] AlVal xa_acr_pg_min_fns() {
  return int64_t{48};
}

/// Target number of weight-balanced groups per phase: enough to balance the 8 pool threads while staying
/// below pmap-vec's 126-task direct dispatch limit (a group-split pass yields at most 2x + 1 groups).
[[nodiscard]] AlVal xa_acr_pg_ntasks() {
  return int64_t{48};
}

/// Pair every AIR function with its size weight (2 + instruction count per block) in order: (witems . total).
[[nodiscard]] AlVal xa_acr_pg_weigh_fns(auto fns, auto acc, auto tot) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), tot);
  } else {
    const auto w = xa_air_hfn_weight(al_head(fns));
    return xa_acr_pg_weigh_fns(
      al_tail(fns),
      al_cons(al_cons(w, al_head(fns)), acc),
      al_fx_add(tot, w)
    );
  }
}

/// Split weighted items into contiguous groups in order: a group closes once it reaches cap, and an item that would
/// push a non-empty group past cap opens a new group, so heavy items run alone. Returns the groups in order.
[[nodiscard]] AlVal xa_acr_pg_group_loop(auto witems, auto cap, auto cur, auto cur_w, auto acc) {
  if (al_is_null(witems)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(al_reverse(cur), acc); }));
  } else {
    const auto w = al_head(al_head(witems));
    const auto it = al_tail(al_head(witems));
    const auto nw = al_fx_add(cur_w, w);
    if ((!al_is_null(cur)) && (nw > cap)) {
      if (w >= cap) {
        return xa_acr_pg_group_loop(
          al_tail(witems),
          cap,
          nullptr,
          int64_t{0},
          al_cons(al_list(it), al_cons(al_reverse(cur), acc))
        );
      } else {
        return xa_acr_pg_group_loop(
          al_tail(witems),
          cap,
          al_list(it),
          w,
          al_cons(al_reverse(cur), acc)
        );
      }
    } else if (nw >= cap) {
      return xa_acr_pg_group_loop(
        al_tail(witems),
        cap,
        nullptr,
        int64_t{0},
        al_cons(al_reverse(al_cons(it, cur)), acc)
      );
    } else {
      return xa_acr_pg_group_loop(al_tail(witems), cap, al_cons(it, cur), nw, acc);
    }
  }
}

/// Group cap for a total weight: total / ntasks, at least 1.
[[nodiscard]] AlVal xa_acr_pg_cap(auto tot, auto ntasks) {
  const auto c = al_fx_div(tot, ntasks);
  if (c < int64_t{1}) {
    return int64_t{1};
  } else {
    return c;
  }
}

/// Partition AIR functions into contiguous weight-balanced groups for ordered pmap-vec dispatch.
[[nodiscard]] AlVal xa_acr_pg_fn_groups(auto fns, auto ntasks) {
  const auto wr = xa_acr_pg_weigh_fns(fns, nullptr, int64_t{0});
  return xa_acr_pg_group_loop(
    al_head(wr),
    xa_acr_pg_cap(al_tail(wr), ntasks),
    nullptr,
    int64_t{0},
    nullptr
  );
}

/// True when a function list is large enough for a parallel ACR phase.
[[nodiscard]] AlVal xa_acr_pg_p(auto fns) {
  return (xa_list_len(fns) >= xa_acr_pg_min_fns());
}

/// pmap-vec worker: audit, rewrite and poll one contiguous group of functions; returns (fns n-fns n-rw n-polls).
// local
[[nodiscard]] AlVal xa_acr_p_proc_chunk(auto task) {
  return xa_acr_p_proc_fns(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    al_nth(int64_t{3}, task),
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
}

/// Build the proc-chunk task vector (group user-fns preempt-p poll-inst), one task per group in order.
// local
[[nodiscard]] AlVal xa_acr_p_mk_proc_tasks(auto groups, auto user_fns, auto preempt_p, auto poll_inst, auto acc) {
  if (al_is_null(groups)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_acr_p_mk_proc_tasks(
      al_tail(groups),
      user_fns,
      preempt_p,
      poll_inst,
      al_cons(al_list(al_head(groups), user_fns, preempt_p, poll_inst), acc)
    );
  }
}

/// Concatenate proc-chunk results in group order and sum their function, rewrite and poll counts.
// local
[[nodiscard]] AlVal xa_acr_p_merge_proc(auto res_vec, auto i, auto n, auto acc_rev, auto n_fns, auto n_rw, auto n_polls) {
  if (i >= n) {
    return al_list(al_reverse(acc_rev), n_fns, n_rw, n_polls);
  } else {
    const auto r = al_at(res_vec, i);
    return xa_acr_p_merge_proc(
      res_vec,
      al_fx_add(i, int64_t{1}),
      n,
      xa_rev_prepend(al_nth(int64_t{0}, r), acc_rev),
      al_fx_add(n_fns, al_nth(int64_t{1}, r)),
      al_fx_add(n_rw, al_nth(int64_t{2}, r)),
      al_fx_add(n_polls, al_nth(int64_t{3}, r))
    );
  }
}

/// xa-acr-p-proc-fns over contiguous weight-balanced groups in parallel: the same functions, counts and first error.
// local
[[nodiscard]] AlVal xa_acr_p_proc_fns_par(auto fns, auto user_fns, auto preempt_p, auto poll_inst) {
  if (!al_truthy(xa_acr_pg_p(fns))) {
    return xa_acr_p_proc_fns(
      fns,
      user_fns,
      preempt_p,
      poll_inst,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  } else {
    const auto tasks = xa_acr_p_mk_proc_tasks(
      xa_acr_pg_fn_groups(fns, xa_acr_pg_ntasks()),
      user_fns,
      preempt_p,
      poll_inst,
      nullptr
    );
    const auto res_vec = al_pmap(xa_acr_p_proc_chunk, tasks);
    return xa_acr_p_merge_proc(
      res_vec,
      int64_t{0},
      al_len(res_vec),
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  }
}

/// pmap-vec worker: verify one contiguous group of AIR functions against the shared module context, returning
/// the reversed diagnostic accumulator xa-air-v-verify-funcs-loop builds.
// local
[[nodiscard]] AlVal xa_acr_verify_chunk(auto task) {
  return xa_air_v_verify_funcs_loop(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    al_nth(int64_t{3}, task),
    al_nth(int64_t{4}, task),
    nullptr
  );
}

/// Build the verify-chunk task vector (group mod-attrs fn-map data-map allow-priv-p) in group order.
// local
[[nodiscard]] AlVal xa_acr_mk_verify_tasks(auto groups, auto mod_attrs, auto fn_map, auto data_map, auto allow_priv_p, auto acc) {
  if (al_is_null(groups)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_acr_mk_verify_tasks(
      al_tail(groups),
      mod_attrs,
      fn_map,
      data_map,
      allow_priv_p,
      al_cons(al_list(al_head(groups), mod_attrs, fn_map, data_map, allow_priv_p), acc)
    );
  }
}

/// Stack the reversed per-group accumulators onto acc in group order, as the sequential loop would.
// local
[[nodiscard]] AlVal xa_acr_verify_merge(auto res_vec, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_acr_verify_merge(
      res_vec,
      al_fx_add(i, int64_t{1}),
      n,
      xa_append_fast(al_at(res_vec, i), acc)
    );
  }
}

/// Parallel twin of xa-air-verify-mod-opts: the same module-level data, name and entry-alias checks, then every
/// function verified in contiguous parallel groups, returning the identical (ok-p errors) result in order.
[[nodiscard]] AlVal xa_acr_verify_mod_par(auto mod, auto allow_priv_p) {
  const auto funcs = xa_air_mod_funcs(mod);
  if (!al_truthy(xa_acr_pg_p(funcs))) {
    return xa_air_verify_mod_opts(mod, allow_priv_p);
  } else {
    const auto mod_attrs = xa_air_mod_attrs(mod);
    const auto ep = al_if((al_is_null(allow_priv_p) && al_truthy(xa_air_v_has_attr_p(mod_attrs, "privileged"))), [&]() { return al_list(al_cat("[AIR verify] ", al_cat(al_str(xa_air_mod_name(mod)), ": Module declares privileged attr without allow-privileged-p"))); }, [&]() { return nullptr; });
    const auto mod_priv_p = al_and(
      allow_priv_p,
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(mod_attrs, "privileged");
      }
    );
    const auto dm_res = xa_air_v_build_data_map_opts(xa_air_mod_data(mod), AlMap{}, mod_priv_p, ep);
    const auto data_map = al_head(dm_res);
    const auto fm_res = xa_air_v_build_fn_map(funcs, AlMap{}, al_tail(dm_res));
    const auto fn_map = xa_air_v_attach_eff_caps(funcs, al_head(fm_res), mod_priv_p);
    const auto e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, AlMap{}, al_tail(fm_res));
    const auto tasks = xa_acr_mk_verify_tasks(
      xa_acr_pg_fn_groups(funcs, xa_acr_pg_ntasks()),
      mod_attrs,
      fn_map,
      data_map,
      allow_priv_p,
      nullptr
    );
    const auto res_vec = al_pmap(xa_acr_verify_chunk, tasks);
    const auto errs = al_reverse(xa_acr_verify_merge(res_vec, int64_t{0}, al_len(res_vec), e1b));
    return al_list(al_is_null(errs), errs);
  }
}

/// Audit lmod/cmod0b/bclo-refs0 for unsupported features, rewrite actor ops/closures, optionally
/// insert entry and loop-header rt_acr_poll calls, fix effects, and verify via stock AIR verifier.
/// Large modules audit/rewrite and verify in ordered parallel groups (same result and first error).
[[nodiscard]] AlVal xa_acr_audit_and_rewrite_mod(auto lmod, auto cmod0b, auto bclo_refs0, auto preempt_p) {
  [[maybe_unused]] const auto _d0 = xa_acr_p_audit_sexp_stk(al_list(xa_air_mod_data(lmod)), "lmod-data");
  [[maybe_unused]] const auto _d1 = al_if(al_is_null(cmod0b), [&]() { return true; }, [&]() { return xa_acr_p_audit_sexp_stk(al_list(xa_cmod_xcmdata(cmod0b)), "cmod-data"); });
  [[maybe_unused]] const auto _d2 = al_if(al_is_null(cmod0b), [&]() { return true; }, [&]() { return xa_acr_p_audit_sexp_stk(al_list(xa_cmod_xcmquos(cmod0b)), "cmod-quotes"); });
  const auto bclo_new = xa_acr_p_filter_bclo_refs(bclo_refs0, nullptr);
  const auto fns0 = xa_air_mod_funcs(lmod);
  const auto mod_caps = al_if(al_is_null(cmod0b), [&]() { return nullptr; }, [&]() { return xa_cmod_caps(cmod0b); });
  const auto user_fns = xa_acr_p_fn_name_set(fns0, mod_caps, AlMap{});
  const auto poll_inst = xa_acr_p_mk_poll_inst();
  const auto pr = xa_acr_p_proc_fns_par(fns0, user_fns, preempt_p, poll_inst);
  const auto fns1 = xa_air_l_fix_effects_opts(al_nth(int64_t{0}, pr), nullptr);
  const auto lmod_new = xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    fns1,
    xa_air_mod_attrs(lmod)
  );
  const auto ver = xa_acr_verify_mod_par(lmod_new, nullptr);
  if (al_is_null(al_nth(int64_t{0}, ver))) {
    throw std::runtime_error(al_str(al_cat("acr-pass: AIR verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, ver)))));
  } else {
    return al_list(
      lmod_new,
      bclo_new,
      al_list(al_nth(int64_t{1}, pr), al_nth(int64_t{2}, pr), al_nth(int64_t{3}, pr))
    );
  }
}

/// Lower the 8 stage-1 def chunks in order on this thread, as xa-air-m4b-par-vhl-chunk lowers each chunk, raising
/// a chunk's lowering error; returns a list of (hfuncs chunk-data data-kinds) in chunk order.
// local
[[nodiscard]] AlVal xa_acr_fr_lower_chunks(auto tasks, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto task = al_at(tasks, i);
    const auto st0 = xa_air_l_mk_st(al_nth(int64_t{2}, task), AlMap{}, nullptr, al_nth(int64_t{0}, task));
    const auto st0a = xa_air_l_st_set_opts(
      st0,
      al_nth(int64_t{4}, task),
      nullptr,
      nullptr,
      al_nth(int64_t{3}, task)
    );
    const auto lr = xa_air_l_lower_defs_loop(al_nth(int64_t{1}, task), st0a, nullptr);
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      const auto chunk_data = al_tail(al_tail(lr));
      return xa_acr_fr_lower_chunks(
        tasks,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_list(
          al_head(al_tail(lr)),
          chunk_data,
          xa_air_h2l_build_data_kinds(chunk_data, AlMap{})
        ), acc)
      );
    }
  }
}

/// Concatenate every chunk's lowered functions in chunk order.
// local
[[nodiscard]] AlVal xa_acr_fr_all_hfns(auto chunks, auto acc_rev) {
  if (al_is_null(chunks)) {
    return al_reverse(acc_rev);
  } else {
    return xa_acr_fr_all_hfns(
      al_tail(chunks),
      xa_rev_prepend(al_nth(int64_t{0}, al_head(chunks)), acc_rev)
    );
  }
}

/// Concatenate every chunk's AIR data in chunk order (the stage-1 module data).
// local
[[nodiscard]] AlVal xa_acr_fr_all_data(auto chunks, auto acc_rev) {
  if (al_is_null(chunks)) {
    return al_reverse(acc_rev);
  } else {
    return xa_acr_fr_all_data(
      al_tail(chunks),
      xa_rev_prepend(al_nth(int64_t{1}, al_head(chunks)), acc_rev)
    );
  }
}

/// Total size weight of one function group.
// local
[[nodiscard]] AlVal xa_acr_fr_group_weight(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_acr_fr_group_weight(al_tail(fns), al_fx_add(acc, xa_air_hfn_weight(al_head(fns))));
  }
}

/// Push (weight . (canonical-index . task)) for every group of one chunk; returns (next-index . acc).
// local
[[nodiscard]] AlVal xa_acr_fr_push_groups(auto groups, auto dk, auto ctx, auto idx, auto acc) {
  if (al_is_null(groups)) {
    return al_cons(idx, acc);
  } else {
    return xa_acr_fr_push_groups(
      al_tail(groups),
      dk,
      ctx,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(xa_acr_fr_group_weight(al_head(groups), int64_t{0}), al_cons(idx, al_cons(al_head(groups), al_cons(dk, ctx)))), acc)
    );
  }
}

/// Build the weighted fused-pass tasks of all chunks in canonical (chunk, group) order.
// local
[[nodiscard]] AlVal xa_acr_fr_mk_tasks(auto chunks, auto cap, auto ctx, auto idx, auto acc) {
  if (al_is_null(chunks)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(chunks);
    const auto groups = xa_acr_pg_group_loop(
      al_head(xa_acr_pg_weigh_fns(al_nth(int64_t{0}, c), nullptr, int64_t{0})),
      cap,
      nullptr,
      int64_t{0},
      nullptr
    );
    const auto r = xa_acr_fr_push_groups(groups, al_nth(int64_t{2}, c), ctx, idx, acc);
    return xa_acr_fr_mk_tasks(al_tail(chunks), cap, ctx, al_head(r), al_tail(r));
  }
}

/// Name set of the fused pass, built before the functions are optimized: every function name maps to t, or to its
/// hook triple when its base name is a hook stub. It equals the xa-acr-p-fn-name-set map of the canonical path
/// whenever every stub passes xa-acr-p-check-hook-stub, which xa-acr-fr-check-stubs applies in the pool.
// local
[[nodiscard]] AlVal xa_acr_fr_name_set(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto nm = xa_air_fn_name(al_head(fns));
    const auto hk = xa_acr_p_hook_info(nm);
    return xa_acr_fr_name_set(
      al_tail(fns),
      xa_sb_put(nm, al_if(al_is_null(hk), [&]() { return true; }, [&]() { return hk; }), acc)
    );
  }
}

/// Apply xa-acr-p-check-hook-stub to every optimized, not yet rewritten function of a group that user-fns maps to a
/// hook triple (the same function form xa-acr-p-fn-name-set checks on the canonical path); raises on a bad stub.
// local
[[nodiscard]] AlVal xa_acr_fr_check_stubs(auto fns, auto user_fns) {
  if (al_is_null(fns)) {
    return true;
  } else if (al_is_pair(xa_sb_get_val(xa_air_fn_name(al_head(fns)), user_fns))) {
    [[maybe_unused]] const auto _ok = xa_acr_p_check_hook_stub(
      al_head(fns),
      xa_sb_get_val(xa_air_fn_name(al_head(fns)), user_fns)
    );
    return xa_acr_fr_check_stubs(al_tail(fns), user_fns);
  } else {
    return xa_acr_fr_check_stubs(al_tail(fns), user_fns);
  }
}

/// pmap-vec worker of the fused pass over one group (fns data-kinds user-fns preempt-p poll-inst bclo-tbl): stock
/// AIR-H opt -> H2L -> AIR-L opt, the stage-1 JIT/builtin-closure scans of the optimized functions, the hook-stub
/// checks, then the ACR audit/rewrite/poll. Returns (rewritten-fns n-fns n-rw n-polls jit-p bclo-refs-in-first-use-order).
// local
[[nodiscard]] AlVal xa_acr_fr_chunk(auto task) {
  const auto lfns = xa_air_par_vhl_list(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    nullptr,
    nullptr
  );
  const auto jit_p = al_or(
    xa_air_rt_any_jit_fn_p(lfns),
    [&]() -> AlVal {
      return xa_air_rt_any_jit_ref_p(xa_air_rt_shake_scan_mod_fns(lfns, nullptr));
    }
  );
  const auto br = xa_air_rt_collect_fns_bclos(lfns, al_nth(int64_t{5}, task), AlMap{}, nullptr);
  [[maybe_unused]] const auto _stubs = xa_acr_fr_check_stubs(lfns, al_nth(int64_t{2}, task));
  const auto pr = xa_acr_p_proc_fns(
    lfns,
    al_nth(int64_t{2}, task),
    al_nth(int64_t{3}, task),
    al_nth(int64_t{4}, task),
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  return al_list(
    al_nth(int64_t{0}, pr),
    al_nth(int64_t{1}, pr),
    al_nth(int64_t{2}, pr),
    al_nth(int64_t{3}, pr),
    jit_p,
    al_reverse(al_tail(br))
  );
}

/// Strip weights and canonical indices from LPT-sorted tasks: (task-vec . canonical-index-list).
// local
[[nodiscard]] AlVal xa_acr_fr_unzip(auto sorted, auto tasks_rev, auto idxs_rev) {
  if (al_is_null(sorted)) {
    return al_cons(xa_air_list_to_vec(al_reverse(tasks_rev)), al_reverse(idxs_rev));
  } else {
    const auto it = al_tail(al_head(sorted));
    return xa_acr_fr_unzip(
      al_tail(sorted),
      al_cons(al_tail(it), tasks_rev),
      al_cons(al_head(it), idxs_rev)
    );
  }
}

/// Index pool results by canonical task index.
// local
[[nodiscard]] AlVal xa_acr_fr_index_res(auto res_vec, auto p, auto idxs, auto m) {
  if (al_is_null(idxs)) {
    return m;
  } else {
    return xa_acr_fr_index_res(
      res_vec,
      al_fx_add(p, int64_t{1}),
      al_tail(idxs),
      xa_sb_put(al_head(idxs), al_at(res_vec, p), m)
    );
  }
}

/// Add the builtin-closure labels of one group (in first-use order) to the running first-use set.
// local
[[nodiscard]] AlVal xa_acr_fr_merge_refs(auto refs, auto seen, auto acc) {
  if (al_is_null(refs)) {
    return al_cons(seen, acc);
  } else if (al_truthy(xa_sb_has_p(al_head(refs), seen))) {
    return xa_acr_fr_merge_refs(al_tail(refs), seen, acc);
  } else {
    return xa_acr_fr_merge_refs(
      al_tail(refs),
      xa_sb_put(al_head(refs), true, seen),
      al_cons(al_head(refs), acc)
    );
  }
}

/// Fold group results in canonical order: (rewritten-fns n-fns n-rw n-polls jit-p bclo-seen bclo-acc-rev).
// local
[[nodiscard]] AlVal xa_acr_fr_fold(auto rm, auto i, auto n, auto acc_rev, auto n_fns, auto n_rw, auto n_polls, auto jit_p, auto seen, auto bacc) {
  if (i >= n) {
    return al_list(al_reverse(acc_rev), n_fns, n_rw, n_polls, jit_p, seen, bacc);
  } else {
    const auto r = xa_sb_get_val(i, rm);
    const auto mr = xa_acr_fr_merge_refs(al_nth(int64_t{5}, r), seen, bacc);
    return xa_acr_fr_fold(
      rm,
      al_fx_add(i, int64_t{1}),
      n,
      xa_rev_prepend(al_nth(int64_t{0}, r), acc_rev),
      al_fx_add(n_fns, al_nth(int64_t{1}, r)),
      al_fx_add(n_rw, al_nth(int64_t{2}, r)),
      al_fx_add(n_polls, al_nth(int64_t{3}, r)),
      al_or(jit_p, [&]() -> AlVal { return al_nth(int64_t{4}, r); }),
      al_head(mr),
      al_tail(mr)
    );
  }
}

/// Fused parallel front half for a parallel-size stage 1 (see the section comment); raises on any error, which
/// xa-acr-front answers by replaying the canonical front half.
[[nodiscard]] AlVal xa_acr_fr_fast(auto cmod0, auto top_fn, auto fn_lbl_map0, auto preempt_p, auto jit_msg) {
  const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
  if (al_truthy(xa_air_err_p(sr))) {
    throw std::runtime_error(al_str(al_tail(sr)));
  } else {
    const auto defs = al_nth(int64_t{1}, al_tail(sr));
    const auto n_defs = xa_list_len(defs);
    const auto tasks = xa_air_split_chunks_loop(
      defs,
      int64_t{0},
      int64_t{8},
      al_div(n_defs, int64_t{8}),
      al_mod(n_defs, int64_t{8}),
      int64_t{0},
      int64_t{1000000},
      al_nth(int64_t{0}, al_tail(sr)),
      top_fn,
      xa_air_l_cmod_pure_clo_p(cmod0, true),
      nullptr,
      nullptr,
      nullptr
    );
    const auto chunks = xa_acr_fr_lower_chunks(tasks, int64_t{0}, al_len(tasks), nullptr);
    const auto hfns = xa_acr_fr_all_hfns(chunks, nullptr);
    const auto mod_data = xa_acr_fr_all_data(chunks, nullptr);
    const auto bclo_tbl = xa_air_rt_bclo_table();
    const auto ctx = al_list(xa_acr_fr_name_set(hfns, AlMap{}), preempt_p, xa_acr_p_mk_poll_inst(), bclo_tbl);
    const auto cap = xa_acr_pg_cap(
      al_tail(xa_acr_pg_weigh_fns(hfns, nullptr, int64_t{0})),
      xa_acr_pg_ntasks()
    );
    const auto wtasks = xa_acr_fr_mk_tasks(chunks, cap, ctx, int64_t{0}, nullptr);
    const auto uz = xa_acr_fr_unzip(xa_air_wsort_desc(wtasks), nullptr, nullptr);
    const auto res_vec = al_pmap(xa_acr_fr_chunk, al_head(uz));
    const auto fr = xa_acr_fr_fold(
      xa_acr_fr_index_res(res_vec, int64_t{0}, al_tail(uz), AlMap{}),
      int64_t{0},
      al_len(res_vec),
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nullptr,
      AlMap{},
      nullptr
    );
    const auto lfns = al_nth(int64_t{0}, fr);
    const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfns, fn_lbl_map0, int64_t{0});
    const auto cmod0b = xa_air_emit_lam_clos(lfns, fn_lbl_map, top_fn, cmod0);
    const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
    const auto b1 = xa_air_rt_scan_sexp_bclos(
      mod_data,
      bclo_tbl,
      al_nth(int64_t{5}, fr),
      al_nth(int64_t{6}, fr)
    );
    if (al_truthy(al_nth(int64_t{4}, fr)) || al_truthy(xa_air_rt_any_jit_ref_p(al_tail(b1)))) {
      throw std::runtime_error(al_str(jit_msg));
    } else {
      const auto b2 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod0b), bclo_tbl, al_head(b1), al_tail(b1));
      const auto b3 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod0b), bclo_tbl, al_head(b2), al_tail(b2));
      [[maybe_unused]] const auto _d0 = xa_acr_p_audit_sexp_stk(al_list(mod_data), "lmod-data");
      [[maybe_unused]] const auto _d1 = xa_acr_p_audit_sexp_stk(al_list(xa_cmod_xcmdata(cmod0b)), "cmod-data");
      [[maybe_unused]] const auto _d2 = xa_acr_p_audit_sexp_stk(al_list(xa_cmod_xcmquos(cmod0b)), "cmod-quotes");
      const auto bclo_new = xa_acr_p_filter_bclo_refs(al_reverse(al_tail(b3)), nullptr);
      const auto lmod1 = xa_air_mk_mod(
        "module",
        mod_data,
        xa_air_l_fix_effects_opts(lfns, nullptr),
        al_list("target-independent")
      );
      const auto ver = xa_acr_verify_mod_par(lmod1, nullptr);
      if (al_is_null(al_nth(int64_t{0}, ver))) {
        throw std::runtime_error(al_str(al_cat("acr-pass: AIR verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, ver)))));
      } else {
        return al_list(
          top_fn,
          fn_lbl_map,
          cmod0b,
          data_map,
          lmod1,
          bclo_new,
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_nth(int64_t{3}, fr))
        );
      }
    }
  }
}

/// Canonical front half from a prepared module: the stock stage-1 body after frontend preparation (parallel
/// 8-chunk or sequential lowering exactly as xa-air-m4b-stage1-user), the JIT-host rejection with jit-msg, and
/// xa-acr-audit-and-rewrite-mod. Returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
[[nodiscard]] AlVal xa_acr_fr_seq(auto cmod0, auto top_fn, auto fn_lbl_map0, auto par_p, auto preempt_p, auto jit_msg) {
  const auto res_pr = [&]() -> AlVal {
    if (al_truthy(par_p)) {
      const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
      if (al_truthy(xa_air_err_p(sr))) {
        throw std::runtime_error(al_str(al_tail(sr)));
      } else {
        const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
        const auto defs = al_nth(int64_t{1}, al_tail(sr));
        const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
        const auto n_defs = xa_list_len(defs);
        const auto nworkers = int64_t{8};
        const auto qd = al_div(n_defs, nworkers);
        const auto rd = al_mod(n_defs, nworkers);
        const auto tasks = xa_air_split_chunks_loop(
          defs,
          int64_t{0},
          nworkers,
          qd,
          rd,
          int64_t{0},
          int64_t{1000000},
          fn_sigs,
          top_fn,
          pure_clo,
          nullptr,
          nullptr,
          nullptr
        );
        const auto res_vec = al_pmap(xa_air_m4b_par_vhl_chunk, tasks);
        const auto mpr = xa_air_merge_lower_chunks(res_vec, int64_t{0}, nullptr, nullptr);
        const auto lfuncs = al_head(mpr);
        const auto mod_data = al_tail(mpr);
        const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
        const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
        const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
        const auto lmod = xa_air_mk_mod("module", mod_data, lfuncs, al_list("target-independent"));
        return al_list(fn_lbl_map, cmod0b, data_map, lmod);
      }
    } else {
      const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
      const auto hmod = [&]() -> AlVal {
        if (al_truthy(xa_air_err_p(lr))) {
          throw std::runtime_error(al_str(al_tail(lr)));
        } else {
          return al_tail(lr);
        }
      }();
      const auto mod_data = xa_air_mod_data(hmod);
      const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
      const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
      const auto lfuncs = xa_air_mod_funcs(lmod);
      const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
      const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
      return al_list(fn_lbl_map, cmod0b, data_map, lmod);
    }
  }();
  const auto fn_lbl_map = al_nth(int64_t{0}, res_pr);
  const auto cmod0b = al_nth(int64_t{1}, res_pr);
  const auto lmod = al_nth(int64_t{3}, res_pr);
  if (al_truthy(xa_air_rt_mod_uses_jit_p(lmod))) {
    throw std::runtime_error(al_str(jit_msg));
  } else {
    const auto pass_res = xa_acr_audit_and_rewrite_mod(
      lmod,
      cmod0b,
      xa_air_rt_collect_bclo_refs(lmod, cmod0b),
      preempt_p
    );
    return al_list(
      top_fn,
      fn_lbl_map,
      cmod0b,
      al_nth(int64_t{2}, res_pr),
      al_nth(int64_t{0}, pass_res),
      al_nth(int64_t{1}, pass_res),
      al_nth(int64_t{2}, pass_res)
    );
  }
}

/// ACR front half shared by the x86-64 and AArch64 pipelines: prepare the user module once (as stock stage 1 does),
/// then take the fused parallel fast path for parallel-size programs, replaying the canonical front half on any
/// fast-path error; returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_front(auto forms, auto o2_p, auto preempt_p, auto jit_msg) {
  const auto cmod00 = xa_air_prep_cmod_opts(forms, "all", true, nullptr, true, o2_p, nullptr, nullptr, true);
  const auto cmod0 = al_if(al_truthy(preempt_p), [&]() { return xa_cmod_with_acr_preempt(cmod00); }, [&]() { return cmod00; });
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod0)), xa_list_len(xa_cmod_xcmtops(cmod0)));
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto sb = xa_cmod_sandbox_p(cmod0);
  const auto par_p = (al_is_null(sb) &&
    al_is_null(xa_cmod_caps(cmod0)) &&
    (n_f0 >= int64_t{160}) &&
    al_is_null(xa_air_wproof_module_proposals_p(cmod0)));
  if (!al_truthy(par_p)) {
    return xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, nullptr, preempt_p, jit_msg);
  } else {
    const auto r = al_try([=]() -> AlVal {
      return xa_acr_fr_fast(cmod0, top_fn, fn_lbl_map0, preempt_p, jit_msg);
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, true, preempt_p, jit_msg);
    }
  }
}

/// Return t iff external jump target lbl is a known noreturn error trap or unwind/guard exit.
// local
[[nodiscard]] AlVal xa_acr_cfg_known_trap_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(lbl, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return al_or(
            xa_acr_p_starts_with_p(lbl, "rt_err_"),
            [&]() -> AlVal {
              return al_or(
                xa_acr_p_starts_with_p(lbl, "rt_prim_oob"),
                [&]() -> AlVal {
                  return al_or(
                    xa_acr_p_starts_with_p(lbl, "rt_tail_guard"),
                    [&]() -> AlVal {
                      return (al_equal(lbl, "rt_div_zero") ||
                        al_equal(lbl, "rt_fatal_str") ||
                        al_equal(lbl, "rt_gc_oom") ||
                        al_equal(lbl, "rt_sb_stack_err") ||
                        al_equal(lbl, "rt_sb_cap_err") ||
                        al_equal(lbl, "rt_sandbox_fuel_err") ||
                        al_equal(lbl, "rt_b_error") ||
                        al_equal(lbl, "rt_unwind_return"));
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

/// Update jump-table register tracking state across one non-terminating instruction using a strict
/// whitelist matching xa-be-x64-emit-switch-jtbl so no clobber can spoof a jump-table dispatch.
// local
[[nodiscard]] AlVal xa_acr_cfg_step_jtbl(auto op, auto ins, auto jst, auto tpfx) {
  if (op == int64_t{15}) {
    const auto r = al_nth(int64_t{1}, ins);
    const auto lbl = al_nth(int64_t{2}, ins);
    if (al_is_str(lbl) && al_truthy(xa_acr_p_starts_with_p(lbl, tpfx))) {
      return al_list(al_sym("lea"), r, lbl);
    } else {
      return nullptr;
    }
  } else if (op == int64_t{44}) {
    const auto dst = al_nth(int64_t{1}, ins);
    const auto base = al_nth(int64_t{2}, ins);
    if (al_is_pair(jst) &&
      al_eq(al_head(jst), al_sym("lea")) &&
      (al_nth(int64_t{1}, jst) == dst) &&
      (al_nth(int64_t{1}, jst) == base)) {
      return al_list(al_sym("loaded"), dst, al_nth(int64_t{2}, jst));
    } else {
      return nullptr;
    }
  } else if ((op == int64_t{1}) ||
    ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) ||
    (op == int64_t{4}) ||
    (((op == int64_t{163}) || (op == int64_t{27})) &&
      (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)))) {
    if (al_is_pair(jst) &&
      al_eq(al_head(jst), al_sym("loaded")) &&
      (!(al_nth(int64_t{1}, jst) == al_nth(int64_t{1}, ins)))) {
      return jst;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Exact 10-byte x86-64 GS-mode reduction decrement: sub qword ptr gs:[122880], 1.
[[nodiscard]] AlVal xa_acr_inline_dec_bytes_gs() {
  return al_bytes_concat(al_list(
    al_bytes_u32(int64_t{746801253}),
    al_bytes_byte(int64_t{37}),
    al_bytes_u32(int64_t{122880}),
    al_bytes_byte(int64_t{1})
  ));
}

/// Exact 8-byte x86-64 tc-r15 reduction decrement: sub qword ptr [r15 + 122880], 1.
[[nodiscard]] AlVal xa_acr_inline_dec_bytes_r15() {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{73}),
    al_bytes_byte(int64_t{131}),
    al_bytes_byte(int64_t{175}),
    al_bytes_u32(int64_t{122880}),
    al_bytes_byte(int64_t{1})
  ));
}

/// Extract the function's entry label string for globally unique inline-poll local labels, falling back to fname.
// local
[[nodiscard]] AlVal xa_acr_fn_poll_tag(auto ir, auto fname) {
  if (al_is_pair(ir) &&
    al_is_pair(al_head(ir)) &&
    (al_equal(al_head(al_head(ir)), int64_t{0}) || al_eq(al_head(al_head(ir)), al_sym("lbl"))) &&
    al_is_pair(al_tail(al_head(ir))) &&
    al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return al_nth(int64_t{1}, al_head(ir));
  } else {
    return fname;
  }
}

/// Rewrite every (9 "rt_acr_poll") in normalized x86-64 IR into an inline 2-instruction decrement+jcc
/// fast path with a cold (call "rt_acr_poll_slow") stub appended at the function tail.
// local
[[nodiscard]] AlVal xa_acr_inline_poll_x64_loop(auto xs, auto tag, auto dec_b, auto idx, auto acc, auto stubs, auto orig) {
  if (al_is_null(xs)) {
    if (al_is_null(stubs)) {
      return orig;
    } else {
      return xa_append_fast(al_reverse(acc), al_reverse(stubs));
    }
  } else {
    const auto ins = al_head(xs);
    if (al_is_pair(ins) &&
      al_equal(al_head(ins), int64_t{9}) &&
      al_is_pair(al_tail(ins)) &&
      al_equal(al_nth(int64_t{1}, ins), "rt_acr_poll")) {
      const auto sfx = al_cat(tag, al_cat("_", al_str(idx)));
      const auto cold_lbl = al_cat(".Lacr_p_", sfx);
      const auto res_lbl = al_cat(".Lacr_pr_", sfx);
      const auto acc1 = al_cons(al_list(int64_t{0}, res_lbl), al_cons(al_list(int64_t{5}, "le", cold_lbl), al_cons(al_list(int64_t{48}, dec_b), acc)));
      const auto st1 = al_cons(al_list(int64_t{7}, res_lbl), al_cons(al_list(int64_t{9}, "rt_acr_poll_slow"), al_cons(al_list(int64_t{0}, cold_lbl), stubs)));
      return xa_acr_inline_poll_x64_loop(
        al_tail(xs),
        tag,
        dec_b,
        al_fx_add(idx, int64_t{1}),
        acc1,
        st1,
        orig
      );
    } else {
      return xa_acr_inline_poll_x64_loop(
        al_tail(xs),
        tag,
        dec_b,
        idx,
        al_cons(ins, acc),
        stubs,
        orig
      );
    }
  }
}

/// Inline preemption fast paths in compiled x86-64 user function IR (GS mode when r15-p is nil, tc-r15 when truthy).
[[nodiscard]] AlVal xa_acr_inline_poll_x64(auto ir, auto fname, auto r15_p) {
  return xa_acr_inline_poll_x64_loop(
    ir,
    xa_acr_fn_poll_tag(ir, fname),
    al_if(al_truthy(r15_p), [&]() { return xa_acr_inline_dec_bytes_r15(); }, [&]() { return xa_acr_inline_dec_bytes_gs(); }),
    int64_t{0},
    nullptr,
    nullptr,
    ir
  );
}

/// Rewrite every (bl "rt_acr_poll") in AArch64 user IR into an inline TC+122880 decrement+bcond fast path
/// using IP0/IP1 scratch regs (x16/x17) with a cold (bl "rt_acr_poll_slow") stub appended at the function tail.
// local
[[nodiscard]] AlVal xa_acr_inline_poll_a64_loop(auto xs, auto tag, auto idx, auto acc, auto stubs, auto orig) {
  if (al_is_null(xs)) {
    if (al_is_null(stubs)) {
      return orig;
    } else {
      return xa_append_fast(al_reverse(acc), al_reverse(stubs));
    }
  } else {
    const auto ins = al_head(xs);
    if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("bl")) &&
      al_is_pair(al_tail(ins)) &&
      al_equal(al_nth(int64_t{1}, ins), "rt_acr_poll")) {
      const auto sfx = al_cat(tag, al_cat("_", al_str(idx)));
      const auto cold_lbl = al_cat(".Lacr_p_", sfx);
      const auto res_lbl = al_cat(".Lacr_pr_", sfx);
      const auto acc1 = al_cons(al_list(al_sym("lbl"), res_lbl), al_cons(al_list(al_sym("bcond"), "le", cold_lbl), al_cons(al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}), al_cons(al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}), al_cons(al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}), al_cons(al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}), acc))))));
      const auto st1 = al_cons(al_list(al_sym("b"), res_lbl), al_cons(al_list(al_sym("bl"), "rt_acr_poll_slow"), al_cons(al_list(al_sym("lbl"), cold_lbl), stubs)));
      return xa_acr_inline_poll_a64_loop(
        al_tail(xs),
        tag,
        al_fx_add(idx, int64_t{1}),
        acc1,
        st1,
        orig
      );
    } else {
      return xa_acr_inline_poll_a64_loop(al_tail(xs), tag, idx, al_cons(ins, acc), stubs, orig);
    }
  }
}

/// Inline preemption fast paths in compiled AArch64 user function IR.
[[nodiscard]] AlVal xa_acr_inline_poll_a64(auto ir, auto fname) {
  return xa_acr_inline_poll_a64_loop(
    ir,
    xa_acr_fn_poll_tag(ir, fname),
    int64_t{0},
    nullptr,
    nullptr,
    ir
  );
}

/// True iff normalized x86-64 instruction ins is the exact active-mode reduction decrement byte sequence.
// local
[[nodiscard]] AlVal xa_acr_cfg_inline_dec_p(auto ins, auto dec_b) {
  return (al_is_pair(ins) &&
    (al_head(ins) == int64_t{48}) &&
    al_is_pair(al_tail(ins)) &&
    al_is_str(al_nth(int64_t{1}, ins)) &&
    al_equal(al_nth(int64_t{1}, ins), dec_b));
}

/// Pre-scan normalized x86-64 IR for exact cold poll stubs: (0 .L...) (9 "rt_acr_poll_slow") (7|8 resume-lbl).
/// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
[[nodiscard]] AlVal xa_acr_cfg_scan_cold_stubs(auto xs, auto addr_refs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_is_pair(ins) && (al_head(ins) == int64_t{0}) && al_is_pair(al_tail(ins))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_sb_has_p(lbl, cm))) {
        return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, al_sym("bad"), cm));
      } else if (al_is_str(lbl) &&
        al_truthy(xa_acr_p_starts_with_p(lbl, ".L")) &&
        (!(al_truthy(xa_sb_has_p(lbl, addr_refs)))) &&
        al_is_pair(rest) &&
        al_is_pair(al_tail(rest)) &&
        al_equal(al_head(rest), al_list(int64_t{9}, "rt_acr_poll_slow")) &&
        al_is_pair(al_head(al_tail(rest))) &&
        (al_equal(al_head(al_head(al_tail(rest))), int64_t{7}) ||
          al_equal(al_head(al_head(al_tail(rest))), int64_t{8})) &&
        al_is_pair(al_tail(al_head(al_tail(rest)))) &&
        al_truthy(xa_acr_cfg_local_lbl_p(al_nth(int64_t{1}, al_head(al_tail(rest)))))) {
        return xa_acr_cfg_scan_cold_stubs(
          rest,
          addr_refs,
          xa_sb_put(lbl, al_cons(al_sym("ok"), al_nth(int64_t{1}, al_head(al_tail(rest)))), cm)
        );
      } else {
        return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, al_sym("bad"), cm));
      }
    } else {
      return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, cm);
    }
  }
}

/// Match a verified x86-64 inline poll fast path: exact dec + (5|6 "le" cold) + (0 resume) with matching cold stub.
/// Returns resume-lbl on exact match, or nil.
// local
[[nodiscard]] AlVal xa_acr_cfg_match_inline_poll(auto ins, auto rest, auto cold_map, auto dec_b) {
  if (al_truthy(xa_acr_cfg_inline_dec_p(ins, dec_b)) &&
    al_is_pair(rest) &&
    al_is_pair(al_tail(rest))) {
    const auto jins = al_head(rest);
    const auto lins = al_head(al_tail(rest));
    if (al_is_pair(jins) &&
      (al_equal(al_head(jins), int64_t{5}) || al_equal(al_head(jins), int64_t{6})) &&
      al_is_pair(al_tail(jins)) &&
      al_equal(al_nth(int64_t{1}, jins), "le") &&
      al_is_pair(al_tail(al_tail(jins))) &&
      al_is_pair(lins) &&
      al_equal(al_head(lins), int64_t{0}) &&
      al_is_pair(al_tail(lins))) {
      const auto cold_lbl = al_nth(int64_t{2}, jins);
      const auto res_lbl = al_nth(int64_t{1}, lins);
      const auto st = xa_sb_get_val(cold_lbl, cold_map);
      if (al_is_pair(st) && al_eq(al_head(st), al_sym("ok")) && al_equal(al_tail(st), res_lbl)) {
        return res_lbl;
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

/// Construct a raw machine basic block record before local-label resolution:
/// (list bid icnt poll-p term-kind term-arg fall-p lbls-rev).
// local
[[nodiscard]] AlVal xa_acr_cfg_mk_raw(auto bid, auto icnt, auto poll_p, auto tkind, auto targ, auto fall_p, auto lbls_rev) {
  return al_list(bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev);
}

/// Partition normalized x86-64 IR into machine basic blocks, splitting immediately after every
/// (call "rt_acr_poll") or verified inline decrement+jcc+cold-stub poll so every poll-free path is exact.
// local
[[nodiscard]] AlVal xa_acr_cfg_split(auto xs, auto bid, auto icnt, auto jst, auto lbls_rev, auto lbl_map, auto raw_acc, auto cold_map, auto dec_b, auto tpfx) {
  if (al_is_null(xs)) {
    if ((icnt > int64_t{0}) || (!al_is_null(lbls_rev))) {
      return al_cons(al_reverse(al_cons(xa_acr_cfg_mk_raw(bid, icnt, nullptr, al_sym("none"), nullptr, nullptr, lbls_rev), raw_acc)), lbl_map);
    } else {
      return al_cons(al_reverse(raw_acc), lbl_map);
    }
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto in_res = al_if((op == int64_t{48}), [&]() { return xa_acr_cfg_match_inline_poll(ins, rest, cold_map, dec_b); }, [&]() { return nullptr; });
    if (!al_is_null(in_res)) {
      const auto blk = xa_acr_cfg_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{2}),
        true,
        al_sym("poll"),
        nullptr,
        nullptr,
        lbls_rev
      );
      const auto nbid = al_fx_add(bid, int64_t{1});
      return xa_acr_cfg_split(
        al_tail(al_tail(rest)),
        nbid,
        int64_t{0},
        nullptr,
        al_list(in_res),
        xa_sb_put(in_res, nbid, lbl_map),
        al_cons(blk, raw_acc),
        cold_map,
        dec_b,
        tpfx
      );
    } else if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (icnt > int64_t{0}) {
        const auto blk = xa_acr_cfg_mk_raw(bid, icnt, nullptr, al_sym("fall"), nullptr, true, lbls_rev);
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_acr_cfg_split(
          rest,
          nbid,
          int64_t{0},
          nullptr,
          al_list(lbl),
          xa_sb_put(lbl, nbid, lbl_map),
          al_cons(blk, raw_acc),
          cold_map,
          dec_b,
          tpfx
        );
      } else {
        return xa_acr_cfg_split(
          rest,
          bid,
          int64_t{0},
          nullptr,
          al_cons(lbl, lbls_rev),
          xa_sb_put(lbl, bid, lbl_map),
          raw_acc,
          cold_map,
          dec_b,
          tpfx
        );
      }
    } else if ((op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_acr_cfg_split(
        rest,
        bid,
        icnt,
        jst,
        lbls_rev,
        lbl_map,
        raw_acc,
        cold_map,
        dec_b,
        tpfx
      );
    } else if (op == int64_t{9}) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto nic = al_fx_add(icnt, int64_t{1});
      if (al_equal(tgt, "rt_acr_poll")) {
        const auto blk = xa_acr_cfg_mk_raw(bid, nic, true, al_sym("poll"), nullptr, nullptr, lbls_rev);
        return xa_acr_cfg_split(
          rest,
          al_fx_add(bid, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          lbl_map,
          al_cons(blk, raw_acc),
          cold_map,
          dec_b,
          tpfx
        );
      } else if (al_truthy(xa_acr_cfg_known_trap_p(tgt))) {
        const auto has_ud2 = (al_is_pair(rest) && al_is_pair(al_head(rest)) && (al_head(al_head(rest)) == int64_t{75}));
        const auto rest1 = al_if(al_truthy(has_ud2), [&]() { return al_tail(rest); }, [&]() { return rest; });
        const auto nic1 = al_if(al_truthy(has_ud2), [&]() { return al_fx_add(nic, int64_t{1}); }, [&]() { return nic; });
        const auto blk = xa_acr_cfg_mk_raw(bid, nic1, nullptr, al_sym("trap"), tgt, nullptr, lbls_rev);
        return xa_acr_cfg_split(
          rest1,
          al_fx_add(bid, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          lbl_map,
          al_cons(blk, raw_acc),
          cold_map,
          dec_b,
          tpfx
        );
      } else {
        return xa_acr_cfg_split(
          rest,
          bid,
          nic,
          nullptr,
          lbls_rev,
          lbl_map,
          raw_acc,
          cold_map,
          dec_b,
          tpfx
        );
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto blk = xa_acr_cfg_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("jcc"),
        al_nth(int64_t{2}, ins),
        true,
        lbls_rev
      );
      return xa_acr_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        cold_map,
        dec_b,
        tpfx
      );
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto blk = xa_acr_cfg_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("jmp"),
        al_nth(int64_t{1}, ins),
        nullptr,
        lbls_rev
      );
      return xa_acr_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        cold_map,
        dec_b,
        tpfx
      );
    } else if (op == int64_t{21}) {
      const auto blk = xa_acr_cfg_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("ret"),
        nullptr,
        nullptr,
        lbls_rev
      );
      return xa_acr_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        cold_map,
        dec_b,
        tpfx
      );
    } else if (op == int64_t{60}) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto is_jtbl = (al_is_pair(jst) && al_eq(al_head(jst), al_sym("loaded")) && (al_nth(int64_t{1}, jst) == r));
      const auto blk = xa_acr_cfg_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        (al_truthy(is_jtbl) ? al_sym("jtbl") : al_sym("jmp-r")),
        al_if(al_truthy(is_jtbl), [&]() { return al_nth(int64_t{2}, jst); }, [&]() { return r; }),
        nullptr,
        lbls_rev
      );
      return xa_acr_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        cold_map,
        dec_b,
        tpfx
      );
    } else {
      return xa_acr_cfg_split(
        rest,
        bid,
        al_fx_add(icnt, int64_t{1}),
        xa_acr_cfg_step_jtbl(op, ins, jst, tpfx),
        lbls_rev,
        lbl_map,
        raw_acc,
        cold_map,
        dec_b,
        tpfx
      );
    }
  }
}

/// True iff any label in lbls starts with pfx.
// local
[[nodiscard]] AlVal xa_acr_cfg_lbls_has_pfx_p(auto lbls, auto pfx) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_truthy(xa_acr_p_starts_with_p(al_head(lbls), pfx))) {
    return true;
  } else {
    return xa_acr_cfg_lbls_has_pfx_p(al_tail(lbls), pfx);
  }
}

/// Collect local block IDs for one switch jump table starting immediately after its jmp-r block:
/// contiguous <objpfx>xjta_* trampoline blocks up through the switch's <objpfx>xjtd_* default block.
// local
[[nodiscard]] AlVal xa_acr_cfg_scan_local_jtbl(auto raw_vec, auto i, auto nb, auto apfx, auto dpfx, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if (al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx))) {
      return xa_acr_cfg_scan_local_jtbl(
        raw_vec,
        al_fx_add(i, int64_t{1}),
        nb,
        apfx,
        dpfx,
        al_cons(i, acc)
      );
    } else if (al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))) {
      return al_reverse(al_cons(i, acc));
    } else if (al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, ".Lswdr_"))) {
      return xa_acr_cfg_scan_local_jtbl(raw_vec, al_fx_add(i, int64_t{1}), nb, apfx, dpfx, acc);
    } else {
      return al_reverse(acc);
    }
  }
}

/// Fallback: collect all block IDs in the function carrying any <objpfx>xjta_* or <objpfx>xjtd_* label.
// local
[[nodiscard]] AlVal xa_acr_cfg_all_jtbl_targets(auto raw_vec, auto i, auto nb, auto apfx, auto dpfx, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if (al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx)) ||
      al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))) {
      return xa_acr_cfg_all_jtbl_targets(
        raw_vec,
        al_fx_add(i, int64_t{1}),
        nb,
        apfx,
        dpfx,
        al_cons(i, acc)
      );
    } else {
      return xa_acr_cfg_all_jtbl_targets(raw_vec, al_fx_add(i, int64_t{1}), nb, apfx, dpfx, acc);
    }
  }
}

/// Append block ID dst to succs if not already present.
// local
[[nodiscard]] AlVal xa_acr_cfg_add_succ(auto dst, auto succs) {
  if (al_truthy(xa_air_v_in_list_p(dst, succs))) {
    return succs;
  } else {
    return al_cons(dst, succs);
  }
}

/// Walk newly prepended cmod .data entries (from cur down to stop-tail) and map each <tpfx>* label
/// to its list of target label strings for exact post-RA x86-64 jump-table CFG verification.
[[nodiscard]] AlVal xa_acr_extract_jtbls_pfx(auto cur, auto stop_tail, auto tgts, auto acc, auto tpfx) {
  if (al_is_null(cur) || al_eq(cur, stop_tail)) {
    return acc;
  } else {
    const auto it = al_head(cur);
    const auto op = al_if((al_is_pair(it) && al_is_int(al_head(it))), [&]() { return al_head(it); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{47}) && al_is_pair(al_tail(it)) && al_is_str(al_nth(int64_t{1}, it))) {
      return xa_acr_extract_jtbls_pfx(
        al_tail(cur),
        stop_tail,
        al_cons(al_nth(int64_t{1}, it), tgts),
        acc,
        tpfx
      );
    } else if ((op == int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it)) &&
      al_truthy(xa_acr_p_starts_with_p(al_nth(int64_t{1}, it), tpfx))) {
      return xa_acr_extract_jtbls_pfx(
        al_tail(cur),
        stop_tail,
        nullptr,
        xa_sb_put(al_nth(int64_t{1}, it), tgts, acc),
        tpfx
      );
    } else {
      return xa_acr_extract_jtbls_pfx(al_tail(cur), stop_tail, nullptr, acc, tpfx);
    }
  }
}

/// Whole-program wrapper for `xa-acr-extract-jtbls-pfx` matching unprefixed `xjtbl_*` labels.
[[nodiscard]] AlVal xa_acr_extract_jtbls(auto cur, auto stop_tail, auto tgts, auto acc) {
  return xa_acr_extract_jtbls_pfx(cur, stop_tail, tgts, acc, "xjtbl_");
}

/// Resolve a table's target labels to unique blocks, including repeated default slots and aliases.
// local
[[nodiscard]] AlVal xa_acr_cfg_resolve_jtbl_tgts(auto tgts, auto lbl_map, auto fn_name, auto tlbl, auto seen, auto acc) {
  if (al_is_null(tgts)) {
    return al_reverse(acc);
  } else {
    const auto bid = xa_sb_get_val(al_head(tgts), lbl_map);
    if (al_is_null(bid)) {
      throw std::runtime_error(al_str(xa_cat4("acr-cfg: jump table ", tlbl, " references unknown label in ", fn_name)));
    } else if (al_truthy(xa_sb_has_p(bid, seen))) {
      return xa_acr_cfg_resolve_jtbl_tgts(al_tail(tgts), lbl_map, fn_name, tlbl, seen, acc);
    } else {
      return xa_acr_cfg_resolve_jtbl_tgts(
        al_tail(tgts),
        lbl_map,
        fn_name,
        tlbl,
        xa_sb_put(bid, true, seen),
        al_cons(bid, acc)
      );
    }
  }
}

/// Resolve raw machine blocks into (list icnt-vec succs-vec ext-vec) representing the poll-free CFG.
// local
[[nodiscard]] AlVal xa_acr_cfg_resolve(auto raw_vec, auto i, auto nb, auto lbl_map, auto jtbl_map, auto fn_name, auto apfx, auto dpfx, auto ic_acc, auto sc_acc, auto ex_acc) {
  if (i >= nb) {
    return al_list(
      xa_air_list_to_vec(al_reverse(ic_acc)),
      xa_air_list_to_vec(al_reverse(sc_acc)),
      xa_air_list_to_vec(al_reverse(ex_acc))
    );
  } else {
    const auto rb = al_at(raw_vec, i);
    const auto icnt = al_nth(int64_t{1}, rb);
    const auto poll_p = al_nth(int64_t{2}, rb);
    const auto tkind = al_nth(int64_t{3}, rb);
    const auto targ = al_nth(int64_t{4}, rb);
    const auto fall_p = al_nth(int64_t{5}, rb);
    const auto next_bid = al_fx_add(i, int64_t{1});
    const auto s0 = al_if(((!al_truthy(poll_p)) && al_truthy(fall_p) && (next_bid < nb)), [&]() { return al_list(next_bid); }, [&]() { return nullptr; });
    const auto res = [&]() -> AlVal {
      if (al_truthy(poll_p)) {
        return al_cons(nullptr, nullptr);
      } else if (al_eq(tkind, al_sym("jmp")) || al_eq(tkind, al_sym("jcc"))) {
        const auto hit = xa_sb_get(targ, lbl_map);
        if (!al_is_null(hit)) {
          return al_cons(xa_acr_cfg_add_succ(al_tail(hit), s0), nullptr);
        } else if (al_truthy(xa_acr_cfg_known_trap_p(targ))) {
          return al_cons(s0, nullptr);
        } else {
          return al_cons(s0, targ);
        }
      } else if (al_eq(tkind, al_sym("jtbl"))) {
        const auto jhit = al_if(al_is_null(jtbl_map), [&]() { return nullptr; }, [&]() { return xa_sb_get(targ, jtbl_map); });
        if (!al_is_null(jhit)) {
          const auto tgts = xa_acr_cfg_resolve_jtbl_tgts(
            al_tail(jhit),
            lbl_map,
            fn_name,
            al_str(targ),
            nullptr,
            nullptr
          );
          if (al_is_null(tgts)) {
            throw std::runtime_error(al_str(al_cat("acr-cfg: empty jump table ", al_cat(al_str(targ), al_cat(" in ", fn_name)))));
          } else {
            return al_cons(tgts, nullptr);
          }
        } else if (!al_is_null(jtbl_map)) {
          throw std::runtime_error(al_str(xa_cat4(
      "acr-cfg: jump table ",
      al_str(targ),
      " missing from .data metadata in ",
      fn_name
    )));
        } else {
          const auto loc = xa_acr_cfg_scan_local_jtbl(raw_vec, next_bid, nb, apfx, dpfx, nullptr);
          const auto tgts = al_if((!al_is_null(loc)), [&]() { return loc; }, [&]() { return xa_acr_cfg_all_jtbl_targets(raw_vec, int64_t{0}, nb, apfx, dpfx, nullptr); });
          if (al_is_null(tgts)) {
            throw std::runtime_error(al_str(al_cat("acr-cfg: switch jump table has no local xjta_/xjtd_ targets in ", fn_name)));
          } else {
            return al_cons(tgts, nullptr);
          }
        }
      } else if (al_eq(tkind, al_sym("jmp-r"))) {
        return al_cons(nullptr, al_cat("jmp-r:", al_str(targ)));
      } else {
        return al_cons(s0, nullptr);
      }
    }();
    return xa_acr_cfg_resolve(
      raw_vec,
      al_fx_add(i, int64_t{1}),
      nb,
      lbl_map,
      jtbl_map,
      fn_name,
      apfx,
      dpfx,
      al_cons(icnt, ic_acc),
      al_cons(al_head(res), sc_acc),
      al_cons(al_tail(res), ex_acc)
    );
  }
}

/// Mark every target in succs as having at least one incoming CFG edge.
// local
[[nodiscard]] AlVal xa_acr_cfg_mark_succs(auto succs, auto has_in) {
  if (al_is_null(succs)) {
    return has_in;
  } else {
    return xa_acr_cfg_mark_succs(al_tail(succs), xa_sb_put(al_head(succs), true, has_in));
  }
}

/// Build set of blocks with at least one incoming edge (including fallthrough from poll blocks).
// local
[[nodiscard]] AlVal xa_acr_cfg_collect_indeg(auto raw_vec, auto succs_v, auto i, auto nb, auto has_in) {
  if (i >= nb) {
    return has_in;
  } else {
    const auto rb = al_at(raw_vec, i);
    const auto poll_p = al_nth(int64_t{2}, rb);
    const auto has1 = xa_acr_cfg_mark_succs(al_at(succs_v, i), has_in);
    const auto has2 = al_if((al_truthy(poll_p) && (al_fx_add(i, int64_t{1}) < nb)), [&]() { return xa_sb_put(al_fx_add(i, int64_t{1}), true, has1); }, [&]() { return has1; });
    return xa_acr_cfg_collect_indeg(raw_vec, succs_v, al_fx_add(i, int64_t{1}), nb, has2);
  }
}

/// True iff lbl is function-local: a number (the encoder resolves numeric labels only inside their own
/// function) or a ".L" string. Any other string label is global and can be entered from outside.
// local
[[nodiscard]] AlVal xa_acr_cfg_local_lbl_p(auto lbl) {
  return al_or(al_is_int(lbl), [&]() -> AlVal { return xa_acr_p_starts_with_p(lbl, ".L"); });
}

/// True iff a block's labels include a global entry label other than an <objpfx>xjta_/<objpfx>xjtd_ jump-table target,
/// which is entered only through a jtbl edge (enforced by xa-acr-cfg-check-jtbl-covered).
// local
[[nodiscard]] AlVal xa_acr_cfg_lbls_global_p(auto lbls, auto apfx, auto dpfx) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if ((!al_truthy(xa_acr_cfg_local_lbl_p(al_head(lbls)))) &&
    (!(al_truthy(xa_acr_p_starts_with_p(al_head(lbls), apfx)))) &&
    (!(al_truthy(xa_acr_p_starts_with_p(al_head(lbls), dpfx))))) {
    return true;
  } else {
    return xa_acr_cfg_lbls_global_p(al_tail(lbls), apfx, dpfx);
  }
}

/// Add every string operand of one instruction to refs. A string always names a label; a number in a non-label
/// op is a register or an immediate that the encoder never resolves as a label.
// local
[[nodiscard]] AlVal xa_acr_cfg_add_str_operands(auto ops, auto refs) {
  if (al_is_null(ops)) {
    return refs;
  } else if (al_is_str(al_head(ops))) {
    return xa_acr_cfg_add_str_operands(al_tail(ops), xa_sb_put(al_head(ops), true, refs));
  } else {
    return xa_acr_cfg_add_str_operands(al_tail(ops), refs);
  }
}

/// Collect address-taken labels over every instruction, dead blocks included: the label operand of each non-branch
/// label op (call 9, lea/load/store-rip 15-17, quad-label 47) plus any string operand of other non-label ops. A
/// catch frame's handler lea makes its landing pad enterable by runtime unwind. Branch targets (ops 5-8) are CFG
/// edges, not entries, and label definitions (op 0) are not references.
// local
[[nodiscard]] AlVal xa_acr_cfg_addr_refs(auto xs, auto refs) {
  if (al_is_null(xs)) {
    return refs;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if ((op <= int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8})) {
      return xa_acr_cfg_addr_refs(al_tail(xs), refs);
    } else if ((op == int64_t{15}) || (op == int64_t{16})) {
      return xa_acr_cfg_addr_refs(al_tail(xs), xa_sb_put(al_nth(int64_t{2}, ins), true, refs));
    } else if ((op == int64_t{9}) || (op == int64_t{17}) || (op == int64_t{47})) {
      return xa_acr_cfg_addr_refs(al_tail(xs), xa_sb_put(al_nth(int64_t{1}, ins), true, refs));
    } else {
      return xa_acr_cfg_addr_refs(al_tail(xs), xa_acr_cfg_add_str_operands(al_tail(ins), refs));
    }
  }
}

/// True iff any label in lbls is in the address-taken label set refs.
// local
[[nodiscard]] AlVal xa_acr_cfg_lbls_in_refs_p(auto lbls, auto refs) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(al_head(lbls), refs))) {
    return true;
  } else {
    return xa_acr_cfg_lbls_in_refs_p(al_tail(lbls), refs);
  }
}

/// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
/// address-taken label, regardless of incoming edges. An edge from a dead block or a polled path never shields a
/// landing pad that runtime unwind enters directly. An unreferenced local label (dead code left behind by -O2
/// jump threading) never executes, so its block is not a root.
// local
[[nodiscard]] AlVal xa_acr_cfg_collect_roots(auto raw_vec, auto i, auto nb, auto refs, auto apfx, auto dpfx, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if ((i == int64_t{0}) ||
      al_truthy(xa_acr_cfg_lbls_global_p(lbls, apfx, dpfx)) ||
      al_truthy(xa_acr_cfg_lbls_in_refs_p(lbls, refs))) {
      return xa_acr_cfg_collect_roots(
        raw_vec,
        al_fx_add(i, int64_t{1}),
        nb,
        refs,
        apfx,
        dpfx,
        al_cons(i, acc)
      );
    } else {
      return xa_acr_cfg_collect_roots(raw_vec, al_fx_add(i, int64_t{1}), nb, refs, apfx, dpfx, acc);
    }
  }
}

/// Fail closed if any <objpfx>xjta_/<objpfx>xjtd_ jump-table target block was not claimed by at least one jtbl edge.
// local
[[nodiscard]] AlVal xa_acr_cfg_check_jtbl_covered(auto raw_vec, auto i, auto nb, auto has_in, auto fn_name, auto apfx, auto dpfx) {
  if (i >= nb) {
    return true;
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if ((al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx)) ||
        al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))) &&
      (!(al_truthy(xa_sb_has_p(i, has_in))))) {
      throw std::runtime_error(al_str(xa_cat4("acr-cfg: unclaimed jump-table target in ", fn_name, " at block ", al_str(i))));
    } else {
      return xa_acr_cfg_check_jtbl_covered(
        raw_vec,
        al_fx_add(i, int64_t{1}),
        nb,
        has_in,
        fn_name,
        apfx,
        dpfx
      );
    }
  }
}

/// Iterative reachability from root blocks over the poll-free CFG; fail closed on any external tail-jump.
// local
[[nodiscard]] AlVal xa_acr_cfg_check_entry_tail(auto stk, auto seen, auto succs_v, auto ext_v, auto fn_name) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto u = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_truthy(xa_sb_has_p(u, seen))) {
      return xa_acr_cfg_check_entry_tail(rest, seen, succs_v, ext_v, fn_name);
    } else {
      const auto ext = al_at(ext_v, u);
      if (!al_is_null(ext)) {
        throw std::runtime_error(al_str(xa_cat4("acr-cfg: unpolled external tail-jump in ", fn_name, " -> ", ext)));
      } else {
        return xa_acr_cfg_check_entry_tail(
          xa_append_fast(al_at(succs_v, u), rest),
          xa_sb_put(u, true, seen),
          succs_v,
          ext_v,
          fn_name
        );
      }
    }
  }
}

/// Reject a poll-free cycle and compute longest paths in one DFS. A node absent from state is
/// unvisited, -1 is on the current DFS stack, and a nonnegative entry is its finished path length.
// local
[[nodiscard]] AlVal xa_acr_cfg_dfs_paths(auto stk, auto state, auto mx, auto icnt_v, auto succs_v, auto fn_name, auto prefix) {
  if (al_is_null(stk)) {
    return al_cons(state, mx);
  } else {
    const auto top = al_head(stk);
    const auto u = al_head(top);
    const auto best = al_nth(int64_t{1}, top);
    const auto rem = al_tail(al_tail(top));
    const auto rest = al_tail(stk);
    if (al_is_null(rem)) {
      const auto du = al_fx_add(al_at(icnt_v, u), best);
      const auto parent = al_if(al_is_null(rest), [&]() { return nullptr; }, [&]() { return al_head(rest); });
      const auto next = al_if(((!al_is_null(parent)) && (du > al_nth(int64_t{1}, parent))), [&]() { return al_cons(al_cons(al_head(parent), al_cons(du, al_tail(al_tail(parent)))), al_tail(rest)); }, [&]() { return rest; });
      return xa_acr_cfg_dfs_paths(
        next,
        xa_sb_put(u, du, state),
        al_if((du > mx), [&]() { return du; }, [&]() { return mx; }),
        icnt_v,
        succs_v,
        fn_name,
        prefix
      );
    } else {
      const auto v = al_head(rem);
      const auto dv = xa_sb_get_val(v, state);
      if (al_is_null(dv)) {
        return xa_acr_cfg_dfs_paths(
          al_cons(al_cons(v, al_cons(int64_t{0}, al_at(succs_v, v))), al_cons(al_cons(u, al_cons(best, al_tail(rem))), rest)),
          xa_sb_put(v, int64_t{-1}, state),
          mx,
          icnt_v,
          succs_v,
          fn_name,
          prefix
        );
      } else if (dv == int64_t{-1}) {
        throw std::runtime_error(al_str(xa_cat4(prefix, fn_name, " at block ", al_str(v))));
      } else {
        return xa_acr_cfg_dfs_paths(
          al_cons(al_cons(u, al_cons(al_if((dv > best), [&]() { return dv; }, [&]() { return best; }), al_tail(rem))), rest),
          state,
          mx,
          icnt_v,
          succs_v,
          fn_name,
          prefix
        );
      }
    }
  }
}

/// Verify every block, not just entry-reachable blocks, and return the longest poll-free path.
[[nodiscard]] AlVal xa_acr_cfg_all_paths(auto b, auto nb, auto state, auto mx, auto icnt_v, auto succs_v, auto fn_name, auto prefix) {
  if (b >= nb) {
    return mx;
  } else if (al_truthy(xa_sb_has_p(b, state))) {
    return xa_acr_cfg_all_paths(
      al_fx_add(b, int64_t{1}),
      nb,
      state,
      mx,
      icnt_v,
      succs_v,
      fn_name,
      prefix
    );
  } else {
    const auto r = xa_acr_cfg_dfs_paths(
      al_list(al_cons(b, al_cons(int64_t{0}, al_at(succs_v, b)))),
      xa_sb_put(b, int64_t{-1}, state),
      mx,
      icnt_v,
      succs_v,
      fn_name,
      prefix
    );
    return xa_acr_cfg_all_paths(
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(r),
      al_tail(r),
      icnt_v,
      succs_v,
      fn_name,
      prefix
    );
  }
}

/// Verify post-RA numeric IR from the peepholer with an explicit unit label prefix (`""` for whole-program builds,
/// `objid` for XAO units) so `<objpfx>xjtbl_*` / `<objpfx>xjta_*` / `<objpfx>xjtd_*` switch tables verify fail-closed.
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg_norm_pfx(auto fn_name, auto insts, auto jtbl_map, auto r15_p, auto pfx) {
  const auto insts_2 = insts;
  if (al_is_null(insts_2)) {
    throw std::runtime_error(al_str(al_cat("acr-cfg: empty IR for ", fn_name)));
  } else {
    const auto tpfx = al_cat(pfx, "xjtbl_");
    const auto apfx = al_cat(pfx, "xjta_");
    const auto dpfx = al_cat(pfx, "xjtd_");
    const auto addr_refs = xa_acr_cfg_addr_refs(insts_2, AlMap{});
    const auto cold_map = xa_acr_cfg_scan_cold_stubs(insts_2, addr_refs, AlMap{});
    const auto dec_b = al_if(al_truthy(r15_p), [&]() { return xa_acr_inline_dec_bytes_r15(); }, [&]() { return xa_acr_inline_dec_bytes_gs(); });
    const auto sr = xa_acr_cfg_split(
      insts_2,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      AlMap{},
      nullptr,
      cold_map,
      dec_b,
      tpfx
    );
    const auto raw_blks = al_head(sr);
    const auto lbl_map = al_tail(sr);
    const auto raw_vec = xa_air_list_to_vec(raw_blks);
    const auto nb = al_len(raw_vec);
    if (nb <= int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("acr-cfg: no machine blocks for ", fn_name)));
    } else {
      const auto rr = xa_acr_cfg_resolve(
        raw_vec,
        int64_t{0},
        nb,
        lbl_map,
        jtbl_map,
        fn_name,
        apfx,
        dpfx,
        nullptr,
        nullptr,
        nullptr
      );
      const auto icnt_v = al_nth(int64_t{0}, rr);
      const auto succs_v = al_nth(int64_t{1}, rr);
      const auto ext_v = al_nth(int64_t{2}, rr);
      const auto has_in = xa_acr_cfg_collect_indeg(raw_vec, succs_v, int64_t{0}, nb, AlMap{});
      [[maybe_unused]] const auto _jcov = xa_acr_cfg_check_jtbl_covered(raw_vec, int64_t{0}, nb, has_in, fn_name, apfx, dpfx);
      const auto roots = xa_acr_cfg_collect_roots(raw_vec, int64_t{0}, nb, addr_refs, apfx, dpfx, nullptr);
      [[maybe_unused]] const auto _e = xa_acr_cfg_check_entry_tail(roots, AlMap{}, succs_v, ext_v, fn_name);
      const auto mx = xa_acr_cfg_all_paths(
        int64_t{0},
        nb,
        nullptr,
        int64_t{0},
        icnt_v,
        succs_v,
        fn_name,
        "acr-cfg: poll-free cycle detected in "
      );
      if (mx > int64_t{100000}) {
        throw std::runtime_error(al_str(xa_cat4(
  "acr-cfg: straight-line non-poll bound exceeded in ",
  fn_name,
  " max=",
  al_str(mx)
)));
      } else {
        return al_cons(true, mx);
      }
    }
  }
}

/// Verify post-RA numeric IR from the peepholer, which has already normalized every opcode.
/// r15-p selects the sole accepted inline decrement encoding (nil = GS-mode ELF, truthy = tc-r15 Android obj).
/// An exact .data jump-table map, when supplied, still controls all indirect-switch edges.
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg_norm(auto fn_name, auto insts, auto jtbl_map, auto r15_p) {
  return xa_acr_verify_post_ra_cfg_norm_pfx(fn_name, insts, jtbl_map, r15_p, "");
}

/// Normalize symbolic and mixed-opcode fixtures before using the numeric verifier (defaults to GS mode).
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg_opts(auto fn_name, auto ir_list, auto jtbl_map) {
  return xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir_list), jtbl_map, nullptr);
}

/// Verify post-RA x86-64 machine CFG of one user function using fallback jump-table target discovery.
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg(auto fn_name, auto ir_list) {
  return xa_acr_verify_post_ra_cfg_opts(fn_name, ir_list, nullptr);
}

