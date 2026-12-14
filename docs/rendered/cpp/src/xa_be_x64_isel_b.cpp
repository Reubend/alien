// [Alien pure view (cpp) | 100 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_be_x64_v_op_xid(auto op, auto loc_map, auto vmap, auto fr);
[[nodiscard]] AlVal xa_be_x64_v_float_p(auto ety);
[[nodiscard]] AlVal xa_be_x64_v_fast_extract(auto src_op, auto k, auto d0_xloc, auto d0_ty, auto valtbl, auto loc_map, auto vmap, auto fr, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_v_widen_lanes(auto k, auto lanes, auto fl_p, auto tmp0, auto tmp1, auto tx, auto st);

/// Write tagged nil into RA-scheduled dead GC slots before arena exit so stale arena pointers are not evacuated.
[[nodiscard]] AlVal xa_be_x64_emit_scrub_list(auto locs, auto fr, auto st) {
  if (al_is_null(locs)) {
    return st;
  } else {
    const auto xloc = xa_be_x64_resolve_loc(al_head(locs), fr);
    return xa_be_x64_emit_scrub_list(
      al_tail(locs),
      fr,
      xa_be_x64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, st)
    );
  }
}

/// Look up the list of GC locations to scrub at a given arena-exit instruction position.
[[nodiscard]] AlVal xa_be_x64_find_scrub_locs(auto ae_pos, auto plan) {
  if (al_is_null(plan)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(plan)) == ae_pos) {
    return al_nth(int64_t{1}, al_head(plan));
  } else {
    return xa_be_x64_find_scrub_locs(ae_pos, al_tail(plan));
  }
}

/// Mark every GC slot index whose interval spans linear position `t-pos` into `live-m`.
// local
[[nodiscard]] AlVal xa_be_x64_live_gc_at_ivs(auto ivs, auto t_pos, auto loc_map, auto live_m) {
  if (al_is_null(ivs)) {
    return live_m;
  } else {
    const auto iv = al_head(ivs);
    const auto s = al_at_c<2>(iv);
    const auto e = al_at_c<3>(iv);
    if ((s <= t_pos) && (e >= t_pos)) {
      const auto loc = al_get(loc_map, al_at_c<0>(iv));
      if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
        return xa_be_x64_live_gc_at_ivs(
          al_tail(ivs),
          t_pos,
          loc_map,
          al_put(live_m, al_nth(int64_t{1}, loc), true)
        );
      } else {
        return xa_be_x64_live_gc_at_ivs(al_tail(ivs), t_pos, loc_map, live_m);
      }
    } else {
      return xa_be_x64_live_gc_at_ivs(al_tail(ivs), t_pos, loc_map, live_m);
    }
  }
}

/// Mark every GC slot index assigned to a target block parameter of `dblk` into `live-m`.
// local
[[nodiscard]] AlVal xa_be_x64_live_gc_bparams(auto bparams, auto vmap, auto loc_map, auto live_m) {
  if (al_is_null(bparams)) {
    return live_m;
  } else {
    const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(al_head(bparams)));
    const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
    if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return xa_be_x64_live_gc_bparams(
        al_tail(bparams),
        vmap,
        loc_map,
        al_put(live_m, al_nth(int64_t{1}, loc), true)
      );
    } else {
      return xa_be_x64_live_gc_bparams(al_tail(bparams), vmap, loc_map, live_m);
    }
  }
}

/// Collect dead `(gc-slot k)` locations for `k` in `[k-lo, k-hi)` that were written in the loop (`written-m`) and dead at entry (`live-m`).
// local
[[nodiscard]] AlVal xa_be_x64_collect_dead_gc(auto k, auto k_hi, auto live_m, auto written_m, auto acc) {
  if (k >= k_hi) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_collect_dead_gc(
      al_fx_add(k, int64_t{1}),
      k_hi,
      live_m,
      written_m,
      al_if((al_has(written_m, k) && (!(al_has(live_m, k)))), [&]() { return al_cons(al_list(al_sym("gc-slot"), k), acc); }, [&]() { return acc; })
    );
  }
}

/// Return true when any block-reference operand (or switch case arm, resolved through `bjoin-m`) targets `tgt-name`.
// local
[[nodiscard]] AlVal xa_be_x64_args_hit_blk_p(auto args, auto tgt_name, auto bjoin_m) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto tg = al_if((al_is_pair(a) || al_is_vec(a)), [&]() { return xa_air_v_op_tag(a); }, [&]() { return nullptr; });
    const auto br0 = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tg, al_sym("sw-arm")) &&
        (al_is_pair(xa_air_v_op_arg2(a)) || al_is_vec(xa_air_v_op_arg2(a))) &&
        al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), al_sym("blk-ref"))) {
        return xa_air_v_op_arg2(a);
      } else {
        return nullptr;
      }
    }();
    const auto br1 = al_if((al_is_null(br0) || al_is_null(bjoin_m)), [&]() { return br0; }, [&]() { return xa_be_x64_resolve_bref(br0, bjoin_m, int64_t{6}); });
    if ((!al_is_null(br1)) && al_equal(xa_air_v_op_arg1(br1), tgt_name)) {
      return true;
    } else {
      return xa_be_x64_args_hit_blk_p(al_tail(args), tgt_name, bjoin_m);
    }
  }
}

/// Find the maximum linear end position among backedge source blocks (`start >= t-pos`) branching to `tgt-name`.
// local
[[nodiscard]] AlVal xa_be_x64_loop_max_end(auto blks, auto idx, auto nblks, auto tgt_name, auto t_pos, auto blk_spans, auto bjoin_m, auto best) {
  if (idx >= nblks) {
    return best;
  } else {
    const auto blk = xa_air_v_blk_at(blks, idx);
    const auto sp = al_get(blk_spans, idx);
    const auto tm = xa_air_blk_term(blk);
    const auto best1 = [&]() -> AlVal {
      if (al_is_pair(sp) &&
        (!al_is_null(tm)) &&
        (al_head(sp) >= t_pos) &&
        (al_tail(sp) > best) &&
        al_truthy(xa_be_x64_args_hit_blk_p(xa_air_term_args(tm), tgt_name, bjoin_m))) {
        return al_tail(sp);
      } else {
        return best;
      }
    }();
    return xa_be_x64_loop_max_end(
      blks,
      al_fx_add(idx, int64_t{1}),
      nblks,
      tgt_name,
      t_pos,
      blk_spans,
      bjoin_m,
      best1
    );
  }
}

/// Return true when any GC safepoint position in `sps` falls within `[lo, hi)`.
// local
[[nodiscard]] AlVal xa_be_x64_has_sp_in_range_p(auto sps, auto lo, auto hi) {
  if (!al_is_pair(sps)) {
    return nullptr;
  } else if (al_head(sps) >= hi) {
    return nullptr;
  } else if (al_head(sps) >= lo) {
    return true;
  } else {
    return xa_be_x64_has_sp_in_range_p(al_tail(sps), lo, hi);
  }
}

/// Return true when `valtbl` proves vreg `nm` can only hold a non-pointer immediate (`fix`, `bool`, or `nil`).
// local
[[nodiscard]] AlVal xa_be_x64_val_imm_p(auto nm, auto valtbl) {
  const auto ent = xa_air_v_val_entry(nm, valtbl);
  if (al_is_null(ent)) {
    return nullptr;
  } else {
    const auto fs = al_nth(int64_t{2}, ent);
    return al_or(
      xa_air_v_has_fact_p(fs, "fix"),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_has_fact_p(fs, "bool"),
          [&]() -> AlVal {
            return xa_air_v_has_fact_p(fs, "nil");
          }
        );
      }
    );
  }
}

/// Return true when runtime helper `rtn` always returns a boxed non-pointer immediate `val` (fixnum, bool, or nil).
// local
[[nodiscard]] AlVal xa_be_x64_rt_imm_ret_p(auto rtn) {
  return (al_equal(rtn, "rt_b_bytes_scan_atom") ||
    al_equal(rtn, "rt_b_bytes_skip_ws") ||
    al_equal(rtn, "rt_b_bytes_find_byte") ||
    al_equal(rtn, "rt_b_bytes_find_byte_in") ||
    al_equal(rtn, "rt_b_bytes_find_html_special") ||
    al_equal(rtn, "rt_b_equal") ||
    al_equal(rtn, "rt_b_len"));
}

/// Return true when AIR-L instruction `ins` unconditionally produces a boxed non-pointer immediate `val` (61-bit fixnum/bool/nil).
// local
[[nodiscard]] AlVal xa_be_x64_inst_imm_val_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "l.fix.word")) {
    return true;
  } else if (al_equal(op, "h.const")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto tg = xa_air_v_op_tag(al_head(args));
          return al_or(
            al_eq(tg, al_sym("imm-bool")),
            [&]() -> AlVal {
              return al_or(
                al_eq(tg, al_sym("imm-nil")),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(tg, al_sym("imm-i")),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto k = xa_air_v_op_arg1(al_head(args));
                        return al_and(
                          al_is_int(k),
                          [&]() -> AlVal {
                            return al_and((!al_is_f64(k)), [&]() -> AlVal { return xa_be_x64_fixnum_fits(k); });
                          }
                        );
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
  } else if (al_equal(op, "call.rt")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
          [&]() -> AlVal {
            return xa_be_x64_rt_imm_ret_p(al_str(xa_air_v_op_arg1(al_head(args))));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Seed `name -> t` for single-dst `val` instructions in `insts[i..n)` guaranteed to produce an immediate `val`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_seed_insts(auto insts, int64_t i, int64_t n, auto nm_m) {
  if (i >= n) {
    return nm_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto m1 = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(al_str(xa_air_v_param_type(al_head(ds))), "val") &&
        al_truthy(xa_be_x64_inst_imm_val_p(ins))) {
        return al_put(nm_m, xa_air_v_dst_name(al_head(ds)), true);
      } else {
        return nm_m;
      }
    }();
    return xa_be_x64_imm_seed_insts(insts, al_fx_add(i, int64_t{1}), n, m1);
  }
}

/// Seed `name -> t` from instruction producers across `blks[b..nb)`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_seed_blks(auto blks, int64_t b, int64_t nb, auto nm_m) {
  if (b >= nb) {
    return nm_m;
  } else {
    const auto is = xa_air_blk_insts(xa_air_v_blk_at(blks, b));
    return xa_be_x64_imm_seed_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_x64_imm_seed_insts(is, int64_t{0}, al_len(is), nm_m)
    );
  }
}

/// Return true when operand `op` is a known non-pointer immediate `val` (61-bit fixnum, bool, nil, or in `nm-m`).
[[nodiscard]] AlVal xa_be_x64_imm_op_p(auto op, auto nm_m) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return al_has(nm_m, xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-bool")) || al_eq(tg, al_sym("imm-nil"))) {
    return true;
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(op);
    return al_and(
      al_is_int(k),
      [&]() -> AlVal {
        return al_and((!al_is_f64(k)), [&]() -> AlVal { return xa_be_x64_fixnum_fits(k); });
      }
    );
  } else {
    return nullptr;
  }
}

/// Record incoming edge operands of `bref` against block `blk`'s params: mark `bad-m` for any non-immediate arg and `seen-m` for seen params.
// local
[[nodiscard]] AlVal xa_be_x64_imm_edge_ps(auto ps, auto ops, auto nm_m, auto seen_m, auto bad_m) {
  if (al_is_null(ps) || al_is_null(ops)) {
    return al_cons(seen_m, bad_m);
  } else {
    const auto pnm = xa_air_v_param_name(al_head(ps));
    const auto ok = xa_be_x64_imm_op_p(al_head(ops), nm_m);
    return xa_be_x64_imm_edge_ps(
      al_tail(ps),
      al_tail(ops),
      nm_m,
      al_put(seen_m, pnm, true),
      al_if(al_truthy(ok), [&]() { return bad_m; }, [&]() { return al_put(bad_m, pnm, true); })
    );
  }
}

/// Scan terminator args `targs` for block references and update `(seen-m . bad-m)`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_targs(auto targs, auto blks, auto blkidx, auto nm_m, auto seen_m, auto bad_m) {
  if (!al_is_pair(targs)) {
    return al_cons(seen_m, bad_m);
  } else {
    const auto a = al_head(targs);
    const auto tg = al_if((al_is_pair(a) || al_is_vec(a)), [&]() { return xa_air_v_op_tag(a); }, [&]() { return nullptr; });
    const auto br = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref"))) {
        return a;
      } else if ((al_eq(tg, al_sym("sw-arm")) || al_eq(tg, al_sym("case"))) &&
        (al_is_pair(xa_air_v_op_arg2(a)) || al_is_vec(xa_air_v_op_arg2(a))) &&
        al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), al_sym("blk-ref"))) {
        return xa_air_v_op_arg2(a);
      } else {
        return nullptr;
      }
    }();
    const auto sb = [&]() -> AlVal {
      if (al_is_null(br)) {
        return al_cons(seen_m, bad_m);
      } else {
        const auto bid = al_get(blkidx, xa_air_v_op_arg1(br));
        if (al_is_null(bid)) {
          return al_cons(seen_m, bad_m);
        } else {
          return xa_be_x64_imm_edge_ps(
            xa_air_blk_params(xa_air_v_blk_at(blks, bid)),
            xa_air_v_op_arg2(br),
            nm_m,
            seen_m,
            bad_m
          );
        }
      }
    }();
    return xa_be_x64_imm_targs(al_tail(targs), blks, blkidx, nm_m, al_head(sb), al_tail(sb));
  }
}

/// Scan all terminators in `blks[b..nb)` to build `(seen-m . bad-m)` for block-param immediate propagation.
// local
[[nodiscard]] AlVal xa_be_x64_imm_scan_edges(auto blks, int64_t b, int64_t nb, auto blkidx, auto nm_m, auto seen_m, auto bad_m) {
  if (b >= nb) {
    return al_cons(seen_m, bad_m);
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, b));
    const auto sb = al_if(al_is_null(tm), [&]() { return al_cons(seen_m, bad_m); }, [&]() { return xa_be_x64_imm_targs(xa_air_term_args(tm), blks, blkidx, nm_m, seen_m, bad_m); });
    return xa_be_x64_imm_scan_edges(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      nm_m,
      al_head(sb),
      al_tail(sb)
    );
  }
}

/// Promote `val` block params in `ps` that have >=1 incoming edge (`seen-m`) and zero non-imm edges (`bad-m`) into `nm-m`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_prom_ps(auto ps, auto seen_m, auto bad_m, auto nm_m, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(nm_m, chg);
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto add = (al_equal(al_str(xa_air_v_param_type(p)), "val") &&
      (!(al_has(nm_m, pnm))) &&
      al_has(seen_m, pnm) &&
      (!(al_has(bad_m, pnm))));
    return xa_be_x64_imm_prom_ps(
      al_tail(ps),
      seen_m,
      bad_m,
      al_if(al_truthy(add), [&]() { return al_put(nm_m, pnm, true); }, [&]() { return nm_m; }),
      al_or(chg, [&]() -> AlVal { return add; })
    );
  }
}

/// Promote eligible non-entry non-handler block params across `blks[b..nb)`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_prom_blks(auto blks, int64_t b, int64_t nb, auto seen_m, auto bad_m, auto nm_m, auto chg) {
  if (b >= nb) {
    return al_cons(nm_m, chg);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto r = al_if(((b == int64_t{0}) || al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))), [&]() { return al_cons(nm_m, chg); }, [&]() { return xa_be_x64_imm_prom_ps(xa_air_blk_params(blk), seen_m, bad_m, nm_m, chg); });
    return xa_be_x64_imm_prom_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      seen_m,
      bad_m,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Bounded fixpoint propagating non-pointer immediate `val` proofs into merge block parameters.
// local
[[nodiscard]] AlVal xa_be_x64_imm_prop_loop(auto blks, int64_t nb, auto blkidx, auto nm_m, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nm_m;
  } else {
    const auto sb = xa_be_x64_imm_scan_edges(blks, int64_t{0}, nb, blkidx, nm_m, AlMap{}, AlMap{});
    const auto pr = xa_be_x64_imm_prom_blks(blks, int64_t{1}, nb, al_head(sb), al_tail(sb), nm_m, nullptr);
    if (al_truthy(al_tail(pr))) {
      return xa_be_x64_imm_prop_loop(blks, nb, blkidx, al_head(pr), al_fx_sub(fuel, int64_t{1}));
    } else {
      return al_head(pr);
    }
  }
}

/// Seed `name -> t` from `valtbl` facts across `ks`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_seed_vt(auto ks, auto valtbl, auto nm_m) {
  if (al_is_null(ks)) {
    return nm_m;
  } else {
    const auto nm = al_head(ks);
    return xa_be_x64_imm_seed_vt(
      al_tail(ks),
      valtbl,
      al_if(al_truthy(xa_be_x64_val_imm_p(nm, valtbl)), [&]() { return al_put(nm_m, nm, true); }, [&]() { return nm_m; })
    );
  }
}

/// Mark any `vid` that has at least one coalesced SSA name in `ks` NOT proven immediate (`nm-m`) into `bad-v`.
// local
[[nodiscard]] AlVal xa_be_x64_imm_bad_vids(auto ks, auto nm_m, auto vmap, auto bad_v) {
  if (al_is_null(ks)) {
    return bad_v;
  } else {
    const auto nm = al_head(ks);
    const auto b1 = [&]() -> AlVal {
      if (al_has(nm_m, nm)) {
        return bad_v;
      } else {
        const auto vid = xa_air_ra_vmap_get(vmap, nm);
        if (al_is_null(vid)) {
          return bad_v;
        } else {
          return al_put(bad_v, vid, true);
        }
      }
    }();
    return xa_be_x64_imm_bad_vids(al_tail(ks), nm_m, vmap, b1);
  }
}

/// Convert `name -> t` map `nm-m` into `vid -> t` via `vmap`, excluding any `vid` in `bad-v` (coalesced with a non-imm name).
// local
[[nodiscard]] AlVal xa_be_x64_imm_to_vids(auto ks, auto vmap, auto bad_v, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto vid = xa_air_ra_vmap_get(vmap, al_head(ks));
    return xa_be_x64_imm_to_vids(
      al_tail(ks),
      vmap,
      bad_v,
      al_if((al_is_null(vid) || al_has(bad_v, vid)), [&]() { return m; }, [&]() { return al_put(m, vid, true); })
    );
  }
}

/// Build `vid -> t` for all `val` vregs in `air-fn` where EVERY SSA name mapped to `vid` is a proven immediate (`fix`/`bool`/`nil`).
// local
[[nodiscard]] AlVal xa_be_x64_imm_vid_map(auto air_fn, auto vmap) {
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto valord = xa_air_fn_valord(air_fn);
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto m0 = xa_be_x64_imm_seed_vt(valord, valtbl, AlMap{});
  const auto m1 = xa_be_x64_imm_seed_blks(blks, int64_t{0}, nb, m0);
  const auto m2 = xa_be_x64_imm_prop_loop(blks, nb, xa_air_fn_blkidx(air_fn), m1, int64_t{4});
  const auto bad0 = xa_be_x64_imm_bad_vids(valord, m2, vmap, AlMap{});
  const auto bad1 = xa_be_x64_imm_bad_vids(al_map_keys(valtbl), m2, vmap, bad0);
  const auto bad2 = xa_be_x64_imm_bad_vids(al_map_keys(vmap), m2, vmap, bad1);
  return xa_be_x64_imm_to_vids(al_map_keys(m2), vmap, bad2, AlMap{});
}

