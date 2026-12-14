// [Alien pure view (cpp) | 171 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_x64_mv_dead_in_blk_p(auto rev_insts, auto live, auto lbl_to_bid, auto live_in_m, auto sv_m);
[[nodiscard]] AlVal xa_be_x64_ccw_ins_gpr_mask(auto ins);
[[nodiscard]] AlVal xa_be_x64_crf_any_spbp_p(auto args, auto op, auto p);
[[nodiscard]] AlVal xa_be_x64_crf_args_cs_mask(auto args, auto op, auto p, auto mask);
[[nodiscard]] AlVal xa_be_x64_crf_pop_loop(auto rsaves, auto acc);
[[nodiscard]] AlVal xa_be_x64_pp_try_shl_lea(auto ins, auto r1, auto acc, auto lt_m);

/// Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
/// loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
[[nodiscard]] AlVal xa_be_x64_mv_prescan(auto xs, auto cnt) {
  if (al_is_null(xs)) {
    return (cnt >= int64_t{1});
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{71}) && (al_nth(int64_t{1}, ins) == int64_t{208})) ||
      ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{0}))) {
      return nullptr;
    } else if ((op == int64_t{150}) &&
      (al_nth(int64_t{1}, ins) == int64_t{224}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
      return xa_be_x64_mv_prescan(al_tail(xs), al_fx_add(cnt, int64_t{1}));
    } else {
      return xa_be_x64_mv_prescan(al_tail(xs), cnt);
    }
  }
}

/// True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
/// `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
[[nodiscard]] AlVal xa_be_x64_mv_user_call_p(auto tgt) {
  return al_and(
    al_is_str(tgt),
    [&]() -> AlVal {
      return al_or(
        al_string_eq_at(tgt, int64_t{0}, "xfn_"),
        [&]() -> AlVal {
          return al_or(
            xa_be_x64_peep_rt_sv_p(tgt),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto xar_case_k = tgt;
                if (al_equal(xar_case_k, "rt_cmp_i") || al_equal(xar_case_k, "rt_alloc") || al_equal(xar_case_k, "rt_alloc_clo") || al_equal(xar_case_k, "rt_f64_box") || al_equal(xar_case_k, "rt_f64_box_slow") || al_equal(xar_case_k, "rt_f64_unbox") || al_equal(xar_case_k, "rt_f64_from_i64_u") || al_equal(xar_case_k, "rt_i64_to_val") || al_equal(xar_case_k, "rt_u64_to_val") || al_equal(xar_case_k, "rt_val_to_i64") || al_equal(xar_case_k, "rt_rem_slot") || al_equal(xar_case_k, "rt_b_map_has") || al_equal(xar_case_k, "rt_b_lt") || al_equal(xar_case_k, "rt_b_gt") || al_equal(xar_case_k, "rt_b_le") || al_equal(xar_case_k, "rt_b_ge") || al_equal(xar_case_k, "rt_b_num_eq") || al_equal(xar_case_k, "rt_b_add") || al_equal(xar_case_k, "rt_b_sub") || al_equal(xar_case_k, "rt_b_mul") || al_equal(xar_case_k, "rt_b_vec_set") || al_equal(xar_case_k, "rt_b_vec_len") || al_equal(xar_case_k, "rt_b_append") || al_equal(xar_case_k, "rt_b_assoc") || al_equal(xar_case_k, "rt_b_member")) {
                  return true;
                } else {
                  return nullptr;
                }
              }();
            }
          );
        }
      );
    }
  );
}

/// Classify a direct call as forcing the marker live, killing it, or passing through its liveness.
// local
[[nodiscard]] AlVal xa_be_x64_mv_call_effect(auto tgt, auto sv_m) {
  if (!al_truthy(xa_be_x64_mv_user_call_p(tgt))) {
    return al_sym("live");
  } else if (al_truthy(xa_be_x64_peep_rt_sv_p(tgt)) || ((!al_is_null(sv_m)) && al_has(sv_m, tgt))) {
    return al_sym("dead");
  } else {
    return al_sym("pass");
  }
}

/// Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
/// calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
[[nodiscard]] AlVal xa_be_x64_mv_step(auto ins, auto live, auto lbl_to_bid, auto live_in_m, auto sv_m) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{150}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{224}) && al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
          return nullptr;
        } else {
          return live;
        }
      }
      case int64_t{71}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{224}) {
          return nullptr;
        } else {
          return live;
        }
      }
      case int64_t{70}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{224}) {
          return true;
        } else {
          return live;
        }
      }
      case int64_t{21}:
      case int64_t{59}:
      case int64_t{60}:
      {
        return true;
      }
      case int64_t{9}:
      {
        const auto xar_case_k_2 = xa_be_x64_mv_call_effect(al_head(al_tail(ins)), sv_m);
        if (al_equal(xar_case_k_2, al_sym("live"))) {
          return true;
        } else if (al_equal(xar_case_k_2, al_sym("dead"))) {
          return nullptr;
        } else {
          return live;
        }
      }
      case int64_t{7}:
      case int64_t{8}:
      {
        const auto tbid = al_get(lbl_to_bid, al_nth(int64_t{1}, ins));
        if (al_is_null(tbid)) {
          return true;
        } else {
          return (!(al_is_null(al_get(live_in_m, tbid))));
        }
      }
      case int64_t{5}:
      case int64_t{6}:
      {
        const auto tbid = al_get(lbl_to_bid, al_nth(int64_t{2}, ins));
        return al_or(
          live,
          [&]() -> AlVal {
            return (al_is_null(tbid) ? true : (!(al_is_null(al_get(live_in_m, tbid)))));
          }
        );
      }
      default: break;
    }
  }
  return live;
}

/// Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
/// Writes discard the downstream expression; reads and unknown exits replace it with true.
// local
[[nodiscard]] AlVal xa_be_x64_mv_blk_deps(auto rev_insts, auto deps, auto lbl_to_bid, auto sv_m) {
  if (al_is_null(rev_insts)) {
    return deps;
  } else {
    const auto ins = al_head(rev_insts);
    const auto deps1 = [&]() -> AlVal {
      const auto xar_case_k = al_head(ins);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{150}:
          {
            if ((al_head(al_tail(ins)) == int64_t{224}) && al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
              return nullptr;
            } else {
              return deps;
            }
          }
          case int64_t{71}:
          {
            if (al_head(al_tail(ins)) == int64_t{224}) {
              return nullptr;
            } else {
              return deps;
            }
          }
          case int64_t{70}:
          {
            if (al_nth(int64_t{2}, ins) == int64_t{224}) {
              return true;
            } else {
              return deps;
            }
          }
          case int64_t{21}:
          case int64_t{59}:
          case int64_t{60}:
          {
            return true;
          }
          case int64_t{9}:
          {
            const auto xar_case_k_2 = xa_be_x64_mv_call_effect(al_head(al_tail(ins)), sv_m);
            if (al_equal(xar_case_k_2, al_sym("live"))) {
              return true;
            } else if (al_equal(xar_case_k_2, al_sym("dead"))) {
              return nullptr;
            } else {
              return deps;
            }
          }
          case int64_t{7}:
          case int64_t{8}:
          {
            const auto bid = al_get(lbl_to_bid, al_head(al_tail(ins)));
            if (al_is_null(bid)) {
              return true;
            } else {
              return al_list(bid);
            }
          }
          case int64_t{5}:
          case int64_t{6}:
          {
            if (al_eq(deps, true)) {
              return true;
            } else {
              const auto bid = al_get(lbl_to_bid, al_nth(int64_t{2}, ins));
              if (al_is_null(bid)) {
                return true;
              } else {
                return al_cons(bid, deps);
              }
            }
          }
          default: break;
        }
      }
      return deps;
    }();
    return xa_be_x64_mv_blk_deps(al_tail(rev_insts), deps1, lbl_to_bid, sv_m);
  }
}

/// Decode MV block dependencies once rather than interpreting the whole IR on every sweep.
// local
[[nodiscard]] AlVal xa_be_x64_mv_deps_vec(auto blks, auto i, auto nb, auto lbl_to_bid, auto sv_m, auto acc) {
  if (i < int64_t{0}) {
    return xa_air_list_to_vec(acc);
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto next = al_fx_add(i, int64_t{1});
    const auto ft = al_if((al_truthy(al_at_c<3>(blk)) && (next < nb)), [&]() { return al_list(next); }, [&]() { return nullptr; });
    const auto deps = xa_be_x64_mv_blk_deps(al_at_c<2>(blk), ft, lbl_to_bid, sv_m);
    return xa_be_x64_mv_deps_vec(
      blks,
      al_fx_sub(i, int64_t{1}),
      nb,
      lbl_to_bid,
      sv_m,
      al_cons(deps, acc)
    );
  }
}

/// Evaluate the summary on the current sweep's live-in values.
// local
[[nodiscard]] AlVal xa_be_x64_mv_deps_live_p(auto deps, auto live_in_m) {
  if (al_eq(deps, true)) {
    return true;
  } else if (al_is_null(deps)) {
    return nullptr;
  } else if (al_truthy(al_get(live_in_m, al_head(deps)))) {
    return true;
  } else {
    return xa_be_x64_mv_deps_live_p(al_tail(deps), live_in_m);
  }
}

/// Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap.
// local
[[nodiscard]] AlVal xa_be_x64_mv_solve(auto dep_vec, auto i, auto last, auto live_in_m, auto iter, auto chg) {
  if (i < int64_t{0}) {
    if (!al_truthy(chg)) {
      return live_in_m;
    } else if (iter >= int64_t{23}) {
      return nullptr;
    } else {
      return xa_be_x64_mv_solve(dep_vec, last, last, live_in_m, al_fx_add(iter, int64_t{1}), nullptr);
    }
  } else {
    const auto old_in = (!(al_is_null(al_get(live_in_m, i))));
    const auto new_in = xa_be_x64_mv_deps_live_p(al_vec_ref(dep_vec, i), live_in_m);
    if (al_eq(new_in, old_in)) {
      return xa_be_x64_mv_solve(dep_vec, al_fx_sub(i, int64_t{1}), last, live_in_m, iter, chg);
    } else {
      return xa_be_x64_mv_solve(
        dep_vec,
        al_fx_sub(i, int64_t{1}),
        last,
        al_put(live_in_m, i, new_in),
        iter,
        true
      );
    }
  }
}

/// Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
/// before any read, non-user call, or function exit.
[[nodiscard]] AlVal xa_be_x64_mv_rw_blk(auto rev_insts, auto live, auto lbl_to_bid, auto live_in_m, auto sv_m, auto out) {
  if (al_is_null(rev_insts)) {
    return out;
  } else {
    const auto ins = al_head(rev_insts);
    const auto op = al_head(ins);
    if ((!al_truthy(live)) &&
      (op == int64_t{150}) &&
      (al_nth(int64_t{1}, ins) == int64_t{224}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
      return xa_be_x64_mv_rw_blk(al_tail(rev_insts), live, lbl_to_bid, live_in_m, sv_m, out);
    } else {
      return xa_be_x64_mv_rw_blk(
        al_tail(rev_insts),
        xa_be_x64_mv_step(ins, live, lbl_to_bid, live_in_m, sv_m),
        lbl_to_bid,
        live_in_m,
        sv_m,
        al_cons(ins, out)
      );
    }
  }
}

/// Prepend the rewritten reversed blocks directly onto their final suffix.
// local
[[nodiscard]] AlVal xa_be_x64_mv_emit_blks(auto blks, auto i, auto nb, auto lbl_to_bid, auto live_in_m, auto sv_m, auto out) {
  if (i < int64_t{0}) {
    return out;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto ft_p = al_at_c<3>(blk);
    const auto ft_in = al_and(
      ft_p,
      [&]() -> AlVal {
        return ((al_fx_add(i, int64_t{1}) < nb) &&
          (!(al_is_null(al_get(live_in_m, al_fx_add(i, int64_t{1}))))));
      }
    );
    const auto rw = xa_be_x64_mv_rw_blk(al_at_c<2>(blk), ft_in, lbl_to_bid, live_in_m, sv_m, out);
    return xa_be_x64_mv_emit_blks(
      blks,
      al_fx_sub(i, int64_t{1}),
      nb,
      lbl_to_bid,
      live_in_m,
      sv_m,
      xa_append_fast(al_at_c<1>(blk), rw)
    );
  }
}

/// Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
/// (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
[[nodiscard]] AlVal xa_be_x64_mv_scan_live_p(auto xs, auto sv_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{150}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{224}) && al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
            return nullptr;
          } else {
            return xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m);
          }
        }
        case int64_t{71}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{224}) {
            return nullptr;
          } else {
            return xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m);
          }
        }
        case int64_t{70}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{224}) {
            return true;
          } else {
            return xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m);
          }
        }
        case int64_t{21}:
        case int64_t{59}:
        case int64_t{60}:
        {
          return true;
        }
        case int64_t{9}:
        {
          const auto xar_case_k_2 = xa_be_x64_mv_call_effect(al_head(al_tail(ins)), sv_m);
          if (al_equal(xar_case_k_2, al_sym("live"))) {
            return true;
          } else if (al_equal(xar_case_k_2, al_sym("dead"))) {
            return nullptr;
          } else {
            return xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m);
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        {
          return nullptr;
        }
        default: break;
      }
    }
    return xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m);
  }
}

/// True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
/// so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
[[nodiscard]] AlVal xa_be_x64_mv_all_live_p(auto xs, auto sv_m) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return ((al_head(ins) == int64_t{150}) &&
      (al_nth(int64_t{1}, ins) == int64_t{224}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}));
  }())) {
    if (al_truthy(xa_be_x64_mv_scan_live_p(al_tail(xs), sv_m))) {
      return xa_be_x64_mv_all_live_p(al_tail(xs), sv_m);
    } else {
      return nullptr;
    }
  } else {
    return xa_be_x64_mv_all_live_p(al_tail(xs), sv_m);
  }
}

/// True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
/// `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
[[nodiscard]] AlVal xa_be_x64_mv_any_dead_p(auto blks, auto i, auto nb, auto lbl_to_bid, auto live_in_m, auto sv_m) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto ft_in = al_and(
      al_at_c<3>(blk),
      [&]() -> AlVal {
        return ((al_fx_add(i, int64_t{1}) < nb) &&
          (!(al_is_null(al_get(live_in_m, al_fx_add(i, int64_t{1}))))));
      }
    );
    if (al_truthy(xa_be_x64_mv_dead_in_blk_p(al_at_c<2>(blk), ft_in, lbl_to_bid, live_in_m, sv_m))) {
      return true;
    } else {
      return xa_be_x64_mv_any_dead_p(blks, al_fx_sub(i, int64_t{1}), nb, lbl_to_bid, live_in_m, sv_m);
    }
  }
}

/// True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead.
[[nodiscard]] AlVal xa_be_x64_mv_dead_in_blk_p(auto rev_insts, auto live, auto lbl_to_bid, auto live_in_m, auto sv_m) {
  if (al_is_null(rev_insts)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(rev_insts);
    return ((!al_truthy(live)) &&
      (al_head(ins) == int64_t{150}) &&
      (al_nth(int64_t{1}, ins) == int64_t{224}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}));
  }())) {
    return true;
  } else {
    return xa_be_x64_mv_dead_in_blk_p(
      al_tail(rev_insts),
      xa_be_x64_mv_step(al_head(rev_insts), live, lbl_to_bid, live_in_m, sv_m),
      lbl_to_bid,
      live_in_m,
      sv_m
    );
  }
}

/// Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
/// path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
/// clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
[[nodiscard]] AlVal xa_be_x64_dead_mv_clear(auto ir, auto fr, auto sv_m) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    (!(al_truthy(xa_be_x64_mv_prescan(ir, int64_t{0})))) ||
    al_truthy(xa_be_x64_mv_all_live_p(ir, sv_m))) {
    return ir;
  } else {
    const auto sp = xa_be_x64_lv_split(
      ir,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      AlMap{}
    );
    const auto blks_raw = al_nth(int64_t{0}, sp);
    const auto lbl_to_bid = al_nth(int64_t{1}, sp);
    if (al_is_null(blks_raw)) {
      return ir;
    } else {
      const auto blks = xa_air_list_to_vec(blks_raw);
      const auto nb = al_len(blks);
      const auto last = al_fx_sub(nb, int64_t{1});
      const auto deps = xa_be_x64_mv_deps_vec(blks, last, nb, lbl_to_bid, sv_m, nullptr);
      const auto live_in_m = xa_be_x64_mv_solve(deps, last, last, AlMap{}, int64_t{0}, nullptr);
      if (al_is_null(live_in_m) ||
        (!(al_truthy(xa_be_x64_mv_any_dead_p(blks, last, nb, lbl_to_bid, live_in_m, sv_m))))) {
        return ir;
      } else {
        return xa_be_x64_mv_emit_blks(blks, last, nb, lbl_to_bid, live_in_m, sv_m, nullptr);
      }
    }
  }
}

/// Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
/// seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
/// dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
[[nodiscard]] AlVal xa_be_x64_peephole_sv_ex(auto ir_list, auto fr, auto has_jtbl_p, auto has_fp_get_p, auto cmod_in, auto cmod_out, auto cold_first, auto call_arity_m, auto sv_m, auto mv_ret_p) {
  if (al_is_null(ir_list)) {
    return ir_list;
  } else {
    const auto ref0 = [&]() -> AlVal {
      if (al_truthy(has_jtbl_p) && (!al_is_null(cmod_out))) {
        return xa_be_x64_peep_collect_data_lbls(
          xa_cmod_xcmdata(cmod_out),
          al_if(al_is_null(cmod_in), [&]() { return nullptr; }, [&]() { return xa_cmod_xcmdata(cmod_in); }),
          AlMap{}
        );
      } else {
        return AlMap{};
      }
    }();
    const auto li = xa_be_x64_peep_label_info_r2(ir_list, ref0, AlMap{}, AlMap{}, ref0, AlMap{}, nullptr);
    const auto ref_m = al_cons(al_nth(int64_t{0}, li), al_nth(int64_t{1}, li));
    const auto cfg_m = std::vector<AlVal>{
      al_nth(int64_t{2}, li),
      al_nth(int64_t{3}, li),
      ref0,
      sv_m,
      has_jtbl_p,
    };
    const auto safe_slot_min = [&]() -> AlVal {
      if (al_truthy(has_fp_get_p)) {
        return int64_t{0};
      } else if (xa_be_x64_fr_alloca_base(fr) < int64_t{0}) {
        return xa_be_x64_fr_tmp3(fr);
      } else {
        return int64_t{-1000000000};
      }
    }();
    const auto ir0 = xa_be_x64_fwd_const_slots(ir_list, al_head(ref_m), fr, safe_slot_min, has_fp_get_p);
    const auto p1 = xa_be_x64_peep_run_ex(
      ir0,
      ref_m,
      safe_slot_min,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      cfg_m,
      AlMap{},
      nullptr
    );
    const auto pre = xa_be_x64_ll_prescan(p1, int64_t{2}, nullptr, AlMap{});
    const auto lc = al_if(al_truthy(al_nth(int64_t{1}, pre)), [&]() { return xa_be_x64_lea_cse(p1, al_head(ref_m), nullptr, nullptr); }, [&]() { return p1; });
    const auto rot = xa_be_x64_loop_layout(
      lc,
      al_head(ref_m),
      cold_first,
      al_nth(int64_t{0}, pre),
      al_nth(int64_t{2}, pre)
    );
    const auto ref2 = xa_be_x64_collect_ref_lbls(al_head(rot), ref0);
    const auto p2 = xa_be_x64_liveness_opt_r3(
      al_head(rot),
      ref2,
      cold_first,
      call_arity_m,
      al_if(al_truthy(has_fp_get_p), [&]() { return nullptr; }, [&]() { return safe_slot_min; }),
      mv_ret_p
    );
    const auto p2o = xa_be_x64_ovf_undo(p2, call_arity_m, mv_ret_p);
    const auto p3 = xa_be_x64_post_lv_br_clean(p2o, ref0, cold_first, xa_be_x64_fr_counted_p(fr));
    const auto p3h = xa_be_x64_steady_peep(p3, fr, has_fp_get_p, call_arity_m, safe_slot_min, cmod_out);
    const auto p4 = xa_be_x64_dead_mv_clear(p3h, fr, sv_m);
    const auto p4x = xa_be_x64_fwd_imm_ovf_stores(
      xa_be_x64_xs_peep(p4, fr, has_fp_get_p, safe_slot_min),
      safe_slot_min
    );
    const auto p4n = xa_be_x64_drop_noop_tmpsave(p4x, fr, safe_slot_min, has_fp_get_p);
    return xa_be_x64_dead_slot_stores(p4n, fr, safe_slot_min, has_fp_get_p);
  }
}

/// Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only).
[[nodiscard]] AlVal xa_be_x64_peephole_sv(auto ir_list, auto fr, auto has_jtbl_p, auto has_fp_get_p, auto cmod_in, auto cmod_out, auto cold_first, auto call_arity_m, auto sv_m) {
  return xa_be_x64_peephole_sv_ex(
    ir_list,
    fr,
    has_jtbl_p,
    has_fp_get_p,
    cmod_in,
    cmod_out,
    cold_first,
    call_arity_m,
    sv_m,
    nullptr
  );
}

/// Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`.
[[nodiscard]] AlVal xa_be_x64_peephole_ex(auto ir_list, auto fr, auto has_jtbl_p, auto has_fp_get_p, auto cmod_in, auto cmod_out, auto cold_first, auto call_arity_m) {
  return xa_be_x64_peephole_sv(
    ir_list,
    fr,
    has_jtbl_p,
    has_fp_get_p,
    cmod_in,
    cmod_out,
    cold_first,
    call_arity_m,
    nullptr
  );
}

/// Run the x86 peephole with label and frame-slot facts gathered for this function.
[[nodiscard]] AlVal xa_be_x64_peephole(auto ir_list, auto fr, auto has_jtbl_p, auto has_fp_get_p) {
  return xa_be_x64_peephole_ex(
    ir_list,
    fr,
    has_jtbl_p,
    has_fp_get_p,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch).
[[nodiscard]] AlVal xa_be_x64_ins_rbp_below_p(auto ins, auto limit) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{2}:
        case int64_t{14}:
        case int64_t{38}:
        case int64_t{81}:
        case int64_t{95}:
        case int64_t{97}:
        case int64_t{106}:
        case int64_t{111}:
        case int64_t{114}:
        case int64_t{121}:
        case int64_t{126}:
        case int64_t{127}:
        case int64_t{134}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        case int64_t{171}:
        {
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
            al_is_int(al_nth(int64_t{3}, ins)) &&
            (al_nth(int64_t{3}, ins) < limit));
        }
        case int64_t{3}:
        case int64_t{39}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        case int64_t{96}:
        case int64_t{98}:
        case int64_t{107}:
        case int64_t{115}:
        case int64_t{122}:
        case int64_t{128}:
        case int64_t{136}:
        case int64_t{142}:
        case int64_t{144}:
        case int64_t{151}:
        {
          return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
            al_is_int(al_nth(int64_t{2}, ins)) &&
            (al_nth(int64_t{2}, ins) < limit));
        }
        case int64_t{148}:
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{210}:
        case int64_t{120}:
        case int64_t{246}:
        case int64_t{247}:
        {
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) ||
            al_equal(al_nth(int64_t{3}, ins), int64_t{5}));
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{211}:
        case int64_t{248}:
        {
          return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) ||
            al_equal(al_nth(int64_t{2}, ins), int64_t{5}));
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`.
[[nodiscard]] AlVal xa_be_x64_ir_uses_rbp_below_p(auto ir, auto limit) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_ins_rbp_below_p(al_head(ir), limit))) {
    return true;
  } else {
    return xa_be_x64_ir_uses_rbp_below_p(al_tail(ir), limit);
  }
}

/// Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label.
[[nodiscard]] AlVal xa_be_x64_patch_prologue_sub(auto xs, auto old_sub, auto new_sub, auto seen_pro, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(seen_pro) &&
      (op == int64_t{12}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) == old_sub)) {
      if (new_sub > int64_t{0}) {
        return xa_rev_prepend(acc, al_cons(al_list(int64_t{12}, int64_t{4}, new_sub), al_tail(xs)));
      } else {
        return xa_rev_prepend(acc, al_tail(xs));
      }
    } else if (al_truthy(seen_pro) && (op == int64_t{0})) {
      return xa_rev_prepend(acc, xs);
    } else {
      return xa_be_x64_patch_prologue_sub(
        al_tail(xs),
        old_sub,
        new_sub,
        al_or(
          seen_pro,
          [&]() -> AlVal {
            return ((op == int64_t{1}) &&
              (al_nth(int64_t{1}, ins) == int64_t{5}) &&
              (al_nth(int64_t{2}, ins) == int64_t{4}));
          }
        ),
        al_cons(ins, acc)
      );
    }
  }
}

/// Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced.
[[nodiscard]] AlVal xa_be_x64_trim_frame(auto ir_list, auto fr) {
  const auto pos_prof = xa_be_x64_fr_pos_after_prof(fr);
  const auto top_used = xa_be_x64_fr_top_used(fr);
  if (al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    (xa_be_x64_fr_alloca_base(fr) < int64_t{0}) ||
    (xa_be_x64_fr_tier2_out_bytes(fr) > int64_t{0}) ||
    al_is_null(pos_prof) ||
    al_is_null(top_used)) {
    return ir_list;
  } else {
    const auto old_raw_sub = xa_be_x64_fr_raw_sub(fr);
    const auto new_tot = xa_be_x64_align_up(pos_prof, int64_t{16});
    const auto new_raw_sub = al_fx_sub(new_tot, top_used);
    if ((new_raw_sub >= int64_t{0}) &&
      (new_raw_sub < old_raw_sub) &&
      (!(al_truthy(xa_be_x64_ir_uses_rbp_below_p(ir_list, al_fx_sub(int64_t{0}, pos_prof)))))) {
      return xa_be_x64_patch_prologue_sub(ir_list, old_raw_sub, new_raw_sub, nullptr, nullptr);
    } else {
      return ir_list;
    }
  }
}

/// Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`).
[[nodiscard]] AlVal xa_be_x64_rcs_build_saved(auto raw_offs, auto pairs, auto off_m, auto mask) {
  if (al_is_null(raw_offs)) {
    return al_list(al_reverse(pairs), off_m, mask);
  } else {
    const auto p = al_head(raw_offs);
    const auto gid = xa_be_x64_gpr_id(al_head(p));
    const auto off = al_tail(p);
    return xa_be_x64_rcs_build_saved(
      al_tail(raw_offs),
      al_cons(al_cons(gid, off), pairs),
      al_put(off_m, off, gid),
      (mask | al_shl(int64_t{1}, gid))
    );
  }
}

/// Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
/// disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
[[nodiscard]] AlVal xa_be_x64_rcs_check(auto xs, auto cs_off_m, auto has_call) {
  if (al_is_null(xs)) {
    return al_cons(true, has_call);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{53}:
        case int64_t{60}:
        case int64_t{103}:
        case int64_t{104}:
        case int64_t{227}:
        case int64_t{228}:
        case int64_t{229}:
        case int64_t{230}:
        case int64_t{231}:
        case int64_t{232}:
        case int64_t{233}:
        case int64_t{234}:
        case int64_t{235}:
        case int64_t{236}:
        case int64_t{237}:
        {
          return al_cons(nullptr, nullptr);
        }
        case int64_t{9}:
        case int64_t{59}:
        {
          return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, true);
        }
        case int64_t{3}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) && al_has(cs_off_m, al_nth(int64_t{2}, ins))) {
            if (al_nth(int64_t{3}, ins) == al_get(cs_off_m, al_nth(int64_t{2}, ins))) {
              return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
            } else {
              return al_cons(nullptr, nullptr);
            }
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{2}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) && al_has(cs_off_m, al_nth(int64_t{3}, ins))) {
            if (al_nth(int64_t{1}, ins) == al_get(cs_off_m, al_nth(int64_t{3}, ins))) {
              return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
            } else {
              return al_cons(nullptr, nullptr);
            }
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{14}:
        case int64_t{148}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
            (al_if((op == int64_t{14}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{5}, ins); }) < int64_t{0})) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{38}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) && al_has(cs_off_m, al_nth(int64_t{3}, ins))) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{142}:
        case int64_t{144}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) && al_has(cs_off_m, al_nth(int64_t{2}, ins))) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{120}:
        case int64_t{246}:
        case int64_t{247}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{248}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{210}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        case int64_t{211}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
            return al_cons(nullptr, nullptr);
          } else {
            return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
          }
        }
        default: break;
      }
    }
    return xa_be_x64_rcs_check(al_tail(xs), cs_off_m, has_call);
  }
}

/// Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis).
[[nodiscard]] AlVal xa_be_x64_rcs_mask_sr(auto xs, auto off_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        al_has(off_m, al_nth(int64_t{2}, ins))) ||
      ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        al_has(off_m, al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_rcs_mask_sr(al_tail(xs), off_m, acc);
    } else {
      return xa_be_x64_rcs_mask_sr(al_tail(xs), off_m, al_cons(ins, acc));
    }
  }
}

/// Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
/// Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
[[nodiscard]] AlVal xa_be_x64_rcs_def_mask(auto ins, auto lbl_to_bid) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{3}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{17}:
      case int64_t{18}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{186}:
      case int64_t{79}:
      case int64_t{81}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      case int64_t{150}:
      case int64_t{151}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{196}:
      case int64_t{197}:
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
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      {
        return int64_t{0};
      }
      case int64_t{7}:
      case int64_t{8}:
      {
        if ((!al_is_null(lbl_to_bid)) && (!(al_is_null(al_get(lbl_to_bid, al_nth(int64_t{1}, ins)))))) {
          return int64_t{0};
        } else {
          return int64_t{4039};
        }
      }
      case int64_t{9}:
      case int64_t{59}:
      {
        return int64_t{4039};
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{19}:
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
      case int64_t{61}:
      case int64_t{62}:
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
      case int64_t{163}:
      case int64_t{261}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{3}, ins));
      }
      case int64_t{74}:
      {
        return int64_t{1};
      }
      case int64_t{52}:
      {
        return int64_t{4};
      }
      case int64_t{54}:
      case int64_t{55}:
      {
        return int64_t{194};
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        return int64_t{131};
      }
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{67}:
      {
        return (int64_t{2} | al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{68}:
      {
        return int64_t{5};
      }
      default: break;
    }
  }
  return int64_t{65535};
}

/// Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`.
[[nodiscard]] AlVal xa_be_x64_rcs_upd_interf(auto cs_list, auto def_m, auto live, auto nlive, auto interf) {
  if (al_is_null(cs_list)) {
    return interf;
  } else {
    const auto cs = al_head(al_head(cs_list));
    const auto csb = al_shl(int64_t{1}, cs);
    const auto touch = ((!((def_m & csb) == int64_t{0})) ||
      (!((live & csb) == int64_t{0})) ||
      (!((nlive & csb) == int64_t{0})));
    return xa_be_x64_rcs_upd_interf(
      al_tail(cs_list),
      def_m,
      live,
      nlive,
      [&]() -> AlVal {
        if (al_truthy(touch)) {
          const auto cur = al_get(interf, cs);
          return al_put(interf, cs, (al_if(al_is_null(cur), [&]() { return int64_t{0}; }, [&]() { return cur; }) | ((def_m | (live | nlive)) & int64_t{65535})));
        } else {
          return interf;
        }
      }()
    );
  }
}

/// Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`.
[[nodiscard]] AlVal xa_be_x64_rcs_interf_blk(auto rev_insts, auto live, auto cs_list, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto interf) {
  if (al_is_null(rev_insts)) {
    return interf;
  } else {
    const auto ins = al_head(rev_insts);
    const auto rem = al_tail(rev_insts);
    if ((al_head(ins) == int64_t{141}) &&
      al_is_pair(rem) &&
      (al_head(al_head(rem)) == int64_t{140}) &&
      (al_nth(int64_t{2}, al_head(rem)) == al_nth(int64_t{1}, ins))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto db = al_shl(int64_t{1}, r);
      const auto nlive = ((live & (int64_t{131071} ^ db)) | int64_t{65536});
      const auto i1 = xa_be_x64_rcs_upd_interf(cs_list, db, live, nlive, interf);
      return xa_be_x64_rcs_interf_blk(
        al_tail(rem),
        nlive,
        cs_list,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        i1
      );
    } else {
      const auto nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto def_m = xa_be_x64_rcs_def_mask(ins, lbl_to_bid);
      const auto i1 = xa_be_x64_rcs_upd_interf(cs_list, def_m, live, nlive, interf);
      return xa_be_x64_rcs_interf_blk(
        rem,
        nlive,
        cs_list,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        i1
      );
    }
  }
}

/// Accumulate exact GPR interference across all blocks `0..nb-1`.
[[nodiscard]] AlVal xa_be_x64_rcs_interf_blks(auto blks, auto i, auto nb, auto cs_list, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto interf) {
  if (i >= nb) {
    return interf;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto ft_p = al_at_c<3>(blk);
    const auto ft_raw = al_if((al_truthy(ft_p) && (al_fx_add(i, int64_t{1}) < nb)), [&]() { return xa_be_x64_lv_get(live_in_m, al_fx_add(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto live_out = al_if(al_is_null(ft_raw), [&]() { return int64_t{0}; }, [&]() { return ft_raw; });
    const auto i1 = xa_be_x64_rcs_interf_blk(
      al_at_c<2>(blk),
      live_out,
      cs_list,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask,
      interf
    );
    return xa_be_x64_rcs_interf_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      cs_list,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask,
      i1
    );
  }
}

/// Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`.
[[nodiscard]] AlVal xa_be_x64_rcs_assign(auto cs_list, auto interf, auto used_t, auto remap_m, auto drop_off_m) {
  if (al_is_null(cs_list)) {
    return al_cons(remap_m, drop_off_m);
  } else {
    const auto p = al_head(cs_list);
    const auto cs = al_head(p);
    const auto off = al_tail(p);
    const auto im0 = al_get(interf, cs);
    const auto im = (al_if(al_is_null(im0), [&]() { return int64_t{0}; }, [&]() { return im0; }) | used_t);
    const auto t_reg = xa_be_x64_lv_pick_free_sc(
      int64_t{-1},
      im,
      sexp(
        int64_t{10},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9}
      )
    );
    if (t_reg < int64_t{0}) {
      return xa_be_x64_rcs_assign(al_tail(cs_list), interf, used_t, remap_m, drop_off_m);
    } else {
      return xa_be_x64_rcs_assign(
        al_tail(cs_list),
        interf,
        (used_t | al_shl(int64_t{1}, t_reg)),
        al_put(remap_m, cs, t_reg),
        al_put(drop_off_m, off, cs)
      );
    }
  }
}

/// Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped.
[[nodiscard]] AlVal xa_be_x64_rcs_r(auto r, auto remap_m) {
  const auto h = al_get(remap_m, r);
  if (al_is_null(h)) {
    return r;
  } else {
    return h;
  }
}

/// Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`).
[[nodiscard]] AlVal xa_be_x64_rcs_subst_ins(auto ins, auto remap_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{52}:
      case int64_t{53}:
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{243}:
      case int64_t{244}:
      case int64_t{68}:
      case int64_t{75}:
      case int64_t{186}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{103}:
      case int64_t{104}:
      case int64_t{105}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{150}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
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
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      {
        return ins;
      }
      case int64_t{1}:
      {
        const auto d = xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m);
        const auto s = xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m);
        if (d == s) {
          return al_sym("drop");
        } else {
          return al_list(int64_t{1}, d, s);
        }
      }
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{67}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      {
        return al_list(op, xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m));
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      case int64_t{137}:
      case int64_t{183}:
      {
        return al_list(op, xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m), al_nth(int64_t{2}, ins));
      }
      case int64_t{17}:
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      {
        return al_list(op, al_nth(int64_t{1}, ins), xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m));
      }
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      case int64_t{163}:
      {
        return al_list(
          op,
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m)
        );
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{77}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return al_list(
          op,
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return al_list(
          op,
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          al_nth(int64_t{2}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
        );
      }
      case int64_t{142}:
      {
        return al_list(
          int64_t{142},
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{76}:
      {
        return al_list(
          int64_t{76},
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
        );
      }
      case int64_t{140}:
      {
        return al_list(
          int64_t{140},
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m)
        );
      }
      case int64_t{145}:
      {
        return al_list(
          int64_t{145},
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
        );
      }
      case int64_t{148}:
      {
        return al_list(
          int64_t{148},
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins)
        );
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      {
        const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
        if (al_is_pair(t4)) {
          return al_list(
            op,
            xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
            al_head(t4)
          );
        } else {
          return al_list(
            op,
            xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
          );
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{248}:
      {
        const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
        if (al_is_pair(t4)) {
          return al_list(
            op,
            xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
            al_head(t4)
          );
        } else {
          return al_list(
            op,
            xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
            xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
          );
        }
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        return al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{196}:
      case int64_t{197}:
      {
        return al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins)
        );
      }
      case int64_t{210}:
      {
        return al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins),
          al_nth(int64_t{6}, ins)
        );
      }
      case int64_t{211}:
      {
        return al_list(
          op,
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins),
          al_nth(int64_t{6}, ins)
        );
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        return al_list(
          op,
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{190}:
      {
        return al_list(
          int64_t{190},
          xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
          xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins)
        );
      }
      default: break;
    }
  }
  return ins;
}

/// Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`.
[[nodiscard]] AlVal xa_be_x64_rcs_rewrite(auto xs, auto remap_m, auto drop_off_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        al_has(drop_off_m, al_nth(int64_t{2}, ins))) ||
      ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        al_has(drop_off_m, al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_rcs_rewrite(al_tail(xs), remap_m, drop_off_m, acc);
    } else {
      const auto rw = xa_be_x64_rcs_subst_ins(ins, remap_m);
      return xa_be_x64_rcs_rewrite(
        al_tail(xs),
        remap_m,
        drop_off_m,
        al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
      );
    }
  }
}

/// Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
/// and the entry stack guard `(22 4 11)`.
[[nodiscard]] AlVal xa_be_x64_rcs_can_strip_frame_p(auto xs, auto seen_pro) {
  if (al_is_null(xs)) {
    return seen_pro;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((!al_truthy(seen_pro)) && al_truthy(xa_be_x64_tier2_in_p(xs))) {
      return nullptr;
    } else if (al_equal(ins, sexp(int64_t{22}, int64_t{4}, int64_t{11}))) {
      return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
    } else if ((!al_truthy(seen_pro)) &&
      al_equal(ins, sexp(int64_t{18}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{20}, int64_t{0}))) {
      const auto after3 = al_tail(al_tail(al_tail(xs)));
      if (al_is_pair(after3) &&
        (al_head(al_head(after3)) == int64_t{12}) &&
        (al_nth(int64_t{1}, al_head(after3)) == int64_t{4})) {
        return xa_be_x64_rcs_can_strip_frame_p(al_tail(after3), true);
      } else {
        return xa_be_x64_rcs_can_strip_frame_p(after3, true);
      }
    } else if (al_truthy(seen_pro) &&
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{19}, int64_t{5}))) {
      return xa_be_x64_rcs_can_strip_frame_p(al_tail(al_tail(xs)), true);
    } else {
      const auto u = xa_be_x64_lv_sc_rw_mask(ins, int64_t{0});
      if ((op == int64_t{0}) ||
        (op == int64_t{5}) ||
        (op == int64_t{6}) ||
        (op == int64_t{7}) ||
        (op == int64_t{8}) ||
        (op == int64_t{21}) ||
        (op == int64_t{51}) ||
        (op == int64_t{191}) ||
        (op == int64_t{52}) ||
        (op == int64_t{54}) ||
        (op == int64_t{55}) ||
        (op == int64_t{243}) ||
        (op == int64_t{244}) ||
        (op == int64_t{68}) ||
        (op == int64_t{75}) ||
        (op == int64_t{186}) ||
        (op == int64_t{82}) ||
        (op == int64_t{83}) ||
        (op == int64_t{85}) ||
        (op == int64_t{86}) ||
        (op == int64_t{87}) ||
        (op == int64_t{88}) ||
        (op == int64_t{89}) ||
        (op == int64_t{90}) ||
        (op == int64_t{91}) ||
        (op == int64_t{94}) ||
        (op == int64_t{99}) ||
        (op == int64_t{100}) ||
        (op == int64_t{101}) ||
        (op == int64_t{102}) ||
        (op == int64_t{116}) ||
        (op == int64_t{117}) ||
        (op == int64_t{118}) ||
        (op == int64_t{119}) ||
        (op == int64_t{152}) ||
        (op == int64_t{168}) ||
        (op == int64_t{179}) ||
        (op == int64_t{180}) ||
        (op == int64_t{181}) ||
        (op == int64_t{184}) ||
        (op == int64_t{185}) ||
        (op == int64_t{192}) ||
        (op == int64_t{193}) ||
        (op == int64_t{194}) ||
        (op == int64_t{195}) ||
        ((op >= int64_t{198}) && (op <= int64_t{206})) ||
        (op == int64_t{208}) ||
        (op == int64_t{209}) ||
        ((op >= int64_t{212}) && (op <= int64_t{226})) ||
        (op == int64_t{262}) ||
        (op == int64_t{264}) ||
        (op == int64_t{265})) {
        return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
      } else if ((op == int64_t{57}) ||
        (op == int64_t{58}) ||
        (op == int64_t{63}) ||
        (op == int64_t{64}) ||
        (op == int64_t{65}) ||
        (op == int64_t{66}) ||
        (op == int64_t{238}) ||
        (op == int64_t{67}) ||
        (op == int64_t{80}) ||
        (op == int64_t{84}) ||
        (op == int64_t{93}) ||
        (op == int64_t{96}) ||
        (op == int64_t{98}) ||
        (op == int64_t{115}) ||
        (op == int64_t{137}) ||
        (op == int64_t{183}) ||
        (op == int64_t{138}) ||
        (op == int64_t{207}) ||
        (op == int64_t{151})) {
        if ((al_nth(int64_t{1}, ins) == int64_t{4}) || (al_nth(int64_t{1}, ins) == int64_t{5})) {
          return nullptr;
        } else {
          return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
        }
      } else if ((op == int64_t{79}) ||
        (op == int64_t{81}) ||
        (op == int64_t{92}) ||
        (op == int64_t{95}) ||
        (op == int64_t{97}) ||
        (op == int64_t{114})) {
        if ((al_nth(int64_t{2}, ins) == int64_t{4}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return nullptr;
        } else {
          return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
        }
      } else if ((op == int64_t{69}) || (op == int64_t{78}) || (op == int64_t{189}) || (op == int64_t{139})) {
        if ((al_nth(int64_t{1}, ins) == int64_t{4}) ||
          (al_nth(int64_t{1}, ins) == int64_t{5}) ||
          (al_nth(int64_t{2}, ins) == int64_t{4}) ||
          (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return nullptr;
        } else {
          return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
        }
      } else if ((u >= int64_t{0}) && ((u & int64_t{48}) == int64_t{0})) {
        return xa_be_x64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
      } else {
        return nullptr;
      }
    }
  }
}

/// Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`.
[[nodiscard]] AlVal xa_be_x64_rcs_strip_frame(auto xs, auto seen_pro, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((!al_truthy(seen_pro)) &&
      al_equal(ins, sexp(int64_t{18}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{20}, int64_t{0}))) {
      const auto after3 = al_tail(al_tail(al_tail(xs)));
      if (al_is_pair(after3) &&
        (al_head(al_head(after3)) == int64_t{12}) &&
        (al_nth(int64_t{1}, al_head(after3)) == int64_t{4})) {
        return xa_be_x64_rcs_strip_frame(al_tail(after3), true, acc);
      } else {
        return xa_be_x64_rcs_strip_frame(after3, true, acc);
      }
    } else if (al_truthy(seen_pro) &&
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{19}, int64_t{5}))) {
      return xa_be_x64_rcs_strip_frame(al_tail(al_tail(xs)), true, acc);
    } else {
      return xa_be_x64_rcs_strip_frame(al_tail(xs), seen_pro, al_cons(ins, acc));
    }
  }
}

/// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535).
[[nodiscard]] AlVal xa_be_x64_rcs_ban_entry_live(auto cs_list, auto entry_in, auto interf) {
  if (al_is_null(cs_list)) {
    return interf;
  } else {
    const auto cs = al_head(al_head(cs_list));
    return xa_be_x64_rcs_ban_entry_live(
      al_tail(cs_list),
      entry_in,
      al_if((!((entry_in & al_shl(int64_t{1}, cs)) == int64_t{0})), [&]() { return al_put(interf, cs, int64_t{65535}); }, [&]() { return interf; })
    );
  }
}

/// Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`.
// local
[[nodiscard]] AlVal xa_be_x64_rcs_kept_raw_offs(auto pairs, auto drop_off_m, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    return xa_be_x64_rcs_kept_raw_offs(
      al_tail(pairs),
      drop_off_m,
      al_if(al_has(drop_off_m, al_tail(p)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`.
// local
[[nodiscard]] AlVal xa_be_x64_rcs_patch_hdr(auto xs, auto old_hdr, auto new_hdr, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), al_list(int64_t{20}, old_hdr))) {
    return xa_rev_prepend(
      al_cons(al_list(int64_t{20}, new_hdr), al_cons(sexp(int64_t{1}, int64_t{5}, int64_t{4}), al_cons(sexp(int64_t{18}, int64_t{5}), acc))),
      al_tail(al_tail(al_tail(xs)))
    );
  } else {
    return xa_be_x64_rcs_patch_hdr(al_tail(xs), old_hdr, new_hdr, al_cons(al_head(xs), acc));
  }
}

/// Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
/// explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
/// callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
/// and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
[[nodiscard]] AlVal xa_be_x64_remap_callee_saved_ex(auto ir0, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_arity_m, auto mv_ret_p) {
  if (al_is_null(ir0) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    al_truthy(xa_be_x64_fr_counted_p(fr)) ||
    (!al_is_null(xa_be_x64_fr_prof_fid(fr))) ||
    al_truthy(xa_be_x64_fr_has_simd(fr)) ||
    (xa_be_x64_fr_alloca_base(fr) < int64_t{0}) ||
    al_truthy(has_fp_get_p)) {
    return ir0;
  } else if (al_is_null(xa_be_x64_fr_saved_raw_offs(fr))) {
    const auto ir = xa_be_x64_tc_ovf_leaf_fwd(ir0);
    if (al_truthy(xa_be_x64_rcs_can_strip_frame_p(ir, nullptr))) {
      return xa_be_x64_rcs_strip_frame(ir, nullptr, nullptr);
    } else {
      return ir;
    }
  } else {
    const auto ir = xa_be_x64_tc_ovf_leaf_fwd(ir0);
    const auto sraw = xa_be_x64_fr_saved_raw_offs(fr);
    const auto sb = xa_be_x64_rcs_build_saved(sraw, nullptr, AlMap{}, int64_t{0});
    const auto cs_list = al_nth(int64_t{0}, sb);
    const auto cs_off_m = al_nth(int64_t{1}, sb);
    const auto cs_mask = al_nth(int64_t{2}, sb);
    const auto chk = xa_be_x64_rcs_check(ir, cs_off_m, nullptr);
    if (!al_truthy(al_head(chk))) {
      return ir;
    } else {
      const auto has_call = al_tail(chk);
      const auto ir_m = xa_be_x64_rcs_mask_sr(ir, cs_off_m, nullptr);
      const auto sp = xa_be_x64_lv_split(
        ir_m,
        nullptr,
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        mv_ret_p,
        nullptr,
        AlMap{}
      );
      const auto blks_raw = al_nth(int64_t{0}, sp);
      const auto lbl_to_bid = al_nth(int64_t{1}, sp);
      const auto ret_mask = ((al_truthy(al_nth(int64_t{2}, sp)) ? int64_t{61759} : int64_t{61497}) & (int64_t{131071} ^ cs_mask));
      if (al_is_null(blks_raw)) {
        return ir;
      } else {
        const auto blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, nullptr);
        const auto nb = al_len(blks);
        const auto live_in_m = xa_be_x64_lv_solve(blks, nb);
        if (al_is_null(live_in_m)) {
          return ir;
        } else {
          const auto entry_in0 = xa_be_x64_lv_get(live_in_m, int64_t{0});
          const auto entry_in = (al_if(al_is_null(entry_in0), [&]() { return int64_t{0}; }, [&]() { return entry_in0; }) | (al_is_pair(clo_self_vids) ? int64_t{1024} : int64_t{0}));
          const auto init_interf = xa_be_x64_rcs_ban_entry_live(cs_list, entry_in, AlMap{});
          const auto i0 = xa_be_x64_rcs_interf_blks(
            blks,
            int64_t{0},
            nb,
            cs_list,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            init_interf
          );
          const auto asgn = xa_be_x64_rcs_assign(
            cs_list,
            i0,
            (al_is_pair(clo_self_vids) ? int64_t{1024} : int64_t{0}),
            AlMap{},
            AlMap{}
          );
          const auto remap_m = al_head(asgn);
          const auto drop_off_m = al_tail(asgn);
          if (al_len(remap_m) == int64_t{0}) {
            return ir;
          } else {
            const auto ir_rw0 = xa_be_x64_rcs_rewrite(ir, remap_m, drop_off_m, nullptr);
            const auto old_hdr = xa_be_x64_nhr_hdr_tag(sraw);
            const auto new_hdr = al_if((old_hdr == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_nhr_hdr_tag(xa_be_x64_rcs_kept_raw_offs(sraw, drop_off_m, nullptr)); });
            const auto ir_rw = al_if((old_hdr == new_hdr), [&]() { return ir_rw0; }, [&]() { return xa_be_x64_rcs_patch_hdr(ir_rw0, old_hdr, new_hdr, nullptr); });
            if ((!al_truthy(has_call)) &&
              (al_len(drop_off_m) == xa_list_len(cs_list)) &&
              al_truthy(xa_be_x64_rcs_can_strip_frame_p(ir_rw, nullptr))) {
              return xa_be_x64_rcs_strip_frame(ir_rw, nullptr, nullptr);
            } else {
              return ir_rw;
            }
          }
        }
      }
    }
  }
}

/// Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only).
[[nodiscard]] AlVal xa_be_x64_remap_callee_saved(auto ir, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_arity_m) {
  return xa_be_x64_remap_callee_saved_ex(
    ir,
    fr,
    clo_self_vids,
    has_fp_get_p,
    call_arity_m,
    nullptr
  );
}

/// Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
/// prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
[[nodiscard]] AlVal xa_be_x64_sw_pure_info(auto ins, auto allow_gsi_p) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{2}, ins)), al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{70}:
      {
        return al_cons(int64_t{0}, al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{10}:
      case int64_t{13}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{1}, ins)), int64_t{0});
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return al_cons((al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))), int64_t{0});
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      {
        const auto b = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons(b, b);
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{37}:
      {
        const auto db = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons((db | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))), db);
      }
      case int64_t{27}:
      case int64_t{163}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if (d == s) {
          return al_cons(int64_t{0}, al_shl(int64_t{1}, d));
        } else {
          return al_cons((al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s)), al_shl(int64_t{1}, d));
        }
      }
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{2}, ins)), al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{2}, ins)), al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return al_cons((al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))), al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{76}:
      {
        const auto db = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
        return al_cons((db | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))), db);
      }
      case int64_t{140}:
      {
        const auto b = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
        return al_cons(b, b);
      }
      case int64_t{145}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{3}, ins)), al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{150}:
      {
        if (al_truthy(allow_gsi_p)) {
          return al_cons(int64_t{0}, int64_t{0});
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
/// or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
[[nodiscard]] AlVal xa_be_x64_sw_pure_rw(auto ins, auto allow_gsi_p) {
  const auto pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p);
  if (al_is_null(pi)) {
    return int64_t{-1};
  } else {
    return (al_head(pi) | al_tail(pi));
  }
}

/// True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking.
[[nodiscard]] AlVal xa_be_x64_sw_cs_reg_p(auto r) {
  return ((r == int64_t{3}) ||
    (r == int64_t{12}) ||
    (r == int64_t{13}) ||
    (r == int64_t{14}) ||
    (r == int64_t{15}));
}

/// True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
/// a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
[[nodiscard]] AlVal xa_be_x64_sw_caller_src_p(auto r) {
  return ((r == int64_t{0}) ||
    (r == int64_t{1}) ||
    (r == int64_t{2}) ||
    (r == int64_t{6}) ||
    (r == int64_t{7}) ||
    (r == int64_t{8}) ||
    (r == int64_t{9}) ||
    (r == int64_t{10}));
}

/// Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`.
[[nodiscard]] AlVal xa_be_x64_sw_cs_reads_ok_p(auto rmask, auto cs_copy_m) {
  return ((((rmask & int64_t{8}) == int64_t{0}) || al_has(cs_copy_m, int64_t{3})) &&
    (((rmask & int64_t{4096}) == int64_t{0}) || al_has(cs_copy_m, int64_t{12})) &&
    (((rmask & int64_t{8192}) == int64_t{0}) || al_has(cs_copy_m, int64_t{13})) &&
    (((rmask & int64_t{16384}) == int64_t{0}) || al_has(cs_copy_m, int64_t{14})) &&
    (((rmask & int64_t{32768}) == int64_t{0}) || al_has(cs_copy_m, int64_t{15})));
}

/// Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`.
[[nodiscard]] AlVal xa_be_x64_sw_cs_srcs_unclob_p(auto rmask, auto cs_copy_m, auto written) {
  return ((((rmask & int64_t{8}) == int64_t{0}) ||
      ((written & al_shl(int64_t{1}, al_get(cs_copy_m, int64_t{3}))) == int64_t{0})) &&
    (((rmask & int64_t{4096}) == int64_t{0}) ||
      ((written & al_shl(int64_t{1}, al_get(cs_copy_m, int64_t{12}))) == int64_t{0})) &&
    (((rmask & int64_t{8192}) == int64_t{0}) ||
      ((written & al_shl(int64_t{1}, al_get(cs_copy_m, int64_t{13}))) == int64_t{0})) &&
    (((rmask & int64_t{16384}) == int64_t{0}) ||
      ((written & al_shl(int64_t{1}, al_get(cs_copy_m, int64_t{14}))) == int64_t{0})) &&
    (((rmask & int64_t{32768}) == int64_t{0}) ||
      ((written & al_shl(int64_t{1}, al_get(cs_copy_m, int64_t{15}))) == int64_t{0})));
}

/// Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
/// returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
[[nodiscard]] AlVal xa_be_x64_sw_subst_body(auto body, auto cs_copy_m, auto written, auto forbid_wm, auto allow_gsi_p, auto acc) {
  if (al_is_null(body)) {
    return al_list(true, al_reverse(acc), written);
  } else {
    const auto ins = al_head(body);
    const auto pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p);
    if (al_is_null(pi)) {
      return al_list(nullptr, nullptr, int64_t{0});
    } else {
      const auto rm = al_head(pi);
      const auto wm = al_tail(pi);
      if ((!((rm & int64_t{48}) == int64_t{0})) ||
        (!((wm & forbid_wm) == int64_t{0})) ||
        (!(al_truthy(xa_be_x64_sw_cs_reads_ok_p(rm, cs_copy_m)))) ||
        (!(al_truthy(xa_be_x64_sw_cs_srcs_unclob_p(rm, cs_copy_m, written))))) {
        return al_list(nullptr, nullptr, int64_t{0});
      } else {
        const auto rw = al_if((al_len(cs_copy_m) == int64_t{0}), [&]() { return ins; }, [&]() { return xa_be_x64_rcs_subst_ins(ins, cs_copy_m); });
        if (al_eq(rw, al_sym("drop"))) {
          return xa_be_x64_sw_subst_body(al_tail(body), cs_copy_m, written, forbid_wm, allow_gsi_p, acc);
        } else {
          return xa_be_x64_sw_subst_body(
            al_tail(body),
            cs_copy_m,
            (written | wm),
            forbid_wm,
            allow_gsi_p,
            al_cons(rw, acc)
          );
        }
      }
    }
  }
}

/// Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied.
// local
[[nodiscard]] AlVal xa_be_x64_sw_local_tails(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      return xa_be_x64_sw_local_tails(
        al_tail(xs),
        al_if(al_has(m, lbl), [&]() { return m; }, [&]() { return al_put(m, lbl, al_tail(xs)); })
      );
    } else {
      return xa_be_x64_sw_local_tails(al_tail(xs), m);
    }
  }
}

/// Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
/// absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
[[nodiscard]] AlVal xa_be_x64_sw_split_pro(auto xs, auto phase, auto pre_acc, auto pro_acc, auto nsp, auto spill_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = phase;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if ((op == int64_t{0}) ||
            al_equal(ins, sexp(int64_t{70}, int64_t{11}, int64_t{504})) ||
            al_equal(ins, sexp(int64_t{22}, int64_t{4}, int64_t{11})) ||
            al_equal(ins, sexp(int64_t{5}, "be", "rt_sb_stack_err"))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{0},
              al_cons(ins, pre_acc),
              pro_acc,
              nsp,
              spill_m
            );
          } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{1},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{1}:
        {
          if (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{2},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{2}:
        {
          if ((op == int64_t{20}) && al_is_int(al_nth(int64_t{1}, ins))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{3}:
        {
          if (((op == int64_t{18}) &&
              al_truthy([&]() -> AlVal {
                const auto r = al_nth(int64_t{1}, ins);
                return ((r == int64_t{3}) || (r == int64_t{14}) || (r == int64_t{15}));
              }())) ||
            al_equal(ins, sexp(int64_t{20}, int64_t{7}))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else if ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4})) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else {
            return xa_be_x64_sw_split_pro(xs, int64_t{4}, pre_acc, pro_acc, nsp, spill_m);
          }
        }
        case int64_t{4}:
        {
          if ((op == int64_t{3}) &&
            (al_nth(int64_t{1}, ins) == int64_t{5}) &&
            (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
            al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{3}, ins)))) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else if ((op == int64_t{142}) &&
            (al_nth(int64_t{1}, ins) == int64_t{5}) &&
            (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
            al_equal(al_nth(int64_t{3}, ins), int64_t{7})) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              nsp,
              spill_m
            );
          } else {
            return xa_be_x64_sw_split_pro(xs, int64_t{5}, pre_acc, pro_acc, nsp, spill_m);
          }
        }
        case int64_t{5}:
        {
          if ((nsp < int64_t{2}) &&
            (op == int64_t{3}) &&
            (al_nth(int64_t{1}, ins) == int64_t{5}) &&
            (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
            al_truthy([&]() -> AlVal {
              const auto r = al_nth(int64_t{3}, ins);
              return ((r == int64_t{0}) ||
                (r == int64_t{1}) ||
                (r == int64_t{2}) ||
                (r == int64_t{6}) ||
                (r == int64_t{7}) ||
                (r == int64_t{8}) ||
                (r == int64_t{9}));
            }())) {
            return xa_be_x64_sw_split_pro(
              al_tail(xs),
              int64_t{5},
              pre_acc,
              al_cons(ins, pro_acc),
              al_fx_add(nsp, int64_t{1}),
              (spill_m | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))
            );
          } else {
            return al_list(al_reverse(pre_acc), al_reverse(pro_acc), xs, spill_m);
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil.
[[nodiscard]] AlVal xa_be_x64_sw_parse_epi(auto xs, auto nrest) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((nrest < int64_t{5}) &&
    (al_head(al_head(xs)) == int64_t{2}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{5}) &&
    (al_nth(int64_t{3}, al_head(xs)) < int64_t{0}) &&
    al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, al_head(xs))))) {
    return xa_be_x64_sw_parse_epi(al_tail(xs), al_fx_add(nrest, int64_t{1}));
  } else if (al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs)))) {
    const auto tm = al_nth(int64_t{2}, xs);
    const auto top = al_head(tm);
    if (top == int64_t{21}) {
      return tm;
    } else if ((top == int64_t{7}) && (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, tm)))))) {
      return tm;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
/// When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
/// never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
[[nodiscard]] AlVal xa_be_x64_sw_parse_exit_body(auto xs, auto k, auto acc, auto allow_empty_tail_p) {
  const auto epi = xa_be_x64_sw_parse_epi(xs, int64_t{0});
  if (!al_is_null(epi)) {
    if (al_is_null(acc) && (al_head(epi) == int64_t{7}) && (!al_truthy(allow_empty_tail_p))) {
      return nullptr;
    } else {
      return al_cons(al_reverse(acc), epi);
    }
  } else if (al_is_null(xs) || (k >= int64_t{6})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto rw = xa_be_x64_sw_pure_rw(ins, true);
    const auto dm = xa_be_x64_rcs_def_mask(ins, nullptr);
    if ((rw >= int64_t{0}) &&
      ((rw & int64_t{48}) == int64_t{0}) &&
      ((dm & int64_t{61496}) == int64_t{0})) {
      return xa_be_x64_sw_parse_exit_body(
        al_tail(xs),
        al_fx_add(k, int64_t{1}),
        al_cons(ins, acc),
        allow_empty_tail_p
      );
    } else {
      return nullptr;
    }
  }
}

/// Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
/// Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
[[nodiscard]] AlVal xa_be_x64_sw_parse_split_exit(auto xs, auto k, auto acc, auto allow_empty_tail_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{5}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      const auto eb = xa_be_x64_sw_parse_exit_body(al_tail(xs), int64_t{0}, nullptr, allow_empty_tail_p);
      if (al_is_null(eb)) {
        return nullptr;
      } else {
        return al_list(
          al_sym("split"),
          al_reverse(acc),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          eb
        );
      }
    } else if (k >= int64_t{3}) {
      return nullptr;
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{48}) == int64_t{0}) &&
        ((al_tail(pi) & int64_t{61496}) == int64_t{0})) {
        return xa_be_x64_sw_parse_split_exit(
          al_tail(xs),
          al_fx_add(k, int64_t{1}),
          al_cons(ins, acc),
          allow_empty_tail_p
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
/// `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
[[nodiscard]] AlVal xa_be_x64_sw_prefix_cands(auto xs, auto cs_copy_m, auto forbid_wm, auto written, auto cand_m) {
  if (al_is_null(xs)) {
    return cand_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{5}) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return xa_be_x64_sw_prefix_cands(
          al_tail(xs),
          cs_copy_m,
          forbid_wm,
          written,
          al_put(al_if(al_is_null(cand_m), [&]() { return AlMap{}; }, [&]() { return cand_m; }), tgt, true)
        );
      } else {
        return cand_m;
      }
    } else if ((op == int64_t{1}) &&
      al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_sw_caller_src_p(al_nth(int64_t{2}, ins))) &&
      (!(al_has(cs_copy_m, al_nth(int64_t{1}, ins)))) &&
      ((written & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) {
      return xa_be_x64_sw_prefix_cands(
        al_tail(xs),
        al_put(cs_copy_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
        written,
        cand_m
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
      al_truthy(xa_be_x64_sw_caller_src_p(al_nth(int64_t{3}, ins))) &&
      ((written & al_shl(int64_t{1}, al_nth(int64_t{3}, ins))) == int64_t{0})) {
      return xa_be_x64_sw_prefix_cands(
        al_tail(xs),
        cs_copy_m,
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))),
        written,
        cand_m
      );
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{48}) == int64_t{0}) &&
        ((al_tail(pi) & forbid_wm) == int64_t{0}) &&
        al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_head(pi), cs_copy_m))) {
        return xa_be_x64_sw_prefix_cands(
          al_tail(xs),
          cs_copy_m,
          forbid_wm,
          (written | al_tail(pi)),
          cand_m
        );
      } else {
        return cand_m;
      }
    }
  }
}

