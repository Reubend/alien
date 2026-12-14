// [Alien pure view (cpp) | 156 fns, 0 structs | 0 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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

[[nodiscard]] AlVal xa_be_x64_peep_local_lbl_p(auto lbl);
[[nodiscard]] AlVal xa_be_x64_peep_def_lbl_span(auto xs, auto lo, auto hi, auto found);
[[nodiscard]] AlVal xa_be_x64_peep_label_info_bs(auto xs, auto ref_m, auto flag_m, std::vector<int64_t> sb, int64_t lo, int64_t hi, auto seen, auto back_m, auto pred_m, auto prev_ins);
[[nodiscard]] AlVal xa_be_x64_peep_label_info_m(auto xs, auto ref_m, auto flag_m, auto seen, auto back_m, auto pred_m, auto prev_ins);
[[nodiscard]] AlVal xa_be_x64_peep_flags_dead_next_p(auto rest, auto flag_m, auto fuel);
[[nodiscard]] AlVal xa_be_x64_peep_al_del_const(auto r, auto al, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_run_ex_tail(auto ins, auto op, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_dead_after_p(auto d, auto xs, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_peep_arm_145(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_run_ex_tail_b(auto ins, auto op, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_arm_0(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_arm_1(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_arm_2(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_arm_5(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_peep_arm_14(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc);
[[nodiscard]] AlVal xa_be_x64_pp_r2_flags_dead_lt_p(auto xs, auto lt_m, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_pp_r2_flags_dead_p(auto xs, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_pp_r2_dead_p(int64_t r, auto xs, auto lt_m, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_pp_r2_dead_sr_p(int64_t r, auto xs, auto lt_m, auto single_ret_p, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_pp_drop_dup_x15(int64_t s, auto xs, int64_t fuel, auto mid);
[[nodiscard]] AlVal xa_be_x64_pp_xmm_hi_dead_m(int64_t mk, auto xs, int64_t fuel);
[[nodiscard]] int64_t xa_be_x64_pp_r2_adv_cnt(auto xs, auto tail, int64_t k);
[[nodiscard]] AlVal xa_be_x64_hb_p_ok(auto rev_p, int64_t d, int64_t s, auto lbl, auto lt_m, auto ref_m, auto ind_m, auto no_mv_ret_p, auto unref_ok_p);
[[nodiscard]] AlVal xa_be_x64_hb_drop_n(auto xs, int64_t n);
[[nodiscard]] AlVal xa_be_x64_pp_try_mul2k1(auto ins, auto r1, auto lt_m, auto no_mv_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_try_setcc_cmov(auto cc, int64_t c, auto xs, auto lt_m, auto no_mv_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_scm_loop(auto cc, int64_t c, auto xs, int64_t k, auto mid, auto lt_m, auto no_mv_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_try_drop_sext32(auto ins, auto r2, auto lt_m, auto no_mv_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_try_fold_sext32_after(auto ins, auto nx, auto r2, auto lt_m, auto no_mv_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_try_lea_sib(auto ins, auto r1);
[[nodiscard]] AlVal xa_be_x64_pp_hi32_dead_wl(int64_t r, auto xs, auto wl, auto seen, auto lt_m, auto single_ret_p, int64_t fuel);

/// Lookup integer key `k` in peephole alist `al`, returning its cdr or nil.
[[nodiscard]] AlVal xa_be_x64_peep_al_get(auto k, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_head(al_head(al)) == k) {
    return al_tail(al_head(al));
  } else {
    return xa_be_x64_peep_al_get(k, al_tail(al));
  }
}

/// Return true if GPR `r` appears as destination or source in register-copy alist `al`.
[[nodiscard]] AlVal xa_be_x64_peep_al_has_copy_p(auto r, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if ((al_head(al_head(al)) == r) || (al_tail(al_head(al)) == r)) {
    return true;
  } else {
    return xa_be_x64_peep_al_has_copy_p(r, al_tail(al));
  }
}

/// Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_copy_loop(auto r, auto al, auto peer, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if ((al_head(p) == r) || (al_tail(p) == r)) {
      const auto other = al_if((al_head(p) == r), [&]() { return al_tail(p); }, [&]() { return al_head(p); });
      if (other == r) {
        return xa_be_x64_peep_al_del_copy_loop(r, al_tail(al), peer, acc);
      } else if (peer < int64_t{0}) {
        return xa_be_x64_peep_al_del_copy_loop(r, al_tail(al), other, acc);
      } else if (other == peer) {
        return xa_be_x64_peep_al_del_copy_loop(r, al_tail(al), peer, acc);
      } else {
        return xa_be_x64_peep_al_del_copy_loop(
          r,
          al_tail(al),
          peer,
          al_cons(al_cons(other, peer), acc)
        );
      }
    } else {
      return xa_be_x64_peep_al_del_copy_loop(r, al_tail(al), peer, al_cons(p, acc));
    }
  }
}

/// Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_copy(auto r, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_copy_p(r, al))))) {
    return al;
  } else {
    return xa_be_x64_peep_al_del_copy_loop(r, al, int64_t{-1}, acc);
  }
}

/// Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`.
[[nodiscard]] AlVal xa_be_x64_peep_al_has_and_p(auto r, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if ((al_head(al_head(al)) == r) || (al_head(al_tail(al_head(al))) == r)) {
    return true;
  } else {
    return xa_be_x64_peep_al_has_and_p(r, al_tail(al));
  }
}

/// Tail-recursively filter cached `and`-mask facts involving GPR `r`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_and_loop(auto r, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_al_del_and_loop(
      r,
      al_tail(al),
      al_if(((al_head(p) == r) || (al_head(al_tail(p)) == r)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_x64_peep_al_del_and(auto r, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_and_p(r, al))))) {
    return al;
  } else {
    return xa_be_x64_peep_al_del_and_loop(r, al, acc);
  }
}

/// Return true if any stack-slot cache entry currently maps to GPR `r`.
[[nodiscard]] AlVal xa_be_x64_peep_al_has_slot_reg_p(auto r, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_tail(al_head(al)) == r) {
    return true;
  } else {
    return xa_be_x64_peep_al_has_slot_reg_p(r, al_tail(al));
  }
}

/// Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_slot_reg_loop(auto r, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_al_del_slot_reg_loop(
      r,
      al_tail(al),
      al_if((al_tail(p) == r), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Find another live GPR aliased to `r` in copy alist `cm`, or -1.
// local
[[nodiscard]] AlVal xa_be_x64_peep_copy_peer(auto r, auto cm) {
  if (al_is_null(cm)) {
    return int64_t{-1};
  } else if (al_head(al_head(cm)) == r) {
    return al_tail(al_head(cm));
  } else if (al_tail(al_head(cm)) == r) {
    return al_head(al_head(cm));
  } else {
    return xa_be_x64_peep_copy_peer(r, al_tail(cm));
  }
}

/// Rewrite stack-slot entries cached in `r` to peer GPR `p`.
// local
[[nodiscard]] AlVal xa_be_x64_peep_al_xfer_slot_loop(auto r, auto p, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto e = al_head(al);
    return xa_be_x64_peep_al_xfer_slot_loop(
      r,
      p,
      al_tail(al),
      al_cons(al_if((al_tail(e) == r), [&]() { return al_cons(al_head(e), p); }, [&]() { return e; }), acc)
    );
  }
}

/// Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent).
// local
[[nodiscard]] AlVal xa_be_x64_peep_al_xfer_slot_reg(auto r, auto cm, auto sm) {
  if (al_is_null(sm) || (!(al_truthy(xa_be_x64_peep_al_has_slot_reg_p(r, sm))))) {
    return sm;
  } else {
    const auto p = al_if(al_is_null(cm), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_peep_copy_peer(r, cm); });
    if ((p >= int64_t{0}) && (!(p == int64_t{4})) && (!(p == int64_t{5}))) {
      return xa_be_x64_peep_al_xfer_slot_loop(r, p, sm, nullptr);
    } else {
      return xa_be_x64_peep_al_del_slot_reg_loop(r, sm, nullptr);
    }
  }
}

/// Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_x64_peep_al_del_slot_reg(auto r, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_slot_reg_p(r, al))))) {
    return al;
  } else {
    return xa_be_x64_peep_al_del_slot_reg_loop(r, al, acc);
  }
}

/// Return true if frame offset `off` is present in stack-slot cache `al`.
[[nodiscard]] AlVal xa_be_x64_peep_al_has_slot_off_p(auto off, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_head(al_head(al)) == off) {
    return true;
  } else {
    return xa_be_x64_peep_al_has_slot_off_p(off, al_tail(al));
  }
}

/// Tail-recursively filter the stack-slot cache entry for frame offset `off`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_slot_off_loop(auto off, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_al_del_slot_off_loop(
      off,
      al_tail(al),
      al_if((al_head(p) == off), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_x64_peep_al_del_slot_off(auto off, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_slot_off_p(off, al))))) {
    return al;
  } else {
    return xa_be_x64_peep_al_del_slot_off_loop(off, al, acc);
  }
}

/// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_slot_overlap(auto off, auto w, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    const auto k = al_head(p);
    if ((al_fx_add(k, w) > off) && (k < al_fx_add(off, w))) {
      return xa_be_x64_peep_al_del_slot_overlap(off, w, al_tail(al), acc);
    } else {
      return xa_be_x64_peep_al_del_slot_overlap(off, w, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
/// (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
[[nodiscard]] AlVal xa_be_x64_peep_skip_unref_lbls(auto xs, auto ref_m) {
  if (al_is_pair(xs) &&
    (al_head(al_head(xs)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    (!(al_has(al_head(ref_m), al_nth(int64_t{1}, al_head(xs)))))) {
    return xa_be_x64_peep_skip_unref_lbls(al_tail(xs), ref_m);
  } else {
    return xs;
  }
}

/// Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string).
[[nodiscard]] AlVal xa_be_x64_peep_local_lbl_p(auto lbl) {
  return (al_is_int(lbl) ||
    (al_is_str(lbl) &&
      (al_len(lbl) >= int64_t{2}) &&
      (al_at_c<0>(lbl) == int64_t{46}) &&
      (al_at_c<1>(lbl) == int64_t{76})));
}

/// Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing.
// local
[[nodiscard]] AlVal xa_be_x64_peep_note_pred(auto m, auto lbl, auto fact) {
  const auto old = al_get(m, lbl);
  if (al_eq(old, al_sym("bad"))) {
    return m;
  } else if (al_is_null(old)) {
    return al_put(m, lbl, fact);
  } else if (al_equal(old, fact)) {
    return m;
  } else {
    return al_put(m, lbl, al_sym("bad"));
  }
}

/// A single predecessor can supply either a slot store or a register copy, never both.
// local
[[nodiscard]] AlVal xa_be_x64_peep_pred_fact(auto ins) {
  if (al_is_null(ins)) {
    return al_sym("bad");
  } else if ((al_head(ins) == int64_t{3}) &&
    (al_head(al_tail(ins)) == int64_t{5}) &&
    (al_nth(int64_t{2}, ins) < int64_t{0}) &&
    (!(al_nth(int64_t{3}, ins) == int64_t{5}))) {
    return al_cons(al_sym("slot"), al_cons(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
  } else if (al_head(ins) == int64_t{1}) {
    const auto d = al_head(al_tail(ins));
    const auto src = al_nth(int64_t{2}, ins);
    if ((d == src) ||
      (d == int64_t{4}) ||
      (d == int64_t{5}) ||
      (src == int64_t{4}) ||
      (src == int64_t{5})) {
      return al_sym("bad");
    } else {
      return al_cons(al_sym("copy"), al_cons(d, src));
    }
  } else {
    return al_sym("bad");
  }
}

/// Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
/// A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
/// The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
/// empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
[[nodiscard]] AlVal xa_be_x64_peep_label_info_r2(auto xs, auto ref_m, auto flag_m, auto seen, auto back_m, auto pred_m, auto prev_ins) {
  const auto rg = al_if((al_len(seen) == int64_t{0}), [&]() { return xa_be_x64_peep_def_lbl_span(xs, int64_t{0}, int64_t{0}, nullptr); }, [&]() { return nullptr; });
  const auto res = [&]() -> AlVal {
    if (al_is_null(rg) || (al_fx_sub(al_tail(rg), al_head(rg)) > int64_t{65535})) {
      return xa_be_x64_peep_label_info_m(xs, ref_m, flag_m, seen, back_m, pred_m, prev_ins);
    } else {
      return xa_be_x64_peep_label_info_bs(
        xs,
        ref_m,
        flag_m,
        al_i64_vec_make(al_fx_add(al_fx_sub(al_tail(rg), al_head(rg)), int64_t{1}), int64_t{0}),
        al_head(rg),
        al_tail(rg),
        seen,
        back_m,
        pred_m,
        prev_ins
      );
    }
  }();
  return al_list(
    al_nth(int64_t{0}, res),
    al_nth(int64_t{1}, res),
    al_nth(int64_t{2}, res),
    xa_be_x64_peep_cold_clobs(xs, ref_m, al_nth(int64_t{3}, res))
  );
}

/// `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none.
[[nodiscard]] AlVal xa_be_x64_peep_def_lbl_span(auto xs, auto lo, auto hi, auto found) {
  if (al_is_null(xs)) {
    if (al_truthy(found)) {
      return al_cons(lo, hi);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{0}) && al_is_int(al_head(al_tail(ins)))) {
      const auto l = al_head(al_tail(ins));
      if (al_truthy(found)) {
        return xa_be_x64_peep_def_lbl_span(
          al_tail(xs),
          al_if((l < lo), [&]() { return l; }, [&]() { return lo; }),
          al_if((l > hi), [&]() { return l; }, [&]() { return hi; }),
          true
        );
      } else {
        return xa_be_x64_peep_def_lbl_span(al_tail(xs), l, l, true);
      }
    } else {
      return xa_be_x64_peep_def_lbl_span(al_tail(xs), lo, hi, found);
    }
  }
}

/// xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
/// (other labels go to the `seen` map).
// local
// !unique: sb: !i64-vec
[[nodiscard]] AlVal xa_be_x64_peep_label_info_bs(auto xs, auto ref_m, auto flag_m, std::vector<int64_t> sb, int64_t lo, int64_t hi, auto seen, auto back_m, auto pred_m, auto prev_ins) {
  if (al_is_null(xs)) {
    return al_list(ref_m, flag_m, back_m, pred_m);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_head(al_tail(ins));
          const auto in_p = (al_is_int(l) && (l >= lo) && (l <= hi));
          return xa_be_x64_peep_label_info_bs(
            rest,
            ref_m,
            al_if(al_truthy(xa_be_x64_peep_flags_dead_next_p(rest, nullptr, int64_t{8})), [&]() { return al_put(flag_m, l, true); }, [&]() { return flag_m; }),
            al_if(al_truthy(in_p), [&]() { return al_vec_set(sb, al_fx_sub(l, lo), int64_t{1}); }, [&]() { return sb; }),
            lo,
            hi,
            al_if(al_truthy(in_p), [&]() { return seen; }, [&]() { return al_put(seen, l, true); }),
            back_m,
            pred_m,
            nullptr
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        {
          return xa_be_x64_peep_label_info_bs(
            rest,
            ref_m,
            flag_m,
            sb,
            lo,
            hi,
            seen,
            back_m,
            pred_m,
            prev_ins
          );
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        {
          const auto jcc = (op <= int64_t{6});
          const auto l = al_if(al_truthy(jcc), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_head(al_tail(ins)); });
          const auto pred1 = [&]() -> AlVal {
            if (al_truthy(xa_be_x64_peep_local_lbl_p(l))) {
              return xa_be_x64_peep_note_pred(
                pred_m,
                l,
                al_if(al_truthy(jcc), [&]() { return al_sym("bad"); }, [&]() { return xa_be_x64_peep_pred_fact(prev_ins); })
              );
            } else {
              return pred_m;
            }
          }();
          const auto seen_p = ((al_is_int(l) && (l >= lo) && (l <= hi)) ? (al_vec_ref(sb, al_fx_sub(l, lo)) == int64_t{1}) : al_has(seen, l));
          return xa_be_x64_peep_label_info_bs(
            rest,
            al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); }),
            flag_m,
            sb,
            lo,
            hi,
            seen,
            al_if(al_truthy(seen_p), [&]() { return al_put(back_m, l, true); }, [&]() { return back_m; }),
            pred1,
            nullptr
          );
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        case int64_t{47}:
        {
          const auto l = al_if((op <= int64_t{16}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_head(al_tail(ins)); });
          const auto pred1 = al_if(al_truthy(xa_be_x64_peep_local_lbl_p(l)), [&]() { return xa_be_x64_peep_note_pred(pred_m, l, al_sym("bad")); }, [&]() { return pred_m; });
          return xa_be_x64_peep_label_info_bs(
            rest,
            al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); }),
            flag_m,
            sb,
            lo,
            hi,
            seen,
            al_put(back_m, l, true),
            pred1,
            nullptr
          );
        }
        default: break;
      }
    }
    return xa_be_x64_peep_label_info_bs(rest, ref_m, flag_m, sb, lo, hi, seen, back_m, pred_m, ins);
  }
}

/// xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map.
// local
[[nodiscard]] AlVal xa_be_x64_peep_label_info_m(auto xs, auto ref_m, auto flag_m, auto seen, auto back_m, auto pred_m, auto prev_ins) {
  if (al_is_null(xs)) {
    return al_list(ref_m, flag_m, back_m, pred_m);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_head(al_tail(ins));
          return xa_be_x64_peep_label_info_m(
            rest,
            ref_m,
            al_if(al_truthy(xa_be_x64_peep_flags_dead_next_p(rest, nullptr, int64_t{8})), [&]() { return al_put(flag_m, l, true); }, [&]() { return flag_m; }),
            al_put(seen, l, true),
            back_m,
            pred_m,
            nullptr
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        {
          return xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, prev_ins);
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        {
          const auto jcc = (op <= int64_t{6});
          const auto l = al_if(al_truthy(jcc), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_head(al_tail(ins)); });
          const auto pred1 = [&]() -> AlVal {
            if (al_truthy(xa_be_x64_peep_local_lbl_p(l))) {
              return xa_be_x64_peep_note_pred(
                pred_m,
                l,
                al_if(al_truthy(jcc), [&]() { return al_sym("bad"); }, [&]() { return xa_be_x64_peep_pred_fact(prev_ins); })
              );
            } else {
              return pred_m;
            }
          }();
          return xa_be_x64_peep_label_info_m(
            rest,
            al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); }),
            flag_m,
            seen,
            al_if(al_has(seen, l), [&]() { return al_put(back_m, l, true); }, [&]() { return back_m; }),
            pred1,
            nullptr
          );
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        case int64_t{47}:
        {
          const auto l = al_if((op <= int64_t{16}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_head(al_tail(ins)); });
          const auto pred1 = al_if(al_truthy(xa_be_x64_peep_local_lbl_p(l)), [&]() { return xa_be_x64_peep_note_pred(pred_m, l, al_sym("bad")); }, [&]() { return pred_m; });
          return xa_be_x64_peep_label_info_m(
            rest,
            al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); }),
            flag_m,
            seen,
            al_put(back_m, l, true),
            pred1,
            nullptr
          );
        }
        default: break;
      }
    }
    return xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, ins);
  }
}

/// Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
/// targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
[[nodiscard]] AlVal xa_be_x64_peep_label_info_ex(auto xs, auto ref_m, auto flag_m, auto seen, auto back_m) {
  const auto r = xa_be_x64_peep_label_info_r2(xs, ref_m, flag_m, seen, back_m, AlMap{}, nullptr);
  return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
}

/// Collect referenced labels and independently prove which label entries discard incoming flags.
[[nodiscard]] AlVal xa_be_x64_peep_label_info(auto xs, auto ref_m, auto flag_m) {
  const auto r = xa_be_x64_peep_label_info_ex(xs, ref_m, flag_m, AlMap{}, AlMap{});
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r.
[[nodiscard]] AlVal xa_be_x64_peep_copy_root(auto r, auto copy_m, auto fuel) {
  if (al_is_null(copy_m) || (fuel <= int64_t{0})) {
    return r;
  } else {
    const auto hit = xa_be_x64_peep_al_get(r, copy_m);
    if (al_is_null(hit)) {
      return r;
    } else {
      return xa_be_x64_peep_copy_root(hit, copy_m, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
/// Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
/// (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
[[nodiscard]] AlVal xa_be_x64_peep_subst_ins(auto ins, auto copy_m) {
  if (al_is_null(copy_m)) {
    return ins;
  } else {
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto s = al_nth(int64_t{2}, ins);
          const auto s1 = xa_be_x64_peep_copy_root(s, copy_m, int64_t{4});
          if (s1 == s) {
            return ins;
          } else {
            return al_list(int64_t{1}, d, s1);
          }
        }
        case int64_t{10}:
        case int64_t{13}:
        {
          const auto r = al_nth(int64_t{1}, ins);
          const auto r1 = xa_be_x64_peep_copy_root(r, copy_m, int64_t{4});
          if (r1 == r) {
            return ins;
          } else {
            return al_list(op, r1, al_nth(int64_t{2}, ins));
          }
        }
        case int64_t{22}:
        case int64_t{28}:
        case int64_t{263}:
        {
          const auto a = al_nth(int64_t{1}, ins);
          const auto b = al_nth(int64_t{2}, ins);
          const auto a1 = xa_be_x64_peep_copy_root(a, copy_m, int64_t{4});
          const auto b1 = xa_be_x64_peep_copy_root(b, copy_m, int64_t{4});
          if ((a1 == a) && (b1 == b)) {
            return ins;
          } else {
            return al_list(op, a1, b1);
          }
        }
        case int64_t{2}:
        case int64_t{14}:
        case int64_t{38}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        {
          const auto b = al_nth(int64_t{2}, ins);
          const auto b1 = al_if((b == int64_t{5}), [&]() { return int64_t{5}; }, [&]() { return xa_be_x64_peep_copy_root(b, copy_m, int64_t{4}); });
          if (b1 == b) {
            return ins;
          } else {
            return al_list(op, al_nth(int64_t{1}, ins), b1, al_nth(int64_t{3}, ins));
          }
        }
        case int64_t{3}:
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        {
          const auto b = al_nth(int64_t{1}, ins);
          const auto v = al_nth(int64_t{3}, ins);
          const auto b1 = al_if((b == int64_t{5}), [&]() { return int64_t{5}; }, [&]() { return xa_be_x64_peep_copy_root(b, copy_m, int64_t{4}); });
          const auto v1 = xa_be_x64_peep_copy_root(v, copy_m, int64_t{4});
          if ((b1 == b) && (v1 == v)) {
            return ins;
          } else {
            return al_list(op, b1, al_nth(int64_t{2}, ins), v1);
          }
        }
        case int64_t{148}:
        {
          const auto b = al_nth(int64_t{2}, ins);
          const auto idx = al_nth(int64_t{3}, ins);
          const auto b1 = al_if((b == int64_t{5}), [&]() { return int64_t{5}; }, [&]() { return xa_be_x64_peep_copy_root(b, copy_m, int64_t{4}); });
          const auto i0 = xa_be_x64_peep_copy_root(idx, copy_m, int64_t{4});
          const auto i1 = al_if(((i0 & int64_t{7}) == int64_t{4}), [&]() { return idx; }, [&]() { return i0; });
          if ((b1 == b) && (i1 == idx)) {
            return ins;
          } else {
            return al_list(
              int64_t{148},
              al_nth(int64_t{1}, ins),
              b1,
              i1,
              al_nth(int64_t{4}, ins),
              al_nth(int64_t{5}, ins)
            );
          }
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{120}:
        case int64_t{246}:
        case int64_t{247}:
        {
          const auto b = al_nth(int64_t{2}, ins);
          const auto idx = al_nth(int64_t{3}, ins);
          const auto b1 = al_if((b == int64_t{5}), [&]() { return int64_t{5}; }, [&]() { return xa_be_x64_peep_copy_root(b, copy_m, int64_t{4}); });
          const auto i0 = xa_be_x64_peep_copy_root(idx, copy_m, int64_t{4});
          const auto i1 = al_if(((i0 & int64_t{7}) == int64_t{4}), [&]() { return idx; }, [&]() { return i0; });
          if ((b1 == b) && (i1 == idx)) {
            return ins;
          } else {
            const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
            if (al_is_pair(t4)) {
              return al_list(op, al_nth(int64_t{1}, ins), b1, i1, al_head(t4));
            } else {
              return al_list(op, al_nth(int64_t{1}, ins), b1, i1);
            }
          }
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{248}:
        {
          const auto b = al_nth(int64_t{1}, ins);
          const auto idx = al_nth(int64_t{2}, ins);
          const auto v = al_nth(int64_t{3}, ins);
          const auto b1 = al_if((b == int64_t{5}), [&]() { return int64_t{5}; }, [&]() { return xa_be_x64_peep_copy_root(b, copy_m, int64_t{4}); });
          const auto i0 = xa_be_x64_peep_copy_root(idx, copy_m, int64_t{4});
          const auto i1 = al_if(((i0 & int64_t{7}) == int64_t{4}), [&]() { return idx; }, [&]() { return i0; });
          const auto v1 = xa_be_x64_peep_copy_root(v, copy_m, int64_t{4});
          if ((b1 == b) && (i1 == idx) && (v1 == v)) {
            return ins;
          } else {
            const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
            if (al_is_pair(t4)) {
              return al_list(op, b1, i1, v1, al_head(t4));
            } else {
              return al_list(op, b1, i1, v1);
            }
          }
        }
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{37}:
        case int64_t{56}:
        case int64_t{69}:
        case int64_t{78}:
        case int64_t{189}:
        case int64_t{79}:
        case int64_t{92}:
        case int64_t{139}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto s = al_nth(int64_t{2}, ins);
          if ((op == int64_t{27}) && (d == s)) {
            return ins;
          } else {
            const auto s1 = xa_be_x64_peep_copy_root(s, copy_m, int64_t{4});
            if (s1 == s) {
              return ins;
            } else {
              return al_list(op, d, s1);
            }
          }
        }
        case int64_t{77}:
        {
          const auto s = al_nth(int64_t{2}, ins);
          const auto s1 = xa_be_x64_peep_copy_root(s, copy_m, int64_t{4});
          if (s1 == s) {
            return ins;
          } else {
            return al_list(int64_t{77}, al_nth(int64_t{1}, ins), s1, al_nth(int64_t{3}, ins));
          }
        }
        case int64_t{76}:
        {
          const auto s = al_nth(int64_t{3}, ins);
          const auto s1 = xa_be_x64_peep_copy_root(s, copy_m, int64_t{4});
          if (s1 == s) {
            return ins;
          } else {
            return al_list(int64_t{76}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), s1);
          }
        }
        case int64_t{145}:
        {
          const auto s = al_nth(int64_t{3}, ins);
          const auto s1 = xa_be_x64_peep_copy_root(s, copy_m, int64_t{4});
          if (s1 == s) {
            return ins;
          } else {
            return al_list(int64_t{145}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), s1);
          }
        }
        case int64_t{71}:
        {
          const auto v = al_nth(int64_t{2}, ins);
          const auto v1 = xa_be_x64_peep_copy_root(v, copy_m, int64_t{4});
          if (v1 == v) {
            return ins;
          } else {
            return al_list(int64_t{71}, al_nth(int64_t{1}, ins), v1);
          }
        }
        case int64_t{17}:
        {
          const auto v = al_nth(int64_t{2}, ins);
          const auto v0 = xa_be_x64_peep_copy_root(v, copy_m, int64_t{4});
          const auto v1 = al_if((v0 == int64_t{11}), [&]() { return v; }, [&]() { return v0; });
          if (v1 == v) {
            return ins;
          } else {
            return al_list(int64_t{17}, al_nth(int64_t{1}, ins), v1);
          }
        }
        default: break;
      }
    }
    return ins;
  }
}

/// Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`.
[[nodiscard]] AlVal xa_be_x64_peep_base_flags_on_def(auto lf, auto d) {
  if (al_is_null(lf) || al_eq(al_head(lf), al_sym("logic"))) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(lf);
    if (al_equal(xar_case_k, al_sym("cmp-ri")) || al_equal(xar_case_k, al_sym("test-ri"))) {
      if (al_nth(int64_t{1}, lf) == d) {
        return nullptr;
      } else {
        return lf;
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-rr")) || al_equal(xar_case_k, al_sym("test-rr"))) {
      if ((al_nth(int64_t{1}, lf) == d) || (al_nth(int64_t{2}, lf) == d)) {
        return nullptr;
      } else {
        return lf;
      }
    } else {
      return nullptr;
    }
  }
}

/// Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
/// modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
[[nodiscard]] AlVal xa_be_x64_peep_flags_on_def(auto last_flags, auto d) {
  if (al_is_null(last_flags) || al_eq(al_head(last_flags), al_sym("logic"))) {
    return nullptr;
  } else if (al_eq(al_head(last_flags), al_sym("setcc"))) {
    const auto b1 = xa_be_x64_peep_base_flags_on_def(al_nth(int64_t{1}, last_flags), d);
    if (al_nth(int64_t{2}, last_flags) == d) {
      return b1;
    } else {
      return al_list(
        al_sym("setcc"),
        b1,
        al_nth(int64_t{2}, last_flags),
        al_nth(int64_t{3}, last_flags)
      );
    }
  } else {
    return xa_be_x64_peep_base_flags_on_def(last_flags, d);
  }
}

/// Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp).
[[nodiscard]] AlVal xa_be_x64_peep_const_set(auto r, auto v, auto const_m) {
  if ((r == int64_t{4}) || (r == int64_t{5})) {
    return const_m;
  } else {
    return al_cons(al_cons(r, v), al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(r, const_m, nullptr); }));
  }
}

/// Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil.
[[nodiscard]] AlVal xa_be_x64_peep_static_jcc(auto cc, auto last_flags, auto const_m) {
  const auto lf = [&]() -> AlVal {
    if (al_is_null(last_flags) || al_is_null(const_m)) {
      return nullptr;
    } else if (al_eq(al_head(last_flags), al_sym("setcc"))) {
      return al_nth(int64_t{1}, last_flags);
    } else {
      return last_flags;
    }
  }();
  if (al_is_null(lf)) {
    return nullptr;
  } else {
    const auto tag = al_head(lf);
    if ((al_eq(tag, al_sym("test-rr")) && (al_nth(int64_t{1}, lf) == al_nth(int64_t{2}, lf))) ||
      al_eq(tag, al_sym("logic"))) {
      const auto k = xa_be_x64_peep_al_get(
        al_if(al_eq(tag, al_sym("logic")), [&]() { return al_tail(lf); }, [&]() { return al_nth(int64_t{1}, lf); }),
        const_m
      );
      const auto k64 = al_if(al_is_int(k), [&]() { return al_mod(k, al_big_int("18446744073709551616")); }, [&]() { return k; });
      if (al_is_null(k64)) {
        return nullptr;
      } else if (al_equal(k64, int64_t{0})) {
        const auto xar_case_k = cc;
        if (al_equal(xar_case_k, "e")) {
          return al_sym("taken");
        } else if (al_equal(xar_case_k, "ne")) {
          return al_sym("not-taken");
        } else {
          return nullptr;
        }
      } else if (al_eq(k64, al_sym("nz")) || (al_is_int(k64) && (!(al_equal(k64, int64_t{0}))))) {
        const auto xar_case_k = cc;
        if (al_equal(xar_case_k, "e")) {
          return al_sym("not-taken");
        } else if (al_equal(xar_case_k, "ne")) {
          return al_sym("taken");
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_eq(tag, al_sym("cmp-ri"))) {
      const auto imm = al_nth(int64_t{2}, lf);
      const auto k = xa_be_x64_peep_al_get(al_nth(int64_t{1}, lf), const_m);
      if (al_eq(k, al_sym("nz")) && al_equal(imm, int64_t{0})) {
        const auto xar_case_k = cc;
        if (al_equal(xar_case_k, "e")) {
          return al_sym("not-taken");
        } else if (al_equal(xar_case_k, "ne")) {
          return al_sym("taken");
        } else {
          return nullptr;
        }
      } else if (al_is_int(k) && al_truthy(xa_be_x64_i32_fits(k)) && al_truthy(xa_be_x64_i32_fits(imm))) {
        const auto xar_case_k = cc;
        if (al_equal(xar_case_k, "e")) {
          if (al_equal(k, imm)) {
            return al_sym("taken");
          } else {
            return al_sym("not-taken");
          }
        } else if (al_equal(xar_case_k, "ne")) {
          if (al_equal(k, imm)) {
            return al_sym("not-taken");
          } else {
            return al_sym("taken");
          }
        } else if (al_equal(xar_case_k, "l")) {
          if (k < imm) {
            return al_sym("taken");
          } else {
            return al_sym("not-taken");
          }
        } else if (al_equal(xar_case_k, "le")) {
          if (k <= imm) {
            return al_sym("taken");
          } else {
            return al_sym("not-taken");
          }
        } else if (al_equal(xar_case_k, "g")) {
          if (k > imm) {
            return al_sym("taken");
          } else {
            return al_sym("not-taken");
          }
        } else if (al_equal(xar_case_k, "ge")) {
          if (k >= imm) {
            return al_sym("taken");
          } else {
            return al_sym("not-taken");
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
}

/// Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
/// `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
[[nodiscard]] AlVal xa_be_x64_peep_branch_consts(auto cc, auto last_flags, auto const_m) {
  if (al_is_null(last_flags)) {
    return al_cons(const_m, const_m);
  } else {
    const auto is_sc = al_eq(al_head(last_flags), al_sym("setcc"));
    const auto base_lf = al_if(al_truthy(is_sc), [&]() { return al_nth(int64_t{1}, last_flags); }, [&]() { return last_flags; });
    const auto inv = xa_be_x64_invert_cc(cc);
    const auto tk0 = [&]() -> AlVal {
      if (al_truthy(is_sc)) {
        const auto sr = al_nth(int64_t{2}, last_flags);
        const auto scc = al_nth(int64_t{3}, last_flags);
        if (al_equal(cc, scc)) {
          return xa_be_x64_peep_const_set(sr, int64_t{1}, const_m);
        } else if (al_equal(inv, scc)) {
          return xa_be_x64_peep_const_set(sr, int64_t{0}, const_m);
        } else {
          return const_m;
        }
      } else {
        return const_m;
      }
    }();
    const auto fl0 = [&]() -> AlVal {
      if (al_truthy(is_sc)) {
        const auto sr = al_nth(int64_t{2}, last_flags);
        const auto scc = al_nth(int64_t{3}, last_flags);
        if (al_equal(cc, scc)) {
          return xa_be_x64_peep_const_set(sr, int64_t{0}, const_m);
        } else if (al_equal(inv, scc)) {
          return xa_be_x64_peep_const_set(sr, int64_t{1}, const_m);
        } else {
          return const_m;
        }
      } else {
        return const_m;
      }
    }();
    if (al_is_null(base_lf)) {
      return al_cons(tk0, fl0);
    } else {
      const auto tag = al_head(base_lf);
      if (al_eq(tag, al_sym("cmp-ri"))) {
        const auto r = al_nth(int64_t{1}, base_lf);
        const auto imm = al_nth(int64_t{2}, base_lf);
        if (al_equal(cc, "e")) {
          return al_cons(xa_be_x64_peep_const_set(r, imm, tk0), al_if(al_equal(imm, int64_t{0}), [&]() { return xa_be_x64_peep_const_set(r, al_sym("nz"), fl0); }, [&]() { return fl0; }));
        } else if (al_equal(cc, "ne")) {
          return al_cons(al_if(al_equal(imm, int64_t{0}), [&]() { return xa_be_x64_peep_const_set(r, al_sym("nz"), tk0); }, [&]() { return tk0; }), xa_be_x64_peep_const_set(r, imm, fl0));
        } else {
          return al_cons(tk0, fl0);
        }
      } else if ((al_eq(tag, al_sym("test-rr")) &&
          (al_nth(int64_t{1}, base_lf) == al_nth(int64_t{2}, base_lf))) ||
        al_eq(tag, al_sym("logic"))) {
        const auto r = al_if(al_eq(tag, al_sym("logic")), [&]() { return al_tail(base_lf); }, [&]() { return al_nth(int64_t{1}, base_lf); });
        if (al_equal(cc, "e")) {
          return al_cons(xa_be_x64_peep_const_set(r, int64_t{0}, tk0), xa_be_x64_peep_const_set(r, al_sym("nz"), fl0));
        } else if (al_equal(cc, "ne")) {
          return al_cons(xa_be_x64_peep_const_set(r, al_sym("nz"), tk0), xa_be_x64_peep_const_set(r, int64_t{0}, fl0));
        } else {
          return al_cons(tk0, fl0);
        }
      } else {
        return al_cons(tk0, fl0);
      }
    }
  }
}

/// Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
/// provided RFLAGS is dead in `r1`.
[[nodiscard]] AlVal xa_be_x64_peep_trim_dead_cmp(auto acc, auto r1, auto flag_m) {
  if (al_is_pair(acc) &&
    al_truthy([&]() -> AlVal {
      const auto op0 = al_head(al_head(acc));
      return ((op0 == int64_t{10}) ||
        (op0 == int64_t{13}) ||
        (op0 == int64_t{22}) ||
        (op0 == int64_t{28}));
    }()) &&
    al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, flag_m, int64_t{12}))) {
    return al_tail(acc);
  } else {
    return acc;
  }
}

/// Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump.
[[nodiscard]] AlVal xa_be_x64_peep_skip_dead_to_lbl(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{0}) {
    return xs;
  } else {
    return xa_be_x64_peep_skip_dead_to_lbl(al_tail(xs));
  }
}

/// Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
/// Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
[[nodiscard]] AlVal xa_be_x64_peep_flag_sink_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{9}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{69}:
      case int64_t{91}:
      case int64_t{163}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Allow straight-line copies and address calculations between a zero and its flag overwrite.
[[nodiscard]] AlVal xa_be_x64_peep_flag_transp_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{3}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{17}:
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{20}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{38}:
      case int64_t{39}:
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{56}:
      case int64_t{70}:
      case int64_t{71}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      case int64_t{79}:
      case int64_t{80}:
      case int64_t{81}:
      case int64_t{92}:
      case int64_t{93}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{136}:
      case int64_t{141}:
      case int64_t{142}:
      case int64_t{143}:
      case int64_t{144}:
      case int64_t{145}:
      case int64_t{148}:
      case int64_t{150}:
      case int64_t{151}:
      case int64_t{152}:
      case int64_t{168}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{261}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{210}:
      case int64_t{211}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall.
[[nodiscard]] AlVal xa_be_x64_peep_flags_dead_next_p(auto rest, auto flag_m, auto fuel) {
  if (al_is_null(rest) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_x64_peep_flag_sink_p(op))) {
      return (!al_truthy(xa_peep_nop_p(ins)));
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      return ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, tgt)));
    } else if (al_truthy(xa_be_x64_peep_flag_transp_p(op))) {
      return xa_be_x64_peep_flags_dead_next_p(al_tail(rest), flag_m, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs.
[[nodiscard]] AlVal xa_be_x64_peep_leading_lbl_p(auto xs, auto target_lbl) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      if (al_equal(al_nth(int64_t{1}, ins), target_lbl)) {
        return true;
      } else {
        return xa_be_x64_peep_leading_lbl_p(al_tail(xs), target_lbl);
      }
    } else if ((op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_peep_leading_lbl_p(al_tail(xs), target_lbl);
    } else {
      return nullptr;
    }
  }
}

/// Strictly check whether ins1 unconditionally overwrites GPR d without reading d.
[[nodiscard]] AlVal xa_be_x64_peep_overwrites_gpr_p(auto ins1, auto d) {
  const auto op1 = al_head(ins1);
  if (op1 == int64_t{1}) {
    return ((al_nth(int64_t{1}, ins1) == d) && (!(al_nth(int64_t{2}, ins1) == d)));
  } else if (op1 == int64_t{4}) {
    return (al_nth(int64_t{1}, ins1) == d);
  } else if (op1 == int64_t{2}) {
    return ((al_nth(int64_t{1}, ins1) == d) && (!(al_nth(int64_t{2}, ins1) == d)));
  } else if (op1 == int64_t{14}) {
    return ((al_nth(int64_t{1}, ins1) == d) && (!(al_nth(int64_t{2}, ins1) == d)));
  } else if ((op1 == int64_t{27}) || (op1 == int64_t{163})) {
    return ((al_nth(int64_t{1}, ins1) == d) && (al_nth(int64_t{2}, ins1) == d));
  } else {
    return nullptr;
  }
}

/// Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl.
[[nodiscard]] AlVal xa_be_x64_peep_trim_acc_lbl(auto acc, auto lbl) {
  if (al_is_null(acc)) {
    return acc;
  } else {
    const auto p0 = al_head(acc);
    const auto op0 = al_head(p0);
    if ((op0 == int64_t{7}) && al_equal(al_nth(int64_t{1}, p0), lbl)) {
      return xa_be_x64_peep_trim_acc_lbl(al_tail(acc), lbl);
    } else if ((op0 == int64_t{5}) && al_equal(al_nth(int64_t{2}, p0), lbl)) {
      return xa_be_x64_peep_trim_acc_lbl(al_tail(acc), lbl);
    } else if ((op0 == int64_t{7}) &&
      al_is_pair(al_tail(acc)) &&
      (al_head(al_head(al_tail(acc))) == int64_t{5}) &&
      al_equal(al_nth(int64_t{2}, al_head(al_tail(acc))), lbl) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, p0)))) {
      return al_cons(al_list(
        int64_t{5},
        xa_be_x64_invert_cc(al_nth(int64_t{1}, al_head(al_tail(acc)))),
        al_nth(int64_t{1}, p0)
      ), al_tail(al_tail(acc)));
    } else {
      return acc;
    }
  }
}

/// Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch).
[[nodiscard]] AlVal xa_be_x64_peep_single_gpr_def_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{261}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result.
[[nodiscard]] AlVal xa_be_x64_peep_logic_op_p(auto op) {
  return ((op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}));
}

/// Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result.
[[nodiscard]] AlVal xa_be_x64_peep_addsub_op_p(auto op) {
  return ((op == int64_t{11}) || (op == int64_t{12}) || (op == int64_t{23}) || (op == int64_t{24}));
}

/// Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`.
[[nodiscard]] AlVal xa_be_x64_peep_fold_lea_load(auto ins, auto ins1) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  const auto disp = al_nth(int64_t{3}, ins);
  const auto op1 = al_head(ins1);
  if (((op1 == int64_t{40}) ||
      (op1 == int64_t{42}) ||
      (op1 == int64_t{44}) ||
      (op1 == int64_t{187}) ||
      (op1 == int64_t{120}) ||
      (op1 == int64_t{246}) ||
      (op1 == int64_t{247})) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (al_nth(int64_t{2}, ins1) == r) &&
    (!(al_nth(int64_t{3}, ins1) == r)) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(base, al_nth(int64_t{3}, ins1)))) {
    const auto t4 = al_tail(al_tail(al_tail(al_tail(ins1))));
    const auto disp2 = al_if(al_is_pair(t4), [&]() { return al_head(t4); }, [&]() { return int64_t{0}; });
    const auto sum = (disp + disp2);
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      if (sum == int64_t{0}) {
        return al_list(op1, r, base, al_nth(int64_t{3}, ins1));
      } else {
        return al_list(op1, r, base, al_nth(int64_t{3}, ins1), sum);
      }
    } else {
      return nullptr;
    }
  } else if (((op1 == int64_t{2}) ||
      (op1 == int64_t{38}) ||
      (op1 == int64_t{135}) ||
      (op1 == int64_t{143}) ||
      (op1 == int64_t{245}) ||
      (op1 == int64_t{261})) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (al_nth(int64_t{2}, ins1) == r)) {
    const auto sum = (disp + al_nth(int64_t{3}, ins1));
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      return al_list(op1, r, base, sum);
    } else {
      return nullptr;
    }
  } else if ((op1 == int64_t{148}) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (al_nth(int64_t{4}, ins1) == int64_t{0})) {
    const auto b2 = al_nth(int64_t{2}, ins1);
    const auto i2 = al_nth(int64_t{3}, ins1);
    const auto sum = (disp + al_nth(int64_t{5}, ins1));
    if (!al_truthy(xa_be_x64_i32_fits(sum))) {
      return nullptr;
    } else if ((i2 == r) &&
      (!(b2 == r)) &&
      (!((base & int64_t{7}) == int64_t{4})) &&
      (!(((b2 == int64_t{5}) || (base == int64_t{5})) && (sum < int64_t{0})))) {
      return al_list(int64_t{148}, r, b2, base, int64_t{0}, sum);
    } else if ((b2 == r) &&
      (!(i2 == r)) &&
      (!((i2 & int64_t{7}) == int64_t{4})) &&
      (!(((base == int64_t{5}) || (i2 == int64_t{5})) && (sum < int64_t{0})))) {
      return al_list(int64_t{148}, r, base, i2, int64_t{0}, sum);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Retarget an address calculation copied back to its base when the next instruction kills the temporary.
[[nodiscard]] AlVal xa_be_x64_peep_fold_lea_copy(auto ins, auto rest) {
  const auto mv = al_head(rest);
  const auto tmp = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  if ((al_head(mv) == int64_t{1}) &&
    (al_nth(int64_t{1}, mv) == base) &&
    (al_nth(int64_t{2}, mv) == tmp) &&
    (!(base == tmp)) &&
    (!((base == int64_t{4}) || (base == int64_t{5}) || (tmp == int64_t{4}) || (tmp == int64_t{5}))) &&
    al_is_pair(al_tail(rest))) {
    const auto kill = al_head(al_tail(rest));
    const auto k_op = al_head(kill);
    if (((k_op == int64_t{1}) || (k_op == int64_t{4}) || (k_op == int64_t{14})) &&
      (al_nth(int64_t{1}, kill) == tmp) &&
      ((k_op == int64_t{4}) || (!(al_nth(int64_t{2}, kill) == tmp)))) {
      return al_list(int64_t{14}, base, base, al_nth(int64_t{3}, ins));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`).
[[nodiscard]] AlVal xa_be_x64_peep_al_isect(auto a1, auto a2, auto acc) {
  if (al_is_null(a1) || al_is_null(a2)) {
    return acc;
  } else {
    const auto p = al_head(a1);
    const auto hit = xa_be_x64_peep_al_get(al_head(p), a2);
    if ((!al_is_null(hit)) && al_equal(hit, al_tail(p))) {
      return xa_be_x64_peep_al_isect(al_tail(a1), a2, al_cons(p, acc));
    } else {
      return xa_be_x64_peep_al_isect(al_tail(a1), a2, acc);
    }
  }
}

/// Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both.
[[nodiscard]] AlVal xa_be_x64_peep_copy_isect(auto cm1, auto cm2, auto acc) {
  return xa_be_x64_peep_al_isect(cm1, cm2, acc);
}

/// Extract the back-edge map from a bare map/nil or the peephole configuration vector.
[[nodiscard]] AlVal xa_be_x64_peep_cfg_bm(auto cfg) {
  if (al_is_vec(cfg)) {
    return al_at_c<0>(cfg);
  } else {
    return cfg;
  }
}

/// Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join).
[[nodiscard]] AlVal xa_be_x64_peep_record_edge_ex(auto tgt, auto copy_m, auto slot_m, auto const_m, auto back_m, auto edge_cm) {
  const auto bm = xa_be_x64_peep_cfg_bm(back_m);
  if (al_is_null(bm) || (!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(bm, tgt)) {
    return edge_cm;
  } else {
    const auto prev = al_get(edge_cm, tgt);
    if (al_is_null(prev)) {
      return al_put(edge_cm, tgt, al_list(copy_m, slot_m, const_m));
    } else if (al_is_null(al_head(prev)) &&
      al_is_null(al_head(al_tail(prev))) &&
      al_is_null(al_nth(int64_t{2}, prev))) {
      return edge_cm;
    } else {
      return al_put(edge_cm, tgt, al_list(
        xa_be_x64_peep_al_isect(al_head(prev), copy_m, nullptr),
        xa_be_x64_peep_al_isect(al_head(al_tail(prev)), slot_m, nullptr),
        xa_be_x64_peep_al_isect(al_nth(int64_t{2}, prev), const_m, nullptr)
      ));
    }
  }
}

/// Backwards-compatible forward-edge recorder carrying `copy-m` only.
[[nodiscard]] AlVal xa_be_x64_peep_record_edge(auto tgt, auto copy_m, auto back_m, auto edge_cm) {
  return xa_be_x64_peep_record_edge_ex(tgt, copy_m, nullptr, nullptr, back_m, edge_cm);
}

/// Return true if key `r` is bound in constant-reg alist `al`.
[[nodiscard]] AlVal xa_be_x64_peep_al_has_const_p(auto r, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_head(al_head(al)) == r) {
    return true;
  } else {
    return xa_be_x64_peep_al_has_const_p(r, al_tail(al));
  }
}

/// Tail-recursively filter constant-reg binding `r` from `const-m`.
[[nodiscard]] AlVal xa_be_x64_peep_al_del_const_loop(auto r, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_al_del_const_loop(
      r,
      al_tail(al),
      al_if((al_head(p) == r), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1.
// local
[[nodiscard]] AlVal xa_be_x64_peep_find_const_reg(auto imm, auto const_m, auto forbid) {
  if (al_is_null(const_m)) {
    return int64_t{-1};
  } else if (al_truthy([&]() -> AlVal {
    const auto r = al_head(al_head(const_m));
    return ((r >= int64_t{0}) &&
      (!(r == int64_t{4})) &&
      (!(r == int64_t{5})) &&
      (!(r == forbid)) &&
      al_equal(al_tail(al_head(const_m)), imm));
  }())) {
    return al_head(al_head(const_m));
  } else {
    return xa_be_x64_peep_find_const_reg(imm, al_tail(const_m), forbid);
  }
}

/// Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable.
// local
[[nodiscard]] AlVal xa_be_x64_peep_swap_cc(auto cc) {
  if (al_equal(cc, "e")) {
    return "e";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if (al_equal(cc, "l")) {
    return "g";
  } else if (al_equal(cc, "g")) {
    return "l";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if (al_equal(cc, "b")) {
    return "a";
  } else if (al_equal(cc, "a")) {
    return "b";
  } else if (al_equal(cc, "be")) {
    return "ae";
  } else if (al_equal(cc, "ae")) {
    return "be";
  } else {
    return nullptr;
  }
}

/// Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil.
// local
[[nodiscard]] AlVal xa_be_x64_peep_try_swap_cmp(auto a, auto b, auto r1, auto ref_m, auto last_flags) {
  if (!((!al_is_null(last_flags)) &&
    al_eq(al_head(last_flags), al_sym("cmp-rr")) &&
    (al_nth(int64_t{1}, last_flags) == b) &&
    (al_nth(int64_t{2}, last_flags) == a) &&
    al_is_pair(r1))) {
    return nullptr;
  } else {
    const auto nx = al_head(r1);
    const auto nop = al_head(nx);
    const auto scc = al_if(((nop == int64_t{140}) || (nop == int64_t{5}) || (nop == int64_t{6})), [&]() { return xa_be_x64_peep_swap_cc(al_nth(int64_t{1}, nx)); }, [&]() { return nullptr; });
    if (al_is_null(scc)) {
      return nullptr;
    } else if ((nop == int64_t{140}) &&
      al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8}))) {
      return al_cons(al_list(int64_t{140}, scc, al_nth(int64_t{2}, nx)), al_tail(r1));
    } else if (((nop == int64_t{5}) || (nop == int64_t{6})) &&
      al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8})) &&
      al_has(al_tail(ref_m), al_nth(int64_t{2}, nx))) {
      return al_cons(al_list(nop, scc, al_nth(int64_t{2}, nx)), al_tail(r1));
    } else {
      return nullptr;
    }
  }
}

/// Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_x64_peep_al_del_const(auto r, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_const_p(r, al))))) {
    return al;
  } else {
    return xa_be_x64_peep_al_del_const_loop(r, al, acc);
  }
}

/// Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`.
[[nodiscard]] AlVal xa_be_x64_peep_rt_sv_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_and(
        (al_len(lbl) >= int64_t{6}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(lbl) == int64_t{114}),
            [&]() -> AlVal {
              return al_and(
                (al_at_c<1>(lbl) == int64_t{116}),
                [&]() -> AlVal {
                  return al_and(
                    (al_at_c<2>(lbl) == int64_t{95}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto xar_case_k = al_at_c<3>(lbl);
                        if (al_is_int(xar_case_k)) {
                          switch (al_int(xar_case_k)) {
                            case int64_t{97}:
                            {
                              return (al_equal(lbl, "rt_add2") || al_equal(lbl, "rt_add2_fold"));
                            }
                            case int64_t{98}:
                            {
                              return (al_equal(lbl, "rt_b_vec_ref") ||
                                al_equal(lbl, "rt_b_at") ||
                                al_equal(lbl, "rt_b_cons") ||
                                al_equal(lbl, "rt_b_equal") ||
                                al_equal(lbl, "rt_b_bytes_skip_ws") ||
                                al_equal(lbl, "rt_b_bytes_find_html_special") ||
                                al_equal(lbl, "rt_b_bytes_scan_atom") ||
                                al_equal(lbl, "rt_b_bytes_find_byte") ||
                                al_equal(lbl, "rt_b_map_get") ||
                                al_equal(lbl, "rt_b_map_put") ||
                                al_equal(lbl, "rt_b_map_get_id_sub") ||
                                al_equal(lbl, "rt_b_map_get_sym_raw") ||
                                al_equal(lbl, "rt_b_map_has_sym_raw") ||
                                al_equal(lbl, "rt_b_map_get_str_sub") ||
                                al_equal(lbl, "rt_b_reverse") ||
                                al_equal(lbl, "rt_b_substring"));
                            }
                            case int64_t{99}:
                            {
                              return al_equal(lbl, "rt_cmp");
                            }
                            case int64_t{100}:
                            {
                              return al_equal(lbl, "rt_div2");
                            }
                            case int64_t{101}:
                            {
                              return al_equal(lbl, "rt_equal_bool");
                            }
                            case int64_t{102}:
                            {
                              return al_equal(lbl, "rt_fbip_reverse");
                            }
                            case int64_t{109}:
                            {
                              return (al_equal(lbl, "rt_mul2") || al_equal(lbl, "rt_mod2") || al_equal(lbl, "rt_mul2_fold"));
                            }
                            case int64_t{110}:
                            {
                              return al_equal(lbl, "rt_neg");
                            }
                            case int64_t{115}:
                            {
                              return (al_equal(lbl, "rt_sub2") ||
                                al_equal(lbl, "rt_str_append2") ||
                                al_equal(lbl, "rt_sub2_fold") ||
                                al_equal(lbl, "rt_str_range_to_sym") ||
                                al_equal(lbl, "rt_str_range_to_str"));
                            }
                            default: break;
                          }
                        }
                        return nullptr;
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

/// Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load.
[[nodiscard]] AlVal xa_be_x64_peep_fold_leasib_load(auto ins, auto ins1) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  const auto idx = al_nth(int64_t{3}, ins);
  const auto sc = al_nth(int64_t{4}, ins);
  const auto op1 = al_head(ins1);
  const auto sop = [&]() -> AlVal {
    if ((op1 == int64_t{2}) && (sc == int64_t{3})) {
      return int64_t{44};
    } else if ((op1 == int64_t{2}) && (sc == int64_t{0})) {
      return int64_t{187};
    } else if ((op1 == int64_t{135}) && (sc == int64_t{2})) {
      return int64_t{42};
    } else if ((op1 == int64_t{135}) && (sc == int64_t{0})) {
      return int64_t{247};
    } else if ((op1 == int64_t{261}) && (sc == int64_t{2})) {
      return int64_t{120};
    } else if ((op1 == int64_t{245}) && (sc == int64_t{0})) {
      return int64_t{246};
    } else if ((op1 == int64_t{38}) && (sc == int64_t{0})) {
      return int64_t{40};
    } else {
      return int64_t{0};
    }
  }();
  if ((!(sop == int64_t{0})) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (al_nth(int64_t{2}, ins1) == r) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(base, idx))) {
    const auto sum = (al_nth(int64_t{5}, ins) + al_nth(int64_t{3}, ins1));
    if (al_truthy(xa_be_x64_i32_fits(sum)) &&
      (!(((base == int64_t{5}) || (idx == int64_t{5})) && (sum < int64_t{0})))) {
      if (sum == int64_t{0}) {
        return al_list(sop, r, base, idx);
      } else {
        return al_list(sop, r, base, idx, sum);
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
/// precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
/// rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
// local
[[nodiscard]] AlVal xa_be_x64_peep_pred_copy_p(int64_t d, int64_t s, auto xs, auto copy_m, auto back_m) {
  if (al_is_null(xs) || (!al_is_vec(back_m)) || (al_len(back_m) <= int64_t{1})) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{51}) || (op == int64_t{191}));
  }())) {
    return xa_be_x64_peep_pred_copy_p(d, s, al_tail(xs), copy_m, back_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto pm = al_at_c<1>(back_m);
    return al_and(
      (!al_is_null(pm)),
      [&]() -> AlVal {
        return al_and(
          ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{0})),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto fact = al_get(pm, al_head(al_tail(ins)));
              return al_and(
                al_is_pair(fact),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_head(fact), al_sym("copy")),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto fd = al_head(al_tail(fact));
                        const auto fs = al_tail(al_tail(fact));
                        return (((fd == d) && ((fs == s) || (xa_be_x64_peep_copy_root(fs, copy_m, int64_t{4}) == s))) ||
                          ((op == int64_t{0}) &&
                            (fs == d) &&
                            ((fd == s) || (xa_be_x64_peep_copy_root(fd, copy_m, int64_t{4}) == s))));
                      }();
                    }
                  );
                }
              );
            }();
          }
        );
      }
    );
  }
}

/// Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
/// overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
// local
[[nodiscard]] AlVal xa_be_x64_peep_feeds_fx_guard_p(int64_t d, auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{25}) && ((al_nth(int64_t{1}, ins) == d) || (al_nth(int64_t{2}, ins) == d))) {
      return true;
    } else if (((op == int64_t{13}) || (op == int64_t{31})) &&
      (al_nth(int64_t{1}, ins) == d) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{7})) {
      return true;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{75}) ||
      (op == int64_t{186})) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_peep_overwrites_gpr_p(ins, d))) {
      return nullptr;
    } else {
      return xa_be_x64_peep_feeds_fx_guard_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
/// exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
/// elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
/// True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
/// AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
/// after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
// local
[[nodiscard]] AlVal xa_be_x64_peep_slot_multi_load_p(auto xs, auto off, auto cnt) {
  if (cnt >= int64_t{2}) {
    return true;
  } else if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if ((op == int64_t{2}) &&
      al_equal(al_nth(int64_t{2}, x), int64_t{5}) &&
      al_equal(al_nth(int64_t{3}, x), off)) {
      return xa_be_x64_peep_slot_multi_load_p(al_tail(xs), off, al_fx_add(cnt, int64_t{1}));
    } else {
      return xa_be_x64_peep_slot_multi_load_p(al_tail(xs), off, cnt);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_peep_stk_r11_p(auto xs, auto steps, auto rem, auto off) {
  if (al_is_null(xs) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (op == int64_t{50}) {
      return xa_be_x64_peep_stk_r11_p(al_tail(xs), steps, rem, off);
    } else if (((op == int64_t{2}) || (op == int64_t{38}) || (op == int64_t{135})) &&
      al_equal(al_nth(int64_t{1}, x), int64_t{11}) &&
      al_equal(al_nth(int64_t{2}, x), int64_t{5}) &&
      al_is_int(al_nth(int64_t{3}, x)) &&
      (al_nth(int64_t{3}, x) >= int64_t{16})) {
      return xa_be_x64_peep_slot_multi_load_p(rem, off, int64_t{0});
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8})) {
      return nullptr;
    } else {
      return xa_be_x64_peep_stk_r11_p(al_tail(xs), al_fx_sub(steps, int64_t{1}), rem, off);
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_peep_run_ex(auto xs, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins0 = al_head(xs);
    const auto ins = xa_be_x64_peep_subst_ins(ins0, copy_m);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_be_x64_peep_arm_0(
            ins,
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
        case int64_t{1}:
        {
          return xa_be_x64_peep_arm_1(
            ins,
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        }
        case int64_t{2}:
        {
          return xa_be_x64_peep_arm_2(
            ins,
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        }
        default: break;
      }
    }
    return xa_be_x64_peep_run_ex_tail(
      ins,
      op,
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  }
}

/// Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC.
[[nodiscard]] AlVal xa_be_x64_peep_run_ex_tail(auto ins, auto op, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      {
        const auto base = al_head(al_tail(ins));
        const auto off = al_nth(int64_t{2}, ins);
        const auto r = al_nth(int64_t{3}, ins);
        if (!(base == int64_t{5})) {
          const auto rc = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(r, const_m); });
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
          if (al_is_int(rc) && al_truthy(xa_be_x64_i32_fits(rc))) {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              slot_m,
              km1,
              last_flags,
              back_m,
              edge_cm,
              al_cons(al_list(int64_t{142}, base, off, rc), acc)
            );
          } else {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              slot_m,
              km1,
              last_flags,
              back_m,
              edge_cm,
              al_cons(ins, acc)
            );
          }
        } else if ((off < int64_t{0}) && (off >= safe_slot_min)) {
          const auto cached = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(off, slot_m); });
          if ((!al_is_null(cached)) && (cached == r)) {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              slot_m,
              const_m,
              last_flags,
              back_m,
              edge_cm,
              acc
            );
          } else {
            const auto sm0 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(off, int64_t{8}, slot_m, nullptr); });
            const auto sm1 = [&]() -> AlVal {
              if ((r == int64_t{5}) ||
                ((r == int64_t{11}) && al_truthy(xa_be_x64_peep_stk_r11_p(acc, int64_t{6}, r1, off)))) {
                return sm0;
              } else {
                return al_cons(al_cons(off, r), sm0);
              }
            }();
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              sm1,
              const_m,
              last_flags,
              back_m,
              edge_cm,
              al_cons(ins, acc)
            );
          }
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            nullptr,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{4}:
      {
        const auto r = al_head(al_tail(ins));
        const auto imm = al_nth(int64_t{2}, ins);
        const auto cur_k = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(r, const_m); });
        const auto cmov_k = [&]() -> AlVal {
          if ((r == int64_t{11}) &&
            al_is_pair(r1) &&
            (al_head(al_head(r1)) == int64_t{76}) &&
            (al_nth(int64_t{3}, al_head(r1)) == int64_t{11}) &&
            (!al_is_null(const_m))) {
            const auto kr = xa_be_x64_peep_find_const_reg(imm, const_m, int64_t{11});
            if ((kr >= int64_t{0}) &&
              (!(kr == al_nth(int64_t{2}, al_head(r1)))) &&
              al_truthy(xa_be_x64_peep_dead_after_p(int64_t{11}, al_tail(r1), int64_t{8}))) {
              return kr;
            } else {
              return int64_t{-1};
            }
          } else {
            return int64_t{-1};
          }
        }();
        if ((!al_is_null(cur_k)) && al_equal(cur_k, imm)) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else if (cmov_k >= int64_t{0}) {
          const auto cins = al_head(r1);
          return xa_be_x64_peep_run_ex(
            al_cons(al_list(int64_t{76}, al_nth(int64_t{1}, cins), al_nth(int64_t{2}, cins), cmov_k), al_tail(r1)),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(r, copy_m, nullptr); });
          const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(r, and_m, nullptr); });
          const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m);
          const auto km0 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(r, const_m, nullptr); });
          const auto km1 = al_if(((r == int64_t{4}) || (r == int64_t{5})), [&]() { return km0; }, [&]() { return al_cons(al_cons(r, imm), km0); });
          if (al_equal(imm, int64_t{0}) &&
            al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, al_tail(ref_m), int64_t{8}))) {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              cm1,
              am1,
              sm1,
              km1,
              al_cons(al_sym("logic"), r),
              back_m,
              edge_cm,
              al_cons(al_list(int64_t{163}, r, r), acc)
            );
          } else {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              cm1,
              am1,
              sm1,
              km1,
              xa_be_x64_peep_flags_on_def(last_flags, r),
              back_m,
              edge_cm,
              al_cons(ins, acc)
            );
          }
        }
      }
      case int64_t{5}:
      {
        return xa_be_x64_peep_arm_5(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{6}:
      {
        const auto ecm1 = xa_be_x64_peep_record_edge_ex(
          al_nth(int64_t{2}, ins),
          copy_m,
          slot_m,
          const_m,
          back_m,
          edge_cm
        );
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          ecm1,
          al_cons(ins, acc)
        );
      }
      case int64_t{7}:
      {
        if (al_truthy(xa_be_x64_peep_leading_lbl_p(r1, al_head(al_tail(ins))))) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else if (al_is_pair(acc) &&
          (al_head(al_head(acc)) == int64_t{5}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_head(al_tail(ins)))) &&
          al_truthy(xa_be_x64_peep_leading_lbl_p(r1, al_nth(int64_t{2}, al_head(acc))))) {
          const auto inv = al_list(
            int64_t{5},
            xa_be_x64_invert_cc(al_nth(int64_t{1}, al_head(acc))),
            al_head(al_tail(ins))
          );
          const auto ecm1 = xa_be_x64_peep_record_edge_ex(
            al_head(al_tail(ins)),
            copy_m,
            slot_m,
            const_m,
            back_m,
            edge_cm
          );
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            back_m,
            ecm1,
            al_cons(inv, al_tail(acc))
          );
        } else {
          const auto ecm1 = xa_be_x64_peep_record_edge_ex(
            al_head(al_tail(ins)),
            copy_m,
            slot_m,
            const_m,
            back_m,
            edge_cm
          );
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            back_m,
            ecm1,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{8}:
      {
        const auto ecm1 = xa_be_x64_peep_record_edge_ex(
          al_head(al_tail(ins)),
          copy_m,
          slot_m,
          const_m,
          back_m,
          edge_cm
        );
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          back_m,
          ecm1,
          al_cons(ins, acc)
        );
      }
      case int64_t{10}:
      {
        const auto r = al_head(al_tail(ins));
        const auto imm = al_nth(int64_t{2}, ins);
        if ((!al_is_null(last_flags)) &&
          al_eq(al_head(last_flags), al_sym("cmp-ri")) &&
          (al_nth(int64_t{1}, last_flags) == r) &&
          al_equal(al_nth(int64_t{2}, last_flags), imm)) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            al_list(al_sym("cmp-ri"), r, imm),
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{13}:
      {
        const auto r = al_head(al_tail(ins));
        const auto imm = al_nth(int64_t{2}, ins);
        if ((!al_is_null(last_flags)) &&
          al_eq(al_head(last_flags), al_sym("test-ri")) &&
          (al_nth(int64_t{1}, last_flags) == r) &&
          al_equal(al_nth(int64_t{2}, last_flags), imm)) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            al_list(al_sym("test-ri"), r, imm),
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{22}:
      {
        const auto a = al_head(al_tail(ins));
        const auto b = al_nth(int64_t{2}, ins);
        const auto bc = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(b, const_m); });
        const auto sw = al_if((al_is_int(bc) && al_truthy(xa_be_x64_i32_fits(bc))), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_try_swap_cmp(a, b, r1, ref_m, last_flags); });
        if (al_is_int(bc) && al_truthy(xa_be_x64_i32_fits(bc))) {
          return xa_be_x64_peep_run_ex(
            al_cons(al_list(int64_t{10}, a, bc), r1),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else if ((!al_is_null(last_flags)) &&
          al_eq(al_head(last_flags), al_sym("cmp-rr")) &&
          (al_nth(int64_t{1}, last_flags) == a) &&
          (al_nth(int64_t{2}, last_flags) == b)) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else if (!al_is_null(sw)) {
          return xa_be_x64_peep_run_ex(
            al_cons(al_head(sw), al_tail(sw)),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            al_list(al_sym("cmp-rr"), a, b),
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{28}:
      {
        const auto a = al_head(al_tail(ins));
        const auto b = al_nth(int64_t{2}, ins);
        if ((!al_is_null(last_flags)) &&
          (a == b) &&
          al_eq(al_head(last_flags), al_sym("logic")) &&
          (al_tail(last_flags) == a)) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else if ((!al_is_null(last_flags)) &&
          al_eq(al_head(last_flags), al_sym("test-rr")) &&
          (((al_nth(int64_t{1}, last_flags) == a) && (al_nth(int64_t{2}, last_flags) == b)) ||
            ((al_nth(int64_t{1}, last_flags) == b) && (al_nth(int64_t{2}, last_flags) == a)))) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            al_list(al_sym("test-rr"), a, b),
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{15}:
      {
        const auto r = al_head(al_tail(ins));
        const auto lbl = al_nth(int64_t{2}, ins);
        const auto fold = (al_is_pair(r1) &&
          (al_head(al_head(r1)) == int64_t{2}) &&
          (al_nth(int64_t{1}, al_head(r1)) == r) &&
          (al_nth(int64_t{2}, al_head(r1)) == r) &&
          (al_nth(int64_t{3}, al_head(r1)) == int64_t{0}));
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(r, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(r, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m);
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(r, const_m, nullptr); });
        const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
        return xa_be_x64_peep_run_ex(
          al_if(al_truthy(fold), [&]() { return al_tail(r1); }, [&]() { return r1; }),
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          lf1,
          back_m,
          edge_cm,
          al_cons(al_if(al_truthy(fold), [&]() { return al_list(int64_t{16}, r, lbl); }, [&]() { return ins; }), acc)
        );
      }
      case int64_t{14}:
      {
        return xa_be_x64_peep_arm_14(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{148}:
      {
        const auto fls = al_if(al_is_pair(r1), [&]() { return xa_be_x64_peep_fold_leasib_load(ins, al_head(r1)); }, [&]() { return nullptr; });
        const auto d = al_if(al_is_null(fls), [&]() { return al_head(al_tail(ins)); }, [&]() { return al_nth(int64_t{1}, fls); });
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = [&]() -> AlVal {
          if (al_is_null(fls) &&
            ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}))) {
            return nullptr;
          } else {
            return xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
          }
        }();
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        return xa_be_x64_peep_run_ex(
          al_if(al_is_null(fls), [&]() { return r1; }, [&]() { return al_tail(r1); }),
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          lf1,
          back_m,
          edge_cm,
          al_cons(al_if(al_is_null(fls), [&]() { return ins; }, [&]() { return fls; }), acc)
        );
      }
      case int64_t{145}:
      {
        return xa_be_x64_peep_arm_145(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      default: break;
    }
  }
  return xa_be_x64_peep_run_ex_tail_b(
    ins,
    op,
    r1,
    ref_m,
    safe_slot_min,
    has_jtbl_p,
    copy_m,
    and_m,
    slot_m,
    const_m,
    last_flags,
    back_m,
    edge_cm,
    acc
  );
}

/// Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
/// (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
[[nodiscard]] AlVal xa_be_x64_fold_trunc_imm(auto v, auto wty) {
  if (al_equal(wty, "i8")) {
    const auto b = al_mod(v, int64_t{256});
    const auto u = al_if((b < int64_t{0}), [&]() { return (b + int64_t{256}); }, [&]() { return b; });
    if (u >= int64_t{128}) {
      return (u - int64_t{256});
    } else {
      return u;
    }
  } else if (al_equal(wty, "i16")) {
    const auto b = al_mod(v, int64_t{65536});
    const auto u = al_if((b < int64_t{0}), [&]() { return (b + int64_t{65536}); }, [&]() { return b; });
    if (u >= int64_t{32768}) {
      return (u - int64_t{65536});
    } else {
      return u;
    }
  } else if (al_equal(wty, "i32")) {
    const auto b = al_mod(v, int64_t{4294967296LL});
    const auto u = al_if((b < int64_t{0}), [&]() { return (b + int64_t{4294967296LL}); }, [&]() { return b; });
    if (u >= int64_t{2147483648LL}) {
      return (u - int64_t{4294967296LL});
    } else {
      return u;
    }
  } else {
    return v;
  }
}

/// True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits.
// local
[[nodiscard]] AlVal xa_be_x64_peep_narrow_store_p(auto op, auto w) {
  return (((op == int64_t{39}) && (w >= int64_t{8})) ||
    ((op == int64_t{144}) && (w >= int64_t{16})) ||
    ((op == int64_t{136}) && (w >= int64_t{32})));
}

/// True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg.
// local
[[nodiscard]] AlVal xa_be_x64_peep_dead_at_ret_p(auto d) {
  return ((!(d == int64_t{0})) &&
    (!(d == int64_t{1})) &&
    (!(d == int64_t{2})) &&
    (!(d == int64_t{8})) &&
    (!(d == int64_t{3})) &&
    (!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(d == int64_t{12})) &&
    (!(d == int64_t{13})) &&
    (!(d == int64_t{14})) &&
    (!(d == int64_t{15})));
}

/// True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`.
// local
[[nodiscard]] AlVal xa_be_x64_peep_dead_after_p(auto d, auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{21}) {
      return xa_be_x64_peep_dead_at_ret_p(d);
    } else if (op == int64_t{4}) {
      if (al_head(al_tail(ins)) == d) {
        return true;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if (((op == int64_t{27}) || (op == int64_t{163})) &&
      (al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) {
      if (al_head(al_tail(ins)) == d) {
        return true;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{14}) ||
      (op == int64_t{38}) ||
      (op == int64_t{135}) ||
      (op == int64_t{143}) ||
      (op == int64_t{245}) ||
      (op == int64_t{261})) {
      if ((al_head(al_tail(ins)) == d) && (!(al_nth(int64_t{2}, ins) == d))) {
        return true;
      } else if (al_nth(int64_t{2}, ins) == d) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{40}) ||
      (op == int64_t{42}) ||
      (op == int64_t{44}) ||
      (op == int64_t{148}) ||
      (op == int64_t{187}) ||
      (op == int64_t{246}) ||
      (op == int64_t{247})) {
      if ((al_head(al_tail(ins)) == d) &&
        (!(al_nth(int64_t{2}, ins) == d)) &&
        (!(al_nth(int64_t{3}, ins) == d))) {
        return true;
      } else if ((al_nth(int64_t{2}, ins) == d) || (al_nth(int64_t{3}, ins) == d)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{10}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{13}) ||
      (op == int64_t{31}) ||
      (op == int64_t{32}) ||
      (op == int64_t{33}) ||
      (op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36})) {
      if ((al_head(al_tail(ins)) == d) || (!(al_is_int(al_nth(int64_t{2}, ins))))) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{39}) || (op == int64_t{136}) || (op == int64_t{144}) || (op == int64_t{3})) {
      if ((al_head(al_tail(ins)) == d) || (al_nth(int64_t{3}, ins) == d)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if (op == int64_t{150}) {
      return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if (op == int64_t{142}) {
      if (al_head(al_tail(ins)) == d) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_after_p(d, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else {
      return nullptr;
    }
  }
}

/// Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
/// substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
/// Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_peep_tzcnt_coal(auto d, auto s, auto r, auto rest, int64_t fuel, auto acc) {
  if (al_is_null(rest) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if ((op == int64_t{21}) && al_truthy(xa_be_x64_peep_dead_at_ret_p(d))) {
      return xa_rev_prepend(al_cons(ins, acc), al_tail(rest));
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return nullptr;
    } else if ((op == int64_t{4}) && (!(al_head(al_tail(ins)) == r))) {
      if (al_head(al_tail(ins)) == d) {
        return xa_rev_prepend(acc, rest);
      } else {
        return xa_be_x64_peep_tzcnt_coal(
          d,
          s,
          r,
          al_tail(rest),
          al_fx_sub(fuel, int64_t{1}),
          al_cons(ins, acc)
        );
      }
    } else if (((op == int64_t{57}) || (op == int64_t{58}) || (op == int64_t{67})) &&
      (!(d == int64_t{1})) &&
      (!(r == int64_t{1})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{34}) ||
        (op == int64_t{35}) ||
        (op == int64_t{36}) ||
        (op == int64_t{11}) ||
        (op == int64_t{12})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{1}) && (!(al_head(al_tail(ins)) == r)) && (!(al_head(al_tail(ins)) == d))) {
      const auto s2 = al_if((al_nth(int64_t{2}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{2}, ins); });
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(al_list(int64_t{1}, al_head(al_tail(ins)), s2), acc)
      );
    } else if (((op == int64_t{23}) ||
        (op == int64_t{24}) ||
        (op == int64_t{25}) ||
        (op == int64_t{26}) ||
        (op == int64_t{27})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      const auto s2 = al_if((al_nth(int64_t{2}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{2}, ins); });
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(al_list(op, al_head(al_tail(ins)), s2), acc)
      );
    } else if (((op == int64_t{188}) || (op == int64_t{45})) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d))) {
      const auto sv = al_if((al_nth(int64_t{3}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{3}, ins); });
      const auto nins = [&]() -> AlVal {
        if (al_is_pair(al_tail(al_tail(al_tail(al_tail(ins)))))) {
          return al_list(
            op,
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            sv,
            al_nth(int64_t{4}, ins)
          );
        } else {
          return al_list(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), sv);
        }
      }();
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(nins, acc)
      );
    } else if ((op == int64_t{148}) && (!(al_head(al_tail(ins)) == r)) && (!(al_head(al_tail(ins)) == d))) {
      const auto b = al_if((al_nth(int64_t{2}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{2}, ins); });
      const auto ix = al_if((al_nth(int64_t{3}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{3}, ins); });
      if (ix == int64_t{4}) {
        return nullptr;
      } else {
        return xa_be_x64_peep_tzcnt_coal(
          d,
          s,
          r,
          al_tail(rest),
          al_fx_sub(fuel, int64_t{1}),
          al_cons(al_list(
            int64_t{148},
            al_head(al_tail(ins)),
            b,
            ix,
            al_nth(int64_t{4}, ins),
            al_nth(int64_t{5}, ins)
          ), acc)
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly.
[[nodiscard]] AlVal xa_be_x64_peep_arm_145(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto w = al_head(al_tail(ins));
  const auto d = al_nth(int64_t{2}, ins);
  const auto s = al_nth(int64_t{3}, ins);
  const auto sk = xa_be_x64_peep_145_skip(w, d, s, r1, acc, ref_m);
  if (!al_is_null(sk)) {
    return xa_be_x64_peep_run_ex(
      al_if(al_eq(sk, al_sym("drop2")), [&]() { return al_tail(r1); }, [&]() { return r1; }),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if (al_is_pair(r1) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    al_truthy(xa_be_x64_peep_narrow_store_p(al_head(al_head(r1)), w)) &&
    (al_nth(int64_t{3}, al_head(r1)) == d) &&
    (!(al_nth(int64_t{1}, al_head(r1)) == d))) {
    const auto st_ins = al_head(r1);
    const auto nst = al_list(al_head(st_ins), al_nth(int64_t{1}, st_ins), al_nth(int64_t{2}, st_ins), s);
    if (al_truthy(xa_be_x64_peep_dead_after_p(d, al_tail(r1), int64_t{4}))) {
      return xa_be_x64_peep_run_ex(
        al_cons(nst, al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        last_flags,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
      const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
      const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
      const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
      return xa_be_x64_peep_run_ex(
        al_cons(nst, al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm1,
        am1,
        sm1,
        km1,
        lf1,
        back_m,
        edge_cm,
        al_cons(ins, acc)
      );
    }
  } else {
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      lf1,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes.
[[nodiscard]] AlVal xa_be_x64_peep_arm_189(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, [[maybe_unused]] auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto d = al_head(al_tail(ins));
  const auto s = al_nth(int64_t{2}, ins);
  const auto coal = [&]() -> AlVal {
    if (al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{1}) &&
      (al_nth(int64_t{2}, al_head(r1)) == d) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_head(al_tail(al_head(r1)));
        return ((!(r == d)) && (!(r == int64_t{4})) && (!(r == int64_t{5})));
      }())) {
      return xa_be_x64_peep_tzcnt_coal(
        d,
        s,
        al_head(al_tail(al_head(r1))),
        al_tail(r1),
        int64_t{12},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(coal)) {
    const auto r = al_head(al_tail(al_head(r1)));
    const auto acc0 = [&]() -> AlVal {
      if ((!(d == s)) &&
        al_is_pair(acc) &&
        (al_head(al_head(acc)) == int64_t{163}) &&
        (al_head(al_tail(al_head(acc))) == d) &&
        (al_nth(int64_t{2}, al_head(acc)) == d)) {
        return al_tail(acc);
      } else {
        return acc;
      }
    }();
    const auto acc1 = al_if((r == s), [&]() { return acc0; }, [&]() { return al_cons(al_list(int64_t{163}, r, r), acc0); });
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(r, xa_be_x64_peep_al_del_copy(d, copy_m, nullptr), nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(r, xa_be_x64_peep_al_del_and(d, and_m, nullptr), nullptr); });
    const auto sm1 = [&]() -> AlVal {
      if (al_is_null(slot_m)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_al_del_slot_reg(
          r,
          xa_be_x64_peep_al_del_slot_reg(d, slot_m, nullptr),
          nullptr
        );
      }
    }();
    const auto km1 = [&]() -> AlVal {
      if (al_is_null(const_m)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_al_del_const(
          r,
          xa_be_x64_peep_al_del_const(d, const_m, nullptr),
          nullptr
        );
      }
    }();
    return xa_be_x64_peep_run_ex(
      coal,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      nullptr,
      back_m,
      edge_cm,
      al_cons(al_list(int64_t{189}, r, s), acc1)
    );
  } else {
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_reg(d, slot_m, nullptr); });
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      nullptr,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
/// stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
/// when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_peep_fold_shl_leasib(auto ins, auto r1, auto ref_m) {
  const auto d = al_head(al_tail(ins));
  const auto k = al_nth(int64_t{2}, ins);
  if (al_is_null(r1) ||
    (!al_is_int(k)) ||
    (k < int64_t{1}) ||
    (k > int64_t{3}) ||
    (d == int64_t{4}) ||
    (d == int64_t{5})) {
    return nullptr;
  } else {
    const auto ins1 = al_head(r1);
    const auto op1 = al_head(ins1);
    if ((op1 == int64_t{148}) && (al_nth(int64_t{4}, ins1) == int64_t{0})) {
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto b = al_nth(int64_t{2}, ins1);
      const auto i = al_nth(int64_t{3}, ins1);
      const auto disp = al_nth(int64_t{5}, ins1);
      const auto other = [&]() -> AlVal {
        if ((i == d) && (!(b == d))) {
          return b;
        } else if ((b == d) && (!(i == d))) {
          return i;
        } else {
          return int64_t{-1};
        }
      }();
      const auto r2 = al_tail(r1);
      if ((other >= int64_t{0}) &&
        (!((other == int64_t{5}) && (disp < int64_t{0}))) &&
        ((dst == d) || al_truthy(xa_be_x64_peep_dead_after_p(d, r2, int64_t{8}))) &&
        al_truthy(xa_be_x64_peep_flags_dead_next_p(r2, al_tail(ref_m), int64_t{16}))) {
        return al_cons(al_list(al_list(int64_t{148}, dst, other, d, k, disp)), r2);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(al_tail(r1)) &&
      (((op1 == int64_t{11}) && (al_head(al_tail(ins1)) == d)) ||
        ((op1 == int64_t{14}) &&
          (al_nth(int64_t{2}, ins1) == d) &&
          (!(al_head(al_tail(ins1)) == int64_t{4})) &&
          (!(al_head(al_tail(ins1)) == int64_t{5}))))) {
      const auto treg = al_head(al_tail(ins1));
      const auto imm = al_if((op1 == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins1); }, [&]() { return al_nth(int64_t{3}, ins1); });
      const auto m1 = al_head(al_tail(r1));
      const auto skip_ld = ((al_head(m1) == int64_t{2}) &&
        (al_nth(int64_t{2}, m1) == int64_t{5}) &&
        (!(al_head(al_tail(m1)) == d)) &&
        (!(al_head(al_tail(m1)) == treg)) &&
        al_is_pair(al_tail(al_tail(r1))) &&
        (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{148}));
      const auto ins2 = al_if(al_truthy(skip_ld), [&]() { return al_head(al_tail(al_tail(r1))); }, [&]() { return m1; });
      const auto r3 = al_if(al_truthy(skip_ld), [&]() { return al_tail(al_tail(al_tail(r1))); }, [&]() { return al_tail(al_tail(r1)); });
      if (!((al_head(ins2) == int64_t{148}) && (al_nth(int64_t{4}, ins2) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto dst = al_nth(int64_t{1}, ins2);
        const auto b = al_nth(int64_t{2}, ins2);
        const auto i = al_nth(int64_t{3}, ins2);
        const auto sum = (imm + al_nth(int64_t{5}, ins2));
        const auto other = [&]() -> AlVal {
          if ((i == treg) && (!(b == treg)) && (!(b == d))) {
            return b;
          } else if ((b == treg) && (!(i == treg)) && (!(i == d))) {
            return i;
          } else {
            return int64_t{-1};
          }
        }();
        if ((other >= int64_t{0}) &&
          al_truthy(xa_be_x64_i32_fits(sum)) &&
          (!((other == int64_t{5}) && (sum < int64_t{0}))) &&
          ((!al_truthy(skip_ld)) ||
            ((!(al_head(al_tail(m1)) == other)) && (!(al_head(al_tail(m1)) == dst)))) &&
          ((dst == d) || al_truthy(xa_be_x64_peep_dead_after_p(d, r3, int64_t{8}))) &&
          ((treg == d) ||
            (dst == treg) ||
            al_truthy(xa_be_x64_peep_dead_after_p(treg, r3, int64_t{8}))) &&
          al_truthy(xa_be_x64_peep_flags_dead_next_p(r3, al_tail(ref_m), int64_t{16}))) {
          return al_cons(al_if(al_truthy(skip_ld), [&]() { return al_list(m1, al_list(int64_t{148}, dst, other, d, k, sum)); }, [&]() { return al_list(al_list(int64_t{148}, dst, other, d, k, sum)); }), r3);
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
/// store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
// local
[[nodiscard]] AlVal xa_be_x64_peep_u16_store_dead_mask_p(auto d, auto xs, auto ref_m, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{144}) || (op == int64_t{39})) &&
      (al_nth(int64_t{3}, ins) == d) &&
      (!(al_nth(int64_t{1}, ins) == d))) {
      return al_and(
        xa_be_x64_peep_dead_after_p(d, al_tail(xs), int64_t{10}),
        [&]() -> AlVal {
          return xa_be_x64_peep_flags_dead_next_p(al_tail(xs), al_tail(ref_m), int64_t{32});
        }
      );
    } else if (((op == int64_t{14}) || (op == int64_t{148})) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      ((op == int64_t{14}) || (!(al_nth(int64_t{3}, ins) == d)))) {
      return xa_be_x64_peep_u16_store_dead_mask_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`.
// local
[[nodiscard]] AlVal xa_be_x64_peep_arm_24(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto back_m, auto edge_cm, auto acc) {
  const auto d = al_head(al_tail(ins));
  const auto s = al_nth(int64_t{2}, ins);
  const auto a = al_if((al_is_null(copy_m) || (d == int64_t{4}) || (d == int64_t{5})), [&]() { return d; }, [&]() { return xa_be_x64_peep_copy_root(d, copy_m, int64_t{4}); });
  const auto lf1 = al_if(((!(a == d)) && (!(a == int64_t{4})) && (!(a == int64_t{5})) && (!(s == d))), [&]() { return al_list(al_sym("cmp-rr"), a, s); }, [&]() { return nullptr; });
  const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
  const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
  const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
  const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
  return xa_be_x64_peep_run_ex(
    r1,
    ref_m,
    safe_slot_min,
    has_jtbl_p,
    cm1,
    am1,
    sm1,
    km1,
    lf1,
    back_m,
    edge_cm,
    al_cons(ins, acc)
  );
}

/// `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store.
// local
[[nodiscard]] AlVal xa_be_x64_peep_arm_143(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto d = al_head(al_tail(ins));
  const auto drop_mask = al_and(
    (!(d == int64_t{4})),
    [&]() -> AlVal {
      return al_and(
        (!(d == int64_t{5})),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(r1),
            [&]() -> AlVal {
              return al_and(
                (al_head(al_head(r1)) == int64_t{31}),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(al_tail(al_head(r1))) == d),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{65535}),
                        [&]() -> AlVal {
                          return xa_be_x64_peep_u16_store_dead_mask_p(d, al_tail(r1), ref_m, int64_t{3});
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
  const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
  const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
  const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
  const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
  const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
  return xa_be_x64_peep_run_ex(
    al_if(al_truthy(drop_mask), [&]() { return al_tail(r1); }, [&]() { return r1; }),
    ref_m,
    safe_slot_min,
    has_jtbl_p,
    cm1,
    am1,
    sm1,
    km1,
    lf1,
    back_m,
    edge_cm,
    al_cons(ins, acc)
  );
}

/// `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`.
// local
[[nodiscard]] AlVal xa_be_x64_peep_arm_34(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto fl = xa_be_x64_peep_fold_shl_leasib(ins, r1, ref_m);
  if (!al_is_null(fl)) {
    return xa_be_x64_peep_run_ex(
      xa_append_fast(al_head(fl), al_tail(fl)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else {
    const auto d = al_head(al_tail(ins));
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      nullptr,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms.
[[nodiscard]] AlVal xa_be_x64_peep_run_ex_tail_b(auto ins, auto op, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{76}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          lf1,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      case int64_t{140}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto lf0 = xa_be_x64_peep_flags_on_def(last_flags, d);
        if (al_is_pair(r1) &&
          (al_head(al_head(r1)) == int64_t{141}) &&
          (al_nth(int64_t{1}, al_head(r1)) == d) &&
          (!(d == int64_t{4})) &&
          (!(d == int64_t{5}))) {
          return xa_be_x64_peep_run_ex(
            al_tail(r1),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm1,
            am1,
            sm1,
            km1,
            al_list(al_sym("setcc"), lf0, d, al_head(al_tail(ins))),
            back_m,
            edge_cm,
            al_cons(al_head(r1), al_cons(ins, acc))
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm1,
            am1,
            sm1,
            km1,
            lf0,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{150}:
      {
        const auto off = al_head(al_tail(ins));
        const auto imm = al_nth(int64_t{2}, ins);
        if ((off == int64_t{224}) && al_equal(imm, int64_t{0})) {
          if (!(al_is_null(xa_be_x64_peep_al_get(int64_t{-1}, const_m)))) {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              slot_m,
              const_m,
              last_flags,
              back_m,
              edge_cm,
              acc
            );
          } else {
            return xa_be_x64_peep_run_ex(
              r1,
              ref_m,
              safe_slot_min,
              has_jtbl_p,
              copy_m,
              and_m,
              slot_m,
              al_cons(al_cons(int64_t{-1}, true), const_m),
              last_flags,
              back_m,
              edge_cm,
              al_cons(ins, acc)
            );
          }
        } else if ((off >= int64_t{217}) && (off <= int64_t{231})) {
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{71}:
      {
        const auto off = al_head(al_tail(ins));
        const auto r = al_nth(int64_t{2}, ins);
        if ((off == int64_t{216}) &&
          (r == int64_t{11}) &&
          (!al_is_null(const_m)) &&
          (!(al_is_pair(acc) &&
            (al_head(al_head(acc)) == int64_t{4}) &&
            al_equal(al_head(al_tail(al_head(acc))), int64_t{11}))) &&
          al_truthy([&]() -> AlVal {
            const auto kv = xa_be_x64_peep_al_get(int64_t{11}, const_m);
            return (al_is_int(kv) && (!al_is_f64(kv)) && (kv >= int64_t{2}) && (kv <= int64_t{8}));
          }())) {
          const auto kv = xa_be_x64_peep_al_get(int64_t{11}, const_m);
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(al_list(int64_t{150}, int64_t{216}, kv), acc)
          );
        } else if ((off == int64_t{224}) &&
          (!al_is_null(const_m)) &&
          al_equal(xa_be_x64_peep_al_get(r, const_m), int64_t{0})) {
          const auto km1 = al_if((!(al_is_null(xa_be_x64_peep_al_get(int64_t{-1}, const_m)))), [&]() { return const_m; }, [&]() { return al_cons(al_cons(int64_t{-1}, true), const_m); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else if ((off >= int64_t{217}) && (off <= int64_t{231})) {
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{17}:
      {
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(int64_t{11}, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(int64_t{11}, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(int64_t{11}, copy_m, slot_m);
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{11}, const_m, nullptr); });
        const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, int64_t{11});
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          lf1,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      case int64_t{79}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{114}:
      case int64_t{168}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{211}:
      case int64_t{248}:
      {
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
        if ((al_head(al_tail(ins)) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            nullptr,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{142}:
      {
        const auto base = al_head(al_tail(ins));
        const auto off = al_nth(int64_t{2}, ins);
        if (!(base == int64_t{5})) {
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else if ((off < int64_t{0}) && (off >= safe_slot_min)) {
          const auto sm1 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(off, int64_t{8}, slot_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            sm1,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            nullptr,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{115}:
      {
        if (!(al_head(al_tail(ins)) == int64_t{5})) {
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(int64_t{-1}, const_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            km1,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            nullptr,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      {
        const auto d = al_head(al_tail(ins));
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        const auto zself = ((op == int64_t{27}) && (d == al_nth(int64_t{2}, ins)));
        const auto km0 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto km1 = al_if((al_truthy(zself) && (!(d == int64_t{4})) && (!(d == int64_t{5}))), [&]() { return al_cons(al_cons(d, int64_t{0}), km0); }, [&]() { return km0; });
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          al_if(al_truthy(xa_peep_nop_p(ins)), [&]() { return nullptr; }, [&]() { return al_cons(al_sym("logic"), d); }),
          back_m,
          edge_cm,
          al_cons(al_if(al_truthy(zself), [&]() { return al_list(int64_t{163}, d, d); }, [&]() { return ins; }), acc)
        );
      }
      case int64_t{11}:
      case int64_t{12}:
      {
        return xa_be_x64_peep_arm_11_12(
          ins,
          op,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{143}:
      {
        return xa_be_x64_peep_arm_143(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{16}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{56}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{141}:
      case int64_t{261}:
      {
        const auto d = al_head(al_tail(ins));
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          lf1,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      case int64_t{77}:
      {
        const auto d = al_head(al_tail(ins));
        const auto s = al_nth(int64_t{2}, ins);
        const auto imm = al_nth(int64_t{3}, ins);
        const auto sc = [&]() -> AlVal {
          if ((!(d == int64_t{4})) &&
            (!(d == int64_t{5})) &&
            (!(s == int64_t{4})) &&
            (!(s == int64_t{5})) &&
            (!((s & int64_t{7}) == int64_t{4})) &&
            al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, al_tail(ref_m), int64_t{8}))) {
            return xa_be_x64_mul_lea_sc(imm);
          } else {
            return int64_t{0};
          }
        }();
        if (sc > int64_t{0}) {
          return xa_be_x64_peep_run_ex(
            al_cons(al_list(int64_t{148}, d, s, s, sc, int64_t{0}), r1),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
          );
        } else {
          const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
          const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
          const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
          const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
          return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm1,
            am1,
            sm1,
            km1,
            nullptr,
            back_m,
            edge_cm,
            al_cons(ins, acc)
          );
        }
      }
      case int64_t{189}:
      {
        return xa_be_x64_peep_arm_189(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{34}:
      {
        return xa_be_x64_peep_arm_34(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          last_flags,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{24}:
      {
        return xa_be_x64_peep_arm_24(
          ins,
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          copy_m,
          and_m,
          slot_m,
          const_m,
          back_m,
          edge_cm,
          acc
        );
      }
      case int64_t{23}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{163}:
      {
        const auto d = al_head(al_tail(ins));
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
        const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
        const auto km0 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
        const auto km1 = [&]() -> AlVal {
          if ((op == int64_t{163}) &&
            (d == al_nth(int64_t{2}, ins)) &&
            (!(d == int64_t{4})) &&
            (!(d == int64_t{5}))) {
            return al_cons(al_cons(d, int64_t{0}), km0);
          } else {
            return km0;
          }
        }();
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          cm1,
          am1,
          sm1,
          km1,
          nullptr,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      case int64_t{9}:
      {
        const auto tgt = al_head(al_tail(ins));
        const auto sv_hit = al_or(
          xa_be_x64_peep_rt_sv_p(tgt),
          [&]() -> AlVal {
            return al_and(
              al_is_vec(back_m),
              [&]() -> AlVal {
                return al_and(
                  (al_len(back_m) > int64_t{3}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto svm = al_at_c<3>(back_m);
                      return ((!al_is_null(svm)) && al_has(svm, tgt));
                    }();
                  }
                );
              }
            );
          }
        );
        const auto km1 = al_if(al_truthy(sv_hit), [&]() { return sexp(al_cons(int64_t{-1}, true)); }, [&]() { return nullptr; });
        return xa_be_x64_peep_run_ex(
          r1,
          ref_m,
          safe_slot_min,
          has_jtbl_p,
          nullptr,
          nullptr,
          nullptr,
          km1,
          nullptr,
          back_m,
          edge_cm,
          al_cons(ins, acc)
        );
      }
      default: break;
    }
  }
  return xa_be_x64_peep_run_ex(
    r1,
    ref_m,
    safe_slot_min,
    has_jtbl_p,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    back_m,
    edge_cm,
    al_cons(ins, acc)
  );
}

/// `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records.
[[nodiscard]] AlVal xa_be_x64_peep_arm_0(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto lbl = al_head(al_tail(ins));
  const auto fall_p = al_and(
    al_is_pair(acc),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto pop = al_head(al_head(acc));
        return (!((pop == int64_t{7}) || (pop == int64_t{8}) || (pop == int64_t{21}) || (pop == int64_t{60})));
      }();
    }
  );
  const auto acc1 = xa_be_x64_peep_trim_acc_lbl(acc, lbl);
  const auto bm = xa_be_x64_peep_cfg_bm(back_m);
  if ((!al_truthy(has_jtbl_p)) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) &&
    (!(al_has(al_head(ref_m), lbl)))) {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      al_cons(ins, acc1)
    );
  } else if ((!al_is_null(bm)) &&
    (!(al_has(bm, lbl))) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) &&
    al_has(edge_cm, lbl)) {
    const auto ec = al_get(edge_cm, lbl);
    const auto ec_cm = al_nth(int64_t{0}, ec);
    const auto ec_sm = al_nth(int64_t{1}, ec);
    const auto ec_km = al_nth(int64_t{2}, ec);
    const auto cm_in = al_if(al_truthy(fall_p), [&]() { return xa_be_x64_peep_al_isect(copy_m, ec_cm, nullptr); }, [&]() { return ec_cm; });
    const auto sm_in = al_if(al_truthy(fall_p), [&]() { return xa_be_x64_peep_al_isect(slot_m, ec_sm, nullptr); }, [&]() { return ec_sm; });
    const auto km_in = al_if(al_truthy(fall_p), [&]() { return xa_be_x64_peep_al_isect(const_m, ec_km, nullptr); }, [&]() { return ec_km; });
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm_in,
      nullptr,
      sm_in,
      km_in,
      nullptr,
      back_m,
      edge_cm,
      al_cons(ins, acc1)
    );
  } else if (al_is_vec(back_m) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) &&
    (!(al_has(al_at_c<2>(back_m), lbl)))) {
    const auto fact = al_get(al_at_c<1>(back_m), lbl);
    if (al_truthy(fall_p) && al_is_pair(fact) && al_eq(al_head(fact), al_sym("cold-clob"))) {
      const auto k = xa_be_x64_peep_kill_mask(al_tail(fact), copy_m, slot_m);
      return xa_be_x64_peep_run_ex(
        r1,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        al_head(k),
        nullptr,
        al_tail(k),
        nullptr,
        nullptr,
        back_m,
        edge_cm,
        al_cons(ins, acc1)
      );
    } else {
      const auto ps = al_if((al_is_pair(fact) && al_eq(al_head(fact), al_sym("slot"))), [&]() { return al_tail(fact); }, [&]() { return nullptr; });
      const auto sm_in = [&]() -> AlVal {
        if (al_is_pair(ps) &&
          (al_head(ps) >= safe_slot_min) &&
          ((!al_truthy(fall_p)) ||
            al_truthy([&]() -> AlVal {
              const auto h = xa_be_x64_peep_al_get(al_head(ps), slot_m);
              return ((!al_is_null(h)) && (h == al_tail(ps)));
            }()))) {
          return al_list(ps);
        } else {
          return nullptr;
        }
      }();
      const auto pc = al_if((al_is_pair(fact) && al_eq(al_head(fact), al_sym("copy"))), [&]() { return al_tail(fact); }, [&]() { return nullptr; });
      const auto cm_in = [&]() -> AlVal {
        if (al_is_pair(pc) &&
          ((!al_truthy(fall_p)) ||
            al_truthy([&]() -> AlVal {
              const auto h1 = xa_be_x64_peep_al_get(al_head(pc), copy_m);
              const auto h2 = xa_be_x64_peep_al_get(al_tail(pc), copy_m);
              return (((!al_is_null(h1)) && (h1 == al_tail(pc))) || ((!al_is_null(h2)) && (h2 == al_head(pc))));
            }()))) {
          return al_list(pc);
        } else {
          return nullptr;
        }
      }();
      return xa_be_x64_peep_run_ex(
        r1,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm_in,
        nullptr,
        sm_in,
        nullptr,
        nullptr,
        back_m,
        edge_cm,
        al_cons(ins, acc1)
      );
    }
  } else {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      back_m,
      edge_cm,
      al_cons(ins, acc1)
    );
  }
}

/// `(1 d s)` mov-rr arm: see earlier commit for full behavior comment.
[[nodiscard]] AlVal xa_be_x64_peep_arm_1(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto d = al_head(al_tail(ins));
  const auto s = al_nth(int64_t{2}, ins);
  const auto sc = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(s, const_m); });
  const auto fcl = al_if((al_is_pair(r1) && (!(d == int64_t{4})) && (!(d == int64_t{5})) && (!(d == s))), [&]() { return xa_be_x64_peep_fold_lea_load(al_list(int64_t{14}, d, s, int64_t{0}), al_head(r1)); }, [&]() { return nullptr; });
  const auto cs = al_if(al_is_null(fcl), [&]() { return xa_be_x64_peep_try_comm_swap(d, s, r1, ref_m); }, [&]() { return nullptr; });
  if (d == s) {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if (!al_is_null(fcl)) {
    return xa_be_x64_peep_run_ex(
      al_cons(fcl, al_tail(r1)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if (!al_is_null(cs)) {
    return xa_be_x64_peep_run_ex(
      al_cons(cs, al_tail(al_tail(r1))),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(d == int64_t{11})) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    (!(s == int64_t{11})) &&
    (!(d == s)) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{2}) &&
    (al_head(al_tail(al_head(r1))) == int64_t{11}) &&
    (al_nth(int64_t{2}, al_head(r1)) == int64_t{5}) &&
    al_is_int(al_nth(int64_t{3}, al_head(r1))) &&
    (al_nth(int64_t{3}, al_head(r1)) < int64_t{0}) &&
    al_is_pair(al_tail(r1)) &&
    al_truthy([&]() -> AlVal {
      const auto i2 = al_head(al_tail(r1));
      return al_and(
        ((al_head(i2) == int64_t{23}) ||
          (al_head(i2) == int64_t{25}) ||
          (al_head(i2) == int64_t{26}) ||
          (al_head(i2) == int64_t{27}) ||
          (al_head(i2) == int64_t{37})),
        [&]() -> AlVal {
          return al_and(
            (al_head(al_tail(i2)) == d),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{2}, i2) == int64_t{11}),
                [&]() -> AlVal {
                  return xa_be_x64_peep_dead_after_p(int64_t{11}, al_tail(al_tail(r1)), int64_t{10});
                }
              );
            }
          );
        }
      );
    }())) {
    const auto ld = al_head(r1);
    const auto alu = al_head(al_tail(r1));
    const auto r3 = al_tail(al_tail(r1));
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{2}, d, int64_t{5}, al_nth(int64_t{3}, ld)), al_cons(al_list(al_head(alu), d, s), r3)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((s == int64_t{11}) &&
    (!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(d == int64_t{11})) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{33}) &&
    (al_nth(int64_t{1}, al_head(r1)) == d) &&
    al_is_pair(al_tail(r1)) &&
    (al_head(al_head(al_tail(r1))) == int64_t{190}) &&
    al_truthy([&]() -> AlVal {
      const auto rmw = al_head(al_tail(r1));
      return al_and(
        (al_nth(int64_t{3}, rmw) == d),
        [&]() -> AlVal {
          return al_and(
            (!(al_nth(int64_t{1}, rmw) == d)),
            [&]() -> AlVal {
              return al_and(
                (!(al_nth(int64_t{2}, rmw) == d)),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_nth(int64_t{1}, rmw) == int64_t{11})),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_nth(int64_t{2}, rmw) == int64_t{11})),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_peep_dead_after_p(d, al_tail(al_tail(r1)), int64_t{6}),
                            [&]() -> AlVal {
                              return xa_be_x64_peep_dead_after_p(int64_t{11}, al_tail(al_tail(r1)), int64_t{6});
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
    }())) {
    const auto xor_i = al_head(r1);
    const auto rmw = al_head(al_tail(r1));
    const auto nxor = al_list(int64_t{33}, int64_t{11}, al_nth(int64_t{2}, xor_i));
    const auto nrmw = al_list(
      int64_t{190},
      al_nth(int64_t{1}, rmw),
      al_nth(int64_t{2}, rmw),
      int64_t{11},
      al_nth(int64_t{4}, rmw),
      al_nth(int64_t{5}, rmw)
    );
    return xa_be_x64_peep_run_ex(
      al_cons(nxor, al_cons(nrmw, al_tail(al_tail(r1)))),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    al_is_pair(r1) &&
    al_truthy(xa_be_x64_peep_overwrites_gpr_p(al_head(r1), d))) {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if (al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{31}) &&
    (al_nth(int64_t{1}, al_head(r1)) == d)) {
    const auto ins1 = al_head(r1);
    const auto imm = al_nth(int64_t{2}, ins1);
    const auto r2 = al_tail(r1);
    const auto cur_and = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(d, and_m); });
    const auto next_cmp_p = al_and(
      (!al_is_null(cur_and)),
      [&]() -> AlVal {
        return al_and(
          (al_head(cur_and) == s),
          [&]() -> AlVal {
            return al_and(
              (al_tail(cur_and) == imm),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(r2),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto op2 = al_head(al_head(r2));
                      return (((op2 == int64_t{10}) && (al_nth(int64_t{1}, al_head(r2)) == d)) ||
                        ((op2 == int64_t{22}) &&
                          ((al_nth(int64_t{1}, al_head(r2)) == d) || (al_nth(int64_t{2}, al_head(r2)) == d))));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
    if (al_truthy(next_cmp_p)) {
      return xa_be_x64_peep_run_ex(
        r2,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      const auto am1 = al_cons(al_cons(d, al_cons(s, imm)), al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); }));
      const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
      const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
      return xa_be_x64_peep_run_ex(
        r2,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm1,
        am1,
        sm1,
        km1,
        al_cons(al_sym("logic"), d),
        back_m,
        edge_cm,
        al_cons(ins1, al_cons(ins, acc))
      );
    }
  } else if ((!al_is_null(copy_m)) &&
    al_truthy([&]() -> AlVal {
      const auto c1 = xa_be_x64_peep_al_get(d, copy_m);
      const auto c2 = xa_be_x64_peep_al_get(s, copy_m);
      return (((!al_is_null(c1)) && (c1 == s)) || ((!al_is_null(c2)) && (c2 == d)));
    }())) {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    al_is_int(sc) &&
    al_truthy(xa_be_x64_i32_fits(sc)) &&
    (!(al_truthy(xa_be_x64_peep_feeds_fx_guard_p(d, r1, int64_t{4})))) &&
    (!(al_truthy(xa_be_x64_peep_pred_copy_p(d, s, r1, copy_m, back_m))))) {
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{4}, d, sc), r1),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((!(d == int64_t{4})) &&
    (!(s == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(s == int64_t{5})) &&
    al_is_pair(r1) &&
    ((al_head(al_head(r1)) == int64_t{11}) || (al_head(al_head(r1)) == int64_t{12})) &&
    (al_nth(int64_t{1}, al_head(r1)) == d) &&
    al_truthy([&]() -> AlVal {
      const auto disp = al_if((al_head(al_head(r1)) == int64_t{11}), [&]() { return al_nth(int64_t{2}, al_head(r1)); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, al_head(r1))); });
      return al_and(
        xa_be_x64_i32_fits(disp),
        [&]() -> AlVal {
          return xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{16});
        }
      );
    }())) {
    const auto disp = al_if((al_head(al_head(r1)) == int64_t{11}), [&]() { return al_nth(int64_t{2}, al_head(r1)); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, al_head(r1))); });
    if (disp == int64_t{0}) {
      return xa_be_x64_peep_run_ex(
        al_cons(ins, al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        last_flags,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto cm_post = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      return xa_be_x64_peep_run_ex(
        al_cons(al_list(int64_t{14}, d, s, disp), al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm_post,
        and_m,
        slot_m,
        const_m,
        last_flags,
        back_m,
        edge_cm,
        acc
      );
    }
  } else if ((!(d == int64_t{4})) &&
    (!(s == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(s == int64_t{5})) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{23}) &&
    (al_nth(int64_t{1}, al_head(r1)) == d) &&
    al_truthy([&]() -> AlVal {
      const auto raw_r2 = al_nth(int64_t{2}, al_head(r1));
      const auto cm_d = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      const auto r2 = xa_be_x64_peep_copy_root(raw_r2, cm_d, int64_t{4});
      return al_and(
        (!(raw_r2 == d)),
        [&]() -> AlVal {
          return al_and(
            (!(r2 == d)),
            [&]() -> AlVal {
              return al_and(
                (!(r2 == int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    (!(r2 == int64_t{5})),
                    [&]() -> AlVal {
                      return al_and(
                        ((!((r2 & int64_t{7}) == int64_t{4})) || (!((s & int64_t{7}) == int64_t{4}))),
                        [&]() -> AlVal {
                          return xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8});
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
    }())) {
    const auto cm_d = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto r2 = xa_be_x64_peep_copy_root(al_nth(int64_t{2}, al_head(r1)), cm_d, int64_t{4});
    const auto swp = ((r2 & int64_t{7}) == int64_t{4});
    const auto lb = al_if(al_truthy(swp), [&]() { return r2; }, [&]() { return s; });
    const auto li = al_if(al_truthy(swp), [&]() { return s; }, [&]() { return r2; });
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{148}, d, lb, li, int64_t{0}, int64_t{0}), al_tail(r1)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if ((!(d == int64_t{4})) &&
    (!(s == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    (!(s == int64_t{5})) &&
    (!((s & int64_t{7}) == int64_t{4})) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{34}) &&
    (al_nth(int64_t{1}, al_head(r1)) == d) &&
    (al_nth(int64_t{2}, al_head(r1)) == int64_t{1}) &&
    al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8}))) {
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{148}, d, s, s, int64_t{0}, int64_t{0}), al_tail(r1)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else {
    const auto cm0 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto cm1 = al_if(((d == int64_t{4}) || (d == int64_t{5}) || (s == int64_t{4}) || (s == int64_t{5})), [&]() { return cm0; }, [&]() { return al_cons(al_cons(d, s), cm0); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      lf1,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// `(2 r base off)` load arm.
[[nodiscard]] AlVal xa_be_x64_peep_arm_2(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto r = al_head(al_tail(ins));
  const auto base = al_nth(int64_t{2}, ins);
  const auto off = al_nth(int64_t{3}, ins);
  const auto sp_p = ((base == int64_t{5}) && (off < int64_t{0}) && (off >= safe_slot_min));
  const auto cached = al_if((al_truthy(sp_p) && (!al_is_null(slot_m))), [&]() { return xa_be_x64_peep_al_get(off, slot_m); }, [&]() { return nullptr; });
  if ((!al_is_null(cached)) && (cached == r)) {
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else if (!al_is_null(cached)) {
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{1}, r, cached), r1),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else {
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(r, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(r, and_m, nullptr); });
    const auto sm0 = xa_be_x64_peep_al_xfer_slot_reg(
      r,
      copy_m,
      al_if((al_truthy(sp_p) && (!al_is_null(slot_m))), [&]() { return xa_be_x64_peep_al_del_slot_off(off, slot_m, nullptr); }, [&]() { return slot_m; })
    );
    const auto sm1 = al_if((al_truthy(sp_p) && (!(r == int64_t{5}))), [&]() { return al_cons(al_cons(off, r), sm0); }, [&]() { return sm0; });
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(r, const_m, nullptr); });
    const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      lf1,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// `(5 cc tgt)` jcc arm.
[[nodiscard]] AlVal xa_be_x64_peep_arm_5(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto cc = al_head(al_tail(ins));
  const auto tgt = al_nth(int64_t{2}, ins);
  const auto jtbl_fn_p = al_or(
    has_jtbl_p,
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_vec(back_m),
          [&]() -> AlVal {
            return al_and(
              (al_len(back_m) > int64_t{2}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto r0 = al_at_c<2>(back_m);
                  return ((!al_is_null(r0)) && (al_len(r0) > int64_t{0}));
                }();
              }
            );
          }
        ),
        [&]() -> AlVal {
          return (al_is_vec(back_m) && (al_len(back_m) > int64_t{4}) && (!al_is_null(al_at_c<4>(back_m))));
        }
      );
    }
  );
  const auto st_jcc = al_if(((!al_truthy(jtbl_fn_p)) && al_truthy(xa_be_x64_peep_local_lbl_p(tgt))), [&]() { return xa_be_x64_peep_static_jcc(cc, last_flags, const_m); }, [&]() { return nullptr; });
  if (al_eq(st_jcc, al_sym("not-taken"))) {
    const auto acc1 = xa_be_x64_peep_trim_dead_cmp(acc, r1, al_tail(ref_m));
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      copy_m,
      and_m,
      slot_m,
      const_m,
      al_if(al_eq(acc1, acc), [&]() { return last_flags; }, [&]() { return nullptr; }),
      back_m,
      edge_cm,
      acc1
    );
  } else if (al_eq(st_jcc, al_sym("taken"))) {
    if (al_truthy(xa_be_x64_peep_leading_lbl_p(r1, tgt))) {
      return xa_be_x64_peep_run_ex(
        r1,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        last_flags,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, const_m, back_m, edge_cm);
      return xa_be_x64_peep_run_ex(
        xa_be_x64_peep_skip_dead_to_lbl(r1),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        back_m,
        ecm1,
        al_cons(al_list(int64_t{7}, tgt), acc)
      );
    }
  } else {
    const auto r1s = al_if(al_truthy(has_jtbl_p), [&]() { return r1; }, [&]() { return xa_be_x64_peep_skip_unref_lbls(r1, ref_m); });
    if (al_truthy(xa_be_x64_peep_leading_lbl_p(r1, tgt))) {
      return xa_be_x64_peep_run_ex(
        r1,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        last_flags,
        back_m,
        edge_cm,
        acc
      );
    } else if (al_is_pair(r1s) &&
      (al_head(al_head(r1s)) == int64_t{7}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1s)))) &&
      al_truthy(xa_be_x64_peep_leading_lbl_p(al_tail(r1s), tgt))) {
      const auto bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m);
      const auto tk_km = al_head(bc);
      const auto fl_km = al_tail(bc);
      const auto tgt2 = al_nth(int64_t{1}, al_head(r1s));
      const auto inv = al_list(int64_t{5}, xa_be_x64_invert_cc(cc), tgt2);
      const auto drop_inv = xa_be_x64_peep_leading_lbl_p(al_tail(r1s), tgt2);
      const auto ecm1 = al_if(al_truthy(drop_inv), [&]() { return edge_cm; }, [&]() { return xa_be_x64_peep_record_edge_ex(tgt2, copy_m, slot_m, fl_km, back_m, edge_cm); });
      return xa_be_x64_peep_run_ex(
        al_tail(r1s),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        al_if(al_truthy(drop_inv), [&]() { return const_m; }, [&]() { return tk_km; }),
        last_flags,
        back_m,
        ecm1,
        al_if(al_truthy(drop_inv), [&]() { return acc; }, [&]() { return al_cons(inv, acc); })
      );
    } else {
      const auto bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m);
      const auto tk_km = al_head(bc);
      const auto fl_km = al_tail(bc);
      const auto ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, tk_km, back_m, edge_cm);
      return xa_be_x64_peep_run_ex(
        r1,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        fl_km,
        last_flags,
        back_m,
        ecm1,
        al_cons(ins, acc)
      );
    }
  }
}

/// `(14 d base disp)` lea-disp arm.
[[nodiscard]] AlVal xa_be_x64_peep_arm_14(auto ins, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto folded = [&]() -> AlVal {
    if (al_is_pair(r1)) {
      return al_or(
        xa_be_x64_peep_fold_lea_copy(ins, r1),
        [&]() -> AlVal {
          return xa_be_x64_peep_fold_lea_load(ins, al_head(r1));
        }
      );
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(folded)) {
    const auto r = al_nth(int64_t{1}, folded);
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(r, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(r, and_m, nullptr); });
    const auto fp_esc = ((al_head(folded) == int64_t{148}) &&
      ((al_nth(int64_t{2}, folded) == int64_t{5}) || (al_nth(int64_t{3}, folded) == int64_t{5})));
    const auto sm1 = al_if(al_truthy(fp_esc), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m); });
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(r, const_m, nullptr); });
    const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, r);
    return xa_be_x64_peep_run_ex(
      al_tail(r1),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      lf1,
      back_m,
      edge_cm,
      al_cons(folded, acc)
    );
  } else if (al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_head(al_tail(ins));
      const auto base = al_nth(int64_t{2}, ins);
      const auto ins1 = al_head(r1);
      return al_and(
        (!(d == int64_t{4})),
        [&]() -> AlVal {
          return al_and(
            (!(d == int64_t{5})),
            [&]() -> AlVal {
              return al_and(
                (!(base == int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    (!(base == int64_t{5})),
                    [&]() -> AlVal {
                      return al_and(
                        ((al_head(ins1) == int64_t{11}) || (al_head(ins1) == int64_t{12})),
                        [&]() -> AlVal {
                          return al_and(
                            (al_nth(int64_t{1}, ins1) == d),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto sum = (al_nth(int64_t{3}, ins) + al_if((al_head(ins1) == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins1); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins1)); }));
                                return al_and(
                                  xa_be_x64_i32_fits(sum),
                                  [&]() -> AlVal {
                                    return xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8});
                                  }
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
    }())) {
    const auto d = al_head(al_tail(ins));
    const auto base = al_nth(int64_t{2}, ins);
    const auto ins1 = al_head(r1);
    const auto sum = (al_nth(int64_t{3}, ins) + al_if((al_head(ins1) == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins1); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins1)); }));
    if ((sum == int64_t{0}) && (d == base)) {
      return xa_be_x64_peep_run_ex(
        al_tail(r1),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    } else if (sum == int64_t{0}) {
      const auto cm_post = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      return xa_be_x64_peep_run_ex(
        al_cons(al_list(int64_t{1}, d, base), al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm_post,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto cm_post = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      return xa_be_x64_peep_run_ex(
        al_cons(al_list(int64_t{14}, d, base, sum), al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        cm_post,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    }
  } else if (al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{23}) &&
    (al_nth(int64_t{1}, al_head(r1)) == al_head(al_tail(ins))) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_head(al_tail(ins));
      const auto base = al_nth(int64_t{2}, ins);
      const auto raw_r2 = al_nth(int64_t{2}, al_head(r1));
      const auto cm_d = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
      const auto r2 = xa_be_x64_peep_copy_root(raw_r2, cm_d, int64_t{4});
      return al_and(
        (!(d == int64_t{4})),
        [&]() -> AlVal {
          return al_and(
            (!(d == int64_t{5})),
            [&]() -> AlVal {
              return al_and(
                (!(base == int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    (!(base == int64_t{5})),
                    [&]() -> AlVal {
                      return al_and(
                        (!(raw_r2 == d)),
                        [&]() -> AlVal {
                          return al_and(
                            (!(r2 == d)),
                            [&]() -> AlVal {
                              return al_and(
                                (!(r2 == int64_t{4})),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(r2 == int64_t{5})),
                                    [&]() -> AlVal {
                                      return al_and(
                                        ((!((r2 & int64_t{7}) == int64_t{4})) || (!((base & int64_t{7}) == int64_t{4}))),
                                        [&]() -> AlVal {
                                          return xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8});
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
      );
    }())) {
    const auto d = al_head(al_tail(ins));
    const auto base = al_nth(int64_t{2}, ins);
    const auto cm_d = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto r2 = xa_be_x64_peep_copy_root(al_nth(int64_t{2}, al_head(r1)), cm_d, int64_t{4});
    const auto swp = ((r2 & int64_t{7}) == int64_t{4});
    const auto lb = al_if(al_truthy(swp), [&]() { return r2; }, [&]() { return base; });
    const auto li = al_if(al_truthy(swp), [&]() { return base; }, [&]() { return r2; });
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{148}, d, lb, li, int64_t{0}, al_nth(int64_t{3}, ins)), al_tail(r1)),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm_d,
      and_m,
      slot_m,
      const_m,
      nullptr,
      back_m,
      edge_cm,
      acc
    );
  } else {
    const auto d = al_head(al_tail(ins));
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = al_if(((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) < int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m); });
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    const auto lf1 = xa_be_x64_peep_flags_on_def(last_flags, d);
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      lf1,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
/// True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
// local
[[nodiscard]] AlVal xa_be_x64_pp_lead_lbl_p(auto xs, auto tgt) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{0}) && al_equal(al_nth(int64_t{1}, al_head(xs)), tgt)) {
    return true;
  } else if ((al_head(al_head(xs)) == int64_t{0}) ||
    (al_head(al_head(xs)) == int64_t{50}) ||
    (al_head(al_head(xs)) == int64_t{51}) ||
    (al_head(al_head(xs)) == int64_t{191})) {
    return xa_be_x64_pp_lead_lbl_p(al_tail(xs), tgt);
  } else {
    return nullptr;
  }
}

/// Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_ref_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto m1 = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        return al_put(m, al_nth(int64_t{2}, ins), true);
      } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{47})) {
        return al_put(m, al_nth(int64_t{1}, ins), true);
      } else if ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{180})) {
        return al_put(m, al_nth(int64_t{2}, ins), true);
      } else if (op == int64_t{17}) {
        return al_put(m, al_nth(int64_t{1}, ins), true);
      } else {
        return m;
      }
    }();
    return xa_be_x64_pp_ref_lbls(al_tail(xs), m1);
  }
}

/// Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
/// reference (15/16/17/180), or debug location anchor (50).
// local
[[nodiscard]] AlVal xa_be_x64_pp_has_indirect_lbl_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{47}) ||
      (op == int64_t{15}) ||
      (op == int64_t{16}) ||
      (op == int64_t{17}) ||
      (op == int64_t{180}) ||
      (op == int64_t{50}));
  }())) {
    return true;
  } else {
    return xa_be_x64_pp_has_indirect_lbl_p(al_tail(xs));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_skip_unref(auto xs, auto ref_m) {
  if (al_is_null(xs) || al_is_null(ref_m)) {
    return xs;
  } else if ((al_head(al_head(xs)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    (!(al_has(ref_m, al_nth(int64_t{1}, al_head(xs)))))) {
    return xa_be_x64_pp_skip_unref(al_tail(xs), ref_m);
  } else {
    return xs;
  }
}

/// R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
/// Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
/// copy, preserving exact IEEE-754 operand order and 128-bit exit states.
/// Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
/// `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
/// legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
/// Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
/// so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
/// and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
// local
[[nodiscard]] AlVal xa_be_x64_pp_lbl_pos(auto xs, int64_t i, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_pp_lbl_pos(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{0}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
          (!(al_has(m, al_nth(int64_t{1}, ins))))) {
          return al_put(m, al_nth(int64_t{1}, ins), i);
        } else {
          return m;
        }
      }()
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_bk_hdrs(auto xs, int64_t i, auto lpos_m, auto bm) {
  if (al_is_null(xs)) {
    return bm;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto tgt = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        return al_nth(int64_t{2}, ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        return al_nth(int64_t{1}, ins);
      } else {
        return nullptr;
      }
    }();
    const auto p = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(lpos_m, tgt); });
    return xa_be_x64_pp_bk_hdrs(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      lpos_m,
      al_if((al_is_int(p) && (p < i)), [&]() { return al_put(bm, tgt, true); }, [&]() { return bm; })
    );
  }
}

/// R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
/// Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
/// pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
// local
[[nodiscard]] bool xa_be_x64_sw_leaf_reg_ok_p(int64_t r, int64_t forbid_m) {
  return ((r >= int64_t{0}) &&
    (r <= int64_t{15}) &&
    ((al_shl(int64_t{1}, r) & forbid_m) == int64_t{0}));
}

/// Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1.
// local
[[nodiscard]] int64_t xa_be_x64_sw_leaf_ins_rw(auto ins, int64_t forbid_m) {
  const auto op = al_head(ins);
  if ((op == int64_t{3}) || (op == int64_t{39}) || (op == int64_t{136}) || (op == int64_t{144})) {
    const auto r1 = al_nth(int64_t{1}, ins);
    const auto r3 = al_nth(int64_t{3}, ins);
    if (xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m) && xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m)) {
      return (al_shl(int64_t{1}, r1) | al_shl(int64_t{1}, r3));
    } else {
      return int64_t{-1};
    }
  } else if ((op == int64_t{41}) ||
    (op == int64_t{43}) ||
    (op == int64_t{45}) ||
    (op == int64_t{188}) ||
    (op == int64_t{248})) {
    const auto r1 = al_nth(int64_t{1}, ins);
    const auto r2 = al_nth(int64_t{2}, ins);
    const auto r3 = al_nth(int64_t{3}, ins);
    if (xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m) &&
      xa_be_x64_sw_leaf_reg_ok_p(r2, forbid_m) &&
      xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m)) {
      return (al_shl(int64_t{1}, r1) | (al_shl(int64_t{1}, r2) | al_shl(int64_t{1}, r3)));
    } else {
      return int64_t{-1};
    }
  } else {
    const auto pi = xa_be_x64_sw_pure_info(ins, true);
    if ((!al_is_null(pi)) &&
      ((al_head(pi) & forbid_m) == int64_t{0}) &&
      ((al_tail(pi) & forbid_m) == int64_t{0})) {
      return (al_head(pi) | al_tail(pi));
    } else {
      return int64_t{-1};
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_leaf_blk(auto xs, int64_t rem, int64_t forbid_m, int64_t rwm, auto acc, auto succs) {
  const auto epi = xa_be_x64_sw_parse_epi(xs, int64_t{0});
  if ((!al_is_null(epi)) && (al_head(epi) == int64_t{21})) {
    return al_list(al_reverse(al_cons(sexp(int64_t{21}), acc)), succs, rem, rwm);
  } else if (al_is_null(xs) || (rem <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
        return al_list(
          al_reverse(al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, ins)), acc)),
          al_cons(al_nth(int64_t{1}, ins), succs),
          rem,
          rwm
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
        return al_list(
          al_reverse(al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, ins)), acc)),
          al_cons(al_nth(int64_t{1}, ins), succs),
          al_fx_sub(rem, int64_t{1}),
          rwm
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
        return xa_be_x64_sw_leaf_blk(
          al_tail(xs),
          al_fx_sub(rem, int64_t{1}),
          forbid_m,
          rwm,
          al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc),
          al_cons(al_nth(int64_t{2}, ins), succs)
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_sw_leaf_blk(
        al_tail(xs),
        al_fx_sub(rem, int64_t{1}),
        forbid_m,
        rwm,
        acc,
        succs
      );
    } else {
      const auto irw = xa_be_x64_sw_leaf_ins_rw(ins, forbid_m);
      if (irw >= int64_t{0}) {
        return xa_be_x64_sw_leaf_blk(
          al_tail(xs),
          al_fx_sub(rem, int64_t{1}),
          forbid_m,
          (rwm | irw),
          al_cons(ins, acc),
          succs
        );
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_leaf_wl(auto wl, auto tails, int64_t brem, int64_t irem, int64_t forbid_m, int64_t rwm, auto ord, auto bm) {
  if (al_is_null(wl)) {
    return al_list(al_sym("leaf-cfg"), al_reverse(ord), bm, rwm);
  } else if (al_has(bm, al_head(wl))) {
    return xa_be_x64_sw_leaf_wl(al_tail(wl), tails, brem, irem, forbid_m, rwm, ord, bm);
  } else if (brem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto lbl = al_head(wl);
    const auto tl = al_get(tails, lbl);
    if (al_is_null(tl)) {
      return nullptr;
    } else {
      const auto br = xa_be_x64_sw_leaf_blk(tl, irem, forbid_m, rwm, nullptr, nullptr);
      if (al_is_null(br)) {
        return nullptr;
      } else {
        return xa_be_x64_sw_leaf_wl(
          xa_rev_prepend(al_nth(int64_t{1}, br), al_tail(wl)),
          tails,
          al_fx_sub(brem, int64_t{1}),
          al_nth(int64_t{2}, br),
          forbid_m,
          al_nth(int64_t{3}, br),
          al_cons(lbl, ord),
          al_put(bm, lbl, al_nth(int64_t{0}, br))
        );
      }
    }
  }
}

/// Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only).
[[nodiscard]] AlVal xa_be_x64_sw_parse_leaf_cfg(auto root_lbl, auto tails, int64_t forbid_m, auto win64_p) {
  if (al_truthy(win64_p) || al_is_null(tails) || (!(al_has(tails, root_lbl)))) {
    return nullptr;
  } else {
    return xa_be_x64_sw_leaf_wl(
      al_list(root_lbl),
      tails,
      int64_t{48},
      int64_t{360},
      (int64_t{61496} | forbid_m),
      int64_t{0},
      nullptr,
      AlMap{}
    );
  }
}

/// Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`.
[[nodiscard]] AlVal xa_be_x64_sw_parse_leaf_cfg_ir(auto root_lbl, auto ir, int64_t forbid_m, auto win64_p) {
  return xa_be_x64_sw_parse_leaf_cfg(
    root_lbl,
    xa_be_x64_sw_local_tails(ir, AlMap{}),
    forbid_m,
    win64_p
  );
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_leaf_rmap(auto ord, auto cmod, auto m) {
  if (al_is_null(ord)) {
    return al_cons(m, cmod);
  } else {
    const auto lp = xa_cmod_label(".Lsw_", cmod);
    return xa_be_x64_sw_leaf_rmap(al_tail(ord), al_tail(lp), al_put(m, al_head(ord), al_head(lp)));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_leaf_rw_blk(auto xs, auto rm, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ni = [&]() -> AlVal {
      if ((op == int64_t{5}) && al_has(rm, al_nth(int64_t{2}, ins))) {
        return al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_get(rm, al_nth(int64_t{2}, ins)));
      } else if ((op == int64_t{7}) && al_has(rm, al_nth(int64_t{1}, ins))) {
        return al_list(int64_t{7}, al_get(rm, al_nth(int64_t{1}, ins)));
      } else {
        return ins;
      }
    }();
    return xa_be_x64_sw_leaf_rw_blk(al_tail(xs), rm, al_cons(ni, acc));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_sw_leaf_emit_loop(auto ord, auto bm, auto rm, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto lbl = al_head(ord);
    const auto nlbl = al_get(rm, lbl);
    return xa_be_x64_sw_leaf_emit_loop(
      al_tail(ord),
      bm,
      rm,
      xa_be_x64_sw_leaf_rw_blk(al_get(bm, lbl), rm, al_cons(al_list(int64_t{0}, nlbl), acc))
    );
  }
}

[[nodiscard]] AlVal xa_be_x64_sw_emit_leaf_cfg(auto spec, auto slbl, auto cmod, auto stubs_acc) {
  const auto ord = al_nth(int64_t{1}, spec);
  const auto bm = al_nth(int64_t{2}, spec);
  const auto rr = xa_be_x64_sw_leaf_rmap(al_tail(ord), cmod, al_put(AlMap{}, al_head(ord), slbl));
  return al_cons(xa_be_x64_sw_leaf_emit_loop(ord, bm, al_head(rr), stubs_acc), al_tail(rr));
}

/// Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
/// `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
/// sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
// local
[[nodiscard]] AlVal xa_be_x64_pp_st32_disps(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    return xa_be_x64_pp_st32_disps(
      al_tail(xs),
      [&]() -> AlVal {
        if (op == int64_t{136}) {
          return al_put(m, al_nth(int64_t{2}, ins), true);
        } else if (op == int64_t{43}) {
          return al_put(m, xa_idx_disp(ins), true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
/// when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
/// `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_movsxd_rm32(auto ins, auto r1, auto lt_m, auto st32_m, auto no_mv_ret_p) {
  if ((!al_is_pair(r1)) ||
    (al_nth(int64_t{2}, ins) == int64_t{5}) ||
    ((!al_is_null(st32_m)) && al_has(st32_m, al_nth(int64_t{3}, ins)))) {
    return nullptr;
  } else {
    const auto nx = al_head(r1);
    const auto t0 = al_nth(int64_t{1}, ins);
    if ((al_head(nx) == int64_t{145}) &&
      (al_nth(int64_t{1}, nx) == int64_t{32}) &&
      (al_nth(int64_t{3}, nx) == t0) &&
      (!(t0 == int64_t{4})) &&
      (!(t0 == int64_t{5})) &&
      (!(al_nth(int64_t{2}, nx) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, nx) == int64_t{5})) &&
      ((al_nth(int64_t{2}, nx) == t0) ||
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, al_tail(r1), lt_m, no_mv_ret_p, int64_t{96})))) {
      return al_cons(al_list(
        al_list(
          int64_t{261},
          al_nth(int64_t{2}, nx),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        )
      ), al_tail(r1));
    } else {
      return nullptr;
    }
  }
}

/// Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`).
// local
[[nodiscard]] int64_t xa_be_x64_pp_bt_lowmask(int64_t v, int64_t m, int64_t k, int64_t c, int64_t acc) {
  if (v > m) {
    return acc;
  } else {
    return xa_be_x64_pp_bt_lowmask(
      al_fx_add(v, int64_t{1}),
      m,
      k,
      c,
      al_if(((v ^ k) < c), [&]() { return (acc | al_shl(int64_t{1}, v)); }, [&]() { return acc; })
    );
  }
}

/// Rule (28) helper: collapse small-modulus bitset membership test
///   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
///   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
///   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
///   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_bt_mask(auto ins, auto r1, auto lt_m, auto no_mv_ret_p) {
  const auto t0 = al_nth(int64_t{1}, ins);
  const auto s0 = al_nth(int64_t{2}, ins);
  if ((t0 == s0) ||
    (t0 == int64_t{4}) ||
    (t0 == int64_t{5}) ||
    (s0 == int64_t{4}) ||
    (s0 == int64_t{5}) ||
    (!al_is_pair(r1))) {
    return nullptr;
  } else {
    const auto i1 = al_head(r1);
    const auto r2 = al_tail(r1);
    if (!((al_head(i1) == int64_t{31}) &&
      (al_nth(int64_t{1}, i1) == t0) &&
      (al_equal(al_nth(int64_t{2}, i1), int64_t{7}) ||
        al_equal(al_nth(int64_t{2}, i1), int64_t{15})) &&
      al_is_pair(r2))) {
      return nullptr;
    } else {
      const auto m = al_nth(int64_t{2}, i1);
      const auto has_x = ((al_head(al_head(r2)) == int64_t{33}) &&
        (al_nth(int64_t{1}, al_head(r2)) == t0) &&
        al_is_int(al_nth(int64_t{2}, al_head(r2))) &&
        (al_nth(int64_t{2}, al_head(r2)) >= int64_t{0}) &&
        (al_nth(int64_t{2}, al_head(r2)) <= m));
      const auto k = al_if(al_truthy(has_x), [&]() { return al_nth(int64_t{2}, al_head(r2)); }, [&]() { return int64_t{0}; });
      const auto r3 = al_if(al_truthy(has_x), [&]() { return al_tail(r2); }, [&]() { return r2; });
      if (!(al_is_pair(r3) && al_is_pair(al_tail(r3)))) {
        return nullptr;
      } else {
        const auto ci = al_head(r3);
        const auto ji = al_head(al_tail(r3));
        const auto rest = al_tail(al_tail(r3));
        if (!((al_head(ci) == int64_t{10}) &&
          (al_nth(int64_t{1}, ci) == t0) &&
          al_is_int(al_nth(int64_t{2}, ci)) &&
          (al_nth(int64_t{2}, ci) >= int64_t{1}) &&
          (al_nth(int64_t{2}, ci) <= m) &&
          ((al_head(ji) == int64_t{5}) || (al_head(ji) == int64_t{6})) &&
          (al_equal(al_nth(int64_t{1}, ji), "b") || al_equal(al_nth(int64_t{1}, ji), "ae")) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ji))))) {
          return nullptr;
        } else {
          const auto tgt = al_nth(int64_t{2}, ji);
          const auto tl = al_get(lt_m, tgt);
          const auto cc = al_nth(int64_t{1}, ji);
          const auto ml = xa_be_x64_pp_bt_lowmask(int64_t{0}, m, k, al_nth(int64_t{2}, ci), int64_t{0});
          const auto full = ((m == int64_t{7}) ? int64_t{255} : int64_t{65535});
          const auto lim = ((m == int64_t{7}) ? int64_t{16} : int64_t{4096});
          const auto mul = ((m == int64_t{7}) ? int64_t{72340172838076673LL} : int64_t{281479271743489LL});
          const auto inv = (ml ^ full);
          const auto use_inv = ((ml >= lim) && (inv < lim));
          const auto fits = al_or((ml < lim), [&]() -> AlVal { return use_inv; });
          if (al_truthy(fits) &&
            (!al_is_null(tl)) &&
            al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, int64_t{16})) &&
            al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16})) &&
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, rest, lt_m, no_mv_ret_p, int64_t{64})) &&
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, tl, lt_m, no_mv_ret_p, int64_t{64}))) {
            const auto mask64 = al_fx_mul(al_if(al_truthy(use_inv), [&]() { return inv; }, [&]() { return ml; }), mul);
            const auto ncc = al_if(al_truthy(use_inv), [&]() { return xa_be_x64_invert_cc(cc); }, [&]() { return cc; });
            return al_cons(al_list(
              al_list(int64_t{5}, ncc, tgt),
              al_list(int64_t{263}, t0, s0),
              al_list(int64_t{4}, t0, mask64)
            ), rest);
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
/// after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_mov_st_cmp(auto ins, auto r1, auto lt_m, auto no_mv_ret_p) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  if ((r == s) ||
    (r == int64_t{4}) ||
    (r == int64_t{5}) ||
    (s == int64_t{4}) ||
    (s == int64_t{5}) ||
    (!al_is_pair(r1))) {
    return nullptr;
  } else {
    const auto i1 = al_head(r1);
    const auto op1 = al_head(i1);
    if ((((op1 == int64_t{10}) && (al_nth(int64_t{1}, i1) == r)) ||
        (((op1 == int64_t{22}) || (op1 == int64_t{28})) &&
          ((al_nth(int64_t{1}, i1) == r) || (al_nth(int64_t{2}, i1) == r)))) &&
      al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, al_tail(r1), lt_m, no_mv_ret_p, int64_t{64}))) {
      const auto nci = [&]() -> AlVal {
        if (op1 == int64_t{10}) {
          return al_list(int64_t{10}, s, al_nth(int64_t{2}, i1));
        } else {
          return al_list(
            op1,
            al_if((al_nth(int64_t{1}, i1) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, i1); }),
            al_if((al_nth(int64_t{2}, i1) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, i1); })
          );
        }
      }();
      return al_cons(al_list(nci), al_tail(r1));
    } else if (!al_is_pair(al_tail(r1))) {
      return nullptr;
    } else {
      const auto st = i1;
      const auto sop = op1;
      const auto ci = al_head(al_tail(r1));
      const auto cop = al_head(ci);
      const auto rest = al_tail(al_tail(r1));
      if ((((sop == int64_t{43}) &&
            (!(al_nth(int64_t{1}, st) == r)) &&
            (!(al_nth(int64_t{2}, st) == r)) &&
            (!(al_nth(int64_t{3}, st) == r))) ||
          ((sop == int64_t{136}) &&
            (!(al_nth(int64_t{1}, st) == r)) &&
            (!(al_nth(int64_t{3}, st) == r)))) &&
        (((cop == int64_t{10}) && (al_nth(int64_t{1}, ci) == r)) ||
          (((cop == int64_t{22}) || (cop == int64_t{28})) &&
            ((al_nth(int64_t{1}, ci) == r) || (al_nth(int64_t{2}, ci) == r)))) &&
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, rest, lt_m, no_mv_ret_p, int64_t{64}))) {
        const auto nci = [&]() -> AlVal {
          if (cop == int64_t{10}) {
            return al_list(int64_t{10}, s, al_nth(int64_t{2}, ci));
          } else {
            return al_list(
              cop,
              al_if((al_nth(int64_t{1}, ci) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, ci); }),
              al_if((al_nth(int64_t{2}, ci) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, ci); })
            );
          }
        }();
        return al_cons(al_list(nci, st), rest);
      } else {
        return nullptr;
      }
    }
  }
}

/// Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
/// `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
/// eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_st32_fwd(auto ins, int64_t op, auto r1, auto lt_m, auto no_mv_ret_p) {
  if (!al_is_pair(r1)) {
    return nullptr;
  } else {
    const auto nx = al_head(r1);
    const auto nop = al_head(nx);
    if ((op == int64_t{43}) &&
      ((nop == int64_t{42}) || (nop == int64_t{120})) &&
      (al_nth(int64_t{2}, nx) == al_nth(int64_t{1}, ins)) &&
      (al_nth(int64_t{3}, nx) == al_nth(int64_t{2}, ins)) &&
      al_equal(xa_idx_disp(nx), xa_idx_disp(ins)) &&
      (!(al_nth(int64_t{1}, nx) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, nx) == int64_t{5}))) {
      const auto fwd = [&]() -> AlVal {
        if ((nop == int64_t{42}) ||
          al_truthy(xa_be_x64_pp_hi32_dead_wl(
            al_nth(int64_t{1}, nx),
            al_tail(r1),
            nullptr,
            AlMap{},
            lt_m,
            no_mv_ret_p,
            int64_t{128}
          ))) {
          return al_list(int64_t{56}, al_nth(int64_t{1}, nx), al_nth(int64_t{3}, ins));
        } else {
          return al_list(int64_t{145}, int64_t{32}, al_nth(int64_t{1}, nx), al_nth(int64_t{3}, ins));
        }
      }();
      return al_cons(al_list(fwd, ins), al_tail(r1));
    } else if ((op == int64_t{136}) &&
      ((nop == int64_t{135}) || (nop == int64_t{261})) &&
      (al_nth(int64_t{2}, nx) == al_nth(int64_t{1}, ins)) &&
      al_equal(al_nth(int64_t{3}, nx), al_nth(int64_t{2}, ins)) &&
      (!(al_nth(int64_t{1}, nx) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, nx) == int64_t{5}))) {
      const auto fwd = [&]() -> AlVal {
        if ((nop == int64_t{135}) ||
          al_truthy(xa_be_x64_pp_hi32_dead_wl(
            al_nth(int64_t{1}, nx),
            al_tail(r1),
            nullptr,
            AlMap{},
            lt_m,
            no_mv_ret_p,
            int64_t{128}
          ))) {
          return al_list(int64_t{56}, al_nth(int64_t{1}, nx), al_nth(int64_t{3}, ins));
        } else {
          return al_list(int64_t{145}, int64_t{32}, al_nth(int64_t{1}, nx), al_nth(int64_t{3}, ins));
        }
      }();
      return al_cons(al_list(fwd, ins), al_tail(r1));
    } else {
      return nullptr;
    }
  }
}

/// Rules (25), (26), (27), (28), (29), & (30) helper:
///   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
///   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
///   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
///        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
///   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_r25_26(auto ins, int64_t op, auto r1, auto lt_m, auto lpos_m, int64_t cur_i, auto no_mv_ret_p) {
  if ((op == int64_t{43}) || (op == int64_t{136})) {
    return xa_be_x64_pp_try_st32_fwd(ins, op, r1, lt_m, no_mv_ret_p);
  } else if ((op == int64_t{1}) && al_is_pair(r1) && (al_head(al_head(r1)) == int64_t{31})) {
    return xa_be_x64_pp_try_bt_mask(ins, r1, lt_m, no_mv_ret_p);
  } else if ((op == int64_t{1}) &&
    al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_head(al_head(r1));
      return ((o1 == int64_t{10}) ||
        (o1 == int64_t{22}) ||
        (o1 == int64_t{28}) ||
        (o1 == int64_t{43}) ||
        (o1 == int64_t{136}));
    }())) {
    return xa_be_x64_pp_try_mov_st_cmp(ins, r1, lt_m, no_mv_ret_p);
  } else if ((op == int64_t{4}) &&
    (al_equal(al_nth(int64_t{2}, ins), int64_t{0}) ||
      al_equal(al_nth(int64_t{2}, ins), int64_t{1})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
    al_is_pair(r1) &&
    al_is_pair(al_tail(r1)) &&
    al_is_pair(al_tail(al_tail(r1))) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_nth(int64_t{1}, ins);
      const auto k1 = al_nth(int64_t{2}, ins);
      const auto ci = al_nth(int64_t{0}, r1);
      const auto cop = al_head(ci);
      const auto ti = al_nth(int64_t{1}, r1);
      const auto mi = al_nth(int64_t{2}, r1);
      return al_and(
        ((cop == int64_t{10}) || (cop == int64_t{22}) || (cop == int64_t{28})),
        [&]() -> AlVal {
          return al_and(
            (!(al_nth(int64_t{1}, ci) == d)),
            [&]() -> AlVal {
              return al_and(
                ((cop == int64_t{10}) || (!(al_nth(int64_t{2}, ci) == d))),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(ti) == int64_t{4}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_nth(int64_t{1}, ti) == d)),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_nth(int64_t{1}, ti) == int64_t{4})),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_nth(int64_t{1}, ti) == int64_t{5})),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{2}, ti), ((k1 == int64_t{0}) ? int64_t{1} : int64_t{0})),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_head(mi) == int64_t{76}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (al_nth(int64_t{2}, mi) == d),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (al_nth(int64_t{3}, mi) == al_nth(int64_t{1}, ti)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, mi)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_pp_r2_flags_dead_p(al_tail(al_tail(al_tail(r1))), int64_t{16}),
                                                        [&]() -> AlVal {
                                                          return xa_be_x64_pp_r2_dead_sr_p(
                                                            al_nth(int64_t{1}, ti),
                                                            al_tail(al_tail(al_tail(r1))),
                                                            lt_m,
                                                            no_mv_ret_p,
                                                            int64_t{64}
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
    }())) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto k1 = al_nth(int64_t{2}, ins);
    const auto ci = al_nth(int64_t{0}, r1);
    const auto cc = al_nth(int64_t{1}, al_nth(int64_t{2}, r1));
    const auto ncc = al_if((k1 == int64_t{0}), [&]() { return cc; }, [&]() { return xa_be_x64_invert_cc(cc); });
    return al_cons(al_list(al_list(int64_t{141}, d), al_list(int64_t{140}, ncc, d), ci), al_tail(al_tail(al_tail(r1))));
  } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), sexp(int64_t{51})) &&
    al_is_pair(al_tail(r1)) &&
    (al_head(al_head(al_tail(r1))) == int64_t{0})) {
    return al_cons(al_list(ins), al_tail(r1));
  } else if ((op == int64_t{22}) &&
    (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) &&
    al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto nx = al_head(r1);
      return al_and(
        ((al_head(nx) == int64_t{5}) || (al_head(nx) == int64_t{6})),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, nx)),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_pp_r2_flags_dead_p(al_tail(r1), int64_t{16}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto tl = al_get(lt_m, al_nth(int64_t{2}, nx));
                    return al_and(
                      (!al_is_null(tl)),
                      [&]() -> AlVal {
                        return xa_be_x64_pp_r2_flags_dead_p(tl, int64_t{16});
                      }
                    );
                  }();
                }
              );
            }
          );
        }
      );
    }())) {
    const auto cc = al_nth(int64_t{1}, al_head(r1));
    const auto tgt = al_nth(int64_t{2}, al_head(r1));
    if (al_equal(cc, "ne") ||
      al_equal(cc, "l") ||
      al_equal(cc, "g") ||
      al_equal(cc, "b") ||
      al_equal(cc, "a")) {
      return al_cons(nullptr, al_tail(r1));
    } else if (al_equal(cc, "e") ||
      al_equal(cc, "le") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ae")) {
      return al_cons(al_list(al_list(int64_t{7}, tgt)), al_tail(r1));
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(lpos_m)) &&
    ((op == int64_t{5}) || (op == int64_t{6})) &&
    al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
    al_is_pair(r1) &&
    ((al_head(al_head(r1)) == int64_t{7}) || (al_head(al_head(r1)) == int64_t{8})) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1)))) &&
    al_truthy([&]() -> AlVal {
      const auto pm = al_head(lpos_m);
      const auto bm = al_tail(lpos_m);
      const auto p_out = al_get(pm, al_nth(int64_t{2}, ins));
      const auto p_bk = al_get(pm, al_nth(int64_t{1}, al_head(r1)));
      return al_and(
        al_is_int(p_out),
        [&]() -> AlVal {
          return al_and(
            al_is_int(p_bk),
            [&]() -> AlVal {
              return al_and(
                (p_bk < cur_i),
                [&]() -> AlVal {
                  return al_or(
                    (p_out > cur_i),
                    [&]() -> AlVal {
                      return al_or(
                        (p_out < p_bk),
                        [&]() -> AlVal {
                          return al_or(
                            (!(al_has(bm, al_nth(int64_t{2}, ins)))),
                            [&]() -> AlVal {
                              return al_and(
                                (p_bk < p_out),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto ot = al_get(lt_m, al_nth(int64_t{2}, ins));
                                    return al_and(
                                      al_is_pair(ot),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_pair(al_tail(ot)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              ((al_head(al_head(al_tail(ot))) == int64_t{7}) ||
                                                (al_head(al_head(al_tail(ot))) == int64_t{8})),
                                              [&]() -> AlVal {
                                                return [&]() -> AlVal {
                                                  const auto po2 = al_get(pm, al_nth(int64_t{1}, al_head(al_tail(ot))));
                                                  return (al_is_int(po2) && (po2 < p_bk));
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
    }())) {
    return al_cons(al_list(
      al_list(int64_t{7}, al_nth(int64_t{2}, ins)),
      al_list(
        int64_t{5},
        xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)),
        al_nth(int64_t{1}, al_head(r1))
      )
    ), al_tail(r1));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_try_r2_ex3(auto ins, auto r1, auto lt_m, auto ref_m, auto st32_m, auto lpos_m, int64_t cur_i, auto no_mv_ret_p) {
  const auto op = al_head(ins);
  const auto m25 = xa_be_x64_pp_try_r25_26(ins, op, r1, lt_m, lpos_m, cur_i, no_mv_ret_p);
  if (!al_is_null(m25)) {
    return m25;
  } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
    al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
    al_truthy([&]() -> AlVal {
      const auto r1s = xa_be_x64_pp_skip_unref(r1, ref_m);
      return al_and(
        al_is_pair(r1s),
        [&]() -> AlVal {
          return al_and(
            ((al_head(al_head(r1s)) == int64_t{7}) || (al_head(al_head(r1s)) == int64_t{8})),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1s))),
                [&]() -> AlVal {
                  return xa_be_x64_pp_lead_lbl_p(al_tail(r1s), al_nth(int64_t{2}, ins));
                }
              );
            }
          );
        }
      );
    }())) {
    const auto r1s = xa_be_x64_pp_skip_unref(r1, ref_m);
    return al_cons(al_list(
      al_list(
        int64_t{5},
        xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)),
        al_nth(int64_t{1}, al_head(r1s))
      )
    ), al_tail(r1s));
  } else if ((op == int64_t{94}) &&
    al_is_pair(r1) &&
    ((al_head(al_head(r1)) == int64_t{90}) || (al_head(al_head(r1)) == int64_t{262})) &&
    (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins))) {
    return al_cons(al_list(
      [&]() -> AlVal {
        if (al_head(al_head(r1)) == int64_t{262}) {
          return al_list(
            int64_t{262},
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, al_head(r1))
          );
        } else {
          return al_list(int64_t{90}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
        }
      }()
    ), al_tail(r1));
  } else if ((op == int64_t{152}) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    al_is_pair(r1) &&
    ((al_head(al_head(r1)) == int64_t{90}) || (al_head(al_head(r1)) == int64_t{262})) &&
    (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    al_truthy(xa_be_x64_pp_xmm_hi_dead_m(
      al_shl(int64_t{1}, al_nth(int64_t{1}, ins)),
      al_tail(r1),
      int64_t{32}
    ))) {
    return al_cons(al_list(
      [&]() -> AlVal {
        if (al_head(al_head(r1)) == int64_t{262}) {
          return al_list(
            int64_t{262},
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, al_head(r1))
          );
        } else {
          return al_list(int64_t{90}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
        }
      }()
    ), al_tail(r1));
  } else if (((op == int64_t{97}) || (op == int64_t{95})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{15})) &&
    (!((al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) >= int64_t{16}))) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{152}) &&
    (al_nth(int64_t{1}, al_head(r1)) == int64_t{15}) &&
    (al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    al_is_pair(al_tail(r1)) &&
    (al_head(al_head(al_tail(r1))) == int64_t{152}) &&
    (al_nth(int64_t{1}, al_head(al_tail(r1))) == al_nth(int64_t{1}, ins)) &&
    (!(al_nth(int64_t{2}, al_head(al_tail(r1))) == int64_t{15})) &&
    (!(al_nth(int64_t{2}, al_head(al_tail(r1))) == al_nth(int64_t{1}, ins))) &&
    al_is_pair(al_tail(al_tail(r1))) &&
    (al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, al_head(al_tail(al_tail(r1)))) == int64_t{15}) &&
    al_truthy([&]() -> AlVal {
      const auto xo = al_head(al_head(al_tail(al_tail(r1))));
      if (op == int64_t{97}) {
        return ((xo == int64_t{86}) ||
          (xo == int64_t{87}) ||
          (xo == int64_t{88}) ||
          (xo == int64_t{89}) ||
          (xo == int64_t{99}) ||
          (xo == int64_t{100}) ||
          (xo == int64_t{194}) ||
          (xo == int64_t{208}));
      } else {
        return ((xo == int64_t{86}) || (xo == int64_t{87}) || (xo == int64_t{88}) || (xo == int64_t{89}));
      }
    }())) {
    return al_cons(al_list(al_list(op, int64_t{15}, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins))), al_tail(r1));
  } else if ((op == int64_t{152}) &&
    (al_nth(int64_t{1}, ins) == int64_t{15}) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{15})) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), sexp(int64_t{101}, int64_t{15}, int64_t{15})) &&
    (!(al_is_null(xa_be_x64_pp_drop_dup_x15(al_nth(int64_t{2}, ins), al_tail(r1), int64_t{6}, nullptr))))) {
    const auto m = xa_be_x64_pp_drop_dup_x15(al_nth(int64_t{2}, ins), al_tail(r1), int64_t{6}, nullptr);
    return al_cons(xa_append_fast(al_head(m), al_list(sexp(int64_t{101}, int64_t{15}, int64_t{15}), ins)), al_tail(m));
  } else if ((op == int64_t{152}) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{15})) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{15})) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{101}) &&
    (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    al_is_pair(al_tail(r1)) &&
    (al_head(al_head(al_tail(r1))) == int64_t{152}) &&
    (al_nth(int64_t{1}, al_head(al_tail(r1))) == int64_t{15}) &&
    (al_nth(int64_t{2}, al_head(al_tail(r1))) == al_nth(int64_t{1}, ins)) &&
    al_is_pair(al_tail(al_tail(r1))) &&
    (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{152}) &&
    (al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))) == al_nth(int64_t{1}, ins)) &&
    (!(al_nth(int64_t{2}, al_head(al_tail(al_tail(r1)))) == int64_t{15})) &&
    (!(al_nth(int64_t{2}, al_head(al_tail(al_tail(r1)))) == al_nth(int64_t{1}, ins))) &&
    al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
    (al_head(al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{100}) &&
    (al_nth(int64_t{1}, al_head(al_tail(al_tail(al_tail(r1))))) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{15})) {
    return al_cons(al_list(
      sexp(int64_t{101}, int64_t{15}, int64_t{15}),
      al_list(int64_t{152}, int64_t{15}, al_nth(int64_t{2}, ins))
    ), al_tail(al_tail(r1)));
  } else if ((op == int64_t{145}) &&
    (al_nth(int64_t{1}, ins) == int64_t{32}) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), al_list(int64_t{145}, int64_t{32}, al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins)))) {
    return al_cons(al_list(ins), al_tail(r1));
  } else if (((op == int64_t{120}) || ((op == int64_t{145}) && (al_nth(int64_t{1}, ins) == int64_t{32}))) &&
    al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_if((op == int64_t{120}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
      return (((al_head(al_head(r1)) == int64_t{145}) &&
          (al_nth(int64_t{1}, al_head(r1)) == int64_t{32}) &&
          (al_nth(int64_t{3}, al_head(r1)) == d)) ||
        (((al_head(al_head(r1)) == int64_t{3}) || (al_head(al_head(r1)) == int64_t{136})) &&
          al_is_pair(al_tail(r1)) &&
          (al_head(al_head(al_tail(r1))) == int64_t{145}) &&
          (al_nth(int64_t{1}, al_head(al_tail(r1))) == int64_t{32}) &&
          (al_nth(int64_t{3}, al_head(al_tail(r1))) == d)));
    }())) {
    const auto d = al_if((op == int64_t{120}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
    if (al_head(al_head(r1)) == int64_t{145}) {
      return xa_be_x64_pp_try_fold_sext32_after(ins, al_head(r1), al_tail(r1), lt_m, no_mv_ret_p);
    } else {
      const auto st = al_head(r1);
      const auto nx = al_head(al_tail(r1));
      const auto d2 = al_nth(int64_t{2}, nx);
      const auto r3 = al_tail(al_tail(r1));
      if (d2 == d) {
        return al_cons(al_list(st, ins), r3);
      } else {
        return al_cons(al_list(al_list(int64_t{1}, d2, d), st, ins), r3);
      }
    }
  } else if ((op == int64_t{135}) &&
    (!((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) >= int64_t{16}))) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), al_list(int64_t{145}, int64_t{32}, al_nth(int64_t{1}, ins), al_nth(int64_t{1}, ins))) &&
    al_is_pair(al_tail(r1))) {
    return al_or(
      xa_be_x64_pp_try_drop_sext32(ins, al_tail(r1), lt_m, no_mv_ret_p),
      [&]() -> AlVal {
        return xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p);
      }
    );
  } else if ((op == int64_t{1}) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), al_list(int64_t{61}, al_nth(int64_t{1}, ins))) &&
    al_is_pair(al_tail(r1)) &&
    al_equal(al_head(al_tail(r1)), al_list(int64_t{28}, al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins))) &&
    al_is_pair(al_tail(al_tail(r1))) &&
    (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{140}) &&
    (al_equal(al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))), "s") ||
      al_equal(al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))), "l")) &&
    al_truthy([&]() -> AlVal {
      const auto neg = al_nth(int64_t{1}, ins);
      const auto x = al_nth(int64_t{2}, ins);
      const auto c = al_nth(int64_t{2}, al_head(al_tail(al_tail(r1))));
      const auto r4 = al_tail(al_tail(al_tail(r1)));
      return al_and(
        (!(c == x)),
        [&]() -> AlVal {
          return al_and(
            (!(c == neg)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(r4),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(r4), al_list(int64_t{141}, c)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(r4)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_head(al_tail(r4)), al_list(int64_t{28}, c, c)),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_tail(al_tail(r4))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_head(al_head(al_tail(al_tail(r4)))) == int64_t{1}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_nth(int64_t{2}, al_head(al_tail(al_tail(r4)))) == x),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto dst = al_nth(int64_t{1}, al_head(al_tail(al_tail(r4))));
                                            const auto r7 = al_tail(al_tail(al_tail(r4)));
                                            return al_and(
                                              (!(dst == x)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (!(dst == neg)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (!(dst == c)),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_is_pair(r7),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_equal(al_head(r7), al_list(int64_t{76}, "ne", dst, neg)),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  xa_be_x64_pp_r2_flags_dead_p(al_tail(r7), int64_t{16}),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      xa_be_x64_pp_r2_dead_p(c, al_tail(r7), lt_m, int64_t{40}),
                                                                      [&]() -> AlVal {
                                                                        return xa_be_x64_pp_r2_dead_p(neg, al_tail(r7), lt_m, int64_t{40});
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
      );
    }())) {
    const auto x = al_nth(int64_t{2}, ins);
    const auto r4 = al_tail(al_tail(al_tail(r1)));
    const auto dst = al_nth(int64_t{1}, al_head(al_tail(al_tail(r4))));
    const auto r8 = al_tail(al_tail(al_tail(al_tail(r4))));
    return al_cons(al_list(
      al_list(int64_t{76}, "s", dst, x),
      al_list(int64_t{61}, dst),
      al_list(int64_t{1}, dst, x)
    ), r8);
  } else if ((op == int64_t{14}) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
    (al_nth(int64_t{3}, ins) >= int64_t{-268435456}) &&
    (al_nth(int64_t{3}, ins) <= int64_t{268435455})) {
    return xa_be_x64_pp_try_lea_sib(ins, r1);
  } else if ((op == int64_t{1}) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto nx = al_head(r1);
      const auto nop = al_head(al_head(r1));
      const auto d = al_nth(int64_t{1}, ins);
      return al_and(
        (((nop == int64_t{22}) && ((al_nth(int64_t{1}, nx) == d) || (al_nth(int64_t{2}, nx) == d))) ||
          ((nop == int64_t{10}) && (al_nth(int64_t{1}, nx) == d))),
        [&]() -> AlVal {
          return xa_be_x64_pp_r2_dead_sr_p(d, al_tail(r1), lt_m, no_mv_ret_p, int64_t{96});
        }
      );
    }())) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    const auto nx = al_head(r1);
    const auto nop = al_head(nx);
    if (nop == int64_t{10}) {
      return al_cons(al_list(al_list(int64_t{10}, s, al_nth(int64_t{2}, nx))), al_tail(r1));
    } else {
      return al_cons(al_list(
        al_list(
          int64_t{22},
          al_if((al_nth(int64_t{1}, nx) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, nx); }),
          al_if((al_nth(int64_t{2}, nx) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, nx); })
        )
      ), al_tail(r1));
    }
  } else if ((op == int64_t{120}) &&
    al_truthy(xa_be_x64_pp_hi32_dead_wl(
      al_nth(int64_t{1}, ins),
      r1,
      nullptr,
      AlMap{},
      lt_m,
      no_mv_ret_p,
      int64_t{128}
    ))) {
    return al_cons(al_list(
      al_list(
        int64_t{42},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        xa_idx_disp(ins)
      )
    ), r1);
  } else if ((op == int64_t{145}) &&
    (al_nth(int64_t{1}, ins) == int64_t{32}) &&
    al_is_pair(r1) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_nth(int64_t{2}, ins);
      const auto s = al_nth(int64_t{3}, ins);
      const auto st = al_head(r1);
      const auto sop = al_head(st);
      return al_and(
        (!(d == int64_t{4})),
        [&]() -> AlVal {
          return al_and(
            (!(d == int64_t{5})),
            [&]() -> AlVal {
              return al_and(
                (!(s == int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    (!(s == int64_t{5})),
                    [&]() -> AlVal {
                      return al_and(
                        (((sop == int64_t{43}) &&
                            (al_nth(int64_t{3}, st) == d) &&
                            (!(al_nth(int64_t{1}, st) == d)) &&
                            (!(al_nth(int64_t{2}, st) == d))) ||
                          ((sop == int64_t{136}) && (al_nth(int64_t{3}, st) == d) && (!(al_nth(int64_t{1}, st) == d)))),
                        [&]() -> AlVal {
                          return xa_be_x64_pp_r2_dead_sr_p(d, al_tail(r1), lt_m, no_mv_ret_p, int64_t{96});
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
    }())) {
    const auto s = al_nth(int64_t{3}, ins);
    const auto st = al_head(r1);
    const auto sop = al_head(st);
    return al_cons(al_list(al_if((sop == int64_t{43}), [&]() { return al_list(int64_t{43}, al_nth(int64_t{1}, st), al_nth(int64_t{2}, st), s, xa_idx_disp(st)); }, [&]() { return al_list(int64_t{136}, al_nth(int64_t{1}, st), al_nth(int64_t{2}, st), s); })), al_tail(r1));
  } else if ((op == int64_t{135}) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{145}) &&
    (al_nth(int64_t{1}, al_head(r1)) == int64_t{32})) {
    return xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p);
  } else if ((op == int64_t{1}) && (!(al_is_null(xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p))))) {
    return xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p);
  } else if ((op == int64_t{140}) &&
    al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
    al_is_pair(r1) &&
    al_equal(al_head(r1), al_list(int64_t{141}, al_nth(int64_t{2}, ins))) &&
    al_is_pair(al_tail(r1)) &&
    al_equal(al_head(al_tail(r1)), al_list(int64_t{28}, al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins)))) {
    return xa_be_x64_pp_try_setcc_cmov(
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_tail(al_tail(r1)),
      lt_m,
      no_mv_ret_p
    );
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_try_r2_ex2(auto ins, auto r1, auto lt_m, auto ref_m, auto st32_m, auto no_mv_ret_p) {
  return xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, nullptr, int64_t{0}, no_mv_ret_p);
}

[[nodiscard]] AlVal xa_be_x64_pp_try_r2_ex(auto ins, auto r1, auto lt_m, auto ref_m, auto no_mv_ret_p) {
  return xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, nullptr, nullptr, int64_t{0}, no_mv_ret_p);
}

[[nodiscard]] AlVal xa_be_x64_pp_try_r2(auto ins, auto r1, auto lt_m, auto no_mv_ret_p) {
  return xa_be_x64_pp_try_r2_ex(ins, r1, lt_m, nullptr, no_mv_ret_p);
}

/// Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
/// flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
/// 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
[[nodiscard]] AlVal xa_be_x64_pp_r2_flags_dead_lt_p(auto xs, auto lt_m, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{61}) ||
      (op == int64_t{21}) ||
      (op == int64_t{9}) ||
      (((op == int64_t{34}) || (op == int64_t{35}) || (op == int64_t{36})) &&
        al_is_int(al_nth(int64_t{2}, al_head(xs))) &&
        (al_nth(int64_t{2}, al_head(xs)) >= int64_t{1}) &&
        (al_nth(int64_t{2}, al_head(xs)) <= int64_t{63})));
  }())) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{7}) || (op == int64_t{8}));
  }())) {
    const auto tl = al_if(al_is_null(lt_m), [&]() { return nullptr; }, [&]() { return al_get(lt_m, al_nth(int64_t{1}, al_head(xs))); });
    if (al_is_null(tl)) {
      return nullptr;
    } else {
      return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, al_fx_sub(fuel, int64_t{1}));
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{0}) ||
      (op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{3}) ||
      (op == int64_t{4}) ||
      (op == int64_t{14}) ||
      (op == int64_t{19}) ||
      (op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36}) ||
      (op == int64_t{40}) ||
      (op == int64_t{41}) ||
      (op == int64_t{42}) ||
      (op == int64_t{43}) ||
      (op == int64_t{44}) ||
      (op == int64_t{45}) ||
      (op == int64_t{51}) ||
      (op == int64_t{120}) ||
      (op == int64_t{135}) ||
      (op == int64_t{136}) ||
      (op == int64_t{141}) ||
      (op == int64_t{143}) ||
      (op == int64_t{145}) ||
      (op == int64_t{148}) ||
      (op == int64_t{187}) ||
      (op == int64_t{188}) ||
      (op == int64_t{191}) ||
      (op == int64_t{245}) ||
      (op == int64_t{246}) ||
      (op == int64_t{247}) ||
      (op == int64_t{248}) ||
      (op == int64_t{261}));
  }())) {
    return xa_be_x64_pp_r2_flags_dead_lt_p(al_tail(xs), lt_m, al_fx_sub(fuel, int64_t{1}));
  } else {
    return xa_be_x64_pp_flags_dead_p(xs, fuel);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_r2_flags_dead_p(auto xs, int64_t fuel) {
  return xa_be_x64_pp_r2_flags_dead_lt_p(xs, nullptr, fuel);
}

/// Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
/// (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
/// `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
// local
[[nodiscard]] AlVal xa_be_x64_noreturn_rt0_p(auto nm) {
  return (al_is_str(nm) &&
    (al_equal(nm, "rt_err_i32_rng") ||
      al_equal(nm, "rt_err_u8_rng") ||
      al_equal(nm, "rt_prim_oob") ||
      al_equal(nm, "rt_prim_oob_val") ||
      al_equal(nm, "rt_div_zero") ||
      al_equal(nm, "rt_sb_stack_err") ||
      al_equal(nm, "rt_gc_oom") ||
      al_equal(nm, "rt_err_i64raw_ovf") ||
      al_equal(nm, "rt_err_type") ||
      al_equal(nm, "rt_err_type_val") ||
      al_equal(nm, "rt_err_not_num") ||
      al_equal(nm, "rt_err_not_num_val") ||
      al_equal(nm, "rt_err_pair") ||
      al_equal(nm, "rt_err_pair_val") ||
      al_equal(nm, "rt_err_not_str") ||
      al_equal(nm, "rt_err_not_str_val") ||
      al_equal(nm, "rt_err_not_vec") ||
      al_equal(nm, "rt_err_arity") ||
      al_equal(nm, "rt_err_notfn") ||
      al_equal(nm, "rt_err_str_big") ||
      al_equal(nm, "rt_err_str_big_val") ||
      al_equal(nm, "rt_sb_cap_err") ||
      al_equal(nm, "rt_sandbox_fuel_err")));
}

/// Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map).
// local
[[nodiscard]] AlVal xa_be_x64_pp_r2_dead_wl(int64_t r, auto xs, auto wl, auto seen, auto lt_m, auto single_ret_p, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(xs)) {
    if (al_is_null(wl)) {
      return true;
    } else {
      return xa_be_x64_pp_r2_dead_wl(r, al_head(wl), al_tail(wl), seen, lt_m, single_ret_p, fuel);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{2}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      ((op == int64_t{4}) && (al_nth(int64_t{1}, ins) == r)) ||
      ((op == int64_t{1}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      ((op == int64_t{14}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      (((op == int64_t{135}) || (op == int64_t{261})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (!(al_nth(int64_t{2}, ins) == r))) ||
      (((op == int64_t{40}) ||
          (op == int64_t{42}) ||
          (op == int64_t{44}) ||
          (op == int64_t{120}) ||
          (op == int64_t{148})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (!(al_nth(int64_t{2}, ins) == r)) &&
        (!(al_nth(int64_t{3}, ins) == r))) ||
      ((op == int64_t{19}) && (al_nth(int64_t{1}, ins) == r) && (!(r == int64_t{4}))) ||
      (((op == int64_t{27}) || (op == int64_t{163})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (al_nth(int64_t{2}, ins) == r)) ||
      ((op == int64_t{140}) &&
        (al_nth(int64_t{2}, ins) == r) &&
        al_is_pair(al_tail(xs)) &&
        al_equal(al_head(al_tail(xs)), al_list(int64_t{141}, r)))) {
      if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_pp_r2_dead_wl(
          r,
          al_head(wl),
          al_tail(wl),
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{19}) && (!(al_nth(int64_t{1}, ins) == r)) && (!(r == int64_t{4}))) {
      return xa_be_x64_pp_r2_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (((op == int64_t{7}) || (op == int64_t{9})) &&
      al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
      if ((r == int64_t{4}) || (r == int64_t{5})) {
        return nullptr;
      } else if ((!(al_truthy(xa_be_x64_noreturn_rt0_p(al_nth(int64_t{1}, ins))))) &&
        ((r == int64_t{1}) ||
          (r == int64_t{2}) ||
          (r == int64_t{6}) ||
          (r == int64_t{7}) ||
          (r == int64_t{8}) ||
          (r == int64_t{9}))) {
        return nullptr;
      } else if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_pp_r2_dead_wl(
          r,
          al_head(wl),
          al_tail(wl),
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_r2_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        const auto t1 = al_get(lt_m, lbl);
        if (al_is_null(t1)) {
          return nullptr;
        } else {
          return xa_be_x64_pp_r2_dead_wl(
            r,
            t1,
            wl,
            al_put(seen, lbl, true),
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    } else if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_r2_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return xa_be_x64_pp_r2_dead_wl(
          r,
          al_tail(xs),
          wl,
          al_put(seen, lbl, true),
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_pp_r2_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (op == int64_t{21}) {
      if ((r == int64_t{6}) ||
        (r == int64_t{7}) ||
        (r == int64_t{9}) ||
        (r == int64_t{10}) ||
        (r == int64_t{11}) ||
        (al_truthy(single_ret_p) &&
          ((r == int64_t{1}) ||
            (r == int64_t{8}) ||
            (al_eq(single_ret_p, al_sym("sr1")) && (r == int64_t{2}))))) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_r2_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return nullptr;
      }
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && (xa_list_len(wl) < int64_t{24})) {
      const auto lbl = al_nth(int64_t{2}, ins);
      if (al_has(seen, lbl)) {
        return xa_be_x64_pp_r2_dead_wl(
          r,
          al_tail(xs),
          wl,
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        const auto t1 = al_get(lt_m, lbl);
        if (al_is_null(t1)) {
          return nullptr;
        } else {
          return xa_be_x64_pp_r2_dead_wl(
            r,
            al_tail(xs),
            al_cons(t1, wl),
            al_put(seen, lbl, true),
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{9})) {
      return nullptr;
    } else {
      const auto m = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((m >= int64_t{0}) && ((m & al_shl(int64_t{1}, r)) == int64_t{0})) {
        return xa_be_x64_pp_r2_dead_wl(
          r,
          al_tail(xs),
          wl,
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_r2_dead_p(int64_t r, auto xs, auto lt_m, int64_t fuel) {
  return xa_be_x64_pp_r2_dead_wl(
    r,
    xs,
    nullptr,
    AlMap{},
    lt_m,
    nullptr,
    al_fx_mul(fuel, int64_t{3})
  );
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_dead_sr_p(int64_t r, auto xs, auto lt_m, auto single_ret_p, int64_t fuel) {
  return xa_be_x64_pp_r2_dead_wl(
    r,
    xs,
    nullptr,
    AlMap{},
    lt_m,
    single_ret_p,
    al_fx_mul(fuel, int64_t{3})
  );
}

/// Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead.
// local
[[nodiscard]] AlVal xa_be_x64_pp_drop_dup_x15(int64_t s, auto xs, int64_t fuel, auto mid) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{152}) &&
      (al_nth(int64_t{1}, ins) == int64_t{15}) &&
      (al_nth(int64_t{2}, ins) == s) &&
      al_truthy(xa_be_x64_pp_xmm_hi_dead_m(int64_t{32768}, al_tail(xs), int64_t{16}))) {
      return al_cons(mid, al_tail(xs));
    } else if (((op == int64_t{95}) || (op == int64_t{97})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{15})) &&
      (!(al_nth(int64_t{1}, ins) == s))) {
      return xa_be_x64_pp_drop_dup_x15(
        s,
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mid)
      );
    } else if (((op == int64_t{86}) ||
        (op == int64_t{87}) ||
        (op == int64_t{88}) ||
        (op == int64_t{89}) ||
        (op == int64_t{90}) ||
        (op == int64_t{94}) ||
        (op == int64_t{99}) ||
        (op == int64_t{100}) ||
        (op == int64_t{101}) ||
        (op == int64_t{102}) ||
        (op == int64_t{152}) ||
        (op == int64_t{194}) ||
        (op == int64_t{208}) ||
        (op == int64_t{209}) ||
        (op == int64_t{262})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{15})) &&
      (!(al_nth(int64_t{1}, ins) == s))) {
      return xa_be_x64_pp_drop_dup_x15(
        s,
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mid)
      );
    } else if ((op == int64_t{96}) || (op == int64_t{98})) {
      return xa_be_x64_pp_drop_dup_x15(
        s,
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mid)
      );
    } else {
      return nullptr;
    }
  }
}

/// Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
/// succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
// local
[[nodiscard]] AlVal xa_be_x64_pp_xmm_hi_dead_m(int64_t mk, auto xs, int64_t fuel) {
  if (mk == int64_t{0}) {
    return true;
  } else if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{95}) || (op == int64_t{97})) {
      return xa_be_x64_pp_xmm_hi_dead_m(
        (mk & (int64_t{65535} ^ al_shl(int64_t{1}, al_nth(int64_t{1}, ins)))),
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (op == int64_t{152}) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto db = al_shl(int64_t{1}, d);
      const auto sb = al_shl(int64_t{1}, s);
      const auto mk1 = al_if((!((mk & sb) == int64_t{0})), [&]() { return (mk | db); }, [&]() { return (mk & (int64_t{65535} ^ db)); });
      return xa_be_x64_pp_xmm_hi_dead_m(mk1, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if ((op == int64_t{86}) ||
      (op == int64_t{87}) ||
      (op == int64_t{88}) ||
      (op == int64_t{89}) ||
      (op == int64_t{90}) ||
      (op == int64_t{94}) ||
      (op == int64_t{96}) ||
      (op == int64_t{262})) {
      return xa_be_x64_pp_xmm_hi_dead_m(mk, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if (op == int64_t{101}) {
      const auto db = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      return xa_be_x64_pp_xmm_hi_dead_m(
        (mk & (int64_t{65535} ^ db)),
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1})
      );
    } else if ((op == int64_t{99}) ||
      (op == int64_t{100}) ||
      (op == int64_t{102}) ||
      (op == int64_t{194}) ||
      (op == int64_t{208}) ||
      (op == int64_t{209})) {
      if (!((mk & (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_x64_pp_xmm_hi_dead_m(mk, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if (op == int64_t{98}) {
      if (!((mk & al_shl(int64_t{1}, al_nth(int64_t{3}, ins))) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_x64_pp_xmm_hi_dead_m(mk, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{0}) || (op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_pp_xmm_hi_dead_m(mk, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged.
[[nodiscard]] AlVal xa_be_x64_pp_r2_loop_ex3(auto xs, auto lt_m, auto ref_m, auto st32_m, auto lpos_m, int64_t cur_i, auto single_ret_p, auto acc, auto chg) {
  if (al_is_null(xs)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return al_reverse(acc); }, [&]() { return nullptr; }), chg);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto dead_sc = al_and(
      (al_head(ins) == int64_t{140}),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(r1),
          [&]() -> AlVal {
            return al_and(
              (al_head(al_head(r1)) == int64_t{141}),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{2}, ins) == al_nth(int64_t{1}, al_head(r1))),
                  [&]() -> AlVal {
                    return xa_be_x64_pp_r2_dead_sr_p(
                      al_nth(int64_t{2}, ins),
                      al_tail(r1),
                      lt_m,
                      single_ret_p,
                      int64_t{40}
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    if (al_truthy(dead_sc)) {
      return xa_be_x64_pp_r2_loop_ex3(
        al_tail(r1),
        lt_m,
        ref_m,
        st32_m,
        lpos_m,
        al_fx_add(cur_i, int64_t{2}),
        single_ret_p,
        acc,
        true
      );
    } else {
      const auto m = xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, lpos_m, cur_i, single_ret_p);
      if (!al_is_null(m)) {
        return xa_be_x64_pp_r2_loop_ex3(
          al_tail(m),
          lt_m,
          ref_m,
          st32_m,
          lpos_m,
          al_fx_add(cur_i, xa_be_x64_pp_r2_adv_cnt(xs, al_tail(m), int64_t{0})),
          single_ret_p,
          al_append(al_head(m), acc),
          true
        );
      } else {
        return xa_be_x64_pp_r2_loop_ex3(
          r1,
          lt_m,
          ref_m,
          st32_m,
          lpos_m,
          al_fx_add(cur_i, int64_t{1}),
          single_ret_p,
          al_cons(ins, acc),
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] int64_t xa_be_x64_pp_r2_adv_cnt(auto xs, auto tail, int64_t k) {
  if (al_is_null(xs) || al_eq(xs, tail)) {
    return k;
  } else {
    return xa_be_x64_pp_r2_adv_cnt(al_tail(xs), tail, al_fx_add(k, int64_t{1}));
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_loop_ex2(auto xs, auto lt_m, auto ref_m, auto st32_m, auto single_ret_p, auto acc, auto chg) {
  return xa_be_x64_pp_r2_loop_ex3(
    xs,
    lt_m,
    ref_m,
    st32_m,
    nullptr,
    int64_t{0},
    single_ret_p,
    acc,
    chg
  );
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_loop_ex(auto xs, auto lt_m, auto ref_m, auto single_ret_p, auto acc, auto chg) {
  return xa_be_x64_pp_r2_loop_ex2(xs, lt_m, ref_m, nullptr, single_ret_p, acc, chg);
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_loop(auto xs, auto lt_m, auto acc, auto chg) {
  return xa_be_x64_pp_r2_loop_ex(xs, lt_m, nullptr, nullptr, acc, chg);
}

// local
[[nodiscard]] AlVal xa_be_x64_hb_pure_op_p(int64_t op) {
  return ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{4}) ||
    (op == int64_t{10}) ||
    (op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{13}) ||
    (op == int64_t{14}) ||
    (op == int64_t{22}) ||
    (op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{28}) ||
    (op == int64_t{263}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}) ||
    (op == int64_t{38}) ||
    (op == int64_t{40}) ||
    (op == int64_t{42}) ||
    (op == int64_t{44}) ||
    (op == int64_t{61}) ||
    (op == int64_t{62}) ||
    (op == int64_t{120}) ||
    (op == int64_t{135}) ||
    (op == int64_t{140}) ||
    (op == int64_t{141}) ||
    (op == int64_t{143}) ||
    (op == int64_t{261}) ||
    (op == int64_t{145}) ||
    (op == int64_t{148}));
}

/// Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them.
// local
[[nodiscard]] AlVal xa_be_x64_hb_ind_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto m1 = [&]() -> AlVal {
      if ((op == int64_t{47}) || (op == int64_t{17})) {
        return al_put(m, al_nth(int64_t{1}, ins), true);
      } else if ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{180})) {
        return al_put(m, al_nth(int64_t{2}, ins), true);
      } else {
        return m;
      }
    }();
    return xa_be_x64_hb_ind_lbls(al_tail(xs), m1);
  }
}

/// Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
/// Returns `(list d s rev-P post-copy)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_hb_match_hdr(auto lbl, auto xs, int64_t rem, auto rev_p, auto lt_m, auto ref_m, auto ind_m, auto no_mv_ret_p, auto unref_ok_p) {
  if (al_is_null(xs) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{1}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5})) &&
      al_truthy(xa_be_x64_hb_p_ok(
        rev_p,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        lbl,
        lt_m,
        ref_m,
        ind_m,
        no_mv_ret_p,
        unref_ok_p
      )) &&
      al_truthy(xa_be_x64_pp_r2_dead_sr_p(
        al_nth(int64_t{2}, ins),
        al_tail(xs),
        lt_m,
        no_mv_ret_p,
        int64_t{96}
      ))) {
      return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), rev_p, al_tail(xs));
    } else if ((rem > int64_t{0}) &&
      (al_truthy(xa_be_x64_hb_pure_op_p(op)) ||
        (op == int64_t{5}) ||
        (op == int64_t{6}) ||
        (op == int64_t{51}) ||
        (op == int64_t{191}) ||
        (al_truthy(unref_ok_p) &&
          (op == int64_t{0}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
          (!(al_has(ref_m, al_nth(int64_t{1}, ins)))) &&
          (!(al_has(ind_m, al_nth(int64_t{1}, ins))))))) {
      return xa_be_x64_hb_match_hdr(
        lbl,
        al_tail(xs),
        al_fx_sub(rem, int64_t{1}),
        al_cons(ins, rev_p),
        lt_m,
        ref_m,
        ind_m,
        no_mv_ret_p,
        unref_ok_p
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_hb_p_ok(auto rev_p, int64_t d, int64_t s, auto lbl, auto lt_m, auto ref_m, auto ind_m, auto no_mv_ret_p, auto unref_ok_p) {
  if (al_is_null(rev_p)) {
    return true;
  } else {
    const auto ins = al_head(rev_p);
    const auto op = al_head(ins);
    const auto dsm = (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s));
    if ((op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_hb_p_ok(
        al_tail(rev_p),
        d,
        s,
        lbl,
        lt_m,
        ref_m,
        ind_m,
        no_mv_ret_p,
        unref_ok_p
      );
    } else if (al_truthy(unref_ok_p) &&
      (op == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(ref_m, al_nth(int64_t{1}, ins)))) &&
      (!(al_has(ind_m, al_nth(int64_t{1}, ins))))) {
      return xa_be_x64_hb_p_ok(
        al_tail(rev_p),
        d,
        s,
        lbl,
        lt_m,
        ref_m,
        ind_m,
        no_mv_ret_p,
        unref_ok_p
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto t0 = al_nth(int64_t{2}, ins);
      const auto txs = al_get(lt_m, t0);
      if ((!(al_equal(t0, lbl))) &&
        (!al_is_null(txs)) &&
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, txs, lt_m, no_mv_ret_p, int64_t{64}))) {
        return xa_be_x64_hb_p_ok(
          al_tail(rev_p),
          d,
          s,
          lbl,
          lt_m,
          ref_m,
          ind_m,
          no_mv_ret_p,
          unref_ok_p
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_hb_pure_op_p(op))) {
      const auto m = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((m >= int64_t{0}) && ((m & dsm) == int64_t{0})) {
        return xa_be_x64_hb_p_ok(
          al_tail(rev_p),
          d,
          s,
          lbl,
          lt_m,
          ref_m,
          ind_m,
          no_mv_ret_p,
          unref_ok_p
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_hb_match_bounce(auto xs, int64_t d, int64_t s, auto lbl, int64_t rem, auto rev_q) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) && al_equal(al_nth(int64_t{2}, ins), lbl)) {
      return al_list(rev_q, ins, al_tail(xs));
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_equal(al_nth(int64_t{1}, ins), lbl)) {
      return al_list(rev_q, ins, al_tail(xs));
    } else if ((rem > int64_t{0}) &&
      al_truthy(xa_be_x64_hb_pure_op_p(op)) &&
      al_truthy([&]() -> AlVal {
        const auto m = xa_be_x64_ccw_ins_gpr_mask(ins);
        return ((m >= int64_t{0}) && ((m & (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s))) == int64_t{0}));
      }())) {
      return xa_be_x64_hb_match_bounce(
        al_tail(xs),
        d,
        s,
        lbl,
        al_fx_sub(rem, int64_t{1}),
        al_cons(ins, rev_q)
      );
    } else {
      return nullptr;
    }
  }
}

/// True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site.
// local
[[nodiscard]] AlVal xa_be_x64_hb_has_bounce_p(auto xs, int64_t d, int64_t s, auto lbl) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == s) &&
      (al_nth(int64_t{2}, ins) == d) &&
      (!(al_is_null(xa_be_x64_hb_match_bounce(al_tail(xs), d, s, lbl, int64_t{2}, nullptr))))) {
      return true;
    } else {
      return xa_be_x64_hb_has_bounce_p(al_tail(xs), d, s, lbl);
    }
  }
}

/// Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site.
// local
[[nodiscard]] AlVal xa_be_x64_hb_find(auto xs, auto full_ir, int64_t seen_any, auto lt_m, auto ref_m, auto ind_m, auto done_m, auto no_mv_ret_p, auto unref_ok_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{0}) &&
      (seen_any > int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(ind_m, al_nth(int64_t{1}, ins)))) &&
      (!(al_has(done_m, al_nth(int64_t{1}, ins))))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      const auto hm = xa_be_x64_hb_match_hdr(
        lbl,
        al_tail(xs),
        int64_t{5},
        nullptr,
        lt_m,
        ref_m,
        ind_m,
        no_mv_ret_p,
        unref_ok_p
      );
      if ((!al_is_null(hm)) &&
        al_truthy(xa_be_x64_hb_has_bounce_p(full_ir, al_nth(int64_t{0}, hm), al_nth(int64_t{1}, hm), lbl))) {
        return al_cons(lbl, hm);
      } else {
        return xa_be_x64_hb_find(
          al_tail(xs),
          full_ir,
          int64_t{1},
          lt_m,
          ref_m,
          ind_m,
          done_m,
          no_mv_ret_p,
          unref_ok_p
        );
      }
    } else {
      return xa_be_x64_hb_find(
        al_tail(xs),
        full_ir,
        int64_t{1},
        lt_m,
        ref_m,
        ind_m,
        done_m,
        no_mv_ret_p,
        unref_ok_p
      );
    }
  }
}

/// Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
/// Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
// local
[[nodiscard]] AlVal xa_be_x64_hb_rw_p(auto ps, int64_t d, int64_t s, auto lbl, int64_t k, auto lt_m, auto no_mv_ret_p, auto p_acc, auto stubs_acc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(p_acc), al_reverse(stubs_acc));
  } else {
    const auto ins = al_head(ps);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      (!(al_truthy(xa_be_x64_pp_r2_dead_sr_p(
        s,
        al_get(lt_m, al_nth(int64_t{2}, ins)),
        lt_m,
        no_mv_ret_p,
        int64_t{64}
      ))))) {
      const auto flbl = al_cat(".L", al_str(lbl), "_r15hbf", al_str(k));
      if (al_has(lt_m, flbl)) {
        return nullptr;
      } else {
        const auto nins = al_list(int64_t{5}, al_nth(int64_t{1}, ins), flbl);
        const auto st = al_list(
          al_list(int64_t{7}, al_nth(int64_t{2}, ins)),
          al_list(int64_t{1}, s, d),
          al_list(int64_t{0}, flbl)
        );
        return xa_be_x64_hb_rw_p(
          al_tail(ps),
          d,
          s,
          lbl,
          al_fx_add(k, int64_t{1}),
          lt_m,
          no_mv_ret_p,
          al_cons(nins, p_acc),
          xa_append_fast(st, stubs_acc)
        );
      }
    } else {
      return xa_be_x64_hb_rw_p(
        al_tail(ps),
        d,
        s,
        lbl,
        k,
        lt_m,
        no_mv_ret_p,
        al_cons(ins, p_acc),
        stubs_acc
      );
    }
  }
}

/// Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`.
// local
[[nodiscard]] AlVal xa_be_x64_hb_rw_hdr(auto xs, auto lbl, auto lbl_in, int64_t d, int64_t s, int64_t plen, auto new_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{0}) && al_equal(al_nth(int64_t{1}, ins), lbl)) {
      const auto after = xa_be_x64_hb_drop_n(al_tail(xs), al_fx_add(plen, int64_t{1}));
      const auto hdr = xa_append_fast(
        al_list(ins, al_list(int64_t{1}, d, s), sexp(int64_t{51}), al_list(int64_t{0}, lbl_in)),
        new_p
      );
      return xa_append_fast(al_reverse(acc), xa_append_fast(hdr, after));
    } else {
      return xa_be_x64_hb_rw_hdr(al_tail(xs), lbl, lbl_in, d, s, plen, new_p, al_cons(ins, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_hb_drop_n(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_be_x64_hb_drop_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`.
// local
[[nodiscard]] AlVal xa_be_x64_hb_widen_ins(auto ins) {
  const auto op = al_head(ins);
  if (op == int64_t{6}) {
    return al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if (op == int64_t{8}) {
    return al_list(int64_t{7}, al_nth(int64_t{1}, ins));
  } else {
    return ins;
  }
}

/// Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches.
// local
[[nodiscard]] AlVal xa_be_x64_hb_rw_bounces(auto xs, int64_t d, int64_t s, auto lbl, auto lbl_in, auto lt_m, auto no_mv_ret_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == s) &&
      (al_nth(int64_t{2}, ins) == d)) {
      const auto bm = xa_be_x64_hb_match_bounce(al_tail(xs), d, s, lbl, int64_t{2}, nullptr);
      if (al_is_null(bm)) {
        return xa_be_x64_hb_rw_bounces(
          al_tail(xs),
          d,
          s,
          lbl,
          lbl_in,
          lt_m,
          no_mv_ret_p,
          al_cons(ins, acc)
        );
      } else {
        const auto rev_q = al_nth(int64_t{0}, bm);
        const auto jins = al_nth(int64_t{1}, bm);
        const auto rest = al_nth(int64_t{2}, bm);
        const auto jop = al_head(jins);
        const auto nj = al_if(((jop == int64_t{5}) || (jop == int64_t{6})), [&]() { return al_list(int64_t{5}, al_nth(int64_t{1}, jins), lbl_in); }, [&]() { return al_list(int64_t{7}, lbl_in); });
        const auto need_sink = (((jop == int64_t{5}) || (jop == int64_t{6})) &&
          (!(al_truthy(xa_be_x64_pp_r2_dead_sr_p(s, rest, lt_m, no_mv_ret_p, int64_t{64})))));
        const auto a1 = xa_append_fast(rev_q, acc);
        const auto a2 = al_cons(nj, a1);
        const auto a3 = al_if(al_truthy(need_sink), [&]() { return al_cons(al_list(int64_t{1}, s, d), a2); }, [&]() { return a2; });
        return xa_be_x64_hb_rw_bounces(rest, d, s, lbl, lbl_in, lt_m, no_mv_ret_p, a3);
      }
    } else {
      return xa_be_x64_hb_rw_bounces(
        al_tail(xs),
        d,
        s,
        lbl,
        lbl_in,
        lt_m,
        no_mv_ret_p,
        al_cons(xa_be_x64_hb_widen_ins(ins), acc)
      );
    }
  }
}

/// True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into.
// local
[[nodiscard]] AlVal xa_be_x64_hb_ends_term_p(auto xs, auto last_op, auto last_arg) {
  if (al_is_null(xs)) {
    return al_or(
      (last_op == int64_t{21}),
      [&]() -> AlVal {
        return al_or(
          (last_op == int64_t{7}),
          [&]() -> AlVal {
            return al_or(
              (last_op == int64_t{8}),
              [&]() -> AlVal {
                return al_and(
                  (last_op == int64_t{9}),
                  [&]() -> AlVal {
                    return xa_be_x64_noreturn_rt_p(last_arg);
                  }
                );
              }
            );
          }
        );
      }
    );
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{50}) ||
      (op == int64_t{51}) ||
      (op == int64_t{191}) ||
      ((op == int64_t{75}) &&
        (last_op == int64_t{9}) &&
        al_truthy(xa_be_x64_noreturn_rt_p(last_arg)))) {
      return xa_be_x64_hb_ends_term_p(al_tail(xs), last_op, last_arg);
    } else {
      return xa_be_x64_hb_ends_term_p(
        al_tail(xs),
        op,
        al_if(al_is_pair(al_tail(ins)), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_r2_hdr_bounce_loop(auto ir, auto no_mv_ret_p, auto unref_ok_p, auto done_m, int64_t rem) {
  if ((rem <= int64_t{0}) || al_is_null(ir)) {
    return ir;
  } else {
    const auto lt_m = xa_be_x64_pp_lbl_tails(ir, AlMap{});
    const auto ref_m = xa_be_x64_pp_ref_lbls(ir, AlMap{});
    const auto ind_m = xa_be_x64_hb_ind_lbls(ir, AlMap{});
    const auto hit = xa_be_x64_hb_find(
      ir,
      ir,
      int64_t{0},
      lt_m,
      ref_m,
      ind_m,
      done_m,
      no_mv_ret_p,
      unref_ok_p
    );
    if (al_is_null(hit)) {
      return ir;
    } else {
      const auto lbl = al_nth(int64_t{0}, hit);
      const auto d = al_nth(int64_t{1}, hit);
      const auto s = al_nth(int64_t{2}, hit);
      const auto rev_p = al_nth(int64_t{3}, hit);
      const auto lbl_in = al_cat(".L", al_str(lbl), "_r15hb");
      if (al_has(lt_m, lbl_in)) {
        return xa_be_x64_pp_r2_hdr_bounce_loop(
          ir,
          no_mv_ret_p,
          unref_ok_p,
          al_put(done_m, lbl, true),
          al_fx_sub(rem, int64_t{1})
        );
      } else {
        const auto pr = xa_be_x64_hb_rw_p(
          al_reverse(rev_p),
          d,
          s,
          lbl,
          int64_t{0},
          lt_m,
          no_mv_ret_p,
          nullptr,
          nullptr
        );
        if (al_is_null(pr) ||
          (al_is_pair(al_tail(pr)) &&
            (!(al_truthy(xa_be_x64_hb_ends_term_p(ir, int64_t{-1}, nullptr)))))) {
          return xa_be_x64_pp_r2_hdr_bounce_loop(
            ir,
            no_mv_ret_p,
            unref_ok_p,
            al_put(done_m, lbl, true),
            al_fx_sub(rem, int64_t{1})
          );
        } else {
          const auto ir1 = xa_be_x64_hb_rw_hdr(ir, lbl, lbl_in, d, s, xa_list_len(rev_p), al_head(pr), nullptr);
          const auto ir1b = al_if(al_is_null(al_tail(pr)), [&]() { return ir1; }, [&]() { return xa_append_fast(ir1, al_tail(pr)); });
          const auto lt1 = xa_be_x64_pp_lbl_tails(ir1b, AlMap{});
          const auto ir2 = xa_be_x64_hb_rw_bounces(ir1b, d, s, lbl, lbl_in, lt1, no_mv_ret_p, nullptr);
          return xa_be_x64_pp_r2_hdr_bounce_loop(
            ir2,
            no_mv_ret_p,
            unref_ok_p,
            al_put(al_put(done_m, lbl, true), lbl_in, true),
            al_fx_sub(rem, int64_t{1})
          );
        }
      }
    }
  }
}

/// Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_mul2k1(auto ins, auto r1, auto lt_m, auto no_mv_ret_p) {
  if ((!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
    al_is_pair(r1) &&
    (al_head(al_head(r1)) == int64_t{34}) &&
    (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
    al_is_int(al_nth(int64_t{2}, al_head(r1))) &&
    (al_nth(int64_t{2}, al_head(r1)) >= int64_t{4}) &&
    (al_nth(int64_t{2}, al_head(r1)) <= int64_t{16}) &&
    al_is_pair(al_tail(r1)) &&
    (al_head(al_head(al_tail(r1))) == int64_t{23}) &&
    (al_nth(int64_t{1}, al_head(al_tail(r1))) == al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, al_head(al_tail(r1))) == al_nth(int64_t{1}, ins)) &&
    al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_tail(al_tail(r1)), int64_t{16})) &&
    al_truthy(xa_be_x64_pp_r2_dead_sr_p(
      al_nth(int64_t{1}, ins),
      al_tail(al_tail(r1)),
      lt_m,
      no_mv_ret_p,
      int64_t{40}
    ))) {
    return al_cons(al_list(
      al_list(
        int64_t{77},
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{2}, ins),
        al_fx_add(al_shl(int64_t{1}, al_nth(int64_t{2}, al_head(r1))), int64_t{1})
      )
    ), al_tail(al_tail(r1)));
  } else {
    return nullptr;
  }
}

/// Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs.
// local
[[nodiscard]] AlVal xa_be_x64_pp_cmov_scan(auto xs, auto um, auto cm, auto no_mv_ret_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if ((op == int64_t{21}) && al_is_null(rest)) {
      return al_cons(um, cm);
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{18}) ||
      (op == int64_t{19}) ||
      (op == int64_t{21})) {
      return nullptr;
    } else {
      const auto m = xa_be_x64_ccw_ins_gpr_mask(ins);
      if (m < int64_t{0}) {
        return nullptr;
      } else {
        const auto um1 = (um | m);
        const auto cm1 = [&]() -> AlVal {
          if ((op == int64_t{4}) &&
            (al_nth(int64_t{1}, ins) == int64_t{11}) &&
            al_is_int(al_nth(int64_t{2}, ins)) &&
            al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins))) &&
            al_is_pair(rest) &&
            (al_head(al_head(rest)) == int64_t{76}) &&
            (al_nth(int64_t{3}, al_head(rest)) == int64_t{11}) &&
            (!(al_nth(int64_t{2}, al_head(rest)) == int64_t{11})) &&
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(int64_t{11}, al_tail(rest), AlMap{}, no_mv_ret_p, int64_t{48}))) {
            const auto k = al_nth(int64_t{2}, ins);
            return al_put(cm, k, al_fx_add(al_if(al_has(cm, k), [&]() { return al_get(cm, k); }, [&]() { return int64_t{0}; }), int64_t{1}));
          } else {
            return cm;
          }
        }();
        return xa_be_x64_pp_cmov_scan(rest, um1, cm1, no_mv_ret_p);
      }
    }
  }
}

/// Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_cmov_assign(auto ks, auto cm, auto um, auto cands, auto fd_p, auto krm, auto inits) {
  if (al_is_null(ks) || al_is_null(cands)) {
    return al_cons(krm, inits);
  } else {
    const auto k = al_head(ks);
    if (al_get(cm, k) < int64_t{2}) {
      return xa_be_x64_pp_cmov_assign(al_tail(ks), cm, um, cands, fd_p, krm, inits);
    } else {
      const auto u = al_head(cands);
      if (!((um & al_shl(int64_t{1}, u)) == int64_t{0})) {
        return xa_be_x64_pp_cmov_assign(ks, cm, um, al_tail(cands), fd_p, krm, inits);
      } else {
        const auto init_i = al_if((al_equal(k, int64_t{0}) && al_truthy(fd_p)), [&]() { return al_list(int64_t{163}, u, u); }, [&]() { return al_list(int64_t{4}, u, k); });
        return xa_be_x64_pp_cmov_assign(
          al_tail(ks),
          cm,
          um,
          al_tail(cands),
          fd_p,
          al_put(krm, k, u),
          al_cons(init_i, inits)
        );
      }
    }
  }
}

/// Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_cmov_rw(auto xs, auto krm, auto no_mv_ret_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if ((op == int64_t{4}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      al_has(krm, al_nth(int64_t{2}, ins)) &&
      al_is_pair(rest) &&
      (al_head(al_head(rest)) == int64_t{76}) &&
      (al_nth(int64_t{3}, al_head(rest)) == int64_t{11}) &&
      (!(al_nth(int64_t{2}, al_head(rest)) == int64_t{11})) &&
      al_truthy(xa_be_x64_pp_r2_dead_sr_p(int64_t{11}, al_tail(rest), AlMap{}, no_mv_ret_p, int64_t{48}))) {
      const auto ci = al_head(rest);
      const auto u = al_get(krm, al_nth(int64_t{2}, ins));
      return xa_be_x64_pp_cmov_rw(
        al_tail(rest),
        krm,
        no_mv_ret_p,
        al_cons(al_list(int64_t{76}, al_nth(int64_t{1}, ci), al_nth(int64_t{2}, ci), u), acc)
      );
    } else {
      return xa_be_x64_pp_cmov_rw(rest, krm, no_mv_ret_p, al_cons(ins, acc));
    }
  }
}

/// Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs.
// local
[[nodiscard]] AlVal xa_be_x64_pp_hoist_cmov_consts(auto ir, auto no_mv_ret_p) {
  if (al_is_null(ir) || (!(al_head(al_head(ir)) == int64_t{0})) || al_is_null(al_tail(ir))) {
    return ir;
  } else {
    const auto hdr = al_head(ir);
    const auto body = al_tail(ir);
    const auto sc = xa_be_x64_pp_cmov_scan(body, int64_t{0}, AlMap{}, no_mv_ret_p);
    if (al_is_null(sc) || (al_len(al_tail(sc)) == int64_t{0})) {
      return ir;
    } else {
      const auto cands = al_if(al_truthy(no_mv_ret_p), [&]() { return sexp(int64_t{9}, int64_t{8}, int64_t{10}); }, [&]() { return sexp(int64_t{9}, int64_t{10}); });
      const auto fd_p = xa_be_x64_pp_r2_flags_dead_p(body, int64_t{16});
      const auto asg = xa_be_x64_pp_cmov_assign(
        al_map_keys(al_tail(sc)),
        al_tail(sc),
        al_head(sc),
        cands,
        fd_p,
        AlMap{},
        nullptr
      );
      if (al_len(al_head(asg)) == int64_t{0}) {
        return ir;
      } else {
        return al_cons(hdr, xa_rev_prepend(
          al_tail(asg),
          xa_be_x64_pp_cmov_rw(body, al_head(asg), no_mv_ret_p, nullptr)
        ));
      }
    }
  }
}

/// R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
/// Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
/// flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
[[nodiscard]] AlVal xa_be_x64_lv_fold_cmov_bool(auto ins, auto rem, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto k1 = al_nth(int64_t{2}, ins);
  if ((d == int64_t{4}) ||
    (d == int64_t{5}) ||
    (!(al_equal(k1, int64_t{0}) || al_equal(k1, int64_t{1}))) ||
    al_is_null(out) ||
    al_is_null(al_tail(out)) ||
    al_is_null(al_tail(al_tail(out)))) {
    return nullptr;
  } else {
    const auto ci = al_nth(int64_t{0}, out);
    const auto cop = al_head(ci);
    const auto ti = al_nth(int64_t{1}, out);
    const auto top = al_head(ti);
    const auto mi = al_nth(int64_t{2}, out);
    const auto lmi = al_nth(int64_t{2}, out_lives);
    const auto treg = al_if((top == int64_t{4}), [&]() { return al_nth(int64_t{1}, ti); }, [&]() { return int64_t{-1}; });
    const auto k2 = al_if((top == int64_t{4}), [&]() { return al_nth(int64_t{2}, ti); }, [&]() { return int64_t{-1}; });
    if (((cop == int64_t{10}) || (cop == int64_t{22}) || (cop == int64_t{28})) &&
      (!(al_nth(int64_t{1}, ci) == d)) &&
      ((cop == int64_t{10}) || (!(al_nth(int64_t{2}, ci) == d))) &&
      (treg >= int64_t{0}) &&
      (!(treg == d)) &&
      (!(treg == int64_t{4})) &&
      (!(treg == int64_t{5})) &&
      al_equal(k2, ((k1 == int64_t{0}) ? int64_t{1} : int64_t{0})) &&
      (al_head(mi) == int64_t{76}) &&
      (al_nth(int64_t{2}, mi) == d) &&
      (al_nth(int64_t{3}, mi) == treg) &&
      al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, mi))) &&
      ((lmi & int64_t{65536}) == int64_t{0}) &&
      ((lmi & al_shl(int64_t{1}, treg)) == int64_t{0})) {
      const auto cc = al_nth(int64_t{1}, mi);
      const auto ncc = al_if((k1 == int64_t{0}), [&]() { return cc; }, [&]() { return xa_be_x64_invert_cc(cc); });
      const auto tail_o0 = al_tail(al_tail(al_tail(out)));
      const auto tail_l0 = al_tail(al_tail(al_tail(out_lives)));
      const auto drop_sx = (al_is_pair(tail_o0) &&
        al_equal(al_head(tail_o0), al_list(int64_t{145}, int64_t{32}, d, d)));
      const auto tail_o = al_if(al_truthy(drop_sx), [&]() { return al_tail(tail_o0); }, [&]() { return tail_o0; });
      const auto tail_l = al_if(al_truthy(drop_sx), [&]() { return al_tail(tail_l0); }, [&]() { return tail_l0; });
      const auto l_end = al_if(al_truthy(drop_sx), [&]() { return al_head(tail_l0); }, [&]() { return lmi; });
      const auto i3 = al_list(int64_t{141}, d);
      const auto l3 = xa_be_x64_lv_step(i3, l_end, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto i2 = al_list(int64_t{140}, ncc, d);
      const auto l2 = xa_be_x64_lv_step(i2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto l1 = xa_be_x64_lv_step(ci, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(
        rem,
        l1,
        al_cons(ci, al_cons(i2, al_cons(i3, tail_o))),
        al_cons(l2, al_cons(l3, al_cons(l_end, tail_l)))
      );
    } else {
      return nullptr;
    }
  }
}

/// R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
///   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
///   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
[[nodiscard]] AlVal xa_be_x64_lv_fold_bt_mask(auto ins, auto rem, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto treg = al_nth(int64_t{1}, ins);
  const auto sreg = al_nth(int64_t{2}, ins);
  if ((treg == sreg) ||
    (treg == int64_t{4}) ||
    (treg == int64_t{5}) ||
    (sreg == int64_t{4}) ||
    (sreg == int64_t{5}) ||
    al_is_null(out)) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, out);
    const auto o0 = al_head(i0);
    const auto l0 = al_nth(int64_t{0}, out_lives);
    if ((((o0 == int64_t{10}) && (al_nth(int64_t{1}, i0) == treg)) ||
        (((o0 == int64_t{22}) || (o0 == int64_t{28})) &&
          ((al_nth(int64_t{1}, i0) == treg) || (al_nth(int64_t{2}, i0) == treg)))) &&
      ((l0 & al_shl(int64_t{1}, treg)) == int64_t{0})) {
      const auto nci = [&]() -> AlVal {
        if (o0 == int64_t{10}) {
          return al_list(int64_t{10}, sreg, al_nth(int64_t{2}, i0));
        } else {
          return al_list(
            o0,
            al_if((al_nth(int64_t{1}, i0) == treg), [&]() { return sreg; }, [&]() { return al_nth(int64_t{1}, i0); }),
            al_if((al_nth(int64_t{2}, i0) == treg), [&]() { return sreg; }, [&]() { return al_nth(int64_t{2}, i0); })
          );
        }
      }();
      const auto nl = xa_be_x64_lv_step(nci, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nl, al_cons(nci, al_tail(out)), out_lives);
    } else if (al_is_null(al_tail(out)) || al_is_null(al_tail(al_tail(out)))) {
      return nullptr;
    } else {
      const auto i1 = i0;
      const auto has_xor = ((al_head(al_nth(int64_t{1}, out)) == int64_t{33}) &&
        (al_nth(int64_t{1}, al_nth(int64_t{1}, out)) == treg) &&
        al_is_int(al_nth(int64_t{2}, al_nth(int64_t{1}, out))) &&
        al_is_pair(al_tail(al_tail(al_tail(out)))));
      const auto kval = al_if(al_truthy(has_xor), [&]() { return al_nth(int64_t{2}, al_nth(int64_t{1}, out)); }, [&]() { return int64_t{0}; });
      const auto i_cmp = al_if(al_truthy(has_xor), [&]() { return al_nth(int64_t{2}, out); }, [&]() { return al_nth(int64_t{1}, out); });
      const auto i_jcc = al_if(al_truthy(has_xor), [&]() { return al_nth(int64_t{3}, out); }, [&]() { return al_nth(int64_t{2}, out); });
      const auto l_jcc = al_if(al_truthy(has_xor), [&]() { return al_nth(int64_t{3}, out_lives); }, [&]() { return al_nth(int64_t{2}, out_lives); });
      const auto mval = [&]() -> AlVal {
        if ((al_head(i1) == int64_t{31}) &&
          (al_nth(int64_t{1}, i1) == treg) &&
          al_is_int(al_nth(int64_t{2}, i1))) {
          return al_nth(int64_t{2}, i1);
        } else {
          return int64_t{-1};
        }
      }();
      const auto cval = [&]() -> AlVal {
        if ((al_head(i_cmp) == int64_t{10}) &&
          (al_nth(int64_t{1}, i_cmp) == treg) &&
          al_is_int(al_nth(int64_t{2}, i_cmp))) {
          return al_nth(int64_t{2}, i_cmp);
        } else {
          return int64_t{-1};
        }
      }();
      const auto cc = al_if((al_head(i_jcc) == int64_t{5}), [&]() { return al_nth(int64_t{1}, i_jcc); }, [&]() { return ""; });
      const auto l_tgt = al_if((al_head(i_jcc) == int64_t{5}), [&]() { return xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, i_jcc), lbl_to_bid, live_in_m); }, [&]() { return int64_t{-1}; });
      const auto l_both = al_if((l_tgt >= int64_t{0}), [&]() { return (l_jcc | l_tgt); }, [&]() { return int64_t{-1}; });
      if (!(((mval == int64_t{7}) || (mval == int64_t{15})) &&
        (kval >= int64_t{0}) &&
        (kval <= mval) &&
        (cval >= int64_t{1}) &&
        (cval <= mval) &&
        (al_equal(cc, "b") || al_equal(cc, "ae")) &&
        (l_both >= int64_t{0}) &&
        ((l_both & int64_t{65536}) == int64_t{0}) &&
        ((l_both & al_shl(int64_t{1}, treg)) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto ml = xa_be_x64_pp_bt_lowmask(int64_t{0}, mval, kval, cval, int64_t{0});
        const auto full = ((mval == int64_t{7}) ? int64_t{255} : int64_t{65535});
        const auto lim = ((mval == int64_t{7}) ? int64_t{16} : int64_t{4096});
        const auto mul = ((mval == int64_t{7}) ? int64_t{72340172838076673LL} : int64_t{281479271743489LL});
        const auto inv = (ml ^ full);
        const auto use_inv = ((ml >= lim) && (inv < lim));
        const auto fits = al_or((ml < lim), [&]() -> AlVal { return use_inv; });
        if (!al_truthy(fits)) {
          return nullptr;
        } else {
          const auto mask = al_fx_mul(al_if(al_truthy(use_inv), [&]() { return inv; }, [&]() { return ml; }), mul);
          const auto ncc = al_if(al_truthy(use_inv), [&]() { return xa_be_x64_invert_cc(cc); }, [&]() { return cc; });
          const auto tail_o = al_if(al_truthy(has_xor), [&]() { return al_tail(al_tail(al_tail(al_tail(out)))); }, [&]() { return al_tail(al_tail(al_tail(out))); });
          const auto tail_l = al_if(al_truthy(has_xor), [&]() { return al_tail(al_tail(al_tail(al_tail(out_lives)))); }, [&]() { return al_tail(al_tail(al_tail(out_lives))); });
          const auto jnew = al_list(int64_t{5}, ncc, al_nth(int64_t{2}, i_jcc));
          const auto lj = xa_be_x64_lv_step(jnew, l_jcc, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
          const auto ibt = al_list(int64_t{263}, treg, sreg);
          const auto lbt = xa_be_x64_lv_step(ibt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
          const auto imv = al_list(int64_t{4}, treg, mask);
          const auto lmv = xa_be_x64_lv_step(imv, lbt, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
          return al_list(
            rem,
            lmv,
            al_cons(imv, al_cons(ibt, al_cons(jnew, tail_o))),
            al_cons(lbt, al_cons(lj, al_cons(l_jcc, tail_l)))
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_pass_ex4(auto ir, auto no_mv_ret_p, auto unref_ok_p, auto hb_lbl_ok_p) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto lt1 = xa_be_x64_pp_lbl_tails(ir, AlMap{});
    const auto rf1 = al_if(((!al_truthy(unref_ok_p)) || al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir))), [&]() { return nullptr; }, [&]() { return xa_be_x64_pp_ref_lbls(ir, AlMap{}); });
    const auto st1 = xa_be_x64_pp_st32_disps(ir, AlMap{});
    const auto pm1 = xa_be_x64_pp_lbl_pos(ir, int64_t{0}, AlMap{});
    const auto lp1 = al_cons(pm1, xa_be_x64_pp_bk_hdrs(ir, int64_t{0}, pm1, AlMap{}));
    const auto r1 = xa_be_x64_pp_r2_loop_ex3(
      ir,
      lt1,
      rf1,
      st1,
      lp1,
      int64_t{0},
      no_mv_ret_p,
      nullptr,
      nullptr
    );
    const auto ir_mid = [&]() -> AlVal {
      if (!al_truthy(al_tail(r1))) {
        return ir;
      } else {
        const auto ir1 = al_head(r1);
        const auto rf2 = al_if(((!al_truthy(unref_ok_p)) || al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir1))), [&]() { return nullptr; }, [&]() { return xa_be_x64_pp_ref_lbls(ir1, AlMap{}); });
        const auto st2 = xa_be_x64_pp_st32_disps(ir1, AlMap{});
        const auto pm2 = xa_be_x64_pp_lbl_pos(ir1, int64_t{0}, AlMap{});
        const auto lp2 = al_cons(pm2, xa_be_x64_pp_bk_hdrs(ir1, int64_t{0}, pm2, AlMap{}));
        const auto r2 = xa_be_x64_pp_r2_loop_ex3(
          ir1,
          xa_be_x64_pp_lbl_tails(ir1, AlMap{}),
          rf2,
          st2,
          lp2,
          int64_t{0},
          no_mv_ret_p,
          nullptr,
          nullptr
        );
        if (al_truthy(al_tail(r2))) {
          return al_head(r2);
        } else {
          return ir1;
        }
      }
    }();
    const auto ir_hb = xa_be_x64_pp_r2_hdr_bounce_loop(ir_mid, no_mv_ret_p, hb_lbl_ok_p, AlMap{}, int64_t{4});
    const auto ir_hc = xa_be_x64_pp_hoist_cmov_consts(ir_hb, no_mv_ret_p);
    return xa_be_x64_pp_hoist_bt_mask(ir_hc, no_mv_ret_p);
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_pass_ex3(auto ir, auto no_mv_ret_p, auto unref_ok_p) {
  return xa_be_x64_pp_r2_pass_ex4(ir, no_mv_ret_p, unref_ok_p, unref_ok_p);
}

/// Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller).
[[nodiscard]] AlVal xa_be_x64_pp_r2_pass_ex(auto ir, auto no_mv_ret_p) {
  return xa_be_x64_pp_r2_pass_ex3(ir, no_mv_ret_p, nullptr);
}

[[nodiscard]] AlVal xa_be_x64_pp_r2_pass(auto ir) {
  return xa_be_x64_pp_r2_pass_ex3(ir, nullptr, nullptr);
}

/// Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
/// flags are dead; returns `(cons rev-emitted rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_setcc_cmov(auto cc, int64_t c, auto xs, auto lt_m, auto no_mv_ret_p) {
  return xa_be_x64_pp_scm_loop(cc, c, xs, int64_t{0}, nullptr, lt_m, no_mv_ret_p);
}

/// Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS).
// local
[[nodiscard]] AlVal xa_be_x64_pp_scm_loop(auto cc, int64_t c, auto xs, int64_t k, auto mid, auto lt_m, auto no_mv_ret_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{76}) &&
      (al_equal(al_nth(int64_t{1}, ins), "ne") || al_equal(al_nth(int64_t{1}, ins), "e")) &&
      (!(al_nth(int64_t{2}, ins) == c)) &&
      (!(al_nth(int64_t{3}, ins) == c)) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_tail(xs), int64_t{16}))) {
      const auto ecc = al_if(al_equal(al_nth(int64_t{1}, ins), "ne"), [&]() { return cc; }, [&]() { return xa_be_x64_invert_cc(cc); });
      const auto c_dead = al_or(
        xa_be_x64_pp_overwrites_soon_sr_p(c, al_tail(xs), lt_m, int64_t{28}, nullptr),
        [&]() -> AlVal {
          return xa_be_x64_pp_r2_dead_sr_p(c, al_tail(xs), lt_m, no_mv_ret_p, int64_t{40});
        }
      );
      if (al_truthy(c_dead)) {
        return al_cons(al_cons(al_list(int64_t{76}, ecc, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), mid), al_tail(xs));
      } else {
        return al_cons(al_cons(al_list(int64_t{76}, ecc, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), xa_append_fast(mid, al_list(al_list(int64_t{141}, c), al_list(int64_t{140}, cc, c)))), al_tail(xs));
      }
    } else if ((k < int64_t{2}) &&
      (((op == int64_t{1}) &&
          (!(al_nth(int64_t{1}, ins) == c)) &&
          (!(al_nth(int64_t{2}, ins) == c))) ||
        ((op == int64_t{4}) && (!(al_nth(int64_t{1}, ins) == c))))) {
      return xa_be_x64_pp_scm_loop(
        cc,
        c,
        al_tail(xs),
        al_fx_add(k, int64_t{1}),
        al_cons(ins, mid),
        lt_m,
        no_mv_ret_p
      );
    } else {
      return nullptr;
    }
  }
}

/// Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
/// the following instruction(s) produce bit-identical results & flags:
///   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
///   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
///   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_drop_sext32(auto ins, auto r2, auto lt_m, auto no_mv_ret_p) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto nx = al_head(r2);
  const auto nop = al_head(nx);
  const auto r3 = al_tail(r2);
  if ((nop == int64_t{31}) &&
    (al_nth(int64_t{1}, nx) == r) &&
    (al_nth(int64_t{2}, nx) >= int64_t{0}) &&
    (al_nth(int64_t{2}, nx) <= int64_t{2147483647})) {
    return al_cons(al_list(ins), r2);
  } else if (al_equal(nx, al_list(int64_t{28}, r, r)) && al_is_pair(r3)) {
    const auto b = al_head(r3);
    const auto bop = al_head(al_head(r3));
    if (((bop == int64_t{5}) || (bop == int64_t{6})) &&
      al_truthy([&]() -> AlVal {
        const auto cc = al_nth(int64_t{1}, b);
        const auto tgt = al_nth(int64_t{2}, b);
        const auto tl = al_get(lt_m, al_nth(int64_t{2}, b));
        return al_or(
          al_and(
            al_equal(cc, "ne"),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(tl)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_pp_r2_flags_dead_p(tl, int64_t{16}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_pp_r2_flags_dead_p(al_tail(r3), int64_t{16}),
                        [&]() -> AlVal {
                          return al_or(
                            xa_be_x64_pp_dead_at_lbl_p(r, tgt, lt_m, nullptr),
                            [&]() -> AlVal {
                              return al_or(
                                xa_be_x64_pp_lbl_overwrites_p(r, tgt, lt_m),
                                [&]() -> AlVal {
                                  return xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, int64_t{120});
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
          ),
          [&]() -> AlVal {
            return al_and(
              al_equal(cc, "e"),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(tl)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_pp_r2_flags_dead_p(tl, int64_t{16}),
                      [&]() -> AlVal {
                        return al_and(
                          xa_be_x64_pp_flags_dead_p(al_tail(r3), int64_t{16}),
                          [&]() -> AlVal {
                            return xa_be_x64_pp_overwrites_soon_sr_p(r, al_tail(r3), lt_m, int64_t{8}, nullptr);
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
      }())) {
      return al_cons(al_list(ins), r2);
    } else if ((bop == int64_t{140}) &&
      (al_equal(al_nth(int64_t{1}, b), "e") || al_equal(al_nth(int64_t{1}, b), "ne")) &&
      (al_nth(int64_t{2}, b) == r) &&
      al_is_pair(al_tail(r3)) &&
      al_equal(al_head(al_tail(r3)), al_list(int64_t{141}, r)) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_tail(al_tail(r3)), int64_t{16}))) {
      return al_cons(al_list(ins), r2);
    } else {
      return nullptr;
    }
  } else if ((nop == int64_t{10}) &&
    (al_nth(int64_t{1}, nx) == r) &&
    (al_nth(int64_t{2}, nx) >= int64_t{0}) &&
    (al_nth(int64_t{2}, nx) <= int64_t{2147483647}) &&
    al_is_pair(r3) &&
    ((al_head(al_head(r3)) == int64_t{5}) || (al_head(al_head(r3)) == int64_t{6})) &&
    (al_equal(al_nth(int64_t{1}, al_head(r3)), "e") ||
      al_equal(al_nth(int64_t{1}, al_head(r3)), "ne"))) {
    const auto tgt = al_nth(int64_t{2}, al_head(r3));
    const auto tl = al_get(lt_m, tgt);
    if ((!al_is_null(tl)) &&
      al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, r3, lt_m, no_mv_ret_p, int64_t{40})) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_tail(r3), int64_t{16})) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_p(tl, int64_t{16}))) {
      return al_cons(al_list(ins), r2);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_fold_sext32_after(auto ins, auto nx, auto r2, auto lt_m, auto no_mv_ret_p) {
  const auto op = al_head(ins);
  const auto d = al_if((op == int64_t{120}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
  const auto d2 = al_nth(int64_t{2}, nx);
  if (d2 == d) {
    return al_cons(al_list(ins), r2);
  } else if (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, int64_t{40}))) {
    if (op == int64_t{120}) {
      const auto dp = xa_idx_disp(ins);
      return al_cons(al_list(al_if((dp == int64_t{0}), [&]() { return al_list(int64_t{120}, d2, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)); }, [&]() { return al_list(int64_t{120}, d2, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), dp); })), r2);
    } else {
      return al_cons(al_list(al_list(int64_t{145}, int64_t{32}, d2, al_nth(int64_t{3}, ins))), r2);
    }
  } else if (al_is_pair(r2) &&
    (al_head(al_head(r2)) == int64_t{10}) &&
    (al_nth(int64_t{1}, al_head(r2)) == d2) &&
    al_truthy(xa_be_x64_pp_r2_dead_sr_p(d2, al_tail(r2), lt_m, no_mv_ret_p, int64_t{40}))) {
    return al_cons(al_list(al_list(int64_t{10}, d, al_nth(int64_t{2}, al_head(r2))), ins), al_tail(r2));
  } else if (al_is_pair(r2) &&
    (al_head(al_head(r2)) == int64_t{22}) &&
    ((al_nth(int64_t{1}, al_head(r2)) == d2) || (al_nth(int64_t{2}, al_head(r2)) == d2)) &&
    al_truthy(xa_be_x64_pp_r2_dead_sr_p(d2, al_tail(r2), lt_m, no_mv_ret_p, int64_t{96}))) {
    const auto c1 = al_if((al_nth(int64_t{1}, al_head(r2)) == d2), [&]() { return d; }, [&]() { return al_nth(int64_t{1}, al_head(r2)); });
    const auto c2 = al_if((al_nth(int64_t{2}, al_head(r2)) == d2), [&]() { return d; }, [&]() { return al_nth(int64_t{2}, al_head(r2)); });
    return al_cons(al_list(al_list(int64_t{22}, c1, c2), ins), al_tail(r2));
  } else {
    return al_cons(al_list(al_list(int64_t{1}, d2, d), ins), r2);
  }
}

/// Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
/// `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_lea_sib_rw(int64_t idx, int64_t base, int64_t k, auto m) {
  const auto op = al_head(m);
  if (((op == int64_t{40}) || (op == int64_t{42}) || (op == int64_t{44}) || (op == int64_t{120})) &&
    (al_nth(int64_t{3}, m) == idx)) {
    const auto sc = [&]() -> AlVal {
      if (op == int64_t{40}) {
        return int64_t{1};
      } else if (op == int64_t{44}) {
        return int64_t{8};
      } else {
        return int64_t{4};
      }
    }();
    const auto d2 = al_fx_add(xa_idx_disp(m), al_fx_mul(k, sc));
    if ((d2 >= int64_t{-2147483648}) && (d2 <= int64_t{2147483647})) {
      return al_list(op, al_nth(int64_t{1}, m), al_nth(int64_t{2}, m), base, d2);
    } else {
      return nullptr;
    }
  } else if (((op == int64_t{41}) || (op == int64_t{43}) || (op == int64_t{45})) &&
    (al_nth(int64_t{2}, m) == idx)) {
    const auto sc = [&]() -> AlVal {
      if (op == int64_t{41}) {
        return int64_t{1};
      } else if (op == int64_t{45}) {
        return int64_t{8};
      } else {
        return int64_t{4};
      }
    }();
    const auto d2 = al_fx_add(xa_idx_disp(m), al_fx_mul(k, sc));
    if ((d2 >= int64_t{-2147483648}) && (d2 <= int64_t{2147483647})) {
      return al_list(op, al_nth(int64_t{1}, m), base, al_nth(int64_t{3}, m), d2);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_try_lea_sib(auto ins, auto r1) {
  if (al_is_null(r1)) {
    return nullptr;
  } else {
    const auto idx = al_nth(int64_t{1}, ins);
    const auto base = al_nth(int64_t{2}, ins);
    const auto k = al_nth(int64_t{3}, ins);
    const auto rw0 = xa_be_x64_pp_lea_sib_rw(idx, base, k, al_head(r1));
    if (!al_is_null(rw0)) {
      return al_cons(al_list(rw0, ins), al_tail(r1));
    } else if (al_truthy([&]() -> AlVal {
        const auto c0 = al_head(al_head(r1));
        return ((c0 == int64_t{10}) || (c0 == int64_t{22}) || (c0 == int64_t{13}) || (c0 == int64_t{28}));
      }()) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy([&]() -> AlVal {
        const auto b0 = al_head(al_head(al_tail(r1)));
        return ((b0 == int64_t{5}) || (b0 == int64_t{6}));
      }()) &&
      al_is_pair(al_tail(al_tail(r1)))) {
      const auto rw2 = xa_be_x64_pp_lea_sib_rw(idx, base, k, al_head(al_tail(al_tail(r1))));
      if (!al_is_null(rw2)) {
        return al_cons(al_list(rw2, al_head(al_tail(r1)), al_head(r1), ins), al_tail(al_tail(al_tail(r1))));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
/// (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
// local
[[nodiscard]] AlVal xa_be_x64_pp_hi32_dead_wl(int64_t r, auto xs, auto wl, auto seen, auto lt_m, auto single_ret_p, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(xs)) {
    if (al_is_null(wl)) {
      return true;
    } else {
      return xa_be_x64_pp_hi32_dead_wl(r, al_head(wl), al_tail(wl), seen, lt_m, single_ret_p, fuel);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{2}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      ((op == int64_t{4}) && (al_nth(int64_t{1}, ins) == r)) ||
      ((op == int64_t{1}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      ((op == int64_t{14}) && (al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
      (((op == int64_t{135}) || (op == int64_t{261})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (!(al_nth(int64_t{2}, ins) == r))) ||
      (((op == int64_t{40}) ||
          (op == int64_t{42}) ||
          (op == int64_t{44}) ||
          (op == int64_t{120}) ||
          (op == int64_t{148})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (!(al_nth(int64_t{2}, ins) == r)) &&
        (!(al_nth(int64_t{3}, ins) == r))) ||
      ((op == int64_t{19}) && (al_nth(int64_t{1}, ins) == r) && (!(r == int64_t{4}))) ||
      (((op == int64_t{27}) || (op == int64_t{163})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (al_nth(int64_t{2}, ins) == r))) {
      if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_head(wl),
          al_tail(wl),
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{19}) && (!(al_nth(int64_t{1}, ins) == r))) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if ((op == int64_t{31}) &&
      (al_nth(int64_t{1}, ins) == r) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{2147483647})) {
      if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_head(wl),
          al_tail(wl),
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == r) &&
      (!(al_nth(int64_t{1}, ins) == r)) &&
      al_is_pair(al_tail(xs)) &&
      al_truthy([&]() -> AlVal {
        const auto nx = al_head(al_tail(xs));
        return ((al_head(nx) == int64_t{31}) &&
          (al_nth(int64_t{1}, nx) == al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{2}, nx) >= int64_t{0}) &&
          (al_nth(int64_t{2}, nx) <= int64_t{2147483647}));
      }())) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(al_tail(xs)),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (((op == int64_t{32}) || (op == int64_t{33})) &&
      (al_nth(int64_t{1}, ins) == r) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{2147483647}) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_tail(xs), int64_t{16}))) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if ((op == int64_t{263}) &&
      (al_nth(int64_t{2}, ins) == r) &&
      (!(al_nth(int64_t{1}, ins) == r))) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (((op == int64_t{43}) &&
        (al_nth(int64_t{3}, ins) == r) &&
        (!(al_nth(int64_t{1}, ins) == r)) &&
        (!(al_nth(int64_t{2}, ins) == r))) ||
      ((op == int64_t{136}) &&
        (al_nth(int64_t{3}, ins) == r) &&
        (!(al_nth(int64_t{1}, ins) == r)))) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if ((((op == int64_t{10}) &&
          (al_nth(int64_t{1}, ins) == r) &&
          (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{2}, ins) <= int64_t{2147483647})) ||
        al_equal(ins, al_list(int64_t{28}, r, r))) &&
      al_is_pair(al_tail(xs)) &&
      al_truthy([&]() -> AlVal {
        const auto jc = al_head(al_tail(xs));
        return al_and(
          ((al_head(jc) == int64_t{5}) || (al_head(jc) == int64_t{6})),
          [&]() -> AlVal {
            return al_and(
              (al_equal(al_nth(int64_t{1}, jc), "e") || al_equal(al_nth(int64_t{1}, jc), "ne")),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(wl) < int64_t{10}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto tl = al_get(lt_m, al_nth(int64_t{2}, jc));
                      return al_and(
                        (!al_is_null(tl)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_pp_r2_flags_dead_p(al_tail(al_tail(xs)), int64_t{16}),
                            [&]() -> AlVal {
                              return xa_be_x64_pp_r2_flags_dead_p(tl, int64_t{16});
                            }
                          );
                        }
                      );
                    }();
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto lbl = al_nth(int64_t{2}, al_head(al_tail(xs)));
      const auto t1 = al_get(lt_m, lbl);
      if (al_has(seen, lbl)) {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_tail(al_tail(xs)),
          wl,
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_tail(al_tail(xs)),
          al_cons(t1, wl),
          al_put(seen, lbl, true),
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (((op == int64_t{7}) || (op == int64_t{9})) &&
      al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
      if ((r == int64_t{4}) || (r == int64_t{5})) {
        return nullptr;
      } else if ((!(al_truthy(xa_be_x64_noreturn_rt0_p(al_nth(int64_t{1}, ins))))) &&
        ((r == int64_t{1}) ||
          (r == int64_t{2}) ||
          (r == int64_t{6}) ||
          (r == int64_t{7}) ||
          (r == int64_t{8}) ||
          (r == int64_t{9}))) {
        return nullptr;
      } else if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_head(wl),
          al_tail(wl),
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_hi32_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        const auto t1 = al_get(lt_m, lbl);
        if (al_is_null(t1)) {
          return nullptr;
        } else {
          return xa_be_x64_pp_hi32_dead_wl(
            r,
            t1,
            wl,
            al_put(seen, lbl, true),
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    } else if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_hi32_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_tail(xs),
          wl,
          al_put(seen, lbl, true),
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_pp_hi32_dead_wl(
        r,
        al_tail(xs),
        wl,
        seen,
        lt_m,
        single_ret_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (op == int64_t{21}) {
      if ((r == int64_t{6}) ||
        (r == int64_t{7}) ||
        (r == int64_t{9}) ||
        (r == int64_t{10}) ||
        (r == int64_t{11}) ||
        (al_truthy(single_ret_p) &&
          ((r == int64_t{1}) ||
            (r == int64_t{8}) ||
            (al_eq(single_ret_p, al_sym("sr1")) && (r == int64_t{2}))))) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_pp_hi32_dead_wl(
            r,
            al_head(wl),
            al_tail(wl),
            seen,
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return nullptr;
      }
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && (xa_list_len(wl) < int64_t{10})) {
      const auto lbl = al_nth(int64_t{2}, ins);
      if (al_has(seen, lbl)) {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_tail(xs),
          wl,
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        const auto t1 = al_get(lt_m, lbl);
        if (al_is_null(t1)) {
          return nullptr;
        } else {
          return xa_be_x64_pp_hi32_dead_wl(
            r,
            al_tail(xs),
            al_cons(t1, wl),
            al_put(seen, lbl, true),
            lt_m,
            single_ret_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{9})) {
      return nullptr;
    } else {
      const auto m = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((m >= int64_t{0}) && ((m & al_shl(int64_t{1}, r)) == int64_t{0})) {
        return xa_be_x64_pp_hi32_dead_wl(
          r,
          al_tail(xs),
          wl,
          seen,
          lt_m,
          single_ret_p,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  }
}