/// Mark every physical `(gc-slot k)` that is assigned ANY interval across the entire function not proven immediate in `imm-m`.
/// A slot absent from `nonimm-slot-m` is initialized to `nil` at entry and can only ever receive immediate values anywhere in the function.
// local
[[nodiscard]] AlVal xa_be_x64_nonimm_gc_slots(auto ivs, auto loc_map, auto imm_m, auto nonimm_m) {
  if (al_is_null(ivs)) {
    return nonimm_m;
  } else {
    const auto vid = al_at_c<0>(al_head(ivs));
    const auto loc = al_get(loc_map, vid);
    const auto m1 = al_if((al_truthy(xa_air_ra_gc_slot_p(loc)) && (!(al_has(imm_m, vid)))), [&]() { return al_put(nonimm_m, al_nth(int64_t{1}, loc), true); }, [&]() { return nonimm_m; });
    return xa_be_x64_nonimm_gc_slots(al_tail(ivs), loc_map, imm_m, m1);
  }
}

/// Mark every physical `(gc-slot k)` written inside `(lo, hi]` that may ever hold a heap pointer (`nonimm-slot-m`) into `wr-m`.
// local
[[nodiscard]] AlVal xa_be_x64_written_gc_in_loop(auto ivs, auto lo, auto hi, auto loc_map, auto nonimm_slot_m, auto wr_m) {
  if (al_is_null(ivs)) {
    return wr_m;
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto s = al_at_c<2>(iv);
    if ((s > lo) && (s <= hi)) {
      const auto loc = al_get(loc_map, vid);
      if (al_truthy(xa_air_ra_gc_slot_p(loc)) && al_has(nonimm_slot_m, al_nth(int64_t{1}, loc))) {
        return xa_be_x64_written_gc_in_loop(
          al_tail(ivs),
          lo,
          hi,
          loc_map,
          nonimm_slot_m,
          al_put(wr_m, al_nth(int64_t{1}, loc), true)
        );
      } else {
        return xa_be_x64_written_gc_in_loop(al_tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m);
      }
    } else {
      return xa_be_x64_written_gc_in_loop(al_tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m);
    }
  }
}

/// Return dead `(gc-slot k)` locations (excluding callee-saved root slots) to scrub on an edge into a `"loop-header"` block,
/// ONLY when full RA ran (`mode != 'fast`) and `[t-pos, loop-end)` has a GC safepoint and writes to a GC slot that may hold a heap pointer.
[[nodiscard]] AlVal xa_be_x64_backedge_scrub_locs(auto bref, auto air_fn, auto ctx) {
  const auto fr = al_at_c<4>(ctx);
  const auto ra_res = al_at_c<5>(ctx);
  const auto n_gc = xa_be_x64_fr_n_gc_ra(fr);
  const auto k_roots = xa_list_len(xa_be_x64_fr_saved_roots(fr));
  if ((!al_truthy(xa_be_x64_fr_counted_p(fr))) ||
    (n_gc <= k_roots) ||
    al_eq(xa_air_ra_res_mode(ra_res), al_sym("fast"))) {
    return nullptr;
  } else {
    const auto tgt_name = xa_air_v_op_arg1(bref);
    const auto dst_bid = al_get(al_at_c<7>(ctx), tgt_name);
    const auto blks = xa_air_fn_blocks(air_fn);
    const auto dblk = xa_air_v_blk_at(blks, dst_bid);
    const auto battrs = xa_air_blk_attrs(dblk);
    if (!(al_is_pair(battrs) && al_truthy(xa_air_v_has_attr_p(battrs, "loop-header")))) {
      return nullptr;
    } else {
      const auto ivinfo = xa_air_ra_res_ivinfo(ra_res);
      const auto blk_spans = al_if(al_is_null(ivinfo), [&]() { return nullptr; }, [&]() { return xa_air_ra_ivinfo_blk_spans(ivinfo); });
      const auto sp = al_if(al_is_null(blk_spans), [&]() { return nullptr; }, [&]() { return al_get(blk_spans, dst_bid); });
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        const auto t_pos = al_head(sp);
        const auto bjoin_m = al_if((al_len(ctx) > int64_t{9}), [&]() { return al_at_c<9>(ctx); }, [&]() { return nullptr; });
        const auto loop_end = xa_be_x64_loop_max_end(
          blks,
          int64_t{0},
          xa_air_v_nblks(blks),
          tgt_name,
          t_pos,
          blk_spans,
          bjoin_m,
          al_tail(sp)
        );
        if (!(al_truthy(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_safepoints(ivinfo), t_pos, loop_end)) ||
          al_truthy(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_csps(ivinfo), t_pos, loop_end)))) {
          return nullptr;
        } else {
          const auto ivs = xa_air_ra_ivinfo_ivs(ivinfo);
          const auto loc_map = al_at_c<2>(ctx);
          const auto imm_m = xa_be_x64_imm_vid_map(air_fn, al_at_c<3>(ctx));
          const auto nonimm_m = xa_be_x64_nonimm_gc_slots(ivs, loc_map, imm_m, AlMap{});
          const auto wr_m = xa_be_x64_written_gc_in_loop(ivs, t_pos, loop_end, loc_map, nonimm_m, AlMap{});
          if (al_len(wr_m) == int64_t{0}) {
            return nullptr;
          } else {
            const auto live0 = xa_be_x64_live_gc_at_ivs(ivs, t_pos, loc_map, AlMap{});
            const auto live1 = xa_be_x64_live_gc_bparams(xa_air_blk_params(dblk), al_at_c<3>(ctx), loc_map, live0);
            return xa_be_x64_collect_dead_gc(k_roots, n_gc, live1, wr_m, nullptr);
          }
        }
      }
    }
  }
}

/// Copy evacuated multi-value results out of GC staging slots into h.arena.exit destinations.
[[nodiscard]] AlVal xa_be_x64_move_stage_to_dsts(auto dsts, auto idx, auto argc, auto fr, auto loc_map, auto vmap, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto d = al_head(dsts);
    const auto xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr);
    const auto st1 = [&]() -> AlVal {
      if (idx < argc) {
        return xa_be_x64_mov_xloc(
          xloc,
          al_cons(al_sym("mem"), xa_be_x64_stage_slot_off(fr, idx)),
          fr,
          st
        );
      } else {
        return xa_be_x64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, st);
      }
    }();
    return xa_be_x64_move_stage_to_dsts(
      al_tail(dsts),
      al_fx_add(idx, int64_t{1}),
      argc,
      fr,
      loc_map,
      vmap,
      st1
    );
  }
}

/// Lower h.arena.exit: scrub dead arena refs and call rt_arena_exit (single) or stage + rt_arena_exit_mv (multi).
[[nodiscard]] AlVal xa_be_x64_emit_arena_exit(auto dsts, auto args, auto ipos, auto ra_res, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto nd = xa_list_len(dsts);
  const auto slocs = xa_be_x64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res));
  if (nd <= int64_t{1}) {
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(args)) {
        return xa_be_x64_load_op_gpr(
          al_head(args),
          int64_t{7},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          st
        );
      } else {
        return xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, int64_t{7}), st);
      }
    }();
    const auto st2 = xa_be_x64_emit_scrub_list(slocs, fr, st1);
    const auto st3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{224}, int64_t{11}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{9}, "rt_arena_exit"), _x_th_3);
    }();
    if (nd == int64_t{1}) {
      return xa_be_x64_store_gpr(
        xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(dsts)), loc_map, vmap, fr),
        int64_t{0},
        st3
      );
    } else {
      return st3;
    }
  } else {
    const auto argc = xa_list_len(args);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_stage_args_loop(
      args,
      int64_t{0},
      xa_be_x64_fr_stage_start(fr),
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_scrub_list(slocs, fr, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{9}, "rt_arena_exit_mv"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_move_stage_to_dsts(dsts, int64_t{0}, argc, fr, loc_map, vmap, _x_th_4);
    return xa_be_x64_scrub_stage_slots(argc, fr, _x_th_5);
  }
}

/// Lower h.catch.enter: push a 32-byte catch frame (prev, rbp, rsp, handler-rip) onto the
/// thread-context catch stack (gs:[208]) with overflow trap to rt_err_catch_depth.
[[nodiscard]] AlVal xa_be_x64_emit_catch_enter(auto args, auto blk_lbl_map, auto bmap, auto st) {
  const auto bref = al_head(args);
  const auto hbid = al_get(bmap, xa_air_v_op_arg1(bref));
  const auto hlbl = xa_be_x64_block_label(blk_lbl_map, hbid);
  const auto lz_r = xa_be_x64_new_lbl(".Lctz_", st);
  const auto lzer = al_head(lz_r);
  const auto lp_r = xa_be_x64_new_lbl(".Lctp_", al_tail(lz_r));
  const auto lpush = al_head(lp_r);
  const auto le_r = xa_be_x64_new_lbl(".Lcte_", al_tail(lp_r));
  const auto lerr = al_head(le_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(le_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{208}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{10}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "e", lzer), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{32}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{0}, int64_t{63392}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lerr), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit_cold(al_list(int64_t{0}, lerr), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit_cold(al_list(int64_t{9}, "rt_err_catch_depth"), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit_cold(al_list(int64_t{75}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{7}, lpush), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{0}, lzer), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{11}, int64_t{8704}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{0}, lpush), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{11}, int64_t{0}, int64_t{10}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{11}, int64_t{8}, int64_t{5}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{11}, int64_t{16}, int64_t{4}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_be_x64_emit(al_list(int64_t{15}, int64_t{0}, hlbl), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{11}, int64_t{24}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{208}, int64_t{11}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_be_x64_emit(al_list(int64_t{163}, int64_t{0}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_be_x64_emit(al_list(int64_t{163}, int64_t{10}, int64_t{10}), _x_th_24);
  return xa_be_x64_emit(al_list(int64_t{163}, int64_t{11}, int64_t{11}), _x_th_25);
}

/// Lower l.clz via `bsr` + `xor 63` with an explicit zero branch returning 64 (baseline x86-64, no LZCNT required).
[[nodiscard]] AlVal xa_be_x64_emit_clz_clean(auto dst_xloc, auto op_a, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
  const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto src_r = al_if(((ag >= int64_t{0}) && (!(ag == r_d))), [&]() { return ag; }, [&]() { return int64_t{11}; });
  const auto lzero_r = xa_be_x64_new_lbl(".Lclz0_", st);
  const auto lzero = al_head(lzero_r);
  const auto ldn_r = xa_be_x64_new_lbl(".Lclzd_", al_tail(lzero_r));
  const auto ldn = al_head(ldn_r);
  const auto st0 = [&]() -> AlVal {
    if (src_r == ag) {
      return al_tail(ldn_r);
    } else {
      return xa_be_x64_load_op_gpr(
        op_a,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        al_tail(ldn_r)
      );
    }
  }();
  if ((!(r_d == int64_t{11})) && (!(src_r == int64_t{11}))) {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{127}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{139}, r_d, src_r), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{76}, "e", r_d, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{33}, r_d, int64_t{63}), _x_th_4);
    return xa_be_x64_store_gpr(dst_xloc, r_d, _x_th_5);
  } else if (!(r_d == int64_t{11})) {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, r_d, int64_t{127}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{139}, int64_t{11}, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{76}, "ne", r_d, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{33}, r_d, int64_t{63}), _x_th_4);
    return xa_be_x64_store_gpr(dst_xloc, r_d, _x_th_5);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, src_r, src_r), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "e", lzero), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{139}, r_d, src_r), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{33}, r_d, int64_t{63}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{0}, lzero), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, r_d, int64_t{64}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_8);
    return xa_be_x64_store_gpr(dst_xloc, r_d, _x_th_9);
  }
}

/// Load an operand into an XMM register, pooling `imm-f` constants and narrowing to f32 via cvtsd2ss when ety is "f32".
[[nodiscard]] AlVal xa_be_x64_load_op_xmm_typed(auto op, auto ety, auto xreg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_x64_load_op_xmm_pooled(op, ety, xreg, loc_map, vmap, fr, data_map, st);
}

/// Encode AVX2 `vpcmpgtb ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 64 ModRM`) padded with a 3-byte NOP
/// (`0F 1F 00`) as a positive 56-bit fixnum for opcode 46 (`quad-data`).
// local
[[nodiscard]] AlVal xa_be_x64_vpcmpgtb_q64(auto dst, auto src1, auto src2) {
  const auto rb = ((dst >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto bb = ((src2 >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto b1 = (al_shl(rb, int64_t{7}) | (int64_t{64} | (al_shl(bb, int64_t{5}) | int64_t{1})));
  const auto b2 = (al_shl(al_fx_sub(int64_t{15}, src1), int64_t{3}) | int64_t{5});
  const auto modrm = (int64_t{192} | (al_shl((dst & int64_t{7}), int64_t{3}) | (src2 & int64_t{7})));
  const auto lo = (int64_t{196} | (al_shl(b1, int64_t{8}) | (al_shl(b2, int64_t{16}) | al_shl(int64_t{100}, int64_t{24}))));
  const auto hi = (modrm | int64_t{2035456});
  return (lo | al_shl(hi, int64_t{32}));
}

/// Encode AVX2 `vpcmpgtd ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 66 ModRM` + 3-byte NOP `0F 1F 00`).
// local
[[nodiscard]] AlVal xa_be_x64_vpcmpgtd_q64(auto dst, auto src1, auto src2) {
  const auto rb = ((dst >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto bb = ((src2 >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto b1 = (al_shl(rb, int64_t{7}) | (int64_t{64} | (al_shl(bb, int64_t{5}) | int64_t{1})));
  const auto b2 = (al_shl(al_fx_sub(int64_t{15}, src1), int64_t{3}) | int64_t{5});
  const auto modrm = (int64_t{192} | (al_shl((dst & int64_t{7}), int64_t{3}) | (src2 & int64_t{7})));
  const auto lo = (int64_t{196} | (al_shl(b1, int64_t{8}) | (al_shl(b2, int64_t{16}) | al_shl(int64_t{102}, int64_t{24}))));
  const auto hi = (modrm | int64_t{2035456});
  return (lo | al_shl(hi, int64_t{32}));
}

/// Encode AVX `vmovmskps r32, ymm_src` (3-byte VEX `C4 b1 7C 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
[[nodiscard]] AlVal xa_be_x64_vmovmskps_q64(auto dg, auto sx) {
  const auto rb = ((dg >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto bb = ((sx >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto b1 = (al_shl(rb, int64_t{7}) | (int64_t{64} | (al_shl(bb, int64_t{5}) | int64_t{1})));
  const auto modrm = (int64_t{192} | (al_shl((dg & int64_t{7}), int64_t{3}) | (sx & int64_t{7})));
  const auto lo = (int64_t{196} | (al_shl(b1, int64_t{8}) | (al_shl(int64_t{124}, int64_t{16}) | al_shl(int64_t{80}, int64_t{24}))));
  const auto hi = (modrm | int64_t{2035456});
  return (lo | al_shl(hi, int64_t{32}));
}

/// Encode AVX `vmovmskpd r32, ymm_src` (3-byte VEX `C4 b1 7D 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
[[nodiscard]] AlVal xa_be_x64_vmovmskpd_q64(auto dg, auto sx) {
  const auto rb = ((dg >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto bb = ((sx >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto b1 = (al_shl(rb, int64_t{7}) | (int64_t{64} | (al_shl(bb, int64_t{5}) | int64_t{1})));
  const auto modrm = (int64_t{192} | (al_shl((dg & int64_t{7}), int64_t{3}) | (sx & int64_t{7})));
  const auto lo = (int64_t{196} | (al_shl(b1, int64_t{8}) | (al_shl(int64_t{125}, int64_t{16}) | al_shl(int64_t{80}, int64_t{24}))));
  const auto hi = (modrm | int64_t{2035456});
  return (lo | al_shl(hi, int64_t{32}));
}

/// Encode AVX `vcmppd ymm_dst, ymm_src1, ymm_src2, imm` prefixed with canonical 2-byte NOP `66 90`
/// with `imm` in `{0 (EQ_OQ), 1 (LT_OS)}` (< 8, so the 8-byte word fits strictly inside a positive 57-bit fixnum).
// local
[[nodiscard]] AlVal xa_be_x64_vcmppd_q64(auto dst, auto src1, auto src2, auto imm) {
  const auto rb = ((dst >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto bb = ((src2 >= int64_t{8}) ? int64_t{0} : int64_t{1});
  const auto b1 = (al_shl(rb, int64_t{7}) | (int64_t{64} | (al_shl(bb, int64_t{5}) | int64_t{1})));
  const auto b2 = (al_shl(al_fx_sub(int64_t{15}, src1), int64_t{3}) | int64_t{5});
  const auto modrm = (int64_t{192} | (al_shl((dst & int64_t{7}), int64_t{3}) | (src2 & int64_t{7})));
  const auto lo = (int64_t{102} | (al_shl(int64_t{144}, int64_t{8}) | (al_shl(int64_t{196}, int64_t{16}) | al_shl(b1, int64_t{24}))));
  const auto hi = (b2 | (al_shl(int64_t{194}, int64_t{8}) | (al_shl(modrm, int64_t{16}) | al_shl(imm, int64_t{24}))));
  return (lo | al_shl(hi, int64_t{32}));
}

/// Float/SIMD binary op helper on XMM (dst = op-a op op-b; preserves operand order for NaN payload parity;
/// `f32-cvt-p` promotes f32->f64->op->f32; `simd16-p` uses 128b save/restore).
[[nodiscard]] AlVal xa_be_x64_emit_xmm_binop_ex(auto xx_op, auto dst_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st, auto ety, auto f32_cvt_p, auto simd16_p) {
  const auto dx = xa_be_x64_op_xmm_id(dst_xloc);
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_b), al_sym("var"));
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto a_xloc = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto bx = al_if(al_truthy(b_var_p), [&]() { return xa_be_x64_op_xmm_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto ax = al_if(al_is_null(a_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_xmm_id(a_xloc); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto ld_op = ((al_truthy(simd16_p) || al_truthy(xa_be_x64_fr_has_simd(fr))) ? int64_t{97} : int64_t{95});
  const auto st_op = ((al_truthy(simd16_p) || al_truthy(xa_be_x64_fr_has_simd(fr))) ? int64_t{98} : int64_t{96});
  const auto imm_b_f32 = (al_equal(ety, "f32") && (!al_truthy(b_var_p)));
  const auto r_d = [&]() -> AlVal {
    if (dx >= int64_t{0}) {
      return dx;
    } else {
      return xa_be_x64_pick_xmm_temp(
        fr,
        al_if((bx >= int64_t{0}), [&]() { return al_list(bx); }, [&]() { return nullptr; })
      );
    }
  }();
  const auto st0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp0, r_d, st); }, [&]() { return st; });
  if (al_truthy(f32_cvt_p) ||
    al_truthy(imm_b_f32) ||
    ((bx >= int64_t{0}) && (bx == r_d) && (!(al_equal(a_xloc, b_xloc))))) {
    const auto t1 = xa_be_x64_pick_xmm_temp(
      fr,
      al_list(
        r_d,
        al_if((ax >= int64_t{0}), [&]() { return ax; }, [&]() { return int64_t{-1}; }),
        al_if((bx >= int64_t{0}), [&]() { return bx; }, [&]() { return int64_t{-1}; })
      )
    );
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, _x_th_2);
      return xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, _x_th_3);
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_truthy(f32_cvt_p)) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{116}, r_d, r_d), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{116}, t1, t1), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(xx_op, r_d, t1), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{117}, r_d, r_d), _x_th_4);
      } else {
        return xa_be_x64_emit(al_list(xx_op, r_d, t1), s1);
      }
    }();
    const auto s3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, _x_th_1);
      return xa_be_x64_store_xmm(dst_xloc, r_d, fr, _x_th_2);
    }();
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, s3);
    } else {
      return s3;
    }
  } else {
    const auto st1 = xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, st0);
    const auto st2 = [&]() -> AlVal {
      if (bx >= int64_t{0}) {
        return xa_be_x64_emit(al_list(xx_op, r_d, bx), st1);
      } else {
        const auto t1 = xa_be_x64_pick_xmm_temp(fr, al_list(r_d));
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(xx_op, r_d, t1), _x_th_3);
        return xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, _x_th_4);
      }
    }();
    const auto st3 = xa_be_x64_store_xmm(dst_xloc, r_d, fr, st2);
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, st3);
    } else {
      return st3;
    }
  }
}

