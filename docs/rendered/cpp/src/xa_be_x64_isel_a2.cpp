// [Alien pure view (cpp) | 76 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_be_x64_emit_csp_saves_in(auto cold_p, auto saves, auto fr, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_csp_restores_in(auto cold_p, auto saves, auto fr, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_alloc_fill_post(auto dst_xloc, auto op_hdr, auto val_fill_p, auto tmp0, auto tmp1, auto tmp2, auto tmp3, auto fill_slot, auto fill_stage_off, auto st6);
[[nodiscard]] AlVal xa_be_x64_emit_alloc_fill_wb(auto dst_xloc, auto op_hdr, auto tmp1, auto tmp2, auto tmp3, auto fill_stage_off, auto st7);
[[nodiscard]] AlVal xa_be_x64_scrub_stage_slots_loop(auto idx, auto cnt, auto fr, auto st);
[[nodiscard]] AlVal xa_be_x64_store_extra_call_args_loop(auto extras, auto t0, auto tmp0, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_fixed_args_setup(auto args, auto extra_pairs, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_recv_exact_4plus(auto xlocs, auto lives, auto idx, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_call_ext(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st);

/// Lower indexed `l.loadx` without forced zero-extension via `xa-be-x64-emit-loadx-ex`.
[[nodiscard]] AlVal xa_be_x64_emit_loadx(auto dst_xloc, auto args, auto dty, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_x64_emit_loadx_ex(dst_xloc, args, dty, nullptr, loc_map, vmap, fr, data_map, st);
}

/// Lower indexed l.storex using direct x86-64 SIB stores (scales 1/4/8) when legal, else clean address calc.
[[nodiscard]] AlVal xa_be_x64_emit_storex(auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_idx = al_nth(int64_t{1}, rem);
  const auto nrem = xa_list_len(rem);
  const auto op_val = al_head(al_reverse(rem));
  const auto vty = xa_air_v_op_type(op_val, valtbl);
  const auto mty = al_str([&]() -> AlVal {
    if (al_truthy(has_ty)) {
      return xa_air_v_op_arg1(al_head(args));
    } else if (!al_is_null(vty)) {
      return vty;
    } else {
      return "i64";
    }
  }());
  const auto op_sc = al_if((nrem >= int64_t{4}), [&]() { return al_nth(int64_t{2}, rem); }, [&]() { return nullptr; });
  const auto op_disp = al_if((nrem >= int64_t{5}), [&]() { return al_nth(int64_t{3}, rem); }, [&]() { return nullptr; });
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
  const auto v_xloc = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_gpr_id(v_xloc); }, [&]() { return int64_t{-1}; });
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto ig = al_if(al_eq(xa_air_v_op_tag(op_idx), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto sc_val = xa_be_x64_imm_scale(op_sc);
  const auto disp_val = xa_be_x64_sib_disp_val(op_disp);
  const auto sib_both = xa_be_x64_sib_regs_ok_p(bg, ig);
  const auto sib_load_idx = ((!al_truthy(sib_both)) &&
    (bg >= int64_t{0}) &&
    (!(bg == int64_t{11})) &&
    (ig < int64_t{0}) &&
    (vg >= int64_t{0}) &&
    (!(vg == int64_t{11})));
  const auto sib_load_base = ((!al_truthy(sib_both)) &&
    (bg < int64_t{0}) &&
    (ig >= int64_t{0}) &&
    (!(ig == int64_t{11})) &&
    (!((ig & int64_t{7}) == int64_t{4})) &&
    (vg >= int64_t{0}) &&
    (!(vg == int64_t{11})));
  const auto sib_ok = al_and(
    (!al_is_null(disp_val)),
    [&]() -> AlVal {
      return al_or(
        sib_both,
        [&]() -> AlVal {
          return al_or(sib_load_idx, [&]() -> AlVal { return sib_load_base; });
        }
      );
    }
  );
  const auto sib_op = [&]() -> AlVal {
    if (al_truthy(sib_ok) &&
      (sc_val == int64_t{8}) &&
      (al_equal(mty, "i64") || al_equal(mty, "val") || al_equal(mty, "ptr"))) {
      return int64_t{45};
    } else if (al_truthy(sib_ok) && (sc_val == int64_t{1}) && al_truthy(xa_be_x64_w64_p(mty))) {
      return int64_t{188};
    } else if (al_truthy(sib_ok) && (sc_val == int64_t{4}) && al_equal(mty, "i32")) {
      return int64_t{43};
    } else if (al_truthy(sib_ok) && (sc_val == int64_t{1}) && al_equal(mty, "i32")) {
      return int64_t{248};
    } else if (al_truthy(sib_ok) && (sc_val == int64_t{1}) && al_equal(mty, "i8")) {
      return int64_t{41};
    } else {
      return int64_t{0};
    }
  }();
  if (sib_op > int64_t{0}) {
    if (al_truthy(sib_load_idx)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        op_idx,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit(
        al_if((disp_val == int64_t{0}), [&]() { return al_list(sib_op, bg, int64_t{11}, vg); }, [&]() { return al_list(sib_op, bg, int64_t{11}, vg, disp_val); }),
        _x_th_2
      );
    } else if (al_truthy(sib_load_base)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        op_base,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit(
        al_if((disp_val == int64_t{0}), [&]() { return al_list(sib_op, int64_t{11}, ig, vg); }, [&]() { return al_list(sib_op, int64_t{11}, ig, vg, disp_val); }),
        _x_th_2
      );
    } else if (vg >= int64_t{0}) {
      return xa_be_x64_emit(
        al_if((disp_val == int64_t{0}), [&]() { return al_list(sib_op, bg, ig, vg); }, [&]() { return al_list(sib_op, bg, ig, vg, disp_val); }),
        st
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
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
      return xa_be_x64_emit(
        al_if((disp_val == int64_t{0}), [&]() { return al_list(sib_op, bg, ig, int64_t{11}); }, [&]() { return al_list(sib_op, bg, ig, int64_t{11}, disp_val); }),
        _x_th_2
      );
    }
  } else if ((al_equal(mty, "f64") || al_equal(mty, "f32")) &&
    al_truthy(v_var_p) &&
    (vg < int64_t{0}) &&
    al_truthy(sib_both) &&
    (!al_is_null(disp_val)) &&
    al_truthy(xa_be_x64_lea_scale_p(sc_val))) {
    return xa_be_x64_store_to_mem(
      mty,
      int64_t{11},
      disp_val,
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
    );
  } else if ((al_equal(mty, "f64") || al_equal(mty, "f32")) && al_truthy(v_var_p) && (vg < int64_t{0})) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_idx_addr_clean(
      int64_t{11},
      op_base,
      op_idx,
      op_sc,
      op_disp,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    return xa_be_x64_store_to_mem(
      mty,
      int64_t{11},
      int64_t{0},
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
  } else if ((vg >= int64_t{0}) &&
    (!(vg == int64_t{11})) &&
    al_truthy(sib_both) &&
    (!al_is_null(disp_val)) &&
    al_truthy(xa_be_x64_lea_scale_p(sc_val)) &&
    (al_equal(mty, "i64") ||
      al_equal(mty, "val") ||
      al_equal(mty, "ptr") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "i16"))) {
    return xa_be_x64_store_to_mem(
      mty,
      int64_t{11},
      disp_val,
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
    );
  } else {
    const auto areg = xa_be_x64_pick_gpr_temp(al_if((vg >= int64_t{0}), [&]() { return al_list(vg); }, [&]() { return nullptr; }));
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, areg), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_idx_addr_clean(
      areg,
      op_base,
      op_idx,
      op_sc,
      op_disp,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_store_to_mem(
      mty,
      areg,
      int64_t{0},
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_3
    );
    return xa_be_x64_emit(al_list(int64_t{2}, areg, int64_t{5}, tmp0), _x_th_4);
  }
}

/// Lower l.store.wb: store the value, fast-skip fixnums/nil and nursery-only writes with no
/// active arena, and call rt_rem_slot only for old-gen or arena-active heap pointer writes.
[[nodiscard]] AlVal xa_be_x64_emit_store_wb(auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_off = al_nth(int64_t{1}, rem);
  const auto op_val = al_nth(int64_t{2}, rem);
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto lskip_r = xa_be_x64_new_lbl(".Lwbs_", st);
  const auto lskip = al_head(lskip_r);
  const auto lcall_r = xa_be_x64_new_lbl(".Lwbc_", al_tail(lskip_r));
  const auto lcall = al_head(lcall_r);
  const auto st0 = al_tail(lcall_r);
  const auto st1 = [&]() -> AlVal {
    if (vg == int64_t{7}) {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{7}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_addr_add(
        int64_t{7},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
      return xa_be_x64_emit(al_list(int64_t{2}, int64_t{6}, int64_t{5}, tmp0), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_addr_add(
        int64_t{7},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_load_op_gpr(op_val, int64_t{6}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{6}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, int64_t{6}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{7}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{5}, "e", lskip), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{0}, int64_t{7}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{5}, "e", lskip), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{16}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{24}, int64_t{11}, int64_t{10}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{32}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{10}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lcall), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{65496}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{10}, int64_t{10}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lcall), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{0}, lskip), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit_cold(al_list(int64_t{0}, lcall), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit_cold(al_list(int64_t{9}, "rt_rem_slot"), _x_th_18);
  return xa_be_x64_emit_cold(al_list(int64_t{7}, lskip), _x_th_19);
}

/// Indexes the RA cold-safepoint save plan by linear instruction position.
[[nodiscard]] AlVal xa_be_x64_save_plan_map(auto plan, auto m) {
  if (al_is_null(plan)) {
    return m;
  } else {
    return xa_be_x64_save_plan_map(
      al_tail(plan),
      al_put(m, al_head(al_head(plan)), al_tail(al_head(plan)))
    );
  }
}

/// Save pairs `((reg save-loc rk) ...)` the RA planned for the cold safepoint at linear position `ipos`, or nil.
[[nodiscard]] AlVal xa_be_x64_csp_saves(auto ctx, auto ipos) {
  if (al_len(ctx) > int64_t{11}) {
    return al_get(al_at_c<11>(ctx), ipos);
  } else {
    return nullptr;
  }
}

/// Highest raw save slot index in the pairs of one save-plan position, at least `mx`.
[[nodiscard]] AlVal xa_be_x64_pairs_max_raw(auto pairs, auto mx) {
  if (al_is_null(pairs)) {
    return mx;
  } else if (al_truthy(xa_air_ra_raw_slot_p(al_nth(int64_t{1}, al_head(pairs))))) {
    return xa_be_x64_pairs_max_raw(
      al_tail(pairs),
      xa_be_x64_max2(mx, al_nth(int64_t{1}, al_nth(int64_t{1}, al_head(pairs))))
    );
  } else {
    return xa_be_x64_pairs_max_raw(al_tail(pairs), mx);
  }
}

/// Highest raw save slot index of a cold-safepoint save plan, at least `mx` (the frame must lay those slots out).
[[nodiscard]] AlVal xa_be_x64_plan_max_raw(auto plan, auto mx) {
  if (al_is_null(plan)) {
    return mx;
  } else {
    return xa_be_x64_plan_max_raw(
      al_tail(plan),
      xa_be_x64_pairs_max_raw(al_tail(al_head(plan)), mx)
    );
  }
}

/// Emit, on the cold path before the slow call's argument setup, the stores of every register a cold safepoint must
/// preserve into its save slot (GPRs by mov, FP values by movsd).
[[nodiscard]] AlVal xa_be_x64_emit_csp_saves_cold(auto saves, auto fr, auto st) {
  return xa_be_x64_emit_csp_saves_in(true, saves, fr, st);
}

/// Emit, on the cold path right after the slow call, the reloads of the saved registers; each GC save slot is then
/// reset to nil so no stale root outlives the call.
[[nodiscard]] AlVal xa_be_x64_emit_csp_restores_cold(auto saves, auto fr, auto st) {
  return xa_be_x64_emit_csp_restores_in(true, saves, fr, st);
}

/// Emit `ins` onto the out-of-line cold stream when `cold-p`, else inline.
[[nodiscard]] AlVal xa_be_x64_emit_in(auto cold_p, auto ins, auto st) {
  if (al_truthy(cold_p)) {
    return xa_be_x64_emit_cold(ins, st);
  } else {
    return xa_be_x64_emit(ins, st);
  }
}

/// Emit the save-slot stores of a cold safepoint's live caller-saved registers (GPRs by mov, FP values by movsd), on
/// the cold stream when `cold-p` (an `l.alloc` slow path) or inline (a call that is itself in a cold block).
[[nodiscard]] AlVal xa_be_x64_emit_csp_saves_in(auto cold_p, auto saves, auto fr, auto st) {
  if (al_is_null(saves)) {
    return st;
  } else {
    const auto sv = al_head(saves);
    const auto rx = xa_be_x64_resolve_loc(al_nth(int64_t{0}, sv), fr);
    const auto sx = xa_be_x64_resolve_loc(al_nth(int64_t{1}, sv), fr);
    return xa_be_x64_emit_csp_saves_in(
      cold_p,
      al_tail(saves),
      fr,
      xa_be_x64_emit_in(
        cold_p,
        al_if(al_eq(al_head(rx), al_sym("xmm")), [&]() { return al_list(int64_t{96}, int64_t{5}, al_tail(sx), al_tail(rx)); }, [&]() { return al_list(int64_t{3}, int64_t{5}, al_tail(sx), al_tail(rx)); }),
        st
      )
    );
  }
}

/// Emit the reloads of a cold safepoint's saved registers after its call, resetting each GC save slot to nil so no
/// stale root outlives the call; cold stream or inline as in `xa-be-x64-emit-csp-saves-in`.
[[nodiscard]] AlVal xa_be_x64_emit_csp_restores_in(auto cold_p, auto saves, auto fr, auto st) {
  if (al_is_null(saves)) {
    return st;
  } else {
    const auto sv = al_head(saves);
    const auto rx = xa_be_x64_resolve_loc(al_nth(int64_t{0}, sv), fr);
    const auto sx = xa_be_x64_resolve_loc(al_nth(int64_t{1}, sv), fr);
    const auto st1 = xa_be_x64_emit_in(
      cold_p,
      al_if(al_eq(al_head(rx), al_sym("xmm")), [&]() { return al_list(int64_t{95}, al_tail(rx), int64_t{5}, al_tail(sx)); }, [&]() { return al_list(int64_t{2}, al_tail(rx), int64_t{5}, al_tail(sx)); }),
      st
    );
    return xa_be_x64_emit_csp_restores_in(
      cold_p,
      al_tail(saves),
      fr,
      [&]() -> AlVal {
        if (al_truthy(xa_air_ra_gc_slot_p(al_nth(int64_t{1}, sv)))) {
          return xa_be_x64_emit_in(
            cold_p,
            al_list(int64_t{142}, int64_t{5}, al_tail(sx), int64_t{7}),
            st1
          );
        } else {
          return st1;
        }
      }()
    );
  }
}

/// Lower a `c` op (`call*`). A call in a cold block is a cold safepoint: the caller-saved registers live across it
/// (the RA save plan at `ipos`) are stored before its argument setup and reloaded after its results are received.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_c(auto ins, auto ipos, [[maybe_unused]] auto air_fn, auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, [[maybe_unused]] auto d0_ty, [[maybe_unused]] auto d0_xloc) {
  const auto saves = xa_be_x64_csp_saves(ctx, ipos);
  const auto st0 = xa_be_x64_emit_csp_saves_in(nullptr, saves, fr, st);
  return xa_be_x64_emit_csp_restores_in(
    nullptr,
    saves,
    fr,
    [&]() -> AlVal {
      if ((al_equal(opstr, "call") || al_equal(opstr, "call.u")) &&
        (!al_is_null(xa_air_int_abi_attr(ins)))) {
        return xa_be_x64_lower_abi_call(ins, ctx, st0, args, dsts, data_map, loc_map, vmap, fr, valtbl);
      } else {
        return xa_be_x64_lower_call_op(
          ins,
          ctx,
          st0,
          opstr,
          args,
          dsts,
          data_map,
          loc_map,
          vmap,
          fr,
          valtbl
        );
      }
    }()
  );
}

/// True when `nm` is one of the x86-64 software vector-scratch helpers returning its caller-supplied frame pointer in rax.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_vec_scratch_rt_p(auto nm) {
  return (al_equal(nm, "rt_fma_soft_v2f64") ||
    al_equal(nm, "rt_fma_soft_v4f32") ||
    al_equal(nm, "rt_f16_narrow_v") ||
    al_equal(nm, "rt_f16_widen_v"));
}

/// Emit a direct vector load of width `tb <= 16` from `[r11 + 0]` into `d-xloc` (XMM reg or SIMD spill slot).
// local
[[nodiscard]] AlVal xa_be_x64_fpx_emit_vload_r11(auto d_xloc, auto tb, auto fr, auto st) {
  const auto dx = xa_be_x64_op_xmm_id(d_xloc);
  const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save_op(fr, int64_t{98}, tmp0, tx, st); }, [&]() { return st; });
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
      [&]() -> AlVal {
        if (tb <= int64_t{4}) {
          return al_list(int64_t{114}, tx, int64_t{11}, int64_t{0});
        } else if (tb <= int64_t{8}) {
          return al_list(int64_t{95}, tx, int64_t{11}, int64_t{0});
        } else {
          return al_list(int64_t{97}, tx, int64_t{11}, int64_t{0});
        }
      }(),
      _x_th_1
    );
    return xa_be_x64_store_xmm(d_xloc, tx, fr, _x_th_2);
  }();
  if (dx < int64_t{0}) {
    return xa_be_x64_emit_xmm_tmp_rest_op(fr, int64_t{97}, tx, tmp0, s1);
  } else {
    return s1;
  }
}

