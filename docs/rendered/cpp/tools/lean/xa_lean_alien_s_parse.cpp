// [Alien pure view (cpp) | 68 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] XalRespair xal_as_expand_one_qdef(std::string qname, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups, bool standalone_p, int64_t depth, std::unordered_map<std::string, bool> vis, int64_t rem);
[[nodiscard]] XalRespair xal_as_extract_qdefs_loop(std::vector<std::string> qnames, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups, bool standalone_p, int64_t rem, std::vector<AlVal> acc);
[[nodiscard]] XalRespair xal_as_reserve_field_defs(std::string sid, std::vector<std::vector<AlVal>> flist, std::unordered_map<std::string, bool> lean_seen);
[[nodiscard]] std::vector<std::pair<AlSym, std::string>> xal_as_push_visits(std::vector<std::string> cs, std::vector<std::pair<AlSym, std::string>> stk);
[[nodiscard]] std::unordered_map<std::string, bool> xal_as_merge_bool_map(std::vector<std::string> ks, std::unordered_map<std::string, bool> acc);
[[nodiscard]] XalRespair xal_as_check_expr(AlVal x, AlSym want, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st);
[[nodiscard]] XalRespair xal_as_check_expr_form(std::vector<AlVal> x, AlSym op, int64_t n, AlSym want, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st);
[[nodiscard]] XalRespair xal_as_check_isa_expr(std::vector<AlVal> x, AlSym op, int64_t n, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st);
[[nodiscard]] XalRespair xal_as_check_stmt(AlVal x, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, bool in_loop, std::vector<AlVal> st);
[[nodiscard]] std::unordered_map<std::string, std::vector<AlVal>> xal_as_structs_to_map(std::vector<std::vector<AlVal>> slist, std::unordered_map<std::string, std::vector<AlVal>> acc);

/// Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name.
[[nodiscard]] bool xal_as_lean_keyword_p(std::string s) {
  return (al_truthy(xal_lean_keyword_p(s)) ||
    al_equal(s, "end") ||
    al_equal(s, "none") ||
    al_equal(s, "some") ||
    al_equal(s, "match") ||
    al_equal(s, "where") ||
    al_equal(s, "with") ||
    al_equal(s, "let") ||
    al_equal(s, "def") ||
    al_equal(s, "if") ||
    al_equal(s, "then") ||
    al_equal(s, "else") ||
    al_equal(s, "in") ||
    al_equal(s, "by") ||
    al_equal(s, "do") ||
    al_equal(s, "fun") ||
    al_equal(s, "forall") ||
    al_equal(s, "return") ||
    al_equal(s, "structure") ||
    al_equal(s, "inductive") ||
    al_equal(s, "theorem") ||
    al_equal(s, "lemma") ||
    al_equal(s, "axiom") ||
    al_equal(s, "namespace") ||
    al_equal(s, "section") ||
    al_equal(s, "open") ||
    al_equal(s, "import") ||
    al_equal(s, "true") ||
    al_equal(s, "false") ||
    al_equal(s, "Nat") ||
    al_equal(s, "BitVec") ||
    al_equal(s, "UInt8") ||
    al_equal(s, "Bool") ||
    al_equal(s, "List") ||
    al_equal(s, "Option") ||
    al_equal(s, "Unit") ||
    al_equal(s, "Int") ||
    al_equal(s, "String") ||
    al_equal(s, "Char") ||
    al_equal(s, "Type") ||
    al_equal(s, "Prop") ||
    al_equal(s, "Sort") ||
    al_equal(s, "PUnit") ||
    al_equal(s, "Empty") ||
    al_equal(s, "Decidable"));
}

/// Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter.
[[nodiscard]] bool xal_as_prelude_symbol_p(std::string s) {
  return (al_equal(s, "oracle") ||
    al_equal(s, "io") ||
    al_equal(s, "fuel") ||
    al_equal(s, "Word") ||
    al_equal(s, "Slice") ||
    al_equal(s, "SRes") ||
    al_equal(s, "Flow") ||
    al_equal(s, "FenceKind") ||
    al_equal(s, "IoOp") ||
    al_equal(s, "IoReply") ||
    al_equal(s, "IoEvent") ||
    al_equal(s, "IoEnv") ||
    al_equal(s, "defaultFuel") ||
    al_equal(s, "widthMask") ||
    al_equal(s, "normalizeReply") ||
    al_equal(s, "mkEvent") ||
    al_equal(s, "sWord") ||
    al_equal(s, "sShl") ||
    al_equal(s, "sShr") ||
    al_equal(s, "sSar") ||
    al_equal(s, "sUmulh") ||
    al_equal(s, "sMulh") ||
    al_equal(s, "byteAt") ||
    al_equal(s, "sBswap64") ||
    al_equal(s, "sCtz") ||
    al_equal(s, "sClz") ||
    al_equal(s, "sPopcnt") ||
    al_equal(s, "sPopcntSwar") ||
    al_equal(s, "sFence") ||
    al_equal(s, "sIsaWord") ||
    al_equal(s, "sIsaVoid") ||
    al_equal(s, "sIsaPair") ||
    al_equal(s, "sIsaQuad") ||
    al_equal(s, "valFits") ||
    al_equal(s, "checkBytes") ||
    al_equal(s, "popcnt8Nat"));
}

/// Tail-recursively validates ASCII identifier characters in one Lean segment.
// local
[[nodiscard]] bool xal_as_valid_seg_chars_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{95})) {
      return xal_as_valid_seg_chars_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords.
[[nodiscard]] bool xal_as_valid_lean_seg_p(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(s);
    return ((((c0 >= int64_t{65}) && (c0 <= int64_t{90})) ||
        ((c0 >= int64_t{97}) && (c0 <= int64_t{122})) ||
        (c0 == int64_t{95})) &&
      xal_as_valid_seg_chars_p(s, int64_t{1}, n) &&
      (!xal_as_lean_keyword_p(s)));
  }
}

/// Tail-recursively validates every dot-separated segment of a Lean module or namespace name.
// local
[[nodiscard]] bool xal_as_valid_mod_segs_p(std::string s, int64_t start, int64_t i, int64_t n) {
  if (i >= n) {
    return xal_as_valid_lean_seg_p(al_sub(s, start, n));
  } else if (al_at(s, i) == int64_t{46}) {
    return (xal_as_valid_lean_seg_p(al_sub(s, start, i)) &&
      xal_as_valid_mod_segs_p(s, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{1}), n));
  } else {
    return xal_as_valid_mod_segs_p(s, start, al_fx_add(i, int64_t{1}), n);
  }
}

/// Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments).
[[nodiscard]] bool xal_as_valid_lean_mod_p(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return false;
  } else {
    return xal_as_valid_mod_segs_p(s, int64_t{0}, int64_t{0}, al_len(s));
  }
}

/// Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords.
// local
[[nodiscard]] XalRespair xal_as_def_ident_loop(std::string s, int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_cons(true, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{95})) {
      return xal_as_def_ident_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
      );
    } else if (c == int64_t{45}) {
      return xal_as_def_ident_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("_", acc));
    } else {
      return al_cons(nullptr, al_cat("Alien-S: unsupported character in Lean def name ", s));
    }
  }
}

/// Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier.
[[nodiscard]] XalRespair xal_as_lean_def_ident(std::string raw) {
  if (al_len(raw) == int64_t{0}) {
    return al_cons(nullptr, "Alien-S: empty definition name");
  } else {
    const auto c0 = al_at_c<0>(raw);
    if (!(((c0 >= int64_t{65}) && (c0 <= int64_t{90})) ||
      ((c0 >= int64_t{97}) && (c0 <= int64_t{122})) ||
      (c0 == int64_t{95}))) {
      return al_cons(nullptr, al_cat("Alien-S: Lean def name must start with ASCII letter or underscore: ", raw));
    } else {
      return xal_let_ok(
        (id(xal_as_def_ident_loop(raw, int64_t{0}, al_len(raw), {})))(),
        [&]() -> AlVal {
          if (xal_as_lean_keyword_p(id)) {
            return al_cons(nullptr, al_cat("Alien-S: definition name collides with Lean keyword or core type: ", id));
          } else if (xal_as_prelude_symbol_p(id)) {
            return al_cons(nullptr, al_cat("Alien-S: definition name collides with AlienSModel prelude symbol: ", id));
          } else {
            return al_cons(true, id);
          }
        }()
      );
    }
  }
}

/// Returns true when a symbol string starts with prefix `pfx`.
// local
[[nodiscard]] bool xal_as_pfx_p(std::string s, std::string pfx) {
  return al_truthy(xal_str_starts_with_p(s, pfx));
}

/// Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8).
[[nodiscard]] XalRespair xal_as_valid_name(AlVal x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    const auto s = al_str(x);
    if (al_len(s) == int64_t{0}) {
      return al_cons(nullptr, "Alien-S: empty identifier");
    } else if (!(al_truthy(xal_utf8_valid_p(s, int64_t{0}, al_len(s))))) {
      return al_cons(nullptr, al_cat("Alien-S: non-UTF-8 identifier ", s));
    } else if (xal_as_pfx_p(s, "xa-s-")) {
      return al_cons(nullptr, "Alien-S: names beginning with xa-s- are reserved");
    } else {
      return al_cons(true, s);
    }
  } else {
    return al_cons(nullptr, "Alien-S: expected an identifier");
  }
}

/// Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes.
// local
[[nodiscard]] XalRespair xal_as_check_leaf_name(AlVal x, bool standalone_p) {
  return xal_let_ok(
    nm(xal_as_valid_name(x))(),
    [&]() -> AlVal {
      if ((!standalone_p) &&
        (xal_as_pfx_p(nm, "rt_") ||
          xal_as_pfx_p(nm, "_") ||
          xal_as_pfx_p(nm, "xa_") ||
          xal_as_pfx_p(nm, "m4b_") ||
          xal_as_pfx_p(nm, "acr_") ||
          xal_as_pfx_p(nm, "xfn_") ||
          xal_as_pfx_p(nm, "alien_") ||
          al_equal(nm, "main"))) {
        return al_cons(nullptr, al_cat("Alien-S: reserved leaf name ", nm));
      } else {
        return al_cons(true, nm);
      }
    }()
  );
}

/// Returns the ASCII-uppercased version of string `s`.
[[nodiscard]] std::string xal_as_ascii_upper(std::string s) {
  return bytes_ascii_upcase(s);
}

/// Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil.
[[nodiscard]] std::optional<std::pair<std::string, std::string>> xal_as_sysreg_info(std::string name) {
  const auto u = xal_as_ascii_upper(name);
  if (al_equal(u, "CNTVCT_EL0") ||
    al_equal(u, "CNTFRQ_EL0") ||
    al_equal(u, "MPIDR_EL1") ||
    al_equal(u, "ID_AA64ISAR0_EL1") ||
    al_equal(u, "RNDR") ||
    al_equal(u, "RNDRRS") ||
    al_equal(u, "ICC_IAR0_EL1") ||
    al_equal(u, "ICC_HPPIR0_EL1") ||
    al_equal(u, "ICC_RPR_EL1") ||
    al_equal(u, "ICC_IAR1_EL1") ||
    al_equal(u, "ICC_HPPIR1_EL1")) {
    return al_cons(u, "ro");
  } else if (al_equal(u, "ICC_EOIR0_EL1") ||
    al_equal(u, "ICC_DIR_EL1") ||
    al_equal(u, "ICC_SGI1R_EL1") ||
    al_equal(u, "ICC_ASGI1R_EL1") ||
    al_equal(u, "ICC_SGI0R_EL1") ||
    al_equal(u, "ICC_EOIR1_EL1")) {
    return al_cons(u, "wo");
  } else if (al_equal(u, "CNTV_CTL_EL0") ||
    al_equal(u, "CNTV_CVAL_EL0") ||
    al_equal(u, "CNTV_TVAL_EL0") ||
    al_equal(u, "ICC_PMR_EL1") ||
    al_equal(u, "ICC_BPR0_EL1") ||
    al_equal(u, "ICC_BPR1_EL1") ||
    al_equal(u, "ICC_CTLR_EL1") ||
    al_equal(u, "ICC_SRE_EL1") ||
    al_equal(u, "ICC_IGRPEN0_EL1") ||
    al_equal(u, "ICC_IGRPEN1_EL1")) {
    return al_cons(u, "rw");
  } else {
    return std::nullopt;
  }
}

/// Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op.
[[nodiscard]] std::optional<std::vector<AlVal>> xal_as_isa_info(AlSym op) {
  if (al_eq(op, al_sym("x64-in8")) ||
    al_eq(op, al_sym("x64-in16")) ||
    al_eq(op, al_sym("x64-in32")) ||
    al_eq(op, al_sym("x64-rdmsr"))) {
    return al_list("x86-64", al_sym("expr"), int64_t{1}, int64_t{1}, nullptr);
  } else if (al_eq(op, al_sym("x64-rdtsc"))) {
    return al_list("x86-64", al_sym("expr"), int64_t{0}, int64_t{1}, nullptr);
  } else if (al_eq(op, al_sym("x64-out8!")) ||
    al_eq(op, al_sym("x64-out16!")) ||
    al_eq(op, al_sym("x64-out32!")) ||
    al_eq(op, al_sym("x64-wrmsr!"))) {
    return al_list("x86-64", al_sym("stmt"), int64_t{2}, int64_t{0}, nullptr);
  } else if (al_eq(op, al_sym("x64-hlt"))) {
    return al_list("x86-64", al_sym("stmt"), int64_t{0}, int64_t{0}, true);
  } else if (al_eq(op, al_sym("x64-cpuid"))) {
    return al_list("x86-64", al_sym("mv"), int64_t{2}, int64_t{4}, nullptr);
  } else if (al_eq(op, al_sym("x64-rdrand")) || al_eq(op, al_sym("x64-rdseed"))) {
    return al_list("x86-64", al_sym("mv"), int64_t{0}, int64_t{2}, nullptr);
  } else if (al_eq(op, al_sym("a64-mrs"))) {
    return al_list("aarch64", al_sym("expr"), int64_t{1}, int64_t{1}, nullptr);
  } else if (al_eq(op, al_sym("a64-msr!"))) {
    return al_list("aarch64", al_sym("stmt"), int64_t{2}, int64_t{0}, nullptr);
  } else if (al_eq(op, al_sym("a64-rndr")) || al_eq(op, al_sym("a64-rndrrs"))) {
    return al_list("aarch64", al_sym("mv"), int64_t{0}, int64_t{2}, nullptr);
  } else if (al_eq(op, al_sym("a64-hvc0")) || al_eq(op, al_sym("a64-smc0"))) {
    return al_list("aarch64", al_sym("mv"), int64_t{4}, int64_t{4}, true);
  } else if (al_eq(op, al_sym("a64-wfi"))) {
    return al_list("aarch64", al_sym("stmt"), int64_t{0}, int64_t{0}, true);
  } else if (al_eq(op, al_sym("a64-dc-ivac"))) {
    return al_list("aarch64", al_sym("stmt"), int64_t{1}, int64_t{0}, true);
  } else if (al_eq(op, al_sym("a64-dc-cvac")) ||
    al_eq(op, al_sym("a64-dc-civac")) ||
    al_eq(op, al_sym("a64-ic-ivau"))) {
    return al_list("aarch64", al_sym("stmt"), int64_t{1}, int64_t{0}, nullptr);
  } else if (al_eq(op, al_sym("a64-dsb-sy")) ||
    al_eq(op, al_sym("a64-dsb-ish")) ||
    al_eq(op, al_sym("a64-dsb-ishst")) ||
    al_eq(op, al_sym("a64-isb"))) {
    return al_list("aarch64", al_sym("stmt"), int64_t{0}, int64_t{0}, nullptr);
  } else {
    return std::nullopt;
  }
}

/// Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers.
[[nodiscard]] bool xal_as_io_active_p(AlSym op, std::string mmio_model, std::optional<std::string> isa_oracle) {
  if (al_eq(op, al_sym("mmio-load-u8")) ||
    al_eq(op, al_sym("mmio-load-u16")) ||
    al_eq(op, al_sym("mmio-load-u32")) ||
    al_eq(op, al_sym("mmio-load-u64")) ||
    al_eq(op, al_sym("mmio-put-u8!")) ||
    al_eq(op, al_sym("mmio-put-u16!")) ||
    al_eq(op, al_sym("mmio-put-u32!")) ||
    al_eq(op, al_sym("mmio-put-u64!"))) {
    return al_equal(mmio_model, "trace");
  } else if (al_eq(op, al_sym("fence-acq")) ||
    al_eq(op, al_sym("fence-rel")) ||
    al_eq(op, al_sym("fence-seq"))) {
    return (al_equal(mmio_model, "trace") || (!al_is_null(isa_oracle)));
  } else if (!al_list_empty(xal_as_isa_info(op))) {
    return (!al_is_null(isa_oracle));
  } else {
    return false;
  }
}

/// Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`.
// local
[[nodiscard]] std::pair<std::unordered_map<std::string, AlVal>, std::unordered_map<std::string, bool>> xal_as_index_top_defs(std::vector<AlVal> forms, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups) {
  if (al_list_empty(forms)) {
    return std::pair<std::unordered_map<std::string, AlVal>, std::unordered_map<std::string, bool>>{dmap, dups};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xal_proper_list_p(f)) &&
      (xal_proper_list_len(f) >= int64_t{3}) &&
      (al_eq(al_head(f), al_sym("def")) || al_eq(al_head(f), al_sym("def-"))) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      const auto nm = al_str(al_nth(int64_t{1}, f));
      if (al_has(dmap, nm)) {
        return xal_as_index_top_defs(al_tail(forms), dmap, al_put(dups, nm, true));
      } else {
        return xal_as_index_top_defs(al_tail(forms), al_put(dmap, nm, f), dups);
      }
    } else {
      return xal_as_index_top_defs(al_tail(forms), dmap, dups);
    }
  }
}

/// Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps.
// local
[[nodiscard]] XalRespair xal_as_expand_qdef_append(std::vector<AlVal> args, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups, bool standalone_p, int64_t depth, std::unordered_map<std::string, bool> vis, int64_t rem, std::vector<AlVal> acc) {
  if (al_list_empty(args)) {
    return al_cons(true, al_cons(al_reverse(acc), rem));
  } else {
    const auto a = al_head(args);
    if (!(al_is_pair(a) &&
      al_truthy(xal_proper_list_p(a)) &&
      (xal_proper_list_len(a) == int64_t{1}) &&
      al_is_sym(al_head(a)))) {
      return al_cons(nullptr, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)");
    } else {
      return xal_let_ok(
        (sub(
          xal_as_expand_one_qdef(
            al_str(al_head(a)),
            dmap,
            dups,
            standalone_p,
            al_fx_add(depth, int64_t{1}),
            vis,
            rem
          )
        ))(),
        xal_as_expand_qdef_append(
          al_tail(args),
          dmap,
          dups,
          standalone_p,
          depth,
          vis,
          al_tail(sub),
          xal_rev_append(al_reverse(al_head(sub)), acc)
        )
      );
    }
  }
}

/// Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096.
// local
[[nodiscard]] XalRespair xal_as_expand_one_qdef(std::string qname, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups, bool standalone_p, int64_t depth, std::unordered_map<std::string, bool> vis, int64_t rem) {
  if (depth >= int64_t{16}) {
    return al_cons(nullptr, al_cat("quoted-def: expansion depth reaches limit 16 at ", qname));
  } else if (al_has(vis, qname)) {
    return al_cons(nullptr, al_cat("quoted-def: cycle detected involving ", qname));
  } else if (al_has(dups, qname)) {
    return al_cons(nullptr, al_cat("quoted-def: duplicate definition in source file: ", qname));
  } else if (!(al_has(dmap, qname))) {
    return al_cons(nullptr, al_cat("quoted-def: definition not found: ", qname));
  } else {
    const auto f = al_get(dmap, qname);
    if (!((xal_proper_list_len(f) == int64_t{4}) && al_is_null(al_nth(int64_t{2}, f)))) {
      return al_cons(nullptr, al_cat("quoted-def: expected 0-arg (def ", qname, " () <body>)"));
    } else {
      const auto body = al_nth(int64_t{3}, f);
      const auto vis1 = al_put(vis, qname, true);
      if (al_is_pair(body) &&
        al_truthy(xal_proper_list_p(body)) &&
        (xal_proper_list_len(body) == int64_t{2}) &&
        al_eq(al_head(body), al_sym("quote")) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{1}, body)))) {
        const auto xs = al_nth(int64_t{1}, body);
        const auto cnt = xal_proper_list_len(xs);
        if (cnt > rem) {
          return al_cons(nullptr, "quoted-def: total expanded forms exceed 4096 limit");
        } else {
          return al_cons(true, al_cons(xs, al_fx_sub(rem, cnt)));
        }
      } else if (al_is_pair(body) &&
        al_truthy(xal_proper_list_p(body)) &&
        (xal_proper_list_len(body) >= int64_t{2}) &&
        al_eq(al_head(body), al_sym("append"))) {
        return xal_as_expand_qdef_append(al_tail(body), dmap, dups, standalone_p, depth, vis1, rem, {});
      } else if (standalone_p &&
        al_is_pair(body) &&
        al_truthy(xal_proper_list_p(body)) &&
        (xal_proper_list_len(body) == int64_t{2}) &&
        al_eq(al_head(body), al_sym("xa-air-rt-s-expand")) &&
        al_is_pair(al_nth(int64_t{1}, body)) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{1}, body))) &&
        (xal_proper_list_len(al_nth(int64_t{1}, body)) == int64_t{2}) &&
        al_eq(al_head(al_nth(int64_t{1}, body)), al_sym("quote")) &&
        al_is_pair(al_nth(int64_t{1}, al_nth(int64_t{1}, body))) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{1}, al_nth(int64_t{1}, body)))) &&
        al_eq(al_head(al_nth(int64_t{1}, al_nth(int64_t{1}, body))), al_sym("def"))) {
        if (rem < int64_t{1}) {
          return al_cons(nullptr, "quoted-def: total expanded forms exceed 4096 limit");
        } else {
          return al_cons(true, al_cons(al_list(al_nth(int64_t{1}, al_nth(int64_t{1}, body))), al_fx_sub(rem, int64_t{1})));
        }
      } else {
        return al_cons(nullptr, al_cat("quoted-def: unsupported dynamic or non-closed body in ", qname));
      }
    }
  }
}

/// Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file.
[[nodiscard]] XalRespair xal_as_extract_quoted_defs(std::vector<AlVal> forms, std::vector<std::string> qnames, bool standalone_p) {
  const auto idx = xal_as_index_top_defs(forms, {}, {});
  const auto dmap = al_head(idx);
  const auto dups = al_tail(idx);
  return xal_as_extract_qdefs_loop(qnames, dmap, dups, standalone_p, int64_t{4096}, {});
}

/// Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap.
// local
[[nodiscard]] XalRespair xal_as_extract_qdefs_loop(std::vector<std::string> qnames, std::unordered_map<std::string, AlVal> dmap, std::unordered_map<std::string, bool> dups, bool standalone_p, int64_t rem, std::vector<AlVal> acc) {
  if (al_list_empty(qnames)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (res(xal_as_expand_one_qdef(al_head(qnames), dmap, dups, standalone_p, int64_t{0}, {}, rem)))(),
      xal_as_extract_qdefs_loop(
        al_tail(qnames),
        dmap,
        dups,
        standalone_p,
        al_tail(res),
        xal_rev_append(al_reverse(al_head(res)), acc)
      )
    );
  }
}

/// Returns byte width of a struct-layout field type or an error diagnostic.
// local
[[nodiscard]] XalRespair xal_as_field_width(AlVal ty) {
  if (al_eq(ty, al_sym("u8"))) {
    return al_cons(true, int64_t{1});
  } else if (al_eq(ty, al_sym("u16"))) {
    return al_cons(true, int64_t{2});
  } else if (al_eq(ty, al_sym("u32"))) {
    return al_cons(true, int64_t{4});
  } else if (al_eq(ty, al_sym("u64")) || al_eq(ty, al_sym("i64"))) {
    return al_cons(true, int64_t{8});
  } else {
    return al_cons(nullptr, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64");
  }
}

/// Rounds non-negative byte offset up to the next multiple of alignment `a`.
// local
[[nodiscard]] int64_t xal_as_align_up(int64_t off, int64_t a) {
  const auto r = al_mod(off, a);
  if (r == int64_t{0}) {
    return off;
  } else {
    return al_fx_add(off, al_fx_sub(a, r));
  }
}

/// Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`.
// local
[[nodiscard]] XalRespair xal_as_parse_fields(std::vector<AlVal> fs, bool packed_p, int64_t off, int64_t maxa, std::vector<std::vector<AlVal>> flist, std::unordered_map<std::string, std::vector<AlVal>> fmap) {
  if (al_list_empty(fs)) {
    const auto tot = al_if(packed_p, [&]() { return off; }, [&]() { return xal_as_align_up(off, maxa); });
    if (tot > int64_t{65536}) {
      return al_cons(nullptr, "Alien-S: struct-layout exceeds 65536-byte limit");
    } else {
      return al_cons(true, std::vector<AlVal>{tot, maxa, al_reverse(flist), fmap});
    }
  } else {
    const auto f = al_head(fs);
    if (!(al_is_pair(f) && al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{2}))) {
      return al_cons(nullptr, "Alien-S: expected (field type) in struct-layout");
    } else {
      return xal_let_ok(
        fnm(xal_as_valid_name(al_head(f)))(w(xal_as_field_width(al_nth(int64_t{1}, f)))),
        [&]() -> AlVal {
          if (al_has(fmap, fnm)) {
            return al_cons(nullptr, al_cat("Alien-S: duplicate struct field ", fnm));
          } else {
            const auto fa = al_if(packed_p, [&]() { return int64_t{1}; }, [&]() { return w; });
            const auto aoff = xal_as_align_up(off, fa);
            const auto nmaxa = al_if((fa > maxa), [&]() { return fa; }, [&]() { return maxa; });
            const auto frec = std::vector<AlVal>{fnm, aoff, w, al_nth(int64_t{1}, f)};
            return xal_as_parse_fields(
              al_tail(fs),
              packed_p,
              al_fx_add(aoff, w),
              nmaxa,
              al_cons(frec, flist),
              al_put(fmap, fnm, frec)
            );
          }
        }()
      );
    }
  }
}

/// Parses one `(struct-layout [:packed] Name (field ty) ...)` form.
// local
[[nodiscard]] XalRespair xal_as_parse_struct(std::vector<AlVal> form, std::unordered_map<std::string, std::vector<AlVal>> smap) {
  const auto rest = al_tail(form);
  const auto packed_p = (al_is_pair(rest) && al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), ":packed"));
  const auto after = al_if(al_truthy(packed_p), [&]() { return al_tail(rest); }, [&]() { return rest; });
  if (!(al_is_pair(after) && al_is_pair(al_tail(after)))) {
    return al_cons(nullptr, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)");
  } else {
    return xal_let_ok(
      snm(xal_as_valid_name(al_head(after)))(),
      [&]() -> AlVal {
        if (al_has(smap, snm)) {
          return al_cons(nullptr, al_cat("Alien-S: duplicate struct-layout ", snm));
        } else {
          return xal_let_ok(
            (desc(xal_as_parse_fields(al_tail(after), al_truthy(packed_p), int64_t{0}, int64_t{1}, {}, {})))(),
            al_cons(true, std::vector<AlVal>{
              snm,
              al_at_c<0>(desc),
              al_at_c<1>(desc),
              packed_p,
              al_at_c<2>(desc),
              al_at_c<3>(desc),
            })
          );
        }
      }()
    );
  }
}

/// Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap.
// local
[[nodiscard]] XalRespair xal_as_parse_params(std::vector<AlVal> ps, bool standalone_p, std::unordered_map<std::string, bool> seen, int64_t nwords, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(ps)) {
    if ((!standalone_p) && (nwords > int64_t{6})) {
      return al_cons(nullptr, "Alien-S: leaf exceeds 6 flattened ABI parameter words");
    } else {
      return al_cons(true, al_reverse(acc));
    }
  } else {
    const auto p = al_head(ps);
    if (!(al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && (xal_proper_list_len(p) == int64_t{2}))) {
      return al_cons(nullptr, "Alien-S: expected (name type) parameter");
    } else {
      return xal_let_ok(
        nm(xal_as_valid_name(al_head(p)))(),
        [&]() -> AlVal {
          if (al_has(seen, nm)) {
            return al_cons(nullptr, al_cat("Alien-S: duplicate parameter ", nm));
          } else {
            const auto ty = al_nth(int64_t{1}, p);
            if (al_eq(ty, al_sym("i64"))) {
              return xal_as_parse_params(
                al_tail(ps),
                standalone_p,
                al_put(seen, nm, true),
                al_fx_add(nwords, int64_t{1}),
                al_cons(std::vector<AlVal>{nm, al_sym("i64")}, acc)
              );
            } else if (al_equal(ty, sexp(al_sym("slice"), al_sym("u8")))) {
              return xal_as_parse_params(
                al_tail(ps),
                standalone_p,
                al_put(seen, nm, true),
                al_fx_add(nwords, int64_t{2}),
                al_cons(std::vector<AlVal>{nm, al_sym("slice-ro")}, acc)
              );
            } else if (al_equal(ty, sexp(al_sym("slice"), al_sym("u8"), al_sym("mut")))) {
              return xal_as_parse_params(
                al_tail(ps),
                standalone_p,
                al_put(seen, nm, true),
                al_fx_add(nwords, int64_t{2}),
                al_cons(std::vector<AlVal>{nm, al_sym("slice-mut")}, acc)
              );
            } else {
              return al_cons(nullptr, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter");
            }
          }
        }()
      );
    }
  }
}

/// Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`.
// local
[[nodiscard]] XalRespair xal_as_check_attrs(std::vector<AlVal> as, bool isr_p) {
  if (al_list_empty(as)) {
    return al_cons(true, isr_p);
  } else if (al_eq(al_head(as), al_sym("isr"))) {
    return xal_as_check_attrs(al_tail(as), true);
  } else {
    return al_cons(nullptr, al_cat("Alien-S: unsupported leaf attribute ", al_format_sexp(al_head(as))));
  }
}

/// Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement.
// local
[[nodiscard]] XalRespair xal_as_parse_attrs(std::vector<AlVal> tail) {
  if (al_is_pair(tail) &&
    al_is_pair(al_head(tail)) &&
    al_truthy(xal_proper_list_p(al_head(tail))) &&
    al_eq(al_head(al_head(tail)), al_sym("attrs"))) {
    const auto body = al_tail(tail);
    if (al_list_empty(body)) {
      return al_cons(nullptr, "Alien-S: missing body statements after (attrs ...)");
    } else {
      return xal_let_ok(
        (isr_p(xal_as_check_attrs(al_tail(al_head(tail)), false)))(),
        al_cons(true, al_cons(isr_p, body))
      );
    }
  } else if (al_list_empty(tail)) {
    return al_cons(nullptr, "Alien-S: missing body statements in leaf");
  } else {
    return al_cons(true, al_cons(nullptr, tail));
  }
}

/// Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision.
// local
[[nodiscard]] XalRespair xal_as_reserve_struct_defs(std::vector<AlVal> srec, std::unordered_map<std::string, bool> lean_seen) {
  return xal_let_ok(
    sid(xal_as_lean_def_ident(al_at_c<0>(srec)))(),
    [&]() -> AlVal {
      const auto sznm = al_cat(sid, "_sizeof");
      if (al_has(lean_seen, sznm)) {
        return al_cons(nullptr, al_cat("Alien-S: emitted Lean definition collision on ", sznm));
      } else {
        return xal_as_reserve_field_defs(sid, al_at_c<4>(srec), al_put(lean_seen, sznm, true));
      }
    }()
  );
}

/// Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision.
// local
[[nodiscard]] XalRespair xal_as_reserve_field_defs(std::string sid, std::vector<std::vector<AlVal>> flist, std::unordered_map<std::string, bool> lean_seen) {
  if (al_list_empty(flist)) {
    return al_cons(true, lean_seen);
  } else {
    return xal_let_ok(
      fid(xal_as_lean_def_ident(al_at_c<0>(al_head(flist))))(),
      [&]() -> AlVal {
        const auto onm = al_cat(sid, "_off_", fid);
        if (al_has(lean_seen, onm)) {
          return al_cons(nullptr, al_cat("Alien-S: emitted Lean definition collision on ", onm));
        } else {
          return xal_as_reserve_field_defs(sid, al_tail(flist), al_put(lean_seen, onm, true));
        }
      }()
    );
  }
}

/// Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions.
// local
[[nodiscard]] XalRespair xal_as_scan_forms(std::vector<AlVal> forms, bool standalone_p, std::vector<std::vector<AlVal>> slist, std::unordered_map<std::string, std::vector<AlVal>> smap, std::vector<std::vector<AlVal>> llist, std::unordered_map<std::string, std::vector<AlVal>> lmap, std::unordered_map<std::string, bool> lean_seen) {
  if (al_list_empty(forms)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(slist), smap, al_reverse(llist), lmap});
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
      return al_cons(nullptr, "Alien-S: expected (struct-layout ...) or (def ...) form");
    } else if (al_eq(al_head(f), al_sym("struct-layout"))) {
      if (standalone_p) {
        return al_cons(nullptr, "Alien-S: struct-layout is not allowed in --standalone-leaves mode");
      } else {
        return xal_let_ok(
          (srec(xal_as_parse_struct(f, smap)))(lseen1(xal_as_reserve_struct_defs(srec, lean_seen))),
          xal_as_scan_forms(
            al_tail(forms),
            standalone_p,
            al_cons(srec, slist),
            al_put(smap, al_at_c<0>(srec), srec),
            llist,
            lmap,
            lseen1
          )
        );
      }
    } else if (al_eq(al_head(f), al_sym("def")) &&
      (xal_proper_list_len(f) >= int64_t{6}) &&
      al_truthy(xal_proper_list_p(al_nth(int64_t{2}, f))) &&
      al_eq(al_nth(int64_t{3}, f), al_sym("->")) &&
      al_eq(al_nth(int64_t{4}, f), al_sym("i64"))) {
      return xal_let_ok(
        (nm(xal_as_check_leaf_name(al_nth(int64_t{1}, f), standalone_p)))(lid(xal_as_lean_def_ident(nm))),
        [&]() -> AlVal {
          if (al_has(lmap, nm)) {
            return al_cons(nullptr, al_cat("Alien-S: duplicate leaf def ", nm));
          } else if (al_has(lean_seen, lid)) {
            return al_cons(nullptr, al_cat("Alien-S: emitted Lean definition collision on ", lid));
          } else {
            return xal_let_ok(
              (params(xal_as_parse_params(al_nth(int64_t{2}, f), standalone_p, {}, int64_t{0}, {})))(ab(xal_as_parse_attrs(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))),
              [&]() -> AlVal {
                const auto lrec = std::vector<AlVal>{nm, params, al_head(ab), al_tail(ab)};
                return xal_as_scan_forms(
                  al_tail(forms),
                  standalone_p,
                  slist,
                  smap,
                  al_cons(lrec, llist),
                  al_put(lmap, nm, lrec),
                  al_put(lean_seen, lid, true)
                );
              }()
            );
          }
        }()
      );
    } else {
      return al_cons(nullptr, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)");
    }
  }
}

/// Pushes let/let* initializer expressions onto a dependency-collection worklist.
// local
[[nodiscard]] std::vector<AlVal> xal_as_push_let_inits(AlVal bs, std::vector<AlVal> stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto b = al_head(bs);
    return xal_as_push_let_inits(
      al_tail(bs),
      al_if((al_is_pair(b) && al_truthy(xal_proper_list_p(b)) && (xal_proper_list_len(b) == int64_t{3})), [&]() { return al_cons(al_nth(int64_t{2}, b), stk); }, [&]() { return stk; })
    );
  }
}

/// Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking.
// local
[[nodiscard]] std::pair<std::vector<std::string>, std::unordered_map<std::string, bool>> xal_as_collect_refs(std::vector<AlVal> stk, std::unordered_map<std::string, bool> cset, std::vector<std::string> clist, std::unordered_map<std::string, bool> sset) {
  if (al_list_empty(stk)) {
    return std::pair<std::vector<std::string>, std::unordered_map<std::string, bool>>{al_reverse(clist), sset};
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(x) && al_truthy(xal_proper_list_p(x)))) {
      return xal_as_collect_refs(rest, cset, clist, sset);
    } else {
      const auto op = al_head(x);
      const auto args = al_tail(x);
      if ((al_eq(op, al_sym("let")) || al_eq(op, al_sym("let*"))) && al_is_pair(args)) {
        return xal_as_collect_refs(
          xal_as_push_let_inits(al_head(args), xal_append_fast(al_tail(args), rest)),
          cset,
          clist,
          sset
        );
      } else if (al_eq(op, al_sym("let-mv")) && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xal_as_collect_refs(xal_append_fast(al_tail(args), rest), cset, clist, sset);
      } else if (al_eq(op, al_sym("call-leaf")) && al_is_pair(args) && al_is_sym(al_head(args))) {
        const auto cnm = al_str(al_head(args));
        const auto ncset = al_put(cset, cnm, true);
        const auto nclist = al_if(al_has(cset, cnm), [&]() { return clist; }, [&]() { return al_cons(cnm, clist); });
        return xal_as_collect_refs(xal_append_fast(al_tail(args), rest), ncset, nclist, sset);
      } else if ((al_eq(op, al_sym("sizeof")) ||
          al_eq(op, al_sym("offsetof")) ||
          al_eq(op, al_sym("field-get")) ||
          al_eq(op, al_sym("field-put!"))) &&
        al_is_pair(args) &&
        al_is_sym(al_head(args))) {
        const auto snm = al_str(al_head(args));
        return xal_as_collect_refs(
          xal_append_fast(al_tail(args), rest),
          cset,
          clist,
          al_put(sset, snm, true)
        );
      } else {
        return xal_as_collect_refs(xal_append_fast(args, rest), cset, clist, sset);
      }
    }
  }
}

/// Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees.
// local
[[nodiscard]] XalRespair xal_as_topo_dfs(std::vector<std::pair<AlSym, std::string>> stk, std::unordered_map<std::string, std::vector<std::string>> edges, std::unordered_map<std::string, std::vector<AlVal>> lmap, std::unordered_map<std::string, AlSym> marks, std::vector<std::string> order) {
  if (al_list_empty(stk)) {
    return al_cons(true, al_cons(marks, order));
  } else {
    const auto top = al_head(stk);
    const auto kind = al_head(top);
    const auto nm = al_tail(top);
    const auto mk = al_map_get_or(marks, nm, nullptr);
    if (al_eq(kind, al_sym("done"))) {
      return xal_as_topo_dfs(
        al_tail(stk),
        edges,
        lmap,
        al_put(marks, nm, al_sym("black")),
        al_cons(nm, order)
      );
    } else if (al_eq(mk, al_sym("gray"))) {
      return al_cons(nullptr, al_cat("Alien-S: recursive call-leaf cycle involving ", nm));
    } else if (al_eq(mk, al_sym("black"))) {
      return xal_as_topo_dfs(al_tail(stk), edges, lmap, marks, order);
    } else if (!(al_has(lmap, nm))) {
      return al_cons(nullptr, al_cat("Alien-S: unknown call-leaf callee ", nm));
    } else {
      const auto cs = al_map_get_or(edges, nm, nullptr);
      return xal_as_topo_dfs(
        xal_as_push_visits(cs, al_cons(al_cons(al_sym("done"), nm), al_tail(stk))),
        edges,
        lmap,
        al_put(marks, nm, al_sym("gray")),
        order
      );
    }
  }
}

/// Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved.
// local
[[nodiscard]] std::vector<std::pair<AlSym, std::string>> xal_as_push_visits(std::vector<std::string> cs, std::vector<std::pair<AlSym, std::string>> stk) {
  if (al_list_empty(cs)) {
    return stk;
  } else {
    return xal_as_push_visits(al_tail(cs), al_cons(al_cons(al_sym("visit"), al_head(cs)), stk));
  }
}

/// Runs topological DFS over all requested root names (or all module leaves), returning callees-first order.
// local
[[nodiscard]] XalRespair xal_as_topo_order(std::vector<std::string> roots, std::unordered_map<std::string, std::vector<std::string>> edges, std::unordered_map<std::string, std::vector<AlVal>> lmap, std::unordered_map<std::string, AlSym> marks, std::vector<std::string> order) {
  if (al_list_empty(roots)) {
    return al_cons(true, al_reverse(order));
  } else {
    const auto r = al_head(roots);
    if (!(al_has(lmap, r))) {
      return al_cons(nullptr, al_cat("Alien-S: unknown --roots leaf ", r));
    } else {
      return xal_let_ok(
        (res(
          xal_as_topo_dfs(
            std::vector<std::pair<AlSym, std::string>>{al_cons(al_sym("visit"), r)},
            edges,
            lmap,
            marks,
            order
          )
        ))(),
        xal_as_topo_order(al_tail(roots), edges, lmap, al_head(res), al_tail(res))
      );
    }
  }
}

/// Builds `(edges . struct-refs)` maps for all scanned raw leaves.
// local
[[nodiscard]] std::pair<std::unordered_map<std::string, std::vector<std::string>>, std::unordered_map<std::string, std::unordered_map<std::string, bool>>> xal_as_build_dep_maps(std::vector<std::vector<AlVal>> llist, std::unordered_map<std::string, std::vector<std::string>> edges, std::unordered_map<std::string, std::unordered_map<std::string, bool>> srefs) {
  if (al_list_empty(llist)) {
    return std::pair<std::unordered_map<std::string, std::vector<std::string>>, std::unordered_map<std::string, std::unordered_map<std::string, bool>>>{edges, srefs};
  } else {
    const auto l = al_head(llist);
    const auto nm = al_at_c<0>(l);
    const auto refs = xal_as_collect_refs(al_at_c<3>(l), {}, {}, {});
    return xal_as_build_dep_maps(
      al_tail(llist),
      al_put(edges, nm, al_head(refs)),
      al_put(srefs, nm, al_tail(refs))
    );
  }
}

/// Collects the union of struct names referenced by the retained leaf list.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_as_union_struct_refs(std::vector<std::string> names, std::unordered_map<std::string, std::unordered_map<std::string, bool>> srefs, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(names)) {
    return acc;
  } else {
    return xal_as_union_struct_refs(
      al_tail(names),
      srefs,
      xal_as_merge_bool_map(al_map_keys(al_map_get_or(srefs, al_head(names), AlMap{})), acc)
    );
  }
}

/// Inserts every key in `ks` into boolean set `acc`.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_as_merge_bool_map(std::vector<std::string> ks, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return xal_as_merge_bool_map(al_tail(ks), al_put(acc, al_head(ks), true));
  }
}

/// Filters struct list to only structs present in `keep-set` when `--roots` shaking is active.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xal_as_filter_structs(std::vector<std::vector<AlVal>> slist, std::unordered_map<std::string, bool> keep, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(slist)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(slist);
    return xal_as_filter_structs(
      al_tail(slist),
      keep,
      al_if(al_has(keep, al_at_c<0>(s)), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  }
}

/// Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`).
// local
[[nodiscard]] XalRespair xal_as_mark_slice(std::vector<AlVal> st, std::string snm, int64_t bit) {
  const auto sk = al_at_c<0>(st);
  const auto old = al_map_get_or(sk, snm, int64_t{0});
  const auto nw = (old | bit);
  if (nw == int64_t{3}) {
    return al_cons(nullptr, al_cat("Alien-S: slice parameter ", snm, " cannot be used for both RAM and MMIO accesses"));
  } else {
    return al_cons(true, std::vector<AlVal>{al_put(sk, snm, nw), al_at_c<1>(st), al_at_c<2>(st), al_at_c<3>(st)});
  }
}