/// Emit `ucomisd` (promoting f32 operands via cvtss2sd and swapping operands for lt/le/ugt/uge)
/// without clobbering live XMM vregs, returning the normalized predicate.
[[nodiscard]] AlVal xa_be_x64_emit_fcmp_flags(auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_pred = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
  const auto pred0 = al_if(al_truthy(has_pred), [&]() { return al_string_downcase(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "eq"; });
  const auto pred = [&]() -> AlVal {
    if (al_equal(pred0, "==")) {
      return "eq";
    } else if (al_equal(pred0, "!=")) {
      return "une";
    } else if (al_equal(pred0, "<")) {
      return "olt";
    } else if (al_equal(pred0, "<=")) {
      return "ole";
    } else if (al_equal(pred0, ">")) {
      return "ogt";
    } else if (al_equal(pred0, ">=")) {
      return "oge";
    } else {
      return pred0;
    }
  }();
  const auto rem = al_if(al_truthy(has_pred), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_a = al_nth(int64_t{0}, rem);
  const auto op_b = al_nth(int64_t{1}, rem);
  const auto f32_p = al_or(
    xa_air_v_type_is_p(xa_air_v_op_type(op_a, valtbl), "f32"),
    [&]() -> AlVal {
      return xa_air_v_type_is_p(xa_air_v_op_type(op_b, valtbl), "f32");
    }
  );
  const auto swap_p = (al_equal(pred, "olt") ||
    al_equal(pred, "lt") ||
    al_equal(pred, "ole") ||
    al_equal(pred, "le") ||
    al_equal(pred, "ugt") ||
    al_equal(pred, "uge"));
  const auto lhs = al_if(al_truthy(swap_p), [&]() { return op_b; }, [&]() { return op_a; });
  const auto rhs = al_if(al_truthy(swap_p), [&]() { return op_a; }, [&]() { return op_b; });
  const auto lx = al_if(al_eq(xa_air_v_op_tag(lhs), al_sym("var")), [&]() { return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto rx = al_if(al_eq(xa_air_v_op_tag(rhs), al_sym("var")), [&]() { return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto need_tl = al_or(f32_p, [&]() -> AlVal { return (lx < int64_t{0}); });
  const auto need_tr = al_or(f32_p, [&]() -> AlVal { return (rx < int64_t{0}); });
  const auto tl = [&]() -> AlVal {
    if (!al_truthy(need_tl)) {
      return lx;
    } else {
      return xa_be_x64_pick_xmm_temp(
        fr,
        al_if((rx >= int64_t{0}), [&]() { return al_list(rx); }, [&]() { return nullptr; })
      );
    }
  }();
  const auto tr = [&]() -> AlVal {
    if (!al_truthy(need_tr)) {
      return rx;
    } else {
      return xa_be_x64_pick_xmm_temp(
        fr,
        al_list(
          tl,
          al_if((lx >= int64_t{0}), [&]() { return lx; }, [&]() { return int64_t{-1}; })
        )
      );
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(need_tl)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tl, _x_th_1);
      return xa_be_x64_load_op_xmm_typed(
        lhs,
        (al_truthy(f32_p) ? "f32" : "f64"),
        tl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
    } else {
      return st;
    }
  }();
  const auto s0b = al_if(al_truthy(f32_p), [&]() { return xa_be_x64_emit(al_list(int64_t{116}, tl, tl), s0); }, [&]() { return s0; });
  const auto s1 = [&]() -> AlVal {
    if (al_truthy(need_tr)) {
      [[maybe_unused]] const auto _x_th_1 = s0b;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp1, tr, _x_th_1);
      return xa_be_x64_load_op_xmm_typed(
        rhs,
        (al_truthy(f32_p) ? "f32" : "f64"),
        tr,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
    } else {
      return s0b;
    }
  }();
  const auto s1b = al_if(al_truthy(f32_p), [&]() { return xa_be_x64_emit(al_list(int64_t{116}, tr, tr), s1); }, [&]() { return s1; });
  const auto s2 = xa_be_x64_emit(al_list(int64_t{91}, tl, tr), s1b);
  const auto s3 = al_if(al_truthy(need_tr), [&]() { return xa_be_x64_emit_xmm_tmp_rest(fr, tr, int64_t{5}, tmp1, s2); }, [&]() { return s2; });
  const auto s4 = al_if(al_truthy(need_tl), [&]() { return xa_be_x64_emit_xmm_tmp_rest(fr, tl, int64_t{5}, tmp0, s3); }, [&]() { return s3; });
  return al_cons(pred, s4);
}

/// Materialize an IEEE-754 floating-point comparison (ordered/unordered NaN semantics) to 0/1 in a GPR.
[[nodiscard]] AlVal xa_be_x64_emit_fcmp(auto dst_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto res = xa_be_x64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st);
  const auto pred = al_head(res);
  const auto s4 = al_tail(res);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
  const auto t0 = al_if((dg < int64_t{0}), [&]() { return xa_be_x64_pick_gpr_temp(nullptr); }, [&]() { return int64_t{-1}; });
  const auto rd2 = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return t0; });
  const auto s5 = al_if((dg < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, rd2), s4); }, [&]() { return s4; });
  const auto s6 = [&]() -> AlVal {
    if (al_equal(pred, "oeq") || al_equal(pred, "eq")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "e", rd2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{76}, "b", rd2, int64_t{11}), _x_th_4);
    } else if (al_equal(pred, "ueq")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "e", rd2), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
    } else if (al_equal(pred, "one")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "ne", rd2), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
    } else if (al_equal(pred, "une") || al_equal(pred, "ne")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "ne", rd2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{1}), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{76}, "b", rd2, int64_t{11}), _x_th_4);
    } else if (al_equal(pred, "ult") || al_equal(pred, "ugt")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "b", rd2), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
    } else if (al_equal(pred, "ule") || al_equal(pred, "uge")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "be", rd2), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
    } else if (al_equal(pred, "ord")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "ae", rd2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{1}), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{76}, "ne", rd2, int64_t{11}), _x_th_4);
    } else if (al_equal(pred, "uno")) {
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "b", rd2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{76}, "ne", rd2, int64_t{11}), _x_th_4);
    } else {
      const auto cc = [&]() -> AlVal {
        if (al_equal(pred, "ole") ||
          al_equal(pred, "le") ||
          al_equal(pred, "oge") ||
          al_equal(pred, "ge")) {
          return "ae";
        } else {
          return "a";
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, cc, rd2), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{141}, rd2), _x_th_2);
    }
  }();
  if (dg >= int64_t{0}) {
    return s6;
  } else {
    [[maybe_unused]] const auto _x_th_1 = s6;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_store_gpr(dst_xloc, rd2, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{2}, rd2, int64_t{5}, tmp0), _x_th_2);
  }
}

/// Emit a runtime CPUID feature-bit probe (preserving rbx, checking max leaf and optional
/// OSXSAVE/XGETBV YMM state) returning 0/1.
[[nodiscard]] AlVal xa_be_x64_emit_cpuid_bit(auto leaf, auto subleaf, auto reg_id, auto mask, auto need_xgetbv, auto d0_xloc, auto fr, auto st) {
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto lfail_r = xa_be_x64_new_lbl(".Lcpf_", st);
  const auto lfail = al_head(lfail_r);
  const auto ldone_r = xa_be_x64_new_lbl(".Lcpd_", al_tail(lfail_r));
  const auto ldone = al_head(ldone_r);
  const auto is_ext = (leaf >= int64_t{2147483648LL});
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      al_list(
        int64_t{4},
        int64_t{0},
        (al_truthy(is_ext) ? int64_t{2147483648LL} : int64_t{0})
      ),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{103}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, leaf), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, int64_t{11}), _x_th_5);
    return xa_be_x64_emit(al_list(int64_t{5}, "b", lfail), _x_th_6);
  }();
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(need_xgetbv)) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{1}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{103}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{1}, int64_t{402653184}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{1}, int64_t{402653184}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lfail), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{27}, int64_t{1}, int64_t{1}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{104}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{6}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{0}, int64_t{6}), _x_th_9);
      return xa_be_x64_emit(al_list(int64_t{5}, "ne", lfail), _x_th_10);
    } else {
      return st1;
    }
  }();
  const auto st3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, leaf), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{1}, subleaf), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{103}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, mask), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{28}, reg_id, int64_t{11}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{5}, "e", lfail), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{0}, lfail), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_11);
    return xa_be_x64_emit(al_list(int64_t{2}, int64_t{3}, int64_t{5}, tmp0), _x_th_12);
  }();
  return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, st3);
}

/// Lower l.cpu.has for named x86-64 ISA features (sse2, sse4.2, popcnt, fma, avx2, bmi1/tzcnt, bmi2, lzcnt) by CPUID,
/// and `avx2-fma` (the vectorizer's 256-bit arm select) as one load of the cached startup flag `rt_has_avx2_fma` (AVX2 +
/// FMA + OS-enabled YMM state, see m4b_detect_cpu_features), which clobbers no register beyond the destination.
[[nodiscard]] AlVal xa_be_x64_emit_cpu_has(auto d0_xloc, auto args, auto fr, auto st) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto raw = al_if(((!al_is_null(a0)) && al_is_str(xa_air_v_op_arg1(a0))), [&]() { return al_string_downcase(xa_air_v_op_arg1(a0)); }, [&]() { return ""; });
  const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
  if (al_equal(raw, "avx2-fma") ||
    al_equal(raw, "f16c") ||
    al_equal(raw, "sse41") ||
    al_equal(raw, "avx512vl-dq")) {
    const auto label = [&]() -> AlVal {
      if (al_equal(raw, "f16c")) {
        return "rt_has_f16c";
      } else if (al_equal(raw, "sse41")) {
        return "rt_has_sse41";
      } else if (al_equal(raw, "avx512vl-dq")) {
        return "rt_has_avx512vl_dq";
      } else {
        return "rt_has_avx2_fma";
      }
    }();
    if (dg >= int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{16}, dg, label), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{16}, int64_t{11}, label), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_2);
    }
  } else if (al_equal(raw, "sse2")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{1},
      int64_t{0},
      int64_t{2},
      int64_t{67108864},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "sse4.1")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{524288},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "sse4.2")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{1048576},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "popcnt")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{8388608},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "fma")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{4096},
      true,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "avx2")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{7},
      int64_t{0},
      int64_t{3},
      int64_t{32},
      true,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "bmi1") || al_equal(raw, "tzcnt")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{7},
      int64_t{0},
      int64_t{3},
      int64_t{8},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "bmi2")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{7},
      int64_t{0},
      int64_t{3},
      int64_t{256},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else if (al_equal(raw, "lzcnt")) {
    return xa_be_x64_emit_cpuid_bit(
      int64_t{2147483649LL},
      int64_t{0},
      int64_t{1},
      int64_t{32},
      nullptr,
      d0_xloc,
      fr,
      st
    );
  } else {
    return xa_be_x64_store_const_xloc(
      d0_xloc,
      al_list(al_sym("imm-i"), int64_t{0}),
      nullptr,
      nullptr,
      st
    );
  }
}

/// Lower l.tc.load from a named thread-context `gs:` slot (direct displacement or indexed off `gs:[0]`).
[[nodiscard]] AlVal xa_be_x64_emit_tc_load(auto dst_xloc, auto args, auto d0_ty, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto sname = xa_air_v_tc_slot_name(al_head(rem));
  const auto sinfo = xa_air_tc_slot_info(sname);
  const auto off = al_nth(int64_t{0}, sinfo);
  const auto has_idx = (xa_list_len(rem) >= int64_t{2});
  const auto op_idx = al_if(al_truthy(has_idx), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
  const auto idx_imm = al_and(
    has_idx,
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(op_idx), al_sym("imm-i")),
        [&]() -> AlVal {
          return xa_be_x64_i32_fits((off + (int64_t{8} * xa_air_v_op_arg1(op_idx))));
        }
      );
    }
  );
  const auto eff_off = al_if(al_truthy(idx_imm), [&]() { return (off + (int64_t{8} * xa_air_v_op_arg1(op_idx))); }, [&]() { return off; });
  if ((!al_truthy(has_idx)) || al_truthy(idx_imm)) {
    if (al_truthy(xa_air_v_float_type_p(d0_ty))) {
      const auto dx = xa_be_x64_op_xmm_id(dst_xloc);
      if (dx >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, eff_off), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{79}, dx, int64_t{11}), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, eff_off), _x_th_1);
        return xa_be_x64_store_gpr(dst_xloc, int64_t{11}, _x_th_2);
      }
    } else {
      const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
      if (dg >= int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{70}, dg, eff_off), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, eff_off), _x_th_1);
        return xa_be_x64_store_gpr(dst_xloc, int64_t{11}, _x_th_2);
      }
    }
  } else {
    const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
    const auto areg = xa_be_x64_pick_gpr_temp(al_if((dg >= int64_t{0}), [&]() { return al_list(dg); }, [&]() { return nullptr; }));
    const auto t0 = xa_be_x64_pick_gpr_temp(al_if((dg >= int64_t{0}), [&]() { return al_list(dg, areg); }, [&]() { return al_list(areg); }));
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto tmp1 = xa_be_x64_fr_tmp1(fr);
    const auto mty = (al_truthy(xa_air_v_float_type_p(d0_ty)) ? "f64" : "i64");
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, areg), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, t0), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{34}, areg, int64_t{3}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{70}, t0, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{23}, areg, t0), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp1), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_load_from_mem(dst_xloc, mty, areg, off, fr, _x_th_8);
    return xa_be_x64_emit(al_list(int64_t{2}, areg, int64_t{5}, tmp0), _x_th_9);
  }
}

/// Emit a direct store into thread-context slot `[gs:off]` from a GPR, XMM register, i32 immediate, or materialized operand.
[[nodiscard]] AlVal xa_be_x64_emit_tc_store_direct(auto off, auto op_v, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_v), al_sym("var"));
  const auto vxloc = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_gpr_id(vxloc); }, [&]() { return int64_t{-1}; });
  const auto vx = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_xmm_id(vxloc); }, [&]() { return int64_t{-1}; });
  if (vg >= int64_t{0}) {
    return xa_be_x64_emit(al_list(int64_t{71}, off, vg), st);
  } else if (vx >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{80}, int64_t{11}, vx), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{71}, off, int64_t{11}), _x_th_2);
  } else {
    const auto imm32 = xa_be_x64_const_i32_if_ok(op_v, nullptr, data_map);
    if (!al_is_null(imm32)) {
      return xa_be_x64_emit(al_list(int64_t{150}, off, imm32), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_v, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{71}, off, int64_t{11}), _x_th_2);
    }
  }
}