/// Scan 1..3 consecutive `(v.store (imm-type sty) (var p-nm) (imm-i off) arg)` instructions starting at `k`,
/// returning `(cons next-idx (reverse entries))` where each entry is `(list sty off arg)`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_scan_vstores(auto insts, auto k, auto n, auto p_nm, auto eff_off, auto acc) {
  if ((k >= n) || (xa_list_len(acc) >= int64_t{3})) {
    if (al_is_pair(acc)) {
      return al_cons(k, al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = xa_air_v_inst_at(insts, k);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "v.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), p_nm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_be_x64_i32_fits(al_fx_add(eff_off, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))))) {
      return xa_be_x64_fpx_scan_vstores(
        insts,
        al_fx_add(k, int64_t{1}),
        n,
        p_nm,
        eff_off,
        al_cons(al_list(
          xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
          xa_air_v_op_arg1(al_nth(int64_t{2}, as)),
          al_nth(int64_t{3}, as)
        ), acc)
      );
    } else if (al_is_pair(acc)) {
      return al_cons(k, al_reverse(acc));
    } else {
      return nullptr;
    }
  }
}

/// Emit direct `[rbp + eff-off + off]` vector stores for `entries` from `xa-be-x64-fpx-scan-vstores` without materializing `p`.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_emit_vstores(auto entries, auto eff_off, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(entries)) {
    return st;
  } else {
    const auto e = al_head(entries);
    const auto tb = al_nth(int64_t{3}, xa_be_x64_vec_info(al_nth(int64_t{0}, e)));
    const auto disp = al_fx_add(eff_off, al_nth(int64_t{1}, e));
    const auto arg = al_nth(int64_t{2}, e);
    const auto sop = [&]() -> AlVal {
      if (tb <= int64_t{4}) {
        return int64_t{115};
      } else if (tb <= int64_t{8}) {
        return int64_t{96};
      } else {
        return int64_t{98};
      }
    }();
    const auto sx = al_if(al_eq(xa_air_v_op_tag(arg), al_sym("var")), [&]() { return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(arg), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto st1 = [&]() -> AlVal {
      if (sx >= int64_t{0}) {
        return xa_be_x64_emit(al_list(sop, int64_t{5}, disp, sx), st);
      } else {
        const auto tx = xa_be_x64_pick_xmm_temp(fr, nullptr);
        const auto tmp0 = xa_be_x64_fr_tmp0(fr);
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, int64_t{98}, tmp0, tx, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm(arg, tx, loc_map, vmap, fr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(sop, int64_t{5}, disp, tx), _x_th_3);
        return xa_be_x64_emit_xmm_tmp_rest_op(fr, int64_t{97}, tx, tmp0, _x_th_4);
      }
    }();
    return xa_be_x64_fpx_emit_vstores(al_tail(entries), eff_off, loc_map, vmap, fr, data_map, st1);
  }
}

/// Fuse the whole `xa-be-x64-fpx-scratch` sequence (`l.alloca -> 1..3 v.store -> l.ptr.to.i64 -> call.rt -> l.i64.to.ptr -> v.load`)
/// directly against `[rbp + eff-off]` and scratch `r11`, so no frame-derived address is ever spilled under GPR pressure.
[[nodiscard]] AlVal xa_be_x64_try_fpx_alloca_call(auto insts, auto i, auto n, auto bstart, [[maybe_unused]] auto air_fn, auto ctx, auto st) {
  if (al_fx_add(i, int64_t{5}) >= n) {
    return nullptr;
  } else {
    const auto fr = al_at_c<4>(ctx);
    const auto uses = al_at_c<8>(ctx);
    const auto ins0 = xa_air_v_inst_at(insts, i);
    const auto d0 = xa_air_inst_dsts(ins0);
    const auto p_nm = al_if((al_is_pair(d0) && al_is_null(al_tail(d0))), [&]() { return xa_air_v_dst_name(al_head(d0)); }, [&]() { return nullptr; });
    const auto aoff = al_if(al_is_null(p_nm), [&]() { return nullptr; }, [&]() { return al_get(xa_be_x64_fr_alloca_map(fr), al_str(p_nm)); });
    const auto eff_off = al_if(al_is_null(aoff), [&]() { return nullptr; }, [&]() { return (xa_be_x64_fr_alloca_base(fr) + aoff); });
    if (!((!al_is_null(eff_off)) && al_truthy(xa_be_x64_i32_fits(eff_off)))) {
      return nullptr;
    } else {
      const auto vs = xa_be_x64_fpx_scan_vstores(insts, al_fx_add(i, int64_t{1}), n, p_nm, eff_off, nullptr);
      if (al_is_null(vs) ||
        (al_fx_add(al_head(vs), int64_t{3}) >= n) ||
        (!(al_equal(xa_be_x64_use_cnt(uses, p_nm), al_fx_add(int64_t{1}, xa_list_len(al_tail(vs))))))) {
        return nullptr;
      } else {
        const auto pi = al_head(vs);
        const auto ci = al_fx_add(pi, int64_t{1});
        const auto i2i = xa_air_v_inst_at(insts, pi);
        const auto d1 = xa_air_inst_dsts(i2i);
        const auto a1 = xa_air_inst_args(i2i);
        const auto ic = xa_air_v_inst_at(insts, ci);
        const auto ip = xa_air_v_inst_at(insts, al_fx_add(ci, int64_t{1}));
        const auto il = xa_air_v_inst_at(insts, al_fx_add(ci, int64_t{2}));
        const auto ac = xa_air_inst_args(ic);
        const auto dc = xa_air_inst_dsts(ic);
        const auto ap = xa_air_inst_args(ip);
        const auto dp = xa_air_inst_dsts(ip);
        const auto al = xa_air_inst_args(il);
        const auto dl = xa_air_inst_dsts(il);
        const auto rt_name = al_if((al_equal(al_str(xa_air_inst_op(ic)), "call.rt") && al_is_pair(ac)), [&]() { return xa_air_v_callee_name(ac); }, [&]() { return nullptr; });
        const auto cargs = al_if(al_is_pair(ac), [&]() { return al_tail(ac); }, [&]() { return nullptr; });
        if (!(al_equal(al_str(xa_air_inst_op(i2i)), "l.ptr.to.i64") &&
          al_is_pair(d1) &&
          al_is_null(al_tail(d1)) &&
          al_is_pair(a1) &&
          al_is_null(al_tail(a1)) &&
          al_eq(xa_air_v_op_tag(al_head(a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(a1)), p_nm) &&
          al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(al_head(d1))), int64_t{1}) &&
          al_truthy(xa_be_x64_fpx_vec_scratch_rt_p(rt_name)) &&
          al_is_pair(cargs) &&
          (xa_list_len(cargs) <= int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(cargs)), xa_air_v_dst_name(al_head(d1))) &&
          al_is_pair(dc) &&
          al_is_null(al_tail(dc)) &&
          al_equal(al_str(xa_air_inst_op(ip)), "l.i64.to.ptr") &&
          al_is_pair(dp) &&
          al_is_null(al_tail(dp)) &&
          al_is_pair(ap) &&
          al_is_null(al_tail(ap)) &&
          al_eq(xa_air_v_op_tag(al_head(ap)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(ap)), xa_air_v_dst_name(al_head(dc))) &&
          al_equal(al_str(xa_air_inst_op(il)), "v.load") &&
          al_is_pair(dl) &&
          al_is_null(al_tail(dl)) &&
          (xa_list_len(al) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, al)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, al)), xa_air_v_dst_name(al_head(dp))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, al)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, al)), int64_t{0}) &&
          al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(al_head(dc))), int64_t{1}) &&
          al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(al_head(dp))), int64_t{1}))) {
          return nullptr;
        } else {
          const auto dl_ty = xa_air_v_dst_type(al_head(dl));
          const auto tb = al_nth(int64_t{3}, xa_be_x64_vec_info(dl_ty));
          if (tb > int64_t{16}) {
            return nullptr;
          } else {
            const auto data_map = al_at_c<1>(ctx);
            const auto loc_map = al_at_c<2>(ctx);
            const auto vmap = al_at_c<3>(ctx);
            const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(ci, int64_t{1})));
            const auto saves = xa_be_x64_csp_saves(ctx, ipos);
            const auto dl_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(dl)), loc_map, vmap, fr);
            const auto st1 = [&]() -> AlVal {
              [[maybe_unused]] const auto _x_th_1 = st;
              [[maybe_unused]] const auto _x_th_2 = xa_be_x64_fpx_emit_vstores(al_tail(vs), eff_off, loc_map, vmap, fr, data_map, _x_th_1);
              return xa_be_x64_emit_csp_saves_in(nullptr, saves, fr, _x_th_2);
            }();
            const auto st2 = [&]() -> AlVal {
              if (al_is_pair(al_tail(cargs))) {
                return xa_be_x64_load_op_gpr(
                  al_nth(int64_t{1}, cargs),
                  int64_t{6},
                  loc_map,
                  vmap,
                  fr,
                  nullptr,
                  data_map,
                  st1
                );
              } else {
                return st1;
              }
            }();
            const auto st3 = [&]() -> AlVal {
              [[maybe_unused]] const auto _x_th_1 = st2;
              [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{7}, int64_t{5}, eff_off), _x_th_1);
              [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{9}, rt_name), _x_th_2);
              [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_3);
              [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_csp_restores_in(nullptr, saves, fr, _x_th_4);
              return xa_be_x64_fpx_emit_vload_r11(dl_xloc, tb, fr, _x_th_5);
            }();
            return al_cons(al_fx_sub(al_fx_add(ci, int64_t{3}), i), st3);
          }
        }
      }
    }
  }
}

