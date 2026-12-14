// [Alien pure view (cpp) | 101 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_mac_used_names(auto stk, auto names);
[[nodiscard]] AlVal xa_mac_has_match_loop(auto stk);
[[nodiscard]] AlVal xa_parse_lambda_hdr(auto args);
[[nodiscard]] AlVal xa_cc_mut_eval(auto expr, auto env, auto mut, auto kstk, auto state);
[[nodiscard]] AlVal xa_cc_mut_cont(auto pval, auto mut, auto kstk, auto state);
[[nodiscard]] AlVal xa_cc_copy_binds_u(auto fname, auto params, auto pu, auto enss, auto body, auto results, auto state);
[[nodiscard]] AlVal xa_cc_any_free_p(auto params, auto pu, auto free);
[[nodiscard]] AlVal xa_chk_not_values_type(auto rawt);
[[nodiscard]] AlVal xa_mac_struct_fnames(auto fields, auto acc);

/// Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
/// `string-downcase` on already-lowercase identifiers.
[[nodiscard]] AlVal xa_str_has_upper_p(auto s, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{65}) && (c <= int64_t{90})) {
      return true;
    } else {
      return xa_str_has_upper_p(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
/// macro gensyms never collide with user identifiers.
[[nodiscard]] AlVal xa_mac_used_sym(auto item, auto names) {
  const auto raw = al_str(item);
  const auto n = al_len(raw);
  if ((n >= int64_t{5}) &&
    (al_at_c<0>(raw) == int64_t{95}) &&
    (al_at_c<1>(raw) == int64_t{95}) &&
    (al_at_c<4>(raw) == int64_t{95})) {
    const auto name = al_string_downcase(raw);
    const auto pfx = al_sub(name, int64_t{0}, int64_t{5});
    if (al_equal(pfx, "__xm_") || al_equal(pfx, "__pl_") || al_equal(pfx, "__th_")) {
      return xa_avl_put(name, true, names);
    } else {
      return names;
    }
  } else {
    return names;
  }
}

/// Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`.
[[nodiscard]] AlVal xa_mac_used_list(auto xs, auto rest, auto names) {
  if (al_is_pair(xs)) {
    const auto hd = al_head(xs);
    const auto tl = al_tail(xs);
    if (al_is_sym(hd)) {
      const auto raw = al_str(hd);
      if ((al_len(raw) >= int64_t{5}) &&
        (al_at_c<0>(raw) == int64_t{95}) &&
        (al_at_c<1>(raw) == int64_t{95}) &&
        (al_at_c<4>(raw) == int64_t{95})) {
        return xa_mac_used_list(tl, rest, xa_mac_used_sym(hd, names));
      } else {
        return xa_mac_used_list(tl, rest, names);
      }
    } else if (al_is_pair(hd)) {
      return xa_mac_used_list(tl, al_cons(hd, rest), names);
    } else {
      return xa_mac_used_list(tl, rest, names);
    }
  } else if (al_is_sym(xs)) {
    const auto raw = al_str(xs);
    if ((al_len(raw) >= int64_t{5}) &&
      (al_at_c<0>(raw) == int64_t{95}) &&
      (al_at_c<1>(raw) == int64_t{95}) &&
      (al_at_c<4>(raw) == int64_t{95})) {
      return xa_mac_used_names(rest, xa_mac_used_sym(xs, names));
    } else {
      return xa_mac_used_names(rest, names);
    }
  } else {
    return xa_mac_used_names(rest, names);
  }
}

/// Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide.
[[nodiscard]] AlVal xa_mac_used_names(auto stk, auto names) {
  if (al_is_null(stk)) {
    return names;
  } else {
    const auto item = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_pair(item)) {
      return xa_mac_used_list(item, rest, names);
    } else if (al_is_sym(item)) {
      const auto raw = al_str(item);
      if ((al_len(raw) >= int64_t{5}) &&
        (al_at_c<0>(raw) == int64_t{95}) &&
        (al_at_c<1>(raw) == int64_t{95}) &&
        (al_at_c<4>(raw) == int64_t{95})) {
        return xa_mac_used_names(rest, xa_mac_used_sym(item, names));
      } else {
        return xa_mac_used_names(rest, names);
      }
    } else {
      return xa_mac_used_names(rest, names);
    }
  }
}

/// Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym.
[[nodiscard]] AlVal xa_mac_gensym_pfx(auto pfx, auto gid) {
  const auto u0 = al_tail(gid);
  const auto used = al_if((al_is_pair(u0) && al_eq(al_head(u0), al_sym("lazy"))), [&]() { return xa_mac_used_names(al_tail(u0), nullptr); }, [&]() { return u0; });
  const auto name = al_cat(pfx, al_str(al_head(gid)));
  const auto next = al_cons((al_head(gid) + int64_t{1}), used);
  if (al_truthy(xa_avl_get(name, used))) {
    return xa_mac_gensym_pfx(pfx, next);
  } else {
    return al_cons(al_sym(name), next);
  }
}

/// Generates a fresh `__xm_<n>` hygienic macro temporary symbol.
[[nodiscard]] AlVal xa_mac_gensym(auto gid) {
  return xa_mac_gensym_pfx("__xm_", gid);
}

/// Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring.
[[nodiscard]] AlVal xa_mac_bnds_typed_p(auto bnds) {
  if (al_is_null(al_is_pair(bnds))) {
    return nullptr;
  } else if (al_is_pair(al_head(bnds)) && al_is_pair(al_head(al_head(bnds)))) {
    return true;
  } else {
    return xa_mac_bnds_typed_p(al_tail(bnds));
  }
}

/// Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry.
[[nodiscard]] AlVal xa_mac_bnd_var(auto b) {
  const auto v = al_head(b);
  if (al_is_pair(v)) {
    return al_head(v);
  } else {
    return v;
  }
}

/// Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar.
[[nodiscard]] AlVal xa_mac_even_len_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_tail(xs)))) {
    return nullptr;
  } else {
    return xa_mac_even_len_p(al_tail(al_tail(xs)));
  }
}

/// Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls.
[[nodiscard]] AlVal xa_mac_build_map_put(auto kvs, auto acc) {
  if (al_is_null(kvs) || al_is_null(al_tail(kvs))) {
    return acc;
  } else {
    return xa_mac_build_map_put(
      al_tail(al_tail(kvs)),
      al_list(al_sym("__xa_b_map-put"), acc, al_head(kvs), al_head(al_tail(kvs)))
    );
  }
}

/// Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
/// or `_`-prefixed heads and resumes the worklist scan.
[[nodiscard]] AlVal xa_mac_has_match_str(auto hn, auto args, auto rem) {
  if (al_equal(hn, "match") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "future") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing")) {
    return true;
  } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    return xa_mac_has_match_loop(rem);
  } else if (al_equal(hn, "map") && al_truthy(xa_mac_even_len_p(args))) {
    return true;
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_mac_has_match_loop(rem);
    } else if (al_truthy(xa_mac_bnds_typed_p(al_head(args)))) {
      return true;
    } else {
      return xa_mac_has_match_loop(xa_ffi_push_any(al_tail(args), xa_push_mc_rhss_safe(al_head(args), rem)));
    }
  } else if (al_equal(hn, "mv-let")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_mac_has_match_loop(rem);
    } else {
      return xa_mac_has_match_loop(xa_ffi_push_any(al_tail(args), rem));
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_mac_has_match_loop(rem);
    } else {
      return xa_mac_has_match_loop(xa_ffi_push_any(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem));
    }
  } else if (al_equal(hn, "case")) {
    if (al_is_null(al_is_pair(args))) {
      return xa_mac_has_match_loop(rem);
    } else {
      return xa_mac_has_match_loop(al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)));
    }
  } else if (al_equal(hn, "cond")) {
    return xa_mac_has_match_loop(xa_leaf_cond_push(args, rem));
  } else if (al_equal(hn, "__xa_setq")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xa_mac_has_match_loop(al_cons(al_nth(int64_t{1}, args), rem));
    } else {
      return xa_mac_has_match_loop(rem);
    }
  } else {
    return xa_mac_has_match_loop(xa_ffi_push_any(args, rem));
  }
}

/// Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.).
[[nodiscard]] AlVal xa_mac_has_match_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(expr))) {
      return xa_mac_has_match_loop(rem);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_mac_has_match_loop(xa_ffi_push_any(expr, rem));
      } else if (al_truthy(xa_str_in(al_str(hd), "if-some", "when-some", "if-match", "when-match"))) {
        return true;
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("match")) || al_equal(xar_case_k, al_sym("bind")) || al_equal(xar_case_k, al_sym("recv-match")) || al_equal(xar_case_k, al_sym("par-let")) || al_equal(xar_case_k, al_sym("future")) || al_equal(xar_case_k, al_sym("->>")) || al_equal(xar_case_k, al_sym("quasiquote")) || al_equal(xar_case_k, al_sym("unquote")) || al_equal(xar_case_k, al_sym("unquote-splicing"))) {
          return true;
        } else if (al_equal(xar_case_k, al_sym("quote"))) {
          return xa_mac_has_match_loop(rem);
        } else if (al_equal(xar_case_k, al_sym("map"))) {
          if (al_truthy(xa_mac_even_len_p(args))) {
            return true;
          } else {
            return xa_mac_has_match_loop(xa_ffi_push_any(args, rem));
          }
        } else if (al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("let*"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_mac_has_match_loop(rem);
          } else if (al_truthy(xa_mac_bnds_typed_p(al_head(args)))) {
            return true;
          } else {
            return xa_mac_has_match_loop(xa_ffi_push_any(al_tail(args), xa_push_mc_rhss_safe(al_head(args), rem)));
          }
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_mac_has_match_loop(rem);
          } else {
            return xa_mac_has_match_loop(xa_ffi_push_any(al_tail(args), rem));
          }
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_mac_has_match_loop(rem);
          } else {
            return xa_mac_has_match_loop(xa_ffi_push_any(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem));
          }
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          if (al_is_null(al_is_pair(args))) {
            return xa_mac_has_match_loop(rem);
          } else {
            return xa_mac_has_match_loop(al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)));
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_mac_has_match_loop(xa_leaf_cond_push(args, rem));
        } else {
          const auto raw = al_str(hd);
          const auto n = al_len(raw);
          if ((n < int64_t{3}) || (n > int64_t{16})) {
            return xa_mac_has_match_loop(xa_ffi_push_any(args, rem));
          } else {
            const auto xar_case_k_2 = al_at_c<0>(raw);
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{95}:
                case int64_t{66}:
                case int64_t{67}:
                case int64_t{70}:
                case int64_t{76}:
                case int64_t{77}:
                case int64_t{80}:
                case int64_t{81}:
                case int64_t{82}:
                case int64_t{85}:
                {
                  return xa_mac_has_match_str(al_string_downcase(raw), args, rem);
                }
                case int64_t{98}:
                case int64_t{99}:
                case int64_t{102}:
                case int64_t{108}:
                case int64_t{109}:
                case int64_t{112}:
                case int64_t{113}:
                case int64_t{114}:
                case int64_t{117}:
                {
                  if (al_truthy(xa_str_has_upper_p(raw, int64_t{1}, n))) {
                    return xa_mac_has_match_str(al_string_downcase(raw), args, rem);
                  } else {
                    return xa_mac_has_match_loop(xa_ffi_push_any(args, rem));
                  }
                }
                default: break;
              }
            }
            return xa_mac_has_match_loop(xa_ffi_push_any(args, rem));
          }
        }
      }
    }
  }
}

/// Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms.
[[nodiscard]] AlVal xa_defun_has_ret_p(auto rest) {
  return (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest))));
}

/// Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`.
[[nodiscard]] AlVal xa_parse_lambda_hdr(auto args) {
  if (al_is_null(al_is_pair(args))) {
    return al_list(nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto rawps = al_head(args);
    const auto pnames = xa_pure_param_names(rawps, nullptr);
    const auto rest = al_tail(args);
    const auto hasret = xa_defun_has_ret_p(rest);
    const auto rawret = al_if(al_truthy(hasret), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return nullptr; });
    const auto body = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
    return al_list(rawps, pnames, hasret, rawret, body);
  }
}

/// Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness).
[[nodiscard]] AlVal xa_sym_bang_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{0}) && al_equal(al_at_c<0>(s), int64_t{33}));
      }();
    }
  );
}

/// Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body.
[[nodiscard]] AlVal xa_defun_split_cap(auto rest) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto c0 = al_head(rest);
    if (al_truthy(xa_sym_bang_p(c0))) {
      return al_list(true, c0, al_tail(rest));
    } else if (al_is_pair(c0) && al_truthy(xa_sym_bang_p(al_head(c0)))) {
      return al_list(true, c0, al_tail(rest));
    } else {
      return al_list(nullptr, nullptr, rest);
    }
  } else {
    return al_list(nullptr, nullptr, rest);
  }
}

/// Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`.
[[nodiscard]] AlVal xa_split_defun_sig(auto rest) {
  const auto hasret = xa_defun_has_ret_p(rest);
  const auto rawret = al_if(al_truthy(hasret), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return nullptr; });
  const auto afterret = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto cr = xa_defun_split_cap(afterret);
  return al_list(hasret, rawret, al_head(cr), al_nth(int64_t{1}, cr), al_nth(int64_t{2}, cr));
}

/// Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
/// apart from a nested type argument in a 2-element return spec.
[[nodiscard]] AlVal xa_ret_pred_head_sym_p(auto hd) {
  return al_and(
    al_is_sym(hd),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(hd)),
        [&]() -> AlVal {
          return xa_str_in(
            al_string_downcase(al_str(hd)),
            "=",
            "<",
            ">",
            "<=",
            ">=",
            "fx=",
            "fx<",
            "fx>",
            "fx<=",
            "fx>=",
            "f64=",
            "f64<",
            "f64>",
            "and",
            "or",
            "not",
            "eq",
            "equal",
            "null",
            "pairp",
            "vecp",
            "pvecp",
            "mapp",
            "numberp",
            "stringp",
            "symbolp",
            "futurep"
          );
        }
      );
    }
  );
}

/// Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
/// caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
/// module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
/// The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
[[nodiscard]] AlVal xa_ret_user_type_head_p(auto hd, auto ctx) {
  if (al_is_null(ctx) || al_is_null(hd) || al_is_null(al_is_sym(hd))) {
    return nullptr;
  } else {
    const auto nm = al_string_downcase(al_str(hd));
    const auto k = al_head(ctx);
    if (al_eq(k, al_sym("tbl"))) {
      const auto td = xa_lookup_tdecl_info(nm, al_nth(int64_t{1}, ctx), al_nth(int64_t{2}, ctx));
      return ((!al_is_null(td)) &&
        al_is_int(al_nth(int64_t{1}, td)) &&
        (al_nth(int64_t{1}, td) > int64_t{0}));
    } else if (al_eq(k, al_sym("env"))) {
      const auto ar = xa_mod_type_arity(hd, al_nth(int64_t{1}, ctx));
      return (al_is_int(ar) && (ar > int64_t{0}));
    } else if (al_eq(k, al_sym("ta"))) {
      const auto sh = xa_avl_get(nm, al_nth(int64_t{1}, ctx));
      const auto ah = xa_avl_get(nm, al_nth(int64_t{2}, ctx));
      return (((!al_is_null(sh)) && al_is_int(al_tail(sh)) && (al_tail(sh) > int64_t{0})) ||
        ((!al_is_null(ah)) &&
          al_is_pair(al_tail(ah)) &&
          al_is_int(al_nth(int64_t{0}, al_tail(ah))) &&
          (al_nth(int64_t{0}, al_tail(ah)) > int64_t{0})));
    } else {
      return nullptr;
    }
  }
}

/// Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments.
[[nodiscard]] AlVal xa_ret_or_union_shape_p(auto p0) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(p0))),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_string_downcase(al_str(al_head(p0))), "or"),
                [&]() -> AlVal {
                  return al_and(
                    xa_asm_proper_list_p(p0),
                    [&]() -> AlVal {
                      return (xa_list_len(al_tail(p0)) >= int64_t{2});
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

/// Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
/// symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
/// application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
/// arguments are pushed in turn.
[[nodiscard]] AlVal xa_ret_or_type_args_loop(auto stk, auto ctx) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto a = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(a) || al_is_sym(a)) {
      return xa_ret_or_type_args_loop(rem, ctx);
    } else if (al_is_null(al_is_pair(a))) {
      return nullptr;
    } else if (al_is_null(al_is_sym(al_head(a)))) {
      return nullptr;
    } else if (al_truthy(xa_ret_or_union_shape_p(a))) {
      return xa_ret_or_type_args_loop(xa_ffi_push_any(al_tail(a), rem), ctx);
    } else if (al_truthy(xa_sym_type_quote_p(a))) {
      return xa_ret_or_type_args_loop(rem, ctx);
    } else if (al_truthy(xa_ret_pred_head_sym_p(al_head(a)))) {
      return nullptr;
    } else if (al_truthy(xa_ret_user_type_head_p(al_head(a), ctx)) ||
      al_truthy(xa_str_in(
        al_string_downcase(al_str(al_head(a))),
        "list",
        "vec",
        "pvec",
        "!vec",
        "map",
        "!map",
        "pair",
        "tuple",
        "fn",
        "?",
        "pid",
        "future",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "!i64-vec",
        "!f64-vec",
        "!f32-vec",
        "!i32-vec",
        "!u8-vec",
        "record",
        "!record"
      ))) {
      return xa_ret_or_type_args_loop(rem, ctx);
    } else {
      return nullptr;
    }
  }
}

/// Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
/// refinement head never swallows the element type of `-> (<container> (or ...))`.
[[nodiscard]] AlVal xa_ret_or_type_union_p(auto p0, auto ctx) {
  return al_and(
    xa_ret_or_union_shape_p(p0),
    [&]() -> AlVal {
      return xa_ret_or_type_args_loop(al_tail(p0), ctx);
    }
  );
}

/// Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
/// distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
/// `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
[[nodiscard]] AlVal xa_ret_pred_head_ctx_p(auto p0, auto ctx) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        xa_ret_pred_head_sym_p(al_head(p0)),
        [&]() -> AlVal {
          return al_is_null(xa_ret_or_type_union_p(p0, ctx));
        }
      );
    }
  );
}

/// Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations.
[[nodiscard]] AlVal xa_ret_pred_head_p(auto p0) {
  return xa_ret_pred_head_ctx_p(p0, nullptr);
}

/// Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
/// A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
/// always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
[[nodiscard]] AlVal xa_split_ret_refinement_tp(auto rawret, auto stbl, auto isstypes, auto tpset) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_asm_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret)))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_nth(int64_t{1}, rawret);
    const auto res_is_tp = ((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p("result", tpset)))));
    const auto ment_res = al_and(al_is_null(res_is_tp), [&]() -> AlVal { return xa_ret_mentions_result_p(p0); });
    if (al_is_null(al_is_pair(p0)) || al_truthy(xa_sym_type_quote_p(p0))) {
      return al_cons(rawret, nullptr);
    } else if (al_is_sym(t0)) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_truthy(xa_xif_lenvec_ret_p(rawret)) ||
        al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "record") ||
        al_equal(ts, "!record")) {
        return al_cons(rawret, nullptr);
      } else {
        const auto td = xa_lookup_tdecl_info(ts, stbl, isstypes);
        if ((!al_is_null(td)) && (al_nth(int64_t{1}, td) > int64_t{0})) {
          if (al_equal(al_nth(int64_t{1}, td), int64_t{1}) &&
            al_is_null(ment_res) &&
            al_truthy(xa_is_type_expr_loop(al_list(al_cons(p0, true)), stbl, isstypes, tpset, true, true))) {
            return al_cons(rawret, nullptr);
          } else if (al_truthy(ment_res)) {
            return al_cons(t0, p0);
          } else {
            return al_cons(rawret, nullptr);
          }
        } else if (al_equal(ts, "list") ||
          al_equal(ts, "vec") ||
          al_equal(ts, "pvec") ||
          al_equal(ts, "!vec") ||
          al_equal(ts, "future") ||
          al_equal(ts, "pid")) {
          if (al_truthy(ment_res) ||
            al_truthy(xa_ret_pred_head_ctx_p(p0, al_list(al_sym("tbl"), stbl, isstypes)))) {
            return al_cons(t0, p0);
          } else {
            return al_cons(rawret, nullptr);
          }
        } else {
          return al_cons(t0, p0);
        }
      }
    } else {
      return al_cons(t0, p0);
    }
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact.
[[nodiscard]] AlVal xa_split_ret_refinement_in(auto rawret, auto stbl, auto isstypes) {
  return xa_split_ret_refinement_tp(rawret, stbl, isstypes, nullptr);
}

/// Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
/// `jit`, `try`, `dyn`, `ffi`).
[[nodiscard]] AlVal xa_cap_name_valid_p(auto low) {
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

/// Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata.
[[nodiscard]] AlVal xa_fmt_cap_list_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cat(acc, ")");
  } else {
    const auto sep = (al_equal(al_len(acc), int64_t{1}) ? "" : " ");
    return xa_fmt_cap_list_loop(al_tail(xs), al_cat(acc, al_cat(sep, al_str(al_head(xs)))));
  }
}

/// Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`.
[[nodiscard]] AlVal xa_parse_one_cap_in(auto sym, auto effset) {
  if (al_is_null(al_is_sym(sym))) {
    throw std::runtime_error(al_str(al_cat("Unknown capability annotation: ", al_str(sym))));
  } else {
    const auto raw = al_str(sym);
    if ((al_len(raw) < int64_t{2}) || (!(al_equal(al_at_c<0>(raw), int64_t{33})))) {
      throw std::runtime_error(al_str(al_cat("Unknown capability annotation: ", raw)));
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      if (al_equal(low, "pure")) {
        throw std::runtime_error(al_str("Capability error: functions are pure by default; !pure is removed"));
      } else if (al_truthy(xa_cap_name_valid_p(low))) {
        return al_cons(al_sym("cap"), low);
      } else if ((!al_is_null(effset)) && al_truthy(xa_sb_has_p(low, effset))) {
        return al_cons(al_sym("evar"), low);
      } else {
        throw std::runtime_error(al_str(al_cat("Unknown capability annotation: ", raw)));
      }
    }
  }
}

/// Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`.
[[nodiscard]] AlVal xa_parse_cap_list_in(auto xs, auto effset, auto caps, auto evs) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(caps), al_reverse(evs));
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str("Unknown capability annotation: invalid capability list"));
  } else {
    const auto pr = xa_parse_one_cap_in(al_head(xs), effset);
    if (al_eq(al_head(pr), al_sym("evar"))) {
      return xa_parse_cap_list_in(al_tail(xs), effset, caps, al_cons(al_tail(pr), evs));
    } else {
      return xa_parse_cap_list_in(al_tail(xs), effset, al_cons(al_tail(pr), caps), evs);
    }
  }
}

/// Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`.
[[nodiscard]] AlVal xa_parse_fn_cap_spec_in(auto c0, auto effset) {
  if (al_is_sym(c0)) {
    const auto pr = xa_parse_one_cap_in(c0, effset);
    if (al_eq(al_head(pr), al_sym("evar"))) {
      return al_list(al_cons(nullptr, al_str(c0)), al_list(al_tail(pr)));
    } else {
      return al_list(al_cons(al_list(al_tail(pr)), al_str(c0)), nullptr);
    }
  } else if (al_is_pair(c0)) {
    const auto res = xa_parse_cap_list_in(c0, effset, nullptr, nullptr);
    const auto caps = al_nth(int64_t{0}, res);
    const auto evs = al_nth(int64_t{1}, res);
    if (al_is_null(caps) && al_is_null(evs)) {
      throw std::runtime_error(al_str("Unknown capability annotation: empty capability list"));
    } else {
      return al_list(al_cons(caps, xa_fmt_cap_list_loop(c0, "(")), evs);
    }
  } else {
    throw std::runtime_error(al_str("Unknown capability annotation: invalid capability spec"));
  }
}

/// Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body.
[[nodiscard]] AlVal xa_split_defun_contracts(auto body, auto reqs, auto enss, auto decs) {
  if (al_is_pair(body) && al_is_pair(al_tail(body))) {
    const auto form = al_head(body);
    if (al_is_pair(form) && al_is_sym(al_head(form))) {
      const auto hn = al_string_downcase(al_str(al_head(form)));
      if (al_equal(hn, "requires")) {
        return xa_split_defun_contracts(al_tail(body), xa_append_fast(reqs, al_tail(form)), enss, decs);
      } else if (al_equal(hn, "ensures")) {
        return xa_split_defun_contracts(al_tail(body), reqs, xa_append_fast(enss, al_tail(form)), decs);
      } else if (al_equal(hn, "decreases")) {
        return xa_split_defun_contracts(al_tail(body), reqs, enss, xa_append_fast(decs, al_tail(form)));
      } else {
        return al_list(reqs, enss, decs, body);
      }
    } else {
      return al_list(reqs, enss, decs, body);
    }
  } else {
    return al_list(reqs, enss, decs, body);
  }
}

/// Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure.
[[nodiscard]] AlVal xa_wrap_ensures_loop(auto revs, auto fname, auto acc) {
  if (al_is_null(revs)) {
    return acc;
  } else {
    const auto msg = al_cat("Contract violation: ensures in ", fname);
    const auto nacc = al_list(al_sym("if"), al_head(revs), acc, al_list(al_sym("__xa_contract_fail"), msg));
    return xa_wrap_ensures_loop(al_tail(revs), fname, nacc);
  }
}

/// Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`.
[[nodiscard]] AlVal xa_wrap_requires_loop(auto revs, auto fname, auto acc) {
  if (al_is_null(revs)) {
    return acc;
  } else {
    const auto msg = al_cat("Contract violation: requires in ", fname);
    const auto nacc = al_list(al_sym("if"), al_head(revs), acc, al_list(al_sym("__xa_contract_fail"), msg));
    return xa_wrap_requires_loop(al_tail(revs), fname, nacc);
  }
}

/// Wraps a function body in runtime non-negativity checks for `decreases` termination measures.
[[nodiscard]] AlVal xa_wrap_decreases_loop(auto revs, auto fname, auto acc) {
  if (al_is_null(revs)) {
    return acc;
  } else {
    const auto msg = al_cat("Contract violation: decreases < 0 in ", fname);
    const auto nacc = al_list(
      al_sym("if"),
      al_list(al_sym("__xa_contract_nonnegative"), al_head(revs), int64_t{0}),
      acc,
      al_list(al_sym("__xa_contract_fail"), msg)
    );
    return xa_wrap_decreases_loop(al_tail(revs), fname, nacc);
  }
}

/// Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks.
[[nodiscard]] AlVal xa_contract_result_names(auto n, auto idx, auto acc) {
  if (idx >= n) {
    return al_reverse(acc);
  } else {
    return xa_contract_result_names(
      n,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_if((idx == int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); }), acc)
    );
  }
}

/// Emits a persistent vector update through the builtin closure, never the FBIP updater.
/// The predicate and nonempty guard make the same-element update total on valid input.
/// A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
/// from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
[[nodiscard]] AlVal xa_cc_copy_vec(auto v, auto base) {
  if (al_equal(base, "strbuf")) {
    return al_list(
      al_sym("if"),
      al_list(al_sym("__xa_b_strbufp"), v),
      al_list(
        al_sym("__xa_b_strbuf-push-str!"),
        al_list(al_sym("__xa_b_strbuf-new"), int64_t{0}),
        al_list(al_sym("__xa_b_funcall"), al_sym("__xa_b_strbuf-to-str"), v)
      ),
      v
    );
  } else {
    const auto pred = al_sym(al_cat("__xa_b_", al_cat(base, "p")));
    const auto lenop = al_sym(al_cat("__xa_b_", al_cat(base, "-len")));
    const auto refop = al_sym(al_cat("__xa_b_", al_cat(base, "-ref")));
    const auto setop = al_sym(al_cat("__xa_b_", al_cat(base, "-set")));
    const auto idx = [&]() -> AlVal {
      if (al_equal(base, "vec")) {
        return al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_fx>"), al_list(lenop, v), int64_t{1}),
          int64_t{1},
          int64_t{0}
        );
      } else {
        return int64_t{0};
      }
    }();
    return al_list(
      al_sym("if"),
      al_list(
        al_sym("and"),
        al_list(pred, v),
        al_list(al_sym("__xa_b_fx>"), al_list(lenop, v), int64_t{0})
      ),
      al_list(al_sym("__xa_b_funcall"), setop, v, idx, al_list(refop, v, idx)),
      v
    );
  }
}

/// Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
/// deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
[[nodiscard]] AlVal xa_cc_copy_map(auto v) {
  const auto key = al_sym("__xa_cc_key");
  return al_list(
    al_sym("if"),
    al_list(al_sym("__xa_b_mapp"), v),
    al_list(
      al_sym("let"),
      al_list(al_list(key, al_list(al_sym("lambda"), nullptr, nullptr))),
      al_list(
        al_sym("__xa_b_map-del"),
        al_list(al_sym("__xa_b_funcall"), al_sym("__xa_b_map-put"), v, key, nullptr),
        key
      )
    ),
    v
  );
}

/// Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol.
[[nodiscard]] AlVal xa_cc_copy_tag_p(auto tag) {
  return (al_is_pair(tag) &&
    al_eq(al_head(tag), al_sym("cc-copy")) &&
    al_is_pair(al_tail(tag)) &&
    al_is_sym(al_nth(int64_t{1}, tag)));
}

/// Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
/// (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
/// reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
[[nodiscard]] AlVal xa_cc_borrow_read_p(auto e) {
  return (al_is_pair(e) &&
    al_eq(al_head(e), al_sym("__xa_uniq")) &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_nth(int64_t{1}, e)) &&
    al_is_pair(al_tail(al_tail(e))) &&
    al_is_sym(al_nth(int64_t{2}, e)) &&
    al_is_pair(al_tail(al_tail(al_tail(e)))) &&
    al_eq(al_nth(int64_t{3}, e), al_sym("cc-borrow")) &&
    al_is_null(al_tail(al_tail(al_tail(al_tail(e))))));
}

/// Unions two parameter-provenance string lists without duplicates.
[[nodiscard]] AlVal xa_cc_pset_union(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else if (al_truthy(xa_air_dual_str_mem_p(al_head(a), b))) {
    return xa_cc_pset_union(al_tail(a), b);
  } else {
    return xa_cc_pset_union(al_tail(a), al_cons(al_head(a), b));
  }
}

/// Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`.
[[nodiscard]] AlVal xa_cc_mut_init_env(auto params, auto pu, auto env) {
  if (al_is_null(params)) {
    return env;
  } else {
    const auto nm = al_str(al_head(params));
    const auto u = al_if(al_is_pair(pu), [&]() { return al_head(pu); }, [&]() { return nullptr; });
    const auto rpu = al_if(al_is_pair(pu), [&]() { return al_tail(pu); }, [&]() { return nullptr; });
    return xa_cc_mut_init_env(
      al_tail(params),
      rpu,
      xa_avl_put(
        nm,
        al_if(al_truthy(u), [&]() { return al_list(nm); }, [&]() { return nullptr; }),
        env
      )
    );
  }
}

/// Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`.
[[nodiscard]] AlVal xa_cc_mut_shadow_syms(auto syms, auto env) {
  if (al_is_null(syms)) {
    return env;
  } else {
    return xa_cc_mut_shadow_syms(al_tail(syms), xa_avl_put(al_str(al_head(syms)), nullptr, env));
  }
}

/// Marks parameter provenances for every argument passed to a callee's `!T` parameter slot.
[[nodiscard]] AlVal xa_cc_mut_mark_call(auto pvals, auto pu, auto mut) {
  if (al_is_null(pvals) || al_is_null(pu)) {
    return mut;
  } else {
    const auto mut1 = al_if(al_is_str(al_head(pu)), [&]() { return xa_str_list_to_avl(al_head(pvals), mut); }, [&]() { return mut; });
    return xa_cc_mut_mark_call(al_tail(pvals), al_tail(pu), mut1);
  }
}

/// Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance.
[[nodiscard]] AlVal xa_cc_mut_seq(auto forms, auto env, auto mut, auto kstk, auto state) {
  if (al_is_null(forms)) {
    return xa_cc_mut_cont(nullptr, mut, kstk, state);
  } else if (al_is_null(al_tail(forms))) {
    return xa_cc_mut_eval(al_head(forms), env, mut, kstk, state);
  } else {
    return xa_cc_mut_eval(
      al_head(forms),
      env,
      mut,
      al_cons(al_list(al_sym("seq"), al_tail(forms), env), kstk),
      state
    );
  }
}

/// Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`.
[[nodiscard]] AlVal xa_cc_mut_eval_let(auto bnds, auto body, auto oenv, auto cenv, auto mut, auto kstk, auto state) {
  if (al_is_null(bnds)) {
    return xa_cc_mut_seq(body, cenv, mut, kstk, state);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_pair(al_tail(b0)))) {
      return xa_cc_mut_eval_let(al_tail(bnds), body, oenv, cenv, mut, kstk, state);
    } else {
      return xa_cc_mut_eval(
        al_nth(int64_t{1}, b0),
        oenv,
        mut,
        al_cons(al_list(al_sym("let-bnd"), al_str(xa_mac_bnd_var(b0)), al_tail(bnds), body, oenv, cenv), kstk),
        state
      );
    }
  }
}

/// Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS.
[[nodiscard]] AlVal xa_cc_mut_eval_letstar(auto bnds, auto body, auto cenv, auto mut, auto kstk, auto state) {
  if (al_is_null(bnds)) {
    return xa_cc_mut_seq(body, cenv, mut, kstk, state);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) || al_is_null(al_is_pair(al_tail(b0)))) {
      return xa_cc_mut_eval_letstar(al_tail(bnds), body, cenv, mut, kstk, state);
    } else {
      return xa_cc_mut_eval(
        al_nth(int64_t{1}, b0),
        cenv,
        mut,
        al_cons(al_list(al_sym("letstar-bnd"), al_str(xa_mac_bnd_var(b0)), al_tail(bnds), body, cenv), kstk),
        state
      );
    }
  }
}

/// Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances.
[[nodiscard]] AlVal xa_cc_mut_eval_cond(auto cls, auto env, auto acc, auto mut, auto kstk, auto state) {
  if (al_is_null(cls)) {
    return xa_cc_mut_cont(acc, mut, kstk, state);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_cc_mut_eval_cond(al_tail(cls), env, acc, mut, kstk, state);
    } else {
      return xa_cc_mut_eval(
        al_head(cl),
        env,
        mut,
        al_cons(al_list(al_sym("cond-tst"), cl, al_tail(cls), env, acc), kstk),
        state
      );
    }
  }
}

/// Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances.
[[nodiscard]] AlVal xa_cc_mut_eval_case(auto cls, auto env, auto acc, auto mut, auto kstk, auto state) {
  if (al_is_null(cls)) {
    return xa_cc_mut_cont(acc, mut, kstk, state);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return xa_cc_mut_eval_case(al_tail(cls), env, acc, mut, kstk, state);
    } else {
      return xa_cc_mut_seq(
        al_tail(cl),
        env,
        mut,
        al_cons(al_list(al_sym("case-cl"), al_tail(cls), env, acc), kstk),
        state
      );
    }
  }
}

/// Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances.
[[nodiscard]] AlVal xa_cc_mut_eval_or(auto args, auto env, auto acc, auto mut, auto kstk, auto state) {
  if (al_is_null(args)) {
    return xa_cc_mut_cont(acc, mut, kstk, state);
  } else {
    return xa_cc_mut_eval(
      al_head(args),
      env,
      mut,
      al_cons(al_list(al_sym("or-arg"), al_tail(args), env, acc), kstk),
      state
    );
  }
}

/// Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
/// container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
[[nodiscard]] AlVal xa_cc_mut_finish_call(auto hn, auto pvals, auto env, auto mut, auto kstk, auto state) {
  const auto is_bi = xa_bi_alias_p(hn);
  const auto bhn = al_if(al_truthy(is_bi), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
  const auto funs = al_nth(int64_t{0}, state);
  if (al_is_null(is_bi) && (!(al_is_null(xa_sb_has_p(hn, env))))) {
    return xa_cc_mut_cont(nullptr, mut, kstk, state);
  } else {
    const auto frec = [&]() -> AlVal {
      if (al_truthy(is_bi)) {
        return nullptr;
      } else {
        const auto fh0 = xa_sb_get_val(hn, funs);
        if (al_is_null(fh0)) {
          return xa_sb_get_val(al_string_downcase(hn), funs);
        } else {
          return fh0;
        }
      }
    }();
    if (!al_is_null(frec)) {
      const auto utbl = al_nth(int64_t{1}, state);
      const auto uhit = xa_uq_utbl_get(hn, utbl);
      const auto pu = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(uhit)); });
      const auto mut1 = xa_cc_mut_mark_call(pvals, pu, mut);
      return xa_cc_mut_cont(nullptr, mut1, kstk, state);
    } else {
      const auto argc = xa_list_len(pvals);
      const auto tidx0 = xa_uq_upd_target_idx(bhn, argc);
      const auto tidx = al_if((tidx0 >= int64_t{0}), [&]() { return tidx0; }, [&]() { return xa_uq_ro_upd_idx(bhn, argc); });
      if (tidx >= int64_t{0}) {
        const auto tp = al_nth(tidx, pvals);
        return xa_cc_mut_cont(tp, xa_str_list_to_avl(tp, mut), kstk, state);
      } else if (al_equal(bhn, "send") && al_equal(xa_list_len(pvals), int64_t{2})) {
        return xa_cc_mut_cont(nullptr, xa_str_list_to_avl(al_nth(int64_t{1}, pvals), mut), kstk, state);
      } else {
        return xa_cc_mut_cont(nullptr, mut, kstk, state);
      }
    }
  }
}

/// Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot.
[[nodiscard]] AlVal xa_cc_mut_eval(auto expr, auto env, auto mut, auto kstk, auto state) {
  if (al_is_null(expr) || al_is_int(expr) || al_is_str(expr) || al_eq(expr, true)) {
    return xa_cc_mut_cont(nullptr, mut, kstk, state);
  } else if (al_is_sym(expr)) {
    return xa_cc_mut_cont(xa_sb_get_val(al_str(expr), env), mut, kstk, state);
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_cc_mut_cont(nullptr, mut, kstk, state);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_cc_mut_seq(expr, env, mut, al_cons(al_list(al_sym("discard-nil")), kstk), state);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "function")) {
        return xa_cc_mut_cont(nullptr, mut, kstk, state);
      } else if (al_equal(hn, "__xa_uniq")) {
        if (al_is_pair(al_tail(args))) {
          return xa_cc_mut_eval(al_nth(int64_t{1}, args), env, mut, kstk, state);
        } else {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        }
      } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "and")) {
        return xa_cc_mut_seq(args, env, mut, kstk, state);
      } else if (al_equal(hn, "or")) {
        return xa_cc_mut_eval_or(args, env, nullptr, mut, kstk, state);
      } else if (al_equal(hn, "let")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        } else {
          return xa_cc_mut_eval_let(al_head(args), al_tail(args), env, env, mut, kstk, state);
        }
      } else if (al_equal(hn, "let*")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        } else {
          return xa_cc_mut_eval_letstar(al_head(args), al_tail(args), env, mut, kstk, state);
        }
      } else if (al_equal(hn, "mv-let")) {
        if (al_is_null(al_is_pair(args)) ||
          al_is_null(al_is_pair(al_tail(args))) ||
          al_is_null(al_is_pair(al_tail(al_tail(args))))) {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        } else {
          return xa_cc_mut_eval(
            al_nth(int64_t{1}, args),
            env,
            mut,
            al_cons(al_list(al_sym("mvlet"), al_head(args), al_tail(al_tail(args)), env), kstk),
            state
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_null(al_is_pair(args))) {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        } else {
          const auto lh = xa_parse_lambda_hdr(args);
          const auto lenv = xa_cc_mut_shadow_syms(al_nth(int64_t{1}, lh), env);
          return xa_cc_mut_seq(
            al_nth(int64_t{4}, lh),
            lenv,
            mut,
            al_cons(al_list(al_sym("discard-nil")), kstk),
            state
          );
        }
      } else if (al_equal(hn, "__xa_while")) {
        return xa_cc_mut_seq(args, env, mut, al_cons(al_list(al_sym("discard-nil")), kstk), state);
      } else if (al_equal(hn, "__xa_setq")) {
        if (al_is_pair(al_tail(args))) {
          return xa_cc_mut_eval(al_nth(int64_t{1}, args), env, mut, kstk, state);
        } else {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        }
      } else if (al_equal(hn, "if")) {
        const auto argc = xa_list_len(args);
        if ((argc < int64_t{2}) || (argc > int64_t{3})) {
          return xa_cc_mut_seq(args, env, mut, al_cons(al_list(al_sym("discard-nil")), kstk), state);
        } else {
          return xa_cc_mut_eval(
            al_head(args),
            env,
            mut,
            al_cons(al_list(
              al_sym("if-thn"),
              al_nth(int64_t{1}, args),
              al_if(al_equal(argc, int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
              al_equal(argc, int64_t{3}),
              env
            ), kstk),
            state
          );
        }
      } else if (al_equal(hn, "cond")) {
        return xa_cc_mut_eval_cond(args, env, nullptr, mut, kstk, state);
      } else if (al_equal(hn, "case")) {
        if (al_is_null(al_is_pair(args))) {
          return xa_cc_mut_cont(nullptr, mut, kstk, state);
        } else {
          return xa_cc_mut_eval(
            al_head(args),
            env,
            mut,
            al_cons(al_list(al_sym("case-key"), al_tail(args), env), kstk),
            state
          );
        }
      } else if (al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "__xa_par_run") ||
        al_equal(hn, "__xa_future") ||
        al_equal(hn, "__xa_par_vec") ||
        al_equal(hn, "__xa_par_ref")) {
        return xa_cc_mut_seq(args, env, mut, al_cons(al_list(al_sym("discard-nil")), kstk), state);
      } else if (al_is_null(args)) {
        return xa_cc_mut_finish_call(hn, nullptr, env, mut, kstk, state);
      } else {
        return xa_cc_mut_eval(
          al_head(args),
          env,
          mut,
          al_cons(al_list(al_sym("call-arg"), hn, nullptr, al_tail(args), env), kstk),
          state
        );
      }
    }
  }
}

/// Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties.
[[nodiscard]] AlVal xa_cc_mut_cont(auto pval, auto mut, auto kstk, auto state) {
  if (al_is_null(kstk)) {
    return al_cons(pval, mut);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_eq(kind, al_sym("seq"))) {
      return xa_cc_mut_seq(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), mut, rem, state);
    } else if (al_eq(kind, al_sym("discard-nil"))) {
      return xa_cc_mut_cont(nullptr, mut, rem, state);
    } else if (al_eq(kind, al_sym("let-bnd"))) {
      const auto nenv = xa_avl_put(al_nth(int64_t{1}, fr), pval, al_nth(int64_t{5}, fr));
      return xa_cc_mut_eval_let(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        nenv,
        mut,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("letstar-bnd"))) {
      const auto nenv = xa_avl_put(al_nth(int64_t{1}, fr), pval, al_nth(int64_t{4}, fr));
      return xa_cc_mut_eval_letstar(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        nenv,
        mut,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("mvlet"))) {
      const auto nenv = xa_cc_mut_shadow_syms(al_nth(int64_t{1}, fr), al_nth(int64_t{3}, fr));
      return xa_cc_mut_seq(al_nth(int64_t{2}, fr), nenv, mut, rem, state);
    } else if (al_eq(kind, al_sym("if-thn"))) {
      return xa_cc_mut_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{4}, fr),
        mut,
        al_cons(al_list(
          al_sym("if-els"),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr)
        ), rem),
        state
      );
    } else if (al_eq(kind, al_sym("if-els"))) {
      if (al_truthy(al_nth(int64_t{2}, fr))) {
        return xa_cc_mut_eval(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{3}, fr),
          mut,
          al_cons(al_list(al_sym("if-done"), pval), rem),
          state
        );
      } else {
        return xa_cc_mut_cont(pval, mut, rem, state);
      }
    } else if (al_eq(kind, al_sym("if-done"))) {
      return xa_cc_mut_cont(xa_cc_pset_union(al_nth(int64_t{1}, fr), pval), mut, rem, state);
    } else if (al_eq(kind, al_sym("cond-tst"))) {
      const auto cl = al_nth(int64_t{1}, fr);
      if (al_is_pair(al_tail(cl))) {
        return xa_cc_mut_seq(
          al_tail(cl),
          al_nth(int64_t{3}, fr),
          mut,
          al_cons(al_list(
            al_sym("cond-arm"),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem),
          state
        );
      } else {
        return xa_cc_mut_eval_cond(
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          xa_cc_pset_union(al_nth(int64_t{4}, fr), pval),
          mut,
          rem,
          state
        );
      }
    } else if (al_eq(kind, al_sym("cond-arm"))) {
      return xa_cc_mut_eval_cond(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        xa_cc_pset_union(al_nth(int64_t{3}, fr), pval),
        mut,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("case-key"))) {
      return xa_cc_mut_eval_case(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        nullptr,
        mut,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("case-cl"))) {
      return xa_cc_mut_eval_case(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        xa_cc_pset_union(al_nth(int64_t{3}, fr), pval),
        mut,
        rem,
        state
      );
    } else if (al_eq(kind, al_sym("or-arg"))) {
      return xa_cc_mut_eval_or(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        xa_cc_pset_union(al_nth(int64_t{3}, fr), pval),
        mut,
        rem,
        state
      );
    } else {
      const auto ndone = al_cons(pval, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      const auto env = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_cc_mut_finish_call(al_nth(int64_t{1}, fr), al_reverse(ndone), env, mut, rem, state);
      } else {
        return xa_cc_mut_eval(
          al_head(todo),
          env,
          mut,
          al_cons(al_list(al_sym("call-arg"), al_nth(int64_t{1}, fr), ndone, al_tail(todo), env), rem),
          state
        );
      }
    }
  }
}

/// Checks whether any unique parameter appearing free in `ensures` was consumed in the body.
[[nodiscard]] AlVal xa_cc_any_consumed_free_p(auto params, auto pu, auto dead, auto free, auto uid) {
  if (al_is_null(params) || al_is_null(pu)) {
    return nullptr;
  } else if (al_truthy(al_head(pu)) &&
    al_truthy(xa_uq_dead_has_p(uid, dead)) &&
    al_truthy(xa_sb_has_p(al_str(al_head(params)), free))) {
    return true;
  } else {
    return xa_cc_any_consumed_free_p(
      al_tail(params),
      al_tail(pu),
      dead,
      free,
      al_fx_add(uid, int64_t{1})
    );
  }
}

/// Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
/// Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
[[nodiscard]] AlVal xa_cc_copy_bind(auto p, auto base, auto copy_p) {
  const auto v = al_sym("__xa_cc_input");
  const auto borrow = al_list(al_sym("__xa_uniq"), nullptr, p, al_sym("cc-borrow"));
  const auto input = [&]() -> AlVal {
    if (al_truthy(copy_p)) {
      return al_list(
        al_sym("let"),
        al_list(al_list(v, borrow)),
        al_if(al_equal(base, "map"), [&]() { return xa_cc_copy_map(v); }, [&]() { return xa_cc_copy_vec(v, base); })
      );
    } else {
      return borrow;
    }
  }();
  return al_list(p, al_list(al_sym("__xa_uniq"), base, input, al_list(al_sym("cc-copy"), p)));
}

/// Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
/// handle or any HAMT nodes the body retained from it.
[[nodiscard]] AlVal xa_cc_shared_binds(auto copies, auto acc) {
  if (al_is_null(copies)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(al_head(copies));
    return xa_cc_shared_binds(
      al_tail(copies),
      al_cons(al_list(p, al_list(al_sym("__xa_uniq"), nullptr, p, al_sym("cc-borrow"))), acc)
    );
  }
}

/// Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
/// Postconditions still see the entry value and run after the body, in their original order.
[[nodiscard]] AlVal xa_cc_copy_binds_loop(auto params, auto pu, auto dead, auto val, auto free, auto mut, auto uid, auto acc) {
  if (al_is_null(params) || al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    const auto base = al_head(pu);
    const auto ps = al_str(p);
    const auto consumed = xa_uq_dead_has_p(uid, dead);
    const auto returned = (al_is_pair(val) &&
      al_eq(al_head(val), al_sym("uvar")) &&
      al_equal(uid, al_nth(int64_t{2}, val)));
    const auto copy_p = (!(al_is_null(xa_sb_has_p(ps, mut))));
    const auto next = [&]() -> AlVal {
      if (al_truthy(base) &&
        (al_truthy(consumed) || al_truthy(returned)) &&
        al_truthy(xa_sb_has_p(ps, free))) {
        return al_cons(xa_cc_copy_bind(p, base, copy_p), acc);
      } else {
        return acc;
      }
    }();
    return xa_cc_copy_binds_loop(
      al_tail(params),
      al_tail(pu),
      dead,
      val,
      free,
      mut,
      al_fx_add(uid, int64_t{1}),
      next
    );
  }
}

/// Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
/// potential in-place mutations in the body.
[[nodiscard]] AlVal xa_cc_copy_binds(auto fname, auto params, auto pu0, auto enss, auto body, auto results, auto state) {
  const auto pu = xa_bor_uniq_only(pu0);
  return xa_cc_copy_binds_u(fname, params, pu, enss, body, results, state);
}

/// Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
/// callee, so a postcondition reading it needs no pre-state copy.
[[nodiscard]] AlVal xa_cc_copy_binds_u(auto fname, auto params, auto pu, auto enss, auto body, auto results, auto state) {
  if (al_is_null(pu)) {
    return nullptr;
  } else {
    const auto pset = xa_o2_uniq_param_names(params, pu, nullptr);
    const auto bnd = xa_sym_set_add_list(results, nullptr);
    const auto free = al_head(xa_free_vars_loop(xa_push_exprs_with(bnd, nullptr, enss), pset, nullptr, nullptr));
    if (al_is_null(xa_cc_any_free_p(params, pu, free))) {
      return nullptr;
    } else {
      const auto bp = xa_uq_bind_params(params, pu, nullptr, int64_t{1});
      const auto env = al_list(al_head(bp), int64_t{0}, int64_t{0}, int64_t{0});
      const auto r = xa_uq_eval_seq(
        body,
        env,
        al_cons(nullptr, nullptr),
        al_tail(bp),
        nullptr,
        al_list(
          al_nth(int64_t{0}, state),
          al_nth(int64_t{1}, state),
          al_nth(int64_t{2}, state),
          fname,
          al_nth(int64_t{3}, state)
        )
      );
      const auto dead = al_nth(int64_t{1}, r);
      const auto mut = al_if(al_truthy(xa_cc_any_consumed_free_p(params, pu, dead, free, int64_t{1})), [&]() { return al_tail(xa_cc_mut_seq(body, xa_cc_mut_init_env(params, pu, nullptr), nullptr, nullptr, state)); }, [&]() { return nullptr; });
      return xa_cc_copy_binds_loop(params, pu, dead, al_head(r), free, mut, int64_t{1}, nullptr);
    }
  }
}

/// Skip the ownership walk when no unique parameter appears free in a postcondition.
[[nodiscard]] AlVal xa_cc_any_free_p(auto params, auto pu, auto free) {
  if (al_is_null(params) || al_is_null(pu)) {
    return nullptr;
  } else if (al_truthy(al_head(pu)) && al_truthy(xa_sb_has_p(al_str(al_head(params)), free))) {
    return true;
  } else {
    return xa_cc_any_free_p(al_tail(params), al_tail(pu), free);
  }
}

/// Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses.
[[nodiscard]] AlVal xa_wrap_contracts_mv_uq(auto fname, auto reqs, auto enss, auto decs, auto body, auto retcnt, auto copies, auto runiq) {
  const auto body1 = [&]() -> AlVal {
    if (al_is_null(enss)) {
      return body;
    } else {
      const auto bexpr0 = al_if(al_is_null(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("let"), al_cons(nullptr, body)); });
      const auto ncap = al_if((retcnt > int64_t{8}), [&]() { return int64_t{8}; }, [&]() { return retcnt; });
      const auto results = al_if((ncap <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_contract_result_names(ncap, int64_t{0}, nullptr); });
      const auto input = al_if(al_is_null(copies), [&]() { return bexpr0; }, [&]() { return al_list(al_sym("let"), copies, bexpr0); });
      const auto bexpr = al_if(((ncap <= int64_t{1}) && (!al_is_null(runiq))), [&]() { return al_list(al_sym("__xa_uniq"), runiq, input); }, [&]() { return input; });
      const auto ret_expr = al_if((ncap <= int64_t{1}), [&]() { return al_sym("result"); }, [&]() { return al_cons(al_sym("values"), results); });
      const auto checks0 = xa_wrap_ensures_loop(al_reverse(enss), fname, ret_expr);
      const auto checks = al_if(al_is_null(copies), [&]() { return checks0; }, [&]() { return al_list(al_sym("let"), xa_cc_shared_binds(copies, nullptr), checks0); });
      if (ncap <= int64_t{1}) {
        return al_list(al_list(al_sym("let"), al_list(al_list(al_sym("result"), bexpr)), checks));
      } else {
        return al_list(al_list(al_sym("mv-let"), results, bexpr, checks));
      }
    }
  }();
  const auto body2 = [&]() -> AlVal {
    if (al_is_null(decs)) {
      return body1;
    } else {
      const auto inner1 = al_if(al_is_null(al_tail(body1)), [&]() { return al_head(body1); }, [&]() { return al_cons(al_sym("let"), al_cons(nullptr, body1)); });
      return al_list(xa_wrap_decreases_loop(al_reverse(decs), fname, inner1));
    }
  }();
  if (al_is_null(reqs)) {
    return body2;
  } else {
    const auto inner2 = al_if(al_is_null(al_tail(body2)), [&]() { return al_head(body2); }, [&]() { return al_cons(al_sym("let"), al_cons(nullptr, body2)); });
    return al_list(xa_wrap_requires_loop(al_reverse(reqs), fname, inner2));
  }
}

/// Checks whether any typed parameter default expression contains macro/sugar forms needing expansion.
[[nodiscard]] AlVal xa_mac_params_need_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
      if (al_truthy(xa_mac_has_match_loop(al_list(al_nth(int64_t{2}, p))))) {
        return true;
      } else {
        return xa_mac_params_need_p(al_tail(ps));
      }
    } else {
      return xa_mac_params_need_p(al_tail(ps));
    }
  }
}

/// Checks whether a compound return-type or refinement expression contains sugar forms needing expansion.
[[nodiscard]] AlVal xa_mac_ret_needs_p(auto hasret, auto rawret) {
  if (al_is_null(hasret)) {
    return nullptr;
  } else if (al_is_pair(rawret)) {
    return xa_mac_has_match_loop(al_list(rawret));
  } else {
    return nullptr;
  }
}

/// Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
/// `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
/// module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
[[nodiscard]] AlVal xa_mac_top_needs_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defstruct") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_mod_top")) {
        return true;
      } else if (al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_newtype_meta")) {
        return xa_mac_top_needs_p(al_tail(forms));
      } else if (al_equal(hn, "defun") || al_equal(hn, "defun-local")) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        if (al_is_pair(al_nth(int64_t{1}, f)) ||
          al_truthy(xa_mac_has_match_loop(al_nth(int64_t{4}, sig))) ||
          al_truthy(al_nth(int64_t{2}, sig)) ||
          al_truthy(xa_mac_params_need_p(al_nth(int64_t{2}, f))) ||
          al_truthy(xa_mac_ret_needs_p(al_head(sig), al_nth(int64_t{1}, sig))) ||
          al_truthy(xa_ref_needs_p(al_list(f)))) {
          return true;
        } else {
          return xa_mac_top_needs_p(al_tail(forms));
        }
      } else if (al_truthy(xa_mac_has_match_loop(al_list(f)))) {
        return true;
      } else if (al_truthy(xa_ref_needs_p(al_list(f)))) {
        return true;
      } else {
        return xa_mac_top_needs_p(al_tail(forms));
      }
    } else if (al_truthy(xa_mac_has_match_loop(al_list(f)))) {
      return true;
    } else {
      return xa_mac_top_needs_p(al_tail(forms));
    }
  }
}

/// Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification.
[[nodiscard]] AlVal xa_mac_field_name(auto spec) {
  if (al_is_pair(spec)) {
    return al_head(spec);
  } else {
    return spec;
  }
}

/// Extracts and normalizes a field's optional type annotation within the active type and generic scope.
[[nodiscard]] AlVal xa_mac_field_type_in(auto spec, auto stbl, auto tpset) {
  if (al_is_pair(spec) && al_is_pair(al_tail(spec))) {
    [[maybe_unused]] const auto _vchk = xa_chk_not_values_type(al_nth(int64_t{1}, spec));
    return xa_norm_type_in(al_nth(int64_t{1}, spec), stbl, nullptr, tpset, nullptr);
  } else {
    return int64_t{0};
  }
}

/// Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type.
[[nodiscard]] AlVal xa_chk_not_values_type(auto rawt) {
  if (al_is_pair(rawt) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(al_string_downcase(al_str(al_head(rawt))), "values")) {
    throw std::runtime_error(al_str(al_cat("Type error: (values ...) is only allowed as a return type, got ", al_format_sexp(rawt))));
  } else {
    return true;
  }
}

/// Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
/// `(defstruct S (x y))`.
[[nodiscard]] AlVal xa_mac_field_texpr_p_in(auto texpr, auto stbl, auto tpset) {
  if (al_truthy(xa_is_type_expr_loop(
    al_list(al_cons(texpr, nullptr)),
    stbl,
    nullptr,
    tpset,
    nullptr,
    true
  ))) {
    return true;
  } else if (al_is_pair(texpr) && al_truthy(xa_asm_proper_list_p(texpr)) && al_is_sym(al_head(texpr))) {
    return true;
  } else if (al_is_sym(texpr)) {
    const auto nm = al_string_downcase(al_str(texpr));
    if (al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) {
      return true;
    } else if (!al_is_null(stbl)) {
      return ((!(al_is_null(xa_sb_has_p(nm, stbl)))) ||
        (!(al_is_null(xa_sb_has_p(al_cat("__data_type:", nm), stbl)))) ||
        (!(al_is_null(xa_sb_has_p(al_cat("__typ_decl:", nm), stbl)))));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax.
[[nodiscard]] AlVal xa_mac_struct_fields_in_with(auto form, auto stbl, auto tpset) {
  const auto r2 = al_tail(al_tail(form));
  if (al_is_null(r2)) {
    return nullptr;
  } else {
    const auto f0 = al_head(r2);
    if (al_is_null(al_tail(r2))) {
      if (al_is_null(f0)) {
        return nullptr;
      } else if (al_is_pair(f0)) {
        if (al_is_sym(al_head(f0)) &&
          al_is_pair(al_tail(f0)) &&
          al_truthy(xa_ref_field_tail_ok_p(al_tail(al_tail(f0)))) &&
          al_truthy(xa_mac_field_texpr_p_in(al_nth(int64_t{1}, f0), stbl, tpset))) {
          return r2;
        } else {
          return f0;
        }
      } else {
        return r2;
      }
    } else {
      return r2;
    }
  }
}

/// Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag.
[[nodiscard]] AlVal xa_data_str_hash(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_data_str_hash(
      s,
      (i + int64_t{1}),
      n,
      al_mod(((acc * int64_t{31}) + al_at(s, i)), int64_t{100000})
    );
  }
}

/// Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000.
[[nodiscard]] AlVal xa_data_alloc_base_loop(auto h, auto cnt, auto stbl) {
  if (cnt >= int64_t{100000}) {
    throw std::runtime_error(al_str("Data error: exhausted ADT tag space"));
  } else {
    const auto base = (int64_t{1000} + (h * int64_t{64}));
    if (al_is_null(xa_sb_has_p(al_cat("__data_base:", al_str(base)), stbl))) {
      return base;
    } else {
      return xa_data_alloc_base_loop(
        al_mod((h + int64_t{1}), int64_t{100000}),
        (cnt + int64_t{1}),
        stbl
      );
    }
  }
}

/// Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
/// the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
/// another type already holds that base in this unit.
[[nodiscard]] AlVal xa_data_alloc_base_tag(auto tname, auto stbl) {
  const auto low = al_string_downcase(tname);
  const auto pin = xa_avl_get(al_cat("__data_base_pin:", low), stbl);
  if (al_is_null(pin)) {
    return xa_data_alloc_base_loop(
      xa_data_str_hash(low, int64_t{0}, al_len(low), int64_t{7}),
      int64_t{0},
      stbl
    );
  } else {
    const auto owner = xa_avl_get(al_cat("__data_base:", al_str(al_tail(pin))), stbl);
    if (al_is_null(owner)) {
      return al_tail(pin);
    } else {
      throw std::runtime_error(al_str(al_cat("Data error: pinned ADT tag base ", al_cat(al_str(al_tail(pin)), al_cat(" of ", al_cat(low, al_cat(" is taken by ", al_tail(owner))))))));
    }
  }
}

/// Collects and validates normalized field types for a struct or ADT variant.
[[nodiscard]] AlVal xa_mac_struct_ftypes_in(auto fields, auto stbl, auto tpset, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_mac_struct_ftypes_in(
      al_tail(fields),
      stbl,
      tpset,
      al_cons(xa_mac_field_type_in(al_head(fields), stbl, tpset), acc)
    );
  }
}

/// Collects raw surface field type expressions for generic instantiation and static typechecking.
[[nodiscard]] AlVal xa_mac_struct_rawftypes(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(fields);
    const auto rt = al_if((al_is_pair(sp) && al_is_pair(al_tail(sp))), [&]() { return al_nth(int64_t{1}, sp); }, [&]() { return int64_t{0}; });
    return xa_mac_struct_rawftypes(al_tail(fields), al_cons(rt, acc));
  }
}