/// Lower l.tc.store into a named thread-context `gs:` slot (2-arg direct or 3-arg indexed).
[[nodiscard]] AlVal xa_be_x64_emit_tc_store(auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto sname = xa_air_v_tc_slot_name(al_head(rem));
  const auto sinfo = xa_air_tc_slot_info(sname);
  const auto off = al_nth(int64_t{0}, sinfo);
  const auto nrem = xa_list_len(rem);
  if (nrem == int64_t{2}) {
    return xa_be_x64_emit_tc_store_direct(
      off,
      al_nth(int64_t{1}, rem),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    const auto op_idx = al_nth(int64_t{1}, rem);
    const auto op_v = al_nth(int64_t{2}, rem);
    const auto idx_imm = al_and(
      al_eq(xa_air_v_op_tag(op_idx), al_sym("imm-i")),
      [&]() -> AlVal {
        return xa_be_x64_i32_fits((off + (int64_t{8} * xa_air_v_op_arg1(op_idx))));
      }
    );
    const auto vg = al_if(al_eq(xa_air_v_op_tag(op_v), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "i64"; });
    if (al_truthy(idx_imm)) {
      return xa_be_x64_emit_tc_store_direct(
        (off + (int64_t{8} * xa_air_v_op_arg1(op_idx))),
        op_v,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      const auto areg = xa_be_x64_pick_gpr_temp(al_if((vg >= int64_t{0}), [&]() { return al_list(vg); }, [&]() { return nullptr; }));
      const auto tmp0 = xa_be_x64_fr_tmp0(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, areg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{34}, areg, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{23}, areg, int64_t{11}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_store_to_mem(
        mty,
        areg,
        off,
        op_v,
        nullptr,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_6
      );
      return xa_be_x64_emit(al_list(int64_t{2}, areg, int64_t{5}, tmp0), _x_th_7);
    }
  }
}

/// Return the lane bitmask (0xff, 0xffff, or 0xffffffff) for sub-64-bit atomic emulation.
[[nodiscard]] AlVal xa_be_x64_sub64_mask(auto mty) {
  if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
    return int64_t{255};
  } else if (al_equal(mty, "i16")) {
    return int64_t{65535};
  } else {
    return int64_t{4294967295LL};
  }
}

/// Atomic CAS retry loop for <64b widths (i8, i16, i32, f32) mapped onto aligned 64-bit qword
[[nodiscard]] AlVal xa_be_x64_emit_sub64_atomic(auto kind, auto mty, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto op_base = al_nth(int64_t{0}, args);
  const auto op_off = al_nth(int64_t{1}, args);
  const auto is_cas = al_equal(kind, "cas");
  const auto is_xadd = al_equal(kind, "xadd");
  const auto is_store = al_equal(kind, "store");
  const auto op_old = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  const auto op_val = al_if(al_truthy(is_cas), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return al_nth(int64_t{2}, args); });
  const auto mask = xa_be_x64_sub64_mask(mty);
  const auto d0_xloc = al_if(al_is_pair(dsts), [&]() { return xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{0}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto d1_xloc = al_if((al_truthy(is_cas) && (xa_list_len(dsts) >= int64_t{2})), [&]() { return xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto d0g = al_if(al_is_null(d0_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_gpr_id(d0_xloc); });
  const auto d1g = al_if(al_is_null(d1_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_gpr_id(d1_xloc); });
  const auto save_rax = ((!(d0g == int64_t{0})) && (!(d1g == int64_t{0})));
  const auto t0 = xa_be_x64_pick_gpr_temp(al_list(int64_t{0}, int64_t{1}));
  const auto t1 = xa_be_x64_pick_gpr_temp(al_list(int64_t{0}, int64_t{1}, t0));
  const auto t2 = xa_be_x64_pick_gpr_temp(al_list(int64_t{0}, int64_t{1}, t0, t1));
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto tmp2 = xa_be_x64_fr_tmp2(fr);
  const auto tmp3 = xa_be_x64_fr_tmp3(fr);
  const auto lloop_r = xa_be_x64_new_lbl(".Ls64lp_", st);
  const auto lloop = al_head(lloop_r);
  const auto lfail_r = xa_be_x64_new_lbl(".Ls64fl_", al_tail(lloop_r));
  const auto lfail = al_head(lfail_r);
  const auto ldone_r = xa_be_x64_new_lbl(".Ls64dn_", al_tail(lfail_r));
  const auto ldone = al_head(ldone_r);
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{1}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{18}, t0), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{18}, t1), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{18}, t2), _x_th_4);
  }();
  const auto s0b = al_if(al_truthy(save_rax), [&]() { return xa_be_x64_emit(al_list(int64_t{18}, int64_t{0}), s0); }, [&]() { return s0; });
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0b;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      op_val,
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{11}), _x_th_2);
  }();
  const auto s1b = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        op_old,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp3, int64_t{11}), _x_th_2);
    } else {
      return s1;
    }
  }();
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s1b;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_addr_add(
      int64_t{11},
      op_base,
      op_off,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{1}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{1}, int64_t{3}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{1}, t0, int64_t{11}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{31}, t0, int64_t{-8}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, mask), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{57}, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{62}, int64_t{11}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{11}), _x_th_10);
    return xa_be_x64_emit(al_list(int64_t{2}, t1, int64_t{5}, tmp1), _x_th_11);
  }();
  const auto s2b = [&]() -> AlVal {
    if (al_equal(mty, "b1")) {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, t1, t1), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{140}, "ne", t1), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{141}, t1), _x_th_3);
    } else if (al_equal(mty, "i8")) {
      return xa_be_x64_emit(al_list(int64_t{31}, t1, int64_t{255}), s2);
    } else if (al_equal(mty, "i16")) {
      return xa_be_x64_emit(al_list(int64_t{31}, t1, int64_t{65535}), s2);
    } else {
      return xa_be_x64_emit(al_list(int64_t{56}, t1, t1), s2);
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      const auto st_o = xa_be_x64_emit(al_list(int64_t{2}, t2, int64_t{5}, tmp3), s2b);
      if (al_equal(mty, "b1")) {
        [[maybe_unused]] const auto _x_th_1 = st_o;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, t2, t2), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{140}, "ne", t2), _x_th_2);
        return xa_be_x64_emit(al_list(int64_t{141}, t2), _x_th_3);
      } else if (al_equal(mty, "i8")) {
        return xa_be_x64_emit(al_list(int64_t{31}, t2, int64_t{255}), st_o);
      } else if (al_equal(mty, "i16")) {
        return xa_be_x64_emit(al_list(int64_t{31}, t2, int64_t{65535}), st_o);
      } else {
        return xa_be_x64_emit(al_list(int64_t{56}, t2, t2), st_o);
      }
    } else {
      return s2b;
    }
  }();
  const auto s4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{0}, t0, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{0}, lloop), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{0}), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{58}, int64_t{0}), _x_th_4);
  }();
  const auto s4b = [&]() -> AlVal {
    if (al_equal(mty, "b1")) {
      [[maybe_unused]] const auto _x_th_1 = s4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{255}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{140}, "ne", int64_t{0}), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{141}, int64_t{0}), _x_th_4);
    } else if (al_equal(mty, "i8")) {
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{255}), s4);
    } else if (al_equal(mty, "i16")) {
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{65535}), s4);
    } else {
      return xa_be_x64_emit(al_list(int64_t{56}, int64_t{0}, int64_t{0}), s4);
    }
  }();
  const auto s4c = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp2, int64_t{0}), s4b);
  const auto s5 = [&]() -> AlVal {
    if (al_truthy(is_cas)) {
      [[maybe_unused]] const auto _x_th_1 = s4c;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, t2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lfail), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, t1), _x_th_3);
    } else if (al_truthy(is_xadd)) {
      [[maybe_unused]] const auto _x_th_1 = s4c;
      return xa_be_x64_emit(al_list(int64_t{23}, int64_t{0}, t1), _x_th_1);
    } else {
      [[maybe_unused]] const auto _x_th_1 = s4c;
      return xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, t1), _x_th_1);
    }
  }();
  const auto s5b = [&]() -> AlVal {
    if (al_equal(mty, "b1")) {
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{1}), s5);
    } else if (al_equal(mty, "i8")) {
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{255}), s5);
    } else if (al_equal(mty, "i16")) {
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{65535}), s5);
    } else {
      return xa_be_x64_emit(al_list(int64_t{56}, int64_t{0}, int64_t{0}), s5);
    }
  }();
  const auto s6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s5b;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{57}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp1), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{0}, int64_t{5}, tmp0), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{26}, int64_t{11}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{19}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{0}, int64_t{5}, tmp1), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{74}, t0, int64_t{0}, int64_t{11}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lloop), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{1}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp3, int64_t{11}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{0}, lfail), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp3, int64_t{11}), _x_th_16);
    return xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_17);
  }();
  const auto s9 = al_if(al_truthy(save_rax), [&]() { return xa_be_x64_emit(al_list(int64_t{19}, int64_t{0}), s6); }, [&]() { return s6; });
  const auto s10 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s9;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{19}, t2), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{19}, t1), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{19}, t0), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{19}, int64_t{1}), _x_th_4);
  }();
  const auto s11 = [&]() -> AlVal {
    if (al_is_null(d0_xloc)) {
      return s10;
    } else {
      [[maybe_unused]] const auto _x_th_1 = s10;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_wrap_reg_width(int64_t{11}, mty, true, _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_3);
    }
  }();
  if (!al_is_null(d1_xloc)) {
    [[maybe_unused]] const auto _x_th_1 = s11;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp3), _x_th_1);
    return xa_be_x64_store_gpr(d1_xloc, int64_t{11}, _x_th_2);
  } else {
    return s11;
  }
}

/// SIMD type helper: (list ety lanes eb tot-bytes)
[[nodiscard]] AlVal xa_be_x64_vec_info(auto vty) {
  if (al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec"))) {
    const auto ety = al_str(al_nth(int64_t{1}, vty));
    const auto lanes = al_nth(int64_t{2}, vty);
    const auto eb = xa_air_scalar_type_bytes(ety);
    return al_list(ety, lanes, eb, al_fx_mul(lanes, eb));
  } else {
    return al_list("f64", int64_t{2}, int64_t{8}, int64_t{16});
  }
}

/// Lower 128-bit (or sub-128-bit 4B/8B) vector memory loads into an XMM register or SIMD spill slot (a folded
/// displacement, xa-be-x64-vsib-fold-fn, rides on the final load). Uses reserved scratch r11 so no live GPR is spilled.
[[nodiscard]] AlVal xa_be_x64_emit_v_load(auto d0_xloc, auto d0_ty, auto rem, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_x64_vec_info(d0_ty);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto d = xa_be_x64_v_ext_disp(al_tail(al_tail(rem)));
  const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save_op(fr, int64_t{98}, tmp0, tx, st); }, [&]() { return st; });
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_addr_add(
      int64_t{11},
      al_nth(int64_t{0}, rem),
      al_nth(int64_t{1}, rem),
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      [&]() -> AlVal {
        if (tb <= int64_t{4}) {
          return al_list(int64_t{114}, tx, int64_t{11}, d);
        } else if (tb <= int64_t{8}) {
          return al_list(int64_t{95}, tx, int64_t{11}, d);
        } else {
          return al_list(int64_t{97}, tx, int64_t{11}, d);
        }
      }(),
      _x_th_2
    );
    return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
  }();
  if (dx < int64_t{0}) {
    return xa_be_x64_emit_xmm_tmp_rest_op(fr, int64_t{97}, tx, tmp0, s1);
  } else {
    return s1;
  }
}

/// Lower 128-bit (or sub-128-bit 4B/8B) vector memory stores from an XMM operand (with any folded displacement).
/// Loads the value into `tx` before computing the address into reserved scratch `r11` so no live GPR is spilled.
[[nodiscard]] AlVal xa_be_x64_emit_v_store(auto vty, auto rem, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_x64_vec_info(vty);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto tx = xa_be_x64_pick_xmm_temp(fr, nullptr);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto d = xa_be_x64_v_ext_disp(al_tail(al_tail(al_tail(rem))));
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, int64_t{98}, tmp0, tx, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm(al_nth(int64_t{2}, rem), tx, loc_map, vmap, fr, data_map, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_addr_add(
    int64_t{11},
    al_nth(int64_t{0}, rem),
    al_nth(int64_t{1}, rem),
    loc_map,
    vmap,
    fr,
    data_map,
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(
    [&]() -> AlVal {
      if (tb <= int64_t{4}) {
        return al_list(int64_t{115}, int64_t{11}, d, tx);
      } else if (tb <= int64_t{8}) {
        return al_list(int64_t{96}, int64_t{11}, d, tx);
      } else {
        return al_list(int64_t{98}, int64_t{11}, d, tx);
      }
    }(),
    _x_th_4
  );
  return xa_be_x64_emit_xmm_tmp_rest_op(fr, int64_t{97}, tx, tmp0, _x_th_5);
}

/// Precompute the 64-bit replicated lane pattern for a compile-time integer v.broadcast constant (i8/i16/i32/i64).
/// Returns a signed two's-complement i64 suitable for opcode 4 (mov-ri / movabs), or nil for non-integer lanes.
[[nodiscard]] AlVal xa_be_x64_const_bcast_rep64(auto ety, auto imm) {
  if (al_equal(ety, "i8")) {
    const auto c = al_mod(imm, int64_t{256});
    if (c == int64_t{0}) {
      return int64_t{0};
    } else {
      return xa_be_x64_u64_to_i64((c * int64_t{72340172838076673LL}));
    }
  } else if (al_equal(ety, "i16")) {
    const auto c = al_mod(imm, int64_t{65536});
    if (c == int64_t{0}) {
      return int64_t{0};
    } else {
      return xa_be_x64_u64_to_i64((c * int64_t{281479271743489LL}));
    }
  } else if (al_equal(ety, "i32")) {
    const auto c = al_mod(imm, int64_t{4294967296LL});
    if (c == int64_t{0}) {
      return int64_t{0};
    } else {
      return xa_be_x64_u64_to_i64((c * int64_t{4294967297LL}));
    }
  } else if (al_equal(ety, "i64")) {
    const auto c = al_mod(imm, al_big_int("18446744073709551616"));
    if (c == int64_t{0}) {
      return int64_t{0};
    } else {
      return xa_be_x64_u64_to_i64(c);
    }
  } else {
    return nullptr;
  }
}

/// Emit a deduplicated 16-byte static data constant and load it into `tx` via single-instruction RIP-relative `movdqu`,
/// avoiding `lea r11`, `r11` clobber, 10-byte `movabsq`, GPR->XMM crossing, and `punpcklqdq`.
// local
[[nodiscard]] AlVal xa_be_x64_emit_const_v16_load(auto rep64, auto tx, auto st) {
  return xa_be_x64_emit_pool_v16_load(rep64, rep64, "xbx_vb16_", tx, st);
}

/// Lower v.broadcast by replicating a scalar across all 128-bit XMM lanes (movddup, shifts+punpcklqdq, or byte-splat multiply).
[[nodiscard]] AlVal xa_be_x64_emit_v_broadcast(auto d0_xloc, auto d0_ty, auto src_op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_x64_vec_info(d0_ty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto const_rep = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("imm-i")), [&]() { return xa_be_x64_const_bcast_rep64(ety, xa_air_v_op_arg1(src_op)); }, [&]() { return nullptr; });
  const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), st); }, [&]() { return st; });
  const auto s1 = [&]() -> AlVal {
    if (al_equal(ety, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{101}, tx, tx), _x_th_2);
    } else if (al_equal(ety, "f32")) {
      const auto t0 = xa_be_x64_pick_gpr_temp(nullptr);
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, t0), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{80}, int64_t{11}, tx), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{56}, int64_t{11}, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{1}, t0, int64_t{11}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{34}, t0, int64_t{32}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{11}, t0), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{79}, tx, int64_t{11}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{85}, tx, tx), _x_th_9);
      return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp1), _x_th_10);
    } else if (!al_is_null(const_rep)) {
      if (const_rep == int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{168}, tx, tx), s0);
      } else {
        return xa_be_x64_emit_const_v16_load(const_rep, tx, s0);
      }
    } else if (al_equal(ety, "i64")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        src_op,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{79}, tx, int64_t{11}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{85}, tx, tx), _x_th_3);
    } else if (al_equal(ety, "i32")) {
      const auto t0 = xa_be_x64_pick_gpr_temp(nullptr);
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, t0), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
        src_op,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{56}, int64_t{11}, int64_t{11}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, t0, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{34}, t0, int64_t{32}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{11}, t0), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{79}, tx, int64_t{11}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{85}, tx, tx), _x_th_8);
      return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp1), _x_th_9);
    } else {
      const auto t0 = xa_be_x64_pick_gpr_temp(nullptr);
      const auto mask = (al_equal(ety, "i16") ? int64_t{65535} : int64_t{255});
      const auto mul_k = (al_equal(ety, "i16") ? int64_t{281479271743489LL} : int64_t{72340172838076673LL});
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, t0), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
        src_op,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, mask), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, t0, mul_k), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{37}, int64_t{11}, t0), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{79}, tx, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{85}, tx, tx), _x_th_7);
      return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp1), _x_th_8);
    }
  }();
  const auto s2 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s1);
  if (dx < int64_t{0}) {
    return xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{5}, tmp0), s2);
  } else {
    return s2;
  }
}

/// Sign-extend rax (0) and r11 (11) to lane width `ety` and compute signed `rax > r11` as -1 / 0 in rax.
// local
[[nodiscard]] AlVal xa_be_x64_simd_int_cmpgt(auto ety, auto st) {
  const auto sh = [&]() -> AlVal {
    if (al_equal(ety, "i8")) {
      return int64_t{56};
    } else if (al_equal(ety, "i16")) {
      return int64_t{48};
    } else if (al_equal(ety, "i32")) {
      return int64_t{32};
    } else {
      return int64_t{0};
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (sh > int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{0}, sh), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{36}, int64_t{0}, sh), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, sh), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{36}, int64_t{11}, sh), _x_th_4);
    } else {
      return st;
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = s0;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, int64_t{11}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{-1}), _x_th_3);
  return xa_be_x64_emit(al_list(int64_t{76}, "g", int64_t{0}, int64_t{11}), _x_th_4);
}