/// Fuse `call.rt <vec-scratch> -> q; l.i64.to.ptr q -> qp; v.load vty qp 0 -> dst` so the returned frame buffer address
/// stays in scratch `r11` across cold-safepoint restores instead of spilling a frame-derived address into a stack slot.
[[nodiscard]] AlVal xa_be_x64_try_fpx_scratch_call(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st) {
  if (al_fx_add(i, int64_t{2}) >= n) {
    return nullptr;
  } else {
    const auto ins0 = xa_air_v_inst_at(insts, i);
    const auto ins1 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}));
    const auto ins2 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{2}));
    const auto a0 = xa_air_inst_args(ins0);
    const auto d0 = xa_air_inst_dsts(ins0);
    const auto a1 = xa_air_inst_args(ins1);
    const auto d1 = xa_air_inst_dsts(ins1);
    const auto a2 = xa_air_inst_args(ins2);
    const auto d2 = xa_air_inst_dsts(ins2);
    const auto rt_name = al_if(al_is_pair(a0), [&]() { return xa_air_v_callee_name(a0); }, [&]() { return nullptr; });
    if (!(al_truthy(xa_be_x64_fpx_vec_scratch_rt_p(rt_name)) &&
      al_is_pair(d0) &&
      al_is_null(al_tail(d0)) &&
      al_equal(al_str(xa_air_inst_op(ins1)), "l.i64.to.ptr") &&
      al_is_pair(d1) &&
      al_is_null(al_tail(d1)) &&
      al_is_pair(a1) &&
      al_is_null(al_tail(a1)) &&
      al_eq(xa_air_v_op_tag(al_head(a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(a1)), xa_air_v_dst_name(al_head(d0))) &&
      al_equal(al_str(xa_air_inst_op(ins2)), "v.load") &&
      al_is_pair(d2) &&
      al_is_null(al_tail(d2)) &&
      (xa_list_len(a2) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), xa_air_v_dst_name(al_head(d1))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a2)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a2)), int64_t{0}) &&
      al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), xa_air_v_dst_name(al_head(d0))), int64_t{1}) &&
      al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), xa_air_v_dst_name(al_head(d1))), int64_t{1}))) {
      return nullptr;
    } else {
      const auto d2_ty = xa_air_v_dst_type(al_head(d2));
      const auto tb = al_nth(int64_t{3}, xa_be_x64_vec_info(d2_ty));
      if (tb > int64_t{16}) {
        return nullptr;
      } else {
        const auto data_map = al_at_c<1>(ctx);
        const auto loc_map = al_at_c<2>(ctx);
        const auto vmap = al_at_c<3>(ctx);
        const auto fr = al_at_c<4>(ctx);
        const auto valtbl = xa_air_fn_valtbl(air_fn);
        const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
        const auto saves = xa_be_x64_csp_saves(ctx, ipos);
        const auto d2_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(d2)), loc_map, vmap, fr);
        const auto st1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_csp_saves_in(nullptr, saves, fr, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_fixed_args_setup(
            al_tail(a0),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_2
          );
          [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{9}, rt_name), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit_csp_restores_in(nullptr, saves, fr, _x_th_5);
          return xa_be_x64_fpx_emit_vload_r11(d2_xloc, tb, fr, _x_th_6);
        }();
        return al_cons(int64_t{3}, st1);
      }
    }
  }
}

/// Store a newly allocated object's 64-bit header word at `[r-dst + 0]`, using an immediate store when it fits in i32.
[[nodiscard]] AlVal xa_be_x64_emit_alloc_hdr(auto r_dst, auto hdr, auto st) {
  if (al_truthy(xa_be_x64_i32_fits(hdr))) {
    return xa_be_x64_emit(al_list(int64_t{142}, r_dst, int64_t{0}, hdr), st);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, hdr), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{3}, r_dst, int64_t{0}, int64_t{11}), _x_th_2);
  }
}

/// Emit fast bump-pointer allocation (r12/r13) for constant 8B-aligned sizes, supporting
/// batched nursery checks (alloc-batch-total / alloc-batch-member) and cold rt_alloc fallback.
[[nodiscard]] AlVal xa_be_x64_emit_alloc_const_fast(auto dst_xloc, auto n, auto ntot, auto hdr, auto batch_member_p, auto saves, auto fr, auto st) {
  const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
  const auto r_dst = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{0}; });
  if (al_truthy(batch_member_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{1}, r_dst, int64_t{12}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{12}, n), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_alloc_hdr(r_dst, hdr, _x_th_3);
    return xa_be_x64_store_gpr(dst_xloc, r_dst, _x_th_4);
  } else {
    const auto lslow_r = xa_be_x64_new_lbl(".Lalslow_", st);
    const auto lslow = al_head(lslow_r);
    const auto ldone_r = xa_be_x64_new_lbl(".Laldon_", al_tail(lslow_r));
    const auto ldone = al_head(ldone_r);
    const auto st0 = al_tail(ldone_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{11}, int64_t{12}, ntot), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{13}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "a", lslow), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, r_dst, int64_t{12}), _x_th_4);
      return xa_be_x64_emit(
        al_if((ntot == n), [&]() { return al_list(int64_t{1}, int64_t{12}, int64_t{11}); }, [&]() { return al_list(int64_t{11}, int64_t{12}, n); }),
        _x_th_5
      );
    }();
    const auto st2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_cold(al_list(int64_t{0}, lslow), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_csp_saves_cold(saves, fr, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_cold(al_list(int64_t{4}, int64_t{7}, ntot), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_cold(al_list(int64_t{9}, "rt_alloc"), _x_th_4);
      return xa_be_x64_emit_csp_restores_cold(saves, fr, _x_th_5);
    }();
    const auto st3 = al_if((ntot > n), [&]() { return xa_be_x64_emit_cold(al_list(int64_t{14}, int64_t{12}, int64_t{0}, n), st2); }, [&]() { return st2; });
    const auto st4 = al_if((r_dst == int64_t{0}), [&]() { return st3; }, [&]() { return xa_be_x64_emit_cold(al_list(int64_t{1}, r_dst, int64_t{0}), st3); });
    const auto st5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_cold(al_list(int64_t{7}, ldone), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_2);
      return xa_be_x64_emit_alloc_hdr(r_dst, hdr, _x_th_3);
    }();
    return xa_be_x64_store_gpr(dst_xloc, r_dst, st5);
  }
}

/// Lower l.alloc and l.alloc.fill: fast const bump path or dynamic size validation/alignment,
/// cold rt_alloc slow path, fill loop, and conditional old-gen/arena write-barrier recording.
[[nodiscard]] AlVal xa_be_x64_emit_alloc(auto dst_xloc, auto args, auto attrs, auto fill_p, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto saves, auto st) {
  const auto op_sz = al_nth(int64_t{0}, args);
  const auto op_hdr = al_nth(int64_t{1}, args);
  const auto sz_imm_p = al_and(
    al_eq(xa_air_v_op_tag(op_sz), al_sym("imm-i")),
    [&]() -> AlVal {
      return xa_be_x64_i32_fits(xa_air_v_op_arg1(op_sz));
    }
  );
  const auto imm_raw_sz = al_if(al_truthy(sz_imm_p), [&]() { return xa_air_v_op_arg1(op_sz); }, [&]() { return int64_t{0}; });
  const auto imm_oob = al_and(
    sz_imm_p,
    [&]() -> AlVal {
      return ((imm_raw_sz < int64_t{0}) || (imm_raw_sz > int64_t{536870912}));
    }
  );
  const auto imm_eff_sz = [&]() -> AlVal {
    if (al_truthy(sz_imm_p) && (!al_truthy(imm_oob))) {
      const auto a = xa_be_x64_align_up(imm_raw_sz, int64_t{8});
      if (a < int64_t{8}) {
        return int64_t{8};
      } else {
        return a;
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto const_fast_p = al_and(
    (!al_truthy(fill_p)),
    [&]() -> AlVal {
      return al_and(
        sz_imm_p,
        [&]() -> AlVal {
          return ((!al_truthy(imm_oob)) &&
            (imm_raw_sz > int64_t{0}) &&
            (al_mod(imm_raw_sz, int64_t{8}) == int64_t{0}) &&
            al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")));
        }
      );
    }
  );
  if (al_truthy(const_fast_p)) {
    const auto batch_member_p = xa_be_x64_attr_flag_p(attrs, "alloc-batch-member");
    const auto bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total");
    const auto ntot = [&]() -> AlVal {
      if ((!al_is_null(bt_h)) &&
        al_is_int(al_tail(bt_h)) &&
        (al_tail(bt_h) >= imm_eff_sz) &&
        (al_tail(bt_h) <= int64_t{32768})) {
        return al_tail(bt_h);
      } else {
        return imm_eff_sz;
      }
    }();
    return xa_be_x64_emit_alloc_const_fast(
      dst_xloc,
      imm_eff_sz,
      ntot,
      xa_air_v_op_arg1(op_hdr),
      batch_member_p,
      saves,
      fr,
      st
    );
  } else {
    const auto op_fill = al_if(al_truthy(fill_p), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    const auto val_fill_p = al_and(
      fill_p,
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto ft = xa_air_v_op_tag(op_fill);
          if (al_eq(ft, al_sym("var"))) {
            const auto fty = xa_air_v_op_type(op_fill, valtbl);
            return (al_is_null(fty) || al_equal(al_str(fty), "val"));
          } else {
            return (al_eq(ft, al_sym("imm-nil")) ||
              al_eq(ft, al_sym("imm-t")) ||
              al_eq(ft, al_sym("imm-sym")) ||
              al_eq(ft, al_sym("imm-str")) ||
              al_eq(ft, al_sym("imm-data")) ||
              al_eq(ft, al_sym("imm-quote")));
          }
        }();
      }
    );
    const auto lslow_r = xa_be_x64_new_lbl(".Lalslow_", st);
    const auto lslow = al_head(lslow_r);
    const auto ldone_r = xa_be_x64_new_lbl(".Laldon_", al_tail(lslow_r));
    const auto ldone = al_head(ldone_r);
    const auto st0 = al_tail(ldone_r);
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto tmp1 = xa_be_x64_fr_tmp1(fr);
    const auto tmp2 = xa_be_x64_fr_tmp2(fr);
    const auto tmp3 = xa_be_x64_fr_tmp3(fr);
    const auto fill_stage_off = xa_be_x64_stage_slot_off(fr, int64_t{0});
    const auto fill_slot = al_if(al_truthy(val_fill_p), [&]() { return fill_stage_off; }, [&]() { return tmp2; });
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_sz, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(
        op_hdr,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_3
      );
      return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{11}), _x_th_4);
    }();
    const auto st2a = [&]() -> AlVal {
      if (al_truthy(fill_p)) {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
          op_fill,
          int64_t{11},
          loc_map,
          vmap,
          fr,
          val_fill_p,
          data_map,
          _x_th_1
        );
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, fill_slot, int64_t{11}), _x_th_2);
      } else {
        return st1;
      }
    }();
    const auto st2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{0}, int64_t{5}, tmp0), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{2}, int64_t{1}, int64_t{5}, tmp1), _x_th_2);
    }();
    const auto st3 = [&]() -> AlVal {
      if (al_truthy(imm_oob)) {
        return xa_be_x64_emit(al_list(int64_t{7}, lslow), st2);
      } else if (al_truthy(sz_imm_p)) {
        [[maybe_unused]] const auto _x_th_1 = st2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, imm_eff_sz), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{11}), _x_th_2);
        return xa_be_x64_emit(al_list(int64_t{14}, int64_t{11}, int64_t{12}, imm_eff_sz), _x_th_3);
      } else {
        const auto lnz_r = xa_be_x64_new_lbl(".Laln0_", st2);
        const auto lnz = al_head(lnz_r);
        [[maybe_unused]] const auto _x_th_1 = al_tail(lnz_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{0}, int64_t{536870912}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "a", lslow), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{5}, "g", lnz), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{8}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{0}, lnz), _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{0}, int64_t{7}), _x_th_7);
        [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{0}, int64_t{-8}), _x_th_8);
        [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{0}), _x_th_9);
        [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{12}), _x_th_10);
        return xa_be_x64_emit(al_list(int64_t{23}, int64_t{11}, int64_t{0}), _x_th_11);
      }
    }();
    const auto st4 = [&]() -> AlVal {
      if (al_truthy(imm_oob)) {
        return st3;
      } else {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{13}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "a", lslow), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, int64_t{12}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{12}, int64_t{11}), _x_th_4);
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_5);
      }
    }();
    const auto st5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_cold(al_list(int64_t{0}, lslow), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_csp_saves_cold(saves, fr, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_cold(al_list(int64_t{2}, int64_t{7}, int64_t{5}, tmp0), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_cold(al_list(int64_t{9}, "rt_alloc"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit_csp_restores_cold(saves, fr, _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit_cold(al_list(int64_t{2}, int64_t{1}, int64_t{5}, tmp1), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit_cold(al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_7);
      return xa_be_x64_emit_cold(al_list(int64_t{7}, ldone), _x_th_8);
    }();
    const auto st6 = xa_be_x64_emit(al_list(int64_t{0}, ldone), st5);
    if (!al_truthy(fill_p)) {
      return xa_be_x64_store_gpr(dst_xloc, int64_t{0}, st6);
    } else {
      return xa_be_x64_emit_alloc_fill_post(
        dst_xloc,
        op_hdr,
        val_fill_p,
        tmp0,
        tmp1,
        tmp2,
        tmp3,
        fill_slot,
        fill_stage_off,
        st6
      );
    }
  }
}

/// Fill the freshly-bumped object's body [rax+8 .. rax+size-8] from `fill-slot`, then (when fill is a heap val)
/// emit an rt_rem_slot write-barrier loop so an old-gen or arena-rooted allocation remains sound.
[[nodiscard]] AlVal xa_be_x64_emit_alloc_fill_post(auto dst_xloc, auto op_hdr, auto val_fill_p, auto tmp0, auto tmp1, auto tmp2, auto tmp3, auto fill_slot, auto fill_stage_off, auto st6) {
  const auto lloop_r = xa_be_x64_new_lbl(".Lalfill_", st6);
  const auto lloop = al_head(lloop_r);
  const auto lfend_r = xa_be_x64_new_lbl(".Lalfdn_", al_tail(lloop_r));
  const auto lfend = al_head(lfend_r);
  const auto st7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lfend_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{1}, int64_t{5}, tmp0), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{2}, int64_t{5}, fill_slot), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{8}, int64_t{0}, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{9}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{23}, int64_t{9}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{0}, lloop), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{8}, int64_t{9}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lfend), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{8}, int64_t{0}, int64_t{2}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{8}, int64_t{8}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{7}, lloop), _x_th_11);
    return xa_be_x64_emit(al_list(int64_t{0}, lfend), _x_th_12);
  }();
  if ((!al_truthy(val_fill_p)) ||
    (al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")) &&
      (!(al_truthy(xa_air_v_hdr_kind_has_val_p(al_mod(xa_air_v_op_arg1(op_hdr), int64_t{256}))))))) {
    return xa_be_x64_store_gpr(dst_xloc, int64_t{0}, st7);
  } else {
    return xa_be_x64_emit_alloc_fill_wb(dst_xloc, op_hdr, tmp1, tmp2, tmp3, fill_stage_off, st7);
  }
}

