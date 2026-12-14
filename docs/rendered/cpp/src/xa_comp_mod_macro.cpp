// [Alien pure view (cpp) | 223 fns, 0 structs | 20 effectful]
// effects: xa-jit-call=2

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_umac_xam_pfx_p(auto s);
[[nodiscard]] AlVal xa_umac_rw_gs_eval(auto expr, auto qqmode, auto depth, auto kstk);
[[nodiscard]] AlVal xa_umac_rw_gs_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_umac_max_mg_loop(auto stk, auto best);
[[nodiscard]] AlVal xa_umac_filter_type_syms(auto syms, auto tmap, auto acc);
[[nodiscard]] AlVal xa_umac_shd_seq_rev(auto xs, auto bnd, auto acc);
[[nodiscard]] AlVal xa_umac_shd_top_loop(auto forms, auto snames, auto acc);
[[nodiscard]] AlVal xa_umac_mentions_any(auto stk, auto rset);
[[nodiscard]] AlVal xa_umac_unflat_pop(auto n, auto vs, auto acc);
[[nodiscard]] AlVal xa_umac_tag_forms(auto xs, auto in_pg, auto stk);
[[nodiscard]] AlVal xa_umac_chk_progn_defmacro_loop(auto stk);
[[nodiscard]] AlVal xa_umac_top_macro_names(auto forms, auto acc);
[[nodiscard]] AlVal xa_umac_chk_fn_macro_clash(auto forms, auto mset);
[[nodiscard]] AlVal xa_umac_fw_ev(auto expr, auto lex, auto step, auto ctx, auto st, auto kstk);
[[nodiscard]] AlVal xa_umac_fw_co(auto val, auto ctx, auto st, auto kstk);
[[nodiscard]] AlVal xa_expand_user_macros_try_core(auto forms0);
[[nodiscard]] AlVal xa_expand_user_macros_if(auto forms0, auto allow_stash, auto ifm);
[[nodiscard]] AlVal xa_fmt_src_loop(auto stk, auto out, auto lp, auto rp);
[[nodiscard]] AlVal xa_umac_build_rmeta_ex(auto ready, auto rset, auto m0, auto m1, auto m2, auto hi, auto lmask, auto lm0, auto lm1, auto lm2, auto lhi);

/// Check whether an S-expression form is a `(defmacro ...)` definition.
[[nodiscard]] AlVal xa_umac_form_is_defmacro_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "defmacro"));
}

/// Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition.
[[nodiscard]] AlVal xa_umac_has_defmacro_loop(auto stk) {
  if (al_is_null(al_is_pair(stk))) {
    return nullptr;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      return true;
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xa_umac_has_defmacro_loop(xa_mod_push_any(al_tail(al_tail(f)), rem));
    } else {
      return xa_umac_has_defmacro_loop(rem);
    }
  }
}

/// Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
/// forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
// local
[[nodiscard]] AlVal xa_umac_scan_mf_loop(auto stk, auto pg_err, auto xam_err) {
  if (al_is_null(al_is_pair(stk))) {
    if (!al_is_null(pg_err)) {
      throw std::runtime_error(al_str(pg_err));
    } else if (!al_is_null(xam_err)) {
      throw std::runtime_error(al_str(xam_err));
    } else {
      return nullptr;
    }
  } else {
    const auto it = al_head(stk);
    const auto in_pg = al_head(it);
    const auto f = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defmacro")) {
        if (al_truthy(in_pg)) {
          if (al_is_pair(al_tail(f))) {
            const auto pe = al_if(al_is_null(pg_err), [&]() { return al_cat("defmacro must be a top-level form, not inside (progn ...): ", al_format_sexp(al_nth(int64_t{1}, f))); }, [&]() { return pg_err; });
            return xa_umac_scan_mf_loop(rem, pe, xam_err);
          } else {
            return xa_umac_scan_mf_loop(rem, pg_err, xam_err);
          }
        } else {
          return true;
        }
      } else if (al_truthy(in_pg) &&
        al_is_pair(al_tail(f)) &&
        (al_equal(hn, "trait") || al_equal(hn, "impl"))) {
        const auto pe = al_if(al_is_null(pg_err), [&]() { return al_cat("Trait error: ", al_cat(hn, " must be a top-level form, not inside (progn ...)")); }, [&]() { return pg_err; });
        return xa_umac_scan_mf_loop(rem, pe, xam_err);
      } else if (al_is_pair(al_tail(f)) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local"))) {
        const auto fn = xa_def_hdr_name(al_nth(int64_t{1}, f));
        const auto xe = al_if((al_is_null(xam_err) && (!al_is_null(fn)) && al_truthy(xa_umac_xam_pfx_p(al_str(fn)))), [&]() { return al_cat("Forbidden internal macro symbol in user code: ", al_str(fn)); }, [&]() { return xam_err; });
        return xa_umac_scan_mf_loop(rem, pg_err, xe);
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
        return xa_umac_scan_mf_loop(
          xa_umac_tag_forms(al_tail(al_tail(f)), in_pg, rem),
          pg_err,
          xam_err
        );
      } else if (al_equal(hn, "progn") && al_is_pair(al_tail(f))) {
        return xa_umac_scan_mf_loop(xa_umac_tag_forms(al_tail(f), true, rem), pg_err, xam_err);
      } else {
        return xa_umac_scan_mf_loop(rem, pg_err, xam_err);
      }
    } else {
      return xa_umac_scan_mf_loop(rem, pg_err, xam_err);
    }
  }
}

/// Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs.
// local
[[nodiscard]] AlVal xa_umac_scan_mf_top(auto forms, auto pg_err, auto xam_err) {
  if (al_is_null(al_is_pair(forms))) {
    if (!al_is_null(pg_err)) {
      throw std::runtime_error(al_str(pg_err));
    } else if (!al_is_null(xam_err)) {
      throw std::runtime_error(al_str(xam_err));
    } else {
      return nullptr;
    }
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defmacro")) {
        return true;
      } else if (al_is_pair(al_tail(f)) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local"))) {
        const auto fn = xa_def_hdr_name(al_nth(int64_t{1}, f));
        const auto xe = al_if((al_is_null(xam_err) && (!al_is_null(fn)) && al_truthy(xa_umac_xam_pfx_p(al_str(fn)))), [&]() { return al_cat("Forbidden internal macro symbol in user code: ", al_str(fn)); }, [&]() { return xam_err; });
        return xa_umac_scan_mf_top(rem, pg_err, xe);
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
        return xa_umac_scan_mf_loop(
          xa_umac_tag_forms(
            al_tail(al_tail(f)),
            nullptr,
            xa_umac_tag_forms(rem, nullptr, nullptr)
          ),
          pg_err,
          xam_err
        );
      } else if (al_equal(hn, "progn") && al_is_pair(al_tail(f))) {
        return xa_umac_scan_mf_loop(
          xa_umac_tag_forms(al_tail(f), true, xa_umac_tag_forms(rem, nullptr, nullptr)),
          pg_err,
          xam_err
        );
      } else {
        return xa_umac_scan_mf_top(rem, pg_err, xam_err);
      }
    } else {
      return xa_umac_scan_mf_top(rem, pg_err, xam_err);
    }
  }
}

/// Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion.
[[nodiscard]] AlVal xa_umac_has_defmacro_p(auto forms) {
  return xa_umac_has_defmacro_loop(forms);
}

/// Push all elements of a vector literal onto a symbol-scanning worklist.
[[nodiscard]] AlVal xa_umac_push_vec(auto v, auto i, auto n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_umac_push_vec(v, (i + int64_t{1}), n, al_cons(al_at(v, i), stk));
  }
}

/// Check whether a symbol name begins with the expander's reserved `__xam_` prefix.
[[nodiscard]] AlVal xa_umac_xam_pfx_p(auto s) {
  return ((al_len(s) >= int64_t{6}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) == int64_t{95}) &&
    al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{6}), "__xam_"));
}

/// Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter.
[[nodiscard]] AlVal xa_umac_xam_pre_digits_p(auto low, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(low, i);
    if (al_equal(c, int64_t{95})) {
      return ((i > int64_t{7}) && ((i + int64_t{1}) < n));
    } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_umac_xam_pre_digits_p(low, (i + int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol.
[[nodiscard]] AlVal xa_umac_xam_pre_p(auto s) {
  const auto low = al_string_downcase(s);
  const auto n = al_len(low);
  return al_and(
    (n >= int64_t{10}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_sub(low, int64_t{0}, int64_t{7}), "__xam_p"),
        [&]() -> AlVal {
          return xa_umac_xam_pre_digits_p(low, int64_t{7}, n);
        }
      );
    }
  );
}

/// Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders).
[[nodiscard]] AlVal xa_umac_xam_bad_p(auto s, auto allow_pre) {
  return al_and(
    xa_umac_xam_pfx_p(s),
    [&]() -> AlVal {
      return (al_is_null(allow_pre) || al_is_null(xa_umac_xam_pre_p(s)));
    }
  );
}

/// Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol.
[[nodiscard]] AlVal xa_umac_chk_no_xam_in(auto stk, auto allow_pre) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_truthy(xa_umac_xam_bad_p(al_str(e), allow_pre))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal macro symbol in user code: ", al_str(e))));
      } else {
        return xa_umac_chk_no_xam_in(rem, allow_pre);
      }
    } else if (al_is_pair(e)) {
      return xa_umac_chk_no_xam_in(al_cons(al_head(e), al_cons(al_tail(e), rem)), allow_pre);
    } else if (al_is_vec(e)) {
      return xa_umac_chk_no_xam_in(xa_umac_push_vec(e, int64_t{0}, al_len(e), rem), allow_pre);
    } else {
      return xa_umac_chk_no_xam_in(rem, allow_pre);
    }
  }
}

/// Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting.
[[nodiscard]] AlVal xa_umac_chk_no_xam_pre_only(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_truthy(xa_umac_xam_pre_p(al_str(e)))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal macro symbol in user code: ", al_str(e))));
      } else {
        return xa_umac_chk_no_xam_pre_only(rem);
      }
    } else if (al_is_pair(e)) {
      return xa_umac_chk_no_xam_pre_only(al_cons(al_head(e), al_cons(al_tail(e), rem)));
    } else if (al_is_vec(e)) {
      return xa_umac_chk_no_xam_pre_only(xa_umac_push_vec(e, int64_t{0}, al_len(e), rem));
    } else {
      return xa_umac_chk_no_xam_pre_only(rem);
    }
  }
}

/// Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`).
[[nodiscard]] AlVal xa_umac_cap_atom_p(auto x) {
  return (al_is_sym(x) &&
    (al_len(al_str(x)) > int64_t{1}) &&
    al_equal(al_at_c<0>(al_str(x)), int64_t{33}));
}

/// Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header.
[[nodiscard]] AlVal xa_umac_cap_spec_p(auto x) {
  return al_or(
    xa_umac_cap_atom_p(x),
    [&]() -> AlVal {
      return al_and(al_is_pair(x), [&]() -> AlVal { return xa_umac_cap_atom_p(al_head(x)); });
    }
  );
}

/// Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine.
[[nodiscard]] AlVal xa_umac_reserved_p(auto hn) {
  return (al_equal(hn, "nil") ||
    al_equal(hn, "t") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "dyn") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "law") ||
    al_equal(hn, "bidi-law") ||
    al_equal(hn, "verify-theorem") ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "newtype") ||
    ((al_len(hn) >= int64_t{5}) && al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "__xa_")) ||
    ((al_len(hn) >= int64_t{6}) && al_equal(al_sub(hn, int64_t{0}, int64_t{6}), "__xam_")) ||
    ((al_len(hn) >= int64_t{7}) && al_equal(al_sub(hn, int64_t{0}, int64_t{7}), "xa-std-")) ||
    ((al_len(hn) >= int64_t{8}) && al_equal(al_sub(hn, int64_t{0}, int64_t{8}), "xa-pvec-")));
}

/// Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names.
[[nodiscard]] AlVal xa_umac_parse_params_loop(auto ps, auto seen, auto fixed, auto mname) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(fixed), nullptr);
  } else if (al_is_sym(ps)) {
    const auto pn = al_string_downcase(al_str(ps));
    if (al_equal(pn, "nil") ||
      al_equal(pn, "t") ||
      al_equal(pn, "&rest") ||
      al_truthy(xa_umac_xam_pfx_p(pn)) ||
      al_truthy(xa_chk_bad_bind_p(pn, nullptr))) {
      throw std::runtime_error(al_str(al_cat("Invalid defmacro rest parameter in ", mname)));
    } else if (!(al_is_null(xa_avl_get(pn, seen)))) {
      throw std::runtime_error(al_str(al_cat("Duplicate defmacro parameter ", al_cat(pn, al_cat(" in ", mname)))));
    } else {
      return al_cons(al_reverse(fixed), ps);
    }
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    const auto tl = al_tail(ps);
    if (al_is_null(al_is_sym(p)) || al_is_null(p) || al_eq(p, true)) {
      throw std::runtime_error(al_str(al_cat("Invalid defmacro parameter in ", mname)));
    } else {
      const auto pn = al_string_downcase(al_str(p));
      if (al_equal(pn, "&rest")) {
        if (al_is_null(al_is_pair(tl)) ||
          (!al_is_null(al_tail(tl))) ||
          al_is_null(al_is_sym(al_head(tl))) ||
          al_is_null(al_head(tl)) ||
          al_eq(al_head(tl), true)) {
          throw std::runtime_error(al_str(al_cat("Malformed &rest parameter in defmacro ", mname)));
        } else {
          const auto rn = al_string_downcase(al_str(al_head(tl)));
          if (al_equal(rn, "&rest") ||
            al_truthy(xa_umac_xam_pfx_p(rn)) ||
            al_truthy(xa_chk_bad_bind_p(rn, nullptr))) {
            throw std::runtime_error(al_str(al_cat("Invalid &rest parameter name in defmacro ", mname)));
          } else if (!(al_is_null(xa_avl_get(rn, seen)))) {
            throw std::runtime_error(al_str(al_cat("Duplicate defmacro parameter ", al_cat(rn, al_cat(" in ", mname)))));
          } else {
            return al_cons(al_reverse(fixed), al_head(tl));
          }
        }
      } else if (al_truthy(xa_umac_xam_pfx_p(pn)) || al_truthy(xa_chk_bad_bind_p(pn, nullptr))) {
        throw std::runtime_error(al_str(al_cat("Invalid defmacro parameter ", al_cat(pn, al_cat(" in ", mname)))));
      } else if (!(al_is_null(xa_avl_get(pn, seen)))) {
        throw std::runtime_error(al_str(al_cat("Duplicate defmacro parameter ", al_cat(pn, al_cat(" in ", mname)))));
      } else {
        return xa_umac_parse_params_loop(tl, xa_avl_put(pn, true, seen), al_cons(p, fixed), mname);
      }
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Malformed parameter list in defmacro ", mname)));
  }
}

/// Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem.
[[nodiscard]] AlVal xa_umac_gs_prefix(auto s) {
  if (al_is_null(al_is_sym(s))) {
    return nullptr;
  } else {
    const auto st = al_str(s);
    const auto n = al_len(st);
    if ((n >= int64_t{2}) && al_equal(al_at(st, (n - int64_t{1})), int64_t{35})) {
      return al_sub(st, int64_t{0}, (n - int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates.
[[nodiscard]] AlVal xa_umac_rw_gs_vec(auto xs, auto depth, auto kstk) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_umac_rw_gs_cont(xs, kstk);
  } else {
    return xa_umac_rw_gs_eval(
      al_head(xs),
      true,
      depth,
      al_cons(al_list(int64_t{4}, al_tail(xs), depth), kstk)
    );
  }
}

/// CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`.
[[nodiscard]] AlVal xa_umac_rw_gs_eval(auto expr, auto qqmode, auto depth, auto kstk) {
  if (al_is_null(al_is_pair(expr))) {
    if (al_truthy(qqmode) && al_equal(depth, int64_t{0})) {
      const auto pfx = xa_umac_gs_prefix(expr);
      if (al_is_null(pfx)) {
        return xa_umac_rw_gs_cont(expr, kstk);
      } else {
        return xa_umac_rw_gs_cont(
          al_list(al_sym("unquote"), al_list(al_sym("__xam_mg"), al_sym("__xam_mid"), pfx)),
          kstk
        );
      }
    } else {
      return xa_umac_rw_gs_cont(expr, kstk);
    }
  } else if (al_truthy(qqmode)) {
    const auto hd = al_head(expr);
    const auto tl = al_tail(expr);
    if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
      return xa_umac_rw_gs_vec(tl, depth, al_cons(al_list(int64_t{1}, hd), kstk));
    } else if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
        al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (al_equal(depth, int64_t{0})) {
        return xa_umac_rw_gs_eval(
          al_head(tl),
          nullptr,
          int64_t{0},
          al_cons(al_list(
            (al_equal(al_string_downcase(al_str(hd)), "unquote-splicing") ? int64_t{3} : int64_t{2}),
            hd
          ), kstk)
        );
      } else {
        return xa_umac_rw_gs_eval(
          al_head(tl),
          true,
          (depth - int64_t{1}),
          al_cons(al_list(int64_t{2}, hd), kstk)
        );
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xa_umac_rw_gs_eval(
        al_head(tl),
        true,
        (depth + int64_t{1}),
        al_cons(al_list(int64_t{2}, hd), kstk)
      );
    } else {
      return xa_umac_rw_gs_eval(hd, true, depth, al_cons(al_list(int64_t{0}, tl, true, depth), kstk));
    }
  } else {
    const auto hd = al_head(expr);
    const auto tl = al_tail(expr);
    if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "quote") ||
        al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit"))) {
      return xa_umac_rw_gs_cont(expr, kstk);
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xa_umac_rw_gs_eval(
        al_head(tl),
        true,
        int64_t{0},
        al_cons(al_list(int64_t{2}, hd), kstk)
      );
    } else {
      return xa_umac_rw_gs_eval(
        hd,
        nullptr,
        int64_t{0},
        al_cons(al_list(int64_t{0}, tl, nullptr, int64_t{0}), kstk)
      );
    }
  }
}

/// Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter.
[[nodiscard]] AlVal xa_umac_rw_gs_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      return xa_umac_rw_gs_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else if (al_equal(kind, int64_t{1})) {
      return xa_umac_rw_gs_cont(al_cons(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(kind, int64_t{3})) {
      return xa_umac_rw_gs_cont(
        al_list(al_nth(int64_t{1}, fr), al_list(al_sym("__xam_spl"), val)),
        rem
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_umac_rw_gs_vec(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else {
      return xa_umac_rw_gs_cont(al_list(al_nth(int64_t{1}, fr), val), rem);
    }
  }
}

/// Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch).
[[nodiscard]] AlVal xa_umac_parse_mg_id_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (al_equal(c, int64_t{95})) {
      if (i > int64_t{5}) {
        return acc;
      } else {
        return int64_t{-1};
      }
    } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_umac_parse_mg_id_loop(
        s,
        (i + int64_t{1}),
        n,
        ((acc * int64_t{10}) + (c - int64_t{48}))
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely).
// local
[[nodiscard]] AlVal xa_umac_max_mg_sym(auto x, auto best) {
  const auto raw = al_str(x);
  const auto n = al_len(raw);
  if ((n > int64_t{6}) && (al_at_c<0>(raw) == int64_t{95}) && (al_at_c<1>(raw) == int64_t{95})) {
    const auto s = al_string_downcase(raw);
    if (al_string_eq_at(s, int64_t{0}, "__mg_")) {
      const auto v = xa_umac_parse_mg_id_loop(s, int64_t{5}, n, int64_t{0});
      if (v > best) {
        return v;
      } else {
        return best;
      }
    } else {
      return best;
    }
  } else {
    return best;
  }
}

/// Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair.
// local
[[nodiscard]] AlVal xa_umac_max_mg_spine(auto x, auto rem, auto best) {
  if (al_is_pair(x)) {
    const auto a = al_head(x);
    if (al_is_pair(a)) {
      return xa_umac_max_mg_spine(a, al_cons(al_tail(x), rem), best);
    } else if (al_is_sym(a)) {
      return xa_umac_max_mg_spine(al_tail(x), rem, xa_umac_max_mg_sym(a, best));
    } else if (al_is_vec(a)) {
      return xa_umac_max_mg_spine(al_tail(x), xa_umac_push_vec(a, int64_t{0}, al_len(a), rem), best);
    } else {
      return xa_umac_max_mg_spine(al_tail(x), rem, best);
    }
  } else if (al_is_sym(x)) {
    return xa_umac_max_mg_loop(rem, xa_umac_max_mg_sym(x, best));
  } else if (al_is_vec(x)) {
    return xa_umac_max_mg_loop(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), best);
  } else {
    return xa_umac_max_mg_loop(rem, best);
  }
}

/// Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide.
[[nodiscard]] AlVal xa_umac_max_mg_loop(auto stk, auto best) {
  if (al_is_null(stk)) {
    return best;
  } else {
    return xa_umac_max_mg_spine(al_head(stk), al_tail(stk), best);
  }
}

/// Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions.
[[nodiscard]] AlVal xa_umac_mg_uniq_loop(auto stk, auto seen, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto raw = al_str(x);
      const auto n = al_len(raw);
      if ((n > int64_t{6}) && (al_at_c<0>(raw) == int64_t{95}) && (al_at_c<1>(raw) == int64_t{95})) {
        const auto s = al_string_downcase(raw);
        const auto v = al_if(al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_"), [&]() { return xa_umac_parse_mg_id_loop(s, int64_t{5}, n, int64_t{0}); }, [&]() { return int64_t{-1}; });
        if ((v >= int64_t{0}) && al_is_null(xa_sb_has_p(s, seen))) {
          return xa_umac_mg_uniq_loop(rem, xa_avl_put(s, true, seen), al_cons(s, acc));
        } else {
          return xa_umac_mg_uniq_loop(rem, seen, acc);
        }
      } else {
        return xa_umac_mg_uniq_loop(rem, seen, acc);
      }
    } else if (al_is_pair(x)) {
      return xa_umac_mg_uniq_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), seen, acc);
    } else if (al_is_vec(x)) {
      return xa_umac_mg_uniq_loop(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), seen, acc);
    } else {
      return xa_umac_mg_uniq_loop(rem, seen, acc);
    }
  }
}

/// Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches.
[[nodiscard]] AlVal xa_umac_list_to_avl(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_umac_list_to_avl(al_tail(xs), xa_avl_put(al_head(xs), true, acc));
  }
}

/// Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them.
[[nodiscard]] AlVal xa_umac_mg_ids_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto raw = al_str(x);
      const auto n = al_len(raw);
      if ((n > int64_t{6}) && (al_at_c<0>(raw) == int64_t{95}) && (al_at_c<1>(raw) == int64_t{95})) {
        const auto s = al_string_downcase(raw);
        const auto v = al_if(al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_"), [&]() { return xa_umac_parse_mg_id_loop(s, int64_t{5}, n, int64_t{0}); }, [&]() { return int64_t{-1}; });
        return xa_umac_mg_ids_loop(
          rem,
          al_if((v >= int64_t{0}), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
        );
      } else {
        return xa_umac_mg_ids_loop(rem, acc);
      }
    } else if (al_is_pair(x)) {
      return xa_umac_mg_ids_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_vec(x)) {
      return xa_umac_mg_ids_loop(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), acc);
    } else {
      return xa_umac_mg_ids_loop(rem, acc);
    }
  }
}

/// Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
/// dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
[[nodiscard]] AlVal xa_umac_add_struct_ops(auto sname, auto fields, auto f, auto hmap) {
  if (!al_is_pair(fields)) {
    return hmap;
  } else {
    const auto fl = al_head(fields);
    const auto fn = al_string_downcase(al_str(al_if(al_is_pair(fl), [&]() { return al_head(fl); }, [&]() { return fl; })));
    [[maybe_unused]] const auto _x_th_1 = hmap;
    [[maybe_unused]] const auto _x_th_2 = xa_avl_put(al_cat(sname, al_cat("-", fn)), f, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_avl_put(al_cat(sname, al_cat("-with-", fn)), f, _x_th_2);
    return xa_umac_add_struct_ops(sname, al_tail(fields), f, _x_th_3);
  }
}

/// Index generated ADT constructor variant names back to their defining `data` form.
[[nodiscard]] AlVal xa_umac_add_data_ops(auto vars, auto f, auto hmap) {
  if (al_is_null(vars)) {
    return hmap;
  } else {
    const auto v = al_head(vars);
    const auto vn = al_string_downcase(al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })));
    const auto h1 = xa_avl_put(vn, f, hmap);
    return xa_umac_add_data_ops(al_tail(vars), f, h1);
  }
}

/// Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision).
// local
[[nodiscard]] AlVal xa_umac_fev_put_op(auto harity, auto nm) {
  if (al_is_null(harity)) {
    return nullptr;
  } else if (al_has(harity, nm)) {
    if (al_equal(al_get(harity, nm), int64_t{-1})) {
      return harity;
    } else {
      return nullptr;
    }
  } else {
    return al_put(harity, nm, int64_t{-1});
  }
}

/// Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input.
// local
[[nodiscard]] AlVal xa_umac_fev_sym_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xa_umac_fev_sym_list(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return nullptr;
  }
}

/// Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`.
// local
[[nodiscard]] AlVal xa_umac_fev_add_fops(auto pfx, auto fs, auto with_p, auto harity) {
  if (al_is_null(harity) || al_is_null(fs)) {
    return harity;
  } else if (!al_is_pair(fs)) {
    return nullptr;
  } else {
    const auto fl = al_head(fs);
    const auto fsym = al_if(al_is_pair(fl), [&]() { return al_head(fl); }, [&]() { return fl; });
    if ((!al_is_sym(fsym)) || al_is_null(fsym)) {
      return nullptr;
    } else {
      const auto fn = al_string_downcase(al_str(fsym));
      const auto h1 = xa_umac_fev_put_op(harity, al_cat(pfx, al_cat("-", fn)));
      return xa_umac_fev_add_fops(
        pfx,
        al_tail(fs),
        with_p,
        al_if(al_truthy(with_p), [&]() { return xa_umac_fev_put_op(h1, al_cat(pfx, al_cat("-with-", fn))); }, [&]() { return h1; })
      );
    }
  }
}

/// Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`.
// local
[[nodiscard]] AlVal xa_umac_fev_add_dvars(auto vs, auto harity) {
  if (al_is_null(harity) || al_is_null(vs)) {
    return harity;
  } else if (!al_is_pair(vs)) {
    return nullptr;
  } else {
    const auto v = al_head(vs);
    const auto vsym = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    if ((!al_is_sym(vsym)) || al_is_null(vsym)) {
      return nullptr;
    } else {
      const auto vn = al_string_downcase(al_str(vsym));
      const auto h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, vn), al_cat(vn, "-p"));
      return xa_umac_fev_add_dvars(
        al_tail(vs),
        al_if(al_is_pair(v), [&]() { return xa_umac_fev_add_fops(vn, al_tail(v), nullptr, h1); }, [&]() { return h1; })
      );
    }
  }
}

/// Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
/// ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
[[nodiscard]] AlVal xa_umac_fev_add_tdecl(auto hhd, auto hf, auto harity) {
  if (al_equal(hhd, "type")) {
    return harity;
  } else if (!(al_is_pair(al_tail(hf)) && al_truthy(xa_proper_list_p(hf)))) {
    return nullptr;
  } else {
    const auto hdr = al_nth(int64_t{1}, hf);
    const auto tsym = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
    if ((!al_is_sym(tsym)) || al_is_null(tsym)) {
      return nullptr;
    } else {
      const auto tn = al_string_downcase(al_str(tsym));
      if (al_equal(hhd, "data")) {
        if (al_is_pair(al_tail(al_tail(hf)))) {
          return xa_umac_fev_add_dvars(
            al_tail(al_tail(hf)),
            xa_umac_fev_put_op(harity, al_cat(tn, "-p"))
          );
        } else {
          return nullptr;
        }
      } else {
        const auto tps = al_if(al_is_pair(hdr), [&]() { return xa_umac_fev_sym_list(al_tail(hdr), nullptr); }, [&]() { return al_cons(true, nullptr); });
        if (al_is_null(tps)) {
          return nullptr;
        } else {
          const auto fs = xa_mac_struct_fields_in_with(hf, nullptr, xa_str_list_to_avl(al_tail(tps), nullptr));
          const auto mp = xa_split_mod_prefix(tn);
          const auto mknm = al_cat(al_head(mp), al_cat("make-", al_tail(mp)));
          const auto h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, mknm), al_cat(tn, "-p"));
          return xa_umac_fev_add_fops(tn, fs, true, h1);
        }
      }
    }
  }
}

/// Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers.
[[nodiscard]] AlVal xa_umac_index_helpers_in(auto forms, auto vmap, auto tmap, auto allow_pre) {
  if (al_is_null(forms)) {
    return al_cons(vmap, tmap);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xa_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xa_list_len(f) >= int64_t{4}) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto nm = al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f))));
        if (al_truthy(al_nth(int64_t{2}, sig)) || al_truthy(xa_umac_xam_bad_p(nm, allow_pre))) {
          return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
        } else {
          return xa_umac_index_helpers_in(al_tail(forms), xa_avl_put(nm, f, vmap), tmap, allow_pre);
        }
      } else if (al_equal(hn, "type") &&
        al_equal(xa_list_len(f), int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        if (al_truthy(xa_umac_xam_bad_p(tn, allow_pre))) {
          return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
        } else {
          return xa_umac_index_helpers_in(al_tail(forms), vmap, xa_avl_put(tn, f, tmap), allow_pre);
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sn = al_nth(int64_t{0}, hinfo);
        if (al_truthy(xa_umac_xam_bad_p(sn, allow_pre))) {
          return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
        } else {
          const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
          const auto fields = xa_mac_struct_fields_in_with(f, nullptr, tpset);
          const auto mp = xa_split_mod_prefix(sn);
          const auto mknm = al_cat(al_head(mp), al_cat("make-", al_tail(mp)));
          const auto v1 = xa_avl_put(mknm, f, xa_avl_put(al_cat(sn, "-p"), f, vmap));
          const auto v2 = xa_umac_add_struct_ops(sn, fields, f, v1);
          const auto t1 = xa_avl_put(sn, f, tmap);
          return xa_umac_index_helpers_in(al_tail(forms), v2, t1, allow_pre);
        }
      } else if (al_equal(hn, "data") &&
        (xa_list_len(f) >= int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        if (al_truthy(xa_umac_xam_bad_p(tn, allow_pre))) {
          return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
        } else {
          const auto v1 = xa_avl_put(al_cat(tn, "-p"), f, vmap);
          const auto v2 = xa_umac_add_data_ops(al_tail(al_tail(f)), f, v1);
          const auto t1 = xa_avl_put(tn, f, tmap);
          return xa_umac_index_helpers_in(al_tail(forms), v2, t1, allow_pre);
        }
      } else {
        return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
      }
    } else {
      return xa_umac_index_helpers_in(al_tail(forms), vmap, tmap, allow_pre);
    }
  }
}

/// Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis.
[[nodiscard]] AlVal xa_umac_bind_one_avl(auto p, auto lex) {
  const auto s = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
  if (al_is_sym(s) && (!al_is_null(s))) {
    const auto sn = al_string_downcase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return xa_avl_put(sn, true, lex);
    }
  } else {
    return lex;
  }
}

/// Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set.
[[nodiscard]] AlVal xa_umac_bind_ps_avl(auto ps, auto lex) {
  if (al_is_null(ps)) {
    return lex;
  } else if (al_is_pair(ps)) {
    return xa_umac_bind_ps_avl(al_tail(ps), xa_umac_bind_one_avl(al_head(ps), lex));
  } else {
    return xa_umac_bind_one_avl(ps, lex);
  }
}

/// Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
/// from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
[[nodiscard]] AlVal xa_umac_pat_lex_avl(auto stk, auto lex) {
  return xa_mod_pat_bind_loop(stk, lex);
}

/// Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
/// `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
[[nodiscard]] AlVal xa_umac_clause_pat_lex_avl(auto pat, auto lex) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return lex;
  } else {
    return xa_umac_pat_lex_avl(al_list(pat), lex);
  }
}

/// Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist.
[[nodiscard]] AlVal xa_umac_push_lex_list(auto xs, auto lex, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xa_umac_push_lex_list(al_tail(xs), lex, al_cons(al_cons(al_head(xs), lex), stk));
  } else {
    return al_cons(al_cons(xs, lex), stk);
  }
}

/// Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions.
[[nodiscard]] AlVal xa_umac_push_qq_unq(auto stk, auto lex, auto out) {
  if (al_is_null(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_null(al_is_pair(e))) {
      return xa_umac_push_qq_unq(rem, lex, out);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xa_umac_push_qq_unq(xa_chk_push_qq_list(tl, d, rem), lex, out);
      } else if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (al_equal(d, int64_t{0})) {
          return xa_umac_push_qq_unq(rem, lex, al_cons(al_cons(al_head(tl), lex), out));
        } else {
          return xa_umac_push_qq_unq(al_cons(al_cons(al_head(tl), (d - int64_t{1})), rem), lex, out);
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xa_umac_push_qq_unq(al_cons(al_cons(al_head(tl), (d + int64_t{1})), rem), lex, out);
      } else {
        return xa_umac_push_qq_unq(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)), lex, out);
      }
    }
  }
}

/// Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set.
[[nodiscard]] AlVal xa_umac_scan_let_bnds(auto bnds, auto lex, auto blex, auto is_st, auto stk) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(stk, blex);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), al_if(al_truthy(is_st), [&]() { return blex; }, [&]() { return lex; })), stk);
      const auto nb = xa_umac_bind_one_avl(al_head(b), blex);
      return xa_umac_scan_let_bnds(al_tail(bnds), lex, nb, is_st, s1);
    } else {
      const auto nb = al_if(al_is_pair(b), [&]() { return xa_umac_bind_one_avl(al_head(b), blex); }, [&]() { return xa_umac_bind_one_avl(b, blex); });
      return xa_umac_scan_let_bnds(al_tail(bnds), lex, nb, is_st, stk);
    }
  }
}

/// Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning.
[[nodiscard]] AlVal xa_umac_scan_case_cls(auto cls, auto lex, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_umac_scan_case_cls(al_tail(cls), lex, xa_umac_push_lex_list(al_tail(cl), lex, stk));
    } else {
      return xa_umac_scan_case_cls(al_tail(cls), lex, stk);
    }
  }
}

/// Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in.
[[nodiscard]] AlVal xa_umac_push_pat_ctors(auto pstk, auto lex, auto stk) {
  if (al_is_null(pstk)) {
    return stk;
  } else {
    const auto p = al_head(pstk);
    const auto rem = al_tail(pstk);
    if (al_is_null(al_is_pair(p))) {
      return xa_umac_push_pat_ctors(rem, lex, stk);
    } else {
      const auto hd = al_head(p);
      if (al_is_null(al_is_sym(hd))) {
        return xa_umac_push_pat_ctors(rem, lex, stk);
      } else {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_umac_push_pat_ctors(rem, lex, stk);
        } else if (al_equal(hn, "or") ||
          al_equal(hn, "cons") ||
          al_equal(hn, "list") ||
          al_equal(hn, "vec") ||
          al_equal(hn, "and") ||
          al_equal(hn, "as")) {
          return xa_umac_push_pat_ctors(xa_mod_push_any(al_tail(p), rem), lex, stk);
        } else {
          return xa_umac_push_pat_ctors(
            xa_mod_push_any(al_tail(p), rem),
            lex,
            al_cons(al_cons(hd, lex), stk)
          );
        }
      }
    }
  }
}

/// Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed.
[[nodiscard]] AlVal xa_umac_scan_match_cls(auto cls, auto isrecv, auto lex, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_umac_scan_match_cls(al_tail(cls), isrecv, lex, stk);
    } else {
      const auto pat = al_head(cl);
      const auto crem = al_tail(cl);
      if (al_truthy(isrecv) &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        return xa_umac_scan_match_cls(
          al_tail(cls),
          isrecv,
          lex,
          al_cons(al_cons(al_nth(int64_t{1}, pat), lex), xa_umac_push_lex_list(crem, lex, stk))
        );
      } else {
        const auto nlex = xa_umac_clause_pat_lex_avl(pat, lex);
        [[maybe_unused]] const auto _x_th_1 = xa_umac_push_lex_list(
          xa_mpat_dflt_exprs(pat),
          lex,
          xa_umac_push_lex_list(crem, nlex, stk)
        );
        [[maybe_unused]] const auto _x_th_2 = xa_umac_push_pat_ctors(al_list(pat), lex, _x_th_1);
        return xa_umac_scan_match_cls(al_tail(cls), isrecv, lex, _x_th_2);
      }
    }
  }
}

/// Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`.
// local
[[nodiscard]] AlVal xa_umac_scan_some(auto hn, auto args, auto lex, auto rem) {
  const auto spec = al_head(args);
  const auto bs = al_if((al_is_pair(spec) && al_is_sym(al_head(spec))), [&]() { return al_list(spec); }, [&]() { return spec; });
  const auto pr = xa_umac_scan_let_bnds(bs, lex, lex, true, rem);
  const auto rest = al_tail(args);
  if (al_equal(hn, "if-some")) {
    const auto s1 = al_if((al_is_pair(rest) && al_is_pair(al_tail(rest))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, rest), lex), al_head(pr)); }, [&]() { return al_head(pr); });
    if (al_is_pair(rest)) {
      return al_cons(al_cons(al_head(rest), al_tail(pr)), s1);
    } else {
      return s1;
    }
  } else {
    return xa_umac_push_lex_list(rest, al_tail(pr), al_head(pr));
  }
}

/// Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else.
// local
[[nodiscard]] AlVal xa_umac_scan_ifmatch(auto hn, auto args, auto lex, auto rem) {
  const auto pat = al_head(args);
  const auto scr = al_nth(int64_t{1}, args);
  const auto rest = al_tail(al_tail(args));
  const auto nlex = xa_mod_pat_bind_loop(al_list(pat), lex);
  const auto s0 = [&]() -> AlVal {
    if (al_equal(hn, "if-match")) {
      const auto s1 = al_if((al_is_pair(rest) && al_is_pair(al_tail(rest))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, rest), lex), rem); }, [&]() { return rem; });
      if (al_is_pair(rest)) {
        return al_cons(al_cons(al_head(rest), nlex), s1);
      } else {
        return s1;
      }
    } else {
      return xa_umac_push_lex_list(rest, nlex, rem);
    }
  }();
  return al_cons(al_cons(scr, lex), xa_umac_push_pat_ctors(
    al_list(pat),
    lex,
    xa_umac_push_lex_list(xa_mpat_dflt_exprs(pat), lex, s0)
  ));
}

/// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability.
[[nodiscard]] AlVal xa_umac_scan_eval_syms(auto stk, auto out) {
  if (al_is_null(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto lex = al_tail(it);
    if (al_is_sym(e)) {
      const auto sn = al_string_downcase(al_str(e));
      if (!(al_is_null(xa_avl_get(sn, lex)))) {
        return xa_umac_scan_eval_syms(rem, out);
      } else {
        return xa_umac_scan_eval_syms(rem, al_cons(sn, out));
      }
    } else if (al_is_null(al_is_pair(e))) {
      return xa_umac_scan_eval_syms(rem, out);
    } else if (al_is_null(al_is_sym(al_head(e)))) {
      return xa_umac_scan_eval_syms(xa_umac_push_lex_list(e, lex, rem), out);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      const auto hn = al_string_downcase(al_str(al_head(e)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_umac_scan_eval_syms(rem, out);
      } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
        return xa_umac_scan_eval_syms(
          xa_umac_push_qq_unq(al_list(al_cons(al_head(args), int64_t{0})), lex, rem),
          out
        );
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args)) {
        const auto pr = xa_umac_scan_let_bnds(al_head(args), lex, lex, al_equal(hn, "let*"), rem);
        return xa_umac_scan_eval_syms(
          xa_umac_push_lex_list(al_tail(args), al_tail(pr), al_head(pr)),
          out
        );
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto nlex = xa_umac_bind_ps_avl(al_head(args), lex);
        return xa_umac_scan_eval_syms(
          al_cons(al_cons(al_nth(int64_t{1}, args), lex), xa_umac_push_lex_list(al_tail(al_tail(args)), nlex, rem)),
          out
        );
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto nlex = xa_umac_bind_ps_avl(al_head(args), lex);
        return xa_umac_scan_eval_syms(xa_umac_push_lex_list(al_tail(args), nlex, rem), out);
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        return xa_umac_scan_eval_syms(
          al_cons(al_cons(al_head(args), lex), xa_umac_scan_case_cls(al_tail(args), lex, rem)),
          out
        );
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        return xa_umac_scan_eval_syms(
          al_cons(al_cons(al_head(args), lex), xa_umac_scan_match_cls(al_tail(args), nullptr, lex, rem)),
          out
        );
      } else if (al_equal(hn, "recv-match")) {
        return xa_umac_scan_eval_syms(xa_umac_scan_match_cls(args, true, lex, rem), out);
      } else if (al_truthy(xa_str_in(hn, "if-some", "when-some")) && al_is_pair(args)) {
        return xa_umac_scan_eval_syms(xa_umac_scan_some(hn, args, lex, rem), out);
      } else if (al_truthy(xa_str_in(hn, "if-match", "when-match")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        return xa_umac_scan_eval_syms(xa_umac_scan_ifmatch(hn, args, lex, rem), out);
      } else {
        return xa_umac_scan_eval_syms(
          al_cons(al_cons(hd, lex), xa_umac_push_lex_list(args, lex, rem)),
          out
        );
      }
    }
  }
}

/// Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree.
[[nodiscard]] AlVal xa_umac_all_syms_loop(auto stk, auto out) {
  if (al_is_null(stk)) {
    return out;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      return xa_umac_all_syms_loop(rem, al_cons(al_string_downcase(al_str(e)), out));
    } else if (al_is_pair(e)) {
      return xa_umac_all_syms_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), out);
    } else if (al_is_vec(e)) {
      return xa_umac_all_syms_loop(xa_umac_push_vec(e, int64_t{0}, al_len(e), rem), out);
    } else {
      return xa_umac_all_syms_loop(rem, out);
    }
  }
}

/// Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist.
[[nodiscard]] AlVal xa_umac_tag_type_syms(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_umac_tag_type_syms(al_tail(syms), al_cons(al_cons(true, al_head(syms)), acc));
  }
}

/// Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist.
[[nodiscard]] AlVal xa_umac_tag_val_syms(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_umac_tag_val_syms(al_tail(syms), al_cons(al_cons(nullptr, al_head(syms)), acc));
  }
}

/// Collect type-namespace symbols referenced in a `struct` definition's field annotations.
[[nodiscard]] AlVal xa_umac_struct_field_type_syms(auto fields, auto acc) {
  if (al_is_null(al_is_pair(fields))) {
    return acc;
  } else {
    const auto fl = al_head(fields);
    if (al_is_pair(fl) && al_is_pair(al_tail(fl))) {
      return xa_umac_struct_field_type_syms(
        al_tail(fields),
        xa_umac_tag_type_syms(
          xa_umac_all_syms_loop(al_list(al_nth(int64_t{1}, fl)), nullptr),
          acc
        )
      );
    } else {
      return xa_umac_struct_field_type_syms(al_tail(fields), acc);
    }
  }
}

/// Collect type-namespace symbols referenced in a `data` ADT's variant field annotations.
[[nodiscard]] AlVal xa_umac_data_var_type_syms(auto vars, auto acc) {
  if (al_is_null(al_is_pair(vars))) {
    return acc;
  } else {
    const auto v = al_head(vars);
    if (al_is_pair(v) && al_is_pair(al_tail(v))) {
      return xa_umac_data_var_type_syms(
        al_tail(vars),
        xa_umac_struct_field_type_syms(al_tail(v), acc)
      );
    } else {
      return xa_umac_data_var_type_syms(al_tail(vars), acc);
    }
  }
}

/// Collect type-namespace symbols referenced in a function's parameter type annotations.
[[nodiscard]] AlVal xa_umac_param_type_syms(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      return xa_umac_param_type_syms(
        al_tail(ps),
        xa_umac_tag_type_syms(
          xa_umac_all_syms_loop(al_list(al_nth(int64_t{1}, p)), nullptr),
          acc
        )
      );
    } else {
      return xa_umac_param_type_syms(al_tail(ps), acc);
    }
  }
}

/// Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox.
[[nodiscard]] AlVal xa_umac_param_ref_evals(auto ps, auto lex, auto stk) {
  if (al_is_null(al_is_pair(ps))) {
    return stk;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
      return xa_umac_param_ref_evals(
        al_tail(ps),
        lex,
        al_cons(al_cons(al_nth(int64_t{2}, p), lex), stk)
      );
    } else {
      return xa_umac_param_ref_evals(al_tail(ps), lex, stk);
    }
  }
}

/// Check whether a return type annotation carries a refinement predicate.
[[nodiscard]] AlVal xa_umac_ret_ref_p(auto rt) {
  return (!(al_is_null(al_tail(xa_split_ret_refinement_in(rt, nullptr, nullptr)))));
}

/// Collect type-namespace symbols referenced inside a return-type annotation.
[[nodiscard]] AlVal xa_umac_ret_type_syms(auto rt, auto acc) {
  return xa_umac_tag_type_syms(xa_umac_all_syms_loop(al_list(rt), nullptr), acc);
}

/// Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability.
[[nodiscard]] AlVal xa_umac_ret_ref_evals(auto rt, auto lex, auto stk) {
  if (al_truthy(xa_umac_ret_ref_p(rt))) {
    return al_cons(al_cons(al_nth(int64_t{1}, rt), xa_avl_put("result", true, lex)), stk);
  } else {
    return stk;
  }
}

/// Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in.
[[nodiscard]] AlVal xa_umac_filter_data_syms(auto syms, auto vmap, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto nm = al_head(syms);
    const auto hit = xa_avl_get(nm, vmap);
    if ((!al_is_null(hit)) &&
      al_is_pair(al_tail(hit)) &&
      al_is_sym(al_head(al_tail(hit))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(hit)))), "data")) {
      return xa_umac_filter_data_syms(al_tail(syms), vmap, al_cons(al_cons(nullptr, nm), acc));
    } else {
      return xa_umac_filter_data_syms(al_tail(syms), vmap, acc);
    }
  }
}

/// Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form.
[[nodiscard]] AlVal xa_umac_helper_extra_syms(auto hf, auto vmap) {
  const auto hhd = al_string_downcase(al_str(al_head(hf)));
  if (al_equal(hhd, "struct") || al_equal(hhd, "defstruct")) {
    return xa_umac_struct_field_type_syms(al_tail(al_tail(hf)), nullptr);
  } else if (al_equal(hhd, "data")) {
    return xa_umac_data_var_type_syms(al_tail(al_tail(hf)), nullptr);
  } else if (al_equal(hhd, "type")) {
    return xa_umac_tag_type_syms(
      xa_umac_all_syms_loop(al_list(al_nth(int64_t{2}, hf)), nullptr),
      nullptr
    );
  } else if (al_equal(hhd, "def") ||
    al_equal(hhd, "defun") ||
    al_equal(hhd, "def-") ||
    al_equal(hhd, "defun-local")) {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(hf))));
    const auto hlex = xa_umac_bind_ps_avl(al_nth(int64_t{2}, hf), nullptr);
    const auto ts1 = xa_umac_param_type_syms(al_nth(int64_t{2}, hf), nullptr);
    const auto ts2 = al_if(al_truthy(al_head(sig)), [&]() { return xa_umac_ret_type_syms(al_nth(int64_t{1}, sig), ts1); }, [&]() { return ts1; });
    const auto rstk0 = xa_umac_param_ref_evals(al_nth(int64_t{2}, hf), hlex, nullptr);
    const auto rstk = al_if(al_truthy(al_head(sig)), [&]() { return xa_umac_ret_ref_evals(al_nth(int64_t{1}, sig), hlex, rstk0); }, [&]() { return rstk0; });
    const auto rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, nullptr), ts2);
    const auto hbody = al_nth(int64_t{4}, sig);
    return xa_umac_filter_data_syms(xa_umac_all_syms_loop(al_list(hbody), nullptr), vmap, rsyms);
  } else {
    return nullptr;
  }
}

/// Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro).
[[nodiscard]] AlVal xa_umac_reach_loop(auto todo, auto vmap, auto tmap, auto all_mset, auto vseen, auto tseen, auto forms_acc) {
  if (al_is_null(todo)) {
    return al_cons(true, forms_acc);
  } else {
    const auto it = al_head(todo);
    const auto is_treq = al_head(it);
    const auto nm = al_tail(it);
    const auto rem = al_tail(todo);
    if (al_truthy(is_treq)) {
      if (!(al_is_null(xa_avl_get(nm, tseen)))) {
        return xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc);
      } else {
        const auto hit = xa_avl_get(nm, tmap);
        if (al_is_null(hit)) {
          return xa_umac_reach_loop(
            rem,
            vmap,
            tmap,
            all_mset,
            vseen,
            xa_avl_put(nm, true, tseen),
            forms_acc
          );
        } else {
          const auto hf = al_tail(hit);
          const auto hnm0 = al_string_downcase(al_str(al_if(al_is_pair(al_nth(int64_t{1}, hf)), [&]() { return al_head(al_nth(int64_t{1}, hf)); }, [&]() { return al_nth(int64_t{1}, hf); })));
          const auto already = (!(al_is_null(xa_avl_get(hnm0, tseen))));
          const auto tseen1 = xa_avl_put(nm, true, xa_avl_put(hnm0, true, tseen));
          const auto facc1 = al_if(al_truthy(already), [&]() { return forms_acc; }, [&]() { return al_cons(hf, forms_acc); });
          const auto hsyms = al_if(al_truthy(already), [&]() { return nullptr; }, [&]() { return xa_umac_helper_extra_syms(hf, vmap); });
          return xa_umac_reach_loop(
            xa_rev_prepend(hsyms, rem),
            vmap,
            tmap,
            all_mset,
            vseen,
            tseen1,
            facc1
          );
        }
      }
    } else if (!(al_is_null(xa_avl_get(nm, all_mset)))) {
      return al_cons(nullptr, nullptr);
    } else if (!(al_is_null(xa_avl_get(nm, vseen)))) {
      return xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc);
    } else {
      const auto hit = xa_avl_get(nm, vmap);
      if (al_is_null(hit)) {
        return xa_umac_reach_loop(
          rem,
          vmap,
          tmap,
          all_mset,
          xa_avl_put(nm, true, vseen),
          tseen,
          forms_acc
        );
      } else {
        const auto hf = al_tail(hit);
        const auto hhd = al_string_downcase(al_str(al_head(hf)));
        const auto is_type = (al_equal(hhd, "struct") ||
          al_equal(hhd, "defstruct") ||
          al_equal(hhd, "data") ||
          al_equal(hhd, "type"));
        const auto hnm0 = al_string_downcase(al_str(al_if(al_is_pair(al_nth(int64_t{1}, hf)), [&]() { return al_head(al_nth(int64_t{1}, hf)); }, [&]() { return al_nth(int64_t{1}, hf); })));
        const auto vseen1 = al_if(al_truthy(is_type), [&]() { return xa_avl_put(nm, true, vseen); }, [&]() { return xa_avl_put(nm, true, xa_avl_put(hnm0, true, vseen)); });
        const auto tseen1 = al_if(al_truthy(is_type), [&]() { return xa_avl_put(hnm0, true, tseen); }, [&]() { return tseen; });
        const auto already = (al_truthy(is_type) ? (!(al_is_null(xa_avl_get(hnm0, tseen)))) : (!(al_is_null(xa_avl_get(hnm0, vseen)))));
        const auto facc1 = al_if(al_truthy(already), [&]() { return forms_acc; }, [&]() { return al_cons(hf, forms_acc); });
        const auto is_def = (al_equal(hhd, "def") ||
          al_equal(hhd, "defun") ||
          al_equal(hhd, "def-") ||
          al_equal(hhd, "defun-local"));
        const auto hbody = al_if((al_truthy(is_def) && al_is_null(already)), [&]() { return al_nth(int64_t{4}, xa_split_defun_sig(al_tail(al_tail(al_tail(hf))))); }, [&]() { return nullptr; });
        const auto hlex = al_if((al_truthy(is_def) && al_is_null(already)), [&]() { return xa_umac_bind_ps_avl(al_nth(int64_t{2}, hf), nullptr); }, [&]() { return nullptr; });
        const auto hsyms0 = [&]() -> AlVal {
          if (al_truthy(already)) {
            return nullptr;
          } else {
            return xa_umac_tag_val_syms(
              xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, nullptr), nullptr),
              nullptr
            );
          }
        }();
        const auto hsyms1 = al_if((al_truthy(is_def) && al_is_null(already)), [&]() { return xa_umac_filter_type_syms(xa_umac_all_syms_loop(al_list(hbody), nullptr), tmap, hsyms0); }, [&]() { return hsyms0; });
        const auto hsyms = al_if(al_truthy(already), [&]() { return nullptr; }, [&]() { return xa_rev_prepend(xa_umac_helper_extra_syms(hf, vmap), hsyms1); });
        return xa_umac_reach_loop(
          xa_rev_prepend(hsyms, rem),
          vmap,
          tmap,
          all_mset,
          vseen1,
          tseen1,
          facc1
        );
      }
    }
  }
}