/// Emit scalar emulation for one SIMD lane (f32, f64 or integer i8/i16/i32/i64) operating in tmp0/tmp1/tmp2; an op
/// the lane type has no emulation for fails closed instead of falling into another op's sequence.
[[nodiscard]] AlVal xa_be_x64_simd_lane_step(auto opstr, auto ety, auto off, auto tmp0, auto tmp1, auto tmp2, auto tx, auto t2, auto st) {
  const auto d_a = al_fx_add(tmp0, off);
  const auto d_b = al_fx_add(tmp1, off);
  const auto d_c = al_fx_add(tmp2, off);
  const auto fopc = xa_be_x64_simd_flt_lane_opc(opstr, ety);
  if (!al_is_null(fopc)) {
    return xa_be_x64_simd_flt_lane_binop(fopc, ety, d_a, d_b, tx, t2, st);
  } else if (al_equal(ety, "f64")) {
    throw std::runtime_error(al_str(al_cat("x64 SIMD: no f64 lane emulation for ", opstr)));
  } else if (al_equal(ety, "f32")) {
    if (al_equal(opstr, "v.fma")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{114}, tx, int64_t{5}, d_a), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{114}, t2, int64_t{5}, d_b), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{116}, tx, tx), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{116}, t2, t2), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{88}, tx, t2), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{114}, t2, int64_t{5}, d_c), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{116}, t2, t2), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{86}, tx, t2), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{117}, tx, tx), _x_th_9);
      return xa_be_x64_emit(al_list(int64_t{115}, int64_t{5}, d_a, tx), _x_th_10);
    } else if (al_equal(opstr, "v.cmpeq") || al_equal(opstr, "v.cmpgt")) {
      const auto lf_r = xa_be_x64_new_lbl(".Lvf32cf_", st);
      const auto lf = al_head(lf_r);
      const auto ldn_r = xa_be_x64_new_lbl(".Lvf32cd_", al_tail(lf_r));
      const auto ldn = al_head(ldn_r);
      const auto s0 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{114}, tx, int64_t{5}, d_a), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{114}, t2, int64_t{5}, d_b), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{116}, tx, tx), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{116}, t2, t2), _x_th_4);
        return xa_be_x64_emit(al_list(int64_t{91}, tx, t2), _x_th_5);
      }();
      const auto s1 = [&]() -> AlVal {
        if (al_equal(opstr, "v.cmpgt")) {
          return xa_be_x64_emit(al_list(int64_t{5}, "be", lf), s0);
        } else {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "b", lf), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{5}, "ne", lf), _x_th_2);
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{-1}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{0}, lf), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_5);
      return xa_be_x64_emit(al_list(int64_t{136}, int64_t{5}, d_a, int64_t{11}), _x_th_6);
    } else {
      throw std::runtime_error(al_str(al_cat("x64 SIMD: no f32 lane emulation for ", opstr)));
    }
  } else {
    const auto ld_ins = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return int64_t{38};
      } else if (al_equal(ety, "i32")) {
        return int64_t{135};
      } else {
        return int64_t{2};
      }
    }();
    const auto s1 = [&]() -> AlVal {
      if (al_equal(ety, "i16")) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{0}, int64_t{5}, d_a), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
          al_list(int64_t{38}, int64_t{11}, int64_t{5}, al_fx_add(d_a, int64_t{1})),
          _x_th_2
        );
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, int64_t{8}), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{25}, int64_t{0}, int64_t{11}), _x_th_4);
      } else {
        return xa_be_x64_emit(al_list(ld_ins, int64_t{0}, int64_t{5}, d_a), st);
      }
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_equal(ety, "i16")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{5}, d_b), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{0}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
          al_list(int64_t{38}, int64_t{0}, int64_t{5}, al_fx_add(d_b, int64_t{1})),
          _x_th_3
        );
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{0}, int64_t{8}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_5);
        return xa_be_x64_emit(al_list(int64_t{19}, int64_t{0}), _x_th_6);
      } else {
        return xa_be_x64_emit(al_list(ld_ins, int64_t{11}, int64_t{5}, d_b), s1);
      }
    }();
    const auto s3 = [&]() -> AlVal {
      if (al_equal(opstr, "v.add")) {
        return xa_be_x64_emit(al_list(int64_t{23}, int64_t{0}, int64_t{11}), s2);
      } else if (al_equal(opstr, "v.sub")) {
        return xa_be_x64_emit(al_list(int64_t{24}, int64_t{0}, int64_t{11}), s2);
      } else if (al_equal(opstr, "v.mul")) {
        return xa_be_x64_emit(al_list(int64_t{37}, int64_t{0}, int64_t{11}), s2);
      } else if (al_equal(opstr, "v.fma")) {
        const auto s3a = xa_be_x64_emit(al_list(int64_t{37}, int64_t{0}, int64_t{11}), s2);
        if (al_equal(ety, "i16")) {
          [[maybe_unused]] const auto _x_th_1 = s3a;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{5}, d_c), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{23}, int64_t{0}, int64_t{11}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
            al_list(int64_t{38}, int64_t{11}, int64_t{5}, al_fx_add(d_c, int64_t{1})),
            _x_th_3
          );
          [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, int64_t{8}), _x_th_4);
          return xa_be_x64_emit(al_list(int64_t{23}, int64_t{0}, int64_t{11}), _x_th_5);
        } else {
          [[maybe_unused]] const auto _x_th_1 = s3a;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(ld_ins, int64_t{11}, int64_t{5}, d_c), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{23}, int64_t{0}, int64_t{11}), _x_th_2);
        }
      } else if (al_equal(opstr, "v.cmpgt")) {
        return xa_be_x64_simd_int_cmpgt(ety, s2);
      } else if (al_equal(opstr, "v.min") || al_equal(opstr, "v.max")) {
        return xa_be_x64_simd_int_minmax(opstr, ety, s2);
      } else if (al_equal(opstr, "v.cmpeq")) {
        [[maybe_unused]] const auto _x_th_1 = s2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, int64_t{11}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{0}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{-1}), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}), _x_th_4);
      } else {
        throw std::runtime_error(al_str(al_cat("x64 SIMD: no integer lane emulation for ", opstr)));
      }
    }();
    if (al_equal(ety, "i8")) {
      return xa_be_x64_emit(al_list(int64_t{39}, int64_t{5}, d_a, int64_t{0}), s3);
    } else if (al_equal(ety, "i16")) {
      [[maybe_unused]] const auto _x_th_1 = s3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{39}, int64_t{5}, d_a, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{35}, int64_t{0}, int64_t{8}), _x_th_2);
      return xa_be_x64_emit(
        al_list(int64_t{39}, int64_t{5}, al_fx_add(d_a, int64_t{1}), int64_t{0}),
        _x_th_3
      );
    } else if (al_equal(ety, "i32")) {
      return xa_be_x64_emit(al_list(int64_t{136}, int64_t{5}, d_a, int64_t{0}), s3);
    } else {
      return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, d_a, int64_t{0}), s3);
    }
  }
}

/// Unroll scalar lane-by-lane emulation for SIMD ops without a baseline SSE2 instruction (e.g. v.cmpeq f64, i32/f32 ops).
[[nodiscard]] AlVal xa_be_x64_simd_lane_loop(auto opstr, auto ety, auto idx, auto lanes, auto eb, auto tmp0, auto tmp1, auto tmp2, auto tx, auto t2, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    const auto off = al_fx_mul(idx, eb);
    const auto st1 = [&]() -> AlVal {
      if (al_equal(ety, "f64") && (al_equal(opstr, "v.cmpeq") || al_equal(opstr, "v.cmpgt"))) {
        const auto lf_r = xa_be_x64_new_lbl(".Lvf64cf_", st);
        const auto lf = al_head(lf_r);
        const auto ldn_r = xa_be_x64_new_lbl(".Lvf64cd_", al_tail(lf_r));
        const auto ldn = al_head(ldn_r);
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{95}, tx, int64_t{5}, al_fx_add(tmp0, off)), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{95}, t2, int64_t{5}, al_fx_add(tmp1, off)), _x_th_2);
          return xa_be_x64_emit(al_list(int64_t{91}, tx, t2), _x_th_3);
        }();
        const auto s1 = [&]() -> AlVal {
          if (al_equal(opstr, "v.cmpgt")) {
            return xa_be_x64_emit(al_list(int64_t{5}, "be", lf), s0);
          } else {
            [[maybe_unused]] const auto _x_th_1 = s0;
            [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "b", lf), _x_th_1);
            return xa_be_x64_emit(al_list(int64_t{5}, "ne", lf), _x_th_2);
          }
        }();
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{-1}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{0}, lf), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_5);
        return xa_be_x64_emit(
          al_list(int64_t{3}, int64_t{5}, al_fx_add(tmp0, off), int64_t{11}),
          _x_th_6
        );
      } else {
        return xa_be_x64_simd_lane_step(opstr, ety, off, tmp0, tmp1, tmp2, tx, t2, st);
      }
    }();
    return xa_be_x64_simd_lane_loop(
      opstr,
      ety,
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      tmp0,
      tmp1,
      tmp2,
      tx,
      t2,
      st1
    );
  }
}

/// Spill vector inputs into tmp0..tmp2, run scalar lane-by-lane emulation, and reload the 128-bit result.
[[nodiscard]] AlVal xa_be_x64_emit_v_lane_op(auto opstr, auto d0_xloc, auto vty, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_x64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto tmp2 = xa_be_x64_fr_tmp2(fr);
  const auto bx = al_if(((!al_is_null(op_b)) && al_eq(xa_air_v_op_tag(op_b), al_sym("var"))), [&]() { return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto cx = al_if(((!al_is_null(op_c)) && al_eq(xa_air_v_op_tag(op_c), al_sym("var"))), [&]() { return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto tx = xa_be_x64_pick_xmm_temp(fr, al_list(bx, cx));
  const auto t2 = xa_be_x64_pick_xmm_temp(fr, al_list(tx, bx, cx));
  const auto is_fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{32}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{0}, tx), _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{16}, t2), _x_th_3);
  }();
  const auto s1 = al_if(al_truthy(is_fl), [&]() { return s0; }, [&]() { return xa_be_x64_emit(al_list(int64_t{18}, int64_t{0}), s0); });
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(op_a, tx, loc_map, vmap, fr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(op_b, tx, loc_map, vmap, fr, data_map, _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp1, tx), _x_th_4);
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_is_null(op_c)) {
      return s2;
    } else {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(op_c, tx, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp2, tx), _x_th_2);
    }
  }();
  const auto s4 = xa_be_x64_simd_lane_loop(
    opstr,
    ety,
    int64_t{0},
    lanes,
    eb,
    tmp0,
    tmp1,
    tmp2,
    tx,
    t2,
    s3
  );
  const auto s5 = al_if(al_truthy(is_fl), [&]() { return s4; }, [&]() { return xa_be_x64_emit(al_list(int64_t{19}, int64_t{0}), s4); });
  const auto s6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s5;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{97}, t2, int64_t{4}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{4}, int64_t{0}), _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{32}), _x_th_3);
  }();
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  if (dx >= int64_t{0}) {
    return xa_be_x64_emit(al_list(int64_t{97}, dx, int64_t{5}, tmp0), s6);
  } else {
    return xa_be_x64_mov_xloc(d0_xloc, al_cons(al_sym("mem-simd"), tmp0), fr, s6);
  }
}

/// Lower v.add, v.sub, v.mul, v.min, v.max, v.cmpeq, v.cmpgt using native SSE2 when available, else lane emulation.
[[nodiscard]] AlVal xa_be_x64_emit_v_binop(auto opstr, auto d0_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto op_a = al_nth(int64_t{0}, args);
  const auto op_b = al_nth(int64_t{1}, args);
  const auto vty = xa_air_v_op_type(op_a, valtbl);
  const auto vi = xa_be_x64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto opc = al_if((tb == int64_t{16}), [&]() { return xa_be_x64_v_binop_opc_16(opstr, ety); }, [&]() { return nullptr; });
  if (!al_is_null(opc)) {
    return xa_be_x64_emit_xmm_binop_ex(
      opc,
      d0_xloc,
      op_a,
      op_b,
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      al_if(al_truthy(xa_be_x64_v_float_p(ety)), [&]() { return ety; }, [&]() { return "i64"; }),
      nullptr,
      true
    );
  } else {
    return xa_be_x64_emit_v_lane_op(
      opstr,
      d0_xloc,
      vty,
      op_a,
      op_b,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  }
}

/// Find an allocated XMM operand, or report that it needs materialization.
[[nodiscard]] AlVal xa_be_x64_op_xmm_reg(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
  } else {
    return int64_t{-1};
  }
}

/// Preserve borrowed XMM/YMM temporaries around VEX ops, using 8-byte movsd when the function has no SIMD.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_save(auto xs, auto off, auto save, auto fr, auto st) {
  if (al_is_null(xs)) {
    return st;
  } else {
    const auto simd = xa_be_x64_fr_has_simd(fr);
    const auto step = (al_truthy(simd) ? int64_t{32} : int64_t{16});
    const auto ins = [&]() -> AlVal {
      if (al_truthy(simd)) {
        if (al_truthy(save)) {
          return al_list(int64_t{128}, int64_t{4}, off, al_head(xs));
        } else {
          return al_list(int64_t{127}, al_head(xs), int64_t{4}, off);
        }
      } else if (al_truthy(save)) {
        return al_list(int64_t{96}, int64_t{4}, off, al_head(xs));
      } else {
        return al_list(int64_t{95}, al_head(xs), int64_t{4}, off);
      }
    }();
    return xa_be_x64_fpx_save(al_tail(xs), al_fx_add(off, step), save, fr, xa_be_x64_emit(ins, st));
  }
}

/// F16C widens the low four half lanes; a legacy shuffle selects lanes 4..7 without modifying the input.
// local
[[nodiscard]] AlVal xa_be_x64_f16_widen(auto vec_p, auto dst, auto a, auto hi, auto lm, auto vm, auto fr, auto dm, auto st) {
  const auto dx = xa_be_x64_op_xmm_id(dst);
  const auto r = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  const auto saved = al_if(((dx < int64_t{0}) && (!(al_truthy(xa_be_x64_xmm_free_p(fr, r))))), [&]() { return al_list(r); }, [&]() { return nullptr; });
  const auto nb = (al_truthy(xa_be_x64_fr_has_simd(fr)) ? int64_t{32} : int64_t{16});
  const auto s = [&]() -> AlVal {
    if (!al_list_empty(saved)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, nb), _x_th_1);
      return xa_be_x64_fpx_save(saved, int64_t{0}, true, fr, _x_th_2);
    } else {
      return st;
    }
  }();
  const auto v = [&]() -> AlVal {
    if (al_truthy(vec_p)) {
      return xa_be_x64_load_op_xmm(a, r, lm, vm, fr, dm, s);
    } else {
      [[maybe_unused]] const auto _x_th_1 = s;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(a, int64_t{11}, lm, vm, fr, nullptr, dm, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{65535}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{79}, r, int64_t{11}), _x_th_3);
    }
  }();
  const auto o = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(hi), [&]() { return xa_be_x64_emit(al_list(int64_t{155}, r, r, int64_t{238}), v); }, [&]() { return v; });
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{225}, r, r), _x_th_1);
    return xa_be_x64_store_xmm(dst, r, fr, _x_th_2);
  }();
  if (!al_list_empty(saved)) {
    [[maybe_unused]] const auto _x_th_1 = o;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_fpx_save(saved, int64_t{0}, nullptr, fr, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, nb), _x_th_2);
  } else {
    return o;
  }
}

/// Narrow one lane and canonicalize every half NaN in the integer domain, ignoring the converted NaN's sign/payload.
// local
[[nodiscard]] AlVal xa_be_x64_f16_narrow_s(auto dst, auto x, auto lm, auto vm, auto fr, auto dm, auto st) {
  const auto r = xa_be_x64_pick_xmm_temp(fr, nullptr);
  const auto saved = al_if(al_truthy(xa_be_x64_xmm_free_p(fr, r)), [&]() { return nullptr; }, [&]() { return al_list(r); });
  const auto nb = (al_truthy(xa_be_x64_fr_has_simd(fr)) ? int64_t{32} : int64_t{16});
  const auto nan = xa_be_x64_new_lbl(".Lf16nan_", st);
  const auto done = xa_be_x64_new_lbl(".Lf16ok_", al_tail(nan));
  const auto s0 = [&]() -> AlVal {
    if (!al_list_empty(saved)) {
      [[maybe_unused]] const auto _x_th_1 = al_tail(done);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, nb), _x_th_1);
      return xa_be_x64_fpx_save(saved, int64_t{0}, true, fr, _x_th_2);
    } else {
      return al_tail(done);
    }
  }();
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm_typed(x, "f32", r, lm, vm, fr, dm, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{80}, int64_t{11}, r), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{56}, int64_t{11}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{79}, r, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{226}, r, r, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{80}, int64_t{11}, r), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{65535}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{64512}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{5}, "a", al_head(nan)), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{32768}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{5}, "ae", al_head(done)), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{31744}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{5}, "be", al_head(done)), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{0}, al_head(nan)), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{32256}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{0}, al_head(done)), _x_th_16);
    return xa_be_x64_store_gpr(dst, int64_t{11}, _x_th_17);
  }();
  if (!al_list_empty(saved)) {
    [[maybe_unused]] const auto _x_th_1 = s1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_fpx_save(saved, int64_t{0}, nullptr, fr, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, nb), _x_th_2);
  } else {
    return s1;
  }
}

/// Convert the two halves with RNE and blend in the positive canonical NaN using packed unordered masks.
// local
[[nodiscard]] AlVal xa_be_x64_f16_narrow_v(auto dst, auto lo, auto hi, auto lm, auto vm, auto fr, auto dm, auto st) {
  const auto avoid = al_list(
    xa_be_x64_op_xmm_id(dst),
    xa_be_x64_v_op_xid(lo, lm, vm, fr),
    xa_be_x64_v_op_xid(hi, lm, vm, fr)
  );
  const auto a = xa_be_x64_sdot_temp(avoid);
  const auto b = xa_be_x64_sdot_temp(al_cons(a, avoid));
  const auto m = xa_be_x64_sdot_temp(al_cons(b, al_cons(a, avoid)));
  const auto n = xa_be_x64_sdot_temp(al_cons(m, al_cons(b, al_cons(a, avoid))));
  const auto xs = al_list(a, b, m, n);
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{128}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_fpx_save(xs, int64_t{0}, true, fr, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(lo, m, lm, vm, fr, dm, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_load_op_xmm(hi, n, lm, vm, fr, dm, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{226}, a, m, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{226}, b, n, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{85}, a, b), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{223}, m, m, int64_t{3}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{223}, n, n, int64_t{3}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{222}, m, n), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(
    al_list(int64_t{4}, int64_t{11}, int64_t{9079395389357981184LL}),
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{79}, b, int64_t{11}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{85}, b, b), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{195}, b, m), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{224}, m, a), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{83}, m, b), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_x64_store_xmm(dst, m, fr, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_x64_fpx_save(xs, int64_t{0}, nullptr, fr, _x_th_18);
  return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{128}), _x_th_19);
}

/// Select only the hot, feature-marked FP16 forms; the other arm has already become an ordinary runtime call.
[[nodiscard]] AlVal xa_be_x64_emit_f16(auto ins, auto dst, auto lm, auto vm, auto fr, auto dm, auto st) {
  const auto op = xa_air_inst_op(ins);
  const auto args = xa_air_inst_args(ins);
  (void)(xa_be_x64_fpx_require(ins, "f16c"));
  if (al_equal(op, "l.f16.widen")) {
    return xa_be_x64_f16_widen(nullptr, dst, al_head(args), nullptr, lm, vm, fr, dm, st);
  } else if (al_equal(op, "l.f16.narrow")) {
    return xa_be_x64_f16_narrow_s(dst, al_head(args), lm, vm, fr, dm, st);
  } else if (al_equal(op, "v.f16.widen")) {
    return xa_be_x64_f16_widen(
      true,
      dst,
      al_head(args),
      al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{1})),
      lm,
      vm,
      fr,
      dm,
      st
    );
  } else {
    return xa_be_x64_f16_narrow_v(dst, al_head(args), al_nth(int64_t{1}, args), lm, vm, fr, dm, st);
  }
}

