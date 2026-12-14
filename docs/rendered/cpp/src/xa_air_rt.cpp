// [Alien pure view (cpp) | 155 fns, 0 structs | 0 effectful]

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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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

[[nodiscard]] AlVal xa_air_rt_push_forms(auto xs, auto env, auto wl);
[[nodiscard]] AlVal xa_air_rt_push_impl_bodies(auto arms, auto env, auto wl);
[[nodiscard]] AlVal xa_air_rt_patch_fblks_loop(auto fblks, auto target_bname, auto jblk_name, auto args, auto acc);
[[nodiscard]] AlVal xa_air_rt_st_set_pcache_to(auto c, auto st);
[[nodiscard]] AlVal xa_air_rt_collect_ops(auto vals, auto acc);
[[nodiscard]] AlVal xa_air_rt_step(auto task, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_unit(auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_unit_join(auto kt, auto k, auto krem, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_unit_loop(auto kt, auto k, auto krem, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_val(auto val_pair, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_val_logic(auto kt, auto k, auto krem, auto op, auto ty, auto val_pair, auto st);
[[nodiscard]] AlVal xa_air_rt_apply_k_val_bind(auto kt, auto k, auto krem, auto op, auto ty, auto val_pair, auto st);
[[nodiscard]] AlVal xa_air_rt_bind_list_slots(auto items, auto st);
[[nodiscard]] AlVal xa_air_rt_step_expr(auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_expr_alu(auto hd, auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_expr_mem(auto hd, auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_expr_simd(auto hd, auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_stmt(auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_stmt_ctl(auto hd, auto form, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_rt_step_stmt_mem(auto hd, auto form, auto kstk, auto st);

/// Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch.
[[nodiscard]] AlVal xa_air_rt_kw_str(auto x) {
  if (al_is_null(x)) {
    return "nil";
  } else if (al_is_sym(x)) {
    return al_str(x);
  } else if (al_is_str(x)) {
    return al_string_downcase(x);
  } else {
    return nullptr;
  }
}

/// Extracts a routine, data, or symbol label name verbatim from a string or symbol.
[[nodiscard]] AlVal xa_air_rt_lbl_str(auto x) {
  if (al_is_str(x)) {
    return x;
  } else if (al_is_sym(x)) {
    return al_str(x);
  } else {
    return nullptr;
  }
}

/// Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
/// `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
[[nodiscard]] AlVal xa_air_rt_parse_ty(auto x) {
  if (al_is_sym(x)) {
    const auto s = al_str(x);
    if (al_truthy(xa_air_type_valid_p(s))) {
      return s;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-air-rt: invalid type ", s)));
    }
  } else if (al_is_str(x)) {
    if (al_truthy(xa_air_type_valid_p(x))) {
      return x;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-air-rt: invalid type ", x)));
    }
  } else if (al_is_pair(x)) {
    const auto r = xa_air_parse_type(x);
    if (al_truthy(xa_air_err_p(r))) {
      throw std::runtime_error(al_str(al_tail(r)));
    } else {
      return al_tail(r);
    }
  } else {
    throw std::runtime_error(al_str("xa-air-rt: type must be symbol, string or (vec ELEM LANES)"));
  }
}

/// Wraps a list of SSA variable names into (var name) AIR operands in original order.
[[nodiscard]] AlVal xa_air_rt_rev_map_vars(auto vnames, auto acc) {
  if (al_is_null(vnames)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_rev_map_vars(
      al_tail(vnames),
      al_cons(al_list(al_sym("var"), al_head(vnames)), acc)
    );
  }
}

/// Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists.
[[nodiscard]] AlVal xa_air_rt_in_list_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_rt_in_list_p(x, al_tail(xs));
  }
}

/// Removes all occurrences of a symbol from a list while preserving relative order.
[[nodiscard]] AlVal xa_air_rt_del_sym_loop(auto xs, auto nm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), nm)) {
    return xa_air_rt_del_sym_loop(al_tail(xs), nm, acc);
  } else {
    return xa_air_rt_del_sym_loop(al_tail(xs), nm, al_cons(al_head(xs), acc));
  }
}

/// Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine.
[[nodiscard]] AlVal xa_air_rt_mk_st(auto target, auto fn_sigs, auto fn_rets) {
  return std::vector<AlVal>{
    int64_t{0},
    nullptr,
    nullptr,
    std::vector<AlVal>{
      int64_t{0},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      target,
      fn_sigs,
      fn_rets,
      nullptr,
    },
    int64_t{0},
    AlMap{},
    nullptr,
  };
}

/// Reports whether the lowerer currently has an open basic block accepting instructions.
[[nodiscard]] AlVal xa_air_rt_st_open_p(auto st) {
  return (!al_is_null(al_at_c<6>(st)));
}

/// Returns the label name of the currently open basic block, or nil when closed.
[[nodiscard]] AlVal xa_air_rt_st_bname(auto st) {
  const auto b = al_at_c<6>(st);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    return al_at_c<0>(b);
  }
}

/// Returns the SSA block-parameter list of the currently open basic block, or nil when closed.
[[nodiscard]] AlVal xa_air_rt_st_bparams(auto st) {
  const auto b = al_at_c<6>(st);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    return al_at_c<1>(b);
  }
}

/// Returns the attribute list (e.g. loop-header) of the currently open basic block.
[[nodiscard]] AlVal xa_air_rt_st_battrs(auto st) {
  const auto b = al_at_c<6>(st);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    return al_at_c<2>(b);
  }
}

/// Returns the reversed instruction accumulator for the currently open basic block.
[[nodiscard]] AlVal xa_air_rt_st_insts(auto st) {
  return al_at_c<1>(st);
}

/// Returns the reversed list of already-closed raw basic blocks for the current routine.
[[nodiscard]] AlVal xa_air_rt_st_fblks(auto st) {
  return al_at_c<2>(st);
}

/// Returns the next monotonically increasing SSA value-ID counter from the hot state.
[[nodiscard]] AlVal xa_air_rt_st_vid(auto st) {
  return al_at_c<0>(st);
}

/// Returns the next basic-block-ID counter from the hot state.
[[nodiscard]] AlVal xa_air_rt_st_bid(auto st) {
  return al_at_c<4>(st);
}

/// Returns the map of already-allocated SSA value and block names to prevent collisions.
[[nodiscard]] AlVal xa_air_rt_st_used(auto st) {
  return al_at_c<5>(st);
}

/// Returns the next lexical variable slot-ID counter from the cold state.
[[nodiscard]] AlVal xa_air_rt_st_sid(auto st) {
  return al_at_c<0>(al_at_c<3>(st));
}

/// Returns the lexical variable-name to slot-ID map active at the current program point.
[[nodiscard]] AlVal xa_air_rt_st_env(auto st) {
  return al_at_c<1>(al_at_c<3>(st));
}

/// Returns the slot-ID to AIR type map for all lexical variables in the current routine.
[[nodiscard]] AlVal xa_air_rt_st_stys(auto st) {
  return al_at_c<2>(al_at_c<3>(st));
}

/// Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions.
[[nodiscard]] AlVal xa_air_rt_st_svals(auto st) {
  return al_at_c<3>(al_at_c<3>(st));
}

/// Returns the stack of enclosing while-loop descriptors used to lower break and continue.
[[nodiscard]] AlVal xa_air_rt_st_loops(auto st) {
  return al_at_c<4>(al_at_c<3>(st));
}

/// Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection.
[[nodiscard]] AlVal xa_air_rt_st_target(auto st) {
  return al_at_c<5>(al_at_c<3>(st));
}

/// Returns the module-wide routine-name to return-type-list map for call lowering.
[[nodiscard]] AlVal xa_air_rt_st_sigs(auto st) {
  return al_at_c<6>(al_at_c<3>(st));
}

/// Returns the declared return-type list of the routine currently being lowered.
[[nodiscard]] AlVal xa_air_rt_st_rets(auto st) {
  return al_at_c<7>(al_at_c<3>(st));
}

/// Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters.
[[nodiscard]] AlVal xa_air_rt_st_asids(auto st) {
  return al_at_c<8>(al_at_c<3>(st));
}

/// Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
/// Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
[[nodiscard]] AlVal xa_air_rt_st_pcache(auto st) {
  const auto b = al_at_c<6>(st);
  if (al_is_null(b) || (al_len(b) < int64_t{4})) {
    return nullptr;
  } else {
    return al_at_c<3>(b);
  }
}

/// Replaces the open block's address cache; a closed block keeps no cache.
[[nodiscard]] AlVal xa_air_rt_st_set_pcache(auto st, auto c) {
  const auto b = al_at_c<6>(st);
  if (al_is_null(b)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      std::vector<AlVal>{al_at_c<0>(b), al_at_c<1>(b), al_at_c<2>(b), c},
    };
  }
}

/// Functionally replaces the 9-slot cold state vector while keeping all hot slots.
[[nodiscard]] AlVal xa_air_rt_st_with_cold(auto st, auto ncold) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    ncold,
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
  };
}

/// Updates the open basic block descriptor, current instruction list, and closed block list.
[[nodiscard]] AlVal xa_air_rt_st_set_blk(auto st, auto cbid, auto bname, auto bparams, auto battrs, auto insts_rev, auto fblks_rev) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    insts_rev,
    fblks_rev,
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_if(al_is_null(cbid), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{bname, bparams, battrs}; }),
  };
}

/// Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name.
[[nodiscard]] AlVal xa_air_rt_st_set_ids(auto st, auto vid, auto bid, auto used) {
  return std::vector<AlVal>{
    vid,
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    bid,
    used,
    al_at_c<6>(st),
  };
}

/// Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes.
[[nodiscard]] AlVal xa_air_rt_st_set_vars(auto st, auto sid_cnt, auto env, auto stys, auto svals, auto asids) {
  const auto c = al_at_c<3>(st);
  return xa_air_rt_st_with_cold(
    st,
    std::vector<AlVal>{
      sid_cnt,
      env,
      stys,
      svals,
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      asids,
    }
  );
}

/// Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins).
[[nodiscard]] AlVal xa_air_rt_st_set_svals(auto st, auto svals) {
  const auto c = al_at_c<3>(st);
  return xa_air_rt_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      svals,
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
    }
  );
}

/// Replaces the active while-loop stack when entering or leaving a loop body.
[[nodiscard]] AlVal xa_air_rt_st_set_loops(auto st, auto loops) {
  const auto c = al_at_c<3>(st);
  return xa_air_rt_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      loops,
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
    }
  );
}

/// Probes prefixed numeric candidates until finding an unused SSA value or block name.
[[nodiscard]] AlVal xa_air_rt_fresh_name_loop(auto pfx, auto id, auto used) {
  const auto cand = al_cat(pfx, al_str(id));
  if (al_truthy(xa_sb_has_p(cand, used))) {
    return xa_air_rt_fresh_name_loop(pfx, al_fx_add(id, int64_t{1}), used);
  } else {
    return al_list(cand, al_fx_add(id, int64_t{1}), xa_sb_put(cand, true, used));
  }
}

/// Allocates a collision-free SSA value name with the given prefix and advances the value counter.
[[nodiscard]] AlVal xa_air_rt_fresh_val(auto pfx, auto st) {
  const auto r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_vid(st), xa_air_rt_st_used(st));
  return al_cons(al_nth(int64_t{0}, r), xa_air_rt_st_set_ids(
    st,
    al_nth(int64_t{1}, r),
    xa_air_rt_st_bid(st),
    al_nth(int64_t{2}, r)
  ));
}

/// Allocates a collision-free basic block label with the given prefix and advances the block counter.
[[nodiscard]] AlVal xa_air_rt_fresh_blk(auto pfx, auto st) {
  const auto r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_bid(st), xa_air_rt_st_used(st));
  return al_cons(al_nth(int64_t{0}, r), xa_air_rt_st_set_ids(
    st,
    xa_air_rt_st_vid(st),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r)
  ));
}

/// Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions.
[[nodiscard]] AlVal xa_air_rt_open_blk(auto bname, auto bparams, auto battrs, auto st) {
  return xa_air_rt_st_set_blk(
    st,
    int64_t{1},
    bname,
    bparams,
    battrs,
    nullptr,
    xa_air_rt_st_fblks(st)
  );
}

/// Appends an AIR instruction to the currently open block, dropping instructions in unreachable code.
[[nodiscard]] AlVal xa_air_rt_push_inst(auto ins, auto st) {
  if (!al_truthy(xa_air_rt_st_open_p(st))) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_cons(ins, al_at_c<1>(st)),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
    };
  }
}

/// Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list.
[[nodiscard]] AlVal xa_air_rt_close_blk(auto term, auto st) {
  if (!al_truthy(xa_air_rt_st_open_p(st))) {
    return st;
  } else {
    const auto fb = al_list(
      xa_air_rt_st_bname(st),
      xa_air_rt_st_bparams(st),
      al_reverse(xa_air_rt_st_insts(st)),
      term,
      xa_air_rt_st_battrs(st)
    );
    return xa_air_rt_st_set_blk(
      st,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_cons(fb, xa_air_rt_st_fblks(st))
    );
  }
}

/// Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
/// name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
[[nodiscard]] AlVal xa_air_rt_emit1_attrs(auto pfx, auto ty, auto op, auto args, auto attrs, auto st) {
  const auto r = xa_air_rt_fresh_name_loop(pfx, al_at_c<0>(st), al_at_c<5>(st));
  const auto vn = al_head(r);
  const auto ins = xa_air_mk_inst(al_list(al_list(vn, ty)), op, args, nullptr, nullptr, attrs);
  const auto insts = al_if(al_is_null(al_at_c<6>(st)), [&]() { return al_at_c<1>(st); }, [&]() { return al_cons(ins, al_at_c<1>(st)); });
  return al_cons(al_cons(al_list(al_sym("var"), vn), ty), std::vector<AlVal>{
    al_nth(int64_t{1}, r),
    insts,
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_nth(int64_t{2}, r),
    al_at_c<6>(st),
  });
}

/// Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state).
[[nodiscard]] AlVal xa_air_rt_emit1(auto pfx, auto ty, auto op, auto args, auto st) {
  return xa_air_rt_emit1_attrs(pfx, ty, op, args, nullptr, st);
}

/// Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering).
[[nodiscard]] AlVal xa_air_rt_emit0_attrs(auto op, auto args, auto attrs, auto st) {
  return xa_air_rt_push_inst(xa_air_mk_inst(nullptr, op, args, nullptr, nullptr, attrs), st);
}

/// Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls).
[[nodiscard]] AlVal xa_air_rt_emit0(auto op, auto args, auto st) {
  return xa_air_rt_emit0_attrs(op, args, nullptr, st);
}

/// Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand.
[[nodiscard]] AlVal xa_air_rt_bind_slot(auto nm, auto ty, auto op, auto st) {
  const auto sid = xa_air_rt_st_sid(st);
  const auto env = xa_sb_put(nm, sid, xa_air_rt_st_env(st));
  const auto stys = xa_sb_put(sid, ty, xa_air_rt_st_stys(st));
  const auto svals = xa_sb_put(sid, op, xa_air_rt_st_svals(st));
  const auto asids = al_cons(sid, xa_air_rt_st_asids(st));
  return xa_air_rt_st_set_vars(st, al_fx_add(sid, int64_t{1}), env, stys, svals, asids);
}

/// Collects identifier names introduced by a let/let*/let-mv binding list for shadowing analysis.
[[nodiscard]] AlVal xa_air_rt_extract_bindings_names(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto nm = xa_air_ident_str(al_head(b));
      return xa_air_rt_extract_bindings_names(
        al_tail(bs),
        al_if(al_is_str(nm), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_air_rt_extract_bindings_names(al_tail(bs), acc);
    }
  }
}

/// Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored.
[[nodiscard]] AlVal xa_air_rt_shadow_env(auto names, auto env) {
  if (al_is_null(names)) {
    return env;
  } else {
    return xa_air_rt_shadow_env(al_tail(names), xa_sb_put(al_head(names), nullptr, env));
  }
}

/// Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params.
[[nodiscard]] AlVal xa_air_rt_scan_mut_loop(auto wl, auto sids_rev, auto seen) {
  if (al_is_null(wl)) {
    return al_reverse(sids_rev);
  } else {
    const auto item = al_head(wl);
    const auto rem = al_tail(wl);
    const auto form = al_head(item);
    const auto env = al_tail(item);
    if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
      return xa_air_rt_scan_mut_loop(rem, sids_rev, seen);
    } else {
      const auto hd = xa_air_rt_kw_str(al_head(form));
      if (al_equal(hd, "set!")) {
        const auto nm = xa_air_ident_str(al_nth(int64_t{1}, form));
        const auto h = al_if(al_is_str(nm), [&]() { return xa_sb_get(nm, env); }, [&]() { return nullptr; });
        const auto sid = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); });
        if ((!al_is_null(sid)) && al_is_null(xa_air_rt_in_list_p(sid, seen))) {
          return xa_air_rt_scan_mut_loop(rem, al_cons(sid, sids_rev), al_cons(sid, seen));
        } else {
          return xa_air_rt_scan_mut_loop(rem, sids_rev, seen);
        }
      } else if (al_equal(hd, "let") || al_equal(hd, "let*")) {
        const auto bnames = xa_air_rt_extract_bindings_names(al_nth(int64_t{1}, form), nullptr);
        const auto nenv = xa_air_rt_shadow_env(bnames, env);
        const auto body = al_tail(al_tail(form));
        const auto wl1 = xa_air_rt_push_forms(body, nenv, rem);
        return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen);
      } else if (al_equal(hd, "let-mv")) {
        const auto bnames = xa_air_rt_extract_bindings_names(al_nth(int64_t{1}, form), nullptr);
        const auto nenv = xa_air_rt_shadow_env(bnames, env);
        const auto body = al_tail(al_tail(al_tail(form)));
        const auto wl1 = xa_air_rt_push_forms(body, nenv, rem);
        return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen);
      } else if (al_equal(hd, "if")) {
        const auto w0 = al_if((xa_list_len(form) >= int64_t{4}), [&]() { return al_cons(al_cons(al_nth(int64_t{3}, form), env), rem); }, [&]() { return rem; });
        const auto w1 = al_if((xa_list_len(form) >= int64_t{3}), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, form), env), w0); }, [&]() { return w0; });
        return xa_air_rt_scan_mut_loop(w1, sids_rev, seen);
      } else if (al_equal(hd, "progn") ||
        al_equal(hd, "when") ||
        al_equal(hd, "unless") ||
        al_equal(hd, "while")) {
        const auto sub = al_if(al_equal(hd, "progn"), [&]() { return al_tail(form); }, [&]() { return al_tail(al_tail(form)); });
        return xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(sub, env, rem), sids_rev, seen);
      } else if (al_equal(hd, "impl")) {
        const auto wl1 = xa_air_rt_push_impl_bodies(al_tail(form), env, rem);
        return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen);
      } else {
        return xa_air_rt_scan_mut_loop(rem, sids_rev, seen);
      }
    }
  }
}

/// Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist.
[[nodiscard]] AlVal xa_air_rt_push_forms_acc(auto xs, auto env, auto acc, auto wl) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(acc, wl);
  } else {
    return xa_air_rt_push_forms_acc(al_tail(xs), env, al_cons(al_cons(al_head(xs), env), acc), wl);
  }
}

/// Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist.
[[nodiscard]] AlVal xa_air_rt_push_forms(auto xs, auto env, auto wl) {
  return xa_air_rt_push_forms_acc(xs, env, nullptr, wl);
}

/// Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis.
[[nodiscard]] AlVal xa_air_rt_push_impl_bodies(auto arms, auto env, auto wl) {
  if (al_is_null(arms)) {
    return wl;
  } else {
    const auto arm = al_head(arms);
    return xa_air_rt_push_impl_bodies(
      al_tail(arms),
      env,
      al_if(al_is_pair(arm), [&]() { return xa_air_rt_push_forms(al_tail(arm), env, wl); }, [&]() { return wl; })
    );
  }
}

/// Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors.
[[nodiscard]] AlVal xa_air_rt_parse_param_list(auto pforms, auto acc) {
  if (al_is_null(pforms)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pforms);
    if (!(al_is_pair(p) && al_equal(xa_list_len(p), int64_t{2}))) {
      throw std::runtime_error(al_str("xa-air-rt: routine param must be (name ty)"));
    } else {
      const auto nm = xa_air_ident_str(al_nth(int64_t{0}, p));
      const auto ty = xa_air_rt_parse_ty(al_nth(int64_t{1}, p));
      return xa_air_rt_parse_param_list(al_tail(pforms), al_cons(al_list(nm, ty, nullptr), acc));
    }
  }
}

/// Parses and validates a routine's (-> (ty ...)) return-type list.
[[nodiscard]] AlVal xa_air_rt_parse_ret_list(auto rforms, auto acc) {
  if (al_is_null(rforms)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_parse_ret_list(
      al_tail(rforms),
      al_cons(xa_air_rt_parse_ty(al_head(rforms)), acc)
    );
  }
}

/// Extracts string label aliases from an (entry ...) routine attribute.
[[nodiscard]] AlVal xa_air_rt_parse_entry_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto s = xa_air_rt_lbl_str(al_head(xs));
    if (al_is_str(s)) {
      return xa_air_rt_parse_entry_names(al_tail(xs), al_cons(s, acc));
    } else {
      throw std::runtime_error(al_str("xa-air-rt: invalid entry alias name"));
    }
  }
}

/// Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs.
[[nodiscard]] AlVal xa_air_rt_parse_attrs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(xs);
    if (al_is_sym(a) || al_is_str(a)) {
      return xa_air_rt_parse_attrs(al_tail(xs), al_cons(xa_air_rt_kw_str(a), acc));
    } else if (al_is_pair(a) && al_truthy(xa_air_proper_list_p(a))) {
      const auto hd = xa_air_rt_kw_str(al_head(a));
      if (al_equal(hd, "entry")) {
        return xa_air_rt_parse_attrs(
          al_tail(xs),
          al_cons(al_cons("entry", xa_air_rt_parse_entry_names(al_tail(a), nullptr)), acc)
        );
      } else {
        return xa_air_rt_parse_attrs(al_tail(xs), al_cons(al_cons(hd, al_tail(a)), acc));
      }
    } else {
      throw std::runtime_error(al_str("xa-air-rt: invalid routine attr"));
    }
  }
}

/// Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header.
[[nodiscard]] AlVal xa_air_rt_parse_routine_hdr(auto form) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{3}))) {
    throw std::runtime_error(al_str("xa-air-rt: malformed routine form"));
  } else {
    const auto hd = xa_air_rt_kw_str(al_nth(int64_t{0}, form));
    const auto fname = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
    const auto params = xa_air_rt_parse_param_list(al_nth(int64_t{2}, form), nullptr);
    const auto tail0 = al_tail(al_tail(al_tail(form)));
    const auto has_arrow = (al_is_pair(tail0) && al_equal(xa_air_rt_kw_str(al_head(tail0)), "->"));
    const auto rets = [&]() -> AlVal {
      if (al_truthy(has_arrow)) {
        const auto rf = al_nth(int64_t{1}, tail0);
        if (al_is_null(rf)) {
          return nullptr;
        } else {
          return xa_air_rt_parse_ret_list(rf, nullptr);
        }
      } else {
        return nullptr;
      }
    }();
    const auto tail1 = al_if(al_truthy(has_arrow), [&]() { return al_tail(al_tail(tail0)); }, [&]() { return tail0; });
    const auto has_attrs = (al_is_pair(tail1) &&
      al_is_pair(al_head(tail1)) &&
      al_equal(xa_air_rt_kw_str(al_head(al_head(tail1))), "attrs"));
    const auto attrs = al_if(al_truthy(has_attrs), [&]() { return xa_air_rt_parse_attrs(al_tail(al_head(tail1)), nullptr); }, [&]() { return nullptr; });
    const auto body = al_if(al_truthy(has_attrs), [&]() { return al_tail(tail1); }, [&]() { return tail1; });
    if ((!(al_equal(hd, "routine"))) || (!al_is_str(fname))) {
      throw std::runtime_error(al_str("xa-air-rt: expected (routine name ...)"));
    } else {
      return al_list(fname, params, rets, attrs, body);
    }
  }
}

/// Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only).
[[nodiscard]] AlVal xa_air_rt_nogc_ext_p(auto fnm) {
  return (al_equal(fnm, "rt_sha256_blocks_shani") ||
    al_equal(fnm, "rt_sha1_blocks_shani") ||
    al_equal(fnm, "rt_crc32c_hw") ||
    al_equal(fnm, "rt_x64_detect_avx2_fma") ||
    al_equal(fnm, "rt_x64_detect_avx512vl_dq") ||
    al_equal(fnm, "rt_x64_detect_sse41") ||
    al_equal(fnm, "rt_x64_detect_sha_ni") ||
    al_equal(fnm, "rt_aead_hw_probe") ||
    al_equal(fnm, "rt_aead_aes128_ecb_hw") ||
    al_equal(fnm, "rt_aead_aes_ecb_hw") ||
    al_equal(fnm, "rt_aead_aes128_cbcmac_hw") ||
    al_equal(fnm, "rt_aead_aes128_ctr_hw") ||
    al_equal(fnm, "rt_aead_aes128_gcm_hw") ||
    al_equal(fnm, "rt_aead_aes256_gcm_hw") ||
    al_equal(fnm, "rt_aead_chacha20_avx2") ||
    al_equal(fnm, "rt_aead_chacha20_avx512") ||
    al_equal(fnm, "rt_aead_aes256_gcm_siv_hw") ||
    al_equal(fnm, "rt_argon2_fill_block_avx512") ||
    al_equal(fnm, "rt_argon2_fill_block_avx2") ||
    al_equal(fnm, "rt_sha512_hw_probe") ||
    al_equal(fnm, "rt_sha512_blocks_hw") ||
    al_equal(fnm, "rt_sha512_blocks_avx512") ||
    al_equal(fnm, "rt_pqc_hw_probe") ||
    al_equal(fnm, "rt_keccak4x_hw") ||
    al_equal(fnm, "rt_keccak1x_hw") ||
    al_equal(fnm, "rt_keccak1x_avx512") ||
    al_equal(fnm, "rt_keccak1x_absorb_avx512") ||
    al_equal(fnm, "rt_pqmul_avx2") ||
    al_equal(fnm, "rt_ntt_avx2") ||
    al_equal(fnm, "rt_ecc_hw_probe") ||
    al_equal(fnm, "rt_fe25519_mul_hw") ||
    al_equal(fnm, "rt_fe25519_sq_hw") ||
    al_equal(fnm, "rt_p256_mont_mul_hw") ||
    al_equal(fnm, "rt_p256_mont_sq_hw") ||
    al_equal(fnm, "rt_fe25519_add_hw") ||
    al_equal(fnm, "rt_fe25519_sub_hw") ||
    al_equal(fnm, "rt_p256_add_hw") ||
    al_equal(fnm, "rt_p256_sub_hw") ||
    al_equal(fnm, "rt_p256_dbl_hw") ||
    al_equal(fnm, "rt_p256_madd_hw") ||
    al_equal(fnm, "rt_fe25519_ed_dbl_hw") ||
    al_equal(fnm, "rt_fe25519_ed_add_hw") ||
    al_equal(fnm, "rt_ecc_lookup_hw") ||
    al_equal(fnm, "rt_p384_mont_mul_hw") ||
    al_equal(fnm, "rt_p384_mont_sq_hw") ||
    al_equal(fnm, "rt_p384_add_hw") ||
    al_equal(fnm, "rt_p384_sub_hw") ||
    al_equal(fnm, "rt_p384_lookup_hw") ||
    al_equal(fnm, "rt_modexp_hw_probe") ||
    al_equal(fnm, "rt_mont_mul_hw") ||
    al_equal(fnm, "rt_mont_sqr_hw") ||
    al_equal(fnm, "rt_mont_gather_hw") ||
    al_equal(fnm, "rt_mont_rmodn_hw") ||
    al_equal(fnm, "rt_ffi_bmi2_probe") ||
    al_equal(fnm, "rt_ffi_leb128_dec_bmi2") ||
    al_equal(fnm, "rt_ffi_leb128_enc_bmi2"));
}

/// Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries.
[[nodiscard]] AlVal xa_air_rt_default_sigs() {
  const auto m = AlMap{};
  const auto m_2 = xa_sb_put("rt_gc_entry", nullptr, m);
  const auto m_3 = xa_sb_put("rt_alloc", al_list("i64"), m_2);
  const auto m_4 = xa_sb_put("rt_alloc_slow", al_list("i64"), m_3);
  const auto m_5 = xa_sb_put("rt_call_clo", al_list("val"), m_4);
  const auto m_6 = xa_sb_put("rt_call_clo_vec", al_list("val"), m_5);
  const auto m_7 = xa_sb_put("rt_clone_thread", al_list("i64"), m_6);
  const auto m_8 = xa_sb_put("rt_jit_invoke_tramp", al_list("val"), m_7);
  const auto m_9 = xa_sb_put("rt_sb_longjmp", nullptr, m_8);
  const auto m_10 = xa_sb_put("rt_sha256_blocks_shani", nullptr, m_9);
  const auto m_11 = xa_sb_put("rt_sha1_blocks_shani", nullptr, m_10);
  const auto m_12 = xa_sb_put("rt_crc32c_hw", al_list("i64"), m_11);
  const auto m_13 = xa_sb_put("rt_x64_detect_avx2_fma", nullptr, m_12);
  const auto m_14 = xa_sb_put("rt_x64_detect_avx512vl_dq", nullptr, m_13);
  const auto m_15 = xa_sb_put("rt_x64_detect_sse41", nullptr, m_14);
  const auto m_16 = xa_sb_put("rt_x64_detect_sha_ni", nullptr, m_15);
  const auto m_17 = xa_sb_put("rt_aead_hw_probe", al_list("i64"), m_16);
  const auto m_18 = xa_sb_put("rt_aead_aes128_ecb_hw", al_list("i64"), m_17);
  const auto m_19 = xa_sb_put("rt_aead_aes_ecb_hw", al_list("i64"), m_18);
  const auto m_20 = xa_sb_put("rt_aead_aes128_cbcmac_hw", al_list("i64"), m_19);
  const auto m_21 = xa_sb_put("rt_aead_aes128_ctr_hw", al_list("i64"), m_20);
  const auto m_22 = xa_sb_put("rt_aead_aes128_gcm_hw", al_list("i64"), m_21);
  const auto m_23 = xa_sb_put("rt_aead_aes256_gcm_hw", al_list("i64"), m_22);
  const auto m_24 = xa_sb_put("rt_aead_chacha20_avx2", al_list("i64"), m_23);
  const auto m_25 = xa_sb_put("rt_aead_chacha20_avx512", al_list("i64"), m_24);
  const auto m_26 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", al_list("i64"), m_25);
  const auto m_27 = xa_sb_put("rt_argon2_fill_block_avx512", al_list("i64"), m_26);
  const auto m_28 = xa_sb_put("rt_argon2_fill_block_avx2", al_list("i64"), m_27);
  const auto m_29 = xa_sb_put("rt_sha512_hw_probe", al_list("i64"), m_28);
  const auto m_30 = xa_sb_put("rt_wasm_memory_size", al_list("i64"), m_29);
  const auto m_31 = xa_sb_put("rt_sha512_blocks_hw", al_list("i64"), m_30);
  const auto m_32 = xa_sb_put("rt_sha512_blocks_avx512", al_list("i64"), m_31);
  const auto m_33 = xa_sb_put("rt_pqc_hw_probe", al_list("i64"), m_32);
  const auto m_34 = xa_sb_put("rt_keccak4x_hw", al_list("i64"), m_33);
  const auto m_35 = xa_sb_put("rt_keccak1x_hw", al_list("i64"), m_34);
  const auto m_36 = xa_sb_put("rt_keccak1x_avx512", al_list("i64"), m_35);
  const auto m_37 = xa_sb_put("rt_keccak1x_absorb_avx512", al_list("i64"), m_36);
  const auto m_38 = xa_sb_put("rt_pqmul_avx2", al_list("i64"), m_37);
  const auto m_39 = xa_sb_put("rt_ntt_avx2", al_list("i64"), m_38);
  const auto m_40 = xa_sb_put("rt_ecc_hw_probe", al_list("i64"), m_39);
  const auto m_41 = xa_sb_put("rt_fe25519_mul_hw", al_list("i64"), m_40);
  const auto m_42 = xa_sb_put("rt_fe25519_sq_hw", al_list("i64"), m_41);
  const auto m_43 = xa_sb_put("rt_p256_mont_mul_hw", al_list("i64"), m_42);
  const auto m_44 = xa_sb_put("rt_p256_mont_sq_hw", al_list("i64"), m_43);
  const auto m_45 = xa_sb_put("rt_fe25519_add_hw", al_list("i64"), m_44);
  const auto m_46 = xa_sb_put("rt_fe25519_sub_hw", al_list("i64"), m_45);
  const auto m_47 = xa_sb_put("rt_p256_add_hw", al_list("i64"), m_46);
  const auto m_48 = xa_sb_put("rt_p256_sub_hw", al_list("i64"), m_47);
  const auto m_49 = xa_sb_put("rt_p256_dbl_hw", al_list("i64"), m_48);
  const auto m_50 = xa_sb_put("rt_p256_madd_hw", al_list("i64"), m_49);
  const auto m_51 = xa_sb_put("rt_fe25519_ed_dbl_hw", al_list("i64"), m_50);
  const auto m_52 = xa_sb_put("rt_fe25519_ed_add_hw", al_list("i64"), m_51);
  const auto m_53 = xa_sb_put("rt_ecc_lookup_hw", al_list("i64"), m_52);
  const auto m_54 = xa_sb_put("rt_p384_mont_mul_hw", al_list("i64"), m_53);
  const auto m_55 = xa_sb_put("rt_p384_mont_sq_hw", al_list("i64"), m_54);
  const auto m_56 = xa_sb_put("rt_p384_add_hw", al_list("i64"), m_55);
  const auto m_57 = xa_sb_put("rt_p384_sub_hw", al_list("i64"), m_56);
  const auto m_58 = xa_sb_put("rt_p384_lookup_hw", al_list("i64"), m_57);
  const auto m_59 = xa_sb_put("rt_modexp_hw_probe", al_list("i64"), m_58);
  const auto m_60 = xa_sb_put("rt_mont_mul_hw", al_list("i64"), m_59);
  const auto m_61 = xa_sb_put("rt_mont_sqr_hw", al_list("i64"), m_60);
  const auto m_62 = xa_sb_put("rt_mont_gather_hw", al_list("i64"), m_61);
  const auto m_63 = xa_sb_put("rt_mont_rmodn_hw", al_list("i64"), m_62);
  const auto m_64 = xa_sb_put("rt_ffi_bmi2_probe", al_list("i64"), m_63);
  const auto m_65 = xa_sb_put("rt_ffi_leb128_dec_bmi2", al_list("val"), m_64);
  const auto m_66 = xa_sb_put("rt_ffi_leb128_enc_bmi2", al_list("val"), m_65);
  const auto m_67 = xa_sb_put("rt_b_xa_try", al_list("val"), m_66);
  const auto m_68 = xa_sb_put("rt_unwind_return", nullptr, m_67);
  const auto m_69 = xa_sb_put("rt_lib_run_init_on_tc", al_list("i64"), m_68);
  const auto m_70 = xa_sb_put("rt_restore_heap_regs", nullptr, m_69);
  const auto m_71 = xa_sb_put("xa_init_program", nullptr, m_70);
  return m_71;
}

/// Pre-scans module forms to collect every routine's declared return-type list before lowering calls.
[[nodiscard]] AlVal xa_air_rt_scan_mod_sigs(auto forms, auto sigs) {
  if (al_is_null(forms)) {
    return sigs;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto hdr = xa_air_rt_parse_routine_hdr(f);
      return xa_air_rt_scan_mod_sigs(
        al_tail(forms),
        xa_sb_put(al_nth(int64_t{0}, hdr), al_nth(int64_t{2}, hdr), sigs)
      );
    } else {
      return xa_air_rt_scan_mod_sigs(al_tail(forms), sigs);
    }
  }
}

/// Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode.
[[nodiscard]] AlVal xa_air_rt_bin_alu_op(auto hd) {
  if (al_equal(hd, "+")) {
    return "l.add";
  } else if (al_equal(hd, "-")) {
    return "l.sub";
  } else if (al_equal(hd, "*")) {
    return "l.mul";
  } else if (al_equal(hd, "sdiv")) {
    return "l.sdiv";
  } else if (al_equal(hd, "srem")) {
    return "l.srem";
  } else if (al_equal(hd, "udiv")) {
    return "l.udiv";
  } else if (al_equal(hd, "urem")) {
    return "l.urem";
  } else if (al_equal(hd, "and")) {
    return "l.and";
  } else if (al_equal(hd, "or")) {
    return "l.or";
  } else if (al_equal(hd, "xor")) {
    return "l.xor";
  } else if (al_equal(hd, "shl")) {
    return "l.shl";
  } else if (al_equal(hd, "shr")) {
    return "l.shr";
  } else if (al_equal(hd, "sar")) {
    return "l.sar";
  } else {
    return nullptr;
  }
}

/// Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode.
[[nodiscard]] AlVal xa_air_rt_cmp_op(auto hd) {
  if (al_equal(hd, "==")) {
    return "l.eq";
  } else if (al_equal(hd, "!=")) {
    return "l.ne";
  } else if (al_equal(hd, "<")) {
    return "l.lt";
  } else if (al_equal(hd, "<=")) {
    return "l.le";
  } else if (al_equal(hd, ">")) {
    return "l.gt";
  } else if (al_equal(hd, ">=")) {
    return "l.ge";
  } else if (al_equal(hd, "u<")) {
    return "l.ult";
  } else if (al_equal(hd, "u<=")) {
    return "l.ule";
  } else if (al_equal(hd, "u>")) {
    return "l.ugt";
  } else if (al_equal(hd, "u>=")) {
    return "l.uge";
  } else {
    return nullptr;
  }
}

/// Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair.
[[nodiscard]] AlVal xa_air_rt_fbin_op(auto hd) {
  if (al_equal(hd, "fadd")) {
    return al_list("l.fadd", "f64");
  } else if (al_equal(hd, "fsub")) {
    return al_list("l.fsub", "f64");
  } else if (al_equal(hd, "fmul")) {
    return al_list("l.fmul", "f64");
  } else if (al_equal(hd, "fdiv")) {
    return al_list("l.fdiv", "f64");
  } else if (al_equal(hd, "f32-add")) {
    return al_list("l.fadd", "f32");
  } else if (al_equal(hd, "f32-sub")) {
    return al_list("l.fsub", "f32");
  } else if (al_equal(hd, "f32-mul")) {
    return al_list("l.fmul", "f32");
  } else if (al_equal(hd, "f32-div")) {
    return al_list("l.fdiv", "f32");
  } else {
    return nullptr;
  }
}

/// Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol.
[[nodiscard]] AlVal xa_air_rt_fcmp_op(auto hd) {
  if (al_equal(hd, "f==")) {
    return "oeq";
  } else if (al_equal(hd, "f!=")) {
    return "une";
  } else if (al_equal(hd, "f<")) {
    return "olt";
  } else if (al_equal(hd, "f<=")) {
    return "ole";
  } else if (al_equal(hd, "f>")) {
    return "ogt";
  } else if (al_equal(hd, "f>=")) {
    return "oge";
  } else if (al_equal(hd, "f-ord")) {
    return "ord";
  } else {
    return nullptr;
  }
}

/// Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
/// Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
[[nodiscard]] AlVal xa_air_rt_target_chain(auto target) {
  if (al_is_pair(target) && (xa_list_len(target) >= int64_t{8})) {
    return xa_tgt_impl_chain(target);
  } else if (al_equal(target, "x86-64")) {
    return al_list(
      "static",
      "x86-64-linux",
      "linux-glibc",
      "linux",
      "linux-kernel",
      "x86-64",
      "portable"
    );
  } else if (al_equal(target, "aarch64")) {
    return al_list(
      "static",
      "aarch64-linux",
      "linux-glibc",
      "linux",
      "linux-kernel",
      "aarch64",
      "portable"
    );
  } else if (al_is_str(target)) {
    const auto td = xa_tgt_lookup(target);
    if (!al_is_null(td)) {
      return xa_tgt_impl_chain(td);
    } else {
      return al_list(target, "portable");
    }
  } else {
    return al_list("portable");
  }
}

/// Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family.
[[nodiscard]] AlVal xa_air_rt_target_apple_p(auto target) {
  return (!(al_is_null(xa_air_rt_in_list_p("apple", xa_air_rt_target_chain(target)))));
}

/// Reports whether a target string or descriptor belongs to the Windows target family.
[[nodiscard]] AlVal xa_air_rt_target_windows_p(auto target) {
  return (!(al_is_null(xa_air_rt_in_list_p("windows", xa_air_rt_target_chain(target)))));
}

/// Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows).
[[nodiscard]] AlVal xa_air_rt_target_pal_sys_p(auto target) {
  return al_or(
    xa_air_rt_target_apple_p(target),
    [&]() -> AlVal {
      return xa_air_rt_target_windows_p(target);
    }
  );
}

/// Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows.
[[nodiscard]] AlVal xa_air_rt_sys_pal_name(auto sname) {
  if (al_equal(sname, "mmap")) {
    return "rt_pal_sys_mmap";
  } else if (al_equal(sname, "munmap")) {
    return "rt_pal_munmap";
  } else if (al_equal(sname, "mprotect")) {
    return "rt_pal_mprotect";
  } else if (al_equal(sname, "madvise")) {
    return "rt_pal_madvise";
  } else if (al_equal(sname, "close")) {
    return "rt_pal_close";
  } else if (al_equal(sname, "read")) {
    return "rt_pal_read";
  } else if (al_equal(sname, "write")) {
    return "rt_pal_write";
  } else if (al_equal(sname, "openat")) {
    return "rt_pal_sys_openat";
  } else if (al_equal(sname, "exit_group")) {
    return "rt_pal_exit";
  } else if (al_equal(sname, "sched_yield")) {
    return "rt_pal_sched_yield";
  } else if (al_equal(sname, "gettid")) {
    return "rt_pal_tid";
  } else if (al_equal(sname, "getrandom")) {
    return "rt_pal_sys_getrandom";
  } else if (al_equal(sname, "clock_gettime")) {
    return "rt_pal_sys_clock_gettime";
  } else if (al_equal(sname, "nanosleep")) {
    return "rt_pal_sys_nanosleep";
  } else if (al_equal(sname, "futex")) {
    return "rt_pal_sys_futex";
  } else if (al_equal(sname, "fcntl")) {
    return "rt_pal_sys_fcntl";
  } else if (al_equal(sname, "socket")) {
    return "rt_pal_socket";
  } else if (al_equal(sname, "bind")) {
    return "rt_pal_bind";
  } else if (al_equal(sname, "listen")) {
    return "rt_pal_listen";
  } else if (al_equal(sname, "accept4")) {
    return "rt_pal_sys_accept4";
  } else if (al_equal(sname, "connect")) {
    return "rt_pal_connect";
  } else if (al_equal(sname, "sendto")) {
    return "rt_pal_sendto";
  } else if (al_equal(sname, "recvfrom")) {
    return "rt_pal_recvfrom";
  } else if (al_equal(sname, "setsockopt")) {
    return "rt_pal_setsockopt";
  } else if (al_equal(sname, "shutdown")) {
    return "rt_pal_shutdown";
  } else if (al_equal(sname, "ppoll")) {
    return "rt_pal_sys_ppoll";
  } else if (al_equal(sname, "pipe2")) {
    return "rt_pal_sys_pipe2";
  } else if (al_equal(sname, "mkdirat")) {
    return "rt_pal_sys_mkdirat";
  } else if (al_equal(sname, "unlinkat")) {
    return "rt_pal_sys_unlinkat";
  } else if (al_equal(sname, "renameat")) {
    return "rt_pal_sys_renameat";
  } else if (al_equal(sname, "readlinkat")) {
    return "rt_pal_sys_readlinkat";
  } else if (al_equal(sname, "getcwd")) {
    return "rt_pal_getcwd";
  } else if (al_equal(sname, "fchmod")) {
    return "rt_pal_sys_fchmod";
  } else if (al_equal(sname, "fchmodat")) {
    return "rt_pal_sys_fchmodat";
  } else if (al_equal(sname, "wait4")) {
    return "rt_pal_sys_wait4";
  } else if (al_equal(sname, "kill")) {
    return "rt_pal_sys_kill";
  } else if (al_equal(sname, "dup3")) {
    return "rt_pal_sys_dup3";
  } else if (al_equal(sname, "ioctl")) {
    return "rt_pal_sys_ioctl";
  } else if (al_equal(sname, "rt_sigaction")) {
    return "rt_pal_sys_sigaction";
  } else if (al_equal(sname, "prlimit64")) {
    return "rt_pal_sys_prlimit64";
  } else if (al_equal(sname, "getrlimit")) {
    return "rt_pal_sys_getrlimit";
  } else if (al_equal(sname, "prctl")) {
    return "rt_pal_sys_enosys5";
  } else if (al_equal(sname, "seccomp")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "close_range")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "clone")) {
    return "rt_pal_sys_enosys5";
  } else if (al_equal(sname, "execve")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "statx")) {
    return "rt_pal_sys_statx";
  } else if (al_equal(sname, "newfstatat")) {
    return "rt_pal_sys_fstatat";
  } else if (al_equal(sname, "getdents64")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "pread64")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "pwrite64")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "fdatasync")) {
    return "rt_pal_sys_enosys1";
  } else if (al_equal(sname, "ftruncate")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "fallocate")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "fsync")) {
    return "rt_pal_sys_enosys1";
  } else if (al_equal(sname, "flock")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "io_uring_setup")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "io_uring_enter")) {
    return "rt_pal_sys_enosys6";
  } else {
    return "rt_pal_sys_enosys0";
  }
}

/// Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets.
[[nodiscard]] AlVal xa_air_rt_apple_sys_pal_name(auto sname) {
  return xa_air_rt_sys_pal_name(sname);
}

/// Searches (impl ...) arms for the exact key string and returns its body list or nil.
[[nodiscard]] AlVal xa_air_rt_find_impl_arm(auto arms, auto key) {
  if (al_is_null(arms)) {
    return nullptr;
  } else {
    const auto a = al_head(arms);
    const auto k = al_if(al_is_pair(a), [&]() { return xa_air_rt_kw_str(al_head(a)); }, [&]() { return nullptr; });
    if (al_equal(k, key)) {
      return al_tail(a);
    } else {
      return xa_air_rt_find_impl_arm(al_tail(arms), key);
    }
  }
}

/// Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil.
[[nodiscard]] AlVal xa_air_rt_pick_impl_chain(auto arms, auto chain) {
  if (al_is_null(chain)) {
    return nullptr;
  } else {
    const auto hit = xa_air_rt_find_impl_arm(arms, al_head(chain));
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_rt_pick_impl_chain(arms, al_tail(chain));
    }
  }
}

/// Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain.
[[nodiscard]] AlVal xa_air_rt_pick_impl(auto arms, auto target) {
  return xa_air_rt_pick_impl_chain(arms, xa_air_rt_target_chain(target));
}

/// Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments.
[[nodiscard]] AlVal xa_air_rt_sids_ops(auto sids, auto svals, auto acc) {
  if (al_is_null(sids)) {
    return al_reverse(acc);
  } else {
    const auto sid = al_head(sids);
    const auto h = xa_sb_get(sid, svals);
    return xa_air_rt_sids_ops(
      al_tail(sids),
      svals,
      al_cons(al_if(al_is_null(h), [&]() { return al_list(al_sym("imm-i"), int64_t{0}); }, [&]() { return al_tail(h); }), acc)
    );
  }
}

/// Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters.
[[nodiscard]] AlVal xa_air_rt_diff_sids_loop(auto sids, auto v1, auto v2, auto acc) {
  if (al_is_null(sids)) {
    return al_reverse(acc);
  } else {
    const auto sid = al_head(sids);
    const auto h1 = xa_sb_get(sid, v1);
    const auto h2 = xa_sb_get(sid, v2);
    const auto o1 = al_if(al_is_null(h1), [&]() { return nullptr; }, [&]() { return al_tail(h1); });
    const auto o2 = al_if(al_is_null(h2), [&]() { return nullptr; }, [&]() { return al_tail(h2); });
    return xa_air_rt_diff_sids_loop(
      al_tail(sids),
      v1,
      v2,
      al_if(al_equal(o1, o2), [&]() { return acc; }, [&]() { return al_cons(sid, acc); })
    );
  }
}

/// Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map.
[[nodiscard]] AlVal xa_air_rt_mk_blk_params(auto sids, auto pfx, auto stys, auto st, auto params_acc, auto vals_map) {
  if (al_is_null(sids)) {
    return al_list(al_reverse(params_acc), vals_map, st);
  } else {
    const auto sid = al_head(sids);
    const auto ty = al_tail(xa_sb_get(sid, stys));
    const auto vr = xa_air_rt_fresh_val(pfx, st);
    const auto vn = al_head(vr);
    const auto st1 = al_tail(vr);
    return xa_air_rt_mk_blk_params(
      al_tail(sids),
      pfx,
      stys,
      st1,
      al_cons(al_list(vn, ty, nullptr), params_acc),
      xa_sb_put(sid, al_list(al_sym("var"), vn), vals_map)
    );
  }
}

/// Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known.
[[nodiscard]] AlVal xa_air_rt_patch_last_jump(auto fblks, auto target_bid, auto jblk_name, auto args) {
  return xa_air_rt_patch_fblks_loop(fblks, target_bid, jblk_name, args, nullptr);
}

/// Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump.
[[nodiscard]] AlVal xa_air_rt_patch_fblks_loop(auto fblks, auto target_bname, auto jblk_name, auto args, auto acc) {
  if (al_is_null(fblks)) {
    return al_reverse(acc);
  } else {
    const auto fb = al_head(fblks);
    if (al_equal(al_nth(int64_t{0}, fb), target_bname)) {
      const auto nfb = al_list(
        al_nth(int64_t{0}, fb),
        al_nth(int64_t{1}, fb),
        al_nth(int64_t{2}, fb),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jblk_name, args)),
          nullptr,
          nullptr
        ),
        al_nth(int64_t{4}, fb)
      );
      return xa_rev_prepend(acc, al_cons(nfb, al_tail(fblks)));
    } else {
      return xa_air_rt_patch_fblks_loop(
        al_tail(fblks),
        target_bname,
        jblk_name,
        args,
        al_cons(fb, acc)
      );
    }
  }
}

/// Closes the current open block with an unconditional jump carrying block arguments.
[[nodiscard]] AlVal xa_air_rt_close_with_jump(auto bname, auto args, auto st) {
  return xa_air_rt_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), bname, args)),
      nullptr,
      nullptr
    ),
    st
  );
}

/// Distinguishes integer literals from f64 constants during condition and memory-address folding.
[[nodiscard]] AlVal xa_air_rt_int_lit_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)));
}

/// Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests.
[[nodiscard]] AlVal xa_air_rt_const_true_p(auto form) {
  if (al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    al_equal(xa_list_len(form), int64_t{3}) &&
    al_truthy(xa_air_rt_int_lit_p(al_nth(int64_t{1}, form))) &&
    al_truthy(xa_air_rt_int_lit_p(al_nth(int64_t{2}, form)))) {
    const auto hd = xa_air_rt_kw_str(al_head(form));
    return ((al_equal(hd, "==") && (al_nth(int64_t{1}, form) == al_nth(int64_t{2}, form))) ||
      (al_equal(hd, "!=") && (!(al_nth(int64_t{1}, form) == al_nth(int64_t{2}, form)))));
  } else {
    return nullptr;
  }
}

/// Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering.
[[nodiscard]] AlVal xa_air_rt_b1_expr_p(auto form) {
  if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
    return nullptr;
  } else {
    const auto hd = xa_air_rt_kw_str(al_head(form));
    if (!al_is_null(xa_air_rt_cmp_op(hd))) {
      return true;
    } else if (!al_is_null(xa_air_rt_fcmp_op(hd))) {
      return true;
    } else if (al_equal(hd, "not")) {
      return true;
    } else if (al_equal(hd, "and") || al_equal(hd, "or")) {
      if (al_is_null(al_tail(form))) {
        return true;
      } else {
        return xa_air_rt_b1_expr_p(al_nth(int64_t{1}, form));
      }
    } else {
      return nullptr;
    }
  }
}

/// Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
/// whether any `break` exits the enclosing loop.
[[nodiscard]] AlVal xa_air_rt_scan_break_loop(auto wl, auto target) {
  if (al_is_null(wl)) {
    return nullptr;
  } else {
    const auto f = al_head(wl);
    const auto rest = al_tail(wl);
    if (!(al_is_pair(f) && al_truthy(xa_air_proper_list_p(f)))) {
      return xa_air_rt_scan_break_loop(rest, target);
    } else {
      const auto hd = xa_air_rt_kw_str(al_head(f));
      if (al_equal(hd, "break")) {
        return true;
      } else if (al_equal(hd, "while")) {
        return xa_air_rt_scan_break_loop(rest, target);
      } else if (al_equal(hd, "progn")) {
        return xa_air_rt_scan_break_loop(xa_append_fast(al_tail(f), rest), target);
      } else if (al_equal(hd, "let") || al_equal(hd, "let*")) {
        return xa_air_rt_scan_break_loop(xa_append_fast(al_tail(al_tail(f)), rest), target);
      } else if (al_equal(hd, "let-mv")) {
        return xa_air_rt_scan_break_loop(xa_append_fast(al_tail(al_tail(al_tail(f))), rest), target);
      } else if (al_equal(hd, "if")) {
        const auto wl1 = al_if((xa_list_len(f) >= int64_t{4}), [&]() { return al_cons(al_nth(int64_t{3}, f), rest); }, [&]() { return rest; });
        return xa_air_rt_scan_break_loop(al_cons(al_nth(int64_t{2}, f), wl1), target);
      } else if (al_equal(hd, "when") || al_equal(hd, "unless")) {
        return xa_air_rt_scan_break_loop(xa_append_fast(al_tail(al_tail(f)), rest), target);
      } else if (al_equal(hd, "impl")) {
        const auto br = xa_air_rt_pick_impl(al_tail(f), target);
        if (al_is_null(br)) {
          return xa_air_rt_scan_break_loop(rest, target);
        } else {
          return xa_air_rt_scan_break_loop(xa_append_fast(br, rest), target);
        }
      } else {
        return xa_air_rt_scan_break_loop(rest, target);
      }
    }
  }
}

/// Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits.
[[nodiscard]] AlVal xa_air_rt_disp_ok_p(auto d) {
  return ((d >= int64_t{-1048576}) && (d <= int64_t{1048576}));
}

/// Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
/// the accumulated displacement stays in range.
[[nodiscard]] AlVal xa_air_rt_peel_i64_const(auto expr, auto acc) {
  if (al_is_pair(expr) &&
    al_truthy(xa_air_proper_list_p(expr)) &&
    al_equal(xa_list_len(expr), int64_t{3})) {
    const auto hd = xa_air_rt_kw_str(al_head(expr));
    const auto a = al_nth(int64_t{1}, expr);
    const auto b = al_nth(int64_t{2}, expr);
    if (al_equal(hd, "+") &&
      al_truthy(xa_air_rt_int_lit_p(b)) &&
      al_truthy(xa_air_rt_disp_ok_p((acc + b)))) {
      return xa_air_rt_peel_i64_const(a, (acc + b));
    } else if (al_equal(hd, "+") &&
      al_truthy(xa_air_rt_int_lit_p(a)) &&
      al_truthy(xa_air_rt_disp_ok_p((acc + a)))) {
      return xa_air_rt_peel_i64_const(b, (acc + a));
    } else if (al_equal(hd, "-") &&
      al_truthy(xa_air_rt_int_lit_p(b)) &&
      al_truthy(xa_air_rt_disp_ok_p((acc - b)))) {
      return xa_air_rt_peel_i64_const(a, (acc - b));
    } else {
      return al_cons(expr, acc);
    }
  } else {
    return al_cons(expr, acc);
  }
}

/// Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
/// bases, returning `(base . disp)`.
[[nodiscard]] AlVal xa_air_rt_peel_base(auto base_form) {
  if (al_is_pair(base_form) && al_truthy(xa_air_proper_list_p(base_form))) {
    const auto hd = xa_air_rt_kw_str(al_head(base_form));
    const auto n = xa_list_len(base_form);
    if (al_equal(hd, "i64->ptr") && al_equal(n, int64_t{2})) {
      const auto pr = xa_air_rt_peel_i64_const(al_nth(int64_t{1}, base_form), int64_t{0});
      const auto e0 = al_head(pr);
      const auto k0 = al_tail(pr);
      if (al_is_pair(e0) &&
        al_truthy(xa_air_proper_list_p(e0)) &&
        al_equal(xa_list_len(e0), int64_t{2}) &&
        al_equal(xa_air_rt_kw_str(al_head(e0)), "val->i64")) {
        return al_cons(al_nth(int64_t{1}, e0), k0);
      } else if (k0 == int64_t{0}) {
        return al_cons(base_form, int64_t{0});
      } else {
        return al_cons(al_list(al_sym("i64->ptr"), e0), k0);
      }
    } else if (al_equal(hd, "ptr+") &&
      al_equal(n, int64_t{3}) &&
      al_truthy(xa_air_rt_int_lit_p(al_nth(int64_t{2}, base_form))) &&
      al_truthy(xa_air_rt_disp_ok_p(al_nth(int64_t{2}, base_form)))) {
      return al_cons(al_nth(int64_t{1}, base_form), al_nth(int64_t{2}, base_form));
    } else {
      return al_cons(base_form, int64_t{0});
    }
  } else {
    return al_cons(base_form, int64_t{0});
  }
}

/// Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
/// index expression or `nil` for SIB folding.
[[nodiscard]] AlVal xa_air_rt_match_scaled(auto expr, auto scale) {
  if (al_is_pair(expr) &&
    al_truthy(xa_air_proper_list_p(expr)) &&
    al_equal(xa_list_len(expr), int64_t{3})) {
    const auto hd = xa_air_rt_kw_str(al_head(expr));
    const auto a = al_nth(int64_t{1}, expr);
    const auto b = al_nth(int64_t{2}, expr);
    if (al_equal(hd, "*") && al_truthy(xa_air_rt_int_lit_p(b)) && (b == scale)) {
      return a;
    } else if (al_equal(hd, "*") && al_truthy(xa_air_rt_int_lit_p(a)) && (a == scale)) {
      return b;
    } else if (al_equal(hd, "shl") &&
      (scale == int64_t{8}) &&
      al_truthy(xa_air_rt_int_lit_p(b)) &&
      (b == int64_t{3})) {
      return a;
    } else if (al_equal(hd, "shl") &&
      (scale == int64_t{4}) &&
      al_truthy(xa_air_rt_int_lit_p(b)) &&
      (b == int64_t{2})) {
      return a;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported.
[[nodiscard]] AlVal xa_air_rt_native_sib_scale(auto mty) {
  if (al_equal(mty, "i64") || al_equal(mty, "val") || al_equal(mty, "ptr")) {
    return int64_t{8};
  } else if (al_equal(mty, "i32")) {
    return int64_t{4};
  } else if (al_equal(mty, "i8")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp)
[[nodiscard]] AlVal xa_air_rt_fold_mem(auto mty, auto base_form, auto off_form) {
  const auto bp = xa_air_rt_peel_base(base_form);
  const auto b0 = al_head(bp);
  const auto k0 = al_tail(bp);
  const auto op = xa_air_rt_peel_i64_const(off_form, int64_t{0});
  const auto o0 = al_head(op);
  const auto k1 = al_tail(op);
  const auto tot = (k0 + k1);
  const auto sc = xa_air_rt_native_sib_scale(mty);
  if (al_truthy(xa_air_rt_int_lit_p(o0)) && al_truthy(xa_air_rt_disp_ok_p((o0 + tot)))) {
    const auto cdisp = (o0 + tot);
    if ((sc > int64_t{0}) &&
      al_is_pair(b0) &&
      al_truthy(xa_air_proper_list_p(b0)) &&
      al_equal(xa_list_len(b0), int64_t{2}) &&
      al_equal(xa_air_rt_kw_str(al_head(b0)), "i64->ptr") &&
      al_is_pair(al_nth(int64_t{1}, b0)) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, b0))) &&
      al_equal(xa_list_len(al_nth(int64_t{1}, b0)), int64_t{3}) &&
      al_equal(xa_air_rt_kw_str(al_head(al_nth(int64_t{1}, b0))), "+")) {
      const auto a1 = al_nth(int64_t{1}, al_nth(int64_t{1}, b0));
      const auto a2 = al_nth(int64_t{2}, al_nth(int64_t{1}, b0));
      const auto idx2 = al_if((sc == int64_t{1}), [&]() { return a2; }, [&]() { return xa_air_rt_match_scaled(a2, sc); });
      const auto idx1 = [&]() -> AlVal {
        if (!al_is_null(idx2)) {
          return nullptr;
        } else if (sc == int64_t{1}) {
          return nullptr;
        } else {
          return xa_air_rt_match_scaled(a1, sc);
        }
      }();
      if (!al_is_null(idx2)) {
        const auto bp2 = xa_air_rt_peel_base(al_list(al_sym("i64->ptr"), a1));
        if (al_truthy(xa_air_rt_disp_ok_p((cdisp + al_tail(bp2))))) {
          return al_list(al_sym("loadx"), al_head(bp2), idx2, sc, (cdisp + al_tail(bp2)));
        } else {
          return al_list(al_sym("load"), b0, cdisp);
        }
      } else if ((!al_is_null(idx1)) && al_is_sym(a2)) {
        const auto bp2 = xa_air_rt_peel_base(al_list(al_sym("i64->ptr"), a2));
        if (al_truthy(xa_air_rt_disp_ok_p((cdisp + al_tail(bp2))))) {
          return al_list(al_sym("loadx"), al_head(bp2), idx1, sc, (cdisp + al_tail(bp2)));
        } else {
          return al_list(al_sym("load"), b0, cdisp);
        }
      } else {
        return al_list(al_sym("load"), b0, cdisp);
      }
    } else {
      return al_list(al_sym("load"), b0, cdisp);
    }
  } else if ((sc > int64_t{1}) && al_truthy(xa_air_rt_disp_ok_p(tot))) {
    const auto idx = xa_air_rt_match_scaled(o0, sc);
    if (!al_is_null(idx)) {
      return al_list(al_sym("loadx"), b0, idx, sc, tot);
    } else if (k0 == int64_t{0}) {
      return al_list(al_sym("load"), b0, off_form);
    } else {
      return al_list(al_sym("load"), b0, al_list(al_sym("+"), off_form, k0));
    }
  } else if ((sc == int64_t{1}) && al_truthy(xa_air_rt_disp_ok_p(tot))) {
    return al_list(al_sym("loadx"), b0, o0, int64_t{1}, tot);
  } else {
    if (k0 == int64_t{0}) {
      return al_list(al_sym("load"), b0, off_form);
    } else {
      return al_list(al_sym("load"), base_form, off_form);
    }
  }
}

/// Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
/// and eliding constant-true tests) before falling back to value evaluation.
[[nodiscard]] AlVal xa_air_rt_step_cond(auto cond_e, auto tb, auto targs, auto fb, auto fargs, auto kstk, auto st) {
  if (al_truthy(xa_air_rt_const_true_p(cond_e))) {
    return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st));
  } else if (al_is_pair(cond_e) && al_truthy(xa_air_proper_list_p(cond_e))) {
    const auto hd = xa_air_rt_kw_str(al_head(cond_e));
    const auto n = xa_list_len(cond_e);
    if (al_equal(hd, "not") && al_equal(n, int64_t{2})) {
      return xa_air_rt_step_cond(al_nth(int64_t{1}, cond_e), fb, fargs, tb, targs, kstk, st);
    } else if (al_equal(hd, "and") && al_equal(n, int64_t{1})) {
      return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st));
    } else if (al_equal(hd, "and") && al_equal(n, int64_t{2})) {
      return xa_air_rt_step_cond(al_nth(int64_t{1}, cond_e), tb, targs, fb, fargs, kstk, st);
    } else if (al_equal(hd, "and") &&
      (n >= int64_t{3}) &&
      al_truthy(xa_air_rt_b1_expr_p(al_nth(int64_t{1}, cond_e)))) {
      const auto brm = xa_air_rt_fresh_blk("ca_", st);
      const auto mid = al_head(brm);
      const auto rest_e = al_if(al_equal(n, int64_t{3}), [&]() { return al_nth(int64_t{2}, cond_e); }, [&]() { return al_cons(al_sym("and"), al_tail(al_tail(cond_e))); });
      return xa_air_rt_step_cond(
        al_nth(int64_t{1}, cond_e),
        mid,
        nullptr,
        fb,
        fargs,
        al_cons(al_list(al_sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs), kstk),
        al_tail(brm)
      );
    } else if (al_equal(hd, "or") && al_equal(n, int64_t{1})) {
      return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(fb, fargs, st));
    } else if (al_equal(hd, "or") && al_equal(n, int64_t{2})) {
      return xa_air_rt_step_cond(al_nth(int64_t{1}, cond_e), tb, targs, fb, fargs, kstk, st);
    } else if (al_equal(hd, "or") &&
      (n >= int64_t{3}) &&
      al_truthy(xa_air_rt_b1_expr_p(al_nth(int64_t{1}, cond_e)))) {
      const auto brm = xa_air_rt_fresh_blk("co_", st);
      const auto mid = al_head(brm);
      const auto rest_e = al_if(al_equal(n, int64_t{3}), [&]() { return al_nth(int64_t{2}, cond_e); }, [&]() { return al_cons(al_sym("or"), al_tail(al_tail(cond_e))); });
      return xa_air_rt_step_cond(
        al_nth(int64_t{1}, cond_e),
        tb,
        targs,
        mid,
        nullptr,
        al_cons(al_list(al_sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs), kstk),
        al_tail(brm)
      );
    } else {
      return xa_air_rt_step(
        al_list(al_sym("expr"), cond_e),
        al_cons(al_list(al_sym("k-br-cond"), tb, targs, fb, fargs), kstk),
        st
      );
    }
  } else {
    return xa_air_rt_step(
      al_list(al_sym("expr"), cond_e),
      al_cons(al_list(al_sym("k-br-cond"), tb, targs, fb, fargs), kstk),
      st
    );
  }
}

/// Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots).
[[nodiscard]] AlVal xa_air_rt_tc_slot_ty(auto sname) {
  const auto info = xa_air_tc_slot_info(sname);
  if (al_is_null(info)) {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unknown TC slot ", sname)));
  } else if (al_truthy(al_nth(int64_t{1}, info))) {
    return "val";
  } else {
    return "i64";
  }
}

/// Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound.
[[nodiscard]] AlVal xa_air_rt_eval_var(auto nm, auto st) {
  const auto key = al_if(al_is_str(nm), [&]() { return nm; }, [&]() { return al_format_sexp(nm); });
  const auto h = xa_sb_get(key, xa_air_rt_st_env(st));
  const auto sid = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); });
  if (al_is_null(sid)) {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unbound variable ", key)));
  } else {
    const auto vop = al_tail(xa_sb_get(sid, xa_air_rt_st_svals(st)));
    const auto ty = al_tail(xa_sb_get(sid, xa_air_rt_st_stys(st)));
    return al_cons(vop, ty);
  }
}

/// Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs.
[[nodiscard]] AlVal xa_air_rt_parse_mv_bindings(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_equal(xa_list_len(b), int64_t{2}))) {
      throw std::runtime_error(al_str("xa-air-rt: let-mv binding must be (name ty)"));
    } else {
      const auto nm = xa_air_ident_str(al_nth(int64_t{0}, b));
      const auto ty = xa_air_rt_parse_ty(al_nth(int64_t{1}, b));
      if (!al_is_str(nm)) {
        throw std::runtime_error(al_str("xa-air-rt: let-mv binding name must be identifier"));
      } else {
        return xa_air_rt_parse_mv_bindings(al_tail(bs), al_cons(al_cons(nm, ty), acc));
      }
    }
  }
}

/// Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call).
[[nodiscard]] AlVal xa_air_rt_fresh_mv_dsts(auto bs, auto pfx, auto st, auto dsts_rev, auto vars_rev) {
  if (al_is_null(bs)) {
    return al_list(al_reverse(dsts_rev), al_reverse(vars_rev), st);
  } else {
    const auto b = al_head(bs);
    const auto nm = al_head(b);
    const auto ty = al_tail(b);
    const auto vr = xa_air_rt_fresh_val(pfx, st);
    const auto vn = al_head(vr);
    return xa_air_rt_fresh_mv_dsts(
      al_tail(bs),
      pfx,
      al_tail(vr),
      al_cons(al_list(vn, ty), dsts_rev),
      al_cons(al_list(nm, ty, al_list(al_sym("var"), vn)), vars_rev)
    );
  }
}

/// Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD).
[[nodiscard]] AlVal xa_air_rt_emit_popcnt_swar(auto op, auto st) {
  const auto s1 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.shr",
    al_list(op, al_list(al_sym("imm-i"), int64_t{1})),
    st
  );
  const auto m1 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.and",
    al_list(al_head(al_head(s1)), al_list(al_sym("imm-i"), int64_t{6148914691236517205LL})),
    al_tail(s1)
  );
  const auto x1 = xa_air_rt_emit1("ps_", "i64", "l.sub", al_list(op, al_head(al_head(m1))), al_tail(m1));
  const auto a2 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.and",
    al_list(al_head(al_head(x1)), al_list(al_sym("imm-i"), int64_t{3689348814741910323LL})),
    al_tail(x1)
  );
  const auto s2 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.shr",
    al_list(al_head(al_head(x1)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(a2)
  );
  const auto b2 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.and",
    al_list(al_head(al_head(s2)), al_list(al_sym("imm-i"), int64_t{3689348814741910323LL})),
    al_tail(s2)
  );
  const auto x2 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.add",
    al_list(al_head(al_head(a2)), al_head(al_head(b2))),
    al_tail(b2)
  );
  const auto s3 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.shr",
    al_list(al_head(al_head(x2)), al_list(al_sym("imm-i"), int64_t{4})),
    al_tail(x2)
  );
  const auto a3 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.add",
    al_list(al_head(al_head(x2)), al_head(al_head(s3))),
    al_tail(s3)
  );
  const auto x3 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.and",
    al_list(al_head(al_head(a3)), al_list(al_sym("imm-i"), int64_t{1085102592571150095LL})),
    al_tail(a3)
  );
  const auto p4 = xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.mul",
    al_list(al_head(al_head(x3)), al_list(al_sym("imm-i"), int64_t{72340172838076673LL})),
    al_tail(x3)
  );
  return xa_air_rt_emit1(
    "ps_",
    "i64",
    "l.shr",
    al_list(al_head(al_head(p4)), al_list(al_sym("imm-i"), int64_t{56})),
    al_tail(p4)
  );
}

/// Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not).
[[nodiscard]] AlVal xa_air_rt_apply_unop(auto hd, auto pair_op, auto st) {
  const auto op = al_head(pair_op);
  if (al_equal(hd, "val->i64")) {
    return xa_air_rt_emit1("vb_", "i64", "l.val.bits", al_list(op), st);
  } else if (al_equal(hd, "i64->val")) {
    return xa_air_rt_emit1("iv_", "val", "l.val.from.i64", al_list(op), st);
  } else if (al_equal(hd, "ptr->i64")) {
    return xa_air_rt_emit1("pi_", "i64", "l.ptr.to.i64", al_list(op), st);
  } else if (al_equal(hd, "i64->ptr")) {
    return xa_air_rt_emit1("ip_", "ptr", "l.i64.to.ptr", al_list(op), st);
  } else if (al_equal(hd, "fix-word")) {
    return xa_air_rt_emit1("fx_", "val", "l.fix.word", al_list(op), st);
  } else if (al_equal(hd, "neg")) {
    return xa_air_rt_emit1("ng_", "i64", "l.neg", al_list(op), st);
  } else if (al_equal(hd, "fsqrt")) {
    return xa_air_rt_emit1("sq_", "f64", "l.fsqrt", al_list(op), st);
  } else if (al_equal(hd, "ffloor")) {
    return xa_air_rt_emit1("fl_", "f64", "l.ffloor", al_list(op), st);
  } else if (al_equal(hd, "fceil")) {
    return xa_air_rt_emit1("cl_", "f64", "l.fceil", al_list(op), st);
  } else if (al_equal(hd, "ftrunc")) {
    return xa_air_rt_emit1("tr_", "f64", "l.ftrunc", al_list(op), st);
  } else if (al_equal(hd, "i64->f64")) {
    return xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.i64", al_list(op), st);
  } else if (al_equal(hd, "f64->i64")) {
    return xa_air_rt_emit1("ci_", "i64", "l.cvt.i64.f64", al_list(op), st);
  } else if (al_equal(hd, "f32->f64")) {
    return xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.f32", al_list(op), st);
  } else if (al_equal(hd, "f64->f32")) {
    return xa_air_rt_emit1("cf_", "f32", "l.cvt.f32.f64", al_list(op), st);
  } else if (al_equal(hd, "popcnt")) {
    return xa_air_rt_emit1("pc_", "i64", "l.popcnt", al_list(op), st);
  } else if (al_equal(hd, "popcnt-swar")) {
    return xa_air_rt_emit_popcnt_swar(op, st);
  } else if (al_equal(hd, "clz")) {
    return xa_air_rt_emit1("lz_", "i64", "l.clz", al_list(op), st);
  } else if (al_equal(hd, "ctz")) {
    return xa_air_rt_emit1("tz_", "i64", "l.ctz", al_list(op), st);
  } else if (al_equal(hd, "bswap32")) {
    return xa_air_rt_emit1("bs_", "i32", "l.bswap", al_list(op), st);
  } else if (al_equal(hd, "bswap64")) {
    return xa_air_rt_emit1("bs_", "i64", "l.bswap", al_list(op), st);
  } else if (al_equal(hd, "not")) {
    const auto r1 = xa_air_rt_emit1(
      "nz_",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), op),
      st
    );
    return xa_air_rt_emit1(
      "nt_",
      "b1",
      "l.eq",
      al_list(al_head(al_head(r1)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(r1)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unknown unary op ", hd)));
  }
}

/// Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
/// or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
[[nodiscard]] AlVal xa_air_rt_s_guard(auto opc, auto a, auto b, auto err_ref, auto st) {
  const auto c = xa_air_rt_emit1("ck_", "b1", opc, al_list(a, b), st);
  const auto nx = xa_air_rt_fresh_blk("sck_", al_tail(c));
  const auto br = xa_air_mk_term(
    "br",
    al_list(al_head(al_head(c)), err_ref, al_list(al_sym("blk-ref"), al_head(nx), nullptr)),
    nullptr,
    nullptr
  );
  return al_cons(al_head(nx), xa_air_rt_close_blk(br, al_tail(nx)));
}

/// Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
/// `("addk" x k)` sets tmp = x + k.
/// Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
[[nodiscard]] AlVal xa_air_rt_s_guards_loop(auto specs, auto tmp, auto err_ref, auto nxt, auto st) {
  if (al_is_null(specs)) {
    return al_cons(nxt, st);
  } else {
    const auto st1 = al_if(al_is_null(nxt), [&]() { return st; }, [&]() { return xa_air_rt_open_blk(nxt, nullptr, nullptr, st); });
    const auto sp = al_head(specs);
    if (al_equal(al_head(sp), "subk") || al_equal(al_head(sp), "addk")) {
      const auto r = xa_air_rt_emit1(
        "lm_",
        "i64",
        (al_equal(al_head(sp), "subk") ? "l.sub" : "l.add"),
        al_list(al_nth(int64_t{1}, sp), al_list(al_sym("imm-i"), al_nth(int64_t{2}, sp))),
        st1
      );
      return xa_air_rt_s_guards_loop(
        al_tail(specs),
        al_head(al_head(r)),
        err_ref,
        nullptr,
        al_tail(r)
      );
    } else {
      const auto g = xa_air_rt_s_guard(
        al_head(sp),
        al_nth(int64_t{1}, sp),
        al_if(al_eq(al_nth(int64_t{2}, sp), al_sym("tmp")), [&]() { return tmp; }, [&]() { return al_nth(int64_t{2}, sp); }),
        err_ref,
        st1
      );
      return xa_air_rt_s_guards_loop(al_tail(specs), tmp, err_ref, al_head(g), al_tail(g));
    }
  }
}

/// Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
/// opens the in-bounds continuation block.
[[nodiscard]] AlVal xa_air_rt_s_guarded(auto specs, auto st) {
  const auto chk = [&]() -> AlVal {
    if (al_is_null(specs)) {
      throw std::runtime_error(al_str("xa-air-rt: checked access without guards"));
    } else {
      return true;
    }
  }();
  const auto err = xa_air_rt_fresh_blk("soob_", st);
  const auto pc = xa_air_rt_st_pcache(st);
  const auto r = xa_air_rt_s_guards_loop(
    specs,
    nullptr,
    al_list(al_sym("blk-ref"), al_head(err), nullptr),
    nullptr,
    al_tail(err)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_open_blk(al_head(err), nullptr, al_list("cold"), al_tail(r));
  [[maybe_unused]] const auto _x_th_2 = xa_air_rt_close_blk(
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_air_rt_open_blk(al_head(r), nullptr, nullptr, _x_th_2);
  return xa_air_rt_st_set_pcache_to(pc, _x_th_3);
}

/// Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines.
[[nodiscard]] AlVal xa_air_rt_st_set_pcache_to(auto c, auto st) {
  return xa_air_rt_st_set_pcache(st, c);
}

/// Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
/// len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
/// "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
[[nodiscard]] AlVal xa_air_rt_s_idx_specs(auto mode, auto len, auto idx, auto span) {
  const auto neg = al_list("l.lt", idx, al_list(al_sym("imm-i"), int64_t{0}));
  const auto has_end = (al_equal(mode, "both") || al_equal(mode, "end"));
  if ((span > int64_t{1}) && al_equal(mode, "range")) {
    return al_list(al_list("subk", len, span), al_list("l.ugt", idx, al_sym("tmp")));
  } else if ((span > int64_t{1}) &&
    al_equal(mode, "bounded") &&
    al_eq(xa_air_v_op_tag(idx), al_sym("imm-i"))) {
    return al_list(al_list("l.lt", len, al_list(al_sym("imm-i"), (xa_air_v_op_arg1(idx) + span))));
  } else if ((span > int64_t{1}) && al_equal(mode, "bounded")) {
    return al_list(al_list("addk", idx, span), al_list("l.lt", len, al_sym("tmp")));
  } else if (!(al_truthy(has_end) || al_equal(mode, "neg") || al_equal(mode, "none"))) {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unknown typed Alien-S check mode ", al_str(mode))));
  } else if ((span > int64_t{1}) && al_truthy(has_end)) {
    return al_list(
      al_list("l.lt", len, al_list(al_sym("imm-i"), span)),
      al_list("subk", len, span),
      al_list("l.ugt", idx, al_sym("tmp"))
    );
  } else if (al_equal(mode, "none")) {
    return nullptr;
  } else if (span > int64_t{1}) {
    return al_list(neg);
  } else if (al_equal(mode, "both")) {
    return al_list(neg, al_list("l.ge", idx, len));
  } else if (al_equal(mode, "end")) {
    return al_list(al_list("l.ge", idx, len));
  } else {
    return al_list(neg);
  }
}

/// Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte.
[[nodiscard]] AlVal xa_air_rt_s_byte_at(auto mode, auto ptr, auto len, auto idx, auto st) {
  const auto st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len, idx, int64_t{1}), st);
  const auto byte = xa_air_rt_emit1(
    "ld_",
    "i8",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i8"), ptr, idx),
    st1
  );
  return xa_air_rt_emit1(
    "cv_",
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_head(al_head(byte))),
    al_tail(byte)
  );
}

/// Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian).
[[nodiscard]] AlVal xa_air_rt_s_load_u64(auto mode, auto ptr, auto len, auto idx, auto st) {
  const auto st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len, idx, int64_t{8}), st);
  return xa_air_rt_emit1(
    "ld_",
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), ptr, idx),
    st1
  );
}

/// Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
/// (unsigned val > 255) before truncating and storing i8.
[[nodiscard]] AlVal xa_air_rt_s_byte_put(auto mode, auto ptr, auto len, auto idx, auto val, auto st) {
  const auto specs = xa_append_fast(
    xa_air_rt_s_idx_specs(mode, len, idx, int64_t{1}),
    al_list(al_list("l.ugt", val, al_list(al_sym("imm-i"), int64_t{255})))
  );
  const auto st1 = xa_air_rt_s_guarded(specs, st);
  const auto bval = xa_air_rt_emit1(
    "cv_",
    "i8",
    "l.trunc",
    al_list(al_list(al_sym("imm-type"), "i8"), val),
    st1
  );
  return xa_air_rt_emit0(
    "l.store",
    al_list(al_list(al_sym("imm-type"), "i8"), ptr, idx, al_head(al_head(bval))),
    al_tail(bval)
  );
}

/// Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string.
[[nodiscard]] AlVal xa_air_rt_s_width_ty(auto w) {
  if (w == int64_t{1}) {
    return "i8";
  } else if (w == int64_t{2}) {
    return "i16";
  } else if (w == int64_t{4}) {
    return "i32";
  } else if (w == int64_t{8}) {
    return "i64";
  } else {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unsupported Alien-S width ", al_str(w))));
  }
}

/// Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
/// stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
/// the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
[[nodiscard]] AlVal xa_air_rt_s_addr(auto ptr, auto idx, auto off, auto st) {
  if (off == int64_t{0}) {
    return al_cons(al_cons(ptr, idx), st);
  } else if (al_eq(xa_air_v_op_tag(idx), al_sym("imm-i"))) {
    return al_cons(al_cons(ptr, al_list(al_sym("imm-i"), xa_air_opt_i64_wrap((xa_air_v_op_arg1(idx) + off)))), st);
  } else {
    const auto key = al_cat(al_str(ptr), al_cat(" ", al_str(idx)));
    const auto pc = xa_air_rt_st_pcache(st);
    const auto hit = al_if((al_eq(xa_air_v_op_tag(ptr), al_sym("var")) && al_eq(xa_air_v_op_tag(idx), al_sym("var"))), [&]() { return al_assoc(key, pc); }, [&]() { return nullptr; });
    if (!al_is_null(hit)) {
      return al_cons(al_cons(al_tail(hit), al_list(al_sym("imm-i"), off)), st);
    } else {
      const auto r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", al_list(ptr, idx), st);
      return al_cons(al_cons(al_head(al_head(r)), al_list(al_sym("imm-i"), off)), xa_air_rt_st_set_pcache(al_tail(r), al_cons(al_cons(key, al_head(al_head(r))), pc)));
    }
  }
}

/// Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
/// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
/// and zero-extends sub-64-bit loads.
[[nodiscard]] AlVal xa_air_rt_s_load_w(auto w, auto off, auto mode, auto ptr, auto len, auto idx, auto st) {
  const auto ok_off = [&]() -> AlVal {
    if (al_is_int(off) && (off >= int64_t{0}) && ((off + w) <= int64_t{65544})) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-air-rt: invalid Alien-S field offset ", al_str(off))));
    }
  }();
  const auto specs = xa_air_rt_s_idx_specs(mode, len, idx, (off + w));
  const auto st1 = al_if(al_is_null(specs), [&]() { return st; }, [&]() { return xa_air_rt_s_guarded(specs, st); });
  const auto ad = xa_air_rt_s_addr(ptr, idx, off, st1);
  const auto mty = xa_air_rt_s_width_ty(w);
  const auto ld = xa_air_rt_emit1(
    "ld_",
    mty,
    "l.load",
    al_list(al_list(al_sym("imm-type"), mty), al_head(al_head(ad)), al_tail(al_head(ad))),
    al_tail(ad)
  );
  if (w == int64_t{8}) {
    return ld;
  } else {
    return xa_air_rt_emit1(
      "cv_",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_head(al_head(ld))),
      al_tail(ld)
    );
  }
}

/// True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`.
[[nodiscard]] AlVal xa_air_rt_s_imm_fits_p(auto val, auto vmax) {
  return al_and(
    al_eq(xa_air_v_op_tag(val), al_sym("imm-i")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto k = xa_air_v_op_arg1(val);
        return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= vmax));
      }();
    }
  );
}

/// Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
/// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
/// storing; an in-range literal needs no value guard.
[[nodiscard]] AlVal xa_air_rt_s_put_w(auto w, auto off, auto mode, auto ptr, auto len, auto idx, auto val, auto st) {
  const auto ok_off = [&]() -> AlVal {
    if (al_is_int(off) && (off >= int64_t{0}) && ((off + w) <= int64_t{65544})) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-air-rt: invalid Alien-S field offset ", al_str(off))));
    }
  }();
  const auto ispecs = xa_air_rt_s_idx_specs(mode, len, idx, (off + w));
  const auto vmax = [&]() -> AlVal {
    if (w == int64_t{1}) {
      return int64_t{255};
    } else if (w == int64_t{2}) {
      return int64_t{65535};
    } else if (w == int64_t{4}) {
      return int64_t{4294967295LL};
    } else {
      return int64_t{-1};
    }
  }();
  const auto lit_p = al_and((vmax >= int64_t{0}), [&]() -> AlVal { return xa_air_rt_s_imm_fits_p(val, vmax); });
  const auto specs = al_if(((vmax >= int64_t{0}) && (!al_truthy(lit_p))), [&]() { return xa_append_fast(ispecs, al_list(al_list("l.ugt", val, al_list(al_sym("imm-i"), vmax)))); }, [&]() { return ispecs; });
  const auto st1 = al_if(al_is_null(specs), [&]() { return st; }, [&]() { return xa_air_rt_s_guarded(specs, st); });
  const auto ad = xa_air_rt_s_addr(ptr, idx, off, st1);
  const auto mty = xa_air_rt_s_width_ty(w);
  if (w == int64_t{8}) {
    return xa_air_rt_emit0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), mty),
        al_head(al_head(ad)),
        al_tail(al_head(ad)),
        val
      ),
      al_tail(ad)
    );
  } else {
    const auto tval = xa_air_rt_emit1(
      "cv_",
      mty,
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), mty), val),
      al_tail(ad)
    );
    return xa_air_rt_emit0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), mty),
        al_head(al_head(ad)),
        al_tail(al_head(ad)),
        al_head(al_head(tval))
      ),
      al_tail(tval)
    );
  }
}

/// Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
/// Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
/// offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
[[nodiscard]] AlVal xa_air_rt_s_mmio_checked(auto w, auto mode, auto len, auto base, auto idx, auto val, auto st) {
  const auto mask = [&]() -> AlVal {
    if (w == int64_t{1}) {
      return int64_t{0};
    } else if (w == int64_t{2}) {
      return int64_t{1};
    } else if (w == int64_t{4}) {
      return int64_t{3};
    } else if (w == int64_t{8}) {
      return int64_t{7};
    } else {
      throw std::runtime_error(al_str("xa-air-rt: invalid MMIO width"));
    }
  }();
  const auto native_p = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
      throw std::runtime_error(al_str("Alien-S: MMIO is not supported on wasm32"));
    } else {
      return true;
    }
  }();
  const auto vmax = [&]() -> AlVal {
    if (w == int64_t{1}) {
      return int64_t{255};
    } else if (w == int64_t{2}) {
      return int64_t{65535};
    } else if (w == int64_t{4}) {
      return int64_t{4294967295LL};
    } else {
      return int64_t{-1};
    }
  }();
  const auto bchecks = xa_air_rt_s_idx_specs(mode, len, idx, w);
  const auto vchecks = [&]() -> AlVal {
    if (al_truthy(val) &&
      (vmax >= int64_t{0}) &&
      (!(al_truthy(xa_air_rt_s_imm_fits_p(val, vmax))))) {
      return xa_append_fast(bchecks, al_list(al_list("l.ugt", val, al_list(al_sym("imm-i"), vmax))));
    } else {
      return bchecks;
    }
  }();
  if (mask == int64_t{0}) {
    if (al_is_null(vchecks)) {
      return st;
    } else {
      return xa_air_rt_s_guarded(vchecks, st);
    }
  } else {
    const auto idx_al = (al_eq(xa_air_v_op_tag(idx), al_sym("imm-i")) &&
      (al_mod(xa_air_v_op_arg1(idx), w) == int64_t{0}));
    const auto low = [&]() -> AlVal {
      if (al_truthy(idx_al)) {
        return xa_air_rt_emit1(
          "ma_",
          "i64",
          "l.and",
          al_list(base, al_list(al_sym("imm-i"), mask)),
          st
        );
      } else {
        const auto bits = xa_air_rt_emit1("mo_", "i64", "l.or", al_list(base, idx), st);
        return xa_air_rt_emit1(
          "ma_",
          "i64",
          "l.and",
          al_list(al_head(al_head(bits)), al_list(al_sym("imm-i"), mask)),
          al_tail(bits)
        );
      }
    }();
    return xa_air_rt_s_guarded(
      al_cons(al_list("l.ne", al_head(al_head(low)), al_list(al_sym("imm-i"), int64_t{0})), vchecks),
      al_tail(low)
    );
  }
}

/// Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list.
// local
[[nodiscard]] AlVal xa_air_rt_isa_attrs(auto kind, auto sysreg, auto st) {
  const auto info = xa_air_isa_info(kind);
  [[maybe_unused]] const auto _ok = [&]() -> AlVal {
    if (al_is_null(info)) {
      throw std::runtime_error(al_str(al_cat("xa-air-rt: unknown ISA intrinsic ", kind)));
    } else {
      return true;
    }
  }();
  const auto arch = al_nth(int64_t{0}, info);
  const auto chain = xa_air_rt_target_chain(xa_air_rt_st_target(st));
  [[maybe_unused]] const auto _tgt = [&]() -> AlVal {
    if (al_equal(arch, "x64")) {
      if (al_truthy(xa_air_rt_in_list_p("x86-64", chain))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: x86-64 ISA intrinsic ", kind, " is not supported on this target")));
      }
    } else if (al_equal(arch, "a64")) {
      if (al_truthy(xa_air_rt_in_list_p("aarch64", chain))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Alien-S: AArch64 ISA intrinsic ", kind, " is not supported on this target")));
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Alien-S: unsupported ISA arch for ", kind)));
    }
  }();
  if (al_is_null(sysreg)) {
    return al_list(al_list("isa", kind));
  } else {
    return al_list(al_list("isa", kind), al_list("sysreg", sysreg));
  }
}

/// Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI.
[[nodiscard]] AlVal xa_air_rt_s_mmio_load(auto extra, auto vals, auto st) {
  const auto w = al_if(al_is_pair(extra), [&]() { return al_head(extra); }, [&]() { return extra; });
  const auto mode = al_if(al_is_pair(extra), [&]() { return xa_air_rt_kw_str(al_tail(extra)); }, [&]() { return "both"; });
  const auto ptr = al_head(al_nth(int64_t{0}, vals));
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto st1 = xa_air_rt_s_mmio_checked(
    w,
    mode,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    nullptr,
    st
  );
  const auto ty = xa_air_rt_s_width_ty(w);
  const auto ld = xa_air_rt_emit1(
    "mv_",
    ty,
    "l.load.vol",
    al_list(al_list(al_sym("imm-type"), ty), ptr, idx),
    st1
  );
  if (w == int64_t{8}) {
    return ld;
  } else {
    return xa_air_rt_emit1(
      "cv_",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_head(al_head(ld))),
      al_tail(ld)
    );
  }
}

/// Issues a single volatile register write (never a read/modify/write) after validation.
[[nodiscard]] AlVal xa_air_rt_s_mmio_put(auto extra, auto vals, auto st) {
  const auto w = al_if(al_is_pair(extra), [&]() { return al_head(extra); }, [&]() { return extra; });
  const auto mode = al_if(al_is_pair(extra), [&]() { return xa_air_rt_kw_str(al_tail(extra)); }, [&]() { return "both"; });
  const auto ptr = al_head(al_nth(int64_t{0}, vals));
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto val = al_head(al_nth(int64_t{4}, vals));
  const auto st1 = xa_air_rt_s_mmio_checked(
    w,
    mode,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    val,
    st
  );
  const auto ty = xa_air_rt_s_width_ty(w);
  const auto v = [&]() -> AlVal {
    if (w == int64_t{8}) {
      return al_cons(val, st1);
    } else {
      const auto tr = xa_air_rt_emit1(
        "cv_",
        ty,
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), ty), val),
        st1
      );
      return al_cons(al_head(al_head(tr)), al_tail(tr));
    }
  }();
  return xa_air_rt_emit0(
    "l.store.vol",
    al_list(al_list(al_sym("imm-type"), ty), ptr, idx, al_head(v)),
    al_tail(v)
  );
}

/// Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation.
[[nodiscard]] AlVal xa_air_rt_s_atomic_checked(auto extra, auto len, auto base, auto idx, auto st) {
  const auto al_p = al_head(extra);
  const auto mode = xa_air_rt_kw_str(al_tail(extra));
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
      throw std::runtime_error(al_str("Alien-S: atomic slice ops are not supported on wasm32"));
    } else {
      return true;
    }
  }();
  const auto bchecks = xa_air_rt_s_idx_specs(mode, len, idx, int64_t{8});
  if (al_truthy(al_p)) {
    if (al_is_null(bchecks)) {
      return st;
    } else {
      return xa_air_rt_s_guarded(bchecks, st);
    }
  } else {
    const auto idx_al = (al_eq(xa_air_v_op_tag(idx), al_sym("imm-i")) &&
      (al_mod(xa_air_v_op_arg1(idx), int64_t{8}) == int64_t{0}));
    const auto low = [&]() -> AlVal {
      if (al_truthy(idx_al)) {
        return xa_air_rt_emit1(
          "aa_",
          "i64",
          "l.and",
          al_list(base, al_list(al_sym("imm-i"), int64_t{7})),
          st
        );
      } else {
        const auto bits = xa_air_rt_emit1("ao_", "i64", "l.or", al_list(base, idx), st);
        return xa_air_rt_emit1(
          "aa_",
          "i64",
          "l.and",
          al_list(al_head(al_head(bits)), al_list(al_sym("imm-i"), int64_t{7})),
          al_tail(bits)
        );
      }
    }();
    return xa_air_rt_s_guarded(
      al_cons(al_list("l.ne", al_head(al_head(low)), al_list(al_sym("imm-i"), int64_t{0})), bchecks),
      al_tail(low)
    );
  }
}

/// `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
/// index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
/// immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
[[nodiscard]] AlVal xa_air_rt_s_atomic_addr(auto ptr, auto idx, auto st) {
  if (al_eq(xa_air_v_op_tag(idx), al_sym("imm-i")) &&
    (al_mod(xa_air_v_op_arg1(idx), int64_t{8}) == int64_t{0})) {
    return al_cons(al_cons(ptr, idx), st);
  } else {
    const auto r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", al_list(ptr, idx), st);
    return al_cons(al_cons(al_head(al_head(r)), al_list(al_sym("imm-i"), int64_t{0})), al_tail(r));
  }
}

/// Issues a checked 64-bit acquire atomic load from a byte slice.
[[nodiscard]] AlVal xa_air_rt_s_atomic_load(auto extra, auto vals, auto st) {
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto st1 = xa_air_rt_s_atomic_checked(
    extra,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    st
  );
  const auto ad = xa_air_rt_s_atomic_addr(al_head(al_nth(int64_t{0}, vals)), idx, st1);
  return xa_air_rt_emit1_attrs(
    "la_",
    "i64",
    "l.load.acq",
    al_list(al_list(al_sym("imm-type"), "i64"), al_head(al_head(ad)), al_tail(al_head(ad))),
    al_list(al_list("ord", "acq")),
    al_tail(ad)
  );
}

/// Issues a checked 64-bit release atomic store to a mutable byte slice.
[[nodiscard]] AlVal xa_air_rt_s_atomic_store(auto extra, auto vals, auto st) {
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto val = al_head(al_nth(int64_t{4}, vals));
  const auto st1 = xa_air_rt_s_atomic_checked(
    extra,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    st
  );
  const auto ad = xa_air_rt_s_atomic_addr(al_head(al_nth(int64_t{0}, vals)), idx, st1);
  return xa_air_rt_emit0_attrs(
    "l.store.rel",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_head(al_head(ad)),
      al_tail(al_head(ad)),
      val
    ),
    al_list(al_list("ord", "rel")),
    al_tail(ad)
  );
}

/// Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word.
[[nodiscard]] AlVal xa_air_rt_s_atomic_cas(auto extra, auto vals, auto st) {
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto exp_ = al_head(al_nth(int64_t{4}, vals));
  const auto des = al_head(al_nth(int64_t{5}, vals));
  const auto st1 = xa_air_rt_s_atomic_checked(
    extra,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    st
  );
  const auto ad = xa_air_rt_s_atomic_addr(al_head(al_nth(int64_t{0}, vals)), idx, st1);
  return xa_air_rt_emit1_attrs(
    "ac_",
    "i64",
    "l.cas",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_head(al_head(ad)),
      al_tail(al_head(ad)),
      exp_,
      des
    ),
    al_list(al_list("ord", "sc")),
    al_tail(ad)
  );
}

/// Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word.
[[nodiscard]] AlVal xa_air_rt_s_atomic_xadd(auto extra, auto vals, auto st) {
  const auto idx = al_head(al_nth(int64_t{3}, vals));
  const auto delta = al_head(al_nth(int64_t{4}, vals));
  const auto st1 = xa_air_rt_s_atomic_checked(
    extra,
    al_head(al_nth(int64_t{1}, vals)),
    al_head(al_nth(int64_t{2}, vals)),
    idx,
    st
  );
  const auto ad = xa_air_rt_s_atomic_addr(al_head(al_nth(int64_t{0}, vals)), idx, st1);
  return xa_air_rt_emit1_attrs(
    "ax_",
    "i64",
    "l.xadd",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_head(al_head(ad)),
      al_tail(al_head(ad)),
      delta
    ),
    al_list(al_list("ord", "sc")),
    al_tail(ad)
  );
}

/// Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees.
[[nodiscard]] AlVal xa_air_rt_s_call_leaf(auto callee, auto vals, auto st) {
  const auto ops = xa_air_rt_collect_ops(vals, nullptr);
  return xa_air_rt_emit1_attrs(
    "sl_",
    "i64",
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), al_head(callee)), ops),
    al_list(
      al_list("nogc", true),
      al_list("eff", (al_truthy(al_tail(callee)) ? int64_t{227} : int64_t{99}))
    ),
    st
  );
}

