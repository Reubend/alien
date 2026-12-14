// [Alien pure view (cpp) | 117 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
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

[[nodiscard]] AlVal xa_be_a64_switch_masked_loop(auto insts, auto i, auto nm, auto span);
[[nodiscard]] AlVal xa_be_a64_lower_term_g2(auto st, auto opstr, auto args, auto data_map, auto loc_map, auto vmap, auto fr);
[[nodiscard]] AlVal xa_be_a64_resolve_bref(auto bref, auto bjoin_m, auto hops);
[[nodiscard]] AlVal xa_be_a64_ty64_p(auto ty);
[[nodiscard]] AlVal xa_be_a64_lower_blk_insts_fuse(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st, auto ins, auto op0, auto c0);
[[nodiscard]] AlVal xa_be_a64_lower_blk_insts(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st);
[[nodiscard]] AlVal xa_be_a64_try_rotate(auto insts, auto i, auto n, auto air_fn, auto ctx, auto st);
[[nodiscard]] AlVal xa_be_a64_ev_mark(auto ctx, auto k, auto st);
[[nodiscard]] AlVal xa_be_a64_block_label(auto labels, auto bid);
[[nodiscard]] AlVal xa_be_a64_chk_one_inst_g2(auto ins, auto idx, auto errs, auto op);
[[nodiscard]] AlVal xa_be_a64_chk_v_arr_p(auto op, auto arr);
[[nodiscard]] AlVal xa_be_a64_chk_v_lane_p(auto ebits, auto idx);

/// Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge.
[[nodiscard]] AlVal xa_be_a64_bref_var_pairs(auto bparams, auto arg_ops, auto vmap, auto loc_map, auto vrep_m, auto acc) {
  if (al_is_null(bparams) || al_is_null(arg_ops)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(bparams);
    const auto aop = al_head(arg_ops);
    if (!(al_eq(xa_air_v_op_tag(aop), al_sym("var")))) {
      return xa_be_a64_bref_var_pairs(al_tail(bparams), al_tail(arg_ops), vmap, loc_map, vrep_m, acc);
    } else {
      const auto dvid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p));
      const auto svid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop));
      if (al_is_null(dvid) || al_is_null(svid)) {
        return xa_be_a64_bref_var_pairs(al_tail(bparams), al_tail(arg_ops), vmap, loc_map, vrep_m, acc);
      } else {
        const auto dl = xa_be_a64_ra_loc(loc_map, dvid);
        const auto sl = xa_be_a64_ra_loc(loc_map, svid);
        if (al_is_null(dl) || al_is_null(sl)) {
          return xa_be_a64_bref_var_pairs(al_tail(bparams), al_tail(arg_ops), vmap, loc_map, vrep_m, acc);
        } else {
          return xa_be_a64_bref_var_pairs(
            al_tail(bparams),
            al_tail(arg_ops),
            vmap,
            loc_map,
            vrep_m,
            al_cons(al_cons(xa_air_ra_parcopy_tag_loc(dvid, dl, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sl, vrep_m)), acc)
          );
        }
      }
    }
  }
}

/// Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp.
[[nodiscard]] AlVal xa_be_a64_bref_edge_movs(auto bref, auto air_fn, auto ctx) {
  const auto bname = xa_air_v_op_arg1(bref);
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs)) {
    return nullptr;
  } else {
    const auto dst_bid = al_get(al_at_c<7>(ctx), bname);
    const auto dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto vrep_m = xa_be_a64_fr_vrep_m(al_at_c<4>(ctx));
    const auto pairs = xa_be_a64_bref_var_pairs(xa_air_blk_params(dblk), bargs, vmap, loc_map, vrep_m, nullptr);
    if (al_is_null(pairs)) {
      return nullptr;
    } else {
      const auto movs = xa_be_a64_resolve_parcopy_fast(pairs);
      if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 edge parcopy error: ", al_nth(int64_t{1}, movs))));
      } else {
        return movs;
      }
    }
  }
}

/// Materialize constant block arguments into target block-parameter locations on an outgoing edge.
[[nodiscard]] AlVal xa_be_a64_const_edge_args(auto bparams, auto arg_ops, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(bparams) || al_is_null(arg_ops)) {
    return st;
  } else {
    const auto p = al_head(bparams);
    const auto op = al_head(arg_ops);
    return xa_be_a64_const_edge_args(
      al_tail(bparams),
      al_tail(arg_ops),
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
          return st;
        } else {
          const auto d_xloc = xa_be_a64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr);
          const auto box_p = al_equal(al_str(xa_air_v_param_type(p)), "val");
          return xa_be_a64_move_op_to_xloc(d_xloc, op, loc_map, vmap, fr, box_p, data_map, st);
        }
      }()
    );
  }
}

/// Return true if a block reference carries any non-variable (constant) edge argument.
[[nodiscard]] AlVal xa_be_a64_edge_has_const_p(auto arg_ops) {
  if (al_is_null(arg_ops)) {
    return nullptr;
  } else if (!(al_eq(xa_air_v_op_tag(al_head(arg_ops)), al_sym("var")))) {
    return true;
  } else {
    return xa_be_a64_edge_has_const_p(al_tail(arg_ops));
  }
}

/// Emit pre-resolved variable parcopies followed by constant edge argument materializations.
[[nodiscard]] AlVal xa_be_a64_emit_edge_copies_movs(auto movs, auto bref, auto air_fn, auto ctx, auto st) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto bname = xa_air_v_op_arg1(bref);
  const auto dst_bid = al_get(bmap, bname);
  const auto bparams = xa_air_blk_params(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid));
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
  return xa_be_a64_const_edge_args(
    bparams,
    xa_air_v_op_arg2(bref),
    loc_map,
    vmap,
    fr,
    data_map,
    _x_th_2
  );
}

/// Resolve and emit all SSA block-argument transfers for one outgoing CFG edge.
[[nodiscard]] AlVal xa_be_a64_emit_edge_copies([[maybe_unused]] auto src_bid, auto bref, auto air_fn, auto ctx, auto st) {
  return xa_be_a64_emit_edge_copies_movs(
    xa_be_a64_bref_edge_movs(bref, air_fn, ctx),
    bref,
    air_fn,
    ctx,
    st
  );
}

/// Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`.
[[nodiscard]] AlVal xa_be_a64_emit_jump_to_bref(auto src_bid, auto bref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_a64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
  const auto bmap = al_at_c<7>(ctx);
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto dst_bid = al_get(bmap, xa_air_v_op_arg1(bref));
  const auto dst_lbl = xa_be_a64_block_label(blk_lbl_map, dst_bid);
  const auto st1 = xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, st);
  if ((!al_is_null(next_bid)) && (dst_bid == next_bid)) {
    return st1;
  } else {
    return xa_be_a64_emit(al_list(al_sym("b"), dst_lbl), st1);
  }
}

/// Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers.
[[nodiscard]] AlVal xa_be_a64_load_imm_typed_args(auto items, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(items)) {
    return st;
  } else {
    const auto it = al_head(items);
    const auto rname = al_nth(int64_t{0}, it);
    const auto op = al_nth(int64_t{1}, it);
    const auto box_p = al_nth(int64_t{2}, it);
    const auto rk = al_nth(int64_t{3}, it);
    const auto gid = xa_be_a64_gpr_id(rname);
    if (gid >= int64_t{0}) {
      return xa_be_a64_load_imm_typed_args(
        al_tail(items),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_a64_load_op_gpr(op, gid, loc_map, vmap, fr, box_p, data_map, st)
      );
    } else {
      const auto fid = xa_be_a64_fpr_id(rname);
      return xa_be_a64_load_imm_typed_args(
        al_tail(items),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_a64_load_op_fpr_typed(op, al_str(rk), fid, loc_map, vmap, fr, data_map, st)
      );
    }
  }
}

/// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
[[nodiscard]] AlVal xa_be_a64_partition_ret_args(auto args, auto rets, auto valtbl, auto gacc, auto facc) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(gacc), al_reverse(facc));
  } else {
    const auto op = al_head(args);
    const auto rty = al_if(al_is_pair(rets), [&]() { return al_head(rets); }, [&]() { return xa_air_v_op_type(op, valtbl); });
    const auto nrets = al_if(al_is_pair(rets), [&]() { return al_tail(rets); }, [&]() { return nullptr; });
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(rty), [&]() { return "val"; }, [&]() { return rty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_a64_partition_ret_args(
        al_tail(args),
        nrets,
        valtbl,
        gacc,
        al_cons(al_cons(op, rty), facc)
      );
    } else {
      return xa_be_a64_partition_ret_args(
        al_tail(args),
        nrets,
        valtbl,
        al_cons(al_cons(op, rty), gacc),
        facc
      );
    }
  }
}

/// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
[[nodiscard]] AlVal xa_be_a64_typed_reg_pairs(auto items, auto regs, auto rk_simd_p, auto vmap, auto loc_map, auto reg_acc, auto imm_acc) {
  if (al_is_null(items) || al_is_null(regs)) {
    return al_cons(al_reverse(reg_acc), al_reverse(imm_acc));
  } else {
    const auto it = al_head(items);
    const auto op = al_head(it);
    const auto ty = al_tail(it);
    const auto box_p = al_equal(al_str(ty), "val");
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(ty), [&]() { return "val"; }, [&]() { return ty; })));
    const auto item_simd_p = al_and(rk_simd_p, [&]() -> AlVal { return al_eq(rk, al_sym("simd")); });
    const auto rname = al_head(regs);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
      const auto loc = al_if((al_truthy(item_simd_p) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
      return xa_be_a64_typed_reg_pairs(
        al_tail(items),
        al_tail(regs),
        rk_simd_p,
        vmap,
        loc_map,
        al_cons(al_cons(rname, loc), reg_acc),
        imm_acc
      );
    } else {
      return xa_be_a64_typed_reg_pairs(
        al_tail(items),
        al_tail(regs),
        rk_simd_p,
        vmap,
        loc_map,
        reg_acc,
        al_cons(al_list(rname, op, box_p, ty), imm_acc)
      );
    }
  }
}

/// Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`).
[[nodiscard]] AlVal xa_be_a64_store_mv_extra_typed(auto items, auto idx, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(items)) {
    return st;
  } else if (idx < int64_t{8}) {
    return xa_be_a64_store_mv_extra_typed(
      al_tail(items),
      al_fx_add(idx, int64_t{1}),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (!al_truthy(xa_be_a64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else {
    const auto it = al_head(items);
    const auto op = al_head(it);
    const auto box_p = al_equal(al_str(al_tail(it)), "val");
    const auto tc_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{8})));
    return xa_be_a64_store_mv_extra_typed(
      al_tail(items),
      al_fx_add(idx, int64_t{1}),
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op, int64_t{16}, loc_map, vmap, fr, box_p, data_map, _x_th_1);
        return xa_be_a64_emit_store_off(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          tc_off,
          int64_t{17},
          _x_th_2
        );
      }()
    );
  }
}

/// Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
/// or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
[[nodiscard]] AlVal xa_be_a64_emit_ret(auto bid, auto args, auto air_fn, auto ctx, auto st) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto part = xa_be_a64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, nullptr, nullptr);
  const auto gpr_items = al_head(part);
  const auto fp_items = al_tail(part);
  [[maybe_unused]] const auto _fp_chk = [&]() -> AlVal {
    if (al_truthy(xa_be_a64_fp_ret_count_ok_p(xa_list_len(fp_items)))) {
      return nullptr;
    } else {
      throw std::runtime_error(al_str(al_cat("A64 ret FP overflow: max 8 FP/SIMD return regs, got ", al_str(xa_list_len(fp_items)))));
    }
  }();
  const auto tfp = sexp("d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7");
  const auto fp_sp = al_if(al_is_null(fp_items), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_a64_typed_reg_pairs(fp_items, tfp, true, vmap, loc_map, nullptr, nullptr); });
  const auto fp_movs = al_if(al_is_null(al_head(fp_sp)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(fp_sp), "x16"); });
  const auto st_fp = [&]() -> AlVal {
    if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("A64 ret FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(fp_movs, fr, _x_th_1);
      return xa_be_a64_load_imm_typed_args(al_tail(fp_sp), loc_map, vmap, fr, data_map, _x_th_2);
    }
  }();
  const auto ng = xa_list_len(gpr_items);
  const auto no_tc_p = al_and((al_len(ctx) > int64_t{14}), [&]() -> AlVal { return al_at_c<14>(ctx); });
  const auto raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn);
  [[maybe_unused]] const auto _rmv_chk = [&]() -> AlVal {
    if (al_truthy(raw_mv_p) &&
      ((ng > int64_t{8}) || (al_fx_add(ng, xa_list_len(fp_items)) > int64_t{8}))) {
      throw std::runtime_error(al_str(al_cat("A64 raw-mv ret overflow: ng=", al_str(ng))));
    } else {
      return nullptr;
    }
  }();
  const auto epi_info = [&]() -> AlVal {
    if ((!al_truthy(raw_mv_p)) &&
      al_is_null(fp_items) &&
      (ng <= int64_t{1}) &&
      (al_len(ctx) > int64_t{12})) {
      return al_at_c<12>(ctx);
    } else {
      return nullptr;
    }
  }();
  if (ng == int64_t{0}) {
    const auto s0 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}), st_fp);
    if ((!al_is_null(epi_info)) &&
      (!(bid == al_nth(int64_t{0}, epi_info))) &&
      al_has(al_nth(int64_t{2}, epi_info), bid)) {
      return xa_be_a64_emit(al_list(al_sym("b"), al_nth(int64_t{1}, epi_info)), s0);
    } else {
      const auto s1 = al_if(((!al_is_null(epi_info)) && (bid == al_nth(int64_t{0}, epi_info))), [&]() { return xa_be_a64_emit(al_list(al_sym("lbl"), al_nth(int64_t{1}, epi_info)), s0); }, [&]() { return s0; });
      const auto s2 = al_if((al_truthy(no_tc_p) || al_truthy(raw_mv_p)), [&]() { return s1; }, [&]() { return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), s1); });
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_prof_exit(fr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_epilogue(fr, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_3);
    }
  } else if (ng == int64_t{1}) {
    const auto it0 = al_head(gpr_items);
    const auto a0 = al_head(it0);
    const auto box0 = al_equal(al_str(al_tail(it0)), "val");
    const auto s0 = xa_be_a64_load_op_gpr(a0, int64_t{0}, loc_map, vmap, fr, box0, data_map, st_fp);
    if ((!al_is_null(epi_info)) &&
      (!(bid == al_nth(int64_t{0}, epi_info))) &&
      al_has(al_nth(int64_t{2}, epi_info), bid)) {
      return xa_be_a64_emit(al_list(al_sym("b"), al_nth(int64_t{1}, epi_info)), s0);
    } else {
      const auto s1 = al_if(((!al_is_null(epi_info)) && (bid == al_nth(int64_t{0}, epi_info))), [&]() { return xa_be_a64_emit(al_list(al_sym("lbl"), al_nth(int64_t{1}, epi_info)), s0); }, [&]() { return s0; });
      const auto s2 = al_if((al_truthy(no_tc_p) || al_truthy(raw_mv_p)), [&]() { return s1; }, [&]() { return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), s1); });
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_prof_exit(fr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_epilogue(fr, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_3);
    }
  } else {
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(raw_mv_p)) {
        return st_fp;
      } else {
        return xa_be_a64_store_mv_extra_typed(
          gpr_items,
          int64_t{0},
          loc_map,
          vmap,
          fr,
          data_map,
          st_fp
        );
      }
    }();
    const auto tret = sexp("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7");
    const auto mv_pairs = xa_be_a64_typed_reg_pairs(gpr_items, tret, nullptr, vmap, loc_map, nullptr, nullptr);
    const auto reg_pairs = al_head(mv_pairs);
    const auto imm_items = al_tail(mv_pairs);
    const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(reg_pairs, "x16"); });
    const auto st2 = [&]() -> AlVal {
      if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 ret MV parcopy error: ", al_nth(int64_t{1}, movs))));
      } else {
        return xa_be_a64_emit_parcopy_movs(movs, fr, st1);
      }
    }();
    const auto st3 = xa_be_a64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2);
    const auto frameless_p = xa_be_a64_fr_frameless_p(fr);
    const auto st4 = [&]() -> AlVal {
      if (al_truthy(no_tc_p) || al_truthy(raw_mv_p)) {
        return st3;
      } else if (al_truthy(frameless_p)) {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, ng, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
          al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          _x_th_2
        );
        return xa_be_a64_emit(
          al_list(al_sym("str-x"), int64_t{29}, int64_t{28}, int64_t{224}),
          _x_th_3
        );
      } else {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, ng, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
          al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
          _x_th_2
        );
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}), _x_th_3);
        return xa_be_a64_emit(
          al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          _x_th_4
        );
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_prof_exit(fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_epilogue(fr, _x_th_2);
    return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_3);
  }
}

/// Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`.
[[nodiscard]] AlVal xa_be_a64_store_mv_extra(auto args, auto idx, auto box_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else if (idx < int64_t{8}) {
    return xa_be_a64_store_mv_extra(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      box_p,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (!al_truthy(xa_be_a64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else {
    const auto tc_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{8})));
    return xa_be_a64_store_mv_extra(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      box_p,
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
          al_head(args),
          int64_t{16},
          loc_map,
          vmap,
          fr,
          box_p,
          data_map,
          _x_th_1
        );
        return xa_be_a64_emit_store_off(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          tc_off,
          int64_t{17},
          _x_th_2
        );
      }()
    );
  }
}

/// Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items.
[[nodiscard]] AlVal xa_be_a64_mv_reg_pairs_typed(auto args, auto regs, auto box_p, auto loc_map, auto vmap, auto reg_acc, auto imm_acc) {
  if (al_is_null(args) || al_is_null(regs)) {
    return al_cons(al_reverse(reg_acc), al_reverse(imm_acc));
  } else {
    const auto op = al_head(args);
    const auto rname = al_head(regs);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
      return xa_be_a64_mv_reg_pairs_typed(
        al_tail(args),
        al_tail(regs),
        box_p,
        loc_map,
        vmap,
        al_cons(al_cons(rname, loc), reg_acc),
        imm_acc
      );
    } else {
      return xa_be_a64_mv_reg_pairs_typed(
        al_tail(args),
        al_tail(regs),
        box_p,
        loc_map,
        vmap,
        reg_acc,
        al_cons(al_list(rname, op, box_p, "val"), imm_acc)
      );
    }
  }
}

/// Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
/// from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
[[nodiscard]] AlVal xa_be_a64_emit_mv_fwd_epilogue(auto fr, auto st) {
  const auto lskip_r = xa_be_a64_new_lbl(".Lmvfw_", st);
  const auto lskip = al_head(lskip_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(lskip_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{29}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lskip), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("lbl"), lskip), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit_prof_exit(fr, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit_epilogue(fr, _x_th_8);
  return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_9);
}

/// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil.
[[nodiscard]] AlVal xa_be_a64_retguard_code(auto attrs) {
  const auto a = xa_air_v_get_attr(attrs, "ret-guard");
  if (al_is_null(a)) {
    return nullptr;
  } else {
    const auto k = al_tail(a);
    if (al_equal(k, "any")) {
      return int64_t{0};
    } else if (al_equal(k, "fix")) {
      return int64_t{1};
    } else if (al_equal(k, "f64")) {
      return int64_t{2};
    } else if (al_equal(k, "string") || al_equal(k, "str")) {
      return int64_t{3};
    } else if (al_equal(k, "symbol") || al_equal(k, "sym")) {
      return int64_t{4};
    } else if (al_equal(k, "pair")) {
      return int64_t{5};
    } else if (al_equal(k, "list")) {
      return int64_t{6};
    } else if (al_equal(k, "vec")) {
      return int64_t{7};
    } else if (al_equal(k, "map")) {
      return int64_t{8};
    } else if (al_equal(k, "closure") || al_equal(k, "clo") || al_equal(k, "fn")) {
      return int64_t{9};
    } else if (al_equal(k, "slice")) {
      return int64_t{10};
    } else if (al_equal(k, "pid")) {
      return int64_t{11};
    } else if (al_equal(k, "i64-vec")) {
      return int64_t{12};
    } else if (al_equal(k, "f64-vec")) {
      return int64_t{13};
    } else if (al_equal(k, "f32-vec")) {
      return int64_t{14};
    } else if (al_equal(k, "i32-vec")) {
      return int64_t{15};
    } else if (al_equal(k, "u8-vec")) {
      return int64_t{16};
    } else if (al_equal(k, "number")) {
      return int64_t{17};
    } else if (al_equal(k, "bigint")) {
      return int64_t{18};
    } else if (al_equal(k, "future")) {
      return int64_t{19};
    } else if (al_equal(k, "raw-f64-struct")) {
      return int64_t{20};
    } else if (al_equal(k, "raw-i64-struct")) {
      return int64_t{21};
    } else if (al_equal(k, "ext-bytes")) {
      return int64_t{22};
    } else if (al_equal(k, "mut-bytes")) {
      return int64_t{23};
    } else {
      return nullptr;
    }
  }
}

/// Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
/// falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
[[nodiscard]] AlVal xa_be_a64_emit_tailcall_clo(auto args, auto attrs, auto air_fn, auto ctx, auto st) {
  const auto op_clo = al_head(args);
  const auto cargs = al_tail(args);
  const auto argc = xa_list_len(cargs);
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto tg = xa_be_a64_retguard_code(attrs);
  const auto lslow_r = xa_be_a64_new_lbl(".Ltcslw_", st);
  const auto lslow = al_head(lslow_r);
  const auto st1a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lslow_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      op_clo,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
      al_list(al_sym("and-bm"), int64_t{17}, int64_t{16}, int64_t{0}, int64_t{2}),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lslow), _x_th_4);
    return xa_be_a64_emit(
      al_list(al_sym("ldur-x"), int64_t{17}, int64_t{16}, int64_t{12}),
      _x_th_5
    );
  }();
  const auto st1 = [&]() -> AlVal {
    if (argc == int64_t{0}) {
      return xa_be_a64_emit(al_list(al_sym("cbnz"), int64_t{17}, lslow), st1a);
    } else if (argc <= int64_t{4095}) {
      [[maybe_unused]] const auto _x_th_1 = st1a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, argc), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lslow), _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, argc, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{17}, int64_t{16}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lslow), _x_th_3);
    }
  }();
  const auto clo_pair = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return al_list(al_cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))); }, [&]() { return nullptr; });
  const auto st2 = xa_be_a64_emit_fixed_args_setup(
    cargs,
    clo_pair,
    valtbl,
    loc_map,
    vmap,
    fr,
    data_map,
    st1
  );
  const auto st3 = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return st2; }, [&]() { return xa_be_a64_load_op_gpr(op_clo, int64_t{9}, loc_map, vmap, fr, nullptr, data_map, st2); });
  const auto st4a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_prof_exit(fr, _x_th_1);
    return xa_be_a64_emit_epilogue(fr, _x_th_2);
  }();
  const auto st4 = [&]() -> AlVal {
    if (al_is_null(tg)) {
      [[maybe_unused]] const auto _x_th_1 = st4a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("br"), int64_t{16}), _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st4a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{10}, int64_t{9}, int64_t{4}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{11}, tg, int64_t{0}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("b"), "rt_tail_guard"), _x_th_3);
    }
  }();
  const auto st5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("lbl"), lslow), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(op_clo, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_imm64(int64_t{1}, argc, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_argv_ptr(int64_t{2}, argc, fr, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_call_clo"), _x_th_7);
    return xa_be_a64_scrub_stage_slots(argc, fr, _x_th_8);
  }();
  if (al_is_null(tg)) {
    return xa_be_a64_emit_mv_fwd_epilogue(fr, st5);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st5;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{11}, tg, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_tail_guard_chk"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_prof_exit(fr, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_epilogue(fr, _x_th_4);
    return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_5);
  }
}

/// Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks.
[[nodiscard]] AlVal xa_be_a64_emit_switch_arms(auto src_bid, auto op_scrut, auto scrut_val_p, auto arms, auto def_bref, auto next_bid, auto air_fn, auto ctx, auto st) {
  if (al_is_null(arms)) {
    return xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st);
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref = xa_air_v_op_arg2(arm);
    const auto bname = xa_air_v_op_arg1(bref);
    const auto dst_bid = al_get(al_at_c<7>(ctx), bname);
    const auto dst_lbl = xa_be_a64_block_label(al_at_c<6>(ctx), dst_bid);
    const auto fr = al_at_c<4>(ctx);
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto data_map = al_at_c<1>(ctx);
    const auto key_op = [&]() -> AlVal {
      if (al_is_str(key)) {
        return al_list(al_sym("imm-sym"), key);
      } else {
        return al_list(al_sym("imm-i"), key);
      }
    }();
    const auto sg = al_if(al_eq(xa_air_v_op_tag(op_scrut), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx);
    const auto has_ec = al_or(
      xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)),
      [&]() -> AlVal {
        return al_is_pair(movs);
      }
    );
    const auto st_cmp = [&]() -> AlVal {
      if ((sg >= int64_t{0}) &&
        al_is_int(key) &&
        al_truthy([&]() -> AlVal {
          const auto kval = [&]() -> AlVal {
            if (al_truthy(scrut_val_p)) {
              if (al_truthy(xa_be_a64_fixnum_fits(key))) {
                return (key * int64_t{8});
              } else {
                return nullptr;
              }
            } else {
              return key;
            }
          }();
          return ((!al_is_null(kval)) && (kval >= int64_t{0}) && (kval <= int64_t{4095}));
        }())) {
        return xa_be_a64_emit(
          al_list(
            al_sym("cmp-i"),
            sg,
            al_if(al_truthy(scrut_val_p), [&]() { return (key * int64_t{8}); }, [&]() { return key; })
          ),
          st
        );
      } else if (sg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_const_reg(key_op, int64_t{16}, scrut_val_p, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("cmp-r"), sg, int64_t{16}), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
          op_scrut,
          int64_t{17},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_const_reg(key_op, int64_t{16}, scrut_val_p, data_map, _x_th_2);
        return xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{17}, int64_t{16}), _x_th_3);
      }
    }();
    if (!al_truthy(has_ec)) {
      return xa_be_a64_emit_switch_arms(
        src_bid,
        op_scrut,
        scrut_val_p,
        al_tail(arms),
        def_bref,
        next_bid,
        air_fn,
        ctx,
        xa_be_a64_emit(al_list(al_sym("bcond"), "eq", dst_lbl), st_cmp)
      );
    } else {
      const auto lnxt_r = xa_be_a64_new_lbl(".Lswn_", st_cmp);
      const auto lnxt = al_head(lnxt_r);
      const auto st2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(lnxt_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lnxt), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_edge_copies_movs(movs, bref, air_fn, ctx, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("b"), dst_lbl), _x_th_3);
        return xa_be_a64_emit(al_list(al_sym("lbl"), lnxt), _x_th_4);
      }();
      return xa_be_a64_emit_switch_arms(
        src_bid,
        op_scrut,
        scrut_val_p,
        al_tail(arms),
        def_bref,
        next_bid,
        air_fn,
        ctx,
        st2
      );
    }
  }
}

/// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
/// so the jump-table index is always in range and its bounds check is redundant.
[[nodiscard]] AlVal xa_be_a64_switch_masked_p(auto air_fn, auto bid, auto nm, auto span) {
  const auto insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
  return xa_be_a64_switch_masked_loop(
    insts,
    al_fx_sub(xa_air_v_ninsts(insts), int64_t{1}),
    nm,
    span
  );
}

/// Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
/// sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
[[nodiscard]] AlVal xa_be_a64_switch_masked_loop(auto insts, auto i, auto nm, auto span) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_is_pair(dsts) && al_equal(xa_air_v_dst_name(al_head(dsts)), nm)) {
      const auto args = xa_air_inst_args(ins);
      const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
      const auto m = al_if((al_is_pair(a1) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
      const auto dty = al_str(xa_air_v_dst_type(al_head(dsts)));
      const auto lim = [&]() -> AlVal {
        if (al_equal(dty, "i64") || al_equal(dty, "i32") || al_equal(dty, "i16")) {
          return span;
        } else if (al_equal(dty, "i8")) {
          if (span < int64_t{128}) {
            return span;
          } else {
            return int64_t{128};
          }
        } else {
          return int64_t{0};
        }
      }();
      return (al_equal(al_str(xa_air_inst_op(ins)), "l.and") &&
        al_is_int(m) &&
        (m >= int64_t{0}) &&
        (m < lim));
    } else {
      return xa_be_a64_switch_masked_loop(insts, al_fx_sub(i, int64_t{1}), nm, span);
    }
  }
}

/// Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key.
[[nodiscard]] AlVal xa_be_a64_jtbl_prep_arms(auto src_bid, auto arms, auto kmap, auto tramps, auto air_fn, auto ctx, auto st) {
  if (al_is_null(arms)) {
    return al_list(kmap, al_reverse(tramps), st);
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref0 = xa_air_v_op_arg2(arm);
    const auto bjoin_m = al_at_c<9>(ctx);
    const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_a64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
    if (al_has(kmap, key)) {
      return xa_be_a64_jtbl_prep_arms(src_bid, al_tail(arms), kmap, tramps, air_fn, ctx, st);
    } else {
      const auto bname = xa_air_v_op_arg1(bref);
      const auto dst_bid = al_get(al_at_c<7>(ctx), bname);
      const auto dst_lbl = xa_be_a64_block_label(al_at_c<6>(ctx), dst_bid);
      const auto movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx);
      const auto has_ec = al_or(
        xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)),
        [&]() -> AlVal {
          return al_is_pair(movs);
        }
      );
      const auto direct_lbl = al_if(((!al_truthy(has_ec)) && (al_len(ctx) > int64_t{11}) && (!al_is_null(al_at_c<11>(ctx)))), [&]() { return al_get(al_at_c<11>(ctx), dst_bid); }, [&]() { return nullptr; });
      if (!al_is_null(direct_lbl)) {
        return xa_be_a64_jtbl_prep_arms(
          src_bid,
          al_tail(arms),
          al_put(kmap, key, direct_lbl),
          tramps,
          air_fn,
          ctx,
          st
        );
      } else {
        const auto lp = xa_be_a64_new_data_lbl("xjta_", st);
        const auto tlbl = al_head(lp);
        return xa_be_a64_jtbl_prep_arms(
          src_bid,
          al_tail(arms),
          al_put(kmap, key, tlbl),
          al_cons(al_list(tlbl, bref, dst_lbl), tramps),
          air_fn,
          ctx,
          al_tail(lp)
        );
      }
    }
  }
}

/// Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table.
[[nodiscard]] AlVal xa_be_a64_emit_jtbl_data(auto cur, auto lim, auto kmap, auto def_target, auto cm) {
  if (cur >= lim) {
    return cm;
  } else {
    const auto hit = al_get(kmap, cur);
    return xa_be_a64_emit_jtbl_data(
      (cur + int64_t{1}),
      lim,
      kmap,
      def_target,
      xa_cmod_emit_data(
        al_list(
          int64_t{47},
          al_if(al_is_null(hit), [&]() { return def_target; }, [&]() { return hit; })
        ),
        cm
      )
    );
  }
}

/// Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block.
[[nodiscard]] AlVal xa_be_a64_emit_jtbl_tramps(auto src_bid, auto tramps, auto air_fn, auto ctx, auto st) {
  if (al_is_null(tramps)) {
    return st;
  } else {
    const auto tr = al_head(tramps);
    const auto tlbl = al_nth(int64_t{0}, tr);
    const auto bref = al_nth(int64_t{1}, tr);
    const auto dst_lbl = al_nth(int64_t{2}, tr);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("lbl"), tlbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("b"), dst_lbl), _x_th_3);
    }();
    return xa_be_a64_emit_jtbl_tramps(src_bid, al_tail(tramps), air_fn, ctx, st1);
  }
}

/// Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
/// using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
[[nodiscard]] AlVal xa_be_a64_emit_switch_jtbl(auto src_bid, auto info, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto op_scrut = al_nth(int64_t{0}, info);
  const auto scrut_val_p = al_nth(int64_t{1}, info);
  const auto mn = al_nth(int64_t{2}, info);
  const auto span = al_nth(int64_t{3}, info);
  const auto arms = al_nth(int64_t{4}, info);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto def_bref = al_if(al_is_null(bjoin_m), [&]() { return al_nth(int64_t{5}, info); }, [&]() { return xa_be_a64_resolve_bref(al_nth(int64_t{5}, info), bjoin_m, int64_t{6}); });
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto def_bid = al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(def_bref));
  const auto def_local_lbl = xa_be_a64_block_label(al_at_c<6>(ctx), def_bid);
  const auto def_movs = xa_be_a64_bref_edge_movs(def_bref, air_fn, ctx);
  const auto def_has_ec = al_or(
    xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(def_bref)),
    [&]() -> AlVal {
      return al_is_pair(def_movs);
    }
  );
  const auto direct_def_lbl = al_if(((!al_truthy(def_has_ec)) && (al_len(ctx) > int64_t{11}) && (!al_is_null(al_at_c<11>(ctx)))), [&]() { return al_get(al_at_c<11>(ctx), def_bid); }, [&]() { return nullptr; });
  const auto dt_r = al_if((!al_is_null(direct_def_lbl)), [&]() { return al_cons(direct_def_lbl, st); }, [&]() { return xa_be_a64_new_data_lbl("xjtd_", st); });
  const auto def_target = al_head(dt_r);
  const auto def_br_lbl = al_if((!al_is_null(direct_def_lbl)), [&]() { return def_local_lbl; }, [&]() { return def_target; });
  const auto pr = xa_be_a64_jtbl_prep_arms(src_bid, arms, AlMap{}, nullptr, air_fn, ctx, al_tail(dt_r));
  const auto kmap = al_nth(int64_t{0}, pr);
  const auto tramps = al_nth(int64_t{1}, pr);
  const auto st1 = al_nth(int64_t{2}, pr);
  const auto jlp = xa_be_a64_new_data_lbl("xjtbl_", st1);
  const auto jtbl_lbl = al_head(jlp);
  const auto st2 = al_tail(jlp);
  const auto cm1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st2);
    [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, jtbl_lbl), _x_th_2);
    return xa_be_a64_emit_jtbl_data(mn, (mn + span), kmap, def_target, _x_th_3);
  }();
  const auto st3 = al_list(al_nth(int64_t{0}, st2), al_nth(int64_t{1}, st2), cm1);
  const auto sg = al_if(al_eq(xa_air_v_op_tag(op_scrut), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto st4 = [&]() -> AlVal {
    if ((mn == int64_t{0}) &&
      (!al_truthy(scrut_val_p)) &&
      (sg >= int64_t{0}) &&
      (sg < int64_t{31}) &&
      (!(sg == int64_t{16})) &&
      (!(sg == int64_t{17}))) {
      const auto s_chk = [&]() -> AlVal {
        if (al_truthy(xa_be_a64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))) {
          return st3;
        } else {
          [[maybe_unused]] const auto _x_th_1 = st3;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), sg, span), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("bcond"), "cs", def_br_lbl), _x_th_2);
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s_chk;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, jtbl_lbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, sg, int64_t{1}),
        _x_th_2
      );
      return xa_be_a64_emit(al_list(al_sym("br"), int64_t{16}), _x_th_3);
    } else {
      const auto s_ld = xa_be_a64_load_op_gpr(op_scrut, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st3);
      const auto s_un = [&]() -> AlVal {
        if (al_truthy(scrut_val_p)) {
          [[maybe_unused]] const auto _x_th_1 = s_ld;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("tst-bm"), int64_t{17}, int64_t{0}, int64_t{2}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", def_br_lbl), _x_th_2);
          return xa_be_a64_emit(
            al_list(al_sym("sbfm"), int64_t{17}, int64_t{17}, int64_t{3}, int64_t{63}),
            _x_th_3
          );
        } else {
          return s_ld;
        }
      }();
      const auto s_rb = al_if(al_equal(mn, int64_t{0}), [&]() { return s_un; }, [&]() { return xa_be_a64_emit_add_off(int64_t{17}, int64_t{17}, (int64_t{0} - mn), int64_t{16}, s_un); });
      [[maybe_unused]] const auto _x_th_1 = s_rb;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, span), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", def_br_lbl), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, jtbl_lbl), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
        al_list(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{17}, int64_t{1}),
        _x_th_4
      );
      return xa_be_a64_emit(al_list(al_sym("br"), int64_t{16}), _x_th_5);
    }
  }();
  const auto st5 = xa_be_a64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, st4);
  if (!al_is_null(direct_def_lbl)) {
    return st5;
  } else {
    [[maybe_unused]] const auto _x_th_1 = st5;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("lbl"), def_target), _x_th_1);
    return xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, _x_th_2);
  }
}

/// Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`.
[[nodiscard]] AlVal xa_be_a64_mk_cond_br(auto cc, auto zreg, auto lbl) {
  if (al_is_null(zreg)) {
    return al_list(al_sym("bcond"), cc, lbl);
  } else if (al_is_pair(zreg)) {
    return al_list(
      (al_equal(cc, "eq") ? al_sym("tbz") : al_sym("tbnz")),
      al_head(zreg),
      al_tail(zreg),
      lbl
    );
  } else {
    return al_list((al_equal(cc, "eq") ? al_sym("cbz") : al_sym("cbnz")), zreg, lbl);
  }
}

/// Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks.
[[nodiscard]] AlVal xa_be_a64_emit_cond_br_core(auto cc, auto zreg, [[maybe_unused]] auto bid, auto tbref0, auto fbref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto tbref = al_if(al_is_null(bjoin_m), [&]() { return tbref0; }, [&]() { return xa_be_a64_resolve_bref(tbref0, bjoin_m, int64_t{6}); });
  const auto fbref = al_if(al_is_null(bjoin_m), [&]() { return fbref0; }, [&]() { return xa_be_a64_resolve_bref(fbref0, bjoin_m, int64_t{6}); });
  const auto tbid = al_get(bmap, xa_air_v_op_arg1(tbref));
  const auto fbid = al_get(bmap, xa_air_v_op_arg1(fbref));
  const auto tlbl = xa_be_a64_block_label(blk_lbl_map, tbid);
  const auto flbl = xa_be_a64_block_label(blk_lbl_map, fbid);
  const auto tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx);
  const auto fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx);
  const auto tec_p = al_or(
    xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
    [&]() -> AlVal {
      return al_is_pair(tmovs);
    }
  );
  const auto fec_p = al_or(
    xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
    [&]() -> AlVal {
      return al_is_pair(fmovs);
    }
  );
  const auto inv_cc = xa_be_a64_invert_cc(cc);
  if ((!al_truthy(tec_p)) && (!al_truthy(fec_p))) {
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), st);
    } else if ((!al_is_null(next_bid)) && (tbid == next_bid)) {
      return xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("b"), flbl), _x_th_2);
    }
  } else if (al_truthy(tec_p) && (!al_truthy(fec_p))) {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), _x_th_1);
      return xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
    }();
    if ((!al_is_null(next_bid)) && (tbid == next_bid)) {
      return st1;
    } else {
      return xa_be_a64_emit(al_list(al_sym("b"), tlbl), st1);
    }
  } else if ((!al_truthy(tec_p)) && al_truthy(fec_p)) {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), _x_th_1);
      return xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_2);
    }();
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return st1;
    } else {
      return xa_be_a64_emit(al_list(al_sym("b"), flbl), st1);
    }
  } else {
    const auto lf_r = xa_be_a64_new_lbl(".Lbrf_", st);
    const auto lf = al_head(lf_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lf_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, lf), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("b"), tlbl), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("lbl"), lf), _x_th_4);
      return xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_5);
    }();
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return st1;
    } else {
      return xa_be_a64_emit(al_list(al_sym("b"), flbl), st1);
    }
  }
}

/// Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling.
[[nodiscard]] AlVal xa_be_a64_emit_cc_br(auto cc, auto bid, auto tbref, auto fbref, auto next_bid, auto air_fn, auto ctx, auto st) {
  return xa_be_a64_emit_cond_br_core(cc, nullptr, bid, tbref, fbref, next_bid, air_fn, ctx, st);
}

/// Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies.
[[nodiscard]] AlVal xa_be_a64_emit_z_br(auto cc, auto zreg, auto bid, auto tbref, auto fbref, auto next_bid, auto air_fn, auto ctx, auto st) {
  return xa_be_a64_emit_cond_br_core(cc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st);
}

/// Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`.
[[nodiscard]] AlVal xa_be_a64_emit_fcmp2_br(auto pred, [[maybe_unused]] auto bid, auto tbref0, auto fbref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto tbref = al_if(al_is_null(bjoin_m), [&]() { return tbref0; }, [&]() { return xa_be_a64_resolve_bref(tbref0, bjoin_m, int64_t{6}); });
  const auto fbref = al_if(al_is_null(bjoin_m), [&]() { return fbref0; }, [&]() { return xa_be_a64_resolve_bref(fbref0, bjoin_m, int64_t{6}); });
  const auto tbid = al_get(bmap, xa_air_v_op_arg1(tbref));
  const auto fbid = al_get(bmap, xa_air_v_op_arg1(fbref));
  const auto tlbl = xa_be_a64_block_label(blk_lbl_map, tbid);
  const auto flbl = xa_be_a64_block_label(blk_lbl_map, fbid);
  const auto tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx);
  const auto fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx);
  const auto tec_p = al_or(
    xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
    [&]() -> AlVal {
      return al_is_pair(tmovs);
    }
  );
  const auto fec_p = al_or(
    xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
    [&]() -> AlVal {
      return al_is_pair(fmovs);
    }
  );
  const auto tr_r = al_if(al_truthy(tec_p), [&]() { return xa_be_a64_new_lbl(".Lft_", st); }, [&]() { return al_cons(tlbl, st); });
  const auto t_edge = al_head(tr_r);
  const auto fr_r = al_if(al_truthy(fec_p), [&]() { return xa_be_a64_new_lbl(".Lff_", al_tail(tr_r)); }, [&]() { return al_cons(flbl, al_tail(tr_r)); });
  const auto f_edge = al_head(fr_r);
  const auto s0 = al_tail(fr_r);
  const auto s1 = [&]() -> AlVal {
    if (al_equal(pred, "ueq")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("bcond"), "eq", t_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "vs", t_edge), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("b"), f_edge), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("bcond"), "mi", t_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "gt", t_edge), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("b"), f_edge), _x_th_3);
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(tec_p)) {
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("lbl"), t_edge), _x_th_1);
        return xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
      }();
      if ((!al_is_null(next_bid)) && (tbid == next_bid) && (!al_truthy(fec_p))) {
        return st1;
      } else {
        return xa_be_a64_emit(al_list(al_sym("b"), tlbl), st1);
      }
    } else {
      return s1;
    }
  }();
  if (al_truthy(fec_p)) {
    const auto st2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("lbl"), f_edge), _x_th_1);
      return xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_2);
    }();
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return st2;
    } else {
      return xa_be_a64_emit(al_list(al_sym("b"), flbl), st2);
    }
  } else {
    return s2;
  }
}

/// Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing.
// local
[[nodiscard]] AlVal xa_be_a64_count_bargs(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto cnt = al_get(m, vn);
      return xa_be_a64_count_bargs(
        al_tail(ops),
        al_put(m, vn, al_if(al_is_null(cnt), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(cnt, int64_t{1}); }))
      );
    } else {
      return xa_be_a64_count_bargs(al_tail(ops), m);
    }
  }
}

/// Direct traversal counting vreg uses across operands, block refs, and switch arms.
[[nodiscard]] AlVal xa_be_a64_count_ops_wl(auto wl, auto m) {
  if (al_is_null(wl)) {
    return m;
  } else {
    const auto op = al_head(wl);
    const auto rest = al_tail(wl);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto cnt = al_get(m, vn);
      return xa_be_a64_count_ops_wl(
        rest,
        al_put(m, vn, al_if(al_is_null(cnt), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(cnt, int64_t{1}); }))
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_be_a64_count_ops_wl(rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(op), m));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_be_a64_count_ops_wl(
        rest,
        xa_be_a64_count_bargs(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), m)
      );
    } else {
      return xa_be_a64_count_ops_wl(rest, m);
    }
  }
}

/// Accumulate vreg use counts across all instructions in a block.
[[nodiscard]] AlVal xa_be_a64_count_insts_uses(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_be_a64_count_insts_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_a64_count_ops_wl(xa_air_inst_args(ins), m)
    );
  }
}

/// Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion.
[[nodiscard]] AlVal xa_be_a64_count_fn_uses_blks(auto blks, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_be_a64_count_insts_uses(insts, int64_t{0}, xa_air_v_ninsts(insts), m);
    const auto tm = xa_air_blk_term(blk);
    const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_be_a64_count_ops_wl(xa_air_term_args(tm), m1); });
    return xa_be_a64_count_fn_uses_blks(blks, al_fx_add(i, int64_t{1}), n, m2);
  }
}

/// Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit.
[[nodiscard]] AlVal xa_be_a64_pow2_bit_loop(auto u, auto k) {
  if (k >= int64_t{64}) {
    return nullptr;
  } else if (al_equal(u, int64_t{1})) {
    return k;
  } else if (al_mod(u, int64_t{2}) == int64_t{1}) {
    return nullptr;
  } else {
    return xa_be_a64_pow2_bit_loop(al_div(u, int64_t{2}), al_fx_add(k, int64_t{1}));
  }
}

/// Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil.
[[nodiscard]] AlVal xa_be_a64_pow2_bit(auto val) {
  if ((!al_is_int(val)) || al_is_f64(val)) {
    return nullptr;
  } else {
    const auto u = al_mod(val, al_big_int("18446744073709551616"));
    if (u <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_a64_pow2_bit_loop(u, int64_t{0});
    }
  }
}

/// Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards.
[[nodiscard]] AlVal xa_be_a64_type_bit_width(auto ty) {
  const auto s = al_str(ty);
  if (al_equal(s, "i8")) {
    return int64_t{8};
  } else if (al_equal(s, "i16")) {
    return int64_t{16};
  } else if (al_equal(s, "i32")) {
    return int64_t{32};
  } else {
    return int64_t{64};
  }
}

/// Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`.
[[nodiscard]] AlVal xa_be_a64_bref_var_count_loop(auto cname, auto ops, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    return xa_be_a64_bref_var_count_loop(
      cname,
      al_tail(ops),
      al_if((al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), cname)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
[[nodiscard]] AlVal xa_be_a64_bref_subst_safe_loop(auto cname, auto bparams, auto ops) {
  if (al_is_null(bparams) || al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), cname) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_head(bparams)), "val"))) {
    return nullptr;
  } else {
    return xa_be_a64_bref_subst_safe_loop(cname, al_tail(bparams), al_tail(ops));
  }
}

/// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
[[nodiscard]] AlVal xa_be_a64_bref_subst_safe_p(auto cname, auto bref, auto air_fn, auto bmap) {
  const auto bname = xa_air_v_op_arg1(bref);
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs)) {
    return true;
  } else {
    const auto dst_bid = al_get(bmap, bname);
    const auto dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
    return xa_be_a64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs);
  }
}

/// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
[[nodiscard]] AlVal xa_be_a64_bref_subst_args(auto cname, auto imm_val, auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    return xa_be_a64_bref_subst_args(
      cname,
      imm_val,
      al_tail(ops),
      al_cons(al_if((al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), cname)), [&]() { return al_list(al_sym("imm-i"), imm_val); }, [&]() { return op; }), acc)
    );
  }
}

/// Check whether `cname` appears anywhere in a block reference's argument list without allocating.
// local
[[nodiscard]] AlVal xa_be_a64_bref_has_var_p(auto cname, auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), cname)) {
    return true;
  } else {
    return xa_be_a64_bref_has_var_p(cname, al_tail(ops));
  }
}

/// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
[[nodiscard]] AlVal xa_be_a64_bref_subst(auto cname, auto imm_val, auto bref) {
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs) || (!(al_truthy(xa_be_a64_bref_has_var_p(cname, bargs))))) {
    return bref;
  } else {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(bref),
      xa_be_a64_bref_subst_args(cname, imm_val, bargs, nullptr)
    );
  }
}

/// Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted).
[[nodiscard]] AlVal xa_be_a64_br_cond_only_in_term_p(auto cname, auto targs, auto use_cnt_m, auto air_fn, auto bmap, auto from_bjoin_p) {
  const auto uc = xa_be_a64_use_cnt_get(use_cnt_m, cname);
  const auto tbref = al_nth(int64_t{1}, targs);
  const auto fbref = al_nth(int64_t{2}, targs);
  const auto nt = al_if(al_truthy(from_bjoin_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), int64_t{0}); });
  const auto nf = al_if(al_truthy(from_bjoin_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), int64_t{0}); });
  const auto ne = al_fx_add(nt, nf);
  return al_and(
    (!al_is_null(uc)),
    [&]() -> AlVal {
      return al_and(
        (uc == al_fx_add(int64_t{1}, ne)),
        [&]() -> AlVal {
          return al_or(
            (ne == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(air_fn)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_bref_subst_safe_p(cname, tbref, air_fn, bmap),
                    [&]() -> AlVal {
                      return xa_be_a64_bref_subst_safe_p(cname, fbref, air_fn, bmap);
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

/// Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil.
[[nodiscard]] AlVal xa_be_a64_match_tbz_br_ex(auto insts, auto ni, auto term, auto use_cnt_m, auto air_fn, auto bmap, auto from_bjoin_p) {
  if ((ni < int64_t{2}) ||
    al_is_null(term) ||
    (!(al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br")))) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
      const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
      const auto ldsts = xa_air_inst_dsts(last_ins);
      if ((!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) ||
        (!al_is_pair(ldsts)) ||
        (!al_is_null(al_tail(ldsts))) ||
        (!(al_equal(xa_air_v_dst_name(al_head(ldsts)), cname))) ||
        (!(al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p))))) {
        return nullptr;
      } else {
        const auto prev_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
        const auto pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
        const auto pdsts = xa_air_inst_dsts(prev_ins);
        if ((!(al_equal(pop, "l.and"))) || (!al_is_pair(pdsts)) || (!al_is_null(al_tail(pdsts)))) {
          return nullptr;
        } else {
          const auto mname = xa_air_v_dst_name(al_head(pdsts));
          const auto muc = xa_be_a64_use_cnt_get(use_cnt_m, mname);
          const auto largs = xa_air_inst_args(last_ins);
          const auto la0 = al_nth(int64_t{0}, largs);
          const auto la1 = al_nth(int64_t{1}, largs);
          const auto cmp_val = [&]() -> AlVal {
            if (al_eq(xa_air_v_op_tag(la0), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(la0), mname) &&
              al_eq(xa_air_v_op_tag(la1), al_sym("imm-i"))) {
              return xa_air_v_op_arg1(la1);
            } else if (al_eq(xa_air_v_op_tag(la1), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(la1), mname) &&
              al_eq(xa_air_v_op_tag(la0), al_sym("imm-i"))) {
              return xa_air_v_op_arg1(la0);
            } else {
              return nullptr;
            }
          }();
          if (al_is_null(muc) ||
            (!(muc == int64_t{1})) ||
            al_is_null(cmp_val) ||
            (!al_is_int(cmp_val)) ||
            al_is_f64(cmp_val)) {
            return nullptr;
          } else {
            const auto pargs = xa_air_inst_args(prev_ins);
            const auto pa0 = al_nth(int64_t{0}, pargs);
            const auto pa1 = al_nth(int64_t{1}, pargs);
            const auto b0 = al_if(al_eq(xa_air_v_op_tag(pa1), al_sym("imm-i")), [&]() { return xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa1)); }, [&]() { return nullptr; });
            const auto b1 = al_if((al_is_null(b0) && al_eq(xa_air_v_op_tag(pa0), al_sym("imm-i"))), [&]() { return xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa0)); }, [&]() { return nullptr; });
            const auto bit = al_if((!al_is_null(b0)), [&]() { return b0; }, [&]() { return b1; });
            const auto mask_val = [&]() -> AlVal {
              if (!al_is_null(b0)) {
                return xa_air_v_op_arg1(pa1);
              } else if (!al_is_null(b1)) {
                return xa_air_v_op_arg1(pa0);
              } else {
                return nullptr;
              }
            }();
            const auto src_op = al_if((!al_is_null(b0)), [&]() { return pa0; }, [&]() { return pa1; });
            const auto bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(al_head(pdsts)));
            if (al_is_null(bit) || (bit >= bw)) {
              return nullptr;
            } else {
              const auto wmod = [&]() -> AlVal {
                const auto xar_case_k = bw;
                if (al_is_int(xar_case_k)) {
                  switch (al_int(xar_case_k)) {
                    case int64_t{8}:
                    {
                      return int64_t{256};
                    }
                    case int64_t{16}:
                    {
                      return int64_t{65536};
                    }
                    case int64_t{32}:
                    {
                      return int64_t{4294967296LL};
                    }
                    default: break;
                  }
                }
                return al_big_int("18446744073709551616");
              }();
              const auto ucmp = al_mod(cmp_val, wmod);
              const auto umsk = al_mod(mask_val, wmod);
              if (al_equal(ucmp, int64_t{0})) {
                return al_list((al_equal(lop, "l.eq") ? "eq" : "ne"), src_op, bit);
              } else if (al_equal(ucmp, umsk)) {
                return al_list((al_equal(lop, "l.eq") ? "ne" : "eq"), src_op, bit);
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

/// Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context.
[[nodiscard]] AlVal xa_be_a64_match_tbz_br(auto insts, auto ni, auto term, auto use_cnt_m) {
  return xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, nullptr, nullptr, nullptr);
}

/// Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`.
[[nodiscard]] AlVal xa_be_a64_lower_tbz_br(auto cc, auto src_op, auto bit, auto bid, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_a64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_a64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto sg = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto treg = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
  const auto st1 = al_if((sg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
  return xa_be_a64_emit_z_br(
    cc,
    al_cons(treg, bit),
    bid,
    tbref,
    fbref,
    next_bid,
    air_fn,
    ctx,
    st1
  );
}

/// Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`.
[[nodiscard]] AlVal xa_be_a64_match_tst_br_ex(auto insts, auto ni, auto term, auto use_cnt_m, auto ctx, auto air_fn, auto from_bjoin_p) {
  if ((ni < int64_t{2}) ||
    al_is_null(term) ||
    (!(al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br")))) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
      const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
      const auto ldsts = xa_air_inst_dsts(last_ins);
      if ((!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) ||
        (!al_is_pair(ldsts)) ||
        (!al_is_null(al_tail(ldsts))) ||
        (!(al_equal(xa_air_v_dst_name(al_head(ldsts)), cname))) ||
        (!(al_truthy(xa_be_a64_br_cond_only_in_term_p(
          cname,
          targs,
          use_cnt_m,
          air_fn,
          al_at_c<7>(ctx),
          from_bjoin_p
        ))))) {
        return nullptr;
      } else {
        const auto prev_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
        const auto pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
        const auto pdsts = xa_air_inst_dsts(prev_ins);
        if ((!(al_equal(pop, "l.and"))) || (!al_is_pair(pdsts)) || (!al_is_null(al_tail(pdsts)))) {
          return nullptr;
        } else {
          const auto mname = xa_air_v_dst_name(al_head(pdsts));
          const auto muc = xa_be_a64_use_cnt_get(use_cnt_m, mname);
          const auto largs = xa_air_inst_args(last_ins);
          const auto la0 = al_nth(int64_t{0}, largs);
          const auto la1 = al_nth(int64_t{1}, largs);
          const auto z_p = ((al_eq(xa_air_v_op_tag(la0), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(la0), mname) &&
              al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(la1), int64_t{0})) ||
            (al_eq(xa_air_v_op_tag(la1), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(la1), mname) &&
              al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(la0), int64_t{0})));
          if (al_is_null(muc) || (!(muc == int64_t{1})) || (!al_truthy(z_p))) {
            return nullptr;
          } else {
            const auto pargs = xa_air_inst_args(prev_ins);
            const auto pa0 = al_nth(int64_t{0}, pargs);
            const auto pa1 = al_nth(int64_t{1}, pargs);
            const auto cc = (al_equal(lop, "l.eq") ? "eq" : "ne");
            const auto bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(al_head(pdsts)));
            const auto wmod = [&]() -> AlVal {
              const auto xar_case_k = bw;
              if (al_is_int(xar_case_k)) {
                switch (al_int(xar_case_k)) {
                  case int64_t{8}:
                  {
                    return int64_t{256};
                  }
                  case int64_t{16}:
                  {
                    return int64_t{65536};
                  }
                  case int64_t{32}:
                  {
                    return int64_t{4294967296LL};
                  }
                  default: break;
                }
              }
              return al_big_int("18446744073709551616");
            }();
            const auto i1_p = (al_eq(xa_air_v_op_tag(pa1), al_sym("imm-i")) &&
              al_is_int(xa_air_v_op_arg1(pa1)) &&
              (!al_is_f64(xa_air_v_op_arg1(pa1))));
            const auto i0_p = ((!al_truthy(i1_p)) &&
              al_eq(xa_air_v_op_tag(pa0), al_sym("imm-i")) &&
              al_is_int(xa_air_v_op_arg1(pa0)) &&
              (!al_is_f64(xa_air_v_op_arg1(pa0))));
            const auto src_op = [&]() -> AlVal {
              if (al_truthy(i1_p)) {
                return pa0;
              } else if (al_truthy(i0_p)) {
                return pa1;
              } else {
                return nullptr;
              }
            }();
            const auto raw_mask = [&]() -> AlVal {
              if (al_truthy(i1_p)) {
                return xa_air_v_op_arg1(pa1);
              } else if (al_truthy(i0_p)) {
                return xa_air_v_op_arg1(pa0);
              } else {
                return nullptr;
              }
            }();
            const auto umsk = al_if(al_is_null(raw_mask), [&]() { return nullptr; }, [&]() { return al_mod(raw_mask, wmod); });
            const auto bm = al_if((al_is_null(umsk) || al_equal(umsk, int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_be_a64_encode_bitmask(umsk); });
            if (!al_is_null(bm)) {
              return al_list(al_sym("bm"), cc, src_op, bm);
            } else if (bw == int64_t{64}) {
              const auto loc_map = al_at_c<2>(ctx);
              const auto vmap = al_at_c<3>(ctx);
              const auto fr = al_at_c<4>(ctx);
              const auto g0 = al_if(al_eq(xa_air_v_op_tag(pa0), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa0), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
              const auto g1 = al_if(al_eq(xa_air_v_op_tag(pa1), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa1), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
              if ((g0 >= int64_t{0}) || (g1 >= int64_t{0}) || al_truthy(i0_p) || al_truthy(i1_p)) {
                return al_list(al_sym("rr"), cc, pa0, pa1, g0, g1);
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
}

/// Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context.
[[nodiscard]] AlVal xa_be_a64_match_tst_br(auto insts, auto ni, auto term, auto use_cnt_m, auto ctx) {
  return xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, nullptr, nullptr);
}

/// Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch.
[[nodiscard]] AlVal xa_be_a64_lower_tst_br(auto m, auto bid, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto kind = al_nth(int64_t{0}, m);
  const auto cc = al_nth(int64_t{1}, m);
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_a64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_a64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  if (al_eq(kind, al_sym("bm"))) {
    const auto src_op = al_nth(int64_t{2}, m);
    const auto bm = al_nth(int64_t{3}, m);
    const auto sg = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto r0 = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
    const auto st1 = al_if((sg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
    const auto top = ((al_nth(int64_t{0}, bm) == int64_t{1}) ? al_sym("tst-bm") : al_sym("tst-bm0"));
    const auto st2 = xa_be_a64_emit(al_list(top, r0, al_nth(int64_t{1}, bm), al_nth(int64_t{2}, bm)), st1);
    return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st2);
  } else {
    const auto pa0 = al_nth(int64_t{2}, m);
    const auto pa1 = al_nth(int64_t{3}, m);
    const auto g0 = al_nth(int64_t{4}, m);
    const auto g1 = al_nth(int64_t{5}, m);
    if (g0 >= int64_t{0}) {
      const auto r1 = al_if((g1 >= int64_t{0}), [&]() { return g1; }, [&]() { return int64_t{17}; });
      [[maybe_unused]] const auto _x_th_1 = al_if((g1 >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(pa1, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st); });
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("tst-r"), g0, r1), _x_th_1);
      return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, _x_th_2);
    } else if (g1 >= int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(pa0, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("tst-r"), int64_t{16}, g1), _x_th_2);
      return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, _x_th_3);
    } else if (al_eq(xa_air_v_op_tag(pa1), al_sym("imm-i"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(pa0, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(pa1, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("tst-r"), int64_t{16}, int64_t{17}), _x_th_3);
      return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, _x_th_4);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(pa1, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(pa0, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("tst-r"), int64_t{16}, int64_t{17}), _x_th_3);
      return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, _x_th_4);
    }
  }
}

/// Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction.
[[nodiscard]] AlVal xa_be_a64_fusible_br_p_ex(auto insts, auto ni, auto term, auto use_cnt_m, auto air_fn, auto bmap, auto from_bjoin_p) {
  if ((ni <= int64_t{0}) ||
    al_is_null(term) ||
    (!(al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br")))) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
      const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
      const auto ldsts = xa_air_inst_dsts(last_ins);
      if (al_truthy(xa_be_a64_cmp_op_p(lop)) || al_equal(lop, "l.fcmp")) {
        return al_and(
          al_is_pair(ldsts),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(ldsts)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_v_dst_name(al_head(ldsts)), cname),
                  [&]() -> AlVal {
                    return xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p);
                  }
                );
              }
            );
          }
        );
      } else if (al_equal(lop, "l.add.ovf") ||
        al_equal(lop, "l.sub.ovf") ||
        al_equal(lop, "l.mul.ovf") ||
        al_equal(lop, "l.add.c") ||
        al_equal(lop, "l.sub.c")) {
        return al_and(
          al_is_pair(ldsts),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(ldsts)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname),
                  [&]() -> AlVal {
                    return xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p);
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
  }
}

/// Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution.
[[nodiscard]] AlVal xa_be_a64_fusible_br_p(auto insts, auto ni, auto term, auto use_cnt_m) {
  return xa_be_a64_fusible_br_p_ex(insts, ni, term, use_cnt_m, nullptr, nullptr, nullptr);
}

/// Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion).
[[nodiscard]] AlVal xa_be_a64_cmp_zero_arg(auto op_a, auto op_b) {
  if (al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(op_b), int64_t{0})) {
    return op_a;
  } else if (al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(op_a), int64_t{0})) {
    return op_b;
  } else {
    return nullptr;
  }
}

/// Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`.
[[nodiscard]] AlVal xa_be_a64_match_shift_cmp_br_ex(auto insts, auto ni, auto term, auto use_cnt_m, auto ctx, auto air_fn, auto from_bjoin_p) {
  if ((ni < int64_t{2}) ||
    al_is_null(term) ||
    (!(al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br")))) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
      const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
      const auto ldsts = xa_air_inst_dsts(last_ins);
      if ((!al_truthy(xa_be_a64_cmp_op_p(lop))) ||
        (!al_is_pair(ldsts)) ||
        (!al_is_null(al_tail(ldsts))) ||
        (!(al_equal(xa_air_v_dst_name(al_head(ldsts)), cname))) ||
        (!(al_truthy(xa_be_a64_br_cond_only_in_term_p(
          cname,
          targs,
          use_cnt_m,
          air_fn,
          al_at_c<7>(ctx),
          from_bjoin_p
        ))))) {
        return nullptr;
      } else {
        const auto prev_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
        const auto pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
        const auto pdsts = xa_air_inst_dsts(prev_ins);
        if ((!(al_equal(pop, "l.shl") || al_equal(pop, "l.shr") || al_equal(pop, "l.sar"))) ||
          (!al_is_pair(pdsts)) ||
          (!al_is_null(al_tail(pdsts))) ||
          (!al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(al_head(pdsts)))))) {
          return nullptr;
        } else {
          const auto sname = xa_air_v_dst_name(al_head(pdsts));
          const auto suc = xa_be_a64_use_cnt_get(use_cnt_m, sname);
          const auto pargs = xa_air_inst_args(prev_ins);
          const auto sh_op = al_nth(int64_t{1}, pargs);
          if (al_is_null(suc) ||
            (!(suc == int64_t{1})) ||
            (!(al_eq(xa_air_v_op_tag(sh_op), al_sym("imm-i")))) ||
            (!al_is_int(xa_air_v_op_arg1(sh_op))) ||
            al_is_f64(xa_air_v_op_arg1(sh_op))) {
            return nullptr;
          } else {
            const auto cnt = al_mod(xa_air_v_op_arg1(sh_op), int64_t{64});
            const auto largs = xa_air_inst_args(last_ins);
            const auto la0 = al_nth(int64_t{0}, largs);
            const auto la1 = al_nth(int64_t{1}, largs);
            const auto rhs_m = (al_eq(xa_air_v_op_tag(la1), al_sym("var")) && al_equal(xa_air_v_op_arg1(la1), sname));
            const auto lhs_m = ((!al_truthy(rhs_m)) &&
              al_eq(xa_air_v_op_tag(la0), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(la0), sname));
            if ((cnt == int64_t{0}) || (!(al_truthy(rhs_m) || al_truthy(lhs_m)))) {
              return nullptr;
            } else {
              const auto other_op = al_if(al_truthy(rhs_m), [&]() { return la0; }, [&]() { return la1; });
              const auto src_op = al_nth(int64_t{0}, pargs);
              const auto cc0 = xa_be_a64_cmp_op_cc(lop);
              const auto cc = al_if(al_truthy(lhs_m), [&]() { return xa_be_a64_swap_cc(cc0); }, [&]() { return cc0; });
              if (al_is_null(cc) || (!(al_eq(xa_air_v_op_tag(other_op), al_sym("var"))))) {
                return nullptr;
              } else {
                const auto loc_map = al_at_c<2>(ctx);
                const auto vmap = al_at_c<3>(ctx);
                const auto fr = al_at_c<4>(ctx);
                const auto og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr);
                const auto sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
                if ((og < int64_t{0}) && (sg < int64_t{0})) {
                  return nullptr;
                } else {
                  const auto cop = [&]() -> AlVal {
                    if (al_equal(pop, "l.shl")) {
                      return al_sym("cmp-r-lsl");
                    } else if (al_equal(pop, "l.shr")) {
                      return al_sym("cmp-r-lsr");
                    } else {
                      return al_sym("cmp-r-asr");
                    }
                  }();
                  return al_list(cop, cc, other_op, og, src_op, sg, cnt);
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`.
[[nodiscard]] AlVal xa_be_a64_lower_shift_cmp_br(auto m, auto bid, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto cop = al_nth(int64_t{0}, m);
  const auto cc = al_nth(int64_t{1}, m);
  const auto other_op = al_nth(int64_t{2}, m);
  const auto og = al_nth(int64_t{3}, m);
  const auto src_op = al_nth(int64_t{4}, m);
  const auto sg = al_nth(int64_t{5}, m);
  const auto cnt = al_nth(int64_t{6}, m);
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_a64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_a64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto rn = al_if((og >= int64_t{0}), [&]() { return og; }, [&]() { return int64_t{16}; });
  const auto rm = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    if (og < int64_t{0}) {
      return xa_be_a64_load_op_gpr(other_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    } else if (sg < int64_t{0}) {
      return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    } else {
      return st;
    }
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(cop, rn, rm, cnt), _x_th_1);
  return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, _x_th_2);
}

/// Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`.
[[nodiscard]] AlVal xa_be_a64_lower_fused_br(auto bid, auto last_ins, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
  const auto largs = xa_air_inst_args(last_ins);
  const auto ldsts = xa_air_inst_dsts(last_ins);
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_a64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_a64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  if (al_truthy(xa_be_a64_cmp_op_p(lop))) {
    const auto la0 = al_nth(int64_t{0}, largs);
    const auto la1 = al_nth(int64_t{1}, largs);
    const auto zarg = [&]() -> AlVal {
      if (al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) {
        const auto za = xa_be_a64_cmp_zero_arg(la0, la1);
        if (al_is_null(za)) {
          return nullptr;
        } else {
          return al_cons(xa_be_a64_cmp_op_cc(lop), za);
        }
      } else if (al_equal(lop, "l.ule") &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la1), int64_t{0})) {
        return al_cons("eq", la0);
      } else if (al_equal(lop, "l.ugt") &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la1), int64_t{0})) {
        return al_cons("ne", la0);
      } else if (al_equal(lop, "l.uge") &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la0), int64_t{0})) {
        return al_cons("eq", la1);
      } else if (al_equal(lop, "l.ult") &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la0), int64_t{0})) {
        return al_cons("ne", la1);
      } else {
        return nullptr;
      }
    }();
    const auto sinfo = [&]() -> AlVal {
      if (!al_is_null(zarg)) {
        return nullptr;
      } else if ((al_equal(lop, "l.lt") || al_equal(lop, "l.ge")) &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la1), int64_t{0})) {
        return al_cons((al_equal(lop, "l.lt") ? "ne" : "eq"), la0);
      } else if ((al_equal(lop, "l.gt") || al_equal(lop, "l.le")) &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la0), int64_t{0})) {
        return al_cons((al_equal(lop, "l.gt") ? "ne" : "eq"), la1);
      } else {
        return nullptr;
      }
    }();
    const auto uinfo = [&]() -> AlVal {
      if ((!al_is_null(zarg)) || (!al_is_null(sinfo))) {
        return nullptr;
      } else if ((al_equal(lop, "l.ugt") || al_equal(lop, "l.ule")) &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(al_str(xa_air_v_op_type(la0, valtbl)), "i64")) {
        const auto k = xa_air_v_op_arg1(la1);
        if (al_equal(k, int64_t{4294967295LL})) {
          return al_list((al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, int64_t{32});
        } else if (al_equal(k, int64_t{65535})) {
          return al_list((al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, int64_t{16});
        } else if (al_equal(k, int64_t{255})) {
          return al_list((al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, int64_t{8});
        } else {
          return nullptr;
        }
      } else if ((al_equal(lop, "l.ult") || al_equal(lop, "l.uge")) &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(al_str(xa_air_v_op_type(la1, valtbl)), "i64")) {
        const auto k = xa_air_v_op_arg1(la0);
        if (al_equal(k, int64_t{4294967295LL})) {
          return al_list((al_equal(lop, "l.ult") ? "ne" : "eq"), la1, int64_t{32});
        } else if (al_equal(k, int64_t{65535})) {
          return al_list((al_equal(lop, "l.ult") ? "ne" : "eq"), la1, int64_t{16});
        } else if (al_equal(k, int64_t{255})) {
          return al_list((al_equal(lop, "l.ult") ? "ne" : "eq"), la1, int64_t{8});
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(zarg)) {
      const auto zcc = al_head(zarg);
      const auto zop = al_tail(zarg);
      const auto zg = al_if(al_eq(xa_air_v_op_tag(zop), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(zop), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      const auto zreg = al_if((zg >= int64_t{0}), [&]() { return zg; }, [&]() { return int64_t{16}; });
      const auto st1 = al_if((zg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(zop, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
      return xa_be_a64_emit_z_br(zcc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (!al_is_null(sinfo)) {
      const auto sarg = al_tail(sinfo);
      const auto sg = al_if(al_eq(xa_air_v_op_tag(sarg), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(sarg), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      const auto sreg = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
      const auto st1 = al_if((sg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(sarg, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
      return xa_be_a64_emit_z_br(
        al_head(sinfo),
        al_cons(sreg, int64_t{63}),
        bid,
        tbref,
        fbref,
        next_bid,
        air_fn,
        ctx,
        st1
      );
    } else if (!al_is_null(uinfo)) {
      const auto ucc = al_nth(int64_t{0}, uinfo);
      const auto uop = al_nth(int64_t{1}, uinfo);
      const auto ush = al_nth(int64_t{2}, uinfo);
      const auto ug = al_if(al_eq(xa_air_v_op_tag(uop), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(uop), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      const auto ureg = al_if((ug >= int64_t{0}), [&]() { return ug; }, [&]() { return int64_t{16}; });
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_if((ug >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(uop, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
        return xa_be_a64_emit(al_list(al_sym("ubfm"), int64_t{16}, ureg, ush, int64_t{63}), _x_th_1);
      }();
      return xa_be_a64_emit_z_br(ucc, int64_t{16}, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else {
      const auto cres = xa_be_a64_emit_cmp_flags_cc(
        xa_be_a64_cmp_op_cc(lop),
        nullptr,
        la0,
        la1,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
      return xa_be_a64_emit_cc_br(
        al_head(cres),
        bid,
        tbref,
        fbref,
        next_bid,
        air_fn,
        ctx,
        al_tail(cres)
      );
    }
  } else if (al_equal(lop, "l.fcmp")) {
    const auto fres = xa_be_a64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st);
    const auto pred = al_head(fres);
    const auto st1 = al_tail(fres);
    const auto cc1 = xa_be_a64_fcmp_single_cc(pred);
    if (!al_is_null(cc1)) {
      return xa_be_a64_emit_cc_br(cc1, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else {
      return xa_be_a64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    }
  } else {
    const auto d0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_head(ldsts)), loc_map, vmap, fr);
    const auto kind = [&]() -> AlVal {
      if (al_equal(lop, "l.add.ovf")) {
        return al_sym("add-ovf");
      } else if (al_equal(lop, "l.sub.ovf")) {
        return al_sym("sub-ovf");
      } else if (al_equal(lop, "l.add.c")) {
        return al_sym("add-c");
      } else if (al_equal(lop, "l.sub.c")) {
        return al_sym("sub-c");
      } else {
        return al_sym("mul-ovf");
      }
    }();
    const auto res = xa_be_a64_emit_alu_ovf_core(
      kind,
      d0_xloc,
      nullptr,
      nullptr,
      al_nth(int64_t{0}, largs),
      al_nth(int64_t{1}, largs),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    if (al_equal(al_head(res), "never")) {
      return xa_be_a64_emit_jump_to_bref(bid, fbref, next_bid, air_fn, ctx, al_tail(res));
    } else {
      return xa_be_a64_emit_cc_br(
        al_head(res),
        bid,
        tbref,
        fbref,
        next_bid,
        air_fn,
        ctx,
        al_tail(res)
      );
    }
  }
}

/// Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless.
[[nodiscard]] AlVal xa_be_a64_emit_trap_call(auto lbl, auto fr, auto st) {
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(xa_be_a64_fr_frameless_p(fr))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}), _x_th_2);
    } else {
      return st;
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("bl"), lbl), _x_th_1);
  return xa_be_a64_emit(al_list(al_sym("brk"), int64_t{0}), _x_th_2);
}

/// Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf.
[[nodiscard]] AlVal xa_be_a64_emit_trap_call_cold(auto lbl, auto fr, auto st) {
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(xa_be_a64_fr_frameless_p(fr))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_cold(
        al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        _x_th_1
      );
      return xa_be_a64_emit_cold(al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}), _x_th_2);
    } else {
      return st;
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_cold(al_list(al_sym("bl"), lbl), _x_th_1);
  return xa_be_a64_emit_cold(al_list(al_sym("brk"), int64_t{0}), _x_th_2);
}

/// Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label.
[[nodiscard]] AlVal xa_be_a64_trap_label(auto kind) {
  if (al_equal(kind, "type")) {
    return "rt_err_type";
  } else if (al_equal(kind, "pair")) {
    return "rt_err_pair";
  } else if (al_equal(kind, "int")) {
    return "rt_err_not_num";
  } else if (al_equal(kind, "i64")) {
    return "rt_err_i64_val";
  } else if (al_equal(kind, "bounds")) {
    return "rt_prim_oob";
  } else if (al_equal(kind, "div0")) {
    return "rt_div_zero";
  } else if (al_equal(kind, "arity")) {
    return "rt_err_arity";
  } else if (al_equal(kind, "overflow")) {
    return "rt_err_i64raw_ovf";
  } else if (al_equal(kind, "cap")) {
    return "rt_sb_cap_err";
  } else if (al_equal(kind, "stack")) {
    return "rt_sb_stack_err";
  } else if (al_equal(kind, "fuel")) {
    return "rt_sandbox_fuel_err";
  } else if (al_equal(kind, "oom")) {
    return "rt_gc_oom";
  } else {
    return "rt_err_type";
  }
}

/// Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/*`,
/// `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
[[nodiscard]] AlVal xa_be_a64_lower_term(auto bid, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  if (al_is_null(term)) {
    return st;
  } else {
    const auto opstr = xa_be_a64_op_str(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    const auto fn_lbl_map = al_at_c<0>(ctx);
    const auto data_map = al_at_c<1>(ctx);
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto fr = al_at_c<4>(ctx);
    const auto valtbl = xa_air_fn_valtbl(air_fn);
    if (al_equal(opstr, "jump")) {
      return xa_be_a64_emit_jump_to_bref(bid, al_head(args), next_bid, air_fn, ctx, st);
    } else if (al_equal(opstr, "br")) {
      const auto op_c = al_nth(int64_t{0}, args);
      const auto tbref = al_nth(int64_t{1}, args);
      const auto fbref = al_nth(int64_t{2}, args);
      const auto cg = al_if(al_eq(xa_air_v_op_tag(op_c), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      const auto zreg = al_if((cg >= int64_t{0}), [&]() { return cg; }, [&]() { return int64_t{16}; });
      const auto st_tst = al_if((cg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(op_c, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
      return xa_be_a64_emit_z_br("ne", zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st_tst);
    } else if (al_equal(opstr, "ret")) {
      return xa_be_a64_emit_ret(bid, args, air_fn, ctx, st);
    } else if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
      const auto cname = xa_air_v_callee_name(args);
      const auto flbl = xa_be_a64_fn_lbl(cname, fn_lbl_map);
      const auto tg = xa_be_a64_retguard_code(xa_air_term_attrs(term));
      const auto lay = xa_air_int_call_layout(term, xa_air_ra_target_a64());
      const auto st0 = [&]() -> AlVal {
        if (al_is_null(lay)) {
          return xa_be_a64_emit_fixed_args_setup(
            al_tail(args),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        } else {
          return xa_be_a64_emit_abi_args_setup(
            lay,
            al_tail(args),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            true,
            st
          );
        }
      }();
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_prof_exit(fr, _x_th_1);
        return xa_be_a64_emit_epilogue(fr, _x_th_2);
      }();
      if (al_is_null(tg)) {
        return xa_be_a64_emit(al_list(al_sym("b"), flbl), st1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{10}, flbl), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{11}, tg, int64_t{0}), _x_th_2);
        return xa_be_a64_emit(al_list(al_sym("b"), "rt_tail_guard"), _x_th_3);
      }
    } else if (al_equal(opstr, "switch")) {
      const auto jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, args, valtbl);
      if (!al_is_null(jinfo)) {
        return xa_be_a64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st);
      } else {
        const auto op_scrut = al_head(args);
        const auto sty = xa_air_v_op_type(op_scrut, valtbl);
        const auto scrut_val_p = xa_air_v_type_is_p(sty, "val");
        const auto rev_rest = al_reverse(al_tail(args));
        const auto def_bref = al_head(rev_rest);
        const auto arms = al_reverse(al_tail(rev_rest));
        return xa_be_a64_emit_switch_arms(
          bid,
          op_scrut,
          scrut_val_p,
          arms,
          def_bref,
          next_bid,
          air_fn,
          ctx,
          st
        );
      }
    } else if (al_equal(opstr, "tailcall.clo")) {
      return xa_be_a64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st);
    } else if (al_equal(opstr, "tailcall.rt")) {
      const auto rt_name = xa_air_v_callee_name(args);
      const auto cargs = al_tail(args);
      const auto var_p = xa_be_a64_rt_variadic_p(rt_name);
      const auto tg = xa_be_a64_retguard_code(xa_air_term_attrs(term));
      if (al_truthy(var_p)) {
        const auto argc = xa_list_len(cargs);
        const auto st1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64(int64_t{0}, argc, _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_argv_ptr(int64_t{1}, argc, fr, _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
            al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
            _x_th_4
          );
          [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bl"), rt_name), _x_th_5);
          return xa_be_a64_scrub_stage_slots(argc, fr, _x_th_6);
        }();
        if (al_is_null(tg)) {
          return xa_be_a64_emit_mv_fwd_epilogue(fr, st1);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{11}, tg, int64_t{0}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_tail_guard_chk"), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_prof_exit(fr, _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_epilogue(fr, _x_th_4);
          return xa_be_a64_emit(al_list(al_sym("ret")), _x_th_5);
        }
      } else {
        const auto st1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fixed_args_setup(
            cargs,
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_1
          );
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_prof_exit(fr, _x_th_2);
          return xa_be_a64_emit_epilogue(fr, _x_th_3);
        }();
        if (al_is_null(tg)) {
          return xa_be_a64_emit(al_list(al_sym("b"), rt_name), st1);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{10}, rt_name), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{11}, tg, int64_t{0}), _x_th_2);
          return xa_be_a64_emit(al_list(al_sym("b"), "rt_tail_guard"), _x_th_3);
        }
      }
    } else {
      return xa_be_a64_lower_term_g2(st, opstr, args, data_map, loc_map, vmap, fr);
    }
  }
}

/// Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_lower_term_g2(auto st, auto opstr, auto args, auto data_map, auto loc_map, auto vmap, auto fr) {
  if (al_equal(opstr, "h.catch-ret")) {
    const auto m = xa_list_len(args);
    if (m == int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("b"), "rt_unwind_return"), _x_th_3);
    } else if (m == int64_t{1}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(
        al_head(args),
        int64_t{0},
        loc_map,
        vmap,
        fr,
        true,
        data_map,
        _x_th_2
      );
      return xa_be_a64_emit(al_list(al_sym("b"), "rt_unwind_return"), _x_th_3);
    } else {
      const auto lnoa_r = xa_be_a64_new_lbl(".Lcrna_", st);
      const auto lnoa = al_head(lnoa_r);
      const auto st1 = xa_be_a64_store_mv_extra(
        args,
        int64_t{0},
        true,
        loc_map,
        vmap,
        fr,
        data_map,
        al_tail(lnoa_r)
      );
      const auto tret = sexp("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7");
      const auto mv_pairs = xa_be_a64_mv_reg_pairs_typed(args, tret, true, loc_map, vmap, nullptr, nullptr);
      const auto movs = al_if(al_is_null(al_head(mv_pairs)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(mv_pairs), "x16"); });
      [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
        if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
          throw std::runtime_error(al_str(al_cat("A64 catch-ret parcopy err: ", al_nth(int64_t{1}, movs))));
        } else {
          return xa_be_a64_emit_parcopy_movs(movs, fr, st1);
        }
      }();
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_imm_typed_args(al_tail(mv_pairs), loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{28}, int64_t{208}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{9}, "rt_unwind_return"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{65496},
        int64_t{17},
        _x_th_4
      );
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{16}, lnoa), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2}),
        _x_th_6
      );
      [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{-2}),
        _x_th_7
      );
      [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{-2}),
        _x_th_8
      );
      [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{-2}),
        _x_th_9
      );
      [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2}),
        _x_th_10
      );
      [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{0}, int64_t{9}, int64_t{8}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{1}, int64_t{9}), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_arena_unwind_to"), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2}),
        _x_th_14
      );
      [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{2}),
        _x_th_15
      );
      [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{2}),
        _x_th_16
      );
      [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2}),
        _x_th_17
      );
      [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit(
        al_list(al_sym("ldp-post"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2}),
        _x_th_18
      );
      [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit(al_list(al_sym("lbl"), lnoa), _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_imm64(int64_t{16}, m, _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
        _x_th_21
      );
      [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{8}), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
        _x_th_23
      );
      [[maybe_unused]] const auto _x_th_25 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{0}), _x_th_24);
      [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit(
        al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{208}),
        _x_th_25
      );
      [[maybe_unused]] const auto _x_th_27 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{29}, int64_t{9}, int64_t{8}), _x_th_26);
      [[maybe_unused]] const auto _x_th_28 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{16}), _x_th_27);
      [[maybe_unused]] const auto _x_th_29 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{31}, int64_t{16}), _x_th_28);
      [[maybe_unused]] const auto _x_th_30 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{9}, int64_t{24}), _x_th_29);
      return xa_be_a64_emit(al_list(al_sym("br"), int64_t{16}), _x_th_30);
    }
  } else if (al_equal(opstr, "trap")) {
    const auto kind = xa_be_a64_op_str(xa_air_v_op_arg1(al_head(args)));
    if (al_equal(kind, "leaf_bail")) {
      return xa_be_a64_leaf_bail_lower(data_map, st);
    } else if (al_equal(kind, "user")) {
      const auto targs = al_tail(args);
      const auto argc = xa_list_len(targs);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_stage_argv_loop(targs, int64_t{0}, argc, fr, loc_map, vmap, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64(int64_t{0}, argc, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_argv_ptr(int64_t{1}, argc, fr, _x_th_3);
      return xa_be_a64_emit_trap_call("rt_b_error", fr, _x_th_4);
    } else if (al_equal(kind, "i64") && al_is_pair(al_tail(args))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        al_nth(int64_t{1}, args),
        int64_t{0},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, _x_th_2);
    } else {
      return xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, st);
    }
  } else if (al_equal(opstr, "unreachable")) {
    return xa_be_a64_emit_trap_call("rt_err_type", fr, st);
  } else {
    throw std::runtime_error(al_str(al_cat("Unknown AIR terminator in xa_be_a64: ", opstr)));
  }
}

/// Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters.
[[nodiscard]] AlVal xa_be_a64_collect_handler_params(auto params, auto loc_map, auto vmap, auto fr, auto ra_acc, auto xl_acc, auto live_acc) {
  if (al_is_null(params)) {
    return al_list(al_reverse(ra_acc), al_reverse(xl_acc), al_reverse(live_acc));
  } else {
    const auto pname = xa_air_v_param_name(al_head(params));
    const auto vid = xa_air_ra_vmap_get(vmap, pname);
    const auto live_p = al_has(xa_be_a64_fr_live_m(fr), vid);
    const auto raloc = xa_be_a64_ra_loc(loc_map, vid);
    const auto xloc = xa_be_a64_resolve_loc(raloc, fr);
    return xa_be_a64_collect_handler_params(
      al_tail(params),
      loc_map,
      vmap,
      fr,
      al_cons(raloc, ra_acc),
      al_cons(xloc, xl_acc),
      al_cons(live_p, live_acc)
    );
  }
}

/// Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
/// single- or multi-value caught payloads while clearing `[x28 + 224]`.
[[nodiscard]] AlVal xa_be_a64_emit_handler_entry(auto blk, auto ctx, auto st) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto params = xa_air_blk_params(blk);
  const auto np = xa_list_len(params);
  const auto gpr_pairs = xa_append_fast(
    al_if(al_truthy(xa_be_a64_fr_counted_p(fr)), [&]() { return xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), int64_t{0}, nullptr); }, [&]() { return xa_be_a64_fr_saved_raw_offs(fr); }),
    xa_be_a64_fr_saved_rawsave(fr)
  );
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_restore_raw_pairs(al_sym("x"), gpr_pairs, _x_th_1);
    return xa_be_a64_restore_raw_pairs(al_sym("d"), xa_be_a64_fr_saved_fpsave(fr), _x_th_2);
  }();
  if (np == int64_t{0}) {
    return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st1);
  } else if (np == int64_t{1}) {
    const auto p0 = al_head(params);
    const auto pname = xa_air_v_param_name(p0);
    const auto live0 = xa_be_a64_vname_live_p(pname, vmap, xa_be_a64_fr_live_m(fr));
    const auto st2 = al_if(al_truthy(live0), [&]() { return xa_be_a64_store_gpr(xa_be_a64_vreg_loc(pname, loc_map, vmap, fr), int64_t{0}, st1); }, [&]() { return st1; });
    return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st2);
  } else {
    const auto hp = xa_be_a64_collect_handler_params(params, loc_map, vmap, fr, nullptr, nullptr, nullptr);
    return xa_be_a64_emit_mv_gpr_recv_core(
      al_nth(int64_t{0}, hp),
      al_nth(int64_t{1}, hp),
      al_nth(int64_t{2}, hp),
      fr,
      nullptr,
      st1
    );
  }
}

/// Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil.
[[nodiscard]] AlVal xa_be_a64_bool_join_info(auto blk, auto bid, auto use_cnt_m) {
  if (bid == int64_t{0}) {
    return nullptr;
  } else {
    const auto battrs = xa_air_blk_attrs(blk);
    if (al_is_pair(battrs) &&
      (al_truthy(xa_air_v_has_attr_p(battrs, "handler")) ||
        al_truthy(xa_air_v_has_attr_p(battrs, "loop-header")))) {
      return nullptr;
    } else {
      const auto params = xa_air_blk_params(blk);
      const auto tm = xa_air_blk_term(blk);
      if (al_is_null(params) ||
        al_is_pair(al_tail(params)) ||
        al_is_null(tm) ||
        (!(al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "br")))) {
        return nullptr;
      } else {
        const auto p0 = al_head(params);
        const auto pname = xa_air_v_param_name(p0);
        const auto pty = xa_air_v_param_type(p0);
        const auto bname = xa_air_blk_name(blk);
        const auto targs = xa_air_term_args(tm);
        const auto tc = al_head(targs);
        const auto tbref = al_nth(int64_t{1}, targs);
        const auto fbref = al_nth(int64_t{2}, targs);
        const auto insts = xa_air_blk_insts(blk);
        const auto ni = xa_air_v_ninsts(insts);
        if (al_truthy(xa_air_v_type_is_p(pty, "val")) ||
          (!(al_eq(xa_air_v_op_tag(tc), al_sym("var")))) ||
          (!(al_equal(xa_be_a64_use_cnt_get(use_cnt_m, pname), int64_t{1}))) ||
          al_equal(xa_air_v_op_arg1(tbref), bname) ||
          al_equal(xa_air_v_op_arg1(fbref), bname)) {
          return nullptr;
        } else {
          const auto cname = xa_air_v_op_arg1(tc);
          if ((ni == int64_t{0}) && al_equal(cname, pname)) {
            return al_list(tbref, fbref);
          } else if (ni == int64_t{1}) {
            const auto ins0 = xa_air_v_inst_at(insts, int64_t{0});
            const auto op0 = xa_be_a64_op_str(xa_air_inst_op(ins0));
            const auto d0s = xa_air_inst_dsts(ins0);
            const auto a0s = xa_air_inst_args(ins0);
            if (!(al_is_pair(d0s) &&
              al_is_null(al_tail(d0s)) &&
              al_equal(xa_air_v_dst_name(al_head(d0s)), cname) &&
              al_equal(xa_be_a64_use_cnt_get(use_cnt_m, cname), int64_t{1}))) {
              return nullptr;
            } else if ((al_equal(op0, "l.ne") || al_equal(op0, "l.eq")) &&
              al_truthy([&]() -> AlVal {
                const auto x0 = al_nth(int64_t{0}, a0s);
                const auto x1 = al_nth(int64_t{1}, a0s);
                return ((al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x0), pname) &&
                    al_eq(xa_air_v_op_tag(x1), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x1), int64_t{0})) ||
                  (al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x1), pname) &&
                    al_eq(xa_air_v_op_tag(x0), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x0), int64_t{0})));
              }())) {
              if (al_equal(op0, "l.eq")) {
                return al_list(fbref, tbref);
              } else {
                return al_list(tbref, fbref);
              }
            } else if (al_truthy(xa_air_v_type_is_p(pty, "b1")) &&
              al_equal(op0, "l.and") &&
              al_truthy([&]() -> AlVal {
                const auto x0 = al_nth(int64_t{0}, a0s);
                const auto x1 = al_nth(int64_t{1}, a0s);
                return ((al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x0), pname) &&
                    al_eq(xa_air_v_op_tag(x1), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x1), int64_t{1})) ||
                  (al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x1), pname) &&
                    al_eq(xa_air_v_op_tag(x0), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x0), int64_t{1})));
              }())) {
              return al_list(tbref, fbref);
            } else if (al_truthy(xa_air_v_type_is_p(pty, "b1")) && al_equal(op0, "l.zext")) {
              const auto has_ty = (al_is_pair(a0s) && al_eq(xa_air_v_op_tag(al_head(a0s)), al_sym("imm-type")));
              const auto s0 = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, a0s); }, [&]() { return al_head(a0s); });
              if (al_eq(xa_air_v_op_tag(s0), al_sym("var")) && al_equal(xa_air_v_op_arg1(s0), pname)) {
                return al_list(tbref, fbref);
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
    }
  }
}

/// Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
[[nodiscard]] AlVal xa_be_a64_build_bool_joins(auto blks, auto i, auto n, auto use_cnt_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto info = xa_be_a64_bool_join_info(blk, i, use_cnt_m);
    return xa_be_a64_build_bool_joins(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      use_cnt_m,
      al_if(al_is_null(info), [&]() { return m; }, [&]() { return al_put(m, xa_air_blk_name(blk), info); })
    );
  }
}

/// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
[[nodiscard]] AlVal xa_be_a64_resolve_bref(auto bref, auto bjoin_m, auto hops) {
  if ((hops <= int64_t{0}) || al_is_null(bjoin_m)) {
    return bref;
  } else {
    const auto bname = xa_air_v_op_arg1(bref);
    const auto bargs = xa_air_v_op_arg2(bref);
    const auto ent = al_if((al_is_pair(bargs) && al_is_null(al_tail(bargs))), [&]() { return al_get(bjoin_m, bname); }, [&]() { return nullptr; });
    if ((!al_is_null(ent)) && al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("imm-i"))) {
      const auto nxt = al_if(al_equal(xa_air_v_op_arg1(al_head(bargs)), int64_t{0}), [&]() { return al_nth(int64_t{1}, ent); }, [&]() { return al_nth(int64_t{0}, ent); });
      return xa_be_a64_resolve_bref(nxt, bjoin_m, al_fx_sub(hops, int64_t{1}));
    } else {
      return bref;
    }
  }
}

/// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
[[nodiscard]] AlVal xa_be_a64_norm_term_bjoin(auto term, auto bjoin_m) {
  if (al_is_null(term) ||
    al_is_null(bjoin_m) ||
    (al_len(bjoin_m) == int64_t{0}) ||
    (!(al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "jump")))) {
    return term;
  } else {
    const auto bref = al_head(xa_air_term_args(term));
    const auto bname = xa_air_v_op_arg1(bref);
    const auto bargs = xa_air_v_op_arg2(bref);
    const auto ent = al_if((al_is_pair(bargs) && al_is_null(al_tail(bargs))), [&]() { return al_get(bjoin_m, bname); }, [&]() { return nullptr; });
    if (al_is_null(ent)) {
      return term;
    } else {
      const auto a0 = al_head(bargs);
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
        return xa_air_mk_term(
          "br",
          al_list(
            a0,
            xa_be_a64_resolve_bref(al_nth(int64_t{0}, ent), bjoin_m, int64_t{5}),
            xa_be_a64_resolve_bref(al_nth(int64_t{1}, ent), bjoin_m, int64_t{5})
          ),
          nullptr,
          nullptr
        );
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
        return xa_air_mk_term(
          "jump",
          al_list(xa_be_a64_resolve_bref(bref, bjoin_m, int64_t{6})),
          nullptr,
          nullptr
        );
      } else {
        return term;
      }
    }
  }
}

/// Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
/// (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
[[nodiscard]] AlVal xa_be_a64_fusible_load_ext_kind(auto ins0, auto ins1, auto use_cnt_m) {
  const auto op1 = al_str(xa_air_inst_op(ins1));
  const auto ek = [&]() -> AlVal {
    if (al_equal(op1, "l.zext")) {
      return al_sym("zext");
    } else if (al_equal(op1, "l.sext")) {
      return al_sym("sext");
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ek)) {
    return nullptr;
  } else {
    const auto op0 = al_str(xa_air_inst_op(ins0));
    if (!(al_equal(op0, "l.load") ||
      al_equal(op0, "l.load.imm") ||
      al_equal(op0, "l.load.vol") ||
      al_equal(op0, "l.load.acq") ||
      al_equal(op0, "l.load.sc") ||
      al_equal(op0, "l.loadx"))) {
      return nullptr;
    } else {
      const auto d0s = xa_air_inst_dsts(ins0);
      const auto d1s = xa_air_inst_dsts(ins1);
      if (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s)))) {
        return nullptr;
      } else {
        const auto ld0 = al_head(d0s);
        const auto vname = xa_air_v_dst_name(ld0);
        const auto dty0 = al_str(xa_air_v_dst_type(ld0));
        const auto args0 = xa_air_inst_args(ins0);
        const auto has_ty0 = (al_is_pair(args0) && al_eq(xa_air_v_op_tag(al_head(args0)), al_sym("imm-type")));
        const auto mty0 = al_if(al_truthy(has_ty0), [&]() { return al_str(xa_air_v_op_arg1(al_head(args0))); }, [&]() { return dty0; });
        const auto args1 = xa_air_inst_args(ins1);
        const auto has_ty1 = (al_is_pair(args1) && al_eq(xa_air_v_op_tag(al_head(args1)), al_sym("imm-type")));
        const auto src1 = al_if(al_truthy(has_ty1), [&]() { return al_nth(int64_t{1}, args1); }, [&]() { return al_head(args1); });
        const auto dty1 = al_str(xa_air_v_dst_type(al_head(d1s)));
        if (al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), int64_t{1}) &&
          al_eq(xa_air_v_op_tag(src1), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(src1), vname) &&
          al_truthy([&]() -> AlVal {
            if (al_eq(ek, al_sym("zext"))) {
              return ((al_equal(mty0, "i8") &&
                  al_equal(dty0, "i8") &&
                  (al_equal(dty1, "i64") || al_equal(dty1, "i32") || al_equal(dty1, "i16"))) ||
                (al_equal(mty0, "i16") &&
                  al_equal(dty0, "i16") &&
                  (al_equal(dty1, "i64") || al_equal(dty1, "i32"))) ||
                (al_equal(mty0, "i32") && al_equal(dty0, "i32") && al_equal(dty1, "i64")));
            } else {
              return (al_equal(mty0, dty0) &&
                al_equal(dty1, "i64") &&
                (al_equal(mty0, "i8") || al_equal(mty0, "i16") || al_equal(mty0, "i32")));
            }
          }())) {
          return ek;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load.
[[nodiscard]] AlVal xa_be_a64_fusible_load_zext_p(auto ins0, auto ins1, auto use_cnt_m) {
  return al_eq(xa_be_a64_fusible_load_ext_kind(ins0, ins1, use_cnt_m), al_sym("zext"));
}

/// Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`).
[[nodiscard]] AlVal xa_be_a64_ty64_p(auto ty) {
  const auto s = al_str(ty);
  return (al_equal(s, "i64") || al_equal(s, "val") || al_equal(s, "ptr"));
}

/// Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil.
[[nodiscard]] AlVal xa_be_a64_shifted_alu_op(auto alu_op, auto sh_op) {
  if (al_equal(alu_op, "l.add") || al_equal(alu_op, "l.ptr.add")) {
    if (al_equal(sh_op, "l.shl")) {
      return al_sym("add-r-lsl");
    } else if (al_equal(sh_op, "l.shr")) {
      return al_sym("add-r-lsr");
    } else {
      return al_sym("add-r-asr");
    }
  } else if (al_equal(alu_op, "l.sub")) {
    if (al_equal(sh_op, "l.shl")) {
      return al_sym("sub-r-lsl");
    } else if (al_equal(sh_op, "l.shr")) {
      return al_sym("sub-r-lsr");
    } else {
      return al_sym("sub-r-asr");
    }
  } else if (al_equal(alu_op, "l.and")) {
    if (al_equal(sh_op, "l.shl")) {
      return al_sym("and-r-lsl");
    } else if (al_equal(sh_op, "l.shr")) {
      return al_sym("and-r-lsr");
    } else {
      return al_sym("and-r-asr");
    }
  } else if (al_equal(alu_op, "l.or")) {
    if (al_equal(sh_op, "l.shl")) {
      return al_sym("orr-r-lsl");
    } else if (al_equal(sh_op, "l.shr")) {
      return al_sym("orr-r-lsr");
    } else {
      return al_sym("orr-r-asr");
    }
  } else if (al_equal(alu_op, "l.xor")) {
    if (al_equal(sh_op, "l.shl")) {
      return al_sym("eor-r-lsl");
    } else if (al_equal(sh_op, "l.shr")) {
      return al_sym("eor-r-lsr");
    } else {
      return al_sym("eor-r-asr");
    }
  } else {
    return nullptr;
  }
}

/// Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible).
[[nodiscard]] AlVal xa_be_a64_match_cmp_select(auto ins0, auto ins1, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  if (!(al_equal(al_str(xa_air_inst_op(ins1)), "l.select"))) {
    return nullptr;
  } else {
    const auto op0 = al_str(xa_air_inst_op(ins0));
    const auto is_icmp = xa_be_a64_cmp_op_p(op0);
    const auto is_fcmp = ((!al_truthy(is_icmp)) && al_equal(op0, "l.fcmp"));
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (!((al_truthy(is_icmp) || al_truthy(is_fcmp)) &&
      al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(d1s) &&
      al_is_null(al_tail(d1s)))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_dst_name(al_head(d0s));
      const auto a1s = xa_air_inst_args(ins1);
      const auto op_c = al_nth(int64_t{0}, a1s);
      const auto op_t = al_nth(int64_t{1}, a1s);
      const auto op_f = al_nth(int64_t{2}, a1s);
      const auto d1 = al_head(d1s);
      const auto d1_ty = xa_air_v_dst_type(d1);
      const auto d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr);
      const auto dg = xa_be_a64_op_gpr_id(d1_xloc);
      const auto dx = xa_be_a64_op_fpr_id(d1_xloc);
      const auto f64_p = ((dx >= int64_t{0}) && al_equal(al_str(d1_ty), "f64"));
      const auto gpr_p = ((dg >= int64_t{0}) && (!al_truthy(xa_air_v_float_type_p(d1_ty))));
      if (!(al_equal(xa_be_a64_use_cnt_get(use_cnt_m, cname), int64_t{1}) &&
        al_eq(xa_air_v_op_tag(op_c), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(op_c), cname) &&
        (al_truthy(gpr_p) || al_truthy(f64_p)))) {
        return nullptr;
      } else {
        const auto kt = al_if(al_truthy(gpr_p), [&]() { return xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr); }, [&]() { return al_sym("f64"); });
        const auto kf = al_if(al_truthy(gpr_p), [&]() { return xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr); }, [&]() { return al_sym("f64"); });
        if (al_truthy(gpr_p) && al_eq(al_head(kt), al_sym("mem")) && al_eq(al_head(kf), al_sym("mem"))) {
          return nullptr;
        } else if (al_truthy(is_icmp)) {
          return al_list(
            al_sym("icmp"),
            op0,
            al_if(al_truthy(gpr_p), [&]() { return dg; }, [&]() { return dx; }),
            kt,
            kf,
            op_t,
            op_f
          );
        } else {
          const auto fargs = xa_air_inst_args(ins0);
          const auto has_pred = (al_is_pair(fargs) && al_eq(xa_air_v_op_tag(al_head(fargs)), al_sym("imm-sym")));
          const auto pred0 = al_if(al_truthy(has_pred), [&]() { return al_string_downcase(xa_air_v_op_arg1(al_head(fargs))); }, [&]() { return "eq"; });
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
          const auto cc1 = xa_be_a64_fcmp_single_cc(pred);
          if (al_is_null(cc1)) {
            return nullptr;
          } else {
            return al_list(
              al_sym("fcmp"),
              cc1,
              al_if(al_truthy(gpr_p), [&]() { return dg; }, [&]() { return dx; }),
              kt,
              kf,
              op_t,
              op_f
            );
          }
        }
      }
    }
  }
}

/// Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`.
[[nodiscard]] AlVal xa_be_a64_emit_fused_cmp_select(auto m, auto ins0, auto air_fn, auto ctx, auto st) {
  const auto kind = al_nth(int64_t{0}, m);
  const auto dg = al_nth(int64_t{2}, m);
  const auto kt = al_nth(int64_t{3}, m);
  const auto kf = al_nth(int64_t{4}, m);
  const auto op_t = al_nth(int64_t{5}, m);
  const auto op_f = al_nth(int64_t{6}, m);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto a0s = xa_air_inst_args(ins0);
  const auto cres = [&]() -> AlVal {
    if (al_eq(kind, al_sym("icmp"))) {
      return xa_be_a64_emit_cmp_flags_cc(
        xa_be_a64_cmp_op_cc(al_nth(int64_t{1}, m)),
        nullptr,
        al_nth(int64_t{0}, a0s),
        al_nth(int64_t{1}, a0s),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      const auto fr0 = xa_be_a64_emit_fcmp_flags(a0s, valtbl, loc_map, vmap, fr, data_map, st);
      return al_cons(al_nth(int64_t{1}, m), al_tail(fr0));
    }
  }();
  const auto eff_cc = al_head(cres);
  const auto st1 = al_tail(cres);
  if (al_eq(kt, al_sym("f64"))) {
    return xa_be_a64_emit_select_fcsel(dg, eff_cc, op_t, op_f, loc_map, vmap, fr, data_map, st1);
  } else {
    return xa_be_a64_emit_select_csel(
      dg,
      eff_cc,
      kt,
      kf,
      op_t,
      op_f,
      loc_map,
      vmap,
      fr,
      data_map,
      st1
    );
  }
}

/// Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`.
[[nodiscard]] AlVal xa_be_a64_match_ubfx(auto ins0, auto ins1, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  if (!(al_truthy([&]() -> AlVal {
      const auto o0 = al_str(xa_air_inst_op(ins0));
      return (al_equal(o0, "l.shr") || al_equal(o0, "l.sar"));
    }()) &&
    al_equal(al_str(xa_air_inst_op(ins1)), "l.and"))) {
    return nullptr;
  } else {
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s)))) {
      return nullptr;
    } else {
      const auto d0 = al_head(d0s);
      const auto d1 = al_head(d1s);
      const auto vname = xa_air_v_dst_name(d0);
      const auto a0s = xa_air_inst_args(ins0);
      const auto sh_op = al_nth(int64_t{1}, a0s);
      if (!(al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) &&
        al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) &&
        al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), int64_t{1}) &&
        al_eq(xa_air_v_op_tag(sh_op), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(sh_op)) &&
        (!al_is_f64(xa_air_v_op_arg1(sh_op))))) {
        return nullptr;
      } else {
        const auto a1s = xa_air_inst_args(ins1);
        const auto x0 = al_nth(int64_t{0}, a1s);
        const auto x1 = al_nth(int64_t{1}, a1s);
        const auto m_op = [&]() -> AlVal {
          if (al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(x0), vname) &&
            al_eq(xa_air_v_op_tag(x1), al_sym("imm-i"))) {
            return x1;
          } else if (al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(x1), vname) &&
            al_eq(xa_air_v_op_tag(x0), al_sym("imm-i"))) {
            return x0;
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(m_op) ||
          (!al_is_int(xa_air_v_op_arg1(m_op))) ||
          al_is_f64(xa_air_v_op_arg1(m_op))) {
          return nullptr;
        } else {
          const auto bm = xa_be_a64_encode_bitmask(xa_air_v_op_arg1(m_op));
          const auto sh = al_mod(xa_air_v_op_arg1(sh_op), int64_t{64});
          if ((!al_is_null(bm)) &&
            (al_nth(int64_t{0}, bm) == int64_t{1}) &&
            (al_nth(int64_t{1}, bm) == int64_t{0}) &&
            (al_fx_add(sh, al_nth(int64_t{2}, bm)) <= int64_t{63})) {
            return al_list(
              xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
              al_nth(int64_t{0}, a0s),
              sh,
              al_fx_add(sh, al_nth(int64_t{2}, bm))
            );
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits).
[[nodiscard]] AlVal xa_be_a64_u64_shr(auto u, auto k) {
  if (k <= int64_t{0}) {
    return u;
  } else if ((u >= int64_t{0}) && (u <= int64_t{1152921504606846975LL})) {
    return al_shr(u, k);
  } else {
    return xa_be_a64_u64_shr(
      al_div((u - al_mod(u, int64_t{2})), int64_t{2}),
      al_fx_sub(k, int64_t{1})
    );
  }
}

/// Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`).
[[nodiscard]] AlVal xa_be_a64_match_and_shr_ubfx(auto ins0, auto ins1, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  const auto d0s = xa_air_inst_dsts(ins0);
  const auto d1s = xa_air_inst_dsts(ins1);
  if (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s)))) {
    return nullptr;
  } else {
    const auto d0 = al_head(d0s);
    const auto d1 = al_head(d1s);
    const auto vname = xa_air_v_dst_name(d0);
    const auto a1s = xa_air_inst_args(ins1);
    const auto s0 = al_nth(int64_t{0}, a1s);
    const auto sh_op = al_nth(int64_t{1}, a1s);
    if (!(al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) &&
      al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) &&
      al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(s0), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(s0), vname) &&
      al_eq(xa_air_v_op_tag(sh_op), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(sh_op)) &&
      (!al_is_f64(xa_air_v_op_arg1(sh_op))))) {
      return nullptr;
    } else {
      const auto sh = al_mod(xa_air_v_op_arg1(sh_op), int64_t{64});
      const auto a0s = xa_air_inst_args(ins0);
      const auto x0 = al_nth(int64_t{0}, a0s);
      const auto x1 = al_nth(int64_t{1}, a0s);
      const auto m1_p = (al_eq(xa_air_v_op_tag(x1), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(x1)) &&
        (!al_is_f64(xa_air_v_op_arg1(x1))));
      const auto m0_p = ((!al_truthy(m1_p)) &&
        al_eq(xa_air_v_op_tag(x0), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(x0)) &&
        (!al_is_f64(xa_air_v_op_arg1(x0))));
      if ((sh == int64_t{0}) || (!(al_truthy(m1_p) || al_truthy(m0_p)))) {
        return nullptr;
      } else {
        const auto src_op = al_if(al_truthy(m1_p), [&]() { return x0; }, [&]() { return x1; });
        const auto raw_m = xa_air_v_op_arg1(al_if(al_truthy(m1_p), [&]() { return x1; }, [&]() { return x0; }));
        const auto u = al_mod(raw_m, al_big_int("18446744073709551616"));
        const auto ms = xa_be_a64_u64_shr(u, sh);
        const auto bm = al_if(al_equal(ms, int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_a64_encode_bitmask(ms); });
        if ((!al_is_null(bm)) &&
          (al_nth(int64_t{0}, bm) == int64_t{1}) &&
          (al_nth(int64_t{1}, bm) == int64_t{0}) &&
          (al_fx_add(sh, al_nth(int64_t{2}, bm)) <= int64_t{63})) {
          return al_list(
            al_sym("ubfm"),
            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
            src_op,
            sh,
            al_fx_add(sh, al_nth(int64_t{2}, bm))
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`.
[[nodiscard]] AlVal xa_be_a64_match_shl_rsh_bfx(auto ins0, auto ins1, auto op1s, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  const auto d0s = xa_air_inst_dsts(ins0);
  const auto d1s = xa_air_inst_dsts(ins1);
  if (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s)))) {
    return nullptr;
  } else {
    const auto d0 = al_head(d0s);
    const auto d1 = al_head(d1s);
    const auto vname = xa_air_v_dst_name(d0);
    const auto a0s = xa_air_inst_args(ins0);
    const auto a1s = xa_air_inst_args(ins1);
    const auto k1_op = al_nth(int64_t{1}, a0s);
    const auto s0 = al_nth(int64_t{0}, a1s);
    const auto k2_op = al_nth(int64_t{1}, a1s);
    if (!(al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) &&
      al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) &&
      al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(s0), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(s0), vname) &&
      al_eq(xa_air_v_op_tag(k1_op), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(k1_op)) &&
      (!al_is_f64(xa_air_v_op_arg1(k1_op))) &&
      al_eq(xa_air_v_op_tag(k2_op), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(k2_op)) &&
      (!al_is_f64(xa_air_v_op_arg1(k2_op))))) {
      return nullptr;
    } else {
      const auto k1 = al_mod(xa_air_v_op_arg1(k1_op), int64_t{64});
      const auto k2 = al_mod(xa_air_v_op_arg1(k2_op), int64_t{64});
      if ((k1 >= int64_t{1}) && (k2 >= k1)) {
        return al_list(
          ((al_eq(op1s, al_sym("l.sar")) || al_equal(op1s, "l.sar")) ? al_sym("sbfm") : al_sym("ubfm")),
          xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
          al_nth(int64_t{0}, a0s),
          al_fx_sub(k2, k1),
          al_fx_sub(int64_t{63}, k1)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction.
[[nodiscard]] AlVal xa_be_a64_emit_fused_bfx(auto m, auto ctx, auto st) {
  const auto op = al_nth(int64_t{0}, m);
  const auto dst_xloc = al_nth(int64_t{1}, m);
  const auto src_op = al_nth(int64_t{2}, m);
  const auto immr = al_nth(int64_t{3}, m);
  const auto imms = al_nth(int64_t{4}, m);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
  const auto rs = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
  const auto st1 = al_if((sg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st); });
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(op, rd, rs, immr, imms), _x_th_1);
  return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
}

/// Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction.
[[nodiscard]] AlVal xa_be_a64_emit_fused_ubfx(auto m, auto ctx, auto st) {
  return xa_be_a64_emit_fused_bfx(al_cons(al_sym("ubfm"), m), ctx, st);
}

/// Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`.
[[nodiscard]] AlVal xa_be_a64_alu_imm_1insn_p(auto op1, auto op) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(op)) &&
    (!al_is_f64(xa_air_v_op_arg1(op))))) {
    return nullptr;
  } else {
    const auto v = xa_air_v_op_arg1(op);
    if (al_equal(op1, "l.add") || al_equal(op1, "l.ptr.add") || al_equal(op1, "l.sub")) {
      return (((v >= int64_t{-4095}) && (v <= int64_t{4095})) ||
        ((v >= int64_t{-16773120}) &&
          (v <= int64_t{16773120}) &&
          (al_mod(al_if((v < int64_t{0}), [&]() { return (int64_t{0} - v); }, [&]() { return v; }), int64_t{4096}) == int64_t{0})));
    } else if (al_equal(op1, "l.and") || al_equal(op1, "l.or") || al_equal(op1, "l.xor")) {
      return (!al_is_null(xa_be_a64_encode_bitmask(v)));
    } else {
      return nullptr;
    }
  }
}

/// Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
/// whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
[[nodiscard]] AlVal xa_be_a64_match_shift_alu(auto ins0, auto ins1, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  const auto op0 = al_str(xa_air_inst_op(ins0));
  if (!(al_equal(op0, "l.shl") || al_equal(op0, "l.shr") || al_equal(op0, "l.sar"))) {
    return nullptr;
  } else {
    const auto op1 = al_str(xa_air_inst_op(ins1));
    const auto mn = xa_be_a64_shifted_alu_op(op1, op0);
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (al_is_null(mn) ||
      (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s))))) {
      return nullptr;
    } else {
      const auto d0 = al_head(d0s);
      const auto d1 = al_head(d1s);
      const auto vname = xa_air_v_dst_name(d0);
      const auto a0s = xa_air_inst_args(ins0);
      const auto sh_op = al_nth(int64_t{1}, a0s);
      if (!(al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) &&
        al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) &&
        al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), int64_t{1}) &&
        al_eq(xa_air_v_op_tag(sh_op), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(sh_op)) &&
        (!al_is_f64(xa_air_v_op_arg1(sh_op))))) {
        return nullptr;
      } else {
        const auto a1s = xa_air_inst_args(ins1);
        const auto x0 = al_nth(int64_t{0}, a1s);
        const auto x1 = al_nth(int64_t{1}, a1s);
        const auto rhs_match = (al_eq(xa_air_v_op_tag(x1), al_sym("var")) && al_equal(xa_air_v_op_arg1(x1), vname));
        const auto lhs_match = ((!al_truthy(rhs_match)) &&
          (!(al_equal(op1, "l.sub"))) &&
          al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(x0), vname));
        if (!(al_truthy(rhs_match) || al_truthy(lhs_match))) {
          return nullptr;
        } else {
          const auto other_op = al_if(al_truthy(rhs_match), [&]() { return x0; }, [&]() { return x1; });
          const auto src_op = al_nth(int64_t{0}, a0s);
          const auto og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr);
          const auto sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
          if (((og < int64_t{0}) && (sg < int64_t{0})) ||
            al_truthy(xa_be_a64_alu_imm_1insn_p(op1, other_op))) {
            return nullptr;
          } else {
            return al_list(
              mn,
              xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
              other_op,
              og,
              src_op,
              sg,
              al_mod(xa_air_v_op_arg1(sh_op), int64_t{64})
            );
          }
        }
      }
    }
  }
}

/// Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction.
[[nodiscard]] AlVal xa_be_a64_emit_fused_shift_alu(auto m, auto ctx, auto st) {
  const auto mn = al_nth(int64_t{0}, m);
  const auto dst_xloc = al_nth(int64_t{1}, m);
  const auto other_op = al_nth(int64_t{2}, m);
  const auto og = al_nth(int64_t{3}, m);
  const auto src_op = al_nth(int64_t{4}, m);
  const auto sg = al_nth(int64_t{5}, m);
  const auto cnt = al_nth(int64_t{6}, m);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto rn = al_if((og >= int64_t{0}), [&]() { return og; }, [&]() { return int64_t{16}; });
  const auto rm = al_if((sg >= int64_t{0}), [&]() { return sg; }, [&]() { return int64_t{16}; });
  const auto st1 = [&]() -> AlVal {
    if (og < int64_t{0}) {
      return xa_be_a64_load_op_gpr(other_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    } else if (sg < int64_t{0}) {
      return xa_be_a64_load_op_gpr(src_op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    } else {
      return st;
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(mn, rd, rn, rm, cnt), _x_th_1);
  return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
}

/// Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`.
[[nodiscard]] AlVal xa_be_a64_match_mul_addsub(auto ins0, auto ins1, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  if (!(al_equal(xa_be_a64_op_str(xa_air_inst_op(ins0)), "l.mul"))) {
    return nullptr;
  } else {
    const auto op1 = xa_be_a64_op_str(xa_air_inst_op(ins1));
    const auto is_add = al_equal(op1, "l.add");
    const auto is_sub = ((!al_truthy(is_add)) && al_equal(op1, "l.sub"));
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (!((al_truthy(is_add) || al_truthy(is_sub)) &&
      al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(d1s) &&
      al_is_null(al_tail(d1s)))) {
      return nullptr;
    } else {
      const auto d0 = al_head(d0s);
      const auto d1 = al_head(d1s);
      const auto pname = xa_air_v_dst_name(d0);
      if (!(al_equal(xa_be_a64_op_str(xa_air_v_dst_type(d0)), "i64") &&
        al_equal(xa_be_a64_op_str(xa_air_v_dst_type(d1)), "i64") &&
        al_equal(xa_be_a64_use_cnt_get(use_cnt_m, pname), int64_t{1}))) {
        return nullptr;
      } else {
        const auto a1s = xa_air_inst_args(ins1);
        const auto x0 = al_nth(int64_t{0}, a1s);
        const auto x1 = al_nth(int64_t{1}, a1s);
        const auto rhs_match = (al_eq(xa_air_v_op_tag(x1), al_sym("var")) && al_equal(xa_air_v_op_arg1(x1), pname));
        const auto lhs_match = al_and(
          is_add,
          [&]() -> AlVal {
            return ((!al_truthy(rhs_match)) &&
              al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(x0), pname));
          }
        );
        if (!(al_truthy(rhs_match) || al_truthy(lhs_match))) {
          return nullptr;
        } else {
          const auto a0s = xa_air_inst_args(ins0);
          const auto op_a = al_nth(int64_t{0}, a0s);
          const auto op_b = al_nth(int64_t{1}, a0s);
          const auto op_c = al_if(al_truthy(rhs_match), [&]() { return x0; }, [&]() { return x1; });
          const auto ag = xa_be_a64_op_gpr_reg(op_a, loc_map, vmap, fr);
          const auto bg = xa_be_a64_op_gpr_reg(op_b, loc_map, vmap, fr);
          const auto cg = xa_be_a64_op_gpr_reg(op_c, loc_map, vmap, fr);
          const auto ng = al_fx_add(((ag >= int64_t{0}) ? int64_t{1} : int64_t{0}), al_fx_add(((bg >= int64_t{0}) ? int64_t{1} : int64_t{0}), ((cg >= int64_t{0}) ? int64_t{1} : int64_t{0})));
          if (ng < int64_t{2}) {
            return nullptr;
          } else {
            return al_list(
              (al_truthy(is_add) ? al_sym("madd") : al_sym("msub")),
              xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
              op_a,
              ag,
              op_b,
              bg,
              op_c,
              cg
            );
          }
        }
      }
    }
  }
}

/// Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`.
[[nodiscard]] AlVal xa_be_a64_emit_fused_mul_addsub(auto m, auto ctx, auto st) {
  const auto mop = al_nth(int64_t{0}, m);
  const auto dst_xloc = al_nth(int64_t{1}, m);
  const auto op_a = al_nth(int64_t{2}, m);
  const auto ag = al_nth(int64_t{3}, m);
  const auto op_b = al_nth(int64_t{4}, m);
  const auto bg = al_nth(int64_t{5}, m);
  const auto op_c = al_nth(int64_t{6}, m);
  const auto cg = al_nth(int64_t{7}, m);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto kb = al_if(((ag >= int64_t{0}) && (cg >= int64_t{0}) && al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i"))), [&]() { return xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_b)); }, [&]() { return int64_t{-1}; });
  const auto ka = [&]() -> AlVal {
    if ((kb < int64_t{0}) &&
      (bg >= int64_t{0}) &&
      (cg >= int64_t{0}) &&
      al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i"))) {
      return xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_a));
    } else {
      return int64_t{-1};
    }
  }();
  if (kb > int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(
        (al_eq(mop, al_sym("madd")) ? al_sym("add-r-lsl") : al_sym("sub-r-lsl")),
        rd,
        cg,
        ag,
        kb
      ),
      _x_th_1
    );
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  } else if (ka > int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(
        (al_eq(mop, al_sym("madd")) ? al_sym("add-r-lsl") : al_sym("sub-r-lsl")),
        rd,
        cg,
        bg,
        ka
      ),
      _x_th_1
    );
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  } else {
    const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
    const auto rb = al_if((bg >= int64_t{0}), [&]() { return bg; }, [&]() { return int64_t{16}; });
    const auto rc = al_if((cg >= int64_t{0}), [&]() { return cg; }, [&]() { return int64_t{16}; });
    const auto st1 = [&]() -> AlVal {
      if (ag < int64_t{0}) {
        return xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
      } else if (bg < int64_t{0}) {
        return xa_be_a64_load_op_gpr(op_b, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
      } else if (cg < int64_t{0}) {
        return xa_be_a64_load_op_gpr(op_c, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
      } else {
        return st;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(mop, rd, ra, rb, rc), _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  }
}

/// Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
/// (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
// local
[[nodiscard]] AlVal xa_be_a64_lower_blk_insts_op(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st0, auto ins, auto op0, auto c0) {
  const auto st = xa_be_a64_ev_mark(ctx, i, xa_dws_x64_ckpt_at(insts, i, st0));
  const auto rot = al_if(((c0 == int64_t{108}) && (al_len(op0) > int64_t{2}) && (al_at_c<2>(op0) == int64_t{115})), [&]() { return xa_be_a64_try_rotate(insts, i, n, air_fn, ctx, st); }, [&]() { return nullptr; });
  if (al_is_null(rot)) {
    return xa_be_a64_lower_blk_insts_fuse(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0);
  } else {
    return xa_be_a64_lower_blk_insts(insts, al_fx_add(i, int64_t{3}), n, bstart, air_fn, ctx, rot);
  }
}

/// Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes.
// local
[[nodiscard]] AlVal xa_be_a64_lower_blk_insts_fuse(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st, auto ins, auto op0, auto c0) {
  if (i >= n) {
    return st;
  } else if (al_fx_add(i, int64_t{1}) < n) {
    const auto ins1 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}));
    const auto op1 = xa_be_a64_op_str(xa_air_inst_op(ins1));
    const auto c01 = al_if((al_len(op1) > int64_t{0}), [&]() { return al_at_c<0>(op1); }, [&]() { return int64_t{0}; });
    if ((c0 == int64_t{108}) && (c01 == int64_t{108})) {
      const auto c20 = al_if((al_len(op0) > int64_t{2}), [&]() { return al_at_c<2>(op0); }, [&]() { return int64_t{0}; });
      const auto c21 = al_if((al_len(op1) > int64_t{2}), [&]() { return al_at_c<2>(op1); }, [&]() { return int64_t{0}; });
      const auto use_cnt_m = al_at_c<8>(ctx);
      const auto loc_map = al_at_c<2>(ctx);
      const auto vmap = al_at_c<3>(ctx);
      const auto fr = al_at_c<4>(ctx);
      if ((((c21 == int64_t{122}) && al_equal(op1, "l.zext")) ||
          ((c21 == int64_t{115}) && al_equal(op1, "l.sext"))) &&
        (c20 == int64_t{108}) &&
        (al_equal(op0, "l.load") ||
          al_equal(op0, "l.load.imm") ||
          al_equal(op0, "l.load.vol") ||
          al_equal(op0, "l.load.acq") ||
          al_equal(op0, "l.load.sc") ||
          al_equal(op0, "l.loadx")) &&
        (!(al_is_null(xa_be_a64_fusible_load_ext_kind(ins, ins1, use_cnt_m))))) {
        const auto zext_p = al_equal(op1, "l.zext");
        const auto zd0 = al_head(xa_air_inst_dsts(ins1));
        const auto zd0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(zd0), loc_map, vmap, fr);
        const auto dty0 = xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)));
        const auto st1 = [&]() -> AlVal {
          if (al_equal(op0, "l.loadx")) {
            return xa_be_a64_emit_loadx_ex(
              zd0_xloc,
              xa_air_inst_args(ins),
              dty0,
              zext_p,
              loc_map,
              vmap,
              fr,
              al_at_c<1>(ctx),
              st
            );
          } else {
            return xa_be_a64_emit_load_ex(
              zd0_xloc,
              xa_air_inst_args(ins),
              dty0,
              (al_equal(op0, "l.load.acq") || al_equal(op0, "l.load.sc")),
              zext_p,
              loc_map,
              vmap,
              fr,
              al_at_c<1>(ctx),
              st
            );
          }
        }();
        return xa_be_a64_lower_blk_insts(insts, al_fx_add(i, int64_t{2}), n, bstart, air_fn, ctx, st1);
      } else if ((c21 == int64_t{115}) && al_equal(op1, "l.select")) {
        const auto cs_m = xa_be_a64_match_cmp_select(ins, ins1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(cs_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_cmp_select(cs_m, ins, air_fn, ctx, st)
          );
        } else {
          const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
          const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
          return xa_be_a64_lower_blk_insts_op(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bstart,
            air_fn,
            ctx,
            st1,
            ins1,
            op1,
            c01
          );
        }
      } else if ((c20 == int64_t{97}) &&
        (c21 == int64_t{115}) &&
        al_equal(op0, "l.and") &&
        al_equal(op1, "l.shr")) {
        const auto bf_m = xa_be_a64_match_and_shr_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(bf_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_bfx(bf_m, ctx, st)
          );
        } else {
          const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
          const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
          return xa_be_a64_lower_blk_insts_op(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bstart,
            air_fn,
            ctx,
            st1,
            ins1,
            op1,
            c01
          );
        }
      } else if ((c20 == int64_t{115}) &&
        (c21 == int64_t{115}) &&
        al_equal(op0, "l.shl") &&
        (al_equal(op1, "l.sar") || al_equal(op1, "l.shr"))) {
        const auto bf_m = xa_be_a64_match_shl_rsh_bfx(ins, ins1, op1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(bf_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_bfx(bf_m, ctx, st)
          );
        } else {
          const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
          const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
          return xa_be_a64_lower_blk_insts_op(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bstart,
            air_fn,
            ctx,
            st1,
            ins1,
            op1,
            c01
          );
        }
      } else if ((c20 == int64_t{115}) &&
        (c21 == int64_t{97}) &&
        (al_equal(op0, "l.shr") || al_equal(op0, "l.sar")) &&
        al_equal(op1, "l.and")) {
        const auto ub_m = xa_be_a64_match_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(ub_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_ubfx(ub_m, ctx, st)
          );
        } else {
          const auto sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr);
          if (!al_is_null(sa_m)) {
            return xa_be_a64_lower_blk_insts(
              insts,
              al_fx_add(i, int64_t{2}),
              n,
              bstart,
              air_fn,
              ctx,
              xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st)
            );
          } else {
            const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
            const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
            return xa_be_a64_lower_blk_insts_op(
              insts,
              al_fx_add(i, int64_t{1}),
              n,
              bstart,
              air_fn,
              ctx,
              st1,
              ins1,
              op1,
              c01
            );
          }
        }
      } else if ((c20 == int64_t{115}) &&
        (al_equal(op0, "l.shl") || al_equal(op0, "l.shr") || al_equal(op0, "l.sar")) &&
        (al_equal(op1, "l.add") ||
          al_equal(op1, "l.ptr.add") ||
          al_equal(op1, "l.sub") ||
          al_equal(op1, "l.and") ||
          al_equal(op1, "l.or") ||
          al_equal(op1, "l.xor"))) {
        const auto sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(sa_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st)
          );
        } else {
          const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
          const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
          return xa_be_a64_lower_blk_insts_op(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bstart,
            air_fn,
            ctx,
            st1,
            ins1,
            op1,
            c01
          );
        }
      } else if ((c20 == int64_t{109}) &&
        al_equal(op0, "l.mul") &&
        (al_equal(op1, "l.add") || al_equal(op1, "l.sub"))) {
        const auto ma_m = xa_be_a64_match_mul_addsub(ins, ins1, use_cnt_m, loc_map, vmap, fr);
        if (!al_is_null(ma_m)) {
          return xa_be_a64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            xa_be_a64_emit_fused_mul_addsub(ma_m, ctx, st)
          );
        } else {
          const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
          const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
          return xa_be_a64_lower_blk_insts_op(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bstart,
            air_fn,
            ctx,
            st1,
            ins1,
            op1,
            c01
          );
        }
      } else {
        const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
        const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
        return xa_be_a64_lower_blk_insts_op(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bstart,
          air_fn,
          ctx,
          st1,
          ins1,
          op1,
          c01
        );
      }
    } else {
      const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
      const auto st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
      return xa_be_a64_lower_blk_insts_op(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bstart,
        air_fn,
        ctx,
        st1,
        ins1,
        op1,
        c01
      );
    }
  } else {
    const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    return xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
  }
}

/// Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings.
[[nodiscard]] AlVal xa_be_a64_lower_blk_insts(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_be_a64_op_str(xa_air_inst_op(ins));
    const auto c0 = al_if((al_len(op0) > int64_t{0}), [&]() { return al_at_c<0>(op0); }, [&]() { return int64_t{0}; });
    return xa_be_a64_lower_blk_insts_op(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0);
  }
}

/// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
/// one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
/// state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
[[nodiscard]] AlVal xa_be_a64_try_rotate(auto insts, auto i, auto n, auto air_fn, auto ctx, auto st) {
  const auto m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn));
  if (al_is_null(m) ||
    (!(al_equal(xa_be_a64_use_cnt_get(al_at_c<8>(ctx), al_nth(int64_t{3}, m)), int64_t{1}))) ||
    (!(al_equal(xa_be_a64_use_cnt_get(al_at_c<8>(ctx), al_nth(int64_t{4}, m)), int64_t{1})))) {
    return nullptr;
  } else {
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto fr = al_at_c<4>(ctx);
    const auto d_xloc = xa_be_a64_vreg_loc(al_nth(int64_t{2}, m), loc_map, vmap, fr);
    const auto dg = xa_be_a64_op_gpr_id(d_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto xg = xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(al_head(m), loc_map, vmap, fr));
    const auto rn = al_if((xg >= int64_t{0}), [&]() { return xg; }, [&]() { return rd; });
    const auto st1 = [&]() -> AlVal {
      if (xg >= int64_t{0}) {
        return st;
      } else {
        return xa_be_a64_load_op_gpr(
          al_list(al_sym("var"), al_head(m)),
          rd,
          loc_map,
          vmap,
          fr,
          nullptr,
          al_at_c<1>(ctx),
          st
        );
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ror-i64"), rd, rn, al_fx_sub(int64_t{64}, al_nth(int64_t{1}, m))),
      _x_th_1
    );
    return xa_be_a64_store_gpr(d_xloc, rd, _x_th_2);
  }
}

/// Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
/// Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
// local
[[nodiscard]] AlVal xa_be_a64_match_br_fusion(auto insts, auto ni, auto term, auto use_cnt_m, auto air_fn, auto ctx, auto from_bjoin_p) {
  const auto targs = xa_air_term_args(term);
  if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
    return nullptr;
  } else {
    const auto cname = xa_air_v_op_arg1(al_head(targs));
    const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
    const auto lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
    const auto ldsts = xa_air_inst_dsts(last_ins);
    if (al_truthy(xa_be_a64_cmp_op_p(lop)) || al_equal(lop, "l.fcmp")) {
      if (!(al_is_pair(ldsts) &&
        al_is_null(al_tail(ldsts)) &&
        al_equal(xa_air_v_dst_name(al_head(ldsts)), cname) &&
        al_truthy(xa_be_a64_br_cond_only_in_term_p(
          cname,
          targs,
          use_cnt_m,
          air_fn,
          al_at_c<7>(ctx),
          from_bjoin_p
        )))) {
        return nullptr;
      } else if ((ni < int64_t{2}) || al_equal(lop, "l.fcmp")) {
        return al_sym("fuse");
      } else {
        const auto prev_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
        const auto pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
        if (al_equal(pop, "l.and") && (al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) {
          const auto tbz_m = xa_be_a64_match_tbz_br_ex(
            insts,
            ni,
            term,
            use_cnt_m,
            air_fn,
            al_at_c<7>(ctx),
            from_bjoin_p
          );
          if (!al_is_null(tbz_m)) {
            return al_cons(al_sym("tbz"), tbz_m);
          } else {
            const auto tst_m = xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p);
            if (!al_is_null(tst_m)) {
              return al_cons(al_sym("tst"), tst_m);
            } else {
              return al_sym("fuse");
            }
          }
        } else if (al_equal(pop, "l.shl") || al_equal(pop, "l.shr") || al_equal(pop, "l.sar")) {
          const auto shc_m = xa_be_a64_match_shift_cmp_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p);
          if (!al_is_null(shc_m)) {
            return al_cons(al_sym("shc"), shc_m);
          } else {
            return al_sym("fuse");
          }
        } else {
          return al_sym("fuse");
        }
      }
    } else if (al_equal(lop, "l.add.ovf") ||
      al_equal(lop, "l.sub.ovf") ||
      al_equal(lop, "l.mul.ovf") ||
      al_equal(lop, "l.add.c") ||
      al_equal(lop, "l.sub.c")) {
      if (al_is_pair(ldsts) &&
        al_is_pair(al_tail(ldsts)) &&
        al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname) &&
        al_truthy(xa_be_a64_br_cond_only_in_term_p(
          cname,
          targs,
          use_cnt_m,
          air_fn,
          al_at_c<7>(ctx),
          from_bjoin_p
        ))) {
        return al_sym("fuse");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion.
[[nodiscard]] AlVal xa_be_a64_lower_blks_loop(auto ord, auto air_fn, auto ctx, auto st) {
  if (al_is_null(ord)) {
    return st;
  } else {
    const auto bid = al_head(ord);
    const auto next_bid = al_if(al_is_pair(al_tail(ord)), [&]() { return al_head(al_tail(ord)); }, [&]() { return nullptr; });
    const auto blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid);
    const auto blbl = xa_be_a64_block_label(al_at_c<6>(ctx), bid);
    const auto ivinfo = xa_air_ra_res_ivinfo(al_at_c<5>(ctx));
    const auto bsh = al_get(xa_air_ra_ivinfo_blk_spans(ivinfo), bid);
    const auto bstart = al_if(al_is_null(bsh), [&]() { return int64_t{0}; }, [&]() { return al_head(bsh); });
    const auto st0 = xa_be_a64_emit(
      al_list(al_sym("lbl"), blbl),
      xa_be_a64_ev_mark(ctx, al_fx_sub(int64_t{-1}, bid), st)
    );
    const auto jmap = al_if((al_len(ctx) > int64_t{11}), [&]() { return al_at_c<11>(ctx); }, [&]() { return nullptr; });
    const auto jlbl = al_if(al_is_null(jmap), [&]() { return nullptr; }, [&]() { return al_get(jmap, bid); });
    const auto st0a = al_if(al_is_null(jlbl), [&]() { return st0; }, [&]() { return xa_be_a64_emit(al_list(al_sym("lbl"), jlbl), st0); });
    const auto battrs = xa_air_blk_attrs(blk);
    const auto lh_tick_p = al_and(
      xa_cmod_sandbox_p(al_nth(int64_t{2}, st0a)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(battrs),
          [&]() -> AlVal {
            return al_and(
              xa_air_v_has_attr_p(battrs, "loop-header"),
              [&]() -> AlVal {
                return (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "noguard"))));
              }
            );
          }
        );
      }
    );
    const auto st0b = al_if(al_truthy(lh_tick_p), [&]() { return xa_be_a64_emit_sb_fuel(st0a); }, [&]() { return st0a; });
    const auto handler_p = al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "handler");
      }
    );
    const auto st1 = al_if(al_truthy(handler_p), [&]() { return xa_be_a64_emit_handler_entry(blk, ctx, st0b); }, [&]() { return st0b; });
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto orig_term = xa_air_blk_term(blk);
    const auto bjoin_m = al_at_c<9>(ctx);
    const auto term = al_if(al_is_null(bjoin_m), [&]() { return orig_term; }, [&]() { return xa_be_a64_norm_term_bjoin(orig_term, bjoin_m); });
    const auto from_bjoin_p = (!(al_eq(term, orig_term)));
    const auto bfus = [&]() -> AlVal {
      if ((ni > int64_t{0}) &&
        (!al_is_null(term)) &&
        al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br")) {
        return xa_be_a64_match_br_fusion(insts, ni, term, al_at_c<8>(ctx), air_fn, ctx, from_bjoin_p);
      } else {
        return nullptr;
      }
    }();
    const auto emit_n = [&]() -> AlVal {
      if (al_is_pair(bfus)) {
        return al_fx_sub(ni, int64_t{2});
      } else if (al_eq(bfus, al_sym("fuse"))) {
        return al_fx_sub(ni, int64_t{1});
      } else {
        return ni;
      }
    }();
    const auto st2 = xa_be_a64_ev_mark(
      ctx,
      ni,
      xa_dws_a64_ckpt_end(
        insts,
        emit_n,
        term,
        xa_be_a64_lower_blk_insts(insts, int64_t{0}, emit_n, bstart, air_fn, ctx, st1)
      )
    );
    const auto st3 = [&]() -> AlVal {
      if (al_is_pair(bfus)) {
        const auto fk = al_head(bfus);
        const auto fm = al_tail(bfus);
        if (al_eq(fk, al_sym("tbz"))) {
          return xa_be_a64_lower_tbz_br(
            al_nth(int64_t{0}, fm),
            al_nth(int64_t{1}, fm),
            al_nth(int64_t{2}, fm),
            bid,
            term,
            next_bid,
            air_fn,
            ctx,
            st2
          );
        } else if (al_eq(fk, al_sym("tst"))) {
          return xa_be_a64_lower_tst_br(fm, bid, term, next_bid, air_fn, ctx, st2);
        } else {
          return xa_be_a64_lower_shift_cmp_br(fm, bid, term, next_bid, air_fn, ctx, st2);
        }
      } else if (al_eq(bfus, al_sym("fuse"))) {
        return xa_be_a64_lower_fused_br(
          bid,
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})),
          term,
          next_bid,
          air_fn,
          ctx,
          st2
        );
      } else {
        return xa_be_a64_lower_term(bid, term, next_bid, air_fn, ctx, st2);
      }
    }();
    return xa_be_a64_lower_blks_loop(al_tail(ord), air_fn, ctx, st3);
  }
}

/// `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
/// dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
/// `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
[[nodiscard]] AlVal xa_be_a64_ev_mark(auto ctx, auto k, auto st) {
  if ((al_len(ctx) > int64_t{15}) && (!al_is_null(al_at_c<15>(ctx)))) {
    const auto m = al_list(al_sym("air-mark"), k);
    return al_cons(al_cons(m, al_head(st)), al_cons(al_cons(m, al_head(al_tail(st))), al_tail(al_tail(st))));
  } else {
    return st;
  }
}

/// Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short.
[[nodiscard]] AlVal xa_be_a64_partition_cold_order_ex(auto ord, auto blks, auto bjoin_m, auto hot_acc, auto cold_acc) {
  if (al_is_null(ord)) {
    return xa_append_fast(al_reverse(hot_acc), al_reverse(cold_acc));
  } else {
    const auto bid = al_head(ord);
    const auto blk = xa_air_v_blk_at(blks, bid);
    const auto top = xa_air_inst_op(xa_air_blk_term(blk));
    const auto cold_p = al_and(
      (!(bid == int64_t{0})),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_is_pair(xa_air_blk_attrs(blk)),
            [&]() -> AlVal {
              return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
            }
          ),
          [&]() -> AlVal {
            return (al_eq(top, al_sym("trap")) ||
              al_equal(top, "trap") ||
              al_eq(top, al_sym("unreachable")) ||
              al_equal(top, "unreachable") ||
              ((!al_is_null(bjoin_m)) && al_has(bjoin_m, xa_air_blk_name(blk))));
          }
        );
      }
    );
    if (al_truthy(cold_p)) {
      return xa_be_a64_partition_cold_order_ex(
        al_tail(ord),
        blks,
        bjoin_m,
        hot_acc,
        al_cons(bid, cold_acc)
      );
    } else {
      return xa_be_a64_partition_cold_order_ex(
        al_tail(ord),
        blks,
        bjoin_m,
        al_cons(bid, hot_acc),
        cold_acc
      );
    }
  }
}

/// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
[[nodiscard]] AlVal xa_be_a64_partition_cold_order(auto ord, auto blks, auto hot_acc, auto cold_acc) {
  return xa_be_a64_partition_cold_order_ex(ord, blks, nullptr, hot_acc, cold_acc);
}

/// Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions.
[[nodiscard]] AlVal xa_be_a64_reserve_blk_lbls(auto n, auto cmod) {
  const auto rest = al_tail(cmod);
  const auto ids = al_tail(rest);
  const auto base = al_head(ids);
  return al_cons(base, al_cons(al_head(cmod), al_cons(al_head(rest), al_cons(al_fx_add(base, n), al_tail(ids)))));
}

/// Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures.
[[nodiscard]] AlVal xa_be_a64_block_label(auto labels, auto bid) {
  if (al_is_int(labels)) {
    if (al_is_null(bid)) {
      return nullptr;
    } else {
      return al_fx_add(labels, bid);
    }
  } else {
    return al_get(labels, bid);
  }
}

/// Pre-allocate a unique local label for every block id in the function.
[[nodiscard]] AlVal xa_be_a64_alloc_blk_lbls(auto i, auto n, auto lbl_map, auto cmod) {
  if (i >= n) {
    return al_cons(lbl_map, cmod);
  } else {
    const auto lp = xa_cmod_label(".Lb_", cmod);
    return xa_be_a64_alloc_blk_lbls(
      al_fx_add(i, int64_t{1}),
      n,
      al_put(lbl_map, i, al_head(lp)),
      al_tail(lp)
    );
  }
}

/// Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts).
[[nodiscard]] AlVal xa_be_a64_chk_fx_p(auto x) {
  return al_and(
    al_is_int(x),
    [&]() -> AlVal {
      return al_and((!al_is_f64(x)), [&]() -> AlVal { return xa_be_a64_fixnum_fits(x); });
    }
  );
}

/// Validate that an IR register operand is an integer in 0..31.
[[nodiscard]] AlVal xa_be_a64_chk_reg31_p(auto r) {
  return al_and(
    xa_be_a64_chk_fx_p(r),
    [&]() -> AlVal {
      return ((r >= int64_t{0}) && (r <= int64_t{31}));
    }
  );
}

/// Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`).
[[nodiscard]] AlVal xa_be_a64_chk_gpr30_p(auto r) {
  return al_and(
    xa_be_a64_chk_fx_p(r),
    [&]() -> AlVal {
      return ((r >= int64_t{0}) && (r <= int64_t{30}));
    }
  );
}

/// Validate that a condition code string is a legal ARMv8 condition mnemonic.
[[nodiscard]] AlVal xa_be_a64_chk_cc_p(auto cc) {
  return (al_is_str(cc) &&
    (al_equal(cc, "eq") ||
      al_equal(cc, "e") ||
      al_equal(cc, "ne") ||
      al_equal(cc, "cs") ||
      al_equal(cc, "hs") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "cc") ||
      al_equal(cc, "lo") ||
      al_equal(cc, "b") ||
      al_equal(cc, "mi") ||
      al_equal(cc, "s") ||
      al_equal(cc, "pl") ||
      al_equal(cc, "ns") ||
      al_equal(cc, "vs") ||
      al_equal(cc, "o") ||
      al_equal(cc, "vc") ||
      al_equal(cc, "no") ||
      al_equal(cc, "hi") ||
      al_equal(cc, "a") ||
      al_equal(cc, "ls") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "lt") ||
      al_equal(cc, "l") ||
      al_equal(cc, "gt") ||
      al_equal(cc, "g") ||
      al_equal(cc, "le") ||
      al_equal(cc, "al")));
}

/// Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
/// scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
[[nodiscard]] AlVal xa_be_a64_chk_one_inst(auto ins, auto idx, auto errs) {
  if (!al_is_pair(ins)) {
    return al_cons(al_cat("non-pair A64 IR instruction at #", al_str(idx)), errs);
  } else {
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      if (al_is_null(al_nth(int64_t{1}, ins))) {
        return al_cons(al_cat("missing label name at #", al_str(idx)), errs);
      } else {
        return errs;
      }
    } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
        (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{65535}) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{3})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid movw operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid 2-reg operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
        (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
        (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{3}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid stlxr operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid 3-reg operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
        (al_nth(int64_t{4}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{4}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid shifted 3-reg operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid shifted cmp/tst operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{4}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid 4-reg operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{4095})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid imm12 operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
        (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{4095})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid cmp-i operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
        (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{31}) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{15}) &&
        al_truthy(xa_be_a64_chk_cc_p(al_nth(int64_t{4}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid ccmp-i operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ror-i32"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{31})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid ror-i32 operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ror-i64"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid ror-i64 operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{63}) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
        (al_nth(int64_t{4}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{4}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid bitfield operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
        (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{63}) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid tst-bm operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("fcsel-d"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
        al_truthy(xa_be_a64_chk_cc_p(al_nth(int64_t{4}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid csel operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("cset"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_cc_p(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid cset operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{-256}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{255})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid unscaled mem simm9 operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      const auto sc = [&]() -> AlVal {
        if (al_eq(op, al_sym("ldr-x")) ||
          al_eq(op, al_sym("str-x")) ||
          al_eq(op, al_sym("ldr-d")) ||
          al_eq(op, al_sym("str-d"))) {
          return int64_t{8};
        } else if (al_eq(op, al_sym("ldr-w")) ||
          al_eq(op, al_sym("str-w")) ||
          al_eq(op, al_sym("ldrsw-x")) ||
          al_eq(op, al_sym("ldr-s")) ||
          al_eq(op, al_sym("str-s"))) {
          return int64_t{4};
        } else if (al_eq(op, al_sym("ldr-h")) || al_eq(op, al_sym("str-h")) || al_eq(op, al_sym("ldrsh-x"))) {
          return int64_t{2};
        } else if (al_eq(op, al_sym("ldr-q")) || al_eq(op, al_sym("str-q"))) {
          return int64_t{16};
        } else {
          return int64_t{1};
        }
      }();
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{3}, ins) <= al_fx_mul(int64_t{4095}, sc)) &&
        (al_mod(al_nth(int64_t{3}, ins), sc) == int64_t{0})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid scaled mem operand at #", al_str(idx)), errs);
      }
    } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rq"))) {
      if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
        al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
        al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
        ((al_nth(int64_t{4}, ins) == int64_t{0}) || (al_nth(int64_t{4}, ins) == int64_t{1}))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid reg-offset mem operand at #", al_str(idx)), errs);
      }
    } else {
      return xa_be_a64_chk_one_inst_g2(ins, idx, errs, op);
    }
  }
}

/// Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_chk_one_inst_g2(auto ins, auto idx, auto errs, auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
      (al_nth(int64_t{4}, ins) >= int64_t{-64}) &&
      (al_nth(int64_t{4}, ins) <= int64_t{63})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid stp pair operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      (!(al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
      (al_nth(int64_t{4}, ins) >= int64_t{-64}) &&
      (al_nth(int64_t{4}, ins) <= int64_t{63})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid ldp pair operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
    if (al_is_null(al_nth(int64_t{1}, ins))) {
      return al_cons(al_cat("missing branch target at #", al_str(idx)), errs);
    } else {
      return errs;
    }
  } else if (al_equal(xar_case_k, al_sym("bcond"))) {
    if (al_truthy(xa_be_a64_chk_cc_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_null(al_nth(int64_t{2}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid bcond operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
    if (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_null(al_nth(int64_t{2}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid cbz/cbnz operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    if (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{63}) &&
      (!(al_is_null(al_nth(int64_t{3}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid tbz/tbnz operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_null(al_nth(int64_t{2}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid adr-lbl operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    if (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_null(al_nth(int64_t{2}, ins)))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins))) &&
      (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{3}, ins) <= int64_t{7})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid adr-lbl-add operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    if (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_null(al_nth(int64_t{2}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid adr-ldr-x operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_gpr30_p(al_nth(int64_t{2}, ins))) &&
      (!(al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)))) &&
      (!(al_is_null(al_nth(int64_t{3}, ins))))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid adr-str-x operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid single-reg operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("msr-sysreg"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{32767})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid sysreg operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex"))) {
    return errs;
  } else if (al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("brk"))) {
    if (al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{1}, ins))) &&
      (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{65535})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid svc/brk imm at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    if (al_truthy(xa_be_a64_chk_v_arr_p(op, al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{4}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON 3-reg operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid signed-dot 3-reg operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON 2-reg operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    if (al_truthy(xa_be_a64_chk_v_arr_p(op, al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON arrangement/register operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra"))) {
    if (al_truthy(xa_be_a64_chk_v_arr_p(op, al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins))) &&
      (al_nth(int64_t{4}, ins) >= int64_t{1}) &&
      (al_nth(int64_t{4}, ins) <= xa_be_a64_v_arr_ebits(al_nth(int64_t{1}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON shift operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    if (al_truthy(xa_be_a64_chk_v_arr_p(op, al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_a64_chk_v_lane_p(
        xa_be_a64_v_arr_ebits(al_nth(int64_t{1}, ins)),
        al_nth(int64_t{4}, ins)
      ))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON dup-element operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_chk_v_lane_p(
        [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_equal(xar_case_k_2, al_sym("v-umov-b")) || al_equal(xar_case_k_2, al_sym("v-smov-b"))) {
            return int64_t{8};
          } else if (al_equal(xar_case_k_2, al_sym("v-umov-h")) || al_equal(xar_case_k_2, al_sym("v-smov-h"))) {
            return int64_t{16};
          } else if (al_equal(xar_case_k_2, al_sym("v-dup-s")) || al_equal(xar_case_k_2, al_sym("v-umov-s")) || al_equal(xar_case_k_2, al_sym("v-smov-s"))) {
            return int64_t{32};
          } else {
            return int64_t{64};
          }
        }(),
        al_nth(int64_t{3}, ins)
      ))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON lane-move operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("v-movi0"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins)))) {
      return errs;
    } else {
      return al_cons(al_cat("invalid NEON movi operand at #", al_str(idx)), errs);
    }
  } else if (al_equal(xar_case_k, al_sym("fmov-di"))) {
    if (al_truthy(xa_be_a64_chk_reg31_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_chk_fx_p(al_nth(int64_t{2}, ins))) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{255})) {
      return errs;
    } else {
      return al_cons(al_cat("invalid fmov immediate operand at #", al_str(idx)), errs);
    }
  } else {
    return al_cons(al_cat("unknown A64 mnemonic at #", al_str(idx), ": ", al_str(op)), errs);
  }
}

/// Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
/// xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
[[nodiscard]] AlVal xa_be_a64_chk_v_arr_p(auto op, auto arr) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-fmls"))) {
    return (al_eq(arr, al_sym("s4")) || al_eq(arr, al_sym("d2")));
  } else if (al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt"))) {
    return (al_eq(arr, al_sym("s2")) || al_eq(arr, al_sym("s4")) || al_eq(arr, al_sym("d2")));
  } else if (al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax"))) {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s2")) ||
      al_eq(arr, al_sym("s4")));
  } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv"))) {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s4")));
  } else if (al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    return (al_eq(arr, al_sym("b8")) || al_eq(arr, al_sym("b16")));
  } else {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s2")) ||
      al_eq(arr, al_sym("s4")) ||
      al_eq(arr, al_sym("d2")));
  }
}

/// Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
/// the last lane, so no product can wrap).
[[nodiscard]] AlVal xa_be_a64_chk_v_lane_p(auto ebits, auto idx) {
  return al_and(
    xa_be_a64_chk_fx_p(idx),
    [&]() -> AlVal {
      return ((idx >= int64_t{0}) &&
        (idx <= [&]() -> AlVal {
          const auto xar_case_k = ebits;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{8}:
              {
                return int64_t{15};
              }
              case int64_t{16}:
              {
                return int64_t{7};
              }
              case int64_t{32}:
              {
                return int64_t{3};
              }
              case int64_t{64}:
              {
                return int64_t{1};
              }
              default: break;
            }
          }
          return int64_t{-1};
        }()));
    }
  );
}

/// Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves).
[[nodiscard]] AlVal xa_be_a64_chk_neg_fp_p(auto ins) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    return al_or(
      al_and(
        (al_eq(op, al_sym("ldur-x")) ||
          al_eq(op, al_sym("stur-x")) ||
          al_eq(op, al_sym("ldur-w")) ||
          al_eq(op, al_sym("stur-w")) ||
          al_eq(op, al_sym("ldursw-x")) ||
          al_eq(op, al_sym("ldur-h")) ||
          al_eq(op, al_sym("stur-h")) ||
          al_eq(op, al_sym("ldursh-x")) ||
          al_eq(op, al_sym("ldur-b")) ||
          al_eq(op, al_sym("stur-b")) ||
          al_eq(op, al_sym("ldursb-x")) ||
          al_eq(op, al_sym("ldur-d")) ||
          al_eq(op, al_sym("stur-d")) ||
          al_eq(op, al_sym("ldur-s")) ||
          al_eq(op, al_sym("stur-s")) ||
          al_eq(op, al_sym("ldur-q")) ||
          al_eq(op, al_sym("stur-q"))),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{2}, ins), int64_t{29}),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins)),
                [&]() -> AlVal {
                  return (al_nth(int64_t{3}, ins) < int64_t{0});
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            (al_eq(op, al_sym("stp-off")) ||
              al_eq(op, al_sym("ldp-off")) ||
              al_eq(op, al_sym("stp-d-off")) ||
              al_eq(op, al_sym("ldp-d-off")) ||
              al_eq(op, al_sym("stp-q-off")) ||
              al_eq(op, al_sym("ldp-q-off"))),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{3}, ins), int64_t{29}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins)),
                    [&]() -> AlVal {
                      return (al_nth(int64_t{4}, ins) < int64_t{0});
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))) &&
              al_equal(al_nth(int64_t{2}, ins), int64_t{29}));
          }
        );
      }
    );
  }
}

/// Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry.
[[nodiscard]] AlVal xa_be_a64_ir_uses_neg_fp_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_chk_neg_fp_p(al_head(ir)))) {
    return true;
  } else {
    return xa_be_a64_ir_uses_neg_fp_p(al_tail(ir));
  }
}

/// Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count.
[[nodiscard]] AlVal xa_be_a64_chk_update_x16(auto ins, auto cur_x16) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
    al_is_int(al_nth(int64_t{3}, ins)) &&
    (!(al_is_f64(al_nth(int64_t{3}, ins))))) {
    return (al_nth(int64_t{2}, ins) * [&]() -> AlVal {
      const auto xar_case_k = al_nth(int64_t{3}, ins);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            return int64_t{1};
          }
          case int64_t{1}:
          {
            return int64_t{65536};
          }
          case int64_t{2}:
          {
            return int64_t{4294967296LL};
          }
          default: break;
        }
      }
      return int64_t{281474976710656LL};
    }());
  } else if (al_eq(op, al_sym("movk")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_is_int(cur_x16) &&
    (!al_is_f64(cur_x16)) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
    al_is_int(al_nth(int64_t{3}, ins)) &&
    (!(al_is_f64(al_nth(int64_t{3}, ins))))) {
    return (cur_x16 + (al_nth(int64_t{2}, ins) * [&]() -> AlVal {
      const auto xar_case_k = al_nth(int64_t{3}, ins);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            return int64_t{1};
          }
          case int64_t{1}:
          {
            return int64_t{65536};
          }
          case int64_t{2}:
          {
            return int64_t{4294967296LL};
          }
          default: break;
        }
      }
      return int64_t{281474976710656LL};
    }()));
  } else if (al_eq(op, al_sym("movn")) && al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
    return int64_t{-1};
  } else if ((al_eq(op, al_sym("mov-rr")) ||
      al_eq(op, al_sym("ldr-x")) ||
      al_eq(op, al_sym("ldur-x")) ||
      al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("sub-i")) ||
      al_eq(op, al_sym("add-r")) ||
      al_eq(op, al_sym("sub-r")) ||
      al_eq(op, al_sym("adr-lbl")) ||
      al_eq(op, al_sym("adr-lbl-add")) ||
      al_eq(op, al_sym("adr-ldr-x"))) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
    return nullptr;
  } else if (al_eq(op, al_sym("adr-str-x")) && al_equal(al_nth(int64_t{2}, ins), int64_t{16})) {
    return nullptr;
  } else {
    return cur_x16;
  }
}

/// Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding.
[[nodiscard]] AlVal xa_be_a64_chk_pow2(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_chk_pow2(al_fx_sub(k, int64_t{1}), (acc * int64_t{2}));
  }
}

/// Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`.
[[nodiscard]] AlVal xa_be_a64_chk_rep_bm(auto pat, auto esize, auto shift, auto acc) {
  if (shift >= int64_t{64}) {
    return acc;
  } else {
    return xa_be_a64_chk_rep_bm(
      pat,
      esize,
      al_fx_add(shift, esize),
      (acc + (pat * xa_be_a64_chk_pow2(shift, int64_t{1})))
    );
  }
}

/// Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid.
[[nodiscard]] AlVal xa_be_a64_chk_decode_bm(auto n_bit, auto immr, auto imms) {
  if (!(al_is_int(immr) &&
    (!al_is_f64(immr)) &&
    (immr >= int64_t{0}) &&
    (immr <= int64_t{63}) &&
    al_is_int(imms) &&
    (!al_is_f64(imms)) &&
    (imms >= int64_t{0}) &&
    (imms <= int64_t{63}))) {
    return nullptr;
  } else {
    const auto esize = [&]() -> AlVal {
      if (n_bit == int64_t{1}) {
        return int64_t{64};
      } else if (imms < int64_t{32}) {
        return int64_t{32};
      } else if (imms < int64_t{48}) {
        return int64_t{16};
      } else if (imms < int64_t{56}) {
        return int64_t{8};
      } else if (imms < int64_t{60}) {
        return int64_t{4};
      } else if (imms < int64_t{62}) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    }();
    const auto mask = al_fx_sub(esize, int64_t{1});
    const auto s = (imms & mask);
    const auto r = (immr & mask);
    if ((esize == int64_t{0}) || (s >= mask)) {
      return nullptr;
    } else {
      const auto ones = (xa_be_a64_chk_pow2(al_fx_add(s, int64_t{1}), int64_t{1}) - int64_t{1});
      const auto elem = [&]() -> AlVal {
        if (r == int64_t{0}) {
          return ones;
        } else {
          const auto pr = xa_be_a64_chk_pow2(r, int64_t{1});
          const auto lo = al_mod(ones, pr);
          const auto hi = al_div((ones - lo), pr);
          return ((lo * xa_be_a64_chk_pow2(al_fx_sub(esize, r), int64_t{1})) + hi);
        }
      }();
      if (esize == int64_t{64}) {
        return elem;
      } else {
        return xa_be_a64_chk_rep_bm(elem, esize, int64_t{0}, int64_t{0});
      }
    }
  }
}

/// Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil.
[[nodiscard]] AlVal xa_be_a64_chk_update_x17(auto ins, auto cur) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("movz")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{3}, ins))))) {
      return (al_nth(int64_t{2}, ins) * [&]() -> AlVal {
        const auto xar_case_k = al_nth(int64_t{3}, ins);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{0}:
            {
              return int64_t{1};
            }
            case int64_t{1}:
            {
              return int64_t{65536};
            }
            case int64_t{2}:
            {
              return int64_t{4294967296LL};
            }
            default: break;
          }
        }
        return int64_t{281474976710656LL};
      }());
    } else if (al_eq(op, al_sym("movn")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{3}, ins))))) {
      return (al_big_int("18446744073709551615") - (al_nth(int64_t{2}, ins) * [&]() -> AlVal {
        const auto xar_case_k = al_nth(int64_t{3}, ins);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{0}:
            {
              return int64_t{1};
            }
            case int64_t{1}:
            {
              return int64_t{65536};
            }
            case int64_t{2}:
            {
              return int64_t{4294967296LL};
            }
            default: break;
          }
        }
        return int64_t{281474976710656LL};
      }()));
    } else if (al_eq(op, al_sym("movk")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      (!al_is_null(cur)) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{3}, ins))))) {
      const auto s = [&]() -> AlVal {
        const auto xar_case_k = al_nth(int64_t{3}, ins);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{0}:
            {
              return int64_t{1};
            }
            case int64_t{1}:
            {
              return int64_t{65536};
            }
            case int64_t{2}:
            {
              return int64_t{4294967296LL};
            }
            default: break;
          }
        }
        return int64_t{281474976710656LL};
      }();
      const auto old_lane = al_mod(al_div((cur - al_mod(cur, s)), s), int64_t{65536});
      return ((cur - (old_lane * s)) + (al_nth(int64_t{2}, ins) * s));
    } else if (al_eq(op, al_sym("orr-bm")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
      return xa_be_a64_chk_decode_bm(int64_t{1}, al_nth(int64_t{3}, ins), al_nth(int64_t{4}, ins));
    } else if (al_eq(op, al_sym("orr-bm0")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
      return xa_be_a64_chk_decode_bm(int64_t{0}, al_nth(int64_t{3}, ins), al_nth(int64_t{4}, ins));
    } else {
      return nullptr;
    }
  }
}

/// Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
/// cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
[[nodiscard]] AlVal xa_be_a64_chk_guard_tail_p(auto xs, auto fuel, auto lok, auto min_frame, auto cur_x17) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else if (al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_tail(al_tail(al_tail(xs)))) &&
    al_is_pair(al_tail(al_tail(al_tail(al_tail(xs))))) &&
    al_equal(al_head(xs), al_list(al_sym("adds-r"), int64_t{16}, int64_t{16}, int64_t{17})) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(al_sym("bcond"), "cs", "rt_sb_stack_err")) &&
    al_equal(al_nth(int64_t{2}, xs), al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) &&
    al_equal(al_nth(int64_t{3}, xs), al_list(al_sym("bcond"), "ls", "rt_sb_stack_err")) &&
    al_equal(al_nth(int64_t{4}, xs), al_list(al_sym("lbl"), lok)) &&
    (!al_is_null(cur_x17)) &&
    (cur_x17 > int64_t{4096}) &&
    (cur_x17 >= min_frame)) {
    return true;
  } else {
    const auto nx17 = xa_be_a64_chk_update_x17(al_head(xs), cur_x17);
    if (al_is_null(nx17)) {
      return nullptr;
    } else {
      return xa_be_a64_chk_guard_tail_p(
        al_tail(xs),
        al_fx_sub(fuel, int64_t{1}),
        lok,
        min_frame,
        nx17
      );
    }
  }
}

/// Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
/// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
[[nodiscard]] AlVal xa_be_a64_chk_guard_at_p(auto xs, auto min_frame) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(xs)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(xs))),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(xs), al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504})),
                [&]() -> AlVal {
                  return al_or(
                    ((min_frame <= int64_t{4096}) &&
                      al_equal(al_nth(int64_t{1}, xs), al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) &&
                      al_equal(al_nth(int64_t{2}, xs), al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_nth(int64_t{1}, xs)),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(al_head(al_nth(int64_t{1}, xs)), al_sym("cbz")),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, xs)), int64_t{16}),
                                [&]() -> AlVal {
                                  return xa_be_a64_chk_guard_tail_p(
                                    al_tail(al_tail(xs)),
                                    int64_t{5},
                                    al_nth(int64_t{2}, al_nth(int64_t{1}, xs)),
                                    min_frame,
                                    nullptr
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

/// Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
/// counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
[[nodiscard]] AlVal xa_be_a64_chk_scan_loop(auto xs, auto idx, auto has_guard, auto has_stp, auto has_movfp, auto x16_val, auto n_hdr, auto uses_neg_fp, auto defined_lbls, auto ref_lbls, auto errs, auto min_frame) {
  if (al_is_null(xs)) {
    return al_list(has_guard, has_stp, has_movfp, n_hdr, defined_lbls, ref_lbls, errs, uses_neg_fp);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto e1 = xa_be_a64_chk_one_inst(ins, idx, errs);
    const auto hg1 = al_or(has_guard, [&]() -> AlVal { return xa_be_a64_chk_guard_at_p(xs, min_frame); });
    const auto hstp = al_or(
      has_stp,
      [&]() -> AlVal {
        return al_equal(ins, al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}));
      }
    );
    const auto hmfp = al_or(
      has_movfp,
      [&]() -> AlVal {
        return al_and(
          has_stp,
          [&]() -> AlVal {
            return al_equal(ins, al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}));
          }
        );
      }
    );
    const auto unfp = al_or(uses_neg_fp, [&]() -> AlVal { return xa_be_a64_chk_neg_fp_p(ins); });
    const auto nx16 = xa_be_a64_chk_update_x16(ins, x16_val);
    const auto n1 = [&]() -> AlVal {
      if (!al_is_null(n_hdr)) {
        return n_hdr;
      } else if (al_equal(ins, al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
        return int64_t{0};
      } else if (al_equal(ins, al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8})) &&
        al_is_int(x16_val)) {
        return x16_val;
      } else if (al_eq(op, al_sym("stp-off")) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
        al_equal(al_nth(int64_t{4}, ins), int64_t{-2}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
        return int64_t{0};
      } else if (al_eq(op, al_sym("stp-off")) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
        al_equal(al_nth(int64_t{4}, ins), int64_t{-2}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{16}) &&
        al_is_int(x16_val)) {
        return x16_val;
      } else {
        return nullptr;
      }
    }();
    const auto dl1 = al_if(al_eq(op, al_sym("lbl")), [&]() { return al_put(defined_lbls, al_nth(int64_t{1}, ins), true); }, [&]() { return defined_lbls; });
    const auto rl1 = [&]() -> AlVal {
      if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("bl"))) {
        return al_cons(al_nth(int64_t{1}, ins), ref_lbls);
      } else if (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
        return al_cons(al_nth(int64_t{2}, ins), ref_lbls);
      } else if (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) {
        return al_cons(al_nth(int64_t{3}, ins), ref_lbls);
      } else {
        return ref_lbls;
      }
    }();
    return xa_be_a64_chk_scan_loop(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      hg1,
      hstp,
      hmfp,
      nx16,
      n1,
      unfp,
      dl1,
      rl1,
      e1,
      min_frame
    );
  }
}

/// Verify that every numeric or `.La_*` local branch target referenced in the IR is defined.
[[nodiscard]] AlVal xa_be_a64_chk_local_refs(auto refs, auto defined_lbls, auto errs) {
  if (al_is_null(refs)) {
    return errs;
  } else {
    const auto lbl = al_head(refs);
    if ((al_is_int(lbl) ||
        (al_is_str(lbl) &&
          (al_len(lbl) >= int64_t{4}) &&
          al_equal(al_sub(lbl, int64_t{0}, int64_t{4}), ".La_"))) &&
      (!(al_has(defined_lbls, lbl)))) {
      return xa_be_a64_chk_local_refs(
        al_tail(refs),
        defined_lbls,
        al_cons(al_cat("undefined local A64 label: ", al_str(lbl)), errs)
      );
    } else {
      return xa_be_a64_chk_local_refs(al_tail(refs), defined_lbls, errs);
    }
  }
}

/// Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size.
[[nodiscard]] AlVal xa_be_a64_check_ir_full(auto a64_ir_list, auto counted_p, auto n_gc_slots, auto noguard_p, auto min_frame) {
  if (al_is_null(a64_ir_list) ||
    (!al_is_pair(al_head(a64_ir_list))) ||
    (!(al_eq(al_head(al_head(a64_ir_list)), al_sym("lbl"))))) {
    return al_cons(nullptr, al_list("a64-ir-list must start with (lbl fn-lbl)"));
  } else {
    const auto sr = xa_be_a64_chk_scan_loop(
      a64_ir_list,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      nullptr,
      nullptr,
      min_frame
    );
    const auto has_guard = al_nth(int64_t{0}, sr);
    const auto has_stp = al_nth(int64_t{1}, sr);
    const auto has_movfp = al_nth(int64_t{2}, sr);
    const auto n_hdr = al_nth(int64_t{3}, sr);
    const auto def_lbls = al_nth(int64_t{4}, sr);
    const auto ref_lbls = al_nth(int64_t{5}, sr);
    const auto e0 = al_nth(int64_t{6}, sr);
    const auto uses_neg_fp = al_nth(int64_t{7}, sr);
    const auto e1 = al_if((al_truthy(noguard_p) || al_truthy(has_guard)), [&]() { return e0; }, [&]() { return al_cons("missing entry stack guard ([x28 + 504])", e0); });
    const auto e1b = al_if((al_truthy(uses_neg_fp) && (!(al_truthy(has_stp) && al_truthy(has_movfp)))), [&]() { return al_cons("frameless function accesses negative [x29 - k] frame offset", e1); }, [&]() { return e1; });
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(counted_p)) {
        if (!(al_truthy(has_stp) && al_truthy(has_movfp))) {
          return al_cons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", e1b);
        } else if (al_is_null(n_hdr) || (n_hdr < n_gc_slots)) {
          return al_cons("counted frame [x29-8] header missing or smaller than n-gc-slots", e1b);
        } else {
          return e1b;
        }
      } else {
        return e1b;
      }
    }();
    const auto e3 = xa_be_a64_chk_local_refs(ref_lbls, def_lbls, e2);
    const auto final_errs = al_reverse(e3);
    return al_cons(al_is_null(final_errs), final_errs);
  }
}

/// Run post-emission structural verification on a compiled AArch64 IR function.
[[nodiscard]] AlVal xa_be_a64_check_ir_opts(auto a64_ir_list, auto counted_p, auto n_gc_slots, auto noguard_p) {
  return xa_be_a64_check_ir_full(a64_ir_list, counted_p, n_gc_slots, noguard_p, int64_t{0});
}

/// Run post-emission AArch64 IR verification with stack-guard checking enabled.
[[nodiscard]] AlVal xa_be_a64_check_ir(auto a64_ir_list, auto counted_p, auto n_gc_slots) {
  return xa_be_a64_check_ir_opts(a64_ir_list, counted_p, n_gc_slots, nullptr);
}