/// When the fill value is a heap val and the allocation is old-gen (rt_alloc_large) or arena-rooted,
/// walk the filled slots emitting rt_rem_slot write barriers to keep remembered sets sound.
[[nodiscard]] AlVal xa_be_x64_emit_alloc_fill_wb(auto dst_xloc, auto op_hdr, auto tmp1, auto tmp2, auto tmp3, auto fill_stage_off, auto st7) {
  const auto lwb_r = xa_be_x64_new_lbl(".Lalwb_", st7);
  const auto lwb = al_head(lwb_r);
  const auto lwbn_r = xa_be_x64_new_lbl(".Lalwbn_", al_tail(lwb_r));
  const auto lwbn = al_head(lwbn_r);
  const auto lwbdn_r = xa_be_x64_new_lbl(".Lalwbdn_", al_tail(lwbn_r));
  const auto lwbdn = al_head(lwbdn_r);
  const auto lskip_r = xa_be_x64_new_lbl(".Lalwbsk_", al_tail(lwbdn_r));
  const auto lskip = al_head(lskip_r);
  const auto wb_start = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")) &&
      (al_mod(xa_air_v_op_arg1(op_hdr), int64_t{256}) == int64_t{104})) {
      return int64_t{16};
    } else {
      return int64_t{8};
    }
  }();
  const auto st8 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lskip_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{2}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "e", lskip), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{7}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{5}, "e", lskip), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{8}, int64_t{16}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{24}, int64_t{11}, int64_t{8}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{8}, int64_t{32}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{8}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lwb), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lwb), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{7}, lskip), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{0}, lwb), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{0}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{8}, int64_t{0}, wb_start), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp2, int64_t{8}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp3, int64_t{9}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_be_x64_emit(al_list(int64_t{0}, lwbn), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{8}, int64_t{5}, tmp2), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{9}, int64_t{5}, tmp3), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{8}, int64_t{9}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lwbdn), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{7}, int64_t{8}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{6}, int64_t{5}, fill_stage_off), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = xa_be_x64_emit(al_list(int64_t{9}, "rt_rem_slot"), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{8}, int64_t{5}, tmp2), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{8}, int64_t{8}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp2, int64_t{8}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = xa_be_x64_emit(al_list(int64_t{7}, lwbn), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = xa_be_x64_emit(al_list(int64_t{0}, lwbdn), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{0}, int64_t{5}, tmp1), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = xa_be_x64_emit(al_list(int64_t{0}, lskip), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_36);
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, fill_stage_off, int64_t{11}), _x_th_37);
  }();
  return xa_be_x64_store_gpr(dst_xloc, int64_t{0}, st8);
}

/// Populate a newly allocated closure's captured environment slots via rt_rem_slot write barriers.
[[nodiscard]] AlVal xa_be_x64_emit_fill_clo_env(auto envs, auto idx, auto fr, auto st) {
  if (al_is_null(envs)) {
    return st;
  } else {
    const auto clo_off = xa_be_x64_stage_slot_off(fr, int64_t{0});
    const auto env_off = xa_be_x64_stage_slot_off(fr, al_fx_add(idx, int64_t{1}));
    const auto slot_off = al_fx_add(int64_t{36}, al_fx_mul(int64_t{8}, idx));
    return xa_be_x64_emit_fill_clo_env(
      al_tail(envs),
      al_fx_add(idx, int64_t{1}),
      fr,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{7}, int64_t{5}, clo_off), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{7}, int64_t{7}, slot_off), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{6}, int64_t{5}, env_off), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{9}, "rt_rem_slot"), _x_th_4);
      }()
    );
  }
}

/// Store argument operands sequentially into GC-rooted staging slots before a safepoint call.
[[nodiscard]] AlVal xa_be_x64_stage_args_loop(auto args, auto idx, auto base_slot, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else {
    const auto off = xa_be_x64_gc_slot_off(al_fx_add(base_slot, idx));
    return xa_be_x64_stage_args_loop(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      base_slot,
      loc_map,
      vmap,
      fr,
      data_map,
      xa_be_x64_move_op_to_xloc(
        al_cons(al_sym("mem"), off),
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      )
    );
  }
}

/// Stage arguments `a0..a{k-1}` in reverse GC-slot order so [argv_ptr + 8*j] is ascending!
[[nodiscard]] AlVal xa_be_x64_stage_argv_loop(auto args, auto j, auto argc, auto fr, auto loc_map, auto vmap, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else {
    const auto off = xa_be_x64_gc_slot_off(al_fx_add(xa_be_x64_fr_stage_start(fr), al_fx_sub(al_fx_sub(argc, int64_t{1}), j)));
    return xa_be_x64_stage_argv_loop(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      argc,
      fr,
      loc_map,
      vmap,
      data_map,
      xa_be_x64_move_op_to_xloc(
        al_cons(al_sym("mem"), off),
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      )
    );
  }
}

/// Overwrite used GC staging slots with tagged nil (7) after a call so dead pointers are not retained.
[[nodiscard]] AlVal xa_be_x64_scrub_stage_slots(auto cnt, auto fr, auto st) {
  if (cnt <= int64_t{0}) {
    return st;
  } else if (cnt == int64_t{1}) {
    return xa_be_x64_emit(
      al_list(int64_t{142}, int64_t{5}, xa_be_x64_stage_slot_off(fr, int64_t{0}), int64_t{7}),
      st
    );
  } else {
    const auto st1 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{7}), st);
    return xa_be_x64_scrub_stage_slots_loop(int64_t{0}, cnt, fr, st1);
  }
}

/// Tail-recursive loop storing tagged nil (r11=7) into each staged GC slot.
[[nodiscard]] AlVal xa_be_x64_scrub_stage_slots_loop(auto idx, auto cnt, auto fr, auto st) {
  if (idx >= cnt) {
    return st;
  } else {
    const auto off = xa_be_x64_stage_slot_off(fr, idx);
    return xa_be_x64_scrub_stage_slots_loop(
      al_fx_add(idx, int64_t{1}),
      cnt,
      fr,
      xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, off, int64_t{11}), st)
    );
  }
}

/// Lower h.clo.new: load static closure pointer (tag 4) when 0 captures, else stage captures,
/// allocate via rt_alloc_clo, fill env slots with write barriers, and scrub staging slots.
[[nodiscard]] AlVal xa_be_x64_emit_clo_new(auto dst_xloc, auto args, auto fn_lbl_map, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto fname = xa_air_v_callee_name(args);
  const auto envs = al_tail(args);
  const auto nenv = xa_list_len(envs);
  if (nenv == int64_t{0}) {
    const auto clbl = xa_be_x64_clo_lbl(fname, fn_lbl_map);
    if (al_is_null(clbl)) {
      throw std::runtime_error(al_str(al_cat("Unknown builtin closure: ", fname)));
    } else {
      const auto r_d = al_if((xa_be_x64_op_gpr_id(dst_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(dst_xloc); }, [&]() { return int64_t{11}; });
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, r_d, clbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{11}, r_d, int64_t{4}), _x_th_2);
      return xa_be_x64_store_gpr(dst_xloc, r_d, _x_th_3);
    }
  } else {
    const auto flbl = xa_be_x64_fn_lbl(fname, fn_lbl_map);
    const auto fh = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
    const auto arity = al_if(al_is_null(fh), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, fh); });
    const auto clo_off = xa_be_x64_stage_slot_off(fr, int64_t{0});
    const auto st1 = xa_be_x64_stage_args_loop(
      envs,
      int64_t{1},
      xa_be_x64_fr_stage_start(fr),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, int64_t{7}, flbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{6}, arity), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{2}, nenv), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{1}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{9}, "rt_alloc_clo"), _x_th_5);
      return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, clo_off, int64_t{0}), _x_th_6);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fill_clo_env(envs, int64_t{0}, fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_gpr(al_cons(al_sym("mem"), clo_off), int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_scrub_stage_slots(al_fx_add(int64_t{1}, nenv), fr, _x_th_3);
    return xa_be_x64_store_gpr(dst_xloc, int64_t{0}, _x_th_4);
  }
}

/// Direct fixed-arg call setup (a0..a5 -> rdi..r9, xmm0..xmm7, overflow -> gs:[512..])
[[nodiscard]] AlVal xa_be_x64_split_call_args(auto args, auto gidx, auto fidx, auto eidx, auto vmap, auto valtbl, auto loc_map, auto reg_pairs, auto imm_regs, auto extras) {
  if (al_is_null(args)) {
    if (eidx > int64_t{1024}) {
      throw std::runtime_error(al_str(al_cat("x64 call extra-args overflow: max 1024 qwords, got ", al_str(eidx))));
    } else {
      return al_list(al_reverse(reg_pairs), al_reverse(imm_regs), al_reverse(extras), eidx);
    }
  } else {
    const auto op = al_head(args);
    const auto tag = xa_air_v_op_tag(op);
    const auto oty = xa_air_v_op_type(op, valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto simd_p = al_eq(rk, al_sym("simd"));
    const auto targs = sexp("rdi", "rsi", "rdx", "rcx", "r8", "r9");
    const auto tfp = sexp("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7");
    if (al_truthy(fp_or_simd)) {
      if (al_truthy(xa_air_int_fp_arg_reg_p(nullptr, fidx))) {
        const auto dst_reg = al_nth(fidx, tfp);
        if (al_eq(tag, al_sym("var"))) {
          const auto loc0 = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
          const auto loc = al_if((al_truthy(simd_p) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
          return xa_be_x64_split_call_args(
            al_tail(args),
            gidx,
            al_fx_add(fidx, int64_t{1}),
            eidx,
            vmap,
            valtbl,
            loc_map,
            al_cons(al_cons(dst_reg, loc), reg_pairs),
            imm_regs,
            extras
          );
        } else {
          return xa_be_x64_split_call_args(
            al_tail(args),
            gidx,
            al_fx_add(fidx, int64_t{1}),
            eidx,
            vmap,
            valtbl,
            loc_map,
            reg_pairs,
            al_cons(al_cons(dst_reg, op), imm_regs),
            extras
          );
        }
      } else if (!(al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk)))) {
        throw std::runtime_error(al_str(al_cat("x64 call extra-args overflow at slot ", al_str(eidx))));
      } else {
        return xa_be_x64_split_call_args(
          al_tail(args),
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, (al_truthy(simd_p) ? int64_t{2} : int64_t{1})),
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          imm_regs,
          al_cons(al_list(eidx, rk, op), extras)
        );
      }
    } else if (gidx < int64_t{6}) {
      const auto dst_reg = al_nth(gidx, targs);
      if (al_eq(tag, al_sym("var"))) {
        const auto loc = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_x64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          eidx,
          vmap,
          valtbl,
          loc_map,
          al_cons(al_cons(dst_reg, loc), reg_pairs),
          imm_regs,
          extras
        );
      } else {
        return xa_be_x64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          eidx,
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          al_cons(al_cons(dst_reg, op), imm_regs),
          extras
        );
      }
    } else {
      if (!(al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, al_sym("gpr"))))) {
        throw std::runtime_error(al_str(al_cat("x64 call extra-args overflow at slot ", al_str(eidx))));
      } else {
        return xa_be_x64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          al_fx_add(eidx, int64_t{1}),
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          imm_regs,
          al_cons(al_list(eidx, al_sym("gpr"), op), extras)
        );
      }
    }
  }
}

/// Spill >6 GPR / >8 XMM call arguments into gs:[512..] and publish the qword count in gs:[200].
[[nodiscard]] AlVal xa_be_x64_store_extra_call_args(auto extras, auto n_qwords, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(extras)) {
    return st;
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_store_extra_call_args_loop(
      extras,
      int64_t{0},
      int64_t{0},
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    return xa_be_x64_emit(al_list(int64_t{150}, int64_t{200}, n_qwords), _x_th_2);
  }
}