/// Emits a volatile load after rejecting wasm32 targets.
// local
[[nodiscard]] AlVal xa_air_rt_emit_load_vol(auto mty, auto vals, auto st) {
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
      throw std::runtime_error(al_str("Alien-S: MMIO is not supported on wasm32"));
    } else {
      return true;
    }
  }();
  return xa_air_rt_emit1(
    "lv_",
    mty,
    "l.load.vol",
    al_list(
      al_list(al_sym("imm-type"), mty),
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals))
    ),
    st
  );
}

/// Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered.
[[nodiscard]] AlVal xa_air_rt_finish_expr_call(auto kind, auto extra, auto vals, auto st) {
  if (al_equal(kind, al_sym("unop"))) {
    return xa_air_rt_apply_unop(extra, al_nth(int64_t{0}, vals), st);
  } else if (al_equal(kind, al_sym("ty-unop"))) {
    const auto op = al_head(al_nth(int64_t{0}, vals));
    const auto dty = extra;
    const auto air_op = al_head(extra);
    const auto mty = al_tail(extra);
    return xa_air_rt_emit1("cv_", mty, air_op, al_list(al_list(al_sym("imm-type"), mty), op), st);
  } else if (al_equal(kind, al_sym("binop"))) {
    const auto a = al_head(al_nth(int64_t{0}, vals));
    const auto b = al_head(al_nth(int64_t{1}, vals));
    return xa_air_rt_emit1(
      "op_",
      al_nth(int64_t{1}, extra),
      al_nth(int64_t{0}, extra),
      al_list(a, b),
      st
    );
  } else if (al_equal(kind, al_sym("fcmp"))) {
    return xa_air_rt_emit1(
      "fc_",
      "b1",
      "l.fcmp",
      al_list(
        al_list(al_sym("imm-sym"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("rotr32"))) {
    const auto rty = (al_equal(al_tail(al_nth(int64_t{0}, vals)), "i32") ? "i32" : "i64");
    return xa_air_rt_emit1(
      "rr_",
      rty,
      "l.rotr32",
      al_list(al_head(al_nth(int64_t{0}, vals)), al_head(al_nth(int64_t{1}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("alloca"))) {
    return xa_air_rt_emit1(
      "al_",
      "ptr",
      "l.alloca",
      al_list(al_head(al_nth(int64_t{0}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("ptr+"))) {
    return xa_air_rt_emit1(
      "pa_",
      "ptr",
      "l.ptr.add",
      al_list(al_head(al_nth(int64_t{0}, vals)), al_head(al_nth(int64_t{1}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("select"))) {
    return xa_air_rt_emit1(
      "sl_",
      al_tail(al_nth(int64_t{1}, vals)),
      "l.select",
      al_list(
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("fma"))) {
    return xa_air_rt_emit1(
      "fm_",
      extra,
      "l.fma",
      al_list(
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("fmsub"))) {
    return xa_air_rt_emit1(
      "fms_",
      extra,
      "l.fmsub",
      al_list(
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("f16"))) {
    return xa_air_rt_emit1(
      "hf_",
      al_tail(extra),
      al_head(extra),
      al_list(al_head(al_nth(int64_t{0}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("s-byte-at"))) {
    return xa_air_rt_s_byte_at(
      extra,
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals)),
      al_head(al_nth(int64_t{2}, vals)),
      st
    );
  } else if (al_equal(kind, al_sym("s-load-u64"))) {
    return xa_air_rt_s_load_u64(
      extra,
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals)),
      al_head(al_nth(int64_t{2}, vals)),
      st
    );
  } else if (al_equal(kind, al_sym("s-load-w"))) {
    return xa_air_rt_s_load_w(
      al_nth(int64_t{0}, extra),
      al_nth(int64_t{1}, extra),
      al_nth(int64_t{2}, extra),
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals)),
      al_head(al_nth(int64_t{2}, vals)),
      st
    );
  } else if (al_equal(kind, al_sym("s-mmio-load"))) {
    return xa_air_rt_s_mmio_load(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-atomic-load"))) {
    return xa_air_rt_s_atomic_load(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-atomic-cas"))) {
    return xa_air_rt_s_atomic_cas(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-atomic-xadd"))) {
    return xa_air_rt_s_atomic_xadd(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-call-leaf"))) {
    return xa_air_rt_s_call_leaf(extra, vals, st);
  } else if (al_equal(kind, al_sym("load"))) {
    return xa_air_rt_emit1(
      "ld_",
      extra,
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("load-acq"))) {
    return xa_air_rt_emit1_attrs(
      "la_",
      extra,
      "l.load.acq",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals))
      ),
      al_list(al_list("ord", "acq")),
      st
    );
  } else if (al_equal(kind, al_sym("load-vol"))) {
    return xa_air_rt_emit_load_vol(extra, vals, st);
  } else if (al_equal(kind, al_sym("isa-expr"))) {
    return xa_air_rt_emit1_attrs(
      "is_",
      "i64",
      "l.isa",
      xa_air_rt_collect_ops(vals, nullptr),
      extra,
      st
    );
  } else if (al_equal(kind, al_sym("xadd"))) {
    return xa_air_rt_emit1_attrs(
      "xa_",
      extra,
      "l.xadd",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      al_list(al_list("ord", "sc")),
      st
    );
  } else if (al_equal(kind, al_sym("xchg"))) {
    return xa_air_rt_emit1_attrs(
      "xx_",
      extra,
      "l.xchg",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      al_list(al_list("ord", "sc")),
      st
    );
  } else if (al_equal(kind, al_sym("loadx"))) {
    const auto mty = al_nth(int64_t{0}, extra);
    const auto sc = al_nth(int64_t{1}, extra);
    const auto disp = al_nth(int64_t{2}, extra);
    return xa_air_rt_emit1(
      "lx_",
      mty,
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), mty),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_list(al_sym("imm-i"), sc),
        al_list(al_sym("imm-i"), disp)
      ),
      st
    );
  } else if (al_equal(kind, al_sym("call-expr"))) {
    const auto fnm = extra;
    const auto h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
    const auto rets = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); });
    const auto rty = [&]() -> AlVal {
      if (al_is_pair(rets)) {
        return al_head(rets);
      } else {
        throw std::runtime_error(al_str(al_cat("xa-air-rt: void/unknown call in expr: ", fnm)));
      }
    }();
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    if (al_truthy(xa_air_rt_nogc_ext_p(fnm))) {
      return xa_air_rt_emit1_attrs(
        "cr_",
        rty,
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), fnm), ops),
        al_list(al_list("nogc", true), al_list("eff", int64_t{3})),
        st
      );
    } else {
      return xa_air_rt_emit1("cr_", rty, "call", al_cons(al_list(al_sym("imm-sym"), fnm), ops), st);
    }
  } else if (al_equal(kind, al_sym("call-clo-expr"))) {
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit1("cc_", "val", "call.clo", ops, st);
  } else if (al_equal(kind, al_sym("call-rt-expr"))) {
    const auto fnm = extra;
    const auto h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
    const auto rets = al_if(al_is_null(h), [&]() { return al_list("val"); }, [&]() { return al_tail(h); });
    const auto rty = al_if(al_is_pair(rets), [&]() { return al_head(rets); }, [&]() { return "val"; });
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit1(
      "rt_",
      rty,
      "call.rt",
      al_cons(al_list(al_sym("imm-sym"), fnm), ops),
      st
    );
  } else if (al_equal(kind, al_sym("call-ext-expr"))) {
    const auto csym = al_nth(int64_t{0}, extra);
    const auto nfixed = al_nth(int64_t{1}, extra);
    const auto rty = al_nth(int64_t{2}, extra);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit1(
      "cx_",
      rty,
      "call.ext",
      al_cons(al_list(al_sym("imm-sym"), csym), al_cons(al_list(al_sym("imm-i"), nfixed), ops)),
      st
    );
  } else if (al_equal(kind, al_sym("call-ext-raw-expr"))) {
    const auto csym = al_nth(int64_t{0}, extra);
    const auto nfixed = al_nth(int64_t{1}, extra);
    const auto rty = al_nth(int64_t{2}, extra);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit1(
      "cr_",
      rty,
      "call.ext.raw",
      al_cons(al_list(al_sym("imm-sym"), csym), al_cons(al_list(al_sym("imm-i"), nfixed), ops)),
      st
    );
  } else if (al_equal(kind, al_sym("sys-expr"))) {
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    if (al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st)))) {
      return xa_air_rt_emit1(
        "sy_",
        "i64",
        "call",
        al_cons(al_list(al_sym("imm-sym"), xa_air_rt_sys_pal_name(extra)), ops),
        st
      );
    } else {
      return xa_air_rt_emit1(
        "sy_",
        "i64",
        "l.sys",
        al_cons(al_list(al_sym("imm-sym"), extra), ops),
        st
      );
    }
  } else if (al_equal(kind, al_sym("vload"))) {
    return xa_air_rt_emit1(
      "vl_",
      extra,
      "v.load",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("vbin"))) {
    return xa_air_rt_emit1(
      "vb_",
      al_tail(al_nth(int64_t{0}, vals)),
      extra,
      al_list(al_head(al_nth(int64_t{0}, vals)), al_head(al_nth(int64_t{1}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("vfma"))) {
    return xa_air_rt_emit1(
      "vf_",
      al_tail(al_nth(int64_t{2}, vals)),
      "v.fma",
      al_list(
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("vbcast"))) {
    return xa_air_rt_emit1(
      "vc_",
      extra,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), extra), al_head(al_nth(int64_t{0}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("vmask"))) {
    return xa_air_rt_emit1(
      "vm_",
      "i64",
      "v.movemask",
      al_list(
        al_list(al_sym("imm-type"), al_tail(al_nth(int64_t{0}, vals))),
        al_head(al_nth(int64_t{0}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("vred"))) {
    const auto vty = al_tail(al_nth(int64_t{0}, vals));
    if (!al_truthy(xa_air_v_vec_type_p(vty))) {
      throw std::runtime_error(al_str("xa-air-rt: vred expects a (vec ELEM LANES) operand"));
    } else if (al_truthy(xa_air_v_float_type_p(al_nth(int64_t{1}, vty))) &&
      (al_equal(extra, "and") || al_equal(extra, "or") || al_equal(extra, "xor"))) {
      throw std::runtime_error(al_str("xa-air-rt: vred and/or/xor needs integer lanes"));
    } else {
      return xa_air_rt_emit1(
        "vr_",
        al_nth(int64_t{1}, vty),
        "v.reduce",
        al_list(
          al_list(al_sym("imm-sym"), extra),
          al_list(al_sym("imm-type"), vty),
          al_head(al_nth(int64_t{0}, vals))
        ),
        st
      );
    }
  } else if (al_equal(kind, al_sym("vwiden"))) {
    return xa_air_rt_emit1(
      "vw_",
      extra,
      "v.widen",
      al_list(al_list(al_sym("imm-type"), extra), al_head(al_nth(int64_t{0}, vals))),
      st
    );
  } else if (al_equal(kind, al_sym("vget"))) {
    return xa_air_rt_emit1(
      "vg_",
      al_head(extra),
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), al_head(extra)),
        al_head(al_nth(int64_t{0}, vals)),
        al_list(al_sym("imm-i"), al_tail(extra))
      ),
      st
    );
  } else {
    throw std::runtime_error(al_str("xa-air-rt: unknown expr call kind"));
  }
}

/// Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list.
[[nodiscard]] AlVal xa_air_rt_collect_ops(auto vals, auto acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_collect_ops(al_tail(vals), al_cons(al_head(al_head(vals)), acc));
  }
}

/// Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered.
[[nodiscard]] AlVal xa_air_rt_finish_stmt_call(auto kind, auto extra, auto vals, auto st) {
  if (al_equal(kind, al_sym("s-byte-put"))) {
    return xa_air_rt_s_byte_put(
      extra,
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals)),
      al_head(al_nth(int64_t{2}, vals)),
      al_head(al_nth(int64_t{3}, vals)),
      st
    );
  } else if (al_equal(kind, al_sym("s-put-w"))) {
    return xa_air_rt_s_put_w(
      al_nth(int64_t{0}, extra),
      al_nth(int64_t{1}, extra),
      al_nth(int64_t{2}, extra),
      al_head(al_nth(int64_t{0}, vals)),
      al_head(al_nth(int64_t{1}, vals)),
      al_head(al_nth(int64_t{2}, vals)),
      al_head(al_nth(int64_t{3}, vals)),
      st
    );
  } else if (al_equal(kind, al_sym("s-mmio-put"))) {
    return xa_air_rt_s_mmio_put(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-atomic-store"))) {
    return xa_air_rt_s_atomic_store(extra, vals, st);
  } else if (al_equal(kind, al_sym("s-atomic-cas-void"))) {
    return al_tail(xa_air_rt_s_atomic_cas(extra, vals, st));
  } else if (al_equal(kind, al_sym("s-atomic-xadd-void"))) {
    return al_tail(xa_air_rt_s_atomic_xadd(extra, vals, st));
  } else if (al_equal(kind, al_sym("store"))) {
    return xa_air_rt_emit0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("store-rel"))) {
    return xa_air_rt_emit0_attrs(
      "l.store.rel",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      al_list(al_list("ord", "rel")),
      st
    );
  } else if (al_equal(kind, al_sym("xadd-void"))) {
    return al_tail(xa_air_rt_emit1_attrs(
      "xa_",
      extra,
      "l.xadd",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      al_list(al_list("ord", "sc")),
      st
    ));
  } else if (al_equal(kind, al_sym("xchg-void"))) {
    return al_tail(xa_air_rt_emit1_attrs(
      "xx_",
      extra,
      "l.xchg",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      al_list(al_list("ord", "sc")),
      st
    ));
  } else if (al_equal(kind, al_sym("storex"))) {
    const auto mty = al_nth(int64_t{0}, extra);
    const auto sc = al_nth(int64_t{1}, extra);
    const auto disp = al_nth(int64_t{2}, extra);
    return xa_air_rt_emit0(
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), mty),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_list(al_sym("imm-i"), sc),
        al_list(al_sym("imm-i"), disp),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else if (al_equal(kind, al_sym("tc-store"))) {
    const auto sname = extra;
    const auto sty = xa_air_rt_tc_slot_ty(sname);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit0(
      "l.tc.store",
      al_cons(al_list(al_sym("imm-type"), sty), al_cons(al_list(al_sym("imm-sym"), sname), ops)),
      st
    );
  } else if (al_equal(kind, al_sym("hp-set"))) {
    return xa_air_rt_emit0("l.hp.set", al_list(al_head(al_nth(int64_t{0}, vals))), st);
  } else if (al_equal(kind, al_sym("hl-set"))) {
    return xa_air_rt_emit0("l.hl.set", al_list(al_head(al_nth(int64_t{0}, vals))), st);
  } else if (al_equal(kind, al_sym("memcpy"))) {
    return xa_air_rt_emit0("l.memcpy", xa_air_rt_collect_ops(vals, nullptr), st);
  } else if (al_equal(kind, al_sym("memset"))) {
    return xa_air_rt_emit0("l.memset", xa_air_rt_collect_ops(vals, nullptr), st);
  } else if (al_equal(kind, al_sym("icache-flush"))) {
    return xa_air_rt_emit0("l.icache.flush", xa_air_rt_collect_ops(vals, nullptr), st);
  } else if (al_equal(kind, al_sym("isa-void"))) {
    return xa_air_rt_emit0_attrs("l.isa", xa_air_rt_collect_ops(vals, nullptr), extra, st);
  } else if (al_equal(kind, al_sym("let-mv"))) {
    const auto bs = al_nth(int64_t{0}, extra);
    const auto aop = al_nth(int64_t{1}, extra);
    const auto mty = al_nth(int64_t{2}, extra);
    const auto attrs = al_nth(int64_t{3}, extra);
    const auto ops0 = xa_air_rt_collect_ops(vals, nullptr);
    const auto ops = al_if(al_is_null(mty), [&]() { return ops0; }, [&]() { return al_cons(al_list(al_sym("imm-type"), mty), ops0); });
    const auto mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, nullptr, nullptr);
    const auto dsts = al_nth(int64_t{0}, mr);
    const auto vars = al_nth(int64_t{1}, mr);
    const auto st1 = xa_air_rt_push_inst(
      xa_air_mk_inst(dsts, aop, ops, nullptr, nullptr, attrs),
      al_nth(int64_t{2}, mr)
    );
    return xa_air_rt_bind_list_slots(vars, st1);
  } else if (al_equal(kind, al_sym("let-mv-call"))) {
    const auto bs = al_nth(int64_t{0}, extra);
    const auto fnm = al_nth(int64_t{1}, extra);
    const auto ops = al_cons(al_list(al_sym("imm-sym"), fnm), xa_air_rt_collect_ops(vals, nullptr));
    const auto mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, nullptr, nullptr);
    const auto dsts = al_nth(int64_t{0}, mr);
    const auto vars = al_nth(int64_t{1}, mr);
    const auto st1 = xa_air_rt_push_inst(
      xa_air_mk_inst(dsts, "call", ops, nullptr, nullptr, nullptr),
      al_nth(int64_t{2}, mr)
    );
    return xa_air_rt_bind_list_slots(vars, st1);
  } else if (al_equal(kind, al_sym("let-mv-clo"))) {
    const auto bs = al_nth(int64_t{0}, extra);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    const auto mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, nullptr, nullptr);
    const auto dsts = al_nth(int64_t{0}, mr);
    const auto vars = al_nth(int64_t{1}, mr);
    const auto st1 = xa_air_rt_push_inst(
      xa_air_mk_inst(dsts, "call.clo", ops, nullptr, nullptr, nullptr),
      al_nth(int64_t{2}, mr)
    );
    return xa_air_rt_bind_list_slots(vars, st1);
  } else if (al_equal(kind, al_sym("sys-void"))) {
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    if (al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st)))) {
      const auto pnm = xa_air_rt_sys_pal_name(extra);
      const auto h = xa_sb_get(pnm, xa_air_rt_st_sigs(st));
      const auto rets = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); });
      if (al_is_pair(rets)) {
        return al_tail(xa_air_rt_emit1(
          "sv_",
          al_head(rets),
          "call",
          al_cons(al_list(al_sym("imm-sym"), pnm), ops),
          st
        ));
      } else {
        return xa_air_rt_emit0("call", al_cons(al_list(al_sym("imm-sym"), pnm), ops), st);
      }
    } else {
      return al_tail(xa_air_rt_emit1(
        "sv_",
        "i64",
        "l.sys",
        al_cons(al_list(al_sym("imm-sym"), extra), ops),
        st
      ));
    }
  } else if (al_equal(kind, al_sym("call-ext-void"))) {
    const auto csym = al_nth(int64_t{0}, extra);
    const auto nfixed = al_nth(int64_t{1}, extra);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit0(
      "call.ext",
      al_cons(al_list(al_sym("imm-sym"), csym), al_cons(al_list(al_sym("imm-i"), nfixed), ops)),
      st
    );
  } else if (al_equal(kind, al_sym("call-ext-raw-void"))) {
    const auto csym = al_nth(int64_t{0}, extra);
    const auto nfixed = al_nth(int64_t{1}, extra);
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return xa_air_rt_emit0(
      "call.ext.raw",
      al_cons(al_list(al_sym("imm-sym"), csym), al_cons(al_list(al_sym("imm-i"), nfixed), ops)),
      st
    );
  } else if (al_equal(kind, al_sym("call-void"))) {
    const auto fnm = extra;
    const auto h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
    const auto rets = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); });
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    if (al_truthy(xa_air_rt_nogc_ext_p(fnm))) {
      return xa_air_rt_emit0_attrs(
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), fnm), ops),
        al_list(al_list("nogc", true), al_list("eff", int64_t{3})),
        st
      );
    } else if (al_is_pair(rets)) {
      return al_tail(xa_air_rt_emit1(
        "cv_",
        al_head(rets),
        "call",
        al_cons(al_list(al_sym("imm-sym"), fnm), ops),
        st
      ));
    } else {
      return xa_air_rt_emit0("call", al_cons(al_list(al_sym("imm-sym"), fnm), ops), st);
    }
  } else if (al_equal(kind, al_sym("call-clo-void"))) {
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    return al_tail(xa_air_rt_emit1("cv_", "val", "call.clo", ops, st));
  } else if (al_equal(kind, al_sym("ret"))) {
    return xa_air_rt_close_blk(
      xa_air_mk_term("ret", xa_air_rt_collect_ops(vals, nullptr), nullptr, nullptr),
      st
    );
  } else if (al_equal(kind, al_sym("tailcall"))) {
    const auto ops = xa_air_rt_collect_ops(vals, nullptr);
    if (al_truthy(xa_air_rt_nogc_ext_p(extra))) {
      return xa_air_rt_close_blk(
        xa_air_mk_term(
          "tailcall.rt",
          al_cons(al_list(al_sym("imm-sym"), extra), ops),
          nullptr,
          al_list(al_list("nogc", true), al_list("eff", int64_t{3}))
        ),
        st
      );
    } else {
      return xa_air_rt_close_blk(
        xa_air_mk_term(
          "tailcall",
          al_cons(al_list(al_sym("imm-sym"), extra), ops),
          nullptr,
          nullptr
        ),
        st
      );
    }
  } else if (al_equal(kind, al_sym("tailcall-clo"))) {
    return xa_air_rt_close_blk(
      xa_air_mk_term("tailcall.clo", xa_air_rt_collect_ops(vals, nullptr), nullptr, nullptr),
      st
    );
  } else if (al_equal(kind, al_sym("vstore"))) {
    return xa_air_rt_emit0(
      "v.store",
      al_list(
        al_list(al_sym("imm-type"), extra),
        al_head(al_nth(int64_t{0}, vals)),
        al_head(al_nth(int64_t{1}, vals)),
        al_head(al_nth(int64_t{2}, vals))
      ),
      st
    );
  } else {
    throw std::runtime_error(al_str("xa-air-rt: unknown stmt call kind"));
  }
}

/// Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps.
[[nodiscard]] AlVal xa_air_rt_step(auto task, auto kstk, auto st) {
  const auto tag = al_head(task);
  if (al_eq(tag, al_sym("unit"))) {
    return xa_air_rt_apply_k_unit(kstk, st);
  } else if (al_eq(tag, al_sym("val"))) {
    return xa_air_rt_apply_k_val(al_nth(int64_t{1}, task), kstk, st);
  } else if (al_eq(tag, al_sym("expr"))) {
    return xa_air_rt_step_expr(al_nth(int64_t{1}, task), kstk, st);
  } else if (al_eq(tag, al_sym("stmt"))) {
    if (!al_truthy(xa_air_rt_st_open_p(st))) {
      return xa_air_rt_apply_k_unit(kstk, st);
    } else {
      return xa_air_rt_step_stmt(al_nth(int64_t{1}, task), kstk, st);
    }
  } else {
    throw std::runtime_error(al_str("xa-air-rt: invalid CPS task"));
  }
}

/// Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits.
[[nodiscard]] AlVal xa_air_rt_apply_k_unit(auto kstk, auto st) {
  if (al_is_null(kstk)) {
    return st;
  } else {
    const auto k = al_head(kstk);
    const auto krem = al_tail(kstk);
    const auto kt = al_head(k);
    if (al_eq(kt, al_sym("k-seq"))) {
      const auto stmts = al_nth(int64_t{1}, k);
      if (al_is_null(stmts) || (!al_truthy(xa_air_rt_st_open_p(st)))) {
        return xa_air_rt_apply_k_unit(krem, st);
      } else {
        return xa_air_rt_step(
          al_list(al_sym("stmt"), al_head(stmts)),
          al_cons(al_list(al_sym("k-seq"), al_tail(stmts)), krem),
          st
        );
      }
    } else if (al_eq(kt, al_sym("k-let-end"))) {
      const auto saved_env = al_nth(int64_t{1}, k);
      const auto saved_asids = al_nth(int64_t{2}, k);
      return xa_air_rt_apply_k_unit(
        krem,
        xa_air_rt_st_set_vars(
          st,
          xa_air_rt_st_sid(st),
          saved_env,
          xa_air_rt_st_stys(st),
          xa_air_rt_st_svals(st),
          saved_asids
        )
      );
    } else if (al_eq(kt, al_sym("k-if-then"))) {
      const auto else_s = al_nth(int64_t{1}, k);
      const auto has_else = al_nth(int64_t{2}, k);
      const auto pre_sids = al_nth(int64_t{3}, k);
      const auto pre_vals = al_nth(int64_t{4}, k);
      const auto else_b = al_nth(int64_t{6}, k);
      const auto then_open = xa_air_rt_st_open_p(st);
      const auto then_end_b = xa_air_rt_st_bname(st);
      const auto then_end_vals = xa_air_rt_st_svals(st);
      if (!al_truthy(has_else)) {
        if (!al_truthy(then_open)) {
          const auto st1 = xa_air_rt_st_set_svals(st, pre_vals);
          return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(else_b, nullptr, nullptr, st1));
        } else {
          const auto jr = xa_air_rt_fresh_blk("ifj_", st);
          const auto join_b = al_head(jr);
          const auto st1 = al_tail(jr);
          const auto diff_sids = xa_air_rt_diff_sids_loop(pre_sids, pre_vals, then_end_vals, nullptr);
          const auto then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, nullptr);
          const auto false_args = xa_air_rt_sids_ops(diff_sids, pre_vals, nullptr);
          const auto st2 = xa_air_rt_close_with_jump(join_b, then_args, st1);
          const auto st3 = xa_air_rt_open_blk(else_b, nullptr, nullptr, st2);
          const auto st4 = xa_air_rt_close_with_jump(join_b, false_args, st3);
          const auto jpr = xa_air_rt_mk_blk_params(
            diff_sids,
            "jp_",
            xa_air_rt_st_stys(st4),
            st4,
            nullptr,
            pre_vals
          );
          return xa_air_rt_apply_k_unit(
            krem,
            xa_air_rt_open_blk(
              join_b,
              al_nth(int64_t{0}, jpr),
              nullptr,
              xa_air_rt_st_set_svals(al_nth(int64_t{2}, jpr), al_nth(int64_t{1}, jpr))
            )
          );
        }
      } else {
        const auto st0 = al_if(al_truthy(then_open), [&]() { return xa_air_rt_close_with_jump("__pending__", nullptr, st); }, [&]() { return st; });
        const auto st1 = xa_air_rt_open_blk(else_b, nullptr, nullptr, xa_air_rt_st_set_svals(st0, pre_vals));
        return xa_air_rt_step(
          al_list(al_sym("stmt"), else_s),
          al_cons(al_list(al_sym("k-if-else"), pre_sids, pre_vals, then_open, then_end_b, then_end_vals), krem),
          st1
        );
      }
    } else {
      return xa_air_rt_apply_k_unit_join(kt, k, krem, st);
    }
  }
}

/// Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries.
// local
[[nodiscard]] AlVal xa_air_rt_apply_k_unit_join(auto kt, auto k, auto krem, auto st) {
  if (al_eq(kt, al_sym("k-if-else"))) {
    const auto pre_sids = al_nth(int64_t{1}, k);
    const auto pre_vals = al_nth(int64_t{2}, k);
    const auto then_open = al_nth(int64_t{3}, k);
    const auto then_end_b = al_nth(int64_t{4}, k);
    const auto then_end_vals = al_nth(int64_t{5}, k);
    const auto else_open = xa_air_rt_st_open_p(st);
    const auto else_end_b = xa_air_rt_st_bname(st);
    const auto else_end_vals = xa_air_rt_st_svals(st);
    if ((!al_truthy(then_open)) && (!al_truthy(else_open))) {
      return xa_air_rt_apply_k_unit(krem, st);
    } else if (al_truthy(then_open) && (!al_truthy(else_open))) {
      const auto jr = xa_air_rt_fresh_blk("ifj_", st);
      const auto join_b = al_head(jr);
      const auto st1 = al_tail(jr);
      const auto nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st1), then_end_b, join_b, nullptr);
      const auto st2 = xa_air_rt_st_set_blk(st1, nullptr, nullptr, nullptr, nullptr, nullptr, nfblks);
      const auto st3 = xa_air_rt_st_set_svals(st2, then_end_vals);
      return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nullptr, nullptr, st3));
    } else if ((!al_truthy(then_open)) && al_truthy(else_open)) {
      const auto jr = xa_air_rt_fresh_blk("ifj_", st);
      const auto join_b = al_head(jr);
      const auto st1 = al_tail(jr);
      const auto st2 = xa_air_rt_close_with_jump(join_b, nullptr, st1);
      const auto st3 = xa_air_rt_st_set_svals(st2, else_end_vals);
      return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nullptr, nullptr, st3));
    } else {
      const auto jr = xa_air_rt_fresh_blk("ifj_", st);
      const auto join_b = al_head(jr);
      const auto st1 = al_tail(jr);
      const auto diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, else_end_vals, nullptr);
      const auto then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, nullptr);
      const auto else_args = xa_air_rt_sids_ops(diff_sids, else_end_vals, nullptr);
      const auto st2 = xa_air_rt_close_with_jump(join_b, else_args, st1);
      const auto nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args);
      const auto st3 = xa_air_rt_st_set_blk(st2, nullptr, nullptr, nullptr, nullptr, nullptr, nfblks);
      const auto jpr = xa_air_rt_mk_blk_params(
        diff_sids,
        "jp_",
        xa_air_rt_st_stys(st3),
        st3,
        nullptr,
        then_end_vals
      );
      return xa_air_rt_apply_k_unit(
        krem,
        xa_air_rt_open_blk(
          join_b,
          al_nth(int64_t{0}, jpr),
          nullptr,
          xa_air_rt_st_set_svals(al_nth(int64_t{2}, jpr), al_nth(int64_t{1}, jpr))
        )
      );
    }
  } else if (al_eq(kt, al_sym("k-cond-next"))) {
    const auto mid_b = al_nth(int64_t{1}, k);
    const auto rest_e = al_nth(int64_t{2}, k);
    const auto tb = al_nth(int64_t{3}, k);
    const auto targs = al_nth(int64_t{4}, k);
    const auto fb = al_nth(int64_t{5}, k);
    const auto fargs = al_nth(int64_t{6}, k);
    return xa_air_rt_step_cond(
      rest_e,
      tb,
      targs,
      fb,
      fargs,
      krem,
      xa_air_rt_open_blk(mid_b, nullptr, nullptr, st)
    );
  } else if (al_eq(kt, al_sym("k-if-enter"))) {
    const auto then_s = al_nth(int64_t{1}, k);
    const auto else_s = al_nth(int64_t{2}, k);
    const auto has_else = al_nth(int64_t{3}, k);
    const auto pre_sids = al_nth(int64_t{4}, k);
    const auto pre_vals = al_nth(int64_t{5}, k);
    const auto then_b = al_nth(int64_t{6}, k);
    const auto else_b = al_nth(int64_t{7}, k);
    return xa_air_rt_step(
      al_list(al_sym("stmt"), then_s),
      al_cons(al_list(al_sym("k-if-then"), else_s, has_else, pre_sids, pre_vals, then_b, else_b), krem),
      xa_air_rt_open_blk(then_b, nullptr, nullptr, st)
    );
  } else if (al_eq(kt, al_sym("k-if-expr-enter"))) {
    const auto then_e = al_nth(int64_t{1}, k);
    const auto else_e = al_nth(int64_t{2}, k);
    const auto pre_sids = al_nth(int64_t{3}, k);
    const auto pre_vals = al_nth(int64_t{4}, k);
    const auto then_b = al_nth(int64_t{5}, k);
    const auto else_b = al_nth(int64_t{6}, k);
    return xa_air_rt_step(
      al_list(al_sym("expr"), then_e),
      al_cons(al_list(al_sym("k-if-expr-then"), else_e, else_b, pre_sids, pre_vals), krem),
      xa_air_rt_open_blk(then_b, nullptr, nullptr, st)
    );
  } else {
    return xa_air_rt_apply_k_unit_loop(kt, k, krem, st);
  }
}

/// Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont.
// local
[[nodiscard]] AlVal xa_air_rt_apply_k_unit_loop(auto kt, auto k, auto krem, auto st) {
  if (al_eq(kt, al_sym("k-while-enter"))) {
    const auto hdr_b = al_nth(int64_t{1}, k);
    const auto body_b = al_nth(int64_t{2}, k);
    const auto after_b = al_nth(int64_t{3}, k);
    const auto mut_sids = al_nth(int64_t{4}, k);
    const auto after_params = al_nth(int64_t{5}, k);
    const auto after_svals = al_nth(int64_t{6}, k);
    const auto saved_loops = al_nth(int64_t{7}, k);
    const auto body = al_nth(int64_t{8}, k);
    const auto has_brk = al_nth(int64_t{9}, k);
    const auto loop_rec = al_list(hdr_b, after_b, mut_sids);
    const auto st2 = xa_air_rt_open_blk(
      body_b,
      nullptr,
      nullptr,
      xa_air_rt_st_set_loops(st, al_cons(loop_rec, saved_loops))
    );
    return xa_air_rt_step(
      al_list(al_sym("stmt"), al_cons(al_sym("progn"), body)),
      al_cons(al_list(
        al_sym("k-while-body-end"),
        hdr_b,
        after_b,
        mut_sids,
        after_params,
        after_svals,
        saved_loops,
        has_brk
      ), krem),
      st2
    );
  } else if (al_eq(kt, al_sym("k-while-body-end"))) {
    const auto hdr_b = al_nth(int64_t{1}, k);
    const auto after_b = al_nth(int64_t{2}, k);
    const auto mut_sids = al_nth(int64_t{3}, k);
    const auto after_params = al_nth(int64_t{4}, k);
    const auto after_svals = al_nth(int64_t{5}, k);
    const auto saved_loops = al_nth(int64_t{6}, k);
    const auto has_brk = al_nth(int64_t{7}, k);
    const auto st0 = xa_air_rt_st_set_loops(st, saved_loops);
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(xa_air_rt_st_open_p(st0))) {
        return xa_air_rt_close_with_jump(
          hdr_b,
          xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st0), nullptr),
          st0
        );
      } else {
        return st0;
      }
    }();
    if (al_truthy(has_brk)) {
      return xa_air_rt_apply_k_unit(
        krem,
        xa_air_rt_open_blk(
          after_b,
          after_params,
          nullptr,
          xa_air_rt_st_set_svals(st1, after_svals)
        )
      );
    } else {
      return xa_air_rt_apply_k_unit(krem, st1);
    }
  } else {
    throw std::runtime_error(al_str("xa-air-rt: unexpected unit kont"));
  }
}

/// Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while.
[[nodiscard]] AlVal xa_air_rt_apply_k_val(auto val_pair, auto kstk, auto st) {
  const auto k = al_head(kstk);
  const auto krem = al_tail(kstk);
  const auto kt = al_head(k);
  const auto op = al_head(val_pair);
  const auto ty = al_tail(val_pair);
  if (al_eq(kt, al_sym("k-args"))) {
    const auto fn_kind = al_nth(int64_t{1}, k);
    const auto extra = al_nth(int64_t{2}, k);
    const auto rem_exprs = al_nth(int64_t{3}, k);
    const auto acc_pairs = al_cons(val_pair, al_nth(int64_t{4}, k));
    const auto is_stmt = al_nth(int64_t{5}, k);
    if (al_is_pair(rem_exprs)) {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-args"), fn_kind, extra, al_tail(rem_exprs), acc_pairs, is_stmt), krem),
        st
      );
    } else {
      const auto vals = al_reverse(acc_pairs);
      if (al_truthy(is_stmt)) {
        return xa_air_rt_apply_k_unit(krem, xa_air_rt_finish_stmt_call(fn_kind, extra, vals, st));
      } else {
        const auto res = xa_air_rt_finish_expr_call(fn_kind, extra, vals, st);
        return xa_air_rt_apply_k_val(al_head(res), krem, al_tail(res));
      }
    }
  } else if (al_eq(kt, al_sym("k-fold"))) {
    const auto air_op = al_nth(int64_t{1}, k);
    const auto out_ty = al_nth(int64_t{2}, k);
    const auto rem_exprs = al_nth(int64_t{3}, k);
    const auto prev_pair = al_nth(int64_t{4}, k);
    const auto res = al_if(al_is_null(prev_pair), [&]() { return al_cons(val_pair, st); }, [&]() { return xa_air_rt_emit1("fl_", out_ty, air_op, al_list(al_head(prev_pair), op), st); });
    if (al_is_pair(rem_exprs)) {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-fold"), air_op, out_ty, al_tail(rem_exprs), al_head(res)), krem),
        al_tail(res)
      );
    } else {
      return xa_air_rt_apply_k_val(al_head(res), krem, al_tail(res));
    }
  } else if (al_eq(kt, al_sym("k-and-first"))) {
    const auto rem_exprs = al_nth(int64_t{1}, k);
    if (al_is_null(rem_exprs)) {
      return xa_air_rt_apply_k_val(val_pair, krem, st);
    } else if (al_equal(ty, "b1")) {
      const auto brt = xa_air_rt_fresh_blk("andt_", st);
      const auto tb = al_head(brt);
      const auto brj = xa_air_rt_fresh_blk("andj_", al_tail(brt));
      const auto jb = al_head(brj);
      [[maybe_unused]] const auto _x_th_1 = brj;
      [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_rt_close_blk(
        xa_air_mk_term(
          "br",
          al_list(
            op,
            al_list(al_sym("blk-ref"), tb, nullptr),
            al_list(al_sym("blk-ref"), jb, al_list(op))
          ),
          nullptr,
          nullptr
        ),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_air_rt_open_blk(tb, nullptr, nullptr, _x_th_3);
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-logic-rest"), al_sym("and"), al_tail(rem_exprs), jb), krem),
        _x_th_4
      );
    } else {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-fold"), "l.and", ty, al_tail(rem_exprs), val_pair), krem),
        st
      );
    }
  } else {
    return xa_air_rt_apply_k_val_logic(kt, k, krem, op, ty, val_pair, st);
  }
}

/// Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores.
// local
[[nodiscard]] AlVal xa_air_rt_apply_k_val_logic(auto kt, auto k, auto krem, auto op, auto ty, auto val_pair, auto st) {
  if (al_eq(kt, al_sym("k-or-first"))) {
    const auto rem_exprs = al_nth(int64_t{1}, k);
    if (al_is_null(rem_exprs)) {
      return xa_air_rt_apply_k_val(val_pair, krem, st);
    } else if (al_equal(ty, "b1")) {
      const auto brf = xa_air_rt_fresh_blk("orf_", st);
      const auto fb = al_head(brf);
      const auto brj = xa_air_rt_fresh_blk("orj_", al_tail(brf));
      const auto jb = al_head(brj);
      [[maybe_unused]] const auto _x_th_1 = brj;
      [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_rt_close_blk(
        xa_air_mk_term(
          "br",
          al_list(
            op,
            al_list(al_sym("blk-ref"), jb, al_list(op)),
            al_list(al_sym("blk-ref"), fb, nullptr)
          ),
          nullptr,
          nullptr
        ),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_air_rt_open_blk(fb, nullptr, nullptr, _x_th_3);
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-logic-rest"), al_sym("or"), al_tail(rem_exprs), jb), krem),
        _x_th_4
      );
    } else {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-fold"), "l.or", ty, al_tail(rem_exprs), val_pair), krem),
        st
      );
    }
  } else if (al_eq(kt, al_sym("k-logic-rest"))) {
    const auto lkind = al_nth(int64_t{1}, k);
    const auto rem_exprs = al_nth(int64_t{2}, k);
    const auto jb = al_nth(int64_t{3}, k);
    if (al_is_null(rem_exprs)) {
      const auto vr = xa_air_rt_fresh_val("lg_", st);
      const auto vn = al_head(vr);
      [[maybe_unused]] const auto _x_th_1 = xa_air_rt_close_with_jump(jb, al_list(op), al_tail(vr));
      [[maybe_unused]] const auto _x_th_2 = xa_air_rt_open_blk(jb, al_list(al_list(vn, "b1", nullptr)), nullptr, _x_th_1);
      return xa_air_rt_apply_k_val(al_cons(al_list(al_sym("var"), vn), "b1"), krem, _x_th_2);
    } else {
      const auto brn = xa_air_rt_fresh_blk("lgn_", st);
      const auto nb = al_head(brn);
      const auto st1 = al_tail(brn);
      const auto tref = al_if(al_eq(lkind, al_sym("and")), [&]() { return al_list(al_sym("blk-ref"), nb, nullptr); }, [&]() { return al_list(al_sym("blk-ref"), jb, al_list(op)); });
      const auto fref = al_if(al_eq(lkind, al_sym("and")), [&]() { return al_list(al_sym("blk-ref"), jb, al_list(op)); }, [&]() { return al_list(al_sym("blk-ref"), nb, nullptr); });
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_air_rt_close_blk(
        xa_air_mk_term("br", al_list(op, tref, fref), nullptr, nullptr),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_air_rt_open_blk(nb, nullptr, nullptr, _x_th_2);
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_head(rem_exprs)),
        al_cons(al_list(al_sym("k-logic-rest"), lkind, al_tail(rem_exprs), jb), krem),
        _x_th_3
      );
    }
  } else if (al_eq(kt, al_sym("k-set"))) {
    const auto nm = al_nth(int64_t{1}, k);
    const auto h = xa_sb_get(nm, xa_air_rt_st_env(st));
    const auto sid = [&]() -> AlVal {
      if (al_is_null(h)) {
        throw std::runtime_error(al_str(al_cat("xa-air-rt: set! unbound ", nm)));
      } else {
        return al_tail(h);
      }
    }();
    const auto st1 = xa_air_rt_st_set_svals(st, xa_sb_put(sid, op, xa_air_rt_st_svals(st)));
    return xa_air_rt_apply_k_unit(krem, st1);
  } else {
    return xa_air_rt_apply_k_val_bind(kt, k, krem, op, ty, val_pair, st);
  }
}

/// Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
/// errors on any other kont.
// local
[[nodiscard]] AlVal xa_air_rt_apply_k_val_bind(auto kt, auto k, auto krem, auto op, [[maybe_unused]] auto ty, auto val_pair, auto st) {
  if (al_eq(kt, al_sym("k-let-step"))) {
    const auto is_seq = al_nth(int64_t{1}, k);
    const auto rem_bs = al_nth(int64_t{2}, k);
    const auto done_bs = al_cons(al_list(al_nth(int64_t{7}, k), al_nth(int64_t{8}, k), op), al_nth(int64_t{3}, k));
    const auto body = al_nth(int64_t{4}, k);
    const auto saved_env = al_nth(int64_t{5}, k);
    const auto saved_asids = al_nth(int64_t{6}, k);
    const auto st1 = al_if(al_truthy(is_seq), [&]() { return xa_air_rt_bind_slot(al_nth(int64_t{7}, k), al_nth(int64_t{8}, k), op, st); }, [&]() { return st; });
    if (al_is_pair(rem_bs)) {
      const auto nb = al_head(rem_bs);
      const auto nnm = xa_air_ident_str(al_nth(int64_t{0}, nb));
      const auto nty = xa_air_rt_parse_ty(al_nth(int64_t{1}, nb));
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{2}, nb)),
        al_cons(al_list(
          al_sym("k-let-step"),
          is_seq,
          al_tail(rem_bs),
          done_bs,
          body,
          saved_env,
          saved_asids,
          nnm,
          nty
        ), krem),
        st1
      );
    } else {
      const auto st2 = al_if(al_truthy(is_seq), [&]() { return st1; }, [&]() { return xa_air_rt_bind_list_slots(al_reverse(done_bs), st1); });
      return xa_air_rt_step(
        al_list(al_sym("stmt"), al_cons(al_sym("progn"), body)),
        al_cons(al_list(al_sym("k-let-end"), saved_env, saved_asids), krem),
        st2
      );
    }
  } else if (al_eq(kt, al_sym("k-br-cond"))) {
    const auto tb = al_nth(int64_t{1}, k);
    const auto targs = al_nth(int64_t{2}, k);
    const auto fb = al_nth(int64_t{3}, k);
    const auto fargs = al_nth(int64_t{4}, k);
    return xa_air_rt_apply_k_unit(
      krem,
      xa_air_rt_close_blk(
        xa_air_mk_term(
          "br",
          al_list(
            op,
            al_list(al_sym("blk-ref"), tb, targs),
            al_list(al_sym("blk-ref"), fb, fargs)
          ),
          nullptr,
          nullptr
        ),
        st
      )
    );
  } else if (al_eq(kt, al_sym("k-if-expr-then"))) {
    const auto else_e = al_nth(int64_t{1}, k);
    const auto else_b = al_nth(int64_t{2}, k);
    const auto pre_sids = al_nth(int64_t{3}, k);
    const auto pre_vals = al_nth(int64_t{4}, k);
    const auto then_end_b = xa_air_rt_st_bname(st);
    const auto then_end_vals = xa_air_rt_st_svals(st);
    const auto st0 = xa_air_rt_close_with_jump("__pending__", nullptr, st);
    const auto st1 = xa_air_rt_open_blk(else_b, nullptr, nullptr, xa_air_rt_st_set_svals(st0, pre_vals));
    return xa_air_rt_step(
      al_list(al_sym("expr"), else_e),
      al_cons(al_list(
        al_sym("k-if-expr-else"),
        pre_sids,
        pre_vals,
        then_end_b,
        then_end_vals,
        val_pair
      ), krem),
      st1
    );
  } else if (al_eq(kt, al_sym("k-if-expr-else"))) {
    const auto pre_sids = al_nth(int64_t{1}, k);
    const auto pre_vals = al_nth(int64_t{2}, k);
    const auto then_end_b = al_nth(int64_t{3}, k);
    const auto then_end_vals = al_nth(int64_t{4}, k);
    const auto then_pair = al_nth(int64_t{5}, k);
    const auto then_op = al_head(then_pair);
    const auto rty = al_tail(then_pair);
    const auto jr = xa_air_rt_fresh_blk("iej_", st);
    const auto join_b = al_head(jr);
    const auto st1 = al_tail(jr);
    const auto diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, xa_air_rt_st_svals(st1), nullptr);
    const auto then_args = al_cons(then_op, xa_air_rt_sids_ops(diff_sids, then_end_vals, nullptr));
    const auto else_args = al_cons(op, xa_air_rt_sids_ops(diff_sids, xa_air_rt_st_svals(st1), nullptr));
    const auto st2 = xa_air_rt_close_with_jump(join_b, else_args, st1);
    const auto nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args);
    const auto st3 = xa_air_rt_st_set_blk(st2, nullptr, nullptr, nullptr, nullptr, nullptr, nfblks);
    const auto vr = xa_air_rt_fresh_val("ie_", st3);
    const auto rvn = al_head(vr);
    const auto jpr = xa_air_rt_mk_blk_params(
      diff_sids,
      "jep_",
      xa_air_rt_st_stys(al_tail(vr)),
      al_tail(vr),
      nullptr,
      then_end_vals
    );
    const auto jparams = al_cons(al_list(rvn, rty, nullptr), al_nth(int64_t{0}, jpr));
    const auto st4 = xa_air_rt_open_blk(
      join_b,
      jparams,
      nullptr,
      xa_air_rt_st_set_svals(al_nth(int64_t{2}, jpr), al_nth(int64_t{1}, jpr))
    );
    return xa_air_rt_apply_k_val(al_cons(al_list(al_sym("var"), rvn), rty), krem, st4);
  } else {
    throw std::runtime_error(al_str("xa-air-rt: unexpected val kont"));
  }
}

/// Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv).
[[nodiscard]] AlVal xa_air_rt_bind_list_slots(auto items, auto st) {
  if (al_is_null(items)) {
    return st;
  } else {
    const auto it = al_head(items);
    return xa_air_rt_bind_list_slots(
      al_tail(items),
      xa_air_rt_bind_slot(
        al_nth(int64_t{0}, it),
        al_nth(int64_t{1}, it),
        al_nth(int64_t{2}, it),
        st
      )
    );
  }
}

/// Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call.
[[nodiscard]] AlVal xa_air_rt_eval_args(auto kind, auto extra, auto exprs, auto is_stmt, auto kstk, auto st) {
  if (al_is_null(exprs)) {
    if (al_truthy(is_stmt)) {
      return xa_air_rt_apply_k_unit(kstk, xa_air_rt_finish_stmt_call(kind, extra, nullptr, st));
    } else {
      const auto res = xa_air_rt_finish_expr_call(kind, extra, nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    }
  } else {
    return xa_air_rt_step(
      al_list(al_sym("expr"), al_head(exprs)),
      al_cons(al_list(al_sym("k-args"), kind, extra, al_tail(exprs), nullptr, is_stmt), kstk),
      st
    );
  }
}

/// Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS.
[[nodiscard]] AlVal xa_air_rt_step_expr(auto form, auto kstk, auto st) {
  if (al_is_f64(form)) {
    return xa_air_rt_apply_k_val(al_cons(al_list(al_sym("imm-f"), al_str(form)), "f64"), kstk, st);
  } else if (al_is_int(form)) {
    return xa_air_rt_apply_k_val(al_cons(al_list(al_sym("imm-i"), form), "i64"), kstk, st);
  } else if (al_is_sym(form)) {
    const auto nm = al_str(form);
    const auto res = xa_air_rt_eval_var(nm, st);
    return xa_air_rt_apply_k_val(res, kstk, st);
  } else if (al_is_str(form)) {
    const auto res = xa_air_rt_emit1("cs_", "val", "h.const", al_list(al_list(al_sym("imm-str"), form)), st);
    return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
  } else if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
    throw std::runtime_error(al_str("xa-air-rt: invalid expr"));
  } else {
    const auto hd = xa_air_rt_kw_str(al_head(form));
    if (al_equal(hd, "nil")) {
      const auto res = xa_air_rt_emit1("cn_", "val", "h.const", al_list(al_list(al_sym("imm-nil"))), st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "true")) {
      const auto res = xa_air_rt_emit1("ct_", "val", "h.const", al_list(al_list(al_sym("imm-t"))), st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "f")) {
      const auto fr = xa_air_parse_operand_f(al_nth(int64_t{1}, form));
      if (al_truthy(xa_air_err_p(fr))) {
        throw std::runtime_error(al_str(al_tail(fr)));
      } else {
        return xa_air_rt_apply_k_val(al_cons(al_tail(fr), "f64"), kstk, st);
      }
    } else if (al_equal(hd, "arch-id")) {
      const auto aid = (al_truthy(xa_air_rt_in_list_p("aarch64", xa_air_rt_target_chain(xa_air_rt_st_target(st)))) ? int64_t{1} : int64_t{0});
      return xa_air_rt_apply_k_val(al_cons(al_list(al_sym("imm-i"), aid), "i64"), kstk, st);
    } else if (al_equal(hd, "alloca")) {
      const auto sz = al_nth(int64_t{1}, form);
      if (al_is_int(sz) && (!al_is_f64(sz))) {
        return xa_air_rt_eval_args(al_sym("alloca"), nullptr, al_list(sz), nullptr, kstk, st);
      } else {
        throw std::runtime_error(al_str("xa-air-rt: alloca size must be integer constant"));
      }
    } else if (al_equal(hd, "sym")) {
      const auto sn = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
      const auto res = xa_air_rt_emit1("cs_", "val", "h.const", al_list(al_list(al_sym("imm-sym"), sn)), st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "data")) {
      const auto dn = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
      const auto res = xa_air_rt_emit1("cd_", "val", "h.const", al_list(al_list(al_sym("imm-data"), dn)), st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "hp-get")) {
      const auto res = xa_air_rt_emit1("hp_", "i64", "l.hp.get", nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "hl-get")) {
      const auto res = xa_air_rt_emit1("hl_", "i64", "l.hl.get", nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "fp-get")) {
      const auto res = xa_air_rt_emit1("fp_", "i64", "l.fp.get", nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "cycles")) {
      const auto res = xa_air_rt_emit1("cy_", "i64", "l.cycles", nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "clo-self")) {
      const auto res = xa_air_rt_emit1("cs_", "val", "l.clo.self", nullptr, st);
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "sym-addr")) {
      const auto lbl = xa_air_rt_lbl_str(al_nth(int64_t{1}, form));
      const auto res = xa_air_rt_emit1(
        "sa_",
        "i64",
        "l.sym.addr",
        al_list(al_list(al_sym("imm-sym"), lbl)),
        st
      );
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else if (al_equal(hd, "tc-load")) {
      const auto sname = xa_air_rt_kw_str(al_nth(int64_t{1}, form));
      const auto sty = xa_air_rt_tc_slot_ty(sname);
      const auto res = xa_air_rt_emit1(
        "tc_",
        sty,
        "l.tc.load",
        al_list(al_list(al_sym("imm-type"), sty), al_list(al_sym("imm-sym"), sname)),
        st
      );
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else {
      return xa_air_rt_step_expr_alu(hd, form, kstk, st);
    }
  }
}

/// Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr.
// local
[[nodiscard]] AlVal xa_air_rt_step_expr_alu(auto hd, auto form, auto kstk, auto st) {
  if (al_equal(hd, "val->i64") ||
    al_equal(hd, "i64->val") ||
    al_equal(hd, "ptr->i64") ||
    al_equal(hd, "i64->ptr") ||
    al_equal(hd, "fix-word") ||
    al_equal(hd, "neg") ||
    al_equal(hd, "not") ||
    al_equal(hd, "fsqrt") ||
    al_equal(hd, "ffloor") ||
    al_equal(hd, "fceil") ||
    al_equal(hd, "ftrunc") ||
    al_equal(hd, "i64->f64") ||
    al_equal(hd, "f64->i64") ||
    al_equal(hd, "f32->f64") ||
    al_equal(hd, "f64->f32") ||
    al_equal(hd, "popcnt") ||
    al_equal(hd, "popcnt-swar") ||
    al_equal(hd, "clz") ||
    al_equal(hd, "ctz") ||
    al_equal(hd, "bswap32") ||
    al_equal(hd, "bswap64")) {
    return xa_air_rt_eval_args(
      al_sym("unop"),
      hd,
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f64->bits")) {
    return xa_air_rt_eval_args(
      al_sym("ty-unop"),
      al_cons("l.bitcast", "i64"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "bits->f64")) {
    return xa_air_rt_eval_args(
      al_sym("ty-unop"),
      al_cons("l.bitcast", "f64"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f32->bits")) {
    return xa_air_rt_eval_args(
      al_sym("ty-unop"),
      al_cons("l.bitcast", "i32"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "bits->f32")) {
    return xa_air_rt_eval_args(
      al_sym("ty-unop"),
      al_cons("l.bitcast", "f32"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "zext") || al_equal(hd, "sext") || al_equal(hd, "trunc")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto aop = al_cat("l.", hd);
    return xa_air_rt_eval_args(
      al_sym("ty-unop"),
      al_cons(aop, mty),
      al_list(al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "-") && al_equal(xa_list_len(form), int64_t{2})) {
    return xa_air_rt_eval_args(
      al_sym("unop"),
      "neg",
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "and")) {
    if (al_is_null(al_tail(form))) {
      const auto res = xa_air_rt_emit1(
        "tr_",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        st
      );
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{1}, form)),
        al_cons(al_list(al_sym("k-and-first"), al_tail(al_tail(form))), kstk),
        st
      );
    }
  } else if (al_equal(hd, "or")) {
    if (al_is_null(al_tail(form))) {
      const auto res = xa_air_rt_emit1(
        "fl_",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})),
        st
      );
      return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
    } else {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{1}, form)),
        al_cons(al_list(al_sym("k-or-first"), al_tail(al_tail(form))), kstk),
        st
      );
    }
  } else if (!al_is_null(xa_air_rt_bin_alu_op(hd))) {
    const auto aop = xa_air_rt_bin_alu_op(hd);
    if (xa_list_len(form) > int64_t{3}) {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{1}, form)),
        al_cons(al_list(al_sym("k-fold"), aop, "i64", al_tail(al_tail(form)), nullptr), kstk),
        st
      );
    } else {
      return xa_air_rt_eval_args(
        al_sym("binop"),
        al_list(aop, "i64"),
        al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
        nullptr,
        kstk,
        st
      );
    }
  } else if (!al_is_null(xa_air_rt_fbin_op(hd))) {
    const auto fpair = xa_air_rt_fbin_op(hd);
    if (xa_list_len(form) > int64_t{3}) {
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{1}, form)),
        al_cons(al_list(
          al_sym("k-fold"),
          al_nth(int64_t{0}, fpair),
          al_nth(int64_t{1}, fpair),
          al_tail(al_tail(form)),
          nullptr
        ), kstk),
        st
      );
    } else {
      return xa_air_rt_eval_args(
        al_sym("binop"),
        fpair,
        al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
        nullptr,
        kstk,
        st
      );
    }
  } else if (!al_is_null(xa_air_rt_cmp_op(hd))) {
    return xa_air_rt_eval_args(
      al_sym("binop"),
      al_list(xa_air_rt_cmp_op(hd), "b1"),
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (!al_is_null(xa_air_rt_fcmp_op(hd))) {
    return xa_air_rt_eval_args(
      al_sym("fcmp"),
      xa_air_rt_fcmp_op(hd),
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "rotr32")) {
    return xa_air_rt_eval_args(
      al_sym("rotr32"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "mulh")) {
    return xa_air_rt_eval_args(
      al_sym("binop"),
      al_list("l.mulh", "i64"),
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "umulh")) {
    return xa_air_rt_eval_args(
      al_sym("binop"),
      al_list("l.umulh", "i64"),
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "ptr+")) {
    return xa_air_rt_eval_args(
      al_sym("ptr+"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "select")) {
    if (al_equal(xa_list_len(form), int64_t{4}) &&
      al_truthy(xa_air_rt_b1_expr_p(al_nth(int64_t{1}, form))) &&
      al_truthy(xa_air_rt_int_lit_p(al_nth(int64_t{2}, form))) &&
      al_truthy(xa_air_rt_int_lit_p(al_nth(int64_t{3}, form))) &&
      (al_nth(int64_t{2}, form) == int64_t{1}) &&
      (al_nth(int64_t{3}, form) == int64_t{0})) {
      return xa_air_rt_eval_args(
        al_sym("ty-unop"),
        al_cons("l.zext", "i64"),
        al_list(al_nth(int64_t{1}, form)),
        nullptr,
        kstk,
        st
      );
    } else {
      return xa_air_rt_eval_args(
        al_sym("select"),
        nullptr,
        al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
        nullptr,
        kstk,
        st
      );
    }
  } else if (al_equal(hd, "fma")) {
    return xa_air_rt_eval_args(
      al_sym("fma"),
      "f64",
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f32-fma")) {
    return xa_air_rt_eval_args(
      al_sym("fma"),
      "f32",
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "fmsub")) {
    return xa_air_rt_eval_args(
      al_sym("fmsub"),
      "f64",
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f32-fmsub")) {
    return xa_air_rt_eval_args(
      al_sym("fmsub"),
      "f32",
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f16-widen")) {
    return xa_air_rt_eval_args(
      al_sym("f16"),
      al_cons("l.f16.widen", "f32"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "f16-narrow")) {
    return xa_air_rt_eval_args(
      al_sym("f16"),
      al_cons("l.f16.narrow", "i64"),
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else {
    return xa_air_rt_step_expr_mem(hd, form, kstk, st);
  }
}

/// Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr.
// local
[[nodiscard]] AlVal xa_air_rt_step_expr_mem(auto hd, auto form, auto kstk, auto st) {
  if (al_equal(hd, "if")) {
    const auto ce = al_nth(int64_t{1}, form);
    const auto te = al_nth(int64_t{2}, form);
    const auto ee = al_nth(int64_t{3}, form);
    if (al_truthy(xa_air_rt_int_lit_p(te)) &&
      al_truthy(xa_air_rt_int_lit_p(ee)) &&
      (te == int64_t{1}) &&
      (ee == int64_t{0}) &&
      al_is_pair(ce) &&
      al_truthy(xa_air_proper_list_p(ce)) &&
      ((!al_is_null(xa_air_rt_cmp_op(xa_air_rt_kw_str(al_head(ce))))) ||
        (!al_is_null(xa_air_rt_fcmp_op(xa_air_rt_kw_str(al_head(ce))))))) {
      return xa_air_rt_eval_args(
        al_sym("ty-unop"),
        al_cons("l.zext", "i64"),
        al_list(ce),
        nullptr,
        kstk,
        st
      );
    } else {
      const auto pre_sids = xa_air_rt_st_asids(st);
      const auto pre_vals = xa_air_rt_st_svals(st);
      const auto brt = xa_air_rt_fresh_blk("iet_", st);
      const auto then_b = al_head(brt);
      const auto bre = xa_air_rt_fresh_blk("iee_", al_tail(brt));
      const auto else_b = al_head(bre);
      return xa_air_rt_step_cond(
        ce,
        then_b,
        nullptr,
        else_b,
        nullptr,
        al_cons(al_list(al_sym("k-if-expr-enter"), te, ee, pre_sids, pre_vals, then_b, else_b), kstk),
        al_tail(bre)
      );
    }
  } else if (al_equal(hd, "xa-s-byte-at")) {
    return xa_air_rt_eval_args(
      al_sym("s-byte-at"),
      xa_air_rt_kw_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-load-u64")) {
    return xa_air_rt_eval_args(
      al_sym("s-load-u64"),
      xa_air_rt_kw_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-load-w")) {
    return xa_air_rt_eval_args(
      al_sym("s-load-w"),
      al_list(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        xa_air_rt_kw_str(al_nth(int64_t{3}, form))
      ),
      al_tail(al_tail(al_tail(al_tail(form)))),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-mmio-load")) {
    return xa_air_rt_eval_args(
      al_sym("s-mmio-load"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-load")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-load"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-cas")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-cas"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-xadd")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-xadd"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-call-leaf") || al_equal(hd, "xa-s-call-leaf-sync")) {
    return xa_air_rt_eval_args(
      al_sym("s-call-leaf"),
      al_cons(xa_air_rt_lbl_str(al_nth(int64_t{1}, form)), al_equal(hd, "xa-s-call-leaf-sync")),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "load")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto fm = xa_air_rt_fold_mem(mty, al_nth(int64_t{2}, form), al_nth(int64_t{3}, form));
    if (al_eq(al_head(fm), al_sym("loadx"))) {
      return xa_air_rt_eval_args(
        al_sym("loadx"),
        al_list(mty, al_nth(int64_t{3}, fm), al_nth(int64_t{4}, fm)),
        al_list(al_nth(int64_t{1}, fm), al_nth(int64_t{2}, fm)),
        nullptr,
        kstk,
        st
      );
    } else {
      return xa_air_rt_eval_args(
        al_sym("load"),
        mty,
        al_list(al_nth(int64_t{1}, fm), al_nth(int64_t{2}, fm)),
        nullptr,
        kstk,
        st
      );
    }
  } else if (al_equal(hd, "load-acq")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("load-acq"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "load-vol")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("load-vol"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "isa")) {
    const auto kind = al_nth(int64_t{1}, form);
    const auto has_sr = al_equal(kind, "a64-mrs");
    const auto sr = al_if(al_truthy(has_sr), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return nullptr; });
    const auto aforms = al_if(al_truthy(has_sr), [&]() { return al_tail(al_tail(al_tail(form))); }, [&]() { return al_tail(al_tail(form)); });
    const auto attrs = xa_air_rt_isa_attrs(kind, sr, st);
    return xa_air_rt_eval_args(al_sym("isa-expr"), attrs, aforms, nullptr, kstk, st);
  } else if (al_equal(hd, "xadd")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("xadd"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "xchg")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("xchg"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "loadx")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto sc = al_nth(int64_t{4}, form);
    const auto disp = al_nth(int64_t{5}, form);
    return xa_air_rt_eval_args(
      al_sym("loadx"),
      al_list(mty, sc, disp),
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call")) {
    return xa_air_rt_eval_args(
      al_sym("call-expr"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-clo")) {
    return xa_air_rt_eval_args(al_sym("call-clo-expr"), nullptr, al_tail(form), nullptr, kstk, st);
  } else if (al_equal(hd, "call-rt")) {
    return xa_air_rt_eval_args(
      al_sym("call-rt-expr"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-expr"),
      al_list(xa_air_rt_lbl_str(al_nth(int64_t{1}, form)), al_nth(int64_t{2}, form), "i64"),
      al_tail(al_tail(al_tail(form))),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext-raw")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-raw-expr"),
      al_list(xa_air_rt_lbl_str(al_nth(int64_t{1}, form)), al_nth(int64_t{2}, form), "i64"),
      al_tail(al_tail(al_tail(form))),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext-ty")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-expr"),
      al_list(
        xa_air_rt_lbl_str(al_nth(int64_t{2}, form)),
        al_nth(int64_t{3}, form),
        xa_air_rt_parse_ty(al_nth(int64_t{1}, form))
      ),
      al_tail(al_tail(al_tail(al_tail(form)))),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext-raw-ty")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-raw-expr"),
      al_list(
        xa_air_rt_lbl_str(al_nth(int64_t{2}, form)),
        al_nth(int64_t{3}, form),
        xa_air_rt_parse_ty(al_nth(int64_t{1}, form))
      ),
      al_tail(al_tail(al_tail(al_tail(form)))),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "sys")) {
    return xa_air_rt_eval_args(
      al_sym("sys-expr"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      nullptr,
      kstk,
      st
    );
  } else {
    return xa_air_rt_step_expr_simd(hd, form, kstk, st);
  }
}

/// Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op.
// local
[[nodiscard]] AlVal xa_air_rt_step_expr_simd(auto hd, auto form, auto kstk, auto st) {
  if (al_equal(hd, "vload")) {
    return xa_air_rt_eval_args(
      al_sym("vload"),
      xa_air_rt_parse_ty(al_nth(int64_t{1}, form)),
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vadd") ||
    al_equal(hd, "vmul") ||
    al_equal(hd, "veq") ||
    al_equal(hd, "vgt") ||
    al_equal(hd, "vor") ||
    al_equal(hd, "vxor")) {
    return xa_air_rt_eval_args(
      al_sym("vbin"),
      [&]() -> AlVal {
        if (al_equal(hd, "vadd")) {
          return "v.add";
        } else if (al_equal(hd, "vmul")) {
          return "v.mul";
        } else if (al_equal(hd, "vor")) {
          return "v.or";
        } else if (al_equal(hd, "vxor")) {
          return "v.xor";
        } else if (al_equal(hd, "vgt")) {
          return "v.cmpgt";
        } else {
          return "v.cmpeq";
        }
      }(),
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vfma")) {
    return xa_air_rt_eval_args(
      al_sym("vfma"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vbcast")) {
    return xa_air_rt_eval_args(
      al_sym("vbcast"),
      xa_air_rt_parse_ty(al_nth(int64_t{1}, form)),
      al_list(al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vzero")) {
    const auto vty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto chk = [&]() -> AlVal {
      if (al_truthy(xa_air_v_vec_type_p(vty))) {
        return true;
      } else {
        throw std::runtime_error(al_str("xa-air-rt: vzero expects (vec ELEM LANES)"));
      }
    }();
    const auto z = al_if(al_truthy(xa_air_v_float_type_p(al_nth(int64_t{1}, vty))), [&]() { return al_list(al_sym("imm-f"), "0.0"); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
    const auto res = xa_air_rt_emit1(
      "vz_",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), z),
      st
    );
    return xa_air_rt_apply_k_val(al_head(res), kstk, al_tail(res));
  } else if (al_equal(hd, "vmask")) {
    return xa_air_rt_eval_args(
      al_sym("vmask"),
      nullptr,
      al_list(al_nth(int64_t{1}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vred")) {
    const auto rop = al_if(al_is_sym(al_nth(int64_t{1}, form)), [&]() { return al_str(al_nth(int64_t{1}, form)); }, [&]() { return ""; });
    if (!(xa_list_len(form) == int64_t{3})) {
      throw std::runtime_error(al_str("xa-air-rt: vred expects (vred OP v)"));
    } else if (!(al_equal(rop, "add") ||
      al_equal(rop, "mul") ||
      al_equal(rop, "min") ||
      al_equal(rop, "max") ||
      al_equal(rop, "and") ||
      al_equal(rop, "or") ||
      al_equal(rop, "xor"))) {
      throw std::runtime_error(al_str("xa-air-rt: vred op must be add, mul, min, max, and, or or xor"));
    } else {
      return xa_air_rt_eval_args(
        al_sym("vred"),
        rop,
        al_list(al_nth(int64_t{2}, form)),
        nullptr,
        kstk,
        st
      );
    }
  } else if (al_equal(hd, "vwiden")) {
    return xa_air_rt_eval_args(
      al_sym("vwiden"),
      xa_air_rt_parse_ty(al_nth(int64_t{1}, form)),
      al_list(al_nth(int64_t{2}, form)),
      nullptr,
      kstk,
      st
    );
  } else if (al_equal(hd, "vget")) {
    const auto k = al_nth(int64_t{3}, form);
    if (!(al_is_int(k) && (k >= int64_t{0}) && (k < int64_t{64}))) {
      throw std::runtime_error(al_str("xa-air-rt: vget lane/half index must be a literal 0..63"));
    } else {
      return xa_air_rt_eval_args(
        al_sym("vget"),
        al_cons(xa_air_rt_parse_ty(al_nth(int64_t{1}, form)), k),
        al_list(al_nth(int64_t{2}, form)),
        nullptr,
        kstk,
        st
      );
    }
  } else {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unsupported expr op ", al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return al_format_sexp(form); }))));
  }
}

/// Lowers one Alien-S v2 statement (progn, let/let*/let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl).
[[nodiscard]] AlVal xa_air_rt_step_stmt(auto form, auto kstk, auto st) {
  if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
    throw std::runtime_error(al_str("xa-air-rt: invalid stmt"));
  } else {
    const auto hd = xa_air_rt_kw_str(al_head(form));
    if (al_equal(hd, "progn")) {
      return xa_air_rt_apply_k_unit(al_cons(al_list(al_sym("k-seq"), al_tail(form)), kstk), st);
    } else if (al_equal(hd, "let") || al_equal(hd, "let*")) {
      const auto is_seq = al_equal(hd, "let*");
      const auto bs = al_nth(int64_t{1}, form);
      const auto body = al_tail(al_tail(form));
      const auto saved_env = xa_air_rt_st_env(st);
      const auto saved_asids = xa_air_rt_st_asids(st);
      if (al_is_null(bs)) {
        return xa_air_rt_step(al_list(al_sym("stmt"), al_cons(al_sym("progn"), body)), kstk, st);
      } else {
        const auto b0 = al_head(bs);
        const auto nm0 = xa_air_ident_str(al_nth(int64_t{0}, b0));
        const auto ty0 = xa_air_rt_parse_ty(al_nth(int64_t{1}, b0));
        return xa_air_rt_step(
          al_list(al_sym("expr"), al_nth(int64_t{2}, b0)),
          al_cons(al_list(
            al_sym("k-let-step"),
            is_seq,
            al_tail(bs),
            nullptr,
            body,
            saved_env,
            saved_asids,
            nm0,
            ty0
          ), kstk),
          st
        );
      }
    } else if (al_equal(hd, "let-mv")) {
      const auto bs = xa_air_rt_parse_mv_bindings(al_nth(int64_t{1}, form), nullptr);
      const auto expr = al_nth(int64_t{2}, form);
      const auto body = al_tail(al_tail(al_tail(form)));
      const auto saved_env = xa_air_rt_st_env(st);
      const auto saved_asids = xa_air_rt_st_asids(st);
      const auto kstk1 = al_cons(al_list(al_sym("k-seq"), body), al_cons(al_list(al_sym("k-let-end"), saved_env, saved_asids), kstk));
      const auto ehd = [&]() -> AlVal {
        if (al_is_pair(expr) && al_truthy(xa_air_proper_list_p(expr))) {
          return xa_air_rt_kw_str(al_head(expr));
        } else {
          throw std::runtime_error(al_str("xa-air-rt: let-mv expr must be a form"));
        }
      }();
      if (al_equal(ehd, "add-ovf")) {
        return xa_air_rt_eval_args(
          al_sym("let-mv"),
          al_list(bs, "l.add.ovf", nullptr, nullptr),
          al_list(al_nth(int64_t{1}, expr), al_nth(int64_t{2}, expr)),
          true,
          kstk1,
          st
        );
      } else if (al_equal(ehd, "sub-ovf")) {
        return xa_air_rt_eval_args(
          al_sym("let-mv"),
          al_list(bs, "l.sub.ovf", nullptr, nullptr),
          al_list(al_nth(int64_t{1}, expr), al_nth(int64_t{2}, expr)),
          true,
          kstk1,
          st
        );
      } else if (al_equal(ehd, "mul-ovf")) {
        return xa_air_rt_eval_args(
          al_sym("let-mv"),
          al_list(bs, "l.mul.ovf", nullptr, nullptr),
          al_list(al_nth(int64_t{1}, expr), al_nth(int64_t{2}, expr)),
          true,
          kstk1,
          st
        );
      } else if (al_equal(ehd, "cas")) {
        const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, expr));
        return xa_air_rt_eval_args(
          al_sym("let-mv"),
          al_list(bs, "l.cas", mty, al_list(al_list("ord", "sc"))),
          al_list(
            al_nth(int64_t{2}, expr),
            al_nth(int64_t{3}, expr),
            al_nth(int64_t{4}, expr),
            al_nth(int64_t{5}, expr)
          ),
          true,
          kstk1,
          st
        );
      } else if (al_equal(ehd, "call")) {
        return xa_air_rt_eval_args(
          al_sym("let-mv-call"),
          al_list(bs, xa_air_rt_lbl_str(al_nth(int64_t{1}, expr))),
          al_tail(al_tail(expr)),
          true,
          kstk1,
          st
        );
      } else if (al_equal(ehd, "call-clo")) {
        return xa_air_rt_eval_args(al_sym("let-mv-clo"), al_list(bs), al_tail(expr), true, kstk1, st);
      } else if (al_equal(ehd, "isa")) {
        const auto kind = al_nth(int64_t{1}, expr);
        const auto attrs = xa_air_rt_isa_attrs(kind, nullptr, st);
        return xa_air_rt_eval_args(
          al_sym("let-mv"),
          al_list(bs, "l.isa", nullptr, attrs),
          al_tail(al_tail(expr)),
          true,
          kstk1,
          st
        );
      } else {
        throw std::runtime_error(al_str(al_cat("xa-air-rt: unsupported let-mv expr ", al_if(al_is_str(ehd), [&]() { return ehd; }, [&]() { return al_format_sexp(expr); }))));
      }
    } else if (al_equal(hd, "set!")) {
      const auto nm = xa_air_ident_str(al_nth(int64_t{1}, form));
      return xa_air_rt_step(
        al_list(al_sym("expr"), al_nth(int64_t{2}, form)),
        al_cons(al_list(al_sym("k-set"), nm), kstk),
        st
      );
    } else if (al_equal(hd, "if")) {
      const auto n = xa_list_len(form);
      const auto cond_e = al_nth(int64_t{1}, form);
      const auto then_s = al_nth(int64_t{2}, form);
      const auto has_else = (n >= int64_t{4});
      const auto else_s = al_if(al_truthy(has_else), [&]() { return al_nth(int64_t{3}, form); }, [&]() { return nullptr; });
      const auto pre_sids = xa_air_rt_st_asids(st);
      const auto pre_vals = xa_air_rt_st_svals(st);
      const auto brt = xa_air_rt_fresh_blk("ift_", st);
      const auto then_b = al_head(brt);
      const auto bre = xa_air_rt_fresh_blk("ife_", al_tail(brt));
      const auto else_b = al_head(bre);
      return xa_air_rt_step_cond(
        cond_e,
        then_b,
        nullptr,
        else_b,
        nullptr,
        al_cons(al_list(
          al_sym("k-if-enter"),
          then_s,
          else_s,
          has_else,
          pre_sids,
          pre_vals,
          then_b,
          else_b
        ), kstk),
        al_tail(bre)
      );
    } else if (al_equal(hd, "when")) {
      return xa_air_rt_step_stmt(
        al_list(
          al_sym("if"),
          al_nth(int64_t{1}, form),
          al_cons(al_sym("progn"), al_tail(al_tail(form)))
        ),
        kstk,
        st
      );
    } else if (al_equal(hd, "unless")) {
      return xa_air_rt_step_stmt(
        al_list(
          al_sym("if"),
          al_list(al_sym("not"), al_nth(int64_t{1}, form)),
          al_cons(al_sym("progn"), al_tail(al_tail(form)))
        ),
        kstk,
        st
      );
    } else {
      return xa_air_rt_step_stmt_ctl(hd, form, kstk, st);
    }
  }
}

/// Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt.
// local
[[nodiscard]] AlVal xa_air_rt_step_stmt_ctl(auto hd, auto form, auto kstk, auto st) {
  if (al_equal(hd, "while")) {
    const auto cond_e = al_nth(int64_t{1}, form);
    const auto body = al_tail(al_tail(form));
    const auto env = xa_air_rt_st_env(st);
    const auto mut_sids = xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(body, env, nullptr), nullptr, nullptr);
    const auto pre_vals = xa_air_rt_st_svals(st);
    const auto stys = xa_air_rt_st_stys(st);
    const auto init_args = xa_air_rt_sids_ops(mut_sids, pre_vals, nullptr);
    const auto is_inf = xa_air_rt_const_true_p(cond_e);
    const auto has_brk = al_if(al_truthy(is_inf), [&]() { return xa_air_rt_scan_break_loop(body, xa_air_rt_st_target(st)); }, [&]() { return true; });
    const auto brh = xa_air_rt_fresh_blk("wh_", st);
    const auto hdr_b = al_head(brh);
    const auto brb = al_if(al_truthy(is_inf), [&]() { return al_cons(hdr_b, al_tail(brh)); }, [&]() { return xa_air_rt_fresh_blk("wb_", al_tail(brh)); });
    const auto body_b = al_head(brb);
    const auto bra = xa_air_rt_fresh_blk("wa_", al_tail(brb));
    const auto after_b = al_head(bra);
    const auto st1 = xa_air_rt_close_with_jump(hdr_b, init_args, al_tail(bra));
    const auto hpr = xa_air_rt_mk_blk_params(mut_sids, "whp_", stys, st1, nullptr, pre_vals);
    const auto hdr_params = al_nth(int64_t{0}, hpr);
    const auto hdr_svals = al_nth(int64_t{1}, hpr);
    const auto hdr_ops = xa_air_rt_sids_ops(mut_sids, hdr_svals, nullptr);
    const auto apr = xa_air_rt_mk_blk_params(
      mut_sids,
      "wap_",
      stys,
      al_nth(int64_t{2}, hpr),
      nullptr,
      pre_vals
    );
    const auto after_params = al_nth(int64_t{0}, apr);
    const auto after_svals = al_nth(int64_t{1}, apr);
    const auto st2 = xa_air_rt_open_blk(
      hdr_b,
      hdr_params,
      al_list("loop-header"),
      xa_air_rt_st_set_svals(al_nth(int64_t{2}, apr), hdr_svals)
    );
    const auto saved_loops = xa_air_rt_st_loops(st2);
    if (al_truthy(is_inf)) {
      const auto loop_rec = al_list(hdr_b, after_b, mut_sids);
      const auto st3 = xa_air_rt_st_set_loops(st2, al_cons(loop_rec, saved_loops));
      return xa_air_rt_step(
        al_list(al_sym("stmt"), al_cons(al_sym("progn"), body)),
        al_cons(al_list(
          al_sym("k-while-body-end"),
          hdr_b,
          after_b,
          mut_sids,
          after_params,
          after_svals,
          saved_loops,
          has_brk
        ), kstk),
        st3
      );
    } else {
      return xa_air_rt_step_cond(
        cond_e,
        body_b,
        nullptr,
        after_b,
        hdr_ops,
        al_cons(al_list(
          al_sym("k-while-enter"),
          hdr_b,
          body_b,
          after_b,
          mut_sids,
          after_params,
          after_svals,
          saved_loops,
          body,
          true
        ), kstk),
        st2
      );
    }
  } else if (al_equal(hd, "break")) {
    const auto loops = xa_air_rt_st_loops(st);
    if (al_is_null(loops)) {
      throw std::runtime_error(al_str("xa-air-rt: break outside while"));
    } else {
      const auto lp = al_head(loops);
      const auto after_b = al_nth(int64_t{1}, lp);
      const auto mut_sids = al_nth(int64_t{2}, lp);
      const auto args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), nullptr);
      return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(after_b, args, st));
    }
  } else if (al_equal(hd, "continue")) {
    const auto loops = xa_air_rt_st_loops(st);
    if (al_is_null(loops)) {
      throw std::runtime_error(al_str("xa-air-rt: continue outside while"));
    } else {
      const auto lp = al_head(loops);
      const auto hdr_b = al_nth(int64_t{0}, lp);
      const auto mut_sids = al_nth(int64_t{2}, lp);
      const auto args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), nullptr);
      return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(hdr_b, args, st));
    }
  } else if (al_equal(hd, "ret")) {
    return xa_air_rt_eval_args(al_sym("ret"), nullptr, al_tail(form), true, kstk, st);
  } else if (al_equal(hd, "call") || al_equal(hd, "call-void")) {
    return xa_air_rt_eval_args(
      al_sym("call-void"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext") || al_equal(hd, "call-ext-void")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-void"),
      al_list(xa_air_rt_lbl_str(al_nth(int64_t{1}, form)), al_nth(int64_t{2}, form)),
      al_tail(al_tail(al_tail(form))),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-ext-raw") || al_equal(hd, "call-ext-raw-void")) {
    return xa_air_rt_eval_args(
      al_sym("call-ext-raw-void"),
      al_list(xa_air_rt_lbl_str(al_nth(int64_t{1}, form)), al_nth(int64_t{2}, form)),
      al_tail(al_tail(al_tail(form))),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "call-clo")) {
    return xa_air_rt_eval_args(al_sym("call-clo-void"), nullptr, al_tail(form), true, kstk, st);
  } else if (al_equal(hd, "tailcall")) {
    return xa_air_rt_eval_args(
      al_sym("tailcall"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "tailcall-clo")) {
    return xa_air_rt_eval_args(al_sym("tailcall-clo"), nullptr, al_tail(form), true, kstk, st);
  } else if (al_equal(hd, "xa-s-byte-put")) {
    return xa_air_rt_eval_args(
      al_sym("s-byte-put"),
      xa_air_rt_kw_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-put-w")) {
    return xa_air_rt_eval_args(
      al_sym("s-put-w"),
      al_list(
        al_nth(int64_t{1}, form),
        al_nth(int64_t{2}, form),
        xa_air_rt_kw_str(al_nth(int64_t{3}, form))
      ),
      al_tail(al_tail(al_tail(al_tail(form)))),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-mmio-put")) {
    return xa_air_rt_eval_args(
      al_sym("s-mmio-put"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-store")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-store"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-cas")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-cas-void"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xa-s-atomic-xadd")) {
    return xa_air_rt_eval_args(
      al_sym("s-atomic-xadd-void"),
      al_nth(int64_t{1}, form),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else {
    return xa_air_rt_step_stmt_mem(hd, form, kstk, st);
  }
}

/// Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
/// errors on any unsupported op.
// local
[[nodiscard]] AlVal xa_air_rt_step_stmt_mem(auto hd, auto form, auto kstk, auto st) {
  if (al_equal(hd, "store")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto fm = xa_air_rt_fold_mem(mty, al_nth(int64_t{2}, form), al_nth(int64_t{3}, form));
    if (al_eq(al_head(fm), al_sym("loadx"))) {
      return xa_air_rt_eval_args(
        al_sym("storex"),
        al_list(mty, al_nth(int64_t{3}, fm), al_nth(int64_t{4}, fm)),
        al_list(al_nth(int64_t{1}, fm), al_nth(int64_t{2}, fm), al_nth(int64_t{4}, form)),
        true,
        kstk,
        st
      );
    } else {
      return xa_air_rt_eval_args(
        al_sym("store"),
        mty,
        al_list(al_nth(int64_t{1}, fm), al_nth(int64_t{2}, fm), al_nth(int64_t{4}, form)),
        true,
        kstk,
        st
      );
    }
  } else if (al_equal(hd, "store-rel")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("store-rel"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xadd")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("xadd-void"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "xchg")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    return xa_air_rt_eval_args(
      al_sym("xchg-void"),
      mty,
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "fence")) {
    const auto ord = al_if(al_is_pair(al_tail(form)), [&]() { return xa_air_rt_kw_str(al_nth(int64_t{1}, form)); }, [&]() { return "sc"; });
    return xa_air_rt_apply_k_unit(
      kstk,
      xa_air_rt_emit0_attrs("l.fence", nullptr, al_list(al_list("ord", ord)), st)
    );
  } else if (al_equal(hd, "spin-hint")) {
    return xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("l.spin-hint", nullptr, st));
  } else if (al_equal(hd, "isa-void")) {
    const auto kind = al_nth(int64_t{1}, form);
    const auto has_sr = al_equal(kind, "a64-msr");
    const auto sr = al_if(al_truthy(has_sr), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return nullptr; });
    const auto aforms = al_if(al_truthy(has_sr), [&]() { return al_tail(al_tail(al_tail(form))); }, [&]() { return al_tail(al_tail(form)); });
    const auto attrs = xa_air_rt_isa_attrs(kind, sr, st);
    return xa_air_rt_eval_args(al_sym("isa-void"), attrs, aforms, true, kstk, st);
  } else if (al_equal(hd, "storex")) {
    const auto mty = xa_air_rt_parse_ty(al_nth(int64_t{1}, form));
    const auto sc = al_nth(int64_t{4}, form);
    const auto disp = al_nth(int64_t{5}, form);
    return xa_air_rt_eval_args(
      al_sym("storex"),
      al_list(mty, sc, disp),
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{6}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "tc-store")) {
    return xa_air_rt_eval_args(
      al_sym("tc-store"),
      xa_air_rt_kw_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "hp-set")) {
    return xa_air_rt_eval_args(
      al_sym("hp-set"),
      nullptr,
      al_list(al_nth(int64_t{1}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "hl-set")) {
    return xa_air_rt_eval_args(
      al_sym("hl-set"),
      nullptr,
      al_list(al_nth(int64_t{1}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "memcpy")) {
    return xa_air_rt_eval_args(
      al_sym("memcpy"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "memset")) {
    return xa_air_rt_eval_args(
      al_sym("memset"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form), al_nth(int64_t{3}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "icache-flush")) {
    return xa_air_rt_eval_args(
      al_sym("icache-flush"),
      nullptr,
      al_list(al_nth(int64_t{1}, form), al_nth(int64_t{2}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "sys-void")) {
    return xa_air_rt_eval_args(
      al_sym("sys-void"),
      xa_air_rt_lbl_str(al_nth(int64_t{1}, form)),
      al_tail(al_tail(form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "trap")) {
    const auto tk = xa_air_rt_kw_str(al_nth(int64_t{1}, form));
    return xa_air_rt_apply_k_unit(
      kstk,
      xa_air_rt_close_blk(
        xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), tk)), nullptr, nullptr),
        st
      )
    );
  } else if (al_equal(hd, "impl")) {
    const auto branch = xa_air_rt_pick_impl(al_tail(form), xa_air_rt_st_target(st));
    if (al_is_null(branch)) {
      return xa_air_rt_apply_k_unit(kstk, st);
    } else {
      return xa_air_rt_step(al_list(al_sym("stmt"), al_cons(al_sym("progn"), branch)), kstk, st);
    }
  } else if (al_equal(hd, "vstore")) {
    return xa_air_rt_eval_args(
      al_sym("vstore"),
      xa_air_rt_parse_ty(al_nth(int64_t{1}, form)),
      al_list(al_nth(int64_t{2}, form), al_nth(int64_t{3}, form), al_nth(int64_t{4}, form)),
      true,
      kstk,
      st
    );
  } else if (al_equal(hd, "vzeroupper")) {
    return xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("v.zeroupper", nullptr, st));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-air-rt: unsupported stmt op ", hd)));
  }
}

/// Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body.
[[nodiscard]] AlVal xa_air_rt_seed_params(auto params, auto st) {
  if (al_is_null(params)) {
    return st;
  } else {
    const auto p = al_head(params);
    const auto nm = al_nth(int64_t{0}, p);
    const auto ty = al_nth(int64_t{1}, p);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_air_rt_st_used(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_sb_put(nm, true, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_rt_st_set_ids(st, xa_air_rt_st_vid(st), xa_air_rt_st_bid(st), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_air_rt_bind_slot(nm, ty, al_list(al_sym("var"), nm), _x_th_4);
    return xa_air_rt_seed_params(al_tail(params), _x_th_5);
  }
}

/// Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map.
[[nodiscard]] AlVal xa_air_rt_lower_routine_sigs(auto form, auto target, auto sig_map) {
  const auto hdr = xa_air_rt_parse_routine_hdr(form);
  const auto fname = al_nth(int64_t{0}, hdr);
  const auto params = al_nth(int64_t{1}, hdr);
  const auto rets = al_nth(int64_t{2}, hdr);
  const auto attrs = al_nth(int64_t{3}, hdr);
  const auto body = al_nth(int64_t{4}, hdr);
  const auto st0 = xa_air_rt_seed_params(params, xa_air_rt_mk_st(target, sig_map, rets));
  const auto st1 = xa_air_rt_open_blk("entry", params, nullptr, st0);
  const auto st2 = xa_air_rt_step(al_list(al_sym("stmt"), al_cons(al_sym("progn"), body)), nullptr, st1);
  const auto st3 = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_st_open_p(st2))) {
      if (al_is_null(rets)) {
        return xa_air_rt_close_blk(xa_air_mk_term("ret", nullptr, nullptr, nullptr), st2);
      } else {
        throw std::runtime_error(al_str(al_cat("xa-air-rt: missing ret in non-void routine ", fname)));
      }
    } else {
      return st2;
    }
  }();
  const auto raw_blks = al_reverse(xa_air_rt_st_fblks(st3));
  const auto bi = xa_air_l_build_blks_loop(
    raw_blks,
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
    fname,
    params,
    rets,
    int64_t{0},
    int64_t{0},
    xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
    al_nth(int64_t{1}, bi),
    al_nth(int64_t{2}, bi),
    al_nth(int64_t{3}, bi),
    attrs
  );
}

/// Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures.
[[nodiscard]] AlVal xa_air_rt_lower_routine(auto form, auto target) {
  const auto hdr = xa_air_rt_parse_routine_hdr(form);
  const auto sigs = xa_sb_put(al_nth(int64_t{0}, hdr), al_nth(int64_t{2}, hdr), xa_air_rt_default_sigs());
  return xa_air_rt_lower_routine_sigs(form, target, sigs);
}

/// Partitions module forms into parsed static (data ...) records and raw (routine ...) forms.
[[nodiscard]] AlVal xa_air_rt_split_mod_items(auto forms, auto data_rev, auto rforms_rev) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(data_rev), al_reverse(rforms_rev));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "data")) {
      const auto dr = xa_air_parse_data(f);
      if (al_truthy(xa_air_err_p(dr))) {
        throw std::runtime_error(al_str(al_tail(dr)));
      } else {
        return xa_air_rt_split_mod_items(al_tail(forms), al_cons(al_tail(dr), data_rev), rforms_rev);
      }
    } else if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      return xa_air_rt_split_mod_items(al_tail(forms), data_rev, al_cons(f, rforms_rev));
    } else {
      throw std::runtime_error(al_str("xa-air-rt: unknown module form"));
    }
  }
}

/// Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions.
[[nodiscard]] AlVal xa_air_rt_lower_routines_seq(auto rforms, auto target, auto sigs, auto acc) {
  if (al_is_null(rforms)) {
    return al_reverse(acc);
  } else {
    const auto fn = xa_air_rt_lower_routine_sigs(al_head(rforms), target, sigs);
    return xa_air_rt_lower_routines_seq(al_tail(rforms), target, sigs, al_cons(fn, acc));
  }
}

/// Lowers a list of Alien-S v2 routines under shared module signatures.
[[nodiscard]] AlVal xa_air_rt_lower_routines(auto rforms, auto target, auto sigs) {
  return xa_air_rt_lower_routines_seq(rforms, target, sigs, nullptr);
}

/// Splits and lowers a module's static data and routines into a (data . funcs) pair.
[[nodiscard]] AlVal xa_air_rt_lower_mod_items(auto forms, auto target, auto sigs, auto data_rev, auto fns_rev) {
  const auto dr = xa_air_rt_split_mod_items(forms, data_rev, nullptr);
  const auto data = al_head(dr);
  const auto fns = xa_air_rt_lower_routines(al_tail(dr), target, sigs);
  return al_cons(data, al_if(al_is_null(fns_rev), [&]() { return fns; }, [&]() { return xa_append_fast(al_reverse(fns_rev), fns); }));
}

/// Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference.
[[nodiscard]] AlVal xa_air_rt_lower_mod_opts(auto name, auto forms, auto target, auto fix_eff_p) {
  const auto mn = xa_air_rt_lbl_str(name);
  const auto sigs = xa_air_rt_scan_mod_sigs(forms, xa_air_rt_default_sigs());
  const auto df = xa_air_rt_lower_mod_items(forms, target, sigs, nullptr, nullptr);
  const auto fns = al_if(al_truthy(fix_eff_p), [&]() { return xa_air_l_fix_effects_opts(al_tail(df), true); }, [&]() { return al_tail(df); });
  return xa_air_mk_mod(mn, al_head(df), fns, al_list("privileged"));
}

/// Public entry lowering an Alien-S v2 module with full effect inference enabled.
[[nodiscard]] AlVal xa_air_rt_lower_mod(auto name, auto forms, auto target) {
  return xa_air_rt_lower_mod_opts(name, forms, target, true);
}

/// Extracts the string name of a raw (routine ...) form, or nil for non-routine forms.
[[nodiscard]] AlVal xa_air_rt_routine_name(auto f) {
  if (al_is_pair(f) &&
    al_equal(xa_air_rt_kw_str(al_head(f)), "routine") &&
    al_is_pair(al_tail(f))) {
    return xa_air_rt_lbl_str(al_nth(int64_t{1}, f));
  } else {
    return nullptr;
  }
}

/// Indexes an override routine list by routine name so later waves replace M4a core stubs in place.
[[nodiscard]] AlVal xa_air_rt_build_ov_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto f = al_head(xs);
    const auto nm = xa_air_rt_routine_name(f);
    if (al_is_str(nm)) {
      return xa_air_rt_build_ov_map(al_tail(xs), xa_sb_put(nm, f, m));
    } else {
      return xa_air_rt_build_ov_map(al_tail(xs), m);
    }
  }
}

/// Replaces matching base routines with their override definitions while preserving base declaration order.
[[nodiscard]] AlVal xa_air_rt_merge_base_loop(auto base, auto ov_map, auto seen, auto acc) {
  if (al_is_null(base)) {
    return al_cons(seen, acc);
  } else {
    const auto f = al_head(base);
    const auto nm = xa_air_rt_routine_name(f);
    const auto h = al_if(al_is_str(nm), [&]() { return xa_sb_get(nm, ov_map); }, [&]() { return nullptr; });
    if (!al_is_null(h)) {
      return xa_air_rt_merge_base_loop(
        al_tail(base),
        ov_map,
        xa_sb_put(nm, true, seen),
        al_cons(al_tail(h), acc)
      );
    } else {
      return xa_air_rt_merge_base_loop(al_tail(base), ov_map, seen, al_cons(f, acc));
    }
  }
}

/// Appends newly introduced override routines that did not replace an existing base routine.
[[nodiscard]] AlVal xa_air_rt_merge_ov_loop(auto ovs, auto ov_map, auto seen, auto acc) {
  if (al_is_null(ovs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(ovs);
    const auto nm = xa_air_rt_routine_name(f);
    if (!al_is_str(nm)) {
      return xa_air_rt_merge_ov_loop(al_tail(ovs), ov_map, seen, al_cons(f, acc));
    } else if (!(al_is_null(xa_sb_get(nm, seen)))) {
      return xa_air_rt_merge_ov_loop(al_tail(ovs), ov_map, seen, acc);
    } else {
      const auto h = xa_sb_get(nm, ov_map);
      return xa_air_rt_merge_ov_loop(
        al_tail(ovs),
        ov_map,
        xa_sb_put(nm, true, seen),
        al_cons(al_if(al_is_null(h), [&]() { return f; }, [&]() { return al_tail(h); }), acc)
      );
    }
  }
}

/// Merges two routine lists by name so later runtime waves cleanly override earlier core stubs.
[[nodiscard]] AlVal xa_air_rt_merge_routines(auto base_routines, auto override_routines) {
  if (al_is_null(override_routines)) {
    return base_routines;
  } else {
    const auto ov_map = xa_air_rt_build_ov_map(override_routines, AlMap{});
    const auto r0 = xa_air_rt_merge_base_loop(base_routines, ov_map, AlMap{}, nullptr);
    return xa_air_rt_merge_ov_loop(override_routines, ov_map, al_head(r0), al_tail(r0));
  }
}

/// Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list.
[[nodiscard]] AlVal xa_air_rt_merge_routine_groups(auto routine_lists, auto acc) {
  if (al_is_null(routine_lists)) {
    return acc;
  } else if (al_is_null(acc)) {
    return xa_air_rt_merge_routine_groups_indexed(routine_lists);
  } else {
    return xa_air_rt_merge_routine_groups(
      al_tail(routine_lists),
      xa_air_rt_merge_routines(acc, al_head(routine_lists))
    );
  }
}

/// Flattens nested lists of static (data ...) forms from all runtime waves into a single list.
[[nodiscard]] AlVal xa_air_rt_flatten_data(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_null(x)) {
      return xa_air_rt_flatten_data(al_tail(xs), acc);
    } else if (al_is_pair(x) && al_equal(xa_air_rt_kw_str(al_head(x)), "data")) {
      return xa_air_rt_flatten_data(al_tail(xs), al_cons(x, acc));
    } else if (al_is_pair(x)) {
      return xa_air_rt_flatten_data(al_tail(xs), xa_rev_prepend(x, acc));
    } else {
      throw std::runtime_error(al_str("xa-air-rt: invalid data-list item"));
    }
  }
}

/// Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module.
[[nodiscard]] AlVal xa_air_rt_lower_mod_groups(auto mod_name, auto target, auto data_list, auto routine_lists) {
  const auto dlist = xa_air_rt_flatten_data(data_list, nullptr);
  const auto routines = xa_air_rt_merge_routine_groups(routine_lists, nullptr);
  const auto forms = xa_append_fast(dlist, routines);
  return xa_air_rt_lower_mod(mod_name, forms, target);
}