/// Use a negated-product FMA for scalar subtraction so input NaN signs are not changed before propagation.
[[nodiscard]] AlVal xa_be_x64_emit_hw_fma_ex(auto packed_p, auto sub_p, auto ety, auto dst, auto op_a, auto op_b, auto op_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_x64_op_xmm_id(dst);
  const auto ax = xa_be_x64_op_xmm_reg(op_a, loc_map, vmap, fr);
  const auto bx = xa_be_x64_op_xmm_reg(op_b, loc_map, vmap, fr);
  const auto cx = xa_be_x64_op_xmm_reg(op_c, loc_map, vmap, fr);
  const auto rd = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, al_list(ax, bx, cx)); });
  const auto forbid = al_list(rd, ax, bx, cx);
  const auto save_a = ((ax < int64_t{0}) || ((ax == rd) && (!(cx == rd))));
  const auto ra = al_if(al_truthy(save_a), [&]() { return xa_be_x64_pick_xmm_temp(fr, forbid); }, [&]() { return ax; });
  const auto same_ab = al_and(save_a, [&]() -> AlVal { return al_equal(op_a, op_b); });
  const auto save_b = ((!al_truthy(same_ab)) && ((bx < int64_t{0}) || ((bx == rd) && (!(cx == rd)))));
  const auto rb = [&]() -> AlVal {
    if (al_truthy(same_ab)) {
      return ra;
    } else if (al_truthy(save_b)) {
      return xa_be_x64_pick_xmm_temp(fr, al_cons(ra, forbid));
    } else {
      return bx;
    }
  }();
  const auto saved = xa_append_fast(
    al_if(((dx < int64_t{0}) && (!(al_truthy(xa_be_x64_xmm_free_p(fr, rd))))), [&]() { return al_list(rd); }, [&]() { return nullptr; }),
    xa_append_fast(
      al_if((al_truthy(save_a) && (!(al_truthy(xa_be_x64_xmm_free_p(fr, ra))))), [&]() { return al_list(ra); }, [&]() { return nullptr; }),
      al_if((al_truthy(save_b) && (!(al_truthy(xa_be_x64_xmm_free_p(fr, rb))))), [&]() { return al_list(rb); }, [&]() { return nullptr; })
    )
  );
  const auto nb = al_fx_mul(xa_list_len(saved), (al_truthy(xa_be_x64_fr_has_simd(fr)) ? int64_t{32} : int64_t{16}));
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(saved)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, nb), _x_th_1);
      return xa_be_x64_fpx_save(saved, int64_t{0}, true, fr, _x_th_2);
    } else {
      return st;
    }
  }();
  const auto s1 = al_if(al_truthy(save_a), [&]() { return xa_be_x64_load_op_xmm_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0); }, [&]() { return s0; });
  const auto s2 = al_if(al_truthy(save_b), [&]() { return xa_be_x64_load_op_xmm_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1); }, [&]() { return s1; });
  const auto opc = [&]() -> AlVal {
    if (al_truthy(packed_p)) {
      if (al_equal(ety, "f32")) {
        return int64_t{125};
      } else {
        return int64_t{110};
      }
    } else if (al_truthy(sub_p)) {
      if (al_equal(ety, "f32")) {
        return int64_t{216};
      } else {
        return int64_t{215};
      }
    } else if (al_equal(ety, "f32")) {
      return int64_t{162};
    } else {
      return int64_t{161};
    }
  }();
  const auto s3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm_typed(op_c, ety, rd, loc_map, vmap, fr, data_map, _x_th_1);
    return xa_be_x64_emit(
      al_if(al_truthy(packed_p), [&]() { return al_list(opc, rd, ra, rb, int64_t{0}); }, [&]() { return al_list(opc, rd, ra, rb); }),
      _x_th_2
    );
  }();
  const auto s4 = xa_be_x64_store_xmm(dst, rd, fr, s3);
  if (al_truthy(saved)) {
    [[maybe_unused]] const auto _x_th_1 = s4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_fpx_save(saved, int64_t{0}, nullptr, fr, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, nb), _x_th_2);
  } else {
    return s4;
  }
}

/// Select the feature-marked 128-bit FP FMA or the unchanged integer lane emulation.
[[nodiscard]] AlVal xa_be_x64_emit_v_fma(auto ins, auto d0_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto op_a = al_nth(int64_t{0}, args);
  const auto op_b = al_nth(int64_t{1}, args);
  const auto op_c = al_nth(int64_t{2}, args);
  const auto vty = xa_air_v_op_type(op_a, valtbl);
  const auto vi = xa_be_x64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto lanes = al_nth(int64_t{1}, vi);
  if ((al_equal(ety, "f64") && (lanes == int64_t{2})) ||
    (al_equal(ety, "f32") && (lanes == int64_t{4}))) {
    (void)(xa_be_x64_fpx_require(ins, "fma3"));
    return xa_be_x64_emit_hw_fma_ex(
      true,
      nullptr,
      ety,
      d0_xloc,
      op_a,
      op_b,
      op_c,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_truthy(xa_air_v_float_type_p(ety))) {
    throw std::runtime_error(al_str("x64 FP v.fma has no legal native lowering"));
  } else {
    return xa_be_x64_emit_v_lane_op(
      "v.fma",
      d0_xloc,
      vty,
      op_a,
      op_b,
      op_c,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  }
}

/// Extract the high-byte sign bit of each multi-byte lane from a pmovmskb result into consecutive low bits.
[[nodiscard]] AlVal xa_be_x64_pack_movemask_loop(auto idx, auto lanes, auto eb, auto rd, auto tmp0, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp0), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
        al_list(
          int64_t{35},
          int64_t{11},
          al_fx_add(al_fx_mul(idx, eb), al_fx_sub(eb, int64_t{1}))
        ),
        _x_th_2
      );
      return xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{1}), _x_th_3);
    }();
    return xa_be_x64_pack_movemask_loop(
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      rd,
      tmp0,
      [&]() -> AlVal {
        if (idx == int64_t{0}) {
          return xa_be_x64_emit(al_list(int64_t{25}, rd, int64_t{11}), st1);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, idx), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{25}, rd, int64_t{11}), _x_th_2);
        }
      }()
    );
  }
}

/// Lower v.movemask via SSE2 `pmovmskb`, masking for sub-16-byte vectors or packing wider-lane sign bits.
[[nodiscard]] AlVal xa_be_x64_emit_v_movemask(auto d0_xloc, auto src_op, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vty = xa_air_v_op_type(src_op, valtbl);
  const auto vi = xa_be_x64_vec_info(vty);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
  const auto t0 = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return xa_be_x64_pick_gpr_temp(nullptr); });
  const auto tx = xa_be_x64_pick_xmm_temp(fr, nullptr);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto s0 = al_if((dg < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, t0), st); }, [&]() { return st; });
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{84}, t0, tx), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{5}, tmp0), _x_th_4);
  }();
  const auto s2 = [&]() -> AlVal {
    if (eb == int64_t{1}) {
      const auto lmask = al_fx_sub(al_shl(int64_t{1}, lanes), int64_t{1});
      if (lanes < int64_t{16}) {
        return xa_be_x64_emit(al_list(int64_t{31}, t0, lmask), s1);
      } else {
        return s1;
      }
    } else {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, t0, int64_t{0}), _x_th_2);
      return xa_be_x64_pack_movemask_loop(int64_t{0}, lanes, eb, t0, tmp0, _x_th_3);
    }
  }();
  const auto s3 = xa_be_x64_store_gpr(d0_xloc, t0, s2);
  if (dg < int64_t{0}) {
    return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp1), s3);
  } else {
    return s3;
  }
}

/// Emit one horizontal floating-point reduction step (add, mul, or NaN-propagating min/max) on XMM accumulators.
[[nodiscard]] AlVal xa_be_x64_simd_red_float_step(auto rop, auto ety, auto d_x, auto tx, auto t2, auto st) {
  const auto s0 = [&]() -> AlVal {
    if (al_equal(ety, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{114}, t2, int64_t{5}, d_x), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{116}, t2, t2), _x_th_2);
    } else {
      return xa_be_x64_emit(al_list(int64_t{95}, t2, int64_t{5}, d_x), st);
    }
  }();
  if (al_equal(rop, "mul")) {
    return xa_be_x64_emit(al_list(int64_t{88}, tx, t2), s0);
  } else if (al_equal(rop, "min") || al_equal(rop, "max")) {
    const auto lsk_r = xa_be_x64_new_lbl(".Lvrfs_", s0);
    const auto lsk = al_head(lsk_r);
    const auto lcp_r = xa_be_x64_new_lbl(".Lvrfc_", al_tail(lsk_r));
    const auto lcp = al_head(lcp_r);
    const auto cc = (al_equal(rop, "min") ? "ae" : "be");
    [[maybe_unused]] const auto _x_th_1 = al_tail(lcp_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{91}, tx, tx), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "b", lsk), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{91}, t2, t2), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{5}, "b", lcp), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{91}, t2, tx), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{5}, cc, lsk), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{0}, lcp), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{94}, tx, t2), _x_th_8);
    return xa_be_x64_emit(al_list(int64_t{0}, lsk), _x_th_9);
  } else {
    return xa_be_x64_emit(al_list(int64_t{86}, tx, t2), s0);
  }
}

/// Unroll horizontal floating-point vector reduction across lanes 1..N-1.
[[nodiscard]] AlVal xa_be_x64_simd_red_float_loop(auto rop, auto ety, auto idx, auto lanes, auto eb, auto tmp0, auto tx, auto t2, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    return xa_be_x64_simd_red_float_loop(
      rop,
      ety,
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      tmp0,
      tx,
      t2,
      xa_be_x64_simd_red_float_step(rop, ety, al_fx_add(tmp0, al_fx_mul(idx, eb)), tx, t2, st)
    );
  }
}

/// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes 1..N-1.
[[nodiscard]] AlVal xa_be_x64_simd_red_int_loop(auto rop, auto ety, auto idx, auto lanes, auto eb, auto tmp0, auto r_acc, auto st) {
  if (idx >= lanes) {
    return st;
  } else {
    const auto d_x = al_fx_add(tmp0, al_fx_mul(idx, eb));
    const auto s1 = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{5}, d_x), st);
      } else if (al_equal(ety, "i16")) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{5}, d_x), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{18}, r_acc), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
          al_list(int64_t{38}, r_acc, int64_t{5}, al_fx_add(d_x, int64_t{1})),
          _x_th_3
        );
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{34}, r_acc, int64_t{8}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{11}, r_acc), _x_th_5);
        return xa_be_x64_emit(al_list(int64_t{19}, r_acc), _x_th_6);
      } else if (al_equal(ety, "i32")) {
        return xa_be_x64_emit(al_list(int64_t{135}, int64_t{11}, int64_t{5}, d_x), st);
      } else {
        return xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, d_x), st);
      }
    }();
    const auto sh = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return int64_t{56};
      } else if (al_equal(ety, "i16")) {
        return int64_t{48};
      } else if (al_equal(ety, "i32")) {
        return int64_t{32};
      } else {
        return int64_t{0};
      }
    }();
    const auto s2 = [&]() -> AlVal {
      if ((al_equal(rop, "min") || al_equal(rop, "max")) && (sh > int64_t{0})) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, sh), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{36}, int64_t{11}, sh), _x_th_2);
      } else {
        return s1;
      }
    }();
    const auto s3 = [&]() -> AlVal {
      if (al_equal(rop, "mul")) {
        return xa_be_x64_emit(al_list(int64_t{37}, r_acc, int64_t{11}), s2);
      } else if (al_equal(rop, "and")) {
        return xa_be_x64_emit(al_list(int64_t{26}, r_acc, int64_t{11}), s2);
      } else if (al_equal(rop, "or")) {
        return xa_be_x64_emit(al_list(int64_t{25}, r_acc, int64_t{11}), s2);
      } else if (al_equal(rop, "xor")) {
        return xa_be_x64_emit(al_list(int64_t{27}, r_acc, int64_t{11}), s2);
      } else if (al_equal(rop, "min")) {
        [[maybe_unused]] const auto _x_th_1 = s2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, r_acc), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{76}, "l", r_acc, int64_t{11}), _x_th_2);
      } else if (al_equal(rop, "max")) {
        [[maybe_unused]] const auto _x_th_1 = s2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, r_acc), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{76}, "g", r_acc, int64_t{11}), _x_th_2);
      } else {
        return xa_be_x64_emit(al_list(int64_t{23}, r_acc, int64_t{11}), s2);
      }
    }();
    return xa_be_x64_simd_red_int_loop(
      rop,
      ety,
      al_fx_add(idx, int64_t{1}),
      lanes,
      eb,
      tmp0,
      r_acc,
      s3
    );
  }
}

/// Lower v.reduce by spilling the vector to tmp0 and folding all lanes into a scalar GPR or XMM result.
[[nodiscard]] AlVal xa_be_x64_emit_v_reduce(auto d0_xloc, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto a0 = al_head(args);
  const auto has_rop = (al_is_pair(args) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym")));
  const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(xa_air_v_op_arg1(a0)); }, [&]() { return "add"; });
  const auto rem = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto has_ty = (al_is_pair(rem) && al_eq(xa_air_v_op_tag(al_head(rem)), al_sym("imm-type")));
  const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return al_head(rem); });
  const auto vty = xa_air_v_op_type(src_op, valtbl);
  const auto vi = xa_be_x64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto eb = al_nth(int64_t{2}, vi);
  const auto is_fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto tx = al_if((xa_be_x64_op_xmm_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_xmm_id(d0_xloc); }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  if (al_truthy(is_fl)) {
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto t2 = xa_be_x64_pick_xmm_temp(fr, al_list(tx));
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp1, tx), st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{16}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{0}, t2), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_4);
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_equal(ety, "f32")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        return xa_be_x64_emit(al_list(int64_t{116}, tx, tx), _x_th_1);
      } else {
        return s1;
      }
    }();
    const auto s3 = xa_be_x64_simd_red_float_loop(rop, ety, int64_t{1}, lanes, eb, tmp0, tx, t2, s2);
    const auto s4 = al_if(al_equal(ety, "f32"), [&]() { return xa_be_x64_emit(al_list(int64_t{117}, tx, tx), s3); }, [&]() { return s3; });
    const auto s5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{97}, t2, int64_t{4}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{16}), _x_th_2);
      return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
    }();
    if (dx < int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{5}, tmp1), s5);
    } else {
      return s5;
    }
  } else {
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return xa_be_x64_pick_gpr_temp(nullptr); });
    const auto s0 = al_if((dg < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, rd), st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{16}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{0}, tx), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{4}, int64_t{0}), _x_th_5);
      return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{16}), _x_th_6);
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return xa_be_x64_emit(al_list(int64_t{38}, rd, int64_t{5}, tmp0), s1);
      } else if (al_equal(ety, "i16")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, rd, int64_t{5}, tmp0), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
          al_list(int64_t{38}, int64_t{11}, int64_t{5}, al_fx_add(tmp0, int64_t{1})),
          _x_th_2
        );
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, int64_t{8}), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{25}, rd, int64_t{11}), _x_th_4);
      } else if (al_equal(ety, "i32")) {
        return xa_be_x64_emit(al_list(int64_t{135}, rd, int64_t{5}, tmp0), s1);
      } else {
        return xa_be_x64_emit(al_list(int64_t{2}, rd, int64_t{5}, tmp0), s1);
      }
    }();
    const auto sh = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return int64_t{56};
      } else if (al_equal(ety, "i16")) {
        return int64_t{48};
      } else if (al_equal(ety, "i32")) {
        return int64_t{32};
      } else {
        return int64_t{0};
      }
    }();
    const auto s2b = [&]() -> AlVal {
      if ((al_equal(rop, "min") || al_equal(rop, "max")) && (sh > int64_t{0})) {
        [[maybe_unused]] const auto _x_th_1 = s2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{34}, rd, sh), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{36}, rd, sh), _x_th_2);
      } else {
        return s2;
      }
    }();
    const auto s3 = xa_be_x64_simd_red_int_loop(rop, ety, int64_t{1}, lanes, eb, tmp0, rd, s2b);
    const auto s4 = xa_be_x64_wrap_reg_width(rd, ety, true, s3);
    const auto s5 = xa_be_x64_store_gpr(d0_xloc, rd, s4);
    if (dg < int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{2}, rd, int64_t{5}, tmp1), s5);
    } else {
      return s5;
    }
  }
}

/// Test whether an AIR opcode name is one of the 10 integer comparison ops (l.eq..l.uge).
[[nodiscard]] AlVal xa_be_x64_cmp_op_p(auto opstr) {
  const auto n = al_len(opstr);
  if ((n < int64_t{4}) || (n > int64_t{5}) || (!(al_at_c<0>(opstr) == int64_t{108}))) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<2>(opstr);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{101}:
        {
          return al_equal(opstr, "l.eq");
        }
        case int64_t{110}:
        {
          return al_equal(opstr, "l.ne");
        }
        case int64_t{108}:
        {
          return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
        }
        case int64_t{103}:
        {
          return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
        }
        case int64_t{117}:
        {
          return (al_equal(opstr, "l.ult") ||
            al_equal(opstr, "l.ule") ||
            al_equal(opstr, "l.ugt") ||
            al_equal(opstr, "l.uge"));
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Map an AIR integer comparison opcode to its x86-64 condition code string (e, ne, l, le, g, ge, b, be, a, ae).
[[nodiscard]] AlVal xa_be_x64_cmp_op_cc(auto opstr) {
  if (al_equal(opstr, "l.eq")) {
    return "e";
  } else if (al_equal(opstr, "l.ne")) {
    return "ne";
  } else if (al_equal(opstr, "l.lt")) {
    return "l";
  } else if (al_equal(opstr, "l.le")) {
    return "le";
  } else if (al_equal(opstr, "l.gt")) {
    return "g";
  } else if (al_equal(opstr, "l.ge")) {
    return "ge";
  } else if (al_equal(opstr, "l.ult")) {
    return "b";
  } else if (al_equal(opstr, "l.ule")) {
    return "be";
  } else if (al_equal(opstr, "l.ugt")) {
    return "a";
  } else {
    return "ae";
  }
}

/// Return an operand's allocated GPR id if it is a GPR-resident vreg, or -1.
[[nodiscard]] AlVal xa_be_x64_sel_op_gpr(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
  } else {
    return int64_t{-1};
  }
}

/// Check whether a select arm can feed branchless cmovcc (either a constant or a GPR-resident vreg).
[[nodiscard]] AlVal xa_be_x64_sel_arm_ok_p(auto op, auto loc_map, auto vmap, auto fr) {
  return ((!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) ||
    (xa_be_x64_sel_op_gpr(op, loc_map, vmap, fr) >= int64_t{0}));
}

/// Check whether materializing a constant operand leaves RFLAGS untouched (avoiding `add` on string tags).
[[nodiscard]] AlVal xa_be_x64_const_flags_safe_p(auto op) {
  const auto tag = xa_air_v_op_tag(op);
  return (al_eq(tag, al_sym("imm-nil")) ||
    al_eq(tag, al_sym("imm-t")) ||
    al_eq(tag, al_sym("imm-i")) ||
    al_eq(tag, al_sym("imm-sym")) ||
    (al_eq(tag, al_sym("imm-str")) && (al_len(xa_air_v_op_arg1(op)) == int64_t{0})));
}

/// Load a select arm (already in a GPR or constant) into a target GPR for branchless cmov setup.
[[nodiscard]] AlVal xa_be_x64_emit_sel_load_gpr(auto op, auto reg, auto gpr_id, auto data_map, auto st) {
  if (gpr_id >= int64_t{0}) {
    if (reg == gpr_id) {
      return st;
    } else {
      return xa_be_x64_emit(al_list(int64_t{1}, reg, gpr_id), st);
    }
  } else {
    return xa_be_x64_load_const_reg(op, reg, nullptr, data_map, st);
  }
}

/// Emit the minimal branchless `cmovcc` sequence given RFLAGS set from the select condition and aliasing info.
[[nodiscard]] AlVal xa_be_x64_emit_sel_cmov(auto dg, auto op_t, auto tg, auto op_f, auto fg, auto data_map, auto st) {
  if ((dg == tg) && (dg == fg)) {
    return st;
  } else if (dg == tg) {
    const auto st1 = al_if((fg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_x64_load_const_reg(op_f, int64_t{11}, nullptr, data_map, st); });
    return xa_be_x64_emit(
      al_list(
        int64_t{76},
        "e",
        dg,
        al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{11}; })
      ),
      st1
    );
  } else if (dg == fg) {
    const auto st1 = al_if((tg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, st); });
    return xa_be_x64_emit(
      al_list(
        int64_t{76},
        "ne",
        dg,
        al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
      ),
      st1
    );
  } else {
    const auto st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
    const auto st2 = al_if((tg >= int64_t{0}), [&]() { return st1; }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, st1); });
    return xa_be_x64_emit(
      al_list(
        int64_t{76},
        "ne",
        dg,
        al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
      ),
      st2
    );
  }
}