/// Marks `uses-io` and/or `priv` flags on the leaf analysis state vector.
// local
[[nodiscard]] std::vector<AlVal> xal_as_mark_io(std::vector<AlVal> st, bool io_p, bool priv_p) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_or(al_at_c<1>(st), [&]() -> AlVal { return io_p; }),
    al_or(al_at_c<2>(st), [&]() -> AlVal { return priv_p; }),
    al_at_c<3>(st),
  };
}

/// Marks `uses-unchecked` on the leaf analysis state vector.
// local
[[nodiscard]] std::vector<AlVal> xal_as_mark_unchk(std::vector<AlVal> st) {
  return std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st), true};
}

/// Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`).
// local
[[nodiscard]] XalRespair xal_as_env_get(AlVal x, std::unordered_map<std::string, AlSym> env) {
  return xal_let_ok(
    nm(xal_as_valid_name(x))(),
    al_if(al_has(env, nm), [&]() { return al_cons(true, al_cons(nm, al_get(env, nm))); }, [&]() { return al_cons(nullptr, al_cat("Alien-S: unbound name ", nm)); })
  );
}

/// Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true.
// local
[[nodiscard]] XalRespair xal_as_check_slice_arg(AlVal x, std::unordered_map<std::string, AlSym> env, bool need_mut) {
  return xal_let_ok(
    (b(xal_as_env_get(x, env)))(),
    [&]() -> AlVal {
      const auto nm = al_head(b);
      const auto k = al_tail(b);
      if (al_eq(k, al_sym("slice-mut"))) {
        return al_cons(true, nm);
      } else if (al_eq(k, al_sym("slice-ro")) && (!need_mut)) {
        return al_cons(true, nm);
      } else if (need_mut) {
        return al_cons(nullptr, al_cat("Alien-S: expected (slice u8 mut) parameter, got ", nm));
      } else {
        return al_cons(nullptr, al_cat("Alien-S: expected (slice u8) parameter, got ", nm));
      }
    }()
  );
}

/// Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules.
// local
[[nodiscard]] XalRespair xal_as_check_isa_op(AlSym op, AlSym want_kind, std::optional<std::string> isa_oracle) {
  const auto info = xal_as_isa_info(op);
  if (al_list_empty(info)) {
    return al_cons(nullptr, al_cat("Alien-S: unknown ISA intrinsic ", al_str(op)));
  } else if (!(al_eq(al_nth(int64_t{1}, info), want_kind))) {
    return al_cons(nullptr, al_cat("Alien-S: wrong context for ISA intrinsic ", al_str(op)));
  } else if (al_is_null(isa_oracle)) {
    return al_cons(nullptr, al_cat("Alien-S: privileged ISA intrinsic ", al_str(op), " requires --isa-oracle <x86-64|aarch64>"));
  } else if (al_truthy(al_nth(int64_t{4}, info))) {
    return al_cons(nullptr, al_cat("Alien-S: ISA intrinsic ", al_str(op), " is excluded in v1 --isa-oracle"));
  } else if (!(al_equal(al_nth(int64_t{0}, info), isa_oracle))) {
    return al_cons(nullptr, al_cat("Alien-S: ISA intrinsic ", al_str(op), " does not match --isa-oracle ", isa_oracle));
  } else {
    return al_cons(true, info);
  }
}

/// Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`).
// local
[[nodiscard]] XalRespair xal_as_check_sysreg(AlVal sym_arg, std::string dir) {
  if (!(al_is_sym(sym_arg) && (!al_is_null(sym_arg)))) {
    return al_cons(nullptr, "Alien-S: a64-mrs/a64-msr! expects a system register symbol");
  } else {
    const auto nm = al_str(sym_arg);
    const auto info = xal_as_sysreg_info(nm);
    if (al_is_null(info)) {
      return al_cons(nullptr, al_cat("Alien-S: disallowed or unknown AArch64 sysreg ", nm));
    } else if (al_equal(dir, "r") && al_equal(al_tail(info), "wo")) {
      return al_cons(nullptr, al_cat("Alien-S: cannot read write-only AArch64 sysreg ", nm));
    } else if (al_equal(dir, "w") && al_equal(al_tail(info), "ro")) {
      return al_cons(nullptr, al_cat("Alien-S: cannot write read-only AArch64 sysreg ", nm));
    } else {
      return al_cons(true, al_head(info));
    }
  }
}

/// Validates a list of `i64` expressions left-to-right, threading analysis state `st`.
// local
[[nodiscard]] XalRespair xal_as_check_i64_list(std::vector<AlVal> xs, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_list_empty(xs)) {
    return al_cons(true, st);
  } else {
    return xal_let_ok(
      (st1(xal_as_check_expr(al_head(xs), al_sym("i64"), env, ctx, st)))(),
      xal_as_check_i64_list(al_tail(xs), env, ctx, st1)
    );
  }
}

/// Validates a list of `bool` expressions left-to-right, threading analysis state `st`.
// local
[[nodiscard]] XalRespair xal_as_check_bool_list(std::vector<AlVal> xs, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_list_empty(xs)) {
    return al_cons(true, st);
  } else {
    return xal_let_ok(
      (st1(xal_as_check_expr(al_head(xs), al_sym("bool"), env, ctx, st)))(),
      xal_as_check_bool_list(al_tail(xs), env, ctx, st1)
    );
  }
}

/// Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io.
// local
[[nodiscard]] XalRespair xal_as_check_call_args(std::vector<AlVal> args, std::vector<std::vector<AlVal>> cparams, std::unordered_map<std::string, int64_t> cskinds, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::unordered_map<std::string, bool> seen, std::vector<AlVal> st) {
  if (al_list_empty(args) && al_list_empty(cparams)) {
    return al_cons(true, st);
  } else if (al_list_empty(args) || al_list_empty(cparams)) {
    return al_cons(nullptr, "Alien-S: call-leaf argument count mismatch");
  } else {
    const auto a = al_head(args);
    const auto cp = al_head(cparams);
    const auto pnm = al_at_c<0>(cp);
    const auto pk = al_at_c<1>(cp);
    if (al_eq(pk, al_sym("i64"))) {
      return xal_let_ok(
        (st1(xal_as_check_expr(a, al_sym("i64"), env, ctx, st)))(),
        xal_as_check_call_args(al_tail(args), al_tail(cparams), cskinds, env, ctx, seen, st1)
      );
    } else {
      const auto is_mut = al_eq(pk, al_sym("slice-mut"));
      return xal_let_ok(
        (snm(xal_as_check_slice_arg(a, env, al_truthy(is_mut))))(),
        [&]() -> AlVal {
          if (al_has(seen, snm) && (al_truthy(is_mut) || al_truthy(al_get(seen, snm)))) {
            return al_cons(nullptr, al_cat("Alien-S: call-leaf passes same slice twice with mutable access: ", snm));
          } else {
            const auto ckind = al_map_get_or(cskinds, pnm, int64_t{0});
            const auto seen1 = al_put(seen, snm, al_or(is_mut, [&]() -> AlVal { return al_map_get_or(seen, snm, nullptr); }));
            return xal_let_ok(
              (st1(xal_as_mark_slice(st, snm, ckind)))(),
              xal_as_check_call_args(al_tail(args), al_tail(cparams), cskinds, env, ctx, seen1, st1)
            );
          }
        }()
      );
    }
  }
}

/// Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`.
// local
[[nodiscard]] XalRespair xal_as_check_call_leaf(std::vector<AlVal> x, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  const auto standalone_p = al_at_c<0>(ctx);
  const auto analyzed = al_at_c<4>(ctx);
  const auto caller_isr = al_at_c<5>(ctx);
  if (al_truthy(standalone_p)) {
    return al_cons(nullptr, "Alien-S: call-leaf is not allowed in --standalone-leaves mode");
  } else {
    return xal_let_ok(
      (cnm(xal_as_valid_name(al_nth(int64_t{1}, x))))(),
      [&]() -> AlVal {
        if (!(al_has(analyzed, cnm))) {
          return al_cons(nullptr, al_cat("Alien-S: unknown call-leaf callee ", cnm));
        } else {
          const auto cal = al_get(analyzed, cnm);
          const auto cparams = al_at_c<1>(cal);
          const auto cisr = al_at_c<2>(cal);
          const auto cio = al_at_c<4>(cal);
          const auto csk = al_at_c<5>(cal);
          if (al_truthy(caller_isr) && (!al_truthy(cisr))) {
            return al_cons(nullptr, al_cat("Alien-S: ISR leaf cannot call non-ISR leaf ", cnm));
          } else {
            return xal_let_ok(
              (st1(xal_as_check_call_args(al_tail(al_tail(x)), cparams, csk, env, ctx, {}, st)))(),
              al_cons(true, xal_as_mark_io(st1, al_truthy(cio), false))
            );
          }
        }
      }()
    );
  }
}

/// Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression.
// local
[[nodiscard]] XalRespair xal_as_check_mem_expr(std::vector<AlVal> x, AlSym op, int64_t n, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  const auto smap = al_at_c<1>(ctx);
  const auto mmio_model = al_at_c<2>(ctx);
  const auto isa_oracle = al_at_c<3>(ctx);
  const auto model_unchk = al_at_c<6>(ctx);
  if (al_eq(op, al_sym("len")) && (n == int64_t{2})) {
    return xal_let_ok(
      (_snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, false)))(),
      al_cons(true, st)
    );
  } else if (al_eq(op, al_sym("at-unchecked")) && (n == int64_t{3})) {
    if (!al_truthy(model_unchk)) {
      return al_cons(nullptr, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked");
    } else {
      return xal_let_ok(
        (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, false)))(st1(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st)), st2(xal_as_mark_slice(st1, snm, int64_t{1}))),
        al_cons(true, xal_as_mark_unchk(st2))
      );
    }
  } else if ((al_eq(op, al_sym("at")) ||
      al_eq(op, al_sym("load-u16")) ||
      al_eq(op, al_sym("load-u32")) ||
      al_eq(op, al_sym("load-u64")) ||
      al_eq(op, al_sym("atomic-load-acq-u64"))) &&
    (n == int64_t{3})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, false)))(st1(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st))),
      xal_as_mark_slice(st1, snm, int64_t{1})
    );
  } else if (al_eq(op, al_sym("atomic-xadd-u64!")) && (n == int64_t{4})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, true)))(st1(
        xal_as_check_i64_list(
          std::vector<AlVal>{al_nth(int64_t{2}, x), al_nth(int64_t{3}, x)},
          env,
          ctx,
          st
        )
      )),
      xal_as_mark_slice(st1, snm, int64_t{1})
    );
  } else if (al_eq(op, al_sym("atomic-cas-u64!")) && (n == int64_t{5})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, true)))(st1(
        xal_as_check_i64_list(
          std::vector<AlVal>{al_nth(int64_t{2}, x), al_nth(int64_t{3}, x), al_nth(int64_t{4}, x)},
          env,
          ctx,
          st
        )
      )),
      xal_as_mark_slice(st1, snm, int64_t{1})
    );
  } else if ((al_eq(op, al_sym("mmio-load-u8")) ||
      al_eq(op, al_sym("mmio-load-u16")) ||
      al_eq(op, al_sym("mmio-load-u32")) ||
      al_eq(op, al_sym("mmio-load-u64"))) &&
    (n == int64_t{3})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, false)))(st1(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st)), st2(xal_as_mark_slice(st1, snm, int64_t{2}))),
      al_cons(true, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), false))
    );
  } else if (al_eq(op, al_sym("field-get")) && (n == int64_t{5})) {
    if (al_truthy(al_at_c<0>(ctx))) {
      return al_cons(nullptr, "Alien-S: field-get is not allowed in --standalone-leaves mode");
    } else {
      return xal_let_ok(
        (snm(xal_as_valid_name(al_nth(int64_t{1}, x))))(fnm(xal_as_valid_name(al_nth(int64_t{2}, x))), slnm(xal_as_check_slice_arg(al_nth(int64_t{3}, x), env, false))),
        [&]() -> AlVal {
          if (!(al_has(smap, snm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown struct-layout ", snm));
          } else if (!(al_has(al_at_c<5>(al_get(smap, snm)), fnm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown field ", fnm, " in ", snm));
          } else {
            return xal_let_ok(
              (st1(xal_as_check_expr(al_nth(int64_t{4}, x), al_sym("i64"), env, ctx, st)))(),
              xal_as_mark_slice(st1, slnm, int64_t{1})
            );
          }
        }()
      );
    }
  } else {
    return al_cons(nullptr, al_cat("Alien-S: unsupported memory expression ", al_str(op)));
  }
}

/// Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state.
// local
[[nodiscard]] XalRespair xal_as_check_expr(AlVal x, AlSym want, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_is_f64(x)) {
    return al_cons(nullptr, "Alien-S: f64 literals are not supported");
  } else if (al_is_int(x)) {
    if (!(al_eq(want, al_sym("i64")))) {
      return al_cons(nullptr, "Alien-S: expected bool expression, got integer literal");
    } else if ((x < int64_t{-9223372036854775807LL-1}) || (x > int64_t{9223372036854775807LL})) {
      return al_cons(nullptr, "Alien-S: i64 literal out of range");
    } else {
      return al_cons(true, st);
    }
  } else if (al_is_sym(x)) {
    return xal_let_ok(
      (b(xal_as_env_get(x, env)))(),
      [&]() -> AlVal {
        if (!(al_eq(al_tail(b), al_sym("i64")))) {
          return al_cons(nullptr, "Alien-S: a slice is not a scalar; use len or at");
        } else if (!(al_eq(want, al_sym("i64")))) {
          return al_cons(nullptr, "Alien-S: expected bool expression, got i64");
        } else {
          return al_cons(true, st);
        }
      }()
    );
  } else if (!(al_is_pair(x) && al_truthy(xal_proper_list_p(x)) && al_is_sym(al_head(x)))) {
    return al_cons(nullptr, "Alien-S: invalid expression form");
  } else {
    return xal_as_check_expr_form(x, al_head(x), xal_proper_list_len(x), want, env, ctx, st);
  }
}

/// Dispatches compound expression validation by operator head.
// local
[[nodiscard]] XalRespair xal_as_check_expr_form(std::vector<AlVal> x, AlSym op, int64_t n, AlSym want, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_eq(op, al_sym("and")) || al_eq(op, al_sym("or"))) {
    if ((!(al_eq(want, al_sym("bool")))) || (n < int64_t{2})) {
      return al_cons(nullptr, "Alien-S: and/or require bool context and >= 1 operand");
    } else {
      return xal_as_check_bool_list(al_tail(x), env, ctx, st);
    }
  } else if (al_eq(op, al_sym("not"))) {
    if ((!(al_eq(want, al_sym("bool")))) || (!(n == int64_t{2}))) {
      return al_cons(nullptr, "Alien-S: not requires bool context and 1 operand");
    } else {
      return xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, ctx, st);
    }
  } else if (al_eq(op, al_sym("=")) ||
    al_eq(op, al_sym("!=")) ||
    al_eq(op, al_sym("<")) ||
    al_eq(op, al_sym("<=")) ||
    al_eq(op, al_sym(">")) ||
    al_eq(op, al_sym(">=")) ||
    al_eq(op, al_sym("u<")) ||
    al_eq(op, al_sym("u<=")) ||
    al_eq(op, al_sym("u>")) ||
    al_eq(op, al_sym("u>="))) {
    if ((!(al_eq(want, al_sym("bool")))) || (!(n == int64_t{3}))) {
      return al_cons(nullptr, al_cat("Alien-S: comparison ", al_str(op), " requires bool context and 2 operands"));
    } else {
      return xal_as_check_i64_list(
        std::vector<AlVal>{al_nth(int64_t{1}, x), al_nth(int64_t{2}, x)},
        env,
        ctx,
        st
      );
    }
  } else if (!(al_eq(want, al_sym("i64")))) {
    return al_cons(nullptr, al_cat("Alien-S: expected bool expression, got i64 form ", al_str(op)));
  } else if (al_eq(op, al_sym("+")) ||
    al_eq(op, al_sym("-")) ||
    al_eq(op, al_sym("*")) ||
    al_eq(op, al_sym("umulh")) ||
    al_eq(op, al_sym("mulh")) ||
    al_eq(op, al_sym("bit-and")) ||
    al_eq(op, al_sym("bit-or")) ||
    al_eq(op, al_sym("bit-xor")) ||
    al_eq(op, al_sym("shl")) ||
    al_eq(op, al_sym("shr")) ||
    al_eq(op, al_sym("sar"))) {
    if (!(n == int64_t{3})) {
      return al_cons(nullptr, al_cat("Alien-S: binary op ", al_str(op), " requires 2 operands"));
    } else {
      return xal_as_check_i64_list(
        std::vector<AlVal>{al_nth(int64_t{1}, x), al_nth(int64_t{2}, x)},
        env,
        ctx,
        st
      );
    }
  } else if (al_eq(op, al_sym("ctz")) ||
    al_eq(op, al_sym("clz")) ||
    al_eq(op, al_sym("popcnt")) ||
    al_eq(op, al_sym("popcnt-swar")) ||
    al_eq(op, al_sym("bswap64")) ||
    al_eq(op, al_sym("neg")) ||
    al_eq(op, al_sym("bit-not"))) {
    if (!(n == int64_t{2})) {
      return al_cons(nullptr, al_cat("Alien-S: unary op ", al_str(op), " requires 1 operand"));
    } else if (al_eq(op, al_sym("popcnt")) && al_truthy(al_at_c<5>(ctx))) {
      return al_cons(nullptr, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves");
    } else {
      return xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, ctx, st);
    }
  } else if (al_eq(op, al_sym("if"))) {
    if (!(n == int64_t{4})) {
      return al_cons(nullptr, "Alien-S: expression if requires (if cond then else)");
    } else {
      return xal_let_ok(
        (st1(xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, ctx, st)))(st2(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st1))),
        xal_as_check_expr(al_nth(int64_t{3}, x), al_sym("i64"), env, ctx, st2)
      );
    }
  } else if (al_eq(op, al_sym("sizeof")) && (n == int64_t{2})) {
    if (al_truthy(al_at_c<0>(ctx))) {
      return al_cons(nullptr, "Alien-S: sizeof is not allowed in --standalone-leaves mode");
    } else {
      return xal_let_ok(
        (snm(xal_as_valid_name(al_nth(int64_t{1}, x))))(),
        al_if(al_has(al_at_c<1>(ctx), snm), [&]() { return al_cons(true, st); }, [&]() { return al_cons(nullptr, al_cat("Alien-S: unknown struct-layout ", snm)); })
      );
    }
  } else if (al_eq(op, al_sym("offsetof")) && (n == int64_t{3})) {
    if (al_truthy(al_at_c<0>(ctx))) {
      return al_cons(nullptr, "Alien-S: offsetof is not allowed in --standalone-leaves mode");
    } else {
      return xal_let_ok(
        (snm(xal_as_valid_name(al_nth(int64_t{1}, x))))(fnm(xal_as_valid_name(al_nth(int64_t{2}, x)))),
        [&]() -> AlVal {
          if (!(al_has(al_at_c<1>(ctx), snm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown struct-layout ", snm));
          } else if (!(al_has(al_at_c<5>(al_get(al_at_c<1>(ctx), snm)), fnm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown field ", fnm, " in ", snm));
          } else {
            return al_cons(true, st);
          }
        }()
      );
    }
  } else if (al_eq(op, al_sym("call-leaf")) && (n >= int64_t{2})) {
    return xal_as_check_call_leaf(x, env, ctx, st);
  } else if (!al_list_empty(xal_as_isa_info(op))) {
    return xal_as_check_isa_expr(x, op, n, env, ctx, st);
  } else {
    return xal_as_check_mem_expr(x, op, n, env, ctx, st);
  }
}

/// Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`).
// local
[[nodiscard]] XalRespair xal_as_check_isa_expr(std::vector<AlVal> x, AlSym op, int64_t n, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  return xal_let_ok(
    (info(xal_as_check_isa_op(op, al_sym("expr"), al_at_c<3>(ctx))))(),
    [&]() -> AlVal {
      const auto nargs = al_nth(int64_t{2}, info);
      if (!(al_fx_sub(n, int64_t{1}) == nargs)) {
        return al_cons(nullptr, al_cat("Alien-S: wrong operand count for ", al_str(op)));
      } else if (al_eq(op, al_sym("a64-mrs"))) {
        return xal_let_ok(
          (_sr(xal_as_check_sysreg(al_nth(int64_t{1}, x), "r")))(),
          al_cons(true, xal_as_mark_io(st, true, true))
        );
      } else {
        return xal_let_ok(
          (st1(xal_as_check_i64_list(al_tail(x), env, ctx, st)))(),
          al_cons(true, xal_as_mark_io(st1, true, true))
        );
      }
    }()
  );
}

/// Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`.
// local
[[nodiscard]] XalRespair xal_as_check_let_binds(std::vector<AlVal> bs, std::unordered_map<std::string, AlSym> outer, std::unordered_map<std::string, AlSym> benv, std::unordered_map<std::string, bool> seen, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_list_empty(bs)) {
    return al_cons(true, al_cons(benv, st));
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) &&
      al_truthy(xal_proper_list_p(b)) &&
      (xal_proper_list_len(b) == int64_t{3}) &&
      al_eq(al_nth(int64_t{1}, b), al_sym("i64")))) {
      return al_cons(nullptr, "Alien-S: expected (name i64 initializer)");
    } else {
      return xal_let_ok(
        nm(xal_as_valid_name(al_head(b)))(),
        [&]() -> AlVal {
          if (al_has(seen, nm)) {
            return al_cons(nullptr, al_cat("Alien-S: duplicate let binding ", nm));
          } else {
            return xal_let_ok(
              (st1(xal_as_check_expr(al_nth(int64_t{2}, b), al_sym("i64"), outer, ctx, st)))(),
              xal_as_check_let_binds(
                al_tail(bs),
                outer,
                al_put(benv, nm, al_sym("i64")),
                al_put(seen, nm, true),
                ctx,
                st1
              )
            );
          }
        }()
      );
    }
  }
}

