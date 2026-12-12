// [Alien pure view (cpp) | 103 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg.
// local
[[nodiscard]] AlVal xa_r5w_vmem(auto sub, auto align, auto off, auto acc) {
  return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, xa_obj_wasm_simd(sub, acc)));
}

/// Emit v128.load align=0 offset=off.
// local
[[nodiscard]] AlVal xa_r5w_vld(auto off, auto acc) {
  return xa_r5w_vmem(int64_t{0}, int64_t{0}, off, acc);
}

/// Emit v128.store align=0 offset=off.
// local
[[nodiscard]] AlVal xa_r5w_vst(auto off, auto acc) {
  return xa_r5w_vmem(int64_t{11}, int64_t{0}, off, acc);
}

/// Emit v128.load32_zero align=0 offset=off (sub=92).
// local
[[nodiscard]] AlVal xa_r5w_vld32z(auto off, auto acc) {
  return xa_r5w_vmem(int64_t{92}, int64_t{0}, off, acc);
}

/// Emit v128.load64_zero align=0 offset=off (sub=93).
// local
[[nodiscard]] AlVal xa_r5w_vld64z(auto off, auto acc) {
  return xa_r5w_vmem(int64_t{93}, int64_t{0}, off, acc);
}

/// Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane.
// local
[[nodiscard]] AlVal xa_r5w_vst_lane(auto sub, auto off, auto lane, auto acc) {
  return al_cons(lane, xa_r5w_vmem(sub, int64_t{0}, off, acc));
}

/// Emit i8x16.shuffle (sub=13) with 16 lane bytes.
// local
[[nodiscard]] AlVal xa_r5w_shuf(auto lanes, auto acc) {
  return xa_obj_wasm_simd_bytes(int64_t{13}, lanes, acc);
}

/// Emit v128.const with 16 raw immediate bytes.
// local
[[nodiscard]] AlVal xa_r5w_vconst(auto bs, auto acc) {
  return xa_obj_wasm_simd_bytes(int64_t{12}, bs, acc);
}

/// Emit local.set dst (i32.wrap_i64 (local.get src)).
// local
[[nodiscard]] AlVal xa_r5w_wrap(auto src, auto dst, auto acc) {
  return xa_be_wasm_asm(acc, lget(src), op(int64_t{167}), lset(dst));
}

/// Emit local.set loc (i32.add (local.get loc) (i32.const imm)).
// local
[[nodiscard]] AlVal xa_r5w_add32(auto loc, auto imm, auto acc) {
  return xa_be_wasm_asm(acc, lget(loc), i32(imm), op(int64_t{106}), lset(loc));
}

/// Emit a list of n repeated valtype bytes onto acc.
// local
[[nodiscard]] AlVal xa_r5w_rep(auto n, auto vt, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_r5w_rep(al_fx_sub(n, int64_t{1}), vt, al_cons(vt, acc));
  }
}

/// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
/// Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
// local
[[nodiscard]] AlVal xa_r5w_png_st_px(auto vloc, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{10}),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{6}),
    lget(vloc),
    op(int64_t{54}),
    xa_obj_wasm_uleb(int64_t{0}),
    xa_obj_wasm_uleb(int64_t{0}),
    else_(),
    lget(int64_t{6}),
    lget(vloc),
    op(int64_t{59}),
    xa_obj_wasm_uleb(int64_t{0}),
    xa_obj_wasm_uleb(int64_t{0}),
    lget(int64_t{10}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{6}),
    lget(vloc),
    i32(int64_t{16}),
    op(int64_t{118}),
    op(int64_t{58}),
    xa_obj_wasm_uleb(int64_t{0}),
    xa_obj_wasm_uleb(int64_t{2}),
    end(),
    end(),
    lget(int64_t{6}),
    lget(int64_t{10}),
    op(int64_t{106}),
    lset(int64_t{6}),
    lget(int64_t{7}),
    lget(int64_t{10}),
    op(int64_t{106}),
    lset(int64_t{7}),
    lget(int64_t{8}),
    lget(int64_t{10}),
    op(int64_t{106}),
    lset(int64_t{8}),
    lget(int64_t{11}),
    lget(int64_t{10}),
    op(int64_t{106}),
    ltee(int64_t{11}),
    i32(int64_t{4}),
    op(int64_t{106}),
    lget(int64_t{9}),
    op(int64_t{77}),
    xa_obj_wasm_br_if(int64_t{0})
  );
}

/// Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
/// Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
// local
[[nodiscard]] AlVal xa_r5w_png_bpp1(auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    if_(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{1}),
    op(int64_t{70}),
    lget(int64_t{5}),
    i32(int64_t{6}),
    op(int64_t{70}),
    op(int64_t{114}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lset(int64_t{22}),
    lget(int64_t{9}),
    ltee(int64_t{11}),
    lset(int64_t{12}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    lget(int64_t{22}),
    lget(int64_t{7}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{255}),
    op(int64_t{113}),
    ltee(int64_t{22}),
    mem(int64_t{58}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{6}, int64_t{1}),
    xa_r5w_add32(int64_t{7}, int64_t{1}),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{12}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{5}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lset(int64_t{22}),
    lget(int64_t{9}),
    ltee(int64_t{11}),
    lset(int64_t{12}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    lget(int64_t{22}),
    lget(int64_t{8}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{1}),
    op(int64_t{118}),
    lget(int64_t{7}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{255}),
    op(int64_t{113}),
    ltee(int64_t{22}),
    mem(int64_t{58}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{6}, int64_t{1}),
    xa_r5w_add32(int64_t{7}, int64_t{1}),
    xa_r5w_add32(int64_t{8}, int64_t{1}),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{12}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{5}),
    i32(int64_t{5}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lset(int64_t{22}),
    lget(int64_t{9}),
    ltee(int64_t{11}),
    lset(int64_t{12}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    lget(int64_t{22}),
    i32(int64_t{1}),
    op(int64_t{118}),
    lget(int64_t{7}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{255}),
    op(int64_t{113}),
    ltee(int64_t{22}),
    mem(int64_t{58}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{6}, int64_t{1}),
    xa_r5w_add32(int64_t{7}, int64_t{1}),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{12}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lset(int64_t{22}),
    i32(int64_t{0}),
    lset(int64_t{23}),
    lget(int64_t{9}),
    ltee(int64_t{11}),
    lset(int64_t{12}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{8}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    ltee(int64_t{24}),
    lget(int64_t{23}),
    op(int64_t{107}),
    ltee(int64_t{25}),
    lget(int64_t{22}),
    lget(int64_t{23}),
    op(int64_t{107}),
    ltee(int64_t{26}),
    op(int64_t{106}),
    lset(int64_t{27}),
    lget(int64_t{25}),
    i32(int64_t{0}),
    op(int64_t{72}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lget(int64_t{25}),
    op(int64_t{107}),
    lset(int64_t{25}),
    end(),
    lget(int64_t{26}),
    i32(int64_t{0}),
    op(int64_t{72}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lget(int64_t{26}),
    op(int64_t{107}),
    lset(int64_t{26}),
    end(),
    lget(int64_t{27}),
    i32(int64_t{0}),
    op(int64_t{72}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    lget(int64_t{27}),
    op(int64_t{107}),
    lset(int64_t{27}),
    end(),
    lget(int64_t{22}),
    lset(int64_t{28}),
    lget(int64_t{26}),
    lget(int64_t{25}),
    op(int64_t{72}),
    if_(int64_t{64}),
    lget(int64_t{26}),
    lset(int64_t{25}),
    lget(int64_t{24}),
    lset(int64_t{28}),
    end(),
    lget(int64_t{27}),
    lget(int64_t{25}),
    op(int64_t{72}),
    if_(int64_t{64}),
    lget(int64_t{23}),
    lset(int64_t{28}),
    end(),
    lget(int64_t{6}),
    lget(int64_t{28}),
    lget(int64_t{7}),
    mem(int64_t{45}, int64_t{0}, int64_t{0}),
    op(int64_t{106}),
    i32(int64_t{255}),
    op(int64_t{113}),
    ltee(int64_t{22}),
    mem(int64_t{58}, int64_t{0}, int64_t{0}),
    lget(int64_t{24}),
    lset(int64_t{23}),
    xa_r5w_add32(int64_t{6}, int64_t{1}),
    xa_r5w_add32(int64_t{7}, int64_t{1}),
    xa_r5w_add32(int64_t{8}, int64_t{1}),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{12}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/// Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
/// Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
// local
[[nodiscard]] AlVal xa_r5w_png_unfilter_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r5w_wrap(int64_t{0}, int64_t{5}),
    xa_r5w_wrap(int64_t{1}, int64_t{6}),
    xa_r5w_wrap(int64_t{2}, int64_t{7}),
    xa_r5w_wrap(int64_t{3}, int64_t{8}),
    xa_r5w_wrap(int64_t{4}, int64_t{9}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{118}),
    i32(int64_t{15}),
    op(int64_t{113}),
    lset(int64_t{10}),
    lget(int64_t{5}),
    i32(int64_t{15}),
    op(int64_t{113}),
    lset(int64_t{5}),
    i32(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{5}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{9}),
    i32(int64_t{16}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(int64_t{9}),
    i32(int64_t{-16}),
    op(int64_t{113}),
    ltee(int64_t{11}),
    lset(int64_t{12}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    lget(int64_t{7}),
    xa_r5w_vld(int64_t{0}),
    lget(int64_t{8}),
    xa_r5w_vld(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    xa_r5w_vst(int64_t{0}),
    xa_r5w_add32(int64_t{6}, int64_t{16}),
    xa_r5w_add32(int64_t{7}, int64_t{16}),
    xa_r5w_add32(int64_t{8}, int64_t{16}),
    lget(int64_t{12}),
    i32(int64_t{16}),
    op(int64_t{107}),
    ltee(int64_t{12}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    else_(),
    lget(int64_t{10}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_png_bpp1(),
    else_(),
    lget(int64_t{9}),
    i32(int64_t{4}),
    op(int64_t{79}),
    lget(int64_t{10}),
    i32(int64_t{2}),
    op(int64_t{70}),
    lget(int64_t{10}),
    i32(int64_t{3}),
    op(int64_t{70}),
    op(int64_t{114}),
    lget(int64_t{10}),
    i32(int64_t{4}),
    op(int64_t{70}),
    op(int64_t{114}),
    op(int64_t{113}),
    if_(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    ltee(int64_t{13}),
    lset(int64_t{14}),
    i32(int64_t{255}),
    xa_obj_wasm_simd(int64_t{16}),
    lset(int64_t{21}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{7}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{137}),
    lset(int64_t{15}),
    lget(int64_t{8}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{137}),
    lset(int64_t{16}),
    lget(int64_t{16}),
    lget(int64_t{14}),
    xa_obj_wasm_simd(int64_t{145}),
    ltee(int64_t{17}),
    lget(int64_t{13}),
    lget(int64_t{14}),
    xa_obj_wasm_simd(int64_t{145}),
    ltee(int64_t{18}),
    xa_obj_wasm_simd(int64_t{142}),
    xa_obj_wasm_simd(int64_t{128}),
    lset(int64_t{19}),
    lget(int64_t{17}),
    xa_obj_wasm_simd(int64_t{128}),
    lset(int64_t{17}),
    lget(int64_t{18}),
    xa_obj_wasm_simd(int64_t{128}),
    lset(int64_t{18}),
    lget(int64_t{17}),
    lget(int64_t{18}),
    xa_obj_wasm_simd(int64_t{150}),
    lget(int64_t{19}),
    xa_obj_wasm_simd(int64_t{150}),
    lset(int64_t{20}),
    lget(int64_t{13}),
    lget(int64_t{16}),
    lget(int64_t{14}),
    lget(int64_t{18}),
    lget(int64_t{20}),
    xa_obj_wasm_simd(int64_t{45}),
    xa_obj_wasm_simd(int64_t{82}),
    lget(int64_t{17}),
    lget(int64_t{20}),
    xa_obj_wasm_simd(int64_t{45}),
    xa_obj_wasm_simd(int64_t{82}),
    lget(int64_t{15}),
    xa_obj_wasm_simd(int64_t{142}),
    lget(int64_t{21}),
    xa_obj_wasm_simd(int64_t{78}),
    ltee(int64_t{13}),
    lget(int64_t{13}),
    xa_obj_wasm_simd(int64_t{102}),
    xa_obj_wasm_simd_bytes(int64_t{27}, sexp(int64_t{0})),
    lset(int64_t{12}),
    lget(int64_t{16}),
    lset(int64_t{14}),
    xa_r5w_png_st_px(int64_t{12}),
    end(),
    else_(),
    lget(int64_t{5}),
    i32(int64_t{1}),
    op(int64_t{70}),
    lget(int64_t{5}),
    i32(int64_t{6}),
    op(int64_t{70}),
    op(int64_t{114}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{13}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{13}),
    lget(int64_t{7}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{13}),
    xa_obj_wasm_simd_bytes(int64_t{27}, sexp(int64_t{0})),
    lset(int64_t{12}),
    xa_r5w_png_st_px(int64_t{12}),
    end(),
    else_(),
    lget(int64_t{5}),
    i32(int64_t{3}),
    op(int64_t{70}),
    lget(int64_t{5}),
    i32(int64_t{5}),
    op(int64_t{70}),
    op(int64_t{114}),
    if_(int64_t{64}),
    i32(int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    ltee(int64_t{13}),
    lset(int64_t{16}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{21}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{8}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{16}),
    end(),
    lget(int64_t{13}),
    lget(int64_t{16}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{13}),
    lget(int64_t{16}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{21}),
    xa_obj_wasm_simd(int64_t{78}),
    xa_obj_wasm_simd(int64_t{113}),
    lget(int64_t{7}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{13}),
    xa_obj_wasm_simd_bytes(int64_t{27}, sexp(int64_t{0})),
    lset(int64_t{12}),
    xa_r5w_png_st_px(int64_t{12}),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    lget(int64_t{11}),
    op(int64_t{173})
  );
  return al_list(
    "rt_r5_png_unfilter_hw",
    xa_r5w_rep(int64_t{5}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r5w_rep(
      int64_t{8},
      int64_t{127},
      xa_r5w_rep(int64_t{9}, int64_t{123}, xa_r5w_rep(int64_t{7}, int64_t{127}, nullptr))
    ),
    body
  );
}

/// Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
/// Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
// local
[[nodiscard]] AlVal xa_r5w_vp8l_ext(auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{4}),
    i32(int64_t{5}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{-1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{10}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{7}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{11}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{8}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{4}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{5}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{11}),
    xa_r5w_vst_lane(int64_t{90}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{4}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    lget(int64_t{9}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{6}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{-1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{10}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{7}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{11}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{0}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{5}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{11}),
    xa_r5w_vst_lane(int64_t{90}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{4}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    lget(int64_t{9}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{10}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{-1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{10}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{7}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{11}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{0}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{4}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{8}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{123}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{5}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{11}),
    xa_r5w_vst_lane(int64_t{90}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{4}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    lget(int64_t{9}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{12}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{7}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{11}),
    xa_obj_wasm_simd(int64_t{137}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{4}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{142}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{145}),
    ltee(int64_t{12}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{102}),
    lget(int64_t{5}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{11}),
    xa_r5w_vst_lane(int64_t{90}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{4}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    lget(int64_t{9}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{13}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    xa_r5w_vld32z(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{7}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{11}),
    xa_obj_wasm_simd(int64_t{137}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{4}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{141}),
    ltee(int64_t{12}),
    lget(int64_t{6}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{145}),
    ltee(int64_t{13}),
    lget(int64_t{13}),
    i32(int64_t{15}),
    xa_obj_wasm_simd(int64_t{141}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{140}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{142}),
    lset(int64_t{14}),
    lget(int64_t{5}),
    lget(int64_t{14}),
    lget(int64_t{14}),
    xa_obj_wasm_simd(int64_t{102}),
    lget(int64_t{5}),
    xa_r5w_vld32z(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    ltee(int64_t{11}),
    xa_r5w_vst_lane(int64_t{90}, int64_t{0}, int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{4}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    lget(int64_t{9}),
    i32(int64_t{1}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/// Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
/// Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
// local
[[nodiscard]] AlVal xa_r5w_vp8l_xform_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r5w_wrap(int64_t{0}, int64_t{4}),
    xa_r5w_wrap(int64_t{1}, int64_t{5}),
    xa_r5w_wrap(int64_t{2}, int64_t{6}),
    xa_r5w_wrap(int64_t{3}, int64_t{7}),
    lget(int64_t{4}),
    i32(int64_t{255}),
    op(int64_t{113}),
    lset(int64_t{4}),
    i32(int64_t{0}),
    lset(int64_t{8}),
    lget(int64_t{4}),
    op(int64_t{69}),
    if_(int64_t{64}),
    lget(int64_t{7}),
    i32(int64_t{4}),
    op(int64_t{79}),
    if_(int64_t{64}),
    xa_r5w_vconst(
      sexp(
        int64_t{1},
        int64_t{255},
        int64_t{1},
        int64_t{255},
        int64_t{5},
        int64_t{255},
        int64_t{5},
        int64_t{255},
        int64_t{9},
        int64_t{255},
        int64_t{9},
        int64_t{255},
        int64_t{13},
        int64_t{255},
        int64_t{13},
        int64_t{255}
      )
    ),
    lset(int64_t{10}),
    lget(int64_t{7}),
    i32(int64_t{-4}),
    op(int64_t{113}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{5}),
    xa_r5w_vld(int64_t{0}),
    ltee(int64_t{11}),
    lget(int64_t{11}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{14}),
    xa_obj_wasm_simd(int64_t{110}),
    xa_r5w_vst(int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{16}),
    lget(int64_t{9}),
    i32(int64_t{4}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{14}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{7}),
    i32(int64_t{4}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(int64_t{6}),
    op(int64_t{44}),
    op(int64_t{0}),
    op(int64_t{0}),
    i32(int64_t{65535}),
    op(int64_t{113}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{10}),
    lget(int64_t{6}),
    op(int64_t{44}),
    op(int64_t{0}),
    op(int64_t{1}),
    i32(int64_t{65535}),
    op(int64_t{113}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{11}),
    lget(int64_t{6}),
    op(int64_t{44}),
    op(int64_t{0}),
    op(int64_t{2}),
    i32(int64_t{65535}),
    op(int64_t{113}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{12}),
    i32(int64_t{16711680}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{13}),
    i32(int64_t{255}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{14}),
    lget(int64_t{7}),
    i32(int64_t{-4}),
    op(int64_t{113}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    xa_r5w_vld(int64_t{0}),
    ltee(int64_t{15}),
    i32(int64_t{8}),
    xa_obj_wasm_simd(int64_t{140}),
    ltee(int64_t{16}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{149}),
    i32(int64_t{5}),
    xa_obj_wasm_simd(int64_t{140}),
    i32(int64_t{16}),
    xa_obj_wasm_simd(int64_t{171}),
    lget(int64_t{13}),
    xa_obj_wasm_simd(int64_t{78}),
    lget(int64_t{15}),
    xa_obj_wasm_simd(int64_t{110}),
    lset(int64_t{15}),
    lget(int64_t{5}),
    lget(int64_t{15}),
    lget(int64_t{16}),
    lget(int64_t{11}),
    xa_obj_wasm_simd(int64_t{149}),
    i32(int64_t{5}),
    xa_obj_wasm_simd(int64_t{140}),
    lget(int64_t{15}),
    i32(int64_t{8}),
    xa_obj_wasm_simd(int64_t{139}),
    i32(int64_t{8}),
    xa_obj_wasm_simd(int64_t{140}),
    i32(int64_t{16}),
    xa_obj_wasm_simd(int64_t{173}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{149}),
    i32(int64_t{5}),
    xa_obj_wasm_simd(int64_t{140}),
    xa_obj_wasm_simd(int64_t{142}),
    lget(int64_t{14}),
    xa_obj_wasm_simd(int64_t{78}),
    xa_obj_wasm_simd(int64_t{110}),
    xa_r5w_vst(int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{16}),
    lget(int64_t{9}),
    i32(int64_t{4}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{2}),
    op(int64_t{70}),
    lget(int64_t{4}),
    i32(int64_t{3}),
    op(int64_t{70}),
    op(int64_t{114}),
    lget(int64_t{4}),
    i32(int64_t{4}),
    op(int64_t{70}),
    op(int64_t{114}),
    if_(int64_t{64}),
    lget(int64_t{7}),
    i32(int64_t{4}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(int64_t{4}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_add32(int64_t{6}, int64_t{8}),
    end(),
    end(),
    lget(int64_t{7}),
    i32(int64_t{-4}),
    op(int64_t{113}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{5}),
    xa_r5w_vld(int64_t{0}),
    lget(int64_t{6}),
    xa_r5w_vld(int64_t{0}),
    xa_obj_wasm_simd(int64_t{110}),
    xa_r5w_vst(int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{16}),
    xa_r5w_add32(int64_t{6}, int64_t{16}),
    lget(int64_t{9}),
    i32(int64_t{4}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    else_(),
    lget(int64_t{4}),
    i32(int64_t{8}),
    op(int64_t{70}),
    lget(int64_t{4}),
    i32(int64_t{9}),
    op(int64_t{70}),
    op(int64_t{114}),
    if_(int64_t{64}),
    lget(int64_t{7}),
    i32(int64_t{4}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(int64_t{4}),
    i32(int64_t{9}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_add32(int64_t{6}, int64_t{4}),
    end(),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{10}),
    lget(int64_t{7}),
    i32(int64_t{-4}),
    op(int64_t{113}),
    ltee(int64_t{8}),
    lset(int64_t{9}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    xa_r5w_vld(int64_t{0}),
    lset(int64_t{11}),
    lget(int64_t{6}),
    xa_r5w_vld(int64_t{4}),
    lset(int64_t{12}),
    lget(int64_t{5}),
    lget(int64_t{5}),
    xa_r5w_vld(int64_t{0}),
    lget(int64_t{11}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{123}),
    lget(int64_t{11}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{78}),
    xa_obj_wasm_simd(int64_t{113}),
    xa_obj_wasm_simd(int64_t{110}),
    xa_r5w_vst(int64_t{0}),
    xa_r5w_add32(int64_t{5}, int64_t{16}),
    xa_r5w_add32(int64_t{6}, int64_t{16}),
    lget(int64_t{9}),
    i32(int64_t{4}),
    op(int64_t{107}),
    ltee(int64_t{9}),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    else_(),
    xa_r5w_vp8l_ext(),
    end(),
    end(),
    end(),
    end(),
    lget(int64_t{8}),
    op(int64_t{173})
  );
  return al_list(
    "rt_r5_vp8l_xform_hw",
    xa_r5w_rep(int64_t{4}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r5w_rep(int64_t{6}, int64_t{127}, xa_r5w_rep(int64_t{7}, int64_t{123}, nullptr)),
    body
  );
}

/// Pack two signed 16-bit constants into one 32-bit word for i32x4.splat.
// local
[[nodiscard]] AlVal xa_r5w_p16(auto a, auto b) {
  return (al_mod((a + int64_t{65536}), int64_t{65536}) + (al_mod((b + int64_t{65536}), int64_t{65536}) * int64_t{65536}));
}

/// Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7].
// local
[[nodiscard]] AlVal xa_r5w_tr8x8_i16(auto base, auto tmp, auto acc) {
  const auto lo16 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{16},
    int64_t{17},
    int64_t{2},
    int64_t{3},
    int64_t{18},
    int64_t{19},
    int64_t{4},
    int64_t{5},
    int64_t{20},
    int64_t{21},
    int64_t{6},
    int64_t{7},
    int64_t{22},
    int64_t{23}
  );
  const auto hi16 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{24},
    int64_t{25},
    int64_t{10},
    int64_t{11},
    int64_t{26},
    int64_t{27},
    int64_t{12},
    int64_t{13},
    int64_t{28},
    int64_t{29},
    int64_t{14},
    int64_t{15},
    int64_t{30},
    int64_t{31}
  );
  const auto lo32 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{16},
    int64_t{17},
    int64_t{18},
    int64_t{19},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{23}
  );
  const auto hi32 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{24},
    int64_t{25},
    int64_t{26},
    int64_t{27},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{28},
    int64_t{29},
    int64_t{30},
    int64_t{31}
  );
  const auto lo64 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{16},
    int64_t{17},
    int64_t{18},
    int64_t{19},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{23}
  );
  const auto hi64 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{24},
    int64_t{25},
    int64_t{26},
    int64_t{27},
    int64_t{28},
    int64_t{29},
    int64_t{30},
    int64_t{31}
  );
  const auto r0 = base;
  const auto r1 = (base + int64_t{1});
  const auto r2 = (base + int64_t{2});
  const auto r3 = (base + int64_t{3});
  const auto r4 = (base + int64_t{4});
  const auto r5 = (base + int64_t{5});
  const auto r6 = (base + int64_t{6});
  const auto r7 = (base + int64_t{7});
  const auto t0 = tmp;
  const auto t1 = (tmp + int64_t{1});
  const auto t2 = (tmp + int64_t{2});
  const auto t3 = (tmp + int64_t{3});
  const auto t4 = (tmp + int64_t{4});
  const auto t5 = (tmp + int64_t{5});
  const auto t6 = (tmp + int64_t{6});
  const auto t7 = (tmp + int64_t{7});
  return xa_be_wasm_asm(
    acc,
    lget(r0),
    lget(r1),
    xa_r5w_shuf(lo16),
    lset(t0),
    lget(r0),
    lget(r1),
    xa_r5w_shuf(hi16),
    lset(t1),
    lget(r2),
    lget(r3),
    xa_r5w_shuf(lo16),
    lset(t2),
    lget(r2),
    lget(r3),
    xa_r5w_shuf(hi16),
    lset(t3),
    lget(r4),
    lget(r5),
    xa_r5w_shuf(lo16),
    lset(t4),
    lget(r4),
    lget(r5),
    xa_r5w_shuf(hi16),
    lset(t5),
    lget(r6),
    lget(r7),
    xa_r5w_shuf(lo16),
    lset(t6),
    lget(r6),
    lget(r7),
    xa_r5w_shuf(hi16),
    lset(t7),
    lget(t0),
    lget(t2),
    xa_r5w_shuf(lo32),
    lset(r0),
    lget(t0),
    lget(t2),
    xa_r5w_shuf(hi32),
    lset(r1),
    lget(t1),
    lget(t3),
    xa_r5w_shuf(lo32),
    lset(r2),
    lget(t1),
    lget(t3),
    xa_r5w_shuf(hi32),
    lset(r3),
    lget(t4),
    lget(t6),
    xa_r5w_shuf(lo32),
    lset(r4),
    lget(t4),
    lget(t6),
    xa_r5w_shuf(hi32),
    lset(r5),
    lget(t5),
    lget(t7),
    xa_r5w_shuf(lo32),
    lset(r6),
    lget(t5),
    lget(t7),
    xa_r5w_shuf(hi32),
    lset(r7),
    lget(r0),
    lget(r4),
    xa_r5w_shuf(lo64),
    lset(t0),
    lget(r0),
    lget(r4),
    xa_r5w_shuf(hi64),
    lset(t1),
    lget(r1),
    lget(r5),
    xa_r5w_shuf(lo64),
    lset(t2),
    lget(r1),
    lget(r5),
    xa_r5w_shuf(hi64),
    lset(t3),
    lget(r2),
    lget(r6),
    xa_r5w_shuf(lo64),
    lset(t4),
    lget(r2),
    lget(r6),
    xa_r5w_shuf(hi64),
    lset(t5),
    lget(r3),
    lget(r7),
    xa_r5w_shuf(lo64),
    lset(t6),
    lget(r3),
    lget(r7),
    xa_r5w_shuf(hi64),
    lset(t7),
    lget(t0),
    lset(r0),
    lget(t1),
    lset(r1),
    lget(t2),
    lset(r2),
    lget(t3),
    lset(r3),
    lget(t4),
    lset(r4),
    lget(t5),
    lset(r5),
    lget(t6),
    lset(r6),
    lget(t7),
    lset(r7)
  );
}

/// Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack.
// local
[[nodiscard]] AlVal xa_r5w_dot4(auto pa, auto ca, auto pb, auto cb, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(pa),
    i32(ca),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    lget(pb),
    i32(cb),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    xa_obj_wasm_simd(int64_t{174})
  );
}

/// Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k).
// local
[[nodiscard]] AlVal xa_r5w_idct_st(auto hi_p, auto shift, auto k, auto tloc, auto op_sign, auto sloc, auto a) {
  if (al_truthy(hi_p)) {
    return xa_be_wasm_asm(
      a,
      lget((int64_t{18} + k)),
      lget(tloc),
      lget(sloc),
      xa_obj_wasm_simd(op_sign),
      i32(shift),
      xa_obj_wasm_simd(int64_t{172}),
      xa_obj_wasm_simd(int64_t{133}),
      lset((int64_t{10} + k))
    );
  } else {
    return xa_be_wasm_asm(
      a,
      lget(tloc),
      lget(sloc),
      xa_obj_wasm_simd(op_sign),
      i32(shift),
      xa_obj_wasm_simd(int64_t{172}),
      lset((int64_t{18} + k))
    );
  }
}

/// Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
/// Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
// local
[[nodiscard]] AlVal xa_r5w_idct_half(auto hi_p, auto bias, auto shift, auto acc) {
  const auto shf = [&]() -> AlVal {
    if (al_truthy(hi_p)) {
      return sexp(
        int64_t{8},
        int64_t{9},
        int64_t{24},
        int64_t{25},
        int64_t{10},
        int64_t{11},
        int64_t{26},
        int64_t{27},
        int64_t{12},
        int64_t{13},
        int64_t{28},
        int64_t{29},
        int64_t{14},
        int64_t{15},
        int64_t{30},
        int64_t{31}
      );
    } else {
      return sexp(
        int64_t{0},
        int64_t{1},
        int64_t{16},
        int64_t{17},
        int64_t{2},
        int64_t{3},
        int64_t{18},
        int64_t{19},
        int64_t{4},
        int64_t{5},
        int64_t{20},
        int64_t{21},
        int64_t{6},
        int64_t{7},
        int64_t{22},
        int64_t{23}
      );
    }
  }();
  const auto a0 = xa_be_wasm_asm(
    acc,
    lget(int64_t{10}),
    lget(int64_t{14}),
    xa_r5w_shuf(shf),
    lset(int64_t{34}),
    lget(int64_t{12}),
    lget(int64_t{16}),
    xa_r5w_shuf(shf),
    lset(int64_t{35}),
    lget(int64_t{17}),
    lget(int64_t{15}),
    xa_r5w_shuf(shf),
    lset(int64_t{36}),
    lget(int64_t{13}),
    lget(int64_t{11}),
    xa_r5w_shuf(shf),
    lset(int64_t{37}),
    lget(int64_t{34}),
    i32(xa_r5w_p16(int64_t{8192}, int64_t{8192})),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    lset(int64_t{30}),
    lget(int64_t{34}),
    i32(xa_r5w_p16(int64_t{8192}, int64_t{-8192})),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    lset(int64_t{31}),
    lget(int64_t{35}),
    i32(xa_r5w_p16(int64_t{4433}, int64_t{-10704})),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    lset(int64_t{32}),
    lget(int64_t{35}),
    i32(xa_r5w_p16(int64_t{10703}, int64_t{4433})),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{186}),
    lset(int64_t{33}),
    lget(int64_t{30}),
    lget(int64_t{33}),
    xa_obj_wasm_simd(int64_t{174}),
    i32(bias),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{174}),
    lset(int64_t{26}),
    lget(int64_t{30}),
    lget(int64_t{33}),
    xa_obj_wasm_simd(int64_t{177}),
    i32(bias),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{174}),
    lset(int64_t{27}),
    lget(int64_t{31}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{174}),
    i32(bias),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{174}),
    lset(int64_t{28}),
    lget(int64_t{31}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{177}),
    i32(bias),
    xa_obj_wasm_simd(int64_t{17}),
    xa_obj_wasm_simd(int64_t{174}),
    lset(int64_t{29}),
    xa_r5w_dot4(
      int64_t{36},
      xa_r5w_p16(int64_t{-11363}, int64_t{9633}),
      int64_t{37},
      xa_r5w_p16(int64_t{-6436}, int64_t{2260})
    ),
    lset(int64_t{30}),
    xa_r5w_dot4(
      int64_t{36},
      xa_r5w_p16(int64_t{9633}, int64_t{2261}),
      int64_t{37},
      xa_r5w_p16(int64_t{-11362}, int64_t{6437})
    ),
    lset(int64_t{31}),
    xa_r5w_dot4(
      int64_t{36},
      xa_r5w_p16(int64_t{-6436}, int64_t{-11362}),
      int64_t{37},
      xa_r5w_p16(int64_t{-2259}, int64_t{9633})
    ),
    lset(int64_t{32}),
    xa_r5w_dot4(
      int64_t{36},
      xa_r5w_p16(int64_t{2260}, int64_t{6437}),
      int64_t{37},
      xa_r5w_p16(int64_t{9633}, int64_t{11363})
    ),
    lset(int64_t{33})
  );
  return xa_r5w_idct_st(
    hi_p,
    shift,
    int64_t{7},
    int64_t{26},
    int64_t{177},
    int64_t{33},
    xa_r5w_idct_st(
      hi_p,
      shift,
      int64_t{6},
      int64_t{28},
      int64_t{177},
      int64_t{32},
      xa_r5w_idct_st(
        hi_p,
        shift,
        int64_t{5},
        int64_t{29},
        int64_t{177},
        int64_t{31},
        xa_r5w_idct_st(
          hi_p,
          shift,
          int64_t{4},
          int64_t{27},
          int64_t{177},
          int64_t{30},
          xa_r5w_idct_st(
            hi_p,
            shift,
            int64_t{3},
            int64_t{27},
            int64_t{174},
            int64_t{30},
            xa_r5w_idct_st(
              hi_p,
              shift,
              int64_t{2},
              int64_t{29},
              int64_t{174},
              int64_t{31},
              xa_r5w_idct_st(
                hi_p,
                shift,
                int64_t{1},
                int64_t{28},
                int64_t{174},
                int64_t{32},
                xa_r5w_idct_st(hi_p, shift, int64_t{0}, int64_t{26}, int64_t{174}, int64_t{33}, a0)
              )
            )
          )
        )
      )
    )
  );
}

/// Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r).
// local
[[nodiscard]] AlVal xa_r5w_idct_ld_row(auto r, auto c, auto acc) {
  if (c >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_idct_ld_row(
      r,
      al_fx_add(c, int64_t{1}),
      xa_be_wasm_asm(
        acc,
        lget(int64_t{6}),
        mem(
          int64_t{41},
          int64_t{3},
          al_fx_mul(al_fx_add(al_fx_mul(r, int64_t{8}), c), int64_t{8})
        ),
        ltee(int64_t{9}),
        i64(int64_t{1024}),
        op(int64_t{124}),
        lget(int64_t{8}),
        op(int64_t{132}),
        lset(int64_t{8}),
        lget(int64_t{9}),
        op(int64_t{167}),
        xa_obj_wasm_simd_bytes(int64_t{26}, al_list(c))
      )
    );
  }
}

/// Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator.
// local
[[nodiscard]] AlVal xa_r5w_idct_ld_all(auto r, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_idct_ld_all(
      al_fx_add(r, int64_t{1}),
      xa_be_wasm_asm(
        xa_r5w_idct_ld_row(
          r,
          int64_t{0},
          xa_be_wasm_asm(acc, i32(int64_t{0}), xa_obj_wasm_simd(int64_t{17}))
        ),
        lset((int64_t{10} + r))
      )
    );
  }
}

/// Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b].
// local
[[nodiscard]] AlVal xa_r5w_idct_st_all(auto r, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_idct_st_all(
      al_fx_add(r, int64_t{1}),
      xa_be_wasm_asm(
        acc,
        lget(int64_t{4}),
        lget((int64_t{10} + r)),
        i32(int64_t{128}),
        xa_obj_wasm_simd(int64_t{16}),
        xa_obj_wasm_simd(int64_t{142}),
        ltee(int64_t{18}),
        lget(int64_t{18}),
        xa_obj_wasm_simd(int64_t{102}),
        xa_r5w_vst_lane(int64_t{91}, int64_t{0}, int64_t{0}),
        lget(int64_t{4}),
        lget(int64_t{5}),
        op(int64_t{106}),
        lset(int64_t{4})
      )
    );
  }
}

/// Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023).
// local
[[nodiscard]] AlVal xa_r5w_idct8x8_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r5w_wrap(int64_t{0}, int64_t{4}),
    xa_r5w_wrap(int64_t{1}, int64_t{5}),
    xa_r5w_wrap(int64_t{2}, int64_t{6}),
    lget(int64_t{5}),
    i32(int64_t{2}),
    op(int64_t{116}),
    lset(int64_t{5}),
    i64(int64_t{0}),
    lset(int64_t{8}),
    xa_r5w_idct_ld_all(int64_t{0}),
    lget(int64_t{8}),
    i64(int64_t{-2048}),
    op(int64_t{131}),
    op(int64_t{80}),
    if_(int64_t{126}),
    xa_r5w_idct_half(nullptr, int64_t{1024}, int64_t{11}),
    xa_r5w_idct_half(true, int64_t{1024}, int64_t{11}),
    xa_r5w_tr8x8_i16(int64_t{10}, int64_t{18}),
    xa_r5w_idct_half(nullptr, int64_t{131072}, int64_t{18}),
    xa_r5w_idct_half(true, int64_t{131072}, int64_t{18}),
    xa_r5w_tr8x8_i16(int64_t{10}, int64_t{18}),
    xa_r5w_idct_st_all(int64_t{0}),
    i64(int64_t{1}),
    else_(),
    i64(int64_t{0}),
    end()
  );
  return al_list(
    "rt_r5_idct8x8_hw",
    xa_r5w_rep(int64_t{4}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r5w_rep(
      int64_t{4},
      int64_t{127},
      xa_r5w_rep(int64_t{2}, int64_t{126}, xa_r5w_rep(int64_t{28}, int64_t{123}, nullptr))
    ),
    body
  );
}

/// Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k).
// local
[[nodiscard]] AlVal xa_r5w_fdct_st(auto hi_p, auto k, auto a) {
  if (al_truthy(hi_p)) {
    return xa_be_wasm_asm(
      a,
      lset(int64_t{42}),
      lget((int64_t{26} + k)),
      lget(int64_t{42}),
      xa_obj_wasm_simd(int64_t{133}),
      lset((int64_t{18} + k))
    );
  } else {
    return xa_be_wasm_asm(a, lset((int64_t{26} + k)));
  }
}

/// Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
/// Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
// local
[[nodiscard]] AlVal xa_r5w_fdct_half(auto hi_p, auto p2, auto acc) {
  const auto shf = [&]() -> AlVal {
    if (al_truthy(hi_p)) {
      return sexp(
        int64_t{8},
        int64_t{9},
        int64_t{24},
        int64_t{25},
        int64_t{10},
        int64_t{11},
        int64_t{26},
        int64_t{27},
        int64_t{12},
        int64_t{13},
        int64_t{28},
        int64_t{29},
        int64_t{14},
        int64_t{15},
        int64_t{30},
        int64_t{31}
      );
    } else {
      return sexp(
        int64_t{0},
        int64_t{1},
        int64_t{16},
        int64_t{17},
        int64_t{2},
        int64_t{3},
        int64_t{18},
        int64_t{19},
        int64_t{4},
        int64_t{5},
        int64_t{20},
        int64_t{21},
        int64_t{6},
        int64_t{7},
        int64_t{22},
        int64_t{23}
      );
    }
  }();
  const auto bias = (al_truthy(p2) ? int64_t{16384} : int64_t{1024});
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto a0 = xa_be_wasm_asm(
    acc,
    lget(int64_t{18}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{142}),
    lset(int64_t{34}),
    lget(int64_t{19}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{142}),
    lset(int64_t{35}),
    lget(int64_t{20}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{142}),
    lset(int64_t{36}),
    lget(int64_t{21}),
    lget(int64_t{22}),
    xa_obj_wasm_simd(int64_t{142}),
    lset(int64_t{37}),
    lget(int64_t{18}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{145}),
    lset(int64_t{38}),
    lget(int64_t{19}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{145}),
    lset(int64_t{39}),
    lget(int64_t{20}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{145}),
    lset(int64_t{40}),
    lget(int64_t{21}),
    lget(int64_t{22}),
    xa_obj_wasm_simd(int64_t{145}),
    lset(int64_t{41}),
    lget(int64_t{41}),
    lget(int64_t{40}),
    xa_r5w_shuf(shf),
    lset(int64_t{42}),
    lget(int64_t{39}),
    lget(int64_t{38}),
    xa_r5w_shuf(shf),
    lset(int64_t{39}),
    lget(int64_t{42}),
    lset(int64_t{38}),
    lget(int64_t{34}),
    lget(int64_t{37}),
    xa_obj_wasm_simd(int64_t{142}),
    lget(int64_t{35}),
    lget(int64_t{36}),
    xa_obj_wasm_simd(int64_t{142}),
    xa_r5w_shuf(shf),
    lset(int64_t{40}),
    lget(int64_t{35}),
    lget(int64_t{36}),
    xa_obj_wasm_simd(int64_t{145}),
    lget(int64_t{34}),
    lget(int64_t{37}),
    xa_obj_wasm_simd(int64_t{145}),
    xa_r5w_shuf(shf),
    lset(int64_t{41})
  );
  const auto a1 = xa_r5w_fdct_st(
    hi_p,
    int64_t{0},
    [&]() -> AlVal {
      if (al_truthy(p2)) {
        return xa_be_wasm_asm(
          a0,
          lget(int64_t{40}),
          i32(xa_r5w_p16(int64_t{1}, int64_t{1})),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{186}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{174}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{172})
        );
      } else {
        return xa_be_wasm_asm(
          a0,
          lget(int64_t{40}),
          i32(xa_r5w_p16(int64_t{1}, int64_t{1})),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{186}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{171})
        );
      }
    }()
  );
  const auto a2 = xa_r5w_fdct_st(
    hi_p,
    int64_t{4},
    [&]() -> AlVal {
      if (al_truthy(p2)) {
        return xa_be_wasm_asm(
          a1,
          lget(int64_t{40}),
          i32(xa_r5w_p16(int64_t{1}, int64_t{-1})),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{186}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{174}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{172})
        );
      } else {
        return xa_be_wasm_asm(
          a1,
          lget(int64_t{40}),
          i32(xa_r5w_p16(int64_t{1}, int64_t{-1})),
          xa_obj_wasm_simd(int64_t{17}),
          xa_obj_wasm_simd(int64_t{186}),
          i32(int64_t{2}),
          xa_obj_wasm_simd(int64_t{171})
        );
      }
    }()
  );
  const auto a3 = xa_r5w_fdct_st(
    hi_p,
    int64_t{2},
    xa_be_wasm_asm(
      a2,
      lget(int64_t{41}),
      i32(xa_r5w_p16(int64_t{4433}, int64_t{10703})),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{186}),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
  const auto a4 = xa_r5w_fdct_st(
    hi_p,
    int64_t{6},
    xa_be_wasm_asm(
      a3,
      lget(int64_t{41}),
      i32(xa_r5w_p16(int64_t{-10704}, int64_t{4433})),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{186}),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
  const auto a5 = xa_r5w_fdct_st(
    hi_p,
    int64_t{7},
    xa_be_wasm_asm(
      a4,
      xa_r5w_dot4(
        int64_t{38},
        xa_r5w_p16(int64_t{-11363}, int64_t{9633}),
        int64_t{39},
        xa_r5w_p16(int64_t{-6436}, int64_t{2260})
      ),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
  const auto a6 = xa_r5w_fdct_st(
    hi_p,
    int64_t{5},
    xa_be_wasm_asm(
      a5,
      xa_r5w_dot4(
        int64_t{38},
        xa_r5w_p16(int64_t{9633}, int64_t{2261}),
        int64_t{39},
        xa_r5w_p16(int64_t{-11362}, int64_t{6437})
      ),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
  const auto a7 = xa_r5w_fdct_st(
    hi_p,
    int64_t{3},
    xa_be_wasm_asm(
      a6,
      xa_r5w_dot4(
        int64_t{38},
        xa_r5w_p16(int64_t{-6436}, int64_t{-11362}),
        int64_t{39},
        xa_r5w_p16(int64_t{-2259}, int64_t{9633})
      ),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
  return xa_r5w_fdct_st(
    hi_p,
    int64_t{1},
    xa_be_wasm_asm(
      a7,
      xa_r5w_dot4(
        int64_t{38},
        xa_r5w_p16(int64_t{2260}, int64_t{6437}),
        int64_t{39},
        xa_r5w_p16(int64_t{9633}, int64_t{11363})
      ),
      i32(bias),
      xa_obj_wasm_simd(int64_t{17}),
      xa_obj_wasm_simd(int64_t{174}),
      i32(sh),
      xa_obj_wasm_simd(int64_t{172})
    )
  );
}

/// Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25.
// local
[[nodiscard]] AlVal xa_r5w_fdct_ld_all(auto r, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_fdct_ld_all(
      al_fx_add(r, int64_t{1}),
      xa_be_wasm_asm(
        acc,
        lget(int64_t{8}),
        xa_r5w_vld64z(int64_t{0}),
        xa_obj_wasm_simd(int64_t{137}),
        i32(int64_t{128}),
        xa_obj_wasm_simd(int64_t{16}),
        xa_obj_wasm_simd(int64_t{145}),
        lset((int64_t{18} + r)),
        lget(int64_t{8}),
        lget(int64_t{9}),
        op(int64_t{106}),
        lset(int64_t{8})
      )
    );
  }
}

/// Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
/// Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
// local
[[nodiscard]] AlVal xa_r5w_fdct_quant_cols(auto c, auto acc) {
  if (c >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_fdct_quant_cols(
      al_fx_add(c, int64_t{1}),
      xa_be_wasm_asm(
        acc,
        lget(int64_t{42}),
        xa_obj_wasm_simd_bytes(int64_t{24}, al_list(c)),
        ltee(int64_t{14}),
        i32(int64_t{31}),
        op(int64_t{117}),
        ltee(int64_t{16}),
        lget(int64_t{14}),
        op(int64_t{115}),
        lget(int64_t{16}),
        op(int64_t{107}),
        lset(int64_t{14}),
        lget(int64_t{10}),
        lget(int64_t{12}),
        i32(int64_t{3}),
        op(int64_t{116}),
        i32(c),
        op(int64_t{106}),
        i32(int64_t{3}),
        op(int64_t{116}),
        op(int64_t{106}),
        mem(int64_t{40}, int64_t{2}, int64_t{0}),
        lset(int64_t{15}),
        lget(int64_t{14}),
        lget(int64_t{15}),
        i32(int64_t{2}),
        op(int64_t{116}),
        op(int64_t{106}),
        i32(int64_t{3}),
        op(int64_t{118}),
        op(int64_t{173}),
        lget(int64_t{11}),
        lget(int64_t{15}),
        i32(int64_t{2}),
        op(int64_t{116}),
        op(int64_t{106}),
        mem(int64_t{53}, int64_t{2}, int64_t{0}),
        op(int64_t{126}),
        i64(int64_t{24}),
        op(int64_t{136}),
        lset(int64_t{17}),
        lget(int64_t{16}),
        if_(int64_t{64}),
        i64(int64_t{0}),
        lget(int64_t{17}),
        op(int64_t{125}),
        lset(int64_t{17}),
        end(),
        lget(int64_t{12}),
        i32(c),
        op(int64_t{106}),
        ltee(int64_t{15}),
        i32(int64_t{7}),
        op(int64_t{76}),
        if_(int64_t{127}),
        lget(int64_t{15}),
        lget(int64_t{15}),
        i32(int64_t{1}),
        op(int64_t{106}),
        op(int64_t{108}),
        i32(int64_t{1}),
        op(int64_t{118}),
        lget(int64_t{15}),
        i32(int64_t{1}),
        op(int64_t{113}),
        if_(int64_t{127}),
        lget(int64_t{12}),
        else_(),
        i32(c),
        end(),
        op(int64_t{106}),
        else_(),
        i32(int64_t{14}),
        lget(int64_t{15}),
        op(int64_t{107}),
        lset(int64_t{14}),
        i32(int64_t{64}),
        lget(int64_t{14}),
        i32(int64_t{1}),
        op(int64_t{106}),
        lget(int64_t{14}),
        i32(int64_t{2}),
        op(int64_t{106}),
        op(int64_t{108}),
        i32(int64_t{1}),
        op(int64_t{118}),
        op(int64_t{107}),
        lget(int64_t{15}),
        i32(int64_t{1}),
        op(int64_t{113}),
        if_(int64_t{127}),
        lget(int64_t{12}),
        else_(),
        i32(c),
        end(),
        lget(int64_t{15}),
        i32(int64_t{7}),
        op(int64_t{107}),
        op(int64_t{107}),
        op(int64_t{106}),
        end(),
        lset(int64_t{14}),
        lget(int64_t{7}),
        lget(int64_t{14}),
        i32(int64_t{3}),
        op(int64_t{116}),
        op(int64_t{106}),
        lget(int64_t{17}),
        mem(int64_t{55}, int64_t{3}, int64_t{0}),
        lget(int64_t{17}),
        i64(int64_t{0}),
        op(int64_t{82}),
        lget(int64_t{14}),
        lget(int64_t{13}),
        op(int64_t{74}),
        op(int64_t{113}),
        if_(int64_t{64}),
        lget(int64_t{14}),
        lset(int64_t{13}),
        end()
      )
    );
  }
}

/// Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`.
// local
[[nodiscard]] AlVal xa_r5w_fdct8x8_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r5w_wrap(int64_t{0}, int64_t{6}),
    xa_r5w_wrap(int64_t{1}, int64_t{7}),
    xa_r5w_wrap(int64_t{2}, int64_t{8}),
    xa_r5w_wrap(int64_t{3}, int64_t{9}),
    xa_r5w_wrap(int64_t{4}, int64_t{10}),
    xa_r5w_wrap(int64_t{5}, int64_t{11}),
    lget(int64_t{6}),
    lget(int64_t{7}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    lset(int64_t{7}),
    xa_r5w_fdct_ld_all(int64_t{0}),
    xa_r5w_tr8x8_i16(int64_t{18}, int64_t{26}),
    xa_r5w_fdct_half(nullptr, nullptr),
    xa_r5w_fdct_half(true, nullptr),
    xa_r5w_tr8x8_i16(int64_t{18}, int64_t{26}),
    xa_r5w_fdct_half(nullptr, true),
    xa_r5w_fdct_half(true, true),
    i32(int64_t{0}),
    lset(int64_t{12}),
    i32(int64_t{0}),
    lset(int64_t{13}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{12}),
    op(int64_t{69}),
    if_(int64_t{123}),
    lget(int64_t{18}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{19}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{20}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{21}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{22}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{5}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{23}),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{6}),
    op(int64_t{70}),
    if_(int64_t{123}),
    lget(int64_t{24}),
    else_(),
    lget(int64_t{25}),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    lset(int64_t{42}),
    xa_r5w_fdct_quant_cols(int64_t{0}),
    lget(int64_t{12}),
    i32(int64_t{1}),
    op(int64_t{106}),
    ltee(int64_t{12}),
    i32(int64_t{8}),
    op(int64_t{72}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    lget(int64_t{6}),
    lget(int64_t{13}),
    op(int64_t{173}),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    i64(int64_t{1})
  );
  return al_list(
    "rt_r5_fdct8x8_hw",
    xa_r5w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r5w_rep(
      int64_t{11},
      int64_t{127},
      xa_r5w_rep(int64_t{1}, int64_t{126}, xa_r5w_rep(int64_t{25}, int64_t{123}, nullptr))
    ),
    body
  );
}

/// Push unsigned byte |a - b| of two v128 locals onto Wasm stack.
// local
[[nodiscard]] AlVal xa_r5w_lpf_adiff(auto a, auto b, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(a),
    lget(b),
    xa_obj_wasm_simd(int64_t{115}),
    lget(b),
    lget(a),
    xa_obj_wasm_simd(int64_t{115}),
    xa_obj_wasm_simd(int64_t{80})
  );
}

/// Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s.
// local
[[nodiscard]] AlVal xa_r5w_lpf_apply(auto rloc, auto dloc, auto add_p, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(rloc),
    lget(int64_t{29}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(dloc),
    xa_obj_wasm_simd((al_truthy(add_p) ? int64_t{111} : int64_t{114})),
    lget(int64_t{29}),
    xa_obj_wasm_simd(int64_t{81}),
    lset(rloc)
  );
}

/// Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27.
// local
[[nodiscard]] AlVal xa_r5w_lpf_mb_delta(auto fac, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{30}),
    i32(fac),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{149}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{7}),
    xa_obj_wasm_simd(int64_t{140}),
    lget(int64_t{31}),
    i32(fac),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{149}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{7}),
    xa_obj_wasm_simd(int64_t{140}),
    xa_obj_wasm_simd(int64_t{101}),
    lset(int64_t{27})
  );
}

/// Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25.
// local
[[nodiscard]] AlVal xa_r5w_lpf_tr8x8(auto acc) {
  const auto lo8 = sexp(
    int64_t{0},
    int64_t{16},
    int64_t{1},
    int64_t{17},
    int64_t{2},
    int64_t{18},
    int64_t{3},
    int64_t{19},
    int64_t{4},
    int64_t{20},
    int64_t{5},
    int64_t{21},
    int64_t{6},
    int64_t{22},
    int64_t{7},
    int64_t{23}
  );
  const auto lo16 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{16},
    int64_t{17},
    int64_t{2},
    int64_t{3},
    int64_t{18},
    int64_t{19},
    int64_t{4},
    int64_t{5},
    int64_t{20},
    int64_t{21},
    int64_t{6},
    int64_t{7},
    int64_t{22},
    int64_t{23}
  );
  const auto hi16 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{24},
    int64_t{25},
    int64_t{10},
    int64_t{11},
    int64_t{26},
    int64_t{27},
    int64_t{12},
    int64_t{13},
    int64_t{28},
    int64_t{29},
    int64_t{14},
    int64_t{15},
    int64_t{30},
    int64_t{31}
  );
  const auto lo32 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{16},
    int64_t{17},
    int64_t{18},
    int64_t{19},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{23}
  );
  const auto hi32 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{24},
    int64_t{25},
    int64_t{26},
    int64_t{27},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{28},
    int64_t{29},
    int64_t{30},
    int64_t{31}
  );
  const auto hi64 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15}
  );
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r5w_shuf(lo8),
    lset(int64_t{22}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    xa_r5w_shuf(lo8),
    lset(int64_t{23}),
    lget(int64_t{18}),
    lget(int64_t{19}),
    xa_r5w_shuf(lo8),
    lset(int64_t{24}),
    lget(int64_t{20}),
    lget(int64_t{21}),
    xa_r5w_shuf(lo8),
    lset(int64_t{25}),
    lget(int64_t{22}),
    lget(int64_t{23}),
    xa_r5w_shuf(lo16),
    lset(int64_t{14}),
    lget(int64_t{22}),
    lget(int64_t{23}),
    xa_r5w_shuf(hi16),
    lset(int64_t{15}),
    lget(int64_t{24}),
    lget(int64_t{25}),
    xa_r5w_shuf(lo16),
    lset(int64_t{16}),
    lget(int64_t{24}),
    lget(int64_t{25}),
    xa_r5w_shuf(hi16),
    lset(int64_t{17}),
    lget(int64_t{14}),
    lget(int64_t{16}),
    xa_r5w_shuf(lo32),
    lset(int64_t{22}),
    lget(int64_t{14}),
    lget(int64_t{16}),
    xa_r5w_shuf(hi32),
    lset(int64_t{23}),
    lget(int64_t{15}),
    lget(int64_t{17}),
    xa_r5w_shuf(lo32),
    lset(int64_t{24}),
    lget(int64_t{15}),
    lget(int64_t{17}),
    xa_r5w_shuf(hi32),
    lset(int64_t{25}),
    lget(int64_t{22}),
    lset(int64_t{14}),
    lget(int64_t{22}),
    lget(int64_t{22}),
    xa_r5w_shuf(hi64),
    lset(int64_t{15}),
    lget(int64_t{23}),
    lset(int64_t{16}),
    lget(int64_t{23}),
    lget(int64_t{23}),
    xa_r5w_shuf(hi64),
    lset(int64_t{17}),
    lget(int64_t{24}),
    lset(int64_t{18}),
    lget(int64_t{24}),
    lget(int64_t{24}),
    xa_r5w_shuf(hi64),
    lset(int64_t{19}),
    lget(int64_t{25}),
    lset(int64_t{20}),
    lget(int64_t{25}),
    lget(int64_t{25}),
    xa_r5w_shuf(hi64),
    lset(int64_t{21})
  );
}

/// Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8.
// local
[[nodiscard]] AlVal xa_r5w_lpf_mask8(auto eight_only, auto acc) {
  if (al_truthy(eight_only)) {
    return xa_be_wasm_asm(
      acc,
      lget(int64_t{25}),
      xa_r5w_vconst(
        sexp(
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      xa_obj_wasm_simd(int64_t{78}),
      lset(int64_t{25})
    );
  } else {
    return xa_be_wasm_asm(
      acc,
      lget(int64_t{7}),
      i32(int64_t{8}),
      op(int64_t{70}),
      if_(int64_t{64}),
      lget(int64_t{25}),
      xa_r5w_vconst(
        sexp(
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{255},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      xa_obj_wasm_simd(int64_t{78}),
      lset(int64_t{25}),
      end()
    );
  }
}

/// Emit v128.load64_zero when ld64-p else v128.load.
// local
[[nodiscard]] AlVal xa_r5w_vld_sel(auto ld64_p, auto acc) {
  if (al_truthy(ld64_p)) {
    return xa_r5w_vld64z(int64_t{0}, acc);
  } else {
    return xa_r5w_vld(int64_t{0}, acc);
  }
}

/// Emit v128.store64_lane 0 when st64-p else v128.store.
// local
[[nodiscard]] AlVal xa_r5w_vst_sel(auto st64_p, auto acc) {
  if (al_truthy(st64_p)) {
    return xa_r5w_vst_lane(int64_t{91}, int64_t{0}, int64_t{0}, acc);
  } else {
    return xa_r5w_vst(int64_t{0}, acc);
  }
}

/// Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
/// Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
/// Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
// local
[[nodiscard]] AlVal xa_r5w_lpf_core(auto eight_only, auto acc) {
  return xa_be_wasm_asm(
    acc,
    i32(int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{28}),
    i32(int64_t{128}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{29}),
    xa_r5w_lpf_adiff(int64_t{16}, int64_t{17}),
    xa_r5w_lpf_adiff(int64_t{18}, int64_t{19}),
    xa_obj_wasm_simd(int64_t{121}),
    ltee(int64_t{22}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{115}),
    lget(int64_t{28}),
    xa_obj_wasm_simd(int64_t{35}),
    xa_obj_wasm_simd(int64_t{77}),
    lset(int64_t{24}),
    lget(int64_t{22}),
    xa_r5w_lpf_adiff(int64_t{15}, int64_t{16}),
    xa_obj_wasm_simd(int64_t{121}),
    xa_r5w_lpf_adiff(int64_t{19}, int64_t{20}),
    xa_obj_wasm_simd(int64_t{121}),
    xa_r5w_lpf_adiff(int64_t{14}, int64_t{15}),
    xa_obj_wasm_simd(int64_t{121}),
    xa_r5w_lpf_adiff(int64_t{20}, int64_t{21}),
    xa_obj_wasm_simd(int64_t{121}),
    lget(int64_t{9}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{115}),
    lget(int64_t{28}),
    xa_obj_wasm_simd(int64_t{35}),
    lset(int64_t{25}),
    xa_r5w_lpf_adiff(int64_t{17}, int64_t{18}),
    lset(int64_t{22}),
    xa_r5w_lpf_adiff(int64_t{16}, int64_t{19}),
    lset(int64_t{23}),
    lget(int64_t{8}),
    i32(int64_t{1}),
    op(int64_t{106}),
    xa_obj_wasm_simd(int64_t{16}),
    ltee(int64_t{26}),
    lget(int64_t{22}),
    xa_obj_wasm_simd(int64_t{137}),
    i32(int64_t{2}),
    xa_obj_wasm_simd(int64_t{139}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{142}),
    xa_obj_wasm_simd(int64_t{49}),
    lget(int64_t{26}),
    lget(int64_t{22}),
    xa_obj_wasm_simd(int64_t{138}),
    i32(int64_t{2}),
    xa_obj_wasm_simd(int64_t{139}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{138}),
    xa_obj_wasm_simd(int64_t{142}),
    xa_obj_wasm_simd(int64_t{49}),
    xa_obj_wasm_simd(int64_t{101}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{78}),
    lset(int64_t{25}),
    xa_r5w_lpf_mask8(eight_only),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{83}),
    ltee(int64_t{12}),
    if_(int64_t{64}),
    lget(int64_t{25}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{79}),
    ltee(int64_t{26}),
    xa_obj_wasm_simd(int64_t{83}),
    lset(int64_t{13}),
    lget(int64_t{18}),
    xa_obj_wasm_simd(int64_t{137}),
    lget(int64_t{17}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{145}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{149}),
    lset(int64_t{30}),
    lget(int64_t{18}),
    xa_obj_wasm_simd(int64_t{138}),
    lget(int64_t{17}),
    xa_obj_wasm_simd(int64_t{138}),
    xa_obj_wasm_simd(int64_t{145}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{149}),
    lset(int64_t{31}),
    lget(int64_t{16}),
    lget(int64_t{29}),
    xa_obj_wasm_simd(int64_t{81}),
    lget(int64_t{19}),
    lget(int64_t{29}),
    xa_obj_wasm_simd(int64_t{81}),
    xa_obj_wasm_simd(int64_t{114}),
    lset(int64_t{27}),
    lget(int64_t{30}),
    lget(int64_t{27}),
    xa_obj_wasm_simd(int64_t{135}),
    xa_obj_wasm_simd(int64_t{142}),
    lget(int64_t{31}),
    lget(int64_t{27}),
    xa_obj_wasm_simd(int64_t{136}),
    xa_obj_wasm_simd(int64_t{142}),
    xa_obj_wasm_simd(int64_t{101}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{78}),
    ltee(int64_t{27}),
    i32(int64_t{4}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{111}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{108}),
    lset(int64_t{22}),
    lget(int64_t{27}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{111}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{108}),
    lset(int64_t{23}),
    lget(int64_t{11}),
    if_(int64_t{64}),
    lget(int64_t{27}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{79}),
    ltee(int64_t{27}),
    xa_obj_wasm_simd(int64_t{135}),
    lset(int64_t{30}),
    lget(int64_t{27}),
    xa_obj_wasm_simd(int64_t{136}),
    lset(int64_t{31}),
    i32(int64_t{63}),
    xa_obj_wasm_simd(int64_t{16}),
    lset(int64_t{32}),
    xa_r5w_lpf_mb_delta(int64_t{27}),
    lget(int64_t{23}),
    lget(int64_t{27}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{82}),
    lset(int64_t{33}),
    xa_r5w_lpf_apply(int64_t{17}, int64_t{33}, true),
    lget(int64_t{22}),
    lget(int64_t{27}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{82}),
    lset(int64_t{33}),
    xa_r5w_lpf_apply(int64_t{18}, int64_t{33}, nullptr),
    lget(int64_t{13}),
    if_(int64_t{64}),
    xa_r5w_lpf_mb_delta(int64_t{18}),
    xa_r5w_lpf_apply(int64_t{16}, int64_t{27}, true),
    xa_r5w_lpf_apply(int64_t{19}, int64_t{27}, nullptr),
    xa_r5w_lpf_mb_delta(int64_t{9}),
    xa_r5w_lpf_apply(int64_t{15}, int64_t{27}, true),
    xa_r5w_lpf_apply(int64_t{20}, int64_t{27}, nullptr),
    end(),
    else_(),
    lget(int64_t{30}),
    lget(int64_t{31}),
    xa_obj_wasm_simd(int64_t{101}),
    lget(int64_t{26}),
    xa_obj_wasm_simd(int64_t{78}),
    ltee(int64_t{27}),
    i32(int64_t{4}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{111}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{108}),
    lset(int64_t{32}),
    lget(int64_t{27}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{15}),
    xa_obj_wasm_simd(int64_t{111}),
    i32(int64_t{3}),
    xa_obj_wasm_simd(int64_t{108}),
    lset(int64_t{33}),
    lget(int64_t{23}),
    lget(int64_t{33}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{82}),
    lset(int64_t{27}),
    xa_r5w_lpf_apply(int64_t{17}, int64_t{27}, true),
    lget(int64_t{22}),
    lget(int64_t{32}),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{82}),
    lset(int64_t{27}),
    xa_r5w_lpf_apply(int64_t{18}, int64_t{27}, nullptr),
    lget(int64_t{13}),
    if_(int64_t{64}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{135}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{140}),
    lget(int64_t{32}),
    xa_obj_wasm_simd(int64_t{136}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{16}),
    xa_obj_wasm_simd(int64_t{142}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{140}),
    xa_obj_wasm_simd(int64_t{101}),
    lset(int64_t{27}),
    xa_r5w_lpf_apply(int64_t{16}, int64_t{27}, true),
    xa_r5w_lpf_apply(int64_t{19}, int64_t{27}, nullptr),
    end(),
    end(),
    end()
  );
}

/// Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21.
// local
[[nodiscard]] AlVal xa_r5w_lpf_ld8(auto r, auto ld64_p, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_lpf_ld8(
      al_fx_add(r, int64_t{1}),
      ld64_p,
      xa_be_wasm_asm(
        acc,
        lget(int64_t{4}),
        xa_r5w_vld_sel(ld64_p),
        lset((int64_t{14} + r)),
        lget(int64_t{4}),
        lget(int64_t{6}),
        op(int64_t{106}),
        lset(int64_t{4})
      )
    );
  }
}

/// Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B.
// local
[[nodiscard]] AlVal xa_r5w_lpf_vst8(auto r, auto kind, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5w_lpf_vst8(
      al_fx_add(r, int64_t{1}),
      kind,
      [&]() -> AlVal {
        if (kind == int64_t{0}) {
          return xa_be_wasm_asm(
            acc,
            lget(int64_t{4}),
            i32(int64_t{1}),
            op(int64_t{107}),
            lget((int64_t{14} + r)),
            xa_obj_wasm_simd_bytes(int64_t{29}, sexp(int64_t{0})),
            i64(int64_t{24}),
            op(int64_t{136}),
            op(int64_t{167}),
            mem(int64_t{59}, int64_t{0}, int64_t{0}),
            lget(int64_t{4}),
            lget(int64_t{6}),
            op(int64_t{106}),
            lset(int64_t{4})
          );
        } else if (kind == int64_t{1}) {
          return xa_be_wasm_asm(
            acc,
            lget(int64_t{4}),
            i32(int64_t{2}),
            op(int64_t{107}),
            lget((int64_t{14} + r)),
            xa_obj_wasm_simd_bytes(int64_t{29}, sexp(int64_t{0})),
            i64(int64_t{16}),
            op(int64_t{136}),
            op(int64_t{167}),
            mem(int64_t{54}, int64_t{0}, int64_t{0}),
            lget(int64_t{4}),
            lget(int64_t{6}),
            op(int64_t{106}),
            lset(int64_t{4})
          );
        } else {
          return xa_be_wasm_asm(
            acc,
            lget(int64_t{4}),
            i32(int64_t{3}),
            op(int64_t{107}),
            lget((int64_t{14} + r)),
            xa_obj_wasm_simd_bytes(int64_t{29}, sexp(int64_t{0})),
            i64(int64_t{8}),
            op(int64_t{136}),
            op(int64_t{167}),
            mem(int64_t{54}, int64_t{0}, int64_t{0}),
            lget(int64_t{4}),
            i32(int64_t{1}),
            op(int64_t{106}),
            lget((int64_t{14} + r)),
            xa_obj_wasm_simd_bytes(int64_t{29}, sexp(int64_t{0})),
            i64(int64_t{40}),
            op(int64_t{136}),
            op(int64_t{167}),
            mem(int64_t{59}, int64_t{0}, int64_t{0}),
            lget(int64_t{4}),
            lget(int64_t{6}),
            op(int64_t{106}),
            lset(int64_t{4})
          );
        }
      }()
    );
  }
}

/// Store one H-16 or H-8 LPF row v into [local 4].
// local
[[nodiscard]] AlVal xa_r5w_lpf_hst1(auto st64_p, auto v, auto acc) {
  return xa_be_wasm_asm(acc, lget(int64_t{4}), lget(v), xa_r5w_vst_sel(st64_p));
}

/// Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner.
// local
[[nodiscard]] AlVal xa_r5w_lpf_hst(auto st64_p, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{5}),
    lget(int64_t{6}),
    i32(int64_t{3}),
    op(int64_t{108}),
    op(int64_t{107}),
    lset(int64_t{4}),
    lget(int64_t{13}),
    if_(int64_t{64}),
    lget(int64_t{11}),
    if_(int64_t{64}),
    xa_r5w_lpf_hst1(st64_p, int64_t{15}),
    end(),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{16}),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{17}),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{18}),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{19}),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    lget(int64_t{11}),
    if_(int64_t{64}),
    xa_r5w_lpf_hst1(st64_p, int64_t{20}),
    end(),
    else_(),
    lget(int64_t{4}),
    lget(int64_t{6}),
    i32(int64_t{2}),
    op(int64_t{108}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{17}),
    lget(int64_t{4}),
    lget(int64_t{6}),
    op(int64_t{106}),
    lset(int64_t{4}),
    xa_r5w_lpf_hst1(st64_p, int64_t{18}),
    end()
  );
}

/// Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner).
// local
[[nodiscard]] AlVal xa_r5w_vp8_lpf_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r5w_wrap(int64_t{0}, int64_t{4}),
    xa_r5w_wrap(int64_t{1}, int64_t{5}),
    xa_r5w_wrap(int64_t{2}, int64_t{6}),
    xa_r5w_wrap(int64_t{3}, int64_t{8}),
    lget(int64_t{4}),
    i32(int64_t{4}),
    op(int64_t{118}),
    i32(int64_t{255}),
    op(int64_t{113}),
    lset(int64_t{7}),
    lget(int64_t{4}),
    i32(int64_t{15}),
    op(int64_t{113}),
    ltee(int64_t{4}),
    i32(int64_t{2}),
    op(int64_t{72}),
    lset(int64_t{11}),
    lget(int64_t{8}),
    i32(int64_t{255}),
    op(int64_t{113}),
    lset(int64_t{10}),
    lget(int64_t{8}),
    i32(int64_t{8}),
    op(int64_t{118}),
    i32(int64_t{255}),
    op(int64_t{113}),
    lset(int64_t{9}),
    lget(int64_t{8}),
    i32(int64_t{16}),
    op(int64_t{118}),
    i32(int64_t{255}),
    op(int64_t{113}),
    i32(int64_t{1}),
    op(int64_t{116}),
    i32(int64_t{1}),
    op(int64_t{106}),
    lset(int64_t{8}),
    lget(int64_t{4}),
    i32(int64_t{1}),
    op(int64_t{113}),
    op(int64_t{69}),
    if_(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{6}),
    i32(int64_t{2}),
    op(int64_t{116}),
    op(int64_t{107}),
    lset(int64_t{4}),
    lget(int64_t{7}),
    i32(int64_t{16}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_lpf_ld8(int64_t{0}, nullptr),
    else_(),
    xa_r5w_lpf_ld8(int64_t{0}, true),
    end(),
    xa_r5w_lpf_core(nullptr),
    lget(int64_t{12}),
    if_(int64_t{64}),
    lget(int64_t{7}),
    i32(int64_t{16}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r5w_lpf_hst(nullptr),
    else_(),
    xa_r5w_lpf_hst(true),
    end(),
    end(),
    else_(),
    lget(int64_t{7}),
    i32(int64_t{3}),
    op(int64_t{118}),
    op(int64_t{173}),
    lset(int64_t{0}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    i32(int64_t{4}),
    op(int64_t{107}),
    lset(int64_t{4}),
    xa_r5w_lpf_ld8(int64_t{0}, true),
    xa_r5w_lpf_tr8x8(),
    xa_r5w_lpf_core(true),
    lget(int64_t{12}),
    if_(int64_t{64}),
    xa_r5w_lpf_tr8x8(),
    lget(int64_t{5}),
    lset(int64_t{4}),
    lget(int64_t{13}),
    if_(int64_t{64}),
    lget(int64_t{11}),
    if_(int64_t{64}),
    xa_r5w_lpf_vst8(int64_t{0}, int64_t{2}),
    else_(),
    xa_r5w_lpf_vst8(int64_t{0}, int64_t{1}),
    end(),
    else_(),
    xa_r5w_lpf_vst8(int64_t{0}, int64_t{0}),
    end(),
    end(),
    lget(int64_t{5}),
    lget(int64_t{6}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    lset(int64_t{5}),
    lget(int64_t{0}),
    i64(int64_t{1}),
    op(int64_t{125}),
    ltee(int64_t{0}),
    i64(int64_t{0}),
    op(int64_t{82}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    end(),
    lget(int64_t{7}),
    op(int64_t{173})
  );
  return al_list(
    "rt_r5_vp8_lpf_hw",
    xa_r5w_rep(int64_t{4}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r5w_rep(int64_t{10}, int64_t{127}, xa_r5w_rep(int64_t{20}, int64_t{123}, nullptr)),
    body
  );
}

/// Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active).
[[nodiscard]] AlVal xa_be_wasm_r5_media_leaf_rec(auto nm) {
  if (al_equal(nm, "rt_r5_png_unfilter_hw")) {
    return xa_r5w_png_unfilter_rec();
  } else if (al_equal(nm, "rt_r5_vp8l_xform_hw")) {
    return xa_r5w_vp8l_xform_rec();
  } else if (al_equal(nm, "rt_r5_idct8x8_hw")) {
    return xa_r5w_idct8x8_rec();
  } else if (al_equal(nm, "rt_r5_fdct8x8_hw")) {
    return xa_r5w_fdct8x8_rec();
  } else if (al_equal(nm, "rt_r5_vp8_lpf_hw")) {
    return xa_r5w_vp8_lpf_rec();
  } else {
    return nullptr;
  }
}

/// True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop).
// local
[[nodiscard]] AlVal xa_be_wasm_blk_has_f64_loadx_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.loadx") &&
      al_is_pair(ds) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "f64")) {
      return true;
    } else {
      return xa_be_wasm_blk_has_f64_loadx_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`.
[[nodiscard]] AlVal xa_be_wasm_fn_has_f64_loadx_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    if (al_truthy(xa_be_wasm_blk_has_f64_loadx_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_wasm_fn_has_f64_loadx_p(blks, al_fx_add(bi, int64_t{1}), nb);
    }
  }
}

/// True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_ret_iv_blk_p(auto blks, auto i, auto nb, auto bnm, auto iv_nm) {
  if (i >= nb) {
    return nullptr;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    if (al_equal(al_str(xa_air_blk_name(b)), bnm)) {
      const auto tm = xa_air_blk_term(b);
      return (al_is_null(xa_air_blk_params(b)) &&
        (xa_air_v_ninsts(xa_air_blk_insts(b)) == int64_t{0}) &&
        (!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "ret") &&
        (xa_list_len(xa_air_term_args(tm)) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))), iv_nm));
    } else {
      return xa_be_wasm_f64x2_ret_iv_blk_p(blks, al_fx_add(i, int64_t{1}), nb, bnm, iv_nm);
    }
  }
}

/// True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_ld_p(auto ins, auto iv_nm, auto bm, auto tiv32) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (al_equal(op, "l.loadx") &&
    al_is_pair(ds) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "f64") &&
    (xa_list_len(as) == int64_t{5}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, as))), iv_nm) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{3}, as)) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{4}, as)) >= int64_t{0}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{4}, as)) <= int64_t{4294967295LL})) {
    const auto bnm = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    const auto bloc = al_get(bm, bnm);
    if (al_is_null(bloc) || ((!al_is_null(tiv32)) && (bloc == tiv32))) {
      return nullptr;
    } else {
      return al_list(
        al_str(xa_air_v_dst_name(al_head(ds))),
        bloc,
        xa_air_v_op_arg1(al_nth(int64_t{4}, as))
      );
    }
  } else {
    return nullptr;
  }
}

/// True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_sub_p(auto ins, auto src_nm) {
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (al_equal(al_str(xa_air_inst_op(ins)), "l.fsub") &&
    al_is_pair(ds) &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), src_nm) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    return al_cons(al_str(xa_air_v_dst_name(al_head(ds))), al_nth(int64_t{1}, as));
  } else {
    return nullptr;
  }
}

/// True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_sq_p(auto ins, auto vnm) {
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (al_equal(al_str(xa_air_inst_op(ins)), "l.fmul") &&
    al_is_pair(ds) &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), vnm) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, as))), vnm)) {
    return al_str(xa_air_v_dst_name(al_head(ds)));
  } else {
    return nullptr;
  }
}

/// Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_b2_args_ok_p(auto bps, auto jargs, auto iv_nm, auto step_dst) {
  if (al_is_null(bps) && al_is_null(jargs)) {
    return true;
  } else if (al_is_null(bps) || al_is_null(jargs)) {
    return nullptr;
  } else {
    const auto pnm = al_str(xa_air_v_param_name(al_head(bps)));
    const auto a = al_head(jargs);
    const auto want = al_if(al_equal(pnm, iv_nm), [&]() { return step_dst; }, [&]() { return pnm; });
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(al_str(xa_air_v_op_arg1(a)), want)) {
      return xa_be_wasm_f64x2_b2_args_ok_p(al_tail(bps), al_tail(jargs), iv_nm, step_dst);
    } else {
      return nullptr;
    }
  }
}

/// True when variable name `vnm` is not defined by any instruction in `insts[i..n)`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_not_def_in_p(auto vnm, auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i));
    if (al_is_pair(ds) && al_equal(al_str(xa_air_v_dst_name(al_head(ds))), vnm)) {
      return nullptr;
    } else {
      return xa_be_wasm_f64x2_not_def_in_p(vnm, insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`).
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_inv_var_p(auto op, auto iv_nm, auto i0, auto n0, auto i1, auto n1, auto i2, auto n2) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = al_str(xa_air_v_op_arg1(op));
    return al_and(
      (!(al_equal(nm, iv_nm))),
      [&]() -> AlVal {
        return al_and(
          xa_be_wasm_f64x2_not_def_in_p(nm, i0, int64_t{0}, n0),
          [&]() -> AlVal {
            return al_and(
              xa_be_wasm_f64x2_not_def_in_p(nm, i1, int64_t{0}, n1),
              [&]() -> AlVal {
                return xa_be_wasm_f64x2_not_def_in_p(nm, i2, int64_t{0}, n2);
              }
            );
          }
        );
      }
    );
  }
}

/// Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
/// Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
[[nodiscard]] AlVal xa_be_wasm_f64x2_match_dist(auto blks, auto bi, auto le, auto iv_sym, auto bm, auto fx) {
  if ((!(al_fx_sub(le, bi) == int64_t{2})) || al_is_null(iv_sym) || al_is_null(bm)) {
    return nullptr;
  } else {
    const auto iv_nm = al_str(iv_sym);
    const auto iv_loc = al_get(al_get(fx, "loc"), iv_nm);
    const auto iv_slot = al_get(al_get(fx, "slots"), iv_nm);
    const auto b0 = xa_air_v_blk_at(blks, bi);
    const auto b1 = xa_air_v_blk_at(blks, al_fx_add(bi, int64_t{1}));
    const auto b2 = xa_air_v_blk_at(blks, al_fx_add(bi, int64_t{2}));
    const auto i0 = xa_air_blk_insts(b0);
    const auto n0 = xa_air_v_ninsts(i0);
    const auto i1 = xa_air_blk_insts(b1);
    const auto n1 = xa_air_v_ninsts(i1);
    const auto i2 = xa_air_blk_insts(b2);
    const auto n2 = xa_air_v_ninsts(i2);
    const auto t0 = xa_air_blk_term(b0);
    const auto t1 = xa_air_blk_term(b1);
    const auto t2 = xa_air_blk_term(b2);
    if (al_is_null(iv_loc) ||
      (!al_is_null(iv_slot)) ||
      (n0 < int64_t{2}) ||
      (n0 > int64_t{3}) ||
      (!(n1 == int64_t{8})) ||
      (n2 < int64_t{1}) ||
      (n2 > int64_t{2}) ||
      (!al_is_null(xa_air_blk_params(b1))) ||
      (!al_is_null(xa_air_blk_params(b2))) ||
      (!(al_equal(al_str(xa_air_term_op(t0)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(t0)) == int64_t{3})) ||
      (!(al_equal(al_str(xa_air_term_op(t1)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(t1)) == int64_t{3})) ||
      (!(al_equal(al_str(xa_air_term_op(t2)), "jump"))) ||
      (!(xa_list_len(xa_air_term_args(t2)) == int64_t{1}))) {
      return nullptr;
    } else {
      const auto in00 = xa_air_v_inst_at(i0, int64_t{0});
      const auto ivb_ok = (al_equal(al_str(xa_air_inst_op(in00)), "l.val.bits") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in00))), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in00)))), iv_nm));
      const auto ivb_nm = al_if(al_truthy(ivb_ok), [&]() { return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in00)))); }, [&]() { return ""; });
      const auto in0c = xa_air_v_inst_at(i0, al_fx_sub(n0, int64_t{1}));
      const auto end_r = [&]() -> AlVal {
        if (n0 == int64_t{3}) {
          const auto in01 = xa_air_v_inst_at(i0, int64_t{1});
          const auto eok = al_equal(al_str(xa_air_inst_op(in01)), "l.val.bits");
          const auto enm = al_if(al_truthy(eok), [&]() { return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in01)))); }, [&]() { return ""; });
          if (al_truthy(eok) &&
            al_equal(al_str(xa_air_inst_op(in0c)), "l.lt") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in0c))), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in0c)))), ivb_nm) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(in0c))), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(in0c)))), enm)) {
            return al_nth(int64_t{0}, xa_air_inst_args(in01));
          } else {
            return nullptr;
          }
        } else if (al_equal(al_str(xa_air_inst_op(in0c)), "l.lt") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in0c))), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in0c)))), ivb_nm) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(in0c))), al_sym("imm-i"))) {
          return al_nth(int64_t{1}, xa_air_inst_args(in0c));
        } else {
          return nullptr;
        }
      }();
      const auto c0_dst = al_if((al_truthy(ivb_ok) && al_is_pair(xa_air_inst_dsts(in0c))), [&]() { return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in0c)))); }, [&]() { return ""; });
      const auto t0_cond = al_nth(int64_t{0}, xa_air_term_args(t0));
      const auto cmp0_ok = al_and(
        ivb_ok,
        [&]() -> AlVal {
          return ((!al_is_null(end_r)) &&
            al_eq(xa_air_v_op_tag(t0_cond), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(t0_cond)), c0_dst) &&
            al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, xa_air_term_args(t0)))));
        }
      );
      const auto end_op = end_r;
      const auto b0_thn = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(t0))));
      const auto b1_els = al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(t1))));
      const auto b2_tgt = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(t2))));
      const auto tiv32 = al_get(fx, "tiv32");
      const auto ld0 = al_if(al_truthy(cmp0_ok), [&]() { return xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, int64_t{0}), ivb_nm, bm, tiv32); }, [&]() { return nullptr; });
      const auto sub0 = al_if(al_is_null(ld0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, int64_t{1}), al_nth(int64_t{0}, ld0)); });
      const auto ld1 = al_if(al_is_null(sub0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, int64_t{2}), ivb_nm, bm, tiv32); });
      const auto sub1 = al_if(al_is_null(ld1), [&]() { return nullptr; }, [&]() { return xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, int64_t{3}), al_nth(int64_t{0}, ld1)); });
      const auto sq0 = al_if(al_is_null(sub1), [&]() { return nullptr; }, [&]() { return xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, int64_t{4}), al_head(sub0)); });
      const auto sq1 = al_if(al_is_null(sq0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, int64_t{5}), al_head(sub1)); });
      const auto in16 = xa_air_v_inst_at(i1, int64_t{6});
      const auto in17 = xa_air_v_inst_at(i1, int64_t{7});
      const auto add_ok = ((!al_is_null(sq1)) &&
        al_equal(al_str(xa_air_inst_op(in16)), "l.fadd") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in16))), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in16)))), sq0) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(in16))), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(in16)))), sq1));
      const auto sum_nm = al_if(al_truthy(add_ok), [&]() { return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in16)))); }, [&]() { return ""; });
      const auto t1_cond = al_nth(int64_t{0}, xa_air_term_args(t1));
      const auto fcmp_ok = al_and(
        add_ok,
        [&]() -> AlVal {
          return (al_equal(al_str(xa_air_inst_op(in17)), "l.fcmp") &&
            al_is_pair(xa_air_inst_dsts(in17)) &&
            (xa_list_len(xa_air_inst_args(in17)) == int64_t{3}) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in17)))), "olt") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(in17))), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(in17)))), sum_nm) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(in17))), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(t1_cond), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(t1_cond)), al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in17))))) &&
            al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, xa_air_term_args(t1)))));
        }
      );
      const auto in20 = xa_air_v_inst_at(i2, int64_t{0});
      const auto step_ok = (al_equal(al_str(xa_air_inst_op(in20)), "l.add") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in20))), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in20)))), ivb_nm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(in20))), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(in20))) == int64_t{8}));
      const auto step_add_nm = al_if((al_truthy(step_ok) && al_is_pair(xa_air_inst_dsts(in20))), [&]() { return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in20)))); }, [&]() { return ""; });
      const auto step_dst = [&]() -> AlVal {
        if (!al_truthy(step_ok)) {
          return nullptr;
        } else if (n2 == int64_t{1}) {
          return step_add_nm;
        } else {
          const auto in21 = xa_air_v_inst_at(i2, int64_t{1});
          if (al_equal(al_str(xa_air_inst_op(in21)), "l.fix.word") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(in21))), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(in21)))), step_add_nm) &&
            al_is_pair(xa_air_inst_dsts(in21))) {
            return al_str(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in21))));
          } else {
            return nullptr;
          }
        }
      }();
      const auto b2_jargs = xa_air_v_op_arg2(al_nth(int64_t{0}, xa_air_term_args(t2)));
      const auto b2_ok = al_and(
        (!al_is_null(step_dst)),
        [&]() -> AlVal {
          return xa_be_wasm_f64x2_b2_args_ok_p(xa_air_blk_params(b0), b2_jargs, iv_nm, step_dst);
        }
      );
      if (al_truthy(fcmp_ok) &&
        al_truthy(b2_ok) &&
        al_equal(b0_thn, al_str(xa_air_blk_name(b1))) &&
        al_equal(b1_els, al_str(xa_air_blk_name(b2))) &&
        al_equal(b2_tgt, al_str(xa_air_blk_name(b0))) &&
        (al_nth(int64_t{2}, ld0) == al_nth(int64_t{2}, ld1)) &&
        al_truthy(xa_be_wasm_f64x2_inv_var_p(al_tail(sub0), iv_nm, i0, n0, i1, n1, i2, n2)) &&
        al_truthy(xa_be_wasm_f64x2_inv_var_p(al_tail(sub1), iv_nm, i0, n0, i1, n1, i2, n2)) &&
        al_truthy(xa_be_wasm_f64x2_inv_var_p(
          al_nth(int64_t{2}, xa_air_inst_args(in17)),
          iv_nm,
          i0,
          n0,
          i1,
          n1,
          i2,
          n2
        )) &&
        (al_eq(xa_air_v_op_tag(end_op), al_sym("imm-i")) ||
          al_truthy(xa_be_wasm_f64x2_inv_var_p(end_op, iv_nm, i0, n0, i1, n1, i2, n2))) &&
        (!(al_is_null(al_get(fx, "tv3"))))) {
        const auto hit_nm = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(t1))));
        const auto dir_ret = al_and(
          (!(al_truthy(al_get(fx, "framed")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(al_get(fx, "cold-wrap")))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(al_get(fx, "has-hnd")))),
                  [&]() -> AlVal {
                    return al_and(
                      (al_or(al_get(fx, "nat"), [&]() -> AlVal { return int64_t{0}; }) == int64_t{0}),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_get(fx, "res"), sexp(int64_t{126})),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, xa_air_term_args(t1)))),
                              [&]() -> AlVal {
                                return xa_be_wasm_f64x2_ret_iv_blk_p(blks, int64_t{0}, al_get(fx, "nb"), hit_nm, iv_nm);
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
        return al_list(
          iv_loc,
          end_op,
          al_nth(int64_t{1}, ld0),
          al_nth(int64_t{1}, ld1),
          al_nth(int64_t{2}, ld0),
          al_tail(sub0),
          al_tail(sub1),
          al_nth(int64_t{2}, xa_air_inst_args(in17)),
          dir_ret
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_pair_lt(auto bx, auto by, auto tiv, auto off, auto tv0, auto tv1, auto tv2, auto tmp, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(bx, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(tiv, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{106}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_simd(int64_t{0}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_uleb(int64_t{3}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_uleb(off, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_local_get(tv0, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_simd(int64_t{241}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_obj_wasm_local_tee(tmp, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_obj_wasm_local_get(tmp, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_obj_wasm_simd(int64_t{242}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_obj_wasm_local_get(by, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_obj_wasm_local_get(tiv, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_obj_wasm_op(int64_t{106}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_obj_wasm_simd(int64_t{0}, _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_obj_wasm_uleb(int64_t{3}, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_obj_wasm_uleb(off, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_obj_wasm_local_get(tv1, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_obj_wasm_simd(int64_t{241}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_obj_wasm_local_tee(tmp, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_obj_wasm_local_get(tmp, _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_obj_wasm_simd(int64_t{242}, _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_obj_wasm_simd(int64_t{240}, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_obj_wasm_local_get(tv2, _x_th_24);
  return xa_obj_wasm_simd(int64_t{73}, _x_th_25);
}

/// Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`.
// local
[[nodiscard]] AlVal xa_be_wasm_f64x2_hit_exit(auto tiv, auto tmsk, auto dir_ret, auto br_depth, auto acc) {
  const auto ah = xa_obj_wasm_op(
    int64_t{106},
    xa_obj_wasm_op(
      int64_t{116},
      xa_obj_wasm_i32_const(
        int64_t{3},
        xa_obj_wasm_op(
          int64_t{69},
          xa_obj_wasm_op(
            int64_t{113},
            xa_obj_wasm_i32_const(
              int64_t{1},
              xa_obj_wasm_local_get(tmsk, xa_obj_wasm_local_get(tiv, acc))
            )
          )
        )
      )
    )
  );
  if (al_truthy(dir_ret)) {
    return xa_obj_wasm_op(
      int64_t{15},
      xa_obj_wasm_global_set(
        xa_be_wasm_g_mvn(),
        xa_obj_wasm_i32_const(int64_t{1}, xa_obj_wasm_op(int64_t{173}, ah))
      )
    );
  } else {
    return xa_obj_wasm_br(br_depth, xa_obj_wasm_local_set(tiv, ah));
  }
}

/// Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search.
[[nodiscard]] AlVal xa_be_wasm_emit_f64x2_dist_preloop(auto m, auto fx, auto mc, auto acc) {
  const auto iv_loc = al_nth(int64_t{0}, m);
  const auto end_op = al_nth(int64_t{1}, m);
  const auto bx = al_nth(int64_t{2}, m);
  const auto by = al_nth(int64_t{3}, m);
  const auto off = al_nth(int64_t{4}, m);
  const auto xi_op = al_nth(int64_t{5}, m);
  const auto yi_op = al_nth(int64_t{6}, m);
  const auto thr_op = al_nth(int64_t{7}, m);
  const auto dir_ret = al_nth(int64_t{8}, m);
  const auto tiv = al_get(fx, "tiv32");
  const auto tend = al_get(fx, "ti2");
  const auto tmsk = al_get(fx, "ti");
  const auto tv0 = al_get(fx, "tv0");
  const auto tv1 = al_get(fx, "tv1");
  const auto tv2 = al_get(fx, "tv2");
  const auto tv3 = al_get(fx, "tv3");
  const auto r_end = xa_be_wasm_op(end_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto g0 = xa_obj_wasm_op(
    int64_t{88},
    xa_obj_wasm_i64_const(
      int64_t{2147483632},
      xa_obj_wasm_local_tee(al_get(fx, "ta"), al_head(r_end))
    )
  );
  const auto g1 = xa_obj_wasm_op(
    int64_t{113},
    xa_obj_wasm_op(
      int64_t{88},
      xa_obj_wasm_i64_const(int64_t{2147483632}, xa_obj_wasm_local_get(iv_loc, g0))
    )
  );
  const auto a0 = xa_obj_wasm_if(int64_t{64}, g1);
  const auto a1 = xa_obj_wasm_local_set(
    tend,
    xa_obj_wasm_op(int64_t{167}, xa_obj_wasm_local_get(al_get(fx, "ta"), a0))
  );
  const auto a2 = xa_obj_wasm_local_set(
    tiv,
    xa_obj_wasm_op(int64_t{167}, xa_obj_wasm_local_get(iv_loc, a1))
  );
  const auto a2b = xa_obj_wasm_if(
    int64_t{64},
    xa_obj_wasm_op(
      int64_t{77},
      xa_obj_wasm_local_get(
        tend,
        xa_obj_wasm_op(
          int64_t{106},
          xa_obj_wasm_i32_const(int64_t{16}, xa_obj_wasm_local_get(tiv, a2))
        )
      )
    )
  );
  const auto a2c = xa_obj_wasm_local_set(
    tend,
    xa_obj_wasm_op(
      int64_t{107},
      xa_obj_wasm_i32_const(int64_t{16}, xa_obj_wasm_local_get(tend, a2b))
    )
  );
  const auto r_xi = xa_be_wasm_op(xi_op, int64_t{124}, nullptr, fx, al_tail(r_end), a2c);
  const auto a_xi = xa_obj_wasm_local_set(tv0, xa_obj_wasm_simd(int64_t{20}, al_head(r_xi)));
  const auto r_yi = xa_be_wasm_op(yi_op, int64_t{124}, nullptr, fx, al_tail(r_xi), a_xi);
  const auto a_yi = xa_obj_wasm_local_set(tv1, xa_obj_wasm_simd(int64_t{20}, al_head(r_yi)));
  const auto r_th = xa_be_wasm_op(thr_op, int64_t{124}, nullptr, fx, al_tail(r_yi), a_yi);
  const auto a_th = xa_obj_wasm_local_set(tv2, xa_obj_wasm_simd(int64_t{20}, al_head(r_th)));
  const auto a3 = xa_obj_wasm_loop(int64_t{64}, xa_obj_wasm_block(int64_t{64}, a_th));
  const auto a4 = xa_obj_wasm_br_if(
    int64_t{1},
    xa_obj_wasm_op(int64_t{75}, xa_obj_wasm_local_get(tend, xa_obj_wasm_local_get(tiv, a3)))
  );
  const auto a7 = xa_obj_wasm_if(
    int64_t{64},
    xa_obj_wasm_local_tee(
      tmsk,
      xa_obj_wasm_simd(
        int64_t{196},
        xa_be_wasm_f64x2_pair_lt(bx, by, tiv, off, tv0, tv1, tv2, tv3, a4)
      )
    )
  );
  const auto a8 = xa_obj_wasm_end(xa_be_wasm_f64x2_hit_exit(tiv, tmsk, dir_ret, int64_t{2}, a7));
  const auto a10 = xa_obj_wasm_end(
    xa_obj_wasm_end(
      xa_obj_wasm_br(
        int64_t{0},
        xa_obj_wasm_local_set(
          tiv,
          xa_obj_wasm_op(
            int64_t{106},
            xa_obj_wasm_i32_const(int64_t{16}, xa_obj_wasm_local_get(tiv, a8))
          )
        )
      )
    )
  );
  const auto a11 = xa_obj_wasm_end(
    xa_obj_wasm_end(
      xa_obj_wasm_local_set(
        iv_loc,
        xa_obj_wasm_op(int64_t{173}, xa_obj_wasm_local_get(tiv, a10))
      )
    )
  );
  return al_cons(a11, al_tail(r_th));
}

/// Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
/// Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
// local
[[nodiscard]] AlVal xa_be_wasm_fill64_loop(auto ns, auto acc) {
  if (al_truthy(ns)) {
    return xa_be_wasm_asm(
      acc,
      lget(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{79}),
      if_(int64_t{64}),
      xa_obj_wasm_loop(int64_t{64}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{8}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{16}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{24}),
      lget(int64_t{6}),
      i32(int64_t{32}),
      op(int64_t{106}),
      lset(int64_t{6}),
      lget(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{107}),
      ltee(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{79}),
      xa_obj_wasm_br_if(int64_t{0}),
      end(),
      end(),
      lget(int64_t{7}),
      if_(int64_t{64}),
      xa_obj_wasm_loop(int64_t{64}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      lget(int64_t{6}),
      i32(int64_t{8}),
      op(int64_t{106}),
      lset(int64_t{6}),
      lget(int64_t{7}),
      i32(int64_t{1}),
      op(int64_t{107}),
      ltee(int64_t{7}),
      xa_obj_wasm_br_if(int64_t{0}),
      end(),
      end()
    );
  } else {
    return xa_be_wasm_asm(
      acc,
      lget(int64_t{2}),
      xa_obj_wasm_simd(int64_t{18}),
      lset(int64_t{8}),
      lget(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{79}),
      if_(int64_t{64}),
      xa_obj_wasm_loop(int64_t{64}),
      lget(int64_t{6}),
      lget(int64_t{8}),
      xa_r5w_vmem(int64_t{11}, int64_t{3}, int64_t{0}),
      lget(int64_t{6}),
      lget(int64_t{8}),
      xa_r5w_vmem(int64_t{11}, int64_t{3}, int64_t{16}),
      lget(int64_t{6}),
      i32(int64_t{32}),
      op(int64_t{106}),
      lset(int64_t{6}),
      lget(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{107}),
      ltee(int64_t{7}),
      i32(int64_t{4}),
      op(int64_t{79}),
      xa_obj_wasm_br_if(int64_t{0}),
      end(),
      end(),
      lget(int64_t{7}),
      i32(int64_t{2}),
      op(int64_t{79}),
      if_(int64_t{64}),
      lget(int64_t{6}),
      lget(int64_t{8}),
      xa_r5w_vmem(int64_t{11}, int64_t{3}, int64_t{0}),
      lget(int64_t{6}),
      i32(int64_t{16}),
      op(int64_t{106}),
      lset(int64_t{6}),
      lget(int64_t{7}),
      i32(int64_t{2}),
      op(int64_t{107}),
      lset(int64_t{7}),
      end(),
      lget(int64_t{7}),
      if_(int64_t{64}),
      lget(int64_t{6}),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, int64_t{0}),
      end()
    );
  }
}

/// Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
/// SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
[[nodiscard]] AlVal xa_be_wasm_fill64_rec(auto ns) {
  const auto body = xa_be_wasm_asm(
    nullptr,
    lget(int64_t{1}),
    i64(int64_t{0}),
    op(int64_t{87}),
    if_(int64_t{64}),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_mvn()),
    lget(int64_t{3}),
    op(int64_t{15}),
    end(),
    lget(int64_t{1}),
    i64(int64_t{536870911}),
    op(int64_t{86}),
    xa_be_wasm_oob_br(),
    lget(int64_t{1}),
    i64(int64_t{3}),
    op(int64_t{134}),
    ltee(int64_t{4}),
    gget(xa_be_wasm_g_memlim()),
    ltee(int64_t{5}),
    op(int64_t{86}),
    xa_be_wasm_oob_br(),
    lget(int64_t{0}),
    i64(int64_t{4096}),
    op(int64_t{125}),
    lget(int64_t{5}),
    lget(int64_t{4}),
    op(int64_t{125}),
    op(int64_t{86}),
    xa_be_wasm_oob_br(),
    lget(int64_t{2}),
    op(int64_t{80}),
    lget(int64_t{2}),
    i64(int64_t{-1}),
    op(int64_t{81}),
    op(int64_t{114}),
    if_(int64_t{64}),
    lget(int64_t{0}),
    op(int64_t{167}),
    lget(int64_t{2}),
    op(int64_t{167}),
    lget(int64_t{4}),
    op(int64_t{167}),
    mfill(),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_mvn()),
    lget(int64_t{3}),
    op(int64_t{15}),
    end(),
    lget(int64_t{0}),
    op(int64_t{167}),
    lset(int64_t{6}),
    lget(int64_t{1}),
    op(int64_t{167}),
    lset(int64_t{7}),
    xa_be_wasm_fill64_loop(ns),
    i32(int64_t{1}),
    gset(xa_be_wasm_g_mvn()),
    lget(int64_t{3})
  );
  return al_list(
    "rt_w1x_fill64",
    al_list(int64_t{126}, int64_t{126}, int64_t{126}, int64_t{126}),
    al_list(int64_t{126}),
    al_if(al_truthy(ns), [&]() { return al_list(int64_t{126}, int64_t{126}, int64_t{127}, int64_t{127}); }, [&]() { return al_list(int64_t{126}, int64_t{126}, int64_t{127}, int64_t{127}, int64_t{123}); }),
    body
  );
}

/// Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
/// with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
[[nodiscard]] AlVal xa_be_wasm_bulk_rt_overrides() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_reserve",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("extra"), al_sym("i64")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{208}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call"), "rt_w1d_strbuf_err", al_sym("sb")),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sb")))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11})
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("n"), al_sym("extra")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("need"), int64_t{268435456}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("extra"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("sb"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("unique"), int64_t{0}),
            sexp(al_sym("<="), al_sym("need"), al_sym("cap")),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), al_sym("sb"), al_sym("n"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("next"), al_sym("i64"), al_sym("cap"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("next"), al_sym("need")),
            sexp(
              al_sym("set!"),
              al_sym("next"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("next"), int64_t{134217728}),
                int64_t{268435456},
                sexp(al_sym("shl"), al_sym("next"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_strbuf_alloc", al_sym("next"), al_sym("n"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{19})
                ),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{19})
                ),
                al_sym("n")
              )
            ),
            sexp(al_sym("ret"), al_sym("out"), al_sym("n"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_copy_long",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("src_i"), al_sym("i64")),
        sexp(al_sym("dst_i"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64")),
        sexp(al_sym("new_n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("dst_i")),
        sexp(al_sym("i64->ptr"), al_sym("src_i")),
        al_sym("count")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sb"))),
        int64_t{3},
        al_sym("new_n")
      ),
      sexp(al_sym("ret"), al_sym("sb"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_to_str_slow",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_str_alloc_any", al_sym("n"))
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
          ),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{19})
          ),
          al_sym("n")
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_str_fill_long",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("src_i"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), int64_t{16})),
        sexp(al_sym("i64->ptr"), al_sym("src_i")),
        al_sym("n")
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_copy_2gen",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg"))),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                ),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("osz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz"))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("os"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69648})
                      ),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1s_sbin_mark",
                        sexp(al_sym("-"), al_sym("obj"), int64_t{16})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("v"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("totb"), int64_t{262144})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("lv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_los_try_promote",
                        al_sym("obj"),
                        al_sym("hdr"),
                        al_sym("tg"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("lv"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("lv"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
                  sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{16}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{8},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{16},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{24},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
                        )
                      ),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), int64_t{8})),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("op"),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("dst"), int64_t{1})
                ),
                sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
              )
            )
          )
        )
      )
    )
  );
}

/// Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
/// Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
// local
[[nodiscard]] AlVal xa_be_wasm_r5_noop_ext_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1r5_wasm_noop_ext",
    sexp(
      sexp(al_sym("flt_v"), al_sym("val")),
      sexp(al_sym("bpp_v"), al_sym("val")),
      sexp(al_sym("dst"), al_sym("val")),
      sexp(al_sym("doff_v"), al_sym("val")),
      sexp(al_sym("raw"), al_sym("val")),
      sexp(al_sym("roff_v"), al_sym("val")),
      sexp(al_sym("prev"), al_sym("val")),
      sexp(al_sym("poff_v"), al_sym("val")),
      sexp(al_sym("rb_v"), al_sym("val")),
      sexp(al_sym("affine"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
        sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
        sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
              int64_t{248}
            ),
            int64_t{248}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("flt_v")),
                sexp(al_sym("val->i64"), al_sym("bpp_v"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("doff_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("roff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("poff_v")),
                    sexp(al_sym("val->i64"), al_sym("rb_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("flt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
            ),
            sexp(
              al_sym("rhdr"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{5}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                  int64_t{248}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("doff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
            ),
            sexp(
              al_sym("poff"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{15}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rhdr"), int64_t{248}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("rw"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{14}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rhdr"), int64_t{248}),
                  sexp(al_sym("!="), al_sym("rhdr"), int64_t{184})
                ),
                sexp(al_sym("tailcall"), "rt_err_type_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{17}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
                  sexp(al_sym("tailcall"), "rt_err_type_val")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("rhdr"), int64_t{248})
                  ),
                  sexp(al_sym("tailcall"), "rt_err_type_val")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("flt"), int64_t{13}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{40})
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{14}),
                sexp(al_sym("=="), al_sym("flt"), int64_t{15})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("dlen"), int64_t{64}),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{16}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("poff"), al_sym("dlen")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("poff")), int64_t{64})
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff")), int64_t{80})
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("in_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("dw"), al_sym("pw")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                      sexp(al_sym("!="), al_sym("dw"), al_sym("rw"))
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                      int64_t{1}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                  al_sym("dst"),
                  sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("dp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("flt"), int64_t{13}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                sexp(al_sym("+"), al_sym("doff"), int64_t{32}),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{14}),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  int64_t{56},
                  sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("flt"), int64_t{15}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      int64_t{56},
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      int64_t{60},
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("flt"), int64_t{16}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("+"), al_sym("poff"), int64_t{48}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("+"), al_sym("poff"), int64_t{56}),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("+"), al_sym("doff"), int64_t{72}),
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
/// Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
[[nodiscard]] AlVal xa_be_wasm_r5_png_overrides() {
  return al_list(
    xa_be_wasm_r5_noop_ext_routine(),
    sexp(
      al_sym("routine"),
      "rt_w1r5_png_unfilter",
      sexp(
        sexp(al_sym("flt_v"), al_sym("val")),
        sexp(al_sym("bpp_v"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("doff_v"), al_sym("val")),
        sexp(al_sym("raw"), al_sym("val")),
        sexp(al_sym("roff_v"), al_sym("val")),
        sexp(al_sym("prev"), al_sym("val")),
        sexp(al_sym("poff_v"), al_sym("val")),
        sexp(al_sym("rb_v"), al_sym("val")),
        sexp(al_sym("affine"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("u>"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3}),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("f0"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("f0"), int64_t{13}),
              sexp(al_sym("<="), al_sym("f0"), int64_t{17})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1r5_wasm_noop_ext",
              al_sym("flt_v"),
              al_sym("bpp_v"),
              al_sym("dst"),
              al_sym("doff_v"),
              al_sym("raw"),
              al_sym("roff_v"),
              al_sym("prev"),
              al_sym("poff_v"),
              al_sym("rb_v"),
              al_sym("affine")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("f0"), int64_t{18}),
              sexp(
                al_sym("tailcall"),
                "rt_w1r5_vp8l_xform_u8_ext",
                al_sym("flt_v"),
                al_sym("bpp_v"),
                al_sym("dst"),
                al_sym("doff_v"),
                al_sym("raw"),
                al_sym("roff_v"),
                al_sym("prev"),
                al_sym("poff_v"),
                al_sym("rb_v"),
                al_sym("affine")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f0"), int64_t{19}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1r5_jpeg_prog_ext",
                  al_sym("flt_v"),
                  al_sym("bpp_v"),
                  al_sym("dst"),
                  al_sym("doff_v"),
                  al_sym("raw"),
                  al_sym("roff_v"),
                  al_sym("prev"),
                  al_sym("poff_v"),
                  al_sym("rb_v"),
                  al_sym("affine")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f0"), int64_t{20}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1r5_vp8_ext",
                    al_sym("flt_v"),
                    al_sym("bpp_v"),
                    al_sym("dst"),
                    al_sym("doff_v"),
                    al_sym("raw"),
                    al_sym("roff_v"),
                    al_sym("prev"),
                    al_sym("poff_v"),
                    al_sym("rb_v"),
                    al_sym("affine")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("f0"), int64_t{9}),
                      sexp(al_sym("<="), al_sym("f0"), int64_t{11})
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1r5_color_ext",
                      al_sym("flt_v"),
                      al_sym("bpp_v"),
                      al_sym("dst"),
                      al_sym("doff_v"),
                      al_sym("raw"),
                      al_sym("roff_v"),
                      al_sym("prev"),
                      al_sym("poff_v"),
                      al_sym("rb_v"),
                      al_sym("affine")
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1r5_media_ext",
                      al_sym("flt_v"),
                      al_sym("bpp_v"),
                      al_sym("dst"),
                      al_sym("doff_v"),
                      al_sym("raw"),
                      al_sym("roff_v"),
                      al_sym("prev"),
                      al_sym("poff_v"),
                      al_sym("rb_v"),
                      al_sym("affine")
                    )
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("raw"))),
          sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("prev")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("pw"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rtg"), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("rtg"), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_err_type_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("flt_v")),
                  sexp(al_sym("val->i64"), al_sym("bpp_v"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("doff_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("roff_v")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("val->i64"), al_sym("poff_v")),
                      sexp(al_sym("val->i64"), al_sym("rb_v"))
                    )
                  )
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("flt"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("flt_v")), int64_t{3})
              ),
              sexp(
                al_sym("bpp"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bpp_v")), int64_t{3})
              ),
              sexp(
                al_sym("doff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
              ),
              sexp(
                al_sym("roff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("roff_v")), int64_t{3})
              ),
              sexp(
                al_sym("poff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("poff_v")), int64_t{3})
              ),
              sexp(
                al_sym("rb"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rb_v")), int64_t{3})
              ),
              sexp(
                al_sym("dlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
              ),
              sexp(
                al_sym("plen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pw")), int64_t{3})
              ),
              sexp(
                al_sym("rlen"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{6}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
                )
              ),
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
              sexp(
                al_sym("bpp_ok"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{3}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{4}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{6}),
                    sexp(al_sym("=="), al_sym("bpp"), int64_t{8})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("uprev"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("flt"), int64_t{2}),
                    sexp(al_sym("<="), al_sym("flt"), int64_t{4})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("flt"), int64_t{6}),
                sexp(al_sym("=="), al_sym("bpp_ok"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
                sexp(al_sym("u>"), al_sym("roff"), al_sym("rlen")),
                sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("rlen"), al_sym("roff"))),
                sexp(al_sym("u>"), al_sym("poff"), al_sym("plen")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("rb"), sexp(al_sym("-"), al_sym("plen"), al_sym("poff")))
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("dst"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rb"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("p_ov"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("uprev"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("dw"), al_sym("pw")),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<"), al_sym("poff"), al_sym("doff")),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("poff")), al_sym("rb"))
                        ),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<="), al_sym("doff"), al_sym("poff")),
                          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("poff"), al_sym("doff")), al_sym("rb"))
                        )
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("r_bwd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("rtg"), int64_t{5}),
                      sexp(al_sym("=="), al_sym("dw"), al_sym("rw")),
                      sexp(al_sym("u<"), al_sym("roff"), al_sym("doff")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("doff"), al_sym("roff")), al_sym("rb"))
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("in_p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                      sexp(al_sym("=="), al_sym("p_ov"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("r_bwd"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("dw"), int64_t{5})),
                        int64_t{1}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("in_p"), int64_t{0}),
                    al_sym("dst"),
                    sexp(al_sym("call"), "rt_w1f_clone_u8v", al_sym("dst"), al_sym("dlen"), al_sym("sb"))
                  )
                ),
                sexp(
                  al_sym("dp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11}),
                    al_sym("doff")
                  )
                ),
                sexp(
                  al_sym("rp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), al_sym("raw")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                        int64_t{14},
                        int64_t{11}
                      )
                    ),
                    al_sym("roff")
                  )
                ),
                sexp(
                  al_sym("pp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{11}),
                    al_sym("poff")
                  )
                ),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("flt"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dp"), al_sym("rp")),
                  sexp(al_sym("set!"), al_sym("done"), al_sym("rb")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("val->i64"), al_sym("out")),
                        sexp(al_sym("val->i64"), al_sym("raw"))
                      ),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("doff"), al_sym("rb")), al_sym("roff")),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("roff"), al_sym("rb")), al_sym("doff"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("dp")),
                        sexp(al_sym("i64->ptr"), al_sym("rp")),
                        al_sym("rb")
                      ),
                      sexp(al_sym("set!"), al_sym("done"), al_sym("rb"))
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("disj"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("rtg"), int64_t{2}),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("val->i64"), al_sym("out")),
                            sexp(al_sym("val->i64"), al_sym("raw"))
                          ),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("doff"), al_sym("rb")), al_sym("roff")),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("roff"), al_sym("rb")), al_sym("doff"))
                        ),
                        int64_t{4096},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("fb"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        al_sym("flt"),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("bpp"), int64_t{4}), al_sym("disj"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1f_media_hw_flags"), int64_t{1}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_r5_png_unfilter_hw",
                            sexp(al_sym("or"), al_sym("fb"), int64_t{256}),
                            al_sym("dp"),
                            al_sym("rp"),
                            al_sym("pp"),
                            al_sym("rb")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("hd"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("done"), al_sym("hd"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("done"), al_sym("rb")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1r5_png_unfilter_sw",
                  al_sym("flt"),
                  al_sym("bpp"),
                  al_sym("dp"),
                  al_sym("rp"),
                  al_sym("pp"),
                  al_sym("rb"),
                  al_sym("done")
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`).
// local
[[nodiscard]] AlVal xa_be_wasm_rf_vt_rank(auto vt) {
  if (vt == int64_t{126}) {
    return int64_t{0};
  } else if (vt == int64_t{127}) {
    return int64_t{1};
  } else if (vt == int64_t{124}) {
    return int64_t{2};
  } else if (vt == int64_t{125}) {
    return int64_t{3};
  } else {
    return int64_t{4};
  }
}

/// Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local.
// local
[[nodiscard]] AlVal xa_be_wasm_rf_count(auto xs, auto cstk, auto ldepth, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("loc"))) {
        const auto v = al_nth(int64_t{2}, x);
        const auto w = ((ldepth > int64_t{0}) ? int64_t{8} : int64_t{1});
        const auto cur = al_get(m, v);
        const auto nv = al_fx_add(al_if(al_is_null(cur), [&]() { return int64_t{0}; }, [&]() { return cur; }), w);
        return xa_be_wasm_rf_count(
          al_tail(xs),
          cstk,
          ldepth,
          al_put(m, v, al_if((nv > int64_t{500000}), [&]() { return int64_t{500000}; }, [&]() { return nv; }))
        );
      } else {
        return xa_be_wasm_rf_count(al_tail(xs), cstk, ldepth, m);
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(x, al_tail(xs), nullptr);
      const auto cstk2 = [&]() -> AlVal {
        if (x == int64_t{3}) {
          return al_cons(true, cstk);
        } else if ((x == int64_t{2}) || (x == int64_t{4}) || (x == int64_t{6})) {
          return al_cons(nullptr, cstk);
        } else if ((x == int64_t{11}) || (x == int64_t{24})) {
          if (al_is_pair(cstk)) {
            return al_tail(cstk);
          } else {
            return nullptr;
          }
        } else {
          return cstk;
        }
      }();
      const auto ld2 = [&]() -> AlVal {
        if (x == int64_t{3}) {
          return al_fx_add(ldepth, int64_t{1});
        } else if (((x == int64_t{11}) || (x == int64_t{24})) && al_is_pair(cstk) && al_truthy(al_head(cstk))) {
          return al_fx_sub(ldepth, int64_t{1});
        } else {
          return ldepth;
        }
      }();
      return xa_be_wasm_rf_count(al_head(cp), cstk2, ld2, m);
    }
  }
}

/// Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency.
// local
[[nodiscard]] AlVal xa_be_wasm_rf_ents(auto ls, auto i, auto cnt, auto acc) {
  if (al_is_null(ls)) {
    return al_reverse(acc);
  } else {
    const auto w = al_get(cnt, i);
    return xa_be_wasm_rf_ents(
      al_tail(ls),
      al_fx_add(i, int64_t{1}),
      cnt,
      al_if(al_is_null(w), [&]() { return acc; }, [&]() { return al_cons(al_list(al_fx_sub(int64_t{0}, w), i, al_head(ls)), acc); })
    );
  }
}

/// Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering.
// local
[[nodiscard]] AlVal xa_be_wasm_rf_bytype(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto nw = al_nth(int64_t{0}, e);
    const auto idx = al_nth(int64_t{1}, e);
    const auto vt = al_nth(int64_t{2}, e);
    const auto k = al_fx_add(al_fx_mul(al_fx_add(al_fx_mul(xa_be_wasm_rf_vt_rank(vt), int64_t{1000000}), nw), int64_t{65536}), idx);
    return xa_be_wasm_rf_bytype(al_tail(es), al_cons(al_cons(k, e), acc));
  }
}

/// Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
/// descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
[[nodiscard]] AlVal xa_be_wasm_relocal_freq(auto rev, auto np, auto locals) {
  const auto cnt = xa_be_wasm_rf_count(al_reverse(rev), nullptr, int64_t{0}, AlMap{});
  const auto es = xa_air_ra_sort_car(xa_be_wasm_rf_ents(locals, np, cnt, nullptr));
  const auto sp = xa_obj_wasm_pp_split(es, al_fx_sub(int64_t{128}, np), nullptr);
  const auto hot = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(al_head(sp), nullptr));
  const auto cold = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(al_tail(sp), nullptr));
  const auto a1 = xa_obj_wasm_pp_lassign(hot, np, nullptr, AlMap{});
  const auto a2 = xa_obj_wasm_pp_lassign(
    cold,
    al_fx_add(np, xa_obj_wasm_len(hot)),
    al_head(a1),
    al_tail(a1)
  );
  return al_cons(al_reverse(al_head(a2)), al_tail(a2));
}

/// Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist).
// local
[[nodiscard]] AlVal xa_be_wasm_hs_tok(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_hs_tok(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  } else {
    const auto op = al_head(xs);
    if ((op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{24}) ||
      (op == int64_t{25})) {
      return nullptr;
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_list(op));
      return xa_be_wasm_hs_tok(al_head(cp), al_cons(al_reverse(al_tail(cp)), acc));
    }
  }
}

/// True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`).
// local
[[nodiscard]] AlVal xa_be_wasm_hs_push_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        (!al_is_pair(al_head(ins))),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto op = al_head(ins);
            return ((op == int64_t{32}) || (op == int64_t{35}) || ((op >= int64_t{65}) && (op <= int64_t{68})));
          }();
        }
      );
    }
  );
}