/// Store each overflow call argument into its gs:[512 + 8*idx] slot without clobbering saved t0.
[[nodiscard]] AlVal xa_be_x64_store_extra_call_args_loop(auto extras, auto t0, auto tmp0, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(extras)) {
    return st;
  } else {
    const auto it = al_head(extras);
    const auto eidx = al_nth(int64_t{0}, it);
    const auto rk = al_nth(int64_t{1}, it);
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))) {
        return nullptr;
      } else {
        throw std::runtime_error(al_str(al_cat("x64 call extra-args overflow at slot ", al_str(eidx))));
      }
    }();
    const auto op = al_nth(int64_t{2}, it);
    const auto off = al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, eidx));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(rk, al_sym("simd"))) {
        const auto tx = xa_be_x64_pick_xmm_temp(fr, nullptr);
        const auto tmp1 = xa_be_x64_fr_tmp1(fr);
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp1, tx), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm(op, tx, loc_map, vmap, fr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{0}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{11}, off, tx), _x_th_4);
        return xa_be_x64_emit(al_list(int64_t{97}, tx, int64_t{5}, tmp1), _x_th_5);
      } else if (al_eq(rk, al_sym("fp"))) {
        const auto v_var_p = al_eq(xa_air_v_op_tag(op), al_sym("var"));
        const auto vxloc = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr); }, [&]() { return nullptr; });
        const auto vx = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_xmm_id(vxloc); }, [&]() { return int64_t{-1}; });
        if (vx >= int64_t{0}) {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{80}, int64_t{11}, vx), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{71}, off, int64_t{11}), _x_th_2);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{71}, off, int64_t{11}), _x_th_2);
        }
      } else {
        const auto v_var_p = al_eq(xa_air_v_op_tag(op), al_sym("var"));
        const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
        if (vg >= int64_t{0}) {
          return xa_be_x64_emit(al_list(int64_t{71}, off, vg), st);
        } else {
          const auto imm32 = xa_be_x64_const_i32_if_ok(op, nullptr, data_map);
          if (!al_is_null(imm32)) {
            return xa_be_x64_emit(al_list(int64_t{150}, off, imm32), st);
          } else {
            [[maybe_unused]] const auto _x_th_1 = st;
            [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
            return xa_be_x64_emit(al_list(int64_t{71}, off, int64_t{11}), _x_th_2);
          }
        }
      }
    }();
    return xa_be_x64_store_extra_call_args_loop(
      al_tail(extras),
      t0,
      tmp0,
      loc_map,
      vmap,
      fr,
      data_map,
      st1
    );
  }
}

/// Materialize immediate GPR and XMM call arguments after register-to-register parcopies complete.
[[nodiscard]] AlVal xa_be_x64_load_imm_call_args(auto imm_regs, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(imm_regs)) {
    return st;
  } else {
    const auto it = al_head(imm_regs);
    const auto rname = al_head(it);
    const auto op = al_tail(it);
    const auto gid = xa_be_x64_gpr_id(rname);
    if (gid >= int64_t{0}) {
      return xa_be_x64_load_imm_call_args(
        al_tail(imm_regs),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_x64_load_const_reg(op, gid, nullptr, data_map, st)
      );
    } else {
      const auto xid = xa_be_x64_xmm_id(rname);
      return xa_be_x64_load_imm_call_args(
        al_tail(imm_regs),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_x64_load_op_xmm(op, xid, loc_map, vmap, fr, data_map, st)
      );
    }
  }
}

/// Set up all arguments for a fixed-arity direct call: overflow args to gs:[512..],
/// cycle-free register parcopy into rdi..r9 / xmm0..xmm7, then immediate loads.
[[nodiscard]] AlVal xa_be_x64_emit_fixed_args_setup(auto args, auto extra_pairs, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto sp = xa_be_x64_split_call_args(
    args,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    vmap,
    valtbl,
    loc_map,
    nullptr,
    nullptr,
    nullptr
  );
  const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), extra_pairs);
  const auto imm_regs = al_nth(int64_t{1}, sp);
  const auto extras = al_nth(int64_t{2}, sp);
  const auto n_qwords = al_nth(int64_t{3}, sp);
  const auto st1 = xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st);
  const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(reg_pairs, fr); });
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("Call parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
  }
}

/// Receive 1 or multiple return values into dsts
/// Map multi-value return index 0..3 to its x86-64 return GPR (rax, rdx, rcx, r8).
[[nodiscard]] AlVal xa_be_x64_mv_reg_for_idx(auto i) {
  const auto xar_case_k = i;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "rax";
      }
      case int64_t{1}:
      {
        return "rdx";
      }
      case int64_t{2}:
      {
        return "rcx";
      }
      case int64_t{3}:
      {
        return "r8";
      }
      default: break;
    }
  }
  return nullptr;
}

/// Fill live excess multi-value destination slots with tagged nil when a callee returned a single value.
[[nodiscard]] AlVal xa_be_x64_emit_recv_fill_nil_xlocs(auto xlocs, auto lives, auto st) {
  if (al_is_null(xlocs) || al_is_null(lives)) {
    return st;
  } else {
    return xa_be_x64_emit_recv_fill_nil_xlocs(
      al_tail(xlocs),
      al_tail(lives),
      [&]() -> AlVal {
        if (al_truthy(al_head(lives))) {
          return xa_be_x64_store_const_xloc(
            al_head(xlocs),
            al_list(al_sym("imm-nil")),
            nullptr,
            nullptr,
            st
          );
        } else {
          return st;
        }
      }()
    );
  }
}

/// Build parallel-copy pairs moving secondary return values (rdx, rcx, r8) into live destinations.
[[nodiscard]] AlVal xa_be_x64_mv_build_parcopy_123(auto raw_locs, auto lives, auto idx, auto acc) {
  if (al_is_null(raw_locs) || al_is_null(lives) || (idx >= int64_t{4})) {
    return al_reverse(acc);
  } else if (al_truthy(al_head(lives))) {
    return xa_be_x64_mv_build_parcopy_123(
      al_tail(raw_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_head(raw_locs), xa_be_x64_mv_reg_for_idx(idx)), acc)
    );
  } else {
    return xa_be_x64_mv_build_parcopy_123(
      al_tail(raw_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      acc
    );
  }
}

/// Bounds-check multi-value return index >=4 against the 4-qword thread-context mv-roots area (TC 232..263).
[[nodiscard]] AlVal xa_be_x64_mv_off_ok_p(auto idx) {
  return (al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{4}))) < int64_t{264});
}

/// Verify FP/SIMD return count fits within the 8 XMM return registers (xmm0..xmm7).
[[nodiscard]] AlVal xa_be_x64_fp_ret_count_ok_p(auto n) {
  return (n <= int64_t{8});
}

/// Receive multi-value return slots 4..7 from gs:[232..256], clamping missing values to nil via mv-count.
[[nodiscard]] AlVal xa_be_x64_emit_recv_mv_extra_4plus(auto xlocs, auto lives, auto idx, auto fr, auto st) {
  if (al_is_null(xlocs) || al_is_null(lives)) {
    return st;
  } else if (!al_truthy(xa_be_x64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else if (!al_truthy(al_head(lives))) {
    return xa_be_x64_emit_recv_mv_extra_4plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      fr,
      st
    );
  } else {
    const auto xloc = al_head(xlocs);
    const auto tmp1 = xa_be_x64_fr_tmp1(fr);
    const auto gs_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{4})));
    const auto lnil_r = xa_be_x64_new_lbl(".Lmv4n_", st);
    const auto lnil = al_head(lnil_r);
    const auto ldone_r = xa_be_x64_new_lbl(".Lmv4d_", al_tail(lnil_r));
    const auto ldone = al_head(ldone_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp1), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, idx), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{5}, "le", lnil), _x_th_3);
    }();
    const auto st2 = [&]() -> AlVal {
      if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_x64_emit(al_list(int64_t{70}, al_tail(xloc), gs_off), st1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, gs_off), _x_th_1);
        return xa_be_x64_store_gpr(xloc, int64_t{11}, _x_th_2);
      }
    }();
    const auto st3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{0}, lnil), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, _x_th_3);
      return xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_4);
    }();
    return xa_be_x64_emit_recv_mv_extra_4plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      fr,
      st3
    );
  }
}

/// Advance past the first n elements of a list (used to slice return destinations 4+).
[[nodiscard]] AlVal xa_be_x64_drop_first_n(auto xs, auto n) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return xs;
  } else {
    return xa_be_x64_drop_first_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Cycle-free multi-value GPR receiver (shared by call return & catch handler entry!):
/// Expects raw RA locations (`ra-locs`), resolved x64 locations (`xlocs`), and `live-flags` (len >= 2).
[[nodiscard]] AlVal xa_be_x64_emit_mv_gpr_recv_core(auto ra_locs, auto xlocs, auto live_flags, auto fr, auto skip_clear_marker_p, auto st) {
  const auto n = xa_list_len(xlocs);
  const auto lsng_r = xa_be_x64_new_lbl(".Lmvsng_", st);
  const auto lsng = al_head(lsng_r);
  const auto ldone_r = xa_be_x64_new_lbl(".Lmvdon_", al_tail(lsng_r));
  const auto ldone = al_head(ldone_r);
  const auto xloc0 = al_head(xlocs);
  const auto live0 = al_head(live_flags);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto pairs123 = xa_be_x64_mv_build_parcopy_123(
    al_tail(ra_locs),
    al_tail(live_flags),
    int64_t{1},
    nullptr
  );
  const auto movs123 = al_if(al_is_null(pairs123), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(pairs123, "r11"); });
  const auto st0 = al_tail(ldone_r);
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{224}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{11}, int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lsng), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{1}), _x_th_8);
    return xa_be_x64_emit(al_list(int64_t{76}, "le", int64_t{2}, int64_t{0}), _x_th_9);
  }();
  const auto st2 = [&]() -> AlVal {
    if (n >= int64_t{3}) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{2}), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{76}, "le", int64_t{1}, int64_t{0}), _x_th_2);
    } else {
      return st1;
    }
  }();
  const auto st3 = [&]() -> AlVal {
    if (n >= int64_t{4}) {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{3}), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{76}, "le", int64_t{8}, int64_t{0}), _x_th_2);
    } else {
      return st2;
    }
  }();
  const auto st4 = [&]() -> AlVal {
    if (al_is_pair(movs123) && al_eq(al_head(movs123), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("MV recv parcopy error: ", al_nth(int64_t{1}, movs123))));
    } else {
      return xa_be_x64_emit_parcopy_movs(movs123, fr, st3);
    }
  }();
  const auto rest4 = xa_be_x64_drop_first_n(xlocs, int64_t{4});
  const auto rest4_l = xa_be_x64_drop_first_n(live_flags, int64_t{4});
  const auto st4b = xa_be_x64_emit_recv_mv_extra_4plus(rest4, rest4_l, int64_t{4}, fr, st4);
  const auto st4c = [&]() -> AlVal {
    if (al_truthy(live0)) {
      [[maybe_unused]] const auto _x_th_1 = st4b;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, tmp0), _x_th_1);
      return xa_be_x64_store_gpr(xloc0, int64_t{11}, _x_th_2);
    } else {
      return st4b;
    }
  }();
  const auto st4d = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st4c;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{0}, lsng), _x_th_2);
  }();
  const auto st4e = al_if(al_truthy(live0), [&]() { return xa_be_x64_store_gpr(xloc0, int64_t{0}, st4d); }, [&]() { return st4d; });
  const auto st5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st4e;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_recv_fill_nil_xlocs(al_tail(xlocs), al_tail(live_flags), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_2);
  }();
  if (al_truthy(skip_clear_marker_p)) {
    return st5;
  } else {
    [[maybe_unused]] const auto _x_th_1 = st5;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{71}, int64_t{224}, int64_t{11}), _x_th_2);
  }
}

/// Check whether a named AIR vreg has a live RA interval (used to skip storing dead results).
[[nodiscard]] AlVal xa_be_x64_vname_live_p(auto vname, auto vmap, auto live_m) {
  const auto vid = xa_air_ra_vmap_get(vmap, vname);
  return al_and((!al_is_null(vid)), [&]() -> AlVal { return xa_be_x64_live_vid_p(live_m, vid); });
}

/// Partition call return destinations into GPR return lanes and xmm0..xmm7 FP/SIMD parcopy pairs.
[[nodiscard]] AlVal xa_be_x64_split_recv_dsts(auto dsts, auto loc_map, auto vmap, auto fr, auto fidx, auto gpr_ra, auto gpr_xl, auto gpr_live, auto fp_pairs) {
  if (al_is_null(dsts)) {
    return al_list(
      al_reverse(gpr_ra),
      al_reverse(gpr_xl),
      al_reverse(gpr_live),
      al_reverse(fp_pairs)
    );
  } else {
    const auto d = al_head(dsts);
    const auto dname = xa_air_v_dst_name(d);
    const auto dty = xa_air_v_dst_type(d);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto vid = xa_air_ra_vmap_get(vmap, dname);
    const auto live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid);
    const auto loc0 = al_get(loc_map, vid);
    const auto loc = al_if((al_eq(rk, al_sym("simd")) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
    const auto tfp = sexp("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7");
    if (al_truthy(fp_or_simd)) {
      if (!(al_truthy(xa_be_x64_fp_ret_count_ok_p(al_fx_add(fidx, int64_t{1}))))) {
        throw std::runtime_error(al_str(al_cat("x64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", al_str(fidx))));
      } else {
        const auto np = al_if(al_truthy(live_p), [&]() { return al_cons(al_cons(loc, al_nth(fidx, tfp)), fp_pairs); }, [&]() { return fp_pairs; });
        return xa_be_x64_split_recv_dsts(
          al_tail(dsts),
          loc_map,
          vmap,
          fr,
          al_fx_add(fidx, int64_t{1}),
          gpr_ra,
          gpr_xl,
          gpr_live,
          np
        );
      }
    } else {
      return xa_be_x64_split_recv_dsts(
        al_tail(dsts),
        loc_map,
        vmap,
        fr,
        fidx,
        al_cons(loc, gpr_ra),
        al_cons(xa_be_x64_resolve_loc(loc, fr), gpr_xl),
        al_cons(live_p, gpr_live),
        fp_pairs
      );
    }
  }
}

/// Lower single- or multi-value call return reception across both XMM and GPR/TC return lanes.
[[nodiscard]] AlVal xa_be_x64_emit_recv_results(auto dsts, auto loc_map, auto vmap, auto fr, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto sp = xa_be_x64_split_recv_dsts(
      dsts,
      loc_map,
      vmap,
      fr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto gpr_ra = al_nth(int64_t{0}, sp);
    const auto gpr_xl = al_nth(int64_t{1}, sp);
    const auto gpr_live = al_nth(int64_t{2}, sp);
    const auto fp_pairs = al_nth(int64_t{3}, sp);
    const auto fp_movs = al_if(al_is_null(fp_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(fp_pairs, fr); });
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("Recv FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
      } else {
        return xa_be_x64_emit_parcopy_movs(fp_movs, fr, st);
      }
    }();
    const auto ng = xa_list_len(gpr_xl);
    if (ng == int64_t{0}) {
      return st1;
    } else if (ng == int64_t{1}) {
      if (al_truthy(al_head(gpr_live))) {
        return xa_be_x64_store_gpr(al_head(gpr_xl), int64_t{0}, st1);
      } else {
        return st1;
      }
    } else {
      return xa_be_x64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, nullptr, st1);
    }
  }
}