/// Deduplicate reachable helper forms across multiple ready macros in the same expansion wave.
[[nodiscard]] AlVal xa_umac_merge_helpers(auto hfs, auto hseen, auto acc) {
  if (al_is_null(hfs)) {
    return al_cons(hseen, acc);
  } else {
    const auto hf = al_head(hfs);
    const auto hhd = al_string_downcase(al_str(al_head(hf)));
    const auto is_type = (al_equal(hhd, "struct") ||
      al_equal(hhd, "defstruct") ||
      al_equal(hhd, "data") ||
      al_equal(hhd, "type"));
    const auto hnm0 = al_string_downcase(al_str(al_if(al_is_pair(al_nth(int64_t{1}, hf)), [&]() { return al_head(al_nth(int64_t{1}, hf)); }, [&]() { return al_nth(int64_t{1}, hf); })));
    const auto vs = al_head(hseen);
    const auto ts = al_tail(hseen);
    if (al_truthy(is_type)) {
      if (!(al_is_null(xa_avl_get(hnm0, ts)))) {
        return xa_umac_merge_helpers(al_tail(hfs), hseen, acc);
      } else {
        return xa_umac_merge_helpers(
          al_tail(hfs),
          al_cons(vs, xa_avl_put(hnm0, true, ts)),
          al_cons(hf, acc)
        );
      }
    } else if (!(al_is_null(xa_avl_get(hnm0, vs)))) {
      return xa_umac_merge_helpers(al_tail(hfs), hseen, acc);
    } else {
      return xa_umac_merge_helpers(
        al_tail(hfs),
        al_cons(xa_avl_put(hnm0, true, vs), ts),
        al_cons(hf, acc)
      );
    }
  }
}

/// Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params.
[[nodiscard]] AlVal xa_umac_collect_macros(auto forms, auto mset, auto macs) {
  if (al_is_null(forms)) {
    return al_cons(mset, al_reverse(macs));
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      if (al_is_null(xa_proper_list_p(f)) ||
        (xa_list_len(f) < int64_t{4}) ||
        al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
        throw std::runtime_error(al_str("Malformed defmacro: expected (defmacro name (params...) body...)"));
      } else {
        const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        const auto body = al_tail(al_tail(al_tail(f)));
        if (al_truthy(xa_umac_reserved_p(mnm))) {
          throw std::runtime_error(al_str(al_cat("Cannot define defmacro with reserved name: ", mnm)));
        } else if (!(al_is_null(xa_avl_get(mnm, mset)))) {
          throw std::runtime_error(al_str(al_cat("Duplicate defmacro: ", mnm)));
        } else if (al_is_pair(al_tail(body)) && al_truthy(xa_umac_cap_spec_p(al_head(body)))) {
          throw std::runtime_error(al_str(al_cat("defmacro must be pure; capability annotations are not allowed on ", mnm)));
        } else {
          [[maybe_unused]] const auto _pchk = xa_umac_parse_params_loop(al_nth(int64_t{2}, f), nullptr, nullptr, mnm);
          return xa_umac_collect_macros(al_tail(forms), xa_avl_put(mnm, true, mset), al_cons(f, macs));
        }
      }
    } else {
      return xa_umac_collect_macros(al_tail(forms), mset, macs);
    }
  }
}

/// Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox.
[[nodiscard]] AlVal xa_umac_filter_type_syms(auto syms, auto tmap, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto nm = al_head(syms);
    if (!(al_is_null(xa_avl_get(nm, tmap)))) {
      return xa_umac_filter_type_syms(al_tail(syms), tmap, al_cons(al_cons(true, nm), acc));
    } else {
      return xa_umac_filter_type_syms(al_tail(syms), tmap, acc);
    }
  }
}

/// Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves.
[[nodiscard]] AlVal xa_umac_split_ready(auto macs, auto all_mset, auto vmap, auto tmap, auto ready, auto defer, auto hseen, auto hacc) {
  if (al_is_null(macs)) {
    return al_list(al_reverse(ready), al_reverse(defer), al_reverse(hacc));
  } else {
    const auto mf = al_head(macs);
    const auto body = al_tail(al_tail(al_tail(mf)));
    const auto mlex = xa_umac_bind_ps_avl(al_nth(int64_t{2}, mf), nullptr);
    const auto all_s = xa_umac_all_syms_loop(al_list(body), nullptr);
    const auto bsyms0 = xa_umac_tag_val_syms(
      xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, nullptr), nullptr),
      nullptr
    );
    const auto bsyms1 = xa_umac_filter_data_syms(all_s, vmap, bsyms0);
    const auto bsyms = xa_umac_filter_type_syms(all_s, tmap, bsyms1);
    const auto rr = xa_umac_reach_loop(bsyms, vmap, tmap, all_mset, nullptr, nullptr, nullptr);
    if (al_is_null(al_head(rr))) {
      return xa_umac_split_ready(
        al_tail(macs),
        all_mset,
        vmap,
        tmap,
        ready,
        al_cons(mf, defer),
        hseen,
        hacc
      );
    } else {
      const auto mg = xa_umac_merge_helpers(al_tail(rr), hseen, hacc);
      return xa_umac_split_ready(
        al_tail(macs),
        all_mset,
        vmap,
        tmap,
        al_cons(mf, ready),
        defer,
        al_head(mg),
        al_tail(mg)
      );
    }
  }
}

/// Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function.
[[nodiscard]] AlVal xa_umac_build_bnds(auto fixed, auto rest_sym, auto idx, auto acc) {
  if (al_is_null(fixed)) {
    return al_reverse(al_if(al_is_null(rest_sym), [&]() { return acc; }, [&]() { return al_cons(al_list(rest_sym, al_list(al_sym("__xam_drop"), idx, al_sym("__xam_args"))), acc); }));
  } else {
    return xa_umac_build_bnds(
      al_tail(fixed),
      rest_sym,
      (idx + int64_t{1}),
      al_cons(al_list(al_head(fixed), al_list(al_sym("nth"), idx, al_sym("__xam_args"))), acc)
    );
  }
}

/// Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite.
[[nodiscard]] AlVal xa_umac_compile_one(auto idx, auto mf) {
  const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
  const auto ps = xa_umac_parse_params_loop(al_nth(int64_t{2}, mf), nullptr, nullptr, mname);
  const auto fixed = al_head(ps);
  const auto rest_sym = al_tail(ps);
  const auto nfix = xa_list_len(fixed);
  const auto raw_body = al_tail(al_tail(al_tail(mf)));
  const auto body0 = al_if(al_is_null(al_tail(raw_body)), [&]() { return al_head(raw_body); }, [&]() { return al_cons(al_sym("progn"), raw_body); });
  const auto body1 = xa_umac_rw_gs_eval(body0, nullptr, int64_t{0}, nullptr);
  const auto bnds = xa_umac_build_bnds(fixed, rest_sym, int64_t{0}, nullptr);
  const auto inner = al_if(al_is_null(bnds), [&]() { return body1; }, [&]() { return al_list(al_sym("let"), bnds, body1); });
  const auto chk = [&]() -> AlVal {
    if (al_is_null(rest_sym)) {
      return al_list(
        al_sym("if"),
        al_list(
          al_sym("not"),
          al_list(
            al_sym("fx="),
            al_list(al_sym("__xam_len"), al_sym("__xam_args"), int64_t{0}),
            nfix
          )
        ),
        al_list(
          al_sym("error"),
          al_cat("Macro ", al_cat(mname, al_cat(" expects ", al_cat(al_str(nfix), " arg(s)"))))
        ),
        inner
      );
    } else {
      return al_list(
        al_sym("if"),
        al_list(
          al_sym("fx<"),
          al_list(al_sym("__xam_len"), al_sym("__xam_args"), int64_t{0}),
          nfix
        ),
        al_list(
          al_sym("error"),
          al_cat("Macro ", al_cat(mname, al_cat(" expects at least ", al_cat(al_str(nfix), " arg(s)"))))
        ),
        inner
      );
    }
  }();
  const auto fn_sym = al_sym(al_cat("__xam_m", al_str(idx)));
  return al_list(al_sym("def"), fn_sym, al_list(al_sym("__xam_args"), al_sym("__xam_mid")), chk);
}

/// The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order.
[[nodiscard]] AlVal xa_umac_priv_pairs(auto ks, auto privmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto vh = xa_avl_get(al_head(ks), privmap);
    return xa_umac_priv_pairs(
      al_tail(ks),
      privmap,
      al_if(((!al_is_null(vh)) && al_is_str(al_tail(vh))), [&]() { return al_cons(al_cons(al_head(ks), al_tail(vh)), acc); }, [&]() { return acc; })
    );
  }
}

/// True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab).
[[nodiscard]] AlVal xa_umac_line_ok_p(auto s) {
  return ((al_string_find(s, "\n", int64_t{0}) < int64_t{0}) &&
    (al_string_find(s, "\t", int64_t{0}) < int64_t{0}));
}

/// Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
/// line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
/// `__xam_tables` builds are exact for every name and a name can never forge another entry.
[[nodiscard]] AlVal xa_umac_pack_tab(auto pairs, auto lines, auto fb) {
  if (al_is_null(pairs)) {
    return al_cons(al_if(al_is_null(lines), [&]() { return ""; }, [&]() { return xa_join_rev(al_cons("\n", lines)); }), al_reverse(fb));
  } else if (al_truthy(xa_umac_line_ok_p(al_head(al_head(pairs)))) &&
    al_truthy(xa_umac_line_ok_p(al_tail(al_head(pairs))))) {
    return xa_umac_pack_tab(
      al_tail(pairs),
      al_cons(al_tail(al_head(pairs)), al_cons("\t", al_cons(al_head(al_head(pairs)), al_cons("\n", lines)))),
      fb
    );
  } else {
    return xa_umac_pack_tab(al_tail(pairs), lines, al_cons(al_head(pairs), fb));
  }
}

/// Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave.
[[nodiscard]] AlVal xa_xao_before_sep_macs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_xao_unit_sep__"))) {
      return acc;
    } else if (al_truthy(xa_umac_form_is_defmacro_p(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      return xa_xao_before_sep_macs(
        al_tail(forms),
        xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, f))), true, acc)
      );
    } else {
      return xa_xao_before_sep_macs(al_tail(forms), acc);
    }
  }
}

/// Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots.
[[nodiscard]] AlVal xa_mod_update_privmeta(auto forms, auto authcounts, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "__xa_mod_priv_meta") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xa_append_fast(
        al_reverse(al_cons(al_list(al_sym("__xa_mod_priv_meta"), al_nth(int64_t{1}, f), authcounts), acc)),
        al_tail(forms)
      );
    } else {
      return xa_mod_update_privmeta(al_tail(forms), authcounts, al_cons(f, acc));
    }
  }
}

/// The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
/// module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
/// (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
/// to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
/// `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
[[nodiscard]] AlVal xa_umac_tbl_fns(auto ptab, auto mtab, auto ral) {
  return al_list(
    sexp(
      al_sym("def"),
      al_sym("__xam_gm0"),
      sexp(al_sym("gm")),
      sexp(al_sym("map-put"), al_sym("gm"), int64_t{0}, sexp(al_sym("__xam_tables")))
    ),
    sexp(
      al_sym("def"),
      al_sym("__xam_mm"),
      sexp(al_sym("m"), al_sym("gm")),
      sexp(
        al_sym("cons"),
        al_sym("m"),
        sexp(
          al_sym("__xam_map_lk"),
          sexp(al_sym("nth"), int64_t{2}, sexp(al_sym("map-get"), al_sym("gm"), int64_t{0})),
          al_sym("m")
        )
      )
    ),
    al_list(al_sym("def"), al_sym("__xam_ptbl"), nullptr, al_head(ptab)),
    al_list(
      al_sym("def"),
      al_sym("__xam_pfb"),
      nullptr,
      al_list(al_sym("quote"), al_tail(ptab))
    ),
    al_list(al_sym("def"), al_sym("__xam_mtbl"), nullptr, al_head(mtab)),
    al_list(
      al_sym("def"),
      al_sym("__xam_mfb"),
      nullptr,
      al_list(al_sym("quote"), al_tail(mtab))
    ),
    al_list(al_sym("def"), al_sym("__xam_ral"), nullptr, al_list(al_sym("quote"), ral)),
    sexp(
      al_sym("def"),
      al_sym("__xam_tables"),
      nullptr,
      sexp(
        al_sym("list"),
        sexp(
          al_sym("__xam_al_map"),
          sexp(al_sym("__xam_pfb")),
          sexp(
            al_sym("__xam_tbl_map"),
            sexp(al_sym("__xam_ptbl")),
            int64_t{0},
            sexp(al_sym("make-map"))
          )
        ),
        sexp(
          al_sym("__xam_al_map"),
          sexp(al_sym("__xam_mfb")),
          sexp(
            al_sym("__xam_tbl_map"),
            sexp(al_sym("__xam_mtbl")),
            int64_t{0},
            sexp(al_sym("make-map"))
          )
        ),
        sexp(al_sym("__xam_rmap"), sexp(al_sym("__xam_ral")), sexp(al_sym("make-map")))
      )
    ),
    al_list(
      al_sym("def"),
      al_sym("__xam_priv_mod"),
      sexp(al_sym("s"), al_sym("gm")),
      [&]() -> AlVal {
        if (al_equal(al_len(al_head(ptab)), int64_t{0}) && al_is_null(al_tail(ptab))) {
          return nullptr;
        } else {
          return sexp(
            al_sym("__xam_map_lk"),
            sexp(al_sym("nth"), int64_t{0}, sexp(al_sym("map-get"), al_sym("gm"), int64_t{0})),
            al_sym("s")
          );
        }
      }()
    ),
    al_list(
      al_sym("def"),
      al_sym("__xam_mac_mod"),
      sexp(al_sym("h"), al_sym("gm")),
      [&]() -> AlVal {
        if (al_equal(al_len(al_head(mtab)), int64_t{0}) && al_is_null(al_tail(mtab))) {
          return nullptr;
        } else {
          return sexp(
            al_sym("__xam_map_lk"),
            sexp(al_sym("nth"), int64_t{1}, sexp(al_sym("map-get"), al_sym("gm"), int64_t{0})),
            al_sym("h")
          );
        }
      }()
    ),
    al_list(
      al_sym("def"),
      al_sym("__xam_mres_sym"),
      sexp(al_sym("mm"), al_sym("s")),
      [&]() -> AlVal {
        if (al_is_null(ral)) {
          return nullptr;
        } else {
          return sexp(
            al_sym("if"),
            sexp(al_sym("null"), sexp(al_sym("cdr"), al_sym("mm"))),
            nullptr,
            sexp(al_sym("__xam_map_lk"), sexp(al_sym("cdr"), al_sym("mm")), al_sym("s"))
          );
        }
      }()
    )
  );
}

/// Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
/// `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
/// consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
/// `(<macro> . <module>)` pairs of module macros.
[[nodiscard]] AlVal xa_umac_compile_ready(auto ready, auto idx, auto fns_acc, auto disp_acc, auto is_acc, auto ids_acc, auto privmap, auto hasauth, auto authcounts, auto pre_mset, auto mmod_acc, auto ral) {
  if (al_is_null(ready)) {
    const auto is_fn = al_list(
      al_sym("def"),
      al_sym("__xam_is"),
      al_list(al_sym("h")),
      al_cons(al_sym("or"), al_reverse(is_acc))
    );
    const auto disp_fn = al_list(
      al_sym("def"),
      al_sym("__xam_call"),
      al_list(al_sym("h"), al_sym("a"), al_sym("m")),
      al_cons(al_sym("cond"), al_reverse(al_cons(al_list(
        true,
        al_list(al_sym("error"), al_list(al_sym("cat"), "Unknown macro: ", al_sym("h")))
      ), disp_acc)))
    );
    const auto ids_fn = al_list(
      al_sym("def"),
      al_sym("__xam_defids"),
      al_list(al_sym("h")),
      al_cons(al_sym("cond"), al_reverse(al_cons(al_list(true, nullptr), ids_acc)))
    );
    const auto pks = al_if(al_is_null(privmap), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(privmap), nullptr); });
    const auto ptab = xa_umac_pack_tab(
      al_if(al_is_null(pks), [&]() { return nullptr; }, [&]() { return xa_umac_priv_pairs(pks, privmap, nullptr); }),
      nullptr,
      nullptr
    );
    const auto mtab = xa_umac_pack_tab(al_reverse(mmod_acc), nullptr, nullptr);
    const auto tbl_fns = xa_umac_tbl_fns(ptab, mtab, ral);
    return al_cons(xa_append_fast(
      al_reverse(fns_acc),
      al_cons(is_fn, al_cons(disp_fn, al_cons(ids_fn, tbl_fns)))
    ), authcounts);
  } else {
    const auto mf = al_head(ready);
    const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    const auto fn_sym = al_sym(al_cat("__xam_m", al_str(idx)));
    const auto fdef = xa_umac_compile_one(idx, mf);
    const auto dcl = al_list(
      al_list(al_sym("equal"), al_sym("h"), mname),
      al_list(fn_sym, al_sym("a"), al_sym("m"))
    );
    const auto icl = al_list(al_sym("equal"), al_sym("h"), mname);
    const auto mids = xa_umac_mg_ids_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr);
    const auto idcl = al_list(al_list(al_sym("equal"), al_sym("h"), mname), al_list(al_sym("quote"), mids));
    const auto is_pre = ((!al_is_null(pre_mset)) && (!(al_is_null(xa_avl_get(mname, pre_mset)))));
    const auto is_xamp = xa_mod_xam_mangled_p(mname);
    const auto ownm0 = al_if((al_truthy(is_pre) || al_truthy(is_xamp)), [&]() { return nullptr; }, [&]() { return xa_mod_priv_of_fn(mname); });
    const auto mkey = al_if(((!al_is_null(ownm0)) && al_truthy(hasauth)), [&]() { return al_cat("mac:", mname); }, [&]() { return nullptr; });
    const auto mhit = al_if(al_is_null(mkey), [&]() { return nullptr; }, [&]() { return xa_avl_get(mkey, authcounts); });
    [[maybe_unused]] const auto _redef = [&]() -> AlVal {
      if ((!al_is_null(mhit)) && (al_tail(mhit) <= int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(al_nth(int64_t{1}, mf)))));
      } else {
        return true;
      }
    }();
    const auto ownm = al_if(((!al_is_null(mhit)) && (al_tail(mhit) > int64_t{0})), [&]() { return ownm0; }, [&]() { return nullptr; });
    const auto ac2 = al_if(al_is_null(ownm), [&]() { return authcounts; }, [&]() { return xa_avl_put(mkey, (al_tail(mhit) - int64_t{1}), authcounts); });
    const auto nmmod = al_if(al_is_null(ownm), [&]() { return mmod_acc; }, [&]() { return al_cons(al_cons(mname, ownm), mmod_acc); });
    return xa_umac_compile_ready(
      al_tail(ready),
      (idx + int64_t{1}),
      al_cons(fdef, fns_acc),
      al_cons(dcl, disp_acc),
      al_cons(icl, is_acc),
      al_cons(idcl, ids_acc),
      privmap,
      hasauth,
      ac2,
      pre_mset,
      nmmod,
      ral
    );
  }
}

/// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
/// part or an XAO prelude mangling (`__xam_p<n>_...`).
[[nodiscard]] AlVal xa_mres_split(auto nm) {
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if ((sl < int64_t{1}) ||
    al_equal((sl + int64_t{1}), al_len(nm)) ||
    al_truthy(xa_mod_xam_mangled_p(nm))) {
    return nullptr;
  } else {
    return al_cons(al_sub(nm, int64_t{0}, sl), al_sub(nm, (sl + int64_t{1}), al_len(nm)));
  }
}

/// Member part of a lowercase, possibly `<mod>/`-qualified, name.
[[nodiscard]] AlVal xa_mres_member(auto nm) {
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nm;
  } else {
    return al_sub(nm, (sl + int64_t{1}), al_len(nm));
  }
}

/// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
[[nodiscard]] AlVal xa_mres_field_names(auto s, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fs = xa_mac_field_name(al_head(fields));
    return xa_mres_field_names(
      s,
      al_tail(fields),
      [&]() -> AlVal {
        if (al_is_sym(fs) && (!al_is_null(fs))) {
          const auto fnm = al_string_downcase(al_str(fs));
          return al_cons(al_cat(s, al_cat("-", fnm)), al_cons(al_cat(s, al_cat("-with-", fnm)), acc));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
[[nodiscard]] AlVal xa_mres_vfield_names(auto v, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fs = xa_mac_field_name(al_head(fields));
    return xa_mres_vfield_names(
      v,
      al_tail(fields),
      al_if((al_is_sym(fs) && (!al_is_null(fs))), [&]() { return al_cons(al_cat(v, al_cat("-", al_string_downcase(al_str(fs)))), acc); }, [&]() { return acc; })
    );
  }
}

/// The constructor, predicate and accessor names of data variants, onto `acc`.
[[nodiscard]] AlVal xa_mres_variant_names(auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return xa_mres_member(al_string_downcase(al_str(vs))); }, [&]() { return nullptr; });
    return xa_mres_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_is_null(vn)) {
          return acc;
        } else if (al_is_pair(v)) {
          return xa_mres_vfield_names(vn, al_tail(v), al_cons(vn, al_cons(al_cat(vn, "-p"), acc)));
        } else {
          return al_cons(vn, al_cons(al_cat(vn, "-p"), acc));
        }
      }()
    );
  }
}

/// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
/// the helpers a struct/defstruct or data declaration generates.
[[nodiscard]] AlVal xa_mres_form_names(auto hn, auto f, auto nm) {
  if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
    return xa_mres_field_names(
      nm,
      al_tail(al_tail(f)),
      al_list(al_cat("make-", nm), al_cat(nm, "-p"))
    );
  } else if (al_equal(hn, "data")) {
    return xa_mres_variant_names(al_tail(al_tail(f)), al_list(al_cat(nm, "-p")));
  } else {
    return al_list(nm);
  }
}

/// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
[[nodiscard]] AlVal xa_mres_put_all(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if ((al_len(al_head(names)) >= int64_t{8}) &&
    al_equal(al_sub(al_head(names), int64_t{0}, int64_t{8}), "__xa_mh_")) {
    return xa_mres_put_all(al_tail(names), acc);
  } else {
    return xa_mres_put_all(al_tail(names), xa_avl_put(al_head(names), true, acc));
  }
}

/// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
/// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
/// belongs to no module, so one module's generated definitions never shadow another module's functions.
[[nodiscard]] AlVal xa_mres_index(auto stk, auto mods) {
  if (al_is_null(stk)) {
    return mods;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    const auto hn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        (!al_is_null(al_head(f))) &&
        al_is_pair(al_tail(f))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return "";
      }
    }();
    const auto decl = (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data"));
    const auto hd = al_if(al_truthy(decl), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    const auto sp = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return xa_mres_split(al_string_downcase(al_str(hd))); }, [&]() { return nullptr; });
    if (al_equal(hn, "progn") && al_truthy(xa_proper_list_p(f))) {
      return xa_mres_index(xa_mod_push_any(al_tail(f), rem), mods);
    } else if (al_is_null(sp)) {
      return xa_mres_index(rem, mods);
    } else {
      const auto hit = xa_avl_get(al_head(sp), mods);
      return xa_mres_index(
        rem,
        xa_avl_put(
          al_head(sp),
          xa_mres_put_all(
            xa_mres_form_names(hn, f, al_tail(sp)),
            al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); })
          ),
          mods
        )
      );
    }
  }
}

/// The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none).
[[nodiscard]] AlVal xa_mres_owners(auto ready, auto pre_mset, auto acc) {
  if (al_is_null(ready)) {
    return acc;
  } else {
    const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(ready))));
    const auto own = [&]() -> AlVal {
      if (((!al_is_null(pre_mset)) && (!(al_is_null(xa_avl_get(mname, pre_mset))))) ||
        al_truthy(xa_mod_xam_mangled_p(mname))) {
        return nullptr;
      } else {
        return xa_mod_priv_of_fn(mname);
      }
    }();
    return xa_mres_owners(
      al_tail(ready),
      pre_mset,
      al_if((al_is_null(own) || al_equal(al_len(own), int64_t{0}) || al_truthy(xa_sb_has_p(own, acc))), [&]() { return acc; }, [&]() { return xa_avl_put(own, true, acc); })
    );
  }
}

/// Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`.
[[nodiscard]] AlVal xa_mres_pack_names(auto m, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_mres_pack_names(
      m,
      al_tail(ks),
      al_cons(al_cons(al_head(ks), al_sym(al_cat(m, al_cat("/", al_head(ks))))), acc)
    );
  }
}

/// The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table).
[[nodiscard]] AlVal xa_mres_pack(auto ms, auto mods, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    const auto hit = xa_avl_get(al_head(ms), mods);
    return xa_mres_pack(
      al_tail(ms),
      mods,
      [&]() -> AlVal {
        if (al_is_null(hit)) {
          return acc;
        } else {
          return al_cons(al_cons(al_head(ms), xa_mres_pack_names(
            al_head(ms),
            xa_avl_keys_stk(al_list(al_tail(hit)), nullptr),
            nullptr
          )), acc);
        }
      }()
    );
  }
}

/// The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
/// `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
/// constructor runs in the sandbox), or nil when there is none.
[[nodiscard]] AlVal xa_umac_mres_table(auto forms, auto ready, auto pre_mset) {
  const auto owners = xa_mres_owners(ready, pre_mset, nullptr);
  if (al_is_null(owners)) {
    return nullptr;
  } else {
    return xa_mres_pack(
      xa_avl_keys_stk(al_list(owners), nullptr),
      xa_mres_index(forms, nullptr),
      nullptr
    );
  }
}

/// Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
/// checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
/// runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
/// follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
[[nodiscard]] AlVal xa_umac_walker_src() {
  return xa_join_rev(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = nullptr;
      [[maybe_unused]] const auto _x_th_2 = al_cons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons("(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n", _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons("(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n", _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons("(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n", _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons("(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n", _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons("(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n", _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons("(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n", _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons("(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n", _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons("(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n", _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons("(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n", _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons("(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n", _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons("(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n", _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons("(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n", _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = al_cons("(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n", _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = al_cons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = al_cons("(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n", _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = al_cons("(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n", _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = al_cons("(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n", _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = al_cons("(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n", _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = al_cons("(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n", _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = al_cons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = al_cons("(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n", _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = al_cons("(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n", _x_th_23);
      [[maybe_unused]] const auto _x_th_25 = al_cons("(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n", _x_th_24);
      [[maybe_unused]] const auto _x_th_26 = al_cons("(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n", _x_th_25);
      [[maybe_unused]] const auto _x_th_27 = al_cons("(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n", _x_th_26);
      [[maybe_unused]] const auto _x_th_28 = al_cons("(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n", _x_th_27);
      [[maybe_unused]] const auto _x_th_29 = al_cons("(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n", _x_th_28);
      [[maybe_unused]] const auto _x_th_30 = al_cons("(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n", _x_th_29);
      [[maybe_unused]] const auto _x_th_31 = al_cons("(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n", _x_th_30);
      [[maybe_unused]] const auto _x_th_32 = al_cons("(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n", _x_th_31);
      [[maybe_unused]] const auto _x_th_33 = al_cons("(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n", _x_th_32);
      [[maybe_unused]] const auto _x_th_34 = al_cons("(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n", _x_th_33);
      [[maybe_unused]] const auto _x_th_35 = al_cons("(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n", _x_th_34);
      [[maybe_unused]] const auto _x_th_36 = al_cons("(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n", _x_th_35);
      [[maybe_unused]] const auto _x_th_37 = al_cons("(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n", _x_th_36);
      [[maybe_unused]] const auto _x_th_38 = al_cons("(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n", _x_th_37);
      [[maybe_unused]] const auto _x_th_39 = al_cons("(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n", _x_th_38);
      [[maybe_unused]] const auto _x_th_40 = al_cons("(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", _x_th_39);
      [[maybe_unused]] const auto _x_th_41 = al_cons("(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", _x_th_40);
      [[maybe_unused]] const auto _x_th_42 = al_cons("(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n", _x_th_41);
      [[maybe_unused]] const auto _x_th_43 = al_cons("(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n", _x_th_42);
      [[maybe_unused]] const auto _x_th_44 = al_cons("(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n", _x_th_43);
      [[maybe_unused]] const auto _x_th_45 = al_cons("(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n", _x_th_44);
      [[maybe_unused]] const auto _x_th_46 = al_cons("(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n", _x_th_45);
      [[maybe_unused]] const auto _x_th_47 = al_cons("(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n", _x_th_46);
      [[maybe_unused]] const auto _x_th_48 = al_cons("(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n", _x_th_47);
      [[maybe_unused]] const auto _x_th_49 = al_cons("(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n", _x_th_48);
      [[maybe_unused]] const auto _x_th_50 = al_cons("(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n", _x_th_49);
      [[maybe_unused]] const auto _x_th_51 = al_cons("(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n", _x_th_50);
      [[maybe_unused]] const auto _x_th_52 = al_cons("(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n", _x_th_51);
      [[maybe_unused]] const auto _x_th_53 = al_cons("(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n", _x_th_52);
      [[maybe_unused]] const auto _x_th_54 = al_cons("(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n", _x_th_53);
      [[maybe_unused]] const auto _x_th_55 = al_cons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", _x_th_54);
      [[maybe_unused]] const auto _x_th_56 = al_cons("(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n", _x_th_55);
      [[maybe_unused]] const auto _x_th_57 = al_cons("(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n", _x_th_56);
      [[maybe_unused]] const auto _x_th_58 = al_cons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", _x_th_57);
      [[maybe_unused]] const auto _x_th_59 = al_cons("(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n", _x_th_58);
      [[maybe_unused]] const auto _x_th_60 = al_cons("(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n", _x_th_59);
      [[maybe_unused]] const auto _x_th_61 = al_cons("(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n", _x_th_60);
      [[maybe_unused]] const auto _x_th_62 = al_cons("(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n", _x_th_61);
      [[maybe_unused]] const auto _x_th_63 = al_cons("(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n", _x_th_62);
      [[maybe_unused]] const auto _x_th_64 = al_cons("(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n", _x_th_63);
      [[maybe_unused]] const auto _x_th_65 = al_cons("(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n", _x_th_64);
      [[maybe_unused]] const auto _x_th_66 = al_cons("(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n", _x_th_65);
      [[maybe_unused]] const auto _x_th_67 = al_cons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", _x_th_66);
      [[maybe_unused]] const auto _x_th_68 = al_cons("(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n", _x_th_67);
      [[maybe_unused]] const auto _x_th_69 = al_cons("(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n", _x_th_68);
      [[maybe_unused]] const auto _x_th_70 = al_cons("(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n", _x_th_69);
      [[maybe_unused]] const auto _x_th_71 = al_cons("(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n", _x_th_70);
      [[maybe_unused]] const auto _x_th_72 = al_cons("(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n", _x_th_71);
      [[maybe_unused]] const auto _x_th_73 = al_cons("(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n", _x_th_72);
      [[maybe_unused]] const auto _x_th_74 = al_cons("(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n", _x_th_73);
      [[maybe_unused]] const auto _x_th_75 = al_cons("(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n", _x_th_74);
      [[maybe_unused]] const auto _x_th_76 = al_cons("(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n", _x_th_75);
      [[maybe_unused]] const auto _x_th_77 = al_cons("(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n", _x_th_76);
      [[maybe_unused]] const auto _x_th_78 = al_cons("(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n", _x_th_77);
      [[maybe_unused]] const auto _x_th_79 = al_cons("(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n", _x_th_78);
      [[maybe_unused]] const auto _x_th_80 = al_cons("(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n", _x_th_79);
      [[maybe_unused]] const auto _x_th_81 = al_cons("(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n", _x_th_80);
      [[maybe_unused]] const auto _x_th_82 = al_cons("(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n", _x_th_81);
      [[maybe_unused]] const auto _x_th_83 = al_cons("(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n", _x_th_82);
      [[maybe_unused]] const auto _x_th_84 = al_cons("(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n", _x_th_83);
      [[maybe_unused]] const auto _x_th_85 = al_cons("(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n", _x_th_84);
      [[maybe_unused]] const auto _x_th_86 = al_cons("(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n", _x_th_85);
      [[maybe_unused]] const auto _x_th_87 = al_cons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", _x_th_86);
      [[maybe_unused]] const auto _x_th_88 = al_cons("(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n", _x_th_87);
      [[maybe_unused]] const auto _x_th_89 = al_cons("(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n", _x_th_88);
      [[maybe_unused]] const auto _x_th_90 = al_cons("(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n", _x_th_89);
      return al_cons("(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n", _x_th_90);
    }()
  );
}

/// True when the bytes of `s` from `i` to `n` are all ASCII digits.
[[nodiscard]] AlVal xa_umac_digits_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xa_umac_digits_p(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one).
[[nodiscard]] AlVal xa_umac_mac_fn_name_p(auto nm) {
  return al_and(
    (al_len(nm) > int64_t{7}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "__xam_m"),
        [&]() -> AlVal {
          return xa_umac_digits_p(nm, int64_t{7}, al_len(nm));
        }
      );
    }
  );
}

/// True when `x` is a proper list headed by the symbol named `name` (lowercase).
[[nodiscard]] AlVal xa_umac_shd_head_p(auto x, auto name) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(x))),
            [&]() -> AlVal {
              return al_and(
                xa_proper_list_p(x),
                [&]() -> AlVal {
                  return al_equal(al_string_downcase(al_str(al_head(x))), name);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when `ps` is a proper list of symbols (a parameter list).
[[nodiscard]] AlVal xa_umac_shd_syms_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_pair(ps) && al_is_sym(al_head(ps))) {
    return xa_umac_shd_syms_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Add the lowercase names of the symbols of the list `ps` to the set `bnd`.
[[nodiscard]] AlVal xa_umac_shd_bind(auto ps, auto bnd) {
  if (al_is_null(al_is_pair(ps))) {
    return bnd;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xa_umac_shd_bind(
      al_tail(ps),
      xa_avl_put(al_string_downcase(al_str(al_head(ps))), true, bnd)
    );
  } else {
    return xa_umac_shd_bind(al_tail(ps), bnd);
  }
}

/// Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`.
[[nodiscard]] AlVal xa_umac_shd_bind_bs(auto bs, auto bnd) {
  if (al_is_null(bs)) {
    return bnd;
  } else {
    return xa_umac_shd_bind_bs(al_tail(bs), xa_umac_shd_bind(al_list(al_head(al_head(bs))), bnd));
  }
}

/// True when `bs` is a proper list of `(name init)` bindings.
[[nodiscard]] AlVal xa_umac_shd_bnds_ok_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_pair(bs) &&
    al_is_pair(al_head(bs)) &&
    al_truthy(xa_proper_list_p(al_head(bs))) &&
    (xa_list_len(al_head(bs)) == int64_t{2}) &&
    al_is_sym(al_head(al_head(bs))) &&
    (!al_is_null(al_head(al_head(bs))))) {
    return xa_umac_shd_bnds_ok_p(al_tail(bs));
  } else {
    return nullptr;
  }
}

/// True when every clause of `cls` is a proper list of at least one form.
[[nodiscard]] AlVal xa_umac_shd_cls_ok_p(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else if (al_is_pair(cls) && al_is_pair(al_head(cls)) && al_truthy(xa_proper_list_p(al_head(cls)))) {
    return xa_umac_shd_cls_ok_p(al_tail(cls));
  } else {
    return nullptr;
  }
}

/// Reverse the list `racc` onto `tl`.
[[nodiscard]] AlVal xa_umac_shd_revon(auto racc, auto tl) {
  if (al_is_null(racc)) {
    return tl;
  } else {
    return xa_umac_shd_revon(al_tail(racc), al_cons(al_head(racc), tl));
  }
}

/// The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run).
[[nodiscard]] AlVal xa_umac_shd_seq(auto xs, auto bnd, auto tail) {
  if (al_is_null(xs)) {
    return tail;
  } else {
    return xa_umac_shd_revon(xa_umac_shd_seq_rev(xs, bnd, nullptr), tail);
  }
}

/// The `(0 x bnd)` work items of `xs` in reverse order.
[[nodiscard]] AlVal xa_umac_shd_seq_rev(auto xs, auto bnd, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_umac_shd_seq_rev(
      al_tail(xs),
      bnd,
      al_cons(al_list(int64_t{0}, al_head(xs), bnd), acc)
    );
  }
}

/// Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
/// (`let*`), the earlier binders.
[[nodiscard]] AlVal xa_umac_shd_bwk(auto bs, auto star, auto bnd, auto racc, auto tail) {
  if (al_is_null(bs)) {
    return xa_umac_shd_revon(racc, tail);
  } else {
    const auto b = al_head(bs);
    return xa_umac_shd_bwk(
      al_tail(bs),
      star,
      al_if(al_truthy(star), [&]() { return xa_umac_shd_bind(al_list(al_head(b)), bnd); }, [&]() { return bnd; }),
      al_cons(al_list(int64_t{2}, int64_t{2}), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, b), bnd), al_cons(al_list(int64_t{1}, al_head(b)), racc))),
      tail
    );
  }
}

/// Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
/// element is data.
[[nodiscard]] AlVal xa_umac_shd_cls(auto rcls, auto keyed, auto bnd, auto tail) {
  if (al_is_null(rcls)) {
    return tail;
  } else {
    const auto cl = al_head(rcls);
    return xa_umac_shd_cls(
      al_tail(rcls),
      keyed,
      bnd,
      al_if(al_truthy(keyed), [&]() { return al_cons(al_list(int64_t{1}, al_head(cl)), xa_umac_shd_seq(al_tail(cl), bnd, al_cons(al_list(int64_t{2}, xa_list_len(cl)), tail))); }, [&]() { return xa_umac_shd_seq(cl, bnd, al_cons(al_list(int64_t{2}, xa_list_len(cl)), tail)); })
    );
  }
}

/// Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
/// `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
/// bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
/// local binds becomes its alias. Every other form is kept as written.
[[nodiscard]] AlVal xa_umac_shd_ex(auto x, auto bnd, auto snames, auto wk) {
  if (al_is_null(al_is_pair(x)) ||
    al_is_null(al_is_sym(al_head(x))) ||
    al_is_null(al_head(x)) ||
    al_is_null(xa_proper_list_p(x))) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(x)));
    const auto n = xa_list_len(x);
    if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      if ((n >= int64_t{2}) && al_truthy(xa_umac_shd_bnds_ok_p(al_nth(int64_t{1}, x)))) {
        return al_cons(al_list(int64_t{1}, al_head(x)), xa_umac_shd_bwk(
          al_nth(int64_t{1}, x),
          al_equal(hn, "let*"),
          bnd,
          nullptr,
          al_cons(al_list(int64_t{2}, xa_list_len(al_nth(int64_t{1}, x))), xa_umac_shd_seq(
            al_tail(al_tail(x)),
            xa_umac_shd_bind_bs(al_nth(int64_t{1}, x), bnd),
            al_cons(al_list(int64_t{2}, n), wk)
          ))
        ));
      } else {
        return al_cons(al_list(int64_t{1}, x), wk);
      }
    } else if (al_equal(hn, "lambda")) {
      if ((n >= int64_t{2}) &&
        al_truthy(xa_umac_shd_syms_p(al_nth(int64_t{1}, x))) &&
        (!((n >= int64_t{3}) &&
          al_is_sym(al_nth(int64_t{2}, x)) &&
          al_equal(al_str(al_nth(int64_t{2}, x)), "->")))) {
        return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, x)), xa_umac_shd_seq(
          al_tail(al_tail(x)),
          xa_umac_shd_bind(al_nth(int64_t{1}, x), bnd),
          al_cons(al_list(int64_t{2}, n), wk)
        )));
      } else {
        return al_cons(al_list(int64_t{1}, x), wk);
      }
    } else if (al_equal(hn, "cond")) {
      if (al_truthy(xa_umac_shd_cls_ok_p(al_tail(x)))) {
        return al_cons(al_list(int64_t{1}, al_head(x)), xa_umac_shd_cls(
          al_reverse(al_tail(x)),
          nullptr,
          bnd,
          al_cons(al_list(int64_t{2}, n), wk)
        ));
      } else {
        return al_cons(al_list(int64_t{1}, x), wk);
      }
    } else if (al_equal(hn, "case")) {
      if ((n >= int64_t{2}) && al_truthy(xa_umac_shd_cls_ok_p(al_tail(al_tail(x))))) {
        return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, x), bnd), xa_umac_shd_cls(
          al_reverse(al_tail(al_tail(x))),
          true,
          bnd,
          al_cons(al_list(int64_t{2}, n), wk)
        )));
      } else {
        return al_cons(al_list(int64_t{1}, x), wk);
      }
    } else if (al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "when") ||
      al_equal(hn, "unless") ||
      al_equal(hn, "progn") ||
      al_truthy(xa_umac_xam_pfx_p(hn)) ||
      al_truthy(xa_bi_alias_p(hn)) ||
      (!al_is_null(xa_builtin_info(hn)))) {
      return al_cons(al_list(
        int64_t{1},
        al_if((al_truthy(xa_str_in_list_p(hn, snames)) && al_is_null(xa_avl_get(hn, bnd))), [&]() { return al_sym(al_cat("__xa_b_", hn)); }, [&]() { return al_head(x); })
      ), xa_umac_shd_seq(al_tail(x), bnd, al_cons(al_list(int64_t{2}, n), wk)));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  }
}

/// Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
/// `(2 n)` pops the last `n` values into one list; returns the final value.
[[nodiscard]] AlVal xa_umac_shd_run(auto wk, auto vs, auto snames) {
  if (al_is_null(wk)) {
    return al_head(vs);
  } else {
    const auto it = al_head(wk);
    const auto k = al_head(it);
    if (k == int64_t{0}) {
      return xa_umac_shd_run(
        xa_umac_shd_ex(al_nth(int64_t{1}, it), al_nth(int64_t{2}, it), snames, al_tail(wk)),
        vs,
        snames
      );
    } else if (k == int64_t{1}) {
      return xa_umac_shd_run(al_tail(wk), al_cons(al_nth(int64_t{1}, it), vs), snames);
    } else {
      const auto pk = xa_umac_unflat_pop(al_nth(int64_t{1}, it), vs, nullptr);
      return xa_umac_shd_run(al_tail(wk), al_cons(al_head(pk), al_tail(pk)), snames);
    }
  }
}

/// The shielded expressions `xs` (local names `bnd` bound).
[[nodiscard]] AlVal xa_umac_shd_exprs(auto xs, auto bnd, auto snames) {
  return xa_umac_shd_run(
    xa_umac_shd_seq(xs, bnd, al_list(al_list(int64_t{2}, xa_list_len(xs)))),
    nullptr,
    snames
  );
}

/// True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
/// `(name (__xam_drop K __xam_args))`.
[[nodiscard]] AlVal xa_umac_shd_argbs_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_pair(bs) &&
    al_is_pair(al_head(bs)) &&
    al_truthy(xa_proper_list_p(al_head(bs))) &&
    (xa_list_len(al_head(bs)) == int64_t{2}) &&
    al_truthy([&]() -> AlVal {
      const auto e = al_nth(int64_t{1}, al_head(bs));
      return al_and(
        al_or(
          xa_umac_shd_head_p(e, "nth"),
          [&]() -> AlVal {
            return xa_umac_shd_head_p(e, "__xam_drop");
          }
        ),
        [&]() -> AlVal {
          return ((xa_list_len(e) == int64_t{3}) &&
            al_is_int(al_nth(int64_t{1}, e)) &&
            al_is_sym(al_nth(int64_t{2}, e)) &&
            al_equal(al_string_downcase(al_str(al_nth(int64_t{2}, e))), "__xam_args"));
        }
      );
    }())) {
    return xa_umac_shd_argbs_p(al_tail(bs));
  } else {
    return nullptr;
  }
}

/// Shield the argument bindings `bs` (see xa-umac-shd-argbs-p).
[[nodiscard]] AlVal xa_umac_shd_argbs(auto bs, auto bnd, auto snames, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    return xa_umac_shd_argbs(
      al_tail(bs),
      bnd,
      snames,
      al_cons(al_list(
        al_head(al_head(bs)),
        al_head(xa_umac_shd_exprs(al_tail(al_head(bs)), bnd, snames))
      ), acc)
    );
  }
}

/// A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
/// argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
/// body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
[[nodiscard]] AlVal xa_umac_shd_macfn(auto f, auto bnd, auto snames) {
  const auto e = al_nth(int64_t{3}, f);
  if ((!(xa_list_len(f) == int64_t{4})) ||
    al_is_null(xa_umac_shd_head_p(e, "if")) ||
    (!(xa_list_len(e) == int64_t{4}))) {
    return f;
  } else {
    const auto in = al_nth(int64_t{3}, e);
    const auto in2 = [&]() -> AlVal {
      if (al_truthy(xa_umac_shd_head_p(in, "let")) &&
        (xa_list_len(in) == int64_t{3}) &&
        al_is_pair(al_nth(int64_t{1}, in)) &&
        al_truthy(xa_umac_shd_argbs_p(al_nth(int64_t{1}, in)))) {
        return al_list(
          al_head(in),
          xa_umac_shd_argbs(al_nth(int64_t{1}, in), bnd, snames, nullptr),
          al_nth(int64_t{2}, in)
        );
      } else {
        return in;
      }
    }();
    const auto ce = xa_umac_shd_exprs(al_list(al_nth(int64_t{1}, e), al_nth(int64_t{2}, e)), bnd, snames);
    return al_list(
      al_head(f),
      al_nth(int64_t{1}, f),
      al_nth(int64_t{2}, f),
      al_list(al_head(e), al_head(ce), al_nth(int64_t{1}, ce), in2)
    );
  }
}

/// Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
/// outside its body); every other form is returned as is.
[[nodiscard]] AlVal xa_umac_shd_top(auto f, auto snames) {
  const auto hn = [&]() -> AlVal {
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f))) &&
      al_truthy(xa_proper_list_p(f))) {
      return al_string_downcase(al_str(al_head(f)));
    } else {
      return "";
    }
  }();
  const auto nm = [&]() -> AlVal {
    if ((al_equal(hn, "defun") || al_equal(hn, "def")) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      (!(al_is_null(al_nth(int64_t{1}, f))))) {
      return al_string_downcase(al_str(al_nth(int64_t{1}, f)));
    } else {
      return "";
    }
  }();
  const auto ps = al_if(al_equal(nm, ""), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, f); });
  if (al_is_null(xa_umac_xam_pfx_p(nm)) ||
    al_truthy(xa_mod_xam_mangled_p(nm)) ||
    al_is_null(xa_umac_shd_syms_p(ps))) {
    return f;
  } else if (al_truthy(xa_umac_mac_fn_name_p(nm))) {
    return xa_umac_shd_macfn(f, xa_umac_shd_bind(ps, nullptr), snames);
  } else {
    return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(ps, xa_umac_shd_exprs(al_tail(al_tail(al_tail(f))), xa_umac_shd_bind(ps, nullptr), snames))));
  }
}

/// Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
/// expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
[[nodiscard]] AlVal xa_umac_shield_forms(auto forms, auto snames) {
  return xa_umac_shd_top_loop(forms, snames, nullptr);
}

/// Shield each top-level form of `forms` (xa-umac-shd-top).
[[nodiscard]] AlVal xa_umac_shd_top_loop(auto forms, auto snames, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    return xa_umac_shd_top_loop(
      al_tail(forms),
      snames,
      al_cons(xa_umac_shd_top(al_head(forms), snames), acc)
    );
  }
}

/// Build an AVL set of lowercase macro names ready to expand in the current wave.
[[nodiscard]] AlVal xa_umac_ready_set(auto ready, auto acc) {
  if (al_is_null(ready)) {
    return acc;
  } else {
    const auto mn = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(ready))));
    return xa_umac_ready_set(al_tail(ready), xa_avl_put(mn, true, acc));
  }
}

/// Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`.
// local
[[nodiscard]] AlVal xa_umac_mask_add_byte(auto c, auto m0, auto m1, auto m2, auto hi) {
  if (c < int64_t{60}) {
    return std::vector<AlVal>{(m0 | al_shl(int64_t{1}, c)), m1, m2, hi};
  } else if (c < int64_t{120}) {
    return std::vector<AlVal>{m0, (m1 | al_shl(int64_t{1}, al_fx_sub(c, int64_t{60}))), m2, hi};
  } else if (c < int64_t{128}) {
    return std::vector<AlVal>{m0, m1, (m2 | al_shl(int64_t{1}, al_fx_sub(c, int64_t{120}))), hi};
  } else {
    return std::vector<AlVal>{m0, m1, m2, true};
  }
}

/// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
[[nodiscard]] AlVal xa_umac_build_rmeta(auto ready, auto rset, auto m0, auto m1, auto m2, auto hi) {
  return xa_umac_build_rmeta_ex(
    ready,
    rset,
    m0,
    m1,
    m2,
    hi,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr
  );
}

/// Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`.
// local
[[nodiscard]] AlVal xa_umac_sym_in_rmeta_p(auto s, auto rmeta) {
  const auto raw = al_str(s);
  const auto n = al_len(raw);
  if (n == int64_t{0}) {
    return xa_sb_has_p("", al_at_c<0>(rmeta));
  } else if ((al_at_c<5>(rmeta) & al_shl(int64_t{1}, al_if((n < int64_t{60}), [&]() { return n; }, [&]() { return int64_t{60}; }))) == int64_t{0}) {
    return nullptr;
  } else {
    const auto c = al_at_c<0>(raw);
    const auto cand1 = [&]() -> AlVal {
      if (c < int64_t{60}) {
        return (!((al_at_c<1>(rmeta) & al_shl(int64_t{1}, c)) == int64_t{0}));
      } else if (c < int64_t{120}) {
        return (!((al_at_c<2>(rmeta) & al_shl(int64_t{1}, al_fx_sub(c, int64_t{60}))) == int64_t{0}));
      } else if (c < int64_t{128}) {
        return (!((al_at_c<3>(rmeta) & al_shl(int64_t{1}, al_fx_sub(c, int64_t{120}))) == int64_t{0}));
      } else {
        return al_at_c<4>(rmeta);
      }
    }();
    if (!al_truthy(cand1)) {
      return nullptr;
    } else {
      const auto lc = al_at(raw, al_fx_sub(n, int64_t{1}));
      const auto cand2 = [&]() -> AlVal {
        if (lc < int64_t{60}) {
          return (!((al_at_c<6>(rmeta) & al_shl(int64_t{1}, lc)) == int64_t{0}));
        } else if (lc < int64_t{120}) {
          return (!((al_at_c<7>(rmeta) & al_shl(int64_t{1}, al_fx_sub(lc, int64_t{60}))) == int64_t{0}));
        } else if (lc < int64_t{128}) {
          return (!((al_at_c<8>(rmeta) & al_shl(int64_t{1}, al_fx_sub(lc, int64_t{120}))) == int64_t{0}));
        } else {
          return al_at_c<9>(rmeta);
        }
      }();
      if (al_truthy(cand2)) {
        const auto rset = al_at_c<0>(rmeta);
        return al_or(
          xa_sb_has_p(raw, rset),
          [&]() -> AlVal {
            return al_and(
              xa_str_has_upper_p(raw, int64_t{0}, n),
              [&]() -> AlVal {
                return xa_sb_has_p(al_string_downcase(raw), rset);
              }
            );
          }
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`.
// local
[[nodiscard]] AlVal xa_umac_mentions_fast_spine(auto x, auto rem, auto rmeta) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    const auto tl = al_tail(x);
    if (al_is_pair(hd)) {
      return xa_umac_mentions_fast_spine(
        hd,
        al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(tl, rem); }),
        rmeta
      );
    } else if (al_is_sym(hd) && al_truthy(xa_umac_sym_in_rmeta_p(hd, rmeta))) {
      return true;
    } else {
      return xa_umac_mentions_fast_spine(tl, rem, rmeta);
    }
  } else if (al_is_sym(x) && al_truthy(xa_umac_sym_in_rmeta_p(x, rmeta))) {
    return true;
  } else if (al_is_null(rem)) {
    return nullptr;
  } else {
    return xa_umac_mentions_fast_spine(al_head(rem), al_tail(rem), rmeta);
  }
}

/// Scan one cdr spine for macro name mentions, queuing only nested pairs.
[[nodiscard]] AlVal xa_umac_mentions_spine(auto x, auto rem, auto rset) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    if (al_is_pair(hd)) {
      return xa_umac_mentions_spine(hd, al_cons(al_tail(x), rem), rset);
    } else if (al_is_sym(hd) && al_truthy(xa_sb_has_p(al_string_downcase(al_str(hd)), rset))) {
      return true;
    } else {
      return xa_umac_mentions_spine(al_tail(x), rem, rset);
    }
  } else if (al_is_sym(x) && al_truthy(xa_sb_has_p(al_string_downcase(al_str(x)), rset))) {
    return true;
  } else {
    return xa_umac_mentions_any(rem, rset);
  }
}

/// Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox.
[[nodiscard]] AlVal xa_umac_mentions_any(auto stk, auto rset) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    return xa_umac_mentions_spine(al_head(stk), al_tail(stk), rset);
  }
}

/// First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols.
// local
[[nodiscard]] AlVal xa_umac_partition_fast(auto forms, auto rmeta, auto idx, auto skel, auto work) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(skel), al_reverse(work));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (al_eq(al_head(f), al_sym("defmacro")) ||
        al_equal(al_string_downcase(al_str(al_head(f))), "defmacro")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_truthy(xa_umac_sym_in_rmeta_p(al_nth(int64_t{1}, f), rmeta))) {
      return xa_umac_partition_fast(al_tail(forms), rmeta, idx, skel, work);
    } else if (al_truthy(xa_umac_mentions_fast_spine(f, nullptr, rmeta))) {
      return xa_umac_partition_fast(
        al_tail(forms),
        rmeta,
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(al_sym("slot"), idx), skel),
        al_cons(al_cons(idx, f), work)
      );
    } else {
      return xa_umac_partition_fast(
        al_tail(forms),
        rmeta,
        idx,
        al_cons(al_cons(al_sym("keep"), f), skel),
        work
      );
    }
  }
}

/// Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items.
[[nodiscard]] AlVal xa_umac_partition(auto forms, auto rset, auto idx, auto skel, auto work) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(skel), al_reverse(work));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "defmacro") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_nth(int64_t{1}, f))), rset))))) {
      return xa_umac_partition(al_tail(forms), rset, idx, skel, work);
    } else if (al_truthy(xa_umac_mentions_any(al_list(f), rset))) {
      return xa_umac_partition(
        al_tail(forms),
        rset,
        (idx + int64_t{1}),
        al_cons(al_cons(al_sym("slot"), idx), skel),
        al_cons(al_cons(idx, f), work)
      );
    } else {
      return xa_umac_partition(
        al_tail(forms),
        rset,
        idx,
        al_cons(al_cons(al_sym("keep"), f), skel),
        work
      );
    }
  }
}

/// Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch.
[[nodiscard]] AlVal xa_umac_take_n(auto xs, auto n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_umac_take_n(al_tail(xs), (n - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map.
[[nodiscard]] AlVal xa_umac_put_batch(auto pairs, auto amap) {
  if (al_is_null(pairs)) {
    return amap;
  } else {
    const auto p = al_head(pairs);
    return xa_umac_put_batch(al_tail(pairs), xa_avl_put(al_str(al_head(p)), al_tail(p), amap));
  }
}

/// Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order.
[[nodiscard]] AlVal xa_umac_splice_skel(auto skel, auto amap, auto acc) {
  if (al_is_null(skel)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(skel);
    if (al_eq(al_head(it), al_sym("keep"))) {
      return xa_umac_splice_skel(al_tail(skel), amap, al_cons(al_tail(it), acc));
    } else {
      const auto hit = xa_avl_get(al_str(al_tail(it)), amap);
      return xa_umac_splice_skel(
        al_tail(skel),
        amap,
        xa_rev_prepend(
          al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); }),
          acc
        )
      );
    }
  }
}

/// Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry.
[[nodiscard]] AlVal xa_umac_is_oom_err_p(auto msg) {
  return (al_is_str(msg) && al_equal(msg, "Sandbox memory limit exceeded"));
}

/// Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
/// xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
/// head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
/// bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
/// xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
/// call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
[[nodiscard]] AlVal xa_umac_batch_fuel() {
  return int64_t{50000000};
}

/// Return the initial per-compilation macro-expansion CPU step pool (2e8 steps).
[[nodiscard]] AlVal xa_umac_total_fuel() {
  return int64_t{200000000};
}

/// Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool.
[[nodiscard]] AlVal xa_umac_site_fuel() {
  return int64_t{1000000};
}

/// Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool.
[[nodiscard]] AlVal xa_umac_fuel_cap() {
  return int64_t{1000000000};
}

/// Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size.
[[nodiscard]] AlVal xa_umac_pair_fuel() {
  return int64_t{30000};
}

/// Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry.
[[nodiscard]] AlVal xa_umac_fuel_err_p(auto msg) {
  return (al_is_str(msg) && al_equal(msg, "Sandbox fuel limit exceeded"));
}

/// Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting.
[[nodiscard]] AlVal xa_umac_unq_forms(auto ents, auto acc) {
  if (al_is_null(ents)) {
    return acc;
  } else {
    return xa_umac_unq_forms(al_tail(ents), al_cons(al_head(al_head(ents)), acc));
  }
}

/// (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
/// operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
[[nodiscard]] AlVal xa_umac_count_sites(auto stk, auto rset, auto n, auto p) {
  if (al_is_null(stk)) {
    return al_cons(n, p);
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(x))) {
      return xa_umac_count_sites(rem, rset, n, p);
    } else {
      const auto hd = al_head(x);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") ||
          al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit"))) {
        return xa_umac_count_sites(rem, rset, n, (p + int64_t{1}));
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(al_tail(x)) &&
        al_is_null(al_tail(al_tail(x)))) {
        return xa_umac_count_sites(
          xa_umac_unq_forms(
            xa_umac_push_qq_unq(
              al_list(al_cons(al_nth(int64_t{1}, x), int64_t{0})),
              nullptr,
              nullptr
            ),
            rem
          ),
          rset,
          n,
          (p + int64_t{1})
        );
      } else {
        return xa_umac_count_sites(
          xa_mod_push_any(x, rem),
          rset,
          al_if((al_is_sym(hd) && (!(al_is_null(xa_avl_get(al_string_downcase(al_str(hd)), rset))))), [&]() { return (n + int64_t{1}); }, [&]() { return n; }),
          (p + int64_t{1})
        );
      }
    }
  }
}

/// Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`.
[[nodiscard]] AlVal xa_umac_allow(auto stk, auto rset) {
  const auto cp = xa_umac_count_sites(stk, rset, int64_t{0}, int64_t{0});
  const auto a = (xa_umac_site_fuel() * al_head(cp));
  const auto b = (xa_umac_pair_fuel() * al_tail(cp));
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
/// while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
// effects: !jit
[[nodiscard]] AlVal xa_umac_stage0_host_p() {
  return (al_len(xa_jit_sandbox_stats(
    nullptr,
    al_cat("__xam_probe", al_bytes_byte(int64_t{0})),
    nullptr,
    "none",
    int64_t{1},
    int64_t{1}
  )) == int64_t{2});
}

/// Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
/// on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
// effects: !jit
[[nodiscard]] AlVal xa_umac_scratch_caps() {
  if (al_truthy(xa_umac_stage0_host_p())) {
    return "none";
  } else {
    return xa_macro_scratch_caps();
  }
}

/// One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left).
// effects: !jit
[[nodiscard]] AlVal xa_umac_run_batch(auto bundle, auto fn, auto args, auto avail, auto blim) {
  const auto cap = al_if((avail < blim), [&]() { return avail; }, [&]() { return blim; });
  if (cap <= int64_t{0}) {
    return std::vector<AlVal>{
      al_sym("err"),
      "Macro expansion step budget exceeded",
      int64_t{0},
      int64_t{0},
    };
  } else {
    return xa_jit_sandbox_stats(bundle, fn, args, xa_umac_scratch_caps(), int64_t{67108864}, cap);
  }
}

/// Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results).
[[nodiscard]] AlVal xa_umac_res_used(auto res) {
  if (al_is_vec(res) && (al_len(res) > int64_t{2}) && al_is_int(al_at_c<2>(res))) {
    return al_at_c<2>(res);
  } else {
    return int64_t{0};
  }
}

/// The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat.
[[nodiscard]] AlVal xa_umac_depth_err_p(auto msg) {
  return (al_is_str(msg) &&
    (al_equal(msg, "Maximum recursion depth exceeded") ||
      al_equal(msg, "Maximum recursion depth exceeded\n")));
}

/// Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`.
[[nodiscard]] AlVal xa_umac_unflat_pop(auto n, auto vs, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vs);
  } else {
    return xa_umac_unflat_pop((n - int64_t{1}), al_tail(vs), al_cons(al_head(vs), acc));
  }
}

/// Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
/// top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
[[nodiscard]] AlVal xa_umac_unflat_loop(auto toks, auto vs) {
  if (al_is_null(toks)) {
    return al_head(vs);
  } else if (al_is_pair(al_head(toks))) {
    return xa_umac_unflat_loop(al_tail(toks), al_cons(al_head(al_head(toks)), vs));
  } else if (al_equal(al_head(toks), int64_t{0})) {
    return xa_umac_unflat_loop(
      al_tail(toks),
      al_cons(al_cons(al_head(al_tail(vs)), al_head(vs)), al_tail(al_tail(vs)))
    );
  } else {
    const auto pk = xa_umac_unflat_pop((al_head(toks) - int64_t{1}), vs, nullptr);
    return xa_umac_unflat_loop(al_tail(toks), al_cons(al_vec_from_list(al_head(pk)), al_tail(pk)));
  }
}

/// Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
/// size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
// effects: !jit
[[nodiscard]] AlVal xa_umac_exec_batches(auto bundle, auto work, auto cur_id, auto cur_tot, auto amap, auto first_p, auto bsize, auto left, auto rset, auto seed_mgs) {
  if (al_is_null(work) && al_is_null(first_p)) {
    return al_cons(true, al_list(amap, cur_id, cur_tot, left));
  } else {
    const auto tk = xa_umac_take_n(work, bsize, nullptr);
    const auto chunk = al_head(tk);
    const auto rem = al_tail(tk);
    const auto allow = xa_umac_allow(al_list(chunk), rset);
    const auto avail = [&]() -> AlVal {
      const auto a = (left + allow);
      if (a < xa_umac_fuel_cap()) {
        return a;
      } else {
        return xa_umac_fuel_cap();
      }
    }();
    const auto blim = (xa_umac_batch_fuel() + allow);
    const auto args = al_list(chunk, cur_id, cur_tot, seed_mgs);
    const auto res0 = xa_umac_run_batch(bundle, "__xam_expand_batch", args, avail, blim);
    const auto used0 = xa_umac_res_used(res0);
    const auto flat_p = al_and(
      (!(al_equal(al_at_c<0>(res0), al_sym("ok")))),
      [&]() -> AlVal {
        return xa_umac_depth_err_p(al_at_c<1>(res0));
      }
    );
    const auto avail1 = al_if(al_truthy(flat_p), [&]() { return (avail - used0); }, [&]() { return avail; });
    const auto res1 = al_if(al_truthy(flat_p), [&]() { return xa_umac_run_batch(bundle, "__xam_expand_batch_flat", args, avail1, blim); }, [&]() { return res0; });
    const auto res = [&]() -> AlVal {
      if (al_truthy(flat_p) && al_equal(al_at_c<0>(res1), al_sym("ok"))) {
        return std::vector<AlVal>{
          al_sym("ok"),
          al_cons(xa_umac_unflat_loop(al_head(al_at_c<1>(res1)), nullptr), al_tail(al_at_c<1>(res1))),
        };
      } else {
        return res1;
      }
    }();
    const auto used = al_if(al_truthy(flat_p), [&]() { return (used0 + xa_umac_res_used(res1)); }, [&]() { return used0; });
    const auto left2 = (avail - used);
    if (!(al_equal(al_at_c<0>(res), al_sym("ok")))) {
      const auto emsg0 = al_if(al_is_str(al_at_c<1>(res)), [&]() { return al_at_c<1>(res); }, [&]() { return al_format_sexp(al_at_c<1>(res)); });
      const auto emsg = al_if((al_truthy(xa_umac_fuel_err_p(emsg0)) && (avail1 < blim)), [&]() { return "Macro expansion step budget exceeded"; }, [&]() { return emsg0; });
      const auto clen = xa_list_len(chunk);
      if ((clen > int64_t{1}) && al_truthy(xa_umac_is_oom_err_p(emsg))) {
        return xa_umac_exec_batches(
          bundle,
          work,
          cur_id,
          cur_tot,
          amap,
          first_p,
          al_div(clen, int64_t{2}),
          left2,
          rset,
          seed_mgs
        );
      } else {
        return al_cons(nullptr, emsg);
      }
    } else {
      const auto out = al_at_c<1>(res);
      const auto pairs = al_nth(int64_t{0}, out);
      const auto nid = al_nth(int64_t{1}, out);
      const auto ntot = al_nth(int64_t{2}, out);
      const auto amap2 = xa_umac_put_batch(pairs, amap);
      const auto seed2 = al_if(al_is_null(rem), [&]() { return seed_mgs; }, [&]() { return xa_umac_mg_uniq_loop(al_list(pairs), xa_umac_list_to_avl(seed_mgs, nullptr), seed_mgs); });
      return xa_umac_exec_batches(bundle, rem, nid, ntot, amap2, nullptr, bsize, left2, rset, seed2);
    }
  }
}

/// Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions.
[[nodiscard]] AlVal xa_umac_chk_no_xam_defs_loop(auto stk) {
  if (al_is_null(al_is_pair(stk))) {
    return true;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local")) {
        const auto fn = xa_def_hdr_name(al_nth(int64_t{1}, f));
        if ((!al_is_null(fn)) && al_truthy(xa_umac_xam_pfx_p(al_str(fn)))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal macro symbol in user code: ", al_str(fn))));
        } else {
          return xa_umac_chk_no_xam_defs_loop(rem);
        }
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(al_tail(f)))) {
        return xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(al_tail(al_tail(f)), rem));
      } else if (al_equal(hn, "progn")) {
        return xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(al_tail(f), rem));
      } else if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
        return xa_umac_chk_no_xam_defs_loop(al_cons(al_nth(int64_t{2}, f), rem));
      } else {
        return xa_umac_chk_no_xam_defs_loop(rem);
      }
    } else {
      return xa_umac_chk_no_xam_defs_loop(rem);
    }
  }
}

/// A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
/// walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
[[nodiscard]] AlVal xa_umac_chk_no_xam_defs(auto forms) {
  [[maybe_unused]] const auto _pg = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms, nullptr, nullptr));
  return xa_umac_chk_no_xam_defs_loop(forms);
}

/// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`.
[[nodiscard]] AlVal xa_umac_tag_forms(auto xs, auto in_pg, auto stk) {
  if (al_is_pair(xs)) {
    return xa_umac_tag_forms(al_tail(xs), in_pg, al_cons(al_cons(in_pg, al_head(xs)), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(al_cons(in_pg, xs), stk);
  }
}

/// `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
/// one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
/// (macro-emitted progns are spliced and collected later).
[[nodiscard]] AlVal xa_umac_chk_progn_defmacro_loop(auto stk) {
  if (al_is_null(al_is_pair(stk))) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto f = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_truthy(al_head(it)) && al_equal(hn, "defmacro")) {
        throw std::runtime_error(al_str(al_cat("defmacro must be a top-level form, not inside (progn ...): ", al_format_sexp(al_nth(int64_t{1}, f)))));
      } else if (al_truthy(al_head(it)) && (al_equal(hn, "trait") || al_equal(hn, "impl"))) {
        throw std::runtime_error(al_str(al_cat("Trait error: ", al_cat(hn, " must be a top-level form, not inside (progn ...)"))));
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(al_tail(f)))) {
        return xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(al_tail(al_tail(f)), al_head(it), rem));
      } else if (al_equal(hn, "progn")) {
        return xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(al_tail(f), true, rem));
      } else {
        return xa_umac_chk_progn_defmacro_loop(rem);
      }
    } else {
      return xa_umac_chk_progn_defmacro_loop(rem);
    }
  }
}

/// Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes.
// local
[[nodiscard]] AlVal xa_umac_prep_opts_pf(auto forms0, auto allow_stash, auto ifm, int64_t pf) {
  const auto forms = al_if(((pf >= int64_t{0}) && ((pf & int64_t{1}) == int64_t{0})), [&]() { return forms0; }, [&]() { return xa_norm_vec_lits(forms0); });
  [[maybe_unused]] const auto _chk = al_if(((pf >= int64_t{0}) && ((pf & int64_t{2}) == int64_t{0})), [&]() { return true; }, [&]() { return xa_check_no_internal_syms_only_opts(forms, allow_stash); });
  [[maybe_unused]] const auto _chkx = xa_umac_chk_no_xam_defs(forms);
  [[maybe_unused]] const auto _nchk = al_if(((pf >= int64_t{0}) && ((pf & int64_t{4}) == int64_t{0})), [&]() { return true; }, [&]() { return xa_mod_chk_nested_modimp(forms); });
  const auto hasm = al_if(((pf >= int64_t{0}) && ((pf & int64_t{8}) == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_mod_has_forms_p(forms); });
  const auto mres = al_if(al_truthy(hasm), [&]() { return xa_expand_modules_if_ext(forms, ifm); }, [&]() { return al_cons(forms, nullptr); });
  const auto mforms = al_head(mres);
  const auto imp_unqual = al_tail(mres);
  [[maybe_unused]] const auto _pchk = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(mforms); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, nullptr));
  [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_collide(mforms, ifm);
  const auto max_mg = al_if(((!al_truthy(hasm)) && (pf >= int64_t{0}) && ((pf & int64_t{32}) == int64_t{0})), [&]() { return int64_t{-1}; }, [&]() { return xa_umac_max_mg_loop(al_list(mforms), int64_t{-1}); });
  const auto start_id = al_if((max_mg < int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return (max_mg + int64_t{1}); });
  const auto scope = al_if(al_truthy(hasm), [&]() { return xa_mod_scope_bind_map(forms, ifm); }, [&]() { return nullptr; });
  return al_list(hasm, mforms, start_id, imp_unqual, scope, (max_mg < int64_t{0}));
}

/// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
/// check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
/// builds; returns `(hasm mforms start-id imp-unqual)`.
[[nodiscard]] AlVal xa_umac_prep_opts(auto forms0, auto allow_stash, auto ifm) {
  return xa_umac_prep_opts_pf(forms0, allow_stash, ifm, int64_t{-1});
}

/// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes).
[[nodiscard]] AlVal xa_umac_prep(auto forms0) {
  return xa_umac_prep_opts(forms0, nullptr, nullptr);
}

/// Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking.
[[nodiscard]] AlVal xa_umac_top_macro_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      return xa_umac_top_macro_names(
        al_tail(forms),
        xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, f))), true, acc)
      );
    } else {
      return xa_umac_top_macro_names(al_tail(forms), acc);
    }
  }
}

/// Reject programs that define the same name as both a function and a macro.
[[nodiscard]] AlVal xa_umac_chk_fn_macro_clash(auto forms, auto mset) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    const auto fn = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    if (!al_is_null(fn)) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto nm = al_string_downcase(al_str(fn));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!(al_is_null(xa_avl_get(nm, mset))))) {
        throw std::runtime_error(al_str(al_cat("Name defined as both a function and a macro: ", nm)));
      } else {
        return xa_umac_chk_fn_macro_clash(al_tail(forms), mset);
      }
    } else {
      return xa_umac_chk_fn_macro_clash(al_tail(forms), mset);
    }
  }
}

/// Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
/// pulled into a macro expansion wave and are unreferenced by surviving runtime code.
[[nodiscard]] AlVal xa_umac_priv_def_name(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_pair(al_tail(al_tail(al_tail(f))))) {
    const auto hd = al_string_downcase(al_str(al_head(f)));
    const auto fn = xa_def_hdr_name(al_nth(int64_t{1}, f));
    if ((!al_is_null(fn)) && (al_equal(hd, "def-") || al_equal(hd, "defun-local"))) {
      return al_string_downcase(al_str(fn));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form.
[[nodiscard]] AlVal xa_umac_any_def_name(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
    const auto hd = al_string_downcase(al_str(al_head(f)));
    const auto fn = xa_def_hdr_name(al_nth(int64_t{1}, f));
    if ((!al_is_null(fn)) &&
      (al_equal(hd, "def") ||
        al_equal(hd, "defun") ||
        al_equal(hd, "def-") ||
        al_equal(hd, "defun-local"))) {
      return al_string_downcase(al_str(fn));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
/// the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
[[nodiscard]] AlVal xa_umac_mh_orig_name(auto nm) {
  const auto i = al_string_find(nm, "/__xa_mh_", int64_t{0});
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    return al_cat(al_sub(nm, int64_t{0}, (i + int64_t{1})), al_sub(nm, (i + int64_t{9}), al_len(nm)));
  }
}

/// Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates.
[[nodiscard]] AlVal xa_umac_record_priv_helpers(auto helpers, auto hset) {
  if (al_is_null(helpers)) {
    return hset;
  } else {
    const auto nm = xa_umac_priv_def_name(al_head(helpers));
    if (al_is_null(nm)) {
      return xa_umac_record_priv_helpers(al_tail(helpers), hset);
    } else {
      const auto orig = xa_umac_mh_orig_name(nm);
      return xa_umac_record_priv_helpers(
        al_tail(helpers),
        xa_avl_put(
          nm,
          true,
          al_if(al_is_null(orig), [&]() { return hset; }, [&]() { return xa_avl_put(orig, true, hset); })
        )
      );
    }
  }
}

/// Check whether any parameter in a definition carries a refinement predicate.
[[nodiscard]] AlVal xa_umac_params_have_ref_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
      return true;
    } else {
      return xa_umac_params_have_ref_p(al_tail(ps));
    }
  }
}

/// Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning).
[[nodiscard]] AlVal xa_umac_def_has_spec_p(auto f) {
  if (al_is_null(al_is_pair(f)) ||
    al_is_null(al_is_pair(al_tail(f))) ||
    al_is_null(al_is_pair(al_tail(al_tail(f)))) ||
    al_is_null(al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return nullptr;
  } else {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    const auto cs = xa_split_defun_contracts(al_nth(int64_t{4}, sig), nullptr, nullptr, nullptr);
    return al_or(
      xa_umac_params_have_ref_p(al_nth(int64_t{2}, f)),
      [&]() -> AlVal {
        return al_or(
          al_and(al_head(sig), [&]() -> AlVal { return xa_umac_ret_ref_p(al_nth(int64_t{1}, sig)); }),
          [&]() -> AlVal {
            return ((!(al_is_null(al_nth(int64_t{0}, cs)))) ||
              (!(al_is_null(al_nth(int64_t{1}, cs)))) ||
              (!(al_is_null(al_nth(int64_t{2}, cs)))));
          }
        );
      }
    );
  }
}

/// Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable.
[[nodiscard]] AlVal xa_umac_index_prune_cands(auto forms, auto hset, auto cmap, auto dups) {
  if (al_is_null(forms)) {
    return al_cons(cmap, dups);
  } else {
    const auto f = al_head(forms);
    const auto anm = xa_umac_any_def_name(f);
    if (al_is_null(anm) || al_is_null(xa_avl_get(anm, hset))) {
      return xa_umac_index_prune_cands(al_tail(forms), hset, cmap, dups);
    } else {
      const auto pnm = xa_umac_priv_def_name(f);
      if (al_is_null(pnm) ||
        al_truthy(xa_umac_def_has_spec_p(f)) ||
        (!(al_is_null(xa_avl_get(anm, cmap)))) ||
        (!(al_is_null(xa_avl_get(anm, dups))))) {
        return xa_umac_index_prune_cands(al_tail(forms), hset, cmap, xa_avl_put(anm, true, dups));
      } else {
        return xa_umac_index_prune_cands(al_tail(forms), hset, xa_avl_put(pnm, f, cmap), dups);
      }
    }
  }
}

/// Check whether a top-level form is a non-duplicate prunable private macro helper.
[[nodiscard]] AlVal xa_umac_is_prunable_cand_p(auto f, auto cmap, auto dups) {
  const auto nm = xa_umac_priv_def_name(f);
  return ((!al_is_null(nm)) &&
    (!(al_is_null(xa_avl_get(nm, cmap)))) &&
    al_is_null(xa_avl_get(nm, dups)));
}

/// Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers.
[[nodiscard]] AlVal xa_umac_collect_noncand_syms(auto forms, auto cmap, auto dups, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    return xa_umac_syms_in_next(
      forms,
      cmap,
      dups,
      xa_umac_cmap_syms(al_map_keys(cmap), AlMap{}),
      acc
    );
  }
}

/// Compute the transitive set of private macro helpers still referenced by surviving runtime code.
[[nodiscard]] AlVal xa_umac_live_priv_loop(auto todo, auto cmap, auto dups, auto live) {
  if (al_is_null(todo)) {
    return live;
  } else {
    const auto nm = al_head(todo);
    const auto rem = al_tail(todo);
    const auto hit = xa_avl_get(nm, cmap);
    if ((!al_is_null(hit)) && al_is_null(xa_avl_get(nm, dups)) && al_is_null(xa_avl_get(nm, live))) {
      const auto f = al_tail(hit);
      return xa_umac_live_priv_loop(
        xa_umac_all_syms_loop(al_list(al_tail(al_tail(f))), rem),
        cmap,
        dups,
        xa_avl_put(nm, true, live)
      );
    } else {
      return xa_umac_live_priv_loop(rem, cmap, dups, live);
    }
  }
}

/// Drop unreferenced compile-time-only private macro helpers from the post-expansion form list.
[[nodiscard]] AlVal xa_umac_filter_live_privs(auto forms, auto cmap, auto dups, auto live, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_is_prunable_cand_p(f, cmap, dups)) &&
      al_is_null(xa_avl_get(xa_umac_priv_def_name(f), live))) {
      return xa_umac_filter_live_privs(al_tail(forms), cmap, dups, live, acc);
    } else {
      return xa_umac_filter_live_privs(al_tail(forms), cmap, dups, live, al_cons(f, acc));
    }
  }
}

/// Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete.
[[nodiscard]] AlVal xa_umac_prune_dead_helpers(auto forms, auto hset) {
  if (al_is_null(hset)) {
    return forms;
  } else {
    const auto idx = xa_umac_index_prune_cands(forms, hset, nullptr, nullptr);
    const auto cmap = al_head(idx);
    const auto dups = al_tail(idx);
    if (al_is_null(cmap)) {
      return forms;
    } else {
      const auto seeds = xa_umac_collect_noncand_syms(forms, cmap, dups, nullptr);
      const auto live = xa_umac_live_priv_loop(seeds, cmap, dups, nullptr);
      return xa_umac_filter_live_privs(forms, cmap, dups, live, nullptr);
    }
  }
}

/// Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions.
// local
[[nodiscard]] AlVal xa_umac_ready_meta(auto ready, auto hasauth, auto authcounts, auto pre_mset, auto mmod_acc, auto defids_map) {
  if (al_is_null(ready)) {
    return al_list(al_reverse(mmod_acc), defids_map, authcounts);
  } else {
    const auto mf = al_head(ready);
    const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    const auto mids = xa_umac_mg_ids_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr);
    const auto is_pre = ((!al_is_null(pre_mset)) && (!(al_is_null(xa_avl_get(mname, pre_mset)))));
    const auto is_xamp = xa_mod_xam_mangled_p(mname);
    const auto ownm0 = al_if((al_truthy(is_pre) || al_truthy(is_xamp)), [&]() { return nullptr; }, [&]() { return xa_mod_priv_of_fn(mname); });
    const auto mkey = al_if(((!al_is_null(ownm0)) && al_truthy(hasauth)), [&]() { return al_cat("mac:", mname); }, [&]() { return nullptr; });
    const auto mhit = al_if(al_is_null(mkey), [&]() { return nullptr; }, [&]() { return xa_avl_get(mkey, authcounts); });
    [[maybe_unused]] const auto _redef = [&]() -> AlVal {
      if ((!al_is_null(mhit)) && (al_tail(mhit) <= int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", al_str(al_nth(int64_t{1}, mf)))));
      } else {
        return true;
      }
    }();
    const auto ownm = al_if(((!al_is_null(mhit)) && (al_tail(mhit) > int64_t{0})), [&]() { return ownm0; }, [&]() { return nullptr; });
    const auto ac2 = al_if(al_is_null(ownm), [&]() { return authcounts; }, [&]() { return xa_avl_put(mkey, (al_tail(mhit) - int64_t{1}), authcounts); });
    const auto nmmod = al_if(al_is_null(ownm), [&]() { return mmod_acc; }, [&]() { return al_cons(al_cons(mname, ownm), mmod_acc); });
    return xa_umac_ready_meta(
      al_tail(ready),
      hasauth,
      ac2,
      pre_mset,
      nmmod,
      al_put(defids_map, mname, mids)
    );
  }
}

/// Convert an alist of `(k . v)` pairs into a map (first occurrence wins).
// local
[[nodiscard]] AlVal xa_umac_fw_al_map(auto al, auto mp) {
  if (al_is_null(al)) {
    return mp;
  } else {
    return xa_umac_fw_al_map(
      al_tail(al),
      al_if(al_has(mp, al_head(al_head(al))), [&]() { return mp; }, [&]() { return al_put(mp, al_head(al_head(al)), al_tail(al_head(al))); })
    );
  }
}

/// Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`.
// local
[[nodiscard]] AlVal xa_umac_fw_rmap(auto rl, auto mp) {
  if (al_is_null(rl)) {
    return mp;
  } else {
    return xa_umac_fw_rmap(
      al_tail(rl),
      al_if(al_has(mp, al_head(al_head(rl))), [&]() { return mp; }, [&]() { return al_put(mp, al_head(al_head(rl)), xa_umac_fw_al_map(al_tail(al_head(rl)), AlMap{})); })
    );
  }
}

/// Build `priv-sym -> owning-mod` map from AVL `privmap`.
// local
[[nodiscard]] AlVal xa_umac_fw_priv_map(auto privmap) {
  if (al_is_null(privmap)) {
    return AlMap{};
  } else {
    return xa_umac_fw_al_map(
      xa_umac_priv_pairs(xa_avl_keys_stk(al_list(privmap), nullptr), privmap, nullptr),
      AlMap{}
    );
  }
}

/// Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
/// cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
// local
[[nodiscard]] AlVal xa_umac_fw_invoke(auto hn, auto args, auto lex, auto ctx, auto st) {
  const auto mid = al_at_c<0>(st);
  const auto tot = al_at_c<1>(st);
  const auto gm = al_at_c<2>(st);
  const auto fuel = al_at_c<3>(st);
  const auto wmem = al_at_c<4>(st);
  if ((tot >= int64_t{200000}) ||
    (wmem <= int64_t{0}) ||
    (!(al_truthy(xa_umac_fw_arg_ok_p(al_list(al_cons(args, int64_t{0})), int64_t{16384}, int64_t{256}))))) {
    return nullptr;
  } else {
    const auto cmem = al_if((wmem < int64_t{16777216}), [&]() { return wmem; }, [&]() { return int64_t{16777216}; });
    const auto ev = xa_fev_call_macro(hn, args, mid, al_at_c<0>(ctx), fuel, cmem);
    if (al_is_null(ev)) {
      return nullptr;
    } else {
      const auto ex = al_nth(int64_t{1}, ev);
      const auto rem_fuel = al_nth(int64_t{2}, ev);
      const auto rem_wmem = al_fx_sub(wmem, al_fx_sub(cmem, al_nth(int64_t{3}, ev)));
      const auto bud0 = al_if((rem_fuel < int64_t{65536}), [&]() { return rem_fuel; }, [&]() { return int64_t{65536}; });
      const auto cr = xa_umac_fchk_out_l(
        al_list(al_cons(ex, int64_t{0})),
        args,
        mid,
        int64_t{0},
        hn,
        ctx,
        gm,
        bud0
      );
      if (al_is_null(cr)) {
        return nullptr;
      } else {
        const auto mr = xa_umac_fmr_out(ex, hn, lex, ctx);
        const auto f2 = al_fx_sub(rem_fuel, al_fx_sub(bud0, al_tail(cr)));
        if (al_is_null(mr) || (f2 <= int64_t{0}) || (rem_wmem <= int64_t{0})) {
          return nullptr;
        } else {
          return al_cons(al_tail(mr), std::vector<AlVal>{
            (mid + int64_t{1}),
            al_fx_add(tot, int64_t{1}),
            al_head(cr),
            f2,
            rem_wmem,
          });
        }
      }
    }
  }
}

/// CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
/// `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
// local
[[nodiscard]] AlVal xa_umac_fw_qq_ev(auto form, auto depth, auto lex, auto ctx, auto st, auto kstk) {
  if (al_is_null(al_is_pair(form))) {
    return xa_umac_fw_co(form, ctx, st, kstk);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
      if (al_is_null(al_is_pair(tl))) {
        return xa_umac_fw_co(form, ctx, st, kstk);
      } else {
        return xa_umac_fw_qq_ev(
          al_head(tl),
          depth,
          lex,
          ctx,
          st,
          al_cons(al_list(int64_t{17}, al_tail(tl), depth, lex), al_cons(al_list(int64_t{14}, hd), kstk))
        );
      }
    } else if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
        al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        return xa_umac_fw_ev(
          al_head(tl),
          lex,
          int64_t{0},
          ctx,
          st,
          al_cons(al_list(int64_t{15}, hd), kstk)
        );
      } else {
        return xa_umac_fw_qq_ev(
          al_head(tl),
          al_fx_sub(depth, int64_t{1}),
          lex,
          ctx,
          st,
          al_cons(al_list(int64_t{15}, hd), kstk)
        );
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xa_umac_fw_qq_ev(
        al_head(tl),
        al_fx_add(depth, int64_t{1}),
        lex,
        ctx,
        st,
        al_cons(al_list(int64_t{15}, hd), kstk)
      );
    } else {
      return xa_umac_fw_qq_ev(
        hd,
        depth,
        lex,
        ctx,
        st,
        al_cons(al_list(int64_t{13}, tl, depth, lex), kstk)
      );
    }
  }
}

/// Queue expression list `xs` onto compiled host walker continuation `kstk`.
// local
[[nodiscard]] AlVal xa_umac_fw_ev_list(auto xs, auto lex, auto ctx, auto st, auto kstk) {
  if (al_is_null(xs)) {
    return xa_umac_fw_co(nullptr, ctx, st, kstk);
  } else {
    return xa_umac_fw_ev(
      al_head(xs),
      lex,
      int64_t{0},
      ctx,
      st,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), lex), kstk)
    );
  }
}

/// Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker.
// local
[[nodiscard]] AlVal xa_umac_fw_let_step(auto hd, auto nd, auto td, auto body, auto blex, auto is_st, auto olex, auto ctx, auto st, auto kstk) {
  if (al_is_null(td)) {
    return xa_umac_fw_ev_list(
      body,
      blex,
      ctx,
      st,
      al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(nd))), kstk)
    );
  } else {
    const auto b0 = al_head(td);
    const auto nlex = al_if(al_truthy(is_st), [&]() { return blex; }, [&]() { return olex; });
    if (al_is_pair(b0) && (xa_umac_fw_len(b0, int64_t{0}) == int64_t{2})) {
      return xa_umac_fw_ev(
        al_nth(int64_t{1}, b0),
        nlex,
        int64_t{0},
        ctx,
        st,
        al_cons(al_list(
          int64_t{2},
          hd,
          nd,
          al_tail(td),
          body,
          al_head(b0),
          xa_umac_fw_bind_one(al_head(b0), blex),
          is_st,
          olex
        ), kstk)
      );
    } else if (al_is_pair(b0) && (xa_umac_fw_len(b0, int64_t{0}) == int64_t{1})) {
      return xa_umac_fw_let_step(
        hd,
        al_cons(b0, nd),
        al_tail(td),
        body,
        xa_umac_fw_bind_one(al_head(b0), blex),
        is_st,
        olex,
        ctx,
        st,
        kstk
      );
    } else if (al_is_sym(b0)) {
      return xa_umac_fw_let_step(
        hd,
        al_cons(b0, nd),
        al_tail(td),
        body,
        xa_umac_fw_bind_one(b0, blex),
        is_st,
        olex,
        ctx,
        st,
        kstk
      );
    } else {
      return xa_umac_fw_ev_list(
        body,
        blex,
        ctx,
        st,
        al_cons(al_list(int64_t{1}, al_list(hd, xa_append_fast(al_reverse(nd), td))), kstk)
      );
    }
  }
}

/// Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback).
// local
[[nodiscard]] AlVal xa_umac_fw_match_cl(auto cl, auto done, auto rest, auto isrecv, auto lex, auto ctx, auto st, auto kstk) {
  if (al_is_null(al_is_pair(cl)) || (xa_umac_fw_len(cl, int64_t{0}) < int64_t{2})) {
    return xa_umac_fw_co(cl, ctx, st, al_cons(al_list(int64_t{16}, done, rest, isrecv, lex), kstk));
  } else {
    const auto pat = al_head(cl);
    const auto crem = al_tail(cl);
    if (al_truthy(isrecv) &&
      al_is_pair(pat) &&
      al_is_sym(al_head(pat)) &&
      al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
      al_is_pair(al_tail(pat))) {
      return xa_umac_fw_ev(
        al_nth(int64_t{1}, pat),
        lex,
        int64_t{0},
        ctx,
        st,
        al_cons(al_list(int64_t{10}, done, rest, al_head(pat), crem, isrecv, lex), kstk)
      );
    } else {
      const auto nlex = xa_umac_fw_pat_lex(pat, lex);
      if (al_is_null(nlex)) {
        return nullptr;
      } else if (al_is_sym(al_head(crem)) &&
        al_equal(al_string_downcase(al_str(al_head(crem))), ":when") &&
        al_is_pair(al_tail(crem)) &&
        al_is_pair(al_tail(al_tail(crem)))) {
        return xa_umac_fw_ev(
          al_nth(int64_t{1}, crem),
          nlex,
          int64_t{0},
          ctx,
          st,
          al_cons(al_list(
            int64_t{8},
            done,
            rest,
            pat,
            al_head(crem),
            al_tail(al_tail(crem)),
            isrecv,
            lex,
            nlex
          ), kstk)
        );
      } else {
        return xa_umac_fw_ev_list(
          crem,
          nlex,
          ctx,
          st,
          al_cons(al_list(int64_t{9}, done, rest, pat, nullptr, isrecv, lex), kstk)
        );
      }
    }
  }
}

/// Expand one `->>` step in the compiled host walker.
// local
[[nodiscard]] AlVal xa_umac_fw_tstep(auto tstep, auto done, auto rest, auto lex, auto ctx, auto st, auto kstk) {
  if (al_is_pair(tstep) && (xa_umac_fw_len(tstep, int64_t{0}) >= int64_t{1})) {
    if (al_is_sym(al_head(tstep))) {
      return xa_umac_fw_ev_list(
        al_tail(tstep),
        lex,
        ctx,
        st,
        al_cons(al_list(int64_t{12}, done, rest, al_head(tstep), true, lex), kstk)
      );
    } else {
      return xa_umac_fw_ev_list(
        tstep,
        lex,
        ctx,
        st,
        al_cons(al_list(int64_t{12}, done, rest, nullptr, nullptr, lex), kstk)
      );
    }
  } else {
    return xa_umac_fw_co(
      tstep,
      ctx,
      st,
      al_cons(al_list(int64_t{12}, done, rest, nullptr, nullptr, lex), kstk)
    );
  }
}

/// Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`.
// local
[[nodiscard]] AlVal xa_umac_fw_ev(auto expr, auto lex, auto step, auto ctx, auto st, auto kstk) {
  if (al_is_null(al_is_pair(expr))) {
    return xa_umac_fw_co(expr, ctx, st, kstk);
  } else if ((step == int64_t{0}) &&
    al_is_null(xa_umac_mentions_fast_spine(expr, nullptr, al_at_c<6>(ctx)))) {
    return xa_umac_fw_co(expr, ctx, st, kstk);
  } else if (xa_umac_fw_len(expr, int64_t{0}) < int64_t{0}) {
    if (al_is_sym(al_head(expr)) &&
      al_truthy(xa_sb_has_p(al_string_downcase(al_str(al_head(expr))), al_at_c<1>(ctx))) &&
      (!(al_has(lex, al_string_downcase(al_str(al_head(expr))))))) {
      return nullptr;
    } else {
      return xa_umac_fw_co(expr, ctx, st, kstk);
    }
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_umac_fw_ev_list(expr, lex, ctx, st, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_umac_fw_co(expr, ctx, st, kstk);
      } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
        return xa_umac_fw_qq_ev(
          al_head(args),
          int64_t{0},
          lex,
          ctx,
          st,
          al_cons(al_list(int64_t{15}, hd), kstk)
        );
      } else if (al_truthy(xa_sb_has_p(hn, al_at_c<1>(ctx))) && (!(al_has(lex, hn)))) {
        if (step >= int64_t{256}) {
          return nullptr;
        } else {
          const auto r = xa_umac_fw_invoke(hn, args, lex, ctx, st);
          if (al_is_null(r)) {
            return nullptr;
          } else {
            return xa_umac_fw_ev(al_head(r), lex, al_fx_add(step, int64_t{1}), ctx, al_tail(r), kstk);
          }
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
        if (al_is_pair(args)) {
          if (al_is_null(al_head(args)) || al_is_null(al_is_pair(al_head(args)))) {
            return xa_umac_fw_ev_list(
              al_tail(args),
              lex,
              ctx,
              st,
              al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk)
            );
          } else {
            return xa_umac_fw_let_step(
              hd,
              nullptr,
              al_head(args),
              al_tail(args),
              lex,
              al_equal(hn, "let*"),
              lex,
              ctx,
              st,
              kstk
            );
          }
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          return xa_umac_fw_ev(
            al_nth(int64_t{1}, args),
            lex,
            int64_t{0},
            ctx,
            st,
            al_cons(al_list(
              int64_t{3},
              hd,
              al_head(args),
              al_tail(al_tail(args)),
              xa_umac_fw_bind_ps(al_head(args), lex)
            ), kstk)
          );
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_pair(args)) {
          const auto aft = al_tail(args);
          const auto blex = xa_umac_fw_bind_ps(al_head(args), lex);
          if (al_is_pair(aft) &&
            al_is_sym(al_head(aft)) &&
            al_equal(al_str(al_head(aft)), "->") &&
            al_is_pair(al_tail(aft))) {
            return xa_umac_fw_ev_list(
              al_tail(al_tail(aft)),
              blex,
              ctx,
              st,
              al_cons(al_list(int64_t{1}, al_list(hd, al_head(args), al_head(aft), al_nth(int64_t{1}, aft))), kstk)
            );
          } else {
            return xa_umac_fw_ev_list(
              aft,
              blex,
              ctx,
              st,
              al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk)
            );
          }
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "cond")) {
        if (al_is_null(args)) {
          return xa_umac_fw_co(al_list(hd), ctx, st, kstk);
        } else {
          const auto cl = al_head(args);
          if (al_is_pair(cl) && (xa_umac_fw_len(cl, int64_t{0}) >= int64_t{1})) {
            return xa_umac_fw_ev_list(
              cl,
              lex,
              ctx,
              st,
              al_cons(al_list(int64_t{5}, nullptr, al_tail(args), lex), al_cons(al_list(int64_t{1}, al_list(hd)), kstk))
            );
          } else {
            return xa_umac_fw_co(expr, ctx, st, kstk);
          }
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(args)) {
          return xa_umac_fw_ev(
            al_head(args),
            lex,
            int64_t{0},
            ctx,
            st,
            al_cons(al_list(int64_t{4}, hd, al_tail(args), lex), kstk)
          );
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "match")) {
        if (al_is_pair(args)) {
          return xa_umac_fw_ev(
            al_head(args),
            lex,
            int64_t{0},
            ctx,
            st,
            al_cons(al_list(int64_t{7}, hd, al_tail(args), lex), kstk)
          );
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "recv-match")) {
        if (al_is_null(args)) {
          return xa_umac_fw_co(al_list(hd), ctx, st, kstk);
        } else {
          return xa_umac_fw_match_cl(
            al_head(args),
            nullptr,
            al_tail(args),
            true,
            lex,
            ctx,
            st,
            al_cons(al_list(int64_t{1}, al_list(hd)), kstk)
          );
        }
      } else if (al_equal(hn, "->>")) {
        if (al_is_pair(args)) {
          return xa_umac_fw_ev(
            al_head(args),
            lex,
            int64_t{0},
            ctx,
            st,
            al_cons(al_list(int64_t{11}, hd, al_tail(args), lex), kstk)
          );
        } else {
          return xa_umac_fw_co(expr, ctx, st, kstk);
        }
      } else if (al_is_pair(args) &&
        al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
        return nullptr;
      } else {
        return xa_umac_fw_ev_list(args, lex, ctx, st, al_cons(al_list(int64_t{1}, al_list(hd)), kstk));
      }
    }
  }
}

/// Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback.
// local
[[nodiscard]] AlVal xa_umac_fw_co(auto val, auto ctx, auto st, auto kstk) {
  if (al_is_null(kstk)) {
    return al_cons(val, st);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (k == int64_t{0}) {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        return xa_umac_fw_ev(
          al_head(td),
          al_nth(int64_t{3}, fr),
          int64_t{0},
          ctx,
          st,
          al_cons(al_list(int64_t{0}, nd, al_tail(td), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (k == int64_t{1}) {
      return xa_umac_fw_co(xa_append_fast(al_nth(int64_t{1}, fr), val), ctx, st, rem);
    } else if (k == int64_t{2}) {
      return xa_umac_fw_let_step(
        al_nth(int64_t{1}, fr),
        al_cons(al_list(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr)),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_nth(int64_t{8}, fr),
        ctx,
        st,
        rem
      );
    } else if (k == int64_t{3}) {
      return xa_umac_fw_ev_list(
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        ctx,
        st,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem)
      );
    } else if (k == int64_t{4}) {
      const auto cls = al_nth(int64_t{2}, fr);
      if (al_is_null(cls)) {
        return xa_umac_fw_co(al_list(al_nth(int64_t{1}, fr), val), ctx, st, rem);
      } else {
        const auto cl = al_head(cls);
        if (al_is_pair(cl) && (xa_umac_fw_len(cl, int64_t{0}) >= int64_t{1})) {
          return xa_umac_fw_ev_list(
            al_tail(cl),
            al_nth(int64_t{3}, fr),
            ctx,
            st,
            al_cons(al_list(int64_t{6}, nullptr, al_tail(cls), al_head(cl), al_nth(int64_t{3}, fr)), al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem))
          );
        } else {
          return xa_umac_fw_co(xa_append_fast(al_list(al_nth(int64_t{1}, fr), val), cls), ctx, st, rem);
        }
      }
    } else if (k == int64_t{5}) {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        const auto cl = al_head(td);
        if (al_is_pair(cl) && (xa_umac_fw_len(cl, int64_t{0}) >= int64_t{1})) {
          return xa_umac_fw_ev_list(
            cl,
            al_nth(int64_t{3}, fr),
            ctx,
            st,
            al_cons(al_list(int64_t{5}, nd, al_tail(td), al_nth(int64_t{3}, fr)), rem)
          );
        } else {
          return xa_umac_fw_co(xa_append_fast(al_reverse(nd), td), ctx, st, rem);
        }
      }
    } else if (k == int64_t{6}) {
      const auto nd = al_cons(al_cons(al_nth(int64_t{3}, fr), val), al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        const auto cl = al_head(td);
        if (al_is_pair(cl) && (xa_umac_fw_len(cl, int64_t{0}) >= int64_t{1})) {
          return xa_umac_fw_ev_list(
            al_tail(cl),
            al_nth(int64_t{4}, fr),
            ctx,
            st,
            al_cons(al_list(int64_t{6}, nd, al_tail(td), al_head(cl), al_nth(int64_t{4}, fr)), rem)
          );
        } else {
          return xa_umac_fw_co(xa_append_fast(al_reverse(nd), td), ctx, st, rem);
        }
      }
    } else if (k == int64_t{7}) {
      const auto cls = al_nth(int64_t{2}, fr);
      if (al_is_null(cls)) {
        return xa_umac_fw_co(al_list(al_nth(int64_t{1}, fr), val), ctx, st, rem);
      } else {
        return xa_umac_fw_match_cl(
          al_head(cls),
          nullptr,
          al_tail(cls),
          nullptr,
          al_nth(int64_t{3}, fr),
          ctx,
          st,
          al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
        );
      }
    } else if (k == int64_t{8}) {
      return xa_umac_fw_ev_list(
        al_nth(int64_t{5}, fr),
        al_nth(int64_t{8}, fr),
        ctx,
        st,
        al_cons(al_list(
          int64_t{9},
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_list(al_nth(int64_t{4}, fr), val),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr)
        ), rem)
      );
    } else if (k == int64_t{9}) {
      const auto cl = al_cons(al_nth(int64_t{3}, fr), xa_append_fast(al_nth(int64_t{4}, fr), val));
      const auto nd = al_cons(cl, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        return xa_umac_fw_match_cl(
          al_head(td),
          nd,
          al_tail(td),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          ctx,
          st,
          rem
        );
      }
    } else if (k == int64_t{10}) {
      return xa_umac_fw_ev_list(
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{6}, fr),
        ctx,
        st,
        al_cons(al_list(
          int64_t{9},
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_list(al_nth(int64_t{3}, fr), val),
          nullptr,
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr)
        ), rem)
      );
    } else if (k == int64_t{11}) {
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_list(al_nth(int64_t{1}, fr), val), ctx, st, rem);
      } else {
        return xa_umac_fw_tstep(
          al_head(td),
          nullptr,
          al_tail(td),
          al_nth(int64_t{3}, fr),
          ctx,
          st,
          al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
        );
      }
    } else if (k == int64_t{12}) {
      const auto st0 = al_if(al_truthy(al_nth(int64_t{4}, fr)), [&]() { return al_cons(al_nth(int64_t{3}, fr), val); }, [&]() { return val; });
      const auto nd = al_cons(st0, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        return xa_umac_fw_tstep(al_head(td), nd, al_tail(td), al_nth(int64_t{5}, fr), ctx, st, rem);
      }
    } else if (k == int64_t{13}) {
      return xa_umac_fw_qq_ev(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        ctx,
        st,
        al_cons(al_list(int64_t{14}, val), rem)
      );
    } else if (k == int64_t{14}) {
      return xa_umac_fw_co(al_cons(al_nth(int64_t{1}, fr), val), ctx, st, rem);
    } else if (k == int64_t{15}) {
      return xa_umac_fw_co(al_list(al_nth(int64_t{1}, fr), val), ctx, st, rem);
    } else if (k == int64_t{17}) {
      const auto xs = al_nth(int64_t{1}, fr);
      if (al_is_null(al_is_pair(xs))) {
        return xa_umac_fw_co(al_cons(val, xs), ctx, st, rem);
      } else {
        return xa_umac_fw_qq_ev(
          al_head(xs),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          ctx,
          st,
          al_cons(al_list(int64_t{17}, al_tail(xs), al_nth(int64_t{2}, fr), al_nth(int64_t{3}, fr)), al_cons(al_list(int64_t{14}, val), rem))
        );
      }
    } else {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_umac_fw_co(al_reverse(nd), ctx, st, rem);
      } else {
        return xa_umac_fw_match_cl(
          al_head(td),
          nd,
          al_tail(td),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          ctx,
          st,
          rem
        );
      }
    }
  }
}

/// Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`).
// local
[[nodiscard]] AlVal xa_umac_fw_def_ctx(auto own, auto hdr) {
  if (!al_is_null(own)) {
    return own;
  } else {
    const auto s = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
    if (al_is_null(s) || al_is_null(al_is_sym(s))) {
      return nullptr;
    } else {
      const auto nm = al_string_downcase(al_str(s));
      const auto i = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
      if ((i <= int64_t{0}) ||
        (al_string_find(al_cat(nm, "/"), "/", al_fx_add(i, int64_t{1})) == al_fx_add(i, int64_t{1})) ||
        (al_string_find(nm, "__xam_", int64_t{0}) == int64_t{0}) ||
        (al_string_find(nm, "__xa_mh_", al_fx_add(i, int64_t{1})) == al_fx_add(i, int64_t{1}))) {
        return nullptr;
      } else {
        return al_sub(nm, int64_t{0}, i);
      }
    }
  }
}