/// True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
/// and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
[[nodiscard]] AlVal xa_be_x64_sw_trap_body_p(auto xs, auto k, auto r11_def_p) {
  if (al_is_null(xs) || (k < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{9}) {
      return al_and(
        xa_be_x64_gcd_noreturn_lbl_p(al_nth(int64_t{1}, ins)),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(xs)) && al_equal(al_head(al_tail(xs)), sexp(int64_t{75})));
        }
      );
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{18}) ||
      (op == int64_t{19}) ||
      (op == int64_t{20}) ||
      (op == int64_t{21}) ||
      (op == int64_t{53}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return nullptr;
    } else if (al_truthy(r11_def_p)) {
      return xa_be_x64_sw_trap_body_p(al_tail(xs), al_fx_sub(k, int64_t{1}), true);
    } else if ((((op == int64_t{4}) || (op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{70})) &&
        (al_nth(int64_t{1}, ins) == int64_t{11})) ||
      (((op == int64_t{1}) ||
          (op == int64_t{2}) ||
          (op == int64_t{14}) ||
          (op == int64_t{38}) ||
          (op == int64_t{135}) ||
          (op == int64_t{143}) ||
          (op == int64_t{245}) ||
          (op == int64_t{261})) &&
        (al_nth(int64_t{1}, ins) == int64_t{11}) &&
        (!(al_nth(int64_t{2}, ins) == int64_t{11}))) ||
      ((op == int64_t{163}) &&
        (al_nth(int64_t{1}, ins) == int64_t{11}) &&
        (al_nth(int64_t{2}, ins) == int64_t{11}))) {
      return xa_be_x64_sw_trap_body_p(al_tail(xs), al_fx_sub(k, int64_t{1}), true);
    } else {
      const auto gm = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((gm >= int64_t{0}) && ((gm & int64_t{2048}) == int64_t{0})) {
        return xa_be_x64_sw_trap_body_p(al_tail(xs), al_fx_sub(k, int64_t{1}), nullptr);
      } else {
        return nullptr;
      }
    }
  }
}

/// Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller).
[[nodiscard]] AlVal xa_be_x64_sw_collect_exits(auto xs, auto full_rest, auto cand_m, auto allow_empty_tail_p, auto allow_split_p, auto forbid_m, auto win64_p, auto tails, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{0}) && al_has(cand_m, al_nth(int64_t{1}, ins))) {
      const auto eb = xa_be_x64_sw_parse_exit_body(al_tail(xs), int64_t{0}, nullptr, allow_empty_tail_p);
      if (!al_is_null(eb)) {
        return xa_be_x64_sw_collect_exits(
          al_tail(xs),
          full_rest,
          cand_m,
          allow_empty_tail_p,
          allow_split_p,
          forbid_m,
          win64_p,
          tails,
          al_put(m, al_nth(int64_t{1}, ins), al_cons(al_sym("direct"), eb))
        );
      } else {
        const auto split = al_if(al_truthy(allow_split_p), [&]() { return xa_be_x64_sw_parse_split_exit(al_tail(xs), int64_t{0}, nullptr, allow_empty_tail_p); }, [&]() { return nullptr; });
        if (al_is_null(split)) {
          const auto index = al_if(al_is_null(tails), [&]() { return xa_be_x64_sw_local_tails(full_rest, AlMap{}); }, [&]() { return tails; });
          const auto lcfg = xa_be_x64_sw_parse_leaf_cfg(al_nth(int64_t{1}, ins), index, forbid_m, win64_p);
          const auto m1 = [&]() -> AlVal {
            if (!al_is_null(lcfg)) {
              return al_put(m, al_nth(int64_t{1}, ins), lcfg);
            } else if (al_truthy(allow_split_p) &&
              al_truthy(xa_be_x64_sw_trap_body_p(al_tail(xs), int64_t{16}, nullptr)) &&
              al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(xs), nullptr, int64_t{16}))) {
              return al_put(m, al_nth(int64_t{1}, ins), al_sym("trap"));
            } else {
              return m;
            }
          }();
          return xa_be_x64_sw_collect_exits(
            al_tail(xs),
            full_rest,
            cand_m,
            allow_empty_tail_p,
            allow_split_p,
            forbid_m,
            win64_p,
            index,
            m1
          );
        } else {
          const auto index = al_if(al_is_null(tails), [&]() { return xa_be_x64_sw_local_tails(full_rest, AlMap{}); }, [&]() { return tails; });
          const auto target = al_get(index, al_nth(int64_t{3}, split));
          const auto m1 = al_if(al_truthy(xa_be_x64_peep_flags_dead_next_p(target, nullptr, int64_t{16})), [&]() { return al_put(m, al_nth(int64_t{1}, ins), split); }, [&]() { return m; });
          return xa_be_x64_sw_collect_exits(
            al_tail(xs),
            full_rest,
            cand_m,
            allow_empty_tail_p,
            allow_split_p,
            forbid_m,
            win64_p,
            index,
            m1
          );
        }
      }
    } else {
      return xa_be_x64_sw_collect_exits(
        al_tail(xs),
        full_rest,
        cand_m,
        allow_empty_tail_p,
        allow_split_p,
        forbid_m,
        win64_p,
        tails,
        m
      );
    }
  }
}

/// Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
/// `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
/// cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
[[nodiscard]] AlVal xa_be_x64_sw_build_stub(auto spec, auto cs_copy_m, auto forbid_wm, auto sunk_movs, auto allow_empty_tail_p) {
  if (al_eq(al_head(spec), al_sym("leaf-cfg"))) {
    return spec;
  } else if (al_eq(al_head(spec), al_sym("direct"))) {
    const auto eb = al_tail(spec);
    const auto term = al_tail(eb);
    const auto sb = xa_be_x64_sw_subst_body(
      al_head(eb),
      cs_copy_m,
      int64_t{0},
      int64_t{61496},
      true,
      nullptr
    );
    if (al_truthy(al_nth(int64_t{0}, sb)) &&
      (al_truthy(allow_empty_tail_p) ||
        (!(al_head(term) == int64_t{7})) ||
        al_is_pair(al_nth(int64_t{1}, sb)))) {
      return al_list(al_sym("direct"), al_nth(int64_t{1}, sb), term);
    } else {
      return nullptr;
    }
  } else {
    const auto chk_body = al_nth(int64_t{1}, spec);
    const auto cc2 = al_nth(int64_t{2}, spec);
    const auto lfrm = al_nth(int64_t{3}, spec);
    const auto eb = al_nth(int64_t{4}, spec);
    const auto term = al_tail(eb);
    const auto sb1 = xa_be_x64_sw_subst_body(chk_body, cs_copy_m, int64_t{0}, forbid_wm, nullptr, nullptr);
    if (!(al_truthy(al_nth(int64_t{0}, sb1)))) {
      return nullptr;
    } else {
      const auto sb2 = xa_be_x64_sw_subst_body(
        al_head(eb),
        cs_copy_m,
        al_nth(int64_t{2}, sb1),
        int64_t{61496},
        true,
        nullptr
      );
      if (al_truthy(al_nth(int64_t{0}, sb2)) &&
        (al_truthy(allow_empty_tail_p) ||
          (!(al_head(term) == int64_t{7})) ||
          al_is_pair(al_nth(int64_t{1}, sb2)))) {
        return al_list(
          al_sym("split"),
          al_nth(int64_t{1}, sb1),
          cc2,
          lfrm,
          al_nth(int64_t{1}, sb2),
          term,
          al_reverse(sunk_movs),
          cs_copy_m
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
/// `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
[[nodiscard]] AlVal xa_be_x64_sw_scan_prefix(auto xs, auto clean_exits, auto cs_copy_m, auto sunk_movs, auto forbid_wm, auto written, auto allow_et, auto pfx_acc, auto best) {
  if (al_is_null(xs)) {
    return best;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (op == int64_t{5}) {
      const auto lex = al_nth(int64_t{2}, ins);
      const auto spec = al_if(al_has(clean_exits, lex), [&]() { return al_get(clean_exits, lex); }, [&]() { return nullptr; });
      if (al_eq(spec, al_sym("trap"))) {
        return xa_be_x64_sw_scan_prefix(
          r1,
          clean_exits,
          cs_copy_m,
          sunk_movs,
          forbid_wm,
          written,
          allow_et,
          al_cons(al_list(al_sym("sw-trap"), al_nth(int64_t{1}, ins), lex, al_reverse(sunk_movs)), pfx_acc),
          best
        );
      } else if (al_is_null(spec)) {
        return best;
      } else {
        const auto built = xa_be_x64_sw_build_stub(spec, cs_copy_m, forbid_wm, sunk_movs, allow_et);
        if (al_is_null(built)) {
          return best;
        } else {
          const auto pfx1 = al_cons(al_list(al_sym("sw-br"), al_nth(int64_t{1}, ins), lex, built), pfx_acc);
          const auto nbest = al_if(al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, nullptr, int64_t{16})), [&]() { return al_list(pfx1, r1, al_reverse(sunk_movs)); }, [&]() { return best; });
          return xa_be_x64_sw_scan_prefix(
            r1,
            clean_exits,
            cs_copy_m,
            sunk_movs,
            forbid_wm,
            written,
            allow_et,
            pfx1,
            nbest
          );
        }
      }
    } else if ((op == int64_t{1}) &&
      al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_sw_caller_src_p(al_nth(int64_t{2}, ins))) &&
      (!(al_has(cs_copy_m, al_nth(int64_t{1}, ins)))) &&
      ((written & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) {
      return xa_be_x64_sw_scan_prefix(
        r1,
        clean_exits,
        al_put(cs_copy_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        al_cons(ins, sunk_movs),
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
        written,
        allow_et,
        pfx_acc,
        best
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
      al_truthy(xa_be_x64_sw_caller_src_p(al_nth(int64_t{3}, ins))) &&
      ((written & al_shl(int64_t{1}, al_nth(int64_t{3}, ins))) == int64_t{0})) {
      return xa_be_x64_sw_scan_prefix(
        r1,
        clean_exits,
        cs_copy_m,
        al_cons(ins, sunk_movs),
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))),
        written,
        allow_et,
        pfx_acc,
        best
      );
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{48}) == int64_t{0}) &&
        ((al_tail(pi) & forbid_wm) == int64_t{0}) &&
        al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_head(pi), cs_copy_m))) {
        const auto rw = al_if((al_len(cs_copy_m) == int64_t{0}), [&]() { return ins; }, [&]() { return xa_be_x64_rcs_subst_ins(ins, cs_copy_m); });
        return xa_be_x64_sw_scan_prefix(
          r1,
          clean_exits,
          cs_copy_m,
          sunk_movs,
          forbid_wm,
          (written | al_tail(pi)),
          allow_et,
          al_if(al_eq(rw, al_sym("drop")), [&]() { return pfx_acc; }, [&]() { return al_cons(rw, pfx_acc); }),
          best
        );
      } else {
        return best;
      }
    }
  }
}

/// Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1.
[[nodiscard]] AlVal xa_be_x64_sw_arg_reg_idx(auto r) {
  const auto xar_case_k = r;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{7}:
      {
        return int64_t{0};
      }
      case int64_t{6}:
      {
        return int64_t{1};
      }
      case int64_t{2}:
      {
        return int64_t{2};
      }
      case int64_t{1}:
      {
        return int64_t{3};
      }
      case int64_t{8}:
      {
        return int64_t{4};
      }
      case int64_t{9}:
      {
        return int64_t{5};
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`.
[[nodiscard]] AlVal xa_be_x64_sw_val_param_map(auto params, auto gidx, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    const auto pty = xa_air_v_param_type(al_head(params));
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_x64_sw_val_param_map(al_tail(params), gidx, m);
    } else {
      return xa_be_x64_sw_val_param_map(
        al_tail(params),
        al_fx_add(gidx, int64_t{1}),
        al_put(m, gidx, al_equal(al_str(pty), "val"))
      );
    }
  }
}

/// Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
/// a distinct SysV GPR `"val"` parameter).
[[nodiscard]] AlVal xa_be_x64_sw_save_args(auto ks, auto cs_map, auto vp_m, auto seen, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto ar = al_get(cs_map, al_head(ks));
    const auto gi = xa_be_x64_sw_arg_reg_idx(ar);
    if ((gi >= int64_t{0}) && al_eq(al_get(vp_m, gi), true) && (!(al_has(seen, ar)))) {
      return xa_be_x64_sw_save_args(
        al_tail(ks),
        cs_map,
        vp_m,
        al_put(seen, ar, true),
        al_cons(ar, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Compute the 16-bit register bitmask for a list of hardware GPR ids.
[[nodiscard]] AlVal xa_be_x64_sw_args_mask(auto rs, auto m) {
  if (al_is_null(rs)) {
    return m;
  } else {
    return xa_be_x64_sw_args_mask(al_tail(rs), (m | al_shl(int64_t{1}, al_head(rs))));
  }
}

/// Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1.
[[nodiscard]] AlVal xa_be_x64_sw_pro_hdr(auto pro) {
  if (al_is_null(pro)) {
    return int64_t{-1};
  } else if (al_head(al_head(pro)) == int64_t{20}) {
    return al_nth(int64_t{1}, al_head(pro));
  } else {
    return xa_be_x64_sw_pro_hdr(al_tail(pro));
  }
}

/// Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil.
[[nodiscard]] AlVal xa_be_x64_sw_find_lbl(auto xs, auto lbl, auto idx) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{0}) && al_equal(al_nth(int64_t{1}, al_head(xs)), lbl)) {
    return al_cons(al_fx_add(idx, int64_t{1}), al_tail(xs));
  } else {
    return xa_be_x64_sw_find_lbl(al_tail(xs), lbl, al_fx_add(idx, int64_t{1}));
  }
}

/// Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes).
[[nodiscard]] AlVal xa_be_x64_blk_has_mv_dst_p(auto insts, auto i, auto n, auto use_cnt_m) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    if (al_truthy(xa_air_v_any_call_op_p(xa_air_inst_op(ins))) &&
      al_truthy([&]() -> AlVal {
        const auto dsts = xa_air_inst_dsts(ins);
        return (xa_list_len(al_if(al_is_null(use_cnt_m), [&]() { return dsts; }, [&]() { return xa_be_x64_mv_live_dsts(dsts, use_cnt_m); })) > int64_t{1});
      }())) {
      return true;
    } else {
      return xa_be_x64_blk_has_mv_dst_p(insts, al_fx_add(i, int64_t{1}), n, use_cnt_m);
    }
  }
}

/// Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive).
[[nodiscard]] AlVal xa_be_x64_fn_has_mv_call_loop(auto blks, auto i, auto n, auto use_cnt_m) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    return xa_be_x64_blk_has_mv_dst_p(insts, int64_t{0}, xa_air_v_ninsts(insts), use_cnt_m);
  }())) {
    return true;
  } else {
    return xa_be_x64_fn_has_mv_call_loop(blks, al_fx_add(i, int64_t{1}), n, use_cnt_m);
  }
}

/// Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`).
[[nodiscard]] AlVal xa_be_x64_ir_reads_mv_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{70}) && (al_nth(int64_t{2}, al_head(xs)) == int64_t{224})) {
    return true;
  } else {
    return xa_be_x64_ir_reads_mv_p(al_tail(xs));
  }
}

/// True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
/// (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
/// never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
[[nodiscard]] AlVal xa_be_x64_sw_fc_callee_ok_p(auto tgt, auto sv_m, auto no_mv_rx_p) {
  return al_and(
    (!(al_equal(tgt, "rt_cmp"))),
    [&]() -> AlVal {
      return al_or(
        ((!al_is_null(sv_m)) && al_has(sv_m, tgt)),
        [&]() -> AlVal {
          return al_or(
            xa_be_x64_peep_rt_sv_p(tgt),
            [&]() -> AlVal {
              return al_and(no_mv_rx_p, [&]() -> AlVal { return xa_be_x64_mv_user_call_p(tgt); });
            }
          );
        }
      );
    }
  );
}

/// Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
/// or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
[[nodiscard]] AlVal xa_be_x64_sw_fc_setup(auto xs, auto idx, auto k, auto cs_map, auto sv_m, auto no_mv_rx_p, auto written_m, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{9}) &&
      al_truthy(xa_be_x64_sw_fc_callee_ok_p(al_nth(int64_t{1}, ins), sv_m, no_mv_rx_p))) {
      return al_list(
        al_reverse(acc),
        al_nth(int64_t{1}, ins),
        al_fx_add(idx, int64_t{1}),
        al_tail(xs)
      );
    } else if ((k >= int64_t{4}) || (op == int64_t{76}) || (op == int64_t{140})) {
      return nullptr;
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{48}) == int64_t{0}) &&
        ((al_tail(pi) & int64_t{61496}) == int64_t{0}) &&
        al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_head(pi), cs_map))) {
        const auto rw = xa_be_x64_rcs_subst_ins(ins, cs_map);
        if (al_eq(rw, al_sym("drop"))) {
          return xa_be_x64_sw_fc_setup(
            al_tail(xs),
            al_fx_add(idx, int64_t{1}),
            al_fx_add(k, int64_t{1}),
            cs_map,
            sv_m,
            no_mv_rx_p,
            written_m,
            acc
          );
        } else {
          const auto rpi = xa_be_x64_sw_pure_info(rw, nullptr);
          if ((!al_is_null(rpi)) && ((al_head(rpi) & written_m) == int64_t{0})) {
            return xa_be_x64_sw_fc_setup(
              al_tail(xs),
              al_fx_add(idx, int64_t{1}),
              al_fx_add(k, int64_t{1}),
              cs_map,
              sv_m,
              no_mv_rx_p,
              (written_m | al_tail(rpi)),
              al_cons(rw, acc)
            );
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
/// at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
[[nodiscard]] AlVal xa_be_x64_sw_fc_check(auto xs, auto idx, auto k, auto save_args_m, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{5}) &&
      (k > int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(xs), nullptr, int64_t{12}))) {
      return al_list(
        al_reverse(acc),
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_fx_add(idx, int64_t{1}),
        al_tail(xs)
      );
    } else if (k >= int64_t{4}) {
      return nullptr;
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        (((al_head(pi) | al_tail(pi)) & int64_t{61496}) == int64_t{0}) &&
        ((al_tail(pi) & save_args_m) == int64_t{0})) {
        return xa_be_x64_sw_fc_check(
          al_tail(xs),
          al_fx_add(idx, int64_t{1}),
          al_fx_add(k, int64_t{1}),
          save_args_m,
          al_cons(ins, acc)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
/// where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
[[nodiscard]] AlVal xa_be_x64_sw_parse_fast_call(auto rem, auto lcont, auto cs_map, auto sv_m, auto no_mv_rx_p, auto save_args_m) {
  const auto found = xa_be_x64_sw_find_lbl(rem, lcont, int64_t{0});
  if (al_is_null(found)) {
    return nullptr;
  } else {
    const auto su = xa_be_x64_sw_fc_setup(
      al_tail(found),
      al_head(found),
      int64_t{0},
      cs_map,
      sv_m,
      no_mv_rx_p,
      int64_t{0},
      nullptr
    );
    if (al_is_null(su)) {
      return nullptr;
    } else {
      const auto ck = xa_be_x64_sw_fc_check(
        al_nth(int64_t{3}, su),
        al_nth(int64_t{2}, su),
        int64_t{0},
        save_args_m,
        nullptr
      );
      if (al_is_null(ck)) {
        return nullptr;
      } else {
        const auto ret_found = xa_be_x64_sw_find_lbl(rem, al_nth(int64_t{2}, ck), int64_t{0});
        if (al_is_null(ret_found)) {
          return nullptr;
        } else {
          const auto eb = xa_be_x64_sw_parse_exit_body(al_tail(ret_found), int64_t{0}, nullptr, nullptr);
          if ((!al_is_null(eb)) && (al_head(al_tail(eb)) == int64_t{21})) {
            const auto sb = xa_be_x64_sw_subst_body(al_head(eb), AlMap{}, int64_t{0}, int64_t{61496}, true, nullptr);
            if (al_truthy(al_nth(int64_t{0}, sb))) {
              return al_list(
                al_nth(int64_t{0}, su),
                al_nth(int64_t{1}, su),
                al_nth(int64_t{0}, ck),
                al_nth(int64_t{1}, ck),
                al_nth(int64_t{1}, sb),
                al_nth(int64_t{3}, ck)
              );
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack.
[[nodiscard]] AlVal xa_be_x64_sw_push_args(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    return xa_be_x64_sw_push_args(al_tail(args), al_cons(al_list(int64_t{18}, al_head(args)), acc));
  }
}

/// Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety.
// local
[[nodiscard]] AlVal xa_be_x64_sw_sunk_spill_m(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto x = al_head(xs);
    return xa_be_x64_sw_sunk_spill_m(
      al_tail(xs),
      al_if((al_head(x) == int64_t{3}), [&]() { return (m | al_shl(int64_t{1}, al_nth(int64_t{3}, x))); }, [&]() { return m; })
    );
  }
}

/// Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path.
[[nodiscard]] AlVal xa_be_x64_sw_reload_args(auto args, auto idx, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    return xa_be_x64_sw_reload_args(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_list(
        int64_t{2},
        al_head(args),
        int64_t{5},
        al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, idx))
      ), acc)
    );
  }
}

/// Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`.
[[nodiscard]] AlVal xa_be_x64_sw_inject_lbls(auto xs, auto idx, auto inj_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto lbl = al_get(inj_m, idx);
    return xa_be_x64_sw_inject_lbls(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      inj_m,
      al_cons(al_head(xs), al_if(al_is_null(lbl), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{0}, lbl), acc); }))
    );
  }
}

/// Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
/// registers to save in `.Lswm_` or nil when ineligible.
[[nodiscard]] AlVal xa_be_x64_sw_mini_save_args(auto cs_copy_m, auto air_l_fn, auto fr, auto pro, auto spill_m) {
  if ((!al_is_null(air_l_fn)) &&
    al_truthy(xa_be_x64_fr_counted_p(fr)) &&
    (al_len(cs_copy_m) > int64_t{0}) &&
    (al_len(cs_copy_m) == xa_list_len(xa_be_x64_fr_saved_roots(fr)))) {
    const auto vp_m = xa_be_x64_sw_val_param_map(xa_air_fn_params(air_l_fn), int64_t{0}, AlMap{});
    const auto sa = xa_be_x64_sw_save_args(al_map_keys(cs_copy_m), cs_copy_m, vp_m, AlMap{}, nullptr);
    const auto ka = al_if(al_is_null(sa), [&]() { return int64_t{0}; }, [&]() { return xa_list_len(sa); });
    const auto nt = xa_be_x64_fr_n_tot(fr);
    const auto ph = xa_be_x64_sw_pro_hdr(pro);
    if ((ka > int64_t{0}) &&
      ((spill_m & (int64_t{65535} ^ xa_be_x64_sw_args_mask(sa, int64_t{0}))) == int64_t{0}) &&
      (((ka == nt) && (ph == nt)) || ((ka < nt) && (ph >= int64_t{0}) && (ph < nt)))) {
      return sa;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_drop_mvclr(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), sexp(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return xa_be_x64_sw_drop_mvclr(al_tail(xs), acc);
  } else {
    return xa_be_x64_sw_drop_mvclr(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
/// prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
[[nodiscard]] AlVal xa_be_x64_sw_rewrite_pfx(auto xs, auto pro, auto rem, auto air_l_fn, auto fr, auto spill_m, auto sv_m, auto use_cnt_m, auto stub_lbl_m, auto inj_m, auto cmod, auto pfx_acc, auto stubs_acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(pfx_acc), al_reverse(stubs_acc), inj_m, cmod);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("sw-trap"))) {
      const auto cc = al_nth(int64_t{1}, ins);
      const auto ltrap = al_nth(int64_t{2}, ins);
      const auto smovs = al_nth(int64_t{3}, ins);
      const auto tkey = al_cons(ltrap, xa_list_len(smovs));
      if (al_has(stub_lbl_m, tkey)) {
        return xa_be_x64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem,
          air_l_fn,
          fr,
          spill_m,
          sv_m,
          use_cnt_m,
          stub_lbl_m,
          inj_m,
          cmod,
          al_cons(al_list(int64_t{5}, cc, al_get(stub_lbl_m, tkey)), pfx_acc),
          stubs_acc
        );
      } else {
        const auto lp = xa_cmod_label(".Lswp_", cmod);
        const auto plbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        const auto st1 = al_cons(al_list(int64_t{7}, ltrap), xa_rev_prepend(
          smovs,
          xa_rev_prepend(pro, al_cons(al_list(int64_t{0}, plbl), stubs_acc))
        ));
        return xa_be_x64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem,
          air_l_fn,
          fr,
          spill_m,
          sv_m,
          use_cnt_m,
          al_put(stub_lbl_m, tkey, plbl),
          inj_m,
          cmod1,
          al_cons(al_list(int64_t{5}, cc, plbl), pfx_acc),
          st1
        );
      }
    } else if (al_eq(al_head(ins), al_sym("sw-br"))) {
      const auto cc = al_nth(int64_t{1}, ins);
      const auto lex = al_nth(int64_t{2}, ins);
      const auto built = al_nth(int64_t{3}, ins);
      if (al_eq(al_head(built), al_sym("direct")) &&
        al_has(stub_lbl_m, lex) &&
        al_equal(al_tail(al_get(stub_lbl_m, lex)), built)) {
        return xa_be_x64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem,
          air_l_fn,
          fr,
          spill_m,
          sv_m,
          use_cnt_m,
          stub_lbl_m,
          inj_m,
          cmod,
          al_cons(al_list(int64_t{5}, cc, al_head(al_get(stub_lbl_m, lex))), pfx_acc),
          stubs_acc
        );
      } else {
        const auto lp = xa_cmod_label(".Lsw_", cmod);
        const auto slbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        if (al_eq(al_head(built), al_sym("leaf-cfg"))) {
          const auto er = xa_be_x64_sw_emit_leaf_cfg(built, slbl, cmod1, stubs_acc);
          return xa_be_x64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem,
            air_l_fn,
            fr,
            spill_m,
            sv_m,
            use_cnt_m,
            stub_lbl_m,
            inj_m,
            al_tail(er),
            al_cons(al_list(int64_t{5}, cc, slbl), pfx_acc),
            al_head(er)
          );
        } else if (al_eq(al_head(built), al_sym("direct"))) {
          const auto st1 = al_cons(al_nth(int64_t{2}, built), xa_rev_prepend(al_nth(int64_t{1}, built), al_cons(al_list(int64_t{0}, slbl), stubs_acc)));
          return xa_be_x64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem,
            air_l_fn,
            fr,
            spill_m,
            sv_m,
            use_cnt_m,
            al_put(stub_lbl_m, lex, al_cons(slbl, built)),
            inj_m,
            cmod1,
            al_cons(al_list(int64_t{5}, cc, slbl), pfx_acc),
            st1
          );
        } else {
          const auto cs_copy_m = al_nth(int64_t{7}, built);
          const auto save_args = xa_be_x64_sw_mini_save_args(
            cs_copy_m,
            air_l_fn,
            fr,
            pro,
            xa_be_x64_sw_sunk_spill_m(al_nth(int64_t{6}, built), spill_m)
          );
          const auto no_mv_rx_p = al_and(
            al_is_pair(save_args),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(air_l_fn)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto blks = xa_air_fn_blocks(air_l_fn);
                      return (!(al_truthy(xa_be_x64_fn_has_mv_call_loop(blks, int64_t{0}, xa_air_v_nblks(blks), use_cnt_m))));
                    }(),
                    [&]() -> AlVal {
                      return (!al_truthy(xa_be_x64_ir_reads_mv_p(rem)));
                    }
                  );
                }
              );
            }
          );
          const auto fc = [&]() -> AlVal {
            if (al_is_pair(save_args)) {
              return xa_be_x64_sw_parse_fast_call(
                rem,
                al_nth(int64_t{3}, built),
                cs_copy_m,
                sv_m,
                no_mv_rx_p,
                xa_be_x64_sw_args_mask(save_args, int64_t{0})
              );
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(fc)) {
            const auto k_args = xa_list_len(save_args);
            const auto lm_p = xa_cmod_label(".Lswm_", cmod1);
            const auto mlbl = al_head(lm_p);
            const auto lp2 = xa_cmod_label(".Lswp_", al_tail(lm_p));
            const auto plbl = al_head(lp2);
            const auto slow_i = al_nth(int64_t{5}, fc);
            const auto has_si = al_has(inj_m, slow_i);
            const auto ls_p = al_if(al_truthy(has_si), [&]() { return al_cons(al_get(inj_m, slow_i), al_tail(lp2)); }, [&]() { return xa_cmod_label(".Lsws_", al_tail(lp2)); });
            const auto slbl2 = al_head(ls_p);
            const auto cmod2 = al_tail(ls_p);
            const auto inj1 = al_if(al_truthy(has_si), [&]() { return inj_m; }, [&]() { return al_put(inj_m, slow_i, slbl2); });
            const auto st1 = al_cons(al_nth(int64_t{5}, built), xa_rev_prepend(
              al_nth(int64_t{4}, built),
              al_cons(al_list(int64_t{5}, al_nth(int64_t{2}, built), mlbl), xa_rev_prepend(al_nth(int64_t{1}, built), al_cons(al_list(int64_t{0}, slbl), stubs_acc)))
            ));
            const auto a0 = al_cons(al_list(int64_t{20}, k_args), al_cons(sexp(int64_t{1}, int64_t{5}, int64_t{4}), al_cons(sexp(int64_t{18}, int64_t{5}), al_cons(al_list(int64_t{0}, mlbl), st1))));
            const auto a1 = xa_be_x64_sw_push_args(save_args, a0);
            const auto a2 = al_if(((k_args & int64_t{1}) == int64_t{0}), [&]() { return al_cons(sexp(int64_t{12}, int64_t{4}, int64_t{8}), a1); }, [&]() { return a1; });
            const auto a3 = al_cons(al_list(int64_t{9}, al_nth(int64_t{1}, fc)), xa_rev_prepend(al_nth(int64_t{0}, fc), a2));
            const auto a4 = al_cons(al_list(int64_t{5}, xa_be_x64_invert_cc(al_nth(int64_t{3}, fc)), plbl), xa_rev_prepend(al_nth(int64_t{2}, fc), a3));
            const auto fc_sv_p = al_or(
              xa_be_x64_peep_rt_sv_p(al_nth(int64_t{1}, fc)),
              [&]() -> AlVal {
                return ((!al_is_null(sv_m)) && al_has(sv_m, al_nth(int64_t{1}, fc)));
              }
            );
            const auto ret_body = al_if(al_truthy(fc_sv_p), [&]() { return xa_be_x64_sw_drop_mvclr(al_nth(int64_t{4}, fc), nullptr); }, [&]() { return al_nth(int64_t{4}, fc); });
            const auto a5 = al_cons(sexp(int64_t{21}), al_cons(sexp(int64_t{19}, int64_t{5}), al_cons(sexp(int64_t{1}, int64_t{4}, int64_t{5}), xa_rev_prepend(ret_body, a4))));
            const auto a6 = xa_be_x64_sw_reload_args(save_args, int64_t{0}, al_cons(al_list(int64_t{0}, plbl), a5));
            const auto a7 = al_cons(al_list(int64_t{7}, slbl2), xa_rev_prepend(
              al_nth(int64_t{6}, built),
              xa_rev_prepend(
                pro,
                al_cons(sexp(int64_t{19}, int64_t{5}), al_cons(sexp(int64_t{1}, int64_t{4}, int64_t{5}), a6))
              )
            ));
            return xa_be_x64_sw_rewrite_pfx(
              al_tail(xs),
              pro,
              rem,
              air_l_fn,
              fr,
              spill_m,
              sv_m,
              use_cnt_m,
              stub_lbl_m,
              inj1,
              cmod2,
              al_cons(al_list(int64_t{5}, cc, slbl), pfx_acc),
              a7
            );
          } else {
            const auto lp2 = xa_cmod_label(".Lswp_", cmod1);
            const auto plbl = al_head(lp2);
            const auto cmod2 = al_tail(lp2);
            const auto st1 = al_cons(al_nth(int64_t{5}, built), xa_rev_prepend(
              al_nth(int64_t{4}, built),
              al_cons(al_list(int64_t{5}, al_nth(int64_t{2}, built), plbl), xa_rev_prepend(al_nth(int64_t{1}, built), al_cons(al_list(int64_t{0}, slbl), stubs_acc)))
            ));
            const auto st2 = al_cons(al_list(int64_t{7}, al_nth(int64_t{3}, built)), xa_rev_prepend(
              al_nth(int64_t{6}, built),
              xa_rev_prepend(pro, al_cons(al_list(int64_t{0}, plbl), st1))
            ));
            return xa_be_x64_sw_rewrite_pfx(
              al_tail(xs),
              pro,
              rem,
              air_l_fn,
              fr,
              spill_m,
              sv_m,
              use_cnt_m,
              stub_lbl_m,
              inj_m,
              cmod2,
              al_cons(al_list(int64_t{5}, cc, slbl), pfx_acc),
              st2
            );
          }
        }
      }
    } else {
      return xa_be_x64_sw_rewrite_pfx(
        al_tail(xs),
        pro,
        rem,
        air_l_fn,
        fr,
        spill_m,
        sv_m,
        use_cnt_m,
        stub_lbl_m,
        inj_m,
        cmod,
        al_cons(ins, pfx_acc),
        stubs_acc
      );
    }
  }
}

/// Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
/// (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
/// while preserving the original framed loop for self-tail-recursion.
// local
[[nodiscard]] AlVal xa_be_x64_sw_rl_peel_cs(auto xs, auto cs_m, auto sunk, auto forbid_wm) {
  if (al_is_null(xs)) {
    return al_list(cs_m, al_reverse(sunk), forbid_wm, xs);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{1}) &&
      al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_sw_caller_src_p(al_nth(int64_t{2}, ins))) &&
      (!(al_has(cs_m, al_nth(int64_t{1}, ins)))) &&
      ((forbid_wm & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) {
      return xa_be_x64_sw_rl_peel_cs(
        al_tail(xs),
        al_put(cs_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        al_cons(ins, sunk),
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))
      );
    } else {
      return al_list(cs_m, al_reverse(sunk), forbid_wm, xs);
    }
  }
}

/// Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
/// Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_sw_rl_scan(auto xs, auto cs_m, auto forbid_wm, auto left, auto in_lbls, auto acc) {
  if (al_is_null(xs) || (left <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{7}) &&
      al_is_pair(al_tail(xs)) &&
      (al_head(al_head(al_tail(xs))) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(al_tail(xs)))))) {
      return al_list(
        al_reverse(al_cons(ins, acc)),
        in_lbls,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{1}, al_head(al_tail(xs))),
        al_tail(xs)
      );
    } else if (op == int64_t{0}) {
      if (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))) {
        return nullptr;
      } else {
        return xa_be_x64_sw_rl_scan(
          al_tail(xs),
          cs_m,
          forbid_wm,
          al_fx_sub(left, int64_t{1}),
          al_put(in_lbls, al_nth(int64_t{1}, ins), true),
          al_cons(ins, acc)
        );
      }
    } else if ((op == int64_t{51}) || (op == int64_t{5}) || (op == int64_t{7})) {
      if ((!(op == int64_t{51})) &&
        (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_if((op == int64_t{5}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); })))))) {
        return nullptr;
      } else {
        return xa_be_x64_sw_rl_scan(
          al_tail(xs),
          cs_m,
          forbid_wm,
          al_fx_sub(left, int64_t{1}),
          in_lbls,
          al_cons(ins, acc)
        );
      }
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{48}) == int64_t{0}) &&
        ((al_tail(pi) & forbid_wm) == int64_t{0}) &&
        al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_head(pi), cs_m))) {
        const auto rw = xa_be_x64_rcs_subst_ins(ins, cs_m);
        return xa_be_x64_sw_rl_scan(
          al_tail(xs),
          cs_m,
          forbid_wm,
          al_fx_sub(left, int64_t{1}),
          in_lbls,
          al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge).
// local
[[nodiscard]] AlVal xa_be_x64_sw_rl_tgts_ok(auto xs, auto in_lbls, auto ret_lbl, auto slow_lbl, auto seen_lbls, auto has_back) {
  if (al_is_null(xs)) {
    return has_back;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return xa_be_x64_sw_rl_tgts_ok(
        al_tail(xs),
        in_lbls,
        ret_lbl,
        slow_lbl,
        al_put(seen_lbls, al_nth(int64_t{1}, ins), true),
        has_back
      );
    } else if ((op == int64_t{5}) || (op == int64_t{7})) {
      const auto tgt = al_if((op == int64_t{5}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
      if (al_has(in_lbls, tgt)) {
        return xa_be_x64_sw_rl_tgts_ok(
          al_tail(xs),
          in_lbls,
          ret_lbl,
          slow_lbl,
          seen_lbls,
          al_or(has_back, [&]() -> AlVal { return al_has(seen_lbls, tgt); })
        );
      } else if (al_equal(tgt, ret_lbl) || al_equal(tgt, slow_lbl)) {
        return xa_be_x64_sw_rl_tgts_ok(al_tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back);
      } else {
        return nullptr;
      }
    } else {
      return xa_be_x64_sw_rl_tgts_ok(al_tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back);
    }
  }
}

/// Allocate fresh `.Lswl_` clone labels for all labels in `ks`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_rl_fresh_lbls(auto ks, auto m, auto cmod) {
  if (al_is_null(ks)) {
    return al_cons(m, cmod);
  } else {
    const auto lp = xa_cmod_label(".Lswl_", cmod);
    return xa_be_x64_sw_rl_fresh_lbls(
      al_tail(ks),
      al_put(m, al_head(ks), al_head(lp)),
      al_tail(lp)
    );
  }
}

/// Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`).
// local
[[nodiscard]] AlVal xa_be_x64_sw_rl_ren(auto xs, auto lmap, auto ret_lbl, auto rlbl, auto slow_lbl, auto slbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ni = [&]() -> AlVal {
      if (op == int64_t{0}) {
        return al_list(int64_t{0}, al_get(lmap, al_nth(int64_t{1}, ins)));
      } else if (op == int64_t{5}) {
        const auto t0 = al_nth(int64_t{2}, ins);
        return al_list(
          int64_t{5},
          al_nth(int64_t{1}, ins),
          [&]() -> AlVal {
            if (al_has(lmap, t0)) {
              return al_get(lmap, t0);
            } else if (al_equal(t0, ret_lbl)) {
              return rlbl;
            } else {
              return slbl;
            }
          }()
        );
      } else if (op == int64_t{7}) {
        const auto t0 = al_nth(int64_t{1}, ins);
        return al_list(
          int64_t{7},
          [&]() -> AlVal {
            if (al_has(lmap, t0)) {
              return al_get(lmap, t0);
            } else if (al_equal(t0, ret_lbl)) {
              return rlbl;
            } else {
              return slbl;
            }
          }()
        );
      } else {
        return ins;
      }
    }();
    return xa_be_x64_sw_rl_ren(al_tail(xs), lmap, ret_lbl, rlbl, slow_lbl, slbl, al_cons(ni, acc));
  }
}

/// True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75).
// local
[[nodiscard]] AlVal xa_be_x64_sw_cold_err_trap_p(auto xs, auto calls) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{75}) && (calls >= int64_t{1})) {
      return true;
    } else if ((op == int64_t{9}) &&
      (calls < int64_t{2}) &&
      al_is_str(al_nth(int64_t{1}, ins)) &&
      (!(al_equal(al_nth(int64_t{1}, ins), "rt_err_i64_msg"))) &&
      (al_string_eq_at(al_nth(int64_t{1}, ins), int64_t{0}, "rt_err_") ||
        al_string_eq_at(al_nth(int64_t{1}, ins), int64_t{0}, "rt_prim_"))) {
      return xa_be_x64_sw_cold_err_trap_p(al_tail(xs), al_fx_add(calls, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
/// the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
/// callee-saved spills) off early-returning leaf calls.
// local
[[nodiscard]] AlVal xa_be_x64_sw_readloop_ret(auto ir, auto pre_pro, auto pro, auto rest, [[maybe_unused]] auto fr, auto spill_m, auto cmod) {
  if (al_is_null(cmod) || al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
    return al_cons(ir, cmod);
  } else {
    const auto forbid0 = (int64_t{61496} | spill_m);
    const auto pr = xa_be_x64_sw_rl_peel_cs(rest, AlMap{}, nullptr, forbid0);
    const auto cs_m = al_nth(int64_t{0}, pr);
    const auto sunk = al_nth(int64_t{1}, pr);
    const auto forbid1 = al_nth(int64_t{2}, pr);
    const auto after_cs = al_nth(int64_t{3}, pr);
    if (al_len(cs_m) == int64_t{0}) {
      return al_cons(ir, cmod);
    } else {
      const auto sc = xa_be_x64_sw_rl_scan(after_cs, cs_m, forbid1, int64_t{24}, AlMap{}, nullptr);
      if (al_is_null(sc)) {
        return al_cons(ir, cmod);
      } else {
        const auto body = al_nth(int64_t{0}, sc);
        const auto in_lbls = al_nth(int64_t{1}, sc);
        const auto ret_lbl = al_nth(int64_t{2}, sc);
        const auto slow_lbl = al_nth(int64_t{3}, sc);
        const auto tail_slow = al_nth(int64_t{4}, sc);
        if (al_has(in_lbls, ret_lbl) ||
          al_has(in_lbls, slow_lbl) ||
          al_equal(ret_lbl, slow_lbl) ||
          (!(al_truthy(xa_be_x64_sw_rl_tgts_ok(body, in_lbls, ret_lbl, slow_lbl, AlMap{}, nullptr)))) ||
          (!(al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(tail_slow), nullptr, int64_t{16}))))) {
          return al_cons(ir, cmod);
        } else {
          const auto cand_m = al_put(AlMap{}, ret_lbl, true);
          const auto ex = xa_be_x64_sw_collect_exits(
            rest,
            rest,
            cand_m,
            nullptr,
            nullptr,
            forbid1,
            true,
            nullptr,
            AlMap{}
          );
          const auto spec = al_get(ex, ret_lbl);
          const auto built = al_if(((!al_is_null(spec)) && al_eq(al_head(spec), al_sym("direct"))), [&]() { return xa_be_x64_sw_build_stub(spec, cs_m, forbid1, sunk, nullptr); }, [&]() { return nullptr; });
          if (al_is_null(built) || (!(al_head(al_nth(int64_t{2}, built)) == int64_t{21}))) {
            return al_cons(ir, cmod);
          } else {
            const auto fl = xa_be_x64_sw_rl_fresh_lbls(al_map_keys(in_lbls), AlMap{}, cmod);
            const auto lpr = xa_cmod_label(".Lswr_", al_tail(fl));
            const auto rlbl = al_head(lpr);
            const auto lps = xa_cmod_label(".Lsws_", al_tail(lpr));
            const auto slbl = al_head(lps);
            const auto cmod2 = al_tail(lps);
            const auto cloned = xa_be_x64_sw_rl_ren(body, al_head(fl), ret_lbl, rlbl, slow_lbl, slbl, nullptr);
            const auto rstub = al_cons(al_list(int64_t{0}, rlbl), xa_append_fast(al_nth(int64_t{1}, built), al_list(al_nth(int64_t{2}, built))));
            const auto slow_ent = al_cons(al_list(int64_t{0}, slbl), xa_append_fast(pro, xa_append_fast(sunk, al_list(al_list(int64_t{7}, slow_lbl)))));
            const auto ir1 = xa_append_fast(
              pre_pro,
              xa_append_fast(cloned, xa_append_fast(rstub, xa_append_fast(slow_ent, after_cs)))
            );
            return al_cons(ir1, cmod2);
          }
        }
      }
    }
  }
}

/// Collect branch target labels from `xs` (up to `left` insts) into `m`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_sr_cands(auto xs, auto left, auto m) {
  if (al_is_null(xs) || (left <= int64_t{0})) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    return xa_be_x64_sw_sr_cands(
      al_tail(xs),
      al_fx_sub(left, int64_t{1}),
      al_if(((op == int64_t{5}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))), [&]() { return al_put(m, al_nth(int64_t{2}, ins), true); }, [&]() { return m; })
    );
  }
}

/// Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
/// are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
// local
[[nodiscard]] AlVal xa_be_x64_sw_sr_find(auto xs, auto forbid_wm, auto ex, auto ref_m, auto tails, auto seen_st, auto left, auto acc) {
  if (al_is_null(xs) || (left <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(ref_m, al_nth(int64_t{1}, ins))))) {
      return xa_be_x64_sw_sr_find(
        r1,
        forbid_wm,
        ex,
        ref_m,
        tails,
        seen_st,
        al_fx_sub(left, int64_t{1}),
        acc
      );
    } else if (op == int64_t{5}) {
      const auto tgt = al_nth(int64_t{2}, ins);
      const auto sp = al_get(ex, tgt);
      if (al_is_pair(sp) &&
        al_eq(al_head(sp), al_sym("direct")) &&
        al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, nullptr, int64_t{16}))) {
        return al_list(al_reverse(acc), al_nth(int64_t{1}, ins), tgt, sp, r1);
      } else if ((!al_truthy(seen_st)) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) &&
        al_has(tails, tgt) &&
        al_truthy(xa_be_x64_sw_cold_err_trap_p(al_get(tails, tgt), int64_t{0}))) {
        return xa_be_x64_sw_sr_find(
          r1,
          forbid_wm,
          ex,
          ref_m,
          tails,
          seen_st,
          al_fx_sub(left, int64_t{1}),
          al_cons(al_list(al_sym("sw-tr"), al_nth(int64_t{1}, ins), tgt), acc)
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{136}) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      ((al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) & int64_t{61496}) == int64_t{0}) &&
      ((al_shl(int64_t{1}, al_nth(int64_t{3}, ins)) & int64_t{61496}) == int64_t{0})) {
      return xa_be_x64_sw_sr_find(
        r1,
        forbid_wm,
        ex,
        ref_m,
        tails,
        true,
        al_fx_sub(left, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      const auto pi = xa_be_x64_sw_pure_info(ins, nullptr);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{61496}) == int64_t{0}) &&
        ((al_tail(pi) & forbid_wm) == int64_t{0})) {
        return xa_be_x64_sw_sr_find(
          r1,
          forbid_wm,
          ex,
          ref_m,
          tails,
          seen_st,
          al_fx_sub(left, int64_t{1}),
          al_cons(ins, acc)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`.
// local
[[nodiscard]] AlVal xa_be_x64_sw_sr_rw_traps(auto xs, auto pro, auto cmod, auto pfx_acc, auto st_acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(pfx_acc), st_acc, cmod);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("sw-tr"))) {
      const auto lp = xa_cmod_label(".Lswt_", cmod);
      const auto tlbl = al_head(lp);
      const auto cmod1 = al_tail(lp);
      const auto stub = al_cons(al_list(int64_t{0}, tlbl), xa_append_fast(pro, al_list(al_list(int64_t{7}, al_nth(int64_t{2}, ins)))));
      return xa_be_x64_sw_sr_rw_traps(
        al_tail(xs),
        pro,
        cmod1,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), tlbl), pfx_acc),
        xa_append_fast(st_acc, stub)
      );
    } else {
      return xa_be_x64_sw_sr_rw_traps(al_tail(xs), pro, cmod, al_cons(ins, pfx_acc), st_acc);
    }
  }
}

/// Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
/// `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
// local
[[nodiscard]] AlVal xa_be_x64_sw_store_ret(auto ir, auto pre_pro, auto pro, auto rest, [[maybe_unused]] auto fr, auto spill_m, auto cmod) {
  if (al_is_null(cmod) || al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
    return al_cons(ir, cmod);
  } else {
    const auto forbid = (int64_t{61496} | spill_m);
    const auto cands = xa_be_x64_sw_sr_cands(rest, int64_t{16}, AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return al_cons(ir, cmod);
    } else {
      const auto ref_m = xa_be_x64_collect_ref_lbls(rest, AlMap{});
      const auto tails = xa_be_x64_sw_local_tails(rest, AlMap{});
      const auto ex = xa_be_x64_sw_collect_exits(
        rest,
        rest,
        cands,
        nullptr,
        nullptr,
        forbid,
        true,
        nullptr,
        AlMap{}
      );
      const auto hit = xa_be_x64_sw_sr_find(rest, forbid, ex, ref_m, tails, nullptr, int64_t{16}, nullptr);
      if (al_is_null(hit)) {
        return al_cons(ir, cmod);
      } else {
        const auto built = xa_be_x64_sw_build_stub(al_nth(int64_t{3}, hit), AlMap{}, forbid, nullptr, nullptr);
        if (al_is_null(built) || (!(al_head(al_nth(int64_t{2}, built)) == int64_t{21}))) {
          return al_cons(ir, cmod);
        } else {
          const auto rw = xa_be_x64_sw_sr_rw_traps(al_nth(int64_t{0}, hit), pro, cmod, nullptr, nullptr);
          const auto lps = xa_cmod_label(".Lsws_", al_nth(int64_t{2}, rw));
          const auto slbl = al_head(lps);
          const auto cmod2 = al_tail(lps);
          const auto inv_cc = xa_be_x64_invert_cc(al_nth(int64_t{1}, hit));
          const auto rfall = xa_append_fast(al_nth(int64_t{1}, built), al_list(al_nth(int64_t{2}, built)));
          const auto pfx = xa_append_fast(
            al_nth(int64_t{0}, rw),
            al_cons(al_list(int64_t{5}, inv_cc, slbl), rfall)
          );
          const auto tail = al_cons(al_list(int64_t{0}, slbl), xa_append_fast(pro, xa_append_fast(al_nth(int64_t{4}, hit), al_nth(int64_t{1}, rw))));
          const auto ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx, tail));
          return al_cons(ir1, cmod2);
        }
      }
    }
  }
}

/// Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping.
// local
[[nodiscard]] AlVal xa_be_x64_sw_fallback(auto ir, auto pre_pro, auto pro, auto rest, auto fr, auto spill_m, auto cmod) {
  const auto r1 = xa_be_x64_sw_fallthrough_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod);
  if (!(al_eq(al_head(r1), ir))) {
    return r1;
  } else {
    const auto r2 = xa_be_x64_sw_store_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod);
    if (!(al_eq(al_head(r2), ir))) {
      return r2;
    } else {
      return xa_be_x64_sw_readloop_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod);
    }
  }
}

/// Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed.
[[nodiscard]] AlVal xa_be_x64_lr_selftest() {
  const auto a = sexp(
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{32}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
    sexp(int64_t{4}, int64_t{6}, int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{0}),
    sexp(int64_t{0}, int64_t{1}),
    sexp(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-24}),
    sexp(int64_t{11}, int64_t{2}, int64_t{1}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
    sexp(int64_t{22}, int64_t{2}, int64_t{6}),
    sexp(int64_t{5}, "ge", int64_t{2}),
    sexp(int64_t{11}, int64_t{0}, int64_t{1}),
    sexp(int64_t{7}, int64_t{1}),
    sexp(int64_t{0}, int64_t{2}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto b = sexp(
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{32}),
    sexp(int64_t{4}, int64_t{6}, int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{0}),
    sexp(int64_t{0}, int64_t{1}),
    sexp(int64_t{1}, int64_t{2}, int64_t{7}),
    sexp(int64_t{11}, int64_t{2}, int64_t{1}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
    sexp(int64_t{22}, int64_t{2}, int64_t{6}),
    sexp(int64_t{5}, "ge", int64_t{2}),
    sexp(int64_t{11}, int64_t{0}, int64_t{1}),
    sexp(int64_t{11}, int64_t{7}, int64_t{1}),
    sexp(int64_t{7}, int64_t{1}),
    sexp(int64_t{0}, int64_t{2}),
    sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto c = sexp(
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{32}),
    sexp(int64_t{1}, int64_t{10}, int64_t{5}),
    sexp(int64_t{4}, int64_t{6}, int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{0}),
    sexp(int64_t{0}, int64_t{1}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
    sexp(int64_t{22}, int64_t{7}, int64_t{6}),
    sexp(int64_t{5}, "ge", int64_t{2}),
    sexp(int64_t{2}, int64_t{8}, int64_t{10}, int64_t{-24}),
    sexp(int64_t{23}, int64_t{0}, int64_t{8}),
    sexp(int64_t{11}, int64_t{7}, int64_t{1}),
    sexp(int64_t{7}, int64_t{1}),
    sexp(int64_t{0}, int64_t{2}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto d = sexp(
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{32}),
    sexp(int64_t{14}, int64_t{10}, int64_t{5}, int64_t{-8}),
    sexp(int64_t{4}, int64_t{6}, int64_t{10}),
    sexp(int64_t{4}, int64_t{0}, int64_t{0}),
    sexp(int64_t{0}, int64_t{1}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
    sexp(int64_t{22}, int64_t{7}, int64_t{6}),
    sexp(int64_t{5}, "ge", int64_t{2}),
    sexp(int64_t{2}, int64_t{8}, int64_t{10}, int64_t{-16}),
    sexp(int64_t{23}, int64_t{0}, int64_t{8}),
    sexp(int64_t{11}, int64_t{7}, int64_t{1}),
    sexp(int64_t{7}, int64_t{1}),
    sexp(int64_t{0}, int64_t{2}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto ra = xa_be_x64_liveness_opt_r3(
    a,
    xa_be_x64_collect_ref_lbls(a, AlMap{}),
    nullptr,
    nullptr,
    int64_t{-1000000000},
    nullptr
  );
  const auto rb = xa_be_x64_liveness_opt_r3(
    b,
    xa_be_x64_collect_ref_lbls(b, AlMap{}),
    nullptr,
    nullptr,
    int64_t{-1000000000},
    nullptr
  );
  const auto rc = xa_be_x64_liveness_opt_r3(
    c,
    xa_be_x64_collect_ref_lbls(c, AlMap{}),
    nullptr,
    nullptr,
    int64_t{-1000000000},
    nullptr
  );
  const auto rd = xa_be_x64_liveness_opt_r3(
    d,
    xa_be_x64_collect_ref_lbls(d, AlMap{}),
    nullptr,
    nullptr,
    int64_t{-1000000000},
    nullptr
  );
  return al_list(
    al_is_null(al_member(sexp(int64_t{0}, ".Llrx_1"), ra)),
    (!(al_is_null(al_member(sexp(int64_t{5}, "l", ".Llrb_1"), al_member(sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}), al_tail(al_member(sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}), ra))))))),
    al_equal(al_head(al_tail(al_member(sexp(int64_t{0}, ".Llrx_1"), rb))), sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2})),
    al_is_null(al_member(sexp(int64_t{0}, ".Llrx_1"), rc)),
    al_is_null(al_member(sexp(int64_t{0}, ".Llrx_1"), rd))
  );
}

/// Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
/// straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
/// single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
[[nodiscard]] AlVal xa_be_x64_shrink_wrap_ex(auto ir, auto air_l_fn, auto fr, auto fn_lbl, auto noguard_p, auto sv_m, auto use_cnt_m, auto cmod) {
  return xa_be_x64_avx2_vec_wrap(
    [&]() -> AlVal {
      if (al_is_null(ir) ||
        al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
        (!al_is_null(xa_be_x64_fr_prof_fid(fr))) ||
        (xa_be_x64_fr_alloca_base(fr) < int64_t{0}) ||
        al_truthy(xa_cmod_sandbox_p(cmod))) {
        return al_cons(ir, cmod);
      } else {
        const auto sp = xa_be_x64_sw_split_pro(ir, int64_t{0}, nullptr, nullptr, int64_t{0}, int64_t{0});
        if (al_is_null(sp)) {
          return al_cons(ir, cmod);
        } else {
          const auto pre_pro = al_nth(int64_t{0}, sp);
          const auto pro = al_nth(int64_t{1}, sp);
          const auto rest = al_nth(int64_t{2}, sp);
          const auto spill_m = al_nth(int64_t{3}, sp);
          const auto forbid_wm = (int64_t{61496} | spill_m);
          const auto cand_m = xa_be_x64_sw_prefix_cands(rest, AlMap{}, forbid_wm, int64_t{0}, nullptr);
          if (al_is_null(cand_m) ||
            ((!al_is_null(cmod)) && al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))))) {
            return xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod);
          } else {
            const auto allow_et = al_and(
              noguard_p,
              [&]() -> AlVal {
                return (al_is_str(fn_lbl) &&
                  (al_len(fn_lbl) >= int64_t{3}) &&
                  (al_at_c<0>(fn_lbl) == int64_t{114}) &&
                  (al_at_c<1>(fn_lbl) == int64_t{116}) &&
                  (al_at_c<2>(fn_lbl) == int64_t{95}));
              }
            );
            const auto allow_split = (xa_list_len(pro) <= int64_t{16});
            const auto clean_exits = xa_be_x64_sw_collect_exits(
              rest,
              rest,
              cand_m,
              allow_et,
              allow_split,
              forbid_wm,
              nullptr,
              nullptr,
              AlMap{}
            );
            if (al_len(clean_exits) == int64_t{0}) {
              return xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod);
            } else {
              const auto cut = xa_be_x64_sw_scan_prefix(
                rest,
                clean_exits,
                AlMap{},
                nullptr,
                forbid_wm,
                int64_t{0},
                allow_et,
                nullptr,
                nullptr
              );
              if (al_is_null(cut)) {
                return xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod);
              } else {
                const auto rem = al_nth(int64_t{1}, cut);
                const auto sunk_movs = al_nth(int64_t{2}, cut);
                const auto rw = xa_be_x64_sw_rewrite_pfx(
                  al_reverse(al_nth(int64_t{0}, cut)),
                  pro,
                  rem,
                  air_l_fn,
                  fr,
                  spill_m,
                  sv_m,
                  use_cnt_m,
                  AlMap{},
                  AlMap{},
                  cmod,
                  nullptr,
                  nullptr
                );
                const auto pfx_rw = al_nth(int64_t{0}, rw);
                const auto stubs = al_nth(int64_t{1}, rw);
                const auto inj_m = al_nth(int64_t{2}, rw);
                const auto cmod1 = al_nth(int64_t{3}, rw);
                const auto rem1 = al_if((al_len(inj_m) == int64_t{0}), [&]() { return rem; }, [&]() { return xa_be_x64_sw_inject_lbls(rem, int64_t{0}, inj_m, nullptr); });
                const auto body_tail = al_if(al_is_null(stubs), [&]() { return rem1; }, [&]() { return xa_append_fast(rem1, stubs); });
                const auto pro_tail = al_if(al_is_null(sunk_movs), [&]() { return body_tail; }, [&]() { return xa_append_fast(sunk_movs, body_tail); });
                const auto ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro, pro_tail)));
                return al_cons(ir1, cmod1);
              }
            }
          }
        }
      }
    }(),
    air_l_fn,
    fr
  );
}

/// Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping.
[[nodiscard]] AlVal xa_be_x64_shrink_wrap(auto ir, auto fr, auto fn_lbl, auto noguard_p, auto cmod) {
  return xa_be_x64_shrink_wrap_ex(ir, nullptr, fr, fn_lbl, noguard_p, nullptr, nullptr, cmod);
}

/// Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
/// excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
[[nodiscard]] AlVal xa_be_x64_cold_lbl_set(auto ord, auto blks, auto bjoin_m, auto blk_lbl_map, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto bid = al_head(ord);
    const auto blk = xa_air_v_blk_at(blks, bid);
    const auto cold_p = al_and(
      (!(bid == int64_t{0})),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(xa_air_blk_attrs(blk)),
          [&]() -> AlVal {
            return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
          }
        );
      }
    );
    return xa_be_x64_cold_lbl_set(
      al_tail(ord),
      blks,
      bjoin_m,
      blk_lbl_map,
      al_if(al_truthy(cold_p), [&]() { return al_put(al_if(al_is_null(m), [&]() { return AlMap{}; }, [&]() { return m; }), xa_be_x64_block_label(blk_lbl_map, bid), true); }, [&]() { return nullptr; })
    );
  }
}

/// Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
/// otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
[[nodiscard]] AlVal xa_be_x64_ext_tail_lbls(auto xs, auto m) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return m;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    if ((al_head(i0) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, i0))) &&
      (al_head(i1) == int64_t{7}) &&
      (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, i1))))) &&
      (!(al_equal(al_nth(int64_t{1}, i1), "rt_tail_guard"))) &&
      (!(al_equal(al_nth(int64_t{1}, i1), "rt_tail_guard_chk")))) {
      return xa_be_x64_ext_tail_lbls(
        al_tail(xs),
        al_put(m, al_nth(int64_t{1}, i0), al_nth(int64_t{1}, i1))
      );
    } else {
      return xa_be_x64_ext_tail_lbls(al_tail(xs), m);
    }
  }
}

/// Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil.
[[nodiscard]] AlVal xa_be_x64_scan_short_ret(auto xs, auto k, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{21}) {
      return al_cons(al_reverse(al_cons(ins, acc)), al_tail(xs));
    } else if ((k <= int64_t{0}) ||
      (op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{75}) ||
      (op == int64_t{186})) {
      return nullptr;
    } else {
      return xa_be_x64_scan_short_ret(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(ins, acc));
    }
  }
}

/// Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
/// `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
[[nodiscard]] AlVal xa_be_x64_fix_ext_jcc_loop(auto xs, auto tail_m, auto cmod, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), cmod);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{5}) && al_has(tail_m, al_nth(int64_t{2}, ins))) {
      const auto sr = xa_be_x64_scan_short_ret(al_tail(xs), int64_t{6}, nullptr);
      if (al_is_null(sr)) {
        return xa_be_x64_fix_ext_jcc_loop(al_tail(xs), tail_m, cmod, al_cons(ins, acc));
      } else {
        const auto lp = xa_cmod_label(".Lxt_", cmod);
        const auto rlbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        const auto ext = al_get(tail_m, al_nth(int64_t{2}, ins));
        const auto inv = xa_be_x64_invert_cc(al_nth(int64_t{1}, ins));
        const auto acc1 = xa_rev_prepend(
          al_head(sr),
          al_cons(al_list(int64_t{0}, rlbl), al_cons(al_list(int64_t{7}, ext), al_cons(al_list(int64_t{5}, inv, rlbl), acc)))
        );
        return xa_be_x64_fix_ext_jcc_loop(al_tail(sr), tail_m, cmod1, acc1);
      }
    } else {
      return xa_be_x64_fix_ext_jcc_loop(al_tail(xs), tail_m, cmod, al_cons(ins, acc));
    }
  }
}

/// Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`.
[[nodiscard]] AlVal xa_be_x64_ext_jcc_used(auto xs, auto tail_m, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_ext_jcc_used(
      al_tail(xs),
      tail_m,
      [&]() -> AlVal {
        if (((al_head(ins) == int64_t{5}) || (al_head(ins) == int64_t{6})) &&
          al_has(tail_m, al_nth(int64_t{2}, ins))) {
          return al_put(m, al_nth(int64_t{2}, ins), true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
/// targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
[[nodiscard]] AlVal xa_be_x64_guard_ext_tails(auto xs, auto guard_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_guard_ext_tails(
      al_tail(xs),
      guard_m,
      al_if(((al_head(ins) == int64_t{0}) && al_has(guard_m, al_nth(int64_t{1}, ins))), [&]() { return al_cons(sexp(int64_t{163}, int64_t{11}, int64_t{11}), al_cons(ins, acc)); }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions.
[[nodiscard]] AlVal xa_be_x64_fix_ext_jcc(auto ir, auto fr, auto cmod, auto stripped_p) {
  if (!(al_truthy(stripped_p) || al_truthy(xa_be_x64_fr_frameless_p(fr)))) {
    return al_cons(ir, cmod);
  } else {
    const auto tm = xa_be_x64_ext_tail_lbls(ir, AlMap{});
    if (al_len(tm) == int64_t{0}) {
      return al_cons(ir, cmod);
    } else {
      const auto r1 = xa_be_x64_fix_ext_jcc_loop(ir, tm, cmod, nullptr);
      const auto ir1 = al_head(r1);
      const auto gm = xa_be_x64_ext_jcc_used(ir1, tm, AlMap{});
      return al_cons(al_if((al_len(gm) == int64_t{0}), [&]() { return ir1; }, [&]() { return xa_be_x64_guard_ext_tails(ir1, gm, nullptr); }), al_tail(r1));
    }
  }
}

/// Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`).
[[nodiscard]] AlVal xa_be_x64_ccw_entry_mask(auto gcnt) {
  const auto xar_case_k = gcnt;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return int64_t{0};
      }
      case int64_t{1}:
      {
        return int64_t{128};
      }
      case int64_t{2}:
      {
        return int64_t{192};
      }
      case int64_t{3}:
      {
        return int64_t{196};
      }
      case int64_t{4}:
      {
        return int64_t{198};
      }
      case int64_t{5}:
      {
        return int64_t{454};
      }
      default: break;
    }
  }
  return int64_t{966};
}

/// True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
/// ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
// local
[[nodiscard]] AlVal xa_be_x64_ccw_blk_callfree_p(auto xs, auto last_op) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return ((last_op == int64_t{7}) ||
        (last_op == int64_t{8}) ||
        (last_op == int64_t{21}) ||
        (last_op == int64_t{60}));
    } else if ((op == int64_t{21}) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        al_truthy([&]() -> AlVal {
          const auto d = al_nth(int64_t{1}, ins);
          return ((d == int64_t{3}) ||
            (d == int64_t{12}) ||
            (d == int64_t{13}) ||
            (d == int64_t{14}) ||
            (d == int64_t{15}));
        }()))) {
      return xa_be_x64_ccw_blk_callfree_p(al_tail(xs), op);
    } else {
      const auto gm = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((gm >= int64_t{0}) && ((gm & int64_t{48}) == int64_t{0})) {
        return xa_be_x64_ccw_blk_callfree_p(al_tail(xs), op);
      } else {
        return nullptr;
      }
    }
  }
}

/// Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through.
[[nodiscard]] AlVal xa_be_x64_ccw_split_cold_loop(auto xs, auto cold_m, auto seen_cold, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{9}:
        case int64_t{59}:
        {
          return nullptr;
        }
        case int64_t{0}:
        {
          const auto sc = al_or(seen_cold, [&]() -> AlVal { return al_has(cold_m, al_nth(int64_t{1}, ins)); });
          if (al_truthy(sc) && (!(al_truthy(xa_be_x64_ccw_blk_callfree_p(al_tail(xs), int64_t{-1}))))) {
            return al_and(
              al_is_pair(acc),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto xar_case_k_2 = al_head(al_head(acc));
                  if (al_is_int(xar_case_k_2)) {
                    switch (al_int(xar_case_k_2)) {
                      case int64_t{7}:
                      case int64_t{8}:
                      case int64_t{21}:
                      case int64_t{60}:
                      case int64_t{75}:
                      {
                        return al_cons(al_reverse(acc), xs);
                      }
                      default: break;
                    }
                  }
                  return nullptr;
                }();
              }
            );
          } else {
            return xa_be_x64_ccw_split_cold_loop(al_tail(xs), cold_m, sc, al_cons(ins, acc));
          }
        }
        default: break;
      }
    }
    return xa_be_x64_ccw_split_cold_loop(al_tail(xs), cold_m, seen_cold, al_cons(ins, acc));
  }
}

/// Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`.
[[nodiscard]] AlVal xa_be_x64_ccw_split_cold(auto xs, auto cold_m, auto acc) {
  return xa_be_x64_ccw_split_cold_loop(xs, cold_m, nullptr, acc);
}

/// Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
/// setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
[[nodiscard]] AlVal xa_be_x64_ccw_split_pro(auto xs, auto phase, auto pre_acc, auto pro_acc, auto n_hdr, auto cs_offs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = phase;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if ((op == int64_t{0}) ||
            al_equal(ins, sexp(int64_t{70}, int64_t{11}, int64_t{504})) ||
            al_equal(ins, sexp(int64_t{22}, int64_t{4}, int64_t{11})) ||
            al_equal(ins, sexp(int64_t{5}, "be", "rt_sb_stack_err"))) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{0},
              al_cons(ins, pre_acc),
              pro_acc,
              n_hdr,
              cs_offs
            );
          } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{1},
              pre_acc,
              al_cons(ins, pro_acc),
              n_hdr,
              cs_offs
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{1}:
        {
          if (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{2},
              pre_acc,
              al_cons(ins, pro_acc),
              n_hdr,
              cs_offs
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{2}:
        {
          if ((op == int64_t{20}) &&
            al_is_int(al_nth(int64_t{1}, ins)) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0})) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              al_nth(int64_t{1}, ins),
              cs_offs
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{3}:
        {
          if ((op == int64_t{18}) &&
            al_truthy([&]() -> AlVal {
              const auto r = al_nth(int64_t{1}, ins);
              return ((r == int64_t{3}) || (r == int64_t{14}) || (r == int64_t{15}));
            }())) {
            const auto off = al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, xa_list_len(cs_offs)));
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              n_hdr,
              al_cons(al_cons(al_nth(int64_t{1}, ins), off), cs_offs)
            );
          } else if (al_equal(ins, sexp(int64_t{20}, int64_t{7}))) {
            return nullptr;
          } else if ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4})) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              n_hdr,
              cs_offs
            );
          } else {
            return xa_be_x64_ccw_split_pro(xs, int64_t{4}, pre_acc, pro_acc, n_hdr, cs_offs);
          }
        }
        case int64_t{4}:
        {
          if ((n_hdr == int64_t{0}) &&
            (op == int64_t{3}) &&
            (al_nth(int64_t{1}, ins) == int64_t{5}) &&
            (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
            al_truthy([&]() -> AlVal {
              const auto r = al_nth(int64_t{3}, ins);
              return ((r == int64_t{3}) || (r == int64_t{14}) || (r == int64_t{15}));
            }())) {
            return xa_be_x64_ccw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              n_hdr,
              al_cons(al_cons(al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)), cs_offs)
            );
          } else if ((op == int64_t{142}) &&
            (al_nth(int64_t{1}, ins) == int64_t{5}) &&
            (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
            al_equal(al_nth(int64_t{3}, ins), int64_t{7})) {
            return nullptr;
          } else {
            const auto cs_fwd = al_reverse(cs_offs);
            if ((n_hdr == int64_t{0}) || (n_hdr == xa_list_len(cs_fwd))) {
              return al_list(al_reverse(pre_acc), al_reverse(pro_acc), xs, cs_fwd);
            } else {
              return nullptr;
            }
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Prepend `n` nil-slot pushes `(20 7)` onto `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_ccw_push_nils(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_x64_ccw_push_nils(
      al_fx_sub(n, int64_t{1}),
      al_cons(sexp(int64_t{20}, int64_t{7}), acc)
    );
  }
}

/// Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
/// so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
// local
[[nodiscard]] AlVal xa_be_x64_ccw_unroll_gcd_pro(auto xs, auto n_tot, auto extra, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{20}) {
      return xa_be_x64_ccw_unroll_gcd_pro(
        al_tail(xs),
        n_tot,
        extra,
        al_cons(al_list(int64_t{20}, n_tot), acc)
      );
    } else if ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4}) && al_is_null(al_tail(xs))) {
      const auto ns = al_fx_sub(al_nth(int64_t{2}, ins), al_fx_mul(int64_t{8}, extra));
      if (ns < int64_t{0}) {
        return nullptr;
      } else {
        const auto a1 = xa_be_x64_ccw_push_nils(extra, acc);
        return al_reverse(al_if((ns > int64_t{0}), [&]() { return al_cons(al_list(int64_t{12}, int64_t{4}, ns), a1); }, [&]() { return a1; }));
      }
    } else {
      return xa_be_x64_ccw_unroll_gcd_pro(al_tail(xs), n_tot, extra, al_cons(ins, acc));
    }
  }
}

/// Collect all label definitions `(0 lbl)` in `xs` into map `m`.
[[nodiscard]] AlVal xa_be_x64_ccw_collect_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_ccw_collect_lbls(
      al_tail(xs),
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
    );
  }
}

/// Build a lookup map of callee-saved GPR ids present in `cs-offs`.
[[nodiscard]] AlVal xa_be_x64_ccw_cs_set(auto cs_offs, auto m) {
  if (al_is_null(cs_offs)) {
    return m;
  } else {
    return xa_be_x64_ccw_cs_set(al_tail(cs_offs), al_put(m, al_head(al_head(cs_offs)), true));
  }
}

/// Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`.
[[nodiscard]] AlVal xa_be_x64_ccw_peel_entry_copies(auto xs, auto cs_set, auto copy_m) {
  if (al_is_null(xs)) {
    return al_cons(copy_m, xs);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{1}) &&
      al_has(cs_set, al_nth(int64_t{1}, ins)) &&
      (!(al_has(copy_m, al_nth(int64_t{1}, ins)))) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_nth(int64_t{2}, ins);
        return ((s == int64_t{0}) ||
          (s == int64_t{1}) ||
          (s == int64_t{2}) ||
          (s == int64_t{6}) ||
          (s == int64_t{7}) ||
          (s == int64_t{8}) ||
          (s == int64_t{9}));
      }())) {
      return xa_be_x64_ccw_peel_entry_copies(
        al_tail(xs),
        cs_set,
        al_put(copy_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))
      );
    } else {
      return al_cons(copy_m, xs);
    }
  }
}

/// Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps.
[[nodiscard]] AlVal xa_be_x64_ccw_check_cold(auto xs, auto has_call) {
  if (al_is_null(xs)) {
    return has_call;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{9}) {
      return xa_be_x64_ccw_check_cold(al_tail(xs), true);
    } else if ((op == int64_t{53}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{103}) ||
      (op == int64_t{104}) ||
      al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      ((op == int64_t{71}) &&
        ((al_nth(int64_t{1}, ins) == int64_t{208}) || (al_nth(int64_t{1}, ins) == int64_t{224}))) ||
      ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{224}))) {
      return nullptr;
    } else {
      return xa_be_x64_ccw_check_cold(al_tail(xs), has_call);
    }
  }
}

/// Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
/// returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
[[nodiscard]] AlVal xa_be_x64_ccw_match_epi(auto xs, auto cs_offs) {
  if (al_is_pair(cs_offs)) {
    if (al_is_pair(xs) &&
      al_equal(al_head(xs), al_list(int64_t{2}, al_head(al_head(cs_offs)), int64_t{5}, al_tail(al_head(cs_offs))))) {
      return xa_be_x64_ccw_match_epi(al_tail(xs), al_tail(cs_offs));
    } else {
      return nullptr;
    }
  } else if (al_is_pair(xs) &&
    al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), sexp(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{21}))) {
    return al_cons(true, al_tail(al_tail(al_tail(xs))));
  } else {
    return nullptr;
  }
}

/// Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed.
[[nodiscard]] AlVal xa_be_x64_ccw_ins_gpr_mask(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{150}:
      {
        return int64_t{0};
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{70}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{17}:
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{140}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      case int64_t{163}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{142}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
/// raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
[[nodiscard]] AlVal xa_be_x64_ccw_scan_hot(auto xs, auto cs_offs, auto gc_floor, auto cold_lbls, auto hot_lbls, auto used_m, auto raw_m, auto hc_m) {
  if (al_is_null(xs)) {
    return al_list(used_m, raw_m, hc_m);
  } else {
    const auto epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
    if (!al_is_null(epi_res)) {
      return xa_be_x64_ccw_scan_hot(
        al_tail(epi_res),
        cs_offs,
        gc_floor,
        cold_lbls,
        hot_lbls,
        (used_m | int64_t{1}),
        raw_m,
        hc_m
      );
    } else {
      const auto ins = al_head(xs);
      const auto op = al_head(ins);
      if ((op == int64_t{9}) ||
        (op == int64_t{21}) ||
        (op == int64_t{59}) ||
        (op == int64_t{60}) ||
        (op == int64_t{75}) ||
        (op == int64_t{186}) ||
        ((op == int64_t{71}) &&
          ((al_nth(int64_t{1}, ins) == int64_t{208}) || (al_nth(int64_t{1}, ins) == int64_t{224}))) ||
        ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{224}))) {
        return nullptr;
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_has(cold_lbls, tgt)) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            used_m,
            raw_m,
            al_put(hc_m, tgt, true)
          );
        } else if (al_has(hot_lbls, tgt)) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            used_m,
            raw_m,
            hc_m
          );
        } else {
          return nullptr;
        }
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_nth(int64_t{1}, ins);
        if (al_has(cold_lbls, tgt)) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            used_m,
            raw_m,
            al_put(hc_m, tgt, true)
          );
        } else if (al_has(hot_lbls, tgt)) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            used_m,
            raw_m,
            hc_m
          );
        } else {
          return nullptr;
        }
      } else if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
        const auto r = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{3}, ins);
        if ((off < gc_floor) &&
          ((off & int64_t{7}) == int64_t{0}) &&
          (!(r == int64_t{4})) &&
          (!(r == int64_t{5}))) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            (used_m | al_shl(int64_t{1}, r)),
            al_put(raw_m, off, true),
            hc_m
          );
        } else {
          return nullptr;
        }
      } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
        const auto off = al_nth(int64_t{2}, ins);
        const auto r = al_nth(int64_t{3}, ins);
        if ((off < gc_floor) &&
          ((off & int64_t{7}) == int64_t{0}) &&
          (!(r == int64_t{4})) &&
          (!(r == int64_t{5}))) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            (used_m | al_shl(int64_t{1}, r)),
            al_put(raw_m, off, true),
            hc_m
          );
        } else {
          return nullptr;
        }
      } else if ((op == int64_t{142}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
        const auto off = al_nth(int64_t{2}, ins);
        if ((off < gc_floor) && ((off & int64_t{7}) == int64_t{0})) {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            used_m,
            al_put(raw_m, off, true),
            hc_m
          );
        } else {
          return nullptr;
        }
      } else {
        const auto gm = xa_be_x64_ccw_ins_gpr_mask(ins);
        if ((gm < int64_t{0}) || (!((gm & int64_t{48}) == int64_t{0}))) {
          return nullptr;
        } else {
          return xa_be_x64_ccw_scan_hot(
            al_tail(xs),
            cs_offs,
            gc_floor,
            cold_lbls,
            hot_lbls,
            (used_m | gm),
            raw_m,
            hc_m
          );
        }
      }
    }
  }
}

/// Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
/// argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
[[nodiscard]] AlVal xa_be_x64_ccw_assign_cs(auto cs_offs, auto entry_copy_m, auto used_m, auto entry_arg_m, auto taken_m, auto cs_remap) {
  if (al_is_null(cs_offs)) {
    return al_list(cs_remap, taken_m);
  } else {
    const auto cs = al_head(al_head(cs_offs));
    const auto pref = al_get(entry_copy_m, cs);
    const auto pref_ok = ((!al_is_null(pref)) && (((used_m | taken_m) & al_shl(int64_t{1}, pref)) == int64_t{0}));
    const auto pick = [&]() -> AlVal {
      if (al_truthy(pref_ok)) {
        return pref;
      } else {
        return xa_be_x64_lv_pick_free_sc(
          int64_t{-1},
          (used_m | (entry_arg_m | taken_m)),
          sexp(
            int64_t{10},
            int64_t{8},
            int64_t{9},
            int64_t{7},
            int64_t{6},
            int64_t{2},
            int64_t{1}
          )
        );
      }
    }();
    if (pick < int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_x64_ccw_assign_cs(
        al_tail(cs_offs),
        entry_copy_m,
        used_m,
        entry_arg_m,
        (taken_m | al_shl(int64_t{1}, pick)),
        al_put(cs_remap, cs, pick)
      );
    }
  }
}

/// Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil.
[[nodiscard]] AlVal xa_be_x64_ccw_assign_raw(auto raw_offs, auto used_m, auto entry_arg_m, auto taken_m, auto raw_remap) {
  if (al_is_null(raw_offs)) {
    return raw_remap;
  } else {
    const auto off = al_head(raw_offs);
    const auto pick = xa_be_x64_lv_pick_free_sc(
      int64_t{-1},
      (used_m | (entry_arg_m | taken_m)),
      sexp(
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{7},
        int64_t{6},
        int64_t{2},
        int64_t{1}
      )
    );
    if (pick < int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_x64_ccw_assign_raw(
        al_tail(raw_offs),
        used_m,
        entry_arg_m,
        (taken_m | al_shl(int64_t{1}, pick)),
        al_put(raw_remap, off, pick)
      );
    }
  }
}

/// Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`).
[[nodiscard]] AlVal xa_be_x64_ccw_cold_fdead_ok_p(auto xs, auto hc_m) {
  if (al_is_null(xs)) {
    return true;
  } else if ((al_head(al_head(xs)) == int64_t{0}) && al_has(hc_m, al_nth(int64_t{1}, al_head(xs)))) {
    return al_and(
      xa_be_x64_peep_flags_dead_next_p(al_tail(xs), nullptr, int64_t{12}),
      [&]() -> AlVal {
        return xa_be_x64_ccw_cold_fdead_ok_p(al_tail(xs), hc_m);
      }
    );
  } else {
    return xa_be_x64_ccw_cold_fdead_ok_p(al_tail(xs), hc_m);
  }
}

/// Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`.
[[nodiscard]] AlVal xa_be_x64_ccw_alloc_hc(auto tgts, auto m, auto cmod) {
  if (al_is_null(tgts)) {
    return al_cons(m, cmod);
  } else {
    const auto lp = xa_cmod_label(".Lhc_", cmod);
    return xa_be_x64_ccw_alloc_hc(
      al_tail(tgts),
      al_put(m, al_head(tgts), al_head(lp)),
      al_tail(lp)
    );
  }
}

/// Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
/// kills/exits and `lv-in` at branch/label targets).
[[nodiscard]] AlVal xa_be_x64_ccw_r11_dead_p(auto xs, auto lv_l2b, auto lv_in, auto fuel) {
  if ((fuel <= int64_t{0}) || al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{21}) {
      return true;
    } else if ((op == int64_t{0}) || (op == int64_t{7}) || (op == int64_t{8})) {
      const auto bid = al_get(lv_l2b, al_nth(int64_t{1}, ins));
      return ((!al_is_null(bid)) && ((xa_be_x64_lv_get(lv_in, bid) & int64_t{2048}) == int64_t{0}));
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto bid = al_get(lv_l2b, al_nth(int64_t{2}, ins));
      return al_and(
        (!al_is_null(bid)),
        [&]() -> AlVal {
          return al_and(
            ((xa_be_x64_lv_get(lv_in, bid) & int64_t{2048}) == int64_t{0}),
            [&]() -> AlVal {
              return xa_be_x64_ccw_r11_dead_p(al_tail(xs), lv_l2b, lv_in, al_fx_sub(fuel, int64_t{1}));
            }
          );
        }
      );
    } else if (((op == int64_t{4}) || (op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{70})) &&
      (al_nth(int64_t{1}, ins) == int64_t{11})) {
      return true;
    } else if (((op == int64_t{1}) ||
        (op == int64_t{2}) ||
        (op == int64_t{14}) ||
        (op == int64_t{38}) ||
        (op == int64_t{135}) ||
        (op == int64_t{143}) ||
        (op == int64_t{245}) ||
        (op == int64_t{261})) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{11}))) {
      return true;
    } else if ((op == int64_t{163}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (al_nth(int64_t{2}, ins) == int64_t{11})) {
      return true;
    } else {
      const auto gm = xa_be_x64_ccw_ins_gpr_mask(ins);
      if ((gm >= int64_t{0}) && ((gm & int64_t{2048}) == int64_t{0})) {
        return xa_be_x64_ccw_r11_dead_p(al_tail(xs), lv_l2b, lv_in, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    }
  }
}

/// Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing).
[[nodiscard]] AlVal xa_be_x64_ccw_cold_live_u(auto tgts, auto lv_l2b, auto lv_in, auto acc) {
  if (al_is_null(tgts)) {
    return acc;
  } else {
    const auto bid = al_get(lv_l2b, al_head(tgts));
    if (al_is_null(bid)) {
      return int64_t{65535};
    } else {
      return xa_be_x64_ccw_cold_live_u(
        al_tail(tgts),
        lv_l2b,
        lv_in,
        (acc | xa_be_x64_lv_get(lv_in, bid))
      );
    }
  }
}

/// Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`.
[[nodiscard]] AlVal xa_be_x64_ccw_vals_mask(auto ks, auto m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_be_x64_ccw_vals_mask(
      al_tail(ks),
      m,
      (acc | al_shl(int64_t{1}, al_get(m, al_head(ks))))
    );
  }
}

/// Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
/// their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
/// and redirect cold branches to `.Lhc_` bridges.
[[nodiscard]] AlVal xa_be_x64_ccw_rw_hot(auto xs, auto cs_offs, auto cs_remap, auto raw_remap, auto hc_lbl_m, auto lv_l2b, auto lv_in, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
    if (!al_is_null(epi_res)) {
      return xa_be_x64_ccw_rw_hot(
        al_tail(epi_res),
        cs_offs,
        cs_remap,
        raw_remap,
        hc_lbl_m,
        lv_l2b,
        lv_in,
        al_cons(sexp(int64_t{21}), acc)
      );
    } else {
      const auto ins = al_head(xs);
      const auto op = al_head(ins);
      if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(hc_lbl_m, al_nth(int64_t{2}, ins))) {
        return xa_be_x64_ccw_rw_hot(
          al_tail(xs),
          cs_offs,
          cs_remap,
          raw_remap,
          hc_lbl_m,
          lv_l2b,
          lv_in,
          al_cons(al_list(op, al_nth(int64_t{1}, ins), al_get(hc_lbl_m, al_nth(int64_t{2}, ins))), acc)
        );
      } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(hc_lbl_m, al_nth(int64_t{1}, ins))) {
        return xa_be_x64_ccw_rw_hot(
          al_tail(xs),
          cs_offs,
          cs_remap,
          raw_remap,
          hc_lbl_m,
          lv_l2b,
          lv_in,
          al_cons(al_list(op, al_get(hc_lbl_m, al_nth(int64_t{1}, ins))), acc)
        );
      } else if ((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        al_has(raw_remap, al_nth(int64_t{2}, ins))) {
        const auto hr = al_get(raw_remap, al_nth(int64_t{2}, ins));
        const auto sr = xa_be_x64_rcs_r(al_nth(int64_t{3}, ins), cs_remap);
        return xa_be_x64_ccw_rw_hot(
          al_tail(xs),
          cs_offs,
          cs_remap,
          raw_remap,
          hc_lbl_m,
          lv_l2b,
          lv_in,
          al_if((hr == sr), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, hr, sr), acc); })
        );
      } else if ((op == int64_t{142}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        al_has(raw_remap, al_nth(int64_t{2}, ins))) {
        return xa_be_x64_ccw_rw_hot(
          al_tail(xs),
          cs_offs,
          cs_remap,
          raw_remap,
          hc_lbl_m,
          lv_l2b,
          lv_in,
          al_cons(al_list(int64_t{4}, al_get(raw_remap, al_nth(int64_t{2}, ins)), al_nth(int64_t{3}, ins)), acc)
        );
      } else if ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        al_has(raw_remap, al_nth(int64_t{3}, ins))) {
        const auto dr = xa_be_x64_rcs_r(al_nth(int64_t{1}, ins), cs_remap);
        const auto hr = al_get(raw_remap, al_nth(int64_t{3}, ins));
        if ((dr == int64_t{11}) &&
          al_is_pair(al_tail(xs)) &&
          (al_head(al_head(al_tail(xs))) == int64_t{10}) &&
          (al_nth(int64_t{1}, al_head(al_tail(xs))) == int64_t{11}) &&
          al_truthy(xa_be_x64_ccw_r11_dead_p(al_tail(al_tail(xs)), lv_l2b, lv_in, int64_t{16}))) {
          return xa_be_x64_ccw_rw_hot(
            al_tail(al_tail(xs)),
            cs_offs,
            cs_remap,
            raw_remap,
            hc_lbl_m,
            lv_l2b,
            lv_in,
            al_cons(al_list(int64_t{10}, hr, al_nth(int64_t{2}, al_head(al_tail(xs)))), acc)
          );
        } else {
          return xa_be_x64_ccw_rw_hot(
            al_tail(xs),
            cs_offs,
            cs_remap,
            raw_remap,
            hc_lbl_m,
            lv_l2b,
            lv_in,
            al_if((dr == hr), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, dr, hr), acc); })
          );
        }
      } else {
        const auto rw = xa_be_x64_rcs_subst_ins(ins, cs_remap);
        return xa_be_x64_ccw_rw_hot(
          al_tail(xs),
          cs_offs,
          cs_remap,
          raw_remap,
          hc_lbl_m,
          lv_l2b,
          lv_in,
          al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
        );
      }
    }
  }
}

/// Compute the 16-bit mask of all callee-saved registers present in `cs-offs`.
[[nodiscard]] AlVal xa_be_x64_ccw_cs_mask(auto cs_offs, auto acc) {
  if (al_is_null(cs_offs)) {
    return acc;
  } else {
    return xa_be_x64_ccw_cs_mask(
      al_tail(cs_offs),
      (acc | al_shl(int64_t{1}, al_head(al_head(cs_offs))))
    );
  }
}

/// Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only).
[[nodiscard]] AlVal xa_be_x64_ccw_ins_cs_def(auto ins, auto cs_all_m) {
  const auto op = al_head(ins);
  if ((op == int64_t{76}) || (op == int64_t{140}) || (op == int64_t{145})) {
    return al_cons(int64_t{0}, (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) & cs_all_m));
  } else {
    const auto dm = xa_be_x64_rcs_def_mask(ins, nullptr);
    if (dm == int64_t{65535}) {
      return al_cons(int64_t{0}, cs_all_m);
    } else {
      const auto m = (dm & cs_all_m);
      return al_cons(m, m);
    }
  }
}

/// Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`.
[[nodiscard]] AlVal xa_be_x64_ccw_def_edge(auto lbl, auto cur_must, auto cur_may, auto reach_m, auto must_m, auto may_m, auto chg) {
  if (!(al_has(reach_m, lbl))) {
    return al_list(
      al_put(reach_m, lbl, true),
      al_put(must_m, lbl, cur_must),
      al_put(may_m, lbl, cur_may),
      true
    );
  } else {
    const auto om = al_get(must_m, lbl);
    const auto oy = al_get(may_m, lbl);
    const auto nm = (om & cur_must);
    const auto ny = (oy | cur_may);
    if ((nm == om) && (ny == oy)) {
      return al_list(reach_m, must_m, may_m, chg);
    } else {
      return al_list(reach_m, al_put(must_m, lbl, nm), al_put(may_m, lbl, ny), true);
    }
  }
}

/// Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots).
[[nodiscard]] AlVal xa_be_x64_ccw_def_seed_ch(auto ch_ks, auto cs_all_m, auto reach_m, auto must_m, auto may_m) {
  if (al_is_null(ch_ks)) {
    return al_list(reach_m, must_m, may_m);
  } else {
    const auto lh = al_head(ch_ks);
    return xa_be_x64_ccw_def_seed_ch(
      al_tail(ch_ks),
      cs_all_m,
      al_put(reach_m, lh, true),
      al_put(must_m, lh, cs_all_m),
      al_put(may_m, lh, cs_all_m)
    );
  }
}

/// Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges.
[[nodiscard]] AlVal xa_be_x64_ccw_def_pass(auto xs, auto cs_offs, auto cs_all_m, auto cold_lbls, auto hot_lbls, auto reach_m, auto must_m, auto may_m, auto hc_r, auto hc_m, auto hc_y, auto reached, auto cur_m, auto cur_y, auto chg) {
  if (al_is_null(xs)) {
    return al_list(reach_m, must_m, may_m, hc_r, hc_m, hc_y, chg);
  } else {
    const auto epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
    if (!al_is_null(epi_res)) {
      return xa_be_x64_ccw_def_pass(
        al_tail(epi_res),
        cs_offs,
        cs_all_m,
        cold_lbls,
        hot_lbls,
        reach_m,
        must_m,
        may_m,
        hc_r,
        hc_m,
        hc_y,
        nullptr,
        int64_t{0},
        int64_t{0},
        chg
      );
    } else {
      const auto ins = al_head(xs);
      const auto op = al_head(ins);
      if (op == int64_t{0}) {
        const auto lbl = al_nth(int64_t{1}, ins);
        const auto u = al_if(al_truthy(reached), [&]() { return xa_be_x64_ccw_def_edge(lbl, cur_m, cur_y, reach_m, must_m, may_m, chg); }, [&]() { return al_list(reach_m, must_m, may_m, chg); });
        const auto r1 = al_nth(int64_t{0}, u);
        const auto m1 = al_nth(int64_t{1}, u);
        const auto y1 = al_nth(int64_t{2}, u);
        const auto c1 = al_nth(int64_t{3}, u);
        const auto nr = al_has(r1, lbl);
        return xa_be_x64_ccw_def_pass(
          al_tail(xs),
          cs_offs,
          cs_all_m,
          cold_lbls,
          hot_lbls,
          r1,
          m1,
          y1,
          hc_r,
          hc_m,
          hc_y,
          nr,
          al_if(al_truthy(nr), [&]() { return al_get(m1, lbl); }, [&]() { return int64_t{0}; }),
          al_if(al_truthy(nr), [&]() { return al_get(y1, lbl); }, [&]() { return int64_t{0}; }),
          c1
        );
      } else if (!al_truthy(reached)) {
        return xa_be_x64_ccw_def_pass(
          al_tail(xs),
          cs_offs,
          cs_all_m,
          cold_lbls,
          hot_lbls,
          reach_m,
          must_m,
          may_m,
          hc_r,
          hc_m,
          hc_y,
          nullptr,
          int64_t{0},
          int64_t{0},
          chg
        );
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_has(cold_lbls, tgt)) {
          const auto u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg);
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            reach_m,
            must_m,
            may_m,
            al_nth(int64_t{0}, u),
            al_nth(int64_t{1}, u),
            al_nth(int64_t{2}, u),
            true,
            cur_m,
            cur_y,
            al_nth(int64_t{3}, u)
          );
        } else if (al_has(hot_lbls, tgt)) {
          const auto u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg);
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            al_nth(int64_t{0}, u),
            al_nth(int64_t{1}, u),
            al_nth(int64_t{2}, u),
            hc_r,
            hc_m,
            hc_y,
            true,
            cur_m,
            cur_y,
            al_nth(int64_t{3}, u)
          );
        } else {
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            reach_m,
            must_m,
            may_m,
            hc_r,
            hc_m,
            hc_y,
            true,
            cur_m,
            cur_y,
            chg
          );
        }
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_nth(int64_t{1}, ins);
        if (al_has(cold_lbls, tgt)) {
          const auto u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg);
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            reach_m,
            must_m,
            may_m,
            al_nth(int64_t{0}, u),
            al_nth(int64_t{1}, u),
            al_nth(int64_t{2}, u),
            nullptr,
            int64_t{0},
            int64_t{0},
            al_nth(int64_t{3}, u)
          );
        } else if (al_has(hot_lbls, tgt)) {
          const auto u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg);
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            al_nth(int64_t{0}, u),
            al_nth(int64_t{1}, u),
            al_nth(int64_t{2}, u),
            hc_r,
            hc_m,
            hc_y,
            nullptr,
            int64_t{0},
            int64_t{0},
            al_nth(int64_t{3}, u)
          );
        } else {
          return xa_be_x64_ccw_def_pass(
            al_tail(xs),
            cs_offs,
            cs_all_m,
            cold_lbls,
            hot_lbls,
            reach_m,
            must_m,
            may_m,
            hc_r,
            hc_m,
            hc_y,
            nullptr,
            int64_t{0},
            int64_t{0},
            chg
          );
        }
      } else if ((op == int64_t{21}) || (op == int64_t{60}) || (op == int64_t{75})) {
        return xa_be_x64_ccw_def_pass(
          al_tail(xs),
          cs_offs,
          cs_all_m,
          cold_lbls,
          hot_lbls,
          reach_m,
          must_m,
          may_m,
          hc_r,
          hc_m,
          hc_y,
          nullptr,
          int64_t{0},
          int64_t{0},
          chg
        );
      } else {
        const auto d = xa_be_x64_ccw_ins_cs_def(ins, cs_all_m);
        return xa_be_x64_ccw_def_pass(
          al_tail(xs),
          cs_offs,
          cs_all_m,
          cold_lbls,
          hot_lbls,
          reach_m,
          must_m,
          may_m,
          hc_r,
          hc_m,
          hc_y,
          true,
          (cur_m | al_head(d)),
          (cur_y | al_tail(d)),
          chg
        );
      }
    }
  }
}

/// Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil.
[[nodiscard]] AlVal xa_be_x64_ccw_def_fix(auto hot_body, auto cs_offs, auto cs_all_m, auto cold_lbls, auto hot_lbls, auto reach_m, auto must_m, auto may_m, auto hc_r, auto hc_m, auto hc_y, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_x64_ccw_def_pass(
      hot_body,
      cs_offs,
      cs_all_m,
      cold_lbls,
      hot_lbls,
      reach_m,
      must_m,
      may_m,
      hc_r,
      hc_m,
      hc_y,
      true,
      int64_t{0},
      int64_t{0},
      nullptr
    );
    if (al_truthy(al_nth(int64_t{6}, r))) {
      return xa_be_x64_ccw_def_fix(
        hot_body,
        cs_offs,
        cs_all_m,
        cold_lbls,
        hot_lbls,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r),
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return al_list(al_nth(int64_t{3}, r), al_nth(int64_t{4}, r), al_nth(int64_t{5}, r));
    }
  }
}

/// Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`).
[[nodiscard]] AlVal xa_be_x64_ccw_hc_defs_ok_p(auto tgts, auto cs_all_m, auto lbl_to_bid, auto live_in_m, auto hc_r, auto hc_m, auto hc_y) {
  if (al_is_null(tgts)) {
    return true;
  } else {
    const auto lc = al_head(tgts);
    const auto bid = al_get(lbl_to_bid, lc);
    const auto lr0 = al_if(al_is_null(bid), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_get(live_in_m, bid); });
    const auto live_lc = al_if(al_is_null(lr0), [&]() { return int64_t{65535}; }, [&]() { return lr0; });
    const auto must_lc = al_if(al_has(hc_r, lc), [&]() { return al_get(hc_m, lc); }, [&]() { return int64_t{0}; });
    const auto may_lc = al_if(al_has(hc_r, lc), [&]() { return al_get(hc_y, lc); }, [&]() { return int64_t{0}; });
    const auto partial = ((live_lc & cs_all_m) & (may_lc & (must_lc ^ int64_t{65535})));
    if (partial == int64_t{0}) {
      return xa_be_x64_ccw_hc_defs_ok_p(
        al_tail(tgts),
        cs_all_m,
        lbl_to_bid,
        live_in_m,
        hc_r,
        hc_m,
        hc_y
      );
    } else {
      return nullptr;
    }
  }
}

/// Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
/// (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
[[nodiscard]] AlVal xa_be_x64_ccw_hc_cs_moves(auto cs_offs, auto cs_remap, auto live_lc, auto must_lc, auto acc) {
  if (al_is_null(cs_offs)) {
    return acc;
  } else {
    const auto cs = al_head(al_head(cs_offs));
    const auto bit = al_shl(int64_t{1}, cs);
    const auto copy_p = ((!((live_lc & bit) == int64_t{0})) && (!((must_lc & bit) == int64_t{0})));
    return xa_be_x64_ccw_hc_cs_moves(
      al_tail(cs_offs),
      cs_remap,
      live_lc,
      must_lc,
      al_cons(al_if(al_truthy(copy_p), [&]() { return al_list(int64_t{1}, cs, al_get(cs_remap, cs)); }, [&]() { return al_list(int64_t{4}, cs, int64_t{7}); }), acc)
    );
  }
}

/// Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub.
[[nodiscard]] AlVal xa_be_x64_ccw_hc_raw_moves(auto raw_offs, auto raw_remap, auto acc) {
  if (al_is_null(raw_offs)) {
    return acc;
  } else {
    const auto off = al_head(raw_offs);
    return xa_be_x64_ccw_hc_raw_moves(
      al_tail(raw_offs),
      raw_remap,
      al_cons(al_list(int64_t{3}, int64_t{5}, off, al_get(raw_remap, off)), acc)
    );
  }
}

/// Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`.
[[nodiscard]] AlVal xa_be_x64_ccw_build_hc(auto tgts, auto pro_frame, auto cs_offs, auto cs_remap, auto raw_offs, auto raw_remap, auto hc_lbl_m, auto lbl_to_bid, auto live_in_m, auto hc_r, auto hc_m, auto acc) {
  if (al_is_null(tgts)) {
    return al_reverse(acc);
  } else {
    const auto lc = al_head(tgts);
    const auto bid = al_get(lbl_to_bid, lc);
    const auto lr0 = al_if(al_is_null(bid), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_get(live_in_m, bid); });
    const auto a3 = xa_be_x64_ccw_hc_raw_moves(
      raw_offs,
      raw_remap,
      xa_be_x64_ccw_hc_cs_moves(
        cs_offs,
        cs_remap,
        al_if(al_is_null(lr0), [&]() { return int64_t{65535}; }, [&]() { return lr0; }),
        al_if(al_has(hc_r, lc), [&]() { return al_get(hc_m, lc); }, [&]() { return int64_t{0}; }),
        xa_rev_prepend(pro_frame, al_cons(al_list(int64_t{0}, al_get(hc_lbl_m, lc)), acc))
      )
    );
    return xa_be_x64_ccw_build_hc(
      al_tail(tgts),
      pro_frame,
      cs_offs,
      cs_remap,
      raw_offs,
      raw_remap,
      hc_lbl_m,
      lbl_to_bid,
      live_in_m,
      hc_r,
      hc_m,
      al_cons(al_list(int64_t{7}, lc), a3)
    );
  }
}

/// Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge.
[[nodiscard]] AlVal xa_be_x64_ccw_rw_cold(auto xs, auto hot_lbls, auto ch_m, auto cmod, auto acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(acc), ch_m, cmod);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto jcc_p = ((op == int64_t{5}) || (op == int64_t{6}));
    const auto lh = [&]() -> AlVal {
      if (al_truthy(jcc_p)) {
        return al_nth(int64_t{2}, ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        return al_nth(int64_t{1}, ins);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(lh)) && al_has(hot_lbls, lh)) {
      const auto has_p = al_has(ch_m, lh);
      const auto lp = al_if(al_truthy(has_p), [&]() { return al_cons(al_get(ch_m, lh), cmod); }, [&]() { return xa_cmod_label(".Lch_", cmod); });
      const auto blbl = al_head(lp);
      return xa_be_x64_ccw_rw_cold(
        al_tail(xs),
        hot_lbls,
        al_if(al_truthy(has_p), [&]() { return ch_m; }, [&]() { return al_put(ch_m, lh, blbl); }),
        al_tail(lp),
        al_cons(al_if(al_truthy(jcc_p), [&]() { return al_list(op, al_nth(int64_t{1}, ins), blbl); }, [&]() { return al_list(op, blbl); }), acc)
      );
    } else {
      return xa_be_x64_ccw_rw_cold(al_tail(xs), hot_lbls, ch_m, cmod, al_cons(ins, acc));
    }
  }
}

/// Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free).
[[nodiscard]] AlVal xa_be_x64_ccw_ch_cs_moves(auto cs_offs, auto cs_remap, auto acc) {
  if (al_is_null(cs_offs)) {
    return acc;
  } else {
    const auto cs = al_head(al_head(cs_offs));
    return xa_be_x64_ccw_ch_cs_moves(
      al_tail(cs_offs),
      cs_remap,
      al_cons(al_list(int64_t{1}, al_get(cs_remap, cs), cs), acc)
    );
  }
}

/// Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free).
[[nodiscard]] AlVal xa_be_x64_ccw_ch_raw_moves(auto raw_offs, auto raw_remap, auto acc) {
  if (al_is_null(raw_offs)) {
    return acc;
  } else {
    const auto off = al_head(raw_offs);
    return xa_be_x64_ccw_ch_raw_moves(
      al_tail(raw_offs),
      raw_remap,
      al_cons(al_list(int64_t{2}, al_get(raw_remap, off), int64_t{5}, off), acc)
    );
  }
}

/// Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free).
[[nodiscard]] AlVal xa_be_x64_ccw_ch_restores(auto cs_offs, auto acc) {
  if (al_is_null(cs_offs)) {
    return acc;
  } else {
    const auto p = al_head(cs_offs);
    return xa_be_x64_ccw_ch_restores(
      al_tail(cs_offs),
      al_cons(al_list(int64_t{2}, al_head(p), int64_t{5}, al_tail(p)), acc)
    );
  }
}

/// Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp).
[[nodiscard]] AlVal xa_be_x64_ccw_build_ch(auto lhs, auto ch_m, auto cs_offs, auto cs_remap, auto raw_offs, auto raw_remap, auto acc) {
  if (al_is_null(lhs)) {
    return al_reverse(acc);
  } else {
    const auto lh = al_head(lhs);
    const auto blbl = al_get(ch_m, lh);
    const auto a4 = xa_be_x64_ccw_ch_restores(
      cs_offs,
      xa_be_x64_ccw_ch_raw_moves(
        raw_offs,
        raw_remap,
        xa_be_x64_ccw_ch_cs_moves(cs_offs, cs_remap, al_cons(al_list(int64_t{0}, blbl), acc))
      )
    );
    return xa_be_x64_ccw_build_ch(
      al_tail(lhs),
      ch_m,
      cs_offs,
      cs_remap,
      raw_offs,
      raw_remap,
      al_cons(al_list(int64_t{7}, lh), al_cons(sexp(int64_t{19}, int64_t{5}), al_cons(sexp(int64_t{1}, int64_t{4}, int64_t{5}), a4)))
    );
  }
}

/// Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`.
// local
[[nodiscard]] AlVal xa_be_x64_ccw_strip_hdr_st(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_ccw_strip_hdr_st(
      al_tail(xs),
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{142}) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) == int64_t{-8})) {
          return acc;
        } else {
          return al_cons(ins, acc);
        }
      }()
    );
  }
}

/// Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
/// being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
[[nodiscard]] AlVal xa_be_x64_ccw_cold_gcs_ok_p(auto xs, auto gc_floor, auto extra_hi, auto wr_m, auto max_k, auto cur_hdr) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{21}) ||
      (op == int64_t{75})) {
      return xa_be_x64_ccw_cold_gcs_ok_p(
        al_tail(xs),
        gc_floor,
        extra_hi,
        AlMap{},
        int64_t{0},
        int64_t{0}
      );
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{-8}) &&
      al_is_int(al_nth(int64_t{3}, ins))) {
      return xa_be_x64_ccw_cold_gcs_ok_p(
        al_tail(xs),
        gc_floor,
        extra_hi,
        wr_m,
        max_k,
        al_nth(int64_t{3}, ins)
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{-8})) {
      return nullptr;
    } else if (((op == int64_t{3}) || (op == int64_t{142})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) >= gc_floor) &&
      (al_nth(int64_t{2}, ins) < extra_hi)) {
      const auto off = al_nth(int64_t{2}, ins);
      const auto k = al_fx_sub(al_fx_div(al_fx_sub(int64_t{0}, off), int64_t{8}), int64_t{1});
      return xa_be_x64_ccw_cold_gcs_ok_p(
        al_tail(xs),
        gc_floor,
        extra_hi,
        al_put(wr_m, off, true),
        al_if((k > max_k), [&]() { return k; }, [&]() { return max_k; }),
        cur_hdr
      );
    } else if (((op == int64_t{2}) ||
        (op == int64_t{38}) ||
        (op == int64_t{135}) ||
        (op == int64_t{143}) ||
        (op == int64_t{245}) ||
        (op == int64_t{261})) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) >= gc_floor) &&
      (al_nth(int64_t{3}, ins) < extra_hi)) {
      if (al_has(wr_m, al_nth(int64_t{3}, ins))) {
        return xa_be_x64_ccw_cold_gcs_ok_p(al_tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{9}) && (max_k > int64_t{0}) && (cur_hdr < max_k)) {
      return nullptr;
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{14}:
          {
            return ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
              (al_nth(int64_t{3}, ins) >= gc_floor) &&
              (al_nth(int64_t{3}, ins) < extra_hi));
          }
          case int64_t{39}:
          case int64_t{72}:
          case int64_t{73}:
          case int64_t{74}:
          case int64_t{96}:
          case int64_t{98}:
          case int64_t{115}:
          case int64_t{136}:
          case int64_t{144}:
          case int64_t{151}:
          {
            return (al_nth(int64_t{1}, ins) == int64_t{5});
          }
          case int64_t{81}:
          case int64_t{95}:
          case int64_t{97}:
          case int64_t{114}:
          {
            return (al_nth(int64_t{2}, ins) == int64_t{5});
          }
          case int64_t{40}:
          case int64_t{42}:
          case int64_t{44}:
          case int64_t{120}:
          case int64_t{148}:
          case int64_t{187}:
          case int64_t{196}:
          case int64_t{197}:
          case int64_t{210}:
          {
            return ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}));
          }
          case int64_t{41}:
          case int64_t{43}:
          case int64_t{45}:
          case int64_t{188}:
          case int64_t{190}:
          case int64_t{211}:
          {
            return ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5}));
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return nullptr;
    } else {
      return xa_be_x64_ccw_cold_gcs_ok_p(al_tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr);
    }
  }
}

/// Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
/// out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
/// caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
/// strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
[[nodiscard]] AlVal xa_be_x64_cold_call_wrap(auto ir, auto air_l_fn, auto fr, auto gcd_cold_m, auto clo_self_vids, auto has_jtbl_p, auto has_fp_get_p, auto call_arity_m, auto cmod) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    al_is_null(gcd_cold_m) ||
    (al_len(gcd_cold_m) == int64_t{0}) ||
    al_truthy(has_jtbl_p) ||
    al_truthy(has_fp_get_p) ||
    (!al_is_null(xa_be_x64_fr_prof_fid(fr))) ||
    al_truthy(xa_be_x64_fr_has_simd(fr)) ||
    (xa_be_x64_fr_alloca_base(fr) < int64_t{0}) ||
    al_is_pair(clo_self_vids) ||
    ((!al_is_null(air_l_fn)) &&
      al_truthy([&]() -> AlVal {
        const auto rg = xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), int64_t{0});
        return ((rg >= int64_t{2}) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "raw-mv")) &&
            (rg <= int64_t{4}) &&
            al_is_null(xa_be_x64_fr_saved_roots(fr)))));
      }())) ||
    ((!al_is_null(cmod)) && al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) ||
    al_truthy(xa_cmod_sandbox_p(cmod))) {
    return al_cons(ir, cmod);
  } else {
    const auto pk = xa_be_x64_count_params_kinds(xa_air_fn_params(air_l_fn), int64_t{0}, int64_t{0});
    const auto gcnt = al_head(pk);
    const auto sc = al_if((gcnt <= int64_t{6}), [&]() { return xa_be_x64_ccw_split_cold(ir, gcd_cold_m, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(sc)) {
      return al_cons(ir, cmod);
    } else {
      const auto hot_ir = al_head(sc);
      const auto cold_ir = al_tail(sc);
      if (!(al_truthy(xa_be_x64_ccw_check_cold(cold_ir, nullptr)))) {
        return al_cons(ir, cmod);
      } else {
        const auto sp = xa_be_x64_ccw_split_pro(hot_ir, int64_t{0}, nullptr, nullptr, int64_t{0}, nullptr);
        if (al_is_null(sp)) {
          return al_cons(ir, cmod);
        } else {
          const auto pre_pro = al_nth(int64_t{0}, sp);
          const auto pro_frame = al_nth(int64_t{1}, sp);
          const auto hot_body = al_nth(int64_t{2}, sp);
          const auto cs_offs = al_nth(int64_t{3}, sp);
          const auto k_cs = xa_list_len(cs_offs);
          const auto n_tot = xa_be_x64_fr_n_tot(fr);
          const auto unroll_p = al_and(xa_be_x64_fr_counted_p(fr), [&]() -> AlVal { return (n_tot > k_cs); });
          const auto pro_use = al_if(al_truthy(unroll_p), [&]() { return xa_be_x64_ccw_unroll_gcd_pro(pro_frame, n_tot, al_fx_sub(n_tot, k_cs), nullptr); }, [&]() { return pro_frame; });
          const auto gc_floor = al_if(al_truthy(xa_be_x64_fr_counted_p(fr)), [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, n_tot)); }, [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, k_cs)); });
          const auto extra_gc_ok = al_and(
            (!al_is_null(pro_use)),
            [&]() -> AlVal {
              return al_or(
                (!al_truthy(unroll_p)),
                [&]() -> AlVal {
                  return xa_be_x64_ccw_cold_gcs_ok_p(
                    cold_ir,
                    gc_floor,
                    al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, k_cs)),
                    AlMap{},
                    int64_t{0},
                    int64_t{0}
                  );
                }
              );
            }
          );
          const auto cs_set = xa_be_x64_ccw_cs_set(cs_offs, AlMap{});
          const auto ec = xa_be_x64_ccw_peel_entry_copies(hot_body, cs_set, AlMap{});
          const auto entry_copy_m = al_head(ec);
          const auto hot_after_ec = al_tail(ec);
          const auto hot_lbls = xa_be_x64_ccw_collect_lbls(hot_body, AlMap{});
          const auto cold_lbls = xa_be_x64_ccw_collect_lbls(cold_ir, AlMap{});
          const auto hs = [&]() -> AlVal {
            if (al_truthy(extra_gc_ok)) {
              return xa_be_x64_ccw_scan_hot(
                hot_after_ec,
                cs_offs,
                gc_floor,
                cold_lbls,
                hot_lbls,
                int64_t{0},
                AlMap{},
                AlMap{}
              );
            } else {
              return nullptr;
            }
          }();
          if (al_is_null(hs) || (al_len(al_nth(int64_t{2}, hs)) == int64_t{0})) {
            return al_cons(ir, cmod);
          } else {
            const auto used_m0 = al_nth(int64_t{0}, hs);
            const auto raw_m = al_nth(int64_t{1}, hs);
            const auto hc_m = al_nth(int64_t{2}, hs);
            const auto rg = al_if(al_is_null(air_l_fn), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), int64_t{0}); });
            const auto used_m = (used_m0 | [&]() -> AlVal {
              if (rg >= int64_t{4}) {
                return int64_t{262};
              } else if (rg == int64_t{3}) {
                return int64_t{6};
              } else if (rg == int64_t{2}) {
                return int64_t{4};
              } else {
                return int64_t{0};
              }
            }());
            const auto entry_arg_m = xa_be_x64_ccw_entry_mask(gcnt);
            const auto ca = xa_be_x64_ccw_assign_cs(cs_offs, entry_copy_m, used_m, entry_arg_m, int64_t{0}, AlMap{});
            if (al_is_null(ca)) {
              return al_cons(ir, cmod);
            } else {
              const auto cs_remap = al_nth(int64_t{0}, ca);
              const auto taken_m = al_nth(int64_t{1}, ca);
              const auto raw_offs = al_map_keys(raw_m);
              const auto raw_remap = xa_be_x64_ccw_assign_raw(raw_offs, used_m, entry_arg_m, taken_m, AlMap{});
              if (al_is_null(raw_remap) || (!(al_truthy(xa_be_x64_ccw_cold_fdead_ok_p(cold_ir, hc_m))))) {
                return al_cons(ir, cmod);
              } else {
                const auto lv_sp = xa_be_x64_lv_split(
                  ir,
                  nullptr,
                  nullptr,
                  int64_t{0},
                  nullptr,
                  nullptr,
                  nullptr,
                  nullptr,
                  nullptr,
                  AlMap{}
                );
                const auto lv_blks_raw = al_nth(int64_t{0}, lv_sp);
                const auto lv_l2b = al_nth(int64_t{1}, lv_sp);
                const auto lv_rmask = [&]() -> AlVal {
                  if (al_truthy(al_nth(int64_t{2}, lv_sp)) ||
                    ((!al_is_null(air_l_fn)) &&
                      (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), int64_t{0}) >= int64_t{2}))) {
                    return int64_t{61759};
                  } else {
                    return int64_t{61497};
                  }
                }();
                const auto lv_blks = al_if(al_is_null(lv_blks_raw), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_prep_blks(lv_blks_raw, lv_l2b, call_arity_m, lv_rmask, nullptr); });
                const auto lv_in = al_if(al_is_null(lv_blks), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_solve(lv_blks, al_len(lv_blks)); });
                if (al_is_null(lv_in)) {
                  return al_cons(ir, cmod);
                } else {
                  const auto hc_tgts = al_map_keys(hc_m);
                  const auto all_hot_m = (taken_m | xa_be_x64_ccw_vals_mask(raw_offs, raw_remap, int64_t{0}));
                  const auto cold_lu = xa_be_x64_ccw_cold_live_u(hc_tgts, lv_l2b, lv_in, int64_t{0});
                  if (!((cold_lu & (all_hot_m & entry_arg_m)) == int64_t{0})) {
                    return al_cons(ir, cmod);
                  } else {
                    const auto ha = xa_be_x64_ccw_alloc_hc(hc_tgts, AlMap{}, cmod);
                    const auto hc_lbl_m = al_head(ha);
                    const auto cmod1 = al_tail(ha);
                    const auto cr = xa_be_x64_ccw_rw_cold(cold_ir, hot_lbls, AlMap{}, cmod1, nullptr);
                    const auto cold_rw0 = al_nth(int64_t{0}, cr);
                    const auto ch_m = al_nth(int64_t{1}, cr);
                    const auto cmod2 = al_nth(int64_t{2}, cr);
                    const auto cold_rw = al_if(al_truthy(unroll_p), [&]() { return xa_be_x64_ccw_strip_hdr_st(cold_rw0, nullptr); }, [&]() { return cold_rw0; });
                    const auto cs_all_m = xa_be_x64_ccw_cs_mask(cs_offs, int64_t{0});
                    const auto seed_ch = xa_be_x64_ccw_def_seed_ch(al_map_keys(ch_m), cs_all_m, AlMap{}, AlMap{}, AlMap{});
                    const auto hdefs = xa_be_x64_ccw_def_fix(
                      hot_body,
                      cs_offs,
                      cs_all_m,
                      cold_lbls,
                      hot_lbls,
                      al_nth(int64_t{0}, seed_ch),
                      al_nth(int64_t{1}, seed_ch),
                      al_nth(int64_t{2}, seed_ch),
                      AlMap{},
                      AlMap{},
                      AlMap{},
                      int64_t{16}
                    );
                    if (al_is_null(hdefs) ||
                      (!(al_truthy(xa_be_x64_ccw_hc_defs_ok_p(
                        hc_tgts,
                        cs_all_m,
                        lv_l2b,
                        lv_in,
                        al_nth(int64_t{0}, hdefs),
                        al_nth(int64_t{1}, hdefs),
                        al_nth(int64_t{2}, hdefs)
                      ))))) {
                      return al_cons(ir, cmod);
                    } else {
                      const auto hot_rw = xa_be_x64_ccw_rw_hot(
                        hot_body,
                        cs_offs,
                        cs_remap,
                        raw_remap,
                        hc_lbl_m,
                        lv_l2b,
                        lv_in,
                        nullptr
                      );
                      const auto hc_br = xa_be_x64_ccw_build_hc(
                        hc_tgts,
                        pro_use,
                        cs_offs,
                        cs_remap,
                        raw_offs,
                        raw_remap,
                        hc_lbl_m,
                        lv_l2b,
                        lv_in,
                        al_nth(int64_t{0}, hdefs),
                        al_nth(int64_t{1}, hdefs),
                        nullptr
                      );
                      const auto ch_br = xa_be_x64_ccw_build_ch(
                        al_map_keys(ch_m),
                        ch_m,
                        cs_offs,
                        cs_remap,
                        raw_offs,
                        raw_remap,
                        nullptr
                      );
                      const auto out_ir = xa_append_fast(
                        pre_pro,
                        xa_append_fast(hot_rw, xa_append_fast(hc_br, xa_append_fast(cold_rw, ch_br)))
                      );
                      return al_cons(out_ir, cmod2);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/// True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function.
// local
[[nodiscard]] AlVal xa_be_x64_crf_cs_p(auto r) {
  return ((r == int64_t{3}) ||
    (r == int64_t{12}) ||
    (r == int64_t{13}) ||
    (r == int64_t{14}) ||
    (r == int64_t{15}));
}

/// Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_match_saves(auto xs, auto seen, auto acc) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    (al_head(al_head(xs)) == int64_t{3}) &&
    (al_nth(int64_t{1}, al_head(xs)) == int64_t{5}) &&
    (al_nth(int64_t{2}, al_head(xs)) < int64_t{-8}) &&
    al_truthy(xa_be_x64_crf_cs_p(al_nth(int64_t{3}, al_head(xs)))) &&
    (!(al_has(seen, al_nth(int64_t{3}, al_head(xs)))))) {
    const auto off = al_nth(int64_t{2}, al_head(xs));
    const auto r = al_nth(int64_t{3}, al_head(xs));
    return xa_be_x64_crf_match_saves(
      al_tail(xs),
      al_put(seen, r, true),
      al_cons(al_cons(off, r), acc)
    );
  } else {
    return al_cons(al_reverse(acc), xs);
  }
}

/// Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_crf_match_pro(auto xs) {
  if (al_is_pair(xs) &&
    al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_head(al_tail(al_tail(xs)))) &&
    (al_head(al_head(al_tail(al_tail(xs)))) == int64_t{20})) {
    const auto r0 = al_tail(al_tail(al_tail(xs)));
    const auto r1 = [&]() -> AlVal {
      if (al_is_pair(r0) &&
        al_is_pair(al_head(r0)) &&
        (al_head(al_head(r0)) == int64_t{12}) &&
        (al_nth(int64_t{1}, al_head(r0)) == int64_t{4})) {
        return al_tail(r0);
      } else {
        return r0;
      }
    }();
    return xa_be_x64_crf_match_saves(r1, AlMap{}, nullptr);
  } else {
    return nullptr;
  }
}

/// Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_crf_match_epi(auto xs, auto saves) {
  if (al_is_null(saves)) {
    if (al_is_pair(xs) &&
      al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_head(al_tail(xs)), sexp(int64_t{19}, int64_t{5})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_equal(al_head(al_tail(al_tail(xs))), sexp(int64_t{21}))) {
      return al_tail(al_tail(xs));
    } else {
      return nullptr;
    }
  } else {
    const auto sv = al_head(saves);
    if (al_is_pair(xs) &&
      al_is_pair(al_head(xs)) &&
      (al_head(al_head(xs)) == int64_t{2}) &&
      (al_nth(int64_t{1}, al_head(xs)) == al_tail(sv)) &&
      (al_nth(int64_t{2}, al_head(xs)) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(xs)) == al_head(sv))) {
      return xa_be_x64_crf_match_epi(al_tail(xs), al_tail(saves));
    } else {
      return xa_be_x64_crf_match_epi(xs, al_tail(saves));
    }
  }
}

/// True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
/// or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
// local
[[nodiscard]] AlVal xa_be_x64_crf_bad_ins_p(auto ins) {
  const auto op = al_head(ins);
  if ((op == int64_t{0}) ||
    (op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}) ||
    (op == int64_t{21}) ||
    (op == int64_t{50}) ||
    (op == int64_t{51}) ||
    (op == int64_t{52}) ||
    (op == int64_t{75}) ||
    (op == int64_t{150}) ||
    (op == int64_t{186}) ||
    (op == int64_t{191})) {
    return nullptr;
  } else if ((op == int64_t{18}) ||
    (op == int64_t{19}) ||
    (op == int64_t{20}) ||
    (op == int64_t{53}) ||
    (op == int64_t{54}) ||
    (op == int64_t{55}) ||
    (op == int64_t{243}) ||
    (op == int64_t{244}) ||
    (op == int64_t{59}) ||
    (op == int64_t{60}) ||
    (op == int64_t{103}) ||
    al_is_null(al_tail(ins))) {
    return true;
  } else {
    return xa_be_x64_crf_any_spbp_p(al_tail(ins), op, int64_t{1});
  }
}

/// True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`).
// local
[[nodiscard]] AlVal xa_be_x64_crf_any_spbp_p(auto args, auto op, auto p) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto is_reg = al_and(
      al_is_int(a),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{1}:
              case int64_t{22}:
              case int64_t{23}:
              case int64_t{24}:
              case int64_t{25}:
              case int64_t{26}:
              case int64_t{27}:
              case int64_t{28}:
              case int64_t{263}:
              case int64_t{29}:
              case int64_t{30}:
              case int64_t{37}:
              case int64_t{56}:
              case int64_t{69}:
              case int64_t{78}:
              case int64_t{139}:
              case int64_t{189}:
              case int64_t{163}:
              {
                return ((p == int64_t{1}) || (p == int64_t{2}));
              }
              case int64_t{2}:
              case int64_t{14}:
              case int64_t{38}:
              case int64_t{135}:
              case int64_t{143}:
              case int64_t{245}:
              case int64_t{261}:
              {
                return ((p == int64_t{1}) || (p == int64_t{2}));
              }
              case int64_t{3}:
              case int64_t{39}:
              case int64_t{136}:
              case int64_t{144}:
              case int64_t{72}:
              case int64_t{73}:
              case int64_t{74}:
              {
                return ((p == int64_t{1}) || (p == int64_t{3}));
              }
              case int64_t{4}:
              case int64_t{10}:
              case int64_t{11}:
              case int64_t{12}:
              case int64_t{13}:
              case int64_t{31}:
              case int64_t{32}:
              case int64_t{33}:
              case int64_t{34}:
              case int64_t{35}:
              case int64_t{36}:
              case int64_t{57}:
              case int64_t{58}:
              case int64_t{61}:
              case int64_t{62}:
              case int64_t{63}:
              case int64_t{64}:
              case int64_t{65}:
              case int64_t{66}:
              case int64_t{238}:
              case int64_t{67}:
              case int64_t{70}:
              case int64_t{137}:
              case int64_t{138}:
              case int64_t{207}:
              case int64_t{141}:
              case int64_t{142}:
              case int64_t{183}:
              {
                return (p == int64_t{1});
              }
              case int64_t{15}:
              case int64_t{16}:
              case int64_t{17}:
              {
                if (op == int64_t{17}) {
                  return (p == int64_t{2});
                } else {
                  return (p == int64_t{1});
                }
              }
              case int64_t{40}:
              case int64_t{42}:
              case int64_t{44}:
              case int64_t{120}:
              case int64_t{148}:
              case int64_t{187}:
              case int64_t{190}:
              case int64_t{246}:
              case int64_t{247}:
              {
                return ((p == int64_t{1}) || (p == int64_t{2}) || (p == int64_t{3}));
              }
              case int64_t{41}:
              case int64_t{43}:
              case int64_t{45}:
              case int64_t{188}:
              case int64_t{248}:
              {
                return ((p == int64_t{1}) || (p == int64_t{2}) || (p == int64_t{3}));
              }
              case int64_t{76}:
              case int64_t{145}:
              {
                return ((p == int64_t{2}) || (p == int64_t{3}));
              }
              case int64_t{77}:
              {
                return ((p == int64_t{1}) || (p == int64_t{2}));
              }
              case int64_t{71}:
              case int64_t{140}:
              {
                return (p == int64_t{2});
              }
              default: break;
            }
          }
          return true;
        }();
      }
    );
    if (al_truthy(is_reg) && ((a == int64_t{4}) || (a == int64_t{5}))) {
      return true;
    } else {
      return xa_be_x64_crf_any_spbp_p(al_tail(args), op, al_fx_add(p, int64_t{1}));
    }
  }
}

/// Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected.
// local
[[nodiscard]] AlVal xa_be_x64_crf_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else if (al_head(al_head(xs)) == int64_t{0}) {
    return xa_be_x64_crf_lbls(al_tail(xs), al_put(m, al_nth(int64_t{1}, al_head(xs)), true));
  } else {
    return xa_be_x64_crf_lbls(al_tail(xs), m);
  }
}

/// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
/// (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
[[nodiscard]] AlVal xa_be_x64_crf_ins_cs_mask(auto ins) {
  const auto op = al_head(ins);
  if ((op == int64_t{0}) ||
    (op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}) ||
    (op == int64_t{21}) ||
    (op == int64_t{50}) ||
    (op == int64_t{51}) ||
    (op == int64_t{52}) ||
    (op == int64_t{75}) ||
    (op == int64_t{150}) ||
    (op == int64_t{186}) ||
    (op == int64_t{191})) {
    return int64_t{0};
  } else if (al_is_null(al_tail(ins))) {
    return int64_t{61448};
  } else {
    return xa_be_x64_crf_args_cs_mask(al_tail(ins), op, int64_t{1}, int64_t{0});
  }
}

/// Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted.
// local
[[nodiscard]] AlVal xa_be_x64_crf_args_cs_mask(auto args, auto op, auto p, auto mask) {
  if (al_is_null(args)) {
    return mask;
  } else {
    const auto a = al_head(args);
    const auto kind = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          case int64_t{22}:
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{28}:
          case int64_t{263}:
          case int64_t{29}:
          case int64_t{30}:
          case int64_t{37}:
          case int64_t{56}:
          case int64_t{69}:
          case int64_t{78}:
          case int64_t{139}:
          case int64_t{189}:
          case int64_t{163}:
          {
            if ((p == int64_t{1}) || (p == int64_t{2})) {
              return int64_t{1};
            } else {
              return int64_t{0};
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
            if ((p == int64_t{1}) || (p == int64_t{2})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{3}:
          case int64_t{39}:
          case int64_t{136}:
          case int64_t{144}:
          case int64_t{72}:
          case int64_t{73}:
          case int64_t{74}:
          {
            if ((p == int64_t{1}) || (p == int64_t{3})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{4}:
          case int64_t{10}:
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{13}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          case int64_t{57}:
          case int64_t{58}:
          case int64_t{61}:
          case int64_t{62}:
          case int64_t{63}:
          case int64_t{64}:
          case int64_t{65}:
          case int64_t{66}:
          case int64_t{238}:
          case int64_t{67}:
          case int64_t{70}:
          case int64_t{137}:
          case int64_t{138}:
          case int64_t{207}:
          case int64_t{141}:
          case int64_t{142}:
          case int64_t{183}:
          {
            if (p == int64_t{1}) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{17}:
          {
            if (al_truthy(((op == int64_t{17}) ? (p == int64_t{2}) : (p == int64_t{1})))) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{40}:
          case int64_t{42}:
          case int64_t{44}:
          case int64_t{120}:
          case int64_t{148}:
          case int64_t{187}:
          case int64_t{190}:
          case int64_t{246}:
          case int64_t{247}:
          {
            if ((p == int64_t{1}) || (p == int64_t{2}) || (p == int64_t{3})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{41}:
          case int64_t{43}:
          case int64_t{45}:
          case int64_t{188}:
          case int64_t{248}:
          {
            if ((p == int64_t{1}) || (p == int64_t{2}) || (p == int64_t{3})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{76}:
          case int64_t{145}:
          {
            if ((p == int64_t{2}) || (p == int64_t{3})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{77}:
          {
            if ((p == int64_t{1}) || (p == int64_t{2})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          case int64_t{71}:
          case int64_t{140}:
          {
            if (p == int64_t{2}) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }
          default: break;
        }
      }
      return int64_t{2};
    }();
    if (kind == int64_t{2}) {
      return int64_t{61448};
    } else if ((kind == int64_t{1}) && al_is_int(a) && al_truthy(xa_be_x64_crf_cs_p(a))) {
      return xa_be_x64_crf_args_cs_mask(
        al_tail(args),
        op,
        al_fx_add(p, int64_t{1}),
        (mask | al_shl(int64_t{1}, a))
      );
    } else {
      return xa_be_x64_crf_args_cs_mask(al_tail(args), op, al_fx_add(p, int64_t{1}), mask);
    }
  }
}

/// Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_filter_saves(auto saves, auto used_cs, auto acc) {
  if (al_is_null(saves)) {
    return al_reverse(acc);
  } else {
    const auto sv = al_head(saves);
    return xa_be_x64_crf_filter_saves(
      al_tail(saves),
      used_cs,
      al_if((!((used_cs & al_shl(int64_t{1}, al_tail(sv))) == int64_t{0})), [&]() { return al_cons(sv, acc); }, [&]() { return acc; })
    );
  }
}

/// True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header.
// local
[[nodiscard]] AlVal xa_be_x64_crf_has_heap_p(auto saves) {
  if (al_is_null(saves)) {
    return nullptr;
  } else if ((al_tail(al_head(saves)) == int64_t{12}) || (al_tail(al_head(saves)) == int64_t{13})) {
    return true;
  } else {
    return xa_be_x64_crf_has_heap_p(al_tail(saves));
  }
}

/// Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
/// and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_crf_scan(auto xs, auto lbls, auto pro_saves, auto has_ret_call, auto has_trap_call, auto has_trap_jmp, auto used_cs) {
  if (al_is_null(xs)) {
    if (al_is_null(pro_saves)) {
      return nullptr;
    } else {
      return al_list(al_head(pro_saves), has_ret_call, has_trap_call, has_trap_jmp, used_cs);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_is_null(pro_saves) &&
      al_equal(ins, sexp(int64_t{70}, int64_t{11}, int64_t{504})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_head(al_tail(xs)), sexp(int64_t{22}, int64_t{4}, int64_t{11})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_equal(al_head(al_tail(al_tail(xs))), sexp(int64_t{5}, "be", "rt_sb_stack_err"))) {
      return xa_be_x64_crf_scan(
        al_tail(al_tail(al_tail(xs))),
        lbls,
        pro_saves,
        has_ret_call,
        has_trap_call,
        has_trap_jmp,
        used_cs
      );
    } else if (al_is_null(pro_saves) && al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
      const auto pm = xa_be_x64_crf_match_pro(xs);
      if (al_is_null(pm)) {
        return nullptr;
      } else {
        return xa_be_x64_crf_scan(
          al_tail(pm),
          lbls,
          al_list(al_head(pm)),
          has_ret_call,
          has_trap_call,
          has_trap_jmp,
          used_cs
        );
      }
    } else if ((!al_is_null(pro_saves)) &&
      al_truthy([&]() -> AlVal {
        const auto em = xa_be_x64_crf_match_epi(xs, al_head(pro_saves));
        return (!al_is_null(em));
      }())) {
      return xa_be_x64_crf_scan(
        al_tail(xa_be_x64_crf_match_epi(xs, al_head(pro_saves))),
        lbls,
        pro_saves,
        has_ret_call,
        has_trap_call,
        has_trap_jmp,
        used_cs
      );
    } else if (op == int64_t{9}) {
      if (al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          has_ret_call,
          true,
          has_trap_jmp,
          used_cs
        );
      } else {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          true,
          has_trap_call,
          has_trap_jmp,
          used_cs
        );
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if (al_has(lbls, tgt)) {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          has_ret_call,
          has_trap_call,
          has_trap_jmp,
          used_cs
        );
      } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          has_ret_call,
          has_trap_call,
          true,
          used_cs
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_has(lbls, tgt)) {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          has_ret_call,
          has_trap_call,
          has_trap_jmp,
          used_cs
        );
      } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
        return xa_be_x64_crf_scan(
          al_tail(xs),
          lbls,
          pro_saves,
          has_ret_call,
          has_trap_call,
          true,
          used_cs
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_crf_bad_ins_p(ins))) {
      return nullptr;
    } else {
      return xa_be_x64_crf_scan(
        al_tail(xs),
        lbls,
        pro_saves,
        has_ret_call,
        has_trap_call,
        has_trap_jmp,
        (used_cs | xa_be_x64_crf_ins_cs_mask(ins))
      );
    }
  }
}

/// Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_push_rev(auto saves, auto pad8, auto acc) {
  if (al_is_null(saves)) {
    if (al_truthy(pad8)) {
      return al_cons(sexp(int64_t{12}, int64_t{4}, int64_t{8}), acc);
    } else {
      return acc;
    }
  } else {
    return xa_be_x64_crf_push_rev(
      al_tail(saves),
      pad8,
      al_cons(al_list(int64_t{18}, al_tail(al_head(saves))), acc)
    );
  }
}

/// Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_pop_rev(auto saves, auto pad8) {
  return xa_be_x64_crf_pop_loop(
    al_reverse(saves),
    al_if(al_truthy(pad8), [&]() { return al_list(sexp(int64_t{11}, int64_t{4}, int64_t{8})); }, [&]() { return nullptr; })
  );
}

/// Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_pop_loop(auto rsaves, auto acc) {
  if (al_is_null(rsaves)) {
    return acc;
  } else {
    return xa_be_x64_crf_pop_loop(
      al_tail(rsaves),
      al_cons(al_list(int64_t{19}, al_tail(al_head(rsaves))), acc)
    );
  }
}

/// True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
/// Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_all_tail_p(auto xs, auto saves) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto op = al_head(al_head(xs));
    if ((op == int64_t{59}) || (op == int64_t{60}) || (op == int64_t{53})) {
      return nullptr;
    } else if ((op == int64_t{9}) &&
      (!(al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, al_head(xs))))))) {
      const auto tgt = al_nth(int64_t{1}, al_head(xs));
      return al_and(
        al_is_str(tgt),
        [&]() -> AlVal {
          return al_and(
            (!((al_len(tgt) >= int64_t{3}) && al_string_eq_at(tgt, int64_t{0}, "rt_"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_is_null(xa_be_x64_crf_match_epi(al_tail(xs), saves)))),
                [&]() -> AlVal {
                  return xa_be_x64_crf_all_tail_p(al_tail(xa_be_x64_crf_match_epi(al_tail(xs), saves)), saves);
                }
              );
            }
          );
        }
      );
    } else {
      return xa_be_x64_crf_all_tail_p(al_tail(xs), saves);
    }
  }
}

/// Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
/// When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
/// noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
/// When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
// local
[[nodiscard]] AlVal xa_be_x64_crf_rewrite(auto xs, auto saves, auto pro_rev, auto epi_rev, auto pad_traps, auto tail_opt, auto done_pro, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if ((!al_truthy(done_pro)) && al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5}))) {
    const auto pm = xa_be_x64_crf_match_pro(xs);
    return xa_be_x64_crf_rewrite(
      al_tail(pm),
      saves,
      pro_rev,
      epi_rev,
      pad_traps,
      tail_opt,
      true,
      al_append(pro_rev, acc)
    );
  } else if (al_truthy(tail_opt) &&
    (al_head(al_head(xs)) == int64_t{9}) &&
    (!(al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, al_head(xs))))))) {
    const auto em = xa_be_x64_crf_match_epi(al_tail(xs), saves);
    return xa_be_x64_crf_rewrite(
      al_tail(em),
      saves,
      pro_rev,
      epi_rev,
      pad_traps,
      tail_opt,
      done_pro,
      al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, al_head(xs))), acc)
    );
  } else if (al_truthy([&]() -> AlVal {
    const auto em = xa_be_x64_crf_match_epi(xs, saves);
    return (!al_is_null(em));
  }())) {
    const auto em = xa_be_x64_crf_match_epi(xs, saves);
    return xa_be_x64_crf_rewrite(
      al_tail(em),
      saves,
      pro_rev,
      epi_rev,
      pad_traps,
      tail_opt,
      done_pro,
      al_cons(sexp(int64_t{21}), al_append(epi_rev, acc))
    );
  } else if (al_truthy(pad_traps) &&
    (al_head(al_head(xs)) == int64_t{9}) &&
    al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, al_head(xs))))) {
    return xa_be_x64_crf_rewrite(
      al_tail(xs),
      saves,
      pro_rev,
      epi_rev,
      pad_traps,
      tail_opt,
      done_pro,
      al_cons(al_head(xs), al_cons(sexp(int64_t{12}, int64_t{4}, int64_t{8}), acc))
    );
  } else {
    return xa_be_x64_crf_rewrite(
      al_tail(xs),
      saves,
      pro_rev,
      epi_rev,
      pad_traps,
      tail_opt,
      done_pro,
      al_cons(al_head(xs), acc)
    );
  }
}

/// Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets.
[[nodiscard]] AlVal xa_be_x64_pp_lbl_tails(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else if (al_head(al_head(xs)) == int64_t{0}) {
    return xa_be_x64_pp_lbl_tails(
      al_tail(xs),
      al_put(m, al_nth(int64_t{1}, al_head(xs)), al_tail(xs))
    );
  } else {
    return xa_be_x64_pp_lbl_tails(al_tail(xs), m);
  }
}

/// Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies.
// local
[[nodiscard]] AlVal xa_be_x64_pp_tzcnt_coal(auto d, auto s, auto r, auto rest, int64_t fuel, auto single_ret_p, auto acc) {
  if (al_is_null(rest) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if ((op == int64_t{21}) &&
      (!(d == int64_t{0})) &&
      (!(d == int64_t{3})) &&
      (!(d == int64_t{4})) &&
      (!(d == int64_t{5})) &&
      (!(d == int64_t{12})) &&
      (!(d == int64_t{13})) &&
      (!(d == int64_t{14})) &&
      (!(d == int64_t{15})) &&
      (al_truthy(single_ret_p) ||
        ((!(d == int64_t{1})) && (!(d == int64_t{2})) && (!(d == int64_t{8}))))) {
      return xa_rev_prepend(al_cons(ins, acc), al_tail(rest));
    } else if ((op == int64_t{4}) && (!(al_head(al_tail(ins)) == r))) {
      if (al_head(al_tail(ins)) == d) {
        return xa_rev_prepend(acc, rest);
      } else {
        return xa_be_x64_pp_tzcnt_coal(
          d,
          s,
          r,
          al_tail(rest),
          al_fx_sub(fuel, int64_t{1}),
          single_ret_p,
          al_cons(ins, acc)
        );
      }
    } else if (((op == int64_t{34}) || (op == int64_t{35}) || (op == int64_t{36})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      return xa_be_x64_pp_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{57}) || (op == int64_t{58}) || (op == int64_t{67})) &&
      (!(d == int64_t{1})) &&
      (!(r == int64_t{1})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      return xa_be_x64_pp_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{23}) ||
        (op == int64_t{24}) ||
        (op == int64_t{25}) ||
        (op == int64_t{26}) ||
        (op == int64_t{27})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_head(al_tail(ins)) == d))) {
      const auto s2 = al_if((al_nth(int64_t{2}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{2}, ins); });
      return xa_be_x64_pp_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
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
      return xa_be_x64_pp_tzcnt_coal(
        d,
        s,
        r,
        al_tail(rest),
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(nins, acc)
      );
    } else if ((op == int64_t{148}) && (!(al_head(al_tail(ins)) == r)) && (!(al_head(al_tail(ins)) == d))) {
      const auto b = al_if((al_nth(int64_t{2}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{2}, ins); });
      const auto ix = al_if((al_nth(int64_t{3}, ins) == d), [&]() { return r; }, [&]() { return al_nth(int64_t{3}, ins); });
      if (ix == int64_t{4}) {
        return nullptr;
      } else {
        return xa_be_x64_pp_tzcnt_coal(
          d,
          s,
          r,
          al_tail(rest),
          al_fx_sub(fuel, int64_t{1}),
          single_ret_p,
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

/// True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags).
// local
[[nodiscard]] AlVal xa_be_x64_pp_rcx_shift_only_p(auto xs, auto lt_m, int64_t fuel, auto single_ret_p) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{57}) || (op == int64_t{58}) || (op == int64_t{67})) {
      return al_and(
        (!(al_head(al_tail(ins)) == int64_t{1})),
        [&]() -> AlVal {
          return xa_be_x64_pp_const_ret_p(int64_t{1}, al_tail(xs), int64_t{8}, single_ret_p);
        }
      );
    } else if ((op == int64_t{10}) || (op == int64_t{12}) || (op == int64_t{11}) || (op == int64_t{4})) {
      return al_and(
        (!(al_head(al_tail(ins)) == int64_t{1})),
        [&]() -> AlVal {
          return xa_be_x64_pp_rcx_shift_only_p(
            al_tail(xs),
            lt_m,
            al_fx_sub(fuel, int64_t{1}),
            single_ret_p
          );
        }
      );
    } else if (op == int64_t{22}) {
      return al_and(
        (!(al_head(al_tail(ins)) == int64_t{1})),
        [&]() -> AlVal {
          return al_and(
            (!(al_nth(int64_t{2}, ins) == int64_t{1})),
            [&]() -> AlVal {
              return xa_be_x64_pp_rcx_shift_only_p(
                al_tail(xs),
                lt_m,
                al_fx_sub(fuel, int64_t{1}),
                single_ret_p
              );
            }
          );
        }
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return al_and(
        xa_be_x64_pp_dead_at_lbl_p(int64_t{1}, al_nth(int64_t{2}, ins), lt_m, single_ret_p),
        [&]() -> AlVal {
          return xa_be_x64_pp_rcx_shift_only_p(
            al_tail(xs),
            lt_m,
            al_fx_sub(fuel, int64_t{1}),
            single_ret_p
          );
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
/// before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_pp_skip_indep(auto r, auto xs, auto lt_m, int64_t fuel, auto single_ret_p, auto acc) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{10}) && (al_head(al_tail(ins)) == r)) {
      return al_cons(acc, xs);
    } else if ((op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_pp_skip_indep(
        r,
        al_tail(xs),
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, al_nth(int64_t{2}, ins), lt_m, single_ret_p))) {
      return xa_be_x64_pp_skip_indep(
        r,
        al_tail(xs),
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{1}) ||
        (op == int64_t{2}) ||
        (op == int64_t{14}) ||
        (op == int64_t{22}) ||
        (op == int64_t{26}) ||
        (op == int64_t{28}) ||
        (op == int64_t{263}) ||
        (op == int64_t{38}) ||
        (op == int64_t{135}) ||
        (op == int64_t{143}) ||
        (op == int64_t{245}) ||
        (op == int64_t{261})) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_nth(int64_t{2}, ins) == r))) {
      return xa_be_x64_pp_skip_indep(
        r,
        al_tail(xs),
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{4}) || (op == int64_t{10}) || (op == int64_t{31}) || (op == int64_t{141})) &&
      (!(al_head(al_tail(ins)) == r))) {
      return xa_be_x64_pp_skip_indep(
        r,
        al_tail(xs),
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{140}) && (!(al_nth(int64_t{2}, ins) == r))) {
      return xa_be_x64_pp_skip_indep(
        r,
        al_tail(xs),
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        single_ret_p,
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
/// `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
/// Returns `(cons emitted-rev rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_u16_mask(auto ins, auto r1, auto lt_m, auto single_ret_p) {
  const auto r = al_head(al_tail(ins));
  if ((r == int64_t{4}) ||
    (r == int64_t{5}) ||
    al_is_null(r1) ||
    (!(al_head(al_head(r1)) == int64_t{31})) ||
    (!(al_head(al_tail(al_head(r1))) == r)) ||
    (!(al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{65535}))) ||
    al_is_null(al_tail(r1))) {
    return nullptr;
  } else {
    const auto r2 = al_tail(r1);
    const auto i2 = al_head(r2);
    const auto op2 = al_head(i2);
    if (((op2 == int64_t{5}) || (op2 == int64_t{6})) &&
      (al_equal(al_head(al_tail(i2)), "e") || al_equal(al_head(al_tail(i2)), "ne")) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r2), int64_t{16})) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_get(lt_m, al_nth(int64_t{2}, i2)), int64_t{16})) &&
      al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, al_nth(int64_t{2}, i2), lt_m, single_ret_p)) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, al_tail(r2), lt_m, int64_t{24}, single_ret_p))) {
      return al_cons(al_list(i2, al_list(int64_t{28}, r, r), ins), al_tail(r2));
    } else if (((op2 == int64_t{144}) || (op2 == int64_t{39})) &&
      (al_nth(int64_t{3}, i2) == r) &&
      (!(al_nth(int64_t{1}, i2) == r)) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, al_tail(r2), lt_m, int64_t{40}, single_ret_p)) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r2), int64_t{16}))) {
      return al_cons(al_list(i2, ins), al_tail(r2));
    } else {
      const auto sk = al_if(al_truthy(xa_be_x64_pp_flags_dead_p(r2, int64_t{16})), [&]() { return xa_be_x64_pp_skip_indep(r, r2, lt_m, int64_t{24}, single_ret_p, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(sk)) {
        return nullptr;
      } else {
        const auto pre_rev = al_head(sk);
        const auto c2 = al_tail(sk);
        const auto ci = al_head(c2);
        if (!((al_head(ci) == int64_t{10}) &&
          (al_head(al_tail(ci)) == r) &&
          al_is_int(al_nth(int64_t{2}, ci)) &&
          (al_nth(int64_t{2}, ci) >= int64_t{0}) &&
          (al_nth(int64_t{2}, ci) <= int64_t{65535}) &&
          al_is_pair(al_tail(c2)) &&
          ((al_head(al_head(al_tail(c2))) == int64_t{5}) ||
            (al_head(al_head(al_tail(c2))) == int64_t{6})) &&
          (al_equal(al_head(al_tail(al_head(al_tail(c2)))), "e") ||
            al_equal(al_head(al_tail(al_head(al_tail(c2)))), "ne")) &&
          al_truthy(xa_be_x64_pp_dead_at_tgt_p(
            r,
            al_nth(int64_t{2}, al_head(al_tail(c2))),
            lt_m,
            single_ret_p
          )) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(
            al_get(lt_m, al_nth(int64_t{2}, al_head(al_tail(c2)))),
            int64_t{16}
          )))) {
          return nullptr;
        } else {
          const auto k1 = al_nth(int64_t{2}, ci);
          const auto sk1 = al_if((k1 >= int64_t{32768}), [&]() { return (k1 - int64_t{65536}); }, [&]() { return k1; });
          const auto j1 = al_head(al_tail(c2));
          const auto r3 = al_tail(al_tail(c2));
          const auto mid = xa_append_fast(pre_rev, al_list(ins));
          if (al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, r3, lt_m, int64_t{8}, single_ret_p)) &&
            al_truthy(xa_be_x64_pp_flags_dead_p(r3, int64_t{16}))) {
            return al_cons(al_cons(j1, al_cons(al_list(int64_t{10}, r, sk1), mid)), r3);
          } else if (al_is_pair(r3) &&
            (al_head(al_head(r3)) == int64_t{10}) &&
            (al_head(al_tail(al_head(r3))) == r) &&
            al_is_int(al_nth(int64_t{2}, al_head(r3))) &&
            (al_nth(int64_t{2}, al_head(r3)) >= int64_t{0}) &&
            (al_nth(int64_t{2}, al_head(r3)) <= int64_t{65535}) &&
            al_is_pair(al_tail(r3)) &&
            ((al_head(al_head(al_tail(r3))) == int64_t{5}) ||
              (al_head(al_head(al_tail(r3))) == int64_t{6})) &&
            (al_equal(al_head(al_tail(al_head(al_tail(r3)))), "e") ||
              al_equal(al_head(al_tail(al_head(al_tail(r3)))), "ne")) &&
            al_truthy(xa_be_x64_pp_dead_at_tgt_p(
              r,
              al_nth(int64_t{2}, al_head(al_tail(r3))),
              lt_m,
              single_ret_p
            )) &&
            al_truthy(xa_be_x64_pp_flags_dead_p(
              al_get(lt_m, al_nth(int64_t{2}, al_head(al_tail(r3)))),
              int64_t{16}
            )) &&
            al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(al_tail(r3)), int64_t{16})) &&
            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(
              r,
              al_tail(al_tail(r3)),
              lt_m,
              int64_t{16},
              single_ret_p
            ))) {
            const auto k2 = al_nth(int64_t{2}, al_head(r3));
            const auto sk2 = al_if((k2 >= int64_t{32768}), [&]() { return (k2 - int64_t{65536}); }, [&]() { return k2; });
            const auto j2 = al_head(al_tail(r3));
            return al_cons(al_cons(j2, al_cons(al_list(int64_t{10}, r, sk2), al_cons(j1, al_cons(al_list(int64_t{10}, r, sk1), mid)))), al_tail(al_tail(r3)));
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Post-liveness raw micro-peepholes:
/// (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
/// (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
/// (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
// local
[[nodiscard]] AlVal xa_be_x64_pp_raw_loop(auto xs, auto lt_m, auto align32_p, auto single_ret_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{10}) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{12}) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_head(al_tail(ins));
        const auto k = al_nth(int64_t{2}, ins);
        const auto j = al_head(r1);
        const auto subi = al_head(al_tail(r1));
        return al_and(
          (al_head(al_tail(subi)) == r),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{2}, subi), k),
              [&]() -> AlVal {
                return xa_be_x64_pp_dead_at_lbl_p(r, al_nth(int64_t{2}, j), lt_m, single_ret_p);
              }
            );
          }
        );
      }())) {
      return xa_be_x64_pp_raw_loop(
        al_tail(al_tail(r1)),
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(al_head(r1), al_cons(al_head(al_tail(r1)), acc))
      );
    } else if ((op == int64_t{189}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{1}) &&
      (al_nth(int64_t{2}, al_head(r1)) == al_head(al_tail(ins))) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_head(al_tail(al_head(r1)));
        const auto d = al_head(al_tail(ins));
        return ((!(r == d)) && (!(r == int64_t{4})) && (!(r == int64_t{5})));
      }())) {
      const auto d = al_head(al_tail(ins));
      const auto s = al_nth(int64_t{2}, ins);
      const auto r = al_head(al_tail(al_head(r1)));
      const auto coal = xa_be_x64_pp_tzcnt_coal(d, s, r, al_tail(r1), int64_t{12}, single_ret_p, nullptr);
      if (al_is_null(coal)) {
        return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, al_cons(ins, acc));
      } else {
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
        return xa_be_x64_pp_raw_loop(
          coal,
          lt_m,
          align32_p,
          single_ret_p,
          al_cons(al_list(int64_t{189}, r, s), acc1)
        );
      }
    } else if ((op == int64_t{1}) &&
      (al_head(al_tail(ins)) == int64_t{11}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{1}) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{24}) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{22}) &&
      al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
      ((al_head(al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{5}) ||
        (al_head(al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{6})) &&
      al_truthy([&]() -> AlVal {
        const auto a = al_nth(int64_t{2}, ins);
        const auto b = al_nth(int64_t{2}, al_head(r1));
        const auto subi = al_head(al_tail(r1));
        const auto cmpi = al_head(al_tail(al_tail(r1)));
        const auto j = al_head(al_tail(al_tail(al_tail(r1))));
        return al_and(
          (!(a == int64_t{11})),
          [&]() -> AlVal {
            return al_and(
              (!(b == int64_t{11})),
              [&]() -> AlVal {
                return al_and(
                  (!(a == b)),
                  [&]() -> AlVal {
                    return al_and(
                      (al_head(al_tail(al_head(r1))) == a),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(al_tail(subi)) == a),
                          [&]() -> AlVal {
                            return al_and(
                              (al_nth(int64_t{2}, subi) == int64_t{11}),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_head(al_tail(cmpi)) == a),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_nth(int64_t{2}, cmpi) == int64_t{11})),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(al_nth(int64_t{2}, cmpi) == a)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xa_be_x64_pp_dead_at_lbl_p(a, al_nth(int64_t{2}, j), lt_m, single_ret_p),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xa_be_x64_pp_dead_at_lbl_p(int64_t{11}, al_nth(int64_t{2}, j), lt_m, single_ret_p),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      xa_be_x64_pp_overwrites_soon_sr_p(
                                                        a,
                                                        al_tail(al_tail(al_tail(al_tail(r1)))),
                                                        lt_m,
                                                        int64_t{10},
                                                        single_ret_p
                                                      ),
                                                      [&]() -> AlVal {
                                                        return xa_be_x64_pp_overwrites_soon_sr_p(
                                                          int64_t{11},
                                                          al_tail(al_tail(al_tail(al_tail(r1)))),
                                                          lt_m,
                                                          int64_t{10},
                                                          single_ret_p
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
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{2}, al_head(r1));
      const auto cmpi = al_head(al_tail(al_tail(r1)));
      const auto j = al_head(al_tail(al_tail(al_tail(r1))));
      const auto rest = al_tail(al_tail(al_tail(al_tail(r1))));
      return xa_be_x64_pp_raw_loop(
        rest,
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(j, al_cons(al_list(int64_t{22}, int64_t{11}, al_nth(int64_t{2}, cmpi)), al_cons(al_list(int64_t{24}, int64_t{11}, a), al_cons(al_list(int64_t{1}, int64_t{11}, b), acc))))
      );
    } else if ((op == int64_t{31}) &&
      (al_head(al_tail(ins)) == int64_t{1}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{63}) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{10}) ||
        (al_head(al_head(r1)) == int64_t{12}) ||
        (al_head(al_head(r1)) == int64_t{22})) &&
      al_truthy(xa_be_x64_pp_rcx_shift_only_p(r1, lt_m, int64_t{8}, single_ret_p))) {
      return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, acc);
    } else if ((op == int64_t{34}) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_nth(int64_t{2}, ins);
        return ((k >= int64_t{1}) && (k <= int64_t{3}));
      }()) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{23}) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      (!(al_nth(int64_t{2}, al_head(r1)) == al_head(al_tail(ins)))) &&
      (!(al_nth(int64_t{2}, al_head(r1)) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, al_head(r1)) == int64_t{5})) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{21})) {
      return xa_be_x64_pp_raw_loop(
        al_tail(r1),
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(al_list(
          int64_t{148},
          al_head(al_tail(ins)),
          al_nth(int64_t{2}, al_head(r1)),
          al_head(al_tail(ins)),
          al_nth(int64_t{2}, ins),
          int64_t{0}
        ), acc)
      );
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == int64_t{11}) &&
      (!(al_head(al_tail(ins)) == int64_t{11})) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{33}) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{-1}) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{190}) &&
      (al_nth(int64_t{3}, al_head(al_tail(r1))) == al_head(al_tail(ins))) &&
      (!(al_nth(int64_t{1}, al_head(al_tail(r1))) == al_head(al_tail(ins)))) &&
      (!(al_nth(int64_t{2}, al_head(al_tail(r1))) == al_head(al_tail(ins)))) &&
      (!(al_nth(int64_t{1}, al_head(al_tail(r1))) == int64_t{11})) &&
      (!(al_nth(int64_t{2}, al_head(al_tail(r1))) == int64_t{11})) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(
        al_head(al_tail(ins)),
        al_tail(al_tail(r1)),
        lt_m,
        int64_t{8},
        single_ret_p
      )) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(
        int64_t{11},
        al_tail(al_tail(r1)),
        lt_m,
        int64_t{8},
        single_ret_p
      ))) {
      const auto rmw = al_head(al_tail(r1));
      const auto aop = al_nth(int64_t{5}, rmw);
      const auto inv = [&]() -> AlVal {
        if ((aop == int64_t{23}) ||
          (aop == int64_t{24}) ||
          (aop == int64_t{25}) ||
          (aop == int64_t{26}) ||
          (aop == int64_t{27})) {
          return sexp(int64_t{62}, int64_t{11});
        } else {
          return sexp(int64_t{33}, int64_t{11}, int64_t{-1});
        }
      }();
      return xa_be_x64_pp_raw_loop(
        al_tail(al_tail(r1)),
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(al_list(
          int64_t{190},
          al_nth(int64_t{1}, rmw),
          al_nth(int64_t{2}, rmw),
          int64_t{11},
          al_nth(int64_t{4}, rmw),
          aop
        ), al_cons(inv, acc))
      );
    } else if ((op == int64_t{143}) &&
      (!(al_is_null(xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p))))) {
      const auto m = xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p);
      return xa_be_x64_pp_raw_loop(
        al_tail(m),
        lt_m,
        align32_p,
        single_ret_p,
        al_append(al_head(m), acc)
      );
    } else if ((op == int64_t{34}) && (!(al_is_null(xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m))))) {
      const auto m = xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m);
      return xa_be_x64_pp_raw_loop(
        al_nth(int64_t{2}, m),
        lt_m,
        align32_p,
        single_ret_p,
        al_append(al_nth(int64_t{0}, m), al_nth(int64_t{1}, m))
      );
    } else if (al_truthy(align32_p) &&
      (op == int64_t{51}) &&
      al_is_pair(acc) &&
      al_truthy([&]() -> AlVal {
        const auto pop = al_head(al_head(acc));
        return ((pop == int64_t{7}) || (pop == int64_t{8}) || (pop == int64_t{21}) || (pop == int64_t{75}));
      }()) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{0}) &&
      al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(int64_t{1}, al_head(r1)), al_tail(r1), int64_t{42}))) {
      return xa_be_x64_pp_raw_loop(
        r1,
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(sexp(int64_t{191}), acc)
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{5})) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{2}) &&
      (al_nth(int64_t{2}, al_head(r1)) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(r1)) == al_nth(int64_t{2}, ins)) &&
      (!(al_head(al_tail(al_head(r1))) == int64_t{4})) &&
      (!(al_head(al_tail(al_head(r1))) == int64_t{5}))) {
      const auto d = al_head(al_tail(al_head(r1)));
      const auto s = al_nth(int64_t{3}, ins);
      return xa_be_x64_pp_raw_loop(
        al_tail(r1),
        lt_m,
        align32_p,
        single_ret_p,
        al_if((d == s), [&]() { return al_cons(ins, acc); }, [&]() { return al_cons(al_list(int64_t{1}, d, s), al_cons(ins, acc)); })
      );
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{2}) &&
      (al_nth(int64_t{2}, al_head(r1)) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(r1)) == al_nth(int64_t{2}, ins)) &&
      (!(al_head(al_tail(al_head(r1))) == int64_t{4})) &&
      (!(al_head(al_tail(al_head(r1))) == int64_t{5}))) {
      const auto d = al_head(al_tail(al_head(r1)));
      const auto k = al_nth(int64_t{3}, ins);
      const auto rep = al_if((al_equal(k, int64_t{0}) && al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))), [&]() { return al_list(int64_t{163}, d, d); }, [&]() { return al_list(int64_t{4}, d, k); });
      return xa_be_x64_pp_raw_loop(
        al_tail(r1),
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(rep, al_cons(ins, acc))
      );
    } else if ((op == int64_t{4}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) > int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{9223372036854775807LL}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{28}) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      (al_nth(int64_t{2}, al_head(r1)) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(r1)) &&
      ((al_head(al_head(al_tail(r1))) == int64_t{5}) ||
        (al_head(al_head(al_tail(r1))) == int64_t{6})) &&
      al_truthy([&]() -> AlVal {
        const auto cc = al_head(al_tail(al_head(al_tail(r1))));
        return (al_equal(cc, "le") || al_equal(cc, "l") || al_equal(cc, "e") || al_equal(cc, "s"));
      }()) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(al_tail(r1)), int64_t{16}))) {
      return xa_be_x64_pp_raw_loop(
        al_tail(al_tail(r1)),
        lt_m,
        align32_p,
        single_ret_p,
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{2}) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{12}) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{3}) &&
      (al_nth(int64_t{1}, al_head(al_tail(r1))) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(al_tail(r1))) == al_head(al_tail(ins))) &&
      (!(al_nth(int64_t{2}, al_head(al_tail(r1))) == al_nth(int64_t{3}, ins))) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_equal(al_head(al_tail(al_tail(r1))), ins) &&
      al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
      (al_head(al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{12}) &&
      (al_head(al_tail(al_head(al_tail(al_tail(al_tail(r1)))))) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_tail(r1))))) &&
      (al_head(al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == int64_t{3}) &&
      (al_nth(int64_t{1}, al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == al_head(al_tail(ins))) &&
      (!(al_nth(int64_t{2}, al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == al_nth(int64_t{3}, ins)))) {
      const auto r = al_head(al_tail(ins));
      const auto k1 = al_nth(int64_t{2}, al_head(r1));
      const auto st1 = al_head(al_tail(r1));
      const auto k2 = al_nth(int64_t{2}, al_head(al_tail(al_tail(al_tail(r1)))));
      const auto st2 = al_head(al_tail(al_tail(al_tail(al_tail(r1)))));
      const auto rest2 = al_tail(al_tail(al_tail(al_tail(al_tail(r1)))));
      const auto dk12 = (k2 - k1);
      const auto has3 = (al_is_pair(rest2) &&
        al_equal(al_head(rest2), ins) &&
        al_is_pair(al_tail(rest2)) &&
        (al_head(al_head(al_tail(rest2))) == int64_t{12}) &&
        (al_head(al_tail(al_head(al_tail(rest2)))) == r) &&
        al_is_pair(al_tail(al_tail(rest2))) &&
        (al_head(al_head(al_tail(al_tail(rest2)))) == int64_t{3}) &&
        (al_nth(int64_t{1}, al_head(al_tail(al_tail(rest2)))) == int64_t{5}) &&
        (al_nth(int64_t{3}, al_head(al_tail(al_tail(rest2)))) == r) &&
        (!(al_nth(int64_t{2}, al_head(al_tail(al_tail(rest2)))) == al_nth(int64_t{3}, ins))));
      const auto k3 = al_if(al_truthy(has3), [&]() { return al_nth(int64_t{2}, al_head(al_tail(rest2))); }, [&]() { return int64_t{0}; });
      const auto dk23 = (k3 - k2);
      if (al_truthy(has3) &&
        al_truthy(xa_be_x64_i32_fits(dk12)) &&
        al_truthy(xa_be_x64_i32_fits(dk23)) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(al_tail(al_tail(rest2))), int64_t{16}))) {
        return xa_be_x64_pp_raw_loop(
          al_tail(al_tail(al_tail(rest2))),
          lt_m,
          align32_p,
          single_ret_p,
          al_cons(al_head(al_tail(al_tail(rest2))), al_cons(al_list(int64_t{12}, r, dk23), al_cons(st2, al_cons(al_list(int64_t{12}, r, dk12), al_cons(st1, al_cons(al_head(r1), al_cons(ins, acc)))))))
        );
      } else if (al_truthy(xa_be_x64_i32_fits(dk12)) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(rest2, int64_t{16}))) {
        return xa_be_x64_pp_raw_loop(
          rest2,
          lt_m,
          align32_p,
          single_ret_p,
          al_cons(st2, al_cons(al_list(int64_t{12}, r, dk12), al_cons(st1, al_cons(al_head(r1), al_cons(ins, acc)))))
        );
      } else {
        return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, al_cons(ins, acc));
      }
    } else {
      const auto m = xa_be_x64_pp_try_r2(ins, r1, lt_m, single_ret_p);
      if (!al_is_null(m)) {
        return xa_be_x64_pp_raw_loop(
          al_tail(m),
          lt_m,
          align32_p,
          single_ret_p,
          al_append(al_head(m), acc)
        );
      } else {
        return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, al_cons(ins, acc));
      }
    }
  }
}

/// Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
/// `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
/// preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_try_shl_lea(auto ins, auto r1, auto acc, auto lt_m) {
  const auto d = al_head(al_tail(ins));
  const auto k = al_nth(int64_t{2}, ins);
  if (al_is_null(r1) ||
    al_is_null(al_tail(r1)) ||
    (!al_is_int(k)) ||
    (k < int64_t{1}) ||
    (k > int64_t{3}) ||
    (d == int64_t{4}) ||
    (d == int64_t{5})) {
    return nullptr;
  } else {
    const auto ins1 = al_head(r1);
    const auto op1 = al_head(ins1);
    if (!(((op1 == int64_t{11}) && (al_head(al_tail(ins1)) == d)) ||
      ((op1 == int64_t{14}) &&
        (al_nth(int64_t{2}, ins1) == d) &&
        (!(al_head(al_tail(ins1)) == int64_t{4})) &&
        (!(al_head(al_tail(ins1)) == int64_t{5}))))) {
      return nullptr;
    } else {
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
        const auto same_slot = al_and(
          skip_ld,
          [&]() -> AlVal {
            return (al_is_pair(acc) &&
              (al_head(al_head(acc)) == int64_t{2}) &&
              (al_head(al_tail(al_head(acc))) == d) &&
              (al_nth(int64_t{2}, al_head(acc)) == int64_t{5}) &&
              (al_nth(int64_t{3}, al_head(acc)) == al_nth(int64_t{3}, m1)) &&
              (!(al_head(al_tail(m1)) == int64_t{4})) &&
              (!(al_head(al_tail(m1)) == int64_t{5})));
          }
        );
        if ((other >= int64_t{0}) &&
          al_truthy(xa_be_x64_i32_fits(sum)) &&
          (!((other == int64_t{5}) && (sum < int64_t{0}))) &&
          ((!al_truthy(skip_ld)) ||
            ((!(al_head(al_tail(m1)) == other)) && (!(al_head(al_tail(m1)) == dst)))) &&
          ((dst == d) || al_truthy(xa_be_x64_pp_overwrites_soon_p(d, r3, lt_m, int64_t{8}))) &&
          ((treg == d) ||
            (dst == treg) ||
            al_truthy(xa_be_x64_pp_overwrites_soon_p(treg, r3, lt_m, int64_t{8}))) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(r3, int64_t{16}))) {
          if (al_truthy(same_slot)) {
            return al_list(
              al_list(al_list(int64_t{148}, dst, other, al_head(al_tail(m1)), k, sum), m1),
              al_tail(acc),
              r3
            );
          } else {
            const auto nlea = al_list(int64_t{148}, dst, other, d, k, sum);
            return al_list(
              al_if(al_truthy(skip_ld), [&]() { return al_list(nlea, m1); }, [&]() { return al_list(nlea); }),
              acc,
              r3
            );
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`.
[[nodiscard]] AlVal xa_be_x64_lf_emit_fold4(auto pipe_y, auto hi_y, auto t_y, auto k_out, auto fold, auto acc) {
  const auto a1 = xa_rev_prepend(
    fold,
    al_cons(al_list(int64_t{260}, k_out, pipe_y), al_cons(al_list(int64_t{258}, hi_y, pipe_y, int64_t{1}), acc))
  );
  const auto a2 = xa_rev_prepend(
    fold,
    al_cons(al_list(int64_t{260}, k_out, t_y), al_cons(al_list(int64_t{255}, t_y, pipe_y, int64_t{238}), a1))
  );
  const auto a3 = xa_rev_prepend(fold, al_cons(al_list(int64_t{260}, k_out, hi_y), a2));
  return xa_rev_prepend(
    fold,
    al_cons(al_list(int64_t{260}, k_out, t_y), al_cons(al_list(int64_t{255}, t_y, hi_y, int64_t{238}), a3))
  );
}

/// Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_sc_lanes(auto dst, auto base, auto u_idx, auto disp, auto lane0, int64_t j, auto acc) {
  if (j < int64_t{0}) {
    return acc;
  } else {
    return xa_be_x64_lf_sc_lanes(
      dst,
      base,
      u_idx,
      disp,
      lane0,
      al_fx_sub(j, int64_t{1}),
      al_cons(al_cons(al_list(
        int64_t{187},
        dst,
        base,
        u_idx,
        (disp + al_fx_add(int64_t{32}, al_fx_mul(int64_t{8}, j)))
      ), lane0), acc)
    );
  }
}

/// True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`).
[[nodiscard]] AlVal xa_be_x64_lf_has_mul_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{37}) || (al_head(al_head(xs)) == int64_t{77})) {
    return true;
  } else {
    return xa_be_x64_lf_has_mul_p(al_tail(xs));
  }
}

/// Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_fold_lanes(auto py, auto hi, auto ty, auto k_out, auto fold) {
  return al_list(
    al_cons(al_list(int64_t{258}, hi, py, int64_t{1}), al_cons(al_list(int64_t{260}, k_out, py), fold)),
    al_cons(al_list(int64_t{255}, ty, py, int64_t{238}), al_cons(al_list(int64_t{260}, k_out, ty), fold)),
    al_cons(al_list(int64_t{260}, k_out, hi), fold),
    al_cons(al_list(int64_t{255}, ty, hi, int64_t{238}), al_cons(al_list(int64_t{260}, k_out, ty), fold))
  );
}

/// Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
/// with folding `psrc`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_pipe_step(auto base, auto u_idx, auto ndisp, auto prep_fwd, auto psrc, auto hi, auto ty, auto k_out, auto fold, auto acc) {
  return xa_be_x64_avx_interleave(
    xa_be_x64_lf_fold_lanes(psrc, hi, ty, k_out, fold),
    prep_fwd,
    int64_t{4},
    al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, ndisp, int64_t{0}, int64_t{3}), acc)
  );
}

/// Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil.
[[nodiscard]] AlVal xa_be_x64_lf_build_hyb64(auto lh, auto lf, auto u_idx, auto lim2, auto pins, auto n2, auto tdag, auto u1, auto orig_rev, auto cmod) {
  const auto kind = al_nth(int64_t{0}, lf);
  const auto cnt = al_nth(int64_t{1}, lf);
  const auto lim = al_nth(int64_t{2}, lf);
  const auto idx_r = al_nth(int64_t{3}, lf);
  const auto step = al_nth(int64_t{4}, lf);
  const auto base = al_nth(int64_t{5}, lf);
  const auto disp = al_nth(int64_t{6}, lf);
  const auto inv_consts = al_nth(int64_t{8}, lf);
  const auto k_out = al_nth(int64_t{9}, lf);
  const auto k_tid = al_nth(int64_t{10}, lf);
  const auto fold = al_nth(int64_t{11}, lf);
  const auto dst = al_nth(int64_t{15}, lf);
  const auto lane0 = al_nth(int64_t{16}, lf);
  const auto pipe_y = n2;
  const auto hi_y = al_fx_add(n2, int64_t{1});
  const auto t_y = al_fx_add(n2, int64_t{2});
  const auto fys = al_tail(xa_be_x64_avx_free_list(al_fx_add(n2, int64_t{3}), nullptr));
  const auto loc0 = al_vec_set(al_i64_vec_make(al_len(tdag), int64_t{-1}), int64_t{0}, int64_t{0});
  const auto dr = xa_be_x64_avx_emit_v256_loop(
    int64_t{1},
    al_len(tdag),
    tdag,
    nullptr,
    u1,
    al_i64_vec_make(int64_t{1}, int64_t{0}),
    loc0,
    pins,
    nullptr,
    nullptr,
    fys,
    nullptr
  );
  if (al_is_null(dr)) {
    return nullptr;
  } else {
    const auto prep_rev = xa_be_x64_avx_retarget_y(
      al_nth(int64_t{4}, dr),
      al_vec_ref(al_nth(int64_t{0}, dr), k_tid),
      pipe_y
    );
    const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, cmod, nullptr);
    const auto ls = al_head(al);
    const auto cm1 = al_tail(al);
    const auto l_vec = al_nth(int64_t{0}, ls);
    const auto l_sc = al_nth(int64_t{1}, ls);
    const auto l_done = al_nth(int64_t{2}, ls);
    const auto p0 = al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_list(al_list(int64_t{0}, lh))));
    const auto p1 = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, u_idx, step), al_cons(al_list(int64_t{1}, u_idx, lim), p0))); }, [&]() { return p0; });
    const auto p2 = al_cons(al_list(int64_t{5}, "l", l_sc), al_cons(al_list(int64_t{10}, u_idx, al_fx_mul(int64_t{4}, step)), al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{24}, u_idx, cnt), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{1}, u_idx, lim); }, [&]() { return al_list(int64_t{4}, u_idx, lim); }), p1)))));
    const auto p2b = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{12}, lim2, al_fx_mul(int64_t{2}, step)), al_cons(al_list(int64_t{1}, lim2, lim), p2))); }, [&]() { return p2; });
    const auto p3 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, u_idx, u_idx), al_cons(al_list(int64_t{16}, u_idx, "rt_has_avx2_fma"), p2b)));
    const auto p4 = xa_be_x64_avx_emit_v256_masks(
      pins,
      xa_be_x64_avx_emit_consts(
        inv_consts,
        int64_t{0},
        al_at_c<0>(pins),
        al_at_c<1>(pins),
        u_idx,
        p3
      )
    );
    const auto p5 = al_if((step == int64_t{256}), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p4)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p4); });
    const auto p6 = xa_append_fast(
      prep_rev,
      al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), p5)
    );
    const auto b0 = al_cons(al_list(
      int64_t{210},
      int64_t{0},
      base,
      u_idx,
      (disp + int64_t{64}),
      int64_t{0},
      int64_t{3}
    ), al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), p6)));
    const auto b1 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b0);
    const auto b2 = xa_be_x64_avx_interleave(
      xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, int64_t{3}, nullptr),
      al_reverse(prep_rev),
      int64_t{4},
      b1
    );
    const auto b3 = al_cons(al_list(int64_t{5}, "l", l_vec), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim2); }, [&]() { return al_list(int64_t{10}, cnt, (lim - al_fx_mul(int64_t{2}, step))); }), al_cons(al_list(int64_t{11}, cnt, al_fx_mul(int64_t{2}, step)), al_cons(al_list(int64_t{11}, u_idx, int64_t{64}), b2))));
    const auto e0 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b3);
    const auto e1 = al_cons(al_list(int64_t{11}, cnt, step), al_cons(sexp(int64_t{105}), e0));
    const auto e2 = al_if((idx_r >= int64_t{0}), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e1)); }, [&]() { return e1; });
    const auto e3 = al_cons(al_list(int64_t{5}, "ge", l_done), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), e2));
    const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_append_fast(
      xa_be_x64_avx_retarget_sc(orig_rev, l_sc),
      al_list(al_list(int64_t{0}, l_done))
    ));
    return al_cons(xa_rev_prepend(e3, sc), cm1);
  }
}

/// Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil.
[[nodiscard]] AlVal xa_be_x64_lf_build_pipe64(auto lh, auto lf, auto u_idx, auto pins, auto n2, auto tdag, auto u1, auto orig_rev, auto cmod) {
  const auto kind = al_nth(int64_t{0}, lf);
  const auto cnt = al_nth(int64_t{1}, lf);
  const auto lim = al_nth(int64_t{2}, lf);
  const auto idx_r = al_nth(int64_t{3}, lf);
  const auto step = al_nth(int64_t{4}, lf);
  const auto base = al_nth(int64_t{5}, lf);
  const auto disp = al_nth(int64_t{6}, lf);
  const auto inv_consts = al_nth(int64_t{8}, lf);
  const auto k_out = al_nth(int64_t{9}, lf);
  const auto k_tid = al_nth(int64_t{10}, lf);
  const auto fold = al_nth(int64_t{11}, lf);
  const auto pa = n2;
  const auto pb = al_fx_add(n2, int64_t{1});
  const auto hi = al_fx_add(n2, int64_t{2});
  const auto ty = al_fx_add(n2, int64_t{3});
  const auto fys = al_tail(xa_be_x64_avx_free_list(al_fx_add(n2, int64_t{4}), nullptr));
  const auto loc0 = al_vec_set(al_i64_vec_make(al_len(tdag), int64_t{-1}), int64_t{0}, int64_t{0});
  const auto dr = xa_be_x64_avx_emit_v256_loop(
    int64_t{1},
    al_len(tdag),
    tdag,
    nullptr,
    u1,
    al_i64_vec_make(int64_t{1}, int64_t{0}),
    loc0,
    pins,
    nullptr,
    nullptr,
    fys,
    nullptr
  );
  if (al_is_null(dr)) {
    return nullptr;
  } else {
    const auto res_y = al_vec_ref(al_nth(int64_t{0}, dr), k_tid);
    const auto pa_rev = xa_be_x64_avx_retarget_y(al_nth(int64_t{4}, dr), res_y, pa);
    const auto pb_rev = xa_be_x64_avx_retarget_y(al_nth(int64_t{4}, dr), res_y, pb);
    const auto pa_fwd = al_reverse(pa_rev);
    const auto pb_fwd = al_reverse(pb_rev);
    const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, cmod, nullptr);
    const auto ls = al_head(al);
    const auto cm1 = al_tail(al);
    const auto l_vec = al_nth(int64_t{0}, ls);
    const auto l_sc = al_nth(int64_t{1}, ls);
    const auto l_done = al_nth(int64_t{2}, ls);
    const auto p0 = al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_list(al_list(int64_t{0}, lh))));
    const auto p1 = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, u_idx, al_fx_mul(int64_t{2}, step)), al_cons(al_list(int64_t{1}, u_idx, lim), p0))); }, [&]() { return p0; });
    const auto p2 = al_cons(al_list(int64_t{5}, "l", l_sc), al_cons(al_list(int64_t{10}, u_idx, al_fx_mul(int64_t{6}, step)), al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{24}, u_idx, cnt), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{1}, u_idx, lim); }, [&]() { return al_list(int64_t{4}, u_idx, lim); }), p1)))));
    const auto p3 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, u_idx, u_idx), al_cons(al_list(int64_t{16}, u_idx, "rt_has_avx2_fma"), p2)));
    const auto p4 = xa_be_x64_avx_emit_v256_masks(
      pins,
      xa_be_x64_avx_emit_consts(
        inv_consts,
        int64_t{0},
        al_at_c<0>(pins),
        al_at_c<1>(pins),
        u_idx,
        p3
      )
    );
    const auto p5 = al_cons(al_list(int64_t{11}, cnt, al_fx_mul(int64_t{2}, step)), al_if((step == int64_t{256}), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p4)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p4); }));
    const auto p6 = xa_append_fast(
      pa_rev,
      al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), p5)
    );
    const auto b0 = al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), p6));
    const auto b1 = xa_be_x64_lf_pipe_step(
      base,
      u_idx,
      (disp + int64_t{32}),
      pb_fwd,
      pa,
      hi,
      ty,
      k_out,
      fold,
      b0
    );
    const auto b2 = xa_be_x64_lf_pipe_step(
      base,
      u_idx,
      (disp + int64_t{64}),
      pa_fwd,
      pb,
      hi,
      ty,
      k_out,
      fold,
      b1
    );
    const auto b3 = al_cons(al_list(int64_t{5}, "l", l_vec), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_cons(al_list(int64_t{11}, cnt, al_fx_mul(int64_t{2}, step)), al_cons(al_list(int64_t{11}, u_idx, int64_t{64}), b2))));
    const auto e0 = xa_be_x64_lf_emit_fold4(pa, hi, ty, k_out, fold, b3);
    const auto e1 = al_cons(al_list(int64_t{12}, cnt, step), al_cons(sexp(int64_t{105}), e0));
    const auto e2 = al_if((idx_r >= int64_t{0}), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e1)); }, [&]() { return e1; });
    const auto e3 = al_cons(al_list(int64_t{5}, "ge", l_done), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), e2));
    const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_append_fast(
      xa_be_x64_avx_retarget_sc(orig_rev, l_sc),
      al_list(al_list(int64_t{0}, l_done))
    ));
    return al_cons(xa_rev_prepend(e3, sc), cm1);
  }
}