/// True when no destination in `dsts` has a use (operand of any instruction, terminator or edge copy).
[[nodiscard]] AlVal xa_be_x64_dsts_unused_p(auto dsts, auto use_cnt_m) {
  if (al_is_null(dsts)) {
    return true;
  } else if (!(al_is_null(xa_be_x64_use_cnt(use_cnt_m, xa_air_v_dst_name(al_head(dsts)))))) {
    return nullptr;
  } else {
    return xa_be_x64_dsts_unused_p(al_tail(dsts), use_cnt_m);
  }
}

/// Destinations a call must receive: a multi-result call whose results after the first are never used receives only
/// its first result (no MV-marker pre-clear, check or nil fill); `xa-be-x64-mv-post-clear` then clears the marker.
[[nodiscard]] AlVal xa_be_x64_mv_live_dsts(auto dsts, auto use_cnt_m) {
  if (al_is_pair(dsts) &&
    al_is_pair(al_tail(dsts)) &&
    al_truthy(xa_be_x64_dsts_unused_p(al_tail(dsts), use_cnt_m))) {
    return al_list(al_head(dsts));
  } else {
    return dsts;
  }
}

/// After a call whose unused extra results were dropped, clear gs:[224] so no MV marker the callee published
/// outlives the call site (the same final marker state as the full MV receive sequence).
[[nodiscard]] AlVal xa_be_x64_mv_post_clear(auto dsts, auto rdsts, auto st) {
  if (xa_list_len(dsts) > xa_list_len(rdsts)) {
    return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st);
  } else {
    return st;
  }
}

/// Receive an `mv-exact` call's results (xa-air-l-exact-mv-loop): rax/rdx/rcx/r8 by one parallel copy, 4..7 from
/// gs:[232..256], no marker/count check or nil fill; then clear the marker as after any MV receive.
[[nodiscard]] AlVal xa_be_x64_emit_recv_exact(auto dsts, auto loc_map, auto vmap, auto fr, auto st) {
  const auto sp = xa_be_x64_split_recv_dsts(
    dsts,
    loc_map,
    vmap,
    fr,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto gpr_ra = al_nth(int64_t{0}, sp);
  const auto gpr_xl = al_nth(int64_t{1}, sp);
  const auto gpr_live = al_nth(int64_t{2}, sp);
  const auto fp_pairs = al_nth(int64_t{3}, sp);
  const auto fp_movs = al_if(al_is_null(fp_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(fp_pairs, fr); });
  const auto st1 = [&]() -> AlVal {
    if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("Recv FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
    } else {
      return xa_be_x64_emit_parcopy_movs(fp_movs, fr, st);
    }
  }();
  const auto pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, int64_t{0}, nullptr);
  const auto movs = al_if(al_is_null(pairs), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(pairs, "r11"); });
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("MV exact recv parcopy error: ", al_nth(int64_t{1}, movs))));
    } else {
      return xa_be_x64_emit_parcopy_movs(movs, fr, st1);
    }
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_recv_exact_4plus(
    xa_be_x64_drop_first_n(gpr_xl, int64_t{4}),
    xa_be_x64_drop_first_n(gpr_live, int64_t{4}),
    int64_t{4},
    _x_th_1
  );
  return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_2);
}

/// Load exact-MV results 4..7 from the thread-context mv-roots area gs:[232..256] into their live destinations.
[[nodiscard]] AlVal xa_be_x64_emit_recv_exact_4plus(auto xlocs, auto lives, auto idx, auto st) {
  if (al_is_null(xlocs) || al_is_null(lives)) {
    return st;
  } else if (!al_truthy(xa_be_x64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else if (!al_truthy(al_head(lives))) {
    return xa_be_x64_emit_recv_exact_4plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      st
    );
  } else {
    const auto xloc = al_head(xlocs);
    const auto gs_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{4})));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_x64_emit(al_list(int64_t{70}, al_tail(xloc), gs_off), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, gs_off), _x_th_1);
        return xa_be_x64_store_gpr(xloc, int64_t{11}, _x_th_2);
      }
    }();
    return xa_be_x64_emit_recv_exact_4plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      st1
    );
  }
}

/// Return true when all closure-call arguments are GPR/val (eligible for the inline direct-call fast path).
[[nodiscard]] AlVal xa_be_x64_args_all_gpr_p(auto args, auto valtbl) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto oty = xa_air_v_op_type(al_head(args), valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return nullptr;
    } else {
      return xa_be_x64_args_all_gpr_p(al_tail(args), valtbl);
    }
  }
}

/// Lower call.clo / h.mv.call: inline tag-4 + arity check with direct indirect call for <=6 GPR args,
/// falling back to GC-staged argv + rt_call_clo for variadic, mismatched, or multi-value calls.
[[nodiscard]] AlVal xa_be_x64_emit_call_clo(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  const auto op_clo = al_head(args);
  const auto cargs = al_tail(args);
  const auto argc = xa_list_len(cargs);
  if ((argc <= int64_t{6}) &&
    (xa_list_len(dsts) <= int64_t{1}) &&
    al_truthy(xa_be_x64_args_all_gpr_p(cargs, valtbl))) {
    const auto lslow_r = xa_be_x64_new_lbl(".Lccslw_", st);
    const auto lslow = al_head(lslow_r);
    const auto ldone_r = xa_be_x64_new_lbl(".Lccdn_", al_tail(lslow_r));
    const auto ldone = al_head(ldone_r);
    const auto st0 = al_tail(ldone_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        op_clo,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{7}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{4}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lslow), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_load_op_gpr(
        op_clo,
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_5
      );
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, argc), _x_th_7);
      return xa_be_x64_emit(al_list(int64_t{5}, "ne", lslow), _x_th_8);
    }();
    const auto clo_pair = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return al_list(al_cons("r10", al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))); }, [&]() { return nullptr; });
    const auto st2 = xa_be_x64_emit_fixed_args_setup(
      cargs,
      clo_pair,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      st1
    );
    const auto st3 = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return st2; }, [&]() { return xa_be_x64_load_op_gpr(op_clo, int64_t{10}, loc_map, vmap, fr, nullptr, data_map, st2); });
    const auto st4 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{59}, int64_t{11}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_3);
    }();
    const auto st5a = xa_be_x64_stage_argv_loop(
      cargs,
      int64_t{0},
      argc,
      fr,
      loc_map,
      vmap,
      data_map,
      al_list(
        al_cons(al_list(int64_t{0}, lslow), al_nth(int64_t{1}, st4)),
        al_nth(int64_t{0}, st4),
        al_nth(int64_t{2}, st4)
      )
    );
    const auto st5b = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st5a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_clo, int64_t{7}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{6}, argc), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{2}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{2}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{9}, "rt_call_clo"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_scrub_stage_slots(argc, fr, _x_th_5);
      return xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_6);
    }();
    const auto st5 = al_list(al_nth(int64_t{1}, st5b), al_nth(int64_t{0}, st5b), al_nth(int64_t{2}, st5b));
    return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st5);
  } else {
    const auto st0 = al_if((xa_list_len(dsts) > int64_t{1}), [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st); }, [&]() { return st; });
    const auto st1 = xa_be_x64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, st0);
    const auto st2 = xa_be_x64_load_op_gpr(op_clo, int64_t{7}, loc_map, vmap, fr, nullptr, data_map, st1);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{6}, argc), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
        al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{2}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{2}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
        _x_th_2
      );
      return xa_be_x64_emit(al_list(int64_t{9}, "rt_call_clo"), _x_th_3);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_scrub_stage_slots(argc, fr, _x_th_1);
    return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, _x_th_2);
  }
}

/// Nursery-window half of the inline TC-window probes: `ro >=u gs:[16]` (nursery-start) and `ro >=u gs:[65488]`
/// (arena-base) else jump to `lmiss`, then `cmp ro, r13` (the pinned nursery end) taking `j<last-cc> last-lbl`. Reads
/// only clean TC slots and clobbers r10 and RFLAGS.
// local
[[nodiscard]] AlVal xa_be_x64_emit_nursery_win(auto ro, auto lmiss, auto last_cc, auto last_lbl, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{16}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{22}, ro, int64_t{10}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "b", lmiss), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{65488}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{22}, ro, int64_t{10}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{5}, "b", lmiss), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{22}, ro, int64_t{13}), _x_th_7);
  return xa_be_x64_emit(al_list(int64_t{5}, last_cc, last_lbl), _x_th_8);
}

/// Out-of-line slow half of x86-64 `rt_w1d_vec_writable`: calls shared leaf `rt_x64_wr_slow(r10=obj) -> r10=0|1`
/// (checks no-arena, sandbox 0|3, writable old space, or exclusive non-frozen leaf slab; clobbers r10/r11/RFLAGS).
// local
[[nodiscard]] AlVal xa_be_x64_emit_old_win(auto ro, auto lno, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{10}, ro), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{9}, "rt_x64_wr_slow"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{10}, int64_t{10}), _x_th_3);
  return xa_be_x64_emit(al_list(int64_t{5}, "e", lno), _x_th_4);
}

/// Lower call.rt using either GC-staged (argc, argv) for variadic runtime entries or fixed SysV setup.
/// Inline x86-64 fast path for `call.rt rt_w1d_in_nursery(obj) -> i64`: tests
/// `obj >=u gs:[16]` (nursery-start), `obj >=u gs:[65488]` (arena-base), and
/// `obj <u r13` (pinned heap limit == nursery-end) using only clean TC slots
/// (`xav-tc-clean-p`) and scratch regs r10/r11 (zero call, zero XMM/GPR spills).
// local
[[nodiscard]] AlVal xa_be_x64_emit_in_nursery(auto d0, auto op_obj, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
  const auto dg = xa_be_x64_op_gpr_id(dloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
  const auto lno_r = xa_be_x64_new_lbl(".Linn_", st);
  const auto lno = al_head(lno_r);
  const auto ldn_r = xa_be_x64_new_lbl(".Lind_", al_tail(lno_r));
  const auto ldn = al_head(ldn_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
    op_obj,
    int64_t{11},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_nursery_win(int64_t{11}, lno, "ae", lno, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, rd, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{0}, lno), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{4}, rd, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_7);
  return xa_be_x64_store_gpr(dloc, rd, _x_th_8);
}

/// Inline x86-64 fast path for `call.rt rt_w1d_vec_writable(obj) -> i64`: accepts nursery
/// (`obj >=u gs:[16] && obj >=u gs:[65488] && obj <u r13`) OR thread-local old space
/// (`gs:[65488] == 0 && gs:[65496] == 0 && gs:[320] == 0 && gs:[40] <=u obj <u gs:[56]`).
// local
[[nodiscard]] AlVal xa_be_x64_emit_vec_writable(auto d0, auto op_obj, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
  const auto dg = xa_be_x64_op_gpr_id(dloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
  const auto lold_r = xa_be_x64_new_lbl(".Lvw_o_", st);
  const auto lold = al_head(lold_r);
  const auto lno_r = xa_be_x64_new_lbl(".Lvw_n_", al_tail(lold_r));
  const auto lno = al_head(lno_r);
  const auto ldn_r = xa_be_x64_new_lbl(".Lvw_d_", al_tail(lno_r));
  const auto ldn = al_head(ldn_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
    op_obj,
    int64_t{11},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_nursery_win(int64_t{11}, lold, "ae", lold, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{4}, rd, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{0}, lold), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit_old_win(int64_t{11}, lno, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, rd, int64_t{1}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{0}, lno), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{4}, rd, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_11);
  return xa_be_x64_store_gpr(dloc, rd, _x_th_12);
}

/// Branch-fused form of the two probes above (`vw-p`: `rt_w1d_vec_writable`, else `rt_w1d_in_nursery`) for a
/// `br` on `w != 0`: jumps straight to the writable edge `wlbl` and the miss edge `nlbl` with no 0/1 result, `test` or
/// `jz`. A nursery hit takes one forward `jb wlbl` over the inline old-space half (which falls through to the writable
/// edge when `w-fall-p`); the in-nursery probe falls through on a hit instead. Kept inline so a frameless leaf never
/// needs a cold-section frame bridge. The object address is read from its own GPR when it has one (else loaded into
/// r11); only r10, r11 and RFLAGS are clobbered.
[[nodiscard]] AlVal xa_be_x64_emit_wr_probe_br(auto vw_p, auto op_obj, auto wlbl, auto nlbl, auto w_fall_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto g = al_if(al_eq(xa_air_v_op_tag(op_obj), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_obj), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto ro = al_if(((g >= int64_t{0}) && (!(g == int64_t{4})) && (!(g == int64_t{10}))), [&]() { return g; }, [&]() { return int64_t{11}; });
  const auto st0 = al_if((ro == int64_t{11}), [&]() { return xa_be_x64_load_op_gpr(op_obj, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, st); }, [&]() { return st; });
  const auto lold_r = al_if(al_truthy(vw_p), [&]() { return xa_be_x64_new_lbl(".Lvwo_", st0); }, [&]() { return al_cons(nlbl, st0); });
  const auto lold = al_head(lold_r);
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(vw_p)) {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lold_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_nursery_win(ro, lold, "b", wlbl, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{0}, lold), _x_th_2);
      return xa_be_x64_emit_old_win(ro, nlbl, _x_th_3);
    } else {
      return xa_be_x64_emit_nursery_win(ro, nlbl, "ae", nlbl, al_tail(lold_r));
    }
  }();
  if (al_truthy(w_fall_p)) {
    return st1;
  } else {
    return xa_be_x64_emit(al_list(int64_t{7}, wlbl), st1);
  }
}