/// True when resolved location `xloc` is an 8-byte scalar GPR or stack slot (never an XMM/SIMD vector).
// local
[[nodiscard]] AlVal xa_be_x64_sel_scalar_xloc_p(auto xloc) {
  return (al_is_pair(xloc) &&
    (al_eq(al_head(xloc), al_sym("gpr")) || al_eq(al_head(xloc), al_sym("mem"))));
}

/// True when select arm `op` is a scalar constant, GPR, or 8-byte stack slot eligible for branchless `cmovcc`.
// local
[[nodiscard]] AlVal xa_be_x64_sel_scalar_op_p(auto op, auto loc_map, auto vmap, auto fr) {
  return al_or(
    (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))),
    [&]() -> AlVal {
      return xa_be_x64_sel_scalar_xloc_p(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
    }
  );
}

/// Branchless `cmovcc` fallback for scalar `l.select` when arms or dst are spilled or constants clobber RFLAGS:
/// preserves constant-time `l.select` semantics under register pressure (matching AArch64 `csel`).
// local
[[nodiscard]] AlVal xa_be_x64_emit_sel_cmov_spill(auto d0_xloc, auto op_c, auto op_t, auto op_f, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
  const auto cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr);
  const auto tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto tmp2 = xa_be_x64_fr_tmp2(fr);
  if ((dg >= int64_t{0}) && (cg >= int64_t{0}) && (!(cg == dg)) && (!(cg == int64_t{11}))) {
    if (tg == dg) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_f, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, cg, cg), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{76}, "e", dg, int64_t{11}), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_t, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{28}, cg, cg), _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{76}, "ne", dg, int64_t{11}), _x_th_4);
    }
  } else if (dg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_c, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp2, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(op_t, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, nullptr, data_map, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp2), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp1), _x_th_8);
    return xa_be_x64_emit(al_list(int64_t{76}, "ne", dg, int64_t{11}), _x_th_9);
  } else {
    const auto rd = xa_be_x64_pick_gpr_temp(nullptr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_c, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp2, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(op_t, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_load_op_gpr(op_f, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, rd), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{1}, rd, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp2), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp1), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{76}, "ne", rd, int64_t{11}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, rd), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{2}, rd, int64_t{5}, tmp0), _x_th_13);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_14);
  }
}

/// Fallback lowering for l.select (uses branchless cmovcc for all scalar selects; triggers framed retry when tmp0..2 needed).
[[nodiscard]] AlVal xa_be_x64_emit_sel_branch(auto d0_xloc, auto op_c, auto op_t, auto op_f, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_truthy(xa_be_x64_sel_scalar_xloc_p(d0_xloc)) &&
    al_truthy(xa_be_x64_sel_scalar_op_p(op_t, loc_map, vmap, fr)) &&
    al_truthy(xa_be_x64_sel_scalar_op_p(op_f, loc_map, vmap, fr))) {
    return xa_be_x64_emit_sel_cmov_spill(
      d0_xloc,
      op_c,
      op_t,
      op_f,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    const auto lf_r = xa_be_x64_new_lbl(".Lself_", st);
    const auto lf = al_head(lf_r);
    const auto ldn_r = xa_be_x64_new_lbl(".Lseldn_", al_tail(lf_r));
    const auto ldn = al_head(ldn_r);
    [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_c, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "e", lf), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, nullptr, data_map, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{0}, lf), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, nullptr, data_map, _x_th_7);
    return xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_8);
  }
}

/// Lower l.select: use branchless `test` + `cmovcc` when safe (handling dst==cond/true/false aliases), else branch.
[[nodiscard]] AlVal xa_be_x64_emit_select(auto d0_xloc, auto op_c, auto op_t, auto op_f, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
  if (!((dg >= int64_t{0}) &&
    al_truthy(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr)) &&
    al_truthy(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr)))) {
    return xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st);
  } else {
    const auto tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
    const auto fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr);
    const auto cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr);
    const auto safe_t = al_or((tg >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_const_flags_safe_p(op_t); });
    const auto safe_f = al_or((fg >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_const_flags_safe_p(op_f); });
    if (al_truthy(safe_t) && al_truthy(safe_f)) {
      const auto st1 = [&]() -> AlVal {
        if (cg >= int64_t{0}) {
          return xa_be_x64_emit(al_list(int64_t{28}, cg, cg), st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_c, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_2);
        }
      }();
      return xa_be_x64_emit_sel_cmov(dg, op_t, tg, op_f, fg, data_map, st1);
    } else if ((cg >= int64_t{0}) && (!(cg == dg))) {
      if ((dg == tg) && (dg == fg)) {
        return st;
      } else if (dg == tg) {
        const auto st1 = al_if((fg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_x64_load_const_reg(op_f, int64_t{11}, nullptr, data_map, st); });
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, cg, cg), _x_th_1);
        return xa_be_x64_emit(
          al_list(
            int64_t{76},
            "e",
            dg,
            al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{11}; })
          ),
          _x_th_2
        );
      } else if (dg == fg) {
        const auto st1 = al_if((tg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, st); });
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, cg, cg), _x_th_1);
        return xa_be_x64_emit(
          al_list(
            int64_t{76},
            "ne",
            dg,
            al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
          ),
          _x_th_2
        );
      } else {
        const auto st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
        const auto st2 = al_if((tg >= int64_t{0}), [&]() { return st1; }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, st1); });
        [[maybe_unused]] const auto _x_th_1 = st2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, cg, cg), _x_th_1);
        return xa_be_x64_emit(
          al_list(
            int64_t{76},
            "ne",
            dg,
            al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
          ),
          _x_th_2
        );
      }
    } else {
      return xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st);
    }
  }
}

/// Emit unrolled 8-byte load/store pairs (rsi -> rdi via r11) for small constant-length l.memcpy.
[[nodiscard]] AlVal xa_be_x64_emit_memcpy_imm_qwords(auto off, auto rem, auto st) {
  if (rem < int64_t{8}) {
    return al_cons(off, st);
  } else {
    return xa_be_x64_emit_memcpy_imm_qwords(
      al_fx_add(off, int64_t{8}),
      al_fx_sub(rem, int64_t{8}),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, off), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, off, int64_t{11}), _x_th_2);
      }()
    );
  }
}

/// Emit unrolled 1-byte load/store pairs for trailing bytes (<4) of a constant-length l.memcpy.
[[nodiscard]] AlVal xa_be_x64_emit_memcpy_imm_bytes(auto off, auto rem, auto st) {
  if (rem <= int64_t{0}) {
    return st;
  } else {
    return xa_be_x64_emit_memcpy_imm_bytes(
      al_fx_add(off, int64_t{1}),
      al_fx_sub(rem, int64_t{1}),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{6}, off), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, off, int64_t{11}), _x_th_2);
      }()
    );
  }
}

/// Emit a load-all-before-store copy for constant l.memcpy <= 32B (using only rdi/rsi/rdx/rcx/r11 already
/// clobbered by l.memcpy for overlap consistency), and unrolled 8B/4B/1B chunks for 33..64B.
[[nodiscard]] AlVal xa_be_x64_emit_memcpy_imm(auto off, auto rem, auto st) {
  if (rem <= int64_t{0}) {
    return st;
  } else if (rem == int64_t{1}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{6}, off), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, off, int64_t{11}), _x_th_2);
  } else if (rem <= int64_t{3}) {
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{6}, off), _x_th_1);
      return xa_be_x64_emit(
        al_list(int64_t{38}, int64_t{1}, int64_t{6}, al_fx_add(off, int64_t{1})),
        _x_th_2
      );
    }();
    if (rem == int64_t{2}) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, off, int64_t{11}), _x_th_1);
      return xa_be_x64_emit(
        al_list(int64_t{39}, int64_t{7}, al_fx_add(off, int64_t{1}), int64_t{1}),
        _x_th_2
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
        al_list(int64_t{38}, int64_t{2}, int64_t{6}, al_fx_add(off, int64_t{2})),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, off, int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_list(int64_t{39}, int64_t{7}, al_fx_add(off, int64_t{1}), int64_t{1}),
        _x_th_3
      );
      return xa_be_x64_emit(
        al_list(int64_t{39}, int64_t{7}, al_fx_add(off, int64_t{2}), int64_t{2}),
        _x_th_4
      );
    }
  } else if (rem == int64_t{4}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{135}, int64_t{11}, int64_t{6}, off), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{136}, int64_t{7}, off, int64_t{11}), _x_th_2);
  } else if (rem <= int64_t{7}) {
    const auto t4 = al_fx_add(off, al_fx_sub(rem, int64_t{4}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{135}, int64_t{11}, int64_t{6}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{135}, int64_t{1}, int64_t{6}, t4), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{136}, int64_t{7}, off, int64_t{11}), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{136}, int64_t{7}, t4, int64_t{1}), _x_th_4);
  } else if (rem == int64_t{8}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, off), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, off, int64_t{11}), _x_th_2);
  } else if (rem <= int64_t{16}) {
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{1}, int64_t{6}, t8), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, off, int64_t{11}), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, t8, int64_t{1}), _x_th_4);
  } else if (rem <= int64_t{24}) {
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      al_list(int64_t{2}, int64_t{1}, int64_t{6}, al_fx_add(off, int64_t{8})),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{2}, int64_t{6}, t8), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, off, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(
      al_list(int64_t{3}, int64_t{7}, al_fx_add(off, int64_t{8}), int64_t{1}),
      _x_th_5
    );
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, t8, int64_t{2}), _x_th_6);
  } else if (rem <= int64_t{32}) {
    const auto t8 = al_fx_add(off, al_fx_sub(rem, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      al_list(int64_t{2}, int64_t{1}, int64_t{6}, al_fx_add(off, int64_t{8})),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
      al_list(int64_t{2}, int64_t{2}, int64_t{6}, al_fx_add(off, int64_t{16})),
      _x_th_3
    );
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{6}, int64_t{6}, t8), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, off, int64_t{11}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(
      al_list(int64_t{3}, int64_t{7}, al_fx_add(off, int64_t{8}), int64_t{1}),
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(
      al_list(int64_t{3}, int64_t{7}, al_fx_add(off, int64_t{16}), int64_t{2}),
      _x_th_7
    );
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, t8, int64_t{6}), _x_th_8);
  } else {
    const auto qr = xa_be_x64_emit_memcpy_imm_qwords(off, rem, st);
    const auto off1 = al_head(qr);
    const auto st1 = al_tail(qr);
    const auto rem1 = (rem & int64_t{7});
    const auto has4 = (rem1 >= int64_t{4});
    const auto st2 = [&]() -> AlVal {
      if (al_truthy(has4)) {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{135}, int64_t{11}, int64_t{6}, off1), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{136}, int64_t{7}, off1, int64_t{11}), _x_th_2);
      } else {
        return st1;
      }
    }();
    return xa_be_x64_emit_memcpy_imm_bytes(
      al_if(al_truthy(has4), [&]() { return al_fx_add(off1, int64_t{4}); }, [&]() { return off1; }),
      al_if(al_truthy(has4), [&]() { return al_fx_sub(rem1, int64_t{4}); }, [&]() { return rem1; }),
      st2
    );
  }
}

/// XMM register id of a vector var operand, or -1 (a spilled vreg or a constant).
[[nodiscard]] AlVal xa_be_x64_v_op_xid(auto op, auto loc_map, auto vmap, auto fr) {
  if (al_is_pair(op) && al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr));
  } else {
    return int64_t{-1};
  }
}

/// Byte width of an AIR vector type, or 0 for a non-vector type.
[[nodiscard]] AlVal xa_be_x64_v_bytes(auto vty) {
  if (al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec"))) {
    return al_nth(int64_t{3}, xa_be_x64_vec_info(vty));
  } else {
    return int64_t{0};
  }
}

/// Opcode of a register-resident vector binop: 3-operand VEX for 32-byte vectors (AVX/AVX2; the bitwise `v.or` /
/// integer-lane `v.xor` are vpor / vpxor for every lane width) and 2-address SSE2/SSE for 16-byte vectors; nil for a
/// lane type without a native form (the lane-emulation lowering handles it).
[[nodiscard]] AlVal xa_be_x64_v_binop_opc(auto opstr, auto ety, auto tb) {
  if (tb == int64_t{32}) {
    if (al_equal(opstr, "v.add")) {
      if (al_equal(ety, "f64")) {
        return int64_t{108};
      } else if (al_equal(ety, "f32")) {
        return int64_t{123};
      } else if (al_equal(ety, "i32")) {
        return int64_t{129};
      } else if (al_equal(ety, "i64")) {
        return int64_t{172};
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.sub")) {
      if (al_equal(ety, "f64")) {
        return int64_t{212};
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.mul")) {
      if (al_equal(ety, "f64")) {
        return int64_t{109};
      } else if (al_equal(ety, "f32")) {
        return int64_t{124};
      } else if (al_equal(ety, "i32")) {
        return int64_t{130};
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.div")) {
      if (al_equal(ety, "f64")) {
        return int64_t{213};
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.cmpeq")) {
      if (al_equal(ety, "i8")) {
        return int64_t{131};
      } else if (al_equal(ety, "f64")) {
        return al_sym("vcmpeqpd");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.cmpgt")) {
      if (al_equal(ety, "i8")) {
        return al_sym("vpcmpgtb");
      } else if (al_equal(ety, "i32")) {
        return al_sym("vpcmpgtd");
      } else if (al_equal(ety, "f64")) {
        return al_sym("vcmpgtpd");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "v.or")) {
      return int64_t{174};
    } else if (al_equal(opstr, "v.xor")) {
      if (al_truthy(xa_be_x64_v_float_p(ety))) {
        return nullptr;
      } else {
        return int64_t{113};
      }
    } else {
      return nullptr;
    }
  } else if (tb == int64_t{16}) {
    return xa_be_x64_v_binop_opc_16(opstr, ety);
  } else {
    return nullptr;
  }
}

/// Register-resident vector binop: 32-byte forms are 3-operand VEX; 16-byte forms are 2-address SSE, computing
/// `a op b` in place when dst = a, after a register copy when dst is distinct, and commuted for integer lanes or the
/// bitwise `v.or` when dst = b (float arithmetic keeps the `a op b` operand order, so NaN-payload selection matches
/// the scalar path).
[[nodiscard]] AlVal xa_be_x64_v_fast_binop(auto opstr, auto args, auto d0_xloc, [[maybe_unused]] auto d0_ty, auto valtbl, auto loc_map, auto vmap, auto fr, auto st) {
  const auto op_a = al_nth(int64_t{0}, args);
  const auto op_b = al_nth(int64_t{1}, args);
  const auto vty = xa_air_v_op_type(op_a, valtbl);
  const auto vi = xa_be_x64_vec_info(vty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto tb = xa_be_x64_v_bytes(vty);
  const auto opc = xa_be_x64_v_binop_opc(opstr, ety, tb);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto ax = xa_be_x64_v_op_xid(op_a, loc_map, vmap, fr);
  const auto bx = xa_be_x64_v_op_xid(op_b, loc_map, vmap, fr);
  if ((dx < int64_t{0}) || (ax < int64_t{0}) || (bx < int64_t{0})) {
    return nullptr;
  } else if ((tb == int64_t{16}) && al_equal(ety, "i32") && al_equal(opstr, "v.mul")) {
    return xa_be_x64_v_fast_i32_mul(dx, ax, bx, fr, st);
  } else if ((tb == int64_t{16}) &&
    al_equal(ety, "i32") &&
    (al_equal(opstr, "v.min") || al_equal(opstr, "v.max"))) {
    return xa_be_x64_v_fast_i32_minmax(al_equal(opstr, "v.min"), dx, ax, bx, fr, st);
  } else if (al_is_null(opc)) {
    return nullptr;
  } else if (tb == int64_t{32}) {
    if (al_eq(opc, al_sym("vpcmpgtb"))) {
      return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vpcmpgtb_q64(dx, ax, bx)), st);
    } else if (al_eq(opc, al_sym("vpcmpgtd"))) {
      return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vpcmpgtd_q64(dx, ax, bx)), st);
    } else if (al_eq(opc, al_sym("vcmpeqpd"))) {
      return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vcmppd_q64(dx, ax, bx, int64_t{0})), st);
    } else if (al_eq(opc, al_sym("vcmpgtpd"))) {
      return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vcmppd_q64(dx, bx, ax, int64_t{1})), st);
    } else {
      return xa_be_x64_emit(al_list(opc, dx, ax, bx), st);
    }
  } else if (dx == ax) {
    return xa_be_x64_emit(al_list(opc, dx, bx), st);
  } else if (!(dx == bx)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, dx, ax), _x_th_1);
    return xa_be_x64_emit(al_list(opc, dx, bx), _x_th_2);
  } else if (al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    (al_truthy(xa_be_x64_v_float_p(ety)) &&
      (!(al_equal(opstr, "v.or") || al_equal(opstr, "v.and") || al_equal(opstr, "v.xor"))))) {
    return nullptr;
  } else {
    return xa_be_x64_emit(al_list(opc, dx, ax), st);
  }
}

/// Whether a vector lane element type is floating point.
[[nodiscard]] AlVal xa_be_x64_v_float_p(auto ety) {
  return (al_equal(ety, "f64") || al_equal(ety, "f32"));
}