/// True when instruction `ins` is `local.set D` (`33 ...`).
// local
[[nodiscard]] AlVal xa_be_wasm_hs_set_p(auto ins) {
  return (al_is_pair(ins) && (!al_is_pair(al_head(ins))) && (al_head(ins) == int64_t{33}));
}

/// True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`).
// local
[[nodiscard]] AlVal xa_be_wasm_hs_uncond_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        (!al_is_pair(al_head(ins))),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto op = al_head(ins);
            return ((op == int64_t{0}) ||
              (op == int64_t{12}) ||
              (op == int64_t{14}) ||
              (op == int64_t{15}) ||
              (op == int64_t{18}) ||
              (op == int64_t{19}));
          }();
        }
      );
    }
  );
}

/// True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_all_eq_p(auto iv, auto ends, auto start, auto k, auto p_ref, auto s_ref, auto touched) {
  if (al_is_null(ends)) {
    return true;
  } else {
    const auto e = al_fx_sub(al_head(ends), al_fx_mul(int64_t{2}, k));
    const auto p = al_fx_sub(e, int64_t{1});
    if ((p > start) &&
      al_is_null(al_get(touched, e)) &&
      al_is_null(al_get(touched, p)) &&
      al_equal(al_vec_ref(iv, e), s_ref) &&
      al_equal(al_vec_ref(iv, p), p_ref)) {
      return xa_be_wasm_hs_all_eq_p(iv, al_tail(ends), start, k, p_ref, s_ref, touched);
    } else {
      return nullptr;
    }
  }
}

/// Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_match_suf(auto iv, auto ends, auto start, auto k, auto touched, auto acc) {
  const auto e0 = al_fx_sub(al_head(ends), al_fx_mul(int64_t{2}, k));
  const auto p0 = al_fx_sub(e0, int64_t{1});
  if (!((p0 > start) && al_is_null(al_get(touched, e0)) && al_is_null(al_get(touched, p0)))) {
    return al_cons(k, acc);
  } else {
    const auto s_ref = al_vec_ref(iv, e0);
    const auto p_ref = al_vec_ref(iv, p0);
    if (al_truthy(xa_be_wasm_hs_set_p(s_ref)) &&
      al_truthy(xa_be_wasm_hs_push_p(p_ref)) &&
      al_truthy(xa_be_wasm_hs_all_eq_p(iv, al_tail(ends), start, k, p_ref, s_ref, touched))) {
      return xa_be_wasm_hs_match_suf(
        iv,
        ends,
        start,
        al_fx_add(k, int64_t{1}),
        touched,
        al_cons(p_ref, al_cons(s_ref, acc))
      );
    } else {
      return al_cons(k, acc);
    }
  }
}

/// Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_mark_one(auto e, auto rem, auto del_m, auto touched) {
  if (rem <= int64_t{0}) {
    return al_cons(del_m, touched);
  } else {
    return xa_be_wasm_hs_mark_one(
      al_fx_sub(e, int64_t{1}),
      al_fx_sub(rem, int64_t{1}),
      al_put(del_m, e, true),
      al_put(touched, e, true)
    );
  }
}

