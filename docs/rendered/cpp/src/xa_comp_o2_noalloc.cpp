// [Alien pure view (cpp) | 163 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_o2_noalloc_fixpt(auto candlist, auto funs, auto curset, auto hasraw);
[[nodiscard]] AlVal xa_o2_bce_ltbnd_bounded_p(auto bnds, auto benv);
[[nodiscard]] AlVal xa_o2_bce_wrap_any_vars(auto vs, auto acc);
[[nodiscard]] AlVal xa_o2_bce_add_lelen_list(auto vn, auto ps, auto lelen);
[[nodiscard]] AlVal xa_o2_bce_has_pj_in_pairs_p(auto pj, auto pnames, auto lepairs);
[[nodiscard]] AlVal xa_o2_bce_seed_lelen_k(auto j, auto pnj, auto klist, auto ktypes, auto k, auto mset, auto acc);
[[nodiscard]] AlVal xa_o2_bce_seed_eql_j(auto ps, auto pts, auto j, auto allnames, auto alltypes, auto mset, auto acc);
[[nodiscard]] AlVal xa_o2_bce_seed_eql_k(auto ps, auto pts, auto j, auto k, auto allnames, auto mset, auto acc);
[[nodiscard]] AlVal xa_o2_bce_rel_param_ok_p(auto pn, auto pt, auto allnames, auto mset);
[[nodiscard]] AlVal xa_o2_bce_name_count(auto nm, auto names, auto n);
[[nodiscard]] AlVal xa_o2_bce_ptype_of(auto nm, auto pnames, auto ptypes);
[[nodiscard]] AlVal xa_o2_bce_rel_merge(auto hn, auto args, auto curfn, auto ent, auto pshad, auto mset, auto funs, auto finfo, auto tstate);
[[nodiscard]] AlVal xa_ast_depth_loop(auto stk, auto lim);
[[nodiscard]] AlVal xa_o2_param_borrow_p(auto fname, auto pname, auto mod);
[[nodiscard]] AlVal xa_o2_borrow_mset(auto fname, auto params, auto mod, auto mset);
[[nodiscard]] AlVal xa_o2_pre_loop(auto stk, auto funs, auto globs, auto cspec, auto intop);

/// Scans all module functions to detect whether any raw unboxed struct is constructed.
[[nodiscard]] AlVal xa_o2_has_raw_struct_defuns(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto frec = al_tail(xa_sb_get(al_head(names), funs));
    if (al_truthy(xa_o2_has_raw_struct_loop(al_nth(int64_t{3}, frec)))) {
      return true;
    } else {
      return xa_o2_has_raw_struct_defuns(al_tail(names), funs);
    }
  }
}

/// Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
/// `vec-ref` assumptions.
[[nodiscard]] AlVal xa_o2_mod_has_raw_struct_p(auto mod) {
  return al_or(
    (al_len(xa_cmod_xcmobjpfx(mod)) > int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        xa_o2_has_raw_struct_defuns(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod)),
        [&]() -> AlVal {
          return xa_o2_has_raw_struct_loop(xa_cmod_xcmtops(mod));
        }
      );
    }
  );
}

/// Unary builtins guaranteed never to allocate heap memory or trigger GC.
[[nodiscard]] AlVal xa_o2_noalloc_builtin1_p(auto hn) {
  return xa_str_in(
    hn,
    "car",
    "cdr",
    "cadr",
    "cddr",
    "caar",
    "cdar",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "vecp",
    "__xa_plain_vec_p",
    "mapp",
    "slicep",
    "pidp",
    "f64p",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "functionp",
    "futurep",
    "fx-",
    "string-length",
    "vec-len",
    "map-len",
    "slice-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "u8-vec-sum",
    "len",
    "length",
    "char-code"
  );
}

/// Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
/// boxing cannot occur).
[[nodiscard]] AlVal xa_o2_noalloc_builtin2_p(auto hn, auto args, [[maybe_unused]] auto hasraw) {
  if (al_equal(hn, "vec-ref")) {
    return al_equal(al_nth(int64_t{1}, args), int64_t{0});
  } else {
    return al_or(
      xa_word_pure2_p(hn),
      [&]() -> AlVal {
        return xa_str_in(
          hn,
          "eq",
          "fx+",
          "fx-",
          "fx*",
          "fx/",
          "fxmod",
          "fx<",
          "fx>",
          "fx<=",
          "fx>=",
          "fx=",
          "fxand",
          "fxor",
          "fxxor",
          "fxshl",
          "fxshr",
          "char-code-at",
          "byte",
          "bytes-skip-ws",
          "bytes-scan-atom",
          "bytes-find-html-special",
          "i32-vec-ref",
          "u8-vec-ref"
        );
      }
    );
  }
}

/// Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find).
[[nodiscard]] AlVal xa_o2_noalloc_builtin_p(auto hn, auto args, auto hasraw) {
  const auto argc = xa_list_len(args);
  if (al_equal(argc, int64_t{1})) {
    return xa_o2_noalloc_builtin1_p(hn);
  } else if (al_equal(argc, int64_t{2})) {
    return xa_o2_noalloc_builtin2_p(hn, args, hasraw);
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "u8-vec-eq-range")) {
    return true;
  } else {
    return al_and(
      al_equal(argc, int64_t{3}),
      [&]() -> AlVal {
        return xa_str_in(
          hn,
          "bytes-find-byte",
          "u8-vec-find",
          "__xa_raw_f64_struct_p",
          "__xa_raw_i64_struct_p"
        );
      }
    );
  }
}

/// Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack.
[[nodiscard]] AlVal xa_o2_noalloc_push_cond(auto cls, auto shad, auto stk) {
  if (al_is_null(cls)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return nullptr;
    } else {
      return xa_o2_noalloc_push_cond(al_tail(cls), shad, xa_push_exprs_with(shad, stk, cl));
    }
  }
}

/// Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack.
[[nodiscard]] AlVal xa_o2_noalloc_push_case(auto cls, auto shad, auto stk) {
  if (al_is_null(cls)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return nullptr;
    } else {
      return xa_o2_noalloc_push_case(al_tail(cls), shad, xa_push_exprs_with(shad, stk, al_tail(cl)));
    }
  }
}

/// Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis.
[[nodiscard]] AlVal xa_o2_noalloc_letstar_step(auto bnds, auto lbody, auto shad, auto rem) {
  if (al_is_null(bnds)) {
    return al_cons(true, xa_push_exprs_with(shad, rem, lbody));
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) ||
      al_is_null(al_is_sym(al_head(b0))) ||
      al_is_null(al_is_pair(al_tail(b0)))) {
      return nullptr;
    } else {
      const auto nshad = xa_avl_put(al_str(al_head(b0)), true, shad);
      return xa_o2_noalloc_letstar_step(
        al_tail(bnds),
        lbody,
        nshad,
        al_cons(al_cons(al_nth(int64_t{1}, b0), shad), rem)
      );
    }
  }
}

/// Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`.
[[nodiscard]] AlVal xa_o2_noalloc_body_loop(auto stk, auto funs, auto curset, auto hasraw) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto shad = al_tail(top);
    if (al_is_null(al_is_pair(expr))) {
      return xa_o2_noalloc_body_loop(rem, funs, curset, hasraw);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return nullptr;
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_o2_noalloc_body_loop(rem, funs, curset, hasraw);
        } else if (al_equal(hn, "if") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "values") ||
          al_equal(hn, "__xa_while")) {
          return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw);
        } else if (al_equal(hn, "cond")) {
          const auto cr = xa_o2_noalloc_push_cond(args, shad, rem);
          if (al_is_null(cr)) {
            return nullptr;
          } else {
            return xa_o2_noalloc_body_loop(al_tail(cr), funs, curset, hasraw);
          }
        } else if (al_equal(hn, "case")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return nullptr;
          } else {
            const auto cr = xa_o2_noalloc_push_case(al_tail(args), shad, al_cons(al_cons(al_head(args), shad), rem));
            if (al_is_null(cr)) {
              return nullptr;
            } else {
              return xa_o2_noalloc_body_loop(al_tail(cr), funs, curset, hasraw);
            }
          }
        } else if (al_equal(hn, "let")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(xa_o2_vlin_let_bnds_ok_p(al_head(args)))) {
            return nullptr;
          } else {
            const auto bnds = al_head(args);
            const auto s1 = xa_push_let_rhss(bnds, shad, rem);
            const auto nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, nullptr), shad);
            return xa_o2_noalloc_body_loop(
              xa_push_exprs_with(nshad, s1, al_tail(args)),
              funs,
              curset,
              hasraw
            );
          }
        } else if (al_equal(hn, "let*")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return nullptr;
          } else {
            const auto lr = xa_o2_noalloc_letstar_step(al_head(args), al_tail(args), shad, rem);
            if (al_is_null(lr)) {
              return nullptr;
            } else {
              return xa_o2_noalloc_body_loop(al_tail(lr), funs, curset, hasraw);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args)))) ||
            al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
            return nullptr;
          } else {
            const auto nshad = xa_sym_set_add_list(al_head(args), shad);
            const auto s1 = xa_push_exprs_with(
              nshad,
              al_cons(al_cons(al_nth(int64_t{1}, args), shad), rem),
              al_tail(al_tail(args))
            );
            return xa_o2_noalloc_body_loop(s1, funs, curset, hasraw);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_sym(al_head(args))) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            (!al_is_null(al_tail(al_tail(args))))) {
            return nullptr;
          } else {
            return xa_o2_noalloc_body_loop(
              al_cons(al_cons(al_nth(int64_t{1}, args), shad), rem),
              funs,
              curset,
              hasraw
            );
          }
        } else if (al_equal(hn, "lambda") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "funcall") ||
          al_equal(hn, "apply")) {
          return nullptr;
        } else if (!(al_is_null(xa_sb_has_p(hn, shad)))) {
          return nullptr;
        } else {
          const auto frec = xa_sb_get_val(hn, funs);
          if (!al_is_null(frec)) {
            if (!(al_equal(xa_list_len(args), al_nth(int64_t{1}, frec)))) {
              return nullptr;
            } else if (al_is_null(curset)) {
              if ((!(al_equal(al_head(frec), int64_t{0}))) && (!(al_is_null(al_nth(int64_t{3}, frec))))) {
                return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw);
              } else {
                return nullptr;
              }
            } else if (al_truthy(xa_sb_has_p(hn, curset))) {
              return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw);
            } else {
              return nullptr;
            }
          } else if (al_truthy(xa_o2_noalloc_builtin_p(hn, args, hasraw))) {
            return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw);
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set.
[[nodiscard]] AlVal xa_o2_noalloc_body_ok_p(auto params, auto body, auto funs, auto curset, auto hasraw) {
  const auto shad0 = xa_sym_set_add_list(params, nullptr);
  return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad0, nullptr, body), funs, curset, hasraw);
}

/// Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module.
[[nodiscard]] AlVal xa_o2_mres_build(auto names, auto funs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto body = al_if(al_is_null(frec), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, frec); });
    if (al_is_null(body)) {
      return xa_o2_mres_build(al_tail(names), funs, acc);
    } else {
      return xa_o2_mres_build(
        al_tail(names),
        funs,
        xa_sb_put(fn, xa_analyze_fn_body_with(al_nth(int64_t{2}, frec), body), acc)
      );
    }
  }
}

/// Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
/// direct user calls, reusing precomputed `mres-tbl` entries when available.
[[nodiscard]] AlVal xa_o2_noalloc_seed_with(auto names, auto funs, auto hasraw, auto mres_tbl, auto cands, auto candlist) {
  if (al_is_null(names)) {
    return al_cons(cands, candlist);
  } else {
    const auto fn = al_head(names);
    if (al_equal(al_len(fn), int64_t{0})) {
      return xa_o2_noalloc_seed_with(al_tail(names), funs, hasraw, mres_tbl, cands, candlist);
    } else {
      const auto frec = xa_sb_get_val(fn, funs);
      if (al_equal(al_head(frec), int64_t{0}) || al_is_null(al_nth(int64_t{3}, frec))) {
        return xa_o2_noalloc_seed_with(al_tail(names), funs, hasraw, mres_tbl, cands, candlist);
      } else {
        const auto params = al_nth(int64_t{2}, frec);
        const auto body = al_nth(int64_t{3}, frec);
        const auto mhit = xa_sb_get_val(fn, mres_tbl);
        const auto mres = al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); });
        if (al_is_null(al_head(mres)) &&
          al_is_null(al_nth(int64_t{1}, mres)) &&
          al_truthy(xa_o2_noalloc_body_ok_p(params, body, funs, nullptr, hasraw))) {
          return xa_o2_noalloc_seed_with(
            al_tail(names),
            funs,
            hasraw,
            mres_tbl,
            xa_sb_put(fn, true, cands),
            al_cons(fn, candlist)
          );
        } else {
          return xa_o2_noalloc_seed_with(al_tail(names), funs, hasraw, mres_tbl, cands, candlist);
        }
      }
    }
  }
}

/// Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank.
[[nodiscard]] AlVal xa_o2_noalloc_fixpt_step(auto todo, auto funs, auto curset, auto hasraw, auto nextset, auto nextlist, auto changed) {
  if (al_is_null(todo)) {
    if (al_truthy(changed)) {
      return xa_o2_noalloc_fixpt(nextlist, funs, nextset, hasraw);
    } else {
      return curset;
    }
  } else {
    const auto fn = al_head(todo);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_truthy(xa_o2_noalloc_body_ok_p(
      al_nth(int64_t{2}, frec),
      al_nth(int64_t{3}, frec),
      funs,
      curset,
      hasraw
    ))) {
      return xa_o2_noalloc_fixpt_step(
        al_tail(todo),
        funs,
        curset,
        hasraw,
        xa_sb_put(fn, true, nextset),
        al_cons(fn, nextlist),
        changed
      );
    } else {
      return xa_o2_noalloc_fixpt_step(al_tail(todo), funs, curset, hasraw, nextset, nextlist, true);
    }
  }
}

/// Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions.
[[nodiscard]] AlVal xa_o2_noalloc_fixpt(auto candlist, auto funs, auto curset, auto hasraw) {
  if (al_is_null(candlist)) {
    return nullptr;
  } else {
    return xa_o2_noalloc_fixpt_step(candlist, funs, curset, hasraw, nullptr, nullptr, nullptr);
  }
}

/// Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries.
[[nodiscard]] AlVal xa_o2_compute_noalloc_with(auto mod, auto hasraw, auto mres_tbl) {
  const auto sr = xa_o2_noalloc_seed_with(
    xa_cmod_xcmfunord(mod),
    xa_cmod_xcmfuns(mod),
    hasraw,
    mres_tbl,
    nullptr,
    nullptr
  );
  return xa_o2_noalloc_fixpt(al_tail(sr), xa_cmod_xcmfuns(mod), al_head(sr), hasraw);
}

/// Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
/// reusing precomputed `mres-tbl` entries when available.
[[nodiscard]] AlVal xa_o2_total_seed_cands_with(auto names, auto funs, auto fncaps, auto globs, auto tfn, auto ftypes, auto stypes, auto mres_tbl, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    if (al_is_null(xa_o2_funs_pure_raw_p(fn, funs, fncaps, globs, tfn))) {
      return xa_o2_total_seed_cands_with(
        al_tail(names),
        funs,
        fncaps,
        globs,
        tfn,
        ftypes,
        stypes,
        mres_tbl,
        acc
      );
    } else {
      const auto frec = xa_sb_get_val(fn, funs);
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      if (al_is_null(xa_asm_proper_list_p(body))) {
        return xa_o2_total_seed_cands_with(
          al_tail(names),
          funs,
          fncaps,
          globs,
          tfn,
          ftypes,
          stypes,
          mres_tbl,
          acc
        );
      } else {
        const auto mhit = xa_sb_get_val(fn, mres_tbl);
        const auto mres = al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); });
        if ((!al_is_null(al_head(mres))) ||
          (!(al_is_null(al_nth(int64_t{1}, mres)))) ||
          (!(al_is_null(al_nth(int64_t{2}, mres))))) {
          return xa_o2_total_seed_cands_with(
            al_tail(names),
            funs,
            fncaps,
            globs,
            tfn,
            ftypes,
            stypes,
            mres_tbl,
            acc
          );
        } else {
          const auto fhit = xa_sb_get_val(fn, ftypes);
          const auto ptypes = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return al_head(fhit); });
          const auto rtype = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
          const auto tenv0 = xa_typ_env_bind_params(params, ptypes, nullptr);
          const auto retok = [&]() -> AlVal {
            if (al_is_null(rtype) || al_equal(rtype, int64_t{0}) || al_equal(rtype, "bool")) {
              return true;
            } else {
              return al_equal(xa_typ_infer_val(
                xa_typ_last_expr(body),
                tenv0,
                al_list(fn, ftypes, stypes, al_nth(int64_t{2}, mres), al_sym("sound"), funs)
              ), rtype);
            }
          }();
          if (al_is_null(retok)) {
            return xa_o2_total_seed_cands_with(
              al_tail(names),
              funs,
              fncaps,
              globs,
              tfn,
              ftypes,
              stypes,
              mres_tbl,
              acc
            );
          } else {
            const auto lex0 = xa_sym_set_add_list(params, nullptr);
            const auto allowbig = xa_o2_raw_i64_ctor_body_p(fn, body, al_list(ftypes, stypes));
            const auto sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, nullptr, nullptr);
            return xa_o2_total_seed_cands_with(
              al_tail(names),
              funs,
              fncaps,
              globs,
              tfn,
              ftypes,
              stypes,
              mres_tbl,
              al_cons(al_list(fn, body, lex0, tenv0, sfenv0, rtype), acc)
            );
          }
        }
      }
    }
  }
}

/// Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration.
[[nodiscard]] AlVal xa_o2_total_candset_loop(auto cands, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    return xa_o2_total_candset_loop(
      al_tail(cands),
      xa_sb_put(al_nth(int64_t{0}, al_head(cands)), true, acc)
    );
  }
}

/// Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`.
[[nodiscard]] AlVal xa_o2_total_cand_ok_p(auto it, auto tset, auto funs, auto ftypes, auto stypes, auto globs) {
  const auto fn = al_nth(int64_t{0}, it);
  const auto body = al_nth(int64_t{1}, it);
  const auto lex0 = al_nth(int64_t{2}, it);
  const auto tenv0 = al_nth(int64_t{3}, it);
  const auto sfenv0 = al_nth(int64_t{4}, it);
  const auto rtype = al_nth(int64_t{5}, it);
  const auto tstate = al_list(fn, ftypes, stypes, nullptr, al_sym("sound"), funs);
  return al_and(
    xa_o2_tf_loop(
      xa_o2_tf_push_xs(body, lex0, tenv0, sfenv0, nullptr),
      tset,
      tstate,
      funs,
      ftypes,
      stypes,
      globs,
      nullptr
    ),
    [&]() -> AlVal {
      return al_or(
        (!(al_equal(rtype, int64_t{1}))),
        [&]() -> AlVal {
          return xa_o2_strict_fixnum_p(xa_typ_last_expr(body), sfenv0, lex0, tenv0, tstate, tset, globs);
        }
      );
    }
  );
}

/// Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
/// permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
[[nodiscard]] AlVal xa_o2_total_prefilter(auto cands, auto candset, auto funs, auto ftypes, auto stypes, auto globs, auto acc) {
  if (al_is_null(cands)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(cands);
    if (al_truthy(xa_o2_total_cand_ok_p(it, candset, funs, ftypes, stypes, globs))) {
      return xa_o2_total_prefilter(
        al_tail(cands),
        candset,
        funs,
        ftypes,
        stypes,
        globs,
        al_cons(it, acc)
      );
    } else {
      return xa_o2_total_prefilter(al_tail(cands), candset, funs, ftypes, stypes, globs, acc);
    }
  }
}

/// Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
/// into `totaltbl`.
[[nodiscard]] AlVal xa_o2_total_round_step(auto todo, auto curset, auto funs, auto ftypes, auto stypes, auto globs, auto nextset, auto remcands, auto changed) {
  if (al_is_null(todo)) {
    return al_list(changed, nextset, al_reverse(remcands));
  } else {
    const auto it = al_head(todo);
    const auto fn = al_nth(int64_t{0}, it);
    if (al_truthy(xa_o2_total_cand_ok_p(it, curset, funs, ftypes, stypes, globs))) {
      return xa_o2_total_round_step(
        al_tail(todo),
        curset,
        funs,
        ftypes,
        stypes,
        globs,
        xa_sb_put(fn, true, nextset),
        remcands,
        true
      );
    } else {
      return xa_o2_total_round_step(
        al_tail(todo),
        curset,
        funs,
        ftypes,
        stypes,
        globs,
        nextset,
        al_cons(it, remcands),
        changed
      );
    }
  }
}

/// Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions.
[[nodiscard]] AlVal xa_o2_total_rounds(auto todo, auto curset, auto round, auto funs, auto ftypes, auto stypes, auto globs) {
  if (al_is_null(todo) || (round >= int64_t{8})) {
    return curset;
  } else {
    const auto sr = xa_o2_total_round_step(
      todo,
      curset,
      funs,
      ftypes,
      stypes,
      globs,
      curset,
      nullptr,
      nullptr
    );
    if (al_is_null(al_nth(int64_t{0}, sr))) {
      return al_nth(int64_t{1}, sr);
    } else {
      return xa_o2_total_rounds(
        al_nth(int64_t{2}, sr),
        al_nth(int64_t{1}, sr),
        (round + int64_t{1}),
        funs,
        ftypes,
        stypes,
        globs
      );
    }
  }
}

/// Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
/// before least-fixpoint rounds.
[[nodiscard]] AlVal xa_o2_compute_totaltbl_with(auto mod, auto mres_tbl) {
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto globs = xa_cmod_xcmglobs(mod);
  const auto tt = xa_cmod_typtbl(mod);
  const auto ftypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto cands = xa_o2_total_seed_cands_with(
    names,
    funs,
    xa_cmod_fncaps(mod),
    globs,
    xa_cmod_trace_fn(mod),
    ftypes,
    stypes,
    mres_tbl,
    nullptr
  );
  if (al_is_null(cands)) {
    return nullptr;
  } else {
    const auto candset = xa_o2_total_candset_loop(cands, nullptr);
    const auto viable1 = xa_o2_total_prefilter(cands, candset, funs, ftypes, stypes, globs, nullptr);
    if (al_is_null(viable1)) {
      return nullptr;
    } else {
      const auto candset2 = xa_o2_total_candset_loop(viable1, nullptr);
      const auto viable2 = xa_o2_total_prefilter(viable1, candset2, funs, ftypes, stypes, globs, nullptr);
      if (al_is_null(viable2)) {
        return nullptr;
      } else {
        return xa_o2_total_rounds(viable2, nullptr, int64_t{0}, funs, ftypes, stypes, globs);
      }
    }
  }
}

