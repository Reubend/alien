// [Alien pure view (cpp) | 60 fns, 0 structs | 0 effectful]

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
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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

[[nodiscard]] AlVal xan_t18_eval_pvec_push_one(auto pv_id, auto x_id, auto pk0, auto xk, auto st, auto exp_k, auto genv);
[[nodiscard]] AlVal xan_t18_map_present_brs(auto sts, auto m_id, auto k_id, auto ref_k, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18_get_or_map_one(auto op, auto ids, auto ks, auto st, auto genv);
[[nodiscard]] AlVal xan_t18_get_or_vec_one(auto op, auto ids, auto ks, auto st, auto genv);
[[nodiscard]] AlVal xan_t18_vref_wrapped_brs(auto sts, auto v_id, auto i_id, auto lid, auto tag, auto ref_k, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18_vref_inbounds_brs(auto sts, auto v_id, auto i_id, auto tag, auto ref_k, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18_get_or_list_one(auto ids, auto ks, auto st, auto genv);
[[nodiscard]] AlVal xan_t18_car_nonempty_brs(auto sts, auto xs_id, auto ref_k, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18_rec_ref_fields(auto fs, auto head, auto ri, auto subj, auto acc);
[[nodiscard]] AlVal xan_t18_rec_ref_preds(auto ps, auto head, auto kacc, auto hacc, bool req, bool nonnil_opt, auto subj, auto acc);

/// True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
/// (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
[[nodiscard]] AlVal xan_t18_ref_container_app_p(auto ty, auto norm_amap, auto tp_set) {
  if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return nullptr;
  } else {
    const auto bs = xan_unbang_type_str(al_head(ty));
    const auto n = xan_proper_list_len(al_tail(ty));
    if ((al_equal(bs, "list") || al_equal(bs, "pvec")) && (n == int64_t{1})) {
      return (!(al_is_null(xan_t12_type_refine_in(al_head(al_tail(ty)), norm_amap, tp_set))));
    } else if (al_equal(bs, "vec") && ((n == int64_t{1}) || (n == int64_t{2}))) {
      return ((!(al_is_null(xan_t12_type_refine_in(al_head(al_tail(ty)), norm_amap, tp_set)))) &&
        ((n == int64_t{1}) ||
          (!(al_truthy(xan_t12_mentions_refine_loop(al_list(al_nth(int64_t{2}, ty)), norm_amap, tp_set))))));
    } else if (al_equal(bs, "map") && (n == int64_t{2})) {
      return ((!(al_truthy(xan_t12_mentions_refine_loop(al_list(al_head(al_tail(ty))), norm_amap, tp_set)))) &&
        (!(al_is_null(xan_t12_type_refine_in(al_nth(int64_t{2}, ty), norm_amap, tp_set)))));
    } else {
      return nullptr;
    }
  }
}

/// Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`.
[[nodiscard]] AlVal xan_t18_expand_container_type(auto ty, auto norm_amap, auto tp_set) {
  const auto bs = xan_unbang_type_str(al_head(ty));
  const auto n = xan_proper_list_len(al_tail(ty));
  if (al_equal(bs, "map") && (n == int64_t{2})) {
    return xan_let_ok(
      (ek(xan_expand_type(al_head(al_tail(ty)), norm_amap, tp_set)))(ev(xan_t12_expand_data_arg(al_nth(int64_t{2}, ty), norm_amap, tp_set))),
      al_cons(true, al_list(al_head(ty), ek, ev))
    );
  } else if (al_equal(bs, "vec") && (n == int64_t{2})) {
    return xan_let_ok(
      (ee(xan_t12_expand_data_arg(al_head(al_tail(ty)), norm_amap, tp_set)))(),
      al_cons(true, al_list(al_head(ty), ee, al_nth(int64_t{2}, ty)))
    );
  } else {
    return xan_let_ok(
      (ee(xan_t12_expand_data_arg(al_head(al_tail(ty)), norm_amap, tp_set)))(),
      al_cons(true, al_list(al_head(ty), ee))
    );
  }
}

/// Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers.
[[nodiscard]] AlVal xan_t18_type_kind_container_elem(auto elem, auto smap, auto dmap, auto tp_bind, auto intarg) {
  const auto ref = al_if(al_truthy(intarg), [&]() { return nullptr; }, [&]() { return xan_t12_fty_ref(elem); });
  if (al_is_null(ref)) {
    return xan_type_kind_in(elem, smap, dmap, tp_bind, true);
  } else {
    const auto bk = xan_type_kind_in(al_head(al_tail(elem)), smap, dmap, tp_bind, nullptr);
    if (al_is_null(bk) || al_truthy(xan_kind_has_any_p(bk))) {
      return nullptr;
    } else {
      return xan_t12_ref_k_make(bk, al_at_c<0>(ref), al_at_c<1>(ref));
    }
  }
}

/// Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil.
[[nodiscard]] AlVal xan_t18_ref_container_elem_ref(auto k) {
  if (!al_is_pair(k)) {
    return nullptr;
  } else if (al_eq(al_head(k), al_sym("list")) ||
    al_eq(al_head(k), al_sym("vec")) ||
    al_eq(al_head(k), al_sym("pvec"))) {
    if (al_truthy(xan_t12_ref_k_p(al_tail(k)))) {
      return al_tail(k);
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(k), al_sym("map")) && al_is_pair(al_tail(k))) {
    if (al_truthy(xan_t12_ref_k_p(al_tail(al_tail(k))))) {
      return al_tail(al_tail(k));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `k` is a non-utd container kind carrying a refined element predicate.
[[nodiscard]] AlVal xan_t18_ref_container_kind_p(auto k) {
  return (!al_is_null(xan_t18_ref_container_elem_ref(k)));
}

/// Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals.
[[nodiscard]] AlVal xan_t18_container_widen_compat_p(auto actual, auto expected) {
  if (al_eq(actual, al_sym("empty-pvec")) &&
    (al_eq(expected, al_sym("pvec")) ||
      (al_is_pair(expected) && al_eq(al_head(expected), al_sym("pvec"))))) {
    return true;
  } else if (al_eq(actual, al_sym("empty-map")) &&
    (al_eq(expected, al_sym("map")) ||
      (al_is_pair(expected) && al_eq(al_head(expected), al_sym("map"))))) {
    return true;
  } else if (!(al_is_pair(actual) && al_is_pair(expected) && al_eq(al_head(actual), al_head(expected)))) {
    return nullptr;
  } else if (al_eq(al_head(actual), al_sym("list")) ||
    al_eq(al_head(actual), al_sym("vec")) ||
    al_eq(al_head(actual), al_sym("pvec"))) {
    return al_and(
      xan_t12_ref_k_p(al_tail(actual)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xan_t12_ref_k_p(al_tail(expected)))),
          [&]() -> AlVal {
            return xan_kind_compat_p(xan_t12_ref_k_base(al_tail(actual)), al_tail(expected));
          }
        );
      }
    );
  } else if (al_eq(al_head(actual), al_sym("map")) &&
    al_is_pair(al_tail(actual)) &&
    al_is_pair(al_tail(expected))) {
    return al_and(
      xan_t12_ref_k_p(al_tail(al_tail(actual))),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xan_t12_ref_k_p(al_tail(al_tail(expected))))),
          [&]() -> AlVal {
            return al_and(
              xan_kind_compat_p(al_head(al_tail(actual)), al_head(al_tail(expected))),
              [&]() -> AlVal {
                return al_and(
                  xan_kind_compat_p(al_head(al_tail(expected)), al_head(al_tail(actual))),
                  [&]() -> AlVal {
                    return xan_kind_compat_p(
                      xan_t12_ref_k_base(al_tail(al_tail(actual))),
                      al_tail(al_tail(expected))
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61).
// local
[[nodiscard]] AlVal xan_t18_elem_base_ok_p(auto vk, auto base_k) {
  return al_and(
    (!al_truthy(xan_utd_p(vk))),
    [&]() -> AlVal {
      return al_or(
        xan_kind_compat_p(vk, base_k),
        [&]() -> AlVal {
          return (al_eq(base_k, al_sym("int")) && al_eq(vk, al_sym("exint")));
        }
      );
    }
  );
}

/// Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates).
[[nodiscard]] AlVal xan_t18_prove_elem_ref(auto ref_k, auto vid, auto vk, auto st, auto genv, auto desc) {
  const auto base_k = xan_t12_ref_k_base(ref_k);
  const auto ref = xan_t12_ref_k_ref(ref_k);
  if (al_truthy(xan_utd_p(vk))) {
    return al_cons(nullptr, al_cat("Unvalidated value cannot satisfy element refinement in ", desc, ": got ", al_str(vk)));
  } else if (!(al_truthy(xan_t18_elem_base_ok_p(vk, base_k)))) {
    return al_cons(nullptr, al_cat("Element type mismatch in ", desc, ": expected ", al_str(base_k), ", got ", al_str(vk)));
  } else {
    return xan_let_ok(
      (s1(al_if(al_eq(base_k, al_sym("int")), [&]() { return xan_vc_prove_range(st, vid, xan_fx_min(), xan_fx_max(), al_cat(desc, " i64 fix61")); }, [&]() { return al_cons(true, st); })))(s2(
        xan_vc_prove_preds_on_st(
          al_at_c<1>(ref),
          al_put(AlMap{}, al_at_c<0>(ref), al_cons(vid, base_k)),
          xan_st_ev_off(s1),
          genv,
          desc
        )
      )),
      al_cons(true, xan_st_ev_restore(s2, s1))
    );
  }
}

/// Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`.
[[nodiscard]] AlVal xan_t18_assume_elem_ref(auto ref_k, auto vid, auto st, auto genv) {
  const auto base_k = xan_t12_ref_k_base(ref_k);
  const auto ref = xan_t12_ref_k_ref(ref_k);
  const auto s1 = al_if(al_eq(base_k, al_sym("int")), [&]() { return xan_st_assume_range(st, vid, xan_fx_min(), xan_fx_max()); }, [&]() { return st; });
  return xan_let_ok(
    (sts(
      xan_vc_assume_preds(
        al_at_c<1>(ref),
        al_put(AlMap{}, al_at_c<0>(ref), al_cons(vid, base_k)),
        al_list(xan_st_ev_off(s1)),
        genv
      )
    ))(),
    al_cons(true, xan_st_ev_restore_list(sts, s1, nullptr))
  );
}

/// Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`.
// local
[[nodiscard]] AlVal xan_t18_prove_ref_on_sts(auto exp_ref, auto eid, auto ek, auto sts, auto genv, auto desc, auto vc_acc, auto cert_acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_cons(vc_acc, cert_acc));
  } else {
    const auto s = al_head(sts);
    return xan_let_ok(
      (s1(xan_t18_prove_elem_ref(exp_ref, eid, ek, s, genv, desc)))(),
      xan_t18_prove_ref_on_sts(
        exp_ref,
        eid,
        ek,
        al_tail(sts),
        genv,
        desc,
        al_fx_add(vc_acc, al_fx_sub(al_at_c<6>(s1), al_at_c<6>(s))),
        al_fx_add(cert_acc, al_fx_sub(al_at_c<7>(s1), al_at_c<7>(s)))
      )
    );
  }
}

/// Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness.
[[nodiscard]] AlVal xan_t18_prove_ref_implies(auto actual_ref, auto exp_ref, auto st, auto genv, auto desc) {
  if (al_equal(actual_ref, exp_ref)) {
    return al_cons(true, st);
  } else {
    const auto ab = xan_t12_ref_k_base(actual_ref);
    const auto eb = xan_t12_ref_k_base(exp_ref);
    if (!(al_truthy(xan_t18_elem_base_ok_p(ab, eb)))) {
      return al_cons(nullptr, al_cat("Container element refinement base mismatch in ", desc, ": expected ", al_str(eb), ", got ", al_str(ab)));
    } else {
      const auto ar = xan_st_alloc_fresh(
        st,
        std::vector<AlVal>{al_sym("var"), "__xan_elem", xan_t12_term_kind_view(ab)}
      );
      const auto eid = al_head(ar);
      return xan_let_ok(
        (sts(xan_t18_assume_elem_ref(actual_ref, eid, al_tail(ar), genv)))(dc(xan_t18_prove_ref_on_sts(exp_ref, eid, ab, sts, genv, desc, int64_t{0}, int64_t{0}))),
        al_cons(true, xan_st_bump_vc(st, al_head(dc), al_tail(dc)))
      );
    }
  }
}

/// Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag.
// local
[[nodiscard]] AlVal xan_t18_known_elem_kind(auto eid, auto fallback_k, auto st) {
  if (al_truthy(xan_t12_ev_utd_arg_p(eid, st))) {
    return xan_utd_kind(fallback_k);
  } else {
    const auto tk = xan_term_kind(eid, al_at_c<1>(st));
    if (al_is_null(tk)) {
      return fallback_k;
    } else {
      return tk;
    }
  }
}

/// Prove `ref-k` on every term ID in a finite element list from a known container construction.
// local
[[nodiscard]] AlVal xan_t18_prove_known_elems(auto eids, auto fallback_k, auto ref_k, auto st, auto genv, auto desc) {
  if (al_is_null(eids)) {
    return al_cons(true, st);
  } else {
    const auto eid = al_head(eids);
    const auto ek = xan_t18_known_elem_kind(eid, fallback_k, st);
    return xan_let_ok(
      (s1(xan_t18_prove_elem_ref(ref_k, eid, ek, st, genv, desc)))(),
      xan_t18_prove_known_elems(al_tail(eids), fallback_k, ref_k, s1, genv, desc)
    );
  }
}

/// Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms.
// local
[[nodiscard]] AlVal xan_t18_walk_known_container(auto vid, auto ak, auto exp_k, auto ref_k, auto st, auto genv, auto desc, auto fuel) {
  if ((fuel <= int64_t{0}) || (!(al_has(al_at_c<1>(st), vid)))) {
    return al_cons(nullptr, al_cat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", al_str(ak)));
  } else {
    const auto d = al_get(al_at_c<1>(st), vid);
    const auto tag = al_at_c<0>(d);
    const auto op = al_if(al_eq(tag, al_sym("app")), [&]() { return al_at_c<1>(d); }, [&]() { return nullptr; });
    const auto cargs = al_if(al_eq(tag, al_sym("app")), [&]() { return al_at_c<2>(d); }, [&]() { return nullptr; });
    const auto base_k = xan_t12_ref_k_base(ref_k);
    const auto nf = al_fx_sub(fuel, int64_t{1});
    if (!(al_eq(tag, al_sym("app")))) {
      return al_cons(nullptr, al_cat("Cannot discharge element refinement in ", desc, ": unknown container of unrefined type ", al_str(ak)));
    } else if (al_eq(al_head(exp_k), al_sym("list")) &&
      al_is_pair(op) &&
      al_eq(al_head(op), al_sym("lit")) &&
      al_eq(al_tail(op), nullptr)) {
      return al_cons(true, st);
    } else if (al_eq(al_head(exp_k), al_sym("list")) &&
      al_eq(op, al_sym("cons")) &&
      (xan_proper_list_len(cargs) == int64_t{2})) {
      const auto hid = al_nth(int64_t{0}, cargs);
      const auto tid = al_nth(int64_t{1}, cargs);
      const auto hk = xan_t18_known_elem_kind(hid, base_k, st);
      return xan_let_ok(
        (s1(xan_t18_prove_elem_ref(ref_k, hid, hk, st, genv, desc)))(),
        xan_t18_walk_known_container(tid, ak, exp_k, ref_k, s1, genv, desc, nf)
      );
    } else if (al_eq(al_head(exp_k), al_sym("list")) &&
      al_eq(op, al_sym("cdr")) &&
      (xan_proper_list_len(cargs) == int64_t{1})) {
      return xan_t18_walk_known_container(al_head(cargs), ak, exp_k, ref_k, st, genv, desc, nf);
    } else if (al_eq(al_head(exp_k), al_sym("vec")) &&
      (al_eq(op, al_sym("vec")) || al_eq(op, al_sym("tuple")))) {
      return xan_t18_prove_known_elems(cargs, base_k, ref_k, st, genv, desc);
    } else if (al_eq(al_head(exp_k), al_sym("vec")) &&
      al_eq(op, al_sym("vec-make")) &&
      (xan_proper_list_len(cargs) == int64_t{2})) {
      return xan_t18_prove_known_elems(
        al_list(al_nth(int64_t{1}, cargs)),
        base_k,
        ref_k,
        st,
        genv,
        desc
      );
    } else if (al_eq(al_head(exp_k), al_sym("vec")) &&
      al_eq(op, al_sym("vec-set")) &&
      (xan_proper_list_len(cargs) == int64_t{3})) {
      return xan_let_ok(
        (s1(
          xan_t18_walk_known_container(
            al_nth(int64_t{0}, cargs),
            ak,
            exp_k,
            ref_k,
            st,
            genv,
            desc,
            nf
          )
        ))(),
        xan_t18_prove_known_elems(
          al_list(al_nth(int64_t{2}, cargs)),
          base_k,
          ref_k,
          s1,
          genv,
          desc
        )
      );
    } else if (al_eq(al_head(exp_k), al_sym("pvec")) && al_eq(op, al_sym("pvec-empty"))) {
      return al_cons(true, st);
    } else if (al_eq(al_head(exp_k), al_sym("pvec")) &&
      al_eq(op, al_sym("pvec-push")) &&
      (xan_proper_list_len(cargs) == int64_t{2})) {
      return xan_let_ok(
        (s1(
          xan_t18_walk_known_container(
            al_nth(int64_t{0}, cargs),
            ak,
            exp_k,
            ref_k,
            st,
            genv,
            desc,
            nf
          )
        ))(),
        xan_t18_prove_known_elems(
          al_list(al_nth(int64_t{1}, cargs)),
          base_k,
          ref_k,
          s1,
          genv,
          desc
        )
      );
    } else if (al_eq(al_head(exp_k), al_sym("pvec")) &&
      al_eq(op, al_sym("pvec-set")) &&
      (xan_proper_list_len(cargs) == int64_t{3})) {
      return xan_let_ok(
        (s1(
          xan_t18_walk_known_container(
            al_nth(int64_t{0}, cargs),
            ak,
            exp_k,
            ref_k,
            st,
            genv,
            desc,
            nf
          )
        ))(),
        xan_t18_prove_known_elems(
          al_list(al_nth(int64_t{2}, cargs)),
          base_k,
          ref_k,
          s1,
          genv,
          desc
        )
      );
    } else if (al_eq(al_head(exp_k), al_sym("map")) && al_eq(op, al_sym("map-empty"))) {
      return al_cons(true, st);
    } else if (al_eq(al_head(exp_k), al_sym("map")) &&
      al_eq(op, al_sym("map-put")) &&
      (xan_proper_list_len(cargs) == int64_t{3})) {
      const auto kk = al_head(al_tail(exp_k));
      const auto ak_k = xan_t18_known_elem_kind(al_nth(int64_t{1}, cargs), al_head(al_tail(exp_k)), st);
      if (!(al_truthy(xan_kind_compat_p(ak_k, kk)))) {
        return al_cons(nullptr, al_cat("Map key type mismatch in ", desc, ": expected ", al_str(kk), ", got ", al_str(ak_k)));
      } else {
        return xan_let_ok(
          (s1(
            xan_t18_walk_known_container(
              al_nth(int64_t{0}, cargs),
              ak,
              exp_k,
              ref_k,
              st,
              genv,
              desc,
              nf
            )
          ))(),
          xan_t18_prove_known_elems(
            al_list(al_nth(int64_t{2}, cargs)),
            base_k,
            ref_k,
            s1,
            genv,
            desc
          )
        );
      }
    } else if (al_eq(al_head(exp_k), al_sym("map")) &&
      al_eq(op, al_sym("map-del")) &&
      (xan_proper_list_len(cargs) == int64_t{2})) {
      return xan_t18_walk_known_container(
        al_nth(int64_t{0}, cargs),
        ak,
        exp_k,
        ref_k,
        st,
        genv,
        desc,
        nf
      );
    } else {
      return al_cons(nullptr, al_cat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", al_str(ak)));
    }
  }
}

/// True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`.
// local
[[nodiscard]] AlVal xan_t18_same_outer_container_p(auto ak, auto exp_k) {
  if (al_eq(al_head(exp_k), al_sym("list"))) {
    return xan_list_kind_p(ak);
  } else if (al_eq(al_head(exp_k), al_sym("vec"))) {
    return al_or(xan_vec_kind_p(ak), [&]() -> AlVal { return xan_tuple_kind_p(ak); });
  } else if (al_eq(al_head(exp_k), al_sym("pvec"))) {
    return (al_eq(ak, al_sym("pvec")) ||
      al_eq(ak, al_sym("empty-pvec")) ||
      (al_is_pair(ak) && al_eq(al_head(ak), al_sym("pvec"))));
  } else if (al_eq(al_head(exp_k), al_sym("map"))) {
    return al_or(
      al_eq(ak, al_sym("empty-map")),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(ak),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_head(ak), al_sym("map")),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(ak)),
                  [&]() -> AlVal {
                    return al_and(
                      xan_kind_compat_p(al_head(al_tail(ak)), al_head(al_tail(exp_k))),
                      [&]() -> AlVal {
                        return xan_kind_compat_p(al_head(al_tail(exp_k)), al_head(al_tail(ak)));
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
  } else {
    return nullptr;
  }
}

/// Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`.
[[nodiscard]] AlVal xan_t18_check_container_arg(auto aid, auto ak, auto pk, auto st, auto genv, auto desc) {
  const auto exp_ref = xan_t18_ref_container_elem_ref(pk);
  if (al_is_null(exp_ref)) {
    return al_cons(true, al_cons(st, ak));
  } else if (al_truthy(xan_utd_p(ak))) {
    return al_cons(nullptr, al_cat("Unvalidated container cannot satisfy refined container ", al_str(pk), " in ", desc));
  } else if (al_equal(ak, pk)) {
    return al_cons(true, al_cons(st, pk));
  } else if (al_eq(al_head(pk), al_sym("list")) &&
    (al_eq(ak, al_sym("empty-list")) || al_eq(ak, al_sym("null")))) {
    return al_cons(true, al_cons(st, pk));
  } else if (al_eq(al_head(pk), al_sym("pvec")) && al_eq(ak, al_sym("empty-pvec"))) {
    return al_cons(true, al_cons(st, pk));
  } else if (al_eq(al_head(pk), al_sym("map")) && al_eq(ak, al_sym("empty-map"))) {
    return al_cons(true, al_cons(st, pk));
  } else if (!(al_truthy(xan_t18_same_outer_container_p(ak, pk)))) {
    return al_cons(nullptr, al_cat("Type mismatch in ", desc, ": expected ", al_str(pk), ", got ", al_str(ak)));
  } else if (al_truthy(xan_t18_ref_container_kind_p(ak))) {
    return xan_let_ok(
      (s1(xan_t18_prove_ref_implies(xan_t18_ref_container_elem_ref(ak), exp_ref, st, genv, desc)))(),
      al_cons(true, al_cons(s1, pk))
    );
  } else {
    return xan_let_ok(
      (s1(xan_t18_walk_known_container(aid, ak, pk, exp_ref, st, genv, desc, int64_t{64})))(),
      al_cons(true, al_cons(s1, pk))
    );
  }
}

/// Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`.
[[nodiscard]] AlVal xan_t18_check_container_args(auto aids, auto aks, auto pkinds, auto st, auto genv, auto fname, auto acc) {
  if (al_is_null(aids) || al_is_null(aks) || al_is_null(pkinds)) {
    return al_cons(true, al_cons(st, xan_append_fast(al_reverse(acc), aks)));
  } else {
    return xan_let_ok(
      (r(
        xan_t18_check_container_arg(
          al_head(aids),
          al_head(aks),
          al_head(pkinds),
          st,
          genv,
          al_cat("call to ", al_str(fname))
        )
      ))(),
      xan_t18_check_container_args(
        al_tail(aids),
        al_tail(aks),
        al_tail(pkinds),
        al_head(r),
        genv,
        fname,
        al_cons(al_tail(r), acc)
      )
    );
  }
}

/// Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`.
[[nodiscard]] AlVal xan_t18_check_container_ret(auto rid, auto rk, auto ret_k, auto st, auto genv, auto nm) {
  const auto eff_ret = xan_unwrap_single_val(ret_k);
  const auto eff_rk = xan_unwrap_single_val(rk);
  if (!al_truthy(xan_t18_ref_container_kind_p(eff_ret))) {
    return al_cons(true, al_cons(st, rk));
  } else {
    return xan_t18_check_container_arg(rid, eff_rk, eff_ret, st, genv, al_cat("return of ", nm));
  }
}

/// Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it.
// local
[[nodiscard]] AlVal xan_t18_mark_utd_elem(auto st, auto eid, auto ek) {
  if (al_truthy(xan_utd_p(ek))) {
    return xan_st_add_ev_fact(st, al_sym("utd-arg"), al_list(eid));
  } else {
    return st;
  }
}

/// Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`.
// local
[[nodiscard]] AlVal xan_t18_mk_cons_br(auto hid, auto tid, auto lk, auto st) {
  const auto ar = xan_st_app(st, "cons", al_sym("cons"), al_list(hid, tid), lk);
  const auto cid = al_head(ar);
  const auto l1 = xan_st_vlen(al_tail(ar), tid);
  const auto l2 = xan_st_vlen(al_tail(l1), cid);
  const auto s3 = xan_st_add_eq_int(
    al_tail(l2),
    xan_lin_sub(
      xan_lin_var(al_head(l2)),
      xan_lin_add(xan_lin_var(al_head(l1)), xan_lin_const(int64_t{1}))
    )
  );
  return std::vector<AlVal>{cid, lk, s3};
}

/// Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind.
[[nodiscard]] AlVal xan_t18_eval_cons_brs(auto brs, auto exp_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto hid = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto tid = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto hk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto tk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    const auto exp_ref = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("list"))), [&]() { return xan_t18_ref_container_elem_ref(exp_k); }, [&]() { return nullptr; });
    const auto tl_ref = al_if((al_is_pair(tk) && al_eq(al_head(tk), al_sym("list"))), [&]() { return xan_t18_ref_container_elem_ref(tk); }, [&]() { return nullptr; });
    if (!al_is_null(exp_ref)) {
      return xan_let_ok(
        (tr(xan_t18_check_container_arg(tid, tk, exp_k, st, genv, "cons tail")))(s2(xan_t18_prove_elem_ref(exp_ref, hid, hk, al_head(tr), genv, "cons element"))),
        xan_t18_eval_cons_brs(
          al_tail(brs),
          exp_k,
          genv,
          al_cons(xan_t18_mk_cons_br(hid, tid, exp_k, s2), acc)
        )
      );
    } else if (!al_is_null(tl_ref)) {
      const auto base_k = xan_t12_ref_k_base(tl_ref);
      const auto widen_exp = (al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("list")) && al_is_null(exp_ref));
      if (al_truthy(widen_exp)) {
        if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(hk), al_tail(exp_k))))) {
          return al_cons(nullptr, al_cat("cons element type mismatch: expected ", al_str(al_tail(exp_k)), ", got ", al_str(hk)));
        } else {
          const auto s0 = xan_t18_mark_utd_elem(st, hid, hk);
          return xan_t18_eval_cons_brs(
            al_tail(brs),
            exp_k,
            genv,
            al_cons(xan_t18_mk_cons_br(hid, tid, exp_k, s0), acc)
          );
        }
      } else {
        const auto pr = xan_t18_prove_elem_ref(tl_ref, hid, hk, st, genv, "cons element");
        if (al_truthy(al_head(pr))) {
          return xan_t18_eval_cons_brs(
            al_tail(brs),
            exp_k,
            genv,
            al_cons(xan_t18_mk_cons_br(hid, tid, tk, al_tail(pr)), acc)
          );
        } else if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(hk), base_k)))) {
          return al_cons(nullptr, al_cat("cons element type mismatch: expected ", al_str(base_k), ", got ", al_str(hk)));
        } else {
          const auto s0 = xan_t18_mark_utd_elem(st, hid, hk);
          return xan_t18_eval_cons_brs(
            al_tail(brs),
            exp_k,
            genv,
            al_cons(xan_t18_mk_cons_br(hid, tid, al_cons(al_sym("list"), base_k), s0), acc)
          );
        }
      }
    } else {
      return xan_let_ok(
        (one(xan_vc_eval_cons_brs(al_list(b), exp_k, nullptr)))(),
        [&]() -> AlVal {
          const auto ob = al_head(one);
          return xan_t18_eval_cons_brs(
            al_tail(brs),
            exp_k,
            genv,
            al_cons(std::vector<AlVal>{
              al_at_c<0>(ob),
              al_at_c<1>(ob),
              xan_t18_mark_utd_elem(al_at_c<2>(ob), hid, hk),
            }, acc)
          );
        }()
      );
    }
  }
}

/// Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`.
// local
[[nodiscard]] AlVal xan_t18_prove_vec_elems(auto aids, auto aks, auto ref_k, auto st, auto genv) {
  if (al_is_null(aids)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (s1(xan_t18_prove_elem_ref(ref_k, al_head(aids), al_head(aks), st, genv, "vec element")))(),
      xan_t18_prove_vec_elems(al_tail(aids), al_tail(aks), ref_k, s1, genv)
    );
  }
}

/// Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_ctor_ref_brs(auto brs, auto target_k, auto ref_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto n = xan_proper_list_len(aids);
    return xan_let_ok(
      (s1(xan_t18_prove_vec_elems(aids, aks, ref_k, st, genv)))(),
      [&]() -> AlVal {
        const auto ar = xan_st_app(s1, "vec", al_sym("vec"), aids, target_k);
        return xan_t18_eval_vec_ctor_ref_brs(
          al_tail(brs),
          target_k,
          ref_k,
          genv,
          al_cons(std::vector<AlVal>{
            al_head(ar),
            target_k,
            xan_st_assume_vlen(al_tail(ar), al_head(ar), n),
          }, acc)
        );
      }()
    );
  }
}

/// Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`.
[[nodiscard]] AlVal xan_t18_eval_vec_ctor_ref(auto args, auto env, auto st, auto genv, auto target_k) {
  const auto ref_k = al_tail(target_k);
  const auto base_k = xan_t12_ref_k_base(ref_k);
  const auto alen = xan_proper_list_len(args);
  return xan_let_ok(
    (ar(xan_vc_eval_args_typed(args, xan_repeat_kind(alen, base_k, nullptr), env, st, genv)))(),
    xan_t18_eval_vec_ctor_ref_brs(ar, target_k, ref_k, genv, nullptr)
  );
}

/// Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_lit_ref_loop(auto els, auto base_k, auto ref_k, auto st, auto genv, auto acc) {
  if (al_is_null(els)) {
    return al_cons(true, al_cons(al_reverse(acc), st));
  } else {
    return xan_let_ok(
      (r(xan_vc_eval_vec_lit_datum(al_head(els), base_k, st)))(s2(
        xan_t18_prove_elem_ref(
          ref_k,
          al_head(r),
          base_k,
          al_tail(r),
          genv,
          "vector literal element"
        )
      )),
      xan_t18_eval_vec_lit_ref_loop(
        al_tail(els),
        base_k,
        ref_k,
        s2,
        genv,
        al_cons(al_head(r), acc)
      )
    );
  }
}

/// Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`.
[[nodiscard]] AlVal xan_t18_eval_vec_lit_ref(auto st, auto els, auto target_k, auto genv) {
  const auto ref_k = al_tail(target_k);
  const auto base_k = xan_t12_ref_k_base(ref_k);
  const auto n = xan_proper_list_len(els);
  return xan_let_ok(
    (er(xan_t18_eval_vec_lit_ref_loop(els, base_k, ref_k, st, genv, nullptr)))(),
    [&]() -> AlVal {
      const auto ar = xan_st_app(al_tail(er), "vec", al_sym("vec"), al_head(er), target_k);
      return al_cons(true, al_list(
        std::vector<AlVal>{
          al_head(ar),
          target_k,
          xan_st_assume_vlen(al_tail(ar), al_head(ar), n),
        }
      ));
    }()
  );
}

/// Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_make_brs(auto brs, auto exp_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto nid = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto vid = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto nk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto vk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    const auto exp_ref = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("vec"))), [&]() { return xan_t18_ref_container_elem_ref(exp_k); }, [&]() { return nullptr; });
    if (!(al_eq(nk, al_sym("int")))) {
      return al_cons(nullptr, al_cat("vec-make size must be i64, got ", al_str(nk)));
    } else {
      return xan_let_ok(
        (s1(xan_vc_prove_range(st, nid, int64_t{0}, int64_t{33554432}, "vec-make length cap")))(),
        [&]() -> AlVal {
          if (!al_is_null(exp_ref)) {
            return xan_let_ok(
              (s2(xan_t18_prove_elem_ref(exp_ref, vid, vk, s1, genv, "vec-make element")))(),
              [&]() -> AlVal {
                const auto ar = xan_st_app(s2, "vec-make", al_sym("vec-make"), al_list(nid, vid), exp_k);
                const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
                const auto s3 = xan_st_add_eq_int(al_tail(lr), xan_lin_sub(xan_lin_var(al_head(lr)), xan_lin_var(nid)));
                return xan_t18_eval_vec_make_brs(
                  al_tail(brs),
                  exp_k,
                  genv,
                  al_cons(std::vector<AlVal>{al_head(ar), exp_k, s3}, acc)
                );
              }()
            );
          } else {
            const auto ek = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("vec"))), [&]() { return al_tail(exp_k); }, [&]() { return xan_strip_utd(vk); });
            const auto rk = al_cons(al_sym("vec"), ek);
            const auto s2 = xan_t18_mark_utd_elem(s1, vid, vk);
            const auto ar = xan_st_app(s2, "vec-make", al_sym("vec-make"), al_list(nid, vid), rk);
            const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
            const auto s3 = xan_st_add_eq_int(al_tail(lr), xan_lin_sub(xan_lin_var(al_head(lr)), xan_lin_var(nid)));
            return xan_t18_eval_vec_make_brs(
              al_tail(brs),
              exp_k,
              genv,
              al_cons(std::vector<AlVal>{al_head(ar), rk, s3}, acc)
            );
          }
        }()
      );
    }
  }
}

/// Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed.
[[nodiscard]] AlVal xan_t18_eval_vec_ref_br(auto v_id, auto i_id, auto ref_k, auto st, auto genv) {
  const auto base_k = xan_t12_ref_k_base(ref_k);
  const auto lr = xan_st_vlen(st, v_id);
  const auto lid = al_head(lr);
  const auto s1 = al_tail(lr);
  return xan_let_ok(
    (r2(xan_vc_prove_le(s1, xan_lin_var_c(i_id, int64_t{-1}), "vec-ref index >= 0")))(r3(xan_vc_prove_le(r2, xan_lin_lt(i_id, lid), "vec-ref index < len"))),
    [&]() -> AlVal {
      const auto ar = xan_st_app(
        r3,
        "vref:vec",
        al_cons(al_sym("vref"), al_sym("vec")),
        al_list(v_id, i_id),
        base_k
      );
      return xan_let_ok(
        (sts(xan_t18_assume_elem_ref(ref_k, al_head(ar), al_tail(ar), genv)))(),
        al_cons(true, xan_vc_sts_to_brs(sts, al_head(ar), base_k, nullptr))
      );
    }()
  );
}

/// Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_ref_brs(auto op, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (!(xan_proper_list_len(ids) == int64_t{2})) {
      return al_cons(nullptr, al_cat(al_str(op), " requires 2 args"));
    } else {
      const auto k0 = al_nth(int64_t{0}, ks);
      const auto k1 = al_nth(int64_t{1}, ks);
      const auto ref_k = al_if((al_is_pair(k0) && al_eq(al_head(k0), al_sym("vec"))), [&]() { return xan_t18_ref_container_elem_ref(k0); }, [&]() { return nullptr; });
      if (!al_is_null(ref_k)) {
        if (!(al_eq(k1, al_sym("int")))) {
          return al_cons(nullptr, al_cat(al_str(op), " requires int index, got ", al_str(k1)));
        } else {
          return xan_let_ok(
            (rbs(
              xan_t18_eval_vec_ref_br(
                al_nth(int64_t{0}, ids),
                al_nth(int64_t{1}, ids),
                ref_k,
                st,
                genv
              )
            ))(),
            xan_t18_eval_vec_ref_brs(op, al_tail(brs), genv, xan_rev_append(rbs, acc))
          );
        }
      } else {
        return xan_let_ok(
          (br(xan_vc_vec_op_ref_br(al_sym("vec-ref"), ids, ks, st, int64_t{2})))(),
          xan_t18_eval_vec_ref_brs(op, al_tail(brs), genv, al_cons(br, acc))
        );
      }
    }
  }
}

/// Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_set_one(auto v_id, auto i_id, auto x_id, auto vk, auto ik, auto xk, auto st, auto genv, auto op) {
  if (!(al_is_pair(vk) && al_eq(al_head(vk), al_sym("vec")))) {
    return al_cons(nullptr, al_cat(al_str(op), " requires parameterized (vec T), got ", al_str(vk)));
  } else if (!(al_eq(ik, al_sym("int")))) {
    return al_cons(nullptr, al_cat(al_str(op), " requires i64 index, got ", al_str(ik)));
  } else {
    const auto ek = al_tail(vk);
    const auto ref_k = xan_t18_ref_container_elem_ref(vk);
    const auto lr = xan_st_vlen(st, v_id);
    const auto lid = al_head(lr);
    const auto s1 = al_tail(lr);
    return xan_let_ok(
      (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, int64_t{-1}), al_cat(al_str(op), " index >= 0"))))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), al_cat(al_str(op), " index < len")))),
      [&]() -> AlVal {
        if (!al_is_null(ref_k)) {
          return xan_let_ok(
            (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, al_cat(al_str(op), " element"))))(),
            [&]() -> AlVal {
              const auto ar = xan_st_app(r3, "vec-set", al_sym("vec-set"), al_list(v_id, i_id, x_id), vk);
              const auto nid = al_head(ar);
              const auto nlr = xan_st_vlen(al_tail(ar), nid);
              const auto s4 = xan_st_add_eq_int(
                al_tail(nlr),
                xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(lid))
              );
              const auto vr = xan_st_app(
                s4,
                "vref:vec",
                al_cons(al_sym("vref"), al_sym("vec")),
                al_list(nid, i_id),
                xan_t12_ref_k_base(ref_k)
              );
              const auto s5 = xan_st_add_teq(al_tail(vr), al_head(vr), x_id);
              return al_cons(true, std::vector<AlVal>{nid, vk, s5});
            }()
          );
        } else if (!(al_truthy(xan_kind_guard_compat_p(xk, ek, true)))) {
          return al_cons(nullptr, al_cat(al_str(op), " element type mismatch: expected ", al_str(ek), ", got ", al_str(xk)));
        } else {
          return xan_let_ok(
            (r3(
              [&]() -> AlVal {
                if (al_eq(xk, al_sym("int")) &&
                  (al_eq(ek, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ek)))) {
                  return xan_vc_prove_range(
                    r2,
                    x_id,
                    xan_fx_min(),
                    xan_fx_max(),
                    al_cat(al_str(op), " i64 fix61")
                  );
                } else {
                  return al_cons(true, r2);
                }
              }()
            ))(),
            [&]() -> AlVal {
              const auto r3b = xan_t18_mark_utd_elem(r3, x_id, xk);
              const auto ar = xan_st_app(r3b, "vec-set", al_sym("vec-set"), al_list(v_id, i_id, x_id), vk);
              const auto nid = al_head(ar);
              const auto nlr = xan_st_vlen(al_tail(ar), nid);
              const auto s4 = xan_st_add_eq_int(
                al_tail(nlr),
                xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(lid))
              );
              return al_cons(true, std::vector<AlVal>{nid, vk, s4});
            }()
          );
        }
      }()
    );
  }
}

/// Evaluate `vec-set` across all argument branches.
// local
[[nodiscard]] AlVal xan_t18_eval_vec_set_brs(auto brs, auto genv, auto op, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (!(xan_proper_list_len(ids) == int64_t{3})) {
      return al_cons(nullptr, al_cat(al_str(op), " requires 3 args"));
    } else {
      return xan_let_ok(
        (br(
          xan_t18_eval_vec_set_one(
            al_nth(int64_t{0}, ids),
            al_nth(int64_t{1}, ids),
            al_nth(int64_t{2}, ids),
            al_nth(int64_t{0}, ks),
            al_nth(int64_t{1}, ks),
            al_nth(int64_t{2}, ks),
            st,
            genv,
            op
          )
        ))(),
        xan_t18_eval_vec_set_brs(al_tail(brs), genv, op, al_cons(br, acc))
      );
    }
  }
}

/// Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds).
// local
[[nodiscard]] AlVal xan_t18_eval_list_op_brs(auto op, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_eq(op, al_sym("car")) || al_eq(op, al_sym("cdr"))) {
      const auto xs_id = al_nth(int64_t{0}, ids);
      const auto lk = al_nth(int64_t{0}, ks);
      const auto ref_k = al_if((al_is_pair(lk) && al_eq(al_head(lk), al_sym("list"))), [&]() { return xan_t18_ref_container_elem_ref(lk); }, [&]() { return nullptr; });
      if (al_is_null(ref_k)) {
        return al_cons(nullptr, al_cat("Unsupported or unmodeled op in verified contract/body: (", al_str(op), " ...)"));
      } else {
        const auto lr = xan_st_vlen(st, xs_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (s2(
            xan_vc_prove_le(
              s1,
              xan_lin_add(xan_lin_var_c(lid, int64_t{-1}), xan_lin_const(int64_t{1})),
              al_cat(al_str(op), " requires non-empty list")
            )
          ))(),
          [&]() -> AlVal {
            const auto d = al_if(al_has(al_at_c<1>(s2), xs_id), [&]() { return al_get(al_at_c<1>(s2), xs_id); }, [&]() { return nullptr; });
            if (al_eq(op, al_sym("car"))) {
              const auto base_k = xan_t12_ref_k_base(ref_k);
              const auto hr = [&]() -> AlVal {
                if ((!al_is_null(d)) &&
                  al_eq(al_at_c<0>(d), al_sym("app")) &&
                  al_eq(al_at_c<1>(d), al_sym("cons"))) {
                  return al_cons(al_nth(int64_t{0}, al_at_c<2>(d)), s2);
                } else {
                  return xan_st_app(s2, "car", al_sym("car"), al_list(xs_id), base_k);
                }
              }();
              return xan_let_ok(
                (sts(xan_t18_assume_elem_ref(ref_k, al_head(hr), al_tail(hr), genv)))(),
                xan_t18_eval_list_op_brs(
                  op,
                  al_tail(brs),
                  genv,
                  xan_rev_append(xan_vc_sts_to_brs(sts, al_head(hr), base_k, nullptr), acc)
                )
              );
            } else {
              const auto tr = [&]() -> AlVal {
                if ((!al_is_null(d)) &&
                  al_eq(al_at_c<0>(d), al_sym("app")) &&
                  al_eq(al_at_c<1>(d), al_sym("cons"))) {
                  return al_cons(al_nth(int64_t{1}, al_at_c<2>(d)), s2);
                } else {
                  return xan_st_app(s2, "cdr", al_sym("cdr"), al_list(xs_id), lk);
                }
              }();
              const auto tid = al_head(tr);
              const auto nlr = xan_st_vlen(al_tail(tr), tid);
              const auto s3 = xan_st_add_eq_int(
                al_tail(nlr),
                xan_lin_sub(
                  xan_lin_var(al_head(nlr)),
                  xan_lin_add(xan_lin_var(lid), xan_lin_const(int64_t{-1}))
                )
              );
              return xan_t18_eval_list_op_brs(
                op,
                al_tail(brs),
                genv,
                al_cons(std::vector<AlVal>{tid, lk, s3}, acc)
              );
            }
          }()
        );
      }
    } else {
      const auto i_id = al_nth(int64_t{0}, ids);
      const auto xs_id = al_nth(int64_t{1}, ids);
      const auto ik = al_nth(int64_t{0}, ks);
      const auto lk = al_nth(int64_t{1}, ks);
      const auto ref_k = al_if((al_is_pair(lk) && al_eq(al_head(lk), al_sym("list"))), [&]() { return xan_t18_ref_container_elem_ref(lk); }, [&]() { return nullptr; });
      if (al_is_null(ref_k)) {
        return al_cons(nullptr, "Unsupported or unmodeled op in verified contract/body: (nth ...)");
      } else if (!(al_eq(ik, al_sym("int")))) {
        return al_cons(nullptr, al_cat("nth requires i64 index, got ", al_str(ik)));
      } else {
        const auto base_k = xan_t12_ref_k_base(ref_k);
        const auto lr = xan_st_vlen(st, xs_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, int64_t{-1}), "nth index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "nth index < len"))),
          [&]() -> AlVal {
            const auto ar = xan_st_app(r2, "nth", al_sym("nth"), al_list(i_id, xs_id), base_k);
            return xan_let_ok(
              (sts(xan_t18_assume_elem_ref(ref_k, al_head(ar), al_tail(ar), genv)))(),
              xan_t18_eval_list_op_brs(
                op,
                al_tail(brs),
                genv,
                xan_rev_append(xan_vc_sts_to_brs(sts, al_head(ar), base_k, nullptr), acc)
              )
            );
          }()
        );
      }
    }
  }
}

/// Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches.
// local
[[nodiscard]] AlVal xan_t18_eval_pvec_op_brs(auto op, auto brs, auto exp_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_eq(op, al_sym("pvec-len"))) {
      const auto pk = al_nth(int64_t{0}, ks);
      if (!(al_eq(pk, al_sym("pvec")) ||
        al_eq(pk, al_sym("empty-pvec")) ||
        (al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec"))))) {
        return al_cons(nullptr, al_cat("pvec-len requires pvec, got ", al_str(pk)));
      } else {
        const auto lr = xan_st_vlen(st, al_nth(int64_t{0}, ids));
        return xan_t18_eval_pvec_op_brs(
          op,
          al_tail(brs),
          exp_k,
          genv,
          al_cons(std::vector<AlVal>{al_head(lr), al_sym("int"), al_tail(lr)}, acc)
        );
      }
    } else if (al_eq(op, al_sym("pvec-ref"))) {
      const auto pv_id = al_nth(int64_t{0}, ids);
      const auto i_id = al_nth(int64_t{1}, ids);
      const auto pk = al_nth(int64_t{0}, ks);
      const auto ik = al_nth(int64_t{1}, ks);
      const auto ref_k = al_if((al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec"))), [&]() { return xan_t18_ref_container_elem_ref(pk); }, [&]() { return nullptr; });
      if (!(al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec")) && al_eq(ik, al_sym("int")))) {
        return al_cons(nullptr, al_cat("pvec-ref requires (pvec T) and i64 index, got ", al_str(pk), " and ", al_str(ik)));
      } else {
        const auto lr = xan_st_vlen(st, pv_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, int64_t{-1}), "pvec-ref index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-ref index < len"))),
          [&]() -> AlVal {
            if (!al_is_null(ref_k)) {
              const auto base_k = xan_t12_ref_k_base(ref_k);
              const auto ar = xan_st_app(
                r2,
                "vref:pvec",
                al_cons(al_sym("vref"), al_sym("pvec")),
                al_list(pv_id, i_id),
                base_k
              );
              return xan_let_ok(
                (sts(xan_t18_assume_elem_ref(ref_k, al_head(ar), al_tail(ar), genv)))(),
                xan_t18_eval_pvec_op_brs(
                  op,
                  al_tail(brs),
                  exp_k,
                  genv,
                  xan_rev_append(xan_vc_sts_to_brs(sts, al_head(ar), base_k, nullptr), acc)
                )
              );
            } else {
              const auto ar = xan_st_app(
                r2,
                "vref:pvec",
                al_cons(al_sym("vref"), al_sym("pvec")),
                al_list(pv_id, i_id),
                al_tail(pk)
              );
              return xan_t18_eval_pvec_op_brs(
                op,
                al_tail(brs),
                exp_k,
                genv,
                al_cons(std::vector<AlVal>{al_head(ar), xan_utd_kind(al_tail(pk)), al_tail(ar)}, acc)
              );
            }
          }()
        );
      }
    } else if (al_eq(op, al_sym("pvec-set"))) {
      const auto pv_id = al_nth(int64_t{0}, ids);
      const auto i_id = al_nth(int64_t{1}, ids);
      const auto x_id = al_nth(int64_t{2}, ids);
      const auto pk = al_nth(int64_t{0}, ks);
      const auto ik = al_nth(int64_t{1}, ks);
      const auto xk = al_nth(int64_t{2}, ks);
      const auto ref_k = al_if((al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec"))), [&]() { return xan_t18_ref_container_elem_ref(pk); }, [&]() { return nullptr; });
      if (!(al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec")) && al_eq(ik, al_sym("int")))) {
        return al_cons(nullptr, al_cat("pvec-set requires (pvec T) and i64 index, got ", al_str(pk)));
      } else {
        const auto lr = xan_st_vlen(st, pv_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, int64_t{-1}), "pvec-set index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-set index < len"))),
          [&]() -> AlVal {
            if (!al_is_null(ref_k)) {
              return xan_let_ok(
                (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, "pvec-set element")))(),
                [&]() -> AlVal {
                  const auto ar = xan_st_app(r3, "pvec-set", al_sym("pvec-set"), al_list(pv_id, i_id, x_id), pk);
                  const auto nid = al_head(ar);
                  const auto nlr = xan_st_vlen(al_tail(ar), nid);
                  const auto s4 = xan_st_add_eq_int(
                    al_tail(nlr),
                    xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(lid))
                  );
                  const auto vr = xan_st_app(
                    s4,
                    "vref:pvec",
                    al_cons(al_sym("vref"), al_sym("pvec")),
                    al_list(nid, i_id),
                    xan_t12_ref_k_base(ref_k)
                  );
                  const auto s5 = xan_st_add_teq(al_tail(vr), al_head(vr), x_id);
                  return xan_t18_eval_pvec_op_brs(
                    op,
                    al_tail(brs),
                    exp_k,
                    genv,
                    al_cons(std::vector<AlVal>{nid, pk, s5}, acc)
                  );
                }()
              );
            } else if (!(al_truthy(xan_kind_guard_compat_p(xk, al_tail(pk), true)))) {
              return al_cons(nullptr, al_cat("pvec-set element type mismatch: expected ", al_str(al_tail(pk)), ", got ", al_str(xk)));
            } else {
              const auto r3 = xan_t18_mark_utd_elem(r2, x_id, xk);
              const auto ar = xan_st_app(r3, "pvec-set", al_sym("pvec-set"), al_list(pv_id, i_id, x_id), pk);
              const auto nid = al_head(ar);
              const auto nlr = xan_st_vlen(al_tail(ar), nid);
              const auto s4 = xan_st_add_eq_int(
                al_tail(nlr),
                xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(lid))
              );
              return xan_t18_eval_pvec_op_brs(
                op,
                al_tail(brs),
                exp_k,
                genv,
                al_cons(std::vector<AlVal>{nid, pk, s4}, acc)
              );
            }
          }()
        );
      }
    } else {
      return xan_let_ok(
        (br(
          xan_t18_eval_pvec_push_one(
            al_nth(int64_t{0}, ids),
            al_nth(int64_t{1}, ids),
            al_nth(int64_t{0}, ks),
            al_nth(int64_t{1}, ks),
            st,
            exp_k,
            genv
          )
        ))(),
        xan_t18_eval_pvec_op_brs(op, al_tail(brs), exp_k, genv, al_cons(br, acc))
      );
    }
  }
}

/// Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements.
// local
[[nodiscard]] AlVal xan_t18_eval_pvec_push_one(auto pv_id, auto x_id, auto pk0, auto xk, auto st, auto exp_k, auto genv) {
  const auto pk = [&]() -> AlVal {
    if (al_eq(pk0, al_sym("empty-pvec")) &&
      al_is_pair(exp_k) &&
      al_eq(al_head(exp_k), al_sym("pvec"))) {
      return exp_k;
    } else if (al_eq(pk0, al_sym("empty-pvec"))) {
      return al_cons(al_sym("pvec"), xan_t12_sym_view(xan_strip_utd(xk)));
    } else {
      return pk0;
    }
  }();
  const auto ref_k = al_if((al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec"))), [&]() { return xan_t18_ref_container_elem_ref(pk); }, [&]() { return nullptr; });
  if (!(al_is_pair(pk) && al_eq(al_head(pk), al_sym("pvec")))) {
    return al_cons(nullptr, al_cat("pvec-push requires pvec, got ", al_str(pk0)));
  } else {
    const auto lr = xan_st_vlen(st, pv_id);
    const auto lid = al_head(lr);
    const auto s1 = al_tail(lr);
    if (!al_is_null(ref_k)) {
      return xan_let_ok(
        (s2(xan_t18_prove_elem_ref(ref_k, x_id, xk, s1, genv, "pvec-push element")))(),
        [&]() -> AlVal {
          const auto ar = xan_st_app(s2, "pvec-push", al_sym("pvec-push"), al_list(pv_id, x_id), pk);
          const auto nid = al_head(ar);
          const auto nlr = xan_st_vlen(al_tail(ar), nid);
          const auto s3 = xan_st_add_eq_int(
            al_tail(nlr),
            xan_lin_sub(
              xan_lin_var(al_head(nlr)),
              xan_lin_add(xan_lin_var(lid), xan_lin_const(int64_t{1}))
            )
          );
          const auto vr = xan_st_app(
            s3,
            "vref:pvec",
            al_cons(al_sym("vref"), al_sym("pvec")),
            al_list(nid, lid),
            xan_t12_ref_k_base(ref_k)
          );
          const auto s4 = xan_st_add_teq(al_tail(vr), al_head(vr), x_id);
          return al_cons(true, std::vector<AlVal>{nid, pk, s4});
        }()
      );
    } else if (!(al_truthy(xan_kind_guard_compat_p(xk, al_tail(pk), true)))) {
      return al_cons(nullptr, al_cat("pvec-push element type mismatch: expected ", al_str(al_tail(pk)), ", got ", al_str(xk)));
    } else {
      const auto s2 = xan_t18_mark_utd_elem(s1, x_id, xk);
      const auto ar = xan_st_app(s2, "pvec-push", al_sym("pvec-push"), al_list(pv_id, x_id), pk);
      const auto nid = al_head(ar);
      const auto nlr = xan_st_vlen(al_tail(ar), nid);
      const auto s3 = xan_st_add_eq_int(
        al_tail(nlr),
        xan_lin_sub(
          xan_lin_var(al_head(nlr)),
          xan_lin_add(xan_lin_var(lid), xan_lin_const(int64_t{1}))
        )
      );
      return al_cons(true, std::vector<AlVal>{nid, pk, s3});
    }
  }
}

/// Check map key compatibility and fix61 bounds when the declared map key type is `i64`.
// local
[[nodiscard]] AlVal xan_t18_check_map_key(auto k_id, auto kk0, auto want_kk, auto st, auto op) {
  if (!(al_truthy(xan_kind_compat_p(kk0, want_kk)))) {
    return al_cons(nullptr, al_cat(al_str(op), " key type mismatch: expected ", al_str(want_kk), ", got ", al_str(kk0)));
  } else if (al_eq(want_kk, al_sym("int"))) {
    return xan_vc_prove_range(
      st,
      k_id,
      xan_fx_min(),
      xan_fx_max(),
      al_cat(al_str(op), " key fix61")
    );
  } else {
    return al_cons(true, st);
  }
}

/// Evaluate `(has m k)` / `(map-has m k)` over map branches.
// local
[[nodiscard]] AlVal xan_t18_eval_map_has_brs(auto op, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto m_id = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto k_id = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto mk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    if (al_eq(mk, al_sym("empty-map"))) {
      return xan_t18_eval_map_has_brs(
        op,
        al_tail(brs),
        al_cons(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), st}, acc)
      );
    } else if (!(al_is_pair(mk) && al_eq(al_head(mk), al_sym("map")) && al_is_pair(al_tail(mk)))) {
      return al_cons(nullptr, al_cat(al_str(op), " requires parameterized (map K V), got ", al_str(mk)));
    } else {
      return xan_let_ok(
        (s1(xan_t18_check_map_key(k_id, kk, al_head(al_tail(mk)), st, op)))(),
        [&]() -> AlVal {
          const auto ar = xan_st_app(s1, "map-has", al_sym("map-has"), al_list(m_id, k_id), al_sym("bool"));
          return xan_t18_eval_map_has_brs(
            op,
            al_tail(brs),
            al_cons(std::vector<AlVal>{al_head(ar), al_sym("bool"), al_tail(ar)}, acc)
          );
        }()
      );
    }
  }
}

/// Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil.
// local
[[nodiscard]] AlVal xan_t18_eval_map_get_brs(auto op, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto m_id = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto k_id = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto mk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    const auto ref_k = al_if((al_is_pair(mk) && al_eq(al_head(mk), al_sym("map"))), [&]() { return xan_t18_ref_container_elem_ref(mk); }, [&]() { return nullptr; });
    if (al_eq(mk, al_sym("empty-map"))) {
      return xan_t18_eval_map_get_brs(
        op,
        al_tail(brs),
        genv,
        al_cons(std::vector<AlVal>{xan_st_false_id(), al_sym("null"), st}, acc)
      );
    } else if (al_is_null(ref_k)) {
      return al_cons(nullptr, al_cat("Unsupported or unmodeled op in verified contract/body: (", al_str(op), " ...)"));
    } else {
      return xan_let_ok(
        (s1(xan_t18_check_map_key(k_id, kk, al_head(al_tail(mk)), st, op)))(),
        [&]() -> AlVal {
          const auto hr = xan_st_app(s1, "map-has", al_sym("map-has"), al_list(m_id, k_id), al_sym("bool"));
          const auto hid = al_head(hr);
          const auto s2 = al_tail(hr);
          const auto st_p = xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id());
          const auto st_a = xan_st_add_teq(s2, hid, xan_st_false_id());
          return xan_let_ok(
            (ps(xan_vc_prune_states(al_list(st_p), nullptr)))(as(xan_vc_prune_states(al_list(st_a), nullptr)), pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, nullptr))),
            [&]() -> AlVal {
              const auto abrs = xan_vc_sts_to_brs(as, xan_st_false_id(), al_sym("null"), nullptr);
              return xan_t18_eval_map_get_brs(
                op,
                al_tail(brs),
                genv,
                xan_rev_append(xan_append_fast(pbrs, abrs), acc)
              );
            }()
          );
        }()
      );
    }
  }
}

/// On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`.
// local
[[nodiscard]] AlVal xan_t18_map_present_brs(auto sts, auto m_id, auto k_id, auto ref_k, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto base_k = xan_t12_ref_k_base(ref_k);
    const auto vr = xan_st_app(al_head(sts), "map-get", al_sym("map-get"), al_list(m_id, k_id), base_k);
    return xan_let_ok(
      (asts(xan_t18_assume_elem_ref(ref_k, al_head(vr), al_tail(vr), genv)))(),
      xan_t18_map_present_brs(
        al_tail(sts),
        m_id,
        k_id,
        ref_k,
        genv,
        xan_rev_append(xan_vc_sts_to_brs(asts, al_head(vr), base_k, nullptr), acc)
      )
    );
  }
}

/// Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors).
// local
[[nodiscard]] AlVal xan_t18_eval_put_brs(auto op, auto brs, auto exp_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto m_id = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto k_id = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto v_id = al_nth(int64_t{2}, al_at_c<0>(b));
    const auto mk0 = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto vk = al_nth(int64_t{2}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    if (al_eq(op, al_sym("put")) && al_is_pair(mk0) && al_eq(al_head(mk0), al_sym("vec"))) {
      return xan_let_ok(
        (br(xan_t18_eval_vec_set_one(m_id, k_id, v_id, mk0, kk, vk, st, genv, op)))(),
        xan_t18_eval_put_brs(op, al_tail(brs), exp_k, genv, al_cons(br, acc))
      );
    } else {
      const auto mk = [&]() -> AlVal {
        if (al_eq(mk0, al_sym("empty-map")) &&
          al_is_pair(exp_k) &&
          al_eq(al_head(exp_k), al_sym("map"))) {
          return exp_k;
        } else if (al_eq(mk0, al_sym("empty-map"))) {
          return al_cons(al_sym("map"), al_cons(xan_t12_sym_view(xan_strip_utd(kk)), xan_t12_sym_view(xan_strip_utd(vk))));
        } else {
          return mk0;
        }
      }();
      const auto ref_k = al_if((al_is_pair(mk) && al_eq(al_head(mk), al_sym("map"))), [&]() { return xan_t18_ref_container_elem_ref(mk); }, [&]() { return nullptr; });
      if (!(al_is_pair(mk) && al_eq(al_head(mk), al_sym("map")) && al_is_pair(al_tail(mk)))) {
        return al_cons(nullptr, al_cat(al_str(op), " requires parameterized (map K V) or (vec T), got ", al_str(mk0)));
      } else {
        return xan_let_ok(
          (s1(xan_t18_check_map_key(k_id, kk, al_head(al_tail(mk)), st, op)))(),
          [&]() -> AlVal {
            if (!al_is_null(ref_k)) {
              return xan_let_ok(
                (s2(xan_t18_prove_elem_ref(ref_k, v_id, vk, s1, genv, al_cat(al_str(op), " map value"))))(),
                [&]() -> AlVal {
                  const auto ar = xan_st_app(s2, "map-put", al_sym("map-put"), al_list(m_id, k_id, v_id), mk);
                  const auto nid = al_head(ar);
                  const auto hr = xan_st_app(
                    al_tail(ar),
                    "map-has",
                    al_sym("map-has"),
                    al_list(nid, k_id),
                    al_sym("bool")
                  );
                  const auto s3 = xan_st_add_tne(
                    xan_st_add_teq(al_tail(hr), al_head(hr), xan_st_true_id()),
                    al_head(hr),
                    xan_st_false_id()
                  );
                  const auto vr = xan_st_app(
                    s3,
                    "map-get",
                    al_sym("map-get"),
                    al_list(nid, k_id),
                    xan_t12_ref_k_base(ref_k)
                  );
                  const auto s4 = xan_st_add_teq(al_tail(vr), al_head(vr), v_id);
                  return xan_t18_eval_put_brs(
                    op,
                    al_tail(brs),
                    exp_k,
                    genv,
                    al_cons(std::vector<AlVal>{nid, mk, s4}, acc)
                  );
                }()
              );
            } else if (!(al_truthy(xan_kind_guard_compat_p(vk, al_tail(al_tail(mk)), true)))) {
              return al_cons(nullptr, al_cat(al_str(op), " map value type mismatch: expected ", al_str(al_tail(al_tail(mk))), ", got ", al_str(vk)));
            } else {
              const auto s2 = xan_t18_mark_utd_elem(s1, v_id, vk);
              const auto ar = xan_st_app(s2, "map-put", al_sym("map-put"), al_list(m_id, k_id, v_id), mk);
              return xan_t18_eval_put_brs(
                op,
                al_tail(brs),
                exp_k,
                genv,
                al_cons(std::vector<AlVal>{al_head(ar), mk, al_tail(ar)}, acc)
              );
            }
          }()
        );
      }
    }
  }
}

/// Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant.
// local
[[nodiscard]] AlVal xan_t18_eval_del_brs(auto op, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto m_id = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto k_id = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto mk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    if (!(al_is_pair(mk) &&
      al_eq(al_head(mk), al_sym("map")) &&
      al_is_pair(al_tail(mk)) &&
      al_truthy(xan_t18_ref_container_kind_p(mk)))) {
      return al_cons(nullptr, al_cat("Unsupported or unmodeled op in verified contract/body: (", al_str(op), " ...)"));
    } else {
      return xan_let_ok(
        (s1(xan_t18_check_map_key(k_id, kk, al_head(al_tail(mk)), st, op)))(),
        [&]() -> AlVal {
          const auto ar = xan_st_app(s1, "map-del", al_sym("map-del"), al_list(m_id, k_id), mk);
          const auto nid = al_head(ar);
          const auto hr = xan_st_app(
            al_tail(ar),
            "map-has",
            al_sym("map-has"),
            al_list(nid, k_id),
            al_sym("bool")
          );
          const auto s2 = xan_st_add_teq(al_tail(hr), al_head(hr), xan_st_false_id());
          return xan_t18_eval_del_brs(op, al_tail(brs), al_cons(std::vector<AlVal>{nid, mk, s2}, acc));
        }()
      );
    }
  }
}

/// Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict.
// local
[[nodiscard]] AlVal xan_t18_desugar_map_lit(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    return xan_t18_desugar_map_lit(
      al_tail(al_tail(args)),
      al_list(al_sym("map-put"), acc, al_head(args), al_head(al_tail(args)))
    );
  }
}

/// Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers.
[[nodiscard]] AlVal xan_t18_eval_get_or_ref(auto op, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_eq(op, al_sym("map-get-or")) || al_eq(op, al_sym("get-or"))) {
      return xan_let_ok(
        (rbs(xan_t18_get_or_map_one(op, ids, ks, st, genv)))(),
        xan_t18_eval_get_or_ref(op, al_tail(brs), genv, xan_rev_append(rbs, acc))
      );
    } else if (al_eq(op, al_sym("vec-get-or")) || al_eq(op, al_sym("pvec-get-or"))) {
      return xan_let_ok(
        (rbs(xan_t18_get_or_vec_one(op, ids, ks, st, genv)))(),
        xan_t18_eval_get_or_ref(op, al_tail(brs), genv, xan_rev_append(rbs, acc))
      );
    } else {
      return xan_let_ok(
        (rbs(xan_t18_get_or_list_one(ids, ks, st, genv)))(),
        xan_t18_eval_get_or_ref(op, al_tail(brs), genv, xan_rev_append(rbs, acc))
      );
    }
  }
}

/// Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`.
// local
[[nodiscard]] AlVal xan_t18_get_or_map_one(auto op, auto ids, auto ks, auto st, auto genv) {
  if (!(xan_proper_list_len(ids) == int64_t{3})) {
    return al_cons(nullptr, al_cat(al_str(op), " requires 3 args"));
  } else {
    const auto m_id = al_nth(int64_t{0}, ids);
    const auto k_id = al_nth(int64_t{1}, ids);
    const auto d_id = al_nth(int64_t{2}, ids);
    const auto mk = al_nth(int64_t{0}, ks);
    const auto kk = al_nth(int64_t{1}, ks);
    const auto dk = al_nth(int64_t{2}, ks);
    const auto ref_k = xan_t18_ref_container_elem_ref(mk);
    if (al_is_null(ref_k)) {
      return xan_vc_eval_safe_stdlib(op, al_list(std::vector<AlVal>{ids, ks, st}), nullptr);
    } else if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k))))) {
      return al_cons(nullptr, al_cat(al_str(op), " default type mismatch"));
    } else {
      return xan_let_ok(
        (s1(xan_t18_check_map_key(k_id, kk, al_head(al_tail(mk)), st, op)))(),
        [&]() -> AlVal {
          const auto hr = xan_st_app(s1, "map-has", al_sym("map-has"), al_list(m_id, k_id), al_sym("bool"));
          const auto hid = al_head(hr);
          const auto s2 = al_tail(hr);
          const auto st_p = xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id());
          const auto st_a = xan_st_add_teq(s2, hid, xan_st_false_id());
          return xan_let_ok(
            (ps(xan_vc_prune_states(al_list(st_p), nullptr)))(as(xan_vc_prune_states(al_list(st_a), nullptr)), pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, nullptr))),
            al_cons(true, xan_append_fast(pbrs, xan_vc_sts_to_brs(as, d_id, dk, nullptr)))
          );
        }()
      );
    }
  }
}

/// Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
/// `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
// local
[[nodiscard]] AlVal xan_t18_get_or_vec_one(auto op, auto ids, auto ks, auto st, auto genv) {
  if (!(xan_proper_list_len(ids) == int64_t{3})) {
    return al_cons(nullptr, al_cat(al_str(op), " requires 3 args"));
  } else {
    const auto v_id = al_nth(int64_t{0}, ids);
    const auto i_id = al_nth(int64_t{1}, ids);
    const auto d_id = al_nth(int64_t{2}, ids);
    const auto vk = al_nth(int64_t{0}, ks);
    const auto ik = al_nth(int64_t{1}, ks);
    const auto dk = al_nth(int64_t{2}, ks);
    const auto tag = (al_eq(op, al_sym("vec-get-or")) ? al_sym("vec") : al_sym("pvec"));
    const auto ref_k = al_if((al_is_pair(vk) && al_eq(al_head(vk), tag)), [&]() { return xan_t18_ref_container_elem_ref(vk); }, [&]() { return nullptr; });
    if (al_is_null(ref_k)) {
      return xan_vc_eval_safe_stdlib(op, al_list(std::vector<AlVal>{ids, ks, st}), nullptr);
    } else if (!(al_eq(ik, al_sym("int")))) {
      return al_cons(nullptr, al_cat(al_str(op), " requires i64 index"));
    } else if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k))))) {
      return al_cons(nullptr, al_cat(al_str(op), " default type mismatch"));
    } else {
      const auto lr = xan_st_vlen(st, v_id);
      const auto lid = al_head(lr);
      const auto s1 = al_tail(lr);
      const auto st_in = xan_st_add_le(
        xan_st_add_le(s1, xan_lin_var_c(i_id, int64_t{-1})),
        xan_lin_lt(i_id, lid)
      );
      const auto st_wr = xan_st_add_le(
        xan_st_add_le(s1, xan_lin_add(xan_lin_var(i_id), xan_lin_const(int64_t{1}))),
        xan_lin_add(xan_lin_var_c(i_id, int64_t{-1}), xan_lin_var_c(lid, int64_t{-1}))
      );
      const auto st_lo = xan_st_add_le(
        s1,
        xan_lin_add(xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)), xan_lin_const(int64_t{1}))
      );
      const auto st_hi = xan_st_add_le(s1, xan_lin_diff(lid, i_id));
      return xan_let_ok(
        (ins(xan_vc_prune_states(al_list(st_in), nullptr)))(wrs(xan_vc_prune_states(al_list(st_wr), nullptr)), outs(xan_vc_prune_states(al_list(st_lo, st_hi), nullptr)), ibrs(xan_t18_vref_inbounds_brs(ins, v_id, i_id, tag, ref_k, genv, nullptr)), wbrs(xan_t18_vref_wrapped_brs(wrs, v_id, i_id, lid, tag, ref_k, genv, nullptr))),
        al_cons(true, xan_append_fast(ibrs, xan_append_fast(wbrs, xan_vc_sts_to_brs(outs, d_id, dk, nullptr))))
      );
    }
  }
}

/// On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`.
// local
[[nodiscard]] AlVal xan_t18_vref_wrapped_brs(auto sts, auto v_id, auto i_id, auto lid, auto tag, auto ref_k, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto base_k = xan_t12_ref_k_base(ref_k);
    const auto arw = xan_st_alloc_fresh(
      al_head(sts),
      std::vector<AlVal>{al_sym("var"), "__xan_widx", al_sym("int")}
    );
    const auto wid = al_head(arw);
    const auto s1 = xan_st_add_eq_int(
      al_tail(arw),
      xan_lin_sub(xan_lin_var(wid), xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)))
    );
    const auto wc = xan_vc_known_const(wid, al_at_c<3>(s1));
    const auto ir = al_if(al_is_null(wc), [&]() { return al_cons(wid, s1); }, [&]() { return xan_st_int_const(s1, wc); });
    const auto vr = xan_st_app(
      al_tail(ir),
      al_cat("vref:", al_str(tag)),
      al_cons(al_sym("vref"), tag),
      al_list(v_id, al_head(ir)),
      base_k
    );
    return xan_let_ok(
      (asts(xan_t18_assume_elem_ref(ref_k, al_head(vr), al_tail(vr), genv)))(),
      xan_t18_vref_wrapped_brs(
        al_tail(sts),
        v_id,
        i_id,
        lid,
        tag,
        ref_k,
        genv,
        xan_rev_append(xan_vc_sts_to_brs(asts, al_head(vr), base_k, nullptr), acc)
      )
    );
  }
}

/// On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`.
// local
[[nodiscard]] AlVal xan_t18_vref_inbounds_brs(auto sts, auto v_id, auto i_id, auto tag, auto ref_k, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto base_k = xan_t12_ref_k_base(ref_k);
    const auto vr = xan_st_app(
      al_head(sts),
      al_cat("vref:", al_str(tag)),
      al_cons(al_sym("vref"), tag),
      al_list(v_id, i_id),
      base_k
    );
    return xan_let_ok(
      (asts(xan_t18_assume_elem_ref(ref_k, al_head(vr), al_tail(vr), genv)))(),
      xan_t18_vref_inbounds_brs(
        al_tail(sts),
        v_id,
        i_id,
        tag,
        ref_k,
        genv,
        xan_rev_append(xan_vc_sts_to_brs(asts, al_head(vr), base_k, nullptr), acc)
      )
    );
  }
}

/// Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`.
// local
[[nodiscard]] AlVal xan_t18_get_or_list_one(auto ids, auto ks, auto st, auto genv) {
  if (!(xan_proper_list_len(ids) == int64_t{2})) {
    return al_cons(nullptr, "list-head-or requires 2 args");
  } else {
    const auto xs_id = al_nth(int64_t{0}, ids);
    const auto d_id = al_nth(int64_t{1}, ids);
    const auto lk = al_nth(int64_t{0}, ks);
    const auto dk = al_nth(int64_t{1}, ks);
    const auto ref_k = al_if((al_is_pair(lk) && al_eq(al_head(lk), al_sym("list"))), [&]() { return xan_t18_ref_container_elem_ref(lk); }, [&]() { return nullptr; });
    if (al_is_null(ref_k)) {
      return xan_vc_eval_safe_stdlib(
        al_sym("list-head-or"),
        al_list(std::vector<AlVal>{ids, ks, st}),
        nullptr
      );
    } else if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k))))) {
      return al_cons(nullptr, "list-head-or default type mismatch");
    } else {
      const auto lr = xan_st_vlen(st, xs_id);
      const auto lid = al_head(lr);
      const auto s1 = al_tail(lr);
      const auto st_ne = xan_st_add_le(
        s1,
        xan_lin_add(xan_lin_var_c(lid, int64_t{-1}), xan_lin_const(int64_t{1}))
      );
      const auto st_em = xan_st_add_eq_int(s1, xan_lin_var(lid));
      return xan_let_ok(
        (nes(xan_vc_prune_states(al_list(st_ne), nullptr)))(ems(xan_vc_prune_states(al_list(st_em), nullptr)), nbrs(xan_t18_car_nonempty_brs(nes, xs_id, ref_k, genv, nullptr))),
        al_cons(true, xan_append_fast(nbrs, xan_vc_sts_to_brs(ems, d_id, dk, nullptr)))
      );
    }
  }
}

/// On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`.
// local
[[nodiscard]] AlVal xan_t18_car_nonempty_brs(auto sts, auto xs_id, auto ref_k, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto base_k = xan_t12_ref_k_base(ref_k);
    const auto cr = xan_st_app(al_head(sts), "car", al_sym("car"), al_list(xs_id), base_k);
    return xan_let_ok(
      (asts(xan_t18_assume_elem_ref(ref_k, al_head(cr), al_tail(cr), genv)))(),
      xan_t18_car_nonempty_brs(
        al_tail(sts),
        xs_id,
        ref_k,
        genv,
        xan_rev_append(xan_vc_sts_to_brs(asts, al_head(cr), base_k, nullptr), acc)
      )
    );
  }
}

/// Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`.
[[nodiscard]] AlVal xan_t18_eval_op(auto hd, auto args, auto alen, auto env, auto st, auto genv, auto exp_k) {
  if (al_eq(hd, al_sym("vec-ref")) || al_eq(hd, al_sym("at"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_t18_eval_vec_ref_brs(hd, ar, genv, nullptr)
    );
  } else if (al_eq(hd, al_sym("vec-make"))) {
    if (!(alen == int64_t{2})) {
      return al_cons(nullptr, "vec-make requires 2 args");
    } else {
      const auto ref_k = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("vec"))), [&]() { return xan_t18_ref_container_elem_ref(exp_k); }, [&]() { return nullptr; });
      const auto ek = al_if(al_is_null(ref_k), [&]() { return nullptr; }, [&]() { return xan_t12_ref_k_base(ref_k); });
      return xan_let_ok(
        (ar(xan_vc_eval_args_typed(args, al_list(al_sym("int"), ek), env, st, genv)))(),
        xan_t18_eval_vec_make_brs(ar, exp_k, genv, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("vec-set"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_t18_eval_vec_set_brs(ar, genv, hd, nullptr)
    );
  } else if (al_eq(hd, al_sym("car")) || al_eq(hd, al_sym("cdr"))) {
    if (!(alen == int64_t{1})) {
      return al_cons(nullptr, al_cat(al_str(hd), " requires 1 arg"));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_list_op_brs(hd, ar, genv, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("nth"))) {
    if (!(alen == int64_t{2})) {
      return al_cons(nullptr, "nth requires 2 args");
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_list_op_brs(hd, ar, genv, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("pvec-empty"))) {
    if (!(alen == int64_t{0})) {
      return al_cons(nullptr, "pvec-empty takes 0 args");
    } else {
      const auto pk = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("pvec"))), [&]() { return exp_k; }, [&]() { return al_sym("empty-pvec"); });
      const auto ar = xan_st_app(st, "pvec-empty", al_sym("pvec-empty"), nullptr, pk);
      return al_cons(true, al_list(
        std::vector<AlVal>{
          al_head(ar),
          pk,
          xan_st_assume_vlen(al_tail(ar), al_head(ar), int64_t{0}),
        }
      ));
    }
  } else if (al_eq(hd, al_sym("pvec-len")) ||
    al_eq(hd, al_sym("pvec-ref")) ||
    al_eq(hd, al_sym("pvec-set")) ||
    al_eq(hd, al_sym("pvec-push"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_t18_eval_pvec_op_brs(hd, ar, exp_k, genv, nullptr)
    );
  } else if (al_eq(hd, al_sym("make-map"))) {
    if (!(alen == int64_t{0})) {
      return al_cons(nullptr, "make-map takes 0 args");
    } else {
      const auto mk = al_if((al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("map"))), [&]() { return exp_k; }, [&]() { return al_sym("empty-map"); });
      const auto ar = xan_st_app(st, "map-empty", al_sym("map-empty"), nullptr, mk);
      return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), mk, al_tail(ar)}));
    }
  } else if (al_eq(hd, al_sym("map"))) {
    if (!(al_mod(alen, int64_t{2}) == int64_t{0})) {
      return al_cons(nullptr, "map requires an even number of key/value arguments");
    } else {
      return xan_vc_eval(
        xan_t18_desugar_map_lit(args, sexp(al_sym("make-map"))),
        env,
        st,
        genv,
        exp_k
      );
    }
  } else if (al_eq(hd, al_sym("has")) || al_eq(hd, al_sym("map-has"))) {
    if (!(alen == int64_t{2})) {
      return al_cons(nullptr, al_cat(al_str(hd), " requires 2 args"));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_map_has_brs(hd, ar, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("get")) || al_eq(hd, al_sym("map-get"))) {
    if (!(alen == int64_t{2})) {
      return al_cons(nullptr, al_cat(al_str(hd), " requires 2 args"));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_map_get_brs(hd, ar, genv, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("put")) || al_eq(hd, al_sym("map-put"))) {
    if (!(alen == int64_t{3})) {
      return al_cons(nullptr, al_cat(al_str(hd), " requires 3 args"));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_put_brs(hd, ar, exp_k, genv, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("del")) || al_eq(hd, al_sym("map-del"))) {
    if (!(alen == int64_t{2})) {
      return al_cons(nullptr, al_cat(al_str(hd), " requires 2 args"));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_t18_eval_del_brs(hd, ar, nullptr)
      );
    }
  } else {
    return al_cons(nullptr, al_cat("Unsupported or unmodeled op in verified contract/body: (", al_str(hd), " ...)"));
  }
}

/// Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`.
[[nodiscard]] AlVal xan_t18_rec_follow_refine(auto ty, auto aliases, int64_t depth) {
  if (depth > int64_t{32}) {
    return nullptr;
  } else if (!(al_is_sym(ty) && (!al_is_null(ty)) && al_has(aliases, al_string_downcase(al_str(ty))))) {
    return nullptr;
  } else {
    const auto body = al_get(aliases, al_string_downcase(al_str(ty)));
    if (al_is_pair(body) &&
      al_truthy(xan_proper_list_p(body)) &&
      (xan_proper_list_len(body) >= int64_t{3}) &&
      al_is_sym(al_head(body)) &&
      al_truthy(xan_name_sym_p(al_head(al_tail(body)))) &&
      (!al_truthy(xan_t15_kw_p(al_head(al_tail(body))))) &&
      al_is_pair(al_nth(int64_t{2}, body))) {
      return al_list(al_head(body), al_head(al_tail(body)), al_tail(al_tail(body)));
    } else if (al_is_sym(body) && (!al_is_null(body))) {
      return xan_t18_rec_follow_refine(body, aliases, al_fx_add(depth, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid.
[[nodiscard]] AlVal xan_t18_rec_open_struct_fields(auto ri, auto fs) {
  if (al_truthy(al_at_c<1>(ri))) {
    return fs;
  } else {
    return xan_append_fast(fs, al_list(al_list(al_sym("__xan_rest"), al_sym("int"))));
  }
}

/// Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal.
[[nodiscard]] AlVal xan_t18_rec_open_lit_args(auto ri, auto args) {
  if (al_truthy(al_at_c<1>(ri))) {
    return args;
  } else {
    return xan_append_fast(args, al_list(int64_t{0}));
  }
}

/// Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained).
// local
[[nodiscard]] bool xan_t18_rec_nonnil_p(auto ty) {
  return (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    (!(al_is_null(al_member(al_string_downcase(al_str(ty)), sexp(
      "i64",
      "fixnum",
      "int",
      "integer",
      "num",
      "number",
      "f64",
      "str",
      "string",
      "sym",
      "symbol"
    ))))));
}

/// Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
/// their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
[[nodiscard]] AlVal xan_t18_rec_ref_clauses(auto head, auto ri, auto subj, auto acc) {
  return xan_t18_rec_ref_fields(al_at_c<2>(ri), head, ri, subj, acc);
}

/// Per-field loop of `xan-t18-rec-ref-clauses`.
// local
[[nodiscard]] AlVal xan_t18_rec_ref_fields(auto fs, auto head, auto ri, auto subj, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto kacc = xan_t15_rec_op(al_at_c<0>(ri), al_cat("k", al_str(al_at_c<3>(f))));
    const auto hacc = xan_t15_rec_op(al_at_c<0>(ri), al_cat("h", al_str(al_at_c<3>(f))));
    const auto nonnil_opt = ((!al_truthy(al_at_c<1>(f))) && xan_t18_rec_nonnil_p(al_at_c<2>(f)));
    const auto acc2 = xan_t18_rec_ref_preds(
      al_at_c<5>(f),
      head,
      kacc,
      hacc,
      al_truthy(al_at_c<1>(f)),
      al_truthy(nonnil_opt),
      subj,
      acc
    );
    return xan_t18_rec_ref_fields(al_tail(fs), head, ri, subj, acc2);
  }
}

/// Emit one contract clause per refinement predicate of a record field.
// local
[[nodiscard]] AlVal xan_t18_rec_ref_preds(auto ps, auto head, auto kacc, auto hacc, bool req, bool nonnil_opt, auto subj, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto g = [&]() -> AlVal {
      if (req) {
        return xan_t15_subst_sym(al_head(ps), al_sym("__xan_fld"), al_list(kacc, subj));
      } else if (nonnil_opt) {
        return al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_v"), al_list(kacc, subj))),
          al_list(
            al_sym("or"),
            al_list(al_sym("null"), al_sym("__xan_v")),
            xan_t15_subst_sym(al_head(ps), al_sym("__xan_fld"), al_sym("__xan_v"))
          )
        );
      } else {
        return al_list(
          al_sym("or"),
          al_list(al_sym("not"), al_list(hacc, subj)),
          xan_t15_subst_sym(al_head(ps), al_sym("__xan_fld"), al_list(kacc, subj))
        );
      }
    }();
    return xan_t18_rec_ref_preds(
      al_tail(ps),
      head,
      kacc,
      hacc,
      req,
      nonnil_opt,
      subj,
      al_cons(al_list(head, g), acc)
    );
  }
}

/// Look up a field record by key name in a field list.
// local
[[nodiscard]] AlVal xan_t18_rec_find_field(auto fs, std::string k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fs)), k)) {
    return al_head(fs);
  } else {
    return xan_t18_rec_find_field(al_tail(fs), k);
  }
}

/// Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string.
// local
[[nodiscard]] AlVal xan_t18_rec_proj_args(auto dfs, auto src_ri, auto acc) {
  if (al_is_null(dfs)) {
    const auto rest_arg = al_if(al_truthy(al_at_c<1>(src_ri)), [&]() { return int64_t{0}; }, [&]() { return al_list(xan_t15_rec_op(al_at_c<0>(src_ri), "__xan_rest"), al_sym("__xan_src")); });
    return xan_append_fast(al_reverse(acc), al_list(rest_arg));
  } else {
    const auto df = al_head(dfs);
    const auto k = al_at_c<0>(df);
    const auto sf = xan_t18_rec_find_field(al_at_c<2>(src_ri), k);
    if (al_is_null(sf)) {
      if (al_truthy(al_at_c<1>(df))) {
        return al_cat("Type error: record is missing required key ", k);
      } else if (!al_truthy(al_at_c<1>(src_ri))) {
        return al_cat("Type error: open record may hold key ", k, " at another type");
      } else {
        return xan_t18_rec_proj_args(al_tail(dfs), src_ri, al_cons(nullptr, al_cons(nullptr, acc)));
      }
    } else if (al_truthy(al_at_c<1>(df)) && (!al_truthy(al_at_c<1>(sf)))) {
      return al_cat("Type error: optional record key ", k, " cannot satisfy required key ", k);
    } else if (!(al_equal(al_at_c<2>(sf), al_at_c<2>(df)))) {
      return al_cat("Type error: record key ", k, " expects ", al_format_sexp(al_at_c<2>(df)), ", got ", al_format_sexp(al_at_c<2>(sf)));
    } else {
      const auto sk = al_list(
        xan_t15_rec_op(al_at_c<0>(src_ri), al_cat("k", al_str(al_at_c<3>(sf)))),
        al_sym("__xan_src")
      );
      const auto sh = [&]() -> AlVal {
        if (al_truthy(al_at_c<1>(sf))) {
          return true;
        } else {
          return al_list(
            xan_t15_rec_op(al_at_c<0>(src_ri), al_cat("h", al_str(al_at_c<3>(sf)))),
            al_sym("__xan_src")
          );
        }
      }();
      return xan_t18_rec_proj_args(
        al_tail(dfs),
        src_ri,
        al_if(al_truthy(al_at_c<1>(df)), [&]() { return al_cons(sk, acc); }, [&]() { return al_cons(sh, al_cons(sk, acc)); })
      );
    }
  }
}

/// Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
/// holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
[[nodiscard]] AlVal xan_t18_link_opt_smake(auto st, auto gid, auto farg, auto fk) {
  const auto s1 = xan_st_add_teq(st, gid, farg);
  if (al_truthy(xan_opt_kind_p(fk)) &&
    al_equal(xan_term_kind(farg, al_at_c<1>(s1)), al_tail(fk))) {
    const auto inner = al_tail(fk);
    const auto un = xan_st_app(
      s1,
      al_cat("union-narrow:", al_str(inner)),
      al_cons(al_sym("union-narrow"), inner),
      al_list(gid),
      inner
    );
    const auto s2 = xan_st_add_teq(al_tail(un), al_head(un), farg);
    if (al_truthy(xan_nonnull_validated_kind_p(inner))) {
      const auto nlr = xan_st_lit(s2, nullptr, fk);
      return xan_st_add_tne(al_tail(nlr), gid, al_head(nlr));
    } else {
      return s2;
    }
  } else {
    return s1;
  }
}

/// Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
/// Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
[[nodiscard]] AlVal xan_t18_rec_coerce_open(auto expr, std::string src_k, std::string dst_k, auto rc) {
  const auto src_ri = al_map_get_or(al_at_c<1>(rc), src_k, nullptr);
  const auto dst_ri = al_map_get_or(al_at_c<1>(rc), dst_k, nullptr);
  if (al_is_null(src_ri) || al_is_null(dst_ri) || al_truthy(al_at_c<1>(dst_ri))) {
    return nullptr;
  } else {
    const auto pargs = xan_t18_rec_proj_args(al_at_c<2>(dst_ri), src_ri, nullptr);
    if (al_is_str(pargs)) {
      return std::vector<AlVal>{nullptr, pargs, nullptr};
    } else {
      return std::vector<AlVal>{
        true,
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_src"), expr)),
          al_cons(al_sym(al_cat("make-", al_string_downcase(dst_k))), pargs)
        ),
        dst_k,
      };
    }
  }
}

