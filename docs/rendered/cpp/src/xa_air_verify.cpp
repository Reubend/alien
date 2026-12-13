// [Alien pure view (cpp) | 126 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_v_check_inst_types_call_ext_hook(auto opstr, auto args, auto dsts, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs);
[[nodiscard]] AlVal xa_air_v_verify_fn_opts2(auto fn, auto mod_attrs, auto fn_map, auto data_map, auto allow_priv_p, auto allow_leaf_bail_p);
[[nodiscard]] AlVal xa_air_verify_mod_ext_opts(auto mod, auto allow_priv_p, auto ext_sigs);

/// Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors.
[[nodiscard]] AlVal xa_air_v_check_facts_list(auto facts, auto fn_name, auto blk_name, auto src, auto ctx, auto errs) {
  if (al_is_null(facts)) {
    return errs;
  } else {
    const auto f = al_head(facts);
    if (al_truthy(xa_air_fact_valid_p(f))) {
      return xa_air_v_check_facts_list(al_tail(facts), fn_name, blk_name, src, ctx, errs);
    } else {
      return xa_air_v_check_facts_list(
        al_tail(facts),
        fn_name,
        blk_name,
        src,
        ctx,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Invalid fact ", al_format_sexp(f), " on ", ctx)
        )
      );
    }
  }
}

/// Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts.
[[nodiscard]] AlVal xa_air_v_check_fn_params(auto params, auto seen, auto fn_name, auto errs) {
  if (al_is_null(params)) {
    return errs;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto facts = xa_air_v_param_facts(p);
    const auto e0 = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(nm, seen)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          nullptr,
          nullptr,
          al_cat("Duplicate function param ", al_str(nm))
        );
      }
    }();
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_valid_p(ty))) {
        return e0;
      } else {
        return xa_air_v_push_err(
          e0,
          fn_name,
          nullptr,
          nullptr,
          xa_cat4("Invalid type on function param ", al_str(nm), ": ", al_format_sexp(ty))
        );
      }
    }();
    const auto e2 = xa_air_v_check_facts_list(
      facts,
      fn_name,
      nullptr,
      nullptr,
      al_cat("function param ", al_str(nm)),
      e1
    );
    const auto e3 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "young"))) {
        return xa_air_v_push_err(
          e2,
          fn_name,
          nullptr,
          nullptr,
          al_cat("Function param ", al_cat(al_str(nm), " cannot carry imported young fact"))
        );
      } else {
        return e2;
      }
    }();
    const auto e4 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "unique"))) {
        return xa_air_v_push_err(
          e3,
          fn_name,
          nullptr,
          nullptr,
          al_cat("Function param ", al_cat(al_str(nm), " cannot carry imported unique fact"))
        );
      } else {
        return e3;
      }
    }();
    return xa_air_v_check_fn_params(al_tail(params), xa_sb_put(nm, true, seen), fn_name, e4);
  }
}

/// Validates that every declared return type in a function signature is a well-formed AIR type.
[[nodiscard]] AlVal xa_air_v_check_fn_rets(auto rets, auto idx, auto fn_name, auto errs) {
  if (al_is_null(rets)) {
    return errs;
  } else {
    const auto ty = al_head(rets);
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_valid_p(ty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          nullptr,
          nullptr,
          xa_cat4("Invalid return type #", al_str(idx), ": ", al_format_sexp(ty))
        );
      }
    }();
    return xa_air_v_check_fn_rets(al_tail(rets), al_fx_add(idx, int64_t{1}), fn_name, e1);
  }
}

/// Checks whether every refinement fact in the first list is structurally present in the second.
[[nodiscard]] AlVal xa_air_v_fact_set_eq_loop(auto fs, auto other) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_truthy(xa_air_v_in_list_p(al_head(fs), other))) {
    return xa_air_v_fact_set_eq_loop(al_tail(fs), other);
  } else {
    return nullptr;
  }
}

/// Tests order-independent set equality between two refinement fact lists.
[[nodiscard]] AlVal xa_air_v_facts_eq_p(auto f1, auto f2) {
  return al_and(
    xa_air_v_fact_set_eq_loop(f1, f2),
    [&]() -> AlVal {
      return xa_air_v_fact_set_eq_loop(f2, f1);
    }
  );
}

/// Verifies that the entry block's parameters match the function signature in count, names, types, and facts.
[[nodiscard]] AlVal xa_air_v_check_entry_params_loop(auto fparams, auto eparams, auto idx, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(fparams) && al_is_null(eparams)) {
    return errs;
  } else if (al_is_null(fparams) || al_is_null(eparams)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      nullptr,
      "Entry block parameter count does not match function parameter count"
    );
  } else {
    const auto fp = al_head(fparams);
    const auto ep = al_head(eparams);
    const auto fnm = xa_air_v_param_name(fp);
    const auto fty = xa_air_v_param_type(fp);
    const auto ffacts = xa_air_v_param_facts(fp);
    const auto enm = xa_air_v_param_name(ep);
    const auto ety = xa_air_v_param_type(ep);
    const auto efacts = xa_air_v_param_facts(ep);
    const auto e1 = [&]() -> AlVal {
      if (al_equal(fnm, enm)) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          nullptr,
          xa_cat4(
            "Entry block param #",
            al_str(idx),
            " name ",
            xa_cat3(al_str(enm), " does not match function param ", al_str(fnm))
          )
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_valid_p(fty)) &&
        al_truthy(xa_air_type_valid_p(ety)) &&
        al_truthy(xa_air_type_eq_p(fty, ety))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          nullptr,
          xa_cat4(
            "Entry block param ",
            al_str(enm),
            " type ",
            xa_cat3(
              al_format_sexp(ety),
              " does not match function param type ",
              al_format_sexp(fty)
            )
          )
        );
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_facts_eq_p(ffacts, efacts))) {
        return e2;
      } else {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          nullptr,
          al_cat("Entry block param ", al_cat(al_str(enm), " facts do not match function param facts"))
        );
      }
    }();
    return xa_air_v_check_entry_params_loop(
      al_tail(fparams),
      al_tail(eparams),
      al_fx_add(idx, int64_t{1}),
      fn_name,
      blk_name,
      e3
    );
  }
}

/// Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG.
[[nodiscard]] AlVal xa_air_v_check_valtbl_entries(auto vnames, auto valtbl, auto seen_defs, auto fn_name, auto errs) {
  if (al_is_null(vnames)) {
    return errs;
  } else {
    const auto vn = al_head(vnames);
    const auto e = xa_air_v_val_entry(vn, valtbl);
    if (al_is_null(e)) {
      return xa_air_v_check_valtbl_entries(
        al_tail(vnames),
        valtbl,
        seen_defs,
        fn_name,
        xa_air_v_push_err(
          errs,
          fn_name,
          nullptr,
          nullptr,
          al_cat("Missing valtbl entry for ", al_str(vn))
        )
      );
    } else {
      const auto ty = al_nth(int64_t{1}, e);
      const auto facts = al_nth(int64_t{2}, e);
      const auto e1 = [&]() -> AlVal {
        if (al_truthy(xa_air_type_valid_p(ty))) {
          return errs;
        } else {
          return xa_air_v_push_err(
            errs,
            fn_name,
            nullptr,
            nullptr,
            xa_cat4("Invalid valtbl type for ", al_str(vn), ": ", al_format_sexp(ty))
          );
        }
      }();
      const auto e2 = xa_air_v_check_facts_list(
        facts,
        fn_name,
        nullptr,
        nullptr,
        al_cat("value ", al_str(vn)),
        e1
      );
      const auto e3 = [&]() -> AlVal {
        if (!(al_truthy(xa_sb_has_p(vn, seen_defs)))) {
          return xa_air_v_push_err(
            e2,
            fn_name,
            nullptr,
            nullptr,
            al_cat("Orphan valtbl entry without defining site: ", al_str(vn))
          );
        } else {
          return e2;
        }
      }();
      return xa_air_v_check_valtbl_entries(al_tail(vnames), valtbl, seen_defs, fn_name, e3);
    }
  }
}

/// Checks block-argument arity and type compatibility along a CFG edge into a target block.
[[nodiscard]] AlVal xa_air_v_check_edge_args(auto arg_ops, auto bparams, auto idx, auto bname, auto blocks, auto blkidx, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(arg_ops) && al_is_null(bparams)) {
    return errs;
  } else if (al_is_null(arg_ops) || al_is_null(bparams)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      xa_cat4(
        "Block-param arity mismatch on edge to block ",
        al_str(bname),
        xa_cat3(" (got ", al_str(al_fx_add(idx, xa_list_len(arg_ops))), ", expected "),
        al_cat(al_str(al_fx_add(idx, xa_list_len(bparams))), ")")
      )
    );
  } else {
    const auto aop = al_head(arg_ops);
    const auto bp = al_head(bparams);
    const auto pty = xa_air_v_param_type(bp);
    const auto aty = xa_air_v_op_type(aop, valtbl);
    const auto e1 = [&]() -> AlVal {
      if (al_is_null(aty) ||
        al_is_null(pty) ||
        (!al_truthy(xa_air_type_valid_p(pty))) ||
        al_truthy(xa_air_type_eq_p(aty, pty))) {
        if (al_is_null(aty) && (!(al_eq(xa_air_v_op_tag(aop), al_sym("var"))))) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(
              "Invalid operand on edge to ",
              al_str(bname),
              al_cat(" param ", al_str(xa_air_v_param_name(bp))),
              al_cat(" for expected type ", al_format_sexp(pty))
            )
          );
        } else {
          return errs;
        }
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(
            "Block-param type mismatch on edge to ",
            al_str(bname),
            xa_cat3(" param ", al_str(xa_air_v_param_name(bp)), ": expected "),
            xa_cat3(al_format_sexp(pty), ", got ", al_format_sexp(aty))
          )
        );
      }
    }();
    return xa_air_v_check_edge_args(
      al_tail(arg_ops),
      al_tail(bparams),
      al_fx_add(idx, int64_t{1}),
      bname,
      blocks,
      blkidx,
      valtbl,
      fn_name,
      blk_name,
      src,
      e1
    );
  }
}

/// Tests whether every parameter of a block has type val (required for omitted-arg catch handlers).
[[nodiscard]] AlVal xa_air_v_all_val_params_p(auto bparams) {
  if (al_is_null(bparams)) {
    return true;
  } else if (al_equal(xa_air_v_param_type(al_head(bparams)), "val")) {
    return xa_air_v_all_val_params_p(al_tail(bparams));
  } else {
    return nullptr;
  }
}

/// Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules.
[[nodiscard]] AlVal xa_air_v_check_blkref(auto bname, auto arg_ops, auto blocks, auto blkidx, auto valtbl, auto fn_name, auto blk_name, auto src, auto allow_handler_omit_p, auto errs) {
  const auto tid = xa_sb_get_val(bname, blkidx);
  if (al_is_null(tid)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      al_cat("Unknown target block ", al_str(bname))
    );
  } else {
    const auto tblk = xa_air_v_blk_at(blocks, tid);
    const auto bparams = xa_air_blk_params(tblk);
    const auto is_hnd = xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler");
    if (al_truthy(allow_handler_omit_p)) {
      if (!al_truthy(is_hnd)) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("h.catch.enter target block must carry (attrs handler): ", al_str(bname))
        );
      } else if (al_is_null(arg_ops) && al_truthy(xa_air_v_all_val_params_p(bparams))) {
        return errs;
      } else {
        return xa_air_v_check_edge_args(
          arg_ops,
          bparams,
          int64_t{0},
          bname,
          blocks,
          blkidx,
          valtbl,
          fn_name,
          blk_name,
          src,
          errs
        );
      }
    } else {
      return xa_air_v_check_edge_args(
        arg_ops,
        bparams,
        int64_t{0},
        bname,
        blocks,
        blkidx,
        valtbl,
        fn_name,
        blk_name,
        src,
        errs
      );
    }
  }
}

/// Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs).
[[nodiscard]] AlVal xa_air_v_check_op_list(auto ops, auto blocks, auto blkidx, auto valtbl, auto data_map, auto fn_name, auto blk_name, auto src, auto allow_handler_omit_p, auto errs) {
  if (al_is_null(ops)) {
    return errs;
  } else {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      if (!(al_truthy(xa_sb_has_p(vn, valtbl)))) {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("Undefined variable ", al_str(vn))
          )
        );
      } else {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          errs
        );
      }
    } else if (al_eq(tag, al_sym("imm-type"))) {
      const auto ty = xa_air_v_op_arg1(op);
      if (al_is_null(xa_air_type_valid_p(ty))) {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("Invalid imm-type ", al_format_sexp(ty))
          )
        );
      } else {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          errs
        );
      }
    } else if (al_eq(tag, al_sym("imm-fact"))) {
      const auto f = xa_air_v_op_arg1(op);
      if (al_is_null(xa_air_fact_valid_p(f))) {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("Invalid imm-fact ", al_format_sexp(f))
          )
        );
      } else {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          errs
        );
      }
    } else if (al_eq(tag, al_sym("imm-data"))) {
      const auto lbl = al_str(xa_air_v_op_arg1(op));
      if (!(al_truthy(xa_sb_has_p(lbl, data_map)))) {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat("Unknown data label ", lbl))
        );
      } else {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          allow_handler_omit_p,
          errs
        );
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bname = xa_air_v_op_arg1(op);
      const auto arg_ops = xa_air_v_op_arg2(op);
      const auto e1 = xa_air_v_check_blkref(
        bname,
        arg_ops,
        blocks,
        blkidx,
        valtbl,
        fn_name,
        blk_name,
        src,
        allow_handler_omit_p,
        errs
      );
      return xa_air_v_check_op_list(
        xa_append_fast(arg_ops, al_tail(ops)),
        blocks,
        blkidx,
        valtbl,
        data_map,
        fn_name,
        blk_name,
        src,
        nullptr,
        e1
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(op);
      if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
        const auto bname = xa_air_v_op_arg1(bref);
        const auto arg_ops = xa_air_v_op_arg2(bref);
        const auto e1 = xa_air_v_check_blkref(
          bname,
          arg_ops,
          blocks,
          blkidx,
          valtbl,
          fn_name,
          blk_name,
          src,
          nullptr,
          errs
        );
        return xa_air_v_check_op_list(
          xa_append_fast(arg_ops, al_tail(ops)),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          nullptr,
          e1
        );
      } else {
        return xa_air_v_check_op_list(
          al_tail(ops),
          blocks,
          blkidx,
          valtbl,
          data_map,
          fn_name,
          blk_name,
          src,
          nullptr,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "Invalid sw-arm target (expected blk-ref)"
          )
        );
      }
    } else {
      return xa_air_v_check_op_list(
        al_tail(ops),
        blocks,
        blkidx,
        valtbl,
        data_map,
        fn_name,
        blk_name,
        src,
        allow_handler_omit_p,
        errs
      );
    }
  }
}

/// Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact.
[[nodiscard]] AlVal xa_air_v_unique_alloc_op_p(auto opstr) {
  return (al_equal(opstr, "h.cons") ||
    al_equal(opstr, "h.vec.new") ||
    al_equal(opstr, "h.vec.set") ||
    al_equal(opstr, "h.vec.set.reuse") ||
    al_equal(opstr, "h.map.put") ||
    al_equal(opstr, "h.map.put.reuse") ||
    al_equal(opstr, "h.rev.reuse") ||
    al_equal(opstr, "h.str.cat") ||
    al_equal(opstr, "h.struct.new") ||
    al_equal(opstr, "h.clo.new") ||
    al_equal(opstr, "h.f64.box") ||
    al_equal(opstr, "l.alloc") ||
    al_equal(opstr, "l.alloc.fill") ||
    al_equal(opstr, "l.tag"));
}

/// Fresh-allocating runtime calls (results never alias an input)
[[nodiscard]] AlVal xa_air_v_unique_alloc_rt_p(auto cname) {
  return (al_equal(cname, "rt_b_map_put") ||
    al_equal(cname, "rt_b_vec_set") ||
    al_equal(cname, "rt_b_vec") ||
    al_equal(cname, "rt_b_vec_make") ||
    al_equal(cname, "rt_b_vecx_append") ||
    al_equal(cname, "rt_b_vecx_push") ||
    al_equal(cname, "rt_b_vecx_sub") ||
    al_equal(cname, "rt_b_vecx_take") ||
    al_equal(cname, "rt_b_vecx_drop") ||
    al_equal(cname, "rt_b_vecx_tail") ||
    al_equal(cname, "rt_b_list_to_vec") ||
    al_equal(cname, "rt_b_f64_vec_make") ||
    al_equal(cname, "rt_str_append2") ||
    al_equal(cname, "rt_b_string_append") ||
    al_equal(cname, "rt_f64_box"));
}

/// In-place FBIP runtime calls: may only produce unique when marked consuming (reuse)
[[nodiscard]] AlVal xa_air_v_fbip_rt_p(auto cname) {
  return (al_equal(cname, "rt_fbip_map_put") ||
    al_equal(cname, "rt_fbip_vec_set") ||
    al_equal(cname, "rt_fbip_reverse"));
}

/// Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse.
[[nodiscard]] AlVal xa_air_v_reuse_attr_p(auto attrs) {
  const auto rattr = xa_air_v_get_attr(attrs, "reuse");
  return al_or(
    ((!al_is_null(rattr)) && (!al_is_null(al_tail(rattr)))),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_in_list_p("reuse", attrs),
        [&]() -> AlVal {
          return xa_air_v_in_list_p(al_sym("reuse"), attrs);
        }
      );
    }
  );
}

/// Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result.
[[nodiscard]] AlVal xa_air_v_unique_alloc_inst_p(auto opstr, auto args, auto attrs) {
  return al_or(
    xa_air_v_unique_alloc_op_p(opstr),
    [&]() -> AlVal {
      return al_and(
        al_equal(opstr, "call.rt"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto cn = xa_air_v_callee_name(args);
            return al_and(
              al_is_str(cn),
              [&]() -> AlVal {
                return al_or(
                  xa_air_v_unique_alloc_rt_p(cn),
                  [&]() -> AlVal {
                    return al_and(xa_air_v_fbip_rt_p(cn), [&]() -> AlVal { return xa_air_v_reuse_attr_p(attrs); });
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

/// Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation.
[[nodiscard]] AlVal xa_air_v_unique_def_ok_p(auto e, auto blocks) {
  const auto def_op = al_str(al_nth(int64_t{5}, e));
  if (al_truthy(xa_air_v_unique_alloc_op_p(def_op))) {
    return true;
  } else if (al_equal(def_op, "call.rt") && (!al_is_null(blocks))) {
    const auto b = al_nth(int64_t{3}, e);
    const auto i = al_nth(int64_t{4}, e);
    if ((b >= int64_t{0}) && (b < xa_air_v_nblks(blocks))) {
      const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
      if ((i >= int64_t{0}) && (i < xa_air_v_ninsts(insts))) {
        const auto ins = xa_air_v_inst_at(insts, i);
        return xa_air_v_unique_alloc_inst_p(def_op, xa_air_inst_args(ins), xa_air_inst_attrs(ins));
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

/// Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops.
[[nodiscard]] AlVal xa_air_v_check_unique_const_valtbl_blks(auto vnames, auto valtbl, auto blocks, auto fn_name, auto errs) {
  if (al_is_null(vnames)) {
    return errs;
  } else {
    const auto vn = al_head(vnames);
    const auto e = xa_air_v_val_entry(vn, valtbl);
    if (al_is_null(e)) {
      return xa_air_v_check_unique_const_valtbl_blks(al_tail(vnames), valtbl, blocks, fn_name, errs);
    } else {
      const auto facts = al_nth(int64_t{2}, e);
      const auto def_op = al_str(al_nth(int64_t{5}, e));
      if (al_truthy(xa_air_v_has_fact_p(facts, "unique"))) {
        if (al_equal(def_op, "h.const") ||
          al_equal(def_op, "imm-data") ||
          al_equal(def_op, "h.refine")) {
          return xa_air_v_check_unique_const_valtbl_blks(
            al_tail(vnames),
            valtbl,
            blocks,
            fn_name,
            xa_air_v_push_err(
              errs,
              fn_name,
              nullptr,
              nullptr,
              xa_cat3("Illegal unique fact on ", def_op, al_cat(" value ", al_str(vn)))
            )
          );
        } else if (al_equal(def_op, "param")) {
          if (al_nth(int64_t{3}, e) <= int64_t{0}) {
            return xa_air_v_check_unique_const_valtbl_blks(
              al_tail(vnames),
              valtbl,
              blocks,
              fn_name,
              xa_air_v_push_err(
                errs,
                fn_name,
                nullptr,
                nullptr,
                al_cat("Illegal unique fact on param value ", al_str(vn))
              )
            );
          } else {
            return xa_air_v_check_unique_const_valtbl_blks(al_tail(vnames), valtbl, blocks, fn_name, errs);
          }
        } else if (!(al_truthy(xa_air_v_unique_def_ok_p(e, blocks)))) {
          return xa_air_v_check_unique_const_valtbl_blks(
            al_tail(vnames),
            valtbl,
            blocks,
            fn_name,
            xa_air_v_push_err(
              errs,
              fn_name,
              nullptr,
              nullptr,
              xa_cat3(
                "Illegal unique fact on non-allocating op ",
                def_op,
                al_cat(" value ", al_str(vn))
              )
            )
          );
        } else {
          return xa_air_v_check_unique_const_valtbl_blks(al_tail(vnames), valtbl, blocks, fn_name, errs);
        }
      } else {
        return xa_air_v_check_unique_const_valtbl_blks(al_tail(vnames), valtbl, blocks, fn_name, errs);
      }
    }
  }
}

/// Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup.
[[nodiscard]] AlVal xa_air_v_check_unique_const_valtbl(auto vnames, auto valtbl, auto fn_name, auto errs) {
  return xa_air_v_check_unique_const_valtbl_blks(vnames, valtbl, nullptr, fn_name, errs);
}

/// Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking.
[[nodiscard]] AlVal xa_air_v_mem_op_p(auto opstr) {
  return (al_equal(opstr, "l.load") ||
    al_equal(opstr, "l.load.imm") ||
    al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.wb") ||
    al_equal(opstr, "v.load") ||
    al_equal(opstr, "v.store") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd"));
}

/// Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type.
[[nodiscard]] AlVal xa_air_v_mem_operands(auto args) {
  if (al_is_null(args)) {
    return al_list(nullptr, nullptr, nullptr, nullptr);
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))) {
    return al_list(
      xa_air_v_op_arg1(al_head(args)),
      al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; }),
      al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
      al_if(al_is_pair(al_tail(al_tail(al_tail(args)))), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; })
    );
  } else {
    return al_list(
      nullptr,
      al_head(args),
      al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; }),
      al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; })
    );
  }
}

/// Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
/// refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
/// disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
/// reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
/// contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
/// no layout is known.
[[nodiscard]] AlVal xa_air_v_offset_window(auto bname, auto valtbl, auto blocks) {
  const auto kf = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, AlMap{}, int64_t{0});
  if (al_is_null(kf)) {
    return nullptr;
  } else {
    const auto kname = al_tail(kf);
    const auto kinfo = xa_air_kind_info(kname);
    if (al_is_null(kinfo)) {
      return nullptr;
    } else {
      const auto tf = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, AlMap{}, int64_t{0});
      const auto tg = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return al_tail(tf); });
      if ((!al_is_int(tg)) || (tg == al_nth(int64_t{1}, kinfo))) {
        return al_list(
          kname,
          al_nth(int64_t{1}, kinfo),
          al_nth(int64_t{2}, kinfo),
          al_nth(int64_t{3}, kinfo),
          al_nth(int64_t{4}, kinfo)
        );
      } else if ((tg >= int64_t{1}) && (tg <= int64_t{6})) {
        return al_list(
          al_cat(kname, al_cat(" refined to tag ", al_str(tg))),
          tg,
          (int64_t{0} - tg),
          (int64_t{0} - tg),
          nullptr
        );
      } else {
        return al_list(
          al_cat(kname, al_cat(" refined to non-pointer tag ", al_str(tg))),
          tg,
          int64_t{0},
          int64_t{-8},
          nullptr
        );
      }
    }
  }
}

/// Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width.
[[nodiscard]] AlVal xa_air_v_check_const_offset(auto opstr, auto args, auto valtbl, auto blocks, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(xa_air_v_mem_op_p(opstr))) {
    return errs;
  } else {
    const auto mops = xa_air_v_mem_operands(args);
    const auto mty = al_nth(int64_t{0}, mops);
    const auto base_op = al_nth(int64_t{1}, mops);
    const auto off_op = al_nth(int64_t{2}, mops);
    if (al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(off_op), al_sym("imm-i"))) {
      const auto bname = xa_air_v_op_arg1(base_op);
      const auto bty = xa_air_v_val_type(bname, valtbl);
      const auto off = xa_air_v_op_arg1(off_op);
      const auto win = xa_air_v_offset_window(bname, valtbl, blocks);
      if (al_is_null(win)) {
        return errs;
      } else {
        const auto kname = al_nth(int64_t{0}, win);
        const auto tag = al_nth(int64_t{1}, win);
        const auto min_off = al_nth(int64_t{2}, win);
        const auto max_off = al_nth(int64_t{3}, win);
        const auto var_p = al_nth(int64_t{4}, win);
        const auto tb = al_if(al_is_null(mty), [&]() { return int64_t{8}; }, [&]() { return xa_air_type_bytes(mty); });
        const auto w = al_if((tb > int64_t{0}), [&]() { return tb; }, [&]() { return int64_t{8}; });
        const auto lo = al_if(al_truthy(xa_air_v_type_is_p(bty, "ptr")), [&]() { return (min_off + tag); }, [&]() { return min_off; });
        const auto hi_end = al_if(al_truthy(xa_air_v_type_is_p(bty, "ptr")), [&]() { return ((max_off + tag) + int64_t{8}); }, [&]() { return (max_off + int64_t{8}); });
        if ((off < lo) || (al_is_null(var_p) && ((off + w) > hi_end))) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat5(
              "Constant offset ",
              al_str(off),
              " (width ",
              al_str(w),
              xa_cat5(
                ") out of bounds for kind ",
                al_str(kname),
                " [",
                al_str(lo),
                al_cat("..", al_cat(al_str((hi_end - w)), "]"))
              )
            )
          );
        } else {
          return errs;
        }
      }
    } else {
      return errs;
    }
  }
}