/// Validates sequential `let*` bindings and returns `(cons body-env st)`.
// local
[[nodiscard]] XalRespair xal_as_check_letstar_binds(std::vector<AlVal> bs, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  if (al_list_empty(bs)) {
    return al_cons(true, al_cons(env, st));
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) &&
      al_truthy(xal_proper_list_p(b)) &&
      (xal_proper_list_len(b) == int64_t{3}) &&
      al_eq(al_nth(int64_t{1}, b), al_sym("i64")))) {
      return al_cons(nullptr, "Alien-S: expected (name i64 initializer)");
    } else {
      return xal_let_ok(
        nm(xal_as_valid_name(al_head(b)))(st1(xal_as_check_expr(al_nth(int64_t{2}, b), al_sym("i64"), env, ctx, st))),
        xal_as_check_letstar_binds(al_tail(bs), al_put(env, nm, al_sym("i64")), ctx, st1)
      );
    }
  }
}

/// Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form.
// local
[[nodiscard]] XalRespair xal_as_check_mv_binds(std::vector<AlVal> bs, std::unordered_map<std::string, AlSym> env, std::unordered_map<std::string, bool> seen) {
  if (al_list_empty(bs)) {
    return al_cons(true, env);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) &&
      al_truthy(xal_proper_list_p(b)) &&
      (xal_proper_list_len(b) == int64_t{2}) &&
      al_eq(al_nth(int64_t{1}, b), al_sym("i64")))) {
      return al_cons(nullptr, "Alien-S: let-mv binding must be (name i64)");
    } else {
      return xal_let_ok(
        nm(xal_as_valid_name(al_head(b)))(),
        [&]() -> AlVal {
          if (al_has(seen, nm)) {
            return al_cons(nullptr, al_cat("Alien-S: duplicate let-mv binding ", nm));
          } else {
            return xal_as_check_mv_binds(
              al_tail(bs),
              al_put(env, nm, al_sym("i64")),
              al_put(seen, nm, true)
            );
          }
        }()
      );
    }
  }
}

/// Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops).
// local
[[nodiscard]] XalRespair xal_as_check_isa_stmt(std::vector<AlVal> x, AlSym op, int64_t n, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  return xal_let_ok(
    (info(xal_as_check_isa_op(op, al_sym("stmt"), al_at_c<3>(ctx))))(),
    [&]() -> AlVal {
      const auto nargs = al_nth(int64_t{2}, info);
      if (!(al_fx_sub(n, int64_t{1}) == nargs)) {
        return al_cons(nullptr, al_cat("Alien-S: wrong operand count for ", al_str(op)));
      } else if (al_eq(op, al_sym("a64-msr!"))) {
        return xal_let_ok(
          (_sr(xal_as_check_sysreg(al_nth(int64_t{1}, x), "w")))(st1(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st))),
          al_cons(true, al_cons(nullptr, xal_as_mark_io(st1, true, true)))
        );
      } else {
        return xal_let_ok(
          (st1(xal_as_check_i64_list(al_tail(x), env, ctx, st)))(),
          al_cons(true, al_cons(nullptr, xal_as_mark_io(st1, true, true)))
        );
      }
    }()
  );
}

/// Validates a statement list, returning `(cons always-returns-p st)`.
// local
[[nodiscard]] XalRespair xal_as_check_stmts(std::vector<AlVal> xs, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, bool in_loop, bool ret_p, std::vector<AlVal> st) {
  if (al_list_empty(xs)) {
    return al_cons(true, al_cons(ret_p, st));
  } else {
    return xal_let_ok(
      (r(xal_as_check_stmt(al_head(xs), env, ctx, in_loop, st)))(),
      xal_as_check_stmts(
        al_tail(xs),
        env,
        ctx,
        in_loop,
        (ret_p || al_truthy(al_head(r))),
        al_tail(r)
      )
    );
  }
}

/// Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`.
// local
[[nodiscard]] XalRespair xal_as_check_mem_stmt(std::vector<AlVal> x, AlSym op, int64_t n, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, std::vector<AlVal> st) {
  const auto smap = al_at_c<1>(ctx);
  const auto mmio_model = al_at_c<2>(ctx);
  const auto isa_oracle = al_at_c<3>(ctx);
  if ((al_eq(op, al_sym("put!")) ||
      al_eq(op, al_sym("put-u16!")) ||
      al_eq(op, al_sym("put-u32!")) ||
      al_eq(op, al_sym("put-u64!")) ||
      al_eq(op, al_sym("atomic-store-rel-u64!")) ||
      al_eq(op, al_sym("atomic-xadd-u64!"))) &&
    (n == int64_t{4})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, true)))(st1(
        xal_as_check_i64_list(
          std::vector<AlVal>{al_nth(int64_t{2}, x), al_nth(int64_t{3}, x)},
          env,
          ctx,
          st
        )
      ), st2(xal_as_mark_slice(st1, snm, int64_t{1}))),
      al_cons(true, al_cons(nullptr, st2))
    );
  } else if (al_eq(op, al_sym("atomic-cas-u64!")) && (n == int64_t{5})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, true)))(st1(
        xal_as_check_i64_list(
          std::vector<AlVal>{al_nth(int64_t{2}, x), al_nth(int64_t{3}, x), al_nth(int64_t{4}, x)},
          env,
          ctx,
          st
        )
      ), st2(xal_as_mark_slice(st1, snm, int64_t{1}))),
      al_cons(true, al_cons(nullptr, st2))
    );
  } else if ((al_eq(op, al_sym("mmio-put-u8!")) ||
      al_eq(op, al_sym("mmio-put-u16!")) ||
      al_eq(op, al_sym("mmio-put-u32!")) ||
      al_eq(op, al_sym("mmio-put-u64!"))) &&
    (n == int64_t{4})) {
    return xal_let_ok(
      (snm(xal_as_check_slice_arg(al_nth(int64_t{1}, x), env, true)))(st1(
        xal_as_check_i64_list(
          std::vector<AlVal>{al_nth(int64_t{2}, x), al_nth(int64_t{3}, x)},
          env,
          ctx,
          st
        )
      ), st2(xal_as_mark_slice(st1, snm, int64_t{2}))),
      al_cons(true, al_cons(nullptr, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), false)))
    );
  } else if ((al_eq(op, al_sym("fence-acq")) ||
      al_eq(op, al_sym("fence-rel")) ||
      al_eq(op, al_sym("fence-seq"))) &&
    (n == int64_t{1})) {
    return al_cons(true, al_cons(nullptr, xal_as_mark_io(st, xal_as_io_active_p(op, mmio_model, isa_oracle), false)));
  } else if (al_eq(op, al_sym("field-put!")) && (n == int64_t{6})) {
    if (al_truthy(al_at_c<0>(ctx))) {
      return al_cons(nullptr, "Alien-S: field-put! is not allowed in --standalone-leaves mode");
    } else {
      return xal_let_ok(
        (snm(xal_as_valid_name(al_nth(int64_t{1}, x))))(fnm(xal_as_valid_name(al_nth(int64_t{2}, x))), slnm(xal_as_check_slice_arg(al_nth(int64_t{3}, x), env, true))),
        [&]() -> AlVal {
          if (!(al_has(smap, snm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown struct-layout ", snm));
          } else if (!(al_has(al_at_c<5>(al_get(smap, snm)), fnm))) {
            return al_cons(nullptr, al_cat("Alien-S: unknown field ", fnm, " in ", snm));
          } else {
            return xal_let_ok(
              (st1(
                xal_as_check_i64_list(
                  std::vector<AlVal>{al_nth(int64_t{4}, x), al_nth(int64_t{5}, x)},
                  env,
                  ctx,
                  st
                )
              ))(st2(xal_as_mark_slice(st1, slnm, int64_t{1}))),
              al_cons(true, al_cons(nullptr, st2))
            );
          }
        }()
      );
    }
  } else {
    return al_cons(nullptr, al_cat("Alien-S: unsupported statement ", al_str(op)));
  }
}

/// Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`.
// local
[[nodiscard]] XalRespair xal_as_check_stmt(AlVal x, std::unordered_map<std::string, AlSym> env, std::vector<AlVal> ctx, bool in_loop, std::vector<AlVal> st) {
  if (!(al_is_pair(x) && al_truthy(xal_proper_list_p(x)) && al_is_sym(al_head(x)))) {
    return al_cons(nullptr, "Alien-S: expected a statement");
  } else {
    const auto op = al_head(x);
    const auto n = xal_proper_list_len(x);
    if (al_eq(op, al_sym("return")) && (n == int64_t{2})) {
      return xal_let_ok(
        (st1(xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("i64"), env, ctx, st)))(),
        al_cons(true, al_cons(true, st1))
      );
    } else if (al_eq(op, al_sym("set!")) && (n == int64_t{3})) {
      return xal_let_ok(
        (b(xal_as_env_get(al_nth(int64_t{1}, x), env)))(),
        [&]() -> AlVal {
          if (!(al_eq(al_tail(b), al_sym("i64")))) {
            return al_cons(nullptr, "Alien-S: slice parameters cannot be assigned");
          } else {
            return xal_let_ok(
              (st1(xal_as_check_expr(al_nth(int64_t{2}, x), al_sym("i64"), env, ctx, st)))(),
              al_cons(true, al_cons(nullptr, st1))
            );
          }
        }()
      );
    } else if (al_eq(op, al_sym("break")) && (n == int64_t{1})) {
      if (in_loop) {
        return al_cons(true, al_cons(nullptr, st));
      } else {
        return al_cons(nullptr, "Alien-S: break outside while");
      }
    } else if (al_eq(op, al_sym("let")) &&
      (n >= int64_t{3}) &&
      al_truthy(xal_proper_list_p(al_nth(int64_t{1}, x)))) {
      return xal_let_ok(
        (br(xal_as_check_let_binds(al_nth(int64_t{1}, x), env, env, {}, ctx, st)))(),
        xal_as_check_stmts(al_tail(al_tail(x)), al_head(br), ctx, in_loop, false, al_tail(br))
      );
    } else if (al_eq(op, al_sym("let*")) &&
      (n >= int64_t{3}) &&
      al_truthy(xal_proper_list_p(al_nth(int64_t{1}, x)))) {
      return xal_let_ok(
        (br(xal_as_check_letstar_binds(al_nth(int64_t{1}, x), env, ctx, st)))(),
        xal_as_check_stmts(al_tail(al_tail(x)), al_head(br), ctx, in_loop, false, al_tail(br))
      );
    } else if (al_eq(op, al_sym("let-mv")) &&
      (n >= int64_t{4}) &&
      al_truthy(xal_proper_list_p(al_nth(int64_t{1}, x)))) {
      const auto mve = al_nth(int64_t{2}, x);
      if (!(al_is_pair(mve) && al_truthy(xal_proper_list_p(mve)) && al_is_sym(al_head(mve)))) {
        return al_cons(nullptr, "Alien-S: let-mv expects a multi-value ISA intrinsic");
      } else {
        return xal_let_ok(
          (info(xal_as_check_isa_op(al_head(mve), al_sym("mv"), al_at_c<3>(ctx))))(),
          [&]() -> AlVal {
            if (!(al_fx_sub(xal_proper_list_len(mve), int64_t{1}) == al_nth(int64_t{2}, info))) {
              return al_cons(nullptr, al_cat("Alien-S: wrong operand count for ", al_str(al_head(mve))));
            } else if (!(xal_proper_list_len(al_nth(int64_t{1}, x)) == al_nth(int64_t{3}, info))) {
              return al_cons(nullptr, al_cat("Alien-S: wrong let-mv binding count for ", al_str(al_head(mve))));
            } else {
              return xal_let_ok(
                (st1(xal_as_check_i64_list(al_tail(mve), env, ctx, st)))(benv(xal_as_check_mv_binds(al_nth(int64_t{1}, x), env, {}))),
                xal_as_check_stmts(
                  al_tail(al_tail(al_tail(x))),
                  benv,
                  ctx,
                  in_loop,
                  false,
                  xal_as_mark_io(st1, true, true)
                )
              );
            }
          }()
        );
      }
    } else if (al_eq(op, al_sym("if")) && ((n == int64_t{3}) || (n == int64_t{4}))) {
      return xal_let_ok(
        (st1(xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, ctx, st)))(rt(xal_as_check_stmt(al_nth(int64_t{2}, x), env, ctx, in_loop, st1))),
        [&]() -> AlVal {
          if (n == int64_t{4}) {
            return xal_let_ok(
              (re(xal_as_check_stmt(al_nth(int64_t{3}, x), env, ctx, in_loop, al_tail(rt))))(),
              al_cons(true, al_cons(al_and(al_head(rt), [&]() -> AlVal { return al_head(re); }), al_tail(re)))
            );
          } else {
            return al_cons(true, al_cons(nullptr, al_tail(rt)));
          }
        }()
      );
    } else if (al_eq(op, al_sym("while")) && (n >= int64_t{3})) {
      return xal_let_ok(
        (st1(xal_as_check_expr(al_nth(int64_t{1}, x), al_sym("bool"), env, ctx, st)))(rb(xal_as_check_stmts(al_tail(al_tail(x)), env, ctx, true, false, st1))),
        al_cons(true, al_cons(nullptr, al_tail(rb)))
      );
    } else if (al_eq(op, al_sym("progn"))) {
      return xal_as_check_stmts(al_tail(x), env, ctx, in_loop, false, st);
    } else if (!al_list_empty(xal_as_isa_info(op))) {
      return xal_as_check_isa_stmt(x, op, n, env, ctx, st);
    } else {
      return xal_as_check_mem_stmt(x, op, n, env, ctx, st);
    }
  }
}