/// Mark all `m` hoisted copy units across every exit index in `ends`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_mark_ends(auto ends, auto nins, auto del_m, auto touched) {
  if (al_is_null(ends)) {
    return al_cons(del_m, touched);
  } else {
    const auto r = xa_be_wasm_hs_mark_one(al_head(ends), nins, del_m, touched);
    return xa_be_wasm_hs_mark_ends(al_tail(ends), nins, al_head(r), al_tail(r));
  }
}

/// Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_stk_mark(auto stk, auto d, auto pos, auto is_br, auto prev) {
  if (al_is_null(stk)) {
    return xa_rev_prepend(prev, stk);
  } else if (d == int64_t{0}) {
    const auto f = al_head(stk);
    const auto f2 = [&]() -> AlVal {
      if (al_truthy(is_br)) {
        return al_list(
          al_nth(int64_t{0}, f),
          al_nth(int64_t{1}, f),
          al_nth(int64_t{2}, f),
          al_cons(pos, al_nth(int64_t{3}, f)),
          al_nth(int64_t{4}, f),
          al_nth(int64_t{5}, f)
        );
      } else {
        return al_list(
          al_nth(int64_t{0}, f),
          al_nth(int64_t{1}, f),
          al_nth(int64_t{2}, f),
          al_nth(int64_t{3}, f),
          true,
          al_nth(int64_t{5}, f)
        );
      }
    }();
    return xa_rev_prepend(prev, al_cons(f2, al_tail(stk)));
  } else {
    return xa_be_wasm_hs_stk_mark(
      al_tail(stk),
      al_fx_sub(d, int64_t{1}),
      pos,
      is_br,
      al_cons(al_head(stk), prev)
    );
  }
}

/// Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_mark_brt(auto bs, auto rem, auto stk) {
  if (rem <= int64_t{0}) {
    return stk;
  } else {
    const auto r = xa_obj_wasm_pp_uleb(bs, int64_t{0}, int64_t{1});
    return xa_be_wasm_hs_mark_brt(
      al_tail(r),
      al_fx_sub(rem, int64_t{1}),
      xa_be_wasm_hs_stk_mark(stk, al_head(r), int64_t{0}, nullptr, nullptr)
    );
  }
}

/// Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_br_prevs(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_be_wasm_hs_br_prevs(al_tail(bs), al_cons(al_fx_sub(al_head(bs), int64_t{1}), acc));
  }
}

/// Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_try_end(auto iv, auto fr, auto end_idx, auto del_m, auto ins_m, auto touched) {
  const auto kind = al_nth(int64_t{0}, fr);
  const auto bt = al_nth(int64_t{1}, fr);
  const auto st = al_nth(int64_t{2}, fr);
  const auto brs = al_nth(int64_t{3}, fr);
  const auto bad = al_nth(int64_t{4}, fr);
  const auto el = al_nth(int64_t{5}, fr);
  const auto ends = [&]() -> AlVal {
    if (al_truthy(bad) || (!(al_is_null(al_get(touched, end_idx)))) || (!(bt == int64_t{64}))) {
      return nullptr;
    } else if ((kind == int64_t{2}) && al_is_pair(brs)) {
      const auto ft_ok = ((al_fx_sub(end_idx, int64_t{1}) > st) &&
        (!(al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_fx_sub(end_idx, int64_t{1})))))));
      return xa_be_wasm_hs_br_prevs(
        brs,
        al_if(al_truthy(ft_ok), [&]() { return al_list(al_fx_sub(end_idx, int64_t{1})); }, [&]() { return nullptr; })
      );
    } else if ((kind == int64_t{4}) &&
      al_is_null(brs) &&
      (el > st) &&
      (al_fx_sub(el, int64_t{1}) > st) &&
      (al_fx_sub(end_idx, int64_t{1}) > el) &&
      (!(al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_fx_sub(el, int64_t{1})))))) &&
      (!(al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_fx_sub(end_idx, int64_t{1}))))))) {
      return al_list(al_fx_sub(el, int64_t{1}), al_fx_sub(end_idx, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ends) || al_is_null(al_tail(ends))) {
    return al_list(del_m, ins_m, touched, nullptr);
  } else {
    const auto m = xa_be_wasm_hs_match_suf(iv, ends, st, int64_t{0}, touched, nullptr);
    const auto cnt = al_head(m);
    if (cnt <= int64_t{0}) {
      return al_list(del_m, ins_m, touched, nullptr);
    } else {
      const auto mk = xa_be_wasm_hs_mark_ends(
        ends,
        al_fx_mul(int64_t{2}, cnt),
        del_m,
        al_put(touched, end_idx, true)
      );
      return al_list(al_head(mk), al_put(ins_m, end_idx, al_tail(m)), al_tail(mk), true);
    }
  }
}

/// Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_scan(auto iv, auto i, auto n, auto stk, auto del_m, auto ins_m, auto touched, auto chg) {
  if (i >= n) {
    return al_list(del_m, ins_m, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_if(al_is_pair(al_head(ins)), [&]() { return int64_t{-1}; }, [&]() { return al_head(ins); });
    if ((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{4})) {
      const auto bt = al_if(al_is_pair(al_tail(ins)), [&]() { return al_head(al_tail(ins)); }, [&]() { return int64_t{0}; });
      return xa_be_wasm_hs_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_list(op, bt, i, nullptr, nullptr, int64_t{-1}), stk),
        del_m,
        ins_m,
        touched,
        chg
      );
    } else if ((op == int64_t{5}) && al_is_pair(stk)) {
      const auto f = al_head(stk);
      const auto f2 = al_list(
        al_nth(int64_t{0}, f),
        al_nth(int64_t{1}, f),
        al_nth(int64_t{2}, f),
        al_nth(int64_t{3}, f),
        al_nth(int64_t{4}, f),
        i
      );
      return xa_be_wasm_hs_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(f2, al_tail(stk)),
        del_m,
        ins_m,
        touched,
        chg
      );
    } else if (op == int64_t{12}) {
      const auto d = al_head(xa_obj_wasm_pp_uleb(al_tail(ins), int64_t{0}, int64_t{1}));
      return xa_be_wasm_hs_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        xa_be_wasm_hs_stk_mark(stk, d, i, true, nullptr),
        del_m,
        ins_m,
        touched,
        chg
      );
    } else if (op == int64_t{13}) {
      const auto d = al_head(xa_obj_wasm_pp_uleb(al_tail(ins), int64_t{0}, int64_t{1}));
      return xa_be_wasm_hs_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        xa_be_wasm_hs_stk_mark(stk, d, i, nullptr, nullptr),
        del_m,
        ins_m,
        touched,
        chg
      );
    } else if (op == int64_t{14}) {
      const auto rn = xa_obj_wasm_pp_uleb(al_tail(ins), int64_t{0}, int64_t{1});
      const auto stk2 = xa_be_wasm_hs_mark_brt(al_tail(rn), al_fx_add(al_head(rn), int64_t{1}), stk);
      return xa_be_wasm_hs_scan(iv, al_fx_add(i, int64_t{1}), n, stk2, del_m, ins_m, touched, chg);
    } else if ((op == int64_t{11}) && al_is_pair(stk)) {
      const auto r = xa_be_wasm_hs_try_end(iv, al_head(stk), i, del_m, ins_m, touched);
      return xa_be_wasm_hs_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_tail(stk),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
      );
    } else {
      return xa_be_wasm_hs_scan(iv, al_fx_add(i, int64_t{1}), n, stk, del_m, ins_m, touched, chg);
    }
  }
}

/// Flatten a list of single-instruction token lists onto reversed accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_emit_list(auto insns, auto acc) {
  if (al_is_null(insns)) {
    return acc;
  } else {
    return xa_be_wasm_hs_emit_list(al_tail(insns), xa_rev_prepend(al_head(insns), acc));
  }
}

/// Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions.
// local
[[nodiscard]] AlVal xa_be_wasm_hs_rebuild(auto iv, auto i, auto n, auto del_m, auto ins_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto a1 = al_if((!(al_is_null(al_get(del_m, i)))), [&]() { return acc; }, [&]() { return xa_rev_prepend(al_vec_ref(iv, i), acc); });
    const auto ex = al_get(ins_m, i);
    const auto a2 = al_if(al_is_null(ex), [&]() { return a1; }, [&]() { return xa_be_wasm_hs_emit_list(ex, a1); });
    return xa_be_wasm_hs_rebuild(iv, al_fx_add(i, int64_t{1}), n, del_m, ins_m, a2);
  }
}

/// Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting.
// local
[[nodiscard]] AlVal xa_be_wasm_hoist_blk_suf_fix(auto xs, auto fuel) {
  if (fuel <= int64_t{0}) {
    return xs;
  } else {
    const auto toks = xa_be_wasm_hs_tok(xs, nullptr);
    if (al_is_null(toks)) {
      return xs;
    } else {
      const auto iv = xa_air_list_to_vec(toks);
      const auto n = al_len(iv);
      const auto sc = xa_be_wasm_hs_scan(iv, int64_t{0}, n, nullptr, AlMap{}, AlMap{}, AlMap{}, nullptr);
      if (!(al_truthy(al_nth(int64_t{2}, sc)))) {
        return xs;
      } else {
        return xa_be_wasm_hoist_blk_suf_fix(
          xa_be_wasm_hs_rebuild(
            iv,
            int64_t{0},
            n,
            al_nth(int64_t{0}, sc),
            al_nth(int64_t{1}, sc),
            nullptr
          ),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames.
[[nodiscard]] AlVal xa_be_wasm_hoist_blk_suf(auto xs) {
  return xa_be_wasm_hoist_blk_suf_fix(xs, int64_t{2});
}

/// Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`.
[[nodiscard]] AlVal xa_be_wasm_rslot2_body(auto a, auto b) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, a)),
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, b))
    )
  );
}

/// Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`.
[[nodiscard]] AlVal xa_be_wasm_rslot3_body(auto a, auto b, auto c) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, a)),
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, b)),
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, c))
    )
  );
}

/// Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`.
[[nodiscard]] AlVal xa_be_wasm_wslot2_body(auto a, auto b) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{0}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, a)),
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{1}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, b))
    )
  );
}

/// Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`.
[[nodiscard]] AlVal xa_be_wasm_wslot3_body(auto a, auto b, auto c) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{0}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, a)),
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{1}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, b)),
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{2}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, c))
    )
  );
}

/// Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active.
[[nodiscard]] AlVal xa_be_wasm_stub_peep_map_ext(auto mc, auto m) {
  if (!(al_truthy(xa_be_wasm_o(mc, "compact")))) {
    return m;
  } else {
    const auto r0 = xa_be_wasm_fn_info("__wasm_r0", mc);
    const auto r1 = xa_be_wasm_fn_info("__wasm_r1", mc);
    const auto r2 = xa_be_wasm_fn_info("__wasm_r2", mc);
    const auto r3 = xa_be_wasm_fn_info("__wasm_r3", mc);
    const auto w0 = xa_be_wasm_fn_info("__wasm_w0", mc);
    const auto w1 = xa_be_wasm_fn_info("__wasm_w1", mc);
    const auto w2 = xa_be_wasm_fn_info("__wasm_w2", mc);
    const auto w3 = xa_be_wasm_fn_info("__wasm_w3", mc);
    const auto r01 = xa_be_wasm_fn_info("__wasm_r01", mc);
    const auto r012 = xa_be_wasm_fn_info("__wasm_r012", mc);
    const auto r23 = xa_be_wasm_fn_info("__wasm_r23", mc);
    const auto w01 = xa_be_wasm_fn_info("__wasm_w01", mc);
    const auto w012 = xa_be_wasm_fn_info("__wasm_w012", mc);
    const auto w23 = xa_be_wasm_fn_info("__wasm_w23", mc);
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(r0) && al_truthy(r1) && al_truthy(r01)) {
        return al_put(m, al_nth(int64_t{0}, r0), al_list(
          al_sym("rpair"),
          al_nth(int64_t{0}, r1),
          al_nth(int64_t{0}, r01),
          al_if(al_truthy(r2), [&]() { return al_nth(int64_t{0}, r2); }, [&]() { return int64_t{-1}; }),
          al_if(al_truthy(r012), [&]() { return al_nth(int64_t{0}, r012); }, [&]() { return int64_t{-1}; })
        ));
      } else {
        return m;
      }
    }();
    const auto m2 = [&]() -> AlVal {
      if (al_truthy(r2) && al_truthy(r3) && al_truthy(r23)) {
        return al_put(m1, al_nth(int64_t{0}, r2), al_list(
          al_sym("rpair"),
          al_nth(int64_t{0}, r3),
          al_nth(int64_t{0}, r23),
          int64_t{-1},
          int64_t{-1}
        ));
      } else {
        return m1;
      }
    }();
    const auto m3 = [&]() -> AlVal {
      if (al_truthy(w0) && al_truthy(w1) && al_truthy(w01)) {
        return al_put(m2, al_nth(int64_t{0}, w0), al_list(
          al_sym("wpair"),
          al_nth(int64_t{0}, w1),
          al_nth(int64_t{0}, w01),
          al_if(al_truthy(w2), [&]() { return al_nth(int64_t{0}, w2); }, [&]() { return int64_t{-1}; }),
          al_if(al_truthy(w012), [&]() { return al_nth(int64_t{0}, w012); }, [&]() { return int64_t{-1}; })
        ));
      } else {
        return m2;
      }
    }();
    const auto m4 = [&]() -> AlVal {
      if (al_truthy(w2) && al_truthy(w3) && al_truthy(w23)) {
        return al_put(m3, al_nth(int64_t{0}, w2), al_list(
          al_sym("wpair"),
          al_nth(int64_t{0}, w3),
          al_nth(int64_t{0}, w23),
          int64_t{-1},
          int64_t{-1}
        ));
      } else {
        return m3;
      }
    }();
    const auto m5 = al_if(al_truthy(r01), [&]() { return al_put(m4, al_sym("r01"), al_nth(int64_t{0}, r01)); }, [&]() { return m4; });
    const auto m6 = al_if(al_truthy(r012), [&]() { return al_put(m5, al_sym("r012"), al_nth(int64_t{0}, r012)); }, [&]() { return m5; });
    const auto m7 = al_if(al_truthy(r23), [&]() { return al_put(m6, al_sym("r23"), al_nth(int64_t{0}, r23)); }, [&]() { return m6; });
    const auto m8 = al_if(al_truthy(w01), [&]() { return al_put(m7, al_sym("w01"), al_nth(int64_t{0}, w01)); }, [&]() { return m7; });
    const auto m9 = al_if(al_truthy(w012), [&]() { return al_put(m8, al_sym("w012"), al_nth(int64_t{0}, w012)); }, [&]() { return m8; });
    if (al_truthy(w23)) {
      return al_put(m9, al_sym("w23"), al_nth(int64_t{0}, w23));
    } else {
      return m9;
    }
  }
}

/// Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_match_lset(auto xs, auto d0) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(xs, d0);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{33})) {
    const auto u = xa_obj_wasm_pp_uleb(al_tail(r), int64_t{0}, int64_t{1});
    return al_list(al_head(u), al_tail(u), al_tail(sk));
  } else {
    return nullptr;
  }
}

/// Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_match_call_fi(auto xs, auto target, auto d0) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(xs, d0);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{16})) {
    const auto u = xa_obj_wasm_pp_uleb(al_tail(r), int64_t{0}, int64_t{1});
    if (al_head(u) == target) {
      return al_cons(al_tail(u), al_tail(sk));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals).