/// Extracts the thread-context slot name string from a symbol, string, or kind immediate operand.
[[nodiscard]] AlVal xa_air_v_tc_slot_name(auto slot_op) {
  const auto stag = xa_air_v_op_tag(slot_op);
  if (al_eq(stag, al_sym("imm-sym")) ||
    al_eq(stag, al_sym("imm-str")) ||
    al_eq(stag, al_sym("imm-kind"))) {
    return al_str(xa_air_v_op_arg1(slot_op));
  } else if (al_is_str(slot_op) || al_is_sym(slot_op)) {
    return al_str(slot_op);
  } else {
    return nullptr;
  }
}

/// Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index).
[[nodiscard]] AlVal xa_air_v_check_tc_idx(auto idx_op, auto opstr, auto sname, auto qwords, auto priv_p, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto ity = xa_air_v_op_type(idx_op, valtbl);
  const auto e0 = [&]() -> AlVal {
    if (al_truthy(xa_air_v_type_is_p(ity, "i64"))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " index must have type i64")
      );
    }
  }();
  if (qwords == int64_t{1}) {
    return xa_air_v_push_err(
      e0,
      fn_name,
      blk_name,
      src,
      al_cat(opstr, al_cat(" indexed form not allowed on scalar slot ", sname))
    );
  } else if (al_eq(xa_air_v_op_tag(idx_op), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(idx_op);
    if ((k < int64_t{0}) || (k >= qwords)) {
      return xa_air_v_push_err(
        e0,
        fn_name,
        blk_name,
        src,
        xa_cat4(opstr, " index out of bounds for TC slot ", sname, al_cat(": ", al_str(k)))
      );
    } else {
      return e0;
    }
  } else if (al_is_null(priv_p)) {
    return xa_air_v_push_err(
      e0,
      fn_name,
      blk_name,
      src,
      al_cat(opstr, " dynamic TC index requires privileged module")
    );
  } else {
    return e0;
  }
}

/// Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads).
[[nodiscard]] AlVal xa_air_v_ptr_mem_load_op_p(auto opstr) {
  return (al_equal(opstr, "l.load") ||
    al_equal(opstr, "l.load.imm") ||
    al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc") ||
    al_equal(opstr, "l.loadx") ||
    al_equal(opstr, "l.tc.load") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd"));
}

/// Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores).
[[nodiscard]] AlVal xa_air_v_ptr_mem_store_op_p(auto opstr) {
  return (al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.storex") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.tc.store") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd"));
}

/// Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty.
[[nodiscard]] AlVal xa_air_v_last_arg(auto args) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else if (al_is_null(al_tail(args))) {
    return al_head(args);
  } else {
    return xa_air_v_last_arg(al_tail(args));
  }
}

/// True when any instruction destination is declared with type `ptr`.
[[nodiscard]] AlVal xa_air_v_any_ptr_dst_p(auto dsts) {
  if (al_is_null(dsts)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_head(dsts)), "ptr"))) {
    return true;
  } else {
    return xa_air_v_any_ptr_dst_p(al_tail(dsts));
  }
}

/// Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
/// outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
[[nodiscard]] AlVal xa_air_v_check_ptr_mem(auto opstr, auto args, auto dsts, auto valtbl, auto priv_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_truthy(priv_p) ||
    (!(al_truthy(xa_air_v_ptr_mem_load_op_p(opstr)) ||
      al_truthy(xa_air_v_ptr_mem_store_op_p(opstr))))) {
    return errs;
  } else {
    const auto mty = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto ld_ptr = al_and(
      xa_air_v_ptr_mem_load_op_p(opstr),
      [&]() -> AlVal {
        return xa_air_v_any_ptr_dst_p(dsts);
      }
    );
    const auto st_ptr = al_and(
      xa_air_v_ptr_mem_store_op_p(opstr),
      [&]() -> AlVal {
        return xa_air_v_type_is_p(xa_air_v_op_type(xa_air_v_last_arg(args), valtbl), "ptr");
      }
    );
    if (al_truthy(xa_air_v_type_is_p(mty, "ptr")) || al_truthy(ld_ptr) || al_truthy(st_ptr)) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)")
      );
    } else {
      return errs;
    }
  }
}

/// Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
/// Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
[[nodiscard]] AlVal xa_air_v_check_tc_op(auto opstr, auto args, auto dsts, auto valtbl, auto priv_p, auto fn_name, auto blk_name, auto src, auto errs) {
  if (!(al_equal(opstr, "l.tc.load") || al_equal(opstr, "l.tc.store"))) {
    return errs;
  } else {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto slot_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto sname = xa_air_v_tc_slot_name(slot_op);
    const auto sinfo = al_if(al_is_null(sname), [&]() { return nullptr; }, [&]() { return xa_air_tc_slot_info(sname); });
    if (al_is_null(sinfo)) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat("Unknown or invalid TC slot in ", al_cat(opstr, al_cat(": ", al_format_sexp(slot_op))))
      );
    } else {
      const auto scanned_p = al_nth(int64_t{1}, sinfo);
      const auto qwords = xa_air_tc_slot_qwords(sname);
      const auto nrem = xa_list_len(rem);
      const auto read_sandbox_p = al_and(
        al_equal(sname, "sandbox"),
        [&]() -> AlVal {
          return al_and(
            al_equal(opstr, "l.tc.load"),
            [&]() -> AlVal {
              return al_and(
                (nrem == int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(dsts),
                    [&]() -> AlVal {
                      return xa_air_v_type_is_p(xa_air_v_dst_type(al_head(dsts)), "i64");
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto ep = [&]() -> AlVal {
        if (al_is_null(priv_p) &&
          al_is_null(xa_air_tc_slot_public_p(sname)) &&
          al_is_null(read_sandbox_p)) {
          return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("l.tc.load/store on privileged TC slot requires privileged module: ", sname)
          );
        } else {
          return errs;
        }
      }();
      if (al_equal(opstr, "l.tc.load")) {
        const auto e1 = al_if(al_equal(xa_list_len(dsts), int64_t{1}), [&]() { return ep; }, [&]() { return xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.load must have 1 dst"); });
        const auto e2 = [&]() -> AlVal {
          if (al_is_pair(dsts)) {
            const auto dty = xa_air_v_dst_type(al_head(dsts));
            const auto ea = [&]() -> AlVal {
              if ((!(al_truthy(xa_air_v_type_is_p(dty, "ptr")))) &&
                (al_is_null(mty) || al_truthy(xa_air_type_eq_p(dty, mty)))) {
                return e1;
              } else {
                return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tc.load dst type mismatches imm-type");
              }
            }();
            if (al_truthy(scanned_p) && al_is_null(xa_air_v_type_is_p(dty, "val"))) {
              return xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                al_cat("GC-scanned TC slot ", al_cat(sname, " requires val dst"))
              );
            } else {
              return ea;
            }
          } else {
            return e1;
          }
        }();
        if (nrem == int64_t{1}) {
          return e2;
        } else if (nrem == int64_t{2}) {
          return xa_air_v_check_tc_idx(
            al_nth(int64_t{1}, rem),
            opstr,
            sname,
            qwords,
            priv_p,
            valtbl,
            fn_name,
            blk_name,
            src,
            e2
          );
        } else {
          return xa_air_v_push_err(e2, fn_name, blk_name, src, "Malformed l.tc.load operands");
        }
      } else {
        const auto e0 = al_if(al_is_null(dsts), [&]() { return ep; }, [&]() { return xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.store cannot have dsts"); });
        if (nrem == int64_t{2}) {
          const auto val_op = al_nth(int64_t{1}, rem);
          const auto vty = xa_air_v_op_type(val_op, valtbl);
          const auto e1 = [&]() -> AlVal {
            if ((!al_is_null(vty)) &&
              (!(al_truthy(xa_air_v_type_is_p(vty, "ptr")))) &&
              (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
              return e0;
            } else {
              return xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                "l.tc.store value type mismatches imm-type"
              );
            }
          }();
          if (al_truthy(scanned_p) && (al_is_null(vty) || al_is_null(xa_air_v_type_is_p(vty, "val")))) {
            return xa_air_v_push_err(
              e1,
              fn_name,
              blk_name,
              src,
              xa_cat4(
                "Cannot store non-val type ",
                al_format_sexp(vty),
                " into GC-scanned TC slot ",
                sname
              )
            );
          } else {
            return e1;
          }
        } else if (nrem == int64_t{3}) {
          const auto idx_op = al_nth(int64_t{1}, rem);
          const auto val_op = al_nth(int64_t{2}, rem);
          const auto vty = xa_air_v_op_type(val_op, valtbl);
          const auto e1 = xa_air_v_check_tc_idx(
            idx_op,
            opstr,
            sname,
            qwords,
            priv_p,
            valtbl,
            fn_name,
            blk_name,
            src,
            e0
          );
          const auto e2 = [&]() -> AlVal {
            if ((!al_is_null(vty)) &&
              (!(al_truthy(xa_air_v_type_is_p(vty, "ptr")))) &&
              (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
              return e1;
            } else {
              return xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                "l.tc.store value type mismatches imm-type"
              );
            }
          }();
          if (al_truthy(scanned_p) && (al_is_null(vty) || al_is_null(xa_air_v_type_is_p(vty, "val")))) {
            return xa_air_v_push_err(
              e2,
              fn_name,
              blk_name,
              src,
              xa_cat4(
                "Cannot store non-val type ",
                al_format_sexp(vty),
                " into GC-scanned TC slot ",
                sname
              )
            );
          } else {
            return e2;
          }
        } else {
          return xa_air_v_push_err(e0, fn_name, blk_name, src, "Malformed l.tc.store operands");
        }
      }
    }
  }
}

/// Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op.
[[nodiscard]] AlVal xa_air_v_atomic_ord_bad_p(auto opstr, auto ostr) {
  if (al_truthy(xa_air_io_ord_p(ostr))) {
    return (!(al_equal(opstr, "l.fence")));
  } else if (al_equal(opstr, "l.load.acq")) {
    return (al_equal(ostr, "rel") ||
      al_equal(ostr, "release") ||
      al_equal(ostr, "acqrel") ||
      al_equal(ostr, "acq_rel") ||
      al_equal(ostr, "rlx") ||
      al_equal(ostr, "relaxed"));
  } else if (al_equal(opstr, "l.load.sc")) {
    return (al_equal(ostr, "rel") ||
      al_equal(ostr, "release") ||
      al_equal(ostr, "acqrel") ||
      al_equal(ostr, "acq_rel") ||
      al_equal(ostr, "acq") ||
      al_equal(ostr, "acquire") ||
      al_equal(ostr, "rlx") ||
      al_equal(ostr, "relaxed"));
  } else if (al_equal(opstr, "l.store.rel")) {
    return (al_equal(ostr, "acq") ||
      al_equal(ostr, "acquire") ||
      al_equal(ostr, "acqrel") ||
      al_equal(ostr, "acq_rel") ||
      al_equal(ostr, "rlx") ||
      al_equal(ostr, "relaxed"));
  } else if (al_equal(opstr, "l.store.sc")) {
    return (al_equal(ostr, "acq") ||
      al_equal(ostr, "acquire") ||
      al_equal(ostr, "acqrel") ||
      al_equal(ostr, "acq_rel") ||
      al_equal(ostr, "rel") ||
      al_equal(ostr, "release") ||
      al_equal(ostr, "rlx") ||
      al_equal(ostr, "relaxed"));
  } else if (al_equal(opstr, "l.fence")) {
    return (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed"));
  } else {
    return nullptr;
  }
}

/// Extracts the byte-offset operand from an atomic memory instruction's remaining arguments.
[[nodiscard]] AlVal xa_air_v_atomic_off_op(auto opstr, auto rem) {
  const auto n = xa_list_len(rem);
  if (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")) {
    if (n >= int64_t{2}) {
      return al_nth(int64_t{1}, rem);
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd")) {
    if (n >= int64_t{3}) {
      return al_nth(int64_t{1}, rem);
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.cas")) {
    if (n >= int64_t{4}) {
      return al_nth(int64_t{1}, rem);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause.
[[nodiscard]] AlVal xa_air_v_atomic_needs_ord_p(auto opstr) {
  return (al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd") ||
    al_equal(opstr, "l.fence"));
}

/// Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain.
[[nodiscard]] AlVal xa_air_v_val_tag_num(auto bname, auto valtbl, auto blocks) {
  const auto th = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, AlMap{}, int64_t{0});
  if (!al_is_null(th)) {
    return al_tail(th);
  } else {
    const auto kh = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, AlMap{}, int64_t{0});
    if (al_is_null(kh)) {
      return nullptr;
    } else {
      const auto ki = xa_air_kind_info(al_tail(kh));
      if (al_is_null(ki)) {
        return nullptr;
      } else {
        return al_nth(int64_t{1}, ki);
      }
    }
  }
}

/// Resolves the order attribute or the legacy positional fence operand, returning an attribute pair.
[[nodiscard]] AlVal xa_air_v_explicit_ord(auto opstr, auto args, auto attrs) {
  const auto oa1 = xa_air_v_get_attr(attrs, "ord");
  const auto oa2 = al_if(al_is_null(oa1), [&]() { return xa_air_v_get_attr(attrs, "ordering"); }, [&]() { return oa1; });
  if (al_is_null(oa2) &&
    al_equal(opstr, "l.fence") &&
    al_is_pair(args) &&
    (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) ||
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-str")))) {
    return al_cons(true, xa_air_v_op_arg1(al_head(args)));
  } else {
    return oa2;
  }
}

/// Returns the hardware I/O fence order for both canonical attributes and positional spelling.
[[nodiscard]] AlVal xa_air_v_io_fence_ord(auto args, auto attrs) {
  const auto oa = xa_air_v_explicit_ord("l.fence", args, attrs);
  const auto ord = al_if(al_is_null(oa), [&]() { return nullptr; }, [&]() { return al_str(al_tail(oa)); });
  if (al_truthy(xa_air_io_ord_p(ord))) {
    return ord;
  } else {
    return nullptr;
  }
}

/// Count both spellings so extra ordering clauses cannot be silently ignored.
[[nodiscard]] AlVal xa_air_v_ord_attr_count(auto attrs) {
  return al_fx_add(xa_air_v_count_tag(attrs, "ord", int64_t{0}), xa_air_v_count_tag(attrs, "ordering", int64_t{0}));
}

/// Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers).
[[nodiscard]] AlVal xa_air_v_check_atomic(auto opstr, auto flags, auto args, auto attrs, auto valtbl, auto blocks, auto fn_name, auto blk_name, auto src, auto errs) {
  if ((flags & int64_t{8}) == int64_t{0}) {
    if (al_is_pair(attrs) && (xa_air_v_ord_attr_count(attrs) > int64_t{0})) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        "Ordering attributes are only valid on atomic ops and l.fence"
      );
    } else {
      return errs;
    }
  } else {
    const auto ord_cnt = xa_air_v_ord_attr_count(attrs);
    const auto e0 = [&]() -> AlVal {
      if (ord_cnt > int64_t{1}) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Duplicate ord attribute on atomic op ", opstr)
        );
      } else if (al_equal(opstr, "l.fence") && al_is_pair(args) && (ord_cnt > int64_t{0})) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "l.fence cannot mix a positional ordering and an ordering attribute"
        );
      } else {
        return errs;
      }
    }();
    const auto oa = xa_air_v_explicit_ord(opstr, args, attrs);
    const auto e1 = [&]() -> AlVal {
      if (al_is_null(oa)) {
        if (al_truthy(xa_air_v_atomic_needs_ord_p(opstr))) {
          return xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            al_cat("Atomic op ", al_cat(opstr, " requires explicit ordering (ord ...)"))
          );
        } else {
          return e0;
        }
      } else {
        const auto ord = al_tail(oa);
        if (al_is_null(xa_air_ord_valid_p(ord))) {
          return xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            al_cat("Invalid atomic ordering ", al_format_sexp(ord))
          );
        } else if (al_truthy(xa_air_v_atomic_ord_bad_p(opstr, al_str(ord)))) {
          return xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            xa_cat4("Illegal ordering ", al_str(ord), " for atomic op ", opstr)
          );
        } else {
          return e0;
        }
      }
    }();
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto tb = al_if(al_is_null(mty), [&]() { return int64_t{8}; }, [&]() { return xa_air_type_bytes(mty); });
    const auto align = al_if((tb > int64_t{0}), [&]() { return tb; }, [&]() { return int64_t{8}; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto base_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto off_op = xa_air_v_atomic_off_op(opstr, rem);
    if (al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(off_op), al_sym("imm-i"))) {
      const auto bname = xa_air_v_op_arg1(base_op);
      const auto bty = xa_air_v_val_type(bname, valtbl);
      const auto off = xa_air_v_op_arg1(off_op);
      if (al_truthy(xa_air_v_type_is_p(bty, "ptr"))) {
        if (!(al_mod(off, align) == int64_t{0})) {
          return xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            xa_cat5(
              "Misaligned atomic offset ",
              al_str(off),
              " (align ",
              al_str(align),
              al_cat(") on ptr in ", opstr)
            )
          );
        } else {
          return e1;
        }
      } else if (al_truthy(xa_air_v_type_is_p(bty, "val"))) {
        const auto tg = xa_air_v_val_tag_num(bname, valtbl, blocks);
        if (al_is_null(tg)) {
          return xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            al_cat("Atomic op on val base without known tag/kind in ", opstr)
          );
        } else if (!(al_mod((off + tg), align) == int64_t{0})) {
          return xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            xa_cat5(
              "Misaligned atomic offset ",
              al_str(off),
              " (tag ",
              al_str(tg),
              al_cat(", align ", al_cat(al_str(align), al_cat(") on val in ", opstr)))
            )
          );
        } else {
          return e1;
        }
      } else {
        return e1;
      }
    } else {
      return e1;
    }
  }
}

/// Verifies that every operand in a list has the exact expected AIR type.
[[nodiscard]] AlVal xa_air_v_check_all_args_type(auto args, auto expected, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(args)) {
    return errs;
  } else {
    const auto aty = xa_air_v_op_type(al_head(args), valtbl);
    if ((!al_is_null(aty)) && al_truthy(xa_air_type_eq_p(aty, expected))) {
      return xa_air_v_check_all_args_type(
        al_tail(args),
        expected,
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        errs
      );
    } else {
      return xa_air_v_check_all_args_type(
        al_tail(args),
        expected,
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat5(
            opstr,
            " expects arg of type ",
            al_format_sexp(expected),
            ", got ",
            al_format_sexp(aty)
          )
        )
      );
    }
  }
}

/// Verifies that every operand in a list has an unboxed raw integer type (i8..i64).
[[nodiscard]] AlVal xa_air_v_check_all_args_raw_int(auto args, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(args)) {
    return errs;
  } else {
    const auto aty = xa_air_v_op_type(al_head(args), valtbl);
    if ((!al_is_null(aty)) && al_truthy(xa_air_v_raw_int_type_p(aty))) {
      return xa_air_v_check_all_args_raw_int(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        errs
      );
    } else {
      return xa_air_v_check_all_args_raw_int(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(opstr, " expects raw integer arg, got ", al_format_sexp(aty), "")
        )
      );
    }
  }
}

/// Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons.
[[nodiscard]] AlVal xa_air_v_check_all_args_int_or_ptr(auto args, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(args)) {
    return errs;
  } else {
    const auto aty = xa_air_v_op_type(al_head(args), valtbl);
    if ((!al_is_null(aty)) &&
      (al_truthy(xa_air_v_raw_int_type_p(aty)) || al_truthy(xa_air_v_type_is_p(aty, "ptr")))) {
      return xa_air_v_check_all_args_int_or_ptr(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        errs
      );
    } else {
      return xa_air_v_check_all_args_int_or_ptr(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(opstr, " expects raw integer or ptr arg, got ", al_format_sexp(aty), "")
        )
      );
    }
  }
}

/// Checks direct call argument count and types against the callee function's declared parameters.
[[nodiscard]] AlVal xa_air_v_check_call_sig_args(auto cargs, auto fparams, auto idx, auto cname, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(cargs) && al_is_null(fparams)) {
    return errs;
  } else if (al_is_null(cargs) || al_is_null(fparams)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      xa_cat4(opstr, " to ", cname, " arity mismatch")
    );
  } else {
    const auto aty = xa_air_v_op_type(al_head(cargs), valtbl);
    const auto pty = xa_air_v_param_type(al_head(fparams));
    const auto e1 = [&]() -> AlVal {
      if ((!al_is_null(aty)) && (!al_is_null(pty)) && al_truthy(xa_air_type_eq_p(aty, pty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat5(
            opstr,
            " to ",
            cname,
            " arg #",
            xa_cat3(al_str(idx), " type mismatch: expected ", al_format_sexp(pty))
          )
        );
      }
    }();
    return xa_air_v_check_call_sig_args(
      al_tail(cargs),
      al_tail(fparams),
      al_fx_add(idx, int64_t{1}),
      cname,
      valtbl,
      fn_name,
      blk_name,
      src,
      opstr,
      e1
    );
  }
}

/// Checks direct call destination count and types against the callee function's declared return types.
[[nodiscard]] AlVal xa_air_v_check_call_sig_rets(auto dsts, auto frets, auto idx, auto cname, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(dsts) && al_is_null(frets)) {
    return errs;
  } else if (al_is_null(dsts) || al_is_null(frets)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      xa_cat4(opstr, " to ", cname, " return arity mismatch")
    );
  } else {
    const auto dty = xa_air_v_dst_type(al_head(dsts));
    const auto rty = al_head(frets);
    const auto e1 = [&]() -> AlVal {
      if ((!al_is_null(dty)) && (!al_is_null(rty)) && al_truthy(xa_air_type_eq_p(dty, rty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat5(
            opstr,
            " to ",
            cname,
            " ret #",
            xa_cat3(al_str(idx), " type mismatch: expected ", al_format_sexp(rty))
          )
        );
      }
    }();
    return xa_air_v_check_call_sig_rets(
      al_tail(dsts),
      al_tail(frets),
      al_fx_add(idx, int64_t{1}),
      cname,
      fn_name,
      blk_name,
      src,
      opstr,
      e1
    );
  }
}