/// Register-resident 32-byte `v.fma` (dst = a*b + c) as `vfmadd231` accumulating into the addend's register: the RA
/// ties dst to c, otherwise c is first copied into a distinct dst. The 231 form keeps the operand order of the
/// reference kernels (and of their NaN-payload selection). When the RA gives dst a dying multiplicand's register
/// instead (c stays live), `vfmadd213` computes the same single-rounding a*b + c in place.
[[nodiscard]] AlVal xa_be_x64_v_fast_fma(auto args, auto d0_xloc, auto d0_ty, auto loc_map, auto vmap, auto fr, auto st) {
  const auto vi = xa_be_x64_vec_info(d0_ty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto opc = [&]() -> AlVal {
    if (tb == int64_t{32}) {
      if (al_equal(ety, "f64")) {
        return int64_t{110};
      } else if (al_equal(ety, "f32")) {
        return int64_t{125};
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  const auto opc213 = (al_equal(ety, "f64") ? int64_t{175} : int64_t{176});
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto ax = xa_be_x64_v_op_xid(al_nth(int64_t{0}, args), loc_map, vmap, fr);
  const auto bx = xa_be_x64_v_op_xid(al_nth(int64_t{1}, args), loc_map, vmap, fr);
  const auto cx = xa_be_x64_v_op_xid(al_nth(int64_t{2}, args), loc_map, vmap, fr);
  if (al_is_null(opc) ||
    (dx < int64_t{0}) ||
    (ax < int64_t{0}) ||
    (bx < int64_t{0}) ||
    (cx < int64_t{0})) {
    return nullptr;
  } else if (dx == cx) {
    return xa_be_x64_emit(al_list(opc, dx, ax, bx), st);
  } else if (dx == ax) {
    return xa_be_x64_emit(al_list(opc213, dx, bx, cx), st);
  } else if (dx == bx) {
    return xa_be_x64_emit(al_list(opc213, dx, ax, cx), st);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{164}, dx, cx), _x_th_1);
    return xa_be_x64_emit(al_list(opc, dx, ax, bx), _x_th_2);
  }
}

/// Register-resident `v.broadcast`: a zero splat is the xor idiom; 32-byte f64/f32/i8 splats are AVX2
/// vbroadcastsd/vbroadcastss/vpbroadcastb from a register (a spilled f64/f32 scalar is first loaded into the
/// destination register itself) and 32-byte i32/i64 splats `movq xmm, gpr` (a spilled scalar or literal through r11)
/// then vbroadcastss/vbroadcastsd, which copy the low lane bits unchanged; a 16-byte i8 splat multiplies the low byte by
/// 0x01010101 in r11 and pshufd-replicates the dword; a 16-byte f64 splat is unpcklpd. Other forms return nil
/// (xa-be-x64-wide-bcast-bad-p mirrors the 32-byte cases).
[[nodiscard]] AlVal xa_be_x64_v_fast_broadcast(auto src_op, auto d0_xloc, auto d0_ty, auto loc_map, auto vmap, auto fr, auto st) {
  const auto vi = xa_be_x64_vec_info(d0_ty);
  const auto ety = al_nth(int64_t{0}, vi);
  const auto tb = al_nth(int64_t{3}, vi);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tag = xa_air_v_op_tag(src_op);
  const auto zero_p = ((al_eq(tag, al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(src_op), int64_t{0})) ||
    (al_eq(tag, al_sym("imm-f")) && al_equal(xa_air_v_op_arg1(src_op), "0.0")));
  if (dx < int64_t{0}) {
    return nullptr;
  } else if (al_truthy(zero_p)) {
    if (tb == int64_t{32}) {
      return xa_be_x64_emit(al_list(int64_t{113}, dx, dx, dx), st);
    } else if (tb == int64_t{16}) {
      return xa_be_x64_emit(al_list(int64_t{168}, dx, dx), st);
    } else {
      return nullptr;
    }
  } else if ((tb == int64_t{32}) && (al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    const auto opc = (al_equal(ety, "f64") ? int64_t{165} : int64_t{166});
    const auto sl = al_if(al_eq(tag, al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr); }, [&]() { return nullptr; });
    if (sx >= int64_t{0}) {
      return xa_be_x64_emit(al_list(opc, dx, sx), st);
    } else if (al_equal(ety, "f64") && al_is_pair(sl) && al_eq(al_head(sl), al_sym("mem"))) {
      return xa_be_x64_emit(al_list(int64_t{111}, dx, int64_t{5}, al_tail(sl)), st);
    } else if (al_eq(tag, al_sym("var"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, nullptr, _x_th_1);
      return xa_be_x64_emit(al_list(opc, dx, dx), _x_th_2);
    } else if (al_equal(ety, "f64") && al_eq(tag, al_sym("imm-f"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, nullptr, _x_th_1);
      return xa_be_x64_emit(al_list(opc, dx, dx), _x_th_2);
    } else {
      return nullptr;
    }
  } else if ((tb == int64_t{32}) && al_equal(ety, "i8")) {
    const auto sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
    if (sg < int64_t{0}) {
      return nullptr;
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{79}, dx, sg), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{133}, dx, dx), _x_th_2);
    }
  } else if ((tb == int64_t{32}) && (al_equal(ety, "i32") || al_equal(ety, "i64"))) {
    const auto sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
    const auto bop = (al_equal(ety, "i32") ? int64_t{166} : int64_t{165});
    if (sg >= int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{79}, dx, sg), _x_th_1);
      return xa_be_x64_emit(al_list(bop, dx, dx), _x_th_2);
    } else if (al_eq(tag, al_sym("var")) || al_eq(tag, al_sym("imm-i"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(src_op, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{79}, dx, int64_t{11}), _x_th_2);
      return xa_be_x64_emit(al_list(bop, dx, dx), _x_th_3);
    } else {
      return nullptr;
    }
  } else if (tb == int64_t{16}) {
    return xa_be_x64_v_fast_broadcast_16(ety, src_op, dx, loc_map, vmap, fr, st);
  } else {
    return nullptr;
  }
}

/// Register-resident SIMD lowering (the hot path of the runtime vector kernels): vector operands in XMM/YMM
/// registers and addresses as a base GPR plus an i32 immediate or a GPR offset, so each v.* op is one or two
/// instructions with no stack staging. Returns nil when an operand is spilled or a form has no native encoding;
/// the caller then uses the memory-staged 128-bit lowering, and fails closed for 256-bit vectors.
[[nodiscard]] AlVal xa_be_x64_emit_v_fast(auto opstr, auto args, auto d0_xloc, auto d0_ty, auto valtbl, auto loc_map, auto vmap, auto fr, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  if (al_equal(opstr, "v.load")) {
    const auto vi = xa_be_x64_vec_info(d0_ty);
    const auto fl = xa_be_x64_v_float_p(al_nth(int64_t{0}, vi));
    const auto tb = al_nth(int64_t{3}, vi);
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto opc = [&]() -> AlVal {
      if (tb == int64_t{32}) {
        if (al_truthy(fl)) {
          return int64_t{106};
        } else {
          return int64_t{127};
        }
      } else if (tb == int64_t{16}) {
        if (al_truthy(fl)) {
          return int64_t{97};
        } else {
          return int64_t{81};
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(opc) || (dx < int64_t{0})) {
      return nullptr;
    } else {
      const auto ad = xa_be_x64_v_mem_addr(
        al_nth(int64_t{0}, rem),
        al_nth(int64_t{1}, rem),
        al_tail(al_tail(rem)),
        loc_map,
        vmap,
        fr,
        st
      );
      return xa_be_x64_v_mem_emit(ad, opc, dx, xa_be_x64_v_kind(tb, fl), nullptr);
    }
  } else if (al_equal(opstr, "v.store")) {
    const auto vty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); });
    const auto vi = xa_be_x64_vec_info(vty);
    const auto fl = xa_be_x64_v_float_p(al_nth(int64_t{0}, vi));
    const auto tb = xa_be_x64_v_bytes(vty);
    const auto sx = xa_be_x64_v_op_xid(al_nth(int64_t{2}, rem), loc_map, vmap, fr);
    const auto opc = [&]() -> AlVal {
      if (tb == int64_t{32}) {
        if (al_truthy(fl)) {
          return int64_t{107};
        } else {
          return int64_t{128};
        }
      } else if (tb == int64_t{16}) {
        if (al_truthy(fl)) {
          return int64_t{98};
        } else {
          return int64_t{151};
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(opc) || (sx < int64_t{0})) {
      return nullptr;
    } else {
      const auto ad = xa_be_x64_v_mem_addr(
        al_nth(int64_t{0}, rem),
        al_nth(int64_t{1}, rem),
        al_tail(al_tail(al_tail(rem))),
        loc_map,
        vmap,
        fr,
        st
      );
      return xa_be_x64_v_mem_emit(ad, opc, sx, xa_be_x64_v_kind(tb, fl), true);
    }
  } else if (al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.div")) {
    return xa_be_x64_v_fast_binop(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st);
  } else if (al_equal(opstr, "v.sqrt")) {
    return xa_be_x64_v_fast_sqrt(al_head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st);
  } else if (al_equal(opstr, "v.fma")) {
    return xa_be_x64_v_fast_fma(args, d0_xloc, d0_ty, loc_map, vmap, fr, st);
  } else if (al_equal(opstr, "v.broadcast")) {
    return xa_be_x64_v_fast_broadcast(al_head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st);
  } else if (al_equal(opstr, "v.movemask")) {
    const auto src_op = al_head(rem);
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto ety = al_nth(int64_t{0}, xa_be_x64_vec_info(sty));
    const auto tb = xa_be_x64_v_bytes(sty);
    const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    const auto opc = [&]() -> AlVal {
      if (al_equal(ety, "i8") && (tb == int64_t{32})) {
        return int64_t{132};
      } else if (al_equal(ety, "i8") && (tb == int64_t{16})) {
        return int64_t{84};
      } else if (al_equal(ety, "i32") && (tb == int64_t{32})) {
        return al_sym("vmovmskps");
      } else if (al_equal(ety, "f64") && (tb == int64_t{32})) {
        return al_sym("vmovmskpd");
      } else {
        return nullptr;
      }
    }();
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    if (al_is_null(opc) || (sx < int64_t{0})) {
      return nullptr;
    } else if (al_eq(opc, al_sym("vmovmskps"))) {
      if (dg >= int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vmovmskps_q64(dg, sx)), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vmovmskps_q64(int64_t{11}, sx)), _x_th_1);
        return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_2);
      }
    } else if (al_eq(opc, al_sym("vmovmskpd"))) {
      if (dg >= int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vmovmskpd_q64(dg, sx)), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{46}, xa_be_x64_vmovmskpd_q64(int64_t{11}, sx)), _x_th_1);
        return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_2);
      }
    } else if (dg >= int64_t{0}) {
      return xa_be_x64_emit(al_list(opc, dg, sx), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(opc, int64_t{11}, sx), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_2);
    }
  } else if (al_equal(opstr, "v.widen")) {
    const auto tb = xa_be_x64_v_bytes(d0_ty);
    const auto ety = al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty));
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto sx = xa_be_x64_v_op_xid(al_head(rem), loc_map, vmap, fr);
    if ((tb == int64_t{32}) && (dx >= int64_t{0}) && (sx >= int64_t{0})) {
      return xa_be_x64_emit(
        al_list((al_equal(ety, "f64") ? int64_t{167} : int64_t{173}), dx, sx),
        st
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.zeroupper")) {
    return xa_be_x64_emit(al_list(int64_t{105}), st);
  } else if (al_equal(opstr, "v.extract")) {
    return xa_be_x64_v_fast_extract(
      al_head(rem),
      xa_air_v_op_arg1(al_nth(int64_t{1}, rem)),
      d0_xloc,
      d0_ty,
      valtbl,
      loc_map,
      vmap,
      fr,
      st
    );
  } else {
    return nullptr;
  }
}

/// Register-resident `v.extract`: the high 16-byte half of a 32-byte vector is vextractf128 (the low half is the
/// register itself, copied with a VEX move); f64 lane k is half k/2 then unpckhpd for odd k; f32 lane k is half k/4
/// then pshufd. Copies of 16-byte sources stay legacy-SSE (valid on SSE2-only hosts). Other forms return nil.
[[nodiscard]] AlVal xa_be_x64_v_fast_extract(auto src_op, auto k, auto d0_xloc, auto d0_ty, auto valtbl, auto loc_map, auto vmap, auto fr, auto st) {
  const auto sty = xa_air_v_op_type(src_op, valtbl);
  const auto sb = xa_be_x64_v_bytes(sty);
  const auto ety = al_nth(int64_t{0}, xa_be_x64_vec_info(sty));
  const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto copy_op = ((sb == int64_t{32}) ? int64_t{164} : int64_t{152});
  if ((sx < int64_t{0}) || (dx < int64_t{0}) || (!al_is_int(k))) {
    return nullptr;
  } else if (al_is_pair(d0_ty) && al_eq(al_head(d0_ty), al_sym("vec"))) {
    if (!((xa_be_x64_v_bytes(d0_ty) == int64_t{16}) && (sb == int64_t{32}))) {
      return nullptr;
    } else if (k == int64_t{0}) {
      if (dx == sx) {
        return st;
      } else {
        return xa_be_x64_emit(al_list(int64_t{164}, dx, sx), st);
      }
    } else if (k == int64_t{1}) {
      return xa_be_x64_emit(al_list(int64_t{112}, dx, sx, int64_t{1}), st);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "f64")) {
    const auto hi_p = ((sb == int64_t{32}) && (k >= int64_t{2}));
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(hi_p)) {
        return xa_be_x64_emit(al_list(int64_t{112}, dx, sx, int64_t{1}), st);
      } else if (dx == sx) {
        return st;
      } else {
        return xa_be_x64_emit(al_list(copy_op, dx, sx), st);
      }
    }();
    if ((k & int64_t{1}) == int64_t{1}) {
      return xa_be_x64_emit(al_list(int64_t{102}, dx, dx), s1);
    } else {
      return s1;
    }
  } else if (al_equal(ety, "f32")) {
    const auto hi_p = ((sb == int64_t{32}) && (k >= int64_t{4}));
    const auto s1 = al_if(al_truthy(hi_p), [&]() { return xa_be_x64_emit(al_list(int64_t{112}, dx, sx, int64_t{1}), st); }, [&]() { return st; });
    const auto src = al_if(al_truthy(hi_p), [&]() { return dx; }, [&]() { return sx; });
    const auto kk = (k & int64_t{3});
    if (!(kk == int64_t{0})) {
      return xa_be_x64_emit(al_list(int64_t{155}, dx, src, kk), s1);
    } else if (dx == src) {
      return s1;
    } else {
      return xa_be_x64_emit(al_list(copy_op, dx, src), s1);
    }
  } else {
    return nullptr;
  }
}

/// Whether a SIMD instruction touches a 32-byte vector (its result, stored value or movemask source), whose only
/// lowering is the register-resident fast path: the 16-byte memory-staged paths would silently truncate it.
[[nodiscard]] AlVal xa_be_x64_v_wide_inst_p([[maybe_unused]] auto opstr, auto args, auto d0_ty, auto valtbl) {
  return al_or(
    xa_be_x64_wide_ty_p(d0_ty),
    [&]() -> AlVal {
      return xa_be_x64_wide_ops_p(args, valtbl);
    }
  );
}

/// Memory-staged `v.extract` from a source of at most 16 bytes in any location (spilled vector, integer lane, 16-byte
/// sub-vector): the source is staged into tmp0 through a saved XMM temp; a float lane or a 4/8/16-byte sub-vector is
/// loaded from tmp0 into the destination through that temp, an integer lane loads 8 bytes into r11 and is
/// sign-extended from its width (the AArch64 lowering's convention). 256-bit sources never get here (fail closed).
[[nodiscard]] AlVal xa_be_x64_emit_v_extract_mem(auto src_op, auto k, auto d0_xloc, auto d0_ty, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto sty = xa_air_v_op_type(src_op, valtbl);
  const auto svi = xa_be_x64_vec_info(sty);
  const auto ety = al_nth(int64_t{0}, svi);
  const auto eb = al_nth(int64_t{2}, svi);
  const auto vec_p = (al_is_pair(d0_ty) && al_eq(al_head(d0_ty), al_sym("vec")));
  const auto db = al_if(al_truthy(vec_p), [&]() { return xa_be_x64_v_bytes(d0_ty); }, [&]() { return eb; });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto off = al_fx_add(tmp0, al_fx_mul(k, db));
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tx = xa_be_x64_pick_xmm_temp(
    fr,
    al_if((dx >= int64_t{0}), [&]() { return al_list(dx); }, [&]() { return nullptr; })
  );
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{0}, tx), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_4);
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_truthy(vec_p) || al_truthy(xa_be_x64_v_float_p(ety))) {
      const auto ld = [&]() -> AlVal {
        if (db == int64_t{16}) {
          return int64_t{97};
        } else if (db == int64_t{8}) {
          return int64_t{95};
        } else if (db == int64_t{4}) {
          return int64_t{114};
        } else {
          throw std::runtime_error(al_str(al_cat("x64 SIMD: v.extract of a ", al_cat(al_str(db), "-byte part is unsupported"))));
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(ld, tx, int64_t{5}, off), _x_th_1);
      return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_2);
    } else {
      const auto sh = al_fx_sub(int64_t{64}, al_fx_mul(int64_t{8}, eb));
      const auto s2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, off), s0);
      const auto s3 = [&]() -> AlVal {
        if (sh > int64_t{0}) {
          [[maybe_unused]] const auto _x_th_1 = s2;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, sh), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{36}, int64_t{11}, sh), _x_th_2);
        } else {
          return s2;
        }
      }();
      return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, s3);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = s1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{4}, int64_t{0}), _x_th_1);
  return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{16}), _x_th_2);
}

/// Memory-staged `v.widen` into a destination of at most 16 bytes (f32 lanes to f64, i32 lanes to i64, sign-extended)
/// for operands in any location: the source is staged into tmp0 through a saved XMM temp, each low lane is
/// converted into tmp1 (cvtss2sd, or an r11 shl/sar sign extension), and tmp1 is stored to the destination.
[[nodiscard]] AlVal xa_be_x64_emit_v_widen_mem(auto src_op, auto d0_xloc, auto d0_ty, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto vi = xa_be_x64_vec_info(d0_ty);
  const auto lanes = al_nth(int64_t{1}, vi);
  const auto fl_p = al_equal(al_nth(int64_t{0}, vi), "f64");
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tx = xa_be_x64_pick_xmm_temp(
    fr,
    al_if((dx >= int64_t{0}), [&]() { return al_list(dx); }, [&]() { return nullptr; })
  );
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{4}, int64_t{0}, tx), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp0, tx), _x_th_4);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_v_widen_lanes(int64_t{0}, lanes, fl_p, tmp0, tmp1, tx, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{5}, tmp1), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{4}, int64_t{0}), _x_th_4);
  return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{16}), _x_th_5);
}

/// Converts staged lanes k..lanes-1 of `xa-be-x64-emit-v-widen-mem` (4-byte sources in tmp0, 8-byte results in tmp1).
[[nodiscard]] AlVal xa_be_x64_emit_v_widen_lanes(auto k, auto lanes, auto fl_p, auto tmp0, auto tmp1, auto tx, auto st) {
  if (k >= lanes) {
    return st;
  } else {
    return xa_be_x64_emit_v_widen_lanes(
      al_fx_add(k, int64_t{1}),
      lanes,
      fl_p,
      tmp0,
      tmp1,
      tx,
      [&]() -> AlVal {
        if (al_truthy(fl_p)) {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
            al_list(int64_t{114}, tx, int64_t{5}, al_fx_add(tmp0, al_fx_mul(int64_t{4}, k))),
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{116}, tx, tx), _x_th_2);
          return xa_be_x64_emit(
            al_list(int64_t{96}, int64_t{5}, al_fx_add(tmp1, al_fx_mul(int64_t{8}, k)), tx),
            _x_th_3
          );
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
            al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_add(tmp0, al_fx_mul(int64_t{4}, k))),
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{11}, int64_t{32}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{36}, int64_t{11}, int64_t{32}), _x_th_3);
          return xa_be_x64_emit(
            al_list(int64_t{3}, int64_t{5}, al_fx_add(tmp1, al_fx_mul(int64_t{8}, k)), int64_t{11}),
            _x_th_4
          );
        }
      }()
    );
  }
}