/// Seeds the initial lexical env map from a leaf's parameter vector list.
// local
[[nodiscard]] std::unordered_map<std::string, AlSym> xal_as_seed_env(std::vector<std::vector<AlVal>> params, std::unordered_map<std::string, AlSym> env) {
  if (al_list_empty(params)) {
    return env;
  } else {
    return xal_as_seed_env(
      al_tail(params),
      al_put(env, al_at_c<0>(al_head(params)), al_at_c<1>(al_head(params)))
    );
  }
}

/// Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag.
// local
[[nodiscard]] std::vector<std::pair<std::string, AlSym>> xal_as_build_mut_slots(std::vector<std::vector<AlVal>> params, std::unordered_map<std::string, int64_t> skinds, std::string mmio_model, bool uses_io, std::vector<std::pair<std::string, AlSym>> acc) {
  if (al_list_empty(params)) {
    return al_reverse(al_if(uses_io, [&]() { return al_cons(al_cons("io", al_sym("io")), acc); }, [&]() { return acc; }));
  } else {
    const auto p = al_head(params);
    const auto pnm = al_at_c<0>(p);
    const auto pk = al_at_c<1>(p);
    const auto sk = al_map_get_or(skinds, pnm, int64_t{0});
    const auto in_mut = (al_eq(pk, al_sym("slice-mut")) &&
      ((sk == int64_t{1}) || ((sk == int64_t{2}) && al_equal(mmio_model, "ram"))));
    return xal_as_build_mut_slots(
      al_tail(params),
      skinds,
      mmio_model,
      uses_io,
      al_if(al_truthy(in_mut), [&]() { return al_cons(al_cons(pnm, al_sym("slice")), acc); }, [&]() { return acc; })
    );
  }
}

/// Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition.
// local
[[nodiscard]] XalRespair xal_as_analyze_leaves(std::vector<std::string> order, std::unordered_map<std::string, std::vector<AlVal>> lmap, std::unordered_map<std::string, std::vector<AlVal>> smap, std::unordered_map<std::string, AlVal> cfg, std::unordered_map<std::string, std::vector<AlVal>> analyzed, std::vector<std::vector<AlVal>> acc, bool any_unchk) {
  if (al_list_empty(order)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), analyzed, any_unchk});
  } else {
    const auto nm = al_head(order);
    const auto raw = al_get(lmap, nm);
    const auto params = al_at_c<1>(raw);
    const auto isr_p = al_at_c<2>(raw);
    const auto body = al_at_c<3>(raw);
    const auto env0 = xal_as_seed_env(params, {});
    const auto standalone_p = al_map_get_or(cfg, "standalone-leaves", nullptr);
    const auto mmio_model = al_map_get_or(cfg, "mmio-model", "trace");
    const auto isa_oracle = al_map_get_or(cfg, "isa-oracle", nullptr);
    const auto model_unchk = al_map_get_or(cfg, "model-unchecked", nullptr);
    const auto ctx = std::vector<AlVal>{
      standalone_p,
      smap,
      mmio_model,
      isa_oracle,
      analyzed,
      isr_p,
      model_unchk,
    };
    const auto st0 = std::vector<AlVal>{AlMap{}, nullptr, nullptr, nullptr};
    return xal_let_ok(
      (res(xal_as_check_stmts(body, env0, ctx, false, false, st0)))(),
      [&]() -> AlVal {
        if (!al_truthy(al_head(res))) {
          return al_cons(nullptr, al_cat("Alien-S: missing return in non-void leaf ", nm));
        } else {
          const auto stf = al_tail(res);
          const auto skinds = al_at_c<0>(stf);
          const auto uses_io = al_at_c<1>(stf);
          const auto priv_p = al_at_c<2>(stf);
          const auto unchk_p = al_at_c<3>(stf);
          const auto mslots = xal_as_build_mut_slots(params, skinds, mmio_model, al_truthy(uses_io), {});
          const auto lrec = std::vector<AlVal>{nm, params, isr_p, body, uses_io, skinds, mslots, priv_p, unchk_p};
          return xal_as_analyze_leaves(
            al_tail(order),
            lmap,
            smap,
            cfg,
            al_put(analyzed, nm, lrec),
            al_cons(lrec, acc),
            (any_unchk || al_truthy(unchk_p))
          );
        }
      }()
    );
  }
}

/// Extracts ordered leaf names from the scanned raw leaf list.
// local
[[nodiscard]] std::vector<std::string> xal_as_raw_leaf_names(std::vector<std::vector<AlVal>> llist, std::vector<std::string> acc) {
  if (al_list_empty(llist)) {
    return al_reverse(acc);
  } else {
    return xal_as_raw_leaf_names(al_tail(llist), al_cons(al_at_c<0>(al_head(llist)), acc));
  }
}

/// Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`.
// local
[[nodiscard]] std::vector<AlVal> xal_as_select_leaves(std::vector<std::string> order, std::unordered_map<std::string, std::vector<AlVal>> analyzed, std::vector<std::vector<AlVal>> acc, std::unordered_map<std::string, std::vector<AlVal>> kmap, bool any_u) {
  if (al_list_empty(order)) {
    return std::vector<AlVal>{al_reverse(acc), kmap, any_u};
  } else {
    const auto nm = al_head(order);
    const auto lrec = al_get(analyzed, nm);
    return xal_as_select_leaves(
      al_tail(order),
      analyzed,
      al_cons(lrec, acc),
      al_put(kmap, nm, lrec),
      (any_u || al_truthy(al_at_c<8>(lrec)))
    );
  }
}

/// Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module.
[[nodiscard]] XalRespair xal_as_analyze_module(std::vector<AlVal> forms, std::unordered_map<std::string, AlVal> cfg) {
  if (al_truthy(xal_has_f64_p(forms))) {
    return al_cons(nullptr, "Alien-S: f64 literals are not supported");
  } else if (al_truthy(xal_has_non_utf8_p(forms))) {
    return al_cons(nullptr, "Alien-S: non-UTF-8 strings or symbols are not supported");
  } else {
    const auto standalone_p = al_map_get_or(cfg, "standalone-leaves", nullptr);
    const auto roots = al_map_get_or(cfg, "roots", nullptr);
    return xal_let_ok(
      (sc(xal_as_scan_forms(forms, al_truthy(standalone_p), {}, {}, {}, {}, {})))(),
      [&]() -> AlVal {
        const auto slist = al_at_c<0>(sc);
        const auto smap = al_at_c<1>(sc);
        const auto llist = al_at_c<2>(sc);
        const auto lmap = al_at_c<3>(sc);
        const auto deps = xal_as_build_dep_maps(llist, {}, {});
        const auto edges = al_head(deps);
        const auto srefs = al_tail(deps);
        const auto all_names = xal_as_raw_leaf_names(llist, {});
        if (al_list_empty(all_names)) {
          return al_cons(nullptr, "Alien-S: module contains no leaf definitions");
        } else {
          return xal_let_ok(
            (full_order(xal_as_topo_order(all_names, edges, lmap, {}, {})))(full_ares(xal_as_analyze_leaves(full_order, lmap, smap, cfg, {}, {}, false))),
            [&]() -> AlVal {
              if (al_is_null(roots)) {
                return al_cons(true, std::vector<AlVal>{
                  slist,
                  smap,
                  al_at_c<0>(full_ares),
                  al_at_c<1>(full_ares),
                  al_at_c<2>(full_ares),
                });
              } else {
                return xal_let_ok(
                  (kept_order(xal_as_topo_order(roots, edges, lmap, {}, {})))(),
                  [&]() -> AlVal {
                    const auto kept_slist = xal_as_filter_structs(slist, xal_as_union_struct_refs(kept_order, srefs, {}), {});
                    const auto kept_smap = xal_as_structs_to_map(kept_slist, {});
                    const auto sel = xal_as_select_leaves(kept_order, al_at_c<1>(full_ares), {}, {}, false);
                    return al_cons(true, std::vector<AlVal>{
                      kept_slist,
                      kept_smap,
                      al_at_c<0>(sel),
                      al_at_c<1>(sel),
                      al_at_c<2>(sel),
                    });
                  }()
                );
              }
            }()
          );
        }
      }()
    );
  }
}

/// Indexes a list of struct records into a name-to-record map.
// local
[[nodiscard]] std::unordered_map<std::string, std::vector<AlVal>> xal_as_structs_to_map(std::vector<std::vector<AlVal>> slist, std::unordered_map<std::string, std::vector<AlVal>> acc) {
  if (al_list_empty(slist)) {
    return acc;
  } else {
    return xal_as_structs_to_map(
      al_tail(slist),
      al_put(acc, al_at_c<0>(al_head(slist)), al_head(slist))
    );
  }
}