/// Verifies that a tail-callee's return type list matches the enclosing caller's return signature.
[[nodiscard]] AlVal xa_air_v_check_type_lists_match(auto t1, auto t2, auto idx, auto cname, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(t1) && al_is_null(t2)) {
    return errs;
  } else if (al_is_null(t1) || al_is_null(t2)) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      xa_cat4(opstr, " to ", cname, " return arity does not match caller")
    );
  } else {
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_eq_p(al_head(t1), al_head(t2)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat5(
            opstr,
            " to ",
            cname,
            " ret #",
            al_cat(al_str(idx), " does not match caller return type")
          )
        );
      }
    }();
    return xa_air_v_check_type_lists_match(
      al_tail(t1),
      al_tail(t2),
      al_fx_add(idx, int64_t{1}),
      cname,
      fn_name,
      blk_name,
      src,
      opstr,
      e1
    );
  }
}

/// Verifies that syscall arguments passed to l.sys are all i64 or ptr.
[[nodiscard]] AlVal xa_air_v_check_all_args_i64_or_ptr(auto args, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(args)) {
    return errs;
  } else {
    const auto aty = xa_air_v_op_type(al_head(args), valtbl);
    if ((!al_is_null(aty)) &&
      (al_truthy(xa_air_v_type_is_p(aty, "i64")) || al_truthy(xa_air_v_type_is_p(aty, "ptr")))) {
      return xa_air_v_check_all_args_i64_or_ptr(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        errs
      );
    } else {
      return xa_air_v_check_all_args_i64_or_ptr(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4(opstr, " expects i64 or ptr arg, got ", al_format_sexp(aty), "")
        )
      );
    }
  }
}

/// Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions.
[[nodiscard]] AlVal xa_air_v_known_sys_p(auto sname) {
  return (al_equal(sname, "read") ||
    al_equal(sname, "write") ||
    al_equal(sname, "open") ||
    al_equal(sname, "close") ||
    al_equal(sname, "stat") ||
    al_equal(sname, "fstat") ||
    al_equal(sname, "lstat") ||
    al_equal(sname, "poll") ||
    al_equal(sname, "lseek") ||
    al_equal(sname, "mmap") ||
    al_equal(sname, "mprotect") ||
    al_equal(sname, "munmap") ||
    al_equal(sname, "madvise") ||
    al_equal(sname, "mlock") ||
    al_equal(sname, "brk") ||
    al_equal(sname, "rt_sigaction") ||
    al_equal(sname, "ioctl") ||
    al_equal(sname, "pread64") ||
    al_equal(sname, "pwrite64") ||
    al_equal(sname, "pipe") ||
    al_equal(sname, "sched_yield") ||
    al_equal(sname, "dup") ||
    al_equal(sname, "dup2") ||
    al_equal(sname, "nanosleep") ||
    al_equal(sname, "getpid") ||
    al_equal(sname, "socket") ||
    al_equal(sname, "connect") ||
    al_equal(sname, "accept") ||
    al_equal(sname, "sendto") ||
    al_equal(sname, "recvfrom") ||
    al_equal(sname, "shutdown") ||
    al_equal(sname, "bind") ||
    al_equal(sname, "listen") ||
    al_equal(sname, "setsockopt") ||
    al_equal(sname, "getsockopt") ||
    al_equal(sname, "clone") ||
    al_equal(sname, "fork") ||
    al_equal(sname, "execve") ||
    al_equal(sname, "exit") ||
    al_equal(sname, "wait4") ||
    al_equal(sname, "waitid") ||
    al_equal(sname, "kill") ||
    al_equal(sname, "setpgid") ||
    al_equal(sname, "fcntl") ||
    al_equal(sname, "flock") ||
    al_equal(sname, "fsync") ||
    al_equal(sname, "fdatasync") ||
    al_equal(sname, "ftruncate") ||
    al_equal(sname, "fallocate") ||
    al_equal(sname, "getcwd") ||
    al_equal(sname, "chdir") ||
    al_equal(sname, "rename") ||
    al_equal(sname, "mkdir") ||
    al_equal(sname, "rmdir") ||
    al_equal(sname, "unlink") ||
    al_equal(sname, "readlink") ||
    al_equal(sname, "chmod") ||
    al_equal(sname, "umask") ||
    al_equal(sname, "getrlimit") ||
    al_equal(sname, "getuid") ||
    al_equal(sname, "getgid") ||
    al_equal(sname, "geteuid") ||
    al_equal(sname, "getegid") ||
    al_equal(sname, "getppid") ||
    al_equal(sname, "arch_prctl") ||
    al_equal(sname, "gettid") ||
    al_equal(sname, "futex") ||
    al_equal(sname, "getdents64") ||
    al_equal(sname, "clock_gettime") ||
    al_equal(sname, "exit_group") ||
    al_equal(sname, "openat") ||
    al_equal(sname, "mkdirat") ||
    al_equal(sname, "newfstatat") ||
    al_equal(sname, "unlinkat") ||
    al_equal(sname, "readlinkat") ||
    al_equal(sname, "renameat") ||
    al_equal(sname, "fchmodat") ||
    al_equal(sname, "ppoll") ||
    al_equal(sname, "dup3") ||
    al_equal(sname, "pipe2") ||
    al_equal(sname, "renameat2") ||
    al_equal(sname, "getrandom") ||
    al_equal(sname, "statx") ||
    al_equal(sname, "prctl") ||
    al_equal(sname, "accept4") ||
    al_equal(sname, "prlimit64") ||
    al_equal(sname, "seccomp") ||
    al_equal(sname, "close_range") ||
    al_equal(sname, "fchmod") ||
    al_equal(sname, "io_uring_setup") ||
    al_equal(sname, "io_uring_enter"));
}

/// Checks whether an operand refers to static imm-data or an immutable SSA value.
[[nodiscard]] AlVal xa_air_v_op_immutable_p(auto op, auto valtbl, auto blocks) {
  return al_or(
    al_eq(xa_air_v_op_tag(op), al_sym("imm-data")),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(op), al_sym("var")),
        [&]() -> AlVal {
          return xa_air_v_val_immutable_p(xa_air_v_op_arg1(op), valtbl, blocks);
        }
      );
    }
  );
}

/// Selects the memory typing checker for loads, stores, and barriered stores.
[[nodiscard]] bool xa_air_v_typing_mem_op_p(auto opstr) {
  return (al_equal(opstr, "l.load") ||
    al_equal(opstr, "l.load.imm") ||
    al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc") ||
    al_equal(opstr, "l.loadx") ||
    al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.storex") ||
    al_equal(opstr, "l.store.wb"));
}

/// Memory loads, stores, and write-barrier stores.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_mem(auto inst, auto valtbl, auto blocks, auto data_map, [[maybe_unused]] auto fn_map, auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.load") ||
    al_equal(opstr, "l.load.imm") ||
    al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto base_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto off_op = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
    const auto bty = xa_air_v_op_type(base_op, valtbl);
    const auto oty = xa_air_v_op_type(off_op, valtbl);
    const auto e1 = al_if((ndsts == int64_t{1}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " requires 1 dst")); });
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " dst type mismatches imm-type")
        );
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e2;
      } else {
        return xa_air_v_push_err(e2, fn_name, blk_name, src, al_cat(opstr, " base must be val or ptr"));
      }
    }();
    const auto e4 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e3; }, [&]() { return xa_air_v_push_err(e3, fn_name, blk_name, src, al_cat(opstr, " offset must be i64")); });
    if (al_equal(opstr, "l.load.imm")) {
      if (al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
        al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks))) {
        return e4;
      } else if (al_eq(xa_air_v_op_tag(base_op), al_sym("imm-data"))) {
        return e4;
      } else {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          "l.load.imm requires immutable or constant base"
        );
      }
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.loadx")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_head(rem), valtbl); }, [&]() { return nullptr; });
    const auto ity = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{1}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.loadx requires 1 dst"); });
    const auto e2 = al_if((al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.loadx dst type mismatches imm-type"); });
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e2;
      } else {
        return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.loadx base must be val or ptr");
      }
    }();
    return xa_air_v_check_idx_tail(
      rem,
      nullptr,
      valtbl,
      fn_name,
      blk_name,
      src,
      "l.loadx",
      al_if(((!al_is_null(ity)) && al_truthy(xa_air_v_type_is_p(ity, "i64"))), [&]() { return e3; }, [&]() { return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.loadx index must be i64"); })
    );
  } else if (al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bop = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(bop, valtbl); }, [&]() { return nullptr; });
    const auto oty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto vop = al_if((al_is_pair(rem) && al_is_pair(al_tail(al_tail(rem)))), [&]() { return al_nth(int64_t{2}, rem); }, [&]() { return nullptr; });
    const auto vty = xa_air_v_op_type(vop, valtbl);
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " cannot have dsts")); });
    const auto e2 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e1;
      } else {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " base must be val or ptr"));
      }
    }();
    const auto e3 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, al_cat(opstr, " offset must be i64")); });
    const auto e4 = xa_air_v_check_mut_base(
      bop,
      priv_p,
      fn_name,
      blk_name,
      src,
      opstr,
      [&]() -> AlVal {
        if ((!al_is_null(vty)) && (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
          return e3;
        } else {
          return xa_air_v_push_err(
            e3,
            fn_name,
            blk_name,
            src,
            al_cat(opstr, " stored value mismatches imm-type")
          );
        }
      }()
    );
    if (al_truthy(xa_air_v_type_is_p(mty, "val")) &&
      (!(al_truthy(xa_air_v_op_is_val_p(vop, valtbl, data_map))))) {
      return xa_air_v_push_err(
        e4,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " val store requires tagged val operand")
      );
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.storex")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bop = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(bop, valtbl); }, [&]() { return nullptr; });
    const auto ity = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto vop = al_if(al_is_pair(rem), [&]() { return al_head(al_reverse(rem)); }, [&]() { return nullptr; });
    const auto vty = xa_air_v_op_type(vop, valtbl);
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.storex cannot have dsts"); });
    const auto e2 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e1;
      } else {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.storex base must be val or ptr");
      }
    }();
    const auto e3 = xa_air_v_check_idx_tail(
      rem,
      true,
      valtbl,
      fn_name,
      blk_name,
      src,
      "l.storex",
      al_if(((!al_is_null(ity)) && al_truthy(xa_air_v_type_is_p(ity, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.storex index must be i64"); })
    );
    const auto e4 = xa_air_v_check_mut_base(
      bop,
      priv_p,
      fn_name,
      blk_name,
      src,
      "l.storex",
      [&]() -> AlVal {
        if ((!al_is_null(vty)) && (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
          return e3;
        } else {
          return xa_air_v_push_err(
            e3,
            fn_name,
            blk_name,
            src,
            "l.storex stored value mismatches imm-type"
          );
        }
      }()
    );
    if (al_truthy(xa_air_v_type_is_p(mty, "val")) &&
      (!(al_truthy(xa_air_v_op_is_val_p(vop, valtbl, data_map))))) {
      return xa_air_v_push_err(
        e4,
        fn_name,
        blk_name,
        src,
        "l.storex val store requires tagged val operand"
      );
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.store.wb")) {
    const auto mops = xa_air_v_mem_operands(args);
    const auto mty = al_nth(int64_t{0}, mops);
    const auto base_op = al_nth(int64_t{1}, mops);
    const auto off_op = al_nth(int64_t{2}, mops);
    const auto val_op = al_nth(int64_t{3}, mops);
    const auto bty = xa_air_v_op_type(base_op, valtbl);
    const auto oty = xa_air_v_op_type(off_op, valtbl);
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.store.wb cannot have dsts"); });
    const auto e2 = al_if((al_is_null(mty) || al_truthy(xa_air_v_type_is_p(mty, "val"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.store.wb imm-type must be val"); });
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e2;
      } else {
        return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.store.wb base must be val or ptr");
      }
    }();
    const auto e4 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e3; }, [&]() { return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.store.wb offset must be i64"); });
    const auto e5 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_op_is_val_p(val_op, valtbl, data_map))) {
        return e4;
      } else {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          "l.store.wb value must have tagged val type"
        );
      }
    }();
    if (al_eq(xa_air_v_op_tag(base_op), al_sym("imm-data")) ||
      (al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
        al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks)))) {
      return xa_air_v_push_err(
        e5,
        fn_name,
        blk_name,
        src,
        "l.store.wb illegal on immutable or constant base"
      );
    } else {
      return e5;
    }
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-conv.
[[nodiscard]] bool xa_air_v_typing_conv_op_p(auto opstr) {
  return (al_equal(opstr, "l.bitcast") ||
    al_equal(opstr, "l.val.bits") ||
    al_equal(opstr, "l.fix.word") ||
    al_equal(opstr, "l.alloc") ||
    al_equal(opstr, "l.alloc.fill") ||
    al_equal(opstr, "l.tag") ||
    al_equal(opstr, "l.addr") ||
    al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.mul") ||
    al_equal(opstr, "l.and") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor") ||
    al_equal(opstr, "l.shl") ||
    al_equal(opstr, "l.shr") ||
    al_equal(opstr, "l.sar") ||
    al_equal(opstr, "l.sdiv") ||
    al_equal(opstr, "l.udiv") ||
    al_equal(opstr, "l.srem") ||
    al_equal(opstr, "l.urem") ||
    al_equal(opstr, "l.mulh") ||
    al_equal(opstr, "l.umulh") ||
    al_equal(opstr, "l.not") ||
    al_equal(opstr, "l.neg") ||
    al_equal(opstr, "l.popcnt") ||
    al_equal(opstr, "l.clz") ||
    al_equal(opstr, "l.ctz") ||
    al_equal(opstr, "l.bswap") ||
    al_equal(opstr, "l.rotr32") ||
    al_equal(opstr, "l.zext") ||
    al_equal(opstr, "l.sext") ||
    al_equal(opstr, "l.trunc") ||
    al_equal(opstr, "l.add.ovf") ||
    al_equal(opstr, "l.sub.ovf") ||
    al_equal(opstr, "l.mul.ovf") ||
    al_equal(opstr, "l.add.c") ||
    al_equal(opstr, "l.sub.c"));
}

/// Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_conv(auto inst, auto valtbl, [[maybe_unused]] auto blocks, [[maybe_unused]] auto data_map, [[maybe_unused]] auto fn_map, [[maybe_unused]] auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.bitcast")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto src_op = [&]() -> AlVal {
      if (al_truthy(has_ty)) {
        if (al_is_pair(al_tail(args))) {
          return al_nth(int64_t{1}, args);
        } else {
          return nullptr;
        }
      } else {
        return al_head(args);
      }
    }();
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto e1 = al_if((ndsts == int64_t{1}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.bitcast requires 1 dst"); });
    const auto e2 = al_if((al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.bitcast dst type mismatches imm-type"); });
    const auto bad_d = al_or(
      al_is_null(d0ty),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_type_is_p(d0ty, "val"),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_type_is_p(d0ty, "ptr"),
              [&]() -> AlVal {
                return al_or(xa_air_v_type_is_p(d0ty, "b1"), [&]() -> AlVal { return xa_air_v_vec_type_p(d0ty); });
              }
            );
          }
        );
      }
    );
    const auto bad_s = al_or(
      al_is_null(sty),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_type_is_p(sty, "val"),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_type_is_p(sty, "ptr"),
              [&]() -> AlVal {
                return al_or(xa_air_v_type_is_p(sty, "b1"), [&]() -> AlVal { return xa_air_v_vec_type_p(sty); });
              }
            );
          }
        );
      }
    );
    if (al_truthy(bad_d) ||
      al_truthy(bad_s) ||
      (!(xa_air_type_bytes(d0ty) == xa_air_type_bytes(sty)))) {
      return xa_air_v_push_err(
        e2,
        fn_name,
        blk_name,
        src,
        xa_cat4(
          "Illegal l.bitcast between ",
          al_format_sexp(sty),
          " and ",
          al_format_sexp(d0ty)
        )
      );
    } else {
      return e2;
    }
  } else if (al_equal(opstr, "l.val.bits")) {
    const auto vty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.bits must produce 1 i64 dst"); });
    if ((!al_is_null(vty)) && al_truthy(xa_air_v_type_is_p(vty, "val"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.bits arg0 must have type val");
    }
  } else if (al_equal(opstr, "l.fix.word")) {
    const auto wty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fix.word must produce 1 val dst"); });
    if ((!al_is_null(wty)) && al_truthy(xa_air_v_type_is_p(wty, "i64"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fix.word arg0 must have type i64");
    }
  } else if (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) {
    const auto nty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto hty = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "ptr"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 ptr dst")
        );
      }
    }();
    const auto e2 = al_if(((!al_is_null(nty)) && al_truthy(xa_air_v_type_is_p(nty, "i64"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " size must be i64")); });
    const auto e3 = al_if(((!al_is_null(hty)) && al_truthy(xa_air_v_type_is_p(hty, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, al_cat(opstr, " header must be i64")); });
    if (al_equal(opstr, "l.alloc.fill")) {
      const auto fty = al_if((al_is_pair(args) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
      if (al_is_null(fty) ||
        al_truthy(xa_air_v_vec_type_p(fty)) ||
        al_truthy(xa_air_v_type_is_p(fty, "ptr"))) {
        return xa_air_v_push_err(
          e3,
          fn_name,
          blk_name,
          src,
          "l.alloc.fill fill operand must be a non-ptr scalar or val"
        );
      } else {
        return e3;
      }
    } else {
      return e3;
    }
  } else if (al_equal(opstr, "l.tag")) {
    const auto pty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto t_op = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.tag must produce 1 val dst"); });
    const auto e2 = al_if(((!al_is_null(pty)) && al_truthy(xa_air_v_type_is_p(pty, "ptr"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tag arg0 must have type ptr"); });
    if (al_eq(xa_air_v_op_tag(t_op), al_sym("imm-i"))) {
      const auto tg = xa_air_v_op_arg1(t_op);
      if ((tg >= int64_t{1}) && (tg <= int64_t{6})) {
        return e2;
      } else {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          src,
          al_cat("l.tag immediate tag must be in 1..6, got ", al_str(tg))
        );
      }
    } else {
      return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.tag arg1 must be imm-i in 1..6");
    }
  } else if (al_equal(opstr, "l.addr")) {
    const auto vty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "ptr"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.addr must produce 1 ptr dst"); });
    if ((!al_is_null(vty)) && al_truthy(xa_air_v_type_is_p(vty, "val"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.addr arg0 must have type val");
    }
  } else if (al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.mul") ||
    al_equal(opstr, "l.and") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor") ||
    al_equal(opstr, "l.shl") ||
    al_equal(opstr, "l.shr") ||
    al_equal(opstr, "l.sar") ||
    al_equal(opstr, "l.sdiv") ||
    al_equal(opstr, "l.udiv") ||
    al_equal(opstr, "l.srem") ||
    al_equal(opstr, "l.urem") ||
    al_equal(opstr, "l.mulh") ||
    al_equal(opstr, "l.umulh") ||
    al_equal(opstr, "l.not") ||
    al_equal(opstr, "l.neg") ||
    al_equal(opstr, "l.popcnt") ||
    al_equal(opstr, "l.clz") ||
    al_equal(opstr, "l.ctz") ||
    al_equal(opstr, "l.bswap") ||
    al_equal(opstr, "l.rotr32")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_raw_int_type_p(d0ty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 raw integer dst")
        );
      }
    }();
    return xa_air_v_check_all_args_raw_int(args, valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.zext") || al_equal(opstr, "l.sext") || al_equal(opstr, "l.trunc")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto src_op = [&]() -> AlVal {
      if (al_truthy(has_ty)) {
        if (al_is_pair(al_tail(args))) {
          return al_nth(int64_t{1}, args);
        } else {
          return nullptr;
        }
      } else {
        return al_head(args);
      }
    }();
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_raw_int_type_p(d0ty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 raw integer dst")
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " dst type mismatches imm-type")
        );
      }
    }();
    if ((!al_is_null(sty)) &&
      (al_truthy(xa_air_v_raw_int_type_p(sty)) ||
        (al_equal(opstr, "l.zext") && al_truthy(xa_air_v_type_is_p(sty, "b1"))))) {
      return e2;
    } else {
      return xa_air_v_push_err(
        e2,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " invalid source type ", al_format_sexp(sty))
      );
    }
  } else if (al_equal(opstr, "l.add.ovf") ||
    al_equal(opstr, "l.sub.ovf") ||
    al_equal(opstr, "l.mul.ovf") ||
    al_equal(opstr, "l.add.c") ||
    al_equal(opstr, "l.sub.c")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{2}) &&
        al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_nth(int64_t{0}, dsts)), "i64")) &&
        al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_nth(int64_t{1}, dsts)), "b1"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must have dsts (i64 b1)")
        );
      }
    }();
    return xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-cmp.