/// Build initial lexical map carrying optional module owner under integer key `0`.
// local
[[nodiscard]] AlVal xa_umac_fw_ctx(auto m) {
  if (al_is_null(m)) {
    return AlMap{};
  } else {
    return al_put(AlMap{}, int64_t{0}, m);
  }
}

/// Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`.
// local
[[nodiscard]] AlVal xa_umac_fw_exp_ps(auto ps, auto lex, auto ctx, auto st, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && (xa_umac_fw_len(p, int64_t{0}) == int64_t{3})) {
      const auto r = xa_umac_fw_ev(al_nth(int64_t{2}, p), lex, int64_t{0}, ctx, st, nullptr);
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_umac_fw_exp_ps(
          al_tail(ps),
          lex,
          ctx,
          al_tail(r),
          al_cons(al_list(al_head(p), al_nth(int64_t{1}, p), al_head(r)), acc)
        );
      }
    } else {
      return xa_umac_fw_exp_ps(al_tail(ps), lex, ctx, st, al_cons(p, acc));
    }
  }
}

/// Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`.
// local
[[nodiscard]] AlVal xa_umac_fw_has_res_l(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_equal(al_string_downcase(al_str(x)), "result")) {
        return true;
      } else {
        return xa_umac_fw_has_res_l(rem);
      }
    } else if (al_is_pair(x)) {
      const auto hd = al_head(x);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") ||
          al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit"))) {
        return xa_umac_fw_has_res_l(rem);
      } else {
        return xa_umac_fw_has_res_l(al_cons(al_head(x), al_cons(al_tail(x), rem)));
      }
    } else {
      return xa_umac_fw_has_res_l(rem);
    }
  }
}

/// Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement.
// local
[[nodiscard]] AlVal xa_umac_fw_ret_ref_p(auto rt) {
  if (al_is_pair(rt) &&
    (xa_umac_fw_len(rt, int64_t{0}) == int64_t{2}) &&
    al_is_pair(al_nth(int64_t{1}, rt))) {
    const auto t0 = al_head(rt);
    const auto p0 = al_nth(int64_t{1}, rt);
    if (al_is_sym(t0) && (!al_is_null(t0))) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_truthy(xa_str_in(ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record"))) {
        return nullptr;
      } else if (al_truthy(xa_str_in(ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future"))) {
        return al_or(
          xa_umac_fw_has_res_l(al_list(p0)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(p0),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(p0)),
                  [&]() -> AlVal {
                    return xa_str_in(
                      al_string_downcase(al_str(al_head(p0))),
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
                      "f64<=",
                      "f64>=",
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
        );
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else {
    return nullptr;
  }
}

/// Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`.
// local
[[nodiscard]] AlVal xa_umac_fw_exp_rest(auto rest, auto lex, auto ctx, auto st) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    const auto rt = al_nth(int64_t{1}, rest);
    const auto aft = al_tail(al_tail(rest));
    const auto rt2 = [&]() -> AlVal {
      if (al_truthy(xa_umac_fw_ret_ref_p(rt))) {
        const auto r0 = xa_umac_fw_ev(
          al_nth(int64_t{1}, rt),
          al_put(lex, "result", true),
          int64_t{0},
          ctx,
          st,
          nullptr
        );
        if (al_is_null(r0)) {
          return nullptr;
        } else {
          return al_cons(al_list(al_head(rt), al_head(r0)), al_tail(r0));
        }
      } else {
        return al_cons(rt, st);
      }
    }();
    if (al_is_null(rt2)) {
      return nullptr;
    } else if (al_is_pair(aft) && al_truthy(xa_umac_cap_spec_p(al_head(aft))) && al_is_pair(al_tail(aft))) {
      const auto r1 = xa_umac_fw_ev_list(al_tail(aft), lex, ctx, al_tail(rt2), nullptr);
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        return al_cons(al_cons(al_head(rest), al_cons(al_head(rt2), al_cons(al_head(aft), al_head(r1)))), al_tail(r1));
      }
    } else {
      const auto r1 = xa_umac_fw_ev_list(aft, lex, ctx, al_tail(rt2), nullptr);
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        return al_cons(al_cons(al_head(rest), al_cons(al_head(rt2), al_head(r1))), al_tail(r1));
      }
    }
  } else if (al_is_pair(rest) &&
    al_truthy(xa_umac_cap_spec_p(al_head(rest))) &&
    al_is_pair(al_tail(rest))) {
    const auto r1 = xa_umac_fw_ev_list(al_tail(rest), lex, ctx, st, nullptr);
    if (al_is_null(r1)) {
      return nullptr;
    } else {
      return al_cons(al_cons(al_head(rest), al_head(r1)), al_tail(r1));
    }
  } else {
    return xa_umac_fw_ev_list(rest, lex, ctx, st, nullptr);
  }
}

/// Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`.
// local
[[nodiscard]] AlVal xa_umac_fw_top_mac(auto f, auto step, auto lex, auto ctx, auto st) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_truthy(xa_sb_has_p(al_string_downcase(al_str(al_head(f))), al_at_c<1>(ctx)))) {
    if ((xa_umac_fw_len(f, int64_t{0}) < int64_t{0}) || (step >= int64_t{256})) {
      return nullptr;
    } else {
      const auto r = xa_umac_fw_invoke(al_string_downcase(al_str(al_head(f))), al_tail(f), lex, ctx, st);
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_umac_fw_top_mac(al_head(r), al_fx_add(step, int64_t{1}), lex, ctx, al_tail(r));
      }
    }
  } else {
    return al_cons(f, st);
  }
}

/// Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`.
// local
[[nodiscard]] AlVal xa_umac_fw_wrap_mtop(auto own, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_umac_fw_wrap_mtop(
      own,
      al_tail(xs),
      al_cons(al_list(al_sym("__xa_mod_top"), own, al_head(xs)), acc)
    );
  }
}

/// Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
/// returns `(cons forms st)` or `nil` on fallback.
// local
[[nodiscard]] AlVal xa_umac_fw_tl(auto todo, auto acc, auto own, auto ctx, auto st, auto tk) {
  if (al_is_null(todo)) {
    const auto done = al_reverse(acc);
    if (al_is_null(tk)) {
      return al_cons(done, st);
    } else {
      const auto fr = al_head(tk);
      const auto rtk = al_tail(tk);
      if (al_head(fr) == int64_t{0}) {
        return xa_umac_fw_tl(
          al_nth(int64_t{1}, fr),
          al_cons(al_cons(al_nth(int64_t{2}, fr), al_cons(al_nth(int64_t{3}, fr), done)), al_nth(int64_t{4}, fr)),
          al_nth(int64_t{5}, fr),
          ctx,
          st,
          rtk
        );
      } else {
        return xa_umac_fw_tl(
          al_nth(int64_t{1}, fr),
          xa_umac_fw_wrap_mtop(al_nth(int64_t{2}, fr), done, al_nth(int64_t{3}, fr)),
          al_nth(int64_t{4}, fr),
          ctx,
          st,
          rtk
        );
      }
    }
  } else {
    const auto f = al_head(todo);
    const auto rem = al_tail(todo);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") ||
        al_equal(hn, "import") ||
        al_equal(hn, "defmacro") ||
        al_equal(hn, "law") ||
        al_equal(hn, "bidi-law") ||
        al_equal(hn, "verify-theorem")) {
        return nullptr;
      } else if (al_truthy(xa_sb_has_p(hn, al_at_c<1>(ctx)))) {
        const auto r = xa_umac_fw_top_mac(f, int64_t{0}, xa_umac_fw_ctx(own), ctx, st);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          const auto ef = al_head(r);
          const auto st1 = al_tail(r);
          if (al_is_pair(ef) &&
            al_is_sym(al_head(ef)) &&
            al_equal(al_string_downcase(al_str(al_head(ef))), "progn") &&
            (xa_umac_fw_len(ef, int64_t{0}) >= int64_t{1})) {
            return xa_umac_fw_tl(xa_append_fast(al_tail(ef), rem), acc, own, ctx, st1, tk);
          } else {
            return xa_umac_fw_tl(al_cons(ef, rem), acc, own, ctx, st1, tk);
          }
        }
      } else if (al_equal(hn, "progn") && (xa_umac_fw_len(f, int64_t{0}) >= int64_t{1})) {
        return xa_umac_fw_tl(xa_append_fast(al_tail(f), rem), acc, own, ctx, st, tk);
      } else if (al_truthy(xa_str_in(
        hn,
        "struct",
        "defstruct",
        "data",
        "type",
        "trait",
        "export",
        "extern-c",
        "export-c",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_mod_priv_meta"
      ))) {
        return xa_umac_fw_tl(rem, al_cons(f, acc), own, ctx, st, tk);
      } else if (al_is_null(xa_umac_mentions_fast_spine(f, nullptr, al_at_c<6>(ctx)))) {
        return xa_umac_fw_tl(rem, al_cons(f, acc), own, ctx, st, tk);
      } else if (al_equal(hn, "impl") && (xa_umac_fw_len(f, int64_t{0}) >= int64_t{2})) {
        return xa_umac_fw_tl(
          al_tail(al_tail(f)),
          nullptr,
          own,
          ctx,
          st,
          al_cons(al_list(int64_t{0}, rem, al_head(f), al_nth(int64_t{1}, f), acc, own), tk)
        );
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xa_umac_fw_len(f, int64_t{0}) >= int64_t{4})) {
        const auto ps = al_nth(int64_t{2}, f);
        const auto lex = xa_umac_fw_bind_ps(ps, xa_umac_fw_ctx(xa_umac_fw_def_ctx(own, al_nth(int64_t{1}, f))));
        const auto pr = xa_umac_fw_exp_ps(ps, lex, ctx, st, nullptr);
        if (al_is_null(pr)) {
          return nullptr;
        } else {
          const auto rr = xa_umac_fw_exp_rest(al_tail(al_tail(al_tail(f))), lex, ctx, al_tail(pr));
          if (al_is_null(rr)) {
            return nullptr;
          } else {
            return xa_umac_fw_tl(
              rem,
              al_cons(al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(al_head(pr), al_head(rr)))), acc),
              own,
              ctx,
              al_tail(rr),
              tk
            );
          }
        }
      } else if (al_equal(hn, "__xa_mod_top") && (xa_umac_fw_len(f, int64_t{0}) == int64_t{3})) {
        return xa_umac_fw_tl(
          al_list(al_nth(int64_t{2}, f)),
          nullptr,
          al_nth(int64_t{1}, f),
          ctx,
          st,
          al_cons(al_list(int64_t{1}, rem, al_nth(int64_t{1}, f), acc, own), tk)
        );
      } else {
        const auto r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), int64_t{0}, ctx, st, nullptr);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return xa_umac_fw_tl(rem, al_cons(al_head(r), acc), own, ctx, al_tail(r), tk);
        }
      }
    } else if (al_is_null(xa_umac_mentions_fast_spine(f, nullptr, al_at_c<6>(ctx)))) {
      return xa_umac_fw_tl(rem, al_cons(f, acc), own, ctx, st, tk);
    } else {
      const auto r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), int64_t{0}, ctx, st, nullptr);
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_umac_fw_tl(rem, al_cons(al_head(r), acc), own, ctx, al_tail(r), tk);
      }
    }
  }
}

/// Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`.
// local
[[nodiscard]] AlVal xa_umac_fw_work_loop(auto work, auto amap, auto ctx, auto st) {
  if (al_is_null(work)) {
    return al_list(amap, al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st), al_at_c<3>(st));
  } else {
    const auto p = al_head(work);
    const auto r = xa_umac_fw_tl(al_list(al_tail(p)), nullptr, nullptr, ctx, st, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_umac_fw_work_loop(
        al_tail(work),
        xa_avl_put(al_str(al_head(p)), al_head(r), amap),
        ctx,
        al_tail(r)
      );
    }
  }
}

/// Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
/// `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
// local
[[nodiscard]] AlVal xa_umac_fast_exec_wave(auto ready, auto helpers, auto work, auto forms, auto start_id, auto privmap, auto mmod_al, auto ral, auto rset, auto rmeta, auto defids_map, auto prev_gm, auto left) {
  if (left <= int64_t{0}) {
    return nullptr;
  } else {
    const auto fenv = xa_fev_build_env(ready, helpers, forms);
    if (al_is_null(fenv)) {
      return nullptr;
    } else {
      const auto wcap = al_if((left < int64_t{20000000}), [&]() { return left; }, [&]() { return int64_t{20000000}; });
      const auto ctx = std::vector<AlVal>{
        fenv,
        rset,
        xa_umac_fw_priv_map(privmap),
        xa_umac_fw_al_map(mmod_al, AlMap{}),
        defids_map,
        xa_umac_fw_rmap(ral, AlMap{}),
        rmeta,
      };
      const auto gm0 = [&]() -> AlVal {
        if (!al_is_null(prev_gm)) {
          return prev_gm;
        } else {
          return xa_umac_fw_ids_put(
            xa_umac_mg_uniq_loop(al_list(forms), nullptr, nullptr),
            xa_umac_fw_mgc(work, nullptr, AlMap{})
          );
        }
      }();
      const auto st0 = std::vector<AlVal>{start_id, int64_t{0}, gm0, wcap, int64_t{33554432}};
      const auto res = xa_umac_fw_work_loop(work, nullptr, ctx, st0);
      if (al_is_null(res)) {
        return nullptr;
      } else {
        const auto used = (wcap - al_nth(int64_t{4}, res));
        const auto rem_left = al_if((left > used), [&]() { return (left - used); }, [&]() { return int64_t{0}; });
        return al_list(
          al_nth(int64_t{0}, res),
          al_nth(int64_t{1}, res),
          al_nth(int64_t{2}, res),
          al_nth(int64_t{3}, res),
          rem_left
        );
      }
    }
  }
}

/// Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
/// cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
// local
[[nodiscard]] AlVal xa_umac_build_bundle(auto ready, auto helpers, auto privmap, auto hasauth, auto authcounts, auto pre_mset, auto ral) {
  const auto cr_macs = xa_umac_compile_ready(
    ready,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    privmap,
    hasauth,
    authcounts,
    pre_mset,
    nullptr,
    ral
  );
  const auto mac_fns = al_head(cr_macs);
  const auto walker = xa_std_parse_lisp(xa_umac_walker_src());
  return xa_append_fast(helpers, xa_append_fast(mac_fns, walker));
}

/// Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
/// runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
/// or `(nil . err-msg)`.
// local
[[nodiscard]] AlVal xa_umac_plan_pass_lazy(auto forms, auto allow_pre, auto ifm) {
  [[maybe_unused]] const auto _tmc = al_if(al_truthy(allow_pre), [&]() { return true; }, [&]() { return xa_tr_chk_macro_collide(forms, ifm); });
  const auto col = xa_umac_collect_macros(forms, nullptr, nullptr);
  const auto all_mset = al_head(col);
  const auto macs = al_tail(col);
  const auto hm = xa_umac_index_helpers_in(forms, nullptr, nullptr, allow_pre);
  const auto sp = xa_umac_split_ready(
    macs,
    all_mset,
    al_head(hm),
    al_tail(hm),
    nullptr,
    nullptr,
    al_cons(nullptr, nullptr),
    nullptr
  );
  const auto ready = al_nth(int64_t{0}, sp);
  const auto helpers = al_nth(int64_t{2}, sp);
  if (al_is_null(ready)) {
    return al_cons(nullptr, "Macro dependency cycle: no defmacro can compile without expanding another active defmacro");
  } else {
    [[maybe_unused]] const auto _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre);
    [[maybe_unused]] const auto _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre);
    const auto pm_info = xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr);
    const auto privmap = al_nth(int64_t{1}, pm_info);
    const auto hasauth = al_nth(int64_t{2}, pm_info);
    const auto authcounts = al_if(al_truthy(hasauth), [&]() { return al_nth(int64_t{3}, pm_info); }, [&]() { return nullptr; });
    const auto pre_mset = al_if(al_truthy(allow_pre), [&]() { return xa_xao_before_sep_macs(forms, nullptr); }, [&]() { return nullptr; });
    const auto ral = xa_umac_mres_table(forms, ready, pre_mset);
    const auto rmeta0 = xa_umac_ready_meta(ready, hasauth, authcounts, pre_mset, nullptr, AlMap{});
    const auto mmod_al = al_nth(int64_t{0}, rmeta0);
    const auto defids_map = al_nth(int64_t{1}, rmeta0);
    const auto ac2 = al_nth(int64_t{2}, rmeta0);
    const auto forms2 = al_if(al_truthy(hasauth), [&]() { return xa_mod_update_privmeta(forms, ac2, nullptr); }, [&]() { return forms; });
    const auto rset = xa_umac_ready_set(ready, nullptr);
    const auto rmeta = xa_umac_build_rmeta(ready, rset, int64_t{0}, int64_t{0}, int64_t{0}, nullptr);
    const auto part = xa_umac_partition_fast(forms2, rmeta, int64_t{0}, nullptr, nullptr);
    return al_cons(true, al_list(
      ready,
      helpers,
      al_head(part),
      al_tail(part),
      rset,
      privmap,
      hasauth,
      authcounts,
      pre_mset,
      mmod_al,
      ral,
      defids_map,
      forms2,
      rmeta
    ));
  }
}

/// Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
/// macros, compile dispatchers+walker bundle, and partition forms into work batches.
[[nodiscard]] AlVal xa_umac_plan_pass_if(auto forms, auto allow_pre, auto ifm) {
  const auto pl = xa_umac_plan_pass_lazy(forms, allow_pre, ifm);
  if (al_is_null(al_head(pl))) {
    return pl;
  } else {
    const auto pi = al_tail(pl);
    const auto bundle = xa_umac_build_bundle(
      al_nth(int64_t{0}, pi),
      al_nth(int64_t{1}, pi),
      al_nth(int64_t{5}, pi),
      al_nth(int64_t{6}, pi),
      al_nth(int64_t{7}, pi),
      al_nth(int64_t{8}, pi),
      al_nth(int64_t{10}, pi)
    );
    return al_cons(true, al_list(
      bundle,
      al_nth(int64_t{2}, pi),
      al_nth(int64_t{3}, pi),
      al_nth(int64_t{4}, pi),
      al_nth(int64_t{1}, pi)
    ));
  }
}

/// Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed.
[[nodiscard]] AlVal xa_umac_plan_pass(auto forms) {
  return xa_umac_plan_pass_if(forms, nullptr, nullptr);
}

/// Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves.
// local
// effects: !jit
[[nodiscard]] AlVal xa_umac_run_pass_core_gm(auto forms, auto start_id, auto pass_num, auto allow_pre, auto hset, auto left, auto ifm, auto seen_unit, auto imp_unqual, auto prev_gm) {
  const auto uforms = al_if(al_truthy(allow_pre), [&]() { return xa_xao_after_sep(forms); }, [&]() { return forms; });
  const auto seen_unit2 = xa_tr_macro_names(uforms, seen_unit);
  [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_set(uforms, ifm, seen_unit2);
  [[maybe_unused]] const auto _tic = xa_tr_chk_unqual_imports(uforms, ifm, imp_unqual);
  [[maybe_unused]] const auto _tnc = xa_umac_chk_trait_names(uforms, imp_unqual);
  if (al_is_null(xa_umac_has_defmacro_p(forms))) {
    return al_cons(true, al_list(forms, hset, seen_unit2));
  } else if (pass_num >= int64_t{16}) {
    return al_cons(nullptr, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    [[maybe_unused]] const auto _pchk = al_if(al_equal(pass_num, int64_t{0}), [&]() { return xa_mod_chk_privs_pre(uforms); }, [&]() { return true; });
    const auto plan = xa_umac_plan_pass_lazy(forms, allow_pre, ifm);
    if (al_is_null(al_head(plan))) {
      return plan;
    } else {
      const auto pi = al_tail(plan);
      const auto ready = al_nth(int64_t{0}, pi);
      const auto helpers = al_nth(int64_t{1}, pi);
      const auto skel = al_nth(int64_t{2}, pi);
      const auto work = al_nth(int64_t{3}, pi);
      const auto rset = al_nth(int64_t{4}, pi);
      const auto hset2 = xa_umac_record_priv_helpers(helpers, hset);
      const auto fast = xa_umac_fast_exec_wave(
        ready,
        helpers,
        work,
        al_nth(int64_t{12}, pi),
        start_id,
        al_nth(int64_t{5}, pi),
        al_nth(int64_t{9}, pi),
        al_nth(int64_t{10}, pi),
        rset,
        al_nth(int64_t{13}, pi),
        al_nth(int64_t{11}, pi),
        prev_gm,
        left
      );
      if (!al_is_null(fast)) {
        const auto nforms = xa_umac_splice_skel(skel, al_nth(int64_t{0}, fast), nullptr);
        return xa_umac_run_pass_core_gm(
          nforms,
          al_nth(int64_t{1}, fast),
          (pass_num + int64_t{1}),
          allow_pre,
          hset2,
          al_nth(int64_t{4}, fast),
          ifm,
          seen_unit2,
          imp_unqual,
          al_nth(int64_t{3}, fast)
        );
      } else {
        const auto bundle = xa_umac_build_bundle(
          ready,
          helpers,
          al_nth(int64_t{5}, pi),
          al_nth(int64_t{6}, pi),
          al_nth(int64_t{7}, pi),
          al_nth(int64_t{8}, pi),
          al_nth(int64_t{10}, pi)
        );
        const auto smgs = xa_umac_mg_uniq_loop(al_list(forms), nullptr, nullptr);
        const auto bres = xa_umac_exec_batches(
          bundle,
          work,
          start_id,
          int64_t{0},
          nullptr,
          true,
          int64_t{512},
          left,
          rset,
          smgs
        );
        if (al_is_null(al_head(bres))) {
          return bres;
        } else {
          const auto bo = al_tail(bres);
          const auto nforms = xa_umac_splice_skel(skel, al_nth(int64_t{0}, bo), nullptr);
          return xa_umac_run_pass_core_gm(
            nforms,
            al_nth(int64_t{1}, bo),
            (pass_num + int64_t{1}),
            allow_pre,
            hset2,
            al_nth(int64_t{3}, bo),
            ifm,
            seen_unit2,
            imp_unqual,
            nullptr
          );
        }
      }
    }
  }
}

/// Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
/// and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
/// Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
// effects: !jit
[[nodiscard]] AlVal xa_umac_run_pass_core(auto forms, auto start_id, auto pass_num, auto allow_pre, auto hset, auto left, auto ifm, auto seen_unit, auto imp_unqual) {
  return xa_umac_run_pass_core_gm(
    forms,
    start_id,
    pass_num,
    allow_pre,
    hset,
    left,
    ifm,
    seen_unit,
    imp_unqual,
    nullptr
  );
}

/// Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
/// against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
// effects: !jit
[[nodiscard]] AlVal xa_umac_run_pass_if(auto forms, auto start_id, auto pass_num, auto allow_pre, auto hset, auto left, auto ifm) {
  const auto res = xa_umac_run_pass_core(
    forms,
    start_id,
    pass_num,
    allow_pre,
    hset,
    left,
    ifm,
    nullptr,
    nullptr
  );
  if (al_is_null(al_head(res))) {
    return res;
  } else {
    return al_cons(true, al_cons(al_nth(int64_t{0}, al_tail(res)), al_nth(int64_t{1}, al_tail(res))));
  }
}

/// Execute iterative macro-expansion waves with no sibling interface metadata.
// effects: !jit
[[nodiscard]] AlVal xa_umac_run_pass_h(auto forms, auto start_id, auto pass_num, auto allow_pre, auto hset, auto left) {
  return xa_umac_run_pass_if(forms, start_id, pass_num, allow_pre, hset, left, nullptr);
}

/// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
/// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
/// `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
/// unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
/// bypass caller ambient-shadow checks.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_umac_run_pass_try_mpm(auto forms, auto start_id, auto pass_num, auto hset, auto left, auto seen_all, auto imp_unqual, auto mpm_allowed) {
  const auto htry = al_try([=]() -> AlVal {
    const auto seen2 = xa_tr_macro_names(forms, seen_all);
    [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_set(forms, nullptr, seen2);
    [[maybe_unused]] const auto _tic = xa_tr_chk_unqual_imports(forms, nullptr, imp_unqual);
    [[maybe_unused]] const auto _tnc = xa_umac_chk_trait_names(forms, imp_unqual);
    const auto hasm = xa_umac_has_defmacro_p(forms);
    [[maybe_unused]] const auto _symc = al_if((al_truthy(hasm) && (pass_num > int64_t{0}) && (!al_is_null(mpm_allowed))), [&]() { return xa_mpm_chk_wave_syms_loop(al_list(forms), mpm_allowed); }, [&]() { return true; });
    return al_cons(hasm, seen2);
  });
  if (!(al_equal(al_at_c<0>(htry), al_sym("ok")))) {
    return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(htry)), [&]() { return al_at_c<1>(htry); }, [&]() { return al_format_sexp(al_at_c<1>(htry)); }));
  } else if (al_is_null(al_head(al_at_c<1>(htry)))) {
    return al_cons(true, al_cons(forms, hset));
  } else if (pass_num >= int64_t{16}) {
    return al_cons(nullptr, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const auto seen2 = al_tail(al_at_c<1>(htry));
    const auto ptry = al_try([=]() -> AlVal {
      [[maybe_unused]] const auto _pchk = al_if(al_equal(pass_num, int64_t{0}), [&]() { return xa_mod_chk_privs_pre(forms); }, [&]() { return true; });
      return xa_umac_plan_pass_lazy(forms, nullptr, nullptr);
    });
    if (!(al_equal(al_at_c<0>(ptry), al_sym("ok")))) {
      return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(ptry)), [&]() { return al_at_c<1>(ptry); }, [&]() { return al_format_sexp(al_at_c<1>(ptry)); }));
    } else {
      const auto plan = al_at_c<1>(ptry);
      if (al_is_null(al_head(plan))) {
        return plan;
      } else {
        const auto pi = al_tail(plan);
        const auto ready = al_nth(int64_t{0}, pi);
        const auto helpers = al_nth(int64_t{1}, pi);
        const auto skel = al_nth(int64_t{2}, pi);
        const auto work = al_nth(int64_t{3}, pi);
        const auto rset = al_nth(int64_t{4}, pi);
        const auto hset2 = xa_umac_record_priv_helpers(helpers, hset);
        const auto ftry = al_try([=]() -> AlVal {
          return xa_umac_fast_exec_wave(
            ready,
            helpers,
            work,
            al_nth(int64_t{12}, pi),
            start_id,
            al_nth(int64_t{5}, pi),
            al_nth(int64_t{9}, pi),
            al_nth(int64_t{10}, pi),
            rset,
            al_nth(int64_t{13}, pi),
            al_nth(int64_t{11}, pi),
            nullptr,
            left
          );
        });
        const auto fast = al_if(al_equal(al_at_c<0>(ftry), al_sym("ok")), [&]() { return al_at_c<1>(ftry); }, [&]() { return nullptr; });
        if (!al_is_null(fast)) {
          const auto stry = al_try([=]() -> AlVal {
            return xa_umac_splice_skel(skel, al_nth(int64_t{0}, fast), nullptr);
          });
          if (!(al_equal(al_at_c<0>(stry), al_sym("ok")))) {
            return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(stry)), [&]() { return al_at_c<1>(stry); }, [&]() { return al_format_sexp(al_at_c<1>(stry)); }));
          } else {
            return xa_umac_run_pass_try_mpm(
              al_at_c<1>(stry),
              al_nth(int64_t{1}, fast),
              (pass_num + int64_t{1}),
              hset2,
              al_nth(int64_t{4}, fast),
              seen2,
              imp_unqual,
              mpm_allowed
            );
          }
        } else {
          const auto btry = al_try([=]() -> AlVal {
            return xa_umac_build_bundle(
              ready,
              helpers,
              al_nth(int64_t{5}, pi),
              al_nth(int64_t{6}, pi),
              al_nth(int64_t{7}, pi),
              al_nth(int64_t{8}, pi),
              al_nth(int64_t{10}, pi)
            );
          });
          if (!(al_equal(al_at_c<0>(btry), al_sym("ok")))) {
            return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(btry)), [&]() { return al_at_c<1>(btry); }, [&]() { return al_format_sexp(al_at_c<1>(btry)); }));
          } else {
            const auto smgs = xa_umac_mg_uniq_loop(al_list(forms), nullptr, nullptr);
            const auto bres = xa_umac_exec_batches(
              al_at_c<1>(btry),
              work,
              start_id,
              int64_t{0},
              nullptr,
              true,
              int64_t{512},
              left,
              rset,
              smgs
            );
            if (al_is_null(al_head(bres))) {
              return bres;
            } else {
              const auto bo = al_tail(bres);
              const auto stry = al_try([=]() -> AlVal {
                return xa_umac_splice_skel(skel, al_nth(int64_t{0}, bo), nullptr);
              });
              if (!(al_equal(al_at_c<0>(stry), al_sym("ok")))) {
                return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(stry)), [&]() { return al_at_c<1>(stry); }, [&]() { return al_format_sexp(al_at_c<1>(stry)); }));
              } else {
                return xa_umac_run_pass_try_mpm(
                  al_at_c<1>(stry),
                  al_nth(int64_t{1}, bo),
                  (pass_num + int64_t{1}),
                  hset2,
                  al_nth(int64_t{3}, bo),
                  seen2,
                  imp_unqual,
                  mpm_allowed
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
/// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_umac_run_pass_try_core(auto forms, auto start_id, auto pass_num, auto hset, auto left, auto seen_all, auto imp_unqual) {
  return xa_umac_run_pass_try_mpm(
    forms,
    start_id,
    pass_num,
    hset,
    left,
    seen_all,
    imp_unqual,
    nullptr
  );
}

/// macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
/// from the expanded program so the run-time code is exactly the module's own definitions
[[nodiscard]] AlVal xa_mh_copy_form_p(auto f) {
  const auto fn = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
  return al_and(
    (!al_is_null(fn)),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          return (al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local"));
        }(),
        [&]() -> AlVal {
          return (al_string_find(al_string_downcase(al_str(fn)), "/__xa_mh_", int64_t{0}) >= int64_t{0});
        }
      );
    }
  );
}

/// Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list.
[[nodiscard]] AlVal xa_mh_strip_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_mh_copy_form_p(al_head(forms)))) {
    return xa_mh_strip_loop(al_tail(forms), acc);
  } else {
    return xa_mh_strip_loop(al_tail(forms), al_cons(al_head(forms), acc));
  }
}

/// Entry point removing module-internal macro-time helper copies after macro expansion finishes.
[[nodiscard]] AlVal xa_mh_strip(auto forms) {
  return xa_mh_strip_loop(forms, nullptr);
}

/// Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
/// modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
[[nodiscard]] AlVal xa_umac_out_privmap(auto hasm, auto forms) {
  if (al_truthy(hasm)) {
    return al_nth(int64_t{1}, xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr));
  } else {
    return nullptr;
  }
}

/// Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
/// (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
/// the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
/// byte.
[[nodiscard]] AlVal xa_mod_localize_gen_privs(auto forms, auto pm) {
  return xa_mod_localize_priv_defs(forms, pm, nullptr);
}

/// Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection.
// local
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_safe_body_pf(auto forms0, auto allow_stash, auto ifm, int64_t pf) {
  const auto pr = xa_umac_prep_opts_pf(forms0, allow_stash, ifm, pf);
  const auto hasm = al_nth(int64_t{0}, pr);
  const auto mforms = al_nth(int64_t{1}, pr);
  const auto start_id = al_nth(int64_t{2}, pr);
  const auto imp_unqual = al_nth(int64_t{3}, pr);
  const auto scope = al_nth(int64_t{4}, pr);
  const auto zero_mg = al_nth(int64_t{5}, pr);
  const auto res = xa_umac_run_pass_core_gm(
    mforms,
    start_id,
    int64_t{0},
    nullptr,
    nullptr,
    xa_umac_total_fuel(),
    ifm,
    nullptr,
    imp_unqual,
    al_if(al_truthy(zero_mg), [&]() { return AlMap{}; }, [&]() { return nullptr; })
  );
  if (al_is_null(al_head(res))) {
    return res;
  } else {
    const auto out0 = al_nth(int64_t{0}, al_tail(res));
    const auto hset = al_nth(int64_t{1}, al_tail(res));
    const auto out1 = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(xa_mh_strip(out0)); }, [&]() { return out0; });
    [[maybe_unused]] const auto _chk = xa_check_no_internal_ops_opts(out1, allow_stash);
    [[maybe_unused]] const auto _msc = xa_umac_chk_scope_traits(out1, scope);
    const auto out = xa_umac_prune_dead_helpers(out1, hset);
    return al_cons(true, al_cons(out, xa_umac_out_privmap(hasm, out0)));
  }
}

/// Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present.
// local
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_safe_body(auto forms0, auto allow_stash, auto ifm) {
  return xa_expand_user_macros_safe_body_pf(forms0, allow_stash, ifm, int64_t{-1});
}

/// Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
/// dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
/// `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_safe_opts(auto forms0, auto allow_stash, auto ifm) {
  if (al_is_null(xa_umac_scan_mf_top(forms0, nullptr, nullptr))) {
    return al_cons(true, al_cons(forms0, nullptr));
  } else {
    return xa_expand_user_macros_safe_body(forms0, allow_stash, ifm);
  }
}

/// Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
/// or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_user_macros_try(auto forms0) {
  const auto dtry = al_try([=]() -> AlVal {
    return xa_nt_desugar_forms(forms0);
  });
  if (!(al_equal(al_at_c<0>(dtry), al_sym("ok")))) {
    return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(dtry)), [&]() { return al_at_c<1>(dtry); }, [&]() { return al_format_sexp(al_at_c<1>(dtry)); }));
  } else {
    const auto r = xa_expand_user_macros_try_core(al_at_c<1>(dtry));
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      const auto etry = al_try([=]() -> AlVal {
        return xa_nt_desugar_forms(al_head(al_tail(r)));
      });
      if (al_equal(al_at_c<0>(etry), al_sym("ok"))) {
        return al_cons(true, al_cons(al_at_c<1>(etry), al_tail(al_tail(r))));
      } else {
        return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(etry)), [&]() { return al_at_c<1>(etry); }, [&]() { return al_format_sexp(al_at_c<1>(etry)); }));
      }
    }
  }
}

/// Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_user_macros_try_core(auto forms0) {
  const auto htry = al_try([=]() -> AlVal {
    return xa_umac_has_defmacro_p(forms0);
  });
  if (!(al_equal(al_at_c<0>(htry), al_sym("ok")))) {
    return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(htry)), [&]() { return al_at_c<1>(htry); }, [&]() { return al_format_sexp(al_at_c<1>(htry)); }));
  } else if (al_is_null(al_at_c<1>(htry))) {
    const auto xtry = al_try([=]() -> AlVal {
      return xa_umac_chk_no_xam_defs(forms0);
    });
    if (al_equal(al_at_c<0>(xtry), al_sym("ok"))) {
      return al_cons(true, al_cons(forms0, nullptr));
    } else {
      return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(xtry)), [&]() { return al_at_c<1>(xtry); }, [&]() { return al_format_sexp(al_at_c<1>(xtry)); }));
    }
  } else {
    const auto ptry = al_try([=]() -> AlVal {
      return xa_umac_prep(forms0);
    });
    if (!(al_equal(al_at_c<0>(ptry), al_sym("ok")))) {
      return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(ptry)), [&]() { return al_at_c<1>(ptry); }, [&]() { return al_format_sexp(al_at_c<1>(ptry)); }));
    } else {
      const auto pr = al_at_c<1>(ptry);
      const auto hasm = al_nth(int64_t{0}, pr);
      const auto mforms = al_nth(int64_t{1}, pr);
      const auto start_id = al_nth(int64_t{2}, pr);
      const auto imp_unqual = al_nth(int64_t{3}, pr);
      const auto scope = al_nth(int64_t{4}, pr);
      const auto res = xa_umac_run_pass_try_core(
        mforms,
        start_id,
        int64_t{0},
        nullptr,
        xa_umac_total_fuel(),
        nullptr,
        imp_unqual
      );
      if (al_is_null(al_head(res))) {
        return res;
      } else {
        const auto etry = al_try([=]() -> AlVal {
          const auto out0 = al_head(al_tail(res));
          const auto hset = al_tail(al_tail(res));
          const auto out1 = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(xa_mh_strip(out0)); }, [&]() { return out0; });
          [[maybe_unused]] const auto _chk = xa_check_no_internal_ops(out1);
          [[maybe_unused]] const auto _msc = xa_umac_chk_scope_traits(out1, scope);
          return al_cons(xa_umac_prune_dead_helpers(out1, hset), xa_umac_out_privmap(hasm, out0));
        });
        if (al_equal(al_at_c<0>(etry), al_sym("ok"))) {
          return al_cons(true, al_at_c<1>(etry));
        } else {
          return al_cons(nullptr, al_if(al_is_str(al_at_c<1>(etry)), [&]() { return al_at_c<1>(etry); }, [&]() { return al_format_sexp(al_at_c<1>(etry)); }));
        }
      }
    }
  }
}

/// Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops).
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_opts(auto forms0, auto allow_stash) {
  return xa_expand_user_macros_if(forms0, allow_stash, nullptr);
}

/// Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
/// returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_pm(auto forms0, auto allow_stash, auto ifm) {
  const auto pf0 = xa_umac_prescan_top(forms0, nullptr, int64_t{0});
  const auto nt_clean = ((pf0 & int64_t{20}) == int64_t{0});
  const auto forms1 = al_if(al_truthy(nt_clean), [&]() { return forms0; }, [&]() { return xa_nt_desugar_forms(forms0); });
  const auto pf = al_if(al_eq(forms1, forms0), [&]() { return pf0; }, [&]() { return int64_t{-1}; });
  const auto spm = nullptr;
  if (al_is_null(xa_umac_scan_mf_top(forms1, nullptr, nullptr))) {
    return al_cons(forms1, spm);
  } else {
    const auto r = xa_expand_user_macros_safe_body_pf(forms1, allow_stash, ifm, pf);
    if (al_truthy(al_head(r))) {
      return al_cons(xa_umac_nt_desugar_fast(al_head(al_tail(r))), al_if(al_is_null(al_tail(al_tail(r))), [&]() { return spm; }, [&]() { return al_tail(al_tail(r)); }));
    } else {
      throw std::runtime_error(al_str(al_cat("Macro expansion error: ", al_tail(r))));
    }
  }
}

/// Expand user macros after recognizing field type names supplied by sibling XIF metadata.
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros_if(auto forms0, auto allow_stash, auto ifm) {
  return al_head(xa_expand_user_macros_pm(forms0, allow_stash, ifm));
}

/// Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists).
// effects: !jit
[[nodiscard]] AlVal xa_expand_user_macros(auto forms0) {
  return xa_expand_user_macros_opts(forms0, nullptr);
}

/// Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules.
// effects: !jit
[[nodiscard]] AlVal xa_expand_program(auto forms0) {
  return xa_expand_program_if(forms0, nullptr);
}

/// Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix.
[[nodiscard]] AlVal xa_fmt_f64_has_dot_exp_p(auto s, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto cc = al_at(s, i);
    if (al_equal(cc, int64_t{46}) || al_equal(cc, int64_t{101}) || al_equal(cc, int64_t{69})) {
      return true;
    } else {
      return xa_fmt_f64_has_dot_exp_p(s, (i + int64_t{1}), n);
    }
  }
}

/// Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
/// `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
[[nodiscard]] AlVal xa_fmt_src_f64(auto x) {
  if (!(x == x)) {
    throw std::runtime_error(al_str("Cannot serialize f64 NaN as Alien source (no NaN reader literal)"));
  } else {
    const auto s = al_str(x);
    if (al_equal(s, "inf")) {
      return "1e999";
    } else if (al_equal(s, "-inf")) {
      return "-1e999";
    } else if (al_truthy(xa_fmt_f64_has_dot_exp_p(s, int64_t{0}, al_len(s)))) {
      return s;
    } else {
      return al_cat(s, ".0");
    }
  }
}

/// Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`.
[[nodiscard]] AlVal xa_fmt_src_is_veclit_p(auto v) {
  if (al_is_null(al_is_pair(v))) {
    return nullptr;
  } else {
    const auto hd = al_head(v);
    return al_and(
      al_is_sym(hd),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(hd), "__xa_vec_lit"),
          [&]() -> AlVal {
            return xa_std_proper_list_p(al_tail(v));
          }
        );
      }
    );
  }
}

/// Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking.
[[nodiscard]] AlVal xa_fmt_src_is_qq_form_p(auto v) {
  if (al_is_pair(v) &&
    al_is_sym(al_head(v)) &&
    al_is_pair(al_tail(v)) &&
    al_is_null(al_tail(al_tail(v)))) {
    const auto hn = al_string_downcase(al_str(al_head(v)));
    return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing") || al_equal(hn, "quasiquote"));
  } else {
    return nullptr;
  }
}

/// Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`).
[[nodiscard]] AlVal xa_fmt_src_vec_mode(auto mode) {
  if (al_equal(mode, int64_t{6}) || (mode >= int64_t{10})) {
    return mode;
  } else {
    return int64_t{4};
  }
}

/// Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`.
[[nodiscard]] AlVal xa_fmt_src_push_rev_modes(auto relems, auto idx, auto m0, auto m1, auto m2, auto stk) {
  if (al_is_null(relems)) {
    return stk;
  } else {
    const auto itm = al_head(relems);
    const auto nxt = al_tail(relems);
    const auto em = [&]() -> AlVal {
      if (al_equal(idx, int64_t{0})) {
        return m0;
      } else if (al_equal(idx, int64_t{1})) {
        return m1;
      } else {
        return m2;
      }
    }();
    const auto s1 = al_cons(al_cons(int64_t{1}, al_cons(em, itm)), stk);
    if (al_is_null(nxt)) {
      return s1;
    } else {
      const auto s2 = al_cons(al_cons(int64_t{0}, " "), s1);
      return xa_fmt_src_push_rev_modes(nxt, (idx - int64_t{1}), m0, m1, m2, s2);
    }
  }
}

/// Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist.
[[nodiscard]] AlVal xa_fmt_src_push_rev_elems(auto relems, auto mode, auto stk) {
  if (al_is_null(relems)) {
    return stk;
  } else {
    const auto itm = al_head(relems);
    const auto nxt = al_tail(relems);
    const auto s1 = al_cons(al_cons(int64_t{1}, al_cons(mode, itm)), stk);
    if (al_is_null(nxt)) {
      return s1;
    } else {
      const auto s2 = al_cons(al_cons(int64_t{0}, " "), s1);
      return xa_fmt_src_push_rev_elems(nxt, mode, s2);
    }
  }
}

/// Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`.
[[nodiscard]] AlVal xa_fmt_src_push_vec_elems(auto v, auto i, auto vmode, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    const auto s1 = al_cons(al_cons(int64_t{1}, al_cons(vmode, al_vec_ref(v, i))), stk);
    const auto s2 = al_if((i > int64_t{0}), [&]() { return al_cons(al_cons(int64_t{0}, " "), s1); }, [&]() { return s1; });
    return xa_fmt_src_push_vec_elems(v, (i - int64_t{1}), vmode, s2);
  }
}

/// Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist.
[[nodiscard]] AlVal xa_fmt_src_pair_tail(auto tail, auto mode, auto stk) {
  if (al_is_null(tail)) {
    return stk;
  } else {
    const auto s1 = al_cons(al_cons(int64_t{1}, al_cons(mode, tail)), stk);
    return al_cons(al_cons(int64_t{0}, " . "), s1);
  }
}

/// Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
/// `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
[[nodiscard]] AlVal xa_fmt_src_collect_list(auto cur, auto mode, auto acc, auto cnt) {
  if (al_is_null(al_is_pair(cur))) {
    return al_list(acc, cur, cnt);
  } else if (al_truthy(xa_fmt_src_is_veclit_p(cur))) {
    return al_list(acc, cur, cnt);
  } else if ((mode >= int64_t{10}) && (cnt > int64_t{0}) && al_truthy(xa_fmt_src_is_qq_form_p(cur))) {
    return al_list(acc, cur, cnt);
  } else {
    return xa_fmt_src_collect_list(
      al_tail(cur),
      mode,
      al_cons(al_head(cur), acc),
      (cnt + int64_t{1})
    );
  }
}

/// Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
/// code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
[[nodiscard]] AlVal xa_fmt_src_list_modes(auto mode, auto item) {
  const auto hd = al_head(item);
  const auto tl = al_tail(item);
  const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
  if (mode >= int64_t{10}) {
    if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      const auto nk = al_if(al_equal(mode, int64_t{10}), [&]() { return int64_t{1}; }, [&]() { return (mode - int64_t{1}); });
      return al_list(int64_t{1}, nk, nk);
    } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
      return al_list(int64_t{1}, (mode + int64_t{1}), (mode + int64_t{1}));
    } else {
      return al_list(mode, mode, mode);
    }
  } else if (al_equal(mode, int64_t{4})) {
    return al_list(int64_t{4}, int64_t{4}, int64_t{4});
  } else if (al_equal(mode, int64_t{6})) {
    return al_list(int64_t{6}, int64_t{6}, int64_t{6});
  } else if (al_equal(mode, int64_t{5})) {
    return al_list(int64_t{6}, int64_t{1}, int64_t{1});
  } else if (al_equal(hn, "quote")) {
    return al_list(int64_t{1}, int64_t{4}, int64_t{4});
  } else if (al_equal(hn, "quasiquote")) {
    return al_list(int64_t{1}, int64_t{10}, int64_t{10});
  } else if (al_equal(hn, "case")) {
    return al_list(int64_t{1}, int64_t{1}, int64_t{5});
  } else {
    return al_list(int64_t{1}, int64_t{1}, int64_t{1});
  }
}

/// Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list.
[[nodiscard]] AlVal xa_fmt_src_pair(auto item, auto mode, auto stk, auto out, auto lp, auto rp) {
  if (al_truthy(xa_fmt_src_is_veclit_p(item))) {
    const auto elems = al_tail(item);
    if (al_is_null(elems)) {
      return xa_fmt_src_loop(stk, al_cons("#()", out), lp, rp);
    } else {
      const auto s1 = al_cons(al_cons(int64_t{0}, rp), stk);
      const auto s2 = xa_fmt_src_push_rev_elems(al_reverse(elems), xa_fmt_src_vec_mode(mode), s1);
      return xa_fmt_src_loop(s2, al_cons(al_cat("#", lp), out), lp, rp);
    }
  } else if (al_truthy(xa_std_is_quote_form(item))) {
    const auto qval = al_nth(int64_t{1}, item);
    if (al_equal(mode, int64_t{1}) && al_is_f64(qval)) {
      return xa_fmt_src_loop(stk, al_cons(xa_fmt_src_f64(qval), out), lp, rp);
    } else {
      return xa_fmt_src_loop(
        al_cons(al_cons(int64_t{1}, al_cons(int64_t{4}, qval)), stk),
        al_cons("'", out),
        lp,
        rp
      );
    }
  } else {
    const auto col = xa_fmt_src_collect_list(item, mode, nullptr, int64_t{0});
    const auto relems = al_nth(int64_t{0}, col);
    const auto tail = al_nth(int64_t{1}, col);
    const auto cnt = al_nth(int64_t{2}, col);
    const auto ms = xa_fmt_src_list_modes(mode, item);
    const auto m0 = al_nth(int64_t{0}, ms);
    const auto m1 = al_nth(int64_t{1}, ms);
    const auto m2 = al_nth(int64_t{2}, ms);
    const auto s1 = al_cons(al_cons(int64_t{0}, rp), stk);
    const auto s2 = xa_fmt_src_pair_tail(tail, m2, s1);
    const auto s3 = xa_fmt_src_push_rev_modes(relems, (cnt - int64_t{1}), m0, m1, m2, s2);
    return xa_fmt_src_loop(s3, al_cons(lp, out), lp, rp);
  }
}

/// Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text.
[[nodiscard]] AlVal xa_fmt_src_loop(auto stk, auto out, auto lp, auto rp) {
  if (al_is_null(stk)) {
    return xa_std_join_rev(out);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    if (al_equal(tag, int64_t{0})) {
      return xa_fmt_src_loop(rem, al_cons(al_tail(top), out), lp, rp);
    } else {
      const auto payload = al_tail(top);
      const auto mode = al_head(payload);
      const auto item = al_tail(payload);
      if (al_is_null(item)) {
        return xa_fmt_src_loop(rem, al_cons("nil", out), lp, rp);
      } else if (al_is_sym(item)) {
        return xa_fmt_src_loop(rem, al_cons(xa_std_sym_repr(al_str(item)), out), lp, rp);
      } else if (al_is_f64(item)) {
        return xa_fmt_src_loop(rem, al_cons(xa_fmt_src_f64(item), out), lp, rp);
      } else if (al_is_int(item)) {
        return xa_fmt_src_loop(rem, al_cons(al_str(item), out), lp, rp);
      } else if (al_is_str(item)) {
        return xa_fmt_src_loop(rem, al_cons(xa_std_escape_str(item), out), lp, rp);
      } else if (al_is_vec(item)) {
        const auto n = al_len(item);
        if (al_equal(n, int64_t{0})) {
          return xa_fmt_src_loop(rem, al_cons("#()", out), lp, rp);
        } else {
          const auto s1 = al_cons(al_cons(int64_t{0}, rp), rem);
          const auto s2 = xa_fmt_src_push_vec_elems(item, (n - int64_t{1}), xa_fmt_src_vec_mode(mode), s1);
          return xa_fmt_src_loop(s2, al_cons(al_cat("#", lp), out), lp, rp);
        }
      } else if (al_is_pair(item)) {
        return xa_fmt_src_pair(item, mode, rem, out, lp, rp);
      } else {
        return xa_fmt_src_loop(rem, al_cons(al_format_sexp(item), out), lp, rp);
      }
    }
  }
}

/// Format a sequence of top-level expanded forms separated by blank lines into a source program string.
[[nodiscard]] AlVal xa_fmt_src_prog_loop(auto forms, auto acc, auto lp, auto rp) {
  if (al_is_null(forms)) {
    return xa_std_join_rev(al_cons("\n", acc));
  } else {
    const auto job = al_cons(int64_t{1}, al_cons(int64_t{1}, al_head(forms)));
    const auto fstr = xa_fmt_src_loop(al_list(job), nullptr, lp, rp);
    const auto nxt = al_tail(forms);
    if (al_is_null(nxt)) {
      return xa_fmt_src_prog_loop(nxt, al_cons(fstr, acc), lp, rp);
    } else {
      return xa_fmt_src_prog_loop(nxt, al_cons("\n\n", al_cons(fstr, acc)), lp, rp);
    }
  }
}

/// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
[[nodiscard]] AlVal xa_umac_build_rmeta_ex(auto ready, auto rset, auto m0, auto m1, auto m2, auto hi, auto lmask, auto lm0, auto lm1, auto lm2, auto lhi) {
  if (al_is_null(ready)) {
    return std::vector<AlVal>{rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi};
  } else {
    const auto mn = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(ready))));
    const auto n = al_len(mn);
    const auto c = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(mn); }, [&]() { return int64_t{0}; });
    const auto lc = al_if((n > int64_t{0}), [&]() { return al_at(mn, al_fx_sub(n, int64_t{1})); }, [&]() { return int64_t{0}; });
    const auto nlm = (lmask | al_shl(int64_t{1}, al_if((n < int64_t{60}), [&]() { return n; }, [&]() { return int64_t{60}; })));
    const auto v1 = xa_umac_mask_add_byte(c, m0, m1, m2, hi);
    const auto v2 = [&]() -> AlVal {
      if ((c >= int64_t{97}) && (c <= int64_t{122})) {
        return xa_umac_mask_add_byte(
          al_fx_sub(c, int64_t{32}),
          al_at_c<0>(v1),
          al_at_c<1>(v1),
          al_at_c<2>(v1),
          al_at_c<3>(v1)
        );
      } else {
        return v1;
      }
    }();
    const auto lv1 = xa_umac_mask_add_byte(lc, lm0, lm1, lm2, lhi);
    const auto lv2 = [&]() -> AlVal {
      if ((lc >= int64_t{97}) && (lc <= int64_t{122})) {
        return xa_umac_mask_add_byte(
          al_fx_sub(lc, int64_t{32}),
          al_at_c<0>(lv1),
          al_at_c<1>(lv1),
          al_at_c<2>(lv1),
          al_at_c<3>(lv1)
        );
      } else {
        return lv1;
      }
    }();
    return xa_umac_build_rmeta_ex(
      al_tail(ready),
      rset,
      al_at_c<0>(v2),
      al_at_c<1>(v2),
      al_at_c<2>(v2),
      al_at_c<3>(v2),
      nlm,
      al_at_c<0>(lv2),
      al_at_c<1>(lv2),
      al_at_c<2>(lv2),
      al_at_c<3>(lv2)
    );
  }
}