/// True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
/// accepts every value, so the compiled entry checks nothing.
[[nodiscard]] AlVal xa_o2_ptypes_guard_free_p(auto ptypes) {
  if (al_is_null(ptypes)) {
    return true;
  } else if (al_is_null(al_head(ptypes)) ||
    al_equal(al_head(ptypes), int64_t{0}) ||
    al_equal(al_head(ptypes), "bool")) {
    return xa_o2_ptypes_guard_free_p(al_tail(ptypes));
  } else {
    return nullptr;
  }
}

/// Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
/// runs without a type table, so it cannot match call arguments against parameter guards that every compiled
/// build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
[[nodiscard]] AlVal xa_o2_total_guard_free(auto names, auto totaltbl, auto ftypes, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto fhit = xa_sb_get_val(fn, ftypes);
    const auto keep = al_and(
      xa_sb_has_p(fn, totaltbl),
      [&]() -> AlVal {
        return xa_o2_ptypes_guard_free_p(al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return al_head(fhit); }));
      }
    );
    return xa_o2_total_guard_free(
      al_tail(names),
      totaltbl,
      ftypes,
      al_if(al_truthy(keep), [&]() { return xa_sb_put(fn, true, acc); }, [&]() { return acc; })
    );
  }
}

/// Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
/// bounds-check elimination.
[[nodiscard]] AlVal xa_o2_bce_ctr_typ_p(auto tp) {
  return (al_equal(tp, "str") ||
    al_equal(tp, "vec") ||
    al_equal(tp, "i64-vec") ||
    al_equal(tp, "f64-vec") ||
    al_equal(tp, "f32-vec") ||
    al_equal(tp, "i32-vec") ||
    al_equal(tp, "u8-vec") ||
    al_equal(tp, "slice"));
}

/// Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`).
[[nodiscard]] AlVal xa_o2_bce_len_op_typ(auto hn) {
  if (al_equal(hn, "len")) {
    return "any";
  } else if (al_equal(hn, "string-length")) {
    return "str";
  } else if (al_equal(hn, "vec-len")) {
    return "vec";
  } else if (al_equal(hn, "i64-vec-len")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64-vec-len")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vec-len")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-len")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vec-len")) {
    return "u8-vec";
  } else if (al_equal(hn, "slice-len")) {
    return "slice";
  } else {
    return nullptr;
  }
}

/// Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`.
[[nodiscard]] AlVal xa_o2_bce_ge0_len_op_p(auto hn) {
  return ((!al_is_null(xa_o2_bce_len_op_typ(hn))) || al_equal(hn, "map-len"));
}

/// Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE.
[[nodiscard]] AlVal xa_o2_bce_unshad_bi_p(auto hn, auto shad, auto funs) {
  return (al_is_null(xa_sb_has_p(hn, shad)) && al_is_null(xa_sb_has_p(hn, funs)));
}

/// Tests whether an AVL map entry exists and stores a non-nil boolean fact.
[[nodiscard]] AlVal xa_o2_bce_avl_true(auto nm, auto set) {
  return (!(al_is_null(xa_sb_get_val(nm, set))));
}

/// Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical.
[[nodiscard]] AlVal xa_o2_bce_del_key(auto m, auto nm) {
  if (al_is_null(m)) {
    return nullptr;
  } else if (al_has(m, nm)) {
    const auto m2 = al_del(m, nm);
    if (al_len(m2) == int64_t{0}) {
      return nullptr;
    } else {
      return m2;
    }
  } else {
    return m;
  }
}

/// Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_shad(auto benv) {
  return al_nth(int64_t{0}, benv);
}

/// Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_tenv(auto benv) {
  return al_nth(int64_t{1}, benv);
}

/// Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_ge0(auto benv) {
  return al_nth(int64_t{2}, benv);
}

/// Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_lelen(auto benv) {
  return al_nth(int64_t{3}, benv);
}

/// Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_ltbnd(auto benv) {
  return al_nth(int64_t{4}, benv);
}

/// Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`).
[[nodiscard]] AlVal xa_o2_bce_env_maxk(auto benv) {
  return al_nth(int64_t{5}, benv);
}

/// Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`.
[[nodiscard]] AlVal xa_o2_bce_env_mk(auto shad, auto tenv, auto ge0, auto lelen, auto ltbnd, auto maxk) {
  return al_list(shad, tenv, ge0, lelen, ltbnd, maxk);
}

/// Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
/// on true paths.
[[nodiscard]] AlVal xa_o2_bce_pred_typ(auto hn) {
  if (al_equal(hn, "stringp")) {
    return "str";
  } else if (al_equal(hn, "vecp")) {
    return "vec";
  } else if (al_equal(hn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64p")) {
    return "f64";
  } else if (al_equal(hn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(hn, "slicep")) {
    return "slice";
  } else {
    return nullptr;
  }
}

/// Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`.
[[nodiscard]] AlVal xa_o2_bce_add_ltbnd(auto nm, auto bnd, auto ltbnd) {
  const auto cur = xa_sb_get_val(nm, ltbnd);
  return xa_avl_put(nm, al_cons(bnd, cur), ltbnd);
}

/// Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names.
[[nodiscard]] AlVal xa_o2_bce_add_lelen(auto nm, auto vk, auto lelen) {
  const auto cur = xa_sb_get_val(nm, lelen);
  if (al_truthy(xa_str_in_list_p(vk, cur))) {
    return lelen;
  } else {
    return xa_avl_put(nm, al_cons(vk, cur), lelen);
  }
}

/// Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits.
[[nodiscard]] AlVal xa_o2_bce_add_maxk(auto nm, auto k, auto maxk) {
  if (al_is_null(al_is_int(k)) || (k < int64_t{-1048576}) || (k > int64_t{1000000000})) {
    return maxk;
  } else {
    const auto v = xa_sb_get_val(nm, maxk);
    if ((!al_is_null(v)) && al_is_int(v) && (v <= k)) {
      return maxk;
    } else {
      return xa_avl_put(nm, k, maxk);
    }
  }
}

/// Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`.
[[nodiscard]] AlVal xa_o2_bce_cmp_op(auto hn, auto wt) {
  if (al_equal(hn, "fx<") || al_equal(hn, "<")) {
    if (al_truthy(wt)) {
      return al_sym("lt");
    } else {
      return al_sym("ge");
    }
  } else if (al_equal(hn, "fx<=") || al_equal(hn, "<=")) {
    if (al_truthy(wt)) {
      return al_sym("le");
    } else {
      return al_sym("gt");
    }
  } else if (al_equal(hn, "fx>") || al_equal(hn, ">")) {
    if (al_truthy(wt)) {
      return al_sym("gt");
    } else {
      return al_sym("le");
    }
  } else if (al_equal(hn, "fx>=") || al_equal(hn, ">=")) {
    if (al_truthy(wt)) {
      return al_sym("ge");
    } else {
      return al_sym("lt");
    }
  } else if (al_truthy(wt) && (al_equal(hn, "fx=") || al_equal(hn, "="))) {
    return al_sym("eq");
  } else {
    return nullptr;
  }
}

/// Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`).
[[nodiscard]] AlVal xa_o2_bce_fx_cmp_op_p(auto hn) {
  return (al_equal(hn, "fx<") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx="));
}

/// Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`).
[[nodiscard]] AlVal xa_o2_bce_known_fix_p(auto nm, auto benv) {
  return al_or(
    al_equal(xa_typ_env_get(nm, xa_o2_bce_env_tenv(benv)), int64_t{1}),
    [&]() -> AlVal {
      return xa_o2_bce_avl_true(nm, xa_o2_bce_env_ge0(benv));
    }
  );
}

/// Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`.
[[nodiscard]] AlVal xa_o2_bce_len_call_var(auto expr, auto shad, auto funs, auto mset) {
  if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_is_pair(al_tail(expr)) &&
    al_is_null(al_tail(al_tail(expr)))) {
    const auto hn = al_str(al_head(expr));
    const auto a0 = al_nth(int64_t{1}, expr);
    const auto ltp = xa_o2_bce_len_op_typ(hn);
    if ((!al_is_null(ltp)) &&
      al_truthy(xa_o2_bce_unshad_bi_p(hn, shad, funs)) &&
      al_is_sym(a0) &&
      (!(al_equal(al_str(a0), "t"))) &&
      (!(al_equal(al_str(a0), "nil"))) &&
      al_is_null(xa_sb_has_p(al_str(a0), mset))) {
      return al_cons(ltp, al_str(a0));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
/// including `len - k`).
[[nodiscard]] AlVal xa_o2_bce_narrow_cmp_lt(auto cop, auto isfx, auto e1, auto e2, auto benv, auto funs, auto mset) {
  const auto shad = xa_o2_bce_env_shad(benv);
  const auto tenv = xa_o2_bce_env_tenv(benv);
  const auto ge0 = xa_o2_bce_env_ge0(benv);
  const auto lelen = xa_o2_bce_env_lelen(benv);
  const auto ltbnd = xa_o2_bce_env_ltbnd(benv);
  const auto maxk = xa_o2_bce_env_maxk(benv);
  if (al_is_int(e1) && al_truthy(xa_fixnum_fits(e1))) {
    if (al_is_sym(e2) && al_is_null(xa_sb_has_p(al_str(e2), mset))) {
      const auto nm2 = al_str(e2);
      const auto ntenv2 = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm2, int64_t{1}, tenv); }, [&]() { return tenv; });
      const auto nge2 = [&]() -> AlVal {
        if ((al_truthy(isfx) || al_truthy(xa_o2_bce_known_fix_p(nm2, benv))) &&
          ((al_eq(cop, al_sym("lt")) && (e1 >= int64_t{-1})) ||
            (al_eq(cop, al_sym("le")) && (e1 >= int64_t{0})))) {
          return xa_avl_put(nm2, true, ge0);
        } else {
          return ge0;
        }
      }();
      return xa_o2_bce_env_mk(shad, ntenv2, nge2, lelen, ltbnd, maxk);
    } else {
      return benv;
    }
  } else if (al_is_null(al_is_sym(e1)) || (!(al_is_null(xa_sb_has_p(al_str(e1), mset))))) {
    return benv;
  } else {
    const auto nm = al_str(e1);
    const auto ntenv = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm, int64_t{1}, tenv); }, [&]() { return tenv; });
    const auto isfix = al_or(isfx, [&]() -> AlVal { return xa_o2_bce_known_fix_p(nm, benv); });
    if (al_is_int(e2) && al_truthy(xa_fixnum_fits(e2))) {
      const auto ub = al_if(al_eq(cop, al_sym("lt")), [&]() { return (e2 - int64_t{1}); }, [&]() { return e2; });
      return xa_o2_bce_env_mk(
        shad,
        ntenv,
        ge0,
        lelen,
        ltbnd,
        al_if(al_truthy(isfix), [&]() { return xa_o2_bce_add_maxk(nm, ub, maxk); }, [&]() { return maxk; })
      );
    } else if (al_is_sym(e2)) {
      const auto nltb = al_if(al_is_null(xa_sb_has_p(al_str(e2), mset)), [&]() { return xa_o2_bce_add_ltbnd(nm, al_cons(al_sym("var"), al_str(e2)), ltbnd); }, [&]() { return ltbnd; });
      return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, nltb, maxk);
    } else {
      const auto lc = xa_o2_bce_len_call_var(e2, shad, funs, mset);
      if (!al_is_null(lc)) {
        const auto nlel = al_if(al_truthy(isfix), [&]() { return xa_o2_bce_add_lelen(nm, al_tail(lc), lelen); }, [&]() { return lelen; });
        return xa_o2_bce_env_mk(
          shad,
          ntenv,
          ge0,
          nlel,
          xa_o2_bce_add_ltbnd(nm, al_cons(al_sym("len"), al_tail(lc)), ltbnd),
          maxk
        );
      } else if (al_is_pair(e2) && al_is_sym(al_head(e2)) && al_equal(xa_list_len(al_tail(e2)), int64_t{2})) {
        const auto rhn = al_str(al_head(e2));
        if ((al_equal(rhn, "fx-") || al_equal(rhn, "-")) &&
          al_truthy(xa_o2_bce_unshad_bi_p(rhn, shad, funs))) {
          const auto ra0 = al_nth(int64_t{1}, e2);
          const auto rk = al_nth(int64_t{2}, e2);
          if (al_is_int(rk) && (rk >= int64_t{0}) && al_truthy(xa_fixnum_fits(rk))) {
            const auto rlc = xa_o2_bce_len_call_var(ra0, shad, funs, mset);
            if (!al_is_null(rlc)) {
              const auto nlel = al_if(al_truthy(isfix), [&]() { return xa_o2_bce_add_lelen(nm, al_tail(rlc), lelen); }, [&]() { return lelen; });
              return xa_o2_bce_env_mk(
                shad,
                ntenv,
                ge0,
                nlel,
                xa_o2_bce_add_ltbnd(nm, al_cons(al_sym("len"), al_tail(rlc)), ltbnd),
                maxk
              );
            } else if (al_is_sym(ra0) &&
              al_is_null(xa_sb_has_p(al_str(ra0), mset)) &&
              al_truthy(xa_o2_bce_avl_true(al_str(ra0), ge0))) {
              return xa_o2_bce_env_mk(
                shad,
                ntenv,
                ge0,
                lelen,
                xa_o2_bce_add_ltbnd(nm, al_cons(al_sym("var"), al_str(ra0)), ltbnd),
                maxk
              );
            } else {
              return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk);
            }
          } else {
            return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk);
          }
        } else {
          return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk);
        }
      } else {
        return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk);
      }
    }
  }
}

/// Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`.
[[nodiscard]] AlVal xa_o2_bce_narrow_cmp_eq(auto isfx, auto e1, auto e2, auto benv, auto funs, auto mset) {
  const auto shad = xa_o2_bce_env_shad(benv);
  const auto tenv = xa_o2_bce_env_tenv(benv);
  const auto ge0 = xa_o2_bce_env_ge0(benv);
  const auto lelen = xa_o2_bce_env_lelen(benv);
  const auto maxk = xa_o2_bce_env_maxk(benv);
  if (al_is_sym(e1) &&
    al_is_null(xa_sb_has_p(al_str(e1), mset)) &&
    al_is_int(e2) &&
    (e2 >= int64_t{0}) &&
    al_truthy(xa_fixnum_fits(e2))) {
    const auto nm = al_str(e1);
    const auto ntenv = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm, int64_t{1}, tenv); }, [&]() { return tenv; });
    if (al_truthy(isfx) || al_truthy(xa_o2_bce_known_fix_p(nm, benv))) {
      return xa_o2_bce_env_mk(
        shad,
        ntenv,
        xa_avl_put(nm, true, ge0),
        lelen,
        xa_o2_bce_env_ltbnd(benv),
        xa_o2_bce_add_maxk(nm, e2, maxk)
      );
    } else {
      return benv;
    }
  } else if (al_is_sym(e2) &&
    al_is_null(xa_sb_has_p(al_str(e2), mset)) &&
    al_is_int(e1) &&
    (e1 >= int64_t{0}) &&
    al_truthy(xa_fixnum_fits(e1))) {
    const auto nm = al_str(e2);
    const auto ntenv = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm, int64_t{1}, tenv); }, [&]() { return tenv; });
    if (al_truthy(isfx) || al_truthy(xa_o2_bce_known_fix_p(nm, benv))) {
      return xa_o2_bce_env_mk(
        shad,
        ntenv,
        xa_avl_put(nm, true, ge0),
        lelen,
        xa_o2_bce_env_ltbnd(benv),
        xa_o2_bce_add_maxk(nm, e1, maxk)
      );
    } else {
      return benv;
    }
  } else {
    const auto lc2 = al_if((al_is_sym(e1) && al_is_null(xa_sb_has_p(al_str(e1), mset))), [&]() { return xa_o2_bce_len_call_var(e2, shad, funs, mset); }, [&]() { return nullptr; });
    if (!al_is_null(lc2)) {
      const auto nm = al_str(e1);
      const auto ntenv = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm, int64_t{1}, tenv); }, [&]() { return tenv; });
      if (al_truthy(isfx) || al_truthy(xa_o2_bce_known_fix_p(nm, benv))) {
        return xa_o2_bce_env_mk(
          shad,
          ntenv,
          xa_avl_put(nm, true, ge0),
          xa_o2_bce_add_lelen(nm, al_tail(lc2), lelen),
          xa_o2_bce_env_ltbnd(benv),
          maxk
        );
      } else {
        return benv;
      }
    } else {
      const auto lc1 = al_if((al_is_sym(e2) && al_is_null(xa_sb_has_p(al_str(e2), mset))), [&]() { return xa_o2_bce_len_call_var(e1, shad, funs, mset); }, [&]() { return nullptr; });
      if (!al_is_null(lc1)) {
        const auto nm = al_str(e2);
        const auto ntenv = al_if(al_truthy(isfx), [&]() { return xa_avl_put(nm, int64_t{1}, tenv); }, [&]() { return tenv; });
        if (al_truthy(isfx) || al_truthy(xa_o2_bce_known_fix_p(nm, benv))) {
          return xa_o2_bce_env_mk(
            shad,
            ntenv,
            xa_avl_put(nm, true, ge0),
            xa_o2_bce_add_lelen(nm, al_tail(lc1), lelen),
            xa_o2_bce_env_ltbnd(benv),
            maxk
          );
        } else {
          return benv;
        }
      } else {
        return benv;
      }
    }
  }
}

/// Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`.
[[nodiscard]] AlVal xa_o2_bce_narrow_loop(auto wl, auto benv, auto funs, auto mset) {
  if (al_is_null(wl)) {
    return benv;
  } else {
    const auto it = al_head(wl);
    const auto rem = al_tail(wl);
    const auto e = al_head(it);
    const auto wt = al_tail(it);
    if (al_is_null(al_is_pair(e)) || al_is_null(al_is_sym(al_head(e)))) {
      return xa_o2_bce_narrow_loop(rem, benv, funs, mset);
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      const auto shad = xa_o2_bce_env_shad(benv);
      if (al_truthy(wt) && al_equal(hn, "and")) {
        return xa_o2_bce_narrow_loop(
          xa_air_opt_kd_add_ref_aliases(al_reverse(args), true, rem),
          benv,
          funs,
          mset
        );
      } else if (al_is_null(wt) && al_equal(hn, "or")) {
        return xa_o2_bce_narrow_loop(
          xa_air_opt_kd_add_ref_aliases(al_reverse(args), nullptr, rem),
          benv,
          funs,
          mset
        );
      } else if ((al_equal(hn, "not") || al_equal(hn, "null")) &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_truthy(xa_o2_bce_unshad_bi_p(hn, shad, funs))) {
        return xa_o2_bce_narrow_loop(
          al_cons(al_cons(al_head(args), al_is_null(wt)), rem),
          benv,
          funs,
          mset
        );
      } else if (al_is_null(xa_o2_bce_unshad_bi_p(hn, shad, funs))) {
        return xa_o2_bce_narrow_loop(rem, benv, funs, mset);
      } else {
        const auto pt = al_if((al_truthy(wt) && al_is_pair(args) && al_is_null(al_tail(args))), [&]() { return xa_o2_bce_pred_typ(hn); }, [&]() { return nullptr; });
        if ((!al_is_null(pt)) &&
          al_is_sym(al_head(args)) &&
          al_is_null(xa_sb_has_p(al_str(al_head(args)), mset))) {
          const auto nbenv = xa_o2_bce_env_mk(
            shad,
            xa_avl_put(al_str(al_head(args)), pt, xa_o2_bce_env_tenv(benv)),
            xa_o2_bce_env_ge0(benv),
            xa_o2_bce_env_lelen(benv),
            xa_o2_bce_env_ltbnd(benv),
            xa_o2_bce_env_maxk(benv)
          );
          return xa_o2_bce_narrow_loop(rem, nbenv, funs, mset);
        } else if (al_equal(xa_list_len(args), int64_t{2})) {
          const auto cop = xa_o2_bce_cmp_op(hn, wt);
          if (al_is_null(cop)) {
            return xa_o2_bce_narrow_loop(rem, benv, funs, mset);
          } else {
            const auto isfx = xa_o2_bce_fx_cmp_op_p(hn);
            const auto nbenv = [&]() -> AlVal {
              if (al_eq(cop, al_sym("lt")) || al_eq(cop, al_sym("le"))) {
                return xa_o2_bce_narrow_cmp_lt(
                  cop,
                  isfx,
                  al_head(args),
                  al_nth(int64_t{1}, args),
                  benv,
                  funs,
                  mset
                );
              } else if (al_eq(cop, al_sym("gt"))) {
                return xa_o2_bce_narrow_cmp_lt(
                  al_sym("lt"),
                  isfx,
                  al_nth(int64_t{1}, args),
                  al_head(args),
                  benv,
                  funs,
                  mset
                );
              } else if (al_eq(cop, al_sym("ge"))) {
                return xa_o2_bce_narrow_cmp_lt(
                  al_sym("le"),
                  isfx,
                  al_nth(int64_t{1}, args),
                  al_head(args),
                  benv,
                  funs,
                  mset
                );
              } else {
                return xa_o2_bce_narrow_cmp_eq(isfx, al_head(args), al_nth(int64_t{1}, args), benv, funs, mset);
              }
            }();
            return xa_o2_bce_narrow_loop(rem, nbenv, funs, mset);
          }
        } else {
          return xa_o2_bce_narrow_loop(rem, benv, funs, mset);
        }
      }
    }
  }
}

/// Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`.
[[nodiscard]] AlVal xa_o2_bce_narrow(auto tst, auto wt, auto benv, auto funs, auto mset) {
  return xa_o2_bce_narrow_loop(al_list(al_cons(tst, wt)), benv, funs, mset);
}

/// Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow.
[[nodiscard]] AlVal xa_o2_bce_var_bounded_p(auto nm, auto benv) {
  if (al_truthy(xa_o2_bce_avl_true(nm, xa_o2_bce_env_lelen(benv))) ||
    al_truthy(xa_o2_bce_avl_true(nm, xa_o2_bce_env_maxk(benv)))) {
    return true;
  } else {
    const auto hit = xa_avl_get(nm, xa_o2_bce_env_ltbnd(benv));
    if (al_is_null(hit) || al_is_null(al_tail(hit))) {
      return nullptr;
    } else {
      return xa_o2_bce_ltbnd_bounded_p(al_tail(hit), benv);
    }
  }
}

/// Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`.
[[nodiscard]] AlVal xa_o2_bce_ltbnd_bounded_p(auto bnds, auto benv) {
  if (al_is_null(bnds)) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if (al_eq(al_head(b), al_sym("len"))) {
      return true;
    } else {
      const auto bnm = al_tail(b);
      if (al_truthy(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_lelen(benv))) ||
        al_truthy(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_maxk(benv)))) {
        return true;
      } else {
        return xa_o2_bce_ltbnd_bounded_p(al_tail(bnds), benv);
      }
    }
  }
}

/// Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
/// k` cannot overflow.
[[nodiscard]] AlVal xa_o2_bce_expr_bounded_p(auto expr, auto benv, auto funs, [[maybe_unused]] auto mset) {
  if (al_is_int(expr)) {
    return al_and(xa_fixnum_fits(expr), [&]() -> AlVal { return (expr <= int64_t{1000000000000LL}); });
  } else if (al_is_sym(expr)) {
    return xa_o2_bce_var_bounded_p(al_str(expr), benv);
  } else if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_is_pair(al_tail(expr)) &&
    al_is_null(al_tail(al_tail(expr)))) {
    const auto hn = al_str(al_head(expr));
    return al_and(
      xa_o2_bce_ge0_len_op_p(hn),
      [&]() -> AlVal {
        return xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs);
      }
    );
  } else {
    return nullptr;
  }
}

/// Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`.
[[nodiscard]] AlVal xa_o2_bce_add_ge0_pair_p(auto a, auto k, auto benv, auto funs, auto mset) {
  if (al_is_null(al_is_int(k)) || (k < int64_t{0}) || al_is_null(xa_fixnum_fits(k))) {
    return nullptr;
  } else if (al_is_int(a)) {
    return al_and(
      (a >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          xa_fixnum_fits(a),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto s = (a + k);
              return al_and((s >= int64_t{0}), [&]() -> AlVal { return xa_fixnum_fits(s); });
            }();
          }
        );
      }
    );
  } else {
    return al_and(
      (k <= int64_t{1024}),
      [&]() -> AlVal {
        return al_and(
          xa_o2_bce_expr_bounded_p(a, benv, funs, mset),
          [&]() -> AlVal {
            return al_if(al_is_sym(a), [&]() { return xa_o2_bce_avl_true(al_str(a), xa_o2_bce_env_ge0(benv)); }, [&]() { return al_is_pair(a); });
          }
        );
      }
    );
  }
}

/// Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
/// bounded `a + k`).
[[nodiscard]] AlVal xa_o2_bce_arg_ge0_p(auto expr, auto benv, auto funs, auto mset) {
  if (al_is_int(expr)) {
    return al_and((expr >= int64_t{0}), [&]() -> AlVal { return xa_fixnum_fits(expr); });
  } else if (al_is_sym(expr)) {
    return xa_o2_bce_avl_true(al_str(expr), xa_o2_bce_env_ge0(benv));
  } else if (al_is_null(al_is_pair(expr)) || al_is_null(al_is_sym(al_head(expr)))) {
    return nullptr;
  } else {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    const auto argc = xa_list_len(args);
    if (al_is_null(xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs))) {
      return nullptr;
    } else if (al_equal(argc, int64_t{1})) {
      return xa_o2_bce_ge0_len_op_p(hn);
    } else if (al_equal(argc, int64_t{2}) && (al_equal(hn, "fx+") || al_equal(hn, "+"))) {
      return al_or(
        xa_o2_bce_add_ge0_pair_p(al_head(args), al_nth(int64_t{1}, args), benv, funs, mset),
        [&]() -> AlVal {
          return xa_o2_bce_add_ge0_pair_p(al_nth(int64_t{1}, args), al_head(args), benv, funs, mset);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`).
[[nodiscard]] AlVal xa_o2_bce_expr_lelen_pairs(auto expr, auto benv, auto funs, auto mset) {
  const auto lc = xa_o2_bce_len_call_var(expr, xa_o2_bce_env_shad(benv), funs, mset);
  if (!al_is_null(lc)) {
    return al_list(lc);
  } else if (al_is_sym(expr)) {
    const auto hit = xa_avl_get(al_str(expr), xa_o2_bce_env_lelen(benv));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return xa_o2_bce_wrap_any_vars(al_tail(hit), nullptr);
    }
  } else if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(xa_list_len(al_tail(expr)), int64_t{2})) {
    const auto hn = al_str(al_head(expr));
    if ((al_equal(hn, "fx-") || al_equal(hn, "-")) &&
      al_truthy(xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs))) {
      const auto c = al_nth(int64_t{2}, expr);
      if (al_is_int(c) && (c >= int64_t{0}) && (c <= int64_t{1024})) {
        const auto a0 = al_nth(int64_t{1}, expr);
        const auto lc0 = xa_o2_bce_len_call_var(a0, xa_o2_bce_env_shad(benv), funs, mset);
        if (!al_is_null(lc0)) {
          return al_list(lc0);
        } else if (al_is_sym(a0)) {
          const auto hit = xa_avl_get(al_str(a0), xa_o2_bce_env_lelen(benv));
          if ((!al_is_null(hit)) && al_truthy(xa_o2_bce_avl_true(al_str(a0), xa_o2_bce_env_ge0(benv)))) {
            return xa_o2_bce_wrap_any_vars(al_tail(hit), nullptr);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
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

/// Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching.
[[nodiscard]] AlVal xa_o2_bce_wrap_any_vars(auto vs, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xa_o2_bce_wrap_any_vars(al_tail(vs), al_cons(al_cons("any", al_head(vs)), acc));
  }
}

/// Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
/// indexed container type.
[[nodiscard]] AlVal xa_o2_bce_lelen_match_vk_p(auto pairs, auto vnm, auto pt_k, auto tenv) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else {
    const auto p = al_head(pairs);
    const auto ltp = al_head(p);
    const auto lvn = al_tail(p);
    if (al_equal(lvn, vnm)) {
      if (al_truthy(xa_o2_bce_ctr_typ_p(pt_k))) {
        return true;
      } else if ((!(al_equal(ltp, "any"))) && al_truthy(xa_o2_bce_ctr_typ_p(ltp))) {
        return true;
      } else {
        const auto thit = xa_avl_get(vnm, tenv);
        return al_and((!al_is_null(thit)), [&]() -> AlVal { return xa_o2_bce_ctr_typ_p(al_tail(thit)); });
      }
    } else {
      return xa_o2_bce_lelen_match_vk_p(al_tail(pairs), vnm, pt_k, tenv);
    }
  }
}

/// Builds an AVL set of shadowed variable names to purge stale relational BCE facts.
[[nodiscard]] AlVal xa_o2_bce_names_to_set(auto names, auto acc) {
  if (al_is_null(names) || al_is_null(al_is_pair(names))) {
    return acc;
  } else {
    const auto x = al_head(names);
    const auto nacc = [&]() -> AlVal {
      if (al_is_sym(x)) {
        return xa_avl_put(al_str(x), true, acc);
      } else if (al_is_str(x)) {
        return xa_avl_put(x, true, acc);
      } else {
        return acc;
      }
    }();
    return xa_o2_bce_names_to_set(al_tail(names), nacc);
  }
}

/// Removes shadowed container variable names from one variable's `lelen` target list.
[[nodiscard]] AlVal xa_o2_bce_filter_lelen_vals(auto vs, auto badset, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    return xa_o2_bce_filter_lelen_vals(
      al_tail(vs),
      badset,
      al_if(al_is_null(xa_sb_has_p(v, badset)), [&]() { return al_cons(v, acc); }, [&]() { return acc; })
    );
  }
}

/// Removes bounds referencing shadowed variables from one variable's `ltbnd` target list.
[[nodiscard]] AlVal xa_o2_bce_filter_ltbnd_vals(auto bs, auto badset, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    return xa_o2_bce_filter_ltbnd_vals(
      al_tail(bs),
      badset,
      al_if(al_is_null(xa_sb_has_p(al_tail(b), badset)), [&]() { return al_cons(b, acc); }, [&]() { return acc; })
    );
  }
}

/// Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out.
[[nodiscard]] AlVal xa_o2_bce_purge_keys(auto ks, auto tr, auto islt, auto badset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto val = al_get(tr, k);
    if (al_is_null(val)) {
      return xa_o2_bce_purge_keys(al_tail(ks), tr, islt, badset, acc);
    } else {
      const auto fval = al_if(al_truthy(islt), [&]() { return xa_o2_bce_filter_ltbnd_vals(val, badset, nullptr); }, [&]() { return xa_o2_bce_filter_lelen_vals(val, badset, nullptr); });
      const auto nacc = [&]() -> AlVal {
        if (al_equal(fval, val)) {
          return acc;
        } else if (al_is_null(fval)) {
          return xa_o2_bce_del_key(acc, k);
        } else {
          return xa_avl_put(k, fval, acc);
        }
      }();
      return xa_o2_bce_purge_keys(al_tail(ks), tr, islt, badset, nacc);
    }
  }
}

/// Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound.
[[nodiscard]] AlVal xa_o2_bce_purge_targets_benv(auto names, auto benv) {
  const auto olel = xa_o2_bce_env_lelen(benv);
  const auto oltb = xa_o2_bce_env_ltbnd(benv);
  if (al_is_null(olel) && al_is_null(oltb)) {
    return benv;
  } else {
    const auto badset = xa_o2_bce_names_to_set(names, nullptr);
    if (al_is_null(badset)) {
      return benv;
    } else {
      const auto nlel = al_if(al_is_null(olel), [&]() { return nullptr; }, [&]() { return xa_o2_bce_purge_keys(al_map_keys(olel), olel, nullptr, badset, olel); });
      const auto nltb = al_if(al_is_null(oltb), [&]() { return nullptr; }, [&]() { return xa_o2_bce_purge_keys(al_map_keys(oltb), oltb, true, badset, oltb); });
      if (al_eq(nlel, olel) && al_eq(nltb, oltb)) {
        return benv;
      } else {
        return xa_o2_bce_env_mk(
          xa_o2_bce_env_shad(benv),
          xa_o2_bce_env_tenv(benv),
          xa_o2_bce_env_ge0(benv),
          nlel,
          nltb,
          xa_o2_bce_env_maxk(benv)
        );
      }
    }
  }
}

/// Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`.
[[nodiscard]] AlVal xa_o2_bce_clear_names_benv(auto names, auto benv) {
  if (al_is_null(names) || al_is_null(al_is_pair(names))) {
    return benv;
  } else {
    const auto x = al_head(names);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(x)) {
        return al_str(x);
      } else if (al_is_str(x)) {
        return x;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(nm)) {
      return xa_o2_bce_clear_names_benv(al_tail(names), benv);
    } else {
      const auto nshad = xa_avl_put(nm, true, xa_o2_bce_env_shad(benv));
      const auto ntenv = xa_avl_put(nm, int64_t{0}, xa_o2_bce_env_tenv(benv));
      const auto nge0 = xa_o2_bce_del_key(xa_o2_bce_env_ge0(benv), nm);
      const auto nlel = xa_o2_bce_del_key(xa_o2_bce_env_lelen(benv), nm);
      const auto nltb = xa_o2_bce_del_key(xa_o2_bce_env_ltbnd(benv), nm);
      const auto nmx = xa_o2_bce_del_key(xa_o2_bce_env_maxk(benv), nm);
      return xa_o2_bce_clear_names_benv(
        al_tail(names),
        xa_o2_bce_env_mk(nshad, ntenv, nge0, nlel, nltb, nmx)
      );
    }
  }
}

/// Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names.
[[nodiscard]] AlVal xa_o2_bce_shadow_names_benv(auto names, [[maybe_unused]] auto mset, auto benv) {
  return xa_o2_bce_purge_targets_benv(names, xa_o2_bce_clear_names_benv(names, benv));
}

/// Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
/// into `cur-benv`.
[[nodiscard]] AlVal xa_o2_bce_bind_one_fact(auto vn, auto rhs, auto outer_benv, auto cur_benv, auto tstate, auto funs, auto mset) {
  if (!(al_is_null(xa_sb_has_p(vn, mset)))) {
    return cur_benv;
  } else {
    const auto rt = xa_typ_infer_val(rhs, xa_o2_bce_env_tenv(outer_benv), tstate);
    const auto ntenv = xa_avl_put(vn, rt, xa_o2_bce_env_tenv(cur_benv));
    const auto nge0 = al_if(al_truthy(xa_o2_bce_arg_ge0_p(rhs, outer_benv, funs, mset)), [&]() { return xa_avl_put(vn, true, xa_o2_bce_env_ge0(cur_benv)); }, [&]() { return xa_o2_bce_env_ge0(cur_benv); });
    const auto ps = xa_o2_bce_expr_lelen_pairs(rhs, outer_benv, funs, mset);
    const auto nlel = xa_o2_bce_add_lelen_list(vn, ps, xa_o2_bce_env_lelen(cur_benv));
    const auto nltb = [&]() -> AlVal {
      if (al_is_sym(rhs) && al_is_null(xa_sb_has_p(al_str(rhs), mset))) {
        const auto rhit = xa_avl_get(al_str(rhs), xa_o2_bce_env_ltbnd(outer_benv));
        if (al_is_null(rhit) || al_is_null(al_tail(rhit))) {
          return xa_o2_bce_env_ltbnd(cur_benv);
        } else {
          return xa_avl_put(vn, al_tail(rhit), xa_o2_bce_env_ltbnd(cur_benv));
        }
      } else {
        return xa_o2_bce_env_ltbnd(cur_benv);
      }
    }();
    const auto nmx = [&]() -> AlVal {
      if (al_is_int(rhs) && al_truthy(xa_fixnum_fits(rhs))) {
        return xa_o2_bce_add_maxk(vn, rhs, xa_o2_bce_env_maxk(cur_benv));
      } else if (al_is_sym(rhs) && al_is_null(xa_sb_has_p(al_str(rhs), mset))) {
        const auto mhit = xa_avl_get(al_str(rhs), xa_o2_bce_env_maxk(outer_benv));
        if ((!al_is_null(mhit)) && al_is_int(al_tail(mhit))) {
          return xa_o2_bce_add_maxk(vn, al_tail(mhit), xa_o2_bce_env_maxk(cur_benv));
        } else {
          return xa_o2_bce_env_maxk(cur_benv);
        }
      } else {
        return xa_o2_bce_env_maxk(cur_benv);
      }
    }();
    return xa_o2_bce_env_mk(xa_o2_bce_env_shad(cur_benv), ntenv, nge0, nlel, nltb, nmx);
  }
}

/// Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry.
[[nodiscard]] AlVal xa_o2_bce_add_lelen_list(auto vn, auto ps, auto lelen) {
  if (al_is_null(ps)) {
    return lelen;
  } else {
    return xa_o2_bce_add_lelen_list(
      vn,
      al_tail(ps),
      xa_o2_bce_add_lelen(vn, al_tail(al_head(ps)), lelen)
    );
  }
}

/// Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness.
[[nodiscard]] AlVal xa_o2_bce_count_bnd(auto bnds, auto nm, auto cnt) {
  if (al_is_null(bnds)) {
    return cnt;
  } else if (al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), nm)) {
    return xa_o2_bce_count_bnd(al_tail(bnds), nm, (cnt + int64_t{1}));
  } else {
    return xa_o2_bce_count_bnd(al_tail(bnds), nm, cnt);
  }
}

/// Propagates BCE facts across all non-duplicate parallel `let` bindings.
[[nodiscard]] AlVal xa_o2_bce_bind_let_facts(auto bnds, auto allb, auto outer_benv, auto cur_benv, auto tstate, auto funs, auto mset) {
  if (al_is_null(bnds)) {
    return cur_benv;
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_pair(al_tail(b0)))) {
      return xa_o2_bce_bind_let_facts(al_tail(bnds), allb, outer_benv, cur_benv, tstate, funs, mset);
    } else {
      const auto vn = al_str(xa_mac_bnd_var(b0));
      const auto nb = [&]() -> AlVal {
        if (xa_o2_bce_count_bnd(allb, vn, int64_t{0}) > int64_t{1}) {
          return cur_benv;
        } else {
          return xa_o2_bce_bind_one_fact(
            vn,
            al_nth(int64_t{1}, b0),
            outer_benv,
            cur_benv,
            tstate,
            funs,
            mset
          );
        }
      }();
      return xa_o2_bce_bind_let_facts(al_tail(bnds), allb, outer_benv, nb, tstate, funs, mset);
    }
  }
}

/// Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
/// and unshadowed.
[[nodiscard]] AlVal xa_o2_bce_self_pair_ok_p(auto args, auto pnames, auto j, auto k, auto pshad) {
  const auto pnj = al_nth(j, pnames);
  const auto pnk = al_nth(k, pnames);
  const auto aj = al_nth(j, args);
  const auto ak = al_nth(k, args);
  return (al_is_sym(aj) &&
    al_equal(al_str(aj), pnj) &&
    al_is_null(xa_sb_has_p(pnj, pshad)) &&
    al_is_sym(ak) &&
    al_equal(al_str(ak), pnk) &&
    al_is_null(xa_sb_has_p(pnk, pshad)));
}

/// Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged.
[[nodiscard]] AlVal xa_o2_bce_self_filter_lelen(auto pairs, auto args, auto pnames, auto pshad, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto pr = al_head(pairs);
    if (al_truthy(xa_o2_bce_self_pair_ok_p(args, pnames, al_head(pr), al_tail(pr), pshad))) {
      return xa_o2_bce_self_filter_lelen(al_tail(pairs), args, pnames, pshad, al_cons(pr, acc));
    } else {
      return xa_o2_bce_self_filter_lelen(al_tail(pairs), args, pnames, pshad, acc);
    }
  }
}

/// Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts.
[[nodiscard]] AlVal xa_o2_bce_filter_ext_lelen(auto pairs, auto args, auto ptypes, auto benv, auto funs, auto mset, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto pr = al_head(pairs);
    const auto j = al_head(pr);
    const auto k = al_tail(pr);
    const auto ak = al_nth(k, args);
    const auto ok = al_and(
      al_is_sym(ak),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto vnm = al_str(ak);
          return al_and(
            (!(al_equal(vnm, "t"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_equal(vnm, "nil"))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_sb_has_p(vnm, mset)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto ps = xa_o2_bce_expr_lelen_pairs(al_nth(j, args), benv, funs, mset);
                        const auto pt_k = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_nth(k, ptypes); });
                        return xa_o2_bce_lelen_match_vk_p(ps, vnm, pt_k, xa_o2_bce_env_tenv(benv));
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
    if (al_truthy(ok)) {
      return xa_o2_bce_filter_ext_lelen(
        al_tail(pairs),
        args,
        ptypes,
        benv,
        funs,
        mset,
        al_cons(pr, acc)
      );
    } else {
      return xa_o2_bce_filter_ext_lelen(al_tail(pairs), args, ptypes, benv, funs, mset, acc);
    }
  }
}

/// Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair.
[[nodiscard]] AlVal xa_o2_bce_self_lelen_ub_p(auto ltb, auto pshad, auto ge0, auto lepairs, auto pnames) {
  if (al_is_null(ltb)) {
    return nullptr;
  } else {
    const auto b = al_head(ltb);
    if (al_eq(al_head(b), al_sym("len"))) {
      if (al_truthy(xa_str_in_list_p(al_tail(b), pnames)) &&
        al_is_null(xa_sb_has_p(al_tail(b), pshad))) {
        return true;
      } else {
        return xa_o2_bce_self_lelen_ub_p(al_tail(ltb), pshad, ge0, lepairs, pnames);
      }
    } else {
      const auto bj = al_tail(b);
      if (al_is_null(xa_sb_has_p(bj, pshad)) &&
        al_truthy(xa_o2_bce_avl_true(bj, ge0)) &&
        al_truthy(xa_o2_bce_has_pj_in_pairs_p(bj, pnames, lepairs))) {
        return true;
      } else {
        return xa_o2_bce_self_lelen_ub_p(al_tail(ltb), pshad, ge0, lepairs, pnames);
      }
    }
  }
}

/// Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair.
[[nodiscard]] AlVal xa_o2_bce_has_pj_in_pairs_p(auto pj, auto pnames, auto lepairs) {
  if (al_is_null(lepairs)) {
    return nullptr;
  } else {
    const auto pr = al_head(lepairs);
    if (al_equal(al_nth(al_head(pr), pnames), pj)) {
      return true;
    } else {
      return xa_o2_bce_has_pj_in_pairs_p(pj, pnames, al_tail(lepairs));
    }
  }
}

/// Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
/// `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
[[nodiscard]] AlVal xa_o2_bce_self_step_ge0_p(auto arg, auto pn, auto pshad, auto benv, auto lepairs, auto funs, auto pnames) {
  if (al_is_null(al_is_pair(arg)) || al_is_null(al_is_sym(al_head(arg)))) {
    return nullptr;
  } else {
    const auto hn = al_str(al_head(arg));
    const auto args = al_tail(arg);
    if ((!(al_equal(xa_list_len(args), int64_t{2}))) ||
      al_is_null(xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs))) {
      return nullptr;
    } else if (al_equal(hn, "fx+") || al_equal(hn, "+")) {
      const auto a0 = al_head(args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto k = [&]() -> AlVal {
        if (al_is_sym(a0) && al_equal(al_str(a0), pn) && al_is_null(xa_sb_has_p(pn, pshad))) {
          return a1;
        } else if (al_is_sym(a1) && al_equal(al_str(a1), pn) && al_is_null(xa_sb_has_p(pn, pshad))) {
          return a0;
        } else {
          return nullptr;
        }
      }();
      if (al_is_int(k) && (k >= int64_t{1}) && (k <= int64_t{1024})) {
        const auto lhit = xa_avl_get(pn, xa_o2_bce_env_ltbnd(benv));
        const auto ge0 = xa_o2_bce_env_ge0(benv);
        return al_and(
          xa_o2_bce_avl_true(pn, ge0),
          [&]() -> AlVal {
            return al_or(
              xa_o2_bce_avl_true(pn, xa_o2_bce_env_maxk(benv)),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(lhit)),
                  [&]() -> AlVal {
                    return xa_o2_bce_self_lelen_ub_p(al_tail(lhit), pshad, ge0, lepairs, pnames);
                  }
                );
              }
            );
          }
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
/// or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
/// whole list, which the step bound check searches.
[[nodiscard]] AlVal xa_o2_bce_merge_self_ge0(auto flags, auto args, auto ps, auto pnames, auto pshad, auto benv, auto lepairs, auto funs, auto acc) {
  if (al_is_null(flags)) {
    return al_reverse(acc);
  } else {
    const auto flg = al_head(flags);
    if (al_equal(flg, int64_t{0})) {
      return xa_o2_bce_merge_self_ge0(
        al_tail(flags),
        al_tail(args),
        al_tail(ps),
        pnames,
        pshad,
        benv,
        lepairs,
        funs,
        al_cons(int64_t{0}, acc)
      );
    } else {
      const auto a0 = al_head(args);
      const auto pn = al_head(ps);
      const auto ok = al_or(
        (al_is_sym(a0) && al_equal(al_str(a0), pn) && al_is_null(xa_sb_has_p(pn, pshad))),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_is_int(a0),
              [&]() -> AlVal {
                return al_and((a0 >= int64_t{0}), [&]() -> AlVal { return xa_fixnum_fits(a0); });
              }
            ),
            [&]() -> AlVal {
              return xa_o2_bce_self_step_ge0_p(a0, pn, pshad, benv, lepairs, funs, pnames);
            }
          );
        }
      );
      return xa_o2_bce_merge_self_ge0(
        al_tail(flags),
        al_tail(args),
        al_tail(ps),
        pnames,
        pshad,
        benv,
        lepairs,
        funs,
        al_cons((al_truthy(ok) ? int64_t{1} : int64_t{0}), acc)
      );
    }
  }
}

/// Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`.
[[nodiscard]] AlVal xa_o2_bce_merge_ext_ge0(auto flags, auto args, auto benv, auto funs, auto mset, auto acc) {
  if (al_is_null(flags)) {
    return al_reverse(acc);
  } else {
    const auto flg = al_head(flags);
    if (al_equal(flg, int64_t{0})) {
      return xa_o2_bce_merge_ext_ge0(
        al_tail(flags),
        al_tail(args),
        benv,
        funs,
        mset,
        al_cons(int64_t{0}, acc)
      );
    } else {
      const auto ok = xa_o2_bce_arg_ge0_p(al_head(args), benv, funs, mset);
      return xa_o2_bce_merge_ext_ge0(
        al_tail(flags),
        al_tail(args),
        benv,
        funs,
        mset,
        al_cons((al_truthy(ok) ? int64_t{1} : int64_t{0}), acc)
      );
    }
  }
}

/// Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
/// range invariants.
[[nodiscard]] AlVal xa_o2_bce_mark_esc(auto nm, auto tbl) {
  const auto ent = xa_sb_get_val(nm, tbl);
  if (al_is_null(ent)) {
    return tbl;
  } else if (al_truthy(al_nth(int64_t{0}, ent))) {
    return tbl;
  } else {
    return xa_sb_put(
      nm,
      al_list(true, al_nth(int64_t{1}, ent), nullptr, nullptr, nullptr, nullptr),
      tbl
    );
  }
}

/// Return true if every flag in a BCE `ge0` flag list is already `0`.
[[nodiscard]] AlVal xa_o2_bce_flags_all_zero_p(auto fs) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_equal(al_head(fs), int64_t{1})) {
    return nullptr;
  } else {
    return xa_o2_bce_flags_all_zero_p(al_tail(fs));
  }
}

/// Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence.
[[nodiscard]] AlVal xa_o2_bce_record_call(auto hn, auto args, auto curfn, auto mode, auto benv, auto pshad, auto mset, auto funs, auto finfo, auto tstate, auto tbl) {
  const auto ent = xa_sb_get_val(hn, tbl);
  if (al_is_null(ent)) {
    return tbl;
  } else if (al_truthy(al_nth(int64_t{0}, ent))) {
    return tbl;
  } else {
    const auto frec = xa_sb_get_val(hn, funs);
    if (!(al_equal(xa_list_len(args), al_nth(int64_t{1}, frec)))) {
      return xa_o2_bce_mark_esc(hn, tbl);
    } else {
      const auto olel = al_nth(int64_t{2}, ent);
      const auto oge0 = al_nth(int64_t{3}, ent);
      const auto oseen = al_nth(int64_t{1}, ent);
      if (al_truthy(oseen) &&
        al_is_null(olel) &&
        al_truthy(xa_o2_bce_flags_all_zero_p(oge0)) &&
        al_is_null(al_nth(int64_t{4}, ent)) &&
        al_is_null(al_nth(int64_t{5}, ent))) {
        return tbl;
      } else {
        const auto fi = xa_sb_get_val(hn, finfo);
        const auto pnames = al_nth(int64_t{0}, fi);
        const auto ptypes = al_nth(int64_t{1}, fi);
        const auto rel = xa_o2_bce_rel_merge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate);
        if (al_eq(mode, al_sym("both"))) {
          const auto nlel = [&]() -> AlVal {
            if (al_is_null(olel)) {
              return nullptr;
            } else if (al_equal(hn, curfn)) {
              return xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, nullptr);
            } else {
              return xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, nullptr);
            }
          }();
          const auto nge0 = al_if(al_equal(hn, curfn), [&]() { return xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, nlel, funs, nullptr); }, [&]() { return xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, nullptr); });
          const auto nseen = al_or(oseen, [&]() -> AlVal { return (!(al_equal(hn, curfn))); });
          return xa_sb_put(hn, xa_append_fast(al_list(nullptr, nseen, nlel, nge0), rel), tbl);
        } else if (al_eq(mode, al_sym("lelen"))) {
          const auto nlel = [&]() -> AlVal {
            if (al_is_null(olel)) {
              return nullptr;
            } else if (al_equal(hn, curfn)) {
              return xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, nullptr);
            } else {
              return xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, nullptr);
            }
          }();
          const auto nseen = al_or(oseen, [&]() -> AlVal { return (!(al_equal(hn, curfn))); });
          return xa_sb_put(hn, xa_append_fast(al_list(nullptr, nseen, nlel, oge0), rel), tbl);
        } else {
          const auto nge0 = al_if(al_equal(hn, curfn), [&]() { return xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, olel, funs, nullptr); }, [&]() { return xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, nullptr); });
          const auto nseen = al_or(oseen, [&]() -> AlVal { return (!(al_equal(hn, curfn))); });
          return xa_sb_put(hn, xa_append_fast(al_list(nullptr, nseen, olel, nge0), rel), tbl);
        }
      }
    }
  }
}

/// Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions.
[[nodiscard]] AlVal xa_o2_bce_push_andor(auto args, auto isand, auto benv, auto pshad, auto funs, auto mset, auto stk) {
  if (al_is_null(args)) {
    return stk;
  } else if (al_is_null(al_tail(args))) {
    return al_cons(al_list(al_head(args), benv, pshad), stk);
  } else {
    const auto a0 = al_head(args);
    const auto nb = xa_o2_bce_narrow(a0, isand, benv, funs, mset);
    return xa_o2_bce_push_andor(
      al_tail(args),
      isand,
      nb,
      pshad,
      funs,
      mset,
      al_cons(al_list(a0, benv, pshad), stk)
    );
  }
}

/// Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
/// earlier tests false.
[[nodiscard]] AlVal xa_o2_bce_push_cond(auto cls, auto benv, auto pshad, auto funs, auto globs, auto mset, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_o2_bce_push_cond(al_tail(cls), benv, pshad, funs, globs, mset, stk);
    } else {
      const auto tst = al_head(cl);
      const auto cbody = al_tail(cl);
      const auto isdef = xa_o2_tf_cond_kw_p(tst, xa_o2_bce_env_shad(benv), funs, globs);
      const auto tbenv = al_if(al_truthy(isdef), [&]() { return benv; }, [&]() { return xa_o2_bce_narrow(tst, true, benv, funs, mset); });
      const auto nbenv = [&]() -> AlVal {
        if (al_truthy(isdef) ||
          al_truthy(xa_cond_is_default_p(tst, xa_avl_get("t", xa_o2_bce_env_shad(benv))))) {
          return benv;
        } else {
          return xa_o2_bce_narrow(tst, nullptr, benv, funs, mset);
        }
      }();
      const auto s1 = xa_pure_push_items(cbody, tbenv, pshad, stk);
      const auto s2 = al_if(al_truthy(isdef), [&]() { return s1; }, [&]() { return al_cons(al_list(tst, benv, pshad), s1); });
      return xa_o2_bce_push_cond(al_tail(cls), nbenv, pshad, funs, globs, mset, s2);
    }
  }
}

/// Pushes `case` clause bodies onto the BCE call-site scanner stack.
[[nodiscard]] AlVal xa_o2_bce_push_case(auto cls, auto benv, auto pshad, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto s1 = al_if(al_is_pair(cl), [&]() { return xa_pure_push_items(al_tail(cl), benv, pshad, stk); }, [&]() { return stk; });
    return xa_o2_bce_push_case(al_tail(cls), benv, pshad, s1);
  }
}

/// Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body.
[[nodiscard]] AlVal xa_o2_bce_push_letstar(auto bnds, auto lbody, auto benv, auto pshad, auto tstate, auto funs, auto mset, auto stk) {
  if (al_is_null(bnds)) {
    return xa_pure_push_items(lbody, benv, pshad, stk);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) ||
      al_is_null(al_is_pair(al_tail(b0))) ||
      al_is_null(al_is_sym(xa_mac_bnd_var(b0)))) {
      return xa_o2_bce_push_letstar(al_tail(bnds), lbody, benv, pshad, tstate, funs, mset, stk);
    } else {
      const auto vsym = xa_mac_bnd_var(b0);
      const auto vn = al_str(vsym);
      const auto rhs = al_nth(int64_t{1}, b0);
      const auto s1 = al_cons(al_list(rhs, benv, pshad), stk);
      const auto b1 = xa_o2_bce_shadow_names_benv(al_list(vsym), mset, benv);
      const auto nb0 = xa_o2_bce_bind_one_fact(vn, rhs, benv, b1, tstate, funs, mset);
      const auto nb = xa_o2_bce_purge_targets_benv(al_list(vn), nb0);
      return xa_o2_bce_push_letstar(
        al_tail(bnds),
        lbody,
        nb,
        xa_avl_put(vn, true, pshad),
        tstate,
        funs,
        mset,
        s1
      );
    }
  }
}

/// Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack.
[[nodiscard]] AlVal xa_o2_bce_push_list_tbl(auto xs, auto benv, auto pshad, auto tbl, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    const auto x = al_head(xs);
    return xa_o2_bce_push_list_tbl(
      al_tail(xs),
      benv,
      pshad,
      tbl,
      al_if((al_is_pair(x) || (al_is_sym(x) && al_truthy(xa_sb_has_p(al_str(x), tbl)))), [&]() { return al_cons(al_list(x, benv, pshad), stk); }, [&]() { return stk; })
    );
  }
}

/// Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
/// `and`/`or`, `let`/`let*`, and `while`.
[[nodiscard]] AlVal xa_o2_bce_scan_loop(auto stk, auto curfn, auto mode, auto tstate, auto funs, auto globs, auto mset, auto finfo, auto tbl) {
  if (al_is_null(stk)) {
    return tbl;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_nth(int64_t{0}, top);
    const auto benv = al_nth(int64_t{1}, top);
    const auto pshad = al_nth(int64_t{2}, top);
    const auto shad = xa_o2_bce_env_shad(benv);
    if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (al_truthy(xa_sb_has_p(nm, tbl)) && al_is_null(xa_sb_has_p(nm, shad))) {
        return xa_o2_bce_scan_loop(
          rem,
          curfn,
          mode,
          tstate,
          funs,
          globs,
          mset,
          finfo,
          xa_o2_bce_mark_esc(nm, tbl)
        );
      } else {
        return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_bce_scan_loop(
          xa_o2_bce_push_list_tbl(expr, benv, pshad, tbl, rem),
          curfn,
          mode,
          tstate,
          funs,
          globs,
          mset,
          finfo,
          tbl
        );
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
        } else if (al_equal(xar_case_k, al_sym("if"))) {
          const auto argc = xa_list_len(args);
          if ((argc < int64_t{2}) || (argc > int64_t{3})) {
            return xa_o2_bce_scan_loop(
              xa_o2_bce_push_list_tbl(args, benv, pshad, tbl, rem),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl
            );
          } else {
            const auto tst = al_head(args);
            const auto s1 = [&]() -> AlVal {
              if (argc == int64_t{3}) {
                const auto e2 = al_nth(int64_t{2}, args);
                if (al_is_pair(e2) || (al_is_sym(e2) && al_truthy(xa_sb_has_p(al_str(e2), tbl)))) {
                  return al_cons(al_list(e2, xa_o2_bce_narrow(tst, nullptr, benv, funs, mset), pshad), rem);
                } else {
                  return rem;
                }
              } else {
                return rem;
              }
            }();
            const auto e1 = al_nth(int64_t{1}, args);
            const auto s2 = al_if((al_is_pair(e1) || (al_is_sym(e1) && al_truthy(xa_sb_has_p(al_str(e1), tbl)))), [&]() { return al_cons(al_list(e1, xa_o2_bce_narrow(tst, true, benv, funs, mset), pshad), s1); }, [&]() { return s1; });
            return xa_o2_bce_scan_loop(
              al_if((al_is_pair(tst) || (al_is_sym(tst) && al_truthy(xa_sb_has_p(al_str(tst), tbl)))), [&]() { return al_cons(al_list(tst, benv, pshad), s2); }, [&]() { return s2; }),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl
            );
          }
        } else if (al_equal(xar_case_k, al_sym("and"))) {
          return xa_o2_bce_scan_loop(
            xa_o2_bce_push_andor(args, true, benv, pshad, funs, mset, rem),
            curfn,
            mode,
            tstate,
            funs,
            globs,
            mset,
            finfo,
            tbl
          );
        } else if (al_equal(xar_case_k, al_sym("or"))) {
          return xa_o2_bce_scan_loop(
            xa_o2_bce_push_andor(args, nullptr, benv, pshad, funs, mset, rem),
            curfn,
            mode,
            tstate,
            funs,
            globs,
            mset,
            finfo,
            tbl
          );
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_o2_bce_scan_loop(
            xa_o2_bce_push_cond(args, benv, pshad, funs, globs, mset, rem),
            curfn,
            mode,
            tstate,
            funs,
            globs,
            mset,
            finfo,
            tbl
          );
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          const auto s1 = al_if(al_is_pair(args), [&]() { return al_cons(al_list(al_head(args), benv, pshad), xa_o2_bce_push_case(al_tail(args), benv, pshad, rem)); }, [&]() { return rem; });
          return xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(xa_o2_sc_let_bnds_ok_p(al_head(args)))) {
            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          } else {
            const auto bnds = al_head(args);
            const auto bnames = xa_cap_let_names(bnds, nullptr);
            const auto b1 = xa_o2_bce_shadow_names_benv(bnames, mset, benv);
            const auto nb0 = xa_o2_bce_bind_let_facts(bnds, bnds, benv, b1, tstate, funs, mset);
            const auto nb = xa_o2_bce_purge_targets_benv(bnames, nb0);
            const auto s1 = xa_o2_bce_push_list_tbl(al_tail(args), nb, xa_sym_set_add_list(bnames, pshad), tbl, rem);
            return xa_o2_bce_scan_loop(
              xa_o2_bce_push_list_tbl(xa_o2_collect_rhss(bnds, nullptr), benv, pshad, tbl, s1),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl
            );
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          } else {
            return xa_o2_bce_scan_loop(
              xa_o2_bce_push_letstar(
                al_head(args),
                al_tail(args),
                benv,
                pshad,
                tstate,
                funs,
                mset,
                rem
              ),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl
            );
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(xa_asm_proper_list_p(al_head(args))) ||
            al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          } else {
            const auto vars = al_head(args);
            const auto nb = xa_o2_bce_shadow_names_benv(vars, mset, benv);
            const auto s1 = al_cons(al_list(al_nth(int64_t{1}, args), benv, pshad), xa_o2_bce_push_list_tbl(
              al_tail(al_tail(args)),
              nb,
              xa_sym_set_add_list(vars, pshad),
              tbl,
              rem
            ));
            return xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(xa_asm_proper_list_p(al_head(args))) ||
            al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          } else {
            const auto ps = al_head(args);
            const auto nb = xa_o2_bce_shadow_names_benv(ps, mset, benv);
            return xa_o2_bce_scan_loop(
              xa_o2_bce_push_list_tbl(al_tail(args), nb, xa_sym_set_add_list(ps, pshad), tbl, rem),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl
            );
          }
        } else {
          const auto hn = al_str(hd);
          if ((al_len(hn) > int64_t{0}) && (al_at_c<0>(hn) == int64_t{95})) {
            if (al_equal(hn, "__xa_vec_lit")) {
              return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else if (al_equal(hn, "__xa_while")) {
              if (al_is_null(al_is_pair(args))) {
                return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
              } else {
                const auto s1 = xa_o2_bce_push_list_tbl(
                  al_tail(args),
                  xa_o2_bce_narrow(al_head(args), true, benv, funs, mset),
                  pshad,
                  tbl,
                  rem
                );
                return xa_o2_bce_scan_loop(
                  al_cons(al_list(al_head(args), benv, pshad), s1),
                  curfn,
                  mode,
                  tstate,
                  funs,
                  globs,
                  mset,
                  finfo,
                  tbl
                );
              }
            } else if (al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq")) {
              return xa_o2_bce_scan_loop(
                al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), benv, pshad), rem); }, [&]() { return rem; }),
                curfn,
                mode,
                tstate,
                funs,
                globs,
                mset,
                finfo,
                tbl
              );
            } else {
              const auto tbl2 = [&]() -> AlVal {
                if (al_truthy(xa_sb_has_p(hn, tbl)) && al_is_null(xa_sb_has_p(hn, shad))) {
                  return xa_o2_bce_record_call(
                    hn,
                    args,
                    curfn,
                    mode,
                    benv,
                    pshad,
                    mset,
                    funs,
                    finfo,
                    tstate,
                    tbl
                  );
                } else {
                  return tbl;
                }
              }();
              return xa_o2_bce_scan_loop(
                xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem),
                curfn,
                mode,
                tstate,
                funs,
                globs,
                mset,
                finfo,
                tbl2
              );
            }
          } else {
            const auto tbl2 = [&]() -> AlVal {
              if (al_truthy(xa_sb_has_p(hn, tbl)) && al_is_null(xa_sb_has_p(hn, shad))) {
                return xa_o2_bce_record_call(
                  hn,
                  args,
                  curfn,
                  mode,
                  benv,
                  pshad,
                  mset,
                  funs,
                  finfo,
                  tstate,
                  tbl
                );
              } else {
                return tbl;
              }
            }();
            return xa_o2_bce_scan_loop(
              xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem),
              curfn,
              mode,
              tstate,
              funs,
              globs,
              mset,
              finfo,
              tbl2
            );
          }
        }
      }
    }
  }
}

/// Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
/// `def-` function.
[[nodiscard]] AlVal xa_o2_bce_seed_lelen(auto pnames, auto ptypes, auto idx, auto allnames, auto alltypes, auto mset, auto seen, auto acc) {
  if (al_is_null(pnames)) {
    return al_reverse(acc);
  } else {
    const auto pn = al_head(pnames);
    const auto pt = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ptypes); });
    const auto rpt = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
    const auto okj = ((!(al_equal(pn, "nil"))) &&
      (!(al_equal(pn, "t"))) &&
      al_is_null(xa_sb_has_p(pn, seen)) &&
      al_is_null(xa_sb_has_p(pn, mset)) &&
      (al_equal(pt, int64_t{0}) || al_equal(pt, int64_t{1})));
    const auto nacc = al_if(al_truthy(okj), [&]() { return xa_o2_bce_seed_lelen_k(idx, pn, allnames, alltypes, int64_t{0}, mset, acc); }, [&]() { return acc; });
    return xa_o2_bce_seed_lelen(
      al_tail(pnames),
      rpt,
      (idx + int64_t{1}),
      allnames,
      alltypes,
      mset,
      xa_avl_put(pn, true, seen),
      nacc
    );
  }
}

/// Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`.
[[nodiscard]] AlVal xa_o2_bce_seed_lelen_k(auto j, auto pnj, auto klist, auto ktypes, auto k, auto mset, auto acc) {
  if (al_is_null(klist)) {
    return acc;
  } else {
    const auto pnk = al_head(klist);
    const auto ptk = al_if(al_is_null(ktypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ktypes); });
    const auto rptk = al_if(al_is_null(ktypes), [&]() { return nullptr; }, [&]() { return al_tail(ktypes); });
    const auto okk = al_and(
      (!(al_equal(j, k))),
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(pnk, "nil"))),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(pnk, "t"))),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_sb_has_p(pnk, mset)),
                  [&]() -> AlVal {
                    return al_or(al_equal(ptk, int64_t{0}), [&]() -> AlVal { return xa_o2_bce_ctr_typ_p(ptk); });
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_o2_bce_seed_lelen_k(
      j,
      pnj,
      al_tail(klist),
      rptk,
      (k + int64_t{1}),
      mset,
      al_if(al_truthy(okk), [&]() { return al_cons(al_cons(j, k), acc); }, [&]() { return acc; })
    );
  }
}

/// Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise).
[[nodiscard]] AlVal xa_o2_bce_seed_ge0(auto pnames, auto ptypes, auto mset, auto seen, auto acc) {
  if (al_is_null(pnames)) {
    return al_reverse(acc);
  } else {
    const auto pn = al_head(pnames);
    const auto pt = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ptypes); });
    const auto rpt = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
    const auto ok = ((!(al_equal(pn, "nil"))) &&
      (!(al_equal(pn, "t"))) &&
      al_is_null(xa_sb_has_p(pn, seen)) &&
      al_is_null(xa_sb_has_p(pn, mset)) &&
      (al_equal(pt, int64_t{0}) || al_equal(pt, int64_t{1})));
    return xa_o2_bce_seed_ge0(
      al_tail(pnames),
      rpt,
      mset,
      xa_avl_put(pn, true, seen),
      al_cons((al_truthy(ok) ? int64_t{1} : int64_t{0}), acc)
    );
  }
}

/// True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector).
[[nodiscard]] AlVal xa_o2_bce_vec_typ_p(auto pt) {
  return al_or(
    al_equal(pt, int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        xa_o2_bce_ctr_typ_p(pt),
        [&]() -> AlVal {
          return al_and(al_is_str(pt), [&]() -> AlVal { return xa_typ_is_vecn_p(pt); });
        }
      );
    }
  );
}

/// Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters).
[[nodiscard]] AlVal xa_o2_bce_seed_eql(auto pnames, auto ptypes, auto mset) {
  if (xa_list_len(pnames) > int64_t{8}) {
    return nullptr;
  } else {
    return xa_o2_bce_seed_eql_j(pnames, ptypes, int64_t{0}, pnames, ptypes, mset, nullptr);
  }
}