[[nodiscard]] bool xa_air_v_typing_cmp_op_p(auto opstr) {
  return (al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.ugt") ||
    al_equal(opstr, "l.uge") ||
    al_equal(opstr, "l.fcmp") ||
    al_equal(opstr, "l.select") ||
    al_equal(opstr, "l.fadd") ||
    al_equal(opstr, "l.fsub") ||
    al_equal(opstr, "l.fmul") ||
    al_equal(opstr, "l.fdiv") ||
    al_equal(opstr, "l.fsqrt") ||
    al_equal(opstr, "l.ffloor") ||
    al_equal(opstr, "l.fceil") ||
    al_equal(opstr, "l.ftrunc") ||
    al_equal(opstr, "l.fma") ||
    al_equal(opstr, "l.fmsub") ||
    al_equal(opstr, "l.fmin") ||
    al_equal(opstr, "l.fmax") ||
    al_equal(opstr, "l.cvt.i64.f64") ||
    al_equal(opstr, "l.cvt.f64.i64") ||
    al_equal(opstr, "l.cvt.f32.f64") ||
    al_equal(opstr, "l.cvt.f64.f32") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd"));
}

/// Comparisons, float arithmetic, conversions, and atomic compare-exchange ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_cmp(auto inst, auto valtbl, [[maybe_unused]] auto blocks, [[maybe_unused]] auto data_map, [[maybe_unused]] auto fn_map, auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.ugt") ||
    al_equal(opstr, "l.uge")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "b1"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " must produce 1 b1 dst")); });
    return xa_air_v_check_all_args_int_or_ptr(args, valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.fcmp")) {
    return xa_air_v_check_fcmp(args, ndsts, d0ty, valtbl, fn_name, blk_name, src, errs);
  } else if (al_equal(opstr, "l.select")) {
    const auto cty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto t1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto t2 = al_if((al_is_pair(args) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{1}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.select requires 1 dst"); });
    const auto e2 = al_if(((!al_is_null(cty)) && al_truthy(xa_air_v_type_is_p(cty, "b1"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.select cond must be b1"); });
    if ((!al_is_null(d0ty)) &&
      (!al_is_null(t1)) &&
      (!al_is_null(t2)) &&
      al_truthy(xa_air_type_eq_p(d0ty, t1)) &&
      al_truthy(xa_air_type_eq_p(d0ty, t2))) {
      return e2;
    } else {
      return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.select arm types must match dst type");
    }
  } else if (al_equal(opstr, "l.fadd") ||
    al_equal(opstr, "l.fsub") ||
    al_equal(opstr, "l.fmul") ||
    al_equal(opstr, "l.fdiv") ||
    al_equal(opstr, "l.fsqrt") ||
    al_equal(opstr, "l.fma") ||
    al_equal(opstr, "l.fmsub")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_float_type_p(d0ty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 float dst")
        );
      }
    }();
    return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.fmin") ||
    al_equal(opstr, "l.fmax") ||
    al_equal(opstr, "l.ffloor") ||
    al_equal(opstr, "l.fceil") ||
    al_equal(opstr, "l.ftrunc")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "f64"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 f64 dst")
        );
      }
    }();
    return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.i64.f64")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.i64.f64 must produce i64"); });
    return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f64.i64")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "f64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.i64 must produce f64"); });
    return xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f32.f64")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "f32"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f32.f64 must produce f32"); });
    return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f64.f32")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "f64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.f32 must produce f64"); });
    return xa_air_v_check_all_args_type(args, "f32", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "l.cas")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, rem), valtbl); }, [&]() { return nullptr; });
    const auto oty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto oldty = al_if((al_is_pair(rem) && al_is_pair(al_tail(al_tail(rem)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); }, [&]() { return nullptr; });
    const auto newty = al_if((al_is_pair(rem) && al_is_pair(al_tail(al_tail(al_tail(rem))))), [&]() { return xa_air_v_op_type(al_nth(int64_t{3}, rem), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) || (ndsts == int64_t{2})), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cas must have 1 or 2 dsts"); });
    const auto e2 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e1;
      } else {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.cas base must be val or ptr");
      }
    }();
    const auto e3 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.cas offset must be i64"); });
    const auto e3b = xa_air_v_check_mut_base(
      al_if(al_is_pair(rem), [&]() { return al_nth(int64_t{0}, rem); }, [&]() { return nullptr; }),
      priv_p,
      fn_name,
      blk_name,
      src,
      "l.cas",
      e3
    );
    if ((!al_is_null(mty)) &&
      (!al_is_null(oldty)) &&
      (!al_is_null(newty)) &&
      al_truthy(xa_air_type_eq_p(oldty, mty)) &&
      al_truthy(xa_air_type_eq_p(newty, mty))) {
      return e3b;
    } else {
      return xa_air_v_push_err(
        e3b,
        fn_name,
        blk_name,
        src,
        "l.cas old/new types must match imm-type"
      );
    }
  } else if (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, rem), valtbl); }, [&]() { return nullptr; });
    const auto oty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto vty = al_if((al_is_pair(rem) && al_is_pair(al_tail(al_tail(rem)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); }, [&]() { return nullptr; });
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && (al_is_null(mty) || al_truthy(xa_air_type_eq_p(d0ty, mty)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " dst must match imm-type")
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e1;
      } else {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " base must be val or ptr"));
      }
    }();
    const auto e3 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, al_cat(opstr, " offset must be i64")); });
    const auto e3b = xa_air_v_check_mut_base(
      al_if(al_is_pair(rem), [&]() { return al_nth(int64_t{0}, rem); }, [&]() { return nullptr; }),
      priv_p,
      fn_name,
      blk_name,
      src,
      opstr,
      e3
    );
    if ((!al_is_null(vty)) && (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
      return e3b;
    } else {
      return xa_air_v_push_err(
        e3b,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " value must match imm-type")
      );
    }
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-h.
[[nodiscard]] bool xa_air_v_typing_h_op_p(auto opstr) {
  return (al_equal(opstr, "h.refine") ||
    al_equal(opstr, "h.f64.unbox") ||
    al_equal(opstr, "h.f64.box") ||
    al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.fx.eq") ||
    al_equal(opstr, "h.fx.lt") ||
    al_equal(opstr, "h.fx.le") ||
    al_equal(opstr, "h.fx.gt") ||
    al_equal(opstr, "h.fx.ge") ||
    al_equal(opstr, "h.num.eq") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge") ||
    al_equal(opstr, "h.eq") ||
    al_equal(opstr, "h.ne") ||
    al_equal(opstr, "h.equal") ||
    al_equal(opstr, "h.const") ||
    al_equal(opstr, "h.check") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.mod") ||
    al_equal(opstr, "h.fx.add") ||
    al_equal(opstr, "h.fx.sub") ||
    al_equal(opstr, "h.fx.mul") ||
    al_equal(opstr, "h.fx.div") ||
    al_equal(opstr, "h.fx.mod") ||
    al_equal(opstr, "h.fx.and") ||
    al_equal(opstr, "h.fx.or") ||
    al_equal(opstr, "h.fx.xor") ||
    al_equal(opstr, "h.fx.shl") ||
    al_equal(opstr, "h.fx.shr") ||
    al_equal(opstr, "h.cons") ||
    al_equal(opstr, "h.car") ||
    al_equal(opstr, "h.cdr") ||
    al_equal(opstr, "h.vec.new") ||
    al_equal(opstr, "h.vec.len") ||
    al_equal(opstr, "h.str.len") ||
    al_equal(opstr, "h.str.cat") ||
    al_equal(opstr, "h.map.get") ||
    al_equal(opstr, "h.map.put") ||
    al_equal(opstr, "h.map.put.reuse") ||
    al_equal(opstr, "h.rev.reuse") ||
    al_equal(opstr, "h.vec.ref") ||
    al_equal(opstr, "h.vec.set") ||
    al_equal(opstr, "h.vec.set.reuse") ||
    al_equal(opstr, "h.str.byte") ||
    al_equal(opstr, "h.arena.exit"));
}

/// AIR-H value, unboxing, checked, vector, and arena-exit ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_h(auto inst, auto valtbl, [[maybe_unused]] auto blocks, auto data_map, [[maybe_unused]] auto fn_map, auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "h.refine")) {
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    const auto a0ty = xa_air_v_op_type(a0, valtbl);
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && (!al_is_null(a0ty)) && al_truthy(xa_air_type_eq_p(d0ty, a0ty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "h.refine dst type must match input type"
        );
      }
    }();
    if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-fact")) &&
      al_truthy(xa_air_fact_dyn_p(xa_air_v_op_arg1(a1)))) {
      return e1;
    } else {
      return xa_air_v_push_err(
        e1,
        fn_name,
        blk_name,
        src,
        "h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)"
      );
    }
  } else if (al_equal(opstr, "h.f64.unbox")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "f64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.unbox must produce f64"); });
    return xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "h.f64.box")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.box must produce val"); });
    return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.fx.eq") ||
    al_equal(opstr, "h.fx.lt") ||
    al_equal(opstr, "h.fx.le") ||
    al_equal(opstr, "h.fx.gt") ||
    al_equal(opstr, "h.fx.ge") ||
    al_equal(opstr, "h.num.eq") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge") ||
    al_equal(opstr, "h.eq") ||
    al_equal(opstr, "h.ne") ||
    al_equal(opstr, "h.equal")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "b1"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " must produce b1")); });
    const auto vargs = [&]() -> AlVal {
      if (al_equal(opstr, "h.is") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind"))) {
        return al_tail(args);
      } else {
        return args;
      }
    }();
    return xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "h.const")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "h.const must produce 1 val dst"); });
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    if (al_is_null(priv_p) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-data"))) {
      const auto dk = xa_sb_get_val(xa_air_v_op_arg1(a0), data_map);
      if (al_truthy(xa_air_v_data_kind_val_p(dk)) || al_equal(dk, "f64")) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("h.const cannot load non-val data kind ", al_str(dk))
        );
      }
    } else {
      return e1;
    }
  } else if (al_equal(opstr, "h.check") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.mod") ||
    al_equal(opstr, "h.fx.add") ||
    al_equal(opstr, "h.fx.sub") ||
    al_equal(opstr, "h.fx.mul") ||
    al_equal(opstr, "h.fx.div") ||
    al_equal(opstr, "h.fx.mod") ||
    al_equal(opstr, "h.fx.and") ||
    al_equal(opstr, "h.fx.or") ||
    al_equal(opstr, "h.fx.xor") ||
    al_equal(opstr, "h.fx.shl") ||
    al_equal(opstr, "h.fx.shr") ||
    al_equal(opstr, "h.cons") ||
    al_equal(opstr, "h.car") ||
    al_equal(opstr, "h.cdr") ||
    al_equal(opstr, "h.vec.new") ||
    al_equal(opstr, "h.vec.len") ||
    al_equal(opstr, "h.str.len") ||
    al_equal(opstr, "h.str.cat") ||
    al_equal(opstr, "h.map.get") ||
    al_equal(opstr, "h.map.put") ||
    al_equal(opstr, "h.map.put.reuse") ||
    al_equal(opstr, "h.rev.reuse")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 val dst")
        );
      }
    }();
    const auto vargs = [&]() -> AlVal {
      if (al_equal(opstr, "h.check") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind"))) {
        return al_tail(args);
      } else {
        return args;
      }
    }();
    return xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "h.vec.ref") ||
    al_equal(opstr, "h.vec.set") ||
    al_equal(opstr, "h.vec.set.reuse") ||
    al_equal(opstr, "h.str.byte")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce 1 val dst")
        );
      }
    }();
    const auto a0ty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto a1ty = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto e2 = al_if(((!al_is_null(a0ty)) && al_truthy(xa_air_v_type_is_p(a0ty, "val"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " arg0 must be val")); });
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(a1ty)) &&
        (al_truthy(xa_air_v_type_is_p(a1ty, "val")) || al_truthy(xa_air_v_type_is_p(a1ty, "i64")))) {
        return e2;
      } else {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " index must be val or i64")
        );
      }
    }();
    if (al_equal(opstr, "h.vec.set") || al_equal(opstr, "h.vec.set.reuse")) {
      const auto a2ty = al_if((al_is_pair(args) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
      if ((!al_is_null(a2ty)) && al_truthy(xa_air_v_type_is_p(a2ty, "val"))) {
        return e3;
      } else {
        return xa_air_v_push_err(e3, fn_name, blk_name, src, al_cat(opstr, " elem must be val"));
      }
    } else {
      return e3;
    }
  } else if (al_equal(opstr, "h.arena.exit")) {
    const auto e1 = [&]() -> AlVal {
      if (ndsts == xa_list_len(args)) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "h.arena.exit dst count must equal arg count"
        );
      }
    }();
    return xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1);
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-vec-a.
[[nodiscard]] bool xa_air_v_typing_vec_a_op_p(auto opstr) {
  return (al_equal(opstr, "v.load") ||
    al_equal(opstr, "v.store") ||
    al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.fma") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.broadcast") ||
    al_equal(opstr, "v.pack") ||
    al_equal(opstr, "v.packh") ||
    al_equal(opstr, "v.widen") ||
    al_equal(opstr, "v.div") ||
    al_equal(opstr, "v.sqrt"));
}

/// SIMD loads, stores, arithmetic, broadcast, and widen ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_vec_a(auto inst, auto valtbl, [[maybe_unused]] auto blocks, [[maybe_unused]] auto data_map, [[maybe_unused]] auto fn_map, auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "v.load")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, rem), valtbl); }, [&]() { return nullptr; });
    const auto oty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_vec_type_p(d0ty))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "v.load must produce vec dst"); });
    const auto e2 = al_if((al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.load dst mismatches imm-type"); });
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e2;
      } else {
        return xa_air_v_push_err(e2, fn_name, blk_name, src, "v.load base must be val or ptr");
      }
    }();
    if ((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))) {
      return e3;
    } else {
      return xa_air_v_push_err(e3, fn_name, blk_name, src, "v.load offset must be i64");
    }
  } else if (al_equal(opstr, "v.store")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto bty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, rem), valtbl); }, [&]() { return nullptr; });
    const auto oty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
    const auto vty = al_if((al_is_pair(rem) && al_is_pair(al_tail(al_tail(rem)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "v.store cannot have dsts"); });
    const auto e2 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "val")) || al_truthy(xa_air_v_type_is_p(bty, "ptr")))) {
        return e1;
      } else {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.store base must be val or ptr");
      }
    }();
    const auto e3 = al_if(((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64"))), [&]() { return e2; }, [&]() { return xa_air_v_push_err(e2, fn_name, blk_name, src, "v.store offset must be i64"); });
    const auto e3b = xa_air_v_check_mut_base(
      al_if(al_is_pair(rem), [&]() { return al_nth(int64_t{0}, rem); }, [&]() { return nullptr; }),
      priv_p,
      fn_name,
      blk_name,
      src,
      "v.store",
      e3
    );
    if (al_truthy(xa_air_v_vec_type_p(vty)) &&
      (al_is_null(mty) || al_truthy(xa_air_type_eq_p(vty, mty)))) {
      return e3b;
    } else {
      return xa_air_v_push_err(
        e3b,
        fn_name,
        blk_name,
        src,
        "v.store value must be vec matching imm-type"
      );
    }
  } else if (al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.fma") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor")) {
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_vec_type_p(d0ty))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " must produce vec dst")); });
    return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "v.div") || al_equal(opstr, "v.sqrt")) {
    const auto e1 = [&]() -> AlVal {
      if ((ndsts == int64_t{1}) &&
        al_truthy(xa_air_v_vec_type_p(d0ty)) &&
        al_equal(al_str(al_nth(int64_t{1}, d0ty)), "f64") &&
        (al_equal(al_nth(int64_t{2}, d0ty), int64_t{2}) ||
          al_equal(al_nth(int64_t{2}, d0ty), int64_t{4}))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " must produce one (vec f64 2) or (vec f64 4) dst")
        );
      }
    }();
    return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1);
  } else if (al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh")) {
    return xa_air_v_check_pack(opstr, ndsts, d0ty, args, valtbl, fn_name, blk_name, src, errs);
  } else if (al_equal(opstr, "v.broadcast")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = [&]() -> AlVal {
      if (al_truthy(has_ty)) {
        if (al_is_pair(al_tail(args))) {
          return al_nth(int64_t{1}, args);
        } else {
          return nullptr;
        }
      } else {
        return al_head(args);
      }
    }();
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto ety = al_if(al_truthy(xa_air_v_vec_type_p(d0ty)), [&]() { return al_nth(int64_t{1}, d0ty); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_vec_type_p(d0ty))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "v.broadcast must produce vec dst"); });
    if ((!al_is_null(ety)) &&
      (!al_is_null(sty)) &&
      (al_truthy(xa_air_type_eq_p(sty, ety)) ||
        (al_truthy(xa_air_v_type_is_p(sty, "i64")) &&
          (al_equal(ety, "i8") || al_equal(ety, "i16") || al_equal(ety, "i32"))) ||
        (al_equal(ety, "f32") && al_eq(xa_air_v_op_tag(src_op), al_sym("imm-f"))))) {
      return e1;
    } else {
      return xa_air_v_push_err(
        e1,
        fn_name,
        blk_name,
        src,
        "v.broadcast arg must match vec element type"
      );
    }
  } else if (al_equal(opstr, "v.widen")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto src_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto pair_ok = al_and(
      xa_air_v_vec_type_p(sty),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_vec_type_p(d0ty),
          [&]() -> AlVal {
            return (((al_equal(al_nth(int64_t{1}, sty), "f32") && al_equal(al_nth(int64_t{1}, d0ty), "f64")) ||
                (al_equal(al_nth(int64_t{1}, sty), "i32") && al_equal(al_nth(int64_t{1}, d0ty), "i64"))) &&
              (al_nth(int64_t{2}, sty) >= al_nth(int64_t{2}, d0ty)));
          }
        );
      }
    );
    const auto e0 = [&]() -> AlVal {
      if (al_is_pair(rem) && al_is_null(al_tail(rem))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "v.widen expects exactly 1 vector operand"
        );
      }
    }();
    const auto e1 = al_if((ndsts == int64_t{1}), [&]() { return e0; }, [&]() { return xa_air_v_push_err(e0, fn_name, blk_name, src, "v.widen must produce one vec dst"); });
    const auto e2 = al_if((al_is_null(mty) || al_is_null(d0ty) || al_truthy(xa_air_type_eq_p(d0ty, mty))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.widen dst mismatches imm-type"); });
    if (al_truthy(pair_ok)) {
      return e2;
    } else {
      return xa_air_v_push_err(
        e2,
        fn_name,
        blk_name,
        src,
        "v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N"
      );
    }
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-vec-b.
[[nodiscard]] bool xa_air_v_typing_vec_b_op_p(auto opstr) {
  return (al_equal(opstr, "v.extract") ||
    al_equal(opstr, "v.zeroupper") ||
    al_equal(opstr, "v.movemask") ||
    al_equal(opstr, "v.reduce"));
}

/// SIMD extract, zeroupper, movemask, and reduce ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_vec_b(auto inst, auto valtbl, [[maybe_unused]] auto blocks, [[maybe_unused]] auto data_map, [[maybe_unused]] auto fn_map, [[maybe_unused]] auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "v.extract")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto src_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto k_op = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto k = al_if(((!al_is_null(k_op)) && al_eq(xa_air_v_op_tag(k_op), al_sym("imm-i"))), [&]() { return xa_air_v_op_arg1(k_op); }, [&]() { return int64_t{-1}; });
    const auto e0 = [&]() -> AlVal {
      if (al_truthy(has_ty) &&
        (ndsts == int64_t{1}) &&
        (!al_is_null(d0ty)) &&
        al_truthy(xa_air_type_eq_p(d0ty, mty))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "v.extract needs one dst of its imm-type"
        );
      }
    }();
    const auto e1 = [&]() -> AlVal {
      if (al_is_pair(rem) &&
        al_is_pair(al_tail(rem)) &&
        al_is_null(al_tail(al_tail(rem))) &&
        (k >= int64_t{0})) {
        return e0;
      } else {
        return xa_air_v_push_err(
          e0,
          fn_name,
          blk_name,
          src,
          "v.extract expects a vector and an immediate index"
        );
      }
    }();
    if (!al_truthy(xa_air_v_vec_type_p(sty))) {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.extract arg must be vec");
    } else if (al_truthy(xa_air_v_vec_type_p(d0ty))) {
      if (al_equal(al_nth(int64_t{1}, d0ty), al_nth(int64_t{1}, sty)) &&
        (al_fx_mul(al_nth(int64_t{2}, d0ty), al_fx_add(k, int64_t{1})) <= al_nth(int64_t{2}, sty)) &&
        al_truthy(xa_air_v_extract_part_bytes_ok_p(d0ty))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          "v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes"
        );
      }
    } else if ((!al_is_null(d0ty)) &&
      al_truthy(xa_air_type_eq_p(d0ty, al_nth(int64_t{1}, sty))) &&
      (k < al_nth(int64_t{2}, sty))) {
      return e1;
    } else {
      return xa_air_v_push_err(
        e1,
        fn_name,
        blk_name,
        src,
        "v.extract lane out of range or element mismatch"
      );
    }
  } else if (al_equal(opstr, "v.zeroupper")) {
    if ((ndsts == int64_t{0}) && al_is_null(args)) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        "v.zeroupper takes no operands and no dsts"
      );
    }
  } else if (al_equal(opstr, "v.movemask")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto src_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto e0 = [&]() -> AlVal {
      if (al_is_pair(rem) && al_is_null(al_tail(rem))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "v.movemask expects exactly 1 vector operand"
        );
      }
    }();
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return e0; }, [&]() { return xa_air_v_push_err(e0, fn_name, blk_name, src, "v.movemask must produce i64 dst"); });
    const auto e2 = al_if((al_is_null(mty) || al_is_null(sty) || al_truthy(xa_air_type_eq_p(sty, mty))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.movemask arg mismatches imm-type"); });
    if (al_truthy(xa_air_v_vec_type_p(sty))) {
      return e2;
    } else {
      return xa_air_v_push_err(e2, fn_name, blk_name, src, "v.movemask arg must be vec");
    }
  } else if (al_equal(opstr, "v.reduce")) {
    const auto has_rop = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "add"; });
    const auto rem0 = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto has_ty = (al_is_pair(rem0) && al_eq(xa_air_v_op_tag(al_head(rem0)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(rem0)); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(rem0); }, [&]() { return rem0; });
    const auto src_op = al_if(al_is_pair(rem), [&]() { return al_head(rem); }, [&]() { return nullptr; });
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto e0 = [&]() -> AlVal {
      if (al_is_pair(rem) && al_is_null(al_tail(rem))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          "v.reduce expects exactly 1 vector operand"
        );
      }
    }();
    const auto e1 = al_if((al_is_null(mty) || al_is_null(sty) || al_truthy(xa_air_type_eq_p(sty, mty))), [&]() { return e0; }, [&]() { return xa_air_v_push_err(e0, fn_name, blk_name, src, "v.reduce arg mismatches imm-type"); });
    const auto ety = al_if(al_truthy(xa_air_v_vec_type_p(sty)), [&]() { return al_nth(int64_t{1}, sty); }, [&]() { return nullptr; });
    const auto rop_ok = [&]() -> AlVal {
      if (al_equal(rop, "add") ||
        al_equal(rop, "mul") ||
        al_equal(rop, "min") ||
        al_equal(rop, "max")) {
        return true;
      } else if (al_equal(rop, "and") || al_equal(rop, "or") || al_equal(rop, "xor")) {
        return (!al_truthy(xa_air_v_float_type_p(ety)));
      } else {
        return nullptr;
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(ety) || al_truthy(rop_ok)) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          xa_cat4("v.reduce invalid reduction op ", rop, " for element type ", al_str(ety))
        );
      }
    }();
    if ((ndsts == int64_t{1}) &&
      al_truthy(xa_air_v_vec_type_p(sty)) &&
      al_truthy(xa_air_type_eq_p(d0ty, ety))) {
      return e2;
    } else {
      return xa_air_v_push_err(
        e2,
        fn_name,
        blk_name,
        src,
        "v.reduce dst must match vec element type"
      );
    }
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-misc.
[[nodiscard]] bool xa_air_v_typing_misc_op_p(auto opstr) {
  return (al_equal(opstr, "l.clo.self") ||
    al_equal(opstr, "l.ptr.to.i64") ||
    al_equal(opstr, "l.i64.to.ptr") ||
    al_equal(opstr, "l.ptr.add") ||
    al_equal(opstr, "l.val.from.i64") ||
    al_equal(opstr, "l.hp.get") ||
    al_equal(opstr, "l.hl.get") ||
    al_equal(opstr, "l.fp.get") ||
    al_equal(opstr, "l.hp.set") ||
    al_equal(opstr, "l.hl.set") ||
    al_equal(opstr, "l.sym.addr") ||
    al_equal(opstr, "l.alloca") ||
    al_equal(opstr, "l.icache.flush") ||
    al_equal(opstr, "l.isa"));
}

/// Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_misc(auto inst, auto valtbl, [[maybe_unused]] auto blocks, [[maybe_unused]] auto data_map, [[maybe_unused]] auto fn_map, [[maybe_unused]] auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.clo.self")) {
    if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))) {
      return errs;
    } else {
      return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.clo.self must produce 1 val dst");
    }
  } else if (al_equal(opstr, "l.ptr.to.i64")) {
    const auto pty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.to.i64 must produce 1 i64 dst"); });
    if ((!al_is_null(pty)) && al_truthy(xa_air_v_type_is_p(pty, "ptr"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.to.i64 arg0 must have type ptr");
    }
  } else if (al_equal(opstr, "l.i64.to.ptr")) {
    const auto ity = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "ptr"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.i64.to.ptr must produce 1 ptr dst"); });
    if ((!al_is_null(ity)) && al_truthy(xa_air_v_type_is_p(ity, "i64"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.i64.to.ptr arg0 must have type i64");
    }
  } else if (al_equal(opstr, "l.ptr.add")) {
    const auto pty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto ity = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "ptr"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.add must produce 1 ptr dst"); });
    const auto e2 = al_if(((!al_is_null(pty)) && al_truthy(xa_air_v_type_is_p(pty, "ptr"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.add arg0 must have type ptr"); });
    if ((!al_is_null(ity)) && al_truthy(xa_air_v_type_is_p(ity, "i64"))) {
      return e2;
    } else {
      return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.ptr.add arg1 must have type i64");
    }
  } else if (al_equal(opstr, "l.val.from.i64")) {
    const auto wty = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "val"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.from.i64 must produce 1 val dst"); });
    if ((!al_is_null(wty)) && al_truthy(xa_air_v_type_is_p(wty, "i64"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.from.i64 arg0 must have type i64");
    }
  } else if (al_equal(opstr, "l.hp.get") || al_equal(opstr, "l.hl.get") || al_equal(opstr, "l.fp.get")) {
    if ((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " must produce 1 i64 dst")
      );
    }
  } else if (al_equal(opstr, "l.hp.set") || al_equal(opstr, "l.hl.set")) {
    const auto ity = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " cannot have dsts")); });
    if ((!al_is_null(ity)) && al_truthy(xa_air_v_type_is_p(ity, "i64"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " arg0 must have type i64"));
    }
  } else if (al_equal(opstr, "l.sym.addr")) {
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sym.addr must produce 1 i64 dst"); });
    if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))) {
      return e1;
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sym.addr arg0 must be (sym LABEL)");
    }
  } else if (al_equal(opstr, "l.alloca")) {
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "ptr"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.alloca must produce 1 ptr dst"); });
    if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
      const auto n = xa_air_v_op_arg1(a0);
      if (al_is_int(n) && (!al_is_f64(n)) && (n >= int64_t{1}) && (n <= int64_t{65536})) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("l.alloca size must be in 1..65536, got ", al_str(n))
        );
      }
    } else {
      return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.alloca arg0 must be (i N) in 1..65536");
    }
  } else if (al_equal(opstr, "l.icache.flush")) {
    const auto t0 = al_if(al_is_pair(args), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
    const auto t1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.icache.flush cannot have dsts"); });
    const auto e2 = al_if(((!al_is_null(t0)) && al_truthy(xa_air_v_type_is_p(t0, "i64"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.icache.flush arg0 must have type i64"); });
    if ((!al_is_null(t1)) && al_truthy(xa_air_v_type_is_p(t1, "i64"))) {
      return e2;
    } else {
      return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.icache.flush arg1 must have type i64");
    }
  } else if (al_equal(opstr, "l.isa")) {
    return xa_air_v_check_isa_inst(inst, valtbl, fn_name, blk_name, errs);
  } else {
    return errs;
  }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-sys.
[[nodiscard]] bool xa_air_v_typing_sys_op_p(auto opstr) {
  return (al_equal(opstr, "l.sys") ||
    al_equal(opstr, "l.memcpy") ||
    al_equal(opstr, "l.memset") ||
    al_truthy(xa_air_v_any_call_op_p(opstr)));
}

/// System, memory-copy, memory-set, and call ops.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_sys(auto inst, auto valtbl, auto blocks, [[maybe_unused]] auto data_map, auto fn_map, [[maybe_unused]] auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ndsts = xa_list_len(dsts);
  const auto d0ty = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.sys")) {
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "i64"))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sys must produce 1 i64 dst"); });
    const auto e2 = [&]() -> AlVal {
      if (!(al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym")))) {
        return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sys arg0 must be syscall symbol");
      } else if (!al_truthy(xa_air_v_known_sys_p(al_str(xa_air_v_op_arg1(a0))))) {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("Unknown syscall name in l.sys: ", al_str(xa_air_v_op_arg1(a0)))
        );
      } else {
        return e1;
      }
    }();
    if (al_is_pair(args)) {
      return xa_air_v_check_all_args_i64_or_ptr(
        al_tail(args),
        valtbl,
        fn_name,
        blk_name,
        src,
        opstr,
        e2
      );
    } else {
      return e2;
    }
  } else if (al_equal(opstr, "l.memcpy")) {
    const auto dst_op = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto src_op = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    const auto dty = xa_air_v_op_type(dst_op, valtbl);
    const auto sty = xa_air_v_op_type(src_op, valtbl);
    const auto nty = al_if((al_is_pair(args) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memcpy cannot have dsts"); });
    const auto e2 = al_if(((!al_is_null(dty)) && al_truthy(xa_air_v_type_is_p(dty, "ptr"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memcpy dst must be ptr"); });
    const auto e2b = [&]() -> AlVal {
      if (al_truthy(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))) {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          src,
          "l.memcpy dst cannot be immutable or constant"
        );
      } else {
        return e2;
      }
    }();
    const auto e3 = al_if(((!al_is_null(sty)) && al_truthy(xa_air_v_type_is_p(sty, "ptr"))), [&]() { return e2b; }, [&]() { return xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memcpy src must be ptr"); });
    if ((!al_is_null(nty)) && al_truthy(xa_air_v_type_is_p(nty, "i64"))) {
      return e3;
    } else {
      return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memcpy size must be i64");
    }
  } else if (al_equal(opstr, "l.memset")) {
    const auto dst_op = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
    const auto dty = xa_air_v_op_type(dst_op, valtbl);
    const auto bty = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
    const auto nty = al_if((al_is_pair(args) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
    const auto e1 = al_if((ndsts == int64_t{0}), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memset cannot have dsts"); });
    const auto e2 = al_if(((!al_is_null(dty)) && al_truthy(xa_air_v_type_is_p(dty, "ptr"))), [&]() { return e1; }, [&]() { return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memset dst must be ptr"); });
    const auto e2b = [&]() -> AlVal {
      if (al_truthy(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))) {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          src,
          "l.memset dst cannot be immutable or constant"
        );
      } else {
        return e2;
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if ((!al_is_null(bty)) &&
        (al_truthy(xa_air_v_type_is_p(bty, "i64")) || al_truthy(xa_air_v_type_is_p(bty, "i8")))) {
        return e2b;
      } else {
        return xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memset byte must be i64 or i8");
      }
    }();
    if ((!al_is_null(nty)) && al_truthy(xa_air_v_type_is_p(nty, "i64"))) {
      return e3;
    } else {
      return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memset size must be i64");
    }
  } else if (al_truthy(xa_air_v_any_call_op_p(opstr))) {
    if (al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw")) {
      return xa_air_v_check_inst_types_call_ext_hook(
        opstr,
        args,
        dsts,
        valtbl,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      const auto mvc = xa_air_v_count_mv_dsts(dsts, int64_t{0}, int64_t{0});
      const auto e0 = xa_air_v_check_mv_counts(
        al_head(mvc),
        al_tail(mvc),
        al_cat(opstr, " result"),
        fn_name,
        blk_name,
        src,
        errs
      );
      const auto xargs = [&]() -> AlVal {
        if (al_equal(opstr, "call.rt")) {
          if (al_equal(xa_air_v_callee_name(args), "rt_b_funcall") &&
            al_is_pair(args) &&
            al_is_pair(al_tail(args))) {
            return al_tail(al_tail(args));
          } else {
            return nullptr;
          }
        } else if (al_is_pair(args)) {
          return al_tail(args);
        } else {
          return nullptr;
        }
      }();
      const auto exqw = al_if(al_is_null(xargs), [&]() { return int64_t{0}; }, [&]() { return xa_air_v_extra_qwords_ops(xargs, valtbl, int64_t{0}, int64_t{0}, int64_t{0}); });
      const auto e1 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, e0);
      if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
        const auto cname = xa_air_v_callee_name(args);
        const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(cname, fn_map); });
        if (al_is_null(callee)) {
          return e1;
        } else {
          const auto e2 = xa_air_v_check_call_sig_args(
            al_tail(args),
            xa_air_fn_params(callee),
            int64_t{0},
            cname,
            valtbl,
            fn_name,
            blk_name,
            src,
            opstr,
            e1
          );
          return xa_air_v_check_call_sig_rets(
            dsts,
            xa_air_fn_rets(callee),
            int64_t{0},
            cname,
            fn_name,
            blk_name,
            src,
            opstr,
            e2
          );
        }
      } else {
        return e1;
      }
    }
  } else {
    return errs;
  }
}

/// Check that a uniform-result operation defines only values of the requested type.
[[nodiscard]] AlVal xa_air_v_uniform_dsts_p(auto dsts, auto ty) {
  if (al_is_null(dsts)) {
    return true;
  } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_head(dsts)), ty))) {
    return xa_air_v_uniform_dsts_p(al_tail(dsts), ty);
  } else {
    return nullptr;
  }
}

/// Validate operands before they cross a boxed ABI, including the kind of static-data references.
[[nodiscard]] AlVal xa_air_v_operands_typed_p(auto args, auto ty, auto valtbl, auto data_map) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(al_if(al_equal(ty, "val"), [&]() { return xa_air_v_op_is_val_p(al_head(args), valtbl, data_map); }, [&]() { return xa_air_v_type_is_p(xa_air_v_op_type(al_head(args), valtbl), ty); }))) {
    return xa_air_v_operands_typed_p(al_tail(args), ty, valtbl, data_map);
  } else {
    return nullptr;
  }
}

/// Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass.
// local
[[nodiscard]] AlVal xa_air_v_acr_clo_target_p(auto name) {
  return al_and(
    al_string_eq_at(name, int64_t{0}, "__acr_b_"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_sub(name, int64_t{8}, al_len(name));
        return (al_equal(s, "self") ||
          al_equal(s, "spawn") ||
          al_equal(s, "send") ||
          al_equal(s, "recv") ||
          al_equal(s, "recv_timeout") ||
          al_equal(s, "recv_mbox_raw") ||
          al_equal(s, "monitor") ||
          al_equal(s, "read_file") ||
          al_equal(s, "write_file") ||
          al_equal(s, "append_file") ||
          al_equal(s, "bytes_write_file") ||
          al_equal(s, "fd_flock") ||
          al_equal(s, "fd_fdatasync") ||
          al_equal(s, "fd_fsync_dir") ||
          al_equal(s, "sys_stat") ||
          al_equal(s, "sys_mkdir") ||
          al_equal(s, "sys_rename") ||
          al_equal(s, "sys_unlink") ||
          al_equal(s, "read_line") ||
          al_equal(s, "sys_exec") ||
          al_equal(s, "proc_spawn") ||
          al_equal(s, "proc_write") ||
          al_equal(s, "proc_read_line") ||
          al_equal(s, "proc_wait") ||
          al_equal(s, "sys_lstat") ||
          al_equal(s, "sys_readlink") ||
          al_equal(s, "sys_getcwd") ||
          al_equal(s, "sys_readdir") ||
          al_equal(s, "unix_listen") ||
          al_equal(s, "unix_connect") ||
          al_equal(s, "unix_accept") ||
          al_equal(s, "unix_read_line") ||
          al_equal(s, "unix_read_line_bounded") ||
          al_equal(s, "unix_write") ||
          al_equal(s, "unix_write_bounded") ||
          al_equal(s, "unix_close") ||
          al_equal(s, "future") ||
          al_equal(s, "force") ||
          al_equal(s, "pmap") ||
          al_equal(s, "pmap_vec") ||
          al_equal(s, "pfold") ||
          al_equal(s, "par_run") ||
          al_equal(s, "node_listen") ||
          al_equal(s, "node_connect") ||
          al_equal(s, "shm_ring_call"));
      }();
    }
  );
}

/// Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling.
[[nodiscard]] AlVal xa_air_v_boxed_clo_target_p(auto args, auto fn_map) {
  const auto name = xa_air_v_op_arg1(al_head(args));
  if (!al_is_str(name)) {
    return nullptr;
  } else {
    const auto alias = al_string_eq_at(name, int64_t{0}, "__xa_b_");
    const auto fn = xa_air_v_clo_local(name, fn_map);
    if (al_is_null(fn)) {
      return al_and(
        al_is_null(al_tail(args)),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_acr_clo_target_p(name),
            [&]() -> AlVal {
              return al_or(
                (!(al_is_null(xa_air_v_clo_ext(name, fn_map)))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto bi = xa_builtin_info(al_if(al_truthy(alias), [&]() { return al_sub(name, int64_t{7}, al_len(name)); }, [&]() { return name; }));
                    return (al_is_pair(bi) && (!(al_is_null(al_nth(int64_t{2}, bi)))));
                  }();
                }
              );
            }
          );
        }
      );
    } else {
      return true;
    }
  }
}

/// Resolve an explicit struct layout to the ABI type of its fields.
[[nodiscard]] AlVal xa_air_v_struct_field_type(auto op) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-kind"))) {
    const auto k = xa_air_v_op_arg1(op);
    if (al_equal(k, "raw-i64-struct")) {
      return "i64";
    } else if (al_equal(k, "raw-f64-struct")) {
      return "f64";
    } else if (al_equal(k, "struct") || al_equal(k, "vec")) {
      return "val";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match construction and field access to the tagged or raw struct layout.
[[nodiscard]] AlVal xa_air_v_struct_typing_p(auto op, auto args, auto dsts, auto valtbl, auto data_map) {
  const auto new_p = al_equal(op, "h.struct.new");
  const auto kind_p = (al_truthy(new_p) ? al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind")) : (xa_list_len(args) == int64_t{3}));
  const auto field = al_if(al_truthy(kind_p), [&]() { return xa_air_v_struct_field_type(al_head(args)); }, [&]() { return "val"; });
  const auto rem = al_if(al_truthy(kind_p), [&]() { return al_tail(args); }, [&]() { return args; });
  return al_and(
    (!al_is_null(field)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(dsts),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(dsts)),
            [&]() -> AlVal {
              return al_and(
                xa_air_v_uniform_dsts_p(
                  dsts,
                  al_if(al_truthy(new_p), [&]() { return "val"; }, [&]() { return field; })
                ),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    if (al_truthy(new_p)) {
                      return xa_air_v_operands_typed_p(rem, field, valtbl, data_map);
                    } else {
                      return al_and(
                        al_is_pair(rem),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_tail(rem)),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_null(al_tail(al_tail(rem))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_air_v_op_is_val_p(al_head(rem), valtbl, data_map),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto idx = xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl);
                                        return al_or(
                                          xa_air_v_type_is_p(idx, "val"),
                                          [&]() -> AlVal {
                                            return xa_air_v_type_is_p(idx, "i64");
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

/// Match boxed closure ABI, structured control results, and machine intrinsic types.
/// Generic instruction validation also checks opcode arity and operand shape.
[[nodiscard]] AlVal xa_air_v_extra_typing_p(auto op, auto args, auto dsts, auto valtbl, auto data_map, auto fn_map) {
  if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_uniform_dsts_p(dsts, "val"),
          [&]() -> AlVal {
            return xa_air_v_operands_typed_p(args, "val", valtbl, data_map);
          }
        );
      }
    );
  } else if (al_equal(op, "h.clo.new")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(dsts),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(dsts)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_v_uniform_dsts_p(dsts, "val"),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_v_operands_typed_p(al_tail(args), "val", valtbl, data_map),
                          [&]() -> AlVal {
                            return xa_air_v_boxed_clo_target_p(args, fn_map);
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
  } else if (al_equal(op, "h.struct.new") || al_equal(op, "h.struct.get")) {
    return xa_air_v_struct_typing_p(op, args, dsts, valtbl, data_map);
  } else if (al_equal(op, "h.case")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_op_is_val_p(al_head(args), valtbl, data_map),
          [&]() -> AlVal {
            return xa_air_v_uniform_dsts_p(dsts, "val");
          }
        );
      }
    );
  } else if (al_equal(op, "h.catch.enter")) {
    return (al_is_null(dsts) &&
      al_is_pair(args) &&
      al_is_null(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref")));
  } else if (al_equal(op, "h.catch.exit")) {
    return al_and(
      al_is_null(dsts),
      [&]() -> AlVal {
        return xa_air_v_operands_typed_p(args, "val", valtbl, data_map);
      }
    );
  } else if (al_equal(op, "h.fuel")) {
    return al_and(
      al_is_null(dsts),
      [&]() -> AlVal {
        return al_or(
          al_is_null(args),
          [&]() -> AlVal {
            return xa_air_v_type_is_p(xa_air_v_op_type(al_head(args), valtbl), "i64");
          }
        );
      }
    );
  } else if (al_equal(op, "h.arena.enter") || al_equal(op, "l.spin-hint")) {
    return (al_is_null(dsts) && al_is_null(args));
  } else if (al_equal(op, "l.cycles")) {
    return al_and(
      al_is_null(args),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(dsts),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(dsts)),
              [&]() -> AlVal {
                return xa_air_v_uniform_dsts_p(dsts, "i64");
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "l.cpu.has")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(dsts),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(dsts)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto ty = xa_air_v_dst_type(al_head(dsts));
                      return al_or(xa_air_v_type_is_p(ty, "b1"), [&]() -> AlVal { return xa_air_v_raw_int_type_p(ty); });
                    }();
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

/// Identify the boxed control and machine operations checked by the extra typing rules.
[[nodiscard]] AlVal xa_air_v_extra_typing_op_p(auto op) {
  return (al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "h.struct.new") ||
    al_equal(op, "h.struct.get") ||
    al_equal(op, "h.case") ||
    al_equal(op, "h.catch.enter") ||
    al_equal(op, "h.catch.exit") ||
    al_equal(op, "h.fuel") ||
    al_equal(op, "h.arena.enter") ||
    al_equal(op, "l.spin-hint") ||
    al_equal(op, "l.cycles") ||
    al_equal(op, "l.cpu.has"));
}

/// Dispatch operand, result and call-signature checks, rejecting operations without a typing rule.
[[nodiscard]] AlVal xa_air_v_check_inst_typing(auto inst, auto valtbl, auto blocks, auto data_map, auto fn_map, auto priv_p, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  if (al_equal(opstr, "l.fence")) {
    if (al_is_null(xa_air_inst_dsts(inst))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        xa_air_inst_src(inst),
        "l.fence cannot have dsts"
      );
    }
  } else if (xa_air_v_typing_mem_op_p(opstr)) {
    return xa_air_v_check_inst_typing_mem(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_conv_op_p(opstr)) {
    return xa_air_v_check_inst_typing_conv(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_cmp_op_p(opstr)) {
    return xa_air_v_check_inst_typing_cmp(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_h_op_p(opstr)) {
    return xa_air_v_check_inst_typing_h(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_vec_a_op_p(opstr)) {
    return xa_air_v_check_inst_typing_vec_a(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_vec_b_op_p(opstr)) {
    return xa_air_v_check_inst_typing_vec_b(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (xa_air_v_typing_misc_op_p(opstr)) {
    return xa_air_v_check_inst_typing_misc(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else if (al_truthy(xa_air_v_typing_w13_op_p(opstr))) {
    return xa_air_v_check_inst_typing_w13(inst, valtbl, fn_name, blk_name, errs);
  } else if (al_equal(opstr, "l.tc.load") || al_equal(opstr, "l.tc.store")) {
    return xa_air_v_check_tc_op(
      opstr,
      xa_air_inst_args(inst),
      xa_air_inst_dsts(inst),
      valtbl,
      priv_p,
      fn_name,
      blk_name,
      xa_air_inst_src(inst),
      errs
    );
  } else if (al_truthy(xa_air_v_extra_typing_op_p(opstr))) {
    if (al_truthy(xa_air_v_extra_typing_p(
      opstr,
      xa_air_inst_args(inst),
      xa_air_inst_dsts(inst),
      valtbl,
      data_map,
      fn_map
    ))) {
      if (al_truthy(xa_air_v_any_call_op_p(opstr))) {
        return xa_air_v_check_inst_typing_sys(
          inst,
          valtbl,
          blocks,
          data_map,
          fn_map,
          priv_p,
          fn_name,
          blk_name,
          errs
        );
      } else {
        return errs;
      }
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        xa_air_inst_src(inst),
        al_cat("Invalid operands or destinations for ", opstr)
      );
    }
  } else if (xa_air_v_typing_sys_op_p(opstr)) {
    return xa_air_v_check_inst_typing_sys(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      errs
    );
  } else {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      xa_air_inst_src(inst),
      al_cat("No typing rule for AIR opcode ", opstr)
    );
  }
}

/// Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64).
[[nodiscard]] AlVal xa_air_v_check_ext_args(auto cargs, auto idx, auto nfixed, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(cargs)) {
    return errs;
  } else {
    const auto a = al_head(cargs);
    const auto aty = xa_air_v_op_type(a, valtbl);
    const auto raw_ok = al_and(
      (!al_is_null(aty)),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_type_is_p(aty, "i64"),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_type_is_p(aty, "ptr"),
              [&]() -> AlVal {
                return al_or(
                  xa_air_v_type_is_p(aty, "f64"),
                  [&]() -> AlVal {
                    return xa_air_v_type_is_p(aty, "f32");
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(raw_ok)) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " arg must be raw i64/ptr/f64/f32 (never val)")
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if ((nfixed > int64_t{0}) &&
        (idx >= nfixed) &&
        (!al_is_null(aty)) &&
        al_truthy(xa_air_v_type_is_p(aty, "f32"))) {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " variadic arg must be promoted (i64/ptr/f64, not f32)")
        );
      } else {
        return e1;
      }
    }();
    return xa_air_v_check_ext_args(
      al_tail(cargs),
      al_fx_add(idx, int64_t{1}),
      nfixed,
      valtbl,
      fn_name,
      blk_name,
      src,
      opstr,
      e2
    );
  }
}

/// Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return.
[[nodiscard]] AlVal xa_air_v_check_ext_call(auto args, auto dsts, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto e0 = [&]() -> AlVal {
    if ((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " arg0 must be (sym C_NAME)")
      );
    }
  }();
  const auto nf_ok = ((!al_is_null(a1)) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(a1)) &&
    (xa_air_v_op_arg1(a1) >= int64_t{0}));
  const auto nfixed = al_if(al_truthy(nf_ok), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return int64_t{0}; });
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(nf_ok)) {
      return e0;
    } else {
      return xa_air_v_push_err(
        e0,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " arg1 must be non-negative (i nfixed)")
      );
    }
  }();
  const auto e2 = [&]() -> AlVal {
    if (al_is_pair(dsts) && al_is_pair(al_tail(dsts))) {
      return xa_air_v_push_err(
        e1,
        fn_name,
        blk_name,
        src,
        al_cat(opstr, " supports at most 1 return value")
      );
    } else if (al_is_pair(dsts)) {
      const auto rty = xa_air_v_dst_type(al_head(dsts));
      if (al_truthy(xa_air_v_type_is_p(rty, "i64")) ||
        al_truthy(xa_air_v_type_is_p(rty, "ptr")) ||
        al_truthy(xa_air_v_type_is_p(rty, "f64")) ||
        al_truthy(xa_air_v_type_is_p(rty, "f32"))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat(opstr, " return must be raw i64/ptr/f64/f32 (never val)")
        );
      }
    } else {
      return e1;
    }
  }();
  const auto cargs = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; });
  return xa_air_v_check_ext_args(
    cargs,
    int64_t{0},
    nfixed,
    valtbl,
    fn_name,
    blk_name,
    src,
    opstr,
    e2
  );
}

/// Verifies instruction operand/result types across arithmetic, memory, control, and call operations.
[[nodiscard]] AlVal xa_air_v_check_inst_types_call_ext_hook(auto opstr, auto args, auto dsts, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw")) {
    return xa_air_v_check_ext_call(args, dsts, valtbl, fn_name, blk_name, src, opstr, errs);
  } else {
    return errs;
  }
}

/// Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes.
[[nodiscard]] AlVal xa_air_v_params_feat_mask(auto params, auto valtbl, auto mask) {
  if (al_is_null(params)) {
    return mask;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto facts = xa_air_v_param_facts(p);
    const auto vty = xa_air_v_val_type(nm, valtbl);
    const auto vfacts = xa_air_v_val_facts(nm, valtbl);
    const auto b2 = ((al_truthy(xa_air_v_type_is_p(ty, "ptr")) || al_truthy(xa_air_v_type_is_p(vty, "ptr"))) ? int64_t{2} : int64_t{0});
    const auto b4 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "young")) ||
        al_truthy(xa_air_v_has_fact_p(vfacts, "young"))) {
        return int64_t{4};
      } else {
        return int64_t{0};
      }
    }();
    const auto b16 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "unique")) ||
        al_truthy(xa_air_v_has_fact_p(vfacts, "unique"))) {
        return int64_t{16};
      } else {
        return int64_t{0};
      }
    }();
    return xa_air_v_params_feat_mask(al_tail(params), valtbl, (mask | ((b2 | b4) | b16)));
  }
}

/// Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans.
[[nodiscard]] AlVal xa_air_v_reg_check_blk_params(auto params, auto b, auto valtbl, auto seen_defs, auto fmask, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(params)) {
    return al_list(seen_defs, errs, fmask);
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto facts = xa_air_v_param_facts(p);
    const auto e0 = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(nm, seen_defs)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          nullptr,
          al_cat("Duplicate SSA definition of ", al_str(nm))
        );
      }
    }();
    const auto ns = al_if((!(al_truthy(xa_sb_has_p(nm, seen_defs)))), [&]() { return xa_sb_put(nm, al_list(ty, b, int64_t{-1}), seen_defs); }, [&]() { return seen_defs; });
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_valid_p(ty))) {
        return e0;
      } else {
        return xa_air_v_push_err(
          e0,
          fn_name,
          blk_name,
          nullptr,
          xa_cat4("Invalid block param type on ", al_str(nm), ": ", al_format_sexp(ty))
        );
      }
    }();
    const auto e2 = xa_air_v_check_facts_list(
      facts,
      fn_name,
      blk_name,
      nullptr,
      al_cat("block param ", al_str(nm)),
      e1
    );
    const auto ve = xa_air_v_val_entry(nm, valtbl);
    const auto e2u = [&]() -> AlVal {
      if ((b == int64_t{0}) &&
        (al_truthy(xa_air_v_has_fact_p(facts, "unique")) ||
          ((!al_is_null(ve)) && al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "unique"))))) {
        return xa_air_v_push_err(
          e2,
          fn_name,
          blk_name,
          nullptr,
          al_cat("Entry block param ", al_cat(al_str(nm), " cannot carry imported unique fact"))
        );
      } else {
        return e2;
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if (al_is_null(ve)) {
        return xa_air_v_push_err(
          e2u,
          fn_name,
          blk_name,
          nullptr,
          al_cat("Block param missing from valtbl: ", al_str(nm))
        );
      } else if (((!al_truthy(xa_air_type_valid_p(ty))) ||
          (!(al_truthy(xa_air_type_valid_p(al_nth(int64_t{1}, ve))))) ||
          al_truthy(xa_air_type_eq_p(ty, al_nth(int64_t{1}, ve)))) &&
        (al_nth(int64_t{3}, ve) == b) &&
        ((al_nth(int64_t{4}, ve) < int64_t{0}) || al_equal(al_str(al_nth(int64_t{5}, ve)), "param"))) {
        return e2u;
      } else {
        return xa_air_v_push_err(
          e2u,
          fn_name,
          blk_name,
          nullptr,
          al_cat("valtbl metadata mismatch for block param ", al_str(nm))
        );
      }
    }();
    const auto b2 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) ||
        ((!al_is_null(ve)) && al_truthy(xa_air_v_type_is_p(al_nth(int64_t{1}, ve), "ptr")))) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    }();
    const auto b4 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "young")) ||
        ((!al_is_null(ve)) && al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "young")))) {
        return int64_t{4};
      } else {
        return int64_t{0};
      }
    }();
    const auto b16 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_fact_p(facts, "unique")) ||
        ((!al_is_null(ve)) && al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "unique")))) {
        return int64_t{16};
      } else {
        return int64_t{0};
      }
    }();
    const auto nmask = (fmask | ((b2 | b4) | b16));
    return xa_air_v_reg_check_blk_params(
      al_tail(params),
      b,
      valtbl,
      ns,
      nmask,
      fn_name,
      blk_name,
      e3
    );
  }
}

/// Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags.
[[nodiscard]] AlVal xa_air_v_reg_check_dsts(auto dsts, auto b, auto i, auto valtbl, auto seen_defs, auto fmask, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(dsts)) {
    return al_list(seen_defs, errs, fmask);
  } else {
    const auto d = al_head(dsts);
    const auto nm = xa_air_v_dst_name(d);
    const auto ty = xa_air_v_dst_type(d);
    const auto e0 = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(nm, seen_defs)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Duplicate SSA definition of ", al_str(nm))
        );
      }
    }();
    const auto ns = al_if((!(al_truthy(xa_sb_has_p(nm, seen_defs)))), [&]() { return xa_sb_put(nm, al_list(ty, b, i), seen_defs); }, [&]() { return seen_defs; });
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_type_valid_p(ty))) {
        return e0;
      } else {
        return xa_air_v_push_err(
          e0,
          fn_name,
          blk_name,
          src,
          xa_cat4("Invalid dst type on ", al_str(nm), ": ", al_format_sexp(ty))
        );
      }
    }();
    const auto ve = xa_air_v_val_entry(nm, valtbl);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(ve)) {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("Dst variable missing from valtbl: ", al_str(nm))
        );
      } else if (((!al_truthy(xa_air_type_valid_p(ty))) ||
          (!(al_truthy(xa_air_type_valid_p(al_nth(int64_t{1}, ve))))) ||
          al_truthy(xa_air_type_eq_p(ty, al_nth(int64_t{1}, ve)))) &&
        (al_nth(int64_t{3}, ve) == b) &&
        (al_nth(int64_t{4}, ve) == i)) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("valtbl metadata mismatch for dst ", al_str(nm))
        );
      }
    }();
    const auto b2 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) ||
        ((!al_is_null(ve)) && al_truthy(xa_air_v_type_is_p(al_nth(int64_t{1}, ve), "ptr")))) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    }();
    const auto b4 = (((!al_is_null(ve)) && al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "young"))) ? int64_t{4} : int64_t{0});
    const auto b16 = (((!al_is_null(ve)) && al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "unique"))) ? int64_t{16} : int64_t{0});
    const auto nmask = (fmask | ((b2 | b4) | b16));
    return xa_air_v_reg_check_dsts(
      al_tail(dsts),
      b,
      i,
      valtbl,
      ns,
      nmask,
      fn_name,
      blk_name,
      src,
      e2
    );
  }
}

/// Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations.
[[nodiscard]] AlVal xa_air_v_check_unique_const_dsts(auto dsts, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(dsts)) {
    return errs;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    const auto facts = xa_air_v_val_facts(nm, valtbl);
    if (al_truthy(xa_air_v_has_fact_p(facts, "unique"))) {
      return xa_air_v_check_unique_const_dsts(
        al_tail(dsts),
        valtbl,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Illegal unique fact on constant/refined value ", al_str(nm))
        )
      );
    } else {
      return xa_air_v_check_unique_const_dsts(al_tail(dsts), valtbl, fn_name, blk_name, src, errs);
    }
  }
}

/// Rejects unique facts attached to destinations of non-allocating instructions.
[[nodiscard]] AlVal xa_air_v_check_unique_nonalloc_dsts(auto dsts, auto opstr, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(dsts)) {
    return errs;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    const auto facts = xa_air_v_val_facts(nm, valtbl);
    if (al_truthy(xa_air_v_has_fact_p(facts, "unique"))) {
      return xa_air_v_check_unique_nonalloc_dsts(
        al_tail(dsts),
        opstr,
        valtbl,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Illegal unique fact on non-allocating op ", opstr, " value ", al_str(nm))
        )
      );
    } else {
      return xa_air_v_check_unique_nonalloc_dsts(
        al_tail(dsts),
        opstr,
        valtbl,
        fn_name,
        blk_name,
        src,
        errs
      );
    }
  }
}

/// Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing.
[[nodiscard]] AlVal xa_air_v_check_insts_struct(auto insts, auto i, auto n, auto b, auto seen_non_refine, auto blocks, auto blkidx, auto valtbl, auto data_map, auto fn_map, auto seen_defs, auto fmask, auto fn_name, auto blk_name, auto priv_p, auto errs) {
  if (i >= n) {
    return al_list(seen_defs, errs, fmask);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_str(op);
    const auto args = xa_air_inst_args(inst);
    const auto dsts = xa_air_inst_dsts(inst);
    const auto facts = xa_air_inst_facts(inst);
    const auto attrs = xa_air_inst_attrs(inst);
    const auto src = xa_air_inst_src(inst);
    const auto info = xa_air_op_info(op);
    const auto nargs = xa_list_len(args);
    const auto e1 = [&]() -> AlVal {
      if (al_is_null(info)) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          al_cat("Unknown instruction op ", opstr)
        );
      } else {
        const auto catstr = al_str(al_nth(int64_t{1}, info));
        const auto min_a = al_nth(int64_t{2}, info);
        const auto max_a = al_nth(int64_t{3}, info);
        const auto ea = [&]() -> AlVal {
          if (al_equal(catstr, "op")) {
            return errs;
          } else {
            return xa_air_v_push_err(
              errs,
              fn_name,
              blk_name,
              src,
              xa_cat4("Expected op category \"op\" for ", opstr, ", got ", catstr)
            );
          }
        }();
        const auto eb = [&]() -> AlVal {
          if ((nargs >= min_a) && (al_is_null(max_a) || (max_a < int64_t{0}) || (nargs <= max_a))) {
            return ea;
          } else {
            return xa_air_v_push_err(
              ea,
              fn_name,
              blk_name,
              src,
              xa_cat5(
                "Arg count mismatch for ",
                opstr,
                ": got ",
                al_str(nargs),
                xa_cat5(", expected [", al_str(min_a), "..", al_str(max_a), "]")
              )
            );
          }
        }();
        return eb;
      }
    }();
    const auto flags = xa_air_v_op_flags(info);
    const auto is_refine = (al_equal(opstr, "h.refine") || (!((flags & int64_t{4}) == int64_t{0})));
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(is_refine) && al_truthy(seen_non_refine)) {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("Pinned op ", opstr, " must appear only in the leading prefix of block")
        );
      } else {
        return e1;
      }
    }();
    const auto next_non_refine = al_if(al_truthy(is_refine), [&]() { return seen_non_refine; }, [&]() { return true; });
    const auto dres = xa_air_v_reg_check_dsts(
      dsts,
      b,
      i,
      valtbl,
      seen_defs,
      fmask,
      fn_name,
      blk_name,
      src,
      e2
    );
    const auto ns = al_nth(int64_t{0}, dres);
    const auto e3 = al_nth(int64_t{1}, dres);
    const auto fmask1 = al_nth(int64_t{2}, dres);
    const auto is_catch_ent = ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter"));
    const auto b32 = (al_truthy(is_catch_ent) ? int64_t{32} : int64_t{0});
    const auto b64 = (((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) ? int64_t{64} : int64_t{0});
    const auto b1 = [&]() -> AlVal {
      if ((!((flags & int64_t{96}) == int64_t{0})) ||
        al_equal(opstr, "h.arena.enter") ||
        al_equal(opstr, "h.arena.exit")) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }();
    const auto is_ptr_op = (al_equal(opstr, "l.alloc") ||
      al_equal(opstr, "l.alloc.fill") ||
      al_equal(opstr, "l.addr") ||
      al_equal(opstr, "l.tag"));
    const auto b2 = (al_truthy(is_ptr_op) ? int64_t{2} : int64_t{0});
    const auto b4 = [&]() -> AlVal {
      if (al_truthy(is_ptr_op) ||
        al_truthy(xa_air_v_wb_op_p(opstr)) ||
        al_truthy(xa_air_v_has_fact_p(facts, "young")) ||
        (al_equal(opstr, "h.refine") && al_truthy(xa_air_v_args_have_young_fact_p(args)))) {
        return int64_t{4};
      } else {
        return int64_t{0};
      }
    }();
    const auto b8 = (al_truthy(xa_air_v_consuming_op_p(opstr, flags, attrs)) ? int64_t{8} : int64_t{0});
    const auto unique_fact_p = xa_air_v_has_fact_p(facts, "unique");
    const auto b16 = (al_truthy(unique_fact_p) ? int64_t{16} : int64_t{0});
    const auto nmask = (fmask1 | ((b1 | b2) | ((b4 | b8) | (b16 | (b32 | b64)))));
    const auto e4a = al_if(al_is_null(facts), [&]() { return e3; }, [&]() { return xa_air_v_check_facts_list(facts, fn_name, blk_name, src, al_cat("inst ", opstr), e3); });
    const auto e4 = [&]() -> AlVal {
      if (al_is_null(xa_air_v_get_attr(attrs, "ret-guard"))) {
        return e4a;
      } else {
        return xa_air_v_push_err(
          e4a,
          fn_name,
          blk_name,
          src,
          al_cat("ret-guard attribute is only valid on tailcall terminators, not ", opstr)
        );
      }
    }();
    const auto e5 = xa_air_v_check_op_list(
      args,
      blocks,
      blkidx,
      valtbl,
      data_map,
      fn_name,
      blk_name,
      src,
      is_catch_ent,
      e4
    );
    const auto e6 = [&]() -> AlVal {
      if (al_equal(opstr, "h.const") ||
        al_equal(opstr, "h.refine") ||
        (al_truthy(xa_air_v_has_imm_data_arg_p(args)) &&
          (al_equal(opstr, "l.addr") || al_equal(opstr, "l.tag") || al_equal(opstr, "l.copy")))) {
        const auto ea = xa_air_v_check_unique_const_dsts(dsts, valtbl, fn_name, blk_name, src, e5);
        if (al_truthy(unique_fact_p)) {
          return xa_air_v_push_err(ea, fn_name, blk_name, src, al_cat("Illegal unique fact on ", opstr));
        } else {
          return ea;
        }
      } else if (!(al_truthy(xa_air_v_unique_alloc_inst_p(opstr, args, attrs)))) {
        const auto ea = xa_air_v_check_unique_nonalloc_dsts(dsts, opstr, valtbl, fn_name, blk_name, src, e5);
        if (al_truthy(unique_fact_p)) {
          return xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            al_cat("Illegal unique fact on non-allocating op ", opstr)
          );
        } else {
          return ea;
        }
      } else {
        return e5;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (al_truthy(is_catch_ent)) {
        if ((nargs == int64_t{1}) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
          return e6;
        } else {
          return xa_air_v_push_err(
            e6,
            fn_name,
            blk_name,
            src,
            "h.catch.enter requires exactly 1 (blk HANDLER) argument"
          );
        }
      } else {
        return e6;
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_air_v_check_ptr_mem(
      opstr,
      args,
      dsts,
      valtbl,
      priv_p,
      fn_name,
      blk_name,
      src,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_air_v_check_const_offset(
      opstr,
      args,
      valtbl,
      blocks,
      fn_name,
      blk_name,
      src,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_air_v_check_atomic(
      opstr,
      flags,
      args,
      attrs,
      valtbl,
      blocks,
      fn_name,
      blk_name,
      src,
      _x_th_3
    );
    [[maybe_unused]] const auto _x_th_5 = xa_air_v_check_inst_typing(
      inst,
      valtbl,
      blocks,
      data_map,
      fn_map,
      priv_p,
      fn_name,
      blk_name,
      _x_th_4
    );
    return xa_air_v_check_insts_struct(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      next_non_refine,
      blocks,
      blkidx,
      valtbl,
      data_map,
      fn_map,
      ns,
      nmask,
      fn_name,
      blk_name,
      priv_p,
      _x_th_5
    );
  }
}

/// Returns true when every element of a return/parameter type list is tagged `val`.
[[nodiscard]] AlVal xa_air_v_all_val_types_p(auto ts) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_truthy(xa_air_v_type_is_p(al_head(ts), "val"))) {
    return xa_air_v_all_val_types_p(al_tail(ts));
  } else {
    return nullptr;
  }
}

/// Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes.
[[nodiscard]] AlVal xa_air_v_ret_guard_kind_valid_p(auto k) {
  return (al_is_str(k) &&
    (al_equal(k, "any") ||
      al_equal(k, "fix") ||
      al_equal(k, "f64") ||
      al_equal(k, "string") ||
      al_equal(k, "symbol") ||
      al_equal(k, "pair") ||
      al_equal(k, "list") ||
      al_equal(k, "vec") ||
      al_equal(k, "map") ||
      al_equal(k, "closure") ||
      al_equal(k, "slice") ||
      al_equal(k, "pid") ||
      al_equal(k, "i64-vec") ||
      al_equal(k, "f64-vec") ||
      al_equal(k, "f32-vec") ||
      al_equal(k, "i32-vec") ||
      al_equal(k, "u8-vec") ||
      al_equal(k, "number") ||
      al_equal(k, "bigint") ||
      al_equal(k, "future") ||
      al_equal(k, "raw-f64-struct") ||
      al_equal(k, "raw-i64-struct") ||
      al_equal(k, "ext-bytes") ||
      al_equal(k, "mut-bytes")));
}

/// Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results.
[[nodiscard]] AlVal xa_air_v_rt_returns_val_p(auto cname, auto fn_map) {
  const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(cname, fn_map); });
  if (!al_is_null(callee)) {
    return xa_air_v_all_val_types_p(xa_air_fn_rets(callee));
  } else if (!al_is_str(cname)) {
    return nullptr;
  } else if (al_equal(cname, "rt_call_clo") || al_equal(cname, "rt_call_clo_vec")) {
    return true;
  } else if ((al_len(cname) >= int64_t{5}) && al_equal(al_sub(cname, int64_t{0}, int64_t{5}), "rt_b_")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
/// guard kind and the caller must return exactly one `val` (not var-results).
[[nodiscard]] AlVal xa_air_v_check_tailcall_rg(auto rk, auto opstr, auto fn_map, auto fn_rets, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto cur_fn = xa_sb_get_val(fn_name, fn_map);
  const auto vr_p = al_if(al_is_null(cur_fn), [&]() { return nullptr; }, [&]() { return xa_air_v_has_attr_p(xa_air_fn_attrs(cur_fn), "var-results"); });
  if (!al_truthy(xa_air_v_ret_guard_kind_valid_p(rk))) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      al_cat("Invalid ret-guard kind on ", opstr)
    );
  } else if (al_truthy(vr_p) ||
    (!(al_is_pair(fn_rets) &&
      al_is_null(al_tail(fn_rets)) &&
      al_truthy(xa_air_v_type_is_p(al_head(fn_rets), "val"))))) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      al_cat(opstr, " ret-guard requires single val return signature")
    );
  } else {
    return errs;
  }
}

/// Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
/// hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
[[nodiscard]] AlVal xa_air_v_check_tailcall_rets(auto cname, auto cre_ts, auto fn_rets, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_truthy(xa_air_v_all_val_types_p(cre_ts)) &&
    al_truthy(xa_air_v_all_val_types_p(fn_rets)) &&
    (xa_list_len(cre_ts) <= xa_list_len(fn_rets))) {
    return errs;
  } else {
    return xa_air_v_check_type_lists_match(
      cre_ts,
      fn_rets,
      int64_t{0},
      cname,
      fn_name,
      blk_name,
      src,
      opstr,
      errs
    );
  }
}

/// Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
/// hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
[[nodiscard]] AlVal xa_air_v_check_tailcall_direct(auto cname, auto callee, auto args, auto rg_a, auto valtbl, auto fn_rets, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  const auto eb = xa_air_v_check_call_sig_args(
    al_tail(args),
    xa_air_fn_params(callee),
    int64_t{0},
    cname,
    valtbl,
    fn_name,
    blk_name,
    src,
    opstr,
    errs
  );
  const auto cre_ts = xa_air_fn_rets(callee);
  if (!al_is_null(rg_a)) {
    if (al_truthy(xa_air_v_all_val_types_p(cre_ts))) {
      return eb;
    } else {
      return xa_air_v_push_err(
        eb,
        fn_name,
        blk_name,
        src,
        xa_cat4(opstr, " to ", cname, " ret-guard callee must return val results")
      );
    }
  } else {
    return xa_air_v_check_tailcall_rets(cname, cre_ts, fn_rets, fn_name, blk_name, src, opstr, eb);
  }
}

/// True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
/// dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
[[nodiscard]] AlVal xa_air_v_rt_tagged_val_name_p(auto cname) {
  return (al_is_str(cname) &&
    (!(al_equal(cname, "rt_b_error"))) &&
    (al_equal(cname, "rt_call_clo") ||
      al_equal(cname, "rt_call_clo_vec") ||
      ((al_len(cname) >= int64_t{5}) && al_equal(al_sub(cname, int64_t{0}, int64_t{5}), "rt_b_"))));
}

/// Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s.
[[nodiscard]] AlVal xa_air_v_tailcall_val_ret_msg(auto head, auto fn_rets) {
  return al_cat(head, (al_is_null(fn_rets) ? " requires an all-val caller return signature (the caller returns no values)" : " requires an all-val caller return signature"));
}

/// Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
/// callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
/// unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
[[nodiscard]] AlVal xa_air_v_check_tailcall_term(auto term, auto opstr, auto args, auto valtbl, auto fn_map, auto fn_rets, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto xargs = [&]() -> AlVal {
    if (al_equal(opstr, "tailcall.rt")) {
      if (al_equal(xa_air_v_callee_name(args), "rt_b_funcall") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        return al_tail(al_tail(args));
      } else {
        return nullptr;
      }
    } else if (al_is_pair(args)) {
      return al_tail(args);
    } else {
      return nullptr;
    }
  }();
  const auto exqw = al_if(al_is_null(xargs), [&]() { return int64_t{0}; }, [&]() { return xa_air_v_extra_qwords_ops(xargs, valtbl, int64_t{0}, int64_t{0}, int64_t{0}); });
  const auto ea0 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, errs);
  const auto rg_a = xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard");
  const auto ea = [&]() -> AlVal {
    if (al_is_null(rg_a)) {
      return ea0;
    } else {
      return xa_air_v_check_tailcall_rg(
        al_tail(rg_a),
        opstr,
        fn_map,
        fn_rets,
        fn_name,
        blk_name,
        src,
        ea0
      );
    }
  }();
  const auto cname = xa_air_v_callee_name(args);
  const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(cname, fn_map); });
  if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
    if (al_is_null(callee)) {
      return ea;
    } else {
      return xa_air_v_check_tailcall_direct(
        cname,
        callee,
        args,
        rg_a,
        valtbl,
        fn_rets,
        fn_name,
        blk_name,
        src,
        opstr,
        ea
      );
    }
  } else if (al_equal(opstr, "tailcall.rt") && (!al_is_null(rg_a))) {
    if (al_truthy(xa_air_v_rt_returns_val_p(cname, fn_map))) {
      return ea;
    } else {
      return xa_air_v_push_err(
        ea,
        fn_name,
        blk_name,
        src,
        al_cat("tailcall.rt ret-guard target must return tagged val: ", al_str(cname))
      );
    }
  } else if (al_equal(opstr, "tailcall.rt") && (!al_is_null(callee))) {
    return xa_air_v_check_tailcall_rets(
      cname,
      xa_air_fn_rets(callee),
      fn_rets,
      fn_name,
      blk_name,
      src,
      opstr,
      ea
    );
  } else if ((!al_is_null(rg_a)) ||
    (al_is_pair(fn_rets) && al_truthy(xa_air_v_all_val_types_p(fn_rets)))) {
    return ea;
  } else if (al_equal(opstr, "tailcall.clo")) {
    return xa_air_v_push_err(
      ea,
      fn_name,
      blk_name,
      src,
      xa_air_v_tailcall_val_ret_msg("tailcall.clo", fn_rets)
    );
  } else if (al_equal(opstr, "tailcall.rt") && al_truthy(xa_air_v_rt_tagged_val_name_p(cname))) {
    return xa_air_v_push_err(
      ea,
      fn_name,
      blk_name,
      src,
      xa_air_v_tailcall_val_ret_msg(al_cat("tailcall.rt to ", cname), fn_rets)
    );
  } else {
    return ea;
  }
}

/// Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs.
[[nodiscard]] AlVal xa_air_v_check_term_struct(auto term, auto blocks, auto blkidx, auto valtbl, auto data_map, auto fn_map, auto fn_rets, auto fn_name, auto blk_name, auto allow_leaf_bail_p, auto errs) {
  if (al_is_null(term)) {
    return xa_air_v_push_err(errs, fn_name, blk_name, nullptr, "Block is missing a terminator");
  } else {
    const auto op = xa_air_term_op(term);
    const auto opstr = al_str(op);
    const auto args = xa_air_term_args(term);
    const auto src = xa_air_term_src(term);
    const auto info = xa_air_op_info(op);
    const auto nargs = xa_list_len(args);
    const auto e1 = [&]() -> AlVal {
      if (al_is_null(info)) {
        return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat("Unknown terminator op ", opstr));
      } else {
        const auto catstr = al_str(al_nth(int64_t{1}, info));
        const auto min_a = al_nth(int64_t{2}, info);
        const auto max_a = al_nth(int64_t{3}, info);
        const auto ea = [&]() -> AlVal {
          if (al_equal(catstr, "term")) {
            return errs;
          } else {
            return xa_air_v_push_err(
              errs,
              fn_name,
              blk_name,
              src,
              xa_cat4("Expected term category \"term\" for ", opstr, ", got ", catstr)
            );
          }
        }();
        const auto eb = [&]() -> AlVal {
          if ((nargs >= min_a) && (al_is_null(max_a) || (max_a < int64_t{0}) || (nargs <= max_a))) {
            return ea;
          } else {
            return xa_air_v_push_err(
              ea,
              fn_name,
              blk_name,
              src,
              xa_cat5(
                "Terminator arg count mismatch for ",
                opstr,
                ": got ",
                al_str(nargs),
                xa_cat5(", expected [", al_str(min_a), "..", al_str(max_a), "]")
              )
            );
          }
        }();
        return eb;
      }
    }();
    const auto attrs = xa_air_term_attrs(term);
    const auto e1a = [&]() -> AlVal {
      if (al_is_pair(attrs) && (xa_air_v_ord_attr_count(attrs) > int64_t{0})) {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          "Ordering attributes are not valid on terminators"
        );
      } else {
        return e1;
      }
    }();
    const auto e2a = xa_air_v_check_op_list(
      args,
      blocks,
      blkidx,
      valtbl,
      data_map,
      fn_name,
      blk_name,
      src,
      nullptr,
      e1a
    );
    const auto e2 = [&]() -> AlVal {
      if ((!al_truthy(xa_air_v_tailcall_op_p(opstr))) &&
        (!(al_is_null(xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard"))))) {
        return xa_air_v_push_err(
          e2a,
          fn_name,
          blk_name,
          src,
          al_cat("ret-guard attribute is only valid on tailcall terminators, not ", opstr)
        );
      } else {
        return e2a;
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if (al_equal(opstr, "ret")) {
        const auto mvc = xa_air_v_count_mv_ops(args, valtbl, int64_t{0}, int64_t{0});
        const auto ea = xa_air_v_check_mv_counts(al_head(mvc), al_tail(mvc), "ret", fn_name, blk_name, src, e2);
        return xa_air_v_check_ret_types(
          args,
          fn_rets,
          xa_air_v_has_attr_p(xa_air_fn_attrs(xa_sb_get_val(fn_name, fn_map)), "var-results"),
          int64_t{0},
          fn_name,
          blk_name,
          src,
          valtbl,
          ea
        );
      } else if (al_equal(opstr, "h.catch-ret")) {
        const auto mvc = xa_air_v_count_mv_ops(args, valtbl, int64_t{0}, int64_t{0});
        const auto ea = xa_air_v_check_mv_counts(
          al_head(mvc),
          int64_t{0},
          "h.catch-ret",
          fn_name,
          blk_name,
          src,
          e2
        );
        if (al_tail(mvc) > int64_t{0}) {
          return xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            "h.catch-ret does not support FP/SIMD operands"
          );
        } else {
          return ea;
        }
      } else if (al_equal(opstr, "jump")) {
        if ((nargs == int64_t{1}) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
          return e2;
        } else {
          return xa_air_v_push_err(e2, fn_name, blk_name, src, "jump requires single blk-ref argument");
        }
      } else if (al_equal(opstr, "br")) {
        const auto ea = [&]() -> AlVal {
          if (nargs == int64_t{3}) {
            const auto cty = xa_air_v_op_type(al_head(args), valtbl);
            if ((!al_is_null(cty)) && al_truthy(xa_air_v_type_is_p(cty, "b1"))) {
              return e2;
            } else {
              return xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                al_cat("br condition must have type b1, got ", al_format_sexp(cty))
              );
            }
          } else {
            return e2;
          }
        }();
        if ((nargs == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("blk-ref")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("blk-ref"))) {
          return ea;
        } else {
          return xa_air_v_push_err(ea, fn_name, blk_name, src, "br requires two blk-ref targets");
        }
      } else if (al_equal(opstr, "switch")) {
        if (al_is_pair(args)) {
          const auto sty = xa_air_v_op_type(al_head(args), valtbl);
          const auto ea = [&]() -> AlVal {
            if ((!al_is_null(sty)) &&
              (al_truthy(xa_air_v_type_is_p(sty, "val")) || al_truthy(xa_air_v_raw_int_type_p(sty)))) {
              return e2;
            } else {
              return xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                al_cat("switch scrutinee must be val or raw integer, got ", al_format_sexp(sty))
              );
            }
          }();
          return xa_air_v_check_switch_arms(al_tail(args), AlMap{}, fn_name, blk_name, src, ea);
        } else {
          return e2;
        }
      } else if (al_equal(opstr, "trap")) {
        return xa_air_v_check_trap_term(args, fn_name, blk_name, src, allow_leaf_bail_p, e2);
      } else if (al_truthy(xa_air_v_tailcall_op_p(opstr))) {
        return xa_air_v_check_tailcall_term(
          term,
          opstr,
          args,
          valtbl,
          fn_map,
          fn_rets,
          fn_name,
          blk_name,
          src,
          e2
        );
      } else {
        return e2;
      }
    }();
    return e3;
  }
}

/// Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
/// `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
[[nodiscard]] AlVal xa_air_v_check_blks_struct(auto blocks, auto b, auto nb, auto blkidx, auto valtbl, auto data_map, auto fn_map, auto fn_rets, auto seen_defs, auto fmask, auto fn_name, auto priv_p, auto allow_leaf_bail_p, auto errs) {
  if (b >= nb) {
    return al_list(seen_defs, errs, fmask);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto bid0 = xa_sb_get_val(bname, blkidx);
    const auto e1 = al_if((al_is_null(bid0) || (!(bid0 == b))), [&]() { return xa_air_v_push_err(errs, fn_name, bname, nullptr, "Block index mismatch in blkidx"); }, [&]() { return errs; });
    const auto pres = xa_air_v_reg_check_blk_params(
      xa_air_blk_params(blk),
      b,
      valtbl,
      seen_defs,
      fmask,
      fn_name,
      bname,
      e1
    );
    const auto ns1 = al_nth(int64_t{0}, pres);
    const auto e2 = al_nth(int64_t{1}, pres);
    const auto fm1 = al_nth(int64_t{2}, pres);
    const auto ires = xa_air_v_check_insts_struct(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      b,
      nullptr,
      blocks,
      blkidx,
      valtbl,
      data_map,
      fn_map,
      ns1,
      fm1,
      fn_name,
      bname,
      priv_p,
      e2
    );
    const auto ns2 = al_nth(int64_t{0}, ires);
    const auto fm2 = al_nth(int64_t{2}, ires);
    [[maybe_unused]] const auto _x_th_1 = ires;
    [[maybe_unused]] const auto _x_th_2 = al_nth(int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_v_check_term_struct(
      xa_air_blk_term(blk),
      blocks,
      blkidx,
      valtbl,
      data_map,
      fn_map,
      fn_rets,
      fn_name,
      bname,
      allow_leaf_bail_p,
      _x_th_2
    );
    return xa_air_v_check_blks_struct(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      valtbl,
      data_map,
      fn_map,
      fn_rets,
      ns2,
      fm2,
      fn_name,
      priv_p,
      allow_leaf_bail_p,
      _x_th_3
    );
  }
}

/// Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities.
[[nodiscard]] AlVal xa_air_v_caps_to_mask(auto caps, auto acc, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(caps)) {
    return al_cons(acc, errs);
  } else {
    const auto c = al_head(caps);
    if (al_is_int(c)) {
      return xa_air_v_caps_to_mask(al_tail(caps), (acc | c), fn_name, blk_name, src, errs);
    } else {
      const auto b = xa_air_cap_bit(al_str(c));
      if (al_is_int(b) && (!(b == int64_t{0}))) {
        return xa_air_v_caps_to_mask(al_tail(caps), (acc | b), fn_name, blk_name, src, errs);
      } else {
        return xa_air_v_caps_to_mask(
          al_tail(caps),
          acc,
          fn_name,
          blk_name,
          src,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            al_cat("Unknown capability ", al_str(c))
          )
        );
      }
    }
  }
}

/// Verifies each required capability in a list against a function's allowed capability set.
[[nodiscard]] AlVal xa_air_v_check_req_cap_list(auto reqs, auto allowed, auto fn_name, auto blk_name, auto src, auto ctx, auto errs) {
  if (al_is_null(reqs)) {
    return errs;
  } else {
    const auto r = al_head(reqs);
    if (al_is_int(r)) {
      if ((r == int64_t{0}) || al_truthy(xa_air_cap_allowed_p(r, allowed))) {
        return xa_air_v_check_req_cap_list(al_tail(reqs), allowed, fn_name, blk_name, src, ctx, errs);
      } else {
        return xa_air_v_check_req_cap_list(
          al_tail(reqs),
          allowed,
          fn_name,
          blk_name,
          src,
          ctx,
          xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4("Capability violation in ", ctx, ": requires ", al_str(r))
          )
        );
      }
    } else if (xa_air_cap_bit(al_str(r)) == int64_t{0}) {
      return xa_air_v_check_req_cap_list(
        al_tail(reqs),
        allowed,
        fn_name,
        blk_name,
        src,
        ctx,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Unknown capability ", al_str(r), " in ", ctx)
        )
      );
    } else if (al_truthy(xa_air_cap_allowed_p(al_str(r), allowed))) {
      return xa_air_v_check_req_cap_list(al_tail(reqs), allowed, fn_name, blk_name, src, ctx, errs);
    } else {
      return xa_air_v_check_req_cap_list(
        al_tail(reqs),
        allowed,
        fn_name,
        blk_name,
        src,
        ctx,
        xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Capability violation in ", ctx, ": requires ", al_str(r))
        )
      );
    }
  }
}

/// Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities.
[[nodiscard]] AlVal xa_air_v_check_cap_allowed(auto req, auto allowed, auto fn_name, auto blk_name, auto src, auto ctx, auto errs) {
  if (al_is_null(req) || al_equal(req, int64_t{0})) {
    return errs;
  } else if (al_is_int(allowed)) {
    if (al_is_int(req)) {
      if ((req == int64_t{0}) || al_truthy(xa_air_cap_allowed_p(req, allowed))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Capability violation in ", ctx, ": requires ", al_format_sexp(req))
        );
      }
    } else if (al_is_pair(req)) {
      const auto mr = xa_air_v_caps_to_mask(req, int64_t{0}, fn_name, blk_name, src, errs);
      const auto rmask = al_head(mr);
      const auto e1 = al_tail(mr);
      if ((rmask == int64_t{0}) || al_truthy(xa_air_cap_allowed_p(rmask, allowed))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          xa_cat4("Capability violation in ", ctx, ": requires ", al_format_sexp(req))
        );
      }
    } else {
      const auto rmask = xa_air_cap_bit(al_str(req));
      if (al_is_null(rmask) || (rmask == int64_t{0})) {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Unknown capability ", al_str(req), " in ", ctx)
        );
      } else if (al_truthy(xa_air_cap_allowed_p(rmask, allowed))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          fn_name,
          blk_name,
          src,
          xa_cat4("Capability violation in ", ctx, ": requires ", al_str(req))
        );
      }
    }
  } else if (al_is_pair(req)) {
    return xa_air_v_check_req_cap_list(req, allowed, fn_name, blk_name, src, ctx, errs);
  } else {
    if (xa_air_cap_bit(al_str(req)) == int64_t{0}) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        xa_cat4("Unknown capability ", al_str(req), " in ", ctx)
      );
    } else if (al_truthy(xa_air_cap_allowed_p(al_str(req), allowed))) {
      return errs;
    } else {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        xa_cat4("Capability violation in ", ctx, ": requires ", al_str(req))
      );
    }
  }
}

/// Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities.
[[nodiscard]] AlVal xa_air_v_check_attr_caps(auto attrs, auto allowed, auto fn_name, auto blk_name, auto src, auto opstr, auto errs, auto has_cap) {
  if (al_is_null(attrs)) {
    return al_cons(has_cap, errs);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) && al_equal(al_str(al_head(a)), "cap") && al_is_pair(al_tail(a))) {
      const auto e1 = xa_air_v_check_cap_allowed(
        al_nth(int64_t{1}, a),
        allowed,
        fn_name,
        blk_name,
        src,
        opstr,
        errs
      );
      return xa_air_v_check_attr_caps(
        al_tail(attrs),
        allowed,
        fn_name,
        blk_name,
        src,
        opstr,
        e1,
        true
      );
    } else if (al_is_pair(a) && al_equal(al_str(al_head(a)), "caps")) {
      const auto e1 = xa_air_v_check_cap_allowed(al_tail(a), allowed, fn_name, blk_name, src, opstr, errs);
      return xa_air_v_check_attr_caps(
        al_tail(attrs),
        allowed,
        fn_name,
        blk_name,
        src,
        opstr,
        e1,
        al_or(has_cap, [&]() -> AlVal { return (!al_is_null(al_tail(a))); })
      );
    } else {
      return xa_air_v_check_attr_caps(
        al_tail(attrs),
        allowed,
        fn_name,
        blk_name,
        src,
        opstr,
        errs,
        has_cap
      );
    }
  }
}

/// `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
/// target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
/// no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
[[nodiscard]] AlVal xa_air_v_eff_add(auto acc, auto op, auto args, auto attrs, auto fn_map) {
  if (al_eq(acc, al_sym("unk"))) {
    return acc;
  } else {
    const auto opstr = al_str(op);
    const auto cn = xa_air_v_callee_name(args);
    const auto dep = xa_air_v_eff_dep(opstr, args, fn_map);
    const auto pa = xa_air_v_get_attr(attrs, "pure");
    const auto am = xa_air_v_cap_minus(
      xa_air_v_attrs_req_mask(attrs, int64_t{0}),
      xa_air_v_clo_decl_mask(opstr, args, fn_map)
    );
    const auto ext = al_if((al_equal(opstr, "h.clo.new") && (!al_truthy(xa_air_v_dyn_thunk_p(cn)))), [&]() { return xa_air_v_clo_ext(cn, fn_map); }, [&]() { return nullptr; });
    if (al_is_null(dep) && al_truthy(xa_air_v_call_op_p(opstr)) && al_is_str(cn)) {
      return al_sym("unk");
    } else {
      return al_cons(((al_head(acc) | xa_air_v_req_mask(xa_air_v_op_extra_cap(xa_air_op_info(op)), int64_t{0})) | ((am | xa_air_v_req_mask(
        al_if(al_is_null(ext), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ext); }),
        int64_t{0}
      )) | [&]() -> AlVal {
        if ((al_equal(opstr, "call.clo") ||
            al_equal(opstr, "tailcall.clo") ||
            al_equal(opstr, "h.mv.call")) &&
          (al_is_null(pa) || al_is_null(al_tail(pa)))) {
          return int64_t{256};
        } else {
          return int64_t{0};
        }
      }())), al_if(al_is_null(dep), [&]() { return al_tail(acc); }, [&]() { return al_cons(dep, al_tail(acc)); }));
    }
  }
}

/// `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add).
[[nodiscard]] AlVal xa_air_v_eff_insts(auto insts, auto i, auto n, auto fn_map, auto acc) {
  if (al_eq(acc, al_sym("unk")) || (i >= n)) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_air_v_eff_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fn_map,
      xa_air_v_eff_add(
        acc,
        xa_air_inst_op(ins),
        xa_air_inst_args(ins),
        xa_air_inst_attrs(ins),
        fn_map
      )
    );
  }
}

/// `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk.
[[nodiscard]] AlVal xa_air_v_eff_blks(auto blocks, auto b, auto nb, auto fn_map, auto acc) {
  if (al_eq(acc, al_sym("unk")) || (b >= nb)) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto a1 = xa_air_v_eff_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), fn_map, acc);
    const auto tm = xa_air_blk_term(blk);
    return xa_air_v_eff_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fn_map,
      [&]() -> AlVal {
        if (al_is_null(tm)) {
          return a1;
        } else {
          return xa_air_v_eff_add(
            a1,
            xa_air_term_op(tm),
            xa_air_term_args(tm),
            xa_air_term_attrs(tm),
            fn_map
          );
        }
      }()
    );
  }
}

/// Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask.
[[nodiscard]] AlVal xa_air_v_check_op_caps_eff(auto op, auto args, auto attrs, auto src, auto priv_p, auto fn_caps, auto fn_map, auto fn_name, auto blk_name, auto used_eff, auto errs) {
  const auto opstr = al_str(op);
  const auto info = xa_air_op_info(op);
  const auto op_eff = xa_air_v_op_eff(info);
  const auto op_flags = xa_air_v_op_flags(info);
  const auto aeres = xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr);
  const auto has_attr_eff = al_head(aeres);
  const auto attr_eff = al_tail(aeres);
  const auto extra_cap = xa_air_v_op_extra_cap(info);
  const auto ffi_i2p_p = [&]() -> AlVal {
    const auto ca = xa_air_v_get_attr(attrs, "cap");
    return al_and(
      (!al_is_null(ca)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(al_tail(ca)), "ffi"),
          [&]() -> AlVal {
            return al_or(
              al_equal(opstr, "l.i64.to.ptr"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(opstr, "call.ext"),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(opstr, "l.sym.addr"),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(args),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto sn = al_str(xa_air_v_op_arg1(al_head(args)));
                                  return ((al_len(sn) >= int64_t{11}) && al_string_eq_at(sn, int64_t{0}, "__alien_cb_"));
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
  }();
  const auto e0 = [&]() -> AlVal {
    if (al_is_null(priv_p) &&
      al_is_null(ffi_i2p_p) &&
      (!((op_flags & int64_t{1024}) == int64_t{0}))) {
      return xa_air_v_push_err(
        errs,
        fn_name,
        blk_name,
        src,
        al_cat("Privileged op ", al_cat(opstr, " requires privileged module"))
      );
    } else {
      return errs;
    }
  }();
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(priv_p)) {
      return e0;
    } else {
      const auto ea = xa_air_v_check_cap_allowed(extra_cap, fn_caps, fn_name, blk_name, src, opstr, e0);
      const auto cr = xa_air_v_check_attr_caps(
        attrs,
        xa_air_v_attr_allowed(opstr, args, fn_caps, fn_map),
        fn_name,
        blk_name,
        src,
        opstr,
        ea,
        nullptr
      );
      const auto has_cap = al_head(cr);
      const auto eb = al_tail(cr);
      const auto ec = [&]() -> AlVal {
        if (al_equal(opstr, "l.sys") && al_is_null(has_cap)) {
          return xa_air_v_push_err(
            eb,
            fn_name,
            blk_name,
            src,
            "l.sys requires explicit (cap ...) attribute in non-privileged module"
          );
        } else {
          return eb;
        }
      }();
      if (al_equal(opstr, "call.clo") ||
        al_equal(opstr, "tailcall.clo") ||
        al_equal(opstr, "h.mv.call")) {
        const auto pa = xa_air_v_get_attr(attrs, "pure");
        if ((!al_is_null(pa)) && (!al_is_null(al_tail(pa)))) {
          return ec;
        } else {
          return xa_air_v_check_cap_allowed("dyn", fn_caps, fn_name, blk_name, src, opstr, ec);
        }
      } else if (al_equal(opstr, "h.clo.new")) {
        const auto cname = xa_air_v_callee_name(args);
        const auto local = xa_air_v_clo_local(cname, fn_map);
        const auto ext = xa_air_v_clo_ext(cname, fn_map);
        if ((al_truthy(local) || al_truthy(ext)) && (!al_truthy(xa_air_v_dyn_thunk_p(cname)))) {
          return xa_air_v_check_cap_allowed(
            al_if(al_truthy(local), [&]() { return xa_air_v_fn_eff_caps(cname, local, fn_map); }, [&]() { return al_nth(int64_t{2}, ext); }),
            fn_caps,
            fn_name,
            blk_name,
            src,
            xa_cat3(opstr, " ", cname),
            ec
          );
        } else {
          return ec;
        }
      } else {
        return ec;
      }
    }
  }();
  const auto rg_a = xa_air_v_get_attr(attrs, "ret-guard");
  const auto rg_trap = (((!al_is_null(rg_a)) && (!(al_equal(al_tail(rg_a), "any")))) ? int64_t{32} : int64_t{0});
  if (al_truthy(xa_air_v_call_op_p(opstr))) {
    const auto cname = xa_air_v_callee_name(args);
    const auto is_nontail = (al_equal(opstr, "call") || al_equal(opstr, "call.u"));
    const auto call_trap = ((al_truthy(is_nontail) ? int64_t{32} : int64_t{0}) | rg_trap);
    const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(cname, fn_map); });
    const auto rec_div = (al_equal(cname, fn_name) ? int64_t{64} : int64_t{0});
    if (al_is_null(callee)) {
      return al_cons((((used_eff | op_eff) | attr_eff) | call_trap), e1);
    } else {
      const auto ceff = [&]() -> AlVal {
        const auto ce = xa_air_fn_effects(callee);
        if (al_is_null(ce)) {
          return int64_t{0};
        } else {
          return ce;
        }
      }();
      const auto u2 = ((((used_eff | ceff) | attr_eff) | call_trap) | rec_div);
      const auto e2 = [&]() -> AlVal {
        if (al_truthy(priv_p)) {
          return e1;
        } else {
          return xa_air_v_check_cap_allowed(
            xa_air_v_fn_eff_caps(cname, callee, fn_map),
            fn_caps,
            fn_name,
            blk_name,
            src,
            xa_cat3(opstr, " ", cname),
            e1
          );
        }
      }();
      return al_cons(u2, e2);
    }
  } else if (al_equal(opstr, "call.rt") || al_equal(opstr, "tailcall.rt")) {
    const auto call_trap = ((al_equal(opstr, "call.rt") ? int64_t{32} : int64_t{0}) | rg_trap);
    const auto u1 = al_if((al_truthy(priv_p) && al_truthy(has_attr_eff)), [&]() { return ((used_eff | attr_eff) | call_trap); }, [&]() { return (((used_eff | op_eff) | attr_eff) | call_trap); });
    return al_cons(u1, e1);
  } else if (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call")) {
    return al_cons((((used_eff | op_eff) | attr_eff) | int64_t{32}), e1);
  } else {
    return al_cons((((used_eff | op_eff) | attr_eff) | rg_trap), e1);
  }
}

/// Accumulates effect masks and checks privilege/capability rules across all instructions in a block.
[[nodiscard]] AlVal xa_air_v_caps_eff_insts(auto insts, auto i, auto n, auto priv_p, auto fn_caps, auto fn_map, auto fn_name, auto blk_name, auto used_eff, auto errs) {
  if (i >= n) {
    return al_cons(used_eff, errs);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto res = xa_air_v_check_op_caps_eff(
      xa_air_inst_op(inst),
      xa_air_inst_args(inst),
      xa_air_inst_attrs(inst),
      xa_air_inst_src(inst),
      priv_p,
      fn_caps,
      fn_map,
      fn_name,
      blk_name,
      used_eff,
      errs
    );
    return xa_air_v_caps_eff_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      priv_p,
      fn_caps,
      fn_map,
      fn_name,
      blk_name,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators.
[[nodiscard]] AlVal xa_air_v_caps_eff_blks(auto blocks, auto b, auto nb, auto priv_p, auto fn_caps, auto fn_map, auto fn_name, auto used_eff, auto errs) {
  if (b >= nb) {
    return al_cons(used_eff, errs);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_air_v_caps_eff_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      priv_p,
      fn_caps,
      fn_map,
      fn_name,
      bname,
      used_eff,
      errs
    );
    const auto term = xa_air_blk_term(blk);
    const auto r2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return r1;
      } else {
        return xa_air_v_check_op_caps_eff(
          xa_air_term_op(term),
          xa_air_term_args(term),
          xa_air_term_attrs(term),
          xa_air_term_src(term),
          priv_p,
          fn_caps,
          fn_map,
          fn_name,
          bname,
          al_head(r1),
          al_tail(r1)
        );
      }
    }();
    return xa_air_v_caps_eff_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      priv_p,
      fn_caps,
      fn_map,
      fn_name,
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge).
[[nodiscard]] AlVal xa_air_v_has_back_edge_succs(auto succs, auto pred_rpo, auto rpo_num) {
  if (al_is_null(succs)) {
    return nullptr;
  } else {
    const auto srpo = xa_sb_get_val(al_head(succs), rpo_num);
    if ((!al_is_null(srpo)) && (srpo <= pred_rpo)) {
      return true;
    } else {
      return xa_air_v_has_back_edge_succs(al_tail(succs), pred_rpo, rpo_num);
    }
  }
}

/// Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total).
[[nodiscard]] AlVal xa_air_v_has_back_edge_p(auto rpo, auto succs_m, auto rpo_num) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto b = al_head(rpo);
    const auto brpo = xa_sb_get_val(b, rpo_num);
    const auto succs = xa_sb_get_val(b, succs_m);
    if ((!al_is_null(succs)) && al_truthy(xa_air_v_has_back_edge_succs(succs, brpo, rpo_num))) {
      return true;
    } else {
      return xa_air_v_has_back_edge_p(al_tail(rpo), succs_m, rpo_num);
    }
  }
}

/// Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold.
[[nodiscard]] AlVal xa_air_v_check_caps_and_effects(auto fn, auto mod_attrs, auto allow_priv_p, auto fn_map, auto rpo, auto succs_m, auto rpo_num, auto errs) {
  const auto fn_name = xa_air_fn_name(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto priv_p = al_and(
    allow_priv_p,
    [&]() -> AlVal {
      return xa_air_v_has_attr_p(mod_attrs, "privileged");
    }
  );
  const auto fn_caps = xa_air_fn_caps(fn);
  const auto decl_eff = [&]() -> AlVal {
    const auto de = xa_air_fn_effects(fn);
    if (al_is_null(de)) {
      return int64_t{0};
    } else {
      return de;
    }
  }();
  const auto res = xa_air_v_caps_eff_blks(
    blocks,
    int64_t{0},
    nb,
    priv_p,
    fn_caps,
    fn_map,
    fn_name,
    int64_t{0},
    errs
  );
  const auto loop_div = [&]() -> AlVal {
    if (al_is_null(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "total")) &&
      al_truthy(xa_air_v_has_back_edge_p(rpo, succs_m, rpo_num))) {
      return int64_t{64};
    } else {
      return int64_t{0};
    }
  }();
  const auto used_eff = (al_head(res) | loop_div);
  const auto e1 = al_tail(res);
  if ((used_eff & decl_eff) == used_eff) {
    return e1;
  } else {
    const auto missing = al_fx_sub((used_eff | decl_eff), decl_eff);
    return xa_air_v_push_err(
      e1,
      fn_name,
      nullptr,
      nullptr,
      xa_cat4(
        "Effect summary mismatch: declared mask ",
        al_str(decl_eff),
        " does not cover used effects ",
        al_cat(al_str(used_eff), al_cat(" (missing bits ", al_cat(al_str(missing), ")")))
      )
    );
  }
}

/// Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
/// Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
[[nodiscard]] AlVal xa_air_v_verify_fn_opts(auto fn, auto mod_attrs, auto fn_map, auto data_map, auto allow_priv_p) {
  return xa_air_v_verify_fn_opts2(fn, mod_attrs, fn_map, data_map, allow_priv_p, nullptr);
}

/// Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
/// `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
[[nodiscard]] AlVal xa_air_v_verify_fn_opts2(auto fn, auto mod_attrs, auto fn_map, auto data_map, auto allow_priv_p, auto allow_leaf_bail_p) {
  const auto fn_name = xa_air_fn_name(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto fparams = xa_air_fn_params(fn);
  const auto frets = xa_air_fn_rets(fn);
  const auto ordered_vars = xa_air_v_ordered_vars(fn);
  const auto priv_p = al_and(
    allow_priv_p,
    [&]() -> AlVal {
      return xa_air_v_has_attr_p(mod_attrs, "privileged");
    }
  );
  const auto fattrs = xa_air_fn_attrs(fn);
  const auto e0 = xa_air_v_check_fn_params(fparams, AlMap{}, fn_name, nullptr);
  const auto e0p = xa_air_v_check_extra_args(
    xa_air_v_extra_qwords_params(fparams, int64_t{0}, int64_t{0}, int64_t{0}),
    "Function parameters",
    fn_name,
    nullptr,
    nullptr,
    e0
  );
  const auto e0a = [&]() -> AlVal {
    if (al_is_null(priv_p) && al_truthy(xa_air_v_has_attr_p(fattrs, "noguard"))) {
      return xa_air_v_push_err(
        e0p,
        fn_name,
        nullptr,
        nullptr,
        "Function attr noguard requires privileged module"
      );
    } else {
      return e0p;
    }
  }();
  const auto e0t = [&]() -> AlVal {
    if (al_is_null(priv_p) && al_truthy(xa_air_v_has_attr_p(fattrs, "no-tc"))) {
      return xa_air_v_push_err(
        e0a,
        fn_name,
        nullptr,
        nullptr,
        "Function attr no-tc requires privileged module"
      );
    } else {
      return e0a;
    }
  }();
  const auto e0b = [&]() -> AlVal {
    if (al_is_null(priv_p) && al_truthy(xa_air_v_has_attr_p(fattrs, "entry"))) {
      return xa_air_v_push_err(
        e0t,
        fn_name,
        nullptr,
        nullptr,
        "Function attr entry requires privileged module"
      );
    } else {
      return e0t;
    }
  }();
  const auto e0c = [&]() -> AlVal {
    if (al_is_null(priv_p) &&
      (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) ||
        al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw")))) {
      return xa_air_v_push_err(
        e0b,
        fn_name,
        nullptr,
        nullptr,
        "Function attr hw-sha1/a64-aead-hw requires privileged module"
      );
    } else {
      return e0b;
    }
  }();
  const auto e1a = xa_air_v_check_fn_rets(frets, int64_t{0}, fn_name, e0c);
  const auto rmvc = xa_air_v_count_mv_types(frets, int64_t{0}, int64_t{0});
  const auto e1b = [&]() -> AlVal {
    if (al_truthy(xa_air_v_has_attr_p(fattrs, "var-results")) &&
      (!(al_equal(frets, sexp("val", "val", "val", "val", "val", "val", "val", "val"))))) {
      return xa_air_v_push_err(
        e1a,
        fn_name,
        nullptr,
        nullptr,
        "Function attr var-results requires eight val result slots"
      );
    } else {
      return e1a;
    }
  }();
  const auto e1 = xa_air_v_check_mv_counts(
    al_head(rmvc),
    al_tail(rmvc),
    "Function return signature",
    fn_name,
    nullptr,
    nullptr,
    e1b
  );
  if (nb <= int64_t{0}) {
    const auto errs = al_reverse(xa_air_v_push_err(e1, fn_name, nullptr, nullptr, "Function has no basic blocks"));
    return al_list(al_is_null(errs), errs);
  } else {
    const auto blk0 = xa_air_v_blk_at(blocks, int64_t{0});
    const auto e2 = xa_air_v_check_entry_params_loop(
      fparams,
      xa_air_blk_params(blk0),
      int64_t{0},
      fn_name,
      xa_air_blk_name(blk0),
      e1
    );
    const auto feat_mask0 = xa_air_v_params_feat_mask(fparams, valtbl, int64_t{0});
    const auto sres = xa_air_v_check_blks_struct(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      data_map,
      fn_map,
      frets,
      AlMap{},
      feat_mask0,
      fn_name,
      priv_p,
      allow_leaf_bail_p,
      e2
    );
    const auto seen_defs = al_nth(int64_t{0}, sres);
    const auto e3 = al_nth(int64_t{1}, sres);
    const auto feat_mask = al_nth(int64_t{2}, sres);
    const auto e4 = xa_air_v_check_valtbl_entries(ordered_vars, valtbl, seen_defs, fn_name, e3);
    const auto e5 = xa_air_v_check_unique_const_valtbl_blks(ordered_vars, valtbl, blocks, fn_name, e4);
    const auto cfg = xa_air_v_build_cfg_opts(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      (!((feat_mask & int64_t{32}) == int64_t{0}))
    );
    const auto edges_m = al_nth(int64_t{0}, cfg);
    const auto succs_m = al_nth(int64_t{1}, cfg);
    const auto preds_m = al_nth(int64_t{2}, cfg);
    const auto in_edges_m = al_nth(int64_t{3}, cfg);
    const auto htargets_m = al_nth(int64_t{4}, cfg);
    const auto s0 = xa_sb_get_val(int64_t{0}, succs_m);
    const auto rpo = xa_air_v_dfs_rpo_loop(
      al_list(al_cons(int64_t{0}, s0)),
      xa_sb_put(int64_t{0}, true, AlMap{}),
      nullptr,
      succs_m
    );
    const auto rpo_num = xa_air_v_build_rpo_num(rpo, int64_t{0}, AlMap{});
    const auto idom = xa_air_v_compute_idom_loop(
      rpo,
      preds_m,
      xa_sb_put(int64_t{0}, int64_t{0}, AlMap{}),
      rpo_num
    );
    const auto e6 = xa_air_v_check_dom_blks(
      blocks,
      int64_t{0},
      nb,
      rpo_num,
      valtbl,
      idom,
      htargets_m,
      fn_name,
      e5
    );
    const auto uses_m = al_if((!((feat_mask & int64_t{24}) == int64_t{0})), [&]() { return xa_air_v_count_fn_uses(blocks, int64_t{0}, nb, valtbl, AlMap{}); }, [&]() { return AlMap{}; });
    const auto e7 = xa_air_v_check_unique_blks_uses(
      blocks,
      int64_t{0},
      nb,
      in_edges_m,
      valtbl,
      uses_m,
      fn_name,
      e6
    );
    const auto rres = [&]() -> AlVal {
      if (al_is_null(e7) && ((feat_mask & int64_t{97}) == int64_t{0})) {
        return al_cons(AlMap{}, e7);
      } else {
        return xa_air_v_check_regions_cfg(
          fn,
          ordered_vars,
          (!((feat_mask & int64_t{1}) == int64_t{0})),
          succs_m,
          e7
        );
      }
    }();
    const auto rstack_m = al_head(rres);
    const auto e8 = al_tail(rres);
    const auto do_young_wb = al_or(allow_priv_p, [&]() -> AlVal { return (!((feat_mask & int64_t{4}) == int64_t{0})); });
    const auto do_p1 = al_or(allow_priv_p, [&]() -> AlVal { return (!((feat_mask & int64_t{2}) == int64_t{0})); });
    const auto hptrs = al_if(al_truthy(do_young_wb), [&]() { return xa_air_v_compute_heap_ptrs(blocks, edges_m); }, [&]() { return AlMap{}; });
    const auto e9 = [&]() -> AlVal {
      if (al_truthy(do_young_wb)) {
        return xa_air_v_check_young_and_wb(
          fn,
          rpo,
          rpo_num,
          succs_m,
          in_edges_m,
          hptrs,
          fn_map,
          priv_p,
          ordered_vars,
          e8
        );
      } else {
        return e8;
      }
    }();
    const auto e10 = xa_air_v_check_p1_and_alloc_ext(
      fn,
      rpo_num,
      rstack_m,
      data_map,
      fn_map,
      priv_p,
      ordered_vars,
      do_p1,
      do_young_wb,
      e9
    );
    const auto e11 = al_if((!((feat_mask & int64_t{8}) == int64_t{0})), [&]() { return xa_air_v_check_consume_uses(fn, rpo_num, rstack_m, ordered_vars, uses_m, e10); }, [&]() { return e10; });
    const auto e12 = xa_air_v_check_caps_and_effects(
      fn,
      mod_attrs,
      allow_priv_p,
      fn_map,
      rpo,
      succs_m,
      rpo_num,
      e11
    );
    const auto errs = al_reverse(e12);
    return al_list(al_is_null(errs), errs);
  }
}

/// Verifies a single AIR function with privileged mode enabled and an empty static data map.
[[nodiscard]] AlVal xa_air_verify_fn(auto fn, auto mod_attrs, auto fn_map) {
  return xa_air_v_verify_fn_opts(fn, mod_attrs, fn_map, AlMap{}, true);
}

/// Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads.
[[nodiscard]] AlVal xa_air_v_build_data_map_opts(auto data_list, auto data_map, auto priv_p, auto errs) {
  if (al_is_null(data_list)) {
    return al_cons(data_map, errs);
  } else {
    const auto d = al_head(data_list);
    const auto lbl = al_str(al_nth(int64_t{0}, d));
    const auto kind = al_str(al_nth(int64_t{1}, d));
    const auto has_pl = (al_is_pair(al_tail(d)) && al_is_pair(al_tail(al_tail(d))));
    const auto payload = al_if(al_truthy(has_pl), [&]() { return al_nth(int64_t{2}, d); }, [&]() { return nullptr; });
    const auto e1 = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(lbl, data_map)))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          errs,
          "<module>",
          nullptr,
          nullptr,
          al_cat("Duplicate data label ", lbl)
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(xa_air_data_kind_valid_p(kind)) || al_truthy(xa_air_type_valid_p(kind))) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          "<module>",
          nullptr,
          nullptr,
          xa_cat4("Invalid data kind ", kind, " on ", lbl)
        );
      }
    }();
    const auto e3 = [&]() -> AlVal {
      if (al_is_null(has_pl) || al_truthy(xa_air_v_data_payload_ok_p(kind, payload))) {
        return e2;
      } else {
        return xa_air_v_push_err(
          e2,
          "<module>",
          nullptr,
          nullptr,
          xa_cat4("Invalid ", kind, " data payload on ", lbl)
        );
      }
    }();
    const auto e4 = [&]() -> AlVal {
      if (al_is_null(priv_p) && al_equal(kind, "raw")) {
        return xa_air_v_push_err(
          e3,
          "<module>",
          nullptr,
          nullptr,
          al_cat("Raw data section requires privileged module on ", lbl)
        );
      } else {
        return e3;
      }
    }();
    return xa_air_v_build_data_map_opts(
      al_tail(data_list),
      xa_sb_put(lbl, kind, data_map),
      priv_p,
      e4
    );
  }
}

/// Builds the module static-data kind map with privileged data kinds enabled by default.
[[nodiscard]] AlVal xa_air_v_build_data_map(auto data_list, auto data_map, auto errs) {
  return xa_air_v_build_data_map_opts(data_list, data_map, true, errs);
}

/// Builds the module's function lookup table while rejecting duplicate function names.
[[nodiscard]] AlVal xa_air_v_build_fn_map(auto funcs, auto fn_map, auto errs) {
  if (al_is_null(funcs)) {
    return al_cons(fn_map, errs);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    if (!(al_truthy(xa_sb_has_p(nm, fn_map)))) {
      return xa_air_v_build_fn_map(al_tail(funcs), xa_sb_put(nm, fn, fn_map), errs);
    } else {
      return xa_air_v_build_fn_map(
        al_tail(funcs),
        fn_map,
        xa_air_v_push_err(errs, nm, nullptr, nullptr, "Duplicate function name in module")
      );
    }
  }
}

/// Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases.
[[nodiscard]] AlVal xa_air_v_reserved_entry_lbl_p(auto lbl) {
  return (al_equal(lbl, "_start") ||
    al_equal(lbl, "rt_gc_entry") ||
    al_equal(lbl, "xa_init_program"));
}

/// Validates exported (entry ...) alias names against duplicates, function names, and reserved labels.
[[nodiscard]] AlVal xa_air_v_check_entry_names_loop(auto xs, auto fn_name, auto fn_map, auto seen_aliases, auto errs) {
  if (al_is_null(xs)) {
    return al_cons(seen_aliases, errs);
  } else {
    const auto x = al_head(xs);
    if (al_is_str(x) || al_is_sym(x)) {
      const auto anm = al_if(al_is_str(x), [&]() { return x; }, [&]() { return al_str(x); });
      const auto e1 = [&]() -> AlVal {
        if (!(al_truthy(xa_sb_has_p(anm, seen_aliases)))) {
          return errs;
        } else {
          return xa_air_v_push_err(
            errs,
            fn_name,
            nullptr,
            nullptr,
            al_cat("Duplicate entry alias ", anm)
          );
        }
      }();
      const auto e2 = [&]() -> AlVal {
        if (!(al_truthy(xa_sb_has_p(anm, fn_map)))) {
          return e1;
        } else {
          return xa_air_v_push_err(
            e1,
            fn_name,
            nullptr,
            nullptr,
            al_cat("Entry alias collides with function name ", anm)
          );
        }
      }();
      const auto e3 = [&]() -> AlVal {
        if (al_is_null(xa_air_v_reserved_entry_lbl_p(anm))) {
          return e2;
        } else {
          return xa_air_v_push_err(
            e2,
            fn_name,
            nullptr,
            nullptr,
            al_cat("Entry alias collides with reserved label ", anm)
          );
        }
      }();
      const auto nsa = al_if((!(al_truthy(xa_sb_has_p(anm, seen_aliases)))), [&]() { return xa_sb_put(anm, true, seen_aliases); }, [&]() { return seen_aliases; });
      return xa_air_v_check_entry_names_loop(al_tail(xs), fn_name, fn_map, nsa, e3);
    } else if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
      return xa_air_v_check_entry_names_loop(
        xa_append_fast(x, al_tail(xs)),
        fn_name,
        fn_map,
        seen_aliases,
        errs
      );
    } else {
      return xa_air_v_check_entry_names_loop(al_tail(xs), fn_name, fn_map, seen_aliases, errs);
    }
  }
}

/// Scans a function's attribute list to verify all (entry ...) alias declarations.
[[nodiscard]] AlVal xa_air_v_check_fn_entry_aliases(auto attrs, auto fn_name, auto fn_map, auto seen_aliases, auto errs) {
  if (al_is_null(attrs)) {
    return al_cons(seen_aliases, errs);
  } else {
    const auto it = al_head(attrs);
    if (al_is_pair(it) &&
      al_equal(al_string_downcase(al_str(al_head(it))), "entry") &&
      al_is_pair(al_tail(it))) {
      const auto res = xa_air_v_check_entry_names_loop(al_tail(it), fn_name, fn_map, seen_aliases, errs);
      return xa_air_v_check_fn_entry_aliases(
        al_tail(attrs),
        fn_name,
        fn_map,
        al_head(res),
        al_tail(res)
      );
    } else {
      return xa_air_v_check_fn_entry_aliases(al_tail(attrs), fn_name, fn_map, seen_aliases, errs);
    }
  }
}

/// Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module.
[[nodiscard]] AlVal xa_air_v_check_all_entry_aliases(auto funcs, auto fn_map, auto seen_aliases, auto errs) {
  if (al_is_null(funcs)) {
    return errs;
  } else {
    const auto fn = al_head(funcs);
    const auto res = xa_air_v_check_fn_entry_aliases(
      xa_air_fn_attrs(fn),
      xa_air_fn_name(fn),
      fn_map,
      seen_aliases,
      errs
    );
    return xa_air_v_check_all_entry_aliases(al_tail(funcs), fn_map, al_head(res), al_tail(res));
  }
}

/// Verifies every function in a module sequentially and accumulates all verifier diagnostics.
[[nodiscard]] AlVal xa_air_v_verify_funcs_loop(auto funcs, auto mod_attrs, auto fn_map, auto data_map, auto allow_priv_p, auto acc_errs) {
  if (al_is_null(funcs)) {
    return acc_errs;
  } else {
    const auto res = xa_air_v_verify_fn_opts(al_head(funcs), mod_attrs, fn_map, data_map, allow_priv_p);
    const auto ferrs = al_nth(int64_t{1}, res);
    return xa_air_v_verify_funcs_loop(
      al_tail(funcs),
      mod_attrs,
      fn_map,
      data_map,
      allow_priv_p,
      xa_rev_prepend(ferrs, acc_errs)
    );
  }
}

/// Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance.
[[nodiscard]] AlVal xa_air_verify_mod_opts(auto mod, auto allow_priv_p) {
  return xa_air_verify_mod_ext_opts(mod, allow_priv_p, nullptr);
}

/// Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
/// backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
[[nodiscard]] AlVal xa_air_verify_mod_ext_opts(auto mod, auto allow_priv_p, auto ext_sigs) {
  const auto funcs = xa_air_mod_funcs(mod);
  const auto mod_attrs = xa_air_mod_attrs(mod);
  const auto data_list = xa_air_mod_data(mod);
  const auto ep = al_if((al_is_null(allow_priv_p) && al_truthy(xa_air_v_has_attr_p(mod_attrs, "privileged"))), [&]() { return al_list(al_cat("[AIR verify] ", al_cat(al_str(xa_air_mod_name(mod)), ": Module declares privileged attr without allow-privileged-p"))); }, [&]() { return nullptr; });
  const auto mod_priv_p = al_and(
    allow_priv_p,
    [&]() -> AlVal {
      return xa_air_v_has_attr_p(mod_attrs, "privileged");
    }
  );
  const auto dm_res = xa_air_v_build_data_map_opts(data_list, AlMap{}, mod_priv_p, ep);
  const auto data_map = al_head(dm_res);
  const auto e0 = al_tail(dm_res);
  const auto fm_res = xa_air_v_build_fn_map(funcs, AlMap{}, e0);
  const auto fn_map0 = al_if(al_truthy(ext_sigs), [&]() { return al_put(al_head(fm_res), al_sym("xa-verify-extern-sigs"), ext_sigs); }, [&]() { return al_head(fm_res); });
  const auto fn_map = xa_air_v_attach_eff_caps(funcs, fn_map0, mod_priv_p);
  const auto e1 = al_tail(fm_res);
  const auto e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, AlMap{}, e1);
  const auto e2 = xa_air_wproof_verify_mod(
    funcs,
    xa_air_v_verify_funcs_loop(funcs, mod_attrs, fn_map, data_map, allow_priv_p, e1b)
  );
  const auto abi_err = xa_air_w13b_verify_abi_mod(mod);
  const auto e3 = al_if(al_is_null(abi_err), [&]() { return e2; }, [&]() { return al_cons(al_cat("[AIR verify] ", al_cat(al_str(xa_air_mod_name(mod)), al_cat(": ", abi_err))), e2); });
  const auto errs = al_reverse(e3);
  return al_list(al_is_null(errs), errs);
}

/// Public entry point verifying an unprivileged air-mod record.
[[nodiscard]] AlVal xa_air_verify_mod(auto mod) {
  return xa_air_verify_mod_opts(mod, nullptr);
}

/// Parses and verifies textual AIR source as an unprivileged module.
[[nodiscard]] AlVal xa_air_verify_str(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    return al_list(nullptr, al_list(al_tail(pr)));
  } else {
    return xa_air_verify_mod(al_tail(pr));
  }
}

/// Parses and verifies textual AIR source with privileged module features permitted.
[[nodiscard]] AlVal xa_air_verify_str_priv(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    return al_list(nullptr, al_list(al_tail(pr)));
  } else {
    return xa_air_verify_mod_opts(al_tail(pr), true);
  }
}

/// True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol).
// local
[[nodiscard]] bool xa_air_r12fs_tag0_str_iv(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto at = xa_air_inst_attrs(al_vec_ref(iv, i));
    const auto bad = al_and(
      xa_air_v_has_attr_p(at, "tag0"),
      [&]() -> AlVal {
        return (al_is_pair(al_head(at)) && (!al_is_str(al_head(al_head(at)))));
      }
    );
    if (al_truthy(bad)) {
      return false;
    } else {
      return xa_air_r12fs_tag0_str_iv(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests.
[[nodiscard]] AlVal xa_air_opt_r12_unbox_fix_sel_text(std::string src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto f = al_head(xa_air_mod_funcs(m));
    const auto f1 = xa_air_opt_r12_unbox_fix_sel_fn(f);
    const auto m1 = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), al_list(f1), xa_air_mod_attrs(m));
    const auto vr = xa_air_verify_mod(m1);
    const auto b0 = al_at_c<0>(xa_air_fn_blocks(f1));
    const auto iv = xa_air_blk_insts(b0);
    return al_list(
      al_head(vr),
      xa_air_r12fs_tag0_str_iv(iv, int64_t{0}, al_len(iv)),
      xa_air_print_mod(m1)
    );
  }
}

/// Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`.
// local
[[nodiscard]] AlVal xa_air_r7m_tag_ml(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    return xa_air_r7m_tag_ml(
      al_tail(fns),
      al_cons(xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_air_fn_blocks(f),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        al_cons("mod-local", xa_air_fn_attrs(f))
      ), acc)
    );
  }
}

/// Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`.
[[nodiscard]] AlVal xa_air_r7m_dead_ptw_text(std::string src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), nullptr);
    const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
    const auto wr_m = xa_air_r7m_ptw_wrappers(al_map_keys(ptw_m), ptw_m, AlMap{});
    const auto dm = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, xa_air_mod_data(m));
    return al_list(al_map_keys(wr_m), al_map_keys(dm));
  }
}