[[nodiscard]] AlVal xa_be_x64_emit_call_rt(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  const auto rt_name = xa_air_v_callee_name(args);
  const auto cargs = al_tail(args);
  const auto var_p = xa_be_x64_rt_variadic_p(rt_name);
  const auto st0 = al_if((xa_list_len(dsts) > int64_t{1}), [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st); }, [&]() { return st; });
  if (al_equal(rt_name, "rt_w1d_in_nursery") &&
    (xa_list_len(cargs) == int64_t{1}) &&
    (xa_list_len(dsts) == int64_t{1})) {
    return xa_be_x64_emit_in_nursery(
      al_head(dsts),
      al_head(cargs),
      loc_map,
      vmap,
      fr,
      data_map,
      st0
    );
  } else if (al_equal(rt_name, "rt_w1d_vec_writable") &&
    (xa_list_len(cargs) == int64_t{1}) &&
    (xa_list_len(dsts) == int64_t{1})) {
    return xa_be_x64_emit_vec_writable(
      al_head(dsts),
      al_head(cargs),
      loc_map,
      vmap,
      fr,
      data_map,
      st0
    );
  } else if (al_equal(rt_name, "rt_w1d_hash_seed") &&
    al_is_null(cargs) &&
    (xa_list_len(dsts) == int64_t{1})) {
    const auto dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(dsts)), loc_map, vmap, fr);
    const auto dg = xa_be_x64_op_gpr_id(dloc);
    if (dg >= int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{16}, dg, "rt_hash_seed"), st0);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{16}, int64_t{11}, "rt_hash_seed"), _x_th_1);
      return xa_be_x64_store_gpr(dloc, int64_t{11}, _x_th_2);
    }
  } else if (al_truthy(var_p)) {
    const auto argc = xa_list_len(cargs);
    const auto st1 = xa_be_x64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, st0);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, argc), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
        al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{6}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{6}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
        _x_th_2
      );
      return xa_be_x64_emit(al_list(int64_t{9}, rt_name), _x_th_3);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_scrub_stage_slots(argc, fr, _x_th_1);
    return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, _x_th_2);
  } else {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
        cargs,
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit(al_list(int64_t{9}, rt_name), _x_th_2);
    }();
    return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st1);
  }
}

/// Count GPR and FP arguments for C-ABI call.ext / call.ext.raw, returning (cons ngpr nfp).
[[nodiscard]] AlVal xa_be_x64_count_c_args(auto cargs, auto valtbl, auto ng, auto nf) {
  if (al_is_null(cargs)) {
    return al_cons(ng, nf);
  } else {
    const auto oty = xa_air_v_op_type(al_head(cargs), valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "i64"; }, [&]() { return oty; })));
    if (al_eq(rk, al_sym("fp"))) {
      return xa_be_x64_count_c_args(al_tail(cargs), valtbl, ng, al_fx_add(nf, int64_t{1}));
    } else {
      return xa_be_x64_count_c_args(al_tail(cargs), valtbl, al_fx_add(ng, int64_t{1}), nf);
    }
  }
}

/// Store the single raw C-ABI return value (rax or xmm0) into optional destination without touching gs:.
[[nodiscard]] AlVal xa_be_x64_emit_recv_c_ret(auto dsts, auto loc_map, auto vmap, auto fr, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto d0 = al_head(dsts);
    const auto dty = xa_air_v_dst_type(d0);
    const auto xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
    if (al_equal(dty, "f64") || al_equal(dty, "f32")) {
      return xa_be_x64_store_xmm(xloc, int64_t{0}, fr, st);
    } else {
      return xa_be_x64_store_gpr(xloc, int64_t{0}, st);
    }
  }
}

/// Classify outbound C-ABI arguments for x86-64 (SysV or Win64) into (idx class slot size) records.
[[nodiscard]] AlVal xa_be_x64_classify_c_args_loop(auto cargs, auto valtbl, auto win64_p, auto idx, auto gi, auto fi, auto so, auto acc) {
  if (al_is_null(cargs)) {
    return al_cons(al_reverse(acc), al_list(gi, fi, so));
  } else {
    const auto op = al_head(cargs);
    const auto oty = xa_air_v_op_type(op, valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "i64"; }, [&]() { return oty; })));
    const auto is_fp = al_eq(rk, al_sym("fp"));
    if (al_truthy(win64_p)) {
      if (idx < int64_t{4}) {
        return xa_be_x64_classify_c_args_loop(
          al_tail(cargs),
          valtbl,
          true,
          al_fx_add(idx, int64_t{1}),
          al_if(al_truthy(is_fp), [&]() { return gi; }, [&]() { return al_fx_add(gi, int64_t{1}); }),
          al_if(al_truthy(is_fp), [&]() { return al_fx_add(fi, int64_t{1}); }, [&]() { return fi; }),
          so,
          al_cons(al_list(idx, (al_truthy(is_fp) ? "fpr" : "gpr"), idx, int64_t{8}, op, is_fp), acc)
        );
      } else {
        return xa_be_x64_classify_c_args_loop(
          al_tail(cargs),
          valtbl,
          true,
          al_fx_add(idx, int64_t{1}),
          gi,
          fi,
          al_fx_add(so, int64_t{8}),
          al_cons(al_list(idx, "stack", so, int64_t{8}, op, is_fp), acc)
        );
      }
    } else if (al_truthy(is_fp)) {
      if (fi < int64_t{8}) {
        return xa_be_x64_classify_c_args_loop(
          al_tail(cargs),
          valtbl,
          nullptr,
          al_fx_add(idx, int64_t{1}),
          gi,
          al_fx_add(fi, int64_t{1}),
          so,
          al_cons(al_list(idx, "fpr", fi, int64_t{8}, op, true), acc)
        );
      } else {
        return xa_be_x64_classify_c_args_loop(
          al_tail(cargs),
          valtbl,
          nullptr,
          al_fx_add(idx, int64_t{1}),
          gi,
          fi,
          al_fx_add(so, int64_t{8}),
          al_cons(al_list(idx, "stack", so, int64_t{8}, op, true), acc)
        );
      }
    } else if (gi < int64_t{6}) {
      return xa_be_x64_classify_c_args_loop(
        al_tail(cargs),
        valtbl,
        nullptr,
        al_fx_add(idx, int64_t{1}),
        al_fx_add(gi, int64_t{1}),
        fi,
        so,
        al_cons(al_list(idx, "gpr", gi, int64_t{8}, op, nullptr), acc)
      );
    } else {
      return xa_be_x64_classify_c_args_loop(
        al_tail(cargs),
        valtbl,
        nullptr,
        al_fx_add(idx, int64_t{1}),
        gi,
        fi,
        al_fx_add(so, int64_t{8}),
        al_cons(al_list(idx, "stack", so, int64_t{8}, op, nullptr), acc)
      );
    }
  }
}

/// Map x86-64 C-ABI GPR slot index to register name for SysV (rdi..r9) or Win64 (rcx,rdx,r8,r9).
[[nodiscard]] AlVal xa_be_x64_c_gpr_name(auto slot, auto win64_p) {
  if (al_truthy(win64_p)) {
    const auto xar_case_k = slot;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return "rcx";
        }
        case int64_t{1}:
        {
          return "rdx";
        }
        case int64_t{2}:
        {
          return "r8";
        }
        default: break;
      }
    }
    return "r9";
  } else {
    const auto xar_case_k = slot;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return "rdi";
        }
        case int64_t{1}:
        {
          return "rsi";
        }
        case int64_t{2}:
        {
          return "rdx";
        }
        case int64_t{3}:
        {
          return "rcx";
        }
        case int64_t{4}:
        {
          return "r8";
        }
        default: break;
      }
    }
    return "r9";
  }
}

/// Map Win64 GPR slot index 0..3 to hardware register number (rcx=1, rdx=2, r8=8, r9=9).
[[nodiscard]] AlVal xa_be_x64_win64_gpr_id(auto slot) {
  const auto xar_case_k = slot;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return int64_t{1};
      }
      case int64_t{1}:
      {
        return int64_t{2};
      }
      case int64_t{2}:
      {
        return int64_t{8};
      }
      default: break;
    }
  }
  return int64_t{9};
}

/// Map FPR slot index 0..7 to XMM register name ("xmm0".."xmm7").
[[nodiscard]] AlVal xa_be_x64_c_fpr_name(auto slot) {
  const auto xar_case_k = slot;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "xmm0";
      }
      case int64_t{1}:
      {
        return "xmm1";
      }
      case int64_t{2}:
      {
        return "xmm2";
      }
      case int64_t{3}:
      {
        return "xmm3";
      }
      case int64_t{4}:
      {
        return "xmm4";
      }
      case int64_t{5}:
      {
        return "xmm5";
      }
      case int64_t{6}:
      {
        return "xmm6";
      }
      default: break;
    }
  }
  return "xmm7";
}

/// Store all stack-classified C-ABI arguments into [rsp + shadow-bytes + stack-off] before reg parcopy.
[[nodiscard]] AlVal xa_be_x64_store_c_stack_args(auto items, auto shadow_bytes, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(items)) {
    return st;
  } else {
    const auto it = al_head(items);
    const auto cls = al_nth(int64_t{1}, it);
    const auto slot = al_nth(int64_t{2}, it);
    const auto op = al_nth(int64_t{4}, it);
    const auto is_fp = al_nth(int64_t{5}, it);
    if (!(al_equal(cls, "stack"))) {
      return xa_be_x64_store_c_stack_args(
        al_tail(items),
        shadow_bytes,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      const auto dst_off = al_fx_add(shadow_bytes, slot);
      const auto st2 = [&]() -> AlVal {
        if (al_truthy(is_fp)) {
          if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
            const auto xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
            if (al_is_pair(xloc) && al_eq(al_head(xloc), al_sym("xmm"))) {
              return xa_be_x64_emit(al_list(int64_t{96}, int64_t{4}, dst_off, al_tail(xloc)), st);
            } else {
              const auto s1 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_tail(xloc)), st);
              return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, dst_off, int64_t{11}), s1);
            }
          } else {
            const auto s1 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, st);
            return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, dst_off, int64_t{11}), s1);
          }
        } else {
          const auto s1 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, st);
          return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, dst_off, int64_t{11}), s1);
        }
      }();
      return xa_be_x64_store_c_stack_args(
        al_tail(items),
        shadow_bytes,
        loc_map,
        vmap,
        fr,
        data_map,
        st2
      );
    }
  }
}

/// Split register-classified C-ABI args into parallel-copy pairs and immediate loads.
[[nodiscard]] AlVal xa_be_x64_split_c_reg_args(auto items, auto win64_p, auto vmap, auto loc_map, auto reg_pairs, auto imm_regs) {
  if (al_is_null(items)) {
    return al_cons(al_reverse(reg_pairs), al_reverse(imm_regs));
  } else {
    const auto it = al_head(items);
    const auto cls = al_nth(int64_t{1}, it);
    const auto slot = al_nth(int64_t{2}, it);
    const auto op = al_nth(int64_t{4}, it);
    if (al_equal(cls, "stack")) {
      return xa_be_x64_split_c_reg_args(al_tail(items), win64_p, vmap, loc_map, reg_pairs, imm_regs);
    } else {
      const auto dname = al_if(al_equal(cls, "fpr"), [&]() { return xa_be_x64_c_fpr_name(slot); }, [&]() { return xa_be_x64_c_gpr_name(slot, win64_p); });
      if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
        const auto src_loc = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_x64_split_c_reg_args(
          al_tail(items),
          win64_p,
          vmap,
          loc_map,
          al_cons(al_cons(dname, src_loc), reg_pairs),
          imm_regs
        );
      } else {
        return xa_be_x64_split_c_reg_args(
          al_tail(items),
          win64_p,
          vmap,
          loc_map,
          reg_pairs,
          al_cons(al_cons(dname, op), imm_regs)
        );
      }
    }
  }
}

/// Duplicate Win64 variadic float arguments in slots 0..3 into their matching GPR (rcx/rdx/r8/r9).
[[nodiscard]] AlVal xa_be_x64_win64_dup_var_floats(auto items, auto nfixed, auto st) {
  if (al_is_null(items)) {
    return st;
  } else {
    const auto it = al_head(items);
    const auto idx = al_nth(int64_t{0}, it);
    const auto cls = al_nth(int64_t{1}, it);
    const auto slot = al_nth(int64_t{2}, it);
    if ((nfixed > int64_t{0}) && (idx >= nfixed) && al_equal(cls, "fpr") && (slot < int64_t{4})) {
      return xa_be_x64_win64_dup_var_floats(
        al_tail(items),
        nfixed,
        xa_be_x64_emit(al_list(int64_t{80}, xa_be_x64_win64_gpr_id(slot), slot), st)
      );
    } else {
      return xa_be_x64_win64_dup_var_floats(al_tail(items), nfixed, st);
    }
  }
}

/// Emit register C-ABI argument setup (parcopy + immediates + Win64 variadic float duplication).
[[nodiscard]] AlVal xa_be_x64_emit_c_reg_args(auto items, auto win64_p, auto nfixed, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto sp = xa_be_x64_split_c_reg_args(items, win64_p, vmap, loc_map, nullptr, nullptr);
  const auto reg_pairs = al_head(sp);
  const auto imm_regs = al_tail(sp);
  const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(reg_pairs, fr); });
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("C-ABI call parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
    return xa_be_x64_win64_dup_var_floats(items, nfixed, _x_th_3);
  }
}