/// Pairs parameter `j` (and each later one) with every later vector-typed parameter.
[[nodiscard]] AlVal xa_o2_bce_seed_eql_j(auto ps, auto pts, auto j, auto allnames, auto alltypes, auto mset, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_o2_bce_seed_eql_j(
      al_tail(ps),
      al_if(al_is_pair(pts), [&]() { return al_tail(pts); }, [&]() { return nullptr; }),
      al_fx_add(j, int64_t{1}),
      allnames,
      alltypes,
      mset,
      [&]() -> AlVal {
        if (al_truthy(xa_o2_bce_rel_param_ok_p(
          al_head(ps),
          al_if(al_is_pair(pts), [&]() { return al_head(pts); }, [&]() { return int64_t{0}; }),
          allnames,
          mset
        ))) {
          return xa_o2_bce_seed_eql_k(
            al_tail(ps),
            al_if(al_is_pair(pts), [&]() { return al_tail(pts); }, [&]() { return nullptr; }),
            j,
            al_fx_add(j, int64_t{1}),
            allnames,
            mset,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`.
[[nodiscard]] AlVal xa_o2_bce_seed_eql_k(auto ps, auto pts, auto j, auto k, auto allnames, auto mset, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_o2_bce_seed_eql_k(
      al_tail(ps),
      al_if(al_is_pair(pts), [&]() { return al_tail(pts); }, [&]() { return nullptr; }),
      j,
      al_fx_add(k, int64_t{1}),
      allnames,
      mset,
      [&]() -> AlVal {
        if (al_truthy(xa_o2_bce_rel_param_ok_p(
          al_head(ps),
          al_if(al_is_pair(pts), [&]() { return al_head(pts); }, [&]() { return int64_t{0}; }),
          allnames,
          mset
        ))) {
          return al_cons(al_cons(j, k), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// A parameter may carry a length relation: a vector-typed name occurring once and never mutated.
[[nodiscard]] AlVal xa_o2_bce_rel_param_ok_p(auto pn, auto pt, auto allnames, auto mset) {
  return al_and(
    (!(al_equal(pn, "nil"))),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(pn, "t"))),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_sb_has_p(pn, mset)),
            [&]() -> AlVal {
              return al_and(
                (xa_o2_bce_name_count(pn, allnames, int64_t{0}) == int64_t{1}),
                [&]() -> AlVal {
                  return xa_o2_bce_vec_typ_p(pt);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Occurrences of name `nm` in a parameter name list.
[[nodiscard]] AlVal xa_o2_bce_name_count(auto nm, auto names, auto n) {
  if (al_is_null(names)) {
    return n;
  } else if (al_equal(al_head(names), nm)) {
    return xa_o2_bce_name_count(nm, al_tail(names), al_fx_add(n, int64_t{1}));
  } else {
    return xa_o2_bce_name_count(nm, al_tail(names), n);
  }
}

/// Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters.
[[nodiscard]] AlVal xa_o2_bce_seed_lenk(auto ps, auto pts, auto j, auto allnames, auto mset, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_o2_bce_seed_lenk(
      al_tail(ps),
      al_if(al_is_pair(pts), [&]() { return al_tail(pts); }, [&]() { return nullptr; }),
      al_fx_add(j, int64_t{1}),
      allnames,
      mset,
      [&]() -> AlVal {
        if (al_truthy(xa_o2_bce_rel_param_ok_p(
          al_head(ps),
          al_if(al_is_pair(pts), [&]() { return al_head(pts); }, [&]() { return int64_t{0}; }),
          allnames,
          mset
        ))) {
          return al_cons(al_cons(j, nullptr), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table).
[[nodiscard]] AlVal xa_o2_bce_caller_info(auto curfn, auto tstate, auto funs) {
  const auto frec = al_if(al_equal(curfn, ""), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(curfn, funs); });
  const auto fth = al_if(al_is_null(frec), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(curfn, al_nth(int64_t{1}, tstate)); });
  if (al_is_null(frec) || al_is_null(fth)) {
    return nullptr;
  } else {
    return al_cons(xa_be_leaf_sp_ty_list(al_nth(int64_t{2}, frec), nullptr), al_head(fth));
  }
}

/// Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
/// no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
[[nodiscard]] AlVal xa_o2_bce_arg_ptype(auto arg, auto pshad, auto mset, auto cinfo) {
  if (al_is_null(cinfo) || al_is_null(al_is_sym(arg))) {
    return nullptr;
  } else {
    const auto nm = al_str(arg);
    if (al_truthy(xa_sb_has_p(nm, pshad)) ||
      al_truthy(xa_sb_has_p(nm, mset)) ||
      (!(xa_o2_bce_name_count(nm, al_head(cinfo), int64_t{0}) == int64_t{1}))) {
      return nullptr;
    } else {
      return xa_o2_bce_ptype_of(nm, al_head(cinfo), al_tail(cinfo));
    }
  }
}

/// Type paired with name `nm` in parallel name/type lists.
[[nodiscard]] AlVal xa_o2_bce_ptype_of(auto nm, auto pnames, auto ptypes) {
  if (al_is_null(pnames) || (!al_is_pair(ptypes))) {
    return nullptr;
  } else if (al_equal(al_head(pnames), nm)) {
    return al_head(ptypes);
  } else {
    return xa_o2_bce_ptype_of(nm, al_tail(pnames), al_tail(ptypes));
  }
}

/// True when two call arguments are the same unmutated variable.
[[nodiscard]] AlVal xa_o2_bce_same_var_p(auto a1, auto a2, auto mset) {
  return (al_is_sym(a1) &&
    al_is_sym(a2) &&
    al_equal(al_str(a1), al_str(a2)) &&
    (!(al_equal(al_str(a1), "nil"))) &&
    (!(al_equal(al_str(a1), "t"))) &&
    al_is_null(xa_sb_has_p(al_str(a1), mset)));
}

/// True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment).
[[nodiscard]] AlVal xa_o2_bce_ext_eql_p(auto a1, auto a2, auto pshad, auto mset, auto cinfo) {
  return al_or(
    xa_o2_bce_same_var_p(a1, a2, mset),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto t1 = xa_o2_bce_arg_ptype(a1, pshad, mset, cinfo);
        const auto t2 = xa_o2_bce_arg_ptype(a2, pshad, mset, cinfo);
        return al_and(
          al_is_str(t1),
          [&]() -> AlVal {
            return al_and(
              al_is_str(t2),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto s1 = xa_vecn_desc_sym_name(t1);
                  const auto s2 = xa_vecn_desc_sym_name(t2);
                  const auto l1 = xa_typ_vecn_len(t1);
                  const auto l2 = xa_typ_vecn_len(t2);
                  return ((al_is_str(s1) && al_equal(s1, s2)) || (al_is_int(l1) && al_is_int(l2) && (l1 == l2)));
                }();
              }
            );
          }
        );
      }();
    }
  );
}

/// True when a self call passes parameter `j` through unchanged (its own unrebound name).
[[nodiscard]] AlVal xa_o2_bce_self_pass_p(auto args, auto pnames, auto j, auto pshad) {
  const auto a = al_nth(j, args);
  const auto pn = al_nth(j, pnames);
  return (al_is_sym(a) && al_equal(al_str(a), pn) && al_is_null(xa_sb_has_p(pn, pshad)));
}

/// `eql` pairs one call keeps.
[[nodiscard]] AlVal xa_o2_bce_eql_filter(auto prs, auto args, auto pnames, auto self, auto pshad, auto mset, auto cinfo, auto acc) {
  if (al_is_null(prs)) {
    return al_reverse(acc);
  } else {
    const auto j = al_head(al_head(prs));
    const auto k = al_tail(al_head(prs));
    const auto ok = [&]() -> AlVal {
      if (al_truthy(self)) {
        return al_or(
          al_and(
            xa_o2_bce_self_pass_p(args, pnames, j, pshad),
            [&]() -> AlVal {
              return xa_o2_bce_self_pass_p(args, pnames, k, pshad);
            }
          ),
          [&]() -> AlVal {
            return xa_o2_bce_same_var_p(al_nth(j, args), al_nth(k, args), mset);
          }
        );
      } else {
        return xa_o2_bce_ext_eql_p(al_nth(j, args), al_nth(k, args), pshad, mset, cinfo);
      }
    }();
    return xa_o2_bce_eql_filter(
      al_tail(prs),
      args,
      pnames,
      self,
      pshad,
      mset,
      cinfo,
      al_if(al_truthy(ok), [&]() { return al_cons(al_head(prs), acc); }, [&]() { return acc; })
    );
  }
}

/// `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
/// parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
[[nodiscard]] AlVal xa_o2_bce_lenk_filter(auto ens, auto args, auto pnames, auto self, auto pshad, auto mset, auto cinfo, auto acc) {
  if (al_is_null(ens)) {
    return al_reverse(acc);
  } else {
    const auto j = al_head(al_head(ens));
    const auto k = al_tail(al_head(ens));
    const auto l = [&]() -> AlVal {
      if (al_truthy(self)) {
        return nullptr;
      } else {
        const auto pt = xa_o2_bce_arg_ptype(al_nth(j, args), pshad, mset, cinfo);
        if (al_is_str(pt)) {
          return xa_typ_vecn_len(pt);
        } else {
          return nullptr;
        }
      }
    }();
    const auto nk = [&]() -> AlVal {
      if (al_truthy(self)) {
        if (al_truthy(xa_o2_bce_self_pass_p(args, pnames, j, pshad))) {
          return al_cons(al_sym("keep"), k);
        } else {
          return nullptr;
        }
      } else if (!al_is_int(l)) {
        return nullptr;
      } else if (al_is_null(k)) {
        return al_cons(al_sym("keep"), l);
      } else if (k == l) {
        return al_cons(al_sym("keep"), k);
      } else {
        return nullptr;
      }
    }();
    return xa_o2_bce_lenk_filter(
      al_tail(ens),
      args,
      pnames,
      self,
      pshad,
      mset,
      cinfo,
      al_if(al_is_null(nk), [&]() { return acc; }, [&]() { return al_cons(al_cons(j, al_tail(nk)), acc); })
    );
  }
}

/// New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`.
[[nodiscard]] AlVal xa_o2_bce_rel_merge(auto hn, auto args, auto curfn, auto ent, auto pshad, auto mset, auto funs, auto finfo, auto tstate) {
  const auto oeq = al_nth(int64_t{4}, ent);
  const auto olk = al_nth(int64_t{5}, ent);
  if (al_is_null(oeq) && al_is_null(olk)) {
    return al_list(nullptr, nullptr);
  } else {
    const auto pnames = al_nth(int64_t{0}, xa_sb_get_val(hn, finfo));
    const auto self = al_equal(hn, curfn);
    const auto cinfo = al_if(al_truthy(self), [&]() { return nullptr; }, [&]() { return xa_o2_bce_caller_info(curfn, tstate, funs); });
    return al_list(
      xa_o2_bce_eql_filter(oeq, args, pnames, self, pshad, mset, cinfo, nullptr),
      xa_o2_bce_lenk_filter(olk, args, pnames, self, pshad, mset, cinfo, nullptr)
    );
  }
}

/// Maps finalized `eql` index pairs to parameter-name pairs.
[[nodiscard]] AlVal xa_o2_bce_collect_eql(auto pnames, auto prs, auto acc) {
  if (al_is_null(prs)) {
    return al_reverse(acc);
  } else {
    return xa_o2_bce_collect_eql(
      pnames,
      al_tail(prs),
      al_cons(al_cons(al_nth(al_head(al_head(prs)), pnames), al_nth(al_tail(al_head(prs)), pnames)), acc)
    );
  }
}

/// Maps finalized `lenk` entries with a fixed length to `(param-name . K)`.
[[nodiscard]] AlVal xa_o2_bce_collect_lenk(auto pnames, auto ens, auto acc) {
  if (al_is_null(ens)) {
    return al_reverse(acc);
  } else if (al_is_int(al_tail(al_head(ens)))) {
    return xa_o2_bce_collect_lenk(
      pnames,
      al_tail(ens),
      al_cons(al_cons(al_nth(al_head(al_head(ens)), pnames), al_tail(al_head(ens))), acc)
    );
  } else {
    return xa_o2_bce_collect_lenk(pnames, al_tail(ens), acc);
  }
}

/// Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
/// skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
[[nodiscard]] AlVal xa_o2_bce_init_cands_with(auto names, auto mod, auto hasexps, auto expset, auto tfn, auto funs, auto ftypes, auto mres_tbl, auto finfo, auto tbl) {
  if (al_is_null(names)) {
    return al_cons(finfo, tbl);
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec)) {
      return xa_o2_bce_init_cands_with(
        al_tail(names),
        mod,
        hasexps,
        expset,
        tfn,
        funs,
        ftypes,
        mres_tbl,
        finfo,
        tbl
      );
    } else {
      const auto fid = al_head(frec);
      const auto arity = al_nth(int64_t{1}, frec);
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      const auto lhit = xa_sb_get(fn, xa_cmod_xcmlocals(mod));
      const auto isloc = al_and((!al_is_null(lhit)), [&]() -> AlVal { return al_tail(lhit); });
      const auto isexp = (!(al_is_null(xa_sb_has_p(fn, expset))));
      if (al_is_null(isloc) ||
        al_truthy(isexp) ||
        (fid <= int64_t{0}) ||
        (arity <= int64_t{0}) ||
        al_is_null(body) ||
        al_truthy(xa_trace_matches_p(tfn, fn)) ||
        al_equal(fn, "xa-std-lparen") ||
        al_equal(fn, "xa-std-rparen") ||
        al_truthy(xa_air_l_cw_hook_name_p(fn))) {
        return xa_o2_bce_init_cands_with(
          al_tail(names),
          mod,
          hasexps,
          expset,
          tfn,
          funs,
          ftypes,
          mres_tbl,
          finfo,
          tbl
        );
      } else {
        const auto mhit = xa_sb_get_val(fn, mres_tbl);
        const auto mres = al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); });
        const auto mset = al_nth(int64_t{2}, mres);
        const auto pnames = xa_be_leaf_sp_ty_list(params, nullptr);
        const auto fthit = xa_sb_get_val(fn, ftypes);
        const auto ptypes = al_if(al_is_null(fthit), [&]() { return nullptr; }, [&]() { return al_head(fthit); });
        const auto le0 = xa_o2_bce_seed_lelen(pnames, ptypes, int64_t{0}, pnames, ptypes, mset, nullptr, nullptr);
        const auto ge0 = xa_o2_bce_seed_ge0(pnames, ptypes, mset, nullptr, nullptr);
        const auto eq0 = xa_o2_bce_seed_eql(pnames, ptypes, mset);
        const auto lk0 = xa_o2_bce_seed_lenk(pnames, ptypes, int64_t{0}, pnames, mset, nullptr);
        if (al_is_null(le0) && al_is_null(xa_typ_has_one_p(ge0)) && al_is_null(eq0) && al_is_null(lk0)) {
          return xa_o2_bce_init_cands_with(
            al_tail(names),
            mod,
            hasexps,
            expset,
            tfn,
            funs,
            ftypes,
            mres_tbl,
            finfo,
            tbl
          );
        } else {
          const auto shad0 = xa_sym_set_add_list(params, nullptr);
          const auto tenv0 = xa_typ_env_bind_params(params, ptypes, nullptr);
          const auto nfinfo = xa_sb_put(fn, al_list(pnames, ptypes, mset, shad0, tenv0), finfo);
          const auto ntbl = xa_sb_put(fn, al_list(nullptr, nullptr, le0, ge0, eq0, lk0), tbl);
          return xa_o2_bce_init_cands_with(
            al_tail(names),
            mod,
            hasexps,
            expset,
            tfn,
            funs,
            ftypes,
            mres_tbl,
            nfinfo,
            ntbl
          );
        }
      }
    }
  }
}

/// Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs.
[[nodiscard]] AlVal xa_o2_bce_seed_fn_lelen(auto pairs, auto pnames, auto lelen) {
  if (al_is_null(pairs)) {
    return lelen;
  } else {
    const auto pr = al_head(pairs);
    return xa_o2_bce_seed_fn_lelen(
      al_tail(pairs),
      pnames,
      xa_o2_bce_add_lelen(al_nth(al_head(pr), pnames), al_nth(al_tail(pr), pnames), lelen)
    );
  }
}

/// Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags.
[[nodiscard]] AlVal xa_o2_bce_seed_fn_ge0(auto pnames, auto flags, auto ge0) {
  if (al_is_null(pnames) || al_is_null(flags)) {
    return ge0;
  } else if (al_equal(al_head(flags), int64_t{1})) {
    return xa_o2_bce_seed_fn_ge0(
      al_tail(pnames),
      al_tail(flags),
      xa_avl_put(al_head(pnames), true, ge0)
    );
  } else {
    return xa_o2_bce_seed_fn_ge0(al_tail(pnames), al_tail(flags), ge0);
  }
}