[[nodiscard]] AlVal xa_be_wasm_peep_rslot_pair(auto ent, auto rest, auto acc) {
  const auto ma = xa_be_wasm_match_lset(rest, nullptr);
  if (al_is_null(ma)) {
    return nullptr;
  } else {
    const auto la = al_nth(int64_t{0}, ma);
    const auto mc1 = xa_be_wasm_match_call_fi(
      al_nth(int64_t{1}, ma),
      al_nth(int64_t{1}, ent),
      al_nth(int64_t{2}, ma)
    );
    if (al_is_null(mc1)) {
      return nullptr;
    } else {
      const auto mb = xa_be_wasm_match_lset(al_head(mc1), al_tail(mc1));
      if (al_is_null(mb) || (al_nth(int64_t{0}, mb) == la)) {
        return nullptr;
      } else {
        const auto lb = al_nth(int64_t{0}, mb);
        const auto f2 = al_nth(int64_t{3}, ent);
        const auto f012 = al_nth(int64_t{4}, ent);
        const auto mc2 = al_if(((f2 >= int64_t{0}) && (f012 >= int64_t{0})), [&]() { return xa_be_wasm_match_call_fi(al_nth(int64_t{1}, mb), f2, al_nth(int64_t{2}, mb)); }, [&]() { return nullptr; });
        const auto mc3 = al_if(al_is_null(mc2), [&]() { return nullptr; }, [&]() { return xa_be_wasm_match_lset(al_head(mc2), al_tail(mc2)); });
        if ((!al_is_null(mc3)) &&
          (!(al_nth(int64_t{0}, mc3) == la)) &&
          (!(al_nth(int64_t{0}, mc3) == lb))) {
          const auto lc = al_nth(int64_t{0}, mc3);
          const auto a1 = [&]() -> AlVal {
            [[maybe_unused]] const auto _x_th_1 = acc;
            [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_call(f012, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_pp_revcat(al_reverse(al_nth(int64_t{2}, mc3)), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_set(lc, _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_set(lb, _x_th_4);
            return xa_obj_wasm_local_set(la, _x_th_5);
          }();
          return al_cons(al_nth(int64_t{1}, mc3), a1);
        } else {
          const auto a1 = [&]() -> AlVal {
            [[maybe_unused]] const auto _x_th_1 = acc;
            [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_call(al_nth(int64_t{2}, ent), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_pp_revcat(al_reverse(al_nth(int64_t{2}, mb)), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_set(lb, _x_th_3);
            return xa_obj_wasm_local_set(la, _x_th_4);
          }();
          return al_cons(al_nth(int64_t{1}, mb), a1);
        }
      }
    }
  }
}

/// Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`.
[[nodiscard]] AlVal xa_be_wasm_peep_wslot_pair(auto ent, auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, nullptr);
  const auto r = al_head(sk);
  if (!(al_is_pair(r) &&
    (!al_is_pair(al_head(r))) &&
    ((al_head(r) == int64_t{32}) || (al_head(r) == int64_t{66}) || (al_head(r) == int64_t{35})))) {
    return nullptr;
  } else {
    const auto op = al_head(r);
    const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(r), al_list(op));
    const auto mc1 = xa_be_wasm_match_call_fi(al_head(cp), al_nth(int64_t{1}, ent), al_tail(sk));
    if (al_is_null(mc1)) {
      return nullptr;
    } else {
      const auto f2 = al_nth(int64_t{3}, ent);
      const auto f012 = al_nth(int64_t{4}, ent);
      const auto sk2 = al_if(((f2 >= int64_t{0}) && (f012 >= int64_t{0})), [&]() { return xa_obj_wasm_pp_skip_dbg(al_head(mc1), al_tail(mc1)); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_null(sk2), [&]() { return nullptr; }, [&]() { return al_head(sk2); });
      const auto cp2 = [&]() -> AlVal {
        if (al_is_pair(r2) &&
          (!al_is_pair(al_head(r2))) &&
          ((al_head(r2) == int64_t{32}) ||
            (al_head(r2) == int64_t{66}) ||
            (al_head(r2) == int64_t{35}))) {
          return xa_obj_wasm_pp_copy_imm(al_head(r2), al_tail(r2), al_list(al_head(r2)));
        } else {
          return nullptr;
        }
      }();
      const auto mc2 = al_if(al_is_null(cp2), [&]() { return nullptr; }, [&]() { return xa_be_wasm_match_call_fi(al_head(cp2), f2, al_tail(sk2)); });
      if (!al_is_null(mc2)) {
        const auto a1 = xa_obj_wasm_pp_revcat(al_reverse(al_tail(mc2)), acc);
        const auto a2 = xa_obj_wasm_pp_revcat(al_reverse(al_tail(cp)), a1);
        const auto a3 = xa_obj_wasm_pp_revcat(al_reverse(al_tail(cp2)), a2);
        return al_cons(al_head(mc2), xa_obj_wasm_call(f012, a3));
      } else {
        const auto a1 = xa_obj_wasm_pp_revcat(al_reverse(al_tail(mc1)), acc);
        const auto a2 = xa_obj_wasm_pp_revcat(al_reverse(al_tail(cp)), a1);
        return al_cons(al_head(mc1), xa_obj_wasm_call(al_nth(int64_t{2}, ent), a2));
      }
    }
  }
}

/// Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
/// Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
[[nodiscard]] AlVal xa_be_wasm_peep_wrap_ext(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{172})) {
    const auto r2 = al_tail(r);
    const auto nx = al_if((al_is_pair(r2) && (!al_is_pair(al_head(r2)))), [&]() { return al_head(r2); }, [&]() { return int64_t{-1}; });
    const auto defer = ((nx == int64_t{167}) ||
      (nx == int64_t{80}) ||
      ((nx == int64_t{66}) &&
        al_is_pair(al_tail(r2)) &&
        (!al_is_pair(al_head(al_tail(r2)))) &&
        (al_head(al_tail(r2)) == int64_t{0})));
    if (al_truthy(defer)) {
      return nullptr;
    } else {
      return al_list(r2, nullptr, al_cons(int64_t{196}, al_tail(sk)));
    }
  } else {
    return nullptr;
  }
}

/// True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1).
// local
[[nodiscard]] AlVal xa_be_wasm_cstk_void_p(auto cstk, auto d) {
  if (al_is_null(cstk)) {
    return nullptr;
  } else if (d == int64_t{0}) {
    return ((al_head(cstk) == int64_t{0}) || (al_head(cstk) == int64_t{1}));
  } else {
    return xa_be_wasm_cstk_void_p(al_tail(cstk), al_fx_sub(d, int64_t{1}));
  }
}

/// Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
/// and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
[[nodiscard]] AlVal xa_be_wasm_pcp_eqz(auto rest, auto cstk, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(rest, nullptr);
  if (al_is_null(nx1) || al_is_pair(al_head(al_head(nx1)))) {
    return nullptr;
  } else {
    const auto op1 = al_head(al_head(nx1));
    const auto r1 = al_tail(al_head(nx1));
    const auto d1 = al_tail(nx1);
    if ((op1 == int64_t{4}) && al_is_pair(r1) && (!al_is_pair(al_head(r1)))) {
      const auto sp = xa_be_wasm_peep_split_if(al_tail(r1), int64_t{0}, nullptr, nullptr, nullptr);
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        const auto reord = xa_append_fast(
          al_nth(int64_t{1}, sp),
          al_cons(int64_t{5}, xa_append_fast(al_nth(int64_t{0}, sp), al_cons(int64_t{11}, al_nth(int64_t{2}, sp))))
        );
        return al_cons(al_cons(int64_t{4}, al_cons(al_head(r1), reord)), xa_be_wasm_pcp_emit_dbg(al_reverse(d1), acc));
      }
    } else if (op1 == int64_t{13}) {
      const auto u1 = xa_obj_wasm_pp_uleb(r1, int64_t{0}, int64_t{1});
      const auto l1 = al_head(u1);
      const auto nx2 = xa_be_wasm_pcp_next(al_tail(u1), d1);
      if ((!al_is_null(nx2)) &&
        (!al_is_pair(al_head(al_head(nx2)))) &&
        (al_head(al_head(nx2)) == int64_t{12})) {
        const auto u2 = xa_obj_wasm_pp_uleb(al_tail(al_head(nx2)), int64_t{0}, int64_t{1});
        const auto l2 = al_head(u2);
        if (al_truthy(xa_be_wasm_cstk_void_p(cstk, l1)) && al_truthy(xa_be_wasm_cstk_void_p(cstk, l2))) {
          const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), acc);
          return al_cons(al_tail(u2), xa_obj_wasm_br(l1, xa_obj_wasm_br_if(l2, a1)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (op1 == int64_t{69}) {
      const auto nx2 = xa_be_wasm_pcp_next(r1, d1);
      if ((!al_is_null(nx2)) &&
        (!al_is_pair(al_head(al_head(nx2)))) &&
        ((al_head(al_head(nx2)) == int64_t{13}) || (al_head(al_head(nx2)) == int64_t{4}))) {
        return al_cons(al_head(nx2), xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), acc));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`.
[[nodiscard]] AlVal xa_be_wasm_pcp_sink2(auto p_rev, auto after, auto np, auto gcnt, auto stub_m, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(after, nullptr);
  if (!((!al_is_null(nx1)) &&
    al_is_pair(al_head(al_head(nx1))) &&
    al_eq(al_head(al_head(al_head(nx1))), al_sym("loc")) &&
    (al_nth(int64_t{1}, al_head(al_head(nx1))) == int64_t{33}))) {
    return nullptr;
  } else {
    const auto x = al_nth(int64_t{2}, al_head(al_head(nx1)));
    if (!((x >= np) && al_equal(al_get(gcnt, x), int64_t{1}))) {
      return nullptr;
    } else {
      const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
      if (al_is_null(nx2)) {
        return nullptr;
      } else {
        const auto py = xa_be_wasm_pcp_push(al_head(nx2), x, stub_m);
        if (al_is_null(py)) {
          return nullptr;
        } else {
          const auto nx3 = xa_be_wasm_pcp_next(al_head(py), nullptr);
          if (al_is_null(nx3)) {
            return nullptr;
          } else {
            const auto pz = xa_be_wasm_pcp_push(al_head(nx3), x, stub_m);
            if (al_is_null(pz)) {
              return nullptr;
            } else {
              const auto nx4 = xa_be_wasm_pcp_next(al_head(pz), nullptr);
              if ((!al_is_null(nx4)) &&
                al_is_pair(al_head(al_head(nx4))) &&
                al_eq(al_head(al_head(al_head(nx4))), al_sym("loc")) &&
                (al_nth(int64_t{1}, al_head(al_head(nx4))) == int64_t{32}) &&
                (al_nth(int64_t{2}, al_head(al_head(nx4))) == x)) {
                const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx1)), acc);
                const auto a2 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), a1);
                const auto a3 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(py)), a2);
                const auto a4 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx3)), a3);
                const auto a5 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(pz)), a4);
                const auto a6 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx4)), a5);
                return al_cons(al_tail(al_head(nx4)), xa_be_wasm_pcp_emit_dbg(al_reverse(p_rev), a6));
              } else {
                return nullptr;
              }
            }
          }
        }
      }
    }
  }
}

/// True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`).
[[nodiscard]] AlVal xa_be_wasm_br_prefer_inv_p(auto cond_op, auto fx) {
  if (!(al_eq(xa_air_v_op_tag(cond_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx);
    if (al_is_null(tr)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(tr));
      const auto as = xa_air_inst_args(tr);
      return (al_equal(op, "l.not") ||
        (al_equal(op, "l.ne") &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          ((al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
              (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) == int64_t{0})) ||
            (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
              (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) == int64_t{0})))));
    }
  }
}

/// Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil.
[[nodiscard]] AlVal xa_be_wasm_emit_br_select(auto c0, auto bt, auto bf, auto bi, auto fx, auto mc, auto acc) {
  const auto ti = xa_be_wasm_edge_idx(bt, fx);
  const auto fi = xa_be_wasm_edge_idx(bf, fx);
  if (!(ti == fi)) {
    return nullptr;
  } else {
    const auto ps = al_get(al_get(fx, "bparams"), ti);
    const auto ta = xa_air_v_op_arg2(bt);
    const auto fa = xa_air_v_op_arg2(bf);
    if (!(al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      al_is_pair(ta) &&
      al_is_null(al_tail(ta)) &&
      al_is_pair(fa) &&
      al_is_null(al_tail(fa)))) {
      return nullptr;
    } else {
      const auto p = al_head(ps);
      const auto sk = xa_be_wasm_slot_of(p, fx);
      const auto vt = al_if(al_is_null(sk), [&]() { return xa_be_wasm_lvt(p, fx); }, [&]() { return int64_t{126}; });
      if (vt == int64_t{123}) {
        return nullptr;
      } else {
        const auto inv = xa_be_wasm_br_prefer_inv_p(c0, fx);
        const auto v1 = al_if(al_truthy(inv), [&]() { return al_head(fa); }, [&]() { return al_head(ta); });
        const auto v2 = al_if(al_truthy(inv), [&]() { return al_head(ta); }, [&]() { return al_head(fa); });
        const auto a0 = xa_be_wasm_slot_pre(sk, fx, acc);
        const auto r1 = xa_be_wasm_op(v1, vt, nullptr, fx, mc, a0);
        const auto r2 = xa_be_wasm_op(v2, vt, nullptr, fx, al_tail(r1), al_head(r1));
        const auto r3 = xa_be_wasm_push_br_cond(c0, inv, fx, al_tail(r2), al_head(r2));
        const auto a1 = xa_be_wasm_set_pre(p, sk, vt, fx, al_cons(int64_t{27}, al_head(r3)));
        return al_cons([&]() -> AlVal {
          if (ti == al_fx_add(bi, int64_t{1})) {
            return a1;
          } else if (ti > bi) {
            return xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, ti, int64_t{0}, fx), a1);
          } else {
            return xa_be_wasm_back_edge(bi, ti, int64_t{0}, fx, a1);
          }
        }(), al_tail(r3));
      }
    }
  }
}

/// True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`.
// local
[[nodiscard]] AlVal xa_be_wasm_inlif2_arm_p(auto blks1, auto bidx1, auto preds1, auto lend, auto ends, auto bi, auto arm, auto join) {
  const auto b = xa_air_v_blk_at(blks1, arm);
  const auto tm = xa_air_blk_term(b);
  return (al_equal(al_get(preds1, arm), al_list(bi)) &&
    al_is_null(xa_air_blk_params(b)) &&
    al_is_null(al_get(lend, arm)) &&
    al_is_null(al_get(ends, arm)) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    (al_get(bidx1, xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))) == join));
}

/// Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil.
[[nodiscard]] AlVal xa_be_wasm_scfg_inlif2_try(auto blks1, auto bidx1, auto preds1, auto lend, auto ends, auto bi, auto nr) {
  if (al_fx_add(bi, int64_t{3}) >= nr) {
    return nullptr;
  } else {
    const auto b1 = al_fx_add(bi, int64_t{1});
    const auto b2 = al_fx_add(bi, int64_t{2});
    const auto join = al_fx_add(bi, int64_t{3});
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi));
    if (!((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_is_null(al_get(ends, bi)) &&
      al_is_null(al_get(lend, join)) &&
      al_truthy(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b1, join)) &&
      al_truthy(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b2, join)))) {
      return nullptr;
    } else {
      const auto args = xa_air_term_args(tm);
      const auto bt = al_nth(int64_t{1}, args);
      const auto bf = al_nth(int64_t{2}, args);
      const auto ti = al_get(bidx1, xa_air_v_op_arg1(bt));
      const auto fi = al_get(bidx1, xa_air_v_op_arg1(bf));
      if ((ti == b1) &&
        (fi == b2) &&
        al_is_null(xa_air_v_op_arg2(bt)) &&
        al_is_null(xa_air_v_op_arg2(bf))) {
        return al_list(b1, join, b2, nullptr, al_sym("sel2"));
      } else if ((ti == b2) &&
        (fi == b1) &&
        al_is_null(xa_air_v_op_arg2(bt)) &&
        al_is_null(xa_air_v_op_arg2(bf))) {
        return al_list(b1, join, b2, true, al_sym("sel2"));
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`.
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_inlif2(auto blks, auto bi, auto il, auto fx, auto mc, auto acc) {
  const auto b1 = al_nth(int64_t{0}, il);
  const auto join = al_nth(int64_t{1}, il);
  const auto b2 = al_nth(int64_t{2}, il);
  const auto inv_p = al_nth(int64_t{3}, il);
  const auto b0 = xa_air_v_blk_at(blks, bi);
  const auto i0 = xa_air_blk_insts(b0);
  const auto r0 = xa_be_wasm_emit_insts(i0, int64_t{0}, xa_air_v_ninsts(i0), bi, fx, mc, acc);
  const auto c0 = al_nth(int64_t{0}, xa_air_term_args(xa_air_blk_term(b0)));
  const auto ba = xa_air_v_blk_at(blks, b1);
  const auto bb = xa_air_v_blk_at(blks, b2);
  const auto ia = xa_air_blk_insts(ba);
  const auto ib = xa_air_blk_insts(bb);
  const auto jp = al_get(al_get(fx, "bparams"), join);
  const auto ea = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(ba))));
  const auto eb = xa_air_v_op_arg2(al_head(xa_air_term_args(xa_air_blk_term(bb))));
  if (al_is_pair(jp) &&
    al_is_null(al_tail(jp)) &&
    al_is_pair(ea) &&
    al_is_null(al_tail(ea)) &&
    al_is_pair(eb) &&
    al_is_null(al_tail(eb)) &&
    al_truthy(xa_be_wasm_inlif_all_skipped_p(ia, int64_t{0}, xa_air_v_ninsts(ia), fx)) &&
    al_truthy(xa_be_wasm_inlif_all_skipped_p(ib, int64_t{0}, xa_air_v_ninsts(ib), fx)) &&
    (!([&]() -> AlVal {
      const auto sk = xa_be_wasm_slot_of(al_head(jp), fx);
      if (al_is_null(sk)) {
        return xa_be_wasm_lvt(al_head(jp), fx);
      } else {
        return int64_t{126};
      }
    }() == int64_t{123}))) {
    const auto p = al_head(jp);
    const auto sk = xa_be_wasm_slot_of(p, fx);
    const auto vt = al_if(al_is_null(sk), [&]() { return xa_be_wasm_lvt(p, fx); }, [&]() { return int64_t{126}; });
    const auto a0 = xa_be_wasm_slot_pre(sk, fx, al_head(r0));
    const auto r1 = xa_be_wasm_op(al_head(ea), vt, nullptr, fx, al_tail(r0), a0);
    const auto r2 = xa_be_wasm_op(al_head(eb), vt, nullptr, fx, al_tail(r1), al_head(r1));
    const auto r3 = xa_be_wasm_push_br_cond(c0, inv_p, fx, al_tail(r2), al_head(r2));
    return al_cons(xa_be_wasm_set_pre(p, sk, vt, fx, al_cons(int64_t{27}, al_head(r3))), al_tail(r3));
  } else {
    const auto r1 = xa_be_wasm_push_br_cond(c0, inv_p, fx, al_tail(r0), al_head(r0));
    const auto ra0 = xa_be_wasm_emit_insts(
      ia,
      int64_t{0},
      xa_air_v_ninsts(ia),
      b1,
      al_put(fx, "cur-bi", b1),
      al_tail(r1),
      xa_obj_wasm_if(int64_t{64}, al_head(r1))
    );
    const auto ra1 = xa_be_wasm_edge_copy(
      al_head(xa_air_term_args(xa_air_blk_term(ba))),
      join,
      al_put(fx, "cur-bi", b1),
      al_tail(ra0),
      al_head(ra0)
    );
    const auto rb0 = xa_be_wasm_emit_insts(
      ib,
      int64_t{0},
      xa_air_v_ninsts(ib),
      b2,
      al_put(fx, "cur-bi", b2),
      al_tail(ra1),
      xa_obj_wasm_else(al_head(ra1))
    );
    const auto rb1 = xa_be_wasm_edge_copy(
      al_head(xa_air_term_args(xa_air_blk_term(bb))),
      join,
      al_put(fx, "cur-bi", b2),
      al_tail(rb0),
      al_head(rb0)
    );
    return al_cons(xa_obj_wasm_end(al_head(rb1)), al_tail(rb1));
  }
}

/// Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2).
[[nodiscard]] AlVal xa_be_wasm_wave2_selftest() {
  const auto rf_fwd = al_list(
    int64_t{3},
    int64_t{64},
    al_list(al_sym("loc"), int64_t{32}, int64_t{2}),
    al_list(al_sym("loc"), int64_t{33}, int64_t{2}),
    int64_t{11},
    al_list(al_sym("loc"), int64_t{32}, int64_t{1}),
    al_list(al_sym("loc"), int64_t{33}, int64_t{1}),
    int64_t{11}
  );
  const auto rf = xa_be_wasm_relocal_freq(
    al_reverse(rf_fwd),
    int64_t{1},
    sexp(int64_t{126}, int64_t{126})
  );
  const auto hs_ok = xa_be_wasm_hoist_blk_suf(
    sexp(
      int64_t{2},
      int64_t{64},
      int64_t{32},
      int64_t{0},
      int64_t{4},
      int64_t{64},
      int64_t{32},
      int64_t{1},
      int64_t{33},
      int64_t{5},
      int64_t{12},
      int64_t{1},
      int64_t{11},
      int64_t{32},
      int64_t{1},
      int64_t{33},
      int64_t{5},
      int64_t{11},
      int64_t{11}
    )
  );
  const auto hs_neg = xa_be_wasm_hoist_blk_suf(
    sexp(
      int64_t{2},
      int64_t{64},
      int64_t{32},
      int64_t{0},
      int64_t{13},
      int64_t{0},
      int64_t{32},
      int64_t{1},
      int64_t{33},
      int64_t{5},
      int64_t{11},
      int64_t{11}
    )
  );
  const auto we_ok = xa_be_wasm_peep_wrap_ext(sexp(int64_t{172}, int64_t{11}), nullptr);
  const auto we_def = xa_be_wasm_peep_wrap_ext(sexp(int64_t{172}, int64_t{167}, int64_t{11}), nullptr);
  const auto eq_ok = xa_be_wasm_pcp_eqz(
    sexp(int64_t{13}, int64_t{0}, int64_t{12}, int64_t{1}, int64_t{11}),
    sexp(int64_t{0}, int64_t{0}),
    nullptr
  );
  const auto eq_nv = xa_be_wasm_pcp_eqz(
    sexp(int64_t{13}, int64_t{0}, int64_t{12}, int64_t{1}, int64_t{11}),
    sexp(int64_t{2}, int64_t{0}),
    nullptr
  );
  const auto sm = al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, int64_t{100}, al_list(al_sym("rpair"), int64_t{101}, int64_t{105}, int64_t{-1}, int64_t{-1})), int64_t{101}, al_cons(al_sym("rslot"), int64_t{1})), int64_t{102}, al_list(al_sym("wpair"), int64_t{103}, int64_t{106}, int64_t{-1}, int64_t{-1})), int64_t{103}, al_cons(al_sym("wslot"), int64_t{1})), al_sym("r01"), int64_t{105}), al_sym("w01"), int64_t{106});
  const auto rp_ok = xa_be_wasm_peep_rslot_pair(
    sexp(al_sym("rpair"), int64_t{101}, int64_t{105}, int64_t{-1}, int64_t{-1}),
    sexp(
      int64_t{33},
      int64_t{5},
      int64_t{16},
      int64_t{101},
      int64_t{33},
      int64_t{6},
      int64_t{11}
    ),
    nullptr
  );
  const auto rp_al = xa_be_wasm_peep_rslot_pair(
    sexp(al_sym("rpair"), int64_t{101}, int64_t{105}, int64_t{-1}, int64_t{-1}),
    sexp(
      int64_t{33},
      int64_t{5},
      int64_t{16},
      int64_t{101},
      int64_t{33},
      int64_t{5},
      int64_t{11}
    ),
    nullptr
  );
  const auto wp_ok = xa_be_wasm_peep_wslot_pair(
    sexp(al_sym("wpair"), int64_t{103}, int64_t{106}, int64_t{-1}, int64_t{-1}),
    sexp(int64_t{32}, int64_t{6}, int64_t{16}, int64_t{103}, int64_t{11}),
    nullptr
  );
  const auto gc = al_put(AlMap{}, int64_t{5}, int64_t{1});
  const auto s2_ok = xa_be_wasm_pcp_sink2(
    al_list(al_list(al_sym("loc"), int64_t{32}, int64_t{1})),
    al_list(
      al_list(al_sym("loc"), int64_t{33}, int64_t{5}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{2}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{3}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{5}),
      int64_t{11}
    ),
    int64_t{1},
    gc,
    sm,
    nullptr
  );
  const auto s2_al = xa_be_wasm_pcp_sink2(
    al_list(al_list(al_sym("loc"), int64_t{32}, int64_t{1})),
    al_list(
      al_list(al_sym("loc"), int64_t{33}, int64_t{5}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{5}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{3}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{5}),
      int64_t{11}
    ),
    int64_t{1},
    gc,
    sm,
    nullptr
  );
  return (al_equal(al_get(al_tail(rf), int64_t{2}), int64_t{1}) &&
    al_equal(al_get(al_tail(rf), int64_t{1}), int64_t{2}) &&
    al_equal(hs_ok, sexp(
      int64_t{2},
      int64_t{64},
      int64_t{32},
      int64_t{0},
      int64_t{4},
      int64_t{64},
      int64_t{12},
      int64_t{1},
      int64_t{11},
      int64_t{11},
      int64_t{32},
      int64_t{1},
      int64_t{33},
      int64_t{5},
      int64_t{11}
    )) &&
    al_equal(hs_neg, sexp(
      int64_t{2},
      int64_t{64},
      int64_t{32},
      int64_t{0},
      int64_t{13},
      int64_t{0},
      int64_t{32},
      int64_t{1},
      int64_t{33},
      int64_t{5},
      int64_t{11},
      int64_t{11}
    )) &&
    (!al_is_null(we_ok)) &&
    al_equal(al_nth(int64_t{2}, we_ok), sexp(int64_t{196})) &&
    al_is_null(we_def) &&
    (!al_is_null(eq_ok)) &&
    al_equal(al_reverse(al_tail(eq_ok)), sexp(int64_t{13}, int64_t{1}, int64_t{12}, int64_t{0})) &&
    al_is_null(eq_nv) &&
    (!al_is_null(rp_ok)) &&
    al_equal(al_reverse(al_tail(rp_ok)), sexp(int64_t{16}, int64_t{105}, int64_t{33}, int64_t{6}, int64_t{33}, int64_t{5})) &&
    al_is_null(rp_al) &&
    (!al_is_null(wp_ok)) &&
    al_equal(al_reverse(al_tail(wp_ok)), sexp(int64_t{32}, int64_t{6}, int64_t{16}, int64_t{106})) &&
    (!al_is_null(s2_ok)) &&
    al_equal(al_reverse(al_tail(s2_ok)), al_list(
      al_list(al_sym("loc"), int64_t{32}, int64_t{2}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{3}),
      al_list(al_sym("loc"), int64_t{32}, int64_t{1})
    )) &&
    al_is_null(s2_al));
}