/// Lower call.ext.raw for target descriptor td (SysV 0..16 args or Win64 0..16 args with 32B shadow space).
[[nodiscard]] AlVal xa_be_x64_emit_call_ext_raw_td(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto td, auto st) {
  const auto c_name = xa_air_v_callee_name(args);
  const auto nfixed = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  const auto cargs = al_tail(al_tail(args));
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto cls_r = xa_be_x64_classify_c_args_loop(
    cargs,
    valtbl,
    win64_p,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr
  );
  const auto items = al_head(cls_r);
  const auto meta = al_tail(cls_r);
  const auto ng = al_nth(int64_t{0}, meta);
  const auto nf = al_nth(int64_t{1}, meta);
  const auto spill_bytes = al_nth(int64_t{2}, meta);
  if (xa_list_len(cargs) > int64_t{16}) {
    throw std::runtime_error(al_str(al_cat("x64 call.ext.raw exceeds 16-parameter FFI v2 limit: ", c_name)));
  } else if ((!al_truthy(win64_p)) && (spill_bytes == int64_t{0})) {
    const auto st1 = xa_be_x64_emit_fixed_args_setup(cargs, nullptr, valtbl, loc_map, vmap, fr, data_map, st);
    [[maybe_unused]] const auto _x_th_1 = al_if((nfixed > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st1); }, [&]() { return st1; });
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{9}, c_name), _x_th_1);
    return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, _x_th_2);
  } else {
    const auto shadow_bytes = (al_truthy(win64_p) ? int64_t{32} : int64_t{0});
    const auto raw_tot = al_fx_add(shadow_bytes, spill_bytes);
    const auto tot = al_if(((raw_tot & int64_t{15}) == int64_t{0}), [&]() { return raw_tot; }, [&]() { return al_fx_add(raw_tot, int64_t{8}); });
    const auto st1 = al_if((tot > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, tot), st); }, [&]() { return st; });
    const auto st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1);
    const auto st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2);
    const auto st4 = al_if(((!al_truthy(win64_p)) && (nfixed > int64_t{0})), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st3); }, [&]() { return st3; });
    const auto st5 = xa_be_x64_emit(al_list(int64_t{9}, c_name), st4);
    const auto st6 = al_if((tot > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, tot), st5); }, [&]() { return st5; });
    return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6);
  }
}

/// Lower call.ext.raw: pure SysV C-ABI call with zero gs:, hp/hl, or TC[70056] access.
[[nodiscard]] AlVal xa_be_x64_emit_call_ext_raw(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  return xa_be_x64_emit_call_ext_raw_td(
    dsts,
    args,
    loc_map,
    vmap,
    fr,
    valtbl,
    data_map,
    nullptr,
    st
  );
}

/// Emit pre-call host gs: swap for SysV call.ext (saving Alien TC at [rsp+fp-off+16] and skipping when host gs is 0
/// under standalone --out-obj via [rsp+fp-off+24]); uses wrgsbase when available or clobber-safe arch_prctl otherwise.
// local
[[nodiscard]] AlVal xa_be_x64_emit_ext_gs_pre(auto fp_off, auto zero_skip_p, auto lpre, auto lcall, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
    al_list(int64_t{3}, int64_t{4}, al_fx_add(fp_off, int64_t{16}), int64_t{11}),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{10}, int64_t{70032}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_if(
    zero_skip_p,
    al_list(int64_t{3}, int64_t{4}, al_fx_add(fp_off, int64_t{24}), int64_t{10}),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit_if(zero_skip_p, al_list(int64_t{28}, int64_t{10}, int64_t{10}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit_if(zero_skip_p, al_list(int64_t{5}, "e", lcall), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{5}, "e", lpre), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{178}, int64_t{10}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{7}, lcall), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{0}, lpre), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{7}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{6}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{1}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{18}, int64_t{2}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{158}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, int64_t{4097}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{6}, int64_t{10}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_be_x64_emit(al_list(int64_t{53}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_be_x64_emit(al_list(int64_t{19}, int64_t{2}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_x64_emit(al_list(int64_t{19}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_be_x64_emit(al_list(int64_t{19}, int64_t{6}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_be_x64_emit(al_list(int64_t{19}, int64_t{7}), _x_th_24);
  return xa_be_x64_emit(al_list(int64_t{0}, lcall), _x_th_25);
}

/// Emit post-call Alien gs: restore from [rsp+fp-off+16] (skipping when [rsp+fp-off+24] is 0 under standalone --out-obj),
/// preserving return rax and xmm0 across wrgsbase or arch_prctl.
// local
[[nodiscard]] AlVal xa_be_x64_emit_ext_gs_post(auto fp_off, auto zero_skip_p, auto lpost, auto ldone, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_if(
    zero_skip_p,
    al_list(int64_t{2}, int64_t{10}, int64_t{4}, al_fx_add(fp_off, int64_t{24})),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_if(zero_skip_p, al_list(int64_t{28}, int64_t{10}, int64_t{10}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_if(zero_skip_p, al_list(int64_t{5}, "e", ldone), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(
    al_list(int64_t{2}, int64_t{10}, int64_t{4}, al_fx_add(fp_off, int64_t{16})),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{5}, "e", lpost), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{178}, int64_t{10}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{7}, ldone), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{0}, lpost), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(
    al_list(int64_t{3}, int64_t{4}, al_fx_add(fp_off, int64_t{24}), int64_t{0}),
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{158}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, int64_t{4097}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{6}, int64_t{10}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{53}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(
    al_list(int64_t{2}, int64_t{0}, int64_t{4}, al_fx_add(fp_off, int64_t{24})),
    _x_th_16
  );
  return xa_be_x64_emit(al_list(int64_t{0}, ldone), _x_th_17);
}

/// Lower call.ext for target descriptor td: combined 16B frame (shadow + stack args + FP-segment node),
/// bypassing gs: save/restore under tc-r15 (Win64 and Android x86-64). Standalone --out-obj SysV skips both swaps
/// while the startup host gs: (TC[70032]) is 0 and swaps whenever it is non-zero, matching xa-be-x64-emit-call-ext.
[[nodiscard]] AlVal xa_be_x64_emit_call_ext_td(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto td, auto st) {
  const auto c_name = xa_air_v_callee_name(args);
  const auto nfixed = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  const auto cargs = al_tail(al_tail(args));
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  const auto cls_r = xa_be_x64_classify_c_args_loop(
    cargs,
    valtbl,
    win64_p,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr
  );
  const auto items = al_head(cls_r);
  const auto meta = al_tail(cls_r);
  const auto nf = al_nth(int64_t{1}, meta);
  const auto spill_bytes = al_nth(int64_t{2}, meta);
  const auto cmod = al_nth(int64_t{2}, st);
  const auto lib_p = al_and((!al_is_null(cmod)), [&]() -> AlVal { return xa_cmod_lib_mode_p(cmod); });
  const auto out_obj_p = al_and((!al_is_null(cmod)), [&]() -> AlVal { return xa_cmod_out_obj_p(cmod); });
  const auto swap_gs_p = al_and(
    al_or(lib_p, [&]() -> AlVal { return out_obj_p; }),
    [&]() -> AlVal {
      return (!al_truthy(tc_r15_p));
    }
  );
  const auto zero_skip_p = al_and(swap_gs_p, [&]() -> AlVal { return (!al_truthy(lib_p)); });
  if (xa_list_len(cargs) > int64_t{16}) {
    throw std::runtime_error(al_str(al_cat("x64 call.ext exceeds 16-parameter FFI v2 limit: ", c_name)));
  } else if ((!al_truthy(win64_p)) && (!al_truthy(tc_r15_p)) && (spill_bytes == int64_t{0})) {
    return xa_be_x64_emit_call_ext(dsts, args, loc_map, vmap, fr, valtbl, data_map, st);
  } else {
    const auto shadow_bytes = (al_truthy(win64_p) ? int64_t{32} : int64_t{0});
    const auto fp_off = al_fx_add(shadow_bytes, spill_bytes);
    const auto fp_seg_bytes = (al_truthy(swap_gs_p) ? int64_t{32} : int64_t{16});
    const auto raw_tot = al_fx_add(fp_off, fp_seg_bytes);
    const auto tot = al_if(((raw_tot & int64_t{15}) == int64_t{0}), [&]() { return raw_tot; }, [&]() { return al_fx_add(raw_tot, int64_t{8}); });
    const auto st1 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, tot), st);
    const auto st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1);
    const auto st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2);
    if (al_truthy(swap_gs_p)) {
      const auto lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st3);
      const auto lpre = al_head(lpre_r);
      const auto lcall_r = xa_be_x64_new_lbl(".Lext_call_", al_tail(lpre_r));
      const auto lcall = al_head(lcall_r);
      const auto lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", al_tail(lcall_r));
      const auto lpost = al_head(lpost_r);
      const auto ldone_r = xa_be_x64_new_lbl(".Lext_done_", al_tail(lpost_r));
      const auto ldone = al_head(ldone_r);
      const auto st4 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{70056}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, fp_off, int64_t{11}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
          al_list(int64_t{3}, int64_t{4}, al_fx_add(fp_off, int64_t{8}), int64_t{5}),
          _x_th_3
        );
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{11}, int64_t{4}, fp_off), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_7);
        return xa_be_x64_emit_ext_gs_pre(fp_off, zero_skip_p, lpre, lcall, _x_th_8);
      }();
      const auto st5 = al_if((nfixed > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st4); }, [&]() { return st4; });
      const auto st6 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st5;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{9}, c_name), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_ext_gs_post(fp_off, zero_skip_p, lpost, ldone, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{4}, fp_off), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_6);
        return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, tot), _x_th_7);
      }();
      return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6);
    } else {
      const auto st4 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{70056}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, fp_off, int64_t{11}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
          al_list(int64_t{3}, int64_t{4}, al_fx_add(fp_off, int64_t{8}), int64_t{5}),
          _x_th_3
        );
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{11}, int64_t{4}, fp_off), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_6);
        return xa_be_x64_emit(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_7);
      }();
      const auto st5 = al_if(((!al_truthy(win64_p)) && (nfixed > int64_t{0})), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st4); }, [&]() { return st4; });
      const auto st6 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st5;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{9}, c_name), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{4}, fp_off), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_5);
        return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, tot), _x_th_6);
      }();
      return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6);
    }
  }
}

/// Lower call.ext: flush hp/hl, chain FP-segment node on stack into TC[70056], swap host gs: in --out-obj/--lib mode,
/// call external C symbol with SysV 16B alignment, then restore gs:, hp/hl, and TC[70056]. A standalone --out-obj
/// skips both swaps while the host gs saved at startup (TC[70032]) is 0, the glibc default: C code that never set gs
/// does not read it, and the two wrgsbase (or arch_prctl syscalls) would otherwise cost every call 35 to 500 ns.
[[nodiscard]] AlVal xa_be_x64_emit_call_ext(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  const auto c_name = xa_air_v_callee_name(args);
  const auto nfixed = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  const auto cargs = al_tail(al_tail(args));
  const auto cnts = xa_be_x64_count_c_args(cargs, valtbl, int64_t{0}, int64_t{0});
  const auto ng = al_head(cnts);
  const auto nf = al_tail(cnts);
  const auto cmod = al_nth(int64_t{2}, st);
  const auto lib_p = al_and((!al_is_null(cmod)), [&]() -> AlVal { return xa_cmod_lib_mode_p(cmod); });
  const auto swap_gs_p = al_or(
    lib_p,
    [&]() -> AlVal {
      return al_and((!al_is_null(cmod)), [&]() -> AlVal { return xa_cmod_out_obj_p(cmod); });
    }
  );
  const auto zero_skip_p = al_and(swap_gs_p, [&]() -> AlVal { return (!al_truthy(lib_p)); });
  if ((ng > int64_t{6}) || (nf > int64_t{8})) {
    throw std::runtime_error(al_str(al_cat("x64 call.ext exceeds v1 register-only C-ABI limit (max 6 GPR, 8 FPR): ", c_name)));
  } else {
    const auto st1 = xa_be_x64_emit_fixed_args_setup(cargs, nullptr, valtbl, loc_map, vmap, fr, data_map, st);
    if (al_truthy(swap_gs_p)) {
      const auto lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st1);
      const auto lpre = al_head(lpre_r);
      const auto lcall_r = xa_be_x64_new_lbl(".Lext_call_", al_tail(lpre_r));
      const auto lcall = al_head(lcall_r);
      const auto lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", al_tail(lcall_r));
      const auto lpost = al_head(lpost_r);
      const auto ldone_r = xa_be_x64_new_lbl(".Lext_done_", al_tail(lpost_r));
      const auto ldone = al_head(ldone_r);
      const auto st2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{32}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{70056}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{5}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{4}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_7);
        return xa_be_x64_emit_ext_gs_pre(int64_t{0}, zero_skip_p, lpre, lcall, _x_th_8);
      }();
      const auto st3 = al_if((nfixed > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st2); }, [&]() { return st2; });
      const auto st4 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{9}, c_name), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_ext_gs_post(int64_t{0}, zero_skip_p, lpost, ldone, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{0}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_6);
        return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{32}), _x_th_7);
      }();
      return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4);
    } else {
      const auto st2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, int64_t{16}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{70056}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{5}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{4}), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_6);
        return xa_be_x64_emit(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_7);
      }();
      const auto st3 = al_if((nfixed > int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, nf), st2); }, [&]() { return st2; });
      const auto st4 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{9}, c_name), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{0}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{70056}, int64_t{11}), _x_th_5);
        return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, int64_t{16}), _x_th_6);
      }();
      return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4);
    }
  }
}

/// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the branchless f64 select the AIR-L pass
/// xa-air-opt-l-fminmax-fn fuses) as scalar `minsd` / `maxsd` (MIR 184 / 185) with `a` in the destination: SSE2
/// returns the second operand on NaN and on equal (signed-zero) operands, which is that select bit-for-bit. Not
/// commutative, so a `b` living in the destination register goes through a temp (xa-be-x64-emit-xmm-binop-ex).
[[nodiscard]] AlVal xa_be_x64_emit_fminmax(auto opstr, auto d0_xloc, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_x64_emit_xmm_binop_ex(
    (al_equal(opstr, "l.fmin") ? int64_t{184} : int64_t{185}),
    d0_xloc,
    al_nth(int64_t{0}, args),
    al_nth(int64_t{1}, args),
    loc_map,
    vmap,
    fr,
    data_map,
    st,
    "f64",
    nullptr,
    nullptr
  );
}