/// Constructs a function's entry BCE environment (`benv`) combining parameter types with current
/// inter-procedural `ge0`/`lelen` proofs.
[[nodiscard]] AlVal xa_o2_bce_fn_benv0(auto fn, auto funs, auto ftypes, auto tbl, auto finfo) {
  const auto fi = xa_sb_get_val(fn, finfo);
  if (!al_is_null(fi)) {
    const auto pnames = al_nth(int64_t{0}, fi);
    const auto shad0 = al_nth(int64_t{3}, fi);
    const auto tenv0 = al_nth(int64_t{4}, fi);
    const auto ent = xa_sb_get_val(fn, tbl);
    if (al_is_null(ent) || al_truthy(al_nth(int64_t{0}, ent))) {
      return xa_o2_bce_env_mk(shad0, tenv0, nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto ge0 = xa_o2_bce_seed_fn_ge0(pnames, al_nth(int64_t{3}, ent), nullptr);
      const auto lelen = xa_o2_bce_seed_fn_lelen(al_nth(int64_t{2}, ent), pnames, nullptr);
      return xa_o2_bce_env_mk(shad0, tenv0, ge0, lelen, nullptr, nullptr);
    }
  } else {
    const auto frec = xa_sb_get_val(fn, funs);
    const auto params = al_nth(int64_t{2}, frec);
    const auto fthit = xa_sb_get_val(fn, ftypes);
    const auto ptypes = al_if(al_is_null(fthit), [&]() { return nullptr; }, [&]() { return al_head(fthit); });
    const auto shad0 = xa_sym_set_add_list(params, nullptr);
    const auto tenv0 = xa_typ_env_bind_params(params, ptypes, nullptr);
    return xa_o2_bce_env_mk(shad0, tenv0, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`.
[[nodiscard]] AlVal xa_o2_bce_scan_defuns_with(auto names, auto mode, auto funs, auto globs, auto ftypes, auto stypes, auto finfo, auto mres_tbl, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto body = al_nth(int64_t{3}, frec);
    if (al_is_null(body) || al_is_null(xa_o2_body_mentions_tbl_loop(body, tbl))) {
      return xa_o2_bce_scan_defuns_with(
        al_tail(names),
        mode,
        funs,
        globs,
        ftypes,
        stypes,
        finfo,
        mres_tbl,
        tbl
      );
    } else {
      const auto params = al_nth(int64_t{2}, frec);
      const auto fi = xa_sb_get_val(fn, finfo);
      const auto mset = [&]() -> AlVal {
        if (!al_is_null(fi)) {
          return al_nth(int64_t{2}, fi);
        } else if (!(al_is_null(xa_sb_get_val(fn, mres_tbl)))) {
          return al_nth(int64_t{2}, xa_sb_get_val(fn, mres_tbl));
        } else {
          return al_nth(int64_t{2}, xa_analyze_fn_body_with(params, body));
        }
      }();
      const auto benv0 = xa_o2_bce_fn_benv0(fn, funs, ftypes, tbl, finfo);
      const auto tstate = al_list(fn, ftypes, stypes, mset, al_sym("sound"), funs);
      const auto ntbl = xa_o2_bce_scan_loop(
        xa_pure_push_items(body, benv0, nullptr, nullptr),
        fn,
        mode,
        tstate,
        funs,
        globs,
        mset,
        finfo,
        tbl
      );
      return xa_o2_bce_scan_defuns_with(
        al_tail(names),
        mode,
        funs,
        globs,
        ftypes,
        stypes,
        finfo,
        mres_tbl,
        ntbl
      );
    }
  }
}

/// Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`.
[[nodiscard]] AlVal xa_o2_bce_run_pass_with(auto names, auto tops, auto mode, auto funs, auto globs, auto ftypes, auto stypes, auto finfo, auto mres_tbl, auto tbl) {
  const auto t1 = xa_o2_bce_scan_defuns_with(
    names,
    mode,
    funs,
    globs,
    ftypes,
    stypes,
    finfo,
    mres_tbl,
    tbl
  );
  if (al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, t1))) {
    return t1;
  } else {
    const auto tmset = xa_typ_scan_mset_loop(tops, nullptr);
    const auto benv0 = xa_o2_bce_env_mk(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    const auto tstate = al_list("", ftypes, stypes, tmset, al_sym("sound"), funs);
    return xa_o2_bce_scan_loop(
      xa_pure_push_items(tops, benv0, nullptr, nullptr),
      "",
      mode,
      tstate,
      funs,
      globs,
      tmset,
      finfo,
      t1
    );
  }
}

/// Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
/// actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
[[nodiscard]] AlVal xa_o2_bce_changed_names(auto names, auto t1, auto t2, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto h1 = xa_sb_get_val(fn, t1);
    const auto h2 = xa_sb_get_val(fn, t2);
    if (al_equal(h1, h2) ||
      ((!al_is_null(h1)) &&
        (!al_is_null(h2)) &&
        al_equal(al_nth(int64_t{0}, h1), al_nth(int64_t{0}, h2)) &&
        al_equal(al_nth(int64_t{2}, h1), al_nth(int64_t{2}, h2)) &&
        al_equal(al_nth(int64_t{3}, h1), al_nth(int64_t{3}, h2)) &&
        al_equal(al_nth(int64_t{4}, h1), al_nth(int64_t{4}, h2)) &&
        al_equal(al_nth(int64_t{5}, h1), al_nth(int64_t{5}, h2)))) {
      return xa_o2_bce_changed_names(al_tail(names), t1, t2, acc);
    } else {
      return xa_o2_bce_changed_names(al_tail(names), t1, t2, al_cons(fn, acc));
    }
  }
}

/// Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`.
[[nodiscard]] AlVal xa_o2_bce_fixpt_dirty_with(auto allnames, auto dirty, auto mode, auto round, auto funs, auto globs, auto ftypes, auto stypes, auto finfo, auto mres_tbl, auto tbl) {
  if (round >= int64_t{64}) {
    return nullptr;
  } else {
    const auto ntbl = xa_o2_bce_scan_defuns_with(
      dirty,
      mode,
      funs,
      globs,
      ftypes,
      stypes,
      finfo,
      mres_tbl,
      tbl
    );
    const auto ndirty = xa_o2_bce_changed_names(allnames, tbl, ntbl, nullptr);
    if (al_is_null(ndirty)) {
      return ntbl;
    } else {
      return xa_o2_bce_fixpt_dirty_with(
        allnames,
        ndirty,
        mode,
        (round + int64_t{1}),
        funs,
        globs,
        ftypes,
        stypes,
        finfo,
        mres_tbl,
        ntbl
      );
    }
  }
}

/// Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize.
[[nodiscard]] AlVal xa_o2_bce_fixpt_with(auto names, auto tops, auto mode, auto round, auto funs, auto globs, auto ftypes, auto stypes, auto finfo, auto mres_tbl, auto tbl) {
  if (round >= int64_t{64}) {
    return nullptr;
  } else {
    const auto ntbl = xa_o2_bce_run_pass_with(
      names,
      tops,
      mode,
      funs,
      globs,
      ftypes,
      stypes,
      finfo,
      mres_tbl,
      tbl
    );
    const auto dirty = xa_o2_bce_changed_names(names, tbl, ntbl, nullptr);
    if (al_is_null(dirty)) {
      return ntbl;
    } else {
      return xa_o2_bce_fixpt_dirty_with(
        names,
        dirty,
        mode,
        (round + int64_t{1}),
        funs,
        globs,
        ftypes,
        stypes,
        finfo,
        mres_tbl,
        ntbl
      );
    }
  }
}

/// Extracts parameter names whose finalized BCE `ge0` flag remained `1`.
[[nodiscard]] AlVal xa_o2_bce_collect_ge0(auto pnames, auto flags, auto acc) {
  if (al_is_null(pnames) || al_is_null(flags)) {
    return al_reverse(acc);
  } else {
    return xa_o2_bce_collect_ge0(
      al_tail(pnames),
      al_tail(flags),
      al_if(al_equal(al_head(flags), int64_t{1}), [&]() { return al_cons(al_head(pnames), acc); }, [&]() { return acc; })
    );
  }
}

/// Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs.
[[nodiscard]] AlVal xa_o2_bce_collect_lelen(auto pnames, auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto pr = al_head(pairs);
    return xa_o2_bce_collect_lelen(
      pnames,
      al_tail(pairs),
      al_cons(al_cons(al_nth(al_head(pr), pnames), al_nth(al_tail(pr), pnames)), acc)
    );
  }
}

/// Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`.
[[nodiscard]] AlVal xa_o2_bce_finalize(auto names, auto tbl, auto finfo, auto out) {
  if (al_is_null(names)) {
    return out;
  } else {
    const auto fn = al_head(names);
    const auto ent = xa_sb_get_val(fn, tbl);
    if (al_is_null(ent)) {
      return xa_o2_bce_finalize(al_tail(names), tbl, finfo, out);
    } else if (al_truthy(al_nth(int64_t{0}, ent)) || al_is_null(al_nth(int64_t{1}, ent))) {
      return xa_o2_bce_finalize(al_tail(names), tbl, finfo, out);
    } else {
      const auto pnames = al_nth(int64_t{0}, xa_sb_get_val(fn, finfo));
      const auto ge0s = xa_o2_bce_collect_ge0(pnames, al_nth(int64_t{3}, ent), nullptr);
      const auto lelens = xa_o2_bce_collect_lelen(pnames, al_nth(int64_t{2}, ent), nullptr);
      const auto eqls = xa_o2_bce_collect_eql(pnames, al_nth(int64_t{4}, ent), nullptr);
      const auto lenks = xa_o2_bce_collect_lenk(pnames, al_nth(int64_t{5}, ent), nullptr);
      if (al_is_null(ge0s) && al_is_null(lelens) && al_is_null(eqls) && al_is_null(lenks)) {
        return xa_o2_bce_finalize(al_tail(names), tbl, finfo, out);
      } else {
        return xa_o2_bce_finalize(
          al_tail(names),
          tbl,
          finfo,
          xa_sb_put(fn, al_list(ge0s, lelens, eqls, lenks), out)
        );
      }
    }
  }
}

/// Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`.
[[nodiscard]] AlVal xa_o2_compute_bcetbl_with(auto mod, auto hasexps, auto expset, auto mres_tbl) {
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto globs = xa_cmod_xcmglobs(mod);
  const auto tt = xa_cmod_typtbl(mod);
  const auto ftypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto sr = xa_o2_bce_init_cands_with(
    names,
    mod,
    hasexps,
    expset,
    xa_cmod_trace_fn(mod),
    funs,
    ftypes,
    mres_tbl,
    nullptr,
    nullptr
  );
  const auto finfo = al_head(sr);
  const auto tbl0 = al_tail(sr);
  if (al_is_null(tbl0)) {
    return nullptr;
  } else {
    const auto tops = xa_cmod_xcmtops(mod);
    const auto tbl1 = xa_o2_bce_fixpt_with(
      names,
      tops,
      al_sym("both"),
      int64_t{0},
      funs,
      globs,
      ftypes,
      stypes,
      finfo,
      mres_tbl,
      tbl0
    );
    if (al_is_null(tbl1)) {
      return nullptr;
    } else {
      return xa_o2_bce_finalize(names, tbl1, finfo, nullptr);
    }
  }
}

/// Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
/// simultaneously while reusing `fseed` and cached `mres-tbl`.
[[nodiscard]] AlVal xa_o2_fbip_seed_all(auto names, auto mod, auto funs, auto hasexps, auto expset, auto fseed, auto do_c, auto do_r, auto mres_tbl, auto c0, auto v0, auto m0, auto r0) {
  if (al_is_null(names)) {
    return al_list(c0, v0, m0, r0);
  } else {
    const auto fn = al_head(names);
    if (al_is_null(xa_fp_can_seed_p(fn, mod, hasexps, expset))) {
      return xa_o2_fbip_seed_all(
        al_tail(names),
        mod,
        funs,
        hasexps,
        expset,
        fseed,
        do_c,
        do_r,
        mres_tbl,
        c0,
        v0,
        m0,
        r0
      );
    } else {
      const auto frec = xa_sb_get_val(fn, funs);
      const auto arity = al_nth(int64_t{1}, frec);
      if (al_equal(arity, int64_t{0})) {
        return xa_o2_fbip_seed_all(
          al_tail(names),
          mod,
          funs,
          hasexps,
          expset,
          fseed,
          do_c,
          do_r,
          mres_tbl,
          c0,
          v0,
          m0,
          r0
        );
      } else {
        const auto params = al_nth(int64_t{2}, frec);
        const auto body = al_nth(int64_t{3}, frec);
        const auto mask = xa_o2_fbip_body_mask_loop(body, fn, int64_t{0});
        const auto need_c = al_and(do_c, [&]() -> AlVal { return ((mask & int64_t{3}) == int64_t{3}); });
        const auto need_v = ((mask & int64_t{5}) == int64_t{5});
        const auto need_m = ((mask & int64_t{9}) == int64_t{9});
        const auto need_r = al_and(do_r, [&]() -> AlVal { return (!((mask & int64_t{16}) == int64_t{0})); });
        if (al_is_null(al_or(
          need_c,
          [&]() -> AlVal {
            return al_or(need_v, [&]() -> AlVal { return al_or(need_m, [&]() -> AlVal { return need_r; }); });
          }
        ))) {
          return xa_o2_fbip_seed_all(
            al_tail(names),
            mod,
            funs,
            hasexps,
            expset,
            fseed,
            do_c,
            do_r,
            mres_tbl,
            c0,
            v0,
            m0,
            r0
          );
        } else {
          const auto mhit = xa_sb_get_val(fn, mres_tbl);
          const auto mres = al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); });
          const auto cset = al_nth(int64_t{1}, mres);
          const auto mset = al_nth(int64_t{2}, mres);
          const auto nc = [&]() -> AlVal {
            if (al_truthy(need_c)) {
              const auto bs = xa_o2_bshad_loop(body, xa_o2_bshad_names(params, fseed));
              const auto fres = xa_o2_lin_init_flags(
                fn,
                arity,
                params,
                int64_t{0},
                params,
                body,
                mset,
                cset,
                nullptr,
                nullptr,
                bs
              );
              if (al_is_null(fres)) {
                return c0;
              } else {
                return xa_sb_put(fn, al_list(int64_t{0}, int64_t{0}, al_tail(fres)), c0);
              }
            } else {
              return c0;
            }
          }();
          const auto nv = [&]() -> AlVal {
            if (al_truthy(need_v)) {
              const auto fres = xa_o2_vlin_init_flags(
                fn,
                arity,
                params,
                int64_t{0},
                params,
                body,
                mset,
                cset,
                nullptr,
                funs,
                nullptr
              );
              if (al_is_null(fres)) {
                return v0;
              } else {
                return xa_sb_put(fn, al_list(int64_t{0}, int64_t{0}, al_tail(fres)), v0);
              }
            } else {
              return v0;
            }
          }();
          const auto bmset = al_if((al_truthy(need_m) || al_truthy(need_r)), [&]() { return xa_o2_borrow_mset(fn, params, mod, mset); }, [&]() { return mset; });
          const auto nm = [&]() -> AlVal {
            if (al_truthy(need_m)) {
              const auto fres = xa_o2_mlin_init_flags(
                fn,
                arity,
                params,
                int64_t{0},
                params,
                body,
                bmset,
                cset,
                nullptr,
                funs,
                nullptr
              );
              if (al_is_null(fres)) {
                return m0;
              } else {
                return xa_sb_put(fn, al_list(int64_t{0}, int64_t{0}, al_tail(fres)), m0);
              }
            } else {
              return m0;
            }
          }();
          const auto nr = [&]() -> AlVal {
            if (al_truthy(need_r)) {
              const auto fres = xa_o2_rlin_init_flags(
                fn,
                arity,
                params,
                int64_t{0},
                params,
                body,
                bmset,
                cset,
                nullptr,
                nullptr
              );
              if (al_is_null(fres)) {
                return r0;
              } else {
                return xa_sb_put(fn, al_list(int64_t{0}, int64_t{0}, al_tail(fres)), r0);
              }
            } else {
              return r0;
            }
          }();
          return xa_o2_fbip_seed_all(
            al_tail(names),
            mod,
            funs,
            hasexps,
            expset,
            fseed,
            do_c,
            do_r,
            mres_tbl,
            nc,
            nv,
            nm,
            nr
          );
        }
      }
    }
  }
}

/// Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering.
[[nodiscard]] AlVal xa_o2_fbip_union_cands(auto names, auto ccand, auto vcand, auto mcand, auto rcand, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    if ((al_truthy(ccand) && al_truthy(xa_sb_has_p(fn, ccand))) ||
      (al_truthy(vcand) && al_truthy(xa_sb_has_p(fn, vcand))) ||
      (al_truthy(mcand) && al_truthy(xa_sb_has_p(fn, mcand))) ||
      (al_truthy(rcand) && al_truthy(xa_sb_has_p(fn, rcand)))) {
      return xa_o2_fbip_union_cands(
        al_tail(names),
        ccand,
        vcand,
        mcand,
        rcand,
        xa_sb_put(fn, true, acc)
      );
    } else {
      return xa_o2_fbip_union_cands(al_tail(names), ccand, vcand, mcand, rcand, acc);
    }
  }
}

/// Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans.
[[nodiscard]] AlVal xa_o2_fbip_filter_callers(auto names, auto funs, auto union_tbl, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto body = al_if(al_is_null(frec), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, frec); });
    if ((!al_is_null(body)) && al_truthy(xa_o2_body_mentions_tbl_loop(body, union_tbl))) {
      return xa_o2_fbip_filter_callers(al_tail(names), funs, union_tbl, al_cons(fn, acc));
    } else {
      return xa_o2_fbip_filter_callers(al_tail(names), funs, union_tbl, acc);
    }
  }
}

/// FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
/// precomputed `fseed`/`mres-tbl`.
[[nodiscard]] AlVal xa_o2_lintbl_fbip(auto mod, auto names, auto funs, auto tops, auto hasexps, auto expset, auto fseed, auto mres_tbl) {
  const auto do_c = al_is_null(xa_o2_lin_ops_shadowed_p(funs));
  const auto do_r = al_is_null(xa_o2_rlin_ops_shadowed_p(funs));
  const auto seeds = xa_o2_fbip_seed_all(
    names,
    mod,
    funs,
    hasexps,
    expset,
    fseed,
    do_c,
    do_r,
    mres_tbl,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto ccand = al_nth(int64_t{0}, seeds);
  const auto vcand = al_nth(int64_t{1}, seeds);
  const auto mcand = al_nth(int64_t{2}, seeds);
  const auto rcand = al_nth(int64_t{3}, seeds);
  const auto n_active = al_fx_add((al_is_null(ccand) ? int64_t{0} : int64_t{1}), al_fx_add((al_is_null(vcand) ? int64_t{0} : int64_t{1}), al_fx_add((al_is_null(mcand) ? int64_t{0} : int64_t{1}), (al_is_null(rcand) ? int64_t{0} : int64_t{1}))));
  const auto scan_names = [&]() -> AlVal {
    if (n_active >= int64_t{2}) {
      return xa_o2_fbip_filter_callers(
        names,
        funs,
        xa_o2_fbip_union_cands(names, ccand, vcand, mcand, rcand, nullptr),
        nullptr
      );
    } else {
      return names;
    }
  }();
  const auto ctbl = [&]() -> AlVal {
    if (al_is_null(ccand)) {
      return nullptr;
    } else {
      const auto t1 = xa_o2_lin_scan_defuns(scan_names, mod, ccand);
      const auto t2 = al_if((al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, t1))), [&]() { return t1; }, [&]() { return xa_o2_lin_scan_loop(xa_push_exprs_with(nullptr, nullptr, tops), "", mod, t1); });
      return xa_o2_lin_finalize(names, funs, t2, nullptr);
    }
  }();
  const auto vtbl = [&]() -> AlVal {
    if (al_is_null(vcand)) {
      return nullptr;
    } else {
      const auto t1 = xa_o2_vlin_scan_defuns(scan_names, mod, vcand);
      const auto t2 = al_if((al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, t1))), [&]() { return t1; }, [&]() { return xa_o2_vlin_scan_loop(xa_pure_push_items(tops, nullptr, nullptr, nullptr), "", mod, t1); });
      return xa_o2_lin_finalize(names, funs, t2, nullptr);
    }
  }();
  const auto mtbl = [&]() -> AlVal {
    if (al_is_null(mcand)) {
      return nullptr;
    } else {
      const auto t1 = xa_o2_mlin_scan_defuns(scan_names, mod, mcand);
      const auto t2 = al_if((al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, t1))), [&]() { return t1; }, [&]() { return xa_o2_mlin_scan_loop(xa_pure_push_items(tops, nullptr, nullptr, nullptr), "", mod, t1); });
      return xa_o2_lin_finalize(names, funs, t2, nullptr);
    }
  }();
  const auto rtbl = [&]() -> AlVal {
    if (al_is_null(rcand)) {
      return nullptr;
    } else {
      const auto t1 = xa_o2_rlin_scan_defuns(scan_names, mod, rcand);
      const auto t2 = al_if((al_is_null(tops) || al_is_null(xa_o2_body_mentions_tbl_loop(tops, t1))), [&]() { return t1; }, [&]() { return xa_o2_rlin_scan_loop(xa_pure_push_items(tops, nullptr, nullptr, nullptr), "", mod, t1); });
      return xa_o2_lin_finalize(names, funs, t2, nullptr);
    }
  }();
  return al_list(ctbl, vtbl, mtbl, rtbl);
}

/// `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
/// bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
[[nodiscard]] AlVal xa_o2_lintbl_task(auto task) {
  const auto tag = al_head(task);
  const auto a = al_tail(task);
  if (al_eq(tag, al_sym("fbip"))) {
    return xa_o2_lintbl_fbip(
      al_nth(int64_t{0}, a),
      al_nth(int64_t{1}, a),
      al_nth(int64_t{2}, a),
      al_nth(int64_t{3}, a),
      al_nth(int64_t{4}, a),
      al_nth(int64_t{5}, a),
      al_nth(int64_t{6}, a),
      al_nth(int64_t{7}, a)
    );
  } else if (al_eq(tag, al_sym("na"))) {
    return xa_o2_compute_noalloc_with(
      al_nth(int64_t{0}, a),
      al_nth(int64_t{1}, a),
      al_nth(int64_t{2}, a)
    );
  } else if (al_eq(tag, al_sym("tt"))) {
    return xa_o2_compute_totaltbl_with(al_nth(int64_t{0}, a), al_nth(int64_t{1}, a));
  } else if (al_eq(tag, al_sym("bce"))) {
    return xa_o2_compute_bcetbl_with(
      al_nth(int64_t{0}, a),
      al_nth(int64_t{1}, a),
      al_nth(int64_t{2}, a),
      al_nth(int64_t{3}, a)
    );
  } else {
    return nullptr;
  }
}

/// Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
/// using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
/// `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
/// modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
[[nodiscard]] AlVal xa_o2_compute_lintbl_mres(auto mod, auto reuse, auto noalloc0, auto totaltbl0, auto fseed, auto hasraw, auto mres_tbl) {
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto tops = xa_cmod_xcmtops(mod);
  const auto exps = xa_cmod_xcmexports(mod);
  const auto hasexps = al_is_null(al_is_null(exps));
  const auto expset = xa_str_list_to_avl(exps, nullptr);
  const auto par_p = (al_is_null(xa_cmod_sandbox_p(mod)) && (xa_list_len(names) >= int64_t{32}));
  const auto rv = [&]() -> AlVal {
    if (al_truthy(par_p)) {
      return al_pmap(xa_o2_lintbl_task, std::vector<AlVal>{
        al_list(al_sym("fbip"), mod, names, funs, tops, hasexps, expset, fseed, mres_tbl),
        al_if(al_truthy(reuse), [&]() { return al_list(al_sym("nop")); }, [&]() { return al_list(al_sym("na"), mod, hasraw, mres_tbl); }),
        al_if(al_truthy(reuse), [&]() { return al_list(al_sym("nop")); }, [&]() { return al_list(al_sym("tt"), mod, mres_tbl); }),
        al_list(al_sym("bce"), mod, hasexps, expset, mres_tbl),
      });
    } else {
      return nullptr;
    }
  }();
  const auto fb = al_if(al_truthy(par_p), [&]() { return al_at_c<0>(rv); }, [&]() { return xa_o2_lintbl_fbip(mod, names, funs, tops, hasexps, expset, fseed, mres_tbl); });
  const auto ctbl = al_nth(int64_t{0}, fb);
  const auto vtbl = al_nth(int64_t{1}, fb);
  const auto mtbl = al_nth(int64_t{2}, fb);
  const auto rtbl = al_nth(int64_t{3}, fb);
  const auto noalloc = [&]() -> AlVal {
    if (al_truthy(reuse)) {
      return noalloc0;
    } else if (al_truthy(par_p)) {
      return al_at_c<1>(rv);
    } else {
      return xa_o2_compute_noalloc_with(mod, hasraw, mres_tbl);
    }
  }();
  const auto totaltbl = [&]() -> AlVal {
    if (al_truthy(reuse)) {
      return totaltbl0;
    } else if (al_truthy(par_p)) {
      return al_at_c<2>(rv);
    } else {
      return xa_o2_compute_totaltbl_with(mod, mres_tbl);
    }
  }();
  const auto bcetbl = al_if(al_truthy(par_p), [&]() { return al_at_c<3>(rv); }, [&]() { return xa_o2_compute_bcetbl_with(mod, hasexps, expset, mres_tbl); });
  if (al_is_null(ctbl) &&
    al_is_null(vtbl) &&
    al_is_null(mtbl) &&
    al_is_null(rtbl) &&
    al_is_null(noalloc) &&
    al_is_null(totaltbl) &&
    al_is_null(bcetbl)) {
    return nullptr;
  } else {
    return al_list(ctbl, vtbl, mtbl, rtbl, noalloc, totaltbl, bcetbl);
  }
}

/// Push all elements of a vector onto the depth-check worklist at depth `d`.
[[nodiscard]] AlVal xa_ast_depth_push_vec(auto v, auto i, auto d, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xa_ast_depth_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      d,
      al_cons(al_cons(al_at(v, i), d), stk)
    );
  }
}

/// Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
/// pushing nested pair/vector elements at depth `d + 1` onto `stk`.
[[nodiscard]] AlVal xa_ast_depth_scan_list(auto xs, auto d, auto lim, auto stk) {
  if (al_is_pair(xs)) {
    const auto hd = al_head(xs);
    if (al_is_pair(hd) || al_is_vec(hd)) {
      if (d >= lim) {
        return true;
      } else {
        return xa_ast_depth_scan_list(
          al_tail(xs),
          d,
          lim,
          al_cons(al_cons(hd, al_fx_add(d, int64_t{1})), stk)
        );
      }
    } else {
      return xa_ast_depth_scan_list(al_tail(xs), d, lim, stk);
    }
  } else if (al_is_vec(xs)) {
    if (d >= lim) {
      return true;
    } else {
      return xa_ast_depth_loop(al_cons(al_cons(xs, al_fx_add(d, int64_t{1})), stk), lim);
    }
  } else {
    return xa_ast_depth_loop(stk, lim);
  }
}

/// Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth.
[[nodiscard]] AlVal xa_ast_depth_loop(auto stk, auto lim) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto x = al_head(it);
    const auto d = al_tail(it);
    if (d > lim) {
      return true;
    } else if (al_is_pair(x)) {
      return xa_ast_depth_scan_list(x, d, lim, rem);
    } else if (al_is_vec(x)) {
      if (d >= lim) {
        return true;
      } else {
        return xa_ast_depth_loop(
          xa_ast_depth_push_vec(
            x,
            al_fx_sub(al_len(x), int64_t{1}),
            al_fx_add(d, int64_t{1}),
            rem
          ),
          lim
        );
      }
    } else {
      return xa_ast_depth_loop(rem, lim);
    }
  }
}

/// Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding).
[[nodiscard]] AlVal xa_ast_exceeds_depth_p(auto x, auto lim) {
  if (al_is_pair(x) || al_is_vec(x)) {
    return xa_ast_depth_loop(al_list(al_cons(x, int64_t{0})), lim);
  } else {
    return nullptr;
  }
}

/// Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap.
[[nodiscard]] AlVal xa_ast_equal_step(auto a, auto b, auto stk) {
  if (al_eq(a, b)) {
    if (al_is_f64(a)) {
      if (al_equal(a, b)) {
        if (al_is_null(stk)) {
          return true;
        } else {
          return xa_ast_equal_step(al_head(al_head(stk)), al_tail(al_head(stk)), al_tail(stk));
        }
      } else {
        return nullptr;
      }
    } else if (al_is_null(stk)) {
      return true;
    } else {
      return xa_ast_equal_step(al_head(al_head(stk)), al_tail(al_head(stk)), al_tail(stk));
    }
  } else if (al_is_pair(a) && al_is_pair(b)) {
    const auto ha = al_head(a);
    const auto hb = al_head(b);
    const auto ta = al_tail(a);
    const auto tb = al_tail(b);
    if (al_eq(ha, hb)) {
      if (al_is_f64(ha)) {
        if (al_equal(ha, hb)) {
          return xa_ast_equal_step(ta, tb, stk);
        } else {
          return nullptr;
        }
      } else {
        return xa_ast_equal_step(ta, tb, stk);
      }
    } else if ((al_is_pair(ha) && al_is_pair(hb)) || (al_is_vec(ha) && al_is_vec(hb))) {
      if (al_is_null(ta) && al_is_null(tb)) {
        return xa_ast_equal_step(ha, hb, stk);
      } else {
        return xa_ast_equal_step(ha, hb, al_cons(al_cons(ta, tb), stk));
      }
    } else if (al_is_pair(ha) || al_is_pair(hb) || al_is_vec(ha) || al_is_vec(hb)) {
      return nullptr;
    } else if (al_equal(ha, hb)) {
      return xa_ast_equal_step(ta, tb, stk);
    } else {
      return nullptr;
    }
  } else if (al_is_vec(a) && al_is_vec(b)) {
    const auto na = al_len(a);
    if (!(na == al_len(b))) {
      return nullptr;
    } else {
      const auto nstk = xa_std_push_elems(a, b, al_fx_sub(na, int64_t{1}), stk);
      if (al_is_null(nstk)) {
        return true;
      } else {
        return xa_ast_equal_step(al_head(al_head(nstk)), al_tail(al_head(nstk)), al_tail(nstk));
      }
    }
  } else if (al_is_pair(a) || al_is_pair(b) || al_is_vec(a) || al_is_vec(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    if (al_is_null(stk)) {
      return true;
    } else {
      return xa_ast_equal_step(al_head(al_head(stk)), al_tail(al_head(stk)), al_tail(stk));
    }
  } else {
    return nullptr;
  }
}

/// Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap.
[[nodiscard]] AlVal xa_ast_equal_p(auto a, auto b) {
  return xa_ast_equal_step(a, b, nullptr);
}

/// Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
/// so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
[[nodiscard]] AlVal xa_o2_rw_keep_frec_p(auto frec) {
  const auto body = al_nth(int64_t{3}, frec);
  if (al_is_null(body) || (!al_is_null(al_tail(body)))) {
    return nullptr;
  } else {
    const auto b0 = al_head(body);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_sym(al_head(b0)))) {
      return nullptr;
    } else {
      const auto bh = al_str(al_head(b0));
      const auto arity = al_nth(int64_t{1}, frec);
      const auto params = al_nth(int64_t{2}, frec);
      if (al_equal(bh, "vec") ||
        al_equal(bh, "__xa_raw_f64_struct") ||
        al_equal(bh, "__xa_raw_i64_struct") ||
        al_equal(bh, "vec-ref") ||
        al_equal(bh, "__xa_raw_f64_ref") ||
        al_equal(bh, "__xa_raw_i64_ref")) {
        return al_is_null(xa_ast_exceeds_depth_p(body, int64_t{200}));
      } else if (al_equal(arity, int64_t{1}) &&
        al_is_pair(params) &&
        al_is_sym(al_head(params)) &&
        (al_truthy(xa_o2_adt_acc_body_p(b0, al_str(al_head(params)), nullptr)) ||
          al_truthy(xa_o2_pred_body_p(b0, al_str(al_head(params)), nullptr)))) {
        return al_is_null(xa_ast_exceeds_depth_p(body, int64_t{200}));
      } else {
        return nullptr;
      }
    }
  }
}

/// Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
/// stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
[[nodiscard]] AlVal xa_o2_rw_build_stubs(auto names, auto funs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec)) {
      return xa_o2_rw_build_stubs(al_tail(names), funs, acc);
    } else {
      const auto stub = [&]() -> AlVal {
        if (al_truthy(xa_o2_rw_keep_frec_p(frec))) {
          return frec;
        } else {
          return al_list(
            al_head(frec),
            al_nth(int64_t{1}, frec),
            nullptr,
            al_if(al_is_null(al_nth(int64_t{3}, frec)), [&]() { return nullptr; }, [&]() { return al_list(int64_t{0}); })
          );
        }
      }();
      return xa_o2_rw_build_stubs(al_tail(names), funs, xa_sb_put(fn, stub, acc));
    }
  }
}

/// Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies.
[[nodiscard]] AlVal xa_o2_precompute_noalloc_retcnts(auto names, auto noalloc0, auto funs, auto globs, auto retcnts) {
  if (al_is_null(names)) {
    return retcnts;
  } else {
    const auto fn = al_head(names);
    if (al_truthy(xa_sb_has_p(fn, noalloc0)) && al_is_null(xa_sb_get_val(fn, retcnts))) {
      const auto v = (al_truthy(xa_o2_function_single_ret_p(fn, funs, globs, retcnts)) ? int64_t{1} : int64_t{2});
      return xa_o2_precompute_noalloc_retcnts(
        al_tail(names),
        noalloc0,
        funs,
        globs,
        xa_sb_put(fn, v, retcnts)
      );
    } else {
      return xa_o2_precompute_noalloc_retcnts(al_tail(names), noalloc0, funs, globs, retcnts);
    }
  }
}

/// Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback.
[[nodiscard]] AlVal xa_o2_rw_collect_items(auto names, auto funs, auto mres_tbl, auto safe, auto deep) {
  if (al_is_null(names)) {
    return al_cons(al_reverse(safe), al_reverse(deep));
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto body = al_if(al_is_null(frec), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, frec); });
    if (al_is_null(frec) || al_is_null(body)) {
      return xa_o2_rw_collect_items(al_tail(names), funs, mres_tbl, safe, deep);
    } else if (al_truthy(xa_ast_exceeds_depth_p(body, int64_t{200}))) {
      return xa_o2_rw_collect_items(al_tail(names), funs, mres_tbl, safe, al_cons(fn, deep));
    } else {
      return xa_o2_rw_collect_items(
        al_tail(names),
        funs,
        mres_tbl,
        al_cons(al_list(fn, frec, xa_sb_get_val(fn, mres_tbl)), safe),
        deep
      );
    }
  }
}

/// Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
/// updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
[[nodiscard]] AlVal xa_o2_rw_chunk_loop(auto items, auto stubs, auto globs, auto fseed, auto tfn, auto typtbl, auto totaltbl0, auto noalloc0, auto fncaps, auto hasraw, auto retcnts, auto utbl, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto fn = al_nth(int64_t{0}, it);
    const auto frec = al_nth(int64_t{1}, it);
    const auto mhit = al_nth(int64_t{2}, it);
    const auto params = al_nth(int64_t{2}, frec);
    const auto body = al_nth(int64_t{3}, frec);
    const auto ft0 = al_if(al_is_null(typtbl), [&]() { return nullptr; }, [&]() { return al_head(typtbl); });
    const auto fhit = xa_sb_get_val(fn, ft0);
    const auto ptypes = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return al_head(fhit); });
    const auto mset = al_nth(int64_t{2}, al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); }));
    const auto allowbig = xa_o2_raw_i64_ctor_body_p(fn, body, typtbl);
    const auto tenv0 = xa_typ_env_bind_params(params, ptypes, nullptr);
    const auto sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, nullptr);
    const auto ctxinfo = al_list(
      fn,
      stubs,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      globs,
      hasraw,
      retcnts,
      xa_o2_fn_uniq_names(fn, params, body, utbl)
    );
    const auto pseed = xa_o2_bshad_names(params, xa_sym_set_add_list(params, fseed));
    const auto rw = xa_o2_rw_fixpt_pseed(
      body,
      pseed,
      stubs,
      mset,
      globs,
      ctxinfo,
      tenv0,
      sfenv0,
      int64_t{0},
      nullptr
    );
    const auto nbody = al_head(rw);
    const auto fchg = al_tail(rw);
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(fchg)) {
        if (al_truthy(xa_ast_exceeds_depth_p(nbody, int64_t{200}))) {
          return al_cons(al_cons(al_sym("deep"), fn), acc);
        } else {
          const auto nfrec = al_list(al_nth(int64_t{0}, frec), al_nth(int64_t{1}, frec), params, nbody);
          const auto nmres = xa_analyze_fn_body_with(params, nbody);
          return al_cons(al_list(fn, nfrec, nmres), acc);
        }
      } else {
        return acc;
      }
    }();
    return xa_o2_rw_chunk_loop(
      al_tail(items),
      stubs,
      globs,
      fseed,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      hasraw,
      retcnts,
      utbl,
      nacc
    );
  }
}

/// `pmap-vec` worker entry rewriting one slice of functions under `-O2`.
[[nodiscard]] AlVal xa_o2_rw_chunk_worker(auto task) {
  return xa_o2_rw_chunk_loop(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    al_nth(int64_t{3}, task),
    al_nth(int64_t{4}, task),
    al_nth(int64_t{5}, task),
    al_nth(int64_t{6}, task),
    al_nth(int64_t{7}, task),
    al_nth(int64_t{8}, task),
    al_nth(int64_t{9}, task),
    al_nth(int64_t{10}, task),
    al_nth(int64_t{11}, task),
    nullptr
  );
}

/// Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting.
[[nodiscard]] AlVal xa_o2_split_names_loop(auto names, auto remk, auto q, auto r, auto acc) {
  if (remk <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto sz = al_fx_add(q, ((r > int64_t{0}) ? int64_t{1} : int64_t{0}));
    const auto sp = xa_be_a64_par_take_drop(names, sz, nullptr);
    return xa_o2_split_names_loop(
      al_tail(sp),
      al_fx_sub(remk, int64_t{1}),
      q,
      al_if((r > int64_t{0}), [&]() { return al_fx_sub(r, int64_t{1}); }, [&]() { return int64_t{0}; }),
      al_cons(al_head(sp), acc)
    );
  }
}

/// Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`.
[[nodiscard]] AlVal xa_o2_mk_rw_tasks_loop(auto chunks, auto stubs, auto globs, auto fseed, auto tfn, auto typtbl, auto totaltbl0, auto noalloc0, auto fncaps, auto hasraw, auto retcnts, auto utbl, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_o2_mk_rw_tasks_loop(
      al_tail(chunks),
      stubs,
      globs,
      fseed,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      hasraw,
      retcnts,
      utbl,
      al_cons(al_list(
        al_head(chunks),
        stubs,
        globs,
        fseed,
        tfn,
        typtbl,
        totaltbl0,
        noalloc0,
        fncaps,
        hasraw,
        retcnts,
        utbl
      ), acc)
    );
  }
}

/// Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback.
[[nodiscard]] AlVal xa_o2_apply_rw_updates_mres(auto upds, auto funs, auto mres, auto chg, auto deep) {
  if (al_is_null(upds)) {
    return al_list(funs, chg, deep, mres);
  } else {
    const auto u = al_head(upds);
    if (al_eq(al_head(u), al_sym("deep"))) {
      return xa_o2_apply_rw_updates_mres(al_tail(upds), funs, mres, true, al_cons(al_tail(u), deep));
    } else {
      const auto fn = al_nth(int64_t{0}, u);
      const auto nfrec = al_nth(int64_t{1}, u);
      const auto wmr = al_nth(int64_t{2}, u);
      const auto nmres = al_if(al_is_null(mres), [&]() { return nullptr; }, [&]() { return xa_sb_put(fn, wmr, mres); });
      return xa_o2_apply_rw_updates_mres(
        al_tail(upds),
        xa_sb_put(fn, nfrec, funs),
        nmres,
        true,
        deep
      );
    }
  }
}

/// Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order.
[[nodiscard]] AlVal xa_o2_merge_rw_vec_mres(auto res_vec, auto idx, auto n, auto funs, auto mres, auto chg, auto deep) {
  if (idx >= n) {
    return al_list(funs, chg, al_reverse(deep), mres);
  } else {
    const auto pr = xa_o2_apply_rw_updates_mres(al_at(res_vec, idx), funs, mres, chg, deep);
    return xa_o2_merge_rw_vec_mres(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      al_nth(int64_t{0}, pr),
      al_nth(int64_t{3}, pr),
      al_nth(int64_t{1}, pr),
      al_nth(int64_t{2}, pr)
    );
  }
}

/// Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
/// for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
/// The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
/// generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
[[nodiscard]] AlVal xa_o2_rw_defuns_par_mres(auto names, auto funs, auto globs, auto fseed, auto tfn, auto typtbl, auto totaltbl0, auto noalloc0, auto fncaps, auto hasraw, auto retcnts, auto mres_tbl, auto sb, auto utbl) {
  const auto n = xa_list_len(names);
  if (al_is_null(sb) && (n >= int64_t{160})) {
    const auto pr = xa_o2_rw_collect_items(names, funs, mres_tbl, nullptr, nullptr);
    const auto safe = al_head(pr);
    const auto deep0 = al_tail(pr);
    const auto ns = xa_list_len(safe);
    if (ns < int64_t{80}) {
      return xa_o2_rw_defuns_loop_mres(
        names,
        funs,
        globs,
        fseed,
        tfn,
        typtbl,
        totaltbl0,
        noalloc0,
        fncaps,
        hasraw,
        retcnts,
        mres_tbl,
        nullptr,
        utbl
      );
    } else {
      const auto stubs = xa_o2_rw_build_stubs(names, funs, nullptr);
      const auto retcnts1 = al_if(al_is_null(noalloc0), [&]() { return retcnts; }, [&]() { return xa_o2_precompute_noalloc_retcnts(names, noalloc0, funs, globs, retcnts); });
      const auto nw = [&]() -> AlVal {
        if (ns >= int64_t{640}) {
          return int64_t{16};
        } else if (ns >= int64_t{320}) {
          return int64_t{8};
        } else {
          return int64_t{4};
        }
      }();
      const auto chunks = xa_o2_split_names_loop(safe, nw, al_fx_div(ns, nw), al_mod(ns, nw), nullptr);
      const auto tasks = xa_o2_mk_rw_tasks_loop(
        chunks,
        stubs,
        globs,
        fseed,
        tfn,
        typtbl,
        totaltbl0,
        noalloc0,
        fncaps,
        hasraw,
        retcnts1,
        utbl,
        nullptr
      );
      const auto res_vec = al_pmap(xa_o2_rw_chunk_worker, tasks);
      const auto mr = xa_o2_merge_rw_vec_mres(
        res_vec,
        int64_t{0},
        al_len(res_vec),
        funs,
        mres_tbl,
        nullptr,
        nullptr
      );
      const auto funs1 = al_nth(int64_t{0}, mr);
      const auto chg1 = al_nth(int64_t{1}, mr);
      const auto deep = xa_append_fast(deep0, al_nth(int64_t{2}, mr));
      const auto mres1 = al_nth(int64_t{3}, mr);
      if (al_is_null(deep)) {
        return al_list(funs1, chg1, mres1);
      } else {
        return xa_o2_rw_defuns_loop_mres(
          deep,
          funs1,
          globs,
          fseed,
          tfn,
          typtbl,
          totaltbl0,
          noalloc0,
          fncaps,
          hasraw,
          retcnts1,
          mres1,
          chg1,
          utbl
        );
      }
    }
  } else {
    return xa_o2_rw_defuns_loop_mres(
      names,
      funs,
      globs,
      fseed,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      hasraw,
      retcnts,
      mres_tbl,
      nullptr,
      utbl
    );
  }
}

/// Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
/// table and order untouched), optionally skipping redundant generic pre-check when callers already ran
/// `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
[[nodiscard]] AlVal xa_o2_transform_mod_mres_opts(auto mod0, auto mres0, auto skip_gchk) {
  const auto tt0 = xa_cmod_typtbl(mod0);
  const auto st0 = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod0)))));
  const auto hasgen0 = al_or(
    xa_cmod_strict_types_p(mod0),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(st0)),
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p(" ?has_gen", st0),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  xa_sb_has_p(" ?has_ho_strong", st0),
                  [&]() -> AlVal {
                    return ((!al_truthy(xa_typ_table_empty_p(tt0))) || al_is_null(xa_cmod_sandbox_p(mod0)));
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_sb_has_p(" ?has_ho", st0),
                    [&]() -> AlVal {
                      return (!al_truthy(xa_typ_table_empty_p(tt0)));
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
  [[maybe_unused]] const auto _gchk = [&]() -> AlVal {
    if (al_is_null(skip_gchk) &&
      al_is_null(notc) &&
      al_truthy(hasgen0) &&
      al_is_null(xa_sb_has_p(" ?o2_transformed", st0))) {
      return xa_infer_types_mod_opts(xa_infer_fixparams_with(mod0, mres0), true, nullptr);
    } else {
      return nullptr;
    }
  }();
  const auto mod = xa_strip_let_ann_mod(mod0);
  const auto names = xa_cmod_xcmfunord(mod);
  const auto funs0 = xa_cmod_xcmfuns(mod);
  const auto sb = xa_cmod_sandbox_p(mod);
  const auto mr0 = [&]() -> AlVal {
    if ((!al_is_null(mres0)) &&
      (al_eq(mod, mod0) ||
        (al_eq(funs0, xa_cmod_xcmfuns(mod0)) && al_eq(names, xa_cmod_xcmfunord(mod0))))) {
      return mres0;
    } else {
      return xa_o2_mres_build(names, funs0, nullptr);
    }
  }();
  const auto fseed = xa_o2_bshad_fns(names, nullptr);
  const auto totaltbl0 = xa_o2_compute_totaltbl_with(mod, mr0);
  const auto rw_total = [&]() -> AlVal {
    if (al_truthy(notc)) {
      const auto tt = xa_cmod_typtbl(mod);
      return xa_o2_total_guard_free(
        names,
        totaltbl0,
        al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); }),
        nullptr
      );
    } else {
      return totaltbl0;
    }
  }();
  const auto hasraw = xa_o2_mod_has_raw_struct_p(mod);
  const auto sr0 = xa_o2_noalloc_seed_with(names, funs0, hasraw, mr0, nullptr, nullptr);
  const auto noalloc0 = xa_o2_noalloc_fixpt(al_tail(sr0), funs0, al_head(sr0), hasraw);
  const auto rwr = xa_o2_rw_defuns_par_mres(
    names,
    funs0,
    xa_cmod_xcmglobs(mod),
    fseed,
    xa_cmod_trace_fn(mod),
    al_if(al_truthy(notc), [&]() { return nullptr; }, [&]() { return xa_cmod_typtbl(mod); }),
    rw_total,
    noalloc0,
    xa_cmod_fncaps(mod),
    hasraw,
    xa_nth_safe(int64_t{5}, xa_cmod_cflags(mod)),
    mr0,
    sb,
    xa_cmod_utbl(mod)
  );
  const auto nfuns = al_nth(int64_t{0}, rwr);
  const auto rwchg = al_nth(int64_t{1}, rwr);
  const auto mres1 = al_nth(int64_t{2}, rwr);
  const auto v = al_tail(al_tail(al_tail(mod)));
  const auto mod1a = al_if(al_truthy(rwchg), [&]() { return xa_cmod_with_v(mod, al_put(v, int64_t{0}, nfuns)); }, [&]() { return mod; });
  const auto tt1 = xa_cmod_typtbl(mod1a);
  const auto st1 = al_if(al_is_null(tt1), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt1)); });
  const auto mod1 = [&]() -> AlVal {
    if ((!al_is_null(st1)) && al_truthy(hasgen0)) {
      return xa_cmod_set_typtbl(
        mod1a,
        al_list(al_head(tt1), xa_sb_put(" ?o2_transformed", true, st1))
      );
    } else {
      return mod1a;
    }
  }();
  const auto lintbl = xa_o2_compute_lintbl_mres(
    mod1,
    al_is_null(rwchg),
    noalloc0,
    totaltbl0,
    fseed,
    hasraw,
    mres1
  );
  const auto mod2 = xa_cmod_set_lintbl(
    xa_cmod_set_o2(
      mod1,
      al_list(
        true,
        nullptr,
        xa_cmod_typtbl(mod1),
        xa_cmod_cflags(mod1),
        xa_cmod_retguard(mod1),
        xa_cmod_extra(mod1)
      )
    ),
    lintbl
  );
  return al_list(mod2, rwchg, mres1);
}

/// Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
/// borrow parameter, whose caller still owns the map).
[[nodiscard]] AlVal xa_o2_param_mlin_p(auto fname, auto pname, auto mod) {
  const auto mtbl = xa_lintbl_map(xa_cmod_lintbl(mod));
  if (al_is_null(mtbl)) {
    return nullptr;
  } else {
    const auto hit = xa_sb_get_val(fname, mtbl);
    return al_and(
      (!al_is_null(hit)),
      [&]() -> AlVal {
        return al_and(
          xa_str_in_list_p(pname, hit),
          [&]() -> AlVal {
            return al_is_null(xa_o2_param_borrow_p(fname, pname, mod));
          }
        );
      }
    );
  }
}

/// Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
/// borrow parameter).
[[nodiscard]] AlVal xa_o2_param_rlin_p(auto fname, auto pname, auto mod) {
  const auto rtbl = xa_lintbl_rev(xa_cmod_lintbl(mod));
  if (al_is_null(rtbl)) {
    return nullptr;
  } else {
    const auto hit = xa_sb_get_val(fname, rtbl);
    return al_and(
      (!al_is_null(hit)),
      [&]() -> AlVal {
        return al_and(
          xa_str_in_list_p(pname, hit),
          [&]() -> AlVal {
            return al_is_null(xa_o2_param_borrow_p(fname, pname, mod));
          }
        );
      }
    );
  }
}

/// True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
/// container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
[[nodiscard]] AlVal xa_o2_borrow_rawt_p(auto rawt) {
  const auto h = al_if(al_is_pair(rawt), [&]() { return al_head(rawt); }, [&]() { return rawt; });
  return al_and(
    al_is_sym(h),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(h)),
        [&]() -> AlVal {
          return xa_str_in(
            al_string_downcase(al_str(h)),
            "&vec",
            "&map",
            "&record",
            "&strbuf",
            "&i64-vec",
            "&f64-vec",
            "&f32-vec",
            "&i32-vec",
            "&u8-vec"
          );
        }
      );
    }
  );
}

/// Element `i` of a list, or nil past its end (or for a non-list).
[[nodiscard]] AlVal xa_o2_nth_or_nil(auto xs, auto i) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (i <= int64_t{0}) {
    return al_head(xs);
  } else {
    return xa_o2_nth_or_nil(al_tail(xs), (i - int64_t{1}));
  }
}