/// Validates that every struct/variant field spec is either a bare symbol or a 2-element
/// proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
[[nodiscard]] AlVal xa_mac_validate_fields(auto fields, auto pfx, auto ctx, auto seen) {
  if (al_is_null(fields)) {
    return true;
  } else if (!al_is_pair(fields)) {
    throw std::runtime_error(al_str(al_cat(pfx, al_cat(": malformed field list in ", ctx))));
  } else {
    const auto sp = al_head(fields);
    if (!(al_is_sym(sp) ||
      (al_is_pair(sp) &&
        al_is_sym(al_head(sp)) &&
        al_is_pair(al_tail(sp)) &&
        al_truthy(xa_ref_field_tail_ok_p(al_tail(al_tail(sp))))))) {
      throw std::runtime_error(al_str(al_cat(pfx, al_cat(": invalid field specification in ", ctx))));
    } else {
      const auto fnm = al_string_downcase(al_str(al_if(al_is_pair(sp), [&]() { return al_head(sp); }, [&]() { return sp; })));
      [[maybe_unused]] const auto _b = al_if(al_is_pair(sp), [&]() { return xa_bor_chk_not_here(al_nth(int64_t{1}, sp)); }, [&]() { return true; });
      if (!(al_is_null(xa_sb_has_p(fnm, seen)))) {
        throw std::runtime_error(al_str(al_cat(pfx, al_cat(": duplicate field name ", al_cat(fnm, al_cat(" in ", ctx))))));
      } else {
        return xa_mac_validate_fields(al_tail(fields), pfx, ctx, xa_sb_put(fnm, true, seen));
      }
    }
  }
}

/// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
/// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
[[nodiscard]] AlVal xa_mac_promotable_builtin_p(auto s) {
  return al_and(
    al_or(xa_builtin_type_name_p(s), [&]() -> AlVal { return xa_numeric_type_name_p(s); }),
    [&]() -> AlVal {
      return al_is_null(xa_str_in(
        s,
        "type",
        "module",
        "import",
        "struct",
        "data",
        "values",
        "_",
        "t",
        "nil",
        "?",
        "tuple",
        "or",
        "record",
        "dyn"
      ));
    }
  );
}

/// Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
/// (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
/// type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
/// `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
/// NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
/// ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
/// (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
/// parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
/// field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
[[nodiscard]] AlVal xa_mac_rewrite_fields_type_promote(auto fields, auto stbl, auto tpset, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xa_rev_prepend(acc, fields);
  } else {
    const auto sp = al_head(fields);
    const auto bare = (al_is_sym(sp) && (!al_is_null(sp)) && (!(al_eq(sp, true))));
    if (al_is_null(bare)) {
      return xa_mac_rewrite_fields_type_promote(al_tail(fields), stbl, tpset, al_cons(sp, acc));
    } else {
      const auto fnm = al_string_downcase(al_str(sp));
      const auto td = xa_avl_get(al_cat("__typ_decl:", fnm), stbl);
      const auto nt = al_if(al_is_null(td), [&]() { return xa_avl_get(al_cat(" ?ntmeta:", fnm), stbl); }, [&]() { return nullptr; });
      const auto prom = [&]() -> AlVal {
        if (!al_is_null(td)) {
          return al_equal(al_nth(int64_t{1}, al_tail(td)), int64_t{0});
        } else if (!al_is_null(nt)) {
          return al_equal(al_nth(int64_t{1}, al_tail(nt)), int64_t{0});
        } else if ((!(al_is_null(xa_sb_has_p(fnm, tpset)))) &&
          (al_len(fnm) > int64_t{0}) &&
          (!(al_equal(al_at_c<0>(fnm), int64_t{33})))) {
          return true;
        } else {
          return xa_mac_promotable_builtin_p(fnm);
        }
      }();
      return xa_mac_rewrite_fields_type_promote(
        al_tail(fields),
        stbl,
        tpset,
        al_cons(al_if(al_truthy(prom), [&]() { return al_list(al_sym(fnm), sp); }, [&]() { return sp; }), acc)
      );
    }
  }
}

/// Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata.
[[nodiscard]] AlVal xa_mac_data_build_vmeta_in(auto tname, auto vars, auto base, auto idx, auto acc, auto racc, auto stbl, auto tpset) {
  if (al_is_null(vars)) {
    return al_cons(al_reverse(acc), al_reverse(racc));
  } else if (!al_is_pair(vars)) {
    throw std::runtime_error(al_str(al_cat("Data error: malformed data declaration in ", tname)));
  } else if (idx >= int64_t{64}) {
    throw std::runtime_error(al_str(al_cat("Data error: too many variants (max 64) in ", tname)));
  } else {
    const auto v = al_head(vars);
    if (!(al_is_sym(v) ||
      (al_is_pair(v) && al_truthy(xa_asm_proper_list_p(v)) && al_is_sym(al_head(v))))) {
      throw std::runtime_error(al_str(al_cat("Data error: invalid variant spec in ", tname)));
    } else {
      const auto vname = al_if(al_is_sym(v), [&]() { return al_string_downcase(al_str(v)); }, [&]() { return al_string_downcase(al_str(al_head(v))); });
      if (al_truthy(xa_str_in(vname, "nil", "t", "_", "record", ":"))) {
        throw std::runtime_error(al_str(al_cat("Data error: reserved variant name ", vname)));
      } else {
        const auto fspecs0 = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
        const auto fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, nullptr);
        [[maybe_unused]] const auto _fchk = xa_mac_validate_fields(fspecs, "Data error", al_cat(tname, al_cat("/", vname)), nullptr);
        const auto fnames = xa_mac_struct_fnames(fspecs, nullptr);
        const auto ftypes = xa_mac_struct_ftypes_in(fspecs, stbl, tpset, nullptr);
        const auto rawftypes = xa_mac_struct_rawftypes(fspecs, nullptr);
        const auto entry = al_list(vname, (base + idx), fnames, ftypes);
        return xa_mac_data_build_vmeta_in(
          tname,
          al_tail(vars),
          base,
          (idx + int64_t{1}),
          al_cons(entry, acc),
          al_cons(al_cons(vname, rawftypes), racc),
          stbl,
          tpset
        );
      }
    }
  }
}

/// Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names.
[[nodiscard]] AlVal xa_mac_data_put_vars(auto vmeta, auto tname, auto base, auto allv, auto stbl) {
  if (al_is_null(vmeta)) {
    return stbl;
  } else {
    const auto ent = al_head(vmeta);
    const auto vname = al_head(ent);
    const auto vkey = al_cat("__data_var:", vname);
    if (!(al_is_null(xa_sb_has_p(vkey, stbl)))) {
      throw std::runtime_error(al_str(al_cat("Data error: duplicate variant name ", vname)));
    } else {
      const auto tagk = al_nth(int64_t{1}, ent);
      const auto fnames = al_nth(int64_t{2}, ent);
      const auto ftypes = al_nth(int64_t{3}, ent);
      const auto vrec = al_list(tname, base, tagk, fnames, ftypes, allv);
      return xa_mac_data_put_vars(al_tail(vmeta), tname, base, allv, xa_avl_put(vkey, vrec, stbl));
    }
  }
}

/// Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
/// would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
[[nodiscard]] AlVal xa_chk_user_type_name(auto nm, auto pfx) {
  if (al_equal(al_len(nm), int64_t{0}) ||
    al_equal(al_at_c<0>(nm), int64_t{33}) ||
    al_truthy(xa_builtin_type_name_p(nm))) {
    throw std::runtime_error(al_str(al_cat(pfx, al_cat(": cannot redefine builtin type ", nm))));
  } else {
    [[maybe_unused]] const auto _b = xa_bor_chk_type_name(nm);
    return xa_rec_chk_decl_name(nm);
  }
}

/// Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed.
[[nodiscard]] AlVal xa_mac_shad_bi_p(auto nm) {
  return xa_str_in(
    nm,
    "vec",
    "vecp",
    "vec-len",
    "vec-ref",
    "vec-set",
    "eq",
    "fx=",
    "numberp",
    ">=",
    "<",
    "error"
  );
}

/// Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias.
[[nodiscard]] AlVal xa_mac_mark_shad_bi(auto nm, auto stbl) {
  if ((!al_is_null(nm)) && al_truthy(xa_mac_shad_bi_p(nm))) {
    return xa_avl_put(al_cat("__shad_bi:", nm), true, stbl);
  } else {
    return stbl;
  }
}

/// Records accessor and updater names that can shadow builtins in generated helpers.
[[nodiscard]] AlVal xa_mac_mark_field_shad(auto owner, auto fields, auto isstruct, auto stbl) {
  if (al_is_null(al_is_pair(fields))) {
    return stbl;
  } else {
    const auto field = xa_mac_field_name(al_head(fields));
    const auto name = al_if(al_is_sym(field), [&]() { return al_string_downcase(al_str(field)); }, [&]() { return nullptr; });
    const auto s1 = al_if(al_is_null(name), [&]() { return stbl; }, [&]() { return xa_mac_mark_shad_bi(al_cat(owner, al_cat("-", name)), stbl); });
    const auto s2 = al_if((al_truthy(isstruct) && al_truthy(name)), [&]() { return xa_mac_mark_shad_bi(al_cat(owner, al_cat("-with-", name)), s1); }, [&]() { return s1; });
    return xa_mac_mark_field_shad(owner, al_tail(fields), isstruct, s2);
  }
}

/// Records variant constructor, predicate and accessor names that shadow generated helper builtins.
[[nodiscard]] AlVal xa_mac_mark_data_shad(auto vars, auto stbl) {
  if (al_is_null(al_is_pair(vars))) {
    return stbl;
  } else {
    const auto v = al_head(vars);
    const auto vs = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return al_string_downcase(al_str(v));
      } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
        return al_string_downcase(al_str(al_head(v)));
      } else {
        return nullptr;
      }
    }();
    const auto s1 = xa_mac_mark_shad_bi(vs, stbl);
    const auto s2 = al_if(al_is_null(vs), [&]() { return s1; }, [&]() { return xa_mac_mark_shad_bi(al_cat(vs, "-p"), s1); });
    const auto s3 = al_if((al_truthy(vs) && al_is_pair(v)), [&]() { return xa_mac_mark_field_shad(vs, al_tail(v), nullptr, s2); }, [&]() { return s2; });
    return xa_mac_mark_data_shad(al_tail(vars), s3);
  }
}

/// Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`.
[[nodiscard]] AlVal xa_mac_bi_sym(auto nm, auto stbl) {
  if (!(al_is_null(xa_sb_has_p(al_cat("__shad_bi:", nm), stbl)))) {
    return al_sym(al_cat("__xa_b_", nm));
  } else {
    return al_sym(nm);
  }
}

/// Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
/// mutual recursion.
[[nodiscard]] AlVal xa_mac_collect_hdrs(auto forms, auto stbl, auto alltp) {
  if (al_is_null(forms)) {
    return xa_avl_put("__all_tparams", alltp, stbl);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_str(al_head(f));
      if (al_equal(hn, "defstruct") || al_equal(hn, "struct")) {
        if (al_is_null(al_is_pair(al_tail(f)))) {
          throw std::runtime_error(al_str("Struct error: expected struct name"));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
          const auto nstr = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _bchk = xa_chk_user_type_name(nstr, "Struct error");
          [[maybe_unused]] const auto _dupchk = [&]() -> AlVal {
            if (!(al_is_null(xa_sb_has_p(al_cat("__data_type:", nstr), stbl)))) {
              throw std::runtime_error(al_str(al_cat("Struct error: type ", al_cat(nstr, " conflicts with existing data type"))));
            } else if (!(al_is_null(xa_sb_has_p(al_cat("__typ_decl:", nstr), stbl)))) {
              throw std::runtime_error(al_str(al_cat("Struct error: duplicate struct type ", nstr)));
            } else {
              return true;
            }
          }();
          const auto ntparams = al_nth(int64_t{1}, hinfo);
          const auto tparams = al_nth(int64_t{2}, hinfo);
          const auto st1 = xa_avl_put(al_cat("__typ_decl:", nstr), al_list(nullptr, ntparams, tparams), stbl);
          return xa_mac_collect_hdrs(al_tail(forms), st1, xa_str_list_to_avl(tparams, alltp));
        }
      } else if (al_equal(hn, "data")) {
        if (al_is_null(al_is_pair(al_tail(f)))) {
          throw std::runtime_error(al_str("Data error: expected type name"));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
          const auto tname = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _bchk = xa_chk_user_type_name(tname, "Data error");
          const auto ntparams = al_nth(int64_t{1}, hinfo);
          const auto tparams = al_nth(int64_t{2}, hinfo);
          if (!(al_is_null(xa_sb_has_p(al_cat("__data_type:", tname), stbl)))) {
            throw std::runtime_error(al_str(al_cat("Data error: duplicate data type ", tname)));
          } else if (!(al_is_null(xa_sb_has_p(al_cat("__typ_decl:", tname), stbl)))) {
            throw std::runtime_error(al_str(al_cat("Data error: type ", al_cat(tname, " conflicts with existing struct type"))));
          } else {
            const auto base = xa_data_alloc_base_tag(tname, stbl);
            const auto st0 = xa_avl_put(al_cat("__data_base:", al_str(base)), tname, stbl);
            const auto st1 = xa_avl_put(
              al_cat("__data_type:", tname),
              al_list(tname, base, nullptr, ntparams, tparams, nullptr),
              st0
            );
            const auto st2 = xa_avl_put(al_cat("__typ_decl:", tname), al_list(true, ntparams, tparams), st1);
            const auto st3 = xa_mac_mark_data_shad(al_tail(al_tail(f)), st2);
            return xa_mac_collect_hdrs(al_tail(forms), st3, xa_str_list_to_avl(tparams, alltp));
          }
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local")) {
        const auto fnm = al_if(al_is_pair(al_tail(f)), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
        const auto st1 = al_if(al_is_null(fnm), [&]() { return stbl; }, [&]() { return xa_mac_mark_shad_bi(al_string_downcase(al_str(fnm)), stbl); });
        return xa_mac_collect_hdrs(al_tail(forms), st1, alltp);
      } else if (al_equal(hn, "__xa_struct_meta")) {
        const auto nstr = al_nth(int64_t{1}, f);
        const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
        const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
        const auto st1 = xa_avl_put(al_cat("__typ_decl:", nstr), al_list(nullptr, ntparams, tparams), stbl);
        return xa_mac_collect_hdrs(al_tail(forms), st1, xa_str_list_to_avl(tparams, alltp));
      } else if (al_equal(hn, "__xa_newtype_meta") && al_truthy(xa_nt_meta_form_p(f))) {
        const auto st1 = xa_avl_put(
          al_cat("__typ_decl:", al_nth(int64_t{1}, f)),
          al_list(nullptr, al_nth(int64_t{2}, f), al_nth(int64_t{3}, f)),
          stbl
        );
        return xa_mac_collect_hdrs(
          al_tail(forms),
          st1,
          xa_str_list_to_avl(xa_nt_plain_tps(al_nth(int64_t{3}, f), nullptr), alltp)
        );
      } else if (al_equal(hn, "__xa_data_meta")) {
        const auto tname = al_nth(int64_t{1}, f);
        const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
        const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
        const auto st1 = xa_avl_put(al_cat("__typ_decl:", tname), al_list(true, ntparams, tparams), stbl);
        return xa_mac_collect_hdrs(al_tail(forms), st1, xa_str_list_to_avl(tparams, alltp));
      } else {
        return xa_mac_collect_hdrs(al_tail(forms), stbl, alltp);
      }
    } else {
      return xa_mac_collect_hdrs(al_tail(forms), stbl, alltp);
    }
  }
}

/// Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table.
[[nodiscard]] AlVal xa_mac_collect_bodies(auto forms, auto stbl) {
  if (al_is_null(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_str(al_head(f));
      if (al_truthy(xa_nt_carrier_p(f))) {
        return xa_mac_collect_bodies(al_tail(forms), stbl);
      } else if (al_equal(hn, "defstruct") || al_equal(hn, "struct")) {
        [[maybe_unused]] const auto _pchk = [&]() -> AlVal {
          if (al_truthy(xa_asm_proper_list_p(f)) && al_is_pair(al_tail(f))) {
            return true;
          } else {
            throw std::runtime_error(al_str("Struct error: malformed struct form"));
          }
        }();
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto nstr = al_nth(int64_t{0}, hinfo);
        const auto ntparams = al_nth(int64_t{1}, hinfo);
        const auto tparams = al_nth(int64_t{2}, hinfo);
        const auto tpset = xa_str_list_to_avl(tparams, nullptr);
        const auto fields0 = xa_mac_struct_fields_in_with(f, stbl, tpset);
        const auto fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, nullptr);
        [[maybe_unused]] const auto _fchk = xa_mac_validate_fields(fields, "Struct error", nstr, nullptr);
        const auto ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, nullptr);
        const auto isf64raw = al_and(
          al_equal(ntparams, int64_t{0}),
          [&]() -> AlVal {
            return xa_typ_all_f64_fields_p(ftypes);
          }
        );
        const auto isi64raw = [&]() -> AlVal {
          if (al_truthy(isf64raw)) {
            return nullptr;
          } else {
            return al_and(
              al_equal(ntparams, int64_t{0}),
              [&]() -> AlVal {
                return xa_typ_all_i64_fields_p(ftypes);
              }
            );
          }
        }();
        const auto rk = [&]() -> AlVal {
          if (al_truthy(isf64raw)) {
            return al_sym("f64");
          } else if (al_truthy(isi64raw)) {
            return al_sym("i64");
          } else {
            return nullptr;
          }
        }();
        const auto tag = al_sym(al_cat("__struct_", nstr));
        const auto nf = xa_list_len(fields);
        const auto st1 = xa_mac_mark_field_shad(nstr, fields, true, stbl);
        const auto st2 = al_if(al_is_null(rk), [&]() { return st1; }, [&]() { return xa_avl_put(al_cat("__struct_raw:", nstr), rk, st1); });
        return xa_mac_collect_bodies(al_tail(forms), xa_avl_put(nstr, al_cons(tag, nf), st2));
      } else if (al_equal(hn, "data")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tname = al_nth(int64_t{0}, hinfo);
        const auto ntparams = al_nth(int64_t{1}, hinfo);
        const auto tparams = al_nth(int64_t{2}, hinfo);
        const auto tpset = xa_str_list_to_avl(tparams, nullptr);
        const auto drec = al_tail(xa_avl_get(al_cat("__data_type:", tname), stbl));
        const auto base = al_nth(int64_t{1}, drec);
        const auto vres = xa_mac_data_build_vmeta_in(
          tname,
          al_tail(al_tail(f)),
          base,
          int64_t{0},
          nullptr,
          nullptr,
          stbl,
          tpset
        );
        const auto vmeta = al_head(vres);
        const auto rawvars = al_tail(vres);
        [[maybe_unused]] const auto _x_th_1 = stbl;
        [[maybe_unused]] const auto _x_th_2 = xa_avl_put(
          al_cat("__data_type:", tname),
          al_list(tname, base, vmeta, ntparams, tparams, rawvars),
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_mac_data_put_vars(vmeta, tname, base, vmeta, _x_th_2);
        return xa_mac_collect_bodies(al_tail(forms), _x_th_3);
      } else {
        return xa_mac_collect_bodies(al_tail(forms), stbl);
      }
    } else {
      return xa_mac_collect_bodies(al_tail(forms), stbl);
    }
  }
}

/// Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion.
[[nodiscard]] AlVal xa_mac_collect_structs(auto forms, auto stbl) {
  const auto st1 = xa_mac_collect_hdrs(forms, stbl, nullptr);
  return xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1));
}

/// Extracts the ordered list of field name symbols from a struct or variant field-spec list.
[[nodiscard]] AlVal xa_mac_struct_fnames(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_mac_struct_fnames(al_tail(fields), al_cons(xa_mac_field_name(al_head(fields)), acc));
  }
}

/// Converts struct/variant field specs into typed formal parameters for the generated constructor.
[[nodiscard]] AlVal xa_mac_struct_mk_params(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(fields);
    const auto item = xa_ref_mk_param(sp);
    return xa_mac_struct_mk_params(al_tail(fields), al_cons(item, acc));
  }
}

/// Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
/// which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
[[nodiscard]] AlVal xa_mac_struct_update_fields(auto i, auto count, auto updated, auto refop, auto fts, auto stbl, auto acc) {
  if (i > count) {
    return al_reverse(acc);
  } else {
    return xa_mac_struct_update_fields(
      (i + int64_t{1}),
      count,
      updated,
      refop,
      al_if(al_is_pair(fts), [&]() { return al_tail(fts); }, [&]() { return nullptr; }),
      stbl,
      al_cons([&]() -> AlVal {
        if (al_equal(i, updated)) {
          return al_sym("__xa_snv");
        } else {
          return xa_nt_raw_read(
            refop,
            i,
            al_if(al_is_pair(fts), [&]() { return al_head(fts); }, [&]() { return nullptr; }),
            stbl
          );
        }
      }(), acc)
    );
  }
}

/// Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty.
[[nodiscard]] AlVal xa_mac_gen_hdr(auto sym0, auto tpsyms) {
  if (al_is_null(tpsyms)) {
    return sym0;
  } else {
    return al_cons(sym0, tpsyms);
  }
}

/// Collects the `!e` effect-parameter symbols of a generated type header, in declaration order.
[[nodiscard]] AlVal xa_mac_gen_eff_syms(auto tpsyms, auto acc) {
  if (al_is_null(tpsyms)) {
    return al_reverse(acc);
  } else {
    return xa_mac_gen_eff_syms(
      al_tail(tpsyms),
      al_if(al_is_str(xa_eff_token_name(al_head(tpsyms))), [&]() { return al_cons(al_head(tpsyms), acc); }, [&]() { return acc; })
    );
  }
}

/// Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
/// effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
[[nodiscard]] AlVal xa_mac_gen_caps(auto tpsyms) {
  const auto es = xa_mac_gen_eff_syms(tpsyms, nullptr);
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_is_null(al_tail(es))) {
    return al_head(es);
  } else {
    return es;
  }
}

/// Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
/// capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
/// effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
/// built value without a declared effect variable.
[[nodiscard]] AlVal xa_mac_gen_defun(auto sym0, auto tpsyms, auto params, auto rett, auto body) {
  const auto caps = xa_mac_gen_caps(tpsyms);
  if (al_is_null(caps)) {
    return al_list(al_sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, al_sym("->"), rett, body);
  } else {
    return al_list(
      al_sym("defun"),
      xa_mac_gen_hdr(sym0, tpsyms),
      params,
      al_sym("->"),
      rett,
      caps,
      body
    );
  }
}

/// Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
/// annotation: reading a field is pure even when the type carries effect parameters, so
/// `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
/// in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
[[nodiscard]] AlVal xa_mac_gen_defun_pure(auto sym0, auto tpsyms, auto params, auto rett, auto body) {
  return al_list(al_sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, al_sym("->"), rett, body);
}

/// Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
/// ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
[[nodiscard]] AlVal xa_mac_struct_field_fns(auto nstr, auto ptsym, auto tpsyms, auto fields, auto idx, auto accop, auto mkop, auto tag, auto nf, auto allf, auto stbl, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto sp = al_head(fields);
    const auto fstr = al_string_downcase(al_str(xa_mac_field_name(sp)));
    const auto accsym = al_sym(al_cat(nstr, al_cat("-", fstr)));
    const auto updsym = al_sym(al_cat(nstr, al_cat("-with-", fstr)));
    const auto hastyp = (al_is_pair(sp) && al_is_pair(al_tail(sp)));
    const auto accfn = [&]() -> AlVal {
      if (al_truthy(hastyp)) {
        return xa_mac_gen_defun_pure(
          accsym,
          tpsyms,
          al_list(al_list(al_sym("__xa_sv"), ptsym)),
          xa_ref_acc_ret(sp),
          xa_nt_raw_read(accop, idx, sp, stbl)
        );
      } else {
        return al_list(
          al_sym("defun"),
          xa_mac_gen_hdr(accsym, tpsyms),
          al_list(al_list(al_sym("__xa_sv"), ptsym)),
          al_list(accop, al_sym("__xa_sv"), idx)
        );
      }
    }();
    const auto upd_body = al_cons(mkop, al_cons(al_list(al_sym("quote"), tag), xa_mac_struct_update_fields(int64_t{1}, nf, idx, accop, allf, stbl, nullptr)));
    const auto updfn = [&]() -> AlVal {
      if (al_truthy(hastyp)) {
        return xa_mac_gen_defun(
          updsym,
          tpsyms,
          al_list(al_list(al_sym("__xa_sv"), ptsym), xa_ref_upd_param(sp, al_sym("__xa_snv"))),
          ptsym,
          upd_body
        );
      } else {
        return al_list(
          al_sym("defun"),
          xa_mac_gen_hdr(updsym, tpsyms),
          al_list(al_list(al_sym("__xa_sv"), ptsym), al_sym("__xa_snv")),
          al_sym("->"),
          ptsym,
          upd_body
        );
      }
    }();
    return xa_mac_struct_field_fns(
      nstr,
      ptsym,
      tpsyms,
      al_tail(fields),
      (idx + int64_t{1}),
      accop,
      mkop,
      tag,
      nf,
      allf,
      stbl,
      al_cons(updfn, al_cons(accfn, acc))
    );
  }
}

/// Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
/// predicate, and accessors.
[[nodiscard]] AlVal xa_mac_expand_defstruct(auto form, auto stbl, auto acc) {
  const auto hdr = al_nth(int64_t{1}, form);
  const auto hinfo = xa_parse_type_hdr(hdr, "Struct error");
  const auto nstr = al_nth(int64_t{0}, hinfo);
  const auto ntparams = al_nth(int64_t{1}, hinfo);
  const auto tparams = al_nth(int64_t{2}, hinfo);
  const auto tpsyms = al_if(al_is_pair(hdr), [&]() { return al_tail(hdr); }, [&]() { return nullptr; });
  const auto tpset = xa_str_list_to_avl(tparams, nullptr);
  const auto fields0 = xa_mac_struct_fields_in_with(form, stbl, tpset);
  const auto fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, nullptr);
  const auto tag = al_sym(al_cat("__struct_", nstr));
  const auto nf = xa_list_len(fields);
  const auto fnames = xa_mac_struct_fnames(fields, nullptr);
  const auto ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, nullptr);
  const auto rawftypes = xa_mac_struct_rawftypes(fields, nullptr);
  const auto ptsym = hdr;
  const auto isf64raw = al_and(
    al_equal(ntparams, int64_t{0}),
    [&]() -> AlVal {
      return xa_typ_all_f64_fields_p(ftypes);
    }
  );
  const auto isi64raw = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return nullptr;
    } else {
      return al_and(
        al_equal(ntparams, int64_t{0}),
        [&]() -> AlVal {
          return xa_typ_all_i64_fields_p(ftypes);
        }
      );
    }
  }();
  const auto vrefop = xa_mac_bi_sym("vec-ref", stbl);
  const auto accop = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return al_sym("__xa_raw_f64_ref");
    } else if (al_truthy(isi64raw)) {
      return al_sym("__xa_raw_i64_ref");
    } else {
      return vrefop;
    }
  }();
  const auto mkop = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return al_sym("__xa_raw_f64_struct");
    } else if (al_truthy(isi64raw)) {
      return al_sym("__xa_raw_i64_struct");
    } else {
      return xa_mac_bi_sym("vec", stbl);
    }
  }();
  const auto metafn = al_list(al_sym("__xa_struct_meta"), nstr, nf, ftypes, ntparams, rawftypes, tparams);
  const auto mp = xa_split_mod_prefix(nstr);
  const auto mksym = al_sym(al_cat(al_head(mp), al_cat("make-", al_tail(mp))));
  const auto predsym = al_sym(al_cat(nstr, "-p"));
  const auto mkparams = xa_mac_struct_mk_params(fields, nullptr);
  const auto mkbody = al_cons(mkop, al_cons(al_list(al_sym("quote"), tag), fnames));
  const auto mkfn = xa_mac_gen_defun(mksym, tpsyms, mkparams, ptsym, mkbody);
  const auto predbody = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return al_list(al_sym("__xa_raw_f64_struct_p"), al_sym("v"), nf, al_list(al_sym("quote"), tag));
    } else if (al_truthy(isi64raw)) {
      return al_list(al_sym("__xa_raw_i64_struct_p"), al_sym("v"), nf, al_list(al_sym("quote"), tag));
    } else {
      return al_list(
        al_sym("and"),
        al_list(al_sym("__xa_plain_vec_p"), al_sym("v")),
        al_list(
          al_sym("and"),
          al_list(
            xa_mac_bi_sym("fx=", stbl),
            al_list(xa_mac_bi_sym("vec-len", stbl), al_sym("v")),
            (nf + int64_t{1})
          ),
          al_list(
            xa_mac_bi_sym("eq", stbl),
            al_list(vrefop, al_sym("v"), int64_t{0}),
            al_list(al_sym("quote"), tag)
          )
        )
      );
    }
  }();
  const auto predfn = al_list(
    al_sym("defun"),
    predsym,
    al_list(al_sym("v")),
    al_sym("->"),
    al_sym("bool"),
    predbody
  );
  return xa_mac_struct_field_fns(
    nstr,
    ptsym,
    tpsyms,
    fields,
    int64_t{1},
    accop,
    mkop,
    tag,
    nf,
    fields,
    stbl,
    al_cons(predfn, al_cons(mkfn, al_cons(metafn, acc)))
  );
}

/// Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant.
[[nodiscard]] AlVal xa_mac_data_field_fns(auto vname, auto tsym, auto tpsyms, auto tagk, auto nf, auto fspecs, auto idx, auto tpset, auto stbl, auto acc) {
  if (al_is_null(fspecs)) {
    return acc;
  } else {
    const auto sp = al_head(fspecs);
    const auto fstr = al_string_downcase(al_str(xa_mac_field_name(sp)));
    const auto accsym = al_sym(al_cat(vname, al_cat("-", fstr)));
    const auto ftyp = xa_mac_field_type_in(sp, nullptr, tpset);
    const auto rawt = al_if((al_is_pair(sp) && al_is_pair(al_tail(sp))), [&]() { return al_nth(int64_t{1}, sp); }, [&]() { return nullptr; });
    const auto istv = ((!al_is_null(tpset)) &&
      al_is_sym(rawt) &&
      (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(rawt)), tpset)))));
    const auto hastyp = al_and(
      al_is_pair(sp),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(sp)),
          [&]() -> AlVal {
            return al_or(
              (!(al_equal(ftyp, int64_t{0}))),
              [&]() -> AlVal {
                return al_or(istv, [&]() -> AlVal { return al_is_pair(rawt); });
              }
            );
          }
        );
      }
    );
    const auto vrefop = xa_mac_bi_sym("vec-ref", stbl);
    const auto chk = al_list(
      al_sym("if"),
      al_list(
        al_sym("and"),
        al_list(xa_mac_bi_sym("vecp", stbl), al_sym("__xa_sx")),
        al_list(
          al_sym("and"),
          al_list(
            xa_mac_bi_sym("fx=", stbl),
            al_list(xa_mac_bi_sym("vec-len", stbl), al_sym("__xa_sx")),
            (nf + int64_t{1})
          ),
          al_list(xa_mac_bi_sym("eq", stbl), al_list(vrefop, al_sym("__xa_sx"), int64_t{0}), tagk)
        )
      ),
      al_list(vrefop, al_sym("__xa_sx"), idx),
      al_list(
        al_sym("__xa_b_error"),
        al_cat("ADT accessor tag mismatch: ", al_cat(vname, al_cat("-", fstr)))
      )
    );
    const auto accfn = [&]() -> AlVal {
      if (al_truthy(hastyp)) {
        return xa_mac_gen_defun_pure(
          accsym,
          tpsyms,
          al_list(al_list(al_sym("__xa_sx"), tsym)),
          xa_ref_acc_ret(sp),
          chk
        );
      } else {
        return al_list(
          al_sym("defun"),
          xa_mac_gen_hdr(accsym, tpsyms),
          al_list(al_list(al_sym("__xa_sx"), tsym)),
          chk
        );
      }
    }();
    return xa_mac_data_field_fns(
      vname,
      tsym,
      tpsyms,
      tagk,
      nf,
      al_tail(fspecs),
      (idx + int64_t{1}),
      tpset,
      stbl,
      al_cons(accfn, acc)
    );
  }
}

/// Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT.
[[nodiscard]] AlVal xa_mac_data_expand_vars(auto vars, auto tsym, auto tpsyms, auto base, auto idx, auto tpset, auto stbl, auto acc) {
  if (al_is_null(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vname = al_if(al_is_sym(v), [&]() { return al_string_downcase(al_str(v)); }, [&]() { return al_string_downcase(al_str(al_head(v))); });
    const auto fspecs0 = al_if(al_is_sym(v), [&]() { return nullptr; }, [&]() { return al_tail(v); });
    const auto fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, nullptr);
    const auto tagk = (base + idx);
    const auto m = xa_list_len(fspecs);
    const auto fnames = xa_mac_struct_fnames(fspecs, nullptr);
    const auto mkparams = xa_mac_struct_mk_params(fspecs, nullptr);
    const auto vsym = al_sym(vname);
    const auto vpredsym = al_sym(al_cat(vname, "-p"));
    const auto mkbody = al_if((m == int64_t{0}), [&]() { return al_list(al_sym("__xa_vec_lit"), tagk); }, [&]() { return al_cons(xa_mac_bi_sym("vec", stbl), al_cons(tagk, fnames)); });
    const auto mkfn = xa_mac_gen_defun(vsym, tpsyms, mkparams, tsym, mkbody);
    const auto vpredfn = al_list(
      al_sym("defun"),
      vpredsym,
      al_list(al_sym("x")),
      al_sym("->"),
      al_sym("bool"),
      al_list(
        al_sym("if"),
        al_list(xa_mac_bi_sym("vecp", stbl), al_sym("x")),
        al_list(
          al_sym("if"),
          al_list(
            xa_mac_bi_sym("fx=", stbl),
            al_list(xa_mac_bi_sym("vec-len", stbl), al_sym("x")),
            (m + int64_t{1})
          ),
          al_list(
            xa_mac_bi_sym("eq", stbl),
            al_list(xa_mac_bi_sym("vec-ref", stbl), al_sym("x"), int64_t{0}),
            tagk
          ),
          nullptr
        ),
        nullptr
      )
    );
    const auto acc1 = xa_mac_data_field_fns(
      vname,
      tsym,
      tpsyms,
      tagk,
      m,
      fspecs,
      int64_t{1},
      tpset,
      stbl,
      al_cons(vpredfn, al_cons(mkfn, acc))
    );
    return xa_mac_data_expand_vars(
      al_tail(vars),
      tsym,
      tpsyms,
      base,
      (idx + int64_t{1}),
      tpset,
      stbl,
      acc1
    );
  }
}

/// Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers.
[[nodiscard]] AlVal xa_mac_expand_data(auto form, auto stbl, auto acc) {
  const auto hdr = al_nth(int64_t{1}, form);
  const auto hinfo = xa_parse_type_hdr(hdr, "Data error");
  const auto tname = al_nth(int64_t{0}, hinfo);
  const auto dhit = xa_avl_get(al_cat("__data_type:", tname), stbl);
  const auto drec = al_tail(dhit);
  const auto base = al_nth(int64_t{1}, drec);
  const auto vmeta = al_nth(int64_t{2}, drec);
  const auto ntparams = al_nth(int64_t{3}, drec);
  const auto tparams = al_nth(int64_t{4}, drec);
  const auto tpsyms = al_if(al_is_pair(hdr), [&]() { return al_tail(hdr); }, [&]() { return nullptr; });
  const auto rawvars = al_nth(int64_t{5}, drec);
  const auto tpset = xa_str_list_to_avl(tparams, nullptr);
  const auto nvars = xa_list_len(vmeta);
  const auto tsym = hdr;
  const auto predsym = al_sym(al_cat(tname, "-p"));
  const auto metafn = al_list(al_sym("__xa_data_meta"), tname, base, vmeta, ntparams, tparams, rawvars);
  const auto geop = xa_mac_bi_sym(">=", stbl);
  const auto predfn = al_list(
    al_sym("defun"),
    predsym,
    al_list(al_sym("x")),
    al_sym("->"),
    al_sym("bool"),
    al_list(
      al_sym("if"),
      al_list(xa_mac_bi_sym("vecp", stbl), al_sym("x")),
      al_list(
        al_sym("if"),
        al_list(geop, al_list(xa_mac_bi_sym("vec-len", stbl), al_sym("x")), int64_t{1}),
        al_list(
          al_sym("let"),
          al_list(
            al_list(
              al_sym("__dt"),
              al_list(xa_mac_bi_sym("vec-ref", stbl), al_sym("x"), int64_t{0})
            )
          ),
          al_list(
            al_sym("if"),
            al_list(xa_mac_bi_sym("numberp", stbl), al_sym("__dt")),
            al_list(
              al_sym("if"),
              al_list(geop, al_sym("__dt"), base),
              al_list(xa_mac_bi_sym("<", stbl), al_sym("__dt"), (base + nvars)),
              nullptr
            ),
            nullptr
          )
        ),
        nullptr
      ),
      nullptr
    )
  );
  return xa_mac_data_expand_vars(
    al_tail(al_tail(form)),
    tsym,
    tpsyms,
    base,
    int64_t{0},
    tpset,
    stbl,
    al_cons(predfn, al_cons(metafn, acc))
  );
}