/// Index of the parameter named `pname` in `params` from `i`, or -1.
[[nodiscard]] AlVal xa_o2_param_index(auto params, auto pname, auto i) {
  if (al_is_null(al_is_pair(params))) {
    return int64_t{-1};
  } else if (al_equal(al_str(al_head(params)), pname)) {
    return i;
  } else {
    return xa_o2_param_index(al_tail(params), pname, (i + int64_t{1}));
  }
}

/// True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
/// its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
[[nodiscard]] AlVal xa_o2_param_borrow_p(auto fname, auto pname, auto mod) {
  const auto frec = xa_sb_get_val(fname, xa_cmod_xcmfuns(mod));
  const auto idx = al_if(al_is_pair(frec), [&]() { return xa_o2_param_index(al_nth(int64_t{2}, frec), pname, int64_t{0}); }, [&]() { return int64_t{-1}; });
  const auto uh = xa_uq_utbl_get(fname, xa_cmod_utbl(mod));
  const auto slot = al_if((al_is_pair(uh) && al_is_pair(al_tail(uh))), [&]() { return xa_o2_nth_or_nil(al_head(al_tail(uh)), idx); }, [&]() { return nullptr; });
  const auto tt = xa_cmod_typtbl(mod);
  const auto st = al_if(al_is_pair(tt), [&]() { return al_head(al_tail(tt)); }, [&]() { return nullptr; });
  const auto gf = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfn:", fname), st); });
  return al_and(
    (idx >= int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        (al_is_pair(slot) && al_eq(al_head(slot), al_sym("bor"))),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(gf),
            [&]() -> AlVal {
              return xa_o2_borrow_rawt_p(xa_o2_nth_or_nil(al_head(gf), idx));
            }
          );
        }
      );
    }
  );
}

/// `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
/// linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
[[nodiscard]] AlVal xa_o2_borrow_mset(auto fname, auto params, auto mod, auto mset) {
  if (al_is_null(al_is_pair(params))) {
    return mset;
  } else if (al_truthy(xa_o2_param_borrow_p(fname, al_str(al_head(params)), mod))) {
    return xa_o2_borrow_mset(
      fname,
      al_tail(params),
      mod,
      xa_avl_put(al_str(al_head(params)), true, mset)
    );
  } else {
    return xa_o2_borrow_mset(fname, al_tail(params), mod, mset);
  }
}

/// Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections.
[[nodiscard]] AlVal xa_o2_pre_cap_guard(auto hname, auto cspec) {
  if (al_is_null(cspec)) {
    return true;
  } else {
    const auto rc = xa_op_required_cap(hname);
    if ((!al_is_null(rc)) && al_is_null(xa_cap_allowed_p(rc, al_tail(cspec)))) {
      throw std::runtime_error(al_str(al_cat("Capability error in codegen: ", al_cat(hname, al_cat(" requires capability ", rc)))));
    } else {
      return true;
    }
  }
}

/// `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`).
[[nodiscard]] AlVal xa_o2_pre_call_cap_guard(auto hname, auto args, auto cspec) {
  if (al_is_null(cspec)) {
    return true;
  } else {
    const auto rc = xa_op_call_required_cap(hname, args);
    if ((!al_is_null(rc)) && al_is_null(xa_cap_allowed_p(rc, al_tail(cspec)))) {
      throw std::runtime_error(al_str(al_cat("Capability error in codegen: ", al_cat(hname, al_cat(" requires capability ", rc)))));
    } else {
      return true;
    }
  }
}

/// Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck.
[[nodiscard]] AlVal xa_o2_pre_let_bnds_ok_p(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_truthy(xa_asm_proper_list_p(b)) &&
      al_is_sym(al_head(b)) &&
      al_is_pair(al_tail(b)) &&
      al_is_null(al_tail(al_tail(b)))) {
      return xa_o2_pre_let_bnds_ok_p(al_tail(bnds));
    } else {
      return nullptr;
    }
  }
}

/// Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck.
[[nodiscard]] AlVal xa_o2_pre_push_letstar(auto bnds, auto body, auto lex, auto stk) {
  if (al_is_null(bnds)) {
    return xa_push_exprs_with(lex, stk, body);
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), lex), stk);
    return xa_o2_pre_push_letstar(
      al_tail(bnds),
      body,
      xa_avl_put(al_str(al_head(b)), true, lex),
      s1
    );
  }
}

/// Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`).
[[nodiscard]] AlVal xa_o2_pre_push_cond(auto cls, auto lex, auto funs, auto globs, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(xa_asm_proper_list_p(cl))) {
      throw std::runtime_error(al_str("Malformed cond clause"));
    } else {
      const auto tst = al_head(cl);
      const auto iscatch = al_or(
        (al_equal(tst, true) && al_is_null(xa_sb_has_p("t", lex))),
        [&]() -> AlVal {
          return al_and(
            (al_equal(tst, al_sym("else")) || al_equal(tst, al_sym("otherwise"))),
            [&]() -> AlVal {
              return xa_o2_tf_cond_kw_p(tst, lex, funs, globs);
            }
          );
        }
      );
      if (al_truthy(iscatch)) {
        return xa_push_exprs_with(lex, stk, al_tail(cl));
      } else {
        return xa_o2_pre_push_cond(al_tail(cls), lex, funs, globs, xa_push_exprs_with(lex, stk, cl));
      }
    }
  }
}

/// Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck.
[[nodiscard]] AlVal xa_o2_pre_push_case(auto cls, auto lex, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(xa_asm_proper_list_p(cl))) {
      throw std::runtime_error(al_str("Malformed case clause"));
    } else {
      const auto s1 = xa_push_exprs_with(lex, stk, al_tail(cl));
      if (al_truthy(xa_case_is_def_head_p(al_head(cl)))) {
        return s1;
      } else {
        return xa_o2_pre_push_case(al_tail(cls), lex, s1);
      }
    }
  }
}

/// Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities.
[[nodiscard]] AlVal xa_o2_pre_special_call_p(auto hn, auto argc) {
  return ((al_equal(hn, "xa-std-lparen") && al_equal(argc, int64_t{0})) ||
    (al_equal(hn, "xa-std-rparen") && al_equal(argc, int64_t{0})) ||
    (al_equal(hn, "__xa_plain_vec_p") && al_equal(argc, int64_t{1})) ||
    (al_equal(hn, "__xa_raw_f64_struct_p") && al_equal(argc, int64_t{3})) ||
    (al_equal(hn, "__xa_raw_i64_struct_p") && al_equal(argc, int64_t{3})) ||
    (al_equal(hn, "__xa_str_range_to_sym") && al_equal(argc, int64_t{3})) ||
    (al_equal(hn, "__xa_str_range_to_str") && al_equal(argc, int64_t{3})) ||
    (al_equal(hn, "__xa_slice_chk") && al_equal(argc, int64_t{3})) ||
    (al_equal(hn, "__xa_map_get_str_range") && al_equal(argc, int64_t{4})) ||
    (al_equal(hn, "__xa_str_range_eq") && al_equal(argc, int64_t{4})));
}

/// Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity.
[[nodiscard]] AlVal xa_o2_pre_check_call(auto hn, auto args, auto argc, auto lex, auto rem, auto funs, auto globs, auto cspec, auto intop) {
  if (al_equal(hn, "__xa_par_vec") ||
    al_equal(hn, "__xa_par_ref") ||
    al_equal(hn, "__xa_par_run") ||
    al_equal(hn, "__xa_future") ||
    al_equal(hn, "__xa_ffi_cb")) {
    [[maybe_unused]] const auto _ac = [&]() -> AlVal {
      if (al_equal(hn, "__xa_par_vec")) {
        return true;
      } else if (al_equal(hn, "__xa_par_ref")) {
        return xa_arity_check(hn, al_cons(int64_t{2}, int64_t{2}), argc);
      } else if (al_equal(hn, "__xa_ffi_cb")) {
        (void)(xa_o2_pre_cap_guard(hn, cspec));
        return xa_arity_check(hn, al_cons(int64_t{3}, int64_t{3}), argc);
      } else {
        return xa_arity_check(hn, al_cons(int64_t{1}, int64_t{1}), argc);
      }
    }();
    return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
  } else if (!(al_is_null(xa_sb_has_p(hn, lex)))) {
    return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
  } else if (al_truthy(xa_nt_cast_head_p(hn)) && al_equal(argc, int64_t{2})) {
    return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, al_tail(args)), funs, globs, cspec, intop);
  } else if (al_truthy(xa_o2_pre_special_call_p(hn, argc))) {
    return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
  } else {
    const auto fhit = xa_sb_get(hn, funs);
    if (al_is_null(al_is_null(fhit))) {
      const auto frec = al_tail(fhit);
      const auto ar = al_nth(int64_t{1}, frec);
      [[maybe_unused]] const auto _ac = al_if((ar < int64_t{0}), [&]() { return true; }, [&]() { return xa_arity_check(hn, al_cons(ar, ar), argc); });
      if (argc > int64_t{1030}) {
        throw std::runtime_error(al_str("Too many call arguments (max 1030)"));
      } else {
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
      }
    } else {
      const auto bn = xa_bi_name(hn);
      const auto binfo = xa_builtin_info(bn);
      if (al_is_null(al_is_null(binfo))) {
        [[maybe_unused]] const auto _cg = xa_o2_pre_call_cap_guard(bn, args, cspec);
        [[maybe_unused]] const auto _ac = xa_arity_check(bn, xa_builtin_arity_range(bn, al_head(binfo)), argc);
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
      } else if (al_equal(hn, "t") || al_equal(hn, "nil")) {
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
      } else {
        throw std::runtime_error(al_str(al_cat("Unbound variable: ", hn)));
      }
    }
  }
}

/// Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
/// can erase dead errors.
[[nodiscard]] AlVal xa_o2_pre_loop(auto stk, auto funs, auto globs, auto cspec, auto intop) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto lex = al_tail(top);
    if (al_is_null(expr) || al_is_int(expr) || al_is_str(expr) || al_eq(expr, true)) {
      return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
    } else if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (al_truthy(xa_sb_has_p(nm, lex)) ||
        al_equal(nm, "t") ||
        al_equal(nm, "nil") ||
        al_truthy(xa_sb_has_p(nm, funs))) {
        return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
      } else {
        const auto bn = xa_bi_name(nm);
        if (!al_is_null(xa_builtin_info(bn))) {
          [[maybe_unused]] const auto _cg = xa_o2_pre_cap_guard(bn, cspec);
          return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
        } else {
          throw std::runtime_error(al_str(al_cat("Unbound variable: ", nm)));
        }
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      const auto argc = xa_chk_plen(args, int64_t{0});
      if (argc < int64_t{0}) {
        throw std::runtime_error(al_str("Malformed form: improper list"));
      } else if (al_is_null(al_is_sym(hd))) {
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, expr), funs, globs, cspec, intop);
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          if (!(argc == int64_t{1})) {
            throw std::runtime_error(al_str("Malformed quote form"));
          } else {
            return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
          }
        } else if (al_equal(xar_case_k, al_sym("if"))) {
          if ((argc < int64_t{2}) || (argc > int64_t{3})) {
            throw std::runtime_error(al_str("Malformed if form"));
          } else {
            return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
          }
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          if ((argc < int64_t{1}) || al_is_null(xa_o2_pre_let_bnds_ok_p(al_head(args)))) {
            throw std::runtime_error(al_str("Malformed let form"));
          } else {
            const auto bnds = al_head(args);
            const auto s1 = xa_push_let_rhss(bnds, lex, rem);
            const auto nlex = xa_sym_set_add_list(xa_cap_let_names(bnds, nullptr), lex);
            return xa_o2_pre_loop(xa_push_exprs_with(nlex, s1, al_tail(args)), funs, globs, cspec, intop);
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          if ((argc < int64_t{1}) || al_is_null(xa_o2_pre_let_bnds_ok_p(al_head(args)))) {
            throw std::runtime_error(al_str("Malformed let* form"));
          } else {
            return xa_o2_pre_loop(
              xa_o2_pre_push_letstar(al_head(args), al_tail(args), lex, rem),
              funs,
              globs,
              cspec,
              intop
            );
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          if ((argc < int64_t{2}) || al_is_null(xa_asm_proper_list_p(al_head(args)))) {
            throw std::runtime_error(al_str("Malformed mv-let form"));
          } else {
            [[maybe_unused]] const auto _idok = xa_pure_id_chk(al_head(args));
            const auto pns = xa_pure_param_names(al_head(args), nullptr);
            const auto nlex = xa_sym_set_add_list(pns, lex);
            return xa_o2_pre_loop(
              al_cons(al_cons(al_nth(int64_t{1}, args), lex), xa_push_exprs_with(nlex, rem, al_tail(al_tail(args)))),
              funs,
              globs,
              cspec,
              intop
            );
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if ((argc < int64_t{1}) || al_is_null(xa_asm_proper_list_p(al_head(args)))) {
            throw std::runtime_error(al_str("Malformed lambda form"));
          } else if (xa_list_len(al_head(args)) > int64_t{1030}) {
            throw std::runtime_error(al_str("Too many function parameters (max 1030)"));
          } else {
            [[maybe_unused]] const auto _idok = xa_pure_id_chk(al_head(args));
            const auto lh = xa_parse_lambda_hdr(args);
            const auto pns = al_nth(int64_t{1}, lh);
            const auto lbody = al_nth(int64_t{4}, lh);
            [[maybe_unused]] const auto _lmc = [&]() -> AlVal {
              if (al_truthy(intop)) {
                return xa_analyze_fn_body_with(
                  xa_append_fast(pns, xa_avl_keys_stk(al_list(lex), nullptr)),
                  lbody
                );
              } else {
                return nullptr;
              }
            }();
            if (al_truthy(intop) && al_is_null(al_is_null(al_head(_lmc)))) {
              throw std::runtime_error(al_str("Pure error: TAG_CELL mutable closure box is not supported"));
            } else {
              const auto nlex = xa_sym_set_add_list(pns, lex);
              return xa_o2_pre_loop(xa_push_exprs_with(nlex, rem, lbody), funs, globs, cspec, intop);
            }
          }
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (argc < int64_t{1}) {
            throw std::runtime_error(al_str("Malformed case form"));
          } else {
            return xa_o2_pre_loop(
              xa_o2_pre_push_case(al_tail(args), lex, al_cons(al_cons(al_head(args), lex), rem)),
              funs,
              globs,
              cspec,
              intop
            );
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_o2_pre_loop(
            xa_o2_pre_push_cond(args, lex, funs, globs, rem),
            funs,
            globs,
            cspec,
            intop
          );
        } else if (al_equal(xar_case_k, al_sym("setq"))) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; setq is not supported"));
        } else if (al_equal(xar_case_k, al_sym("while"))) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; while is not supported"));
        } else if (al_equal(xar_case_k, al_sym("defvar"))) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; defvar is not supported"));
        } else if (al_equal(xar_case_k, al_sym("return-val"))) {
          return xa_o2_pre_loop(
            al_if(al_is_pair(args), [&]() { return al_cons(al_cons(al_head(args), lex), rem); }, [&]() { return rem; }),
            funs,
            globs,
            cspec,
            intop
          );
        } else if (al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("with-arena")) || al_equal(xar_case_k, al_sym("catch-return"))) {
          return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
        } else {
          const auto hn = al_str(hd);
          if ((al_len(hn) > int64_t{0}) && (al_at_c<0>(hn) == int64_t{95})) {
            if (al_equal(hn, "__xa_vec_lit")) {
              return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
            } else if (al_equal(hn, "__xa_contract_fail")) {
              return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
            } else if (al_equal(hn, "__xa_contract_nonnegative")) {
              [[maybe_unused]] const auto _ac = xa_arity_check(">=", al_cons(int64_t{2}, int64_t{2}), argc);
              return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
            } else if (al_equal(hn, "__xa_raw_f64_struct") || al_equal(hn, "__xa_raw_i64_struct")) {
              if (argc < int64_t{1}) {
                throw std::runtime_error(al_str(al_cat("Malformed ", hn)));
              } else {
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, al_tail(args)), funs, globs, cspec, intop);
              }
            } else if (al_equal(hn, "__xa_raw_f64_ref") || al_equal(hn, "__xa_raw_i64_ref")) {
              if (!(argc == int64_t{2})) {
                throw std::runtime_error(al_str(al_cat("Malformed ", hn)));
              } else {
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
              }
            } else if (al_equal(hn, "__xa_plain_vec_p")) {
              if (!(argc == int64_t{1})) {
                throw std::runtime_error(al_str("Malformed __xa_plain_vec_p"));
              } else {
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
              }
            } else if (al_equal(hn, "__xa_raw_f64_struct_p") || al_equal(hn, "__xa_raw_i64_struct_p")) {
              if (!(argc == int64_t{3})) {
                throw std::runtime_error(al_str(al_cat("Malformed ", hn)));
              } else {
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
              }
            } else if (al_equal(hn, "__xa_lam_ret")) {
              if ((!(argc == int64_t{1})) || al_is_null(al_is_str(al_head(args)))) {
                throw std::runtime_error(al_str("Malformed __xa_lam_ret"));
              } else {
                return xa_o2_pre_loop(rem, funs, globs, cspec, intop);
              }
            } else if (al_equal(hn, "__xa_setq")) {
              if ((!(argc == int64_t{2})) || al_is_null(al_is_sym(al_head(args)))) {
                throw std::runtime_error(al_str("Malformed __xa_setq form"));
              } else {
                const auto vnm = al_str(al_head(args));
                if (al_is_null(xa_sb_has_p(vnm, lex))) {
                  throw std::runtime_error(al_str(al_cat("Pure error: __xa_setq requires unboxed local slot: ", vnm)));
                } else {
                  return xa_o2_pre_loop(
                    al_cons(al_cons(al_nth(int64_t{1}, args), lex), rem),
                    funs,
                    globs,
                    cspec,
                    intop
                  );
                }
              }
            } else if (al_equal(hn, "__xa_uniq")) {
              if ((argc < int64_t{2}) || (argc > int64_t{4})) {
                throw std::runtime_error(al_str("Malformed __xa_uniq form"));
              } else {
                return xa_o2_pre_loop(
                  al_cons(al_cons(al_nth(int64_t{1}, args), lex), rem),
                  funs,
                  globs,
                  cspec,
                  intop
                );
              }
            } else if (al_equal(hn, "__xa_while")) {
              if (argc < int64_t{1}) {
                throw std::runtime_error(al_str("Malformed __xa_while form"));
              } else {
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop);
              }
            } else {
              return xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop);
            }
          } else {
            return xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop);
          }
        }
      }
    }
  }
}

/// Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
/// `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
[[nodiscard]] AlVal xa_o2_pre_check_defuns_with(auto names, auto funs, auto globs, auto cspec, auto mres_tbl) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec)) {
      return xa_o2_pre_check_defuns_with(al_tail(names), funs, globs, cspec, mres_tbl);
    } else {
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      if (al_is_null(body)) {
        return xa_o2_pre_check_defuns_with(al_tail(names), funs, globs, cspec, mres_tbl);
      } else if (xa_list_len(params) > int64_t{1030}) {
        throw std::runtime_error(al_str("Too many function parameters (max 1030)"));
      } else if (al_is_null(xa_asm_proper_list_p(params)) ||
        al_is_null(xa_o2_sc_all_syms_p(params)) ||
        al_is_null(xa_asm_proper_list_p(body))) {
        throw std::runtime_error(al_str(al_cat("Malformed defun form: ", fn)));
      } else {
        const auto mhit = xa_sb_get_val(fn, mres_tbl);
        const auto mc = al_if((!al_is_null(mhit)), [&]() { return mhit; }, [&]() { return xa_analyze_fn_body_with(params, body); });
        if (al_is_null(al_is_null(al_head(mc)))) {
          throw std::runtime_error(al_str("Pure error: TAG_CELL mutable closure box is not supported"));
        } else {
          const auto lex0 = xa_sym_set_add_list(params, nullptr);
          [[maybe_unused]] const auto _ok = xa_o2_pre_loop(xa_push_exprs_with(lex0, nullptr, body), funs, globs, cspec, nullptr);
          return xa_o2_pre_check_defuns_with(al_tail(names), funs, globs, cspec, mres_tbl);
        }
      }
    }
  }
}

/// Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly.
[[nodiscard]] AlVal xa_o2_pre_seed_ffi_externs(auto exts, auto funs) {
  if (al_is_null(exts)) {
    return funs;
  } else {
    const auto d = al_head(exts);
    const auto anm = xa_ffi_ext_alien_name(d);
    const auto ar = xa_ffi_list_len(xa_ffi_ext_params(d));
    return xa_o2_pre_seed_ffi_externs(al_tail(exts), xa_sb_put(anm, al_list(nullptr, ar), funs));
  }
}

/// Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`.
[[nodiscard]] AlVal xa_o2_precheck_mod_with(auto mod, auto mres_tbl) {
  const auto gord = xa_cmod_xcmglobord(mod);
  if (!al_is_null(gord)) {
    throw std::runtime_error(al_str(al_cat("Pure error: mutable globals are not supported: ", al_tail(al_head(gord)))));
  } else {
    const auto ffi = xa_cmod_ffi(mod);
    const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
    const auto funs = xa_o2_pre_seed_ffi_externs(exts, xa_cmod_xcmfuns(mod));
    const auto globs = xa_cmod_xcmglobs(mod);
    const auto cspec = xa_cmod_caps(mod);
    [[maybe_unused]] const auto _ok1 = xa_o2_pre_check_defuns_with(xa_cmod_xcmfunord(mod), funs, globs, cspec, mres_tbl);
    [[maybe_unused]] const auto _ok2 = xa_o2_pre_loop(
      xa_push_exprs_with(nullptr, nullptr, xa_cmod_xcmtops(mod)),
      funs,
      globs,
      cspec,
      true
    );
    return mod;
  }
}

/// Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
/// eligibility.
[[nodiscard]] AlVal xa_o2_f64abi_count_f64(auto params, auto ptypes, auto seen, auto nf64) {
  if (al_is_null(params)) {
    return ((nf64 >= int64_t{1}) && (nf64 <= int64_t{4}));
  } else {
    const auto p = al_str(al_head(params));
    if (al_equal(p, "nil") || al_equal(p, "t") || (!(al_is_null(xa_sb_has_p(p, seen))))) {
      return nullptr;
    } else {
      const auto pt = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ptypes); });
      const auto rpt = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
      if (al_equal(pt, "f64")) {
        if (nf64 >= int64_t{4}) {
          return nullptr;
        } else {
          return xa_o2_f64abi_count_f64(
            al_tail(params),
            rpt,
            xa_avl_put(p, true, seen),
            (nf64 + int64_t{1})
          );
        }
      } else {
        return xa_o2_f64abi_count_f64(al_tail(params), rpt, xa_avl_put(p, true, seen), nf64);
      }
    }
  }
}

